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

//printf重定向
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

int main()
{	
	float pitch, roll, yaw; 		//欧拉角
	short aacx, aacy, aacz;	        //加速度传感器原始数据
	short gyrox, gyroy, gyroz;	    //陀螺仪原始数据
	int encoder_a, encoder_b;
	int pwm_a, pwm_b;
	int Data=0;
	uint32_t sec=0;


	MPU_Init();
//	Bee_init();
	Led_init();
	Sonic_init();
	Usart1_init();
	tb6612_init();
	Encoder_Init_A();
	Encoder_Init_B();


	while(mpu_dmp_init())
	{
		//等待MPU6050初始化
	}
	Led1_on();

	while(1)
	{
		//LED闪烁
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
		//MPU6050获取数据
		if(mpu_dmp_get_data(&pitch,&roll,&yaw)==0)
		{
			MPU_Get_Accelerometer(&aacx,&aacy,&aacz);
			MPU_Get_Gyroscope(&gyrox,&gyroy,&gyroz);
			
			encoder_a = (short)TIM_GetCounter(TIM3);
			encoder_b = -(short)TIM_GetCounter(TIM4);
			TIM_SetCounter(TIM3, 0);
			TIM_SetCounter(TIM4, 0);
			//蓝牙接收
			if (USART_GetFlagStatus(USART1, USART_FLAG_RXNE) == 1)
			{
				Data = USART_ReceiveData(USART1);
				USART_SendData(USART1, Data);
			}
			//超声波
//			if(Sonic_distance()<5)
//			{
//				Data = '0';
//				Bee_on();
//			}
//			else
//			{
//				Bee_off();
//			}
			//
			if (Data == '0') //停止
			{
				pwm_a = Angle_PD(roll, gyrox) + Speed_PI(encoder_a, encoder_b);
				pwm_b = Angle_PD(roll, gyrox) + Speed_PI(encoder_a, encoder_b);
			}
			else if (Data == '1') //前进
			{
				pwm_a = Angle_PD(roll, gyrox) + Speed_PI_Max(encoder_a, encoder_b, 20);
				pwm_b = Angle_PD(roll, gyrox) + Speed_PI_Max(encoder_a, encoder_b, 20);
			}
			else if (Data == '2') //后退
			{
				pwm_a = Angle_PD(roll, gyrox) + Speed_PI_Max(encoder_a, encoder_b, -20);
				pwm_b = Angle_PD(roll, gyrox) + Speed_PI_Max(encoder_a, encoder_b, -20);
			}
			else if (Data == '3') //左转
			{
				pwm_a = Angle_PD(roll, gyrox) + Speed_PI(encoder_a, encoder_b) + Turn_PD(yaw, gyroz);
				pwm_b = Angle_PD(roll, gyrox) + Speed_PI(encoder_a, encoder_b) - Turn_PD(yaw, gyroz);
			}
			else if (Data == '4') //右转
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
	}
}

