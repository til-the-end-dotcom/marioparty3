// The audio manager: the audio thread, its RSP tasks and the ROM sample cache.
// Each retrace it builds one command list, sends it to the scheduler and plays
// the buffer finished the time before.
// Sample data is read from ROM into a list of buffers, which are reused once
// they have not been used for bufferLifetime frames.

#include "common.h"
#include "graphics.h"

typedef struct MP3DmaNode {
    ALLink link;
    u32 romAddress;
    u32 lastUsedFrame;
    u32 ramAddress;
} MP3DmaNode;

typedef struct MP3SchedulerMessages {
    OSMesgQueue queue;
    OSMesg messages[8];
} MP3SchedulerMessages;

typedef struct MP3AudioTask {
    OSTask task;
    OSMesgQueue *completionQueue;
    OSMesg completionMessage;
} MP3AudioTask;

typedef struct MP3AudioInitConfig {
    u8 padding00[0x1C];
    u32 outputFrequency;
    s32 maxVoices;
    s32 maxUpdates;
    u32 padding28;
    s32 *fxParams;
    s32 numAiBuffers;
    s32 numDmaBuffers;
    s32 dmaBufferSize;
    s32 bufferLifetime;
    s32 frequencyFactor;
    s32 frequencyDivisor;
    u32 extraSamples;
    u8 padding4C[0x1C];
    void *piHandle;
} MP3AudioInitConfig;

typedef struct MP3AudioCommandEntry {
    void *outBuffer;
    s16 samples;
    u8 padding06[2];
    MP3AudioTask task;
    s16 pendingCount;
    u8 padding52[2];
    struct MP3AudioCommandEntry *self;
} MP3AudioCommandEntry;

typedef struct MP3DmaHeads08320 {
    MP3DmaNode *active;
    MP3DmaNode *free;
} MP3DmaHeads08320;

extern OSIoMesg mp3DmaIoMesgBuf[];

extern MP3DmaNode *mp3DmaState;
/* the active/free list heads viewed as one struct; defined at the address of mp3DmaState in undefined_syms.txt */
extern MP3DmaHeads08320 MP3_dmaHeads08320;
extern MP3DmaNode *mp3DmaFreeHead;
extern u32 HuAudDmaFrameCnt;
extern u32 mp3DmaMesgNum;
extern u32 mp3DmaLifetime;
extern OSMesgQueue mp3DmaMesgQ;
extern OSMesg mp3DmaMesgBuf[];
extern MP3SchedulerMessages mp3ThreadMesgQ;
extern HuSchedClient mp3SchedClient;
extern void *mp3SchedTaskMesgQ;
extern u8 nnAudioTaskMesgQ[];
extern u8 mp3MesgQBuf[];
extern s32 mp3CmdListNo;
extern u64 n_aspMain_code[];
extern u64 n_aspMain_data[];
extern ALGlobals mp3AlGlobals;
extern u32 HuAudFrameSampleMin;
extern u32 mp3FrameSampleMax;
extern u32 HuAudFrameSampleNum;
extern u32 mp3ExtraSamples;
extern u32 mp3ShortFrameOkF;
extern void *mp3PiHandle;
extern void *mp3CmdListBuf[2];
extern MP3AudioCommandEntry *HuAudFrameCmdTbl[3];
extern u32 HuAudDmaBufSize;
extern OSThread mp3Thread;
void n_alClose(ALGlobals *);

void *HuSndAlloc(s32 size);
void n_alInit(ALGlobals *globals, ALSynConfig *config);

void *HuAudDmaNew(void **state);
void RemoveSchedulerClient(HuSchedClient *client);

// Set up the synthesizer, the sample buffers and the audio frames.
// Returns 0 on success, or the number of the allocation step that failed.
s32 HuAudMgrInit(MP3AudioInitConfig *config, ALHeap *heap) {
    ALSynConfig synthConfig;
    MP3DmaNode *dmaNodes;
    MP3AudioCommandEntry *audioEntry;
    f32 sampleCount;
    s32 i;

    synthConfig.outputRate = osAiSetFrequency(config->outputFrequency);
    mp3ExtraSamples = config->extraSamples;

    sampleCount = (f32)config->frequencyFactor * (f32)synthConfig.outputRate /
                  (f32)config->frequencyDivisor;

    HuAudFrameSampleNum = (s32)sampleCount;
    if ((f32)HuAudFrameSampleNum < sampleCount) {
        HuAudFrameSampleNum++;
    }

    HuAudFrameSampleNum = ((HuAudFrameSampleNum / 184) + 1) * 184;
    HuAudFrameSampleMin = HuAudFrameSampleNum - 184;
    mp3FrameSampleMax = HuAudFrameSampleNum;
    mp3ShortFrameOkF = 1;

    if (config->fxParams != NULL) {
        synthConfig.fxType = AL_FX_CUSTOM;
        synthConfig.params = config->fxParams;
    } else {
        synthConfig.fxType = AL_FX_NONE;
        synthConfig.params = NULL;
    }

    synthConfig.maxVVoices = synthConfig.maxPVoices = config->maxVoices;
    synthConfig.maxUpdates = config->maxUpdates;
    synthConfig.dmaproc = (void *)HuAudDmaNew;
    synthConfig.heap = heap;
    synthConfig.maxFXbusses = 0;
    n_alInit(&mp3AlGlobals, &synthConfig);

    mp3CmdListNo = 0;
    mp3DmaMesgNum = 0;
    HuAudDmaFrameCnt = 0;
    HuAudDmaBufSize = config->dmaBufferSize;
    mp3DmaLifetime = config->bufferLifetime;

    dmaNodes = HuSndAlloc(
        config->numDmaBuffers * sizeof(MP3DmaNode));
    if (dmaNodes == NULL) {
        return 1;
    }

    dmaNodes[config->numDmaBuffers - 1].link.next = NULL;
    dmaNodes[0].link.next = NULL;
    dmaNodes[0].link.prev = NULL;

    for (i = 0; i < config->numDmaBuffers - 1; i++) {
        alLink(&dmaNodes[i + 1].link, &dmaNodes[i].link);

        dmaNodes[i].ramAddress =
            (u32)HuSndAlloc(HuAudDmaBufSize);

        if (dmaNodes[i].ramAddress == 0) {
            return 1;
        }
    }

    dmaNodes[i].ramAddress =
        (u32)HuSndAlloc(HuAudDmaBufSize);

    if (dmaNodes[i].ramAddress == 0) {
        return 1;
    }

    MP3_dmaHeads08320.active = NULL;
    MP3_dmaHeads08320.free = dmaNodes;
    mp3PiHandle = config->piHandle;

    for (i = 0; i < 2; i++) {
        mp3CmdListBuf[i] =
            HuSndAlloc(config->numAiBuffers * 8);

        if (mp3CmdListBuf[i] == NULL) {
            return 2;
        }
    }

    for (i = 0; i < 3; i++) {
        HuAudFrameCmdTbl[i] = HuSndAlloc(
            sizeof(MP3AudioCommandEntry));

        if (HuAudFrameCmdTbl[i] == NULL) {
            return 3;
        }

        HuAudFrameCmdTbl[i]->pendingCount = 0;
        HuAudFrameCmdTbl[i]->self = HuAudFrameCmdTbl[i];

        HuAudFrameCmdTbl[i]->outBuffer =
            HuSndAlloc(mp3FrameSampleMax * 4);

        if (HuAudFrameCmdTbl[i]->outBuffer == NULL) {
            return 4;
        }
    }

    return 0;
}

void HuAudThreadProc(void *arg);

// Create the queues and start the audio thread.
void HuAudMgrStart(HuAudSettings *config) {
    osCreateMesgQueue((OSMesgQueue *)mp3MesgQBuf, (OSMesg *)(mp3MesgQBuf + 0x18), 8);
    osCreateMesgQueue(&mp3DmaMesgQ, mp3DmaMesgBuf, 0x20);
    HuAudSchedClientSet((void *)config->unk64, 0);
    osCreateThread(&mp3Thread, config->unk60, HuAudThreadProc, NULL, &mp3SchedTaskMesgQ, config->unk5C);
    osStartThread(&mp3Thread);
}

// Stop the audio thread and unregister it.
void HuAudMgrStop(HuAudSettings *config) {
    osDestroyThread(&mp3Thread);
    n_alClose(&mp3AlGlobals);
    HuAudSchedClientSet((void *)config->unk64, 1);
}

s32 HuAudFrameBuild(MP3AudioCommandEntry *entry, MP3AudioCommandEntry *prev);
void HuSndMusUpdate(void);
void HuSndMusPlayersKill(void);
void HuSndSeUpdate(void);
void HuSndSeVoicesStop(void);

typedef struct MP3AudioFrameMsg {
    s32 unk0;
    MP3AudioCommandEntry *frame;
} MP3AudioFrameMsg;

// Audio thread. Message 1 is a retrace, 2 the reset button, 10 quit.
void HuAudThreadProc(void *arg) {
    OSMesg msg;
    MP3AudioFrameMsg *frameMsg;
    s32 done = 0;
    MP3AudioCommandEntry *frame = NULL;

    while (!done) {
        osRecvMesg(&mp3ThreadMesgQ.queue, &msg, OS_MESG_BLOCK);
        switch ((u32)msg) {
            case 1:
                if (HuAudFrameBuild(HuAudFrameCmdTbl[HuAudDmaFrameCnt % 3], frame)) {
                    osRecvMesg((OSMesgQueue *)((u8 *)HuAudFrameCmdTbl + 0x1F8), (OSMesg *)&frameMsg, OS_MESG_BLOCK);
                    HuAudFrameDone(frameMsg->frame);
                    frame = frameMsg->frame;
                    HuSndMusUpdate();
                    HuSndSeUpdate();
                }
                break;
            case 2:
                HuSndMusPlayersKill();
                done = 1;
                HuSndSeVoicesStop();
                break;
            case 10:
                done = 1;
                break;
        }
    }
    n_alClose(&mp3AlGlobals);
}

extern u16 HuAudFrameSampleMinLo;
extern u16 HuAudFrameSampleNumLo;
void HuAudDmaClean(void);
void HuAudTaskBuild(MP3AudioTask *audioTask, OSMesg message, u32 commandEnd);
Acmd *n_alAudioFrame(Acmd *cmdList, s32 *cmdLen, s16 *outBuf, s32 outLen);

// Build and send one audio frame and queue the previous one for playback.
// A slightly shorter frame is made when the audio output is running ahead.
s32 HuAudFrameBuild(MP3AudioCommandEntry *entry, MP3AudioCommandEntry *prev) {
    s32 cmdLen;
    s32 remaining;
    s16 *outBuf;
    Acmd *cmdEnd;

    remaining = osAiGetLength() >> 2;
    HuAudDmaClean();
    outBuf = (s16 *)osVirtualToPhysical(entry->outBuffer);
    if (prev != NULL) {
        osAiSetNextBuffer(prev->outBuffer, prev->samples << 2);
    }
    if ((s32)mp3ExtraSamples + 0xB8 < remaining && mp3ShortFrameOkF != 0) {
        entry->samples = HuAudFrameSampleMinLo;
        mp3ShortFrameOkF = 0;
    } else {
        entry->samples = HuAudFrameSampleNumLo;
        mp3ShortFrameOkF = 1;
    }
    cmdEnd = n_alAudioFrame(mp3CmdListBuf[mp3CmdListNo], &cmdLen, outBuf, entry->samples);
    if (cmdLen == 0) {
        return 0;
    }
    HuAudTaskBuild(&entry->task, &entry->pendingCount, (u32)cmdEnd);
    osSendMesg(mp3SchedTaskMesgQ, &entry->task, OS_MESG_BLOCK);
    mp3CmdListNo ^= 1;
    return 1;
}

// Called when a frame is done. Does nothing.
void HuAudFrameDone(MP3AudioCommandEntry *frame) {
}

// Sample read callback: the address of the data in RAM, loading it from ROM if needed.
s32 HuAudDmaCallback(s32 addr, s32 len, void *state) {
    void *foundBuffer;
    s32 delta, addrEnd, buffEnd;
    MP3DmaNode *dmaPtr, *lastDmaPtr;
    OSIoMesg *mesg;

    lastDmaPtr = NULL;
    dmaPtr = MP3_dmaHeads08320.active;
    addrEnd = addr + len;

    while (dmaPtr != NULL) {
        buffEnd = dmaPtr->romAddress + HuAudDmaBufSize;
        if (dmaPtr->romAddress > addr) {
            break;
        } else if (addrEnd <= buffEnd) {
            dmaPtr->lastUsedFrame = HuAudDmaFrameCnt;
            foundBuffer = (u8 *)dmaPtr->ramAddress + addr - dmaPtr->romAddress;
            return osVirtualToPhysical(foundBuffer);
        }
        lastDmaPtr = dmaPtr;
        dmaPtr = (MP3DmaNode *)dmaPtr->link.next;
    }

    dmaPtr = MP3_dmaHeads08320.free;
    if (dmaPtr == NULL) {
        return osVirtualToPhysical(MP3_dmaHeads08320.active);
    }

    MP3_dmaHeads08320.free = (MP3DmaNode *)dmaPtr->link.next;
    alUnlink(&dmaPtr->link);

    if (lastDmaPtr != NULL) {
        alLink(&dmaPtr->link, &lastDmaPtr->link);
    } else if (MP3_dmaHeads08320.active != NULL) {
        lastDmaPtr = MP3_dmaHeads08320.active;
        MP3_dmaHeads08320.active = dmaPtr;
        dmaPtr->link.next = &lastDmaPtr->link;
        dmaPtr->link.prev = NULL;
        lastDmaPtr->link.prev = &dmaPtr->link;
    } else {
        MP3_dmaHeads08320.active = dmaPtr;
        dmaPtr->link.next = NULL;
        dmaPtr->link.prev = NULL;
    }

    foundBuffer = (void *)dmaPtr->ramAddress;
    delta = addr & 1;
    addr -= delta;
    dmaPtr->romAddress = addr;
    dmaPtr->lastUsedFrame = HuAudDmaFrameCnt;

    mesg = &mp3DmaIoMesgBuf[mp3DmaMesgNum++];
    mesg->hdr.pri = OS_MESG_PRI_NORMAL;
    mesg->hdr.retQueue = &mp3DmaMesgQ;
    mesg->dramAddr = foundBuffer;
    mesg->devAddr = addr;
    mesg->size = HuAudDmaBufSize;
    osEPiStartDma((OSPiHandle *)mp3PiHandle, mesg, OS_READ);

    return osVirtualToPhysical(foundBuffer) + delta;
}

// Gives the synthesizer the sample read callback and its state.
void *HuAudDmaNew(void **state) {
    *state = &mp3DmaState;
    return (void *)HuAudDmaCallback;
}

// Clear finished ROM reads and free sample buffers that have gone unused.
void HuAudDmaClean(void) {
    s32 i;
    OSMesg message;
    MP3DmaNode *node;
    MP3DmaNode *next;
    MP3DmaNode **head;

    for (i = 0; (u32)i < mp3DmaMesgNum; i++) {
        osRecvMesg(&mp3DmaMesgQ, &message, OS_MESG_NOBLOCK);
    }

    node = mp3DmaState;
    if (node != NULL) {
        head = &mp3DmaState;
        do {

            next = (MP3DmaNode *)node->link.next;

            if ((u32)(node->lastUsedFrame + mp3DmaLifetime) < HuAudDmaFrameCnt) {

                if (*head == node) {
                    *head = next;
                }

                alUnlink(&node->link);

                if (mp3DmaFreeHead != NULL) {
                    alLink(&node->link, &mp3DmaFreeHead->link);
                } else {
                    mp3DmaFreeHead = node;
                    node->link.next = NULL;
                    node->link.prev = NULL;
                }
            }

            node = next;
        } while (node != NULL);
    }

    mp3DmaMesgNum = 0;
    HuAudDmaFrameCnt++;
}

// Register the audio thread with the scheduler (retrace and reset), or remove it.
void HuAudSchedClientSet(void *unused, s32 removeClient) {
    if (removeClient != 0) {
        RemoveSchedulerClient(&mp3SchedClient);
    } else {
        osCreateMesgQueue(&mp3ThreadMesgQ.queue, mp3ThreadMesgQ.messages, 8);
        mp3SchedTaskMesgQ = nnAudioTaskMesgQ;
        AddSchedulerClient(&mp3SchedClient, &mp3ThreadMesgQ.queue, 3);
    }
}

// Fill in the RSP task for a finished command list.
void HuAudTaskBuild(
    MP3AudioTask *audioTask,
    OSMesg message,
    u32 commandEnd) {
    u32 *commandStarts;
    u32 *currentStart;
    u32 index;

    audioTask->completionQueue =
        (OSMesgQueue *)mp3MesgQBuf;

    audioTask->completionMessage = message;

    index = mp3CmdListNo;
    commandStarts = (u32 *)(mp3MesgQBuf - 0x200);
    currentStart = &commandStarts[index];

    audioTask->task.t.data_ptr = (u64 *)*currentStart;

    audioTask->task.t.data_size =
        ((s32)(commandEnd - *currentStart) >> 3) << 3;

    audioTask->task.t.type = 2;

    audioTask->task.t.ucode_boot =
        (u64 *)rspbootTextStart;

    audioTask->task.t.ucode_boot_size =
        (u32)gspF3DEX2_fifoTextStart -
        (u32)rspbootTextStart;

    audioTask->task.t.flags = 0;
    audioTask->task.t.ucode = n_aspMain_code;
    audioTask->task.t.ucode_data = n_aspMain_data;
    audioTask->task.t.ucode_data_size = 0x800;

    audioTask->task.t.dram_stack = NULL;
    audioTask->task.t.dram_stack_size = 0;
    audioTask->task.t.output_buff = NULL;
    audioTask->task.t.output_buff_size = NULL;
    audioTask->task.t.yield_data_ptr = NULL;
    audioTask->task.t.yield_data_size = 0;
}
