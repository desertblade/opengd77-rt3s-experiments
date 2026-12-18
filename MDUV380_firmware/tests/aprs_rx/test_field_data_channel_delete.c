#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "functions/fieldData.h"
#include "hardware/SPI_Flash.h"

#define FLASH_SIZE (16U * 1024U * 1024U)

static uint8_t *flash;
uint8_t SPI_Flash_sectorbuffer[4096];
static int failures;
static bool failNextWrite;
static int failWriteCountdown;
static int writeCount;

#define CHECK(condition) do { \
	if (!(condition)) { \
		printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #condition); \
		failures++; \
	} \
} while (0)

bool SPI_Flash_read(uint32_t address, uint8_t *data, int size)
{
	if ((address >= FLASH_SIZE) || (size < 0) || ((uint32_t)size > FLASH_SIZE - address))
	{
		return false;
	}
	memcpy(data, &flash[address], (size_t)size);
	return true;
}

bool SPI_Flash_write(uint32_t address, uint8_t *data, int size)
{
	writeCount++;
	if (failNextWrite)
	{
		failNextWrite = false;
		return false;
	}
	if ((failWriteCountdown > 0) && (--failWriteCountdown == 0))
	{
		// Model a write that fails after changing some bytes.
		if ((address < FLASH_SIZE) && (size > 0) && ((uint32_t)size <= FLASH_SIZE - address))
		{
			memcpy(&flash[address], data, (size_t)size / 2U);
		}
		return false;
	}
	if ((address >= FLASH_SIZE) || (size < 0) || ((uint32_t)size > FLASH_SIZE - address))
	{
		return false;
	}
	memcpy(&flash[address], data, (size_t)size);
	return true;
}

bool SPI_Flash_eraseSector(uint32_t address)
{
	if ((address & 4095U) != 0U)
	{
		return false;
	}
	memset(&flash[address], 0xFF, 4096U);
	return true;
}

bool SPI_Flash_writePage(uint32_t address, uint8_t *data)
{
	memcpy(&flash[address], data, 256U);
	return true;
}

static fieldSked_t directSked(int channelNumber, bool enabled, uint8_t tune)
{
	fieldSked_t sked;
	memset(&sked, 0, sizeof(sked));
	sked.time.periodMin = 60U;
	sked.time.durationMin = 10U;
	sked.time.tune = tune;
	sked.time.enabled = enabled ? 1U : 0U;
	sked.channel.zoneNumber = 2;
	sked.channel.channelNumber = (int16_t)channelNumber;
	return sked;
}

int main(void)
{
	flash = malloc(FLASH_SIZE);
	CHECK(flash != NULL);
	if (flash == NULL)
	{
		return 1;
	}
	memset(flash, 0xFF, FLASH_SIZE);

	const paceSlot_t deletedPace = { 1, 42 };
	const paceSlot_t retainedPace = { 2, 77 };
	CHECK(fieldPaceSet(0, &deletedPace));
	CHECK(fieldPaceSet(1, &retainedPace));

	fieldSked_t sked = directSked(42, true, SKED_TUNE_CHANNEL);
	CHECK(fieldSkedSet(0, &sked));
	sked = directSked(77, true, SKED_TUNE_CHANNEL);
	CHECK(fieldSkedSet(1, &sked));
	sked = directSked(42, false, SKED_TUNE_CHANNEL);
	CHECK(fieldSkedSet(2, &sked));
	sked = directSked(42, true, SKED_TUNE_PACE_FIRST);
	CHECK(fieldSkedSet(3, &sked));

	CHECK(fieldDataClearChannelReferences(0) == false);
	failNextWrite = true;
	CHECK(fieldDataClearChannelReferences(42) == false);

	paceSlot_t pace;
	CHECK(fieldPaceGet(0, &pace) && (pace.channelNumber == 42));
	failWriteCountdown = 1; // The combined sector write partially succeeds.
	CHECK(fieldDataClearChannelReferences(42) == false);
	CHECK(fieldPaceGet(0, &pace) && (pace.channelNumber == 42));
	fieldSked_t readBack;
	CHECK(fieldSkedGet(0, &readBack) && (readBack.channel.channelNumber == 42));
	CHECK(fieldSkedGet(2, &readBack) && (readBack.channel.channelNumber == 42));
	int beforeWrites = writeCount;
	CHECK(fieldDataClearChannelReferences(42));
	CHECK(writeCount == beforeWrites + 1);

	CHECK(fieldPaceGet(0, &pace) == false);
	CHECK(fieldPaceGet(1, &pace) && (pace.channelNumber == 77));

	CHECK(fieldSkedGet(0, &readBack) == false);
	CHECK(fieldSkedGet(1, &readBack) && (readBack.channel.channelNumber == 77));
	CHECK(fieldSkedGet(2, &readBack) == false);
	CHECK(fieldSkedGet(3, &readBack) == false);

	const paceSlot_t deletedZonePace = { 1, 42 };
	const paceSlot_t shiftedZonePace = { 3, 77 };
	const paceSlot_t allChannelsPace = { 4, 88 };
	CHECK(fieldPaceSet(0, &deletedZonePace));
	CHECK(fieldPaceSet(1, &shiftedZonePace));
	CHECK(fieldPaceSet(2, &allChannelsPace));

	sked = directSked(42, true, SKED_TUNE_CHANNEL);
	sked.channel.zoneNumber = 1;
	CHECK(fieldSkedSet(0, &sked));
	sked = directSked(77, true, SKED_TUNE_CHANNEL);
	sked.channel.zoneNumber = 3;
	CHECK(fieldSkedSet(1, &sked));
	sked = directSked(88, true, SKED_TUNE_CHANNEL);
	sked.channel.zoneNumber = 4;
	CHECK(fieldSkedSet(2, &sked));

	CHECK(fieldDataAdjustZoneReferencesAfterDelete(1, 3));
	CHECK(fieldPaceGet(0, &pace) && (pace.zoneNumber == 3));
	CHECK(fieldPaceGet(1, &pace) && (pace.zoneNumber == 2));
	CHECK(fieldPaceGet(2, &pace) && (pace.zoneNumber == 3));
	CHECK(fieldSkedGet(0, &readBack) && (readBack.channel.zoneNumber == 3));
	CHECK(fieldSkedGet(1, &readBack) && (readBack.channel.zoneNumber == 2));
	CHECK(fieldSkedGet(2, &readBack) && (readBack.channel.zoneNumber == 3));

	// Inserting a zone shifts subsequent zones and the virtual All Channels.
	failWriteCountdown = 1;
	CHECK(fieldDataAdjustZoneReferencesForInsert(2, 3) == false);
	CHECK(fieldPaceGet(0, &pace) && (pace.zoneNumber == 3));
	CHECK(fieldPaceGet(1, &pace) && (pace.zoneNumber == 2));
	CHECK(fieldSkedGet(0, &readBack) && (readBack.channel.zoneNumber == 3));
	CHECK(fieldSkedGet(1, &readBack) && (readBack.channel.zoneNumber == 2));
	beforeWrites = writeCount;
	CHECK(fieldDataAdjustZoneReferencesForInsert(2, 3));
	CHECK(writeCount == beforeWrites + 1);
	CHECK(fieldPaceGet(0, &pace) && (pace.zoneNumber == 4));
	CHECK(fieldPaceGet(1, &pace) && (pace.zoneNumber == 3));
	CHECK(fieldPaceGet(2, &pace) && (pace.zoneNumber == 4));
	CHECK(fieldSkedGet(0, &readBack) && (readBack.channel.zoneNumber == 4));
	CHECK(fieldSkedGet(1, &readBack) && (readBack.channel.zoneNumber == 3));
	CHECK(fieldSkedGet(2, &readBack) && (readBack.channel.zoneNumber == 4));

	// Appending a zone also moves All Channels.
	CHECK(fieldDataAdjustZoneReferencesForInsert(4, 4));
	CHECK(fieldPaceGet(0, &pace) && (pace.zoneNumber == 5));
	CHECK(fieldPaceGet(1, &pace) && (pace.zoneNumber == 3));
	CHECK(fieldSkedGet(2, &readBack) && (readBack.channel.zoneNumber == 5));

	printf(failures ? "field data channel/zone deletion: %d FAILED\n" :
			"field data channel/zone deletion: all OK\n", failures);
	free(flash);
	return failures ? 1 : 0;
}
