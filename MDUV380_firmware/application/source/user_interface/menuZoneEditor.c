/*
 * On-radio zone manager for the codeplug.
 *
 * Use of this source code or binary releases for commercial purposes is
 * strictly forbidden (see license.txt).
 */
#if !defined(PLATFORM_GD77S)

#include "user_interface/uiGlobals.h"
#include "user_interface/menuSystem.h"
#include "user_interface/uiTextEdit.h"
#include "user_interface/uiUtilities.h"
#include "functions/codeplug.h"
#include "functions/sound.h"

#include <stdio.h>
#include <string.h>

#define ZONE_NAME_MAX_LENGTH 16U

typedef enum
{
	ZONE_EDITOR_LIST = 0,
	ZONE_EDITOR_ACTIONS,
	ZONE_EDITOR_CHANNELS,
	ZONE_EDITOR_NAME,
	ZONE_EDITOR_DELETE_CONFIRM
} zoneEditorState_t;

static zoneEditorState_t editorState;
static int selectedZoneNumber;
static int channelListCount;
static char selectedZoneName[ZONE_NAME_MAX_LENGTH + 1U];
static char zoneNameEdit[ZONE_NAME_MAX_LENGTH + 1U];
static bool editingNewZone;
static menuStatus_t menuZoneEditorExitCode = MENU_STATUS_SUCCESS;

static void updateScreen(bool isFirstRun);
static void handleEvent(uiEvent_t *ev);
static void drawKeyBar(const char *text);
static void buildChannelList(void);
static int channelIndexAt(int position);
static bool loadSelectedZone(CodeplugZone_t *zone);
static bool zoneContainsChannel(const CodeplugZone_t *zone, int channelIndex);
static void startZoneNameEdit(bool isNewZone);
static void finishZoneNameEdit(void);
static void toggleSelectedChannel(void);
static void deleteSelectedZone(void);
static void refreshCurrentZone(void);
static void showError(const char *message);
static void exitCallback(void *data);

menuStatus_t menuZoneEditor(uiEvent_t *ev, bool isFirstRun)
{
	if (isFirstRun)
	{
		editorState = ZONE_EDITOR_LIST;
		selectedZoneNumber = -1;
		channelListCount = 0;
		editingNewZone = false;
		menuDataGlobal.currentItemIndex = 0;
		codeplugZonesInitCache();
		menuSystemRegisterExitCallback(exitCallback, NULL);
		updateScreen(true);
		return (MENU_STATUS_LIST_TYPE | MENU_STATUS_SUCCESS);
	}

	menuZoneEditorExitCode = MENU_STATUS_SUCCESS;
	if (ev->hasEvent)
	{
		handleEvent(ev);
	}
	return menuZoneEditorExitCode;
}

static void updateScreen(bool isFirstRun)
{
	(void)isFirstRun;
	displayClearBuf();

	if (editorState == ZONE_EDITOR_NAME)
	{
		menuDataGlobal.numItems = 0;
		uiTextEditDraw("Zone name", editingNewZone ? "Enter a name" : "Rename zone");
		return;
	}

	if (editorState == ZONE_EDITOR_LIST)
	{
		int zoneCount = codeplugZonesGetCount() - 1; // Do not manage virtual All Channels.
		menuDataGlobal.numItems = zoneCount + 1; // Add Zone plus the real zones.
		if (menuDataGlobal.currentItemIndex >= menuDataGlobal.numItems)
		{
			menuDataGlobal.currentItemIndex = menuDataGlobal.numItems - 1;
		}
		menuDisplayTitle("Zone Setup");

		for (int i = MENU_START_ITERATION_VALUE; i < MENU_END_ITERATION_VALUE; i++)
		{
			int item = menuGetMenuOffset(menuDataGlobal.numItems, i);
			if (item == MENU_OFFSET_BEFORE_FIRST_ENTRY)
			{
				continue;
			}
			if (item == MENU_OFFSET_AFTER_LAST_ENTRY)
			{
				break;
			}

			if (item == 0)
			{
				menuDisplayEntry(i, item, "Add Zone", 0, THEME_ITEM_FG_MENU_ITEM, THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
			}
			else
			{
				CodeplugZone_t zone;
				char name[ZONE_NAME_MAX_LENGTH + 1U];
				if (codeplugZoneGetDataForNumber(item - 1, &zone))
				{
					codeplugUtilConvertBufToString(zone.name, name, sizeof(zone.name));
					menuDisplayEntry(i, item, name, 0, THEME_ITEM_FG_MENU_ITEM, THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
				}
			}
		}

		drawKeyBar("GREEN SELECT  RED BACK");
	}
	else if (editorState == ZONE_EDITOR_ACTIONS)
	{
		static const char * const actions[] = { "Rename", "Channels", "Delete zone" };
		menuDataGlobal.numItems = (sizeof(actions) / sizeof(actions[0]));
		menuDisplayTitle(selectedZoneName);

		for (int i = MENU_START_ITERATION_VALUE; i < MENU_END_ITERATION_VALUE; i++)
		{
			int item = menuGetMenuOffset(menuDataGlobal.numItems, i);
			if ((item == MENU_OFFSET_BEFORE_FIRST_ENTRY) || (item == MENU_OFFSET_AFTER_LAST_ENTRY))
			{
				continue;
			}
			menuDisplayEntry(i, item, actions[item], 0, THEME_ITEM_FG_MENU_ITEM, THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
		}

		drawKeyBar("GREEN SELECT  RED BACK");
	}
	else if (editorState == ZONE_EDITOR_CHANNELS)
	{
		CodeplugZone_t zone;
		menuDataGlobal.numItems = channelListCount;
		menuDisplayTitle(selectedZoneName);

		if ((channelListCount == 0) || (loadSelectedZone(&zone) == false))
		{
			displayPrintCentered(56, "No channels in codeplug", FONT_SIZE_1);
		}
		else
		{
			for (int i = MENU_START_ITERATION_VALUE; i < MENU_END_ITERATION_VALUE; i++)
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
				snprintf(line, sizeof(line), "%c%03u %-12.12s",
						(zoneContainsChannel(&zone, channelIndex) ? '*' : ' '),
						(unsigned)channelIndex, name);
				menuDisplayEntry(i, item, line, 0, THEME_ITEM_FG_MENU_ITEM, THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
			}
		}

		drawKeyBar("GREEN ADD/REMOVE  RED BACK");
	}
	else
	{
		menuDataGlobal.numItems = 0;
		menuDisplayTitle("Delete zone");
		displayPrintCentered(29, selectedZoneName, FONT_SIZE_2);
		displayPrintCentered(56, "Delete this zone?", FONT_SIZE_1);
		drawKeyBar("GREEN DELETE  RED CANCEL");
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

	if (editorState == ZONE_EDITOR_NAME)
	{
		textEditResult_t result = uiTextEditHandleEvent(ev);
		if (result == TEXT_EDIT_CHANGED)
		{
			uiTextEditDraw("Zone name", editingNewZone ? "Enter a name" : "Rename zone");
		}
		else if (result == TEXT_EDIT_DONE)
		{
			finishZoneNameEdit();
		}
		else if (result == TEXT_EDIT_CANCEL)
		{
			keypadAlphaEnable = true;
			editorState = (editingNewZone ? ZONE_EDITOR_LIST : ZONE_EDITOR_ACTIONS);
			menuDataGlobal.currentItemIndex = 0;
			updateScreen(false);
		}
		return;
	}

	if ((ev->events & KEY_EVENT) == 0)
	{
		return;
	}

	int itemCount = menuDataGlobal.numItems;
	if (KEYCHECK_PRESS(ev->keys, KEY_DOWN))
	{
		if (itemCount > 0)
		{
			menuSystemMenuIncrement(&menuDataGlobal.currentItemIndex, itemCount);
			updateScreen(false);
		}
	}
	else if (KEYCHECK_PRESS(ev->keys, KEY_UP))
	{
		if (itemCount > 0)
		{
			menuSystemMenuDecrement(&menuDataGlobal.currentItemIndex, itemCount);
			updateScreen(false);
		}
	}
	else if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
	{
		switch (editorState)
		{
			case ZONE_EDITOR_LIST:
				if (menuDataGlobal.currentItemIndex == 0)
				{
					startZoneNameEdit(true);
				}
				else
				{
					selectedZoneNumber = menuDataGlobal.currentItemIndex - 1;
					if (loadSelectedZone(NULL))
					{
						editorState = ZONE_EDITOR_ACTIONS;
						menuDataGlobal.currentItemIndex = 1; // Open on Channels.
						updateScreen(false);
					}
					else
					{
						showError("Could not read zone");
						updateScreen(false);
					}
				}
				break;

			case ZONE_EDITOR_ACTIONS:
				if (menuDataGlobal.currentItemIndex == 0)
				{
					startZoneNameEdit(false);
				}
				else if (menuDataGlobal.currentItemIndex == 1)
				{
					buildChannelList();
					editorState = ZONE_EDITOR_CHANNELS;
					menuDataGlobal.currentItemIndex = 0;
					updateScreen(false);
				}
				else
				{
					editorState = ZONE_EDITOR_DELETE_CONFIRM;
					updateScreen(false);
				}
				break;

			case ZONE_EDITOR_CHANNELS:
				toggleSelectedChannel();
				break;

			case ZONE_EDITOR_DELETE_CONFIRM:
				deleteSelectedZone();
				break;

			case ZONE_EDITOR_NAME:
				break;
		}
	}
	else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
	{
		switch (editorState)
		{
			case ZONE_EDITOR_LIST:
				menuSystemPopPreviousMenu();
				break;

			case ZONE_EDITOR_ACTIONS:
				editorState = ZONE_EDITOR_LIST;
				menuDataGlobal.currentItemIndex = selectedZoneNumber + 1;
				updateScreen(false);
				break;

			case ZONE_EDITOR_CHANNELS:
				editorState = ZONE_EDITOR_ACTIONS;
				menuDataGlobal.currentItemIndex = 1;
				updateScreen(false);
				break;

			case ZONE_EDITOR_DELETE_CONFIRM:
				editorState = ZONE_EDITOR_ACTIONS;
				menuDataGlobal.currentItemIndex = 2;
				updateScreen(false);
				break;

			case ZONE_EDITOR_NAME:
				break;
		}
	}
}

static void buildChannelList(void)
{
	channelListCount = 0;
	codeplugAllChannelsInitCache();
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

static bool loadSelectedZone(CodeplugZone_t *zone)
{
	CodeplugZone_t localZone;
	CodeplugZone_t *zoneData = ((zone != NULL) ? zone : &localZone);

	if ((selectedZoneNumber < 0) || (codeplugZoneGetDataForNumber(selectedZoneNumber, zoneData) == false))
	{
		return false;
	}

	codeplugUtilConvertBufToString(zoneData->name, selectedZoneName, sizeof(zoneData->name));
	return true;
}

static bool zoneContainsChannel(const CodeplugZone_t *zone, int channelIndex)
{
	for (int i = 0; i < zone->NOT_IN_CODEPLUGDATA_numChannelsInZone; i++)
	{
		if (zone->channels[i] == channelIndex)
		{
			return true;
		}
	}
	return false;
}

static void startZoneNameEdit(bool isNewZone)
{
	if (settingsIsOptionBitSet(BIT_CHANNELS_ARE_READ_ONLY))
	{
		showError("Codeplug is read-only");
		return;
	}
	if (isNewZone && ((codeplugZonesGetCount() - 1) >= CODEPLUG_ZONES_MAX))
	{
		showError("Maximum zones reached");
		return;
	}

	editingNewZone = isNewZone;
	if (isNewZone)
	{
		zoneNameEdit[0] = 0;
	}
	else
	{
		if (loadSelectedZone(NULL) == false)
		{
			showError("Could not read zone");
			return;
		}
		snprintf(zoneNameEdit, sizeof(zoneNameEdit), "%s", selectedZoneName);
	}

	editorState = ZONE_EDITOR_NAME;
	menuDataGlobal.numItems = 0;
	uiTextEditStart(zoneNameEdit, ZONE_NAME_MAX_LENGTH, false);
	uiTextEditDraw("Zone name", isNewZone ? "Enter a name" : "Rename zone");
}

static void finishZoneNameEdit(void)
{
	keypadAlphaEnable = true;
	if (zoneNameEdit[0] == 0)
	{
		showError("Zone name cannot be empty");
		editorState = ZONE_EDITOR_NAME;
		uiTextEditStart(zoneNameEdit, ZONE_NAME_MAX_LENGTH, false);
		uiTextEditDraw("Zone name", editingNewZone ? "Enter a name" : "Rename zone");
		return;
	}

	if (editingNewZone)
	{
		int newZoneNumber = -1;
		if (codeplugZoneCreate(zoneNameEdit, &newZoneNumber) == false)
		{
			showError("Could not create zone");
			editorState = ZONE_EDITOR_NAME;
			uiTextEditStart(zoneNameEdit, ZONE_NAME_MAX_LENGTH, false);
			uiTextEditDraw("Zone name", "Enter a name");
			return;
		}

		selectedZoneNumber = newZoneNumber;
		editorState = ZONE_EDITOR_ACTIONS;
		menuDataGlobal.currentItemIndex = 1;
	}
	else
	{
		if (codeplugZoneSetName(selectedZoneNumber, zoneNameEdit) == false)
		{
			showError("Could not rename zone");
			editorState = ZONE_EDITOR_NAME;
			uiTextEditStart(zoneNameEdit, ZONE_NAME_MAX_LENGTH, false);
			uiTextEditDraw("Zone name", "Rename zone");
			return;
		}
		snprintf(selectedZoneName, sizeof(selectedZoneName), "%s", zoneNameEdit);
		editorState = ZONE_EDITOR_ACTIONS;
		menuDataGlobal.currentItemIndex = 0;
	}

	soundSetMelody(MELODY_ACK_BEEP);
	refreshCurrentZone();
	updateScreen(false);
}

static void toggleSelectedChannel(void)
{
	if ((menuDataGlobal.currentItemIndex < 0) || (menuDataGlobal.currentItemIndex >= channelListCount))
	{
		showError("Select a channel first");
		return;
	}

	CodeplugZone_t zone;
	int channelIndex = channelIndexAt(menuDataGlobal.currentItemIndex);
	if (channelIndex < 0)
	{
		showError("Select a channel first");
		return;
	}
	if (loadSelectedZone(&zone) == false)
	{
		showError("Could not read zone");
		return;
	}

	bool isMember = zoneContainsChannel(&zone, channelIndex);
	if ((!isMember) && (zone.NOT_IN_CODEPLUGDATA_numChannelsInZone >= codeplugChannelsPerZone))
	{
		showError("Zone is full");
		return;
	}

	bool updated = (isMember ?
			codeplugZoneRemoveChannelFromZoneAndSave(channelIndex, &zone) :
			codeplugZoneAddChannelToZoneAndSave(channelIndex, &zone));
	if (updated == false)
	{
		showError(settingsIsOptionBitSet(BIT_CHANNELS_ARE_READ_ONLY) ?
				"Codeplug is read-only" : "Could not update zone");
		return;
	}

	soundSetMelody(MELODY_ACK_BEEP);
	refreshCurrentZone();
	updateScreen(false);
}

static void deleteSelectedZone(void)
{
	if (codeplugZoneDelete(selectedZoneNumber) == false)
	{
		showError(settingsIsOptionBitSet(BIT_CHANNELS_ARE_READ_ONLY) ?
				"Codeplug is read-only" : "Could not delete zone");
		return;
	}

	soundSetMelody(MELODY_ACK_BEEP);
	refreshCurrentZone();
	editorState = ZONE_EDITOR_LIST;
	menuDataGlobal.numItems = codeplugZonesGetCount();
	menuDataGlobal.currentItemIndex = SAFE_MIN((selectedZoneNumber + 1), (menuDataGlobal.numItems - 1));
	updateScreen(false);
}

static void refreshCurrentZone(void)
{
	uiChannelInitializeCurrentZone();
	uiChannelModeColdStart();
}

static void showError(const char *message)
{
	soundSetMelody(MELODY_ERROR_BEEP);
	uiNotificationShowKind(UI_ALERT_ERROR, NOTIFICATION_TYPE_MESSAGE, NOTIFICATION_ID_MESSAGE,
			2500U, message, true);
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

static void exitCallback(void *data)
{
	(void)data;
	if (uiTextEditIsActive())
	{
		uiTextEditStop();
	}
	keypadAlphaEnable = true;
}

#endif
