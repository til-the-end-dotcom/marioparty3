#ifndef TIDALTOSS_H
#define TIDALTOSS_H

#include "ultra64.h"
#include "overlays/minigame.h"
#include "game/object.h"

// Tidal Toss (overlay tidal_toss).
//
// One player stands on a float in the middle of a round pool. The other three are around the
// ring. The middle player jumps and pounds the float to send ring waves outward; the size of the
// wave depends on how high the jump was. The others jump over the waves. A player pushed too far
// out is knocked out. The middle player wins by knocking out all three within 30 seconds;
// otherwise all three of the others win, also those who were knocked out.
//
// tidalToss_State: 0 fade in, 1 "start" message, 2 play, 3 "finish" message, 4 and 5 result,
// 6 fade out, 7 exit.
//
// The water is a model whose vertices are rebuilt once at the start (three frames of set up) and
// then raised every frame by up to eight waves.
//
// Computer players have their own input functions (tidalToss_ComSoloInput for the middle
// player, tidalToss_ComRingInput for the others), which write pad input for the shared player code.

typedef struct TidalTossWork {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ char unk05[0xAF];
} TidalTossWork; // sizeof 0xB4

#endif
