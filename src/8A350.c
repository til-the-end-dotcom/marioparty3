#include "common.h"

// Sign of x: -1, 0 or 1.
s32 func_80089750_main(f32 arg0) {
    if (arg0 < 0.0f) {
        return -1;
    }
    if (0.0f < arg0) {
        return 1;
    }
    return 0;
}

// Sign of x, counting values within range of 0 as 0.
s32 func_80089790_main(f32 arg0, f32 arg1) {
    if (arg0 < -arg1) {
        return -1;
    }
    if (arg1 < arg0) {
        return 1;
    }
    return 0;
}
