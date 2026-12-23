// The file system in ROM: a table of directories, each with a table of files.
// A file number is (directory << 16) | file. One directory table is cached.

#include "common.h"
#include "game/data.h"
#include "rom.h"
#include "malloc.h"
#include "mallocblock.h"
#include "decode.h"

// -----------------------------------------------------------------

// Read the directory table at the start of the file system.
void DataInit(u32 fsRomPtr) {
    s32 dirTblSize;
    HuArchive *archiveHeader;

    DataRomAddr = fsRomPtr;
    archiveHeader = &gArchive;

    dmaRead(fsRomPtr, (u8 *)archiveHeader, 16);

    DataDirMax = archiveHeader->count;
    dirTblSize = archiveHeader->count * 4;
    DataDirTbl = (s32 *)HuMemMemoryAllocPerm(dirTblSize);

    dmaRead(fsRomPtr + 4, (u8 *)DataDirTbl, dirTblSize);

    DataFileRomAddr = DataRomAddr;
    DataFileMax = DataDirMax;
    DataFileTbl = DataDirTbl;
}

// -----------------------------------------------------------------

// Read a file's header: ROM address of the data, decoded size and compression type.
void DataInfoRead(EArchiveType type, s32 index, HuFileInfo *info) {
    HuArchive *archiveHeader;
    archiveHeader = &gArchive;

    switch (type) {
        case ARCHIVE_DIRECT:
            info->bytes = DataRomAddr + DataDirTbl[index];
            break;
        case ARCHIVE_CACHED:
            info->bytes = DataFileRomAddr + DataFileTbl[index];
            break;
    }

    dmaRead(info->bytes, (u8 *)archiveHeader, 16);

    info->bytes += 8;
    info->size = archiveHeader->count;
    info->compType = archiveHeader->offsets[0];
}

// -----------------------------------------------------------------

/**
 * Reads a file from the main filesystem and decodes it.
 * File is in the permanent heap.
 */
void *DataRead(s32 dirAndFile) {
    u32 dir;
    u32 file;

    dir = dirAndFile >> 16;
    file = dirAndFile & 0xFFFF;

    if (dir < DataDirMax) {
        DataDirInit(ARCHIVE_DIRECT, dir);

        if (file < DataFileMax) {
            return DataDecode(ARCHIVE_CACHED, file);
        }
    }

    return NULL;
}

// -----------------------------------------------------------------

// As DataRead, but in the temporary heap.
void *DataReadTemp(s32 dirAndFile) {
    u32 dir;
    u32 file;

    dir = dirAndFile >> 16;
    file = dirAndFile & 0xFFFF;

    if (dir < DataDirMax) {
        DataDirInit(ARCHIVE_DIRECT, dir);

        if (file < DataFileMax) {
            return DataDecodeTemp(ARCHIVE_CACHED, file);
        }
    }

    return NULL;
}

// -----------------------------------------------------------------

// As DataRead, but allocated with a memory tag.
void *DataReadNum(s32 dirAndFile, s32 tag) {
    u32 dir;
    u32 file;

    dir = dirAndFile >> 16;
    file = dirAndFile & 0xFFFF;

    if (dir < DataDirMax) {
        DataDirInit(ARCHIVE_DIRECT, dir);

        if (file < DataFileMax) {
            return DataDecodeNum(ARCHIVE_CACHED, file, tag);
        }
    }

    return NULL;
}

// -----------------------------------------------------------------

/**
 * Read file, allocate space in perm heap, decode it.
 */
void *DataDecode(EArchiveType type, s32 index) {
    HuFileInfo info;
    void *ret;

    DataInfoRead(type, index, &info);
    ret = HuMemMemoryAllocPerm((info.size + 1) & -2);
    if (ret != NULL) {
        DecodeData(info.bytes, ret, info.size, info.compType);
    }
    return ret;
}

// -----------------------------------------------------------------

/**
 * Read file, allocate space in temp heap, decode it.
 */
void *DataDecodeTemp(EArchiveType type, s32 index) {
    HuFileInfo info;
    void *ret;

    DataInfoRead(type, index, &info);
    ret = HuMemMemoryAllocTemp((info.size + 1) & -2);
    if (ret != NULL) {
        DecodeData(info.bytes, ret, info.size, info.compType);
    }
    return ret;
}

// -----------------------------------------------------------------

// Read file, allocate space with a memory tag, decode it.
void *DataDecodeNum(EArchiveType type, s32 index, s32 tag) {
    HuFileInfo info;
    void *block;

    DataInfoRead(type, index, &info);
    block = HuMemAllocTag((info.size + 1) & ~1, tag);
    if (block != NULL) {
        DecodeData(info.bytes, block, info.size, info.compType);
    }
    return block;
}

// -----------------------------------------------------------------

// Free a file read with DataRead.
void DataClose(void *data) {
    if (data != NULL) {
        HuMemMemoryFreePerm(data);
    }
}

// -----------------------------------------------------------------

void DataCloseTemp(void *data) {
    if (data != NULL) {
        /* ! - should be HuMemMemoryFreeTemp, but is fine
            because Free is heap-independant and does not need
            a source heap */
        HuMemMemoryFreePerm(data);
    }
}

// -----------------------------------------------------------------

typedef struct
{
    u32 tablePtr;
    s32 unk0004; // not used
    s32 unk0008; // not used
    s32 unk000C; // not used
} HuDataInfo;

// Cache the file table of a directory, unless it is cached already.
void DataDirInit(EArchiveType type, s32 dir) {
    s32 dirCount;
    HuArchive *fsHeader;
    HuDataInfo info;

    info.tablePtr = DataRomAddr + DataDirTbl[dir];

    if (DataFileRomAddr != info.tablePtr) {
        if (DataFileRomAddr != DataRomAddr) {
            HuMemMemoryFreePerm(DataFileTbl);
        }

        DataFileRomAddr = info.tablePtr;

        fsHeader = &gArchive;
        dmaRead(DataFileRomAddr, (u8 *)fsHeader, 16);

        DataFileMax = gArchive.count;
        dirCount = DataFileMax * 4;
        DataFileTbl = HuMemMemoryAllocPerm(dirCount);

        dmaRead((info.tablePtr + 4), (u8 *)DataFileTbl, dirCount);
    }
}

// -----------------------------------------------------------------

// STARTING HERE ARE DEPRECATED FUNCTIONS THAT ARE NOT UTILIZED

// -----------------------------------------------------------------

// Open a file for reading its stored bytes through a 1 KB window.
HuFileInfoD *FileCreate(EArchiveType type, s32 index) {
    HuFileInfo info;
    HuFileInfoD *dataInfo; // ! - deprecated

    dataInfo = HuMemMemoryAllocPerm(sizeof(HuFileInfoD));
    if (dataInfo == NULL)
        return NULL;

    DataInfoRead(type, index, &info);

    dataInfo->size = info.size;
    dataInfo->compType = info.compType;
    dataInfo->block = HuMemMemoryAllocPerm(0x400);
    dataInfo->unkC = 1;
    dataInfo->unkE = 0;
    dataInfo->bytes =
        dataInfo->bytesCopy = info.bytes;

    return dataInfo;
}

// -----------------------------------------------------------------

void FileClose(HuFileInfoD *info) {
    HuMemMemoryFreePerm(info->block);
    HuMemMemoryFreePerm(info);
}

// -----------------------------------------------------------------

// Next byte of the file, or -1 at the end.
s32 FileRead(HuFileInfoD *info) {
    if (((info->bytesCopy - info->bytes) + info->unkE) >= info->size) {
        return -1;
    }

    if (info->unkE >= 0x400) {
        info->unkC = 1;
        info->bytesCopy = info->unkE + info->bytesCopy;
        info->unkE = 0;
    }

    if (info->unkC != 0) {
        info->unkC = 0;
        dmaRead(info->bytesCopy, info->block, 0x400);
    }

    return info->block[info->unkE++];
}

// -----------------------------------------------------------------

// Read count items of size bytes. Returns the number of bytes read.
s32 FileReadBuf(s8 *dst, s32 size, s32 count, HuFileInfoD *info) {
    s32 byte;
    s8 *p;

    s32 read = 0;
    s32 total = size * count;
    p = dst;

    while (TRUE) {
        byte = FileRead(info);

        if (byte == -1) {
            break;
        }

        *p = byte;
        ++read;

        if (read >= total) {
            break;
        }

        p++;
    }
    return read;
}

// -----------------------------------------------------------------

// Move the read position: whence 0 from the start, 1 from here, 2 from the end.
// From then on whence is reused to hold the new address.
void FileSeek(HuFileInfoD *info, s32 offset, s32 whence) {
    switch (whence) {
        case 0:
            whence = info->bytes + offset;
            break;
        case 1:
            whence = info->bytesCopy + info->unkE + offset;
            break;
        case 2:
            whence = info->bytes + info->size + offset;
            break;
        default:
            return;
    }
    whence = (whence < info->bytes) ? info->bytes : whence;
    whence = (whence >= (info->bytes + info->size)) ? (info->bytes + info->size - 1) : whence;

    if ((whence < info->bytesCopy) || (whence >= (info->bytesCopy + 0x400))) {
        info->unkC = 1;
        info->unkE = whence & 1;
        info->bytesCopy = whence - info->unkE;
    } else {
        info->unkE = whence - info->bytesCopy;
    }
}

// -----------------------------------------------------------------
