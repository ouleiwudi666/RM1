#include "motor.h"
#include "car_cfg.h"

/**
  * @brief  电机初始化（打开 PWM 通道并把两个轮子停下）
  */
void Motor_Init(void)
{
    HAL_TIM_PWM_Start(MOTOR_L_TIM, MOTOR_L_CHANNEL);    /* 左轮 PWM：TIM2_CH2 -> PA1 */
    HAL_TIM_PWM_Start(MOTOR_R_TIM, MOTOR_R_CHANNEL);    /* 右轮 PWM：TIM2_CH3 -> PA2 */

    LeftMotor_Speed(0);                                 /* 上电先停住 */
    RightMotor_Speed(0);
}

/**
  * @brief  设置左轮速度和方向
  * @param  Speed 正数正转、负数反转、0 刹车；绝对值 = 占空比 0~100
  */
void LeftMotor_Speed(int8_t Speed)
{
    if (Speed > 0)                                  /* ---- 正转 ---- */
    {
        HAL_GPIO_WritePin(AIN1_PORT, AIN1_PIN, GPIO_PIN_RESET);   /* PA5 = 0 */
        HAL_GPIO_WritePin(AIN2_PORT, AIN2_PIN, GPIO_PIN_SET);     /* PA4 = 1 */
        __HAL_TIM_SET_COMPARE(MOTOR_L_TIM, MOTOR_L_CHANNEL, (uint16_t)Speed);
    }
    else if (Speed == 0)                            /* ---- 刹车 ---- */
    {
        HAL_GPIO_WritePin(AIN1_PORT, AIN1_PIN, GPIO_PIN_SET);     /* PA5 = 1 */
        HAL_GPIO_WritePin(AIN2_PORT, AIN2_PIN, GPIO_PIN_SET);     /* PA4 = 1 */
        __HAL_TIM_SET_COMPARE(MOTOR_L_TIM, MOTOR_L_CHANNEL, 0U);
    }
    else                                            /* ---- 反转 ---- */
    {
        HAL_GPIO_WritePin(AIN1_PORT, AIN1_PIN, GPIO_PIN_SET);     /* PA5 = 1 */
        HAL_GPIO_WritePin(AIN2_PORT, AIN2_PIN, GPIO_PIN_RESET);   /* PA4 = 0 */
        __HAL_TIM_SET_COMPARE(MOTOR_L_TIM, MOTOR_L_CHANNEL, (uint16_t)(-Speed));
    }
}

/**
  * @brief  设置右轮速度和方向
  * @param  Speed 正数正转、负数反转、0 刹车
  */
void RightMotor_Speed(int8_t Speed)
{
    if (Speed > 0)                                  /* ---- 正转 ---- */
    {
        HAL_GPIO_WritePin(BIN1_PORT, BIN1_PIN, GPIO_PIN_SET);     /* PA6 = 1 */
        HAL_GPIO_WritePin(BIN2_PORT, BIN2_PIN, GPIO_PIN_RESET);   /* PA7 = 0 */
        __HAL_TIM_SET_COMPARE(MOTOR_R_TIM, MOTOR_R_CHANNEL, (uint16_t)Speed);
    }
    else if (Speed == 0)                            /* ---- 刹车 ---- */
    {
        HAL_GPIO_WritePin(BIN1_PORT, BIN1_PIN, GPIO_PIN_SET);     /* PA6 = 1 */
        HAL_GPIO_WritePin(BIN2_PORT, BIN2_PIN, GPIO_PIN_SET);     /* PA7 = 1 */
        __HAL_TIM_SET_COMPARE(MOTOR_R_TIM, MOTOR_R_CHANNEL, 0U);
    }
    else                                            /* ---- 反转 ---- */
    {
        HAL_GPIO_WritePin(BIN1_PORT, BIN1_PIN, GPIO_PIN_RESET);   /* PA6 = 0 */
        HAL_GPIO_WritePin(BIN2_PORT, BIN2_PIN, GPIO_PIN_SET);     /* PA7 = 1 */
        __HAL_TIM_SET_COMPARE(MOTOR_R_TIM, MOTOR_R_CHANNEL, (uint16_t)(-Speed));
    }
}
