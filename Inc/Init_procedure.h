#pragma once

enum fsm_Init_type
{
	LIS3DH_START,
	LIS3DH_ID_REQUEST,
	LIS3DH_ID_REG1_SET,
	LIS3DH_ID_REG2_SET,
	LIS3DH_ID_REG3_SET,
	LIS3DH_ID_REG4_SET,
	LIS3DH_ID_REG5_SET,
	LIS3DH_ID_REG6_SET,
	LIS3DH_ID_END_SETUP
	         
}
;

// Dip switch mask
#define DIP_VALVE_MASK			0x01
#define DIP_BAUDRATE_MASK			0x02

void InitProcedure_func(void);
void init_variables(void);
void leggidip(void);
void leggidip_addr(void);
void dip_settings(void);
void Init_memory(void);