#ifndef STORMCHASERS_H
#define STORMCHASERS_H

// Storm Chasers: each of four players holds a potted Piranha Plant and chases a drifting storm
// cloud to stand in its rain for 30 seconds. Monty Moles come up and knock players into the air.
// Then the plants are set down and grow. The player who caught the most rain wins: bonusCoin is the
// final place (0 for first). Ties are broken at random, except that players who caught no rain
// share a place. If nobody caught any rain everyone gets 3.
//
// State: 0-1 start, 2 playing, 3 walking to the spots, 4-5 plants thrown, 6 turning to the front,
// 7 result pose, 8 leaving. Setting StateStep to 1 moves to the next state.
// Puff, Rain and Cloud entries hold -1 when empty. The Piranha Plant and Monty Mole words come from
// the model names (pakkun, tyoropu).
//
// D_8010CCC4, D_8010CCC8, D_8010CCCC, D_8010CCDC and D_8010CCDE are only written and keep their
// old names.

#endif
