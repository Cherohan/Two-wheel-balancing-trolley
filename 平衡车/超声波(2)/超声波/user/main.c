#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "Led.h"
#include "Key.h"
#include "Sonic.h"
int main()
{	
	Led_init();
	Key_init();
	Sonic_init();
	
	while(1)
	{
		if(Sonic_distance()<10.0)
		{
			Led1_off();
			Led2_off();
		}
		else
		{
			Led1_on();
			Led2_on();
		}
		Delay_ms(100);
	}
}

