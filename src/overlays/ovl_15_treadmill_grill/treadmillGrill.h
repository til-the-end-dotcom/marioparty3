#ifndef TREADMILLGRILL_H
#define TREADMILLGRILL_H

// Treadmill Grill (overlay treadmill_grill).
//
// Four players stand on four belts side by side. The belts change speed at random and carry
// the players. Three fireballs with eyes (model c201) also ride the belts, and
// touching one puts a player out. The last player left wins 10 coins. If none or more than
// one is left at the end, nobody wins.
//
// CheckPlayerOut also puts a player out when they land on the ground below the belts
// (floorBox 0, the flat floor set up with the camera object; the belts are floorBox 1).
//
// Twice during the game the belts stop and the whole stage gets narrower.
//
// Lanes 0 to 3 are chosen by z, from 150 down in steps of 300.
//
// treadmillGrill_ComAction values: 2 keep away from a fireball, 4 and 8 get back from an
// edge (x and z), 0x10 go for another player, 0x20 jump.
//
// MgFlowData (treadmillGrill_FlowData) fields used: 0x06 resultType, 0x18 winner.
//
// Unnamed shared functions used (meanings inferred from use):
//   func_8001Cxxx_main  model flags and motions (flag 4 hides a model)
//   func_800E1xxx_minigame  object shape, collision and gravity settings
//   func_800E5xxx_minigame  register and play player motions
//   MgFlowStateGet / MgFlowStateSet (func_800E6E8C/6F0C_minigame)  minigame phase

typedef struct TreadmillExtra {
    /* 0x00 */ char unk00[0x3C];
    /* 0x3C */ f32 rotY;
} TreadmillExtra;

typedef struct TreadmillVert {
    /* 0x00 */ s16 x;
    /* 0x02 */ char unk02[6];
    /* 0x08 */ s16 texS;
    /* 0x0A */ char unk0A[6];
} TreadmillVert; // sizeof 0x10

typedef struct TreadmillVertGroup {
    /* 0x00 */ u8 count;
    /* 0x01 */ char unk01;
    /* 0x02 */ s8 kind;
    /* 0x03 */ char unk03;
    /* 0x04 */ s16 vert[10];
} TreadmillVertGroup; // sizeof 0x18

typedef struct TreadmillHmfView {
    /* 0x00 */ char unk00[0x1A];
    /* 0x1A */ s16 groupCount;
    /* 0x1C */ char unk1C[0x24];
    /* 0x40 */ TreadmillVert *verts;
    /* 0x44 */ TreadmillVert *drawVerts[3];
    /* 0x50 */ char unk50[0x60];
    /* 0xB0 */ TreadmillVertGroup *groups;
} TreadmillHmfView;

typedef struct TGPlayerWork {
    /* 0x00 */ char pad00[0x38];
    /* 0x38 */ f32 fallPhase;
    /* 0x3C */ f32 dir;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char pad44[4];
    /* 0x48 */ f32 radius;
    /* 0x4C */ char pad4C[4];
    /* 0x50 */ u16 flags;
    /* 0x52 */ char pad52[1];
    /* 0x53 */ s8 floorBox; // stage box stood on, -1 none
    /* 0x54 */ char pad54[3];
    /* 0x57 */ s8 pad;
    /* 0x58 */ char pad58[1];
    /* 0x59 */ s8 player;
    /* 0x5A */ char pad5A[6];
    /* 0x60 */ f32 camDir;
} TGPlayerWork;

typedef struct TGStageBounds {
    /* 0x00 */ char pad00[0x14];
    /* 0x14 */ f32 floorY;
    /* 0x18 */ char pad18[0x88];
    /* 0xA0 */ f32 minX;
    /* 0xA4 */ f32 minZ;
    /* 0xA8 */ f32 maxX;
    /* 0xAC */ f32 maxZ;
} TGStageBounds;

typedef struct TreadmillRimWork {
    /* 0x00 */ char pad00[0x34];
    /* 0x34 */ f32 unused34;
    /* 0x38 */ char pad38[4];
    /* 0x3C */ f32 unused3C;
    /* 0x40 */ s32 unused40;
    /* 0x44 */ f32 unused44;
    /* 0x48 */ f32 unused48;
    /* 0x4C */ char pad4C[4];
    /* 0x50 */ u16 unused50;
    /* 0x52 */ s8 unused52;
    /* 0x53 */ char pad53[1];
    /* 0x54 */ s8 unused54;
    /* 0x55 */ char pad55[1];
    /* 0x56 */ u16 index;
    /* 0x58 */ char pad58[0x1C];
    /* 0x74 */ f32 unused74;
    /* 0x78 */ s32 unused78;
    /* 0x7C */ s32 unused7C;
    /* 0x80 */ char pad80[4];
    /* 0x84 */ s32 unused84[9];
    /* 0xA8 */ char padA8[4];
} TreadmillRimWork; // sizeof 0xAC

typedef struct TreadmillCameraWork {
    /* 0x00 */ char pad00[3];
    /* 0x03 */ s8 unused03;
    /* 0x04 */ s8 unused04;
    /* 0x05 */ char pad05[0xAF];
} TreadmillCameraWork; // sizeof 0xB4

typedef struct TreadmillMotion {
    /* 0x00 */ char unk00[0x14];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ char unk18[0x20];
    /* 0x38 */ f32 unk38;
} TreadmillMotion;

typedef struct TreadmillStageWork {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ u8 unused03;
    /* 0x04 */ u8 unused04;
    /* 0x05 */ char unk05[0xAF];
} TreadmillStageWork; // sizeof 0xB4

typedef struct TreadmillPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
} TreadmillPos; // sizeof 8

extern s32 D_800A178C_main[][6];
extern s32 D_800A1790_main[][6];
extern Vec treadmillGrill_StartPositions[];
extern f32 treadmillGrill_UnusedAccel[];
extern f32 treadmillGrill_BeltSpeed[];
extern f32 treadmillGrill_BeltAccel[];
extern s32 treadmillGrill_ShrinkTimer;
extern s32 treadmillGrill_SpeedTimer;
extern s32 treadmillGrill_AccelFrames;
extern s32 treadmillGrill_ShrinkWait;
extern s32 treadmillGrill_ShrinkNum;
extern omObjData *D_800EC1C0_minigame[];
extern f32 treadmillGrill_RimPhase;
extern Vec treadmillGrill_RimPositions[];
extern f32 treadmillGrill_Widths[];
extern f32 treadmillGrill_PrevWidths[];
extern s32 treadmillGrill_BeltSounds[];
extern f32 treadmillGrill_SpeedTbl[];
extern s16 treadmillGrill_PitchTbl[];
extern f32 D_800EB73C_minigame;
extern s32 D_800EB77C_minigame;
extern s16 D_800EB930_minigame;
extern s16 D_800EB932_minigame;
extern s16 D_800EBE28_minigame;
extern omObjData *D_800EBE70_minigame[];
extern u8 D_800D2008_main;
extern f32 treadmillGrill_RimScales[];
extern s32 treadmillGrill_RimSoundF[];
extern u8 D_800EBEB0_minigame[];
extern s16 D_800EC1B8_minigame;
extern omObjData *D_800EC598_minigame[];
extern MgFlowData treadmillGrill_FlowData;
extern u8 treadmillGrill_OutF[];
extern Vec treadmillGrill_FireballPos[];
extern s32 treadmillGrill_FireballOffF[];
extern f32 treadmillGrill_ComStickScale[];
extern s32 treadmillGrill_ComAction[];
extern s32 treadmillGrill_ComChance[];
extern s32 treadmillGrill_ComTimer[];
extern s32 treadmillGrill_ComStick[][2];
extern s32 treadmillGrill_ComSaveHeld;
extern s32 treadmillGrill_ComSavePressed;
extern s32 treadmillGrill_ComSaveStickX;
extern s32 treadmillGrill_ComSaveStickY;
extern f32 D_800D51FC_main;
extern f32 D_800D5410_main;
extern u8 D_800D6A90_main;
extern s16 D_800EB934_minigame;
extern f32 D_800EB744_minigame;
extern s32 treadmillGrill_NextModel;
extern s32 treadmillGrill_RimNum;
extern f32 treadmillGrill_RollerX1;
extern f32 treadmillGrill_RollerX2;
extern s16 treadmillGrill_FireballModels[];
extern Vec treadmillGrill_RimPath[];
extern f32 treadmillGrill_WidthScale;
extern f32 treadmillGrill_BeltScroll[];
extern f32 treadmillGrill_PulseAngle;
extern const char treadmillGrill_EyesPartName[];
extern s16 treadmillGrill_DustModel;
extern f32 D_800EB748_minigame;
extern f32 D_800EB774_minigame;
extern s32 treadmillGrill_LandCount[];
extern s32 treadmillGrill_DustFrames[][4];
extern f32 treadmillGrill_DustScales[];
extern TreadmillPos treadmillGrill_FireballLoopPos[];
extern f32 treadmillGrill_FireballHeading[];
extern f32 treadmillGrill_FireballTurn[];
extern f32 treadmillGrill_FireballSpeed[];
extern s32 treadmillGrill_FireballTimer[];

void treadmillGrill_InitPlayer(omObjData *obj, s32 dirFile, s32 modelFile, s32 playerNo, f32 x, f32 y, f32 z);
u8 MgFlowStateGet(void);
void treadmillGrill_SetRimPositions(omObjData *obj);
s32 omCameraViewAdd(void);
void Hu3DGridHitListInit(void *, s32);
void MgStageObjSet(u16);
void MgPhysicsInit(void);
void treadmillGrill_InitCamera(omObjData *obj);
void treadmillGrill_InitStage(omObjData *obj);
void treadmillGrill_InitPlayer1(omObjData *obj);
void treadmillGrill_InitPlayer2(omObjData *obj);
void treadmillGrill_InitPlayer3(omObjData *obj);
void treadmillGrill_InitPlayer4(omObjData *obj);
void treadmillGrill_LoadFireballModels(void);
void treadmillGrill_InitRimObj(omObjData *obj);
s32 treadmillGrill_GetLaneAt(f32 x, f32 z);
f32 MgDirDot(f32 ax, f32 az, f32 bx, f32 bz);
void HuVecNormalizeCheck(Vec *);
s16 HmfAnimRead(HmfData *, s32, char *);
void CharVoicePlay(s32);
void MgFloorSlowdownSet(omObjData *, f32);
void MgFloorGripSet(omObjData *, f32);
void MgFloorTiltScaleSet(omObjData *, f32);
void MgObjBoxSet(omObjData *, f32, f32, f32, f32, f32);
void MgObjBoxWallSet(omObjData *, f32, f32, f32, f32, f32, f32);
void func_800E147C_minigame(omObjData *);
void MgPlayerHitFlagSet(omObjData *, s32, s32);
s32 MgPlayerMotionForce(omObjData *, u16);
u16 MgFlowTimeGet(void);
void MgFlowStateSet(s32);
void treadmillGrill_UpdateJudge(omObjData *obj);
void treadmillGrill_UpdateRimObj(omObjData *obj);
void treadmillGrill_ScaleBeltTexture(omObjData *obj);
void *HuMemAllocTag(s32 size, s16 tag);
void Hu3DModelTexScrollSet(s16, f32, f32, s32, s32);
void treadmillGrill_PickBeltSpeeds(void);
void treadmillGrill_StartShrink(void);
void treadmillGrill_ShrinkStage(omObjData *obj);
void treadmillGrill_AccelerateBelts(omObjData *obj);
void treadmillGrill_SetBeltWidth(omObjData *obj);
void treadmillGrill_UpdateFireballs(omObjData *obj);
s32 treadmillGrill_GetLaneByZ(f32 z);
TreadmillMotion *Hu3DModelObjGroupGet(s16, char *);
void HuMtxRotXYZF(f32 *, f32, f32, f32);
void Hu3DMotionTrackOff(s16, s32, char *, s32, s32);
void MgObjScaleSet(omObjData *, f32, f32, f32);
void treadmillGrill_UpdateStage(omObjData *obj);
void MgPlayerMotionParamSet(void *, s32, void *);
void treadmillGrill_CheckPlayerOut(omObjData *obj);
void treadmillGrill_UpdatePlayerFall(omObjData *obj, f32 *x, f32 *y, f32 *z);
void treadmillGrill_UpdateComInput(omObjData *obj);
void treadmillGrill_UpdateDust(omObjData *obj, f32 x, f32 y, f32 z);
f32 HuAngleWrap(f32);
void treadmillGrill_OverlayMain(void);
void treadmillGrill_ExitAfterFade(void);
void treadmillGrill_UpdateIntro(omObjData *obj);
void treadmillGrill_ShrinkFireballs(omObjData *obj);
s32 treadmillGrill_ReturnTrue(void);
void treadmillGrill_EmptyLaneHook(omObjData *obj, s32 lane);
f32 treadmillGrill_UpdateWander(s32 i, omObjData *obj);

#endif
