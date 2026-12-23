#ifndef _ovl_80_1006F0
#define _ovl_80_1006F0

#include "common.h"
#include "game/board.h"

void MBPlayerPosMasuSet(s16 playerNo, s16 spaceIdx);
void MBVecDirGet(Vec *from, Vec *to, Vec *dir);
void MBPlayerDirPosSet(s16 playerIdx, Vec* pos);
void MBModelDirMasuSet(Object* model, s16 masuNo);
void MBVecForwardSet(Vec* out);
void MBPlayerForwardSet(s16 playerNo);
void MBModelCameraFace(Object* obj);
void MBPlayerMasuSwap(s16 playerNoOne, s16 playerNoTwo);
void MBPlayerMasuColorSet(s16 playerNo, s16 spaceType);
s16 MBTotalStarGet(void);
s16 MBRandCheck100(s8 percent);
s16 MBTurnRemain(void);
s16 MBPadStickTiltCheck(s16 padNo, f32 min);
void func_800ECF9C_shared_board(s16 index);
Process* MBVecTurnCreate(Vec* from, Vec* to, Vec* out, s32 frames);
Process* MBVecSpinCreate(Vec* from, Vec* to, Vec* out, s32 frames);
void MBPlayerTurnMasu(s16 playerNo, s32 frames, s16 masuAbsIndex);
Process *MBPlayerPosMoveCreate(Vec *from, Vec *to, Vec *outVec, s32 interpolationTime);
void MBPlayerPosMoveSet(s16 playerNo, s32 interpolationFrameTotal);
Process* MBPosStepCreate(Vec* from, Vec* to, Vec* out, f32 speed);
void MBMoveMasuSet(s16 playerNo, s16 link, s16 idx);
void MBMoveNextMasuSet(s16 playerNo, s16 link, s16 idx);
void MBMoveBackMasuSet(s16 playerNo, s16 link, s16 idx);
s32 func_800EDA58_shared_board(void);
Process* MBModelFloatCreate(Object* model, f32 speed, f32 range);

#endif //_ovl_80_1006F0