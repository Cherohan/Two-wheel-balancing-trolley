#include "stm32f10x.h"                  // Device header
#include "delay.h"

void LED_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_5; // GPIO_Pin_15为蜂鸣器输出引脚
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
}

void LED1_ON(void)
{
	GPIO_ResetBits(GPIOB, GPIO_Pin_12);
}

void LED1_OFF(void)
{
	GPIO_SetBits(GPIOB, GPIO_Pin_12);
}

void LED2_ON(void)
{
	GPIO_ResetBits(GPIOB, GPIO_Pin_13);
}

void LED2_OFF(void)
{
	GPIO_SetBits(GPIOB, GPIO_Pin_13);
}

void LED1_Turn(void)
{
	if (GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_13) == 0)
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_13);
	}
	else if (GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_13) == 1)
	{
		GPIO_ResetBits(GPIOB, GPIO_Pin_13);
	}
}

void LED2_Turn(void)
{
	if (GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_12) == 0)
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_12);
	}
	else if (GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_12) == 1)
	{
		GPIO_ResetBits(GPIOB, GPIO_Pin_12);
	}
}

void Buzzer(void)
{
	GPIO_SetBits(GPIOB, GPIO_Pin_5);
	delay_ms(500);
	GPIO_ResetBits(GPIOB, GPIO_Pin_5);
}
