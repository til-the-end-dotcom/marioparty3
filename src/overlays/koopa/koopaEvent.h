#ifndef KOOPAEVENT_H
#define KOOPAEVENT_H

#include "ultra64.h"
#include "game/object.h"

// Bowser space event on a board (overlay koopa).
//
// Bowser visits the player who landed there. A player with no coins gets some. Otherwise a
// roulette of five windows, lit in turn, picks what happens. Two windows are always "the player
// pays coins", one is "nothing", and two are drawn from: everyone pays coins, a Bowser Suit, a
// Bowser Phone (sometimes two), everyone's dice slowed, everyone reversed, players swap spaces,
// and all coins shared equally.
//
// "Nothing" only comes up on the 1 in 70 visits where it is forced to. On all others the roulette
// skips it, whenever the button is pressed.

typedef struct KoopaEventRect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} KoopaEventRect; // sizeof 0x8

typedef struct UnkBowser2 {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
} UnkBowser2; // sizeof 0x24

#endif
