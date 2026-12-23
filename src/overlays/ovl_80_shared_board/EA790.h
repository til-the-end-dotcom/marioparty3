#ifndef _ovl_80_EA790
#define _ovl_80_EA790

#include "common.h"
#include "game/board.h"

MBArrow *MBArrowCreate(s32 modelNo);
MBArrowSel* MBArrowSelCreate(void);
void MBArrowSelKill(MBArrowSel* sel);
void MBArrowSelAdd(MBArrowSel *sel, MBArrow *arrow, u16 flags);
void MBArrowSelRemove(MBArrowSel *sel, MBArrow* arrow); //unused
MBArrow* MBArrowSelArrowGet(MBArrowSel* sel, s16 index);

#endif //_ovl_80_EA790