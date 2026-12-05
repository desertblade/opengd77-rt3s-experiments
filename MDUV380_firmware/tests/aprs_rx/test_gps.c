// Host test for the NMEA receive path and parser in interfaces/gps.c (issue #50: no fix again after
// losing it indoors until the radio was restarted). The DMA callbacks are replaced by direct calls to
// gpsProcessChar(), the main loop by gpsTick().
#include "main.h"

#include "../../application/source/interfaces/gps.c"

UART_HandleTypeDef huart1;
DMA_HandleTypeDef hdma_usart1_rx;
GPIO_TypeDef gpioaStub;
settingsStruct_t nonVolatileSettings;
uiDataGlobal_t uiDataGlobal;
menuDataGlobal_t menuDataGlobal;

static uint32_t nowMs = 1U;
uint32_t ticksGetMillis(void) { return nowMs; }
void Error_Handler(void) { }
int menuSystemGetCurrentMenuNumber(void) { return UI_CHANNEL_MODE; }
void menuSystemPushNewMenu(int menu) { (void)menu; }
void menuSystemPopPreviousMenu(void) { }
void menuSystemCallCurrentMenuTick(uiEvent_t *ev) { (void)ev; }
void menuSatelliteSetFullReload(void) { }
void menuSatelliteScreenClearPredictions(bool all) { (void)all; }
void uiSetUTCDateTimeInSecs(time_t_custom t) { uiDataGlobal.dateTimeSecs = t; }
void setRtc_custom(time_t_custom t) { (void)t; }
time_t_custom mktime_custom(const struct tm *tb) { return (((tb->tm_mday * 24) + tb->tm_hour) * 60 + tb->tm_min) * 60 + tb->tm_sec; }

static int fails = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)
#define HAS(f) ((gpsData.Status & (f)) == (f))

// Receive interrupt side: one sentence with its checksum and CR LF
static void rxSentence(const char *body)
{
	char line[128];
	uint8_t ck = 0U;

	for (const char *p = (body + 1); *p; p++)
	{
		ck ^= (uint8_t)*p;
	}
	snprintf(line, sizeof(line), "%s*%02X\r\n", body, ck);

	for (const char *p = line; *p; p++)
	{
		gpsProcessChar((uint8_t)*p);
	}
}

// Main loop side: a few ticks, enough to process what the 3 line buffers hold
static void mainLoop(int ticks)
{
	while (ticks-- > 0)
	{
		nowMs++;
		gpsTick();
	}
}

// One second of receiver output, as a GPS+BeiDou module sends it (with or without a fix)
static void rxSecond(bool fix, const char *lat, bool mainLoopRuns)
{
	char gga[128], gsa[64], rmc[128];
	const char *sentences[4] = { gga, gsa, NULL, rmc };

	nowMs += 1000U;
	snprintf(gga, sizeof(gga), "$GNGGA,120000.000,%s,N,02100.0000,E,%d,05,1.2,100.0,M,0,M,,", (fix ? lat : ""), (fix ? 1 : 0));
	snprintf(gsa, sizeof(gsa), "$GPGSA,A,%d,01,02,03,04,,,,,,,,,2.0,1.2,1.5", (fix ? 3 : 1));
	sentences[2] = (fix ? "$GPGSV,1,1,04,01,40,100,35,02,30,200,33,03,50,300,30,04,20,050,28" : "$GPGSV,1,1,02,01,40,100,12,02,30,200,");
	snprintf(rmc, sizeof(rmc), "$GNRMC,120000.000,%c,%s,N,%s,E,%s,,031226,,,%c",
			(fix ? 'A' : 'V'), (fix ? lat : ""), (fix ? "02100.0000" : ""), (fix ? "0.00" : ""), (fix ? 'A' : 'N'));

	for (int i = 0; i < 4; i++)
	{
		rxSentence(sentences[i]);
		if (mainLoopRuns)
		{
			mainLoop(5);
		}
	}
}

static void startReceiver(void)
{
	nonVolatileSettings.gpsModeAndBaudsIndex = (uint8_t)((1U << 4) | GPS_MODE_ON); // 9600 bauds, GPS on
	gpsStopBaudRateAutodetection();
	gpsOn();
}

// Outdoor fix, 10 minutes indoors without one, fix again at the same place: position available again
static void testRegainAtTheStoredPosition(void)
{
	startReceiver();

	for (int s = 0; s < 30; s++)
	{
		rxSecond(true, "5212.3456", true);
	}
	CHECK(HAS(GPS_STATUS_HAS_FIX | GPS_STATUS_HAS_POSITION));

	for (int s = 0; s < 600; s++)
	{
		rxSecond(false, NULL, true);
	}
	CHECK((gpsData.Status & (GPS_STATUS_HAS_FIX | GPS_STATUS_HAS_POSITION)) == 0U);

	for (int s = 0; s < 5; s++)
	{
		rxSecond(true, "5212.3456", true);
	}
	CHECK(HAS(GPS_STATUS_HAS_FIX));
	CHECK(HAS(GPS_STATUS_HAS_POSITION)); // was never set again: same coordinates as the stored location

	gpsOff();
}

// The main loop stalls while the receiver keeps sending: each 256 lines unread wrapped the old pending
// line counter and moved the reader one buffer back; after two wraps it only read the line being
// received, so no sentence was parsed any more until the receiver was restarted
static void testMainLoopStall(void)
{
	startReceiver();

	for (int s = 0; s < 10; s++)
	{
		rxSecond(false, NULL, true);
	}

	for (int s = 0; s < 150; s++) // 600 lines, nobody reads them
	{
		rxSecond(false, NULL, false);
	}
	mainLoop(1000);

	for (int s = 0; s < 5; s++)
	{
		rxSecond(true, "5213.0000", true);
	}
	CHECK(HAS(GPS_STATUS_HAS_FIX));
	CHECK(HAS(GPS_STATUS_HAS_POSITION));
	CHECK(gpsData.SatsInViewGP == 4U);

	gpsOff();
}

// Line noise and overlong lines without CR, then valid sentences: no overflow, fix found
static void testGarbageThenFix(void)
{
	startReceiver();

	srand(50);
	for (int i = 0; i < 20000; i++)
	{
		gpsProcessChar((uint8_t)rand());
		if ((i % 40) == 0)
		{
			mainLoop(3);
		}
	}
	for (int i = 0; i < 1000; i++)
	{
		gpsProcessChar('A'); // a line far over 82 characters
	}
	mainLoop(20);

	for (int s = 0; s < 5; s++)
	{
		rxSecond(true, "5214.0000", true);
	}
	CHECK(HAS(GPS_STATUS_HAS_FIX | GPS_STATUS_HAS_POSITION));

	gpsOff();
}

int main(void)
{
	testRegainAtTheStoredPosition();
	testMainLoopStall();
	testGarbageThenFix();

	if (fails == 0)
	{
		printf("test_gps: all passed\n");
	}
	return (fails ? 1 : 0);
}
