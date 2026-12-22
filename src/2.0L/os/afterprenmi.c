#include "common.h"

// libultra osAfterPreNMI.
s32 osAfterPreNMI(void) {
    return __osSpSetPc(0);
}
