#include "LM75A.h"
#include "i2c.h"

uint8_t LM75A_readtemp(int16_t *temp_x10)
{
	uint8_t raw[2];
	int16_t val;
	
	if (HAL_I2C_Mem_Read(&hi2c1,LM75A_ADDERSS ,LM75A_REG_TEMP ,I2C_MEMADD_SIZE_8BIT ,raw,2,100) != HAL_OK)
	{
		return 1;
		
	}
	
	val = (int16_t)((uint16_t)raw[0] << 8 | raw[1]);
	*temp_x10 = (int16_t)((int32_t)val*10/256);
	
	return 0;
	
}
