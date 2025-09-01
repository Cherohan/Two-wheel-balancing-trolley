#include "stm32f10x.h"                  // Device header
#include "Delay.h"

uint8_t capture_status = 0;
uint16_t capture_value = 0;  // 用于存储捕获值
uint16_t high_time = 0;      // 用于存储高电平时间

void Sonic_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_ICInitTypeDef TIM_ICInitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	TIM_InternalClockConfig(TIM4);
	
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;		//时钟分频，选择不分频，此参数用于配置滤波器时钟，不影响时基单元功能
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;	//计数器模式，选择向上计数
	TIM_TimeBaseInitStructure.TIM_Period = 65535;				//计数周期，即ARR的值
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;				//预分频器，即PSC的值,以1MHz的频率计数
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;			//重复计数器，高级定时器才会用到
	TIM_TimeBaseInit(TIM4, &TIM_TimeBaseInitStructure);
	
	TIM_ICInitStructure.TIM_Channel = TIM_Channel_4;				//选择配置定时器通道1
	TIM_ICInitStructure.TIM_ICFilter = 0xF;							//输入滤波器参数，可以过滤信号抖动
	TIM_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_Rising;		//极性，选择为上升沿触发捕获
	TIM_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;			//捕获预分频，选择不分频，每次信号都触发捕获
	TIM_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI;	//输入信号交叉，选择直通，不交叉
	TIM_ICInit(TIM4, &TIM_ICInitStructure);							//将结构体变量交给TIM_ICInit，配置TIM3的输入捕获通道
	
	TIM_SelectInputTrigger(TIM4, TIM_TS_TI1FP1);					//触发源选择TI1FP1
	TIM_SelectSlaveMode(TIM4, TIM_SlaveMode_Reset);					//从模式选择复位
																	//即TI1产生上升沿时，会触发CNT归零
	NVIC_InitStructure.NVIC_IRQChannel = TIM4_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
	
	TIM_ITConfig(TIM5, TIM_IT_Update | TIM_IT_CC4, ENABLE); // 允许更新中断、捕获中断
	TIM_Cmd(TIM4, ENABLE);
	
	GPIO_ResetBits(GPIOB, GPIO_Pin_8);
}

void Sonic_active(void)
{
	// PB8：Trig
	// PB9：Echo
	GPIO_SetBits(GPIOB, GPIO_Pin_8);
	Delay_us(10);
	GPIO_ResetBits(GPIOB, GPIO_Pin_8);
}

uint16_t Sonic_Distence(void)
{
	if(capture_status & 0X80) // 成功捕获到了一次上高电平
	{
		high_time = capture_status & 0X3F;
		high_time *= 65536; // 溢出时间总和
		high_time += capture_value;//得到总的高电平时间
		capture_status = 0; // 开启下一次捕获
	}
	
	return high_time / 1000 * 17 / 10;
}

void TIM4_IRQHandler(void) 
{
	if (capture_status & 0x80 == 0) // 1000 0000
	{
		if (TIM_GetITStatus(TIM4, TIM_IT_Update) != RESET) 
		{
			if(capture_status & 0X40)//已经捕获到高电平了
			{
				if((capture_status & 0X3F) == 0X3F)//高电平太长了
				{
					capture_status |= 0X80;//标记成功捕获了一次
					capture_value = 0XFFFF;
				}
				else 
				{
					capture_status++;
				}
			}	 
		}
	}
	if (TIM_GetITStatus(TIM4, TIM_IT_CC4) != RESET)//捕获4发生捕获事件
	{	
		if(capture_status & 0X40)		//捕获到一个下降沿 		
		{	  			
			capture_status |= 0X80;		//标记成功捕获到一次高电平脉宽
			capture_value = TIM_GetCapture4(TIM4);
			TIM_OC4PolarityConfig(TIM4, TIM_ICPolarity_Rising); // 设置为下降沿捕获
		}
		else  								//还未开始,第一次捕获上升沿
		{
			capture_status = 0;			//清空
			capture_value = 0;
			TIM_SetCounter(TIM4, 0);
			capture_status |= 0X40;		//标记捕获到了上升沿
			TIM_OC4PolarityConfig(TIM4, TIM_ICPolarity_Falling);		//CC1P=1 设置为下降沿捕获
		}		    
	}		
	// 清除中断标志
	TIM_ClearITPendingBit(TIM4, TIM_IT_CC4 | TIM_IT_Update);
}
