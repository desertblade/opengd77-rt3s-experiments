// Host stub of main.h for test_gps (interfaces/gps.c built for the host, STM32 UART/DMA/GPIO faked).
#ifndef _TEST_GPS_MAIN_H_
#define _TEST_GPS_MAIN_H_

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

typedef int32_t time_t_custom;

#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#endif

uint32_t ticksGetMillis(void);
void Error_Handler(void);

// UART / DMA: the test feeds gpsProcessChar() directly, as the DMA callbacks do
typedef struct
{
	int Instance;
	struct { uint32_t BaudRate, WordLength, StopBits, Parity, Mode, HwFlowCtl, OverSampling; } Init;
} UART_HandleTypeDef;
typedef struct { int dummy; } DMA_HandleTypeDef;
extern UART_HandleTypeDef huart1;
extern DMA_HandleTypeDef hdma_usart1_rx;

#define HAL_OK                       0
#define HAL_DMA_STATE_BUSY           2
#define HAL_DMA_GetState(h)          HAL_DMA_STATE_BUSY
#define HAL_UART_Init(h)             HAL_OK
#define HAL_UART_Receive_DMA(h, b, s) HAL_OK
#define HAL_UART_DMAStop(h)          HAL_OK
#define USART1                       1
#define UART_WORDLENGTH_8B           0
#define UART_STOPBITS_1              0
#define UART_PARITY_NONE             0
#define UART_MODE_RX                 0
#define UART_HWCONTROL_NONE          0
#define UART_OVERSAMPLING_16         0

// GPS power pin
typedef struct { uint32_t MODER; } GPIO_TypeDef;
extern GPIO_TypeDef gpioaStub;
#define GPIOA                        (&gpioaStub)
#define GPIO_MODER_MODER9_Msk        0U
#define GPIO_MODER_MODER9_0          0U
#define GPIO_PIN_9                   0U
#define GPIO_PIN_SET                 1U
#define GPIO_PIN_RESET               0U
#define HAL_GPIO_WritePin(p, n, v)   ((void)0)

#endif
