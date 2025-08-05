/*
 * task_ui_event.c
 *
 *  Created on: Jul 17, 2025
 *      Author: xadquiel
 */


#include "task_button_event.h"
#include "task_ui_event.h"
#include "task_led_event.h"
#include "logger.h"

QueueHandle_t xUICommandQueue = NULL;

static void freeMessageCallback(void *context)
{
	LOGGER_INFO("Liberando mensaje: %p", context);
	vPortFree(context);
}

static UiState_t handleIdleState(UICommand_t *pendingCommand)
{
	UICommand_t inputCommand;

	BaseType_t queueButton = xQueueReceive(xButtonEventQueue, &inputCommand, portMAX_DELAY);

	if(queueButton == pdTRUE)
	{
		if(inputCommand != UI_NONE)
		{
			*pendingCommand = inputCommand;
			return UI_WAIT_CONFIRM;
		}
	}

	return UI_IDLE;
}

static UiState_t handleWaitConfirmState()
{
	return UI_SEND_LED;
}

static UiState_t handleSendLedState(UICommand_t pendingCommand)
{
    UIMessage_t *msg = pvPortMalloc(sizeof(UIMessage_t));
    if (msg == NULL)
    {
        LOGGER_INFO("Malloc Error");
        return UI_IDLE;
    }

    msg->cmd = pendingCommand;
    msg->context = msg;
    msg->release_fn = freeMessageCallback;

    BaseType_t queueUI = xQueueSend(xUICommandQueue, &msg, portMAX_DELAY);

    if (queueUI != pdPASS)
    {
        LOGGER_INFO("Could not send message to queue");
        vPortFree(msg);
        return UI_IDLE;
    }

    if(xTaskCreate(ledTask, "Led", 128, NULL, tskIDLE_PRIORITY + 1, NULL) != pdPASS)
    {
    	LOGGER_INFO("Could not create LED task");
    	return UI_IDLE;
    }

    return UI_IDLE;
}


void uiTaskInit()
{
	LOGGER_INFO("Ui Task Init");
	xUICommandQueue = xQueueCreate(UI_QUEUE_LENGTH, sizeof(UIMessage_t *));
	xTaskCreate(uiTask, "Ui", 128, NULL, tskIDLE_PRIORITY , NULL);
}

void uiTask(void *pvParameters)
{
    UiState_t state = UI_IDLE;
    UICommand_t pendingCommand = UI_NONE;

    while (1)
    {
        switch (state)
        {
            case UI_IDLE:
            	state = handleIdleState(&pendingCommand);
                break;

            case UI_WAIT_CONFIRM:
            	state = handleWaitConfirmState();
                break;

            case UI_SEND_LED:
            	state = handleSendLedState(pendingCommand);
                break;

            default:
                state = UI_IDLE;
                break;
        }
    }
}
