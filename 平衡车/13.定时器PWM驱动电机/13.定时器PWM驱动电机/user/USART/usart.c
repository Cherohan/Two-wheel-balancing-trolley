#include "stm32f10x.h"                  // Device header
#include "usart.h"

/*
 * USART1
 * TX --- PA9
 * RX --- PA10
 */

void usart1_init(void)
{
	/*1.开启时钟 GPIOA USART1*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_USART1, ENABLE);
	/*2.配置PA9*/
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;//推挽复用模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;//TX
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;//50MHZ
	
	GPIO_Init(GPIOA, &GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;//浮空输入模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10;//RX
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;//50MHZ
	
	GPIO_Init(GPIOA, &GPIO_InitStruct);
	/*3.配置USAT1*/
	USART_InitTypeDef USART_InitStruct;
	USART_InitStruct.USART_BaudRate = 115200;//波特率
	USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//关闭硬件流控制
	USART_InitStruct.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;//发送和接收模式
	USART_InitStruct.USART_Parity = USART_Parity_No;//无校验
	USART_InitStruct.USART_StopBits = USART_StopBits_1;//一位停止位
	USART_InitStruct.USART_WordLength = USART_WordLength_8b;//8位数据位
	USART_Init(USART1, &USART_InitStruct);
	/*4.开启串口*/
	USART_Cmd(USART1, ENABLE);
}
