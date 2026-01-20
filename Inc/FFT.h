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

// prototipi
void FormatSamplesFromADC(signed short *RealFFT);
int bitRev(int a, int nBits);
void Get_FFT(signed short *RealFFT, unsigned short *Destination_ptr);
void copy_FFT_Values(unsigned short *Destination_ptr);


/* DEFINE STATEMENTS */


#define N_FFT              	(128)
#define N_DIV_2           	(N_FFT>>1)
#define N_DIV_2_PLUS_1    	(N_DIV_2+1)
#define N_MINUS_1         	(N_FFT-1)
#define LOG_2_N             7

#define	RAD_Q_2						(1.414213562)



/* [] END OF FILE */
