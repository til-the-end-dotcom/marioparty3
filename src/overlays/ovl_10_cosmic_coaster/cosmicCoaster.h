#ifndef COSMICCOASTER_H
#define COSMICCOASTER_H

#include "ultra64.h"
#include "game/object.h"

// Cosmic Coaster (overlay cosmic_coaster).
//
// Two teams of two race their carts through space, one team in each half of the split screen.
// Each player of a team steers their own part of the cart left and right with the stick. The carts
// speed up on their own. Hitting an obstacle cuts the team's speed and knocks that player back.
// Each coin picked up gives both players of the team 1 coin. The first team to travel 63000 units
// wins; if both get there in the same frame the one further along wins (chance breaks an exact
// tie). Each winner gets 10 coins.
//
// Course object kinds (the id in the spawn tables): 0 rock, 1 wide rock, 4 coin, 5 spinning
// decoration, 6 goal.
//
// cosmicCoaster_Winner is -1 until a team has reached the end, then 0 or 1.
//
// The winners' cart goes through cosmicCoaster_CartGoalUpdate: the riders jump out and pose.
//
// Computer players look ahead for obstacles (cosmicCoaster_ComLaneSelect), pick one of the three
// lanes and steer toward it (cosmicCoaster_ComStickGet).


#endif
