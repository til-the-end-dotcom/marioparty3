// Packs save structures into bit strings and unpacks them, using tables that give the bits per
// field, the field count and the offset. Start with SaveFileEncode and SaveFileDecode.

#include "common.h"

void SaveBitWrite(s32 bit);

extern u8 gEncodedSaveBuffer[220];
extern s32 D_800BBAA0_main;
extern s32 D_800BBAA4_main;
extern u8 SaveLayoutPlayer[];
extern u8 SaveLayoutSystem[];
extern u8 SaveLayoutSystem2[];
extern u8 SaveLayoutCommon[];
extern u8 SaveLayoutStory[];
void SaveFileDecode(u8 *, u8 *, u8 *);
s32 SaveFileEncode(u8 *sourceData, u8 *encodingScheme);
// extern char D_800A7B40_main[];

extern u16 SaveSizeSystem2;
extern u16 SaveSizeSystem;
extern u16 SaveSizePlayer;
extern u16 SaveSizeStory;
extern u16 SaveSizeTotal;
extern u16 SaveSizeCommon;

// Works out the packed size of each save structure and of the whole save.
void SaveEncodedSizesCalc(void) {
    u8 *p;
    s16 bits;
    s32 q;

    bits = 0;
    for (p = SaveLayoutCommon; *p != 0; p += 3) {
        bits += p[0] * p[1];
    }
    q = bits / 8;
    if (bits & 7) {
        SaveSizeCommon = q + 1;
    } else {
        SaveSizeCommon = q;
    }
    bits = 0;
    for (p = SaveLayoutSystem; *p != 0; p += 3) {
        bits += p[0] * p[1];
    }
    q = bits / 8;
    if (bits & 7) {
        SaveSizeSystem = q + 1;
    } else {
        SaveSizeSystem = q;
    }
    bits = 0;
    for (p = SaveLayoutSystem2; *p != 0; p += 3) {
        bits += p[0] * p[1];
    }
    q = bits / 8;
    if (bits & 7) {
        SaveSizeSystem2 = q + 1;
    } else {
        SaveSizeSystem2 = q;
    }
    bits = 0;
    for (p = SaveLayoutPlayer; *p != 0; p += 3) {
        bits += p[0] * p[1];
    }
    q = bits / 8;
    if (bits & 7) {
        SaveSizePlayer = q + 1;
    } else {
        SaveSizePlayer = q;
    }
    bits = 0;
    for (p = SaveLayoutStory; *p != 0; p += 3) {
        bits += p[0] * p[1];
    }
    q = bits / 8;
    if (bits & 7) {
        SaveSizeStory = q + 1;
    } else {
        SaveSizeStory = q;
    }
    SaveSizeTotal = SaveSizeCommon + (SaveSizeSystem + SaveSizePlayer * 4) + (SaveSizeSystem2 + SaveSizePlayer * 2) +
                      (SaveSizeStory + SaveSizeSystem2 + SaveSizePlayer * 4);
}

// Packs a structure with the layout table SaveLayoutSystem.
s32 SaveSystemStruct(u8 *sourceData) {
    return SaveFileEncode(sourceData, SaveLayoutSystem);
}

// Packs a structure with the layout table SaveLayoutSystem2.
s32 SaveSystemStruct2(u8 *sourceData) {
    return SaveFileEncode(sourceData, SaveLayoutSystem2);
}

// Packs a player structure.
s32 SavePlayerStruct(u8 *sourceData) {
    return SaveFileEncode(sourceData, SaveLayoutPlayer);
}

// Packs a structure with the layout table SaveLayoutCommon.
s32 SaveCommonStruct(u8 *sourceData) {
    return SaveFileEncode(sourceData, SaveLayoutCommon);
}

// Packs a structure with the layout table SaveLayoutStory.
s32 SaveStoryStruct(u8 *sourceData) {
    return SaveFileEncode(sourceData, SaveLayoutStory);
}

// Bit-packs a structure. Each table entry gives bits per field, field count and offset.
s32 SaveFileEncode(u8 *sourceData, u8 *encodingScheme) {
    s32 value;
    s16 bitCount;
    u8 *currentDataPtr;
    s16 fieldIndex, byteIndex, bitIndex, schemeIndex;

    for (schemeIndex = 0; schemeIndex < ARRAY_COUNT(gEncodedSaveBuffer); schemeIndex++) {
        gEncodedSaveBuffer[schemeIndex] = 0;
    }

    D_800BBAA4_main = 0;
    D_800BBAA0_main = 0;

    while (*encodingScheme != 0) {
        currentDataPtr = (sourceData + encodingScheme[2]);
        for (fieldIndex = 0; fieldIndex < encodingScheme[1]; fieldIndex++) {
            if (encodingScheme[0] > 16) {
                for (byteIndex = 0; byteIndex < (encodingScheme[0] >> 3); byteIndex++, currentDataPtr++) {
                    value = *currentDataPtr;
                    for (bitIndex = 0; bitIndex < 8; bitIndex++, value *= 2) {
                        SaveBitWrite(value & 0x80);
                    }
                }
                continue;
            } else {
                if (encodingScheme[0] > 8) {
                    value = *currentDataPtr << (16 - encodingScheme[0]);
                    bitCount = encodingScheme[0] - 8;
                    for (bitIndex = 0; bitIndex < bitCount; bitIndex++, value *= 2) {
                        SaveBitWrite(value & 0x80);
                    }
                    currentDataPtr++;
                    value = *currentDataPtr;
                    bitCount = 8;
                } else {
                    value = *currentDataPtr << (8 - encodingScheme[0]);
                    bitCount = encodingScheme[0];
                }
                for (bitIndex = 0; bitIndex < bitCount; bitIndex++, value *= 2) {
                    SaveBitWrite(value & 0x80);
                }
            }
            currentDataPtr++;
        }
        encodingScheme += 3; // advance to next encoding tuplet
    }

    gEncodedSaveBuffer[D_800BBAA0_main] <<= 8 - D_800BBAA4_main;
    if (D_800BBAA4_main == 0) {
        D_800BBAA0_main--;
    }
    if (D_800BBAA0_main > ARRAY_COUNT(gEncodedSaveBuffer)) {
        osSyncPrintf("SaveCompBuffer Max Over!\n");
    }
    return D_800BBAA0_main + 1;
}

// Appends one bit to the packed buffer.
void SaveBitWrite(s32 bit) {
    gEncodedSaveBuffer[D_800BBAA0_main] *= 2;
    gEncodedSaveBuffer[D_800BBAA0_main] |= bit ? 1 : 0;

    if (++D_800BBAA4_main >= 8) {
        D_800BBAA0_main++;
        D_800BBAA4_main = 0;
    }
}

// Unpacks a structure with the layout table SaveLayoutSystem.
void LoadSystemStruct(u8 *encoded, u8 *decoded) {
    memset(decoded, 0, 0x62);
    SaveFileDecode(encoded, decoded, SaveLayoutSystem);
}

// Unpacks a structure with the layout table SaveLayoutSystem2.
void LoadSystemStruct2(u8 *encoded, u8 *decoded) {
    memset(decoded, 0, 0x62);
    SaveFileDecode(encoded, decoded, SaveLayoutSystem2);
}

// Unpacks a player structure.
void LoadPlayerStruct(u8 *encoded, u8 *decoded) {
    memset(decoded, 0, 0x38);
    SaveFileDecode(encoded, decoded, SaveLayoutPlayer);
}

// Unpacks a structure with the layout table SaveLayoutCommon.
void LoadCommonStruct(u8 *encoded, u8 *decoded) {
    memset(decoded, 0, 0xA4);
    SaveFileDecode(encoded, decoded, SaveLayoutCommon);
}

// Unpacks a structure with the layout table SaveLayoutStory.
void LoadStoryStruct(u8 *encoded, u8 *decoded) {
    memset(decoded, 0, 0x74);
    SaveFileDecode(encoded, decoded, SaveLayoutStory);
}

s32 SaveBitRead(void);

// Unpacks bit-packed data back into a structure using a layout table.
void SaveFileDecode(u8 *encoded, u8 *decoded, u8 *encodingScheme) {
    u8 *currentDataPtr;
    s16 fieldIndex, byteIndex, bitIndex, schemeIndex;
    s16 n;
    u8 val;

    for (schemeIndex = 0; schemeIndex < ARRAY_COUNT(gEncodedSaveBuffer); schemeIndex++) {
        gEncodedSaveBuffer[schemeIndex] = *encoded++;
    }

    D_800BBAA4_main = 0;
    D_800BBAA0_main = 0;

    while (*encodingScheme != 0) {
        currentDataPtr = (decoded + encodingScheme[2]);
        for (fieldIndex = 0; fieldIndex < encodingScheme[1]; fieldIndex++) {
            if (encodingScheme[0] > 16) {
                for (byteIndex = 0; byteIndex < (encodingScheme[0] >> 3); byteIndex++, currentDataPtr++) {
                    val = 0;
                    for (bitIndex = 0; bitIndex < 8; bitIndex++) {
                        val = val * 2 | (SaveBitRead() ? 1 : 0);
                    }
                    *currentDataPtr = val;
                }
                continue;
            }
            val = 0;
            if (encodingScheme[0] > 8) {
                n = encodingScheme[0] - 8;
                for (bitIndex = 0; bitIndex < n; bitIndex++) {
                    val = val * 2 | (SaveBitRead() ? 1 : 0);
                }
                *currentDataPtr++ = val;
                n = 8;
            } else {
                n = encodingScheme[0];
            }
            val = 0;
            for (bitIndex = 0; bitIndex < n; bitIndex++) {
                val = val * 2 | (SaveBitRead() ? 1 : 0);
            }
            *currentDataPtr++ = val;
        }
        encodingScheme += 3;
    }
}

// Returns the next bit of the packed buffer.
s32 SaveBitRead(void) {
    s32 bit = gEncodedSaveBuffer[D_800BBAA0_main] & 0x80;

    gEncodedSaveBuffer[D_800BBAA0_main] <<= 1;
    D_800BBAA4_main++;
    if (D_800BBAA4_main >= 8) {
        D_800BBAA0_main++;
        D_800BBAA4_main = 0;
    }
    return bit;
}
