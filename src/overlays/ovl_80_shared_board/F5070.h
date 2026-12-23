#ifndef _ovl_80_F5070
#define _ovl_80_F5070

#include "common.h"
#include "game/board.h"

void MBCoinChangeInit(void);
void MBCoinChangeKillAll(void);
void MBCoinChangeStatusCreate(s32 player, s32 coins);
void MBCoinChangeCreate(s32 player, s32 coins);

#endif //_ovl_80_F5070