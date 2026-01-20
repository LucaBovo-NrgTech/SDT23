/*
 * uart.c
 *
 *  Created on: Jun 8, 2016
 *      Author: MattiaBerton
 */



#include "uart.h"
#include "Memory_Map.h"
#include "crc.h"
#include "main.h"
#include "Aux_functions.h"
#include "Flash.h"
#include "UtilityFunctions.h"


unsigned char	uart_aux;
unsigned char 	UARTStatus = UART_RX_IDLE;
unsigned char   RX_UARTBuffer[UART_485_RX_BUFFER_SIZE];
unsigned char 	TX_UARTBuffer[MAX_NUMBER_OF_TX_REGISTERS*2+6];
unsigned char   ritardo;
unsigned char   uartimer;
unsigned short  bufferlen;


extern unsigned char address_copy;

unsigned short mappaAttribute[NUMBER_OF_AREAS];		// attributi delle varie aree di variables.mappa
variables_type variables;
unsigned short 	*punt_mappa;	// puntatore a unsigned short

extern unsigned short scheduler;






void MB_slave_IRQ_Handler(void)
{
	if (__HAL_UART_GET_IT(&MB_slave_Uart, UART_IT_RTO) != RESET)
	{
		uart_aux = MB_slave_Uart.Instance->RDR;
		HAL_UART_AbortReceive(&MB_slave_Uart);  												//resetto la DMA
		HAL_UART_Receive_DMA(&MB_slave_Uart, &RX_UARTBuffer[0], UART_485_RX_BUFFER_SIZE); 	//metto DMA in ricezione
		if(MB_slave_Uart.Instance->ISR & UART_FLAG_PE)	// parity error huart1
		{
			UARTStatus = UART_RX_IDLE;
			__HAL_UART_CLEAR_IT(&MB_slave_Uart, UART_CLEAR_PEF);
		}
		else										// tutto ok
		{
			UARTStatus = UART_RX_READY;                              	// 3ch5 passati, messaggio pronto per essere analizzato
		}
		__HAL_UART_CLEAR_IT(&MB_slave_Uart, (UART_CLEAR_RTOF | UART_CLEAR_OREF | UART_CLEAR_PEF)); 	// reset flag di interrupt

	}
	if (__HAL_UART_GET_IT(&MB_slave_Uart, UART_IT_TC) != RESET)
	{
		__HAL_UART_CLEAR_IT(&MB_slave_Uart, (UART_FLAG_ORE | UART_FLAG_FE | UART_FLAG_TC));       	// reset flag di interrupt
	}
	return;
	
//	HAL_GPIO_WritePin(LED_ROSSO_GPIO_Port, LED_ROSSO_Pin, RED_LED_ON);
//	HAL_GPIO_WritePin(LED_ROSSO_GPIO_Port, LED_ROSSO_Pin, RED_LED_OFF);

	
}




// setta l'array mappaAttribute[NUMBER_OF_AREAS] con i registri corrispondenti alle aree di memoria
void set_structure_attribute(void)
{

	mappaAttribute[0] = (unsigned short)((unsigned short *)&variables.mappa.m_I_out - &variables.mappa.Machine_Id);  			// ROM Area - restricted Area
	mappaAttribute[1] = (unsigned short)((unsigned short *)&variables.mappa.address - &variables.mappa.Machine_Id);				// Calibration Area - restricted Area
	mappaAttribute[2] = (unsigned short)((unsigned short *)&variables.mappa.command - &variables.mappa.Machine_Id);  			// Setting Flash Area
	mappaAttribute[3] = (unsigned short)((unsigned short *)&variables.mappa.Year - &variables.mappa.Machine_Id); 				// RAM Read write Area
	mappaAttribute[4] = (unsigned short)((unsigned short *)&variables.mappa.dip - &variables.mappa.Machine_Id); 				// RAM Read write Area (RTC)
	mappaAttribute[5] = (unsigned short)((unsigned short *)&variables.mappa.crc_index_NFC + 2 - &variables.mappa.Machine_Id); 		// RAM Read only Area
}

unsigned char attributeOfRegister(unsigned short offset_40k, unsigned char number_of_register)
{
	number_of_register--;
	offset_40k += number_of_register;

	if (offset_40k < mappaAttribute[0])									// ROM Area no accesso;
		{
			return READ_ONLY_AREA;
		}
	else if (offset_40k < mappaAttribute[1])							// Calibration Area - restricted Area accesso con password
		{
			return RESTRICTED_AREA;
		}
	else if (offset_40k < mappaAttribute[2])							// Setting Flash Area, lettura/scrittura
		{
			return READ_AND_WRITE_AREA;
		}
	else if (offset_40k < mappaAttribute[3])							// RAM Read/write Area, lettura/scrittura
		{
			return READ_AND_WRITE_AREA;
		}
	else if (offset_40k < mappaAttribute[4])							// RAM Read/write Area, lettura/scrittura (RTC)
		{
			// sto scrivendo la data nell'RTC
			scheduler |= SET_TIME_REQUEST;

			return READ_AND_WRITE_AREA;
		}
	else if (offset_40k < mappaAttribute[5])							// RAM Read only Area
		{
			return READ_ONLY_AREA;
		}
	else																// RAM Read only Area
		return READ_ONLY_AREA;
}




void UARTSpin(void)
{
	unsigned char msg[6] = "pippo";

	unsigned char attributo_registro_in_scrittura, i;

	unsigned short crcresult;
	//WATCHDOG_UPDATE;


	if (UARTStatus == UART_RX_READY)

	{										 					//se è arrivato un messaggio nuovo...


		if ( 	(RX_UARTBuffer[0] == address_copy ) &&				// verifico indirizzo
				(RX_UARTBuffer[1] == READ_HOLDING) &&						// Read holding Register (istruzione 0x03)
				(RetCrc16((void *)&RX_UARTBuffer[0], 8) == 0) &&			// CRC check
				(RX_UARTBuffer[5] <= (MAX_NUMBER_OF_TX_REGISTERS))	)					// numero di registri minore del buffer
		{														//se l'istruzione è READ_HOLDING...
			//prelevo i registri richiesti, e carico TX_UARTBUFFER
			if (uartimer == 0)                                  //no ritardo alla risposta
			{
//				LED_OFF;		//(spengo led blu)


				punt_mappa = ( ( (unsigned short *)&variables.mappa ) +  WORD(RX_UARTBuffer[2],RX_UARTBuffer[3]) );		//punto alla prima locazione richiesta
				TX_UARTBuffer[0] = address_copy;			// indirizzo
				TX_UARTBuffer[1] = READ_HOLDING;					// funzione
				TX_UARTBuffer[2] = (RX_UARTBuffer[5])*2;			// byte count
				bufferlen = TX_UARTBuffer[2]+3;				//lunghezza del buffer escluso il CRC


				if ( ( (unsigned long)punt_mappa + TX_UARTBuffer[2]) > 0x20007FFF)		// evito che vada a leggere oltre l'area RAM
					return;
				for (i=0; i<RX_UARTBuffer[5]; i++)
				{
					TX_UARTBuffer[(2*i+3)] = *punt_mappa>>8; 	//carico parte H
					TX_UARTBuffer[(2*i+4)] = *punt_mappa;		//carico parte L
					punt_mappa++;

				}

				crcresult = RetCrc16(&TX_UARTBuffer[0], bufferlen);
				TX_UARTBuffer[bufferlen] = crcresult;	//carico CRC_L
				TX_UARTBuffer[bufferlen+1] = crcresult>>8; //carico CRC_H




				// Trasmette dati in DMA
				HAL_UART_Transmit_DMA(&huart1, &TX_UARTBuffer[0], (bufferlen + 2));
				huart1.gState = HAL_UART_STATE_READY;
				
				HAL_UART_Receive_DMA(&huart1, &RX_UARTBuffer[0], UART_485_RX_BUFFER_SIZE);



				uartimer = ritardo;
				UARTStatus = UART_TXING;						//UART_TXING
				


			}
			else
			{
				uartimer = uartimer-1;
			}
		}
		else if ( 	(RX_UARTBuffer[0] == address_copy ) &&
					(RX_UARTBuffer[1] == WRITE_SINGLE) &&
					(RetCrc16((void *)&RX_UARTBuffer[0], 8) == 0)
				)
		{
			attributo_registro_in_scrittura = attributeOfRegister(WORD(RX_UARTBuffer[2],RX_UARTBuffer[3]),1);
			if ( 	( (variables.mappa.PASS == PASSWORD) && (attributo_registro_in_scrittura == RESTRICTED_AREA) )||		// registro protetto ma c'è la password
					(attributo_registro_in_scrittura ==  READ_AND_WRITE_AREA) )												// registro Read and Write
			{
				if (uartimer == 0)                                       //no ritardo alla risposta
				{
					uint16_t compo;
					compo = (RX_UARTBuffer[5]) + (RX_UARTBuffer[4]<<8);
					punt_mappa = (((unsigned short *)&variables.mappa) + (WORD(RX_UARTBuffer[2],RX_UARTBuffer[3])));
					*punt_mappa = compo;

                    // copio il buffer RX in TX (la risposta è uguale alla domanda)
                    for (i=0; i<8; i++)
                    {
                        TX_UARTBuffer[i] = RX_UARTBuffer[i];
                    }
                    bufferlen = 6;

    				// Trasmette dati in DMA
					HAL_UART_Transmit_DMA(&huart1, &TX_UARTBuffer[0], (bufferlen + 2));
					huart1.gState = HAL_UART_STATE_READY;

					HAL_UART_Receive_DMA(&huart1, &RX_UARTBuffer[0], UART_485_RX_BUFFER_SIZE);


					uartimer = ritardo;
					UARTStatus = UART_TXING;						//UART_TXING
				}
				else
				{
					uartimer = uartimer-1;
				}
			}
		}
		else if (	(RX_UARTBuffer[0] == address_copy ) &&
					(RX_UARTBuffer[1] == WRITE_MULTIPLE) &&
					(RetCrc16((void *)&RX_UARTBuffer[0], 13) == 0)
				)
		{//massimo due registri normali o uno float.
			attributo_registro_in_scrittura = attributeOfRegister(WORD(RX_UARTBuffer[2],RX_UARTBuffer[3]),RX_UARTBuffer[5]);

			if ( 	( (variables.mappa.PASS == PASSWORD) && (attributo_registro_in_scrittura == RESTRICTED_AREA) )||		// registro protetto ma c'è la password
					(attributo_registro_in_scrittura ==  READ_AND_WRITE_AREA) )												// registro Read and Write
			{
				if (uartimer == 0)                                       //no ritardo alla risposta
				{
					uint16_t crcresult;


					punt_mappa = (((unsigned short *)&variables.mappa) + (WORD(RX_UARTBuffer[2], RX_UARTBuffer[3])));
					*punt_mappa = (RX_UARTBuffer[8]) + (RX_UARTBuffer[7] << 8);  		// data (upper word)
					punt_mappa = ((((unsigned short *)&variables.mappa) + (WORD(RX_UARTBuffer[2], RX_UARTBuffer[3]))) + 1);
					*punt_mappa = (RX_UARTBuffer[10]) + (RX_UARTBuffer[9] << 8);  		// data (lower word)


					crcresult = RetCrc16((void *)&RX_UARTBuffer[0], 6);

					for (i= 0; i< 6; i++)
					{
						TX_UARTBuffer[i] = RX_UARTBuffer[i];
					}
                    TX_UARTBuffer[6]=crcresult;
                    TX_UARTBuffer[7]=(crcresult>>8);
                    bufferlen = 6;

    				// Trasmette dati in DMA
					HAL_UART_Transmit_DMA(&huart1, &TX_UARTBuffer[0], (bufferlen + 2));
					huart1.gState = HAL_UART_STATE_READY;

					HAL_UART_Receive_DMA(&huart1, &RX_UARTBuffer[0], UART_485_RX_BUFFER_SIZE);


					uartimer = ritardo;
					UARTStatus = UART_TXING;						//UART_TXING
				}
				else
				{
					uartimer = uartimer-1;
				}
			}
		}

		else
		{
			STNH3MComControl_func();		// analizzo NRG-bus
			
			  hdma_usart1_rx.Instance->CMAR = (unsigned long)&RX_UARTBuffer[0];
			  hdma_usart1_rx.Instance->CCR &= ~DMA_CCR_EN;
			  hdma_usart1_rx.Instance->CNDTR = UART_485_RX_BUFFER_SIZE;
			  hdma_usart1_rx.Instance->CCR |= DMA_CCR_EN;
			  __HAL_UART_CLEAR_IT(&huart1, (UART_FLAG_ORE | UART_FLAG_FE ));	// reset flag di interrupt
			uartimer = ritardo;
			UARTStatus = UART_RX_IDLE;						  //RX_READY = 0

		}
	}

}





