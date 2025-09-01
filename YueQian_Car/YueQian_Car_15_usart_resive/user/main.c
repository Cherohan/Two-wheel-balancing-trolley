#include "stm32f10x.h"                  // Device header
#include "LED.h"
#include "sonic.h"
#include "Delay.h"
#include "usart_user.h"
#include "stdio.h"
#include "TB6612FNG.h"
#include "encoder.h"

int SpeedShowLeft = 0;
int SpeedShowRight = 0;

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
	Encoder_Init();
	TB6612FNG_Init();
	
	while(1)
	{
//		if (Sonic_distance() < 10.0)
//		{
//			GPIO_SetBits(GPIOB, GPIO_Pin_12 | GPIO_Pin_13);
//			MotoSpeed(100);
//			SpeedShowLeft = TIM_GetCounter(TIM3);
//			SpeedShowRight = -(TIM_GetCounter(TIM4));
//			printf("%d    %d    \r\n", (short)SpeedShowLeft, (short)SpeedShowRight);
//			TIM_SetCounter(TIM3, 0);
//			TIM_SetCounter(TIM4, 0);
//		}
//		else
//		{
//			GPIO_ResetBits(GPIOB, GPIO_Pin_12 | GPIO_Pin_13);
//			MotoSpeed(-30);
//			SpeedShowLeft = (short)TIM_GetCounter(TIM3);
//			SpeedShowRight = -(short)(TIM_GetCounter(TIM4));
//			printf("%d    %d    \r\n", SpeedShowLeft, SpeedShowRight);
//			TIM_SetCounter(TIM3, 0);
//			TIM_SetCounter(TIM4, 0);
//		}
		
		if (USART_GetFlagStatus(USART1, USART_FLAG_RXNE) == 1)
		{
			int Data = USART_ReceiveData(USART1);
			USART_SendData(USART1, Data);
			
			if (Data == '1')
			{
				LED1_ON();
				LED2_ON();
			}
			else
			{
				LED1_OFF();
				LED2_OFF();
			}
		}
		
		Delay_ms(100);
	}
}
