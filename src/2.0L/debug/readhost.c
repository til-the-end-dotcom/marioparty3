#include "common.h"

u32 __osRdbSend(u8 *buf, u32 size, u32 type);
extern s32 __osReadHostInitF;
extern OSMesgQueue __osReadHostMesgQ;
extern OSMesg __osReadHostMesgBuf[];
extern u8 *__osRdb_Read_Data_Buf;
extern u32 __osRdb_Read_Data_Ct;

void osReadHost(void *dramAddr, u32 nbytes) {
    char tstr[4];
    u32 sent = 0;

    if (!__osReadHostInitF) {
        osCreateMesgQueue(&__osReadHostMesgQ, __osReadHostMesgBuf, 1);
        osSetEventMesg(0xF, &__osReadHostMesgQ, NULL);
        __osReadHostInitF = 1;
    }
    __osRdb_Read_Data_Buf = dramAddr;
    __osRdb_Read_Data_Ct = nbytes;
    while (sent == 0) {
        sent += __osRdbSend((u8 *)tstr, 1, 5);
    }
    osRecvMesg(&__osReadHostMesgQ, NULL, OS_MESG_BLOCK);
}
