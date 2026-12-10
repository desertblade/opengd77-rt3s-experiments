#ifndef RADIO_GUIDE_NAVIGATION_H
#define RADIO_GUIDE_NAVIGATION_H

#include <stdbool.h>
#include <stdint.h>

#define RADIO_GUIDE_PAGE_COUNT 11U

typedef enum
{
	RADIO_GUIDE_PAGE_CHANNEL = 0,
	RADIO_GUIDE_PAGE_VFO,
	RADIO_GUIDE_PAGE_DMR,
	RADIO_GUIDE_PAGE_MODES_LOCKS,
	RADIO_GUIDE_PAGE_SIDE_KEYS,
	RADIO_GUIDE_PAGE_QUICKKEYS,
	RADIO_GUIDE_PAGE_CHANNEL_SCAN,
	RADIO_GUIDE_PAGE_VFO_SCAN,
	RADIO_GUIDE_PAGE_DUAL_WATCH,
	RADIO_GUIDE_PAGE_BAND_SCOPE,
	RADIO_GUIDE_PAGE_APRS
} radioGuidePage_t;

typedef enum
{
	RADIO_GUIDE_CONTEXT_AUTOMATIC = 0,
	RADIO_GUIDE_CONTEXT_CHANNEL,
	RADIO_GUIDE_CONTEXT_CHANNEL_SCAN,
	RADIO_GUIDE_CONTEXT_VFO,
	RADIO_GUIDE_CONTEXT_VFO_SCAN,
	RADIO_GUIDE_CONTEXT_DUAL_WATCH,
	RADIO_GUIDE_CONTEXT_BAND_SCOPE,
	RADIO_GUIDE_CONTEXT_INDEX
} radioGuideContext_t;

typedef struct
{
	uint8_t pageIndex;
	bool showingIndex;
	int parentMenu;
} radioGuideNavigationState_t;

typedef struct
{
	int red;
	int green;
	int up;
	int down;
	int left;
	int right;
	int frontUp;
	int frontDown;
	int rotaryIncrement;
	int rotaryDecrement;
	int digit0;
	int digit1;
	uint8_t eventUp;
	uint8_t eventLong;
	uint8_t eventDown;
	uint8_t eventPress;
} radioGuideKeyMap_t;

typedef enum
{
	RADIO_GUIDE_NAVIGATION_NONE = 0,
	RADIO_GUIDE_NAVIGATION_REDRAW,
	RADIO_GUIDE_NAVIGATION_EXIT
} radioGuideNavigationAction_t;

typedef enum
{
	RADIO_GUIDE_GREEN_ACTION_OPEN = 0,
	RADIO_GUIDE_GREEN_ACTION_INDEX
} radioGuideGreenAction_t;

typedef struct
{
	bool pending;
	radioGuideContext_t context;
} radioGuideGreenGesture_t;

typedef enum
{
	RADIO_GUIDE_SCAN_GREEN_NONE = 0,
	RADIO_GUIDE_SCAN_GREEN_DEFER,
	RADIO_GUIDE_SCAN_GREEN_STOP,
	RADIO_GUIDE_SCAN_GREEN_OPEN_GUIDE,
	RADIO_GUIDE_SCAN_GREEN_STOP_AND_OPEN_GUIDE,
	RADIO_GUIDE_SCAN_GREEN_CONSUME
} radioGuideScanGreenAction_t;

typedef enum
{
	RADIO_GUIDE_SCAN_CLEANUP_NONE = 0,
	RADIO_GUIDE_SCAN_CLEANUP_VFO,
	RADIO_GUIDE_SCAN_CLEANUP_CHANNEL
} radioGuideScanCleanup_t;

void radioGuideNavigationInitialize(radioGuideNavigationState_t *state,
		int parentMenu, radioGuideContext_t context, int channelMenu, int vfoMenu);
radioGuideNavigationAction_t radioGuideNavigationHandleKey(radioGuideNavigationState_t *state,
		const radioGuideKeyMap_t *keyMap, int key, uint8_t event);
radioGuideGreenAction_t radioGuideNavigationGreenAction(const radioGuideNavigationState_t *state);
radioGuideScanGreenAction_t radioGuideScanHandleGreen(radioGuideGreenGesture_t *gesture,
		bool scanActive, radioGuideContext_t currentContext, uint8_t event,
		uint8_t eventUp, uint8_t eventLong, uint8_t eventDown, uint8_t eventPress);
radioGuideScanCleanup_t radioGuidePttScanCleanup(bool scanActive, bool toneActive,
		bool currentMenuIsVFO);
bool radioGuideQuickkeyExecutionAllowed(int currentMenu, int channelMenu, int vfoMenu);

#endif
