#ifndef MAIN_H
#define MAIN_H
#define ACLK_HZ 32768UL
#ifndef SWAPS_PER_SECOND
#define SWAPS_PER_SECOND 2UL
#endif
#if SWAPS_PER_SECOND < 1 || SWAPS_PER_SECOND > ACLK_HZ
#error Invalid timer frequency
#elif ACLK_HZ % SWAPS_PER_SECOND
#error Use an integer divisor of ACLK to avoid frequency rounding
#endif
#define PERIOD_REGISTER ((ACLK_HZ / SWAPS_PER_SECOND) - 1UL)
#endif
