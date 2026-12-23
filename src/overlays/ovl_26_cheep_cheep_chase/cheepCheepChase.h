#ifndef CHEEPCHEEPCHASE_H
#define CHEEPCHEEPCHASE_H

// Cheep Cheep Chase: four players swim down a river in four lanes with a big fish behind them.
// A swims a stroke and B or Z dives under an obstacle. A player who swims into an obstacle is
// stunned for a second, and one the fish reaches is eaten and out. The first to reach the goal wins
// 10 coins; if several reach it at once one of them is picked at random. If all are eaten it is a
// draw.
//
// Most of the game runs as functions in eight lists (cheepCheepChase_ProcLists): 0 camera, 1 game
// flow, 2 course, 3 big fish and 4 to 7 the four players. In a player's lists, the proc's timer
// field holds the player number. step is the proc's state.
//
// Player mode: 0 ready, 1 swimming a stroke, 3 stunned, 4 eaten, 6 winner, 7 not the winner.
// The course is seven pieces in the order courseOrder[]; obstacle rows are at
// obstacleRows[] * -100.
// ControlType is always 0, so the "Alt" input functions never run.

#endif
