#include "Aux_functions.h"
#include "Memory_Map.h"
#include "crc.h"
#include "main.h"
#include "I2c_memory.h"
#include "LIS3DH.h"
#include "Dig_IO.h"

extern variables_type variables;
extern unsigned short scheduler;

uint8_t seismicPreAlarmLevel; // from 0 to 16
uint16_t seismicPreAlarmLevel_mill;
uint8_t test = 2;
uint8_t added_status;
enum ev_timer_fsm_type ev_timer_fsm = IDLE;

void check_Dig_IO(void)
{
	static uint32_t timer_100ms = 0;
	static uint32_t timer_button_pressed = 0;
	static uint32_t timer = 0;
	static uint8_t tick = 1;
	static uint8_t warm_up_timer = 0;
	static volatile uint16_t status, old_status;
	
	static uint8_t manual_reset_old_state = 1;
	static uint8_t dig_in_old_state = 0, dig_in_old_state_n_1 = 0;
	
	static uint8_t ev_timer_fsm; // macchina a stati per l'elettrovalvola 
	static uint32_t ev_timer;
	
	static uint8_t button_fsm;
	
	uint8_t manual_reset_new_state;
	uint8_t dig_in_new_state;
	
	
	
	// analizzo gli stati ogni 100 ms
	timer = HAL_GetTick();
	if (timer - timer_100ms > 100)
	{
		timer_100ms = timer;
		
		if ((HAL_GPIO_ReadPin(DIP2_GPIO_Port, DIP2_Pin)) || (variables.mappa.command == COMANDO_FORCE_FAULT_DISABLE))			//leggo dip2 (force FAULT)
		{
			// dip2 == 0
			variables.mappa.Status &= ~FORCE_FAULT;
		}
		if (!(HAL_GPIO_ReadPin(DIP2_GPIO_Port, DIP2_Pin)) || (variables.mappa.command == COMANDO_FORCE_FAULT_ENABLE))
		{
			// dip2 == 1
			variables.mappa.Status |= FORCE_FAULT;
			
		}
		
		
		//esamino stato
		if (((variables.mappa.Status & WARM_UP_STATE) || (variables.mappa.Status & ALARM_DETECTED)) && (variables.mappa.Status & LIS3DH_INCONSISTENT_DATA))
			variables.mappa.Status &= ~LIS3DH_INCONSISTENT_DATA;

		if (variables.mappa.Status & (LIS3DH_FAULT | LIS3DH_INCONSISTENT_DATA | TILT_DETECTED | FORCE_FAULT))
		{		
			variables.mappa.Status |= FAULT_DETECTED;
		}
		else
		{
			variables.mappa.Status &= ~FAULT_DETECTED;
		}
		
		status = (variables.mappa.Status & STATE_MASK); // più di uno stato possibile, in caso di più stati viene eseguito il più prioritario secondo la tabella
		if (status & WARM_UP_STATE)
			status = WARM_UP_STATE;
		else if (status & FAULT_DETECTED)
			status = FAULT_DETECTED;
		else if ((status & ALARM_DETECTED) || (added_status & TEMPORARY_ALARM_FORCED))
			status = ALARM_DETECTED;
		else if (status & SERVICE_NEEDED_STATE)
			status = SERVICE_NEEDED_STATE;
		else if (status & NORMAL_STATE)
			status = NORMAL_STATE;
		
		if (old_status != status)
			scheduler |= SAVE_ALARM_STATE;
		old_status = status;
		
		if (variables.mappa.command == COMANDO_ALL_RELE_ON)
		{
			HAL_GPIO_WritePin(RELE_1_GPIO_Port, RELE_1_Pin, 1); // chiusura relè allarme
			HAL_GPIO_WritePin(RELE_2_GPIO_Port, RELE_2_Pin, 1); // chiusura elettrovalvola
			HAL_GPIO_WritePin(RELE_3_GPIO_Port, RELE_3_Pin, 1); // chiusura relè fault
					
		}
		else if (variables.mappa.command == COMANDO_ALL_RELE_OFF)
		{
			HAL_GPIO_WritePin(RELE_1_GPIO_Port, RELE_1_Pin, 0); // apro relè allarme
			HAL_GPIO_WritePin(RELE_2_GPIO_Port, RELE_2_Pin, 0); // apro elettrovalvola
			HAL_GPIO_WritePin(RELE_3_GPIO_Port, RELE_3_Pin, 0); // apro relè fault
					
		}
		else
		{	
			switch (status)
			{
			case FAULT_DETECTED :
				{
					
					HAL_GPIO_WritePin(RELE_1_GPIO_Port, RELE_1_Pin, alarm_not_triggered); // chiusura relè allarme
					HAL_GPIO_WritePin(RELE_2_GPIO_Port, RELE_2_Pin, alarm_not_triggered); // chiusura elettrovalvola
					HAL_GPIO_WritePin(RELE_3_GPIO_Port, RELE_3_Pin, 1); // chiusura relè fault
				
					variables.mappa.Digital_output_status = (ALARM_OUTPUT | FAULT_OUTPUT | ELETTROVALVOLA_OUTPUT);
		
					HAL_GPIO_TogglePin(LED_BLU_GPIO_Port, LED_BLU_Pin); // LED blu acceso
					HAL_GPIO_WritePin(LED_VERDE_GPIO_Port, LED_VERDE_Pin, led_green_off); // LED verde spento
					HAL_GPIO_WritePin(LED_ROSSO_GPIO_Port, LED_ROSSO_Pin, red_led_off); // LED rosso spento
				
					break;
				}
			case WARM_UP_STATE :
				{

					// attendo 15 secondi per garantire che il buffer sia pieno
					if (timer - warm_up_timer > 15000)
					{
						variables.mappa.Status &= ~WARM_UP_STATE;
						variables.mappa.Status |= NORMAL_STATE;
					}
					else
					{
						if (tick > 5)
						{
							tick = 1;
							HAL_GPIO_TogglePin(LED_VERDE_GPIO_Port, LED_VERDE_Pin);         
							HAL_GPIO_WritePin(LED_BLU_GPIO_Port, LED_BLU_Pin, led_blue_off);       
							HAL_GPIO_WritePin(LED_ROSSO_GPIO_Port, LED_ROSSO_Pin, red_led_off); 
						
					
							HAL_GPIO_WritePin(RELE_1_GPIO_Port, RELE_1_Pin, alarm_not_triggered); // chiusura relè allarme
							HAL_GPIO_WritePin(RELE_2_GPIO_Port, RELE_2_Pin, alarm_not_triggered); // chiusura elettrovalvola
							HAL_GPIO_WritePin(RELE_3_GPIO_Port, RELE_3_Pin, 0); // apro relè fault
					
							variables.mappa.Digital_output_status = (ALARM_OUTPUT | ELETTROVALVOLA_OUTPUT);
						}
						else
						{
							tick++;
						}					
					}
					break ;
				}
			case ALARM_DETECTED :
				{
					if (variables.mappa.Status_2 & EV_NORMALLY_OPEN)
					{
						switch (ev_timer_fsm)
						{
						case IDLE:
						default:
							{
								ev_timer_fsm = TRIGGER_ALARM_AND_START_TIMER;
								break;
							}
						case TRIGGER_ALARM_AND_START_TIMER:
							{
								HAL_GPIO_WritePin(RELE_2_GPIO_Port, RELE_2_Pin, alarm_triggered); // apro elettrovalvola					
								ev_timer = 	HAL_GetTick();
								ev_timer_fsm = WAIT_FOR_TIMER_EXPIRED;
								break;
							}
						case WAIT_FOR_TIMER_EXPIRED:
							{
								if (HAL_GetTick() - ev_timer > 5000)		// passati 5 s
									ev_timer_fsm = SHUTDOWN_EV;
								break;								
							}
						case SHUTDOWN_EV:
							{
								HAL_GPIO_WritePin(RELE_2_GPIO_Port, RELE_2_Pin, alarm_not_triggered); 					
								break;
							}
						}
					}
					else
					{
						HAL_GPIO_WritePin(RELE_2_GPIO_Port, RELE_2_Pin, alarm_triggered); // apro elettrovalvola					
					}
					HAL_GPIO_WritePin(RELE_1_GPIO_Port, RELE_1_Pin, alarm_triggered); // apro relè allarme
					HAL_GPIO_WritePin(RELE_3_GPIO_Port, RELE_3_Pin, 0); // apro relè fault
				
					variables.mappa.Digital_output_status = 0;
		
					HAL_GPIO_WritePin(LED_BLU_GPIO_Port, LED_BLU_Pin, led_blue_off); // LED blu spento
					HAL_GPIO_WritePin(LED_VERDE_GPIO_Port, LED_VERDE_Pin, led_green_off); // LED verde spento
					HAL_GPIO_WritePin(LED_ROSSO_GPIO_Port, LED_ROSSO_Pin, red_led_on); // LED rosso acceso
				
					break;
				}
			case SERVICE_NEEDED_STATE :
				{
					HAL_GPIO_WritePin(RELE_1_GPIO_Port, RELE_1_Pin, alarm_not_triggered); // chiusura relè allarme
					HAL_GPIO_WritePin(RELE_2_GPIO_Port, RELE_2_Pin, alarm_not_triggered); // chiusura elettrovalvola
					HAL_GPIO_WritePin(RELE_3_GPIO_Port, RELE_3_Pin, 0); // apro relè fault
				
					variables.mappa.Digital_output_status = (ALARM_OUTPUT | ELETTROVALVOLA_OUTPUT);
		
					HAL_GPIO_WritePin(LED_BLU_GPIO_Port, LED_BLU_Pin, led_blue_off); // LED blu acceso
					HAL_GPIO_TogglePin(LED_VERDE_GPIO_Port, LED_VERDE_Pin); // LED verde spento
					HAL_GPIO_WritePin(LED_ROSSO_GPIO_Port, LED_ROSSO_Pin, red_led_off); // LED rosso spento
				
				
					break;
				}
			case NORMAL_STATE :
			default :
				{
					HAL_GPIO_WritePin(RELE_1_GPIO_Port, RELE_1_Pin, alarm_not_triggered); // chiusura relè allarme
					HAL_GPIO_WritePin(RELE_2_GPIO_Port, RELE_2_Pin, alarm_not_triggered); // chiusura elettrovalvola
					HAL_GPIO_WritePin(RELE_3_GPIO_Port, RELE_3_Pin, 0); // apro relè fault
				
					variables.mappa.Digital_output_status = (ALARM_OUTPUT | ELETTROVALVOLA_OUTPUT);
				
					HAL_GPIO_WritePin(LED_BLU_GPIO_Port, LED_BLU_Pin, led_blue_off); // LED blu spento
					HAL_GPIO_WritePin(LED_VERDE_GPIO_Port, LED_VERDE_Pin, led_green_on); // LED verde acceso
					HAL_GPIO_WritePin(LED_ROSSO_GPIO_Port, LED_ROSSO_Pin, red_led_off); // LED rosso spento
				
					ev_timer_fsm = IDLE;
					ev_timer = 0;
				}

				break ;
			}		
		}
	}
	
	// controlla di non avere perso un colpo
//	if(HAL_GPIO_ReadPin(MEMS_INT_GPIO_Port, MEMS_INT_Pin) && !(variables.mappa.Status & LIS3DH_DATA_READY)) 
//	{
//		
//		variables.mappa.Status |= LIS3DH_DATA_READY;         		// 25Hz +-1Hz
//		
//	}

	// lettura tasto
	manual_reset_new_state = HAL_GPIO_ReadPin(MANUAL_RESET_GPIO_Port, MANUAL_RESET_Pin);
	
	// pressione pulsante di reset

	
	if ((manual_reset_new_state == 1) && (manual_reset_old_state == 1))
		button_fsm = BUTTON_NOT_PRESSED;
	if ((manual_reset_new_state == 0) && (manual_reset_old_state == 1))
		button_fsm = BUTTON_JUST_PRESSED;
	if ((manual_reset_new_state == 1) && (manual_reset_old_state == 0))
		button_fsm = BUTTON_JUST_RELEASED;
	if ((manual_reset_new_state == 0) && (manual_reset_old_state == 0))
		button_fsm = BUTTON_ALREADY_PRESSED;

	switch (button_fsm)
	{
	case BUTTON_JUST_PRESSED:
		{
			if (!(variables.mappa.Status & BUTTON_PRESSED))
				timer_button_pressed = timer; // faccio partire il timer
			variables.mappa.Status |= BUTTON_PRESSED;		
			break;
		}
	case BUTTON_ALREADY_PRESSED:
		{
			if ((timer - timer_button_pressed > 5000)	&&	// > 5 secondi?
				!(status == ALARM_DETECTED))
			{	
				added_status |= TEMPORARY_ALARM_FORCED;					
			}
			break;
		}
	case BUTTON_JUST_RELEASED:
		{
			if (status == ALARM_DETECTED)
			{
				if (timer - timer_button_pressed > 5000)		// > 5 secondi?
					HAL_NVIC_SystemReset();
				else
				{
					variables.mappa.Status &= ~ALARM_DETECTED; // resetto allarme	
					forced_4_20_mA = 0;
				}				
			}
			variables.mappa.Status &= ~BUTTON_PRESSED;		
			break;
		}
	case BUTTON_NOT_PRESSED:
	default:
		{
			break;
		}

	}
	
	
	manual_reset_old_state = manual_reset_new_state;
	
	// ingresso digitale per triggerare eventuale allarme: se ingresso aperto -> alarm
	dig_in_new_state = HAL_GPIO_ReadPin(DIG_IN_GPIO_Port, DIG_IN_Pin);
	if ((dig_in_new_state) && (dig_in_new_state == dig_in_old_state) && (dig_in_old_state == dig_in_old_state_n_1))
	{
		variables.mappa.Status |= ALARM_DETECTED; // trigger allarme per mancato ingresso digitale (fungo)
		variables.mappa.Digital_input_status = 0;
		
		//		// aggiorno la data di ultima scrittura
		//		variables.mappa.dummy_settaggi4 = (((variables.mappa.Year - 2000) << 8) | variables.mappa.Month);
		//		variables.mappa.dummy_settaggi5 = ((variables.mappa.Day << 8) | variables.mappa.Hour);
		//		variables.mappa.dummy_settaggi6 = ((variables.mappa.Minute << 8) | variables.mappa.Seconds);
		//		variables.mappa.dummy_settaggi7 = FUNGO_ERROR;
		//		
		//		variables.mappa.command = COMANDO_SALVATAGGIO_FLASH_SETTAGGI;
		
	}
	else
	{
		variables.mappa.Digital_input_status = 1;
	}
	dig_in_old_state_n_1 = dig_in_old_state;
	dig_in_old_state = dig_in_new_state;
	
	
}

void ElaborateVector_func(void)
{
	uint16_t i, number_of_harmonics;
	uint16_t tempU16, tempU16_2;
	unsigned short *FFT_H_ptr, *FFT_V_ptr;
	
	FFT_H_ptr = &variables.mappa.FFT_H_0;
	FFT_V_ptr = &variables.mappa.FFT_V_0;

	// gestisco il numero corretto di armoniche
	if ((variables.mappa.Configuration_register & THRESHOLD_MASK) == THRESHOLD_ASCE_25_06)
	{
		number_of_harmonics = NUM_ASCE_FREQ; // la normativa ASCE vecchia conta fino a 7,7 Hz
	}
	else
	{
		number_of_harmonics = 50; // uso il classe B (fino a 50 armoniche)
	}
	if ((variables.mappa.Status & STATE_MASK) & (NORMAL_STATE | ALARM_DETECTED)) 
	{

	
		seismicPreAlarmLevel = 0; // reset each second before computation
		seismicPreAlarmLevel_mill = 0;

		for (i = 5; i < number_of_harmonics; i++)	// avoid too low freq
		{

			if (*(FFT_H_ptr + i) >= Threshold[i])	// Horizontal Alarm?
			{
				variables.mappa.Status |= ALARM_DETECTED; // allarme orizzontale
				scheduler |= LOGGING_REQUEST;

			}

				
			// compute the seismicPreAlarmLevel in 16 levels
				
			tempU16 = (*(FFT_H_ptr + i) << 4) / Threshold[i]; // ratio from the threshold to the current value * 16.
			tempU16_2 = (*(FFT_H_ptr + i) * 1000) / Threshold[i]; // rapporto in millesimi
			if (tempU16_2 > 1200)		// clampa a 1200 ‰
				tempU16_2 = 1200;
			if (tempU16 > seismicPreAlarmLevel)
			{
				seismicPreAlarmLevel = tempU16;
			}
			if (tempU16_2 > seismicPreAlarmLevel_mill)
			{
				seismicPreAlarmLevel_mill = tempU16_2;
			}
		 
			
			

			
// se abilitato anche asse verticale
			if (variables.mappa.Configuration_register & ALARM_ON_BOTH_AXES)
			{
				if (*(FFT_V_ptr + i) >= Threshold[i])
				{
					variables.mappa.Status |= ALARM_DETECTED; // allarme verticale
					scheduler |= LOGGING_REQUEST;

				}
				else
				{
					// compute the seismicPreAlarmLevel in 16 levels
					tempU16 = (*(FFT_V_ptr + i) << 4) / Threshold[i]; // ratio from the threshold to the current value * 16.
					if (tempU16 > seismicPreAlarmLevel)
					{
						seismicPreAlarmLevel = tempU16;
					}
				}
				
			}

		}
		if (seismicPreAlarmLevel > 18)
		{
			seismicPreAlarmLevel = 18; // not possible to exceed
		}
		
		//		if ((variables.mappa.Status & STATE_MASK) == NORMAL_STATE)
		variables.mappa.Seismic_Level = seismicPreAlarmLevel;
		variables.mappa.Seismic_Level_mill = seismicPreAlarmLevel_mill;
	}
}
