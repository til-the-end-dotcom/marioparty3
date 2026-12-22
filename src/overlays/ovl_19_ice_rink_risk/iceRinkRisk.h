#ifndef ICERINKRISK_H
#define ICERINKRISK_H

#include "ultra64.h"
#include "game/object.h"

// Ice Rink Risk (overlay ice_rink_risk).
//
// Four players skate on an ice rink while hazards slide around and bounce off the walls. A new
// hazard starts every 300 frames. A player who is hit flies off the rink. The game ends when at
// most one player is left.
//
// Skating has momentum, so the stick input is kept and fed back to the movement. Computer
// players steer away from the nearest hazard; how early they react depends on their level.

typedef struct IceRinkF24Work {
    /* 0x00 */ char unk00[0x53];
    /* 0x53 */ u8 unk53;
} IceRinkF24Work;

typedef struct IceRinkF24Player {
    /* 0x00 */ char unk00[0x14];
    /* 0x14 */ f32 unk14;
} IceRinkF24Player;

typedef struct IceRinkBounceWork {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 speed;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 bounces;
    /* 0x44 */ char unk44[4];
    /* 0x48 */ f32 size;
    /* 0x4C */ char unk4C[0xA];
    /* 0x56 */ u16 slot;
} IceRinkBounceWork;

#endif
