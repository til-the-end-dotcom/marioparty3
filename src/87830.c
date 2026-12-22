#include "common.h"

extern s32 D_800A2DBC_main;

// libultra: returns the head of the list of all threads (the debug monitor walks it).
s32 func_80086C30_main(void) {
    return D_800A2DBC_main;
}
