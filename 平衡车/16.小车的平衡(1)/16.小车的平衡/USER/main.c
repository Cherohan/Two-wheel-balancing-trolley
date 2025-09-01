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
#include "tim.h"
//蜂鸣器初始化，确定mpu6050初始化什么时候好
void beep_init(void){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
GPIO_InitTypeDef GPIO_InitStruct;
GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;
GPIO_InitStruct.GPIO_Pin=GPIO_Pin_5;
GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
GPIO_Init(GPIOB, &GPIO_InitStruct);
	
}

//三重PID


//1.角度环PD（只用到PD算法）

/*arr=8000,所以ccr取值范围为0----8000，即PID的和为0-8000
假如x最大误差为10°，kp范围为0-800
1.先确定kp的极性：将小车往一边倒，轮胎往倒向的方向转动，极性正确
2.再确定kp的大小：如果小车倒向一边，修正趋势小，则kp小了，修正趋势大，则kp大了

3.确定kd的极性:将小车快速往一边倒，轮胎往倒向的方向转，极性为正
4.kd的大小：gyrox一般是一个比较大的值（1000-2000），kd 0---4
kp:快速修正
kd:抑制kp的过冲
*/


float Angle_PD(float roll,float gyrox)//x轴的角度，x轴的角速度（陀螺仪得到）
	{
float kp=350;
float kd=1;
float err=roll-0;//角度误差
return kp*err+kd*gyrox;//角度的微分就是角速度
//static float last_err=0;//只会定义一次
//float uk=kp*err+kd*(err-last_err);//原公式
//		last_err=err;//保存上一次误差
//		
//return uk;		
	}

//2.速度环PID
/*
	当小车保持平衡时，轮子的转速不会很高，估计最高就是500左右（是两个的速度和）
	kp即为两位级的数字
1.kp的极性确定：要正反馈，即扭动轮胎，轮胎会达到全速（负反馈：扭动轮胎，另外一个轮胎反转）
2.kp大小：打开角度环，看现象，如果往一边跑，就太大了
	*/
float Speed_PI(int encoder1,int encoder2){
float kp=80;
float ki=kp/200;
float err=encoder1+encoder2-0;
static float add_err=0;
add_err=add_err+err;
	if(add_err>2000||add_err<-2000){
	add_err=0;
	}
	
return kp*err+ki*add_err;
}
	
	
//3.转向环PID





 int main(void)
 {	 
	float pitch,roll,yaw; 		//ŷ����
	short aacx,aacy,aacz;		  //���ٶȴ�����ԭʼ����
	short gyrox,gyroy,gyroz;	//������ԭʼ����
//	short temp;								//�¶�	
	//NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);	 //����NVIC�жϷ���2:2λ��ռ���ȼ���2λ��Ӧ���ȼ�

	delay_init();				       //��ʱ��ʼ��
	
	MPU_Init();					       //��ʼ��MPU6050
	USART1_Init();
	tyra_init();
	beep_init();
	 encoder_init();
	while(mpu_dmp_init())
 	{

	}
		GPIO_SetBits(GPIOB,GPIO_Pin_5);
		delay_ms(1000);
	GPIO_ResetBits(GPIOB,GPIO_Pin_5);
 	while(1)
	{
		if(mpu_dmp_get_data(&pitch,&roll,&yaw)==0)
		{
//			temp=MPU_Get_Temperature();							  //�õ��¶�ֵ
			MPU_Get_Accelerometer(&aacx,&aacy,&aacz);	//得到加速度传感器数据
			MPU_Get_Gyroscope(&gyrox,&gyroy,&gyroz);			//得到陀螺仪数据
		int encoder1=(short)TIM_GetCounter(TIM3);
		int encoder2=-(short)TIM_GetCounter(TIM4);
		TIM_SetCounter(TIM3,0);	
			TIM_SetCounter(TIM4,0);	
			//int PWM1=Angle_PD(roll,gyrox);
		//int PWM2=Angle_PD(roll,gyrox);
		
			
			int PWM1=Angle_PD(roll,gyrox)+Speed_PI(encoder1,encoder2);
			int PWM2=Angle_PD(roll,gyrox)+Speed_PI(encoder1,encoder2);
			Set_tyre1_PWM(PWM1);
			Set_tyre2_PWM(PWM2);
	
		
		}
	} 	
}
