/*
 * RT3S on-radio guide. Its English pages mirror the tables in README.md and
 * are linked after the codec in .upper_text.
 */
#include "user_interface/uiGlobals.h"
#include "user_interface/menuSystem.h"
#include "user_interface/uiUtilities.h"

#if defined(PLATFORM_MDUV380)

#define HELP_ROW_HEIGHT  FONT_SIZE_1_HEIGHT
#define HELP_FOOTER_H    11
#define ARRAY_COUNT(a)   (sizeof(a) / sizeof((a)[0]))

enum
{
	GUIDE_PAGE_CHANNEL = 0,
	GUIDE_PAGE_VFO,
	GUIDE_PAGE_MODES,
	GUIDE_PAGE_APRS,
	GUIDE_PAGE_QUICKKEYS,
	GUIDE_PAGE_COUNT
};

typedef struct
{
	const char *title;
	const char * const *rows;
	uint8_t rowCount;
} guidePage_t;

static uint8_t guidePage = GUIDE_PAGE_MODES;

static const char * const channelShortcuts[] =
{
	"Arrows  Prev/next channel",
	"GREEN  Main menu",
	"RED  Switch to VFO",
	"SK2+digit  Quickkey",
	"SK1+1  APRS on/off",
	"SK1+2  Send APRS beacon",
	"SK1+4  Background APRS RX",
	"SK1+5  Blackout",
	"SK1+9  SOS (press twice)",
	"SK1+RED  Day/night",
	"Long #  Band scope"
};

static const char * const vfoShortcuts[] =
{
	"Wheel/arrows  Tune",
	"GREEN  Main menu",
	"RED  Return to channel",
	"SK2+digit  Quickkey",
	"SK1+1  APRS on/off",
	"SK1+2  Send APRS beacon",
	"SK1+4  Background APRS RX",
	"SK1+5 Blackout; +9 SOS x2",
	"SK1+RED  Day/night",
	"Long #  Band scope",
	"Scope *  Bars/waterfall",
	"Scope SK1+0 peak, +3 band"
};

static const char * const modeGuide[] =
{
	"Channel: RED -> VFO",
	"VFO: RED -> Channel screen",
	"GREEN opens main menu",
	"Options: radio settings",
	"Hold GREEN: shortcut help"
};

static const char * const aprsGuide[] =
{
	"Options/APRS: beacon mode",
	"Channel needs APRS config",
	"Use Manual/Auto/Smart mode",
	"SK1+1  Beaconing on/off",
	"SK1+2  Send beacon now",
	"SK1+4  Background APRS RX",
	"Main menu > APRS RX screen"
};

static const char * const quickkeyGuide[] =
{
	"Options > Quickkeys",
	"UP/DOWN  Choose slot",
	"Knob  Select assignment",
	"GREEN  Save; RED  Cancel",
	"SK2+digit  Run action",
	"Hold GREEN  Screen help"
};

static const guidePage_t guidePages[] =
{
	{ "CHANNEL SHORTCUTS", channelShortcuts, ARRAY_COUNT(channelShortcuts) },
	{ "VFO SHORTCUTS", vfoShortcuts, ARRAY_COUNT(vfoShortcuts) },
	{ "MODE SWITCHING", modeGuide, ARRAY_COUNT(modeGuide) },
	{ "APRS BEACONS", aprsGuide, ARRAY_COUNT(aprsGuide) },
	{ "QUICKKEYS", quickkeyGuide, ARRAY_COUNT(quickkeyGuide) }
};

const char *menuShortcutHelpName(void)
{
	return "Radio guide";
}

static void radioGuideDraw(void)
{
	const guidePage_t *page = &guidePages[guidePage];

	displayClearBuf();
	menuDisplayTitle(page->title);
	displayThemeApply(THEME_ITEM_FG_DEFAULT, THEME_ITEM_BG);

	for (uint8_t row = 0; row < page->rowCount; row++)
	{
		displayPrintCore(3, (MENU_HEADER_HEIGHT + 1 + (row * HELP_ROW_HEIGHT)), page->rows[row],
				FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
	}

	int16_t footerY = (DISPLAY_SIZE_Y - HELP_FOOTER_H);
	displayThemeApply(THEME_ITEM_BG_HEADER_TEXT, THEME_ITEM_BG);
	displayFillRect(0, footerY, DISPLAY_SIZE_X, HELP_FOOTER_H, false);
	displayThemeApply(THEME_ITEM_FG_HEADER_TEXT, THEME_ITEM_BG_HEADER_TEXT);
	displayPrintCore(2, (footerY + 1), "UP/DN/GREEN next  RED back", FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
	displayThemeResetToDefault();
	displayRender();
}

menuStatus_t menuShortcutHelp(uiEvent_t *ev, bool isFirstRun)
{
	if (isFirstRun)
	{
		int parentMenu = menuSystemGetPreviousMenuNumber();
		menuDataGlobal.numItems = 0;
		guidePage = GUIDE_PAGE_MODES;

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
			if (KEYCHECK_SHORTUP(ev->keys, KEY_RED))
			{
				menuSystemPopPreviousMenu();
			}
			else if (KEYCHECK_SHORTUP(ev->keys, KEY_GREEN) || KEYCHECK_SHORTUP(ev->keys, KEY_DOWN))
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
