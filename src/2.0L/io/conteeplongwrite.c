#include "common.h"

extern OSTimer D_800D41C8_main;
extern OSMesgQueue __osEepromTimerQ;
extern OSMesg __osEepromTimerMsg;

s32 osEepromLongWrite(OSMesgQueue *mq, u8 address, u8 *buffer, int nbytes) {
    s32 ret = 0;

    while (nbytes > 0) {
        ret = osEepromWrite(mq, address, buffer);
        if (ret != 0) {
            return ret;
        }
        nbytes -= 8;
        address++;
        buffer += 8;
        osSetTimer(&D_800D41C8_main, 562500, 0, &__osEepromTimerQ, &__osEepromTimerMsg);
        osRecvMesg(&__osEepromTimerQ, NULL, OS_MESG_BLOCK);
    }
    return ret;
}
