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
// spotlightSwim_Swimmer: unk0 computer difficulty, unk4 dive state (0 surface, 1 diving,
// 2 surfaced and resting), unk5 computer movement mode, unk8 heading.
//
// The spotlights are drawn into a 160x120 picture that is laid over the screen.

typedef struct SpotlightSwimEntry {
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
} SpotlightSwimEntry; // sizeof 0x84

typedef struct SpotlightSwimObjSlot84 {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 index;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ char unk08[0xC];
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 isCom;
    /* 0x18 */ char unk18[0x2C];
    /* 0x44 */ Vec unk44;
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
    /* 0x00 */ s8 unk0;
    /* 0x01 */ s8 unk1;
    /* 0x02 */ s8 unk2;
    /* 0x03 */ s8 unk3;
    /* 0x04 */ s8 unk4;
    /* 0x05 */ s8 unk5;
    /* 0x06 */ char unk6[2];
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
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
