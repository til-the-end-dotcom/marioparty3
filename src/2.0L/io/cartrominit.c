#include "common.h"

extern s32 __osCartRomFirstF;
extern OSPiHandle __CartRomHandle;
extern OSPiHandle *__osPiTable;

OSPiHandle *osCartRomInit(void) {
    u32 value = 0;
    u32 saveMask;
    register u32 stat;
    u32 latency;
    u32 pulse;
    u32 pageSize;
    u32 relDuration;

    __osPiGetAccess();
    if (!__osCartRomFirstF) {
        __osPiRelAccess();
        return &__CartRomHandle;
    }
    __osCartRomFirstF = 0;
    __CartRomHandle.type = 0;
    __CartRomHandle.baseAddress = 0xB0000000;
    __CartRomHandle.domain = 0;
    __CartRomHandle.speed = 0;
    bzero(&__CartRomHandle.transferInfo, sizeof(__OSTranxInfo));
    stat = *(vu32 *)0xA4600010;
    while (stat & 3) {
        stat = *(vu32 *)0xA4600010;
    }
    latency = *(vu32 *)0xA4600014;
    pageSize = *(vu32 *)0xA460001C;
    relDuration = *(vu32 *)0xA4600020;
    pulse = *(vu32 *)0xA4600018;
    *(vu32 *)0xA4600014 = 0xFF;
    *(vu32 *)0xA460001C = 0;
    *(vu32 *)0xA4600020 = 3;
    *(vu32 *)0xA4600018 = 0xFF;
    value = *(vu32 *)(__CartRomHandle.baseAddress | 0xA0000000);
    *(vu32 *)0xA4600014 = latency;
    *(vu32 *)0xA460001C = pageSize;
    *(vu32 *)0xA4600020 = relDuration;
    *(vu32 *)0xA4600018 = pulse;
    __CartRomHandle.latency = value & 0xFF;
    __CartRomHandle.pageSize = (value >> 16) & 0xF;
    __CartRomHandle.relDuration = (value >> 20) & 0xF;
    __CartRomHandle.pulse = (value >> 8) & 0xFF;
    saveMask = __osDisableInt();
    __CartRomHandle.next = __osPiTable;
    __osPiTable = &__CartRomHandle;
    __osRestoreInt(saveMask);
    __osPiRelAccess();
    return &__CartRomHandle;
}
