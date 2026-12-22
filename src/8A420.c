#include "common.h"

// True if arg0 lies in [-arg1, arg1].
s32 func_80089820_main(f32 value, f32 limit) {
    return (-limit <= value) & (value <= limit);
}
