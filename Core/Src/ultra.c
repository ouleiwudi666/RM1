#include "ultra.h"
#include "car.h"
#include "servo.h"
#include "buzzer.h"
#include "oled.h"
#include "bsp_delay.h"
#include "car_cfg.h"

static float s_last_distance = 0.0f;    /* 上一次有效距离，测不到时对外返回它 */

void Ultra_Init(void)
{
    HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_RESET);
    s_last_distance = 0.0f;
}

/* 等 ECHO 变成指定电平，带微秒超时；超时返回 -1 */
static int ultra_wait_echo(GPIO_PinState level, uint32_t timeout_us)
{
    uint16_t t0 = (uint16_t)__HAL_TIM_GET_COUNTER(&htim4);
    while (HAL_GPIO_ReadPin(ECHO_PORT, ECHO_PIN) != level)
    {
        if ((uint16_t)((uint16_t)__HAL_TIM_GET_COUNTER(&htim4) - t0) > timeout_us)
            return -1;
    }
    return 0;
}

/* 测一次距离：返回 1 = 本次有效，0 = 无效（不沿用其它方向缓存值） */
static int ultra_measure(float *distance)
{
    uint16_t t_start, t_end, width_us;
    float measured;

    HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_RESET);
    Delay_us(2);
    HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_SET);
    Delay_us(20);                                   /* 20us 触发脉冲 */
    HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_RESET);

    if (ultra_wait_echo(GPIO_PIN_SET, 30000U) != 0) return 0;
    t_start = (uint16_t)__HAL_TIM_GET_COUNTER(&htim4);
    if (ultra_wait_echo(GPIO_PIN_RESET, 30000U) != 0) return 0;
    t_end = (uint16_t)__HAL_TIM_GET_COUNTER(&htim4);
    width_us = (uint16_t)(t_end - t_start);
    measured = (float)width_us * 0.034f / 2.0f;     /* 声速 0.034cm/us，往返除以 2 */
    if ((measured < DIST_ULTRA_MIN) || (measured > DIST_ULTRA_MAX)) return 0;

    *distance = measured;
    s_last_distance = measured;
    Delay_ms(ULTRA_GAP_MS);
    return 1;
}

float Ultra_ReadDistance(void)
{
    float distance;
    if (ultra_measure(&distance)) return distance;
    return s_last_distance;     /* 对外接口保持兼容，内部用有效性判断 */
}

/* 舵机转到 angle，等它到位后测一次 */
static int ultra_look_at(float angle, float *distance)
{
    Servo_SetAngle(angle);
    Delay_ms(AVOID_SERVO_MS);
    return ultra_measure(distance);
}

/* 云台回正前方 */
static void ultra_servo_center(void)
{
    Servo_SetAngle(90.0f);
    Delay_ms(AVOID_SERVO_MS);
}

/* 往测到有路的那一侧转 90° 再前进；0=左侧，1=右侧 */
static void ultra_turn_toward(uint8_t side)
{
    ultra_servo_center();
    if (side == 0) Clockwise_Rotation(SPEED_TURN);        /* 物理左侧 */
    else           CounterClockwise_Rotation(SPEED_TURN); /* 物理右侧 */
    Delay_ms(AVOID_TURN90_MS);
    Move_Forward(SPEED_RUN);
}

void Ultra_Avoid(void)
{
    float front = 0.0f, side_distance = 0.0f;
    int front_valid;

    front_valid = ultra_measure(&front);
    OLED_ShowNum(2, 1, (uint32_t)(front_valid ? front : 0), 3);

    if (!front_valid)               /* 前方无回波：不盲目前进 */
    {
        Car_Stop();
        return;
    }
    if (front >= DIST_AVOID_CM)     /* 前方通畅：直行 */
    {
        Move_Forward(SPEED_RUN);
        return;
    }

    Car_Stop();
    Buzzer();

    /* 先看左侧（ULTRA_LEFT_ANGLE），有路就往左转 */
    if (ultra_look_at(ULTRA_LEFT_ANGLE, &side_distance) &&
        side_distance > DIST_SIDE_CLEAR_CM)
    {
        ultra_turn_toward(0);
        return;
    }
    /* 再看右侧（ULTRA_RIGHT_ANGLE），有路就往右转 */
    if (ultra_look_at(ULTRA_RIGHT_ANGLE, &side_distance) &&
        side_distance > DIST_SIDE_CLEAR_CM)
    {
        ultra_turn_toward(1);
        return;
    }

    /* 左右都堵：原地掉头 */
    ultra_servo_center();
    CounterClockwise_Rotation(SPEED_TURN);
    Delay_ms(AVOID_TURN_MS);
    Car_Stop();

    if (ultra_measure(&front) && front > DIST_AVOID_CM)     /* 掉头后有路就继续走 */
    {
        Move_Forward(SPEED_RUN);
        return;
    }

    Car_Stop();
    while (1) Buzzer();             /* 三面都堵：停车长鸣 */
}
