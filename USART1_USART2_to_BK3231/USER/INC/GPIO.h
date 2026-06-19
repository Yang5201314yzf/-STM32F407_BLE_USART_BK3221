#ifndef  __GPIO_H
#define __GPIO_H
#include "stm32f4xx.h"
#include "io_bit.h"

#define LED1_OFF (GPIOC->ODR |= 0X01<<4)   //pc4
#define LED1_ON (GPIOC->ODR &= ~(0X01<<4))


#define LED2_OFF (GPIOC->ODR |= 0X01<<5)
#define LED2_ON (GPIOC->ODR &= ~(0X01<<5))

#define LED3_OFF (GPIOC->ODR |= 0X01<<6)
#define LED3_ON (GPIOC->ODR &= ~(0X01<<6))

#define LED4_OFF (GPIOC->ODR |= 0X01<<7)
#define LED4_ON (GPIOC->ODR &= ~(0X01<<7))

#define LED_ALL_OFF (GPIOC->ODR |= 0X0F<<4)
#define LED_ALL_ON (GPIOC->ODR &= ~(0X0F<<4))



#define BEEP_OFF (GPIOE->ODR &= ~(0X01<<0))
#define BEEP_ON (GPIOE->ODR |= 0X01<<0)

#define led1 PCout(4)
#define led2 PCout(5)
#define led3 PCout(6)
#define led4 PCout(7)
#define beep PEout(0)

#define RL !PAin(12)
#define Avoid !PDin(13)
#define Voice !PDin(11)
#define Fire !PCin(9)

#define KEY1  (GPIOA->IDR & (0X01<<0))   //PA0
#define KEY2  !(GPIOE->IDR & (0X01<<2))
#define KEY3  !(GPIOE->IDR & (0X01<<3))
#define KEY4  !(GPIOE->IDR & (0X01<<4))


#define key1 PAin(0)
#define key2 !PEin(2)
#define key3 !PEin(3)
#define key4 !PEin(4)

void LED_Init(void);
void Delay_Nop_Us(u32 us);
void Delay_Nop_Ms(u32 ms);
void Buzzer_Init(void);
void Led_Run(u32 ms);
void Led_Rush(u32 ms);
void Led_Binary(u32 ms);
void Led_Breath(u32 us);
void Key_Init(void);
u8 Key_Scan(void);
void RL_Init(void);
void Avoid_Init(void);
void Voice_Init(void);
void Fire_Init(void);
void LED_Binary(u8 DATA);
#endif
