/*
 * input_processing.c
 *
 *  Created on: Dec 10, 2025
 *      Author: Admin
 */
#include "main.h"
#include "input_processing.h"
#include "input_reading.h"
//#include "display7seg.h"


/* ====== GLOBAL VARIABLES ====== */
/* These are the ones traffic.c refers to */
uint8_t mode = 1;          // Mode 1: normal traffic operation
uint8_t duration_red = 5;  // default durations (seconds)
uint8_t duration_amber = 2;
uint8_t duration_green = 3;

//temp
uint8_t temp_red = 0;
uint8_t temp_amber = 0;
uint8_t temp_green = 0;

uint8_t traffic_reset_flag = 0;

/* ====== Internal state ====== */
uint8_t edit_value = 0;
static uint16_t blink_counter = 0;
static uint8_t blink_state = 0;

#define BTN_MODE    0   // button 1: change mode
#define BTN_INC     1   // button 2: increase value
#define BTN_SET     2   // button 3: confirm



/* ====== MAIN FSM ====== */
void fsm_for_input_processing(void) {
	//prevent error while starting up VERY IMPORTANT
	static uint16_t startup_delay = 0;
	if (startup_delay < 20) {  // 20 * 10 ms = 200 ms
	    startup_delay++;
	    return;
	}

    /* 2 Hz blinking helper: toggle every 250 ms */
    blink_counter++;
    if (blink_counter >= 25) {  // called every ~10 ms x10 if 1m. 100 ms???
        blink_counter = 0;
        blink_state = !blink_state;
    }

    /* --- Mode change button --- */
    static uint8_t last_mode_btn = 0;
    uint8_t mode_btn = is_button_pressed(BTN_MODE);
    if (mode_btn && !last_mode_btn) {
        mode++;
        if (mode > MODE_MOD_GREEN) mode = MODE_NORMAL;
        /* Load current value when entering modify mode */
        if (mode == MODE_MOD_RED)    edit_value = duration_red;
        if (mode == MODE_MOD_AMBER)  edit_value = duration_amber;
        if (mode == MODE_MOD_GREEN)  edit_value = duration_green;
    }
    last_mode_btn = mode_btn;

    /* --- Behavior per mode --- */
    switch (mode) {
    case MODE_NORMAL:
        /* normal traffic handled in traffic.c */
        break;

    case MODE_MOD_RED:
        /* Blink RED LED to indicate edit mode */
        HAL_GPIO_WritePin(RED1_GPIO_Port, RED1_Pin, blink_state ? GPIO_PIN_RESET : GPIO_PIN_SET);
        HAL_GPIO_WritePin(RED2_GPIO_Port, RED2_Pin, blink_state ? GPIO_PIN_RESET : GPIO_PIN_SET);

        //debouncing
        static uint8_t last_inc_btn = 0;
		uint8_t inc_btn = is_button_pressed(BTN_INC);
		if (inc_btn && !last_inc_btn) {
			edit_value++;
			if (edit_value > 99) edit_value = 1;
		}
		last_inc_btn = inc_btn;

		//temporary save the edit value when changing mode
		temp_red = edit_value;

		//exit and save when press SET
        if (is_button_pressed(BTN_SET)){
        	if(edit_value == duration_green + duration_amber){//if not valid then dont change
        		duration_red = edit_value;
        		traffic_reset_flag = 1;
        	}
        	temp_red = temp_amber = temp_green = 0;
            mode = MODE_NORMAL;
        }
        break;

    case MODE_MOD_AMBER:
        HAL_GPIO_WritePin(AMBER1_GPIO_Port, AMBER1_Pin, blink_state ? GPIO_PIN_RESET : GPIO_PIN_SET);
        HAL_GPIO_WritePin(AMBER2_GPIO_Port, AMBER2_Pin, blink_state ? GPIO_PIN_RESET : GPIO_PIN_SET);

        //debouncing
        static uint8_t last_inc_btn_amber = 0;
		uint8_t inc_btn_amber = is_button_pressed(BTN_INC);
		if (inc_btn_amber && !last_inc_btn_amber) {
			edit_value++;
			if (edit_value > 99) edit_value = 1;
		}
		last_inc_btn_amber = inc_btn_amber;

		//temporary save the edit value when changing mode
		temp_amber = edit_value;

		//exit and save when press SET
        if (is_button_pressed(BTN_SET)) {
        	if(temp_red == duration_green + edit_value){
				duration_amber = edit_value;
				duration_red = temp_red;
				traffic_reset_flag = 1;
			}
        	temp_red = temp_amber = temp_green = 0;
            mode = MODE_NORMAL;
        }
        break;

    case MODE_MOD_GREEN:
        HAL_GPIO_WritePin(GREEN1_GPIO_Port, GREEN1_Pin, blink_state ? GPIO_PIN_RESET : GPIO_PIN_SET);
        HAL_GPIO_WritePin(GREEN2_GPIO_Port, GREEN2_Pin, blink_state ? GPIO_PIN_RESET : GPIO_PIN_SET);

        //debouncing
        static uint8_t last_inc_btn_green = 0;
		uint8_t inc_btn_green = is_button_pressed(BTN_INC);
		if (inc_btn_green && !last_inc_btn_green) {
			edit_value++;
			if (edit_value > 99) edit_value = 1;
		}
		last_inc_btn_green = inc_btn_green;

		//exit and save when press SET
        if (is_button_pressed(BTN_SET)) {
        	if(temp_red == edit_value + temp_amber){
        		duration_green = edit_value;
        		duration_red = temp_red;
        		duration_amber = temp_amber;
        		traffic_reset_flag = 1;
        	}
        	temp_red = temp_amber = temp_green = 0;
            mode = MODE_NORMAL;
        }
        break;
    }
}

