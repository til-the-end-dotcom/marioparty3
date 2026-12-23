#include "common.h"

typedef struct {
    u8 dummy;
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u16 button;
    s8 stick_x;
    s8 stick_y;
} __OSContReadFormat;

extern u8 __osContLastCmd;
extern u32 __osContPifRam[];
extern u8 __osMaxControllers;
void __osSiGetAccess(void);
void __osSiRelAccess(void);
s32 __osSiRawStartDma(s32 direction, void *dramAddr);
void __osPackReadData(void);

s32 osContStartReadData(OSMesgQueue *mq) {
    s32 ret = 0;

    __osSiGetAccess();
    if (__osContLastCmd != 1) {
        __osPackReadData();
        ret = __osSiRawStartDma(OS_WRITE, __osContPifRam);
        osRecvMesg(mq, NULL, OS_MESG_BLOCK);
    }
    ret = __osSiRawStartDma(OS_READ, __osContPifRam);
    __osContLastCmd = 1;
    __osSiRelAccess();
    return ret;
}

void osContGetReadData(OSContPad *data) {
    u8 *ptr;
    __OSContReadFormat readformat;
    int i;

    ptr = (u8 *)__osContPifRam;
    for (i = 0; i < __osMaxControllers; i++, ptr += sizeof(__OSContReadFormat), data++) {
        readformat = *(__OSContReadFormat *)ptr;
        data->errno = (readformat.rxsize & 0xC0) >> 4;
        if (data->errno == 0) {
            data->button = readformat.button;
            data->stick_x = readformat.stick_x;
            data->stick_y = readformat.stick_y;
        }
    }
}

extern u32 __osContPifStatus;

void __osPackReadData(void) {
    u8 *ptr;
    __OSContReadFormat readformat;
    int i;

    ptr = (u8 *)__osContPifRam;
    for (i = 0; i < 15; i++) {
        __osContPifRam[i] = 0;
    }
    __osContPifStatus = 1;
    readformat.dummy = 0xFF;
    readformat.txsize = 1;
    readformat.rxsize = 4;
    readformat.cmd = 1;
    readformat.button = 0xFFFF;
    readformat.stick_x = -1;
    readformat.stick_y = -1;
    for (i = 0; i < __osMaxControllers; i++) {
        *(__OSContReadFormat *)ptr = readformat;
        ptr += sizeof(readformat);
    }
    *ptr = 0xFE;
}
