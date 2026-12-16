/*
 * Worked extension to the IEEE UCF Embedded Programming Skills Series.
 * Original exercise and authors are credited in the repository README.
 */
#include <msp430.h>
#include "main.h"
#include "clocks.h"
#include "led.h"

static void start_timer(void)
{
    TA0CTL = MC_0 | TACLR;
    TA0CCR0 = PERIOD_REGISTER;
    TA0CCTL0 = CCIE; /* Also clears stale CCIFG. */
    TA0CTL = TASSEL_1 | ID_0 | MC_1 | TACLR;
}

void main(void)
{
    WDTCTL = WDTPW | WDTHOLD;
    init_led();
    select_crystal_pins();
    PM5CTL0 &= ~LOCKLPM5;

    if (config_ACLK_to_32KHz()) {
        start_timer();
    } else {
        show_clock_fault();
    }

    for (;;) {
        __bis_SR_register(LPM3_bits | GIE);
        __no_operation();
    }
}

#pragma vector = TIMER0_A0_VECTOR
__interrupt void T0A0_ISR(void)
{
    if (CSCTL5 & LFXTOFFG) {
        TA0CTL = MC_0;
        TA0CCTL0 = 0;
        show_clock_fault();
    } else {
        alternate_leds();
    }
}
