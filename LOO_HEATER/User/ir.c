#include "board.h"
// ===================================================================================
// SAMSUNG Protocol Implementation
// ===================================================================================
//
// The SAMSUNG protocol corresponds to the NEC protocol, except that the start pulse is
// 4.5ms long and the address byte is sent twice. The telegram is repeated every 108ms
// as long as the button is pressed.

#define IR_on()    PIN_output(P_HEAT)
#define IR_off()    PIN_input_PD(P_HEAT)
// Macros to modulate the signals according to NEC protocol (compensated timings for 1.5Mhz)
#define NEC_startPulse()    {IR_on(); Delay_Us(9000); IR_off(); Delay_Us(4500);}
#define NEC_repeatPulse()   {IR_on(); Delay_Us(9000); IR_off(); Delay_Us(2250);}
#define NEC_normalPulse()   {IR_on(); Delay_Us( 552); IR_off(); Delay_Us( 543);}
#define NEC_bit1Pause()     Delay_Us(1125)  // 1687.5us - 562.5us = 1125us
#define NEC_repeatCode()    {Delay_Ms(40); NEC_repeatPulse(); NEC_normalPulse(); Delay_Ms(56);}

#define SAM_startPulse()    {IR_on(); Delay_Us(4500); IR_off(); Delay_Us(4500);}
#define SAM_repeatPause()   Delay_Ms(44)



// Send a single byte via IR
void NEC_sendByte(uint8_t value) {
    for(uint8_t i=8; i; i--, value>>=1) {   // send 8 bits, LSB first
      NEC_normalPulse();                    // 562us burst, 562us pause
      if(value & 1) NEC_bit1Pause();        // extend pause if bit is 1
    }
  }


// Send complete telegram (start frame + address + command) via IR
void SAM_sendCode(uint8_t addr, uint8_t cmd) {

    // Send telegram
    PIN_high(P_LED);
    SAM_startPulse();         // 4.5ms burst + 4.5ms pause to signify start of transmission
    SAM_startPulse();         // 4.5ms burst + 4.5ms pause to signify start of transmission
    NEC_sendByte(addr);       // send address byte again
    NEC_sendByte(cmd);        // send command byte
    NEC_sendByte(~cmd);       // send inverse of command byte
    NEC_normalPulse();        // 562us burst to signify end of transmission
    PIN_low(P_LED);

}
extern volatile uint32_t Time;
#define TIMEOUT 50000
#if 1


ERROR_CODE get_ir_byte(uint8_t* dat)
{
    uint8_t data =0;
    uint32_t timeOut = Time + TIMEOUT;
    uint32_t oldTime = 0;
    uint32_t timePass = 0;

    for(int i=0; i<8; i++)
    {
        do {
          if(Time >timeOut) return ERR_TIMEOUT;
        }while(0==((GPIOC->INDR>>4)&1));   // wait raising

        oldTime = Time; // Save raising edge

        do {
          if(Time >timeOut) return ERR_TIMEOUT;
        }while(1==((GPIOC->INDR>>4)&1));   // wait falling

        timePass = Time - oldTime;  // measure high length

        if(timePass > 200)
        {
            //printf("Long signal means Start Signal and It could be preempt: %d\r\n", timePass);
            return ERR_INVALID;
        }
        data |= ((timePass > 100) ? 1: 0) << i;
    }
    *dat = data;
    return ERR_OK;
}

ERROR_CODE SAM_receiveCode(uint8_t* cmd)
{
    for(int i=0; i<3; i++)
    {
      ERROR_CODE code = get_ir_byte(&cmd[i]);
      if(code == ERR_INVALID)
        return ERR_INVALID;
      else if(code == ERR_TIMEOUT)
        return ERR_TIMEOUT;
    }
    return ERR_OK;
}

#else
int SAM_receiveCode(uint8_t* cmd)
{
    uint32_t oldTime =0;
    uint32_t timePass =0;

    oldTime = Time;
    uint32_t timeOut = Time;
    uint16_t timeArray[256];
    for(int i=0;i<10;i++)
    {
      do{if(Time-timeOut > TIMEOUT) return -1;}
      while(!((GPIOC->INDR>>4)&1));  // hold low
      oldTime = Time;

      do{if(Time-timeOut > TIMEOUT) return -1;}
      while((GPIOC->INDR>>4)&1);   // hold high
      timePass= Time - oldTime;
      timeArray[i] = timePass;
    }
    for(int i=0;i<10;i++)
    {
      printf("%04d, ", timeArray[i]);
    }
    return 1;
}
#endif

