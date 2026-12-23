#include "common.h"

typedef struct {
    unsigned type : 6;
    unsigned length : 2;
    char buf[3];
} rdbPacketRS_;

extern s32 __osRdb_IP6_Empty;
extern u32 __osRdbSendPacketCnt;
extern u32 __osRdbSendBufPackets;
extern u32 __osRdb_IP6_CurWrite;
extern rdbPacketRS_ *__osRdbSendBuf;

u32 __osRdbSend(u8 *buf, u32 size, u32 type) {
    rdbPacketRS_ packet;
    u32 i;
    u32 sent = 0;
    u32 count;
    u32 length;
    rdbPacketRS_ *p;
    int needToSendFirst = 0;
    u32 mask = __osDisableInt();

    count = 0;

    if (__osRdb_IP6_Empty) {
        __osRdb_IP6_Empty = 0;
        packet.type = type;
        length = (size < 4) ? size : 3;
        packet.length = length;
        for (i = 0; i < length; i++) {
            packet.buf[i] = buf[sent++];
        }
        size -= length;
        count = length;
        needToSendFirst = 1;
    }
    while (size != 0 && __osRdbSendPacketCnt < __osRdbSendBufPackets) {
        length = (size < 4) ? size : 3;
        p = &__osRdbSendBuf[__osRdb_IP6_CurWrite];
        p->type = type;
        p->length = length;
        for (i = 0; i < length; i++) {
            p->buf[i] = buf[sent++];
        }
        __osRdb_IP6_CurWrite++;
        if (__osRdb_IP6_CurWrite >= __osRdbSendBufPackets) {
            __osRdb_IP6_CurWrite = 0;
        }
        __osRdbSendPacketCnt++;
        size -= length;
        count += length;
    }
    if (needToSendFirst) {
        *(u32 *)0xC0000000 = *(u32 *)&packet;
    }
    __osRestoreInt(mask);
    return count;
}
