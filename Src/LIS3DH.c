
#include "LIS3DH.h"
#include "main.h"

//SPI
#define SPI_RX_BUFFER_LENGHT	8
#define SPI_TX_BUFFER_LENGHT	8

// SPI1
int16_t RXIndex;
int16_t ISRIndex;
uint8_t SPI1RXBuff[SPI_RX_BUFFER_LENGHT];
uint8_t SPI1TXBuff[SPI_TX_BUFFER_LENGHT];
uint8_t receivedByte;

#define LATE_N 2


uint8_t WriteLIS3DHRegs(uint8_t address, uint8_t command)
{
uint8_t LIS3DHStatus;
uint16_t i;
	
SPI1TXBuff[0] = address;
SPI1TXBuff[0] &= 0x3F; 		// MSBit = 0 for writing pourpose;
SPI1TXBuff[1] = command;
	SPI_CS_GPIO_Port->BRR = (uint32_t)SPI_CS_Pin; // CS = 0
	
LIS3DHStatus=HAL_SPI_Transmit_DMA(&hspi1, SPI1TXBuff, 2);
	
	while (!(hspi1.Instance->SR & SPI_SR_TXE))
	{
		// attendi; da migliorare o abilitando IRQ TXEIE, o usando il CS in HW
	}
	SPI_CS_GPIO_Port->BSRR = (uint32_t)SPI_CS_Pin; // CS = 1

return LIS3DHStatus;

}


uint16_t ReadLIS3DHRegs(uint8_t address)
{
uint8_t LIS3DHStatus;
uint16_t i;
	
SPI1TXBuff[0] = address;
SPI1TXBuff[0] &=0xBF; 		
SPI1TXBuff[0] |=0x80; 		// MSBit = 1 for reading pourpose;

	SPI_CS_GPIO_Port->BRR = (uint32_t)SPI_CS_Pin;// CS = 0
	
LIS3DHStatus = HAL_SPI_TransmitReceive_DMA(&hspi1, SPI1TXBuff, SPI1RXBuff, 2);
	
	while (!(hspi1.Instance->SR & SPI_SR_TXE))
	{
		// attendi
	}
	SPI_CS_GPIO_Port->BSRR = (uint32_t)SPI_CS_Pin;// CS = 1

if (LIS3DHStatus==0)	// finished correctly?
	{
	return SPI1RXBuff[1];
	}
else
	{
	return 0xFF;
	}

}

uint16_t ReadXAccFromLIS3DH()
{
uint8_t tempXAccH, tempXAccL;

tempXAccL=ReadLIS3DHRegs(OUT_X_L);
tempXAccH=ReadLIS3DHRegs(OUT_X_H);

return tempXAccL|(tempXAccH<<8);
}

uint16_t ReadYAccFromLIS3DH()
{
uint8_t tempYAccH, tempYAccL;

tempYAccL=ReadLIS3DHRegs(OUT_Y_L);
tempYAccH=ReadLIS3DHRegs(OUT_Y_H);

return tempYAccL|(tempYAccH<<8);
}

uint16_t ReadZAccFromLIS3DH()
{
uint8_t tempZAccH, tempZAccL;

tempZAccL=ReadLIS3DHRegs(OUT_Z_L);
tempZAccH=ReadLIS3DHRegs(OUT_Z_H);

return tempZAccL|(tempZAccH<<8);
}
//-------------------------------------------------------------------------------------------------


