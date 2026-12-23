#include "common.h"

extern OSTimer *__osTimerList;
extern OSTime __osCurrentTime;
extern u32 __osBaseCounter;
extern u32 __osViIntrCount;
extern u32 __osTimerCounter;
u32 __osDisableInt(void);
void __osRestoreInt(u32);
void __osSetCompare(u32);

void __osTimerServicesInit(void) {
    __osCurrentTime = 0;
    __osBaseCounter = 0;
    __osViIntrCount = 0;
    __osTimerList->prev = __osTimerList;
    __osTimerList->next = __osTimerList->prev;
    __osTimerList->value = 0;
    __osTimerList->interval = __osTimerList->value;
    __osTimerList->mq = NULL;
    __osTimerList->msg = 0;
}

extern OSThread *__osRunQueue;   // __osRunningThread
extern OSMesgQueue D_800D41A8_main; // __osProfTimerQ
extern OSProf *D_800CCF24_main;     // __osProfileList
extern OSProf *D_800D4190_main;     // __osProfileListEnd
extern u32 D_800CC0B0_main;         // __osProfileOverflowBin
void __osSetTimerIntr(OSTime tim);
OSTime __osInsertTimer(OSTimer *t);

void __osTimerInterrupt(void) {
    OSTimer *t;
    u32 count;
    u32 elapsed_cycles;
    u32 pc;
    s32 offset;
    OSProf *prof;

    if (__osTimerList->next == __osTimerList) {
        return;
    }
    while (1) {
        t = __osTimerList->next;
        if (t == __osTimerList) {
            __osSetCompare(0);
            __osTimerCounter = 0;
            break;
        }
        count = osGetCount();
        elapsed_cycles = count - __osTimerCounter;
        __osTimerCounter = count;
        if (elapsed_cycles < t->value) {
            t->value -= elapsed_cycles;
            __osSetTimerIntr(t->value);
            return;
        } else {
            t->prev->next = t->next;
            t->next->prev = t->prev;
            t->next = NULL;
            t->prev = NULL;
            if (t->mq != NULL) {
                if (t->mq != &D_800D41A8_main) {
                    osSendMesg(t->mq, t->msg, OS_MESG_NOBLOCK);
                } else {
                    pc = __osRunQueue->context.pc;
                    for (prof = D_800CCF24_main; prof < D_800D4190_main; prof++) {
                        offset = pc - (u32)prof->text_start;
                        if (offset >= 0 && (s32)((u32)prof->text_end - pc) > 0) {
                            prof->histo_base[offset >> 2]++;
                            goto done;
                        }
                    }
                    D_800CC0B0_main++;
                }
            }
        done:
            if (t->interval != 0) {
                t->value = t->interval;
                __osInsertTimer(t);
            }
        }
    }
}

void __osSetTimerIntr(OSTime tim) {
    OSTime NewTime;
    u32 savedMask;

    if (tim < 468) {
        tim = 468;
    }
    savedMask = __osDisableInt();
    __osTimerCounter = osGetCount();
    NewTime = __osTimerCounter + tim;
    __osSetCompare(NewTime);
    __osRestoreInt(savedMask);
}

OSTime __osInsertTimer(OSTimer *t) {
    OSTimer *timep;
    OSTime tim;
    u32 savedMask;

    savedMask = __osDisableInt();
    for (timep = __osTimerList->next, tim = t->value; timep != __osTimerList && tim > timep->value;
         tim -= timep->value, timep = timep->next) {
    }
    t->value = tim;
    if (timep != __osTimerList) {
        timep->value -= tim;
    }
    t->next = timep;
    t->prev = timep->prev;
    timep->prev->next = t;
    timep->prev = t;
    __osRestoreInt(savedMask);
    return tim;
}
