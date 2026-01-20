#pragma once

void write_eeprom_logging(unsigned short offset, unsigned char *write_start_ptr, unsigned char *write_end_ptr);
void read_eeprom_cluster(unsigned short index);
void read_eeprom_index(void);