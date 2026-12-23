#ifndef _ovl_80_105D50
#define _ovl_80_105D50

#include "common.h"
#include "game/board.h"

extern u32 *D_80101734_shared_board[];

s16 MBPlayerTurnGet(void);
GW_PLAYER *MBPlayerGet(s32 playerNo);
s32 MBPlayerCurrentCheck(s16 playerNo);
s32 MBPlayerComCheck(s16 playerNo);
void MBPlayerCoinAdd(s32 playerNo, s32 amount);
s32 MBPlayerCoinCheck(s32 playerNo, s32 requiredCoins);
void MBPlayerSpeedSet(s32 playerNo, f32 speed);
void MBPlayerMotionWait(s32 playerNo);
void MBPlayerMotionSet(s32 playerNo, s16 arg1, u16 arg2) ;
void MBPlayerMotionShiftSet(s32 playerNo, s16 arg1, s16 arg2, s16 arg3, u16 arg4) ;
void MBPlayerComLevelSet(s32 playerNo, u8 level);
void func_800F2484_shared_board(s32 arg0);
void MBPlayerModelCreate(s16 playerNo, u32 *motionList, s32 tableNo);
void MBPlayerModelMotCreate(s16 playerNo, u32 *motionList); //unused
void MBPlayerModelDefaultCreate(s16 playerNo);
void MBPlayerModelNoMotCreate(s16 playerNo); //unused
void MBPlayerModelKill(s16 playerNo); //unused
void MBPlayerModelInit(void);
void func_800F27C4_shared_board(void);

#endif //_ovl_80_105D50
