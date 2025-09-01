/****************************************
PA15:AD0   PB10:IIC_SCL   PB11:IIC_SDA
PA1:IIC_SCL_OLED      PA2:IIC_SDA_OLED
****************************************/
#include "oled.h"
#include "delay.h"
#include "sys.h"
#include "usart.h"
#include "mpu6050.h"
#include "inv_mpu.h"
#include "inv_mpu_dmp_motion_driver.h" 
#include "uart.h"
#include "stdio.h"
#include "encoder.h"
#include "Key.h"
#include "LED.h"
#include "sonic.h"
#include "TB6612FNG.h"

// 角度环PD
float Angle_PD(float roll, float gyrox)
{
	float Kp = 350;
	float Kd = 1;
	float Error = roll - 0;
//	static float LastError = 0; // 静态变量或全局变量，只要执行一遍
//	float Uk;
//	
//	LastError = Error;
//	Uk = Kp * Error + Kd * (Error - LastError);
//	
//	return Uk;
	return Kp * Error + Kd * gyrox; // 角度的微分就是角速度
}

// 速度环PID
float Speed_PID(float encoder1, float encoder2)
{
	float Kp = 80;
	float Ki = Kp / 200;
	float Error = encoder1 + encoder2 - 0;
	static float Add_Error = 0;
	
	Add_Error = Add_Error + Error;
	if (Add_Error > 4000)
	{
		Add_Error = 0;
	}
	if (Add_Error < -4000)
	{
		Add_Error = 0;
	}
	
	return Kp * Error + Ki * Add_Error;
}

// 转向环PID
float Turn_PD(float yaw, float gyroz)
{
	float Kp = 5;
	float Kd = 0;
	float Error = 1 - 0; // 使误差一直存在，则小车一直旋转

	return Kp * Error + Kd * gyroz; // 角度的微分就是角速度
}

int main(void)
{	 
	float pitch,roll,yaw;
	short aacx,aacy,aacz;
	short gyrox,gyroy,gyroz;
	int encoder1;
	int encoder2;
	int pwm1;
	int pwm2;

	delay_init();
	MPU_Init();
	USART1_Init();
	Encoder_Init();
	Key_Init();
	LED_Init();
	Sonic_Init();
	TB6612FNG_Init();
	
	LED1_ON();
	LED2_ON();
	while(mpu_dmp_init())
 	{
		
	}
	LED1_OFF();
	LED2_OFF();
	// Buzzer();

 	while(1)
	{
		if(mpu_dmp_get_data(&pitch,&roll,&yaw)==0)
		{
			MPU_Get_Accelerometer(&aacx,&aacy,&aacz);
			MPU_Get_Gyroscope(&gyrox,&gyroy,&gyroz);
			
			encoder1 = (short)TIM_GetCounter(TIM3);
			encoder2 = -(short)TIM_GetCounter(TIM4);
			TIM_SetCounter(TIM3, 0);
			TIM_SetCounter(TIM4, 0);
//			pwm1 = Angle_PD(roll, gyrox) + Speed_PID(encoder1, encoder2);
//			pwm2 = Angle_PD(roll, gyrox) + Speed_PID(encoder1, encoder2);
			pwm1 = Angle_PD(roll, gyrox) + Speed_PID(encoder1, encoder2) + Turn_PD(yaw, gyroz);
			pwm2 = Angle_PD(roll, gyrox) + Speed_PID(encoder1, encoder2) - Turn_PD(yaw, gyroz);
			MotoSpeed1(pwm1);
			MotoSpeed2(pwm2);
		}
	} 	
}
