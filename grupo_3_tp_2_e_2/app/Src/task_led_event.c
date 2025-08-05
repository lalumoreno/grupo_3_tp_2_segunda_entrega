/*
 * task_led_event.c
 *
 *  Created on: Jul 17, 2025
 *      Author: xadquiel
 */

#include "task_led_event.h"
#include "task_ui_event.h"
#include "task_button_event.h"
#include "logger.h"
#include "port/led_port.h"

typedef enum{
	LED_IDLE,
	LED_WAIT,
	LED_ON
}LedState_t;

struct gpioset_t{
	GPIO_TypeDef *port;
	uint16_t pin;
};

static gpioset_t led_current_controller;
static gpioset_t led_pass_controller;
static bool led_pass_valid = false;
static UIMessage_t *current_msg = NULL;


static LedState_t ledHandleIdle(void)
{
    if (xQueueReceive(xUICommandQueue, &current_msg, portMAX_DELAY) == pdTRUE)
    {
        switch (current_msg->cmd)
        {
            case UI_LED_PULSE:
                led_current_controller.pin = LED_RED_PIN;
                break;
            case UI_LED_SHORT:
                led_current_controller.pin = LED_GREEN_PIN;
                break;
            case UI_LED_LONG:
                led_current_controller.pin = LED_YELLOW_PIN;
                break;
            default:
                // Mensaje no relevante, liberarlo y quedarse en IDLE
                if (current_msg && current_msg->release_fn)
                    current_msg->release_fn(current_msg->context);
                return LED_IDLE;
        }

        Led_Write_Pin(led_current_controller.port, led_current_controller.pin, GPIO_PIN_SET);
        return LED_WAIT;
    }
    return LED_IDLE;
}

static LedState_t ledHandleWait(void)
{
    if (led_pass_valid && led_pass_controller.pin != led_current_controller.pin)
    {
        Led_Write_Pin(led_pass_controller.port, led_pass_controller.pin, GPIO_PIN_RESET);
    }
    return LED_ON;
}

static LedState_t ledHandleOn(void)
{
    Led_Write_Pin(led_current_controller.port, led_current_controller.pin, GPIO_PIN_SET);
    led_pass_controller = led_current_controller;
    led_pass_valid = true;

    if (current_msg && current_msg->release_fn)
    {
    	current_msg->release_fn(current_msg->context);
    }

    current_msg = NULL;
    vTaskDelete(NULL); // Elimina esta tarea
    return LED_IDLE;
}

void ledTaskInit()
{
	LOGGER_INFO("Led Init");
	Led_Port_Init(LD2_GPIO_Port, LD2_Pin);
	Led_Port_Init(LED_GPIO_PORT, LED_RED_PIN);
	Led_Port_Init(LED_GPIO_PORT, LED_YELLOW_PIN);
	Led_Port_Init(LED_GPIO_PORT, LED_GREEN_PIN);

    led_current_controller.port = LED_GPIO_PORT;
    led_pass_valid = false;
}


void ledTask(void *pvParameters)
{
	LedState_t state = LED_IDLE;

    while (1)
    {
        switch (state)
        {
            case LED_IDLE:
                state = ledHandleIdle();
                break;
            case LED_WAIT:
                state = ledHandleWait();
                break;
            case LED_ON:
                state = ledHandleOn();
                break;
            default:
                state = LED_IDLE;
                break;
        }
    }
}
