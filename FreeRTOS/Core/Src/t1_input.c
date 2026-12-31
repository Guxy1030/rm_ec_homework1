#include "main.h"
#include "app_control.h"
#include "app_links.h"
#include "app_config.h"
#include "FreeRTOS.h"
#include "task.h"

void StartInputTask(void *argument)
{
	(void)argument;
	
	TickType_t last = xTaskGetTickCount ();
	uint16_t filt = HAL_ADC_GetValue (&hadc1);
	uint8_t stable = (uint8_t )HAL_GPIO_ReadPin (KEY_GPIO_Port ,KEY_Pin);
	uint8_t cnt = 0U;
	
	for (;;)
	{
		uint16_t raw = HAL_ADC_GetValue (&hadc1);
		filt = (uint16_t )(((uint32_t )filt *FILTER_OLD +raw)/FILTER_DIV );
		uint16_t deg = (uint16_t)(((uint32_t)filt * ANGLE_MAX + (ADC_MAX / 2U)) / ADC_MAX);
		SetManual (deg);
		
		uint8_t level = (uint8_t )HAL_GPIO_ReadPin (KEY_GPIO_Port ,KEY_Pin );
		if (level == stable)
		{
			cnt = 0U;
		}
		else if (++cnt >= KEY_DEBOUNCE_CNT)
		{
			uint8_t old = stable;
			stable = level;
			cnt = 0U;
			if (old == 1U && stable == 0U)
			{
				NextMode();
			}
		}
		vTaskDelayUntil (&last,pdMS_TO_TICKS (INPUT_PERIOD_MS ));
	}
}
