#include "main.h"
#include "app_control.h"
#include "app_links.h"
#include "app_config.h"
#include "FreeRTOS.h"
#include "task.h"
#include "CRCs.h"
#include <stdio.h>
#include "cmsis_os.h"

typedef enum 
{
	RX_HEAD = 0,
	RX_ANGLE,
	RX_CRC
}RXState_t;

static uint8_t rxByte;
static uint8_t rxFrame[3];
static uint8_t rxAngle;
static RXState_t rxState = RX_HEAD;

static void SendAngle (uint8_t deg)
{
	char buf[20];
	int n=snprintf (buf,sizeof(buf),"ANGLE=%u\r\n",(unsigned)deg);
	if (n>0)
	{
		HAL_UART_Transmit(&huart1,(uint8_t *)buf,(uint16_t )n,50U);
	}
}

static void ParserFeed(uint8_t i)
{
	switch(rxState)
	{
		case RX_HEAD:
			if (i == 0xA5U)
			{
				rxFrame[0] = i;
				rxState = RX_ANGLE;
			}
			break;
			
		case RX_ANGLE:
			if (i <= ANGLE_MAX )
			{
				rxFrame[1] = i;
				rxAngle = i;
				rxState = RX_CRC;
			}
			else
			{
				rxState = RX_HEAD;
			}
			break;
			
		case RX_CRC:
			rxFrame[2] = i;
			if (CRC08_Calculate(rxFrame,2U) == i)
			{
				SetHost(rxAngle);
				SendAngle(rxAngle);
				rxState = RX_HEAD;
			}
			else if (i == 0xA5U)
			{
				rxFrame[0] = i;
				rxState = RX_ANGLE ;
			}
			else
			{
				rxState = RX_HEAD;
			}
			break;
		
			default:
				rxState = RX_HEAD;
				break;
	}
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart ->Instance == USART1)
	{
		uint8_t i = rxByte;
		osMessageQueuePut (RxQueueHandle ,&i,0U,0U);
		HAL_UART_Receive_IT (&huart1,&rxByte,1U);
	}
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
	if (huart -> Instance == USART1)
	{
		HAL_UART_Receive_IT (&huart1,&rxByte,1U);
	}
}

void StartComTask(void *argument)
{
	(void)argument;
	HAL_UART_Receive_IT (&huart1,&rxByte,1U);
	
	for(;;)
	{
		uint8_t i;
		if (osMessageQueueGet (RxQueueHandle ,&i,NULL,osWaitForever )== osOK)
		{
			ParserFeed (i);
		}
	}
}
