#include "SoftTimer.h"
#include "Aux_functions.h"
#include "Memory_Map.h"
#include "crc.h"
#include "main.h"
#include "DComp_func.h"
#include "Logging.h"
#include "FFT.h"
#include "I2c_memory.h"
#include "Dig_IO.h"

unsigned short scheduler;

extern variables_type variables;
extern	uint8_t mems_int_value;


RTC_TimeTypeDef sMainTime;
RTC_DateTypeDef sMainDate;
// preleva i dati dalla RTC e li inserisce nella struttura Memory map
void getTime(void)
{
	HAL_RTC_GetTime(&hrtc, &sMainTime, RTC_FORMAT_BIN);
	HAL_RTC_GetDate(&hrtc, &sMainDate, RTC_FORMAT_BIN);
	variables.mappa.Year = sMainDate.Year + 2000;
	variables.mappa.Month = sMainDate.Month;
	variables.mappa.Day = sMainDate.Date;
	variables.mappa.Hour = sMainTime.Hours;
	variables.mappa.Minute = sMainTime.Minutes;
	variables.mappa.Seconds = sMainTime.Seconds;
}

// Inserisce l'ora nella RTC
void setTime(void)
{
	sMainDate.Year = variables.mappa.Year - 2000;
	sMainDate.Month = variables.mappa.Month;
	sMainDate.Date = variables.mappa.Day;
	sMainTime.Hours = variables.mappa.Hour;
	sMainTime.Minutes = variables.mappa.Minute;
	sMainTime.Seconds = variables.mappa.Seconds;
	HAL_RTC_SetTime(&hrtc, &sMainTime, RTC_FORMAT_BIN);
	HAL_RTC_SetDate(&hrtc, &sMainDate, RTC_FORMAT_BIN);
}





void check_scheduler(void)
{
	unsigned short	*source_pointer, *dest_pointer;
	uint16_t esito = 0;
	uint8_t new_ext_input;
	static uint8_t old_ext_input = 0;
	
	// routine per settings dei timer
	softTimer();

	// variabili per la RTC
	if(scheduler & SET_TIME_REQUEST)
	{
		setTime();
		scheduler &= ~SET_TIME_REQUEST;
	}
	if (scheduler & GET_RTC_TIME)
	{
		scheduler &= ~GET_RTC_TIME;
		getTime();
	}
	
	// calcolo armoniche e verifica allarmi
	if (scheduler & START_FFT)
	{
		scheduler &= ~START_FFT;
		DComp_func();
		ElaborateVector_func();   	// verifica se è il caso di andare in allarme
		take_MAX_value();			// prende i massimi delle FFT
	}
	
	
	// effettuo il logging
	if(((scheduler & LOGGING_REQUEST) && (scheduler & NEW_FFT_READY)) || (variables.mappa.command == COMANDO_SALVATAGGIO_FLASH_NFC))
	{
		scheduler &= ~(LOGGING_REQUEST | NEW_FFT_READY);
		
		if ((variables.mappa.Configuration_register & ENABLE_ALARM_LOGGING) || (variables.mappa.command == COMANDO_SALVATAGGIO_FLASH_NFC) )
		{
			// copia in Stored_FFT_x i valori di FFT_x_x
			source_pointer = &variables.mappa.FFT_H_0; 			
			dest_pointer = &variables.mappa.Stored_FFT_0;
			for(int i = 0 ; i < N_DIV_2 ; i++)
			{
				*dest_pointer++ = *source_pointer++;     				
			}
			// copio la data da scrivere
			variables.mappa.Stored_Year = variables.mappa.Year;
			variables.mappa.Stored_Month = variables.mappa.Month;
			variables.mappa.Stored_Day = variables.mappa.Day;
			variables.mappa.Stored_Hour = variables.mappa.Hour;
			variables.mappa.Stored_Minute = variables.mappa.Minute;
			variables.mappa.Stored_Seconds = variables.mappa.Seconds;

			// scrivo in eeprom
			write_eeprom_logging(variables.mappa.index_n * CLUSTER_SIZE + INIZIO_EEPROM_LOGGING_NFC, (unsigned char *)&variables.mappa.Stored_FFT_0, (unsigned char *)&variables.mappa.crc_cluster_NFC);
			write_eeprom_logging(variables.mappa.index_n * CLUSTER_SIZE + INIZIO_EEPROM_LOGGING_NFC_2, (unsigned char *)&variables.mappa.Stored_FFT_0, (unsigned char *)&variables.mappa.crc_cluster_NFC);

			//aggiorno il numero di eventi validi
			if(variables.mappa.valid_events_in_Eeprom < MAX_NUMBER_OF_EVENTS)
				variables.mappa.valid_events_in_Eeprom++;
			else
				variables.mappa.valid_events_in_Eeprom = MAX_NUMBER_OF_EVENTS;

			if (variables.mappa.index_n < MAX_NUMBER_OF_EVENTS)
				variables.mappa.index_n++;
			else
				variables.mappa.index_n = 0; 		// riparto da 0

			write_eeprom_logging(INDEX_OFFSET + INIZIO_EEPROM_LOGGING_NFC, (unsigned char *)&variables.mappa.valid_events_in_Eeprom, (unsigned char *)&variables.mappa.crc_index_NFC);
			write_eeprom_logging(INDEX_OFFSET + INIZIO_EEPROM_LOGGING_NFC_2, (unsigned char *)&variables.mappa.valid_events_in_Eeprom, (unsigned char *)&variables.mappa.crc_index_NFC);
			
		}
		
		

	}
	
	// salvo il rumore di fondo una volta al giorno
	if (scheduler & MAKE_MAX_LOGGING)
	{
		scheduler &= ~MAKE_MAX_LOGGING;
		
		if (variables.mappa.Configuration_register & ENABLE_BACKGROUND_NOISE_LOGGING)
		{
			// scrivo in eeprom senza crc
			esito += write_eeprom(INIZIO_EEPROM_LOGGING_MAX_VALUES, (unsigned char *)&variables.mappa.MAX_FFT_H_0, (unsigned char *)&variables.mappa.MAX_FFT_V_63 + 2);
	
			if (esito != HAL_OK)
			{
				RESET_EEPROM;
			}
		}

		// scrivo in eeprom senza crc
		esito += write_eeprom(INIZIO_EEPROM_WORKING_DAYS, (unsigned char *)&variables.mappa.Working_days, (unsigned char *)&variables.mappa.Working_days + 2);
	
		if (esito != HAL_OK)
		{
			RESET_EEPROM;
		}
		
	}
	
	if (scheduler & SAVE_ALARM_STATE)
	{
		// scrivo in eeprom senza crc
		esito += write_eeprom(INIZIO_EEPROM_STATUS_SAVED, (unsigned char *)&variables.mappa.Status, (unsigned char *)&variables.mappa.Status + 2);
	
		if (esito != HAL_OK)
		{
			RESET_EEPROM;
		}
		scheduler &= ~SAVE_ALARM_STATE;
	}
	
	// una volta all'anno richiede la manutenzione
	if ((variables.mappa.Working_days > service_time) && (variables.mappa.Configuration_register & ENABLE_SERVICE_LED))                                                      
	{	
		variables.mappa.Status |= SERVICE_NEEDED_STATE;
	}
	else 
	{
		variables.mappa.Status &= ~SERVICE_NEEDED_STATE;
	}
	
	// verifico che se per qualche motivo il uC perde l'ExtInput, forzo io l'interrupt
	if (scheduler & CHECK_EXT_INPUT)
	{
		scheduler &= ~CHECK_EXT_INPUT;
		
		new_ext_input = HAL_GPIO_ReadPin(MEMS_INT_GPIO_Port, MEMS_INT_Pin);
		if ((old_ext_input == 1) && (new_ext_input == 1) && (mems_int_value == 1))
		{
			EXTI->SWIER1 |= EXTI_SWIER1_SWI0;		// forzo interrupt
		}
		
		// aggiorno le variabili
		mems_int_value = SET;
		old_ext_input = new_ext_input;
	}
	

}



