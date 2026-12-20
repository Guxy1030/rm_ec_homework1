#include "W25Q64.h"
#include "spi.h"

#define W25Q64_CS_LOW()  HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_RESET)
#define W25Q64_CS_HIGH() HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_SET)


static HAL_StatusTypeDef W25Q64_Write_Enable(void)
{
	uint8_t cmd = W25Q64_CMD_WRITE_ENABLE;
	HAL_StatusTypeDef status;
	W25Q64_CS_LOW();
	status = HAL_SPI_Transmit(&hspi1 ,&cmd,1U,W25Q64_SPI_TIMEOUT );
	W25Q64_CS_HIGH();
	return status;
}

static HAL_StatusTypeDef W25Q64_Read_sr1(uint8_t *sr)
{
	uint8_t cmd = W25Q64_CMD_READ_SR1 ;
	HAL_StatusTypeDef status;
	W25Q64_CS_LOW();
	status = HAL_SPI_Transmit(&hspi1 ,&cmd,1U,W25Q64_SPI_TIMEOUT );
	if (status == HAL_OK )
	{
		status = HAL_SPI_Receive (&hspi1,sr,1U,W25Q64_SPI_TIMEOUT );
	}
	W25Q64_CS_HIGH();
return status;	
}

static HAL_StatusTypeDef W25Q64_Wait_Busy(uint32_t timeout)
{
	uint32_t start = HAL_GetTick();
	uint8_t sr;
	HAL_StatusTypeDef status;
	
	do
	{
		status = W25Q64_Read_sr1(&sr);
		if (status != HAL_OK)
		{
			return status;
		}
		if ((sr & 0x01U) == 0U)
		{
			return HAL_OK;
		}
	}while((uint32_t )(HAL_GetTick() - start) < timeout);

return HAL_TIMEOUT ;  
}

HAL_StatusTypeDef W25Q64_ReadID(uint8_t *id)
{
	uint8_t cmd = W25Q64_CMD_JEDEC_ID;
	HAL_StatusTypeDef status;
	if (id == NULL)
	{
		return HAL_ERROR;
	}		
	W25Q64_CS_LOW();
	status = HAL_SPI_Transmit(&hspi1,&cmd,1U,W25Q64_SPI_TIMEOUT);
	if (status == HAL_OK)
	{
		status = HAL_SPI_Receive(&hspi1,id,3U,W25Q64_SPI_TIMEOUT);
	}
	W25Q64_CS_HIGH();
	return status;
}

HAL_StatusTypeDef W25Q64_Init(void)
{
	uint8_t id[3];
	if (W25Q64_ReadID(id) != HAL_OK)
	{
		return HAL_ERROR ;
	}
	if ((id[0] != W25Q64_JEDEC_ID_MFR ) || (id[1] != W25Q64_JEDEC_ID_TYPE ||id[2] != W25Q64_JEDEC_ID_CAP ))
	{
		return HAL_ERROR;
	}
	
	return HAL_OK;
	
}

HAL_StatusTypeDef W25Q64_SectorErase(uint32_t ad)
{
	uint8_t packet[4];
	HAL_StatusTypeDef status;
	packet[0] = W25Q64_CMD_SECTOR_ERASE;
  packet[1] = (uint8_t )(ad >> 16);
	packet[2] = (uint8_t )(ad >> 8);
	packet[3] = (uint8_t )(ad);
	status = W25Q64_Write_Enable();
	if (status != HAL_OK)
	{
		return status;
	}
	W25Q64_CS_LOW();
	status = HAL_SPI_Transmit(&hspi1 ,packet,4U,W25Q64_SPI_TIMEOUT);
	W25Q64_CS_HIGH(); 
	if (status != HAL_OK)
	{
		return status;
	}
	return W25Q64_Wait_Busy(W25Q64_BUSY_TIMEOUT ); 
}


HAL_StatusTypeDef W25Q64_PageProgram(uint32_t ad,const uint8_t *data,uint16_t size)
{
	uint8_t packet[4];
	HAL_StatusTypeDef status;
	if ((data == NULL) || (size == 0U) ||(size > W25Q64_PAGE_SIZE ))
	{
		return HAL_ERROR ;
	}		
	packet[0] = W25Q64_CMD_PAGE_PROGRAM ;
	packet[1] = (uint8_t )(ad >> 16);
	packet[2] = (uint8_t )(ad >>8);
	packet[3] = (uint8_t )(ad);
	status = W25Q64_Write_Enable();
	if (status != HAL_OK)
	{
		return status;
	}
	W25Q64_CS_LOW();
	status = HAL_SPI_Transmit(&hspi1,packet,4U,W25Q64_SPI_TIMEOUT ); 
	if (status == HAL_OK)
	{
		status = HAL_SPI_Transmit(&hspi1 ,(uint8_t *)data,size,W25Q64_SPI_TIMEOUT );
	}
	W25Q64_CS_HIGH();
	if (status != HAL_OK)
	{
		return status;
	}		
	return W25Q64_Wait_Busy(W25Q64_BUSY_TIMEOUT );	
	
}	


HAL_StatusTypeDef W25Q64_ReadData(uint32_t ad,uint8_t *data,uint16_t size)
{
	uint8_t packet[4];
	HAL_StatusTypeDef status;
	if ((data == NULL) || (size == 0U))
	{
		return HAL_ERROR;
	}
	packet[0] = W25Q64_CMD_READ_DATA;
	packet[1] = (uint8_t )(ad >> 16);
	packet[2] = (uint8_t )(ad >> 8);
	packet[3] = (uint8_t )(ad);
	W25Q64_CS_LOW();
	status = HAL_SPI_Transmit(&hspi1 ,packet ,4U,W25Q64_SPI_TIMEOUT );
	if (status == HAL_OK)
	{
		status = HAL_SPI_Receive(&hspi1 ,data,size,W25Q64_SPI_TIMEOUT ); 
	}
	W25Q64_CS_HIGH();
	return status;	
}
