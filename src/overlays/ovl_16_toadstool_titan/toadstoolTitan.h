#ifndef TOADSTOOLTITAN_H
#define TOADSTOOLTITAN_H

#include "ultra64.h"
#include "overlays/minigame.h"
#include "game/object.h"

// Toadstool Titan (overlay toadstool_titan).
//
// Nine brick blocks hang over the floor, one in the middle and eight around it. The four players
// jump into them from below to smash them. Two blocks hold a Super Mushroom. When one of those is
// hit, the other blocks vanish, and the mushroom moves over the floor and bounces off its edges.
// The first player to touch it becomes a giant for 150 frames. The giant charges in a straight line
// and knocks out the players it touches. Afterwards nine new blocks appear. The giant who leaves
// nobody else in the game wins 10 coins. If the time runs out first it is a draw.
//
// toadstoolTitan_State is run by toadstoolTitan_Main (intro, start, play, finish, celebrate,
// draw, time up, exit). toadstoolTitan_ItemState is the state of the mushroom, run by
// toadstoolTitan_PlayMain: 0 opening, 1 blocks can be hit, 2 a mushroom block was hit and the
// mushroom is on its way, 3 a player caught it, 4 growing, 5 giant, 6 shrinking, 7 the blocks
// come back, 9 round over.
//
// toadstoolTitan_BlockState (one per block): 0 gone, 1 there, 2 holds a mushroom, 3 the mushroom
// block that was hit.
//
// toadstoolTitan_ComState (one per computer player): 0 and 1 choose a block, 2 walk to it,
// 3 jump; as the giant 4 choose a player, 5 chase, 6 charge; against the giant 7 wait, 8 go to a
// corner, 9 the same while the giant charges; 10 wait, 11 and 12 go after the mushroom; 13 out.

typedef struct ToadstoolTitanWork {
    /* 0x00 */ char unk00[0x24];
    /* 0x24 */ f32 unk24;
    /* 0x28 */ char unk28[4];
    /* 0x2C */ f32 unk2C;
} ToadstoolTitanWork;

#endif
