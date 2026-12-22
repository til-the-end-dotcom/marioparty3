#include "common.h"
#include "ovl_80.h"

// // Debug helpers: a button-combination watcher and a readout of the hidden block spaces.

extern s32 fontcolor;

typedef struct UnkData {
    Process *unk_00;
    u16 *unk_04;
    s16 unk_08;
} UnkData;

// // Print text with a one-pixel drop shadow (debug font).
static void sMBDebugPrint(u16 arg0, u16 arg1, char *arg2, u8 arg3, u8 arg4) {
    fontcolor = arg4;
    print8((arg0 + 1), (arg1 + 1), arg2);
    fontcolor = arg3;
    print8(arg0, arg1, arg2);
}

// // Follow the buttons as they are pressed. A wrong press starts the combination over;
// // once every entry of the 0-terminated list has been pressed, progress is set to -1.
static void sMBDebugComboProc(void) {
    s16 temp_v0;
    s16 temp_v0_2;
    UnkData *work;

    work = HuPrcCurrentGet()->user_data;

    for (;; HuPrcVSleep()) {
        if (*D_800D5558_main == 0) {
            continue;
        } else if (*D_800D5558_main != work->unk_04[work->unk_08]) {
            work->unk_08 = 0;
            continue;
        } else if (work->unk_04[++work->unk_08] == 0) {
            work->unk_08 = -1;
            break;
        }
    }

    while (1) {
        HuPrcVSleep();
    }
}

// // Start watching for the given 0-terminated button combination.
void MBDebugComboCreate(u16 *buttons) {
    Process *process;
    UnkData *work;

    process = omAddPrcObj(sMBDebugComboProc, 0xEFFF, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, sizeof(UnkData));
    process->user_data = work;
    work->unk_04 = buttons;
    work->unk_08 = 0;
    work->unk_00 = process;
}

void MBDebugComboKill(Process* arg0) {
    omDelPrcObj(arg0->next);
}

// // 1 if the whole combination has been entered.
s32 MBDebugComboDoneCheck(UnkData* arg0) {
    if (~arg0->unk_08) {
        return 0;
    } else {
        return 1;
    }
}

void func_800DA948_shared_board(void) {
}

// this needs a \0 due to rodata splitting problems
// // Print which spaces hold the hidden star block (KMS) and hidden coin block (KMC).
void MBDebugKakusiMasuPrint(s32 x, s16 y) {

    sprintf(D_800D5218_main, "KMS: %d", kakusiMasuStar);
    x = (x * 8) & 0xFFF8;
    sMBDebugPrint(x, (y * 8), D_800D5218_main, 0xF, 9);
    sprintf(D_800D5218_main, "KMC: %d\0", kakusiMasuCoin);
    sMBDebugPrint(x, ((y + 1) * 8), D_800D5218_main, 0xF, 9);
}

void func_800DAA14_shared_board(void) {
}

void func_800DAA1C_shared_board(void) {
}

void func_800DAA24_shared_board(void) {
}

void func_800DAA2C_shared_board(void) {
}

void func_800DAA34_shared_board(void) {
}
