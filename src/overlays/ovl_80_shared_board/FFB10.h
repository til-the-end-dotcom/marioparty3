#ifndef _ovl_80_FFB10
#define _ovl_80_FFB10

#include "common.h"
#include "game/board.h"

void MBWinPlayerWait(s16 winId, s32 playerNo);
s16 MBWinCreate(s16 portrait, s16 *size, s16 y);
void MBWinOpen(s32 mesNo);
void MBWinInsertOpen(s32 mesNo, char *str0, u32 str1, u32 str2, u32 str3, u32 str4);
void MBWinTextWait(s32 playerNo);
void MBWinWaitForPlayer(s32 playerNo);
void MBWinCloseKill(void);
void MBDlgResultWinExec(s32 mesNo);
void MBDlgWinExecY(s16 portrait, s32 mesNo, s32 y);
void MBDlgWinExec(s32 portrait, s32 mesNo);
void MBDlgWinExecYAny(s16 portrait, s32 mesNo, s16 y);
void MBDlgWinCreate(s32 portrait, s32 mesNo);
void MBDlgWinReopen(void);
void MBDlgWinClose(void);
void MBDlgWinKill(void);
void MBDlgWinInsertCreateY(s16 portrait, s32 mesNo, u32 str0, u32 str1, u32 str2, u32 str3, u32 str4, s16 y);
void MBDlgWinInsertCreate(s16 portrait, s32 mesNo, s32 str0, s32 str1, s32 str2, s32 str3, s32 str4);
void MBDlgWinInsertCreateAny(s16 portrait, s32 mesNo, u32 str0, u32 str1, u32 str2, u32 str3, u32 str4);
void MBDlgWinInsertCreateYAny(s16 portrait, s32 mesNo, u32 str0, u32 str1, u32 str2, u32 str3, u32 str4, s16 y);
void MBDlgWinNextWait(void);
void MBDlgWinNextWaitAny(void);
void func_800ECAA8_shared_board(s32 value);
void MBDlgWinFlagInit(void);

#endif //_ovl_80_FFB10
