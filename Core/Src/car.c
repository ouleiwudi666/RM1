#include "car.h"
#include "motor.h"
#include "car_cfg.h"

/* 当前速度（带符号：正=前进，负=后退） */
int8_t  Motor_Speed = 0;
/* 速度调节使能：1=允许加减速（直行/停车），0=不允许（转弯/原地转） */
uint8_t speedControlEnabled = 0;

/**
  * @brief  整车初始化
  */
void Car_Init(void)
{
    Motor_Init();
    speedControlEnabled = 0;
}

/**
  * @brief  前进
  * @param  Speed 0~100
  */
void Move_Forward(int8_t Speed)
{
    Motor_Speed = Speed;
    speedControlEnabled = 1;        /* 直线行驶，允许调速 */
    LeftMotor_Speed(Speed);
    RightMotor_Speed(Speed);
}

/**
  * @brief  后退
  * @param  Speed 0~100（正数传入，内部取反）
  */
void Move_Backward(int8_t Speed)
{
    Motor_Speed = (int8_t)(-Speed);
    speedControlEnabled = 1;
    LeftMotor_Speed((int8_t)(-Speed));
    RightMotor_Speed((int8_t)(-Speed));
}

/**
  * @brief  刹车（两轮短路制动，不是滑行）
  */
void Car_Stop(void)
{
    Motor_Speed = 0;
    speedControlEnabled = 1;
    LeftMotor_Speed(0);
    RightMotor_Speed(0);
}

/**
  * @brief  左转（左轮停，右轮转）
  */
void Turn_Left(int8_t Speed)
{
    speedControlEnabled = 0;        /* 转弯时禁止调速 */
    LeftMotor_Speed(0);
    RightMotor_Speed(Speed);
}

/**
  * @brief  右转（右轮停，左轮转）
  */
void Turn_Right(int8_t Speed)
{
    speedControlEnabled = 0;
    LeftMotor_Speed(Speed);
    RightMotor_Speed(0);
}

/**
  * @brief  原地顺时针旋转（左轮正转、右轮反转）
  */
void Clockwise_Rotation(int8_t Speed)
{
    speedControlEnabled = 0;
    LeftMotor_Speed(Speed);
    RightMotor_Speed((int8_t)(-Speed));
}

/**
  * @brief  原地逆时针旋转（左轮反转、右轮正转）
  */
void CounterClockwise_Rotation(int8_t Speed)
{
    speedControlEnabled = 0;
    LeftMotor_Speed((int8_t)(-Speed));
    RightMotor_Speed(Speed);
}

/**
  * @brief  加速一档（前进 +SPEED_STEP，后退 -SPEED_STEP，上限 ±100）
  */
void Speed_Up(void)
{
    if (speedControlEnabled == 0)       /* 正在转弯，调速无意义 */
    {
        return;
    }

    if (Motor_Speed >= 0)               /* 前进状态：往上加 */
    {
        Motor_Speed = (int8_t)(Motor_Speed + SPEED_STEP);
        if (Motor_Speed > 100)
        {
            Motor_Speed = 100;
        }
    }
    else                                /* 后退状态：往更负的方向减 */
    {
        Motor_Speed = (int8_t)(Motor_Speed - SPEED_STEP);
        if (Motor_Speed < -100)
        {
            Motor_Speed = -100;
        }
    }

    LeftMotor_Speed(Motor_Speed);       /* 新速度写给两个轮子 */
    RightMotor_Speed(Motor_Speed);
}

/**
  * @brief  减速一档（都向 0 靠拢，到 0 就停住）
  */
void Slow_Down(void)
{
    if (speedControlEnabled == 0)
    {
        return;
    }

    if (Motor_Speed > 0)
    {
        Motor_Speed = (int8_t)(Motor_Speed - SPEED_STEP);
        if (Motor_Speed < 0)
        {
            Motor_Speed = 0;
        }
    }
    else if (Motor_Speed < 0)
    {
        Motor_Speed = (int8_t)(Motor_Speed + SPEED_STEP);
        if (Motor_Speed > 0)
        {
            Motor_Speed = 0;
        }
    }
    /* 本来就是 0 时什么都不做 */

    LeftMotor_Speed(Motor_Speed);
    RightMotor_Speed(Motor_Speed);
}
