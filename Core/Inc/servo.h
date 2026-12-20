/**
  ******************************************************************************
  * @file    servo.h
  * @brief   舵机控制（PB1 = TIM3_CH4，50Hz PWM）
  ******************************************************************************
  */

#ifndef __SERVO_H
#define __SERVO_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

void Servo_Init(void);                  /* 启动舵机 PWM，默认回中 90° */
void Servo_SetAngle(float Angle);       /* 角度 0~180 度 */

#ifdef __cplusplus
}
#endif

#endif /* __SERVO_H */
