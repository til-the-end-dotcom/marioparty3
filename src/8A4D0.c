#include "common.h"

f32 func_80089860_main(f32);

// True if the two values differ by no more than the global tolerance (see func_80089860_main).
f32 func_800898D0_main(f32 a, f32 b) {
    return func_80089860_main(a - b);
}
