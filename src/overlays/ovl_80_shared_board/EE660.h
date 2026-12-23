#ifndef _ovl_80_EE660
#define _ovl_80_EE660

#include "common.h"
#include "game/board.h"

void MBDiceSoundStart(s32 playerNo);
void MBDiceValInit(void);
void MBDiceInit(void);
void MBDiceNumberSprCreate(s32 playerNo);
void MBDiceNumberDisp(s32 playerNo);
void MBDiceNumberObjKill(s32 playerNo);
s32 MBDiceNumberKill(s32 playerNo);
void MBDiceNumberDec(s32 playerNo);
void MBDiceBlockDispOff(s32 playerNo);
void MBDiceBlockHide(s32 playerNo);
void MBDiceBlockDispOn(s32 playerNo);
void MBDiceBlockShow(s32 playerNo);
s16 MBDiceBlockCreate(s32 playerNo);
void MBDiceBlockKill(s32 playerNo);
void MBDiceKillAll(void);
void MBDiceBlockHit(s32 playerNo);
s32 MBDiceBlockCheck(s32 playerNo);
void MBDiceValSet(s32 playerNo, s32 val);
s32 MBDiceValGet(s32 playerNo);
Process* MBDiceRollCreate(s32 playerNo);
Process* MBKakusiStarCreate(s32 playerNo);
Process* MBKakusiItemCreate(s32 playerNo, s32 itemId);
Process* MBKakusiCoinCreate(s32 playerNo);
u8 MBHitBlockWaitGet(void);
void MBHitBlockWaitSet(void);
void MBHitBlockWaitReset(void);
void MBDiceSoundStop(s32 playerNo);
void MBDiceSoundResume(s32 playerNo);
void MBDiceModeSet(s8 mode);
void MBDiceValIdxSet(s32 playerNo, s32 idx);
void MBDiceNumSet(s32 playerNo, s32 num);
s32 MBDiceTypeGet(s32 playerNo);
void MBMusicFadeDown(void); //unused
void MBMusicFadeUp(void);

#endif //_ovl_80_EE660