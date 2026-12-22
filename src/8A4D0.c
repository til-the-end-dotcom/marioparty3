#include "common.h"

f32 HuIsZeroEps(f32);

// True if the two values differ by no more than the global tolerance (see HuIsZeroEps).
f32 HuIsNearEps(f32 a, f32 b) {
    return HuIsZeroEps(a - b);
}
