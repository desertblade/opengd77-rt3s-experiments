/*
 * On-radio setup for adding and editing FM/DMR codeplug channels.
 *
 * Use of this source code or binary releases for commercial purposes is
 * strictly forbidden (see license.txt).
 */
#if !defined(PLATFORM_GD77S)

#include "user_interface/uiGlobals.h"
#include "user_interface/menuSystem.h"
#include "user_interface/uiEmcom.h"
#include "user_interface/uiTextEdit.h"
#include "user_interface/uiUtilities.h"
#include "functions/codeplug.h"
#include "functions/sound.h"
#include "functions/trx.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum
{
	APRS_SETUP_MAIN_MENU = 0,
	APRS_SETUP_EDIT_MENU,
	APRS_SETUP_CHANNEL_LIST,
	APRS_SETUP_DELETE_LIST,
	APRS_SETUP_DELETE_CONFIRM,
	APRS_SETUP_VFO_CHANNEL_EDIT,
	APRS_SETUP_CHANNEL_NAME_EDIT,
	APRS_SETUP_CHANNEL_FREQUENCY_EDIT,
	APRS_SETUP_ERROR
} aprsSetupState_t;

typedef enum
{
	CHANNEL_OFFSET_SIMPLEX = 0,
	CHANNEL_OFFSET_TX_HIGH,
	CHANNEL_OFFSET_TX_LOW,
	CHANNEL_OFFSET_CUSTOM
} channelOffsetMode_t;

static aprsSetupState_t setupState;
static aprsSetupState_t errorReturnState;
static const char *setupError;
static char customFrequencyDigits[9];
static uint8_t customFrequencyLength;
static uint8_t newChannelMode;
static channelOffsetMode_t newChannelOffsetMode;
static CodeplugChannel_t newChannelDraft;
static char newChannelName[17];
static char newChannelNameEdit[17];
static uint8_t newChannelFrequencyTarget;
static uint16_t channelIndices[CODEPLUG_CHANNELS_MAX];
static int channelListCount;
static int deleteChannelIndex;
static bool managerInitialized;
static menuStatus_t menuChannelSetupExitCode = MENU_STATUS_SUCCESS;

static void updateScreen(bool isFirstRun);
static void handleEvent(uiEvent_t *ev);
static void drawKeyBar(const char *text);
static bool createVfoChannel(void);
static bool findFreeChannelIndex(int *channelIndex);
static bool prepareChannelSlot(int *channelIndex);
static bool saveChannelInCurrentZone(int channelIndex, CodeplugChannel_t *channel);
static void formatFrequency(uint32_t frequency, char *out, size_t size);
static void buildChannelList(void);
static void editSelectedChannel(void);
static void confirmDeleteSelectedChannel(void);
static void deleteSelectedChannel(void);
static bool startVfoChannelEditor(uint8_t mode);
static bool adjustNewChannelFrequency(uint8_t target, int direction);
static void setNewChannelMode(uint8_t mode);
static bool stepNewChannelOffset(int direction);
static bool applyNewChannelOffset(void);
static uint32_t standardOffsetForFrequency(uint32_t frequency);
static channelOffsetMode_t detectNewChannelOffset(void);
static void formatNewChannelOffset(char *out, size_t size);
static void startChannelNameEdit(void);
static void startChannelFrequencyEdit(uint8_t target);
static void exitCallback(void *data);

menuStatus_t menuChannelEditor(uiEvent_t *ev, bool isFirstRun)
{
	if (isFirstRun)
	{
		if (managerInitialized == false)
		{
			menuDataGlobal.currentItemIndex = 0;
			menuDataGlobal.numItems = 3;
			setupState = APRS_SETUP_MAIN_MENU;
			setupError = NULL;
			customFrequencyDigits[0] = 0;
			customFrequencyLength = 0;
			managerInitialized = true;
			menuSystemRegisterExitCallback(exitCallback, NULL);
		}
		updateScreen(true);
		return (MENU_STATUS_LIST_TYPE | MENU_STATUS_SUCCESS);
	}

	menuChannelSetupExitCode = MENU_STATUS_SUCCESS;
	if (ev->hasEvent)
	{
		handleEvent(ev);
	}
	return menuChannelSetupExitCode;
}

static void updateScreen(bool isFirstRun)
{
	displayClearBuf();

	if (setupState == APRS_SETUP_MAIN_MENU)
	{
		static const char * const items[] =
		{
			"Add Channel",
			"Edit Channel",
			"Delete Channel"
		};

		menuDataGlobal.numItems = 3;
		menuDisplayTitle("Channel Setup");
		for (int i = MENU_START_ITERATION_VALUE; i <= MENU_END_ITERATION_VALUE; i++)
		{
			int item = menuGetMenuOffset(3, i);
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
	else if ((setupState == APRS_SETUP_CHANNEL_LIST) || (setupState == APRS_SETUP_DELETE_LIST))
	{
		bool isDeleteList = (setupState == APRS_SETUP_DELETE_LIST);
		menuDataGlobal.numItems = channelListCount;
		menuDisplayTitle(isDeleteList ? "Delete Channel" : "List Channels");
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
		drawKeyBar(isDeleteList ? "GREEN SELECT  RED BACK" : "GREEN EDIT  RED BACK");
	}
	else if (setupState == APRS_SETUP_DELETE_CONFIRM)
	{
		CodeplugChannel_t channel;
		char name[17];
		char frequency[SCREEN_LINE_BUFFER_SIZE];
		char line[SCREEN_LINE_BUFFER_SIZE];

		codeplugChannelGetDataForIndex(deleteChannelIndex, &channel);
		codeplugUtilConvertBufToString(channel.name, name, sizeof(channel.name));
		if (name[0] == 0)
		{
			snprintf(name, sizeof(name), "Channel %u", (unsigned)deleteChannelIndex);
		}
		formatFrequency(channel.rxFreq, frequency, sizeof(frequency));
		snprintf(line, sizeof(line), "RX %s MHz", frequency);

		menuDataGlobal.numItems = 0;
		menuDisplayTitle("Confirm deletion");
		displayPrintCentered(23, name, FONT_SIZE_2);
		snprintf(frequency, sizeof(frequency), "Channel %04u", (unsigned)deleteChannelIndex);
		displayPrintCentered(38, frequency, FONT_SIZE_1);
		displayPrintCentered(55, line, FONT_SIZE_3);
		displayPrintCentered(83, "This cannot be undone", FONT_SIZE_1);
		drawKeyBar("GREEN DELETE  RED CANCEL");
	}
	else if (setupState == APRS_SETUP_VFO_CHANNEL_EDIT)
	{
		const char *labels[] = { "Name", "RX", "TX", "Offset", "Mode", "Save" };
		char values[6][SCREEN_LINE_BUFFER_SIZE];
		char line[SCREEN_LINE_BUFFER_SIZE];
		formatFrequency(newChannelDraft.rxFreq, values[1], sizeof(values[1]));
		formatFrequency(newChannelDraft.txFreq, values[2], sizeof(values[2]));
		formatNewChannelOffset(values[3], sizeof(values[3]));
		size_t channelNameLength = strlen(newChannelName);
		snprintf(values[0], sizeof(values[0]), "%.*s%s",
				(int)((channelNameLength > 12U) ? 9U : 12U), newChannelName,
				(channelNameLength > 12U) ? "..." : "");
		snprintf(values[4], sizeof(values[4]), "%s",
				(newChannelMode == RADIO_MODE_ANALOG) ? "FM" : "DMR");
		snprintf(values[5], sizeof(values[5]), "CREATE");

		menuDataGlobal.numItems = 6;
		menuDisplayTitle("Add Channel");
		for (int i = MENU_START_ITERATION_VALUE; i <= MENU_END_ITERATION_VALUE; i++)
		{
			int item = menuGetMenuOffset(menuDataGlobal.numItems, i);
			if ((item == MENU_OFFSET_BEFORE_FIRST_ENTRY) || (item == MENU_OFFSET_AFTER_LAST_ENTRY))
			{
				continue;
			}
			snprintf(line, sizeof(line), "%-6s %s", labels[item], values[item]);
			menuDisplayEntry(i, item, line, 7, THEME_ITEM_FG_MENU_ITEM, THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
		}
		drawKeyBar("GREEN EDIT  RED BACK");
	}
	else if (setupState == APRS_SETUP_CHANNEL_NAME_EDIT)
	{
		menuDataGlobal.numItems = 0;
		uiTextEditDraw("Channel name", NULL);
		return;
	}
	else if (setupState == APRS_SETUP_CHANNEL_FREQUENCY_EDIT)
	{
		char digits[9];
		for (int i = 0; i < 8; i++)
		{
			digits[i] = ((i < customFrequencyLength) ? customFrequencyDigits[i] : '_');
		}
		digits[8] = 0;
		menuDataGlobal.numItems = 0;
		menuDisplayTitle((newChannelFrequencyTarget == 0U) ? "RX frequency" : "TX frequency");
		char value[SCREEN_LINE_BUFFER_SIZE];
		snprintf(value, sizeof(value), "%c%c%c.%c%c%c%c%c",
				digits[0], digits[1], digits[2], digits[3], digits[4], digits[5], digits[6], digits[7]);
		displayPrintCentered(43, value, FONT_SIZE_3);
		displayPrintCentered(80, (setupError ? setupError : "Digits are MHz x 100000"), FONT_SIZE_1);
		drawKeyBar("DIGITS  # DELETE  * CLEAR");
	}
	else
	{
		menuDataGlobal.numItems = 0;
		menuDisplayTitle("Channel Setup");
		displayPrintCentered(32, "Action failed", FONT_SIZE_1_BOLD);
		displayPrintCentered(54, (setupError ? setupError : "Save failed"), FONT_SIZE_1);
		drawKeyBar("GREEN/RED BACK");
		switch (errorReturnState)
		{
			case APRS_SETUP_MAIN_MENU: menuDataGlobal.numItems = 3; break;
			case APRS_SETUP_EDIT_MENU: menuDataGlobal.numItems = 2; break;
			case APRS_SETUP_CHANNEL_LIST:
			case APRS_SETUP_DELETE_LIST: menuDataGlobal.numItems = channelListCount; break;
			case APRS_SETUP_VFO_CHANNEL_EDIT: menuDataGlobal.numItems = 6; break;
			default: menuDataGlobal.numItems = 0; break;
		}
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

	if (setupState == APRS_SETUP_CHANNEL_NAME_EDIT)
	{
		textEditResult_t result = uiTextEditHandleEvent(ev);
		if (result == TEXT_EDIT_CHANGED)
		{
			uiTextEditDraw("Channel name", NULL);
		}
		else if (result == TEXT_EDIT_DONE)
		{
			if (newChannelNameEdit[0] == 0)
			{
				soundSetMelody(MELODY_ERROR_BEEP);
				startChannelNameEdit();
			}
			else
			{
				snprintf(newChannelName, sizeof(newChannelName), "%s", newChannelNameEdit);
				setupState = APRS_SETUP_VFO_CHANNEL_EDIT;
				updateScreen(false);
			}
		}
		else if (result == TEXT_EDIT_CANCEL)
		{
			setupState = APRS_SETUP_VFO_CHANNEL_EDIT;
			updateScreen(false);
		}
		return;
	}

	if (setupState == APRS_SETUP_CHANNEL_FREQUENCY_EDIT)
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

			uint32_t frequency = (uint32_t)strtoul(customFrequencyDigits, NULL, 10);
			if (trxGetBandFromFrequency(frequency) == FREQUENCY_OUT_OF_BAND)
			{
				setupError = "Frequency outside radio band";
				updateScreen(false);
				return;
			}

			uint32_t oldRxFrequency = newChannelDraft.rxFreq;
			uint32_t oldTxFrequency = newChannelDraft.txFreq;
			if (newChannelFrequencyTarget == 0U)
			{
				newChannelDraft.rxFreq = frequency;
				newChannelOffsetMode = detectNewChannelOffset();
			}
			else
			{
				newChannelDraft.txFreq = frequency;
				if (newChannelOffsetMode == CHANNEL_OFFSET_CUSTOM)
				{
					newChannelOffsetMode = detectNewChannelOffset();
				}
				else if (applyNewChannelOffset() == false)
				{
					newChannelDraft.rxFreq = oldRxFrequency;
					newChannelDraft.txFreq = oldTxFrequency;
					setupError = "RX outside radio band";
					soundSetMelody(MELODY_ERROR_BEEP);
					updateScreen(false);
					return;
				}
			}
			keypadAlphaEnable = true;
			setupError = NULL;
			setupState = APRS_SETUP_VFO_CHANNEL_EDIT;
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			keypadAlphaEnable = true;
			setupError = NULL;
			setupState = APRS_SETUP_VFO_CHANNEL_EDIT;
			updateScreen(false);
		}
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
				case APRS_SETUP_MAIN_MENU: menuDataGlobal.numItems = 3; break;
				case APRS_SETUP_EDIT_MENU: menuDataGlobal.numItems = 2; break;
				case APRS_SETUP_CHANNEL_LIST: menuDataGlobal.numItems = channelListCount; break;
				case APRS_SETUP_DELETE_LIST: menuDataGlobal.numItems = channelListCount; break;
				case APRS_SETUP_DELETE_CONFIRM: menuDataGlobal.numItems = 0; break;
				case APRS_SETUP_VFO_CHANNEL_EDIT: menuDataGlobal.numItems = 6; break;
				case APRS_SETUP_CHANNEL_NAME_EDIT:
				case APRS_SETUP_CHANNEL_FREQUENCY_EDIT: menuDataGlobal.numItems = 0; break;
				default: menuDataGlobal.numItems = 0; break;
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
				uint8_t mode = settingsVFOChannel[nonVolatileSettings.currentVFONumber].chMode;
				if (mode != RADIO_MODE_DIGITAL)
				{
					mode = RADIO_MODE_ANALOG;
				}
				startVfoChannelEditor(mode);
				return;
			}
			else if (menuDataGlobal.currentItemIndex == 1)
			{
				setupState = APRS_SETUP_EDIT_MENU;
				menuDataGlobal.currentItemIndex = 0;
				menuDataGlobal.numItems = 2;
			}
			else
			{
				buildChannelList();
				if (channelListCount == 0)
				{
					setupError = "No channels in codeplug";
					errorReturnState = APRS_SETUP_MAIN_MENU;
					setupState = APRS_SETUP_ERROR;
				}
				else
				{
					setupState = APRS_SETUP_DELETE_LIST;
					menuDataGlobal.currentItemIndex = 0;
					menuDataGlobal.numItems = channelListCount;
				}
			}
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			menuSystemPopPreviousMenu();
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
			menuDataGlobal.numItems = 3;
			updateScreen(false);
		}
		return;
	}

	if ((setupState == APRS_SETUP_CHANNEL_LIST) || (setupState == APRS_SETUP_DELETE_LIST))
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
			if (setupState == APRS_SETUP_CHANNEL_LIST)
			{
				editSelectedChannel();
			}
			else
			{
				confirmDeleteSelectedChannel();
			}
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			if (setupState == APRS_SETUP_CHANNEL_LIST)
			{
				setupState = APRS_SETUP_EDIT_MENU;
				menuDataGlobal.currentItemIndex = 1;
				menuDataGlobal.numItems = 2;
			}
			else
			{
				setupState = APRS_SETUP_MAIN_MENU;
				menuDataGlobal.currentItemIndex = 2;
				menuDataGlobal.numItems = 3;
			}
			updateScreen(false);
		}
		return;
	}

	if (setupState == APRS_SETUP_DELETE_CONFIRM)
	{
		if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
		{
			deleteSelectedChannel();
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			setupState = APRS_SETUP_DELETE_LIST;
			menuDataGlobal.numItems = channelListCount;
			updateScreen(false);
		}
		return;
	}

	if (setupState == APRS_SETUP_VFO_CHANNEL_EDIT)
	{
		if (KEYCHECK_SHORTUP(ev->keys, KEY_ROTARY_INCREMENT) ||
				KEYCHECK_SHORTUP(ev->keys, KEY_ROTARY_DECREMENT))
		{
			int direction = (KEYCHECK_SHORTUP(ev->keys, KEY_ROTARY_INCREMENT) ? 1 : -1);
			switch (menuDataGlobal.currentItemIndex)
			{
				case 1:
				case 2:
					if (adjustNewChannelFrequency((uint8_t)(menuDataGlobal.currentItemIndex - 1), direction) == false)
					{
						soundSetMelody(MELODY_ERROR_BEEP);
					}
					break;
				case 3:
					if (stepNewChannelOffset(direction) == false)
					{
						soundSetMelody(MELODY_ERROR_BEEP);
					}
					break;
				case 4:
					setNewChannelMode((direction > 0) ? RADIO_MODE_DIGITAL : RADIO_MODE_ANALOG);
					break;
				default:
					if (direction > 0)
					{
						menuSystemMenuIncrement(&menuDataGlobal.currentItemIndex, 6);
					}
					else
					{
						menuSystemMenuDecrement(&menuDataGlobal.currentItemIndex, 6);
					}
					break;
			}
			updateScreen(false);
		}
		else if (KEYCHECK_PRESS(ev->keys, KEY_DOWN))
		{
			menuSystemMenuIncrement(&menuDataGlobal.currentItemIndex, 6);
			updateScreen(false);
		}
		else if (KEYCHECK_PRESS(ev->keys, KEY_UP))
		{
			menuSystemMenuDecrement(&menuDataGlobal.currentItemIndex, 6);
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
		{
			switch (menuDataGlobal.currentItemIndex)
			{
				case 0:
					startChannelNameEdit();
					break;
				case 1:
					startChannelFrequencyEdit(0U);
					break;
				case 2:
					startChannelFrequencyEdit(1U);
					break;
				case 3:
					if (stepNewChannelOffset(1) == false)
					{
						soundSetMelody(MELODY_ERROR_BEEP);
					}
					updateScreen(false);
					break;
				case 4:
					setNewChannelMode((newChannelMode == RADIO_MODE_ANALOG) ? RADIO_MODE_DIGITAL : RADIO_MODE_ANALOG);
					updateScreen(false);
					break;
				case 5:
					if (createVfoChannel())
					{
						soundSetMelody(MELODY_ACK_BEEP);
						menuSystemPopAllAndDisplaySpecificRootMenu(UI_CHANNEL_MODE, true);
					}
					else
					{
						soundSetMelody(MELODY_NACK_BEEP);
						errorReturnState = APRS_SETUP_VFO_CHANNEL_EDIT;
						setupState = APRS_SETUP_ERROR;
						updateScreen(false);
					}
					break;
				default:
					break;
			}
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			setupState = APRS_SETUP_MAIN_MENU;
			menuDataGlobal.currentItemIndex = 0;
			menuDataGlobal.numItems = 3;
			updateScreen(false);
		}
		return;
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

static bool createVfoChannel(void)
{
	CodeplugChannel_t channel = newChannelDraft;
	int channelIndex;

	if ((channel.rxFreq == 0U) || (trxGetBandFromFrequency(channel.rxFreq) == FREQUENCY_OUT_OF_BAND))
	{
		setupError = "RX frequency is invalid";
		return false;
	}
	if ((channel.txFreq == 0U) || (trxGetBandFromFrequency(channel.txFreq) == FREQUENCY_OUT_OF_BAND))
	{
		setupError = "TX frequency is invalid";
		return false;
	}
	if (prepareChannelSlot(&channelIndex) == false)
	{
		return false;
	}

	codeplugUtilConvertStringToBuf(newChannelName, channel.name, sizeof(channel.name));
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

static void confirmDeleteSelectedChannel(void)
{
	if ((menuDataGlobal.currentItemIndex < 0) || (menuDataGlobal.currentItemIndex >= channelListCount))
	{
		setupError = "Select a channel first";
		errorReturnState = APRS_SETUP_DELETE_LIST;
		setupState = APRS_SETUP_ERROR;
		updateScreen(false);
		return;
	}

	deleteChannelIndex = channelIndices[menuDataGlobal.currentItemIndex];
	setupError = NULL;
	setupState = APRS_SETUP_DELETE_CONFIRM;
	menuDataGlobal.numItems = 0;
	updateScreen(false);
}

static void deleteSelectedChannel(void)
{
	if (channelListCount <= 1)
	{
		setupError = "At least one channel is required";
		errorReturnState = APRS_SETUP_DELETE_CONFIRM;
		setupState = APRS_SETUP_ERROR;
		updateScreen(false);
		return;
	}

	if (settingsIsOptionBitSet(BIT_CHANNELS_ARE_READ_ONLY))
	{
		setupError = "Channels are read-only";
		errorReturnState = APRS_SETUP_DELETE_CONFIRM;
		setupState = APRS_SETUP_ERROR;
		updateScreen(false);
		return;
	}

	if (codeplugChannelDelete(deleteChannelIndex) == false)
	{
		setupError = "Could not delete channel";
		errorReturnState = APRS_SETUP_DELETE_CONFIRM;
		setupState = APRS_SETUP_ERROR;
		updateScreen(false);
		return;
	}

	soundSetMelody(MELODY_ACK_BEEP);
	bool deletedActiveChannel = (uiDataGlobal.currentSelectedChannelNumber == deleteChannelIndex);
	buildChannelList();
	if (deletedActiveChannel && (channelListCount > 0))
	{
		settingsSet(nonVolatileSettings.currentZone, (int16_t)(codeplugZonesGetCount() - 1));
		codeplugSetLastUsedChannelInZone(-1, (int16_t)channelIndices[0]);
		settingsSaveIfNeeded(true);
		// The channel-mode root can reuse its in-memory channel on first-run.
		// Invalidate it so the next-channel selection is loaded from the codeplug.
		uiChannelModeColdStart();
		menuSystemPopAllAndDisplaySpecificRootMenu(UI_CHANNEL_MODE, true);
		return;
	}

	if (menuDataGlobal.currentItemIndex >= channelListCount)
	{
		menuDataGlobal.currentItemIndex = channelListCount - 1;
	}
	if (menuDataGlobal.currentItemIndex < 0)
	{
		menuDataGlobal.currentItemIndex = 0;
	}
	setupState = APRS_SETUP_DELETE_LIST;
	menuDataGlobal.numItems = channelListCount;
	updateScreen(false);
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

static bool adjustNewChannelFrequency(uint8_t target, int direction)
{
	uint32_t *frequency = ((target == 0U) ? &newChannelDraft.rxFreq : &newChannelDraft.txFreq);
	uint32_t step = (uint32_t)VFO_FREQ_STEP_TABLE[VFO_FREQ_STEP_INDEX(newChannelDraft.VFOflag5)];
	int64_t adjusted = (int64_t)*frequency + ((int64_t)step * direction);

	if ((adjusted < 0) || (adjusted > UINT32_MAX) ||
			(trxGetBandFromFrequency((uint32_t)adjusted) == FREQUENCY_OUT_OF_BAND))
	{
		return false;
	}

	uint32_t oldRxFrequency = newChannelDraft.rxFreq;
	uint32_t oldTxFrequency = newChannelDraft.txFreq;
	*frequency = (uint32_t)adjusted;

	if (target == 0U)
	{
		newChannelOffsetMode = detectNewChannelOffset();
	}
	else if (newChannelOffsetMode == CHANNEL_OFFSET_CUSTOM)
	{
		newChannelOffsetMode = detectNewChannelOffset();
	}
	else if (applyNewChannelOffset() == false)
	{
		newChannelDraft.rxFreq = oldRxFrequency;
		newChannelDraft.txFreq = oldTxFrequency;
		return false;
	}

	return true;
}

static uint32_t standardOffsetForFrequency(uint32_t frequency)
{
	switch (trxGetBandFromFrequency(frequency))
	{
		case RADIO_BAND_VHF:
			return 60000U;  // 600 kHz
		case RADIO_BAND_220MHz:
			return 160000U; // 1.6 MHz
		case RADIO_BAND_UHF:
			return 500000U; // 5 MHz
		default:
			return 0U;
	}
}

static channelOffsetMode_t detectNewChannelOffset(void)
{
	uint32_t standardOffset = standardOffsetForFrequency(newChannelDraft.txFreq);
	if (newChannelDraft.rxFreq == newChannelDraft.txFreq)
	{
		return CHANNEL_OFFSET_SIMPLEX;
	}
	if (standardOffset == 0U)
	{
		return CHANNEL_OFFSET_CUSTOM;
	}
	if ((newChannelDraft.txFreq > newChannelDraft.rxFreq) &&
			((newChannelDraft.txFreq - newChannelDraft.rxFreq) == standardOffset))
	{
		return CHANNEL_OFFSET_TX_HIGH;
	}
	if ((newChannelDraft.rxFreq > newChannelDraft.txFreq) &&
			((newChannelDraft.rxFreq - newChannelDraft.txFreq) == standardOffset))
	{
		return CHANNEL_OFFSET_TX_LOW;
	}
	return CHANNEL_OFFSET_CUSTOM;
}

static bool applyNewChannelOffset(void)
{
	uint32_t standardOffset = standardOffsetForFrequency(newChannelDraft.txFreq);
	uint64_t rxFrequency = newChannelDraft.txFreq;

	switch (newChannelOffsetMode)
	{
		case CHANNEL_OFFSET_SIMPLEX:
			break;
		case CHANNEL_OFFSET_TX_HIGH:
			if ((standardOffset == 0U) || (newChannelDraft.txFreq < standardOffset))
			{
				return false;
			}
			rxFrequency -= standardOffset;
			break;
		case CHANNEL_OFFSET_TX_LOW:
			if (standardOffset == 0U)
			{
				return false;
			}
			rxFrequency += standardOffset;
			break;
		case CHANNEL_OFFSET_CUSTOM:
		default:
			return true;
	}

	if ((rxFrequency > UINT32_MAX) ||
			(trxGetBandFromFrequency((uint32_t)rxFrequency) == FREQUENCY_OUT_OF_BAND))
	{
		return false;
	}

	newChannelDraft.rxFreq = (uint32_t)rxFrequency;
	return true;
}

static bool stepNewChannelOffset(int direction)
{
	channelOffsetMode_t nextMode;

	if (standardOffsetForFrequency(newChannelDraft.txFreq) == 0U)
	{
		return false;
	}

	if (newChannelOffsetMode == CHANNEL_OFFSET_CUSTOM)
	{
		nextMode = ((direction > 0) ? CHANNEL_OFFSET_TX_HIGH : CHANNEL_OFFSET_TX_LOW);
	}
	else
	{
		nextMode = (channelOffsetMode_t)(((int)newChannelOffsetMode + direction + 3) % 3);
	}

	channelOffsetMode_t oldMode = newChannelOffsetMode;
	uint32_t oldRxFrequency = newChannelDraft.rxFreq;
	newChannelOffsetMode = nextMode;
	if (applyNewChannelOffset() == false)
	{
		newChannelOffsetMode = oldMode;
		newChannelDraft.rxFreq = oldRxFrequency;
		return false;
	}
	return true;
}

static void formatNewChannelOffset(char *out, size_t size)
{
	uint32_t standardOffset = standardOffsetForFrequency(newChannelDraft.txFreq);

	switch (newChannelOffsetMode)
	{
		case CHANNEL_OFFSET_SIMPLEX:
			snprintf(out, size, "Simplex");
			break;
		case CHANNEL_OFFSET_TX_HIGH:
			snprintf(out, size, "TX +%s",
					(standardOffset == 60000U) ? "600k" :
					((standardOffset == 160000U) ? "1.6M" : "5M"));
			break;
		case CHANNEL_OFFSET_TX_LOW:
			snprintf(out, size, "TX -%s",
					(standardOffset == 60000U) ? "600k" :
					((standardOffset == 160000U) ? "1.6M" : "5M"));
			break;
		case CHANNEL_OFFSET_CUSTOM:
		default:
			snprintf(out, size, "Custom");
			break;
	}
}

static void setNewChannelMode(uint8_t mode)
{
	bool nameIsDefault = ((strcmp(newChannelName, "New FM") == 0) ||
			(strcmp(newChannelName, "New DMR") == 0));
	newChannelMode = mode;
	newChannelDraft.chMode = mode;
	if (nameIsDefault)
	{
		snprintf(newChannelName, sizeof(newChannelName), "%s",
				(mode == RADIO_MODE_ANALOG) ? "New FM" : "New DMR");
	}
	if (mode == RADIO_MODE_DIGITAL)
	{
		newChannelDraft.rxTone = 0U;
		newChannelDraft.txTone = 0U;
	}
}

static bool startVfoChannelEditor(uint8_t mode)
{
	newChannelDraft = settingsVFOChannel[nonVolatileSettings.currentVFONumber];
	newChannelMode = mode;

	if ((newChannelDraft.rxFreq == 0U) || (trxGetBandFromFrequency(newChannelDraft.rxFreq) == FREQUENCY_OUT_OF_BAND))
	{
		setupError = "Set a valid VFO frequency first";
		errorReturnState = APRS_SETUP_MAIN_MENU;
		setupState = APRS_SETUP_ERROR;
		updateScreen(false);
		return false;
	}

	if ((newChannelDraft.txFreq == 0U) || (trxGetBandFromFrequency(newChannelDraft.txFreq) == FREQUENCY_OUT_OF_BAND))
	{
		newChannelDraft.txFreq = newChannelDraft.rxFreq;
	}

	newChannelOffsetMode = detectNewChannelOffset();
	newChannelDraft.chMode = mode;
	newChannelDraft.aprsConfigIndex = 0U;
	newChannelDraft.NOT_IN_CODEPLUG_flag = 0U;
	newChannelDraft.NOT_IN_CODEPLUG_CALCULATED_DISTANCE_X10 = -1;
	if (mode == RADIO_MODE_DIGITAL)
	{
		newChannelDraft.rxTone = 0U;
		newChannelDraft.txTone = 0U;
	}

	snprintf(newChannelName, sizeof(newChannelName), "%s",
			(mode == RADIO_MODE_ANALOG) ? "New FM" : "New DMR");
	menuDataGlobal.currentItemIndex = 0;
	menuDataGlobal.numItems = 6;
	setupState = APRS_SETUP_VFO_CHANNEL_EDIT;
	setupError = NULL;
	updateScreen(false);
	return true;
}

static void startChannelNameEdit(void)
{
	snprintf(newChannelNameEdit, sizeof(newChannelNameEdit), "%s", newChannelName);
	setupState = APRS_SETUP_CHANNEL_NAME_EDIT;
	uiTextEditStart(newChannelNameEdit, 16U, false);
	uiTextEditDraw("Channel name", NULL);
}

static void startChannelFrequencyEdit(uint8_t target)
{
	uint32_t frequency = ((target == 0U) ? newChannelDraft.rxFreq : newChannelDraft.txFreq);

	newChannelFrequencyTarget = target;
	snprintf(customFrequencyDigits, sizeof(customFrequencyDigits), "%08lu", (unsigned long)frequency);
	customFrequencyLength = 8U;
	keypadAlphaEnable = false;
	setupError = NULL;
	setupState = APRS_SETUP_CHANNEL_FREQUENCY_EDIT;
	updateScreen(false);
}

static void exitCallback(void *data)
{
	(void)data;
	keypadAlphaEnable = true;
	managerInitialized = false;
}

#endif
