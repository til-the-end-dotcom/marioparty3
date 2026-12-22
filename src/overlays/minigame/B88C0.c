#include "common.h"

// Shared minigame code: a small random number generator with its own seed.

extern s32 D_800EB900_minigame;

// Advances a random seed.
s32 MgRandStep(u32 seed) {
    u32 hi;
    u32 lo;

    if (seed == 0) {
        seed = rand8();
        seed ^= osGetCount();
        seed ^= 0xD826BC89;
    }
    hi = seed / 127773;
    lo = seed % 127773;
    seed = hi * 2836;
    return seed - lo * 16807;
}

// Seeds the generator.
void MgRandInit(void) {
    D_800EB900_minigame = MgRandStep(D_800EB900_minigame);
}

// Random number from 0 to n - 1.
u32 MgRandMod(u32 arg0) {
    s32 temp_v0;

    temp_v0 = MgRandStep(D_800EB900_minigame);
    D_800EB900_minigame = temp_v0;
    return (u32)(temp_v0 & 0x7FFFFFFF) % arg0;
}
