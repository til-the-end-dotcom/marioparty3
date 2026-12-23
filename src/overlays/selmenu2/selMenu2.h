#ifndef SELMENU2_H
#define SELMENU2_H

#include "ultra64.h"
#include "game/object.h"

// Developer menu for starting mini-games (overlay selmenu2), another copy of selmenu.
//
// A text list of mini-games in eight categories, with a setup screen for the four players
// (controller, team, CPU level, coins) and a character selection with rotating models. The
// helpers have the same names as in selmenu. Opening it gives every player 5 stars and empties the
// bank.
//
// selMenu2_Input bits: 1 up, 2 down, 4 left, 8 right, 0x10 A, 0x20 B, 0x40 Z, 0x80 Start.

typedef struct Selmenu2Se {
    /* 0x00 */ s16 seNo;
    /* 0x02 */ s8 unk02;
    /* 0x03 */ s8 pitch;
} Selmenu2Se;

typedef struct Selmenu2Game {
    /* 0x00 */ u8 state;
    /* 0x01 */ char unk01;
    /* 0x02 */ u8 mgNo;
    /* 0x03 */ char unk03[3];
    /* 0x06 */ s16 ovl;
    /* 0x08 */ char unk08[4];
    /* 0x0C */ char *name;
} Selmenu2Game;

#endif
