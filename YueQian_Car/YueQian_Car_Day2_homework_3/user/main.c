#include "stm32f10x.h"

volatile uint32_t echo_start = 0;
volatile uint32_t echo_end = 0;
volatile uint32_t echo_duration = 0;
volatile uint32_t distance = 0;

void GPIO_Config(void) {
    GPIO_InitTypeDef GPIO_InitStructure;

    // 启用GPIOB时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    // 配置PB8为推挽输出模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // 配置PB9为浮空输入模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // 配置PB12为推挽输出模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    GPIO_ResetBits(GPIOB, GPIO_Pin_12);  // 初始化LED为关闭状态
}

void SysTick_Handler(void) {
    static uint8_t state = 0;

    if (state == 0) {
        if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_9) == Bit_SET) {
            echo_start = SysTick->VAL;
            state = 1;
        }
    } else if (state == 1) {
        if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_9) == Bit_RESET) {
            echo_end = SysTick->VAL;
            echo_duration = echo_end - echo_start;
            if (echo_duration > SysTick->LOAD) {
                echo_duration = SysTick->LOAD - (echo_duration % SysTick->LOAD);
            }
            state = 0;
        }
    }

    if (echo_duration != 0) {
        distance = (echo_duration * 0.343) / 2;  // 声速约为343米/秒
        GPIO_WriteBit(GPIOB, GPIO_Pin_12, (distance < 10) ? Bit_SET : Bit_RESET);
        echo_duration = 0;  // 重置持续时间
    }
}

int main(void) {
    // 初始化GPIO和SysTick
    GPIO_Config();
    
	SysTick_Config(SystemCoreClock / 1000);
	
    while (1) {
        // 发送触发信号
        GPIO_SetBits(GPIOB, GPIO_Pin_8);
        for (volatile uint32_t i = 0; i < 80000; i++);  // 延时大约10微秒
        GPIO_ResetBits(GPIOB, GPIO_Pin_8);

        // 等待Echo信号结束
        while (echo_duration == 0);
    }
}
