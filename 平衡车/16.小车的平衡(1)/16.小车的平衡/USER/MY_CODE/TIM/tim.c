#include "stm32f10x.h"                  // Device header
#include "tim.h"
#include "stdio.h"
#include "stdlib.h"
//初始化编码器
void encoder_init(void){
//开启时钟	
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
//开启定时器三的时钟
RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
//配置PA6和PA7（GPIO）
GPIO_InitTypeDef GPIO_InitStruct;
GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IN_FLOATING;
GPIO_InitStruct.GPIO_Pin=GPIO_Pin_6|GPIO_Pin_7;
GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
GPIO_Init(GPIOA, &GPIO_InitStruct);
//将TI1和TI2作为外部时钟，不再是72MHZ了
TIM_TIxExternalClockConfig( TIM3, TIM_TIxExternalCLK1Source_TI1 | TIM_TIxExternalCLK1Source_TI2,
                                TIM_ICPolarity_Rising,0xF);
	//配置编码器接口
TIM_EncoderInterfaceConfig(TIM3,TIM_EncoderMode_TI12,
                                TIM_ICPolarity_Rising, TIM_ICPolarity_Rising);
	

	
//时基单元配置
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1; //内部时钟不必关心
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;//向上计数模式      没有用  是编码器接口来驱动，由硬件来决定的
	TIM_TimeBaseInitStruct.TIM_Period=65535-1;//ARR重装载   计数器的范围0--arr，放置计数器移除，则尽可能大
	TIM_TimeBaseInitStruct.TIM_Prescaler=1-1;//PSC预分频器 不分频   
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter=0;//重复计数器只有高级定时器才有
	TIM_TimeBaseInit( TIM3, &TIM_TimeBaseInitStruct);
			TIM_Cmd(TIM3, ENABLE);
			
			
			
			//开启时钟	
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
//开启定时器三的时钟
RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);
//配置PA6和PA7（GPIO）
GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IN_FLOATING;
GPIO_InitStruct.GPIO_Pin=GPIO_Pin_6|GPIO_Pin_7;
GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
GPIO_Init(GPIOB, &GPIO_InitStruct);
//将TI1和TI2作为外部时钟，不再是72MHZ了
TIM_TIxExternalClockConfig( TIM4, TIM_TIxExternalCLK1Source_TI1|TIM_TIxExternalCLK1Source_TI2,
                                TIM_ICPolarity_Rising,0xF);
	//配置编码器接口
TIM_EncoderInterfaceConfig(TIM4,TIM_EncoderMode_TI12,
                                TIM_ICPolarity_Rising, TIM_ICPolarity_Rising);
	

	
//时基单元配置
	

	TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1; //内部时钟不必关心
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;//向上计数模式      没有用  是编码器接口来驱动，由硬件来决定的
	TIM_TimeBaseInitStruct.TIM_Period=65535-1;//ARR重装载   计数器的范围0--arr，放置计数器移除，则尽可能大
	TIM_TimeBaseInitStruct.TIM_Prescaler=1-1;//PSC预分频器 不分频   
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter=0;//重复计数器只有高级定时器才有
	TIM_TimeBaseInit( TIM4, &TIM_TimeBaseInitStruct);
			TIM_Cmd(TIM4, ENABLE);
}


void Set_tyre1_PWM(int pwm){
if(pwm<0){
GPIO_SetBits(GPIOA,GPIO_Pin_5);
GPIO_ResetBits(GPIOA,GPIO_Pin_4);
}
else{
GPIO_SetBits(GPIOA,GPIO_Pin_4);
GPIO_ResetBits(GPIOA,GPIO_Pin_5);
}
TIM_SetCompare3(TIM2,abs(pwm));
}

void Set_tyre2_PWM(int pwm){
if(pwm<0){
GPIO_SetBits(GPIOB,GPIO_Pin_0);
GPIO_ResetBits(GPIOB,GPIO_Pin_1);
}
else{
GPIO_SetBits(GPIOB,GPIO_Pin_1);
GPIO_ResetBits(GPIOB,GPIO_Pin_0);
}
TIM_SetCompare4(TIM2,abs(pwm));
}



void tyra_init(void)
{

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);	
	TIM_InternalClockConfig(TIM2);
	
	GPIO_InitTypeDef GPIO_InitStruct;
		GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;
		GPIO_InitStruct.GPIO_Pin=GPIO_Pin_4|GPIO_Pin_5;
		GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
		GPIO_Init(GPIOA, &GPIO_InitStruct);
	
	
		GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;
		GPIO_InitStruct.GPIO_Pin=GPIO_Pin_0|GPIO_Pin_1;
		GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
		GPIO_Init(GPIOB, &GPIO_InitStruct);
	//PWMA-PA2-TIM2-CH3  PWMB-PA3
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF_PP;
		GPIO_InitStruct.GPIO_Pin=GPIO_Pin_2|GPIO_Pin_3;
		GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
		GPIO_Init(GPIOA, &GPIO_InitStruct);

	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1; //内部时钟不必关心
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;//向上计数模式
	TIM_TimeBaseInitStruct.TIM_Period=8000-1;//ARR重装载   溢出周期 =（ARR+1）*（psc-1）
	TIM_TimeBaseInitStruct.TIM_Prescaler=72-1;//预分频器    10000HZ
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter=0;//重复计数器只有高级定时器才有
	TIM_TimeBaseInit( TIM2, &TIM_TimeBaseInitStruct);

	
	//设置比较值
	TIM_OCInitTypeDef TIM_OCInitStruct;
	
	TIM_OCInitStruct.TIM_OCMode=TIM_OCMode_PWM1;  //小于ccr时为有效电平，大于ccr时为无效电平
		  TIM_OCInitStruct.TIM_OCPolarity=TIM_OCPolarity_High;//有效状态的设置
			  TIM_OCInitStruct.TIM_OutputState=TIM_OutputState_Enable;
				 TIM_OCInitStruct.TIM_Pulse=0;
	TIM_OC3Init(TIM2, &TIM_OCInitStruct);
	TIM_OC4Init(TIM2, &TIM_OCInitStruct);
		TIM_Cmd(TIM2, ENABLE);
}




void tim2_init(void)
{
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

	TIM_InternalClockConfig(TIM2);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;//鍐呴儴鏃堕挓涓嶅繀鍏冲績
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;//鍚戜笂璁℃暟妯″紡
	TIM_TimeBaseInitStruct.TIM_Period = 20000 - 1;//ARR閲嶈杞?婧㈠嚭鍛ㄦ湡 = (arr + 1)(psc+1)/72MHZ
	TIM_TimeBaseInitStruct.TIM_Prescaler = 7200 - 1;//PSC棰勫垎棰戝櫒 
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;//楂樼骇瀹氭椂鍣ㄦ墠鏈?
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct);
	
	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); //2浣嶇殑鎶㈠崰浼樺厛绾?2浣嶅瓙浼樺厛绾?
	
	NVIC_InitTypeDef NVIC_InitStruct;
	NVIC_InitStruct.NVIC_IRQChannel = TIM2_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
	NVIC_Init(&NVIC_InitStruct);

	TIM_Cmd(TIM2, ENABLE);
}


void TIM2_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
	{
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
		printf("tim2\r\n");
	}
	//
}
