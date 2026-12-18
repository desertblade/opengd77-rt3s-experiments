/*
 * On-radio editor for the codeplug callsign and user's DMR ID.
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
#include "functions/trx.h"
#include "io/keyboard.h"

#include <stdlib.h>
#include <string.h>

#define IDENTITY_CALLSIGN_MAX 8U
#define IDENTITY_DMR_ID_MAX   8U

typedef enum
{
	IDENTITY_EDIT_NONE = 0,
	IDENTITY_EDIT_CALLSIGN,
	IDENTITY_EDIT_DMR_ID,
	IDENTITY_CONFIRM_DMR_ID,
	IDENTITY_CONFIRM_DISCARD
} identityEditMode_t;

static char callsign[IDENTITY_CALLSIGN_MAX + 1U];
static char callsignEdit[IDENTITY_CALLSIGN_MAX + 1U];
static char savedCallsign[IDENTITY_CALLSIGN_MAX + 1U];
static char dmrIdDigits[IDENTITY_DMR_ID_MAX + 1U];
static uint32_t pendingDmrId;
static uint32_t enteredDmrId;
static bool nameChanged;
static bool idChanged;
static identityEditMode_t editMode;
static menuStatus_t menuIdentityExitCode = MENU_STATUS_SUCCESS;

static void updateScreen(bool isFirstRun);
static void handleEvent(uiEvent_t *ev);
static void handleDmrIdEntry(uiEvent_t *ev);
static void updateEditScreen(void);
static void drawKeyBar(const char *text);
static void saveIdentity(void);
static void startCallsignEdit(void);
static void startDmrIdEdit(void);
static void exitCallback(void *data);

menuStatus_t menuIdentityEditor(uiEvent_t *ev, bool isFirstRun)
{
	if (isFirstRun)
	{
		char storedCallsign[IDENTITY_CALLSIGN_MAX + 1U];

		menuDataGlobal.numItems = 3;
		menuDataGlobal.currentItemIndex = 0;
		editMode = IDENTITY_EDIT_NONE;
		dmrIdDigits[0] = 0;

		codeplugGetRadioName(storedCallsign);
		storedCallsign[IDENTITY_CALLSIGN_MAX] = 0;
		memcpy(callsign, storedCallsign, sizeof(callsign));
		callsign[IDENTITY_CALLSIGN_MAX] = 0;
		memcpy(savedCallsign, callsign, sizeof(savedCallsign));
		pendingDmrId = uiDataGlobal.userDMRId;
		nameChanged = false;
		idChanged = false;

		menuSystemRegisterExitCallback(exitCallback, NULL);
		updateScreen(true);
		return (MENU_STATUS_LIST_TYPE | MENU_STATUS_SUCCESS);
	}

	menuIdentityExitCode = MENU_STATUS_SUCCESS;
	if (ev->hasEvent)
	{
		handleEvent(ev);
	}
	return menuIdentityExitCode;
}

static void updateScreen(bool isFirstRun)
{
	const char *labels[] = { "Radio name", "DMR ID", "Save changes" };
	char values[3][SCREEN_LINE_BUFFER_SIZE];
	char line[SCREEN_LINE_BUFFER_SIZE];

	menuDataGlobal.numItems = 3;
	snprintf(values[0], sizeof(values[0]), "%s", (callsign[0] ? callsign : "NOT SET"));
	snprintf(values[1], sizeof(values[1]), "%lu", (unsigned long)pendingDmrId);
	values[2][0] = 0;

	displayClearBuf();
	menuDisplayTitle("Identity");

	for (int i = MENU_START_ITERATION_VALUE; i <= MENU_END_ITERATION_VALUE; i++)
	{
		int item = menuGetMenuOffset(menuDataGlobal.numItems, i);
		if ((item == MENU_OFFSET_BEFORE_FIRST_ENTRY) || (item == MENU_OFFSET_AFTER_LAST_ENTRY))
		{
			continue;
		}

		if (item == 2)
		{
			menuDisplayEntry(i, item, labels[item], 0, THEME_ITEM_FG_MENU_ITEM, THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
		}
		else
		{
			snprintf(line, sizeof(line), "%-10s%s", labels[item], values[item]);
			menuDisplayEntry(i, item, line, 10, THEME_ITEM_FG_MENU_ITEM, THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
		}
	}

	drawKeyBar("GREEN EDIT  RED BACK");

	if (!isFirstRun)
	{
		voicePromptsInit();
		voicePromptsAppendString(labels[menuDataGlobal.currentItemIndex]);
		voicePromptsAppendString(values[menuDataGlobal.currentItemIndex]);
		promptsPlayNotAfterTx();
	}

	displayThemeResetToDefault();
	displayRender();
}

static void handleEvent(uiEvent_t *ev)
{
	if ((ev->events & FUNCTION_EVENT) && (ev->function == FUNC_REDRAW))
	{
		if (editMode == IDENTITY_EDIT_NONE)
		{
			updateScreen(false);
		}
		else
		{
			updateEditScreen();
		}
		return;
	}

	if (editMode == IDENTITY_EDIT_CALLSIGN)
	{
		textEditResult_t result = uiTextEditHandleEvent(ev);
		if (result == TEXT_EDIT_CHANGED)
		{
			uiTextEditDraw("Radio name", "APRS uses first 6");
		}
		else if (result == TEXT_EDIT_DONE)
		{
			editMode = IDENTITY_EDIT_NONE;
			nameChanged = (strcmp(savedCallsign, callsignEdit) != 0);
			memcpy(callsign, callsignEdit, sizeof(callsign));
			updateScreen(false);
		}
		else if (result == TEXT_EDIT_CANCEL)
		{
			editMode = IDENTITY_EDIT_NONE;
			updateScreen(false);
		}
		return;
	}

	if (editMode == IDENTITY_EDIT_DMR_ID)
	{
		handleDmrIdEntry(ev);
		return;
	}
	if (editMode == IDENTITY_CONFIRM_DMR_ID)
	{
		if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
		{
			pendingDmrId = enteredDmrId;
			idChanged = (pendingDmrId != uiDataGlobal.userDMRId);
			editMode = IDENTITY_EDIT_NONE;
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			editMode = IDENTITY_EDIT_NONE;
			updateScreen(false);
		}
		return;
	}
	if (editMode == IDENTITY_CONFIRM_DISCARD)
	{
		if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
		{
			menuSystemPopPreviousMenu();
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			editMode = IDENTITY_EDIT_NONE;
			updateScreen(false);
		}
		return;
	}
	if (ev->events & KEY_EVENT)
	{
		if (KEYCHECK_PRESS(ev->keys, KEY_DOWN))
		{
			menuSystemMenuIncrement(&menuDataGlobal.currentItemIndex, menuDataGlobal.numItems);
			updateScreen(false);
		}
		else if (KEYCHECK_PRESS(ev->keys, KEY_UP))
		{
			menuSystemMenuDecrement(&menuDataGlobal.currentItemIndex, menuDataGlobal.numItems);
			updateScreen(false);
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
		{
			if (menuDataGlobal.currentItemIndex == 0)
			{
				startCallsignEdit();
			}
			else if (menuDataGlobal.currentItemIndex == 1)
			{
				startDmrIdEdit();
			}
			else
			{
				saveIdentity();
			}
		}
		else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
		{
			if (nameChanged || idChanged)
			{
				editMode = IDENTITY_CONFIRM_DISCARD;
				updateEditScreen();
			}
			else
			{
				menuSystemPopPreviousMenu();
			}
		}
	}
}

static void startCallsignEdit(void)
{
	memcpy(callsignEdit, callsign, sizeof(callsignEdit));
	editMode = IDENTITY_EDIT_CALLSIGN;
	uiTextEditStartRadioName(callsignEdit, IDENTITY_CALLSIGN_MAX);
	uiTextEditDraw("Radio name", "APRS uses first 6");
}

static void startDmrIdEdit(void)
{
	dmrIdDigits[0] = 0;
	keypadAlphaEnable = false;
	editMode = IDENTITY_EDIT_DMR_ID;
	updateEditScreen();
}

static void handleDmrIdEntry(uiEvent_t *ev)
{
	size_t len = strlen(dmrIdDigits);

	if (KEYCHECK_SHORTUP_NUMBER(ev->keys) && (len < IDENTITY_DMR_ID_MAX))
	{
		dmrIdDigits[len] = (char)ev->keys.key;
		dmrIdDigits[len + 1U] = 0;
		updateEditScreen();
	}
	else if (KEYCHECK_SHORTUP(ev->keys, KEY_HASH))
	{
		if (len > 0U)
		{
			dmrIdDigits[len - 1U] = 0;
		}
		updateEditScreen();
	}
	else if (KEYCHECK_SHORTUP(ev->keys, KEY_STAR))
	{
		dmrIdDigits[0] = 0;
		updateEditScreen();
	}
	else if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
	{
		unsigned long id = strtoul(dmrIdDigits, NULL, 10);
		if ((len > 0U) && (id >= MIN_TG_OR_PC_VALUE) && (id <= MAX_TG_OR_PC_VALUE))
		{
			enteredDmrId = (uint32_t)id;
			editMode = IDENTITY_CONFIRM_DMR_ID;
			keypadAlphaEnable = true;
			updateEditScreen();
		}
		else
		{
			soundSetMelody(MELODY_ERROR_BEEP);
		}
	}
	else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
	{
		editMode = IDENTITY_EDIT_NONE;
		keypadAlphaEnable = true;
		updateScreen(false);
	}
}

static void updateEditScreen(void)
{
	char value[SCREEN_LINE_BUFFER_SIZE];
	displayClearBuf();
	menuDataGlobal.numItems = 0;

	if (editMode == IDENTITY_EDIT_DMR_ID)
	{
		menuDisplayTitle("Set DMR ID");
		snprintf(value, sizeof(value), "%s", (dmrIdDigits[0] ? dmrIdDigits : "--"));
		displayPrintCentered(29, "Enter new ID", FONT_SIZE_1);
		displayPrintCentered(50, value, FONT_SIZE_3);
		snprintf(value, sizeof(value), "Current: %lu", (unsigned long)uiDataGlobal.userDMRId);
		displayPrintCentered(88, value, FONT_SIZE_1);
		drawKeyBar("DIGITS  # DEL  * CLEAR  RED BACK");
	}
	else if (editMode == IDENTITY_CONFIRM_DISCARD)
	{
		menuDisplayTitle("Discard changes");
		displayPrintCentered(50, "Discard changes?", FONT_SIZE_2);
		drawKeyBar("GREEN DISCARD  RED BACK");
	}
	else
	{
		menuDisplayTitle("Confirm DMR ID");
		displayPrintCentered(31, "CHANGE RADIO ID?", FONT_SIZE_1_BOLD);
		snprintf(value, sizeof(value), "%lu", (unsigned long)enteredDmrId);
		displayPrintCentered(52, value, FONT_SIZE_3);
		displayPrintCentered(84, "Affects DMR transmit", FONT_SIZE_1);
		drawKeyBar("GREEN CONFIRM  RED CANCEL");
	}

	menuDataGlobal.numItems = 2;
	displayThemeResetToDefault();
	displayRender();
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

static void saveIdentity(void)
{
	if ((nameChanged == false) && (idChanged == false))
	{
		menuSystemPopPreviousMenu();
		return;
	}
	if (codeplugSetIdentity(nameChanged ? callsign : NULL, idChanged ? &pendingDmrId : NULL) == false)
	{
		soundSetMelody(MELODY_ERROR_BEEP);
		return;
	}
	if (idChanged)
	{
		uint32_t oldId = uiDataGlobal.userDMRId;
		uiDataGlobal.userDMRId = pendingDmrId;
		if ((uiDataGlobal.manualOverrideDMRId == 0U) && (trxDMRID == oldId))
		{
			trxDMRID = pendingDmrId;
		}
	}
	nameChanged = false;
	idChanged = false;
	memcpy(savedCallsign, callsign, sizeof(savedCallsign));
	soundSetMelody(MELODY_ACK_BEEP);
	menuSystemPopPreviousMenu();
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
