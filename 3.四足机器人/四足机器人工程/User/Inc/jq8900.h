#ifndef __JQ8900_H__
#define __JQ8900_H__

#include "stm32f10x.h"

void JQ8900_UART5_Init(void);
void JQ8900_UART5_SendData(u8 *buff, u8 len);
void JQ8900_PlayFile(u8 file_id);
void JQ8900_SetVolume(u8 vol);
void JQ8900_SetPlayMode(void);









#endif
