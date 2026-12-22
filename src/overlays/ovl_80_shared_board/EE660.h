#ifndef _ovl_80_EE660
#define _ovl_80_EE660

#include "common.h"
#include "game/board.h"

void func_800DAA40_shared_board(s32 arg0);
void func_800DB56C_shared_board(void);
void func_800DB5DC_shared_board(void);
void func_800DB6A8_shared_board(s32 arg0);
void func_800DB884_shared_board(s32 arg0);
void func_800DBE6C_shared_board(s32 arg0);
s32 func_800DBEC0_shared_board(s32 arg0);
void func_800DBFBC_shared_board(s32 arg0);
void MBDiceBlockDispOff(s32 arg0);
void func_800DC06C_shared_board(s32 arg0);
void MBDiceBlockDispOn(s32 arg0);
void MBDiceBlockShow(s32 arg0);
s16 func_800DC128_shared_board(s32 arg0);
void func_800DCA64_shared_board(s32 arg0);
void MBDiceKillAll(void);
void func_800DCBCC_shared_board(s32 arg0);
s32 MBDiceBlockCheck(s32 arg0);
void func_800DCD2C_shared_board(s32 arg0, s32 arg1);
s32 func_800DCD9C_shared_board(s32 arg0);
Process* func_800DD6C4_shared_board(s32 playerNo);
Process* func_800DDDD4_shared_board(s32 arg0);
Process* func_800DE414_shared_board(s32 arg0, s32 arg1);
Process* func_800DE7E4_shared_board(s32 arg0);
u8 func_800DE84C_shared_board(void);
void func_800DE858_shared_board(void);
void func_800DE868_shared_board(void);
void func_800DE874_shared_board(s32 arg0);
void func_800DE8D8_shared_board(s32 arg0);
void MBDiceModeSet(s8 arg0);
void MBDiceValIdxSet(s32 arg0, s32 arg1);
void MBDiceNumSet(s32 arg0, s32 arg1);
s32 func_800DEB2C_shared_board(s32 arg0);
void MBMusicFadeDown(void); //unused
void MBMusicFadeUp(void);

#endif //_ovl_80_EE660