/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "spi.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include "W25Q64.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef enum
{
	WAIT_SOF = 0,
	READ_LEN,
	READ_CMD,
	READ_DATA,
	READ_CRC
}step_t;

typedef struct
{
	step_t state;
	uint8_t len;
	uint8_t cmd;
	uint8_t data[32];
	uint8_t idx;
	uint8_t crc;
}parser_t;

typedef struct
{
	uint8_t len;
	uint8_t cmd;
	uint8_t data[32];
}frame_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
#define RING_SIZE 64U
#define DATA_MAX 32U
#define CMD_WRITE 0x01U
#define CMD_READ 0x02U
#define FLASH_ADDRESS 0x000000UL

uint8_t ring[RING_SIZE];
volatile uint16_t ring_head = 0U;
volatile uint16_t ring_tail = 0U;
uint8_t rx_byte = 0U;

parser_t parser;
frame_t rx_frame;
uint8_t frame_ready = 0U;
uint32_t crc_error = 0U;
uint32_t len_err = 0U;


/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void ring_push(uint8_t b);
uint8_t ring_pop(uint8_t *b);
uint8_t crc8_upd(uint8_t crc,uint8_t data);
void parser_reset(void);
void parser_feed(uint8_t byte);
void app_cmd(const frame_t *f);
 
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_SPI1_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
if (W25Q64_Init() != HAL_OK)
{
  uint8_t msg[] = "FLASH ERROR\r\n";
	HAL_UART_Transmit(&huart1 ,msg,(uint16_t )(sizeof(msg) - 1U),100U);  
}	
parser.state = WAIT_SOF ;
HAL_UART_Receive_IT(&huart1 ,&rx_byte,1U); 
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		uint8_t b;
		while(ring_pop(&b) != 0U)
		{
			parser_feed(b);
			if (frame_ready != 0U)
			{
				app_cmd(&rx_frame );
				frame_ready = 0U;
			}
		}
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart->Instance == USART1 )
	{
		ring_push(rx_byte );
		HAL_UART_Receive_IT(&huart1,&rx_byte,1U);  
	}
}

void ring_push(uint8_t b)
{
	uint16_t next = (uint16_t )((ring_head + 1U) % RING_SIZE );
	if (next != ring_tail)
	{
		ring[ring_head] = b;
		__DMB();
		ring_head = next; 
	}
}

uint8_t ring_pop(uint8_t *b)
{
	if (ring_tail == ring_head )
	{
		return 0U;
	}
	__DMB();
	*b = ring[ring_tail];
	__DMB();
	ring_tail = (uint16_t )(ring_tail + 1U) % RING_SIZE ;
	return 1U;
}

uint8_t crc8_upd(uint8_t crc,uint8_t data)
{
	uint8_t i;
	crc ^= data;
	for (i=0U;i<8U;i++)
	{
		crc = (crc & 0x80U) ? (uint8_t )((crc << 1U) ^ 0x31U) : (uint8_t )(crc << 1U);
	}
	return crc;
}

void parser_reset(void)
{
	parser.state =WAIT_SOF;
	parser.idx = 0U; 
}

void parser_feed(uint8_t byte)
{
	switch (parser.state)
	{
		case WAIT_SOF :
			if (byte == 0xA5U)
			{
				parser.crc = crc8_upd(0xFFU,byte);
				parser.state = READ_LEN ;
			}
			break;
		
		case READ_LEN :
			if (byte > DATA_MAX )
			{
				len_err ++;
				parser_reset();
				break;				
			}
			parser.len = byte;
			parser.crc = crc8_upd(parser.crc,byte);
			parser.state = READ_CMD;
			break;
			
		case READ_CMD :
		parser.cmd = byte;
		parser.crc = crc8_upd(parser.crc,byte);
		parser.idx = 0U;
		parser.state = (parser.len == 0U)? READ_CRC :READ_DATA ;
		break;
		
		case READ_DATA :
			parser.data[parser.idx++] = byte;
		  parser.crc = crc8_upd(parser.crc,byte);
			if (parser.idx >= parser.len)
			{
				parser.state = READ_CRC ;
			}
			break;
	
		case READ_CRC :
			if  (byte == parser.crc)
			{
				if (frame_ready == 0U)
				{
					rx_frame.len = parser.len;
					rx_frame.cmd = parser.cmd;
					memcpy(rx_frame.data,parser.data,parser.len);
					frame_ready = 1U;
				}
			}
			else
			{
				crc_error ++;
			}
			parser_reset();
			break;
		
		default :
			parser_reset();
	    break;
			
	}
}

void app_cmd(const frame_t *f)
{
	uint8_t buf[4];
	uint32_t val;
	char out[48];
	int n;
	if ((f->cmd == CMD_WRITE ) && (f->len == 4U))
	{
		val = ((uint32_t )f->data[0]<<24) |
					((uint32_t )f->data[1]<<16) |
					((uint32_t )f->data[2]<<8)  |
					((uint32_t )f->data[3]);
		if ((W25Q64_SectorErase(FLASH_ADDRESS) == HAL_OK) && (W25Q64_PageProgram(FLASH_ADDRESS,f->data,4U) == HAL_OK))
		{
			n = sprintf(out,"OK %lu\r\n",(unsigned long)val);
		}
		else 
		{
			n = sprintf(out,"ERROR\r\n");
		}
	}
	
	else if ((f->cmd == CMD_READ ) && (f->len == 0U))
	{
		if (W25Q64_ReadData(FLASH_ADDRESS,buf,4U) == HAL_OK)
		{
			val = ((uint32_t)buf[0] <<24) |
						((uint32_t)buf[1] <<16) |
						((uint32_t)buf[2] <<8)  |
						((uint32_t)buf[3]);
			n = sprintf(out,"%lu\r\n",(unsigned long)val);
			
		}
		else 
		{
			n = sprintf(out ,"ERROR\r\n");
		}
	}
	
	else
	{
		return;
	}
	
	HAL_UART_Transmit(&huart1 ,(uint8_t *)out,(uint16_t )n,100U); 
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
