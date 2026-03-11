/********************************** (C) COPYRIGHT *******************************
 * File Name          : main.c
 * Author             : WCH
 * Version            : V1.0.0
 * Date               : 2023/12/25
 * Description        : Main program body.
 *********************************************************************************
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/

/*
 *@Note
 *Multiprocessor communication mode routine:
 *Master:USART1_Tx(PD5)\USART1_Rx(PD6).
 *This routine demonstrates that USART1 receives the data sent by CH341 and inverts
 *it and sends it (baud rate 115200).
 *
 *Hardware connection: PD5 -- Rx
 *                     PD6 -- Tx
 *
 */


#define DISCHAR_MS    (DISCHAR_DAY_LIM*24*60*60*1000)

#define DISCHAR_COUNT (DISCHAR_MS/31230)
//#define DISCHAR_COUNT 3

#define REMOTE_CONTROL
#ifdef REMOTE_CONTROL
//#define SLEEP_AUTO_WAKE_UP
#endif

#include "debug.h"
#include "board.h"

/* Global define */

void EXTI7_0_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void SysTick_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void ADC_Function_Init(void);

/* Global Variable */
STATUS_CODE  status = STATUS_OFF;

volatile uint32_t Time = 0;
void TIM1_UP_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void TIM1_UP_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM1, TIM_IT_Update)==SET)
    {
    if(Time & 1)    // Toggle
        // PIN_output(P_IR);
        PIN_low(P_HEAT);
    else
        // PIN_input_FL(P_IR);
        PIN_high(P_HEAT);
        Time++;
    }
    TIM_ClearITPendingBit( TIM1, TIM_IT_Update );
}

/*********************************************************************
 * @fn      EXTI0_IRQHandler
 *
 * @brief   This function handles EXTI0 Handler.
 *
 * @return  none
 */


void EXTI7_0_IRQHandler(void)
{
    if(EXTI_GetITStatus(EXTI_Line4)!=RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line4);
    }
    else if(EXTI_GetITStatus(EXTI_Line5)!=RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line5);
    }
    else if(EXTI_GetITStatus(EXTI_Line6)!=RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line6);
    }
    else if(EXTI_GetITStatus(EXTI_Line7)!=RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line7);
    }

}

/*********************************************************************
 * @fn      EXTI_INT_INIT
 *
 * @brief   Initializes EXTI collection.
 *
 * @return  none
 */
void AUTOWAKE_INT_INIT(void)
{
    EXTI_InitTypeDef EXTI_InitStructure = {0};

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);

    EXTI_InitStructure.EXTI_Line = EXTI_Line9;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Event;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);
}

void BOARD_INIT()
{
    // PP
    PIN_output(P_LED);

    // OD
    PIN_output_OD(P_BUZZER);
    PIN_output_PP(P_HEAT);

    // INPUT
    PIN_input_FL(P_UP);
    PIN_input_FL(P_DOWN);
    PIN_input_FL(P_LEFT);
    PIN_input_FL(P_RIGHT);

    PIN_high(P_HEAT);
    PIN_low(P_LED);
    PIN_high(P_BUZZER);

    //SWDIO
    PIN_alternate(P_SWDIO);
    USART_Printf_Init(115200);
}

/*********************************************************************
 * @fn      USARTx_CFG
 *
 * @brief   Initializes the USART2 & USART3 peripheral.
 *
 * @return  none
 */
void USARTx_CFG(void)
{
    GPIO_InitTypeDef  GPIO_InitStructure = {0};
    USART_InitTypeDef USART_InitStructure = {0};

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD | RCC_APB2Periph_USART1, ENABLE);

    /* USART1 TX-->D.5   RX-->D.6 */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_30MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOD, &GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOD, &GPIO_InitStructure);

    USART_InitStructure.USART_BaudRate = 115200;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;

    USART_Init(USART1, &USART_InitStructure);
    USART_Cmd(USART1, ENABLE);
}


// ==========================================
// 1. ?? Sleep ?? (600?A)
// ==========================================
void Simple_Sleep(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);

    PFIC->SCTLR &= ~(1<<2);     // SLEEPDEEP = 0
    PWR->CTLR &= ~(1<<1);       // PDDS = 0
    __WFI();
}
void Simple_Standby(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);

    PWR->CSR |= (1<<0);         // WUF flag clear
    PWR->CTLR |= (1<<1);        // PDDS = 1 (Standby)
    PFIC->SCTLR |= (1<<2);      // SLEEPDEEP = 1

    __WFI();
}

// Auto Wake-Up ?? (??? ????)
void Setup_Auto_Wakeup(uint32_t seconds)
{
    // LSI ?? ???
    RCC->RSTSCKR |= (1<<0);     // LSION = 1
    while(!(RCC->RSTSCKR & (1<<1)));  // LSIRDY ??

    // Auto Wake-Up ??
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);

    // // AWU ? ?? (LSI = ~128kHz, Prescaler = 10240)
    // uint32_t awu_count = (seconds * 128) / 10240;
    // if(awu_count > 63) awu_count = 63;  // 6-bit ???
    uint32_t awu_count  =63;
    PWR->AWUCSR |= (1<<1);      // AWUEN = 1 (Auto Wake-Up ???)
    PWR->AWUWR = awu_count;     // Wake-Up ? ??
}

void All_Peripherals(int ctrl)
{
    ADC_Cmd(ADC1, ctrl);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ctrl);

    TIM_Cmd(TIM1, ctrl);
    TIM_Cmd(TIM2, ctrl);

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ctrl);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ctrl);

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, ctrl);

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_WWDG, ctrl);
    // RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ctrl);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ctrl);

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ctrl);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ctrl);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ctrl);

}

void Prepare_Ultra_Low_Power(void)
{
    All_Peripherals(DISABLE);

    GPIO_InitTypeDef GPIO_InitStructure = {0};

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC |
                            RCC_APB2Periph_GPIOD, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_All;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    GPIO_Init(GPIOD, &GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_All;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
    GPIO_Init(GPIOC, &GPIO_InitStructure);
}

void Wakeup_Ultra_Low_Power(void)
{
    All_Peripherals(ENABLE);
    BOARD_INIT();
}

void EXT_INT_INIT(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    EXTI_InitTypeDef EXTI_InitStructure = {0};
    NVIC_InitTypeDef NVIC_InitStructure = {0};
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO | RCC_APB2Periph_GPIOC, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7 ;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    /* GPIO.C4 ----> EXTI_Line4 */
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource4);
    EXTI_InitStructure.EXTI_Line = EXTI_Line4;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    /* GPIO.C5 ----> EXTI_Line5 */
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource5);
    EXTI_InitStructure.EXTI_Line = EXTI_Line5;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    /* GPIO.C6 ----> EXTI_Line6 */
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource6);
    EXTI_InitStructure.EXTI_Line = EXTI_Line6;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    /* GPIO.C7 ----> EXTI_Line7 */
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource7);
    EXTI_InitStructure.EXTI_Line = EXTI_Line7;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel = EXTI7_0_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

#define HEAT_on()    {PIN_output(P_HEAT);PIN_low(P_HEAT);}
#define HEAT_off()   PIN_input_PD(P_HEAT)

void job()
{
    int32_t total = 0;

    if(!PIN_read(P_UP)) {
        total = 10 * 600;   // 10 min
        printf("POWER ON 10 MIN \r\n");
    } else if(!PIN_read(P_LEFT)) {
        total = 20 * 600;  // 20 min
        printf("POWER ON 20 MIN \r\n");
    } else if(!PIN_read(P_RIGHT)) {
        total = 30 * 600;  // 30 min
        printf("POWER ON 30 MIN \r\n");
    } else {
        return;
    }

    buzzer(SND_POWER_ON);
    HEAT_on();

    for(int32_t i = 0; i < total; i++) {
        Delay_Ms(100);

        // LED 점멸: 남은 비율에 따라 주기 결정
        // 100% 남음 → 30 (3초 주기), 0% 남음 → 2 (0.2초 주기)
        int32_t remain = total - i;
        int32_t blink_period = 2 + (int32_t)28 * remain / total;
        if(i % blink_period < blink_period / 2)
            PIN_high(P_LED);
        else
            PIN_low(P_LED);

        if(!PIN_read(P_DOWN)) {
            break;
        }
        if(!PIN_read(P_UP)) {
            total = 1 * 600;
            i = 0;
            printf("CHANGED TO 1 MIN \r\n");
            buzzer(SND_POWER_ON);
        } else if(!PIN_read(P_LEFT)) {
            total = 20 * 600;
            i = 0;
            printf("CHANGED TO 20 MIN \r\n");
            buzzer(SND_POWER_ON);
        } else if(!PIN_read(P_RIGHT)) {
            total = 10 * 600;
            i = 0;
            printf("CHANGED TO 10 MIN \r\n");
            buzzer(SND_POWER_ON);
        }
    }

    PIN_low(P_LED);
    buzzer(SND_POWER_OFF);
    HEAT_off();
    return;
}

/*********************************************************************
 * @fn      main
 *
 * @brief   Main program.
 *
 * @return  none
 */


int main(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    SystemCoreClockUpdate();
    Delay_Init();
    USART_Printf_Init(9600);
    printf("SystemClk:%d\r\n",SystemCoreClock);
    printf( "ChipID:%08x\r\n", DBGMCU_GetCHIPID() );

    Wakeup_Ultra_Low_Power();

    printf( "Download Pausing...\r\n");
    for(int i=0;i<5;i++) {
        PIN_high(P_LED);
        Delay_Ms(500);
        PIN_low(P_LED);
        Delay_Ms(500);
    }
    printf( "        ... Done\r\n");

    // TIM1_INT_Init( 1, 6); // 38Khz
    // TIM_Cmd( TIM1, ENABLE);

    EXT_INT_INIT();

    for(;;)
    {

        printf("Sleep \r\n");
        Prepare_Ultra_Low_Power();


        EXT_INT_INIT();
        Simple_Standby();

        // ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        printf("Wakes up \r\n");


        SetSysClockTo_48MHz_HSI_PLL();
        Wakeup_Ultra_Low_Power();
        //TIM_Cmd( TIM1, ENABLE);

        job();

    }

}
