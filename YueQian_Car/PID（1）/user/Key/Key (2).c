#include "stm32f10x.h"
#include "Key.h"

void Key_init(void)
{
	//开启时钟GPIOB
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	//GPIOB的14口配置为上拉输入模式
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_14 | GPIO_Pin_15;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	//初始化GPIO_InitStruct
	GPIO_Init(GPIOB, &GPIO_InitStruct);
}
