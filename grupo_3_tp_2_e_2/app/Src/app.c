/*
 * app.c
 *
 *  Created on: Jul 6, 2025
 *      Author: xadquiel
 */



/********************** inclusions *******************************************/

#include "main.h"
#include "cmsis_os.h"
#include "logger.h"
#include "dwt.h"
#include "task_button_event.h"
#include "task_ui_event.h"
#include "task_led_event.h"

/********************** macros and definitions *******************************/


/********************** internal data declaration ****************************/

/********************** internal functions declaration ***********************/

/********************** internal data definition *****************************/

/********************** external data declaration *****************************/

/********************** external functions definition ************************/
void app_init(void)
{


	LOGGER_INFO("app init");
	buttonTaskInit();
	uiTaskInit();
	ledTaskInit();
	cycle_counter_init();
}

