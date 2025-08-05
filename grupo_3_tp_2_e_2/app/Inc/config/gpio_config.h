/*
 * gpio_config.h
 *
 *  Created on: Aug 2, 2025
 *      Author: xadquiel
 */

#ifndef INC_CONFIG_GPIO_CONFIG_H_
#define INC_CONFIG_GPIO_CONFIG_H_

#include "stm32f4xx_hal.h"

typedef struct {
	GPIO_TypeDef *port;
	uint16_t pin;
	uint32_t mode;
	uint32_t pull;
	uint32_t speed;
}GPIO_Config_t;

void GPIO_Init_Custom(const GPIO_Config_t *config);

#endif /* INC_CONFIG_GPIO_CONFIG_H_ */
