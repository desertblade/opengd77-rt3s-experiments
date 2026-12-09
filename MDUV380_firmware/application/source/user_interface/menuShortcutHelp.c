/*
 * RT3S on-radio guide. Its English text table stays with this object so the
 * linker places it in .upper_text; its pages mirror README.md.
 */
#include "user_interface/uiGlobals.h"
#include "user_interface/uiLocalisation.h"
#include "user_interface/menuSystem.h"
#include "user_interface/uiUtilities.h"
#include "user_interface/uiEmcom.h"
#include "user_interface/radioGuideNavigation.h"
#include <ctype.h>
#include <string.h>

#if defined(PLATFORM_MDUV380)

/* Stored with menuShortcutHelp.o, which the linker places in .upper_text. */
static const char radioGuideText[RADIO_GUIDE_TEXT_COUNT][LANGUAGE_TEXTS_LENGTH] =
{
		[RADIO_GUIDE_TEXT_CHANNEL_TITLE] = "CHANNEL KEYS",
		[RADIO_GUIDE_TEXT_VFO_TITLE] = "VFO SHORTCUTS",
		[RADIO_GUIDE_TEXT_QUICKKEYS_TITLE] = "QUICKKEYS",
		[RADIO_GUIDE_TEXT_PREV_NEXT_CHANNEL] = "Prev/next ch.",
		[RADIO_GUIDE_TEXT_CHANNEL_VFO] = "Channel <-> VFO",
		[RADIO_GUIDE_TEXT_TO_VFO] = "To VFO",
		[RADIO_GUIDE_TEXT_APRS_ON_OFF] = "Beaconing on/off",
		[RADIO_GUIDE_TEXT_SEND_BEACON] = "Send one beacon",
		[RADIO_GUIDE_TEXT_APRS_RX_BACKGROUND] = "BG RX on/off",
		[RADIO_GUIDE_TEXT_BLACKOUT] = "Blackout",
		[RADIO_GUIDE_TEXT_SOS_TWICE] = "2x SOS",
		[RADIO_GUIDE_TEXT_DAY_NIGHT] = "Day/night",
		[RADIO_GUIDE_TEXT_BAND_SCOPE] = "Band Scope",
		[RADIO_GUIDE_TEXT_REVERSE_REPEATER] = "REV: swap RX/TX",
		[RADIO_GUIDE_TEXT_TUNE_FREQUENCY] = "Tune freq.",
		[RADIO_GUIDE_TEXT_TO_CHANNEL] = "To channel",
		[RADIO_GUIDE_TEXT_CHANNEL_NUMBER] = "Enter channel #",
		[RADIO_GUIDE_TEXT_FREQUENCY] = "Enter frequency",
		[RADIO_GUIDE_TEXT_SCOPE_BARS_WATERFALL] = "Bars/waterfall",
		[RADIO_GUIDE_TEXT_SCOPE_PEAK] = "Tune to peak",
		[RADIO_GUIDE_TEXT_SCOPE_NEXT_BAND] = "Next band",
		[RADIO_GUIDE_TEXT_SHORTCUT_HELP] = "Shortcut help",
		[RADIO_GUIDE_TEXT_PAGE_NAVIGATION] = "Topics",
		[RADIO_GUIDE_TEXT_EXIT] = "Exit",
		[RADIO_GUIDE_TEXT_APRS_RX_TOGGLE] = "APRS RX on/off",
		[RADIO_GUIDE_TEXT_SIDE_KEYS_TITLE] = "SIDE KEYS",
		[RADIO_GUIDE_TEXT_GENERAL_MUTE] = "Mute/unmute",
		[RADIO_GUIDE_TEXT_GENERAL_FM_FMN] = "Toggle FM/FMN",
		[RADIO_GUIDE_TEXT_GENERAL_TS_TOGGLE] = "Toggle TS1/2",
		[RADIO_GUIDE_TEXT_GENERAL_TS_CLEAR] = "Clear TX",
		[RADIO_GUIDE_TEXT_GENERAL_LOCK_KEYPAD] = "Lock keypad",
		[RADIO_GUIDE_TEXT_GENERAL_LOCK_PTT] = "Toggle PTT lock",
		[RADIO_GUIDE_TEXT_GENERAL_UNLOCK_KEYS] = "Unlock keys",
		[RADIO_GUIDE_TEXT_MODES_LOCKS_TITLE] = "MODES & LOCKS",
		[RADIO_GUIDE_TEXT_SIDE_SHOW_DETAILS] = "Show details",
		[RADIO_GUIDE_TEXT_SIDE_SPEAK_DETAILS] = "Speak if prompts",
		[RADIO_GUIDE_TEXT_SIDE_MONITOR] = "Monitor",
		[RADIO_GUIDE_TEXT_DMR_MONITOR] = "Monitor",
		[RADIO_GUIDE_TEXT_CHANNEL_DETAILS] = "Channel details",
		[RADIO_GUIDE_TEXT_QUICK_MENU] = "Quick Menu",
		[RADIO_GUIDE_TEXT_FM_SQUELCH] = "Squelch",
		[RADIO_GUIDE_TEXT_DMR_TG] = "TG/Contact",
		[RADIO_GUIDE_TEXT_PREV_NEXT_ZONE] = "Prev/next zone",
		[RADIO_GUIDE_TEXT_CONFIRM_CHANNEL] = "Confirm channel",
		[RADIO_GUIDE_TEXT_CONFIRM_FREQUENCY] = "Complete freq.",
		[RADIO_GUIDE_TEXT_SWEEP_RESOLUTION] = "Sweep resolution",
		[RADIO_GUIDE_TEXT_SCOPE_GAIN] = "Adjust gain",
		[RADIO_GUIDE_TEXT_CHANNEL_SCAN_TITLE] = "CHANNEL SCAN",
		[RADIO_GUIDE_TEXT_VFO_SCAN_TITLE] = "VFO SCAN",
		[RADIO_GUIDE_TEXT_SCAN_START] = "Scan this zone",
		[RADIO_GUIDE_TEXT_SCAN_ENTER_SETUP] = "Setup / start",
		[RADIO_GUIDE_TEXT_SCAN_EXIT_SETUP] = "Exit setup",
		[RADIO_GUIDE_TEXT_SCAN_STEP_PAUSED] = "Step if paused",
		[RADIO_GUIDE_TEXT_SCAN_REVERSE_MOVING] = "Reverse moving",
		[RADIO_GUIDE_TEXT_SCAN_SKIP_CHANNEL] = "Skip channel",
		[RADIO_GUIDE_TEXT_SCAN_SKIP_FREQUENCY] = "Skip frequency",
		[RADIO_GUIDE_TEXT_SCAN_SIGNAL_POLICY] = "Stop/Pause/Hold",
		[RADIO_GUIDE_TEXT_SCAN_OTHER_STOP] = "Other key stops",
		[RADIO_GUIDE_TEXT_SCAN_STOP_ACTIVE] = "Stop Scan",
		[RADIO_GUIDE_TEXT_SCAN_SK2_BACKLIGHT] = "Backlight",
		[RADIO_GUIDE_TEXT_SCAN_SET_LIMITS] = "Set low/high",
		[RADIO_GUIDE_TEXT_SCAN_PAD_LIMIT] = "Pad limit zeros",
		[RADIO_GUIDE_TEXT_SCAN_STEP_RESUME] = "Step / resume",
		[RADIO_GUIDE_TEXT_SCAN_REVERSE] = "Reverse dir.",
		[RADIO_GUIDE_TEXT_NET_CONTROL] = "Net control",
		[RADIO_GUIDE_TEXT_WAYPOINTS] = "Waypoints",
		[RADIO_GUIDE_TEXT_SKED] = "Sked",
		[RADIO_GUIDE_TEXT_DECODERS] = "Decoders",
		[RADIO_GUIDE_TEXT_DMR_SMS] = "DMR SMS",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_TITLE] = "DUAL WATCH",
		[RADIO_GUIDE_TEXT_DMR_TITLE] = "DMR",
		[RADIO_GUIDE_TEXT_APRS_TITLE] = "APRS",
		[RADIO_GUIDE_TEXT_GUIDE_MOVE] = "MOVE",
		[RADIO_GUIDE_TEXT_GUIDE_OPEN] = "OPEN",
		[RADIO_GUIDE_TEXT_GUIDE_INDEX] = "INDEX",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_SELECT] = "Select Dual W.",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_START] = "Start Dual Watch",
		[RADIO_GUIDE_TEXT_DMR_GROUP_LIMIT] = "Only if group >1",
		[RADIO_GUIDE_TEXT_APRS_RX_MENU] = "Open APRS RX",
		[RADIO_GUIDE_TEXT_DMR_GROUP_HEADER] = "RX GROUP",
		[RADIO_GUIDE_TEXT_DMR_SETTINGS_HEADER] = "TS / COLOR CODE",
		[RADIO_GUIDE_TEXT_BAND_SCOPE_TITLE] = "Band Scope",
		[RADIO_GUIDE_TEXT_SELECT_RX_TX] = "UP=RX; DN=TX",
		[RADIO_GUIDE_TEXT_SCOPE_START] = "Start sweep",
		[RADIO_GUIDE_TEXT_VFO_AB] = "Switch VFO A/B",
		[RADIO_GUIDE_TEXT_MODE_TOGGLE] = "Switch FM/DMR",
		[RADIO_GUIDE_TEXT_TX_POWER] = "TX Power",
		[RADIO_GUIDE_TEXT_FREQ_STEP_MENU] = "Details",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_PTT] = "Stops; PTT again",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_ALTERNATE] = "Alternates A/B",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_DISPLAY] = "A/B frequencies",
		[RADIO_GUIDE_TEXT_DUAL_WATCH_CONFIG] = "Tune VFO A & B",
		[RADIO_GUIDE_TEXT_SCAN_FREQ_STEP] = "VFO Step Freq",
		[RADIO_GUIDE_TEXT_SCAN_DEFAULT_LIMITS] = "RX to RX+1MHz",
		[RADIO_GUIDE_TEXT_SCAN_CHANNEL_FLAGS] = "Zone/All Skip",
		[RADIO_GUIDE_TEXT_SIDE_REPEAT_PROMPT] = "Repeat prompt",
		[RADIO_GUIDE_TEXT_SIDE_ADOPT_CALLER] = "Use caller data",
		[RADIO_GUIDE_TEXT_APRS_RX_VIEW] = "Views / entries",
		[RADIO_GUIDE_TEXT_APRS_MESSAGES] = "New / reply",
		[RADIO_GUIDE_TEXT_APRS_OPTIONS] = "Mode/comment",
		[RADIO_GUIDE_TEXT_APRS_CHANNEL_CONFIG] = "Channel APRS cfg",
		[RADIO_GUIDE_TEXT_APRS_POSITION] = "GPS/fixed pos.",
		[RADIO_GUIDE_TEXT_APRS_REPLIES] = "Edit canned text",
		[RADIO_GUIDE_TEXT_APRS_QUICKKEY] = "Assign APRS RX",
		[RADIO_GUIDE_TEXT_SCOPE_CENTER] = "Center: VFO step",
		[RADIO_GUIDE_TEXT_SCOPE_SPAN] = "Sweep span",
		[RADIO_GUIDE_TEXT_DMR_INPUTS] = "TG/PC/Contact",
		[RADIO_GUIDE_TEXT_DMR_APPLY] = "Apply temp ID",
		[RADIO_GUIDE_TEXT_DMR_RESTORE] = "Restore TG",
		[RADIO_GUIDE_TEXT_DMR_CC_PATH] = "Details > DMR CC",
		[RADIO_GUIDE_TEXT_SCOPE_NOISE_FLOOR] = "RSSI floor",
		[RADIO_GUIDE_TEXT_THEME_LONG_RESET] = "Long: reset",
		[RADIO_GUIDE_TEXT_QUICKKEYS_SETUP_PREFIX] = "EDIT: OPTIONS >",
		[RADIO_GUIDE_TEXT_QUICKKEYS_SETUP_SUFFIX] = " QUICKKEYS",
};


#define HELP_ROW_HEIGHT  FONT_SIZE_1_HEIGHT
#define HELP_FOOTER_H    17
#define HELP_KEY_X       3
#define HELP_TEXT_X      64
#define HELP_INDEX_CURSOR_X 3
#define HELP_INDEX_NUMBER_X 13
#define HELP_INDEX_TITLE_X  28
#define HELP_INDEX_TITLE_BUFFER_SIZE (((DISPLAY_SIZE_X - HELP_INDEX_TITLE_X) / HELP_FONT_1_WIDTH) + 1U)
#define HELP_QUICKKEY_TEXT_X 48
#define HELP_QUICKKEY_DESCRIPTION_BUFFER_SIZE 64
#define HELP_FONT_1_WIDTH 6
#define HELP_QUICKKEY_SLOT_COUNT 10U
#define ARRAY_COUNT(a)   (sizeof(a) / sizeof((a)[0]))

typedef enum
{
	GUIDE_KEY_GREEN = 0,
	GUIDE_KEY_RED,
	GUIDE_KEY_SK1_1,
	GUIDE_KEY_SK1_2,
	GUIDE_KEY_SK1_4,
	GUIDE_KEY_SK1_5,
	GUIDE_KEY_SK1_9,
	GUIDE_KEY_SK1_RED,
	GUIDE_KEY_SK1_GREEN,
	GUIDE_KEY_SK2_GREEN,
	GUIDE_KEY_LONG_HASH,
	GUIDE_KEY_FRONT_UP_DOWN,
	GUIDE_KEY_LONG_0,
	GUIDE_KEY_EXTRA_LONG_SK1,
	GUIDE_KEY_HOLD_SK1,
	GUIDE_KEY_EXTRA_LONG_SK2,
	GUIDE_KEY_STAR_FM,
	GUIDE_KEY_STAR_DMR,
	GUIDE_KEY_LONG_STAR,
	GUIDE_KEY_MENU_STAR,
	GUIDE_KEY_MENU_HASH,
	GUIDE_KEY_SK2_STAR,
	GUIDE_KEY_LONG_FRONT_UP,
	GUIDE_KEY_SK2_KNOB,
	GUIDE_KEY_SK1_KNOB,
	GUIDE_KEY_SECTION_HEADER,
	GUIDE_KEY_NUMBERS,
	GUIDE_KEY_SCOPE_STAR,
	GUIDE_KEY_SCOPE_SK1_0,
	GUIDE_KEY_SCOPE_SK1_3,
	GUIDE_KEY_HASH_SK2_HASH,
	GUIDE_KEY_SK2_RED,
	GUIDE_KEY_LONG_GREEN,
	GUIDE_KEY_KNOB,
	GUIDE_KEY_SCAN_UP_KNOB,
	GUIDE_KEY_FRONT_DOWN,
	GUIDE_KEY_SCAN_STAR,
	GUIDE_KEY_OTHER,
	GUIDE_KEY_SK2,
	GUIDE_KEY_SCAN_SIGNAL,
	GUIDE_KEY_GROUP,
	GUIDE_KEY_UP_DN_FM,
	GUIDE_KEY_OTHER_KEY,
	GUIDE_KEY_UP_DN_DMR,
	GUIDE_KEY_SK2_UP_DOWN,
	GUIDE_KEY_LONG_RED,
	GUIDE_KEY_LONG_FRONT_DOWN,
	GUIDE_KEY_SKIP_FLAGS,
	GUIDE_KEY_DEFAULT_LIMITS,
	GUIDE_KEY_SCAN_STEP,
	GUIDE_KEY_DUAL_CONFIG,
	GUIDE_KEY_QUICK_MENU,
	GUIDE_KEY_DUAL_DISPLAY,
	GUIDE_KEY_DUAL_RECEIVE,
	GUIDE_KEY_DUAL_PTT,
	GUIDE_KEY_SHORT_SK1,
	GUIDE_KEY_SHORT_SK2,
	GUIDE_KEY_MAIN_MENU,
	GUIDE_KEY_APRS_VIEW,
	GUIDE_KEY_MESSAGES,
	GUIDE_KEY_OPTIONS,
	GUIDE_KEY_CHANNEL,
	GUIDE_KEY_GPS_FIX,
	GUIDE_KEY_REPLIES,
	GUIDE_KEY_QUICKKEY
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

static radioGuideNavigationState_t guideNavigation;
static radioGuideContext_t requestedGuideContext = RADIO_GUIDE_CONTEXT_AUTOMATIC;
static const radioGuideKeyMap_t guideKeyMap =
{
	.red = KEY_RED,
	.green = KEY_GREEN,
	.up = KEY_UP,
	.down = KEY_DOWN,
	.left = KEY_LEFT,
	.right = KEY_RIGHT,
	.frontUp = KEY_FRONT_UP,
	.frontDown = KEY_FRONT_DOWN,
	.rotaryIncrement = KEY_ROTARY_INCREMENT,
	.rotaryDecrement = KEY_ROTARY_DECREMENT,
	.digit0 = KEY_0,
	.digit1 = KEY_1,
	.eventUp = KEY_MOD_UP,
	.eventLong = KEY_MOD_LONG,
	.eventDown = KEY_MOD_DOWN,
	.eventPress = KEY_MOD_PRESS
};

static const guideLine_t channelShortcuts[] =
{
	{ GUIDE_KEY_KNOB, RADIO_GUIDE_TEXT_PREV_NEXT_CHANNEL },
	{ GUIDE_KEY_UP_DN_FM, RADIO_GUIDE_TEXT_FM_SQUELCH },
	{ GUIDE_KEY_UP_DN_DMR, RADIO_GUIDE_TEXT_DMR_TG },
	{ GUIDE_KEY_SK2_KNOB, RADIO_GUIDE_TEXT_PREV_NEXT_ZONE },
	{ GUIDE_KEY_NUMBERS, RADIO_GUIDE_TEXT_CHANNEL_NUMBER },
	{ GUIDE_KEY_GREEN, RADIO_GUIDE_TEXT_CONFIRM_CHANNEL },
	{ GUIDE_KEY_SK2_GREEN, RADIO_GUIDE_TEXT_CHANNEL_DETAILS },
	{ GUIDE_KEY_LONG_HASH, RADIO_GUIDE_TEXT_REVERSE_REPEATER },
	{ GUIDE_KEY_RED, RADIO_GUIDE_TEXT_TO_VFO },
	{ GUIDE_KEY_SK1_GREEN, RADIO_GUIDE_TEXT_QUICK_MENU },
	{ GUIDE_KEY_SK2_UP_DOWN, RADIO_GUIDE_TEXT_TX_POWER }
};

static const guideLine_t vfoShortcuts[] =
{
	{ GUIDE_KEY_KNOB, RADIO_GUIDE_TEXT_TUNE_FREQUENCY },
	{ GUIDE_KEY_SK2_KNOB, RADIO_GUIDE_TEXT_SELECT_RX_TX },
	{ GUIDE_KEY_NUMBERS, RADIO_GUIDE_TEXT_FREQUENCY },
	{ GUIDE_KEY_GREEN, RADIO_GUIDE_TEXT_CONFIRM_FREQUENCY },
	{ GUIDE_KEY_RED, RADIO_GUIDE_TEXT_TO_CHANNEL },
	{ GUIDE_KEY_LONG_RED, RADIO_GUIDE_TEXT_VFO_AB },
	{ GUIDE_KEY_UP_DN_FM, RADIO_GUIDE_TEXT_FM_SQUELCH },
	{ GUIDE_KEY_UP_DN_DMR, RADIO_GUIDE_TEXT_DMR_TG },
	{ GUIDE_KEY_SK2_UP_DOWN, RADIO_GUIDE_TEXT_TX_POWER },
	{ GUIDE_KEY_SK2_GREEN, RADIO_GUIDE_TEXT_FREQ_STEP_MENU },
	{ GUIDE_KEY_SK1_GREEN, RADIO_GUIDE_TEXT_QUICK_MENU }
};

static const guideLine_t modesLocksGuide[] =
{
	{ GUIDE_KEY_LONG_GREEN, RADIO_GUIDE_TEXT_SHORTCUT_HELP },
	{ GUIDE_KEY_LONG_0, RADIO_GUIDE_TEXT_GENERAL_MUTE },
	{ GUIDE_KEY_SK2_STAR, RADIO_GUIDE_TEXT_MODE_TOGGLE },
	{ GUIDE_KEY_STAR_FM, RADIO_GUIDE_TEXT_GENERAL_FM_FMN },
	{ GUIDE_KEY_STAR_DMR, RADIO_GUIDE_TEXT_GENERAL_TS_TOGGLE },
	{ GUIDE_KEY_LONG_STAR, RADIO_GUIDE_TEXT_GENERAL_TS_CLEAR },
	{ GUIDE_KEY_SK2_UP_DOWN, RADIO_GUIDE_TEXT_TX_POWER },
	{ GUIDE_KEY_MENU_STAR, RADIO_GUIDE_TEXT_GENERAL_LOCK_KEYPAD },
	{ GUIDE_KEY_MENU_HASH, RADIO_GUIDE_TEXT_GENERAL_LOCK_PTT },
	{ GUIDE_KEY_SK2_STAR, RADIO_GUIDE_TEXT_GENERAL_UNLOCK_KEYS },
	{ GUIDE_KEY_RED, RADIO_GUIDE_TEXT_CHANNEL_VFO }
};

static const guideLine_t channelScanGuide[] =
{
	{ GUIDE_KEY_LONG_FRONT_UP, RADIO_GUIDE_TEXT_SCAN_START },
	{ GUIDE_KEY_SCAN_UP_KNOB, RADIO_GUIDE_TEXT_SCAN_STEP_PAUSED },
	{ GUIDE_KEY_FRONT_DOWN, RADIO_GUIDE_TEXT_SCAN_REVERSE_MOVING },
	{ GUIDE_KEY_SCAN_STAR, RADIO_GUIDE_TEXT_SCAN_SKIP_CHANNEL },
	{ GUIDE_KEY_SCAN_SIGNAL, RADIO_GUIDE_TEXT_SCAN_SIGNAL_POLICY },
	{ GUIDE_KEY_SKIP_FLAGS, RADIO_GUIDE_TEXT_SCAN_CHANNEL_FLAGS },
	{ GUIDE_KEY_OTHER_KEY, RADIO_GUIDE_TEXT_SCAN_STOP_ACTIVE },
	{ GUIDE_KEY_SK2_UP_DOWN, RADIO_GUIDE_TEXT_SCAN_STOP_ACTIVE },
	{ GUIDE_KEY_SK2, RADIO_GUIDE_TEXT_SCAN_SK2_BACKLIGHT }
};

static const guideLine_t vfoScanGuide[] =
{
	{ GUIDE_KEY_LONG_FRONT_UP, RADIO_GUIDE_TEXT_SCAN_ENTER_SETUP },
	{ GUIDE_KEY_NUMBERS, RADIO_GUIDE_TEXT_SCAN_SET_LIMITS },
	{ GUIDE_KEY_GREEN, RADIO_GUIDE_TEXT_SCAN_PAD_LIMIT },
	{ GUIDE_KEY_DEFAULT_LIMITS, RADIO_GUIDE_TEXT_SCAN_DEFAULT_LIMITS },
	{ GUIDE_KEY_SCAN_STEP, RADIO_GUIDE_TEXT_SCAN_FREQ_STEP },
	{ GUIDE_KEY_SCAN_UP_KNOB, RADIO_GUIDE_TEXT_SCAN_STEP_RESUME },
	{ GUIDE_KEY_FRONT_DOWN, RADIO_GUIDE_TEXT_SCAN_REVERSE },
	{ GUIDE_KEY_SCAN_STAR, RADIO_GUIDE_TEXT_SCAN_SKIP_FREQUENCY },
	{ GUIDE_KEY_OTHER_KEY, RADIO_GUIDE_TEXT_SCAN_STOP_ACTIVE },
	{ GUIDE_KEY_LONG_FRONT_DOWN, RADIO_GUIDE_TEXT_SCAN_EXIT_SETUP },
	{ GUIDE_KEY_LONG_RED, RADIO_GUIDE_TEXT_VFO_AB }
};

static const guideLine_t dualWatchGuide[] =
{
	{ GUIDE_KEY_DUAL_CONFIG, RADIO_GUIDE_TEXT_DUAL_WATCH_CONFIG },
	{ GUIDE_KEY_LONG_RED, RADIO_GUIDE_TEXT_VFO_AB },
	{ GUIDE_KEY_SK1_GREEN, RADIO_GUIDE_TEXT_QUICK_MENU },
	{ GUIDE_KEY_QUICK_MENU, RADIO_GUIDE_TEXT_DUAL_WATCH_START },
	{ GUIDE_KEY_DUAL_DISPLAY, RADIO_GUIDE_TEXT_DUAL_WATCH_DISPLAY },
	{ GUIDE_KEY_DUAL_RECEIVE, RADIO_GUIDE_TEXT_DUAL_WATCH_ALTERNATE },
	{ GUIDE_KEY_DUAL_PTT, RADIO_GUIDE_TEXT_DUAL_WATCH_PTT },
	{ GUIDE_KEY_OTHER, RADIO_GUIDE_TEXT_SCAN_OTHER_STOP }
};

static const guideLine_t bandScopeGuide[] =
{
	{ GUIDE_KEY_LONG_HASH, RADIO_GUIDE_TEXT_SCOPE_START },
	{ GUIDE_KEY_SCOPE_STAR, RADIO_GUIDE_TEXT_SCOPE_BARS_WATERFALL },
	{ GUIDE_KEY_KNOB, RADIO_GUIDE_TEXT_SCOPE_CENTER },
	{ GUIDE_KEY_SK1_KNOB, RADIO_GUIDE_TEXT_SWEEP_RESOLUTION },
	{ GUIDE_KEY_SK2_KNOB, RADIO_GUIDE_TEXT_SCOPE_SPAN },
	{ GUIDE_KEY_FRONT_UP_DOWN, RADIO_GUIDE_TEXT_SCOPE_GAIN },
	{ GUIDE_KEY_SK2_UP_DOWN, RADIO_GUIDE_TEXT_SCOPE_NOISE_FLOOR },
	{ GUIDE_KEY_SCOPE_SK1_0, RADIO_GUIDE_TEXT_SCOPE_PEAK },
	{ GUIDE_KEY_SCOPE_SK1_3, RADIO_GUIDE_TEXT_SCOPE_NEXT_BAND },
	{ GUIDE_KEY_OTHER, RADIO_GUIDE_TEXT_SCAN_OTHER_STOP }
};

static const guideLine_t dmrGuide[] =
{
	{ GUIDE_KEY_SECTION_HEADER, RADIO_GUIDE_TEXT_DMR_GROUP_HEADER },
	{ GUIDE_KEY_FRONT_UP_DOWN, RADIO_GUIDE_TEXT_DMR_TG },
	{ GUIDE_KEY_GROUP, RADIO_GUIDE_TEXT_DMR_GROUP_LIMIT },
	{ GUIDE_KEY_HASH_SK2_HASH, RADIO_GUIDE_TEXT_DMR_INPUTS },
	{ GUIDE_KEY_GREEN, RADIO_GUIDE_TEXT_DMR_APPLY },
	{ GUIDE_KEY_SHORT_SK2, RADIO_GUIDE_TEXT_SIDE_ADOPT_CALLER },
	{ GUIDE_KEY_SK2_RED, RADIO_GUIDE_TEXT_DMR_RESTORE },
	{ GUIDE_KEY_SECTION_HEADER, RADIO_GUIDE_TEXT_DMR_SETTINGS_HEADER },
	{ GUIDE_KEY_STAR_DMR, RADIO_GUIDE_TEXT_GENERAL_TS_TOGGLE },
	{ GUIDE_KEY_LONG_STAR, RADIO_GUIDE_TEXT_GENERAL_TS_CLEAR },
	{ GUIDE_KEY_EXTRA_LONG_SK2, RADIO_GUIDE_TEXT_DMR_MONITOR },
	{ GUIDE_KEY_SK2_GREEN, RADIO_GUIDE_TEXT_DMR_CC_PATH }
};

static const guideLine_t sideKeyGuide[] =
{
	{ GUIDE_KEY_SHORT_SK1, RADIO_GUIDE_TEXT_SIDE_REPEAT_PROMPT },
	{ GUIDE_KEY_HOLD_SK1, RADIO_GUIDE_TEXT_SIDE_SHOW_DETAILS },
	{ GUIDE_KEY_EXTRA_LONG_SK1, RADIO_GUIDE_TEXT_SIDE_SPEAK_DETAILS },
	{ GUIDE_KEY_SHORT_SK2, RADIO_GUIDE_TEXT_SIDE_ADOPT_CALLER },
	{ GUIDE_KEY_EXTRA_LONG_SK2, RADIO_GUIDE_TEXT_SIDE_MONITOR },
	{ GUIDE_KEY_SK1_GREEN, RADIO_GUIDE_TEXT_QUICK_MENU },
	{ GUIDE_KEY_SK2_GREEN, RADIO_GUIDE_TEXT_CHANNEL_DETAILS },
	{ GUIDE_KEY_SK1_RED, RADIO_GUIDE_TEXT_DAY_NIGHT },
	{ GUIDE_KEY_SK1_RED, RADIO_GUIDE_TEXT_THEME_LONG_RESET },
	{ GUIDE_KEY_SK1_5, RADIO_GUIDE_TEXT_BLACKOUT },
	{ GUIDE_KEY_SK1_9, RADIO_GUIDE_TEXT_SOS_TWICE }
};

static const guideLine_t aprsGuide[] =
{
	{ GUIDE_KEY_SK1_1, RADIO_GUIDE_TEXT_APRS_ON_OFF },
	{ GUIDE_KEY_SK1_2, RADIO_GUIDE_TEXT_SEND_BEACON },
	{ GUIDE_KEY_SK1_4, RADIO_GUIDE_TEXT_APRS_RX_BACKGROUND },
	{ GUIDE_KEY_MAIN_MENU, RADIO_GUIDE_TEXT_APRS_RX_MENU },
	{ GUIDE_KEY_APRS_VIEW, RADIO_GUIDE_TEXT_APRS_RX_VIEW },
	{ GUIDE_KEY_MESSAGES, RADIO_GUIDE_TEXT_APRS_MESSAGES },
	{ GUIDE_KEY_OPTIONS, RADIO_GUIDE_TEXT_APRS_OPTIONS },
	{ GUIDE_KEY_CHANNEL, RADIO_GUIDE_TEXT_APRS_CHANNEL_CONFIG },
	{ GUIDE_KEY_GPS_FIX, RADIO_GUIDE_TEXT_APRS_POSITION },
	{ GUIDE_KEY_REPLIES, RADIO_GUIDE_TEXT_APRS_REPLIES },
	{ GUIDE_KEY_QUICKKEY, RADIO_GUIDE_TEXT_APRS_QUICKKEY }
};

static const guidePage_t guidePages[] =
{
	{ RADIO_GUIDE_TEXT_CHANNEL_TITLE, channelShortcuts, ARRAY_COUNT(channelShortcuts), false },
	{ RADIO_GUIDE_TEXT_VFO_TITLE, vfoShortcuts, ARRAY_COUNT(vfoShortcuts), false },
	{ RADIO_GUIDE_TEXT_MODES_LOCKS_TITLE, modesLocksGuide, ARRAY_COUNT(modesLocksGuide), false },
	{ RADIO_GUIDE_TEXT_CHANNEL_SCAN_TITLE, channelScanGuide, ARRAY_COUNT(channelScanGuide), false },
	{ RADIO_GUIDE_TEXT_VFO_SCAN_TITLE, vfoScanGuide, ARRAY_COUNT(vfoScanGuide), false },
	{ RADIO_GUIDE_TEXT_DUAL_WATCH_TITLE, dualWatchGuide, ARRAY_COUNT(dualWatchGuide), false },
	{ RADIO_GUIDE_TEXT_BAND_SCOPE_TITLE, bandScopeGuide, ARRAY_COUNT(bandScopeGuide), false },
	{ RADIO_GUIDE_TEXT_DMR_TITLE, dmrGuide, ARRAY_COUNT(dmrGuide), false },
	{ RADIO_GUIDE_TEXT_SIDE_KEYS_TITLE, sideKeyGuide, ARRAY_COUNT(sideKeyGuide), false },
	{ RADIO_GUIDE_TEXT_APRS_TITLE, aprsGuide, ARRAY_COUNT(aprsGuide), false },
	{ RADIO_GUIDE_TEXT_QUICKKEYS_TITLE, NULL, 12, true }
};

_Static_assert(ARRAY_COUNT(guidePages) == RADIO_GUIDE_PAGE_COUNT, "guide page indexes must match guidePages");

static const char *guideKeyLabel(guideKey_t key)
{
	switch (key)
	{
		case GUIDE_KEY_GREEN: return "GREEN";
		case GUIDE_KEY_RED: return "RED";
		case GUIDE_KEY_SK1_1: return "SK1+1";
		case GUIDE_KEY_SK1_2: return "SK1+2";
		case GUIDE_KEY_SK1_4: return "SK1+4";
		case GUIDE_KEY_SK1_5: return "SK1+5";
		case GUIDE_KEY_SK1_9: return "SK1+9";
		case GUIDE_KEY_SK1_RED: return "SK1+RED";
		case GUIDE_KEY_SK1_GREEN: return "SK1+GREEN";
		case GUIDE_KEY_SK2_GREEN: return "SK2+GREEN";
		case GUIDE_KEY_LONG_HASH: return "LONG #";
		case GUIDE_KEY_FRONT_UP_DOWN: return "UP/DN";
		case GUIDE_KEY_LONG_0: return "LONG 0";
		case GUIDE_KEY_EXTRA_LONG_SK1: return "XLONG SK1";
		case GUIDE_KEY_HOLD_SK1: return "HOLD SK1";
		case GUIDE_KEY_EXTRA_LONG_SK2: return "XLONG SK2";
		case GUIDE_KEY_STAR_FM: return "* FM";
		case GUIDE_KEY_STAR_DMR: return "* DMR";
		case GUIDE_KEY_LONG_STAR: return "LONG *";
		case GUIDE_KEY_MENU_STAR: return "MENU + *";
		case GUIDE_KEY_MENU_HASH: return "MENU + #";
		case GUIDE_KEY_SK2_STAR: return "SK2+*";
		case GUIDE_KEY_LONG_FRONT_UP: return "LONG UP";
		case GUIDE_KEY_LONG_FRONT_DOWN: return "LONG DN";
		case GUIDE_KEY_SK2_KNOB: return "SK2+KNOB";
		case GUIDE_KEY_SK1_KNOB: return "SK1+KNOB";
		case GUIDE_KEY_NUMBERS: return "NUMBERS";
		case GUIDE_KEY_SCOPE_STAR: return "*";
		case GUIDE_KEY_SCOPE_SK1_0: return "SK1+0";
		case GUIDE_KEY_SCOPE_SK1_3: return "SK1+3";
		case GUIDE_KEY_HASH_SK2_HASH: return "# / SK2+#";
		case GUIDE_KEY_SK2_RED: return "SK2+RED";
		case GUIDE_KEY_LONG_GREEN: return "LONG GREEN";
		case GUIDE_KEY_KNOB: return "KNOB";
		case GUIDE_KEY_SCAN_UP_KNOB: return "UP/CW KNOB";
		case GUIDE_KEY_FRONT_DOWN: return "DN";
		case GUIDE_KEY_SCAN_STAR: return "* PAUSED";
		case GUIDE_KEY_OTHER: return "OTHER KEY";
		case GUIDE_KEY_SK2: return "SK2";
		case GUIDE_KEY_SCAN_SIGNAL: return "SIGNAL";
		case GUIDE_KEY_GROUP: return "GROUP";
		case GUIDE_KEY_UP_DN_FM: return "UP/DN FM";
		case GUIDE_KEY_OTHER_KEY: return "OTHER KEY";
		case GUIDE_KEY_UP_DN_DMR: return "UP/DN DMR";
		case GUIDE_KEY_SK2_UP_DOWN: return "SK2+UP/DN";
		case GUIDE_KEY_LONG_RED: return "LONG RED";
		case GUIDE_KEY_SKIP_FLAGS: return "SKIP";
		case GUIDE_KEY_DEFAULT_LIMITS: return "DEFAULT";
		case GUIDE_KEY_SCAN_STEP: return "STEP";
		case GUIDE_KEY_DUAL_CONFIG: return "SETUP";
		case GUIDE_KEY_QUICK_MENU: return "MENU";
		case GUIDE_KEY_DUAL_DISPLAY: return "DISPLAY";
		case GUIDE_KEY_DUAL_RECEIVE: return "RECEIVE";
		case GUIDE_KEY_DUAL_PTT: return "PTT";
		case GUIDE_KEY_SHORT_SK1: return "SHORT SK1";
		case GUIDE_KEY_SHORT_SK2: return "SHORT SK2";
		case GUIDE_KEY_MAIN_MENU: return "MAIN MENU";
		case GUIDE_KEY_APRS_VIEW: return "# / UP/DN";
		case GUIDE_KEY_MESSAGES: return "1 / GREEN";
		case GUIDE_KEY_OPTIONS: return "OPTIONS";
		case GUIDE_KEY_CHANNEL: return "CHANNEL";
		case GUIDE_KEY_GPS_FIX: return "GPS / FIX";
		case GUIDE_KEY_REPLIES: return "REPLIES";
		case GUIDE_KEY_QUICKKEY: return "QUICKKEY";
		default: return "";
	}
}

static void radioGuideApplyTheme(themeItem_t fgItem, themeItem_t bgItem, const uint16_t *nightThemeItems)
{
	if (nightThemeItems != NULL)
	{
		displaySetForegroundAndBackgroundColours(nightThemeItems[fgItem], nightThemeItems[bgItem]);
	}
	else
	{
		displayThemeApply(fgItem, bgItem);
	}
}

static void radioGuideUppercase(char *text)
{
	for (char *c = text; *c != '\0'; c++)
	{
		*c = (char)toupper((unsigned char)*c);
	}
}

static void radioGuideDrawNightTitle(const char *title, const uint16_t *nightThemeItems)
{
	char titleBuffer[SCREEN_LINE_BUFFER_SIZE + 1];
	snprintf(titleBuffer, sizeof(titleBuffer), "%s", title);
	radioGuideUppercase(titleBuffer);

	size_t maxChars = (size_t)((DISPLAY_SIZE_X - 8) / 8);
	if (strlen(titleBuffer) > maxChars)
	{
		titleBuffer[maxChars] = '\0';
	}

	radioGuideApplyTheme(THEME_ITEM_BG_MENU_NAME, THEME_ITEM_BG, nightThemeItems);
	displayFillRect(0, 0, DISPLAY_SIZE_X, MENU_HEADER_HEIGHT, false);
	radioGuideApplyTheme(THEME_ITEM_FG_RSSI_BAR, THEME_ITEM_BG, nightThemeItems);
	displayFillRect(0, 0, 3, (MENU_HEADER_HEIGHT - 1), false);
	radioGuideApplyTheme(THEME_ITEM_FG_DECORATION, THEME_ITEM_BG, nightThemeItems);
	displayDrawFastHLine(0, (MENU_HEADER_HEIGHT - 1), DISPLAY_SIZE_X, true);
	radioGuideApplyTheme(THEME_ITEM_FG_MENU_NAME, THEME_ITEM_BG, nightThemeItems);
	displayPrintCore(7, 3, titleBuffer, FONT_SIZE_2, TEXT_ALIGN_LEFT, false);
}

static void radioGuideClipQuickkeyDescription(char *description, size_t bufferSize)
{
	const size_t maxChars = ((DISPLAY_SIZE_X - HELP_QUICKKEY_TEXT_X) / HELP_FONT_1_WIDTH);
	size_t descriptionLength = strlen(description);

	if (descriptionLength <= maxChars)
	{
		return;
	}

	// Preserve menu entry/function suffixes when clipping a long localized title.
	size_t digitEnd = descriptionLength;
	if ((digitEnd > 0) && ((description[digitEnd - 1] == '<') || (description[digitEnd - 1] == '>')))
	{
		digitEnd--;
		if ((digitEnd > 0) && (description[digitEnd - 1] == ' '))
		{
			digitEnd--;
		}
	}
	size_t suffixStart = digitEnd;
	while ((suffixStart > 0) && isdigit((unsigned char)description[suffixStart - 1]))
	{
		suffixStart--;
	}
	if ((suffixStart < digitEnd) && (suffixStart > 0) && (description[suffixStart - 1] == 'F') &&
			(suffixStart > 1) && (description[suffixStart - 2] == ' '))
	{
		suffixStart -= 2;
		size_t entryEnd = suffixStart;
		while ((entryEnd > 0) && isdigit((unsigned char)description[entryEnd - 1]))
		{
			entryEnd--;
		}
		if ((entryEnd < suffixStart) && (entryEnd > 0) && (description[entryEnd - 1] == ' '))
		{
			suffixStart = entryEnd - 1;
		}
	}
	else if ((suffixStart < digitEnd) && (suffixStart > 0) && (description[suffixStart - 1] == ' '))
	{
		suffixStart--;
	}
	else
	{
		suffixStart = descriptionLength;
	}

	size_t suffixLength = descriptionLength - suffixStart;
	if ((suffixLength > 0) && (suffixLength + 3 <= maxChars))
	{
		size_t prefixLength = maxChars - suffixLength - 3;
		if (maxChars < bufferSize)
		{
			memmove(description + prefixLength + 3, description + suffixStart, suffixLength + 1);
			description[prefixLength] = '.';
			description[prefixLength + 1] = '.';
			description[prefixLength + 2] = '.';
		}
	}
	else if (maxChars < bufferSize)
	{
		description[maxChars - 3] = '.';
		description[maxChars - 2] = '.';
		description[maxChars - 1] = '.';
		description[maxChars] = '\0';
	}
}

static void radioGuideDraw(void)
{
	const guidePage_t *page = &guidePages[guideNavigation.pageIndex];
	const char *title = (guideNavigation.showingIndex ? currentLanguage->radio_guide : radioGuideText[page->title]);
	const uint16_t *nightThemeItems = NULL;
#if defined(HAS_EMCOM_UI)
	uint16_t emcomNightThemeItems[THEME_ITEM_MAX];
	if (emcomStyleEnabled() && (DAYTIME_CURRENT == NIGHT))
	{
		emcomThemePreset(true, emcomNightThemeItems);
		nightThemeItems = emcomNightThemeItems;
	}
#endif

	radioGuideApplyTheme(THEME_ITEM_FG_DEFAULT, THEME_ITEM_BG, nightThemeItems);
	displayClearBuf();
	if (nightThemeItems != NULL)
	{
		radioGuideDrawNightTitle(title, nightThemeItems);
	}
	else
	{
		menuDisplayTitle(title);
	}
	radioGuideApplyTheme(THEME_ITEM_FG_DEFAULT, THEME_ITEM_BG, nightThemeItems);

	if (guideNavigation.showingIndex)
	{
		for (uint8_t row = 0; row < ARRAY_COUNT(guidePages); row++)
		{
			int16_t y = (MENU_HEADER_HEIGHT + 1 + (row * HELP_ROW_HEIGHT));
			char number[4];
			snprintf(number, sizeof(number), "%u", (unsigned int)(row + 1));

			if (row == guideNavigation.pageIndex)
			{
				radioGuideApplyTheme(THEME_ITEM_FG_DECORATION, THEME_ITEM_BG, nightThemeItems);
				displayPrintCore(HELP_INDEX_CURSOR_X, y, ">", FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
			}

			radioGuideApplyTheme(THEME_ITEM_FG_DEFAULT, THEME_ITEM_BG, nightThemeItems);
			displayPrintCore(HELP_INDEX_NUMBER_X, y, number, FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
			char topicTitle[HELP_INDEX_TITLE_BUFFER_SIZE];
			if (row == RADIO_GUIDE_PAGE_QUICKKEYS)
			{
				snprintf(topicTitle, sizeof(topicTitle), "%s (LONG 0)",
						radioGuideText[guidePages[row].title]);
			}
			else
			{
				snprintf(topicTitle, sizeof(topicTitle), "%s", radioGuideText[guidePages[row].title]);
			}
			radioGuideUppercase(topicTitle);
			displayPrintCore(HELP_INDEX_TITLE_X, y, topicTitle, FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
		}
	}
	else
	{
		for (uint8_t row = 0; row < page->rowCount; row++)
		{
			int16_t y = (MENU_HEADER_HEIGHT + 1 + (row * HELP_ROW_HEIGHT));

			if (page->quickkeyAssignments)
			{
				if (row < HELP_QUICKKEY_SLOT_COUNT)
				{
					char keyLabel[8];
					char description[HELP_QUICKKEY_DESCRIPTION_BUFFER_SIZE];

					snprintf(keyLabel, sizeof(keyLabel), "SK2+%u", (unsigned int)row);
					quickkeyGetSlotDescription(row, description, sizeof(description));
					radioGuideClipQuickkeyDescription(description, sizeof(description));
					displayPrintCore(HELP_KEY_X, y, keyLabel, FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
					displayPrintCore(HELP_QUICKKEY_TEXT_X, y, description, FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
				}
				else if (row == (HELP_QUICKKEY_SLOT_COUNT + 1U))
				{
					char setupText[LANGUAGE_TEXTS_LENGTH * 2];
					snprintf(setupText, sizeof(setupText), "%s%s",
							radioGuideText[RADIO_GUIDE_TEXT_QUICKKEYS_SETUP_PREFIX],
							radioGuideText[RADIO_GUIDE_TEXT_QUICKKEYS_SETUP_SUFFIX]);
					displayPrintCore(0, y, setupText, FONT_SIZE_1, TEXT_ALIGN_CENTER, false);
				}

				// Row HELP_QUICKKEY_SLOT_COUNT is intentionally blank as a spacer.
				continue;
			}

			const guideLine_t *line = &page->rows[row];
			if (line->key == GUIDE_KEY_SECTION_HEADER)
			{
				char sectionTitle[LANGUAGE_TEXTS_LENGTH];
				snprintf(sectionTitle, sizeof(sectionTitle), "%s", radioGuideText[line->text]);
				radioGuideUppercase(sectionTitle);
				radioGuideApplyTheme(THEME_ITEM_FG_DEFAULT, THEME_ITEM_BG, nightThemeItems);
				displayPrintCore(0, y, sectionTitle, FONT_SIZE_1_BOLD, TEXT_ALIGN_CENTER, false);
				radioGuideApplyTheme(THEME_ITEM_FG_DECORATION, THEME_ITEM_BG, nightThemeItems);
				displayDrawFastHLine(HELP_KEY_X, (y + HELP_ROW_HEIGHT - 1), (DISPLAY_SIZE_X - (HELP_KEY_X * 2)), true);
				radioGuideApplyTheme(THEME_ITEM_FG_DEFAULT, THEME_ITEM_BG, nightThemeItems);
			}
			else
			{
				radioGuideApplyTheme(THEME_ITEM_FG_DEFAULT, THEME_ITEM_BG, nightThemeItems);
				displayPrintCore(HELP_KEY_X, y, guideKeyLabel(line->key), FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
				displayPrintCore(HELP_TEXT_X, y, radioGuideText[line->text], FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
			}
		}
	}

	int16_t footerY = (DISPLAY_SIZE_Y - HELP_FOOTER_H);
	char footerFirstLine[40];
	char footerSecondLine[40];
	radioGuideGreenAction_t greenAction = radioGuideNavigationGreenAction(&guideNavigation);
	radioGuideTextIndex_t greenText = (greenAction == RADIO_GUIDE_GREEN_ACTION_OPEN) ?
			RADIO_GUIDE_TEXT_GUIDE_OPEN : RADIO_GUIDE_TEXT_GUIDE_INDEX;
	if (guideNavigation.showingIndex)
	{
		snprintf(footerFirstLine, sizeof(footerFirstLine), "UP/DN/KNOB:%s 1-0:%s",
				radioGuideText[RADIO_GUIDE_TEXT_GUIDE_MOVE],
				radioGuideText[RADIO_GUIDE_TEXT_GUIDE_OPEN]);
	}
	else
	{
		snprintf(footerFirstLine, sizeof(footerFirstLine), "UP/DN/KNOB:%s",
				radioGuideText[RADIO_GUIDE_TEXT_PAGE_NAVIGATION]);
	}
	snprintf(footerSecondLine, sizeof(footerSecondLine), "GREEN:%s RED:%s",
			radioGuideText[greenText],
			radioGuideText[RADIO_GUIDE_TEXT_EXIT]);
	radioGuideApplyTheme(THEME_ITEM_BG_HEADER_TEXT, THEME_ITEM_BG, nightThemeItems);
	displayFillRect(0, footerY, DISPLAY_SIZE_X, HELP_FOOTER_H, false);
	radioGuideApplyTheme(THEME_ITEM_FG_HEADER_TEXT, THEME_ITEM_BG_HEADER_TEXT, nightThemeItems);
	displayPrintCore(2, footerY + 1, footerFirstLine, FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
	displayPrintCore(2, footerY + 9, footerSecondLine, FONT_SIZE_1, TEXT_ALIGN_LEFT, false);
	displayThemeResetToDefault();
	displayRender();
}

void menuShortcutHelpSetContext(radioGuideContext_t context)
{
	requestedGuideContext = context;
}

menuStatus_t menuShortcutHelp(uiEvent_t *ev, bool isFirstRun)
{
	if (isFirstRun)
	{
		int parentMenu = menuSystemGetPreviousMenuNumber();
		radioGuideContext_t context = requestedGuideContext;
		menuDataGlobal.numItems = 0;
		requestedGuideContext = RADIO_GUIDE_CONTEXT_AUTOMATIC;
		radioGuideNavigationInitialize(&guideNavigation, parentMenu, context,
				UI_CHANNEL_MODE, UI_VFO_MODE);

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
			radioGuideNavigationAction_t action = radioGuideNavigationHandleKey(&guideNavigation,
					&guideKeyMap, ev->keys.key, ev->keys.event);
			if (action == RADIO_GUIDE_NAVIGATION_EXIT)
			{
				menuSystemPopPreviousMenu();
			}
			else if (action == RADIO_GUIDE_NAVIGATION_REDRAW)
			{
				radioGuideDraw();
			}
		}
	}

	return MENU_STATUS_SUCCESS;
}

#endif
