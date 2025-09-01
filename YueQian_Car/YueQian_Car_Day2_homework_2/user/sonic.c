#include "stm32f10x.h"                  // Device header
#include "Delay.h"

uint32_t high_time = 0;      // 用于存储高电平时间

void Sonic_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	GPIO_ResetBits(GPIOB, GPIO_Pin_8);
}

void Sonic_active(void)
{
	// PB8：Trig
	// PB9：Echo
	GPIO_SetBits(GPIOB, GPIO_Pin_8);
	Delay_us(10);
	GPIO_ResetBits(GPIOB, GPIO_Pin_8);
}

float Sonic_Distence(void)
{
	if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_9) == 1)
	{
		SysTick -> VAL = 0;
		SysTick -> CTRL |= 0x1; // 开启嘀嗒定时器
		while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_9) == 1);
		high_time = SysTick -> VAL;
		if (high_time > SysTick -> LOAD) 
		{
			high_time = SysTick -> LOAD - (high_time % SysTick -> LOAD);
		}
		high_time = SysTick -> LOAD - high_time;
		
	}
	
	return (high_time * 0.340) / 2000;
}
