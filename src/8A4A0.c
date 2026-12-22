#include "common.h"

f32 func_80089820_main(f32, f32);

// True if arg0 and arg1 differ by no more than arg2.
f32 func_800898A0_main(f32 arg0, f32 arg1, f32 arg2) {
    return func_80089820_main(arg0 - arg1, arg2);
}
