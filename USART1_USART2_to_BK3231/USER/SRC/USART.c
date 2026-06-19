#include "USART.h"

/* USART1 RX ring buffer (interrupt-driven, no data loss) */
#define RX1_BUF_SIZE  256
static volatile u8  rx1_buf[RX1_BUF_SIZE];
static volatile u16 rx1_head = 0;
static volatile u16 rx1_tail = 0;

/*
 * USART1 RX interrupt handler.
 * Reads DR immediately when a byte arrives, stores into ring buffer.
 */
void USART1_IRQHandler(void)
{
	// RXNE: receive data register not empty
	if (USART1->SR & (0X01 << 5))
	{
		u8 ch = USART1->DR;
		u16 next = (rx1_head + 1) & (RX1_BUF_SIZE - 1);
		if (next != rx1_tail)  // not full
		{
			rx1_buf[rx1_head] = ch;
			rx1_head = next;
		}
	}

	// Clear ORE (overrun error) if set
	if (USART1->SR & (0X01 << 3))
	{
		(void)USART1->DR;
		(void)USART1->SR;
	}
}

/*
 * USART1 basic configuration flow:
 *   PA9  - TX
 *   PA10 - RX
 *
 * 1. GPIO init: RCC_AHB1ENR, MODER=AF, OTYPER=PP, OSPEEDR=Fast, PUPDR=NOPULL
 * 2. AF mapping: PA9/PA10 → AF7
 * 3. USART init: RCC_APB2ENR, CR1 (8bit, no parity, TX/RX en), CR2 (1 stop)
 * 4. Baud rate: BRR = integer<<4 | fraction
 * 5. Enable USART
 *
 * Send byte: wait TXE (SR.7), write DR
 * Recv byte: wait RXNE (SR.5), read DR
 */
void USART1_Init(u32 Bau)
{
	/* GPIO init and AF mapping */
	RCC->AHB1ENR |= 1<<0;                         // Enable GPIOA clock

	GPIOA->MODER   &= ~(0X0F<<18);                 // Clear PA9/PA10 mode
	GPIOA->MODER   |= 0X0A<<18;                    // PA9/PA10 → AF mode
	GPIOA->OTYPER  &= ~(0X01<<9);                  // PA9 push-pull
	GPIOA->OSPEEDR &= ~(0X03<<18);                 // PA9 high speed
	GPIOA->PUPDR   &= ~(0X0F<<18);                 // PA9/PA10 no pull
	GPIOA->AFR[1]  &= ~(0XFF<<4);                  // Clear PA9/PA10 AF
	GPIOA->AFR[1]  |= 0X77<<4;                     // PA9/PA10 → AF7

	/* USART config */
	RCC->APB2ENR |= 0X01<<4;                       // Enable USART1 clock

	// CR1
	USART1->CR1 &= ~(0X01<<15);                    // Oversampling 16x
	USART1->CR1 &= ~(0X01<<13);                    // UE disabled (will enable later)
	USART1->CR1 &= ~(0X01<<12);                    // Word length 8 bits
	USART1->CR1 &= ~(0X01<<10);                    // Parity disabled
	USART1->CR1 |= 0X01<<3;                        // TX enable
	USART1->CR1 |= 0X01<<2;                        // RX enable
	USART1->CR1 &= ~(0X01<<0);                     // Mute disabled

	// CR2
	USART1->CR2 &= ~(0X03<<12);                    // 1 stop bit

	// Baud rate: fCK / (16 * Baud)
	float BaudRate = 84000000.0f / (16.0f * Bau);
	u16 BauInt = (u16)BaudRate;
	u8 BauFloat = (u8)((BaudRate - BauInt) * 16.0f + 0.5f);
	USART1->BRR = (BauInt<<4) | BauFloat;

	// Enable RXNE interrupt for ring-buffer reception
	USART1->CR1 |= 0X01<<5;                        // RXNEIE: RX not empty interrupt enable

	// NVIC setup
	NVIC_InitTypeDef NVIC_InitStruct = {0};
	NVIC_InitStruct.NVIC_IRQChannel = USART1_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStruct);

	USART1->CR1 |= 0X01<<13;                       // Enable USART
}


void USART1_SendByte(u8 Byte)
{
	while (!(USART1->SR & (0X01<<7)));             // Wait TXE
	USART1->DR = Byte;
}


// Send a null-terminated string
void USART1_SendString(char *str)
{
	while (*str)
	{
		USART1_SendByte(*str++);
	}
}

// printf() support via USART1 (requires Use MicroLIB)
/******************** printf support start ********************/
#if 1
	#pragma import(__use_no_semihosting)
	struct __FILE
	{
		int handle;
	};

	FILE __stdout;

	void _sys_exit(int x)
	{
		x = x;
	}

	void _ttywrch(int ch)
	{
		ch = ch;
	}

	// Redirect fputc to USART1
	int fputc(int ch, FILE *f)
	{
		while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
		USART_SendData(USART1, ch);
		return ch;
	}
/******************** printf support end ********************/
#endif

// Receive one byte (blocking)
u8 USART1_ReceiveByte(void)
{
	while (!(USART1->SR & (0X01<<5)));             // Wait RXNE
	u8 data = USART1->DR;
	return data;
}

// Receive a string until '\n' or '#' (blocking)
void USART1_ReceiveString(char *str)
{
	while (1)
	{
		while (!(USART1->SR & (0X01<<5)));         // Wait RXNE
		*str++ = USART1->DR;
		if (*(str-1) == '\n') break;
		else if (*(str-1) == '#') break;
	}
}

/*
 * Flush (clear) the USART1 RX ring buffer.
 */
void USART1_RxBuffer_Flush(void)
{
	rx1_tail = rx1_head;
}

/*
 * Read all available data from the USART1 RX ring buffer into str.
 * Non-blocking — returns immediately if buffer is empty.
 * Skips \r, keeps \n as line terminator.
 * Always null-terminates str.
 * Returns number of bytes read.
 */
u16 USART1_RxBuffer_ReadString(char *str, u16 maxLen)
{
	u16 i = 0;
	while (i < maxLen - 1)
	{
		u8 ch;
		if (rx1_head == rx1_tail) break;           // empty
		ch = rx1_buf[rx1_tail];
		rx1_tail = (rx1_tail + 1) & (RX1_BUF_SIZE - 1);
		// Skip \r, keep \n and everything else
		if (ch == '\r') continue;
		str[i++] = ch;
	}
	str[i] = '\0';
	return i;
}
