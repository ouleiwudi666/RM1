/**
  ******************************************************************************
  * @file    motor.h
  * @brief   TB6612FNG 双电机驱动（方向 + 调速）
  ******************************************************************************
  */

#ifndef __MOTOR_H
#define __MOTOR_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

void Motor_Init(void);                  /* 启动 PWM，把电机先停下 */
void LeftMotor_Speed(int8_t Speed);     /* 左轮：-100 ~ +100 */
void RightMotor_Speed(int8_t Speed);    /* 右轮：-100 ~ +100 */

#ifdef __cplusplus
}
#endif

#endif /* __MOTOR_H */
