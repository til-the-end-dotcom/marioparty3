#ifndef OVL_35_BABY_BOWSER_BONKERS_H
#define OVL_35_BABY_BOWSER_BONKERS_H

// Baby Bowser Bonkers (2 player minigame).
//
// Fourteen holes in a floor over lava push up Baby Bowser dolls for a short time. The players
// jump and stomp them: each doll landed on is squashed, bounces the player up and counts one
// point. The dolls come in preset waves that get busier as time runs out. After 30 seconds the
// player with more stomps wins 10 coins; a tie has no winner.
//
// Names and comments come from reading the code. The original names are not known.

// babyBowserBonkers_State.
enum {
    BONKERS_WAIT = -1,
    BONKERS_WIPE_IN = 0,
    BONKERS_START = 1,
    BONKERS_PLAY = 2,
    BONKERS_FINISH = 3,
    BONKERS_RESULT = 4,
    BONKERS_RESULT_WAIT = 5,
    BONKERS_LEAVE = 6
};

// Doll states.
enum {
    DOLL_HIDDEN = 0,
    DOLL_RISING = 1,
    DOLL_UP = 2,
    DOLL_SINKING = 3,
    DOLL_SQUASHED = 4,
    DOLL_VANISHING = 5
};

// How a character finished.
enum {
    PLAYER_NONE = -1,
    PLAYER_WON = 0,
    PLAYER_LOST = 1
};

#endif
