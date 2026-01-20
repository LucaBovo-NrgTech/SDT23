
#include "uart.h"
#include "UtilityFunctions.h"
#include "main.h"
#include "Memory_Map.h"

// extern variables
extern CRC_HandleTypeDef hcrc;
extern variables_type variables;
extern uint8_t added_status;
extern uint16_t meanAccYMod, meanAccZMod;
extern float TiltAngleX, TiltAngleZ;



// Requests and commands
#define REQ_SIMPLE_ST_CODE 			1
#define REQ_COMPLETE_ST_CODE 		2
#define REQ_SLAVE_WHOAMI_CODE		3
#define REQ_IO_ST_CODE				4
#define REQ_HORIZ_NOISE_CODE		5
#define REQ_VERT_NOISE_CODE			6
#define REQ_TILT_X_CODE				7
#define REQ_TILT_Y_CODE				8
#define REQ_TILT_Z_CODE				9

#define CMD_SLAVE_RST_CODE			127
#define CMD_SLAVE_ALM_CODE			128
#define CMD_SLAVE_OFS_CAL_CODE		129
#define CMD_SLAVE_N_REC_START_CODE	130
#define CMD_SLAVE_N_REC_STOP_CODE	131

// Requests and commands steps
#define SIMPLE_ST_STEP			4
#define COMPLETE_ST_STEP		5
#define SLAVE_WHOAMI_STEP		6
#define HORIZ_NOISE_STEP		7
#define VERT_NOISE_STEP			8
#define TILT_X_STEP				9
#define TILT_Y_STEP				10
#define TILT_Z_STEP				11

#define SLAVE_RST_STEP			127
#define SLAVE_ALM_STEP			128
#define SLAVE_OFS_CAL_STEP		129
#define SLAVE_N_REC_START_STEP	130
#define SLAVE_N_REC_STOP_STEP	131

#define SLAVE_UNKNOW_STEP		255


// Commands replies
#define CMD_IN_EXEC			1
#define CMD_NOT_ENABLED		3
#define CMD_UNKNOW			7

// node status
#define NODE_STATUS_RUN		0
#define NODE_STATUS_ALARM	1
#define NODE_STATUS_FAULT	2
#define NODE_STATUS_DISAB	3


#define METHANE				114

// Measure units
#define P_LEL_0_100		0x00
#define PPM_0_300		0x01
#define P_V_0_100		0x02
#define P_0_100			0x03
#define P_LEL_0_20		0x10
#define PPM_0_1000		0x11
#define P_V_0_30		0x12
#define P_0_50			0x13
#define P_LEL_0_50		0x20
#define PPM_0_20		0x21
#define P_V_15_25		0x22
#define P_0_25			0x23



#define NO_COMM_TIMEOUT		1800	//x1s. default is 30mins
#define NO_TX_TIMEOUT		10		//x5ms. default is 50ms (the tx time from master is around 25ms)
#define NUM_THRES_FREQ		53

#define D_S_D_ADDR_ADDR			1

#define TYPE_SDT24		100

#define IDA 161
#define IDB 29
#define IDC 153


#if (COMM_PROTOCOL==0)	// Proprietary protocol requested
uint8_t receivingStep = 0;
uint8_t txVector[150];
uint8_t txSendStatus; // 0=prepare reply, 1=send replay;
uint8_t noTXTimeCounter = 0;
uint16_t noCommTimeCounter = 0; // Very long timeout for communication

uint8_t tempU8;
int8_t tempI8;
uint16_t tempU16;
int16_t tempI16;
uint32_t tempU32;
int32_t tempI32;
#endif




#define MAX_MEAS_U16_NRG	65000

uint16_t float32ToMeasU16NRG(uint8_t scale, float val)
{
	switch (scale)
	{
	case 7:	// -200,+200
		if (val < -200)
		{
			tempI32 = -200;
		}
		else if (val > 200)
		{
			tempI32 = 200;
		}
		tempI32 = ((val + 200)*(MAX_MEAS_U16_NRG)) / 400;
		break;

	default:
		break;

	}

	return (uint16_t)(tempI32);
}

/**
  * @brief  This function manage the custom protocol.   
  * @retval void
  */

void STNH3MComControl_func(void)
{
	uint8_t i;
	uint8_t checkSum;



	
	checkSum = HAL_CRC_Calculate(&hcrc, (uint32_t*)RX_UARTBuffer, 2);
	if (checkSum != RX_UARTBuffer[2])	// checksum error?
	{
		return;	// come back to listen the first byte
	}
	else if (RX_UARTBuffer[1] != address_copy)	// the request is not for me (different address)?
	{
		return;	// come back to listen the first byte
	}

	
	// analisi messaggi
	if (RX_UARTBuffer[0] == REQ_SIMPLE_ST_CODE)		// the request is a simple state request
	{
		receivingStep = SIMPLE_ST_STEP;
	}
	else if (RX_UARTBuffer[0] == REQ_HORIZ_NOISE_CODE)	// the command is an identification
	{
		receivingStep = HORIZ_NOISE_STEP;
	}
	else if (RX_UARTBuffer[0] == REQ_TILT_X_CODE)	// the command is an identification
	{
		receivingStep = TILT_X_STEP;
	}
	else if (RX_UARTBuffer[0] == REQ_TILT_Y_CODE)	// the command is an identification
	{
		receivingStep = TILT_Y_STEP;
	}
	else if (RX_UARTBuffer[0] == REQ_TILT_Z_CODE)	// the command is an identification
	{
		receivingStep = TILT_Z_STEP;
	}
	else if (RX_UARTBuffer[0] == CMD_SLAVE_RST_CODE)		// the command is a reset
	{
		receivingStep = SLAVE_RST_STEP;
	}
	else if (RX_UARTBuffer[0]==CMD_SLAVE_N_REC_START_CODE)	// the command is a noise rec reset
	{
	receivingStep=SLAVE_N_REC_START_STEP;
	}	
	else		// bad command?
	{
		receivingStep = SLAVE_UNKNOW_STEP;
	}

	// analizzo gli step in ricezione
	switch (receivingStep)
	{
	case SIMPLE_ST_STEP:
		{
			txVector[0] = TYPE_SDT24; // prepare reply
			txVector[1] = address_copy; // prepare reply
			txVector[1] &= 0x0F; // clean high nibble
			txVector[1] |= (IDA << 4) & 0xF0;
			// prepare measure
			if (variables.mappa.Status & WARM_UP_STATE)	// warm-up?
			{
				txVector[2] = 0;
			}
			else
			{
				tempU16 = (variables.mappa.Seismic_Level_mill * 25) / 100; // adapted to NRG standard
				if (tempU16 > 252)
				{
					tempU16 = 252;
				}
				txVector[2] = (uint8_t)tempU16;
			}
					
			// prepare status
			if (variables.mappa.Status & ALARM_DETECTED)	// alarm?
			{
				txVector[3] = NODE_STATUS_ALARM;
			}
			else if (variables.mappa.Status & FAULT_DETECTED) // fault?
			{
				txVector[3] = NODE_STATUS_FAULT;
			}
			else if (variables.mappa.Status & WARM_UP_STATE) // warm-up?
			{
				txVector[3] = NODE_STATUS_DISAB;
			}
			else
			{
				txVector[3] = NODE_STATUS_RUN;
			}

			if (added_status & TEMPORARY_ALARM_FORCED)	// are we in alarm simulation?
			{
				txVector[2] = 252; // force max value
				txVector[3] = NODE_STATUS_ALARM; // force alarm
			}
					
			txVector[4] = HAL_CRC_Calculate(&hcrc, (uint32_t*)txVector, 4);

			// Trasmette dati in DMA
			HAL_UART_Transmit_DMA(&huart1, &txVector[0], 5);
			huart1.gState = HAL_UART_STATE_READY;

			HAL_UART_Receive_DMA(&huart1, &RX_UARTBuffer[0], UART_485_RX_BUFFER_SIZE);
					
		}
		break;


	case HORIZ_NOISE_STEP:
		{
			txVector[0] = TYPE_SDT24; // prepare reply
			txVector[1] = address_copy; // prepare reply
			txVector[1] &= 0x0F; // clean high nibble
			txVector[1] |= (IDA << 4) & 0xF0;
			// prepare measure
			for (i = 0; i < NUM_THRES_FREQ; i++)	// reset the DFT noise recording vectors
			{
				txVector[i + 2] = (char)(*(&variables.mappa.MAX_FFT_H_0 + i) / 26.2144);
				if (txVector[i + 2] > 250)
					txVector[i + 2] = 250;
			}
			txVector[NUM_THRES_FREQ + 2] = HAL_CRC_Calculate(&hcrc, (uint32_t*)txVector, (NUM_THRES_FREQ + 2));

			// Trasmette dati in DMA
			HAL_UART_Transmit_DMA(&huart1, &txVector[0], (NUM_THRES_FREQ + 3));
			huart1.gState = HAL_UART_STATE_READY;

			HAL_UART_Receive_DMA(&huart1, &RX_UARTBuffer[0], UART_485_RX_BUFFER_SIZE);
					
		}
		break;

	case TILT_X_STEP:
		{
			txVector[0] = TYPE_SDT24; // prepare reply
			txVector[1] = address_copy; // prepare reply
			txVector[1] &= 0x0F; // clean high nibble
			txVector[1] |= (IDA << 4) & 0xF0;

			tempU16 = float32ToMeasU16NRG(7, TiltAngleX);
			txVector[2] = tempU16 >> 8;
			txVector[3] = tempU16;
			txVector[4] = HAL_CRC_Calculate(&hcrc, (uint32_t*)txVector, 4);

			// Trasmette dati in DMA
			HAL_UART_Transmit_DMA(&huart1, &txVector[0], 6);
			huart1.gState = HAL_UART_STATE_READY;

			HAL_UART_Receive_DMA(&huart1, &RX_UARTBuffer[0], UART_485_RX_BUFFER_SIZE);
					
		}
		break;

	case TILT_Y_STEP:
		{
			txVector[0] = TYPE_SDT24; // prepare reply
			txVector[1] = address_copy; // prepare reply
			txVector[1] &= 0x0F; // clean high nibble
			txVector[1] |= (IDA << 4) & 0xF0;
			// prepare measure
			txVector[2] = 0;
			txVector[3] = 0;
			txVector[4] = HAL_CRC_Calculate(&hcrc, (uint32_t*)txVector, 4);

			// Trasmette dati in DMA
			HAL_UART_Transmit_DMA(&huart1, &txVector[0], 6);
			huart1.gState = HAL_UART_STATE_READY;

			HAL_UART_Receive_DMA(&huart1, &RX_UARTBuffer[0], UART_485_RX_BUFFER_SIZE);
					
		}
		break;

	case TILT_Z_STEP:
		{
			txVector[0] = TYPE_SDT24; // prepare reply
			txVector[1] = address_copy; // prepare reply
			txVector[1] &= 0x0F; // clean high nibble
			txVector[1] |= (IDA << 4) & 0xF0;
			// prepare measure
			tempU16 = float32ToMeasU16NRG(7, TiltAngleZ);
			txVector[2] = tempU16 >> 8;
			txVector[3] = tempU16;
			txVector[4] = HAL_CRC_Calculate(&hcrc, (uint32_t*)txVector, 4);

			// Trasmette dati in DMA
			HAL_UART_Transmit_DMA(&huart1, &txVector[0], 6);
			huart1.gState = HAL_UART_STATE_READY;

			HAL_UART_Receive_DMA(&huart1, &RX_UARTBuffer[0], UART_485_RX_BUFFER_SIZE);
					
		}
		break;


		

	case SLAVE_RST_STEP:
		{
			txVector[0] = TYPE_SDT24; // prepare reply
			txVector[1] = address_copy; // prepare reply
			txVector[1] &= 0x0F; // clean high nibble
			txVector[1] |= (IDA << 4) & 0xF0;
			txVector[2] = CMD_IN_EXEC; // prepare reply

			// Trasmette dati in DMA
			HAL_UART_Transmit_DMA(&huart1, &txVector[0], 3);
			huart1.gState = HAL_UART_STATE_READY;

			HAL_UART_Receive_DMA(&huart1, &RX_UARTBuffer[0], UART_485_RX_BUFFER_SIZE);
					
			NVIC_SystemReset(); // execute the command
		}
		break;

	case SLAVE_N_REC_START_STEP:
		{
			txVector[0] = TYPE_SDT24; // prepare reply
			txVector[1] = address_copy; // prepare reply
			txVector[1] &= 0x0F; // clean high nibble
			txVector[1] |= (IDA << 4) & 0xF0;
			txVector[2] = CMD_IN_EXEC; // prepare reply

			// Trasmette dati in DMA
			HAL_UART_Transmit_DMA(&huart1, &txVector[0], 3);
			huart1.gState = HAL_UART_STATE_READY;

			HAL_UART_Receive_DMA(&huart1, &RX_UARTBuffer[0], UART_485_RX_BUFFER_SIZE);
					
			variables.mappa.command = COMANDO_MAX_FFT_RESTART;
		}
		break;		

	default:
		receivingStep = 0;
		break;
	} 
	


}
	

