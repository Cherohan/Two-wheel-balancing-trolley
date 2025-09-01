#include "stm32f10x.h"                  // Device header
#include "stdlib.h"

void TB6612FNG_Init(void)
{
	// A组电机    PWMA--PA2  AIN1--PA4  AIN2--PA5
	// B组电机    PWMB--PA3  BIN1--PB0  BIN2--PB1
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_OCInitTypeDef TIM_OCInitStruct;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStruct.TIM_Period = 8000;
	TIM_TimeBaseInitStruct.TIM_Prescaler = 72 - 1;
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct);
	
	TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStruct.TIM_Pulse = 0;
	TIM_OC3Init(TIM2, &TIM_OCInitStruct);
	TIM_OC4Init(TIM2, &TIM_OCInitStruct);
	
	TIM_Cmd(TIM2, ENABLE);
}

void MotoForeward(void)
{
	// AIN1、AIN2设置转动方向
	GPIO_SetBits(GPIOA, GPIO_Pin_4);
	GPIO_ResetBits(GPIOA, GPIO_Pin_5);
	// BIN1、BIN2设置转动方向
	GPIO_SetBits(GPIOB, GPIO_Pin_1);
	GPIO_ResetBits(GPIOB, GPIO_Pin_0);
}

void MotoReversal(void)
{
	// AIN1、AIN2设置转动方向
	GPIO_SetBits(GPIOA, GPIO_Pin_5);
	GPIO_ResetBits(GPIOA, GPIO_Pin_4);
	// BIN1、BIN2设置转动方向
	GPIO_SetBits(GPIOB, GPIO_Pin_0);
	GPIO_ResetBits(GPIOB, GPIO_Pin_1);
}

void MotoSpeed1(int val)
{
	if (val > 0)
	{
		int CCR;
		MotoForeward();
		
		// 设置pwm占空比，val为传入的占空比的值
		CCR = 100 * val / 100;
		TIM_SetCompare3(TIM2, abs(CCR));
	}
	else if (val < 0)
	{
		MotoReversal();
		
		// 设置pwm占空比，val为传入的占空比的值
		int CCR = 100 * val / 100;
		TIM_SetCompare3(TIM2, abs(CCR));
	}
	else
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_4);
		GPIO_SetBits(GPIOA, GPIO_Pin_5);
	}	
}

void MotoSpeed2(int val)
{
	if (val > 0)
	{
		int CCR;
		MotoForeward();
		
		// 设置pwm占空比，val为传入的占空比的值
		CCR = 100 * val / 100;
		TIM_SetCompare4(TIM2, abs(CCR));
	}
	else if (val < 0)
	{
		MotoReversal();
		
		// 设置pwm占空比，val为传入的占空比的值
		int CCR = 100 * val / 100;
		TIM_SetCompare4(TIM2, abs(CCR));
	}
	else
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_0);
		GPIO_SetBits(GPIOB, GPIO_Pin_1);
	}	
}
