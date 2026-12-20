/**
  ******************************************************************************
  * @file    track.h
  * @brief   循迹（4 路探头） + 红外避障（2 路探头）
  ******************************************************************************
  */

#ifndef __TRACK_H
#define __TRACK_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/* 一次读到的 6 路探头状态 */
typedef struct
{
    uint8_t L2;         /* 循迹最左 */
    uint8_t L1;         /* 循迹左中 */
    uint8_t R1;         /* 循迹右中 */
    uint8_t R2;         /* 循迹最右 */
    uint8_t top_l;      /* 红外左（PC14） */
    uint8_t top_r;      /* 红外右（PC15） */
} TrackState_t;

void Track_Init(void);                      /* 复位转向标志（引脚配置由 CubeMX 做） */
void Track_Read(TrackState_t *s);           /* 把 6 路电平读进结构体 */
void Track_FollowLine(void);                /* 跑一次循迹决策 */

#ifdef __cplusplus
}
#endif

#endif /* __TRACK_H */
