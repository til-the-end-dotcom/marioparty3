#ifndef _ovl_80_EE660
#define _ovl_80_EE660

#include "common.h"
#include "game/board.h"

void MBDiceSoundStart(s32 arg0);
void MBDiceValInit(void);
void MBDiceInit(void);
void MBDiceNumberSprCreate(s32 arg0);
void MBDiceNumberDisp(s32 arg0);
void MBDiceNumberObjKill(s32 arg0);
s32 MBDiceNumberKill(s32 arg0);
void MBDiceNumberDec(s32 arg0);
void MBDiceBlockDispOff(s32 arg0);
void MBDiceBlockHide(s32 arg0);
void MBDiceBlockDispOn(s32 arg0);
void MBDiceBlockShow(s32 arg0);
s16 MBDiceBlockCreate(s32 arg0);
void MBDiceBlockKill(s32 arg0);
void MBDiceKillAll(void);
void MBDiceBlockHit(s32 arg0);
s32 MBDiceBlockCheck(s32 arg0);
void MBDiceValSet(s32 arg0, s32 arg1);
s32 MBDiceValGet(s32 arg0);
Process* MBDiceRollCreate(s32 playerNo);
Process* MBKakusiStarCreate(s32 arg0);
Process* MBKakusiItemCreate(s32 arg0, s32 arg1);
Process* MBKakusiCoinCreate(s32 arg0);
u8 MBHitBlockWaitGet(void);
void MBHitBlockWaitSet(void);
void MBHitBlockWaitReset(void);
void MBDiceSoundStop(s32 arg0);
void MBDiceSoundResume(s32 arg0);
void MBDiceModeSet(s8 arg0);
void MBDiceValIdxSet(s32 arg0, s32 arg1);
void MBDiceNumSet(s32 arg0, s32 arg1);
s32 MBDiceTypeGet(s32 arg0);
void MBMusicFadeDown(void); //unused
void MBMusicFadeUp(void);

#endif //_ovl_80_EE660