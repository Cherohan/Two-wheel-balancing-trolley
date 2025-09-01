#include "stm32f10x.h"                  // Device header
#include "LED.h"
#include "sonic.h"
#include "Delay.h"
#include "usart_user.h"
#include "stdio.h"

int fputc(int ch, FILE *F)
{
	USART_SendData(USART1, ch);
	while(USART_GetFlagStatus(USART1, USART_FLAG_TXE) != 1);
	
	return ch;
}

int main(void)
{
	LED_Init();
	Sonic_Init();
	Usart1_Init();
	printf("zha zha \r\n");                                                                  
	
	while(1)
	{
		if (Sonic_distance() < 10.0)
		{
			GPIO_SetBits(GPIOB, GPIO_Pin_12 | GPIO_Pin_13);
		}
		else
		{
			GPIO_ResetBits(GPIOB, GPIO_Pin_12 | GPIO_Pin_13);
		}
		
		Delay_ms(100);
	}
}
