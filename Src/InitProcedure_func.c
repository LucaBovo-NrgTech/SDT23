#include "I2c_memory.h"
#include "Logging.h"
#include "Aux_functions.h"
#include "main.h"
#include "LIS3DH.h"
#include "Memory_Map.h"
#include "Init_procedure.h"


// Thresholds: each digit is 0.01172g
// 0.1g threshold
const signed short ASCE_Thr_THRES_0G1[NUM_OTHER_FREQ] = { 16384, 16384, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728, 1728 }; // threshold 1 0,1g
// ASCE 25-06 threshold
const signed short ASCE_Thr_ASCE[NUM_ASCE_FREQ] = { 127, 127, 1344, 1436, 1436, 1728, 1920, 1920, 2112, 2112, 2304, 2304, 2496, 2496, 2688, 2688, 2688, 2880, 2880, 2880, 3072, 3072, 3264, 3264, 3264, 3456, 3456, 3648, 3840, 4032, 4224, 4416, 4608, 4608, 4800, 4992, 5184, 5376, 5568, 5760, 5760 }; // threshold 1 compatible with ASCE 25-06
// 0.0875g threshold 
const signed short ASCE_Thr_0G0875[NUM_OTHER_FREQ] = { 127, 127, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344, 1344 }; // threshold 1 0,0875g



//#define LIS3DH_REG1	0x4F	//enable Low power mode, set 50Hz as sampling frequency, enable the three axis
#define LIS3DH_REG1	0x8F	//enable Low power mode, set 1600Hz as sampling frequency, enable the three axis
#define LIS3DH_REG2	0x00	// Hi pass filter configurations (no filter)
#define LIS3DH_REG3	0x10	// Interrupt data ready
#define LIS3DH_REG4	0x80	// update acc data when read, select +-2g FS, Low resolution enabled, SPI 4 wire, not in test
#define LIS3DH_REG5	0x20	// Latch interrupt, FIFO disabled
#define LIS3DH_REG6	0x00	// Others

uint8_t fault, accEn, ledAcc1, ledAcc2, ledAcc3, ledOn, accInt1, ledPosition, rlAlarm, rlAux, rlFault, ledFault, sensitivity, evType, testReset, extAlarmFil;

uint16_t status_copy;

extern uint8_t receivedByte;
extern variables_type variables;
extern unsigned char   ritardo;
extern uint8_t mems_int_value;



enum fsm_Init_type fsm_Init = LIS3DH_START;


void InitProcedure_func(void)
{
	static uint8_t errorRetries = 0;
	uint16_t tempU16;

	if (!(variables.mappa.Status & LIS3DH_INITIALIZED))
	{
		switch (fsm_Init)
		{
		case LIS3DH_START:
			{
				HAL_Delay(10); // wait for power supply stabilization
				fsm_Init = LIS3DH_ID_REQUEST;
				variables.mappa.Status &= ~LIS3DH_INITIALIZED;
				
			}
			//USART1Enable=DIS;	// avoid DMA conflicts

			break;

		case LIS3DH_ID_REQUEST:
			receivedByte = ReadLIS3DHRegs(WHO_AM_I); // read WHO_AM_I reg
			variables.mappa.LIS3DH_WhoAmI = receivedByte;
			
			
			if (receivedByte == 0x33)	// verify the value
			{
				ledAcc1 = 1;
				fsm_Init = LIS3DH_ID_REG1_SET;
			}
			else
			{
				errorRetries += 1; // an error occour
				if (errorRetries >= 10)	// too many errors?
				{
					variables.mappa.Status |= LIS3DH_FAULT;
				}
				else					// not too many errors?
				{
					fsm_Init = LIS3DH_ID_REQUEST; // come back.
				}
			}
			WriteLIS3DHRegs(CTRL_REG1, LIS3DH_REG1);
			break;
		
		case LIS3DH_ID_REG1_SET:
			receivedByte = ReadLIS3DHRegs(CTRL_REG1); // read back control register
			variables.mappa.LIS3DH_CFG1_register = receivedByte;
			if (receivedByte == LIS3DH_REG1)				// verify the value
			{
				ledAcc2 = 1;
				fsm_Init = LIS3DH_ID_REG2_SET;
			}
			else
			{
				errorRetries += 1; // an error occour
				if (errorRetries >= 10)	// too many errors?
				{
					variables.mappa.Status |= LIS3DH_FAULT;
				}
				else					// not too many errors?
				{
					fsm_Init = LIS3DH_ID_REQUEST; // come back.
				}
			}
			WriteLIS3DHRegs(CTRL_REG2, LIS3DH_REG2); 
			break;

		case LIS3DH_ID_REG2_SET:
			receivedByte = ReadLIS3DHRegs(CTRL_REG2); // read back control register
			variables.mappa.LIS3DH_CFG2_register = receivedByte;
			if (receivedByte == LIS3DH_REG2)				// verify the value
			{
				ledAcc3 = 1;
				fsm_Init = LIS3DH_ID_REG3_SET;
			}
			else
			{
				errorRetries += 1; // an error occour
				if (errorRetries >= 10)	// too many errors?
				{
					variables.mappa.Status |= LIS3DH_FAULT;
				}
				else					// not too many errors?
				{
					fsm_Init = LIS3DH_ID_REG1_SET; // come back.
				}
			}
			WriteLIS3DHRegs(CTRL_REG3, LIS3DH_REG3);
			break;

		case LIS3DH_ID_REG3_SET:
			receivedByte = ReadLIS3DHRegs(CTRL_REG3); // read back control register
			variables.mappa.LIS3DH_CFG3_register = receivedByte;
			if (receivedByte == LIS3DH_REG3)				// verify the value
			{
				ledOn = 1;
				fsm_Init = LIS3DH_ID_REG4_SET;
			}
			else
			{
				errorRetries += 1; // an error occour
				if (errorRetries >= 10)	// too many errors?
				{
					variables.mappa.Status |= LIS3DH_FAULT;
				}
				else					// not too many errors?
				{
					fsm_Init = LIS3DH_ID_REG2_SET; // come back.
				}
			}
			WriteLIS3DHRegs(CTRL_REG4, LIS3DH_REG4);
			break;

		case LIS3DH_ID_REG4_SET:
			receivedByte = ReadLIS3DHRegs(CTRL_REG4); // read back control register
			variables.mappa.LIS3DH_CFG4_register = receivedByte;
			if (receivedByte == LIS3DH_REG4)				// verify the value
			{
				ledFault = 1;
				fsm_Init = LIS3DH_ID_REG5_SET;
			}
			else
			{
				errorRetries += 1; // an error occour
				if (errorRetries >= 10)	// too many errors?
				{
					variables.mappa.Status |= LIS3DH_FAULT;
				}
				else					// not too many errors?
				{
					fsm_Init = LIS3DH_ID_REG3_SET; // come back.
				}
			}
			WriteLIS3DHRegs(CTRL_REG5, LIS3DH_REG5);
			break;

		case LIS3DH_ID_REG5_SET:
			receivedByte = ReadLIS3DHRegs(CTRL_REG5); // read back control register
			variables.mappa.LIS3DH_CFG5_register = receivedByte;
			if (receivedByte == LIS3DH_REG5)				// verify the value
			{
				ledPosition = 1;
				fsm_Init = LIS3DH_ID_REG6_SET;
			}
			else
			{
				errorRetries += 1; // an error occour
				if (errorRetries >= 10)	// too many errors?
				{
					variables.mappa.Status |= LIS3DH_FAULT;
				}
				else					// not too many errors?
				{
					HAL_Delay(100);
					fsm_Init = LIS3DH_ID_REG4_SET; // come back.
				}
			}
			WriteLIS3DHRegs(CTRL_REG6, LIS3DH_REG6);
			break;

		case LIS3DH_ID_REG6_SET:
			receivedByte = ReadLIS3DHRegs(CTRL_REG6); // read back control register
			variables.mappa.LIS3DH_CFG6_register = receivedByte;
			{
				if (receivedByte == LIS3DH_REG6)			// verify the value
				{
					fsm_Init = LIS3DH_ID_END_SETUP;
				}
				else
				{
					errorRetries += 1; // an error occour
					if (errorRetries >= 10)	// too many errors?
					{
						variables.mappa.Status |= LIS3DH_FAULT;
					}
					else					// not too many errors?
					{
						fsm_Init = LIS3DH_ID_REG5_SET; // come back.
					}
				}
			}
			break;
			
		case LIS3DH_ID_END_SETUP:
			{
				variables.mappa.Status |= LIS3DH_INITIALIZED;
			}

		
		default:
			{
				fsm_Init = 0;
				errorRetries = 0;
			}
			break;

		}
	}

}

void init_variables(void)
{

	int i;
	char step[7] = { 5, 7, 11, 13, 18, 26, 50 }; // considerando il bin = 0.195 Hz, quindi per ottenere 1.0 Hz si hanno 5 bin, per 1.33 7 bin e così via
	float freq_at_step[7] = { 1.0, 1.33, 2.0, 2.5, 3.33, 5.0, 10.0 };
	
	float bin_value = 0.195;
	float m_value, q_value;
	
	if (variables.mappa.Configuration_register & POSITIVE_SAFE_ENABLE)
	{
		alarm_not_triggered = 1;
		alarm_triggered = 0;
	}
	else
	{
		alarm_not_triggered = 0;
		alarm_triggered = 1;					
	}


	variables.mappa.HW_FW_versione = (FW_VER & FW_VER_MASK);

	if (!(status_copy & ALARM_DETECTED))	// non c'era un allarme
	{
		variables.mappa.Status |= WARM_UP_STATE;
	}
	else
	{
		variables.mappa.Status |= (ALARM_DETECTED | WARM_UP_STATE);
	}
	
	variables.mappa.Machine_Id_copy = variables.mappa.Machine_Id;
	variables.mappa.HW_FW_version_copy = variables.mappa.HW_FW_versione;

	// copia valori per FF3
	variables.mappa.Machine_Id_copy_2 = variables.mappa.Machine_Id;
	variables.mappa.HW_FW_version_copy_2 = variables.mappa.HW_FW_versione;
	variables.mappa.year_month_copy = variables.mappa.Machine_Id;
	variables.mappa.day_Hour_copy = variables.mappa.HW_FW_versione;
	variables.mappa.minute_second_copy = variables.mappa.Machine_Id;
	
	mems_int_value = 1;

	switch (variables.mappa.Configuration_register & THRESHOLD_MASK)
	{
	case THRESHOLD_0G1:
		{
			for (int i = 0; i < NUM_OTHER_FREQ; i++)
			{
				Threshold[i] = ASCE_Thr_THRES_0G1[i]; //  threshold @ 0.1g
			}
			break;
		}
	case THRESHOLD_ASCE_25_06:
		{
			for (int i = 0; i < NUM_ASCE_FREQ; i++)
			{
				Threshold[i] = ASCE_Thr_ASCE[i]; //  threshold variabile
			}
			for (i = NUM_ASCE_FREQ; i < NUM_OTHER_FREQ; i++)
			{
				Threshold[i] = 16384;
			}

			break;
		}
	case THRESHOLD_0G0875:
		{
			for (int i = 0; i < NUM_OTHER_FREQ; i++)
			{
				Threshold[i] = ASCE_Thr_0G0875[i]; //  threshold @ 0.0875 g
			}
			break;
		}
	case THRESHOLD_CUSTOM:
	default:
		{
			// 0 .. 1 Hz
			for (i = 0; i < step[0]; i++)
			{
				Threshold[i] = 24384; //  threshold
			}
			// 1 .. 1.33 Hz
			// calcola m e q


			m_value = (variables.mappa.threshold_freq_1_33 - variables.mappa.threshold_freq_1_00) / (0.33); // (y2-y1)/(1.33-1 Hz)
			q_value = variables.mappa.threshold_freq_1_00 - m_value * 1; // y1 -m *x1(=1Hz)

			for (i = step[0]; i < step[1]; i++)
			{

				Threshold[i] = (m_value*i*bin_value + q_value) / 0.061041666 + 0.5; // threshold
			}
			
			
			// 1.33 .. 2 Hz
			// calcola m e q

			m_value = (variables.mappa.threshold_freq_2_00 - variables.mappa.threshold_freq_1_33) / (0.67); // (y2-y1)/(2-1.33 Hz)
			q_value = variables.mappa.threshold_freq_1_33 - m_value * 1.33; // y1 -m *x1(=1.33Hz)

			for (i = step[1]; i < step[2]; i++)
			{

				Threshold[i] = (m_value*i*bin_value + q_value) / 0.061041666 + 0.5; // threshold
			}
			
			// 2 .. 2.5 Hz
			// calcola m e q
			m_value = (variables.mappa.threshold_freq_2_50 - variables.mappa.threshold_freq_2_00) / (0.5); // (y2-y1)/(2.5-2 Hz)
			q_value = variables.mappa.threshold_freq_2_00 - m_value * 2; // y1 -m *x1(=2Hz)

			for (i = step[2]; i < step[3]; i++)
			{

				Threshold[i] = (m_value*i*bin_value + q_value) / 0.061041666 + 0.5; // threshold
			}			

			// 2.5 .. 3.33 Hz
			// calcola m e q

			m_value = (variables.mappa.threshold_freq_3_33 - variables.mappa.threshold_freq_2_50) / (0.83); // (y2-y1)/(3.33-2.5 Hz)
			q_value = variables.mappa.threshold_freq_2_50 - m_value * 2.5; // y1 -m *x1(=2.5Hz)

			for (i = step[3]; i < step[4]; i++)
			{

				Threshold[i] = (m_value*i*bin_value + q_value) / 0.061041666 + 0.5; //  threshold
			}			

			
			// 3.33 .. 5 Hz
			// calcola m e q

			m_value = (variables.mappa.threshold_freq_5_00 - variables.mappa.threshold_freq_3_33) / (1.67); // (y2-y1)/(5-3.33 Hz)
			q_value = variables.mappa.threshold_freq_3_33 - m_value * 2.5; // y1 -m *x1(=2.5Hz)

			for (i = step[4]; i < step[5]; i++)
			{

				Threshold[i] = (m_value*i*bin_value + q_value) / 0.061041666 + 0.5; //  threshold
			}			

			// 5 .. 10 Hz
			// calcola m e q

			m_value = (variables.mappa.threshold_freq_10_00 - variables.mappa.threshold_freq_5_00) / (5); // (y2-y1)/(10-5 Hz)
			q_value = variables.mappa.threshold_freq_5_00 - m_value * 5; // y1 -m *x1(=5Hz)

			for (i = step[5]; i < step[6]; i++)
			{

				Threshold[i] = (m_value*i*bin_value + q_value) / 0.061041666 + 0.5; //  threshold
			}			
			break;
		} 
	} 
}


// Legge il valore dei DIP
void leggidip(void)
{
	variables.mappa.dip |= DIP_2_MASK;

	if (HAL_GPIO_ReadPin(DIP1_GPIO_Port, DIP1_Pin))			//leggo dip1 (Address)
	variables.mappa.dip &= ~0x01;
	if (HAL_GPIO_ReadPin(DIP2_GPIO_Port, DIP2_Pin))			//leggo dip2 (Baudrate)
	variables.mappa.dip &= ~0x02;
}

void leggidip_addr(void)
{
	variables.mappa.dip |= DIP_4_MASK;

	if (HAL_GPIO_ReadPin(DIP_ADDR_1_GPIO_Port, DIP_ADDR_1_Pin))			//leggo dip1 (Address)
	variables.mappa.dip &= ~0x04;
	if (HAL_GPIO_ReadPin(DIP_ADDR_2_GPIO_Port, DIP_ADDR_2_Pin))			//leggo dip2 (Address)
	variables.mappa.dip &= ~0x08;
	if (HAL_GPIO_ReadPin(DIP_ADDR_3_GPIO_Port, DIP_ADDR_3_Pin))			//leggo dip3 (Address)
	variables.mappa.dip &= ~0x10;
	if (HAL_GPIO_ReadPin(DIP_ADDR_4_GPIO_Port, DIP_ADDR_4_Pin))			//leggo dip4 (Address)
	variables.mappa.dip &= ~0x20;
}

// set baudrate e address in funzione del dip switch
void dip_settings(void)
{
	// Dip 1 set EV commutation: NO or NC
	if (!(variables.mappa.dip & DIP_VALVE_MASK))    //dip 1 = OFF -> Elettrovalvola NO
	{
		variables.mappa.Status_2 |= EV_NORMALLY_OPEN;
	}

	else	// Elettrovalvola NC
	{		
		variables.mappa.Status_2 &= ~EV_NORMALLY_OPEN; // EV NC
	}
	
	// set Modbus Communication
	if (!(variables.mappa.dip & DIP_4_SET_FLASH_MASK))	// dip 4 è giù
	{
			//****************************************************************
			//*** setto indirizzo, baud, parity da flash ***
			//****************************************************************


			//*** setto baud rate da flash ***
			if(variables.mappa.Baudrate == 2) //4800
			{
				huart1.Init.BaudRate = 4800;
			}
			else if(variables.mappa.Baudrate == 3) //9600
			{
				huart1.Init.BaudRate = 9600;
			}
			else if(variables.mappa.Baudrate == 4) //19200
			{
				huart1.Init.BaudRate = 19200;
			}
			else if(variables.mappa.Baudrate == 5) //38400
			{
				huart1.Init.BaudRate = 38400;
			}
			else if(variables.mappa.Baudrate == 6) //57600
			{
				huart1.Init.BaudRate = 57600;
			}
			else if(variables.mappa.Baudrate == 7) //115200
			{
				huart1.Init.BaudRate = 115200;
			}
			else if(variables.mappa.Baudrate == 0) //1200
			{
				huart1.Init.BaudRate = 1200;
			}
			else // if (variables.mappa.Baudrate == 1) //2400
			{
				huart1.Init.BaudRate = 2400;
			}

			//*** setto parity ***
			if(variables.mappa.Parity == 0x02)
			{
				huart1.Init.Parity = UART_PARITY_EVEN;
				huart1.Init.WordLength = UART_WORDLENGTH_9B;
			}
			else if(variables.mappa.Parity == 0x01)
			{
				huart1.Init.Parity = UART_PARITY_ODD;
				huart1.Init.WordLength = UART_WORDLENGTH_9B;
			}
			else
			{
				huart1.Init.Parity = UART_PARITY_NONE;
				huart1.Init.WordLength = UART_WORDLENGTH_8B;
			}
		
	}
	//****************************************************************
	//*** setto indirizzo, baud, parity, delay da DIP ***
	//****************************************************************
	else
	{
		
		// fisso baudrate
		huart1.Init.BaudRate = 1200;


		ritardo = 1;           //imposto ritardo alla risposta (in cicli macchina)
		address_copy = 1;
		huart1.Init.Parity = UART_PARITY_NONE;
		huart1.Init.WordLength = UART_WORDLENGTH_8B;

	}

	if (variables.mappa.dip & DIP_4_MASK)	// almeno uno dei dip da 1,2,3 è alzato
	{
		address_copy = ((variables.mappa.dip & DIP_4_MASK) >> 2);		// setto indirizzo
		
	}
	else		// nessun dip alzato
	{
		address_copy = 1;				
	}

	
	// setto UART
	if (HAL_RS485Ex_Init(&huart1, UART_DE_POLARITY_HIGH, 0, 0) != HAL_OK)
	{
		Error_Handler();
	}

}


void Init_memory(void)
{
	// recupero dati da tarature e settaggi
	variables.mappa.command = COMANDO_LETTURA_FLASH_TARATURE;
	check_command();
	HAL_IWDG_Refresh(&hiwdg); /* (6) ricarico WDT*/	
	check_command(); // eseguo due volte per gestire eventuale nuovo comando causato da FLASH fail
	HAL_IWDG_Refresh(&hiwdg); /* (6) ricarico WDT*/
	variables.mappa.command = COMANDO_LETTURA_FLASH_SETTAGGI;
	check_command();
	HAL_IWDG_Refresh(&hiwdg); /* (6) ricarico WDT*/
	check_command(); // eseguo due volte per gestire eventuale nuovo comando causato da FLASH fail
	HAL_IWDG_Refresh(&hiwdg); /* (6) ricarico WDT*/
	
	// recupero l'ultimo sisma se c'è stato
	read_eeprom_index();
	if (variables.mappa.valid_events_in_Eeprom)
	{
		if (variables.mappa.index_n)
		{
			read_eeprom_cluster(variables.mappa.index_n - 1);
		}
		else
		{
			read_eeprom_cluster(MAX_NUMBER_OF_EVENTS);			
		}
	}
	HAL_IWDG_Refresh(&hiwdg); /* (6) ricarico WDT*/
	
	// leggo i rumori di fondo salvati giornalmente e i working days e il vecchio status
	read_eeprom(INIZIO_EEPROM_LOGGING_MAX_VALUES, (unsigned char *)&variables.mappa.MAX_FFT_H_0, (unsigned char *)&variables.mappa.MAX_FFT_V_63 + 2);
	read_eeprom(INIZIO_EEPROM_WORKING_DAYS, (unsigned char *)&variables.mappa.Working_days, (unsigned char *)&variables.mappa.Working_days + 2);
	read_eeprom(INIZIO_EEPROM_STATUS_SAVED, (unsigned char *)&status_copy, (unsigned char *)&status_copy + 2);

	HAL_IWDG_Refresh(&hiwdg); /* (6) ricarico WDT*/
	 
	if (variables.mappa.MAX_FFT_H_0 > 16384)	// la memoria è vergine
	variables.mappa.command = COMANDO_MAX_FFT_RESTART; // azzero il rumore di fondo
	
	if (!(HAL_GPIO_ReadPin(TEST_PIN_GPIO_Port, TEST_PIN_Pin)))
		// SDT 24
	{
		board_type = SDT24;
		red_led_off	= 0;
		red_led_on	= 1;
		led_blue_off = 0;
		led_blue_on = 1;
		led_green_off = 0;
		led_green_on = 1;		
		service_time = 365 * 5; // 5 anni;
	}
	// SDT 23
	else
	{
		board_type = SDT23;
		red_led_off	= 1;
		red_led_on	= 0;
		led_blue_off = 1;
		led_blue_on = 0;
		led_green_off = 1;
		led_green_on = 0;
		service_time = (365 * 3); // 3 anni
	}

}