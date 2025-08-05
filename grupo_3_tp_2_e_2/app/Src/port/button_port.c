/*
 * button_port.c
 *
 *  Created on: Jul 14, 2025
 *      Author: xadquiel
 */

#include "port/button_port.h"


void Button_Port_Init()
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	__HAL_RCC_GPIOC_CLK_ENABLE();

	  GPIO_InitStruct.Pin = B1_Pin;
	  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	  GPIO_InitStruct.Pull = GPIO_PULLUP;
	  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);
}

GPIO_PinState Button_Read_pin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
	return HAL_GPIO_ReadPin(GPIOx, GPIO_Pin);
}

void Button_Write_pin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin, GPIO_PinState PinState)
{
	 HAL_GPIO_WritePin(GPIOx, GPIO_Pin, PinState);
}
