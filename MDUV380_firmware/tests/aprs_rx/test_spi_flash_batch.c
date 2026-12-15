#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "hardware/SPI_Flash.h"
#include "main.h"

#define FLASH_SIZE       (16U * 1024U * 1024U)
#define SECTOR_SIZE      4096U
#define CMD_PAGE_PROGRAM 0x02U
#define CMD_SECTOR_ERASE 0x20U
#define CMD_READ_DATA    0x03U
#define CMD_READ_STATUS  0x05U

SPI_HandleTypeDef hspi1;
SPI_HandleTypeDef hspi2;

static uint8_t flash[FLASH_SIZE];
static uint32_t erasedSectors[16];
static size_t eraseCount;
static size_t readCount;
static uint8_t command;
static uint32_t commandAddress;
static uint32_t pageAddress;
static unsigned transmitCount;
static int fails;

#define CHECK(condition) do { \
	if (!(condition)) { \
		printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #condition); \
		fails++; \
	} \
} while (0)

void HAL_GPIO_WritePin(void *port, uint16_t pin, GPIO_PinState state)
{
	(void)port;
	(void)pin;
	transmitCount = 0U;
	(void)state;
}

int HAL_SPI_Transmit(SPI_HandleTypeDef *spi, uint8_t *data, uint16_t size, uint32_t timeout)
{
	(void)spi;
	(void)timeout;

	if (transmitCount++ == 0U)
	{
		command = data[0];
		commandAddress = ((size >= 4U) ?
				(((uint32_t)data[1] << 16) | ((uint32_t)data[2] << 8) | data[3]) : 0U);

		if (command == CMD_READ_DATA)
		{
			readCount++;
		}
		else if (command == CMD_SECTOR_ERASE)
		{
			uint32_t sector = commandAddress & ~(SECTOR_SIZE - 1U);
			CHECK(eraseCount < (sizeof(erasedSectors) / sizeof(erasedSectors[0])));
			if (eraseCount < (sizeof(erasedSectors) / sizeof(erasedSectors[0])))
			{
				erasedSectors[eraseCount++] = sector;
			}
			memset(&flash[sector], 0xFF, SECTOR_SIZE);
		}
		else if (command == CMD_PAGE_PROGRAM)
		{
			pageAddress = commandAddress & ~(256U - 1U);
		}
	}
	else if ((command == CMD_PAGE_PROGRAM) && (size == 256U))
	{
		for (uint32_t i = 0; i < 256U; i++)
		{
			flash[pageAddress + i] &= data[i];
		}
	}

	return 0;
}

int HAL_SPI_Receive(SPI_HandleTypeDef *spi, uint8_t *data, uint16_t size, uint32_t timeout)
{
	(void)spi;
	(void)timeout;

	if (command == CMD_READ_DATA)
	{
		memcpy(data, &flash[commandAddress], size);
	}
	else if ((command == CMD_READ_STATUS) && (size > 0U))
	{
		data[0] = 0U;
	}
	return 0;
}

int HAL_SPI_TransmitReceive(SPI_HandleTypeDef *spi, uint8_t *tx, uint8_t *rx, uint16_t size, uint32_t timeout)
{
	(void)spi;
	(void)tx;
	(void)rx;
	(void)size;
	(void)timeout;
	return 0;
}

void osDelay(uint32_t ticks)
{
	(void)ticks;
}

static void clearCounters(void)
{
	eraseCount = 0U;
	readCount = 0U;
}

int main(void)
{
	memset(flash, 0xA5, sizeof(flash));

	const uint8_t first[] = { 0x11, 0x22, 0x33 };
	const uint8_t second[] = { 0x44, 0x55, 0x66 };
	SPI_Flash_Write_t sameSector[] =
	{
		{ 0x1010U, first, sizeof(first) },
		{ 0x1FFBU, second, sizeof(second) }
	};
	clearCounters();
	CHECK(SPI_Flash_writeBatch(sameSector, sizeof(sameSector) / sizeof(sameSector[0])));
	CHECK(eraseCount == 1U && erasedSectors[0] == 0x1000U);
	CHECK(memcmp(&flash[0x1010U], first, sizeof(first)) == 0);
	CHECK(memcmp(&flash[0x1FFBU], second, sizeof(second)) == 0);
	CHECK(flash[0x100FU] == 0xA5U && flash[0x1FFAU] == 0xA5U && flash[0x2000U] == 0xA5U);

	const uint8_t crossing[] = { 0x10, 0x20, 0x30, 0x40 };
	const uint8_t overwrite[] = { 0x50 };
	SPI_Flash_Write_t twoSectors[] =
	{
		{ 0x2FFEU, crossing, sizeof(crossing) },
		{ 0x3000U, overwrite, sizeof(overwrite) }
	};
	clearCounters();
	CHECK(SPI_Flash_writeBatch(twoSectors, sizeof(twoSectors) / sizeof(twoSectors[0])));
	CHECK(eraseCount == 2U);
	CHECK(erasedSectors[0] == 0x2000U && erasedSectors[1] == 0x3000U);
	CHECK(flash[0x2FFEU] == 0x10U && flash[0x2FFFU] == 0x20U);
	CHECK(flash[0x3000U] == 0x50U && flash[0x3001U] == 0x40U);
	CHECK(flash[0x3002U] == 0xA5U);

	const uint8_t farUpdate[] = { 0x6AU };
	SPI_Flash_Write_t disjointSectors[] =
	{
		{ 0x5000U, farUpdate, sizeof(farUpdate) },
		{ 0x7000U, farUpdate, sizeof(farUpdate) }
	};
	clearCounters();
	CHECK(SPI_Flash_writeBatch(disjointSectors, sizeof(disjointSectors) / sizeof(disjointSectors[0])));
	CHECK(eraseCount == 2U);
	CHECK(erasedSectors[0] == 0x5000U && erasedSectors[1] == 0x7000U);
	CHECK(flash[0x6000U] == 0xA5U);

	SPI_Flash_Write_t orderedSectors[] =
	{
		{ 0x9000U, farUpdate, sizeof(farUpdate) },
		{ 0x8000U, farUpdate, sizeof(farUpdate) }
	};
	clearCounters();
	CHECK(SPI_Flash_writeBatch(orderedSectors, sizeof(orderedSectors) / sizeof(orderedSectors[0])));
	CHECK(eraseCount == 2U);
	CHECK(erasedSectors[0] == 0x9000U && erasedSectors[1] == 0x8000U);

	memset(SPI_Flash_sectorbuffer, 0x3C, SECTOR_SIZE);
	SPI_Flash_Write_t inPlace = { 0x4000U, SPI_Flash_sectorbuffer, SECTOR_SIZE };
	clearCounters();
	CHECK(SPI_Flash_writeBatch(&inPlace, 1U));
	CHECK(eraseCount == 1U && erasedSectors[0] == 0x4000U);
	CHECK(readCount == 0U);
	CHECK(flash[0x4000U] == 0x3CU && flash[0x4FFFU] == 0x3CU);

	uint8_t small[2] = { 1U, 2U };
	SPI_Flash_Write_t invalid = { FLASH_SIZE - 1U, small, sizeof(small) };
	clearCounters();
	CHECK(SPI_Flash_writeBatch(&invalid, 1U) == false);
	CHECK(eraseCount == 0U);
	CHECK(SPI_Flash_writeBatch(NULL, 1U) == false);
	CHECK(SPI_Flash_writeBatch(NULL, 0U));

	printf(fails ? "SPI flash batch: %d FAILED\n" : "SPI flash batch: all OK\n", fails);
	return fails ? 1 : 0;
}
