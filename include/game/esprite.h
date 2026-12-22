#ifndef _GAME_ESPRITE_H
#define _GAME_ESPRITE_H

#include "ultra64.h"

s16 espFileLoad(s32 arg0);
void espDispOn(u16 arg0);
void espDispOff(u16 arg0);
void espUpdate(void);
void espPosSet(u16 spriteId, s16 x, s16 y);
void espPriSet(u16, s32);
s16 InitEspriteSlot(s16 arg0, s16 arg1, u16 arg2);
void espKill(u16);

#endif
