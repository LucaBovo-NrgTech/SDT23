#include "main.h"

signed short Threshold[NUM_OTHER_FREQ];	
	
	
/* Counters/Timers */
uint16_t counter1, counter2, counter3, counter4, counter5, counter6;
uint32_t counter1ms;
uint8_t timeout100ms, timeout500ms, timeout1s, timeout1m, timeout24h;
uint8_t timeoutISR100ms, timeoutISR500ms, timeoutISR1s, timeoutISR1m, timeoutISR24h;
uint8_t toggle100ms, toggle500ms;
	
	
/* Global Vars */
int16_t accVectorX[NUM_SAMPLE_ACC];
int16_t accVectorY[NUM_SAMPLE_ACC];
int16_t accVectorZ[NUM_SAMPLE_ACC];
int16_t accVectorH[NUM_SAMPLE_ACC];
int32_t meanAccX;
int32_t meanAccY;
int32_t meanAccZ;
int16_t PGAX; // peak Ground Accelerations
int16_t PGAY;
int16_t PGAZ;
int16_t PGAH;
int16_t PGAV;
uint8_t accSMAX; // Simple Mobile Mean of absolute values (similar to mean power)
uint8_t accSMAY;
uint8_t accSMAZ;
uint8_t accSMAH;
uint8_t accSMAV;
uint8_t accRMSX; // Acceleration Root Mean Square (Mean Power)
uint8_t accRMSY;
uint8_t accRMSZ;
uint8_t accRMSH;
uint8_t accRMSV;
uint8_t accXSampIndex, accYSampIndex, accZSampIndex, accHSampIndex;
char tempVector[NUM_SAMPLE_ACC];
uint8_t tiltAngle; // multiplied by 0.6716 return the angle in degree.
uint8_t tiltAlarm; // 0=no dangerous tilt, 1=5°tilt, 2=15° tilt

uint16_t service_time;
uint8_t	board_type;
uint8_t	red_led_off;
uint8_t red_led_on;
uint8_t	led_blue_off;
uint8_t	led_blue_on;
uint8_t	led_green_off;
uint8_t	led_green_on;

uint8_t alarm_not_triggered, alarm_triggered;

uint8_t deviceSettingsVector[SETTINGS_N];	// see "Device Settings Vector.ods" for details
uint8_t devAddress;

uint8_t forced_4_20_mA;
uint32_t start_time_force_4_20_mA;
