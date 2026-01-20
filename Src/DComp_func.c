

#include "FFTLib.h"
#include "FFT.h"
#include <math.h>
#include <stdlib.h>
#include "main.h"
#include "Memory_Map.h"

extern variables_type variables;
extern unsigned short scheduler;
int16_t *accVectorV = &accVectorX[0];    			// the vertical axis is X


void DComp_func(void)
{
	signed short *ptr = &variables.mappa.Acc_vector_0;
	
	for (int i = 0; i < N_DIV_2; i++)
	{
		*ptr++ = accVectorH[i];
	}
	// calcolo la FFT
	Get_FFT(&accVectorH[0], &variables.mappa.FFT_H_0);

	if (variables.mappa.Configuration_register & ALARM_ON_BOTH_AXES)
	{
		// calcolo la FFT
		Get_FFT(&accVectorV[0], &variables.mappa.FFT_V_0);

	}
	
	scheduler |= NEW_FFT_READY;
}