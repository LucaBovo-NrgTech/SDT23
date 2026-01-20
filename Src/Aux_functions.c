#include "Aux_functions.h"
#include "Memory_Map.h"
#include "crc.h"
#include "main.h"
#include "I2c_memory.h"
#include "LIS3DH.h"
#include "Logging.h"
#include "math.h"



	
	
#define INSTALL_ANGLE 1425	// 5° respect the vertical is 0.087g. g=16384 DEC
#define ALARM_ANGLE 2850	// 10° respect the vertical is 0.087g. g=16384 DEC

#define TILT_ANGLE_FAULT	8500
#define TILT_ANGLE_ALARM	8000

#define LED_DELAY	500


extern variables_type variables;
extern I2C_HandleTypeDef hi2c1;

extern unsigned short scheduler;
extern unsigned short mappaAttribute[NUMBER_OF_AREAS]; // attributi delle varie aree di variables.mappa

float float_tmp;
uint16_t uint16_tmp;
float filter;


uint16_t meanAccYMod, meanAccZMod;
float TiltAngleX, TiltAngleZ;





void check_command(void)
{
	int i;
	uint16_t crc;
	HAL_StatusTypeDef esito;
	unsigned char *aux_chr_ptr1, *aux_chr_ptr2;
	uint16_t *max_H_ptr, *max_V_ptr;
	uint8_t event_to_read;
	
	// MAX asse h
	max_H_ptr = &variables.mappa.MAX_FFT_H_0;
	// MAX asse v
	max_V_ptr = &variables.mappa.MAX_FFT_V_0;


	esito = 0;

	if (variables.mappa.command == COMANDO_SALVATAGGIO_FLASH_TARATURE)
	{
		// scrivo tutte le variabili "tarature"
		aux_chr_ptr1 = (unsigned char *)&variables.mappa.m_I_out; // primo indirizzo da includere
		aux_chr_ptr2 = (unsigned char *)&variables.mappa.crc_tarature; // primo indirizzo da escludere
		// calcolo CRC
		variables.mappa.crc_tarature = RetCrc16((void *)&variables.mappa.m_I_out, (aux_chr_ptr2 - aux_chr_ptr1));

		esito += write_eeprom(INIZIO_EEPROM_TARATURA, (unsigned char *)&variables.mappa.m_I_out, (unsigned char *)&variables.mappa.crc_tarature + 2);
		esito += write_eeprom(INIZIO_EEPROM_TARATURA_2, (unsigned char *)&variables.mappa.m_I_out, (unsigned char *)&variables.mappa.crc_tarature + 2);

		if (esito != HAL_OK)
		{
			RESET_EEPROM;
		}
		else
		{
			variables.mappa.command = 0; // tutto ok
		}
	}

	if (variables.mappa.command == COMANDO_SALVATAGGIO_FLASH_SETTAGGI)
	{
		// aggiorno la data di ultima scrittura
		variables.mappa.last_saving_Year_Month = (((variables.mappa.Year - 2000) << 8) | variables.mappa.Month);
		variables.mappa.last_saving_Day_Hour = ((variables.mappa.Day << 8) | variables.mappa.Hour);
		variables.mappa.last_saving_Minute_Seconds = ((variables.mappa.Minute << 8) | variables.mappa.Seconds);
		
		// scrivo tutte le variabili "settaggi"
		aux_chr_ptr1 = (unsigned char *)&variables.mappa.address;
		aux_chr_ptr2 = (unsigned char *)&variables.mappa.crc_settaggi;
		// calcolo CRC
		variables.mappa.crc_settaggi = RetCrc16((void *)&variables.mappa.address, (aux_chr_ptr2 - aux_chr_ptr1));

		esito += write_eeprom(INIZIO_EEPROM_SETTAGGI, (unsigned char *)&variables.mappa.address, (unsigned char *)&variables.mappa.crc_settaggi + 2);
		esito += write_eeprom(INIZIO_EEPROM_SETTAGGI_2, (unsigned char *)&variables.mappa.address, (unsigned char *)&variables.mappa.crc_settaggi + 2);

		if (esito != HAL_OK)
		{
			RESET_EEPROM;
		}
		else
		{
			variables.mappa.command = 0; // tutto ok
		}
	}

	if (variables.mappa.command == COMANDO_LETTURA_FLASH_TARATURE)
	{
		esito += read_eeprom(INIZIO_EEPROM_TARATURA, (unsigned char *)&variables.mappa.m_I_out, (unsigned char *)&variables.mappa.crc_tarature + 2);

		if (esito != HAL_OK)
		{
			RESET_EEPROM;
		}
		else
		{
			// calcolo CRC primo settore
			if (RetCrc16((void *)&variables.mappa.m_I_out, (unsigned char *)&variables.mappa.crc_tarature + 2 - (unsigned char *)&variables.mappa.m_I_out))
			{
				esito += read_eeprom(INIZIO_EEPROM_TARATURA_2, (unsigned char *)&variables.mappa.m_I_out, (unsigned char *)&variables.mappa.crc_tarature + 2); // prendi i dati dal secondo settore
				if (RetCrc16((void *)&variables.mappa.m_I_out, (unsigned char *)&variables.mappa.crc_tarature + 2 - (unsigned char *)&variables.mappa.m_I_out))
				{
					// se fallito, prendi dati da Flash
					variables.mappa.m_I_out = 4.88281;
					variables.mappa.q_I_out = -1466.06;
					variables.mappa.m_Acc_X = 1;
					variables.mappa.q_Acc_X = 0;
					variables.mappa.m_Acc_Y = 1;
					variables.mappa.q_Acc_Y = 0;
					variables.mappa.m_Acc_Z = 1;
					variables.mappa.q_Acc_Z = 0;
					variables.mappa.tilt_enabled = 1;

					variables.mappa.Status |= FLASH_CALIBRATION_ERROR;
					variables.mappa.command = 0;
					return;
				}
				variables.mappa.command = COMANDO_SALVATAGGIO_FLASH_TARATURE; // esegui salvataggio alla fine del ciclo
				return;
			}
			variables.mappa.command = 0; // tutto ok
		}
	}

	if (variables.mappa.command == COMANDO_LETTURA_FLASH_SETTAGGI)
	{

		esito += read_eeprom(INIZIO_EEPROM_SETTAGGI, (unsigned char *)&variables.mappa.address, (unsigned char *)&variables.mappa.crc_settaggi + 2);

		if (esito != HAL_OK)
		{
			RESET_EEPROM;
		}
		else
		{
			if (RetCrc16((void *)&variables.mappa.address, (unsigned char *)&variables.mappa.crc_settaggi + 2 - (unsigned char *)&variables.mappa.address))
			{
				esito += read_eeprom(INIZIO_EEPROM_SETTAGGI_2, (unsigned char *)&variables.mappa.address, (unsigned char *)&variables.mappa.crc_settaggi + 2);

				if (RetCrc16((void *)&variables.mappa.address, (unsigned char *)&variables.mappa.crc_settaggi + 2 - (unsigned char *)&variables.mappa.address))
				{
					// crc fallito, prendi dati da flash
					variables.mappa.Configuration_register = (THRESHOLD_0G1 | ENABLE_ALARM_LOGGING | ENABLE_BACKGROUND_NOISE_LOGGING | ENABLE_LIS3DH_INCONSISTENT_DATA | POSITIVE_SAFE_ENABLE); // Threshold on 0,1g
					variables.mappa.address = 1;      					
					variables.mappa.Baudrate = 0; //1200     					
					variables.mappa.Parity = 0;      					
					variables.mappa.threshold_freq_1_00 = 264;
					variables.mappa.threshold_freq_1_33 = 329;
					variables.mappa.threshold_freq_2_00 = 474;
					variables.mappa.threshold_freq_2_50 = 549;
					variables.mappa.threshold_freq_3_33 = 606;
					variables.mappa.threshold_freq_5_00 = 646;
					variables.mappa.threshold_freq_10_00 = 596;
					variables.mappa.In_start = 0;
					variables.mappa.In_stop = 16;
					variables.mappa.Out_start = 4000;
					variables.mappa.Out_stop = 20000;
					
					variables.mappa.Status |= FLASH_SETTINGS_ERROR;
					variables.mappa.command = 0;
					return;
				}

				variables.mappa.command = COMANDO_SALVATAGGIO_FLASH_SETTAGGI; // esegui salvataggio alla fine del ciclo
				return;
			}
			variables.mappa.command = 0; // tutto ok
		}
	}

	if (variables.mappa.command == COMANDO_RESET)
	{
		HAL_Delay(100);
		NVIC_SystemReset();
		variables.mappa.command = 0;
	}
	

	
	if (variables.mappa.command == COMANDO_MAX_FFT_RESTART)
	{
		for (int i = 0; i < NUM_BINS + 1; i++)
		{
			*max_H_ptr = 0;
			max_H_ptr++;

			*max_V_ptr = 0;
			max_V_ptr++;
		}
		
		variables.mappa.command = 0;
		scheduler |= MAKE_MAX_LOGGING;		// vado anche a salvare il rumore di fondo
			
	}

	if ((variables.mappa.command & 0xff00) == COMANDO_READ_SEISMIC_EVENTS)
	{
		event_to_read = variables.mappa.command & 0x00ff; // il LSB mi dà l'evento da leggere
		
		read_eeprom_cluster(event_to_read); // legge l'evento; se non esiste, riempie di 0xAA l'area di memoria destinata
		
		variables.mappa.command = 0;
		
	}

	if (variables.mappa.command == COMANDO_RESET_WORKING_DAYS)
	{
		variables.mappa.Working_days = 0;
		esito += write_eeprom(INIZIO_EEPROM_WORKING_DAYS, (unsigned char *)&variables.mappa.Working_days, (unsigned char *)&variables.mappa.Working_days + 2);
	
		if (esito != HAL_OK)
		{
			RESET_EEPROM;
		}
		

		variables.mappa.command = 0;
	}
	
	if (variables.mappa.command == COMANDO_CLEAR_ALARM_STATE)
	{
		unsigned short status_copy;
		
		status_copy = variables.mappa.Status & (~ALARM_DETECTED);
		// scrivo in eeprom senza crc
		esito += write_eeprom(INIZIO_EEPROM_STATUS_SAVED, (unsigned char *)&status_copy, (unsigned char *)&status_copy + 2);
	
		if (esito != HAL_OK)
		{
			RESET_EEPROM;
		}
		

		variables.mappa.command = 0;
	}

}








void take_MAX_value(void)
{
	uint16_t *max_ptr, *bin_ptr;
	
	// MAX asse h
	max_ptr = &variables.mappa.MAX_FFT_H_0;
	bin_ptr = &variables.mappa.FFT_H_0;
	
	for (int i = 0; i < NUM_BINS; i++)
	{
		if (*max_ptr < *bin_ptr)
			*max_ptr = *bin_ptr;
		max_ptr++;
		bin_ptr++;
	}
	
	// MAX asse v
	max_ptr = &variables.mappa.MAX_FFT_V_0;
	bin_ptr = &variables.mappa.FFT_V_0;
	
	for (int i = 0; i < NUM_BINS; i++)
	{
		if (*max_ptr < *bin_ptr)
			*max_ptr = *bin_ptr;
		max_ptr++;
		bin_ptr++;
	}
}



void TiltAlarmDetection_func(void)
{
	static uint8_t tilt_detection_enabled = 0;
	double result;
	uint16_t tilt_aux;

	/*
	 *non usate
	 **/
	if (meanAccY < 0)
	{
		meanAccYMod = -meanAccY;
	}
	else
	{
		meanAccYMod = meanAccY;
	}
	if (meanAccZ < 0)
	{
		meanAccZMod = -meanAccZ;
	}
	else
	{
		meanAccZMod = meanAccZ;
	}

	if (meanAccYMod > meanAccZMod)
	{
		tiltAngle = meanAccYMod;
	}
	else
	{
		tiltAngle = meanAccZMod;
	}
	//***************************************************/
	
	// calcola Tilt per NRG bus
	TiltAngleZ = asin((double)meanAccZ / 16384) * 57.32;
	TiltAngleX = asin((double)meanAccY / 16384) * 57.32;	// devo usare meanAccY per compatibilità con NRG bus
	
	// calcola angolo Tilt
	if (meanAccYMod > meanAccZMod)
		uint16_tmp = meanAccYMod;
	else 
		uint16_tmp = meanAccZMod;
	if (uint16_tmp > 16383)
		uint16_tmp = 16383;
	
	result = asin((double)uint16_tmp / 16384);
	
	tilt_aux = 9000 - (uint16_t)(result * 5732);
	variables.mappa.Tilt_angle = tilt_aux;		// tilt angle in centesimi di grado
	
	if (tilt_aux < 7000)
		tilt_aux = 7000;		// clampo tilt aux
	tilt_aux = filter*(tilt_aux) + (1 - filter)*tilt_aux;

	if ( (( !(variables.mappa.Status & WARM_UP_STATE)  || (tilt_detection_enabled) )	// non sono in warmup
		&& (variables.mappa.tilt_enabled) )			// tilt abilitato
		&& !(variables.mappa.Status & (FORCE_FAULT) )		// non sono in forced fault 
		)
	{
		tilt_detection_enabled = 1;
		
		if (!(variables.mappa.Status & ALARM_DETECTED) &&
			( ((tilt_aux > TILT_ANGLE_ALARM) && (tilt_aux < TILT_ANGLE_FAULT)) || 
			(meanAccX < -2000)))	// > +-5° ?
		{
			variables.mappa.Status |= TILT_DETECTED;
		}
		else if(((tilt_aux < TILT_ANGLE_ALARM)) || 
			(meanAccX < 0))	// > +-5° ?
		{
			variables.mappa.Status |= ALARM_DETECTED;			// allarme per inclinazione
			if (forced_4_20_mA == 0)
			{
				forced_4_20_mA = 1;
				start_time_force_4_20_mA = HAL_GetTick();
				
			}
//		// aggiorno la data di ultima scrittura
//		variables.mappa.dummy_settaggi4 = (((variables.mappa.Year - 2000) << 8) | variables.mappa.Month);
//		variables.mappa.dummy_settaggi5 = ((variables.mappa.Day << 8) | variables.mappa.Hour);
//		variables.mappa.dummy_settaggi6 = ((variables.mappa.Minute << 8) | variables.mappa.Seconds);
//			if (variables.mappa.Status & TILT_DETECTED)
//				variables.mappa.dummy_settaggi7 = INCLINAZIONE_ERROR_AFTER_TILT;
//			else
//				variables.mappa.dummy_settaggi7 = INCLINAZIONE_ERROR;
//
//		
//		variables.mappa.command = COMANDO_SALVATAGGIO_FLASH_SETTAGGI;
		variables.mappa.Status &= ~TILT_DETECTED;
		}
		else
		{
			variables.mappa.Status &= ~TILT_DETECTED;
		}
	}
	else
	{
//		variables.mappa.Status &= ~TILT_DETECTED;
	}
}

//ciclo i colori del led RGB
void Led_color_cycle(void)
{
	HAL_IWDG_Refresh(&hiwdg); /* (6) ricarico WDT*/
	
	HAL_GPIO_WritePin(LED_BLU_GPIO_Port, LED_BLU_Pin, led_blue_off); // LED blu spento
	HAL_GPIO_WritePin(LED_VERDE_GPIO_Port, LED_VERDE_Pin, led_green_off); // LED verde spento
	HAL_GPIO_WritePin(LED_ROSSO_GPIO_Port, LED_ROSSO_Pin, red_led_on); // LED rosso acceso
	HAL_IWDG_Refresh(&hiwdg); /* (6) ricarico WDT*/
	HAL_Delay(LED_DELAY);
	
	HAL_GPIO_WritePin(LED_BLU_GPIO_Port, LED_BLU_Pin, led_blue_off); // LED blu spento
	HAL_GPIO_WritePin(LED_VERDE_GPIO_Port, LED_VERDE_Pin, led_green_on); // LED verde acceso
	HAL_GPIO_WritePin(LED_ROSSO_GPIO_Port, LED_ROSSO_Pin, red_led_off); // LED rosso spento
	HAL_IWDG_Refresh(&hiwdg); /* (6) ricarico WDT*/
	HAL_Delay(LED_DELAY);
	
	HAL_GPIO_WritePin(LED_BLU_GPIO_Port, LED_BLU_Pin, led_blue_on); // LED blu acceso
	HAL_GPIO_WritePin(LED_VERDE_GPIO_Port, LED_VERDE_Pin, led_green_off); // LED verde spento
	HAL_GPIO_WritePin(LED_ROSSO_GPIO_Port, LED_ROSSO_Pin, red_led_off); // LED rosso spento
	HAL_IWDG_Refresh(&hiwdg); /* (6) ricarico WDT*/
	HAL_Delay(LED_DELAY);
	HAL_IWDG_Refresh(&hiwdg); /* (6) ricarico WDT*/

}