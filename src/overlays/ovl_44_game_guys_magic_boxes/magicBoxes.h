#ifndef MAGICBOXES_H
#define MAGICBOXES_H

// Game Guy's Magic Boxes: a one-player guessing game. Toad hides in one of two chests and Baby Bowser
// in the other, and the player has 10 seconds to pick the one with Toad. After a right guess the
// player may stop or try to double, for up to three rounds. On leaving, gameCoin is set back to the
// coins brought in and bonusCoin is 2, 4 or 8 for the round won, or 0 after a wrong guess.
//
// State: 0 opening spots, 1-2 greeting, 3 chests drop, 4 shuffle, 5-6 request, 7 start message,
// 8 choosing, 9 finish message, 10 spot on the choice, 11 chests open, 12-13 try again question,
// 14 next round, 15 result, 16 leave.
// Index 0 of ChrPos is Toad and 1 is Baby Bowser; the side is -150 or 150 in x. Choice 0 is left.
// The spotlight code in the second file is the same as in Game Guy's Roulette.
// Sprites: Stage is a neon arch with curtains, LightA and LightB are the same arch with its pink or its
// yellow stars lit, and Key is the small table in the corner.
//
// Some data that is only written, or that no code here names, keeps its old name:
// D_8010C1FB, D_8010C5D4, D_8010C7FE, D_8010C81E and D_8010C9CC.

#endif
