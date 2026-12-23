// The game thread and its main loop. Start with HuMainThread.

#include "common.h"
#include "malloc.h"
#include "siman.h"

extern s32 Hu3DDrawCnt;
extern void *HuFrameBufTbl[3];
extern void *HuGfxStackTbl[4]; //TODO: is this correct size?
extern void *HuGfxUcodeTbl;
extern s32 HuGfxPendingFrameCnt;
extern u8 omVideoModeCur;
extern OSMesgQueue HuGameThreadMesgQ;
extern OSMesgQueue gameThreadMesgQ;
extern s32 Hu3DModelFrameCnt;
extern u32 nnRetraceCount;

extern void GameBootProc(void);
void InitScheduler(s32, s32);
void HuGfxInit(void **frameBuffers, s32 bufferCount, s32 segment, u64 **stacks, s32 *ucodeTable);
void HuProfInit(s16 ucodeNo, s16 gfxX, s16 gfxY, s16 intX, u16 intY);
void InitSI(void);
s16 InitController(s16 ch, s32 flags);
void InitVibrator(void);
void dmaInit(void);
void FlushController(void);
void HuProfGfxCopy(void);
void HuGfxFrameRetraceSet(u32); // Set unk swap chain state
void HuProfGfxReset(void);
s16 HuProfGfxSampleStart(u8 red, u8 green, u8 blue);
void HuPrcCall(s32 time);
void HuProfGfxSampleEnd(s16);

#define TV_TYPE_NTSC 1
#define TV_TYPE_PAL 0
#define INTR_MESG_BUF_SIZE 256
#define OTHER_MESG_BUF_SIZE 8

// The game thread: set everything up, then run the processes every other retrace.
// No more than 3 frames are left waiting to be drawn. Stops at the reset button.
// PAL consoles hang here.
void HuMainThread() {
    s32 lastRetrace;
    s32 stopLooping;

    OSMesg msg;
    OSMesg intrMesgBuf[INTR_MESG_BUF_SIZE + 4];
    OSMesg otherMesgBuf[OTHER_MESG_BUF_SIZE + 4];
    OSMesg *msgTempVar;

    lastRetrace = 0;
    stopLooping = FALSE;

    if (osTvType == TV_TYPE_NTSC) {
        InitScheduler(2, 1);
    } else if (osTvType != TV_TYPE_NTSC) {
        stopLooping = FALSE;
        InitScheduler(0x1E, 1);
    } else {
        goto spinloop;
    }

    HuMemHeapInitPerm((void *)0x80140000, 0x1A0000);
    HuMemHeapInitTemp((void *)0x80128000, 0x18000);

    omVideoModeCur = 3;

    HuGfxInit(HuFrameBufTbl, 3, 2, (void*)&HuGfxStackTbl, (void*)&HuGfxUcodeTbl);

    if (osTvType == TV_TYPE_PAL) {
        while (TRUE) {}
    }

    HuProfInit(0, 0x20, 0xD2, 0x20, 0xD4);
    InitSI();
    InitController(4, 1);
    InitVibrator();
    ContDataInit();
    dmaInit();

    DataInit((u32)mainfs_ROM_START);

    HuPrcSysInit();

    msgTempVar = &intrMesgBuf[4];
    osCreateMesgQueue(&HuGameThreadMesgQ, msgTempVar, INTR_MESG_BUF_SIZE);
    AddSchedulerClient((void*)&intrMesgBuf, &HuGameThreadMesgQ, 1); //TODO: (void*) cast
    msgTempVar = &otherMesgBuf[4];
    osCreateMesgQueue(&gameThreadMesgQ, msgTempVar, OTHER_MESG_BUF_SIZE);
    AddSchedulerClient((void*)&otherMesgBuf, &gameThreadMesgQ, 2); //TODO: (void*) cast

    FlushController();
    osViSetSpecialFeatures(2);
    HuGfxFrameRetraceSet(2);
    HuPrcCreate(GameBootProc, 1, 0, 0);

    while (!stopLooping) {
        if (osRecvMesg(&gameThreadMesgQ, &msg, OS_MESG_NOBLOCK) != -1) {

            if (nnRetraceCount) // Mysteriously helpful, courtesy permuter.
            {}

            break;
        }

        osRecvMesg(&HuGameThreadMesgQ, &msg, OS_MESG_BLOCK);
        switch ((s32)msg) {
            case 1: {
                s32 prevCount;
                s16 profile;

                if (nnRetraceCount - lastRetrace >= 2) {
                    lastRetrace = nnRetraceCount;
                    if (HuGfxPendingFrameCnt < omVideoModeCur) {
                        HuProfGfxReset();
                        profile = HuProfGfxSampleStart(0xC8, 0, 0);
                        FlushController();
                        ContDataUpdate();
                        prevCount = Hu3DDrawCnt;
                        HuPrcCall(1);
                        if (prevCount != Hu3DDrawCnt) {
                            HuGfxPendingFrameCnt++;
                        }
                        HuProfGfxSampleEnd(profile);
                        HuProfGfxCopy();
                    }
                }
            } break;

            case 777:
                HuGfxPendingFrameCnt--;
                Hu3DModelFrameCnt++;
                break;

            case 2:
                stopLooping = TRUE;
                break;
        }
    }

spinloop:
    while (TRUE) {}
}

// Clear the frame buffers.
void HuFrameBufferClear(s16 count) {
    s16 i = 0;
    for (i = 0; i < count; i++) {
        memset(*(&HuFrameBufTbl[i]), 0, 0x25800); // one 320x240 16 bit buffer
    }
}
