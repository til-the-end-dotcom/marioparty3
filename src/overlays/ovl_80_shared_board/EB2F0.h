#ifndef _ovl_80_EB2F0
#define _ovl_80_EB2F0

#include "common.h"
#include "game/board.h"

void MBMapFullInit(s32 backNo);
void MBMapFullClose(void);
s32 MBMapFullIconObjAdd(s8 type, Object* obj, s16 ofsX, s16 ofsY);
void MBMapFullIconPosAdd(s8 type, Vec* pos, s16 ofsX, s16 ofsY);
Process* MBMapFullStarGlowCreate(s16 xPos, s16 yPos);
void MBMapFullExec(s32 playerPadNo);

#endif //_ovl_80_EB2F0