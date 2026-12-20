/**
  ******************************************************************************
  * @file    bsp_delay.h
  * @brief   微秒/毫秒延时（基于 TIM4 的 1MHz 自由计数器）
  ******************************************************************************
  */

#ifndef __BSP_DELAY_H
#define __BSP_DELAY_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

void Delay_Init(void);              /* 启动 TIM4，必须在最前面调用一次 */
void Delay_us(uint32_t us);         /* 微秒延时 */
void Delay_ms(uint32_t ms);         /* 毫秒延时 */

#ifdef __cplusplus
}
#endif

#endif /* __BSP_DELAY_H */
