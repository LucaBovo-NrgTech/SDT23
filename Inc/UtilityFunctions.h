#pragma once

void STNH3MComControl_func(void);

/******** Functions declaration as extern *****************/

extern unsigned char CharToBCD(unsigned char inValue);
extern unsigned char BCDToChar(unsigned char inValue);
extern void ADCConnect(unsigned short channel);
extern signed short ADCConvert(void);
extern void StrCpy(signed char* dest, const signed char* source);
extern signed char SendStringRS232(signed char character[], unsigned char nCharacters);
extern signed char RxByteRS232(signed char* pReceivedByte);
extern unsigned short ReadXAccFromLIS3DH(void);
extern signed char TxByteRS232(signed char TxData);
extern unsigned char SendVectorRS232(unsigned char txData[], unsigned char nCharacters);
extern unsigned short SqRoot(unsigned short operand);
extern unsigned short MaxInVect(signed char vectIn[], unsigned short numElements);
extern signed long Abs(signed long valIn);
extern void AbsInVect(signed char vectIn[], signed char vectOut[], unsigned short numElements);
extern signed short PGAInVect(signed short vectIn[], unsigned short numElements, unsigned short offset);
extern unsigned char SMAInVect(signed char vectIn[], unsigned short numElements);
extern unsigned char RMSInVect(signed char vectIn[], unsigned short numElements);
extern signed char RCLPFilT10ms(signed char actualVal, signed char pastVal, unsigned short RCms);

