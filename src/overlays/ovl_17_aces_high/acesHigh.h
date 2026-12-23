#ifndef OVL_17_ACES_HIGH_H
#define OVL_17_ACES_HIGH_H

// Aces High (4 player minigame).
//
// Airplane dogfight with a quarter of the screen each and a map in the middle. The Control Stick
// steers, A speeds up and B slows down. Pressing Z fires a shot; holding Z for a second and
// letting go launches a homing missile. A plane takes two hits before it is shot down. A plane that flies too far out
// is turned around. The last plane flying wins. After 60 seconds the flying plane with the most
// hits left wins, and a tie for the most is a draw.
//
// Names and comments come from reading the code. The original names are not known.

// A plane's status.
enum {
    PLANE_FLYING = 0,
    PLANE_OUT_OF_BOUNDS = 1,
    PLANE_RETURNING = 2,
    PLANE_HIT = 3,
    PLANE_SHOT_DOWN = 4,
    PLANE_FALLING = 5,
    PLANE_GONE = 6
};

// What a CPU pilot is doing.
enum {
    PILOT_PLAN = 0,
    PILOT_CHASE = 1,
    PILOT_TURN_BACK = 2,
    PILOT_MISSILE = 3,
    PILOT_WANDER = 4,
    PILOT_TO_CENTER = 5,
    PILOT_VICTORY = 6
};

#endif
