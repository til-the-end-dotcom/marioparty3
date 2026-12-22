#include "common.h"
#include "ovl_81.h"

typedef struct UnkData {
    Process *unk_00;
    u16 *unk_04;
    s16 unk_08;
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
    s16 temp_v0;
    s16 temp_v0_2;
    UnkData *temp_s0;

    temp_s0 = HuPrcCurrentGet()->user_data;

    for (;; HuPrcVSleep()) {
        if (*D_800D5558_main == 0) {
            continue;
        } else if (*D_800D5558_main != temp_s0->unk_04[temp_s0->unk_08]) {
            temp_s0->unk_08 = 0;
            continue;
        } else if (temp_s0->unk_04[++temp_s0->unk_08] == 0) {
            temp_s0->unk_08 = -1;
            break;
        }
    }

    while (1) {
        HuPrcVSleep();
    }
}

// Start watching for the given 0-terminated button combination.
void MBDDebugComboCreate(u16 *arg0) {
    Process *process;
    UnkData *temp_v0_2;

    process = omAddPrcObj(sMBDDebugComboProc, 0xEFFF, 0, 0x40);
    temp_v0_2 = HuMemMemoryAlloc(process->heap, sizeof(UnkData));
    process->user_data = temp_v0_2;
    temp_v0_2->unk_04 = arg0;
    temp_v0_2->unk_08 = 0;
    temp_v0_2->unk_00 = process;
}

// Delete the debug combination process.
void MBDDebugComboKill(Process **arg0) {
    omDelPrcObj(*arg0);
}

// 1 if the whole combination has been entered.
s32 MBDDebugComboDoneCheck(UnkData *arg0) {
    if (~arg0->unk_08) {
        return 0;
    } else {
        return 1;
    }
}
