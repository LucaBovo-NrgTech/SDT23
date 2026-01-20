/*
 * Memory_Map.h
 *
 *  Created on: Jun 6, 2016
 *      Author: Mattia
 */

#ifndef MEMORY_MAP_H_
#define MEMORY_MAP_H_

/* ========================================
 *
 * Copyright YOUR COMPANY, THE YEAR
 * All Rights Reserved
 * UNPUBLISHED, LICENSED SOFTWARE.
 *
 * CONFIDENTIAL AND PROPRIETARY INFORMATION
 * WHICH IS THE PROPERTY OF your company.
 *
 * ========================================
*/

#define	MACHINE_ID				2				// base version
#define FW_VER  				60				// 60
#define FW_VER_MASK				0x00ff
#define ADDRESS_OFFSET		    (unsigned char *)&variables.mappa.address-(unsigned char *)&variables.mappa.Machine_Id
#define m_ADC_OFFSET			(unsigned char *)&variables.mappa.m_ADC - (unsigned char *)&variables.mappa.Machine_Id
#define command_OFFSET			(unsigned char *)&variables.mappa.command - (unsigned char *)&variables.mappa.Machine_Id


// dip mask
#define DIP_2_MASK	0X03
#define DIP_4_MASK	0x1C
#define DIP_4_SET_FLASH_MASK	0x20


//comandi da scrivere sul registro COMMAND
#define	COMANDO_SALVATAGGIO_FLASH_TARATURE    	0xC1B0
#define	COMANDO_SALVATAGGIO_FLASH_SETTAGGI    	0xC1C0
#define COMANDO_SALVATAGGIO_FLASH_NFC			0xC1F0
#define	COMANDO_LETTURA_FLASH_TARATURE	    	0xC1D0
#define	COMANDO_LETTURA_FLASH_SETTAGGI	    	0xC1E0
#define COMANDO_LETTURA_FLASH_NFC				0xC1F1
#define	COMANDO_RESET			              	0xC1A0
#define COMANDO_MAX_FFT_RESTART					0xF1FA
#define	COMANDO_REQUEST_SALVATAGGIO_FLASH_TARATURE    	0xC1B1
#define	COMANDO_REQUEST_SALVATAGGIO_FLASH_SETTAGGI    	0xC1C1
#define COMANDO_REQUEST_SALVATAGGIO_FLASH_NFC			0xC1D1
#define COMANDO_TARATURA_PWM    0xD111
#define COMANDO_READ_SEISMIC_EVENTS				0xEE00			// MSB deve essere "EE", le due cifre successive scelgono quale evento leggere
#define COMANDO_RESET_WORKING_DAYS				0x4411
#define COMANDO_FORCE_FAULT_ENABLE				0xD222
#define COMANDO_FORCE_FAULT_DISABLE				0xD223
#define COMANDO_CLEAR_ALARM_STATE				0xA100
#define COMANDO_ALL_RELE_ON						0xA110
#define COMANDO_ALL_RELE_OFF					0xA111

#define	PASSWORD							0x1234



//STATUS_1 bit
#define FLASH_SETTINGS_ERROR				0x0001
#define FLASH_CALIBRATION_ERROR				0x0002
#define FLASH_NFC_ERROR						0x0004
#define ALARM_DETECTED						0x0008

#define FAULT_DETECTED						0x0010
#define NORMAL_STATE						0x0020
#define WARM_UP_STATE						0x0040
#define LIS3DH_INCONSISTENT_DATA			0x0080

#define LIS3DH_FAULT						0x0100
#define LIS3DH_INITIALIZED					0X0200				
#define LIS3DH_DATA_READY					0X0400
#define LIS3DH_ACQUISITION_COMPLETE			0X0800

#define TILT_DETECTED						0x1000
#define SERVICE_NEEDED_STATE				0x2000
#define FORCE_FAULT							0x4000
#define BUTTON_PRESSED						0x8000

#define STATE_MASK							(ALARM_DETECTED | FAULT_DETECTED | NORMAL_STATE | WARM_UP_STATE | SERVICE_NEEDED_STATE | FORCE_FAULT)

#define TEMPORARY_ALARM_FORCED				0x0001

// Status_2 bit
#define EV_NORMALLY_OPEN			0x0001

//Output status bit
#define ALARM_OUTPUT				0X001
#define FAULT_OUTPUT				0X002
#define ELETTROVALVOLA_OUTPUT		0X004

// scheduler bit
#define SET_TIME_REQUEST		0x0000001
#define GET_RTC_TIME			0x0000002
#define START_FFT				0x0000004
#define FFT_REQUEST				0x0000008
#define LOGGING_REQUEST			0x0000010
#define NEW_FFT_READY			0X0000020
#define MAKE_MAX_LOGGING		0x0000040
#define REQUEST_SERVICE			0x0000080
#define CHECK_EXT_INPUT			0x0000100
#define SAVE_ALARM_STATE		0x0000200
#define CHECK_TILT_ALARM		0x0000400


// configuration register bit
#define THRESHOLD_MASK			0x0003

#define THRESHOLD_0G1			0x0000
#define THRESHOLD_ASCE_25_06	0x0001
#define THRESHOLD_0G0875		0x0002
#define THRESHOLD_CUSTOM		0x0003

#define POSITIVE_SAFE_ENABLE	0x0004

#define ALARM_ON_BOTH_AXES		0X0008

#define ENABLE_ALARM_LOGGING	0x0010
#define ENABLE_BACKGROUND_NOISE_LOGGING		0x0020
#define ENABLE_LIS3DH_INCONSISTENT_DATA		0x0040
#define ENABLE_SERVICE_LED		0X0080


#define INCLINAZIONE_ERROR	0x01
#define FUNGO_ERROR			0x02
#define INCLINAZIONE_ERROR_AFTER_TILT	0x04


enum warmUp_state
{
	ACCENSIONE,
	ATTESA_CAMPIONI,
	SCHEDA_IN_FUNZIONE
}
;


typedef struct 
{
	unsigned short	Machine_Id; 	//	Machine ID
	unsigned short	HW_FW_versione; 	//	Hardware (MSB) and Firmware (LSB) Revision
	float	m_I_out; 	//	m uscita in corrente
	float	q_I_out; 	//	q uscita in corrente
	float	m_Acc_X; 	//	m asse X
	float	q_Acc_X; 	//	q asse X
	float	m_Acc_Y; 	//	m asse Y
	float	q_Acc_Y; 	//	q asse Y
	float	m_Acc_Z; 	//	m asse Z
	float	q_Acc_Z; 	//	q asse Z
	unsigned short	tilt_enabled; 	//	1 if enabled; 0 if disabled
	unsigned short	dummy_tara2; 	//	
	unsigned short	dummy_tara3; 	//	
	unsigned short	dummy_tara4; 	//	
	unsigned short	dummy_tara5; 	//	
	unsigned short	dummy_tara6; 	//	
	unsigned short	dummy_tara7; 	//	
	unsigned short	crc_tarature; 	//	crc tarature
	unsigned short	address; 	//	modbus address
	unsigned short	delay; 	//	Modbus delay
	unsigned short	Baudrate; 	//	"// 0 → 1200 
	// 1 → 2400
	// 2 → 4800
	// 3 → 9600
	// 4 → 19200
	// 5 → 38400
	// 6 → 57600
	// 7 → 115200"
	unsigned short	Parity; 	//	"// 0 -> NONE
	// 1 -> ODD
	// 2 -> EVEN"
	unsigned short	Configuration_register; 	//	"// Bit 0..1: threshold on...
	// 0 →  fixed value = 0,1g
	// 1 →  ASCE 25-06
	// 2 →  fixed value = 0,0875g
	// 3 →  Custom (see Threshold_freq_xxxx below)
	// Bit 2: Sicurezza positiva:
	// 0 →  Disable
	// 1 →  Enable
	// Bit 3: Alarm on...
	// 0 →  Only Horizontal axe
	// 1 →  Both Horizontal and Vertical axe
	// Bit 4: Logging degli allarmi?
	// 0 →  Disable
	// 1 →  Enable
	// Bit 5: Logging rumore di fondo?
	// 0 →  Disable
	// 1 →  Enable"
	unsigned short	In_start; 	//	Seismic level which corresponds to Out_start
	unsigned short	Out_start; 	//	Output value (in uA) of the chosen output corresponding to I_start
	unsigned short	In_stop; 	//	Seismic level which corresponds to Out_stop
	unsigned short	Out_stop; 	//	Output value (in uA) of the chosen output corresponding to I_stop
	unsigned short	threshold_freq_1_00; 	//	Soglia superiore @ freq = 1,00 Hz [mg]
	unsigned short	threshold_freq_1_33; 	//	Soglia superiore @ freq = 1,33 Hz [mg]
	unsigned short	threshold_freq_2_00; 	//	Soglia superiore @ freq = 2,00 Hz [mg]
	unsigned short	threshold_freq_2_50; 	//	Soglia superiore @ freq = 2,50 Hz [mg]
	unsigned short	threshold_freq_3_33; 	//	Soglia superiore @ freq = 3,33 Hz [mg]
	unsigned short	threshold_freq_5_00; 	//	Soglia superiore @ freq = 5,00 Hz [mg]
	unsigned short	threshold_freq_10_00; 	//	Soglia superiore @ freq = 10,00 Hz [mg]
	unsigned short	Machine_Id_copy; 	//	copia del Machine ID
	unsigned short	HW_FW_version_copy; 	//	copia della versione Hardware e firmware
	unsigned short	year_month; 	//	anno e mese di programmazione
	unsigned short	day_Hour; 	//	giorno e ora di programmazione
	unsigned short	minute_second; 	//	minuto e secondo di programmazione
	unsigned short	PWM_Value; 	//	Valore da inserire nel PWM
	unsigned short	last_saving_Year_Month; 	//	Data ultimo salvataggio (anno - mese)
	unsigned short	last_saving_Day_Hour; 	//	Data ultimo salvataggio (giorno - ora)
	unsigned short	last_saving_Minute_Seconds; 	//	Data ultimo salvataggio (minuti - secondi)
	unsigned short	dummy_settaggi4; 	//	
	unsigned short	dummy_settaggi5; 	//	
	unsigned short	dummy_settaggi6; 	//	
	unsigned short	dummy_settaggi7; 	//	
	unsigned short	dummy_settaggi8; 	//	
	unsigned short	dummy_settaggi9; 	//	
	unsigned short	dummy_settaggi10; 	//	
	unsigned short	dummy_settaggi11; 	//	
	unsigned short	dummy_settaggi12; 	//	
	unsigned short	crc_settaggi; 	//	crc settaggi
	unsigned short	command; // #define COMANDO_SALVATAGGIO_FLASH_TARATURE     0xC1B0
	// #define COMANDO_SALVATAGGIO_FLASH_SETTAGGI     0xC1C0
	// #define COMANDO_SALVATAGGIO_FLASH_NFC   0xC1F0
	// #define COMANDO_LETTURA_FLASH_TARATURE      0xC1D0
	// #define COMANDO_LETTURA_FLASH_SETTAGGI      0xC1E0
	// #define COMANDO_LETTURA_FLASH_NFC    0xC1F1
	// #define COMANDO_RESET                  0xC1A0
	// #define COMANDO_MAX_FFT_RESTART     0xF1FA
	// #define COMANDO_REQUEST_SALVATAGGIO_FLASH_TARATURE     0xC1B1
	// #define COMANDO_REQUEST_SALVATAGGIO_FLASH_SETTAGGI     0xC1C1
	// #define COMANDO_REQUEST_SALVATAGGIO_FLASH_NFC   0xC1D1
	// #define COMANDO_TARATURA_PWM    0xD111
	// #define COMANDO_READ_SEISMIC_EVENTS    0xEE00   // MSB deve essere ""EE"", le due cifre successive scelgono quale evento leggere
	
	unsigned short	PASS; 	//	Password = 0x1234 per scrivere nei registri R/W*
	unsigned short	Year; 	//	RTC : year (2000-2099)
	unsigned short	Month; 	//	RTC : month (1-12)
	unsigned short	Day; 	//	RTC : day month (1-31)
	unsigned short	Hour; 	//	RTC : hour (0-23)
	unsigned short	Minute; 	//	RTC : minute (0-59)
	unsigned short	Seconds; 	//	RTC : second (0-59)
	unsigned short	dip; 	//	"// dip switch status
	// Dip 1 (bit 0): 
	// 0 → from EEPROM
	// 1 → address = 1, baudrate= 9600, 8, N, 1
	// Dip 2 (bit 1): Force Fault
	// 0 → Disabled
	// 1 → Enabled

	// Dip 1..4 (bit 2..5): Address dip (only for SDT21 large)
	// 0000 → from EEPROM
	// 0001 → address = 1
	// 0010 → address = 2
	// ...
	// 1111 → address = 15"
	unsigned short	Digital_input_status;  	//	bit 0: 0 -> open 1 -> closed
	unsigned short	Digital_output_status; 	//	"// bit 0 (alarm): 0 -> not excited 1 -> excited
	// bit 1 (fault): 0 -> not excited 1 -> excited
	// bit 2 (Elettrovalvola): 0 -> not excited 1 -> excited"
	unsigned short	I_out; 	//	Current output (in uA)
	unsigned short	Seismic_Level_mill; 	//	Valore sismico in millesimi 
	unsigned short	Seismic_Level; 	//	valore da 0 a 16
	unsigned short	year_month_copy; 	//	anno e mese di programmazione
	unsigned short	day_Hour_copy; 	//	giorno e ora di programmazione
	unsigned short	minute_second_copy; 	//	minuto e secondo di programmazione
	unsigned short	Status; 	//	"// status register 
	// #define FLASH_SETTINGS_ERROR    0x0001
	// #define FLASH_CALIBRATION_ERROR    0x0002
	// #define FLASH_NFC_ERROR      0x0004
	// #define ALARM_DETECTED      0x0008
	// 
	// #define FAULT_DETECTED      0x0010
	// #define NORMAL_STATE      0x0020
	// #define WARM_UP_STATE      0x0040
	// #define LIS3DH_INCONSISTENT_DATA   0x0080
	// 
	// #define LIS3DH_FAULT      0x0100
	// #define LIS3DH_INITIALIZED     0X0200    
	// #define LIS3DH_DATA_READY     0X0400
	// #define LIS3DH_ACQUISITION_COMPLETE   0X0800
	// 
	// #define TILT_DETECTED      0x1000
	// #define OUT_OVER_RANGE      0x2000
	// #define OUT_UNDER_RANGE      0x4000
	// #define BUTTON_PRESSED      0x8000"
	unsigned short	Machine_Id_copy_2; 	//	copia del Machine ID
	unsigned short	HW_FW_version_copy_2; 	//	copia della versione Hardware e firmware
	unsigned short	LIS3DH_WhoAmI; 	//	LIS3DH device identification register
	unsigned short	LIS3DH_Status_register; 	//	LIS3DH status register
	unsigned short	LIS3DH_CFG1_register; 	//	LIS3DH status register
	unsigned short	LIS3DH_CFG2_register; 	//	LIS3DH status register
	unsigned short	LIS3DH_CFG3_register; 	//	LIS3DH status register
	unsigned short	LIS3DH_CFG4_register; 	//	LIS3DH status register
	unsigned short	LIS3DH_CFG5_register; 	//	LIS3DH status register
	unsigned short	LIS3DH_CFG6_register; 	//	LIS3DH status register
	signed short	accXActualVal; 	//	Accelerazione RealTime asse X
	signed short	accYActualVal; 	//	Accelerazione RealTime asse Y
	signed short	accZActualVal; 	//	Accelerazione RealTime asse Z
	unsigned short	Working_days; 	//	Giorni di funzionamento
	unsigned short	Tilt_angle	;	//	Angolo di Tilt
	unsigned long	mean_Acc_X; 	//	Accelerazione media asse X
	unsigned long	mean_Acc_Y; 	//	Accelerazione media asse Y
	unsigned long	mean_Acc_Z; 	//	Accelerazione media asse Z
	unsigned short	PGA_X; 	//	Peak ground acceleration asse X
	unsigned short	PGA_Y; 	//	Peak ground acceleration asse Y
	unsigned short	PGA_Z; 	//	Peak ground acceleration asse Z
	unsigned short	PGA_H; 	//	Peak ground acceleration asse H
	unsigned short	PGA_V; 	//	Peak ground acceleration asse V
	unsigned short	Acc_SMA_X; 	//	Simple Mobile Mean of absolute values (similar to mean power) asse X
	unsigned short	Acc_SMA_Y; 	//	Simple Mobile Mean of absolute values (similar to mean power) asse Y
	unsigned short	Acc_SMA_Z; 	//	Simple Mobile Mean of absolute values (similar to mean power) asse Z
	unsigned short	Acc_SMA_H; 	//	Simple Mobile Mean of absolute values (similar to mean power) asse H
	unsigned short	Acc_SMA_V; 	//	Simple Mobile Mean of absolute values (similar to mean power) asse V
	unsigned short	Acc_RMS_X; 	//	Acceleration Root Mean Square (Mean Power) asse X - not used
	unsigned short	Acc_RMS_Y; 	//	Acceleration Root Mean Square (Mean Power) asse Y - not used
	unsigned short	Acc_RMS_Z; 	//	Acceleration Root Mean Square (Mean Power) asse Z - not used
	unsigned short	Acc_RMS_H; 	//	Acceleration Root Mean Square (Mean Power) asse H - not used
	unsigned short	Acc_RMS_V; 	//	Acceleration Root Mean Square (Mean Power) asse V - not used
	unsigned short	FFT_Max_H; 	//	Valore MAX dell'armonica su asse H - not used
	unsigned short	FFT_Max_V; 	//	Valore MAX dell'armonica su asse V - not used
	unsigned short	FFT_FreqMAX_H; 	//	Bin corrispondente al MAX sull'asse H - not used
	unsigned short	FFT_FreqMAX_V; 	//	Bin corrispondente al MAX sull'asse V - not used
	unsigned short	FFT_H_0; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_1; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_2; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_3; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_4; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_5; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_6; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_7; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_8; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_9; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_10; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_11; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_12; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_13; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_14; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_15; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_16; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_17; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_18; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_19; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_20; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_21; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_22; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_23; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_24; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_25; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_26; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_27; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_28; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_29; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_30; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_31; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_32; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_33; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_34; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_35; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_36; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_37; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_38; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_39; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_40; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_41; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_42; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_43; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_44; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_45; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_46; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_47; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_48; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_49; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_50; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_51; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_52; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_53; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_54; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_55; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_56; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_57; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_58; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_59; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_60; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_61; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_62; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_H_63; 	//	Bin corrispondente all'armonica x asse Hor
	unsigned short	FFT_V_0; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_1; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_2; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_3; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_4; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_5; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_6; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_7; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_8; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_9; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_10; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_11; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_12; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_13; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_14; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_15; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_16; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_17; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_18; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_19; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_20; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_21; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_22; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_23; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_24; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_25; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_26; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_27; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_28; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_29; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_30; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_31; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_32; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_33; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_34; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_35; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_36; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_37; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_38; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_39; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_40; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_41; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_42; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_43; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_44; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_45; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_46; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_47; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_48; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_49; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_50; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_51; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_52; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_53; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_54; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_55; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_56; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_57; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_58; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_59; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_60; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_61; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_62; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	FFT_V_63; 	//	Bin corrispondente all'armonica x asse Ver
	unsigned short	MAX_FFT_H_0; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_1; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_2; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_3; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_4; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_5; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_6; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_7; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_8; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_9; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_10; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_11; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_12; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_13; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_14; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_15; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_16; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_17; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_18; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_19; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_20; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_21; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_22; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_23; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_24; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_25; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_26; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_27; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_28; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_29; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_30; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_31; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_32; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_33; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_34; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_35; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_36; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_37; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_38; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_39; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_40; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_41; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_42; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_43; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_44; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_45; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_46; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_47; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_48; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_49; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_50; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_51; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_52; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_53; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_54; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_55; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_56; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_57; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_58; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_59; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_60; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_61; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_62; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_H_63; 	//	Bin corrispondente al MAX dell'armonica x asse Hor (per rumore di fondo)
	unsigned short	MAX_FFT_V_0; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_1; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_2; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_3; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_4; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_5; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_6; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_7; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_8; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_9; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_10; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_11; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_12; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_13; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_14; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_15; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_16; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_17; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_18; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_19; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_20; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_21; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_22; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_23; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_24; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_25; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_26; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_27; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_28; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_29; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_30; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_31; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_32; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_33; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_34; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_35; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_36; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_37; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_38; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_39; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_40; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_41; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_42; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_43; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_44; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_45; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_46; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_47; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_48; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_49; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_50; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_51; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_52; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_53; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_54; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_55; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_56; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_57; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_58; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_59; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_60; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_61; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_62; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	MAX_FFT_V_63; 	//	Bin corrispondente al MAX dell'armonica x asse Ver (per rumore di fondo)
	unsigned short	Status_2; 	//	
	float	AVG_asse_X; 	//	media della lettura accelerometro asse X
	float	AVG_asse_Y; 	//	media della lettura accelerometro asse Y
	float	AVG_asse_Z; 	//	media della lettura accelerometro asse Z
	signed short	accXLinearizedVal; 	//	Accelerazione Linearizzata asse X
	signed short	accYLinearizedVal; 	//	Accelerazione Linearizzata asse Y
	signed short	accZLinearizedVal; 	//	Accelerazione Linearizzata asse Z
	unsigned short	dummy1; 	//	
	unsigned short	dummy2; 	//	
	unsigned short	dummy3; 	//	
	unsigned short	dummy4; 	//	
	unsigned short	dummy5; 	//	
	unsigned short	dummy6; 	//	
	unsigned short	dummy7; 	//	
	unsigned short	dummy8; 	//	
	unsigned short	dummy9; 	//	
	unsigned short	dummy10; 	//	
	unsigned short	dummy11; 	//	
	unsigned short	dummy12; 	//	
	unsigned short	dummy13; 	//	
	unsigned short	dummy14; 	//	
	unsigned short	dummy15; 	//	
	unsigned short	dummy16; 	//	
	signed short	Acc_vector_0; 	//	
	signed short	Acc_vector_1; 	//	
	signed short	Acc_vector_2; 	//	
	signed short	Acc_vector_3; 	//	
	signed short	Acc_vector_4; 	//	
	signed short	Acc_vector_5; 	//	
	signed short	Acc_vector_6; 	//	
	signed short	Acc_vector_7; 	//	
	signed short	Acc_vector_8; 	//	
	signed short	Acc_vector_9; 	//	
	signed short	Acc_vector_10; 	//	
	signed short	Acc_vector_11; 	//	
	signed short	Acc_vector_12; 	//	
	signed short	Acc_vector_13; 	//	
	signed short	Acc_vector_14; 	//	
	signed short	Acc_vector_15; 	//	
	signed short	Acc_vector_16; 	//	
	signed short	Acc_vector_17; 	//	
	signed short	Acc_vector_18; 	//	
	signed short	Acc_vector_19; 	//	
	signed short	Acc_vector_20; 	//	
	signed short	Acc_vector_21; 	//	
	signed short	Acc_vector_22; 	//	
	signed short	Acc_vector_23; 	//	
	signed short	Acc_vector_24; 	//	
	signed short	Acc_vector_25; 	//	
	signed short	Acc_vector_26; 	//	
	signed short	Acc_vector_27; 	//	
	signed short	Acc_vector_28; 	//	
	signed short	Acc_vector_29; 	//	
	signed short	Acc_vector_30; 	//	
	signed short	Acc_vector_31; 	//	
	signed short	Acc_vector_32; 	//	
	signed short	Acc_vector_33; 	//	
	signed short	Acc_vector_34; 	//	
	signed short	Acc_vector_35; 	//	
	signed short	Acc_vector_36; 	//	
	signed short	Acc_vector_37; 	//	
	signed short	Acc_vector_38; 	//	
	signed short	Acc_vector_39; 	//	
	signed short	Acc_vector_40; 	//	
	signed short	Acc_vector_41; 	//	
	signed short	Acc_vector_42; 	//	
	signed short	Acc_vector_43; 	//	
	signed short	Acc_vector_44; 	//	
	signed short	Acc_vector_45; 	//	
	signed short	Acc_vector_46; 	//	
	signed short	Acc_vector_47; 	//	
	signed short	Acc_vector_48; 	//	
	signed short	Acc_vector_49; 	//	
	signed short	Acc_vector_50; 	//	
	signed short	Acc_vector_51; 	//	
	signed short	Acc_vector_52; 	//	
	signed short	Acc_vector_53; 	//	
	signed short	Acc_vector_54; 	//	
	signed short	Acc_vector_55; 	//	
	signed short	Acc_vector_56; 	//	
	signed short	Acc_vector_57; 	//	
	signed short	Acc_vector_58; 	//	
	signed short	Acc_vector_59; 	//	
	signed short	Acc_vector_60; 	//	
	signed short	Acc_vector_61; 	//	
	signed short	Acc_vector_62; 	//	
	signed short	Acc_vector_63; 	//	
	unsigned short	Stored_FFT_0; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_1; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_2; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_3; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_4; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_5; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_6; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_7; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_8; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_9; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_10; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_11; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_12; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_13; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_14; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_15; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_16; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_17; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_18; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_19; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_20; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_21; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_22; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_23; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_24; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_25; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_26; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_27; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_28; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_29; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_30; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_31; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_32; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_33; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_34; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_35; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_36; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_37; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_38; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_39; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_40; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_41; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_42; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_43; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_44; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_45; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_46; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_47; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_48; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_49; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_50; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_51; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_52; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_53; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_54; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_55; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_56; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_57; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_58; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_59; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_60; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_61; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_62; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_FFT_63; 	//	Bin corrispondente all'armonica x asse Hor dell'evento memorizzato in NFC e letto tramite comando
	unsigned short	Stored_Year; 	//	Anno dell'evento letto tramite comando
	unsigned short	Stored_Month; 	//	Mese dell'evento letto tramite comando
	unsigned short	Stored_Day; 	//	Giorno dell'evento letto tramite comando
	unsigned short	Stored_Hour; 	//	Ora dell'evento letto tramite comando
	unsigned short	Stored_Minute; 	//	Minuti dell'evento letto tramite comando
	unsigned short	Stored_Seconds; 	//	Secondi dell'evento letto tramite comando
	unsigned short	crc_cluster_NFC; 	//	CRC cluster
	unsigned short	valid_events_in_Eeprom; 	//	Numero di eventi sismici validi memorizzati in eeprom
	unsigned short	index_n; 	//	indice del cluster puntato
	unsigned short	crc_index_NFC; 	//	CRC blocco indici











	

} memory_map;

// memory_map	mappa;

// per accedere alla struttura mappa a byte e u_short
typedef union _variables
{
	unsigned char bytes[sizeof(memory_map)];
	unsigned short ush[sizeof(memory_map) / 2];
	memory_map mappa;
} variables_type;


// per invertire MSW e LSW
typedef union _MSW_LSW
{
	unsigned char char_number[4];
	unsigned short short_number[2];
	unsigned long long_number;
	float float_number;
}MSW_LSW_type;

/* [] END OF FILE */


#endif /* MEMORY_MAP_H_ */
