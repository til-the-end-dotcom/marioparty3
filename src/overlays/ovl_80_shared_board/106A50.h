#ifndef _ovl_80_106A50
#define _ovl_80_106A50

#include "common.h"
#include "game/board.h"

extern s32 D_8010197C_shared_board[];
extern s16 mbItemCursorGrpId;

void MBStatusInit(void); //start MBStatusMain process
void MBStatusClose(void);
void MBStatusColorSet(u32 playerNo, s32 turnStatus);
s32 MBStatusColorGet(s32 playerNo);
void MBStatusRankSet(s32 playerNo, s32 rank);
void MBStatusPosSet(s32 playerIndex, s16 x, s16 y);
void MBStatusDispSideSet(s32 playerNo, s32 layout);
void MBStatusSideSet(s32 playerNo, s32 posNo);
s32 MBStatusDispMoveSet(s32 mode);
s32 MBStatusItemDispGet(s32 playerNo);
s32 MBStatusMoveCheck(void);
s32 MBStatusMgTypeGet(void);
void MBVsSprCreate(void);
void MBVsSprCreateY(f32 x, f32 y);
void MBVsSprKill(void);
void MBCoinTakeCreateSound(s32 playerIndex, s32 coinAmount, s32 soundF);
void MBCoinTakeCreate(s32 playerNo, s32 coinAmount);
s32 MBCoinTakeCheck(s32 playerNo);
s32 MBStatusHideCheck(void);
void MBStatusHideAll(void);
void MBStatusShowAll(void);
void MBStatusDuelRivalSet(s32 playerNo);
void MBStatusItemIconSprReinit(s32 playerNo);
void MBStatusItemSprKill(s32 playerIndex);
void MBStatusItemDispSet(s32 playerNo, s32 dispF);
void MBStatusItemDispSetAll(s32 dispF);
void MBStatusSprPosGet(s16 sprGrp, s16 memberNo, f32 *x, f32 *y);
void MBStatusItemOfsApply(s32 playerNo, s32 itemNo, f32 ofsX, f32 ofsY);
void MBStatusItemSprPosGet(s32 playerNo, s32 itemNo, f32 *x, f32 *y);
void MBStatusItemPosSet(s32 playerNo, s32 itemNo, s16 x, s16 y);
void MBStatusItemTPLvlSet(s32 playerNo, s32 itemNo, s16 tpLvl);
void MBStatusItemRotSet(s32 playerNo, s32 itemNo, f32 angle);
void MBStatusItemScaleSet(s32 playerNo, s32 itemNo, f32 xScale, f32 yScale);
void MBStatusItemPriSet(s32 playerNo, s32 itemNo, u16 priority);
void MBStatusItemAttrSet(s32 playerNo, s32 itemNo, u16 attr);
void MBStatusItemAttrReset(s32 playerNo, s32 itemNo, u16 attr);
void func_800F6A88_shared_board(s16 sprGrp, u16 value);
void MBStatusSprBmpClear(s16 sprGrp, s16 memberNo);
void MBStatusScaleSet(s32 playerNo, f32 xScale, f32 yScale);
void MBStatusShrink(s32 playerNo);
void MBStatusItemPosGet(s32 playerIndex, s32 itemIndex, s32 *xPos, s32 *yPos);
void MBStatusGrow(s32 playerNo);
void func_800F70F8_shared_board(void);
void func_800F7108_shared_board(void);
void MBStatusVsPlayerSet(s32 playerNo1, s32 playerNo2);

#endif //_ovl_80_106A50
