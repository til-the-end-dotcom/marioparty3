#ifndef _ovl_80_10C230
#define _ovl_80_10C230

#include "common.h"
#include "game/board.h"

void MBOvlCall(s32 id, s16 event, u16 stat);
void MBOvlCallInit(void);
void MBOvlCallExec(void);
void func_800F884C_shared_board(void);
s16 MBOvlReturnCheck(void);
void MBObjectSetup(s32 backNo, s16 masuFileNo, s32 mapArg, s32 unused);
void MBExit(void);
void MBHatenaFuncSet(void (*arg0)(void));
void func_800F8D54_shared_board(void (*arg0)(void));
void MBKinokoEffKillHookSet(void (*arg0)());
void func_800F8D6C_shared_board(s32 value);
void MBCameraFocusModeSet(s16 modeNo);
s16 MBCameraFocusModeGet(void);
void MBCameraFocusStaticPosSet(Vec *pos);
void MBCameraFocusVecSet(Vec *pos);
void MBPlayerPosFixSet(s32 playerNo, s32 frames);
void MBKettouResultExec(void);
void MBKettouComResultSet(void);
s32 MBKettouPlayerBitGet(s32 vibrateF);
s32 MBPlayerJumpCheck(s32 playerNo);
// Parameters unspecified to preserve F5E80.c's original one-argument call to this two-argument function.
s32 MBKettouExec();
s32 BoardGetTurnTier(s32 turn);
void MBHelpBoardCreate(void);
void MBHelpBoardKill(void);
void MBGameModeWarpSet(void);
void MBGameModeKettouSet(void);
void func_800FC998_shared_board(void);
void func_800FC9E0_shared_board(void);
void func_800FCA14_shared_board(void);
void func_800FCA4C_shared_board(void);
void MBStart(u32 startNo);
void MBExitOvlDataSet(s32 ovlId, s32 event, s32 wipeType, s32 fadeF);
void MBExitOvlSet(s32 ovlId, s16 event, s16 wipeType);
void func_800FF7F0_shared_board(s32 unused);
void func_800FF800_shared_board(s16 wipeType, s16 fadeF); //unused
s16 func_800FF834_shared_board(void);
void MBCameraViewSnap(Vec *pos);

#endif //_ovl_80_10C230