#include "bsp_delay.h"
#include "car_cfg.h"

/**
  * @brief  启动 TIM4 计数器（1MHz 自由计数，用于微秒延时）
  */
void Delay_Init(void)
{
    HAL_TIM_Base_Start(&htim4);     /* 只启动计数，不开任何 PWM 通道 */
}

/**
  * @brief  微秒级延时
  * @param  us 要延时多少微秒
  */
void Delay_us(uint32_t us)
{
    uint16_t start;
    uint16_t chunk;

    while (us > 0U)
    {
        /* 单段最多等 5 万微秒，防计数器回绕两次 */
        chunk = (us > 50000U) ? 50000U : (uint16_t)us;

        start = (uint16_t)__HAL_TIM_GET_COUNTER(&htim4);     /* 记起点 */

        while ((uint16_t)((uint16_t)__HAL_TIM_GET_COUNTER(&htim4) - start) < chunk)
        {
            /* 空转等待 */
        }

        us -= chunk;
    }
}

/**
  * @brief  毫秒级延时（内部反复调 Delay_us）
  * @param  ms 要延时多少毫秒
  */
void Delay_ms(uint32_t ms)
{
    while (ms > 0U)
    {
        Delay_us(1000U);
        ms--;
    }
}
