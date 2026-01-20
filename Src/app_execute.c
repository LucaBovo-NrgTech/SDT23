#include "main.h"
#include "app_execute.h"
#include "stdio.h"
#include "Memory_Map.h"
#include "uart.h"
#include "PWM_uscita.h"
#include "Aux_functions.h"
#include "LIS3DH.h"
#include "AccMeas_func.h"
#include "DComp_func.h"
#include "SoftTimer.h"
#include "Dig_IO.h"
#include "Scheduler.h"
#include "Logging.h"
#include "I2c_memory.h"
#include "Init_procedure.h"

extern variables_type variables;
extern enum fsm_Init_type fsm_Init;
extern unsigned short scheduler;


extern float filter;




void post_HAL_Init(void)
{
	
	// I2C post init
	HAL_GPIO_WritePin(VDD_EE_GPIO_Port, VDD_EE_Pin, GPIO_PIN_SET); // abilito alimentazione a eeprom
	
	// PWM timer init
	if (HAL_TIM_OC_Init(&PWM_timer) != HAL_OK)
	{
		Error_Handler();
	}
	if (HAL_TIM_OC_Start(&PWM_timer, PWM_Channel) != HAL_OK)
	{
		Error_Handler();
	}
	if (HAL_TIM_OC_Start(&PWM_timer, PWM_Channel2) != HAL_OK)
	{
		Error_Handler();
	}
	__HAL_TIM_ENABLE_IT(&PWM_timer, TIM_IT_CC1 | TIM_IT_CC2);
	
	//	HAL_TIM_OC_Init(&PWM_timer2);
	//	HAL_TIM_OC_Start(&PWM_timer2, PWM_Channel2);

		// UART post init
	MB_slave_Uart.Instance->CR2 |= UART_RECEIVER_TIMEOUT_ENABLE; // Abilita Timeout 3,5 ch per silenzio Modbus
	MB_slave_Uart.Instance->CR1 |= USART_CR1_RTOIE; // Abilita interrupt su Timeout 3,5 ch per silenzio Modbus
	MB_slave_Uart.Instance->RTOR = 40; // Timeout di 4 ch
	
	address_copy = 1;
	
	HAL_UART_Receive_DMA(&MB_slave_Uart, &RX_UARTBuffer[0], UART_485_RX_BUFFER_SIZE);
	
	// SPI post init
//	HAL_GPIO_WritePin(SPI_CS_GPIO_Port, SPI_CS_Pin, 1);  // CS = 1

	// RTC post init

}




void app_execute(void)
{
	
	post_HAL_Init();

	//	// allarme in sicurezza positiva
		HAL_GPIO_WritePin(RELE_1_GPIO_Port, RELE_1_Pin, 0);            		// apertura relè allarme
		HAL_GPIO_WritePin(RELE_2_GPIO_Port, RELE_2_Pin, 0);           		// apertura elettrovalvola
		HAL_GPIO_WritePin(RELE_3_GPIO_Port, RELE_3_Pin, 0);              	// apro relè fault
	
	
	Init_memory();
	
	variables.mappa.Machine_Id = MACHINE_ID; 
	variables.mappa.HW_FW_versione = FW_VER;
	


	//*****************************************************************************
	// Inizializzazione delle variabili
	//*****************************************************************************

	set_structure_attribute();
	init_variables();
	
	leggidip();
	leggidip_addr();
	dip_settings();
	
	HAL_GPIO_WritePin(RELE_1_GPIO_Port, RELE_1_Pin, alarm_not_triggered); // chiusura relè allarme
	HAL_GPIO_WritePin(RELE_2_GPIO_Port, RELE_2_Pin, alarm_not_triggered); // chiusura elettrovalvola
	HAL_GPIO_WritePin(RELE_3_GPIO_Port, RELE_3_Pin, 0); // apro relè fault

//	if (!(variables.mappa.Status & ALARM_DETECTED))
		// ciclo i colori del led RGB
	Led_color_cycle();
	filter = 0.01;

	
	while (1)
	{

		InitProcedure_func(); // procedura di inizializzazione
		
		HAL_IWDG_Refresh(&hiwdg); /* (6) ricarico WDT*/
				
		UARTSpin(); // per Modbus

						
		check_command();
		
		check_scheduler();
	
		PWM_update(); // aggiorno uscita analogica
		
		if (scheduler & CHECK_TILT_ALARM)
		{
			TiltAlarmDetection_func();
			scheduler &= ~CHECK_TILT_ALARM;		
		}
		
		check_Dig_IO();

		
	}
}



