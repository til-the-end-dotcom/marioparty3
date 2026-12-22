#ifndef MERRYGOCHOMP_H
#define MERRYGOCHOMP_H

// Merry-Go-Chomp (overlay merry_go_chomp).
//
// The players take turns to jump from their start spots onto a free seat of a spinning
// ride: a person presses A when the wanted seat comes round. The ride spins up, then slows
// to a stop, and whoever stopped on the side facing the Chomp is caught and put in the
// cage. If that side is empty, the ride turns on by one to a few seats and stops again.
// The others climb back to their start spots and the next round uses a ride with one seat
// less: five, then four, then three. After three rounds one player is left.
//
// This is a battle minigame, so bonusCoin holds the final place (0 is first): 3, 2 and 1 for the
// players caught in rounds one to three, and 0 for the one who is left.
//
// Phases (merryGoChomp_Phase): 0 new round, 1 a player chooses a seat, 2 jump, 3 spin up,
// 4 and 8 slow down and stop, 5 catch, 6 nobody caught, 7 spin up again, 9 climb back,
// 10 game over. Nothing sets phase 8.
//
// All objects share one array of 50 work slots (merryGoChomp_Slots), and each kind of
// object reads its slot through its own struct. Slots 5 to 8 are the players, 10 the
// Chomp, 15 the scenery with the cage, 25 the ride and 30 the bite effect.
//
// Unnamed shared functions used (meanings inferred from use):
//   func_8001Cxxx_main  model flags and motions (flag 4 hides a model)
//   func_8000Bxxx_main  models and sprites
//   GMesTimerValueSet  shows a countdown number, GMesTimerEnd hides it

typedef struct MerryGoChompChompWork {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 step;
    /* 0x06 */ s16 motion;
    /* 0x08 */ s16 catchStep;
    /* 0x0A */ s16 catchTimer;
    /* 0x0C */ s16 wanderSpot;
    /* 0x0E */ s16 restTimer;
    /* 0x10 */ s16 postStep;
    /* 0x12 */ char unk12[6];
    /* 0x18 */ f32 moveX;
    /* 0x1C */ f32 moveZ;
    /* 0x20 */ f32 targetX;
    /* 0x24 */ f32 targetZ;
    /* 0x28 */ f32 heading;
    /* 0x2C */ f32 moveSpeed;
    /* 0x30 */ f32 prevRotY;
    /* 0x34 */ f32 swayStep;
    /* 0x38 */ f32 unused38;
} MerryGoChompChompWork;

typedef struct MerryGoChompSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 outState;
    /* 0x06 */ s16 motion;
    /* 0x08 */ s16 ridingF;
    /* 0x0A */ s16 seat;
    /* 0x0C */ s16 comSeat;
    /* 0x0E */ s16 bonusCoin;
    /* 0x10 */ s16 unused10;
    /* 0x12 */ s16 unused12;
    /* 0x14 */ s16 unused14;
    /* 0x16 */ s16 unused16;
    /* 0x18 */ s32 unused18;
    /* 0x1C */ s32 unused1C;
    /* 0x20 */ s32 unused20;
    /* 0x24 */ s32 unused24;
    /* 0x28 */ s32 unused28;
    /* 0x2C */ s32 unused2C;
    /* 0x30 */ s32 unused30;
    /* 0x34 */ s32 unused34;
    /* 0x38 */ s32 unused38;
    /* 0x3C */ s32 unused3C;
    /* 0x40 */ s16 unused40;
    /* 0x42 */ s16 unused42;
    /* 0x44 */ Vec doorPos;
    /* 0x50 */ Vec unused50;
    /* 0x5C */ Vec unused5C;
    /* 0x68 */ f32 unused68;
    /* 0x6C */ f32 unused6C;
    /* 0x70 */ f32 unused70;
    /* 0x74 */ f32 unused74;
    /* 0x78 */ Vec unused78;
} MerryGoChompSlot; // sizeof 0x84

typedef struct MerryGoChompWalk {
    /* 0x00 */ f32 stepX;
    /* 0x04 */ f32 stepZ;
    /* 0x08 */ f32 rotY;
    /* 0x0C */ f32 angle;
    /* 0x10 */ f32 speed;
    /* 0x14 */ f32 posX;
    /* 0x18 */ f32 posZ;
    /* 0x1C */ s8 state;
    /* 0x1D */ s8 jumpFrame;
    /* 0x1E */ s8 pushedTimer;
    /* 0x1F */ s8 jumpingF;
    /* 0x20 */ s8 side;
    /* 0x21 */ char unk21[3];
} MerryGoChompWalk; // sizeof 0x24

typedef struct MerryGoChompPlayer {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 outState;
    /* 0x06 */ s16 motion;
    /* 0x08 */ s16 ridingF;
    /* 0x0A */ s16 seat;
    /* 0x0C */ s16 comSeat;
    /* 0x0E */ s16 bonusCoin;
    /* 0x10 */ char unk10[4];
    /* 0x14 */ s16 se;
    /* 0x16 */ char unk16[2];
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 radius;
    /* 0x20 */ f32 shadowY;
    /* 0x24 */ f32 scale;
    /* 0x28 */ char unk28[0x5C];
} MerryGoChompPlayer; // sizeof 0x84

typedef struct MerryGoChompMotionView {
    omObjData *obj;
    s16 outState;
    s16 motion;
} MerryGoChompMotionView;

typedef struct MerryGoChompLink {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
} MerryGoChompLink;

typedef struct MerryGoChompView {
    /* 0x00 */ f32 scissor[4];
    /* 0x10 */ f32 viewport[6];
    /* 0x28 */ f32 fov;
} MerryGoChompView; // sizeof 0x2C

// The ride's view of its slot.
typedef struct MerryGoChompRideView {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 modelNo;
    /* 0x06 */ s16 risingF;
    /* 0x08 */ s16 soundStep;
} MerryGoChompRideView;

extern s16 D_800EBE28_minigame;
extern s16 D_800EC1B8_minigame;
extern s16 D_800EC280_minigame;
extern const s16 merryGoChomp_SharedFileList[];
extern HuSprite_Unk84_Struct *merryGoChomp_BackImage;
extern s16 merryGoChomp_BackSpriteFile;
extern u16 merryGoChomp_BackSprite;
extern f32 merryGoChomp_BackX;
extern f32 merryGoChomp_BackY;
extern s8 merryGoChomp_SeatOwners[];
extern s16 merryGoChomp_SpinSe2;
extern s8 merryGoChomp_SpinSeRound;
extern f32 merryGoChomp_StopAngles[2];
extern s8 merryGoChomp_SeatFreeF[5];
extern s16 merryGoChomp_SpinSe;
extern s16 merryGoChomp_UnusedPitch;
extern f32 merryGoChomp_SpinSpeed;
extern s8 merryGoChomp_StopSeats;
extern s16 merryGoChomp_SpinPitch;
extern s8 merryGoChomp_DoneFlags;
extern s8 merryGoChomp_Turn;
extern s8 merryGoChomp_JumpHeights[];
extern f32 merryGoChomp_CageSpotX[];
extern f32 merryGoChomp_CageSpotZ[];
extern s16 merryGoChomp_WanderX[];
extern s16 merryGoChomp_WanderZ[];
extern s8 merryGoChomp_Phase;
extern s16 merryGoChomp_Timer;
extern s8 merryGoChomp_JudgeStep;
extern omObjData *merryGoChomp_Winner;
extern s16 merryGoChomp_MusicDelayTimer;
extern s8 merryGoChomp_Round;
extern s8 merryGoChomp_CaughtPlayerNo;
extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];
extern MerryGoChompSlot merryGoChomp_Slots[50];
extern omObjData *merryGoChomp_SceneryObj;
extern omObjData *merryGoChomp_RideObj;
extern omObjData *merryGoChomp_ChompObj;
extern omObjData *merryGoChomp_BiteEffectObj;
extern MerryGoChompWalk merryGoChomp_Walks[];
extern f32 merryGoChomp_CageDoorY;
extern f32 merryGoChomp_CageDoorZ;
extern s16 merryGoChomp_RideModelNo;
extern MerryGoChompPlayer merryGoChomp_Players[];
extern s32 merryGoChomp_CharSoundBanks[];
extern f32 merryGoChomp_SeatAngles[][5];
extern f32 merryGoChomp_JumpShadowScales[];
extern f32 merryGoChomp_StartSpotX[];
extern f32 merryGoChomp_StartSpotZ[];
extern s8 merryGoChomp_ClimbedCount;
extern s32 D_800A178C_main[][6];
extern MerryGoChompLink merryGoChomp_ChainPostPos;
extern MerryGoChompLink merryGoChomp_ChainLinks[];
extern s32 merryGoChomp_CameraSetF;
extern MerryGoChompView merryGoChomp_Views[];

void merryGoChomp_InitGame(omObjData *obj);
void merryGoChomp_CreateViews(void);
void merryGoChomp_DrawBackground(Gfx **gfxp, s32 unused1, s32 unused2);
void merryGoChomp_BackgroundIdle(void);
void merryGoChomp_SeparatePlayers(void);
void merryGoChomp_GetStepToward(f32 x0, f32 z0, f32 x1, f32 z1, f32 *outX, f32 *outZ, f32 *outRot, f32 max);
s8 merryGoChomp_TurnToward(omObjData *obj, f32 target);
void merryGoChomp_SetPlayerMotion(omObjData *obj, s8 motion);
void merryGoChomp_GetWalkStep(omObjData *obj, f32 *x, f32 *z, f32 s);
void merryGoChomp_UpdateChain(omObjData *obj);
void merryGoChomp_Start(void);
void merryGoChomp_WaitFadeOut(omObjData *obj);
void merryGoChomp_InitScenery(omObjData *obj);
void merryGoChomp_InitRide(omObjData *obj);
void merryGoChomp_InitChomp(omObjData *obj);
void merryGoChomp_InitBiteEffect(omObjData *obj);
void merryGoChomp_InitBackground(omObjData *obj);
void merryGoChomp_InitPlayer(omObjData *obj);
void merryGoChomp_UpdateRide(omObjData *obj);
void CharVoicePlay(s32);
void HuMtxTransF(f32 (*)[4], f32, f32, f32);
void merryGoChomp_UpdatePlayer(omObjData *obj);
s8 merryGoChomp_FindCaughtPlayer(void);
void merryGoChomp_CreatePlayers(void);
void merryGoChomp_UpdateJudge(omObjData *obj);
void merryGoChomp_OverlayMain(void);
f32 merryGoChomp_AddAngle(f32 angle, f32 delta);
s32 merryGoChomp_RandomScaled(s32 max);
void merryGoChomp_ClearSlots(void);
void merryGoChomp_ClearPadInput(s32 playerNo);
void merryGoChomp_PrintCameraFit(f32 x0, f32 z0, f32 x1, f32 z1);
s32 merryGoChomp_RandomInt(s32 max);
void merryGoChomp_SetMotion(omObjData *obj, u16 motion, s16 attr);
void merryGoChomp_BlendMotion(omObjData *obj, u16 motion, s16 start, s16 end, s16 attr);
void merryGoChomp_CreateBackground(void);
void merryGoChomp_SceneryIdle(void);
void merryGoChomp_CreateScenery(void);
void merryGoChomp_CreateRide(void);
void merryGoChomp_PlayStepSound(omObjData *obj);
s32 merryGoChomp_TryTakeSeat(omObjData *obj);
void merryGoChomp_StartJump(omObjData *obj);
void merryGoChomp_StepPlayer(omObjData *obj);
void merryGoChomp_UpdateClimbBack(omObjData *obj);
void merryGoChomp_SetBonusCoins(void);
void merryGoChomp_UpdateChomp(omObjData *obj);
void merryGoChomp_CreateChomp(void);
void merryGoChomp_BiteEffectIdle(void);
void merryGoChomp_CreateBiteEffect(void);
void merryGoChomp_UpdateRound(void);
void merryGoChomp_InitCameraViews(void);
void merryGoChomp_Exit(void);
void merryGoChomp_WatchPracticeEnd(omObjData *obj);
void merryGoChomp_UnusedStub(void);

#endif
