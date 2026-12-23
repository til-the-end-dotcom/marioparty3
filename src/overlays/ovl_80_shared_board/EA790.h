#ifndef _ovl_80_EA790
#define _ovl_80_EA790

#include "common.h"
#include "game/board.h"

UnkBoard2 *MBArrowCreate(s32 modelNo);
UnkEA790Struct* MBArrowSelCreate(void);
void MBArrowSelKill(UnkEA790Struct* sel);
void MBArrowSelAdd(UnkEA790Struct *sel, UnkBoard2 *arrow, u16 flags);
void MBArrowSelRemove(UnkEA790Struct *sel, UnkBoard2* arrow); //unused
UnkBoard2* MBArrowSelArrowGet(UnkEA790Struct* sel, s16 index);

#endif //_ovl_80_EA790