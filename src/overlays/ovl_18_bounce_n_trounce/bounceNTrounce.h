#ifndef BOUNCENTROUNCE_H
#define BOUNCENTROUNCE_H

// Bounce 'n' Trounce (overlay bounce_n_trounce).
//
// The players bounce on a 3 by 3 floor of blocks, each 300 across. Every 60 frames one
// block shakes and then drops away. A jumps, and pressing it again on landing builds up
// higher jumps (three steps, then it starts over). After a high jump, Z in the air starts
// a spin that knocks other players away.
//
// A player who falls below the floor is out. The last one left wins 10 coins. If nobody is
// left, or more than one, there is no winner.
//
// Player state: 0 normal, 1 spinning, 2 falling out, 3 gone, 4 walking to the end spot.
// Block state: 0 solid, 1 shaking, 2 falling, 3 gone.
// hits bits, per other player: 1 they are on top of me, 2 side contact, 4 I am on them.
// comAction: 0 choose, 1 go to a solid block, 2 wait, 3 chase, 4 go to a block,
// 5 go through the block in between.
//
// Several structs here are views of the same player memory, kept apart as the code uses them.
//
// MgFlowData (bounceNTrounce_FlowData) fields used: 0x06 resultType, 0x18 winner.
//
// Unnamed shared functions used (meanings inferred from use):
//   func_8001Cxxx_main  model flags and motions (flag 4 hides a model)
//   omMakeGroup/80047DBC_main  object groups
//   MgFlowStateGet / MgFlowStateSet (func_800E6E8C/6F0C_minigame)  minigame phase

typedef struct BounceParticleView {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 fade;
    /* 0x08 */ f32 alpha;
    /* 0x0C */ f32 posX;
    /* 0x10 */ f32 posY;
    /* 0x14 */ f32 posZ;
    /* 0x18 */ f32 velX;
    /* 0x1C */ f32 velY;
    /* 0x20 */ f32 velZ;
    /* 0x24 */ f32 decelX;
    /* 0x28 */ f32 decelY;
    /* 0x2C */ f32 decelZ;
} BounceParticleView;

typedef struct BounceParticleSysView {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ s32 unused1C;
    /* 0x20 */ s32 unused20;
    /* 0x24 */ s32 unused24;
    /* 0x28 */ char unk28[0x30];
    /* 0x58 */ BounceParticleView *particles;
} BounceParticleSysView;

typedef struct BouncePlayerWork {
    /* 0x00 */ u16 playerNo;
    /* 0x02 */ u16 state;
    /* 0x04 */ u16 anim;
    /* 0x06 */ u16 spinEffectF;
    /* 0x08 */ u16 airF;
    /* 0x0A */ u16 jumpChain;
    /* 0x0C */ u16 jumpPressedF;
    /* 0x0E */ u16 hits[4];
    /* 0x16 */ u16 knockedF;
    /* 0x18 */ u16 fellSoundF;
    /* 0x1C */ omObjData *groundBlock;
    /* 0x20 */ f32 animStep;
    /* 0x24 */ f32 animSpeed;
    /* 0x28 */ f32 shadowScale;
    /* 0x2C */ f32 jumpSpeed;
    /* 0x30 */ f32 unused30;
    /* 0x34 */ f32 velX;
    /* 0x38 */ f32 velZ;
    /* 0x3C */ f32 jumpTime;
    /* 0x40 */ f32 jumpY;
    /* 0x44 */ f32 spin;
    /* 0x48 */ f32 unused48;
    /* 0x4C */ Vec prevPos;
    /* 0x58 */ char unk58[0xC];
    /* 0x64 */ f32 knockX;
    /* 0x68 */ f32 knockZ;
    /* 0x6C */ f32 knockDamp;
    /* 0x70 */ f32 footRadius;
    /* 0x74 */ f32 bodyRadius;
    /* 0x78 */ omObjData *emitterObj;
    /* 0x7C */ u16 comUnused7C;
    /* 0x7E */ u16 comAvoidF;
    /* 0x80 */ char unk80[0x1C];
    /* 0x9C */ s32 comTarget;
    /* 0xA0 */ u16 comAction;
    /* 0xA2 */ u16 comAttackedF;
    /* 0xA4 */ char unkA4[4];
    /* 0xA8 */ u16 rumbleTimer;
} BouncePlayerWork;

typedef struct BounceBlockStateView {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ u16 state;
} BounceBlockStateView;

typedef struct BounceEmitterWork {
    /* 0x00 */ s16 interval;
    /* 0x04 */ f32 angle;
    /* 0x08 */ f32 angleStep;
} BounceEmitterWork;

typedef struct {
    /* 0x00 */ char unk00[0x2C];
    /* 0x2C */ f32 jumpSpeed;
    /* 0x30 */ char unk30[0xC];
    /* 0x3C */ s32 jumpTime;
    /* 0x40 */ f32 jumpY;
} BounceJumpView;

typedef struct BounceSpeedData {
    /* 0x00 */ char unk00[0x44];
    /* 0x44 */ f32 spin;
} BounceSpeedData;

typedef struct BounceKnockData {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ u16 state;
    /* 0x04 */ char unk04[0x60];
    /* 0x64 */ f32 velX;
    /* 0x68 */ f32 velZ;
    /* 0x6C */ f32 damp;
} BounceKnockData;

typedef struct BounceEndView {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ u16 state;
    /* 0x04 */ u16 anim;
    /* 0x06 */ char unk06[8];
    /* 0x0E */ s16 hits[4];
    /* 0x16 */ char unk16[0x42];
    /* 0x58 */ Vec target;
} BounceEndView;

typedef struct BounceStateView {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ u16 state;
    /* 0x04 */ char unk04[0x40];
    /* 0x44 */ s32 spinWord;
    /* 0x48 */ s32 unused48Word;
} BounceStateView;

typedef struct BounceBlockWork {
    s16 index;
    s16 state;
    f32 offsetY;
    u16 timer;
} BounceBlockWork;

typedef struct BounceSpriteSlot {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s16 group;
    /* 0x06 */ char unk06[0x1E];
} BounceSpriteSlot; // sizeof 0x24

typedef struct BounceFallView {
    /* 0x00 */ s16 player;
    /* 0x02 */ u16 state;
    /* 0x04 */ u16 anim;
    /* 0x06 */ u16 spinEffectF;
    /* 0x08 */ u16 airF;
    /* 0x0A */ u16 jumpChain;
    /* 0x0C */ char unk0C[0xA];
    /* 0x16 */ u16 knockedF;
    /* 0x18 */ s16 fellSoundF;
    /* 0x1A */ char unk1A[0x6];
    /* 0x20 */ f32 animStep;
    /* 0x24 */ f32 animSpeed;
    /* 0x28 */ f32 shadowScale;
    /* 0x2C */ f32 jumpSpeed;
    /* 0x30 */ char unk30[4];
    /* 0x34 */ f32 velX;
    /* 0x38 */ f32 velZ;
    /* 0x3C */ f32 jumpTime;
    /* 0x40 */ f32 jumpY;
    /* 0x44 */ f32 spin;
    /* 0x48 */ char unk48[4];
    /* 0x4C */ Vec prevPos;
    /* 0x58 */ char unk58[0xC];
    /* 0x64 */ f32 knockX;
    /* 0x68 */ f32 knockZ;
    /* 0x6C */ f32 knockDamp;
} BounceFallView;

typedef struct BouncePushView {
    /* 0x00 */ u16 playerNo;
    /* 0x02 */ char unk02[0xC];
    /* 0x0E */ u16 hits[4];
    /* 0x16 */ char unk16[0x5E];
    /* 0x74 */ f32 bodyRadius;
} BouncePushView;

typedef struct BounceComView {
    /* 0x00 */ u16 playerNo;
    /* 0x02 */ u16 state;
    /* 0x04 */ u16 anim;
    /* 0x06 */ char unk06[4];
    /* 0x0A */ u16 jumpChain;
    /* 0x0C */ char unk0C[0x10];
    /* 0x1C */ omObjData *groundBlock;
    /* 0x20 */ char unk20[0x5E];
    /* 0x7E */ u16 avoidF;
    /* 0x80 */ f32 destX;
    /* 0x84 */ f32 destY;
    /* 0x88 */ f32 destZ;
    /* 0x8C */ f32 targetX;
    /* 0x90 */ f32 targetY;
    /* 0x94 */ f32 targetZ;
    /* 0x98 */ u16 cell;
    /* 0x9A */ char unk9A[2];
    /* 0x9C */ omObjData *target;
    /* 0xA0 */ u16 action;
    /* 0xA2 */ u16 attackedF;
    /* 0xA4 */ u16 nextAction;
    /* 0xA6 */ u16 wait;
} BounceComView;

typedef struct BounceParticle {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 fade;
    /* 0x08 */ f32 alpha;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec vel;
    /* 0x24 */ Vec decel;
} BounceParticle; // sizeof 0x30

typedef struct BounceParticleSys {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ u16 time;
    /* 0x04 */ char unk04[0x54];
    /* 0x58 */ BounceParticle *particles;
} BounceParticleSys;

extern u16 bounceNTrounce_PlayersLeft;
extern omObjData *bounceNTrounce_OpeningObj;
extern omObjData *bounceNTrounce_EndingObj;
extern s16 bounceNTrounce_PlayingF;
extern omObjData **bounceNTrounce_Players;
extern s8 bounceNTrounce_OpeningStickX[];
extern s8 bounceNTrounce_OpeningStickY[];
extern u16 bounceNTrounce_OpeningButtons[];
extern omObjData *bounceNTrounce_StageObj;
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];
extern u16 D_800D5558_main[];
extern omObjData *bounceNTrounce_CameraObj;
extern s16 bounceNTrounce_StartOrder[4];
extern u8 bounceNTrounce_FlowData[];
extern Vec bounceNTrounce_EndSpots[];
extern u16 bounceNTrounce_EndSpotUsedF[];
extern u16 bounceNTrounce_LeavingF;
extern s16 bounceNTrounce_OpeningStep;
extern s16 bounceNTrounce_EndingStep;
extern BounceSpriteSlot *D_800CD1DC_main;
extern omObjData **bounceNTrounce_Blocks;
extern omObjData **bounceNTrounce_Scenery;
extern Vec bounceNTrounce_BlockPos[];
extern Vec bounceNTrounce_BlockPosY[];
extern Vec bounceNTrounce_BlockPosZ[];
extern Vec bounceNTrounce_SceneryPos[];
extern s32 bounceNTrounce_SceneryFiles[];
extern s32 bounceNTrounce_ScenerySpeeds[];
extern s16 bounceNTrounce_UnusedACEC;
extern s16 bounceNTrounce_BlockUsedF[];
extern u16 bounceNTrounce_FirstDropDelay;
extern u16 bounceNTrounce_DropTimer;
extern s32 D_800A178C_main[][6];
extern Vec bounceNTrounce_StartPos[];
extern s32 bounceNTrounce_PlayerFiles[];
extern f32 D_800D2120_main;
extern u16 bounceNTrounce_OpeningJumpF;
extern u16 bounceNTrounce_OpeningTimer;
extern s8 bounceNTrounce_FlowResultType;
extern u8 bounceNTrounce_FlowWinner[];
extern u16 bounceNTrounce_ResultSetF;
extern u16 bounceNTrounce_WinnerTurnedF;
extern u16 bounceNTrounce_EndingTimer;
extern u16 bounceNTrounce_EndingNextStep;
extern f32 bounceNTrounce_ZoomStep;
extern f32 bounceNTrounce_ZoomTarget;
extern u16 bounceNTrounce_WinnerNo;

f32 bounceNTrounce_GetGroundHeight(omObjData *obj);
void bounceNTrounce_StartJump(omObjData *obj, f32 speed);
void bounceNTrounce_UpdateSquash(omObjData *obj);
void bounceNTrounce_PushPlayers(omObjData *obj);
void bounceNTrounce_EndSpin(omObjData *obj);
void bounceNTrounce_KnockBack(omObjData *attacker, omObjData *target);
void bounceNTrounce_ShowHitEffect(omObjData *obj, f32 x, f32 y, f32 z);
void bounceNTrounce_ShowLandEffect(omObjData *obj);
void bounceNTrounce_UpdateJudge(omObjData *obj);
void bounceNTrounce_MovePlayer(omObjData *obj, s8 stickX, s8 stickY, u16 btn);
void bounceNTrounce_UpdateEndWalk(omObjData *obj);
f32 bounceNTrounce_GetDistance(f32 x1, f32 z1, f32 x2, f32 z2);
void bounceNTrounce_WaitEndWalk(omObjData *obj);
void bounceNTrounce_DropBlock(omObjData *obj);
u8 MgFlowStateGet(void);
void bounceNTrounce_ComInput(omObjData *obj, s8 *stickX, s8 *stickY, u16 *buttons);
void bounceNTrounce_UpdateFallingPlayer(omObjData *obj);
void HmfLightStatSet(s32, s32, s32);
void omCameraViewAdd(s32);
void CharVoiceInit(void);
void omMakeGroup(s32, s32);
omObjData **omGetGroupMemberList(s16);
void bounceNTrounce_InitJudge(omObjData *obj);
void bounceNTrounce_InitStage(omObjData *obj);
void bounceNTrounce_InitPlayer(omObjData *obj);
void bounceNTrounce_UpdateCameraZoom(omObjData *obj);
void bounceNTrounce_StartEndWalk(omObjData *obj);
u8 MgFlowUpdate(void);
void MgFlowStateSet(s32);
void bounceNTrounce_ClearHits(void);
void bounceNTrounce_UpdateOpening(omObjData *obj);
void bounceNTrounce_UpdateEnding(omObjData *obj);
void bounceNTrounce_Exit(void);
void HuScrollBgCreate(s16, s16, void *, f32, Vec *, Vec *);
void HuScrollBgDraw(void);
f32 HuSqrtf(f32);
void bounceNTrounce_BlockIdle(void);
void bounceNTrounce_PulseScenery(omObjData *obj);
void bounceNTrounce_UpdateStage(omObjData *obj);
void bounceNTrounce_ShakeBlock(omObjData *obj);
s16 ModelRead2(s32, s32);
void HuParticleSetup(s16, s32, s32, void (*)(s16));
void HuParticleFlagSet(s16, s32, s32);
void bounceNTrounce_UpdateTrail(s16 model);
void bounceNTrounce_EmitTrail(omObjData *obj);
void bounceNTrounce_UpdateOpeningPlayer(omObjData *obj);
f32 bounceNTrounce_GetGroundHeight(omObjData *obj);
void bounceNTrounce_UpdateSquash(omObjData *obj);
void Hu3DCam3DToViewport(s32, Vec *, f32 *);
s16 bounceNTrounce_ComFindBlock(omObjData *obj);
void bounceNTrounce_ComChooseAction(omObjData *obj);
s32 bounceNTrounce_ComRoute(omObjData *obj, s32 nextAction);
s16 bounceNTrounce_GetBlockAt(f32 x, f32 z);
void bounceNTrounce_UpdatePlayer(omObjData *obj);
void bounceNTrounce_OverlayMain(void);
s32 bounceNTrounce_SendToEndSpots(void);

#endif
