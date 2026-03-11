#ifndef  __BOARD_H__
#define  __BOARD_H__

#define CMD_POWER_ON 0xAA
#define CMD_POWER_OFF 0x55
#define CMD_ALT0 0xAB
#define CMD_ALT1 0xAC
#define CMD_FAC_CODE 0xFA


typedef enum {
    STATUS_OFF,
    STATUS_ON,
} STATUS_CODE;

typedef enum {
    ERR_OK = 0,
    ERR_TIMEOUT = -1,
    ERR_INVALID = -2,
} ERROR_CODE;

typedef enum {
    SND_POWER_ON ,
    SND_POWER_OFF,
    SND_INVALID,
} SND_CODE;

#define true 1
#define false 0

#define GET_FRAC_I(x) (int)x
#define GET_FRAC_F(x) (int)((x-((int)x))*100L)

// button in
#define P_UP     PC4
#define P_DOWN   PC7
#define P_LEFT   PC6
#define P_RIGHT  PC5

// light out
#define P_LED     PC2
#define P_HEAT      PC0

// sound out
#define P_BUZZER  PD0

#define P_SWDIO   PD1

#include "debug.h"
#include "gpio.h"
#include "ir.h"

void SetSysClockTo_48MHz_HSI_PLL(void);
uint16_t GET_CRC16(uint16_t* data, int length);
uint8_t GET_CRC8(uint8_t* data, int length);
void TIM1_INT_Init( u16 arr, u16 psc);
void buzzer(SND_CODE);


#endif  //__BOARD_H__
