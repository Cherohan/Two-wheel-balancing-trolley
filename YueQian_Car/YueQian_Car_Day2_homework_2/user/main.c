#include "stm32f10x.h"                  // Device header
#include "LED.h"
#include "Sonic.h"
#include "Delay.h"

int main(void)
{
	Sonic_Init();
	LED_Init();
	
	SysTick -> LOAD = 72;
	
	while(1)
	{
		Sonic_active();
		
		if (Sonic_Distence() < 10.0)
		{
			LED1_OFF();
			LED2_OFF();
		}
		else
		{
			LED1_ON();
			LED2_ON();
		}
		
		Delay_ms(60);
	}
}
