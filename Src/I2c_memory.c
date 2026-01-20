#include "main.h"
#include "I2c_memory.h"
#include "Aux_functions.h"



// leggi dall'indirizzo di memoria eeprom_address e scrivi in &start_ptr il numero di byte (stop_ptr-start_ptr); restituisce 1 se corretto, 0 se errore
unsigned char read_eeprom(unsigned short eeprom_address, unsigned char *start_ptr, unsigned char *stop_ptr)
{
	uint8_t esito = 0;
	unsigned char *aux_chr_ptr1, *aux_chr_ptr2;

	esito = HAL_I2C_Mem_Read(&hi2c1, 0xA7, eeprom_address, I2C_MEMADD_SIZE_16BIT, start_ptr, (stop_ptr - start_ptr), 30);
	HAL_Delay(I2C_DELAY);

	return esito;
}



// scrivi nell'indirizzo di memoria start_address a partire da &start_ptr il numero di byte (stop_ptr-start_ptr); restituisce 1 se corretto, 0 se errore
unsigned char write_eeprom(unsigned short start_address, unsigned char *start_ptr, unsigned char *stop_ptr)
{
	uint8_t esito = 0, i;

	for (i = 0; i < (stop_ptr - start_ptr) / 2; i++)
	{
		esito = HAL_I2C_Mem_Write(&hi2c1, 0xA7, start_address + 2 * i, I2C_MEMADD_SIZE_16BIT, start_ptr + 2 * i, 2, 30);
		HAL_Delay(I2C_DELAY);
		HAL_IWDG_Refresh(&hiwdg); /* (6) ricarico WDT*/
	}

	return esito;
}