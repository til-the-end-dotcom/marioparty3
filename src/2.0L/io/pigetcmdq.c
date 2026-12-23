#include "common.h"

extern s32 __osPiDevMgr;
extern OSMesgQueue *D_800A2A38_main;

// libultra osPiGetCmdQueue.
OSMesgQueue *osPiGetCmdQueue(void) {
    if (!__osPiDevMgr) {
        return NULL;
    }
    return D_800A2A38_main;
}
