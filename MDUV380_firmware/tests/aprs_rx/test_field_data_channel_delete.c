#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "functions/aprsText.h"
#include "functions/fieldData.h"
#include "hardware/SPI_Flash.h"

#define FLASH_SIZE   (16U * 1024U * 1024U)
#define SECTOR_SIZE  4096U
#define PACE_MAGIC   0x45434150UL
#define SKED_MAGIC   0x31444B53UL

typedef struct
{
	uint32_t magic;
	uint32_t coverageMagic;
	paceSlot_t slots[PACE_SLOTS];
} testPaceStore_t;

static uint8_t flash[FLASH_SIZE];
static size_t batchCalls;
static size_t batchUpdateCount;
static size_t eraseCount;
static bool failBatch;
static int fails;

#define CHECK(condition) do { \
	if (!(condition)) { \
		printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #condition); \
		fails++; \
	} \
} while (0)

bool SPI_Flash_read(uint32_t address, uint8_t *data, int size)
{
	if ((address >= FLASH_SIZE) || (size < 0) || ((uint32_t)size > (FLASH_SIZE - address)))
	{
		return false;
	}
	memcpy(data, &flash[address], (size_t)size);
	return true;
}

bool SPI_Flash_writeBatch(const SPI_Flash_Write_t *writes, size_t writeCount)
{
	batchCalls++;
	batchUpdateCount = writeCount;
	if (failBatch)
	{
		return false;
	}

	uint32_t sectors[1 + FIELD_SKED_SLOTS];
	size_t sectorCount = 0U;
	for (size_t i = 0; i < writeCount; i++)
	{
		uint32_t first = writes[i].address & ~(SECTOR_SIZE - 1U);
		uint32_t last = (writes[i].address + writes[i].size - 1U) & ~(SECTOR_SIZE - 1U);
		for (uint32_t sector = first; sector <= last; sector += SECTOR_SIZE)
		{
			bool seen = false;
			for (size_t j = 0; j < sectorCount; j++)
			{
				seen |= (sectors[j] == sector);
			}
			if (seen == false)
			{
				sectors[sectorCount++] = sector;
			}
		}
	}

	for (size_t s = 0; s < sectorCount; s++)
	{
		uint8_t sectorBuffer[SECTOR_SIZE];
		uint32_t sector = sectors[s];
		memcpy(sectorBuffer, &flash[sector], sizeof(sectorBuffer));
		for (size_t i = 0; i < writeCount; i++)
		{
			uint32_t end = writes[i].address + writes[i].size;
			uint32_t overlapStart = (writes[i].address > sector) ? writes[i].address : sector;
			uint32_t sectorEnd = sector + SECTOR_SIZE;
			uint32_t overlapEnd = (end < sectorEnd) ? end : sectorEnd;
			if (overlapStart < overlapEnd)
			{
				memcpy(&sectorBuffer[overlapStart - sector],
						writes[i].data + (overlapStart - writes[i].address), overlapEnd - overlapStart);
			}
		}
		eraseCount++;
		memcpy(&flash[sector], sectorBuffer, sizeof(sectorBuffer));
	}
	return true;
}

bool SPI_Flash_write(uint32_t address, uint8_t *data, int size)
{
	SPI_Flash_Write_t write = { address, data, (uint32_t)size };
	return SPI_Flash_writeBatch(&write, 1U);
}

bool SPI_Flash_eraseSector(uint32_t address)
{
	eraseCount++;
	memset(&flash[address & ~(SECTOR_SIZE - 1U)], 0xFF, SECTOR_SIZE);
	return true;
}

bool SPI_Flash_writePage(uint32_t address, uint8_t *data)
{
	for (size_t i = 0; i < 256U; i++)
	{
		flash[address + i] &= data[i];
	}
	return true;
}

uint8_t SPI_Flash_sectorbuffer[SECTOR_SIZE];
uint32_t flashChipPartNumber;

static void setDirectSked(fieldSked_t *sked, int channelNumber)
{
	memset(sked, 0, sizeof(*sked));
	sked->magic = SKED_MAGIC;
	sked->time.periodMin = 60U;
	sked->time.durationMin = 10U;
	sked->time.tune = SKED_TUNE_CHANNEL;
	sked->time.enabled = 1U;
	sked->channel.zoneNumber = 2;
	sked->channel.channelNumber = (int16_t)channelNumber;
}

static void setSked(int slot, const fieldSked_t *sked)
{
	memcpy(&flash[FIELD_DATA_FLASH_ADDRESS + FIELD_SKEDS_OFFSET + (slot * sizeof(*sked))],
			sked, sizeof(*sked));
}

static void clearCounters(void)
{
	batchCalls = 0U;
	batchUpdateCount = 0U;
	eraseCount = 0U;
	failBatch = false;
}

int main(void)
{
	memset(flash, 0x5A, sizeof(flash));
	testPaceStore_t pace = {
		.magic = PACE_MAGIC,
		.coverageMagic = 0x31564F43UL,
		.slots = {
			{ 3, 42 },
			{ 1, 11 },
			{ -1, 42 },
			{ 5, 99 }
		}
	};
	memcpy(&flash[FIELD_DATA_FLASH_ADDRESS], &pace, sizeof(pace));

	fieldSked_t sked;
	setDirectSked(&sked, 42);
	setSked(0, &sked);
	setDirectSked(&sked, 77);
	setSked(1, &sked);
	setDirectSked(&sked, 42);
	sked.time.enabled = 0U; // disabled direct schedules still hold a channel reference
	setSked(2, &sked);
	setDirectSked(&sked, 42);
	sked.time.tune = SKED_TUNE_PACE_FIRST; // PACE-based sked is not a direct reference
	setSked(3, &sked);

	uint8_t unrelatedBefore[FIELD_SKEDS_OFFSET];
	memcpy(unrelatedBefore, &flash[FIELD_DATA_FLASH_ADDRESS], sizeof(unrelatedBefore));
	uint8_t repliesBefore[FIELD_WAYPOINTS_OFFSET - FIELD_APRS_REPLIES_OFFSET];
	memcpy(repliesBefore, &flash[FIELD_DATA_FLASH_ADDRESS + FIELD_APRS_REPLIES_OFFSET], sizeof(repliesBefore));

	CHECK(fieldDataClearChannelReferences(0) == false);
	CHECK(fieldDataClearChannelReferences(42));
	CHECK(batchCalls == 1U && batchUpdateCount == 3U && eraseCount == 1U);

	testPaceStore_t after;
	memcpy(&after, &flash[FIELD_DATA_FLASH_ADDRESS], sizeof(after));
	CHECK(after.magic == PACE_MAGIC && after.coverageMagic == pace.coverageMagic);
	CHECK(after.slots[0].zoneNumber == -1 && after.slots[0].channelNumber == 0);
	CHECK(after.slots[1].channelNumber == 11);
	CHECK(after.slots[2].zoneNumber == -1 && after.slots[2].channelNumber == 0);
	CHECK(after.slots[3].channelNumber == 99);
	CHECK(memcmp(&flash[FIELD_DATA_FLASH_ADDRESS + sizeof(pace)],
			&unrelatedBefore[sizeof(pace)], sizeof(unrelatedBefore) - sizeof(pace)) == 0);
	CHECK(memcmp(&flash[FIELD_DATA_FLASH_ADDRESS + FIELD_APRS_REPLIES_OFFSET],
			repliesBefore, sizeof(repliesBefore)) == 0);

	fieldSked_t readBack;
	CHECK(fieldSkedGet(0, &readBack) == false);
	CHECK(fieldSkedGet(1, &readBack));
	CHECK(readBack.channel.channelNumber == 77);
	CHECK(fieldSkedGet(2, &readBack) == false);
	CHECK(fieldSkedGet(3, &readBack));
	CHECK(readBack.time.tune == SKED_TUNE_PACE_FIRST && readBack.channel.channelNumber == 42);

	clearCounters();
	CHECK(fieldDataClearChannelReferences(88));
	CHECK(batchCalls == 0U && eraseCount == 0U);

	clearCounters();
	failBatch = true;
	CHECK(fieldDataClearChannelReferences(77) == false);
	CHECK(batchCalls == 1U && eraseCount == 0U);
	CHECK(fieldSkedGet(1, &readBack));
	CHECK(readBack.channel.channelNumber == 77);

	printf(fails ? "field data channel deletion: %d FAILED\n" : "field data channel deletion: all OK\n", fails);
	return fails ? 1 : 0;
}
