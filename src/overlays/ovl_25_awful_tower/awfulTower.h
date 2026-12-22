#ifndef AWFULTOWER_H
#define AWFULTOWER_H

// Awful Tower (overlay awful_tower).
//
// Four players climb the same tower, each in their own strip of the screen. The way up is 15
// platforms that move up and down in three rhythms. The first to stand on the last platform
// and walk on to the right wins 10 coins. If several do so on the same frame, one of them is
// picked at random. If the time runs out first, nobody wins.
//
// At three heights a flying enemy comes down beside the climber and throws things. A hit knocks
// the climber back. Coins can be picked up on the way.
//
// awfulTower_State: 0 intro, 1 start message, 2 playing, 3 finish, 4 winner celebrates,
// 5 waiting after a draw, 6 time up, 7 fade out.
// awfulTower_EnemyState (per climber): 0 away, 1 flying in, 2 hovering and throwing, 3 leaving.
// awfulTower_CurFloor (per climber): -1 in the air, 0 the ground, 1 to 15 the platforms.
// awfulTower_Winner: 0 to 3 a climber, 4 nobody, 5 not decided yet.
//
// awfulTower_PlayerMain runs one climber. It also moves the platforms (for climber 0) and
// decides the winner (for climber 3), so that each happens once per frame.

#endif
