// Controller buttons: current, newly pressed and auto-repeat state for each pad.

#include "common.h"
#include "input.h"

// Clears the button state of every controller.
void ContDataInit(void) {
    s16 i;
    for (i = 0; i < MAXCONTROLLERS; ++i) {
        D_800D5546_main[i] =
            D_800D1350_main[i] =
                D_800C9520_main[i] =
                    D_800D0590_main[i] =
                        D_800D10F8_main[i] = 0;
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
        D_800D1350_main[i] = D_800D5546_main[i];
        buttons = D_800CDA7C_main[i];
        stickX = D_800CBB6E_main[i];
        signX = ((stickX >> 7) | 1);

        if (((stickX * signX) - 0x1E) > 0) {
            if (signX > 0) {
                buttons = (buttons & 0xFDFF) | 0x100;
            } else {
                buttons = (buttons & 0xFEFF) | 0x200;
            }
        }

        stickY = D_800D20A1_main[i];
        signY = ((stickY >> 7) | 1);

        if (((stickY * signY) - 0x1E) > 0) {
            if (signY > 0) {
                buttons = (buttons & 0xFBFF) | 0x800;
            } else {
                buttons = (buttons & 0xF7FF) | 0x400;
            }
        }

        D_800D5546_main[i] = buttons;
        D_800C9520_main[i] = buttons & (buttons ^ D_800D1350_main[i]);

        if ((buttons & 0xFFFF) != D_800D1350_main[i]) {
            D_800D10F8_main[i] = 0xA;
            D_800D0590_main[i] = D_800C9520_main[i];
        } else {
            if (D_800D10F8_main[i] > 0) {
                D_800D10F8_main[i] = D_800D10F8_main[i] - 1;
                D_800D0590_main[i] = D_800C9520_main[i];
            } else {
                D_800D10F8_main[i] = 1;
                D_800D0590_main[i] = buttons;
            }
        }
    }
}
