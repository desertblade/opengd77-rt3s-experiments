// Host stub for test_gps: only what interfaces/gps.c uses from the settings and the menu system.
#ifndef _TEST_GPS_UIGLOBALS_H_
#define _TEST_GPS_UIGLOBALS_H_

#include "main.h"

typedef enum
{
	GPS_NOT_DETECTED,
	GPS_MODE_OFF,
	GPS_MODE_ON,
	GPS_MODE_ON_NMEA,
	NUM_GPS_MODES
} gpsMode_t;

typedef struct
{
	struct { uint32_t lat; uint32_t lon; } location;
	uint8_t gpsModeAndBaudsIndex;
} settingsStruct_t;
extern settingsStruct_t nonVolatileSettings;

#define SETTINGS_GPS_MODE_GET(x)        ((x).gpsModeAndBaudsIndex & 0x0F)
#define SETTINGS_GPS_MODE_SET(x, m)     (((x).gpsModeAndBaudsIndex & 0xF0) | ((m) & 0x0F))
#define SETTINGS_GPS_BAUDRATE_SET(x, b) ((((b) & 0x0F) << 4) | ((x).gpsModeAndBaudsIndex & 0x0F))
#define settingsSet(S, V)               do { (S) = (V); } while (0)

enum { UI_CHANNEL_MODE, UI_TX_SCREEN, MENU_SATELLITE, MENU_GENERAL };
#define MENU_GENERAL_OPTIONS_GPS_ENTRY_NUMBER 0
#define FUNC_LEFT                       0
#define FUNC_RIGHT                      1
#define QUICKKEY_MENUVALUE(m, e, f)     0
#define BUTTON_NONE                     0
#define NO_KEYCODE                      0
#define FUNCTION_EVENT                  0

typedef struct
{
	int buttons;
	int keys;
	int rotary;
	int events;
	bool hasEvent;
	uint32_t time;
	int function;
} uiEvent_t;

typedef struct { time_t_custom dateTimeSecs; } uiDataGlobal_t;
typedef struct { int currentItemIndex; } menuDataGlobal_t;
extern uiDataGlobal_t uiDataGlobal;
extern menuDataGlobal_t menuDataGlobal;

int menuSystemGetCurrentMenuNumber(void);
void menuSystemPushNewMenu(int menu);
void menuSystemPopPreviousMenu(void);
void menuSystemCallCurrentMenuTick(uiEvent_t *ev);
void menuSatelliteSetFullReload(void);
void menuSatelliteScreenClearPredictions(bool all);
void uiSetUTCDateTimeInSecs(time_t_custom t);
void setRtc_custom(time_t_custom t);
time_t_custom mktime_custom(const struct tm *tb);

#endif
