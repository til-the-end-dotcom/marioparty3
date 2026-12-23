// The graphics thread. Game code queues display lists with HuGfxTaskQueue.
// This thread sends them to the scheduler in order and swaps the frame buffer
// after the list whose flags have bit 0 set (the last one of a frame).

#include "common.h"
#include "graphics.h"

extern swapChainTaskQueue swapChainTask;
extern OSThread swapChainThread;
extern u8 swapChainStack[];

extern graphicsMessage gMesgRingBuffer[0x40];
extern s16 ringBufferIndex;

extern void **frameBufferPool;
extern u16 frameBufferCount;
extern u16 frameBufferSegmentID;

extern u64 *gThreadOutStackSize;
extern u64 *gThreadYieldStack;
extern u64 *gThreadOutStack;
extern u64 *gThread3Stack;

extern Gfx gTaskDataPointers[];

extern s32 HuGfxThreadCnt;
extern void *nextFrameBuffer;
extern void *currFrameBuffer;

extern s32 *gUCodeAddresses;
extern u32 HuGfxMinRetraces; // minimum retraces per frame

extern OSMesgQueue gSwapChainMesgQueue;
extern void *gSwapChainInitMesg;
extern s16 gSwapChainMesgTotal;

extern OSMesgQueue gMesgQueue;
extern void *gMesgQueueInitMesg;

extern u32 nnRetraceCount;         // retrace count
extern OSMesgQueue HuSchedTaskMesgQ; // the scheduler's task queue

/* Initialize Graphics SwapChain */

// Set up the graphics task and queues and start the graphics thread.
void HuGfxInit(void **frameBuffers, s32 bufferCount, s32 segment, u64 **stacks, s32 *ucodeTable) {
    HuGfxFrameBufferSet(frameBuffers, bufferCount, segment);
    HuGfxStackSet(stacks);
    HuGfxUcodeTableSet(ucodeTable);
    HuGfxFrameRetraceSet(0);

    swapChainTask.mesgQueue.mtqueue = (OSThread *)&gMesgQueue;
    swapChainTask.task.t.type = 1;
    swapChainTask.task.t.flags = 2;
    swapChainTask.task.t.ucode_boot = (u64 *)rspbootTextStart;
    swapChainTask.task.t.ucode_boot_size = (u32)rspbootTextEnd - (u32)rspbootTextStart;
    swapChainTask.task.t.ucode_size = 0x1000;
    swapChainTask.task.t.ucode_data_size = 0x800;
    swapChainTask.task.t.dram_stack_size = 0x400;
    swapChainTask.task.t.data_ptr = (u64 *)&gTaskDataPointers;
    swapChainTask.task.t.data_size = 2;
    swapChainTask.task.t.yield_data_size = 0xC00;

    gSwapChainMesgTotal = 0;
    ringBufferIndex = 0;
    HuGfxThreadCnt = 0;
    nextFrameBuffer = 0;
    currFrameBuffer = 0;
    osCreateMesgQueue(&gSwapChainMesgQueue, &gSwapChainInitMesg, 0x40);
    osCreateMesgQueue(&gMesgQueue, &gMesgQueueInitMesg, 8);
    osCreateThread(&swapChainThread, 0x10, &HuGfxThreadProc, NULL, &swapChainStack, 0x64);
    osStartThread(&swapChainThread);
}

// A frame buffer that is neither on screen nor about to be, or NULL.
void *HuGfxFreeFrameBufferGet(void) {
    void *current;
    void *next;
    void *fBuffer;
    s16 i;

    current = osViGetCurrentFramebuffer();
    next = osViGetNextFramebuffer();

    for (i = 0; i < frameBufferCount; i++) {
        fBuffer = frameBufferPool[i];
        if (fBuffer != current) {
            if (fBuffer != next) {
                return fBuffer;
            }
        }
    }
    return NULL;
}

// Graphics thread: wait for enough retraces, run the queued tasks, swap buffers.
// A message on the second queue is the reset button: the thread then stops for good.
void HuGfxThreadProc(void *unused) {
    unkSchedStruct client;
    OSMesgQueue mesgQueue;
    unkGraphicsMessage2 mesgBuf;
    unkSchedStruct resetClient;
    OSMesgQueue resetQueue;
    unkGraphicsMessage2 resetMesgBuf;
    graphicsMessage *recvdMesg;
    void *pAvailableFrameBuffer;
    s32 lastRetrace;
    u32 i;

    swapChainTaskQueue *pSwapChain;
    OSTask *pTask;

    recvdMesg = NULL;
    pSwapChain = &swapChainTask;
    pTask = &swapChainTask.task;
    lastRetrace = 0;

    osCreateMesgQueue(&mesgQueue, (OSMesg *)&mesgBuf, 8);
    AddSchedulerClient(&client, &mesgQueue, 1);
    osCreateMesgQueue(&resetQueue, (OSMesg *)&resetMesgBuf, 8);
    AddSchedulerClient(&resetClient, &resetQueue, 2);

    while (TRUE) {
        do {
        recvmesg:
            osRecvMesg(&mesgQueue, NULL, 1);
            if (osRecvMesg(&resetQueue, NULL, 0) == 0) {
                while (TRUE)
                    ;
            } // reset was pressed: stop here
            if ((nnRetraceCount - lastRetrace) < HuGfxMinRetraces) {
                goto recvmesg;
            }

            lastRetrace = nnRetraceCount;
            HuProfIntReset();
            pAvailableFrameBuffer = HuGfxFreeFrameBufferGet();
        } while (pAvailableFrameBuffer == NULL);

        currFrameBuffer = nextFrameBuffer;
        nextFrameBuffer = pAvailableFrameBuffer;

        /* Need redundant do for regalloc? */
        do {
            do {

                osRecvMesg(&gSwapChainMesgQueue, (OSMesg)&recvdMesg, 1);
                if (osRecvMesg(&resetQueue, NULL, 0) == 0) {
                    while (TRUE)
                        ;
                } else {
                    u32 intMask;
                    Gfx *dl = gTaskDataPointers;
                    gSPSegment(dl++, frameBufferSegmentID, pAvailableFrameBuffer);
                    gSPBranchList(dl++, recvdMesg->unk00);
                    pSwapChain->mesgQueue.fullqueue = (void *)recvdMesg->unk08;
                    pTask->t.dram_stack = gThread3Stack;
                    pTask->t.output_buff = gThreadOutStack;
                    pTask->t.output_buff_size = gThreadOutStackSize;
                    pTask->t.yield_data_ptr = gThreadYieldStack;
                    // offset (data pairs?)
                    pTask->t.ucode = (u64 *)*((recvdMesg->unk04 * 2) + gUCodeAddresses);
                    // offset + 1
                    pTask->t.ucode_data = (u64 *)*(((recvdMesg->unk04 * 2) | 1) + gUCodeAddresses);

                    osSendMesg(&HuSchedTaskMesgQ, (OSMesg)pSwapChain, 1);
                    osRecvMesg(&gMesgQueue, NULL, 1);

                    intMask = osSetIntMask(1);
                    gSwapChainMesgTotal -= 1;
                    osSetIntMask(intMask);

                    if (recvdMesg->unk0C != NULL) {
                        osSendMesg(recvdMesg->unk0C, (OSMesg)recvdMesg->unk10, 1);
                    }
                }

            } while (!(recvdMesg->unk08 & 1));
        } while (FALSE);

        for (i = 1; i < HuGfxMinRetraces; i++) {
            osRecvMesg(&mesgQueue, NULL, 1);
        }

        osViSwapBuffer(pAvailableFrameBuffer);
        if (HuGfxThreadCnt == 0) {
            if (osRecvMesg(&resetQueue, NULL, 0) == 0) {
                while (TRUE)
                    ;
            }
            osViSetYScale(1.0f);
            osViBlack(0);
        }
        HuGfxThreadCnt++;
        func_8004D878_main(); // empty function
    }
}

// Next slot of the message ring.
graphicsMessage *HuGfxMesgNext(void) {
    if (ringBufferIndex >= 0x40) {
        ringBufferIndex = 0;
    }
    return &gMesgRingBuffer[ringBufferIndex++];
}

// Queue a display list. Returns FALSE if 64 are already waiting.
u8 HuGfxTaskQueue(s32 dispList, u16 ucode, s32 flags, OSMesgQueue *doneQueue, s32 doneMsg) {
    graphicsMessage *mesg;
    u32 intMask;

    if (gSwapChainMesgTotal >= 0x40) {
        return FALSE;
    }

    intMask = osSetIntMask(1);
    gSwapChainMesgTotal++;
    osSetIntMask(intMask);
    mesg = HuGfxMesgNext();

    /* Initialize message. */
    mesg->unk00 = dispList;
    mesg->unk04 = ucode;
    mesg->unk08 = flags;
    mesg->unk0C = doneQueue;
    mesg->unk10 = doneMsg;

    osSendMesg(&gSwapChainMesgQueue, mesg, 1);
    return TRUE;
}

// Set the frame buffer list.
void HuGfxFrameBufferSet(void **pool, u16 size, u16 segment) {
    frameBufferPool = pool;
    frameBufferCount = size;
    frameBufferSegmentID = segment;
}

// Change how many frame buffers are used.
void HuGfxFrameBufferCountSet(u16 size) {
    frameBufferCount = size;
}

// Set the stack and output buffers used by graphics tasks.
void HuGfxStackSet(u64 **threadStacks) {
    gThread3Stack = *threadStacks++;
    gThreadOutStack = *threadStacks++;
    gThreadOutStackSize = *threadStacks++;
    gThreadYieldStack = *threadStacks;
}

// Set the table of microcode code and data address pairs.
void HuGfxUcodeTableSet(s32 *ucodeTable) {
    gUCodeAddresses = ucodeTable;
}

// Set how many retraces each frame lasts at least.
void HuGfxFrameRetraceSet(u32 retraces) {
    HuGfxMinRetraces = retraces;
}
