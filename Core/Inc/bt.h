#ifndef __BT_H
#define __BT_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include <stdint.h>

void BT_Init(void);
uint8_t BT_ReadByte(uint8_t *data);       /* 1=read one byte, 0=buffer empty */
uint8_t BT_GetRxOverflow(void);           /* 1=RX buffer overflow occurred */
void BT_SendByte(uint8_t Byte);
void BT_SendString(const char *String);
void BT_SendArray(const uint8_t *Array, uint16_t Length);
void BT_SendNum(uint32_t Number, uint8_t Length);

#ifdef __cplusplus
}
#endif

#endif /* __BT_H */
