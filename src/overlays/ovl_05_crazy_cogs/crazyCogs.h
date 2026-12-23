#ifndef CRAZY_COGS_H
#define CRAZY_COGS_H

// Crazy Cogs: one against three. The three stand on turning gears while Bullet Bills come in from
// all sides. The player who is alone stands at a switch (a lever) and uses the stick to turn the center gear
// either way or stop it, carrying the others into the Bills' paths. If all three are blown away
// within 30 seconds the solo player wins 10 coins, otherwise the three win 10 coins each.
//
// Every object has an entry in crazyCogs_ObjSlots: 0 background, 1 to 3 gears, 4 solo player,
// 5 to 7 the three players, 8 to 17 Bullet Bills, 18 to 22 explosions, 23 and 24 launchers, 25 to
// 27 the opening's stand-ins and 29 to 32 floor parts.
// The meaning of unk4[] and unk18[] depends on the kind of object. For a Bill, unk4[0] is set while
// it flies. For one of the three players, unk4[5] is set once blown away, unk4[7] is the step of the
// current animation and unk4[8] the distance at which the computer dodges.
//
// State: 0 opening, 1 start message, 2 playing, 3 finished, 4 solo wins, 5 three win, 6 ending.
// GearDir: 0 stopped, 1 and 2 the two directions.

#endif
