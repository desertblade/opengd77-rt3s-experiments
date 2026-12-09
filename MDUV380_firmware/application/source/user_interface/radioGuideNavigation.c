#include "user_interface/radioGuideNavigation.h"

static bool isShortRelease(const radioGuideKeyMap_t *keyMap, uint8_t event)
{
	return ((event & (keyMap->eventUp | keyMap->eventLong)) == keyMap->eventUp);
}

static bool keyMatches(int key, int first, int second, int third)
{
	return (key == first) || (key == second) || (key == third);
}

void radioGuideNavigationInitialize(radioGuideNavigationState_t *state,
		int parentMenu, radioGuideContext_t context, int channelMenu, int vfoMenu)
{
	state->parentMenu = parentMenu;
	state->pageIndex = RADIO_GUIDE_PAGE_MODES_LOCKS;
	state->showingIndex = true;

	if (context == RADIO_GUIDE_CONTEXT_AUTOMATIC)
	{
		if (parentMenu == channelMenu)
		{
			context = RADIO_GUIDE_CONTEXT_CHANNEL;
		}
		else if (parentMenu == vfoMenu)
		{
			context = RADIO_GUIDE_CONTEXT_VFO;
		}
	}

	switch (context)
	{
		case RADIO_GUIDE_CONTEXT_CHANNEL:
			state->pageIndex = RADIO_GUIDE_PAGE_CHANNEL;
			state->showingIndex = false;
			break;
		case RADIO_GUIDE_CONTEXT_CHANNEL_SCAN:
			state->pageIndex = RADIO_GUIDE_PAGE_CHANNEL_SCAN;
			state->showingIndex = false;
			break;
		case RADIO_GUIDE_CONTEXT_VFO:
			state->pageIndex = RADIO_GUIDE_PAGE_VFO;
			state->showingIndex = false;
			break;
		case RADIO_GUIDE_CONTEXT_VFO_SCAN:
			state->pageIndex = RADIO_GUIDE_PAGE_VFO_SCAN;
			state->showingIndex = false;
			break;
		case RADIO_GUIDE_CONTEXT_DUAL_WATCH:
			state->pageIndex = RADIO_GUIDE_PAGE_DUAL_WATCH;
			state->showingIndex = false;
			break;
		case RADIO_GUIDE_CONTEXT_BAND_SCOPE:
			state->pageIndex = RADIO_GUIDE_PAGE_BAND_SCOPE;
			state->showingIndex = false;
			break;
		case RADIO_GUIDE_CONTEXT_AUTOMATIC:
		case RADIO_GUIDE_CONTEXT_INDEX:
		default:
			break;
	}
}

radioGuideNavigationAction_t radioGuideNavigationHandleKey(radioGuideNavigationState_t *state,
		const radioGuideKeyMap_t *keyMap, int key, uint8_t event)
{
	if (state->showingIndex && (key == keyMap->digit0) && ((event & keyMap->eventLong) != 0U))
	{
		state->pageIndex = RADIO_GUIDE_PAGE_QUICKKEYS;
		state->showingIndex = false;
		return RADIO_GUIDE_NAVIGATION_REDRAW;
	}

	if (!isShortRelease(keyMap, event))
	{
		return RADIO_GUIDE_NAVIGATION_NONE;
	}

	if (key == keyMap->red)
	{
		return RADIO_GUIDE_NAVIGATION_EXIT;
	}

	if (key == keyMap->green)
	{
		state->showingIndex = !state->showingIndex;
		return RADIO_GUIDE_NAVIGATION_REDRAW;
	}

	if (keyMatches(key, keyMap->down, keyMap->right, keyMap->rotaryIncrement) ||
			key == keyMap->frontDown)
	{
		state->pageIndex = (uint8_t)((state->pageIndex + 1U) % RADIO_GUIDE_PAGE_COUNT);
		return RADIO_GUIDE_NAVIGATION_REDRAW;
	}

	if (keyMatches(key, keyMap->up, keyMap->left, keyMap->rotaryDecrement) ||
			key == keyMap->frontUp)
	{
		state->pageIndex = (uint8_t)((state->pageIndex == 0U) ?
				(RADIO_GUIDE_PAGE_COUNT - 1U) : (state->pageIndex - 1U));
		return RADIO_GUIDE_NAVIGATION_REDRAW;
	}

	if (state->showingIndex)
	{
		uint8_t topic;
		if (key == keyMap->digit0)
		{
			topic = 9U;
		}
		else if ((key >= keyMap->digit1) && (key <= (keyMap->digit1 + 8)))
		{
			topic = (uint8_t)(key - keyMap->digit1);
		}
		else
		{
			return RADIO_GUIDE_NAVIGATION_NONE;
		}

		state->pageIndex = topic;
		state->showingIndex = false;
		return RADIO_GUIDE_NAVIGATION_REDRAW;
	}

	return RADIO_GUIDE_NAVIGATION_NONE;
}

radioGuideGreenAction_t radioGuideNavigationGreenAction(const radioGuideNavigationState_t *state)
{
	return state->showingIndex ? RADIO_GUIDE_GREEN_ACTION_OPEN : RADIO_GUIDE_GREEN_ACTION_INDEX;
}

radioGuideScanGreenAction_t radioGuideScanHandleGreen(radioGuideGreenGesture_t *gesture,
		bool scanActive, radioGuideContext_t currentContext, uint8_t event,
		uint8_t eventUp, uint8_t eventLong, uint8_t eventDown, uint8_t eventPress)
{
	bool isDown = ((event & eventDown) != 0U);
	bool isPress = ((event & eventPress) != 0U);
	bool isLong = ((event & eventLong) != 0U);

	if (gesture->pending)
	{
		if ((event & (eventUp | eventLong)) == eventUp)
		{
			gesture->pending = false;
			return scanActive ? RADIO_GUIDE_SCAN_GREEN_STOP : RADIO_GUIDE_SCAN_GREEN_CONSUME;
		}

		if (isDown && isLong && !isPress)
		{
			gesture->pending = false;
			return scanActive ? RADIO_GUIDE_SCAN_GREEN_STOP_AND_OPEN_GUIDE : RADIO_GUIDE_SCAN_GREEN_OPEN_GUIDE;
		}

		return RADIO_GUIDE_SCAN_GREEN_NONE;
	}

	if (scanActive && isDown && isPress && !isLong)
	{
		gesture->pending = true;
		gesture->context = currentContext;
		return RADIO_GUIDE_SCAN_GREEN_DEFER;
	}

	if (isDown && isLong && !isPress)
	{
		gesture->context = currentContext;
		return scanActive ? RADIO_GUIDE_SCAN_GREEN_STOP_AND_OPEN_GUIDE : RADIO_GUIDE_SCAN_GREEN_OPEN_GUIDE;
	}

	return RADIO_GUIDE_SCAN_GREEN_NONE;
}

radioGuideScanCleanup_t radioGuidePttScanCleanup(bool scanActive, bool toneActive,
		bool currentMenuIsVFO)
{
	if (!scanActive && !toneActive)
	{
		return RADIO_GUIDE_SCAN_CLEANUP_NONE;
	}

	return currentMenuIsVFO ? RADIO_GUIDE_SCAN_CLEANUP_VFO : RADIO_GUIDE_SCAN_CLEANUP_CHANNEL;
}

bool radioGuideQuickkeyExecutionAllowed(int currentMenu, int channelMenu, int vfoMenu)
{
	return (currentMenu == channelMenu) || (currentMenu == vfoMenu);
}
