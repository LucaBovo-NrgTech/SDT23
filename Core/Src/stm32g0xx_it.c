/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    stm32g0xx_it.c
  * @brief   Interrupt Service Routines.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stm32g0xx_it.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "LIS3DH.h"
#include "main.h"
#include "Memory_Map.h"
#include <math.h>
#include "AccMeas_func.h"
#include "UtilityFunctions.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */

/* USER CODE END TD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define SCALE_FACT_ACC	192
#define G_IDEAL			16384/SCALE_FACT_ACC
#define HYSTERESIS		512
#define MEDIA_POINT		64			// corrispondenti a 25 sps


/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
enum State
{
	TAKE_SAMPLE_AND_AVG,
	LINEARIZE_SAMPLES,
	CREATE_ACC_VECTORS,
	SEND_SAMPLES_TO_MODBUS
};
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
double double_temp;

uint8_t mems_int_value;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* External variables --------------------------------------------------------*/
extern DMA_HandleTypeDef hdma_spi1_rx;
extern DMA_HandleTypeDef hdma_spi1_tx;
extern TIM_HandleTypeDef htim1;
extern DMA_HandleTypeDef hdma_usart1_rx;
extern DMA_HandleTypeDef hdma_usart1_tx;
extern UART_HandleTypeDef huart1;
/* USER CODE BEGIN EV */
extern variables_type variables;
extern unsigned short scheduler;
/* USER CODE END EV */

/******************************************************************************/
/*           Cortex-M0+ Processor Interruption and Exception Handlers          */
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */
void NMI_Handler(void)
{
  /* USER CODE BEGIN NonMaskableInt_IRQn 0 */

  /* USER CODE END NonMaskableInt_IRQn 0 */
  /* USER CODE BEGIN NonMaskableInt_IRQn 1 */

  /* USER CODE END NonMaskableInt_IRQn 1 */
}

/**
  * @brief This function handles Hard fault interrupt.
  */
void HardFault_Handler(void)
{
  /* USER CODE BEGIN HardFault_IRQn 0 */

  /* USER CODE END HardFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_HardFault_IRQn 0 */
    /* USER CODE END W1_HardFault_IRQn 0 */
  }
}

/**
  * @brief This function handles System service call via SWI instruction.
  */
void SVC_Handler(void)
{
  /* USER CODE BEGIN SVC_IRQn 0 */

  /* USER CODE END SVC_IRQn 0 */
  /* USER CODE BEGIN SVC_IRQn 1 */

  /* USER CODE END SVC_IRQn 1 */
}

/**
  * @brief This function handles Pendable request for system service.
  */
void PendSV_Handler(void)
{
  /* USER CODE BEGIN PendSV_IRQn 0 */

  /* USER CODE END PendSV_IRQn 0 */
  /* USER CODE BEGIN PendSV_IRQn 1 */

  /* USER CODE END PendSV_IRQn 1 */
}

/**
  * @brief This function handles System tick timer.
  */
void SysTick_Handler(void)
{
  /* USER CODE BEGIN SysTick_IRQn 0 */


  /* USER CODE END SysTick_IRQn 0 */
  HAL_IncTick();
  /* USER CODE BEGIN SysTick_IRQn 1 */

  /* USER CODE END SysTick_IRQn 1 */
}

/******************************************************************************/
/* STM32G0xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32g0xx.s).                    */
/******************************************************************************/

/**
  * @brief This function handles EXTI line 0 and line 1 interrupts.
  */
void EXTI0_1_IRQHandler(void)
{
  /* USER CODE BEGIN EXTI0_1_IRQn 0 */
	static uint8_t timeStep = TAKE_SAMPLE_AND_AVG;
	uint16_t i;
	static uint8_t accTimeoutCounter = 0;
	static int16_t tempVar16;
	static uint8_t dominantAxe = Y_AXE;

	static int16_t acc_X_vector[MEDIA_POINT];
	static int16_t acc_Y_vector[MEDIA_POINT];
	static int16_t acc_Z_vector[MEDIA_POINT];
	static uint8_t n = 0;
	static int16_t acc_X_avg, acc_Y_avg, acc_Z_avg;
	int32_t sum_X = 0, sum_Y = 0, sum_Z = 0;

	float coeff_fl = 0.01;

  /* USER CODE END EXTI0_1_IRQn 0 */
  HAL_GPIO_EXTI_IRQHandler(MEMS_INT_Pin);
  /* USER CODE BEGIN EXTI0_1_IRQn 1 */

	ReadLIS3DHRegs(INT1_SRC);                   			// resetto pin interrupt
		

	HAL_IWDG_Refresh(&hiwdg); /* (6) ricarico WDT*/



	if (variables.mappa.Status & LIS3DH_INITIALIZED)
	{
		variables.mappa.LIS3DH_Status_register = ReadLIS3DHRegs(STATUS_REG2);       		// read status register
		
		// piazza i valori nel vettore
		acc_X_vector[n] = ReadXAccFromLIS3DH();        	// Read the 16bit acceleration
		acc_Y_vector[n] = ReadYAccFromLIS3DH();        	// Read the 16bit acceleration
		acc_Z_vector[n] = ReadZAccFromLIS3DH();        	// Read the 16bit acceleration

		n++;
		if(n < MEDIA_POINT)
		{
		}
		else
		{
			// esegui la somma
			for(i = 0 ; i < MEDIA_POINT ; i++)
			{
				sum_X += acc_X_vector[i];
				sum_Y += acc_Y_vector[i];
				sum_Z += acc_Z_vector[i];
			}
			// fanne la media
			acc_X_avg = sum_X / MEDIA_POINT;
			acc_Y_avg = sum_Y / MEDIA_POINT;
			acc_Z_avg = sum_Z / MEDIA_POINT;

			// azzero indice
			n = 0;

			// azzero somme
			sum_X = 0;
			sum_Y = 0;
			sum_Z = 0;

			// esegui il passo successivo
			timeStep = LINEARIZE_SAMPLES;			
		}



		

		if (timeStep == LINEARIZE_SAMPLES)
		{

			variables.mappa.accXActualVal = acc_X_avg;
			variables.mappa.accYActualVal = acc_Y_avg;
			variables.mappa.accZActualVal = acc_Z_avg;
			timeStep = CREATE_ACC_VECTORS;




			// calcolo m e q per taratura su due punti (eventuale)
			variables.mappa.accXLinearizedVal = variables.mappa.accXActualVal * variables.mappa.m_Acc_X + variables.mappa.q_Acc_X;
			variables.mappa.accYLinearizedVal = variables.mappa.accYActualVal * variables.mappa.m_Acc_Y + variables.mappa.q_Acc_Y;
			variables.mappa.accZLinearizedVal = variables.mappa.accZActualVal * variables.mappa.m_Acc_Z + variables.mappa.q_Acc_Z;

			// media mobile
			variables.mappa.AVG_asse_X = variables.mappa.accXLinearizedVal * coeff_fl + variables.mappa.AVG_asse_X * (1 - coeff_fl);
			variables.mappa.AVG_asse_Y = variables.mappa.accYLinearizedVal * coeff_fl + variables.mappa.AVG_asse_Y * (1 - coeff_fl);
			variables.mappa.AVG_asse_Z = variables.mappa.accZLinearizedVal * coeff_fl + variables.mappa.AVG_asse_Z * (1 - coeff_fl);

			// verifico che i dati siano coerenti (almeno un asse ha 1g) 
			if((Abs(variables.mappa.AVG_asse_X) < 10000 &&
				Abs(variables.mappa.AVG_asse_Y) < 10000 &&
				Abs(variables.mappa.AVG_asse_Z) < 10000) &&
				(variables.mappa.Configuration_register & ENABLE_LIS3DH_INCONSISTENT_DATA) )		// abilitata la lettura dei parametri errati
			{
				variables.mappa.Status |= LIS3DH_INCONSISTENT_DATA;
			}
			else
			{
				variables.mappa.Status &= ~LIS3DH_INCONSISTENT_DATA;
			}

		}
		else if (timeStep == CREATE_ACC_VECTORS)	// conditioning and mean calculation of the samples
			{
				meanAccX = 0;
				meanAccY = 0;
				meanAccZ = 0;
				for (i = 0; i < NUM_SAMPLE_ACC - 1; i++)	// prepare space for next sample and add the sample for the mean
					{
						accVectorX[i] = accVectorX[i + 1];     	// X axis space for next number
						meanAccX += accVectorX[i + 1];     		// X axis accumulate for mean calculation

						accVectorY[i] = accVectorY[i + 1];     	// Y axis space for next number
						meanAccY += accVectorY[i + 1];     		// Y axis accumulate for mean calculation

						accVectorZ[i] = accVectorZ[i + 1];     	// Z axis space for next number
						meanAccZ += accVectorZ[i + 1];     		// Z axis accumulate for mean calculation

						accVectorH[i] = accVectorH[i + 1];     	// H axis space for next number
					}

				tempVar16 = variables.mappa.accXLinearizedVal;      	// pick the last value

					accVectorX[NUM_SAMPLE_ACC - 1] = tempVar16;

				tempVar16 = variables.mappa.accYLinearizedVal;      	// pick the last value

					accVectorY[NUM_SAMPLE_ACC - 1] = tempVar16;

				tempVar16 = variables.mappa.accZLinearizedVal;      	// pick the last value

					accVectorZ[NUM_SAMPLE_ACC - 1] = tempVar16;

				meanAccX = meanAccX / NUM_SAMPLE_ACC;
				meanAccY = meanAccY / NUM_SAMPLE_ACC;
				meanAccZ = meanAccZ / NUM_SAMPLE_ACC;

				double_temp = (hypot((double)(accVectorY[NUM_SAMPLE_ACC - 1]), (double)(accVectorZ[NUM_SAMPLE_ACC - 1])));      	// geometric sum;

				accVectorH[NUM_SAMPLE_ACC - 1] = (int16_t)double_temp;

				// Find the PGA (Peak Ground Acceleration for every axe)

				PGAX = PGAInVect(accVectorX, NUM_SAMPLE_ACC, SAMPLE_OFFSET);
				PGAY = PGAInVect(accVectorY, NUM_SAMPLE_ACC, SAMPLE_OFFSET);
				PGAZ = PGAInVect(accVectorZ, NUM_SAMPLE_ACC, SAMPLE_OFFSET);
				PGAH = PGAInVect(accVectorH, NUM_SAMPLE_ACC, SAMPLE_OFFSET);
				PGAV = PGAX;

				// Find the dominant horizontal axe
				if(Abs(PGAY) > (Abs(PGAZ) + HYSTERESIS))	// Y is the dominant axe? (+Hyst)
				{
					if (dominantAxe == Z_AXE)	// was the Z the dominant?
						{
							dominantAxe = Y_AXE;
						}
				}
				else if(Abs(PGAZ) > (Abs(PGAY) + HYSTERESIS))	// Z is the dominant axe? (+Hyst)
				{
					if (dominantAxe == Y_AXE)	// was the Z the dominant?
						{
							dominantAxe = Z_AXE;
						}
				}

				if (dominantAxe == Y_AXE)
				{
					if (accVectorY[NUM_SAMPLE_ACC - 1] < 0)	// is negative the single vector?
						{
							accVectorH[NUM_SAMPLE_ACC - 1] = -accVectorH[NUM_SAMPLE_ACC - 1];
						}
				}
				else if (dominantAxe == Z_AXE)
				{
					if (accVectorZ[NUM_SAMPLE_ACC - 1] < 0)	// is negative the single vector?
						{
							accVectorH[NUM_SAMPLE_ACC - 1] = -accVectorH[NUM_SAMPLE_ACC - 1];
						}
				}
				else	// impossible!
					{
						dominantAxe = Y_AXE;
					}



				timeStep = SEND_SAMPLES_TO_MODBUS;
			}
		else if (timeStep == SEND_SAMPLES_TO_MODBUS)		// confirm to the accelerometer the sample reception
			{
				// copy array value in Modbus

				// Mean acceleration
				variables.mappa.mean_Acc_X = meanAccX;
				variables.mappa.mean_Acc_Y = meanAccY;
				variables.mappa.mean_Acc_Z = meanAccZ;

				// PGA
				variables.mappa.PGA_X = PGAX;
				variables.mappa.PGA_Y = PGAY;
				variables.mappa.PGA_Z = PGAZ;
				variables.mappa.PGA_H = PGAH;
				variables.mappa.PGA_V = PGAV;


				variables.mappa.Status &= ~LIS3DH_DATA_READY;      	// reset the data ready flag
				variables.mappa.Status |= LIS3DH_ACQUISITION_COMPLETE;
				timeStep = TAKE_SAMPLE_AND_AVG;      			// come back to wait for data ready
			}
		else
		{
			timeStep = TAKE_SAMPLE_AND_AVG;     	// never here... but in case...
		}
	}
	
	
	// se c'è la richiesta di effettuare l'FFT, dai lo start
	if(scheduler & FFT_REQUEST)
	{
		scheduler &= ~FFT_REQUEST;
		scheduler |= START_FFT;
	}
	
	// leggo il valore del pin di interrupt; in questo punto dell'interruzione dovrebbe essere sempre 0
	mems_int_value = HAL_GPIO_ReadPin(MEMS_INT_GPIO_Port,MEMS_INT_Pin);
	
	
  /* USER CODE END EXTI0_1_IRQn 1 */
}

/**
  * @brief This function handles DMA1 channel 1 interrupt.
  */
void DMA1_Channel1_IRQHandler(void)
{
  /* USER CODE BEGIN DMA1_Channel1_IRQn 0 */

  /* USER CODE END DMA1_Channel1_IRQn 0 */
  HAL_DMA_IRQHandler(&hdma_spi1_rx);
  /* USER CODE BEGIN DMA1_Channel1_IRQn 1 */

  /* USER CODE END DMA1_Channel1_IRQn 1 */
}

/**
  * @brief This function handles DMA1 channel 2 and channel 3 interrupts.
  */
void DMA1_Channel2_3_IRQHandler(void)
{
  /* USER CODE BEGIN DMA1_Channel2_3_IRQn 0 */

  /* USER CODE END DMA1_Channel2_3_IRQn 0 */
  HAL_DMA_IRQHandler(&hdma_spi1_tx);
  HAL_DMA_IRQHandler(&hdma_usart1_rx);
  /* USER CODE BEGIN DMA1_Channel2_3_IRQn 1 */

  /* USER CODE END DMA1_Channel2_3_IRQn 1 */
}

/**
  * @brief This function handles DMA1 channel 4, channel 5, channel 6, channel 7 and DMAMUX1 interrupts.
  */
void DMA1_Ch4_7_DMAMUX1_OVR_IRQHandler(void)
{
  /* USER CODE BEGIN DMA1_Ch4_7_DMAMUX1_OVR_IRQn 0 */

  /* USER CODE END DMA1_Ch4_7_DMAMUX1_OVR_IRQn 0 */
  HAL_DMA_IRQHandler(&hdma_usart1_tx);
  /* USER CODE BEGIN DMA1_Ch4_7_DMAMUX1_OVR_IRQn 1 */

  /* USER CODE END DMA1_Ch4_7_DMAMUX1_OVR_IRQn 1 */
}

/**
  * @brief This function handles TIM1 capture compare interrupt.
  */
void TIM1_CC_IRQHandler(void)
{
  /* USER CODE BEGIN TIM1_CC_IRQn 0 */
	  /* Capture compare 1 event */
	if (__HAL_TIM_GET_FLAG(&htim1, TIM_FLAG_CC1) != RESET)
	{
		if (__HAL_TIM_GET_IT_SOURCE(&htim1, TIM_IT_CC1) != RESET)
		{
			{
				__HAL_TIM_CLEAR_IT(&htim1, TIM_IT_CC1);
	        
				htim1.Channel = HAL_TIM_ACTIVE_CHANNEL_CLEARED;
				
				TIM14_OUT_GPIO_Port->BSRR = (uint32_t)TIM14_OUT_Pin;
			}
		}
	}
	/* Capture compare 2 event */
	if (__HAL_TIM_GET_FLAG(&htim1, TIM_FLAG_CC2) != RESET)
	{
		if (__HAL_TIM_GET_IT_SOURCE(&htim1, TIM_IT_CC2) != RESET)
		{
			{
				__HAL_TIM_CLEAR_IT(&htim1, TIM_IT_CC2);
	        
				htim1.Channel = HAL_TIM_ACTIVE_CHANNEL_CLEARED;
				
				TIM14_OUT_GPIO_Port->BRR = (uint32_t)TIM14_OUT_Pin;
			}
		}
	}
	return;
  /* USER CODE END TIM1_CC_IRQn 0 */
  HAL_TIM_IRQHandler(&htim1);
  /* USER CODE BEGIN TIM1_CC_IRQn 1 */

  /* USER CODE END TIM1_CC_IRQn 1 */
}

/**
  * @brief This function handles USART1 global interrupt / USART1 wake-up interrupt through EXTI line 25.
  */
//void USART1_IRQHandler(void)
//{
//  /* USER CODE BEGIN USART1_IRQn 0 */
////
//  /* USER CODE END USART1_IRQn 0 */
//  HAL_UART_IRQHandler(&huart1);
//  /* USER CODE BEGIN USART1_IRQn 1 */
////
//  /* USER CODE END USART1_IRQn 1 */
//}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
