#ifndef MESCHK_H
#define MESCHK_H

// Message check debug screen (overlay meschk).
//
// Shows each named group of game messages in a window, one message at a time.
//   A                next message
//   B                previous message
//   C-up / C-down    previous / next group
//   C-left / C-right five groups back / forward
//   L + R            leave the viewer
//
// Shared functions used (meanings inferred from use):
//   HuWinPortraitCreate  creates a message window
//   HuWinMesSet  prints a message in a window
//   HuWinMesRangeSizeGet  measures the window size needed for a range of messages
//   HuStrRead / HuStrFree  load / free a message

#include "common.h"

typedef struct MesChkEntry {
    /* 0x00 */ u8 *name;
    /* 0x04 */ u32 start;
    /* 0x08 */ u32 end;
} MesChkEntry;

extern MesChkEntry mesChk_EntryTbl[];
extern u16 omdispinfo;
extern s16 D_800A1786_main;
extern u8 D_800CD280_main;
extern u16 D_800D530C_main;
extern u16 mesChk_ExitF;
extern void HmfSprInit(s32);
extern void pfWinClose(s16);

void HuWinAdvanceButtonSet(s16, s32);
void *Hu3DMotionBake(s16, s16);
void Hu3DMotionBakeSet(s16, void *, s16);
void Hu3DMotionBakeKill(void *);
void mesChk_Init(void);
void mesChk_MainProc(void);
void mesChk_ViewMessages(void);
void mesChk_CheckExit(omObjData *obj);
void mesChk_ExitWait(omObjData *obj);
void mesChk_BackModelProc(void);

#endif
