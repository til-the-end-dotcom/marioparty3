#ifndef _ovl_80_F2910
#define _ovl_80_F2910

#include "common.h"

void MBMgCallHisInit(void);
void MBMgCallInit(void);
void MBMgCallClose(void);
void MBMgCallListCreate(s32 typeNo);
void MBMgCallListStart(void);
void MBArrayShuffle(u8 *output, s32 count);
Process *MBMgCallCreate(void);
Process *MBMgCallBattleCreate(void);
Process *MBMgCallItemCreate(void);
Process *MBMgCallDuelCreate(s32 playerNo, s32 rivalNo);
Process *MBMgCallTutorialCreate(void);

#endif //_ovl_80_F2910