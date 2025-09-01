#include "stm32f10x.h"                  // Device header
#include "hcsr04.h"
#include "delay.h"
void hcsr04_init(void)
{
	/*1.开启时钟GPIOB*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	/*2.GPIOB配置位开漏输出*/
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;//推挽模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_8;//pin8
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;//50MHZ
	
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;//输入模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;//pin8
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;//50MHZ
	
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	
}
float Get_distance(void)
{
	/*1.产生触发信号*/
	GPIO_ResetBits(GPIOB, GPIO_Pin_8);
	GPIO_SetBits(GPIOB, GPIO_Pin_8);
	delay_us(15);
	GPIO_ResetBits(GPIOB, GPIO_Pin_8);
	/*2.等待回响高电平的出现*/
	while(1)
	{
		if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_9) == 1)
		{
			/*3.高电平已经到来，不用在等了要开始计时了*/
			break;
		}
	}
	/*4.高电平已经到来，要开始计时了*/
	int time = 0;
	/*5.单位为US的计时器*/
	while(1)
	{
		time++;
		delay_us(1);
		if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_9) == 0)
		{
			/*6.高电平结束不用计时了*/
			break;
		}
	}
	float distsnce = time * 340 * 100 / 1000000.0 / 2;//厘米
	return distsnce; 
	
}
