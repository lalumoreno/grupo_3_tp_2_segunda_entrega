/*
 * task_ui_event.h
 *
 *  Created on: Jul 17, 2025
 *      Author: xadquiel
 */

#ifndef INC_TASK_UI_EVENT_H_
#define INC_TASK_UI_EVENT_H_

#define UI_QUEUE_LENGTH 	5

typedef void (*ReleaseCallback_t)(void *context);

typedef enum {
    UI_NONE = 0,
    UI_LED_PULSE,
    UI_LED_SHORT,
    UI_LED_LONG
} UICommand_t;

typedef enum {
    UI_IDLE,
    UI_WAIT_CONFIRM,
    UI_SEND_LED,
	UI_EXIT,
} UiState_t;

typedef struct {
    UICommand_t cmd;
    void *context;
    ReleaseCallback_t release_fn;
} UIMessage_t;

extern QueueHandle_t xUICommandQueue;

void uiTaskInit();
void uiTask(void *pvParameters);



#endif /* INC_TASK_UI_EVENT_H_ */
