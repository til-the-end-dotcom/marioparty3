#include "common.h"
#include "ovl_81.h"

extern s16 mbdWinAnyPlayerF;
extern s16 mbdWinId;

void MBDDlgWinExecSpeaker(s16 arg0, s32 arg1, s32 arg2);

extern s16 mbdDlgWinId;

// Wait for the window to be dismissed.
void sMBDDlgWinWait(s16 arg0) {
    if (mbdWinAnyPlayerF != 0) {
        MBDWinAnyInputWait(arg0);
        return;
    }
    MBDWinInputWait(arg0, (s32)GwSystem.current_player_index);
}

// Wait for the text to finish, leaving the window up.
void sMBDDlgWinTextWait(s32 arg0, s32 arg1) {
    if (GwSystem.current_player_index == 4 || mbdWinAnyPlayerF != 0) {
        MBDPlayerChoiceExec((s16)arg0);
    } else {
        MBDWinInputTextWait((s16)arg0, arg1);
    }
}

// Make a window for the message size in arg1, centred when a y position is given.
s16 MBDWinCreate(s16 arg0, s16 *arg1, s16 arg2) {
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

// Open a message window.
void MBDWinOpen(s32 arg0) {
    s16 sp18[2];
    s16 temp_v0;

    HuWinMesMaxSizeGet(1, sp18, arg0);
    temp_v0 = HuWinPortraitCreate(-1, 0, 0, sp18[0], sp18[1], 2);
    mbdWinId = temp_v0;

    if (D_800CB99C_main == 0) {
        HuWinAttrChange(temp_v0, 0x40, 0x40);
    }

    HuWinMesSet(temp_v0, arg0, -1, -1);
    HuWinPortraitOpen(temp_v0);
}

// Open a window with up to five pieces of text inserted into the message.
void MBDWinInsertOpen(s32 arg0, char *arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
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
    mbdWinId = temp_v0;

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

// Wait for the text of the current window.
void MBDDlgWinTextWaitCur(s32 arg0) {
    sMBDDlgWinTextWait((s32)mbdWinId, arg0);
}

// Close and remove the current window.
void MBDDlgWinCloseCur(void) {
    HuWinPortraitClose(mbdWinId, 0);
    HuWinKill(mbdWinId);
}

// Show a centered message and wait.
void MBDDlgWinExecCenter(s32 arg0) {
    s16 sp18[2];
    s16 temp_v0;

    HuWinMesMaxSizeGet(1, sp18, arg0);
    temp_v0 = HuWinPortraitCreate(-1, 0, 0, sp18[0], sp18[1], 2);
    mbdDlgWinId = temp_v0;

    if (D_800CB99C_main == 0) {
        HuWinAttrChange(temp_v0, 0x40, 0x40);
    }

    HuWinMesSet(temp_v0, arg0, -1, -1);
    HuWinPortraitOpen(temp_v0);
    sMBDDlgWinWait(temp_v0);
    HuWinPortraitClose(temp_v0, 0);
    HuWinKill(temp_v0);
}

// Show a message at height y, wait for it to be dismissed and remove it.
void MBDDlgWinExecSpeaker(s16 arg0, s32 arg1, s32 arg2) {
    s16 sp10[2];
    s16 temp_v0;

    HuWinMesMaxSizeGet(1, sp10, arg1);
    temp_v0 = MBDWinCreate(arg0, sp10, arg2);
    mbdDlgWinId = temp_v0;
    HuWinMesSet(temp_v0, arg1, -1, -1);
    HuWinPortraitOpen(temp_v0);
    sMBDDlgWinWait(temp_v0);
    HuWinPortraitClose(temp_v0, 0);
    HuWinKill(temp_v0);
}

// Show a speaker message and wait.
void MBDDlgWinExec(s16 arg0, s32 arg1) {
    MBDDlgWinExecSpeaker(arg0, arg1, -1);
}

// Same, with the speaker's voice off.
void MBDDlgWinExecQuiet(s16 arg0, s32 arg1) {
    mbdWinAnyPlayerF = 1;
    MBDDlgWinExecSpeaker(arg0, arg1, -1);
    mbdWinAnyPlayerF = 0;
}

// Show a message any player can close.
void MBDDlgWinExecYAny(s16 arg0, s32 arg1, s16 arg2) {
    mbdWinAnyPlayerF = 1;
    MBDDlgWinExecSpeaker(arg0, arg1, arg2);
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
void MBDDlgWinInsertCreateSpeaker(s16 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, s16 arg7) {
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
    temp_v0 = MBDWinCreate(arg0, sp10, arg7);
    mbdDlgWinId = temp_v0;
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
    if (mbdDlgWinSpeakerVoice != 0) {
        HuWinTabSet(temp_v0, mbdDlgWinSpeakerVoice);
    }
    HuWinMesSet(temp_v0, arg1, -1, -1);
    if (arg0 == -1) {
        HuWinPortraitOpen(temp_v0);
    } else {
        HuWinPortraitOpen(temp_v0);
    }

    sMBDDlgWinTextWait(temp_v0, GwSystem.current_player_index);
}

// Open a message with words filled in.
void MBDDlgWinInsertCreate(s16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    MBDDlgWinInsertCreateSpeaker(arg0, arg1, arg2, arg3, arg4, arg5, arg6, -1);
}

// Same, with the speaker's voice off.
void MBDDlgWinInsertCreateQuiet(s16 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    mbdWinAnyPlayerF = 1;
    MBDDlgWinInsertCreateSpeaker(arg0, arg1, arg2, arg3, arg4, arg5, arg6, (s16)-1);
    mbdWinAnyPlayerF = 0;
}

// Same, for a window any player can close.
void MBDDlgWinInsertCreateYAny(s16 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, s16 arg7) {
    mbdWinAnyPlayerF = 1;
    MBDDlgWinInsertCreateSpeaker(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    mbdWinAnyPlayerF = 0;
}

// Wait for the current player to answer.
void MBDDlgWinPromptWait(void) {
    D_800CC69C_main[mbdDlgWinId].unk20 = 1;
    HuPrcVSleep();
    sMBDDlgWinTextWait(mbdDlgWinId, GwSystem.current_player_index);
}

// Same, with the speaker's voice off.
void MBDDlgWinPromptWaitQuiet(void) {
    mbdWinAnyPlayerF = 1;
    D_800CC69C_main[mbdDlgWinId].unk20 = 1;
    HuPrcVSleep();
    sMBDDlgWinTextWait(mbdDlgWinId, GwSystem.current_player_index);
    mbdWinAnyPlayerF = 0;
}

// Sets a value applied to later windows (window field unk_35, meaning unknown).
void MBDDlgWinSpeakerSet(s16 arg0) {
    mbdDlgWinSpeakerVoice = arg0;
}

// Set the window flags.
void MBDDlgWinFlagInit(void) {
    mbdDlgWinSpeakerVoice = 0;
    mbdWinAnyPlayerF = 0;
}
