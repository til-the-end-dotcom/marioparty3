#ifndef MAJINLAMP_H
#define MAJINLAMP_H

// Magic Lamp ride on a board (overlay majinlamp).
//
// The genie appears, the current player jumps on, and the two fly off over a scrolling
// background. The overlay then returns to the board.
//
// Moves and turns are done by small "tween" objects that step a player or a model each frame.
//
// Unnamed shared functions used (meanings inferred from use):
//   MBPlayerModelInit / func_800F27C4_shared_board  set up / free the board dialogs
//   MBVecTurnCreate  starts a process that turns a direction toward another
//   HuMtxRotXF          tilts a model matrix by an angle
//   Hu3DModelObjTexScrollSet          scrolls a named texture of a model

#include "common.h"

typedef struct MajinLampMotTbl {
    /* 0x00 */ s32 file[8];
} MajinLampMotTbl;

typedef struct MajinLampBob {
    /* 0x00 */ char pad0[0x28];
    /* 0x28 */ f32 angle;
} MajinLampBob;

extern u16 D_800D530C_main;
extern omObjData *majinLamp_Tweens[32];
extern s16 majinLamp_SprGrpId;
extern s16 majinLamp_SprId;
extern s32 majinLamp_PlayerNo;
extern f32 majinLamp_Cam0Fov;
extern f32 majinLamp_Cam0Near;
extern f32 majinLamp_Cam0Far;
extern f32 majinLamp_Cam1Fov;
extern f32 majinLamp_Cam1Near;
extern f32 majinLamp_Cam1Far;
extern Vec majinLamp_Cam0Pos;
extern Vec majinLamp_Cam0Target;
extern Vec majinLamp_Cam0Up;
extern Vec majinLamp_Cam1Pos;
extern Vec majinLamp_Cam1Target;
extern Vec majinLamp_Cam1Up;
extern s16 majinLamp_FollowPosF;
extern s16 majinLamp_FollowRotF;
extern s16 majinLamp_SwayF;
extern f32 majinLamp_RideHeight;
extern Object *majinLamp_Genie;
extern GW_PLAYER *majinLamp_Player;
extern Object *majinLamp_BgModel;
extern s32 majinLamp_BgOutF;
extern Process *majinLamp_CameraProc;
extern Vec majinLamp_PathPos[4];
extern s16 majinLamp_PlayerNoLow;
extern s16 majinLamp_MotionId[2];
extern s16 D_800C9930_main;
extern u32 *D_80101734_shared_board[];

void MBModelInit(void);
void MBPlayerModelInit(void);
void majinLamp_ExitAfterFade(omObjData *obj);
void majinLamp_Close(void);
void majinLamp_ExecArrival(void);
void majinLamp_ExecFlight(void);
void majinLamp_InitCameras(void);
void majinLamp_InitBoard(void);
void majinLamp_MainProc(void);
void majinLamp_CheckExit(omObjData *obj);
void majinLamp_UpdateCameras(void);
Object *MBModelFileCreate(s32, s32, f32, f32, u32 *);
void MBModelDispOn(Object *);
void MBMotionSet(Object *, s16, u16);
void MBPlayerMotionSet(s32, s16, u16);
Process *MBPlayerPosMoveCreate(Vec *, Vec *, Vec *, s32);
void MBVecForwardSet(Vec *);
void HuSndSeStop(s16);
void HuMtxRotXF(f32 *, f32);
Process *MBVecTurnCreate(Vec *, Vec *, Vec *, s32);
Object *MBModelCreate(u8, u32 *);
void MBModelDispOff(Object *);
GW_PLAYER *MBPlayerGet(s32);
void MBPlayerModelCreate(s16, u32 *, s32);
void MBPlayerMotionShiftSet(s32, s16, s16, s16, u16);
void MBDlgResultWinExec(s32);
void MBDlgWinExecY(s16, s32, s32);
s16 HuSprAnimDataLoad(s32);
void majinLamp_UpdateMoveTween(omObjData *tween);
void majinLamp_UpdateArcTween(omObjData *tween);
void majinLamp_UpdateTurnTween(omObjData *tween);
void MBVecDirGet(Vec *arg0, Vec *arg1, Vec *arg2);
f32 MBVecAngleGet(Vec *arg0);
void Hu3DModelObjTexScrollSet(s16, s32, f32, s32, s32, char *, s32);
void majinLamp_OverlayMain(void);
void majinLamp_ClearTweens(void);
void majinLamp_KillStoppedTweens(void);
omObjData *majinLamp_CreateMoveTween(s32 player, Vec *dest, s32 frames, Object *model);
omObjData *majinLamp_CreateArcTween(s32 playerOrModel, Vec *dest, s32 frames, Vec *rot);
omObjData *majinLamp_CreateTurnTween(s32 player, Vec *point, s32 frames, Object *model);
void majinLamp_ScrollBackground(omObjData *scroll);
void majinLamp_UpdateRide(MajinLampBob *ride);
void majinLamp_ExitStub(void);

#endif
