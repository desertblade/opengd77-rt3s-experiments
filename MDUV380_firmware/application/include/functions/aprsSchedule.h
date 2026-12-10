/*
 * Periodic APRS scheduling, independent of the radio and UI.
 * Distributed under the terms in the repository's license.txt.
 */

#ifndef OPENGD77_APRS_SCHEDULE_H
#define OPENGD77_APRS_SCHEDULE_H

#include <stdbool.h>
#include <stdint.h>

typedef struct
{
	uint32_t anchor;
	uint32_t period;
	bool armed;
	bool pending;
} aprsSchedule_t;

static inline void aprsScheduleArm(aprsSchedule_t *schedule, uint32_t now, uint32_t period)
{
	schedule->anchor = now;
	schedule->period = period;
	schedule->armed = (period != 0U);
	schedule->pending = false;
}

static inline void aprsScheduleDisarm(aprsSchedule_t *schedule)
{
	schedule->anchor = 0U;
	schedule->period = 0U;
	schedule->armed = false;
	schedule->pending = false;
}

static inline bool aprsScheduleTick(aprsSchedule_t *schedule, uint32_t now)
{
	if ((schedule->armed == false) || (schedule->period == 0U))
	{
		return false;
	}

	/*
	 * Unsigned elapsed time also works when the millisecond clock wraps.
	 * Tick must run at least once per full uint32_t clock cycle. Advance by
	 * whole periods so late attempts keep the original phase; one pending
	 * request represents every missed slot, without a catch-up burst.
	 */
	uint32_t elapsed = now - schedule->anchor;

	if (elapsed >= schedule->period)
	{
		schedule->anchor += (elapsed / schedule->period) * schedule->period;
		schedule->pending = true;
	}

	return schedule->pending;
}

static inline void aprsScheduleAcknowledge(aprsSchedule_t *schedule)
{
	/* A completed request never moves the cadence. */
	schedule->pending = false;
}

#endif /* OPENGD77_APRS_SCHEDULE_H */
