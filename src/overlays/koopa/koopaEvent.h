#ifndef KOOPAEVENT_H
#define KOOPAEVENT_H

#include "ultra64.h"
#include "game/object.h"

// Bowser space event on a board (overlay koopa).
//
// Bowser visits the player who landed there. A player with no coins gets some. Otherwise a
// roulette of five windows, lit in turn, picks what happens: the player pays coins, everyone
// pays coins, a Bowser Suit, a Bowser Phone (sometimes two), everyone's dice slowed, everyone
// reversed, players swap spaces, all coins shared equally, or nothing at all.

typedef struct UnkBowser {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
} UnkBowser; // sizeof 0x8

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
