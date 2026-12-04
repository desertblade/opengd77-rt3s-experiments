/*
 * RT3S on-radio guide. Its text comes from the language table and its pages
 * mirror the shortcut tables in README.md.
 */
#include "user_interface/uiGlobals.h"
#include "user_interface/uiLocalisation.h"
#include "user_interface/menuSystem.h"
#include "user_interface/uiUtilities.h"

#if defined(PLATFORM_MDUV380)

#define HELP_ROW_HEIGHT  FONT_SIZE_1_HEIGHT
#define HELP_FOOTER_H    17
#define HELP_KEY_X       3
#define HELP_TEXT_X      64
#define ARRAY_COUNT(a)   (sizeof(a) / sizeof((a)[0]))

enum
{
	GUIDE_PAGE_CHANNEL = 0,
	GUIDE_PAGE_VFO,
	GUIDE_PAGE_BAND_SCOPE,
	GUIDE_PAGE_GENERAL,
	GUIDE_PAGE_APRS,
	GUIDE_PAGE_QUICKKEYS,
	GUIDE_PAGE_QUICKKEY_ASSIGNMENTS,
	GUIDE_PAGE_COUNT
};

typedef enum
{
	GUIDE_KEY_UP_DOWN = 0,
	GUIDE_KEY_GREEN,
	GUIDE_KEY_RED,
	GUIDE_KEY_SK2_DIGIT,
	GUIDE_KEY_SK1_1,
	GUIDE_KEY_SK1_2,
	GUIDE_KEY_SK1_4,
	GUIDE_KEY_SK1_5,
	GUIDE_KEY_SK1_9,
	GUIDE_KEY_SK1_RED,
	GUIDE_KEY_LONG_HASH,
	GUIDE_KEY_FRONT_UP_DOWN,
	GUIDE_KEY_LONG_0,
	GUIDE_KEY_STAR_FM,
	GUIDE_KEY_STAR_DMR,
	GUIDE_KEY_LONG_STAR,
	GUIDE_KEY_MENU_STAR,
	GUIDE_KEY_MENU_HASH,
	GUIDE_KEY_SK2_STAR,
	GUIDE_KEY_LONG_FRONT_UP,
	GUIDE_KEY_WHEEL_ARROWS,
	GUIDE_KEY_SCOPE_STAR,
	GUIDE_KEY_SCOPE_SK1_0,
	GUIDE_KEY_SCOPE_SK1_3,
	GUIDE_KEY_OPTIONS,
	GUIDE_KEY_HOLD_GREEN,
	GUIDE_KEY_CHANNEL,
	GUIDE_KEY_MODE,
	GUIDE_KEY_MENU,
	GUIDE_KEY_KNOB
} guideKey_t;

typedef struct
{
	guideKey_t key;
	radioGuideTextIndex_t text;
} guideLine_t;

typedef struct
{
	radioGuideTextIndex_t title;
	const guideLine_t *rows;
	uint8_t rowCount;
	bool quickkeyAssignments;
} guidePage_t;

static uint8_t guidePage = GUIDE_PAGE_GENERAL;

static const guideLine_t channelShortcuts[] =
{
	{ GUIDE_KEY_UP_DOWN, RADIO_GUIDE_TEXT_PREV_NEXT_CHANNEL },
	{ GUIDE_KEY_GREEN, RADIO_GUIDE_TEXT_MAIN_MENU },
	{ GUIDE_KEY_RED, RADIO_GUIDE_TEXT_TO_VFO },
	{ GUIDE_KEY_SK1_1, RADIO_GUIDE_TEXT_APRS_ON_OFF },
	{ GUIDE_KEY_SK1_2, RADIO_GUIDE_TEXT_SEND_BEACON },
	{ GUIDE_KEY_SK1_4, RADIO_GUIDE_TEXT_APRS_RX_BACKGROUND },
	{ GUIDE_KEY_SK1_5, RADIO_GUIDE_TEXT_BLACKOUT },
	{ GUIDE_KEY_SK1_9, RADIO_GUIDE_TEXT_SOS_TWICE },
	{ GUIDE_KEY_SK1_RED, RADIO_GUIDE_TEXT_DAY_NIGHT },
	{ GUIDE_KEY_LONG_HASH, RADIO_GUIDE_TEXT_REVERSE_REPEATER }
};

static const guideLine_t vfoShortcuts[] =
{
	{ GUIDE_KEY_WHEEL_ARROWS, RADIO_GUIDE_TEXT_TUNE_FREQUENCY },
	{ GUIDE_KEY_GREEN, RADIO_GUIDE_TEXT_MAIN_MENU },
	{ GUIDE_KEY_RED, RADIO_GUIDE_TEXT_TO_CHANNEL },
	{ GUIDE_KEY_SK1_1, RADIO_GUIDE_TEXT_APRS_ON_OFF },
	{ GUIDE_KEY_SK1_2, RADIO_GUIDE_TEXT_SEND_BEACON },
	{ GUIDE_KEY_SK1_4, RADIO_GUIDE_TEXT_APRS_RX_BACKGROUND },
	{ GUIDE_KEY_SK1_5, RADIO_GUIDE_TEXT_BLACKOUT },
	{ GUIDE_KEY_SK1_9, RADIO_GUIDE_TEXT_SOS_TWICE },
	{ GUIDE_KEY_SK1_RED, RADIO_GUIDE_TEXT_DAY_NIGHT },
	{ GUIDE_KEY_LONG_HASH, RADIO_GUIDE_TEXT_BAND_SCOPE }
};

static const guideLine_t bandScopeGuide[] =
{
	{ GUIDE_KEY_LONG_HASH, RADIO_GUIDE_TEXT_BAND_SCOPE },
	{ GUIDE_KEY_SCOPE_STAR, RADIO_GUIDE_TEXT_SCOPE_BARS_WATERFALL },
	{ GUIDE_KEY_SCOPE_SK1_0, RADIO_GUIDE_TEXT_SCOPE_PEAK },
	{ GUIDE_KEY_SCOPE_SK1_3, RADIO_GUIDE_TEXT_SCOPE_NEXT_BAND },
	{ GUIDE_KEY_KNOB, RADIO_GUIDE_TEXT_TUNE_FREQUENCY }
};

static const guideLine_t generalGuide[] =
{
	{ GUIDE_KEY_RED, RADIO_GUIDE_TEXT_GENERAL_RED_SWITCH },
	{ GUIDE_KEY_GREEN, RADIO_GUIDE_TEXT_MAIN_MENU },
	{ GUIDE_KEY_HOLD_GREEN, RADIO_GUIDE_TEXT_SHORTCUT_HELP },
	{ GUIDE_KEY_FRONT_UP_DOWN, RADIO_GUIDE_TEXT_GENERAL_SQUELCH },
	{ GUIDE_KEY_LONG_0, RADIO_GUIDE_TEXT_GENERAL_MUTE },
	{ GUIDE_KEY_STAR_FM, RADIO_GUIDE_TEXT_GENERAL_FM_FMN },
	{ GUIDE_KEY_STAR_DMR, RADIO_GUIDE_TEXT_GENERAL_TS_TOGGLE },
	{ GUIDE_KEY_LONG_STAR, RADIO_GUIDE_TEXT_GENERAL_TS_CLEAR },
	{ GUIDE_KEY_MENU_STAR, RADIO_GUIDE_TEXT_GENERAL_LOCK_KEYPAD },
	{ GUIDE_KEY_MENU_HASH, RADIO_GUIDE_TEXT_GENERAL_LOCK_PTT },
	{ GUIDE_KEY_SK2_STAR, RADIO_GUIDE_TEXT_GENERAL_UNLOCK_KEYS },
	{ GUIDE_KEY_LONG_FRONT_UP, RADIO_GUIDE_TEXT_GENERAL_START_SCAN }
};

static const guideLine_t aprsGuide[] =
{
	{ GUIDE_KEY_OPTIONS, RADIO_GUIDE_TEXT_APRS_BEACON_MODE },
	{ GUIDE_KEY_CHANNEL, RADIO_GUIDE_TEXT_APRS_CONFIG_REQUIRED },
	{ GUIDE_KEY_MODE, RADIO_GUIDE_TEXT_APRS_MODE_CHOICES },
	{ GUIDE_KEY_SK1_1, RADIO_GUIDE_TEXT_APRS_ON_OFF },
	{ GUIDE_KEY_SK1_2, RADIO_GUIDE_TEXT_SEND_BEACON },
	{ GUIDE_KEY_SK1_4, RADIO_GUIDE_TEXT_APRS_RX_BACKGROUND },
	{ GUIDE_KEY_MENU, RADIO_GUIDE_TEXT_APRS_RX_SCREEN }
};

static const guideLine_t quickkeyGuide[] =
{
	{ GUIDE_KEY_OPTIONS, RADIO_GUIDE_TEXT_QUICKKEYS },
	{ GUIDE_KEY_UP_DOWN, RADIO_GUIDE_TEXT_SELECT_SLOT },
	{ GUIDE_KEY_KNOB, RADIO_GUIDE_TEXT_SELECT_ACTION },
	{ GUIDE_KEY_GREEN, RADIO_GUIDE_TEXT_SAVE },
	{ GUIDE_KEY_RED, RADIO_GUIDE_TEXT_CANCEL },
	{ GUIDE_KEY_SK2_DIGIT, RADIO_GUIDE_TEXT_RUN_ACTION },
	{ GUIDE_KEY_HOLD_GREEN, RADIO_GUIDE_TEXT_SHORTCUT_HELP }
};

static const guidePage_t guidePages[] =
{
	{ RADIO_GUIDE_TEXT_CHANNEL_TITLE, channelShortcuts, ARRAY_COUNT(channelShortcuts), false },
	{ RADIO_GUIDE_TEXT_VFO_TITLE, vfoShortcuts, ARRAY_COUNT(vfoShortcuts), false },
	{ RADIO_GUIDE_TEXT_BAND_SCOPE, bandScopeGuide, ARRAY_COUNT(bandScopeGuide), false },
	{ RADIO_GUIDE_TEXT_GENERAL_TITLE, generalGuide, ARRAY_COUNT(generalGuide), false },
	{ RADIO_GUIDE_TEXT_APRS_TITLE, aprsGuide, ARRAY_COUNT(aprsGuide), false },
	{ RADIO_GUIDE_TEXT_QUICKKEYS_TITLE, quickkeyGuide, ARRAY_COUNT(quickkeyGuide), false },
	{ RADIO_GUIDE_TEXT_QUICKKEY_ASSIGNMENTS, NULL, 10, true }
};

static const char *guideKeyLabel(guideKey_t key)
{
	switch (key)
	{
		case GUIDE_KEY_UP_DOWN:      return "UP/DN";
		case GUIDE_KEY_GREEN:        return "GREEN";
		case GUIDE_KEY_RED:          return "RED";
		case GUIDE_KEY_SK2_DIGIT:    return "SK2+N";
		case GUIDE_KEY_SK1_1:        return "SK1+1";
		case GUIDE_KEY_SK1_2:        return "SK1+2";
		case GUIDE_KEY_SK1_4:        return "SK1+4";
		case GUIDE_KEY_SK1_5:        return "SK1+5";
		case GUIDE_KEY_SK1_9:        return "SK1+9";
		case GUIDE_KEY_SK1_RED:      return "SK1+RED";
		case GUIDE_KEY_LONG_HASH:    return "LONG #";
		case GUIDE_KEY_FRONT_UP_DOWN:return "FRONT U/D";
		case GUIDE_KEY_LONG_0:       return "LONG 0";
		case GUIDE_KEY_STAR_FM:      return "* FM";
		case GUIDE_KEY_STAR_DMR:     return "* DMR";
		case GUIDE_KEY_LONG_STAR:    return "LONG *";
		case GUIDE_KEY_MENU_STAR:    return "MENU *";
		case GUIDE_KEY_MENU_HASH:    return "MENU #";
		case GUIDE_KEY_SK2_STAR:     return "SK2+*";
		case GUIDE_KEY_LONG_FRONT_UP:return "LONG UP";
		case GUIDE_KEY_WHEEL_ARROWS: return "WHEEL/AR";
		case GUIDE_KEY_SCOPE_STAR:   return "*";
		case GUIDE_KEY_SCOPE_SK1_0:  return "SK1+0";
		case GUIDE_KEY_SCOPE_SK1_3:  return "SK1+3";
		case GUIDE_KEY_OPTIONS:      return "OPT";
		case GUIDE_KEY_HOLD_GREEN:   return "HOLD G";
		case GUIDE_KEY_CHANNEL:      return "CH";
		case GUIDE_KEY_MODE:         return "MODE";
		case GUIDE_KEY_MENU:         return "MENU";
		case GUIDE_KEY_KNOB:         return "KNOB";
		default:                    return "";
	}
}

static void radioGuideDraw(void)
{
	const guidePage_t *page = &guidePages[guidePage];

	displayClearBuf();
	menuDisplayTitle(currentLanguage->radio_guide_text[page->title]);
	displayThemeApply(THEME_ITEM_FG_DEFAULT, THEME_ITEM_BG);

	for (uint8_t row = 0; row < page->rowCount; row++)
	{
		int16_t y = (MENU_HEADER_HEIGHT + 1 + (row * HELP_ROW_HEIGHT));

		if (page->quickkeyAssignments)
		{
			char keyLabel[8];
			char description[SCREEN_LINE_BUFFER_SIZE];

			snprintf(keyLabel, sizeof(keyLabel), "SK2+%u", (unsigned int)row);
			quickkeyGetSlotDescription(row, description, sizeof(description));
			displayPrintCore(HELP_KEY_X, y, keyLabel, FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
			displayPrintCore(HELP_TEXT_X, y, description, FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
		}
		else
		{
			const guideLine_t *line = &page->rows[row];
			displayPrintCore(HELP_KEY_X, y, guideKeyLabel(line->key), FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
			displayPrintCore(HELP_TEXT_X, y, currentLanguage->radio_guide_text[line->text], FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
		}
	}

	int16_t footerY = (DISPLAY_SIZE_Y - HELP_FOOTER_H);
	char footerLine[32];
	snprintf(footerLine, sizeof(footerLine), "UP/DN:%s RED:%s",
			currentLanguage->radio_guide_text[RADIO_GUIDE_TEXT_PAGE_NAVIGATION],
			currentLanguage->radio_guide_text[RADIO_GUIDE_TEXT_EXIT]);
	displayThemeApply(THEME_ITEM_BG_HEADER_TEXT, THEME_ITEM_BG);
	displayFillRect(0, footerY, DISPLAY_SIZE_X, HELP_FOOTER_H, false);
	displayThemeApply(THEME_ITEM_FG_HEADER_TEXT, THEME_ITEM_BG_HEADER_TEXT);
	displayPrintCore(2, footerY + 5, footerLine, FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
	displayThemeResetToDefault();
	displayRender();
}

menuStatus_t menuShortcutHelp(uiEvent_t *ev, bool isFirstRun)
{
	if (isFirstRun)
	{
		int parentMenu = menuSystemGetPreviousMenuNumber();
		menuDataGlobal.numItems = 0;
		guidePage = GUIDE_PAGE_GENERAL;

		if (parentMenu == UI_CHANNEL_MODE)
		{
			guidePage = GUIDE_PAGE_CHANNEL;
		}
		else if (parentMenu == UI_VFO_MODE)
		{
			guidePage = GUIDE_PAGE_VFO;
		}

		radioGuideDraw();
		return MENU_STATUS_SUCCESS;
	}

	if (ev->hasEvent)
	{
		if ((ev->events & FUNCTION_EVENT) && (ev->function == FUNC_REDRAW))
		{
			radioGuideDraw();
		}
		else if (ev->events & KEY_EVENT)
		{
			if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN) || KEYCHECK_SHORTUP(ev->keys, KEY_RED))
			{
				menuSystemPopPreviousMenu();
			}
			else if (KEYCHECK_SHORTUP(ev->keys, KEY_DOWN))
			{
				guidePage = (guidePage + 1) % GUIDE_PAGE_COUNT;
				radioGuideDraw();
			}
			else if (KEYCHECK_SHORTUP(ev->keys, KEY_UP))
			{
				guidePage = ((guidePage == 0) ? (GUIDE_PAGE_COUNT - 1) : (guidePage - 1));
				radioGuideDraw();
			}
		}
	}

	return MENU_STATUS_SUCCESS;
}

#endif
