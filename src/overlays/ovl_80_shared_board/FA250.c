// The board's pre-rendered background (HVQ-compressed tiles decoded on their own threads),
// the board camera, sprites placed at board positions, and the board spaces themselves.
// Spaces are grouped into chains ("links"); a position is a chain number and an index in it.

#include "common.h"
#include "mallocblock.h"
#include "1006F0.h"
#include "malloc.h"
#include "rom.h"
#include "FA250.h"
#include "EC3B0.h"
#include "101840.h"

#define BG_TEXEL(entry, off) (*(u16 *)((u8 *)(entry)->pixels + (off)))
#define BG_TEX_SIZE (64 * 48 * 2)

typedef struct Cam3DWork {
    Vec2f pos;
    f32 ofsX;
    f32 ofsY;
} Cam3DWork;

extern s32 mbBackFileAddr;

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

extern BackHeader* mbBackHeader;

typedef struct BackAnimList {
    /* 0x00 */ s32 num;
    /* 0x04 */ s32 *list;     // tile numbers
    /* 0x08 */ char pad08[4];
} BackAnimList; /* size = 0xC */

extern u16 mbBackStat;
extern OverlayBgEntry *mbBackTileGrid[6][6];
extern OverlayBgEntry mbBackTileTbl[36];
extern OverlayBgEntry mbBackTileDrawTbl[];
extern OSMesgQueue mbBackDmaMesgQ;
extern u16 mbMasuLinkNum;
extern u8 mbBackTPLvl;
extern s32 D_801012C8_shared_board[];
extern s32 D_80101318_shared_board[];
extern s32* mbBackFileOfsTbl;
extern u32 mbBackArcRomAddr;
extern s32 mbBackArcNum;
extern u32* mbBackTileOfsTbl;
extern f32 mbBackScale;
extern Vec2f mbCameraScreenPos;
extern f32 mbCameraZoom;
extern f32 mbBackScroll[];
extern void* D_80103480_shared_board;
extern OSThread mbBackDmaThread;
extern OSThread mbBackDecodeThread;
extern s32 mbBackThreadPri;
extern void* D_80104898_shared_board;
extern void* D_80104940_shared_board;
extern void* D_801049E8_shared_board;
extern s16 mbBackOfsX;
extern s16 mbBackOfsY;
extern s16 mbBackHalfW;
extern s16 mbBackHalfH;
extern Process* mbCameraZoomProc;
extern Process* mbBackScaleProc;
extern f32 mbCameraScrollDiv;
extern Vec mbBackCamPos;
extern Vec mbBackCamTarget;
extern Vec mbBackCamUp;
extern Vec mbBackScaleSize;
extern Vec mbCameraPos3D;
extern s32 D_80101268_shared_board;
extern u8 D_8010126C_shared_board;
extern Gfx D_80101270_shared_board[];
extern s32 mbBoardSprDispF;
extern Process* mbBoardSprProc;
extern f32 mbCameraSpeed;
extern void* mbMasuFileData;
extern s32 D_80105500_shared_board[];
extern s16 D_80105540_shared_board[];
extern s16 mbMasuBlockTblNum;
extern u8 mbMasuTypeBitTbl[];
extern s16 mbMasuBlockTblExtNum;
extern s16 mbMasuBlockExcludeTbl[];
extern s16 mbMasuBlockExcludeExtTbl[];
extern void* mbMasuEventList2;
extern void* mbMasuEventList3;
extern void* mbMasuEventList4;
extern void* mbMasuEventList5;
extern s32 mbMasuEventResultCur;
extern s32 mbBackNo;
extern s32* mbBackFileOfsTbl; //TODO: fix type
extern Vec mbBackStartPos;
extern f32 mbCameraFarZ;
extern f32 mbCameraNearZ;
extern s32 D_8010345C_shared_board;
extern u16 D_8010345E_shared_board;
extern s32 mbBackTileCacheNo;
extern BackAnimList *mbBackAnimListTbl;
extern u8* D_80102DCC_shared_board;
extern HvqFileHeader* mbBackFileHeader;
extern OSMesgQueue mbBackDecodeQueue;
extern OSMesgQueue mbBackDecodeMesgQ;
extern OSMesgQueue mbBackSyncQueue;
extern HvqHeader* mbBackHvqHeader;
extern MBBoardSpr mbBoardSprTbl[64];
extern s32 mbBoardSprNum;
extern s16 mbMasuBmpMode;
extern u8* mbMasuBmpTbl[]; //space form images
extern s32 mbMasuArrowAngleNum;
extern f32 mbMasuArrowAngleTbl[];
extern s16 MTXBufNum;
extern Mtx* MTXBuf;
extern u16 gTotalSpaces;
extern SpaceData* mbMasuData;
extern LinkData* mbMasuLinkData;
extern u8 mbMasuTypeNumTbl[];

static void sMBBackDraw(Gfx** gfx, s32 camNo, u8 skipF);
static s32 sMBBackTileSizeGet(u16 tileNo);
static void sMBBackScaleInit(void);
static void sMBCameraProcKill(void);
static void sMBCameraProc(void);

// Open the background picture archive at romAddr: read its entry count and offset table and
// allocate a work buffer.
void MBBackDataInit(u32 romAddr) {
    HuArchive* archive;
    s32* offsets;
    u32 size;

    mbBackArcRomAddr = romAddr;
    archive = HuMemMemoryAllocTemp(sizeof(HuArchive));
    dmaRead(romAddr, (u8*)archive, sizeof(HuArchive));
    mbBackArcNum = archive->count;
    HuMemMemoryFreeTemp(archive);
    size = mbBackArcNum * 4;
    offsets = HuMemMemoryAllocTemp(size);
    mbBackFileOfsTbl = offsets;
    dmaRead(romAddr + 4, (u8*)offsets, size);
    D_80102DCC_shared_board = HuMemMemoryAllocTemp(0x300); //TODO: hardcoded size
    mbBackHeader = NULL;
}

// Forget the loaded background header. Run when the board closes.
void MBBackStateInit(void) {
    mbBackHeader = NULL;
}

// Free the archive's offset table and work buffer, if open.
void MBBackClose(void) {
    if (mbBackFileOfsTbl != NULL) {
        HuMemMemoryFreeTemp(mbBackFileOfsTbl);
        mbBackFileOfsTbl = NULL;
        HuMemMemoryFreeTemp(D_80102DCC_shared_board);
    }
}

// Load a background's header and set up its tile tables.
void MBBackCreate(s32 backNo, s32 cameraF) {
    BackHeader* header;
    u32 size;
    HuArchive* archive;
    u32* offsets;

    mbBackNo = backNo;
    mbBackFileAddr = mbBackArcRomAddr + mbBackFileOfsTbl[backNo];
    archive = HuMemMemoryAllocTemp(sizeof(HuArchive));
    dmaRead((u32)mbBackFileAddr, (u8*)archive, sizeof(HuArchive));
    backNo = archive->count;
    HuMemMemoryFreeTemp(archive);
    backNo++;
    size = backNo * 4;
    offsets = HuMemMemoryAllocTemp(size);
    mbBackTileOfsTbl = offsets;
    dmaRead(mbBackFileAddr + 4, (u8*)offsets, size);
    header = HuMemMemoryAllocTemp(sizeof(BackHeader));
    mbBackHeader = header;
    dmaRead(mbBackFileAddr + mbBackTileOfsTbl[0], (u8*)&header->tileW, sizeof(BackHeader));
    mbBackStartPos.x = mbBackHeader->posX;
    mbBackStartPos.y = mbBackHeader->posY;
    mbBackStartPos.z = mbBackHeader->posZ;
    mbBackHeader->posX *= 5.0f;
    mbBackHeader->posY *= 5.0f;
    mbBackHeader->posZ *= 5.0f;
    mbBackHeader->targetX *= 5.0f;
    mbBackHeader->targetY *= 5.0f;
    mbBackHeader->targetZ *= 5.0f;
    mbBackFileHeader = HuMemMemoryAllocTemp(sMBBackTileSizeGet(0));
    dmaRead(mbBackFileAddr + mbBackTileOfsTbl[1], (u8 *)mbBackFileHeader, sMBBackTileSizeGet(0));
    mbBackOfsY = 0;
    mbBackOfsX = 0;
    mbBackHalfW = mbBackHeader->tileW * mbBackHeader->tilesX / 2;
    mbBackHalfH = mbBackHeader->tileH * mbBackHeader->tilesY / 2;
    mbBackStat = 1;
    Hu3DLayerHookSet(0, sMBBackDraw);
    MBBackDecodeStart();
    MBBackDecodeFast();
    if (cameraF != 0) {
        sMBBackScaleInit();
    }
    MBCameraScrollDivSet(1.0f);
    MBBackTPLvlSet(0xFF);
    MBCameraSpeedSet(-1.0f);
    mbCameraFarZ = 0.0f;
    mbCameraNearZ = 0.0f;
    MBCameraZoomSet(1.0f);
}

// Load background backNo and start its camera.
void MBBackLoad(s32 backNo) {
    MBBackCreate(backNo, 1);
}

// Free the loaded background: stop its drawing, the tile threads and the camera processes.
void MBBackKill(void) {
    if (mbBackTileOfsTbl != NULL) {
        HuMemMemoryFreeTemp(mbBackTileOfsTbl);
        mbBackTileOfsTbl = NULL;
        HuMemMemoryFreeTemp(mbBackHeader);
        HuMemMemoryFreeTemp(mbBackFileHeader);
        Hu3DLayerHookSet(0, 0);
        MBBackDecodeStop();
        sMBCameraProcKill();
    }
}

// Set the offset added to the view position when tiles are picked and drawn.
static void MBBackOffsetSet(s16 x, s16 y) {
    mbBackOfsX = x;
    mbBackOfsY = y;
}


// Largest board sprite x before it wraps, from the background's width and scale.
static f32 MBBackMaxXGet(void) {
    return ((mbBackHalfW - 160.0f) / mbBackScale) + 160.0f;
}

// The same from the background's height, used for wrapping board sprites along z.
static f32 MBBackMaxYGet(void) {
    return ((mbBackHalfH - 120.0f) / mbBackScale) + 120.0f;
}

// Keep a view position inside the picture. Returns which edges it hit.
static u16 MBBackPosClamp(Vec2f* pos, f32 scale) {
    s32 edges;

    edges = 0;
    if (pos->x <= (((-mbBackHalfW + 160.0f) / scale) + 160.0f)) {
        pos->x = ((-mbBackHalfW + 160.0f) / scale) + 160.0f;
        edges = 1;
    }
    if (((mbBackHalfW - 160.0f) / scale) + 160.0f + ((320.0f / scale) - (320.0f / (scale * mbCameraZoom))) <= pos->x) {
        pos->x = ((mbBackHalfW - 160.0f) / scale) + 160.0f + ((320.0f / scale) - (320.0f / (scale * mbCameraZoom)));
        edges |= 2;
    }
    if (pos->y <= ((-mbBackHalfH + 120.0f) / scale) + 120.0f) {
        pos->y = ((-mbBackHalfH + 120.0f) / scale) + 120.0f;
        edges |= 4;
    }
    if (((mbBackHalfH - 120.0f) / scale) + 120.0f + ((240.0f / scale) - (240.0f / (scale * mbCameraZoom))) <= pos->y) {
        pos->y = ((mbBackHalfH - 120.0f) / scale) + 120.0f + ((240.0f / scale) - (240.0f / (scale * mbCameraZoom)));
        edges |= 8;
    }
    return edges;
}

// Show or hide the background. Not called by any C code.
void MBBackDispSet(u16 onF) {
    if (onF) {
        mbBackStat = mbBackStat | 1;
    } else {
        mbBackStat = mbBackStat & ~1;
    }
}

// Thread: copy compressed tiles from ROM and pass them to the decoder.
static void sMBBackDmaThread(void) {
    OverlayBgEntry* entry;

    while (1) {
        osRecvMesg(&mbBackDmaMesgQ, (OSMesg*)&entry, 1);
        if (entry == NULL) {
            break;
        }
        dmaRead(entry->romAddr, (u8 *)entry->compressedData, entry->compressedSize);
        osSendMesg(&mbBackDecodeQueue, (OSMesg*)entry, 0);
    }

    osSendMesg(&mbBackSyncQueue, (void* )1, 0);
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
    hvqMpsDecodeStart1(mbBackFileHeader); //"HVQ-MPS 1.1"
    while (1) {
        osRecvMesg(&mbBackDecodeQueue, (void *)&entry, 1);
        if (entry != NULL) {
            header = entry->compressedData;
            mbBackHvqHeader = entry->compressedData;
            if (header->magic == ASCII_HVQS) {
                hvqMpsDecode1(&header->data.image, entry->pixels, 0x40, D_80102DCC_shared_board);
            } else {
                // 0x1800 size for decoded tile
                sMBBackLzDecode(mbBackHvqHeader->data.slide, (u8 *)entry->pixels, 0x1800);
            }
            osSendMesg(&mbBackDecodeMesgQ, entry, 0);
        } else {
            break;
        }
    }

    osSendMesg(&mbBackSyncQueue, (void *)2, 0);
    osDestroyThread(NULL);
}

// Make the message queues and start the tile decode and DMA threads.
static void sMBBackThreadCreate(void) {
    osCreateMesgQueue(&mbBackDmaMesgQ, &D_80103480_shared_board, 0x24);
    osCreateMesgQueue(&mbBackDecodeQueue, &D_80104898_shared_board, 0x24);
    osCreateMesgQueue(&mbBackDecodeMesgQ, &D_80104940_shared_board, 0x24);
    osCreateMesgQueue(&mbBackSyncQueue, &D_801049E8_shared_board, 2);
    mbBackThreadPri = 1;
    osCreateThread(&mbBackDecodeThread, 0x64, (void (*)(void*)) sMBBackDecodeThread, NULL, &mbBackDecodeQueue, 1);
    osStartThread(&mbBackDecodeThread);
    osCreateThread(&mbBackDmaThread, 0x65, (void*)sMBBackDmaThread, NULL, &mbBackDecodeThread, 4);
    osStartThread(&mbBackDmaThread);
}

// Ask for the decode thread to run at priority 3 (faster tile loading).
void MBBackDecodeFast(void) {
    mbBackThreadPri = 3;
}

// Ask for the decode thread to go back to priority 1.
void MBBackDecodeSlow(void) {
    mbBackThreadPri = 1;
}

// Apply the requested priority to the decode thread.
static void sMBBackDecodePriUpdate(void) {
    if (osGetThreadPri(&mbBackDecodeThread) != mbBackThreadPri) {
        osSetThreadPri(&mbBackDecodeThread, mbBackThreadPri);
    }
}

// Free the compressed data of every tile the decode thread has finished with.
static void sMBBackTileDataFree(void) {
    OverlayBgEntry* entry;

    while (1) {
        if (osRecvMesg(&mbBackDecodeMesgQ, (OSMesg*)&entry, 0) != 0) {
            break;
        }
        if (entry != NULL) {
            HuMemMemoryFreePerm(entry->compressedData);
            entry->compressedData = NULL;
        }
    }
}

// Tell both tile threads to stop, wait for them and free leftover compressed data.
static void sMBBackThreadKill(void) {
    s32 i;

    osJamMesg(&mbBackDmaMesgQ, NULL, OS_MESG_NOBLOCK);
    osJamMesg(&mbBackDecodeQueue, NULL, OS_MESG_NOBLOCK);

    MBBackDecodeFast();
    sMBBackDecodePriUpdate();

    osRecvMesg(&mbBackSyncQueue, NULL, OS_MESG_BLOCK);
    osRecvMesg(&mbBackSyncQueue, NULL, OS_MESG_BLOCK);

    for (i = 0; i < ARRAY_COUNT(mbBackTileTbl); i++) {
        OverlayBgEntry* entry = &mbBackTileTbl[i];
        if (entry->compressedData != NULL) {
            HuMemMemoryFreePerm(entry->compressedData);
            entry->compressedData = NULL;
        }
    }
}

// Empty the tile cache and allocate a pixel buffer for each entry.
static void sMBBackTileInit(void) {
    OverlayBgEntry* entry = mbBackTileTbl;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbBackTileTbl); i++, entry++) {
        entry->usedF = 0;
        entry->animNo = 0;
        entry->tileNo = -1;
        entry->pixels = HuMemAlloc(0x1800);
        entry->compressedData = NULL;
    }

    bzero(mbBackTileGrid, sizeof(mbBackTileGrid));
}

// Release cache entries not used last frame and not loading, and clear all used marks.
static void sMBBackTileUseReset(void) {
    OverlayBgEntry* entry = mbBackTileTbl;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbBackTileTbl); i++, entry++) {
        if ((entry->compressedData == NULL) && (entry->usedF == 0)) {
            entry->tileNo = -1;
        }
        entry->usedF = 0;
    }
}

// Empty the tile cache and free its pixel buffers.
static void sMBBackTileClose(void) {
    OverlayBgEntry* entry = mbBackTileTbl;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbBackTileTbl); i++, entry++) {
        entry->usedF = 0;
        entry->tileNo = -1;

        if (entry->pixels != NULL) {
            HuMemFree(entry->pixels);
            entry->pixels = NULL;
        }
    }
}

// Set up the tile cache and threads and turn background drawing on.
void MBBackDecodeStart(void) {
    sMBBackTileInit();
    sMBBackThreadCreate();
    mbBackStat |= 4;
}

// Stop the threads, free the tile cache and turn background drawing off.
void MBBackDecodeStop(void) {
    sMBBackThreadKill();
    sMBBackTileClose();
    mbBackStat &= ~4;
}

// Turn background drawing off but leave the threads running. Not called by any C code.
void MBBackDecodeOff(void) {
    mbBackStat &= ~4;
}

// Model scale stored with the background, or 1 if none is loaded.
f32 MBBackMdlScaleGet(void) {
    if (mbBackHeader == NULL) {
        return 1.0f;
    } else {
        return mbBackHeader->mdlScale;
    }
}

// Archive number of the tile at column x, row y. Rows are stored bottom up, numbers start at 1.
static u16 sMBBackTileNoGet(s32 x, s32 y) {
    return ((((mbBackHeader->tilesY - y) - 1) * mbBackHeader->tilesX) + x + 1);
}

// Size in bytes of one tile's data, from the offset table.
static s32 sMBBackTileSizeGet(u16 tileNo) {
    tileNo++;
    return mbBackTileOfsTbl[(tileNo + 1)] - mbBackTileOfsTbl[(tileNo + 0)];
}

// ROM address of one tile's data.
static s32 sMBBackTileRomGet(u16 tileNo) {
    tileNo++;
    return mbBackFileAddr + mbBackTileOfsTbl[(tileNo)];
}

// Find a tile in the cache or queue it for loading.
static OverlayBgEntry *sMBBackTileGet(u16 tileNo) {
    OverlayBgEntry *entry;
    OverlayBgEntry *slot;
    u16 bank;
    s32 i;
    s32 size;

    slot = NULL;
    entry = mbBackTileTbl;
    bank = 0;

    if (D_8010345C_shared_board != 0) {
        for (i = 0; i < mbBackAnimListTbl[mbBackTileCacheNo].num - 1; i++) {
            if (tileNo == mbBackAnimListTbl[mbBackTileCacheNo].list[i]) {
                bank = D_8010345C_shared_board;
            }
        }
    }

    for (i = 0; i < 36; i++, entry++) {
        if (entry->tileNo == -1) {
            slot = entry;
        } else if (entry->tileNo == tileNo) {
            if (entry->animNo == bank) {
                entry->usedF = 1;
                return entry;
            }
        }
    }

    if (slot != NULL) {
        slot->usedF = 1;
        slot->tileNo = tileNo;
        slot->animNo = bank;
        slot->romAddr = sMBBackTileRomGet(tileNo);
        size = sMBBackTileSizeGet(tileNo);
        slot->compressedSize = size;
        slot->compressedData = HuMemMemoryAllocPerm(size);
        osSendMesg(&mbBackDmaMesgQ, slot, OS_MESG_NOBLOCK);
    }
    return slot;
}

// Request the 6 x 6 tiles around the view.
static void sMBBackTileUpdate(void) {
    s32 tileX;
    s32 tileY;
    s32 x;
    s32 y;

    tileY = (s32)(((f32)((mbBackHalfH + mbBackOfsY) - 0x78) -
                   ((240.0f - (240.0f / mbCameraZoom)) / 2.0f)) / 48.0f);

    for (y = 0; y < 6; y++, tileY++) {
        tileX = (s32)(((f32)((mbBackHalfW + mbBackOfsX) - 0xA0) -
                       ((320.0f - (320.0f / mbCameraZoom)) / 2.0f)) / 64.0f);

        for (x = 0; x < 6; x++, tileX++) {
            if ((tileX < 0) || (tileY < 0) ||
                (tileX >= mbBackHeader->tilesX) ||
                (tileY >= mbBackHeader->tilesY)) {
                mbBackTileGrid[x][y] = NULL;
            } else {
                mbBackTileGrid[x][y] =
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

// Draw one 64 by 48 tile as two rectangles, scaled by the zoom and mirrored if the flip flag is
// set.
static void sMBBackTileDraw(Gfx** gfx, u16* pixels, s16 x, s16 y, s16 yOfs) {
    f32 posX;
    f32 posY;

    posX = ((f32) x + (mbBackScroll[0] / 4.0f)) - (f32) (s32) (mbBackScroll[0] / 4.0f);
    posY = ((f32) y + (mbBackScroll[1] / 4.0f)) - (f32) (s32) (mbBackScroll[1] / 4.0f);
    HuGfxLoadBlock(gfx, pixels, 0, 2, 0x40, 0x20, 0, 0, 0x40, 0x20, 0, 1, 1, 6, 5, 0, 0);
    if (!(mbBackStat & 0x10)) {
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
    if (!(mbBackStat & 0x10)) {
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

// Draw hook run every frame: free finished data, request the tiles in view and draw the 6 by 6
// grid, with fade, invert and blended tiles.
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

    if (skipF || !(mbBackStat & 4)) {
        return;
    }

    sMBBackTileDataFree();
    if (!(mbBackStat & 1)) {
        return;
    }

    sMBBackTileUseReset();
    saved = HuProfGfxSampleStart(0xC8, 0, 0);
    sMBBackTileUpdate();
    HuProfGfxSampleEnd(saved);

    ofsY = ((mbBackHalfH + mbBackOfsY) - 120) % 48;
    ofsX = ((mbBackHalfW + mbBackOfsX) - 160) % 64;

    tileY = (s32)(((f32)(((mbBackHalfH + mbBackOfsY)) - 120) - ((240.0f - (240.0f / mbCameraZoom)) / 2.0f)) / 48.0f) - ((((mbBackHalfH + mbBackOfsY)) - 120) / 48);
    tileX = (s32)(((f32)(((mbBackHalfW + mbBackOfsX)) - 160) - ((320.0f - (320.0f / mbCameraZoom)) / 2.0f)) / 64.0f) - ((((mbBackHalfW + mbBackOfsX)) - 160) / 64);

    gSPDisplayList((*gfx)++, D_80101270_shared_board);
    gDPSetEnvColor((*gfx)++, 0xFF, 0xFF, 0xFF, mbBackTPLvl);

    if (mbBackTPLvl < 0xFF) {
        if (mbBackStat & 8) {
            gDPSetCombineLERP((*gfx)++, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, ENVIRONMENT, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, ENVIRONMENT);
        } else {
            gDPSetCombineLERP((*gfx)++, 0, 0, 0, TEXEL0, 0, 0, 0, ENVIRONMENT, 0, 0, 0, TEXEL0, 0, 0, 0, ENVIRONMENT);
        }
        gDPSetRenderMode((*gfx)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    } else {
        if (mbBackStat & 8) {
            gDPSetCombineLERP((*gfx)++, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, TEXEL0, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, TEXEL0);
        }

        gDPSetRenderMode((*gfx)++, G_RM_AA_SUB_SURF, G_RM_AA_SUB_SURF2);
    }

    for (row = 0; row < 6; row++) {
        for (col = 0; col < 6; col++) {
            bgEntry = mbBackTileGrid[col][row];
            if (bgEntry == NULL) {
                continue;
            }

            if (D_80101268_shared_board != 0 && D_8010126C_shared_board == 0xFF) {
                for (i = 0; i < (mbBackAnimListTbl->num - 1) && i < 0x24; i++) {
                    if (bgEntry->tileNo == mbBackTileDrawTbl[i].tileNo) {
                        break;
                    }
                }
                if (i != (mbBackAnimListTbl->num - 1) && i != 0x24) {
                    bgEntry = &mbBackTileDrawTbl[i];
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
                for (i = 0; i < (mbBackAnimListTbl->num - 1) && i < 0x24; i++) {
                    if (bgEntry->tileNo == mbBackTileDrawTbl[i].tileNo) {
                        break;
                    }
                }
                if (i != (mbBackAnimListTbl->num - 1) && i != 0x24) {
                    bgEntry = &mbBackTileDrawTbl[i];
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

                    gDPSetEnvColor((*gfx)++, 0xFF, 0xFF, 0xFF, mbBackTPLvl);
                    gDPSetCombineMode((*gfx)++, G_CC_DECALRGBA, G_CC_DECALRGBA);
                    gDPSetRenderMode((*gfx)++, G_RM_AA_SUB_SURF, G_RM_AA_SUB_SURF2);
                }
            }
        }
    }

    sMBBackDecodePriUpdate();
}

// The current background zoom.
f32 MBCameraZoomGet(void) {
    return mbCameraZoom;
}

// Set the background zoom at once.
void MBCameraZoomSet(f32 zoom) {
    mbCameraZoom = zoom;
}

// Ease the zoom to its target, a quarter of the gap per frame (at least 0.005), then end.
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
    mbCameraZoomProc = NULL;
    omDelPrcObj(NULL);
}

// Start easing the zoom to a value, replacing any zoom in progress.
Process* MBCameraZoomMotStart(f32 zoom) {
    f32* data;

    if (mbCameraZoomProc != NULL) {
        omDelPrcObj(mbCameraZoomProc);
    }
    mbCameraZoomProc = omAddPrcObj(sMBCameraZoomProc, 1U, 0, 0x40);

    data = HuMemMemoryAlloc(mbCameraZoomProc->heap, 0x10);
    mbCameraZoomProc->user_data = data;
    *data = zoom;
    return mbCameraZoomProc;
}

// Move the zoom to its target in five equal steps, then end.
static void sMBCameraZoomStepProc(void) {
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
    mbCameraZoomProc = NULL;
    omDelPrcObj(NULL);
}

// Like MBCameraZoomMotStart but in five equal steps. Not called by any C code.
Process* MBCameraZoomStepStart(f32 zoom) {
    Process* proc;
    f32* data;

    if (mbCameraZoomProc != NULL) {
        omDelPrcObj(mbCameraZoomProc);
    }

    proc = omAddPrcObj(sMBCameraZoomStepProc, 1, 0, 0x40);
    mbCameraZoomProc = proc;
    data = HuMemMemoryAlloc(proc->heap, 0x10);
    mbCameraZoomProc->user_data = data;
    *data = zoom;
    return mbCameraZoomProc;
}

// Take scale and camera settings from the background header and start the camera process.
static void sMBBackScaleInit(void) {
    Process* proc;
    f32 scaleY;
    f32 scaleX;

    scaleY = (f32) (mbBackHeader->tileH * mbBackHeader->tilesY) / 240.0f;
    mbBackScale = scaleY;
    scaleX = (f32) (mbBackHeader->tileW * mbBackHeader->tilesX) / 320.0f;
    if (scaleY < scaleX) {
        mbBackScale = scaleX;
    }
    mbBackCamPos.x = mbBackHeader->posX;
    mbBackCamPos.y = mbBackHeader->posY;
    mbBackCamPos.z = mbBackHeader->posZ;
    mbBackCamTarget.x = mbBackHeader->targetX;
    mbBackCamTarget.y = mbBackHeader->targetY;
    mbBackCamTarget.z = mbBackHeader->targetZ;
    mbBackCamUp.x = mbBackHeader->upX;
    mbBackCamUp.y = mbBackHeader->upY;
    mbBackCamUp.z = mbBackHeader->upZ;
    mbBackScaleSize.x = (mbBackScale * 640.0f);
    mbBackScaleSize.y = (mbBackScale * 480.0f);
    mbBackScaleSize.z = 511.0f;
    mbBackScroll[0] = 640.0f;
    mbBackScroll[1] = 480.0f;
    mbCameraScreenPos.x = 159.5f;
    mbCameraScreenPos.y = 119.5f;
    mbCameraScrollDiv = 1.0f;
    proc = omAddPrcObj(sMBCameraProc, 0x1001, 0, 0);
    mbBackScaleProc = proc;
    omPrcSetStatBit(proc, 0x80);
    mbCameraZoomProc = 0;
    Hu3DCamSetPerspective(0, mbBackHeader->fov, 10.0f, 200.0f);
    Hu3DCamSetPositionOrientation(0, &mbBackCamPos, &mbBackCamTarget, &mbBackCamUp);
    Hu3DCamUpdateMtx(0);
}

// Stop the camera process and any zoom process.
void MBCameraProcKill(void) {
    if (mbBackScaleProc != NULL) {
        omDelPrcObj(mbBackScaleProc);
        mbBackScaleProc = NULL;
    }
    if (mbCameraZoomProc != NULL) {
        omDelPrcObj(mbCameraZoomProc);
        mbCameraZoomProc = NULL;
    }
}

// Stop the camera processes. Called by MBBackKill.
static void sMBCameraProcKill(void) {
    MBCameraProcKill();
}

// Override the board camera's near and far planes. Zero for either means automatic.
void MBCameraNearFarSet(f32 nearZ, f32 farZ) {
    mbCameraNearZ = nearZ;
    mbCameraFarZ = farZ;
}

// Every frame: set up the camera and scroll the view toward its target.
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
        camDist = HuVecDistance(&mbBackCamPos, &mbBackCamTarget);
        farZ = mbCameraFarZ;
        if ((farZ == 0.0f) || (nearZ = mbCameraNearZ, (nearZ == 0.0f))) {
            farZ = camDist + 1000.0f;
            nearZ = farZ - 2000.0f;
        }
        if (nearZ < 10.0f) {
            nearZ = 10.0f;
        }
        Hu3DCamSetPerspective(0, mbBackHeader->fov, nearZ, farZ);
        Hu3DCamSetPositionOrientation(0, &mbBackCamPos, &mbBackCamTarget, &mbBackCamUp);
        Hu3DCamUpdateMtx(0);

        move.x = ((((mbCameraScreenPos.x - 160.0f) * mbBackScale * -4.0f) + 640.0f) - mbBackScroll[0]) / mbCameraScrollDiv;
        move.y = ((((mbCameraScreenPos.y - 120.0f) * mbBackScale * -4.0f) + 480.0f) - mbBackScroll[1]) / mbCameraScrollDiv;
        move.z = 0.0f;

        dist = HuVecGetLength3F(&move) / 4.0f;

        if (dist <= 1.0f) {
            mbBackStat &= 0xFFFD;
            mbBackScroll[0] = ((mbCameraScreenPos.x - 160.0f) * mbBackScale * -4.0f) + 640.0f;
            mbBackScroll[1] = ((mbCameraScreenPos.y - 120.0f) * mbBackScale * -4.0f) + 480.0f;
        } else {
            mbBackStat |= 2;
            if ((mbCameraSpeed >= 0.0f) && (mbCameraSpeed < dist)) {
                MBVecNormalize(&move);
                HuVecMulScalar(&move, mbCameraSpeed * 4.0f, &move);
            }
            mbBackScroll[0] += move.x;
            mbBackScroll[1] = mbBackScroll[1] + move.y;
        }

        ofs[0] = mbBackScroll[0] / 4.0f;
        ofs[1] = mbBackScroll[1] / 4.0f;

        viewPos.x = mbBackScroll[0] * mbCameraZoom;
        viewPos.y = mbBackScroll[1] * mbCameraZoom;
        viewPos.z = 511.5f;

        viewScale.x = mbBackScale * 640.0f * mbCameraZoom;
        viewScale.y = mbBackScale * 480.0f * mbCameraZoom;
        viewScale.z = 511.0f;

        CameraViewportSet(0, &viewScale, &viewPos);
        MBBackOffsetSet(-ofs[0] + 0xA0, -ofs[1] + 0x78);
        HuPrcVSleep();
    }
}

// Set the scroll divisor: each frame the view covers 1/div of the way to its target.
void MBCameraScrollDivSet(f32 div) {
    mbCameraScrollDiv = div;
}

// The current scroll divisor.
f32 MBCameraScrollDivGet(void) {
    return mbCameraScrollDiv;
}

// Aim the view at a board position.
u16 MBCameraPos3DSet(Vec *pos) {
    Vec aim;
    f32 halfW;
    f32 halfH;
    Vec2f* screen;
    
    mbCameraPos3D.x = pos->x;
    mbCameraPos3D.y = pos->y;
    mbCameraPos3D.z = pos->z;

    HuVecCopyXYZ(&aim, pos->x, pos->y + 10.0f, pos->z);
    Hu3DCam3DToScreen(0, &aim, &mbCameraScreenPos);

    screen = &mbCameraScreenPos;

    halfW = 320.0f / (2.0f * mbBackScale);
    screen->x += halfW - (halfW / mbCameraZoom);

    halfH = 240.0f / (2.0f * mbBackScale);
    mbCameraScreenPos.y += halfH - (halfH / mbCameraZoom);

    return MBBackPosClamp(&mbCameraScreenPos, mbBackScale);
}

// Set the view target from a background position, kept inside the picture. Returns the edges hit.
u16 MBCameraPos2DSet(Vec2f* pos) {
    mbCameraScreenPos.x = pos->x / mbBackScale + 160.0f;
    mbCameraScreenPos.y = pos->y / mbBackScale + 120.0f;
    return MBBackPosClamp(&mbCameraScreenPos, mbBackScale);
}

// Read the view target back in the units MBCameraPos2DSet takes.
void MBCameraPos3DGet(Vec2f* pos) {
    pos->x = (mbCameraScreenPos.x - 160.0f) * mbBackScale;
    pos->y = (mbCameraScreenPos.y - 120.0f) * mbBackScale;
}

// Read where the view is now (it may still be scrolling), in the same units.
void MBCameraPos2DGet(Vec2f *pos) {
    pos->x = -((mbBackScroll[0] / 4.0f) - 160.0f);
    pos->y = -((mbBackScroll[1] / 4.0f) - 120.0f);
}

// Screen position of a board position.
void MBCamera3Dto2D(Vec* pos, f32* screenPos) {
    Cam3DWork work;
    f32 halfH;
    f32 halfW;
    f32 div;

    Hu3DCam3DToScreen(0, pos, &work.pos);
    div = 2.0f * mbBackScale;
    halfW = 320.0f / div;
    work.pos.x = (halfW - (halfW / mbCameraZoom)) + work.pos.x;
    halfH = 240.0f / div;
    work.pos.y =  (halfH - (halfH / mbCameraZoom)) + work.pos.y;
    work.pos.x = ((work.pos.x - 160.0f) * mbBackScale) + 160.0f;
    work.pos.y = ((work.pos.y - 120.0f) * mbBackScale) + 120.0f;
    work.ofsX = (mbBackScroll[0] / 4.0f) - 160.0f;
    work.ofsY = (mbBackScroll[1] / 4.0f) - 120.0f;
    screenPos[0] = work.pos.x + work.ofsX;
    screenPos[1] = work.pos.y + work.ofsY;
}

// Set the background's opacity, 0xFF for solid.
void MBBackTPLvlSet(u8 tpLvl) {
    mbBackTPLvl = tpLvl;
}

// Draw the background with inverted colors, or normally. Not called by any C code.
void MBBackInvertSet(s16 onF) {
    if (onF) {
        mbBackStat |= 8;
    } else {
        mbBackStat &= ~8;
    }
}

// Draw the background mirrored left to right, or normally. Not called by any C code.
void MBBackFlipSet(s16 onF) {
    if (onF) {
        mbBackStat |= 0x10;
    } else {
        mbBackStat &= ~0x10;
    }
}

// Limit how far the view scrolls per frame; a negative value means no limit.
void MBCameraSpeedSet(f32 speed) {
    mbCameraSpeed = speed;
}

// The current scroll speed limit.
f32 MBCameraSpeedGet(void) {
    return mbCameraSpeed;
}

// Nonzero while the view is still scrolling, zero once it has stopped.
s32 MBCameraStopCheck(void) {
    return mbBackStat & 2;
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


// Open the game's background archive (hvq_data). Not called by any C code.
void MBBackHvqDataInit(void) {
    MBBackDataInit((u32)hvq_data_ROM_START);
}

// Load another background and stop its camera process. Not called by any C code.
void MBBackChange(s32 backNo) {
    MBBackCreate(backNo, 1);
    omDelPrcObj(mbBackScaleProc);
    mbBackScaleProc = NULL;
}

// Public form of MBBackOffsetSet; the opening uses it to shake the view.
void MBCameraOffsetSet(s16 x, s16 y) {
    MBBackOffsetSet(x, y);
}

// Set the view target from a background position without clamping. Not called by any C code.
void MBCameraScrPosSet(s16 x, s16 y) {
    mbCameraScreenPos.x = (x / mbBackScale) + 160.0f;
    mbCameraScreenPos.y = (y / mbBackScale) + 120.0f;
}


// Draw each board sprite at its position, moving it and wrapping at the edges.
static void sMBBoardSprMain(void) {
    MBBoardSpr *spr;
    f32 screenPos[2];
    f32 maxX, maxY;
    f32 x, y;
    s32 i;

    while (TRUE) {
        for (i = 0; i < ARRAY_COUNT(mbBoardSprTbl); i++) {
            spr = &mbBoardSprTbl[i];

            if (!(spr->flags & 1)) {
                continue;
            }

            MBCamera3Dto2D(&spr->pos, screenPos);

            if (spr->parallax != 0) {
                HuSprPosSet(spr->sprGrp, 0, (mbBackScroll[0] / (f32)spr->parallax) + screenPos[0], (mbBackScroll[1] / (f32)spr->parallax) + screenPos[1]);
            } else {
                HuSprPosSet(spr->sprGrp, 0, screenPos[0], screenPos[1]);
            }
            
            HuSprAlphaSet(spr->sprGrp, 0, spr->tpLvl);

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

            if (mbBoardSprDispF != 0) {
                HuSprAttrReset(spr->sprGrp, 0, 0x8000);
            } else {
                HuSprAttrSet(spr->sprGrp, 0, 0x8000);
            }
        }
        HuPrcVSleep();
    }
}

// Mark all board sprite slots as free. Run at board setup.
void MBBoardSprInit(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbBoardSprTbl); i++) {
        mbBoardSprTbl[i].flags = 0;
    }

    mbBoardSprNum = 0;
}

// Make a sprite from a data file at a board position. Returns its index.
s32 MBBoardSprCreate(s32 file, Vec *pos) {
    MBBoardSpr *spr;
    Process *proc;
    void *data;
    s32 count;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbBoardSprTbl); i++) {
        spr = &mbBoardSprTbl[i];
        if (spr->flags & 1) {
            continue;
        }
    
        spr->flags = 1;
        spr->tpLvl = 0x100;
        spr->parallax = 0;
    
        HuVecCopy3F(&spr->pos, pos);
        HuVecCopyXYZ(&spr->vel, 0, 0, 0);
    
        spr->sprGrp = HuSprGrpCreate(1, 0);
    
        data = DataRead(file);
        spr->anim = HuSprResRead(data);
        DataClose(data);
    
        HuSprResSet(spr->sprGrp, 0, spr->anim, 0);
        HuSprAnmModeSet(spr->sprGrp, 0, 1);
        HuSprPriSet(spr->sprGrp, 0, 0x8000);
        HuSprAttrSet(spr->sprGrp, 0, 0x9000);
        HuSprScissorSet(spr->sprGrp, 0, 0x10, 0xC, 0x130, 0xE4);
    
        if (mbBoardSprNum == 0) {
            proc = omAddPrcObj(sMBBoardSprMain, 0x1001, 0, 0);
            mbBoardSprProc = proc;
            omPrcSetStatBit(proc, 0x80);
        }
        
        mbBoardSprNum++;
        return i;
    }
    return -1;
}

// Make another board sprite that shares sprite srcNo's picture. Returns its slot, or -1. Not
// called by any C code.
s32 MBBoardSprLinkCreate(s32 srcNo, Vec *pos) {
    MBBoardSpr *spr;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbBoardSprTbl); i++) {
        spr = &mbBoardSprTbl[i];
        if (spr->flags & 1) {
            continue;
        }

        spr->flags = 3;
        spr->tpLvl = 0x100;
        spr->parallax = 0;

        HuVecCopy3F(&spr->pos, pos);
        HuVecCopyXYZ(&spr->vel, 0, 0, 0);

        spr->sprGrp = HuSprGrpCreate(1, 0);

        HuSprResSet(spr->sprGrp, 0,
                            mbBoardSprTbl[srcNo].anim, 0);
        HuSprAnmModeSet(spr->sprGrp, 0, 1);
        HuSprPriSet(spr->sprGrp, 0, 0x8000);
        HuSprAttrSet(spr->sprGrp, 0, 0x9000);
        HuSprScissorSet(spr->sprGrp, 0, 0x10, 0xC, 0x130, 0xE4);

        mbBoardSprNum++;
        return i;
    }
    return -1;
}

// Delete one board sprite (keeping a shared picture); the last one also ends the sprite process.
static void sMBBoardSprKill(s32 sprNo) {
    MBBoardSpr* spr = &mbBoardSprTbl[sprNo];

    if (spr->flags & 1) {
        if (!(spr->flags & 2)) {
            HuSprKill(spr->anim);
        }
        HuSprGrpKill(spr->sprGrp);
        spr->flags = 0;
        mbBoardSprNum--;
        if (mbBoardSprNum == 0) {
            omDelPrcObj(mbBoardSprProc);
            mbBoardSprProc = NULL;
        }
    }
}

// Delete every board sprite. Run when the board closes.
void MBBoardSprKillAll(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbBoardSprTbl); i++) {
        sMBBoardSprKill(i);
    }
}

// Make a board sprite also move by the scroll divided by div; 0 turns this off. Not called by any
// C code.
void MBBoardSprParallaxSet(s32 sprNo, s8 div) {
    mbBoardSprTbl[sprNo].parallax = div;
}

// Set a board sprite's opacity, 0x100 for solid. Not called by any C code.
void MBBoardSprTPLvlSet(s32 sprNo, s16 tpLvl) {
    mbBoardSprTbl[sprNo].tpLvl = tpLvl;
}

// Set a board sprite's color. Not called by any C code.
void MBBoardSprColorSet(s32 sprNo, RGB* color) {
    HuSprColorSet(mbBoardSprTbl[sprNo].sprGrp, 0, color->r, color->g, color->b);
}

// Set how a board sprite moves each frame. Not called by any C code.
void MBBoardSprVelSet(s32 sprNo, Vec* vel) {
    HuVecCopy3F(&mbBoardSprTbl[sprNo].vel, vel);
}

// Turn the space sprite flag on. Used by the pause menu and the full map.
void MBMasuSprDispOn(void) {
    mbBoardSprDispF = 1;
}

// Turn the space sprite flag off.
void MBMasuSprDispOff(void) {
    mbBoardSprDispF = 0;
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
            for (i = 0; i < ARRAY_COUNT(mbBackTileTbl); i++) {
                entry = &mbBackTileTbl[i];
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

// Sleep forever. Not called by any C code.
void func_800EA4CC_shared_board(void) {
    while (1) {
        HuPrcVSleep();
    }
}

// Load the picture of each space type from set 0 or set 1.
static void MBMasuBmpCreate(s16 modeNo) {
    s32 *files;
    s32 i;

    mbMasuBmpMode = modeNo;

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
            mbMasuBmpTbl[i] = DataRead(files[i]);
        } else {
            mbMasuBmpTbl[i] = NULL;
        }
    }
}

// Free the space type pictures.
static void MBMasuBmpKill(void) {
    s32 i;

    for (i = 0; i < SPACE_TYPES_TOTAL; i++) {
        if (mbMasuBmpTbl[i] != 0) {
            DataClose(mbMasuBmpTbl[i]);
        }
        mbMasuBmpTbl[i] = 0;
    }
}

// Set up the board spaces: load picture set 0 and clear the path, arrow and other state.
void MBMasuInit(void) {
    s32 i;

    MBMasuBmpCreate(0);
    mbMasuFileData = 0;
    mbMasuArrowAngleNum = 0;

    for (i = 0; i < 16; i++) {
        D_80105500_shared_board[i] = 0;
    }
}

// Add one direction to the list of arrow angles, up to eight.
void MBMasuArrowAngleAdd(f32 angle) {
    if (mbMasuArrowAngleNum != 8) {
        mbMasuArrowAngleTbl[mbMasuArrowAngleNum++] = angle;
    }
}

// Free the space type pictures when the board closes.
void MBMasuClose(void) {
    MBMasuBmpKill();
}

// Switch to the other set of space pictures.
void MBMasuBmpChange(s16 modeNo) {
    MBMasuBmpKill();
    MBMasuBmpCreate(modeNo);
}

// Record the space where star number starNo can appear.
void MBMasuStarSet(s32 starNo, s16 spaceIdx) {
    D_80105540_shared_board[starNo] = spaceIdx;
}

extern u16 mbMasuDispF;
extern u8 (*mbMasuTypeList)[SPACES_MAX];
extern Gfx mbMasuDrawDL[];
extern Addr D_101358;
extern Addr D_101398;
extern u8 mbMasuRenderTypeTbl[]; //u8 array that links space type to render type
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
    if (!(skipF & 0xFF) && (mbMasuDispF != 0) && (mbMasuTypeList != 0)) {
        saved = HuProfGfxSampleStart(0xC8, 0xC8, 0xC8);
        gSPDisplayList((*gfxPos)++, mbMasuDrawDL);
        Hu3DCamDisplayListSet(0, gfxPos);
        Hu3DCamScissorApply(0, gfxPos);
        MBCameraPos3DGet(&camPos);

        if ((mbMasuBmpMode == 0) || (texSize = 8, (mbMasuBmpMode != 1))) {
            texSize = 0x10;
            vtx = D_101358;
            renderTbl = mbMasuRenderTypeTbl;
            flatF = 0;
        } else {
            texSize = 8;
            vtx = D_101398;
            renderTbl = NULL;
            flatF = 1;
        }
        // iterate over all space types
        for (i = 0; i < SPACE_TYPES_TOTAL; i++) {
            if (mbMasuBmpTbl[i] != 0) {
                if (flatF == 0) {
                    switch (renderTbl[i]) {
                        case 0:
                            gDPLoadTextureBlock((*gfxPos)++, mbMasuBmpTbl[i] + 0x10, G_IM_FMT_RGBA, G_IM_SIZ_32b,
                                                32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                            break;
                        case 1:
                            // + 0x10 to skip image header data
                            gDPLoadTextureBlock((*gfxPos)++, mbMasuBmpTbl[i] + 0x10, G_IM_FMT_RGBA, G_IM_SIZ_32b,
                                                16, 32, 0, G_TX_MIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 4, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                            break;
                        case 2:
                            gDPLoadTextureBlock((*gfxPos)++, mbMasuBmpTbl[i] + 0x10, G_IM_FMT_RGBA, G_IM_SIZ_32b,
                                                16, 16, 0, G_TX_MIRROR | G_TX_WRAP, G_TX_MIRROR | G_TX_WRAP, 4, 4, G_TX_NOLOD, G_TX_NOLOD);
                            break;
                    }
                } else {
                    gDPLoadTextureBlock((*gfxPos)++, mbMasuBmpTbl[i] + 0x10, G_IM_FMT_RGBA, G_IM_SIZ_32b,
                                        texSize, texSize, 0, G_TX_MIRROR | G_TX_WRAP, G_TX_MIRROR | G_TX_WRAP, 4, 4, G_TX_NOLOD, G_TX_NOLOD);
                }
                // read over a space types space array
                for (j = 0; j < gTotalSpaces; j++) {
                    s32 spaceId = mbMasuTypeList[i][j];
                    if (spaceId == 0xff) {
                        break;
                    }
                    space = MBMasuGet(spaceId);
                    HuMtxL2F(&spaceMtx, &camMtx[1]);
                    Hu3DMtxTransApply(&spaceMtx, space->coords.x, space->coords.y, space->coords.z);
                    if ((i == 0xD) && (arrowNum < mbMasuArrowAngleNum)) {
                        Hu3DMtxRotYApply(&spaceMtx, mbMasuArrowAngleTbl[arrowNum++]);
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
u16 *MBMasuDataPtrGet(u16 *base, s32 offset) {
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

    mbMasuFileData = DataRead((dirId << 0x10) | (fileId << 0x10 >> 0x10));
    if (mbMasuFileData != NULL) {
        mbMasuEventList2 = 0;
        mbMasuEventList3 = 0;
        mbMasuEventList4 = 0;
        mbMasuEventList5 = 0;
        data = mbMasuFileData;
        gTotalSpaces = data[0];
        mbMasuLinkNum = data[1];
        mbMasuData = HuMemMemoryAllocTemp(gTotalSpaces * 0x24);
        data = MBMasuDataPtrGet(mbMasuFileData, 4);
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
        linkData = MBMasuDataPtrGet(mbMasuFileData, 6);
        link = mbMasuLinkData;
        for (i = 0; i < mbMasuLinkNum; i++) {
            data = MBMasuDataPtrGet(linkData, i * 2);
            link->chainIndicies = *data++;
            link->spaces = HuMemMemoryAllocTemp(((link->chainIndicies << 1)));
            spaceList = link->spaces;
            for (j = 0; j < link->chainIndicies; j++) {
                *spaceList++ = *data++;
            }
            link += 1;
        }
        DataClose(mbMasuFileData);
        Hu3DLayerHookSet(1, &MBMasuDraw);
        mbMasuDispF = 1;
    }
    mbMasuBlockTblExtNum = 0;
    mbMasuBlockTblNum = 0;

    return 0;
}

// Free the board's space and path data, remove the space draw hook and free the type lists.
void MBMasuKill(void) {
    LinkData* link;
    s32 i;

    if (mbMasuFileData != NULL) {
        mbMasuFileData = NULL;
        mbMasuDispF = 0;
        HuMemMemoryFreeTemp(mbMasuData);
        
        link = mbMasuLinkData;
        for (i = 0; i < mbMasuLinkNum; i++, link++) {
            HuMemMemoryFreeTemp(link->spaces);
        }
        
        HuMemMemoryFreeTemp(mbMasuLinkData);
        Hu3DLayerHookSet(1, NULL);
    }
    if (mbMasuTypeList != NULL) {
        HuMemMemoryFreeTemp(mbMasuTypeList);
        mbMasuTypeList = NULL;
    }
}

//file split?

SpaceData *MBMasuGet(s16 spaceIdx) {
    return &mbMasuData[spaceIdx];
}

// Space number at position spaceIdx of path linkIdx.
s16 MBMasuLinkMasuIdGet(u16 linkIdx, u16 spaceIdx) {
    return mbMasuLinkData[linkIdx].spaces[spaceIdx];
}

// Number of spaces in path linkIdx.
s16 MBMasuLinkNumGet(u16 linkIdx) {
    return mbMasuLinkData[linkIdx].chainIndicies;
}

// Position of a space within a path, or -1 if it is not on it.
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

// Put all four players on the first space of type 0, or at the start of path 0 if there is none.
// Not called by any C code.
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
        if (mbMasuTypeBitTbl[MBMasuGet(MBMasuLinkMasuIdGet(linkIdx, i))->space_type & 0xF] & typeMask) {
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
        if (mbMasuTypeBitTbl[space->space_type & 0xF] & typeMask) {
            num++;
        }
    }

    num -= mbMasuBlockTblNum;
    if (blockType < 5) {
        num -= mbMasuBlockTblExtNum;
    }

    num = MBRand(num);

    for (i = 0;; i = (++i < gTotalSpaces) ? i : 0) {
        space = MBMasuGet(i);
        for (j = 0; j < mbMasuBlockTblNum; j++) {
            if (mbMasuBlockExcludeTbl[j] == i) {
                break;
            }
        }

        if (j == mbMasuBlockTblNum) {
            if (blockType < 5) {
                for (j = 0; j < mbMasuBlockTblExtNum; j++) {
                    if (mbMasuBlockExcludeExtTbl[j] == i) {
                        break;
                    }
                }
                if (j == mbMasuBlockTblExtNum) {
                    if (mbMasuTypeBitTbl[space->space_type & 0xF] & typeMask) {
                        if (num == 0) {
                            break;
                        }
                        num--;
                    }
                }
            } else {
                if (mbMasuTypeBitTbl[space->space_type & 0xF] & typeMask) {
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

// Change a space's type.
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

// Enlarge a space by 0.03, shrink it back over a few frames, then end.
static void sMBMasuPopProc(void) {
    SpaceData* space;
    f32 base;
    f32 scale;
    Process* proc =  HuPrcCurrentGet();

    space = MBMasuGet((s16)(s32)proc->user_data);
    base = space->rot.x;
    scale = base + 0.03f;
    if (mbMasuFileData != 0) {
        while (1) {
            HuPrcVSleep();
            
            scale -= 0.005f;
            if (scale <= base) {
                scale = base;
            }
            
            space->rot.x = scale;
            space->rot.z = scale;
            if ((scale <= base) || (mbMasuFileData == 0)) {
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

// Attach an event list to a space; numbers -2 to -5 set four board-wide lists instead.
static void MBMasuEventSet(s16 spaceIdx, void *list) {
    switch (spaceIdx) {
        case -2:
            mbMasuEventList2 = list;
            break;
        case -3:
            mbMasuEventList3 = list;
            break;
        case -4:
            mbMasuEventList4 = list;
            break;
        case -5:
            mbMasuEventList5 = list;
            break;
        default:
            MBMasuGet(spaceIdx)->event_list = list;
            break;
    }
}

// Attach every entry of a board's event table, up to the entry with space -1.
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
        case -2: entry = mbMasuEventList2; break;
        case -3: entry = mbMasuEventList3; break;
        case -4: entry = mbMasuEventList4; break;
        case -5: entry = mbMasuEventList5; break;
        default: entry = MBMasuGet(spaceIdx)->event_list;     break;
    }

    ret = 0;
    prevSpace = MBMasuCurGet();
    MBMasuCurSet(spaceIdx);

    if (entry != NULL) {
        while (entry->activation_type != 0) {
            if (entry->activation_type == type) {
                mbMasuEventResultCur = 0;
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
                ret |= mbMasuEventResultCur;
            }
            entry++;
        }
    }

    MBMasuCurSet(prevSpace);
    return ret;
}

// Set the value that the running event hands back.
void MBMasuEventResultSet(s32 result) {
    mbMasuEventResultCur = result;
}

// Set the current space.
void MBMasuCurSet(s16 spaceIdx) {
    GwSystem.current_space_index = spaceIdx;
}

// The current space.
s16 MBMasuCurGet(void) {
    return GwSystem.current_space_index;
}

// Pick a random blue space for a hidden block.
s16 MBMasuKakusiBlockGet(u8 blockType) {
    return MBMasuBlockGet((1 << SPACE_BLUE), blockType);
}

// Set the spaces that block types below 5 must also avoid. The list ends with -1.
void MBMasuBlockTblExtSet(s16 *tbl) {
    s32 i;

    for (i = 0; *tbl != -1; i++) {
        mbMasuBlockExcludeExtTbl[i] = *tbl++;
    }
    
    mbMasuBlockTblExtNum = i;
}

// Set the spaces that no hidden block may use. The list ends with -1.
void MBMasuBlockTblSet(s16 *tbl) {
    s32 i;

    for (i = 0; *tbl != -1; i++) {
        mbMasuBlockExcludeTbl[i] = *tbl++;
    }
    
    mbMasuBlockTblNum = i;
}

// Make a list of the spaces of each type.
void MBMasuTypeListCreate(void) {
    s32 num;
    s32 i, j;

    if (mbMasuTypeList != NULL) {
        HuMemMemoryFreeTemp(mbMasuTypeList);
    }

    mbMasuTypeList = HuMemMemoryAllocTemp(SPACE_TYPES_TOTAL * SPACES_MAX);

    for (i = 0; i < SPACE_TYPES_TOTAL; i++) {
        num = 0;

        for (j = 0; j < gTotalSpaces; j++) {
            if (MBMasuGet(j)->space_type == i) {
                mbMasuTypeList[i][num] = j;
                num++;
            }
        }

        mbMasuTypeList[i][num] = 0xFF;
        mbMasuTypeNumTbl[i] = num;
    }
}

// Entry idx of the list of spaces of one type; 0xFF marks the end. Not called by any C code.
u8 MBMasuTypeListGet(s32 type, s32 idx) {
    return mbMasuTypeList[type][idx];
}

// Turn drawing of the spaces on.
void MBMasuDispOn(void) {
    mbMasuDispF = 1;
}

// Turn drawing of the spaces off.
void MBMasuDispOff(void) {
    mbMasuDispF = 0;
}
