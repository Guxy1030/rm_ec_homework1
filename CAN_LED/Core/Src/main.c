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
#include "can.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define BOARD_ROLE 1U
#define CAN_ID_CMD 0X123U
#define CAN_DLC_CMD 1U
#define MODE_STEADY 0U
#define MODE_BLINK 1U
#define KEY_DEBOUNCE 20U
#define BLINK_HALF 250U
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
volatile uint32_t key_edge_count = 0U;
volatile uint32_t can_err_count = 0U;
#if (BOARD_ROLE == 0U)
uint8_t tx_mode = MODE_STEADY ;
GPIO_PinState stable_level = GPIO_PIN_SET;
GPIO_PinState candidate_level = GPIO_PIN_SET;
uint32_t scan_last = 0U;
uint32_t candidate_since = 0U;
#else
volatile uint8_t led_mode = MODE_STEADY ;
volatile uint32_t can_rx_count = 0U;
uint32_t blink_last = 0U;
#endif
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void can_filter_init(void);
#if (BOARD_ROLE == 0U)
HAL_StatusTypeDef can_send_mode(uint8_t mode);
#endif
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
  MX_CAN_Init();
  /* USER CODE BEGIN 2 */
can_filter_init();

if (HAL_CAN_Start(&hcan) != HAL_OK)
{
	Error_Handler(); 
}	

if (HAL_CAN_ActivateNotification(&hcan,CAN_IT_RX_FIFO0_MSG_PENDING | CAN_IT_ERROR | CAN_IT_BUSOFF ) != HAL_OK)
{
	Error_Handler(); 
}
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		uint32_t now = HAL_GetTick();
		#if (BOARD_ROLE == 0U)
		if ((uint32_t )(now - scan_last) >= 1U)
		{
			GPIO_PinState level;
			scan_last = now;
			level = HAL_GPIO_ReadPin(KEY_GPIO_Port ,KEY_Pin );
			
			if (level != candidate_level )
			{
				candidate_level = level;
				candidate_since = now;
			}
			
			else if ((level != stable_level ) && ((uint32_t )(now - candidate_since ) >= KEY_DEBOUNCE ))
			{
				stable_level = level;
				if (stable_level == GPIO_PIN_SET)
				{
					uint8_t next_mode = (tx_mode == MODE_STEADY) ? MODE_BLINK : MODE_STEADY;
					if (can_send_mode(next_mode) == HAL_OK)
					{
						tx_mode = next_mode;
					}
				}
			}
		 }
		#else 
		if (led_mode == MODE_BLINK )
		{
			if((uint32_t )(now - blink_last) >= BLINK_HALF )
			{
				blink_last = now;
				HAL_GPIO_TogglePin(LED_GPIO_Port ,LED_Pin);  
			}
		}
		else
		{
			HAL_GPIO_WritePin(LED_GPIO_Port,LED_Pin,GPIO_PIN_RESET);
			blink_last = now;
		}
		#endif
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
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if (GPIO_Pin == KEY_Pin )
	{
		key_edge_count ++;
	}
}

void can_filter_init(void)
{
	CAN_FilterTypeDef filter = {0};
filter.FilterBank = 0U;
filter.FilterMode = CAN_FILTERMODE_IDMASK ;
filter.FilterScale = CAN_FILTERSCALE_32BIT ;
filter.FilterIdHigh = (uint16_t )(CAN_ID_CMD << 5U);
filter.FilterIdLow = 0U;
filter.FilterMaskIdHigh = (uint16_t )(0x7FFU << 5U);
filter.FilterMaskIdLow = 0x0006U;
filter.FilterFIFOAssignment = CAN_FILTER_FIFO0 ;
filter.FilterActivation = ENABLE;
filter.SlaveStartFilterBank = 14U;

if (HAL_CAN_ConfigFilter(&hcan,&filter ) != HAL_OK)
{
	Error_Handler(); 
} 	
}

void HAL_CAN_ErrorCallback(CAN_HandleTypeDef *hcan)
{
	(void)hcan;
	can_err_count ++;
}

#if (BOARD_ROLE == 0U)
HAL_StatusTypeDef can_send_mode(uint8_t mode)
{
	CAN_TxHeaderTypeDef tx_header = {0};
	uint8_t tx_data[1];
	uint32_t mailbox = 0U;
	if(HAL_CAN_GetTxMailboxesFreeLevel(&hcan) == 0U)
	{
		return HAL_BUSY;
	}
	
	tx_header.StdId = CAN_ID_CMD ;
	tx_header.IDE = CAN_ID_STD ;
	tx_header.RTR = CAN_RTR_DATA ;
	tx_header.DLC = CAN_DLC_CMD ;
	tx_header.TransmitGlobalTime = DISABLE ;
	tx_data[0] = mode;
	
	return HAL_CAN_AddTxMessage(&hcan,&tx_header,tx_data,&mailbox );  
}

#else
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
	CAN_RxHeaderTypeDef rx_header;
	uint8_t rx_data[8] = {0};
	if (HAL_CAN_GetRxMessage(hcan,CAN_RX_FIFO0 ,&rx_header,rx_data) != HAL_OK)
	{
		can_err_count ++;
		return;
	}
	
	if ((rx_header.IDE != CAN_ID_STD) ||(rx_header.RTR != CAN_RTR_DATA) || (rx_header.DLC != CAN_DLC_CMD) || (rx_header.StdId != CAN_ID_CMD))
	{
		can_err_count ++;
		return;
	}
led_mode = (rx_data[0] == MODE_BLINK) ? MODE_BLINK : MODE_STEADY;
can_rx_count++;
}
#endif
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
