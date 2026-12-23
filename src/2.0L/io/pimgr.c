#include "common.h"
#include "PR/os_internal.h"
#include "PR/rdb.h"

extern void __osPiGetAccess(void);
extern void __osPiRelAccess(void);

extern OSDevMgr __osPiDevMgr;       /* __osPiDevMgr */
extern u32 __osPiAccessQueueEnabled;            /* __osPiAccessQueueEnabled */
extern OSMesgQueue __osPiAccessQueue;    /* __osPiAccessQueue */
extern OSThread piThread;       /* piThread */
extern u8 D_800C2330_main[OS_PIM_STACKSIZE]; /* piThreadStack */
extern OSThread ramromThread;       /* ramromThread */
extern u8 D_800C34E0_main[1024];       /* ramromThreadStack */
extern OSMesgQueue getRamromQ;    /* getRamromQ */
extern OSMesg D_800C38F8_main[1];      /* getRamromBuf */
extern OSMesgQueue freeRamromQ;    /* freeRamromQ */
extern OSMesg D_800C3918_main[1];      /* freeRamromBuf */
extern OSMesgQueue piEventQueue;    /* piEventQueue */
extern OSMesg D_800C3938_main[1];      /* piEventBuf */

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
        osCreateMesgQueue(&piEventQueue, D_800C3938_main, 1);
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
                       &D_800C2330_main[OS_PIM_STACKSIZE], pri);
        osStartThread(&piThread);
        osCreateThread(&ramromThread, 0, ramromMain, NULL,
                       &D_800C34E0_main[1024], pri - 1);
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

    osCreateMesgQueue(&getRamromQ, D_800C38F8_main, 1);
    osCreateMesgQueue(&freeRamromQ, D_800C3918_main, 1);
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
