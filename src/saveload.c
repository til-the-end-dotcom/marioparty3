#include "common.h"
#include "game/gamework_data.h"
#include "game/gamework_data.h"

// Saving and loading. The game's structures are packed into bit-compact form (SaveSystemStruct and
// related) and copied into the save file buffer, which carries a checksum at the end.
// The offsets (SaveSizeCommon and so on) lay the file out as: common settings, then separate areas for
// the kinds of suspended game, each with its own system data and player data.

extern u8 D_800A1E81_main;
extern u8 D_800D09A8_main[];
extern u8 D_800D0E50_main[];
extern u16 SaveSizeTotal;
extern u8 D_800BBAB0_main;
extern u8 gEncodedSaveBuffer[220];
extern u16 SaveSizeCommon;
extern u16 SaveSizeSystem;
extern u16 SaveSizePlayer;
void LoadSystemStruct(u8 *encoded, u8 *decoded);
void LoadPlayerStruct(u8 *encoded, u8 *decoded);
s32 SaveCommonStruct(u8 *sourceData);
void SLBoxSetChecksum(void);
s32 WriteEepromBox(s8 saveFileIndex);
void LoadCommonStruct(u8 *encoded, u8 *decoded);
s32 ReadEepromBox(s8, u16, void *, u16);
u16 CalcChecksumEeprom(u8 *data, u16 startIndex, u16 size);
void WriteEepromBoxBuf(s8, u16, void *, u16);
s32 ReadEepromCommonBuf(u8 *buf);

s32 SLSaveCommon(s32 flush);
s32 SaveSystemStruct(u8 *sourceData);
s32 SavePlayerStruct(u8 *sourceData);
void ClearBoxBuf(s8 saveFileIndex);

// Set the game data to its defaults and, if the EEPROM works, write a fresh save file.
void SLInitData(void) {
    GWInit();
    GWInitSaveData();
    GwCommon.languageIndex = 2;
    GwCommon.unk9F = 3;
    GwCommon.unkA2 = 3;
    GwCommon.unk9E = 3;
    GwCommon.unkA0 = 3;
    GwCommon.unkA1 = 3;
    D_800D09A8_main[0] &= ~1;
    D_800D09A8_main[1] = 0;
    if (D_800BBAB0_main != 0) {
        ClearBoxBuf(D_800A1E81_main);
        _SetFlag(0x2E);
        _SetFlag(0x2F);
        SLSaveCommon(0);
        memset(D_800D0E50_main + SaveSizeCommon, 0, 0x2A0 - SaveSizeCommon);
        SLBoxSetChecksum();
        WriteEepromBox(D_800A1E81_main);
    }
}

s32 SLReadCommonBlock(void);
s32 SLBoxChecksumOk(void);
void SLWriteCommonBlock(void);
void SLCurBoxNoSet(u32 box);
s32 InitEeprom(u8 *type);
s32 ClearEepromBox(s8);
extern s8 D_800A1E80_main;
extern s16 D_800A1E82_main;
extern u8 D_800D20EC_main;
extern u16 D_800D09BE_main;
extern u8 D_800D0450_main[];

// Boot check: find the EEPROM, repair a bad common block and clear corrupt save files. Returns bits that
// say what was reset (bits 0-2 the files, bit 3 the common block, 0x1F or 0xFF for larger problems).
s32 SLInit(void) {
    u8 eepType;
    s32 i;
    s32 ret;

    for (i = 0; i < 4; i++) {
        if (CheckControllerRead(i) == 1) {
            break;
        }
    }
    if (i == 4) {
        D_800A1E80_main = 1;
    }
    if (D_800A1E82_main == 0) {
        D_800A1E82_main = 1;
        if (InitEeprom(&eepType) != 0) {
            D_800BBAB0_main = 0;
        } else {
            D_800BBAB0_main = 1;
        }
    }
    if (D_800BBAB0_main != 0) {
        if (eepType == 1) {
            D_800D20EC_main = 0x1F;
        } else {
            D_800D20EC_main = 0;
        }
        ret = SLReadCommonBlock();
        if (D_800D09BE_main != CalcChecksumEeprom(D_800D0450_main, 0, 0x16)) {
            ret = 1;
        }
        if (ret != 0) {
            memset(D_800D09A8_main, 0, 0x18);
            D_800D09A8_main[1] = 0xFF;
            D_800D09A8_main[0] &= ~1;
            SLWriteCommonBlock();
            D_800D20EC_main |= 8;
        }
        for (i = 0; i < 3; i++) {
            SLCurBoxNoSet(i);
            ret = SLLoadCommon();
            if (ret == 0 && SLBoxChecksumOk() == 0) {
                ret = 1;
            }
            if (GwCommon.unk_00 == 0) {
                if (D_800D09A8_main[1] == i) {
                    D_800D09A8_main[1] = 0xFF;
                    SLWriteCommonBlock();
                }
            }
            if (GwCommon.unk_00 != 0 && ((GwCommon.unk_00 != 0x91) | (ret != 0))) {
                ClearEepromBox(i);
                D_800D20EC_main |= 1 << i;
            }
        }
        if (D_800D09A8_main[0] & 1) {
            HuSndMonoSet(1);
        } else {
            HuSndMonoSet(0);
        }
    } else {
        SLInitData();
        HuSndMonoSet(0);
        D_800D20EC_main = 0xFF;
    }
    GwSystem.minigame_index = 0;
    return D_800D20EC_main;
}

// Empty.
void func_80050044_main(void) {
}

// Empty.
void func_8005004C_main(void) {
}

// Empty.
void func_80050054_main(void) {
}

// Empty.
void func_8005005C_main(void) {
}

// Pack the common settings into the file buffer; write the file if flush is not 0.
s32 SLSaveCommon(s32 flush) {
    if (D_800BBAB0_main == 0) {
        return 0;
    }
    WriteEepromBoxBuf(D_800A1E81_main, 0, gEncodedSaveBuffer, SaveCommonStruct((u8 *)&GwCommon));
    if (flush != 0) {
        SLBoxSetChecksum();
        WriteEepromBox(D_800A1E81_main);
    } else {
        return 0;
    }
}

// Save the game in progress to its first area (system data and 4 players).
s32 SLSaveBoard(s32 flush) {
    s16 i;
    u16 offset;

    if (D_800BBAB0_main != 0) {
        SLSaveCommon(0);
        WriteEepromBoxBuf(D_800A1E81_main, SaveSizeCommon, gEncodedSaveBuffer, SaveSystemStruct((u8 *)&GwSystem));
        offset = SaveSizeCommon + SaveSizeSystem;
        for (i = 0; i < 4; i++) {
            WriteEepromBoxBuf(D_800A1E81_main, offset, gEncodedSaveBuffer, SavePlayerStruct((u8 *)&GwPlayer[i]));
            offset += SaveSizePlayer;
        }
        if (flush != 0) {
            SLBoxSetChecksum();
            WriteEepromBox(D_800A1E81_main);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

extern u16 SaveSizeSystem2;
s32 SaveSystemStruct2(u8 *sourceData);

// Save the game in progress to the two player area.
s32 SLSaveDuel(s32 flush) {
    s16 i;
    u16 offset;

    if (D_800BBAB0_main != 0) {
        SLSaveCommon(0);
        WriteEepromBoxBuf(D_800A1E81_main, SaveSizeCommon + (SaveSizeSystem + SaveSizePlayer * 4), gEncodedSaveBuffer, SaveSystemStruct2((u8 *)&GwSystem));
        offset = SaveSizeSystem2 + (SaveSizeCommon + (SaveSizeSystem + SaveSizePlayer * 4));
        for (i = 0; i < 2; i++) {
            WriteEepromBoxBuf(D_800A1E81_main, offset, gEncodedSaveBuffer, SavePlayerStruct((u8 *)&GwPlayer[i]));
            offset += SaveSizePlayer;
        }
        if (flush != 0) {
            SLBoxSetChecksum();
            WriteEepromBox(D_800A1E81_main);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

extern u16 SaveSizeStory;
s32 SaveStoryStruct(GW_STORY *);

// Save a story game: story data, system data and 4 players.
s32 SLSaveStory(s32 flush) {
    s16 i;
    u16 offset;

    if (D_800BBAB0_main != 0) {
        GwStory.unk_64[0] = GwStory.unk0;
        GwStory.unk_64[1] = GwStory.unk1;
        GwStory.unk_64[2] = GwStory.unk2;
        GwStory.unk_64[15] = GwStory.unkF;
        for (i = 0; i < 12; i++) {
            GwStory.unk_64[3 + i] = GwStory.unk3[i];
        }
        WriteEepromBoxBuf(D_800A1E81_main, SaveSizeCommon + (SaveSizeSystem + SaveSizePlayer * 4) + (SaveSizeSystem2 + SaveSizePlayer * 2) + SaveSizeSystem2, gEncodedSaveBuffer, SaveStoryStruct(&GwStory));
        SLSaveCommon(0);
        WriteEepromBoxBuf(D_800A1E81_main, SaveSizeCommon + (SaveSizeSystem + SaveSizePlayer * 4) + (SaveSizeSystem2 + SaveSizePlayer * 2), gEncodedSaveBuffer, SaveSystemStruct2((u8 *)&GwSystem));
        WriteEepromBoxBuf(D_800A1E81_main, SaveSizeCommon + (SaveSizeSystem + SaveSizePlayer * 4) + (SaveSizeSystem2 + SaveSizePlayer * 2) + SaveSizeSystem2, gEncodedSaveBuffer, SaveStoryStruct(&GwStory));
        offset = SaveSizeStory + (SaveSizeCommon + (SaveSizeSystem + SaveSizePlayer * 4) + (SaveSizeSystem2 + SaveSizePlayer * 2) + SaveSizeSystem2);
        for (i = 0; i < 4; i++) {
            WriteEepromBoxBuf(D_800A1E81_main, offset, gEncodedSaveBuffer, SavePlayerStruct((u8 *)&GwPlayer[i]));
            offset += SaveSizePlayer;
        }
        if (flush != 0) {
            SLBoxSetChecksum();
            return WriteEepromBox(D_800A1E81_main);
        }
        return 0;
    }
    return 0;
}


// Like SLSaveStory, but does not refresh the copy of the story fields first.
s32 SLSaveStoryNoCopy(s32 flush) {
    s16 i;
    u16 offset;

    if (D_800BBAB0_main != 0) {
        SLSaveCommon(0);
        WriteEepromBoxBuf(D_800A1E81_main, SaveSizeCommon + (SaveSizeSystem + SaveSizePlayer * 4) + (SaveSizeSystem2 + SaveSizePlayer * 2), gEncodedSaveBuffer, SaveSystemStruct2((u8 *)&GwSystem));
        WriteEepromBoxBuf(D_800A1E81_main, SaveSizeCommon + (SaveSizeSystem + SaveSizePlayer * 4) + (SaveSizeSystem2 + SaveSizePlayer * 2) + SaveSizeSystem2, gEncodedSaveBuffer, SaveStoryStruct(&GwStory));
        offset = SaveSizeStory + (SaveSizeCommon + (SaveSizeSystem + SaveSizePlayer * 4) + (SaveSizeSystem2 + SaveSizePlayer * 2) + SaveSizeSystem2);
        for (i = 0; i < 4; i++) {
            WriteEepromBoxBuf(D_800A1E81_main, offset, gEncodedSaveBuffer, SavePlayerStruct((u8 *)&GwPlayer[i]));
            offset += SaveSizePlayer;
        }
        if (flush != 0) {
            SLBoxSetChecksum();
            return WriteEepromBox(D_800A1E81_main);
        }
        return 0;
    }
    return 0;
}

// Load the current file and unpack the common settings. Returns 1 on a read error.
s32 SLLoadCommon(void) {
    if (D_800BBAB0_main == 0) {
        return 0;
    }
    if (ReadEepromBox(D_800A1E81_main | 0x80, 0, NULL, 0x2A0) != 0) {
        return 1;
    }
    LoadCommonStruct(D_800D0E50_main, (u8 *)&GwCommon);
    return 0;
}

// Load what SLSaveBoard saved.
s32 SLLoadBoard(void) {
    s16 offset;
    s16 i;

    if (D_800BBAB0_main != 0) {
        if (ReadEepromBox(D_800A1E81_main | 0x80, 0, NULL, 0x2A0) != 0) {
            return 1;
        }
        LoadSystemStruct(D_800D0E50_main + SaveSizeCommon, (u8 *)&GwSystem);
        offset = SaveSizeCommon + SaveSizeSystem;
        for (i = 0; i < 4; i++) {
            LoadPlayerStruct(D_800D0E50_main + offset, (u8 *)&GwPlayer[i]);
            offset += SaveSizePlayer;
        }
    }
    return 0;
}

void LoadSystemStruct2(u8 *encoded, u8 *decoded);
void SLAssignSparePads(void);

// Load the two player area, then give players 3 and 4 the unused controllers.
s32 SLLoadDuel(void) {
    s16 offset;
    s16 i;

    if (D_800BBAB0_main != 0) {
        if (ReadEepromBox(D_800A1E81_main | 0x80, 0, NULL, 0x2A0) != 0) {
            return 1;
        }
        LoadSystemStruct2(D_800D0E50_main + (SaveSizeCommon + (SaveSizeSystem + SaveSizePlayer * 4)), (u8 *)&GwSystem);
        offset = SaveSizeSystem2 + (SaveSizeCommon + (SaveSizeSystem + SaveSizePlayer * 4));
        for (i = 0; i < 4; i++) {
            LoadPlayerStruct(D_800D0E50_main + offset, (u8 *)&GwPlayer[i]);
            offset += SaveSizePlayer;
        }
        SLAssignSparePads();
    }
    return 0;
}

void LoadStoryStruct(u8 *encoded, u8 *decoded);

// Load a story game.
s32 SLLoadStory(void) {
    s16 i;
    s16 offset;

    if (D_800BBAB0_main != 0) {
        if (ReadEepromBox(D_800A1E81_main | 0x80, 0, NULL, 0x2A0) != 0) {
            return 1;
        }
        LoadSystemStruct2(D_800D0E50_main + (SaveSizeCommon + (SaveSizeSystem + SaveSizePlayer * 4) + (SaveSizeSystem2 + SaveSizePlayer * 2)), (u8 *)&GwSystem);
        LoadStoryStruct(D_800D0E50_main + (SaveSizeCommon + (SaveSizeSystem + SaveSizePlayer * 4) + (SaveSizeSystem2 + SaveSizePlayer * 2) + SaveSizeSystem2), (u8 *)&GwStory);
        GwStory.unk0 = GwStory.unk_64[0];
        GwStory.unk1 = GwStory.unk_64[1];
        GwStory.unk2 = GwStory.unk_64[2];
        GwStory.unkF = GwStory.unk_64[0xF];
        for (i = 0; i < 12; i++) {
            GwStory.unk3[i] = GwStory.unk_64[i + 3];
        }
        offset = SaveSizeStory + (SaveSizeCommon + (SaveSizeSystem + SaveSizePlayer * 4) + (SaveSizeSystem2 + SaveSizePlayer * 2) + SaveSizeSystem2);
        for (i = 0; i < 4; i++) {
            LoadPlayerStruct(D_800D0E50_main + offset, (u8 *)&GwPlayer[i]);
            offset += SaveSizePlayer;
        }
    }
    return 0;
}

// Read the 0x18 byte common block.
s32 SLReadCommonBlock(void) {
    return ReadEepromCommonBuf(D_800D09A8_main);
}

// Checksum and write the common block.
void SLWriteCommonBlock(void) {
    *(u16 *)&D_800D09A8_main[0x16] = CalcChecksumEeprom(D_800D09A8_main, 0, 0x16);
    WriteEepromCommonBuf(D_800D09A8_main);
}

// Put the checksum of the file buffer at its end.
void SLBoxSetChecksum(void) {
    u16 sp10 = CalcChecksumEeprom(D_800D0E50_main, 0, SaveSizeTotal);

    WriteEepromBoxBuf(D_800A1E81_main, SaveSizeTotal, &sp10, 2);
}

// True if the current file's checksum is right.
s32 SLBoxChecksumOk(void) {
    u16 sp10;

    ReadEepromBox(D_800A1E81_main, SaveSizeTotal, &sp10, 2);
    return sp10 == CalcChecksumEeprom(D_800D0E50_main, 0, SaveSizeTotal);
}

// Copy save file src to dst. Returns 1 on an error.
s32 SLBoxCopy(s16 src, s16 dst) {
    s32 prev = D_800A1E81_main;

    SLCurBoxNoSet(src);
    if (ReadEepromBox(D_800A1E81_main | 0x80, 0, 0, 0x2A0) != 0) {
        SLCurBoxNoSet(prev);
        return 1;
    }
    SLCurBoxNoSet(dst);
    if (WriteEepromBox(D_800A1E81_main) != 0) {
        SLCurBoxNoSet(prev);
        return 1;
    }
    SLCurBoxNoSet(prev);
}

// Select the current save file.
void SLCurBoxNoSet(u32 box) {
    D_800A1E81_main = box;
}

// Give players 3 and 4 the controller numbers that players 1 and 2 do not use.
void SLAssignSparePads(void) {
    s8 used[4];
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        used[i] = 0;
    }
    used[GwPlayer[0].pad] = -1;
    used[GwPlayer[1].pad] = -1;
    for (i = 0, j = 2; i < 4; i++) {
        if (used[i] == 0) {
            GwPlayer[j].pad = i;
            j++;
        }
    }
}
