#ifndef SWINGNSWIPE_H
#define SWINGNSWIPE_H

#include "ultra64.h"
#include "game/object.h"

// Swing 'n' Swipe (overlay swing_n_swipe).
//
// A game for one player (the one in group 0). Five runners each carry a treasure box worth a
// different amount of coins. The amounts are shown first; then the runners take the boxes and
// wander off. The player chases them and presses A to swing a hammer. The first runner hit
// loses their box, and its amount goes to bonusCoin. If no runner is hit within 10 seconds,
// bonusCoin is -1.
//
// swingNSwipe_Result: 0 a runner was hit, 1 none.
// swingNSwipe_RunnerState: 1 walking in, 2 wandering, 3 lining up after a miss, 4 running away,
// 5 one runner was hit.

typedef struct SwingNSwipeBox {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 amountModel;
    /* 0x04 */ s16 shadow;
    /* 0x06 */ s16 unused06;
} SwingNSwipeBox;

typedef struct SwingNSwipeRunner {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 shadow;
} SwingNSwipeRunner;

typedef struct SwingSpr24 {
    /* 0x00 */ u16 model;
    /* 0x02 */ char unk02[0x22];
} SwingSpr24; // sizeof 0x24

#endif
