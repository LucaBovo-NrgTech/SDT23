/*
 * Aux_functions.h
 *
 *  Created on: Jun 13, 2016
 *      Author: Mattia
 */

#ifndef AUX_FUNCTIONS_H_
#define AUX_FUNCTIONS_H_

// area defines
#define READ_ONLY_AREA		        0
#define RESTRICTED_AREA		        1
#define READ_AND_WRITE_AREA	        2

#define NUMBER_OF_AREAS	6




#define sign(a) ( ( (a) < 0 )  ?  -1   : ( (a) >= 0 ) )


// ******************
// define per EEprom

#define INIZIO_EEPROM_TARATURA 0   //settore 0, 128 byte	(protetti dalla scrittura in fabbrica)
#define INIZIO_EEPROM_SETTAGGI 128 //settore 1, 128 byte

#define INIZIO_EEPROM_TARATURA_2 256 // settore 2
#define INIZIO_EEPROM_SETTAGGI_2 384 // settore 3

#define INIZIO_EEPROM_WORKING_DAYS  500
#define INIZIO_EEPROM_STATUS_SAVED  502

#define INIZIO_EEPROM_LOGGING_MAX_VALUES      512

#define INIZIO_EEPROM_LOGGING_NFC 0x400     // settore x logging I banco
#define INIZIO_EEPROM_LOGGING_NFC_2 0x1200  // settore x logging II banco
#define INDEX_OFFSET        0xDFC           // offset dove è posizionato l'indice
#define CLUSTER_SIZE    ( (unsigned char *)&variables.mappa.crc_cluster_NFC-(unsigned char *)&variables.mappa.Stored_FFT_0 +2)
#define MAX_NUMBER_OF_EVENTS    ((INIZIO_EEPROM_LOGGING_NFC_2-INIZIO_EEPROM_LOGGING_NFC)/CLUSTER_SIZE)

#define I2C_DELAY 5 // ms delay tra una richiesta I2c e la successiva

#define RESET_EEPROM	//WDTreset	\
HAL_GPIO_WritePin(VDD_EprEn_GPIO_Port, VDD_EprEn_Pin, GPIO_PIN_RESET); \
HAL_Delay(1); \
HAL_GPIO_WritePin(VDD_EprEn_GPIO_Port, VDD_EprEn_Pin, GPIO_PIN_SET); \
	
// ******************


void check_command(void);
void TiltAlarmDetection_func(void);


void take_MAX_value(void);
void Led_color_cycle(void);




#endif /* AUX_FUNCTIONS_H_ */
