#include "common.h"

#include "PR/viint.h"

extern __OSViContext *__osViDevCurr;

void *osViGetCurrentFramebuffer(void) {
    register u32 saveMask = __osDisableInt();
    void *framep = __osViDevCurr->framep;

    __osRestoreInt(saveMask);
    return framep;
}
