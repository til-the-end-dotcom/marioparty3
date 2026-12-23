#ifndef OVL_0E_HYPER_HYDRANTS_H
#define OVL_0E_HYPER_HYDRANTS_H

// Hyper Hydrants (2 vs 2 minigame).
//
// Each team has one half of the screen. One partner pumps by pressing A and B (or Z) in turn,
// which builds water pressure; the other turns the hose with the Control Stick and, holding A,
// sprays a wider but shorter fan. Big fireballs drop in and let out small flames of three sizes,
// which roam the team's half and come back after being put out. Each flame a team puts out adds
// one to its counter. After 30 seconds the team with the higher counter wins; equal is a draw.
//
// Names and comments come from reading the code. The original names are not known.

// A pumper's current stroke. A plays the pumping motion forward, B or Z plays it backward.
enum {
    PUMP_STILL = 0,
    PUMP_STROKE_A = 1,
    PUMP_STROKE_B = 2
};

// Where a small flame is heading.
enum {
    FLAME_NEARER = 0,
    FLAME_AWAY = 1,
    FLAME_ENTERING = 2
};

// The big fireball's state.
enum {
    BIG_FIREBALL_DROP = 0,
    BIG_FIREBALL_BOUNCE = 1,
    BIG_FIREBALL_STILL = 2
};

#endif
