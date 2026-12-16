/* Register double for host tests. Constants model only the fields in this lab. */
#ifndef HOST_MSP430_H
#define HOST_MSP430_H
#include <stdint.h>
#define BIT0 1
#define BIT4 16
#define BIT5 32
#define BIT7 128
#define SELA_7 0x700
#define SELA__LFXTCLK 0
#define DIVA0 0x100
#define DIVA1 0x200
#define DIVA2 0x400
#define DIVA__1 0
#define CSKEY_H 0xa5
#define LFXTOFF 1
#define LFXTBYPASS 16
#define LFXTOFFG 1
#define OFIFG 2
#define MC_0 0
#define MC_1 16
#define TACLR 4
#define CCIE 16
#define TASSEL_1 256
#define ID_0 0
#define WDTPW 0x5a00
#define WDTHOLD 128
#define LOCKLPM5 1
#define LPM3_bits 0xd0
#define GIE 8
#define __interrupt
#define __delay_cycles(n) crystal_step(n)
#define __bis_SR_register(n) enter_sleep(n)
#define __no_operation() ((void)0)
static uint8_t P1OUT,P9OUT,P1DIR,P9DIR,PJSEL0,PJSEL1,CSCTL0_H,SFRIFG1;
static uint16_t CSCTL2,CSCTL3,CSCTL4,CSCTL5,WDTCTL,PM5CTL0,TA0CTL,TA0CCR0,TA0CCTL0;
#endif
