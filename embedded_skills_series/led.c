#include "led.h"

void init_led(void)
{
    /* Set the latches before enabling output drivers. Preserve other GPIO. */
    P1OUT &= ~RED_LED;
    P9OUT |= GREEN_LED;
    P1DIR |= RED_LED;
    P9DIR |= GREEN_LED;
}

void alternate_leds(void)
{
    P1OUT ^= RED_LED;
    P9OUT ^= GREEN_LED;
}

void show_clock_fault(void)
{
    P1OUT |= RED_LED;
    P9OUT |= GREEN_LED;
}
