#include "common.h"
#include "process.h"
#include "common_structs.h"
#include "malloc.h"
#include "game/board.h"

typedef struct unkStruct {
/* 0x00 */ s16 unk_00;
/* 0x02 */ s16 unk_02;
/* 0x04 */ s16 unk_04;
} unkStruct;
typedef struct MBDVecView {
/* 0x00 */ f32 x;
/* 0x04 */ char unk_04[4];
/* 0x08 */ f32 z;
} MBDVecView;

typedef struct MBDMissSprPosView {
/* 0x00 */ Vec pos;
/* 0x0C */ char unk_0C[4];
} MBDMissSprPosView;

typedef struct MBDProcessView {
/* 0x00 */ char unk_00[0x18];
/* 0x18 */ HeapNode* heap;
/* 0x1C */ char unk_1C[0x70];
/* 0x8C */ MBDMissSprPosView* userData;
} MBDProcessView;

typedef struct MBDObjPosView {
/* 0x00 */ char unk_00[0x0C];
/* 0x0C */ Vec pos;
} MBDObjPosView;

typedef struct unkStruct05 {
/* 0x00 */ char unk_00[0x24];
/* 0x24 */ s32 unk_24;
} unkStruct05;

typedef struct unkStruct06 {
/* 0x00 */ s32 unk_00;
/* 0x04 */ s32 unk_04;
/* 0x08 */ f32 unk_08;
/* 0x0C */ char unk_0C[4];
} unkStruct06;

extern s16 omovlevtno;
f32 MBDVecAngleGet(void*);
void MBDMapScrollExec(u8);
s32 MBDHelpWinPosCreate(s32, s32, s32);
s32 MBDCameraStopCheck(void);
void MBDHelpWinKill(s32);
extern s32 duel01_HelpWin1;
extern s32 duel01_HelpWin2;
extern s32 duel01_HelpWin3;
extern s32 duel01_HelpWin4;
void MBDMasuInit(void);
void MBDMasuBmpClose(void);
void MBDMasuDataRead(s32, s32);
void MBDMasuDataKill(void);
void MBDMasuLinkFind(s32, s8*, s8*);
void MBDMasuItemClearAll(void);
void MBDMoveMasuSet(s32, s8, s8);
void MBDVecDirGet(s32, s32, MBDVecView*);
MBDProcessView* func_80047EA0_main(void*, s32, s32, s32);
void duel01_MissSprProc(void); //probably takes object as arg
void MBDCameraFocusVecSet(void*);
extern Vec mbdSavedPlayerPos;
Process *MBDPosMoveCreate(void*, s32, void*, f32);
void MBDPlayerPosMoveCreate(void*, s32, void*);
void duel01_CameraMoveProc(void);
void Hu3DModelAttrChange(s16, s32, s32);
void Hu3DModelRemakeStatic(s16);
void Hu3DModelTaskModeSet(s16, u32);
void* MBDModelCreate(s32, s32);
void MBDModelTempAllocFree(Object*);
void MBDModelDispOff(Object*);
void func_80089A20_main(Vec*, s32);
void MBDModelDispOn(Object *);
s16 MBDGetCurrentPlayerIndex(void);
GW_PLAYER* MBDGetPlayerStruct(s32);
void MBDPlayerMotionSet(s32, s32, s32);
void duel01_LandEventExec(s32);