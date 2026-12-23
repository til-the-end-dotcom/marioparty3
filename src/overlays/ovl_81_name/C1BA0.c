#include "common.h"
#include "ovl_81.h"

typedef struct UnkData {
    Process *process;
    u16 *buttons;
    s16 progress;
} UnkData;

extern s32 fontcolor;

// Print debug text with a drop shadow.
void sMBDDebugPrint(u16 x, u16 y, char *str, u8 color, u8 shadow) {
    fontcolor = shadow;
    print8(x + 1, y + 1, str);
    fontcolor = color;
    print8(x, y, str);
}

// Follow the buttons as they are pressed. A wrong press starts the combination over;
// once every entry of the 0-terminated list has been pressed, progress is set to -1.
void sMBDDebugComboProc(void) {
    s16 unused;
    s16 unused2;
    UnkData *work;

    work = HuPrcCurrentGet()->user_data;

    for (;; HuPrcVSleep()) {
        if (*D_800D5558_main == 0) {
            continue;
        } else if (*D_800D5558_main != work->buttons[work->progress]) {
            work->progress = 0;
            continue;
        } else if (work->buttons[++work->progress] == 0) {
            work->progress = -1;
            break;
        }
    }

    while (1) {
        HuPrcVSleep();
    }
}

// Start watching for the given 0-terminated button combination.
void MBDDebugComboCreate(u16 *buttons) {
    Process *process;
    UnkData *work;

    process = omAddPrcObj(sMBDDebugComboProc, 0xEFFF, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, sizeof(UnkData));
    process->user_data = work;
    work->buttons = buttons;
    work->progress = 0;
    work->process = process;
}

// Delete the debug combination process.
void MBDDebugComboKill(Process **process) {
    omDelPrcObj(*process);
}

// 1 if the whole combination has been entered.
s32 MBDDebugComboDoneCheck(UnkData *work) {
    if (~work->progress) {
        return 0;
    } else {
        return 1;
    }
}
