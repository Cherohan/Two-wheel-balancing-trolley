#include "stm32f10x.h"                  // Device header

int main(void)
{
	// 开启时钟
	RCC -> APB2ENR |= 0X8; // 0000 0000 0000 0000 0000 0000 0000 1000
	// 配置GPIOB为开漏输出
	GPIOB -> CRH &= 0XFFF7FFFF; // 位19为0
	GPIOB -> CRH |= 0x00070000; // 位18、17、16为1
	// 输出寄存器写0
	GPIOB -> ODR &= 0xFFFFEFFF; // ODR12为0
}
