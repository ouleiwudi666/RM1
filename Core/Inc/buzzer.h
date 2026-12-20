/**
  ******************************************************************************
  * @file    buzzer.h
  * @brief   有源蜂鸣器（PA8）
  ******************************************************************************
  */

#ifndef __BUZZER_H
#define __BUZZER_H

#ifdef __cplusplus
extern "C" {
#endif

void Buzzer_Init(void);     /* 把 PA8 拉低（不响） */
void Buzzer(void);          /* 响 AVOID_BEEP_MS，停 AVOID_BEEP_MS */

#ifdef __cplusplus
}
#endif

#endif /* __BUZZER_H */
