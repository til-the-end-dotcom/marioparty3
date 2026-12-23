#include "common.h"

extern s32 __osActiveQueue;

// libultra: returns the head of the list of all threads (the debug monitor walks it).
s32 __osGetActiveQueue(void) {
    return __osActiveQueue;
}
