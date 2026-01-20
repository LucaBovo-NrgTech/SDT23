/*
 * Flash.h
 *
 *  Created on: Jun 13, 2016
 *      Author: Mattia
 */

#ifndef FLASH_H_
#define FLASH_H_









// prototipi

void leggiflash_settaggi (void);
void leggiflash_tarature (void);
void leggiflash_Whx(void);
unsigned char write_in_flash_cal(void);
unsigned char write_in_flash_set(void);
unsigned char write_in_flash_Whx(unsigned char Wh_flash);
unsigned short get_index(unsigned char Whx);

/* [] END OF FILE */

#endif /* FLASH_H_ */
