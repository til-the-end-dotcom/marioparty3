#include "common.h"

// True if value lies in [-limit, limit].
s32 HuIsWithin(f32 value, f32 limit) {
    return (-limit <= value) & (value <= limit);
}
