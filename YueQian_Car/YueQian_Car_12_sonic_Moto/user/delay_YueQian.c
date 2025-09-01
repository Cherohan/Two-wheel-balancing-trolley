#include "stm32f10x.h"                  // Device header

void delay_us(int nms)
{
	SysTick -> VAL = 0;
	SysTick -> LOAD = 9 * nms; // 经过硬件电路，滴答定时器的时钟频率为9MHz, 9 * (1 / 9MHz) = 1us
	SysTick -> CTRL |= 0x1; // 开启嘀嗒定时器
	
	while((SysTick -> CTRL & 0x00010000) == 0); // 等待COUNTFLAG位为1		
}

void delay_ms(int nms)
{
	while(nms--)
	{
		delay_us(1000);
	}
}
