// Debug helpers: a button-combination watcher and a readout of the hidden block spaces.

#include "common.h"
#include "ovl_80.h"

extern s32 fontcolor;

typedef struct UnkData {
    Process *unk_00;
    u16 *unk_04;
    s16 unk_08;
} UnkData;

// Print text with a one-pixel drop shadow (debug font).
static void sMBDebugPrint(u16 x, u16 y, char *str, u8 color, u8 shadowColor) {
    fontcolor = shadowColor;
    print8((x + 1), (y + 1), str);
    fontcolor = color;
    print8(x, y, str);
}

// Follow the buttons as they are pressed. A wrong press starts the combination over;
// once every entry of the 0-terminated list has been pressed, progress is set to -1.
static void sMBDebugComboProc(void) {
    UnkData *work;

    work = HuPrcCurrentGet()->user_data;

    for (;; HuPrcVSleep()) {
        if (*HuPadBtnDown == 0) {
            continue;
        } else if (*HuPadBtnDown != work->unk_04[work->unk_08]) {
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

// Start watching for the given 0-terminated button combination.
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

// Delete the process in the given process's next field. Not called by any C code.
void MBDebugComboKill(Process* process) {
    omDelPrcObj(process->next);
}

// 1 if the whole combination has been entered.
s32 MBDebugComboDoneCheck(UnkData* work) {
    if (~work->unk_08) {
        return 0;
    } else {
        return 1;
    }
}

// Empty function. Not called by any C code.
void func_800DA948_shared_board(void) {
}

// this needs a \0 due to rodata splitting problems
// Print which spaces hold the hidden star block (KMS) and hidden coin block (KMC).
void MBDebugKakusiMasuPrint(s32 x, s16 y) {

    sprintf(omDbgStrBuf, "KMS: %d", kakusiMasuStar);
    x = (x * 8) & 0xFFF8;
    sMBDebugPrint(x, (y * 8), omDbgStrBuf, 0xF, 9);
    sprintf(omDbgStrBuf, "KMC: %d\0", kakusiMasuCoin);
    sMBDebugPrint(x, ((y + 1) * 8), omDbgStrBuf, 0xF, 9);
}

// Empty function. Not called by any C code.
void func_800DAA14_shared_board(void) {
}

// Empty function. Not called by any C code.
void func_800DAA1C_shared_board(void) {
}

// Empty function. Not called by any C code.
void func_800DAA24_shared_board(void) {
}

// Empty function. Not called by any C code.
void func_800DAA2C_shared_board(void) {
}

// Empty function. Not called by any C code.
void func_800DAA34_shared_board(void) {
}
