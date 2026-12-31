#include "main.h"
#include "app_control.h"
#include "app_links.h"
#include "app_config.h"
#include "FreeRTOS.h"
#include "task.h"

void StartServoTask (void *argument)
{
	(void)argument;
	
	TickType_t last = xTaskGetTickCount ();
	float current = 90.0F;
	const float step = SERVO_STEP ;
	
	for(;;)
	{
		State_t s;
		GetState (&s);
		
		float target = 90.0F;
		switch (s.mode)
		{
			case WAIT:
				target = 90.0F;
				break;
			
			case MANUAL:
				target = (float)s.manual;
				break;
			
			case AUTO:
				target = (float)s.host;
				break;
			
			default:
				target = 90.0F;
				break;
		}
		
		float delta = target - current;
		if (delta > step)
		{
			delta = step;
		}
		if (delta < -step)
		{
			delta = -step;
		}
		current += delta;
		
		uint16_t ccr = (uint16_t )(SERVO_CCR_MIN + (float )(SERVO_CCR_MAX - SERVO_CCR_MIN )* current/(float)ANGLE_MAX +0.5F);
		__HAL_TIM_SET_COMPARE (&htim3,TIM_CHANNEL_1 ,ccr);
		vTaskDelayUntil (&last,pdMS_TO_TICKS (_SERVO_PERIOD_MS ));
	}
}
