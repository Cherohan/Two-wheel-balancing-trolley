#include "stm32f10x.h"
#include "Usart.h"

/*
 *USART1
 *TX -- PA9
 *RX -- PA10
 */
void Usart1_init(void)
{
	//开启GPIOA、USART1时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_USART1, ENABLE);
	//配置PA9引脚
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP; //推挽服用
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9; //TX
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStruct);
	//配置PA10引脚
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING; //浮空输入
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10; //RX
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStruct);
	//配置USART1
	USART_InitTypeDef USART_InitStruct;
	USART_InitStruct.USART_BaudRate = 115200; //波特率
	USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None; //关闭硬件控制流
	USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx; //发送和接收模式
	USART_InitStruct.USART_Parity = USART_Parity_No; //无效验
	USART_InitStruct.USART_StopBits = USART_StopBits_1; //一位停止位
	USART_InitStruct.USART_WordLength = USART_WordLength_8b; //八位数据位
	USART_Init(USART1, &USART_InitStruct);
	//开启串口
	USART_Cmd(USART1, ENABLE);
}
