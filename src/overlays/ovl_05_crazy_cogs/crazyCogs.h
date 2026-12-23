#ifndef CRAZY_COGS_H
#define CRAZY_COGS_H

// Crazy Cogs: one against three. The three stand on turning gears while Bullet Bills come in from
// all sides. The player who is alone stands at a switch (a lever) and uses the stick to turn the
// center gear either way or stop it, carrying the others into the Bills' paths. If all three are
// blown away within 30 seconds the solo player wins 10 coins, otherwise the three win 10 coins
// each.
//
// Every object has an entry in crazyCogs_ObjSlots: 0 background, 1 to 3 gears, 4 solo player,
// 5 to 7 the three players, 8 to 17 Bullet Bills, 18 to 22 explosions, 23 and 24 launchers, 25 to
// 27 the opening's stand-ins and 29 to 32 floor parts.
// The vars[] and fvars[] of an entry depend on the kind of object; the indexes are named below.
//
// State: 0 opening, 1 start message, 2 playing, 3 finished, 4 solo wins, 5 three win, 6 ending.
// GearDir: 0 stopped, 1 and 2 the two directions.

// vars[] of a Bullet Bill, and its fvars[].
#define BILL_FLYING 0
#define BILL_SPEED_X 0
#define BILL_SPEED_Y 1
#define BILL_SHADOW_GROWTH 2

// vars[] of the solo player.
#define SOLO_COM_TIMER 1  // computer: frames since it last chose a direction
#define SOLO_COM_LIMIT 2
#define SOLO_COM_DIR 3
#define SOLO_COM_CHOICE 4 // while looking for a target: 0 choose, 1 or 2 turn that way
#define SOLO_SOUND_DIR1 5 // the switch sound has been played for this direction
#define SOLO_SOUND_DIR2 6

// vars[] of one of the three players, and fvars[] while blown away.
#define PLAYER_DODGING 4
#define PLAYER_BLOWN_AWAY 5
#define PLAYER_BLOWN_SIDE 6
#define PLAYER_STEP 7
#define PLAYER_DODGE_DIST 8
#define PLAYER_STEP_TIMER 9
#define PLAYER_ARC_SPEED 1
#define PLAYER_ARC_ANGLE 2

// vars[] of an opening stand-in.
#define RIDER_PLACE 0
#define RIDER_STEP_SOUND 9

// crazyCogs_CpuStickWork holds, for each of the three: timer, limit and stick value for X, then
// the same for Y.

#endif
