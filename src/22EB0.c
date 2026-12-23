#include "common.h"
#include "mallocblock.h"

// Model engine internals: the code under hmfman.c.
//   Graphics buffers for each frame, and building each object's display list.
//   Matrices for a model's hierarchy, either a sibling/child list (hmf->unk80 == -1)
//   or a tree of nodes.
//   Sorting objects by microcode and distance, then drawing them for a camera.
//   Motions: loading them, sampling their curves and blending two.
//
// Motion attribute bits: 1 and 8 stop the time, 2 loop, 4 play backwards.
// Object flag bits seen here: 0x20000 face groups,
// 0x70000000 billboard (rotation cancelled), 0x06000000 highlight, 0x08000000 reflection.

extern Gfx *gMainGfxPos;
extern u8 Hu3DClipRatioIdx;
extern s32 Hu3DClipRatioTbl[];
extern u32 Hu3DObjFlagsLast;
extern Gfx D_800A0A80_main[];
extern u8 Hu3DFogF;
void Hu3DHiliteSet(s32 hmfAddr, s16 index);
void Hu3DReflectSet(HmfData *, s16);

void Hu3DMtxRotCancel(s32, s32);
void HuMemDelayedFree(void *data);
void Hu3DModelBuild(HmfData *);
extern s16 Hu3DMallocTag;
extern u16 Hu3DModelMemTag;
extern f32 Hu3DMotSpeed;
extern s16 Hu3DMotLoopF;
extern s16 Hu3DMotSpeedScale;
extern s16 Hu3DMotionMemTag;
s32 Hu3DMotionChunkRead(D_800CCF58_main_Struct *, s32);
s32 Hu3DMotionFileRead(D_800CCF58_main_Struct *, void *);

typedef struct {
    /* 0x00 */ char unk00[9];
    /* 0x09 */ u8 unk09;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18[1];
} UnkSprFileHeader;
typedef struct {
    /* 0x00 */ u8 n;
    /* 0x01 */ char unk01[3];
    /* 0x04 */ s16 idx[4];
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 z;
} HmfFace;
s32 HmfStringHash(const char *name);
void Hu3DFrameStepSet(f32 step);
void HuMtxL2F(Mtx *, Mtx *);
void Hu3DObjQueue(HmfData *, s16, Mtx *, Mtx *);
s16 Hu3DObjIndexGet(HmfData *, const char *);
void Hu3DObjReplace(HmfData *, s16, HmfData *);
void Hu3DMotionTrackSet(s16, s16, s32, s16, s16, s16);
s32 Hu3DMotionEntry(void *, HmfData *);
s32 Hu3DMotionLoad(s32 hmfAddr, u8 *data, s16 slot);

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ char unk1[7];
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ char unkA[2];
    /* 0x0C */ f32 unkC;
} UnkStruct_800D2070;

extern UnkStruct_800D2070 *Hu3DSortList[];
extern u8 Hu3DBufNo;
extern void *Hu3DVtxBufTbl[];
extern void *Hu3DMtxBufTbl[];
extern Gfx *Hu3DGfxBufTbl[];

extern u16 D_800D1FEE_main;
extern u16 Hu3DMtxBufNum;
extern u16 Hu3DGfxBufNum;
extern u8 Hu3DSortListSizeTbl[];
extern void *Hu3DSortEntryTbl;
extern s32 Hu3DLightWork;
extern u8 D_800CB8B0_main;
extern u8 D_800D10F0_main;
extern f32 Hu3DMatColScale;
extern f32 Hu3DAmbColScale;
extern u8 Hu3DFogColB;
extern u8 Hu3DFogColG;
extern u8 Hu3DFogColR;
extern s16 Hu3DFogMin;
extern s16 Hu3DFogMax;
void HmfLightInit(void);
void HuTexInit(void);
void HuVtxAnmInit(void);

// Start the graphics memory: heap, per-frame buffers, sort lists, lights and defaults.
void Hu3DGfxInit(HuAllocFunc malloc, HuFreeFunc free, u16 vtxBufNum, u16 gfxBufNum, u16 mtxBufNum, u8 frameNum) {
    s16 i;

    Hu3DBufNum = frameNum;
    Hu3DBufNo = 0;
    HuMemInit(malloc, free);
    D_800D1FEE_main = vtxBufNum;
    Hu3DMtxBufNum = mtxBufNum;
    Hu3DGfxBufNum = gfxBufNum;
    for (i = 0; i < frameNum; i++) {
        Hu3DVtxBufTbl[i] = HuMemAlloc(vtxBufNum * 16);
        Hu3DMtxBufTbl[i] = HuMemAlloc(mtxBufNum * 64);
        Hu3DGfxBufTbl[i] = HuMemAlloc(gfxBufNum * 8);
    }
    for (i = 0; i < 8; i++) {
        Hu3DSortList[i] = HuMemAlloc(Hu3DSortListSizeTbl[i] * 8);
    }
    Hu3DSortEntryTbl = HuMemAlloc(0x8400);
    Hu3DLightWork = 0;
    HmfLightInit();
    HuTexInit();
    HuVtxAnmInit();
    D_800CB8B0_main = 1;
    D_800D10F0_main = 2;
    Hu3DMatColScale = 1.0f;
    Hu3DAmbColScale = 1.0f;
    Hu3DFogF = 0;
    Hu3DFogColB = 0xFF;
    Hu3DFogColG = 0xFF;
    Hu3DFogColR = 0xFF;
    Hu3DFogMin = 950;
    Hu3DFogMax = 1000;
    Hu3DClipRatioIdx = 1;
}

typedef struct {
    /* 0x00 */ char unk00[0x60];
} UnkStruct_800D1408; // size 0x60

extern u16 D_800D20EE_main;
extern void *Hu3DVtxBuf;
extern void *MTXBuf;
extern Gfx *Hu3DGfxStart;
extern UnkStruct_800D1408 D_800D1408_main[];
extern UnkStruct_800D1408 *Hu3DFrameCur;
extern s16 Hu3DVtxNum;
extern s16 MTXBufNum;
extern s16 D_800D1FD8_main;
extern s16 D_800D6A92_main;
extern u8 Hu3DSortCameraNo;
void Hu3DCamBufSync(void);
void HmfLightClose(void);

// Start a new frame: switch to the next set of vertex, matrix and command buffers.
void Hu3DFrameBufferSwap(void) {
    HuMemCleanUp();
    if (D_800D20EE_main != 0) {
        Hu3DVtxBuf = Hu3DVtxBufTbl[Hu3DBufNo];
        MTXBuf = Hu3DMtxBufTbl[Hu3DBufNo];
        Hu3DGfxStart = gMainGfxPos = Hu3DGfxBufTbl[Hu3DBufNo];
        Hu3DFrameCur = &D_800D1408_main[Hu3DBufNo];
        if (++Hu3DBufNo >= Hu3DBufNum) {
            Hu3DBufNo = 0;
        }
        HmfLightClose();
        Hu3DVtxNum = 0;
        MTXBufNum = 0;
        D_800D1FD8_main = 0;
        D_800D6A92_main = 0;
        Hu3DSortCameraNo = 0;
        Hu3DCamBufSync();
        Hu3DFrameCnt++;
    }
}

extern s16 Hu3DSortListNumTbl[];
extern s16 Hu3DSortEntryNum;

// Empty the draw sort lists.
void Hu3DSortListInit(void) {
    s16 i;

    for (i = 0; i < 8; i++) {
        Hu3DSortListNumTbl[i] = 2;
        Hu3DSortList[i]->unk0 = 1;
        Hu3DSortList[i]->unk9 = 0;
        Hu3DSortList[i]->unk8 = 0;
        Hu3DSortList[i]->unkC = 200000.0f;
    }
    Hu3DSortEntryNum = 0;
}

extern s32 Hu3DModelAttrCur;
extern s32 Hu3DTexLast;
extern u64 Hu3DRenderModeLast;
extern u64 Hu3DCombineCur;
extern Light *Hu3DLightP;
extern u16 Hu3DLightColR;
extern u16 Hu3DLightColG;
extern u16 Hu3DLightColB;
extern u16 Hu3DAmbColB;
extern u16 Hu3DAmbColG;
extern u16 Hu3DAmbColR;
extern Gfx *Hu3DBuildGfxPos;
extern u8 D_800D5544_main;
extern s32 D_800CC0AC_main;
extern u16 Hu3DPolyInfoNo;
void Hu3DFaceGroupAlloc(HmfData *hmf);
void Hu3DFaceGroupCenterCalc(HmfData *hmf);
void Hu3DTexSegmentAssign(HmfData *hmf);
void HuVtxAnmWorkCreate(HmfData *hmf);
void HmfLightReset(void);
void Hu3DLightColorApply(Gfx **gfx, s16 n, u32 color);
void Hu3DObjBuild(HmfData *hmf, s16 idx);

// Build the display lists and vertex data for every object of a model.
void Hu3DModelBuild(HmfData *hmf) {
    s16 savedVtxNum;
    s16 maxGfx;
    Gfx *savedGfx;
    void *savedVtx;
    HmfModelData_Unk64_Unk60_Struct *model;
    Gfx *gfxBuf;
    Gfx *subBuf;
    s32 size;
    s32 flags;
    s16 vtxNum;
    s16 i;
    s16 j;
    s32 gfxSize;
    Vtx *vtx;
    u16 *buf;

    maxGfx = 0;
    if (hmf->unk10 == 0 || hmf->unk14 == 0) {
        return;
    }
    savedGfx = gMainGfxPos;
    savedVtx = Hu3DVtxBuf;
    savedVtxNum = Hu3DVtxNum;
    hmf->unk3C = HuMemAllocTag(hmf->unk10 * 4, Hu3DMallocTag);
    subBuf = HuMemAlloc(200);
    size = hmf->unk1C * 4 + hmf->unk10 * 8;
    Hu3DVtxBuf = HuMemAlloc(size * 16);
    if (hmf->unkB4 != 0 || (Hu3DModelAttrCur & 0x400000)) {
        if (hmf->unk5C != NULL) {
            HuMemFree(hmf->unk5C);
        }
        hmf->unk5C = HuMemAlloc(hmf->unk14 * 2);
        hmf->unk28 = 0;
    }
    if (Hu3DVtxBuf == NULL) {
        Hu3DVtxBuf = hmf->unk40 = (void *)(Hu3DVtxNum << 4);
    }
    i = 0;
    for (j = 0; i < hmf->unk12; i++) {
        if (hmf->unk84[i].unkC->unk_1F & 1) {
            j++;
            break;
        }
    }
    gfxSize = hmf->unk1C * (j == 0 ? 32 : 128);
    gfxBuf = HuMemAlloc(gfxSize + 4000);
    if (gfxBuf == NULL) {
        gfxBuf = gMainGfxPos;
    }
    if (hmf->unkCC != NULL) {
        for (i = 0; i < hmf->unk10; i++) {
            if ((*hmf->unkCC)[i] != NULL) {
                HuMemDelayedFree((*hmf->unkCC)[i]);
            }
        }
        HuMemFree(*hmf->unkCC);
        HuMemFree(hmf->unkCC);
        hmf->unkCC = NULL;
    }
    Hu3DFaceGroupAlloc(hmf);
    Hu3DVtxNum = 0;
    Hu3DPolyInfoNo = 0;
    HmfLightReset();
    Hu3DTexSegmentAssign(hmf);
    model = hmf->unk60;
    for (i = 0; i < hmf->unk10; i++, model++) {
        gMainGfxPos = gfxBuf;
        Hu3DBuildGfxPos = subBuf;
        D_800D5544_main = 0;
        vtxNum = Hu3DVtxNum;
        Hu3DAmbColR = Hu3DAmbColG = Hu3DAmbColB = 0;
        Hu3DCombineCur = Hu3DRenderModeLast = 0xFFFFFFFF;
        Hu3DTexLast = 0;
        Hu3DLightColorApply(&gMainGfxPos, 1, 0);
        if (Hu3DModelAttrCur & 0x200) {
            gSPLight(gMainGfxPos++, Hu3DLightP, *(s16 *)Hu3DLightWork + 1);
            Hu3DLightColR = Hu3DLightP->l.col[0];
            Hu3DLightColG = Hu3DLightP->l.col[1];
            Hu3DLightColB = Hu3DLightP->l.col[2];
        }
        flags = model->unk50;
        model->unk28 = Hu3DVtxNum;
        model->unk2C = Hu3DPolyInfoNo;
        model->unk50 &= ~0x06000000;
        Hu3DObjBuild(hmf, i);
        flags &= 0x06000000;
        if (flags) {
            model->unk50 |= flags;
        }
        model->unk2A = Hu3DVtxNum - model->unk28;
        model->unk2E = Hu3DPolyInfoNo - model->unk2C;
        gSPEndDisplayList(gMainGfxPos++);
        model->unk60 = Hu3DTexLast;
        if (Hu3DBuildGfxPos == subBuf) {
            size = (gMainGfxPos - gfxBuf) * sizeof(Gfx);
            ((Gfx **)hmf->unk3C)[i] = HuMemAllocTag(size, Hu3DMallocTag);
            bcopy(gfxBuf, ((Gfx **)hmf->unk3C)[i], size);
            model->unk5C = 0;
            *(Gfx **)model->unk64 = NULL;
        } else {
            gSPEndDisplayList(Hu3DBuildGfxPos++);
            model->unk5C = D_800CC0AC_main;
            ((Gfx **)hmf->unk3C)[i] = HuMemAllocTag((gMainGfxPos - gfxBuf + Hu3DBuildGfxPos - subBuf) * sizeof(Gfx), Hu3DMallocTag);
            bcopy(gfxBuf, ((Gfx **)hmf->unk3C)[i], (gMainGfxPos - gfxBuf) * sizeof(Gfx));
            *(Gfx **)model->unk64 = ((Gfx **)hmf->unk3C)[i] + (gMainGfxPos - gfxBuf);
            bcopy(subBuf, *(Gfx **)model->unk64, (Hu3DBuildGfxPos - subBuf) * sizeof(Gfx));
        }
        if (maxGfx < gMainGfxPos - gfxBuf) {
            maxGfx = gMainGfxPos - gfxBuf;
        }
        if (model->unk50 & 0x06000000) {
            if (hmf->unkCC == NULL) {
                hmf->unkCC = HuMemAllocTag(4, Hu3DMallocTag);
                *hmf->unkCC = HuMemAllocTag(hmf->unk10 * 4, Hu3DMallocTag);
                for (j = 0; j < hmf->unk10; j++) {
                    (*hmf->unkCC)[j] = NULL;
                }
            }
            gMainGfxPos = gfxBuf;
            Hu3DVtxNum = vtxNum;
            Hu3DLightColR = Hu3DLightColG = Hu3DLightColB = Hu3DAmbColR = Hu3DAmbColG = Hu3DAmbColB = 0;
            Hu3DCombineCur = Hu3DRenderModeLast = 0xFFFFFFFF;
            Hu3DTexLast = 0;
            Hu3DObjBuild(hmf, i);
            gSPEndDisplayList(gMainGfxPos++);
            (*hmf->unkCC)[i] = HuMemAllocTag((gMainGfxPos - gfxBuf) * sizeof(Gfx), Hu3DMallocTag);
            bcopy(gfxBuf, (*hmf->unkCC)[i], (gMainGfxPos - gfxBuf) * sizeof(Gfx));
        }
    }
    hmf->unk18 = Hu3DVtxNum;
    hmf->unk1A = Hu3DPolyInfoNo;
    vtx = HuMemAllocTag(Hu3DVtxNum * sizeof(Vtx), Hu3DMallocTag);
    bcopy(Hu3DVtxBuf, vtx, Hu3DVtxNum * sizeof(Vtx));
    hmf->unk40 = vtx;
    Hu3DFaceGroupCenterCalc(hmf);
    for (i = 0; i < 3; i++) {
        hmf->unk44[i] = vtx;
    }
    if (hmf->unk5C != NULL) {
        buf = HuMemAllocTag(hmf->unk14 * 2, Hu3DMallocTag);
        bcopy(hmf->unk5C, buf, hmf->unk14 * 2);
        HuMemFree(hmf->unk5C);
        hmf->unk5C = buf;
    }
    if (hmf->unkB4 != 0 || (Hu3DModelAttrCur & 0x400000)) {
        HuVtxAnmWorkCreate(hmf);
    }
    if (hmf->unk1C * 4 + hmf->unk10 * 8 < Hu3DVtxNum) {
        osSyncPrintf("Vertex Over!\n");
    }
    HuMemFree(Hu3DVtxBuf);
    HuMemFree(gfxBuf);
    HuMemFree(subBuf);
    Hu3DVtxNum = savedVtxNum;
    Hu3DVtxBuf = savedVtx;
    gMainGfxPos = savedGfx;
}

// Allocate the face group table if any object needs it.
void Hu3DFaceGroupAlloc(HmfData *hmf) {
    s16 flag;
    s16 i;
    u16 total;

    flag = 0;
    i = 0;
    total = 0;

    for (; i < hmf->unk10; i++) {
        if (hmf->unk60[i].unk50 & 0x20000) {
            flag = 1;
        }
        total += (u16)hmf->unk60[i].unk22;
    }
    if (flag && hmf->unkB0 == NULL) {
        hmf->unkB0 = HuMemAllocTag(total * 0x18, Hu3DMallocTag);
    }
}

// Compute the center of each face group.
void Hu3DFaceGroupCenterCalc(HmfData *hmf) {
    HmfFace *face;
    s16 *idx;
    Vtx *v;
    s16 i;
    s16 j;
    u16 n;
    f32 x;
    f32 y;
    f32 z;

    if (hmf->unkB0 != NULL) {
        face = hmf->unkB0;
        for (i = 0; i < (s16)hmf->unk1A; i++, face++) {
            idx = face->idx;
            n = face->n;
            x = y = z = 0.0f;
            for (j = 0; j < n; j++, idx++) {
                v = &((Vtx *)hmf->unk40)[*idx];
                x += v->v.ob[0];
                y += v->v.ob[1];
                z += v->v.ob[2];
            }
            face->x = x / n;
            face->y = y / n;
            face->z = z / n;
        }
    }
}

// Give each animated texture its segment slots. Entries with the same texture share them.
void Hu3DTexSegmentAssign(HmfData *hmf) {
    s16 textureIndex;
    s16 i, j;

    textureIndex = 4; // TODO: why does this start at 4?

    for (i = 0; i < hmf->unk12; i++) {
        /* Skip entries marked as 0xFF */
        if (hmf->unk84[i].unk9 == 0xFF) {
            continue;
        }

        /* Find first entry with different unkC value */
        for (j = 0; j < i; j++) {
            if (hmf->unk84[i].unkC == hmf->unk84[j].unkC) {
                break;
            }
        }

        /* Copy or assign texture indices */
        if (j != i) {
            hmf->unk84[i].unk3 = hmf->unk84[j].unk3;
            hmf->unk84[i].unk4 = hmf->unk84[j].unk4;
        } else {
            hmf->unk84[i].unk3 = textureIndex++;
            if (hmf->unk84[i].unkC->unk_30 != NULL) {
                hmf->unk84[i].unk4 = textureIndex++;
            }

            if (textureIndex > 16) {
                osSyncPrintf("Texture Anime Over\n");
                return;
            }
        }
    }
}

// Free a model's vertices and display lists and build them again.
// Returns 1 if it had private vertex buffers.
s32 Hu3DModelRebuild(HmfData *hmf) {
    s32 hadPrivate;
    s16 i;

    hadPrivate = 0;
    if (hmf->unk40 != NULL) {
        for (i = 0; i < ARRAY_COUNT(hmf->unk44); i++) {
            if (hmf->unk40 != hmf->unk44[i]) {
                if (hmf->unk0A != 0) {
                    HuMemDelayedFree(hmf->unk44[i]);
                } else {
                    HuMemFree(hmf->unk44[i]);
                }
                hmf->unk44[i] = hmf->unk40;
                hadPrivate = 1;
            }
        }

        if (hmf->unk0A != 0) {
            HuMemDelayedFree(hmf->unk40);
        } else {
            HuMemFree(hmf->unk40);
        }
    }
    if (hmf->unk3C != NULL) {
        for (i = 0; i < hmf->unk10; i++) {
            if (hmf->unk0A != 0) {
                HuMemDelayedFree(hmf->unk3C->unk00[i]);
            } else {
                HuMemFree(hmf->unk3C->unk00[i]);
            }
        }

        if (hmf->unk0A != 0) {
            HuMemDelayedFree(hmf->unk3C);
        } else {
            HuMemFree(hmf->unk3C);
        }
    }
    Hu3DModelMemTag = hmf->unk0E;
    Hu3DMallocTag = hmf->unk0E + 1;
    Hu3DModelBuild(hmf);
    return hadPrivate;
}

extern u8 Hu3DCameraNo;
extern f32 Hu3DScaleMtxStack[][4][4];
extern s16 Hu3DScaleMtxStackNo;
extern s16 Hu3DMtxStackNo;
extern f32 Hu3DMtxStack[][4][4];
void Hu3DMtxCat(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void Hu3DHierDraw(HmfData *, s16);
void Hu3DNodeDraw(HmfData *, s32);
void Hu3DNodeDrawCached(HmfData *, s32);
void Hu3DNodeDrawSingle(HmfData *, s32);
void Hu3DMotionExec(HmfData *, f32, HmfModelData_Unk64_Unk8C_Struct *, s32);
void Hu3DMotionBlendExec(HmfData *, f32, f32);
s32 Hu3DBillboardMtxGet(HmfData *hmf, s16 objIdx, s32 mtx, s32 out);

// Compute the matrices of one model and queue its objects for drawing.
void Hu3DModelDraw(HmfData *hmf, f32 (*viewMtx)[4], f32 (*scaleMtx)[4]) {
    f32 mtx[4][4];

    if (hmf->unk14 == 0) {
        return;
    }
    Hu3DMtxCopy(Hu3DMtxStack[0], viewMtx);
    Hu3DMtxStackNo = 1;
    guMtxIdentF(Hu3DMtxStack[1]);
    Hu3DScaleMtxStackNo = 0;
    Hu3DMtxCopy(Hu3DScaleMtxStack[0], scaleMtx);
    if (hmf->unk01 & 4) {
        if (hmf->unk60->unk50 & 0x70000000) {
            Hu3DBillboardMtxGet(hmf, 0, (s32)viewMtx, (s32)mtx);
            Hu3DMtxCat(scaleMtx, mtx, viewMtx);
        }
        HuMtxF2L((Mtx *)viewMtx, (Mtx *)MTXBuf + MTXBufNum);
        Hu3DObjQueue(hmf, 0, (Mtx *)MTXBuf + MTXBufNum++, (Mtx *)viewMtx);
        return;
    }
    if (hmf->unk80 == (HmfData_Unk80_Entry *)-1) {
        if (hmf->unk8C != NULL) {
            Hu3DMotionExec(hmf, hmf->unkA0, hmf->unk8C, 1);
            if (hmf->unk90 != NULL) {
                Hu3DMotionBlendExec(hmf, hmf->unkA4, hmf->unkA8);
            }
            if (hmf->unk94 != NULL) {
                Hu3DMotionExec(hmf, hmf->unkAC, hmf->unk94, 0);
            }
        }
        if (hmf->unk64 == 0) {
            return;
        }
        Hu3DHierDraw(hmf, 0);
    } else {
        if (hmf->unk16 == 0) {
            return;
        }
        if (Hu3DCameraNo != 0 && (u8)hmf->unk0B == 1 && (u8)hmf->unk0C != 0) {
            Hu3DNodeDrawCached(hmf, 0);
        } else {
            if (hmf->unk8C != NULL) {
                Hu3DMotionExec(hmf, hmf->unkA0, hmf->unk8C, 1);
                if (hmf->unk90 != NULL) {
                    Hu3DMotionBlendExec(hmf, hmf->unkA4, hmf->unkA8);
                }
                if (hmf->unk94 != NULL) {
                    Hu3DMotionExec(hmf, hmf->unkAC, hmf->unk94, 0);
                }
            }
            if (hmf->unk16 == 1) {
                Hu3DNodeDrawSingle(hmf, 0);
            } else {
                Hu3DNodeDraw(hmf, 0);
            }
        }
    }
    if (Hu3DMtxBufNum <= MTXBufNum) {
        osSyncPrintf("Mtx Over\n");
    }
}

// Copy a 4x4 matrix.
void Hu3DMtxCopy(f32 (*dst)[4], f32 (*src)[4]) {
    dst[0][0] = src[0][0];
    dst[0][1] = src[0][1];
    dst[0][2] = src[0][2];
    dst[0][3] = src[0][3];
    dst[1][0] = src[1][0];
    dst[1][1] = src[1][1];
    dst[1][2] = src[1][2];
    dst[1][3] = src[1][3];
    dst[2][0] = src[2][0];
    dst[2][1] = src[2][1];
    dst[2][2] = src[2][2];
    dst[2][3] = src[2][3];
    dst[3][0] = src[3][0];
    dst[3][1] = src[3][1];
    dst[3][2] = src[3][2];
    dst[3][3] = src[3][3];
}

typedef struct UnkHmfJoint {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ char unk06[0x1A];
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ char unk44[4];
    /* 0x48 */ HmfData *unk48;
    /* 0x4C */ f32 unk4C[4][4];
} UnkHmfJoint; // size: 0x8C

void HuMtxIdentF(f32 (*)[4]);
void Hu3DMtxScaleApply(f32 (*)[4], f32, f32, f32);

// Walk a sibling/child hierarchy, computing matrices and queuing objects.
void Hu3DHierDraw(HmfData *hmf, s16 idx) {
    f32 mtx[4][4];
    f32 tmp[4][4];
    UnkHmfJoint *joint = &((UnkHmfJoint *)hmf->unk68)[idx];
    s32 model = joint->unk00;
    s32 scaled = 0;
    s32 pushed = 0;

    if (hmf->unk8C == NULL) {
        Hu3DMtxCat(joint->unk4C, Hu3DMtxStack[0], mtx);
    } else {
        HuMtxIdentF(mtx);
        if (joint->unk2C != 0.0f || joint->unk30 != 0.0f || joint->unk34 != 0.0f) {
            Hu3DMtxTransApply((Mtx *)mtx, joint->unk2C, joint->unk30, joint->unk34);
            pushed = 1;
        }
        if (joint->unk38 != 0.0f || joint->unk3C != 0.0f || joint->unk40 != 0.0f) {
            hmf->unkD4(mtx, joint->unk38, joint->unk3C, joint->unk40);
            pushed = 1;
        }
        if (joint->unk20 != 1.0f || joint->unk24 != 1.0f || joint->unk28 != 1.0f) {
            Hu3DMtxScaleApply(mtx, joint->unk20, joint->unk24, joint->unk28);
            HuMtxIdentF(tmp);
            Hu3DMtxScaleApply(tmp, joint->unk20, joint->unk24, joint->unk28);
            Hu3DScaleMtxStackNo++;
            Hu3DMtxCat(tmp, Hu3DScaleMtxStack[Hu3DScaleMtxStackNo - 1], Hu3DScaleMtxStack[Hu3DScaleMtxStackNo]);
            scaled = 1;
            pushed = 1;
        }
        if (pushed) {
            Hu3DMtxStackNo++;
            Hu3DMtxCat(mtx, Hu3DMtxStack[Hu3DMtxStackNo - 1], Hu3DMtxStack[Hu3DMtxStackNo]);
        }
        Hu3DMtxCat(Hu3DMtxStack[Hu3DMtxStackNo], Hu3DMtxStack[0], mtx);
    }
    if (model >= 0) {
        if (joint->unk48->unk60[model].unk50 & 0x70000000) {
            Hu3DBillboardMtxGet(joint->unk48, model, (s32)mtx, (s32)tmp);
            Hu3DMtxCat(Hu3DScaleMtxStack[Hu3DScaleMtxStackNo], tmp, mtx);
        }
        HuMtxF2L((Mtx *)mtx, (Mtx *)MTXBuf + MTXBufNum);
        Hu3DObjQueue(joint->unk48, model, (Mtx *)MTXBuf + MTXBufNum, (Mtx *)mtx);
        MTXBufNum++;
    }
    if (joint->unk04 != 0) {
        Hu3DHierDraw(hmf, idx + joint->unk04);
    }
    if (pushed) {
        Hu3DMtxStackNo--;
    }
    if (scaled) {
        Hu3DScaleMtxStackNo--;
    }
    if (model >= 0 && joint->unk48 == hmf && hmf->unk60[model].unk58 != NULL) {
        Hu3DHierDraw(hmf->unk60[model].unk58, 0);
    }
    if (joint->unk02 != 0) {
        Hu3DHierDraw(hmf, idx + joint->unk02);
    }
}

typedef struct UnkHmfNode {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ char unk02[0x1A];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ char unk4C[4];
    /* 0x50 */ s16 *unk50;
    /* 0x54 */ HmfData *unk54;
    /* 0x58 */ f32 unk58[4][4];
} UnkHmfNode; // size: 0x98

extern s16 Hu3DCamNum;
void HuMtxScaleF(f32 (*)[4], f32, f32, f32);
void HuMtxTransF(f32 (*)[4], f32, f32, f32);

// Walk a node tree, computing matrices and queuing objects.
void Hu3DNodeDraw(HmfData *hmf, s32 idx) {
    f32 mtx[4][4];
    f32 tmp[4][4];
    UnkHmfNode *node;
    s16 *children;
    s32 scaled;
    s32 pushed;
    s32 i;
    s32 child;
    s32 mtxIdx;
    s32 count;
    HmfModelData_Unk64_Unk60_Struct *model;

    node = &((UnkHmfNode *)hmf->unk80)[idx & 0x7FFF];
    scaled = 0;
    pushed = 0;
    if (hmf->unk8C == NULL) {
        Hu3DMtxCat(node->unk58, Hu3DMtxStack[0], mtx);
        if (node->unk1C != 1.0f || node->unk20 != 1.0f || node->unk24 != 1.0f) {
            HuMtxScaleF(tmp, node->unk1C, node->unk20, node->unk24);
            Hu3DScaleMtxStackNo++;
            Hu3DMtxCat(tmp, Hu3DScaleMtxStack[Hu3DScaleMtxStackNo - 1], Hu3DScaleMtxStack[Hu3DScaleMtxStackNo]);
            scaled = 1;
        }
    } else {
        if (node->unk28 != 0.0f || node->unk2C != 0.0f || node->unk30 != 0.0f) {
            HuMtxTransF(mtx, node->unk28, node->unk2C, node->unk30);
            pushed = 1;
        }
        if (node->unk34 != 0.0f || node->unk38 != 0.0f || node->unk3C != 0.0f) {
            (!pushed ? hmf->unkD8 : hmf->unkD4)(mtx, node->unk34, node->unk38, node->unk3C);
            pushed = 1;
        }
        if (node->unk40 != 1.0f || node->unk44 != 1.0f || node->unk48 != 1.0f) {
            if (pushed) {
                Hu3DMtxScaleApply(mtx, node->unk40, node->unk44, node->unk48);
            } else {
                HuMtxScaleF(mtx, node->unk40, node->unk44, node->unk48);
            }
            HuMtxScaleF(tmp, node->unk40, node->unk44, node->unk48);
            Hu3DScaleMtxStackNo++;
            Hu3DMtxCat(tmp, Hu3DScaleMtxStack[Hu3DScaleMtxStackNo - 1], Hu3DScaleMtxStack[Hu3DScaleMtxStackNo]);
            scaled = 1;
            pushed = 1;
        }
        if (pushed) {
            Hu3DMtxStackNo++;
            Hu3DMtxCat(mtx, Hu3DMtxStack[Hu3DMtxStackNo - 1], Hu3DMtxStack[Hu3DMtxStackNo]);
        }
        if (Hu3DCamNum != 1 && (u8)hmf->unk0B == 1) {
            Hu3DMtxCopy(node->unk58, Hu3DMtxStack[Hu3DMtxStackNo]);
        }
        Hu3DMtxCat(Hu3DMtxStack[Hu3DMtxStackNo], Hu3DMtxStack[0], mtx);
    }
    HuMtxF2L((Mtx *)mtx, (Mtx *)MTXBuf + MTXBufNum);
    mtxIdx = MTXBufNum++;
    count = node->unk00;
    children = node->unk50;
    for (i = 0; i < count; i++) {
        child = *children++;
        if (child & 0x8000) {
            if (child != -1) {
                Hu3DNodeDraw(hmf, child & 0x7FFF);
            }
        } else {
            model = &node->unk54->unk60[child];
            if (model->unk24 == 1) {
                break;
            }
            if (model->unk50 & 0x70000000) {
                Hu3DBillboardMtxGet(node->unk54, child, (s32)mtx, (s32)tmp);
                Hu3DMtxCat(Hu3DScaleMtxStack[Hu3DScaleMtxStackNo], tmp, mtx);
                HuMtxF2L((Mtx *)mtx, (Mtx *)MTXBuf + MTXBufNum);
                mtxIdx = MTXBufNum++;
            }
            Hu3DObjQueue(node->unk54, child, (Mtx *)MTXBuf + mtxIdx, (Mtx *)mtx);
            if (hmf->unk60[child].unk58 != NULL && hmf == node->unk54) {
                Hu3DNodeDraw(hmf->unk60[child].unk58, 0);
            }
        }
    }
    if (pushed) {
        Hu3DMtxStackNo--;
    }
    if (scaled) {
        Hu3DScaleMtxStackNo--;
    }
}

void HuMtxScaleF(f32 (*)[4], f32, f32, f32);

// As Hu3DNodeDraw, reusing the node matrices already computed this frame.
void Hu3DNodeDrawCached(HmfData *hmf, s32 idx) {
    f32 mtx[4][4];
    f32 tmp[4][4];
    UnkHmfNode *node;
    s16 *children;
    s8 scaled;
    s16 i;
    s16 child;
    s16 mtxIdx;
    s16 count;
    HmfModelData_Unk64_Unk60_Struct *model;

    node = &((UnkHmfNode *)hmf->unk80)[idx & 0x7FFF];
    scaled = 0;
    Hu3DMtxCat(node->unk58, Hu3DMtxStack[0], mtx);
    if (node->unk1C != 1.0f || node->unk20 != 1.0f || node->unk24 != 1.0f) {
        HuMtxScaleF(tmp, node->unk1C, node->unk20, node->unk24);
        Hu3DScaleMtxStackNo++;
        Hu3DMtxCat(tmp, Hu3DScaleMtxStack[Hu3DScaleMtxStackNo - 1], Hu3DScaleMtxStack[Hu3DScaleMtxStackNo]);
        scaled = 1;
    }
    HuMtxF2L((Mtx *)mtx, (Mtx *)MTXBuf + MTXBufNum);
    mtxIdx = MTXBufNum++;
    children = node->unk50;
    count = node->unk00;
    for (i = 0; i < count; i++) {
        child = *children++;
        if (child & 0x8000) {
            if (child != -1) {
                Hu3DNodeDrawCached(hmf, child & 0x7FFF);
            }
        } else {
            model = &node->unk54->unk60[child];
            if (model->unk24 == 1) {
                break;
            }
            if (model->unk50 & 0x70000000) {
                Hu3DBillboardMtxGet(node->unk54, child, (s32)mtx, (s32)tmp);
                Hu3DMtxCat(Hu3DScaleMtxStack[Hu3DScaleMtxStackNo], tmp, mtx);
                HuMtxF2L((Mtx *)mtx, (Mtx *)MTXBuf + MTXBufNum);
                mtxIdx = MTXBufNum++;
            }
            Hu3DObjQueue(node->unk54, child, (Mtx *)MTXBuf + mtxIdx, (Mtx *)mtx);
            if (hmf->unk60[child].unk58 != NULL && hmf == node->unk54) {
                Hu3DNodeDrawCached(hmf->unk60[child].unk58, 0);
            }
        }
    }
    if (scaled) {
        Hu3DScaleMtxStackNo--;
    }
}

// Short version for a model with a single node.
void Hu3DNodeDrawSingle(HmfData *hmf, s32 idx) {
    f32 mtx[4][4];
    f32 tmp[4][4];
    UnkHmfNode *node;
    s32 child;
    HmfModelData_Unk64_Unk60_Struct *model;
    s32 hasHook;
    s32 pushed;
    s32 mtxIdx;

    node = &((UnkHmfNode *)hmf->unk80)[idx & 0x7FFF];
    child = *node->unk50;
    model = &node->unk54->unk60[child];
    if (model->unk24 == 1) {
        return;
    }
    hasHook = model->unk50 & 0x70000000;
    pushed = 0;
    if (hmf->unk8C == NULL) {
        Hu3DMtxCat(node->unk58, Hu3DMtxStack[0], mtx);
        if (hasHook && (node->unk1C != 1.0f || node->unk20 != 1.0f || node->unk24 != 1.0f)) {
            HuMtxScaleF(tmp, node->unk1C, node->unk20, node->unk24);
            Hu3DScaleMtxStackNo++;
            Hu3DMtxCat(tmp, Hu3DScaleMtxStack[Hu3DScaleMtxStackNo - 1], Hu3DScaleMtxStack[Hu3DScaleMtxStackNo]);
        }
    } else {
        if (node->unk28 != 0.0f || node->unk2C != 0.0f || node->unk30 != 0.0f) {
            HuMtxTransF(mtx, node->unk28, node->unk2C, node->unk30);
            pushed = 1;
        }
        if (node->unk34 != 0.0f || node->unk38 != 0.0f || node->unk3C != 0.0f) {
            (!pushed ? hmf->unkD8 : hmf->unkD4)(mtx, node->unk34, node->unk38, node->unk3C);
            pushed = 1;
        }
        if (node->unk40 != 1.0f || node->unk44 != 1.0f || node->unk48 != 1.0f) {
            if (pushed) {
                Hu3DMtxScaleApply(mtx, node->unk40, node->unk44, node->unk48);
            } else {
                HuMtxScaleF(mtx, node->unk40, node->unk44, node->unk48);
            }
            if (hasHook) {
                HuMtxScaleF(tmp, node->unk40, node->unk44, node->unk48);
                Hu3DScaleMtxStackNo++;
                Hu3DMtxCat(tmp, Hu3DScaleMtxStack[Hu3DScaleMtxStackNo - 1], Hu3DScaleMtxStack[Hu3DScaleMtxStackNo]);
            }
            pushed = 1;
        }
        if (pushed) {
            Hu3DMtxStackNo++;
            Hu3DMtxCat(mtx, Hu3DMtxStack[Hu3DMtxStackNo - 1], Hu3DMtxStack[Hu3DMtxStackNo]);
        }
        if (Hu3DCamNum != 1 && (u8)hmf->unk0B == 1) {
            Hu3DMtxCopy(node->unk58, Hu3DMtxStack[Hu3DMtxStackNo]);
        }
        Hu3DMtxCat(Hu3DMtxStack[Hu3DMtxStackNo], Hu3DMtxStack[0], mtx);
    }
    HuMtxF2L((Mtx *)mtx, (Mtx *)MTXBuf + MTXBufNum);
    mtxIdx = MTXBufNum++;
    if (model->unk50 & 0x70000000) {
        Hu3DBillboardMtxGet(node->unk54, child, (s32)mtx, (s32)tmp);
        Hu3DMtxCat(Hu3DScaleMtxStack[Hu3DScaleMtxStackNo], tmp, mtx);
        HuMtxF2L((Mtx *)mtx, (Mtx *)MTXBuf + MTXBufNum);
        mtxIdx = MTXBufNum++;
    }
    Hu3DObjQueue(node->unk54, child, (Mtx *)MTXBuf + mtxIdx, (Mtx *)mtx);
    if (hmf->unk60[child].unk58 != NULL && hmf == node->unk54) {
        Hu3DNodeDraw(hmf->unk60[child].unk58, 0);
    }
}

typedef struct {
    /* 0x00 */ char unk00[0x44];
    /* 0x44 */ Mtx *unk44;
} UnkHmfDrawArg;

extern s32 Hu3DModelAttrCur;
extern s32 Hu3DTexLast;
void Hu3DObjStateSet(s32 hmfAddr, u32 flags, s16 objIdx);
void HmfAnimSetSegments(HmfData *hmf);
void Hu3DObjBuild(HmfData *hmf, s16 idx);

// Draw one queued object: render state, then its display list.
// Highlight objects are drawn twice: first plain, then with the highlight on top.
void Hu3DObjDraw(HmfData *hmf, s16 idx, UnkHmfDrawArg *entry) {
    HmfModelData_Unk64_Unk60_Struct *model;
    HmfData_Unk88_Entry *mat;
    s32 flags = hmf->unk60[idx].unk50;

    if (flags & 0x06000000) {
        if (Hu3DModelAttrCur == 0) {
            hmf->unk60[idx].unk50 = flags & ~0x06000000;
            gSPSegment(gMainGfxPos++, 1, osVirtualToPhysical(Hu3DVtxBuf));
            Hu3DObjDraw(hmf, idx, entry);
            hmf->unk60[idx].unk50 = flags;
        } else {
            model = &hmf->unk60[idx];
            Hu3DObjStateSet((s32)hmf, model->unk50 & ~0x06000000, idx);
            gSPSegment(gMainGfxPos++, 1, osVirtualToPhysical(hmf->unk44[Hu3DBufNo]));
            if (model->unk5C) {
                if (Hu3DTexLast != model->unk5C && model->unk5C != -1) {
                    gSPDisplayList(gMainGfxPos++, *(Gfx **)model->unk64);
                }
                Hu3DTexLast = model->unk60;
            } else {
                Hu3DTexLast = 0;
            }
            gSPDisplayList(gMainGfxPos++, ((Gfx **)hmf->unk3C)[idx]);
            Hu3DObjStateSet((s32)hmf, model->unk50, idx);
            gSPMatrix(gMainGfxPos++, osVirtualToPhysical(entry->unk44), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPDisplayList(gMainGfxPos++, (*hmf->unkCC)[idx]);
            return;
        }
    }
    model = &hmf->unk60[idx];
    Hu3DObjStateSet((s32)hmf, model->unk50, idx);
    if (model->unk50 & 0x40000) {
        HmfAnimSetSegments(hmf);
    }
    if (model->unk20 != -1 || (hmf->unk98 != NULL && (hmf->unk88[model->unk1E].unk09 & 4))) {
        mat = &hmf->unk88[model->unk1E];
        gDPSetPrimColor(gMainGfxPos++, 0, 0, mat->unk05, mat->unk06, mat->unk07, model->unk20);
    }
    if (Hu3DModelAttrCur & 0x10000) {
        gDPSetEnvColor(gMainGfxPos++, hmf->unk02[4], hmf->unk02[5], hmf->unk02[6], hmf->unk02[7]);
        gDPSetPrimColor(gMainGfxPos++, 0, 0, hmf->unk02[0], hmf->unk02[1], hmf->unk02[2], hmf->unk02[3]);
    }
    if (Hu3DModelAttrCur & 1) {
        if (((Gfx **)hmf->unk3C)[idx] == NULL) {
            return;
        }
        if (model->unk5C) {
            if (Hu3DTexLast != model->unk5C && model->unk5C != -1) {
                gSPDisplayList(gMainGfxPos++, *(Gfx **)model->unk64);
            }
            Hu3DTexLast = model->unk60;
        } else {
            Hu3DTexLast = 0;
        }
        gSPSegment(gMainGfxPos++, 1, osVirtualToPhysical(hmf->unk44[Hu3DBufNo]));
        gSPDisplayList(gMainGfxPos++, ((Gfx **)hmf->unk3C)[idx]);
    } else {
        gSPSegment(gMainGfxPos++, 1, osVirtualToPhysical(Hu3DVtxBuf));
        Hu3DObjBuild(hmf, idx);
    }
    if (gMainGfxPos >= Hu3DGfxStart + Hu3DGfxBufNum * 8) {
        osSyncPrintf("GfxMax Over\n");
    }
}

// Queue an object using a fixed point matrix only.
void Hu3DObjQueueMtx(s32 hmfAddr, s16 objIdx, Mtx *mtx) {
    Mtx mtxCopy;

    HuMtxL2F(&mtxCopy, mtx);
    Hu3DObjQueue((HmfData *)hmfAddr, objIdx, mtx, &mtxCopy);
}

typedef struct {
    /* 0x00 */ u8 next;
    /* 0x01 */ u8 prev;
    /* 0x02 */ s16 idx;
    /* 0x04 */ f32 dist;
} HmfSortNode;

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ char unk02[0x42];
    /* 0x44 */ Mtx *unk44;
    /* 0x48 */ HmfData *unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ s32 unk54;
} HmfSortEntry;

extern s32 Hu3DModelAttrCur;

// Add an object to the draw list of its microcode. Flagged objects are sorted by distance.
void Hu3DObjQueue(HmfData *hmf, s16 objIdx, Mtx *mtx, Mtx *mtxF) {
    f32(*mf)[4] = (f32(*)[4])mtxF;
    HmfSortNode *nodes;
    HmfSortNode *node;
    HmfSortEntry *entry;
    s16 kind;
    s16 count;
    s16 i;
    s32 flags;
    f32 dist;
    f32 x, y, z;

    kind = hmf->unk00;
    count = Hu3DSortListNumTbl[kind];
    if (count >= Hu3DSortListSizeTbl[kind]) {
        osSyncPrintf("Model Object Entry Over!! UCODE%d\n", kind);
        return;
    }
    nodes = (HmfSortNode *)Hu3DSortList[kind];
    if (hmf->unk60[objIdx].unk50 & 0x81210000) {
        x = mf[3][0];
        y = mf[3][1];
        z = mf[3][2];
        dist = x * x + y * y + z * z;
        if (dist != 0.0f) {
            dist = HuSqrtf(dist);
        } else {
            dist = 0.0f;
        }
        flags = hmf->unk60[objIdx].unk50;
        if (flags & 0x80210000) {
            dist = 100000.0f - dist;
        } else if (flags & 0x01000000) {
            dist = -dist;
        }
        for (i = nodes[0].next; nodes[i].next != 0; i = nodes[i].next) {
            if (dist < nodes[i].dist) {
                break;
            }
        }
    } else {
        i = nodes[0].next;
        dist = 0.0f;
    }
    hmf->unk60[objIdx].unk1D = count;
    i = nodes[i].prev;
    node = &nodes[count];
    node->prev = i;
    node->next = nodes[i].next;
    nodes[i].next = count;
    nodes[node->next].prev = count;
    Hu3DSortListNumTbl[kind]++;
    node->dist = dist;
    entry = &((HmfSortEntry *)Hu3DSortEntryTbl)[Hu3DSortEntryNum];
    node->idx = Hu3DSortEntryNum++;
    entry->unk44 = mtx;
    entry->unk48 = hmf;
    entry->unk00 = objIdx;
    entry->unk50 = Hu3DModelAttrCur;
    entry->unk4C = hmf->unk60[objIdx].unk50;
    entry->unk54 = hmf->unkD0;
}

extern u16 Hu3DLightColR;
extern u16 Hu3DLightColG;
extern u16 Hu3DLightColB;
extern u16 Hu3DAmbColB;
extern u16 Hu3DAmbColG;
extern u16 Hu3DAmbColR;
extern u8 D_800CD2A0_main;
extern u8 Hu3DFilterModeLast;
extern u8 D_800D211C_main;
extern Light *Hu3DLightP;
extern u64 Hu3DRenderModeLast;
extern u64 Hu3DCombineCur;
void HmfLightExec(s16);
void Hu3DCamScissorApply(s16 camIndex, Gfx **dispList);
u8 HuGfxTaskQueue(void *dispList, u16 ucode, s32 flags, void *doneQueue, s32 doneMsg);
void Hu3DLightColorApply(Gfx **gfx, s16 n, u32 color);
void Hu3DFilterShadeSet(u32 flags);
void Hu3DClipRatioApply(void);

// Draw the sorted lists for one camera. Returns where the last graphics task starts.
Gfx *Hu3DSortListDraw(s16 camera, Gfx *setup, Gfx *init) {
    s16 numLights;
    s16 drawn;
    u8 r;
    u8 g;
    u8 b;
    Gfx *start;
    s32 flush;
    HmfSortNode *node;
    HmfSortEntry *entry;
    HmfData *hmf;
    s16 i;
    s16 j;
    s16 k;
    s16 n;
    s16 prev;

    start = gMainGfxPos;
    if (init != NULL) {
        gSPDisplayList(gMainGfxPos++, init);
    }
    flush = Hu3DSortCameraNo != 0;
    HmfLightExec(camera);
    r = Hu3DLightP->l.col[0];
    g = Hu3DLightP->l.col[1];
    b = Hu3DLightP->l.col[2];
    numLights = *(s16 *)Hu3DLightWork + 1;
    for (i = 0, drawn = 0; i < 8; i++) {
        if (Hu3DSortListNumTbl[i] == 2) {
            continue;
        }
        if (flush) {
            gDPFullSync(gMainGfxPos++);
            gSPEndDisplayList(gMainGfxPos++);
            HuGfxTaskQueue(start, Hu3DSortCameraNo, 0, NULL, 0);
            start = gMainGfxPos;
        }
        Hu3DCamScissorApply(camera, &gMainGfxPos);
        drawn++;
        flush = 1;
        Hu3DSortCameraNo = i;
        gSPDisplayList(gMainGfxPos++, setup);
        Hu3DCombineCur = Hu3DRenderModeLast = 0xFFFFFFFF;
        Hu3DObjFlagsLast = -1;
        Hu3DTexLast = 0;
        gSPNumLights(gMainGfxPos++, numLights - 1);
        for (k = 1; k < numLights; k++) {
            gSPLight(gMainGfxPos++, &Hu3DLightP[k], k);
        }
        gSPLight(gMainGfxPos++, &Hu3DLightP[0], numLights);
        Hu3DFilterModeLast = D_800D211C_main = D_800CD2A0_main = 0xFF;
        Hu3DClipRatioApply();
        prev = -1;
        node = &((HmfSortNode *)Hu3DSortList[i])[((HmfSortNode *)Hu3DSortList[i])->next];
        n = Hu3DSortListNumTbl[i];
        for (j = 2; j < n; j++) {
            entry = &((HmfSortEntry *)Hu3DSortEntryTbl)[node->idx];
            hmf = entry->unk48;
            Hu3DLightColR = r;
            Hu3DLightColG = g;
            Hu3DLightColB = b;
            Hu3DAmbColR = Hu3DAmbColG = Hu3DAmbColB = 0;
            Hu3DLightColorApply(&gMainGfxPos, numLights, (Hu3DLightColR << 24) + (Hu3DLightColG << 16) + (Hu3DLightColB << 8));
            Hu3DLightColorApply(&gMainGfxPos, 1, 0);
            if (entry->unk54) {
                gSPLight(gMainGfxPos++, &((HmfData_UnkD0 *)hmf->unkD0)->light[Hu3DBufNo], 2);
            }
            if (prev != entry->unk4C) {
                prev = entry->unk4C;
                Hu3DFilterShadeSet((u16)prev);
            }
            gSPMatrix(gMainGfxPos++, osVirtualToPhysical(entry->unk44), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            Hu3DModelAttrCur = entry->unk50;
            Hu3DObjDraw(hmf, entry->unk00, (UnkHmfDrawArg *)entry);
            if (entry->unk54) {
                gSPLight(gMainGfxPos++, &Hu3DLightP[2], 2);
            }
            node = &((HmfSortNode *)Hu3DSortList[i])[node->next];
            if (node->next == 0) {
                break;
            }
        }
    }
    if (drawn == 0) {
        gSPDisplayList(gMainGfxPos++, setup);
        gSPNumLights(gMainGfxPos++, numLights - 1);
        for (k = 1; k < numLights; k++) {
            gSPLight(gMainGfxPos++, &Hu3DLightP[k], k);
        }
        gSPLight(gMainGfxPos++, &Hu3DLightP[0], numLights);
    }
    return start;
}

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2[4];
    /* 0x0A */ u8 unkA;
    /* 0x0C */ HmfData_Unk88_Entry *unkC;
    /* 0x10 */ HmfData_Unk84_Entry *unk10;
} UnkHmfPoly; // size: 0x14

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s16 unk4[10];
} UnkHmfPolyInfo; // size: 0x18

extern HmfModelData_Unk64_Unk60_Struct *Hu3DObjAttrCur;
extern s32 Hu3DTlutModeCur;
extern s16 Hu3DBatchPolyNum;
extern s16 Hu3DVtxStart;
extern u8 D_800A0AD8_main[];
extern UnkHmfPoly Hu3DPolyBatch[];
typedef struct HmfTexture {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ u8 fmt;
    /* 0x1D */ u8 siz;
    /* 0x1E */ s16 numColors;
    /* 0x20 */ char unk20[4];
    /* 0x24 */ u16 width;
    /* 0x26 */ u16 height;
    /* 0x28 */ void *img;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ struct HmfTexture *pal;
} HmfTexture;

void Hu3DMaterialSet(HmfData *hmf, s32 *flags);
void Hu3DObjBBoxVtxAdd(HmfData *hmf, s16 idx);

// Write the display list and vertices of one object from its faces.
void Hu3DObjBuild(HmfData *hmf, s16 idx) {
    s16 i;
    s16 count;
    u16 maxVtx;
    HmfData_Unk88_Entry *prevMat;
    HmfData_Unk84_Entry *prevTex;
    HmfModelData_Unk64_Unk60_Unk54_Struct *node;
    HmfData_Unk88_Entry *mat;
    HmfData_Unk84_Entry *tex;
    s32 flags;
    s16 hasInfo;
    s16 lit;
    s16 prevLit;
    s16 flush;
    UnkHmfPoly *poly;
    s16 n;
    s16 j;
    s16 k;
    s16 *pos;
    s8 *col;
    s16 tw;
    s16 th;
    s16 s;
    s16 t;
    Vtx *v;
    s16 vi;

    Hu3DObjAttrCur = &hmf->unk60[idx];
    count = Hu3DObjAttrCur->unk22;
    Hu3DBatchPolyNum = 0;
    Hu3DTlutModeCur = -1;
    Hu3DVtxStart = Hu3DVtxNum;
    node = Hu3DObjAttrCur->unk54;
    prevMat = &hmf->unk88[node->unk30];
    flags = Hu3DObjAttrCur->unk50 &= ~0x40000;
    hasInfo = (flags & 0x6020000) == 0x20000;
    if ((Hu3DModelAttrCur & 0x2001) == 0x2001) {
        Hu3DObjBBoxVtxAdd(hmf, idx);
    }
    prevLit = lit = node->unk00 & 0x80;
    if (lit) {
        gSPClearGeometryMode(gMainGfxPos++, G_LIGHTING);
    } else {
        gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING);
    }
    if (node->unk32 >= 0) {
        prevTex = &hmf->unk84[node->unk32];
    } else {
        prevTex = (HmfData_Unk84_Entry *)-1;
    }
    maxVtx = D_800A0AD8_main[(Hu3DModelAttrCur & 0x1C00U) >> 10];
    for (i = 0, flush = 0; i < count; i++) {
        node = &hmf->unk60[idx].unk54[i];
        if (node->unk00 < 3) {
            continue;
        }
        mat = &hmf->unk88[node->unk30];
        if (node->unk32 >= 0) {
            tex = &hmf->unk84[node->unk32];
        } else {
            tex = (HmfData_Unk84_Entry *)-1;
        }
        lit = node->unk00 & 0x80;
        if (Hu3DVtxNum - Hu3DVtxStart > maxVtx || prevMat != mat || prevTex != tex || Hu3DBatchPolyNum >= 0x30 ||
            lit != prevLit || flush) {
            prevMat = mat;
            prevTex = tex;
            Hu3DMaterialSet(hmf, &Hu3DObjAttrCur->unk50);
            if (lit != prevLit) {
                if (lit) {
                    gSPClearGeometryMode(gMainGfxPos++, G_LIGHTING);
                } else {
                    gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING);
                }
                prevLit = lit;
            }
            Hu3DBatchPolyNum = 0;
            flush = 0;
        }
        poly = &Hu3DPolyBatch[Hu3DBatchPolyNum];
        n = poly->unk0 = (u8)(node->unk00 & 0x7F);
        if (n == 2) {
            continue;
        }
        poly->unkC = mat;
        poly->unk10 = tex;
        if (tex != (HmfData_Unk84_Entry *)-1) {
            tw = tex->unkC->unk_24 << 5;
            th = tex->unkC->unk_26 << 5;
            if (tex->unkC->unk_1F & 1) {
                flush = 1;
            }
        } else {
            tw = th = 0;
        }
        if (hasInfo) {
            ((UnkHmfPolyInfo *)hmf->unkB0)[(s16)Hu3DPolyInfoNo].unk0 = n;
            ((UnkHmfPolyInfo *)hmf->unkB0)[(s16)Hu3DPolyInfoNo].unk1 = node->unk01;
            ((UnkHmfPolyInfo *)hmf->unkB0)[(s16)Hu3DPolyInfoNo].unk2 = node->unk02;
            ((UnkHmfPolyInfo *)hmf->unkB0)[(s16)Hu3DPolyInfoNo].unk3 = node->unk03;
        }
        for (j = 0; j < n; j++) {
            k = node->unk04[j];
            pos = (s16 *)hmf->unk50 + k * 3;
            if (lit) {
                col = (s8 *)&hmf->unk88[node->unk2C[j]].unk05;
            } else {
                col = (s8 *)hmf->unk54 + k * 3;
            }
            s = node->unk0C[j] * tw;
            t = node->unk1C[j] * th;
            vi = Hu3DVtxNum;
            v = &((Vtx *)Hu3DVtxBuf)[vi - 1];
            if (flags & 0x20000) {
                if (hasInfo) {
                    ((UnkHmfPolyInfo *)hmf->unkB0)[(s16)Hu3DPolyInfoNo].unk4[j] = vi;
                }
                vi = Hu3DVtxStart;
            } else {
                for (vi = Hu3DVtxNum - 1; vi >= Hu3DVtxStart; vi--, v--) {
                    if (v->n.ob[0] == pos[0] && v->n.ob[1] == pos[1] && v->n.ob[2] == pos[2] && v->n.n[0] == col[0] &&
                        v->n.n[1] == col[1] && v->n.n[2] == col[2] && v->n.tc[0] == s && v->n.tc[1] == t) {
                        break;
                    }
                }
            }
            if (vi <= Hu3DVtxStart) {
                v = (Vtx *)Hu3DVtxBuf + Hu3DVtxNum;
                v->n.ob[0] = pos[0];
                v->n.ob[1] = pos[1];
                v->n.ob[2] = pos[2];
                v->n.n[0] = col[0];
                v->n.n[1] = col[1];
                v->n.n[2] = col[2];
                v->n.tc[0] = s;
                v->n.tc[1] = t;
                v->n.a = 0xFF;
                poly->unk2[j] = Hu3DVtxNum - Hu3DVtxStart;
                poly->unkA = lit;
                if (hmf->unk5C != NULL) {
                    hmf->unk5C[k] = Hu3DVtxNum;
                }
                Hu3DVtxNum++;
            } else {
                poly->unk2[j] = vi - Hu3DVtxStart;
                if (hmf->unk5C != NULL) {
                    hmf->unk5C[k] = vi;
                }
            }
        }
        if (hasInfo) {
            Hu3DPolyInfoNo++;
        }
        Hu3DBatchPolyNum++;
    }
    if (Hu3DVtxNum != Hu3DVtxStart) {
        if (lit != prevLit) {
            if (lit) {
                gSPClearGeometryMode(gMainGfxPos++, G_LIGHTING);
            } else {
                gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING);
            }
        }
        Hu3DMaterialSet(hmf, &Hu3DObjAttrCur->unk50);
        if (lit) {
            gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING);
        }
    }
}

extern s32 Hu3DModelAttrCur;
extern u16 Hu3DLightColR;
extern u16 Hu3DLightColG;
extern u16 Hu3DLightColB;
extern u16 Hu3DAmbColB;
extern u16 Hu3DAmbColG;
extern u16 Hu3DAmbColR;
extern s32 Hu3DTexLast;
extern Gfx *Hu3DBuildGfxPos;
extern u8 D_800D5544_main;
extern s32 D_800CC0AC_main;
extern u32 Hu3DTexLoadSiz;
extern u32 Hu3DTexLoadIncr;
extern u32 Hu3DTexLoadShift;
extern u32 D_800D6A20_main;
extern u32 D_800C952C_main;
void Hu3DRenderModeSet(HmfData_Unk88_Entry *mat, HmfData_Unk84_Entry *tex, u32 flags);
void Hu3DLightColorApply(Gfx **gfx, s16 n, u32 color);

#ifndef TEX_MASK
#define TEX_MASK(n) ((n) < 3 ? 1 : (n) < 5 ? 2 \
                               : (n) < 9   ? 3 \
                               : (n) < 17  ? 4 \
                               : (n) < 33  ? 5 \
                               : (n) < 65  ? 6 \
                               : (n) < 129 ? 7 \
                               : (n) < 257 ? 8 \
                                           : 9)
#endif

// Set up material and texture for the next batch of faces.
void Hu3DMaterialSet(HmfData *hmf, s32 *flags) {
    HmfData_Unk88_Entry *mat;
    HmfData_Unk84_Entry *tex;
    HmfData_Unk84_Entry2 *tex2;
    Gfx **gfx;
    void *img;
    void *pal;
    u16 r;
    u16 g;
    u16 b;
    s16 flag;
    s16 minS;
    s16 maxS;
    s16 minT;
    s16 maxT;
    s16 s;
    s16 t;
    s16 i;
    Vtx *v;
    UnkHmfPoly *p;

    if (Hu3DBatchPolyNum == 0) {
        return;
    }
    mat = Hu3DPolyBatch[0].unkC;
    tex = Hu3DPolyBatch[0].unk10;
    if (!(*flags & 0x06000000)) {
        Hu3DRenderModeSet(mat, tex, *flags);
        r = g = b = 0;
        if (tex == (HmfData_Unk84_Entry *)-1) {
            flag = 0;
            if (Hu3DModelAttrCur & 0x200) {
                r = mat->unk01 * Hu3DMatColScale;
                if (r > 255) {
                    r = 255;
                }
                g = mat->unk02 * Hu3DMatColScale;
                if (g > 255) {
                    g = 255;
                }
                b = mat->unk03 * Hu3DMatColScale;
                if (b > 255) {
                    b = 255;
                }
                if (Hu3DLightColR != r || Hu3DLightColG != g || Hu3DLightColB != b) {
                    Hu3DLightColR = r;
                    Hu3DLightColG = g;
                    Hu3DLightColB = b;
                    Hu3DLightColorApply(&gMainGfxPos, *(s16 *)Hu3DLightWork + 1,
                                       (Hu3DLightColR << 24) + (Hu3DLightColG << 16) + (Hu3DLightColB << 8));
                    flag = 1;
                }
            }
            r = mat->unk05 * Hu3DAmbColScale;
            if (r > 255) {
                r = 255;
            }
            g = mat->unk06 * Hu3DAmbColScale;
            if (g > 255) {
                g = 255;
            }
            b = mat->unk07 * Hu3DAmbColScale;
            if (b > 255) {
                b = 255;
            }
            if (Hu3DAmbColR != r || Hu3DAmbColG != g || Hu3DAmbColB != b) {
                Hu3DAmbColR = r;
                Hu3DAmbColG = g;
                Hu3DAmbColB = b;
                Hu3DLightColorApply(&gMainGfxPos, 1, (Hu3DAmbColR << 24) + (Hu3DAmbColG << 16) + (Hu3DAmbColB << 8));
                flag = 1;
            }
            if (flag) {
                gDPPipeSync(gMainGfxPos++);
            }
        } else {
            tex2 = tex->unkC;
            if (tex2->unk_1F & 1) {
                minS = minT = 32000;
                maxS = maxT = -32000;
                v = (Vtx *)Hu3DVtxBuf + Hu3DVtxStart;
                for (i = 0; i < Hu3DVtxNum - Hu3DVtxStart; i++, v++) {
                    t = v->v.tc[1];
                    s = v->v.tc[0];
                    if (minS > s) {
                        minS = s;
                    }
                    if (maxS < s) {
                        maxS = s;
                    }
                    if (minT > t) {
                        minT = t;
                    }
                    if (maxT < t) {
                        maxT = t;
                    }
                }
                minS >>= 5;
                minT >>= 5;
                maxS >>= 5;
                maxT >>= 5;
                flag = 1;
            } else {
                maxS = minS = maxT = minT = 0;
                flag = 0;
            }
            switch ((s8)tex->unk0[0]) {
                case 0x2A:
                case 0x2B:
                    r = mat->unk01 * Hu3DMatColScale;
                    if (r > 255) {
                        r = 255;
                    }
                    g = mat->unk02 * Hu3DMatColScale;
                    if (g > 255) {
                        g = 255;
                    }
                    b = mat->unk03 * Hu3DMatColScale;
                    if (b > 255) {
                        b = 255;
                    }
                    break;
                case 0x29:
                    r = Hu3DMatColScale * 255.0f;
                    if (r > 255) {
                        r = 255;
                    }
                    g = b = r;
                    break;
            }
            if ((Hu3DModelAttrCur & 0x200) && (Hu3DLightColR != r || Hu3DLightColG != g || Hu3DLightColB != b)) {
                Hu3DLightColR = r;
                Hu3DLightColG = g;
                Hu3DLightColB = b;
                Hu3DLightColorApply(&gMainGfxPos, *(s16 *)Hu3DLightWork + 1,
                                   (Hu3DLightColR << 24) + (Hu3DLightColG << 16) + (Hu3DLightColB << 8));
            }
            switch ((s8)tex->unk0[0]) {
                case 0x2B:
                    r = tex->unk5[0] * Hu3DAmbColScale;
                    if (r > 255) {
                        r = 255;
                    }
                    g = tex->unk5[1] * Hu3DAmbColScale;
                    if (g > 255) {
                        g = 255;
                    }
                    b = tex->unk5[2] * Hu3DAmbColScale;
                    if (b > 255) {
                        b = 255;
                    }
                    break;
                case 0x29:
                    r = Hu3DAmbColScale * 255.0f;
                    if (r > 255) {
                        r = 255;
                    }
                    g = b = r;
                    break;
                default:
                    r = mat->unk05 * Hu3DAmbColScale;
                    if (r > 255) {
                        r = 255;
                    }
                    g = mat->unk06 * Hu3DAmbColScale;
                    if (g > 255) {
                        g = 255;
                    }
                    b = mat->unk07 * Hu3DAmbColScale;
                    if (b > 255) {
                        b = 255;
                    }
                    break;
            }
            if (Hu3DAmbColR != r || Hu3DAmbColG != g || Hu3DAmbColB != b) {
                Hu3DAmbColR = r;
                Hu3DAmbColG = g;
                Hu3DAmbColB = b;
                Hu3DLightColorApply(&gMainGfxPos, 1, (Hu3DAmbColR << 24) + (Hu3DAmbColG << 16) + (Hu3DAmbColB << 8));
            }
            if (flag || (tex != (HmfData_Unk84_Entry *)Hu3DTexLast && !(*flags & 0x08000000))) {
                Hu3DTexLast = (s32)tex;
                if ((s8)tex->unk3 != -1) {
                    img = (void *)((s8)tex->unk3 << 24);
                    *flags |= 0x40000;
                    gfx = &gMainGfxPos;
                    D_800D5544_main = 1;
                } else {
                    img = tex2->unk_28;
                    if (D_800D5544_main == 0 && !(Hu3DModelAttrCur & 0x2000) && !flag) {
                        gfx = &Hu3DBuildGfxPos;
                        D_800CC0AC_main = Hu3DTexLast;
                    } else {
                        gfx = &gMainGfxPos;
                    }
                }
                if (tex2->unk_1C != G_IM_FMT_CI) {
                    if (Hu3DTlutModeCur != G_TT_NONE) {
                        Hu3DTlutModeCur = G_TT_NONE;
                        gDPSetTextureLUT(gMainGfxPos++, G_TT_NONE);
                    }
                    if (tex2->unk_1D != G_IM_SIZ_4b) {
                        if (tex2->unk_1F & 1) {
                            gDPSetTextureImage((*gfx)++, tex2->unk_1C, tex2->unk_1D, tex2->unk_24, img);
                            switch (tex2->unk_1D) {
                                case G_IM_SIZ_16b:
                                    Hu3DTexLoadIncr = 2;
                                    D_800D6A20_main = 2;
                                    break;
                                case G_IM_SIZ_8b:
                                    Hu3DTexLoadIncr = 1;
                                    D_800D6A20_main = 1;
                                    break;
                                case G_IM_SIZ_4b:
                                    Hu3DTexLoadIncr = 0;
                                    D_800D6A20_main = 0;
                                    break;
                                default:
                                    Hu3DTexLoadIncr = 2;
                                    D_800D6A20_main = 2;
                                    break;
                            }
                            gDPSetTile((*gfx)++, tex2->unk_1C, tex2->unk_1D, (((maxS - minS + 1) * Hu3DTexLoadIncr) + 7) >> 3, 0,
                                       G_TX_LOADTILE, 0, tex->unk0[2], TEX_MASK(tex2->unk_26), 0, tex->unk0[1],
                                       TEX_MASK(tex2->unk_24), 0);
                            gDPLoadSync((*gfx)++);
                            gDPLoadTile((*gfx)++, G_TX_LOADTILE, minS << G_TEXTURE_IMAGE_FRAC, minT << G_TEXTURE_IMAGE_FRAC,
                                        maxS << G_TEXTURE_IMAGE_FRAC, maxT << G_TEXTURE_IMAGE_FRAC);
                            gDPPipeSync((*gfx)++);
                            gDPSetTile((*gfx)++, tex2->unk_1C, tex2->unk_1D, (((maxS - minS + 1) * D_800D6A20_main) + 7) >> 3, 0,
                                       G_TX_RENDERTILE, 0, tex->unk0[2], TEX_MASK(tex2->unk_26), 0, tex->unk0[1],
                                       TEX_MASK(tex2->unk_24), 0);
                            gDPSetTileSize((*gfx)++, G_TX_RENDERTILE, minS << G_TEXTURE_IMAGE_FRAC, minT << G_TEXTURE_IMAGE_FRAC,
                                           maxS << G_TEXTURE_IMAGE_FRAC, maxT << G_TEXTURE_IMAGE_FRAC);
                        } else {
                            switch (tex2->unk_1D) {
                                case G_IM_SIZ_16b:
                                    Hu3DTexLoadSiz = G_IM_SIZ_16b;
                                    Hu3DTexLoadIncr = 0;
                                    D_800D6A20_main = 2;
                                    D_800C952C_main = 2;
                                    Hu3DTexLoadShift = 0;
                                    break;
                                case G_IM_SIZ_8b:
                                    Hu3DTexLoadSiz = G_IM_SIZ_16b;
                                    Hu3DTexLoadIncr = 1;
                                    D_800D6A20_main = 1;
                                    D_800C952C_main = 1;
                                    Hu3DTexLoadShift = 1;
                                    break;
                                case G_IM_SIZ_4b:
                                    Hu3DTexLoadSiz = G_IM_SIZ_16b;
                                    Hu3DTexLoadIncr = 3;
                                    D_800D6A20_main = 0;
                                    D_800C952C_main = 0;
                                    Hu3DTexLoadShift = 2;
                                    break;
                                default:
                                    Hu3DTexLoadSiz = G_IM_SIZ_32b;
                                    Hu3DTexLoadIncr = 0;
                                    D_800D6A20_main = 4;
                                    D_800C952C_main = 2;
                                    Hu3DTexLoadShift = 0;
                                    break;
                            }
                            gDPSetTextureImage((*gfx)++, tex2->unk_1C, Hu3DTexLoadSiz, 1, img);
                            gDPSetTile((*gfx)++, tex2->unk_1C, Hu3DTexLoadSiz, 0, 0, G_TX_LOADTILE, 0, tex->unk0[2],
                                       TEX_MASK(tex2->unk_26), 0, tex->unk0[1], TEX_MASK(tex2->unk_24), 0);
                            gDPLoadSync((*gfx)++);
                            gDPLoadBlock((*gfx)++, G_TX_LOADTILE, 0, 0,
                                         ((tex2->unk_24 * tex2->unk_26 + Hu3DTexLoadIncr) >> Hu3DTexLoadShift) - 1,
                                         ((1 << G_TX_DXT_FRAC) + MAX(1, tex2->unk_24 * D_800D6A20_main / 8) - 1) /
                                             MAX(1, tex2->unk_24 * D_800D6A20_main / 8));
                            gDPPipeSync((*gfx)++);
                            gDPSetTile((*gfx)++, tex2->unk_1C, tex2->unk_1D, ((tex2->unk_24 * D_800C952C_main) + 7) >> 3, 0,
                                       G_TX_RENDERTILE, 0, tex->unk0[2], TEX_MASK(tex2->unk_26), 0, tex->unk0[1],
                                       TEX_MASK(tex2->unk_24), 0);
                            gDPSetTileSize((*gfx)++, G_TX_RENDERTILE, 0, 0, (tex2->unk_24 - 1) << G_TEXTURE_IMAGE_FRAC,
                                           (tex2->unk_26 - 1) << G_TEXTURE_IMAGE_FRAC);
                        }
                    } else if (tex2->unk_24 < 16) {
                        gDPLoadTextureTile_4b((*gfx)++, img, tex2->unk_1C, tex2->unk_24, tex2->unk_26, 0, 0, tex2->unk_24,
                                              tex2->unk_26, 0, tex->unk0[1], tex->unk0[2], TEX_MASK(tex2->unk_24),
                                              TEX_MASK(tex2->unk_26), 0, 0);
                    } else if (tex2->unk_1F & 1) {
                        gDPLoadTextureTile_4b((*gfx)++, img, tex2->unk_1C, tex2->unk_24, tex2->unk_26, minS, minT, maxS + 1,
                                              maxT + 1, 0, tex->unk0[1], tex->unk0[2], TEX_MASK(tex2->unk_24),
                                              TEX_MASK(tex2->unk_26), 0, 0);
                    } else {
                        gDPLoadTextureBlock_4b((*gfx)++, img, tex2->unk_1C, tex2->unk_24, tex2->unk_26, 0, tex->unk0[1],
                                               tex->unk0[2], TEX_MASK(tex2->unk_24), TEX_MASK(tex2->unk_26), 0, 0);
                    }
                } else {
                    if ((s8)tex->unk4 != -1) {
                        pal = (void *)((s8)tex->unk4 << 24);
                        *flags |= 0x40000;
                        gfx = &gMainGfxPos;
                        D_800D5544_main = 1;
                    } else {
                        pal = ((HmfTexture *)tex2->unk_30)->img;
                        if (D_800D5544_main == 0 && !(Hu3DModelAttrCur & 0x2000) && !flag) {
                            gfx = &Hu3DBuildGfxPos;
                            D_800CC0AC_main = Hu3DTexLast;
                        } else {
                            gfx = &gMainGfxPos;
                        }
                    }
                    if (Hu3DTlutModeCur != G_TT_RGBA16) {
                        Hu3DTlutModeCur = G_TT_RGBA16;
                        gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
                    }
                    if (((HmfTexture *)tex2->unk_30)->numColors <= 16) {
                        gDPLoadTLUT_pal16((*gfx)++, 0, pal);
                        if (tex2->unk_24 < 16) {
                            gDPLoadTextureTile_4b((*gfx)++, img, tex2->unk_1C, tex2->unk_24, tex2->unk_26, 0, 0, tex2->unk_24,
                                                  tex2->unk_26, 0, tex->unk0[1], tex->unk0[2], TEX_MASK(tex2->unk_24),
                                                  TEX_MASK(tex2->unk_26), 0, 0);
                        } else if (tex2->unk_1F & 1) {
                            gDPLoadTextureTile_4b((*gfx)++, img, tex2->unk_1C, tex2->unk_24, tex2->unk_26, minS, minT,
                                                  maxS + 1, maxT + 1, 0, tex->unk0[1], tex->unk0[2], TEX_MASK(tex2->unk_24),
                                                  TEX_MASK(tex2->unk_26), 0, 0);
                        } else {
                            gDPLoadTextureBlock_4b((*gfx)++, img, tex2->unk_1C, tex2->unk_24, tex2->unk_26, 0, tex->unk0[1],
                                                   tex->unk0[2], TEX_MASK(tex2->unk_24), TEX_MASK(tex2->unk_26), 0, 0);
                        }
                    } else {
                        gDPLoadTLUT_pal256((*gfx)++, pal);
                        if (tex2->unk_24 < 8) {
                            gfx = &gMainGfxPos;
                            gDPLoadTextureTile((*gfx)++, img, tex2->unk_1C, G_IM_SIZ_8b, tex2->unk_24, tex2->unk_26, 0, 0,
                                               tex2->unk_24, tex2->unk_26, 0, tex->unk0[1], tex->unk0[2],
                                               TEX_MASK(tex2->unk_24), TEX_MASK(tex2->unk_26), 0, 0);
                        } else if (tex2->unk_1F & 1) {
                            gDPLoadTextureTile((*gfx)++, img, tex2->unk_1C, G_IM_SIZ_8b, tex2->unk_24, tex2->unk_26, minS, minT,
                                               maxS, maxT, 0, tex->unk0[1], tex->unk0[2], TEX_MASK(tex2->unk_24),
                                               TEX_MASK(tex2->unk_26), 0, 0);
                        } else {
                            gDPLoadTextureBlock((*gfx)++, img, tex2->unk_1C, G_IM_SIZ_8b, tex2->unk_24, tex2->unk_26, 0,
                                                tex->unk0[1], tex->unk0[2], TEX_MASK(tex2->unk_24), TEX_MASK(tex2->unk_26),
                                                0, 0);
                        }
                    }
                }
                D_800D5544_main = 1;
            }
        }
    }
    if (Hu3DVtxNum - Hu3DVtxStart > 32) {
        gSPVertex(gMainGfxPos++, (Vtx *)0x01000000 + Hu3DVtxStart, 32, 0);
        gSPVertex(gMainGfxPos++, (Vtx *)(((Hu3DVtxStart + 32) << 4) + 0x01000000), Hu3DVtxNum - Hu3DVtxStart - 32, 32);
    } else {
        gSPVertex(gMainGfxPos++, (Vtx *)0x01000000 + Hu3DVtxStart, Hu3DVtxNum - Hu3DVtxStart, 0);
    }
    for (i = 0, p = Hu3DPolyBatch; i < Hu3DBatchPolyNum; i++) {
        if (p->unk0 == 3) {
            if (i + 1 < Hu3DBatchPolyNum && p[1].unk0 == p->unk0) {
                gSP2Triangles(gMainGfxPos++, p->unk2[0], p->unk2[1], p->unk2[2], 0, p[1].unk2[0], p[1].unk2[1], p[1].unk2[2], 0);
                i++;
                p += 2;
                continue;
            }
            gSP1Triangle(gMainGfxPos++, p->unk2[0], p->unk2[1], p->unk2[2], 0);
        } else {
            gSP1Quadrangle(gMainGfxPos++, p->unk2[0], p->unk2[1], p->unk2[2], p->unk2[3], 0);
        }
        p++;
    }
    Hu3DVtxStart = Hu3DVtxNum;
}

extern s16 Hu3DVtxStart;

// Add the eight corners of the object's bounding box, used to cull it off screen.
void Hu3DObjBBoxVtxAdd(HmfData *hmf, s16 idx) {
    s16 *p;

    gSPClearGeometryMode(gMainGfxPos++, G_LIGHTING);
    p = (s16 *)((Vtx *)Hu3DVtxBuf + Hu3DVtxNum++);
    *p++ = hmf->unk60[idx].unk42;
    *p++ = hmf->unk60[idx].unk44;
    *p = hmf->unk60[idx].unk46;
    p = (s16 *)((Vtx *)Hu3DVtxBuf + Hu3DVtxNum++);
    *p++ = hmf->unk60[idx].unk42;
    *p++ = hmf->unk60[idx].unk4A;
    *p = hmf->unk60[idx].unk46;
    p = (s16 *)((Vtx *)Hu3DVtxBuf + Hu3DVtxNum++);
    *p++ = hmf->unk60[idx].unk48;
    *p++ = hmf->unk60[idx].unk4A;
    *p = hmf->unk60[idx].unk46;
    p = (s16 *)((Vtx *)Hu3DVtxBuf + Hu3DVtxNum++);
    *p++ = hmf->unk60[idx].unk48;
    *p++ = hmf->unk60[idx].unk44;
    *p = hmf->unk60[idx].unk46;
    p = (s16 *)((Vtx *)Hu3DVtxBuf + Hu3DVtxNum++);
    *p++ = hmf->unk60[idx].unk42;
    *p++ = hmf->unk60[idx].unk44;
    *p = hmf->unk60[idx].unk4C;
    p = (s16 *)((Vtx *)Hu3DVtxBuf + Hu3DVtxNum++);
    *p++ = hmf->unk60[idx].unk42;
    *p++ = hmf->unk60[idx].unk4A;
    *p = hmf->unk60[idx].unk4C;
    p = (s16 *)((Vtx *)Hu3DVtxBuf + Hu3DVtxNum++);
    *p++ = hmf->unk60[idx].unk48;
    *p++ = hmf->unk60[idx].unk4A;
    *p = hmf->unk60[idx].unk4C;
    p = (s16 *)((Vtx *)Hu3DVtxBuf + Hu3DVtxNum++);
    *p++ = hmf->unk60[idx].unk48;
    *p++ = hmf->unk60[idx].unk44;
    *p = hmf->unk60[idx].unk4C;
    gSPVertex(gMainGfxPos++, (Vtx *)0x01000000 + Hu3DVtxStart, Hu3DVtxNum - Hu3DVtxStart, 0);
    Hu3DVtxStart = Hu3DVtxNum;
    gSPCullDisplayList(gMainGfxPos++, 0, 7);
}

#define RM_BLEND(m1b, m2a, m2b, flags, mode)                  \
    ((GBL_c1(G_BL_CLR_IN, m1b, m2a, m2b) | (flags) | (mode)) | \
     (GBL_c2(G_BL_CLR_IN, m1b, m2a, m2b) | (flags) | (mode)))
#define RM_BLEND_FOG(m1b, m2a, m2b, flags, mode) \
    (G_RM_FOG_SHADE_A | (GBL_c2(G_BL_CLR_IN, m1b, m2a, m2b) | (flags) | (mode)))
#define RM_XLU(flags, mode) RM_BLEND(G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA, flags, mode)
#define RM_OPA(flags, mode) RM_BLEND(G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM, flags, mode)
#define RM_PASS(flags, mode) RM_BLEND(G_BL_0, G_BL_CLR_IN, G_BL_1, flags, mode)
#define RM_FOG_XLU(flags, mode) RM_BLEND_FOG(G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA, flags, mode)
#define RM_FOG_OPA(flags, mode) RM_BLEND_FOG(G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM, flags, mode)
#define RM_FOG_PASS(flags, mode) RM_BLEND_FOG(G_BL_0, G_BL_CLR_IN, G_BL_1, flags, mode)

#define SET_COMBINE(hi, lo)   \
    {                         \
        cc = (u64)(hi) << 32; \
        cc |= (lo);           \
    }

// Set the render mode for a material.
void Hu3DRenderModeSet(HmfData_Unk88_Entry *mat, HmfData_Unk84_Entry *tex, u32 flags) {
    u8 mflags;
    s32 xlu;
    u64 cc;
    u64 om;
    s16 cvg;
    s32 zbits;
    Gfx *g;

    mflags = mat->unk09;
    if ((Hu3DModelAttrCur & 0x180) == 0x100) {
        xlu = ((flags >> 24) ^ 1) & 1;
    } else {
        xlu = Hu3DModelAttrCur & 0x180;
    }
    if (flags & 0x80000) {
        return;
    }
    if (Hu3DModelAttrCur & 0x80000) {
        SET_COMBINE(0xFCFFFFFF, 0xFFFFFFFF);
    } else if (Hu3DModelAttrCur & 0x10000) {
        SET_COMBINE(0xFC127E24, 0x55FDF2F9);
    } else if (flags & 0x200000) {
        SET_COMBINE(0xFCFFFFFF, 0xFFFE793C);
    } else if (tex == (HmfData_Unk84_Entry *)-1) {
        if (mat->unk09 & 1) {
            SET_COMBINE(0xFC327E64, 0xFFFFF7FB);
        } else {
            if (!(mflags & 4)) {
                gDPSetPrimColor(gMainGfxPos++, 0, 0, mat->unk05, mat->unk06, mat->unk07, 1);
            }
            if (!Hu3DFogF) {
                SET_COMBINE(0xFC327E64, 0xFFFFFDFE);
            } else {
                SET_COMBINE(0xFC327FFF, 0xFFFFFC38);
            }
        }
    } else if (tex->unkC->unk_1C == 3) {
        if (!Hu3DFogF) {
            SET_COMBINE(0xFC119623, 0xFF2FFFFF);
        } else {
            SET_COMBINE(0xFC1197FF, 0xFFFFFE38);
        }
        mflags |= 1;
    } else if (tex->unkC->unk_1C == 4) {
        if (!Hu3DFogF) {
            SET_COMBINE(0xFCFF97FF, 0xFF2DFEFF);
        } else {
            SET_COMBINE(0xFCFF97FF, 0xFFFDFE38);
        }
        mflags |= 1;
    } else if (tex->unkC->unk_1D == 3) {
        if (!Hu3DFogF) {
            SET_COMBINE(0xFC121624, 0xFF2FFFFF);
        } else {
            SET_COMBINE(0xFC1217FF, 0xFFFFFE38);
        }
        mflags |= 1;
    } else if (mflags & 1) {
        if (!Hu3DFogF) {
            SET_COMBINE(0xFC121624, 0xFF2FFFFF);
        } else {
            SET_COMBINE(0xFC1217FF, 0xFFFFFE38);
        }
    } else {
        if (!Hu3DFogF) {
            SET_COMBINE(0xFC127E24, 0xFFFFF3F9);
        } else {
            SET_COMBINE(0xFC127FFF, 0xFFFFF238);
        }
    }
    zbits = Hu3DModelAttrCur & 0x60;
    if (zbits == 0x20) {
        cvg = IM_RD | AA_EN;
    } else if (zbits == 0x40) {
        cvg = AA_EN;
    } else {
        cvg = 0;
    }
    if (Hu3DModelAttrCur & 0x80000) {
        om = RM_OPA(FORCE_BL | CVG_X_ALPHA | CVG_DST_SAVE | CLR_ON_CVG | IM_RD | Z_UPD | Z_CMP, 0);
    } else if (flags & 0x8000) {
        gDPSetBlendColor(gMainGfxPos++, 0, 0, 0, 1);
        gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
        if (!(mflags & 4)) {
            gDPSetPrimColor(gMainGfxPos++, 0, 0, mat->unk05, mat->unk06, mat->unk07, mat->unk0A);
        }
        om = tex == (HmfData_Unk84_Entry *)-1 ? 0x50007B : 0x50307B;
        Hu3DRenderModeLast = 0;
    } else if (flags & 0x200000) {
        om = RM_XLU(FORCE_BL | ALPHA_CVG_SEL | CVG_X_ALPHA | ZMODE_XLU | IM_RD | Z_CMP | AA_EN, 0);
    } else if ((s32)flags < 0) {
        if (mflags & 1) {
            gDPSetBlendColor(gMainGfxPos++, 0, 0, 0, 1);
            gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
            if (!(mflags & 4)) {
                gDPSetPrimColor(gMainGfxPos++, 0, 0, mat->unk05, mat->unk06, mat->unk07, mat->unk0A);
            }
            if (!Hu3DFogF) {
                om = RM_XLU(FORCE_BL | ZMODE_DEC | CVG_DST_WRAP | CLR_ON_CVG | IM_RD | Z_CMP | AA_EN, 0);
            } else {
                om = RM_FOG_XLU(FORCE_BL | ZMODE_DEC | CVG_DST_WRAP | CLR_ON_CVG | IM_RD | Z_CMP | AA_EN, 0);
            }
        } else {
            gDPSetAlphaCompare(gMainGfxPos++, G_AC_NONE);
            if (!Hu3DFogF) {
                om = RM_OPA(ALPHA_CVG_SEL | CVG_X_ALPHA | ZMODE_DEC | CVG_DST_WRAP | Z_CMP | AA_EN, cvg);
            } else {
                om = RM_FOG_OPA(ALPHA_CVG_SEL | CVG_X_ALPHA | ZMODE_DEC | CVG_DST_WRAP | Z_CMP | AA_EN, cvg);
            }
        }
        Hu3DObjAttrCur->unk1E = mat->unk00;
    } else if (mflags & 1) {
        gDPSetBlendColor(gMainGfxPos++, 0, 0, 0, 1);
        gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
        if (!(mflags & 4)) {
            gDPSetPrimColor(gMainGfxPos++, 0, 0, mat->unk05, mat->unk06, mat->unk07, mat->unk0A);
        }
        if (cvg != 0) {
            cvg |= CVG_DST_WRAP | CLR_ON_CVG;
        } else {
            cvg |= CVG_DST_FULL;
        }
        if (xlu) {
            if (!Hu3DFogF) {
                om = RM_XLU(FORCE_BL | ZMODE_XLU | IM_RD | Z_CMP, cvg);
            } else {
                om = RM_FOG_XLU(FORCE_BL | ZMODE_XLU | IM_RD | Z_CMP, cvg);
            }
        } else {
            if (!Hu3DFogF) {
                om = RM_XLU(FORCE_BL | IM_RD, cvg);
            } else {
                om = RM_FOG_XLU(FORCE_BL | IM_RD, cvg);
            }
        }
        Hu3DObjAttrCur->unk1E = mat->unk00;
    } else {
        gDPSetAlphaCompare(gMainGfxPos++, G_AC_NONE);
        if (tex == (HmfData_Unk84_Entry *)-1) {
            if (cvg == 0) {
                cvg |= CVG_DST_FULL;
            }
            if (xlu) {
                if (!Hu3DFogF) {
                    om = RM_OPA(ALPHA_CVG_SEL | Z_UPD | Z_CMP, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL | Z_UPD | Z_CMP, cvg);
                }
            } else {
                if (!Hu3DFogF) {
                    om = RM_OPA(ALPHA_CVG_SEL, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL, cvg);
                }
            }
        } else if (Hu3DModelAttrCur & 0x20000) {
            if (cvg == 0) {
                cvg |= CVG_DST_FULL;
            }
            if (xlu) {
                if (!Hu3DFogF) {
                    om = RM_OPA(ALPHA_CVG_SEL | Z_UPD | Z_CMP, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL | Z_UPD | Z_CMP, cvg);
                }
            } else {
                if (!Hu3DFogF) {
                    om = RM_OPA(ALPHA_CVG_SEL, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL, cvg);
                }
            }
        } else {
            if (xlu) {
                if (!Hu3DFogF) {
                    om = RM_OPA(ALPHA_CVG_SEL | CVG_X_ALPHA | Z_UPD | Z_CMP | AA_EN, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL | CVG_X_ALPHA | Z_UPD | Z_CMP | AA_EN, cvg);
                }
            } else {
                if (!Hu3DFogF) {
                    om = RM_PASS(FORCE_BL | ALPHA_CVG_SEL | CVG_X_ALPHA | AA_EN, cvg);
                } else {
                    om = RM_FOG_PASS(FORCE_BL | ALPHA_CVG_SEL | CVG_X_ALPHA | AA_EN, cvg);
                }
            }
        }
    }
    if (Hu3DCombineCur != cc || Hu3DRenderModeLast != om) {
        gDPPipeSync(gMainGfxPos++);
        if (Hu3DCombineCur != cc) {
            Hu3DCombineCur = cc;
            g = gMainGfxPos++;
            g->words.w0 = cc >> 32;
            g->words.w1 = cc;
        }
        if (Hu3DRenderModeLast != om) {
            gSPSetOtherMode(gMainGfxPos++, G_SETOTHERMODE_L, G_MDSFT_RENDERMODE, 29, om);
            Hu3DRenderModeLast = om;
        }
    }
}

#undef SET_COMBINE

extern s16 D_800A0AE0_main[];
extern u8 D_800CD2A0_main;
extern u8 Hu3DFilterModeLast;
extern u8 D_800D20A0_main;
extern u8 D_800D211C_main;

// Set texture filter and shading when they change.
void Hu3DFilterShadeSet(u32 flags) {
    u8 mode;

    mode = (flags >> 7) & 3;
    if (mode != Hu3DFilterModeLast) {
        Hu3DFilterModeLast = mode;
        gDPSetTextureFilter(gMainGfxPos++, D_800A0AE0_main[mode]);
    }
    if (D_800D20A0_main != D_800D211C_main) {
        D_800D211C_main = D_800D20A0_main;
        if (D_800D20A0_main == 0) {
            gSPSetGeometryMode(gMainGfxPos++, G_SHADING_SMOOTH);
        } else {
            gSPClearGeometryMode(gMainGfxPos++, G_SHADING_SMOOTH);
        }
    }
    mode = (flags >> 9) & 3;
    if (mode != D_800CD2A0_main) {
        D_800CD2A0_main = mode;
        switch (mode) {
            case 0:
                gDPSetColorDither(gMainGfxPos++, G_CD_DISABLE);
                break;
            case 1:
                gDPSetColorDither(gMainGfxPos++, G_CD_NOISE);
                break;
            case 2:
                gDPSetColorDither(gMainGfxPos++, G_CD_BAYER);
                break;
            case 3:
                gDPSetColorDither(gMainGfxPos++, G_CD_MAGICSQ);
                break;
        }
    }
    if (Hu3DFogF != 0) {
        gSPFogPosition(gMainGfxPos++, Hu3DFogMin, Hu3DFogMax);
        gDPSetFogColor(gMainGfxPos++, Hu3DFogColR, Hu3DFogColG, Hu3DFogColB, 0xFF);
    }
}

// Set the clip ratio.
void Hu3DClipRatioApply(void) {
    gMoveWd(gMainGfxPos++, G_MW_CLIP, G_MWO_CLIP_RNX, Hu3DClipRatioTbl[Hu3DClipRatioIdx * 2]);
    gMoveWd(gMainGfxPos++, G_MW_CLIP, G_MWO_CLIP_RNY, Hu3DClipRatioTbl[Hu3DClipRatioIdx * 2]);
    gMoveWd(gMainGfxPos++, G_MW_CLIP, G_MWO_CLIP_RPX, Hu3DClipRatioTbl[Hu3DClipRatioIdx * 2 + 1]);
    gMoveWd(gMainGfxPos++, G_MW_CLIP, G_MWO_CLIP_RPY, Hu3DClipRatioTbl[Hu3DClipRatioIdx * 2 + 1]);
}

// Set the render state for an object's flags, if they changed.
void Hu3DObjStateSet(s32 hmfAddr, u32 flags, s16 objIdx) {
    if (Hu3DObjFlagsLast != flags || (flags & 0x0E000000)) {
        Hu3DObjFlagsLast = flags;
        gSPDisplayList(gMainGfxPos++, D_800A0A80_main);
        if (flags & 0x2000) {
            gSPSetGeometryMode(gMainGfxPos++, G_CULL_BACK);
        }
        if (Hu3DFogF) {
            gDPSetCycleType(gMainGfxPos++, G_CYC_2CYCLE);
            gSPSetGeometryMode(gMainGfxPos++, G_FOG);
        }
        if (flags & 0x06000000) {
            Hu3DHiliteSet(hmfAddr, objIdx);
        } else if (flags & 0x08000000) {
            Hu3DReflectSet((HmfData *)hmfAddr, objIdx);
        }
    }
}

extern HuCamera *Hu3DCameraCur;

void Hu3DTexLoad(HmfTexture *tex, u8 cms, u8 cmt);
void guLookAtReflect(Mtx *m, LookAt *l, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp);

// Set up reflection mapping with the object's or model's texture.
void Hu3DReflectSet(HmfData *hmf, s16 index) {
    Mtx mtx;

    if (hmf->unk60[index].unk1C != 0xFF) {
        gDPPipeSync(gMainGfxPos++);
        guLookAtReflect(&mtx, (LookAt *)&Hu3DFrameCur->unk00[0x40],
                           Hu3DCameraCur->pos.x, Hu3DCameraCur->pos.y, Hu3DCameraCur->pos.z,
                           Hu3DCameraCur->at.x, Hu3DCameraCur->at.y, Hu3DCameraCur->at.z,
                           Hu3DCameraCur->up.x, Hu3DCameraCur->up.y, Hu3DCameraCur->up.z);
        gSPLookAt(gMainGfxPos++, &Hu3DFrameCur->unk00[0x40]);
        gSPTexture(gMainGfxPos++, 0x07C0, 0x07C0, 0, G_TX_RENDERTILE, G_ON);
        if (hmf->unk9C == NULL) {
            Hu3DTexLoad(hmf->unk84[hmf->unk60[index].unk1C].unkC, 0, 0);
        } else {
            Hu3DTexLoad(hmf->unk9C, 0, 0);
        }
        gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING | G_TEXTURE_GEN);
    }
}

extern u32 Hu3DTexLoadSiz;
extern u32 Hu3DTexLoadIncr;
extern u32 Hu3DTexLoadShift;
extern u32 D_800D6A20_main;
extern u32 D_800C952C_main;

#define TEX_MASK(n) ((n) < 3 ? 1 : (n) < 5 ? 2 \
                               : (n) < 9   ? 3 \
                               : (n) < 17  ? 4 \
                               : (n) < 33  ? 5 \
                               : (n) < 65  ? 6 \
                               : (n) < 129 ? 7 \
                               : (n) < 257 ? 8 \
                                           : 9)

// Load a texture and its palette.
void Hu3DTexLoad(HmfTexture *tex, u8 cms, u8 cmt) {

    if (tex->fmt != G_IM_FMT_CI) {
        gDPSetTextureLUT(gMainGfxPos++, G_TT_NONE);
        switch (tex->siz) {
            case G_IM_SIZ_16b:
                Hu3DTexLoadSiz = G_IM_SIZ_16b;
                Hu3DTexLoadIncr = 0;
                D_800D6A20_main = 2;
                D_800C952C_main = 2;
                Hu3DTexLoadShift = 0;
                break;
            case G_IM_SIZ_8b:
                Hu3DTexLoadSiz = G_IM_SIZ_16b;
                Hu3DTexLoadIncr = 1;
                D_800D6A20_main = 1;
                D_800C952C_main = 1;
                Hu3DTexLoadShift = 1;
                break;
            case G_IM_SIZ_4b:
                Hu3DTexLoadSiz = G_IM_SIZ_16b;
                Hu3DTexLoadIncr = 3;
                D_800D6A20_main = 0;
                D_800C952C_main = 0;
                Hu3DTexLoadShift = 2;
                break;
            default:
                Hu3DTexLoadSiz = G_IM_SIZ_32b;
                Hu3DTexLoadIncr = 0;
                D_800D6A20_main = 4;
                D_800C952C_main = 2;
                Hu3DTexLoadShift = 0;
                break;
        }
        gDPSetTextureImage(gMainGfxPos++, tex->fmt, Hu3DTexLoadSiz, 1, tex->img);
        gDPSetTile(gMainGfxPos++, tex->fmt, Hu3DTexLoadSiz, 0, 0, G_TX_LOADTILE, 0, cmt, TEX_MASK(tex->height), 0, cms,
                   TEX_MASK(tex->width), 0);
        gDPLoadSync(gMainGfxPos++);
        gDPLoadBlock(gMainGfxPos++, G_TX_LOADTILE, 0, 0, ((tex->width * tex->height + Hu3DTexLoadIncr) >> Hu3DTexLoadShift) - 1,
                     ((1 << G_TX_DXT_FRAC) + MAX(1, tex->width * D_800D6A20_main / 8) - 1) / MAX(1, tex->width * D_800D6A20_main / 8));
        gDPPipeSync(gMainGfxPos++);
        gDPSetTile(gMainGfxPos++, tex->fmt, tex->siz, ((tex->width * D_800C952C_main) + 7) >> 3, 0, G_TX_RENDERTILE, 0, cmt,
                   TEX_MASK(tex->height), 0, cms, TEX_MASK(tex->width), 0);
        gDPSetTileSize(gMainGfxPos++, G_TX_RENDERTILE, 0, 0, (tex->width - 1) << G_TEXTURE_IMAGE_FRAC,
                       (tex->height - 1) << G_TEXTURE_IMAGE_FRAC);
    } else {
        gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
        if (tex->pal->numColors <= 16) {
            gDPLoadTLUT_pal16(gMainGfxPos++, 0, tex->pal->img);
            gDPLoadTextureBlock_4b(gMainGfxPos++, tex->img, tex->fmt, tex->width, tex->height, 0, cms, cmt,
                                   TEX_MASK(tex->width), TEX_MASK(tex->height), 0, 0);
        } else {
            gDPLoadTLUT_pal256(gMainGfxPos++, tex->pal->img);
            gDPLoadTextureBlock(gMainGfxPos++, tex->img, tex->fmt, G_IM_SIZ_8b, tex->width, tex->height, 0, cms, cmt,
                                TEX_MASK(tex->width), TEX_MASK(tex->height), 0, 0);
        }
    }
}

extern Gfx D_800A1118_main[];
extern u8 *D_800A114C_main[];
extern Light *Hu3DLightP;
extern s16 Hu3DHiliteLightNo;
extern s32 Hu3DTexLast;
extern u64 Hu3DRenderModeLast;
extern u64 Hu3DCombineCur;

// Set up a highlight from the current light and camera.
void Hu3DHiliteSet(s32 hmfAddr, s16 index) {
    HmfData *hmf = (HmfData *)hmfAddr;
    Mtx mtx;
    Light *light;
    u8 *timg;
    HmfModelData_Unk64_Unk60_Struct *entry;

    gSPDisplayList(gMainGfxPos++, D_800A1118_main);
    light = &Hu3DLightP[Hu3DHiliteLightNo];
    guLookAtHilite(&mtx, (LookAt *)&Hu3DFrameCur->unk00[0x40], (Hilite *)Hu3DFrameCur,
                   Hu3DCameraCur->pos.x, Hu3DCameraCur->pos.y, Hu3DCameraCur->pos.z,
                   Hu3DCameraCur->at.x, Hu3DCameraCur->at.y, Hu3DCameraCur->at.z,
                   Hu3DCameraCur->up.x, Hu3DCameraCur->up.y, Hu3DCameraCur->up.z,
                   light->l.dir[0], light->l.dir[1], light->l.dir[2], 0.0f, 0.0f, 115.0f, 32, 32);
    gSPLookAt(gMainGfxPos++, &Hu3DFrameCur->unk00[0x40]);
    entry = &hmf->unk60[index];
    gDPSetPrimColor(gMainGfxPos++, 0, 0, light->l.col[0], light->l.col[1], light->l.col[2], 0xFF);
    gDPSetEnvColor(gMainGfxPos++, 0x40, 0x40, 0x40, 0x80);
    timg = D_800A114C_main[((u32)hmf->unk60[index].unk50 >> 25) & 3];
    gDPLoadTextureBlock_4b(gMainGfxPos++, timg, G_IM_FMT_I, 32, 32, 0,
                           G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetHilite1Tile(gMainGfxPos++, G_TX_RENDERTILE, (Hilite *)Hu3DFrameCur, 32, 32);
    if (hmf->unk60[index].unk50 & 0x10000) {
        gDPSetRenderMode(gMainGfxPos++, G_RM_ZB_CLD_SURF, G_RM_ZB_CLD_SURF2);
    } else {
        gDPSetRenderMode(gMainGfxPos++, G_RM_ZB_OVL_SURF, G_RM_ZB_OVL_SURF2);
    }
    Hu3DTexLast = 0;
    Hu3DCombineCur = Hu3DRenderModeLast = 0xFFFFFFFF;
}

// For a billboard object, give the matrix that keeps only the translation.
// Returns 0 for other objects.
s32 Hu3DBillboardMtxGet(HmfData *hmf, s16 objIdx, s32 mtx, s32 out) {
    if (!(hmf->unk60[objIdx].unk50 & 0x70000000)) {
        return 0;
    }
    Hu3DMtxRotCancel(mtx, out);
    return 1;
}

typedef struct {
    /* 0x00 */ char unk00[0x14];
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ char unk18[0x4C];
    /* 0x64 */ s16 unk64;
    /* 0x66 */ char unk66[2];
    /* 0x68 */ struct UnkHmfObjXform *unk68;
    /* 0x6C */ char unk6C[0x14];
    /* 0x80 */ s32 unk80;
    /* 0x84 */ char unk84[8];
    /* 0x8C */ s32 unk8C;
    /* 0x90 */ char unk90[0x44];
    /* 0xD4 */ void (*unkD4)(f32 (*)[4], f32, f32, f32);
} UnkStruct_8002CAE4;

typedef struct UnkHmfObjXform {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ char unk2C[0x20];
    /* 0x4C */ f32 unk4C[4][4];
} UnkHmfObjXform; // size: 0x8C

typedef struct UnkHmfObjXform2 {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ f32 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ char unk28[0x28];
    /* 0x50 */ s16 *unk50;
    /* 0x54 */ char unk54[4];
    /* 0x58 */ f32 unk58[4][4];
} UnkHmfObjXform2; // size: 0x98

extern s16 Hu3DScaleMtxStackNo;
extern s16 Hu3DMtxStackNo;
extern f32 Hu3DMtxStack[][4][4];
void HuMtxIdentF(f32 (*)[4]);
void Hu3DHierMtxUpdate(UnkStruct_8002CAE4 *, s16);
void Hu3DNodeMtxUpdate(UnkStruct_8002CAE4 *, s16);

s32 Hu3DHierMtxSearch(UnkStruct_8002CAE4 *, s16, s16);

// Matrix of one entry in a sibling/child hierarchy.
void Hu3DHierMtxGet(UnkStruct_8002CAE4 *hmf, s16 target, f32 (*out)[4]) {
    Hu3DMtxStackNo = 0;
    guMtxIdentF(Hu3DMtxStack[0]);
    if (hmf->unk80 == -1 && hmf->unk64 != 0) {
        Hu3DHierMtxSearch(hmf, 0, target);
        Hu3DMtxCopy(out, Hu3DMtxStack[Hu3DMtxStackNo]);
    }
}

void Hu3DMtxScaleApply(f32 (*)[4], f32, f32, f32);

// Search for Hu3DHierMtxGet. Returns 0 when the target was reached.
s32 Hu3DHierMtxSearch(UnkStruct_8002CAE4 *hmf, s16 idx, s16 target) {
    f32 mtx[4][4];
    UnkHmfObjXform *obj = &hmf->unk68[idx];
    s8 pushed = 0;

    guMtxIdentF(mtx);
    if (obj->unk08 != 0.0f || obj->unk0C != 0.0f || obj->unk10 != 0.0f) {
        Hu3DMtxTransApply((Mtx *)mtx, obj->unk08, obj->unk0C, obj->unk10);
        pushed = 1;
    }
    if (obj->unk14 != 0.0f || obj->unk18 != 0.0f || obj->unk1C != 0.0f) {
        hmf->unkD4(mtx, obj->unk14, obj->unk18, obj->unk1C);
        pushed = 1;
    }
    if (obj->unk20 != 1.0f || obj->unk24 != 1.0f || obj->unk28 != 1.0f) {
        Hu3DMtxScaleApply(mtx, obj->unk20, obj->unk24, obj->unk28);
        pushed = 1;
    }
    if (pushed) {
        Hu3DMtxStackNo++;
        Hu3DMtxCat(mtx, Hu3DMtxStack[Hu3DMtxStackNo - 1], Hu3DMtxStack[Hu3DMtxStackNo]);
    }
    if (target == idx) {
        return 0;
    }
    if (obj->unk04 != 0 && Hu3DHierMtxSearch(hmf, idx + obj->unk04, target) == 0) {
        return 0;
    }
    if (pushed) {
        Hu3DMtxStackNo--;
    }
    if (obj->unk02 != 0 && Hu3DHierMtxSearch(hmf, idx + obj->unk02, target) == 0) {
        return 0;
    }
    return 1;
}

// Index of the object with this name, or -1.
s16 Hu3DObjIndexGet(HmfData *hmf, const char *name) {
    s16 id = HmfStringHash(name);
    s16 i;

    for (i = 0; i < hmf->unk10; i++) {
        if (hmf->unk60[i].unk26 == id && strcmp(hmf->unk60[i].unk00, name) == 0) {
            break;
        }
    }
    if (i == hmf->unk10) {
        osSyncPrintf("Can't find ObjName %s\n", name);
        return -1;
    }
    return i;
}

// Hu3DObjReplace with the object given by name.
void Hu3DObjReplaceByName(HmfData *hmf, const char *name, HmfData *other) {
    s16 index = Hu3DObjIndexGet(hmf, name);

    if (index != -1) {
        Hu3DObjReplace(hmf, index, other);
    }
}

// Point the hierarchy at the object of the same name in another model's data.
void Hu3DObjReplace(HmfData *hmf, s16 index, HmfData *other) {
    s16 key = hmf->unk60[index].unk26;
    s16 i;
    s16 j;
    HmfData_Unk68_Entry *entry;

    for (i = 0; i < other->unk10; i++) {
        if (other->unk60[i].unk26 == key && strcmp(other->unk60[i].unk00, hmf->unk60[index].unk00) == 0) {
            break;
        }
    }
    if (i != other->unk10) {
        for (j = 0; j < hmf->unk64; j++) {
            entry = &hmf->unk68[j];
            if (entry->unk00 == index) {
                entry->unk48 = other;
                entry->unk00 = i;
            }
        }
    }
}

// Update the node matrices without drawing.
void Hu3DModelMtxUpdate(UnkStruct_8002CAE4 *hmf) {
    if (hmf->unk14 != 0) {
        Hu3DScaleMtxStackNo = 0;
        Hu3DMtxStackNo = 0;
        HuMtxIdentF(Hu3DMtxStack[0]);
        if (hmf->unk80 == -1) {
            if (hmf->unk64 != 0) {
                Hu3DHierMtxUpdate(hmf, 0);
            }
        } else if (hmf->unk16 != 0) {
            Hu3DNodeMtxUpdate(hmf, 0);
        }
    }
}

// Matrix walk of a sibling/child hierarchy, without drawing.
void Hu3DHierMtxUpdate(UnkStruct_8002CAE4 *hmf, s16 idx) {
    f32 mtx[4][4];
    UnkHmfObjXform *obj = &hmf->unk68[idx];
    s8 scaled = 0;
    s8 pushed = 0;

    HuMtxIdentF(mtx);
    if (hmf->unk8C == 0) {
        if (obj->unk08 != 0.0f || obj->unk0C != 0.0f || obj->unk10 != 0.0f) {
            Hu3DMtxTransApply((Mtx *)mtx, obj->unk08, obj->unk0C, obj->unk10);
            pushed = 1;
        }
        if (obj->unk14 != 0.0f || obj->unk18 != 0.0f || obj->unk1C != 0.0f) {
            hmf->unkD4(mtx, obj->unk14, obj->unk18, obj->unk1C);
            pushed = 1;
        }
    }
    if (obj->unk20 != 1.0f || obj->unk24 != 1.0f || obj->unk28 != 1.0f) {
        Hu3DMtxScaleApply(mtx, obj->unk20, obj->unk24, obj->unk28);
        scaled = 1;
        pushed = 1;
    }
    if (pushed) {
        Hu3DMtxStackNo++;
        Hu3DMtxCat(mtx, Hu3DMtxStack[Hu3DMtxStackNo - 1], Hu3DMtxStack[Hu3DMtxStackNo]);
    }
    Hu3DMtxCopy(obj->unk4C, Hu3DMtxStack[Hu3DMtxStackNo]);
    if (obj->unk04 != 0) {
        Hu3DHierMtxUpdate(hmf, idx + obj->unk04);
    }
    if (pushed) {
        Hu3DMtxStackNo--;
    }
    if (scaled) {
        Hu3DScaleMtxStackNo--;
    }
    if (obj->unk02 != 0) {
        Hu3DHierMtxUpdate(hmf, idx + obj->unk02);
    }
}

// Matrix walk of a node tree, without drawing.
void Hu3DNodeMtxUpdate(UnkStruct_8002CAE4 *hmf, s16 idx) {
    f32 mtx[4][4];
    UnkHmfObjXform2 *obj = &((UnkHmfObjXform2 *)hmf->unk80)[idx];
    s8 scaled = 0;
    s8 pushed = 0;
    s16 i;
    s16 child;

    HuMtxIdentF(mtx);
    if (obj->unk04 != 0.0f || obj->unk08 != 0.0f || obj->unk0C != 0.0f) {
        Hu3DMtxTransApply((Mtx *)mtx, obj->unk04, obj->unk08, obj->unk0C);
        pushed = 1;
    }
    if (obj->unk10 != 0.0f || obj->unk14 != 0.0f || obj->unk18 != 0.0f) {
        hmf->unkD4(mtx, obj->unk10, obj->unk14, obj->unk18);
        pushed = 1;
    }
    if (obj->unk1C != 1.0f || obj->unk20 != 1.0f || obj->unk24 != 1.0f) {
        Hu3DMtxScaleApply(mtx, obj->unk1C, obj->unk20, obj->unk24);
        scaled = 1;
        pushed = 1;
    }
    if (pushed) {
        Hu3DMtxStackNo++;
        Hu3DMtxCat(mtx, Hu3DMtxStack[Hu3DMtxStackNo - 1], Hu3DMtxStack[Hu3DMtxStackNo]);
    }
    Hu3DMtxCopy(obj->unk58, Hu3DMtxStack[Hu3DMtxStackNo]);
    for (i = 0; i < obj->unk00; i++) {
        child = obj->unk50[i];
        if (child & 0x8000) {
            if (child != -1) {
                Hu3DNodeMtxUpdate(hmf, child & 0x7FFF);
            }
        }
    }
    if (pushed) {
        Hu3DMtxStackNo--;
    }
    if (scaled) {
        Hu3DScaleMtxStackNo--;
    }
}

// Set the color of light n.
void Hu3DLightColorApply(Gfx **gfx, s16 n, u32 col) {
    switch (n) {
        case 0:
        case 1:
            gSPLightColor((*gfx)++, LIGHT_1, col);
            break;
        case 2:
            gSPLightColor((*gfx)++, LIGHT_2, col);
            break;
        case 3:
            gSPLightColor((*gfx)++, LIGHT_3, col);
            break;
        case 4:
            gSPLightColor((*gfx)++, LIGHT_4, col);
            break;
        case 5:
            gSPLightColor((*gfx)++, LIGHT_5, col);
            break;
        case 6:
            gSPLightColor((*gfx)++, LIGHT_6, col);
            break;
        case 7:
            gSPLightColor((*gfx)++, LIGHT_7, col);
            break;
        default:
            gSPLightColor((*gfx)++, LIGHT_8, col);
            break;
    }
}

const s32 pad_800A6CC8_main[2] = { 0, 0 };

// Reset the motion table (128 entries).
void Hu3DMotionInit(void) {
    s16 i;

    Hu3DFrameStepSet(1.0f);
    Hu3DMotionData = HuMemAlloc(0xC00);
    for (i = 0; i < 0x80; i++) {
        Hu3DMotionData[i].unk02 = -1;
    }
}

// Load a motion into a free entry. Returns its id or -1.
s32 Hu3DMotionEntry(void *data, HmfData *hmf) {
    s16 i;
    s32 slot;

    for (i = 0; i < 128; i++) {
        if (Hu3DMotionData[i].unk02 == -1) {
            break;
        }
    }
    if (i == 128) {
        return -1;
    }
    slot = i;
    if ((s16)Hu3DMotionLoad((s32)hmf, data, slot) != 0) {
        if (hmf == NULL) {
            return slot;
        }
        hmf->unkA0 = 0.0f;
        return i;
    }
    return -1;
}

// Load a motion file. Returns its id.
s32 Hu3DMotionFileEntry(void *data) {
    return (s16)Hu3DMotionEntry(data, NULL);
}

// Fill a motion entry, from a model's own data or from a prepared motion file.
s32 Hu3DMotionLoad(s32 hmfAddr, u8 *data, s16 slot) {
    s32 size;
    void *buf;

    Hu3DMotionMemTag = slot + 0x2874;
    Hu3DMotionData[slot].unk00 = 0;
    if (hmfAddr != 0) {
        return Hu3DMotionChunkRead(&Hu3DMotionData[slot], hmfAddr) != 0;
    }
    size = ((s32 *)data)[1] + 8;
    buf = HuMemAllocTag(size, Hu3DMotionMemTag);
    bcopy(data, buf, size);
    Hu3DMotionFileRead(&Hu3DMotionData[slot], buf);
    return 1;
}

// Free a motion.
void Hu3DMotionKill(s16 motion) {
    if (motion != 0xFF) {
        HuMemFreeAllWithTag((s16)(motion + 0x2874));
        Hu3DMotionData[motion].unk02 = -1;
    }
}

// Free all motions.
void Hu3DMotionAllKill(void) {
    s16 i;

    for (i = 0; i < 128; i++) {
        if (Hu3DMotionData[i].unk02 != -1) {
            HuMemFreeAllWithTag(i + 10356);
            Hu3DMotionData[i].unk02 = -1;
        }
    }
}

typedef struct UnkMtnHmf {
    /* 0x00 */ char unk00[0xE];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ char unk10[0x20];
    /* 0x30 */ u8 *unk30;
    /* 0x34 */ u8 *unk34;
    /* 0x38 */ char unk38[0x60];
    /* 0x98 */ void *unk98;
} UnkMtnHmf;

typedef struct UnkMtnTrack {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} UnkMtnTrack; // size: 0x10

typedef struct UnkMtnAnimEntry {
    /* 0x00 */ char unk00[6];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ char unk08[8];
} UnkMtnAnimEntry; // size: 0x10

typedef struct UnkMtnAnimBlock {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ s32 unk8;
    /* 0x0C */ UnkMtnAnimEntry entries[1];
} UnkMtnAnimBlock;

extern u16 Hu3DMotionTimeNum;
extern u16 Hu3DMotionValueNum;
u8 *HmfChunkFind(s32, void *, void *);
u8 *HmfChunkNext(void *);
s16 HmfRecordIndexFind(void *, s16);
s32 Hu3DMotionTrackRead(D_800CCF58_main_Struct *, s16, u8 *);
s32 Hu3DMotionColorRead(HmfData *, s16, u8 *);

// Read the motion chunks ("MTN1") of model data into a motion entry.
s32 Hu3DMotionChunkRead(D_800CCF58_main_Struct *motion, s32 hmfAddr) {
    UnkMtnHmf *hmf = (UnkMtnHmf *)hmfAddr;
    u8 *chunk;
    u8 *p;
    s16 total;
    UnkMtnTrack *tracks;
    s16 i;
    s16 id;
    s16 nchunks;
    s16 maxLen;
    void *buf2;
    void *buf1;
    s16 j;
    s16 k;
    s16 nAnim;
    s16 n;
    s16 type;

    chunk = hmf->unk34;
    total = 0;
    nchunks = 0;
    while ((chunk = HmfChunkFind(0x4D544E31, chunk, hmf->unk30)) != NULL) {
        type = chunk[2];
        if (type == 'N' || type == 0xD || type == 8) {
            total += chunk[10];
        }
        nchunks++;
        chunk = HmfChunkNext(chunk + 4);
    }
    if (total == 0) {
        return 0;
    }
    motion->unk08 = HuMemAllocTag(total * 4, Hu3DMotionMemTag);
    motion->unk0C = HuMemAllocTag(total, Hu3DMotionMemTag);
    buf1 = motion->unk10 = HuMemAllocTag(0x2000, Hu3DMotionMemTag);
    buf2 = motion->unk14 = HuMemAllocTag(0x4000, Hu3DMotionMemTag);
    Hu3DMotionValueNum = 0;
    Hu3DMotionTimeNum = 0;
    maxLen = 0;
    chunk = hmf->unk34;
    for (i = 0, k = 0, nAnim = 0; i < nchunks; i++) {
        chunk = HmfChunkFind(0x4D544E31, chunk, hmf->unk30);
        p = chunk;
        id = HmfRecordIndexFind(hmf, (chunk[8] << 8) + chunk[9]);
        n = chunk[10];
        if (n != 0) {
            if ((chunk[11] << 8) + chunk[12] > maxLen) {
                maxLen = (chunk[11] << 8) + chunk[12];
            }
            p += 13;
            tracks = HuMemAllocTag(n * 16, Hu3DMotionMemTag);
            for (j = 0; j < n; j++) {
                type = p[2];
                ((u8 *)motion->unk0C)[k] = type;
                motion->unk08[k] = &tracks[j];
                switch (type) {
                    case 'N':
                        if (Hu3DMotionTrackRead(motion, k, p + 2)) {
                            k++;
                        }
                        break;
                    case 0xD:
                        if (Hu3DMotionTrackRead(motion, k, p + 2)) {
                            ((UnkMtnTrack *)motion->unk08[k])->unk8 = id;
                            if (id == -1) {
                                ((u8 *)motion->unk0C)[k] = 'N';
                            }
                            k++;
                        }
                        break;
                    case 8:
                        if (nAnim == 0) {
                            hmf->unk98 = HuMemAllocTag(0x10C, hmf->unkE + 1);
                        }
                        if (Hu3DMotionColorRead((HmfData *)hmf, nAnim, p + 4)) {
                            nAnim++;
                        }
                        break;
                }
                p += (p[0] << 8) + p[1] + 2;
            }
            chunk = HmfChunkNext(chunk + 4);
        }
    }
    if (nAnim != 0) {
        ((UnkMtnAnimBlock *)hmf->unk98)->unk0 = nAnim;
        ((UnkMtnAnimBlock *)hmf->unk98)->unk8 = 0;
        for (j = 0, i = 0; j < nAnim; j++) {
            if (((UnkMtnAnimEntry *)((u8 *)hmf->unk98 + 0xC))[j].unk6 > i) {
                i = ((UnkMtnAnimEntry *)((u8 *)hmf->unk98 + 0xC))[j].unk6;
            }
        }
        ((UnkMtnAnimBlock *)hmf->unk98)->unk4 = i;
        ((UnkMtnAnimBlock *)hmf->unk98)->unk2 = 0;
    }
    motion->unk10 = HuMemAllocTag(Hu3DMotionTimeNum * 2, Hu3DMotionMemTag);
    bcopy(buf1, motion->unk10, Hu3DMotionTimeNum * 2);
    HuMemFree(buf1);
    motion->unk14 = HuMemAllocTag(Hu3DMotionValueNum * 4, Hu3DMotionMemTag);
    bcopy(buf2, motion->unk14, Hu3DMotionValueNum * 4);
    HuMemFree(buf2);
    motion->unk02 = maxLen;
    motion->unk00 = k;
    return 1;
}

// Read one curve: linear ("I") or with tangents ("#").
s32 Hu3DMotionTrackRead(D_800CCF58_main_Struct *anim, s16 idx, u8 *data) {
    UnkMtnTrack *track;
    u16 temp; // holds the chunk type first, then the key time index
    s16 i;
    f32 scale;
    f32 *val;
    union {
        s32 i;
        f32 f;
    } u;

    track = anim->unk08[idx];
    temp = *data++;
    track->unk0 = data[0];
    scale = 1.0f;
    track->unk4 = (data[1] << 8) + data[2];
    track->unk6 = (data[3] << 8) + data[4];
    track->unk1 = data[5];
    if ((s16)temp == 'N') {
        track->unk8 = data[6];
        data++;
    }
    track->unk2 = data[6];
    data += 7;
    if (track->unk2 == 0x49) {
        track->unk3 = data[0];
        track->unkE = data[1];
        data += 2;
        track->unkA = Hu3DMotionTimeNum;
        track->unkC = Hu3DMotionValueNum;
        for (i = 0; i < track->unkE; i++) {
            temp = Hu3DMotionTimeNum++;
            ((u16 *)anim->unk10)[temp] = (data[0] << 8) + data[1];
            u.i = (data[2] << 24) + (data[3] << 16) + (data[4] << 8) + data[5];
            ((f32 *)anim->unk14)[Hu3DMotionValueNum++] = scale * u.f;
            data += 6;
        }
    } else if (track->unk2 == 0x23) {
        data++;
        track->unkE = data[0];
        data++;
        track->unkA = Hu3DMotionTimeNum;
        track->unkC = Hu3DMotionValueNum;
        val = &((f32 *)anim->unk14)[Hu3DMotionValueNum];
        for (i = 0; i < track->unkE; i++) {
            temp = Hu3DMotionTimeNum++;
            ((u16 *)anim->unk10)[temp] = (data[0] << 8) + data[1];
            ((u8 *)val)[0] = data[2];
            ((u8 *)val)[1] = data[3];
            ((u8 *)val)[2] = data[4];
            ((u8 *)val)[3] = data[5];
            ((u8 *)val)[4] = data[6];
            ((u8 *)val)[5] = data[7];
            ((u8 *)val)[6] = data[8];
            ((u8 *)val)[7] = data[9];
            ((u8 *)val)[8] = data[10];
            ((u8 *)val)[9] = data[11];
            ((u8 *)val)[10] = data[12];
            ((u8 *)val)[11] = data[13];
            val[0] = scale * val[0];
            val += 3;
            Hu3DMotionValueNum += 3;
            data += 14;
        }
    }
    return 1;
}

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u16 *unk8;
    /* 0x0C */ u8 (*unkC)[4];
} UnkHmfAnimEntry; // size: 0x10

typedef struct {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ UnkHmfAnimEntry entries[1];
} UnkHmfAnimBlock;

// Read one material color animation.
s32 Hu3DMotionColorRead(HmfData *hmf, s16 idx, u8 *data) {
    UnkHmfAnimEntry *ent = &((UnkHmfAnimBlock *)hmf->unk98)->entries[idx];
    s16 count;
    s16 i;
    u16 total;

    ent->unk4 = (data[0] << 8) + data[1];
    ent->unk0 = (data[2] << 8) + data[3];
    hmf->unk88[ent->unk0].unk09 |= 5;
    count = ent->unk2 = (data[6] << 8) + data[7];
    ent->unk8 = HuMemAllocTag(count * 2, hmf->unk0E + 1);
    ent->unkC = HuMemAllocTag(count * 4, hmf->unk0E + 1);
    data += 8;
    for (i = 0, total = 0; i < count; i++) {
        ent->unkC[i][0] = data[0];
        ent->unkC[i][1] = data[1];
        ent->unkC[i][2] = data[2];
        ent->unkC[i][3] = data[3];
        ent->unk8[i] = (data[4] << 8) + data[5];
        total += ent->unk8[i];
        data += 6;
    }
    ent->unk8[i - 1]++;
    ent->unk6 = total + 1;
    return 1;
}

// Set up a motion entry that points into a prepared motion file.
s32 Hu3DMotionFileRead(D_800CCF58_main_Struct *motion, void *data) {
    u8 *buf = data;
    s16 count;
    void **tbl;
    s32 *offs;
    s16 i;

    count = motion->unk00 = buf[9];
    motion->unk02 = *(u16 *)(buf + 0xA);
    motion->unk0C = buf + *(s32 *)(buf + 0xC);
    motion->unk10 = buf + *(s32 *)(buf + 0x10);
    motion->unk14 = buf + *(s32 *)(buf + 0x14);
    motion->unk08 = HuMemAllocTag(count * 4, Hu3DMotionMemTag);
    offs = (s32 *)(buf + 0x18);
    tbl = motion->unk08;
    for (i = 0; i < count; i++) {
        *tbl = buf + *offs;
        tbl++;
        offs++;
    }
    return 1;
}

typedef struct UnkAnimTrack {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 axis;
    /* 0x02 */ u8 interp;
    /* 0x03 */ char unk03;
    /* 0x04 */ s16 flags;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ u16 target;
    /* 0x0A */ s16 timeIdx;
    /* 0x0C */ s16 valueIdx;
    /* 0x0E */ s16 count;
} UnkAnimTrack;

typedef struct UnkAnimKeys {
    /* 0x00 */ u8 count;
    /* 0x01 */ char unk01[7];
    /* 0x08 */ UnkAnimTrack **tracks;
    /* 0x0C */ u8 *kinds;
    /* 0x10 */ s16 *times;
    /* 0x14 */ f32 *values;
} UnkAnimKeys;

typedef struct {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ Vec pos0;
    /* 0x14 */ Vec rot0;
    /* 0x20 */ char unk20[0xC];
    /* 0x2C */ Vec pos;
    /* 0x38 */ Vec rot;
    /* 0x44 */ u8 posDirty;
    /* 0x45 */ u8 rotDirty;
    /* 0x46 */ char unk46[0x46];
} UnkAnimObj; // size: 0x8C

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ Vec pos0;
    /* 0x10 */ Vec rot0;
    /* 0x1C */ Vec scale0;
    /* 0x28 */ Vec pos;
    /* 0x34 */ Vec rot;
    /* 0x40 */ Vec scale;
    /* 0x4C */ u8 posDirty;
    /* 0x4D */ u8 rotDirty;
    /* 0x4E */ u8 scaleDirty;
    /* 0x4F */ char unk4F[0x49];
} UnkAnimNode; // size: 0x98

typedef struct {
    /* 0x00 */ s16 idx[3];
    /* 0x06 */ char unk06[2];
    /* 0x08 */ Vec v[3];
} UnkAnimCam;

typedef struct {
    /* 0x00 */ char unk00[0x20];
    /* 0x20 */ Vec pos;
    /* 0x2C */
} UnkAnimCamPoint; // size: 0x2C

f32 Hu3DCurveLinear(UnkAnimKeys *keys, UnkAnimTrack *track, f32 time);
f32 Hu3DCurveBezier(UnkAnimKeys *keys, UnkAnimTrack *track, f32 time);

// Apply a motion at a time to the model. With reset, moved values go back to rest first.
void Hu3DMotionExec(HmfData *hmf, f32 time, HmfModelData_Unk64_Unk8C_Struct *motion, s32 reset) {
    UnkAnimKeys *keys = (UnkAnimKeys *)motion;
    UnkAnimCam *cam = NULL;
    UnkAnimTrack *track;
    UnkAnimObj *obj;
    UnkAnimObj *target;
    UnkAnimNode *node;
    f32 *dst;
    s32 i;
    s32 n;
    s32 idx;

    if (reset) {
        if (hmf->unk80 == (HmfData_Unk80_Entry *)-1) {
            idx = hmf->unk64;
            obj = (UnkAnimObj *)hmf->unk68;
            for (i = 0; i < idx; i++, obj++) {
                if (obj->posDirty) {
                    obj->pos = obj->pos0;
                }
                if (obj->rotDirty) {
                    obj->rot = obj->rot0;
                }
                obj->rotDirty = obj->posDirty = 0;
            }
        } else {
            node = (UnkAnimNode *)hmf->unk80;
            n = hmf->unk16;
            for (i = 0; i < n; i++, node++) {
                if (node->posDirty) {
                    node->pos = node->pos0;
                }
                if (node->rotDirty) {
                    node->rot = node->rot0;
                }
                if (node->scaleDirty) {
                    node->scale = node->scale0;
                }
                node->posDirty = node->rotDirty = node->scaleDirty = 0;
            }
        }
        if (hmf->unkC4 != NULL) {
            cam = hmf->unkBC;
            cam->v[0].x = ((UnkAnimCamPoint *)hmf->unkC4)[cam->idx[0]].pos.x;
            cam->v[0].y = ((UnkAnimCamPoint *)hmf->unkC4)[cam->idx[0]].pos.y;
            cam->v[0].z = ((UnkAnimCamPoint *)hmf->unkC4)[cam->idx[0]].pos.z;
            cam->v[1].x = ((UnkAnimCamPoint *)hmf->unkC4)[cam->idx[1]].pos.x;
            cam->v[1].y = ((UnkAnimCamPoint *)hmf->unkC4)[cam->idx[1]].pos.y;
            cam->v[1].z = ((UnkAnimCamPoint *)hmf->unkC4)[cam->idx[1]].pos.z;
            cam->v[2].x = ((UnkAnimCamPoint *)hmf->unkC4)[cam->idx[2]].pos.x;
            cam->v[2].y = ((UnkAnimCamPoint *)hmf->unkC4)[cam->idx[2]].pos.y;
            cam->v[2].z = ((UnkAnimCamPoint *)hmf->unkC4)[cam->idx[2]].pos.z;
        }
    }
    if (keys == (UnkAnimKeys *)-1) {
        return;
    }
    n = keys->count;
    for (i = 0; i < n; i++) {
        track = keys->tracks[i];
        if (track->flags & 0x8000) {
            continue;
        }
        idx = track->target & 0x7FFF;
        if (idx == 0x7FFF) {
            idx = 0;
        }
        if ((idx >> 14) && cam != NULL) {
            idx &= 0x3FFF;
            if (cam->idx[0] == idx) {
                dst = &cam->v[0].x;
            } else if (cam->idx[1] == idx) {
                dst = &cam->v[1].x;
            } else {
                dst = &cam->v[2].x;
            }
            if (track->axis != 'E') {
                if (track->axis == 'F') {
                    dst += 1;
                } else {
                    dst += 2;
                }
            }
            if (track->interp == 'I') {
                *dst = Hu3DCurveLinear(keys, track, time);
            } else {
                *dst = Hu3DCurveBezier(keys, track, time);
            }
            continue;
        }
        if (time < keys->times[track->timeIdx]) {
            continue;
        }
        switch (keys->kinds[i]) {
            case 'N':
                switch (track->type) {
                    case 0x4C:
                        target = &((UnkAnimObj *)hmf->unk68)[idx];
                        dst = &target->rot.x;
                        if (track->axis != 'E') {
                            if (track->axis == 'F') {
                                dst = &target->rot.y;
                            } else {
                                dst += 2;
                            }
                        }
                        if (track->interp == 'I') {
                            *dst = Hu3DCurveLinear(keys, track, time);
                        } else {
                            *dst = Hu3DCurveBezier(keys, track, time);
                        }
                        ((UnkAnimObj *)hmf->unk68)[idx].rotDirty = 0x80;
                        break;
                    case 0x4F:
                        dst = &((UnkAnimObj *)hmf->unk68)[idx].pos.x;
                        if (track->axis != 'E') {
                            if (track->axis == 'F') {
                                dst += 1;
                            } else {
                                dst += 2;
                            }
                        }
                        if (track->interp == 'I') {
                            *dst = Hu3DCurveLinear(keys, track, time);
                        } else {
                            *dst = Hu3DCurveBezier(keys, track, time);
                        }
                        ((UnkAnimObj *)hmf->unk68)[idx].posDirty = 0x80;
                        break;
                    case 0x17:
                        dst = &((UnkAnimObj *)hmf->unk68)[idx].pos.x;
                        if (track->axis != 'E') {
                            if (track->axis == 'F') {
                                dst += 1;
                            } else {
                                dst += 2;
                            }
                        }
                        if (track->interp == 'I') {
                            *dst = Hu3DCurveLinear(keys, track, time);
                        } else {
                            *dst = Hu3DCurveBezier(keys, track, time);
                        }
                        ((UnkAnimObj *)hmf->unk68)[idx].posDirty = 0x80;
                        break;
                    default:
                        continue;
                }
                break;
            case 0xD:
                node = &((UnkAnimNode *)hmf->unk80)[idx];
                switch (track->type) {
                    case 0x17:
                        dst = &node->pos.x;
                        if (track->axis == 'F') {
                            dst = &node->pos.y;
                        } else if (track->axis == 'G') {
                            dst += 2;
                        }
                        if (track->interp == 'I') {
                            *dst = Hu3DCurveLinear(keys, track, time);
                        } else {
                            *dst = Hu3DCurveBezier(keys, track, time);
                        }
                        node->posDirty = 0x80;
                        break;
                    case 0x4C:
                        dst = &node->rot.x;
                        if (track->axis == 'F') {
                            dst = &node->rot.y;
                        } else if (track->axis == 'G') {
                            dst += 2;
                        }
                        if (track->interp == 'I') {
                            *dst = Hu3DCurveLinear(keys, track, time);
                        } else {
                            *dst = Hu3DCurveBezier(keys, track, time);
                        }
                        node->rotDirty = 0x80;
                        break;
                    case 0x1B:
                        dst = &node->scale.x;
                        if (track->axis == 'F') {
                            dst = &node->scale.y;
                        } else if (track->axis == 'G') {
                            dst += 2;
                        }
                        if (track->interp == 'I') {
                            *dst = Hu3DCurveLinear(keys, track, time);
                        } else {
                            *dst = Hu3DCurveBezier(keys, track, time);
                        }
                        node->scaleDirty = 0x80;
                        break;
                    default:
                        continue;
                }
                break;
            default:
                continue;
        }
    }
}

// Value of a linear curve at a time.
f32 Hu3DCurveLinear(UnkAnimKeys *keys, UnkAnimTrack *track, f32 time) {
    f32 *values = &keys->values[track->valueIdx];
    s16 *times;
    s16 i;
    s16 j;
    s16 dt;

    if (time == 0.0f || track->count == 1) {
        return values[0];
    }
    times = &keys->times[track->timeIdx];
    for (i = 0; i < track->count; i++) {
        if (time < times[i]) {
            break;
        }
    }
    if (i == track->count) {
        return values[track->count - 1];
    }
    j = i - 1;
    dt = times[i] - times[j];
    return (values[i] - values[j]) / dt * (time - times[j]) + values[j];
}

typedef struct UnkMotKey {
    /* 0x00 */ f32 v;
    /* 0x04 */ f32 t0;
    /* 0x08 */ f32 t1;
} UnkMotKey;

const f64 D_800A6CD0_main = 1.0;
const f64 D_800A6CD8_main = 3.0;

// Value of a curve with tangents at a time.
f32 Hu3DCurveBezier(UnkAnimKeys *data, UnkAnimTrack *track, f32 frame) {
    UnkMotKey *keys;
    UnkMotKey *p0;
    UnkMotKey *p1;
    s16 *frames;
    s32 i;
    s32 n;
    s16 *fp;
    s32 f0;
    s32 f1;
    f32 t;
    f32 inv;
    f32 inv2;
    f32 t2;
    f32 a;
    f32 b;
    f32 h;
    f32 g;

    keys = (UnkMotKey *)&data->values[track->valueIdx];
    if (frame == 0.0f || track->count == 1) {
        return keys->v;
    }
    frames = &data->times[track->timeIdx];
    n = track->count;
    for (i = 0, fp = frames; i < n; i++) {
        if (frame < *fp++) {
            break;
        }
    }
    if (i == n) {
        return keys[track->count - 1].v;
    }
    p1 = &keys[i];
    f1 = frames[i];
    i--;
    p0 = &keys[i];
    f0 = frames[i];
    t = frame - f0;
    inv = D_800A6CD0_main / (f1 - f0);
    inv2 = inv * inv;
    t2 = t * t;
    a = t2 * inv;
    b = t2 * t * inv2;
    h = 2.0 * b * inv;
    g = t2 * D_800A6CD8_main * inv2;
    return (h - g + 1.0f) * p0->v + (-h + g) * p1->v + (b - a - a + t) * p0->t0 + (b - a) * p0->t1;
}

// Blend a second motion into the current pose: 0 keeps the pose, 1 takes the new motion.
void Hu3DMotionBlendExec(HmfData *hmf, f32 time, f32 weight) {
    UnkAnimKeys *keys = (UnkAnimKeys *)hmf->unk90;
    UnkAnimTrack *track;
    UnkAnimObj *obj;
    UnkAnimNode *node;
    f32 *dst;
    f32 inv;
    f32 val;
    s16 i;
    s16 idx;
    s32 c;
    u8 flags;
    s32 v;

    inv = 1.0f - weight;
    for (i = 0; i < keys->count; i++) {
        track = keys->tracks[i];
        if (!(track->flags & 0x8000)) {
            v = track->target & 0x7FFF;
            if (v == 0x7FFF) {
                v = 0;
            }
            idx = v;
            if (!(idx & 0x4000) && !(time < keys->times[track->timeIdx])) {
                c = (track->axis != 'E') ? ((track->axis == 'F') ? 1 : 2) : 0;
                switch (keys->kinds[i]) {
                    case 'N':
                        switch (track->type) {
                            case 0x4C:
                                dst = &((UnkAnimObj *)hmf->unk68)[idx].rot.x + c;
                                if (track->interp == 'I') {
                                    val = Hu3DCurveLinear(keys, track, time);
                                } else {
                                    val = Hu3DCurveBezier(keys, track, time);
                                }
                                if (val < -180.0f) {
                                    val += 360.0f;
                                }
                                if (*dst < -180.0f) {
                                    *dst += 360.0f;
                                }
                                if (val > 180.0f) {
                                    val -= 360.0f;
                                }
                                if (*dst > 180.0f) {
                                    *dst -= 360.0f;
                                }
                                *dst = inv * *dst + val * weight;
                                ((UnkAnimObj *)hmf->unk68)[idx].rotDirty |= (1 << c) | 0x40;
                                break;
                            case 0x4F:
                                dst = &((UnkAnimObj *)hmf->unk68)[idx].pos.x + c;
                                if (track->interp == 'I') {
                                    val = Hu3DCurveLinear(keys, track, time);
                                } else {
                                    val = Hu3DCurveBezier(keys, track, time);
                                }
                                *dst = inv * *dst + val * weight;
                                ((UnkAnimObj *)hmf->unk68)[idx].posDirty |= (1 << c) | 0x40;
                                break;
                        }
                        break;
                    case 0xD:
                        switch (track->type) {
                            case 0x17:
                                dst = &((UnkAnimNode *)hmf->unk80)[idx].pos.x + c;
                                if (track->interp == 'I') {
                                    val = Hu3DCurveLinear(keys, track, time);
                                } else {
                                    val = Hu3DCurveBezier(keys, track, time);
                                }
                                *dst = inv * *dst + val * weight;
                                ((UnkAnimNode *)hmf->unk80)[idx].posDirty |= (1 << c) | 0x40;
                                break;
                            case 0x4C:
                                dst = &((UnkAnimNode *)hmf->unk80)[idx].rot.x + c;
                                if (track->interp == 'I') {
                                    val = Hu3DCurveLinear(keys, track, time);
                                } else {
                                    val = Hu3DCurveBezier(keys, track, time);
                                }
                                if (val < 0.0f) {
                                    val += 360.0f;
                                }
                                if (*dst < 0.0f) {
                                    *dst += 360.0f;
                                }
                                if (val < 180.0f) {
                                    if (val + 180.0f < *dst) {
                                        *dst -= 360.0f;
                                    }
                                } else if (*dst < val - 180.0f) {
                                    val -= 360.0f;
                                }
                                *dst = inv * *dst + val * weight;
                                ((UnkAnimNode *)hmf->unk80)[idx].rotDirty |= (1 << c) | 0x40;
                                break;
                            case 0x1B:
                                dst = &((UnkAnimNode *)hmf->unk80)[idx].scale.x + c;
                                if (track->interp == 'I') {
                                    val = Hu3DCurveLinear(keys, track, time);
                                } else {
                                    val = Hu3DCurveBezier(keys, track, time);
                                }
                                *dst = inv * *dst + val * weight;
                                ((UnkAnimNode *)hmf->unk80)[idx].scaleDirty |= (1 << c) | 0x40;
                                break;
                        }
                        break;
                }
            }
        }
    }
    if (hmf->unk80 == (HmfData_Unk80_Entry *)-1) {
        obj = (UnkAnimObj *)hmf->unk68;
        idx = hmf->unk64;
        for (i = 0; i < idx; i++, obj++) {
            if (obj->posDirty) {
                flags = obj->posDirty;
                dst = &obj->pos.x;
                if (!(flags & 0x40)) {
                    obj->pos.x = inv * obj->pos.x + weight * obj->pos0.x;
                    obj->pos.y = inv * obj->pos.y + weight * obj->pos0.y;
                    obj->pos.z = inv * obj->pos.z + weight * obj->pos0.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + weight * obj->pos0.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + weight * obj->pos0.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + weight * obj->pos0.z;
                    }
                }
            }
            if (obj->rotDirty) {
                flags = obj->rotDirty;
                dst = &obj->rot.x;
                if (!(flags & 0x40)) {
                    obj->rot.x = inv * obj->rot.x + weight * obj->rot0.x;
                    obj->rot.y = inv * obj->rot.y + weight * obj->rot0.y;
                    obj->rot.z = inv * obj->rot.z + weight * obj->rot0.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + weight * obj->rot0.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + weight * obj->rot0.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + weight * obj->rot0.z;
                    }
                }
            }
        }
    } else {
        for (i = 0; i < hmf->unk16; i++) {
            node = &((UnkAnimNode *)hmf->unk80)[i];
            if (node->posDirty) {
                flags = node->posDirty;
                dst = &node->pos.x;
                if (!(flags & 0x40)) {
                    node->pos.x = inv * node->pos.x + weight * node->pos0.x;
                    node->pos.y = inv * node->pos.y + weight * node->pos0.y;
                    node->pos.z = inv * node->pos.z + weight * node->pos0.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + weight * node->pos0.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + weight * node->pos0.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + weight * node->pos0.z;
                    }
                }
            }
            if (node->rotDirty) {
                flags = node->rotDirty;
                dst = &node->rot.x;
                if (!(flags & 0x40)) {
                    node->rot.x = inv * node->rot.x + weight * node->rot0.x;
                    node->rot.y = inv * node->rot.y + weight * node->rot0.y;
                    node->rot.z = inv * node->rot.z + weight * node->rot0.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + weight * node->rot0.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + weight * node->rot0.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + weight * node->rot0.z;
                    }
                }
            }
            if (node->scaleDirty) {
                flags = node->scaleDirty;
                dst = &node->scale.x;
                if (!(flags & 0x40)) {
                    node->scale.x = inv * node->scale.x + weight * node->scale0.x;
                    node->scale.y = inv * node->scale.y + weight * node->scale0.y;
                    node->scale.z = inv * node->scale.z + weight * node->scale0.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + weight * node->scale0.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + weight * node->scale0.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + weight * node->scale0.z;
                    }
                }
            }
        }
    }
}

typedef struct {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 frame;
    /* 0x0C */ UnkHmfAnimEntry entries[1];
} UnkHmfColorAnimBlock;

// Set material colors from the color animation.
s32 Hu3DMotionColorExec(HmfData *hmf) {
    UnkHmfAnimEntry *ent;
    s16 i;
    s16 j;
    s16 k;
    s16 frame;
    s16 sum;
    s16 t;
    f32 alpha;

    for (i = 0; i < ((UnkHmfColorAnimBlock *)hmf->unk98)->count; i++) {
        ent = &((UnkHmfColorAnimBlock *)hmf->unk98)->entries[i];
        frame = ((UnkHmfColorAnimBlock *)hmf->unk98)->frame;
        sum = 0;
        for (j = 0; j < ent->unk2; j++) {
            sum += ent->unk8[j];
            if (!(sum < frame)) {
                break;
            }
        }
        if (j < ent->unk2 - 1) {
            sum -= ent->unk8[j];
            t = frame - sum;
            alpha = ent->unkC[j + 1][0] - ent->unkC[j][0];
            hmf->unk88[ent->unk0].unk05 = ent->unkC[j][0] + alpha / (s16)ent->unk8[j] * t;
            alpha = ent->unkC[j + 1][1] - ent->unkC[j][1];
            hmf->unk88[ent->unk0].unk06 = ent->unkC[j][1] + alpha / (s16)ent->unk8[j] * t;
            alpha = ent->unkC[j + 1][2] - ent->unkC[j][2];
            hmf->unk88[ent->unk0].unk07 = ent->unkC[j][2] + alpha / (s16)ent->unk8[j] * t;
            alpha = ent->unkC[j + 1][3] - ent->unkC[j][3];
            alpha = ent->unkC[j][3] + alpha / (s16)ent->unk8[j] * t;
        } else {
            hmf->unk88[ent->unk0].unk05 = ent->unkC[j][0];
            hmf->unk88[ent->unk0].unk06 = ent->unkC[j][1];
            hmf->unk88[ent->unk0].unk07 = ent->unkC[j][2];
            alpha = ent->unkC[j][3];
        }
        for (k = 0; k < hmf->unk10; k++) {
            if (hmf->unk60[k].unk1E == ent->unk0) {
                hmf->unk60[k].unk20 = alpha;
            }
        }
    }
    return 1;
}

// Advance the color animation.
void Hu3DMotionColorNext(HmfData *hmf, f32 step) {
    if (!(hmf->unk98->unk02 & 1)) {
        hmf->unk98->unk08 += step * Hu3DMotSpeed;
        if (hmf->unk98->unk04 <= hmf->unk98->unk08) {
            if (hmf->unk98->unk02 & 2) {
                hmf->unk98->unk08 = 0.0f;
            } else {
                hmf->unk98->unk08 = hmf->unk98->unk04;
            }
        }
    }
}

// Advance the motion time forwards, wrapping or stopping at the end.
void Hu3DMotionTimeForward(HmfData *hmf, f32 step) {
    hmf->unkA0 += step * Hu3DMotSpeed;
    if (hmf->unkA0 >= hmf->unk8C->length) {
        if (Hu3DMotLoopF != 0) {
            hmf->unkA0 = 0.0f;
        } else {
            hmf->unkA0 = hmf->unk8C->length;
        }
    }
}

// Advance the motion time backwards.
void Hu3DMotionTimeBack(HmfData *hmf, f32 step) {
    hmf->unkA0 -= step * Hu3DMotSpeed;
    if (hmf->unkA0 < 0.0f) {
        if (Hu3DMotLoopF != 0) {
            hmf->unkA0 = hmf->unk8C->length;
        } else {
            hmf->unkA0 = 0.0f;
        }
    }
}

// Next time of a motion for its attributes. Returns the new time.
f32 Hu3DMotionTimeNext(HmfModelData_Unk64_Unk8C_Struct *motion, u16 flags, f32 cur, f32 start, f32 speed) {
    speed *= Hu3DMotSpeedScale * Hu3DMotSpeed;
    if (!(flags & 9)) {
        if (!(flags & 4)) {
            cur += speed;
            if (motion->length <= cur) {
                if (flags & 2) {
                    return start;
                }
                return motion->length;
            }
        } else {
            cur -= speed;
            if (cur < start) {
                if (flags & 2) {
                    return motion->length - speed;
                }
                return start;
            }
        }
    }
    return cur;
}

// Set the motion time to the start.
void Hu3DMotionTimeStart(HmfData *hmf) {
    hmf->unkA0 = 0;
}

// Set the motion time to one before the end.
void Hu3DMotionTimeEnd(HmfData *hmf) {
    hmf->unkA0 = hmf->unk8C->length - 1;
}

// Motion time as an integer.
s16 Hu3DMotionTimeGetInt(HmfData *hmf) {
    return hmf->unkA0;
}

// Disable one curve of a motion.
void Hu3DMotionTrackOff(s16 modelId, s16 motion, s32 objName, s16 type, s16 axis) {
    Hu3DMotionTrackSet(modelId, motion, objName, type, axis, -0x8000);
}

// Enable one curve of a motion again.
void Hu3DMotionTrackOn(s16 modelId, s16 motion, s32 objName, s16 type, s16 axis) {
    Hu3DMotionTrackSet(modelId, motion, objName, type, axis, 0);
}

typedef struct UnkEspAnim {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ u16 unk04;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ u16 unk08;
} UnkEspAnim;

// Set or clear the disable bit of the curve matching object, type and axis.
void Hu3DMotionTrackSet(s16 modelId, s16 motion, s32 objName, s16 type, s16 axis, s16 disable) {
    D_800CCF58_main_Struct *anim;
    HmfData *hmf;
    UnkEspAnim *e;
    s16 objIdx;
    s16 i;
    s16 j;

    anim = &Hu3DMotionData[motion];
    hmf = HmfModelData[modelId].hmf;
    objIdx = Hu3DObjIndexGet(hmf, (const char *)objName);
    for (i = 0; i < hmf->unk16; i++) {
        for (j = 0; j < hmf->unk80[i].unk00; j++) {
            if (hmf->unk80[i].unk50[j] == objIdx) {
                break;
            }
        }
        if (j != hmf->unk80[i].unk00) {
            break;
        }
    }
    for (j = 0; j < anim->unk00; j++) {
        e = anim->unk08[j];
        if ((e->unk08 & 0x7FFF) == i && e->unk00 == type && e->unk01 == axis) {
            e->unk04 = disable | (e->unk04 & 0x7FFF);
            return;
        }
    }
}

// Set the frame step used to advance all animation.
void Hu3DFrameStepSet(f32 step) {
    Hu3DMotSpeed = step;
}
