#include "GPIO.h"

/*************
函数作用：灯的初始化
函数参数：无
函数返回值：无
注意：
*************/
void LED_Init(void)
{
	/*
			1.看原理图查引脚，比如LED1链接到PC4
			2.看数据手册，知道C分组GPIO控制器在哪个总线下  AHB1
			3.看中文参考手册，找到RCC（时钟控制），找到AHB1使能寄存器找到C时钟所对应的位置一     开时钟
			4.在中文参考手册中找到GPIO（I/O）的寄存器
	       模式寄存器（输出）、输出模式寄存器（推挽）、上下拉寄存器（无上下拉）、速度寄存器（随便）
	    5.IO口一个初始电平状态
	    6.控制odr寄存器输出电平控制灯
			
			
	*/
	
//	RCC->AHB1ENR|= 0X01<<2;
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE);
	
	//   xxxx_Init 
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;//输出
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;//推挽
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7;//引脚 
	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;//无上下拉
	GPIO_InitStruct.GPIO_Speed = GPIO_Fast_Speed;//速度
	GPIO_Init(GPIOC,&GPIO_InitStruct);
	
	GPIOC->ODR |= 0X0F<<4;//将GPIOC_ODR寄存器4位置一
	
	
	
//	RCC->AHB1ENR |= 0X01<<2;//将RCC_AHB1ENR寄存器的2位置1
//	
//	//将PC4-7设置为通用输出模式
//	GPIOC->MODER &= ~(0XFF<<8);//将8-15位写0
//	GPIOC->MODER |= 0X55<<8;//PC4-7 设置为输出
//	
//	//将PC4-7设置为输出推挽模式
//	GPIOC->OTYPER &= ~(0X0F<<4);//将GPIOC_OTYPER寄存器的4-7位置0
//	
//	//将PC4-7的输出速度设置为最高速80-100Mhz
//	GPIOC->OSPEEDR &= ~(0XFF<<8);//将8-15位写0
//	GPIOC->OSPEEDR |= (0XAA<<8);//将GPIOC_OSPEEDR寄存器的8-15位置1
//	
//	//将PC4-7设置为无上下拉
//	GPIOC->PUPDR &= ~(0XFF<<8);//将GPIOC_PUPDR寄存器的8-15位置0
//	
//	//灯的初始状态为灭
//	GPIOC->ODR |= 0X0F<<4;//将GPIOC_ODR寄存器4位置一
}

/*************
函数作用：蜂鸣器的初始化
函数参数：无
函数返回值：无
注意：
*************/
void Buzzer_Init(void)
{
	
	
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE,ENABLE);
	
	//   xxxx_Init 
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;//输出
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;//推挽
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;//引脚 
	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;//无上下拉
	GPIO_InitStruct.GPIO_Speed = GPIO_Fast_Speed;//速度
	GPIO_Init(GPIOE,&GPIO_InitStruct);
	BEEP_OFF;
	
	
//	//开启GPIOE时钟
//    RCC->AHB1ENR |= 0X01<<4;//将RCC_AHB1ENR寄存器的4位置1

//	//将PE0设置为通用输出模式
//	GPIOE->MODER &= ~(0X03<<0);//将GPIOE_MODER寄存器的0-1位写0
//	GPIOE->MODER |= 0X01<<0;//PE0 设置为输出

//	//将PE0设置为输出推挽模式
//	GPIOE->OTYPER &= ~(0X01<<0);//将GPIOE_OTYPER寄存器的0位置0

//	//将PE0的输出速度设置为低速
//	GPIOE->OSPEEDR &= ~(0X03<<0);//将GPIOE_OSPEEDR寄存器的0-1位写0

//	//将PE0设置为无上下拉
//	GPIOE->PUPDR &= ~(0X03<<0);//将GPIOE_PUPDR寄存器的0-1位写0

//	//蜂鸣器的初始状态为关闭
//	BEEP_OFF;
}



/*************
函数作用：空指令微秒级延时
函数参数：us  想要延时的时间（us）
函数返回值：
注意：
*************/
void Delay_Nop_Us(u32 us)
{
	while(us--)
	{
		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
	}
	
}

/*************
函数作用：空指令毫秒级延时
函数参数：
函数返回值：
注意：
*************/
void Delay_Nop_Ms(u32 ms)
{
	while(ms--)
	{
		for(u16 i = 0;i<1000;i++)
		{
			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
			__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
		}
	}
	
}

//作业：   流水灯    跑马灯   呼吸灯   二进制灯        上电之后，蜂鸣器响一下
/*************
函数作用：流水灯
函数参数：
函数返回值：
注意：
*************/
void Led_Run(u32 ms)
{
	static u16 cnt = 0;
	cnt++;
	Delay_Nop_Ms(1);

	if(cnt <= ms ) LED_ALL_OFF;
	else if(cnt <=2*ms) LED1_ON;
	else if(cnt <=3*ms) LED2_ON;
	else if(cnt <=4*ms) LED3_ON;
	else if(cnt <=5*ms) LED4_ON;
	else if(cnt <=6*ms) LED1_OFF;
	else if(cnt <=7*ms) LED2_OFF;
	else if(cnt <=8*ms) LED3_OFF;
	else if(cnt <=9*ms) LED4_OFF;
	else cnt = 0;
 	// LED_ALL_OFF;
	// Delay_Nop_Ms(ms);
	// LED1_ON;
	// Delay_Nop_Ms(ms);
	// LED2_ON;
	// Delay_Nop_Ms(ms);
	// LED3_ON;
	// Delay_Nop_Ms(ms);
	// LED4_ON;
	// Delay_Nop_Ms(ms);
	// LED1_OFF;
	// Delay_Nop_Ms(ms);
	// LED2_OFF;
	// Delay_Nop_Ms(ms);
	// LED3_OFF;
	// Delay_Nop_Ms(ms);
	// LED4_OFF;
	// Delay_Nop_Ms(ms);
}


/*************
 * 函数作用：跑马灯
 * 函数参数：ms
 * 函数返回值：
 * 注意：
 ************/
void Led_Rush(u32 ms)
{
	static u16 cnt = 0;
	cnt++;
	Delay_Nop_Ms(1);
	if(cnt <= ms ) LED_ALL_OFF;
	else if(cnt <=2*ms) LED1_ON;
	else if(cnt <=3*ms) LED2_ON;
	else if(cnt <=4*ms) 
	{
		LED3_ON;
		LED1_OFF;

	}
	else if(cnt <=5*ms)
	{
		LED4_ON;
		LED2_OFF;
	}
	else if(cnt <=6*ms) LED3_OFF;
	else if(cnt <=7*ms) LED4_OFF;
	else cnt = 0;
	// LED_ALL_OFF;
	// Delay_Nop_Ms(ms);
	// LED1_ON;
	// Delay_Nop_Ms(ms);
	// LED2_ON;
	// Delay_Nop_Ms(ms);
	// LED3_ON;
	// LED1_OFF;
	// Delay_Nop_Ms(ms);
	// LED4_ON;
	// LED2_OFF;
	// Delay_Nop_Ms(ms);
	// LED3_OFF;
	// Delay_Nop_Ms(ms);
	// LED4_OFF;
	// Delay_Nop_Ms(ms);
}

/*************
 * 函数作用：二进制灯
 * 函数参数：ms
 * 函数返回值：
 * 注意：
 * ************/
void LED_Binary(u8 DATA)
{
	if(DATA & 0x01) LED4_ON;
	else LED4_OFF;
	if(DATA & 0x02) LED3_ON;
	else LED3_OFF;
	if(DATA & 0x04) LED2_ON;
	else LED2_OFF;
	if(DATA & 0x08) LED1_ON;
	else LED1_OFF;
}


void Led_Binary(u32 ms)
{
    static u8 cnt = 0;
	static u8 i = 0;
	i++;
	Delay_Nop_Ms(1);
	if(i>ms)
	{
		i = 0;
		cnt++;
		if(cnt> 0x0f) cnt = 0;
	}
	
	// Delay_Nop_Ms(1);


	if(cnt & 0x01) LED4_ON;
	else LED4_OFF;
	if(cnt & 0x02) LED3_ON;
	else LED3_OFF;
	if(cnt & 0x04) LED2_ON;
	else LED2_OFF;
	if(cnt & 0x08) LED1_ON;
	else LED1_OFF;


	// static u8 cnt = 0;
    // static u8 i = 0;
    // i++;
	// Delay_Nop_Ms(1);
    // if (i > ms)
    // {
    //     i = 0;
    //     cnt++;
    //     if (cnt > 0x0f)
    //         cnt = 0;

    //     if (cnt & 0x01)
    //         LED4_ON;
    //     else
    //         LED4_OFF;
    //     if (cnt & 0x02)
    //         LED3_ON;
    //     else
    //         LED3_OFF;
    //     if (cnt & 0x04)
    //         LED2_ON;
    //     else
    //         LED2_OFF;
    //     if (cnt & 0x08)
    //         LED1_ON;
    //     else
    //         LED1_OFF;
    // }
}

/*************
 * 函数作用：呼吸灯
 * 函数参数：ms
 * 函数返回值：
 * 注意：
 * ************/
void Led_Breath(u32 us)
{
	// for(u16 i = 0;i<=us;i++)
	// {
		// LED_ALL_ON;
		// Delay_Nop_Us(i);
		// LED_ALL_OFF;
		// Delay_Nop_Us(us-i);
	// }
	// for(u16 i = 0;i<=us;i++)
	// {
		// LED_ALL_ON;
		// Delay_Nop_Us(us-i);
		// LED_ALL_OFF;
		// Delay_Nop_Us(i);
	// }
	static u16 cnt = 0;
	static u16 flag = 0;
	if(flag == 0) cnt++;
	else cnt--;
	if(cnt >= us) flag = 1;
	else if(cnt == 0) flag = 0;

	LED_ALL_ON;
	Delay_Nop_Us(cnt);
	LED_ALL_OFF;
	Delay_Nop_Us(us-cnt);

}


/*
配置按键：

1.先要在原理图中确认好按键的IO口，  KEY1  -- PA0
2.开启GPIOA的时钟   通过数据手册19页   框图   GPIOA控制器位于AHB1总线    
中文参考手册中查找 RCC  RCC  AHB1 使能寄存器  RCC_AHB1ENR

3. 配置IO口模式  输入 模式   GPIO相关的章节内部的寄存器中

4.配置上下拉

*/

void Key_Init(void)
{
//    RCC->AHB1ENR |= (0X01<<0)|(0X01<<4);  //使能GPIOA的时钟

//    GPIOA->MODER &= ~(0X03<<0);  //清除PA0的位2位1  00  输入模式

//    GPIOA->PUPDR &= ~(0X03<<0);  //清除PA0的位2位1  00  无上下拉

//	GPIOE->MODER &= ~(0X3F<<4);//PE2~PE3  输入模式

//	GPIOE->PUPDR &= ~(0X3F<<4);//PE2~PE3  无上下拉
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE|RCC_AHB1Periph_GPIOA,ENABLE);
	
	//   xxxx_Init 
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN;//输入
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;//引脚 
	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;//无上下拉
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4;//引脚 
	GPIO_Init(GPIOE,&GPIO_InitStruct);
}


/*************
 * 函数作用：按键扫描函数
 * 函数参数：
 * 函数返回值：
 * 注意：
 * ************/
u8 Key_Scan(void)
{
	static u8 key_flag = 0;
	u8 key_num = 0;
    if((KEY1 || KEY2 || KEY3 || KEY4) && !key_flag)
	{
		key_flag = 1;
		Delay_Nop_Ms(20);
		if(KEY1) key_num = 1;
		else if(KEY2) key_num = 2;
		else if(KEY3) key_num = 3;
		else if(KEY4) key_num = 4;
	}
	if(!KEY1 && !KEY2 && !KEY3 && !KEY4) key_flag = 0;
	return key_num;
}


//  感声元件   PD11   避障模块   PD13     光敏元件   PA12
void RL_Init(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN;//输入
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_12;//引脚 
	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;//无上下拉
	GPIO_Init(GPIOA,&GPIO_InitStruct);
}

void Voice_Init(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN;//输入
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11;//引脚 
	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;//无上下拉
	GPIO_Init(GPIOD,&GPIO_InitStruct);
}

void Avoid_Init(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN;//输入
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_13;//引脚 
	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;//无上下拉
	GPIO_Init(GPIOD,&GPIO_InitStruct);
}

//火焰检测   PA9
void Fire_Init(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN;//输入
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;//引脚 
	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;//无上下拉
	GPIO_Init(GPIOC,&GPIO_InitStruct);
}

