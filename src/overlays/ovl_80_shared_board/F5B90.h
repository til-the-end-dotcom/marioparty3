#ifndef _ovl_80_F5B90
#define _ovl_80_F5B90

#include "common.h"
#include "game/board.h"

void sMBHelpWinOpen(MBHelpWin *arg0);
MBHelpWin *MBHelpWinCreate(s16 type, s16 y, u8 hideable);
void MBHelpWinKill(MBHelpWin *work);

#endif //_ovl_80_F5B90