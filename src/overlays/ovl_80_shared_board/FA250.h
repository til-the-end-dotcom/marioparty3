#ifndef _ovl_80_FA250
#define _ovl_80_FA250

#include "common.h"
#include "game/board.h"

void MBBackDataInit(u32 romAddr);
void MBBackStateInit(void);
void MBBackClose(void);
void MBBackCreate(s32 backNo, s32 cameraF);
void MBBackLoad(s32 backNo);
void MBBackKill(void);
void MBBackDecodeFast(void);
void MBBackDecodeSlow(void);
void MBBackDecodeStart(void);
void MBBackDecodeStop(void);
f32 MBBackMdlScaleGet(void);
f32 MBCameraZoomGet(void);
void MBCameraZoomSet(f32 zoom);
Process* MBCameraZoomMotStart(f32 zoom);
Process* MBCameraZoomEaseStart(f32 zoom);
void MBCameraProcKill(void);
void MBCameraNearFarSet(f32 nearZ, f32 farZ);
void MBCameraScrollDivSet(f32 div);
f32 MBCameraScrollDivGet(void);
u16 MBCameraPos3DSet(Vec *pos);
u16 MBCameraPos2DSet(Vec2f* pos);
void MBCameraPos3DGet(Vec2f* pos);
void MBCameraPos2DGet(Vec2f *pos);
void MBCamera3Dto2D(Vec* pos, f32* screenPos);
void MBBackTPLvlSet(u8 tpLvl);
void MBCameraSpeedSet(f32 speed);
f32 MBCameraSpeedGet(void);
s32 MBCameraStopCheck(void);
void MBCameraPosWarp(Vec* pos, s32 priF);
void MBBoardSprInit(void);
void MBBoardSprKillAll(void);
void MBMasuSprDispOn(void);
void MBMasuSprDispOff(void);
void MBMasuInit(void);
void MBMasuArrowAngleAdd(f32 angle);
void MBMasuClose(void);
void MBMasuBmpChange(s16 modeNo);
void MBMasuStarSet(s32 starNo, s16 spaceIdx);
s32 MBMasuCreate(s32 dirId, s32 fileId);
void MBMasuKill(void);

//file split?
SpaceData *MBMasuGet(s16 spaceIdx);
s16 MBMasuLinkMasuIdGet(u16 linkIdx, u16 spaceIdx);
s16 MBMasuLinkNumGet(u16 linkIdx);
void MBMasuLinkFind(s16 spaceIdx, s8 *chainOut, s8 *linkOut);
void MBMasuTypeSet(s16 spaceIdx, s32 newSpaceType);
void MBMasuLinkTypeReplace(u16 linkNo, u16 curSpaceType, u8 newSpaceType);
void MBMasuPopStart(s16 spaceIdx);
void MBMasuEventTblAdd(event_table_entry *tbl);
s32 MBMasuEventCall(s16 spaceIdx, s16 type);
void MBMasuCurSet(s16 spaceIdx);
s16 MBMasuCurGet(void);
s16 MBMasuKakusiBlockGet(u8 blockType);
void MBMasuBlockTblExtSet(s16 *tbl);
void MBMasuBlockTblSet(s16 *tbl);
void MBMasuTypeListCreate(void);
u8 MBMasuTypeListGet(s32 type, s32 idx);
void MBMasuDispOn(void);
void MBMasuDispOff(void);

#endif //_ovl_80_FA250