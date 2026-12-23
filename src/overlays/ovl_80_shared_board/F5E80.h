#ifndef _ovl_80_F5E80
#define _ovl_80_F5E80

#include "common.h"
#include "game/board.h"

extern u8 D_80100F94_shared_board[];
extern s32 D_80100FA8_shared_board[];
extern s32 D_80100FF4_shared_board[];
extern s32 D_80101040_shared_board[];

void func_800E2260_shared_board(s32 playerNo, char *text);
void MBItemWarpBlockSwapInit(void);
s32 MBItemWarpBlockSwapPlayerSet(s16 playerNo);
void MBItemWarpBlockSwapCreate(void);
void MBItemHookSet(s32 idx, void (*func)());
void MBItemSelExec(s32 playerNo, s32 comSlot);
void MBItemViewExec(s32 playerNo);
void MBItemDescExec(s32 playerNo);
void MBItemKSuitWalkExec(void);
void MBItemKSuitEnd(void);
void MBItemMajinLampStarExec(void);
s32 MBItemFind(s32 playerNo, s32 item);
s32 MBItemFindEmpty(s32 playerNo);
void MBItemRemoveEmpty(s32 playerNo);
s32 MBItemSelNoGet(void);
void MBItemSelNoSet(s32 slotNo);
void MBItemSelNoClear(void);
void MBTelopInit(void);
void MBTelopClose(void);
void MBTelopMgTypeCreate(s32 typeNo, u32 delay);
s32 MBTelopMgTypeStatGet(void);
void MBTelopMgTypeKill(void);
Process* MBTelopCreate(s32 playerNo);
UnkMBGuideData* MBGuideCreate(u32* motionList, s32 ofsY);
void MBGuideKill(UnkMBGuideData* guide);
void MBGuidePosSet(UnkMBGuideData* guide, s16 x, s16 ofsY);
void MBItemKoopaNKinokoExec(void);
void MBItemKoopaRKinokoExec(void);

#endif //_ovl_80_F5E80
