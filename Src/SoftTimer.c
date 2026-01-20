#include "main.h"
#include "app_execute.h"
#include "stdio.h"
#include "Memory_Map.h"
#include "SoftTimer.h"

extern unsigned short scheduler;
extern variables_type variables;

void softTimer(void)
{
	static int TimerStart = 0;
	int real_timer;
	
	real_timer = HAL_GetTick();
	
	if (real_timer - TimerStart > 500)		// 500 ms
		{
			scheduler |= (CHECK_EXT_INPUT | CHECK_TILT_ALARM);
			timeoutISR500ms = 1;
			counter2 += 1;
			counter3 += 1;
			TimerStart = real_timer;
		}

	if (counter3 > 2)	  // 2 x 500ms = 1000ms = 1s
		{
			scheduler |= (GET_RTC_TIME | FFT_REQUEST);
			timeoutISR1s = 1;
			counter3 = 1;
			counter4 += 1;
		}

	if (counter2 > 5)	  // 5 x 500ms = 2500ms = 2.5s
		{
			counter2 = 1;

		}
	if(counter4 > 60)	  // 60 x 1s = 60s
		{
			timeoutISR1m = 1;
			counter4 = 1;
			counter5 += 1;
		}

	if (counter5 > 1440)	// 1440 x 1m = 1440m = 24h
		{
			timeoutISR24h = 1;
			variables.mappa.Working_days++;
			scheduler |= MAKE_MAX_LOGGING;
			counter5 = 1;
			counter6++;
		}
	if (counter6 > 365)	// 365 x 1g = 1 anno
		{

			counter6 = 1;
		}
}
