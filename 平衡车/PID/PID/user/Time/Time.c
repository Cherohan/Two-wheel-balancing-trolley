#include "stm32f10x.h"
#include "stdio.h"
#include "Time.h"
#include "Led.h"

void Tim2_init(void)
{
	//配置内部时钟（默认好的）
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	TIM_InternalClockConfig(TIM2);
	//配置时基单元
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1; //内部时钟不必关心
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up; //向上技术模式
	TIM_TimeBaseInitStruct.TIM_Period = 10000-1; //ARR重装载
	TIM_TimeBaseInitStruct.TIM_Prescaler = 7200-1; //PSC预分频器
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct);
	//开启更新（溢出）中断
	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
	//优先级等级
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	//p配置优先级
	NVIC_InitTypeDef NVIC_InitStruct;
	NVIC_InitStruct.NVIC_IRQChannel = TIM2_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
	NVIC_Init(&NVIC_InitStruct);
	//开启定时器
	TIM_Cmd(TIM2, ENABLE);
}

void TIM2_IRQHandler(void)
{
	printf("TIM2\r\n");
}

//void Tim1_Init(void)
//{
//	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;				//定义结构体变量
//	NVIC_InitTypeDef NVIC_InitStructure;						//定义结构体变量
//	/*开启时钟*/
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);			//开启TIM2的时钟
//	
//	/*配置时钟源*/
//	TIM_InternalClockConfig(TIM1);		//选择TIM2为内部时钟，若不调用此函数，TIM默认也为内部时钟
//	
//	/*时基单元初始化*/
//	
//	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;		//时钟分频，选择不分频，此参数用于配置滤波器时钟，不影响时基单元功能
//	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;	//计数器模式，选择向上计数
//	TIM_TimeBaseInitStructure.TIM_Period = 20000 - 1;				//计数周期，即ARR的值
//	TIM_TimeBaseInitStructure.TIM_Prescaler = 7200 - 1;				//预分频器，即PSC的值
//	//对72MHz进行预分频7200，即10Hz，以10Hz进行10000次计数，得到1s定时
//	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;			//重复计数器，高级定时器才会用到
//	TIM_TimeBaseInit(TIM5, &TIM_TimeBaseInitStructure);				//将结构体变量交给TIM_TimeBaseInit，配置TIM2的时基单元	
//	
//	/*中断输出配置*/
//	TIM_ClearFlag(TIM1, TIM_FLAG_Update);						//清除定时器更新标志位
//																//TIM_TimeBaseInit函数末尾，手动产生了更新事件
//																//若不清除此标志位，则开启中断后，会立刻进入一次中断
//																//如果不介意此问题，则不清除此标志位也可
//	
//	TIM_ITConfig(TIM1, TIM_IT_Update, ENABLE);					//开启TIM2的更新中断
//	
//	/*NVIC中断分组*/
//	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);				//配置NVIC为分组2
//																//即抢占优先级范围：0~3，响应优先级范围：0~3
//																//此分组配置在整个工程中仅需调用一次
//																//若有多个中断，可以把此代码放在main函数内，while循环之前
//																//若调用多次配置分组的代码，则后执行的配置会覆盖先执行的配置
//	
//	/*NVIC配置*/
//	
//	NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_IRQn;				//选择配置NVIC的TIM2线
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;				//指定NVIC线路使能
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;	//指定NVIC线路的抢占优先级为2
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;			//指定NVIC线路的响应优先级为1
//	NVIC_Init(&NVIC_InitStructure);								//将结构体变量交给NVIC_Init，配置NVIC外设
//	
//	/*TIM使能*/
//	TIM_Cmd(TIM1, ENABLE);			//使能TIM2，定时器开始运行
//}

//void TIM1_UP_IRQHandler(void)
//{
//	if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
//	{
//		Led2_on();
//		Delay_ms(200);
//		Led2_off();
//		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
//	}
//}
