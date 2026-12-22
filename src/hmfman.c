#include "common.h"
#include "game/hmfman.h"
#include "game/camera.h"
#include "game/hmflight.h"
#include "macros.h"
#include "mallocblock.h"
#include "include_asm.h"

// Hmf model manager: the 3D models that boards and minigames place in the world.
// A slot in HmfModelData (HmfModel) holds transform and motion state. Its hmf field points to
// the loaded geometry (HmfData), which several slots can share.
//
// HmfModel fields used here:
//   unk00  bit 0: drawn by a hook or display list. Bits 1-2: draw layer. For each camera, layer 0 is
//          drawn before the models, 2 along with them and 1 after them. Layer 3 is drawn once, last.
//   unk01  camera mask. unk18 attribute bits (4 hidden, 0x8000 animates while paused,
//          0x4000 hooked to another model's object, 0x40000 ignores the camera view).
//   unk02  motion, unk40 its time, unk44 its speed, unk48 its start, unk03 its attributes.
//   unk04  motion being blended to, unk4C/50/54/05 as above. unk0C/0E blend length and timer.
//   unk06  second (overlay) motion, unk58/5C/60/07 as above.
//   unk09  the other slot of a level-of-detail pair, unk14 the switch distance.
//   unk70  draw hook. unkB4 the model's own light.

s32 func_80023264_main(HmfData *);
extern s32 D_800A0530_main;
extern s32 D_800C9940_main;

// graphics.c
u8 func_8000EF64_main(void *arg0, u16 arg1, s32 arg2, void *arg3, s32 arg4);

// hmfload.c
void func_8000F978_main(HmfData *);

// 20A20.c
void func_80021AF4_main(void);

// 22EB0.c
void func_800222B0_main(void *arg0, void *arg1, u16 arg2, u16 arg3, u16 arg4, u8 arg5);
void func_800224BC_main(void);
void func_80022660_main(HmfData *);
s16 func_8002C834_main(HmfData *, s32);
void func_8002D260_main(void);
s32 func_8002D3AC_main(void *);
void func_8002D514_main(void);
void func_80030030_main(f32);

// 30C40.c
void func_80030198_main(void);
s32 func_800300A4_main(void *, void *);

// 32160.c
void func_80033450_main(void);
void func_80033510_main(void);

// 8AC70.c
void func_8008A070_main(void *);

// unknown
void func_8000D3AC_main(void);

extern Gfx *gMainGfxPos;

void Hmfload(HmfData *, void *, s32);
void *func_80010AC8_main(void *);
void func_8001EF60_main(void);
s32 func_8001FF04_main(s32);
s32 func_8002D2D8_main(void *, HmfData *);

extern u8 D_800A0540_main;
extern u8 D_800A0541_main;
extern u8 D_800A0542_main;
extern Gfx D_800A09B0_main[];
extern Gfx D_800A0A08_main[];
extern Gfx D_800A0A38_main[];
extern s16 D_800A0A78_main;
extern s16 D_800C9932_main;
extern s32 D_800C9940_main;
extern u16 D_800CBB72_main[];
extern s8 D_800CC0A8_main;
extern s32 D_800CC3D8_main[];
extern u16 D_800CD2F6_main;
extern s16 D_800CDD6A_main;
extern u8 D_800CE19A_main;
extern s8 D_800CE1C6_main;
extern u8 D_800CD280_main;
extern s32 D_800D0444_main;
extern u16 D_800D05A0_main[][128];
extern HuCamera *D_800D10F4_main;
extern s32 D_800D1F70_main;
extern s32 D_800D1FE8_main;
extern u8 D_800D2008_main;
extern s8 HmfPauseF;
extern u16 D_800D20EE_main;
extern u16 D_800D5204_main;
extern HmfData D_800CB8C0_main;
extern s16 D_800D6B64_main;
extern s16 D_800CC0B6_main;
extern u8 D_800D0599_main;
extern u8 D_800D41C4_main;
extern u8 D_800CDA84_main;
void *func_80031A44_main(HmfData *, char *);
void func_8001CF1C_main(HmfData *arg0, HmfData *arg1, f32 arg2, s16 arg3, s16 arg4, s32 arg5);
void func_8001D874_main(HmfData *hmf, f32 arg1, f32 arg2, s32 arg3, u16 arg4);
void func_8001DACC_main(HmfData *hmf, f32 arg1, f32 arg2, s32 arg3, u16 arg4);
void func_8001DDB8_main(HmfData *hmf, f32 arg1, f32 arg2, s32 arg3, u16 arg4);
void func_80032FC0_main(s16, u8, u8);
void func_80034048_main(s16, s16);

const char D_800A6BB8_main[] = "%x\n";
const char D_800A6BBC_main[] = "Model Entry Over!\n";

// Start the model manager: graphics setup, then an empty model table.
void func_8001A070_main(void *arg0, void *arg1, u16 arg2, u16 arg3, u16 arg4, u8 arg5) {
    s16 modelId;

    func_800222B0_main(arg0, arg1, arg2, arg3, arg4, arg5);
    func_8002D260_main();
    HmfModelData = HuMemAlloc(HU3D_MODEL_MAX * sizeof(HmfModel));
    for (modelId = 0; modelId < HU3D_MODEL_MAX; modelId++) {
        HmfModelData[modelId].hmf = NULL;
    }
    func_800224BC_main();
    D_800D20AC_main = 0;
    D_800D1F70_main = 0;
    D_800D20EE_main = 1;
    HmfPauseF = 0;
    D_800CD280_main = 1;
    D_800CC3D8_main[0] = D_800CC3D8_main[1] = 0;
    func_8000D3AC_main();
    D_800D1FE8_main = 0;
}

// Load model data into a free slot. Returns the model id, or -1 if the table is full.
// Data starting "MT" is motion data rather than geometry.
s16 Hu3DModelCreate(u8 *data, u32 arg1) {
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
        osSyncPrintf(D_800A6BBC_main);
        return -1;
    }
    D_800D5204_main = 10000 + modelId * 2;
    D_800CDD6A_main = 10001 + modelId * 2;
    modelP = &HmfModelData[modelId];
    modelP->unk08 = 0xFF;
    hmf = modelP->hmf = HuMemAlloc(sizeof(HmfData));
    hmf->unk0E = D_800D5204_main;
    if (data[0] == 'M' && data[1] == 'T') {
        hmf->unk14 = 0;
        hmf->unk84 = 0;
        hmf->unk38 = 0;
        hmf->unkC8 = 0;
        hmf->unk98 = NULL;
        if (data[2] == 'N' && data[3] == 'X') {
            modelP->unk02 = func_8002D3AC_main(data);
            arg1 &= ~(0x10 | 0x1);
        } else {
            motData = data + 8;
            if (data[8] == 'M') {
                if (data[9] == 'T' && data[10] == 'N' && data[11] == 'X') {
                    modelP->unk02 = func_8002D3AC_main(motData);
                    arg1 &= ~0x11;
                    motData = func_80010AC8_main(data + 12);
                } else {
                    modelP->unk02 = 0xFF;
                }
            } else {
                modelP->unk02 = 0xFF;
            }
            modelP->unk08 = func_800300A4_main(data, motData);
        }
    } else {
        Hmfload(hmf, data, arg1);
        if (hmf->unk38 != 0) {
            HuMemSetTag(hmf->unk50, D_800CDD6A_main);
            modelP->unk10 = func_8001FF04_main(modelId);
        } else {
            modelP->unk10 = -1;
        }
        hmf->unk00 = (arg1 >> 10) & 7;
        modelP->unk18 = arg1;
        modelP->unk02 = func_8002D2D8_main(data, hmf);
        if (modelP->unk02 != 0xFF) {
            if (hmf->unk14 == 0) {
                func_8000F978_main(hmf);
            } else {
                goto skip;
            }
        }
    }
    if (hmf->unk14 == 0) {
        arg1 |= 4;
    }
skip:
    modelP->unk18 = arg1;
    if (arg1 & 8) {
        gFreeFunc(data);
    }
    if (arg1 & 1) {
        D_800C9940_main = modelP->unk18;
        func_80022660_main(hmf);
    }
    hmf->unk0B = 1;
    if (arg1 & 0x10) {
        for (objIdx = 0; objIdx < hmf->unk10; objIdx++) {
            if (hmf->unk60[objIdx].unk50 & 0x06000000) {
                break;
            }
        }
        if (objIdx == hmf->unk10) {
            HuMemFreeAllWithTag(D_800D5204_main);
        }
    }
    modelP->unk40 =
        modelP->unk03 =
            modelP->unk48 =
                modelP->unk4C =
                    modelP->unk05 =
                        modelP->unk54 =
                            modelP->unk58 =
                                modelP->unk07 =
                                    modelP->unk60 = 0;
    modelP->unk5C = 1.0f;
    modelP->unk50 = 1.0f;
    modelP->unk44 = 1.0f;
    modelP->unk06 = -1;
    modelP->unk04 = -1;
    modelP->unk09 = -1;
    modelP->pos.x = modelP->pos.y = modelP->pos.z = 0.0f;
    modelP->rot.x = modelP->rot.y = modelP->rot.z = 0.0f;
    modelP->scale.x = modelP->scale.y = modelP->scale.z = 1.0f;
    modelP->unk01 = -1;
    modelP->unk00 = 0;
    modelP->unkB4 = 0;
    func_8008A070_main(modelP->mtx);
    D_800D1FE8_main++;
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
        osSyncPrintf(D_800A6BBC_main);
        return -1;
    }
    modelP = &HmfModelData[modelId];
    modelP->hmf = HmfModelData[linkMdlId].hmf;
    modelP->unk18 = HmfModelData[linkMdlId].unk18;
    modelP->unk00 = HmfModelData[linkMdlId].unk00;
    modelP->unk10 = HmfModelData[linkMdlId].unk10;
    modelP->unk02 = HmfModelData[linkMdlId].unk02;
    modelP->hmf->unk0B++;
    modelP->unk40 =
        modelP->unk03 =
            modelP->unk48 =
                modelP->unk4C =
                    modelP->unk05 =
                        modelP->unk54 =
                            modelP->unk58 =
                                modelP->unk07 =
                                    modelP->unk60 = 0;
    modelP->unk5C = 1.0f;
    modelP->unk50 = 1.0f;
    modelP->unk44 = 1.0f;
    modelP->unk06 = -1;
    modelP->unk04 = -1;
    modelP->unk09 = -1;
    modelP->unk08 = -1;
    modelP->unkB4 = 0;
    modelP->pos.x = modelP->pos.y = modelP->pos.z = 0.0f;
    modelP->rot.x = modelP->rot.y = modelP->rot.z = 0.0f;
    modelP->scale.x = modelP->scale.y = modelP->scale.z = 1.0f;
    modelP->unk01 = -1;
    func_8008A070_main(modelP->mtx);
    D_800D1FE8_main++;
    return modelId;
}

void func_80017D24_main(f32 mf[4][4], f32 x, f32 y, f32 z);
void func_80088910_main(f32 mf[4][4], f32 x, f32 y, f32 z);

// Make a model around a display list, or with no geometry for a draw hook.
// mode bits 1-2 pick the draw layer. Layer 2 builds one object so it can be transformed.
s32 func_8001A894_main(s32 modelAttr, void *dl, s32 mode) {
    HmfModel *modelP;
    HmfData *hmf;
    s16 modelId;

    for (modelId = 0; modelId < HU3D_MODEL_MAX; modelId++) {
        if (HmfModelData[modelId].hmf == NULL) {
            break;
        }
    }
    if (modelId == HU3D_MODEL_MAX) {
        osSyncPrintf(D_800A6BBC_main);
        return -1;
    }
    D_800D5204_main = 10000 + modelId * 2;
    D_800CDD6A_main = 10001 + modelId * 2;
    modelP = &HmfModelData[modelId];
    hmf = modelP->hmf = HuMemAllocTag(sizeof(HmfData), D_800CDD6A_main);
    hmf->unk0E = D_800D5204_main;
    hmf->unk3C = dl;
    hmf->unk0B = 1;
    hmf->unk00 = ((u32)modelAttr >> 10) & 7;
    modelP->unk70 = 0;
    modelP->hmf->unk98 = NULL;
    modelP->unk08 = 0xFF;
    modelP->unk18 = modelAttr | 1;
    modelP->unk40 =
        modelP->unk03 =
            modelP->unk48 =
                modelP->unk4C =
                    modelP->unk05 =
                        modelP->unk54 = 0;
    modelP->unk50 = 1.0f;
    modelP->unk44 = 1.0f;
    modelP->unk04 = -1;
    modelP->unk02 = -1;
    modelP->unk09 = -1;
    modelP->unkB4 = 0;
    modelP->pos.x = modelP->pos.y = modelP->pos.z = 0.0f;
    modelP->rot.x = modelP->rot.y = modelP->rot.z = 0.0f;
    modelP->scale.x = modelP->scale.y = modelP->scale.z = 1.0f;
    switch (mode & 6) {
        case 4:
            func_8008A070_main(modelP->mtx);
            hmf->unk3C = HuMemAllocTag(4, D_800CDD6A_main);
            hmf->unk3C->unk00[0] = dl;
            hmf->unk60 = HuMemAllocTag(0x68, D_800CDD6A_main);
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
            hmf->unkD4 = func_80017D24_main;
            hmf->unkD8 = func_80088910_main;
            hmf->unk60->unk42 = hmf->unk60->unk44 = hmf->unk60->unk46 = -0x8000;
            hmf->unk60->unk48 = hmf->unk60->unk4A = hmf->unk60->unk4C = -0x8000;
        case 0:
        case 2:
            modelP->unk01 = -1;
            break;
        case 6:
            modelP->unk01 = 0;
            break;
    }
    modelP->unk00 = mode | 1;
    D_800D1FE8_main++;
    return modelId;
}

// Link a model and set its type and layer bits.
s16 func_8001ABD4_main(s16 linkMdlId, s8 typeBits) {
    s16 modelId = Hu3DModelLink(linkMdlId);

    if (modelId < 0) {
        return -1;
    }
    HmfModelData[modelId].unk00 = typeBits;
    return modelId;
}

// Change the draw layer. Layer 3 (bits 6) is drawn once after all cameras, so its camera mask is 0.
void func_8001AC34_main(s16 modelId, u8 layerBits) {
    HmfModel *model = &HmfModelData[modelId];

    u8 flags = (model->unk00 & 0xF9) | 1;

    model->unk00 = layerBits | flags;
    if (layerBits == 6) {
        model->unk01 = 0;
    } else {
        model->unk01 = 0xFF;
    }
}

// Make a model that calls hook to add its own drawing commands.
s16 func_8001AC8C_main(s32 attr, void (*hook)(Gfx **, s32, s32), u8 mode) {
    s16 modelId = func_8001A894_main(attr, NULL, mode);
    HmfModel *model = &HmfModelData[modelId];

    model->unk70 = hook;
    return modelId;
}

void func_80021B20_main(s16 arg0);
void func_80030178_main(s32 arg0);
void func_8003186C_main(HmfData *hmf);

// Delete a model. Shared data is freed only when its last user goes.
void func_8001ACDC_main(s16 modelId) {
    HmfData *hmf;
    s16 i;

    if (HmfModelData[modelId].hmf == NULL) {
        return;
    }
    D_800D1FE8_main--;
    if (HmfModelData[modelId].unk09 != 0xFF && HmfModelData[modelId].unk14 != 0.0f) {
        hmf = HmfModelData[modelId].unk6C;
    } else {
        hmf = HmfModelData[modelId].hmf;
    }
    HmfModelData[modelId].hmf = NULL;
    if (HmfModelData[modelId].unk00 & 1) {
        if (--hmf->unk0B == 0) {
            func_80019C68_main(hmf->unk0E);
            func_80019C68_main(hmf->unk0E + 1);
        }
        return;
    }
    if ((u8)HmfModelData[modelId].unk00 != 0) {
        return;
    }
    if (--hmf->unk0B != 0) {
        return;
    }
    if (hmf->unkBC != NULL) {
        for (i = 0; i < 6; i++) {
            if (gCameraList[i].unk4 == modelId) {
                gCameraList[i].unk4 = -1;
                break;
            }
        }
    }
    func_80019C68_main(hmf->unk0E);
    func_80019C68_main(hmf->unk0E + 1);
    func_8003186C_main(hmf);
    if (hmf->unk38 != 0) {
        func_80021B20_main(HmfModelData[modelId].unk10);
    }
    if (HmfModelData[modelId].unk08 != 0xFF) {
        func_80030178_main(HmfModelData[modelId].unk08);
    }
    if (hmf->unkC8 != NULL) {
        for (i = 0; i < hmf->unk2A; i++) {
            func_80033354_main(hmf->unkC8[i]);
        }
    }
    func_80019C00_main(hmf);
    if (HmfModelData[modelId].unk02 != 0xFF) {
        func_8002D4B8_main(HmfModelData[modelId].unk02);
    }
}

// Delete every model and reset the systems that go with them.
void func_8001AFE4_main(void) {
    s16 i;

    for (i = 0; i < HU3D_MODEL_MAX; i++) {
        if (HmfModelData[i].hmf != NULL) {
            func_8001ACDC_main(i);
        }
    }
    func_80033510_main();
    func_80033450_main();
    func_80030198_main();
    func_80021AF4_main();
    func_8002D514_main();
    func_8001EF60_main();
    D_800CC3D8_main[0] = D_800CC3D8_main[1] = 0;
    func_80030030_main(1.0f);
    func_80019968_main(1);
    func_8000D3AC_main();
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

extern HmfSortNode *D_800D2070_main[];
extern HmfSortEntry *D_800CC0BC_main;
extern s32 D_800A08B0_main;
extern Gfx D_800A09C8_main[];
extern s32 D_800D1FF8_main;
extern s16 D_800D418E_main;
extern u8 D_800CD6A6_main;
Gfx *func_8001BD24_main(Gfx *arg0, s16 arg1, u16 arg2);
void func_80012E54_main(s16);
void func_800225D4_main(void);
void func_8001F4BC_main(s16);
void func_800139AC_main(s16, s16);
void func_80017CD0_main(f32 mf[4][4], f32 x, f32 y, f32 z);
void func_80018044_main(f32 *, f32 mf[4][4], Mtx *);
void func_8002367C_main(Mtx *, f32 *);
void func_80019668_main(HmfModel *);
void func_80089980_main(Mtx *, Mtx *);
void func_80023404_main(HmfData *, Mtx *, f32 mf[4][4]);
void func_800303C8_main(HmfModel *, f32);
void func_8002F60C_main(HmfData *);
void func_8001F154_main(HmfModel *);
void func_8001F038_main(HmfModel *, u16);
void func_80033128_main(u16);
void WipeExecAlways(Gfx **);
Gfx *pfDrawFonts(Gfx *);
Gfx *func_800250D4_main(s16 camera, Gfx *setup, Gfx *init);

// Draw one frame: for each camera, place and animate every visible model and build
// its display list. Then advance motion times and add the wipe and debug text.
void func_8001B0B4_main(void **arg0, u16 frames) {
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
        D_800CBB72_main[0] = D_800CBB72_main[1] = D_800CBB72_main[2] = D_800CBB72_main[3] = 0;
        for (i = 0; i < 128; i++) {
            model = &HmfModelData[i];
            if (model->hmf != NULL && !(model->unk18 & 4) && (u8)model->unk00 != 0) {
                type = ((u8)model->unk00 & 6) >> 1;
                D_800D05A0_main[type][D_800CBB72_main[type]] = i;
                D_800CBB72_main[type]++;
            }
        }
        extraDl = D_800D1FF8_main;
        D_800CD6A6_main = D_800CE19A_main = 0;
        for (; D_800CD6A6_main < D_800C9932_main; D_800CD6A6_main++) {
            if (extraDl == 0) {
                gfx = func_8001BD24_main(gfx, 1, mask);
                gDPFullSync(gMainGfxPos++);
                gSPEndDisplayList(gMainGfxPos++);
                func_8000EF64_main(gfx, D_800CE19A_main, 0, NULL, 0);
            }
            func_800225D4_main();
            D_800D10F4_main = &gCameraList[D_800CD6A6_main];
            D_800D0444_main = (s32)&D_800D10F4_main->mtxs[D_800D418E_main];
            gfx = gMainGfxPos;
            if (D_800D10F4_main->unk4 != -1) {
                func_80012E54_main(D_800CD6A6_main);
            }
            func_80012640_main(D_800CD6A6_main, &gMainGfxPos);
            func_800127C4_main(D_800CD6A6_main, &gMainGfxPos);
            mask = 1 << D_800CD6A6_main;
            gSPDisplayList(gMainGfxPos++, D_800A09C8_main);
            gSPEndDisplayList(gMainGfxPos++);
            gfx2 = gMainGfxPos;
            if (extraDl != 0) {
                gSPDisplayList(gMainGfxPos++, extraDl);
            }
            func_800127C4_main(D_800CD6A6_main, &gMainGfxPos);
            if (D_800D10F4_main->unkA8 != NULL) {
                D_800D10F4_main->unkA8(D_800CD6A6_main);
            }
            if (D_800CC3D8_main[0] != 0) {
                ((void (*)(Gfx **, s32, s16))D_800CC3D8_main[0])(&gMainGfxPos, D_800D0444_main, D_800CD6A6_main);
            }
            if (D_800CC3D8_main[1] != 0) {
                ((void (*)(Gfx **, s32, s16))D_800CC3D8_main[1])(&gMainGfxPos, D_800D0444_main, D_800CD6A6_main);
            }
            gfx2 = func_8001BD24_main(gfx2, 0, mask);
            gSPEndDisplayList(gMainGfxPos++);
            perfId = func_8004D6AC_main(200, 255, 0);
            count = D_800D1FE8_main;
            for (i = 0; count != 0; i++) {
                model = &HmfModelData[i];
                if (model->hmf == NULL) {
                    continue;
                }
                count--;
                if (model->unk18 & 0x800000) {
                    func_8001C448_main(i);
                }
                hmf = model->hmf;
                if (D_800CD6A6_main == 0) {
                    hmf->unk0C = 0;
                }
                if ((model->unk18 & 4) || !(model->unk01 & mask)) {
                    continue;
                }
                if ((u8)model->unk00 != 0 && ((u8)model->unk00 & 6) != 4) {
                    continue;
                }
                if (hmf->unk38 != 0 && D_800D10F4_main->unkA0 != NULL) {
                    D_800D10F4_main->unkA0(D_800D10F4_main->unkA4, model);
                    continue;
                }
                if (model->unk09 != 0xFF) {
                    func_8001F4BC_main(i);
                }
                if (model->unk18 & 0x1000000) {
                    bc = model->unkBC;
                    if ((HmfPauseF == 0 || (model->unk18 & 0x8000)) && !(bc->unk04 & 2)) {
                        bc->unk18(i);
                    }
                    func_800139AC_main(i, bc->unk00);
                }
                hmf->unk0A = 1;
                hmf->unk01 = model->unk00;
                D_800C9940_main = model->unk18;
                if (!(model->unk18 & 0x40000)) {
                    guMtxL2F(mf, &((HuCamMtxs *)D_800D0444_main)->lookAtMtx);
                    if (model->pos.x != 0.0f || model->pos.y != 0.0f || model->pos.z != 0.0f) {
                        func_80017C10_main((Mtx *)mf, model->pos.x, model->pos.y, model->pos.z);
                    }
                    if (model->rot.x != 0.0f || model->rot.y != 0.0f || model->rot.z != 0.0f) {
                        func_80017D24_main(mf, model->rot.x, model->rot.y, model->rot.z);
                    }
                    if (model->scale.x != 1.0f || model->scale.y != 1.0f || model->scale.z != 1.0f) {
                        func_80017CD0_main(mf, model->scale.x, model->scale.y, model->scale.z);
                        scaleMtx[0][0] = model->scale.x;
                        scaleMtx[1][1] = model->scale.y;
                        scaleMtx[2][2] = model->scale.z;
                        scaleMtx[3][3] = 1.0f;
                        scaleMtx[0][1] = scaleMtx[0][2] = scaleMtx[0][3] = scaleMtx[1][0] = scaleMtx[1][2] = scaleMtx[1][3] =
                            scaleMtx[2][0] = scaleMtx[2][1] = scaleMtx[2][3] = scaleMtx[3][0] = scaleMtx[3][1] = scaleMtx[3][2] = 0.0f;
                    } else {
                        func_8008A070_main(scaleMtx);
                    }
                    func_80018044_main(model->mtx, mf, &mtx);
                } else {
                    func_8002367C_main(&mtx, model->mtx);
                    if (model->pos.x != 0.0f || model->pos.y != 0.0f || model->pos.z != 0.0f) {
                        func_80017C10_main(&mtx, model->pos.x, model->pos.y, model->pos.z);
                    }
                    if (model->rot.x != 0.0f || model->rot.y != 0.0f || model->rot.z != 0.0f) {
                        func_80017D24_main((f32 (*)[4])&mtx, model->rot.x, model->rot.y, model->rot.z);
                    }
                    if (model->scale.x != 1.0f || model->scale.y != 1.0f || model->scale.z != 1.0f) {
                        func_80017CD0_main((f32 (*)[4])&mtx, model->scale.x, model->scale.y, model->scale.z);
                        scaleMtx[0][0] = model->scale.x;
                        scaleMtx[1][1] = model->scale.y;
                        scaleMtx[2][2] = model->scale.z;
                        scaleMtx[3][3] = 1.0f;
                        scaleMtx[0][1] = scaleMtx[0][2] = scaleMtx[0][3] = scaleMtx[1][0] = scaleMtx[1][2] = scaleMtx[1][3] =
                            scaleMtx[2][0] = scaleMtx[2][1] = scaleMtx[2][3] = scaleMtx[3][0] = scaleMtx[3][1] = scaleMtx[3][2] = 0.0f;
                    } else {
                        func_8008A070_main(scaleMtx);
                    }
                }
                hmf->unkD0 = (s32)model->unkB4;
                if (model->unkB4 != NULL) {
                    func_80019668_main(model->unkB4);
                }
                if (model->unk02 != 0xFF) {
                    hmf->unk8C = (HmfModelData_Unk64_Unk8C_Struct *)&D_800CCF58_main[model->unk02];
                    hmf->unkA0 = model->unk40;
                    if (model->unk06 != 0xFF) {
                        hmf->unk94 = (HmfModelData_Unk64_Unk8C_Struct *)&D_800CCF58_main[model->unk06];
                        hmf->unkAC = model->unk58;
                    } else {
                        hmf->unk94 = NULL;
                    }
                    if (model->unk04 != 0xFF) {
                        if (model->unk0C != 0) {
                            hmf->unk90 = (HmfModelData_Unk64_Unk8C_Struct *)&D_800CCF58_main[model->unk04];
                            hmf->unkA4 = model->unk4C;
                            hmf->unkA8 = (f32)model->unk0E / (f32)model->unk0C;
                            if (HmfPauseF == 0) {
                                model->unk0E += frames;
                            }
                            if (model->unk0E >= model->unk0C) {
                                model->unk02 = model->unk04;
                                model->unk40 = model->unk4C;
                                model->unk03 = model->unk05;
                                model->unk48 = model->unk54;
                                model->unk04 = 0xFF;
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
                if (D_800C9940_main & 0x4000) {
                    linkIdx = model->unk68->unk00;
                    objIdx = model->unk0A;
                    func_80089980_main(&mtx, D_800CC0BC_main[D_800D2070_main[linkIdx][model->unk68->unk60[objIdx].unk1D].idx].unk44);
                }
                func_80023404_main(hmf, &mtx, scaleMtx);
                hmf->unk0C++;
                if (model->unk08 != 0xFF || hmf->unkB4 != 0) {
                    func_800303C8_main(model, model->unk40);
                }
                if (hmf->unk98 != NULL) {
                    func_8002F60C_main(hmf);
                }
                if (hmf->unkC8 != NULL) {
                    func_8001F154_main(model);
                }
            }
            extraDl = 0;
            func_8004D6E8_main(perfId);
            gfx = func_800250D4_main(D_800CD6A6_main, gfx, gfx2);
            if (D_800D10F4_main->unkAC != NULL) {
                D_800D10F4_main->unkAC(D_800CD6A6_main);
            }
        }
        for (i = 0; i < 128; i++) {
            model = &HmfModelData[i];
            if (model->hmf == NULL || (model->unk18 & 4)) {
                continue;
            }
            if (HmfPauseF != 0 && !(model->unk18 & 0x8000)) {
                continue;
            }
            if (model->unk02 == 0xFF) {
                continue;
            }
            func_8001F038_main(model, frames);
            if (model->hmf->unk98 != NULL && (u8)model->unk00 == 0) {
                model->hmf->unk98->unk08 = model->unk40;
            }
        }
        if (HmfPauseF == 0) {
            func_80033128_main(frames);
        }
        gfx = func_8001BD24_main(gfx, 1, mask);
        gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
        gfx = func_8001BD24_main(gfx, 3, 0);
        gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
        WipeExecAlways(&gMainGfxPos);
        gMainGfxPos = pfDrawFonts(gMainGfxPos);
        gDPFullSync(gMainGfxPos++);
        gSPEndDisplayList(gMainGfxPos++);
        func_8000EF64_main(gfx, D_800CE19A_main, 1, arg0, 0x309);
        D_800A08B0_main++;
    }
}

// Add the models of one draw layer that the camera mask can see. A mask of 0 takes them all.
// Ends the graphics task first when a model needs another task type.
Gfx *func_8001BD24_main(Gfx *taskStart, s16 layer, u16 cameraMask) {
    s16 i;

    for (i = 0; i < D_800CBB72_main[layer]; i++) {
        HmfModel *model = &HmfModelData[D_800D05A0_main[layer][i]];

        if (!(model->unk01 & cameraMask) && cameraMask != 0) {
            continue;
        }
        D_800CD2F6_main = D_800D05A0_main[layer][i];
        if (model->hmf->unk00 != D_800CE19A_main) {
            gDPFullSync(gMainGfxPos++);
            gSPEndDisplayList(gMainGfxPos++);
            func_8000EF64_main(taskStart, D_800CE19A_main, 0, NULL, 0);
            D_800CE19A_main = model->hmf->unk00;
            taskStart = gMainGfxPos;
        }
        if (model->unk70 != NULL) {
            model->unk70(&gMainGfxPos, D_800D0444_main, (s32)D_800D10F4_main);
        } else if (model->hmf->unk3C != NULL) {
            gSPDisplayList(gMainGfxPos++, model->hmf->unk3C);
        }
    }
    return taskStart;
}

// Forget all models and cameras without freeing them one by one.
void func_8001BF14_main(void) {
    s16 i;

    HuMemSetDirty();
    for (i = 0; i < HU3D_MODEL_MAX; i++) {
        HmfModelData[i].hmf = NULL;
    }
    gCameraList = NULL;
    D_800C9932_main = 0;
    D_800D2008_main = 0;
    D_800D20EE_main = 0;
}

// Clear the depth buffer and set up the color buffer for a new frame.
void func_8001BF90_main(u32 colorBuffer, u32 depthBuffer) {
    gSPSegment(gMainGfxPos++, 0x00, 0x00000000);
    gSPDisplayList(gMainGfxPos++, D_800A09B0_main);
    gDPSetDepthImage(gMainGfxPos++, depthBuffer);
    gDPSetColorImage(gMainGfxPos++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, depthBuffer);
    gSPDisplayList(gMainGfxPos++, D_800A0A08_main);
    gDPSetColorImage(gMainGfxPos++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, colorBuffer);
    if (D_800CD280_main != 0) {
        gDPSetFillColor(gMainGfxPos++, PACK_FILL_COLOR(D_800A0540_main, D_800A0541_main, D_800A0542_main, 1));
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
void func_8001C1F0_main(s16 clearBits, s32 setBits) {
    s16 i;

    for (i = 0; i < HU3D_MODEL_MAX; i++) {
        func_8001C258_main(i, clearBits, setBits);
    }
}

// Clear then set attribute bits on one model.
void func_8001C258_main(s16 modelId, s32 clearBits, s32 setBits) {
    HmfModel *model = &HmfModelData[modelId];

    if (model->hmf != NULL) {
        if (clearBits & 0xB3F82) {
            setBits |= 0x800000;
        }
        if (clearBits & 0x1C00) {
            func_8001C8E4_main(modelId, setBits & 0x1C00);
        }
        model->unk18 &= ~clearBits;
        model->unk18 |= setBits;
    }
}

// Clear then set flag bits on every object in a model.
void func_8001C2FC_main(s16 modelId, s32 clearBits, s32 setBits) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    s16 i;

    for (i = 0; i < hmf->unk10; i++) {
        hmf->unk60[i].unk50 &= ~clearBits;
        hmf->unk60[i].unk50 |= setBits;
    }
}

// Clear then set flag bits on one object, found by name.
void func_8001C39C_main(s16 modelId, s32 objName, s32 clearBits, s32 setBits) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    s16 objIdx = func_8002C834_main(hmf, objName);

    if (objIdx >= 0) {
        hmf->unk60[objIdx].unk50 &= ~clearBits;
        hmf->unk60[objIdx].unk50 |= setBits;
    }
}

// Rebuild a model's static vertices and display lists from its loaded data. If it had private
// vertex buffers, they are made again too.
// The debug string calls this RemakeStatic. It fails once func_8001C514_main has freed that data.
void func_8001C448_main(s16 modelId) {
    func_8001C258_main(modelId, 0x00800001, 1);
    D_800C9940_main = HmfModelData[modelId].unk18;

    if (D_800C9940_main & 0x10) {
        osSyncPrintf("RemakeStatic Error! Executed DynamicFree already!\n");
        D_800A0530_main = 0x10002;
        return;
    }

    if (func_80023264_main(HmfModelData[modelId].hmf) != NULL) {
        func_8001C954_main(modelId);
    }
}

// Free the loaded coordinates and face lists, which only a rebuild needs, and mark it (attribute 0x10).
// Probably the "DynamicFree" of the error message in func_8001C448_main.
s32 func_8001C514_main(s16 modelId) {
    if (HmfModelData[modelId].hmf->unk0A != 0) {
        func_80019C68_main(HmfModelData[modelId].hmf->unk0E);
    } else {
        HuMemFreeAllWithTag(HmfModelData[modelId].hmf->unk0E);
    }
    func_8001C258_main(modelId, 16, 16);
}

// Play the motion that another model is using, from the start.
void func_8001C5B4_main(s16 modelId, s16 srcId) {
    HmfModel *model = &HmfModelData[modelId];

    model->unk02 = HmfModelData[srcId].unk02;
    model->unk03 = 0;
    model->unk48 = model->unk40 = 0.0f;
    model->unk44 = 1.0f;
    model->unk04 = 0xFF;
}

// Blend to another motion over blendTime. A blend already running is finished first.
void func_8001C624_main(s16 modelId, s16 motion, s16 start, s16 blendTime, s16 attr) {
    HmfModel *model;

    model = &HmfModelData[modelId];
    if (model->unk04 != 0xFF) {
        model->unk02 = model->unk04;
        model->unk40 = model->unk4C;
        model->unk03 = model->unk05;
        model->unk48 = model->unk54;
    }
    model->unk04 = (u8)motion;
    model->unk4C = start;
    model->unk0E = (u16)0;
    model->unk0C = blendTime;
    model->unk05 = (u8)attr;
    model->unk54 = 0.0f;
}

// Set the motion time, capped at the motion length.
void func_8001C6A8_main(s16 modelId, f32 time) {
    HmfModel *model = &HmfModelData[modelId];
    f32 max = D_800CCF58_main[model->unk02].unk02;

    if (max < time) {
        model->unk40 = max;
    } else {
        model->unk40 = time;
    }
}

// Time of the overlay motion, never below 0.
f32 func_8001C718_main(s16 modelId) {
    if (HmfModelData[modelId].unk58 < 0.0f) {
        return 0.0f;
    }
    return HmfModelData[modelId].unk58;
}

// Length of the overlay motion.
f32 func_8001C760_main(s16 modelId) {
    if (HmfModelData[modelId].unk58 < 0.0f) {
        return 0.0f;
    }
    return D_800CCF58_main[HmfModelData[modelId].unk06].unk02;
}

// Time of the motion being blended to, or -1 if there is no blend.
f32 func_8001C7D0_main(s16 modelId) {
    if (HmfModelData[modelId].unk04 == 0xFF) {
        return -1.0f;
    }
    return HmfModelData[modelId].unk4C;
}

// Clear then set motion attribute bits.
void func_8001C814_main(s16 modelId, s16 clearBits, s16 setBits) {
    HmfModel *model = &HmfModelData[modelId];

    model->unk03 &= ~clearBits;
    model->unk03 |= setBits;
    if (model->hmf->unk98 != NULL) {
        model->hmf->unk98->unk02 &= ~clearBits;
        model->hmf->unk98->unk02 |= setBits;
    }
    if (model->unk04 != 0xFF) {
        model->unk05 &= ~clearBits;
        model->unk05 |= setBits;
    }
}

// Set which cameras draw the model.
void func_8001C8A8_main(s16 modelId, s16 cameraMask) {
    if (modelId >= 0 && HmfModelData[modelId].hmf != NULL) {
        HmfModelData[modelId].unk01 = cameraMask;
    }
}

// Set attribute bits 0x1C00, which also pick the graphics task type for the model.
void func_8001C8E4_main(s16 modelId, u32 bits) {
    HmfModelData[modelId].unk18 &= ~0x1C00;
    HmfModelData[modelId].unk18 |= bits;
    HmfModelData[modelId].hmf->unk00 = (bits >> 10) & 7;
}

// Set the motion speed.
void func_8001C92C_main(s16 modelId, f32 speed) {
    HmfModel *modelP = &HmfModelData[modelId];

    modelP->unk44 = speed;
}

// Give a model private copies of any vertex buffers that still point at the static
// vertices. An older note called this "DynamicFree", which looks wrong.
void func_8001C954_main(s16 modelId) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    s16 vtxNum;
    s16 i;
    s16 j;

    for (i = 0; i < D_800D1FF0_main; i++) {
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
void func_8001CAA4_main(s16 modelId, s16 otherId, f32 t) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Vtx_tn *src = hmf->unk40;
    Vtx_tn *src2 = HmfModelData[otherId].hmf->unk40;
    Vtx_tn *dst = (Vtx_tn *)hmf->unk44[D_800D2008_main];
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
void func_8001CD34_main(s16 modelId, s16 otherId, f32 t, const char *name, s32 copyRest) {
    HmfData *hmf0 = HmfModelData[modelId].hmf;
    HmfData *hmf1 = HmfModelData[otherId].hmf;
    s16 idx0 = func_8002C834_main(hmf0, name);
    s16 idx1 = func_8002C834_main(hmf1, name);

    if (idx0 == -1 || idx1 == -1) {
        return;
    }
    func_8001CF1C_main(hmf0, hmf1, t, idx0, idx1, copyRest);
}

// Vertex blend between a named object in each of two models.
void func_8001CE28_main(s16 modelId, s16 otherId, f32 t, const char *name0, const char *name1, s32 copyRest) {
    HmfData *hmf0 = HmfModelData[modelId].hmf;
    HmfData *hmf1 = HmfModelData[otherId].hmf;
    s16 idx0 = func_8002C834_main(hmf0, name0);
    s16 idx1 = func_8002C834_main(hmf1, name1);

    if (idx0 == -1 || idx1 == -1) {
        return;
    }
    func_8001CF1C_main(hmf0, hmf1, t, idx0, idx1, copyRest);
}

// Blend one object's vertices. If all is set, the other vertices are copied across.
void func_8001CF1C_main(HmfData *hmf, HmfData *other, f32 t, s16 objIdx, s16 otherObjIdx, s32 all) {
    Vtx_tn *src;
    Vtx_tn *src2;
    Vtx_tn *dst;
    s16 start;
    s16 count;
    s16 i;

    start = 0;
    if (all) {
        src = hmf->unk40;
        dst = (Vtx_tn *)hmf->unk44[D_800D2008_main];
        start = hmf->unk60[objIdx].unk28;
        for (i = 0; i < start; i++) {
            *dst++ = *src++;
        }
    }
    src = (Vtx_tn *)hmf->unk40 + hmf->unk60[objIdx].unk28;
    src2 = (Vtx_tn *)other->unk40 + other->unk60[otherObjIdx].unk28;
    dst = (Vtx_tn *)hmf->unk44[D_800D2008_main] + hmf->unk60[objIdx].unk28;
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
void func_8001D330_main(s16 scale) {
    D_800A0A78_main = scale;
}

// Find the group entry (unk80 or unk68) that contains an object, or -1.
void *func_8001D33C_main(s16 modelId, s32 objName) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    s16 objIdx = func_8002C834_main(hmf, objName);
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
void func_8001D558_main(s16 modelId, f32 shrink, f32 spread, s32 type) {
    HmfData *hmf = HmfModelData[modelId].hmf;

    if (hmf != NULL) {
        switch (type & 0xF) {
            case 0:
                func_8001D874_main(hmf, shrink, spread, 0, hmf->unk1A);
                break;
            case 1:
                func_8001DACC_main(hmf, shrink, spread, 0, hmf->unk1A);
                break;
            case 2:
                func_8001DDB8_main(hmf, shrink, spread, 0, hmf->unk1A);
                break;
        }
    }
}

// The same face-group effect on one named object. Flag 0x80 resets the vertices first.
void func_8001D638_main(s16 modelId, f32 shrink, f32 spread, s32 objName, s32 flags) {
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
    idx = func_8002C834_main(hmf, objName);
    if (idx == -1) {
        return;
    }
    if (flags & 0x80) {
        src = hmf->unk40;
        dst = &hmf->unk44[D_800D2008_main]->v;
        n = (u16)hmf->unk18;
        for (i = 0; i < n; i++) {
            *dst++ = *src++;
        }
    }
    switch (mode & 0xF) {
        case 0:
            func_8001D874_main(hmf, shrink, spread, hmf->unk60[idx].unk2C, hmf->unk60[idx].unk2E);
            break;
        case 1:
            func_8001DACC_main(hmf, shrink, spread, hmf->unk60[idx].unk2C, hmf->unk60[idx].unk2E);
            break;
        case 2:
            func_8001DDB8_main(hmf, shrink, spread, hmf->unk60[idx].unk2C, hmf->unk60[idx].unk2E);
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
void func_8001D874_main(HmfData *hmf, f32 shrink, f32 spread, s32 firstGroup, u16 groupNum) {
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
            dst = &hmf->unk44[D_800D2008_main][idx].v;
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

extern const UnkHmfJitterTbl D_800A6C04_main;

// Face-group effect, type 1: as type 0 with an uneven spread from a fixed table.
void func_8001DACC_main(HmfData *hmf, f32 shrink, f32 spread, s32 firstGroup, u16 groupNum) {
    UnkHmfJitterTbl tbl = D_800A6C04_main;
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
            dst = &hmf->unk44[D_800D2008_main][idx].v;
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
void func_8001DDB8_main(HmfData *hmf, f32 shrink, f32 spread, s32 firstGroup, u16 groupNum) {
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

    tbl = D_800A6C04_main;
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
                dst = &hmf->unk44[D_800D2008_main][idx].v;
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
                dst = &hmf->unk44[D_800D2008_main][idx].v;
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
                dst = &hmf->unk44[D_800D2008_main][idx].v;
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

extern HmfData_Unk84_Entry2 *D_800D1FCC_main;
u16 func_80011460_main(char *name);

// Make every use of one texture in the model point at another, both found by name.
void func_8001E500_main(s16 modelId, char *oldName, char *newName) {
    HmfData_Unk84_Entry2 *found = NULL;
    HmfData *hmf = HmfModelData[modelId].hmf;
    u16 hash;
    s16 i;

    hash = func_80011460_main(newName);
    for (i = 0; i < 128; i++) {
        if (D_800D1FCC_main[i].unk_22 != 0 && D_800D1FCC_main[i].unk_22 == hash && strcmp(D_800D1FCC_main[i].unk_00, newName) == 0) {
            found = &D_800D1FCC_main[i];
            break;
        }
    }
    hash = func_80011460_main(oldName);
    for (i = 0; i < hmf->unk12; i++) {
        if (hmf->unk84[i].unkC->unk_22 == hash) {
            hmf->unk84[i].unkC = found;
        }
    }
}

// Offset the texture coordinates of all vertices, wrapping at the texture size.
void func_8001E65C_main(s16 modelId, f32 du, f32 dv, s32 w, s32 h) {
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
    dst = &hmf->unk44[D_800D2008_main]->v;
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
void func_8001E888_main(s16 modelId, f32 du, f32 dv, u16 w, u16 h, s32 objName, u8 reset) {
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
        dst = &hmf->unk44[D_800D2008_main]->v;
        n = (u16)hmf->unk18;
        for (i = 0; i < n; i++) {
            *dst++ = *src++;
        }
    }
    objIdx = func_8002C834_main(hmf, objName);
    n = (u16)hmf->unk60[objIdx].unk2A;
    src = (Vtx_t *)hmf->unk40 + hmf->unk60[objIdx].unk28;
    dst = &hmf->unk44[D_800D2008_main][hmf->unk60[objIdx].unk28].v;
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
void func_8001EBC0_main(s16 modelId, s32 objName, u8 r, u8 g, u8 b, u8 reset) {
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
        dst = &hmf->unk44[D_800D2008_main]->v;
        n = (u16)hmf->unk18;
        for (i = 0; i < n; i++) {
            *dst++ = *src++;
        }
    }
    i = func_8002C834_main(hmf, objName);
    n = (u16)hmf->unk60[i].unk2A;
    src = &hmf->unk44[D_800D2008_main][hmf->unk60[i].unk28].v;
    for (i = 0; i < n; i++) {
        src->cn[0] = r;
        src->cn[1] = g;
        src->cn[2] = b;
        src++;
    }
}

// Reverse the vertex order of every face.
void func_8001ED54_main(s16 modelId) {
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
void func_8001EED8_main(s16 modelId, u8 motion, s8 attr) {
    HmfModel *model = &HmfModelData[modelId];

    model->unk06 = motion;
    model->unk60 = model->unk58 = 0.0f;
    model->unk07 = attr;
    model->unk5C = 1.0f;
}

// Turn fog on with a range and color.
void func_8001EF24_main(s32 fogMin, s32 fogMax, s32 r, s32 g, u8 b) {
    D_800CE1C6_main = 1;
    D_800D6B64_main = fogMin;
    D_800CC0B6_main = fogMax;
    D_800D0599_main = r;
    D_800D41C4_main = g;
    D_800CDA84_main = b;
}

// Turn fog off.
void func_8001EF60_main(void) {
    D_800CE1C6_main = 0;
}

// Choose the object of another model to attach to. Only used while attribute 0x4000 is set.
void func_8001EF6C_main(s16 modelId, s16 parentId, const char *objName) {
    HmfData *hmf = HmfModelData[parentId].hmf;
    s16 objIdx = func_8002C834_main(hmf, objName);

    HmfModelData[modelId].unk68 = hmf;
    HmfModelData[modelId].unk0A = objIdx;
}

// Set the model's extra texture by name (hmf->unk9C).
void func_8001EFEC_main(s16 modelId, char *texName) {
    HmfData *hmf = HmfModelData[modelId].hmf;

    hmf->unk9C = func_80031A44_main(hmf, texName);
}

f32 func_8002FC7C_main(HmfModelData_Unk64_Unk8C_Struct *arg0, u16 flags, f32 cur, f32 start, f32 speed);

// Advance the motion, blend target and overlay motion times.
void func_8001F038_main(HmfModel *model, u16 frames) {
    model->unk40 = func_8002FC7C_main((HmfModelData_Unk64_Unk8C_Struct *)&D_800CCF58_main[model->unk02], model->unk03, model->unk40, model->unk48, frames * model->unk44);
    if (model->unk04 != 0xFF) {
        model->unk4C = func_8002FC7C_main((HmfModelData_Unk64_Unk8C_Struct *)&D_800CCF58_main[model->unk04], model->unk05, model->unk4C, model->unk54, frames * model->unk50);
    }
    if (model->unk06 != 0xFF) {
        model->unk58 = func_8002FC7C_main((HmfModelData_Unk64_Unk8C_Struct *)&D_800CCF58_main[model->unk06], (u8)model->unk07, model->unk58, model->unk60, (f32)frames * model->unk5C);
    }
}

// Set the model's texture animations to the current motion frame.
void func_8001F154_main(HmfModel *model) {
    HmfData *hmf = model->hmf;
    s16 frame = model->unk40;
    s16 i;

    for (i = 0; i < hmf->unk2A; i++) {
        func_80032FC0_main(hmf->unkC8[i], 1, 1);
        func_80034048_main(hmf->unkC8[i], frame);
    }
}

// Load motion data, from a motion file or from inside a model file.
// Returns the motion id. Flag 8 frees the data afterwards.
s32 func_8001F1FC_main(void *data, s32 flags) {
    s16 motion;

    if (((u8 *)data)[0] != 'M' || ((u8 *)data)[1] != 'T' || ((u8 *)data)[2] != 'N' || ((u8 *)data)[3] != 'X') {
        D_800D5204_main = 0x2810;
        D_800CDD6A_main = 0x2811;
        D_800CB8C0_main.unk0E = 0x2810;
        Hmfload(&D_800CB8C0_main, data, (s16)flags);
        motion = func_8002D2D8_main(data, &D_800CB8C0_main);
        HuMemFreeAllWithTag(D_800D5204_main);
        HuMemFreeAllWithTag(D_800CDD6A_main);
    } else {
        motion = func_8002D3AC_main(data);
    }
    if (flags & 8) {
        gFreeFunc(data);
    }
    return motion;
}

// Switch to a motion at once, from time 0.
void func_8001F304_main(s16 modelId, s16 motion) {
    HmfModel *model;

    model = &HmfModelData[modelId];
    model->unk02 = motion;
    model->unk03 = 0;
    model->unk48 =
        model->unk40 = 0.0f;
    model->unk44 = 1.0f;
    model->unk04 = 0xFF;
}

// Length of a motion.
f32 func_8001F358_main(s16 motion) {
    return D_800CCF58_main[motion].unk02;
}

// Set the color that the screen is cleared to.
void func_8001F38C_main(s32 r, s32 g, s32 b) {
    D_800A0540_main = (u8)r;
    D_800A0541_main = (u8)g;
    D_800A0542_main = (u8)b;
}

// Change motion attributes. flags: 1 main motion, plus 2 for the blend target
// and 4 for the overlay motion.
void func_8001F3A8_main(s16 modelId, s16 flags, s32 clearBits, s16 setBits) {
    HmfModel *model = &HmfModelData[modelId];

    if ((flags & 1) && model->unk02 != 0xFF) {
        model->unk03 = (model->unk03 & ~clearBits) | setBits;
        if ((flags & 2) && model->unk04 != 0xFF) {
            model->unk05 = (model->unk05 & ~clearBits) | setBits;
        }
        if ((flags & 4) && model->unk06 != 0xFF) {
            model->unk07 = setBits | (model->unk07 & ~clearBits);
        }
    }
}

// Pair two models for level of detail. The second is hidden and supplies the near geometry.
void func_8001F450_main(s16 modelId, s16 nearId, f32 distance) {
    HmfModel *model = &HmfModelData[modelId];

    model->unk09 = nearId;
    model->unk6C = model->hmf;
    model->unk14 = distance;
    model = &HmfModelData[nearId];
    model->unk09 = modelId;
    model->unk6C = NULL;
    model->unk14 = 0;
    model->unk18 |= 4;
}

// Pick the geometry by distance from the camera: the model's own when far,
// the paired one when near.
void func_8001F4BC_main(s16 modelId) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *hmf;
    s16 i;
    f32 dx, dy, dz;

    dx = D_800D10F4_main->pos.x - model->pos.x;
    dy = D_800D10F4_main->pos.y - model->pos.y;
    dz = D_800D10F4_main->pos.z - model->pos.z;
    if (model->unk14 < HuSqrtf(dx * dx + dy * dy + dz * dz)) {
        hmf = model->unk6C;
    } else {
        hmf = HmfModelData[model->unk09].hmf;
    }
    if (hmf != model->hmf) {
        model->hmf = hmf;
        for (i = 0; i < 128; i++) {
            if (HmfModelData[i].hmf == NULL && !(HmfModelData[i].unk18 & 4)) {
                if (HmfModelData[i].unk18 & 0x4000) {
                    if (model->hmf == HmfModelData[i].unk68 || HmfModelData[model->unk09].hmf == HmfModelData[i].unk68) {
                        HmfModelData[i].unk68 = hmf;
                    }
                }
            }
        }
    }
    HmfModelData[model->unk09].unk18 |= 4;
}

// True while the model is using the near geometry.
s32 func_8001F668_main(s16 modelId) {
    HmfModel *model;

    model = &HmfModelData[modelId];
    return (s32)model->hmf == (s32)HmfModelData[model->unk09].hmf;
}

// Choose which clip ratio setting is used.
void func_8001F6B0_main(s8 index) {
    D_800CC0A8_main = index;
}

// Set the model's primitive color.
void func_8001F6BC_main(s16 modelId, u8 r, u8 g, u8 b, u8 a) {
    HmfData *hmf;

    hmf = HmfModelData[modelId].hmf;
    hmf->unk02[0] = r;
    hmf->unk02[1] = g;
    hmf->unk02[2] = b;
    hmf->unk02[3] = (s8)a;
}

// Set the model's environment color.
void func_8001F6F8_main(s16 modelId, u8 r, u8 g, u8 b, u8 a) {
    HmfData *hmf;

    hmf = HmfModelData[modelId].hmf;
    hmf->unk02[4] = r;
    hmf->unk02[5] = g;
    hmf->unk02[6] = b;
    hmf->unk02[7] = (s8)a;
}

// Set the primitive color, and the environment color to half of it.
void func_8001F734_main(s16 modelId, u8 r, u8 g, u8 b, u8 a) {
    func_8001F6BC_main(modelId, r, g, b, a);
    func_8001F6F8_main(modelId, (u8)(r * 0.5f), (u8)(g * 0.5f), (u8)(b * 0.5f), (u8)(a * 0.5f));
}

// Set one of the two extra draw callbacks run for each camera.
void func_8001F95C_main(s16 slot, void *hook) {
    D_800CC3D8_main[slot] = (s32)hook;
}

// Copy another model's motion and unk08.
void func_8001F974_main(s16 modelId, s16 srcId) {
    func_8001C5B4_main(modelId, srcId);
    HmfModelData[modelId].unk08 = HmfModelData[srcId].unk08;
}

// Set the opacity of every object in the model.
void func_8001F9E4_main(s16 modelId, u8 alpha) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    s16 i;

    for (i = 0; i < hmf->unk10; i++) {
        hmf->unk60[i].unk20 = alpha;
    }
}

// Prepare all objects and materials so their colors can be changed.
void func_8001FA68_main(s16 modelId) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    s16 i;

    func_8001C2FC_main(modelId, 0x110000, 0x110000);
    for (i = 0; i < hmf->unk1E; i++) {
        hmf->unk88[i].unk0A = 0xFF;
        hmf->unk88[i].unk09 |= 5;
    }
    func_8001C448_main(modelId);
}

// Give a model its own light, if it has none.
void func_8001FB34_main(s16 modelId, u8 type) {
    HmfModel *model;
    HmfModel *light;

    model = &HmfModelData[modelId];
    if (model->unkB4 == NULL) {
        light = HuMemAllocTag(0x38, D_800CDD6A_main);
        model->unkB4 = light;
        light->unk03 = type;
        light->unk02 = 0x40;
        light->unk01 = 0x40;
        light->unk00 = (s8)0x40U;
        light->unk06 = 0x64;
        light->unk05 = 0x64;
        light->unk04 = 0x64;
    }
}

// Set the color of a model's light.
void func_8001FBBC_main(s16 modelId, s8 r, s8 g, s8 b) {
    HmfModel *light;

    light = HmfModelData[modelId].unkB4;
    if (light != NULL) {
        light->unk00 = r;
        light->unk01 = g;
        light->unk02 = b;
    }
}

// Set the direction of a model's light.
void func_8001FBFC_main(s16 modelId, f32 x, f32 y, f32 z) {
    HmfModel *light;
    f32 length;

    if (HmfModelData[modelId].unkB4 != NULL) {
        light = HmfModelData[modelId].unkB4;
        length = HuSqrtf(x * x + y * y + z * z);
        if (length != 0.0f) {
            light->unk04 = (s32)(x / length * 120.0f);
            light->unk05 = (s32)(y / length * 120.0f);
            light->unk06 = (s32)(z / length * 120.0f);
        } else {
            light->unk04 = 0;
            light->unk05 = 120;
            light->unk06 = 0;
        }
    }
}

// Set bit 0x80 on every face of the model.
void func_8001FD08_main(s16 modelId) {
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
void func_8001FDE8_main(s16 modelId) {
    HmfModelData[modelId].unk02 = 0xFF;
}

const UnkHmfJitterTbl D_800A6C04_main = { { 0.0f, -0.1f, 0.5f, 0.8f, -0.2f, 0.1f, 0.3f, -0.3f } };
