#include "common.h"

extern s32 __osPiDevMgr;
extern OSMesgQueue *__osPiDevMgrCmdQueue;

// libultra osPiGetCmdQueue.
OSMesgQueue *osPiGetCmdQueue(void) {
    if (!__osPiDevMgr) {
        return NULL;
    }
    return __osPiDevMgrCmdQueue;
}
