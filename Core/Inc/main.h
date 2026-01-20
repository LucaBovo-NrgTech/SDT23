/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32g0xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
	/* USER CODE BEGIN Includes */

	extern	I2C_HandleTypeDef hi2c1;

	extern		IWDG_HandleTypeDef hiwdg;

	extern		RTC_HandleTypeDef hrtc;

	extern		SPI_HandleTypeDef hspi1;
	extern		DMA_HandleTypeDef hdma_spi1_rx;
	extern		DMA_HandleTypeDef hdma_spi1_tx;

	extern		TIM_HandleTypeDef htim1;
	extern		TIM_HandleTypeDef htim3;
	
	extern		UART_HandleTypeDef huart1;
	extern		DMA_HandleTypeDef hdma_usart1_rx;
	extern		DMA_HandleTypeDef hdma_usart1_tx;
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
		// Uart requested post Init
	extern unsigned char address_copy;
	extern unsigned char   RX_UARTBuffer[];
/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */
	// define per operazioni come acquisizione, DFT, ecc
#define NUM_SAMPLE_ACC 128
#define SAMPLE_OFFSET	(NUM_SAMPLE_ACC-128)			// l'offset è il sottraendo
#define X_AXE			0
#define Y_AXE			1
#define Z_AXE			2
#define XYZ_SPAN_STD	85
#define XYZ_ZERO_STD	0
#define NUM_ASCE_FREQ 41
#define NUM_OTHER_FREQ 50
#define NUM_BINS	63		
	
	
	
	
#define THRES_TYPE	4

#define THRES_ASCE			1
#define THRES_0G1			2
#define THRES_0G0875		4

#define SETTINGS_N		10	

	extern		signed short Threshold[NUM_OTHER_FREQ];	
	
	
	/* Counters/Timers */
	extern		uint16_t counter1, counter2, counter3, counter4, counter5, counter6;
	extern		uint32_t counter1ms;
	extern		uint8_t timeout100ms, timeout500ms, timeout1s, timeout1m, timeout24h;
	extern		uint8_t timeoutISR100ms, timeoutISR500ms, timeoutISR1s, timeoutISR1m, timeoutISR24h;
	extern		uint8_t toggle100ms, toggle500ms;
	
	
	/* Global Vars */
	extern		int16_t accVectorX[NUM_SAMPLE_ACC];
	extern		int16_t accVectorY[NUM_SAMPLE_ACC];
	extern		int16_t accVectorZ[NUM_SAMPLE_ACC];
	extern		int16_t accVectorH[NUM_SAMPLE_ACC];
	extern		int32_t meanAccX;
	extern		int32_t meanAccY;
	extern		int32_t meanAccZ;
	extern		int16_t PGAX; // peak Ground Accelerations
	extern		int16_t PGAY;
	extern		int16_t PGAZ;
	extern		int16_t PGAH;
	extern		int16_t PGAV;
	extern		uint8_t accSMAX; // Simple Mobile Mean of absolute values (similar to mean power)
	extern		uint8_t accSMAY;
	extern		uint8_t accSMAZ;
	extern		uint8_t accSMAH;
	extern		uint8_t accSMAV;
	extern		uint8_t accRMSX; // Acceleration Root Mean Square (Mean Power)
	extern		uint8_t accRMSY;
	extern		uint8_t accRMSZ;
	extern		uint8_t accRMSH;
	extern		uint8_t accRMSV;
	extern		uint8_t accXSampIndex, accYSampIndex, accZSampIndex, accHSampIndex;
	extern		char tempVector[NUM_SAMPLE_ACC];
	extern		uint8_t tiltAngle; // multiplied by 0.6716 return the angle in degree.
	extern		uint8_t tiltAlarm; // 0=no dangerous tilt, 1=5°tilt, 2=15° tilt
	
	extern uint16_t service_time;
	extern uint8_t	board_type;
	extern uint8_t	red_led_off;
	extern uint8_t red_led_on;
	extern uint8_t	led_blue_off;
	extern uint8_t	led_blue_on;
	extern uint8_t	led_green_off;
	extern uint8_t	led_green_on;
	
	extern 	uint8_t alarm_not_triggered, alarm_triggered;

	// NRG-BUS
	extern uint8_t deviceSettingsVector[SETTINGS_N];	// see "Device Settings Vector.ods" for details
	extern uint8_t devAddress;
	


	
/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

#define PWM_timer		        htim1
#define PWM_Channel             TIM_CHANNEL_1	

#define PWM_timer2		        htim3
#define PWM_Channel2            TIM_CHANNEL_2	

#define MB_slave_Uart	        huart1
#define MB_slave_IRQ_Handler    USART1_IRQHandler
	
	
#define UART_CLEAR_RTOF USART_ICR_RTOCF
	
//#define OLD
//#define OLD_INIT

	/* USER CODE END Includes */

	/* Exported types ------------------------------------------------------------*/
	/* USER CODE BEGIN ET */

	/* USER CODE END ET */

	/* Exported constants --------------------------------------------------------*/
	/* USER CODE BEGIN EC */

	/* USER CODE END EC */

	/* Exported macro ------------------------------------------------------------*/
	/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define TIM14_OUT_Pin GPIO_PIN_0
#define TIM14_OUT_GPIO_Port GPIOF
#define SPI_CS_Pin GPIO_PIN_4
#define SPI_CS_GPIO_Port GPIOA
#define MEMS_INT_Pin GPIO_PIN_0
#define MEMS_INT_GPIO_Port GPIOB
#define MEMS_INT_EXTI_IRQn EXTI0_1_IRQn
#define RELE_2_Pin GPIO_PIN_1
#define RELE_2_GPIO_Port GPIOB
#define RELE_3_Pin GPIO_PIN_2
#define RELE_3_GPIO_Port GPIOB
#define LED_ROSSO_Pin GPIO_PIN_10
#define LED_ROSSO_GPIO_Port GPIOB
#define LED_BLUE_Pin GPIO_PIN_11
#define LED_BLUE_GPIO_Port GPIOB
#define LED_VERDE_Pin GPIO_PIN_12
#define LED_VERDE_GPIO_Port GPIOB
#define DIP1_Pin GPIO_PIN_13
#define DIP1_GPIO_Port GPIOB
#define DIP2_Pin GPIO_PIN_14
#define DIP2_GPIO_Port GPIOB
#define DIG_IN_Pin GPIO_PIN_6
#define DIG_IN_GPIO_Port GPIOC
#define MANUAL_RESET_Pin GPIO_PIN_11
#define MANUAL_RESET_GPIO_Port GPIOA
#define RELE_1_Pin GPIO_PIN_15
#define RELE_1_GPIO_Port GPIOA
#define TEST_PIN_Pin GPIO_PIN_0
#define TEST_PIN_GPIO_Port GPIOD
#define DIP_ADDR_1_Pin GPIO_PIN_1
#define DIP_ADDR_1_GPIO_Port GPIOD
#define DIP_ADDR_2_Pin GPIO_PIN_2
#define DIP_ADDR_2_GPIO_Port GPIOD
#define DIP_ADDR_3_Pin GPIO_PIN_3
#define DIP_ADDR_3_GPIO_Port GPIOD
#define DIP_ADDR_4_Pin GPIO_PIN_3
#define DIP_ADDR_4_GPIO_Port GPIOB
#define VDD_EE_Pin GPIO_PIN_4
#define VDD_EE_GPIO_Port GPIOB
#define EE_BUSY_Pin GPIO_PIN_5
#define EE_BUSY_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
