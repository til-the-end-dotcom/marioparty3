#ifndef _ovl_80_F9DE0
#define _ovl_80_F9DE0

#include "common.h"
#include "game/board.h"

extern Object *D_801011FC_shared_board;

Object* MBKSuitCreate(void);
void MBKSuitKill(void);
void MBKSuitInit(void);
void MBKSuitClose(void);
void MBKSuitMotionSet(s16 motionNo, s32 attr);
void MBKSuitMotionShiftSet(s16 motionNo, s16 start, s16 blendTime, s32 attr);
void MBKSuitMasuPut(void);
void MBKSuitMotionLoad(s32 motionNo, s32 fileNum);

#endif //_ovl_80_F9DE0
