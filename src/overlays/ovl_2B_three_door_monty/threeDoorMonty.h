#ifndef THREEDOORMONTY_H
#define THREEDOORMONTY_H

#include "ultra64.h"
#include "game/object.h"

// Three Door Monty (overlay three_door_monty).
//
// Four players, each for themselves. The runners are Toad, a Koopa and a Boo that can turn
// see-through. They shuffle and end up behind three doors, then a picture shows which one to
// find. Each player picks a door (A, B or Z) within about five seconds. Choosing no door or the
// wrong door puts a player out. If two or more players chose correctly, only the fastest stays in,
// or all who tie for fastest (times are compared to the nearest 10 ms). bonusCoin holds the final
// place, 0 for first.
//
// threeDoorMonty_Step: 1 runners walk in, 2 start message, 3 shuffle, 4 show the picture,
// 5 picture opens, 6 players choose, 7 judge, 10 or 11 finish message, 12 wait, 13 leave.
// The door numbers are 0 (Z), 1 (B) and 2 (A).

typedef struct ThreeDoorMontyRunner {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 motion;
    /* 0x06 */ s16 state;
    /* 0x08 */ s16 door;
    /* 0x0A */ s16 prevDoor;
    /* 0x0C */ char unk0C[2];
    /* 0x0E */ s16 wait;
    /* 0x10 */ char unk10[4];
    /* 0x14 */ s16 unused14;
    /* 0x16 */ s16 turnTime;
    /* 0x18 */ f32 riseSpeed;
    /* 0x1C */ f32 angle;
    /* 0x20 */ f32 shadowScale;
    /* 0x24 */ f32 floor;
    /* 0x28 */ char unk28[0x14];
    /* 0x3C */ f32 turnSpeed;
    /* 0x40 */ char unk40[0x44];
} ThreeDoorMontyRunner; // sizeof 0x84

typedef struct ThreeDoorMontySlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 digit;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 door;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ f32 scale;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ f32 shadowScale;
    /* 0x24 */ f32 floor;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s16 spriteFile;
    /* 0x42 */ s16 sprite;
    /* 0x44 */ Vec unk_44;
    /* 0x50 */ Vec unk_50;
    /* 0x5C */ Vec unk_5C;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ Vec unk_78;
} ThreeDoorMontySlot; // sizeof 0x84

typedef struct ThreeDoorMontyDoor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 state;
    /* 0x06 */ s16 open;
    /* 0x08 */ char unk08[0x7C];
} ThreeDoorMontyDoor; // sizeof 0x84

typedef struct ThreeDoorMontyPlayer {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 motion;
    /* 0x06 */ s16 door;
    /* 0x08 */ s16 outKind; // 1 no choice, 2 wrong door, 3 too slow, 10 walking off, 50 gone
    /* 0x0A */ char unk0A[8];
    /* 0x12 */ s16 time;
    /* 0x14 */ s16 playing;
    /* 0x16 */ s16 score;
    /* 0x18 */ char unk18[0x6C];
} ThreeDoorMontyPlayer; // sizeof 0x84

#endif
