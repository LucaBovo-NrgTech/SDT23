
#include "UtilityFunctions.h"
#include "Memory_Map.h"
#include "main.h"
#include <math.h>

extern char tempVector[NUM_SAMPLE_ACC];

//-------------------------------------------------------------------------------------------------
//       Connect AD Channel and start conversion. USE: ADCConnect(ANx channel)

void ADCConnect(uint16_t channel)
{
ADC1->CHSELR = (1UL  << channel);	// connect the channel to the ADC
ADC1->CR |= (1UL  << 2);				// ADCSTART. Start the conversion
}

int16_t ADCConvert()
{
int16_t tempVar;

tempVar = (ADC1->ISR>>2)&1;	// EOC. End of conversion
if (tempVar == 1)					// correctly ended
	{
	ADC1->ISR &= ~(1UL  << 2);	// reset EOC flag
	tempVar = ADC1->DR;
	}
else
	{
	tempVar = -1;
	}

return tempVar;
}

void StrCpy(int8_t* dest, const int8_t* source)
	{
	while(*source != '\0')
		{
		*dest++ = *source++;
		}
	*dest='\0';
	}

uint8_t CharToBCD(uint8_t inValue)
{
uint8_t temp;

temp = (inValue/10)<<4;
temp = (inValue-((temp>>4)*10))+temp;

return temp;

}

uint8_t BCDToChar(uint8_t inValue)
{
uint8_t temp = 0;

temp = (inValue&0x0F)*1;
temp += (inValue>>4)*10;

return temp;
}





int8_t SendStringRS232(int8_t character[], uint8_t nCharacters)
{
static uint8_t charTurn;
uint8_t status;

status = 0;

if  (charTurn<nCharacters)		// we have some character to send
	{
	if (TxByteRS232(character[charTurn])!=0)	// if buffer is empty
		{
		charTurn+=1;	// character transmitted
		}
	status = 0;
	}
else
	{
	charTurn = 0;	// reset the char counter
	status = 1;	// done.
	}
return status;
}

uint8_t SendVectorRS232(uint8_t txData[], uint8_t nCharacters)
{
uint8_t i;

for (i=0; i<nCharacters; i++)
	{
	if (TxByteRS232(txData[i])==0)	// if buffer is full
		{
		i-=1;	// repeat transmission
		}
	}
return 0;
}

uint16_t SqRoot(uint16_t operand)
	{
	uint16_t pastMaxVal = 65535;
	uint16_t pastMinVal = 0;
	uint16_t actualVal = 32768;
	uint16_t pastVal = 0;
	uint32_t compareVal = 1073741824; //32768 * 32768

	if (operand > 0xFFFE0001)	// 0xFFFE0001 = 4294836225 = 65535^2
		{
		return 65535;
		}
	
	while (pastVal != actualVal)
		{
		pastVal = actualVal;
		if (compareVal > operand)
			{
			pastMaxVal = actualVal;
			actualVal = (actualVal+pastMinVal)>>1;
			}
		else
			{
			pastMinVal = actualVal;
			actualVal = (actualVal+pastMaxVal)>>1;
			}
		compareVal = actualVal*actualVal;
		}	

	return actualVal;
	
	}

uint16_t MaxInVect(int8_t vectIn[], uint16_t numElements)
	{
	uint16_t i;
	uint8_t maxVal;
	uint16_t maxValIndex;

	maxValIndex=0;
	maxVal=0;
	for (i=0; i<numElements; i++)
		{
		if (vectIn[i]>maxVal)
			{
			maxValIndex=i;
			}
		}

	return maxValIndex;
	}

int32_t Abs(int32_t valIn)
{
if (valIn<0)
	{
	return-valIn;
	}
else
	{
	return valIn;
	}
}

void AbsInVect(int8_t vectIn[], int8_t vectOut[], uint16_t numElements)
	{
	uint16_t i;
		
	for (i=0; i<numElements; i++)
		{
		if (vectIn[i]<0)
			{
			vectOut[i]=-vectIn[i];
			}
		else
			vectOut[i]=vectIn[i];
		}
	}

int16_t PGAInVect(int16_t vectIn[], uint16_t numElements, uint16_t offset)
{
uint16_t i;
uint16_t maxVal;
uint16_t maxValIndex;
int32_t zeroBaseVal;

zeroBaseVal=0;
maxValIndex=0;
maxVal=0;
	for (i = 0 + offset; i < numElements; i++)
	{
	if (vectIn[i]<0)			// negative value
		{
		if (-(vectIn[i])>maxVal)
			{
			maxVal=-(vectIn[i]);
			maxValIndex=i;
			}
		}
	else						// positive value
		{
		if (vectIn[i]>maxVal)
			{
			maxVal=vectIn[i];
			maxValIndex=i;
			}
		}
	zeroBaseVal+=vectIn[i];		// sum of all values
	}
return vectIn[maxValIndex]-(zeroBaseVal/(numElements - offset));	// max value corrected with the zero base line
}


uint8_t SMAInVect(int8_t vectIn[], uint16_t numElements)
{
uint16_t i;
uint32_t tempU32;
uint32_t zeroBaseVal;

zeroBaseVal=0;
for (i=0; i<numElements; i++)
	{
	zeroBaseVal=zeroBaseVal+vectIn[i];
	tempVector[i]=vectIn[i];
	}
zeroBaseVal=zeroBaseVal/numElements;	// zero value of the signal

tempU32=0;
for (i=0; i<numElements; i++)
	{
	tempVector[i]=tempVector[i]-zeroBaseVal;	// remove offset errors.
	if (tempVector[i]>127)						// over int8_t range
		{
		tempVector[i]=127;
		}
	else if (tempVector[i]<-127)				// over int8_t range (for the negative values is -127 for symmetry)
		{
		tempVector[i]=-127;
		}
	
	if (tempVector[i]<0)						// negative value
		{
		tempU32=tempU32-tempVector[i];
		}
	else										// positive value
		{
		tempU32=tempU32+tempVector[i];
		}
	}
tempU32=tempU32/numElements;

if (tempU32>255)	// must fit in 8 bits
	{
	tempU32=255;
	}
return tempU32;
}

uint8_t RMSInVect(int8_t vectIn[], uint16_t numElements)
{
uint16_t i;
uint32_t tempU32;

tempU32=0;
for (i=0; i<numElements; i++)
	{
	tempU32=pow(vectIn[i],2);
	}
tempU32=tempU32/numElements;


return sqrt(tempU32);
}

int8_t RCLPFilT10ms(int8_t actualVal, int8_t pastVal, uint16_t RCms)
{
int32_t tempS32;

if (RCms<10)
	{
	RCms=10;
	}
if (RCms>100)
	{
	RCms=100;
	}

tempS32=actualVal-pastVal;
tempS32=tempS32*10;
tempS32=tempS32/RCms;
tempS32=tempS32+pastVal;

if (tempS32>127)
	{
	tempS32=127;
	}
else if (tempS32<-127)
	{
	tempS32=-127;
	}
	
return (int8_t)(tempS32);
}
//-------------------------------------------------------------------------------------------------




