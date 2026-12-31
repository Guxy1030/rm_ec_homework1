#ifndef __APP_LINKS_H__
#define __APP_LINKS_H__

#include "main.h"
#include "cmsis_os.h"

extern ADC_HandleTypeDef hadc1;
extern TIM_HandleTypeDef htim3;
extern UART_HandleTypeDef huart1;
extern osMutexId_t controlMutexHandle;
extern osMessageQueueId_t RxQueueHandle;

#endif
