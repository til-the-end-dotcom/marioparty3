#include "common.h"
#include "process.h"
#include "siman.h"

// The serial interface manager: one thread that owns the SI bus (controllers,
// rumble, controller pak). Other threads send it functions to run.
// Clients are functions it calls on its own: type 0 every retrace, type 1 when
// the reset button is pressed.

// Create the SI queues and start the SI thread.
// TODO: find the SI thread stack size.
void InitSI(void) {
    D_800BD7B0_main = NULL;
    D_800BD7B4_main = NULL;
    osCreateMesgQueue(&D_800CE1A0_main, &D_800BCD00_main, 32);
    osSetEventMesg(OS_EVENT_SI, &D_800CE1A0_main, (OSMesg)32);
    osCreateMesgQueue(&D_800D1220_main, &D_800BCD80_main, 32);
    osCreateThread(&D_800BCE00_main, 0x14, SIProc, NULL, &D_800BD7B0_main, HOS_PRIORITY_SIMGR);
    osStartThread(&D_800BCE00_main);
}

// The head of the client list for an entry's type.
functionListEntry **GetSIClientListTable(functionListEntry *entry) {
    switch (entry->type) {
        case 0:
            return &D_800BD7B0_main;
        case 1:
            return &D_800BD7B4_main;
        default:
            return NULL;
    }
}

// Append a client to its list. Runs on the SI thread.
s32 _AddSIClient(functionListEntry *node) {
    functionListEntry *last;
    functionListEntry *next;

    // Add node as youngest next of a linked list
    last = (functionListEntry *)GetSIClientListTable(node);
    next = last->child;
    if (next != NULL) {
        last = next;
        if (last->child != NULL) {
            do {
                last = last->child;
            } while (last->child != NULL);
        }
    }
    last->child = node;
    node->child = NULL;
    return 0;
}

// Register a function to be called by the SI thread, and wait until it is added.
void AddSIClient(functionListEntry *entry, s16 type, void *func) {
    OSMesg msgBuffer;
    OSMesgQueue mq;
    unkMesg msgOut;

    msgOut.func = (HuSiFunc)&_AddSIClient;
    msgOut.arg = entry;
    msgOut.recvQueue = &mq;
    entry->func = func;
    entry->type = type;

    osCreateMesgQueue(&mq, &msgBuffer, OS_MESG_BLOCK);
    osSendMesg(&D_800D1220_main, &msgOut, OS_MESG_BLOCK);
    osRecvMesg(&mq, NULL, 1);
}

// Take a client out of its list. Runs on the SI thread.
s32 _RemoveSIClient(functionListEntry *entry) {
    functionListEntry *cur;
    functionListEntry *prev;
    functionListEntry **root;

    root = GetSIClientListTable(entry);
    cur = *root;
    prev = NULL;
    // Search until the end of the list
    while (cur != NULL) {
        // Check if the node is the one we're looking for
        if (cur == entry) {
            // If this wasn't at the start of the list (previous node is nonnull), remove it from the list
            if (prev != NULL) {
                prev->child = entry->child;
            } else {
                // Otherwise set the root of the list to the next node
                *root = entry->child;
            }
            return 0;
        }
        prev = cur;
        cur = cur->child;
    }
    return 0;
}

// Unregister a client and wait until it is removed.
void RemoveSIClient(void *entry) {
    OSMesg msgBuffer;
    OSMesgQueue mq;
    unkMesg msgOut;

    msgOut.func = (HuSiFunc)&_RemoveSIClient;
    msgOut.arg = entry;
    msgOut.recvQueue = &mq;

    osCreateMesgQueue(&mq, &msgBuffer, 1);
    osSendMesg(&D_800D1220_main, &msgOut, OS_MESG_BLOCK);
    osRecvMesg(&mq, NULL, OS_MESG_BLOCK);
}

// Call every client of one type.
void CallSIClient(s16 type) {
    functionListEntry *funcList;

    funcList = NULL;
    switch (type) {
        case 0:
            funcList = D_800BD7B0_main;
            break;
        case 1:
            funcList = D_800BD7B4_main;
            break;
    }
    if (funcList != NULL) {
        do {
            funcList->func();
            funcList = funcList->child;
        } while (funcList != 0);
    }
}

/* Wait for message to do all functions in a global function list
 * or to run custom functions?
 */
// SI thread. Message 1 is a retrace, 2 the reset button, anything else a request.
void SIProc(void *arg0) {
    unkMesgWrapper client;

    AddSchedulerClient(&client, &D_800D1220_main, 3);

    while (TRUE) {
        osRecvMesg(&D_800D1220_main, (OSMesg *)&client.unkMsg, OS_MESG_BLOCK);
        switch ((s32)client.unkMsg) {
            case 1:
                CallSIClient((s16)0);
                break;
            case 2:
                CallSIClient((s16)1);
                break;
            default: {
                unkMesg *recvdMsg;
                recvdMsg = client.unkMsg;
                recvdMsg->ret = recvdMsg->func(recvdMsg->arg);
                if (recvdMsg->recvQueue != NULL) {
                    osSendMesg(recvdMsg->recvQueue, NULL, OS_MESG_BLOCK);
                }
            }
        }
    }
}

// Run a function on the SI thread and return its result.
// type 0: do not wait, returns 0. 1: block until done. 2: sleep the process until done.
s32 RequestSIFunction(unkMesg *siMessg, void *func, void *arg, s32 type) {
    OSMesgQueue msgQueue;
    OSMesg tmpMsg;

    siMessg->func = func;
    siMessg->arg = arg;
    siMessg->recvQueue = &msgQueue;
    osCreateMesgQueue(&msgQueue, &tmpMsg, 1);
    osSendMesg(&D_800D1220_main, siMessg, OS_MESG_BLOCK);
    switch (type) {
        case 0:
            siMessg->ret = 0;
            break;
        case 1:
            osRecvMesg(&msgQueue, NULL, OS_MESG_BLOCK);
            break;
        case 2:
            while (osRecvMesg(&msgQueue, NULL, OS_MESG_NOBLOCK)) {
                HuPrcVSleep();
            }
            break;
    }
    return siMessg->ret;
}
