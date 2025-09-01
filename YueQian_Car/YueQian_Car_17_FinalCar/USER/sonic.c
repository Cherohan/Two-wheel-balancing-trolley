#include "stm32f10x.h"                  // Device header
#include "delay.h"

int time = 0;

void Sonic_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
}

float Sonic_distance(void)
{
	GPIO_ResetBits(GPIOB, GPIO_Pin_8);
	GPIO_SetBits(GPIOB, GPIO_Pin_8);
	delay_us(15);
	GPIO_ResetBits(GPIOB, GPIO_Pin_8);
	
	while(1)
	{
		if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_9)==1)
		{
			break;
		}
	}
	//开始计时
	time = 0;
	while(1)
	{
		time++;
		delay_us(1);
		if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_9)==0)
		{
			break;
		}
	}

	
//	while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_9) == 1)
//	{
//		time++; // 单位1微妙的计时
//		Delay_us(1);
//	}
	
	return (time / 1000000.0 * 340 / 2 * 100);
}
