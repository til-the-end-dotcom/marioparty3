#ifndef CHIPSHOTCHALLENGE_H
#define CHIPSHOTCHALLENGE_H

// Chip Shot Challenge (overlay chip_shot_challenge).
//
// The four players each hit one golf shot at the same hole. The turn order comes from the
// standings (stars, then coins), with the leader first. The stick sets direction and power
// and A hits. A runs the swing even without input when the time runs out.
//
// Every player who holes out wins 10 coins. If nobody does, the single closest ball wins.
// A tie for closest, or every ball out of bounds, gives no winner.
//
// A COM player picks a random aim error and power error once, scaled by difficulty.
//
// MgFlowData (chipShotChallenge_FlowData) fields used: 0x06 resultType, 0x18 winners.
//
// Unnamed shared functions used (meanings inferred from use):
//   func_8001Cxxx_main  model flags and motions (flag 4 hides a model)
//   MgObjMtxInvGet and related  ground collision
//   MgFlowStateGet / MgFlowStateSet (func_800E6E8C/6F0C_minigame)  minigame phase

typedef struct ChipShotActorWork {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 fallPhase;
    /* 0x3C */ f32 dir;
    /* 0x40 */ f32 power;
    /* 0x44 */ char unk44[0xC];
    /* 0x50 */ u16 step;
    /* 0x52 */ char unk52;
    /* 0x53 */ s8 turnNo;
    /* 0x54 */ char unk54[3];
    /* 0x57 */ s8 pad;
    /* 0x58 */ char unk58;
    /* 0x59 */ s8 player;
    /* 0x5A */ char unk5A[2];
    /* 0x5C */ f32 slideX;
    /* 0x60 */ f32 camDir;
    /* 0x64 */ f32 slideZ;
} ChipShotActorWork;

typedef struct ChipShotGolferWork {
    /* 0x000 */ char unk00[0x40];
    /* 0x040 */ f32 power;
    /* 0x044 */ char unk44[0xC];
    /* 0x050 */ u16 step;
    /* 0x052 */ char unk52;
    /* 0x053 */ u8 turnNo;
    /* 0x054 */ char unk54[3];
    /* 0x057 */ u8 pad;
    /* 0x058 */ char unk58;
    /* 0x059 */ s8 player;
    /* 0x05A */ char unk5A[0x8E];
    /* 0x0E8 */ void *motion;
    /* 0x0EC */ char unkEC[0x70];
} ChipShotGolferWork; // sizeof 0x15C

typedef struct ChipShotSlot {
    /* 0x00 */ s32 model;
} ChipShotSlot;

typedef struct FallParticle {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 scale;
    /* 0x08 */ f32 life;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec vel;
    /* 0x24 */ Vec rot;
} FallParticle; // sizeof 0x30

typedef struct FallParticleOwner {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 init;
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[0x52];
    /* 0x58 */ FallParticle *list;
} FallParticleOwner;

typedef struct Vec4f {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4f;

typedef struct ChipShotBallSize {
    /* 0x00 */ char unk00[0x48];
    /* 0x48 */ f32 radius;
} ChipShotBallSize;

typedef struct ChipShotBallWork {
    /* 0x00 */ char unk00[0x34];
    /* 0x34 */ f32 snapDist;
    /* 0x38 */ f32 fallPhase;
    /* 0x3C */ s32 unused3C;
    /* 0x40 */ s32 unused40;
    /* 0x44 */ f32 unused44;
    /* 0x48 */ f32 unused48;
    /* 0x4C */ char unk4C[4];
    /* 0x50 */ s16 unused50;
    /* 0x52 */ u8 unused52;
    /* 0x53 */ s8 unused53;
    /* 0x54 */ u8 unused54;
    /* 0x55 */ char unk55[7];
    /* 0x5C */ Vec slide;
    /* 0x68 */ char unk68[0xC];
    /* 0x74 */ f32 unused74;
    /* 0x78 */ s32 unused78;
    /* 0x7C */ s32 unused7C;
    /* 0x80 */ char unk80[4];
    /* 0x84 */ s32 unused84[9];
    /* 0xA8 */ char unkA8[4];
} ChipShotBallWork; // sizeof 0xAC

typedef struct ChipShotFileTable {
    s32 file[4];
} ChipShotFileTable;

typedef struct ChipShotCourseWork {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ u8 unused03;
    /* 0x04 */ u8 unused04;
    /* 0x05 */ char unk05[0xAF];
} ChipShotCourseWork; // sizeof 0xB4

extern s32 chipShotChallenge_BallHitF;
extern s32 chipShotChallenge_AimingF;
extern f32 chipShotChallenge_AimDir;
extern f32 chipShotChallenge_AimPower;
extern f32 chipShotChallenge_UnusedA830;
extern f32 chipShotChallenge_BallSpeed;
extern s32 chipShotChallenge_CupState;
extern s32 chipShotChallenge_RestTimer;
extern s32 chipShotChallenge_TurnNo;
extern s32 chipShotChallenge_OutOfBoundsF;
extern s32 chipShotChallenge_EndPositions[][3];
extern u8 chipShotChallenge_UnusedA96C;
extern s32 chipShotChallenge_SwingTimer;
extern s32 chipShotChallenge_GroundF;
extern s32 chipShotChallenge_AimTimer;
extern f32 chipShotChallenge_Curve;
extern omObjData *chipShotChallenge_BallObj;
extern s32 chipShotChallenge_TurnOrder;
extern s32 chipShotChallenge_TurnOrder1;
extern s32 chipShotChallenge_TurnOrder2;
extern s32 chipShotChallenge_TurnOrder3;
extern s16 chipShotChallenge_ConfettiTimer;
extern ChipShotSlot chipShotChallenge_Confetti[];
extern s16 chipShotChallenge_DigitGrp;
extern s16 chipShotChallenge_MarkGrp;
extern s16 chipShotChallenge_CupInSign;
extern s16 chipShotChallenge_OutSign;
extern s16 chipShotChallenge_Carrier;
extern Vec chipShotChallenge_HolePos;
extern const Vec chipShotChallenge_UpVec;
extern s32 D_800EB77C_minigame;
extern s16 D_800EB930_minigame;
extern s16 D_800EB932_minigame;
extern s16 D_800EBE28_minigame;
extern u8 D_800EBEB0_minigame[];
extern s16 D_800EC1B8_minigame;
extern omObjData *D_800EC1C0_minigame[];
extern omObjData *D_800EC598_minigame[];
extern u8 chipShotChallenge_FlowData[];
extern f32 chipShotChallenge_Distances[];
extern f32 chipShotChallenge_ArcAngle;
extern f32 chipShotChallenge_ArcWave;
extern f32 chipShotChallenge_BobAngle;
extern s32 chipShotChallenge_CupSoundF;
extern f32 D_800EB72C_minigame;
extern f32 chipShotChallenge_FlagHeight;
extern f32 chipShotChallenge_FlagWobble;
extern f32 chipShotChallenge_FlagWobbleSize;
extern f32 chipShotChallenge_FlagFallPhase;
extern s32 chipShotChallenge_FlagSoundF;
extern f32 chipShotChallenge_IntroCamSpeed;
extern Vec chipShotChallenge_IntroCamDir;
extern Vec chipShotChallenge_CarrierPos;
extern Vec chipShotChallenge_FlagPos;
extern u8 D_800D6A90_main;
extern s16 D_800EB934_minigame;
extern Vec chipShotChallenge_HoleNormal;
extern f32 chipShotChallenge_DecorAngles[];
extern f32 chipShotChallenge_DecorHeights[];
extern f32 chipShotChallenge_DecorRadii[];
extern f32 chipShotChallenge_DecorSpeeds[];
extern f32 chipShotChallenge_DecorPhases[];
extern s32 chipShotChallenge_LoserF[];
extern s32 chipShotChallenge_WinnerNum;
extern s32 chipShotChallenge_Closest;
extern f32 chipShotChallenge_EndCamSpeed;
extern Vec chipShotChallenge_EndCamDir;
extern s32 D_800A178C_main[][6];
extern f32 D_800EB73C_minigame;
extern s32 chipShotChallenge_CarrierWord;
extern f32 chipShotChallenge_HoleY;
extern f32 D_800D51FC_main;
extern f32 D_800D5410_main;
extern s32 chipShotChallenge_DigitGrpWord;
extern s32 chipShotChallenge_MarkGrpWord;
extern s32 chipShotChallenge_CupInSignWord;
extern s32 chipShotChallenge_OutSignWord;
extern f32 D_800EB720_minigame;
extern f32 D_800EBE2C_minigame;
extern f32 D_800EC5D8_minigame;
extern f32 chipShotChallenge_BallRollX;
extern f32 chipShotChallenge_BallRollZ;
extern s32 chipShotChallenge_OutSoundF;
extern f32 D_800EBE30_minigame[4][4];
extern f32 D_800EC240_minigame[4][4];
extern f32 chipShotChallenge_SlopeFactor;
extern f32 chipShotChallenge_ComAimError[];
extern f32 chipShotChallenge_ComPowerError[];
extern f32 chipShotChallenge_ComErrorScale[];

void MgShadowConform(s16, Vec *);
void MgFlowStateSet(s8);
void chipShotChallenge_HideResults(void);
void chipShotChallenge_ComInput(omObjData *obj, s32 *stickX, s32 *stickY, s32 *button);
double fabs(double);
ChipShotGolferWork *chipShotChallenge_InitGolfer(omObjData *obj, s32 player);
void chipShotChallenge_SpawnParticle(s16 model);
void chipShotChallenge_CheckCup(omObjData *obj, f32 x, f32 y, f32 z);
f32 chipShotChallenge_ApplyGround(omObjData *obj, Vec4f *pos);
s16 ModelRead2(s32, s32);
void MgModelVtxBufCopy(s16);
void MgPlayerHitFlagSet(omObjData *, s32, s32);
void chipShotChallenge_UpdateBall(omObjData *obj);
f32 chipShotChallenge_GetGroundHeight(Vec4f *pos, Vec *normal);
void chipShotChallenge_SetSlope(omObjData *obj, Vec *up);
void chipShotChallenge_UpdateBallShadow(omObjData *obj, f32 x, f32 y, f32 z, f32 groundY, Vec *normal);
s16 HmfAnimRead(HmfData *, s32, char *);
void HuParticleSetup(s16, s32, s32, void (*)(s16));
void chipShotChallenge_UpdateParticles(s16 model);
void espAttrSet(u16, s32);
s32 omCameraViewAdd(void);
void Hu3DGridHitListInit(void *, s32);
void MgStageObjSet(u16);
void func_800E1804_minigame(void);
void MgPhysicsInit(void);
s32 chipShotChallenge_GetStanding(s32 player);
void chipShotChallenge_InitCourse(omObjData *obj);
void chipShotChallenge_InitHud(omObjData *obj);
void chipShotChallenge_InitBall(omObjData *obj);
void chipShotChallenge_InitGolfer1(omObjData *obj);
void chipShotChallenge_InitGolfer2(omObjData *obj);
void chipShotChallenge_InitGolfer3(omObjData *obj);
void chipShotChallenge_InitGolfer4(omObjData *obj);
f32 MgDirDot(f32, f32, f32, f32);
f32 HuAngleWrap(f32);
void HuVecNormalizeCheck(Vec *);
void chipShotChallenge_SpawnConfetti(void);
u16 MgFlowTimeGet(void);
u8 MgFlowUpdate(void);
void chipShotChallenge_UpdateIntro(omObjData *obj);
void chipShotChallenge_ExitAfterFade(void);
void MgFloorSlowdownSet(omObjData *, f32);
void MgFloorGripSet(omObjData *, f32);
void MgFloorTiltScaleSet(omObjData *, f32);
void MgObjFlagSet(omObjData *, s32, s32);
void func_800E1468_minigame(omObjData *);
void func_800E147C_minigame(omObjData *);
void chipShotChallenge_UpdateCourse(omObjData *obj);
void chipShotChallenge_InitConfetti(void);
void chipShotChallenge_UpdateAimArc(omObjData *obj);
s16 HuCharTexAnimLoad(s16, s16, s16, s32);
s16 HuSprAnimDataLoad(s32);
s32 HuCharDataIdTableGet(s16, s16, s16);
void Hu3DMotionCopy(s16, s16);
void Hu3DModelHookSet(s16, s16, char *);
void Hu3DModelTPLvlSet(s16, u8);
void Hu3DModelColorChangeInit(s16);
void MgPlayerMotionRegister(omObjData *, s32, s32, s32, s32);
void chipShotChallenge_UpdateGolfer(omObjData *obj);
void Hu3DMtxRotApply(f32 *, f32, f32, f32);
void HuMtxTransF(f32 *, f32, f32, f32);
void MgObjTransSet(omObjData *, f32, f32, f32);
f32 chipShotChallenge_MoveBall(omObjData *obj, f32 x, f32 y, f32 z);
void HuVecFaceNormal(s16 *a, s16 *b, s16 *c, Vec *out);
f32 HuFaceHeightGet(f32 x, f32 y, f32 z, s16 verts[][3], s16 *face);
void Hu3DGridHitCheck(s16 model, u8 *list, void *func, Vec *pos);
s16 *Hu3DGridHitListNext(u8 *list);
void MgTriHeightGet(f32 x, f32 y, f32 z, s16 verts[][3], s16 *face, Vec *dir, Vec *out);
void MgFaceCallInsideCheck(void);
void MgObjMtxInvGet(f32 mtx[4][4], f32 inv[4][4], Vec *pos, omObjData *obj);
void MgMtxRotVec(f32 mtx[4][4], Vec *vec);
void MgMtxMultVec(f32 mtx[4][4], Vec *vec);
void MgMtxMultVecY(f32 mtx[4][4], Vec *vec);
void chipShotChallenge_OverlayMain(void);
void chipShotChallenge_ShowDistance(s16 value);
void chipShotChallenge_ShowCupIn(void);
void chipShotChallenge_ShowOut(void);

#endif
