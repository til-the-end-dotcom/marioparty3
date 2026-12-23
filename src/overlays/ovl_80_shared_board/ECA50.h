#ifndef _ovl_80_ECA50
#define _ovl_80_ECA50

#include "common.h"
#include "game/board.h"

s16 MBMotionFileCreate(s32 dataNum);
void MBMotionKill(s16 motion);
void MBModelInit(void);
void MBModelClose(void);
Object* MBModelCreate(u8 modelNo, u32* motionList);
Object *MBModelFileCreate(s32 dataNum, s32 shadowDataNum, f32 scale, f32 shadowScale, u32 *motionList);
void MBModelShadowHeightSet(f32 height);
void MBModelTempAllocFree(Object* object);
Object *MBModelLinkCreate(Object *src);
void MBModelDispFlagOn(Object* object);
void MBModelAttrSetDispOn(Object* object);
void MBModelDispOn(Object* object);
void MBModelAttrSetDispOff(Object* object);
void MBModelDispOff(Object* object);
void MBModelKill(Object* object);
s32 MBModelCheck(Object* object);
void MBMotionSet(Object *object, s16 motionNo, u16 attr);
void MBMotionShiftSet(Object* object, s16 motionNo, s32 start, s32 blendTime, u16 attr);
u16 MBMotionCheck(Object* object);
u16 MBMotionStartCheck(Object* object);
void MBPlayerMotionLoad(s32 playerNo, s32 motionNo, s32 fileNum);

#endif //_ovl_80_ECA50