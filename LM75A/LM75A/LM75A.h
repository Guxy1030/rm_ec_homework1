#ifndef __LM75A_H__
#define __LM75A_H__
#include <stdint.h>

#define LM75A_ADDERSS (0X48U << 1)
#define LM75A_REG_TEMP 0X00U

uint8_t LM75A_readtemp(int16_t *temp_x10);

#endif
