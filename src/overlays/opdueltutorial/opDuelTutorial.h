#ifndef OPDUELTUTORIAL_H
#define OPDUELTUTORIAL_H

// Duel mode explanation (overlay opdueltutorial).
//
// Mario and Luigi, both computer-controlled, ride a platform down into the scene, then Tumble
// explains the duel rules in messages 0x2500 to 0x250C. Everything is scripted: the Millennium
// Star's spin picks Mario, Mario's partner goes in front and Luigi's at the back, and both get
// 10 coins. It ends by setting D_800D530C_main.
//
// Shared functions used (meanings inferred from use):
//   MBDDlgWinChoiceWait  waits until the player closes the message
//   MBDVecTurnCreate / MBDPlayerPosMoveCreate  processes that turn / move something
//   MBDVecForwardSet  gives the direction that faces the camera
//   HuParticleEmitterCreate and related  create, place and show or hide a sparkle effect
//   MBDStatusInit and func_800F6xxx-800F8xxx  the duel status display

typedef struct MotionLinkWork {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ char unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ char unk_0B;
} MotionLinkWork; // sizeof 0xC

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

extern Vec opDuelTutorial_TumblePos;
extern Vec opDuelTutorial_MillenniumStarPos;
extern Vec opDuelTutorial_PlayerSidePos[2];
extern Vec opDuelTutorial_PlayerFrontPos[2];
extern Vec opDuelTutorial_PlayerStartPos[2];
extern Vec opDuelTutorial_PartnerStartPos[2];
extern Vec opDuelTutorial_PartnerStopPos[2];
extern Vec opDuelTutorial_PartnerSlotPos[];
extern s32 *opDuelTutorial_PartnerMotions[];
extern s32 opDuelTutorial_MillenniumStarMotions;
extern GW_PLAYER *opDuelTutorial_Players[2];
extern Object *opDuelTutorial_Partners[2];
extern Object *opDuelTutorial_Tumble;
extern s16 opDuelTutorial_MessageWindow;
extern s16 opDuelTutorial_TumbleMotion[7];
extern u8 D_80101960[];
extern Process *opDuelTutorial_ExtraProc;
extern s32 opDuelTutorial_HudCreatedF;
extern s16 opDuelTutorial_TumbleFaceLink;
extern MotionLinkWork *HmfAnimTbl;
extern s16 opDuelTutorial_TumbleFaceAnim;
extern u16 D_800D530C_main;
// First the platform the players ride, later the Millennium Star.
extern Object *opDuelTutorial_SceneModel;
extern u32 opDuelTutorial_MotionFiles[];
extern s32 *opDuelTutorial_CharMotions[];
extern s8 opDuelTutorial_BoardNo;
extern Vec opDuelTutorial_PlayerRidePos[2];
extern Vec opDuelTutorial_PlatformPos;

s32 opDuelTutorial_SpawnSwirlParticle(s16 model, f32 x, f32 y, f32 z);
void opDuelTutorial_UpdateStarFloat(omObjData *bob);
void opDuelTutorial_SitagocoroProc(void);
void HuParticleFlagSet(s16, s32, s32);
void MBDVecDirGet(Vec *, Vec *, Vec *);
void MBDVecForwardSet(Vec *out);
Process *MBDVecTurnCreate(Vec *, Vec *, Vec *, s32);
Process *MBDPlayerPosMoveCreate(Vec *, Vec *, Vec *, s32);
void MBDDlgWinChoiceWait(s16);
s32 MBDObjMoveStepKeep(Object *, Vec *, f32);
void MBDStatusPosSet(s32, s16, s16);
void MBDCoinTakeCreateSound(s32, s32, s32);
void MBDStatusScaleSet(s32, f32, f32);
void MBDStatusPartnerPosSet(s32, s32, s16, s32);
void MBDStatusCostMoveSet(s32);
void MBDStatusBounceIn(s32);
void MBDPartnerSet(s32, s32, s32);
s32 HuAnimDataRead(void *);
void HmfAnimHide(HmfData *);
void HmfAnimShow(HmfData *);
void HmfAnimFlagSet(s16, s32, s32);
void HuParticleSetup(s16, s32, s32, void (*)(s16));
void opDuelTutorial_UpdateSwirl(s16 model);
void opDuelTutorial_ExecIntro(void);
void opDuelTutorial_ExecExplanation(void);
void opDuelTutorial_MainProc(void);
void opDuelTutorial_CheckExit(omObjData *exitObj);
void opDuelTutorial_InitBoard(void);
void opDuelTutorial_InitView(void);
void MBDPlayerModelCreate(s16 playerNo, u32 *arg1, s32 arg2);
void opDuelTutorial_UpdatePlatformBob(omObjData *bob);
void opDuelTutorial_OverlayMain(void);
s16 opDuelTutorial_CreateSwirl(s32 file, s32 flags);
s16 opDuelTutorial_CreateTumbleFaceAnim(s16 model, s32 dataNum, char *name);
void opDuelTutorial_SetTumbleFace(s16 model, s16 motion);
s16 opDuelTutorial_LoadFaceMotion(s32 dirAndFile);
void opDuelTutorial_ExitAfterFade(void);
void opDuelTutorial_CloseBoard(void);
void opDuelTutorial_CloseBack(void);

#endif
