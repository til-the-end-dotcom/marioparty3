#include "common.h"

f32 HuIsWithin(f32, f32);

// True if arg0 and arg1 differ by no more than arg2.
f32 HuIsNear(f32 arg0, f32 arg1, f32 arg2) {
    return HuIsWithin(arg0 - arg1, arg2);
}
