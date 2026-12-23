#include "common.h"

#include "PR/os_internal.h"

#define OS_IM_RCP 0x401

extern u32 __OSGlobalIntMask;

// libultra __osResetGlobalIntMask.
void __osResetGlobalIntMask(u32 mask) {
    register u32 saveMask = __osDisableInt();

    __OSGlobalIntMask &= ~(mask & ~OS_IM_RCP);
    __osRestoreInt(saveMask);
}
