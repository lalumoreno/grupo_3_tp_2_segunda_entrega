/*
 * button_port.h
 *
 *  Created on: Jul 14, 2025
 *      Author: xadquiel
 */

#ifndef INC_PORT_BUTTON_PORT_H_
#define INC_PORT_BUTTON_PORT_H_

#include "stm32f4xx_hal.h"
#include "main.h"

void Button_Port_Init();
GPIO_PinState Button_Read_pin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
void Button_Write_pin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin, GPIO_PinState PinState);

#endif /* INC_PORT_BUTTON_PORT_H_ */
