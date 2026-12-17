/*
 * On-radio channel editor with APRS channel presets from the CPS.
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
#include <stdlib.h>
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
#define APRS_CUSTOM_REGION_INDEX APRS_REGION_COUNT
#define APRS_CHANNEL_CHOICE_COUNT (APRS_REGION_COUNT + 1)

_Static_assert(APRS_REGION_COUNT == 16, "APRS presets must match the CPS region list");

typedef enum
{
	APRS_SETUP_MAIN_MENU = 0,
	APRS_SETUP_REGION_LIST,
	APRS_SETUP_CUSTOM_FREQUENCY,
	APRS_SETUP_EDIT_SSID,
	APRS_SETUP_CONFIRM,
	APRS_SETUP_ERROR
} aprsSetupState_t;

static aprsSetupState_t setupState;
static aprsSetupState_t errorReturnState;
static const char *setupError;
static char customFrequencyDigits[9];
static uint8_t customFrequencyLength;
static uint32_t customFrequency;
static uint8_t ssidValue;
static menuStatus_t menuAPRSSetupExitCode = MENU_STATUS_SUCCESS;

static void updateScreen(bool isFirstRun);
static void handleEvent(uiEvent_t *ev);
static void drawKeyBar(const char *text);
static bool createSelectedChannel(void);
static bool findFreeChannelIndex(int *channelIndex);
static void prepareNewProfile(CodeplugAPRSConfig_t *config, int profileIndex, const char *profileCode);
static void formatFrequency(uint32_t frequency, char *out, size_t size);
static uint8_t activeSSIDOrDefault(void);
static void exitCallback(void *data);

menuStatus_t menuChannelEditor(uiEvent_t *ev, bool isFirstRun)
{
	if (isFirstRun)
	{
		menuDataGlobal.currentItemIndex = 0;
		menuDataGlobal.numItems = 4;
		setupState = APRS_SETUP_MAIN_MENU;
		setupError = NULL;
		customFrequencyDigits[0] = 0;
		customFrequencyLength = 0;
		customFrequency = 0;
		ssidValue = 0;
		menuSystemRegisterExitCallback(exitCallback, NULL);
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

	if (setupState == APRS_SETUP_MAIN_MENU)
	{
		static const char * const items[] =
		{
			"Edit active channel/VFO",
			"Edit active APRS SSID",
			"Add channel from VFO",
			"Add APRS channel"
		};

		menuDataGlobal.numItems = 4;
		menuDisplayTitle("Channel editor");
		for (int i = MENU_START_ITERATION_VALUE; i <= MENU_END_ITERATION_VALUE; i++)
		{
			int item = menuGetMenuOffset(4, i);
			if (item == MENU_OFFSET_BEFORE_FIRST_ENTRY)
			{
				continue;
			}
			if (item == MENU_OFFSET_AFTER_LAST_ENTRY)
			{
				break;
			}
			menuDisplayEntry(i, item, items[item], 0, THEME_ITEM_FG_MENU_ITEM, THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
		}
		drawKeyBar("GREEN SELECT  RED BACK");

		if (!isFirstRun)
		{
			voicePromptsInit();
			voicePromptsAppendString((char *)items[menuDataGlobal.currentItemIndex]);
			promptsPlayNotAfterTx();
		}
	}
	else if (setupState == APRS_SETUP_REGION_LIST)
	{
		char line[SCREEN_LINE_BUFFER_SIZE];
		menuDataGlobal.numItems = APRS_CHANNEL_CHOICE_COUNT;
		menuDisplayTitle("Add APRS channel");

		for (int i = MENU_START_ITERATION_VALUE; i <= MENU_END_ITERATION_VALUE; i++)
		{
			int item = menuGetMenuOffset(APRS_CHANNEL_CHOICE_COUNT, i);
			if (item == MENU_OFFSET_BEFORE_FIRST_ENTRY)
			{
				continue;
			}
			if (item == MENU_OFFSET_AFTER_LAST_ENTRY)
			{
				break;
			}

			if (item == APRS_CUSTOM_REGION_INDEX)
			{
				snprintf(line, sizeof(line), "Custom frequency");
			}
			else
			{
				snprintf(line, sizeof(line), "%s %s MHz", regionPresets[item].region, regionPresets[item].frequencyText);
			}
			menuDisplayEntry(i, item, line, 0, THEME_ITEM_FG_MENU_ITEM, THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
		}

		drawKeyBar("GREEN SELECT  RED BACK");

		if (!isFirstRun)
		{
			voicePromptsInit();
			if (menuDataGlobal.currentItemIndex == APRS_CUSTOM_REGION_INDEX)
			{
				voicePromptsAppendString("Custom frequency");
			}
			else
			{
				voicePromptsAppendString((char *)regionPresets[menuDataGlobal.currentItemIndex].region);
				voicePromptsAppendString((char *)regionPresets[menuDataGlobal.currentItemIndex].frequencyText);
			}
			promptsPlayNotAfterTx();
		}
	}
	else if (setupState == APRS_SETUP_CUSTOM_FREQUENCY)
	{
		char digits[9];
		for (int i = 0; i < 8; i++)
		{
			digits[i] = ((i < customFrequencyLength) ? customFrequencyDigits[i] : '_');
		}
		digits[8] = 0;

		menuDataGlobal.numItems = 0;
		menuDisplayTitle("Custom APRS frequency");
		char value[SCREEN_LINE_BUFFER_SIZE];
		snprintf(value, sizeof(value), "%c%c%c.%c%c%c%c%c",
				digits[0], digits[1], digits[2], digits[3], digits[4], digits[5], digits[6], digits[7]);
		displayPrintCentered(43, value, FONT_SIZE_3);
		if (setupError != NULL)
		{
			displayPrintCentered(80, setupError, FONT_SIZE_1);
		}
		else
		{
			displayPrintCentered(80, "Digits are MHz x 100000", FONT_SIZE_1);
		}
		drawKeyBar("DIGITS  # DELETE  * CLEAR");
	}
	else if (setupState == APRS_SETUP_EDIT_SSID)
	{
		menuDataGlobal.numItems = 0;
		menuDisplayTitle("APRS SSID");
		displayPrintCentered(31, "Shared APRS profile", FONT_SIZE_1);
		char value[SCREEN_LINE_BUFFER_SIZE];
		snprintf(value, sizeof(value), "-%u", (unsigned)ssidValue);
		displayPrintCentered(53, value, FONT_SIZE_3);
		displayPrintCentered(84, "LEFT/RIGHT CHANGE", FONT_SIZE_1);
		drawKeyBar("GREEN SAVE  RED CANCEL");
	}
	else if (setupState == APRS_SETUP_CONFIRM)
	{
		bool isCustom = (menuDataGlobal.currentItemIndex == APRS_CUSTOM_REGION_INDEX);
		const aprsRegionPreset_t *preset = (isCustom ? NULL : &regionPresets[menuDataGlobal.currentItemIndex]);
		const char *region = (isCustom ? "Custom frequency" : preset->region);
		char frequency[SCREEN_LINE_BUFFER_SIZE];
		if (isCustom)
		{
			formatFrequency(customFrequency, frequency, sizeof(frequency));
		}
		else
		{
			snprintf(frequency, sizeof(frequency), "%s", preset->frequencyText);
		}

		menuDataGlobal.numItems = 0;
		menuDisplayTitle("Confirm APRS channel");
		displayPrintCentered(30, region, FONT_SIZE_2);
		char freq[SCREEN_LINE_BUFFER_SIZE];
		snprintf(freq, sizeof(freq), "%s MHz", frequency);
		displayPrintCentered(55, freq, FONT_SIZE_3);
		char ssidText[SCREEN_LINE_BUFFER_SIZE];
		snprintf(ssidText, sizeof(ssidText), "SSID %u  LEFT/RIGHT CHANGE", (unsigned)ssidValue);
		displayPrintCentered(86, ssidText, FONT_SIZE_1);
		displayPrintCentered(95, "FM simplex; TX mode kept", FONT_SIZE_1);
		displayPrintCentered(104, "Check local band plan", FONT_SIZE_1);
		drawKeyBar("GREEN CREATE  RED CANCEL");
		menuDataGlobal.numItems = APRS_CHANNEL_CHOICE_COUNT;
	}
	else
	{
		menuDataGlobal.numItems = 0;
		menuDisplayTitle("Channel editor");
		displayPrintCentered(32, "Could not create", FONT_SIZE_1_BOLD);
		displayPrintCentered(54, (setupError ? setupError : "Save failed"), FONT_SIZE_1);
		drawKeyBar("GREEN/RED BACK");
		menuDataGlobal.numItems = APRS_CHANNEL_CHOICE_COUNT;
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
			setupState = errorReturnState;
			setupError = NULL;
			menuDataGlobal.numItems = ((setupState == APRS_SETUP_MAIN_MENU) ? 4 : APRS_CHANNEL_CHOICE_COUNT);
			keypadAlphaEnable = true;
			updateScreen(false);
		}
		return;
	}

	if (setupState == APRS_SETUP_MAIN_MENU)
	{
		if (KEYCHECK_PRESS(ev->keys, KEY_DOWN))
		{
			menuSystemMenuIncrement(&menuDataGlobal.currentItemIndex, 4);
			updateScreen(false);
		}
		else if (KEYCHECK_PRESS(ev->keys, KEY_UP))
		{
			menuSystemMenuDecrement(&menuDataGlobal.currentItemIndex, 4);
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
		{
			switch (menuDataGlobal.currentItemIndex)
			{
				case 0:
					menuSystemPushNewMenu(MENU_CHANNEL_DETAILS);
					break;
				case 1:
					{
						uint8_t currentSSID;
						if (aprsGetOwnSSID(&currentSSID))
						{
							ssidValue = ((currentSSID <= 15U) ? currentSSID : 0U);
							setupState = APRS_SETUP_EDIT_SSID;
							updateScreen(false);
						}
						else
						{
							setupError = "No APRS profile on channel";
							errorReturnState = APRS_SETUP_MAIN_MENU;
							setupState = APRS_SETUP_ERROR;
							updateScreen(false);
						}
					}
					break;
				case 2:
					menuSystemPushNewMenu(UI_VFO_QUICK_MENU);
					break;
				case 3:
					setupState = APRS_SETUP_REGION_LIST;
					menuDataGlobal.currentItemIndex = 0;
					menuDataGlobal.numItems = APRS_CHANNEL_CHOICE_COUNT;
					setupError = NULL;
					updateScreen(false);
					break;
				default:
					break;
			}
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			menuSystemPopPreviousMenu();
		}
		return;
	}

	if (setupState == APRS_SETUP_EDIT_SSID)
	{
		if (KEYCHECK_SHORTUP(ev->keys, KEY_RIGHT) || KEYCHECK_SHORTUP(ev->keys, KEY_UP))
		{
			ssidValue = (uint8_t)((ssidValue + 1U) & 0x0FU);
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_LEFT) || KEYCHECK_SHORTUP(ev->keys, KEY_DOWN))
		{
			ssidValue = (uint8_t)((ssidValue + 15U) & 0x0FU);
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
		{
			if (aprsSetOwnSSID(ssidValue))
			{
				setupState = APRS_SETUP_MAIN_MENU;
				soundSetMelody(MELODY_ACK_BEEP);
				updateScreen(false);
			}
			else
			{
				setupError = "Could not save APRS SSID";
				errorReturnState = APRS_SETUP_MAIN_MENU;
				setupState = APRS_SETUP_ERROR;
				soundSetMelody(MELODY_ERROR_BEEP);
				updateScreen(false);
			}
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			setupState = APRS_SETUP_MAIN_MENU;
			updateScreen(false);
		}
		return;
	}

	if (setupState == APRS_SETUP_CUSTOM_FREQUENCY)
	{
		if (KEYCHECK_SHORTUP_NUMBER(ev->keys) && (customFrequencyLength < 8U))
		{
			customFrequencyDigits[customFrequencyLength++] = (char)ev->keys.key;
			customFrequencyDigits[customFrequencyLength] = 0;
			setupError = NULL;
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_HASH))
		{
			if (customFrequencyLength > 0U)
			{
				customFrequencyDigits[--customFrequencyLength] = 0;
			}
			setupError = NULL;
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_STAR))
		{
			customFrequencyLength = 0;
			customFrequencyDigits[0] = 0;
			setupError = NULL;
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
		{
			if (customFrequencyLength != 8U)
			{
				setupError = "Enter all 8 digits";
				updateScreen(false);
				return;
			}

			customFrequency = (uint32_t)strtoul(customFrequencyDigits, NULL, 10);
			if (trxGetBandFromFrequency(customFrequency) == FREQUENCY_OUT_OF_BAND)
			{
				setupError = "Frequency outside radio band";
				updateScreen(false);
				return;
			}

			setupError = NULL;
			ssidValue = activeSSIDOrDefault();
			keypadAlphaEnable = true;
			setupState = APRS_SETUP_CONFIRM;
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			keypadAlphaEnable = true;
			setupError = NULL;
			setupState = APRS_SETUP_REGION_LIST;
			menuDataGlobal.numItems = APRS_CHANNEL_CHOICE_COUNT;
			updateScreen(false);
		}
		return;
	}

	if (setupState == APRS_SETUP_CONFIRM)
	{
		if (KEYCHECK_SHORTUP(ev->keys, KEY_RIGHT) || KEYCHECK_SHORTUP(ev->keys, KEY_UP))
		{
			ssidValue = (uint8_t)((ssidValue + 1U) & 0x0FU);
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_LEFT) || KEYCHECK_SHORTUP(ev->keys, KEY_DOWN))
		{
			ssidValue = (uint8_t)((ssidValue + 15U) & 0x0FU);
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
		{
			if (createSelectedChannel())
			{
				soundSetMelody(MELODY_ACK_BEEP);
				menuSystemPopAllAndDisplaySpecificRootMenu(UI_CHANNEL_MODE, true);
			}
			else
			{
				soundSetMelody(MELODY_NACK_BEEP);
				errorReturnState = APRS_SETUP_REGION_LIST;
				setupState = APRS_SETUP_ERROR;
				updateScreen(false);
			}
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			setupState = APRS_SETUP_REGION_LIST;
			menuDataGlobal.numItems = APRS_CHANNEL_CHOICE_COUNT;
			updateScreen(false);
		}
		return;
	}

	if (KEYCHECK_PRESS(ev->keys, KEY_DOWN))
	{
		menuSystemMenuIncrement(&menuDataGlobal.currentItemIndex, APRS_CHANNEL_CHOICE_COUNT);
		updateScreen(false);
	}
	else if (KEYCHECK_PRESS(ev->keys, KEY_UP))
	{
		menuSystemMenuDecrement(&menuDataGlobal.currentItemIndex, APRS_CHANNEL_CHOICE_COUNT);
		updateScreen(false);
	}
	else if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
	{
		if (menuDataGlobal.currentItemIndex == APRS_CUSTOM_REGION_INDEX)
		{
			setupState = APRS_SETUP_CUSTOM_FREQUENCY;
			setupError = NULL;
			customFrequencyLength = 0;
			customFrequencyDigits[0] = 0;
			keypadAlphaEnable = false;
			updateScreen(false);
		}
		else
		{
			setupError = NULL;
			ssidValue = activeSSIDOrDefault();
			setupState = APRS_SETUP_CONFIRM;
			updateScreen(false);
		}
	}
	else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
	{
		setupState = APRS_SETUP_MAIN_MENU;
		menuDataGlobal.currentItemIndex = 3;
		menuDataGlobal.numItems = 4;
		updateScreen(false);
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

static uint8_t activeSSIDOrDefault(void)
{
	uint8_t currentSSID = 0;
	return ((aprsGetOwnSSID(&currentSSID) && (currentSSID <= 15U)) ? currentSSID : 0U);
}

static void prepareNewProfile(CodeplugAPRSConfig_t *config, int profileIndex, const char *profileCode)
{
	char name[9];

	memset(config, 0, sizeof(*config));
	snprintf(name, sizeof(name), "APR-%s%d", profileCode, profileIndex);
	codeplugUtilConvertStringToBuf(name, (char *)config->name, sizeof(config->name));
	config->senderSSID = ssidValue;

	// Use a common terrestrial path; identity and beaconing settings remain
	// editable separately after the channel has been created.
	memcpy(config->paths[0].name, "WIDE1", 5U);
	config->paths[0].SSID = 1U;
	memcpy(config->paths[1].name, "WIDE2", 5U);
	config->paths[1].SSID = 1U;
	config->iconTable = 0U;
	config->iconIndex = (uint8_t)('>' - '!');
	config->txFrequency = 0U;
}

static bool createSelectedChannel(void)
{
	bool isCustom = (menuDataGlobal.currentItemIndex == APRS_CUSTOM_REGION_INDEX);
	const aprsRegionPreset_t *preset = (isCustom ? NULL : &regionPresets[menuDataGlobal.currentItemIndex]);
	uint32_t frequency = (isCustom ? customFrequency : preset->frequency);
	const char *channelName = (isCustom ? "APRS custom" : preset->channelName);
	const char *profileCode = (isCustom ? "CU" : preset->profileCode);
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

	prepareNewProfile(&aprsConfig, (codeplugAPRSConfigGetCount() + 1), profileCode);

	int aprsConfigIndex = codeplugAPRSAddData(&aprsConfig);
	if (aprsConfigIndex == 0)
	{
		setupError = "Could not save APRS profile";
		return false;
	}

	memset(&channel, 0, sizeof(channel));
	char channelNameBuf[SCREEN_LINE_BUFFER_SIZE];
	snprintf(channelNameBuf, sizeof(channelNameBuf), "%s", channelName);
	codeplugUtilConvertStringToBuf(channelNameBuf, channel.name, sizeof(channel.name));
	channel.rxFreq = frequency;
	channel.txFreq = frequency;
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

static void formatFrequency(uint32_t frequency, char *out, size_t size)
{
	snprintf(out, size, "%u.%05u", (unsigned)(frequency / 100000U), (unsigned)(frequency % 100000U));
}

static void exitCallback(void *data)
{
	(void)data;
	keypadAlphaEnable = true;
}

#endif
