#include "common.h"
#include "105D50.h"
#include "malloc.h"
#include "mallocblock.h"

// Controller rumble for board events.

extern s8 D_80101E80_shared_board[];

// Rumble a player's controller with one of six preset patterns.
void MBPlayerVibrate(s16 playerIndex, s16 vibrationStrength) {
    if (playerIndex == CUR_PLAYER) {
        playerIndex = MBPlayerTurnGet();
    }
    if (playerIndex != 4) {
        switch (vibrationStrength) {
            case 0:
                omVibrate(playerIndex, 5, 0, 5);
                break;
            case 1:
                omVibrate(playerIndex, 2, 3, 10);
                break;
            case 2:
                omVibrate(playerIndex, 10, 0, 10);
                break;
            case 3:
                omVibrate(playerIndex, 2, 2, 20);
                break;
            case 4:
                omVibrate(playerIndex, 20, 0, 20);
                break;
            case 5:
                omVibrate(playerIndex, 30, 0, 30);
                break;
        }
    }
}

// Repeat the pattern with a pause in between.
static void sMBPlayerVibrateProc(void) {
    UnkVibrateProcess* work;

    work = HuPrcCurrentGet()->user_data;
    while (1) {
        MBPlayerVibrate(work->playerNo, work->vibrateStrength);
        HuPrcSleep(work->sleepTime);        
    }
}

// Start a repeating rumble. sleepTime is the pause after each pattern.
UnkVibrateProcess* MBPlayerVibrateObjCreate(s16 playerNo, s16 vibrateStrength, s32 sleepTime) {
    Process* proc;
    s16 period;
    UnkVibrateProcess* work;

    period = D_80101E80_shared_board[vibrateStrength] + sleepTime;
    work = HuMemMemoryAllocTemp(sizeof(UnkVibrateProcess));
    if (work != NULL) {
        work->playerNo = playerNo;
        work->vibrateStrength = vibrateStrength;
        work->sleepTime = (period - 1);
        proc = omAddPrcObj(sMBPlayerVibrateProc, 0x1005, 0, 0);
        work->proc = proc;
        proc->user_data = work;
    }
    return work;
}

void MBPlayerVibrateObjKill(UnkVibrateProcess* work) {
    if (work != NULL) {
        omDelPrcObj(work->proc);
        HuMemMemoryFreeTemp(work);
    }
}
