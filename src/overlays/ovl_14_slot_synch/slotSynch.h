#ifndef SLOT_SYNCH_H
#define SLOT_SYNCH_H

// Slot Synch: two against two. Each player jumps up to hit a spinning block and stop it. When both
// partners' blocks are stopped and show the same character, that character comes out of the team's
// pipe and changes the score:
//   Toad +3, Koopa +2, Goomba +1, Baby Bowser -1
// Two different symbols give nothing. The reels spin faster as the 30 seconds run out. The team
// with the higher score wins 10 coins for each partner; a tie pays nothing. Scores stay from 0 to
// 99.
//
// Symbol numbers: 0 Toad, 1 Goomba, 2 Koopa, 3 Baby Bowser. A result of 4 means no match.
// Team states: 0 waiting to start, 1 reels starting, 2 waiting for both hits, 3 waiting for the
// prize, 4 reaction. Reel states: 0 stopped, 1 speeding up, 2 full speed, 3 falling back after a
// hit, 4 and 5 removed.

#endif
