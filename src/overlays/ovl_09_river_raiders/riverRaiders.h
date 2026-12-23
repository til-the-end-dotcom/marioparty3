#ifndef RIVERRAIDERS_H
#define RIVERRAIDERS_H

// River Raiders (overlay river_raiders). 1 against 3.
//
// The lone player drives a boat that pulls the other three on ropes down a river. Coins
// float toward them, worth 1, and bigger pickups worth 5. Running into an obstacle stuns
// the player for a moment. The ropes keep each of the three within their own range around
// the boat, and the three push each other aside. Each side keeps its own coin count and
// every player gets their side's count. A round lasts 30 seconds.
//
// The driver is rider slot 3. Slots 0 to 2 are the three on the ropes, and their lane is
// the object's work[2].
//
// Phases (riverRaiders_Phase): 0 setup, 1 start message, 2 play, 3 finish message,
// 4 wait for the items to leave, 5 result, 10 leave.
//
// Unnamed shared functions used (meanings inferred from use):
//   func_8001Cxxx_main  model flags and motions (flag 4 hides a model)
//   func_8000Bxxx_main  models and sprites (8000BB54 shows a sprite, 8000BB94 hides it)
//   GMesTimerValueSet  shows a countdown number, GMesTimerEnd hides it

typedef struct RiverRaidersSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk04[0x3C];
    /* 0x40 */ s16 spriteFile;
    /* 0x42 */ u16 sprite;
    /* 0x44 */ Vec pos;
    /* 0x50 */ char unk50[0x34];
} RiverRaidersSlot; // sizeof 0x84

typedef struct RiverRaidersFullSlot {
    omObjData *obj;
    s16 shorts[10];
    s32 ints[10];
    s16 spriteFile;
    s16 sprite;
    Vec value44;
    Vec value50;
    Vec value5C;
    f32 value68;
    f32 value6C;
    f32 value70;
    f32 value74;
    Vec value78;
} RiverRaidersFullSlot;

typedef struct RiverRaidersInputView {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 steer;
    /* 0x06 */ s16 stunTimer;
} RiverRaidersInputView;

typedef struct RiverRaidersView {
    /* 0x00 */ f32 scissor[4];
    /* 0x10 */ f32 viewport[6];
    /* 0x28 */ f32 fov;
} RiverRaidersView; // sizeof 0x2C

typedef struct RiverRaidersWaterView {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk04[0x14];
    /* 0x18 */ f32 scroll;
} RiverRaidersWaterView;

// steer: 0 none, 1 toward negative X, 2 toward positive X.
// pose (riders): 0 straight, 1 steering to positive X, 2 to negative X, 3 stunned. The driver
// only uses 0 (normal) and 1 (stunned).
typedef struct RiverRaidersRider {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 steer;
    /* 0x06 */ s16 stunTimer;
    /* 0x08 */ s16 pose;
    /* 0x0A */ s16 comCooldown;
    /* 0x0C */ s16 driftTimer;
    /* 0x0E */ s16 hopDelay;
    /* 0x10 */ s16 unused10;
    /* 0x12 */ s16 reach;
    /* 0x14 */ char pad14[2];
    /* 0x16 */ s16 cheeredF;
    /* 0x18 */ f32 speedX;
    /* 0x1C */ f32 jumpSpeed;
    /* 0x20 */ char pad20[0x20];
    /* 0x40 */ s16 faceFile;
    /* 0x42 */ s16 faceSprite;
    /* 0x44 */ char pad44[0x40];
} RiverRaidersRider; /* size 0x84 */

// A floating item: a coin, a big pickup or an obstacle. Same size as a rider.
// state: 0 not in play, 1 floating. An obstacle that has been run into goes 2, 3 (start the
// breaking motion), 4 (breaking and fading).
typedef struct RiverRaidersItem {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 state;
    /* 0x06 */ s16 avoidingF;
    /* 0x08 */ s16 avoidDir;
    /* 0x0A */ s16 blockedF;
    /* 0x0C */ s16 bobDir;
    /* 0x0E */ s16 bobTimer;
    /* 0x10 */ s16 alpha;
    /* 0x12 */ char unused12[0x72];
} RiverRaidersItem; // sizeof 0x84

typedef struct RiverRaidersActors {
    /* 0x000 */ RiverRaidersRider riders[4];
    /* 0x210 */ RiverRaidersItem items[30];
} RiverRaidersActors;

typedef struct RiverRaidersDriverView {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 steer;
    /* 0x06 */ s16 stunTimer;
    /* 0x08 */ s16 pose;
    /* 0x0A */ char unk0A[0xE];
    /* 0x18 */ f32 speedX;
} RiverRaidersDriverView;

typedef struct RiverRaidersSprModel {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 motionNo;
    /* 0x04 */ char unk04[0x20];
} RiverRaidersSprModel; // sizeof 0x24

extern u8 riverRaiders_Phase;
extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];
extern omObjData *riverRaiders_WaterObj;
extern RiverRaidersSlot riverRaiders_Slots[];
extern RiverRaidersSlot riverRaiders_RopeSlots[];
extern s32 riverRaiders_RiverFiles[];
extern f32 riverRaiders_RiverStartZ[];
extern s32 riverRaiders_WaterScroll;
extern u8 riverRaiders_WaterTextureSize[];
extern omObjData *riverRaiders_DriverObj;
extern s16 D_800EC1B8_minigame;
extern u16 D_800EC280_minigame;
extern s16 D_800EBE28_minigame;
extern const s16 riverRaiders_SharedFileList[];
extern RiverRaidersView riverRaiders_Views[];
extern s16 riverRaiders_Timer;
extern u8 riverRaiders_DriverCoins;
extern u8 riverRaiders_RiderCoins;
extern f32 riverRaiders_RopeRanges[3][2];
extern f32 riverRaiders_TurnAngles[];
extern s16 riverRaiders_DriftDir;
extern s16 riverRaiders_HopDelay;
extern s16 riverRaiders_EngineSeHandle;
extern s16 riverRaiders_PickupEffect;
extern s8 riverRaiders_DriverSignal;
extern s8 riverRaiders_ObstacleCount;
extern s8 riverRaiders_CoinCount;
extern s16 riverRaiders_BigPickupSide;
extern s8 riverRaiders_TakenLaneCount;
extern s16 riverRaiders_BreakMotionLength;
extern s16 riverRaiders_RiverSeHandle;
extern s8 riverRaiders_TakenLanes[];
extern s8 riverRaiders_BigPickupCount;
extern f32 riverRaiders_ScorePos[][2];
extern u8 D_800D6A90_main;
extern RiverRaidersActors riverRaiders_Actors;
extern f32 riverRaiders_RopeEndOffsets[4][3][16];
extern s16 riverRaiders_DriverSteer;
extern f32 riverRaiders_BoatTurnAngle[];
extern s16 riverRaiders_EnginePitch;
extern s16 riverRaiders_EngineSe;
extern s32 D_800A178C_main[][6];
extern s32 riverRaiders_FaceFiles[];
extern s16 riverRaiders_DriverFaceFile;
extern s16 riverRaiders_DriverFaceSprite;
extern s16 riverRaiders_Contacts[3][5];
extern f32 riverRaiders_RiderFacePos[][2];
extern s16 riverRaiders_CoinSe;
extern s16 riverRaiders_BigPickupSe;
extern s16 riverRaiders_HitSe;
extern RiverRaidersSprModel *D_800CBB60_main;

void riverRaiders_Start(void);
void riverRaiders_ComSteerDriver(s32 objAddr);
void riverRaiders_ComSteerRider(s32 objAddr);
void riverRaiders_WaitFadeOut(omObjData *obj);
void riverRaiders_InitWater(omObjData *obj);
void riverRaiders_InitRiverPiece(omObjData *obj);
void riverRaiders_InitRope(omObjData *obj);
void riverRaiders_UpdateRope(omObjData *obj);
void riverRaiders_UpdateRiver(omObjData *obj);
void HuTexSizeGet(char *, void *);
void riverRaiders_UpdateWater(omObjData *obj);
void riverRaiders_InitDriver(omObjData *obj);
void riverRaiders_InitGame(omObjData *obj);
void riverRaiders_CreateViews(void);
s16 HuParticleBurstCreate(s32, s32);
void riverRaiders_UpdateJudge(omObjData *obj);
void riverRaiders_InitCameraViews(void);
void riverRaiders_CreateRiver(void);
void riverRaiders_CreateWater(void);
void riverRaiders_CreateDriver(void);
void riverRaiders_CreateRiders(void);
void riverRaiders_CreateItems(void);
void riverRaiders_CreateRopes(void);
void riverRaiders_CreateScoreDisplay(void);
void espImageSet(u16, s16);
void riverRaiders_InitScoreSprite(omObjData *obj);
void Hu3DModelObjTexScrollSet(s16, s32, f32, s32, s32, char *, s32);
void HuAudFXFadeOut(s16, s16);
void espAttrSet(u16, u16);
void espScaleSet(u16, f32, f32);
void riverRaiders_UpdateDriver(omObjData *obj);
void riverRaiders_FindRiderContacts(omObjData *obj);
void riverRaiders_MoveRider(omObjData *obj);
void riverRaiders_InitRider(omObjData *obj);
s16 HuParticleBurstStart();
u16 SprModelRead(s32, s32, s32);
void HmfAnimSpeedSet(s16, f32);
void riverRaiders_UpdateItem(omObjData *obj);
void riverRaiders_InitItem(omObjData *obj);
void riverRaiders_PushRidersApart(void);
void GMesTimerValueSet(s16);
void GMesTimerEnd(void);
void riverRaiders_OverlayMain(void);
f32 riverRaiders_AddAngle(f32 angle, f32 delta);
void riverRaiders_ClearSlots(void);
void riverRaiders_ClearPadInput(s32 playerNo);
void riverRaiders_SetPhase(u8 phase);
f32 riverRaiders_ApplyGravity(f32 y, f32 *speed, f32 gravity);
void riverRaiders_UpdateScoreDigit(omObjData *obj);
void riverRaiders_ComDriverInput(s32 objAddr);
void riverRaiders_ReadDriverInput(omObjData *obj);
void riverRaiders_MoveDriver(omObjData *obj);
void riverRaiders_ComRiderInput(s32 objAddr);
void riverRaiders_ReadRiderInput(omObjData *obj);
void riverRaiders_UpdateRider(omObjData *obj);
void riverRaiders_MoveItem(omObjData *obj);
void riverRaiders_Exit(void);
void riverRaiders_WatchPracticeEnd(omObjData *obj);
void riverRaiders_UnusedStub(void);

#endif
