/*
 * task_button_event.h
 *
 *  Created on: Jul 17, 2025
 *      Author: xadquiel
 */

#ifndef INC_TASK_BUTTON_EVENT_H_
#define INC_TASK_BUTTON_EVENT_H_

#include "cmsis_os.h"


#define BUTTON_QUEUE_LENGTH 	5

#define DEBOUNCE_DELAY_MS 				40
#define BUTTON_PRESS_PULSE_TIME 		200
#define BUTTON_PRESS_SHORT_TIME			1000
#define BUTTON_PRESS_LONG_TIME			2000


typedef enum {
    BUTTON_UP,
    BUTTON_FALLING,
    BUTTON_DOWN,
    BUTTON_RAISING
} ButtonFSMState_t;

extern QueueHandle_t xButtonEventQueue;

void buttonTaskInit();
void buttonTask(void *pvParameters);


#endif /* INC_TASK_BUTTON_EVENT_H_ */
