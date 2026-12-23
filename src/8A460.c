#include "common.h"

extern f32 D_800A12A4_main;

// TRUE if x is within D_800A12A4 of 0.
s32 HuIsZeroEps(f32 x) {
    if (-D_800A12A4_main <= x && x <= D_800A12A4_main) {
        return 1;
    }
    return 0;
}
