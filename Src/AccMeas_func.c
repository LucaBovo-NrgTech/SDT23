#include "LIS3DH.h"
#include "main.h"
#include "Memory_Map.h"
#include <math.h>
#include "AccMeas_func.h"
#include "UtilityFunctions.h"

#define SCALE_FACT_ACC	192
#define G_IDEAL			16384/SCALE_FACT_ACC
#define HYSTERESIS		768
#define MEDIA_POINT		4

enum State
{
	TAKE_SAMPLE_AND_AVG,
	LINEARIZE_SAMPLES,
	CREATE_ACC_VECTORS,
	SEND_SAMPLES_TO_MODBUS
};


extern variables_type variables;
extern double double_temp;


void AccMeas_func(void)
{
//	static uint8_t timeStep = TAKE_SAMPLE_AND_AVG;
//	uint16_t i;
//	static uint8_t accTimeoutCounter = 0;
//	static int16_t tempVar16;
//	static uint8_t dominantAxe = Y_AXE;
//
//	static int16_t acc_X_vector[MEDIA_POINT];
//	static int16_t acc_Y_vector[MEDIA_POINT];
//	static int16_t acc_Z_vector[MEDIA_POINT];
//	static uint8_t n = 0;
//	static int16_t acc_X_avg, acc_Y_avg, acc_Z_avg;
//	int32_t sum_X = 0, sum_Y = 0, sum_Z = 0;
//
//	float coeff_fl = 0.01;
//
//
//
//	if (variables.mappa.Status & LIS3DH_INITIALIZED)
//	{
//		variables.mappa.LIS3DH_Status_register = ReadLIS3DHRegs(STATUS_REG2);    		// read status register
//
//		if (timeStep == TAKE_SAMPLE_AND_AVG)
//		{
//
//			if (variables.mappa.Status & LIS3DH_DATA_READY)		// read the samples if data is ready
//			{
//
//				if (n < MEDIA_POINT)
//				{
//					// piazza i valori nel vettore
//					acc_X_vector[n] = ReadXAccFromLIS3DH();    	// Read the 16bit acceleration
//					acc_Y_vector[n] = ReadYAccFromLIS3DH();    	// Read the 16bit acceleration
//					acc_Z_vector[n] = ReadZAccFromLIS3DH();    	// Read the 16bit acceleration
//
//					n++;
//				}
//				else
//				{
//					// esegui la somma
//					for (i = 0; i < MEDIA_POINT; i++)
//					{
//						sum_X += acc_X_vector[i];
//						sum_Y += acc_Y_vector[i];
//						sum_Z += acc_Z_vector[i];
//					}
//					// fanne la media
//					acc_X_avg = sum_X / MEDIA_POINT;
//					acc_Y_avg = sum_Y / MEDIA_POINT;
//					acc_Z_avg = sum_Z / MEDIA_POINT;
//
//					// azzero indice
//					n = 0;
//
//					// azzero somme
//					sum_X = 0;
//					sum_Y = 0;
//					sum_Z = 0;
//
//					// esegui il passo successivo
//					timeStep = LINEARIZE_SAMPLES;			
//				}
//
//
//
//			}
//		}
//		else if (timeStep == LINEARIZE_SAMPLES)
//		{
//
//			variables.mappa.accXActualVal = acc_X_avg;
//			variables.mappa.accYActualVal = acc_Y_avg;
//			variables.mappa.accZActualVal = acc_Z_avg;
//			timeStep = CREATE_ACC_VECTORS;
//
//
//
//
//			// calcolo m e q per taratura su due punti (eventuale)
//			variables.mappa.accXLinearizedVal = variables.mappa.accXActualVal * variables.mappa.m_Acc_X + variables.mappa.q_Acc_X;
//			variables.mappa.accYLinearizedVal = variables.mappa.accYActualVal * variables.mappa.m_Acc_Y + variables.mappa.q_Acc_Y;
//			variables.mappa.accZLinearizedVal = variables.mappa.accZActualVal * variables.mappa.m_Acc_Z + variables.mappa.q_Acc_Z;
//
//			// media mobile
//			variables.mappa.AVG_asse_X = variables.mappa.accXLinearizedVal * coeff_fl + variables.mappa.AVG_asse_X * (1 - coeff_fl);
//			variables.mappa.AVG_asse_Y = variables.mappa.accYLinearizedVal * coeff_fl + variables.mappa.AVG_asse_Y * (1 - coeff_fl);
//			variables.mappa.AVG_asse_Z = variables.mappa.accZLinearizedVal * coeff_fl + variables.mappa.AVG_asse_Z * (1 - coeff_fl);
//
//			// verifico che i dati siano coerenti (almeno un asse ha 1g) 
//			if (Abs(variables.mappa.AVG_asse_X) < 10000 &&
//				Abs(variables.mappa.AVG_asse_Y) < 10000 &&
//				Abs(variables.mappa.AVG_asse_Z) < 10000)
//			{
//				variables.mappa.Status |= LIS3DH_INCONSISTENT_DATA;
//			}
//			else
//			{
//				variables.mappa.Status &= ~LIS3DH_INCONSISTENT_DATA;
//			}
//
//		}
//		else if (timeStep == CREATE_ACC_VECTORS)	// conditioning and mean calculation of the samples
//		{
//			meanAccX = 0;
//			meanAccY = 0;
//			meanAccZ = 0;
//			for (i = 0; i < NUM_SAMPLE_ACC - 1; i++)	// prepare space for next sample and add the sample for the mean
//			{
//				accVectorX[i] = accVectorX[i + 1];  	// X axis space for next number
//				meanAccX += accVectorX[i + 1];  		// X axis accumulate for mean calculation
//
//				accVectorY[i] = accVectorY[i + 1];  	// Y axis space for next number
//				meanAccY += accVectorY[i + 1];  		// Y axis accumulate for mean calculation
//
//				accVectorZ[i] = accVectorZ[i + 1];  	// Z axis space for next number
//				meanAccZ += accVectorZ[i + 1];  		// Z axis accumulate for mean calculation
//
//				accVectorH[i] = accVectorH[i + 1];  	// H axis space for next number
//			}
//
//			tempVar16 = variables.mappa.accXLinearizedVal;   	// pick the last value
//
//				accVectorX[NUM_SAMPLE_ACC - 1] = tempVar16;
//
//			tempVar16 = variables.mappa.accYLinearizedVal;   	// pick the last value
//
//				accVectorY[NUM_SAMPLE_ACC - 1] = tempVar16;
//
//			tempVar16 = variables.mappa.accZLinearizedVal;   	// pick the last value
//
//				accVectorZ[NUM_SAMPLE_ACC - 1] = tempVar16;
//
//			meanAccX = meanAccX / NUM_SAMPLE_ACC;
//			meanAccY = meanAccY / NUM_SAMPLE_ACC;
//			meanAccZ = meanAccZ / NUM_SAMPLE_ACC;
//
//			double_temp = (hypot((double)(accVectorY[NUM_SAMPLE_ACC - 1]), (double)(accVectorZ[NUM_SAMPLE_ACC - 1])));   	// geometric sum;
//
//			accVectorH[NUM_SAMPLE_ACC - 1] = (int16_t)double_temp;
//
//			// Find the PGA (Peak Ground Acceleration for every axe)
//
//			PGAX = PGAInVect(accVectorX, NUM_SAMPLE_ACC, SAMPLE_OFFSET);
//			PGAY = PGAInVect(accVectorY, NUM_SAMPLE_ACC, SAMPLE_OFFSET);
//			PGAZ = PGAInVect(accVectorZ, NUM_SAMPLE_ACC, SAMPLE_OFFSET);
//			PGAH = PGAInVect(accVectorH, NUM_SAMPLE_ACC, SAMPLE_OFFSET);
//			PGAV = PGAX;
//
//			// Find the dominant horizontal axe
//			if (Abs(PGAY) > (Abs(PGAZ) + HYSTERESIS))	// Y is the dominant axe? (+Hyst)
//			{
//				if (dominantAxe == Z_AXE)	// was the Z the dominant?
//				{
//					dominantAxe = Y_AXE;
//				}
//			}
//			else if (Abs(PGAZ) > (Abs(PGAY) + HYSTERESIS))	// Z is the dominant axe? (+Hyst)
//			{
//				if (dominantAxe == Y_AXE)	// was the Z the dominant?
//				{
//					dominantAxe = Z_AXE;
//				}
//			}
//
//			if (dominantAxe == Y_AXE)
//			{
//				if (accVectorY[NUM_SAMPLE_ACC - 1] < 0)	// is negative the single vector?
//				{
//					accVectorH[NUM_SAMPLE_ACC - 1] = -accVectorH[NUM_SAMPLE_ACC - 1];
//				}
//			}
//			else if (dominantAxe == Z_AXE)
//			{
//				if (accVectorZ[NUM_SAMPLE_ACC - 1] < 0)	// is negative the single vector?
//				{
//					accVectorH[NUM_SAMPLE_ACC - 1] = -accVectorH[NUM_SAMPLE_ACC - 1];
//				}
//			}
//			else	// impossible!
//			{
//				dominantAxe = Y_AXE;
//			}
//
//
//
//			timeStep = SEND_SAMPLES_TO_MODBUS;
//		}
//		else if (timeStep == SEND_SAMPLES_TO_MODBUS)		// confirm to the accelerometer the sample reception
//		{
//			// copy array value in Modbus
//
//			// Mean acceleration
//			variables.mappa.mean_Acc_X = meanAccX;
//			variables.mappa.mean_Acc_Y = meanAccY;
//			variables.mappa.mean_Acc_Z = meanAccZ;
//
//			// PGA
//			variables.mappa.PGA_X = PGAX;
//			variables.mappa.PGA_Y = PGAY;
//			variables.mappa.PGA_Z = PGAZ;
//			variables.mappa.PGA_H = PGAH;
//			variables.mappa.PGA_V = PGAV;
//
//
//			variables.mappa.Status &= ~LIS3DH_DATA_READY;   	// reset the data ready flag
//			variables.mappa.Status |= LIS3DH_ACQUISITION_COMPLETE;
//			timeStep = TAKE_SAMPLE_AND_AVG;   			// come back to wait for data ready
//		}
//		else
//		{
//			timeStep = TAKE_SAMPLE_AND_AVG;  	// never here... but in case...
//		}
//	}

}
