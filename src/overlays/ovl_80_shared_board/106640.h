#ifndef _ovl_80_106640
#define _ovl_80_106640

#include "common.h"
#include "game/board.h"

void func_800F2A20_shared_board(void);
void func_800F2A34_shared_board(void);
UnkBoard8 *func_800F2C48_shared_board(s16 arg0, s16 arg1);
void func_800F2CA4_shared_board(UnkBoard8* arg0);
void MBSprSetPosSet(UnkBoard8* arg0, s16 member, s16 x, s16 y); //unused
void MBSprSetScaleSet(UnkBoard8 *arg0, s16 member, f32 arg2, f32 arg3);

#endif //_ovl_80_106640