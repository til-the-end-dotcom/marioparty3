#ifndef OVL_1D_MESSY_MEMORY_H
#define OVL_1D_MESSY_MEMORY_H

// Messy Memory (4 player minigame).
//
// Toads show a picture made of ten toys in different spots, then it is taken away. Each player
// has the same ten toys in a jumble and puts them back where they were: the Control Stick moves
// the hand, A picks a toy up and puts it down, and Z draws or opens a curtain that hides your own
// board. After 30 seconds the toys are checked one at a time. Whoever has the most in the right
// spot wins, ties included; if nobody has at least four right, there is no winner. Each winner gets
// 10 coins.
//
// Names and comments come from reading the code. The original names are not known.

// messyMemory_State. messyMemory_DoneState is set to a state when its animation has finished.
enum {
    MEMORY_WAIT = 0,
    MEMORY_COUNTDOWN = 1,
    MEMORY_TOADS_IN = 2,
    MEMORY_TOADS_OUT = 3,
    MEMORY_DEAL = 4,
    MEMORY_HIDE_PICTURE = 5,
    MEMORY_CHARAS_LEAVE = 6,
    MEMORY_PAUSE = 7,
    MEMORY_READY = 8,
    MEMORY_SORT = 9,
    MEMORY_TIME_UP = 10,
    MEMORY_CURTAINS_OPEN = 11,
    MEMORY_SHOW_PICTURE = 12,
    MEMORY_CHECK = 13,
    MEMORY_CHARAS_ENTER = 14,
    MEMORY_SCORES = 15,
    MEMORY_RESULT = 16,
    MEMORY_EXIT = 17
};

#endif
