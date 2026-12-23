#ifndef __PAD_H
#define __PAD_H

#include "common.h"
#include "siman.h"
#include "input.h"

#define PAD_NOT_INSERTED 0

typedef struct {
    OSContPad pad;
    s32 unk[4];
} HuPad;

extern s16 HuPadReadCnt;
extern s16 HuPadTakeNo;
extern s16 HuPadReadNo;
extern u8 HuPadConnectedF[];
extern u16 HuPadBtnPrev[];
extern s16 HuPadBtn[];
extern s16 HuPadStkXAccum[];
extern s16 HuPadBtnRep[];
extern s16 HuPadStkYAccum[];
extern s16 gNumOfControllers;
extern s8 HuPadStkY[];
extern HuSiMessage HuPadReadSiMesgTbl[];
extern s16 HuPadAutoReadF;
extern OSMesgQueue HuPadSerialMesgQ;
extern void* HuPadSerialMesgBuf;

extern functionListEntry HuPadAutoReadClient;

extern OSContPad HuPadContData[8];

extern s8 HuPadStkLimitX;
extern s8 HuPadStkLimitY;

extern s8 HuPadRepTimer[];

s32 _InitController(u16* channel);
s16 InitController(s16 ch, s32 arg1);
s32 _ReadController(s32 arg0);
void SetStickValueLimit(s8 arg0, s8 arg1);
s16 UpdateController(void);
void _AutoReadController(void);
void SetAutoReadController(void);
void ResetAutoReadController(void);
s32 CheckControllerRead(s16 padNum);

#endif