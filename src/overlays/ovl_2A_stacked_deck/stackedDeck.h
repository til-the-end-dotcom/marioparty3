#ifndef STACKED_DECK_H
#define STACKED_DECK_H

// Stacked Deck: a battle minigame. The players stand in a line, ordered by stars, then coins,
// then chance. Twelve cards are dealt face up (6 Toad, 2 Boo, 4 Baby Bowser), turned over and
// shuffled. The player at the front has 10 seconds to ground pound a card. Toad sends them to
// the back of the line, Boo puts the line in a new random order, and Baby Bowser knocks them
// out. When the time runs out, a Baby Bowser card is flipped. The last player left wins, and
// each player's bonus coin value is their final place (0 for first).
//
// Phases (stackedDeck_phase): 1 deal, 2 and 3 shuffle (one is picked at random), 4 first
// picker walks up, 5 start message, 6 pick a card, 7 flip it, 8 Toad, 9 Boo, 10 new line order,
// 11 Baby Bowser, 13 next picker walks up, 14 Baby Bowser knocks out one of the last two
// players, 15 finish message, 16 winner celebrates, 17 leave.
// Card types (the card object's work[1]): 1 Toad, 2 Boo, 3 Baby Bowser.
//
// The deal has other mixes for a shuffle count of 1 or more, but the phase order above only
// deals while the count is 0.

#endif
