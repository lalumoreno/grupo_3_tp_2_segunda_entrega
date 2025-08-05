/*
 * event.h
 *
 *  Created on: Jul 14, 2025
 *      Author: xadquiel
 */

#ifndef INC_EVENT_H_
#define INC_EVENT_H_

typedef enum {
    EVT_BUTTON_PULSE,
    EVT_BUTTON_SHORT,
    EVT_BUTTON_LONG
} event_t;

#define QUEUE_LEN 			4
#define QUEUE_ITEM_SIZE		sizeof(Event_t)


#endif /* INC_EVENT_H_ */
