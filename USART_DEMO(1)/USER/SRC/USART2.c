#include "USART2.h"

/* USART2 RX ring buffer (interrupt-driven, no data loss) */
#define RX_BUF_SIZE  256
static volatile u8  rx_buf[RX_BUF_SIZE];
static volatile u16 rx_head = 0;
static volatile u16 rx_tail = 0;

/*
 * USART2 RX interrupt handler.
 * Reads DR immediately when a byte arrives, stores into ring buffer.
 * Never loses bytes due to polling latency.
 *//*
 * 串口2接收中断处理函数。
 * 字节到达时立即读取数据寄存器，并存入环形缓冲区。
 * 不会因轮询延迟导致数据丢失。
 */
void USART2_IRQHandler(void)
{
	// RXNE: receive data register not empty
	if (USART2->SR & (0X01 << 5))
	{
		u8 ch = USART2->DR;
		u16 next = (rx_head + 1) & (RX_BUF_SIZE - 1);
		if (next != rx_tail)  // not full
		{
			rx_buf[rx_head] = ch;
			rx_head = next;
		}
		// If full, byte is silently dropped (buffer size is enough for AT responses)
	}

	// Clear ORE (overrun error) if set — shouldn't happen with ISR but be safe
	if (USART2->SR & (0X01 << 3))
	{
		(void)USART2->DR;
		(void)USART2->SR;
	}
}


void USART2_Init(u32 Bau)
{
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);

	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3;
	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Fast_Speed;
	GPIO_Init(GPIOA, &GPIO_InitStruct);

	GPIO_PinAFConfig(GPIOA, GPIO_PinSource2, GPIO_AF_USART2);
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource3, GPIO_AF_USART2);

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
	USART_InitTypeDef USART_InitStruct = {0};
	USART_InitStruct.USART_BaudRate = Bau;
	USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	USART_InitStruct.USART_Parity = USART_Parity_No;
	USART_InitStruct.USART_StopBits = USART_StopBits_1;
	USART_InitStruct.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART2, &USART_InitStruct);

	// Enable RXNE interrupt
	USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);

	// NVIC setup
	NVIC_InitTypeDef NVIC_InitStruct = {0};
	NVIC_InitStruct.NVIC_IRQChannel = USART2_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStruct);

	USART_Cmd(USART2, ENABLE);
}


void USART2_SendByte(u8 Byte)
{
	while (!(USART2->SR & (0X01 << 7)));  // wait TXE
	USART2->DR = Byte;
}


void USART2_SendString(char *str)
{
	while (*str)
	{
		USART2_SendByte(*str++);
	}
}


/*
 * Read one byte from the RX ring buffer.
 * Returns 1 and sets *ch if data was available, 0 if buffer is empty.
 */
/*
 * 从接收环形缓冲区读取一个字节。
 * 若存在可用数据则返回1并赋值*ch，缓冲区为空时返回0。
 */
u8 USART2_RxBuffer_Read(u8 *ch)
{
	if (rx_head == rx_tail) return 0;  // empty
	*ch = rx_buf[rx_tail];
	rx_tail = (rx_tail + 1) & (RX_BUF_SIZE - 1);
	return 1;
}


/*
 * Read all available data from the RX ring buffer into str.
 * Stops when buffer is empty or maxLen-1 bytes have been read.
 * Always null-terminates str.
 * Returns number of bytes read.
 */
/*
 * 从接收环形缓冲区读取所有可用数据至字符串。
 * 缓冲区为空或已读取maxLen-1字节时停止读取。
 * 字符串末尾始终添加空终止符。
 * 返回已读取的字节数量。
 */
u16 USART2_RxBuffer_ReadString(char *str, u16 maxLen)
{
	u16 i = 0;
	while (i < maxLen - 1)
	{
		u8 ch;
		if (!USART2_RxBuffer_Read(&ch)) break;
		// Skip \r, keep \n
		if (ch == '\r') continue;
		str[i++] = ch;
	}
	str[i] = '\0';
	return i;
}


/*
 * Flush (clear) the RX ring buffer.
 * Call before sending a command to discard any stale data.
 *//*
 * 刷新（清空）接收环形缓冲区。
 * 发送指令前调用本函数，丢弃所有旧有无效数据。
 */
void USART2_RxBuffer_Flush(void)
{
	rx_tail = rx_head;
}
