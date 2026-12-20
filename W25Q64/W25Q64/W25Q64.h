#ifndef __W25Q64_H__
#define __W25Q64_H__
#include  "main.h"

#define W25Q64_CMD_WRITE_ENABLE 0X06U
#define W25Q64_CMD_READ_SR1 0X05U
#define W25Q64_CMD_PAGE_PROGRAM 0X02U
#define W25Q64_CMD_READ_DATA 0X03U 
#define W25Q64_CMD_SECTOR_ERASE 0X20U
#define W25Q64_CMD_JEDEC_ID 0X9FU
#define W25Q64_JEDEC_ID_MFR 0XEFU
#define W25Q64_JEDEC_ID_TYPE 0X40U
#define W25Q64_JEDEC_ID_CAP 0X17U
#define W25Q64_SPI_TIMEOUT 20U
#define W25Q64_PAGE_SIZE 256U
#define W25Q64_BUSY_TIMEOUT 500U


HAL_StatusTypeDef W25Q64_ReadID(uint8_t *id);
HAL_StatusTypeDef W25Q64_Init(void);
HAL_StatusTypeDef W25Q64_SectorErase(uint32_t ad);
HAL_StatusTypeDef W25Q64_PageProgram(uint32_t ad,const uint8_t *data,uint16_t size);
HAL_StatusTypeDef W25Q64_ReadData(uint32_t ad,uint8_t *data,uint16_t size);


#endif /* __W25Q64_H__ */

