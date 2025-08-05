/*
 * gpio_config.c
 *
 *  Created on: Aug 2, 2025
 *      Author: xadquiel
 */

#include "config/gpio_config.h"

static void Enable_GPIO_Clock(GPIO_TypeDef *port)
{
	if (port == GPIOA) __HAL_RCC_GPIOA_CLK_ENABLE();
	else if (port == GPIOB) __HAL_RCC_GPIOB_CLK_ENABLE();
	else if (port == GPIOC) __HAL_RCC_GPIOC_CLK_ENABLE();
}

void GPIO_Init_Custom(const GPIO_Config_t *config)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	Enable_GPIO_Clock(config->port);

    GPIO_InitStruct.Pin = config->pin;
    GPIO_InitStruct.Mode = config->mode;
    GPIO_InitStruct.Pull = config->pull;
    GPIO_InitStruct.Speed = config->speed;

    HAL_GPIO_Init(config->port, &GPIO_InitStruct);
}

