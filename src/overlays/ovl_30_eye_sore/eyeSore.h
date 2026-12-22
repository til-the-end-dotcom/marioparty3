#ifndef EYESORE_H
#define EYESORE_H

// Eye Sore (overlay eye_sore).
//
// Split screen race. Each player runs laps around their own Mr. I, the giant eyeball in the
// middle of the view, called the "eye" here. Each lap makes it smaller, and after 15 laps
// it bursts.
//
// Touching the eye knocks the player back. Creatures (model c201) drop from above and make
// a player dizzy on contact: one at a time after 3 laps, up to two after 8.
//
// The game lasts 1800 frames or until three players finish. Each player's place, 0 for
// first, is written to bonusCoin. Players who did not finish share the next place, and if
// nobody finished everyone gets 3. Players who finish on the same frame are ordered at random.
//
// comAction values: 0 hold the usual distance, 1 move in, 2 move out, 3 and 4 avoid a
// creature ahead, 5 drift into the eye, 6 and 7 sidestep, 8 wait.
//
// reaction values: 0 running, 1 knocked back, 2 dizzy, 99 winner camera.
//
// Several structs here are two views of the same memory, kept apart as the code uses them.
//
// Unnamed shared functions used (meanings inferred from use):
//   func_8001Cxxx_main  model flags and motions (flag 4 hides a model)
//   func_8000Bxxx_main  2D sprite creation, position and priority
//   func_800322xx to func_800340xx_main  texture animations

typedef struct EyeSorePoolSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 unused_04;
    /* 0x06 */ s16 unused_06;
    /* 0x08 */ s16 unused_08;
    /* 0x0A */ s16 unused_0A;
    /* 0x0C */ s16 unused_0C;
    /* 0x0E */ s16 unused_0E;
    /* 0x10 */ s16 unused_10;
    /* 0x12 */ s16 unused_12;
    /* 0x14 */ s16 unused_14;
    /* 0x16 */ s16 unused_16;
    /* 0x18 */ s32 unused_18;
    /* 0x1C */ s32 unused_1C;
    /* 0x20 */ s32 unused_20;
    /* 0x24 */ s32 unused_24;
    /* 0x28 */ s32 unused_28;
    /* 0x2C */ s32 unused_2C;
    /* 0x30 */ s32 unused_30;
    /* 0x34 */ s32 unused_34;
    /* 0x38 */ s32 unused_38;
    /* 0x3C */ s32 unused_3C;
    /* 0x40 */ s16 unused_40;
    /* 0x42 */ s16 unused_42;
    /* 0x44 */ Vec unused_44;
    /* 0x50 */ Vec unused_50;
    /* 0x5C */ Vec unused_5C;
    /* 0x68 */ f32 unused_68;
    /* 0x6C */ f32 unused_6C;
    /* 0x70 */ f32 unused_70;
    /* 0x74 */ f32 unused_74;
    /* 0x78 */ Vec unused_78;
} EyeSorePoolSlot; // sizeof 0x84

typedef struct EyeSoreModelSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 alpha;
    /* 0x06 */ s16 effectTimer;
    /* 0x08 */ s16 delayTimer;
    /* 0x0a */ s16 unk_0A;
    /* 0x0c */ s16 unk_0C;
    /* 0x0e */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 burstFrame;
    /* 0x18 */ f32 moveX;
    /* 0x1c */ f32 moveZ;
    /* 0x20 */ f32 unused20;
    /* 0x24 */ f32 spinSpeed;
    /* 0x28 */ f32 shrink;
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
} EyeSoreModelSlot; // sizeof 0x84

typedef struct EyeSorePlayerSlot {
    char pad0[6];
    s16 motion;
    char pad8[6];
    s16 zoomFrames;
    char pad10[4];
    s16 sound;
    s16 ringAlpha;
    f32 ringRot;
    char pad1C[4];
    f32 zoomSpeed;
    f32 rotSpeed;
    f32 ySpeed;
    f32 zSpeed;
    char pad30[0x54];
} EyeSorePlayerSlot;

typedef struct EyeSoreMotionView {
    omObjData *obj;
    s16 unk4;
    s16 motion;
} EyeSoreMotionView;

typedef struct EyeSoreHazard {
    /* 0x00 */ f32 angle;
    /* 0x04 */ s8 side;
    /* 0x05 */ s8 comBlindF;
    /* 0x06 */ s8 state;
    /* 0x07 */ char unk07[0x1];
    /* 0x08 */ f32 dist;
    /* 0x0c */ f32 radius;
    /* 0x10 */ s8 activeF;
    /* 0x11 */ s8 soundF;
    /* 0x14 */ omObjData *obj;
} EyeSoreHazard; // sizeof 0x18

typedef struct EyeSoreRunner {
    /* 0x00 */ s8 comF;
    /* 0x01 */ s8 difficulty;
    /* 0x02 */ s8 comAction;
    /* 0x03 */ char unk03[0x1];
    /* 0x04 */ f32 comDistance;
    /* 0x08 */ f32 comShift;
    /* 0x0c */ s8 wrongWayF;
    /* 0x0d */ s8 lapsLeft;
    /* 0x0e */ s8 hazardTimer;
    /* 0x0f */ u8 frame;
    /* 0x10 */ s8 lapStartedF;
    /* 0x11 */ s8 reaction;
    /* 0x12 */ s8 burstDelay;
    /* 0x13 */ s8 place;
    /* 0x14 */ s8 lapDoneF[0x10];
    /* 0x24 */ f32 middleDist;
    /* 0x28 */ f32 knockX;
    /* 0x2c */ f32 knockZ;
    /* 0x30 */ f32 ringX;
    /* 0x34 */ f32 ringY0;
    /* 0x38 */ f32 ringY1;
    /* 0x3c */ f32 ringY2;
    /* 0x40 */ f32 ringY3;
    /* 0x44 */ f32 ringZ;
    /* 0x48 */ f32 angle;
    /* 0x4c */ s8 dodgeNo;
    /* 0x4d */ char unk4D[0x3];
    /* 0x50 */ omObjData *obj;
} EyeSoreRunner; // sizeof 0x54

typedef struct EyeSoreObjView {
    /* 0x00 */ char unk00[0x4E];
    /* 0x4E */ s16 player;
} EyeSoreObjView;

typedef struct EyeSoreView {
    /* 0x00 */ f32 scissor[4];
    /* 0x10 */ f32 viewport[6];
    /* 0x28 */ f32 fov;
} EyeSoreView; // sizeof 0x2C

typedef struct EyeSoreRunnerCom {
    /* 0x00 */ s8 comF;
    /* 0x01 */ s8 difficulty;
    /* 0x02 */ s8 comAction;
    /* 0x03 */ char unk3[1];
    /* 0x04 */ f32 comDistance;
    /* 0x08 */ f32 comShift;
    /* 0x0C */ char wrongWayF[1];
    /* 0x0D */ s8 lapsLeft;
    /* 0x0E */ char unkE[1];
    /* 0x0F */ u8 frame;
    /* 0x10 */ char lapStartedF[0x14];
    /* 0x24 */ f32 middleDist;
    /* 0x28 */ char knockX[0x20];
    /* 0x48 */ f32 angle;
    /* 0x4C */ s8 dodgeNo;
    /* 0x4D */ char unk4D[7];
} EyeSoreRunnerCom; // sizeof 0x54

typedef struct EyeSoreEye {
    /* 0x00 */ s8 knockState;
    /* 0x04 */ f32 radius;
    /* 0x08 */ f32 facing;
    /* 0x0C */ s8 phase;
    /* 0x0D */ s8 soundF;
    /* 0x10 */ omObjData *obj;
} EyeSoreEye; // sizeof 0x14

typedef struct EyeSoreHazardView {
    /* 0x00 */ f32 angle;
    /* 0x04 */ s8 side;
    /* 0x05 */ s8 comBlindF;
    /* 0x06 */ s8 state;
    /* 0x07 */ char unk7[1];
    /* 0x08 */ f32 dist;
    /* 0x0C */ f32 radius;
    /* 0x10 */ s8 activeF;
    /* 0x11 */ s8 soundF;
    /* 0x12 */ char unk12[6];
} EyeSoreHazardView; // sizeof 0x18

typedef struct EyeSorePlayerObjSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk04[0x80];
} EyeSorePlayerObjSlot; // sizeof 0x84

typedef struct EyeSoreHazardSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 wanderTimer;
    /* 0x06 */ char unk6[0x12];
    /* 0x18 */ f32 fallSpeed;
    /* 0x1C */ f32 scale;
    /* 0x20 */ f32 unused20;
    /* 0x24 */ f32 wanderDir;
    /* 0x28 */ char unk28[0x5C];
} EyeSoreHazardSlot; // sizeof 0x84

extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];
extern EyeSorePoolSlot eyeSore_Pool[50];
extern s8 eyeSore_GamePhase;
extern s16 eyeSore_Timer;
extern s8 eyeSore_NewFinishers;
extern s8 eyeSore_FinisherTotal;
extern s8 eyeSore_FinishedCount;
extern s8 eyeSore_NobodyFinishedF;
extern EyeSoreModelSlot eyeSore_EyeSlots[];
extern EyeSoreModelSlot eyeSore_HazardSlots[];
extern EyeSorePlayerSlot eyeSore_PlayerSlots[];
extern s16 eyeSore_StepSounds[];
extern s32 eyeSore_CameraSetF;
extern s32 eyeSore_FaceData[4][2];
extern s16 eyeSore_FaceAnims[4];
extern s16 D_800EBE28_minigame;
extern s16 D_800EC1B8_minigame;
extern s16 D_800EC280_minigame;
extern const s16 eyeSore_PreloadChars[];
extern s32 eyeSore_VoiceBanks[];
extern EyeSoreHazard eyeSore_Hazards[];
extern EyeSoreRunner eyeSore_Runners[];
extern EyeSoreView eyeSore_Views[];
extern s16 eyeSore_StartTimer;
extern u16 eyeSore_HazardShadowModel;
extern s16 eyeSore_SpriteData;
extern u16 eyeSore_Sprite;
extern f32 eyeSore_SpriteX;
extern f32 eyeSore_SpriteY;
extern f32 eyeSore_EyeSizes[15];
extern s16 eyeSore_EyeModel;
extern s16 eyeSore_ShadowModel;
extern f32 eyeSore_BurstScales[];
extern u8 eyeSore_RingOffsets[];
extern s8 eyeSore_HopSteps[];
extern s32 D_800A178C_main[][6];
extern u16 eyeSore_FaceFiles[][2];
extern s16 eyeSore_RingModel[];
extern s32 eyeSore_FacePartNames[];
extern EyeSoreEye eyeSore_Eyes[];
extern u8 eyeSore_ComDistances[];
extern s8 eyeSore_ComDriftChances[];
extern s8 eyeSore_ComBlindChances[];

void eyeSore_Init(void);
void eyeSore_WaitExitFade(omObjData *obj);
void eyeSore_InitScenery(omObjData *obj);
void eyeSore_InitCameraViews(void);
void eyeSore_CreatePlayers(void);
void eyeSore_CreateEyes(void);
void eyeSore_CreateHazards(void);
void eyeSore_UpdateGame(omObjData *obj);
void eyeSore_InitEye(omObjData *obj);
void eyeSore_InitHazard(omObjData *obj);
f32 eyeSore_WrapAngle(f32 angle, f32 delta);
void eyeSore_InitViewports(void);
void CharVoicePlay(s32);
void eyeSore_SetResults(void);
void eyeSore_BreakTies(void);
void eyeSore_UpdateHazard(omObjData *obj);
void eyeSore_ChangeMotion(omObjData *obj, s8 motion);
void eyeSore_PlayStepSound(omObjData *obj, s8 type);
void eyeSore_UpdateEye(omObjData *obj);
void eyeSore_StepToward(f32 x0, f32 z0, f32 x1, f32 z1, f32 *outX, f32 *outZ, f32 *outAngle, f32 maxSpeed);
void eyeSore_UpdateKnockback(omObjData *obj);
void HuMtxTransF(f32 (*)[4], f32, f32, f32);
void eyeSore_UpdatePlayer(omObjData *obj);
void eyeSore_InitPlayer(omObjData *obj);
void eyeSore_OverlayMain(void);
s32 eyeSore_RandomByte(s32 limit);
void eyeSore_ClearPool(void);
void eyeSore_ClearInput(s32 playerNo);
void eyeSore_PrintZoom(f32 x0, f32 z0, f32 x1, f32 z1);
s32 eyeSore_Random(s32 limit);
void eyeSore_SetMotion(omObjData *obj, u16 motion, s16 attr);
void eyeSore_BlendMotion(omObjData *obj, u16 motion, s16 start, s16 end, s16 attr);
s8 eyeSore_TurnToward(omObjData *obj, f32 target);
void eyeSore_UpdateScenery(void);
void eyeSore_CreateScenery(void);
void eyeSore_SetFace(omObjData *obj, u8 anim);
void eyeSore_MovePlayer(omObjData *obj);
void eyeSore_ScheduleHazards(EyeSoreObjView *owner);
void eyeSore_UpdateCom(omObjData *obj);
void eyeSore_UpdateDizzy(omObjData *obj);
void eyeSore_CheckCollisions(omObjData *obj);
void eyeSore_Exit(void);
void eyeSore_CheckPracticeQuit(omObjData *obj);
void eyeSore_InitGame(omObjData *obj);
void eyeSore_EmptyStub(void);

#endif
