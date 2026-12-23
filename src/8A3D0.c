#include "common.h"

extern f32 D_800A12A4_main;

// Returns -1, 0 or 1, treating values near zero as 0.
s32 HuSignEps(f32 x) {
    f32 eps = D_800A12A4_main;

    if (x < -eps) {
        return -1;
    }
    if (eps < x) {
        return 1;
    }
    return 0;
}
