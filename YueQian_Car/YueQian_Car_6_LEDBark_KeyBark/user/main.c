#include "stm32f10x.h"                  // Device header
#include "LED.h"
#include "Key.h"

int main(void)
{
	LED_Init();
	Key_Init();
	
	LED1_OFF();
	LED2_ON();
	
	while(1)
	{
		if (KeyGet() == 1)
		{
			LED1_Turn();
			LED2_Turn();
		}
	}
}
