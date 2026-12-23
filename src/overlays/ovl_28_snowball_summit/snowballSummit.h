#ifndef SNOWBALLSUMMIT_H
#define SNOWBALLSUMMIT_H

#include "ultra64.h"
#include "game/object.h"

// Snowball Summit (overlay snowball_summit).
//
// Four players on a snowy summit for up to 60 seconds. Pressing B ten times in quick succession
// scoops up a snowball; it grows while the player walks and pushes it, and A rolls it away. A
// snowball that hits a player sends them sliding, and a player who goes over the edge is out.
// The last player left gets 10 coins. If none or more than one are left at the end, it is a draw.
//
// snowballSummit_State: 0 intro, 1 "start" message, 2 play, 3 "finish" message, 4 result,
// 5 leave. The state is advanced by adding snowballSummit_StateStep.

typedef struct SnowballSummitPlayer {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 motion;
    /* 0x08 */ s32 isCom;
    /* 0x0c */ s32 difficulty;
    /* 0x10 */ f32 speed;
    /* 0x14 */ f32 fallSpeed;
    /* 0x18 */ f32 facing;
    /* 0x1c */ f32 fallAngle;
    /* 0x20 */ f32 velX;
    /* 0x24 */ f32 velY;
    /* 0x28 */ f32 velZ;
    /* 0x2c */ f32 gravity;
    /* 0x30 */ Vec pos;
    /* 0x3c */ s32 knockStep;
    /* 0x40 */ s32 scoopTime;
    /* 0x44 */ s32 scoopCount;
    /* 0x48 */ s32 hasBall;
    /* 0x4c */ s32 fallen;
    /* 0x50 */ f32 radius;
    /* 0x54 */ f32 height;
    /* 0x58 */ s32 hit;
    /* 0x5c */ s32 hits[4];
    /* 0x6c */ s32 sprayWait;
    /* 0x70 */ s32 ball;
    /* 0x74 */ s32 hitStep;
    /* 0x78 */ omObjData *obj;
    /* 0x7c */ s32 comPressChance;
    /* 0x80 */ s32 comAimRange;
    /* 0x84 */ s32 comAttackOdds;
    /* 0x88 */ s32 comDodgeOdds;
    /* 0x8c */ s32 comScooping;
    /* 0x90 */ s32 comWait;
    /* 0x94 */ s16 comStickX;
    /* 0x96 */ s16 comStickY;
    /* 0x98 */ f32 comThrowSize; // throws at others once its snowball is bigger than this
} SnowballSummitPlayer; // sizeof 0x9C

typedef struct SnowballSummitPuff {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 alpha;
    /* 0x08 */ s32 fadeRate;
    /* 0x0C */ f32 unused0C;
    /* 0x10 */ f32 growth;
    /* 0x14 */ omObjData *obj;
} SnowballSummitPuff; // sizeof 0x18

typedef struct SnowballSummitFlyby {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 duration;
    /* 0x0C */ Vec offset;
} SnowballSummitFlyby; // sizeof 0x18

typedef struct SnowballSummitSnowball {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 unused04;
    /* 0x08 */ s32 unused08;
    /* 0x0c */ f32 size;
    /* 0x10 */ u32 owner;
    /* 0x14 */ f32 unused14;
    /* 0x18 */ s32 falling;
    /* 0x1c */ f32 fallAngle;
    /* 0x20 */ f32 fallSpeed;
    /* 0x24 */ f32 outSpeed;
    /* 0x28 */ s32 sprayWait;
    /* 0x2c */ s32 unused2C;
    /* 0x30 */ s32 unused30;
    /* 0x34 */ s32 soundOn;
    /* 0x38 */ s32 sound;
    /* 0x3c */ omObjData *obj;
} SnowballSummitSnowball; // sizeof 0x40

typedef struct SnowballSummitBreak {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 alpha;
    /* 0x08 */ s32 fadeRate;
    /* 0x0C */ f32 maxScale;
    /* 0x10 */ f32 growth;
    /* 0x14 */ f32 startScale;
    /* 0x18 */ omObjData *obj;
} SnowballSummitBreak; // sizeof 0x1C

typedef struct SnowballSummitScoopFx {
    /* 0x00 */ s32 state;
    /* 0x04 */ omObjData *obj;
} SnowballSummitScoopFx; // sizeof 0x8

typedef struct SnowballSummitRollFx {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 soundOn;
    /* 0x08 */ s32 sound;
    /* 0x0C */ omObjData *obj;
} SnowballSummitRollFx; // sizeof 0x10

typedef struct SnowballSummitObjView {
    /* 0x00 */ char unk00[0x18];
    /* 0x18 */ f32 x;
    /* 0x1C */ char unk1C[4];
    /* 0x20 */ f32 z;
    /* 0x24 */ char unk24[0x2A];
    /* 0x4E */ s16 player;
} SnowballSummitObjView;

typedef struct SnowballSummitPlayerEdge {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ f32 speed;
    /* 0x14 */ f32 fallSpeed;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ f32 fallAngle;
    /* 0x20 */ f32 velX;
    /* 0x24 */ char unk24[4];
    /* 0x28 */ f32 velZ;
    /* 0x2C */ char unk2C[4];
    /* 0x30 */ f32 posX;
    /* 0x34 */ f32 posY;
    /* 0x38 */ f32 posZ;
    /* 0x3C */ s32 knockStep;
    /* 0x40 */ char unk40[0xC];
    /* 0x4C */ s32 fallen;
    /* 0x50 */ char unk50[0x24];
    /* 0x74 */ s32 hitStep;
    /* 0x78 */ SnowballSummitObjView *target;
} SnowballSummitPlayerEdge;

typedef struct SnowballSummitBackdrop {
    /* 0x00 */ s32 state;
    /* 0x04 */ char unk04[8];
    /* 0x0C */ HuSprite_Unk84_Struct *left;
    /* 0x10 */ char unk10[4];
    /* 0x14 */ HuSprite_Unk84_Struct *right;
} SnowballSummitBackdrop;

typedef struct SnowballSummitPlayerMotion {
    char pad0[4];
    s32 motion;
    char pad8[0x34];
    s32 knockStep;
    char pad40[0x5C];
} SnowballSummitPlayerMotion;

typedef struct SnowballSummitPlayerHead {
    s32 id;
    s32 motion;
    s32 isCom;
    char padC[0x30];
    s32 knockStep;
    char pad40[0x5C];
} SnowballSummitPlayerHead;

typedef struct SnowballSummitPuffView {
    s32 state;
    s32 alpha;
    s32 fadeRate;
    f32 unused0C;
    f32 growth;
    omObjData *obj;
} SnowballSummitPuffView;

typedef struct SnowballSummitBreakView {
    s32 state;
    s32 alpha;
    s32 fadeRate;
    f32 maxScale;
    f32 growth;
    char pad14[4];
    omObjData *obj;
} SnowballSummitBreakView;

typedef struct SnowballTurn {
    /* 0x00 */ f32 strength;
    /* 0x04 */ f32 unused04;
    /* 0x08 */ f32 angle;
} SnowballTurn;

typedef struct MgCamDef {
    /* 0x00 */ f32 scissor[4];
    /* 0x10 */ f32 viewport[6];
    /* 0x28 */ f32 fov;
} MgCamDef; // sizeof 0x2C

typedef struct SnowballPlace {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec end;
} SnowballPlace; // sizeof 0x18

#endif
