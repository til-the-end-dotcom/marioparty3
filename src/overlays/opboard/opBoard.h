#ifndef OPBOARD_H
#define OPBOARD_H

// Board opening scene (overlay opboard).
//
// The four players ride a platform down into the board while its logo is shown, hit dice
// blocks to decide the turn order, and get their starting coins. Start skips the first part.
//
// Unnamed shared functions used (meanings inferred from use):
//   MBDiceInit and the other func_800DBxxx/800DCxxx  the dice blocks
//   MBVecTurnCreate  starts a process that turns a direction toward another
//   MBDlgWinInsertCreateAny / MBDlgWinNextWaitAny  show a message / wait for it
//   HuParticleEmitterCreate and related  create, place and show or hide a sparkle effect

typedef struct SplinePath {
    s16 n;
    s16 flags;
    s32 unk4;
    Vec *pos;
    f32 (*time)[2];
} SplinePath;

typedef struct OpSwirlParticle {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 riseAngle;
    /* 0x08 */ f32 height;
    /* 0x0C */ Vec pos;
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 radiusSpeed;
    /* 0x20 */ f32 radius;
    /* 0x24 */ f32 angleSpeed;
    /* 0x28 */ f32 yScale;
    /* 0x2C */ f32 xzScale;
} OpSwirlParticle; // size 0x30

typedef struct OpSwirlWork {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ u16 frame;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ f32 duration;
    /* 0x0C */ f32 totalAngle;
    /* 0x10 */ f32 maxRadius;
    /* 0x14 */ f32 riseSpeed;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ Vec center;
    /* 0x28 */ char unk28[0x30];
    /* 0x58 */ OpSwirlParticle *particles;
} OpSwirlWork;

// The times of one segment, and a path as opBoard_CreateSplinePath builds it. PathInfo has the
// same layout as SplinePath.
typedef struct PathSeg {
    f32 start;
    f32 end;
} PathSeg;

typedef struct PathInfo {
    s16 count;
    s16 flags;
    s32 unk4;
    Vec *pts;
    PathSeg *segs;
} PathInfo;

// First the platform the players ride, later the Millennium Star.
extern Object *opBoard_SceneModel;
extern s32 opBoard_HudCreatedF;
extern u32 opBoard_MotionFiles[];
extern s32 *opBoard_CharMotions[];
extern u8 opBoard_BoardNo;
extern s16 opBoard_Sparkle;
extern Object *opBoard_ShadowModel;
extern omObjData *opBoard_BobObj;
extern Process *opBoard_IntroProc;
extern UnkBoard8 *opBoard_LogoSpr;
extern UnkBoard8 *opBoard_NameSpr;
extern GW_PLAYER *opBoard_Players[4];
extern s32 opBoard_SkipF;
extern Vec opBoard_PlayerRidePos[4];
extern Vec opBoard_PlatformPos;
extern omObjData *opBoard_SkipObj;
extern s32 D_80100D90_shared_board;
extern s32 mbCharNameMesTbl[];
extern Object *opBoard_StampModel;
extern Vec opBoard_MillenniumStarPos;
extern Vec opBoard_PlayerFrontPos[4];
extern Vec opBoard_PlayerSidePos[4];
extern u32 opBoard_MillenniumStarMotions;
extern Vec opBoard_StampPath[];

f32 HuCurveInterp(f32 *, f32 *, f32);
void MBModelInit(void);
void MBPlayerModelInit(void);
void MBMotionEndShiftInit(void);
void MBSprSetInit(void);
void MBSprSetCloseAll(void);
void MBMotionEndShiftClose(void);
void func_800F27C4_shared_board(void);
void MBModelClose(void);
GW_PLAYER *MBPlayerGet(s32 playerIndex);
void opBoard_CloseBoard(void);
void MBStatusClose(void);
void HuParticleSetup(s16, s32, s32, void (*)(s16));
void opBoard_UpdateSwirl(s16 model);
void MBModelShadowHeightSet(f32);
void opBoard_MainProc(void);
void opBoard_CheckExit(omObjData *exitObj);
void opBoard_InitBoard(void);
void opBoard_InitView(void);
s32 MBRand(f32);
void MBModelKill(Object *);
void MBModelDispOff(Object *);
void MBSprSetKill(UnkBoard8* set);
void HuSndSeFadeOutAll(s32);
UnkBoard8 *MBSprSetCreate(s16 memberNum, s16 type);
Object *MBModelFileCreate(s32 dataNum, s32 shadowDataNum, f32 scale, f32 shadowScale, u32 *motionList);
void MBPlayerModelCreate(s16 playerNo, u32 *motionList, s32 tableNo);
void MBModelTempAllocFree(Object* object);
void MBBackTPLvlSet(u8 tpLvl);
void HuParticleFlagSet(s16, s32, s32);
void *MgPlayerMotionLoad(s32, s32, s32);
s32 opBoard_SpawnSwirlParticle(s16 model, f32 x, f32 y, f32 z);
void opBoard_ExecTurnOrder(void);
SplinePath *opBoard_CreateSplinePath(Vec *pts, s16 flags);
void opBoard_UpdateStarFloat(omObjData *bob);
void opBoard_GetSplinePoint(SplinePath *sp, f32 t, Vec *out);
void opBoard_FreeSplinePath(SplinePath *path);
void opBoard_OverlayMain(void);
s16 opBoard_CreateSwirl(s32 file, s32 flags);
void opBoard_SwapPlayers(s32 playerA, s32 playerB);
void opBoard_SortPlayersByTurn(void);
void opBoard_SkipCleanup(omObjData *obj);
void opBoard_CheckSkip(omObjData *obj);
void opBoard_UpdatePlatformBob(omObjData *bob);
void opBoard_ShowBoardLogo(void);
void opBoard_ExecIntro(void);
void opBoard_ExecExplanation(void);
void opBoard_ExitAfterFade(void);
void opBoard_CloseBack(void);

#endif
