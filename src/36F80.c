#include "common.h"
#include "malloc.h"
#include "rom.h"
#include "decode.h"

// Game text: the string data is a table of directories in ROM, each a compressed list of strings.
// A message id is (directory << 8) | string number.

// string table parsing code.

extern u32 D_800B1A40_main;  // strings ROM pointer
extern s32 D_800B1A44_main;  // string directory count
extern u32 *D_800B1A48_main; // string directory table
extern s32 D_800B1A4C_main;  // string directory table size

// Read the directory table of the string data at this ROM address.
void func_80036380_main(u32 romAddr) {
    s32 stringDirTableSize;
    u32 *stringDirTable;
    u32 *stringsHeader;

    D_800B1A40_main = romAddr;
    stringsHeader = HuMemMemoryAllocPerm(16);
    dmaRead(romAddr, (u8 *)stringsHeader, 16);
    D_800B1A44_main = *stringsHeader;
    HuMemMemoryFreePerm(stringsHeader);
    stringDirTableSize = D_800B1A44_main * 4;
    D_800B1A4C_main = stringDirTableSize;
    stringDirTable = HuMemMemoryAllocPerm(stringDirTableSize);
    D_800B1A48_main = stringDirTable;
    dmaRead(romAddr + 4, (u8 *)stringDirTable, D_800B1A4C_main);
}

// Switch to another string data (for example another language) and reread the table.
void func_80036414_main(u32 ptr) {
    D_800B1A40_main = ptr;
    dmaRead(ptr + 4, (u8 *)D_800B1A48_main, D_800B1A4C_main);
}

struct str80036448 {
    u32 unk0;
    s32 unk4; // decompressed size
    s32 unk8; // compression type
};

struct string_dir_header {
    s32 decompressedSize;
    s32 compressionType;
};

// Get the ROM address, size and compression type of one string directory.
void func_80036448_main(s32 dir, struct str80036448 *info) {
    u32 temp_a0;
    struct string_dir_header *dirHeader;

    dirHeader = HuMemMemoryAllocPerm(16);
    temp_a0 = D_800B1A40_main + D_800B1A48_main[dir];
    info->unk0 = temp_a0;
    dmaRead(temp_a0, (u8 *)dirHeader, 16);
    info->unk0 = info->unk0 + 8;
    info->unk4 = dirHeader->decompressedSize;
    info->unk8 = dirHeader->compressionType;
    HuMemMemoryFreePerm(dirHeader);
}

// Return a newly allocated copy of the string with this id, or NULL. Free it with func_800365E8_main.
void *func_800364DC_main(s32 messageId) {
    struct str80036448 info;
    u8 *data;
    u8 *p;
    u8 *out;
    s16 len;
    s32 i;

    func_80036448_main(messageId >> 8, &info);
    out = NULL;
    data = HuMemMemoryAllocPerm((info.unk4 + 1) & ~1);
    if (data != NULL) {
        DecodeData(info.unk0, data, info.unk4, info.unk8);
        p = data + 4;
        for (i = 0; i < (messageId & 0xFF); i++) {
            p += 4;
        }
        p = data + *(s32 *)p;
        len = *(s16 *)p;
        out = HuMemMemoryAllocPerm(len);
        if (out != NULL) {
            for (i = 0; i < len; i++) {
                out[i] = *(p + i + 2);
            }
        }
        HuMemMemoryFreePerm(data);
    }
    return out;
}

// Free a string returned by func_800364DC_main.
void func_800365E8_main(void *ptr) {
    if (ptr != NULL) {
        HuMemMemoryFreePerm(ptr);
    }
}
