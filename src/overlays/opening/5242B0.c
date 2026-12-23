#include "common.h"

extern Process *opMainProc;
extern s32 opDemoEndF;

void opDemoEndReset(void);
void opDemoEvent(void);
void opDemoMain(void);
void opTitleMain(void);
void opTitleSprMain(void);

// Reset the demo state before an event.
void opEventInit(void) {
    opDemoEndReset();
}

// Start the title screen process.
void opTitleCreate(void) {
    opEventInit();
    opMainProc = omAddPrcObj(opTitleMain, 0x5000, 0x800, 0);
}

// Start the opening demo process.
void opDemoCreate(void) {
    opEventInit();
    opMainProc = omAddPrcObj(opDemoMain, 0x5000, 0x800, 0);
}

// Start the demo's story process as a child process.
Process *opDemoEventCreate(void) {
    Process *parent = HuPrcCurrentGet();
    Process *process = omAddPrcObj(opDemoEvent, 0x5000, 0x2000, 0);

    HuPrcChildLink(parent, process);
    return process;
}

void opDemoEventSetup(void);
void opDemoEventKill(void);
s32 opBtnStartCheck(void);
s32 opDemoEndGet(void);
void SLSaveCommon(s32);

// Process: play the opening demo. For the Story Mode intro, Start skips it only once it has been
// seen before (flag 0x32), and it returns to the caller; otherwise it goes on to the title screen.
void opDemoMain(void) {
    Process *cur;
    Process *child;

    Hu3DBGColorSet(0, 0, 0);
    opDemoEventSetup();
    cur = HuPrcCurrentGet();
    child = opDemoEventCreate();
    WipeCreateIn(0xB, 0x10);
    HuPrcSleep(0x10);
    while (1) {
        HuPrcVSleep();
        if (omovlevtno == 1) {
            if (opBtnStartCheck() && _CheckFlag(0x32)) {
                WipeColorSet(0xFF, 0xFF, 0xFF);
                WipeCreateOut(0xB, 0x14);
                HuAudSeqFadeOut(0x14);
                goto exit;
            }
        } else if (opBtnStartCheck()) {
            WipeColorSet(0xFF, 0xFF, 0xFF);
            WipeCreateOut(0xB, 0x14);
            HuAudSeqFadeOut(0x14);
            goto exit;
        }
        if (!HuPrcChildGet(cur) || opDemoEndGet()) {
            break;
        }
    }
    WipeColorSet(0xFF, 0xFF, 0xFF);
    WipeCreateOut(0xB, 0x14);
    HuAudSeqFadeOut(0x32);
exit:
    do {
        HuPrcVSleep();
    } while (WipeStatGet());
    if (HuPrcChildGet(cur)) {
        omDelPrcObj(child);
    }
    opDemoEventKill();
    HuWinAllKill();
    omOvlKill();
    if (omovlevtno == 0) {
        omOvlGotoEx(0x7A, 0, 0x82);
    } else if (omovlevtno == 1) {
        if (!_CheckFlag(0x32)) {
            _SetFlag(0x32);
            SLSaveCommon(1);
        }
        omOvlReturnEx(1);
    } else {
        omOvlGotoEx(0x7A, 0, 0x82);
    }
    omDelPrcObj(NULL);
    while (1) {
        HuPrcVSleep();
    }
}

// Start the process for the title screen sprites.
Process *opTitleSprCreate(void) {
    Process *parent = HuPrcCurrentGet();
    Process *process = omAddPrcObj(opTitleSprMain, 0x5000, 0x2000, 0);

    HuPrcChildLink(parent, process);
    return process;
}

// Process: the title screen. Start goes to file select. After 0x1519 frames without it (or if the
// demo finished flag is set), the opening logos are shown again (boot entry 1).
void opTitleMain(void) {
    Process *cur;
    Process *child;
    s32 frame;

    Hu3DBGColorSet(0, 0x40, 0x40);
    frame = 0;
    opTitleSetup();
    cur = HuPrcCurrentGet();
    child = opTitleSprCreate();
    WipeColorSet(0xFF, 0xFF, 0xFF);
    WipeCreateIn(0xB, 0x10);
    HuPrcSleep(0x10);
    HuPrcSleep(0x3C);
    do {
        HuPrcVSleep();
        if (opBtnStartCheck()) {
            WipeCreateOut(0xB, 0x14);
            HuAudSeqFadeOut(0x14);
            do {
                HuPrcVSleep();
            } while (WipeStatGet());
            if (HuPrcChildGet(cur)) {
                omDelPrcObj(child);
            }
            opTitleKill();
            HuWinAllKill();
            omOvlKill();
            omOvlGotoEx(0x79, 0, 0x91);
            omDelPrcObj(NULL);
            while (1) {
                HuPrcVSleep();
            }
        }
        if (!HuPrcChildGet(cur) || opDemoEndGet() || frame >= 0x1519) {
            do {
            } while (0);
            break;
        }
        frame++;
    } while (1);
    WipeCreateOut(0xB, 0x14);
    HuAudSeqFadeOut(0x14);
    do {
        HuPrcVSleep();
    } while (WipeStatGet());
    if (HuPrcChildGet(cur)) {
        omDelPrcObj(child);
    }
    opTitleKill();
    HuWinAllKill();
    omOvlKill();
    omOvlGotoEx(0x58, 1, 0x90);
    omDelPrcObj(NULL);
    while (1) {
        HuPrcVSleep();
    }
}

// Check whether any connected controller pressed Start.
s32 opBtnStartCheck(void) {
    if (GWContErrorGet() == 1) {
        return (D_800D5558_main[0] >> 12) & 1;
    }
    return 0;
}

// Clear the demo finished flag.
void opDemoEndReset(void) {
    opDemoEndF = 0;
}

// Set the demo finished flag.
void opDemoEndSet(s32 value) {
    opDemoEndF = value;
}

// Read the demo finished flag.
s32 opDemoEndGet(void) {
    return opDemoEndF;
}
