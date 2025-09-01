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
#include "usart_user.h"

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

int Speed_PI(int encoder_left, int encoder_right, int movement)//左 右 
{
	//极性的确定：
	/*当转动一侧轮胎，两侧轮胎迅速快速转动，达到最快速度，及正反馈，对了。
		当转动一侧轮胎，另一侧反着转，及负反馈，不对
	*/
	//KI = KP / 200
	float kp = 50;
	float ki = kp/200;
	static float Velocity = 0, Encoder_least = 0, Encoder = 0;
	static float Encoder_integral = 0;
	//获取最新速度偏差 = 测量速度（左右编码器之和）- 目标速度（此处为0）
	Encoder_least = (encoder_left + encoder_right) - 0;
	
	Encoder *= 0.7f;   // 一阶低通滤波器，上次的速度占85%
	
	Encoder += Encoder_least * 0.3f;  // 一阶低通滤波器，上次的速度占15%， 减缓速度对直立的干扰
	
	Encoder_integral += Encoder; // 积分出位移  积分时间： 10ms
			
	Encoder_integral = Encoder_integral - movement;

	//  ki = kp / 200;
	Velocity = Encoder * kp + Encoder_integral * ki; // 速度控制
	
	return Velocity;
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
	Usart1_Init();
	Encoder_Init();
	Key_Init();
	LED_Init();
	Sonic_Init();
	TB6612FNG_Init();
	
	LED1_OFF();
	LED2_OFF();
	while(mpu_dmp_init())
 	{
		
	}
	LED1_ON();
	LED2_ON();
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
			pwm1 = Angle_PD(roll, gyrox) + Speed_PI(encoder1, encoder2, 0);
			pwm2 = Angle_PD(roll, gyrox) + Speed_PI(encoder1, encoder2, 0);
			MotoSpeed1(pwm1);
			MotoSpeed2(pwm2);
			if (USART_GetFlagStatus(USART1, USART_FLAG_RXNE) == 1)
			{
				LED1_OFF();
				delay_ms(300);
				LED1_ON();
				int Data = USART_ReceiveData(USART1);
				USART_SendData(USART1, Data);
				
				if (Data == '0') //停止
				{
					pwm1 = Angle_PD(roll, gyrox) + Speed_PI(encoder1, encoder2, 0);
					pwm2 = Angle_PD(roll, gyrox) + Speed_PI(encoder1, encoder2, 0);
				}
				else if (Data == '1') //前进
				{
					pwm1 = Angle_PD(roll, gyrox) + Speed_PI(encoder1, encoder2, 20);
					pwm2 = Angle_PD(roll, gyrox) + Speed_PI(encoder1, encoder2, 20);
				}
				else if (Data == '2') //后退
				{
					pwm1 = Angle_PD(roll, gyrox) + Speed_PI(encoder1, encoder2, -20);
					pwm2 = Angle_PD(roll, gyrox) + Speed_PI(encoder1, encoder2, -20);
				}
				else if (Data == '3') //左转
				{
					pwm1 = Angle_PD(roll, gyrox) + Speed_PI(encoder1, encoder2, 0) + Turn_PD(yaw, gyroz);
					pwm2 = Angle_PD(roll, gyrox) + Speed_PI(encoder1, encoder2, 0) - Turn_PD(yaw, gyroz);
				}
				else if (Data == '4') //右转
				{
					pwm1 = Angle_PD(roll, gyrox) + Speed_PI(encoder1, encoder2, 0) - Turn_PD(yaw, gyroz);
					pwm2 = Angle_PD(roll, gyrox) + Speed_PI(encoder1, encoder2, 0) + Turn_PD(yaw, gyroz);
				}
				else
				{
					pwm1 = Angle_PD(roll, gyrox) + Speed_PI(encoder1, encoder2, 0);
					pwm2 = Angle_PD(roll, gyrox) + Speed_PI(encoder1, encoder2, 0);
				}
			}
			MotoSpeed1(pwm1);
			MotoSpeed2(pwm2);
		} 	
	}
}
