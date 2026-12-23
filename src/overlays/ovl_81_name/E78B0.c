#include "common.h"
#include "ovl_81.h"

typedef struct MBDVibrateWork {
    s16 playerNo;
    s16 strength;
    s16 wait;
    Process *proc;
} MBDVibrateWork; // sizeof 0xC

void MBDPlayerVibrate(s16, s16);

// Rumble a player's controller with one of six preset patterns.
void MBDPlayerVibrate(s16 playerNo, s16 vibrationStrength) {
    if (playerNo == CUR_PLAYER) {
        playerNo = MBDGetCurrentPlayerIndex();
    }

    //??
    if (playerNo != 4) {
        switch (vibrationStrength) {
            case 0:
                omVibrate(playerNo, 5, 0, 5);
                break;
            case 1:
                omVibrate(playerNo, 2, 3, 10);
                break;
            case 2:
                omVibrate(playerNo, 10, 0, 10);
                break;
            case 3:
                omVibrate(playerNo, 2, 2, 20);
                break;
            case 4:
                omVibrate(playerNo, 20, 0, 20);
                break;
            case 5:
                omVibrate(playerNo, 30, 0, 30);
                break;
        }
    }
}

// Repeat the pattern with a pause in between.
void sMBDPlayerVibrateProc(void) {
    MBDVibrateWork *work = (MBDVibrateWork *)HuPrcCurrentGet()->user_data;

    while (1) {
        MBDPlayerVibrate(work->playerNo, work->strength);
        HuPrcSleep(work->wait);
    }
}

// Start repeated controller rumble.
void *MBDPlayerVibrateObjCreate(s16 playerNo, s16 vibrateStrength, s32 sleepTime) {
    Process *process;
    s16 period;
    MBDVibrateWork *work;
    static s8 mbdVibrateTimeTbl[] = { 5, 10, 10, 20, 20, 30 };

    period = mbdVibrateTimeTbl[vibrateStrength] + sleepTime;
    work = HuMemMemoryAllocTemp(sizeof(MBDVibrateWork));

    if (work != NULL) {
        work->playerNo = playerNo;
        work->strength = vibrateStrength;
        work->wait = period - 1;
        process = omAddPrcObj(sMBDPlayerVibrateProc, 0x1005, 0, 0);
        work->proc = process;
        process->user_data = work;
    }

    return work;
}

// Stop the rumble.
void MBDPlayerVibrateObjKill(MBDVibrateWork *work) {
    if (work != NULL) {
        omDelPrcObj(work->proc);
        HuMemMemoryFreeTemp(work);
    }
}
