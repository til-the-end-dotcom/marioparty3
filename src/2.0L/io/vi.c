#include "common.h"

#include "PR/viint.h"

extern __OSViContext __osViContexts[2];
extern __OSViContext *__osViDevCurr;
extern s32 D_80000300;
extern OSViMode D_800A4160_main;
extern OSViMode D_800A41B0_main;
extern OSViMode D_800A4110_main;
void osViSwapContext(void);

void __osViInit(void) {
    bzero(__osViContexts, sizeof(__osViContexts));
    __osViDevCurr = &__osViContexts[0];
    __osViNext = &__osViContexts[1];
    __osViNext->retraceCount = 1;
    __osViDevCurr->retraceCount = 1;
    __osViNext->framep = (void *)K0BASE;
    __osViDevCurr->framep = (void *)K0BASE;
    if (D_80000300 == OS_TV_PAL) {
        __osViNext->modep = &D_800A4160_main;
    } else if (D_80000300 == OS_TV_MPAL) {
        __osViNext->modep = &D_800A41B0_main;
    } else {
        __osViNext->modep = &D_800A4110_main;
    }
    __osViNext->state = VI_STATE_BLACK;
    __osViNext->control = __osViNext->modep->comRegs.ctrl;
    while (IO_READ(VI_CURRENT_REG) > 10) {
    }
    IO_WRITE(VI_CONTROL_REG, 0);
    osViSwapContext();
}
