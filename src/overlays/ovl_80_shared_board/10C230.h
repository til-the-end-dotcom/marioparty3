#ifndef _ovl_80_10C230
#define _ovl_80_10C230

#include "common.h"
#include "game/board.h"

void MBOvlCall(s32 id, s16 event, u16 stat);
void MBOvlCallInit(void);
void MBOvlCallExec(void);
void MBOvlBoardEnd(void);
s16 MBOvlReturnCheck(void);
void MBObjectSetup(s32 backNo, s16 masuFileNo, s32 mapArg, s32 unused);
void MBExit(void);
void MBHatenaFuncSet(void (*arg0)(void));
void MBExitHookSet(void (*arg0)(void));
void MBKinokoEffKillHookSet(void (*arg0)());
void MBBoardMusicNoSet(s32 value);
void MBCameraFocusModeSet(s16 modeNo);
s16 MBCameraFocusModeGet(void);
void MBCameraFocusStaticPosSet(Vec *pos);
void MBCameraFocusVecSet(Vec *pos);
void MBPlayerPosFixSet(s32 playerNo, s32 frames);
void MBKettouResultExec(void);
void MBKettouComResultSet(void);
s32 MBKettouPlayerBitGet(s32 vibrateF);
s32 MBPlayerJumpCheck(s32 playerNo);
// Parameters unspecified to preserve F5E80.c's original one-argument call to this two-argument
// function.
s32 MBKettouExec();
s32 BoardGetTurnTier(s32 turn);
void MBHelpBoardCreate(void);
void MBHelpBoardKill(void);
void MBGameModeWarpSet(void);
void MBGameModeKettouSet(void);
void MBGameModeLuckyCharmSet(void);
void MBGameModeMajinLampSet(void);
void MBGameModeStarYokeSet(void);
void MBGameModeKoopaPhoneSet(void);
void MBStart(u32 startNo);
void MBExitOvlDataSet(s32 ovlId, s32 event, s32 wipeType, s32 fadeF);
void MBExitOvlSet(s32 ovlId, s16 event, s16 wipeType);
void MBExitReqSet(s32 unused);
void func_800FF800_shared_board(s16 wipeType, s16 fadeF); //unused
s16 MBExitTypeGet(void);
void MBCameraViewSnap(Vec *pos);

#endif //_ovl_80_10C230