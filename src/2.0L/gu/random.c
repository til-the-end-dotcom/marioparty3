#include "common.h"

extern u32 __osRandSeed;

// libultra guRandom.
int guRandom(void) {
    u32 x;

    x = (__osRandSeed << 2) + 2;
    x *= (x + 1);
    x = x >> 2;
    __osRandSeed = x;
    return x;
}
