#ifndef BOBBINGBOWLOONS_H
#define BOBBINGBOWLOONS_H

#include "ultra64.h"
#include "game/object.h"

// Bobbing Bow-loons (overlay bobbing_bow_loons).
//
// One player, hanging from a balloon on the right, throws a hook to the left at five balloons
// that bob up and down, each carrying a prize. The player presses A once. A hook that catches a
// balloon pulls its prize back and the player gets it. A hook that misses flies to the far side,
// and the player loses the balloon and falls. There is a 10 second limit.
//
// bobbingBowLoons_HookState: 0 missed, 2 time up, 3 A pressed, 4 hook thrown.
// bobbingBowLoons_Prize is -1 until a balloon is caught.
//
// A computer player aims at one balloon, chosen at the start, and throws when that balloon's
// swing angle is in a window. The lower the level, the wider the random error.
//
// bobbingBowLoons_Main waits on the shared minigame flow (MgFlowUpdate).

typedef struct BobbingBowLoonsWork {
    /* 0x00 */ u32 flags[5];
    /* 0x14 */ f32 x[5];
    /* 0x28 */ f32 y[5];
    /* 0x3C */ char unk3C[0x3C];
    /* 0x78 */ s32 unk78;
} BobbingBowLoonsWork;

typedef struct BobbingBowLoonsTarget {
    /* 0x00 */ u32 flags;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
} BobbingBowLoonsTarget;

typedef struct BobbingBowLoonsPlayerWork {
    /* 0x00 */ u32 flags;
    /* 0x04 */ Vec pos;
    /* 0x10 */ f32 scale;
    /* 0x14 */ f32 angle;
} BobbingBowLoonsPlayerWork;

typedef struct BobbingBowLoonsCamWork {
    /* 0x00 */ f32 x;
    /* 0x04 */ char unk04[0x10];
    /* 0x14 */ f32 y;
    /* 0x18 */ char unk18[0x10];
    /* 0x28 */ f32 z;
} BobbingBowLoonsCamWork;

typedef struct BobbingBowLoonsShotWork {
    /* 0x00 */ f32 x[5];
    /* 0x14 */ f32 y[5];
    /* 0x28 */ f32 z[5];
    /* 0x3C */ u32 flags[5];
    /* 0x50 */ f32 angle;
    /* 0x54 */ f32 ropeX;
    /* 0x58 */ f32 ropeY;
} BobbingBowLoonsShotWork;

typedef struct BowLoonPop {
    Vec pos;
    s32 flags;
    f32 scale;
    s32 timer;
} BowLoonPop;

typedef struct BobOfs {
    f32 x;
    f32 y;
} BobOfs;

typedef struct BbHookWork {
    u32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 rot;
} BbHookWork;

typedef struct BowLoonsPartPos {
    /* 0x00 */ f32 x[5];
    /* 0x14 */ f32 y[5];
    /* 0x28 */ f32 z[5];
} BowLoonsPartPos;

typedef struct BblBalloons {
    /* 0x00 */ u32 flags[5];
    /* 0x14 */ f32 x[5];
    /* 0x28 */ f32 y[5];
    /* 0x3C */ f32 z[5];
    /* 0x50 */ f32 angle[5];
    /* 0x64 */ f32 speed[5];
    /* 0x78 */ f32 riseSpeed;
} BblBalloons;

typedef struct BblBalloonFx {
    /* 0x00 */ f32 x[5];
    /* 0x14 */ f32 y[5];
    /* 0x28 */ f32 z[5];
} BblBalloonFx;

typedef struct BblClouds {
    /* 0x00 */ f32 x[8];
    /* 0x20 */ f32 y[8];
    /* 0x40 */ f32 z[8];
} BblClouds;

typedef struct BblShadows {
    /* 0x00 */ f32 x[7];
    /* 0x1C */ f32 y[7];
    /* 0x38 */ f32 z[7];
} BblShadows;

typedef struct BblEsprite {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s16 unk04;
    /* 0x06 */ char unk06[0x1E];
} BblEsprite; // sizeof 0x24

#endif
