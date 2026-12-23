#ifndef OVL_20_THE_BEAT_GOES_ON_H
#define OVL_20_THE_BEAT_GOES_ON_H

// The Beat Goes On (4 player minigame).
//
// A drummer plays a pattern on three drums (A, B and Z). Then the players take turns at the front:
// copy the pattern in time with the cursor that runs along the note bar, then add one new note to
// the end. A wrong button or a late one and the bamboo dancers throw their torches, knocking the
// player off their lily pad. The last player left wins and gets 10 coins. If the pattern reaches 16
// notes, it is a draw.
//
// Names and comments come from reading the code. The original names are not known.

// theBeatGoesOn_DancerPose
enum {
    DANCER_CALM = 0,
    DANCER_READY = 1,
    DANCER_THROW = 2
};

// A player's state, in obj->work[0].
enum {
    PLAYER_STEP_UP = 0,
    PLAYER_TURN_START = 1,
    PLAYER_TURN = 2,
    PLAYER_NOTE_DONE = 3,
    PLAYER_MISS = 4,
    PLAYER_WAIT_TORCHES = 5,
    PLAYER_KNOCKED = 6,
    PLAYER_MOVE_ROUND = 7,
    PLAYER_WINNER = 8,
    PLAYER_ALL_PASSED = 9,
    PLAYER_OUT = 10,
    PLAYER_CHEER = 11
};

// The drummer's state, in work[0].
enum {
    DRUMMER_CAMERA_BACK = 0,
    DRUMMER_IDLE = 1,
    DRUMMER_PLAY_B = 2,
    DRUMMER_PLAY_Z = 3,
    DRUMMER_PLAY_A = 4,
    DRUMMER_DEMO_END = 5,
    DRUMMER_DONE = 6
};

#endif
