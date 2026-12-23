#include "common.h"
#include "PR/os_internal.h"
#include "PR/rdb.h"

extern void __osPiGetAccess(void);
extern void __osPiRelAccess(void);

extern OSDevMgr __osPiDevMgr;
extern u32 __osPiAccessQueueEnabled;
extern OSMesgQueue __osPiAccessQueue;
extern OSThread piThread;
extern u8 piThreadStack[OS_PIM_STACKSIZE];
extern OSThread ramromThread;
extern u8 ramromThreadStack[1024];
extern OSMesgQueue getRamromQ;
extern OSMesg getRamromBuf[1];
extern OSMesgQueue freeRamromQ;
extern OSMesg freeRamromBuf[1];
extern OSMesgQueue piEventQueue;
extern OSMesg piEventBuf[1];

extern void __osDevMgrMain(void *);
extern void __osPiCrateAccessQueue(void);
extern s32 __osEPiRawStartDma(OSPiHandle *, s32, u32, void *, u32);

static void ramromMain(void *arg);

void osCreatePiManager(OSPri pri, OSMesgQueue *cmdQ, OSMesg *cmdBuf, s32 cmdMsgCnt) {
    u32 savedMask;
    OSPri oldPri;
    OSPri myPri;

    if (!__osPiDevMgr.active) {
        osCreateMesgQueue(cmdQ, cmdBuf, cmdMsgCnt);
        osCreateMesgQueue(&piEventQueue, piEventBuf, 1);
        if (!__osPiAccessQueueEnabled) {
            __osPiCrateAccessQueue();
        }
        osSetEventMesg(OS_EVENT_PI, &piEventQueue, (OSMesg)0x22222222);
        oldPri = -1;
        myPri = osGetThreadPri(NULL);
        if (myPri < pri) {
            oldPri = myPri;
            osSetThreadPri(NULL, pri);
        }
        savedMask = __osDisableInt();
        __osPiDevMgr.active = 1;
        __osPiDevMgr.thread = &piThread;
        __osPiDevMgr.cmdQueue = cmdQ;
        __osPiDevMgr.evtQueue = &piEventQueue;
        __osPiDevMgr.acsQueue = &__osPiAccessQueue;
        __osPiDevMgr.dma = osPiRawStartDma;
        __osPiDevMgr.edma = __osEPiRawStartDma;
        osCreateThread(&piThread, 0, __osDevMgrMain, &__osPiDevMgr,
                       &piThreadStack[OS_PIM_STACKSIZE], pri);
        osStartThread(&piThread);
        osCreateThread(&ramromThread, 0, ramromMain, NULL,
                       &ramromThreadStack[1024], pri - 1);
        osStartThread(&ramromThread);
        __osRestoreInt(savedMask);
        if (oldPri != -1) {
            osSetThreadPri(NULL, oldPri);
        }
    }
}

static void ramromMain(void *arg) {
    u32 sent;
    u8 tmp;

    osCreateMesgQueue(&getRamromQ, getRamromBuf, 1);
    osCreateMesgQueue(&freeRamromQ, freeRamromBuf, 1);
    osSetEventMesg(OS_EVENT_RDB_REQ_RAMROM, &getRamromQ, NULL);
    osSetEventMesg(OS_EVENT_RDB_FREE_RAMROM, &freeRamromQ, NULL);
    while (TRUE) {
        osRecvMesg(&getRamromQ, NULL, OS_MESG_BLOCK);
        __osPiGetAccess();
        sent = 0;
        while (sent == 0) {
            sent += __osRdbSend(&tmp, 1, RDB_TYPE_GtoH_RAMROM);
        }
        osRecvMesg(&freeRamromQ, NULL, OS_MESG_BLOCK);
        __osPiRelAccess();
    }
}
