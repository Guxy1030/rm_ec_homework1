#include "app_control.h"
#include "app_links.h"
#include "app_config.h"

static State_t state =
{
	WAIT,
	90U,
	90U
};

void GetState(State_t *out)
{
	osMutexAcquire (controlMutexHandle,osWaitForever );
	*out = state;
	osMutexRelease (controlMutexHandle );
}

void NextMode(void)
{
	osMutexAcquire (controlMutexHandle ,osWaitForever );
	switch (state.mode)
	{
		case WAIT:
			state.mode = MANUAL;
			break;

		case MANUAL:
			state.mode = AUTO;
			break;
		
		default:
			state.mode = WAIT;
			break;
	}
	
	osMutexRelease(controlMutexHandle );
		
}

void SetManual(uint16_t deg)
{
	if (deg > ANGLE_MAX )
	{
		deg = ANGLE_MAX ;
	}
	osMutexAcquire (controlMutexHandle ,osWaitForever );
	state.manual = deg;
	osMutexRelease (controlMutexHandle );
}

void SetHost(uint16_t deg)
{
	if (deg > ANGLE_MAX )
	{
		deg = ANGLE_MAX ;
	}
	osMutexAcquire (controlMutexHandle ,osWaitForever );
	state.host = deg;
	osMutexRelease (controlMutexHandle );
}


