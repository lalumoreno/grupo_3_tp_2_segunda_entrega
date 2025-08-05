/*
 * led_port.h
 *
 *  Created on: Jul 14, 2025
 *      Author: xadquiel
 */

#ifndef INC_PORT_LED_PORT_H_
#define INC_PORT_LED_PORT_H_

#include "stm32f4xx_hal.h"
#include "main.h"

#define LED_GPIO       		GPIOB

#define LED_PIN_RED  		GPIO_PIN_5
#define LED_PIN_YELLOW    	GPIO_PIN_6
#define LED_PIN_GREEN    	GPIO_PIN_4

void Led_Port_Init(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
GPIO_PinState Led_Read_Pin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
void Led_Write_Pin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin, GPIO_PinState PinState);

#endif /* INC_PORT_LED_PORT_H_ */
