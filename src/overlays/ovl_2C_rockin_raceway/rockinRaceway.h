#ifndef ROCKINRACEWAY_H
#define ROCKINRACEWAY_H

// Rockin' Raceway: four racers each in their own lane. A racer speeds up by pressing A and then B
// or Z in turn. Every good press costs stamina, which comes back over time; with none left the
// racer spins until it recovers. Panels on the lanes switch between two looks: one boosts and the
// other spins out. The first past the finish line wins 10 coins and may set a new record. After 3
// minutes with nobody home it is a draw. A close finish is replayed from the last 30 frames.
//
// State: 1 opening (StateStep counts its parts), 2 race, 3 finish message, 4 award, 5 replay,
// 6 result. A racer's state: 0 normal, 1 spinning, 2 boosted. Times are in frames, 30 a second.
// "segment" is how far along the lane's points a racer is.
//
// D_80111AD4 is only written and keeps its old name.

#endif
