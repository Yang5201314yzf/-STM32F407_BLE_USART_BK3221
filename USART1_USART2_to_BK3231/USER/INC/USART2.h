#ifndef __USART2_H
#define __USART2_H
#include "stm32f4xx.h"
#include <stdio.h>

void USART2_Init(u32 Bau);
void USART2_SendByte(u8 Byte);
void USART2_SendString(char *str);

// Ring buffer (ISR-driven) — no data loss
void USART2_RxBuffer_Flush(void);
u8   USART2_RxBuffer_Read(u8 *ch);
u16  USART2_RxBuffer_ReadString(char *str, u16 maxLen);

#endif
