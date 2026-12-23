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
extern OSMesg D_800C4ED0_main[];
extern OSThread __rmonIOThread;
extern u64 rmonIOStack[];
extern OSMesg D_800C8EF0_main[];
extern OSMesgQueue D_800C8F10_main;
void __rmonIOhandler(void);

void __rmonInit(void) {
    osCreateMesgQueue(&__rmonMQ, D_800C4ED0_main, 8);
    osSetEventMesg(10, &__rmonMQ, (OSMesg)2);
    osSetEventMesg(11, &__rmonMQ, (OSMesg)4);
    osSetEventMesg(12, &__rmonMQ, (OSMesg)8);
    osSetEventMesg(13, &__rmonMQ, (OSMesg)0);
    osCreateThread(&__rmonIOThread, 0, (void (*)(void *))__rmonIOhandler, NULL, &rmonIOStack[0x800], 255);
    osCreatePiManager(150, &D_800C8F10_main, D_800C8EF0_main, 8);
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
