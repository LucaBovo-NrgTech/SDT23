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

#include "main.h"
#include "Memory_Map.h"
#include "Aux_functions.h"
#include "Flash.h"
#include "PWM_uscita.h"




extern variables_type variables;
extern uint8_t added_status;



void PWM_update(void)
{
	unsigned short MM;
	
	if (added_status & TEMPORARY_ALARM_FORCED)
		variables.mappa.Seismic_Level = 16;			// forzo uscita a 20 mA
	
	if ((variables.mappa.Status & STATE_MASK) & (FAULT_DETECTED | WARM_UP_STATE))
		variables.mappa.Seismic_Level = 0;     		// forzo uscita a 4mA

	
	if (variables.mappa.command != COMANDO_TARATURA_PWM)		// ciclo normale (no taratura)
	{
		
		//**************************
		//calcolo mappa.I_out
		//**************************
		
		if(variables.mappa.In_stop - variables.mappa.In_start)				// verifico sia <> 0
			MM = ((variables.mappa.Out_stop - variables.mappa.Out_start) / (variables.mappa.In_stop - variables.mappa.In_start));

		variables.mappa.I_out = (variables.mappa.Out_start + (MM * (variables.mappa.Seismic_Level - variables.mappa.In_start)));

			
			//	uscita ritrasmessa in corrente
			{
				// assicuro i limiti entro 0-22 mA
				if (variables.mappa.I_out > 22000)
					variables.mappa.I_out = 22000;
				if (variables.mappa.I_out < 0)
					variables.mappa.I_out = 0;
				
			}

		// se c'è un allarme di tilt, il 4-20 va a 22 mA per 5 secondi
		if ( (forced_4_20_mA == 1) && (HAL_GetTick() - start_time_force_4_20_mA < 5000))		
			variables.mappa.I_out = 22000;

			
			//**************************
			//calcolo mappa.PWM_Value
			//**************************
			variables.mappa.PWM_Value = ((variables.mappa.I_out - variables.mappa.q_I_out) / variables.mappa.m_I_out);

			// verifico limiti
			if (variables.mappa.PWM_Value > 6400)
			{
				variables.mappa.PWM_Value = 6400;
			}
			if (variables.mappa.PWM_Value < 100)
			{
				variables.mappa.PWM_Value = 100;
			}
	}
	
		//************************************************************
		//Carica valore nel PWM
	__HAL_TIM_SET_COMPARE(&PWM_timer, PWM_Channel, variables.mappa.PWM_Value);
	
	
		//************************************************************
			
}

/* [] END OF FILE */
