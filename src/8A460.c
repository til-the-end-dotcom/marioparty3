#include "common.h"

extern f32 D_800A12A4_main;

// TRUE if x is within D_800A12A4 of 0.
s32 func_80089860_main(f32 arg0) {
    if (-D_800A12A4_main <= arg0 && arg0 <= D_800A12A4_main) {
        return 1;
    }
    return 0;
}
