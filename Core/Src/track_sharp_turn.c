#include "track.h"
#include "car.h"
#include "buzzer.h"
#include "bsp_delay.h"
#include "car_cfg.h"
#include "oled.h"        /* 调试显示用，见下面的 TRACK_DEBUG_SHOW */

#define TRACK_DEBUG_SHOW    1      /* 1 = OLED 第 2 行显示 TRK:xxxx IR:xx */

/* ===== 转弯方向 ===== */
#define TRK_DIR_NONE    0          /* 还没有方向记忆 */
#define TRK_DIR_LEFT    1          /* 线在左边 */
#define TRK_DIR_RIGHT   2          /* 线在右边 */

/* 最近一次"线偏向哪边"。丢线和四路全压线时探头上没有左右信息，靠它决定往哪拐。
 * 回到中线时刻意不复位：直角弯的四路全压线就发生在之后几毫秒。 */
static uint8_t s_last_dir = TRK_DIR_NONE;

/* Sharp-turn helper is implemented after Track_FollowLine(). */
static uint8_t Track_TrySharpTurn(const TrackState_t *s);

/**
  * @brief  闭环转弯（循迹核心）
  * @param  dir        往哪边转
  * @param  max_ms     最长时限，防打滑时原地转圈
  * @param  need_center 1 = 过弯模式：线转回中段才停
  *                     0 = 找线模式：任一路看见线就停
  */
static void Track_Turn(uint8_t dir, uint16_t max_ms, uint8_t need_center)
{
    TrackState_t s;
    uint16_t t = 0;

    while (t < max_ms)
    {
        if (dir == TRK_DIR_LEFT) { Turn_Left(SPEED_TRACK_HARD);  }
        else                     { Turn_Right(SPEED_TRACK_HARD); }

        Delay_ms(10);
        t += 10;

        Track_Read(&s);

        if (need_center)
        {
            /* 过弯完成：外圈两路都离开线，且中段重新压线 */
            if ((s.L2 == TRACK_OFF_LINE) && (s.R2 == TRACK_OFF_LINE) &&
                ((s.L1 == TRACK_ON_LINE) || (s.R1 == TRACK_ON_LINE)))
            {
                break;
            }
        }
        else
        {
            /* 找线完成：任意一路重新看见线 */
            if ((s.L2 == TRACK_ON_LINE) || (s.L1 == TRACK_ON_LINE) ||
                (s.R1 == TRACK_ON_LINE) || (s.R2 == TRACK_ON_LINE))
            {
                break;
            }
        }
    }
}


/**
  * @brief  探头初始化（引脚模式已由 CubeMX 的 MX_GPIO_Init 配好）
  */
void Track_Init(void)
{
    s_last_dir = TRK_DIR_NONE;
}

/**
  * @brief  读一次 6 路探头
  * @param  s 结果结构体指针
  */
void Track_Read(TrackState_t *s)
{
    s->L2    = (uint8_t)HAL_GPIO_ReadPin(TRACK_L2_PORT, TRACK_L2_PIN);
    s->L1    = (uint8_t)HAL_GPIO_ReadPin(TRACK_L1_PORT, TRACK_L1_PIN);
    s->R1    = (uint8_t)HAL_GPIO_ReadPin(TRACK_R1_PORT, TRACK_R1_PIN);
    s->R2    = (uint8_t)HAL_GPIO_ReadPin(TRACK_R2_PORT, TRACK_R2_PIN);
    s->top_l = (uint8_t)HAL_GPIO_ReadPin(IR_TOP_L_PORT, IR_TOP_L_PIN);   /* PC14 */
    s->top_r = (uint8_t)HAL_GPIO_ReadPin(IR_TOP_R_PORT, IR_TOP_R_PIN);   /* PC15 */
}

void Track_FollowLine(void)
{
    TrackState_t s;
    uint8_t on;         /* 有几路压线 */
    int     err;        /* 加权偏差：负=偏左，正=偏右 */

    Track_Read(&s);

#if TRACK_DEBUG_SHOW
    /* 调试显示：TRK:xxxx IR:xx */
    {
        uint32_t track_code = ((uint32_t)s.L2 << 3) | ((uint32_t)s.L1 << 2) |
                              ((uint32_t)s.R1 << 1) |  (uint32_t)s.R2;
        uint32_t ir_code    = ((uint32_t)s.top_l << 1) | (uint32_t)s.top_r;

        OLED_ShowString(2, 1,  "TRK:");
        OLED_ShowBinNum(2, 5,  track_code, 4);
        OLED_ShowString(2, 10, "IR:");
        OLED_ShowBinNum(2, 13, ir_code, 2);
    }
#endif

    /* ---------- 终点判断：两个红外都挡住就停车鸣叫 ---------- */
    if ((s.top_l == IR_BLOCKED) && (s.top_r == IR_BLOCKED))
    {
        Car_Stop();
        Buzzer();
        return;
    }

    /* ---------- 统计压线路数 + 算加权偏差（最左 -3 / 中左 -1 / 中右 +1 / 最右 +3） ---------- */
    on  = 0;
    err = 0;
    if (s.L2 == TRACK_ON_LINE) { on++; err -= 3; }
    if (s.L1 == TRACK_ON_LINE) { on++; err -= 1; }
    if (s.R1 == TRACK_ON_LINE) { on++; err += 1; }
    if (s.R2 == TRACK_ON_LINE) { on++; err += 3; }

    /* ================= ① 四路全白：线丢了，按上次方向找线 ================= */
    if (on == 0)
    {
        if (s_last_dir == TRK_DIR_NONE) { Move_Forward(SPEED_TRACK_SOFT); }
        else                            { Track_Turn(s_last_dir, TRACK_TURN_MS, 0); }
        return;
    }

    /* ================= ② 只有中间两路压线：正骑在线上 -> 直行 ================= */
    if ((s.L1 == TRACK_ON_LINE) && (s.R1 == TRACK_ON_LINE) &&
        (s.L2 == TRACK_OFF_LINE) && (s.R2 == TRACK_OFF_LINE))
    {
        Move_Forward(SPEED_TRACK_STRAIGHT);
        return;
    }

    /* ================= ②' 四路全压线：十字路口 -> 直行通过 ================= */
    if (on >= 4)
    {
        Move_Forward(SPEED_TRACK_STRAIGHT);
        return;
    }


    /* ================= 锐角弯候选：只有一个最外侧探头压线 =================
     * 这是启发式判定，必须根据实车OLED传感器码验证后再用。
     */
    if (Track_TrySharpTurn(&s))
    {
        return;
    }
    /* ================= ③ 外侧探头有信号：弯道或大偏差 -> 闭环转弯 =================
     * 方向优先级：err 的符号 -> 上次的转向 -> 默认左转 */
    if ((s.L2 == TRACK_ON_LINE) || (s.R2 == TRACK_ON_LINE))
    {
        uint8_t dir;

        if (err < 0)                         { dir = TRK_DIR_LEFT;  }
        else if (err > 0)                    { dir = TRK_DIR_RIGHT; }
        else if (s_last_dir != TRK_DIR_NONE) { dir = s_last_dir;    }
        else                                 { dir = TRK_DIR_LEFT;  }

        s_last_dir = dir;
        Track_Turn(dir, TRACK_TURN_MS, 1);   /* 过弯模式：必须转回中段 */
        return;
    }

    /* ================= ④ 只剩中段一路压线：小偏差，单轮微调 ================= */
    if (s.L1 == TRACK_ON_LINE)               /* 只有中左 -> 线在左边 */
    {
        s_last_dir = TRK_DIR_LEFT;
        Turn_Left(SPEED_TRACK_SOFT);
    }
    else                                     /* 只有中右 -> 线在右边 */
    {
        s_last_dir = TRK_DIR_RIGHT;
        Turn_Right(SPEED_TRACK_SOFT);
    }
}

/*
 * 锐角弯候选处理。
 * 只有最外侧单路探头压线时，按该侧方向执行闭环转向。
 * 如果真实锐角弯的传感器组合不同，请先记录TRK码，再调整判据。
 */
static uint8_t Track_TrySharpTurn(const TrackState_t *s)
{
    if ((s->L2 == TRACK_ON_LINE) &&
        (s->L1 == TRACK_OFF_LINE) &&
        (s->R1 == TRACK_OFF_LINE) &&
        (s->R2 == TRACK_OFF_LINE))
    {
        s_last_dir = TRK_DIR_LEFT;
        Track_Turn(TRK_DIR_LEFT, TRACK_TURN_MS, 1);
        return 1;
    }

    if ((s->R2 == TRACK_ON_LINE) &&
        (s->L2 == TRACK_OFF_LINE) &&
        (s->L1 == TRACK_OFF_LINE) &&
        (s->R1 == TRACK_OFF_LINE))
    {
        s_last_dir = TRK_DIR_RIGHT;
        Track_Turn(TRK_DIR_RIGHT, TRACK_TURN_MS, 1);
        return 1;
    }

    return 0;
}
