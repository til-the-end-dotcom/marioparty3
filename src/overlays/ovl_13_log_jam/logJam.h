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
// Players are numbered by slot: two per team, with role 0 the tosser and 1 the chopper.
//
// Player states of the tosser: 0 start a toss, 1 pick up a log, 2 wait for the toss button,
// 3 throw it and walk back, 4 wrong button. Of the chopper: 5 wait, 6 get ready, 7 wait for a
// button, 8 swing, 9 wrong button, 10 after a chop, 11 after a mistake, 12 after swinging at
// nothing. Both: 13 to 17 are the end of the game (put the log down, jump, react).
//
// The HmfModel fields used here: unk02 motion, unk03 motion flags, unk04 next motion (0xFF none),
// unk0C length and unk0E time of the blend, unk18 flags (4 hides it), unk40 frame, unk44 speed.
//
// Computer players write pad input in logJam_ComTosserInput and logJam_ComChopperInput.

typedef struct LogJamTally {
    /* 0x00 */ s16 index;
    /* 0x02 */ s16 group;
    /* 0x04 */ s16 timer;
    /* 0x06 */ s16 newMark;
    /* 0x08 */ s16 score;
    /* 0x0A */ s16 shownScore;
} LogJamTally; // sizeof 0xC

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} RGBA;

typedef struct LogJamTeamWork {
    /* 0x00 */ void *tosser;
    /* 0x04 */ void *chopper;
    /* 0x08 */ void *tosserSlot;
    /* 0x0C */ void *chopperSlot;
    /* 0x10 */ s16 side;
    /* 0x12 */ s16 score;
    /* 0x14 */ s16 unused14;
    /* 0x16 */ s16 log;
    /* 0x18 */ s16 logKind;
    /* 0x1A */ s16 frame;
    /* 0x1C */ s16 flyingModel;
    /* 0x1E */ s16 unused1E;
    /* 0x20 */ s16 timer;
    /* 0x22 */ char unk22[2];
    /* 0x24 */ Vec pos;
    /* 0x30 */ f32 rotX;
    /* 0x34 */ f32 rotY;
    /* 0x38 */ f32 rotZ;
    /* 0x3C */ f32 velY;
    /* 0x40 */ f32 rotXVel;
    /* 0x44 */ f32 rotYVel;
} LogJamTeamWork;

typedef struct LogJamSlot {
    /* 0x00 */ s16 index;
    /* 0x02 */ s16 role;
    /* 0x04 */ s16 side;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ s16 state;
    /* 0x0A */ char unk0A[0xE];
    /* 0x18 */ s16 player;
    /* 0x1A */ char unk1A[0x1E];
} LogJamSlot;

typedef struct LogJamPlayerTimer {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ u16 timer;
} LogJamPlayerTimer;

typedef struct LogJamLog {
    /* 0x00 */ s16 id;
    /* 0x02 */ s16 model[3];
    /* 0x08 */ s16 active;
    /* 0x0A */ s16 kind;
    /* 0x0C */ s16 state;
    /* 0x0E */ s16 timer;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec rot;
    /* 0x28 */ Vec vel;
    /* 0x34 */ struct {
        /* 0x34 */ s16 side;
        /* 0x36 */ char pad36[0x1C];
        /* 0x52 */ s16 step;
    } half;
    /* 0x54 */ struct {
        /* 0x54 */ f32 rotVel;
        /* 0x58 */ f32 amplitude;
        /* 0x5C */ f32 decay;
        /* 0x60 */ f32 angle;
        /* 0x64 */ f32 speed;
        /* 0x68 */ f32 restRot;
        /* 0x6C */ char pad6C[8];
    } rock;
    /* 0x74 */ void (*func)(struct LogJamLog *);
} LogJamLog; // sizeof 0x78

typedef struct LogJamPartnerView {
    /* 0x00 */ char unk00[0x1E];
    /* 0x1E */ s16 isCpu;
} LogJamPartnerView;

typedef struct LogJamComTeamView {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ LogJamPartnerView *tosserSlot;
    /* 0x0C */ LogJamPartnerView *chopperSlot;
    /* 0x10 */ char unk10[6];
    /* 0x16 */ s16 log;
    /* 0x18 */ u16 logKind;
} LogJamComTeamView;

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
    /* 0x28 */ s16 comTimer;
    /* 0x2A */ s16 comInterval;
    /* 0x2C */ u16 comButtons;
    /* 0x2E */ s16 comWrongs;
    /* 0x30 */ s16 comMaxWrongs;
} LogJamCpuWork;

typedef struct LogJamSprites {
    /* 0x00 */ s16 backSprite;
    /* 0x02 */ s16 frontSprite;
    /* 0x04 */ s16 cloudSprite;
    /* 0x06 */ s16 tallySprite;
    /* 0x08 */ s16 shadeSprite;
    /* 0x0A */ s16 cloudShadeSprite;
    /* 0x0C */ s16 puffSprite;
    /* 0x0E */ s16 missSprite;
} LogJamSprites;

typedef struct LogJamMgInfo {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ s8 unk01;
    /* 0x02 */ char unk02[0x26];
} LogJamMgInfo; // sizeof 0x28

#endif
