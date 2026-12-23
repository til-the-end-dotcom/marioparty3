#include "common.h"
#include "mallocblock.h"
#include "1006F0.h"
#include "malloc.h"
#include "rom.h"
#include "FA250.h"
#include "EC3B0.h"
#include "101840.h"

// The board's pre-rendered background (HVQ-compressed tiles decoded on their own threads),
// the board camera, sprites placed at board positions, and the board spaces themselves.
// Spaces are grouped into chains ("links"); a position is a chain number and an index in it.

#define BG_TEXEL(entry, off) (*(u16 *)((u8 *)(entry)->pixels + (off)))
#define BG_TEX_SIZE (64 * 48 * 2)

typedef struct Cam3DWork {
    Vec2f pos;
    f32 ofsX;
    f32 ofsY;
} Cam3DWork;

extern s32 D_80102DB8_shared_board;

typedef struct BackHeader {
    /* 0x00 */ s32 tileW;
    /* 0x04 */ s32 tileH;
    /* 0x08 */ s32 tilesX;
    /* 0x0C */ s32 tilesY;
    /* 0x10 */ f32 fov;
    /* 0x14 */ f32 mdlScale;
    /* 0x18 */ f32 posX;
    /* 0x1C */ f32 posY;
    /* 0x20 */ f32 posZ;
    /* 0x24 */ f32 targetX;
    /* 0x28 */ f32 targetY;
    /* 0x2C */ f32 targetZ;
    /* 0x30 */ f32 upX;
    /* 0x34 */ f32 upY;
    /* 0x38 */ f32 upZ;
} BackHeader; //sizeof 0x3C

extern BackHeader* D_80101248_shared_board;

typedef struct BackAnimList {
    /* 0x00 */ s32 num;
    /* 0x04 */ s32 *list;     // tile numbers
    /* 0x08 */ char pad08[4];
} BackAnimList; /* size = 0xC */

extern u16 D_80102DC0_shared_board;
extern OverlayBgEntry *D_801030A8_shared_board[6][6];
extern OverlayBgEntry D_80102DD8_shared_board[36];
extern OverlayBgEntry D_80103140_shared_board[];
extern OSMesgQueue D_80103468_shared_board;
extern u16 mbMasuLinkNum;
extern u8 D_8010124C_shared_board;
extern s32 D_801012C8_shared_board[];
extern s32 D_80101318_shared_board[];
extern s32* D_80101240_shared_board;
extern u32 D_80102DB0_shared_board;
extern s32 D_80102DB4_shared_board;
extern u32* D_80101244_shared_board;
extern f32 D_8010341C_shared_board;
extern Vec2f D_801049F0_shared_board;
extern f32 mbCameraZoom;
extern f32 D_801049F8_shared_board[];
extern void* D_80103480_shared_board;
extern OSThread D_80103510_shared_board;
extern OSThread D_80103EC0_shared_board;
extern s32 D_80104070_shared_board;
extern void* D_80104898_shared_board;
extern void* D_80104940_shared_board;
extern void* D_801049E8_shared_board;
extern s16 D_80102DC2_shared_board;
extern s16 D_80102DC4_shared_board;
extern s16 D_80102DC6_shared_board;
extern s16 D_80102DC8_shared_board;
extern Process* D_80103414_shared_board;
extern Process* D_80103410_shared_board;
extern f32 D_80103418_shared_board;
extern Vec D_80103420_shared_board;
extern Vec D_8010342C_shared_board;
extern Vec D_80103438_shared_board;
extern Vec D_80103444_shared_board;
extern Vec D_8010125C_shared_board;
extern s32 D_80101268_shared_board;
extern u8 D_8010126C_shared_board;
extern Gfx D_80101270_shared_board[];
extern s32 D_801012BC_shared_board;
extern Process* D_801012B8_shared_board;
extern f32 D_80102DBC_shared_board;
extern void* D_801012C0_shared_board;
extern s32 D_80105500_shared_board[];
extern s16 D_80105540_shared_board[];
extern s16 D_801054F8_shared_board;
extern u8 D_80101468_shared_board[];
extern s16 D_801054B6_shared_board;
extern s16 D_801054B8_shared_board[];
extern s16 D_801052B8_shared_board[];
extern void* D_80105278_shared_board;
extern void* D_8010527C_shared_board;
extern void* D_80105280_shared_board;
extern void* D_80105284_shared_board;
extern s32 D_80105288_shared_board;
extern s32 D_80105990_shared_board;
extern s32* D_80101240_shared_board; //TODO: fix type
extern Vec D_80103450_shared_board;
extern f32 D_80101254_shared_board;
extern f32 D_80101258_shared_board;
extern s32 D_8010345C_shared_board;
extern u16 D_8010345E_shared_board;
extern s32 D_80103460_shared_board;
extern BackAnimList *D_80103464_shared_board;
extern u8* D_80102DCC_shared_board;
extern HvqFileHeader* D_80103138_shared_board;
extern OSMesgQueue D_80104880_shared_board;
extern OSMesgQueue D_80104928_shared_board;
extern OSMesgQueue D_801049D0_shared_board;
extern HvqHeader* D_80102DD0_shared_board;
extern UnkBoard7 D_80104A00_shared_board[64];
extern s32 D_80105200_shared_board;
extern s16 D_80105260_shared_board;
extern u8* D_80105220_shared_board[]; //space form images
extern s32 D_801052B0_shared_board;
extern f32 D_80105290_shared_board[];
extern s16 MTXBufNum;
extern Mtx* MTXBuf;
extern u16 gTotalSpaces;
extern SpaceData* mbMasuData;
extern LinkData* mbMasuLinkData;
extern u8 D_80105268_shared_board[];

static void sMBBackDraw(Gfx** gfx, s32 camNo, u8 skipF);
static s32 sMBBackTileSizeGet(u16 tileNo);
static void sMBBackScaleInit(void);
static void sMBCameraProcKill(void);
static void sMBCameraProc(void);

void MBBackDataInit(u32 romAddr) {
    HuArchive* archive;
    s32* offsets;
    u32 size;

    D_80102DB0_shared_board = romAddr;
    archive = HuMemMemoryAllocTemp(sizeof(HuArchive));
    dmaRead(romAddr, (u8*)archive, sizeof(HuArchive));
    D_80102DB4_shared_board = archive->count;
    HuMemMemoryFreeTemp(archive);
    size = D_80102DB4_shared_board * 4;
    offsets = HuMemMemoryAllocTemp(size);
    D_80101240_shared_board = offsets;
    dmaRead(romAddr + 4, (u8*)offsets, size);
    D_80102DCC_shared_board = HuMemMemoryAllocTemp(0x300); //TODO: hardcoded size
    D_80101248_shared_board = NULL;
}

void MBBackStateInit(void) {
    D_80101248_shared_board = NULL;
}

void MBBackClose(void) {
    if (D_80101240_shared_board != NULL) {
        HuMemMemoryFreeTemp(D_80101240_shared_board);
        D_80101240_shared_board = NULL;
        HuMemMemoryFreeTemp(D_80102DCC_shared_board);
    }
}

// Load a background's header and set up its tile tables.
void MBBackCreate(s32 backNo, s32 cameraF) {
    BackHeader* header;
    u32 size;
    HuArchive* archive;
    u32* offsets;

    D_80105990_shared_board = backNo;
    D_80102DB8_shared_board = D_80102DB0_shared_board + D_80101240_shared_board[backNo];
    archive = HuMemMemoryAllocTemp(sizeof(HuArchive));
    dmaRead((u32)D_80102DB8_shared_board, (u8*)archive, sizeof(HuArchive));
    backNo = archive->count;
    HuMemMemoryFreeTemp(archive);
    backNo++;
    size = backNo * 4;
    offsets = HuMemMemoryAllocTemp(size);
    D_80101244_shared_board = offsets;
    dmaRead(D_80102DB8_shared_board + 4, (u8*)offsets, size);
    header = HuMemMemoryAllocTemp(sizeof(BackHeader));
    D_80101248_shared_board = header;
    dmaRead(D_80102DB8_shared_board + D_80101244_shared_board[0], (u8*)&header->tileW, sizeof(BackHeader));
    D_80103450_shared_board.x = D_80101248_shared_board->posX;
    D_80103450_shared_board.y = D_80101248_shared_board->posY;
    D_80103450_shared_board.z = D_80101248_shared_board->posZ;
    D_80101248_shared_board->posX *= 5.0f;
    D_80101248_shared_board->posY *= 5.0f;
    D_80101248_shared_board->posZ *= 5.0f;
    D_80101248_shared_board->targetX *= 5.0f;
    D_80101248_shared_board->targetY *= 5.0f;
    D_80101248_shared_board->targetZ *= 5.0f;
    D_80103138_shared_board = HuMemMemoryAllocTemp(sMBBackTileSizeGet(0));
    dmaRead(D_80102DB8_shared_board + D_80101244_shared_board[1], (u8 *)D_80103138_shared_board, sMBBackTileSizeGet(0));
    D_80102DC4_shared_board = 0;
    D_80102DC2_shared_board = 0;
    D_80102DC6_shared_board = D_80101248_shared_board->tileW * D_80101248_shared_board->tilesX / 2;
    D_80102DC8_shared_board = D_80101248_shared_board->tileH * D_80101248_shared_board->tilesY / 2;
    D_80102DC0_shared_board = 1;
    Hu3DLayerHookSet(0, sMBBackDraw);
    MBBackDecodeStart();
    MBBackDecodeFast();
    if (cameraF != 0) {
        sMBBackScaleInit();
    }
    MBCameraScrollDivSet(1.0f);
    MBBackTPLvlSet(0xFF);
    MBCameraSpeedSet(-1.0f);
    D_80101254_shared_board = 0.0f;
    D_80101258_shared_board = 0.0f;
    MBCameraZoomSet(1.0f);
}

void MBBackLoad(s32 backNo) {
    MBBackCreate(backNo, 1);
}

void MBBackKill(void) {
    if (D_80101244_shared_board != NULL) {
        HuMemMemoryFreeTemp(D_80101244_shared_board);
        D_80101244_shared_board = NULL;
        HuMemMemoryFreeTemp(D_80101248_shared_board);
        HuMemMemoryFreeTemp(D_80103138_shared_board);
        Hu3DLayerHookSet(0, 0);
        MBBackDecodeStop();
        sMBCameraProcKill();
    }
}

static void MBBackOffsetSet(s16 x, s16 y) {
    D_80102DC2_shared_board = x;
    D_80102DC4_shared_board = y;
}


static f32 MBBackMaxXGet(void) {
    return ((D_80102DC6_shared_board - 160.0f) / D_8010341C_shared_board) + 160.0f;
}

static f32 MBBackMaxYGet(void) {
    return ((D_80102DC8_shared_board - 120.0f) / D_8010341C_shared_board) + 120.0f;
}

// Keep a view position inside the picture. Returns which edges it hit.
static u16 MBBackPosClamp(Vec2f* pos, f32 scale) {
    s32 edges;

    edges = 0;
    if (pos->x <= (((-D_80102DC6_shared_board + 160.0f) / scale) + 160.0f)) {
        pos->x = ((-D_80102DC6_shared_board + 160.0f) / scale) + 160.0f;
        edges = 1;
    }
    if (((D_80102DC6_shared_board - 160.0f) / scale) + 160.0f + ((320.0f / scale) - (320.0f / (scale * mbCameraZoom))) <= pos->x) {
        pos->x = ((D_80102DC6_shared_board - 160.0f) / scale) + 160.0f + ((320.0f / scale) - (320.0f / (scale * mbCameraZoom)));
        edges |= 2;
    }
    if (pos->y <= ((-D_80102DC8_shared_board + 120.0f) / scale) + 120.0f) {
        pos->y = ((-D_80102DC8_shared_board + 120.0f) / scale) + 120.0f;
        edges |= 4;
    }
    if (((D_80102DC8_shared_board - 120.0f) / scale) + 120.0f + ((240.0f / scale) - (240.0f / (scale * mbCameraZoom))) <= pos->y) {
        pos->y = ((D_80102DC8_shared_board - 120.0f) / scale) + 120.0f + ((240.0f / scale) - (240.0f / (scale * mbCameraZoom)));
        edges |= 8;
    }
    return edges;
}

void MBBackDispSet(u16 onF) {
    if (onF) {
        D_80102DC0_shared_board = D_80102DC0_shared_board | 1;
    } else {
        D_80102DC0_shared_board = D_80102DC0_shared_board & ~1;
    }
}

// Thread: copy compressed tiles from ROM and pass them to the decoder.
static void sMBBackDmaThread(void) {
    OverlayBgEntry* entry;

    while (1) {
        osRecvMesg(&D_80103468_shared_board, (OSMesg*)&entry, 1);
        if (entry == NULL) {
            break;
        }
        dmaRead(entry->romAddr, (u8 *)entry->compressedData, entry->compressedSize);
        osSendMesg(&D_80104880_shared_board, (OSMesg*)entry, 0);
    }

    osSendMesg(&D_801049D0_shared_board, (void* )1, 0);
    osDestroyThread(NULL);
}

#define SlideReadUint(buffer, src)    \
    do {                              \
        (buffer) = ((*src++) << 24);  \
        (buffer) += ((*src++) << 16); \
        (buffer) += ((*src++) << 8);  \
        (buffer) += (*src++);         \
    } while (0)

// Decompress an LZ compressed tile. Each control bit picks a literal byte or a copy of
// bytes already written.
static void sMBBackLzDecode(u8 *input, u8 *output, s32 compressedSize) {
    u8 *src = input + 4;       // Skip metadata
    s32 flagLen = 0;           // Remaining bits in the bit buffer
    s32 flag = 0;              // Buffer holding bits for control decisions
    s32 size = compressedSize; // Bytes left to decompress
    u8 *matchPtr;              // Pointer for back-reference matches
    u32 offset, len;           // Offset and length for back-references
    u32 dist;                  // Temporary value for reading data

    while (size != 0) {
        // Refill the bit buffer if empty
        if (flagLen == 0) {
            SlideReadUint(flag, src);
            flagLen = 32;
        }

        // Determine if the next data is a literal or back-reference
        if (flag >> 31) {
            *output++ = *src++; // Write literal byte
            size--;
        } else {
            // Read the next 16 bits for the back-reference
            dist = (*src++ << 8);
            dist += (*src++);
            len = (dist >> 12) & 0xF;
            dist &= 0xFFF;
            // Calculate the pointer for the back-reference match
            matchPtr = output - dist;

            // Handle extended match lengths
            if (len == 0) {
                len = (*src++) + 0x12;
            } else {
                len += 2;
            }

            size -= len;
            if (size < 0) {
                break; // Prevent buffer overflow
            }

            // Copy the match data from the back-reference
            while (len > 0) {
                *output++ = matchPtr[-1];
                matchPtr++;
                len--;
            }
        }

        // Shift the bit buffer and decrement remaining bits
        flag <<= 1;
        flagLen--;

        // Exit if all bytes have been decompressed
        if (size == 0) {
            break;
        }
    }
}

// Thread: decompress HVQ tiles into pixels.
static void sMBBackDecodeThread(void) {
    OverlayBgEntry *entry;
    HvqHeader *header;

    hvqMpsInit1(0xFF);
    hvqMpsDecodeStart1(D_80103138_shared_board); //"HVQ-MPS 1.1"
    while (1) {
        osRecvMesg(&D_80104880_shared_board, (void *)&entry, 1);
        if (entry != NULL) {
            header = entry->compressedData;
            D_80102DD0_shared_board = entry->compressedData;
            if (header->magic == ASCII_HVQS) {
                hvqMpsDecode1(&header->data.image, entry->pixels, 0x40, D_80102DCC_shared_board);
            } else {
                // 0x1800 size for decoded tile
                sMBBackLzDecode(D_80102DD0_shared_board->data.slide, (u8 *)entry->pixels, 0x1800);
            }
            osSendMesg(&D_80104928_shared_board, entry, 0);
        } else {
            break;
        }
    }

    osSendMesg(&D_801049D0_shared_board, (void *)2, 0);
    osDestroyThread(NULL);
}

static void sMBBackThreadCreate(void) {
    osCreateMesgQueue(&D_80103468_shared_board, &D_80103480_shared_board, 0x24);
    osCreateMesgQueue(&D_80104880_shared_board, &D_80104898_shared_board, 0x24);
    osCreateMesgQueue(&D_80104928_shared_board, &D_80104940_shared_board, 0x24);
    osCreateMesgQueue(&D_801049D0_shared_board, &D_801049E8_shared_board, 2);
    D_80104070_shared_board = 1;
    osCreateThread(&D_80103EC0_shared_board, 0x64, (void (*)(void*)) sMBBackDecodeThread, NULL, &D_80104880_shared_board, 1);
    osStartThread(&D_80103EC0_shared_board);
    osCreateThread(&D_80103510_shared_board, 0x65, (void*)sMBBackDmaThread, NULL, &D_80103EC0_shared_board, 4);
    osStartThread(&D_80103510_shared_board);
}

void MBBackDecodeFast(void) {
    D_80104070_shared_board = 3;
}

void MBBackDecodeSlow(void) {
    D_80104070_shared_board = 1;
}

static void sMBBackDecodePriUpdate(void) {
    if (osGetThreadPri(&D_80103EC0_shared_board) != D_80104070_shared_board) {
        osSetThreadPri(&D_80103EC0_shared_board, D_80104070_shared_board);
    }
}

static void sMBBackTileDataFree(void) {
    OverlayBgEntry* entry;

    while (1) {
        if (osRecvMesg(&D_80104928_shared_board, (OSMesg*)&entry, 0) != 0) {
            break;
        }
        if (entry != NULL) {
            HuMemMemoryFreePerm(entry->compressedData);
            entry->compressedData = NULL;
        }
    }
}

static void sMBBackThreadKill(void) {
    s32 i;

    osJamMesg(&D_80103468_shared_board, NULL, OS_MESG_NOBLOCK);
    osJamMesg(&D_80104880_shared_board, NULL, OS_MESG_NOBLOCK);

    MBBackDecodeFast();
    sMBBackDecodePriUpdate();

    osRecvMesg(&D_801049D0_shared_board, NULL, OS_MESG_BLOCK);
    osRecvMesg(&D_801049D0_shared_board, NULL, OS_MESG_BLOCK);

    for (i = 0; i < ARRAY_COUNT(D_80102DD8_shared_board); i++) {
        OverlayBgEntry* entry = &D_80102DD8_shared_board[i];
        if (entry->compressedData != NULL) {
            HuMemMemoryFreePerm(entry->compressedData);
            entry->compressedData = NULL;
        }
    }
}

static void sMBBackTileInit(void) {
    OverlayBgEntry* entry = D_80102DD8_shared_board;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_80102DD8_shared_board); i++, entry++) {
        entry->unk0 = 0;
        entry->unk1 = 0;
        entry->unk2 = -1;
        entry->pixels = HuMemAlloc(0x1800);
        entry->compressedData = NULL;
    }

    bzero(D_801030A8_shared_board, sizeof(D_801030A8_shared_board));
}

static void sMBBackTileUseReset(void) {
    OverlayBgEntry* entry = D_80102DD8_shared_board;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_80102DD8_shared_board); i++, entry++) {
        if ((entry->compressedData == NULL) && (entry->unk0 == 0)) {
            entry->unk2 = -1;
        }
        entry->unk0 = 0;
    }
}

static void sMBBackTileClose(void) {
    OverlayBgEntry* entry = D_80102DD8_shared_board;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_80102DD8_shared_board); i++, entry++) {
        entry->unk0 = 0;
        entry->unk2 = -1;

        if (entry->pixels != NULL) {
            HuMemFree(entry->pixels);
            entry->pixels = NULL;
        }
    }
}

void MBBackDecodeStart(void) {
    sMBBackTileInit();
    sMBBackThreadCreate();
    D_80102DC0_shared_board |= 4;
}

void MBBackDecodeStop(void) {
    sMBBackThreadKill();
    sMBBackTileClose();
    D_80102DC0_shared_board &= ~4;
}

void MBBackDecodeOff(void) {
    D_80102DC0_shared_board &= ~4;
}

f32 MBBackMdlScaleGet(void) {
    if (D_80101248_shared_board == NULL) {
        return 1.0f;
    } else {
        return D_80101248_shared_board->mdlScale;
    }
}

static u16 sMBBackTileNoGet(s32 x, s32 y) {
    return ((((D_80101248_shared_board->tilesY - y) - 1) * D_80101248_shared_board->tilesX) + x + 1);
}

static s32 sMBBackTileSizeGet(u16 tileNo) {
    tileNo++;
    return D_80101244_shared_board[(tileNo + 1)] - D_80101244_shared_board[(tileNo + 0)];
}

static s32 sMBBackTileRomGet(u16 tileNo) {
    tileNo++;
    return D_80102DB8_shared_board + D_80101244_shared_board[(tileNo)];
}

// Find a tile in the cache or queue it for loading.
static OverlayBgEntry *sMBBackTileGet(u16 tileNo) {
    OverlayBgEntry *entry;
    OverlayBgEntry *slot;
    u16 bank;
    s32 i;
    s32 size;

    slot = NULL;
    entry = D_80102DD8_shared_board;
    bank = 0;

    if (D_8010345C_shared_board != 0) {
        for (i = 0; i < D_80103464_shared_board[D_80103460_shared_board].num - 1; i++) {
            if (tileNo == D_80103464_shared_board[D_80103460_shared_board].list[i]) {
                bank = D_8010345C_shared_board;
            }
        }
    }

    for (i = 0; i < 36; i++, entry++) {
        if (entry->unk2 == -1) {
            slot = entry;
        } else if (entry->unk2 == tileNo) {
            if (entry->unk1 == bank) {
                entry->unk0 = 1;
                return entry;
            }
        }
    }

    if (slot != NULL) {
        slot->unk0 = 1;
        slot->unk2 = tileNo;
        slot->unk1 = bank;
        slot->romAddr = sMBBackTileRomGet(tileNo);
        size = sMBBackTileSizeGet(tileNo);
        slot->compressedSize = size;
        slot->compressedData = HuMemMemoryAllocPerm(size);
        osSendMesg(&D_80103468_shared_board, slot, OS_MESG_NOBLOCK);
    }
    return slot;
}

// Request the 8 x 6 tiles around the view.
static void sMBBackTileUpdate(void) {
    s32 tileX;
    s32 tileY;
    s32 x;
    s32 y;

    tileY = (s32)(((f32)((D_80102DC8_shared_board + D_80102DC4_shared_board) - 0x78) -
                   ((240.0f - (240.0f / mbCameraZoom)) / 2.0f)) / 48.0f);

    for (y = 0; y < 6; y++, tileY++) {
        tileX = (s32)(((f32)((D_80102DC6_shared_board + D_80102DC2_shared_board) - 0xA0) -
                       ((320.0f - (320.0f / mbCameraZoom)) / 2.0f)) / 64.0f);

        for (x = 0; x < 6; x++, tileX++) {
            if ((tileX < 0) || (tileY < 0) ||
                (tileX >= D_80101248_shared_board->tilesX) ||
                (tileY >= D_80101248_shared_board->tilesY)) {
                D_801030A8_shared_board[x][y] = NULL;
            } else {
                D_801030A8_shared_board[x][y] =
                    sMBBackTileGet(sMBBackTileNoGet(tileX, tileY));
            }
        }
    }
}

#define gSPScisTextureRectangle_MP(pkt,xl,yl,xh,yh,tile,s,t,dsdx,dtdy) { \
    Gfx *_g = (pkt); \
    _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | \
    _SHIFTL(MAX((s16)(xh),0), 12, 12) | \
    _SHIFTL(MAX((s16)(yh),0), 0, 12)); \
    _g->words.w1 = (_SHIFTL((tile), 24, 3) | \
    _SHIFTL(MAX((s16)(xl),0), 12, 12) | \
    _SHIFTL(MAX((s16)(yl),0), 0, 12)); \
    gImmp1(pkt, G_RDPHALF_1, \
    (_SHIFTL(((s) - (((s16)(xl) < 0) ? (((s16)(dsdx) < 0) ? (MAX((((s16)(xl)*(s16)(dsdx))>>7),0)) : (MIN((((s16)(xl)*(s16)(dsdx))>>7),0))) : 0)), 16, 16) |\
    _SHIFTL(((t) - (((s32)(yl) < 0) ? (((s16)(dtdy) < 0) ? (MAX((((s16)(yl)*(s16)(dtdy))>>7),0)) : (MIN((((s16)(yl)*(s16)(dtdy))>>7),0))) : 0)), 0, 16))); \
    gImmp1(pkt, G_RDPHALF_2, (_SHIFTL((s16)(dsdx), 16, 16) | _SHIFTL((s16)(dtdy), 0, 16))); \
}

static void sMBBackTileDraw(Gfx** gfx, u16* pixels, s16 x, s16 y, s16 yOfs) {
    f32 posX;
    f32 posY;

    posX = ((f32) x + (D_801049F8_shared_board[0] / 4.0f)) - (f32) (s32) (D_801049F8_shared_board[0] / 4.0f);
    posY = ((f32) y + (D_801049F8_shared_board[1] / 4.0f)) - (f32) (s32) (D_801049F8_shared_board[1] / 4.0f);
    HuGfxLoadBlock(gfx, pixels, 0, 2, 0x40, 0x20, 0, 0, 0x40, 0x20, 0, 1, 1, 6, 5, 0, 0);
    if (!(D_80102DC0_shared_board & 0x10)) {
        gSPScisTextureRectangle_MP((*gfx)++,
            /*xl*/(posX * mbCameraZoom * 4.0f),
            /*yl*/((posY * mbCameraZoom * 4.0f) - (f32) yOfs),
            /*xh*/(posX + 64.0f) * mbCameraZoom * 4.0f,
            /*yh*/(posY + 32.0f) * mbCameraZoom * 4.0f,
            /*tile*/0,
            /*s*/0,
            /*t*/0,
            /*dsdx*/(1024.0f / mbCameraZoom),
            /*dtdy*/(1024.0f / mbCameraZoom)
        );
    } else {
        gSPScisTextureRectangle_MP((*gfx)++,
            /*xl*/((256.0f - posX) * mbCameraZoom * 4.0f),
            /*yl*/((posY * mbCameraZoom * 4.0f)),
            /*xh*/((320.0f - posX) * mbCameraZoom * 4.0f),
            /*yh*/((posY + 32.0f) * mbCameraZoom * 4.0f),
            /*tile*/0,
            /*s*/0x7e0,
            /*t*/0,
            /*dsdx*/-(s16)(1024.0f / mbCameraZoom),
            /*dtdy*/(1024.0f / mbCameraZoom)
        );
    }
    HuGfxLoadBlock(gfx, pixels + (64 * 32), 0, 2, 0x40, 0x10, 0, 0, 0x40, 0x10, 0, 1, 1, 6, 4, 0, 0);
    if (!(D_80102DC0_shared_board & 0x10)) {
        gSPScisTextureRectangle_MP((*gfx)++,
            /*xl*/(posX * mbCameraZoom * 4.0f),
            /*yl*/((posY + 32.0f) * mbCameraZoom * 4.0f),
            /*xh*/((posX + 64.0f) * mbCameraZoom * 4.0f),
            /*yh*/((posY + 48.0f) * mbCameraZoom * 4.0f),
            /*tile*/0,
            /*s*/0,
            /*t*/0,
            /*dsdx*/(1024.0f / mbCameraZoom),
            /*dtdy*/(1024.0f / mbCameraZoom)
        );
    } else {
        gSPScisTextureRectangle_MP((*gfx)++,
            /*xl*/((256.0f - posX) * mbCameraZoom * 4.0f),
            /*yl*/((posY + 32.0f) * mbCameraZoom * 4.0f),
            /*xh*/((320.0f - posX) * mbCameraZoom * 4.0f),
            /*yh*/((posY + 48.0f) * mbCameraZoom * 4.0f),
            /*tile*/0,
            /*s*/0x7e0,
            /*t*/0,
            /*dsdx*/-(s16)(1024.0f / mbCameraZoom),
            /*dtdy*/(1024.0f / mbCameraZoom)
        );
    }
}

static void sMBBackDraw(Gfx** gfx, s32 camNo, u8 skipF) {
    u16 ofsX;
    u16 ofsY;
    s16 tileY;
    s16 tileX;
    s16 row;
    s16 col;
    s32 i;
    s16 saved;
    OverlayBgEntry* bgEntry;

    if (skipF || !(D_80102DC0_shared_board & 4)) {
        return;
    }

    sMBBackTileDataFree();
    if (!(D_80102DC0_shared_board & 1)) {
        return;
    }

    sMBBackTileUseReset();
    saved = HuProfGfxSampleStart(0xC8, 0, 0);
    sMBBackTileUpdate();
    HuProfGfxSampleEnd(saved);

    ofsY = ((D_80102DC8_shared_board + D_80102DC4_shared_board) - 120) % 48;
    ofsX = ((D_80102DC6_shared_board + D_80102DC2_shared_board) - 160) % 64;

    tileY = (s32)(((f32)(((D_80102DC8_shared_board + D_80102DC4_shared_board)) - 120) - ((240.0f - (240.0f / mbCameraZoom)) / 2.0f)) / 48.0f) - ((((D_80102DC8_shared_board + D_80102DC4_shared_board)) - 120) / 48);
    tileX = (s32)(((f32)(((D_80102DC6_shared_board + D_80102DC2_shared_board)) - 160) - ((320.0f - (320.0f / mbCameraZoom)) / 2.0f)) / 64.0f) - ((((D_80102DC6_shared_board + D_80102DC2_shared_board)) - 160) / 64);

    gSPDisplayList((*gfx)++, D_80101270_shared_board);
    gDPSetEnvColor((*gfx)++, 0xFF, 0xFF, 0xFF, D_8010124C_shared_board);

    if (D_8010124C_shared_board < 0xFF) {
        if (D_80102DC0_shared_board & 8) {
            gDPSetCombineLERP((*gfx)++, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, ENVIRONMENT, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, ENVIRONMENT);
        } else {
            gDPSetCombineLERP((*gfx)++, 0, 0, 0, TEXEL0, 0, 0, 0, ENVIRONMENT, 0, 0, 0, TEXEL0, 0, 0, 0, ENVIRONMENT);
        }
        gDPSetRenderMode((*gfx)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    } else {
        if (D_80102DC0_shared_board & 8) {
            gDPSetCombineLERP((*gfx)++, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, TEXEL0, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, TEXEL0);
        }

        gDPSetRenderMode((*gfx)++, G_RM_AA_SUB_SURF, G_RM_AA_SUB_SURF2);
    }

    for (row = 0; row < 6; row++) {
        for (col = 0; col < 6; col++) {
            bgEntry = D_801030A8_shared_board[col][row];
            if (bgEntry == NULL) {
                continue;
            }

            if (D_80101268_shared_board != 0 && D_8010126C_shared_board == 0xFF) {
                for (i = 0; i < (D_80103464_shared_board->num - 1) && i < 0x24; i++) {
                    if (bgEntry->unk2 == D_80103140_shared_board[i].unk2) {
                        break;
                    }
                }
                if (i != (D_80103464_shared_board->num - 1) && i != 0x24) {
                    bgEntry = &D_80103140_shared_board[i];
                }
            }

            sMBBackTileDraw(
                gfx,
                bgEntry->pixels,
                ((col + tileX) * 64) - ofsX,
                ((row + tileY) * 48) - ofsY,
                0
            );

            if (D_80101268_shared_board != 0 && D_8010126C_shared_board > 0 && D_8010126C_shared_board < 0xFF) {
                for (i = 0; i < (D_80103464_shared_board->num - 1) && i < 0x24; i++) {
                    if (bgEntry->unk2 == D_80103140_shared_board[i].unk2) {
                        break;
                    }
                }
                if (i != (D_80103464_shared_board->num - 1) && i != 0x24) {
                    bgEntry = &D_80103140_shared_board[i];
                    gDPSetEnvColor((*gfx)++, 0xFF, 0xFF, 0xFF, D_8010126C_shared_board);
                    gDPSetCombineLERP((*gfx)++, 0, 0, 0, TEXEL0, 0, 0, 0, ENVIRONMENT, 0, 0, 0, TEXEL0, 0, 0, 0, ENVIRONMENT);
                    gDPSetRenderMode((*gfx)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);

                    sMBBackTileDraw(
                        gfx,
                        bgEntry->pixels,
                        ((col + tileX) * 64) - ofsX,
                        ((row + tileY) * 48) - ofsY,
                        -1
                    );

                    gDPSetEnvColor((*gfx)++, 0xFF, 0xFF, 0xFF, D_8010124C_shared_board);
                    gDPSetCombineMode((*gfx)++, G_CC_DECALRGBA, G_CC_DECALRGBA);
                    gDPSetRenderMode((*gfx)++, G_RM_AA_SUB_SURF, G_RM_AA_SUB_SURF2);
                }
            }
        }
    }

    sMBBackDecodePriUpdate();
}

f32 MBCameraZoomGet(void) {
    return mbCameraZoom;
}

void MBCameraZoomSet(f32 zoom) {
    mbCameraZoom = zoom;
}

static void sMBCameraZoomProc(void) {
    f32 target;
    f32 diff;
    f32 step;
    f32 next;

    target = *(f32 *)HuPrcCurrentGet()->user_data;

    while (1) {
        diff = mbCameraZoom - target;
        step = (0.0f < diff) ? diff : 0.0f - (mbCameraZoom - target);
        
        if (step <= 0.005f) {
            break;
        }
        
        step /= 4.0f;
        if (step < 0.005f) {
            step = 0.005f;
        }
        if (target < mbCameraZoom) {
            next = mbCameraZoom - step;
        } else {
            next = step + mbCameraZoom;
        }
        mbCameraZoom = next;
        HuPrcVSleep();
    }

    mbCameraZoom = target;
    D_80103414_shared_board = NULL;
    omDelPrcObj(NULL);
}

Process* MBCameraZoomMotStart(f32 zoom) {
    f32* data;

    if (D_80103414_shared_board != NULL) {
        omDelPrcObj(D_80103414_shared_board);
    }
    D_80103414_shared_board = omAddPrcObj(sMBCameraZoomProc, 1U, 0, 0x40);

    data = HuMemMemoryAlloc(D_80103414_shared_board->heap, 0x10);
    D_80103414_shared_board->user_data = data;
    *data = zoom;
    return D_80103414_shared_board;
}

static void sMBCameraZoomEaseProc(void) {
    f32 target;
    f32 diff;
    f32 step;
    s32 i;

    target = *(f32*)HuPrcCurrentGet()->user_data;
    diff = mbCameraZoom - target;
    if (diff > 0.0f) {
        step = diff / 5.0f;
    } else {
        step = (0.0f - (mbCameraZoom - target)) / 5.0f;
    }
    for (i = 0; i < 5; i++, HuPrcVSleep()) {
        if (target < mbCameraZoom) {
            mbCameraZoom = mbCameraZoom - step;
        } else {
            mbCameraZoom = step + mbCameraZoom;
        }
    }

    mbCameraZoom = target;
    D_80103414_shared_board = NULL;
    omDelPrcObj(NULL);
}

Process* MBCameraZoomEaseStart(f32 zoom) {
    Process* proc;
    f32* data;

    if (D_80103414_shared_board != NULL) {
        omDelPrcObj(D_80103414_shared_board);
    }

    proc = omAddPrcObj(sMBCameraZoomEaseProc, 1, 0, 0x40);
    D_80103414_shared_board = proc;
    data = HuMemMemoryAlloc(proc->heap, 0x10);
    D_80103414_shared_board->user_data = data;
    *data = zoom;
    return D_80103414_shared_board;
}

static void sMBBackScaleInit(void) {
    Process* proc;
    f32 scaleY;
    f32 scaleX;

    scaleY = (f32) (D_80101248_shared_board->tileH * D_80101248_shared_board->tilesY) / 240.0f;
    D_8010341C_shared_board = scaleY;
    scaleX = (f32) (D_80101248_shared_board->tileW * D_80101248_shared_board->tilesX) / 320.0f;
    if (scaleY < scaleX) {
        D_8010341C_shared_board = scaleX;
    }
    D_80103420_shared_board.x = D_80101248_shared_board->posX;
    D_80103420_shared_board.y = D_80101248_shared_board->posY;
    D_80103420_shared_board.z = D_80101248_shared_board->posZ;
    D_8010342C_shared_board.x = D_80101248_shared_board->targetX;
    D_8010342C_shared_board.y = D_80101248_shared_board->targetY;
    D_8010342C_shared_board.z = D_80101248_shared_board->targetZ;
    D_80103438_shared_board.x = D_80101248_shared_board->upX;
    D_80103438_shared_board.y = D_80101248_shared_board->upY;
    D_80103438_shared_board.z = D_80101248_shared_board->upZ;
    D_80103444_shared_board.x = (D_8010341C_shared_board * 640.0f);
    D_80103444_shared_board.y = (D_8010341C_shared_board * 480.0f);
    D_80103444_shared_board.z = 511.0f;
    D_801049F8_shared_board[0] = 640.0f;
    D_801049F8_shared_board[1] = 480.0f;
    D_801049F0_shared_board.x = 159.5f;
    D_801049F0_shared_board.y = 119.5f;
    D_80103418_shared_board = 1.0f;
    proc = omAddPrcObj(sMBCameraProc, 0x1001, 0, 0);
    D_80103410_shared_board = proc;
    omPrcSetStatBit(proc, 0x80);
    D_80103414_shared_board = 0;
    Hu3DCamSetPerspective(0, D_80101248_shared_board->fov, 10.0f, 200.0f);
    Hu3DCamSetPositionOrientation(0, &D_80103420_shared_board, &D_8010342C_shared_board, &D_80103438_shared_board);
    Hu3DCamUpdateMtx(0);
}

void MBCameraProcKill(void) {
    if (D_80103410_shared_board != NULL) {
        omDelPrcObj(D_80103410_shared_board);
        D_80103410_shared_board = NULL;
    }
    if (D_80103414_shared_board != NULL) {
        omDelPrcObj(D_80103414_shared_board);
        D_80103414_shared_board = NULL;
    }
}

static void sMBCameraProcKill(void) {
    MBCameraProcKill();
}

void MBCameraNearFarSet(f32 nearZ, f32 farZ) {
    D_80101258_shared_board = nearZ;
    D_80101254_shared_board = farZ;
}

// Every frame: set up the camera and scroll the view towards its target.
static void sMBCameraProc(void) {
    Vec viewPos;
    s16 ofs[2];
    Vec viewScale;
    Vec move;
    f32 dist;
    f32 camDist;
    f32 nearZ;
    f32 farZ;

    while (1) {
        camDist = HuVecDistance(&D_80103420_shared_board, &D_8010342C_shared_board);
        farZ = D_80101254_shared_board;
        if ((farZ == 0.0f) || (nearZ = D_80101258_shared_board, (nearZ == 0.0f))) {
            farZ = camDist + 1000.0f;
            nearZ = farZ - 2000.0f;
        }
        if (nearZ < 10.0f) {
            nearZ = 10.0f;
        }
        Hu3DCamSetPerspective(0, D_80101248_shared_board->fov, nearZ, farZ);
        Hu3DCamSetPositionOrientation(0, &D_80103420_shared_board, &D_8010342C_shared_board, &D_80103438_shared_board);
        Hu3DCamUpdateMtx(0);

        move.x = ((((D_801049F0_shared_board.x - 160.0f) * D_8010341C_shared_board * -4.0f) + 640.0f) - D_801049F8_shared_board[0]) / D_80103418_shared_board;
        move.y = ((((D_801049F0_shared_board.y - 120.0f) * D_8010341C_shared_board * -4.0f) + 480.0f) - D_801049F8_shared_board[1]) / D_80103418_shared_board;
        move.z = 0.0f;

        dist = HuVecGetLength3F(&move) / 4.0f;

        if (dist <= 1.0f) {
            D_80102DC0_shared_board &= 0xFFFD;
            D_801049F8_shared_board[0] = ((D_801049F0_shared_board.x - 160.0f) * D_8010341C_shared_board * -4.0f) + 640.0f;
            D_801049F8_shared_board[1] = ((D_801049F0_shared_board.y - 120.0f) * D_8010341C_shared_board * -4.0f) + 480.0f;
        } else {
            D_80102DC0_shared_board |= 2;
            if ((D_80102DBC_shared_board >= 0.0f) && (D_80102DBC_shared_board < dist)) {
                MBVecNormalize(&move);
                HuVecMulScalar(&move, D_80102DBC_shared_board * 4.0f, &move);
            }
            D_801049F8_shared_board[0] += move.x;
            D_801049F8_shared_board[1] = D_801049F8_shared_board[1] + move.y;
        }

        ofs[0] = D_801049F8_shared_board[0] / 4.0f;
        ofs[1] = D_801049F8_shared_board[1] / 4.0f;

        viewPos.x = D_801049F8_shared_board[0] * mbCameraZoom;
        viewPos.y = D_801049F8_shared_board[1] * mbCameraZoom;
        viewPos.z = 511.5f;

        viewScale.x = D_8010341C_shared_board * 640.0f * mbCameraZoom;
        viewScale.y = D_8010341C_shared_board * 480.0f * mbCameraZoom;
        viewScale.z = 511.0f;

        CameraViewportSet(0, &viewScale, &viewPos);
        MBBackOffsetSet(-ofs[0] + 0xA0, -ofs[1] + 0x78);
        HuPrcVSleep();
    }
}

void MBCameraScrollDivSet(f32 div) {
    D_80103418_shared_board = div;
}

f32 MBCameraScrollDivGet(void) {
    return D_80103418_shared_board;
}

// Aim the view at a board position.
u16 MBCameraPos3DSet(Vec *pos) {
    Vec aim;
    f32 halfW;
    f32 halfH;
    Vec2f* screen;
    
    D_8010125C_shared_board.x = pos->x;
    D_8010125C_shared_board.y = pos->y;
    D_8010125C_shared_board.z = pos->z;

    HuVecCopyXYZ(&aim, pos->x, pos->y + 10.0f, pos->z);
    Hu3DCam3DToScreen(0, &aim, &D_801049F0_shared_board);

    screen = &D_801049F0_shared_board;

    halfW = 320.0f / (2.0f * D_8010341C_shared_board);
    screen->x += halfW - (halfW / mbCameraZoom);

    halfH = 240.0f / (2.0f * D_8010341C_shared_board);
    D_801049F0_shared_board.y += halfH - (halfH / mbCameraZoom);

    return MBBackPosClamp(&D_801049F0_shared_board, D_8010341C_shared_board);
}

u16 MBCameraPos2DSet(Vec2f* pos) {
    D_801049F0_shared_board.x = pos->x / D_8010341C_shared_board + 160.0f;
    D_801049F0_shared_board.y = pos->y / D_8010341C_shared_board + 120.0f;
    return MBBackPosClamp(&D_801049F0_shared_board, D_8010341C_shared_board);
}

void MBCameraPos3DGet(Vec2f* pos) {
    pos->x = (D_801049F0_shared_board.x - 160.0f) * D_8010341C_shared_board;
    pos->y = (D_801049F0_shared_board.y - 120.0f) * D_8010341C_shared_board;
}

void MBCameraPos2DGet(Vec2f *pos) {
    pos->x = -((D_801049F8_shared_board[0] / 4.0f) - 160.0f);
    pos->y = -((D_801049F8_shared_board[1] / 4.0f) - 120.0f);
}

// Screen position of a board position.
void MBCamera3Dto2D(Vec* pos, f32* screenPos) {
    Cam3DWork work;
    f32 halfH;
    f32 halfW;
    f32 div;

    Hu3DCam3DToScreen(0, pos, &work.pos);
    div = 2.0f * D_8010341C_shared_board;
    halfW = 320.0f / div;
    work.pos.x = (halfW - (halfW / mbCameraZoom)) + work.pos.x;
    halfH = 240.0f / div;
    work.pos.y =  (halfH - (halfH / mbCameraZoom)) + work.pos.y;
    work.pos.x = ((work.pos.x - 160.0f) * D_8010341C_shared_board) + 160.0f;
    work.pos.y = ((work.pos.y - 120.0f) * D_8010341C_shared_board) + 120.0f;
    work.ofsX = (D_801049F8_shared_board[0] / 4.0f) - 160.0f;
    work.ofsY = (D_801049F8_shared_board[1] / 4.0f) - 120.0f;
    screenPos[0] = work.pos.x + work.ofsX;
    screenPos[1] = work.pos.y + work.ofsY;
}

void MBBackTPLvlSet(u8 tpLvl) {
    D_8010124C_shared_board = tpLvl;
}

void MBBackInvertSet(s16 onF) {
    if (onF) {
        D_80102DC0_shared_board |= 8;
    } else {
        D_80102DC0_shared_board &= ~8;
    }
}

void MBBackFlipSet(s16 onF) {
    if (onF) {
        D_80102DC0_shared_board |= 0x10;
    } else {
        D_80102DC0_shared_board &= ~0x10;
    }
}

void MBCameraSpeedSet(f32 speed) {
    D_80102DBC_shared_board = speed;
}

f32 MBCameraSpeedGet(void) {
    return D_80102DBC_shared_board;
}

s32 MBCameraStopCheck(void) {
    return D_80102DC0_shared_board & 2;
}

// Restart the tile loader and jump straight to a position.
void MBCameraPosWarp(Vec* pos, s32 priF) {
    f32 div;
    f32 speed;

    MBBackDecodeStop();
    MBBackDecodeStart();
    speed = MBCameraSpeedGet();
    MBCameraSpeedSet(-1.0f);
    div = MBCameraScrollDivGet();
    MBCameraScrollDivSet(1.0f);
    MBBackDecodeFast();
    
    if (pos != NULL) {
        MBCameraPos3DSet(pos);
    }
    HuPrcVSleep();
    
    if (priF != 0) {
        MBBackDecodeSlow();
    }
    
    MBCameraScrollDivSet(div);
    MBCameraSpeedSet(speed);
}


void MBBackHvqDataInit(void) {
    MBBackDataInit((u32)hvq_data_ROM_START);
}

void MBBackChange(s32 backNo) {
    MBBackCreate(backNo, 1);
    omDelPrcObj(D_80103410_shared_board);
    D_80103410_shared_board = NULL;
}

void MBCameraOffsetSet(s16 x, s16 y) {
    MBBackOffsetSet(x, y);
}

void MBCameraScrPosSet(s16 x, s16 y) {
    D_801049F0_shared_board.x = (x / D_8010341C_shared_board) + 160.0f;
    D_801049F0_shared_board.y = (y / D_8010341C_shared_board) + 120.0f;
}


// Draw each board sprite at its position, moving it and wrapping at the edges.
static void sMBBoardSprMain(void) {
    UnkBoard7 *spr;
    f32 screenPos[2];
    f32 maxX, maxY;
    f32 x, y;
    s32 i;

    while (TRUE) {
        for (i = 0; i < ARRAY_COUNT(D_80104A00_shared_board); i++) {
            spr = &D_80104A00_shared_board[i];

            if (!(spr->unk_00 & 1)) {
                continue;
            }

            MBCamera3Dto2D(&spr->pos, screenPos);

            if (spr->unk_01 != 0) {
                HuSprPosSet(spr->unk_02, 0, (D_801049F8_shared_board[0] / (f32)spr->unk_01) + screenPos[0], (D_801049F8_shared_board[1] / (f32)spr->unk_01) + screenPos[1]);
            } else {
                HuSprPosSet(spr->unk_02, 0, screenPos[0], screenPos[1]);
            }
            
            HuSprAlphaSet(spr->unk_02, 0, spr->unk_06);

            if (spr->vel.x != 0.0f) {
                maxX = MBBackMaxXGet();
                spr->pos.x += spr->vel.x;
                if (spr->pos.x >= maxX) {
                    spr->pos.x -= 2.0f * maxX;
                }
                if (spr->pos.x <= -maxX) {
                    spr->pos.x += 2.0f * maxX;
                }
            }

            if (spr->vel.z != 0.0f) {
                maxY = MBBackMaxYGet() * 1.5f;
                spr->pos.z += spr->vel.z;
                if (spr->pos.z >= maxY) {
                    spr->pos.z -= 2.0f * maxY;
                }
                if (spr->pos.z <= -maxY) {
                    spr->pos.z += 2.0f * maxY;
                }
            }

            if (spr->vel.y != 0.0f) {
                spr->pos.y += spr->vel.y;
            }

            if (D_801012BC_shared_board != 0) {
                HuSprAttrReset(spr->unk_02, 0, 0x8000);
            } else {
                HuSprAttrSet(spr->unk_02, 0, 0x8000);
            }
        }
        HuPrcVSleep();
    }
}

void MBBoardSprInit(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_80104A00_shared_board); i++) {
        D_80104A00_shared_board[i].unk_00 = 0;
    }

    D_80105200_shared_board = 0;
}

// Make a sprite from a data file at a board position. Returns its index.
s32 MBBoardSprCreate(s32 file, Vec *pos) {
    UnkBoard7 *spr;
    Process *proc;
    void *data;
    s32 count;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_80104A00_shared_board); i++) {
        spr = &D_80104A00_shared_board[i];
        if (spr->unk_00 & 1) {
            continue;
        }
    
        spr->unk_00 = 1;
        spr->unk_06 = 0x100;
        spr->unk_01 = 0;
    
        HuVecCopy3F(&spr->pos, pos);
        HuVecCopyXYZ(&spr->vel, 0, 0, 0);
    
        spr->unk_02 = HuSprGrpCreate(1, 0);
    
        data = DataRead(file);
        spr->unk_04 = HuSprResRead(data);
        DataClose(data);
    
        HuSprResSet(spr->unk_02, 0, spr->unk_04, 0);
        HuSprAnmModeSet(spr->unk_02, 0, 1);
        HuSprPriSet(spr->unk_02, 0, 0x8000);
        HuSprAttrSet(spr->unk_02, 0, 0x9000);
        HuSprScissorSet(spr->unk_02, 0, 0x10, 0xC, 0x130, 0xE4);
    
        if (D_80105200_shared_board == 0) {
            proc = omAddPrcObj(sMBBoardSprMain, 0x1001, 0, 0);
            D_801012B8_shared_board = proc;
            omPrcSetStatBit(proc, 0x80);
        }
        
        D_80105200_shared_board++;
        return i;
    }
    return -1;
}

s32 MBBoardSprLinkCreate(s32 srcNo, Vec *pos) {
    UnkBoard7 *spr;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_80104A00_shared_board); i++) {
        spr = &D_80104A00_shared_board[i];
        if (spr->unk_00 & 1) {
            continue;
        }

        spr->unk_00 = 3;
        spr->unk_06 = 0x100;
        spr->unk_01 = 0;

        HuVecCopy3F(&spr->pos, pos);
        HuVecCopyXYZ(&spr->vel, 0, 0, 0);

        spr->unk_02 = HuSprGrpCreate(1, 0);

        HuSprResSet(spr->unk_02, 0,
                            D_80104A00_shared_board[srcNo].unk_04, 0);
        HuSprAnmModeSet(spr->unk_02, 0, 1);
        HuSprPriSet(spr->unk_02, 0, 0x8000);
        HuSprAttrSet(spr->unk_02, 0, 0x9000);
        HuSprScissorSet(spr->unk_02, 0, 0x10, 0xC, 0x130, 0xE4);

        D_80105200_shared_board++;
        return i;
    }
    return -1;
}

static void sMBBoardSprKill(s32 sprNo) {
    UnkBoard7* spr = &D_80104A00_shared_board[sprNo];

    if (spr->unk_00 & 1) {
        if (!(spr->unk_00 & 2)) {
            HuSprKill(spr->unk_04);
        }
        HuSprGrpKill(spr->unk_02);
        spr->unk_00 = 0;
        D_80105200_shared_board--;
        if (D_80105200_shared_board == 0) {
            omDelPrcObj(D_801012B8_shared_board);
            D_801012B8_shared_board = NULL;
        }
    }
}

void MBBoardSprKillAll(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_80104A00_shared_board); i++) {
        sMBBoardSprKill(i);
    }
}

void MBBoardSprParallaxSet(s32 sprNo, s8 div) {
    D_80104A00_shared_board[sprNo].unk_01 = div;
}

void MBBoardSprTPLvlSet(s32 sprNo, s16 tpLvl) {
    D_80104A00_shared_board[sprNo].unk_06 = tpLvl;
}

void MBBoardSprColorSet(s32 sprNo, RGB* color) {
    HuSprColorSet(D_80104A00_shared_board[sprNo].unk_02, 0, color->r, color->g, color->b);
}

void MBBoardSprVelSet(s32 sprNo, Vec* vel) {
    HuVecCopy3F(&D_80104A00_shared_board[sprNo].vel, vel);
}

void MBMasuSprDispOn(void) {
    D_801012BC_shared_board = 1;
}

void MBMasuSprDispOff(void) {
    D_801012BC_shared_board = 0;
}

// 0 reloads the background, 1 turns the loaded tiles gray.
void MBBackColorModeSet(s16 modeNo) {
    OverlayBgEntry *entry;
    u16 color;
    u8 r, g, b;
    s32 lum;
    s32 gray;
    s32 i;
    u32 offset;

    switch (modeNo) {
        case 0:
            MBCameraPosWarp(NULL, 0);
            break;

        case 1:
            for (i = 0; i < ARRAY_COUNT(D_80102DD8_shared_board); i++) {
                entry = &D_80102DD8_shared_board[i];
                if (entry->pixels == NULL) {
                    continue;
                }

                for (offset = 0; offset < BG_TEX_SIZE; offset += 2) {
                    color = BG_TEXEL(entry, offset);
                    r = (((color >> 11) & 0x1F) * 8) + 4;
                    g = (((color >>  6) & 0x1F) * 8) + 4;
                    b = (((color >>  1) & 0x1F) * 8) + 4;

                    lum = (r * 0.299f) + (g * 0.587f) + (b * 0.114f);
                    if (lum > 255) {
                        lum = 255;
                    }
                    lum = (lum >> 3) & 0x1F;
                    gray = (lum << 11) + (lum << 6) + (lum << 1);
                    BG_TEXEL(entry, offset) = gray;
                }
            }
            break;
    }
}

void func_800EA4CC_shared_board(void) {
    while (1) {
        HuPrcVSleep();
    }
}

static void MBMasuBmpCreate(s16 modeNo) {
    s32 *files;
    s32 i;

    D_80105260_shared_board = modeNo;

    switch (modeNo) {
        case 0:
        default:
            files = D_801012C8_shared_board;
            break;
        case 1:
            files = D_80101318_shared_board;
            break;
    }

    for (i = 0; i < SPACE_TYPES_TOTAL; i++) {
        if (files[i] != 0) {
            D_80105220_shared_board[i] = DataRead(files[i]);
        } else {
            D_80105220_shared_board[i] = NULL;
        }
    }
}

static void MBMasuBmpKill(void) {
    s32 i;

    for (i = 0; i < SPACE_TYPES_TOTAL; i++) {
        if (D_80105220_shared_board[i] != 0) {
            DataClose(D_80105220_shared_board[i]);
        }
        D_80105220_shared_board[i] = 0;
    }
}

void MBMasuInit(void) {
    s32 i;

    MBMasuBmpCreate(0);
    D_801012C0_shared_board = 0;
    D_801052B0_shared_board = 0;

    for (i = 0; i < 16; i++) {
        D_80105500_shared_board[i] = 0;
    }
}

void MBMasuArrowAngleAdd(f32 angle) {
    if (D_801052B0_shared_board != 8) {
        D_80105290_shared_board[D_801052B0_shared_board++] = angle;
    }
}

void MBMasuClose(void) {
    MBMasuBmpKill();
}

void MBMasuBmpChange(s16 modeNo) {
    MBMasuBmpKill();
    MBMasuBmpCreate(modeNo);
}

void MBMasuStarSet(s32 starNo, s16 spaceIdx) {
    D_80105540_shared_board[starNo] = spaceIdx;
}

extern u16 D_80105262_shared_board;
extern u8 (*D_801012C4_shared_board)[SPACES_MAX];
extern Gfx D_801013D8_shared_board[];
extern Addr D_101358;
extern Addr D_101398;
extern u8 D_80101308_shared_board[]; //u8 array that links space type to render type
void Hu3DMtxScaleApply(Mtx*, f32, f32, f32);
void HuMtxL2F(Mtx*, Mtx*);

// Draw the space pictures on the ground.
static void MBMasuDraw(Gfx **gfx, Mtx *mtx, s32 skipF) {
    Gfx **gfxPos = gfx;
    Mtx spaceMtx;
    Vec2f camPos;
    Mtx *camMtx;
    u8 *vtx;
    u8 *renderTbl;
    s32 flatF;
    u16 saved;
    SpaceData *space;
    s16 texSize;
    Mtx *dlMtx;
    s32 i, j;
    s32 arrowNum;

    camMtx = mtx;
    arrowNum = 0;
    if (!(skipF & 0xFF) && (D_80105262_shared_board != 0) && (D_801012C4_shared_board != 0)) {
        saved = HuProfGfxSampleStart(0xC8, 0xC8, 0xC8);
        gSPDisplayList((*gfxPos)++, D_801013D8_shared_board);
        Hu3DCamDisplayListSet(0, gfxPos);
        Hu3DCamScissorApply(0, gfxPos);
        MBCameraPos3DGet(&camPos);

        if ((D_80105260_shared_board == 0) || (texSize = 8, (D_80105260_shared_board != 1))) {
            texSize = 0x10;
            vtx = D_101358;
            renderTbl = D_80101308_shared_board;
            flatF = 0;
        } else {
            texSize = 8;
            vtx = D_101398;
            renderTbl = NULL;
            flatF = 1;
        }
        // iterate over all space types
        for (i = 0; i < SPACE_TYPES_TOTAL; i++) {
            if (D_80105220_shared_board[i] != 0) {
                if (flatF == 0) {
                    switch (renderTbl[i]) {
                        case 0:
                            gDPLoadTextureBlock((*gfxPos)++, D_80105220_shared_board[i] + 0x10, G_IM_FMT_RGBA, G_IM_SIZ_32b,
                                                32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                            break;
                        case 1:
                            // + 0x10 to skip image header data
                            gDPLoadTextureBlock((*gfxPos)++, D_80105220_shared_board[i] + 0x10, G_IM_FMT_RGBA, G_IM_SIZ_32b,
                                                16, 32, 0, G_TX_MIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                            break;
                        case 2:
                            gDPLoadTextureBlock((*gfxPos)++, D_80105220_shared_board[i] + 0x10, G_IM_FMT_RGBA, G_IM_SIZ_32b,
                                                16, 16, 0, G_TX_MIRROR | G_TX_WRAP, G_TX_MIRROR | G_TX_WRAP, 4, 4, G_TX_NOLOD, G_TX_NOLOD);
                            break;
                    }
                } else {
                    gDPLoadTextureBlock((*gfxPos)++, D_80105220_shared_board[i] + 0x10, G_IM_FMT_RGBA, G_IM_SIZ_32b,
                                        texSize, texSize, 0, G_TX_MIRROR | G_TX_WRAP, G_TX_MIRROR | G_TX_WRAP, 4, 4, G_TX_NOLOD, G_TX_NOLOD);
                }
                // read over a space types space array
                for (j = 0; j < gTotalSpaces; j++) {
                    s32 spaceId = D_801012C4_shared_board[i][j];
                    if (spaceId == 0xff) {
                        break;
                    }
                    space = MBMasuGet(spaceId);
                    HuMtxL2F(&spaceMtx, &camMtx[1]);
                    Hu3DMtxTransApply(&spaceMtx, space->coords.x, space->coords.y, space->coords.z);
                    if ((i == 0xD) && (arrowNum < D_801052B0_shared_board)) {
                        Hu3DMtxRotYApply(&spaceMtx, D_80105290_shared_board[arrowNum++]);
                    }
                    Hu3DMtxScaleApply(&spaceMtx, space->rot.x, 1.0f, space->rot.z);
                    dlMtx = &MTXBuf[MTXBufNum++];
                    HuMtxF2L(&spaceMtx, dlMtx);
                    gSPMatrix((*gfxPos)++, OS_K0_TO_PHYSICAL(dlMtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                    gSPVertex((*gfxPos)++, vtx, 4, 0);
                    gSP1Quadrangle((*gfxPos)++, 0, 1, 2, 3, 0);
                }
            }
        }

        HuProfGfxSampleEnd(saved);
    }
}

//TODO: how is this meant to be written?
u16 *func_800EAE00_shared_board(u16 *base, s32 offset) {
    return (u16 *)((u8 *)base + *(u16 *)((u8 *)base + offset));
}

// Read a board's space and chain data.
s32 MBMasuCreate(s32 dirId, s32 fileId) {
    f32 coords[3];
    LinkData* link;
    SpaceData* space;
    s16* spaceList;
    u16* data;
    s32 i;
    s32 j;
    u16* linkData;

    D_801012C0_shared_board = DataRead((dirId << 0x10) | (fileId << 0x10 >> 0x10));
    if (D_801012C0_shared_board != NULL) {
        D_80105278_shared_board = 0;
        D_8010527C_shared_board = 0;
        D_80105280_shared_board = 0;
        D_80105284_shared_board = 0;
        data = D_801012C0_shared_board;
        gTotalSpaces = data[0];
        mbMasuLinkNum = data[1];
        mbMasuData = HuMemMemoryAllocTemp(gTotalSpaces * 0x24);
        data = func_800EAE00_shared_board(D_801012C0_shared_board, 4);
        space = mbMasuData;
        for (i = 0; i < gTotalSpaces; i++) {
            space->unk_00 = 1;
            space->unk_02 = *data++;
            space->space_type = *data++;
            coords[0] = space->coords.x = (((f32*)data))[0] * 5.0f * MBBackMdlScaleGet();
            coords[1] = space->coords.y = (((f32*)data))[1] * 5.0f * MBBackMdlScaleGet();
            coords[2] = space->coords.z = (((f32*)data))[2] * 5.0f * MBBackMdlScaleGet();
            data += 6;
            space->rot.x = MBBackMdlScaleGet();
            space->rot.y = MBBackMdlScaleGet();
            space->rot.z = MBBackMdlScaleGet();
            space->event_list = NULL;
            space += 1;
        }
        (void)coords; // Suppress unused variable warning
        mbMasuLinkData = HuMemMemoryAllocTemp(mbMasuLinkNum * 8);
        linkData = func_800EAE00_shared_board(D_801012C0_shared_board, 6);
        link = mbMasuLinkData;
        for (i = 0; i < mbMasuLinkNum; i++) {
            data = func_800EAE00_shared_board(linkData, i * 2);
            link->chainIndicies = *data++;
            link->spaces = HuMemMemoryAllocTemp(((link->chainIndicies << 1)));
            spaceList = link->spaces;
            for (j = 0; j < link->chainIndicies; j++) {
                *spaceList++ = *data++;
            }
            link += 1;
        }
        DataClose(D_801012C0_shared_board);
        Hu3DLayerHookSet(1, &MBMasuDraw);
        D_80105262_shared_board = 1;
    }
    D_801054B6_shared_board = 0;
    D_801054F8_shared_board = 0;

    return 0;
}

void MBMasuKill(void) {
    LinkData* link;
    s32 i;

    if (D_801012C0_shared_board != NULL) {
        D_801012C0_shared_board = NULL;
        D_80105262_shared_board = 0;
        HuMemMemoryFreeTemp(mbMasuData);
        
        link = mbMasuLinkData;
        for (i = 0; i < mbMasuLinkNum; i++, link++) {
            HuMemMemoryFreeTemp(link->spaces);
        }
        
        HuMemMemoryFreeTemp(mbMasuLinkData);
        Hu3DLayerHookSet(1, NULL);
    }
    if (D_801012C4_shared_board != NULL) {
        HuMemMemoryFreeTemp(D_801012C4_shared_board);
        D_801012C4_shared_board = NULL;
    }
}

//file split?

SpaceData *MBMasuGet(s16 spaceIdx) {
    return &mbMasuData[spaceIdx];
}

s16 MBMasuLinkMasuIdGet(u16 linkIdx, u16 spaceIdx) {
    return mbMasuLinkData[linkIdx].spaces[spaceIdx];
}

s16 MBMasuLinkNumGet(u16 linkIdx) {
    return mbMasuLinkData[linkIdx].chainIndicies;
}

static s16 sMBMasuLinkIdxFind(s16 spaceIdx, s16 linkIdx) {
    s32 i;

    for (i = 0; i < MBMasuLinkNumGet(linkIdx); i++) {
        if (MBMasuLinkMasuIdGet(linkIdx, i) == spaceIdx) {
            return i;
        }
    }
    return -1;
}

// Find the chain and index holding a space.
void MBMasuLinkFind(s16 spaceIdx, s8 *chainOut, s8 *linkOut) {
    s32 chain;
    s32 link;

    for (chain = 0; chain < mbMasuLinkNum; chain++) {
        for (link = 0; link < MBMasuLinkNumGet(chain); link++) {
            if (MBMasuLinkMasuIdGet(chain, link) == spaceIdx) {
                *chainOut = chain;
                *linkOut = link;
                return;
            }
        }
    }
}

// Like the above, skipping the chain given in *linkNo.
s32 MBMasuLinkFindOther(s16 spaceIdx, s8 *linkNo, s8 *idxOut) {
    s16 idx;
    s32 i;

    for (i = 0; i < mbMasuLinkNum; i++) {
        if (*linkNo == i) {
            continue;
        }

        idx = sMBMasuLinkIdxFind(spaceIdx, i);
        if (idx != -1) {
            *linkNo = i;
            *idxOut = idx;
            return 0;
        }
    }
    return -1;
}

void MBPlayerStartMasuSet(void) {
    LinkData *chain;
    s16 *space;
    s16 i;
    s16 j;
    s16 k;

    chain = mbMasuLinkData;

    for (i = 0; i < mbMasuLinkNum; i++) {
        space = chain->spaces;

        for (j = 0; j < chain->chainIndicies; j++) {
            if (MBMasuGet(*space)->space_type == 0) {
                for (k = 0; k < 4; k++) {
                    MBMoveMasuSet(k, i, j);
                }
                return;
            }
            space++;
        }
        chain++;
    }

    for (k = 0; k < 4; k++) {
        MBMoveMasuSet(k, 0, 0);
    }
}

// Pick a space of the wanted types in a chain, at random.
s16 MBMasuLinkRandomGet(u16 typeMask, u16 linkIdx) {
    s32 spaceNum;
    s32 i;
    u8 count;

    spaceNum = MBMasuLinkNumGet(linkIdx);
    count = (rand8() % 30) + 1;
    
    for (i = 0;;) {
        if (D_80101468_shared_board[MBMasuGet(MBMasuLinkMasuIdGet(linkIdx, i))->space_type & 0xF] & typeMask) {
            if (--count == 0) {
                break;
            }
        }
        
        i++;
        if (i>= spaceNum) {
            i = 0;
        }
    }
    return i;
}

// Pick a random space for a hidden block, avoiding the excluded lists.
static s16 MBMasuBlockGet(u16 typeMask, u8 blockType) {
    u8 num;
    SpaceData *space;
    s32 i, j;
    num = 0;

    for (i = 0; i < gTotalSpaces; i++) {
        space = MBMasuGet(i);
        if (D_80101468_shared_board[space->space_type & 0xF] & typeMask) {
            num++;
        }
    }

    num -= D_801054F8_shared_board;
    if (blockType < 5) {
        num -= D_801054B6_shared_board;
    }

    num = MBRand(num);

    for (i = 0;; i = (++i < gTotalSpaces) ? i : 0) {
        space = MBMasuGet(i);
        for (j = 0; j < D_801054F8_shared_board; j++) {
            if (D_801054B8_shared_board[j] == i) {
                break;
            }
        }

        if (j == D_801054F8_shared_board) {
            if (blockType < 5) {
                for (j = 0; j < D_801054B6_shared_board; j++) {
                    if (D_801052B8_shared_board[j] == i) {
                        break;
                    }
                }
                if (j == D_801054B6_shared_board) {
                    if (D_80101468_shared_board[space->space_type & 0xF] & typeMask) {
                        if (num == 0) {
                            break;
                        }
                        num--;
                    }
                }
            } else {
                if (D_80101468_shared_board[space->space_type & 0xF] & typeMask) {
                    if (num == 0) {
                        break;
                    }
                    num--;
                }
            }
        }
    }

    return i;
}

void MBMasuTypeSet(s16 spaceIdx, s32 newSpaceType) {
    MBMasuGet(spaceIdx)->space_type = newSpaceType;
}

// unused, sets all space types in a link to a new type
void MBMasuLinkTypeReplace(u16 linkNo, u16 curSpaceType, u8 newSpaceType) {
    s32 linkSpaceCount;
    SpaceData *space;
    s32 i;

    linkSpaceCount = MBMasuLinkNumGet(linkNo);

    for (i = 0; i < linkSpaceCount; i++) {
        space = MBMasuGet(MBMasuLinkMasuIdGet(linkNo, i));
        if (space->space_type == curSpaceType) {
            space->space_type = newSpaceType;
        }
    }
}

static void sMBMasuPopProc(void) {
    SpaceData* space;
    f32 base;
    f32 scale;
    Process* proc =  HuPrcCurrentGet();

    space = MBMasuGet((s16)(s32)proc->user_data);
    base = space->rot.x;
    scale = base + 0.03f;
    if (D_801012C0_shared_board != 0) {
        while (1) {
            HuPrcVSleep();
            
            scale -= 0.005f;
            if (scale <= base) {
                scale = base;
            }
            
            space->rot.x = scale;
            space->rot.z = scale;
            if ((scale <= base) || (D_801012C0_shared_board == 0)) {
                break;
            }            
        }

    }
    omDelPrcObj(NULL);
}

// Make a space swell briefly.
void MBMasuPopStart(s16 spaceIdx) {
    omAddPrcObj(sMBMasuPopProc, 0xEF00, 0, 0)->user_data = (void *)(s32)spaceIdx;
}

static void MBMasuEventSet(s16 spaceIdx, void *list) {
    switch (spaceIdx) {
        case -2:
            D_80105278_shared_board = list;
            break;
        case -3:
            D_8010527C_shared_board = list;
            break;
        case -4:
            D_80105280_shared_board = list;
            break;
        case -5:
            D_80105284_shared_board = list;
            break;
        default:
            MBMasuGet(spaceIdx)->event_list = list;
            break;
    }
}

void MBMasuEventTblAdd(event_table_entry *tbl) {
    event_table_entry *entry;

    for (entry = tbl; entry->space_index != -1; entry++) {
        MBMasuEventSet(entry->space_index, entry->event_list);
    }
}

// Run the events of the given kind attached to a space.
s32 MBMasuEventCall(s16 spaceIdx, s16 type) {
    event_list_entry *entry;
    Process *proc;
    s16 prevSpace;
    s32 ret;

    if ((GwSystem.current_player_index == 4) && (type != 1)) {
        return 0;
    }

    switch (spaceIdx) {
        case -2: entry = D_80105278_shared_board; break;
        case -3: entry = D_8010527C_shared_board; break;
        case -4: entry = D_80105280_shared_board; break;
        case -5: entry = D_80105284_shared_board; break;
        default: entry = MBMasuGet(spaceIdx)->event_list;     break;
    }

    ret = 0;
    prevSpace = MBMasuCurGet();
    MBMasuCurSet(spaceIdx);

    if (entry != NULL) {
        while (entry->activation_type != 0) {
            if (entry->activation_type == type) {
                D_80105288_shared_board = 0;
                switch (entry->execution_type) {
                    case 1:
                        entry->event_fn();
                        break;
                    case 2:
                        proc = HuPrcCurrentGet();
                        HuPrcChildLink(proc, omAddPrcObj(entry->event_fn, 0x4800, 0, 0));
                        HuPrcChildWait();
                        break;
                }
                ret |= D_80105288_shared_board;
            }
            entry++;
        }
    }

    MBMasuCurSet(prevSpace);
    return ret;
}

// Set the value that the running event hands back.
void func_800EBCB0_shared_board(s32 result) {
    D_80105288_shared_board = result;
}

void MBMasuCurSet(s16 spaceIdx) {
    GwSystem.current_space_index = spaceIdx;
}

s16 MBMasuCurGet(void) {
    return GwSystem.current_space_index;
}

s16 MBMasuKakusiBlockGet(u8 blockType) {
    return MBMasuBlockGet((1 << SPACE_BLUE), blockType);
}

void MBMasuBlockTblExtSet(s16 *tbl) {
    s32 i;

    for (i = 0; *tbl != -1; i++) {
        D_801052B8_shared_board[i] = *tbl++;
    }
    
    D_801054B6_shared_board = i;
}

void MBMasuBlockTblSet(s16 *tbl) {
    s32 i;

    for (i = 0; *tbl != -1; i++) {
        D_801054B8_shared_board[i] = *tbl++;
    }
    
    D_801054F8_shared_board = i;
}

// Make a list of the spaces of each type.
void MBMasuTypeListCreate(void) {
    s32 num;
    s32 i, j;

    if (D_801012C4_shared_board != NULL) {
        HuMemMemoryFreeTemp(D_801012C4_shared_board);
    }

    D_801012C4_shared_board = HuMemMemoryAllocTemp(SPACE_TYPES_TOTAL * SPACES_MAX);

    for (i = 0; i < SPACE_TYPES_TOTAL; i++) {
        num = 0;

        for (j = 0; j < gTotalSpaces; j++) {
            if (MBMasuGet(j)->space_type == i) {
                D_801012C4_shared_board[i][num] = j;
                num++;
            }
        }

        D_801012C4_shared_board[i][num] = 0xFF;
        D_80105268_shared_board[i] = num;
    }
}

u8 MBMasuTypeListGet(s32 type, s32 idx) {
    return D_801012C4_shared_board[type][idx];
}

void MBMasuDispOn(void) {
    D_80105262_shared_board = 1;
}

void MBMasuDispOff(void) {
    D_80105262_shared_board = 0;
}
