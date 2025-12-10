/*
 * scheduler.c
 *
 *  Created on: Nov 1, 2025
 *      Author: Admin
 */
/*
 * scheduler.c
 *
 * Created on: Nov 1, 2025
 * Author: Admin
 */
#include "scheduler.h"

/* Khai báo mảng tĩnh các Task */
sTask SCH_tasks_G[SCH_MAX_TASKS];
uint8_t current_index_task = 0;

void SCH_Init(void) {
    current_index_task = 0;
    // Xóa danh sách task khi khởi động (tùy chọn)
    for (int i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_tasks_G[i].pTask = 0;
    }
}

void SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD) {
    if (current_index_task < SCH_MAX_TASKS) {
        SCH_tasks_G[current_index_task].pTask = pFunction;
        SCH_tasks_G[current_index_task].Delay = DELAY;
        SCH_tasks_G[current_index_task].Period = PERIOD;
        SCH_tasks_G[current_index_task].RunMe = 0;

        // Gán TaskID bằng chính index hiện tại
        SCH_tasks_G[current_index_task].TaskID = current_index_task;

        current_index_task++;
    }
}

void SCH_Update(void) {
    for (int i = 0; i < current_index_task; i++) {
        if (SCH_tasks_G[i].Delay > 0) {
            SCH_tasks_G[i].Delay--;
        } else {
            SCH_tasks_G[i].Delay = SCH_tasks_G[i].Period;
            SCH_tasks_G[i].RunMe += 1;
        }
    }
}

void SCH_Dispatch_Tasks(void) {
    for (int i = 0; i < current_index_task; i++) {
        if (SCH_tasks_G[i].RunMe > 0) {
            SCH_tasks_G[i].RunMe--;

            // Thực thi task
            (*SCH_tasks_G[i].pTask)();

            // Nếu là task chạy 1 lần (Period = 0), xóa sau khi chạy
            if (SCH_tasks_G[i].Period == 0) {
                SCH_Delete(i);
                // Sau khi xóa, mảng bị dồn lại, cần giảm i để không bỏ sót task kế tiếp
                i--;
            }
        }
    }
}

void SCH_Delete(uint32_t ID) {
    // Không xử lý nếu ID không hợp lệ hoặc không có task nào
    if (ID >= current_index_task || current_index_task == 0) {
        return;
    }

    // Dồn mảng từ vị trí ID về sau lên trước 1 đơn vị
    for (int i = ID; i < current_index_task - 1; i++) {
        SCH_tasks_G[i] = SCH_tasks_G[i + 1];
        // Cập nhật lại TaskID để khớp với index mới
        SCH_tasks_G[i].TaskID = i;
    }

    // Xóa phần tử cuối cùng (đã được dồn lên)
    SCH_tasks_G[current_index_task - 1].pTask = 0;
    SCH_tasks_G[current_index_task - 1].Delay = 0;
    SCH_tasks_G[current_index_task - 1].Period = 0;
    SCH_tasks_G[current_index_task - 1].RunMe = 0;

    current_index_task--;
}


















//#include "scheduler.h"
//
//sTasks SCH_tasks_G[SCH_MAX_TASKS];
//uint8_t current_index_task = 0;
//
//void SCH_Init(void){
//	current_index_task = 0;
//}
//
//void SCH_Add_Task(void(*pFunction)(), uint32_t DELAY, uint32_t PERIOD){
//	if(current_index_task < SCH_MAX_TASKS){
//
//		SCH_tasks_G[current_index_task].ptask = pFunction;
//		SCH_tasks_G[current_index_task].Delay = DELAY;
//		SCH_tasks_G[current_index_task].Period = PERIOD;
//		SCH_tasks_G[current_index_task].RunMe = 0;
//
//		SCH_tasks_G[current_index_task].TaskID = current_index_task;
//
//		current_index_task++;
//	}
//}
//
//void SCH_Update(void){
//	for(int i= 0; i < current_index_task; i++){
//		if(SCH_tasks_G[i].Delay > 0){
//			SCH_tasks_G[i].Delay--;
//		}else{
//			SCH_tasks_G[i].Delay = SCH_tasks_G[i].Period;
//			SCH_tasks_G[i].RunMe += 1;
//		}
//	}
//}
//
//void SCH_Dispatch_Tasks(void){
//	for(int i = 0; i < current_index_task; i++){
//		if(SCH_tasks_G[i].RunMe > 0){
//			SCH_tasks_G[i].RunMe--;
//			(*SCH_tasks_G[i].ptask)();
//			//delete
//			if(SCH_tasks_G[i].Period == 0){
//				SCH_Delete(SCH_tasks_G[i].TaskID);
//			}
//		}
//	}
//}
//
//void SCH_Delete(uint32_t ID){
//	if (ID >= current_index_task) return;
//
//	for (uint32_t i = ID; i < current_index_task - 1; i++) {
//		SCH_tasks_G[i] = SCH_tasks_G[i + 1];
//		SCH_tasks_G[i].Taskid = i;
//	}
//	current_index_task--;
//}
