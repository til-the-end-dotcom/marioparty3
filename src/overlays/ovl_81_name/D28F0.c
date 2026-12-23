#include "common.h"
#include "ovl_81.h"

extern s16 mbdWinAnyPlayerF;
extern s16 mbdWinId;

void MBDDlgWinExecSpeaker(s16 portrait, s32 mesNo, s32 y);

extern s16 mbdDlgWinId;

// Wait for the window to be dismissed.
void sMBDDlgWinWait(s16 winId) {
    if (mbdWinAnyPlayerF != 0) {
        MBDWinAnyInputWait(winId);
        return;
    }
    MBDWinInputWait(winId, (s32)GwSystem.current_player_index);
}

// Wait for the text to finish, leaving the window up.
void sMBDDlgWinTextWait(s32 winId, s32 playerNo) {
    if (GwSystem.current_player_index == 4 || mbdWinAnyPlayerF != 0) {
        MBDPlayerChoiceExec((s16)winId);
    } else {
        MBDWinInputTextWait((s16)winId, playerNo);
    }
}

// Make a window for the message size in size, centered when a y position is given.
s16 MBDWinCreate(s16 portrait, s16 *size, s16 y) {
    s32 result;

    if (y == -1) {
        if (portrait == y) {
            result = HuWinPortraitCreate(-1, 0, 0, size[0], size[1], 2);
        } else {
            result = HuWinPortraitCreate(portrait, 0, 0, size[0], size[1], 2);
        }
    } else {
        if (portrait == -1) {
            result = HuWinPortraitCreate(-1, 0xA0 - size[0] / 2, y, size[0], size[1], 0);
        } else {
            result = HuWinPortraitCreate(portrait, 0xA0 - size[0] / 2, y, size[0], size[1], 0);
        }
    }

    if (D_800CB99C_main == 0) {
        HuWinAttrChange(result, 0x40, 0x40);
    }

    return result;
}

// Open a message window.
void MBDWinOpen(s32 mesNo) {
    s16 size[2];
    s16 winId;

    HuWinMesMaxSizeGet(1, size, mesNo);
    winId = HuWinPortraitCreate(-1, 0, 0, size[0], size[1], 2);
    mbdWinId = winId;

    if (D_800CB99C_main == 0) {
        HuWinAttrChange(winId, 0x40, 0x40);
    }

    HuWinMesSet(winId, mesNo, -1, -1);
    HuWinPortraitOpen(winId);
}

// Open a window with up to five pieces of text inserted into the message.
void MBDWinInsertOpen(s32 mesNo, char *str0, u32 str1, u32 str2, u32 str3, u32 str4) {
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
    mbdWinId = winId;

    if (D_800CB99C_main == 0) {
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

// Wait for the text of the current window.
void MBDDlgWinTextWaitCur(s32 playerNo) {
    sMBDDlgWinTextWait((s32)mbdWinId, playerNo);
}

// Close and remove the current window.
void MBDDlgWinCloseCur(void) {
    HuWinPortraitClose(mbdWinId, 0);
    HuWinKill(mbdWinId);
}

// Show a centered message and wait.
void MBDDlgWinExecCenter(s32 mesNo) {
    s16 size[2];
    s16 winId;

    HuWinMesMaxSizeGet(1, size, mesNo);
    winId = HuWinPortraitCreate(-1, 0, 0, size[0], size[1], 2);
    mbdDlgWinId = winId;

    if (D_800CB99C_main == 0) {
        HuWinAttrChange(winId, 0x40, 0x40);
    }

    HuWinMesSet(winId, mesNo, -1, -1);
    HuWinPortraitOpen(winId);
    sMBDDlgWinWait(winId);
    HuWinPortraitClose(winId, 0);
    HuWinKill(winId);
}

// Show a message at height y, wait for it to be dismissed and remove it.
void MBDDlgWinExecSpeaker(s16 portrait, s32 mesNo, s32 y) {
    s16 size[2];
    s16 winId;

    HuWinMesMaxSizeGet(1, size, mesNo);
    winId = MBDWinCreate(portrait, size, y);
    mbdDlgWinId = winId;
    HuWinMesSet(winId, mesNo, -1, -1);
    HuWinPortraitOpen(winId);
    sMBDDlgWinWait(winId);
    HuWinPortraitClose(winId, 0);
    HuWinKill(winId);
}

// Show a speaker message and wait.
void MBDDlgWinExec(s16 portrait, s32 mesNo) {
    MBDDlgWinExecSpeaker(portrait, mesNo, -1);
}

// Same, for a window any player can close.
void MBDDlgWinExecQuiet(s16 portrait, s32 mesNo) {
    mbdWinAnyPlayerF = 1;
    MBDDlgWinExecSpeaker(portrait, mesNo, -1);
    mbdWinAnyPlayerF = 0;
}

// Show a message any player can close.
void MBDDlgWinExecYAny(s16 portrait, s32 mesNo, s16 y) {
    mbdWinAnyPlayerF = 1;
    MBDDlgWinExecSpeaker(portrait, mesNo, y);
    mbdWinAnyPlayerF = 0;
}

// Open a speaker message without waiting.
void MBDDlgWinSpeakerCreate(s16 portrait, s32 mess) {
    s16 size[4];
    s16 window;

    HuWinMesMaxSizeGet(1, size, mess);
    window = MBDWinCreate(portrait, size, -1);
    mbdDlgWinId = window;
    HuWinMesSet(window, mess, -1, -1);
    HuWinPortraitOpen(window);
}

// Finish opening the current window.
void MBDDlgWinOpen(void) {
    HuWinPortraitOpen(mbdDlgWinId);
}

// Close the current window.
void MBDDlgWinClose(void) {
    HuWinPortraitClose(mbdDlgWinId, 0);
}

// Remove the current window.
void MBDDlgWinKill(void) {
    HuWinKill(mbdDlgWinId);
}

// Like MBDDlgWinCreate with up to five inserted texts; waits for the text to finish.
void MBDDlgWinInsertCreateSpeaker(s16 portrait, s32 mesNo, u32 str0, u32 str1, u32 str2, u32 str3, u32 str4, s16 y) {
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
    winId = MBDWinCreate(portrait, size, y);
    mbdDlgWinId = winId;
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
    if (mbdDlgWinSpeakerVoice != 0) {
        HuWinTabSet(winId, mbdDlgWinSpeakerVoice);
    }
    HuWinMesSet(winId, mesNo, -1, -1);
    if (portrait == -1) {
        HuWinPortraitOpen(winId);
    } else {
        HuWinPortraitOpen(winId);
    }

    sMBDDlgWinTextWait(winId, GwSystem.current_player_index);
}

// Open a message with words filled in.
void MBDDlgWinInsertCreate(s16 portrait, s32 mesNo, s32 str0, s32 str1, s32 str2, s32 str3, s32 str4) {
    MBDDlgWinInsertCreateSpeaker(portrait, mesNo, str0, str1, str2, str3, str4, -1);
}

// Same, for a window any player can close.
void MBDDlgWinInsertCreateQuiet(s16 portrait, s32 mesNo, u32 str0, u32 str1, u32 str2, u32 str3, u32 str4) {
    mbdWinAnyPlayerF = 1;
    MBDDlgWinInsertCreateSpeaker(portrait, mesNo, str0, str1, str2, str3, str4, (s16)-1);
    mbdWinAnyPlayerF = 0;
}

// Same, for a window any player can close.
void MBDDlgWinInsertCreateYAny(s16 portrait, s32 mesNo, u32 str0, u32 str1, u32 str2, u32 str3, u32 str4, s16 y) {
    mbdWinAnyPlayerF = 1;
    MBDDlgWinInsertCreateSpeaker(portrait, mesNo, str0, str1, str2, str3, str4, y);
    mbdWinAnyPlayerF = 0;
}

// Wait for the current player to answer.
void MBDDlgWinPromptWait(void) {
    D_800CC69C_main[mbdDlgWinId].unk20 = 1;
    HuPrcVSleep();
    sMBDDlgWinTextWait(mbdDlgWinId, GwSystem.current_player_index);
}

// Same, for a window any player can close.
void MBDDlgWinPromptWaitQuiet(void) {
    mbdWinAnyPlayerF = 1;
    D_800CC69C_main[mbdDlgWinId].unk20 = 1;
    HuPrcVSleep();
    sMBDDlgWinTextWait(mbdDlgWinId, GwSystem.current_player_index);
    mbdWinAnyPlayerF = 0;
}

// Sets a value applied to later windows (window field unk_35, meaning unknown).
void MBDDlgWinSpeakerSet(s16 voice) {
    mbdDlgWinSpeakerVoice = voice;
}

// Clear the speaker voice and the any-player flag.
void MBDDlgWinFlagInit(void) {
    mbdDlgWinSpeakerVoice = 0;
    mbdWinAnyPlayerF = 0;
}
