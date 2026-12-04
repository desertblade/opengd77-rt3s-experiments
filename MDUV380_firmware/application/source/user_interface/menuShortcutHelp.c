/*
 * RT3S on-radio shortcut guide. The channel and VFO pages mirror the tables
 * in the repository README; the English text is linked after the codec.
 */
#include "user_interface/uiGlobals.h"
#include "user_interface/menuSystem.h"
#include "user_interface/uiUtilities.h"

#if defined(PLATFORM_MDUV380)

#define HELP_ROW_HEIGHT  FONT_SIZE_1_HEIGHT
#define HELP_FOOTER_H    11

static bool helpForVFO = false;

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

static void shortcutHelpDraw(void)
{
	const char * const *rows = (helpForVFO ? vfoShortcuts : channelShortcuts);
	uint8_t rowCount = (helpForVFO ? (sizeof(vfoShortcuts) / sizeof(vfoShortcuts[0])) :
			(sizeof(channelShortcuts) / sizeof(channelShortcuts[0])));

	displayClearBuf();
	menuDisplayTitle(helpForVFO ? "VFO SHORTCUTS" : "CHANNEL SHORTCUTS");
	displayThemeApply(THEME_ITEM_FG_DEFAULT, THEME_ITEM_BG);

	for (uint8_t row = 0; row < rowCount; row++)
	{
		displayPrintCore(3, (MENU_HEADER_HEIGHT + 1 + (row * HELP_ROW_HEIGHT)), rows[row],
				FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
	}

	int16_t footerY = (DISPLAY_SIZE_Y - HELP_FOOTER_H);
	displayThemeApply(THEME_ITEM_BG_HEADER_TEXT, THEME_ITEM_BG);
	displayFillRect(0, footerY, DISPLAY_SIZE_X, HELP_FOOTER_H, false);
	displayThemeApply(THEME_ITEM_FG_HEADER_TEXT, THEME_ITEM_BG_HEADER_TEXT);
	displayPrintCore(3, (footerY + 1), "RED / GREEN = back", FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
	displayThemeResetToDefault();
	displayRender();
}

menuStatus_t menuShortcutHelp(uiEvent_t *ev, bool isFirstRun)
{
	if (isFirstRun)
	{
		menuDataGlobal.numItems = 0;
		helpForVFO = (menuSystemGetPreviousMenuNumber() == UI_VFO_MODE);
		shortcutHelpDraw();
		return MENU_STATUS_SUCCESS;
	}

	if (ev->hasEvent)
	{
		if ((ev->events & FUNCTION_EVENT) && (ev->function == FUNC_REDRAW))
		{
			shortcutHelpDraw();
		}
		else if ((ev->events & KEY_EVENT) &&
				(KEYCHECK_SHORTUP(ev->keys, KEY_RED) || KEYCHECK_SHORTUP(ev->keys, KEY_GREEN)))
		{
			menuSystemPopPreviousMenu();
		}
	}

	return MENU_STATUS_SUCCESS;
}

#endif
