// Access to the game work that is kept in the save: minigame unlocks and records,
// per board play counts and the two sets of flags.

#include "common.h"
#include "pad.h"

extern s32 GWContConnectedF;

// Clear the common and story work and set their starting values.
void GWInit(void) {
    GW_COMMON *gw = &GwCommon;

    bzero(&GwCommon, sizeof(GwCommon));
    bzero(&GwStory, sizeof(GwStory));

    gw->unk_00 = 0x91;
    GwSystem.current_board_index = 0;
    GwSystem.minigame_index = 0;
}

// Set the current minigame number.
void GWMgNoSet(s8 minigame) {
    GwSystem.minigame_index = minigame;
}

// Byte and bit for a minigame. A negative number means the current minigame.
void GWMgBitGet(s16 bitPos, s16 *byteIdx, s16 *bitIdx) {
    s16 pos;

    if (bitPos < 0 && GwSystem.minigame_index > 0) {
        pos = GwSystem.minigame_index - 1;
    } else {
        if (bitPos < 0) {
            pos = 0;
        } else {
            pos = bitPos;
        }
    }

    *byteIdx = pos / 8;
    *bitIdx = pos % 8;
}

// Unlock a minigame.
void GWMgUnlockSet(s16 bitPos) {
    s16 outBytePos;
    s16 outBitPos;

    GWMgBitGet(bitPos, &outBytePos, &outBitPos);
    GwCommon.mgUnlock[outBytePos] |= (1 << outBitPos);
}

// Lock a minigame again.
void GWMgUnlockReset(s16 bitPos) {
    s16 outBytePos;
    s16 outBitPos;

    GWMgBitGet(bitPos, &outBytePos, &outBitPos);
    GwCommon.mgUnlock[outBytePos] &= ~(1 << outBitPos);
}

// Nonzero if the minigame is unlocked.
s16 GWMgUnlockCheck(s16 bitPos) {
    s16 byteIdx;
    s16 bitIdx;

    GWMgBitGet(bitPos, &byteIdx, &bitIdx);
    return GwCommon.mgUnlock[byteIdx] & (1 << bitIdx);
}

// Store a minigame record, unless practice mode is on (flag 0xF).
void GWMgRecordSet(s16 record, u16 value) {
    if (_CheckFlag(0xF) == 0) {
        GwCommon.mgRecord[record] = value;
    }
}

// A minigame record.
u16 GWMgRecordGet(s16 record) {
    return GwCommon.mgRecord[record];
}

// Set the current board.
void GWBoardNoSet(s8 boardIndex) {
    GwSystem.current_board_index = boardIndex;
}

// 9 bytes of records for a board (negative: the current one).
// There are two tables, chosen by bit 0 of the play mode.
u8 *GWBoardRecordGet(s16 board) {
    s16 idx = board;

    if (board < 0) {
        idx = GwSystem.current_board_index;
    }

    if (GwSystem.playMode & 1) {
        return (u8 *)&GwCommon.unk_1D[2] + idx * 9;
    }
    return (u8 *)&GwCommon.unk_1D[0x38] + idx * 9;
}

// Times a board has been played.
u8 GWPlayNumGet(s16 board) {
    return *GWBoardRecordGet(board);
}

// Count a play of a board. The count is a byte, so the limit of 999 has no effect.
void GWPlayNumInc(s16 board) {
    u8 *record = GWBoardRecordGet(board);
    s16 num;
    s16 override;

    if (board < 0) {
        board = GwSystem.current_board_index;
    }
    if (board < 8) {
        num = *record + 1;
        // always 0 here, but the original still sets it (the unused a0 = 0)
        override = 0;
        if (num < 0 || num > 999) {
            num = 999;
        }
        if (override != 0) {
            num = override;
        }
        *record = num;
    }
}

// Count a play of a board by a character, up to 99.
void GWCharPlayNumInc(s16 board, s16 character) {
    u8 *record = GWBoardRecordGet(board);

    if (board < 0) {
        board = GwSystem.current_board_index;
    }
    if (board < 8) {
        record += character;
        if (record[1] < 99U) {
            record[1]++;
        }
    }
}

// Returns 0. The record it looks up is not used.
s32 GWBoardRecordStub(s16 board) {
    // 0x18 of stack is reserved but unused in the original; the array keeps the frame.
    s32 buf[6];

    GWBoardRecordGet(board);
    return 0;
}

// Writes the first record byte back unchanged, so it has no effect.
void GWBoardRecordNop1(s16 board) {
    u8 *record = GWBoardRecordGet(board);
    *record = *record;
}

// Writes the first record byte back unchanged, so it has no effect.
void GWBoardRecordNop2(s16 board) {
    u8 *record = GWBoardRecordGet(board);
    *record = *record;
}

// Test a flag kept in the common work.
s32 _CheckFlag(s32 flag) {
    return GwCommon.flag[flag / 8] & (1 << flag % 8);
}

// Set a common flag.
void _SetFlag(s32 flag) {
    GwCommon.flag[flag / 8] |= (1 << flag % 8);
}

// Clear a common flag.
void _ClearFlag(s32 flag) {
    GwCommon.flag[flag / 8] &= ~(1 << flag % 8);
}

// Test a flag of the current game.
s32 GWBoardFlagCheck(s32 flag) {
    return GwSystem.data_flags[flag / 8] & (1 << flag % 8);
}

// Set a flag of the current game.
void GWBoardFlagSet(s32 flag) {
    GwSystem.data_flags[flag / 8] |= (1 << flag % 8);
}

// Clear a flag of the current game.
void GWBoardFlagClear(s32 flag) {
    GwSystem.data_flags[flag / 8] &= ~(1 << flag % 8);
}

// Remember whether controller 1 is answering. TRUE means it is, despite the name.
void GWContErrorSet(void) {
    if (CheckControllerRead(0) != FALSE) {
        GWContConnectedF = TRUE;
        return;
    }
    GWContConnectedF = FALSE;
}

// The result of the last GWContErrorSet.
s32 GWContErrorGet(void) {
    return GWContConnectedF;
}
