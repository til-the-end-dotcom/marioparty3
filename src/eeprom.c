// Save data on the 16 kbit EEPROM: an 8 byte "HUDSON" signature, a 0x18 byte common block, then 3
// save files of 0x2A0 bytes from offset 0x20. HuEepromBuf is the buffer of one save file,
// HuEepromBoxNo the file it holds. All EEPROM work runs on the controller (SI) thread.

#include "common.h"
#include "siman.h"

#define SAVE_FILE_HEADER_SIZE 0x20
#define SAVE_FILE_SIZE 0x2A0

typedef struct EepData {
    /* 0x00 */ u16 eepFileOffset;
    /* 0x04 */ u8 *eepromBuffer;
    /* 0x08 */ u16 size;
} EepData; // sizeof 0x0C

typedef struct UnkEepStruct {
    char unk_00[0x10];
} UnkEepStruct;

typedef struct unkfunc_8001AFD8 {
    s16 unk0;
    struct unkfunc_8001AFD8 *unk4; // is this correct?
    s16 unk8;
} unkfunc_8001AFD8;

typedef struct unkfunc_8007EE0C {
    void *_InitEepromFunc;  // func pointer
    unkfunc_8001AFD8 *unk4; // is this correct?
    s32 unk8;
    OSMesgQueue *mesgQueue;
} unkfunc_8007EE0C;

extern u8 HuEepromSigTbl[];
extern u8 HuEepromCommonBuf[];
extern u8 HuEepromBoxValidF;
extern u8 HuEepromBoxNo;
extern u8 HuEepromBuf[];
extern u8 D_80097711_main;
extern u8 SLCurBoxNo;
s32 ReadEepromBox(s8, u16, void *, u16);
s32 _ReadEeprom(EepData *data);
s32 _DestroyEeprom(void);

void ClearCommonBuf(void);
s32 _WriteEeprom(EepData *data);
s32 ClearEepromBox(s8);
s32 WriteEeprom(OSMesgQueue *queue, u8 block, u8 *buffer, s32 size);

// Checks for a 16 kbit EEPROM. If the signature is missing, writes a new one, clears the common
// block and the three files, and reports that through outIsNew.
s32 _InitEeprom(s8 **outIsNew) {
    s16 probe;
    s32 isNew;
    s16 i;

    HuEepromBoxValidF = 0;
    HuEepromBoxNo = 0xFF;
    isNew = 0;
    probe = osEepromProbe(&siEventMesgQ);
    if ((probe) == 0) {
        for (i = 0; i < 4; i++) {
            probe = osEepromProbe(&siEventMesgQ);
            if (probe != 0) {
                break;
            }
        }

        ASSERT(i != 4);
    }

    ASSERT(probe == EEPROM_TYPE_16K);

    if (osEepromLongRead(&siEventMesgQ, 0, HuEepromBuf, EEPROM_BLOCK_SIZE) != 0) {
        return EEPROM_TYPE_16K;
    }

    i = 0;
    if (HuEepromSigTbl[i] != 0) {
        while (1) {
            if (HuEepromBuf[i] != HuEepromSigTbl[i]) {
                isNew = 1;
                // Write "HUDSON\0\0" header
                for (i = 0; i < EEPROM_BLOCK_SIZE; i++) {
                    HuEepromBuf[i] = HuEepromSigTbl[i];
                }

                // Write it again just to be sure
                for (i = 0; i < EEPROM_BLOCK_SIZE; i++) {
                    HuEepromBuf[i] = HuEepromSigTbl[i];
                }

                ClearCommonBuf();
                WriteEeprom(&siEventMesgQ, 1, HuEepromCommonBuf, 0x18);

                for (i = 0; i < 3; i++) {
                    if (ClearEepromBox(i)) {
                        return EEPROM_TYPE_16K;
                    }
                }

                for (i = 0; i < 8; i++) {
                    HuEepromBuf[i] = HuEepromSigTbl[i];
                }

                if (WriteEeprom(&siEventMesgQ, 0, HuEepromBuf, 8) == 0) {
                    **outIsNew = isNew;
                    return 0;
                }
                return EEPROM_TYPE_16K;
            }
            i++;
            if (HuEepromSigTbl[i] == 0) {
                break;
            }
        }
    }
    **outIsNew = isNew;
    return 0;
}

// Ask the SI thread to run _InitEeprom and return its result.
s32 InitEeprom(unkfunc_8001AFD8 *outIsNew) {
    HuSiMessage mesg;
    unkfunc_8001AFD8 *arg = outIsNew; //?

    return RequestSIFunction(&mesg, (void *)&_InitEeprom, &arg, 1);
}

// Writes a range, widened to whole 8 byte blocks. Returns 2 on failure.
s32 _WriteEeprom(EepData *data) {
    u16 alignedOffset = (data->eepFileOffset >> 3);
    u16 alignedSize = (data->size + (data->eepFileOffset & 7) + 7) & ~7;
    u8 *alignedEepBuffer = (u8 *)((u32)data->eepromBuffer & ~7);

    return (WriteEeprom(&siEventMesgQ, alignedOffset, alignedEepBuffer, alignedSize) != 0) * 2;
}

// Copies data into the file buffer and writes that range of save file box.
s32 WriteEepromBox2(s8 box, u16 offset, u8 *src, u16 size) {
    HuSiMessage mesg;
    EepData data;
    s16 i;
    s32 ret;

    HuEepromBoxValidF = 0;
    if (offset < 8) {
        return 2;
    }
    for (i = 0; i < size; i++) {
        if (offset + i >= 0x800) {
            break;
        }
        HuEepromBuf[offset + i] = src[i];
    }
    data.eepFileOffset = (box * SAVE_FILE_SIZE) + offset + SAVE_FILE_HEADER_SIZE;
    data.eepromBuffer = HuEepromBuf + offset;
    data.size = size;
    ret = RequestSIFunction(&mesg, &_WriteEeprom, &data, 1);
    if (ret == 0) {
        HuEepromBoxNo = box;
    }
    return ret;
}

// Writes the whole file buffer as save file saveFileIndex.
void WriteEepromBox(s8 saveFileIndex) {
    HuSiMessage mesg;
    EepData data;

    HuEepromBoxValidF = 0;
    data.eepFileOffset = (saveFileIndex * SAVE_FILE_SIZE) + SAVE_FILE_HEADER_SIZE;
    data.eepromBuffer = HuEepromBuf;
    data.size = SAVE_FILE_SIZE;
    if (RequestSIFunction(&mesg, &_WriteEeprom, &data, 1) == 0) {
        HuEepromBoxNo = saveFileIndex;
    }
}

// Copies data into the buffer as save file box, first reading file SLCurBoxNo (probably the
// current file) if another is held. Nothing is written until WriteEepromBox.
void WriteEepromBoxBuf(s8 box, u16 offset, u8 *src, u16 size) {
    s16 i;

    if (box != HuEepromBoxNo) {
        ReadEepromBox(SLCurBoxNo | 0x80, 0, NULL, 0x2A0);
        HuEepromBoxNo = box;
    }
    for (i = 0; i < size; i++) {
        if (offset + i >= 0x800) {
            break;
        }
        HuEepromBuf[offset + i] = src[i];
    }
}

// Reads a range, widened to whole 8 byte blocks. Returns 2 on failure.
s32 _ReadEeprom(EepData *data) {
    if (osEepromLongRead(&siEventMesgQ, data->eepFileOffset >> 3, data->eepromBuffer, (u16)((data->size + (data->eepFileOffset & 7) + 7) & ~7)) != 0) {
        return 2;
    }
    return 0;
}

// Reads save file box into the buffer (unless already held) and copies part of it to dst. With bit
// 0x80 set in box it only loads the file.
s32 ReadEepromBox(s8 box, u16 offset, void *dst, u16 size) {
    HuSiMessage mesg;
    EepData data;
    s32 ret;

    if (box != HuEepromBoxNo || HuEepromBoxValidF == 0) {
        data.eepFileOffset = ((box & 0x7F) * SAVE_FILE_SIZE) + SAVE_FILE_HEADER_SIZE;
        data.eepromBuffer = HuEepromBuf;
        data.size = SAVE_FILE_SIZE;
        ret = RequestSIFunction(&mesg, &_ReadEeprom, &data, 1);
        if (ret != 0) {
            return ret;
        }
        HuEepromBoxValidF = 1;
        HuEepromBoxNo = box;
    }
    if (!(box & 0x80)) {
        bcopy(&HuEepromBuf[offset], dst, size);
    }
    return 0;
}

// Writes the 0x18 byte common block.
s32 WriteEepromCommonBuf(void *src) {
    HuSiMessage mesg;
    EepData data;
    s32 ret;

    bcopy(src, HuEepromCommonBuf, 0x18);
    data.eepFileOffset = 8;
    data.eepromBuffer = HuEepromCommonBuf;
    data.size = 0x18;
    ret = RequestSIFunction(&mesg, &_WriteEeprom, &data, 1);
    if (ret != 0) {
        return ret;
    }
    return 0;
}

// Reads the 0x18 byte common block.
s32 ReadEepromCommonBuf(void *dst) {
    HuSiMessage mesg;
    EepData data;
    s32 ret;

    data.eepFileOffset = 8;
    data.eepromBuffer = HuEepromCommonBuf;
    data.size = 0x18;
    ret = RequestSIFunction(&mesg, &_ReadEeprom, &data, 1);
    if (ret != 0) {
        return ret;
    }
    bcopy(HuEepromCommonBuf, dst, 0x18);
    return 0;
}

// Invalidate a save file by zeroing its first 8 bytes.
s32 ClearEepromBox(s8 box) {
    u8 zeros[8];

    memset(zeros, 0, 8);
    return (WriteEeprom(&siEventMesgQ, (box * SAVE_FILE_SIZE + SAVE_FILE_HEADER_SIZE) >> 3, zeros, 8) != 0) * 2;
}

// Zeroes the file buffer.
void ClearBoxBuf(void) {
    memset(HuEepromBuf, 0, 0x2A0U);
}

// Zeroes the common block buffer.
void ClearCommonBuf(void) {
    memset(HuEepromCommonBuf, 0, 0x18U);
}

// Overwrites the first block, so the next start treats the EEPROM as new.
s32 _DestroyEeprom(void) {
    if (osEepromWrite(&siEventMesgQ, 0, &D_80097711_main) != 0) {
        return 2;
    }
    return 0;
}

// Ask the SI thread to run _DestroyEeprom. Not called by any C code.
s32 DestroyEeprom(void) {
    HuSiMessage mesg;

    return RequestSIFunction(&mesg, &_DestroyEeprom, NULL, 1);
}

// Inverted 16 bit sum of size bytes from startIndex.
u16 CalcChecksumEeprom(u8 *data, u16 startIndex, u16 size) {
    u16 checksum = 0;

    while (size--) {
        checksum += data[startIndex];
        startIndex += 1;
    }

    return ~checksum;
}

// Low level write. It first reads a neighboring block into a buffer that is not used.
s32 WriteEeprom(OSMesgQueue *queue, u8 block, u8 *buffer, s32 size) {
    UnkEepStruct scratch;

    osEepromLongRead(queue, (block ^ 1), (u8 *)&scratch, 8);
    return osEepromLongWrite(queue, block, buffer, size);
}
