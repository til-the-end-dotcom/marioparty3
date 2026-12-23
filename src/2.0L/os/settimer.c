#include "common.h"

#include "PR/os_internal.h"

extern OSTimer *__osTimerList;
extern u32 __osTimerCounter;
OSTime __osInsertTimer(OSTimer *t);
void __osSetTimerIntr(OSTime tim);

int osSetTimer(OSTimer *t, OSTime countdown, OSTime interval, OSMesgQueue *mq, OSMesg msg) {
    OSTime tim;
    OSTimer *spC;
    u32 saveMask;
    u32 count;

    t->next = NULL;
    t->prev = NULL;
    t->interval = interval;
    t->value = (countdown != 0) ? countdown : interval;
    t->mq = mq;
    t->msg = msg;
    saveMask = __osDisableInt();
    if (__osTimerList->next != __osTimerList) {
        spC = __osTimerList->next;
        count = osGetCount();
        tim = count - __osTimerCounter;
        if (tim < spC->value) {
            spC->value -= tim;
        } else {
            spC->value = 1;
        }
    }
    __osInsertTimer(t);
    __osSetTimerIntr(__osTimerList->next->value);
    __osRestoreInt(saveMask);
    return 0;
}
