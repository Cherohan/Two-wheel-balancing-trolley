#include "stm32f10x.h"                  // Device header
#include "tim.h"
#include "stdio.h"
#include "stdlib.h"
//设置轮胎的转速和方向
void Set_tyre1_PWM(int pwm)
{
	if(pwm < 0)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_5);
		GPIO_ResetBits(GPIOA, GPIO_Pin_4);
	}
	else
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_4);
		GPIO_ResetBits(GPIOA, GPIO_Pin_5);
	}
	TIM_SetCompare3(TIM2, abs(pwm));//pwm  占空比  pwm绝对值 / 8000
}
void Set_tyre2_PWM(int pwm)
{
	if(pwm < 0)
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_0);
		GPIO_ResetBits(GPIOB, GPIO_Pin_1);
	}
	else
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_1);
		GPIO_ResetBits(GPIOB, GPIO_Pin_0);
	}
	TIM_SetCompare4(TIM2, abs(pwm));//pwm  占空比  pwm绝对值 / 8000
}
void tyra_init(void)
{
	/******电机1**********************************************************/
	/*1.开启时钟GPIOA*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	/*2.GPIOB配置位推挽输出*/
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;//推挽模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;//50MHZ
	
	GPIO_Init(GPIOA, &GPIO_InitStruct);
	
	/*3.开启时钟GPIOA*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
//	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;//复用推挽模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;//50MHZ
	
	GPIO_Init(GPIOA, &GPIO_InitStruct);
	
	/*4.开启时钟TIM2*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	/*5.配置内部时钟（默认好的）*/
	TIM_InternalClockConfig(TIM2);
	/*6.配置时基单元*/
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;//内部时钟不必关心
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;//向上计数模式
	TIM_TimeBaseInitStruct.TIM_Period = 8000 - 1;//ARR重装载 溢出周期 = (arr + 1)(psc+1)/72MHZ
	TIM_TimeBaseInitStruct.TIM_Prescaler = 72 - 1;//PSC预分频器 
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;//高级定时器才有
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct);
	
	TIM_OCInitTypeDef TIM_OCInitStruct;
	TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStruct.TIM_OutputState = ENABLE;
	TIM_OCInitStruct.TIM_Pulse = 0;
	TIM_OC3Init(TIM2, &TIM_OCInitStruct);
	
	TIM_Cmd(TIM2, ENABLE);
	
	/******电机2**********************************************************/
	/*1.开启时钟GPIOB*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	/*2.GPIOB配置位推挽输出*/
//	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;//推挽模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_0;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;//50MHZ
	
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	
	/*3.开启时钟GPIOA*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
//	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;//复用推挽模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_3;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;//50MHZ
	
	GPIO_Init(GPIOA, &GPIO_InitStruct);
	
	/*4.开启时钟TIM2*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	/*5.配置内部时钟（默认好的）*/
	TIM_InternalClockConfig(TIM2);
	/*6.配置时基单元*/
//	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;//内部时钟不必关心
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;//向上计数模式
	TIM_TimeBaseInitStruct.TIM_Period = 8000 - 1;//ARR重装载 溢出周期 = (arr + 1)(psc+1)/72MHZ
	TIM_TimeBaseInitStruct.TIM_Prescaler = 72 - 1;//PSC预分频器 
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;//高级定时器才有
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct);
	
//	TIM_OCInitTypeDef TIM_OCInitStruct;
	TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStruct.TIM_OutputState = ENABLE;
	TIM_OCInitStruct.TIM_Pulse = 0;
	TIM_OC4Init(TIM2, &TIM_OCInitStruct);
	
	TIM_Cmd(TIM2, ENABLE);
	
}




void tim2_init(void)
{
	/*1.开启时钟TIM2*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	/*1.配置内部时钟（默认好的）*/
	TIM_InternalClockConfig(TIM2);
	/*2.配置时基单元*/
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;//内部时钟不必关心
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;//向上计数模式
	TIM_TimeBaseInitStruct.TIM_Period = 20000 - 1;//ARR重装载 溢出周期 = (arr + 1)(psc+1)/72MHZ
	TIM_TimeBaseInitStruct.TIM_Prescaler = 7200 - 1;//PSC预分频器 
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;//高级定时器才有
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct);
	/*3.开启更新（溢出）中断*/
	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
	/*4.优先级分组*/
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); //2位的抢占优先级 2位子优先级
	/*5.配置优先级*/
	NVIC_InitTypeDef NVIC_InitStruct;
	NVIC_InitStruct.NVIC_IRQChannel = TIM2_IRQn;//TIM的全局中断通道
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
	NVIC_Init(&NVIC_InitStruct);
	/*6.开启定时器*/
	TIM_Cmd(TIM2, ENABLE);
}


/*TIM2中断服务函数*/
void TIM2_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
	{
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
		printf("tim2\r\n");
	}
	//
}
