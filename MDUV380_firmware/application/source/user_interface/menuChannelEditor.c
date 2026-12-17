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
	APRS_SETUP_ADD_MENU,
	APRS_SETUP_EDIT_MENU,
	APRS_SETUP_CHANNEL_LIST,
	APRS_SETUP_REGION_LIST,
	APRS_SETUP_CUSTOM_FREQUENCY,
	APRS_SETUP_CONFIRM,
	APRS_SETUP_CONFIRM_VFO,
	APRS_SETUP_ERROR
} aprsSetupState_t;

static aprsSetupState_t setupState;
static aprsSetupState_t errorReturnState;
static const char *setupError;
static char customFrequencyDigits[9];
static uint8_t customFrequencyLength;
static uint32_t customFrequency;
static uint8_t ssidValue;
static uint8_t newChannelMode;
static uint16_t channelIndices[CODEPLUG_CHANNELS_MAX];
static int channelListCount;
static bool managerInitialized;
static menuStatus_t menuAPRSSetupExitCode = MENU_STATUS_SUCCESS;

static void updateScreen(bool isFirstRun);
static void handleEvent(uiEvent_t *ev);
static void drawKeyBar(const char *text);
static bool createSelectedChannel(void);
static bool createVfoChannel(void);
static bool findFreeChannelIndex(int *channelIndex);
static bool prepareChannelSlot(int *channelIndex);
static bool saveChannelInCurrentZone(int channelIndex, CodeplugChannel_t *channel);
static void prepareNewProfile(CodeplugAPRSConfig_t *config, int profileIndex, const char *profileCode);
static void formatFrequency(uint32_t frequency, char *out, size_t size);
static uint8_t activeSSIDOrDefault(void);
static void buildChannelList(void);
static void editSelectedChannel(void);
static void exitCallback(void *data);

menuStatus_t menuChannelEditor(uiEvent_t *ev, bool isFirstRun)
{
	if (isFirstRun)
	{
		if (managerInitialized == false)
		{
			menuDataGlobal.currentItemIndex = 0;
			menuDataGlobal.numItems = 2;
			setupState = APRS_SETUP_MAIN_MENU;
			setupError = NULL;
			customFrequencyDigits[0] = 0;
			customFrequencyLength = 0;
			customFrequency = 0;
			ssidValue = 0;
			managerInitialized = true;
			menuSystemRegisterExitCallback(exitCallback, NULL);
		}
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
			"Add Channel",
			"Edit Channel"
		};

		menuDataGlobal.numItems = 2;
		menuDisplayTitle("Channel editor");
		for (int i = MENU_START_ITERATION_VALUE; i <= MENU_END_ITERATION_VALUE; i++)
		{
			int item = menuGetMenuOffset(2, i);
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
	else if (setupState == APRS_SETUP_ADD_MENU)
	{
		static const char * const items[] = { "APRS", "FM", "DMR" };
		menuDataGlobal.numItems = 3;
		menuDisplayTitle("Add Channel");
		for (int i = MENU_START_ITERATION_VALUE; i <= MENU_END_ITERATION_VALUE; i++)
		{
			int item = menuGetMenuOffset(3, i);
			if ((item == MENU_OFFSET_BEFORE_FIRST_ENTRY) || (item == MENU_OFFSET_AFTER_LAST_ENTRY))
			{
				continue;
			}
			menuDisplayEntry(i, item, items[item], 0, THEME_ITEM_FG_MENU_ITEM, THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
		}
		drawKeyBar("GREEN SELECT  RED BACK");
	}
	else if (setupState == APRS_SETUP_EDIT_MENU)
	{
		static const char * const items[] = { "Active Channel", "List Channels" };
		menuDataGlobal.numItems = 2;
		menuDisplayTitle("Edit Channel");
		for (int i = MENU_START_ITERATION_VALUE; i <= MENU_END_ITERATION_VALUE; i++)
		{
			int item = menuGetMenuOffset(2, i);
			if ((item == MENU_OFFSET_BEFORE_FIRST_ENTRY) || (item == MENU_OFFSET_AFTER_LAST_ENTRY))
			{
				continue;
			}
			menuDisplayEntry(i, item, items[item], 0, THEME_ITEM_FG_MENU_ITEM, THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
		}
		drawKeyBar("GREEN SELECT  RED BACK");
	}
	else if (setupState == APRS_SETUP_CHANNEL_LIST)
	{
		menuDataGlobal.numItems = channelListCount;
		menuDisplayTitle("List Channels");
		if (channelListCount == 0)
		{
			displayPrintCentered(55, "No channels in codeplug", FONT_SIZE_1);
		}
		else
		{
			for (int i = MENU_START_ITERATION_VALUE; i <= MENU_END_ITERATION_VALUE; i++)
			{
				int item = menuGetMenuOffset(channelListCount, i);
				if ((item == MENU_OFFSET_BEFORE_FIRST_ENTRY) || (item == MENU_OFFSET_AFTER_LAST_ENTRY))
				{
					continue;
				}

				CodeplugChannel_t channel;
				char name[17];
				char line[SCREEN_LINE_BUFFER_SIZE];
				codeplugChannelGetDataForIndex(channelIndices[item], &channel);
				codeplugUtilConvertBufToString(channel.name, name, sizeof(channel.name));
				if (name[0] == 0)
				{
					snprintf(name, sizeof(name), "Channel %u", (unsigned)channelIndices[item]);
				}
				snprintf(line, sizeof(line), "%04u %-10.10s %u.%03u",
						(unsigned)channelIndices[item], name,
						(unsigned)(channel.rxFreq / 100000U),
						(unsigned)((channel.rxFreq % 100000U) / 100U));
				menuDisplayEntry(i, item, line, 0, THEME_ITEM_FG_MENU_ITEM, THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
			}
		}
		drawKeyBar("GREEN EDIT  RED BACK");
	}
	else if (setupState == APRS_SETUP_REGION_LIST)
	{
		char line[SCREEN_LINE_BUFFER_SIZE];
		menuDataGlobal.numItems = APRS_CHANNEL_CHOICE_COUNT;
		menuDisplayTitle("APRS channel MHz");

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
				snprintf(line, sizeof(line), "%-14s%s", regionPresets[item].region, regionPresets[item].frequencyText);
			}
			menuDisplayEntry(i, item, line, ((item == APRS_CUSTOM_REGION_INDEX) ? 0 : 14),
					THEME_ITEM_FG_MENU_ITEM, THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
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
	else if (setupState == APRS_SETUP_CONFIRM_VFO)
	{
		menuDataGlobal.numItems = 0;
		menuDisplayTitle("Confirm Channel");
		displayPrintCentered(30, ((newChannelMode == RADIO_MODE_ANALOG) ? "FM Channel" : "DMR Channel"), FONT_SIZE_2);
		char frequency[SCREEN_LINE_BUFFER_SIZE];
		char frequencyWithUnit[SCREEN_LINE_BUFFER_SIZE];
		formatFrequency(settingsVFOChannel[nonVolatileSettings.currentVFONumber].rxFreq, frequency, sizeof(frequency));
		snprintf(frequencyWithUnit, sizeof(frequencyWithUnit), "%s MHz", frequency);
		displayPrintCentered(55, frequencyWithUnit, FONT_SIZE_3);
		displayPrintCentered(88, "Based on current VFO", FONT_SIZE_1);
		drawKeyBar("GREEN CREATE  RED CANCEL");
		menuDataGlobal.numItems = 1;
	}
	else
	{
		menuDataGlobal.numItems = 0;
		menuDisplayTitle("Channel editor");
		displayPrintCentered(32, "Could not create", FONT_SIZE_1_BOLD);
		displayPrintCentered(54, (setupError ? setupError : "Save failed"), FONT_SIZE_1);
		drawKeyBar("GREEN/RED BACK");
		menuDataGlobal.numItems = ((errorReturnState == APRS_SETUP_MAIN_MENU) ? 2 :
				(errorReturnState == APRS_SETUP_ADD_MENU ? 3 :
				(errorReturnState == APRS_SETUP_EDIT_MENU ? 2 :
				(errorReturnState == APRS_SETUP_CHANNEL_LIST ? channelListCount : APRS_CHANNEL_CHOICE_COUNT))));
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
			switch (setupState)
			{
				case APRS_SETUP_MAIN_MENU: menuDataGlobal.numItems = 2; break;
				case APRS_SETUP_ADD_MENU: menuDataGlobal.numItems = 3; break;
				case APRS_SETUP_EDIT_MENU: menuDataGlobal.numItems = 2; break;
				case APRS_SETUP_CHANNEL_LIST: menuDataGlobal.numItems = channelListCount; break;
				case APRS_SETUP_CONFIRM_VFO: menuDataGlobal.numItems = 3; break;
				default: menuDataGlobal.numItems = APRS_CHANNEL_CHOICE_COUNT; break;
			}
			keypadAlphaEnable = true;
			updateScreen(false);
		}
		return;
	}

	if (setupState == APRS_SETUP_MAIN_MENU)
	{
		if (KEYCHECK_PRESS(ev->keys, KEY_DOWN))
		{
			menuSystemMenuIncrement(&menuDataGlobal.currentItemIndex, 2);
			updateScreen(false);
		}
		else if (KEYCHECK_PRESS(ev->keys, KEY_UP))
		{
			menuSystemMenuDecrement(&menuDataGlobal.currentItemIndex, 2);
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
		{
			setupState = ((menuDataGlobal.currentItemIndex == 0) ? APRS_SETUP_ADD_MENU : APRS_SETUP_EDIT_MENU);
			menuDataGlobal.currentItemIndex = 0;
			menuDataGlobal.numItems = ((setupState == APRS_SETUP_ADD_MENU) ? 3 : 2);
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			menuSystemPopPreviousMenu();
		}
		return;
	}

	if (setupState == APRS_SETUP_ADD_MENU)
	{
		if (KEYCHECK_PRESS(ev->keys, KEY_DOWN))
		{
			menuSystemMenuIncrement(&menuDataGlobal.currentItemIndex, 3);
			updateScreen(false);
		}
		else if (KEYCHECK_PRESS(ev->keys, KEY_UP))
		{
			menuSystemMenuDecrement(&menuDataGlobal.currentItemIndex, 3);
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
		{
			if (menuDataGlobal.currentItemIndex == 0)
			{
				setupState = APRS_SETUP_REGION_LIST;
				menuDataGlobal.currentItemIndex = 0;
				menuDataGlobal.numItems = APRS_CHANNEL_CHOICE_COUNT;
				updateScreen(false);
			}
			else
			{
				newChannelMode = ((menuDataGlobal.currentItemIndex == 1) ? RADIO_MODE_ANALOG : RADIO_MODE_DIGITAL);
				setupState = APRS_SETUP_CONFIRM_VFO;
				updateScreen(false);
			}
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			setupState = APRS_SETUP_MAIN_MENU;
			menuDataGlobal.currentItemIndex = 0;
			menuDataGlobal.numItems = 2;
			updateScreen(false);
		}
		return;
	}

	if (setupState == APRS_SETUP_EDIT_MENU)
	{
		if (KEYCHECK_PRESS(ev->keys, KEY_DOWN))
		{
			menuSystemMenuIncrement(&menuDataGlobal.currentItemIndex, 2);
			updateScreen(false);
		}
		else if (KEYCHECK_PRESS(ev->keys, KEY_UP))
		{
			menuSystemMenuDecrement(&menuDataGlobal.currentItemIndex, 2);
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
		{
			if (menuDataGlobal.currentItemIndex == 0)
			{
				menuSystemPushNewMenu(MENU_CHANNEL_DETAILS);
			}
			else
			{
				buildChannelList();
				if (channelListCount == 0)
				{
					setupError = "No channels in codeplug";
					errorReturnState = APRS_SETUP_EDIT_MENU;
					setupState = APRS_SETUP_ERROR;
				}
				else
				{
					setupState = APRS_SETUP_CHANNEL_LIST;
					menuDataGlobal.currentItemIndex = 0;
					menuDataGlobal.numItems = channelListCount;
				}
				updateScreen(false);
			}
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			setupState = APRS_SETUP_MAIN_MENU;
			menuDataGlobal.currentItemIndex = 1;
			menuDataGlobal.numItems = 2;
			updateScreen(false);
		}
		return;
	}

	if (setupState == APRS_SETUP_CHANNEL_LIST)
	{
		if (KEYCHECK_PRESS(ev->keys, KEY_DOWN))
		{
			menuSystemMenuIncrement(&menuDataGlobal.currentItemIndex, channelListCount);
			updateScreen(false);
		}
		else if (KEYCHECK_PRESS(ev->keys, KEY_UP))
		{
			menuSystemMenuDecrement(&menuDataGlobal.currentItemIndex, channelListCount);
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
		{
			editSelectedChannel();
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			setupState = APRS_SETUP_EDIT_MENU;
			menuDataGlobal.currentItemIndex = 1;
			menuDataGlobal.numItems = 2;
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

	if (setupState == APRS_SETUP_CONFIRM_VFO)
	{
		if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
		{
			if (createVfoChannel())
			{
				soundSetMelody(MELODY_ACK_BEEP);
				menuSystemPopAllAndDisplaySpecificRootMenu(UI_CHANNEL_MODE, true);
			}
			else
			{
				soundSetMelody(MELODY_NACK_BEEP);
				errorReturnState = APRS_SETUP_ADD_MENU;
				setupState = APRS_SETUP_ERROR;
				updateScreen(false);
			}
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			setupState = APRS_SETUP_ADD_MENU;
			menuDataGlobal.currentItemIndex = (newChannelMode == RADIO_MODE_ANALOG ? 1 : 2);
			menuDataGlobal.numItems = 3;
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
		setupState = APRS_SETUP_ADD_MENU;
		menuDataGlobal.currentItemIndex = 0;
		menuDataGlobal.numItems = 3;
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

static bool prepareChannelSlot(int *channelIndex)
{
	if (currentZone.NOT_IN_CODEPLUGDATA_indexNumber == 0xDEADBEEF)
	{
		uiChannelInitializeCurrentZone();
	}

	if (settingsIsOptionBitSet(BIT_CHANNELS_ARE_READ_ONLY))
	{
		setupError = "Channels are read-only";
		return false;
	}

	if ((!CODEPLUG_ZONE_IS_ALLCHANNELS(currentZone)) &&
			(currentZone.NOT_IN_CODEPLUGDATA_numChannelsInZone >= codeplugChannelsPerZone))
	{
		setupError = "Current zone is full";
		return false;
	}

	if (findFreeChannelIndex(channelIndex) == false)
	{
		setupError = "No free channel slot";
		return false;
	}

	return true;
}

static bool saveChannelInCurrentZone(int channelIndex, CodeplugChannel_t *channel)
{
	if (codeplugChannelSaveDataForIndex(channelIndex, channel) == false)
	{
		setupError = "Could not save channel";
		return false;
	}

	codeplugAllChannelsIndexSetUsed(channelIndex);

	if (CODEPLUG_ZONE_IS_ALLCHANNELS(currentZone))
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
		// The channel remains available in the virtual All Channels zone.
		settingsSet(nonVolatileSettings.currentZone, (int16_t)(codeplugZonesGetCount() - 1));
		codeplugSetLastUsedChannelInZone(-1, channelIndex);
	}

	settingsSaveIfNeeded(true);
	return true;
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

	if (prepareChannelSlot(&channelIndex) == false)
	{
		return false;
	}
	if (codeplugAPRSConfigGetCount() >= CODEPLUG_APRS_CONFIG_MAX_COUNT)
	{
		setupError = "APRS profile list is full";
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

	return saveChannelInCurrentZone(channelIndex, &channel);
}

static bool createVfoChannel(void)
{
	CodeplugChannel_t channel = settingsVFOChannel[nonVolatileSettings.currentVFONumber];
	int channelIndex;

	if ((channel.rxFreq == 0U) || (trxGetBandFromFrequency(channel.rxFreq) == FREQUENCY_OUT_OF_BAND))
	{
		setupError = "Set a valid VFO frequency first";
		return false;
	}
	if (prepareChannelSlot(&channelIndex) == false)
	{
		return false;
	}

	if ((channel.txFreq == 0U) || (trxGetBandFromFrequency(channel.txFreq) == FREQUENCY_OUT_OF_BAND))
	{
		channel.txFreq = channel.rxFreq;
	}

	char name[SCREEN_LINE_BUFFER_SIZE];
	snprintf(name, sizeof(name), "%s %d",
			((newChannelMode == RADIO_MODE_ANALOG) ? "New FM" : "New DMR"), channelIndex);
	codeplugUtilConvertStringToBuf(name, channel.name, sizeof(channel.name));
	channel.chMode = newChannelMode;
	channel.aprsConfigIndex = 0U;
	if (newChannelMode == RADIO_MODE_DIGITAL)
	{
		channel.rxTone = 0U;
		channel.txTone = 0U;
	}
	channel.NOT_IN_CODEPLUG_flag = 0U;
	channel.NOT_IN_CODEPLUG_CALCULATED_DISTANCE_X10 = -1;

	return saveChannelInCurrentZone(channelIndex, &channel);
}

static void buildChannelList(void)
{
	channelListCount = 0;
	for (int index = CODEPLUG_CHANNELS_MIN; index <= CODEPLUG_CHANNELS_MAX; index++)
	{
		if (codeplugAllChannelsIndexIsInUse(index))
		{
			channelIndices[channelListCount++] = (uint16_t)index;
		}
	}
}

static void editSelectedChannel(void)
{
	if ((menuDataGlobal.currentItemIndex < 0) || (menuDataGlobal.currentItemIndex >= channelListCount))
	{
		setupError = "Select a channel first";
		errorReturnState = APRS_SETUP_CHANNEL_LIST;
		setupState = APRS_SETUP_ERROR;
		updateScreen(false);
		return;
	}

	int channelIndex = channelIndices[menuDataGlobal.currentItemIndex];
	// The virtual All Channels zone contains every codeplug channel. Select
	// the requested entry there before using the standard Channel Details menu.
	settingsSet(nonVolatileSettings.currentZone, (int16_t)(codeplugZonesGetCount() - 1));
	codeplugSetLastUsedChannelInZone(-1, channelIndex);
	settingsSaveIfNeeded(true);
	menuSystemPopAllAndDisplaySpecificRootMenu(UI_CHANNEL_MODE, true);
	menuSystemPushNewMenu(MENU_CHANNEL_DETAILS);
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
	managerInitialized = false;
}

#endif
