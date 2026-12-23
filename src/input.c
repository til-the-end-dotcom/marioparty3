// Controller buttons: current, newly pressed and auto-repeat state for each pad.

#include "common.h"
#include "input.h"

// Clears the button state of every controller.
void ContDataInit(void) {
    s16 i;
    for (i = 0; i < MAXCONTROLLERS; ++i) {
        ContBtn[i] =
            ContBtnPrev[i] =
                ContBtnDown[i] =
                    ContBtnRep[i] =
                        HuPadRepeatTimerTbl[i] = 0;
    }
}

// Reads each controller, treats the stick as d-pad presses, and works out new presses
// and the auto-repeat presses.
void ContDataUpdate(void) {
    s16 i;
    s32 signX;
    s32 signY;
    u16 buttons;
    s8 stickX;
    s8 stickY;

    for (i = 0; i < MAXCONTROLLERS; ++i) {
        ContBtnPrev[i] = ContBtn[i];
        buttons = HuPadBtn[i];
        stickX = HuPadStkX[i];
        signX = ((stickX >> 7) | 1);

        if (((stickX * signX) - 0x1E) > 0) {
            if (signX > 0) {
                buttons = (buttons & 0xFDFF) | 0x100;
            } else {
                buttons = (buttons & 0xFEFF) | 0x200;
            }
        }

        stickY = HuPadStkY[i];
        signY = ((stickY >> 7) | 1);

        if (((stickY * signY) - 0x1E) > 0) {
            if (signY > 0) {
                buttons = (buttons & 0xFBFF) | 0x800;
            } else {
                buttons = (buttons & 0xF7FF) | 0x400;
            }
        }

        ContBtn[i] = buttons;
        ContBtnDown[i] = buttons & (buttons ^ ContBtnPrev[i]);

        if ((buttons & 0xFFFF) != ContBtnPrev[i]) {
            HuPadRepeatTimerTbl[i] = 0xA;
            ContBtnRep[i] = ContBtnDown[i];
        } else {
            if (HuPadRepeatTimerTbl[i] > 0) {
                HuPadRepeatTimerTbl[i] = HuPadRepeatTimerTbl[i] - 1;
                ContBtnRep[i] = ContBtnDown[i];
            } else {
                HuPadRepeatTimerTbl[i] = 1;
                ContBtnRep[i] = buttons;
            }
        }
    }
}
