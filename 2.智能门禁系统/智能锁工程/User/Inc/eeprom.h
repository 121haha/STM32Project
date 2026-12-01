#ifndef __EEPROM_H__
#define __EEPROM_H__

#include "stm32f10x.h"                  // Device header
#include "iic.h"
#include "timer.h"

void AT24CXX_Write_Byte(u8 Dev_Adder,u8 Wor_Adder,u8 Data);
u8 AT24CXX_Read_Byte(u8 Dev_Adder, u8 Wor_Adder);
void AT24Cxx_Buffer_Write(u8 Dev_adder,u8 Wor_adder, u8* Data, u8 Length);
void AT24Cxx_Page_Write(u8 Dev_adder,u8 Wor_adder, u8 * Data, u8 Length);
void AT24Cxx_Continuous_Read(u8 Dev_adder,u8 Wor_adder,u8 *rec, u8 Length);

#endif

