#pragma once

unsigned char read_eeprom(unsigned short eeprom_address, unsigned char *start_ptr, unsigned char *stop_ptr);
unsigned char write_eeprom(unsigned short start_address, unsigned char *start_ptr, unsigned char *stop_ptr);