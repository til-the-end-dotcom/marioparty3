#ifndef PUDDLE_PADDLE_H
#define PUDDLE_PADDLE_H

// Puddle Paddle: two against two on rafts in a pool. A thrower (a Hammer Bro) in the middle turns
// and throws items into the water. Press A again and again to paddle and hold the stick left or
// right to steer; the two players of a team share one raft. In the 30 seconds a team collects:
//   coin item (type 0): 1 coin for each partner
//   five-coin item (type 1): 5 coins for each partner. After 11 coin items in a row the next item
//     is one of these.
//   hammer (type 2, the hazard): the raft stops and shakes and both players blink for a moment
// The coins go to the players' game coins, so there is no winner check in this overlay.
//
// The model texture names call the raft "ikada" (raft).
//
// One function group per part: the thrower and items (2), each player (3 to 6) and the rafts (7).
// puddlePaddle_Work->state is 1 during the start message, 2 while playing and 4 once time is up.
// puddlePaddle_WaterPhase is stepped every frame but nothing else reads it.

#endif
