#ifndef _ovl_80_FA250
#define _ovl_80_FA250

#include "common.h"
#include "game/board.h"

void MBBackDataInit(u32 arg0);
void MBBackStateInit(void);
void MBBackClose(void);
void MBBackCreate(s32 arg0, s32 arg1);
void MBBackLoad(s32 arg0);
void MBBackKill(void);
void MBBackDecodeFast(void);
void MBBackDecodeSlow(void);
void MBBackDecodeStart(void);
void MBBackDecodeStop(void);
f32 MBBackMdlScaleGet(void);
f32 MBCameraZoomGet(void);
void MBCameraZoomSet(f32 zoom);
Process* MBCameraZoomMotStart(f32 arg0);
Process* MBCameraZoomEaseStart(f32 arg0);
void MBCameraProcKill(void);
void MBCameraNearFarSet(f32 nearZ, f32 farZ);
void MBCameraScrollDivSet(f32 arg0);
f32 MBCameraScrollDivGet(void);
u16 MBCameraPos3DSet(Vec *arg0);
u16 MBCameraPos2DSet(Vec2f* arg0);
void MBCameraPos3DGet(Vec2f* arg0);
void MBCameraPos2DGet(Vec2f *arg0);
void MBCamera3Dto2D(Vec* arg0, f32* arg1);
void MBBackTPLvlSet(u8 arg0);
void MBCameraSpeedSet(f32 arg0);
f32 MBCameraSpeedGet(void);
s32 MBCameraStopCheck(void);
void MBCameraPosWarp(Vec* arg0, s32 arg1);
void MBBoardSprInit(void);
void MBBoardSprKillAll(void);
void MBMasuSprDispOn(void);
void MBMasuSprDispOff(void);
void MBMasuInit(void);
void MBMasuArrowAngleAdd(f32 arg0);
void MBMasuClose(void);
void MBMasuBmpChange(s16 arg0);
void MBMasuStarSet(s32 arg0, s16 arg1);
s32 MBMasuCreate(s32 arg0, s32 arg1);
void MBMasuKill(void);

//file split?
SpaceData *MBMasuGet(s16 arg0);
s16 MBMasuLinkMasuIdGet(u16 linkIdx, u16 spaceIdx);
s16 MBMasuLinkNumGet(u16 arg0);
void MBMasuLinkFind(s16 arg0, s8 *chainOut, s8 *linkOut);
void MBMasuTypeSet(s16 spaceIdx, s32 newSpaceType);
void MBMasuLinkTypeReplace(u16 linkNo, u16 curSpaceType, u8 newSpaceType);
void MBMasuPopStart(s16 arg0);
void MBMasuEventTblAdd(event_table_entry *arg0);
s32 MBMasuEventCall(s16 arg0, s16 arg1);
void MBMasuCurSet(s16 arg0);
s16 MBMasuCurGet(void);
s16 MBMasuKakusiBlockGet(u8 arg0);
void MBMasuBlockTblExtSet(s16 *arg0);
void MBMasuBlockTblSet(s16 *arg0);
void MBMasuTypeListCreate(void);
u8 MBMasuTypeListGet(s32 arg0, s32 arg1);
void MBMasuDispOn(void);
void MBMasuDispOff(void);

#endif //_ovl_80_FA250