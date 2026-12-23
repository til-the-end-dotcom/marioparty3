// The thread scheduler: one thread handles the video, SP and DP interrupts, one runs audio tasks
// and one graphics tasks. Clients get a message on each retrace.

#include "common.h"

extern OSMesgQueue nnResetMesgQ;
extern OSMesg nnResetMesgBuf[];
extern s32 nnResetF;

// Create the queue for the reset button event.
void InitSchedulerEvent(void) {
    osCreateMesgQueue(&nnResetMesgQ, nnResetMesgBuf, 8);
    osSetEventMesg(OS_EVENT_PRENMI, &nnResetMesgQ, (OSMesg)0x29D);
}

typedef struct SchedClient {
    /* 0x00 */ struct SchedClient *next;
    /* 0x04 */ OSMesgQueue *mq;
    /* 0x08 */ s32 mask;
} SchedClient;

typedef struct ScTask {
    /* 0x00 */ OSTask list;
    /* 0x40 */ OSMesgQueue *msgQ;
    /* 0x44 */ OSMesg msg;
} ScTask;

extern s32 nnRetraceCount;
extern u32 nnResetRetraceCnt;
extern u32 nnRetraceRate;
extern SchedClient *HuSchedClientList;
extern ScTask *nnAudioTaskCur;
extern ScTask *nnGfxTaskCur;
extern s32 nnGfxDoneMesg;
extern s32 nnGfxBusyF;
extern OSMesgQueue HuSchedSpMesgQ;
extern OSMesg HuSchedSpMesgBuf[];
extern OSMesgQueue nnRdpMesgQ;
extern OSMesg nnRdpMesgBuf[];
extern OSMesgQueue HuSchedTaskMesgQ;
extern OSMesg HuSchedTaskMesgBuf[];
extern OSMesgQueue nnAudioDoneMesgQ;
extern OSMesg nnAudioDoneMesgBuf[];
extern OSMesgQueue nnAudioTaskMesgQ;
extern OSMesg nnAudioTaskMesgBuf[];
extern OSViMode nnViModeTbl[];
extern OSThread nnEventThread;
extern OSThread nnAudioThread;
extern OSThread nnGfxThread;
extern s32 _osPreNMI;
extern u8 nnScAudioStackEnd[];
void EventHandler(void);
void ScExecuteAudio(void);
void ScExecuteGraphics(void);

// Set up the video mode, message queues and the three scheduler threads.
void InitScheduler(u8 mode, u8 retrace) {
    nnRetraceRate = retrace;
    nnResetF = 0;
    nnResetRetraceCnt = 0;
    nnRetraceCount = 0;
    HuSchedClientList = NULL;
    nnAudioTaskCur = NULL;
    nnGfxTaskCur = NULL;
    nnGfxDoneMesg = 0;
    nnGfxBusyF = 0;
    osCreateViManager(OS_PRIORITY_VIMGR);
    osViSetMode(&nnViModeTbl[mode]);
    osViSetYScale(1.0f);
    osViBlack(1);
    osCreateMesgQueue(&HuSchedSpMesgQ, HuSchedSpMesgBuf, 8);
    osCreateMesgQueue(&nnRdpMesgQ, nnRdpMesgBuf, 8);
    osCreateMesgQueue(&HuSchedTaskMesgQ, HuSchedTaskMesgBuf, 8);
    osCreateMesgQueue(&nnAudioDoneMesgQ, nnAudioDoneMesgBuf, 1);
    osCreateMesgQueue(&nnAudioTaskMesgQ, nnAudioTaskMesgBuf, 8);
    osViSetEvent(&nnResetMesgQ, (OSMesg)0x29A, retrace);
    osSetEventMesg(OS_EVENT_SP, &HuSchedSpMesgQ, (OSMesg)0x29B);
    osSetEventMesg(OS_EVENT_DP, &nnRdpMesgQ, (OSMesg)0x29C);
    osCreateThread(&nnEventThread, 0x13, (void (*)(void *))EventHandler, NULL, &nnAudioThread, 0x78);
    osStartThread(&nnEventThread);
    while (_osPreNMI != 0) {
    }
    osCreateThread(&nnAudioThread, 0x12, (void (*)(void *))ScExecuteAudio, NULL, nnScAudioStackEnd, 0x6F);
    osStartThread(&nnAudioThread);
    osCreateThread(&nnGfxThread, 0x11, (void (*)(void *))ScExecuteGraphics, NULL, &nnAudioTaskCur, 0x65);
    osStartThread(&nnGfxThread);
}


// Add a client that wants messages of the types in mask.
void AddSchedulerClient(SchedClient *c, OSMesgQueue *mq, s32 mask) {
    OSIntMask prevMask = osSetIntMask(1);

    c->next = HuSchedClientList;
    c->mq = mq;
    c->mask = mask;
    HuSchedClientList = c;
    osSetIntMask(prevMask);
    if (mask & 2) {
        if (nnResetF) {
            osSendMesg(mq, (OSMesg)2, OS_MESG_NOBLOCK);
        }
    }
}

// Take a client off the list.
void RemoveSchedulerClient(SchedClient *c) {
    SchedClient *client;
    SchedClient *prev;
    s32 mask = osSetIntMask(1);

    client = HuSchedClientList;
    prev = NULL;
    while (client != NULL) {
        if (client == c) {
            if (prev != NULL) {
                prev->next = c->next;
            } else {
                HuSchedClientList = c->next;
            }
            break;
        }
        prev = client;
        client = client->next;
    }
    osSetIntMask(mask);
}

// Send an event to the message queue of every scheduler client that asked for it.
void EventBroadcast(s32 event) {
    SchedClient *client;

    for (client = HuSchedClientList; client != NULL; client = client->next) {
        if (event & client->mask) {
            osSendMesg(client->mq, (OSMesg)event, OS_MESG_NOBLOCK);
        }
    }
}

extern void HuProfRecordAwaitRsp(void);
extern void osAfterPreNMI(void);
extern void PRENMICallbackVibrator();

// Scheduler thread loop for system events: on each retrace tell the clients, and before a reset
// blank the screen and stop rumble.
void EventHandler(void) {
    OSMesg msg;

    while (1) {
        osRecvMesg(&nnResetMesgQ, &msg, OS_MESG_BLOCK);
        switch ((s32)msg) {
            case 0x29A:
                nnRetraceCount++;
                HuProfRecordAwaitRsp();
                EventBroadcast(1);
                if (nnResetF != 0) {
                    nnResetRetraceCnt++;
                    if (nnResetRetraceCnt >= 10 / nnRetraceRate) {
                        osAfterPreNMI();
                    }
                }
                break;
            case 0x29D:
                osViSetYScale(1.0f);
                osViBlack(1);
                EventBroadcast(2);
                PRENMICallbackVibrator();
                nnResetF = 1;
                break;
        }
    }
}


// Thread loop that runs each audio RSP task, yielding a running graphics task and restarting it
// afterwards.
void ScExecuteAudio(void) {
    SchedClient client;
    OSMesgQueue mq;
    OSMesg msgbuf[1];
    ScTask *task = NULL;
    ScTask *gfxTask;
    s32 yieldFlag;

    osCreateMesgQueue(&mq, msgbuf, 1);
    AddSchedulerClient(&client, &mq, 1);
    while (TRUE) {
        osRecvMesg(&mq, NULL, OS_MESG_BLOCK);
        if (osRecvMesg(&nnAudioTaskMesgQ, (OSMesg *)&task, OS_MESG_NOBLOCK) != 0) {
            continue;
        }
        osWritebackDCacheAll();
        yieldFlag = 0;
        gfxTask = nnGfxTaskCur;
        if (gfxTask != NULL && nnGfxDoneMesg == 0) {
            osSpTaskYield();
            yieldFlag = 2;
            osRecvMesg(&HuSchedSpMesgQ, NULL, OS_MESG_BLOCK);
            if (osSpTaskYielded(&gfxTask->list)) {
                yieldFlag = 1;
            }
        }
        nnAudioTaskCur = task;
        osSpTaskLoad(&task->list);
        osSpTaskStartGo(&task->list);
        osRecvMesg(&HuSchedSpMesgQ, NULL, OS_MESG_BLOCK);
        nnAudioTaskCur = NULL;
        if (nnGfxBusyF) {
            osSendMesg(&nnAudioDoneMesgQ, NULL, OS_MESG_BLOCK);
        }
        switch (yieldFlag) {
            case 1:
                osSpTaskLoad(&gfxTask->list);
                osSpTaskStartGo(&gfxTask->list);
                break;
            case 2:
                osSendMesg(&HuSchedSpMesgQ, (OSMesg)0x29B, OS_MESG_BLOCK);
                break;
        }
        osSendMesg(task->msgQ, task->msg, OS_MESG_BLOCK);
    }
}

extern s16 HuProfIntSampleStart(s32, s32, s32);
extern void HuProfIntSampleEnd(s16);
extern void HuProfDraw(void);

// Thread loop that runs each graphics task on the RSP and RDP and sends its message when done.
void ScExecuteGraphics(void) {
    ScTask *task = NULL;
    s32 mask;
    s16 id1;
    s16 id2;

    while (TRUE) {
        osRecvMesg(&HuSchedTaskMesgQ, (OSMesg *)&task, OS_MESG_BLOCK);
        osWritebackDCacheAll();
        mask = osSetIntMask(OS_IM_NONE);
        if (nnAudioTaskCur != NULL) {
            nnGfxBusyF = 1;
            osSetIntMask(mask);
            osRecvMesg(&nnAudioDoneMesgQ, NULL, OS_MESG_BLOCK);
            mask = osSetIntMask(OS_IM_NONE);
            nnGfxBusyF = 0;
        }
        nnGfxTaskCur = task;
        osSpTaskLoad(&task->list);
        osSpTaskStartGo(&task->list);
        osSetIntMask(mask);
        id1 = HuProfIntSampleStart(0, 0, 0xFF);
        id2 = HuProfIntSampleStart(0, 0xFF, 0);
        osRecvMesg(&HuSchedSpMesgQ, (OSMesg *)&nnGfxDoneMesg, OS_MESG_BLOCK);
        HuProfIntSampleEnd(id1);
        mask = osSetIntMask(OS_IM_NONE);
        nnGfxTaskCur = NULL;
        nnGfxDoneMesg = 0;
        osSetIntMask(mask);
        osRecvMesg(&nnRdpMesgQ, NULL, OS_MESG_BLOCK);
        HuProfIntSampleEnd(id2);
        osSendMesg(task->msgQ, task->msg, OS_MESG_BLOCK);
        if ((s32)task->msg & 1) {
            HuProfDraw();
        }
    }
}
