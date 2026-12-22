#include "common.h"
#include "boardcall.h"

void MBOvlCallInit(void);
void MBOvlCallExec(void);

// Entry 0: copies common flag 0 to board flag 1, builds the list of overlays to show before the
// board, then moves to entry 1.
void BoardCall_Start(void) {
    if (_CheckFlag(0) != 0) {
        GWBoardFlagSet(1);
    } else {
        GWBoardFlagClear(1);
    }
    omInitObjMan(0xA, 0);
    MBOvlCallInit();
    omOvlGotoEx(boardcall, 1, 0x192);
    omOvlHisChg(0, boardcall, 1, 0x192);
}

// Entry 1: moves on to the next overlay in that list, or to the board when the list is done.
void BoardCall_Next(void) {
    omInitObjMan(0xA, 0);
    MBOvlCallExec();
}

// Process: leaves this overlay.
void BoardCall_ReturnProc(void) {
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Entry 2: sets up the standard objects and leaves right away.
void BoardCall_Leave(void) {
    omInitObjMan(0xA, 0xA);
    func_8004A208_main();
    omAddPrcObj(BoardCall_ReturnProc, 0x1005, 0, 0);
}
