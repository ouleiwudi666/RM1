/**
  ******************************************************************************
  * @file    car.h
  * @brief   整车动作层：把"前进/后退/左转/右转"翻译成两个轮子的转速
  ******************************************************************************
  */

#ifndef __CAR_H
#define __CAR_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/* 当前速度（带符号：正=前进，负=后退），蓝牙加速/减速改的就是这个数 */
extern int8_t  Motor_Speed;

/* 速度调节使能：1=允许加减速（直行/停车），0=不允许（转弯/原地转） */
extern uint8_t speedControlEnabled;

void Car_Init(void);                        /* 初始化（内部调 Motor_Init） */
void Move_Forward(int8_t Speed);            /* 前进 */
void Move_Backward(int8_t Speed);           /* 后退 */
void Car_Stop(void);                        /* 刹车停下 */
void Turn_Left(int8_t Speed);               /* 左转（左轮停，右轮转） */
void Turn_Right(int8_t Speed);              /* 右转（右轮停，左轮转） */
void Clockwise_Rotation(int8_t Speed);      /* 原地顺时针旋转 */
void CounterClockwise_Rotation(int8_t Speed);/* 原地逆时针旋转 */
void Speed_Up(void);                        /* 加速一档（±SPEED_STEP） */
void Slow_Down(void);                       /* 减速一档（±SPEED_STEP） */

#ifdef __cplusplus
}
#endif

#endif /* __CAR_H */
