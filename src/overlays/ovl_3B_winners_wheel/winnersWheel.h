#ifndef OVL_3B_WINNERS_WHEEL_H
#define OVL_3B_WINNERS_WHEEL_H

// Winner's Wheel (1 player item minigame).
//
// A wheel holds five items and Baby Bowser. The wheel turns one way while a light runs round its
// rim, and the player presses A to stop them. The player wins the item in the lit slot; Baby
// Bowser gives nothing. After 10 seconds without a press the light stops on Baby Bowser.
// The result goes back in the player's bonusCoin: the item number, or -1 for Baby Bowser.
//
// Names and comments come from reading the code. The original names are not known.

// winnersWheel_Phase.
enum {
    WHEEL_PHASE_NONE = 0,
    WHEEL_PHASE_SPINNING = 1,
    WHEEL_PHASE_TIME_UP = 2,
    WHEEL_PHASE_PRESSED = 3,
    WHEEL_PHASE_BLINKED = 4,
    WHEEL_PHASE_FLIPPED = 5
};

// winnersWheel_SlotItems value for Baby Bowser.
#define WHEEL_BOWSER 17

// Argument of the switch press.
#define WHEEL_PRESS_START 0
#define WHEEL_PRESS_STOP 1
#define WHEEL_PRESS_TIME_UP 2

// Flags of the lights.
#define WHEEL_LIGHT_RUNNING 0x1
#define WHEEL_LIGHT_SPEEDING 0x2
#define WHEEL_LIGHT_SLOWING 0x4
#define WHEEL_LIGHT_INTRO 0x8
#define WHEEL_LIGHT_FLASH 0x10
#define WHEEL_LIGHT_OFF 0x20

#endif
