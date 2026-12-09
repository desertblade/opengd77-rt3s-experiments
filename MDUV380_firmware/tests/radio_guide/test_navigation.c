#include <assert.h>
#include <stdio.h>

#include "user_interface/radioGuideNavigation.h"

enum
{
	TEST_MENU_CHANNEL = 1,
	TEST_MENU_VFO = 2,
	TEST_MENU_MAIN = 3,
	TEST_KEY_RED = 10,
	TEST_KEY_GREEN = 11,
	TEST_KEY_UP = 12,
	TEST_KEY_DOWN = 13,
	TEST_KEY_LEFT = 14,
	TEST_KEY_RIGHT = 15,
	TEST_KEY_FRONT_UP = 16,
	TEST_KEY_FRONT_DOWN = 17,
	TEST_KEY_ROTARY_INC = 18,
	TEST_KEY_ROTARY_DEC = 19
};

enum
{
	TEST_EVENT_DOWN = 0x01,
	TEST_EVENT_UP = 0x02,
	TEST_EVENT_LONG = 0x04,
	TEST_EVENT_PRESS = 0x08
};

static const radioGuideKeyMap_t keys =
{
	.red = TEST_KEY_RED,
	.green = TEST_KEY_GREEN,
	.up = TEST_KEY_UP,
	.down = TEST_KEY_DOWN,
	.left = TEST_KEY_LEFT,
	.right = TEST_KEY_RIGHT,
	.frontUp = TEST_KEY_FRONT_UP,
	.frontDown = TEST_KEY_FRONT_DOWN,
	.rotaryIncrement = TEST_KEY_ROTARY_INC,
	.rotaryDecrement = TEST_KEY_ROTARY_DEC,
	.digit0 = '0',
	.digit1 = '1',
	.eventUp = TEST_EVENT_UP,
	.eventLong = TEST_EVENT_LONG,
	.eventDown = TEST_EVENT_DOWN,
	.eventPress = TEST_EVENT_PRESS
};

static radioGuideNavigationAction_t press(radioGuideNavigationState_t *state, int key)
{
	return radioGuideNavigationHandleKey(state, &keys, key, TEST_EVENT_UP);
}

static void test_initial_context_and_parent_return(void)
{
	radioGuideNavigationState_t state;

	radioGuideNavigationInitialize(&state, TEST_MENU_CHANNEL, RADIO_GUIDE_CONTEXT_AUTOMATIC,
			TEST_MENU_CHANNEL, TEST_MENU_VFO);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_CHANNEL);
	assert(!state.showingIndex);
	assert(state.parentMenu == TEST_MENU_CHANNEL);
	assert(press(&state, TEST_KEY_RED) == RADIO_GUIDE_NAVIGATION_EXIT);
	assert(state.parentMenu == TEST_MENU_CHANNEL);
	radioGuideNavigationInitialize(&state, TEST_MENU_CHANNEL, RADIO_GUIDE_CONTEXT_CHANNEL,
			TEST_MENU_CHANNEL, TEST_MENU_VFO);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_CHANNEL);
	assert(!state.showingIndex);

	radioGuideNavigationInitialize(&state, TEST_MENU_VFO, RADIO_GUIDE_CONTEXT_AUTOMATIC,
			TEST_MENU_CHANNEL, TEST_MENU_VFO);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_VFO);
	assert(!state.showingIndex);
	radioGuideNavigationInitialize(&state, TEST_MENU_VFO, RADIO_GUIDE_CONTEXT_VFO,
			TEST_MENU_CHANNEL, TEST_MENU_VFO);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_VFO);
	assert(!state.showingIndex);

	radioGuideNavigationInitialize(&state, TEST_MENU_VFO, RADIO_GUIDE_CONTEXT_VFO_SCAN,
			TEST_MENU_CHANNEL, TEST_MENU_VFO);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_VFO_SCAN);
	assert(!state.showingIndex);
	assert(press(&state, TEST_KEY_RED) == RADIO_GUIDE_NAVIGATION_EXIT);
	assert(state.parentMenu == TEST_MENU_VFO);

	radioGuideNavigationInitialize(&state, TEST_MENU_CHANNEL, RADIO_GUIDE_CONTEXT_CHANNEL_SCAN,
			TEST_MENU_CHANNEL, TEST_MENU_VFO);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_CHANNEL_SCAN);
	assert(!state.showingIndex);

	radioGuideNavigationInitialize(&state, TEST_MENU_VFO, RADIO_GUIDE_CONTEXT_DUAL_WATCH,
			TEST_MENU_CHANNEL, TEST_MENU_VFO);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_DUAL_WATCH);
	assert(!state.showingIndex);

	radioGuideNavigationInitialize(&state, TEST_MENU_VFO, RADIO_GUIDE_CONTEXT_BAND_SCOPE,
			TEST_MENU_CHANNEL, TEST_MENU_VFO);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_BAND_SCOPE);
	assert(!state.showingIndex);

	radioGuideNavigationInitialize(&state, TEST_MENU_MAIN, RADIO_GUIDE_CONTEXT_INDEX,
			TEST_MENU_CHANNEL, TEST_MENU_VFO);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_MODES_LOCKS);
	assert(state.showingIndex);

	radioGuideNavigationInitialize(&state, TEST_MENU_MAIN, RADIO_GUIDE_CONTEXT_AUTOMATIC,
			TEST_MENU_CHANNEL, TEST_MENU_VFO);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_MODES_LOCKS);
	assert(state.showingIndex);
	assert(state.parentMenu == TEST_MENU_MAIN);
}

static void test_green_footer_action_tracks_screen(void)
{
	radioGuideNavigationState_t state;
	radioGuideNavigationInitialize(&state, TEST_MENU_MAIN, RADIO_GUIDE_CONTEXT_AUTOMATIC,
			TEST_MENU_CHANNEL, TEST_MENU_VFO);
	assert(radioGuideNavigationGreenAction(&state) == RADIO_GUIDE_GREEN_ACTION_OPEN);

	assert(press(&state, TEST_KEY_GREEN) == RADIO_GUIDE_NAVIGATION_REDRAW);
	assert(radioGuideNavigationGreenAction(&state) == RADIO_GUIDE_GREEN_ACTION_INDEX);
	assert(press(&state, TEST_KEY_GREEN) == RADIO_GUIDE_NAVIGATION_REDRAW);
	assert(radioGuideNavigationGreenAction(&state) == RADIO_GUIDE_GREEN_ACTION_OPEN);
}

static void test_shortcuts_wrap_and_numeric_topics(void)
{
	radioGuideNavigationState_t state;
	radioGuideNavigationInitialize(&state, TEST_MENU_MAIN, RADIO_GUIDE_CONTEXT_AUTOMATIC,
			TEST_MENU_CHANNEL, TEST_MENU_VFO);

	assert(press(&state, '1') == RADIO_GUIDE_NAVIGATION_REDRAW);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_CHANNEL);
	assert(!state.showingIndex);
	assert(press(&state, '0') == RADIO_GUIDE_NAVIGATION_NONE);

	assert(press(&state, TEST_KEY_GREEN) == RADIO_GUIDE_NAVIGATION_REDRAW);
	assert(state.showingIndex);
	assert(press(&state, '0') == RADIO_GUIDE_NAVIGATION_REDRAW);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_APRS);
	assert(!state.showingIndex);

	assert(press(&state, TEST_KEY_FRONT_DOWN) == RADIO_GUIDE_NAVIGATION_REDRAW);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_QUICKKEYS);
	assert(press(&state, TEST_KEY_ROTARY_INC) == RADIO_GUIDE_NAVIGATION_REDRAW);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_CHANNEL);
	assert(press(&state, TEST_KEY_FRONT_UP) == RADIO_GUIDE_NAVIGATION_REDRAW);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_QUICKKEYS);
	assert(press(&state, TEST_KEY_ROTARY_DEC) == RADIO_GUIDE_NAVIGATION_REDRAW);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_APRS);
	assert(press(&state, TEST_KEY_UP) == RADIO_GUIDE_NAVIGATION_REDRAW);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_SIDE_KEYS);
	assert(press(&state, TEST_KEY_DOWN) == RADIO_GUIDE_NAVIGATION_REDRAW);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_APRS);

	state.pageIndex = RADIO_GUIDE_PAGE_CHANNEL;
	assert(press(&state, TEST_KEY_LEFT) == RADIO_GUIDE_NAVIGATION_REDRAW);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_QUICKKEYS);
	assert(press(&state, TEST_KEY_RIGHT) == RADIO_GUIDE_NAVIGATION_REDRAW);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_CHANNEL);

	assert(press(&state, TEST_KEY_GREEN) == RADIO_GUIDE_NAVIGATION_REDRAW);
	assert(state.showingIndex);
	assert(press(&state, '9') == RADIO_GUIDE_NAVIGATION_REDRAW);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_SIDE_KEYS);
	assert(!state.showingIndex);
}

static void test_green_short_and_long_scan_events(void)
{
	bool greenPending = false;
	uint8_t initialPress = TEST_EVENT_DOWN | TEST_EVENT_PRESS;
	uint8_t shortRelease = TEST_EVENT_UP;
	uint8_t longDown = TEST_EVENT_DOWN | TEST_EVENT_LONG;

	assert(radioGuideScanHandleGreen(&greenPending, true, initialPress, TEST_EVENT_UP,
			TEST_EVENT_LONG, TEST_EVENT_DOWN, TEST_EVENT_PRESS) ==
			RADIO_GUIDE_SCAN_GREEN_DEFER);
	assert(greenPending);
	assert(radioGuideScanHandleGreen(&greenPending, true, shortRelease, TEST_EVENT_UP,
			TEST_EVENT_LONG, TEST_EVENT_DOWN, TEST_EVENT_PRESS) ==
			RADIO_GUIDE_SCAN_GREEN_STOP);
	assert(!greenPending);

	assert(radioGuideScanHandleGreen(&greenPending, true, initialPress, TEST_EVENT_UP,
			TEST_EVENT_LONG, TEST_EVENT_DOWN, TEST_EVENT_PRESS) ==
			RADIO_GUIDE_SCAN_GREEN_DEFER);
	assert(radioGuideScanHandleGreen(&greenPending, true, longDown, TEST_EVENT_UP,
			TEST_EVENT_LONG, TEST_EVENT_DOWN, TEST_EVENT_PRESS) ==
			RADIO_GUIDE_SCAN_GREEN_STOP_AND_OPEN_GUIDE);
	assert(!greenPending);
	assert(radioGuideScanHandleGreen(&greenPending, false, longDown, TEST_EVENT_UP,
			TEST_EVENT_LONG, TEST_EVENT_DOWN, TEST_EVENT_PRESS) ==
			RADIO_GUIDE_SCAN_GREEN_OPEN_GUIDE);
}

static void test_scan_cleanup_and_ptt_while_guide_is_open(void)
{
	bool scanActive = true;
	bool scanSetupContext = true;
	bool greenPending = false;
	uint8_t initialPress = TEST_EVENT_DOWN | TEST_EVENT_PRESS;
	uint8_t longDown = TEST_EVENT_DOWN | TEST_EVENT_LONG;
	radioGuideScanGreenAction_t scanAction;

	assert(radioGuideScanHandleGreen(&greenPending, scanActive, initialPress, TEST_EVENT_UP,
			TEST_EVENT_LONG, TEST_EVENT_DOWN, TEST_EVENT_PRESS) ==
			RADIO_GUIDE_SCAN_GREEN_DEFER);
	scanAction = radioGuideScanHandleGreen(&greenPending, scanActive, longDown, TEST_EVENT_UP,
			TEST_EVENT_LONG, TEST_EVENT_DOWN, TEST_EVENT_PRESS);
	assert(scanAction == RADIO_GUIDE_SCAN_GREEN_STOP_AND_OPEN_GUIDE);
	if (scanAction == RADIO_GUIDE_SCAN_GREEN_STOP_AND_OPEN_GUIDE)
	{
		/* Firmware executes uiVFOModeStopScanning() before pushing the guide. */
		scanActive = false;
	}
	assert(!scanActive);
	assert(scanSetupContext);
	assert(radioGuidePttScanCleanup(scanActive, false, false) ==
			RADIO_GUIDE_SCAN_CLEANUP_NONE);
	assert(radioGuidePttScanCleanup(true, false, true) ==
			RADIO_GUIDE_SCAN_CLEANUP_VFO);
	assert(radioGuidePttScanCleanup(true, false, false) ==
			RADIO_GUIDE_SCAN_CLEANUP_CHANNEL);
}

static void test_quickkey_guide_is_read_only(void)
{
	radioGuideNavigationState_t state;
	enum { TEST_MENU_GUIDE = 4 };

	radioGuideNavigationInitialize(&state, TEST_MENU_MAIN, RADIO_GUIDE_CONTEXT_AUTOMATIC,
			TEST_MENU_CHANNEL, TEST_MENU_VFO);
	state.pageIndex = RADIO_GUIDE_PAGE_QUICKKEYS;
	state.showingIndex = false;

	assert(!radioGuideQuickkeyExecutionAllowed(TEST_MENU_GUIDE,
			TEST_MENU_CHANNEL, TEST_MENU_VFO));
	assert(radioGuideQuickkeyExecutionAllowed(TEST_MENU_CHANNEL,
			TEST_MENU_CHANNEL, TEST_MENU_VFO));
	assert(radioGuideQuickkeyExecutionAllowed(TEST_MENU_VFO,
			TEST_MENU_CHANNEL, TEST_MENU_VFO));
	assert(press(&state, '4') == RADIO_GUIDE_NAVIGATION_NONE);
	assert(state.pageIndex == RADIO_GUIDE_PAGE_QUICKKEYS);
	assert(!state.showingIndex);
	assert(press(&state, TEST_KEY_GREEN) == RADIO_GUIDE_NAVIGATION_REDRAW);
	assert(state.showingIndex);
}

int main(void)
{
	test_initial_context_and_parent_return();
	test_green_footer_action_tracks_screen();
	test_shortcuts_wrap_and_numeric_topics();
	test_green_short_and_long_scan_events();
	test_scan_cleanup_and_ptt_while_guide_is_open();
	test_quickkey_guide_is_read_only();
	puts("Radio Guide navigation tests passed.");
	return 0;
}
