#ifndef HIDE_AND_SNEAK_H
#define HIDE_AND_SNEAK_H

// Hide and Sneak (minigame 0x06's overlay): one seeker against three hiders. Each round the
// hiders have 5 seconds to pick one of the hiding spots with the stick, then the seeker has
// 10 seconds to walk to one of the switches and press it, which opens that switch's spot.
// Hiders found there, and hiders who picked no spot, are caught. An opened spot is out of
// play, so there is one spot fewer after each round (four at first). After at most three
// rounds: if all three hiders are caught the seeker wins 10 coins, otherwise all three
// hiders win 10 coins each.
//
// Round states (roundState): 0 reset, 1 hiders choose, 2 the curtain closes, 3 the seeker
// chooses, 4 the spot opens, 5 check the result, 6 set up the next round, 7 end.
//
// HideSneakEntry84 is used both for the three hiders and for the four hiding spots.
// gamePhase: 0 start message, 2 playing, 3 finished, 5 winner message, 6 ending.
// spotCoverMode: 1 open the chosen spot, 2 open all, 3 cover the spots still in play.
// doneFlags: bit 0 the seeker has finished its step, bit 1 the hiders have.

typedef struct HideSneakStageWork {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ Vec unk_44;
    /* 0x50 */ Vec unk_50;
    /* 0x5C */ Vec unk_5C;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ Vec unk_78;
} HideSneakStageWork; // sizeof 0x84

typedef struct HideAndSneakSlot {
    /* 0x00 */ s8 active;
    /* 0x01 */ s8 members[3];
} HideAndSneakSlot;

typedef struct HideSneakEntry84 {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 state; // hider: 0 free, 1 caught, 2 gone. Spot: texture scroll, 0 covered, -0x40 open
    /* 0x06 */ s16 motion;
    /* 0x08 */ s16 spot; // hider: chosen spot, -1 none. Spot: frames since it was fully open
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 timer;
    /* 0x0E */ s16 returnOrder;
    /* 0x10 */ s16 returning;
    /* 0x12 */ s16 paceCount;
    /* 0x14 */ s16 sfx;
    /* 0x16 */ s16 sePlayed;
    /* 0x18 */ char unk18[0x6C];
} HideSneakEntry84; // sizeof 0x84

typedef struct HideSneakPlayerState {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 runStep;
    /* 0x02 */ u8 paceDir;
    /* 0x03 */ u8 paceStep;
    /* 0x04 */ s8 spot;
    /* 0x05 */ u8 targetSpot;
} HideSneakPlayerState;

// One of the four switches. Only obj is used.
typedef struct HideAndSneakObjSlot84 {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0a */ s16 unk_0A;
    /* 0x0c */ s16 unk_0C;
    /* 0x0e */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s32 unk_18;
    /* 0x1c */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2c */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3c */ s32 unk_3C;
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ Vec unk_44;
    /* 0x50 */ Vec unk_50;
    /* 0x5c */ Vec unk_5C;
    /* 0x68 */ f32 unk_68;
    /* 0x6c */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ Vec unk_78;
} HideAndSneakObjSlot84; // sizeof 0x84

typedef struct HsCtl {
    omObjData *obj;
    s16 unk4;
    s16 motion;
} HsCtl;

typedef struct MgCamDef {
    /* 0x00 */ f32 scissor[4];
    /* 0x10 */ f32 viewport[6];
    /* 0x28 */ f32 fov;
} MgCamDef; // sizeof 0x2C

typedef struct HideSneakHud {
    /* 0x00 */ s16 sprite;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 hidden;
} HideSneakHud;

typedef struct HideSneakCpu {
    /* 0x00 */ s8 active;
    /* 0x01 */ s8 state;
    /* 0x02 */ s8 stick;
    /* 0x03 */ s8 timer;
    /* 0x04 */ s8 duration;
    /* 0x05 */ s8 turns;
    /* 0x06 */ s8 maxTurns;
    /* 0x07 */ s8 target;
} HideSneakCpu; // sizeof 0x8

// The seeker's variables, seen as one block starting at hideAndSneak_SeekerObj.
typedef struct HnsPlayerState {
    /* 0x00 */ char unk0[6];
    /* 0x06 */ s16 motion;
    /* 0x08 */ s16 walkDir;
    /* 0x0A */ s16 timer;
    /* 0x0C */ s16 cpuPress;
} HnsPlayerState;

typedef struct HnsAiState {
    /* 0x00 */ s8 state;
    /* 0x01 */ s8 runStep;
    /* 0x02 */ s8 paceDir;
    /* 0x03 */ s8 paceStep;
    /* 0x04 */ s8 spot;
    /* 0x05 */ s8 targetSpot;
} HnsAiState;

// A hider's entry, as far as pacing needs it.
typedef struct HnsAiWork {
    /* 0x00 */ char unk00[0x12];
    /* 0x12 */ s16 paceCount;
    /* 0x14 */ char unk14[0x70];
} HnsAiWork; // sizeof 0x84

typedef struct HideSneakFade {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 alpha;
} HideSneakFade; // sizeof 0x08

extern s16 hideAndSneak_IconAlpha;
extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];
extern HideSneakStageWork hideAndSneak_StageWork[50];
extern omObjData *hideAndSneak_IconObj;
extern HideAndSneakSlot hideAndSneak_SpotMembers[];
extern HideSneakEntry84 hideAndSneak_Hiders[];
extern HideSneakEntry84 hideAndSneak_Spots[];
extern s8 hideAndSneak_SpotInPlay[];
extern HideSneakPlayerState hideAndSneak_HiderAi[];
extern s32 D_800A178C_main[][6];
extern HideAndSneakObjSlot84 hideAndSneak_Switches[];
extern s16 D_800EBE28_minigame;
extern s16 D_800EC1B8_minigame;
extern s16 D_800EC280_minigame;
extern const s16 hideAndSneak_SoundFiles[];
extern s8 hideAndSneak_SpotsLeft;
extern s8 hideAndSneak_DoneFlags;
extern s8 hideAndSneak_RoundNo;
extern s8 hideAndSneak_GamePhase;
extern s8 hideAndSneak_CoverSeState;
extern s8 hideAndSneak_CaughtCount;
extern s8 hideAndSneak_LastRoundEnd;
extern s8 hideAndSneak_SpotCoverMode;
extern s16 hideAndSneak_PhaseTimer;
extern s32 hideAndSneak_CameraSet;
extern s8 hideAndSneak_RoundState;
extern s32 hideAndSneak_SpotScrollArg0[];
extern s32 hideAndSneak_SpotScrollArg1[];
extern omObjData *hideAndSneak_SeekerObj;
extern s8 hideAndSneak_SeekerPlayer;
extern u8 hideAndSneak_SeekerChar;
extern s32 hideAndSneak_CharVoiceIds[];
extern s16 hideAndSneak_SeekerMotion;
extern s16 hideAndSneak_IconFiles[];
extern s16 hideAndSneak_IconPos[][2];
extern HuSprite_Unk84_Struct *hideAndSneak_IconSprites[];
extern s16 hideAndSneak_SpotModelFiles[];
extern f32 hideAndSneak_SpotPosX[];
extern f32 hideAndSneak_SpotPosZ[];
extern MgCamDef hideAndSneak_ViewDefs[];
extern HideSneakHud hideAndSneak_Icons[];
extern s16 hideAndSneak_SwitchPosX[][4];
extern s8 hideAndSneak_CpuSeekerState;
extern u8 hideAndSneak_SwitchOrder[];
extern s8 hideAndSneak_ChosenSpot;
extern s8 hideAndSneak_HiderPlayers[];
extern s8 hideAndSneak_HiderChars[];
extern u8 D_800D6A90_main;
extern s16 hideAndSneak_BgSprite;
extern s16 hideAndSneak_BgEsprite;
extern f32 hideAndSneak_BgPosX;
extern f32 hideAndSneak_BgPosY;
extern HideSneakCpu hideAndSneak_CpuSeeker;
extern s16 hideAndSneak_StartTimer;
extern s8 hideAndSneak_CaughtOnScreen[];
extern f32 hideAndSneak_ReturnPosX[][3];
extern s8 hideAndSneak_ReturnedCount;
extern s8 hideAndSneak_ReturnOrderCount;
extern s8 hideAndSneak_CaughtOrderTbl[][3];
extern f32 hideAndSneak_CaughtPosX[];
extern f32 hideAndSneak_CaughtPosZ[];
extern s8 hideAndSneak_SpotMemberOffsets[][3];
extern s8 hideAndSneak_CaughtOrderNo;
extern s8 (*hideAndSneak_RunFrom0Funcs[])(omObjData *);
extern s8 (*hideAndSneak_RunFrom1Funcs[])(omObjData *);
extern s8 (*hideAndSneak_RunFrom2Funcs[])(omObjData *);
extern s8 (*hideAndSneak_RunFrom3Funcs[])(omObjData *);
extern s16 hideAndSneak_SwitchPictureFiles[];

void hideAndSneak_ObjectSetup(void);
void hideAndSneak_ExitWait(omObjData *obj);
void hideAndSneak_StageInit(omObjData *obj);
void hideAndSneak_IconInit(omObjData *obj);
void HuMtxTransF(f32 *mtx, f32 x, f32 y, f32 z);
void hideAndSneak_HiderUpdate(omObjData *obj);
void hideAndSneak_SwitchInit(omObjData *obj);
void hideAndSneak_GameInit(omObjData *obj);
void hideAndSneak_QuitCheck(omObjData *obj);
void hideAndSneak_ViewInit(void);
void hideAndSneak_StageWorkClear(void);
f32 hideAndSneak_AngleAdd(f32 angle, f32 delta);
void hideAndSneak_SpotInit(omObjData *obj);
void hideAndSneak_SeekerCreate(void);
void hideAndSneak_HidersCreate(void);
void hideAndSneak_CameraInit(void);
void hideAndSneak_GameMain(omObjData *obj);
void Hu3DModelObjTexScrollSet(s16, s32, f32, s32, s32, s32, s32);
void hideAndSneak_SeekerInit(omObjData *obj);
void CharVoicePlay(s32);
void hideAndSneak_IconDraw(Gfx **gfxp, s32 unused1, s32 unused2);
void hideAndSneak_SpotUpdate(omObjData *obj);
void espAttrSet(u16, s32);
void hideAndSneak_SeekerUpdate(omObjData *obj);
void hideAndSneak_RoundUpdate(void);
s8 hideAndSneak_CpuSeekerStick(omObjData *obj);
void hideAndSneak_StepSe(omObjData *obj);
s8 hideAndSneak_SpotRandomGet(omObjData *obj);
void hideAndSneak_OverlayMain(void);
s32 hideAndSneak_RandScale(s32 limit);
void hideAndSneak_PadClear(s32 player);
Gfx **hideAndSneak_DrawModeOpaqueSet(Gfx **gfxp);
Gfx **hideAndSneak_DrawModeXluSet(Gfx **gfxp);
Gfx **hideAndSneak_DrawAlphaSet(Gfx **gfx, u8 alpha);
void hideAndSneak_DebugZoomRotPrint(f32 x0, f32 z0, f32 x1, f32 z1);
void hideAndSneak_DebugCameraMove(s32 contNo);
s32 hideAndSneak_Rand(s32 limit);
void hideAndSneak_MotionSet(omObjData *obj, u16 motion, s16 attr);
void hideAndSneak_MotionShift(omObjData *obj, u16 motion, s16 start, s16 end, s16 attr);
s8 hideAndSneak_TurnToward(omObjData *obj, f32 target);
void hideAndSneak_StageWait(void);
void hideAndSneak_StageCreate(void);
void hideAndSneak_SeekerMotionSet(omObjData *obj, s8 motion);
void hideAndSneak_HiderCoverCheck(omObjData *obj);
void hideAndSneak_HiderMotionSet(omObjData *obj, s8 motion);
s32 hideAndSneak_HiderRun0To1(omObjData *obj);
s32 hideAndSneak_HiderRun1To0(omObjData *obj);
s32 hideAndSneak_HiderRun0To2(omObjData *obj);
s32 hideAndSneak_HiderRun2To0(omObjData *obj);
s32 hideAndSneak_HiderRun0To3(omObjData *obj);
s32 hideAndSneak_HiderRun3To0(omObjData *obj);
s32 hideAndSneak_HiderRun1To2(omObjData *obj);
s32 hideAndSneak_HiderRun2To1(omObjData *obj);
s32 hideAndSneak_HiderRun1To3(omObjData *obj);
s32 hideAndSneak_HiderRun3To1(omObjData *obj);
s32 hideAndSneak_HiderRun2To3(omObjData *obj);
s32 hideAndSneak_HiderRun3To2(omObjData *obj);
s32 hideAndSneak_HiderRunStay(void);
void hideAndSneak_HiderWander(omObjData *obj);
void hideAndSneak_SpotMembersClear(void);
void hideAndSneak_SpotMembersSet(void);
void hideAndSneak_HiderSpotChoose(omObjData *obj);
void hideAndSneak_HiderReturn(omObjData *obj);
s8 hideAndSneak_HiderCaughtRun(omObjData *obj);
void hideAndSneak_HiderInit(omObjData *obj);
void hideAndSneak_SpotScrollApply(omObjData *obj);
s8 hideAndSneak_SpotsCoveredCheck(void);
s8 hideAndSneak_SpotsOpenCheck(void);
void hideAndSneak_SpotsCreate(void);
void hideAndSneak_IconFadeIn(void);
void hideAndSneak_IconFadeReset(void);
void hideAndSneak_IconWait(void);
void hideAndSneak_IconsCreate(void);
void hideAndSneak_SwitchesShuffle(void);
void hideAndSneak_SwitchUpdate(omObjData *obj);
void hideAndSneak_SwitchesCreate(void);
void hideAndSneak_Exit(void);
void hideAndSneak_Stub(void);

#endif
