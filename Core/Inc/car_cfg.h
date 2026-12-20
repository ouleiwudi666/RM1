/**
  ******************************************************************************
  * @file    car_cfg.h
  * @brief   整车配置总表（唯一需要改的地方）
  ******************************************************************************
  */

#ifndef __CAR_CFG_H
#define __CAR_CFG_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include "tim.h"
#include "usart.h"

/* ==========================================================================
 * 一、引脚分配
 * ========================================================================== */

/* ---- TB6612FNG 电机驱动（正转 AIN1=0 / AIN2=1） ---- */
#define AIN1_PORT       GPIOA
#define AIN1_PIN        GPIO_PIN_5      /* PA5 */
#define AIN2_PORT       GPIOA
#define AIN2_PIN        GPIO_PIN_4      /* PA4 */

#define BIN1_PORT       GPIOA
#define BIN1_PIN        GPIO_PIN_6      /* PA6 */
#define BIN2_PORT       GPIOA
#define BIN2_PIN        GPIO_PIN_7      /* PA7 */

/* ---- PWM 通道 ---- */
#define MOTOR_L_TIM         (&htim2)    /* 左轮 PA1 = TIM2_CH2 */
#define MOTOR_L_CHANNEL     TIM_CHANNEL_2
#define MOTOR_R_TIM         (&htim2)    /* 右轮 PA2 = TIM2_CH3 */
#define MOTOR_R_CHANNEL     TIM_CHANNEL_3
#define SERVO_TIM           (&htim3)    /* 舵机 PB1 = TIM3_CH4 */
#define SERVO_CHANNEL       TIM_CHANNEL_4

/* ---- 超声 HC-SR04 ---- */
#define TRIG_PORT       GPIOB
#define TRIG_PIN        GPIO_PIN_14     /* PB14 */
#define ECHO_PORT       GPIOB
#define ECHO_PIN        GPIO_PIN_15     /* PB15 */

/* ---- 4 路循迹（从左到右 = PB11 → PB10 → PB12 → PB13） ---- */
#define TRACK_L2_PORT   GPIOB
#define TRACK_L2_PIN    GPIO_PIN_11     /* 最左 */
#define TRACK_L1_PORT   GPIOB
#define TRACK_L1_PIN    GPIO_PIN_10     /* 左中 */
#define TRACK_R1_PORT   GPIOB
#define TRACK_R1_PIN    GPIO_PIN_12     /* 右中 */
#define TRACK_R2_PORT   GPIOB
#define TRACK_R2_PIN    GPIO_PIN_13     /* 最右 */

/* ---- 2 路红外避障（LSE 晶振脚，CubeMX 里不能开 LSE） ---- */
#define IR_TOP_L_PORT   GPIOC
#define IR_TOP_L_PIN    GPIO_PIN_14
#define IR_TOP_R_PORT   GPIOC
#define IR_TOP_R_PIN    GPIO_PIN_15

/* ---- OLED 软件 I2C ---- */
#define OLED_SCL_PORT   GPIOB
#define OLED_SCL_PIN    GPIO_PIN_8
#define OLED_SDA_PORT   GPIOB
#define OLED_SDA_PIN    GPIO_PIN_9

/* ---- 蜂鸣器 ---- */
#define BUZZER_PORT     GPIOA
#define BUZZER_PIN      GPIO_PIN_8

/* ---- 蓝牙 HC-05（USART1） ---- */
#define BT_UART         (&huart1)

/* ==========================================================================
 * 二、速度参数（PWM 比较值 0~100，对应 0~100% 占空比）
 * ========================================================================== */

#define SPEED_RUN           26      /* 蓝牙遥控前进/后退的默认速度 */
#define SPEED_TURN          20      /* 原地转、急弯的速度 */
#define SPEED_TRACK_STRAIGHT 24     /* 循迹：直道速度 */
#define SPEED_TRACK_SOFT    28      /* 循迹：小弯（单侧探头压线）速度 */
#define SPEED_TRACK_HARD    36     /* 循迹：直角弯速度 */
#define SPEED_STEP          10      /* 蓝牙调速：每次加减多少 */

/* ==========================================================================
 * 三、时间参数（单位 ms）
 * ========================================================================== */

#define TRACK_TURN_MS       1200    /* 循迹：单次闭环转弯的最长时限 */
#define AVOID_SERVO_MS      1000    /* 避障：舵机转到指定角度后等多久再测距 */
#define AVOID_TURN_MS       2178    /* 避障：掉头动作持续时间 */
#define AVOID_TURN90_MS     1089    /* 避障：90° 转弯（原地转）持续时间 */
#define AVOID_BEEP_MS       500     /* 避障：鸣叫一声（响 500ms + 停 500ms） */
#define ULTRA_GAP_MS        100     /* 每次测距后静默多久（消余振） */

/* ==========================================================================
 * 四、距离阈值（单位 cm）
 * ========================================================================== */

#define DIST_AVOID_CM       11      /* 避障：前方小于这个距离就认为有障碍 */
#define DIST_SIDE_CLEAR_CM  22      /* 避障：侧向大于这个距离才算有路 */
#define DIST_ULTRA_MIN      2.0f    /* 超声有效下限，低于它当无效值丢掉 */
#define DIST_ULTRA_MAX      400.0f  /* 超声有效上限 */
#define ULTRA_LEFT_ANGLE    0.0f    /* 避障扫向左侧的舵机角度 */
#define ULTRA_RIGHT_ANGLE   180.0f  /* 避障扫向右侧的舵机角度 */

/* ==========================================================================
 * 五、探头电平
 * ========================================================================== */

#define TRACK_ON_LINE       0       /* 循迹：探头压黑线时的电平 */
#define TRACK_OFF_LINE      1       /* 循迹：探头在白底时的电平 */
#define IR_BLOCKED          0       /* 红外：检测到障碍物时的电平 */

#ifdef __cplusplus
}
#endif

#endif /* __CAR_CFG_H */
