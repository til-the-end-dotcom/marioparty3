#ifndef STARDUSTBATTLE_H
#define STARDUSTBATTLE_H

// Stardust Battle: one player against the Millennium Star. The Star drops stars; a player
// hit by a falling one loses (touching the Star only knocks the player back). One that has landed
// can be picked up and thrown back at it (B). The game ends when the player is hit, the 3 minutes
// run out or the Star has no hit points left; the player wins only by taking all of them
// (3, 6 or 9). Losing hit points
// changes the stage: a plain one, then water, then a mirror floor.
//
// With flag 0x1C set ("record mode") the time to win is compared with a saved record. On a win
// bonusCoin is set by the seconds left (3 for 60 or more, 2 for 40, 1 for 20, otherwise 0) and on
// anything else it is -1.
//
// State: -1 to 7 entrances, 8 play, 9 and 10 ending, then a fade (32 or 64, and 99).
// Times are in frames, 30 a second.
// The "...View" structs are different functions' views of the same few allocations.
//
// D_80114AA8 and D_80114AAC are only written and keep their old names.

#endif
