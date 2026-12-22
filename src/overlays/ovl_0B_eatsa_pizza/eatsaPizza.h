#ifndef OVL_0B_EATSA_PIZZA_H
#define OVL_0B_EATSA_PIZZA_H

// Eatsa Pizza (2 vs 2 minigame).
//
// Each team has half of a giant pizza. Players move over it and press A to bite away what is in
// front of them; pizza that has not been eaten blocks the way. The team with fewer toppings left
// wins, when one side has none or after 30 seconds, and both its players get 10 coins. It is a
// draw only if nobody has eaten anything; any other tie goes to the second team (side 1).
//
// The pizza is two pictures per half: the toppings in color, and a 4-bit picture of how much is
// left to eat at each point. Toppings are counted in pixels, also per 32 by 32 cell for the CPU.
//
// Names and comments come from reading the code. The original names are not known.

// eatsaPizza_State
enum {
    EATSA_INTRO = 0,
    EATSA_START = 1,
    EATSA_PLAY = 2,
    EATSA_JUDGE = 3,
    EATSA_RESULT = 4,    // Show who won.
    EATSA_RESULT_END = 5,
    EATSA_FADE = 6,
    EATSA_EXIT = 7
};

#endif
