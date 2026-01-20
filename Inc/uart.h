/*
 * uart.h
 *
 *  Created on: Jun 8, 2016
 *      Author: MattiaBerton
 */

#ifndef UART_H_
#define UART_H_

#define READ_HOLDING 	            3
#define	WRITE_SINGLE 	            6
#define WRITE_MULTIPLE	            16

#define UART_RX_IDLE                0
#define UART_RX_READY		        1
#define UART_TXING                  2
#define UART_TXED                   3


#define MAXCOUNT                    1

#define MAX_NUMBER_OF_TX_REGISTERS  110


#define UART_485_RX_BUFFER_SIZE		16


#define WORD(msb, lsb) (((msb) << 8) | (lsb))


void UARTSpin(void);
void UARTSpin3(void);
void RX_UARTBuffer_Conversion(void);
unsigned char IsVariableFloatOrLongType(unsigned short var_to_check);
void set_structure_attribute(void);




#endif /* UART_H_ */
