/*
 * Copyright (C) 2026 OpenGD77 RT3S Experiments
 *
 * On-radio channel and zone setup. This screen keeps the new/edit forms in one
 * menu entry, uses the standard themed list renderer, and writes only after an
 * explicit save (zone membership is saved as each channel is toggled).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "user_interface/uiGlobals.h"
#include "user_interface/menuSystem.h"
#include "user_interface/uiUtilities.h"
#include "user_interface/uiLocalisation.h"
#include "functions/aprsText.h"
#include "functions/codeplug.h"
#include "functions/settings.h"
#include "functions/sound.h"
#include "functions/trx.h"

#define CZ_STATE_MAGIC  0x435A5331U
#define CZ_DELETE_MAGIC 0x44454C31U
#define CZ_NAME_MAX     16
#define CZ_FREQ_DIGITS  8
#define CZ_PIN_MAX      6
#define CZ_ROW_LEN      32
#define CZ_ROW_CHARS    19

enum
{
	CZ_MODE_LIST = 0,
	CZ_MODE_CHANNEL,
	CZ_MODE_ZONE_NAME,
	CZ_MODE_ZONE_PICK,
	CZ_MODE_ZONE_MENU,
	CZ_MODE_ZONE_CHANNELS,
	CZ_MODE_PIN,
	CZ_MODE_PIN_NEW,
	CZ_MODE_PIN_AGAIN,
	CZ_MODE_CHANNEL_CONFIRM,
	CZ_MODE_ZONE_CONFIRM,
	CZ_MODE_IDENTITY,
	CZ_MODE_IDENTITY_ID,
	CZ_MODE_IDENTITY_CALLSIGN
};

enum
{
	CZ_LIST_CHANNEL = 0,
	CZ_LIST_ZONE,
	CZ_LIST_ZONE_EDIT,
	CZ_LIST_PASSWORD,
	CZ_LIST_IDENTITY,
	CZ_LIST_COUNT
};

enum
{
	CZF_NAME = 0,
	CZF_RX,
	CZF_TX,
	CZF_RX_TONE,
	CZF_TX_TONE,
	CZF_BANDWIDTH,
	CZF_ZONE,
	CZF_SAVE,
	CZF_COUNT
};

enum
{
	CZM_RENAME = 0,
	CZM_CHANNELS,
	CZM_DELETE,
	CZM_COUNT
};

enum
{
	CZI_CALLSIGN = 0,
	CZI_DMRID,
	CZI_SAVE,
	CZI_COUNT
};

typedef struct
{
	uint32_t valid;
	uint32_t deleteRequest;
	int32_t pinTyped;
	int32_t pinFirst;
	int16_t deleteChannel;
	int16_t zoneEdit;
	int16_t newZone;
	int16_t zoneSel;
	uint8_t pinLength;
	uint8_t pinFirstLength;
	uint8_t pinNext;
	uint8_t mode;
	uint8_t confirmYes;
	uint8_t renaming;
	uint8_t dirty;
	uint8_t wide;
	uint8_t freqLength;
	uint8_t identityIdLength;
	uint8_t identityCallsignEditing;
	uint32_t rxFreq;
	uint32_t txFreq;
	uint32_t identityDmrId;
	uint16_t rxTone;
	uint16_t txTone;
	char name[CZ_NAME_MAX + 1];
	char freqDigits[CZ_FREQ_DIGITS];
	char identityCallsign[9];
	char identityCallsignBackup[9];
	char identityIdDigits[9];
} czState_t;

static __attribute__((section(".ccmram"))) czState_t cz;
static menuStatus_t czExitCode = MENU_STATUS_SUCCESS;

static void czDraw(char preview);
static void czExitCallback(void *data);
static menuStatus_t czHandleEvent(uiEvent_t *ev);

static void czEnsureInit(void)
{
	if (cz.valid != CZ_STATE_MAGIC)
	{
		memset(&cz, 0, sizeof(cz));
		cz.newZone = -1;
		cz.valid = CZ_STATE_MAGIC;
	}
}

static void czSetMode(uint8_t mode)
{
	cz.mode = mode;
	cz.freqLength = 0;
	keypadAlphaEnable = (((mode == CZ_MODE_CHANNEL) && (menuDataGlobal.currentItemIndex == CZF_NAME)) ||
			(mode == CZ_MODE_ZONE_NAME) || ((mode == CZ_MODE_IDENTITY_CALLSIGN) && (cz.identityCallsignEditing != 0)));
}

static void czNotify(const char *message, bool error)
{
	uiNotificationShowKind(error ? UI_ALERT_WARNING : UI_ALERT_INFO, NOTIFICATION_TYPE_MESSAGE,
			NOTIFICATION_ID_MESSAGE, 1800U, message, false);
}

static int czZoneCount(void)
{
	return codeplugZonesGetCount(); // real zones, then All Channels
}

static int czRealZoneCount(void)
{
	int count = czZoneCount() - 1;
	return ((count > 0) ? count : 0);
}

static void czZoneName(int zoneNum, char *out)
{
	CodeplugZone_t zone;
	if (codeplugZoneGetDataForNumber(zoneNum, &zone))
	{
		codeplugUtilConvertBufToString(zone.name, out, 16);
	}
	else
	{
		out[0] = 0;
	}
}

static int czRowItem(int count, int row)
{
	int rows = (MENU_END_ITERATION_VALUE - MENU_START_ITERATION_VALUE) + 1;
	int selected = menuDataGlobal.currentItemIndex;
	int top = ((selected < rows) ? 0 : (selected - rows + 1));
	int item = top + row - MENU_START_ITERATION_VALUE;

	if (item < 0)
	{
		return MENU_OFFSET_BEFORE_FIRST_ENTRY;
	}
	if (item >= count)
	{
		return MENU_OFFSET_AFTER_LAST_ENTRY;
	}
	return item;
}

static void czDrawEntries(int count, const char *title, const char * const *labels, const char *value)
{
	displayClearBuf();
	menuDisplayTitle(title);

	for (int row = MENU_START_ITERATION_VALUE; row <= MENU_END_ITERATION_VALUE; row++)
	{
		int item = czRowItem(count, row);
		if (item == MENU_OFFSET_BEFORE_FIRST_ENTRY)
		{
			continue;
		}
		if (item == MENU_OFFSET_AFTER_LAST_ENTRY)
		{
			break;
		}

		char text[CZ_ROW_LEN];
		int optionStart = -1;
		if ((value != NULL) && (item == CZ_LIST_PASSWORD))
		{
			snprintf(text, sizeof(text), "%s  %s", labels[item], value);
			optionStart = (int)strlen(labels[item]) + 2;
		}
		else
		{
			snprintf(text, sizeof(text), "%s", labels[item]);
		}

		menuDisplayEntry(row, item, text, optionStart,
				THEME_ITEM_FG_MENU_ITEM, THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
	}
	displayRender();
}

static void czDrawList(void)
{
	static const char * const labels[CZ_LIST_COUNT] =
	{
		"New channel", "New zone", "Edit zones", "Power-on PIN", "Callsign/DMRID"
	};
	czDrawEntries(CZ_LIST_COUNT, currentLanguage->radio_setup, labels,
			(codeplugGetPasswordPin(&(int32_t){0}) > 0) ? "ON" : "OFF");
}

static void czFormatFrequency(char *out, size_t size, const char *label, uint32_t frequency, bool entering)
{
	if (entering)
	{
		char d[CZ_FREQ_DIGITS];
		for (int i = 0; i < CZ_FREQ_DIGITS; i++)
		{
			d[i] = ((i < cz.freqLength) ? cz.freqDigits[i] : '_');
		}
		snprintf(out, size, "%s%c%c%c.%c%c%c%c%c", label,
				d[0], d[1], d[2], d[3], d[4], d[5], d[6], d[7]);
	}
	else if (frequency == 0)
	{
		snprintf(out, size, "%s---.-----", label);
	}
	else
	{
		snprintf(out, size, "%s%u.%05u", label,
				(unsigned)(frequency / 100000U), (unsigned)(frequency % 100000U));
	}
}

static void czFormatTone(char *out, size_t size, const char *label, uint16_t tone)
{
	CodeplugCSSTypes_t type = codeplugGetCSSType(tone);
	if (type == CSS_TYPE_CTCSS)
	{
		snprintf(out, size, "%s%u.%uHz", label, (unsigned)(tone / 10), (unsigned)(tone % 10));
	}
	else if (type & CSS_TYPE_DCS)
	{
		dcsPrintf(out, size, (char *)label, tone);
	}
	else
	{
		snprintf(out, size, "%s%s", label, currentLanguage->none);
	}
}

static void czDrawChannel(char preview)
{
	char rowText[CZ_ROW_LEN];
	char zoneName[CZ_NAME_MAX + 1];
	char previewText[CZ_NAME_MAX + 2];
	static const char * const labels[CZF_COUNT] = { "Name:", "RX:", "TX:", "RX tone:", "TX tone:", "BW:", "Zone:", "* SAVE *" };

	displayClearBuf();
	menuDisplayTitle("NEW FM CHANNEL");

	for (int row = MENU_START_ITERATION_VALUE; row <= MENU_END_ITERATION_VALUE; row++)
	{
		int item = czRowItem(CZF_COUNT, row);
		if (item == MENU_OFFSET_BEFORE_FIRST_ENTRY)
		{
			continue;
		}
		if (item == MENU_OFFSET_AFTER_LAST_ENTRY)
		{
			break;
		}

		const char *label = labels[item];
		switch (item)
		{
			case CZF_NAME:
				snprintf(previewText, sizeof(previewText), "%s%c", cz.name, preview);
				snprintf(rowText, sizeof(rowText), "%s%s%s", label, previewText,
						((item == menuDataGlobal.currentItemIndex) && (preview == 0) && (strlen(cz.name) < CZ_NAME_MAX)) ? "_" : "");
				break;
			case CZF_RX:
				czFormatFrequency(rowText, sizeof(rowText), label, cz.rxFreq,
						(cz.freqLength > 0) && (menuDataGlobal.currentItemIndex == item));
				break;
			case CZF_TX:
				czFormatFrequency(rowText, sizeof(rowText), label, cz.txFreq,
						(cz.freqLength > 0) && (menuDataGlobal.currentItemIndex == item));
				break;
			case CZF_RX_TONE:
				czFormatTone(rowText, sizeof(rowText), label, cz.rxTone);
				break;
			case CZF_TX_TONE:
				czFormatTone(rowText, sizeof(rowText), label, cz.txTone);
				break;
			case CZF_BANDWIDTH:
				snprintf(rowText, sizeof(rowText), "%s%s", label, (cz.wide ? "25 kHz" : "12.5 kHz"));
				break;
			case CZF_ZONE:
				czZoneName(cz.zoneSel, zoneName);
				snprintf(rowText, sizeof(rowText), "%s%s", label, zoneName);
				break;
			default:
				snprintf(rowText, sizeof(rowText), "%s", label);
				break;
		}

		menuDisplayEntry(row, item, rowText,
				(item == CZF_SAVE) ? -1 : (int32_t)strlen(label),
				THEME_ITEM_FG_MENU_ITEM, THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
	}
	displayRender();
}

static void czDrawZoneName(char preview)
{
	char text[CZ_NAME_MAX + 3];
	const char *title = (cz.renaming ? "RENAME ZONE" : "NEW ZONE");

	snprintf(text, sizeof(text), "%s%c%s", cz.name, preview,
			((preview == 0) && (strlen(cz.name) < CZ_NAME_MAX)) ? "_" : "");
	displayClearBuf();
	menuDisplayTitle(title);
	displayPrintAt(4, 26, "Zone name", FONT_SIZE_3);
	displayPrintAt(4, 48, text, FONT_SIZE_3);
	displayPrintAt(4, 80, "GREEN save", FONT_SIZE_1);
	displayPrintAt(4, 96, "RED erase / back", FONT_SIZE_1);
	displayRender();
}

static void czDrawZonePick(void)
{
	int realZones = czRealZoneCount();
	displayClearBuf();
	menuDisplayTitle("EDIT ZONES");
	for (int row = MENU_START_ITERATION_VALUE; row <= MENU_END_ITERATION_VALUE; row++)
	{
		int item = czRowItem(realZones, row);
		if (item == MENU_OFFSET_BEFORE_FIRST_ENTRY)
		{
			continue;
		}
		if (item == MENU_OFFSET_AFTER_LAST_ENTRY)
		{
			break;
		}
		char name[CZ_NAME_MAX + 1];
		czZoneName(item, name);
		menuDisplayEntry(row, item, name, -1, THEME_ITEM_FG_MENU_ITEM,
				THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
	}
	displayRender();
}

static void czDrawZoneMenu(void)
{
	static const char * const labels[CZM_COUNT] = { "Rename", "Channels", "Delete zone" };
	char name[CZ_NAME_MAX + 1];
	czZoneName(cz.zoneEdit, name);
	czDrawEntries(CZM_COUNT, name, labels, NULL);
}

static int czChannelCount(void)
{
	int count = 0;
	for (int channel = CODEPLUG_CHANNELS_MIN; channel <= CODEPLUG_CHANNELS_MAX; channel++)
	{
		if (codeplugAllChannelsIndexIsInUse(channel))
		{
			count++;
		}
	}
	return count;
}

static int czChannelAt(int item)
{
	for (int channel = CODEPLUG_CHANNELS_MIN; channel <= CODEPLUG_CHANNELS_MAX; channel++)
	{
		if (codeplugAllChannelsIndexIsInUse(channel))
		{
			if (item == 0)
			{
				return channel;
			}
			item--;
		}
	}
	return 0;
}

static bool czZoneHasChannel(const CodeplugZone_t *zone, int channel)
{
	for (int i = 0; i < zone->NOT_IN_CODEPLUGDATA_numChannelsInZone; i++)
	{
		if (zone->channels[i] == channel)
		{
			return true;
		}
	}
	return false;
}

static void czDrawZoneChannelsFooter(void)
{
	displayThemeApply(THEME_ITEM_BG_MENU_NAME, THEME_ITEM_COLOUR_NONE);
	displayFillRect(0, 112, DISPLAY_SIZE_X, 16, false);
	displayThemeApply(THEME_ITEM_FG_MENU_NAME, THEME_ITEM_BG);
	displayPrintAt(4, 116, "GREEN:Add/Remove", FONT_SIZE_1);
}

static void czDrawZoneChannels(void)
{
	CodeplugZone_t zone;
	CodeplugChannel_t channel;
	char title[CZ_NAME_MAX + 1];
	czZoneName(cz.zoneEdit, title);
	bool zoneReadable = codeplugZoneGetDataForNumber(cz.zoneEdit, &zone);

	displayClearBuf();
	menuDisplayTitle(title);
	if (menuDataGlobal.numItems == 0)
	{
		displayPrintCentered(58, "Create a channel first", FONT_SIZE_2);
		czDrawZoneChannelsFooter();
		displayRender();
		return;
	}
	const int visibleRows = 6;
	int top = ((menuDataGlobal.currentItemIndex < visibleRows) ? 0 : (menuDataGlobal.currentItemIndex - visibleRows + 1));
	for (int row = MENU_START_ITERATION_VALUE; row < (MENU_START_ITERATION_VALUE + visibleRows); row++)
	{
		int item = top + row - MENU_START_ITERATION_VALUE;
		if (item < 0)
		{
			continue;
		}
		if (item >= menuDataGlobal.numItems)
		{
			break;
		}

		int channelIndex = czChannelAt(item);
		char channelName[CZ_NAME_MAX + 1];
		char text[CZ_ROW_LEN];
		if (channelIndex > 0)
		{
			codeplugChannelGetDataForIndex(channelIndex, &channel);
			codeplugUtilConvertBufToString(channel.name, channelName, 16);
		}
		else
		{
			channelName[0] = 0;
		}

		bool inZone = zoneReadable && (channelIndex > 0) && czZoneHasChannel(&zone, channelIndex);
		snprintf(text, sizeof(text), "%c%03d %s", (inZone ? '*' : ' '), channelIndex, channelName);
		menuDisplayEntry(row, item, text, 0, THEME_ITEM_FG_MENU_ITEM,
				(inZone ? THEME_ITEM_FG_OPTIONS_VALUE : THEME_ITEM_FG_MENU_ITEM), THEME_ITEM_BG);
	}
	czDrawZoneChannelsFooter();
	displayRender();
}

static void czDrawPin(void)
{
	char text[CZ_PIN_MAX + 2];
	bool isNew = ((cz.mode == CZ_MODE_PIN_NEW) || (cz.mode == CZ_MODE_PIN_AGAIN));
	int i = 0;
	for (; i < cz.pinLength; i++)
	{
		text[i] = '*';
	}
	if (i < CZ_PIN_MAX)
	{
		text[i++] = '_';
	}
	text[i] = 0;

	displayClearBuf();
	menuDisplayTitle(isNew ? "POWER-ON PASSWORD" : "ENTER PASSWORD");
	displayPrintCentered(32, isNew ? ((cz.mode == CZ_MODE_PIN_NEW) ? "New password" : "Enter it again") : "Current password", FONT_SIZE_3);
	if (cz.mode == CZ_MODE_PIN_NEW)
	{
		displayPrintCentered(48, "Leave empty to disable", FONT_SIZE_1);
	}
	displayPrintCentered(64, text, FONT_SIZE_3);
	displayPrintAt(4, 96, "GREEN accept   RED erase", FONT_SIZE_1);
	displayRender();
}

static void czDrawIdentity(char preview)
{
	static const char * const labels[CZI_COUNT] = { "Callsign:", "DMR ID:", "* SAVE *" };
	char rowText[CZ_ROW_LEN];
	char callValue[11];
	char idText[12];

	snprintf(idText, sizeof(idText), "%lu", (unsigned long)cz.identityDmrId);
	displayClearBuf();
	menuDisplayTitle("CALLSIGN / ID");

	for (int row = MENU_START_ITERATION_VALUE; row <= MENU_END_ITERATION_VALUE; row++)
	{
		int item = czRowItem(CZI_COUNT, row);
		if (item == MENU_OFFSET_BEFORE_FIRST_ENTRY)
		{
			continue;
		}
		if (item == MENU_OFFSET_AFTER_LAST_ENTRY)
		{
			break;
		}

		if (item == CZI_CALLSIGN)
		{
			size_t len = strlen(cz.identityCallsign);
			memcpy(callValue, cz.identityCallsign, len);
			if (cz.identityCallsignEditing != 0)
			{
				char previewChar = ((preview != 0) ? aprsTextNormaliseChar(preview, true) : 0);
				if ((previewChar != 0) && (len < sizeof(cz.identityCallsign) - 1))
				{
					callValue[len++] = previewChar;
				}
				else if ((preview == 0) && (len < sizeof(cz.identityCallsign) - 1))
				{
					callValue[len++] = '_';
				}
			}
			else if (len == 0)
			{
				memcpy(callValue, "None", 4);
				len = 4;
			}
			callValue[len] = 0;
			snprintf(rowText, sizeof(rowText), "%s%s", labels[item], callValue);
		}
		else if (item == CZI_DMRID)
		{
			snprintf(rowText, sizeof(rowText), "%s%s", labels[item], idText);
		}
		else
		{
			snprintf(rowText, sizeof(rowText), "%s", labels[item]);
		}

		menuDisplayEntry(row, item, rowText, ((item == CZI_SAVE) ? -1 : (int32_t)strlen(labels[item])),
				THEME_ITEM_FG_MENU_ITEM, THEME_ITEM_FG_OPTIONS_VALUE, THEME_ITEM_BG);
	}
	displayRender();
}

static void czDrawIdentityId(void)
{
	char value[10];
	char current[20];
	int len = cz.identityIdLength;
	memcpy(value, cz.identityIdDigits, (size_t)len);
	if (len < 8)
	{
		value[len++] = '_';
	}
	value[len] = 0;

	displayClearBuf();
	menuDisplayTitle("DMR ID");
	snprintf(current, sizeof(current), "Current: %lu", (unsigned long)cz.identityDmrId);
	displayPrintCentered(32, current, FONT_SIZE_1);
	displayPrintCentered(48, "Enter new ID", FONT_SIZE_1);
	displayPrintCentered(64, value, FONT_SIZE_3);
	displayPrintAt(4, 96, "GREEN accept   RED erase", FONT_SIZE_1);
	displayRender();
}

static void czDrawConfirm(void)
{
	char label[CZ_ROW_LEN];
	const char *title;
	if (cz.mode == CZ_MODE_CHANNEL_CONFIRM)
	{
		CodeplugChannel_t channel;
		char name[CZ_NAME_MAX + 1];
		codeplugChannelGetDataForIndex(cz.deleteChannel, &channel);
		codeplugUtilConvertBufToString(channel.name, name, 16);
		snprintf(label, sizeof(label), "Delete %s?", name);
		title = "DELETE CHANNEL";
	}
	else
	{
		char name[CZ_NAME_MAX + 1];
		czZoneName(cz.zoneEdit, name);
		snprintf(label, sizeof(label), "Delete %s?", name);
		title = "DELETE ZONE";
	}

	displayClearBuf();
	menuDisplayTitle(title);
	displayPrintCentered(38, label, FONT_SIZE_3);
	displayPrintCentered(68, cz.confirmYes ? "NO       >YES" : ">NO        YES", FONT_SIZE_3);
	displayPrintAt(4, 98, "Arrows choose; GREEN acts", FONT_SIZE_1);
	displayPrintAt(4, 110, "RED cancels", FONT_SIZE_1);
	displayRender();
}

static void czDraw(char preview)
{
	switch (cz.mode)
	{
		case CZ_MODE_CHANNEL: czDrawChannel(preview); break;
		case CZ_MODE_ZONE_NAME: czDrawZoneName(preview); break;
		case CZ_MODE_ZONE_PICK: czDrawZonePick(); break;
		case CZ_MODE_ZONE_MENU: czDrawZoneMenu(); break;
		case CZ_MODE_ZONE_CHANNELS: czDrawZoneChannels(); break;
		case CZ_MODE_PIN:
		case CZ_MODE_PIN_NEW:
		case CZ_MODE_PIN_AGAIN: czDrawPin(); break;
		case CZ_MODE_IDENTITY: czDrawIdentity(preview); break;
		case CZ_MODE_IDENTITY_ID: czDrawIdentityId(); break;
		case CZ_MODE_IDENTITY_CALLSIGN: czDrawIdentity(preview); break;
		case CZ_MODE_CHANNEL_CONFIRM:
		case CZ_MODE_ZONE_CONFIRM: czDrawConfirm(); break;
		default: czDrawList(); break;
	}
}

static void czRefreshChannelScreen(void)
{
	if (cz.dirty)
	{
		int zone = nonVolatileSettings.currentZone;
		if ((codeplugZoneGetDataForNumber(zone, &currentZone) == false) ||
				((zone != (codeplugZonesGetCount() - 1)) && (currentZone.NOT_IN_CODEPLUGDATA_numChannelsInZone == 0)))
		{
			zone = codeplugZonesGetCount() - 1; // an emptied zone cannot supply a valid channel number
			settingsSet(nonVolatileSettings.currentZone, (int16_t)zone);
			settingsSaveIfNeeded(true);
			codeplugZoneGetDataForNumber(zone, &currentZone);
		}
		channelScreenChannelData.rxFreq = 0;
		uiDataGlobal.displayQSOState = QSO_DISPLAY_DEFAULT_SCREEN;
		cz.dirty = 0;
	}
}

static void czExitCallback(void *data)
{
	(void)data;
	keypadAlphaEnable = false;
	czRefreshChannelScreen();
}

static void czLeave(void)
{
	keypadAlphaEnable = false;
	menuSystemPopPreviousMenu();
}

static void czFinishDelete(void)
{
	keypadAlphaEnable = false;
	czRefreshChannelScreen();
	menuSystemPopAllAndDisplayRootMenu();
}

static void czBackToList(int selected)
{
	menuDataGlobal.currentItemIndex = selected;
	menuDataGlobal.numItems = CZ_LIST_COUNT;
	czSetMode(CZ_MODE_LIST);
}

static bool czZoneNameExists(const char *name, int skip)
{
	char existing[CZ_NAME_MAX + 1];
	for (int n = 0; n < czRealZoneCount(); n++)
	{
		if (n == skip)
		{
			continue;
		}
		czZoneName(n, existing);
		if (strcmp(existing, name) == 0)
		{
			return true;
		}
	}
	return false;
}

static bool czCommitFrequency(void)
{
	if (cz.freqLength == 0)
	{
		return false;
	}

	uint32_t value = 0;
	for (int i = 0; i < cz.freqLength; i++)
	{
		value = (value * 10U) + (uint32_t)(cz.freqDigits[i] - '0');
	}
	for (int i = cz.freqLength; i < CZ_FREQ_DIGITS; i++)
	{
		value *= 10U;
	}

	if (value == 0)
	{
		czNotify("Enter a frequency", true);
		return false;
	}

	if (menuDataGlobal.currentItemIndex == CZF_RX)
	{
		cz.rxFreq = value;
	}
	else
	{
		cz.txFreq = value;
	}
	cz.freqLength = 0;
	return true;
}

static bool czSaveChannel(void)
{
	CodeplugChannel_t channel;
	CodeplugZone_t zone;
	int index;
	bool addToZone = ((cz.zoneSel >= 0) && (cz.zoneSel < czRealZoneCount()));

	if (cz.name[0] == 0)
	{
		menuDataGlobal.currentItemIndex = CZF_NAME;
		czNotify("Channel name needed", true);
		return false;
	}
	if (cz.rxFreq == 0)
	{
		menuDataGlobal.currentItemIndex = CZF_RX;
		czNotify("RX frequency needed", true);
		return false;
	}
	if (trxGetBandFromFrequency(cz.rxFreq) == FREQUENCY_OUT_OF_BAND)
	{
		menuDataGlobal.currentItemIndex = CZF_RX;
		czNotify("RX frequency out of band", true);
		return false;
	}
	if (cz.txFreq == 0)
	{
		cz.txFreq = cz.rxFreq;
	}
	if (trxGetBandFromFrequency(cz.txFreq) == FREQUENCY_OUT_OF_BAND)
	{
		menuDataGlobal.currentItemIndex = CZF_TX;
		czNotify("TX frequency out of band", true);
		return false;
	}

	for (index = CODEPLUG_CHANNELS_MIN; index <= CODEPLUG_CHANNELS_MAX; index++)
	{
		if (codeplugAllChannelsIndexIsInUse(index) == false)
		{
			break;
		}
	}
	if (index > CODEPLUG_CHANNELS_MAX)
	{
		czNotify("No free channel slot", true);
		return false;
	}

	if (addToZone)
	{
		if ((codeplugZoneGetDataForNumber(cz.zoneSel, &zone) == false) || (zone.NOT_IN_CODEPLUGDATA_indexNumber < 0))
		{
			czNotify("Zone read failed", true);
			return false;
		}
		if (zone.NOT_IN_CODEPLUGDATA_numChannelsInZone >= codeplugChannelsPerZone)
		{
			menuDataGlobal.currentItemIndex = CZF_ZONE;
			czNotify("Zone is full", true);
			return false;
		}
	}

	memset(&channel, 0, sizeof(channel));
	codeplugUtilConvertStringToBuf(cz.name, channel.name, 16);
	channel.rxFreq = cz.rxFreq;
	channel.txFreq = cz.txFreq;
	channel.chMode = RADIO_MODE_ANALOG;
	channel.rxTone = cz.rxTone;
	channel.txTone = cz.txTone;
	channel.txColor = 1;
	channel.flag4 = ((cz.wide != 0) ? CODEPLUG_CHANNEL_FLAG4_BW_25K : 0);
	channel.NOT_IN_CODEPLUG_CALCULATED_DISTANCE_X10 = -1;

	if (codeplugChannelSaveDataForIndex(index, &channel) == false)
	{
		czNotify("Channel write failed", true);
		return false;
	}

	codeplugAllChannelsIndexSetUsed(index);
	cz.dirty = 1;
	if (addToZone && (codeplugZoneAddChannelToZoneAndSave(index, &zone) == false))
	{
		// The channel is already safely in All Channels. Leave the form so a
		// second save cannot allocate a duplicate after a zone write failure.
		czNotify("Saved in All Ch.", true);
		return true;
	}
	czNotify("Channel saved", false);
	return true;
}

static void czStartChannel(void)
{
	memset(cz.name, 0, sizeof(cz.name));
	cz.rxFreq = 0;
	cz.txFreq = 0;
	cz.rxTone = CODEPLUG_CSS_TONE_NONE;
	cz.txTone = CODEPLUG_CSS_TONE_NONE;
	cz.wide = 1;
	if ((cz.newZone >= 0) && (cz.newZone < czRealZoneCount()))
	{
		cz.zoneSel = cz.newZone;
	}
	else if ((nonVolatileSettings.currentZone >= 0) && (nonVolatileSettings.currentZone < czZoneCount()))
	{
		cz.zoneSel = nonVolatileSettings.currentZone;
	}
	else
	{
		cz.zoneSel = (int16_t)czRealZoneCount();
	}
	menuDataGlobal.currentItemIndex = CZF_NAME;
	menuDataGlobal.numItems = CZF_COUNT;
	czSetMode(CZ_MODE_CHANNEL);
}

static void czStartIdentity(void)
{
	codeplugGetRadioName(cz.identityCallsign);
	for (char *c = cz.identityCallsign; *c != 0; c++)
	{
		if ((*c >= 'a') && (*c <= 'z'))
		{
			*c = (char)(*c - ('a' - 'A'));
		}
	}
	cz.identityDmrId = codeplugGetUserDMRID();
	cz.identityCallsignEditing = 0;
	menuDataGlobal.currentItemIndex = CZI_CALLSIGN;
	menuDataGlobal.numItems = CZI_COUNT;
	czSetMode(CZ_MODE_IDENTITY);
}

static void czStartIdentityId(void)
{
	cz.identityIdDigits[0] = 0;
	cz.identityIdLength = 0;
	menuDataGlobal.currentItemIndex = CZI_DMRID;
	menuDataGlobal.numItems = CZI_COUNT;
	czSetMode(CZ_MODE_IDENTITY_ID);
}

static void czStartZoneName(bool renaming)
{
	cz.renaming = renaming;
	if (renaming)
	{
		czZoneName(cz.zoneEdit, cz.name);
	}
	else
	{
		memset(cz.name, 0, sizeof(cz.name));
	}
	menuDataGlobal.currentItemIndex = 0;
	menuDataGlobal.numItems = 1;
	czSetMode(CZ_MODE_ZONE_NAME);
}

static bool czSaveZoneName(void)
{
	if (cz.name[0] == 0)
	{
		czNotify("Zone name needed", true);
		return false;
	}
	if (czZoneNameExists(cz.name, (cz.renaming ? cz.zoneEdit : -1)))
	{
		czNotify("Zone name exists", true);
		return false;
	}

	if (cz.renaming)
	{
		if (codeplugZoneRename(cz.zoneEdit, cz.name) == false)
		{
			czNotify("Zone write failed", true);
			return false;
		}
		cz.dirty = 1;
		czNotify("Zone renamed", false);
		menuDataGlobal.currentItemIndex = CZM_RENAME;
		menuDataGlobal.numItems = CZM_COUNT;
		czSetMode(CZ_MODE_ZONE_MENU);
		return true;
	}

	int zone = codeplugZoneCreate(cz.name);
	if (zone < 0)
	{
		czNotify("No free zone slot", true);
		return false;
	}
	cz.newZone = (int16_t)zone;
	cz.dirty = 1;
	czNotify("Zone created", false);
	czBackToList(CZ_LIST_CHANNEL);
	return true;
}

static bool czSaveIdentity(void)
{
	char verifyCallsign[9];
	if ((cz.identityCallsign[0] != 0) && (aprsTextCallsignIsValid(cz.identityCallsign) == false))
	{
		menuDataGlobal.currentItemIndex = CZI_CALLSIGN;
		czNotify("Invalid callsign", true);
		return false;
	}

	if (codeplugSetRadioName(cz.identityCallsign) == false)
	{
		czNotify("Callsign write failed", true);
		return false;
	}
	codeplugSetUserDMRID(cz.identityDmrId);
	codeplugGetRadioName(verifyCallsign);
	if ((strcmp(verifyCallsign, cz.identityCallsign) != 0) || (codeplugGetUserDMRID() != cz.identityDmrId))
	{
		czNotify("Identity write failed", true);
		return false;
	}

	uiDataGlobal.userDMRId = cz.identityDmrId;
	uiDataGlobal.manualOverrideDMRId = 0;
	trxDMRID = cz.identityDmrId;
	czNotify("Identity saved", false);
	czBackToList(CZ_LIST_IDENTITY);
	return true;
}

static void czStartZonePick(int item)
{
	int count = czRealZoneCount();
	menuDataGlobal.currentItemIndex = ((item >= 0 && item < count) ? item : 0);
	menuDataGlobal.numItems = count;
	czSetMode(CZ_MODE_ZONE_PICK);
}

static void czStartZoneMenu(int item)
{
	menuDataGlobal.currentItemIndex = item;
	menuDataGlobal.numItems = CZM_COUNT;
	czSetMode(CZ_MODE_ZONE_MENU);
}

static void czRequirePinThen(uint8_t nextMode)
{
	int32_t existing = 0;
	cz.pinNext = nextMode;
	cz.pinTyped = 0;
	cz.pinLength = 0;
	cz.pinFirst = 0;
	cz.pinFirstLength = 0;
	if (codeplugGetPasswordPin(&existing) > 0)
	{
		cz.pinTyped = 0;
		cz.pinLength = 0;
		czSetMode(CZ_MODE_PIN);
	}
	else
	{
		cz.confirmYes = 0;
		czSetMode(nextMode);
	}
}

static void czPinCancel(void)
{
	if (cz.mode == CZ_MODE_PIN_AGAIN)
	{
		cz.pinTyped = 0;
		cz.pinLength = 0;
		czSetMode(CZ_MODE_PIN_NEW);
	}
	else if ((cz.mode == CZ_MODE_PIN_NEW) || (cz.pinNext == CZ_MODE_PIN_NEW))
	{
		czBackToList(CZ_LIST_PASSWORD);
	}
	else if (cz.pinNext == CZ_MODE_ZONE_CONFIRM)
	{
		czStartZoneMenu(CZM_DELETE);
	}
	else
	{
		czLeave();
	}
}

static menuStatus_t czHandlePin(uiEvent_t *ev)
{
	if (KEYCHECK_SHORTUP_NUMBER(ev->keys))
	{
		if (cz.pinLength < CZ_PIN_MAX)
		{
			cz.pinTyped = (cz.pinTyped * 10) + (ev->keys.key - '0');
			cz.pinLength++;
		}
		czDraw(0);
		return MENU_STATUS_SUCCESS;
	}
	if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
	{
		if (cz.pinLength > 0)
		{
			cz.pinLength--;
			cz.pinTyped /= 10;
		}
		else
		{
			czPinCancel();
			if (menuSystemGetCurrentMenuNumber() != MENU_CHANNEL_ZONE)
			{
				return MENU_STATUS_SUCCESS;
			}
		}
		czDraw(0);
		return MENU_STATUS_SUCCESS;
	}
	if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
	{
		if (cz.mode == CZ_MODE_PIN_NEW)
		{
			cz.pinFirst = cz.pinTyped;
			cz.pinFirstLength = cz.pinLength;
			cz.pinTyped = 0;
			cz.pinLength = 0;
			czSetMode(CZ_MODE_PIN_AGAIN);
		}
		else if (cz.mode == CZ_MODE_PIN_AGAIN)
		{
			bool matches = ((cz.pinLength == cz.pinFirstLength) && (cz.pinTyped == cz.pinFirst));
			cz.pinTyped = 0;
			cz.pinLength = 0;
			if (matches == false)
			{
				czNotify("Passwords differ", true);
				czSetMode(CZ_MODE_PIN_NEW);
				czDraw(0);
				return MENU_STATUS_ERROR;
			}
			if (codeplugSetPasswordPin(cz.pinFirst, cz.pinFirstLength) == false)
			{
				czNotify("Password write failed", true);
				czBackToList(CZ_LIST_PASSWORD);
				czDraw(0);
				return MENU_STATUS_ERROR;
			}
			czNotify((cz.pinFirstLength > 0) ? "Password saved" : "Password disabled", false);
			czBackToList(CZ_LIST_PASSWORD);
		}
		else
		{
			int32_t pin = 0;
			int length = codeplugGetPasswordPin(&pin);
			if ((length == cz.pinLength) && (pin == cz.pinTyped))
			{
				cz.pinTyped = 0;
				cz.pinLength = 0;
				cz.confirmYes = 0;
				czSetMode(cz.pinNext);
			}
			else
			{
				cz.pinTyped = 0;
				cz.pinLength = 0;
				czNotify("Wrong password", true);
				czDraw(0);
				return MENU_STATUS_ERROR;
			}
		}
		czDraw(0);
	}
	return MENU_STATUS_SUCCESS;
}

static bool czTypeName(uiEvent_t *ev)
{
	if ((ev->keys.key >= ' ') && (ev->keys.key < 127))
	{
		if (ev->keys.event & KEY_MOD_PREVIEW)
		{
			czDraw((char)ev->keys.key);
			return true;
		}
		if (ev->keys.event & KEY_MOD_PRESS)
		{
			int len = (int)strlen(cz.name);
			if (len < CZ_NAME_MAX)
			{
				cz.name[len] = (char)ev->keys.key;
				cz.name[len + 1] = 0;
			}
			czDraw(0);
			return true;
		}
	}
	return false;
}

static bool czDeleteLastNameChar(void)
{
	int len = (int)strlen(cz.name);
	if (len == 0)
	{
		return false;
	}
	cz.name[len - 1] = 0;
	return true;
}

static bool czMoveList(int count, bool down, bool up)
{
	if (count <= 0)
	{
		return false;
	}
	if (down)
	{
		menuSystemMenuIncrement(&menuDataGlobal.currentItemIndex, count);
	}
	else if (up)
	{
		menuSystemMenuDecrement(&menuDataGlobal.currentItemIndex, count);
	}
	else
	{
		return false;
	}
	czDraw(0);
	return true;
}

static menuStatus_t czHandleList(uiEvent_t *ev, bool down, bool up)
{
	if (czMoveList(CZ_LIST_COUNT, down, up))
	{
		return MENU_STATUS_LIST_TYPE;
	}
	if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
	{
		switch (menuDataGlobal.currentItemIndex)
		{
			case CZ_LIST_CHANNEL:
				czStartChannel();
				break;
			case CZ_LIST_ZONE:
				czStartZoneName(false);
				break;
			case CZ_LIST_ZONE_EDIT:
				if (czRealZoneCount() == 0)
				{
					czNotify("No zones to edit", true);
					return MENU_STATUS_ERROR;
				}
				czStartZonePick(0);
				break;
			case CZ_LIST_PASSWORD:
				czRequirePinThen(CZ_MODE_PIN_NEW);
				break;
			case CZ_LIST_IDENTITY:
				czStartIdentity();
				break;
		}
		czDraw(0);
	}
	else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
	{
		czLeave();
	}
	return MENU_STATUS_SUCCESS;
}

static bool czTypeCallsign(uiEvent_t *ev)
{
	if ((ev->keys.key >= ' ') && (ev->keys.key < 127))
	{
		char c = aprsTextNormaliseChar((char)ev->keys.key, true);
		if (ev->keys.event & KEY_MOD_PREVIEW)
		{
			czDraw((c != 0) ? c : 0);
			return true;
		}
		if (ev->keys.event & KEY_MOD_PRESS)
		{
			int len = (int)strlen(cz.identityCallsign);
			if ((c != 0) && (len < 8))
			{
				cz.identityCallsign[len] = c;
				cz.identityCallsign[len + 1] = 0;
			}
			czDraw(0);
			return true;
		}
	}
	return false;
}

static menuStatus_t czHandleIdentityCallsign(uiEvent_t *ev)
{
	if (KEYCHECK_LONGDOWN(ev->keys, KEY_RED) && (KEYCHECK_LONGDOWN_REPEAT(ev->keys, KEY_RED) == false))
	{
		memcpy(cz.identityCallsign, cz.identityCallsignBackup, sizeof(cz.identityCallsign));
		cz.identityCallsignEditing = 0;
		czSetMode(CZ_MODE_IDENTITY);
		czDraw(0);
		return MENU_STATUS_SUCCESS;
	}
	if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
	{
		int len = (int)strlen(cz.identityCallsign);
		if (len > 0)
		{
			cz.identityCallsign[len - 1] = 0;
		}
		else
		{
			cz.identityCallsignEditing = 0;
			czSetMode(CZ_MODE_IDENTITY);
		}
		czDraw(0);
		return MENU_STATUS_SUCCESS;
	}
	if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
	{
		cz.identityCallsignEditing = 0;
		czSetMode(CZ_MODE_IDENTITY);
		czDraw(0);
		return MENU_STATUS_SUCCESS;
	}
	czTypeCallsign(ev);
	return MENU_STATUS_SUCCESS;
}

static menuStatus_t czHandleIdentityId(uiEvent_t *ev)
{
	if (KEYCHECK_LONGDOWN(ev->keys, KEY_RED) && (KEYCHECK_LONGDOWN_REPEAT(ev->keys, KEY_RED) == false))
	{
		czSetMode(CZ_MODE_IDENTITY);
		czDraw(0);
		return MENU_STATUS_SUCCESS;
	}
	if (KEYCHECK_SHORTUP_NUMBER(ev->keys))
	{
		if (cz.identityIdLength < 8)
		{
			cz.identityIdDigits[cz.identityIdLength++] = (char)ev->keys.key;
			cz.identityIdDigits[cz.identityIdLength] = 0;
		}
		czDraw(0);
		return MENU_STATUS_SUCCESS;
	}
	if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
	{
		if (cz.identityIdLength > 0)
		{
			cz.identityIdDigits[--cz.identityIdLength] = 0;
			czDraw(0);
		}
		else
		{
			czSetMode(CZ_MODE_IDENTITY);
			czDraw(0);
		}
		return MENU_STATUS_SUCCESS;
	}
	if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
	{
		if (cz.identityIdLength == 0)
		{
			czNotify("Enter a DMR ID", true);
			return MENU_STATUS_ERROR;
		}
		uint32_t id = (uint32_t)strtoul(cz.identityIdDigits, NULL, 10);
		if (id > MAX_TG_OR_PC_VALUE)
		{
			czNotify("DMR ID is too large", true);
			return MENU_STATUS_ERROR;
		}
		cz.identityDmrId = id;
		czSetMode(CZ_MODE_IDENTITY);
		czDraw(0);
		return MENU_STATUS_SUCCESS;
	}
	return MENU_STATUS_SUCCESS;
}

static menuStatus_t czHandleIdentity(uiEvent_t *ev, bool down, bool up)
{
	if (czMoveList(CZI_COUNT, down, up))
	{
		return MENU_STATUS_LIST_TYPE;
	}
	if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
	{
		switch (menuDataGlobal.currentItemIndex)
		{
			case CZI_CALLSIGN:
				memcpy(cz.identityCallsignBackup, cz.identityCallsign, sizeof(cz.identityCallsign));
				cz.identityCallsignEditing = 1;
				czSetMode(CZ_MODE_IDENTITY_CALLSIGN);
				break;
			case CZI_DMRID:
				czStartIdentityId();
				break;
			case CZI_SAVE:
				if (czSaveIdentity())
				{
					czDraw(0);
					return MENU_STATUS_SUCCESS;
				}
				czDraw(0);
				return MENU_STATUS_ERROR;
		}
		czDraw(0);
	}
	else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
	{
		czBackToList(CZ_LIST_IDENTITY);
		czDraw(0);
	}
	return MENU_STATUS_SUCCESS;
}

static menuStatus_t czHandleChannel(uiEvent_t *ev, bool down, bool up, bool right, bool left)
{
	int field = menuDataGlobal.currentItemIndex;
	if (KEYCHECK_LONGDOWN(ev->keys, KEY_RED) && (KEYCHECK_LONGDOWN_REPEAT(ev->keys, KEY_RED) == false))
	{
		czBackToList(CZ_LIST_CHANNEL);
		czDraw(0);
		return MENU_STATUS_SUCCESS;
	}
	if (down || up)
	{
		if (cz.freqLength > 0)
		{
			czCommitFrequency();
		}
		if (down)
		{
			menuSystemMenuIncrement(&menuDataGlobal.currentItemIndex, CZF_COUNT);
		}
		else
		{
			menuSystemMenuDecrement(&menuDataGlobal.currentItemIndex, CZF_COUNT);
		}
		czSetMode(CZ_MODE_CHANNEL);
		czDraw(0);
		return MENU_STATUS_LIST_TYPE;
	}
	if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
	{
		if (cz.freqLength > 0)
		{
			cz.freqLength--;
		}
		else if ((field == CZF_NAME) && czDeleteLastNameChar())
		{
			// Delete the last typed character.
		}
		else
		{
			czBackToList(CZ_LIST_CHANNEL);
		}
		czDraw(0);
		return MENU_STATUS_SUCCESS;
	}
	if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
	{
		if (cz.freqLength > 0)
		{
			czCommitFrequency();
		}
		else if (field == CZF_SAVE)
		{
			bool saved = czSaveChannel();
			if (saved)
			{
				nextKeyBeepMelody = (int16_t *)MELODY_ACK_BEEP;
				czBackToList(CZ_LIST_CHANNEL);
			}
			czDraw(0);
			return saved ? MENU_STATUS_SUCCESS : MENU_STATUS_ERROR;
		}
		else
		{
			menuDataGlobal.currentItemIndex++;
		}
		czSetMode(CZ_MODE_CHANNEL);
		czDraw(0);
		return MENU_STATUS_SUCCESS;
	}

	if (field == CZF_NAME)
	{
		czTypeName(ev);
	}
	else if ((field == CZF_RX) || (field == CZF_TX))
	{
		if (KEYCHECK_SHORTUP_NUMBER(ev->keys) && (cz.freqLength < CZ_FREQ_DIGITS))
		{
			cz.freqDigits[cz.freqLength++] = (char)ev->keys.key;
			if (cz.freqLength == CZ_FREQ_DIGITS)
			{
				czCommitFrequency();
			}
			czDraw(0);
		}
	}
	else if ((field == CZF_RX_TONE) || (field == CZF_TX_TONE))
	{
		if (right || left)
		{
			uint16_t *tone = ((field == CZF_RX_TONE) ? &cz.rxTone : &cz.txTone);
			CodeplugCSSTypes_t type = codeplugGetCSSType(*tone);
			uint8_t index = cssGetToneIndex(*tone, type);
			if (right)
			{
				cssIncrement(tone, &index, 1, &type, false, false);
			}
			else
			{
				cssDecrement(tone, &index, 1, &type, false, false);
			}
			czDraw(0);
		}
	}
	else if (field == CZF_BANDWIDTH)
	{
		if (right || left)
		{
			cz.wide = (cz.wide ? 0 : 1);
			czDraw(0);
		}
	}
	else if ((field == CZF_ZONE) && (right || left))
	{
		int count = czZoneCount();
		cz.zoneSel = (int16_t)((cz.zoneSel + (right ? 1 : count - 1)) % count);
		czDraw(0);
	}
	return MENU_STATUS_SUCCESS;
}

static menuStatus_t czHandleZoneName(uiEvent_t *ev)
{
	if (KEYCHECK_LONGDOWN(ev->keys, KEY_RED) && (KEYCHECK_LONGDOWN_REPEAT(ev->keys, KEY_RED) == false))
	{
		if (cz.renaming)
		{
			czStartZoneMenu(CZM_RENAME);
		}
		else
		{
			czBackToList(CZ_LIST_ZONE);
		}
		czDraw(0);
		return MENU_STATUS_SUCCESS;
	}
	if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
	{
		if (czDeleteLastNameChar() == false)
		{
			if (cz.renaming)
			{
				czStartZoneMenu(CZM_RENAME);
			}
			else
			{
				czBackToList(CZ_LIST_ZONE);
			}
		}
		czDraw(0);
		return MENU_STATUS_SUCCESS;
	}
	if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
	{
		if (czSaveZoneName())
		{
			nextKeyBeepMelody = (int16_t *)MELODY_ACK_BEEP;
		}
		czDraw(0);
		return (cz.mode == CZ_MODE_ZONE_NAME) ? MENU_STATUS_ERROR : MENU_STATUS_SUCCESS;
	}
	czTypeName(ev);
	return MENU_STATUS_SUCCESS;
}

static menuStatus_t czHandleZonePick(uiEvent_t *ev, bool down, bool up)
{
	if (czMoveList(czRealZoneCount(), down, up))
	{
		return MENU_STATUS_LIST_TYPE;
	}
	if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
	{
		cz.zoneEdit = (int16_t)menuDataGlobal.currentItemIndex;
		czStartZoneMenu(CZM_RENAME);
		czDraw(0);
	}
	else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
	{
		czBackToList(CZ_LIST_ZONE_EDIT);
		czDraw(0);
	}
	return MENU_STATUS_SUCCESS;
}

static menuStatus_t czHandleZoneMenu(uiEvent_t *ev, bool down, bool up)
{
	if (czMoveList(CZM_COUNT, down, up))
	{
		return MENU_STATUS_LIST_TYPE;
	}
	if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
	{
		switch (menuDataGlobal.currentItemIndex)
		{
			case CZM_RENAME:
				czStartZoneName(true);
				break;
			case CZM_CHANNELS:
				menuDataGlobal.currentItemIndex = 0;
				menuDataGlobal.numItems = czChannelCount();
				czSetMode(CZ_MODE_ZONE_CHANNELS);
				break;
			case CZM_DELETE:
				czRequirePinThen(CZ_MODE_ZONE_CONFIRM);
				break;
		}
		czDraw(0);
	}
	else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
	{
		czStartZonePick(cz.zoneEdit);
		czDraw(0);
	}
	return MENU_STATUS_SUCCESS;
}

static menuStatus_t czHandleZoneChannels(uiEvent_t *ev, bool down, bool up)
{
	if (czMoveList(menuDataGlobal.numItems, down, up))
	{
		return MENU_STATUS_LIST_TYPE;
	}
	if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
	{
		CodeplugZone_t zone;
		int channel = czChannelAt(menuDataGlobal.currentItemIndex);
		if ((channel == 0) || (codeplugZoneGetDataForNumber(cz.zoneEdit, &zone) == false))
		{
			return MENU_STATUS_ERROR;
		}
		bool ok;
		if (czZoneHasChannel(&zone, channel))
		{
			ok = codeplugZoneRemoveChannel(cz.zoneEdit, channel);
			czNotify(ok ? "Channel removed" : "Zone write failed", !ok);
		}
		else if (zone.NOT_IN_CODEPLUGDATA_numChannelsInZone >= codeplugChannelsPerZone)
		{
			ok = false;
			czNotify("Zone is full", true);
		}
		else
		{
			ok = codeplugZoneAddChannelToZoneAndSave(channel, &zone);
			czNotify(ok ? "Channel added" : "Zone write failed", !ok);
		}
		cz.dirty = 1;
		czDraw(0);
		return ok ? MENU_STATUS_SUCCESS : MENU_STATUS_ERROR;
	}
	else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
	{
		czStartZoneMenu(CZM_CHANNELS);
		czDraw(0);
	}
	return MENU_STATUS_SUCCESS;
}

static menuStatus_t czHandleConfirm(uiEvent_t *ev, bool down, bool up, bool right, bool left)
{
	if (down || up || right || left)
	{
		cz.confirmYes = (cz.confirmYes ? 0 : 1);
		czDraw(0);
	}
	else if (KEYCHECK_SHORTUP(ev->keys, KEY_RED) ||
			(KEYCHECK_SHORTUP(ev->keys, KEY_GREEN) && (cz.confirmYes == 0)))
	{
		if (cz.mode == CZ_MODE_CHANNEL_CONFIRM)
		{
			czLeave();
		}
		else
		{
			czStartZoneMenu(CZM_DELETE);
			czDraw(0);
		}
	}
	else if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN))
	{
		if (cz.mode == CZ_MODE_CHANNEL_CONFIRM)
		{
			bool deleted = codeplugChannelDelete(cz.deleteChannel);
			if (deleted)
			{
				cz.dirty = 1;
				czNotify("Channel deleted", false);
				czFinishDelete();
				return MENU_STATUS_SUCCESS;
			}
			czNotify("Delete failed; try again", true);
			czDraw(0);
			return MENU_STATUS_ERROR;
		}
		else
		{
			bool deleted = codeplugZoneDelete(cz.zoneEdit);
			cz.dirty = 1;
			if (deleted)
			{
				cz.newZone = -1;
				czNotify("Zone deleted", false);
				if (czRealZoneCount() > 0)
				{
					czStartZonePick((cz.zoneEdit < czRealZoneCount()) ? cz.zoneEdit : (czRealZoneCount() - 1));
				}
				else
				{
					czBackToList(CZ_LIST_ZONE_EDIT);
				}
			}
			else
			{
				czNotify("Delete failed", true);
				czStartZoneMenu(CZM_DELETE);
			}
			czDraw(0);
			return deleted ? MENU_STATUS_SUCCESS : MENU_STATUS_ERROR;
		}
	}
	return MENU_STATUS_SUCCESS;
}

static menuStatus_t czHandleEvent(uiEvent_t *ev)
{
	if (ev->hasEvent == false)
	{
		return MENU_STATUS_SUCCESS;
	}
	if ((ev->events & FUNCTION_EVENT) && (ev->function == FUNC_REDRAW))
	{
		czDraw(0);
		return MENU_STATUS_SUCCESS;
	}
	if ((ev->events & KEY_EVENT) == 0)
	{
		return MENU_STATUS_SUCCESS;
	}

	bool down = (KEYCHECK_PRESS(ev->keys, KEY_DOWN) || KEYCHECK_PRESS(ev->keys, KEY_FRONT_DOWN));
	bool up = (KEYCHECK_PRESS(ev->keys, KEY_UP) || KEYCHECK_PRESS(ev->keys, KEY_FRONT_UP));
	bool right = (KEYCHECK_PRESS(ev->keys, KEY_RIGHT) || KEYCHECK_PRESS(ev->keys, KEY_ROTARY_INCREMENT));
	bool left = (KEYCHECK_PRESS(ev->keys, KEY_LEFT) || KEYCHECK_PRESS(ev->keys, KEY_ROTARY_DECREMENT));

	switch (cz.mode)
	{
		case CZ_MODE_CHANNEL: return czHandleChannel(ev, down, up, right, left);
		case CZ_MODE_ZONE_NAME: return czHandleZoneName(ev);
		case CZ_MODE_ZONE_PICK: return czHandleZonePick(ev, (down || right), (up || left));
		case CZ_MODE_ZONE_MENU: return czHandleZoneMenu(ev, (down || right), (up || left));
		case CZ_MODE_ZONE_CHANNELS: return czHandleZoneChannels(ev, (down || right), (up || left));
		case CZ_MODE_IDENTITY: return czHandleIdentity(ev, (down || right), (up || left));
		case CZ_MODE_IDENTITY_ID: return czHandleIdentityId(ev);
		case CZ_MODE_IDENTITY_CALLSIGN: return czHandleIdentityCallsign(ev);
		case CZ_MODE_PIN:
		case CZ_MODE_PIN_NEW:
		case CZ_MODE_PIN_AGAIN: return czHandlePin(ev);
		case CZ_MODE_CHANNEL_CONFIRM:
		case CZ_MODE_ZONE_CONFIRM: return czHandleConfirm(ev, down, up, right, left);
		default: return czHandleList(ev, (down || right), (up || left));
	}
}

menuStatus_t menuChannelZone(uiEvent_t *ev, bool isFirstRun)
{
	if (isFirstRun)
	{
		czEnsureInit();
		menuSystemRegisterExitCallback(czExitCallback, NULL);
		if (cz.deleteRequest == CZ_DELETE_MAGIC)
		{
			cz.deleteRequest = 0;
			cz.confirmYes = 0;
			cz.pinNext = CZ_MODE_CHANNEL_CONFIRM;
			czRequirePinThen(CZ_MODE_CHANNEL_CONFIRM);
		}
		else
		{
			menuDataGlobal.currentItemIndex = 0;
			menuDataGlobal.numItems = CZ_LIST_COUNT;
			czSetMode(CZ_MODE_LIST);
		}
		czExitCode = MENU_STATUS_SUCCESS;
		czDraw(0);
		return (MENU_STATUS_LIST_TYPE | MENU_STATUS_SUCCESS);
	}

	czExitCode = czHandleEvent(ev);
	return czExitCode;
}

bool menuChannelZoneOpenDelete(int channelIndex)
{
	czEnsureInit();
	if ((channelIndex < CODEPLUG_CHANNELS_MIN) || (channelIndex > CODEPLUG_CHANNELS_MAX) ||
			(codeplugAllChannelsIndexIsInUse(channelIndex) == false))
	{
		czNotify("No active channel", true);
		return false;
	}
	if (settingsIsOptionBitSet(BIT_CHANNELS_ARE_READ_ONLY))
	{
		czNotify("Channels are read-only", true);
		return false;
	}

	cz.deleteChannel = (int16_t)channelIndex;
	cz.deleteRequest = CZ_DELETE_MAGIC;
	menuSystemPushNewMenu(MENU_CHANNEL_ZONE);
	return true;
}
