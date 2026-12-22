#ifndef _ovl_80_101840
#define _ovl_80_101840

#include "common.h"
#include "game/board.h"

void MBModelJumpWait(Object*);
void MBWinComWaitSet(s32 arg0);
s32 MBWinComWaitGet(void);
void MBWinInputWait(s32 arg0, s32 arg1);
void MBWinInputTextWait(s32 arg0, s32 arg1);
void MBWinPairInputWait(s32 arg0, s32 arg1, s32 arg2); //unused
void MBWinPairInputTextWait(s32 arg0, s32 arg1, s32 arg2); //unused
void MBWinAnyInputWait(s32 arg0);
void MBWinAnyInputTextWait(s32 arg0);
void MBModelJumpSet(Object* arg0, f32 arg1, f32 arg2);
s32 MBModelJumpCheck(Object* arg0);
u32 MBMotionEndShiftSet(Object* arg0, s16 arg1, s16 arg2);
void MBMotionShiftSetQuick(Object *arg0, s16 arg1, s32 arg2); //unused
void MBModelMotionWait(Object *arg0);
s32 BoardPlayerRankCalc(s32 player);
s32 MBPlayerStealRankGet(s32 arg0);
s32 MBPlayerScoreGet(s32 arg0);
s32 MBPlayerResultScoreGet(s32 arg0); //unused
s32 MBRand(f32 arg0);
void MBGuideFaceCreate(Object *arg0, s16 arg1, s16 arg2, s32 arg3);
void MBGuideFaceSet(Object* arg0, s32 arg1);
s32 func_800EF0D8_shared_board(s32 arg0);
s32 MBPauseMesNumGet(s32 arg0);
void MBPauseCreate(s32 arg0);

#endif //_ovl_80_101840