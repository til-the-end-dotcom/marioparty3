#ifndef PIPECLEANERS_H
#define PIPECLEANERS_H

// Pipe Cleaners (overlay pipe_cleaners).
//
// Split screen, one view per player. Each player stands between four pipe openings, and
// targets come out of them. B or A picks the side and stick up or down picks the height.
// Each hit scores one point. The game lasts 900 frames, and near the end a target comes
// out of every opening.
//
// The most hits wins 10 coins, and tied leaders all win. If nobody hit anything, nobody wins.
//
// Each player has their own random spawn pattern. Some targets are quick ones that go
// straight back in.
//
// Target states: 0 hidden, 1 coming out, 2 waiting, 3 going back, 4 hit.
// Target types: 0 normal, 1 quick, 2 the long ones at the end.
//
// The "bucket" names describe the item held on the player's item_hook, which is thrown up
// before the scores are shown.
//
// A COM player waits a random time, then picks a target. Difficulty sets the chance to act,
// the accuracy and the wait.
//
// Unnamed shared functions used (meanings inferred from use):
//   func_8001Cxxx_main  model flags and motions (flag 4 hides a model)
//   func_8000Bxxx_main  2D sprite position, scale, priority and visibility
//   func_800322xx to func_800340xx_main  texture animations

typedef struct PipeCleanersModel24 {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ char unk04[0x20];
} PipeCleanersModel24;

typedef struct PipeCleanersPlayer {
    /* 0x00 */ s32 state;
    /* 0x04 */ omObjData *obj;
    /* 0x08 */ s32 score;
    /* 0x0C */ s32 rank;
    /* 0x10 */ s32 bucketState;
    /* 0x14 */ f32 bucketRot;
    /* 0x18 */ s32 unused18;
    /* 0x1C */ Vec bucketPos;
    /* 0x28 */ s32 comActDivisor;
    /* 0x2C */ s32 comAimDivisor;
    /* 0x30 */ s32 comWaitRange;
    /* 0x34 */ s32 comWait;
} PipeCleanersPlayer; // sizeof 0x38

typedef struct PipeCleanersFrame {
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
    /* 0x40 */ s16 spriteData;
    /* 0x42 */ s16 sprite;
    /* 0x44 */ Vec pos;
    /* 0x50 */ Vec unused_50;
    /* 0x5C */ Vec unused_5C;
    /* 0x68 */ f32 unused_68;
    /* 0x6C */ f32 unused_6C;
    /* 0x70 */ f32 unused_70;
    /* 0x74 */ f32 unused_74;
    /* 0x78 */ Vec unused_78;
} PipeCleanersFrame;

typedef struct PipeCleanersTarget {
    s32 state;
    s32 nextState;
    s32 obj;
    s32 type;
    s32 startedF;
    s32 frame;
    s32 hitF;
} PipeCleanersTarget;

typedef struct PipeCleanersSprite {
    /* 0x00 */ union {
        s32 word;
        struct {
            s16 pad;
            u16 id;
        } half;
    } sprite;
    /* 0x04 */ s32 activeF;
    /* 0x08 */ f32 scale;
    /* 0x0C */ f32 alpha;
    /* 0x10 */ s32 number;
} PipeCleanersSprite; // sizeof 0x14

typedef struct PipeCleanersPipe {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 rot;
    /* 0x10 */ s32 dir;
} PipeCleanersPipe; // sizeof 0x14

typedef struct PipeCleanersView {
    /* 0x00 */ f32 scissor[4];
    /* 0x10 */ f32 viewport[6];
    /* 0x28 */ f32 fov;
} PipeCleanersView; // sizeof 0x2C

extern u16 pipeCleaners_Frame0Sprite;
extern f32 pipeCleaners_Frame0X;
extern f32 pipeCleaners_Frame0Y;
extern u16 pipeCleaners_Frame1Sprite;
extern f32 pipeCleaners_Frame1X;
extern f32 pipeCleaners_Frame1Y;
extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];
extern s16 pipeCleaners_BurstModels[];
extern PipeCleanersModel24 *D_800CBB60_main;
extern PipeCleanersPlayer pipeCleaners_Players[];
extern s32 pipeCleaners_GamePhase;
extern PipeCleanersFrame pipeCleaners_Frames[];
extern s32 D_800A178C_main[][6];
extern PipeCleanersTarget pipeCleaners_Targets[];
extern PipeCleanersSprite pipeCleaners_ScoreSprites[][4];
extern s32 pipeCleaners_ScorePos[][2];
extern s32 pipeCleaners_CameraSetF;
extern void *pipeCleaners_FaceData[][3];
extern s16 pipeCleaners_FaceAnims[];
extern s16 D_800EC1B8_minigame;
extern s16 D_800EC280_minigame;
extern s16 D_800EBE28_minigame;
extern const s16 pipeCleaners_PreloadChars[];
extern PipeCleanersPipe pipeCleaners_PipePos[];
extern s32 pipeCleaners_HitEffectState[];
extern omObjData *pipeCleaners_HitEffectObj;
extern PipeCleanersView pipeCleaners_Views[];
extern s32 pipeCleaners_StartTimer;
extern s32 pipeCleaners_ExitWaitF;
extern s32 pipeCleaners_Timer;
extern f32 pipeCleaners_TargetSteps[];
extern s8 pipeCleaners_Patterns[][60];
extern s32 pipeCleaners_TargetAnim;
extern s32 pipeCleaners_HitEffectModel;
extern f32 pipeCleaners_HitEffectPos[][4];
extern s32 pipeCleaners_FacePartNames[];
extern s32 D_800A1794_main[][6];
extern s32 pipeCleaners_ComSettings[][3];
extern u16 pipeCleaners_FaceFiles[][3];
extern s16 pipeCleaners_RollSound;
extern s32 pipeCleaners_ScorePhase;
extern s32 pipeCleaners_ScoreTimer;

void pipeCleaners_Init(void);
void pipeCleaners_WaitExitFade(omObjData *obj);
void pipeCleaners_Exit(omObjData *obj);
void pipeCleaners_InitFrames(omObjData *obj);
void pipeCleaners_InitScenery(omObjData *obj);
void pipeCleaners_InitScores(omObjData *obj);
void pipeCleaners_InitBurst(omObjData *obj);
void pipeCleaners_InitHitEffect(omObjData *obj);
void pipeCleaners_InitTarget(omObjData *obj);
void HmfSprAttrChange(s16, s32, s32);
void pipeCleaners_SetMotion(omObjData *obj, s32 mot);
void pipeCleaners_SetFace(omObjData *obj, s32 anim);
void pipeCleaners_CreatePlayers(void);
void pipeCleaners_MakePatterns(void);
void pipeCleaners_UpdateGame(omObjData *obj);
void Hu3DModelAttrChange(s16, s32, s32);
void CharVoicePlay(s32);
void espScaleSet(u16, f32, f32);
void pipeCleaners_InitViewports(void);
void pipeCleaners_InitPlayer(omObjData *obj);
void pipeCleaners_SpawnTargets(void);
void pipeCleaners_RankPlayers(void);
void pipeCleaners_ShowResults(void);
void pipeCleaners_InitCameraViews(void);
void pipeCleaners_UpdateTarget(omObjData *obj);
s32 pipeCleaners_ComFindTarget(omObjData *obj, u32 mode);
void pipeCleaners_UpdateScores(omObjData *obj);
void espTPLvlSet(u16, s16);
void pipeCleaners_UpdateFrames(void);
s32 HuAnimDataRead(void *);
void HmfSprColorSet(s16, s32, s32, s32);
void Hu3DModelHookSet(s16, s16, char *);
void HuMtxTransF(f32 *, f32, f32, f32);
void pipeCleaners_UpdatePlayer(omObjData *obj);
void pipeCleaners_TargetComeOut(omObjData *obj);
void pipeCleaners_TargetGoBack(omObjData *obj);
void espDispOn(u16);
void espDispOff(u16);
void espImageSet(u16, s16);
void pipeCleaners_OverlayMain(void);
f32 pipeCleaners_WrapAngle(f32 angle, f32 delta);
s32 pipeCleaners_RandomBelow(s32 limit);
void pipeCleaners_ClearFrames(void);
void pipeCleaners_ClearInput(s32 playerNo);
void pipeCleaners_CreateFrames(void);
void pipeCleaners_UpdateScenery(void);
void pipeCleaners_CreateScenery(void);
void pipeCleaners_ShowBurst(s32 index);
void pipeCleaners_UpdateBurst(void);
void pipeCleaners_CreateBursts(void);
void pipeCleaners_StartHitEffect(s32 i);
void pipeCleaners_UpdateHitEffect(omObjData *obj);
void pipeCleaners_CreateHitEffects(void);
void pipeCleaners_ComPress(omObjData *obj, s32 dir);
void pipeCleaners_UpdateCom(omObjData *obj);
void pipeCleaners_StartBucketThrow(omObjData *obj, PipeCleanersPlayer *p);
void pipeCleaners_UpdateBucketThrow(omObjData *obj, PipeCleanersPlayer *p);
void pipeCleaners_HideBucket(omObjData *obj, PipeCleanersPlayer *actor);
void pipeCleaners_PlayWin(PipeCleanersPlayer *actor);
void pipeCleaners_PlayLose(PipeCleanersPlayer *actor);
void pipeCleaners_CheckSwing(omObjData *obj);
void pipeCleaners_UpdateShadow(omObjData *obj, u16 kind, f32 dist, s32 level);
void pipeCleaners_UpdateSwing(omObjData *obj);
void pipeCleaners_UpdateWinPose(omObjData *obj);
void pipeCleaners_UpdateLosePose(omObjData *obj);
void pipeCleaners_HideTarget(omObjData *obj);
void pipeCleaners_TargetWait(omObjData *obj);
void pipeCleaners_TargetHit(omObjData *obj);
void pipeCleaners_CreateTargets(void);
void pipeCleaners_GrowSprite(PipeCleanersSprite *p, s32 grow);
void pipeCleaners_ShrinkSprite(PipeCleanersSprite *p, s32 mode);
void pipeCleaners_CreateScores(void);
void pipeCleaners_CheckPracticeQuit(omObjData *obj);
void pipeCleaners_InitGame(omObjData *obj);
void pipeCleaners_EmptyStub(void);

#endif
