#include "stm32f10x.h"                  // Device header
#include "led.h"

void led_init(void)
{
	/******标准库*******************************************/		
	/*1.开启时钟GPIOB*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	/*2.GPIOB配置位开漏输出*/
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_OD;//开漏模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13;//pin12
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;//50MHZ
	
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	/*3.输出寄存器写0*/
	//GPIO_ResetBits(GPIOB, GPIO_Pin_12);
	//GPIO_ResetBits(GPIOB, GPIO_Pin_12 | GPIO_Pin_13);
	GPIO_SetBits(GPIOB, GPIO_Pin_12 | GPIO_Pin_13);
}
