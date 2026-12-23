#ifndef MGRESULTBOARD_H
#define MGRESULTBOARD_H

#include "ultra64.h"
#include "game/object.h"

// Standings shown after a mini-game played on a board (overlay mgresultboard).
//
// Four rows show place, face, stars and coins, ranked by stars and then coins. Each player's
// mini-game and bonus coins are counted up and added to their total (at most 999), then the
// rows move into the new order. Holding A, or having four CPU players, speeds it up.
//
// Every changing part (place, face, digit) is a pair of models: the front one shows the current
// value while the back one gets the next, and they swap places when the turn is over.


typedef struct MgResultRank {
    /* 0x00 */ s8 playerNo;
    /* 0x01 */ s8 place;
    /* 0x02 */ s8 character;
    /* 0x03 */ s8 expression;
    /* 0x04 */ s16 star;
    /* 0x06 */ s16 coin;
    /* 0x08 */ s16 gameCoin;
    /* 0x0A */ s16 bonusCoin;
} MgResultRank; // sizeof 0x0C

#endif
