#ifndef CHANCETIME_H
#define CHANCETIME_H

// Chance Time (overlay chancetime). The player in chancetime_playerOrder[0] hits three blocks:
// two pick characters (the first gives, the second receives) and one picks the prize. Which
// block is offered first is random (chancetime_reelOrder): the prize block 70% of the time, the
// giver block 20% and the receiver block 10%; the other two are then in random order.
//
// Prize values (chancetime_prizeAmounts): 0 all coins, 1 to 4 are 30, 20, 10 and 1 coins,
// 5 all stars, 6 to 8 are 3, 2 and 1 stars. The prize reel has 13 entries taken from a strip
// chosen by the turn tier.
//
// Seven trumpeters run in at the start. Two of them stay at the sides as "the pair". A second
// trumpet routine for the pair exists but nothing starts it.

#endif
