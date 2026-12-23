#ifndef OVL_38_CROWD_COVER_H
#define OVL_38_CROWD_COVER_H

// Crowd Cover (1 vs 1 minigame).
//
// A picture is hidden behind a crowd of 30, and three possible answers are shown below it. The
// picture fades in within about a second, and members of the crowd leave over 30 seconds. Each
// player gets one answer: Z for the left one, B for the middle one, A for the right one. The first
// answer ends the game: if it is right that player wins, and if it is wrong the other player wins.
// If both answer in the same frame, one of the two answers is dropped at random. The winner gets
// 10 coins. If nobody answers in time it is a draw.
//
// The crowd has three variants, which differ in pictures, sounds and the way members leave.
//
// The "Billboard" functions are a small system for flat sprites in the 3D view. The same code is
// also in the fowl_play and popgun_pickoff overlays.
//
// Names and comments come from reading the code. The original names are not known.

// crowdCover_Step.
enum {
    CROWD_STEP_INIT = 0,
    CROWD_STEP_START = 1,
    CROWD_STEP_PLAY = 2,
    CROWD_STEP_ANSWERED = 3,
    CROWD_STEP_REVEAL = 4,
    CROWD_STEP_RESULT_WAIT = 5,
    CROWD_STEP_FADE = 6,
    CROWD_STEP_EXIT = 7
};

// State of a member of the crowd.
enum {
    CROWD_STATE_DECIDE = 0,
    CROWD_STATE_STAND = 1,
    CROWD_STATE_SET_OFF = 2,
    CROWD_STATE_WALK = 3,
    CROWD_STATE_LEAVE = 4,
    CROWD_STATE_BURST = 5,
    CROWD_STATE_GONE = 6
};

#endif
