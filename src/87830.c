#include "common.h"

extern s32 D_800A2DBC_main;

// libultra: returns the head of the list of all threads (the debug monitor walks it).
s32 __osGetActiveQueue(void) {
    return D_800A2DBC_main;
}
