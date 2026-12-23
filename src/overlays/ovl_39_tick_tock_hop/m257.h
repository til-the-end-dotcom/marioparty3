#ifndef TICK_TOCK_HOP_M257_H
#define TICK_TOCK_HOP_M257_H

#include "overlays/ovl_39.h"

// Tick Tock Hop (m257): two players stand on the short hand of a giant clock while the long
// hand sweeps round. Press A to jump over it. The sweeping hand speeds up with every pass and both
// hands can change speed or direction. If one player is hit, the other wins 10 coins; if both
// are hit, or the count reaches 99 jumps, it is a draw.
//
// The HAND_ values index the clockHandRot and clockBaseSpeed pairs: HAND_PLATFORM is the hand
// the players stand on and HAND_OBSTACLE the sweeping hand. The models are the other way round:
// clockHandModel[HAND_PLATFORM] (MDL_SWEEP_HAND) is turned by clockHandRot[HAND_OBSTACLE] and
// carries the colliders, and the other model is turned by clockHandRot[HAND_PLATFORM].

#define PLAYERS_TOTAL 2
#define JUMPS_MAX 99

enum {
    FGRP_CAMERA,
    FGRP_MINIGAME,
    FGRP_CLOCK,
    FGRP_PLAYER_1,
    FGRP_PLAYER_2
};

enum {
    MDL_SWEEP_HAND,
    MDL_STAND_HAND,
    MDL_DISK_SMALL,
    MDL_DISK_LARGE
};

enum {
    HAND_PLATFORM,
    HAND_OBSTACLE
};

typedef struct {
    /* 0x00 */ f32 clockHandRot[2];
    /* 0x08 */ f32 clockBaseSpeed[2];
    /* 0x10 */ s16 clockHandModel[2];
    /* 0x14 */ s16 tensSpriteId;
    /* 0x16 */ s16 unitsSpriteId;
    /* 0x18 */ s16 obstacleColliderId;
    /* 0x1A */ s16 obstacleProximityColliderId;
    /* 0x1C */ s16 jumpCount;
    /* 0x1E */ s16 jumpsSinceSpeedChange;
    /* 0x20 */ s16 jumpsForSpeedChange;
    /* 0x24 */ f32 clockSpeedMultiplier;
    /* 0x28 */ s8 finished;
    /* 0x2C */ Work work;
} MinigameData; // Size 0x5C

#define PLAYER_STAT_01 1 // set at the start and on landing; never tested
#define PLAYER_STAT_JUMPING 2
#define PLAYER_STAT_LOST 8
#define PLAYER_STAT_WON 0x10
#define PLAYER_STAT_FROZEN 0x20
#define PLAYER_STAT_FINISHED (PLAYER_STAT_LOST | PLAYER_STAT_WON)

#define PLAYER_STATE_IDLE 0
#define PLAYER_STATE_WALK 2
#define PLAYER_STATE_JUMP 6
#define PLAYER_STATE_WON 13
#define PLAYER_STATE_KNOCKED 14
#define PLAYER_STATE_LAND 21
#define PLAYER_STATE_LOST 38

typedef struct {
    /* 0x00 */ s16 padId;
    /* 0x02 */ s16 chr;
    /* 0x04 */ s32 stat;
    /* 0x08 */ s8 updateAnimation;
    /* 0x0A */ s16 state;
    /* 0x0C */ s16 nextState;
    /* 0x0E */ char unk0E[0x12];
    /* 0x20 */ s16 resetInputGroupId;
    /* 0x22 */ s16 resetInputId;
    /* 0x24 */ s16 comInput; // 99 while the computer controls this player
    /* 0x26 */ char unk26[0x1A];
    /* 0x40 */ ModelTracker *obstacleCollisionTracker;
    /* 0x44 */ ModelTracker *obstacleProximityTracker;
    /* 0x48 */ f32 accelY;
    /* 0x4C */ s16 comReactionDelay;
    /* 0x4E */ s16 comShortJumpBias;
    /* 0x50 */ s16 comFreezeThreshold;
    /* 0x52 */ s16 dustBillId;
    /* 0x54 */ char unk54[8];
} PlayerData; // Size 0x5C

void m257_InitEnvironment(void);
void m257_CreateMinigame(void);
void m257_CheckExitRequest(omObjData *object);
void m257_ExitOverlay(omObjData *object);
void m257_WaitExitWipeOut(omObjData *object);
void m257_InitMinigame(omObjData *object);
void m257_UpdateSystem(omObjData *object);
void m257_InitClock(omObjData *object);
void m257_UpdateClockHands(omObjData *object);
void m257_InitPlayer(omObjData *object);
void m257_UpdatePlayer(omObjData *object);
void m257_InitCamera(FuncGroupContext *groupCtx, FuncContext *ctx);
void m257_CheckMinigameEnd(FuncGroupContext *groupCtx, FuncContext *ctx);
void m257_ExecPlayersDraw(FuncGroupContext *groupCtx, FuncContext *ctx);
void m257_ExecClockIntro(FuncGroupContext *groupCtx, FuncContext *ctx);
void m257_UpdateClockSpeed(FuncGroupContext *groupCtx, FuncContext *ctx);
void m257_UpdateClockObstacleRotation(FuncGroupContext *groupCtx, FuncContext *ctx);
void m257_UpdateClockPlatformRotation(FuncGroupContext *groupCtx, FuncContext *ctx);
f32 m257_GetRandInRange(s16 min, s16 max);
void m257_CheckPlayerJumpStart(FuncGroupContext *groupCtx, FuncContext *ctx);
void m257_UpdatePlayerPosition(FuncGroupContext *groupCtx, FuncContext *ctx);
void m257_UpdatePlayerRotation(FuncGroupContext *groupCtx, FuncContext *ctx);
void m257_ExecPlayerJump(FuncGroupContext *groupCtx, FuncContext *ctx);
void m257_CheckPlayerCollision(FuncGroupContext *groupCtx, FuncContext *ctx);
void m257_ExecPlayerIntro(FuncGroupContext *groupCtx, FuncContext *ctx);
void m257_ExecPlayerWins(FuncGroupContext *groupCtx, FuncContext *ctx);
void m257_ExecPlayerKnockedOut(FuncGroupContext *groupCtx, FuncContext *ctx);
void m257_UpdatePlayerAnimation(FuncGroupContext *groupCtx, FuncContext *ctx);
void m257_SetPlayerState(PlayerData *player, s32 state, s32 updateAnimation);
void m257_SetPlayerNextState(PlayerData *player, s32 state);
void m257_InitCom(FuncGroupContext *groupCtx, FuncContext *ctx);
void m257_ResetPlayerInput(FuncGroupContext *groupCtx, FuncContext *ctx);
void m257_UpdateComInput(FuncGroupContext *groupCtx, FuncContext *ctx);

#endif
