// Model textures and texture animation. (The minigame info table in the middle of the file is
// separate.)
// Four tables:
// - HuTexTbl: 128 textures, loaded from the "BMP1" chunks of a model file and shared by name,
// - HuPalTbl: 128 palettes, from the "PAL1" chunks,
// - HuAnimDataTbl: 32 animation data sets (images plus banks of timed frames),
// - HmfAnimTbl: 128 animation players. A model texture whose slot number has no 0x80 bit shows
//   the current frame of that player instead of its own image.
// Player fields: dataNo is the data set (-1 = free), time and speed are in sixteenths of a frame,
// and flags are 1 = paused, 2 = no looping, 4 = set from a motion, not ticked.
// A frame duration of -1 makes the player loop back to the first frame.

#include "common.h"
#include "mallocblock.h"

typedef struct HmfAnimPlayer {
    /* 0x00 */ s16 dataNo;
    /* 0x02 */ s16 frame;
    /* 0x04 */ s16 bank;
    /* 0x06 */ s16 time;
    /* 0x08 */ char unk8[2];
    /* 0x0A */ u8 flags;
    /* 0x0B */ u8 speed;
} HmfAnimPlayer; // size: 0xC

typedef struct HmfAnimFrame {
    /* 0x00 */ s16 imageNo;
    /* 0x02 */ s16 time;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ char unk7;
} HmfAnimFrame; // size: 0x8

typedef struct HmfAnimBank {
    /* 0x00 */ s16 frameNum;
    /* 0x02 */ s16 totalTime;
    /* 0x04 */ HmfAnimFrame *frames;
} HmfAnimBank; // size: 0x8

typedef struct UnkStruct_800D408C_Tex {
    /* 0x00 */ u16 width;
    /* 0x02 */ u16 height;
    /* 0x04 */ s16 centerX;
    /* 0x06 */ s16 centerY;
    /* 0x08 */ u16 colorNum;
    /* 0x0C */ void *palette;
    /* 0x10 */ void *data;
} UnkStruct_800D408C_Tex; // size: 0x14

typedef struct HmfAnimData {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ u16 colorNum;
    /* 0x06 */ s16 flags;
    /* 0x08 */ s16 refCount;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ UnkStruct_800D408C_Tex *images;
    /* 0x10 */ HmfAnimBank *banks;
    /* 0x14 */ void *palette;
} HmfAnimData; // size: 0x18

extern HmfAnimPlayer *HmfAnimTbl;
extern HmfAnimData *HuAnimDataTbl;

typedef struct {
    /* 0x00 */ char name[0x1C];
    /* 0x1C */ u8 refCount;
    /* 0x1D */ char unk1D;
    /* 0x1E */ s16 colorNum;
    /* 0x20 */ s16 nameHash;
    /* 0x22 */ char unk22[2];
    /* 0x24 */ s32 file;
    /* 0x28 */ u16 *data;
} HmfPalette;

extern HmfPalette *HuPalTbl;

typedef struct {
    /* 0x00 */ char name[0x1C];
    /* 0x1C */ u8 fmt;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ char unk1E;
    /* 0x1F */ u8 unk1F;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 nameHash;
    /* 0x24 */ u16 width;
    /* 0x26 */ u16 height;
    /* 0x28 */ void *data;
    /* 0x2C */ void *file;
    /* 0x30 */ HmfPalette *palette;
} HmfBitmap;

extern HmfBitmap *HuTexTbl;

extern HmfTexEntry HuTexDefault;
extern u8 HmfLoadFlags;
s32 HmfStringHash(char *name);
void HuTexAnimInit(void);
s32 HmfStringGet(char *hmf, char *buf, s16 offset);
void HuAnimDataInit(void);

HmfBitmap *HuTexSearch(s32 file, char *name);

// Allocate the texture and palette tables and set up the animation tables.
void HuTexInit(void) {
    s16 i;

    HuTexTbl = HuMemAlloc(0x1A00);
    HuPalTbl = HuMemAlloc(0x1600);
    for (i = 0; i < 128; i++) {
        HuTexTbl[i].nameHash = 0;
    }
    for (i = 0; i < 128; i++) {
        HuPalTbl[i].nameHash = 0;
    }
    HmfLoadFlags = 0;
    HuTexAnimInit();
}

typedef struct {
    /* 0x00 */ char unk00[0x30];
    /* 0x30 */ u8 *unk30;
    /* 0x34 */ u8 *unk34;
} HmfBmpChunkView;

u8 *HmfChunkFind(s32, void *, void *);
u8 *HmfChunkNext(void *);
void HuTexSetup(u8 *chunk, HmfBmpChunkView *load, HmfBitmap *entry);
void HuTexLoadPal(HmfBmpChunkView *load);
void HuMemDelayedFree(void *data);

// Register every "BMP1" chunk of a model file (after its palettes). A texture with the same name
// and id is shared, and is only converted again if HmfLoadFlags & 2 is set.
void HuTexLoadBmp(HmfBmpChunkView *file) {
    char name[32];
    u8 *chunk;
    s16 id;
    s16 i;
    HmfBitmap *tex;

    HuTexLoadPal(file);
    for (chunk = file->unk34; chunk < file->unk30; chunk = HmfChunkNext(chunk + 4)) {
        chunk = HmfChunkFind(0x424D5031, chunk, file->unk30);
        if (chunk == NULL) {
            break;
        }
        id = HmfStringGet((char *)file, name, (chunk[8] << 8) + chunk[9]);
        for (i = 0; i < 128; i++) {
            if ((u16)HuTexTbl[i].nameHash == id && strcmp(HuTexTbl[i].name, name) == 0) {
                break;
            }
        }
        if (i == 128) {
            for (i = 0; i < 128; i++) {
                if ((u16)HuTexTbl[i].nameHash == 0) {
                    break;
                }
            }
            if (i == 128) {
                osSyncPrintf("TEXTURE OVER!\n");
                return;
            }
            tex = &HuTexTbl[i];
            tex->nameHash = id;
            strcpy(tex->name, name);
            tex->file = file;
            HuTexSetup(chunk, file, tex);
        } else {
            tex = &HuTexTbl[i];
            if (HmfLoadFlags & 2) {
                HuMemDelayedFree(tex->data);
                tex->file = file;
                HuTexSetup(chunk, file, tex);
            }
        }
    }
}

// Free the textures (and their palettes) of a model that no other loaded model refers to.
void HuTexRelease(HmfData *hmf) {
    HmfTexEntry *texEntry;
    HmfData *other;
    s16 i;
    s16 j;
    s16 k;

    if (hmf->unk84 == NULL) {
        return;
    }
    for (i = 0; i < hmf->unk12; i++) {
        texEntry = hmf->unk84[i].unkC;
        if (texEntry->nameHash == 0) {
            continue;
        }
        for (j = 0; j < 128; j++) {
            other = HmfModelData[j].hmf;
            if (other == NULL || (u8)HmfModelData[j].layer != 0 || hmf == other) {
                continue;
            }
            if (other->unk84 == NULL) {
                continue;
            }
            for (k = 0; k < other->unk12; k++) {
                if (other->unk84[k].unkC == texEntry) {
                    break;
                }
            }
            if (k != other->unk12) {
                break;
            }
        }
        if (j == 128) {
            texEntry->nameHash = 0;
            texEntry->file = 0;
            if (texEntry->fmt == 2) {
                HuPalFree((HmfPalette *)texEntry->palette);
            }
            HuMemDelayedFree(texEntry->data);
        }
    }
}

HmfBitmap *HuTexSearch(s32 file, char *name);

// Find the texture with name number nameNum of a file.
HmfBitmap *HuTexSearchByNum(s32 file, s16 nameNum) {
    char name[0x20];

    HmfStringGet((char *)file, name, nameNum);
    return HuTexSearch(file, name);
}

// Find a texture by name.
void HuTexSearchByName(s32 file, char *name) {
    HuTexSearch(file, name);
}

// Return the loaded texture with this name, or NULL.
HmfBitmap *HuTexSearch(s32 file, char *name) {
    u16 id;
    u16 i;

    id = HmfStringHash(name);
    for (i = 0; i < 128; i++) {
        if ((u16)HuTexTbl[i].nameHash != 0 && (u16)HuTexTbl[i].nameHash == id && strcmp(HuTexTbl[i].name, name) == 0) {
            break;
        }
    }
    if (i == 128) {
        return NULL;
    }
    return &HuTexTbl[i];
}

HmfPalette *HuPalSearch(char *file, s16 nameNum);

// Fill a texture entry from a "BMP1" chunk: size, format and pixel data. 24 bit images are
// converted to RGBA16 using only their red byte, so they come out gray. Entry flag 1 marks an image
// too big for the texture memory to load in one go.
void HuTexSetup(u8 *chunk, HmfBmpChunkView *file, HmfBitmap *tex) {
    u8 *out;
    s32 size;
    u16 nibblesPerTexel;
    u16 i;
    u16 c;
    u8 r;

    chunk += 11;
    tex->width = (chunk[2] << 8) + chunk[3];
    tex->height = (chunk[4] << 8) + chunk[5];
    if (chunk[0] == 0x28) {
        tex->fmt = 2;
        tex->palette = HuPalSearch((char *)file, (chunk[6] << 8) + chunk[7]);
        tex->unk20 = (chunk[8] << 8) + chunk[9];
        tex->unk1D = 1;
        if (tex->palette->colorNum <= 16) {
            nibblesPerTexel = 1;
        } else {
            nibblesPerTexel = 2;
        }
        chunk += 4;
    } else {
        switch (chunk[1]) {
            case 8:
                tex->unk1D = 1;
                nibblesPerTexel = 2;
                break;
            case 16:
                tex->unk1D = 2;
                nibblesPerTexel = 4;
                break;
            case 4:
                tex->unk1D = 0;
                nibblesPerTexel = 1;
                break;
            case 32:
                tex->unk1D = 3;
                nibblesPerTexel = 8;
                break;
            default:
                tex->unk1D = 2;
                nibblesPerTexel = 6;
                break;
        }
        switch (chunk[0]) {
            case 0x26:
                tex->fmt = 0;
                break;
            case 0x27:
                tex->fmt = 0;
                break;
            case 0x25:
                tex->fmt = 3;
                break;
            default:
                tex->fmt = 4;
                break;
        }
    }
    size = tex->width * tex->height * nibblesPerTexel / 2;
    tex->unk1F = 0;
    if (nibblesPerTexel != 6) {
        if ((tex->fmt == 2 && size > 0x800) || size > 0x1000) {
            tex->unk1F |= 1;
        }
        tex->data = HuMemAllocTag(size, 15000);
        bcopy(chunk + 10, tex->data, size);
    } else {
        size = size / 3 * 2;
        if (size > 0x1000) {
            tex->unk1F |= 1;
        }
        out = tex->data = HuMemAllocTag(size, 15000);
        chunk += 10;
        for (i = 0; i < size; i += 2) {
            r = chunk[0] & 0xF8;
            c = (r << 8) + (r << 3) + (r >> 2) + 1;
            chunk++;
            chunk++;
            chunk++;
            *out++ = c >> 8;
            *out++ = c;
        }
    }
}

u8 *HmfChunkFind(s32, void *, void *);
u8 *HmfChunkNext(void *);
void HuPalSetup(u8 *chunk, s32 file, HmfPalette *palEntry);
void HuMemDelayedFree(void *data);

// Register every "PAL1" chunk of a model file, counting how often each palette is used.
void HuTexLoadPal(HmfBmpChunkView *file) {
    char name[32];
    u8 *chunk;
    s16 id;
    s16 i;
    HmfPalette *pal;

    for (chunk = file->unk34; chunk < file->unk30; chunk = HmfChunkNext(chunk + 4)) {
        chunk = HmfChunkFind(0x50414C31, chunk, file->unk30);
        if (chunk == NULL) {
            break;
        }
        id = HmfStringGet((char *)file, name, (chunk[8] << 8) + chunk[9]);
        for (i = 0; i < 128; i++) {
            if (HuPalTbl[i].nameHash == id && strcmp(HuPalTbl[i].name, name) == 0) {
                break;
            }
        }
        if (i == 128) {
            for (i = 0; i < 128; i++) {
                if (HuPalTbl[i].nameHash == 0) {
                    break;
                }
            }
            if (i == 128) {
                return;
            }
            pal = &HuPalTbl[i];
            pal->nameHash = id;
            strcpy(pal->name, name);
            pal->file = (s32)file;
            pal->refCount = 1;
            HuPalSetup(chunk, (s32)file, pal);
        } else {
            pal = &HuPalTbl[i];
            if (HmfLoadFlags & 2) {
                HuMemDelayedFree(pal->data);
                pal->file = (s32)file;
                HuPalSetup(chunk, (s32)file, pal);
            }
            pal->refCount++;
        }
    }
}

// Return the palette with name number nameNum of a file, or NULL.
HmfPalette *HuPalSearch(char *file, s16 nameNum) {
    char name[0x20];
    u16 id;
    u16 i;

    id = HmfStringGet(file, name, nameNum);
    for (i = 0; i < 128; i++) {
        if ((u16)HuPalTbl[i].nameHash != 0 && (u16)HuPalTbl[i].nameHash == id && strcmp(HuPalTbl[i].name, name) == 0) {
            break;
        }
    }
    if (i == 128) {
        return NULL;
    }
    return &HuPalTbl[i];
}

void HuPalFree(HmfPalette *);

// Free all palettes that belong to a file.
void HuPalFreeFile(s32 file) {
    s16 i;

    for (i = 0; i < 128; i++) {
        if (HuPalTbl[i].nameHash != 0 && HuPalTbl[i].file == file) {
            HuPalFree(&HuPalTbl[i]);
        }
    }
}

// Free one palette entry.
void HuPalFree(HmfPalette *pal) {
    pal->nameHash = 0;
    pal->file = 0;
    HuMemDelayedFree(pal->data);
}

// Convert a "PAL1" chunk of 32 bit colors to an RGBA16 palette. Alpha below 0x80 becomes
// transparent.
void HuPalSetup(u8 *chunk, s32 file, HmfPalette *palEntry) {
    s16 count;
    u16 *pal;
    s16 i;

    chunk += 0xA;
    count = (chunk[0] << 8) + chunk[1];
    palEntry->data = HuMemAllocTag(count * 2, 0x3A98);
    palEntry->colorNum = count;
    chunk += 2;
    pal = palEntry->data;
    for (i = 0; i < count; i++) {
        pal[i] = ((chunk[i * 4] & 0xF8) << 8) + ((chunk[i * 4 + 1] & 0xF8) << 3) + ((chunk[i * 4 + 2] & 0xF8) >> 2) + (chunk[i * 4 + 3] >= 0x80 ? 1 : 0);
    }
}

// Make every model that uses the given texture use the default entry HuTexDefault instead.
void HuTexReplaceDefault(HmfTexEntry *tex) {
    HmfData *hmf;
    s16 i;
    s16 j;

    for (i = 0; i < 128; i++) {
        if (HmfModelData[i].hmf != NULL) {
            hmf = HmfModelData[i].hmf;
            for (j = 0; j < hmf->unk12; j++) {
                if (hmf->unk84[j].unkC == tex) {
                    hmf->unk84[j].unkC = &HuTexDefault;
                }
            }
        }
    }
}

// Allocate and clear the animation players and the animation data table.
void HuTexAnimInit(void) {
    s16 i;

    HmfAnimTbl = HuMemAlloc(0x600);
    for (i = 0; i < 0x80; i++) {
        HmfAnimTbl[i].dataNo = -1;
    }
    HuAnimDataInit();
}

s16 HuAnimDataRead(void *);

// Create an animation player from the animation data and attach it to the named texture of one
// model, or of every model if hmf is -1. Returns the player number, or -1.
s32 HmfAnimCreate(HmfData *hmf, void *data, s32 bankArg, char *name) {
    s16 bank = bankArg;

    s16 id;
    s16 i;
    s16 j;
    s16 k;
    HmfBitmap *tex;

    id = HmfStringHash(name);
    for (i = 0; i < 128; i++) {
        if ((u16)HuTexTbl[i].nameHash == id && strcmp(HuTexTbl[i].name, name) == 0) {
            break;
        }
    }
    if (i == 128) {
        osSyncPrintf("Can't Find TextureName! EntryAnimMAn\n");
        return -1;
    }
    for (j = 0; j < 128; j++) {
        if (HmfAnimTbl[j].dataNo == -1) {
            break;
        }
    }
    if (j == 128) {
        return -1;
    }
    HmfAnimTbl[j].dataNo = HuAnimDataRead(data);
    HmfAnimTbl[j].bank = bank;
    HmfAnimTbl[j].frame = 0;
    HmfAnimTbl[j].time = 0;
    HmfAnimTbl[j].speed = 0x10;
    HmfAnimTbl[j].flags = 0;
    tex = &HuTexTbl[i];
    if (hmf != (HmfData *)-1) {
        for (i = 0; i < hmf->unk12; i++) {
            if ((void *)hmf->unk84[i].unkC == tex) {
                hmf->unk84[i].unk9 = j;
            }
        }
    } else {
        for (k = 0; k < 128; k++) {
            if (HmfModelData[k].hmf != NULL && (u8)HmfModelData[k].layer == 0) {
                hmf = HmfModelData[k].hmf;
                for (i = 0; i < hmf->unk12; i++) {
                    if ((void *)hmf->unk84[i].unkC == tex) {
                        hmf->unk84[i].unk9 = j;
                    }
                }
            }
        }
    }
    return j;
}

s16 HmfAnimAlloc(void);

// Like HmfAnimCreate, but the new player shares the animation data of the existing player
// srcPlayer.
s16 HmfAnimLink(HmfData *hmf, u16 srcPlayer, s16 bank, char *name) {
    s16 i;
    s16 j;
    s16 id;
    s16 idx;
    HmfBitmap *entry;
    HmfAnimPlayer *p;

    id = HmfStringHash(name);
    for (i = 0; i < 128; i++) {
        if ((u16)HuTexTbl[i].nameHash == id && strcmp(HuTexTbl[i].name, name) == 0) {
            break;
        }
    }
    if (i == 128) {
        osSyncPrintf("Can't Find TextureName! LinkAnimMAn\n");
        return -1;
    }
    idx = HmfAnimAlloc();
    if (idx == -1) {
        return -1;
    }
    p = &HmfAnimTbl[idx];
    p->dataNo = HmfAnimTbl[srcPlayer].dataNo;
    p->bank = bank;
    p->flags = 0;
    p->time = 0;
    p->frame = 0;
    p->speed = 16;
    HuAnimDataTbl[p->dataNo].refCount++;
    entry = &HuTexTbl[i];
    if (hmf != (HmfData *)-1) {
        for (i = 0; i < hmf->unk12; i++) {
            if (hmf->unk84[i].unkC == (HmfTexEntry *)entry) {
                hmf->unk84[i].unk9 = idx;
            }
        }
    } else {
        for (j = 0; j < 128; j++) {
            if (HmfModelData[j].hmf != NULL && (u8)HmfModelData[j].layer == 0) {
                hmf = HmfModelData[j].hmf;
                for (i = 0; i < hmf->unk12; i++) {
                    if (hmf->unk84[i].unkC == (HmfTexEntry *)entry) {
                        hmf->unk84[i].unk9 = idx;
                    }
                }
            }
        }
    }
    return idx;
}

typedef struct MinigameInfo {
    /* 0x00 */ s32 overlay;
    /* 0x04 */ u8 type;
    /* 0x06 */ u16 flags; // the low 11 bits are the name's message id
    /* 0x08 */ s16 messages[6];
} MinigameInfo; // sizeof 0x14

// Other files also refer to the fields at 0x04 (D_800A6D44_main) and 0x06 (minigameInfoTblFlags).
const MinigameInfo minigameInfoTbl[] = {
    { 1, 2, 0x0048, { 0x3200, 0x3201, 0x3202, -1, -1, 0x3203 } },
    { 2, 2, 0x804A, { 0x3204, 0x3205, 0x3206, -1, -1, 0x3207 } },
    { 3, 2, 0x804C, { 0x3208, 0x3209, 0x320A, -1, -1, 0x320B } },
    { 4, 2, 0x804E, { 0x320C, 0x320D, 0x320E, -1, -1, 0x320F } },
    { 5, 2, 0x8050, { 0x3210, 0x3211, 0x3212, -1, -1, 0x3213 } },
    { 6, 2, 0x8052, { 0x3214, 0x3215, 0x3216, -1, -1, 0x3217 } },
    { 7, 2, 0x0054, { 0x3218, 0x3219, 0x321A, 0x321B, 0x321C, 0x321D } },
    { 8, 2, 0x0056, { 0x321E, 0x321F, 0x3220, 0x3221, 0x3222, 0x3223 } },
    { 9, 2, 0x8058, { 0x3224, 0x3225, -1, -1, -1, 0x3226 } },
    { 0xA, 2, 0x805A, { 0x3227, 0x3228, 0x3229, -1, -1, 0x322A } },
    { 0xB, 1, 0x805C, { 0x3300, 0x3301, -1, -1, -1, 0x3302 } },
    { 0xC, 1, 0x805E, { 0x3303, 0x3304, -1, -1, -1, 0x3305 } },
    { 0xD, 1, 0x0060, { 0x3306, 0x3307, -1, -1, -1, 0x3308 } },
    { 0xE, 1, 0x0062, { 0x3309, 0x330A, 0x330B, -1, -1, 0x330C } },
    { 0xF, 1, 0x0064, { 0x330D, 0x330E, -1, -1, -1, 0x330F } },
    { 0x10, 1, 0x8066, { 0x3310, 0x3311, -1, -1, -1, 0x3312 } },
    { 0x11, 1, 0x8068, { 0x3313, 0x3314, -1, -1, -1, 0x3315 } },
    { 0x12, 1, 0x006A, { 0x3316, 0x3317, -1, -1, -1, 0x3318 } },
    { 0x13, 1, 0x806C, { 0x3319, 0x331A, 0x331B, -1, -1, 0x331C } },
    { 0x14, 1, 0x006E, { 0x331D, 0x331E, -1, -1, -1, 0x331F } },
    { 0x15, 0, 0x8070, { 0x3400, 0x3401, -1, -1, -1, 0x3402 } },
    { 0x16, 0, 0x0072, { 0x3403, 0x3404, 0x3405, -1, -1, 0x3406 } },
    { 0x17, 0, 0x0074, { 0x3407, 0x3408, -1, -1, -1, 0x3409 } },
    { 0x18, 0, 0x0076, { 0x340A, 0x340B, -1, -1, -1, 0x340C } },
    { 0x19, 0, 0x8078, { 0x340D, 0x340E, -1, -1, -1, 0x340F } },
    { 0x1A, 3, 0x007A, { 0x3410, 0x3411, -1, -1, -1, 0x3412 } },
    { 0x1B, 0, 0x007C, { 0x3413, 0x3414, -1, -1, -1, 0x3415 } },
    { 0x1C, 0, 0x807E, { 0x3416, 0x3417, -1, -1, -1, 0x3418 } },
    { 0x1D, 0, 0x8080, { 0x3419, 0x341A, -1, -1, -1, 0x341B } },
    { 0x1E, 0, 0xD882, { 0x341C, 0x341D, -1, -1, -1, 0x341E } },
    { 0x1F, 0, 0x0088, { 0x341F, 0x3420, -1, -1, -1, 0x3421 } },
    { 0x20, 0, 0x008A, { 0x3422, 0x3423, -1, -1, -1, 0x3424 } },
    { 0x21, 0, 0x808C, { 0x3425, 0x3426, -1, -1, -1, 0x3427 } },
    { 0x22, 0, 0x808E, { 0x3428, 0x3429, -1, -1, -1, 0x342A } },
    { 0x23, 0, 0x0090, { 0x342B, 0x342C, -1, -1, -1, 0x342D } },
    { 0x24, 0, 0x0092, { 0x342E, 0x342F, -1, -1, -1, 0x3430 } },
    { 0x25, 0, 0x0094, { 0x3431, 0x3432, -1, -1, -1, 0x3433 } },
    { 0x26, 0, 0x8096, { 0x3434, 0x3435, -1, -1, -1, 0x3436 } },
    { 0x27, 0, 0x0098, { 0x3437, 0x3438, -1, -1, -1, 0x3439 } },
    { 0x28, 0, 0x809A, { 0x343A, 0x343B, -1, -1, -1, 0x343C } },
    { 0x29, 3, 0x009C, { 0x3500, 0x3501, -1, -1, -1, 0x3502 } },
    { 0x2A, 3, 0x809E, { 0x3503, 0x3504, -1, -1, -1, 0x3505 } },
    { 0x2B, 3, 0x80A0, { 0x3506, 0x3507, -1, -1, -1, 0x3508 } },
    { 0x2C, 0, 0x00A2, { 0x3509, 0x350A, -1, -1, -1, 0x350B } },
    { 0x2D, 3, 0x80A4, { 0x350C, 0x350D, -1, -1, -1, 0x350E } },
    { 0x2E, 3, 0x80A6, { 0x350F, 0x3510, -1, -1, -1, 0x3511 } },
    { 0x2F, 3, 0x00A8, { 0x3512, 0x3513, -1, -1, -1, 0x3514 } },
    { 0x30, 3, 0x00AA, { 0x3515, 0x3516, -1, -1, -1, 0x3517 } },
    { 0x31, 4, 0x80AC, { 0x3600, 0x3602, -1, -1, -1, 0x3603 } },
    { 0x32, 4, 0x80AE, { 0x3605, 0x3607, -1, -1, -1, 0x3608 } },
    { 0x33, 4, 0x80B0, { 0x360A, 0x360C, -1, -1, -1, 0x360D } },
    { 0x34, 4, 0x00B2, { 0x360F, 0x3611, -1, -1, -1, 0x3612 } },
    { 0x35, 4, 0x80B4, { 0x3614, 0x3616, -1, -1, -1, 0x3617 } },
    { 0x36, 4, 0x00B6, { 0x3619, 0x361B, -1, -1, -1, 0x361C } },
    { 0x37, 4, 0x80B8, { 0x361E, 0x3620, -1, -1, -1, 0x3621 } },
    { 0x38, 4, 0xD8BA, { 0x3623, 0x3625, -1, -1, -1, 0x3626 } },
    { 0x39, 4, 0x80C0, { 0x3628, 0x362A, -1, -1, -1, 0x362B } },
    { 0x3A, 4, 0x00C2, { 0x362D, 0x362F, -1, -1, -1, 0x3630 } },
    { 0x3B, 5, 0x00C4, { 0x3700, 0x3701, -1, -1, -1, 0x3702 } },
    { 0x3C, 5, 0x00C6, { 0x3703, 0x3704, -1, -1, -1, 0x3705 } },
    { 0x3D, 5, 0x00C8, { 0x3706, 0x3707, -1, -1, -1, 0x3708 } },
    { 0x3E, 5, 0x00CA, { 0x3709, 0x370A, -1, -1, -1, 0x370B } },
    { 0x3F, 5, 0x00CC, { 0x370C, 0x370D, -1, -1, -1, 0x370E } },
    { 0x40, 5, 0x00CE, { 0x370F, 0x3710, -1, -1, -1, 0x3711 } },
    { 0x70, 5, 0x00D0, { 0x3200, 0x3201, -1, -1, -1, 0x3203 } },
    { 0x41, 8, 0x00D2, { 0x3800, 0x3801, -1, -1, -1, 0x3802 } },
    { 0x42, 6, 0x00D4, { 0x3200, 0x3201, -1, -1, -1, 0x3203 } },
    { 0x43, 6, 0x00D6, { 0x3200, 0x3201, -1, -1, -1, 0x3203 } },
    { 0x44, 6, 0x00D8, { 0x3200, 0x3201, -1, -1, -1, 0x3203 } },
    { 0x45, 6, 0x00DA, { 0x3200, 0x3201, -1, -1, -1, 0x3203 } },
    { 0x46, 7, 0x58DC, { 0x3807, 0x3808, -1, -1, -1, 0x3809 } },
    { 0x1F, 7, 0x00E2, { 0x380E, 0x380F, -1, -1, -1, 0x3810 } },
    { -1, 0, 0x0000, { -1, -1, -1, -1, -1, -1 } },
};

// Zero padding up to the 16-byte boundary where the next file's constants start.
const s32 D_800A72F4_main[3] = { 0, 0, 0 };

// Allocate the animation data table and mark all 32 sets free.
void HuAnimDataInit(void) {
    s16 i;

    HuAnimDataTbl = HuMemAlloc(0x300);
    for (i = 0; i < 0x20; i++) {
        HuAnimDataTbl[i].images = NULL;
    }
}

// Unpack an animation file (palette, images and frame banks) into a free data set. A file without
// banks gets one bank that shows each image for one frame. Returns the set number, or -1 if all are
// used.
s16 HuAnimDataRead(void *fileData) {
    u8 *data = fileData;
    HmfAnimData *anim;
    UnkStruct_800D408C_Tex *tex;
    HmfAnimFrame *frame;
    u8 *p;
    u8 *src;
    u8 *img;
    s16 id;
    s16 i;
    s16 j;
    s16 count;
    s16 w;
    s16 h;
    s16 n;
    s16 total;
    s16 dur;
    s16 v;
    s16 bpp;
    s32 npal;

    for (id = 0; id < 32; id++) {
        if (HuAnimDataTbl[id].images == NULL) {
            break;
        }
    }
    if (id == 32) {
        return -1;
    }
    anim = &HuAnimDataTbl[id];
    anim->flags = (data[0x18] << 8) + data[0x19];
    bpp = anim->flags & 0xFF;
    anim->colorNum = npal = data[0x1A];
    p = data + (data[0xD] << 16) + (data[0xE] << 8) + data[0xF];
    if (bpp < 9) {
        if (npal >= 2 && !(anim->flags & 0x8000)) {
            npal *= 2;
            anim->palette = HuMemAllocTag(npal, id + 20000);
            bcopy(p, anim->palette, npal);
        } else {
            anim->colorNum = 0;
            anim->palette = NULL;
        }
    } else {
        anim->colorNum = 0;
        anim->palette = NULL;
    }
    anim->unk00 = count = (data[0x10] << 8) + data[0x11];
    anim->images = HuMemAllocTag(count * sizeof(UnkStruct_800D408C_Tex), id + 20000);
    p = data + (data[1] << 16) + (data[2] << 8) + data[3];
    for (i = 0; i < count; i++, p += 12) {
        tex = &anim->images[i];
        img = data + (p[1] << 16) + (p[2] << 8) + p[3];
        w = tex->width = (p[4] << 8) + p[5];
        h = tex->height = (p[6] << 8) + p[7];
        tex->centerX = (p[8] << 8) + p[9];
        tex->centerY = (p[10] << 8) + p[11];
        tex->data = HuMemAllocTag(w * h * bpp / 8, id + 20000);
        bcopy(img, tex->data, w * h * bpp / 8);
        tex->palette = anim->palette;
        tex->colorNum = anim->colorNum;
    }
    anim->unk02 = n = (data[0x12] << 8) + data[0x13];
    if (n != 0) {
        anim->banks = HuMemAllocTag(n * sizeof(HmfAnimBank), id + 20000);
        p = data + (data[5] << 16) + (data[6] << 8) + data[7];
        for (i = 0; i < n; i++) {
            src = data + (p[i * 4 + 1] << 16) + (p[i * 4 + 2] << 8) + p[i * 4 + 3];
            anim->banks[i].frameNum = v = (src[0] << 8) + src[1];
            anim->banks[i].frames = HuMemAllocTag(v * sizeof(HmfAnimFrame), id + 20000);
            src += 2;
            total = 0;
            for (j = 0; j < v; j++, src += 7) {
                frame = &anim->banks[i].frames[j];
                frame->imageNo = (src[0] << 8) + src[1];
                frame->time = dur = (src[2] << 8) + src[3];
                if (dur > 0) {
                    total += dur;
                }
                frame->unk4 = src[4];
                frame->unk5 = src[5];
                frame->unk6 = src[6];
            }
            anim->banks[i].totalTime = total;
        }
    } else {
        anim->unk02 = 1;
        anim->banks = HuMemAllocTag(sizeof(HmfAnimBank), id + 20000);
        anim->banks->frameNum = v = count;
        anim->banks->frames = HuMemAllocTag(v * sizeof(HmfAnimFrame), id + 20000);
        for (j = 0; j < v; j++) {
            frame = &anim->banks->frames[j];
            frame->imageNo = j;
            frame->time = 1;
            frame->unk5 = 0;
            frame->unk4 = 0;
            frame->unk6 = 0;
        }
        anim->banks->totalTime = v;
    }
    HuAnimDataTbl[id].refCount = 1;
    return id;
}


// Clear the player flags in clearBits, then set those in setBits.
void HmfAnimFlagSet(s16 player, s32 clearBits, s32 setBits) {
    HmfAnimPlayer *p = &HmfAnimTbl[player];

    p->flags = setBits | (p->flags & ~clearBits);
}

// Switch the player to another frame bank, from its first frame.
void HmfAnimBankSet(s32 player, u8 bank) {
    HmfAnimPlayer *p = &HmfAnimTbl[(s16)player];

    p->bank = bank;
    p->frame = 0;
    p->time = 0;
}

// Jump to a frame of the current bank and reset the speed to normal.
void HmfAnimFrameSet(s32 player, u8 frame) {
    HmfAnimPlayer *p = &HmfAnimTbl[(s16)player];
    HmfAnimBank *e;

    p->frame = frame;
    e = &HuAnimDataTbl[p->dataNo].banks[p->bank];
    if (e->frameNum <= frame) {
        p->frame = frame % e->frameNum;
    }
    p->time = 0;
    p->speed = 16;
}

// Return the number of frames in the player's current bank.
u8 HmfAnimFrameCountGet(s16 player) {
    HmfAnimPlayer *p = &HmfAnimTbl[player];
    HmfAnimBank *e = &HuAnimDataTbl[p->dataNo].banks[p->bank];

    return e->frameNum;
}

// Advance every running player by a number of ticks, stopping or looping at the end of its bank.
void HmfAnimExec(u16 ticks) {
    s16 i;
    s16 j;
    HmfAnimPlayer *p;
    HmfAnimPlayer *q;
    HmfAnimBank *e;

    for (i = 0; i < 0x80; i++) {
        if (HmfAnimTbl[i].dataNo == -1 || (HmfAnimTbl[i].flags & 4)) {
            continue;
        }
        p = &HmfAnimTbl[i];
        if (p->flags & 1) {
            continue;
        }
        e = &HuAnimDataTbl[p->dataNo].banks[p->bank];
        for (j = 0; j < ticks; j++) {
            p->time += p->speed;
            while (p->time >= e->frames[p->frame].time * 16) {
                p->time -= e->frames[p->frame].time * 16;
                p->frame++;
                if (e->frameNum <= p->frame) {
                    if ((p->flags & 2) || e->frames[p->frame - 1].time != -1) {
                        p->frame--;
                    } else {
                        p->frame = 0;
                        p->time = 0;
                    }
                }
            }
        }
    }
}

// Set a player's speed (1.0 is normal).
void HmfAnimSpeedSet(s16 player, f32 speed) {
    HmfAnimTbl[player].speed = speed * 16.0f;
}

// Free a player and release its animation data.
void HmfAnimKill(s16 player) {
    HmfAnimPlayer *p = &HmfAnimTbl[player];

    if (p->dataNo != -1) {
        HuAnimDataRelease(p->dataNo);
        p->dataNo = -1;
    }
}

// Drop one reference to a data set and free it when none are left.
void HuAnimDataRelease(s16 set) {
    if (HuAnimDataTbl[set].images != NULL) {
        HuAnimDataTbl[set].refCount--;
        if (HuAnimDataTbl[set].refCount == 0) {
            HuMemDelayedFreeAllWithTag(set + 20000);
            HuAnimDataTbl[set].images = NULL;
        }
    }
}

// Same as HmfAnimKill.
void HmfAnimKill2(s16 player) {
    HmfAnimKill(player);
}

void HuMemDelayedFreeAllWithTag(s16 tag);

// Free all animation data and mark all players free.
void HmfAnimKillAll(void) {
    s16 i;

    for (i = 0; i < 32; i++) {
        if (HuAnimDataTbl[i].images != NULL) {
            HuAnimDataTbl[i].images = NULL;
            HuMemDelayedFreeAllWithTag(i + 20000);
        }
    }
    for (i = 0; i < 128; i++) {
        HmfAnimTbl[i].dataNo = -1;
    }
}

void HuMemDelayedFreeAllWithTag(s16 tag);

// Forget all textures and palettes and free their memory.
void HuTexKillAll(void) {
    s16 i;

    for (i = 0; i < 128; i++) {
        HuTexTbl[i].nameHash = 0;
    }
    for (i = 0; i < 128; i++) {
        HuPalTbl[i].nameHash = 0;
    }
    HuMemDelayedFreeAllWithTag(15000);
}

// Write the width and height of the named texture to out[0] and out[1]; unchanged if not found.
void HuTexSizeGet(char *name, u16 *out) {
    u16 id = HmfStringHash(name);
    u16 i;
    HmfBitmap *entry;

    for (i = 0; i < 128; i++) {
        if ((u16)HuTexTbl[i].nameHash == id && strcmp(HuTexTbl[i].name, name) == 0) {
            break;
        }
    }
    if (i != 128) {
        entry = HuTexTbl;
        out[0] = entry[i].width;
        out[1] = entry[i].height;
    }
}

extern Gfx *gMainGfxPos;

typedef struct HmfTexAnimRefView {
    /* 0x00 */ char unk00[0x28];
    /* 0x28 */ void *unk28;
    /* 0x2C */ char unk2C[4];
    /* 0x30 */ struct HmfTexAnimRefView *unk30;
} HmfTexAnimRefView;

typedef struct HmfTexAnimSlotView {
    /* 0x00 */ char unk0[3];
    /* 0x03 */ s8 unk3;
    /* 0x04 */ s8 unk4;
    /* 0x05 */ char unk5[4];
    /* 0x09 */ u8 unk9;
    /* 0x0A */ char unkA[2];
    /* 0x0C */ HmfTexAnimRefView *unkC;
} HmfTexAnimSlotView; // size: 0x10

typedef struct HmfTexAnimModelView {
    /* 0x00 */ char unk00[0x12];
    /* 0x12 */ s16 unk12;
    /* 0x14 */ char unk14[0x70];
    /* 0x84 */ HmfTexAnimSlotView *unk84;
} HmfTexAnimModelView;

// Before drawing a model: point each texture segment (and its palette segment) at the current
// animation frame, or at the model's own texture if it has no active player.
void HmfAnimSetSegments(HmfTexAnimModelView *hmf) {
    HmfAnimPlayer *p;
    HmfAnimData *anim;
    HmfTexAnimRefView *tex;
    s16 i;
    s32 set;
    s32 frame;
    HmfAnimBank *e;
    s32 no;

    for (i = 0; i < hmf->unk12; i++) {
        if (hmf->unk84[i].unk3 == -1) {
            continue;
        }
        no = hmf->unk84[i].unk9;
        if (!(no & 0x80)) {
            if (HmfAnimTbl[no].dataNo != -1) {
                p = &HmfAnimTbl[no];
                set = HmfAnimTbl[no].dataNo;
                e = &HuAnimDataTbl[set].banks[p->bank];
                frame = e->frames[p->frame].imageNo;
                anim = &HuAnimDataTbl[set];
                set = frame;
                if (set != -1) {
                    gSPSegment(gMainGfxPos++, hmf->unk84[i].unk3, osVirtualToPhysical(anim->images[set].data));
                    if (HuAnimDataTbl[p->dataNo].palette != 0) {
                        gSPSegment(gMainGfxPos++, hmf->unk84[i].unk4, osVirtualToPhysical(anim->images[set].palette));
                    }
                    continue;
                }
            }
        }
        tex = hmf->unk84[i].unkC;
        gSPSegment(gMainGfxPos++, hmf->unk84[i].unk3, osVirtualToPhysical(tex->unk28));
        if (tex->unk30 != 0) {
            gSPSegment(gMainGfxPos++, hmf->unk84[i].unk4, osVirtualToPhysical(tex->unk30->unk28));
            // Does nothing, but the original's register choice needs these two extra reads
            if (hmf->unk84[i].unk3 && hmf->unk84[i].unk4) {}
        }
    }
}

typedef struct HmfTexAnimToggleSlotView {
    /* 0x00 */ char unk0[3];
    /* 0x03 */ s8 unk3;
    /* 0x04 */ char unk4[5];
    /* 0x09 */ u8 unk9;
    /* 0x0A */ char unkA[6];
} HmfTexAnimToggleSlotView; // size: 0x10

typedef struct HmfTexAnimToggleModelView {
    /* 0x00 */ char unk00[0x12];
    /* 0x12 */ s16 unk12;
    /* 0x14 */ char unk14[0x70];
    /* 0x84 */ HmfTexAnimToggleSlotView *unk84;
} HmfTexAnimToggleModelView;

// Show the model's own textures instead of its animations.
void HmfAnimHide(HmfTexAnimToggleModelView *hmf) {
    s16 i;

    for (i = 0; i < hmf->unk12; i++) {
        if (hmf->unk84[i].unk3 != -1) {
            hmf->unk84[i].unk9 |= 0x80;
        }
    }
}

// Turn the model's texture animations back on.
void HmfAnimShow(HmfTexAnimToggleModelView *hmf) {
    s16 i;

    for (i = 0; i < hmf->unk12; i++) {
        if (hmf->unk84[i].unk3 != -1) {
            hmf->unk84[i].unk9 &= 0x7F;
        }
    }
}

typedef struct HmfTexSwapRef {
    /* 0x00 */ char unk0[9];
    /* 0x09 */ u8 unk9;
    /* 0x0A */ char unkA[2];
    /* 0x0C */ HmfBitmap *unkC;
} HmfTexSwapRef; // size: 0x10

typedef struct UnkMtnHmf {
    /* 0x00 */ char unk00[0xE];
    /* 0x0E */ u16 unk0E;
    /* 0x10 */ char unk10[2];
    /* 0x12 */ s16 unk12;
    /* 0x14 */ char unk14[0x16];
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ char unk2C[4];
    /* 0x30 */ u8 *unk30;
    /* 0x34 */ u8 *unk34;
    /* 0x38 */ char unk38[0x4C];
    /* 0x84 */ HmfTexSwapRef *unk84;
    /* 0x88 */ char unk88[0x40];
    /* 0xC8 */ u8 *unkC8;
} UnkMtnHmf;

s16 HuAnimDataFromTrack(s32 file, u8 *track);

// Create a player for each "VX" (texture swap) track in the file's "MTN1" chunks and attach it to
// the texture it replaces. Returns 0 if there are none.
s32 HmfMotionTexSetup(UnkMtnHmf *hmf) {
    u8 players[32];
    u8 *chunk;
    u8 *p;
    u8 *track;
    s16 count;
    s16 i;
    s16 trackCount;
    s16 player;
    s16 id;
    s16 k;
    HmfTexSwapRef *ref;
    HmfBitmap *tex;

    count = 0;
    chunk = hmf->unk34;
    while (1) {
        chunk = HmfChunkFind(0x4D544E31, chunk, hmf->unk30);
        if (chunk == NULL) {
            break;
        }
        p = chunk + 13;
        trackCount = chunk[10];
        for (i = 0; i < trackCount; i++) {
            track = p;
            p += (p[0] << 8) + p[1] + 2;
            if (track[2] == 'V' && track[3] == 'X') {
                track += 4;
                player = HmfAnimAlloc();
                if (player == -1) {
                    break;
                }
                players[count] = player;
                HmfAnimTbl[player].dataNo = HuAnimDataFromTrack((s32)hmf, track);
                HmfAnimTbl[player].bank = 0;
                HmfAnimTbl[player].frame = 0;
                HmfAnimTbl[player].time = 0;
                HmfAnimTbl[player].speed = 0x10;
                HmfAnimTbl[player].flags = 4;
                HuAnimDataTbl[HmfAnimTbl[player].dataNo].refCount = 1;
                ref = &hmf->unk84[(track[2] << 8) + track[3]];
                id = ref->unkC->nameHash;
                for (k = 0; k < 128; k++) {
                    if ((u16)HuTexTbl[k].nameHash == id && strcmp(HuTexTbl[k].name, ref->unkC->name) == 0) {
                        break;
                    }
                }
                tex = &HuTexTbl[k];
                for (k = 0; k < hmf->unk12; k++) {
                    if (hmf->unk84[k].unkC == tex) {
                        hmf->unk84[k].unk9 = player;
                    }
                }
                count++;
            }
        }
        chunk = HmfChunkNext(chunk + 4);
    }
    if (count == 0) {
        hmf->unkC8 = NULL;
        return 0;
    }
    hmf->unkC8 = HuMemAllocTag(count, hmf->unk0E + 1);
    for (k = 0; k < count; k++) {
        hmf->unkC8[k] = players[k];
    }
    hmf->unk2A = count;
    return 1;
}

s16 HuAnimDataAlloc(void);

// Build a data set from a motion's list of textures and durations, ending with a loop-back frame.
s16 HuAnimDataFromTrack(s32 file, u8 *track) {
    HmfAnimData *anim;
    HmfAnimFrame *f = NULL;
    UnkStruct_800D408C_Tex *t;
    HmfBitmap *tex;
    u8 *p;
    s16 id;
    s16 count;
    s16 tag;
    s16 i;
    s16 total;

    id = HuAnimDataAlloc();
    if (id == -1) {
        return -1;
    }
    anim = &HuAnimDataTbl[id];
    anim->unk00 = count = (track[4] << 8) + track[5];
    anim->images = HuMemAllocTag(count * sizeof(UnkStruct_800D408C_Tex), tag = id + 20000);
    p = track + 6;
    anim->flags = (track[0x18] << 8) + track[0x19];
    anim->unk02 = 1;
    anim->banks = HuMemAllocTag(sizeof(HmfAnimBank), tag);
    anim->banks->frameNum = count + 1;
    anim->banks->frames = HuMemAllocTag((count + 1) * sizeof(HmfAnimFrame), tag);
    total = 0;
    for (i = 0; i < count; i++, p += 4) {
        t = &anim->images[i];
        f = &anim->banks->frames[i];
        tex = HuTexSearchByNum(file, (p[0] << 8) + p[1]);
        t->width = tex->width;
        t->height = tex->height;
        t->centerY = 0;
        t->centerX = 0;
        t->data = tex->data;
        f->imageNo = i;
        f->time = (p[2] << 8) + p[3];
        if (f->time == 0) {
            f->time = 1;
        }
        if (f->time > 0) {
            total += f->time;
        }
        f->unk4 = f->unk5 = f->unk6 = 0;
        if (tex->fmt == 2) {
            t->colorNum = tex->palette->colorNum;
            t->palette = tex->palette->data;
        }
    }
    f++;
    f->imageNo = 0;
    f->time = -1;
    anim->banks->totalTime = total;
    anim->colorNum = anim->images->colorNum;
    anim->palette = anim->images->palette;
    return id;
}

// Return a free player number, or -1.
s16 HmfAnimAlloc(void) {
    s16 i;

    for (i = 0; i < 0x80; i++) {
        if (HmfAnimTbl[i].dataNo == -1) {
            return i;
        }
    }
    return -1;
}

// Return a free animation data set number, or -1.
s16 HuAnimDataAlloc(void) {
    s16 i;

    for (i = 0; i < 0x20; i++) {
        if (HuAnimDataTbl[i].images == NULL) {
            return i;
        }
    }
    return -1;
}

// Restart the player's bank and step it forward by count frames.
void HmfAnimTimeSet(s16 player, s16 count) {
    HmfAnimPlayer *p;
    HmfAnimBank *e;
    s16 j;

    if (HmfAnimTbl[player].dataNo == -1) {
        return;
    }
    p = &HmfAnimTbl[player];
    e = &HuAnimDataTbl[p->dataNo].banks[p->bank];
    p->frame = 0;
    p->time = 0;
    for (j = 0; j < count; j++) {
        p->time++;
        while (p->time >= e->frames[p->frame].time) {
            p->time -= e->frames[p->frame].time;
            p->frame++;
            if (e->frameNum <= p->frame) {
                if ((p->flags & 2) || e->frames[p->frame - 1].time != -1) {
                    p->frame--;
                } else {
                    p->frame = 0;
                    p->time = 0;
                }
            }
        }
    }
}
