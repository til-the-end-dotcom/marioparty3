#ifndef VINEWITHME_H
#define VINEWITHME_H

#include "ultra64.h"
#include "overlays/minigame.h"
#include "game/object.h"

// Vine with Me (overlay vine_with_me).
//
// Two players race by swinging along a course of 16 vines of random length to the goal. The screen
// is split, one half and one camera for each. Pressing A at the right point of a swing lets go and
// carries the swinger to the next vine. A swinger who misses falls and starts again from the vine
// they let go of. The first to land on the goal gets 10 coins; after 3 minutes it is a draw.
//
// vineWithMe_Winner: 0 while nobody has landed, then 1 or 2 for the winner's side (4 for a moment, to
// see if the other lands on the same frame; then it is picked at random). Once play has ended it is
// the winner's side, 0 or 1, or 2 for a draw.
//
// vineWithMe_State:
//   0 VW_STATE_INTRO   opening scene
//   1 VW_STATE_READY   "start" message
//   2 VW_STATE_PLAY    the race, with a time limit
//   3 VW_STATE_FINISH  "finish" message
//   4 VW_STATE_WIN     the camera moves in on the winner
//   5 VW_STATE_DRAW    time ran out
//   6 VW_STATE_EXIT    fade out
//
// vineWithMe_SwingPhase (per player): 0 flying, 1 holding a vine, 2 standing (on the
// platform of the intro or on the goal).

typedef struct {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s16 unk04;
    /* 0x06 */ char unk06[0x1E];
} D_800CD1DC_main_Struct; // Size 0x24

typedef struct {
    /* 0x00 */ s8 order;
    /* 0x01 */ s8 side;
    /* 0x02 */ s8 pad;
    /* 0x03 */ s8 chr;
    /* 0x04 */ s8 cpuLevel;
    /* 0x05 */ char unk05[1];
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0C */ s32 winMotion;
} VineWithMeSwinger; // Size 0x10

// Required to align BSS.
typedef struct {
    s16 unk00[17];
    u8 plantSide[8];
} VineWithMeSprites;

// States of vineWithMe_Main.
enum {
    VW_STATE_INTRO,
    VW_STATE_READY,
    VW_STATE_PLAY,
    VW_STATE_FINISH,
    VW_STATE_WIN,
    VW_STATE_DRAW,
    VW_STATE_EXIT,
};

#endif
