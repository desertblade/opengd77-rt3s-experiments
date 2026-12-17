/*
 * On-radio APRS channel creation using the regional presets from the CPS.
 *
 * Use of this source code or binary releases for commercial purposes is
 * strictly forbidden (see license.txt).
 */
#if !defined(PLATFORM_GD77S)

#include "user_interface/uiGlobals.h"
#include "user_interface/menuSystem.h"
#include "user_interface/uiUtilities.h"
#include "functions/aprs.h"
#include "functions/codeplug.h"
#include "functions/sound.h"
#include "functions/trx.h"

#include <stdio.h>
#include <string.h>

typedef struct
{
	const char *region;
	const char *channelName;
	const char *profileCode;
	uint32_t frequency;
	const char *frequencyText;
} aprsRegionPreset_t;

static const aprsRegionPreset_t regionPresets[] =
{
	{ "North America", "APRS North Am", "NA", 14439000U, "144.390" },
	{ "Colombia",      "APRS Colombia", "CO", 14439000U, "144.390" },
	{ "Chile",         "APRS Chile",    "CL", 14439000U, "144.390" },
	{ "Indonesia",     "APRS Indonesia","ID", 14439000U, "144.390" },
	{ "Malaysia",      "APRS Malaysia", "MY", 14439000U, "144.390" },
	{ "Thailand",      "APRS Thailand", "TH", 14439000U, "144.390" },
	{ "Europe",        "APRS Europe",   "EU", 14480000U, "144.800" },
	{ "South Africa",  "APRS S Africa", "ZA", 14480000U, "144.800" },
	{ "Russia",        "APRS Russia",   "RU", 14480000U, "144.800" },
	{ "Australia",     "APRS Australia","AU", 14517500U, "145.175" },
	{ "New Zealand",   "APRS NZ",       "NZ", 14457500U, "144.575" },
	{ "Japan",         "APRS Japan",    "JP", 14466000U, "144.660" },
	{ "China",         "APRS China",    "CN", 14464000U, "144.640" },
	{ "Brazil",        "APRS Brazil",   "BR", 14557000U, "145.570" },
	{ "Argentina",     "APRS Argentina","AR", 14493000U, "144.930" },
	{ "Uruguay",       "APRS Uruguay",  "UY", 14493000U, "144.930" }
};

#define APRS_REGION_COUNT ((int)(sizeof(regionPresets) / sizeof(regionPresets[0])))

_Static_assert(APRS_REGION_COUNT == 16, "APRS presets must match the CPS region list");

typedef enum
{
	APRS_SETUP_REGION_LIST = 0,
	APRS_SETUP_CONFIRM,
	APRS_SETUP_ERROR
} aprsSetupState_t;

static aprsSetupState_t setupState;
static const char *setupError;
static menuStatus_t menuAPRSSetupExitCode = MENU_STATUS_SUCCESS;

static void updateScreen(bool isFirstRun);
static void handleEvent(uiEvent_t *ev);
static void drawKeyBar(const char *text);
static bool createSelectedChannel(void);
static bool findFreeChannelIndex(int *channelIndex);
static void prepareNewProfile(CodeplugAPRSConfig_t *config, int profileIndex);

menuStatus_t menuAPRSChannelSetup(uiEvent_t *ev, bool isFirstRun)
{
	if (isFirstRun)
	{
		menuDataGlobal.currentItemIndex = 0;
		menuDataGlobal.numItems = APRS_REGION_COUNT;
		setupState = APRS_SETUP_REGION_LIST;
		setupError = NULL;
		updateScreen(true);
		return (MENU_STATUS_LIST_TYPE | MENU_STATUS_SUCCESS);
	}

	menuAPRSSetupExitCode = MENU_STATUS_SUCCESS;
	if (ev->hasEvent)
	{
		handleEvent(ev);
	}
	return menuAPRSSetupExitCode;
}

static void updateScreen(bool isFirstRun)
{
	displayClearBuf();

	if (setupState == APRS_SETUP_REGION_LIST)
	{
		char line[SCREEN_LINE_BUFFER_SIZE];
		menuDataGlobal.numItems = APRS_REGION_COUNT;
		menuDisplayTitle("APRS channel");

		for (int i = MENU_START_ITERATION_VALUE; i <= MENU_END_ITERATION_VALUE; i++)
		{
			int item = menuGetMenuOffset(APRS_REGION_COUNT, i);
			if (item == MENU_OFFSET_BEFORE_FIRST_ENTRY)
			{
				continue;
			}
			if (item == MENU_OFFSET_AFTER_LAST_ENTRY)
			{
				break;
			}

			snprintf(line, sizeof(line), "%s %s MHz", regionPresets[item].region, regionPresets[item].frequencyText);
			menuDisplayEntry(i, item, line, 0, THEME_ITEM_FG_MENU_ITEM, THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
		}

		drawKeyBar("GREEN SELECT  RED BACK");

		if (!isFirstRun)
		{
			voicePromptsInit();
			voicePromptsAppendString((char *)regionPresets[menuDataGlobal.currentItemIndex].region);
			voicePromptsAppendString((char *)regionPresets[menuDataGlobal.currentItemIndex].frequencyText);
			promptsPlayNotAfterTx();
		}
	}
	else if (setupState == APRS_SETUP_CONFIRM)
	{
		const aprsRegionPreset_t *preset = &regionPresets[menuDataGlobal.currentItemIndex];
		menuDataGlobal.numItems = 0;
		menuDisplayTitle("Confirm APRS channel");
		displayPrintCentered(30, preset->region, FONT_SIZE_2);
		char freq[SCREEN_LINE_BUFFER_SIZE];
		snprintf(freq, sizeof(freq), "%s MHz", preset->frequencyText);
		displayPrintCentered(55, freq, FONT_SIZE_3);
		displayPrintCentered(86, "FM simplex", FONT_SIZE_1);
		displayPrintCentered(95, "TX follows APRS mode", FONT_SIZE_1);
		displayPrintCentered(104, "Check local band plan", FONT_SIZE_1);
		drawKeyBar("GREEN CREATE  RED CANCEL");
		menuDataGlobal.numItems = APRS_REGION_COUNT;
	}
	else
	{
		menuDataGlobal.numItems = 0;
		menuDisplayTitle("APRS channel");
		displayPrintCentered(32, "Could not create", FONT_SIZE_1_BOLD);
		displayPrintCentered(54, (setupError ? setupError : "Save failed"), FONT_SIZE_1);
		drawKeyBar("GREEN/RED BACK");
		menuDataGlobal.numItems = APRS_REGION_COUNT;
	}

	displayThemeResetToDefault();
	displayRender();
}

static void handleEvent(uiEvent_t *ev)
{
	if ((ev->events & FUNCTION_EVENT) && (ev->function == FUNC_REDRAW))
	{
		updateScreen(false);
		return;
	}

	if ((ev->events & KEY_EVENT) == 0)
	{
		return;
	}

	if (setupState == APRS_SETUP_ERROR)
	{
		if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN) || KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			setupState = APRS_SETUP_REGION_LIST;
			updateScreen(false);
		}
		return;
	}

	if (setupState == APRS_SETUP_CONFIRM)
	{
		if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
		{
			if (createSelectedChannel())
			{
				soundSetMelody(MELODY_ACK_BEEP);
				menuSystemPopAllAndDisplaySpecificRootMenu(UI_CHANNEL_MODE, true);
			}
			else
			{
				soundSetMelody(MELODY_NACK_BEEP);
				setupState = APRS_SETUP_ERROR;
				updateScreen(false);
			}
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			setupState = APRS_SETUP_REGION_LIST;
			updateScreen(false);
		}
		return;
	}

	if (KEYCHECK_PRESS(ev->keys, KEY_DOWN))
	{
		menuSystemMenuIncrement(&menuDataGlobal.currentItemIndex, APRS_REGION_COUNT);
		updateScreen(false);
	}
	else if (KEYCHECK_PRESS(ev->keys, KEY_UP))
	{
		menuSystemMenuDecrement(&menuDataGlobal.currentItemIndex, APRS_REGION_COUNT);
		updateScreen(false);
	}
	else if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
	{
		setupState = APRS_SETUP_CONFIRM;
		updateScreen(false);
	}
	else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
	{
		menuSystemPopPreviousMenu();
	}
}

static bool findFreeChannelIndex(int *channelIndex)
{
	for (int index = CODEPLUG_CHANNELS_MIN; index <= CODEPLUG_CHANNELS_MAX; index++)
	{
		if (codeplugAllChannelsIndexIsInUse(index) == false)
		{
			*channelIndex = index;
			return true;
		}
	}

	return false;
}

static void prepareNewProfile(CodeplugAPRSConfig_t *config, int profileIndex)
{
	char name[9];
	uint8_t senderSSID;

	memset(config, 0, sizeof(*config));
	snprintf(name, sizeof(name), "APR-%s%d", regionPresets[menuDataGlobal.currentItemIndex].profileCode, profileIndex);
	codeplugUtilConvertStringToBuf(name, (char *)config->name, sizeof(config->name));

	// Use a common terrestrial path; identity and beaconing settings remain
	// editable separately after the channel has been created.
	memcpy(config->paths[0].name, "WIDE1", 5U);
	config->paths[0].SSID = 1U;
	memcpy(config->paths[1].name, "WIDE2", 5U);
	config->paths[1].SSID = 1U;
	config->iconTable = 0U;
	config->iconIndex = (uint8_t)('>' - '!');
	config->txFrequency = 0U;

	if (aprsGetOwnSSID(&senderSSID) && (senderSSID <= 15U))
	{
		config->senderSSID = senderSSID;
	}
}

static bool createSelectedChannel(void)
{
	const aprsRegionPreset_t *preset = &regionPresets[menuDataGlobal.currentItemIndex];
	CodeplugAPRSConfig_t aprsConfig;
	CodeplugChannel_t channel;
	int channelIndex;

	if (currentZone.NOT_IN_CODEPLUGDATA_indexNumber == 0xDEADBEEF)
	{
		uiChannelInitializeCurrentZone();
	}

	bool isAllChannelsZone = CODEPLUG_ZONE_IS_ALLCHANNELS(currentZone);
	if (!isAllChannelsZone && (currentZone.NOT_IN_CODEPLUGDATA_numChannelsInZone >= codeplugChannelsPerZone))
	{
		setupError = "Current zone is full";
		return false;
	}
	if (codeplugAPRSConfigGetCount() >= CODEPLUG_APRS_CONFIG_MAX_COUNT)
	{
		setupError = "APRS profile list is full";
		return false;
	}
	if (findFreeChannelIndex(&channelIndex) == false)
	{
		setupError = "No free channel slot";
		return false;
	}

	prepareNewProfile(&aprsConfig, (codeplugAPRSConfigGetCount() + 1));

	int aprsConfigIndex = codeplugAPRSAddData(&aprsConfig);
	if (aprsConfigIndex == 0)
	{
		setupError = "Could not save APRS profile";
		return false;
	}

	memset(&channel, 0, sizeof(channel));
	char channelName[SCREEN_LINE_BUFFER_SIZE];
	snprintf(channelName, sizeof(channelName), "%s", preset->channelName);
	codeplugUtilConvertStringToBuf(channelName, channel.name, sizeof(channel.name));
	channel.rxFreq = preset->frequency;
	channel.txFreq = preset->frequency;
	channel.chMode = RADIO_MODE_ANALOG;
	channel.rxTone = 0U;
	channel.txTone = 0U;
	channel.aprsConfigIndex = (uint8_t)aprsConfigIndex;
	channel.sql = 10U;

	if (codeplugChannelSaveDataForIndex(channelIndex, &channel) == false)
	{
		setupError = "Could not save channel";
		return false;
	}

	codeplugAllChannelsIndexSetUsed(channelIndex);

	if (isAllChannelsZone)
	{
		settingsSet(nonVolatileSettings.currentZone, (int16_t)(codeplugZonesGetCount() - 1));
		codeplugSetLastUsedChannelInZone(currentZone.NOT_IN_CODEPLUGDATA_indexNumber, channelIndex);
		currentZone.NOT_IN_CODEPLUGDATA_numChannelsInZone++;
	}
	else if (codeplugZoneAddChannelToZoneAndSave(channelIndex, &currentZone))
	{
		codeplugSetLastUsedChannelInZone(currentZone.NOT_IN_CODEPLUGDATA_indexNumber,
				(currentZone.NOT_IN_CODEPLUGDATA_numChannelsInZone - 1));
	}
	else
	{
		// The codeplug zone write failed, but the channel is still available
		// in the virtual All Channels zone.
		settingsSet(nonVolatileSettings.currentZone, (int16_t)(codeplugZonesGetCount() - 1));
		codeplugSetLastUsedChannelInZone(-1, channelIndex);
	}

	settingsSaveIfNeeded(true);
	return true;
}

static void drawKeyBar(const char *text)
{
	int16_t y = (DISPLAY_SIZE_Y - FONT_SIZE_1_HEIGHT - 1);

	displayThemeApply(THEME_ITEM_BG_HEADER_TEXT, THEME_ITEM_BG);
	displayFillRect(0, y, DISPLAY_SIZE_X, (FONT_SIZE_1_HEIGHT + 1), false);
	displayThemeApply(THEME_ITEM_FG_HEADER_TEXT, THEME_ITEM_BG_HEADER_TEXT);
	displayPrintCore(2, (y + 1), text, FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
	displayThemeResetToDefault();
}

#endif
