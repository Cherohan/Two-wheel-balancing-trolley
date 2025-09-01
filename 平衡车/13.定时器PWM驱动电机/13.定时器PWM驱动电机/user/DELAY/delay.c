#include "stm32f10x.h"                  // Device header
#include "delay.h"

void delay_us(int nus)
{
	SysTick->VAL = 0;/*清除计数器标志*/
	SysTick->LOAD = 9 * nus;/*表示计数器从9开始往下计数*/
	SysTick->CTRL |= 0x1;/*开启嘀嗒定时器*/ 
	//while((SysTick -> CTRL & 0x00010000) == 0x00000000);
	while(1)
	{
		/*等待嘀嗒定时器计数到0*/
		if((SysTick -> CTRL & 0x00010000) == 0x00000000)
		{
		}
		else
		{
			break;
		}
		/*
		0000 0000 0000 0001 0000 0000 0000 0000 
		0x00010000
    判断1101的位2是否是1.
		假如是1的话
				 1101
       & 0100
		     0100
		假如是0的话
				 1001
       & 0100
		     0000
		判断某位是否位1，则给该位与上1，其他位与上0，如果最后的结果
		全为0，则表示该位为0，否则为1.
		*/		
	}
}

void delay_ms(int nms)
{
	while(nms--)
	{
		delay_us(1000);
	}
}

