#include "common.h"

f32 HuIsWithin(f32, f32);

// True if a and b differ by no more than range.
f32 HuIsNear(f32 a, f32 b, f32 range) {
    return HuIsWithin(a - b, range);
}
