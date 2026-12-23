#ifndef OVL_3E_DORRIE_DIP_H
#define OVL_3E_DORRIE_DIP_H

// Dorrie Dip (1 player item minigame).
//
// Six rafts circle around Dorrie. Five carry an item and one carries Baby Bowser. The player
// stands on Dorrie's head and ground pounds once: Dorrie dips the head and picks up whatever
// raft is in front at that moment. The player keeps the item; picking up Baby Bowser, missing
// every raft or not pounding within 10 seconds gives nothing.
// The result goes back in the player's bonusCoin: the item number, or -1 for nothing.
//
// Names and comments come from reading the code. The original names are not known.

// dorrieDip_TurnState.
enum {
    DIP_TURN_WAITING = 0,
    DIP_TURN_TIME_UP = 2,
    DIP_TURN_POUNDED = 3
};

// dorrieDip_RaftItems value for Baby Bowser.
#define DIP_ITEM_BOWSER 17

// Flags of the objects' work data.
#define DIP_RAFT_TURNING 0x1
#define DIP_DORRIE_DIPPING 0x2
#define DIP_DORRIE_INTRO 0x4
#define DIP_ITEM_ON_RAFT 0x1
#define DIP_ITEM_FALLING 0x2
#define DIP_ITEM_GRABBED 0x4
#define DIP_ITEM_FLYING 0x8
#define DIP_BOWSER_FALLING 0x1
#define DIP_BOWSER_ON_RAFT 0x2
#define DIP_BOWSER_GRABBED 0x4

#endif
