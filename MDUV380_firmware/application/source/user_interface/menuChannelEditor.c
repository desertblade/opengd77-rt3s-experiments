/*
 * On-radio setup for adding and editing FM/DMR codeplug channels.
 *
 * Use of this source code or binary releases for commercial purposes is
 * strictly forbidden (see license.txt).
 */
#if !defined(PLATFORM_GD77S)

#include "user_interface/uiGlobals.h"
#include "user_interface/menuSystem.h"
#include "user_interface/uiUtilities.h"
#include "functions/codeplug.h"
#include "functions/sound.h"

#include <stdio.h>
#include <string.h>

typedef enum
{
	CHANNEL_EDITOR_MAIN_MENU = 0,
	CHANNEL_EDITOR_EDIT_MENU,
	CHANNEL_EDITOR_CHANNEL_LIST,
	CHANNEL_EDITOR_DELETE_LIST,
	CHANNEL_EDITOR_DELETE_CONFIRM,
	CHANNEL_EDITOR_ERROR
} aprsSetupState_t;

static aprsSetupState_t setupState;
static aprsSetupState_t errorReturnState;
static const char *setupError;
static int channelListCount;
static int deleteChannelIndex;
static bool managerInitialized;
static menuStatus_t menuChannelSetupExitCode = MENU_STATUS_SUCCESS;

static void updateScreen(bool isFirstRun);
static void handleEvent(uiEvent_t *ev);
static void drawKeyBar(const char *text);
static void formatFrequency(uint32_t frequency, char *out, size_t size);
static void buildChannelList(void);
static int channelIndexAt(int position);
static void editSelectedChannel(void);
static void confirmDeleteSelectedChannel(void);
static void deleteSelectedChannel(void);
static void exitCallback(void *data);

menuStatus_t menuChannelEditor(uiEvent_t *ev, bool isFirstRun)
{
	if (isFirstRun)
	{
		if (managerInitialized == false)
		{
			menuDataGlobal.currentItemIndex = 0;
			menuDataGlobal.numItems = 3;
			setupState = CHANNEL_EDITOR_MAIN_MENU;
			setupError = NULL;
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

	if (setupState == CHANNEL_EDITOR_MAIN_MENU)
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
	else if (setupState == CHANNEL_EDITOR_EDIT_MENU)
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
	else if ((setupState == CHANNEL_EDITOR_CHANNEL_LIST) || (setupState == CHANNEL_EDITOR_DELETE_LIST))
	{
		bool isDeleteList = (setupState == CHANNEL_EDITOR_DELETE_LIST);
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
				int channelIndex = channelIndexAt(item);
				if (channelIndex < 0)
				{
					continue;
				}
				codeplugChannelGetDataForIndex(channelIndex, &channel);
				codeplugUtilConvertBufToString(channel.name, name, sizeof(channel.name));
				if (name[0] == 0)
				{
					snprintf(name, sizeof(name), "Channel %u", (unsigned)channelIndex);
				}
				snprintf(line, sizeof(line), "%04u %-10.10s %u.%03u",
						(unsigned)channelIndex, name,
						(unsigned)(channel.rxFreq / 100000U),
						(unsigned)((channel.rxFreq % 100000U) / 100U));
				menuDisplayEntry(i, item, line, 0, THEME_ITEM_FG_MENU_ITEM, THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
			}
		}
		drawKeyBar(isDeleteList ? "GREEN SELECT  RED BACK" : "GREEN EDIT  RED BACK");
	}
	else if (setupState == CHANNEL_EDITOR_DELETE_CONFIRM)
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
		drawKeyBar("GRN DELETE  RED BACK");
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
			case CHANNEL_EDITOR_MAIN_MENU: menuDataGlobal.numItems = 3; break;
			case CHANNEL_EDITOR_EDIT_MENU: menuDataGlobal.numItems = 2; break;
			case CHANNEL_EDITOR_CHANNEL_LIST:
			case CHANNEL_EDITOR_DELETE_LIST: menuDataGlobal.numItems = channelListCount; break;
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

	if (setupState == CHANNEL_EDITOR_ERROR)
	{
		if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN) || KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			setupState = errorReturnState;
			setupError = NULL;
			switch (setupState)
			{
				case CHANNEL_EDITOR_MAIN_MENU: menuDataGlobal.numItems = 3; break;
				case CHANNEL_EDITOR_EDIT_MENU: menuDataGlobal.numItems = 2; break;
				case CHANNEL_EDITOR_CHANNEL_LIST: menuDataGlobal.numItems = channelListCount; break;
				case CHANNEL_EDITOR_DELETE_LIST: menuDataGlobal.numItems = channelListCount; break;
				case CHANNEL_EDITOR_DELETE_CONFIRM: menuDataGlobal.numItems = 0; break;
				default: menuDataGlobal.numItems = 0; break;
			}
			keypadAlphaEnable = true;
			updateScreen(false);
		}
		return;
	}

	if (setupState == CHANNEL_EDITOR_MAIN_MENU)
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
				if (settingsIsOptionBitSet(BIT_CHANNELS_ARE_READ_ONLY))
				{
					setupError = "Channels are read-only";
					errorReturnState = CHANNEL_EDITOR_MAIN_MENU;
					setupState = CHANNEL_EDITOR_ERROR;
					updateScreen(false);
					return;
				}
				uint8_t mode = settingsVFOChannel[nonVolatileSettings.currentVFONumber].chMode;
				if (mode != RADIO_MODE_DIGITAL)
				{
					mode = RADIO_MODE_ANALOG;
				}
				if (menuChannelDetailsPrepareNewChannel(mode))
				{
					menuSystemPushNewMenu(MENU_CHANNEL_DETAILS);
				}
				else
				{
					setupError = "Set a valid VFO frequency first";
					errorReturnState = CHANNEL_EDITOR_MAIN_MENU;
					setupState = CHANNEL_EDITOR_ERROR;
					updateScreen(false);
				}
				return;
			}
			else if (menuDataGlobal.currentItemIndex == 1)
			{
				setupState = CHANNEL_EDITOR_EDIT_MENU;
				menuDataGlobal.currentItemIndex = 0;
				menuDataGlobal.numItems = 2;
			}
			else
			{
				buildChannelList();
				if (channelListCount == 0)
				{
					setupError = "No channels in codeplug";
					errorReturnState = CHANNEL_EDITOR_MAIN_MENU;
					setupState = CHANNEL_EDITOR_ERROR;
				}
				else
				{
					setupState = CHANNEL_EDITOR_DELETE_LIST;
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

	if (setupState == CHANNEL_EDITOR_EDIT_MENU)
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
					errorReturnState = CHANNEL_EDITOR_EDIT_MENU;
					setupState = CHANNEL_EDITOR_ERROR;
				}
				else
				{
					setupState = CHANNEL_EDITOR_CHANNEL_LIST;
					menuDataGlobal.currentItemIndex = 0;
					menuDataGlobal.numItems = channelListCount;
				}
				updateScreen(false);
			}
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			setupState = CHANNEL_EDITOR_MAIN_MENU;
			menuDataGlobal.currentItemIndex = 1;
			menuDataGlobal.numItems = 3;
			updateScreen(false);
		}
		return;
	}

	if ((setupState == CHANNEL_EDITOR_CHANNEL_LIST) || (setupState == CHANNEL_EDITOR_DELETE_LIST))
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
			if (setupState == CHANNEL_EDITOR_CHANNEL_LIST)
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
			if (setupState == CHANNEL_EDITOR_CHANNEL_LIST)
			{
				setupState = CHANNEL_EDITOR_EDIT_MENU;
				menuDataGlobal.currentItemIndex = 1;
				menuDataGlobal.numItems = 2;
			}
			else
			{
				setupState = CHANNEL_EDITOR_MAIN_MENU;
				menuDataGlobal.currentItemIndex = 2;
				menuDataGlobal.numItems = 3;
			}
			updateScreen(false);
		}
		return;
	}

	if (setupState == CHANNEL_EDITOR_DELETE_CONFIRM)
	{
		if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
		{
			deleteSelectedChannel();
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			setupState = CHANNEL_EDITOR_DELETE_LIST;
			menuDataGlobal.numItems = channelListCount;
			updateScreen(false);
		}
		return;
	}

}

static void buildChannelList(void)
{
	channelListCount = 0;
	for (int index = CODEPLUG_CHANNELS_MIN; index <= CODEPLUG_CHANNELS_MAX; index++)
	{
		if (codeplugAllChannelsIndexIsInUse(index))
		{
			channelListCount++;
		}
	}
}

static int channelIndexAt(int position)
{
	if ((position < 0) || (position >= channelListCount))
	{
		return -1;
	}

	for (int index = CODEPLUG_CHANNELS_MIN; index <= CODEPLUG_CHANNELS_MAX; index++)
	{
		if (codeplugAllChannelsIndexIsInUse(index) && (position-- == 0))
		{
			return index;
		}
	}
	return -1;
}

static void editSelectedChannel(void)
{
	if ((menuDataGlobal.currentItemIndex < 0) || (menuDataGlobal.currentItemIndex >= channelListCount))
	{
		setupError = "Select a channel first";
		errorReturnState = CHANNEL_EDITOR_CHANNEL_LIST;
		setupState = CHANNEL_EDITOR_ERROR;
		updateScreen(false);
		return;
	}

	int channelIndex = channelIndexAt(menuDataGlobal.currentItemIndex);
	if (channelIndex < 0)
	{
		return;
	}
	// The virtual All Channels zone contains every codeplug channel. Select
	// the requested entry there before using the standard Channel Details menu.
	settingsSet(nonVolatileSettings.currentZone, (int16_t)(codeplugZonesGetCount() - 1));
	codeplugSetLastUsedChannelInZone(-1, channelIndex);
	settingsSaveIfNeeded(true);
	// The channel root can otherwise reuse the previous channel's cached data.
	channelScreenChannelData.rxFreq = 0U;
	menuSystemPopAllAndDisplaySpecificRootMenu(UI_CHANNEL_MODE, true);
	menuSystemPushNewMenu(MENU_CHANNEL_DETAILS);
}

static void confirmDeleteSelectedChannel(void)
{
	if ((menuDataGlobal.currentItemIndex < 0) || (menuDataGlobal.currentItemIndex >= channelListCount))
	{
		setupError = "Select a channel first";
		errorReturnState = CHANNEL_EDITOR_DELETE_LIST;
		setupState = CHANNEL_EDITOR_ERROR;
		updateScreen(false);
		return;
	}

	deleteChannelIndex = channelIndexAt(menuDataGlobal.currentItemIndex);
	if (deleteChannelIndex < 0)
	{
		return;
	}
	setupError = NULL;
	setupState = CHANNEL_EDITOR_DELETE_CONFIRM;
	menuDataGlobal.numItems = 0;
	updateScreen(false);
}

static void deleteSelectedChannel(void)
{
	if (channelListCount <= 1)
	{
		setupError = "At least one channel is required";
		errorReturnState = CHANNEL_EDITOR_DELETE_CONFIRM;
		setupState = CHANNEL_EDITOR_ERROR;
		updateScreen(false);
		return;
	}

	if (settingsIsOptionBitSet(BIT_CHANNELS_ARE_READ_ONLY))
	{
		setupError = "Channels are read-only";
		errorReturnState = CHANNEL_EDITOR_DELETE_CONFIRM;
		setupState = CHANNEL_EDITOR_ERROR;
		updateScreen(false);
		return;
	}

	if (codeplugChannelDelete(deleteChannelIndex) == false)
	{
		setupError = "Could not delete channel";
		errorReturnState = CHANNEL_EDITOR_DELETE_CONFIRM;
		setupState = CHANNEL_EDITOR_ERROR;
		updateScreen(false);
		return;
	}

	soundSetMelody(MELODY_ACK_BEEP);
	buildChannelList();
	bool deletedActiveChannel = (uiDataGlobal.currentSelectedChannelNumber == deleteChannelIndex) && (channelListCount > 0);
	if (deletedActiveChannel)
	{
		settingsSet(nonVolatileSettings.currentZone, (int16_t)(codeplugZonesGetCount() - 1));
		codeplugSetLastUsedChannelInZone(-1, (int16_t)channelIndexAt(0));
		settingsSaveIfNeeded(true);
	}

	// Deleting another channel can also change zone indices and All Channels.
	uiChannelInitializeCurrentZone();
	uiChannelModeColdStart();
	if (deletedActiveChannel)
	{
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
	setupState = CHANNEL_EDITOR_DELETE_LIST;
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

static void exitCallback(void *data)
{
	(void)data;
	keypadAlphaEnable = true;
	managerInitialized = false;
}

#endif
