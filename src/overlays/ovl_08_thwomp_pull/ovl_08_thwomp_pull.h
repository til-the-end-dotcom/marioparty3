#ifndef OVL_08_THWOMP_PULL_H
#define OVL_08_THWOMP_PULL_H

// Thwomp Pull (1 vs 3 minigame).
//
// Two lanes, shown side by side. In each, players haul a Thwomp sled along by pressing the button
// of the Thwomp that is lit (A, B or Z, in a random order each round of three). The single player
// presses all three; in the team each player has one. A wrong button makes that Thwomp shake and
// the lane waits. A snowman throws snowballs that stun the players they hit. The first lane to
// reach the goal wins, and its players get 10 coins; if time runs out it is a draw.
//
// Names and comments come from reading the code. The original names are not known.

// thwomp_pull_State
enum {
    THWOMP_INTRO = 0,    // The Thwomps drop in.
    THWOMP_START = 1,    // Start message.
    THWOMP_PLAY = 2,
    THWOMP_WIN = 3,      // A lane reached the goal; the winners jump down.
    THWOMP_WIN_POSE = 4,
    THWOMP_DRAW = 5,     // Time ran out.
    THWOMP_DRAW_END = 6,
    THWOMP_EXIT = 7
};

// thwomp_pull_WinSide
#define SIDE_SOLO 0
#define SIDE_TEAM 1
#define SIDE_DRAW 4
#define SIDE_NONE 5 // Nobody has reached the goal yet.

// thwomp_pull_BallState: the snowball of a lane.
enum {
    BALL_NONE = 0,
    BALL_HELD = 1,  // The snowman is winding up.
    BALL_FLYING = 2,
    BALL_BROKEN = 3
};

#endif
