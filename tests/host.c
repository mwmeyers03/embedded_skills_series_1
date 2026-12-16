#include <assert.h>
#include <stdio.h>
#include <setjmp.h>
#include "msp430.h"

static unsigned int faults, polls;
static jmp_buf slept;
static void crystal_step(unsigned int n)
{
    assert(n == 512 && CSCTL0_H == CSKEY_H);
    if (++polls <= faults) CSCTL5 |= LFXTOFFG;
}
static void enter_sleep(int mode)
{
    assert(mode == (LPM3_bits | GIE));
    longjmp(slept, 1);
}
#define main board_entry
#include "../embedded_skills_series/clocks.c"
#include "../embedded_skills_series/led.c"
#include "../embedded_skills_series/main.c"
#undef main

int main(void)
{
    int i;
    P1OUT=0xff; P9OUT=3; P1DIR=2; P9DIR=1;
    PJSEL0=1; PJSEL1=0xff; PM5CTL0=0x81;
    CSCTL2=CSCTL3=0xffff; CSCTL4=0x11;
    TA0CCTL0=TA0CCR0=0xffff;
    faults=7;
    if (!setjmp(slept)) board_entry();
    assert(polls==8 && CSCTL0_H==0 && CSCTL4==0);
    assert(CSCTL2==0xf8ff && CSCTL3==0xf8ff);
    assert(PJSEL0==0x31 && PJSEL1==0xcf && PM5CTL0==0x80);
    assert(P1OUT==0xfe && P9OUT==0x83 && P1DIR==3 && P9DIR==0x81);
    assert(TA0CCR0==16383 && TA0CCTL0==CCIE && TA0CTL==0x114);
    for (i=0;i<10000;i++) {
        T0A0_ISR();
        assert(P1OUT==(i%2 ? 0xfe : 0xff));
        assert(P9OUT==(i%2 ? 0x83 : 3));
    }
    CSCTL5 |= LFXTOFFG;
    T0A0_ISR();
    assert(P1OUT==255 && P9OUT==131 && !TA0CTL && !TA0CCTL0);
    polls=0; faults=5000;
    if (!setjmp(slept)) board_entry();
    assert(polls==4096 && CSCTL0_H==0 && !TA0CTL && !TA0CCTL0);
    assert(P1OUT==255 && P9OUT==131);
    puts("Passed startup, GPIO preservation, 10000 interrupts and fault checks");
    return 0;
}
