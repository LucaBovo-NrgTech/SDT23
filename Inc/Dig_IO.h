#pragma once

void check_Dig_IO(void);
void ElaborateVector_func(void);


enum ev_timer_fsm_type
{
	IDLE,
	TRIGGER_ALARM_AND_START_TIMER,
	WAIT_FOR_TIMER_EXPIRED,
	SHUTDOWN_EV,
	TIMER_STOPPED
};

enum button_fsm_type
{
	BUTTON_NOT_PRESSED,
	BUTTON_JUST_PRESSED,
	BUTTON_ALREADY_PRESSED,
	BUTTON_JUST_RELEASED
};