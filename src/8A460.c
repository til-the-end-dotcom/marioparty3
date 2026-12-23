#include "common.h"

extern f32 HuMathEps;

// TRUE if x is within HuMathEps of 0.
s32 HuIsZeroEps(f32 x) {
    if (-HuMathEps <= x && x <= HuMathEps) {
        return 1;
    }
    return 0;
}
