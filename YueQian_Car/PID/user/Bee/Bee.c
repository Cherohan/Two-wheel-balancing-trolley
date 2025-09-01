#include "stm32f10x.h"
#include "Bee.h"
#include "Delay.h"

void Bee_init(void)
{
	//开启时钟GPIOB
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	//GPIOB的5口配置为推挽输出
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_5;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	//初始化GPIO_InitStruct
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	//置0
	GPIO_ResetBits(GPIOB ,GPIO_Pin_5);
}

void Bee_on(void)
{
	GPIO_SetBits(GPIOB ,GPIO_Pin_5);
}

void Bee_off(void)
{
	GPIO_ResetBits(GPIOB ,GPIO_Pin_5);
}
