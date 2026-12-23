#ifndef _ovl_80_EAB00
#define _ovl_80_EAB00

#include "common.h"
#include "game/board.h"

s32 MBArrowSelMesgSend(MBArrowSel* sel, s32 mesg);
s32 MBArrowSelStart(MBArrowSel* sel, s16 playerNo, s32 flags);
s32 MBArrowSelWait(MBArrowSel* sel);
void MBArrowPlace(MBArrow* arrow, Vec* from, Vec* to, f32 dist);
MBArrowSel* MBArrowSelSpacesCreate(s16 playerNo, s16* spaces);

#endif //_ovl_80_EAB00