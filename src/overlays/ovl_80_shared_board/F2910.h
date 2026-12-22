#ifndef _ovl_80_F2910
#define _ovl_80_F2910

#include "common.h"

void MBMgCallHisInit(void);
void MBMgCallInit(void);
void MBMgCallClose(void);
void MBMgCallListCreate(s32 arg0);
void func_800E00EC_shared_board(void);
void MBArrayShuffle(u8 *output, s32 count);
Process *MBMgCallCreate(void);
Process *MBMgCallBattleCreate(void);
Process *MBMgCallItemCreate(void);
Process *MBMgCallDuelCreate(s32 arg0, s32 arg1);
Process *MBMgCallTutorialCreate(void);

#endif //_ovl_80_F2910