#include "servo.h"
#include "car_cfg.h"

/**
  * @brief  舵机初始化（启动 PWM 并回中 90°）
  */
void Servo_Init(void)
{
    HAL_TIM_PWM_Start(SERVO_TIM, SERVO_CHANNEL);    /* TIM3_CH4 -> PB1 */
    Servo_SetAngle(90.0f);                          /* 云台朝正前方 */
}

/**
  * @brief  设置舵机角度
  * @param  Angle 0~180 度，超出范围自动夹住
  * @note   CCR = Angle/180 * 2000 + 500（0°=0.5ms，90°=1.5ms，180°=2.5ms）
  */
void Servo_SetAngle(float Angle)
{
    uint16_t compare;

    if (Angle < 0.0f)   { Angle = 0.0f;   }     /* 限幅，防止舵机撞死 */
    if (Angle > 180.0f) { Angle = 180.0f; }

    compare = (uint16_t)(Angle / 180.0f * 2000.0f + 500.0f);

    __HAL_TIM_SET_COMPARE(SERVO_TIM, SERVO_CHANNEL, compare);
}
