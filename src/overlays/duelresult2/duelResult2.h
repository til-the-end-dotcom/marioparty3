#ifndef DUELRESULT2_H
#define DUELRESULT2_H

#include "ultra64.h"
#include "game/object.h"

// Board results, two players (overlay duelresult2).
//
// The two player version of the boardresult2 overlay, used with players 0 and 1. It shows each
// player's result, and Start switches to the statistics pages and back. A leaves from the
// results. When both players are computer-controlled it leaves by itself after 60 frames.

typedef struct MotionLinkWork {
    /* 0x00 */ s16 dataNo;
    /* 0x02 */ s16 frame;
    /* 0x04 */ s16 bank;
    /* 0x06 */ s16 time;
    /* 0x08 */ char unk_08[2];
    /* 0x0A */ u8 flags;
    /* 0x0B */ char unk_0B;
} MotionLinkWork; // sizeof 0xC

typedef struct BoardResultSprites {
    /* 0x00 */ char unk00[0xA];
    /* 0x0A */ s16 group;
    /* 0x0C */ s16 *sprites;
} BoardResultSprites;

#endif
