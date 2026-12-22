#include "common.h"
#include "game/board.h"
#include "101840.h"

// Board message windows: opening them, waiting for input and closing them.
// The versions that set the "any player" flag first let any human player
// advance the message instead of only the current one.

extern s16 D_80101480_shared_board;
extern s16 mbWinAnyPlayerF;

// Wait for the window to be dismissed.
static void sMBDlgWinWait(s16 arg0) {
    if ((GwSystem.current_player_index == 4) || (mbWinAnyPlayerF != 0)) {
        MBWinAnyInputWait(arg0);
        return;
    }
    MBWinInputWait(arg0, GwSystem.current_player_index);
}

// Wait for the text to finish, leaving the window up.
static void sMBDlgWinTextWait(s16 arg0, s32 arg1) {
    if ((GwSystem.current_player_index == 4) || (mbWinAnyPlayerF != 0)) {
        MBWinAnyInputTextWait(arg0);
        return;
    }
    MBWinInputTextWait(arg0, arg1);
}

void MBWinPlayerWait(s16 arg0, s32 arg1) {
    if ((GwSystem.current_player_index == MB_MAX_PLAYERS) || (mbWinAnyPlayerF != 0)) {
        MBWinAnyInputWait(arg0);
        return;
    }
    MBWinInputWait(arg0, arg1);
}

// Make a window for the message size in arg1, centred when a y position is given.
s16 MBWinCreate(s16 arg0, s16 *arg1, s16 arg2) {
    s32 result;

    if (arg2 == -1) {
        if (arg0 == arg2) {
            result = HuWinPortraitCreate(-1, 0, 0, arg1[0], arg1[1], 2);
        } else {
            result = HuWinPortraitCreate(arg0, 0, 0, arg1[0], arg1[1], 2);
        }
    } else {
        if (arg0 == -1) {
            result = HuWinPortraitCreate(-1, 0xA0 - arg1[0] / 2, arg2, arg1[0], arg1[1], 0);
        } else {
            result = HuWinPortraitCreate(arg0, 0xA0 - arg1[0] / 2, arg2, arg1[0], arg1[1], 0);
        }
    }

    if (D_800CB99C_main == 0) {
        HuWinAttrChange(result, 0x40, 0x40);
    }

    return result;
}

void MBWinOpen(s32 arg0) {
    s16 sp18[2];
    s16 temp_v0;

    HuWinMesMaxSizeGet(1, sp18, arg0);
    temp_v0 = HuWinPortraitCreate(-1, 0, 0, sp18[0], sp18[1], 2);
    mbWinId = temp_v0;

    if (D_800CB99C_main == 0) {
        HuWinAttrChange(temp_v0, 0x40, 0x40);
    }

    HuWinMesSet(temp_v0, arg0, -1, -1);
    HuWinPortraitOpen(temp_v0);
}

// Open a window with up to five pieces of text inserted into the message.
void MBWinInsertOpen(s32 arg0, char *arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s16 sp18[2];
    s16 temp_v0;

    // if arg isn't a pointer, treat as ID and return pointer to message from dynamic memory
    if (arg1 != NULL) {
        HuWinInsertMesSizeSet((u32)arg1, 0);
    }
    if (arg2 != NULL) {
        HuWinInsertMesSizeSet(arg2, 1);
    }
    if (arg3 != NULL) {
        HuWinInsertMesSizeSet(arg3, 2);
    }
    if (arg4 != NULL) {
        HuWinInsertMesSizeSet(arg4, 3);
    }
    if (arg5 != NULL) {
        HuWinInsertMesSizeSet(arg5, 4);
    }

    HuWinMesMaxSizeGet(1, sp18, arg0);
    temp_v0 = HuWinPortraitCreate(-1, 0, 0, sp18[0], sp18[1], 2);
    mbWinId = temp_v0;

    if (D_800CB99C_main == 0) {
        HuWinAttrChange(temp_v0, 0x40, 0x40);
    }
    if (arg1 != NULL) {
        HuWinInsertMesSet(temp_v0, (u32)arg1, 0);
    }
    if (arg2 != 0) {
        HuWinInsertMesSet(temp_v0, arg2, 1);
    }
    if (arg3 != 0) {
        HuWinInsertMesSet(temp_v0, arg3, 2);
    }
    if (arg4 != 0) {
        HuWinInsertMesSet(temp_v0, arg4, 3);
    }
    if (arg5 != 0) {
        HuWinInsertMesSet(temp_v0, arg5, 4);
    }
    HuWinMesSet(temp_v0, arg0, -1, -1);
    HuWinPortraitOpen(temp_v0);
}

void MBWinTextWait(s32 arg0) {
    sMBDlgWinTextWait(mbWinId, arg0);
}

void MBWinWaitForPlayer(s32 arg0) {
    MBWinPlayerWait(mbWinId, arg0);
}

void MBWinCloseKill(void) {
    HuWinPortraitClose(mbWinId, 0);
    HuWinKill(mbWinId);
}

void MBDlgResultWinExec(s32 arg0) {
    s16 sp18[2];
    s16 temp_v0;

    HuWinMesMaxSizeGet(1, sp18, arg0);
    temp_v0 = HuWinPortraitCreate(-1, 0, 0, sp18[0], sp18[1], 2);
    mbDlgWinId = temp_v0;

    if (D_800CB99C_main == 0) {
        HuWinAttrChange(temp_v0, 0x40, 0x40);
    }

    HuWinMesSet(temp_v0, arg0, -1, -1);
    HuWinPortraitOpen(temp_v0);
    sMBDlgWinWait(temp_v0);
    HuWinPortraitClose(temp_v0, 0);
    HuWinKill(temp_v0);
}

// Show a message at height y, wait for it to be dismissed and remove it.
void MBDlgWinExecY(s16 arg0, s32 arg1, s32 arg2) {
    s16 sp10[2];
    s16 temp_v0;

    HuWinMesMaxSizeGet(1, sp10, arg1);
    temp_v0 = MBWinCreate(arg0, sp10, arg2);
    mbDlgWinId = temp_v0;
    HuWinMesSet(temp_v0, arg1, -1, -1);
    HuWinPortraitOpen(temp_v0);
    sMBDlgWinWait(temp_v0);
    HuWinPortraitClose(temp_v0, 0);
    HuWinKill(temp_v0);
}

void MBDlgWinExec(s32 arg0, s32 arg1) {
    MBDlgWinExecY(arg0, arg1, -1);
}

void MBDlgWinExecAny(s16 arg0, s32 arg1) {
    mbWinAnyPlayerF = 1;
    MBDlgWinExecY(arg0, arg1, -1);
    mbWinAnyPlayerF = 0;
}

void MBDlgWinExecYAny(s16 arg0, s32 arg1, s16 arg2) {
    mbWinAnyPlayerF = 1;
    MBDlgWinExecY(arg0, arg1, arg2);
    mbWinAnyPlayerF = 0;
}

// Open a message window and return at once.
void MBDlgWinCreate(s32 arg0, s32 arg1) {
    s16 sp10[2];
    s16 temp_v0;

    HuWinMesMaxSizeGet(1, sp10, arg1);
    temp_v0 = MBWinCreate(arg0, sp10, -1);
    mbDlgWinId = temp_v0;
    HuWinMesSet(temp_v0, arg1, -1, -1);
    HuWinPortraitOpen(temp_v0);
}

void MBDlgWinReopen(void) {
    HuWinPortraitOpen(mbDlgWinId);
}

void MBDlgWinClose(void) {
    HuWinPortraitClose(mbDlgWinId, 0);
}

void MBDlgWinKill(void) {
    HuWinKill(mbDlgWinId);
}

// Like MBDlgWinCreate with up to five inserted texts; waits for the text to finish.
void MBDlgWinInsertCreateY(s16 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, s16 arg7) {
    s16 sp10[2];
    s16 temp_v0;

    if (arg2 != 0) {
        HuWinInsertMesSizeSet(arg2, 0);
    }
    if (arg3 != 0) {
        HuWinInsertMesSizeSet(arg3, 1);
    }
    if (arg4 != 0) {
        HuWinInsertMesSizeSet(arg4, 2);
    }
    if (arg5 != 0) {
        HuWinInsertMesSizeSet(arg5, 3);
    }
    if (arg6 != 0) {
        HuWinInsertMesSizeSet(arg6, 4);
    }

    HuWinMesMaxSizeGet(1, sp10, arg1);
    temp_v0 = MBWinCreate(arg0, sp10, arg7);
    mbDlgWinId = temp_v0;

    if (arg2 != 0) {
        HuWinInsertMesSet(temp_v0, arg2, 0);
    }
    if (arg3 != 0) {
        HuWinInsertMesSet(temp_v0, arg3, 1);
    }
    if (arg4 != 0) {
        HuWinInsertMesSet(temp_v0, arg4, 2);
    }
    if (arg5 != 0) {
        HuWinInsertMesSet(temp_v0, arg5, 3);
    }
    if (arg6 != 0) {
        HuWinInsertMesSet(temp_v0, arg6, 4);
    }
    if (D_80101480_shared_board != 0) {
        HuWinTabSet(temp_v0, D_80101480_shared_board);
    }

    HuWinMesSet(temp_v0, arg1, -1, -1);

    if (arg0 == -1) {
        HuWinPortraitOpen(temp_v0);
    } else {
        HuWinPortraitOpen(temp_v0);
    }

    sMBDlgWinTextWait(temp_v0, GwSystem.current_player_index);
}

void MBDlgWinInsertCreate(s16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    MBDlgWinInsertCreateY(arg0, arg1, arg2, arg3, arg4, arg5, arg6, -1);
}

void MBDlgWinInsertCreateAny(s16 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    mbWinAnyPlayerF = 1;
    MBDlgWinInsertCreateY(arg0, arg1, arg2, arg3, arg4, arg5, arg6, -1);
    mbWinAnyPlayerF = 0;
}

void MBDlgWinInsertCreateYAny(s16 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, s16 arg7) {
    mbWinAnyPlayerF = 1;
    MBDlgWinInsertCreateY(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    mbWinAnyPlayerF = 0;
}

void MBDlgWinNextWait(void) {
    D_800CC69C_main[mbDlgWinId].unk20 = 1;
    HuPrcVSleep();
    sMBDlgWinTextWait(mbDlgWinId, GwSystem.current_player_index);
}

void MBDlgWinNextWaitAny(void) {
    mbWinAnyPlayerF = 1;
    D_800CC69C_main[mbDlgWinId].unk20 = 1;
    HuPrcVSleep();
    sMBDlgWinTextWait(mbDlgWinId, GwSystem.current_player_index);
    mbWinAnyPlayerF = 0;
}

// Sets a value applied to later windows (window field unk_35, meaning unknown).
void func_800ECAA8_shared_board(s32 arg0) {
    D_80101480_shared_board = arg0;
}

void MBDlgWinFlagInit(void) {
    D_80101480_shared_board = 0;
    mbWinAnyPlayerF = 0;
}
