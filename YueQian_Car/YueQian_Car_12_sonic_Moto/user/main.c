#include "stm32f10x.h"                  // Device header
#include "LED.h"
#include "sonic.h"
#include "Delay.h"
#include "TB6612FNG.h"

uint32_t sec = 0;

int main(void)
{
	LED_Init();
	Sonic_Init();
	TB6612FNG_Init();
	
	while(1)
	{
		if (Sonic_distance() < 10.0)
		{
			GPIO_SetBits(GPIOB, GPIO_Pin_12 | GPIO_Pin_13);

			MotoSpeed(8000);
		}
		else
		{
			GPIO_ResetBits(GPIOB, GPIO_Pin_12 | GPIO_Pin_13);

			MotoSpeed(-2020);
		}
		
		Delay_ms(100);
	}
}
