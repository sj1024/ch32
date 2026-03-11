#ifndef  __IR_H__
#define  __IR_H__
#include "board.h"

void SAM_sendCode(uint8_t addr, uint8_t cmd);
ERROR_CODE SAM_receiveCode(uint8_t* cmd);
#endif
