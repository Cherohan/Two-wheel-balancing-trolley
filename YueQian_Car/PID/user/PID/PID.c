#include "stm32f10x.h"
#include "PID.h"

//角度环PD
float Angle_PD(float roll, float gyrox)
{
	float kp = 200;  //kp取值范围：0--800
	float kd = 2.3;
	float err = roll-0;
	return kp*err+kd*gyrox;
//	static float last_err = 0;
//	float angle_PD = kp*err+kd*(err-last_err);
//	last_err = err;
//	return angle_PD;
}

//速度环PI
float Speed_PI(int Encoder_A, int Encoder_B)
{
	float kp = 120;
	float ki = kp/200;
	float err = Encoder_A+Encoder_B-0;
	static float add_err = 0;
	add_err = add_err+err;
	if(add_err>4000)
	{
		add_err = 0;
	}
	if(add_err<-4000)
	{
		add_err = 0;
	}
	return kp*err+ki*add_err;
}

int Speed_PI_Max(int encoder_left, int encoder_right, int movement)//左 右 
{
	//极性的确定：
	/*当转动一侧轮胎，两侧轮胎迅速快速转动，达到最快速度，及正反馈，对了。
		当转动一侧轮胎，另一侧反着转，及负反馈，不对
	*/
	//KI = KP / 200
	float kp = 100;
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

//转向环PID
float Turn_PD(float yaw, float gyroz)
{
	float kp = 30;
	float kd = 0;
	float err = 50; //
	return kp*err+kd*gyroz;
}
