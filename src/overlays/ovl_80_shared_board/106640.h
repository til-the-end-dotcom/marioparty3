#ifndef _ovl_80_106640
#define _ovl_80_106640

#include "common.h"
#include "game/board.h"

void MBSprSetInit(void);
void MBSprSetCloseAll(void);
UnkBoard8 *MBSprSetCreate(s16 arg0, s16 arg1);
void MBSprSetKill(UnkBoard8* arg0);
void MBSprSetPosSet(UnkBoard8* arg0, s16 member, s16 x, s16 y); //unused
void MBSprSetScaleSet(UnkBoard8 *arg0, s16 member, f32 arg2, f32 arg3);

#endif //_ovl_80_106640