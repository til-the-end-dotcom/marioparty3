#ifndef _ovl_80_106640
#define _ovl_80_106640

#include "common.h"
#include "game/board.h"

void MBSprSetInit(void);
void MBSprSetCloseAll(void);
MBSprSet *MBSprSetCreate(s16 memberNum, s16 type);
void MBSprSetKill(MBSprSet* set);
void MBSprSetPosSet(MBSprSet* set, s16 member, s16 x, s16 y); //unused
void MBSprSetScaleSet(MBSprSet *set, s16 member, f32 scaleX, f32 scaleY);

#endif //_ovl_80_106640