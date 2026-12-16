#ifndef LED_H
#define LED_H
#include <msp430.h>
#define RED_LED BIT0
#define GREEN_LED BIT7
void init_led(void);
void alternate_leds(void);
void show_clock_fault(void);
#endif
