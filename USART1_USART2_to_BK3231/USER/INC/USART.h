#ifndef __USART_H
#define __USART_H
#include "stm32f4xx.h"
#include <stdio.h>

void USART1_Init(u32 Bau);
void USART1_SendByte(u8 Byte);
void USART1_SendString(char *str);
u8 USART1_ReceiveByte(void);
void USART1_ReceiveString(char *str);

// Non-blocking ring-buffer API (ISR-driven, like USART2)
void USART1_RxBuffer_Flush(void);
u16  USART1_RxBuffer_ReadString(char *str, u16 maxLen);

#endif
