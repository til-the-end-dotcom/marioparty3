#ifndef _ovl_80_101840
#define _ovl_80_101840

#include "common.h"
#include "game/board.h"

void MBModelJumpWait(Object*);
void MBWinComWaitSet(s32 frames);
s32 MBWinComWaitGet(void);
void MBWinInputWait(s32 winId, s32 playerNo);
void MBWinInputTextWait(s32 winId, s32 playerNo);
void MBWinPairInputWait(s32 winId, s32 playerNo1, s32 playerNo2); //unused
void MBWinPairInputTextWait(s32 winId, s32 playerNo1, s32 playerNo2); //unused
void MBWinAnyInputWait(s32 winId);
void MBWinAnyInputTextWait(s32 winId);
void MBModelJumpSet(Object* object, f32 speed, f32 gravity);
s32 MBModelJumpCheck(Object* object);
u32 MBMotionEndShiftSet(Object *object, s16 motionNo, s16 attr);
void MBMotionShiftSetQuick(Object *object, s16 motionNo, s32 attr); //unused
void MBModelMotionWait(Object *object);
s32 BoardPlayerRankCalc(s32 player);
s32 MBPlayerStealRankGet(s32 playerNo);
s32 MBPlayerScoreGet(s32 playerNo);
s32 MBPlayerResultScoreGet(s32 playerNo); //unused
s32 MBRand(f32 num);
void MBGuideFaceCreate(Object *object, s16 variant, s16 chr, s32 dataNum);
void MBGuideFaceSet(Object* object, s32 dataNum);
s32 func_800EF0D8_shared_board(s32 notCurrentF);
s32 MBPauseMesNumGet(s32 mesNo);
void MBPauseCreate(s32 padNo);

#endif //_ovl_80_101840