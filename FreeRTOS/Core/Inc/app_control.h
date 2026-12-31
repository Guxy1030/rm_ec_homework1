#ifndef __APP_CONTROL_H__
#define __APP_CONTROL_H__

#include <stdint.h>

typedef enum
{
	WAIT=0,
	MANUAL,
	AUTO
}Mode_t;

typedef struct
{
	Mode_t mode;
	uint16_t manual;
	uint16_t host;
}State_t;

void GetState(State_t *out);
void NextMode(void);
void SetManual(uint16_t deg);
void SetHost(uint16_t deg);

#endif
