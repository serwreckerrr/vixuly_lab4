/*
 * traffic.c
 *
 *  Created on: Dec 10, 2025
 *      Author: Admin
 */
/* traffic.c */
#include "traffic.h"
#include "main.h"
#include "input_processing.h"
//#include "display7seg.h"


extern uint8_t traffic_reset_flag;

// Define states
#define INIT            0
#define RED1_GREEN2     1
#define RED1_AMBER2     2
#define GREEN1_RED2     3
#define AMBER1_RED2     4

static uint8_t state = INIT;
static int counter1 = 0;
static int counter2 = 0;

// Biến đếm phụ để tạo delay 1 giây từ chu kỳ task 100ms
static int soft_timer_traffic = 0;

void fsm_traffic_light(void) {
    // 1. Xử lý Reset từ Input Processing
    if (traffic_reset_flag) {
        state = INIT;
        traffic_reset_flag = 0;
    }

    // 2. Xử lý hiển thị khi đang ở chế độ chỉnh sửa (Mode != 1)
    // Code hiển thị giữ nguyên, nhưng vì task này chạy liên tục nên LED sẽ sáng liên tục
    if (mode == MODE_MOD_RED) {
        //display_2digit_road1(edit_value);
        //display_2digit_road2(2);
        return;
    }
    if (mode == MODE_MOD_AMBER) {
        //display_2digit_road1(edit_value);
        //display_2digit_road2(3);
        return;
    }
    if (mode == MODE_MOD_GREEN) {
        //display_2digit_road1(edit_value);
        //display_2digit_road2(4);
        return;
    }

    if (mode != 1) return; // Chỉ chạy logic đèn giao thông ở Mode 1

    // 3. Logic Đèn Giao Thông
    // Task này chạy mỗi 100ms -> tăng soft_timer mỗi 100ms
    // Khi soft_timer >= 1000ms (1s) thì mới trừ counter thời gian.

    int one_second_passed = 0;
    soft_timer_traffic += 100; // Cộng thêm chu kỳ của Task (100ms)

    if (soft_timer_traffic >= 1000) {
        one_second_passed = 1;
        soft_timer_traffic = 0; // Reset đếm 1s
    }

    switch (state) {
        case INIT:
            // Cấu hình LED ban đầu (như cũ)
            HAL_GPIO_WritePin(RED1_GPIO_Port, RED1_Pin, RESET);
            HAL_GPIO_WritePin(GREEN2_GPIO_Port, GREEN2_Pin, RESET);
            HAL_GPIO_WritePin(RED2_GPIO_Port, RED2_Pin, SET);
            HAL_GPIO_WritePin(AMBER1_GPIO_Port, AMBER1_Pin, SET);
            HAL_GPIO_WritePin(AMBER2_GPIO_Port, AMBER2_Pin, SET);
            HAL_GPIO_WritePin(GREEN1_GPIO_Port, GREEN1_Pin, SET);

            counter1 = duration_red;
            counter2 = duration_green;
            state = RED1_GREEN2;
            soft_timer_traffic = 0; // Reset timer ngay khi vào trạng thái
            break;

        case RED1_GREEN2:
            HAL_GPIO_WritePin(RED1_GPIO_Port, RED1_Pin, RESET);
            HAL_GPIO_WritePin(GREEN2_GPIO_Port, GREEN2_Pin, RESET);
            HAL_GPIO_WritePin(GREEN1_GPIO_Port, GREEN1_Pin, SET);
            HAL_GPIO_WritePin(AMBER1_GPIO_Port, AMBER1_Pin, SET);
            HAL_GPIO_WritePin(RED2_GPIO_Port, RED2_Pin, SET);
            HAL_GPIO_WritePin(AMBER2_GPIO_Port, AMBER2_Pin, SET);

            if (one_second_passed) { // Chỉ trừ thời gian mỗi 1 giây
                counter1--;
                counter2--;
            }

            if (counter2 <= 0) {
                counter2 = duration_amber;
                state = RED1_AMBER2;
            }
            break;

        case RED1_AMBER2:
            HAL_GPIO_WritePin(RED1_GPIO_Port, RED1_Pin, RESET);
            HAL_GPIO_WritePin(AMBER2_GPIO_Port, AMBER2_Pin, RESET);
            HAL_GPIO_WritePin(RED2_GPIO_Port, RED2_Pin, SET);
            HAL_GPIO_WritePin(AMBER1_GPIO_Port, AMBER1_Pin, SET);
            HAL_GPIO_WritePin(GREEN1_GPIO_Port, GREEN1_Pin, SET);
            HAL_GPIO_WritePin(GREEN2_GPIO_Port, GREEN2_Pin, SET);

            if (one_second_passed) {
                counter1--;
                counter2--;
            }

            if (counter2 <= 0) {
                counter1 = duration_green;
                counter2 = duration_red;
                state = GREEN1_RED2;
            }
            break;

        case GREEN1_RED2:
            HAL_GPIO_WritePin(GREEN1_GPIO_Port, GREEN1_Pin, RESET);
            HAL_GPIO_WritePin(RED2_GPIO_Port, RED2_Pin, RESET);
            HAL_GPIO_WritePin(RED1_GPIO_Port, RED1_Pin, SET);
            HAL_GPIO_WritePin(AMBER1_GPIO_Port, AMBER1_Pin, SET);
            HAL_GPIO_WritePin(AMBER2_GPIO_Port, AMBER2_Pin, SET);
            HAL_GPIO_WritePin(GREEN2_GPIO_Port, GREEN2_Pin, SET);

            if (one_second_passed) {
                counter1--;
                counter2--;
            }

            if (counter1 <= 0) {
                counter1 = duration_amber;
                state = AMBER1_RED2;
            }
            break;

        case AMBER1_RED2:
            HAL_GPIO_WritePin(AMBER1_GPIO_Port, AMBER1_Pin, RESET);
            HAL_GPIO_WritePin(RED2_GPIO_Port, RED2_Pin, RESET);
            HAL_GPIO_WritePin(RED1_GPIO_Port, RED1_Pin, SET);
            HAL_GPIO_WritePin(GREEN1_GPIO_Port, GREEN1_Pin, SET);
            HAL_GPIO_WritePin(AMBER2_GPIO_Port, AMBER2_Pin, SET);
            HAL_GPIO_WritePin(GREEN2_GPIO_Port, GREEN2_Pin, SET);

            if (one_second_passed) {
                counter1--;
                counter2--;
            }

            if (counter1 <= 0) {
                counter1 = duration_red;
                counter2 = duration_green;
                state = RED1_GREEN2;
            }
            break;
    }

    // Hiển thị LED cập nhật liên tục mỗi lần gọi task (100ms)
    //display_2digit_road1(counter1);
    //display_2digit_road2(counter2);
}

