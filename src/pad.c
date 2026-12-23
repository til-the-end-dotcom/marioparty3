#include "common.h"
#include "siman.h"
#include "pad.h"

// Controller input. The SI thread puts raw reads into an 8 entry ring.
// Once a frame FlushController folds the waiting reads into the button and
// stick arrays: D_800CDA7C held, D_800D5558 newly pressed, D_800D1244 pressed
// with auto repeat, D_800CBB6E and D_800D20A1 stick x and y.

// Count the connected controllers, up to *channel, and clear their state.
s32 _InitController(u16 *channel) {
    OSContStatus contStat[MAXCONTROLLERS];
    u8 pattern;
    s16 i;

    osContInit(&D_800CE1A0_main, &pattern, contStat);

    D_800ABF80_main = D_800ABF82_main = D_800ABF84_main = 0;
    gNumOfControllers = 0;

    for (i = 0; i < MAXCONTROLLERS; ++i) {
        if (((pattern >> i) & 1) && ((contStat[i].errno & CONT_NO_RESPONSE_ERROR) == 0)) {
            if (++gNumOfControllers == *channel) {
                break;
            }
        }

        D_800CDA7C_main[i] =
            D_800D5558_main[i] =
                D_800CBB66_main[i] =
                    D_800D1244_main[i] =
                        0;
        D_800D056A_main[i] =
            D_800D1382_main[i] =
                0;
        D_800D20A1_main[i] = 0;
        D_800CBB6E_main[i] = 0;
        D_800ABF8A_main[i] = 0;
    }

    osContSetCh(*channel);
    return 0;
}

// Set up controller reading. Bit 0 of flags reads automatically every retrace.
// Returns the number of controllers.
s16 InitController(s16 ch, s32 flags) {
    unkMesg siMesg;
    RequestSIFunction(&siMesg, (void *)&_InitController, &ch, 1);

    D_800ABF9C_main = 0;

    if (flags & 1) {
        SetAutoReadController();
    }

    SetStickValueLimit(0x46, 0x46);
    osCreateMesgQueue(&D_800ABFA0_main, &D_800ABFB8_main, 1);
    osSendMesg(&D_800ABFA0_main, 0, 1);

    return gNumOfControllers;
}

// Read the pads into the ring. Runs on the SI thread. Skipped if the ring is full.
s32 _ReadController(s32 unused) {
    osRecvMesg(&D_800ABFA0_main, 0, 1);

    if (D_800ABF80_main < 8) {
        osSendMesg(&D_800ABFA0_main, 0, 1);
        osContStartReadData(&D_800CE1A0_main);
        osRecvMesg(&D_800CE1A0_main, 0, 1);
        osContGetReadData(&D_800ABE40_main[D_800ABF84_main * 4]); //?
        osRecvMesg(&D_800ABFA0_main, 0, 1);

        ++D_800ABF80_main;

        if (++D_800ABF84_main >= 8) {
            D_800ABF84_main = 0;
        }
    }

    osSendMesg(&D_800ABFA0_main, 0, 1);
    return 0;
}

// Ask the SI thread for one read, without waiting.
void ReadController(void) {
    osRecvMesg(&D_800ABFA0_main, NULL, 1);
    if (D_800ABF80_main < 8) {
        RequestSIFunction(&D_800ABF00_main[D_800ABF84_main], &_ReadController, 0, 0);
    }
    osSendMesg(&D_800ABFA0_main, NULL, 1);
}

// Set the largest stick value reported on each axis.
void SetStickValueLimit(s8 limitX, s8 limitY) {
    D_800ABF8E_main = limitX;
    D_800ABF8F_main = limitY;
}

#define MAX_CONTROLLERS 4

// Take one read from the ring. Stick values within 9 of center become 0.
// Returns the number of reads that were waiting.
s16 UpdateController(void) {
    s16 i;
    s16 waiting;
    u16 buttons;
    OSContPad *pads;
    u8 temp;

    osRecvMesg(&D_800ABFA0_main, 0, 1);
    waiting = D_800ABF80_main;

    if (waiting != 0) {
        --D_800ABF80_main;

        pads = &D_800ABE40_main[D_800ABF82_main * 4];
        ++D_800ABF82_main;
        if (D_800ABF82_main >= 8) {
            D_800ABF82_main = 0;
        }

        for (i = 0; i < MAX_CONTROLLERS; i++) {
            D_800ABF8A_main[i] = pads[i].errno != 8;
            buttons =
                D_800CDA7C_main[i] = pads[i].button;
            D_800CBB6E_main[i] = pads[i].stick_x;
            D_800D056A_main[i] = D_800CBB6E_main[i];
            D_800D1382_main[i] =
                D_800D20A1_main[i] = pads[i].stick_y;
            D_800D5558_main[i] = buttons & (buttons ^ D_800CBB66_main[i]);
            if (D_800CBB66_main[i] == buttons) {
                if (!(--D_800ABF86_main[i] & 0xFF)) {
                    D_800D1244_main[i] = buttons;
                    D_800ABF86_main[i] = 0xA;
                } else {
                    D_800D1244_main[i] = 0;
                }
            } else {
                D_800D1244_main[i] = D_800D5558_main[i];
                D_800ABF86_main[i] = 0x1E;
            }

            temp = D_800CBB6E_main[i] + 9;

            if (temp < 0x13) {
                D_800CBB6E_main[i] = 0;
            } else if (D_800CBB6E_main[i] > D_800ABF8E_main) {
                D_800CBB6E_main[i] = D_800ABF8E_main;
            } else if (D_800CBB6E_main[i] < -D_800ABF8E_main) {
                D_800CBB6E_main[i] = -D_800ABF8E_main;
            }

            temp = D_800D20A1_main[i] + 9;

            if (temp < 0x13) {
                D_800D20A1_main[i] = 0;
            } else if (D_800D20A1_main[i] > D_800ABF8F_main) {
                D_800D20A1_main[i] = D_800ABF8F_main;
            } else {
                if (D_800D20A1_main[i] < -D_800ABF8F_main) {
                    D_800D20A1_main[i] = -D_800ABF8F_main;
                }
            }
            D_800CBB66_main[i] = buttons;
        }
    }
    osSendMesg(&D_800ABFA0_main, 0, 1);
    return waiting;
}

extern s8 D_800CE2D0_main[][8];
extern s8 D_800D5418_main[][8];
extern s16 D_800D5542_main;

// Take all waiting reads: presses are combined and stick values summed.
s16 FlushController(void) {
    u16 buttons[2][4];
    s16 count;
    s16 i;

    count = 0;
    if (UpdateController() > 0) {
        for (i = 0; i < 4; i++) {
            buttons[0][i] = D_800D5558_main[i];
            buttons[1][i] = D_800D1244_main[i];
            D_800D056A_main[i] = D_800CBB6E_main[i];
            D_800D1382_main[i] = D_800D20A1_main[i];
            D_800CE2D0_main[i][count] = D_800CBB6E_main[i];
            D_800D5418_main[i][count] = D_800D20A1_main[i];
        }
        count++;
        while (UpdateController() != 0) {
            for (i = 0; i < 4; i++) {
                buttons[0][i] |= D_800D5558_main[i];
                buttons[1][i] |= D_800D1244_main[i];
                D_800D056A_main[i] += D_800CBB6E_main[i];
                D_800D1382_main[i] += D_800D20A1_main[i];
                D_800CE2D0_main[i][count] = D_800CBB6E_main[i];
                D_800D5418_main[i][count] = D_800D20A1_main[i];
            }
            count++;
        }
        for (i = 0; i < 4; i++) {
            D_800D5558_main[i] = buttons[0][i];
            D_800D1244_main[i] = buttons[1][i];
        }
    }
    D_800D5542_main = count;
    return count;
}

// SI client that reads the pads every retrace.
void _AutoReadController(void) {
    _ReadController(0);
}

// Start automatic reading.
void SetAutoReadController(void) {
    if (D_800ABF9C_main != 0) {
        ResetAutoReadController();
    }
    AddSIClient(&D_800ABF90_main, 0, &_AutoReadController);
    D_800ABF9C_main = 1;
}

// Stop automatic reading.
void ResetAutoReadController(void) {
    if (D_800ABF9C_main != 0) {
        RemoveSIClient(&D_800ABF90_main);
    }
    D_800ABF9C_main = 0;
}

// TRUE if the controller answered the last read.
s32 CheckControllerRead(s16 padNum) {
    return D_800ABF8A_main[padNum];
}
