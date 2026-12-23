#ifndef OVL_32_POPGUN_PICKOFF_H
#define OVL_32_POPGUN_PICKOFF_H

// Popgun Pick-Off (1 vs 1 minigame).
//
// Two players stand in front of a stall with nine windows. Holding the stick picks a window and A
// shoots a pellet at it. Targets come out of the windows: each pellet that hits an ordinary target
// is a point (at most ten from one target), and hitting the other kind loses ten points, but never
// goes below zero. After 30 seconds the higher score wins and gets 10 coins; equal scores are a
// draw.
//
// The "Billboard" functions are a small system for flat sprites in the 3D view. The same code is
// also in the fowl_play and crowd_cover overlays.
//
// Names and comments come from reading the code. The original names are not known.

// popgunPickoff_Step.
enum {
    POPGUN_STEP_INIT = 0,
    POPGUN_STEP_START = 1,
    POPGUN_STEP_PLAY = 2,
    POPGUN_STEP_TIME_UP = 3,
    POPGUN_STEP_RESULT = 4,
    POPGUN_STEP_RESULT_WAIT = 5,
    POPGUN_STEP_FADE = 6,
    POPGUN_STEP_EXIT = 7
};

// State of a window's target.
enum {
    POPGUN_TARGET_NONE = 0,
    POPGUN_TARGET_APPEAR = 1,
    POPGUN_TARGET_UP = 2,
    POPGUN_TARGET_FALL = 3,
    POPGUN_TARGET_CLOSE = 4
};

// Kind of target.
#define POPGUN_KIND_SCORE 0
#define POPGUN_KIND_PENALTY 1

// State of a pellet.
enum {
    POPGUN_SHOT_FREE = 0,
    POPGUN_SHOT_FLY = 1,
    POPGUN_SHOT_BOUNCE = 2,
    POPGUN_SHOT_END = 3
};

#endif
