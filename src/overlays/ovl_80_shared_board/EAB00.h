#ifndef _ovl_80_EAB00
#define _ovl_80_EAB00

#include "common.h"
#include "game/board.h"

s32 MBArrowSelMesgSend(UnkEA790Struct* arg0, s32 arg1);
s32 MBArrowSelStart(UnkEA790Struct* arg0, s16 playerNo, s32 arg2);
s32 MBArrowSelWait(UnkEA790Struct* arg0);
void MBArrowPlace(UnkBoard2* arg0, Vec* arg1, Vec* arg2, f32 arg3);
UnkEA790Struct* MBArrowSelSpacesCreate(s16 arg0, s16* arg1);

#endif //_ovl_80_EAB00