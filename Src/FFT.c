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



// INCLUDE STATEMENTS ---------------------------
#include "FFT.h"
#include "FFT_Constant.h"
#include "Aux_functions.h"
#include "Memory_Map.h"
#include "uart.h"
#include "Flash.h"
#include "main.h"







// Variables



// variabili per FFT
unsigned short *harm_pointer;
float first_harmonic;

// array memorizzazione parte reale FFT
float float_FFT[N_FFT];



// variabili esterne
extern MSW_LSW_type msw_lsw_union;
extern variables_type variables;
extern signed long long 	aux_longlong1, aux_longlong2;
extern float *m_AD_PGA, *m_AD_noPGA;


//*************************************************
// DEFINE STATEMENTS ----------------------------
//*************************************************


//*******************************************************************************************
// AUXILIARY FUNCTIONS FOR CORTEX M0 (no fpu)

//*******************************************************************************************
#define SOGLIA_LOW_SQROOT		576460752303423488			// 2^59
#define SOGLIA_HIGH_SQROOT		9223372036854775807			// 2^63-1

// restituisce la potenza di un numero con exp intero
float power(float base, int exp)
{
	signed char i;
	float aux_power;
	
	aux_power = 1;
	if (exp > 0)
	{
		for (i = 0; i < exp; i++)
		{
			aux_power *= base;
		}
	}
	else
	{
		for (i = 0; i > exp; i--)
		{
			aux_power /= base;
		}
	}
	return aux_power;
}

unsigned long long sqroot(unsigned long long Num)
{
	unsigned long long l2, u, v, u2, n;
	if (2 > Num)
		return (Num);
	u  = Num;
	l2 = 0;
	while (u >>= 2)
		l2++;
	u  = 1L << l2;
	v  = u;
	u2 = u << l2;
	while (l2--)
	{
		v >>= 1;
		n   = (u + u + v) << l2;
		n  += u2;
		if (n <= Num)
		{
			u += v;
			u2 = n;
		}
	}
	return (u);
}

float ext_sqroot(float Num_fl)
{
	signed short power_factor;
	float  divide_factor;
	unsigned long long radice_q_LL;

	if (Num_fl <= 0)
		return 0;
	
	// Num_fl entro la soglia di lavoro
	// applico normalizzazione 
	
	power_factor = 0;
	while ((Num_fl < SOGLIA_LOW_SQROOT) || 
		 (Num_fl > SOGLIA_HIGH_SQROOT))
	{
		// numero troppo grande da gestire
		if(Num_fl > SOGLIA_HIGH_SQROOT)
		{
			Num_fl /= 4;
			power_factor--;
		}
		
		// numero troppo piccolo da gestire (poca risoluzione)
		else
		{
			Num_fl *= 4;
			power_factor++;
		}

	}
	
	radice_q_LL = sqroot((unsigned long long)Num_fl);
	
	divide_factor = power(2, power_factor);
	
	return ((float)radice_q_LL / divide_factor); // esito di sqroot
}


//*******************************************************************************************
//*******************************************************************************************









/*
 * getSamplesFromADC()
 *
 * If windowing
 * is enabled, the data will be multiplied by the
 * appropriate function.
 */
void FormatSamplesFromADC(signed short *RealFFT)
{
	unsigned short i;
   
   /* 5. Perform adjustments to samples:
            - Multiply sample by windowing function if enabled
   */
	for (i = 0; i < N_FFT; i++)
	{
		float_FFT[i] = *RealFFT++;
		
		#ifdef TEST_FFT 
			float_FFT[i] = FFT_CONST[i];
		#endif
		#ifdef WINDOWING_HAMMING
		      float_FFT[i] *= ( hammingLUT[i]  ); // x(n) = x(n)*hamming(n);
		#endif
		#ifdef WINDOWING_HANN
		      float_FFT[i] *= ( hannLUT[i] );   // x(n) = x(n)*hann(n);
		#endif
   	}
}

// Bit-Reversal per il calcolo FFT
int bitRev(int a, int nBits)
{
	int i;
	
	int rev_a = 0;
	for (i=0; i<nBits; i++)
	{
		rev_a = (rev_a << 1) | (a & 1);
		a     = a >> 1;
	}
	return rev_a;
}


/*
 * main()
 */
void Get_FFT(signed short *RealFFT, unsigned short *Destination_ptr)
{
      
	signed int i,a1;      // Misc index      
	float 	b;
                            
	int  n_of_b      = N_DIV_2; // Number of butterflies
	int  s_of_b      = 1;       // Size   of butterflies
	int  a_index     = 0;       // fft data index
	int  a_index_ref = 0;       // fft data index reference
	char stage       = 0;       // Stage of the fft, 0 to (Log2(N)-1)
	      
	int  nb_index;    // Number of butterflies index
	int  sb_index;    // Size   of butterflies index

	float x_n_im[N_FFT] = { 0x0000 };    // Imaginary part of x(n) and X(n), initialized to 0 before every fft
	
	int tf_index;
   
	float resultMulReCos;
	float resultMulImCos;
	float resultMulReSin;
	float resultMulImSin;
	
	int b_index;

	FormatSamplesFromADC(RealFFT);
  	
	// effettua il Bit-Reversal
	for(i = 0 ; i < N_FFT ; i++)
	{
		if (bitRev(i,LOG_2_N) > i)
		{
			a1 = bitRev(i,LOG_2_N);
			b=float_FFT[i];
			float_FFT[i]=float_FFT[a1];
			float_FFT[a1]=b;
		}
	}


	/* 4.3. FFT: loop through the 0 to log2(N) stages of
	the butterfly computations. When the FFT
	begins, the input samples (x(n)) are stored
	in RealFFT/x_n_im. When the FFT is done,
	the spectrum (X(n)) has replaced the input
	stored in RealFFT/x_n_im.

	*/
	for (stage = 0; stage < LOG_2_N; stage++)
	{
		for (nb_index = 0; nb_index < n_of_b; nb_index++)
		{
			tf_index = 0;  // The twiddle factor index
			
			for(sb_index = 0 ; sb_index < s_of_b ; sb_index++)
			{
				UARTSpin();
				
				b_index = a_index + s_of_b;  // 2nd fft data index             

				// calcolo dei coefficienti in formato float
				resultMulReCos = (cosLUT[tf_index]*float_FFT[b_index]);
				resultMulReSin = (sinLUT[tf_index]*float_FFT[b_index]);
				resultMulImCos = (cosLUT[tf_index]*x_n_im[b_index]);
				resultMulImSin = (sinLUT[tf_index]*x_n_im[b_index]);

				float_FFT[b_index] = float_FFT[a_index] - resultMulReCos + resultMulImSin;
				x_n_im[b_index] = x_n_im[a_index] - resultMulReSin - resultMulImCos;
				float_FFT[a_index] = float_FFT[a_index] + resultMulReCos - resultMulImSin;
				x_n_im[a_index] = x_n_im[a_index] + resultMulReSin + resultMulImCos;

				if (((sb_index + 1) & (s_of_b - 1)) == 0)
					a_index = a_index_ref;
				else
					a_index++;

				tf_index += n_of_b;
			}
			a_index     = ((s_of_b << 1) + a_index) & N_MINUS_1;
			a_index_ref = a_index;
		}
		n_of_b >>= 1;
		s_of_b <<= 1;
	}

	// calcolo dell'ampiezza
	for(i=0; i<N_DIV_2; i++)
	{
		b = (float_FFT[i]*float_FFT[i])+(x_n_im[i]*x_n_im[i]);
		
		float_FFT[i] = (ext_sqroot(b));
	}
	

	copy_FFT_Values(Destination_ptr);
}	

 
// copio i valori della FFT nella struttura RAM
void copy_FFT_Values(unsigned short *Destination_ptr)
{
	unsigned short i;
	float coeff_FFT, aux_fl, harm_coefficient;		// rapporto tra ampiezza FFT e segnale reale
		
	{
		harm_coefficient =0.015625;			// 1/(64) = 1/(N_DIV_2)
	}
	
	coeff_FFT = harm_coefficient;

	
	// copia dei valori
	harm_pointer = Destination_ptr;
	for (i=0; i<N_DIV_2; i++)
	{
		// applico filtraggio
		aux_fl *= 0.3;									// x_n*a
		aux_fl += *harm_pointer * 0.7;					// x_n*a + y_n_1*(1-a)
		
		// moltiplico per il coefficiente
		aux_fl = float_FFT[i] * coeff_FFT;
		if (i == 0)
		{
			aux_fl /= 2;
		}
		
		*harm_pointer++ = (unsigned short)(aux_fl+0.5);		// y_n = x_n*a + y_n_1*(1-a)
		
	}
	
}

// prende il valore I_1_amplitude per il calcolo del THD
float get_I_1_amplitude(void)
{
	return first_harmonic;
}



/* [] END OF FILE */
