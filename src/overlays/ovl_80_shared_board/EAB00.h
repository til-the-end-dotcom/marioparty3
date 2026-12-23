#ifndef _ovl_80_EAB00
#define _ovl_80_EAB00

#include "common.h"
#include "game/board.h"

s32 MBArrowSelMesgSend(UnkEA790Struct* sel, s32 mesg);
s32 MBArrowSelStart(UnkEA790Struct* sel, s16 playerNo, s32 flags);
s32 MBArrowSelWait(UnkEA790Struct* sel);
void MBArrowPlace(UnkBoard2* arrow, Vec* from, Vec* to, f32 dist);
UnkEA790Struct* MBArrowSelSpacesCreate(s16 playerNo, s16* spaces);

#endif //_ovl_80_EAB00