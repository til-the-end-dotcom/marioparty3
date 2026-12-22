#ifndef BABY_BOWSER_BROADSIDE_M212_H
#define BABY_BOWSER_BROADSIDE_M212_H

// Baby Bowser's Broadside (m212): two teams of two fire cannons from a ring around a stage in
// lava at a target that glides between five spots. Walls on the turning part of the stage
// block shots, and after 10 seconds the cannons start to circle. The team with more hits after
// 30 seconds wins, and both its players get 10 coins. Equal hits are a draw.
//
// m212_stage->flags: 1 before the start, 2 playing, 4 over.
// Collision shape flags: 0x01 off, 0x04 rebuild the plane every frame, 0x08 use the model's
// rotation, 0x10 report the hit without pushing back, 0x20 two-sided, 0x40 copy of another
// shape, 0x80 area that the ball should be inside, 0x100 face, 0x200 sphere, 0x400 cylinder.
// Billboard flags: 1 animated, 2 playing, 4 loops, 8 hidden, 0x10 follows a position.

#endif
