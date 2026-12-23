#ifndef _ovl_80_EDDB0
#define _ovl_80_EDDB0

#include "common.h"
#include "game/board.h"

s16 MBComTreeExec(DecisionTreeNonLeafNode *tree);
void MBComItemDecideHookSet(s32 (*arg0)(void));
s32 MBComItemDecide(void);
void MBComTargetPlayerSet(s32 playerNo);

#endif //_ovl_80_EDDB0
