#include "stm32f10x.h"
#include "stdlib.h"
#include "Delay.h"
#include "Tb6612.h"

void tb6612_init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_OCInitTypeDef TIM_OCInitStruct;
	
	//A组电机 PWMA-PA2 AIN1-PA4 AIN2-PA5
	RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOA, ENABLE);
	GPIO_InitStruct.GPIO_Mode =	GPIO_Mode_Out_PP; //输出推挽模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	//B组电机 PWMB-PA3 BIN1-PB0 BIN2-PB1	
	RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOB, ENABLE);	
	GPIO_InitStruct.GPIO_Mode =	GPIO_Mode_Out_PP; //输出推挽模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	//PWMA-PA2-TIM2-CH3  PWMB-PA3-TIM2-CH4
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP; //复用推挽模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	//设置脉冲信号的周期
	RCC_APB1PeriphClockCmd( RCC_APB1Periph_TIM2, ENABLE);	
	TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1; //STM32没有时钟分频的功能，随便填
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up; //向上计数模式
	TIM_TimeBaseInitStruct.TIM_Prescaler=72-1; //定时器频率=TIM2频率/7200 = (36MHz*2)/7200 = 10000Hz 
	TIM_TimeBaseInitStruct.TIM_Period=8000; //设置100个计数值=10ms ， 设置脉冲信号周期为10ms
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit( TIM2, &TIM_TimeBaseInitStruct);
	//初始比较通道3和4(比较值)
	TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1; //CNT<CCT,输出有效状态
	TIM_OCInitStruct.TIM_OutputState=TIM_OutputState_Enable; //允许PWM信号的输出
	TIM_OCInitStruct.TIM_Pulse=0;											//比较值
	TIM_OCInitStruct.TIM_OCPolarity=TIM_OCPolarity_High; //输出极性, 有效状态-低
	TIM_OC3Init( TIM2, &TIM_OCInitStruct);
	TIM_OC4Init( TIM2, &TIM_OCInitStruct);
	//启动定时器
	TIM_Cmd( TIM2, ENABLE);
}

//设置PWM占空比, val->传入占空比值， 例子: 90 -> 设置90%占空比
void SetSpeed_A( int Val_A)
{
	if(Val_A<0)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_5);	//AIN2高电平
		GPIO_ResetBits(GPIOA, GPIO_Pin_4);	//AIN1低电平
		TIM_SetCompare3(TIM2, abs(Val_A)); 
	}
	else if(Val_A>0)
	{
		GPIO_SetBits( GPIOA  , GPIO_Pin_4);	//AIN1高电平
		GPIO_ResetBits( GPIOA, GPIO_Pin_5);	//AIN2低电平
		TIM_SetCompare3(TIM2, Val_A);
	}
	else
	{
		GPIO_SetBits( GPIOA  , GPIO_Pin_4);	//AIN1高电平
		GPIO_SetBits( GPIOA, GPIO_Pin_5);	//AIN2低电平
	}
}

void SetSpeed_B( int Val_B)
{
	if(Val_B<0)
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_0);	//BIN2高电平
		GPIO_ResetBits(GPIOB, GPIO_Pin_1);	//BIN1低电平
		TIM_SetCompare4(TIM2, abs(Val_B)); 
	}
	else if(Val_B>0)
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_1);	//BIN1高电平
		GPIO_ResetBits(GPIOB, GPIO_Pin_0);	//BIN2低电平
		TIM_SetCompare4(TIM2, Val_B);
	}
	else
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_1);	//BIN1高电平
		GPIO_SetBits(GPIOB, GPIO_Pin_0);	//BIN2低电平
	}
}
