#include "stm32f10x.h"                  // Device header
#include "led.h"
#include "delay.h"
#include "hcsr04.h"
#include "usart.h"
#include "stdio.h"
#include "tim.h"


//printf重定向
int fputc(int ch, FILE *F)
{
	USART_SendData(USART1, ch);
	while(1)
	{
		if(USART_GetFlagStatus(USART1, USART_FLAG_TXE) == 1)
		{
			/*TXE为1，则表示发送数据寄存器为空，那CPU有可以写一个新的数据
			给串口1了*/
			break;
		}
	}
	return ch;
}

int main()
{

	led_init();
	usart1_init();
	printf("ABC");
	//tim2_init();
	tyra_init();
	   

	Set_tyre1_PWM(-2000);
	Set_tyre2_PWM(-2000);
	
	
	while(1)
	{
		
	}

}
