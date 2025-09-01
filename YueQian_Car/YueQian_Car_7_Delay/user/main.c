#include "stm32f10x.h"                  // Device header
#include "LED.h"
#include "Key.h"
#include "delay_YueQian.h"

int main(void)
{
	LED_Init();
	Key_Init();
	
	LED1_OFF();
	LED2_ON();
	
	while(1)
	{
		LED1_ON();
		delay_ms(500);
		LED1_OFF();
		LED2_ON();
		delay_ms(500);
		LED2_OFF();
	}
}
