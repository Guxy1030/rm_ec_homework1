#include "main.h"
#include "app_control.h"
#include "app_config.h"
#include "FreeRTOS.h"
#include "task.h"

void StartLedTask (void *argument)
{
	(void)argument;
	
	TickType_t last = xTaskGetTickCount ();
	uint32_t ledTick = 0U;
	Mode_t lastMode = (Mode_t)0xFF;
	
	for(;;)
	{
		State_t s;
		GetState(&s);
		
		if (s.mode != lastMode)
		{
			lastMode = s.mode ;
			ledTick = 0U;
			HAL_GPIO_WritePin (LED_GPIO_Port ,LED_Pin ,GPIO_PIN_SET);
		}
		
		switch(s.mode)
		{
			case WAIT:
				if(++ledTick >= LED_WAIT_HALFTICKS )
				{
					ledTick = 0U;
					HAL_GPIO_TogglePin(LED_GPIO_Port,LED_Pin);
				}
				break;
				
			case MANUAL :
				HAL_GPIO_WritePin (LED_GPIO_Port ,LED_Pin,GPIO_PIN_SET);
				ledTick = 0U;
				break;
			
			case AUTO:
				if (++ledTick >= LED_AUTO_HALFTICKS)
				{
					ledTick = 0U;
					HAL_GPIO_TogglePin (LED_GPIO_Port ,LED_Pin);
				}
				break;
				
				default:
					HAL_GPIO_WritePin(LED_GPIO_Port ,LED_Pin ,GPIO_PIN_RESET );
					break;
		}
		
		vTaskDelayUntil (&last,pdMS_TO_TICKS (LED_PERIOD_MS));
	}
}
