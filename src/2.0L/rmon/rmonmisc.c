#include "common.h"

typedef struct {
    s32 length;
    u8 code;
    u8 type;
    s16 error;
    s32 pad8;
    s32 object;
} KKObjectEvent_;

void __rmonSendReply(void *reply, u32 replyLen, u32 replyType);

int __rmonSetFault(KKObjectEvent_ *request) {
    KKObjectEvent_ reply;

    reply.code = request->code;
    reply.error = 0;
    reply.object = request->object;
    __rmonSendReply(&reply, sizeof(reply), 1);
    return 0;
}

extern OSMesgQueue __rmonMQ;
extern OSMesg rmonMsgs[];
extern OSThread __rmonIOThread;
extern u64 rmonIOStack[];
extern OSMesg rmonPiMsgs[];
extern OSMesgQueue rmonPiMQ;
void __rmonIOhandler(void);

void __rmonInit(void) {
    osCreateMesgQueue(&__rmonMQ, rmonMsgs, 8);
    osSetEventMesg(10, &__rmonMQ, (OSMesg)2);
    osSetEventMesg(11, &__rmonMQ, (OSMesg)4);
    osSetEventMesg(12, &__rmonMQ, (OSMesg)8);
    osSetEventMesg(13, &__rmonMQ, (OSMesg)0);
    osCreateThread(&__rmonIOThread, 0, (void (*)(void *))__rmonIOhandler, NULL, &rmonIOStack[0x800], 255);
    osCreatePiManager(150, &rmonPiMQ, rmonPiMsgs, 8);
    osStartThread(&__rmonIOThread);
}

void __rmonPanic(void) {
    for (;;) {}
}

int __rmonSetComm(KKObjectEvent_ *request) {
    KKObjectEvent_ reply;

    reply.code = request->code;
    reply.object = 0;
    reply.error = 0;
    __rmonSendReply(&reply, sizeof(reply), 1);
    return 0;
}
