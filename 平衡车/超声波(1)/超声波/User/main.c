#include "stm32f10x.h"                  // Device header
#include "Delay.h"

float front;

void ULTRA_Init(void)
{
    GPIO_InitTypeDef  GPIO_InitStructure;
    EXTI_InitTypeDef  EXTI_InitStructure;
    NVIC_InitTypeDef  NVIC_InitStructure;
	
    //GPIO输出
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    GPIO_ResetBits(GPIOB,GPIO_Pin_8); 
    
    //外部中断初始化
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB|RCC_APB2Periph_AFIO, ENABLE);
    GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);//关闭JTAG接口，使能SWD接口
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;//超声波
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOB,GPIO_PinSource9);

		
    EXTI_InitStructure.EXTI_Line    = EXTI_Line9;
    EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);
    NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    
     //初始化定时器
    TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);            GPIO_ResetBits(GPIOB,GPIO_Pin_12|GPIO_Pin_13);GPIO_ResetBits(GPIOB,GPIO_Pin_12|GPIO_Pin_13);
    TIM_TimeBaseStructure.TIM_Period = 10000-1;                     
    TIM_TimeBaseStructure.TIM_Prescaler = 7200-1;                   
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;         
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;     
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);                 
    TIM_Cmd(TIM3, ENABLE);                                         
    
    front = 0;
        
}
void EXTI9_5_IRQHandler(void)
{
	if(EXTI_GetITStatus(EXTI_Line9)!=RESET)     //判断中断线上的中断是否发生（标志位是否置位）
	{
        if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_9))//开始计时
        {
            TIM_SetCounter(TIM3,0); //清空计数器
        }
        else//结束计时
        {
            front = (TIM_GetCounter(TIM3)*340)/200.f;
        }		
	}
    EXTI_ClearITPendingBit(EXTI_Line9);// 清除中断线的中断标志位
}

int	main(void)
{	
	ULTRA_Init();
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	GPIO_ResetBits(GPIOB,GPIO_Pin_12|GPIO_Pin_13);
	while(1)
	{
		GPIO_SetBits(GPIOB,GPIO_Pin_8);     //将Trig设置为高电平
		Delay_us(12);                       //持续大于10us触发，触发超声波模块工作
		GPIO_ResetBits(GPIOB,GPIO_Pin_8);  
		Delay_ms(50);//50ms采集数据
		
		if(front > 8) GPIO_ResetBits(GPIOB,GPIO_Pin_12|GPIO_Pin_13);//大概8cm? 懒得调TIM3
			else GPIO_SetBits(GPIOB,GPIO_Pin_12|GPIO_Pin_13);
		
	}

}
