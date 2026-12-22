#ifndef LOGJAM_H
#define LOGJAM_H

#include "ultra64.h"
#include "game/object.h"

// Log Jam (overlay log_jam).
//
// Two teams of two, 30 seconds. One player of each team tosses logs onto the team's stump. There
// are three kinds of log, and the other player has to press the matching button (A, B or Z) to
// chop it. The right button splits the log and scores it; the wrong one costs a short delay. The
// team with more chopped logs wins, and each of its two players gets 10 coins. On a
// tie nobody does. The score is shown as tally marks and stops at 29.
//
// logJam_State: -1 wait, 0 fade in, 1 "start" message, 2 play, 3 "finish" message, 4 show the
// winners, 5 wait for the message, 6 fade out, 7 leave.
//
// Player states of the tosser: 0 start a toss, 1 pick up a log, 2 wait for the toss button,
// 3 throw it and walk back, 4 wrong button. Of the chopper: 5 wait, 6 get ready, 7 wait for a
// button, 8 swing, 9 wrong button, 10 after a chop, 11 after a mistake, 12 after swinging at
// nothing. Both: 13 to 17 are the end of the game (put the log down, jump, react).
//
// Computer players write pad input in logJam_ComTosserInput and logJam_ComChopperInput.

typedef struct UnkLogJam0C {
    /* 0x00 */ s16 index;
    /* 0x02 */ s16 group;
    /* 0x04 */ s16 timer;
    /* 0x06 */ s16 member;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 prev;
} UnkLogJam0C; // sizeof 0xC

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} RGBA;

typedef struct LogJamPlayerWork {
    /* 0x00 */ void *unk00;
    /* 0x04 */ void *unk04;
    /* 0x08 */ void *unk08;
    /* 0x0C */ void *unk0C;
    /* 0x10 */ s16 side;
    /* 0x12 */ s16 score;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 entry;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 frame;
    /* 0x1C */ s16 model;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 timer;
    /* 0x22 */ char unk22[2];
    /* 0x24 */ Vec pos;
    /* 0x30 */ f32 rotX;
    /* 0x34 */ f32 rotY;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 velY;
    /* 0x40 */ f32 rotXVel;
    /* 0x44 */ f32 rotYVel;
} LogJamPlayerWork;

typedef struct LogJamSlot {
    /* 0x00 */ s16 index;
    /* 0x02 */ s16 type;
    /* 0x04 */ s16 side;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ s16 unk08;
    /* 0x0A */ char unk0A[0xE];
    /* 0x18 */ s16 player;
    /* 0x1A */ char unk1A[0x1E];
} LogJamSlot;

typedef struct LogJamWorkC {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ u16 timer;
} LogJamWorkC;

typedef struct LogJamEntry78 {
    /* 0x00 */ s16 id;
    /* 0x02 */ s16 model[3];
    /* 0x08 */ s16 active;
    /* 0x0A */ s16 row;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec scale;
    /* 0x28 */ Vec unk28;
    /* 0x34 */ struct {
        /* 0x34 */ s16 side;
        /* 0x36 */ char unk02[0x1C];
        /* 0x52 */ s16 timer;
    } unk34;
    /* 0x54 */ struct {
        /* 0x54 */ f32 vel;
        /* 0x58 */ f32 amp;
        /* 0x5C */ f32 decay;
        /* 0x60 */ f32 angle;
        /* 0x64 */ f32 speed;
        /* 0x68 */ f32 base;
        /* 0x6C */ char unk18[8];
    } unk54;
    /* 0x74 */ void (*unk74)(struct LogJamEntry78 *);
} LogJamEntry78; // sizeof 0x78

typedef struct LogJamCpuParams {
    /* 0x00 */ char unk00[0x1E];
    /* 0x1E */ s16 mode;
} LogJamCpuParams;

typedef struct LogJamCpuCtx {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ LogJamCpuParams *params;
    /* 0x0C */ LogJamCpuParams *params2;
    /* 0x10 */ char unk10[6];
    /* 0x16 */ s16 forced;
    /* 0x18 */ u16 forcedButton;
} LogJamCpuCtx;

typedef struct LogJamCpuWork {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ s16 state;
    /* 0x0A */ char unk0A[0x10];
    /* 0x1A */ s16 pad;
    /* 0x1C */ char unk1C[4];
    /* 0x20 */ s16 level;
    /* 0x22 */ char unk22[2];
    /* 0x24 */ u16 button;
    /* 0x26 */ char unk26[2];
    /* 0x28 */ s16 timer;
    /* 0x2A */ s16 interval;
    /* 0x2C */ u16 buttons;
    /* 0x2E */ s16 streak;
    /* 0x30 */ s16 maxStreak;
} LogJamCpuWork;

typedef struct LogJamWork10 {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 digits;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 sprite;
    /* 0x0E */ s16 sprite2;
} LogJamWork10;

typedef struct LogJamMgInfo {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ s8 unk01;
    /* 0x02 */ char unk02[0x26];
} LogJamMgInfo; // sizeof 0x28

#endif
