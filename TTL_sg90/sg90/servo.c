#include "servo.h"
#include "tim.h"

void Servo_Init(void)
{
	Servo_SetAngle(90);
}

void Servo_SetAngle(uint8_t deg)
{
	uint16_t ccr;
	if (deg>180)
	{
		deg = 180;
	}
	ccr = 500 + 2000*deg / 180;
	__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1,ccr);  
}
