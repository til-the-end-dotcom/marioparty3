#ifndef OVL_1A_LOCKED_OUT_H
#define OVL_1A_LOCKED_OUT_H

// Locked Out (4 player minigame).
//
// The players are in a room with doors and keys in three colors. All doors take the same color of
// key. Pick up a key of that color and carry it to a door to get out. Keys can be thrown, and
// hitting a player makes them drop theirs.
//
// A round ends when only one player is still in the room, or after 10 seconds. Anyone still there is
// then out of the game. The first round has three doors and the later ones two. When only one player
// got out of a round, that player wins. If nobody got out, there is no winner: the players who were
// left share first place, or all four share last place if it was the first round.
//
// bonusCoin holds the final place, 0 for first.
//
// Names and comments come from reading the code. The original names are not known.

// lockedOut_State
enum {
    LOCKED_INTRO = 0,
    LOCKED_START = 1,
    LOCKED_PLAY = 2,
    LOCKED_JUDGE = 3,
    LOCKED_ROUND_WIPE = 4,
    LOCKED_ROUND_BEGIN = 5,
    LOCKED_WINNER = 6,
    LOCKED_RESULT = 7,
    LOCKED_FADE = 8,
    LOCKED_EXIT = 9
};

// A player's state.
enum {
    PLAYER_RUN = 0,
    PLAYER_TO_DOOR = 1,
    PLAYER_OPEN_DOOR = 2,
    PLAYER_GO_THROUGH = 3,
    PLAYER_CLOSE_DOOR = 4,
    PLAYER_GONE = 5,
    PLAYER_ROUND_END = 6
};

// A key's state.
enum {
    KEY_FREE = 0,
    KEY_HELD = 1,
    KEY_THROWN = 2,
    KEY_FALLING = 3,
    KEY_USED = 4
};

#endif
