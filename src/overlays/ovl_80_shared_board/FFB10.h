#ifndef _ovl_80_FFB10
#define _ovl_80_FFB10

#include "common.h"
#include "game/board.h"

void MBWinPlayerWait(s16 arg0, s32 arg1);
s16 MBWinCreate(s16 arg0, s16 *arg1, s16 arg2);
void MBWinOpen(s32 arg0);
void MBWinInsertOpen(s32 arg0, char *arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5);
void MBWinTextWait(s32 arg0);
void MBWinWaitForPlayer(s32 arg0);
void MBWinCloseKill(void);
void MBDlgResultWinExec(s32 arg0);
void MBDlgWinExecY(s16 arg0, s32 arg1, s32 arg2);
void MBDlgWinExec(s32 arg0, s32 arg1);
void MBDlgWinExecYAny(s16 arg0, s32 arg1, s16 arg2);
void MBDlgWinCreate(s32 arg0, s32 arg1);
void MBDlgWinReopen(void);
void MBDlgWinClose(void);
void MBDlgWinKill(void);
void MBDlgWinInsertCreateY(s16 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, s16 arg7);
void MBDlgWinInsertCreate(s16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void MBDlgWinInsertCreateAny(s16 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6);
void MBDlgWinInsertCreateYAny(s16 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, s16 arg7);
void MBDlgWinNextWait(void);
void MBDlgWinNextWaitAny(void);
void func_800ECAA8_shared_board(s32 arg0);
void MBDlgWinFlagInit(void);

#endif //_ovl_80_FFB10
