#include "stm32f10x.h"
#include "Sonic.h"
#include "Delay.h"

void Sonic_init(void)
{
	//开启时钟GPIOB
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	//GPIOB的8口配置为推挽输出
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_8;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	//GPIOB的9口配置为下拉输入
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPD;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	//置0
	GPIO_ResetBits(GPIOB ,GPIO_Pin_8);

}

float Sonic_distance(void)
{
	//产生触发信号
	GPIO_SetBits(GPIOB ,GPIO_Pin_8);
	Delay_us(12);
	GPIO_ResetBits(GPIOB ,GPIO_Pin_8);
	//等待回响高电平信号出现
	while(1)
	{
		if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_9)==1)
		{
			break;
		}
	}
	//开始计时
	int time=0;
	while(1)
	{
		time++;
		Delay_us(1);
		if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_9)==0)
		{
			break;
		}
	}
	return (time*340*100/1000000.0/2/2);
}

void TIMER_Init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
	
	TIM_InternalClockConfig(TIM1);
	
    TIM_TimeBaseInitStructure.TIM_Period = 100-1;                     
    TIM_TimeBaseInitStructure.TIM_Prescaler = 36-1;                  
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;         
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Down;
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 72-1;
    TIM_TimeBaseInit(TIM1, &TIM_TimeBaseInitStructure);

	TIM_ITConfig(TIM1, TIM_IT_Update, ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_Init(&NVIC_InitStructure);
	
    TIM_Cmd(TIM1, ENABLE);                                          
}
