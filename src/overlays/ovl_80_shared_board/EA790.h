#ifndef _ovl_80_EA790
#define _ovl_80_EA790

#include "common.h"
#include "game/board.h"

UnkBoard2 *MBArrowCreate(s32 arg0);
UnkEA790Struct* MBArrowSelCreate(void);
void func_800D6CA0_shared_board(UnkEA790Struct* arg0);
void MBArrowSelAdd(UnkEA790Struct *arg0, UnkBoard2 *arg1, u16 arg2);
void MBArrowSelRemove(UnkEA790Struct *arg0, UnkBoard2* arg1); //unused
UnkBoard2* MBArrowSelArrowGet(UnkEA790Struct* arg0, s16 arg1);

#endif //_ovl_80_EA790