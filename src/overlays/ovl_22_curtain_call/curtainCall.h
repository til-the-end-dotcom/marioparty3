#ifndef CURTAINCALL_H
#define CURTAINCALL_H

#include "ultra64.h"
#include "game/object.h"

// Curtain Call (overlay curtain_call).
//
// A memory game for four players. Koopas, Goombas and Boos parade across the stage behind the
// curtain, then a question asks which kind was in a given place, counted from one end. Each
// player scrolls through the three kinds with the stick, presses A to lock the choice in and B
// to change it. A player who answers wrongly is out. There are up to three rounds with longer
// parades; the game also ends early once three players are out before the last round. Every
// player still in at the end gets 10 coins; if all four are out it is a draw.
//
// curtainCall_State: 0 "start" message, 1 wait for it, 2 rounds, 3 "finish" message, 4 count the
// winners, 5 draw, 6 winners, 7 leave.
// curtainCall_Phase (within a round): 0 set up, 1 parade, 2 Toad, the host, comes in, 3 answering,
// 4 host leaves, 5 curtain opens, 6 show the answer.

typedef struct CurtainCallEntry {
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
} CurtainCallEntry; // sizeof 0x84

typedef struct CurtainCallHighlight {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 alpha;
} CurtainCallHighlight;

typedef struct CurtainCallParadeSlot {
    /* 0x00 */ s8 active;
    /* 0x01 */ s8 id;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ omObjData *obj;
} CurtainCallParadeSlot; // sizeof 0x8

typedef struct CurtainCallPlayer {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 out;
    /* 0x06 */ s16 motion;
    /* 0x08 */ s16 scrollDir;
    /* 0x0A */ s16 bubbleStep;
    /* 0x0C */ s16 comDone;
    /* 0x0E */ s16 comPlan;
    /* 0x10 */ s16 comDir;
    /* 0x12 */ s16 revealTime;
    /* 0x14 */ s16 outMotionStep;
    /* 0x16 */ s16 soundDone;
    /* 0x18 */ char pad18[0x2C];
    /* 0x44 */ f32 scrollX;
    /* 0x48 */ f32 bubbleY;
    /* 0x4C */ char pad4C[0x10];
    /* 0x5C */ Vec scale;
    /* 0x68 */ char pad68[0x1C];
} CurtainCallPlayer; // sizeof 0x84

typedef struct CurtainCallActor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 hopStep;
    /* 0x06 */ s16 hopDelay;
    /* 0x08 */ char pad08[0xE];
    /* 0x16 */ s16 soundDone;
    /* 0x18 */ char pad18[0x44];
    /* 0x5C */ Vec scale;
    /* 0x68 */ char pad68[0x1C];
} CurtainCallActor; // sizeof 0x84

typedef struct CurtainCallPlayerOut {
    omObjData *obj;
    s16 out;
    char pad6[0x7E];
} CurtainCallPlayerOut;

typedef struct MgCamDef {
    /* 0x00 */ f32 scissor[4];
    /* 0x10 */ f32 viewport[6];
    /* 0x28 */ f32 fov;
} MgCamDef; // sizeof 0x2C

#endif
