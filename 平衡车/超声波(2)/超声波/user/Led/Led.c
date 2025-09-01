#include "stm32f10x.h"
#include "Led.h"

void Led_init(void)
{
	//开启时钟GPIOB
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	//GPIOB的12、13口配置为开漏输出
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_OD;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	//初始化GPIO_InitStruct
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	//置0
	GPIO_SetBits(GPIOB ,GPIO_Pin_12 | GPIO_Pin_13);
}

void Led1_on(void)
{
	GPIO_ResetBits(GPIOB ,GPIO_Pin_12);
}

void Led1_off(void)
{
	GPIO_SetBits(GPIOB ,GPIO_Pin_12);
}

void Led2_on(void)
{
	GPIO_ResetBits(GPIOB ,GPIO_Pin_13);
}

void Led2_off(void)
{
	GPIO_SetBits(GPIOB ,GPIO_Pin_13);
}

