#include "common.h"
#include "duelcall.h"

void MBDOvlCallExec(void);

void MBDOvlCallInit(void);

// Entry 0: copies common flag 0 to board flag 1, builds the list of overlays to show before the
// duel, then moves to entry 1.
void DuelCall_Start(void) {
    if (_CheckFlag(0)) {
        GWBoardFlagSet(1);
    } else {
        GWBoardFlagClear(1);
    }
    omInitObjMan(10, 0);
    MBDOvlCallInit();
    omOvlGotoEx(0x5A, 1, 0x4190);
    omOvlHisChg(0, 0x5A, 1, 0x4190);
}

// Entry 1: moves on to the next overlay in that list.
void DuelCall_Next(void) {
    omInitObjMan(10, 0);
    MBDOvlCallExec();
}

// Process: leaves this overlay.
void DuelCall_ReturnProc(void) {
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Entry 2: sets up the standard objects and leaves right away.
void DuelCall_Leave(void) {
    omInitObjMan(0xA, 0xA);
    omSysObjInit();
    omAddPrcObj(DuelCall_ReturnProc, 0x1005U, 0, 0);
}
