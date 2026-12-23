// Hmf model manager: the 3D models that boards and minigames place in the world.
// A slot in HmfModelData (HmfModel) holds transform and motion state. Its hmf field points to
// the loaded geometry (HmfData), which several slots can share.
//
// HmfModel fields used here:
//   layer      bit 0: drawn by a hook or display list. Bits 1-2: draw layer. For each camera, layer
//              0 is drawn before the models, 2 along with them and 1 after them. Layer 3 is drawn
//              once, last.
//   attr       4 hidden, 0x8000 animates while paused, 0x4000 hooked to another model's object,
//              0x40000 ignores the camera view.
//   motion...  the motion being played: number, attributes, time, speed and start.
//   next...    the motion being blended to. blendLength and blendTime are the length and timer.
//   layerMotion...  a second motion played on top of the first.
//   lodModelNo      the other slot of a level-of-detail pair, used from lodDistance on.

#include "common.h"
#include "game/hmfman.h"
#include "game/camera.h"
#include "game/hmflight.h"
#include "macros.h"
#include "mallocblock.h"
#include "include_asm.h"

s32 Hu3DModelRebuild(HmfData *);
extern s32 D_800A0530_main;
extern s32 Hu3DModelAttrCur;

// graphics.c
u8 HuGfxTaskQueue(void *dispList, u16 ucode, s32 flags, void *doneQueue, s32 doneMsg);

// hmfload.c
void HmfFree(HmfData *);

// 20A20.c
void Hu3DGridKillAll(void);

// 22EB0.c
void Hu3DGfxInit(void *allocFunc, void *freeFunc, u16 vtxBufNum, u16 gfxBufNum, u16 mtxBufNum, u8 frameNum);
void Hu3DFrameBufferSwap(void);
void Hu3DModelBuild(HmfData *);
s16 Hu3DObjIndexGet(HmfData *, s32);
void Hu3DMotionInit(void);
s32 Hu3DMotionFileEntry(void *);
void Hu3DMotionAllKill(void);
void Hu3DFrameStepSet(f32);

// 30C40.c
void HuVtxAnmKillAll(void);
s32 HuVtxAnmCreate(void *, void *);

// 32160.c
void HmfAnimKillAll(void);
void HuTexKillAll(void);

// 8AC70.c
void HuMtxIdentF(void *);

// unknown
void HuParticleBurstInit(void);

extern Gfx *gMainGfxPos;

void Hmfload(HmfData *, void *, s32);
void *HmfChunkNext(void *);
void Hu3DFogClear(void);
s32 Hu3DGridCreate(s32);
s32 Hu3DMotionEntry(void *, HmfData *);

extern u8 Hu3DBGColorR;
extern u8 Hu3DBGColorG;
extern u8 Hu3DBGColorB;
extern Gfx D_800A09B0_main[];
extern Gfx D_800A0A08_main[];
extern Gfx D_800A0A38_main[];
extern s16 Hu3DMotSpeedScale;
extern s16 Hu3DCamNum;
extern s32 Hu3DModelAttrCur;
extern u16 Hu3DSortNumTbl[];
extern s8 Hu3DClipRatioIdx;
extern s32 Hu3DLayerHookTbl[];
extern u16 D_800CD2F6_main;
extern s16 Hu3DMallocTag;
extern u8 Hu3DSortCameraNo;
extern s8 Hu3DFogF;
extern u8 Hu3DBGColorF;
extern s32 Hu3DCamMtxP;
extern u16 Hu3DLayerModelTbl[][128];
extern HuCamera *Hu3DCameraCur;
extern s32 Hu3DModelFrameCnt;
extern s32 Hu3DModelCreateNum;
extern u8 Hu3DBufNo;
extern s8 HmfPauseF;
extern u16 D_800D20EE_main;
extern u16 Hu3DModelMemTag;
extern HmfData Hu3DMotionLoadWork;
extern s16 Hu3DFogMin;
extern s16 Hu3DFogMax;
extern u8 Hu3DFogColR;
extern u8 Hu3DFogColG;
extern u8 Hu3DFogColB;
void *HuTexSearchByName(HmfData *, char *);
void Hu3DObjVtxBlend(HmfData *hmf, HmfData *other, f32 t, s16 objIdx, s16 otherObjIdx, s32 all);
void Hu3DExplodeSimple(HmfData *hmf, f32 shrink, f32 spread, s32 firstGroup, u16 groupNum);
void Hu3DExplodeScatter(HmfData *hmf, f32 shrink, f32 spread, s32 firstGroup, u16 groupNum);
void Hu3DExplodeSpin(HmfData *hmf, f32 shrink, f32 spread, s32 firstGroup, u16 groupNum);
void HmfAnimFlagSet(s16, u8, u8);
void HmfAnimTimeSet(s16, s16);

const char HuMemDebugFmt[] = "%x\n";
const char Hu3DModelOverStr[] = "Model Entry Over!\n";

// Start the model manager: graphics setup, then an empty model table.
void Hu3DInit(void *allocFunc, void *freeFunc, u16 vtxBufNum, u16 gfxBufNum, u16 mtxBufNum, u8 frameNum) {
    s16 modelId;

    Hu3DGfxInit(allocFunc, freeFunc, vtxBufNum, gfxBufNum, mtxBufNum, frameNum);
    Hu3DMotionInit();
    HmfModelData = HuMemAlloc(HU3D_MODEL_MAX * sizeof(HmfModel));
    for (modelId = 0; modelId < HU3D_MODEL_MAX; modelId++) {
        HmfModelData[modelId].hmf = NULL;
    }
    Hu3DFrameBufferSwap();
    Hu3DFrameCnt = 0;
    Hu3DModelFrameCnt = 0;
    D_800D20EE_main = 1;
    HmfPauseF = 0;
    Hu3DBGColorF = 1;
    Hu3DLayerHookTbl[0] = Hu3DLayerHookTbl[1] = 0;
    HuParticleBurstInit();
    Hu3DModelCreateNum = 0;
}

// Load model data into a free slot. Returns the model id, or -1 if the table is full.
// Data starting "MT" is motion data rather than geometry.
s16 Hu3DModelCreate(u8 *data, u32 attr) {
    HmfModel *modelP;
    HmfData *hmf;
    void *motData;
    s16 modelId;
    s16 objIdx;

    for (modelId = 0; modelId < HU3D_MODEL_MAX; modelId++) {
        if (HmfModelData[modelId].hmf == NULL) {
            break;
        }
    }
    if (modelId == HU3D_MODEL_MAX) {
        osSyncPrintf(Hu3DModelOverStr);
        return -1;
    }
    Hu3DModelMemTag = 10000 + modelId * 2;
    Hu3DMallocTag = 10001 + modelId * 2;
    modelP = &HmfModelData[modelId];
    modelP->vtxAnmNo = 0xFF;
    hmf = modelP->hmf = HuMemAlloc(sizeof(HmfData));
    hmf->unk0E = Hu3DModelMemTag;
    if (data[0] == 'M' && data[1] == 'T') {
        hmf->unk14 = 0;
        hmf->unk84 = 0;
        hmf->unk38 = 0;
        hmf->unkC8 = 0;
        hmf->unk98 = NULL;
        if (data[2] == 'N' && data[3] == 'X') {
            modelP->motionNo = Hu3DMotionFileEntry(data);
            attr &= ~(0x10 | 0x1);
        } else {
            motData = data + 8;
            if (data[8] == 'M') {
                if (data[9] == 'T' && data[10] == 'N' && data[11] == 'X') {
                    modelP->motionNo = Hu3DMotionFileEntry(motData);
                    attr &= ~0x11;
                    motData = HmfChunkNext(data + 12);
                } else {
                    modelP->motionNo = 0xFF;
                }
            } else {
                modelP->motionNo = 0xFF;
            }
            modelP->vtxAnmNo = HuVtxAnmCreate(data, motData);
        }
    } else {
        Hmfload(hmf, data, attr);
        if (hmf->unk38 != 0) {
            HuMemSetTag(hmf->unk50, Hu3DMallocTag);
            modelP->gridNo = Hu3DGridCreate(modelId);
        } else {
            modelP->gridNo = -1;
        }
        hmf->unk00 = (attr >> 10) & 7;
        modelP->attr = attr;
        modelP->motionNo = Hu3DMotionEntry(data, hmf);
        if (modelP->motionNo != 0xFF) {
            if (hmf->unk14 == 0) {
                HmfFree(hmf);
            } else {
                goto skip;
            }
        }
    }
    if (hmf->unk14 == 0) {
        attr |= 4;
    }
skip:
    modelP->attr = attr;
    if (attr & 8) {
        gFreeFunc(data);
    }
    if (attr & 1) {
        Hu3DModelAttrCur = modelP->attr;
        Hu3DModelBuild(hmf);
    }
    hmf->unk0B = 1;
    if (attr & 0x10) {
        for (objIdx = 0; objIdx < hmf->unk10; objIdx++) {
            if (hmf->unk60[objIdx].unk50 & 0x06000000) {
                break;
            }
        }
        if (objIdx == hmf->unk10) {
            HuMemFreeAllWithTag(Hu3DModelMemTag);
        }
    }
    modelP->motionTime =
        modelP->motionAttr =
            modelP->motionStart =
                modelP->nextMotionTime =
                    modelP->nextMotionAttr =
                        modelP->nextMotionStart =
                            modelP->layerMotionTime =
                                modelP->layerMotionAttr =
                                    modelP->layerMotionStart = 0;
    modelP->layerMotionSpeed = 1.0f;
    modelP->nextMotionSpeed = 1.0f;
    modelP->motionSpeed = 1.0f;
    modelP->layerMotionNo = -1;
    modelP->nextMotionNo = -1;
    modelP->lodModelNo = -1;
    modelP->pos.x = modelP->pos.y = modelP->pos.z = 0.0f;
    modelP->rot.x = modelP->rot.y = modelP->rot.z = 0.0f;
    modelP->scale.x = modelP->scale.y = modelP->scale.z = 1.0f;
    modelP->cameraMask = -1;
    modelP->layer = 0;
    modelP->light = 0;
    HuMtxIdentF(modelP->mtx);
    Hu3DModelCreateNum++;
    return modelId;
}

// Make another slot that shares the geometry of linkMdlId, with its own transform.
s32 Hu3DModelLink(s16 linkMdlId) {
    HmfModel *modelP;
    s16 modelId;

    for (modelId = 0; modelId < HU3D_MODEL_MAX; modelId++) {
        if (HmfModelData[modelId].hmf == NULL) {
            break;
        }
    }
    if (modelId == HU3D_MODEL_MAX) {
        osSyncPrintf(Hu3DModelOverStr);
        return -1;
    }
    modelP = &HmfModelData[modelId];
    modelP->hmf = HmfModelData[linkMdlId].hmf;
    modelP->attr = HmfModelData[linkMdlId].attr;
    modelP->layer = HmfModelData[linkMdlId].layer;
    modelP->gridNo = HmfModelData[linkMdlId].gridNo;
    modelP->motionNo = HmfModelData[linkMdlId].motionNo;
    modelP->hmf->unk0B++;
    modelP->motionTime =
        modelP->motionAttr =
            modelP->motionStart =
                modelP->nextMotionTime =
                    modelP->nextMotionAttr =
                        modelP->nextMotionStart =
                            modelP->layerMotionTime =
                                modelP->layerMotionAttr =
                                    modelP->layerMotionStart = 0;
    modelP->layerMotionSpeed = 1.0f;
    modelP->nextMotionSpeed = 1.0f;
    modelP->motionSpeed = 1.0f;
    modelP->layerMotionNo = -1;
    modelP->nextMotionNo = -1;
    modelP->lodModelNo = -1;
    modelP->vtxAnmNo = -1;
    modelP->light = 0;
    modelP->pos.x = modelP->pos.y = modelP->pos.z = 0.0f;
    modelP->rot.x = modelP->rot.y = modelP->rot.z = 0.0f;
    modelP->scale.x = modelP->scale.y = modelP->scale.z = 1.0f;
    modelP->cameraMask = -1;
    HuMtxIdentF(modelP->mtx);
    Hu3DModelCreateNum++;
    return modelId;
}

void Hu3DMtxRotApply(f32 mf[4][4], f32 x, f32 y, f32 z);
void HuMtxRotXYZF(f32 mf[4][4], f32 x, f32 y, f32 z);

// Make a model around a display list, or with no geometry for a draw hook.
// mode bits 1-2 pick the draw layer. Layer 2 builds one object so it can be transformed.
s32 Hu3DDisplayListModelCreate(s32 modelAttr, void *dl, s32 mode) {
    HmfModel *modelP;
    HmfData *hmf;
    s16 modelId;

    for (modelId = 0; modelId < HU3D_MODEL_MAX; modelId++) {
        if (HmfModelData[modelId].hmf == NULL) {
            break;
        }
    }
    if (modelId == HU3D_MODEL_MAX) {
        osSyncPrintf(Hu3DModelOverStr);
        return -1;
    }
    Hu3DModelMemTag = 10000 + modelId * 2;
    Hu3DMallocTag = 10001 + modelId * 2;
    modelP = &HmfModelData[modelId];
    hmf = modelP->hmf = HuMemAllocTag(sizeof(HmfData), Hu3DMallocTag);
    hmf->unk0E = Hu3DModelMemTag;
    hmf->unk3C = dl;
    hmf->unk0B = 1;
    hmf->unk00 = ((u32)modelAttr >> 10) & 7;
    modelP->drawHook = 0;
    modelP->hmf->unk98 = NULL;
    modelP->vtxAnmNo = 0xFF;
    modelP->attr = modelAttr | 1;
    modelP->motionTime =
        modelP->motionAttr =
            modelP->motionStart =
                modelP->nextMotionTime =
                    modelP->nextMotionAttr =
                        modelP->nextMotionStart = 0;
    modelP->nextMotionSpeed = 1.0f;
    modelP->motionSpeed = 1.0f;
    modelP->nextMotionNo = -1;
    modelP->motionNo = -1;
    modelP->lodModelNo = -1;
    modelP->light = 0;
    modelP->pos.x = modelP->pos.y = modelP->pos.z = 0.0f;
    modelP->rot.x = modelP->rot.y = modelP->rot.z = 0.0f;
    modelP->scale.x = modelP->scale.y = modelP->scale.z = 1.0f;
    switch (mode & 6) {
        case 4:
            HuMtxIdentF(modelP->mtx);
            hmf->unk3C = HuMemAllocTag(4, Hu3DMallocTag);
            hmf->unk3C->unk00[0] = dl;
            hmf->unk60 = HuMemAllocTag(0x68, Hu3DMallocTag);
            hmf->unk10 = 1;
            hmf->unk14 = 1;
            hmf->unk38 = 0;
            hmf->unkC8 = NULL;
            hmf->unk60->unk50 = 0;
            hmf->unk60->unk20 = -1;
            hmf->unk60->unk5C = -1;
            hmf->unk60->unk60 = 0;
            hmf->unkB4 = 0;
            hmf->unk0A = 0;
            hmf->unkD4 = Hu3DMtxRotApply;
            hmf->unkD8 = HuMtxRotXYZF;
            hmf->unk60->unk42 = hmf->unk60->unk44 = hmf->unk60->unk46 = -0x8000;
            hmf->unk60->unk48 = hmf->unk60->unk4A = hmf->unk60->unk4C = -0x8000;
        case 0:
        case 2:
            modelP->cameraMask = -1;
            break;
        case 6:
            modelP->cameraMask = 0;
            break;
    }
    modelP->layer = mode | 1;
    Hu3DModelCreateNum++;
    return modelId;
}

// Link a model and set its type and layer bits.
s16 Hu3DModelLinkLayer(s16 linkMdlId, s8 typeBits) {
    s16 modelId = Hu3DModelLink(linkMdlId);

    if (modelId < 0) {
        return -1;
    }
    HmfModelData[modelId].layer = typeBits;
    return modelId;
}

// Change the draw layer. Layer 3 (bits 6) is drawn once after all cameras, so its camera mask is 0.
void Hu3DModelLayerSet(s16 modelId, u8 layerBits) {
    HmfModel *model = &HmfModelData[modelId];

    u8 flags = (model->layer & 0xF9) | 1;

    model->layer = layerBits | flags;
    if (layerBits == 6) {
        model->cameraMask = 0;
    } else {
        model->cameraMask = 0xFF;
    }
}

// Make a model that calls hook to add its own drawing commands.
s16 Hu3DHookFuncCreate(s32 attr, void (*hook)(Gfx **, s32, s32), u8 mode) {
    s16 modelId = Hu3DDisplayListModelCreate(attr, NULL, mode);
    HmfModel *model = &HmfModelData[modelId];

    model->drawHook = hook;
    return modelId;
}

void Hu3DGridKill(s16 grid);
void HuVtxAnmKill(s32 id);
void HuTexRelease(HmfData *hmf);

// Delete a model. Shared data is freed only when its last user goes.
void Hu3DModelKill(s16 modelId) {
    HmfData *hmf;
    s16 i;

    if (HmfModelData[modelId].hmf == NULL) {
        return;
    }
    Hu3DModelCreateNum--;
    if (HmfModelData[modelId].lodModelNo != 0xFF && HmfModelData[modelId].lodDistance != 0.0f) {
        hmf = HmfModelData[modelId].lodHmf;
    } else {
        hmf = HmfModelData[modelId].hmf;
    }
    HmfModelData[modelId].hmf = NULL;
    if (HmfModelData[modelId].layer & 1) {
        if (--hmf->unk0B == 0) {
            HuMemDelayedFreeAllWithTag(hmf->unk0E);
            HuMemDelayedFreeAllWithTag(hmf->unk0E + 1);
        }
        return;
    }
    if ((u8)HmfModelData[modelId].layer != 0) {
        return;
    }
    if (--hmf->unk0B != 0) {
        return;
    }
    if (hmf->unkBC != NULL) {
        for (i = 0; i < 6; i++) {
            if (gCameraList[i].modelNo == modelId) {
                gCameraList[i].modelNo = -1;
                break;
            }
        }
    }
    HuMemDelayedFreeAllWithTag(hmf->unk0E);
    HuMemDelayedFreeAllWithTag(hmf->unk0E + 1);
    HuTexRelease(hmf);
    if (hmf->unk38 != 0) {
        Hu3DGridKill(HmfModelData[modelId].gridNo);
    }
    if (HmfModelData[modelId].vtxAnmNo != 0xFF) {
        HuVtxAnmKill(HmfModelData[modelId].vtxAnmNo);
    }
    if (hmf->unkC8 != NULL) {
        for (i = 0; i < hmf->unk2A; i++) {
            HmfAnimKill(hmf->unkC8[i]);
        }
    }
    HuMemDelayedFree(hmf);
    if (HmfModelData[modelId].motionNo != 0xFF) {
        Hu3DMotionKill(HmfModelData[modelId].motionNo);
    }
}

// Delete every model and reset the systems that go with them.
void Hu3DModelAllKill(void) {
    s16 i;

    for (i = 0; i < HU3D_MODEL_MAX; i++) {
        if (HmfModelData[i].hmf != NULL) {
            Hu3DModelKill(i);
        }
    }
    HuTexKillAll();
    HmfAnimKillAll();
    HuVtxAnmKillAll();
    Hu3DGridKillAll();
    Hu3DMotionAllKill();
    Hu3DFogClear();
    Hu3DLayerHookTbl[0] = Hu3DLayerHookTbl[1] = 0;
    Hu3DFrameStepSet(1.0f);
    HmfHiliteLightSet(1);
    HuParticleBurstInit();
}

typedef struct {
    /* 0x00 */ s16 next;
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

extern HmfSortNode *Hu3DSortList[];
extern HmfSortEntry *Hu3DSortEntryTbl;
extern s32 Hu3DDrawCnt;
extern Gfx D_800A09C8_main[];
extern s32 Hu3DGfxStart;
extern s16 Hu3DCamBufNo;
extern u8 Hu3DCameraNo;
Gfx *Hu3DLayerDraw(Gfx *taskStart, s16 layer, u16 cameraMask);
void Hu3DCamMotionApply(s16);
void Hu3DSortListInit(void);
void Hu3DModelLodUpdate(s16);
void HuParticleDraw(s16, s16);
void Hu3DMtxScaleApply(f32 mf[4][4], f32 x, f32 y, f32 z);
void Hu3DMtxCat(f32 *, f32 mf[4][4], Mtx *);
void Hu3DMtxCopy(Mtx *, f32 *);
void HmfLightLocalExec(HmfModel *);
void HuMtxL2F(Mtx *, Mtx *);
void Hu3DModelDraw(HmfData *, Mtx *, f32 mf[4][4]);
void HuVtxAnmExec(HmfModel *, f32);
void Hu3DMotionColorExec(HmfData *);
void Hu3DModelTexAnimSync(HmfModel *);
void Hu3DMotionNext(HmfModel *, u16);
void HmfAnimExec(u16);
void WipeExecAlways(Gfx **);
Gfx *pfDrawFonts(Gfx *);
Gfx *Hu3DSortListDraw(s16 camera, Gfx *setup, Gfx *init);

// Draw one frame: for each camera, place and animate every visible model and build
// its display list. Then advance motion times and add the wipe and debug text.
void Hu3DExec(void **frameBuffers, u16 frames) {
    Mtx mtx;
    f32 scaleMtx[4][4];
    f32 mf[4][4];
    HmfModel *model;
    HmfData *hmf;
    HmfModelData_UnkBC_Struct *bc;
    Gfx *gfx;
    Gfx *gfx2;
    s32 extraDl;
    s32 count;
    s32 i;
    s32 mask;
    s32 perfId;
    s32 type;
    s16 linkIdx;
    s16 objIdx;

    mask = 1;
    gfx = NULL;
    if (D_800D20EE_main != 0) {
        gSPEndDisplayList(gMainGfxPos++);
        Hu3DSortNumTbl[0] = Hu3DSortNumTbl[1] = Hu3DSortNumTbl[2] = Hu3DSortNumTbl[3] = 0;
        for (i = 0; i < 128; i++) {
            model = &HmfModelData[i];
            if (model->hmf != NULL && !(model->attr & 4) && (u8)model->layer != 0) {
                type = ((u8)model->layer & 6) >> 1;
                Hu3DLayerModelTbl[type][Hu3DSortNumTbl[type]] = i;
                Hu3DSortNumTbl[type]++;
            }
        }
        extraDl = Hu3DGfxStart;
        Hu3DCameraNo = Hu3DSortCameraNo = 0;
        for (; Hu3DCameraNo < Hu3DCamNum; Hu3DCameraNo++) {
            if (extraDl == 0) {
                gfx = Hu3DLayerDraw(gfx, 1, mask);
                gDPFullSync(gMainGfxPos++);
                gSPEndDisplayList(gMainGfxPos++);
                HuGfxTaskQueue(gfx, Hu3DSortCameraNo, 0, NULL, 0);
            }
            Hu3DSortListInit();
            Hu3DCameraCur = &gCameraList[Hu3DCameraNo];
            Hu3DCamMtxP = (s32)&Hu3DCameraCur->mtxs[Hu3DCamBufNo];
            gfx = gMainGfxPos;
            if (Hu3DCameraCur->modelNo != -1) {
                Hu3DCamMotionApply(Hu3DCameraNo);
            }
            Hu3DCamDisplayListSet(Hu3DCameraNo, &gMainGfxPos);
            Hu3DCamScissorApply(Hu3DCameraNo, &gMainGfxPos);
            mask = 1 << Hu3DCameraNo;
            gSPDisplayList(gMainGfxPos++, D_800A09C8_main);
            gSPEndDisplayList(gMainGfxPos++);
            gfx2 = gMainGfxPos;
            if (extraDl != 0) {
                gSPDisplayList(gMainGfxPos++, extraDl);
            }
            Hu3DCamScissorApply(Hu3DCameraNo, &gMainGfxPos);
            if (Hu3DCameraCur->preDrawHook != NULL) {
                Hu3DCameraCur->preDrawHook(Hu3DCameraNo);
            }
            if (Hu3DLayerHookTbl[0] != 0) {
                ((void (*)(Gfx **, s32, s16))Hu3DLayerHookTbl[0])(&gMainGfxPos, Hu3DCamMtxP, Hu3DCameraNo);
            }
            if (Hu3DLayerHookTbl[1] != 0) {
                ((void (*)(Gfx **, s32, s16))Hu3DLayerHookTbl[1])(&gMainGfxPos, Hu3DCamMtxP, Hu3DCameraNo);
            }
            gfx2 = Hu3DLayerDraw(gfx2, 0, mask);
            gSPEndDisplayList(gMainGfxPos++);
            perfId = HuProfGfxSampleStart(200, 255, 0);
            count = Hu3DModelCreateNum;
            for (i = 0; count != 0; i++) {
                model = &HmfModelData[i];
                if (model->hmf == NULL) {
                    continue;
                }
                count--;
                if (model->attr & 0x800000) {
                    Hu3DModelRemakeStatic(i);
                }
                hmf = model->hmf;
                if (Hu3DCameraNo == 0) {
                    hmf->unk0C = 0;
                }
                if ((model->attr & 4) || !(model->cameraMask & mask)) {
                    continue;
                }
                if ((u8)model->layer != 0 && ((u8)model->layer & 6) != 4) {
                    continue;
                }
                if (hmf->unk38 != 0 && Hu3DCameraCur->modelHook != NULL) {
                    Hu3DCameraCur->modelHook(Hu3DCameraCur->modelHookData, model);
                    continue;
                }
                if (model->lodModelNo != 0xFF) {
                    Hu3DModelLodUpdate(i);
                }
                if (model->attr & 0x1000000) {
                    bc = model->unkBC;
                    if ((HmfPauseF == 0 || (model->attr & 0x8000)) && !(bc->unk04 & 2)) {
                        bc->unk18(i);
                    }
                    HuParticleDraw(i, bc->unk00);
                }
                hmf->unk0A = 1;
                hmf->unk01 = model->layer;
                Hu3DModelAttrCur = model->attr;
                if (!(model->attr & 0x40000)) {
                    guMtxL2F(mf, &((HuCamMtxs *)Hu3DCamMtxP)->lookAtMtx);
                    if (model->pos.x != 0.0f || model->pos.y != 0.0f || model->pos.z != 0.0f) {
                        Hu3DMtxTransApply((Mtx *)mf, model->pos.x, model->pos.y, model->pos.z);
                    }
                    if (model->rot.x != 0.0f || model->rot.y != 0.0f || model->rot.z != 0.0f) {
                        Hu3DMtxRotApply(mf, model->rot.x, model->rot.y, model->rot.z);
                    }
                    if (model->scale.x != 1.0f || model->scale.y != 1.0f || model->scale.z != 1.0f) {
                        Hu3DMtxScaleApply(mf, model->scale.x, model->scale.y, model->scale.z);
                        scaleMtx[0][0] = model->scale.x;
                        scaleMtx[1][1] = model->scale.y;
                        scaleMtx[2][2] = model->scale.z;
                        scaleMtx[3][3] = 1.0f;
                        scaleMtx[0][1] = scaleMtx[0][2] = scaleMtx[0][3] = scaleMtx[1][0] = scaleMtx[1][2] = scaleMtx[1][3] =
                            scaleMtx[2][0] = scaleMtx[2][1] = scaleMtx[2][3] = scaleMtx[3][0] = scaleMtx[3][1] = scaleMtx[3][2] = 0.0f;
                    } else {
                        HuMtxIdentF(scaleMtx);
                    }
                    Hu3DMtxCat(model->mtx, mf, &mtx);
                } else {
                    Hu3DMtxCopy(&mtx, model->mtx);
                    if (model->pos.x != 0.0f || model->pos.y != 0.0f || model->pos.z != 0.0f) {
                        Hu3DMtxTransApply(&mtx, model->pos.x, model->pos.y, model->pos.z);
                    }
                    if (model->rot.x != 0.0f || model->rot.y != 0.0f || model->rot.z != 0.0f) {
                        Hu3DMtxRotApply((f32 (*)[4])&mtx, model->rot.x, model->rot.y, model->rot.z);
                    }
                    if (model->scale.x != 1.0f || model->scale.y != 1.0f || model->scale.z != 1.0f) {
                        Hu3DMtxScaleApply((f32 (*)[4])&mtx, model->scale.x, model->scale.y, model->scale.z);
                        scaleMtx[0][0] = model->scale.x;
                        scaleMtx[1][1] = model->scale.y;
                        scaleMtx[2][2] = model->scale.z;
                        scaleMtx[3][3] = 1.0f;
                        scaleMtx[0][1] = scaleMtx[0][2] = scaleMtx[0][3] = scaleMtx[1][0] = scaleMtx[1][2] = scaleMtx[1][3] =
                            scaleMtx[2][0] = scaleMtx[2][1] = scaleMtx[2][3] = scaleMtx[3][0] = scaleMtx[3][1] = scaleMtx[3][2] = 0.0f;
                    } else {
                        HuMtxIdentF(scaleMtx);
                    }
                }
                hmf->unkD0 = (s32)model->light;
                if (model->light != NULL) {
                    HmfLightLocalExec(model->light);
                }
                if (model->motionNo != 0xFF) {
                    hmf->unk8C = (HmfModelData_Unk64_Unk8C_Struct *)&Hu3DMotionData[model->motionNo];
                    hmf->unkA0 = model->motionTime;
                    if (model->layerMotionNo != 0xFF) {
                        hmf->unk94 = (HmfModelData_Unk64_Unk8C_Struct *)&Hu3DMotionData[model->layerMotionNo];
                        hmf->unkAC = model->layerMotionTime;
                    } else {
                        hmf->unk94 = NULL;
                    }
                    if (model->nextMotionNo != 0xFF) {
                        if (model->blendLength != 0) {
                            hmf->unk90 = (HmfModelData_Unk64_Unk8C_Struct *)&Hu3DMotionData[model->nextMotionNo];
                            hmf->unkA4 = model->nextMotionTime;
                            hmf->unkA8 = (f32)model->blendTime / (f32)model->blendLength;
                            if (HmfPauseF == 0) {
                                model->blendTime += frames;
                            }
                            if (model->blendTime >= model->blendLength) {
                                model->motionNo = model->nextMotionNo;
                                model->motionTime = model->nextMotionTime;
                                model->motionAttr = model->nextMotionAttr;
                                model->motionStart = model->nextMotionStart;
                                model->nextMotionNo = 0xFF;
                            }
                        } else {
                            hmf->unk90 = NULL;
                        }
                    } else {
                        hmf->unk90 = NULL;
                    }
                } else {
                    hmf->unk8C = hmf->unk90 = hmf->unk94 = NULL;
                }
                if (Hu3DModelAttrCur & 0x4000) {
                    linkIdx = model->hookHmf->unk00;
                    objIdx = model->hookObjNo;
                    HuMtxL2F(&mtx, Hu3DSortEntryTbl[Hu3DSortList[linkIdx][model->hookHmf->unk60[objIdx].unk1D].idx].unk44);
                }
                Hu3DModelDraw(hmf, &mtx, scaleMtx);
                hmf->unk0C++;
                if (model->vtxAnmNo != 0xFF || hmf->unkB4 != 0) {
                    HuVtxAnmExec(model, model->motionTime);
                }
                if (hmf->unk98 != NULL) {
                    Hu3DMotionColorExec(hmf);
                }
                if (hmf->unkC8 != NULL) {
                    Hu3DModelTexAnimSync(model);
                }
            }
            extraDl = 0;
            HuProfGfxSampleEnd(perfId);
            gfx = Hu3DSortListDraw(Hu3DCameraNo, gfx, gfx2);
            if (Hu3DCameraCur->postDrawHook != NULL) {
                Hu3DCameraCur->postDrawHook(Hu3DCameraNo);
            }
        }
        for (i = 0; i < 128; i++) {
            model = &HmfModelData[i];
            if (model->hmf == NULL || (model->attr & 4)) {
                continue;
            }
            if (HmfPauseF != 0 && !(model->attr & 0x8000)) {
                continue;
            }
            if (model->motionNo == 0xFF) {
                continue;
            }
            Hu3DMotionNext(model, frames);
            if (model->hmf->unk98 != NULL && (u8)model->layer == 0) {
                model->hmf->unk98->unk08 = model->motionTime;
            }
        }
        if (HmfPauseF == 0) {
            HmfAnimExec(frames);
        }
        gfx = Hu3DLayerDraw(gfx, 1, mask);
        gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
        gfx = Hu3DLayerDraw(gfx, 3, 0);
        gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
        WipeExecAlways(&gMainGfxPos);
        gMainGfxPos = pfDrawFonts(gMainGfxPos);
        gDPFullSync(gMainGfxPos++);
        gSPEndDisplayList(gMainGfxPos++);
        HuGfxTaskQueue(gfx, Hu3DSortCameraNo, 1, frameBuffers, 0x309);
        Hu3DDrawCnt++;
    }
}

// Add the models of one draw layer that the camera mask can see. A mask of 0 takes them all.
// Ends the graphics task first when a model needs another task type.
Gfx *Hu3DLayerDraw(Gfx *taskStart, s16 layer, u16 cameraMask) {
    s16 i;

    for (i = 0; i < Hu3DSortNumTbl[layer]; i++) {
        HmfModel *model = &HmfModelData[Hu3DLayerModelTbl[layer][i]];

        if (!(model->cameraMask & cameraMask) && cameraMask != 0) {
            continue;
        }
        D_800CD2F6_main = Hu3DLayerModelTbl[layer][i];
        if (model->hmf->unk00 != Hu3DSortCameraNo) {
            gDPFullSync(gMainGfxPos++);
            gSPEndDisplayList(gMainGfxPos++);
            HuGfxTaskQueue(taskStart, Hu3DSortCameraNo, 0, NULL, 0);
            Hu3DSortCameraNo = model->hmf->unk00;
            taskStart = gMainGfxPos;
        }
        if (model->drawHook != NULL) {
            model->drawHook(&gMainGfxPos, Hu3DCamMtxP, (s32)Hu3DCameraCur);
        } else if (model->hmf->unk3C != NULL) {
            gSPDisplayList(gMainGfxPos++, model->hmf->unk3C);
        }
    }
    return taskStart;
}

// Forget all models and cameras without freeing them one by one.
void Hu3DReset(void) {
    s16 i;

    HuMemSetDirty();
    for (i = 0; i < HU3D_MODEL_MAX; i++) {
        HmfModelData[i].hmf = NULL;
    }
    gCameraList = NULL;
    Hu3DCamNum = 0;
    Hu3DBufNo = 0;
    D_800D20EE_main = 0;
}

// Clear the depth buffer and set up the color buffer for a new frame.
void Hu3DFrameBufferClear(u32 colorBuffer, u32 depthBuffer) {
    gSPSegment(gMainGfxPos++, 0x00, 0x00000000);
    gSPDisplayList(gMainGfxPos++, D_800A09B0_main);
    gDPSetDepthImage(gMainGfxPos++, depthBuffer);
    gDPSetColorImage(gMainGfxPos++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, depthBuffer);
    gSPDisplayList(gMainGfxPos++, D_800A0A08_main);
    gDPSetColorImage(gMainGfxPos++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, colorBuffer);
    if (Hu3DBGColorF != 0) {
        gDPSetFillColor(gMainGfxPos++, PACK_FILL_COLOR(Hu3DBGColorR, Hu3DBGColorG, Hu3DBGColorB, 1));
        gSPDisplayList(gMainGfxPos++, D_800A0A38_main);
    }
}

// Set a model position.
void Hu3DModelPosSet(s16 idx, f32 x, f32 y, f32 z) {
    if (idx >= 0 && HmfModelData[idx].hmf != NULL) {
        HmfModelData[idx].pos.x = x;
        HmfModelData[idx].pos.y = y;
        HmfModelData[idx].pos.z = z;
    }
}

// Read a model position.
void Hu3DModelPosGet(s16 idx, Vec *pos) {
    pos->x = HmfModelData[idx].pos.x;
    pos->y = HmfModelData[idx].pos.y;
    pos->z = HmfModelData[idx].pos.z;
}

// Set a model rotation.
void Hu3DModelRotSet(s16 idx, f32 x, f32 y, f32 z) {
    if (idx >= 0 && HmfModelData[idx].hmf != NULL) {
        HmfModelData[idx].rot.x = x;
        HmfModelData[idx].rot.y = y;
        HmfModelData[idx].rot.z = z;
    }
}

// Set a model scale.
void Hu3DModelScaleSet(s16 idx, f32 x, f32 y, f32 z) {
    if (idx >= 0 && HmfModelData[idx].hmf != NULL) {
        HmfModelData[idx].scale.x = x;
        HmfModelData[idx].scale.y = y;
        HmfModelData[idx].scale.z = z;
    }
}

// Change attribute bits on every model.
void Hu3DModelAllAttrChange(s16 clearBits, s32 setBits) {
    s16 i;

    for (i = 0; i < HU3D_MODEL_MAX; i++) {
        Hu3DModelAttrChange(i, clearBits, setBits);
    }
}

// Clear then set attribute bits on one model.
void Hu3DModelAttrChange(s16 modelId, s32 clearBits, s32 setBits) {
    HmfModel *model = &HmfModelData[modelId];

    if (model->hmf != NULL) {
        if (clearBits & 0xB3F82) {
            setBits |= 0x800000;
        }
        if (clearBits & 0x1C00) {
            Hu3DModelTaskModeSet(modelId, setBits & 0x1C00);
        }
        model->attr &= ~clearBits;
        model->attr |= setBits;
    }
}

// Clear then set flag bits on every object in a model.
void Hu3DModelObjAllAttrChange(s16 modelId, s32 clearBits, s32 setBits) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    s16 i;

    for (i = 0; i < hmf->unk10; i++) {
        hmf->unk60[i].unk50 &= ~clearBits;
        hmf->unk60[i].unk50 |= setBits;
    }
}

// Clear then set flag bits on one object, found by name.
void Hu3DModelObjAttrChange(s16 modelId, s32 objName, s32 clearBits, s32 setBits) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    s16 objIdx = Hu3DObjIndexGet(hmf, objName);

    if (objIdx >= 0) {
        hmf->unk60[objIdx].unk50 &= ~clearBits;
        hmf->unk60[objIdx].unk50 |= setBits;
    }
}

// Rebuild a model's static vertices and display lists from its loaded data. If it had private
// vertex buffers, they are made again too.
// The debug string calls this RemakeStatic. It fails once Hu3DModelDynamicFree has freed that data.
void Hu3DModelRemakeStatic(s16 modelId) {
    Hu3DModelAttrChange(modelId, 0x00800001, 1);
    Hu3DModelAttrCur = HmfModelData[modelId].attr;

    if (Hu3DModelAttrCur & 0x10) {
        osSyncPrintf("RemakeStatic Error! Executed DynamicFree already!\n");
        D_800A0530_main = 0x10002;
        return;
    }

    if (Hu3DModelRebuild(HmfModelData[modelId].hmf) != NULL) {
        Hu3DModelVtxBufferCopy(modelId);
    }
}

// Free the loaded coordinates and face lists, which only a rebuild needs, and mark it (attribute
// 0x10).
// Probably the "DynamicFree" of the error message in Hu3DModelRemakeStatic.
s32 Hu3DModelDynamicFree(s16 modelId) {
    if (HmfModelData[modelId].hmf->unk0A != 0) {
        HuMemDelayedFreeAllWithTag(HmfModelData[modelId].hmf->unk0E);
    } else {
        HuMemFreeAllWithTag(HmfModelData[modelId].hmf->unk0E);
    }
    Hu3DModelAttrChange(modelId, 16, 16);
}

// Play the motion that another model is using, from the start.
void Hu3DMotionCopy(s16 modelId, s16 srcId) {
    HmfModel *model = &HmfModelData[modelId];

    model->motionNo = HmfModelData[srcId].motionNo;
    model->motionAttr = 0;
    model->motionStart = model->motionTime = 0.0f;
    model->motionSpeed = 1.0f;
    model->nextMotionNo = 0xFF;
}

// Blend to another motion over blendTime. A blend already running is finished first.
void Hu3DMotionShiftSet(s16 modelId, s16 motion, s16 start, s16 blendTime, s16 attr) {
    HmfModel *model;

    model = &HmfModelData[modelId];
    if (model->nextMotionNo != 0xFF) {
        model->motionNo = model->nextMotionNo;
        model->motionTime = model->nextMotionTime;
        model->motionAttr = model->nextMotionAttr;
        model->motionStart = model->nextMotionStart;
    }
    model->nextMotionNo = (u8)motion;
    model->nextMotionTime = start;
    model->blendTime = (u16)0;
    model->blendLength = blendTime;
    model->nextMotionAttr = (u8)attr;
    model->nextMotionStart = 0.0f;
}

// Set the motion time, capped at the motion length.
void Hu3DMotionTimeSet(s16 modelId, f32 time) {
    HmfModel *model = &HmfModelData[modelId];
    f32 max = Hu3DMotionData[model->motionNo].unk02;

    if (max < time) {
        model->motionTime = max;
    } else {
        model->motionTime = time;
    }
}

// Time of the overlay motion, never below 0.
f32 Hu3DMotionOverlayTimeGet(s16 modelId) {
    if (HmfModelData[modelId].layerMotionTime < 0.0f) {
        return 0.0f;
    }
    return HmfModelData[modelId].layerMotionTime;
}

// Length of the overlay motion.
f32 Hu3DMotionOverlayMaxTimeGet(s16 modelId) {
    if (HmfModelData[modelId].layerMotionTime < 0.0f) {
        return 0.0f;
    }
    return Hu3DMotionData[HmfModelData[modelId].layerMotionNo].unk02;
}

// Time of the motion being blended to, or -1 if there is no blend.
f32 Hu3DMotionShiftTimeGet(s16 modelId) {
    if (HmfModelData[modelId].nextMotionNo == 0xFF) {
        return -1.0f;
    }
    return HmfModelData[modelId].nextMotionTime;
}

// Clear then set motion attribute bits.
void Hu3DMotionAttrChange(s16 modelId, s16 clearBits, s16 setBits) {
    HmfModel *model = &HmfModelData[modelId];

    model->motionAttr &= ~clearBits;
    model->motionAttr |= setBits;
    if (model->hmf->unk98 != NULL) {
        model->hmf->unk98->unk02 &= ~clearBits;
        model->hmf->unk98->unk02 |= setBits;
    }
    if (model->nextMotionNo != 0xFF) {
        model->nextMotionAttr &= ~clearBits;
        model->nextMotionAttr |= setBits;
    }
}

// Set which cameras draw the model.
void Hu3DModelCameraSet(s16 modelId, s16 cameraMask) {
    if (modelId >= 0 && HmfModelData[modelId].hmf != NULL) {
        HmfModelData[modelId].cameraMask = cameraMask;
    }
}

// Set attribute bits 0x1C00, which also pick the graphics task type for the model.
void Hu3DModelTaskModeSet(s16 modelId, u32 bits) {
    HmfModelData[modelId].attr &= ~0x1C00;
    HmfModelData[modelId].attr |= bits;
    HmfModelData[modelId].hmf->unk00 = (bits >> 10) & 7;
}

// Set the motion speed.
void Hu3DMotionSpeedSet(s16 modelId, f32 speed) {
    HmfModel *modelP = &HmfModelData[modelId];

    modelP->motionSpeed = speed;
}

// Give a model private copies of any vertex buffers that still point at the static
// vertices. An older note called this "DynamicFree", which looks wrong.
void Hu3DModelVtxBufferCopy(s16 modelId) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    s16 vtxNum;
    s16 i;
    s16 j;

    for (i = 0; i < Hu3DBufNum; i++) {
        src = hmf->unk40;
        if ((Vtx_t *)hmf->unk44[i] == src) {
            vtxNum = hmf->unk18;
            hmf->unk44[i] = HuMemAllocTag(vtxNum * sizeof(Vtx_t), hmf->unk0E + 1);
            dst = (Vtx_t *)hmf->unk44[i];
            for (j = 0; j < vtxNum; j++) {
                *dst++ = *src++;
            }
        }
    }
}

// Blend all vertices with another model's: t of this one and 1 - t of the other.
void Hu3DModelVtxBlend(s16 modelId, s16 otherId, f32 t) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Vtx_tn *src = hmf->unk40;
    Vtx_tn *src2 = HmfModelData[otherId].hmf->unk40;
    Vtx_tn *dst = (Vtx_tn *)hmf->unk44[Hu3DBufNo];
    s16 vtxNum;
    s16 i;

    vtxNum = hmf->unk18;
    for (i = 0; i < vtxNum; i++, dst++) {
        *dst = *src;
        if (src->ob[0] != src2->ob[0] || src->ob[1] != src2->ob[1] || src->ob[2] != src2->ob[2]) {
            dst->ob[0] = src->ob[0] * t + src2->ob[0] * (1.0f - t);
            dst->ob[1] = src->ob[1] * t + src2->ob[1] * (1.0f - t);
            dst->ob[2] = src->ob[2] * t + src2->ob[2] * (1.0f - t);
            dst->n[0] = src->n[0] * t + src2->n[0] * (1.0f - t);
            dst->n[1] = src->n[1] * t + src2->n[1] * (1.0f - t);
            dst->n[2] = src->n[2] * t + src2->n[2] * (1.0f - t);
        }
        src++;
        src2++;
    }
}

// Vertex blend for the object with the same name in two models.
void Hu3DModelObjVtxBlend(s16 modelId, s16 otherId, f32 t, const char *name, s32 copyRest) {
    HmfData *hmf0 = HmfModelData[modelId].hmf;
    HmfData *hmf1 = HmfModelData[otherId].hmf;
    s16 idx0 = Hu3DObjIndexGet(hmf0, name);
    s16 idx1 = Hu3DObjIndexGet(hmf1, name);

    if (idx0 == -1 || idx1 == -1) {
        return;
    }
    Hu3DObjVtxBlend(hmf0, hmf1, t, idx0, idx1, copyRest);
}

// Vertex blend between a named object in each of two models.
void Hu3DModelObjVtxBlendEx(s16 modelId, s16 otherId, f32 t, const char *name0, const char *name1, s32 copyRest) {
    HmfData *hmf0 = HmfModelData[modelId].hmf;
    HmfData *hmf1 = HmfModelData[otherId].hmf;
    s16 idx0 = Hu3DObjIndexGet(hmf0, name0);
    s16 idx1 = Hu3DObjIndexGet(hmf1, name1);

    if (idx0 == -1 || idx1 == -1) {
        return;
    }
    Hu3DObjVtxBlend(hmf0, hmf1, t, idx0, idx1, copyRest);
}

// Blend one object's vertices. If all is set, the other vertices are copied across.
void Hu3DObjVtxBlend(HmfData *hmf, HmfData *other, f32 t, s16 objIdx, s16 otherObjIdx, s32 all) {
    Vtx_tn *src;
    Vtx_tn *src2;
    Vtx_tn *dst;
    s16 start;
    s16 count;
    s16 i;

    start = 0;
    if (all) {
        src = hmf->unk40;
        dst = (Vtx_tn *)hmf->unk44[Hu3DBufNo];
        start = hmf->unk60[objIdx].unk28;
        for (i = 0; i < start; i++) {
            *dst++ = *src++;
        }
    }
    src = (Vtx_tn *)hmf->unk40 + hmf->unk60[objIdx].unk28;
    src2 = (Vtx_tn *)other->unk40 + other->unk60[otherObjIdx].unk28;
    dst = (Vtx_tn *)hmf->unk44[Hu3DBufNo] + hmf->unk60[objIdx].unk28;
    count = hmf->unk60[objIdx].unk2A;
    for (i = 0; i < count; i++, dst++) {
        *dst = *src;
        if (src->ob[0] != src2->ob[0] || src->ob[1] != src2->ob[1] || src->ob[2] != src2->ob[2]) {
            dst->ob[0] = src->ob[0] * t + src2->ob[0] * (1.0f - t);
            dst->ob[1] = src->ob[1] * t + src2->ob[1] * (1.0f - t);
            dst->ob[2] = src->ob[2] * t + src2->ob[2] * (1.0f - t);
            dst->n[0] = src->n[0] * t + src2->n[0] * (1.0f - t);
            dst->n[1] = src->n[1] * t + src2->n[1] * (1.0f - t);
            dst->n[2] = src->n[2] * t + src2->n[2] * (1.0f - t);
        }
        src++;
        src2++;
    }
    if (all) {
        start += count;
        count = hmf->unk18;
        for (i = start; i < count; i++) {
            *dst++ = *src++;
        }
    }
}

// Set a speed factor applied to all motions.
void Hu3DMotionSpeedScaleSet(s16 scale) {
    Hu3DMotSpeedScale = scale;
}

// Find the group entry (unk80 or unk68) that contains an object, or -1.
void *Hu3DModelObjGroupGet(s16 modelId, s32 objName) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    s16 objIdx = Hu3DObjIndexGet(hmf, objName);
    s16 i;
    s16 j;
    s16 cnt;

    if ((s32)hmf->unk80 != -1) {
        for (i = 0; i < hmf->unk16; i++) {
            cnt = hmf->unk80[i].unk00;
            for (j = 0; j < cnt; j++) {
                if (hmf->unk80[i].unk50[j] == objIdx) {
                    break;
                }
            }
            if (j != cnt) {
                break;
            }
        }
        if (i == hmf->unk16) {
            return (void *)-1;
        }
        return &hmf->unk80[i];
    }
    for (i = 0; i < hmf->unk64; i++) {
        if (hmf->unk68[i].unk00 == objIdx) {
            break;
        }
    }
    if (i == hmf->unk64) {
        return (void *)-1;
    }
    return &hmf->unk68[i];
}

// Break a whole model into its face groups.
// shrink 0 to 1 shrinks each group, spread scales its center away from the origin.
void Hu3DModelExplodeSet(s16 modelId, f32 shrink, f32 spread, s32 type) {
    HmfData *hmf = HmfModelData[modelId].hmf;

    if (hmf != NULL) {
        switch (type & 0xF) {
            case 0:
                Hu3DExplodeSimple(hmf, shrink, spread, 0, hmf->unk1A);
                break;
            case 1:
                Hu3DExplodeScatter(hmf, shrink, spread, 0, hmf->unk1A);
                break;
            case 2:
                Hu3DExplodeSpin(hmf, shrink, spread, 0, hmf->unk1A);
                break;
        }
    }
}

// The same face-group effect on one named object. Flag 0x80 resets the vertices first.
void Hu3DModelObjExplodeSet(s16 modelId, f32 shrink, f32 spread, s32 objName, s32 flags) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    s16 idx;
    s16 i;
    s16 n;
    u8 mode = flags;

    if (hmf == NULL) {
        return;
    }
    idx = Hu3DObjIndexGet(hmf, objName);
    if (idx == -1) {
        return;
    }
    if (flags & 0x80) {
        src = hmf->unk40;
        dst = &hmf->unk44[Hu3DBufNo]->v;
        n = (u16)hmf->unk18;
        for (i = 0; i < n; i++) {
            *dst++ = *src++;
        }
    }
    switch (mode & 0xF) {
        case 0:
            Hu3DExplodeSimple(hmf, shrink, spread, hmf->unk60[idx].unk2C, hmf->unk60[idx].unk2E);
            break;
        case 1:
            Hu3DExplodeScatter(hmf, shrink, spread, hmf->unk60[idx].unk2C, hmf->unk60[idx].unk2E);
            break;
        case 2:
            Hu3DExplodeSpin(hmf, shrink, spread, hmf->unk60[idx].unk2C, hmf->unk60[idx].unk2E);
            break;
    }
}

typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ s8 unk01;
    /* 0x02 */ s8 unk02;
    /* 0x03 */ s8 unk03;
    /* 0x04 */ s16 unk04[4];
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
} UnkHmfVtxGroup; // size: 0x18

// Face-group effect, type 0: shrink each group and scale its center.
void Hu3DExplodeSimple(HmfData *hmf, f32 shrink, f32 spread, s32 firstGroup, u16 groupNum) {
    UnkHmfVtxGroup *grp = (UnkHmfVtxGroup *)hmf->unkB0 + (u16)firstGroup;
    Vtx_t *src;
    Vtx_t *dst;
    f32 scale = 1.0f - shrink;
    s16 cx;
    s16 cy;
    s16 cz;
    s16 ox;
    s16 oy;
    s16 oz;
    s16 n;
    s16 idx;
    s16 *p;
    s16 i;
    s16 j;

    for (i = 0; i < groupNum; i++) {
        cx = grp->unk0C;
        cy = grp->unk10;
        cz = grp->unk14;
        ox = cx * spread;
        oy = cy * spread;
        oz = cz * spread;
        n = grp->unk00 & 0x7F;
        p = grp->unk04;
        for (j = 0; j < n; j++) {
            idx = *p;
            src = (Vtx_t *)hmf->unk40 + idx;
            dst = &hmf->unk44[Hu3DBufNo][idx].v;
            dst->ob[0] = (src->ob[0] - cx) * scale + ox;
            dst->ob[1] = (src->ob[1] - cy) * scale + oy;
            dst->ob[2] = (src->ob[2] - cz) * scale + oz;
            p++;
        }
        grp++;
    }
}

typedef struct {
    /* 0x00 */ f32 v[8];
} UnkHmfJitterTbl;

extern const UnkHmfJitterTbl Hu3DJitterTbl;

// Face-group effect, type 1: as type 0 with an uneven spread from a fixed table.
void Hu3DExplodeScatter(HmfData *hmf, f32 shrink, f32 spread, s32 firstGroup, u16 groupNum) {
    UnkHmfJitterTbl tbl = Hu3DJitterTbl;
    UnkHmfVtxGroup *grp = (UnkHmfVtxGroup *)hmf->unkB0 + (u16)firstGroup;
    Vtx_t *src;
    Vtx_t *dst;
    f32 scale = 1.0f - shrink;
    s16 cx;
    s16 cy;
    s16 cz;
    s16 ox;
    s16 oy;
    s16 oz;
    s16 n;
    s16 idx;
    s16 *p;
    s16 i;
    s16 j;

    for (i = 0; i < groupNum; i++) {
        cx = grp->unk0C;
        cy = grp->unk10;
        cz = grp->unk14;
        ox = cx * spread + cx * (1.0f - spread) * tbl.v[i & 7];
        oy = cy * spread + cy * (1.0f - spread) * tbl.v[i & 7];
        oz = cz * spread + cz * (1.0f - spread) * tbl.v[i & 7];
        n = grp->unk00 & 0x7F;
        p = grp->unk04;
        for (j = 0; j < n; j++) {
            idx = *p;
            src = (Vtx_t *)hmf->unk40 + idx;
            dst = &hmf->unk44[Hu3DBufNo][idx].v;
            dst->ob[0] = (src->ob[0] - cx) * scale + ox;
            dst->ob[1] = (src->ob[1] - cy) * scale + oy;
            dst->ob[2] = (src->ob[2] - cz) * scale + oz;
            p++;
        }
        grp++;
    }
}

extern f32 D_800A0A7C_main;

// Face-group effect, type 2: as type 1, and each group also spins about the axis
// closest to its normal. The angle is D_800A0A7C_main.
void Hu3DExplodeSpin(HmfData *hmf, f32 shrink, f32 spread, s32 firstGroup, u16 groupNum) {
    f32 sn[4];
    f32 cs[4];
    UnkHmfJitterTbl tbl;
    UnkHmfVtxGroup *grp;
    Vtx_t *src;
    Vtx_t *dst;
    f32 scale;
    f32 s;
    f32 c;
    f32 dx;
    f32 dy;
    f32 dz;
    s16 cx;
    s16 cy;
    s16 cz;
    s16 ox;
    s16 oy;
    s16 oz;
    s16 ax;
    s16 ay;
    s16 az;
    s16 n;
    s16 idx;
    s16 *p;
    s16 i;
    s16 j;

    tbl = Hu3DJitterTbl;
    grp = (UnkHmfVtxGroup *)hmf->unkB0 + (u16)firstGroup;
    scale = 1.0f - shrink;
    sn[0] = sindf(D_800A0A7C_main);
    cs[0] = cosdf(D_800A0A7C_main);
    sn[1] = sindf(-D_800A0A7C_main / 2.0f);
    cs[1] = cosdf(-D_800A0A7C_main / 2.0f);
    sn[2] = sindf(D_800A0A7C_main / 2.0f);
    cs[2] = cosdf(D_800A0A7C_main / 2.0f);
    sn[3] = sindf(-D_800A0A7C_main);
    cs[3] = cosdf(-D_800A0A7C_main);
    for (i = 0; i < groupNum; i++) {
        s = sn[i & 3];
        c = cs[i & 3];
        cx = grp->unk0C;
        cy = grp->unk10;
        cz = grp->unk14;
        ox = cx * spread + cx * (1.0f - spread) * tbl.v[i & 7];
        oy = cy * spread + cy * (1.0f - spread) * tbl.v[i & 7];
        oz = cz * spread + cz * (1.0f - spread) * tbl.v[i & 7];
        n = grp->unk00 & 0x7F;
        p = grp->unk04;
        ax = grp->unk01;
        if (ax < 0) {
            ax = -ax;
        }
        ay = grp->unk02;
        if (ay < 0) {
            ay = -ay;
        }
        az = grp->unk03;
        if (az < 0) {
            az = -az;
        }
        if (ax > ay && ax > az) {
            for (j = 0; j < n; j++) {
                idx = *p;
                src = (Vtx_t *)hmf->unk40 + idx;
                dst = &hmf->unk44[Hu3DBufNo][idx].v;
                dx = src->ob[0] - cx;
                dy = src->ob[1] - cy;
                dz = src->ob[2] - cz;
                dst->ob[0] = (dx * c + dy * s) * scale + ox;
                dst->ob[1] = (-dx * s + dy * c) * scale + oy;
                dst->ob[2] = dz * scale + oz;
                p++;
            }
        } else if (ay > az) {
            for (j = 0; j < n; j++) {
                idx = *p;
                src = (Vtx_t *)hmf->unk40 + idx;
                dst = &hmf->unk44[Hu3DBufNo][idx].v;
                dx = src->ob[0] - cx;
                dy = src->ob[1] - cy;
                dz = src->ob[2] - cz;
                dst->ob[0] = dx * scale + ox;
                dst->ob[1] = (dy * c + dz * s) * scale + oy;
                dst->ob[2] = (-dy * s + dz * c) * scale + oz;
                p++;
            }
        } else {
            for (j = 0; j < n; j++) {
                idx = *p;
                src = (Vtx_t *)hmf->unk40 + idx;
                dst = &hmf->unk44[Hu3DBufNo][idx].v;
                dx = src->ob[0] - cx;
                dy = src->ob[1] - cy;
                dz = src->ob[2] - cz;
                dst->ob[0] = (dx * c - dz * s) * scale + ox;
                dst->ob[1] = dy * scale + oy;
                dst->ob[2] = (dx * s + dz * c) * scale + oz;
                p++;
            }
        }
        grp++;
    }
}

extern HmfData_Unk84_Entry2 *HuTexTbl;
u16 HmfStringHash(char *name);

// Make every use of one texture in the model point at another, both found by name.
void Hu3DModelTexReplace(s16 modelId, char *oldName, char *newName) {
    HmfData_Unk84_Entry2 *found = NULL;
    HmfData *hmf = HmfModelData[modelId].hmf;
    u16 hash;
    s16 i;

    hash = HmfStringHash(newName);
    for (i = 0; i < 128; i++) {
        if (HuTexTbl[i].unk_22 != 0 && HuTexTbl[i].unk_22 == hash && strcmp(HuTexTbl[i].unk_00, newName) == 0) {
            found = &HuTexTbl[i];
            break;
        }
    }
    hash = HmfStringHash(oldName);
    for (i = 0; i < hmf->unk12; i++) {
        if (hmf->unk84[i].unkC->unk_22 == hash) {
            hmf->unk84[i].unkC = found;
        }
    }
}

// Offset the texture coordinates of all vertices, wrapping at the texture size.
void Hu3DModelTexScrollSet(s16 modelId, f32 du, f32 dv, s32 w, s32 h) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    u16 u;
    u16 v;
    u16 ws;
    u16 hs;
    s16 i;
    s16 n;

    if (hmf == NULL) {
        return;
    }
    src = hmf->unk40;
    dst = &hmf->unk44[Hu3DBufNo]->v;
    n = (u16)hmf->unk18;
    ws = w << 5;
    hs = h << 5;
    u = du * 32.0f;
    v = dv * 32.0f;
    if (du < 0.0f) {
        du = -du;
    }
    if (dv < 0.0f) {
        dv = -dv;
    }
    if (du * 32.0f > ws) {
        u %= ws;
    }
    if (dv * 32.0f > hs) {
        v %= hs;
    }
    for (i = 0; i < n; i++) {
        dst->tc[0] = u + src->tc[0];
        dst->tc[1] = v + src->tc[1];
        src++;
        dst++;
    }
}

// Offset the texture coordinates of one named object.
void Hu3DModelObjTexScrollSet(s16 modelId, f32 du, f32 dv, u16 w, u16 h, s32 objName, u8 reset) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    u16 u;
    u16 v;
    s16 i;
    s16 n;
    s16 objIdx;

    if (hmf == NULL) {
        return;
    }
    if (reset) {
        src = hmf->unk40;
        dst = &hmf->unk44[Hu3DBufNo]->v;
        n = (u16)hmf->unk18;
        for (i = 0; i < n; i++) {
            *dst++ = *src++;
        }
    }
    objIdx = Hu3DObjIndexGet(hmf, objName);
    n = (u16)hmf->unk60[objIdx].unk2A;
    src = (Vtx_t *)hmf->unk40 + hmf->unk60[objIdx].unk28;
    dst = &hmf->unk44[Hu3DBufNo][hmf->unk60[objIdx].unk28].v;
    w <<= 5;
    h <<= 5;
    u = du * 32.0f;
    v = dv * 32.0f;
    if (du < 0.0f) {
        du = -du;
    }
    if (dv < 0.0f) {
        dv = -dv;
    }
    if (du * 32.0f > w) {
        u %= w;
    }
    if (dv * 32.0f > h) {
        v %= h;
    }
    for (i = 0; i < n; i++) {
        dst->tc[0] = u + src->tc[0];
        dst->tc[1] = v + src->tc[1];
        src++;
        dst++;
    }
}

// Set the vertex colors of one named object.
void Hu3DModelObjVtxColorSet(s16 modelId, s32 objName, u8 r, u8 g, u8 b, u8 reset) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    s16 i;
    s16 n;

    if (hmf == NULL) {
        return;
    }
    if (reset) {
        src = hmf->unk40;
        dst = &hmf->unk44[Hu3DBufNo]->v;
        n = (u16)hmf->unk18;
        for (i = 0; i < n; i++) {
            *dst++ = *src++;
        }
    }
    i = Hu3DObjIndexGet(hmf, objName);
    n = (u16)hmf->unk60[i].unk2A;
    src = &hmf->unk44[Hu3DBufNo][hmf->unk60[i].unk28].v;
    for (i = 0; i < n; i++) {
        src->cn[0] = r;
        src->cn[1] = g;
        src->cn[2] = b;
        src++;
    }
}

// Reverse the vertex order of every face.
void Hu3DModelFaceReverse(s16 modelId) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    HmfModelData_Unk64_Unk60_Struct *obj;
    HmfModelData_Unk64_Unk60_Unk54_Struct *entry;
    s16 i, j, k;
    s16 n;
    u16 tmp16;
    f32 tmpf;

    for (i = 0; i < hmf->unk10; i++) {
        obj = &hmf->unk60[i];
        for (j = 0; j < obj->unk22; j++) {
            entry = &obj->unk54[j];
            n = entry->unk00 & 0x7F;
            for (k = 0; k < n / 2; k++) {
                tmp16 = entry->unk04[k];
                entry->unk04[k] = entry->unk04[n - k - 1];
                entry->unk04[n - k - 1] = tmp16;
                tmpf = entry->unk0C[k];
                entry->unk0C[k] = entry->unk0C[n - k - 1];
                entry->unk0C[n - k - 1] = tmpf;
                tmpf = entry->unk1C[k];
                entry->unk1C[k] = entry->unk1C[n - k - 1];
                entry->unk1C[n - k - 1] = tmpf;
            }
        }
    }
}

// Start an overlay motion at time 0 and speed 1.
void Hu3DMotionOverlaySet(s16 modelId, u8 motion, s8 attr) {
    HmfModel *model = &HmfModelData[modelId];

    model->layerMotionNo = motion;
    model->layerMotionStart = model->layerMotionTime = 0.0f;
    model->layerMotionAttr = attr;
    model->layerMotionSpeed = 1.0f;
}

// Turn fog on with a range and color.
void Hu3DFogSet(s32 fogMin, s32 fogMax, s32 r, s32 g, u8 b) {
    Hu3DFogF = 1;
    Hu3DFogMin = fogMin;
    Hu3DFogMax = fogMax;
    Hu3DFogColR = r;
    Hu3DFogColG = g;
    Hu3DFogColB = b;
}

// Turn fog off.
void Hu3DFogClear(void) {
    Hu3DFogF = 0;
}

// Choose the object of another model to attach to. Only used while attribute 0x4000 is set.
void Hu3DModelHookSet(s16 modelId, s16 parentId, const char *objName) {
    HmfData *hmf = HmfModelData[parentId].hmf;
    s16 objIdx = Hu3DObjIndexGet(hmf, objName);

    HmfModelData[modelId].hookHmf = hmf;
    HmfModelData[modelId].hookObjNo = objIdx;
}

// Set the model's extra texture by name (hmf->unk9C).
void Hu3DModelExtraTexSet(s16 modelId, char *texName) {
    HmfData *hmf = HmfModelData[modelId].hmf;

    hmf->unk9C = HuTexSearchByName(hmf, texName);
}

f32 Hu3DMotionTimeNext(HmfModelData_Unk64_Unk8C_Struct *motion, u16 flags, f32 cur, f32 start, f32 speed);

// Advance the motion, blend target and overlay motion times.
void Hu3DMotionNext(HmfModel *model, u16 frames) {
    model->motionTime = Hu3DMotionTimeNext((HmfModelData_Unk64_Unk8C_Struct *)&Hu3DMotionData[model->motionNo], model->motionAttr, model->motionTime, model->motionStart, frames * model->motionSpeed);
    if (model->nextMotionNo != 0xFF) {
        model->nextMotionTime = Hu3DMotionTimeNext((HmfModelData_Unk64_Unk8C_Struct *)&Hu3DMotionData[model->nextMotionNo], model->nextMotionAttr, model->nextMotionTime, model->nextMotionStart, frames * model->nextMotionSpeed);
    }
    if (model->layerMotionNo != 0xFF) {
        model->layerMotionTime = Hu3DMotionTimeNext((HmfModelData_Unk64_Unk8C_Struct *)&Hu3DMotionData[model->layerMotionNo], (u8)model->layerMotionAttr, model->layerMotionTime, model->layerMotionStart, (f32)frames * model->layerMotionSpeed);
    }
}

// Set the model's texture animations to the current motion frame.
void Hu3DModelTexAnimSync(HmfModel *model) {
    HmfData *hmf = model->hmf;
    s16 frame = model->motionTime;
    s16 i;

    for (i = 0; i < hmf->unk2A; i++) {
        HmfAnimFlagSet(hmf->unkC8[i], 1, 1);
        HmfAnimTimeSet(hmf->unkC8[i], frame);
    }
}

// Load motion data, from a motion file or from inside a model file.
// Returns the motion id. Flag 8 frees the data afterward.
s32 Hu3DMotionCreate(void *data, s32 flags) {
    s16 motion;

    if (((u8 *)data)[0] != 'M' || ((u8 *)data)[1] != 'T' || ((u8 *)data)[2] != 'N' || ((u8 *)data)[3] != 'X') {
        Hu3DModelMemTag = 0x2810;
        Hu3DMallocTag = 0x2811;
        Hu3DMotionLoadWork.unk0E = 0x2810;
        Hmfload(&Hu3DMotionLoadWork, data, (s16)flags);
        motion = Hu3DMotionEntry(data, &Hu3DMotionLoadWork);
        HuMemFreeAllWithTag(Hu3DModelMemTag);
        HuMemFreeAllWithTag(Hu3DMallocTag);
    } else {
        motion = Hu3DMotionFileEntry(data);
    }
    if (flags & 8) {
        gFreeFunc(data);
    }
    return motion;
}

// Switch to a motion at once, from time 0.
void Hu3DMotionSet(s16 modelId, s16 motion) {
    HmfModel *model;

    model = &HmfModelData[modelId];
    model->motionNo = motion;
    model->motionAttr = 0;
    model->motionStart =
        model->motionTime = 0.0f;
    model->motionSpeed = 1.0f;
    model->nextMotionNo = 0xFF;
}

// Length of a motion.
f32 Hu3DMotionMaxTimeGet(s16 motion) {
    return Hu3DMotionData[motion].unk02;
}

// Set the color that the screen is cleared to.
void Hu3DBGColorSet(s32 r, s32 g, s32 b) {
    Hu3DBGColorR = (u8)r;
    Hu3DBGColorG = (u8)g;
    Hu3DBGColorB = (u8)b;
}

// Change motion attributes. flags: 1 main motion, plus 2 for the blend target
// and 4 for the overlay motion.
void Hu3DMotionAttrSetMulti(s16 modelId, s16 flags, s32 clearBits, s16 setBits) {
    HmfModel *model = &HmfModelData[modelId];

    if ((flags & 1) && model->motionNo != 0xFF) {
        model->motionAttr = (model->motionAttr & ~clearBits) | setBits;
        if ((flags & 2) && model->nextMotionNo != 0xFF) {
            model->nextMotionAttr = (model->nextMotionAttr & ~clearBits) | setBits;
        }
        if ((flags & 4) && model->layerMotionNo != 0xFF) {
            model->layerMotionAttr = setBits | (model->layerMotionAttr & ~clearBits);
        }
    }
}

// Pair two models for level of detail. The second is hidden and supplies the near geometry.
void Hu3DModelLodSet(s16 modelId, s16 nearId, f32 distance) {
    HmfModel *model = &HmfModelData[modelId];

    model->lodModelNo = nearId;
    model->lodHmf = model->hmf;
    model->lodDistance = distance;
    model = &HmfModelData[nearId];
    model->lodModelNo = modelId;
    model->lodHmf = NULL;
    model->lodDistance = 0;
    model->attr |= 4;
}

// Pick the geometry by distance from the camera: the model's own when far,
// the paired one when near.
void Hu3DModelLodUpdate(s16 modelId) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *hmf;
    s16 i;
    f32 dx, dy, dz;

    dx = Hu3DCameraCur->pos.x - model->pos.x;
    dy = Hu3DCameraCur->pos.y - model->pos.y;
    dz = Hu3DCameraCur->pos.z - model->pos.z;
    if (model->lodDistance < HuSqrtf(dx * dx + dy * dy + dz * dz)) {
        hmf = model->lodHmf;
    } else {
        hmf = HmfModelData[model->lodModelNo].hmf;
    }
    if (hmf != model->hmf) {
        model->hmf = hmf;
        for (i = 0; i < 128; i++) {
            if (HmfModelData[i].hmf == NULL && !(HmfModelData[i].attr & 4)) {
                if (HmfModelData[i].attr & 0x4000) {
                    if (model->hmf == HmfModelData[i].hookHmf || HmfModelData[model->lodModelNo].hmf == HmfModelData[i].hookHmf) {
                        HmfModelData[i].hookHmf = hmf;
                    }
                }
            }
        }
    }
    HmfModelData[model->lodModelNo].attr |= 4;
}

// True while the model is using the near geometry.
s32 Hu3DModelLodNearCheck(s16 modelId) {
    HmfModel *model;

    model = &HmfModelData[modelId];
    return (s32)model->hmf == (s32)HmfModelData[model->lodModelNo].hmf;
}

// Choose which clip ratio setting is used.
void Hu3DClipRatioSet(s8 index) {
    Hu3DClipRatioIdx = index;
}

// Set the model's primitive color.
void Hu3DModelPrimColorSet(s16 modelId, u8 r, u8 g, u8 b, u8 a) {
    HmfData *hmf;

    hmf = HmfModelData[modelId].hmf;
    hmf->unk02[0] = r;
    hmf->unk02[1] = g;
    hmf->unk02[2] = b;
    hmf->unk02[3] = (s8)a;
}

// Set the model's environment color.
void Hu3DModelEnvColorSet(s16 modelId, u8 r, u8 g, u8 b, u8 a) {
    HmfData *hmf;

    hmf = HmfModelData[modelId].hmf;
    hmf->unk02[4] = r;
    hmf->unk02[5] = g;
    hmf->unk02[6] = b;
    hmf->unk02[7] = (s8)a;
}

// Set the primitive color, and the environment color to half of it.
void Hu3DModelColorSet(s16 modelId, u8 r, u8 g, u8 b, u8 a) {
    Hu3DModelPrimColorSet(modelId, r, g, b, a);
    Hu3DModelEnvColorSet(modelId, (u8)(r * 0.5f), (u8)(g * 0.5f), (u8)(b * 0.5f), (u8)(a * 0.5f));
}

// Set one of the two extra draw callbacks run for each camera.
void Hu3DLayerHookSet(s16 slot, void *hook) {
    Hu3DLayerHookTbl[slot] = (s32)hook;
}

// Copy another model's motion and vertex animation.
void Hu3DMotionCopyAll(s16 modelId, s16 srcId) {
    Hu3DMotionCopy(modelId, srcId);
    HmfModelData[modelId].vtxAnmNo = HmfModelData[srcId].vtxAnmNo;
}

// Set the opacity of every object in the model.
void Hu3DModelTPLvlSet(s16 modelId, u8 alpha) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    s16 i;

    for (i = 0; i < hmf->unk10; i++) {
        hmf->unk60[i].unk20 = alpha;
    }
}

// Prepare all objects and materials so their colors can be changed.
void Hu3DModelColorChangeInit(s16 modelId) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    s16 i;

    Hu3DModelObjAllAttrChange(modelId, 0x110000, 0x110000);
    for (i = 0; i < hmf->unk1E; i++) {
        hmf->unk88[i].unk0A = 0xFF;
        hmf->unk88[i].unk09 |= 5;
    }
    Hu3DModelRemakeStatic(modelId);
}

// Give a model its own light, if it has none.
void Hu3DModelLightCreate(s16 modelId, u8 type) {
    HmfModel *model;
    HmfModel *light;

    model = &HmfModelData[modelId];
    if (model->light == NULL) {
        light = HuMemAllocTag(0x38, Hu3DMallocTag);
        model->light = light;
        light->motionAttr = type;
        light->motionNo = 0x40;
        light->cameraMask = 0x40;
        light->layer = (s8)0x40U;
        light->layerMotionNo = 0x64;
        light->nextMotionAttr = 0x64;
        light->nextMotionNo = 0x64;
    }
}

// Set the color of a model's light.
void Hu3DModelLightColorSet(s16 modelId, s8 r, s8 g, s8 b) {
    HmfModel *light;

    light = HmfModelData[modelId].light;
    if (light != NULL) {
        light->layer = r;
        light->cameraMask = g;
        light->motionNo = b;
    }
}

// Set the direction of a model's light.
void Hu3DModelLightDirSet(s16 modelId, f32 x, f32 y, f32 z) {
    HmfModel *light;
    f32 length;

    if (HmfModelData[modelId].light != NULL) {
        light = HmfModelData[modelId].light;
        length = HuSqrtf(x * x + y * y + z * z);
        if (length != 0.0f) {
            light->nextMotionNo = (s32)(x / length * 120.0f);
            light->nextMotionAttr = (s32)(y / length * 120.0f);
            light->layerMotionNo = (s32)(z / length * 120.0f);
        } else {
            light->nextMotionNo = 0;
            light->nextMotionAttr = 120;
            light->layerMotionNo = 0;
        }
    }
}

// Set bit 0x80 on every face of the model.
void Hu3DModelFaceFlagSet(s16 modelId) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    HmfModelData_Unk64_Unk60_Struct *obj;
    s16 i;
    s16 j;

    for (i = 0; i < hmf->unk10; i++) {
        obj = &hmf->unk60[i];
        for (j = 0; j < obj->unk22; j++) {
            obj->unk54[j].unk00 |= 0x80;
        }
    }
}

// Stop using a motion.
void Hu3DMotionClear(s16 modelId) {
    HmfModelData[modelId].motionNo = 0xFF;
}

const UnkHmfJitterTbl Hu3DJitterTbl = { { 0.0f, -0.1f, 0.5f, 0.8f, -0.2f, 0.1f, 0.3f, -0.3f } };
