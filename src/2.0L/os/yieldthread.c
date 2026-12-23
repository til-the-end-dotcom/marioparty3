#include "common.h"

extern OSThread *__osRunningThread;
extern OSThread *__osRunQueue;
void __osEnqueueAndYield(OSThread **);

void osYieldThread(void) {
    register u32 saveMask = __osDisableInt();

    __osRunningThread->state = OS_STATE_RUNNABLE;
    __osEnqueueAndYield(&__osRunQueue);
    __osRestoreInt(saveMask);
}
