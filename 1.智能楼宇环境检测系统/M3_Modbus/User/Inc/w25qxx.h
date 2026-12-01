#ifndef __W25QXX_H__
#define __W25QXX_H__
#include "stm32f10x.h"     

u16 Read_ID(void);
void Write_Enable();
u8 Read_Status();
void Read_Busy();
void Read_Data(u32 Read_Adder,u8 Read_Size,char *Read_Buff);
void W25QXX_Page_Write(u32 Write_Adder,char *Write_Buff,u8 Write_Size);
void Sector_Erase(u32 Sector_Data);
void W25QXX_Erase_Chip(void);







#endif





