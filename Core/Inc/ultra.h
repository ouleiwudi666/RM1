/**
  ******************************************************************************
  * @file    ultra.h
  * @brief   HC-SR04 超声波测距 + 避障
  ******************************************************************************
  */

#ifndef __ULTRA_H
#define __ULTRA_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

void  Ultra_Init(void);             /* TRIG 拉低，准备就绪 */
float Ultra_ReadDistance(void);     /* 测一次距离，返回 cm（测不到返回上一次有效值） */
void  Ultra_Avoid(void);            /* 自动避障模式（跑一次决策） */

#ifdef __cplusplus
}
#endif

#endif /* __ULTRA_H */
