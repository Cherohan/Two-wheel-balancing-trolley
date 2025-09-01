#include "stm32f10x.h"                  // Device header
#include "stdio.h"
#include "Delay.h"
#include "Led.h"
#include "Key.h"
#include "Sonic.h"
#include "Time.h"
#include "Tb6612.h"
#include "Encoder.h"
#include "Bee.h"
#include "PID.h"
#include "mpu6050.h"

float pitch, roll, yaw; 	
short aacx, aacy, aacz;	    
short gyrox, gyroy, gyroz;	
int encoder_a, encoder_b;
int pwm_a, pwm_b;
int Data=0;
uint32_t sec=0;

int fputc(int ch, FILE *F)
{
	USART_SendData(USART1, ch);
	while(1)
	{
		if(USART_GetFlagStatus(USART1, USART_FLAG_TXE) == 1)
		{
			break;
		}
	}
	return ch;
}

int main(void)
{	
	MPU_Init();
	Bee_init();
	Led_init();
	Sonic_init();
	Usart1_init();
	tb6612_init();
	Encoder_Init_A();
	Encoder_Init_B();
	TIMER_Init();

	while(mpu_dmp_init());
	Led1_on();

	while(1)
	{
		if(Sonic_distance()<5)
		{
			Data = '0';
			Bee_on();
		}
		else
		{
			Bee_off();
		}
		if(sec<1000)
		{
			sec++;
			Led2_off();
		}
		else if(sec<2000)
		{
			sec++;
			Led2_on();
		}
		else
		{
			sec=0;
		}
	}
}

void TIM1_UP_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM1, TIM_IT_Update) != RESET)
	{
		if(mpu_dmp_get_data(&pitch,&roll,&yaw)==0)
		{
			MPU_Get_Accelerometer(&aacx,&aacy,&aacz);
			MPU_Get_Gyroscope(&gyrox,&gyroy,&gyroz);
			
			encoder_a = (short)TIM_GetCounter(TIM3);
			encoder_b = -(short)TIM_GetCounter(TIM4);
			TIM_SetCounter(TIM3, 0);
			TIM_SetCounter(TIM4, 0);
			//6Ҁޓ˕
			if (USART_GetFlagStatus(USART1, USART_FLAG_RXNE) == 1)
			{
				Data = USART_ReceiveData(USART1);
				USART_SendData(USART1, Data);
			}
			//
			if (Data == '0') //ֹͣ
			{
				pwm_a = Angle_PD(roll, gyrox) + Speed_PI(encoder_a, encoder_b);
				pwm_b = Angle_PD(roll, gyrox) + Speed_PI(encoder_a, encoder_b);
			}
			else if (Data == '1') //ǰ޸
			{
				pwm_a = Angle_PD(roll, gyrox) + Speed_PI_Max(encoder_a, encoder_b, 20);
				pwm_b = Angle_PD(roll, gyrox) + Speed_PI_Max(encoder_a, encoder_b, 20);
			}
			else if (Data == '2') //۳΋
			{
				pwm_a = Angle_PD(roll, gyrox) + Speed_PI_Max(encoder_a, encoder_b, -20);
				pwm_b = Angle_PD(roll, gyrox) + Speed_PI_Max(encoder_a, encoder_b, -20);
			}
			else if (Data == '3') //سת
			{
				pwm_a = Angle_PD(roll, gyrox) + Speed_PI(encoder_a, encoder_b) + Turn_PD(yaw, gyroz);
				pwm_b = Angle_PD(roll, gyrox) + Speed_PI(encoder_a, encoder_b) - Turn_PD(yaw, gyroz);
			}
			else if (Data == '4') //Ԓת
			{
				pwm_a = Angle_PD(roll, gyrox) + Speed_PI(encoder_a, encoder_b) - Turn_PD(yaw, gyroz);
				pwm_b = Angle_PD(roll, gyrox) + Speed_PI(encoder_a, encoder_b) + Turn_PD(yaw, gyroz);
			}
			else
			{
				pwm_a = Angle_PD(roll, gyrox) + Speed_PI(encoder_a, encoder_b);
				pwm_b = Angle_PD(roll, gyrox) + Speed_PI(encoder_a, encoder_b);
			}
			SetSpeed_A(pwm_a);
			SetSpeed_B(pwm_b);
		}
		
		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
    }
}
