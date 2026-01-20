#include "main.h"
#include "I2c_memory.h"
#include "Logging.h"
#include "Aux_functions.h"
#include "Memory_Map.h"
#include "crc.h"


extern variables_type variables;

// legge le variabili valid_events_in_Eeprom e index_n nella eeprom; se non valide, le pone = 0
void read_eeprom_index(void)
{
	HAL_StatusTypeDef esito = 0;
	
	esito += read_eeprom(INIZIO_EEPROM_LOGGING_NFC + INDEX_OFFSET, (unsigned char *)&variables.mappa.valid_events_in_Eeprom, (unsigned char *)&variables.mappa.crc_index_NFC + 2);
	
	if (esito != HAL_OK)
	{
		RESET_EEPROM;
	}
	else
	{
		if (RetCrc16((void *)&variables.mappa.valid_events_in_Eeprom, (unsigned char *)&variables.mappa.crc_index_NFC + 2 - (unsigned char *)&variables.mappa.valid_events_in_Eeprom))
		{
			esito += read_eeprom(INIZIO_EEPROM_LOGGING_NFC_2 + INDEX_OFFSET, (unsigned char *)&variables.mappa.valid_events_in_Eeprom, (unsigned char *)&variables.mappa.crc_index_NFC + 2);
		
			if (RetCrc16((void *)&variables.mappa.valid_events_in_Eeprom, (unsigned char *)&variables.mappa.crc_index_NFC + 2 - (unsigned char *)&variables.mappa.valid_events_in_Eeprom))
			{
				// crc fallito, prendi dati da flash
				variables.mappa.valid_events_in_Eeprom = 0;
				variables.mappa.index_n = 0;
		
				variables.mappa.Status |= FLASH_NFC_ERROR;
			}
		
			write_eeprom_logging(INDEX_OFFSET + INIZIO_EEPROM_LOGGING_NFC, (unsigned char *)&variables.mappa.valid_events_in_Eeprom, (unsigned char *)&variables.mappa.crc_index_NFC);
			write_eeprom_logging(INDEX_OFFSET + INIZIO_EEPROM_LOGGING_NFC_2, (unsigned char *)&variables.mappa.valid_events_in_Eeprom, (unsigned char *)&variables.mappa.crc_index_NFC); 		// II banco
			return;
		}
		variables.mappa.command = 0;               // tutto ok
	}	
}
 

// legge dalla eeprom all'indice "index" il cluster di dati necessario per popolare la mappa da Stored_FFT_0 a crc_cluster_NFC
void read_eeprom_cluster(unsigned short index)
{
	HAL_StatusTypeDef esito = 0;
	
	// ci sono eventi validi?
	if(variables.mappa.valid_events_in_Eeprom)
	{
		esito += read_eeprom(INIZIO_EEPROM_LOGGING_NFC + index * CLUSTER_SIZE, (unsigned char *)&variables.mappa.Stored_FFT_0, (unsigned char *)&variables.mappa.crc_cluster_NFC + 2);
	
		if (esito != HAL_OK)
		{
		}
		else
		{
			if (RetCrc16((void *)&variables.mappa.Stored_FFT_0, (unsigned char *)&variables.mappa.crc_cluster_NFC + 2 - (unsigned char *)&variables.mappa.Stored_FFT_0))
			{
				esito += read_eeprom(INIZIO_EEPROM_LOGGING_NFC_2 + index * CLUSTER_SIZE, (unsigned char *)&variables.mappa.Stored_FFT_0, (unsigned char *)&variables.mappa.crc_cluster_NFC + 2);
		
				if (RetCrc16((void *)&variables.mappa.Stored_FFT_0, (unsigned char *)&variables.mappa.crc_cluster_NFC + 2 - (unsigned char *)&variables.mappa.Stored_FFT_0))
				{
					unsigned char *char_ptr = (unsigned char *)&variables.mappa.Stored_FFT_0;
					
					// crc fallito, metti tutti i dati del cluster = 0xAA
					for(int i = 0 ; i < CLUSTER_SIZE ; i++)
					{
						*(char_ptr + i) = 0xAA;
					}
		
					variables.mappa.Status |= FLASH_NFC_ERROR;
				}
		
				variables.mappa.command = COMANDO_SALVATAGGIO_FLASH_NFC;                 // esegui salvataggio alla fine del ciclo
				return;
			}
			variables.mappa.command = 0;                 // tutto ok
		}	
		
	}
	else
	{
		return;			// non ci sono eventi validi in eeprom
	}			
}


// scrivo un cluster in eeprom con il CRC
void write_eeprom_logging(uint16_t offset, unsigned char *write_start_ptr, unsigned char *write_end_ptr)
{
	HAL_StatusTypeDef esito = 0;
	uint16_t crc_calculated;

	// calcolo CRC
	*(unsigned short *)write_end_ptr = RetCrc16((void *)write_start_ptr, (write_end_ptr - write_start_ptr));

	esito += write_eeprom(offset, write_start_ptr, write_end_ptr +2);
	
	if (esito != HAL_OK)
	{
		RESET_EEPROM;
	}
	else
	{
		variables.mappa.command = 0;              // tutto ok
	}
}


