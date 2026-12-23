#include "common.h"

extern u8 __osMaxControllers;
extern u8 __osContLastCmd;
void __osSiGetAccess(void);
void __osSiRelAccess(void);

#define CONT_CMD_END 0xFE

s32 osContSetCh(u8 ch) {
    s32 ret = 0;

    __osSiGetAccess();
    if (ch > MAXCONTROLLERS) {
        __osMaxControllers = MAXCONTROLLERS;
    } else {
        __osMaxControllers = ch;
    }
    __osContLastCmd = CONT_CMD_END;
    __osSiRelAccess();
    return ret;
}
