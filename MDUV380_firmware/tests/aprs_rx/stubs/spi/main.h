#ifndef APRS_RX_SPI_TEST_MAIN_H
#define APRS_RX_SPI_TEST_MAIN_H

#include <stdint.h>

typedef struct
{
	int unused;
} SPI_HandleTypeDef;

typedef enum
{
	GPIO_PIN_RESET = 0,
	GPIO_PIN_SET = 1
} GPIO_PinState;

extern SPI_HandleTypeDef hspi1;
extern SPI_HandleTypeDef hspi2;

#define SPI_Flash_CS_GPIO_Port ((void *)0)
#define SPI_Flash_CS_Pin       0U
#define HAL_MAX_DELAY          0xFFFFFFFFU

void HAL_GPIO_WritePin(void *port, uint16_t pin, GPIO_PinState state);
int HAL_SPI_Transmit(SPI_HandleTypeDef *spi, uint8_t *data, uint16_t size, uint32_t timeout);
int HAL_SPI_Receive(SPI_HandleTypeDef *spi, uint8_t *data, uint16_t size, uint32_t timeout);
int HAL_SPI_TransmitReceive(SPI_HandleTypeDef *spi, uint8_t *tx, uint8_t *rx, uint16_t size, uint32_t timeout);

#endif
