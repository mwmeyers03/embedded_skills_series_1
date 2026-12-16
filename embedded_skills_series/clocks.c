#include <msp430.h>
#include "clocks.h"

void select_crystal_pins(void)
{
    PJSEL1 &= ~(BIT4 | BIT5);
    PJSEL0 |= BIT4 | BIT5;
}

int config_ACLK_to_32KHz(void)
{
    unsigned int attempts;
    int ready = 0;
    CSCTL0_H = CSKEY_H;
    CSCTL4 &= ~(LFXTOFF | LFXTBYPASS);
    /* Count retries, not elapsed time. A missing crystal must not hang boot. */
    for (attempts = 0; attempts < 4096U; ++attempts) {
        CSCTL5 &= ~LFXTOFFG;
        SFRIFG1 &= ~OFIFG;
        __delay_cycles(512);
        if (!(CSCTL5 & LFXTOFFG)) {
            CSCTL2 = (CSCTL2 & ~SELA_7) | SELA__LFXTCLK;
            CSCTL3 = (CSCTL3 & ~(DIVA0 | DIVA1 | DIVA2)) | DIVA__1;
            ready = 1;
            break;
        }
    }
    CSCTL0_H = 0;
    return ready;
}
