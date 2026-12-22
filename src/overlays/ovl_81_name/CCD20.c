#include "common.h"
#include "rom.h"
#include "ovl_81.h"
#include "mallocblock.h"

typedef struct UnkModelStruct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
} UnkModelStruct; //sizeof 0x3C

extern f32 mbdBackSubPixel[2];
extern u8 mbdBackFadeAlpha;
extern f32 mbdCameraZoom;
extern f32 mbdCameraScale;
extern f32 mbdCameraSpeed; // Camera speed
extern u32 mbdBackRomAddr;
extern s32 mbdBackFileNum;
extern u32 mbdBackFileAddr;
extern s32* mbdBackFileOfsTbl;
extern u32* mbdBackTileOfsTbl;
extern UnkModelStruct* mbdBackModelWork;
extern f32 mbdCameraRangeZ;
extern f32 mbdCameraRangeX;
extern u8* mbdBackFrameBuf;
extern u16 mbdBackDirtyF;
extern s16 mbdBackTileX;
extern s16 mbdBackTileY;
extern s16 mbdBackImageHalfW;
extern s16 mbdBackImageHalfH;
extern HvqFileHeader* mbdBackFileHeader;
extern Vec mbdBackCamBase;
extern s32 mbdStatusWork;
extern OSMesgQueue mbdBackDmaQueue;
extern OSMesgQueue mbdBackDecodeQueue;
extern OSMesgQueue mbdBackSyncQueue;
extern HvqHeader* mbdBackHvqHeader;
extern OSMesgQueue mbdBackDoneQueue;
extern void* mbdBackDmaMesg;
extern void* mbdBackDecodeMesg;
extern void* mbdBackDoneMesg;
extern void* mbdBackSyncMesg;
extern OSPri mbdBackThreadPri;
extern OSThread mbdBackDecodeThread;
extern OSThread mbdBackDmaThread;
extern OverlayBgEntry mbdBackTiles[50];
extern OverlayBgEntry *mbdBackTileGrid[6][6];
extern u32 mbdBackFrameCnt;
extern Gfx mbdBackSetupDL[];
extern Process* mbdBackScaleProc2;
extern Vec mbdBackCamOfs1;
extern Vec mbdBackCamOfs2;
extern Vec mbdBackCamOfs3;
extern Vec mbdBackCamRight;
extern Vec2f mbdBackScreenCenter;
extern f32 mbdCameraZoomSpeed;
extern Process* mbdBackScaleProc1;
extern UnkBoard7 mbdBackDrawList[64];
extern s32 mbdBackDrawReq;
extern s32 mbdBackDrawNum;
extern Process* mbdBackDrawProc;
extern Object* mbdBoardSprModels[16];

static s32 sMBDBackTileSizeGet(u16);
void sMBDBackDraw(Gfx** arg0, s32 arg1, u8 arg2);
static void sMBDBackScaleInit(void);
static void sMBDCameraProcKill(void);
void sMBDCameraProc(void);
static void MBDBoardSprModelClear(void);
static void sMBDBoardSprModelKillAllWrap(void);

// Read the table of the board background archive.
void MBDBackArchiveInit(Addr arg0) {
    HuArchive* temp_v0;
    s32* temp_v0_2;
    u32 temp_s0;

    mbdBackRomAddr = (u32)arg0;
    temp_v0 = HuMemMemoryAllocTemp(sizeof(HuArchive));
    dmaRead((u32)arg0, (u8*)temp_v0, sizeof(HuArchive));
    mbdBackFileNum = temp_v0->count;
    HuMemMemoryFreeTemp(temp_v0);
    temp_s0 = mbdBackFileNum * 4;
    temp_v0_2 = HuMemMemoryAllocTemp(temp_s0);
    mbdBackFileOfsTbl = temp_v0_2;
    dmaRead((u32)(arg0 + 4), (u8*)temp_v0_2, temp_s0);
    mbdBackFrameBuf = HuMemMemoryAllocTemp(0x300);
    mbdBackModelWork = NULL;
}

// Reset the background state.
void MBDBackStateInit(void) {
    mbdBackModelWork = NULL;
}

// Shut the background system down.
void MBDBackClose(void) {
    if (mbdBackFileOfsTbl != NULL) {
        HuMemMemoryFreeTemp(mbdBackFileOfsTbl);
        mbdBackFileOfsTbl = NULL;
        HuMemMemoryFreeTemp(mbdBackFrameBuf);
    }
}

// Load a background's header and set up its tile tables.
void MBDBackCreate(s32 arg0, s32 arg1) {
    UnkModelStruct* temp_v0_3;
    u32 temp_s0;
    HuArchive* temp_v0;
    u32* temp_v0_2;

    mbdStatusWork = arg0;
    mbdBackFileAddr = mbdBackRomAddr + mbdBackFileOfsTbl[arg0];
    temp_v0 = HuMemMemoryAllocTemp(sizeof(HuArchive));
    dmaRead(mbdBackFileAddr, (u8*)temp_v0, sizeof(HuArchive));
    arg0 = temp_v0->count;
    HuMemMemoryFreeTemp(temp_v0);
    arg0++;
    temp_s0 = arg0 * 4;
    temp_v0_2 = HuMemMemoryAllocTemp(temp_s0);
    mbdBackTileOfsTbl = temp_v0_2;
    dmaRead(mbdBackFileAddr + 4, (u8*)temp_v0_2, temp_s0);
    temp_v0_3 = HuMemMemoryAllocTemp(sizeof(UnkModelStruct));
    mbdBackModelWork = temp_v0_3;
    dmaRead(mbdBackFileAddr + mbdBackTileOfsTbl[0], (u8*)&temp_v0_3->unk0, sizeof(UnkModelStruct));
    mbdBackCamBase.x = mbdBackModelWork->unk18;
    mbdBackCamBase.y = mbdBackModelWork->unk1C;
    mbdBackCamBase.z = mbdBackModelWork->unk20;
    mbdBackModelWork->unk18 *= 5.0f;
    mbdBackModelWork->unk1C *= 5.0f;
    mbdBackModelWork->unk20 *= 5.0f;
    mbdBackModelWork->unk24 *= 5.0f;
    mbdBackModelWork->unk28 *= 5.0f;
    mbdBackModelWork->unk2C *= 5.0f;
    mbdBackFileHeader = HuMemMemoryAllocTemp(sMBDBackTileSizeGet(0));
    dmaRead(mbdBackFileAddr + mbdBackTileOfsTbl[1], (u8 *)mbdBackFileHeader, sMBDBackTileSizeGet(0));
    mbdBackTileY = 0;
    mbdBackTileX = 0;
    mbdBackImageHalfW = mbdBackModelWork->unk0 * mbdBackModelWork->unk8 / 2;
    mbdBackImageHalfH = mbdBackModelWork->unk4 * mbdBackModelWork->unkC / 2;
    mbdBackDirtyF = 1;
    Hu3DLayerHookSet(0, sMBDBackDraw);
    MBDBackDecodeStart();
    MBDBackTileReqAll();
    if (arg1 != 0) {
        sMBDBackScaleInit();
    }
    MBDCameraZoomSpeedSet(1.0f);
    MBDBackTPLvlSet(0xFF);
    MBDCameraSpeedSet(-1.0f);
    mbdCameraRangeZ = 0.0f;
    mbdCameraRangeX = 0.0f;
    MBDCameraZoomSet(1.0f);
}

// Load one board background.
void MBDBackLoad(s32 arg0) {
    MBDBackCreate(arg0, 1);
}

// Free the loaded background.
void MBDBackKill(void) {
    if (mbdBackTileOfsTbl != NULL) {
        HuMemMemoryFreeTemp(mbdBackTileOfsTbl);
        mbdBackTileOfsTbl = NULL;
        HuMemMemoryFreeTemp(mbdBackModelWork);
        HuMemMemoryFreeTemp(mbdBackFileHeader);
        Hu3DLayerHookSet(0, 0);
        MBDBackDecodeStop();
        sMBDCameraProcKill();
    }
}

// Set the background offset.
static void MBDBackOffsetSet(s16 arg0, s16 arg1) {
    mbdBackTileX = arg0;
    mbdBackTileY = arg1;
}

// Get the left edge of the scroll range.
static f32 MBDBackMinXGet(void) {
    return ((-mbdBackImageHalfW + 160.0f) / mbdCameraScale) + 160.0f;
}

// Get the right edge of the scroll range.
static f32 MBDBackMaxXGet(void) {
    return ((mbdBackImageHalfW - 160.0f) / mbdCameraScale) + 160.0f;
}

// Get the top edge of the scroll range.
static f32 MBDBackMinYGet(void) {
    return ((-mbdBackImageHalfH + 120.0f) / mbdCameraScale) + 120.0f;
}

// Get the bottom edge of the scroll range.
static f32 MBDBackMaxYGet(void) {
    return ((mbdBackImageHalfH - 120.0f) / mbdCameraScale) + 120.0f;
}

// Keep a view position inside the picture. Returns which edges it hit.
static u16 MBDBackPosClamp(Vec2f* arg0, f32 arg1) {
    u16 var_v1;

    var_v1 = 0;
    if (arg0->x <= (((-mbdBackImageHalfW + 160.0f) / arg1) + 160.0f)) {
        arg0->x = ((-mbdBackImageHalfW + 160.0f) / arg1) + 160.0f;
        var_v1 = 1;
    }
    if (((mbdBackImageHalfW - 160.0f) / arg1) + 160.0f + ((320.0f / arg1) - (320.0f / (arg1 * mbdCameraZoom))) <= arg0->x) {
        arg0->x = ((mbdBackImageHalfW - 160.0f) / arg1) + 160.0f + ((320.0f / arg1) - (320.0f / (arg1 * mbdCameraZoom)));
        var_v1 |= 2;
    }
    if (arg0->y <= ((-mbdBackImageHalfH + 120.0f) / arg1) + 120.0f) {
        arg0->y = ((-mbdBackImageHalfH + 120.0f) / arg1) + 120.0f;
        var_v1 |= 4;
    }
    if (((mbdBackImageHalfH - 120.0f) / arg1) + 120.0f + ((240.0f / arg1) - (240.0f / (arg1 * mbdCameraZoom))) <= arg0->y) {
        arg0->y = ((mbdBackImageHalfH - 120.0f) / arg1) + 120.0f + ((240.0f / arg1) - (240.0f / (arg1 * mbdCameraZoom)));
        var_v1 |= 8;
    }
    return var_v1;
}

// Turn background drawing on or off.
void MBDBackDispSet(u16 arg0) {
    if (arg0) {
        mbdBackDirtyF = mbdBackDirtyF | 1;
    } else {
        mbdBackDirtyF = mbdBackDirtyF & ~1;
    }
}

// Thread: copy compressed tiles from ROM and pass them to the decoder.
static void sMBDBackDmaThread(void) {
    OverlayBgEntry* sp10;

    while (1) {
        osRecvMesg(&mbdBackDmaQueue, (OSMesg)&sp10, OS_MESG_BLOCK);
        if (sp10 == NULL) {
            break;
        }
        dmaRead(sp10->romAddr, (u8 *)sp10->compressedData, sp10->compressedSize);
        osSendMesg(&mbdBackDecodeQueue, (OSMesg)sp10, OS_MESG_NOBLOCK);
    }

    osSendMesg(&mbdBackSyncQueue, (OSMesg)1, OS_MESG_NOBLOCK);
    osDestroyThread(NULL);
}

#define SlideReadUint(buffer, src)    \
    do {                              \
        (buffer) = ((*src++) << 24);  \
        (buffer) += ((*src++) << 16); \
        (buffer) += ((*src++) << 8);  \
        (buffer) += (*src++);         \
    } while (0)

// Decompress LZ data.
static void sMBDBackLzDecode(u8 *input, u8 *output, s32 compressedSize) {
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

// Decode a board image tile into RGBA5551 pixels.
static void sMBDBackDecodeThread(void) {
    OverlayBgEntry *sp10;
    HvqHeader *temp_a0;

    hvqMpsInit1(0xFF);
    hvqMpsDecodeStart1(mbdBackFileHeader); //"HVQ-MPS 1.1"
    while (1) {
        osRecvMesg(&mbdBackDecodeQueue, (OSMesg)&sp10, OS_MESG_BLOCK);
        if (sp10 != NULL) {
            temp_a0 = sp10->compressedData;
            mbdBackHvqHeader = sp10->compressedData;
            if (temp_a0->magic == ASCII_HVQS) {
                hvqMpsDecode1(&temp_a0->data.image, sp10->pixels, 0x40, mbdBackFrameBuf);
            } else {
                // 0x1800 size for decoded tile
                sMBDBackLzDecode(mbdBackHvqHeader->data.slide, (u8 *)sp10->pixels, 0x1800);
            }
            osSendMesg(&mbdBackDoneQueue, (OSMesg)sp10, OS_MESG_NOBLOCK);
        } else {
            break;
        }
    }

    osSendMesg(&mbdBackSyncQueue, (OSMesg)2, OS_MESG_NOBLOCK);
    osDestroyThread(NULL);
}

// Create the background loading and decoding threads.
static void sMBDBackThreadCreate(void) {
    osCreateMesgQueue(&mbdBackDmaQueue, &mbdBackDmaMesg, 50);
    osCreateMesgQueue(&mbdBackDecodeQueue, &mbdBackDecodeMesg, 50);
    osCreateMesgQueue(&mbdBackDoneQueue, &mbdBackDoneMesg, 50);
    osCreateMesgQueue(&mbdBackSyncQueue, &mbdBackSyncMesg, 2);
    mbdBackThreadPri = 1;
    osCreateThread(&mbdBackDecodeThread, 0x64, (void (*)(void*))sMBDBackDecodeThread, NULL, &mbdBackDecodeQueue, mbdBackThreadPri);
    osStartThread(&mbdBackDecodeThread);
    osCreateThread(&mbdBackDmaThread, 0x65, (void (*)(void*))sMBDBackDmaThread, NULL, &mbdBackDecodeThread, 4);
    osStartThread(&mbdBackDmaThread);
}

// Decode tiles at a higher thread priority.
void MBDBackTileReqAll(void) {
    mbdBackThreadPri = 3;
}

// Decode tiles at a lower thread priority.
void MBDBackTileReqOne(void) {
    mbdBackThreadPri = 1;
}

// Apply the decode thread priority.
static void sMBDBackDecodePriUpdate(void) {
    if (osGetThreadPri(&mbdBackDecodeThread) != mbdBackThreadPri) {
        osSetThreadPri(&mbdBackDecodeThread, mbdBackThreadPri);
    }
}

// Free tile data that is no longer used.
static void sMBDBackTileDataFree(void) {
    OverlayBgEntry* sp10;

    while (1) {
        if (osRecvMesg(&mbdBackDoneQueue, (OSMesg)&sp10, 0) != OS_MESG_NOBLOCK) {
            break;
        }
        if (sp10 != NULL) {
            HuMemMemoryFreePerm(sp10->compressedData);
            sp10->compressedData = NULL;
        }
    }
}

// Stop the background threads.
static void sMBDBackThreadKill(void) {
    s32 i;

    osJamMesg(&mbdBackDmaQueue, NULL, OS_MESG_NOBLOCK);
    osJamMesg(&mbdBackDecodeQueue, NULL, OS_MESG_NOBLOCK);

    MBDBackTileReqAll();
    sMBDBackDecodePriUpdate();

    osRecvMesg(&mbdBackSyncQueue, NULL, OS_MESG_BLOCK);
    osRecvMesg(&mbdBackSyncQueue, NULL, OS_MESG_BLOCK);

    for (i = 0; i < ARRAY_COUNT(mbdBackTiles); i++) {
        OverlayBgEntry* temp = &mbdBackTiles[i];
        if (temp->compressedData != NULL) {
            HuMemMemoryFreePerm(temp->compressedData);
            temp->compressedData = NULL;
        }
    }
}

// Reset the tile cache.
static void sMBDBackTileInit(void) {
    OverlayBgEntry* var_s0 = mbdBackTiles;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbdBackTiles); i++, var_s0++) {
        var_s0->unk0 = 0;
        var_s0->unk2 = -1;
        var_s0->pixels = HuMemAlloc(0x1800);
        var_s0->compressedData = NULL;
    }

    bzero(mbdBackTileGrid, sizeof(mbdBackTileGrid));
}

// Mark all cached tiles as unused.
static void sMBDBackTileUseReset(void) {
    OverlayBgEntry* var_v1 = mbdBackTiles;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbdBackTiles); i++, var_v1++) {
        if ((var_v1->compressedData == NULL) && (var_v1->unk0 == 0)) {
            var_v1->unk2 = -1;
        }
        var_v1->unk0 = 0;
    }
}

// Free the tile cache.
static void sMBDBackTileClose(void) {
    OverlayBgEntry* var_s0 = mbdBackTiles;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbdBackTiles); i++, var_s0++) {
        var_s0->unk0 = 0;
        var_s0->unk2 = -1;

        if (var_s0->pixels != NULL) {
            HuMemFree(var_s0->pixels);
            var_s0->pixels = NULL;
        }
    }
}

// Resume background decoding.
void MBDBackDecodeStart(void) {
    sMBDBackTileInit();
    sMBDBackThreadCreate();
    mbdBackDirtyF |= 4;
}

// Pause background decoding.
void MBDBackDecodeStop(void) {
    sMBDBackThreadKill();
    sMBDBackTileClose();
    mbdBackDirtyF &= ~4;
}

// Turn background decoding off.
void MBDBackDecodeOff(void) {
    mbdBackDirtyF &= ~4;
}

// Get the scale models need to match the background.
f32 MBDBackMdlScaleGet(void) {
    if (mbdBackModelWork == NULL) {
        return 1.0f;
    } else {
        return mbdBackModelWork->unk14;
    }
}

// Get the number of the tile at a column and row.
static u16 sMBDBackTileNoGet(s32 arg0, s32 arg1) {
    return ((((mbdBackModelWork->unkC - arg1) - 1) * mbdBackModelWork->unk8) + arg0 + 1);
}

// Get the size of a tile in the archive.
static s32 sMBDBackTileSizeGet(u16 arg0) {
    arg0++;
    return mbdBackTileOfsTbl[(arg0 + 1)] - mbdBackTileOfsTbl[(arg0 + 0)];
}

// Get the ROM address of a tile.
static s32 sMBDBackTileRomGet(u16 arg0) {
    arg0++;
    return mbdBackFileAddr + mbdBackTileOfsTbl[(arg0)];
}

// Find a tile in the cache or queue it for loading.
OverlayBgEntry *sMBDBackTileGet(u16 arg0) {
    OverlayBgEntry *entry;
    OverlayBgEntry *slot;
    s32 i;
    s32 size;

    slot = NULL;
    entry = mbdBackTiles;

    for (i = 0; i < ARRAY_COUNT(mbdBackTiles); i++, entry++) {
        if (entry->unk2 == -1) {
            slot = entry;
        } else if (entry->unk2 == arg0) {
            entry->unk0 = 1;
            return entry;
        }
    }

    if (slot != NULL) {
        slot->unk0 = 1;
        slot->unk2 = arg0;
        slot->romAddr = sMBDBackTileRomGet(arg0);
        size = sMBDBackTileSizeGet(arg0);
        slot->compressedSize = size;
        slot->compressedData = HuMemMemoryAllocPerm(size);
        osSendMesg(&mbdBackDmaQueue, slot, OS_MESG_NOBLOCK);
    }
    return slot;
}

// Request the 8 x 6 tiles around the view.
static void sMBDBackTileUpdate(void) {
    s32 tileX;
    s32 tileY;
    s32 x;
    s32 y;

    tileY = (s32)(((f32)((mbdBackImageHalfH + mbdBackTileY) - 0x78) -
                   ((240.0f - (240.0f / mbdCameraZoom)) / 2.0f)) / 48.0f);

    for (y = 0; y < 6; y++, tileY++) {
        tileX = (s32)(((f32)((mbdBackImageHalfW + mbdBackTileX) - 0xA0) -
                       ((320.0f - (320.0f / mbdCameraZoom)) / 2.0f)) / 64.0f);

        for (x = 0; x < 6; x++, tileX++) {
            if ((tileX < 0) || (tileY < 0) ||
                (tileX >= mbdBackModelWork->unk8) ||
                (tileY >= mbdBackModelWork->unkC)) {
                mbdBackTileGrid[x][y] = NULL;
            } else {
                mbdBackTileGrid[x][y] =
                    sMBDBackTileGet(sMBDBackTileNoGet(tileX, tileY));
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

// Draw one decoded tile.
void sMBDBackTileDraw(Gfx** arg0, u16* arg1, s16 arg2, s16 arg3) {
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f22;

    temp_f20 = ((f32) arg2 + (mbdBackSubPixel[0] / 4.0f)) - (f32) (s32) (mbdBackSubPixel[0] / 4.0f);
    temp_f22 = ((f32) arg3 + (mbdBackSubPixel[1] / 4.0f)) - (f32) (s32) (mbdBackSubPixel[1] / 4.0f);

    if (mbdBackFrameCnt == 0) {
        HuGfxLoadBlock(arg0, arg1, 0, 2, 0x40, 0x20, 0, 0, 0x40, 0x20, 0, 1, 1, 6, 5, 0, 0);
    } else {
        gDPLoadTextureBlock((*arg0)++, arg1, G_IM_FMT_RGBA, G_IM_SIZ_16b, 64, 32, 0, G_TX_MIRROR,
                            G_TX_MIRROR, 6, 5, G_TX_NOLOD, G_TX_NOLOD);
    }

    if (!(mbdBackDirtyF & 0x10)) {
        if (mbdBackFrameCnt == 0) {
            gSPScisTextureRectangle_MP((*arg0)++,
                /*xl*/(temp_f20 * mbdCameraZoom * 4.0f),
                /*yl*/((temp_f22 * mbdCameraZoom * 4.0f)),
                /*xh*/(temp_f20 + 64.0f) * mbdCameraZoom * 4.0f,
                /*yh*/(temp_f22 + 32.0f) * mbdCameraZoom * 4.0f,
                /*tile*/0,
                /*s*/0,
                /*t*/0,
                /*dsdx*/(1024.0f / mbdCameraZoom),
                /*dtdy*/(1024.0f / mbdCameraZoom)
            );
        } else {
            gSPScisTextureRectangle_MP((*arg0)++,
                /*xl*/(temp_f20 * mbdCameraZoom * 4.0f),
                /*yl*/((temp_f22 * mbdCameraZoom * 4.0f)),
                /*xh*/(temp_f20 + 64.0f) * mbdCameraZoom * 4.0f,
                /*yh*/(temp_f22 + 32.0f) * mbdCameraZoom * 4.0f,
                /*tile*/0,
                /*s*/0,
                /*t*/0,
                /*dsdx*/(1024.0f / mbdCameraZoom),
                /*dtdy*/(1024.0f / mbdCameraZoom)
            );
        }
    } else {
        gSPScisTextureRectangle_MP((*arg0)++,
            /*xl*/((256.0f - temp_f20) * mbdCameraZoom * 4.0f),
            /*yl*/((temp_f22 * mbdCameraZoom * 4.0f)),
            /*xh*/((320.0f - temp_f20) * mbdCameraZoom * 4.0f),
            /*yh*/((temp_f22 + 32.0f) * mbdCameraZoom * 4.0f),
            /*tile*/0,
            /*s*/0x7e0,
            /*t*/0,
            /*dsdx*/-(s16)(1024.0f / mbdCameraZoom),
            /*dtdy*/(1024.0f / mbdCameraZoom)
        );
    }

    if (mbdBackFrameCnt == 0) {
        HuGfxLoadBlock(arg0, arg1 + (64 * 32), 0, 2, 0x40, 0x10, 0, 0, 0x40, 0x10, 0, 1, 1, 6, 4, 0, 0);
    } else {
        gDPLoadTextureBlock((*arg0)++, arg1 + (64 * 32), G_IM_FMT_RGBA, G_IM_SIZ_16b, 64, 16, 0,
                            G_TX_MIRROR, G_TX_MIRROR, 6, 4, G_TX_NOLOD, G_TX_NOLOD);
    }

    if (!(mbdBackDirtyF & 0x10)) {
        if (mbdBackFrameCnt == 0) {
            gSPScisTextureRectangle_MP((*arg0)++,
                /*xl*/(temp_f20 * mbdCameraZoom * 4.0f),
                /*yl*/((temp_f22 + 32.0f) * mbdCameraZoom * 4.0f),
                /*xh*/((temp_f20 + 64.0f) * mbdCameraZoom * 4.0f),
                /*yh*/((temp_f22 + 48.0f) * mbdCameraZoom * 4.0f),
                /*tile*/0,
                /*s*/0,
                /*t*/0,
                /*dsdx*/(1024.0f / mbdCameraZoom),
                /*dtdy*/(1024.0f / mbdCameraZoom)
            );
        } else {
            gSPScisTextureRectangle_MP((*arg0)++,
                /*xl*/(temp_f20 * mbdCameraZoom * 4.0f),
                /*yl*/((temp_f22 + 32.0f) * mbdCameraZoom * 4.0f),
                /*xh*/((temp_f20 + 64.0f) * mbdCameraZoom * 4.0f),
                /*yh*/((temp_f22 + 48.0f) * mbdCameraZoom * 4.0f),
                /*tile*/0,
                /*s*/0,
                /*t*/0,
                /*dsdx*/(1024.0f / mbdCameraZoom),
                /*dtdy*/(1024.0f / mbdCameraZoom)
            );
        }
    } else {
        gSPScisTextureRectangle_MP((*arg0)++,
            /*xl*/((256.0f - temp_f20) * mbdCameraZoom * 4.0f),
            /*yl*/((temp_f22 + 32.0f) * mbdCameraZoom * 4.0f),
            /*xh*/((320.0f - temp_f20) * mbdCameraZoom * 4.0f),
            /*yh*/((temp_f22 + 48.0f) * mbdCameraZoom * 4.0f),
            /*tile*/0,
            /*s*/0x7e0,
            /*t*/0,
            /*dsdx*/-(s16)(1024.0f / mbdCameraZoom),
            /*dtdy*/(1024.0f / mbdCameraZoom)
        );
    }
}

// Draw the visible background tiles.
void sMBDBackDraw(Gfx** arg0, s32 arg1, u8 arg2) {
    u16 sp1E;
    u16 sp26;
    s16 spY;
    s16 spX;
    s16 row;
    s16 col;
    s16 temp_s0;
    OverlayBgEntry* bgEntry;

    if (arg2 || !(mbdBackDirtyF & 4)) {
        return;
    }

    sMBDBackTileDataFree();
    if (!(mbdBackDirtyF & 1)) {
        return;
    }

    sMBDBackTileUseReset();
    temp_s0 = HuProfGfxSampleStart(0xC8, 0, 0);
    sMBDBackTileUpdate();
    HuProfGfxSampleEnd(temp_s0);

    sp26 = ((mbdBackImageHalfH + mbdBackTileY) - 120) % 48;
    sp1E = ((mbdBackImageHalfW + mbdBackTileX) - 160) % 64;

    spY = (s32)(((f32)(((mbdBackImageHalfH + mbdBackTileY)) - 120) - ((240.0f - (240.0f / mbdCameraZoom)) / 2.0f)) / 48.0f) - ((((mbdBackImageHalfH + mbdBackTileY)) - 120) / 48);
    spX = (s32)(((f32)(((mbdBackImageHalfW + mbdBackTileX)) - 160) - ((320.0f - (320.0f / mbdCameraZoom)) / 2.0f)) / 64.0f) - ((((mbdBackImageHalfW + mbdBackTileX)) - 160) / 64);

    gSPDisplayList((*arg0)++, mbdBackSetupDL);
    gDPSetEnvColor((*arg0)++, 0xFF, 0xFF, 0xFF, mbdBackFadeAlpha);

    if (mbdBackFadeAlpha < 0xFF) {
        if (mbdBackDirtyF & 8) {
            gDPSetCombineLERP((*arg0)++, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, ENVIRONMENT, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, ENVIRONMENT);
        } else {
            gDPSetCombineLERP((*arg0)++, 0, 0, 0, TEXEL0, 0, 0, 0, ENVIRONMENT, 0, 0, 0, TEXEL0, 0, 0, 0, ENVIRONMENT);
        }
        gDPSetRenderMode((*arg0)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    } else {
        if (mbdBackDirtyF & 8) {
            gDPSetCombineLERP((*arg0)++, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, TEXEL0, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, TEXEL0);
        }

        gDPSetRenderMode((*arg0)++, G_RM_AA_SUB_SURF, G_RM_AA_SUB_SURF2);
    }

    for (row = 0; row < 6; row++) {
        for (col = 0; col < 6; col++) {
            bgEntry = mbdBackTileGrid[col][row];
            if (bgEntry != NULL) {
                sMBDBackTileDraw(
                    arg0,
                    bgEntry->pixels,
                    ((col + spX) * 64) - sp1E,
                    ((row + spY) * 48) - sp26
                );
            }
        }
    }

    sMBDBackDecodePriUpdate();
}

// Get the camera zoom.
f32 MBDCameraZoomGet(void) {
    return mbdCameraZoom;
}

// Set the camera zoom.
void MBDCameraZoomSet(f32 zoom) {
    mbdCameraZoom = zoom;
}

// Zoom the camera at a steady speed.
static void sMBDCameraZoomProc(void) {
    f32 target;
    f32 diff;
    f32 step;
    f32 next;
    f32 temp;

    target = *(f32 *)HuPrcCurrentGet()->user_data;

    while (1) {
        diff = mbdCameraZoom - target;
        step = (0.0f < diff) ? diff : 0.0f - (mbdCameraZoom - target);
        
        if (step <= 0.005f) {
            break;
        }
        
        step /= 4.0f;
        if (step < 0.005f) {
            step = 0.005f;
        }
        if (target < mbdCameraZoom) {
            next = mbdCameraZoom - step;
        } else {
            next = step + mbdCameraZoom;
        }
        mbdCameraZoom = next;
        HuPrcVSleep();
    }

    mbdCameraZoom = target;
    mbdBackScaleProc2 = NULL;
    omDelPrcObj(NULL);
}

// Start a steady camera zoom.
Process* MBDCameraZoomMotStart(f32 arg0) {
    Process* temp_v0;
    f32* temp_v0_2;

    if (mbdBackScaleProc2 != NULL) {
        omDelPrcObj(mbdBackScaleProc2);
    }
    mbdBackScaleProc2 = omAddPrcObj(sMBDCameraZoomProc, 1U, 0, 0x40);

    temp_v0_2 = HuMemMemoryAlloc(mbdBackScaleProc2->heap, 0x10);
    mbdBackScaleProc2->user_data = temp_v0_2;
    *temp_v0_2 = arg0;
    return mbdBackScaleProc2;
}

// Zoom the camera with easing.
static void sMBDCameraZoomEaseProc(void) {
    f32 temp_f22;
    f32 temp_f2;
    f32 var_f0;
    f32 var_f20;
    s32 var_s0;
    s32 i;

    temp_f22 = *(f32*)HuPrcCurrentGet()->user_data;
    temp_f2 = mbdCameraZoom - temp_f22;
    if (temp_f2 > 0.0f) {
        var_f20 = temp_f2 / 5.0f;
    } else {
        var_f20 = (0.0f - (mbdCameraZoom - temp_f22)) / 5.0f;
    }
    for (i = 0; i < 5; i++, HuPrcVSleep()) {
        if (temp_f22 < mbdCameraZoom) {
            mbdCameraZoom = mbdCameraZoom - var_f20;
        } else {
            mbdCameraZoom = var_f20 + mbdCameraZoom;
        }
    }

    mbdCameraZoom = temp_f22;
    mbdBackScaleProc2 = NULL;
    omDelPrcObj(NULL);
}

// Start an eased camera zoom.
Process* MBDCameraZoomEaseStart(f32 arg0) {
    Process* proc;
    f32* temp_v0_2;

    if (mbdBackScaleProc2 != NULL) {
        omDelPrcObj(mbdBackScaleProc2);
    }

    proc = omAddPrcObj(sMBDCameraZoomEaseProc, 1, 0, 0x40);
    mbdBackScaleProc2 = proc;
    temp_v0_2 = HuMemMemoryAlloc(proc->heap, 0x10);
    mbdBackScaleProc2->user_data = temp_v0_2;
    *temp_v0_2 = arg0;
    return mbdBackScaleProc2;
}

// Set up the scale processes.
static void sMBDBackScaleInit(void) {
    Process* temp_v0;
    f32 temp_f2;
    f32 temp_f4;

    temp_f2 = (f32) (mbdBackModelWork->unk4 * mbdBackModelWork->unkC) / 240.0f;
    mbdCameraScale = temp_f2;
    temp_f4 = (f32) (mbdBackModelWork->unk0 * mbdBackModelWork->unk8) / 320.0f;
    if (temp_f2 < temp_f4) {
        mbdCameraScale = temp_f4;
    }
    mbdBackCamOfs1.x = mbdBackModelWork->unk18;
    mbdBackCamOfs1.y = mbdBackModelWork->unk1C;
    mbdBackCamOfs1.z = mbdBackModelWork->unk20;
    mbdBackCamOfs2.x = mbdBackModelWork->unk24;
    mbdBackCamOfs2.y = mbdBackModelWork->unk28;
    mbdBackCamOfs2.z = mbdBackModelWork->unk2C;
    mbdBackCamOfs3.x = mbdBackModelWork->unk30;
    mbdBackCamOfs3.y = mbdBackModelWork->unk34;
    mbdBackCamOfs3.z = mbdBackModelWork->unk38;
    mbdBackCamRight.x = (mbdCameraScale * 640.0f);
    mbdBackCamRight.y = (mbdCameraScale * 480.0f);
    mbdBackCamRight.z = 511.0f;
    mbdBackSubPixel[0] = 640.0f;
    mbdBackSubPixel[1] = 480.0f;
    mbdBackScreenCenter.x = 159.5f;
    mbdBackScreenCenter.y = 119.5f;
    mbdCameraZoomSpeed = 1.0f;
    temp_v0 = omAddPrcObj(sMBDCameraProc, 0x1001, 0, 0);
    mbdBackScaleProc1 = temp_v0;
    omPrcSetStatBit(temp_v0, 0x80);
    mbdBackScaleProc2 = 0;
    Hu3DCamSetPerspective(0, mbdBackModelWork->unk10, 10.0f, 200.0f);
    Hu3DCamSetPositionOrientation(0, &mbdBackCamOfs1, &mbdBackCamOfs2, &mbdBackCamOfs3);
    Hu3DCamUpdateMtx(0);
}

// Stop both zoom processes.
void MBDBackScaleProcKill(void) {
    if (mbdBackScaleProc1 != NULL) {
        omDelPrcObj(mbdBackScaleProc1);
        mbdBackScaleProc1 = NULL;
    }
    if (mbdBackScaleProc2 != NULL) {
        omDelPrcObj(mbdBackScaleProc2);
        mbdBackScaleProc2 = NULL;
    }
}

// Stop the camera processes.
static void sMBDCameraProcKill(void) {
    MBDBackScaleProcKill();
}

// Set how far the camera may scroll.
void MBDCameraRangeSet(f32 arg0, f32 arg1) {
    mbdCameraRangeX = arg0;
    mbdCameraRangeZ = arg1;
}

// Every frame: set up the camera and scroll the view towards its target.
void sMBDCameraProc(void) {
    Vec sp10;
    s16 sp20[2];
    Vec sp28;
    Vec sp38;
    f32 temp_f2;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f2;

    while (1) {
        temp_f4 = HuVecDistance(&mbdBackCamOfs1, &mbdBackCamOfs2);
        var_f2 = mbdCameraRangeZ;
        if ((var_f2 == 0.0f) || (var_f0 = mbdCameraRangeX, (var_f0 == 0.0f))) {
            var_f2 = temp_f4 + 1000.0f;
            var_f0 = var_f2 - 2000.0f;
        }
        if (var_f0 < 10.0f) {
            var_f0 = 10.0f;
        }
        Hu3DCamSetPerspective(0, mbdBackModelWork->unk10, var_f0, var_f2);
        Hu3DCamSetPositionOrientation(0, &mbdBackCamOfs1, &mbdBackCamOfs2, &mbdBackCamOfs3);
        Hu3DCamUpdateMtx(0);

        sp38.x = ((((mbdBackScreenCenter.x - 160.0f) * mbdCameraScale * -4.0f) + 640.0f) - mbdBackSubPixel[0]) / mbdCameraZoomSpeed;
        sp38.y = ((((mbdBackScreenCenter.y - 120.0f) * mbdCameraScale * -4.0f) + 480.0f) - mbdBackSubPixel[1]) / mbdCameraZoomSpeed;
        sp38.z = 0.0f;

        temp_f2 = HuVecGetLength3F(&sp38) / 4.0f;

        if (temp_f2 <= 1.0f) {
            mbdBackDirtyF &= 0xFFFD;
            mbdBackSubPixel[0] = ((mbdBackScreenCenter.x - 160.0f) * mbdCameraScale * -4.0f) + 640.0f;
            mbdBackSubPixel[1] = ((mbdBackScreenCenter.y - 120.0f) * mbdCameraScale * -4.0f) + 480.0f;
        } else {
            mbdBackDirtyF |= 2;
            if ((mbdCameraSpeed >= 0.0f) && (mbdCameraSpeed < temp_f2)) {
                MBDVecNormalize(&sp38);
                HuVecMulScalar(&sp38, mbdCameraSpeed * 4.0f, &sp38);
            }
            mbdBackSubPixel[0] += sp38.x;
            mbdBackSubPixel[1] = mbdBackSubPixel[1] + sp38.y;
        }

        sp20[0] = mbdBackSubPixel[0] / 4.0f;
        sp20[1] = mbdBackSubPixel[1] / 4.0f;

        sp10.x = mbdBackSubPixel[0] * mbdCameraZoom;
        sp10.y = mbdBackSubPixel[1] * mbdCameraZoom;
        sp10.z = 511.5f;

        sp28.x = mbdCameraScale * 640.0f * mbdCameraZoom;
        sp28.y = mbdCameraScale * 480.0f * mbdCameraZoom;
        sp28.z = 511.0f;

        CameraViewportSet(0, &sp28, &sp10);
        MBDBackOffsetSet(-sp20[0] + 0xA0, -sp20[1] + 0x78);
        HuPrcVSleep();
    }
}

// Set how fast the camera follows.
void MBDCameraZoomSpeedSet(f32 arg0) {
    mbdCameraZoomSpeed = arg0;
}

// Get the camera scroll divider.
f32 MBDCameraScrollDivGet(void) {
    return mbdCameraZoomSpeed;
}

// Aim the view at a board position.
u16 MBDCameraPos3DSet(Vec *arg0) {
    Vec sp10;
    f32 scale;
    f32 halfW;
    f32 halfH;
    Vec2f* temp;

    HuVecCopyXYZ(&sp10, arg0->x, arg0->y + 10.0f, arg0->z);
    Hu3DCam3DToScreen(0, &sp10, &mbdBackScreenCenter);

    temp = &mbdBackScreenCenter;

    halfW = 320.0f / (2.0f * mbdCameraScale);
    temp->x += halfW - (halfW / mbdCameraZoom);

    halfH = 240.0f / (2.0f * mbdCameraScale);
    mbdBackScreenCenter.y += halfH - (halfH / mbdCameraZoom);

    return MBDBackPosClamp(&mbdBackScreenCenter, mbdCameraScale);
}

// Set the camera position in screen units.
u16 MBDCameraPos2DSet(Vec2f *arg0) {
    mbdBackScreenCenter.x = arg0->x / mbdCameraScale + 160.0f;
    mbdBackScreenCenter.y = arg0->y / mbdCameraScale + 120.0f;
    return MBDBackPosClamp(&mbdBackScreenCenter, mbdCameraScale);
}

// Get the camera position in the world.
void MBDCameraPos3DGet(Vec2f* arg0) {
    arg0->x = (mbdBackScreenCenter.x - 160.0f) * mbdCameraScale;
    arg0->y = (mbdBackScreenCenter.y - 120.0f) * mbdCameraScale;
}

// Get the camera position in screen units.
void MBDCameraPos2DGet(Vec2f *arg0) {
    arg0->x = -((mbdBackSubPixel[0] / 4.0f) - 160.0f);
    arg0->y = -((mbdBackSubPixel[1] / 4.0f) - 120.0f);
}

// Screen position of a board position.
void MBDCamera3Dto2D(Vec *arg0, Vec2f *arg1) {
    typedef struct UnkData {
        Vec2f vec;
        f32 unk_08;
        f32 unk_0C;
    } UnkData;

    UnkData sp10;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f6;

    Hu3DCam3DToScreen(0, arg0, &sp10.vec);
    temp_f6 = 2.0f * mbdCameraScale;
    temp_f2 = 320.0f / temp_f6;
    sp10.vec.x = (temp_f2 - (temp_f2 / mbdCameraZoom)) + sp10.vec.x;
    temp_f0 = 240.0f / temp_f6;
    sp10.vec.y = (temp_f0 - (temp_f0 / mbdCameraZoom)) + sp10.vec.y;
    sp10.vec.x = ((sp10.vec.x - 160.0f) * mbdCameraScale) + 160.0f;
    sp10.vec.y = ((sp10.vec.y - 120.0f) * mbdCameraScale) + 120.0f;
    sp10.unk_08 = (mbdBackSubPixel[0] / 4.0f) - 160.0f;
    sp10.unk_0C = (mbdBackSubPixel[1] / 4.0f) - 120.0f;
    arg1->x = sp10.vec.x + sp10.unk_08;
    arg1->y = sp10.vec.y + sp10.unk_0C;
}

// Set the background transparency.
void MBDBackTPLvlSet(u8 arg0) {
    mbdBackFadeAlpha = arg0;
}

// Set the background color inversion.
void MBDBackInvertSet(s16 arg0) {
    if (arg0) {
        mbdBackDirtyF |= 8;
    } else {
        mbdBackDirtyF &= ~8;
    }
}

// Set the background flip.
void MBDBackFlipSet(s16 arg0) {
    if (arg0) {
        mbdBackDirtyF |= 0x10;
    } else {
        mbdBackDirtyF &= ~0x10;
    }
}

// Set the camera speed.
void MBDCameraSpeedSet(f32 speed) {
    mbdCameraSpeed = speed;
}

// Get the camera speed.
f32 MBDCameraSpeedGet(void) {
    return mbdCameraSpeed;
}

// Check whether the camera has stopped.
s32 MBDCameraStopCheck(void) {
    return mbdBackDirtyF & 2;
}

// Restart the tile loader and jump straight to a position.
void MBDCameraSnap(Vec* arg0, s32 arg1) {
    f32 temp_f20;
    f32 temp_f22;

    MBDBackDecodeStop();
    MBDBackDecodeStart();
    temp_f22 = MBDCameraSpeedGet();
    MBDCameraSpeedSet(-1.0f);
    temp_f20 = MBDCameraScrollDivGet();
    MBDCameraZoomSpeedSet(1.0f);
    MBDBackTileReqAll();
    
    if (arg0 != NULL) {
        MBDCameraPos3DSet(arg0);
    }
    HuPrcVSleep();
    
    if (arg1 != 0) {
        MBDBackTileReqOne();
    }
    
    MBDCameraZoomSpeedSet(temp_f20);
    MBDCameraSpeedSet(temp_f22);
}

// Read the header of a background image.
void MBDBackHvqDataInit(void) {
    MBDBackArchiveInit(hvq_data_ROM_START);
}

// Switch to another background.
void MBDBackChange(s32 arg0) {
    MBDBackCreate(arg0, 1);
    omDelPrcObj(mbdBackScaleProc1);
    mbdBackScaleProc1 = NULL;
}

// Set the camera offset over the background.
void MBDCameraBackOffsetSet(s16 arg0, s16 arg1) {
    MBDBackOffsetSet(arg0, arg1);
}

// Set the camera's screen position.
void MBDCameraScrPosSet(s16 arg0, s16 arg1) {
    mbdBackScreenCenter.x = (arg0 / mbdCameraScale) + 160.0f;
    mbdBackScreenCenter.y = (arg1 / mbdCameraScale) + 120.0f;
}

// Draw each board sprite at its position, moving it and wrapping at the edges.
void sMBDBoardSprMain(void) {
    UnkBoard7 *obj;
    Vec2f pos;
    f32 maxX, maxY;
    f32 x, y;
    s32 i;

    while (TRUE) {
        for (i = 0; i < ARRAY_COUNT(mbdBackDrawList); i++) {
            obj = &mbdBackDrawList[i];

            if (!(obj->unk_00 & 1)) {
                continue;
            }

            MBDCamera3Dto2D(&obj->pos, &pos);

            if (obj->unk_01 != 0) {
                HuSprPosSet(obj->unk_02, 0, (mbdBackSubPixel[0] / (f32)obj->unk_01) + pos.x, (mbdBackSubPixel[1] / (f32)obj->unk_01) + pos.y);
            } else {
                HuSprPosSet(obj->unk_02, 0, pos.x, pos.y);
            }
            
            HuSprAlphaSet(obj->unk_02, 0, obj->unk_06);

            if (obj->vel.x != 0.0f) {
                maxX = MBDBackMaxXGet();
                obj->pos.x += obj->vel.x;
                if (obj->pos.x >= maxX) {
                    obj->pos.x -= 2.0f * maxX;
                }
                if (obj->pos.x <= -maxX) {
                    obj->pos.x += 2.0f * maxX;
                }
            }

            if (obj->vel.z != 0.0f) {
                maxY = MBDBackMaxYGet() * 1.5f;
                obj->pos.z += obj->vel.z;
                if (obj->pos.z >= maxY) {
                    obj->pos.z -= 2.0f * maxY;
                }
                if (obj->pos.z <= -maxY) {
                    obj->pos.z += 2.0f * maxY;
                }
            }

            if (obj->vel.y != 0.0f) {
                obj->pos.y += obj->vel.y;
            }

            if (mbdBackDrawReq != 0) {
                HuSprAttrReset(obj->unk_02, 0, 0x8000);
            } else {
                HuSprAttrSet(obj->unk_02, 0, 0x8000);
            }
        }
        HuPrcVSleep();
    }
}

// Reset the board sprite list.
void MBDBoardSprInit(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbdBackDrawList); i++) {
        mbdBackDrawList[i].unk_00 = 0;
    }

    mbdBackDrawNum = 0;

    MBDBoardSprModelClear();
}

// Make a sprite from a data file at a board position. Returns its index.
s32 MBDBoardSprCreate(s32 arg0, Vec *arg1) {
    UnkBoard7 *obj;
    Process *proc;
    void *data;
    s32 count;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbdBackDrawList); i++) {
        obj = &mbdBackDrawList[i];
        if (obj->unk_00 & 1) {
            continue;
        }
    
        obj->unk_00 = 1;
        obj->unk_06 = 0x100;
        obj->unk_01 = 0;
    
        HuVecCopy3F(&obj->pos, arg1);
        HuVecCopyXYZ(&obj->vel, 0, 0, 0);
    
        obj->unk_02 = HuSprGrpCreate(1, 0);
    
        data = DataRead(arg0);
        obj->unk_04 = HuSprResRead(data);
        DataClose(data);
    
        HuSprResSet(obj->unk_02, 0, obj->unk_04, 0);
        HuSprAnmModeSet(obj->unk_02, 0, 1);
        HuSprPriSet(obj->unk_02, 0, 0x8000);
        HuSprAttrSet(obj->unk_02, 0, 0x9000);
        HuSprScissorSet(obj->unk_02, 0, 0x10, 0xC, 0x130, 0xE4);
    
        if (mbdBackDrawNum == 0) {
            proc = omAddPrcObj(sMBDBoardSprMain, 0x1001, 0, 0);
            mbdBackDrawProc = proc;
            omPrcSetStatBit(proc, 0x80);
        }
        
        mbdBackDrawNum++;
        return i;
    }
    return -1;
}

// Add a sprite to the board sprite list.
s32 MBDBoardSprLinkCreate(s32 arg0, Vec *arg1) {
    UnkBoard7 *unkBoard7;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbdBackDrawList); i++) {
        unkBoard7 = &mbdBackDrawList[i];
        if (unkBoard7->unk_00 & 1) {
            continue;
        }

        unkBoard7->unk_00 = 3;
        unkBoard7->unk_06 = 0x100;
        unkBoard7->unk_01 = 0;

        HuVecCopy3F(&unkBoard7->pos, arg1);
        HuVecCopyXYZ(&unkBoard7->vel, 0, 0, 0);

        unkBoard7->unk_02 = HuSprGrpCreate(1, 0);

        HuSprResSet(unkBoard7->unk_02, 0,
                            mbdBackDrawList[arg0].unk_04, 0);
        HuSprAnmModeSet(unkBoard7->unk_02, 0, 1);
        HuSprPriSet(unkBoard7->unk_02, 0, 0x8000);
        HuSprAttrSet(unkBoard7->unk_02, 0, 0x9000);
        HuSprScissorSet(unkBoard7->unk_02, 0, 0x10, 0xC, 0x130, 0xE4);

        mbdBackDrawNum++;
        return i;
    }
    return -1;
}

// Remove one board sprite.
static void sMBDBoardSprKill(s32 arg0) {
    UnkBoard7* temp_s0 = &mbdBackDrawList[arg0];

    if (temp_s0->unk_00 & 1) {
        if (!(temp_s0->unk_00 & 2)) {
            HuSprKill(temp_s0->unk_04);
        }
        HuSprGrpKill(temp_s0->unk_02);
        temp_s0->unk_00 = 0;
        mbdBackDrawNum--;
        if (mbdBackDrawNum == 0) {
            omDelPrcObj(mbdBackDrawProc);
            mbdBackDrawProc = NULL;
        }
    }
}

// Remove every board sprite.
void MBDBoardSprKillAll(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbdBackDrawList); i++) {
        sMBDBoardSprKill(i);
    }

    sMBDBoardSprModelKillAllWrap();
}

// Set how much a board sprite moves with the camera.
void MBDBoardSprParallaxSet(s32 arg0, s8 arg1) {
    mbdBackDrawList[arg0].unk_01 = arg1;
}

// Set a board sprite's transparency.
void MBDBoardSprTPLvlSet(s32 arg0, s16 arg1) {
    mbdBackDrawList[arg0].unk_06 = arg1;
}

// Set a board sprite's color.
void MBDBoardSprColorSet(s32 arg0, RGB* arg1) {
    HuSprColorSet(mbdBackDrawList[arg0].unk_02, 0, arg1->r, arg1->g, arg1->b);
}

// Set a board sprite's drift speed.
void MBDBoardSprVelSet(s32 arg0, Vec* arg1) {
    HuVecCopy3F(&mbdBackDrawList[arg0].vel, arg1);
}

// Show the space sprites.
void MBDMasuSprDispOn(void) {
    mbdBackDrawReq = 1;
}

// Hide the space sprites.
void MBDMasuSprDispOff(void) {
    mbdBackDrawReq = 0;
}

// Remove the models tied to board sprites.
void MBDBoardSprModelKillAll(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbdBoardSprModels); i++) {
        if (mbdBoardSprModels[i] != NULL) {
            MBDModelKill(mbdBoardSprModels[i]);
            mbdBoardSprModels[i] = NULL;
        }
    }
}

// Clear the board sprite model list.
void MBDBoardSprModelClear(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbdBoardSprModels); i++) {
        mbdBoardSprModels[i] = NULL;
    }
}

// Calls MBDBoardSprModelKillAll.
static void sMBDBoardSprModelKillAllWrap(void){
    MBDBoardSprModelKillAll();
}

#define BG_TEXEL(entry, off) (*(u16 *)((u8 *)(entry)->pixels + (off)))
#define BG_TEX_SIZE (64 * 48 * 2)

// 0 reloads the background, 1 turns the loaded tiles grey.
void MBDBackColorModeSet(s16 arg0) {
    OverlayBgEntry *entry;
    u16 color;
    u8 r, g, b;
    s32 lum;
    s32 gray;
    s32 i;
    u32 offset;

    switch (arg0) {
        case 0:
            MBDCameraSnap(NULL, 0);
            break;

        case 1:
            for (i = 0; i < ARRAY_COUNT(mbdBackTiles); i++) {
                entry = &mbdBackTiles[i];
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
