#include "common.h"
#include "ovl_81.h"

SpaceData *MBDMasuGet(s16 spaceIdx);

typedef struct MasuImage {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ u32 numColors;
    /* 0x08 */ char unk08[8];
    /* 0x10 */ u8 data[1];
} MasuImage;
extern MasuImage *mbdMasuImages[];

extern u8 mbdMasuTypeListNum[];

void MBDMoveMasuSet(s16 playerNo, s16 link, s16 idx);

void sMBDMasuDraw(Gfx **gfx, Mtx *mtx, u8 arg2);
u16 *sMBDDataOfsPtrGet(u16 *base, s32 offset);
extern void *mbdMasuPtr1;
extern void *mbdMasuPtr2;
extern void *mbdMasuPtr3;
extern void *mbdMasuPtr4;
f32 MBDBackMdlScaleGet(void);

extern SpaceData *mbdMasuData;
extern LinkData *mbdMasuLinkData;
extern s32 mbdMasuValueNum;
extern s32 mbdMasuEventArg;
extern s16 mbdMasuArgTbl[];

void MBDMasuBmpKill(void);

void MBDMasuBmpCreate(s32);

extern void *mbdMasuDataPtr;
extern u16 mbdMasuDispF;
extern u16 mbdMasuLinkNum;
extern u8 (*mbdMasuTypeList)[SPACES_MAX];

extern u16 mbdMasuLinkNum;
static s16 sMBDMasuLinkIdxFind(s16 arg0, s16 arg1);

static void sMBDMasuPopProc(void);

static void MBDMasuEventSet(s16 arg0, void *arg1);

extern f32 mbdMasuValueStack[8];

extern s32 mbdMasuUseTbl[19];

extern s16 mbdMasuFindList1[];
extern s16 mbdMasuFindNum1;

extern s16 mbdMasuFindList2[];
extern s16 mbdMasuFindNum2;

extern u16 mbdMasuNum;

extern s16 mbdMasuDrawArg;
extern s32 mbdMasuImageFiles1[];
extern s32 mbdMasuImageFiles2[];

extern Mtx *MTXBuf;
extern u16 MTXBufNum;
extern Gfx mbdMasuDL[];
extern Vtx mbdMasuVtx[];
void HuMtxL2F(Mtx *, Mtx *);
void Hu3DMtxScaleApply(f32 (*)[4], f32, f32, f32);

// Load the space pictures.
void MBDMasuBmpCreate(s32 arg0) {
    s32 *files;
    s32 i;

    mbdMasuDrawArg = arg0;
    switch (GwSystem.current_board_index) {
        case 5:
            files = mbdMasuImageFiles2;
            break;
        default:
            files = mbdMasuImageFiles1;
            break;
    }
    for (i = 0; i < 19; i++) {
        if (files[i] != 0) {
            mbdMasuImages[i] = DataRead(files[i]);
        } else {
            mbdMasuImages[i] = 0;
        }
    }
}

// Free the space pictures.
void MBDMasuBmpKill(void) {
    s32 i;

    for (i = 0; i < 19; i++) {
        if (mbdMasuImages[i] != 0) {
            DataClose(mbdMasuImages[i]);
        }
        mbdMasuImages[i] = 0;
    }
}

// Reset the space system.
void MBDMasuInit(void) {
    s32 i;

    MBDMasuBmpCreate(0);
    mbdMasuDataPtr = NULL;
    mbdMasuValueNum = 0;
    for (i = 0; i < 19; i++) {
        mbdMasuUseTbl[i] = 0;
    }
}

// Clear the space value stack.
void MBDMasuDispReset(void) {
    mbdMasuValueNum = 0;
}

// Add an arrow angle to the list.
void MBDMasuArrowAngleAdd(f32 value) {
    if (mbdMasuValueNum != 8) {
        mbdMasuValueStack[mbdMasuValueNum++] = value;
    }
}

// Free the space pictures on exit.
void MBDMasuBmpClose(void) {
    MBDMasuBmpKill();
}

// Swap one space picture.
void MBDMasuBmpChange(s16 arg0) {
    MBDMasuBmpKill();
    MBDMasuBmpCreate(arg0);
}

// Turn a space into the star space.
void MBDMasuStarSet(s32 arg0, s16 arg1) {
    mbdMasuArgTbl[arg0] = arg1;
}

// Draw all the spaces on the map.
void sMBDMasuDraw(Gfx **gfx, Mtx *mtx, u8 arg2) {
    f32 mf[4][4];
    Vec2f camPos;
    Vtx *vtx = (Vtx *)OS_K0_TO_PHYSICAL(mbdMasuVtx);
    s16 light;
    SpaceData *space;
    Mtx *buf;
    s32 id;
    s32 i;
    s32 j;

    if (arg2 != 0 || mbdMasuDispF == 0 || mbdMasuTypeList == NULL) {
        return;
    }
    light = HuProfGfxSampleStart(200, 200, 200);
    gSPDisplayList((*gfx)++, mbdMasuDL);
    Hu3DCamDisplayListSet(0, gfx);
    Hu3DCamScissorApply(0, gfx);
    MBDCameraPos3DGet(&camPos);
    for (i = 0; i < 19; i++) {
        if (mbdMasuImages[i] == NULL) {
            continue;
        }
        if (mbdMasuImages[i]->numColors <= 16) {
            gDPLoadTLUT_pal16((*gfx)++, 0, mbdMasuImages[i]->data);
            gDPLoadTextureBlock_4b((*gfx)++, (mbdMasuImages[i]->numColors + 3) / 4 * 8 + (u32)mbdMasuImages[i]->data, G_IM_FMT_CI, 32, 32, 0,
                                   G_TX_WRAP, G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        } else {
            gDPLoadTLUT_pal256((*gfx)++, mbdMasuImages[i]->data);
            gDPLoadTextureBlock((*gfx)++, (mbdMasuImages[i]->numColors + 3) / 4 * 8 + (u32)mbdMasuImages[i]->data, G_IM_FMT_CI, G_IM_SIZ_8b, 32,
                                32, 0, G_TX_WRAP, G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        }
        for (j = 0; j < mbdMasuNum; j++) {
            id = mbdMasuTypeList[i][j];
            if (id == 0xFF) {
                break;
            }
            space = MBDMasuGet(id);
            HuMtxL2F((Mtx *)mf, &mtx[1]);
            Hu3DMtxTransApply((Mtx *)mf, space->coords.x, space->coords.y, space->coords.z);
            Hu3DMtxScaleApply(mf, space->rot.x * 0.8f, 1.0f, space->rot.z * 0.8f);
            buf = &MTXBuf[(s16)MTXBufNum++];
            HuMtxF2L((Mtx *)mf, buf);
            gSPMatrix((*gfx)++, OS_K0_TO_PHYSICAL(buf), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPVertex((*gfx)++, vtx, 4, 0);
            gSP1Quadrangle((*gfx)++, 0, 1, 2, 3, 0);
        }
    }
    HuProfGfxSampleEnd(light);
}

//TODO: how is this meant to be written?
u16 *sMBDDataOfsPtrGet(u16 *base, s32 offset) {
    return (u16 *)((u8 *)base + *(u16 *)((u8 *)base + offset));
}

// Load the board's space and path data.
s32 MBDMasuDataRead(s32 arg0, s32 arg1) {
    f32 sp10[3];
    LinkData *var_s1_2;
    SpaceData *var_s1;
    s16 *temp_v0_3;
    u16 *var_s0_2;
    s32 var_s2;
    s32 var_v1;
    u16 *temp_s3;
    u16 *temp_v0_2;
    struct var_s0 *var_s0;

    mbdMasuDataPtr = DataRead((arg0 << 0x10) | (arg1 << 0x10 >> 0x10));
    if (mbdMasuDataPtr != NULL) {
        mbdMasuPtr1 = 0;
        mbdMasuPtr2 = 0;
        mbdMasuPtr3 = 0;
        mbdMasuPtr4 = 0;
        var_s0_2 = mbdMasuDataPtr;
        mbdMasuNum = var_s0_2[0];
        mbdMasuLinkNum = var_s0_2[1];
        mbdMasuData = HuMemMemoryAllocTemp(mbdMasuNum * 0x24);
        var_s0_2 = sMBDDataOfsPtrGet(mbdMasuDataPtr, 4);
        var_s1 = mbdMasuData;
        for (var_s2 = 0; var_s2 < mbdMasuNum; var_s2++) {
            var_s1->unk_00 = 1;
            var_s1->unk_02 = *var_s0_2++;
            var_s1->space_type = *var_s0_2++;
            sp10[0] = var_s1->coords.x = (((f32 *)var_s0_2))[0] * 5.0f * MBDBackMdlScaleGet();
            sp10[1] = var_s1->coords.y = (((f32 *)var_s0_2))[1] * 5.0f * MBDBackMdlScaleGet();
            sp10[2] = var_s1->coords.z = (((f32 *)var_s0_2))[2] * 5.0f * MBDBackMdlScaleGet();
            var_s0_2 += 6;
            var_s1->rot.x = MBDBackMdlScaleGet();
            var_s1->rot.y = MBDBackMdlScaleGet();
            var_s1->rot.z = MBDBackMdlScaleGet();
            var_s1->event_list = NULL;
            var_s1 += 1;
        }
        (void)sp10; // Suppress unused variable warning
        mbdMasuLinkData = HuMemMemoryAllocTemp(mbdMasuLinkNum * 8);
        temp_s3 = sMBDDataOfsPtrGet(mbdMasuDataPtr, 6);
        var_s1_2 = mbdMasuLinkData;
        for (var_s2 = 0; var_s2 < mbdMasuLinkNum; var_s2++) {
            var_s0_2 = sMBDDataOfsPtrGet(temp_s3, var_s2 * 2);
            var_s1_2->chainIndicies = *var_s0_2++;
            var_s1_2->spaces = HuMemMemoryAllocTemp(((var_s1_2->chainIndicies << 1)));
            temp_v0_3 = var_s1_2->spaces;
            for (var_v1 = 0; var_v1 < var_s1_2->chainIndicies; var_v1++) {
                *temp_v0_3++ = *var_s0_2++;
            }
            var_s1_2 += 1;
        }
        DataClose(mbdMasuDataPtr);
        Hu3DLayerHookSet(1, &sMBDMasuDraw);
        mbdMasuDispF = 1;
    }
    mbdMasuFindNum1 = 0;
    mbdMasuFindNum2 = 0;

    return 0;
}

// Free the space and path data.
void MBDMasuDataKill(void) {
    LinkData *var_s1;
    s32 i;

    if (mbdMasuDataPtr != NULL) {
        mbdMasuDataPtr = NULL;
        mbdMasuDispF = 0;
        HuMemMemoryFreeTemp(mbdMasuData);

        var_s1 = mbdMasuLinkData;
        for (i = 0; i < mbdMasuLinkNum; i++, var_s1++) {
            HuMemMemoryFreeTemp(var_s1->spaces);
        }

        HuMemMemoryFreeTemp(mbdMasuLinkData);
        Hu3DLayerHookSet(1, NULL);
    }
    if (mbdMasuTypeList != NULL) {
        HuMemMemoryFreeTemp(mbdMasuTypeList);
        mbdMasuTypeList = NULL;
    }
}

// Get a space by number.
SpaceData *MBDMasuGet(s16 spaceIdx) {
    return &mbdMasuData[spaceIdx];
}

// Get the space number at a step of a path chain.
s16 MBDMasuLinkMasuIdGet(u16 linkIdx, u16 spaceIdx) {
    return mbdMasuLinkData[linkIdx].spaces[spaceIdx];
}

// Get the length of a path chain.
s16 MBDMasuLinkNumGet(u16 linkIdx) {
    return mbdMasuLinkData[linkIdx].chainIndicies;
}

// Find where a space sits inside a chain.
s16 sMBDMasuLinkIdxFind(s16 arg0, s16 arg1) {
    s32 i;

    for (i = 0; i < MBDMasuLinkNumGet(arg1); i++) {
        if (MBDMasuLinkMasuIdGet(arg1, i) == arg0) {
            return i;
        }
    }
    return -1;
}

// Find the chain and index holding a space.
void MBDMasuLinkFind(s16 arg0, s8 *chainOut, s8 *linkOut) {
    s32 chain;
    s32 link;

    for (chain = 0; chain < mbdMasuLinkNum; chain++) {
        for (link = 0; link < MBDMasuLinkNumGet(chain); link++) {
            if (MBDMasuLinkMasuIdGet(chain, link) == arg0) {
                *chainOut = chain;
                *linkOut = link;
                return;
            }
        }
    }
}

// Like the above, skipping the chain given in arg1.
s32 MBDMasuLinkFindOther(s16 arg0, s8 *arg1, s8 *arg2) {
    s16 link;
    s32 i;

    for (i = 0; i < mbdMasuLinkNum; i++) {
        if (*arg1 == i) {
            continue;
        }

        link = sMBDMasuLinkIdxFind(arg0, i);
        if (link != -1) {
            *arg1 = i;
            *arg2 = link;
            return 0;
        }
    }
    return -1;
}

// Put a player on a starting space.
void MBDPlayerStartMasuSet(void) {
    LinkData *chain;
    s16 *space;
    s16 i;
    s16 j;
    s16 k;

    chain = mbdMasuLinkData;

    for (i = 0; i < mbdMasuLinkNum; i++) {
        space = chain->spaces;

        for (j = 0; j < chain->chainIndicies; j++) {
            if (MBDMasuGet(*space)->space_type == 9) {
                for (k = 0; k < 2; k++) {
                    MBDMoveMasuSet(k, i, j);
                }
                return;
            }
            space++;
        }
        chain++;
    }

    for (k = 0; k < 2; k++) {
        MBDMoveMasuSet(k, 0, 0);
    }
}

// Set a space's type.
void MBDMasuTypeSet(s16 arg0, u16 arg1) {
    MBDMasuGet(arg0)->space_type = arg1;
}

// unused, sets all space types in a link to a new type
void MBDMasuLinkTypeReplace(u16 linkNo, u16 curSpaceType, u8 newSpaceType) {
    s32 linkSpaceCount;
    SpaceData *space;
    s32 i;

    linkSpaceCount = MBDMasuLinkNumGet(linkNo);

    for (i = 0; i < linkSpaceCount; i++) {
        space = MBDMasuGet(MBDMasuLinkMasuIdGet(linkNo, i));
        if (space->space_type == curSpaceType) {
            space->space_type = newSpaceType;
        }
    }
}

// Make a space picture pop.
void sMBDMasuPopProc(void) {
    SpaceData *temp_v0;
    f32 temp_f22;
    f32 var_f20;
    Process *proc = HuPrcCurrentGet();

    temp_v0 = MBDMasuGet((s16)(s32)proc->user_data);
    temp_f22 = temp_v0->rot.x;
    var_f20 = temp_f22 + 0.03f;
    if (mbdMasuDataPtr != 0) {
        while (1) {
            HuPrcVSleep();

            var_f20 -= 0.005f;
            if (var_f20 <= temp_f22) {
                var_f20 = temp_f22;
            }

            temp_v0->rot.x = var_f20;
            temp_v0->rot.z = var_f20;
            if ((var_f20 <= temp_f22) || (mbdMasuDataPtr == 0)) {
                break;
            }
        }
    }
    omDelPrcObj(NULL);
}

// Make a space swell briefly.
void MBDMasuPopCreate(s16 arg0) {
    omAddPrcObj(sMBDMasuPopProc, 0xEF00, 0, 0)->user_data = (void *)(s32)arg0;
}

// Attach events to a space.
void MBDMasuEventSet(s16 arg0, void *arg1) {
    switch (arg0) {
        case -2:
            mbdMasuPtr1 = arg1;
            break;
        case -3:
            mbdMasuPtr2 = arg1;
            break;
        case -4:
            mbdMasuPtr3 = arg1;
            break;
        case -5:
            mbdMasuPtr4 = arg1;
            break;
        default:
            MBDMasuGet(arg0)->event_list = arg1;
            break;
    }
}

// Attach a table of events to spaces.
void MBDMasuEventTblAdd(event_table_entry *arg0) {
    event_table_entry *entry;

    for (entry = arg0; entry->space_index != -1; entry++) {
        MBDMasuEventSet(entry->space_index, entry->event_list);
    }
}

void MBDMasuCurSet(s16 arg0);
s32 MBDMasuCurGet(void);

// Run the events of the given kind attached to a space.
s32 MBDMasuEventCall(s16 arg0, s16 arg1) {
    event_list_entry *entry;
    Process *proc;
    s32 prevSpace;
    s32 ret;

    switch (arg0) {
        case -2:
            entry = mbdMasuPtr1;
            break;
        case -3:
            entry = mbdMasuPtr2;
            break;
        case -4:
            entry = mbdMasuPtr3;
            break;
        case -5:
            entry = mbdMasuPtr4;
            break;
        default:
            entry = MBDMasuGet(arg0)->event_list;
            break;
    }

    ret = 0;
    prevSpace = MBDMasuCurGet();
    MBDMasuCurSet(arg0);

    if (entry != NULL) {
        while (entry->activation_type != 0) {
            if (entry->activation_type == arg1) {
                mbdMasuEventArg = 0;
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
                ret |= mbdMasuEventArg;
            }
            entry++;
        }
    }

    MBDMasuCurSet(prevSpace);
    return ret;
}

// Set the argument passed to space events.
void MBDMasuEventArgSet(s32 arg0) {
    mbdMasuEventArg = arg0;
}

// Set the current space.
void MBDMasuCurSet(s16 arg0) {
    GwSystem.current_space_index = arg0;
}

// Get the current space.
s32 MBDMasuCurGet(void) {
    return GwSystem.current_space_index;
}

// Set the second list of blocked spaces.
void MBDMasuBlockTblExtSet(s16 *list) {
    s32 count;

    for (count = 0; *list != -1; list++, count++) {
        mbdMasuFindList1[count] = *list;
    }
    mbdMasuFindNum1 = count;
}

// Set the list of blocked spaces.
void MBDMasuBlockTblSet(s16 *list) {
    s32 count;

    for (count = 0; *list != -1; list++, count++) {
        mbdMasuFindList2[count] = *list;
    }
    mbdMasuFindNum2 = count;
}

// Empty the list of items on spaces.
void MBDMasuItemClearAll(void) {
    s32 i;

    for (i = 0; i < 19; i++) {
        GwSystem.unk_17[i + 0x13] = 0;
    }
}

// Record an item on a space and its owner.
void MBDMasuItemAdd(s32 id, s32 value) {
    s32 i;

    for (i = 0; i < 19; i++) {
        if (GwSystem.unk_17[i + 0x13] == 0) {
            GwSystem.unk_17[i] = id;
            GwSystem.unk_17[i + 0x13] = value + 1;
            return;
        }
    }
}

// Give each item space the type for its owner.
void MBDMasuItemTypeApply(void) {
    s32 i;

    for (i = 0; i < 19; i++) {
        if (GwSystem.unk_17[i + 0x13] != 0) {
            MBDMasuTypeSet((u8)GwSystem.unk_17[i], (u16)(GwPlayer[GwSystem.unk_17[i + 0x13] - 1].chr + 11));
        }
    }
}

// Get the owner of the item on a space, or -1.
s32 MBDMasuItemOwnerGet(s16 id) {
    s32 i;

    for (i = 0; i < 19; i++) {
        if (GwSystem.unk_17[i + 0x13] != 0 && (u8)GwSystem.unk_17[i] == id) {
            return GwSystem.unk_17[i + 0x13] - 1;
        }
    }
    return -1;
}

// Move one player's items to another.
void MBDMasuItemOwnerChange(s32 from, s32 to) {
    s32 i;

    for (i = 0; i < 19; i++) {
        if (GwSystem.unk_17[i + 0x13] - 1 == from) {
            GwSystem.unk_17[i + 0x13] = to + 1;
        }
    }
}

// Remove all items and restore the spaces.
void MBDMasuItemReset(void) {
    s32 i;

    for (i = 0; i < 19; i++) {
        if (GwSystem.unk_17[i + 0x13] != 0) {
            MBDMasuTypeSet((u8)GwSystem.unk_17[i], 6);
            GwSystem.unk_17[i + 0x13] = 0;
        }
    }
}

// Count one player's items.
s32 MBDMasuItemCountGet(s32 value) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 19; i++) {
        count += GwSystem.unk_17[i + 0x13] == value + 1;
    }
    return count;
}

// Make a list of the spaces of each type.
void MBDMasuTypeListInit(void) {
    s32 var_s0;
    s32 i, j;

    if (mbdMasuTypeList != NULL) {
        HuMemMemoryFreeTemp(mbdMasuTypeList);
    }

    mbdMasuTypeList = HuMemMemoryAllocTemp(19 * SPACES_MAX);

    for (i = 0; i < 19; i++) {
        var_s0 = 0;

        for (j = 0; j < mbdMasuNum; j++) {
            if (MBDMasuGet(j)->space_type == i) {
                mbdMasuTypeList[i][var_s0] = j;
                var_s0++;
            }
        }

        mbdMasuTypeList[i][var_s0] = 0xFF;
        mbdMasuTypeListNum[i] = var_s0;
    }
}

// Count the spaces of one type.
s32 MBDMasuTypeCountGet(s32 type) {
    s32 i;
    s32 count = 0;

    for (i = 0; i < mbdMasuNum; i++) {
        if (MBDMasuGet(i)->space_type == type) {
            count++;
        }
    }
    return count;
}

// Get the list of spaces of one type.
u8 MBDMasuTypeListGet(s32 arg0, s32 arg1) {
    return mbdMasuTypeList[arg0][arg1];
}
