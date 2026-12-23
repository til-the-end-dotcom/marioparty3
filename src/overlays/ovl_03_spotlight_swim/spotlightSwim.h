#ifndef SPOTLIGHTSWIM_H
#define SPOTLIGHTSWIM_H

#include "ultra64.h"
#include "game/object.h"

// Spotlight Swim (overlay spotlight_swim).
//
// One player swims in a dark pool while the other three each move a spotlight around the screen.
// The three win when all their spotlights are on the swimmer at the same time, within 30 seconds;
// each gets 10 coins. If the time runs out the swimmer gets 10 coins. The swimmer can press A to
// dive for a short while; the spotlights are not checked against a diving swimmer.
//
// spotlightSwim_State: 0 "start" message, 1 wait for it, 2 play, 3 "finish" message, 4 short
// wait, 5 the swimmer wins, 6 the spotlights win, 7 wait and leave.
//
// spotlightSwim_CaughtMask has one bit for each spotlight that is on the swimmer (7 = caught).
//
// spotlightSwim_Swimmer.dive: 0 on the surface, 1 diving, 2 just surfaced and resting. A computer
// swimmer's comMode: 0 keep the heading, 1 circle a point of the pool, 2 head away from the lights.
//
// Character 5 (Donkey Kong) is the one with its own ripple and shadow placement.
//
// The spotlights are drawn into a 160x120 picture that is laid over the screen.

typedef struct SpotlightSwimEntry {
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
    /* 0x44 */ Vec lampPos;
    /* 0x50 */ Vec beamRot;
    /* 0x5C */ Vec unused_5C;
    /* 0x68 */ f32 unused_68;
    /* 0x6C */ f32 unused_6C;
    /* 0x70 */ f32 unused_70;
    /* 0x74 */ f32 unused_74;
    /* 0x78 */ Vec unused_78;
} SpotlightSwimEntry; // sizeof 0x84

typedef struct SpotlightSwimObjSlot84 {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 index;
    /* 0x06 */ s16 comAimMode;
    /* 0x08 */ char unk08[0xC];
    /* 0x14 */ s16 dirBits;
    /* 0x16 */ s16 isCom;
    /* 0x18 */ char unk18[0x2C];
    /* 0x44 */ Vec pos;
    /* 0x50 */ char unk50[0x34];
} SpotlightSwimObjSlot84; // sizeof 0x84

typedef struct SpotlightSwimTimer {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ u16 count;
    /* 0x06 */ u16 tick;
} SpotlightSwimTimer;

typedef struct MgCamDef {
    /* 0x00 */ f32 scissor[4];
    /* 0x10 */ f32 viewport[6];
    /* 0x28 */ f32 fov;
} MgCamDef; // sizeof 0x2C

typedef struct SpotSwimAi {
    /* 0x00 */ s8 level;
    /* 0x01 */ s8 edgeHit;
    /* 0x02 */ s8 comReachedPoint;
    /* 0x03 */ s8 comTurnSide;
    /* 0x04 */ s8 dive;
    /* 0x05 */ s8 comMode;
    /* 0x06 */ char unk6[2];
    /* 0x08 */ f32 heading;
    /* 0x0C */ f32 stickScale;
    /* 0x10 */ f32 unused10;
} SpotSwimAi;

typedef struct SpotlightWander {
    /* 0x00 */ s8 level;
    /* 0x01 */ s8 timer;
    /* 0x02 */ s8 timerX;
    /* 0x03 */ s8 limitX;
    /* 0x04 */ s8 stickX;
    /* 0x05 */ s8 timerY;
    /* 0x06 */ s8 limitY;
    /* 0x07 */ s8 stickY;
} SpotlightWander;

typedef struct SpotSwimLight {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ s32 r;
    /* 0x0C */ s32 g;
    /* 0x10 */ s32 b;
} SpotSwimLight; // sizeof 0x14

typedef struct SpotSwimDelay {
    u8 frames[2];
} SpotSwimDelay;

typedef struct SpotSwimHead {
    /* 0x00 */ f32 rot;
    /* 0x04 */ s8 motion;
} SpotSwimHead; // sizeof 8

typedef struct SpotSwimPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
} SpotSwimPos;

#endif
