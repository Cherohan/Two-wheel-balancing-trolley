#include "stm32f10x.h"                  // Device header
#include "LED.h"
#include "sonic.h"
#include "Delay.h"
//#include "usart_user.h"
#include "stdio.h"
//#include "Timer_Iqrn.h"
#include "TB6612FNG.h"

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
	//Usart1_Init();
	//Timer_Init();
	TB6612FNG_Init();
	printf("zha zha \r\n");
	
	while(1)
	{
		if (Sonic_distance() < 10.0)
		{
			GPIO_SetBits(GPIOB, GPIO_Pin_12 | GPIO_Pin_13);
			MotoForeward();
			MotoSpeed(100);
		}
		else
		{
			GPIO_ResetBits(GPIOB, GPIO_Pin_12 | GPIO_Pin_13);
			MotoReversal();
			MotoSpeed(30);
		}
		
		Delay_ms(100);
	}
}
