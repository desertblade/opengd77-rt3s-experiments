#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "functions/aprsSchedule.h"

#define CHECK(condition) do \
{ \
	if (!(condition)) \
	{ \
		fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
		exit(EXIT_FAILURE); \
	} \
} while (0)

static void testFirstBeaconAfterFullInterval(void)
{
	aprsSchedule_t schedule = { 0 };

	aprsScheduleArm(&schedule, 1000U, 60000U);
	CHECK(schedule.armed);
	CHECK(!aprsScheduleTick(&schedule, 1000U));
	CHECK(!aprsScheduleTick(&schedule, 60999U));
	CHECK(aprsScheduleTick(&schedule, 61000U));
	CHECK(schedule.anchor == 61000U);

	aprsScheduleAcknowledge(&schedule);
	CHECK(!aprsScheduleTick(&schedule, 61000U));
	CHECK(!aprsScheduleTick(&schedule, 120999U));
	CHECK(aprsScheduleTick(&schedule, 121000U));
}

static void testRetriesAndLateSuccessKeepPhase(void)
{
	aprsSchedule_t schedule = { 0 };

	aprsScheduleArm(&schedule, 1000U, 60000U);
	CHECK(aprsScheduleTick(&schedule, 61000U));

	/* Busy-channel attempts fail; the same request stays queued. */
	CHECK(aprsScheduleTick(&schedule, 63000U));
	CHECK(aprsScheduleTick(&schedule, 67000U));
	CHECK(aprsScheduleTick(&schedule, 73000U));
	CHECK(schedule.anchor == 61000U);

	/* Sending at 73 seconds must not move the next slot to 133 seconds. */
	aprsScheduleAcknowledge(&schedule);
	CHECK(!aprsScheduleTick(&schedule, 120999U));
	CHECK(aprsScheduleTick(&schedule, 121000U));
	CHECK(schedule.anchor == 121000U);
}

static void testOverdueSlotsCoalesce(void)
{
	aprsSchedule_t schedule = { 0 };

	aprsScheduleArm(&schedule, 100U, 10U);
	CHECK(aprsScheduleTick(&schedule, 135U));
	CHECK(schedule.anchor == 130U);

	/* One acknowledgement consumes all three overdue slots. */
	aprsScheduleAcknowledge(&schedule);
	CHECK(!aprsScheduleTick(&schedule, 135U));
	CHECK(!aprsScheduleTick(&schedule, 139U));
	CHECK(aprsScheduleTick(&schedule, 140U));
}

static void testLongRetryCoalescesNewSlots(void)
{
	aprsSchedule_t schedule = { 0 };

	aprsScheduleArm(&schedule, 100U, 10U);
	CHECK(aprsScheduleTick(&schedule, 110U));
	CHECK(aprsScheduleTick(&schedule, 145U));
	CHECK(schedule.anchor == 140U);

	/* Recovery produces one beacon, followed by the next original slot. */
	aprsScheduleAcknowledge(&schedule);
	CHECK(!aprsScheduleTick(&schedule, 149U));
	CHECK(aprsScheduleTick(&schedule, 150U));
}

static void testTransmissionCrossingSlotCoalescesAtCompletion(void)
{
	aprsSchedule_t schedule = { 0 };

	aprsScheduleArm(&schedule, 0U, 60000U);
	CHECK(aprsScheduleTick(&schedule, 60000U));

	/* The current channel is busy; retries before QSY leave the slot pending. */
	CHECK(aprsScheduleTick(&schedule, 61000U));
	CHECK(aprsScheduleTick(&schedule, 62000U));
	CHECK(schedule.pending);

	/* Key-up just before the second slot still leaves the request pending. */
	CHECK(aprsScheduleTick(&schedule, 119500U));
	CHECK(schedule.anchor == 60000U);
	CHECK(schedule.pending);

	/* APRS_TX_FINISHED coalesces elapsed slots and acknowledges the request. */
	CHECK(aprsScheduleTick(&schedule, 120600U));
	aprsScheduleAcknowledge(&schedule);
	CHECK(!schedule.pending);
	CHECK(schedule.anchor == 120000U);
	CHECK(!aprsScheduleTick(&schedule, 120601U));
	CHECK(!aprsScheduleTick(&schedule, 179999U));
	CHECK(aprsScheduleTick(&schedule, 180000U));
}

static void testClockWrap(void)
{
	aprsSchedule_t schedule = { 0 };

	aprsScheduleArm(&schedule, UINT32_MAX - 499U, 1000U);
	CHECK(!aprsScheduleTick(&schedule, UINT32_MAX));
	CHECK(!aprsScheduleTick(&schedule, 499U));
	CHECK(aprsScheduleTick(&schedule, 500U));
	CHECK(schedule.anchor == 500U);

	aprsScheduleAcknowledge(&schedule);
	CHECK(!aprsScheduleTick(&schedule, 1499U));
	CHECK(aprsScheduleTick(&schedule, 1500U));
}

static void testOverdueSlotsAcrossWrap(void)
{
	aprsSchedule_t schedule = { 0 };

	aprsScheduleArm(&schedule, UINT32_MAX - 499U, 1000U);
	CHECK(aprsScheduleTick(&schedule, 3750U));
	CHECK(schedule.anchor == 3500U);
	aprsScheduleAcknowledge(&schedule);
	CHECK(!aprsScheduleTick(&schedule, 4499U));
	CHECK(aprsScheduleTick(&schedule, 4500U));
}

static void testDisabledAndZeroPeriod(void)
{
	aprsSchedule_t schedule = { 0 };

	CHECK(!aprsScheduleTick(&schedule, UINT32_MAX));
	aprsScheduleArm(&schedule, 100U, 0U);
	CHECK(!schedule.armed);
	CHECK(!aprsScheduleTick(&schedule, 100U));
	CHECK(!aprsScheduleTick(&schedule, UINT32_MAX));
	/* Even an inconsistent caller-owned state cannot divide by zero. */
	schedule.armed = true;
	CHECK(!aprsScheduleTick(&schedule, 100U));

	aprsScheduleArm(&schedule, 100U, 10U);
	CHECK(aprsScheduleTick(&schedule, 110U));
	aprsScheduleDisarm(&schedule);
	CHECK(!schedule.armed);
	CHECK(!schedule.pending);
	CHECK(!aprsScheduleTick(&schedule, 1000U));

	/* Zero-period rearming also removes a previously pending request. */
	aprsScheduleArm(&schedule, 100U, 10U);
	CHECK(aprsScheduleTick(&schedule, 110U));
	aprsScheduleArm(&schedule, 111U, 0U);
	CHECK(!schedule.pending);
	CHECK(!aprsScheduleTick(&schedule, 200U));
}

static void testRearmingClearsOldRequest(void)
{
	aprsSchedule_t schedule = { 0 };

	aprsScheduleArm(&schedule, 100U, 10U);
	CHECK(aprsScheduleTick(&schedule, 110U));
	aprsScheduleArm(&schedule, 115U, 20U);
	CHECK(!schedule.pending);
	CHECK(!aprsScheduleTick(&schedule, 134U));
	CHECK(aprsScheduleTick(&schedule, 135U));
}

static void testAcknowledgeWithoutPendingRequestKeepsCadence(void)
{
	aprsSchedule_t schedule = { 0 };

	aprsScheduleArm(&schedule, 1000U, 60000U);
	CHECK(!aprsScheduleTick(&schedule, 30000U));

	/* Acknowledging an empty queue leaves the first scheduled slot intact. */
	aprsScheduleAcknowledge(&schedule);
	CHECK(schedule.anchor == 1000U);
	CHECK(!aprsScheduleTick(&schedule, 60999U));
	CHECK(aprsScheduleTick(&schedule, 61000U));
}

static void testLongIntervalsAndLargeOverdueCount(void)
{
	aprsSchedule_t schedule = { 0 };

	/* Exercise the entire unsigned range, beyond signed half-range clocks. */
	aprsScheduleArm(&schedule, 100U, UINT32_MAX);
	CHECK(!aprsScheduleTick(&schedule, 98U));
	CHECK(aprsScheduleTick(&schedule, 99U));
	CHECK(schedule.anchor == 99U);

	/* Billions of missed slots must require only one pending request. */
	aprsScheduleArm(&schedule, 0U, 1U);
	CHECK(aprsScheduleTick(&schedule, UINT32_MAX));
	CHECK(schedule.anchor == UINT32_MAX);
	aprsScheduleAcknowledge(&schedule);
	CHECK(!aprsScheduleTick(&schedule, UINT32_MAX));
	CHECK(aprsScheduleTick(&schedule, 0U));
}

int main(void)
{
	testFirstBeaconAfterFullInterval();
	testRetriesAndLateSuccessKeepPhase();
	testOverdueSlotsCoalesce();
	testLongRetryCoalescesNewSlots();
	testTransmissionCrossingSlotCoalescesAtCompletion();
	testClockWrap();
	testOverdueSlotsAcrossWrap();
	testDisabledAndZeroPeriod();
	testRearmingClearsOldRequest();
	testAcknowledgeWithoutPendingRequestKeepsCadence();
	testLongIntervalsAndLargeOverdueCount();

	puts("APRS schedule: 11 scenarios passed");
	return EXIT_SUCCESS;
}
