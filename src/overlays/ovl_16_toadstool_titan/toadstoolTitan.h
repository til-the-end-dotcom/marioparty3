#ifndef TOADSTOOLTITAN_H
#define TOADSTOOLTITAN_H

#include "ultra64.h"
#include "overlays/minigame.h"
#include "game/object.h"

// Toadstool Titan (overlay toadstool_titan).
//
// Four players jump on a ring of toadstools. One toadstool sets off the big mushroom item: the
// player who triggered it grows into a giant for a while and can flatten the others. The round
// goes on until there is a winner or the time runs out.
//
// toadstoolTitan_State is run by toadstoolTitan_Main (intro, start, play, finish, celebrate,
// draw, time up, exit). toadstoolTitan_ItemState (0 to 9) is the state of the mushroom item,
// run by toadstoolTitan_PlayMain: 0 opening, 1 toadstools can be pressed, 2 the right one was
// pressed, 3 the player grows, 4 growing, 5 giant, 6 shrinking, 7 reset, 9 round over.
//
// toadstoolTitan_StoolState (one per toadstool): 0 down, 1 up, 2 the one that triggers the
// item, 3 pressed.

typedef struct ToadstoolTitanWork {
    /* 0x00 */ char unk00[0x24];
    /* 0x24 */ f32 unk24;
    /* 0x28 */ char unk28[4];
    /* 0x2C */ f32 unk2C;
} ToadstoolTitanWork;

#endif
