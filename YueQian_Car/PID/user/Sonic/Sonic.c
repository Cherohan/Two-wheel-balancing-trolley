#include "stm32f10x.h"
#include "Sonic.h"
#include "Delay.h"
#include "Bee.c"

int time = 0;
float distance = 0.0;

void Sonic_init(void)
{
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
    NVIC_InitTypeDef NVIC_InitStructure;
	GPIO_InitTypeDef GPIO_InitStruct;
	
	//¿ªÆôÊ±ÖÓGPIOB
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
	//GPIOBµÄ8¿ÚÅäÖÃÎªÍÆÍìÊä³ö

	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_8;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	//GPIOBµÄ9¿ÚÅäÖÃÎªÏÂÀ­ÊäÈë
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPD;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	//ÖÃ0
	GPIO_ResetBits(GPIOB ,GPIO_Pin_8);
	
	TIM_TimeBaseStructure.TIM_Period = 9999;  // è‡ªåŠ¨é‡è£…è½½å€¼
    TIM_TimeBaseStructure.TIM_Prescaler = 7199;  // é¢„åˆ†é¢‘å€¼
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;  // æ—¶é’Ÿåˆ†é¢‘
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  // å‘ä¸Šè®¡æ•°
    TIM_TimeBaseInit(TIM1, &TIM_TimeBaseStructure);
	
	TIM_ITConfig(TIM1, TIM_IT_Update, ENABLE);

    // é…ç½®ä¸­æ–­ä¼˜å…ˆçº§
    NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
	
	Bee_init();
    // å¯åŠ¨å®šæ—¶å™¨2
    TIM_Cmd(TIM1, ENABLE);
}

float Sonic_distance(void)
{
	//²úÉú´¥·¢ĞÅºÅ
	GPIO_SetBits(GPIOB ,GPIO_Pin_8);
	Delay_us(12);
	GPIO_ResetBits(GPIOB ,GPIO_Pin_8);
	//µÈ´ı»ØÏì¸ßµçÆ½ĞÅºÅ³öÏÖ
	
    while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_9) == 0);
    // å¯åŠ¨å®šæ—¶å™¨è®¡æ•°
    TIM_Cmd(TIM1, ENABLE);

    // ç­‰å¾…å›æ³¢ä¿¡å·ä¸‹é™æ²¿
    while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_9) == 1);

    // åœæ­¢å®šæ—¶å™¨è®¡æ•°
    TIM_Cmd(TIM1, DISABLE);

    // è·å–è®¡æ•°å€¼
    time = TIM_GetFlagStatus(TIM1, TIM_FLAG_Update);

    // è®¡ç®—è·ç¦»
    return (time * 340 * 100 / 1000000.0 / 2);
}

void TIM2_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET)  // æ£€æŸ¥æ˜¯å¦æ˜¯æ›´æ–°ä¸­æ–­
    {
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);  // æ¸…é™¤ä¸­æ–­æ ‡å¿—ä½
        // åœ¨è¿™é‡Œè°ƒç”¨è¶…å£°æ³¢æµ‹è·å‡½æ•°
		distance = Sonic_distance();
		if (distance < 5)
		{
			Bee_on();
		}
		else
		{
			Bee_off();
		}
    }
}
