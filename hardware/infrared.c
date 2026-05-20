#include "infrared.h"

void infrared_INIT(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 使能GPIOE时钟
    RCC_AHB1PeriphClockCmd(infrared_RCC, ENABLE);

    // 配置PC4为浮空输入
    GPIO_InitStructure.GPIO_Pin = infrared_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(infrared_PORT, &GPIO_InitStructure);
}
