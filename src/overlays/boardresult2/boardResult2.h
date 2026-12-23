#ifndef BOARDRESULT2_H
#define BOARDRESULT2_H

#include "ultra64.h"
#include "game/object.h"

// Board results, four players (overlay boardresult2).
//
// Shows the final places with each player's stars and coins: the rows slide in from last place
// to first, then the title drops. Any player can press Start to switch to the statistics pages
// and back, and A leaves from the results. When all four are computer-controlled the screen
// leaves by itself after 60 frames. The statistics pages show 13 per player values, four at a time, with
// the best in another colour, and Tumble comments on the one under the cursor.
//
// kakusiMasuItemHis (a main segment array) holds the order here: index is the place, value is
// the player. The duelresult2 overlay is the two player version.

typedef struct MotionLinkWork {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ char unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ char unk_0B;
} MotionLinkWork; // sizeof 0xC

typedef struct BoardResultSprites {
    /* 0x00 */ char unk00[0xA];
    /* 0x0A */ s16 group;
    /* 0x0C */ s16 *sprites;
} BoardResultSprites;

#endif
