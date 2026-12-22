#include "common.h"

extern s32 D_800A2A30_main;
extern OSMesgQueue *D_800A2A38_main;

// libultra osPiGetCmdQueue.
OSMesgQueue *osPiGetCmdQueue(void) {
    if (!D_800A2A30_main) {
        return NULL;
    }
    return D_800A2A38_main;
}
