// Board message windows: opening them, waiting for input and closing them.
// The versions that set the "any player" flag first let any human player
// advance the message instead of only the current one.

#include "common.h"
#include "game/board.h"
#include "101840.h"

extern s16 mbDlgWinTabSize;
extern s16 mbWinAnyPlayerF;

// Wait for the window to be dismissed.
static void sMBDlgWinWait(s16 winId) {
    if ((GwSystem.current_player_index == 4) || (mbWinAnyPlayerF != 0)) {
        MBWinAnyInputWait(winId);
        return;
    }
    MBWinInputWait(winId, GwSystem.current_player_index);
}

// Wait for the text to finish, leaving the window up.
static void sMBDlgWinTextWait(s16 winId, s32 playerNo) {
    if ((GwSystem.current_player_index == 4) || (mbWinAnyPlayerF != 0)) {
        MBWinAnyInputTextWait(winId);
        return;
    }
    MBWinInputTextWait(winId, playerNo);
}

// Wait for a window to be dismissed by playerNo, or by anyone if the any-player flag is set or the
// current player index is 4.
void MBWinPlayerWait(s16 winId, s32 playerNo) {
    if ((GwSystem.current_player_index == MB_MAX_PLAYERS) || (mbWinAnyPlayerF != 0)) {
        MBWinAnyInputWait(winId);
        return;
    }
    MBWinInputWait(winId, playerNo);
}

// Make a window of the given size, centered from left to right at height y;
// with y -1 it is centered on the screen.
s16 MBWinCreate(s16 portrait, s16 *size, s16 y) {
    s32 winId;

    if (y == -1) {
        if (portrait == y) {
            winId = HuWinPortraitCreate(-1, 0, 0, size[0], size[1], 2);
        } else {
            winId = HuWinPortraitCreate(portrait, 0, 0, size[0], size[1], 2);
        }
    } else {
        if (portrait == -1) {
            winId = HuWinPortraitCreate(-1, 0xA0 - size[0] / 2, y, size[0], size[1], 0);
        } else {
            winId = HuWinPortraitCreate(portrait, 0xA0 - size[0] / 2, y, size[0], size[1], 0);
        }
    }

    if (HuWinPauseF == 0) {
        HuWinAttrChange(winId, 0x40, 0x40);
    }

    return winId;
}

// Open a window sized for a message and show it without waiting.
void MBWinOpen(s32 mesNo) {
    s16 size[2];
    s16 winId;

    HuWinMesMaxSizeGet(1, size, mesNo);
    winId = HuWinPortraitCreate(-1, 0, 0, size[0], size[1], 2);
    mbWinId = winId;

    if (HuWinPauseF == 0) {
        HuWinAttrChange(winId, 0x40, 0x40);
    }

    HuWinMesSet(winId, mesNo, -1, -1);
    HuWinPortraitOpen(winId);
}

// Open a window with up to five pieces of text inserted into the message.
void MBWinInsertOpen(s32 mesNo, char *str0, u32 str1, u32 str2, u32 str3, u32 str4) {
    s16 size[2];
    s16 winId;

    // if arg isn't a pointer, treat as ID and return pointer to message from dynamic memory
    if (str0 != NULL) {
        HuWinInsertMesSizeSet((u32)str0, 0);
    }
    if (str1 != NULL) {
        HuWinInsertMesSizeSet(str1, 1);
    }
    if (str2 != NULL) {
        HuWinInsertMesSizeSet(str2, 2);
    }
    if (str3 != NULL) {
        HuWinInsertMesSizeSet(str3, 3);
    }
    if (str4 != NULL) {
        HuWinInsertMesSizeSet(str4, 4);
    }

    HuWinMesMaxSizeGet(1, size, mesNo);
    winId = HuWinPortraitCreate(-1, 0, 0, size[0], size[1], 2);
    mbWinId = winId;

    if (HuWinPauseF == 0) {
        HuWinAttrChange(winId, 0x40, 0x40);
    }
    if (str0 != NULL) {
        HuWinInsertMesSet(winId, (u32)str0, 0);
    }
    if (str1 != 0) {
        HuWinInsertMesSet(winId, str1, 1);
    }
    if (str2 != 0) {
        HuWinInsertMesSet(winId, str2, 2);
    }
    if (str3 != 0) {
        HuWinInsertMesSet(winId, str3, 3);
    }
    if (str4 != 0) {
        HuWinInsertMesSet(winId, str4, 4);
    }
    HuWinMesSet(winId, mesNo, -1, -1);
    HuWinPortraitOpen(winId);
}

// Wait for the current window's text on behalf of a player.
void MBWinTextWait(s32 playerNo) {
    sMBDlgWinTextWait(mbWinId, playerNo);
}

// Wait for the current window to be dismissed by a player.
void MBWinWaitForPlayer(s32 playerNo) {
    MBWinPlayerWait(mbWinId, playerNo);
}

// Close and remove the current window.
void MBWinCloseKill(void) {
    HuWinPortraitClose(mbWinId, 0);
    HuWinKill(mbWinId);
}

// Show a message, wait for it to be dismissed and remove it.
void MBDlgResultWinExec(s32 mesNo) {
    s16 size[2];
    s16 winId;

    HuWinMesMaxSizeGet(1, size, mesNo);
    winId = HuWinPortraitCreate(-1, 0, 0, size[0], size[1], 2);
    mbDlgWinId = winId;

    if (HuWinPauseF == 0) {
        HuWinAttrChange(winId, 0x40, 0x40);
    }

    HuWinMesSet(winId, mesNo, -1, -1);
    HuWinPortraitOpen(winId);
    sMBDlgWinWait(winId);
    HuWinPortraitClose(winId, 0);
    HuWinKill(winId);
}

// Show a message at height y, wait for it to be dismissed and remove it.
void MBDlgWinExecY(s16 portrait, s32 mesNo, s32 y) {
    s16 size[2];
    s16 winId;

    HuWinMesMaxSizeGet(1, size, mesNo);
    winId = MBWinCreate(portrait, size, y);
    mbDlgWinId = winId;
    HuWinMesSet(winId, mesNo, -1, -1);
    HuWinPortraitOpen(winId);
    sMBDlgWinWait(winId);
    HuWinPortraitClose(winId, 0);
    HuWinKill(winId);
}

// Show a message at the default height, wait for it to be dismissed and remove it.
void MBDlgWinExec(s32 portrait, s32 mesNo) {
    MBDlgWinExecY(portrait, mesNo, -1);
}

// MBDlgWinExec that any player can dismiss.
void MBDlgWinExecAny(s16 portrait, s32 mesNo) {
    mbWinAnyPlayerF = 1;
    MBDlgWinExecY(portrait, mesNo, -1);
    mbWinAnyPlayerF = 0;
}

// MBDlgWinExecY that any player can dismiss.
void MBDlgWinExecYAny(s16 portrait, s32 mesNo, s16 y) {
    mbWinAnyPlayerF = 1;
    MBDlgWinExecY(portrait, mesNo, y);
    mbWinAnyPlayerF = 0;
}

// Open a message window and return at once.
void MBDlgWinCreate(s32 portrait, s32 mesNo) {
    s16 size[2];
    s16 winId;

    HuWinMesMaxSizeGet(1, size, mesNo);
    winId = MBWinCreate(portrait, size, -1);
    mbDlgWinId = winId;
    HuWinMesSet(winId, mesNo, -1, -1);
    HuWinPortraitOpen(winId);
}

// Play the opening animation of the dialog window again.
void MBDlgWinReopen(void) {
    HuWinPortraitOpen(mbDlgWinId);
}

// Close the dialog window with its animation.
void MBDlgWinClose(void) {
    HuWinPortraitClose(mbDlgWinId, 0);
}

// Delete the dialog window.
void MBDlgWinKill(void) {
    HuWinKill(mbDlgWinId);
}

// Like MBDlgWinCreate with up to five inserted texts; waits for the text to finish.
void MBDlgWinInsertCreateY(s16 portrait, s32 mesNo, u32 str0, u32 str1, u32 str2, u32 str3, u32 str4, s16 y) {
    s16 size[2];
    s16 winId;

    if (str0 != 0) {
        HuWinInsertMesSizeSet(str0, 0);
    }
    if (str1 != 0) {
        HuWinInsertMesSizeSet(str1, 1);
    }
    if (str2 != 0) {
        HuWinInsertMesSizeSet(str2, 2);
    }
    if (str3 != 0) {
        HuWinInsertMesSizeSet(str3, 3);
    }
    if (str4 != 0) {
        HuWinInsertMesSizeSet(str4, 4);
    }

    HuWinMesMaxSizeGet(1, size, mesNo);
    winId = MBWinCreate(portrait, size, y);
    mbDlgWinId = winId;

    if (str0 != 0) {
        HuWinInsertMesSet(winId, str0, 0);
    }
    if (str1 != 0) {
        HuWinInsertMesSet(winId, str1, 1);
    }
    if (str2 != 0) {
        HuWinInsertMesSet(winId, str2, 2);
    }
    if (str3 != 0) {
        HuWinInsertMesSet(winId, str3, 3);
    }
    if (str4 != 0) {
        HuWinInsertMesSet(winId, str4, 4);
    }
    if (mbDlgWinTabSize != 0) {
        HuWinTabSet(winId, mbDlgWinTabSize);
    }

    HuWinMesSet(winId, mesNo, -1, -1);

    if (portrait == -1) {
        HuWinPortraitOpen(winId);
    } else {
        HuWinPortraitOpen(winId);
    }

    sMBDlgWinTextWait(winId, GwSystem.current_player_index);
}

// Open a message with up to five inserted texts at the default height, waiting for the text only.
void MBDlgWinInsertCreate(s16 portrait, s32 mesNo, s32 str0, s32 str1, s32 str2, s32 str3, s32 str4) {
    MBDlgWinInsertCreateY(portrait, mesNo, str0, str1, str2, str3, str4, -1);
}

// MBDlgWinInsertCreate that any player can dismiss.
void MBDlgWinInsertCreateAny(s16 portrait, s32 mesNo, u32 str0, u32 str1, u32 str2, u32 str3, u32 str4) {
    mbWinAnyPlayerF = 1;
    MBDlgWinInsertCreateY(portrait, mesNo, str0, str1, str2, str3, str4, -1);
    mbWinAnyPlayerF = 0;
}

// MBDlgWinInsertCreateY that any player can dismiss.
void MBDlgWinInsertCreateYAny(s16 portrait, s32 mesNo, u32 str0, u32 str1, u32 str2, u32 str3, u32 str4, s16 y) {
    mbWinAnyPlayerF = 1;
    MBDlgWinInsertCreateY(portrait, mesNo, str0, str1, str2, str3, str4, y);
    mbWinAnyPlayerF = 0;
}

// Set the dialog window's stat to 1 and wait for its text to finish, leaving it open.
void MBDlgWinNextWait(void) {
    HuWinData[mbDlgWinId].stat = 1;
    HuPrcVSleep();
    sMBDlgWinTextWait(mbDlgWinId, GwSystem.current_player_index);
}

// The same as MBDlgWinNextWait, with any player able to advance it.
void MBDlgWinNextWaitAny(void) {
    mbWinAnyPlayerF = 1;
    HuWinData[mbDlgWinId].stat = 1;
    HuPrcVSleep();
    sMBDlgWinTextWait(mbDlgWinId, GwSystem.current_player_index);
    mbWinAnyPlayerF = 0;
}

// Set the tab width given to later windows.
void MBDlgWinTabWidthSet(s32 value) {
    mbDlgWinTabSize = value;
}

// Reset the window tab width and the any-player flag. Run at board setup.
void MBDlgWinFlagInit(void) {
    mbDlgWinTabSize = 0;
    mbWinAnyPlayerF = 0;
}
