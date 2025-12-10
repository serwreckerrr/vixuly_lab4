/*
 * input_processing.h
 *
 *  Created on: Dec 10, 2025
 *      Author: Admin
 */

#ifndef INC_INPUT_PROCESSING_H_
#define INC_INPUT_PROCESSING_H_

#include "main.h"

/* External variables used in other modules */
extern uint8_t mode;
extern uint8_t duration_red;
extern uint8_t duration_amber;
extern uint8_t duration_green;

/* These are needed by traffic.c */
extern uint8_t edit_value;    // make it global so traffic.c can show value

/* Mode defines */
#define MODE_NORMAL     1
#define MODE_MOD_RED    2
#define MODE_MOD_AMBER  3
#define MODE_MOD_GREEN  4

void fsm_for_input_processing (void);

#endif /* INC_INPUT_PROCESSING_H_ */
