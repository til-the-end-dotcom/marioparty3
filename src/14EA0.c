// Four related things live here:
//  1. HmfSpr models: flat animated sprites placed in the 3D world (HmfSprData).
//  2. Baking a motion into a table of matrices and playing it back.
//  3. Texture animations on character models (HuTexAnimCharSlot[chr][variant]).
//  4. Matrix and curve math. Angles are in degrees.
//
// HmfSpr flags (attr): 1 paused, 2 stop on the last frame, 4 hide when finished,
// 0x18 texture filter, 0x40 color fade, 0x80 hide at the next update, 0x100 no depth compare.
// An animation loops when its last frame has duration -1 and flag 2 is clear.

#include "common.h"

extern u8 HuTexAnimCharSlot[][3];
extern s16 HuCharDataIdFileTbl[];
extern s32 HuCharDataDirTbl[];
extern u16 HuCharDataIdChr7Tbl[];
s16 Hu3DMtxInverse33(f32 (*)[4], f32 (*)[4]);
void HmfAnimFlagSet(s16, u8, u8);

void Hu3DMtxSubMatrix(f32 (*)[4], s32, s32, f32 (*)[3]);
f32 Hu3DMtxDeterminant33(f32 *);

typedef struct HmfSprModel {
    /* 0x00 */ s16 modelNo;
    /* 0x02 */ u16 dataNo;
    /* 0x04 */ s16 frame;
    /* 0x06 */ s16 bank;
    /* 0x08 */ s16 time;
    /* 0x0A */ s16 elapsed;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ u16 attr;
    /* 0x12 */ u8 alpha;
    /* 0x13 */ u8 r;
    /* 0x14 */ u8 g;
    /* 0x15 */ u8 b;
    /* 0x16 */ u8 startR;
    /* 0x17 */ u8 startG;
    /* 0x18 */ u8 startB;
    /* 0x19 */ u8 startA;
    /* 0x1A */ u8 endR;
    /* 0x1B */ u8 endG;
    /* 0x1C */ u8 endB;
    /* 0x1D */ u8 endA;
    /* 0x1E */ char unk1E[2];
    /* 0x20 */ s32 colorKeys;
} HmfSprModel; // size: 0x24

extern HmfSprModel *HmfSprData;
extern u8 HmfSprInitF;
extern u16 HmfSprMax;
void HmfSprAttrChange(s16, s32, s32);

typedef struct HmfAnimPlayer {
    /* 0x00 */ s16 dataNo;
    /* 0x02 */ s16 frame;
    /* 0x04 */ s16 bank;
    /* 0x06 */ s16 time;
    /* 0x08 */ char unk8[2];
    /* 0x0A */ u8 flags;
    /* 0x0B */ u8 speed;
} HmfAnimPlayer; // size: 0xC

extern HmfAnimPlayer *HmfAnimTbl;
void HmfAnimHide(HmfData *);
void HmfAnimShow(HmfData *);

typedef struct HmfBakedMotion {
    /* 0x00 */ s16 nodeNum;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ void *unk04;
    /* 0x08 */ void *unk08;
} HmfBakedMotion; // size: 0xC

extern void *Hu3DMtxBakeBuf;
extern void *Hu3DMtxBakeIdx;
extern s16 Hu3DMtxBakeNum;
extern f32 Hu3DMtxStack[][4][4];
extern s16 Hu3DMtxStackNo;
void Hu3DMotionExec(HmfData *, f32, Hu3DMotionInfo *, s32);
void Hu3DNodeMtxWalk(HmfData *, s16, s16);
void Hu3DMotionBakeMain(s16, s16, HmfBakedMotion *, s16);
s32 Hu3DObjIndexGet(HmfData *, s32);

extern u8 Hu3DBufNum;
extern void *HmfSprBufTbl[];
void HmfSprBufferSet(void);

// Allocate room for count HmfSpr models and their vertex and display list buffers.
void HmfSprInit(s32 max) {
    s16 count = max;
    s16 i;

    HmfSprMax = count;
    for (i = 0; i < Hu3DBufNum; i++) {
        HmfSprBufTbl[i] = HuMemAllocTag(count * 128, 30000);
        ((void **)&D_800D1360)[i] = HuMemAllocTag(count * 256, 30000);
    }
    HmfSprData = HuMemAllocTag(count * sizeof(HmfSprModel), 30000);
    for (i = 0; i < count; i++) {
        HmfSprData[i].modelNo = -1;
    }
    HmfSprInitF = 1;
    HmfSprBufferSet();
}

extern u8 Hu3DBufNo;
extern void *HmfSprBufTbl[];
extern Vtx *HmfSprVtxP;
extern Gfx *HmfSprGfxP;

// Point at this frame's vertex and display list buffers.
void HmfSprBufferSet(void) {
    if (HmfSprInitF != 0) {
        HmfSprVtxP = HmfSprBufTbl[Hu3DBufNo];
        HmfSprGfxP = ((void **)&D_800D1360)[Hu3DBufNo];
    }
}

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
    /* 0x06 */ u16 centerY;
    /* 0x08 */ u16 colorNum;
    /* 0x0C */ void *palette;
    /* 0x10 */ void *data;
} UnkStruct_800D408C_Tex; // size: 0x14

typedef struct HmfAnimData {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 colorNum;
    /* 0x06 */ s16 flags;
    /* 0x08 */ u16 refCount;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ UnkStruct_800D408C_Tex *images;
    /* 0x10 */ HmfAnimBank *banks;
    /* 0x14 */ void *palette;
} HmfAnimData; // size: 0x18

extern HmfAnimData *HuAnimDataTbl;

s16 HuAnimDataRead(void *);

// Make an HmfSpr model from sprite animation data (-1 for none). Returns 0xFFFF on failure.
s32 HmfSprModelCreate(void *data, s32 model, u16 attr) {
    s16 i;
    s16 index;

    for (i = 0; i < HmfSprMax; i++) {
        if (HmfSprData[i].modelNo == -1) {
            break;
        }
    }
    if (i == HmfSprMax) {
        return 0xFFFF;
    }
    index = Hu3DDisplayListModelCreate(model, NULL, 4);
    if (index == -1) {
        return 0xFFFF;
    }
    HmfSprData[i].modelNo = index;
    if (data != (void *)-1) {
        index = HuAnimDataRead(data);
        HuAnimDataTbl[index].refCount = 1;
        if (index == -1) {
            Hu3DModelKill(HmfSprData[i].modelNo);
            HmfSprData[i].modelNo = -1;
        }
    } else {
        index = -1;
    }
    HmfSprData[i].dataNo = index;
    HmfSprData[i].attr = attr;
    HmfSprData[i].alpha = HmfSprData[i].r = HmfSprData[i].g = HmfSprData[i].b = 0xFF;
    HmfSprData[i].time = HmfSprData[i].elapsed = 0;
    HmfSprData[i].bank = HmfSprData[i].frame = 0;
    HmfSprData[i].colorKeys = 0;
    return (u16)i;
}

// Make a second HmfSpr model that shares another's animation.
u16 HmfSprModelLink(s16 spr, u16 flags) {
    s16 id = HmfSprModelCreate((void *)-1, HmfModelData[HmfSprData[spr].modelNo].attr, flags);

    HmfSprData[id].dataNo = HmfSprData[spr].dataNo;
    HuAnimDataTbl[(s16)HmfSprData[id].dataNo].refCount++;
    return id;
}

// Clear then set flags of an HmfSpr model.
void HmfSprAttrChange(s16 spr, s32 clearBits, s32 setBits) {
    HmfSprModel *p = &HmfSprData[spr];

    p->attr = setBits | (p->attr & ~clearBits);
}

// Set the current frame.
void HmfSprFrameSet(s16 spr, s16 frame) {
    HmfSprData[spr].frame = frame;
}

// Switch to another animation, from its first frame.
void HmfSprAnimSet(s16 spr, s16 anim) {
    HmfSprData[spr].bank = anim;
    HmfSprData[spr].frame = 0;
    HmfSprData[spr].time = 0;
}

// Current frame.
u16 HmfSprFrameGet(s16 spr) {
    return HmfSprData[spr].frame;
}

// Set opacity (0xFF is solid).
void HmfSprAlphaSet(s16 spr, u8 alpha) {
    s32 flag;

    if (spr != -1) {
        HmfSprData[spr].alpha = alpha;
        flag = (alpha != 0xFF) ? 0x10000 : 0;
        Hu3DModelObjAllAttrChange(HmfSprData[spr].modelNo, 0x10000, flag);
    }
}

// Set the color used by intensity images.
void HmfSprColorSet(s16 spr, s32 r, s32 g, s32 b) {
    if (spr != -1) {
        HmfSprData[spr].r = r;
        HmfSprData[spr].g = g;
        HmfSprData[spr].b = b;
    }
}

// Restart the animation and show the model.
void HmfSprRestart(s16 spr) {
    HmfSprModel *p = &HmfSprData[spr];

    p->elapsed = 0;
    p->frame = 0;
    p->attr &= 0xFF7F;
    Hu3DModelAttrChange(p->modelNo, 4, 0);
}

// Fade from one color and opacity to another over the length of the animation.
void HmfSprColorFadeSet(s16 spr, u8 r0, u8 g0, u8 b0, u8 a0, u8 r1, u8 g1, u8 b1, u8 a1) {
    if (spr != -1) {
        HmfSprAttrChange(spr, 0x40, 0x40);
        HmfSprData[spr].startR = r0;
        HmfSprData[spr].startG = g0;
        HmfSprData[spr].startB = b0;
        HmfSprData[spr].startA = a0;
        HmfSprData[spr].endR = r1;
        HmfSprData[spr].endG = g1;
        HmfSprData[spr].endB = b1;
        HmfSprData[spr].endA = a1;
    }
}

// Drive color and opacity from a table of (time, r, g, b, a) bytes, ended by 0xFF.
void HmfSprColorKeySet(s16 spr, s32 table) {
    if (spr != -1) {
        HmfSprAttrChange(spr, 0x40, 0x40);
        HmfSprData[spr].colorKeys = table;
        HmfSprData[spr].unk0E = 0;
        HmfSprData[spr].unk0C = 0;
    }
}

extern s16 HmfSprFilterTbl[];
extern s8 HmfPauseF;
#define HMFSPR_TEX_MASK(n) ((n) < 3 ? 1 : (n) < 5 ? 2 : (n) < 9 ? 3 : (n) < 17 ? 4 : (n) < 33 ? 5 : (n) < 65 ? 6 : (n) < 129 ? 7 : (n) < 257 ? 8 : 9)

// Each frame: build the display list and quad of every HmfSpr model and advance it.
void HmfSprExec(s32 steps) {
    s16 i;
    s16 j;
    HmfSprModel *p;
    HmfData *hmf;
    HmfAnimData *anim;
    HmfAnimBank *entry;
    UnkStruct_800D408C_Tex *tex;
    u8 *key;
    u16 end;
    u8 *prev;
    s16 num;
    s16 den;
    f32 t;
    s16 w;
    s16 h;
    s16 x;
    s16 y;
    s16 nh;

    if (HmfSprInitF == 0) {
        return;
    }
    for (i = 0; i < HmfSprMax; i++) {
        if (HmfSprData[i].modelNo == -1) {
            continue;
        }
        p = &HmfSprData[i];
        if (HmfModelData[p->modelNo].attr & 4) {
            continue;
        }
        if (p->dataNo == 0xFFFF) {
            continue;
        }
        if (p->attr & 0x80) {
            Hu3DModelAttrChange(p->modelNo, 4, 4);
            p->attr &= 0xFF7F;
            continue;
        }
        hmf = HmfModelData[p->modelNo].hmf;
        *hmf->unk3C->unk00 = HmfSprGfxP;
        anim = &HuAnimDataTbl[p->dataNo];
        entry = &anim->banks[p->bank];
        gDPSetCycleType(HmfSprGfxP++, G_CYC_1CYCLE);
        if (p->attr & 0x40) {
            if (p->colorKeys != 0) {
                key = (u8 *)p->colorKeys;
                for (; *key != 0xFF; key += 5) {
                    if (p->elapsed < *key) {
                        break;
                    }
                }
                if (*key == 0xFF) {
                    end = entry->totalTime;
                } else {
                    end = *key;
                }
                prev = key - 5;
                num = p->elapsed - prev[0];
                den = end - prev[0];
                t = (f32)num / (f32)den;
                p->r = prev[1] + (key[1] - prev[1]) * t;
                p->g = prev[2] + (key[2] - prev[2]) * t;
                p->b = prev[3] + (key[3] - prev[3]) * t;
                p->alpha = prev[4] + (key[4] - prev[4]) * t;
            } else {
                t = (f32)p->elapsed / (f32)entry->totalTime;
                p->r = p->startR + (p->endR - p->startR) * t;
                p->g = p->startG + (p->endG - p->startG) * t;
                p->b = p->startB + (p->endB - p->startB) * t;
                p->alpha = p->startA + (p->endA - p->startA) * t;
            }
        }
        if (anim->colorNum == 0) {
            if (anim->flags & 0x8000) {
                gDPSetCombine(HmfSprGfxP++, 0xFF97FF, 0xFF2DFEFF);
            } else {
                gDPSetCombine(HmfSprGfxP++, 0x119623, 0xFF2FFFFF);
            }
            hmf->unk60->unk50 |= 0x10000;
            if (p->attr & 0x100) {
                gDPSetRenderMode(HmfSprGfxP++, 0x5041C8, 0);
            } else {
                gDPSetRenderMode(HmfSprGfxP++, 0x5049D8, 0);
            }
            gDPSetAlphaCompare(HmfSprGfxP++, G_AC_THRESHOLD);
            gDPSetBlendColor(HmfSprGfxP++, 0, 0, 0, 1);
            gDPSetPrimColor(HmfSprGfxP++, 0, 0, p->r, p->g, p->b, p->alpha);
        } else if (p->alpha == 0xFF) {
            if (p->attr & 0x100) {
                gDPSetRenderMode(HmfSprGfxP++, 0x553048, 0);
            } else {
                gDPSetRenderMode(HmfSprGfxP++, 0x553078, 0);
            }
            gDPSetCombine(HmfSprGfxP++, 0xFFFFFF, 0xFFFCF279);
        } else {
            hmf->unk60->unk50 |= 0x10000;
            gDPSetAlphaCompare(HmfSprGfxP++, G_AC_THRESHOLD);
            gDPSetBlendColor(HmfSprGfxP++, 0, 0, 0, 1);
            gDPSetPrimColor(HmfSprGfxP++, 0, 0, 0, 0, 0, p->alpha);
            if (p->attr & 0x100) {
                gDPSetRenderMode(HmfSprGfxP++, 0x5041C8, 0);
            } else {
                gDPSetRenderMode(HmfSprGfxP++, 0x5049D8, 0);
            }
            gDPSetCombine(HmfSprGfxP++, 0x121624, 0xFF2FFFFF);
        }
        gDPSetTextureFilter(HmfSprGfxP++, HmfSprFilterTbl[(p->attr & 0x18) >> 3]);
        gSPClearGeometryMode(HmfSprGfxP++, G_LIGHTING | G_CULL_BACK);
        gSPSetGeometryMode(HmfSprGfxP++, G_ZBUFFER);
        tex = &anim->images[entry->frames[p->frame].imageNo];
        w = tex->width;
        h = tex->height;
        if (anim->colorNum == 0) {
            gDPSetTextureLUT(HmfSprGfxP++, G_TT_NONE);
            if (anim->flags & 0x8000) {
                gDPLoadTextureBlock_4b(HmfSprGfxP++, tex->data, G_IM_FMT_I, w, h, 0, G_TX_CLAMP,
                                       G_TX_CLAMP, HMFSPR_TEX_MASK((s16)tex->width),
                                       HMFSPR_TEX_MASK((s16)tex->height), G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTextureBlock(HmfSprGfxP++, tex->data, G_IM_FMT_IA, G_IM_SIZ_8b, w, h, 0,
                                    G_TX_CLAMP, G_TX_CLAMP,
                                    HMFSPR_TEX_MASK((s16)tex->width), HMFSPR_TEX_MASK((s16)tex->height), G_TX_NOLOD,
                                    G_TX_NOLOD);
            }
        } else {
            gDPSetTextureLUT(HmfSprGfxP++, G_TT_RGBA16);
            if (anim->colorNum < 17) {
                gDPLoadTLUT_pal16(HmfSprGfxP++, 0, anim->palette);
                gDPLoadTextureBlock_4b(HmfSprGfxP++, tex->data, G_IM_FMT_CI, w, h, 0, G_TX_CLAMP,
                                       G_TX_CLAMP, HMFSPR_TEX_MASK((s16)tex->width),
                                       HMFSPR_TEX_MASK((s16)tex->height), G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTLUT_pal256(HmfSprGfxP++, anim->palette);
                gDPLoadTextureBlock(HmfSprGfxP++, tex->data, G_IM_FMT_CI, G_IM_SIZ_8b, w, h, 0,
                                    G_TX_CLAMP, G_TX_CLAMP,
                                    HMFSPR_TEX_MASK((s16)tex->width), HMFSPR_TEX_MASK((s16)tex->height), G_TX_NOLOD,
                                    G_TX_NOLOD);
            }
        }
        gSPVertex(HmfSprGfxP++, osVirtualToPhysical(HmfSprVtxP), 4, 0);
        gSP1Quadrangle(HmfSprGfxP++, 0, 1, 2, 3, 0);
        nh = -h;
        x = -tex->centerX;
        y = tex->centerY;
        HmfSprVtxP->v.ob[0] = x;
        HmfSprVtxP->v.ob[1] = y;
        HmfSprVtxP->v.ob[2] = 0;
        HmfSprVtxP->n.n[0] = HmfSprVtxP->n.n[1] = HmfSprVtxP->n.n[2] = -1;
        HmfSprVtxP->v.tc[0] = 0;
        HmfSprVtxP->v.tc[1] = 0;
        HmfSprVtxP->n.a = 255;
        HmfSprVtxP++;
        HmfSprVtxP->v.ob[0] = x;
        HmfSprVtxP->v.ob[1] = nh + y;
        HmfSprVtxP->v.ob[2] = 0;
        HmfSprVtxP->n.n[0] = HmfSprVtxP->n.n[1] = HmfSprVtxP->n.n[2] = -1;
        HmfSprVtxP->v.tc[0] = 0;
        HmfSprVtxP->v.tc[1] = (-nh - 1) << 5;
        HmfSprVtxP->n.a = 255;
        HmfSprVtxP++;
        HmfSprVtxP->v.ob[0] = w + x;
        HmfSprVtxP->v.ob[1] = nh + y;
        HmfSprVtxP->v.ob[2] = 0;
        HmfSprVtxP->n.n[0] = HmfSprVtxP->n.n[1] = HmfSprVtxP->n.n[2] = -1;
        HmfSprVtxP->v.tc[0] = (w - 1) << 5;
        HmfSprVtxP->v.tc[1] = (-nh - 1) << 5;
        HmfSprVtxP->n.a = 255;
        HmfSprVtxP++;
        HmfSprVtxP->v.ob[0] = w + x;
        HmfSprVtxP->v.ob[1] = y;
        HmfSprVtxP->v.ob[2] = 0;
        HmfSprVtxP->n.n[0] = HmfSprVtxP->n.n[1] = HmfSprVtxP->n.n[2] = -1;
        HmfSprVtxP->v.tc[0] = (w - 1) << 5;
        HmfSprVtxP->v.tc[1] = 0;
        HmfSprVtxP->n.a = 255;
        HmfSprVtxP++;
        gSPEndDisplayList(HmfSprGfxP++);
        if (!(p->attr & 1) && (HmfPauseF == 0 || (HmfModelData[p->modelNo].attr & 0x8000))) {
            for (j = 0; j < steps; j++) {
                p->time++;
                p->elapsed++;
                if (p->time >= entry->frames[p->frame].time) {
                    p->frame++;
                    p->time = 0;
                    if (entry->frameNum <= p->frame) {
                        if (p->attr & 4) {
                            p->attr |= 0x80;
                        }
                        if ((p->attr & 2) || entry->frames[p->frame - 1].time != -1) {
                            p->frame--;
                            p->elapsed--;
                            break;
                        }
                        p->frame = 0;
                        p->elapsed = 0;
                    }
                }
            }
        }
    }
}


// Delete an HmfSpr model.
void HmfSprKill(s32 spr) {
    if (HmfSprInitF != 0) {
        if (HmfSprData[spr].dataNo != 0xFFFF) {
            HuAnimDataRelease(HmfSprData[spr].dataNo);
        }
        Hu3DModelKill(HmfSprData[spr].modelNo);
        HmfSprData[spr].modelNo = -1;
    }
}

// Delete all HmfSpr models and free their memory.
void HmfSprClose(void) {
    s16 i;

    if (HmfSprInitF != 0) {
        for (i = 0; i < HmfSprMax; i++) {
            if (HmfSprData[i].modelNo != -1) {
                HuAnimDataRelease(HmfSprData[i].dataNo);
            }
        }
        HuMemDelayedFreeAllWithTag(30000);
        HmfSprInitF = 0;
    }
}

// Bake the model's current motion into matrices, one set every step frames.
HmfBakedMotion *Hu3DMotionBake(s16 modelId, s16 step) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Hu3DMotionInfo *motion = &Hu3DMotionData[HmfModelData[modelId].motionNo];
    HmfBakedMotion *bake = HuMemMemoryAllocPerm(sizeof(HmfBakedMotion));

    bake->unk08 = HuMemMemoryAllocPerm(((motion->unk02 + step) / step) * (s32)sizeof(Mtx) * hmf->unk16);
    bake->unk04 = HuMemMemoryAllocPerm(hmf->unk16 * sizeof(s16));
    bake->nodeNum = motion->unk02;
    bake->unk02 = step;
    Hu3DMotionBakeMain(modelId, step, bake, -1);
    return bake;
}

// Bake the motion for one named object only.
HmfBakedMotion *Hu3DMotionObjBake(s16 modelId, s16 step, s32 objName) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Hu3DMotionInfo *motion = &Hu3DMotionData[HmfModelData[modelId].motionNo];
    s32 objIdx = Hu3DObjIndexGet(hmf, objName);
    HmfBakedMotion *bake = HuMemMemoryAllocPerm(sizeof(HmfBakedMotion));

    bake->unk08 = HuMemMemoryAllocPerm((motion->unk02 + step) / step * sizeof(Mtx));
    bake->unk04 = HuMemMemoryAllocPerm(hmf->unk16 * sizeof(s16));
    bake->nodeNum = motion->unk02;
    bake->unk02 = step;
    Hu3DMotionBakeMain(modelId, step, bake, objIdx);
    return bake;
}

// Fill a baked table by stepping through the motion.
void Hu3DMotionBakeMain(s16 modelId, s16 step, HmfBakedMotion *bake, s16 objIdx) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Hu3DMotionInfo *motion = &Hu3DMotionData[HmfModelData[modelId].motionNo];
    s16 i;

    Hu3DMtxBakeBuf = bake->unk08;
    Hu3DMtxBakeIdx = bake->unk04;
    Hu3DMtxBakeNum = 0;
    guMtxIdentF(Hu3DMtxStack[0]);
    for (i = 0; i < motion->unk02; i += step) {
        Hu3DMotionExec(hmf, i, motion, 1);
        Hu3DMtxStackNo = 0;
        Hu3DNodeMtxWalk(hmf, 0, objIdx);
    }
}

// Get the matrix of one named object at one frame of the current motion.
void Hu3DMotionObjMtxGet(s16 modelId, s16 frame, s32 objName, void *out) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    s32 objIdx = Hu3DObjIndexGet(hmf, objName);
    Hu3DMotionInfo *motion = &Hu3DMotionData[HmfModelData[modelId].motionNo];
    s16 buf[4];

    Hu3DMtxBakeBuf = out;
    Hu3DMtxBakeIdx = buf;
    Hu3DMtxBakeNum = 0;
    guMtxIdentF(Hu3DMtxStack[0]);
    Hu3DMotionExec(hmf, frame, motion, 1);
    Hu3DMtxStackNo = 0;
    Hu3DNodeMtxWalk(hmf, 0, objIdx);
    if (Hu3DMtxBakeNum >= 2) {
        osSyncPrintf("Mtx Made Over\n");
    }
}

void Hu3DMtxCopy(f32 (*dst)[4], f32 (*src)[4]);
void HuMtxIdentF(Mtx *);
void Hu3DMtxRotApply(f32 mf[4][4], f32 x, f32 y, f32 z);
void Hu3DMtxScaleApply(f32 mf[4][4], f32 x, f32 y, f32 z);
void Hu3DMtxCat(const f32 a[4][4], const f32 b[4][4], f32 dst[4][4]);

// Walk the model's node tree and write the matrix of each object, or only of objIdx.
void Hu3DNodeMtxWalk(HmfData *hmf, s16 nodeIdx, s16 objIdx) {
    HmfNodeData *node = &hmf->unk80[nodeIdx];
    f32 mtx[4][4];
    s8 changed;
    s16 i;

    changed = 0;
    HuMtxIdentF((Mtx *)mtx);
    if (node->pos.x != 0.0f || node->pos.y != 0.0f || node->pos.z != 0.0f) {
        Hu3DMtxTransApply((Mtx *)mtx, node->pos.x, node->pos.y, node->pos.z);
        changed = 1;
    }
    if (node->rot.x != 0.0f || node->rot.y != 0.0f || node->rot.z != 0.0f) {
        Hu3DMtxRotApply(mtx, node->rot.x, node->rot.y, node->rot.z);
        changed = 1;
    }
    if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f) {
        Hu3DMtxScaleApply(mtx, node->scale.x, node->scale.y, node->scale.z);
        changed = 1;
    }
    if (changed) {
        Hu3DMtxStackNo++;
        Hu3DMtxCat(mtx, Hu3DMtxStack[Hu3DMtxStackNo - 1], Hu3DMtxStack[Hu3DMtxStackNo]);
    }
    for (i = 0; i < node->unk00; i++) {
        if (node->unk50[i] & 0x8000) {
            if (node->unk50[i] == -1) {
                if (Hu3DMtxBakeNum < hmf->unk16 & objIdx == -1) {
                    ((s16 *)Hu3DMtxBakeIdx)[Hu3DMtxBakeNum] = nodeIdx;
                    Hu3DMtxCopy((f32(*)[4])((Mtx *)Hu3DMtxBakeBuf + Hu3DMtxBakeNum++), Hu3DMtxStack[Hu3DMtxStackNo]);
                }
            } else {
                Hu3DNodeMtxWalk(hmf, node->unk50[i] & 0x7FFF, objIdx);
            }
        } else if (objIdx == -1 || objIdx == (node->unk50[i] & 0x7FFF)) {
            if (Hu3DMtxBakeNum < hmf->unk16) {
                ((s16 *)Hu3DMtxBakeIdx)[Hu3DMtxBakeNum] = nodeIdx;
            }
            Hu3DMtxCopy((f32(*)[4])((Mtx *)Hu3DMtxBakeBuf + Hu3DMtxBakeNum++), Hu3DMtxStack[Hu3DMtxStackNo]);
        }
    }
    if (changed) {
        Hu3DMtxStackNo--;
    }
}

void Hu3DMtxCopy(f32 (*dst)[4], f32 (*src)[4]);

// Pose a model from a baked table at the given frame, and stop its own motion.
void Hu3DMotionBakeSet(s16 modelId, HmfBakedMotion *bake, s16 frame) {
    HmfData *hmf;
    s16 i;
    s16 idx;

    if (frame >= bake->nodeNum) {
        frame = bake->nodeNum - 1;
    }
    if (frame < 0) {
        frame = 0;
    }
    hmf = HmfModelData[modelId].hmf;
    HmfModelData[modelId].motionNo = 0xFF;
    idx = hmf->unk16 * (frame / bake->unk02);
    Hu3DMtxBakeNum = 0;
    Hu3DMtxBakeBuf = (Mtx *)bake->unk08 + idx;
    for (i = 0; i < hmf->unk16; i++) {
        Hu3DMtxCopy(hmf->unk80[i].unk58, (f32(*)[4])((Mtx *)Hu3DMtxBakeBuf + ((s16 *)bake->unk04)[i]));
    }
}

typedef struct HmfBakedMtx {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 step;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ f32 (*mtx)[4][4];
} HmfBakedMtx;

void HuMtxIdentF(Mtx *);
void Hu3DMtxRotApply(f32 mf[4][4], f32 x, f32 y, f32 z);
void Hu3DMtxScaleApply(f32 mf[4][4], f32 x, f32 y, f32 z);

// Build a world matrix from the model's transform and one baked matrix.
void Hu3DMotionBakeMtxGet(s16 model, HmfBakedMtx *anim, Mtx *mtx, s16 frame) {
    HmfModel *m = &HmfModelData[model];

    if (frame >= anim->count) {
        frame = anim->count - 1;
    }
    if (frame < 0) {
        frame = 0;
    }
    HuMtxIdentF(mtx);
    if (m->pos.x != 0.0f || m->pos.y != 0.0f || m->pos.z != 0.0f) {
        Hu3DMtxTransApply(mtx, m->pos.x, m->pos.y, m->pos.z);
    }
    if (m->rot.x != 0.0f || m->rot.y != 0.0f || m->rot.z != 0.0f) {
        Hu3DMtxRotApply((f32(*)[4])mtx, m->rot.x, m->rot.y, m->rot.z);
    }
    if (m->scale.x != 1.0f || m->scale.y != 1.0f || m->scale.z != 1.0f) {
        Hu3DMtxScaleApply((f32(*)[4])mtx, m->scale.x, m->scale.y, m->scale.z);
    }
    guMtxCatF(anim->mtx[frame / anim->step], (f32(*)[4])mtx, (f32(*)[4])mtx);
}

typedef struct HmfBakedMotionView {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ void *unk04;
    /* 0x08 */ void *unk08;
} HmfBakedMotionView;

// Free a baked table.
void Hu3DMotionBakeKill(HmfBakedMotionView *bake) {
    HuMemMemoryFreePerm(bake->unk08);
    HuMemMemoryFreePerm(bake->unk04);
    HuMemMemoryFreePerm(bake);
}

// Make an object of the second model use an object of the first, both found by name.
// The two strcmp calls get the address of the pointer instead of the name (a bug in the original),
// so in practice only the name hash is compared.
void Hu3DModelObjReplace(s16 srcModelId, char *name1, s16 dstModelId, char *name2) {
    HmfData *src;
    HmfData *dst;
    s16 key;
    s16 key2;
    s16 i;
    s16 j;
    s16 k;
    s16 m;
    HmfHierNode *entry;
    HmfNodeData *node;

    src = HmfModelData[srcModelId].hmf;
    dst = HmfModelData[dstModelId].hmf;
    key = HmfStringHash(name1);
    for (i = 0; i < src->unk10; i++) {
        if (src->unk60[i].unk26 == key && strcmp(dst->unk60[i].unk00, (char *)&name1) != 0) {
            break;
        }
    }
    if (i == src->unk10) {
        osSyncPrintf("Can't find ObjName %s\n", name1);
        return;
    }
    key2 = HmfStringHash(name2);
    for (j = 0; j < dst->unk10; j++) {
        if (dst->unk60[j].unk26 == key2 && strcmp(dst->unk60[j].unk00, (char *)&name2) != 0) {
            break;
        }
    }
    if (j == dst->unk10) {
        osSyncPrintf("Can't find ObjName %s\n", name2);
        return;
    }
    if (dst->unk80 == (HmfNodeData *)-1) {
        for (k = 0; k < dst->unk64; k++) {
            entry = &dst->unk68[k];
            if (entry->unk00 == j) {
                entry->unk48 = src;
                entry->unk00 = i;
                return;
            }
        }
    } else {
        for (k = 0; k < dst->unk16; k++) {
            node = &dst->unk80[k];
            for (m = 0; m < node->unk00; m++) {
                if (node->unk50[m] == j) {
                    node->unk54 = src;
                    node->unk50[m] = i;
                    break;
                }
            }
        }
    }
}

extern u8 D_800D6A50_main[];
extern s16 D_800D4090_main[][3][7];

// Reset the character texture animation tables.
void HuCharTexAnimInit(void) {
    s16 i, j, k;

    for (i = 0; i < 6; i++) {
        D_800D6A50_main[i] = 0;
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 7; k++) {
                D_800D4090_main[i][j][k] = -1;
            }
        }
    }
    for (k = 0; k < 16; k++) {
        HuTexAnimCharSlot[k][0] = HuTexAnimCharSlot[k][1] = HuTexAnimCharSlot[k][2] = 0xFF;
    }
}

extern u8 HuCharTexAnimTbl[][3];
extern char *HuTexAnimNameTbl[];

// Load a character's texture animation (from data dataNum) onto a model.
s16 HuCharTexAnimLoad(s16 model, s16 variant, s16 chr, s32 dataNum) {
    void *data;
    s32 anim;
    u16 frame;

    if (HuTexAnimCharSlot[chr][variant] != 0xFF) {
        HmfAnimKill(HuTexAnimCharSlot[chr][variant]);
        HmfAnimKill(HuCharTexAnimTbl[chr][variant]);
    }
    data = DataRead(dataNum);
    anim = HmfAnimCreate(HmfModelData[model].hmf, data, 0, HuTexAnimNameTbl[chr + variant * 16]);
    HuCharTexAnimTbl[chr][variant] = anim;
    HmfAnimFlagSet((s16)anim, 1, 1);
    DataClose(data);
    frame = HmfAnimTbl[(s16)anim].dataNo;
    HuTexAnimCharSlot[chr][variant] = HmfAnimLink(HmfModelData[model].hmf, anim, 0, HuTexAnimNameTbl[chr + variant * 16]);
    Hu3DModelRemakeStatic(model);
    return frame;
}

// Start a character's texture animation at entry anim, or turn it off with -1.
void HuCharTexAnimStart(s16 modelId, s16 variant, s16 chr, s16 anim) {
    HmfAnimPlayer *p;

    if (HuTexAnimCharSlot[chr][variant] != 0xFF) {
        if (anim == -1) {
            HmfAnimHide(HmfModelData[modelId].hmf);
        } else {
            HmfAnimShow(HmfModelData[modelId].hmf);
            p = &HmfAnimTbl[HuTexAnimCharSlot[chr][variant]];
            p->dataNo = anim;
            p->bank = 0;
            p->flags = 0;
            p->time = 0;
            p->frame = 0;
        }
    }
}

// Set the position inside a character's texture animation.
void HuCharTexAnimTimeSet(s32 unused, s16 variant, s16 chr, s16 key, s16 time) {
    HmfAnimPlayer *p = &HmfAnimTbl[HuTexAnimCharSlot[chr][variant]];

    p->frame = key;
    p->time = time;
}

// Load sprite animation data. Returns its index.
s16 HuSprAnimDataLoad(s32 id) {
    void *data = DataRead(id);
    s16 animIdx = HuAnimDataRead(data);

    DataClose(data);
    return animIdx;
}

// Change flags of a character's texture animation.
void HuCharTexAnimAttrChange(s16 variant, s16 chr, u8 clearBits, u8 setBits) {
    HmfAnimFlagSet(HuTexAnimCharSlot[chr][variant], clearBits, setBits);
}

// Data id for a character file picked from a table by two indices.
void HuCharDataIdTableGet(s16 chr, s16 column, s16 row) {
    HuCharDataIdGet(chr, HuCharDataIdFileTbl[row * 3 + column]);
}

// Data id of file number fileNum for a character. Character 7 uses its own table.
s32 HuCharDataIdGet(s16 chr, s16 fileNum) {
    u16 value;

    if (chr == 7) {
        value = HuCharDataIdChr7Tbl[fileNum];
        return ((value & 0xFF00) << 8) | (value & 0xFF);
    }
    return HuCharDataDirTbl[chr] | fileNum;
}

// Translate a matrix in its local space.
void Hu3DMtxTransApply(Mtx *mtx, f32 x, f32 y, f32 z) {
    f32(*m)[4] = (f32(*)[4])mtx;

    m[3][0] = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    m[3][1] = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    m[3][2] = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
    m[3][3] = x * m[0][3] + y * m[1][3] + z * m[2][3] + m[3][3];
}

// Scale a matrix in its local space.
void Hu3DMtxScaleApply(f32 mf[4][4], f32 x, f32 y, f32 z) {
    s32 i;

    for (i = 0; i < 3; i++) {
        mf[0][i] = x * mf[0][i];
        mf[1][i] = y * mf[1][i];
        mf[2][i] = z * mf[2][i];
    }
}

// Rotate a matrix by x, y and z angles.
void Hu3DMtxRotApply(f32 m[4][4], f32 x, f32 y, f32 z) {
    f32 rot[3][3];
    f32 sx, cx;
    f32 sy, cy;
    f32 sz, cz;
    f32 n00, n01, n02, n10, n11, n12;

    sincosdf(x, &sx, &cx);
    if (x == y) {
        sy = sx;
        cy = cx;
    } else {
        sincosdf(y, &sy, &cy);
    }
    if (x == z) {
        sz = sx;
        cz = cx;
    } else if (y == z) {
        sz = sy;
        cz = cy;
    } else {
        sincosdf(z, &sz, &cz);
    }
    rot[0][0] = cy * cz;
    rot[0][1] = cy * sz;
    rot[0][2] = -sy;
    rot[1][0] = sx * sy * cz - cx * sz;
    rot[1][1] = sx * sy * sz + cx * cz;
    rot[1][2] = sx * cy;
    rot[2][0] = cx * sy * cz + sx * sz;
    rot[2][1] = cx * sy * sz - sx * cz;
    rot[2][2] = cx * cy;
    n00 = rot[0][0] * m[0][0] + rot[0][1] * m[1][0] + rot[0][2] * m[2][0];
    n01 = rot[0][0] * m[0][1] + rot[0][1] * m[1][1] + rot[0][2] * m[2][1];
    n02 = rot[0][0] * m[0][2] + rot[0][1] * m[1][2] + rot[0][2] * m[2][2];
    n10 = rot[1][0] * m[0][0] + rot[1][1] * m[1][0] + rot[1][2] * m[2][0];
    n11 = rot[1][0] * m[0][1] + rot[1][1] * m[1][1] + rot[1][2] * m[2][1];
    n12 = rot[1][0] * m[0][2] + rot[1][1] * m[1][2] + rot[1][2] * m[2][2];
    m[2][0] = rot[2][0] * m[0][0] + rot[2][1] * m[1][0] + rot[2][2] * m[2][0];
    m[2][1] = rot[2][0] * m[0][1] + rot[2][1] * m[1][1] + rot[2][2] * m[2][1];
    m[2][2] = rot[2][0] * m[0][2] + rot[2][1] * m[1][2] + rot[2][2] * m[2][2];
    m[0][0] = n00;
    m[0][1] = n01;
    m[0][2] = n02;
    m[1][0] = n10;
    m[1][1] = n11;
    m[1][2] = n12;
}

// dst = a * b, with a shortcut when a is affine.
void Hu3DMtxCat(const f32 a[4][4], const f32 b[4][4], f32 dst[4][4]) {
    s32 i;

    if (a[0][3] != 0.0f || a[1][3] != 0.0f || a[2][3] != 0.0f || a[3][3] != 1.0f) {
        for (i = 0; i < 4; i++) {
            dst[i][0] = a[i][0] * b[0][0] + a[i][1] * b[1][0] + a[i][2] * b[2][0] + a[i][3] * b[3][0];
            dst[i][1] = a[i][0] * b[0][1] + a[i][1] * b[1][1] + a[i][2] * b[2][1] + a[i][3] * b[3][1];
            dst[i][2] = a[i][0] * b[0][2] + a[i][1] * b[1][2] + a[i][2] * b[2][2] + a[i][3] * b[3][2];
            dst[i][3] = a[i][0] * b[0][3] + a[i][1] * b[1][3] + a[i][2] * b[2][3] + a[i][3] * b[3][3];
        }
    } else {
        for (i = 0; i < 3; i++) {
            dst[i][0] = a[i][0] * b[0][0] + a[i][1] * b[1][0] + a[i][2] * b[2][0];
            dst[i][1] = a[i][0] * b[0][1] + a[i][1] * b[1][1] + a[i][2] * b[2][1];
            dst[i][2] = a[i][0] * b[0][2] + a[i][1] * b[1][2] + a[i][2] * b[2][2];
            dst[i][3] = a[i][0] * b[0][3] + a[i][1] * b[1][3] + a[i][2] * b[2][3];
        }
        dst[3][0] = a[3][0] * b[0][0] + a[3][1] * b[1][0] + a[3][2] * b[2][0] + b[3][0];
        dst[3][1] = a[3][0] * b[0][1] + a[3][1] * b[1][1] + a[3][2] * b[2][1] + b[3][1];
        dst[3][2] = a[3][0] * b[0][2] + a[3][1] * b[1][2] + a[3][2] * b[2][2] + b[3][2];
        dst[3][3] = a[3][0] * b[0][3] + a[3][1] * b[1][3] + a[3][2] * b[2][3] + b[3][3];
    }
}

// Invert the 3x3 part of a matrix. Returns 0 if it has no inverse.
s16 Hu3DMtxInverse33(f32 (*src)[4], f32 (*dst)[4]) {
    f32 c00, c10, c20;
    f32 det;

    c00 = src[1][1] * src[2][2] - src[1][2] * src[2][1];
    c10 = src[1][2] * src[2][0] - src[1][0] * src[2][2];
    c20 = src[1][0] * src[2][1] - src[1][1] * src[2][0];
    det = c00 * src[0][0] + c10 * src[0][1] + c20 * src[0][2];
    if (det == 0.0f) {
        return 0;
    }
    det = 1.0f / det;
    dst[0][0] = c00 * det;
    dst[1][0] = c10 * det;
    dst[2][0] = c20 * det;
    dst[0][1] = (src[0][2] * src[2][1] - src[0][1] * src[2][2]) * det;
    dst[0][2] = (src[0][1] * src[1][2] - src[0][2] * src[1][1]) * det;
    dst[1][1] = (src[0][0] * src[2][2] - src[0][2] * src[2][0]) * det;
    dst[1][2] = (src[0][2] * src[1][0] - src[0][0] * src[1][2]) * det;
    dst[2][1] = (src[0][1] * src[2][0] - src[0][0] * src[2][1]) * det;
    dst[2][2] = (src[0][0] * src[1][1] - src[0][1] * src[1][0]) * det;
    dst[0][3] = dst[1][3] = dst[2][3] = dst[3][0] = dst[3][1] = dst[3][2] = 0.0f;
    dst[3][3] = 1.0f;
    return 1;
}

// Cancel a matrix's rotation and scale, leaving its translation.
// Gives the identity and returns 0 if that part has no inverse.
s32 Hu3DMtxRotCancel(s32 src, f32 dst[4][4]) {
    f32 mtx[4][4];
    s32 ret;

    if (Hu3DMtxInverse33(src, mtx)) {
        guMtxCatF(mtx, src, dst);
        ret = 1;
    } else {
        guMtxIdentF(dst);
        ret = 0;
    }
    return ret;
}

// Rotate a matrix about its Y axis.
void Hu3DMtxRotYApply(Mtx *mtx, f32 angle) {
    f32(*m)[4];
    f32 tmp[3];
    f32 s;
    f32 c;
    s32 i;

    s = sindf(angle);
    c = cosdf(angle);
    m = (f32(*)[4])mtx;
    for (i = 0; i < 3; i++) {
        tmp[i] = m[0][i];
    }
    for (i = 0; i < 3; i++) {
        m[0][i] = c * tmp[i] - s * m[2][i];
        m[2][i] = s * tmp[i] + c * m[2][i];
    }
}

// Rotate a matrix by three angles, in a different order from Hu3DMtxRotApply.
void Hu3DMtxRotApplyZXY(f32 mtx[4][4], f32 x, f32 y, f32 z) {
    f32 tmp[4][4];
    f32 sx, cx;
    f32 sy, cy;
    f32 sz, cz;
    f32 a, b, c;

    sincosdf(x, &sx, &cx);
    sincosdf(y, &sy, &cy);
    sincosdf(z, &sz, &cz);
    tmp[0][0] = mtx[0][0];
    tmp[0][1] = mtx[0][1];
    tmp[0][2] = mtx[0][2];
    tmp[0][3] = mtx[0][3];
    tmp[1][0] = mtx[1][0];
    tmp[1][1] = mtx[1][1];
    tmp[1][2] = mtx[1][2];
    tmp[1][3] = mtx[1][3];
    tmp[2][0] = mtx[2][0];
    tmp[2][1] = mtx[2][1];
    tmp[2][2] = mtx[2][2];
    tmp[2][3] = mtx[2][3];
    a = cx * sz;
    b = -cz * sy + cy * sx * sz;
    c = cy * cz + sx * sy * sz;
    mtx[0][0] = a * tmp[1][0] + b * tmp[2][0] + c * tmp[0][0];
    mtx[0][1] = a * tmp[1][1] + b * tmp[2][1] + c * tmp[0][1];
    mtx[0][2] = a * tmp[1][2] + b * tmp[2][2] + c * tmp[0][2];
    mtx[0][3] = a * tmp[1][3] + b * tmp[2][3] + c * tmp[0][3];
    a = cx * cz;
    b = cz * sx * sy - cy * sz;
    c = cy * cz * sx + sy * sz;
    mtx[1][0] = a * tmp[1][0] + b * tmp[0][0] + tmp[2][0] * c;
    mtx[1][1] = a * tmp[1][1] + b * tmp[0][1] + tmp[2][1] * c;
    mtx[1][2] = a * tmp[1][2] + b * tmp[0][2] + tmp[2][2] * c;
    mtx[1][3] = a * tmp[1][3] + b * tmp[0][3] + tmp[2][3] * c;
    a = cx * cy;
    b = cx * sy;
    mtx[2][0] = a * tmp[2][0] - tmp[1][0] * sx + b * tmp[0][0];
    mtx[2][1] = a * tmp[2][1] - tmp[1][1] * sx + b * tmp[0][1];
    mtx[2][2] = a * tmp[2][2] - tmp[1][2] * sx + b * tmp[0][2];
    mtx[2][3] = a * tmp[2][3] - tmp[1][3] * sx + b * tmp[0][3];
}

// Build a rotation matrix from three angles.
void Hu3DMtxRotMake(f32 mtx[4][4], f32 x, f32 y, f32 z) {
    f32 sx, cx;
    f32 sy, cy;
    f32 sz, cz;

    sincosdf(x, &sx, &cx);
    sincosdf(y, &sy, &cy);
    sincosdf(z, &sz, &cz);
    mtx[0][0] = cy * cz + sx * sy * sz;
    mtx[1][0] = -cx * sz;
    mtx[2][0] = cz * sy + cy * sx * sz;
    mtx[0][1] = cz * sx * sy + cy * sz;
    mtx[1][1] = cx * cz;
    mtx[2][1] = -cy * cz * sx + sy * sz;
    mtx[0][2] = -cx * sy;
    mtx[1][2] = sx;
    mtx[2][2] = cx * cy;
    mtx[0][3] = mtx[1][3] = mtx[2][3] = 0.0f;
    mtx[3][0] = mtx[3][1] = mtx[3][2] = 0.0f;
    mtx[3][3] = 1.0f;
}

// Smooth curve through values v at times t: value at time x, between t[1] and t[2].
f32 HuCurveInterp(f32 *v, f32 *t, f32 x) {
    f32 d[2];
    f32 tm;
    f32 dd;
    f32 m;
    f32 u;
    f32 a;
    f32 dt;
    f32 ym;
    f32 km;
    f32 s;
    f32 e;
    f32 y0;
    f32 y1;
    f32 k0;
    f32 k1;
    f32 dk;
    s32 i;
    s32 flag;
    if (v[0] == v[1] && v[0] == v[2] && v[0] == v[3]) {
        return v[0];
    }
    for (i = 1; i < 3; i++) {
        d[i - 1] = ((v[i] - v[i - 1]) / (t[i] - t[i - 1]) + (v[i + 1] - v[i]) / (t[i + 1] - t[i])) * 0.5f;
    }
    flag = 0;
    tm = (t[2] + t[1]) * 0.5f;
    dd = d[1] - d[0];
    if (dd != 0.0f) {
        m = (d[1] * t[2] - d[0] * t[1] - (v[2] - v[1])) / dd;
        if (t[1] <= m && m <= t[2]) {
            flag = 1;
        }
    }
    if (flag == 1) {
        u = tm - t[1];
        a = (v[2] - v[1]) / (t[2] - t[1]) - (d[1] - d[0]) / 2.0f;
        ym = (d[1] - d[0]) / ((t[2] - t[1]) * 2) * u * u + a * u + v[1];
        km = (d[1] - d[0]) / (t[2] - t[1]) * u + a;
    } else {
        u = tm - t[1];
        ym = (v[2] + v[1]) * (u / (t[2] - t[1]));
        km = (v[2] - v[1]) * 2 / (t[2] - t[1]) - (d[1] + d[0]) * (u / (t[2] - t[1]));
    }
    if (x < tm) {
        e = tm;
        s = t[1];
        y0 = v[1];
        y1 = ym;
        k0 = d[0];
        k1 = km;
    } else {
        s = tm;
        y0 = ym;
        k0 = km;
        e = t[2];
        y1 = v[2];
        k1 = d[1];
    }
    dk = k1 - k0;
    dt = e - s;
    return dk / (dt * 2) * (x - s) * (x - s) + ((y1 - y0) / dt - dk / 2.0f) * (x - s) + y0;
}

// Determinant of a 3x3 matrix.
f32 Hu3DMtxDeterminant33(f32 *m) {
    f32 m3 = m[3];
    f32 m4 = m[4];
    f32 m5 = m[5];
    f32 m6 = m[6];
    f32 m7 = m[7];
    f32 m8 = m[8];

    return (m4 * m8 - m5 * m7) * m[0] + (m5 * m6 - m3 * m8) * m[1] + (m3 * m7 - m4 * m6) * m[2];
}

// Copy a 4x4 matrix without one row and column.
void Hu3DMtxSubMatrix(f32 (*m)[4], s32 row, s32 col, f32 (*dst)[3]) {
    s32 i;
    s32 j;
    s32 di;
    s32 dj;

    di = 0;
    for (i = 0; i < 4; i++) {
        if (i == row) {
            continue;
        }
        dj = 0;
        for (j = 0; j < 4; j++) {
            if (j == col) {
                continue;
            }
            dst[di][dj] = m[i][j];
            dj++;
        }
        di++;
    }
}

// Minor of a 4x4 matrix.
f32 Hu3DMtxMinor(f32 (*m)[4], s32 row, s32 col) {
    f32 sub[3][3];

    Hu3DMtxSubMatrix(m, row, col, sub);
    return Hu3DMtxDeterminant33((f32 *)sub);
}

// Determinant of a 4x4 matrix.
f32 Hu3DMtxDeterminant(f32 (*m)[4]) {
    f32 sum = 0.0f;
    s32 sign;
    s32 i;

    for (i = 0; i < 4; i++) {
        sign = (i - i / 2 * 2) ? -1 : 1;
        sum += Hu3DMtxMinor(m, 0, i) * m[0][i] * sign;
    }
    return sum;
}

// Invert a 4x4 matrix. Returns 0 if it has no inverse.
s32 Hu3DMtxInverse(f32 (*src)[4], f32 (*dst)[4]) {
    f32 det;
    s32 sign;
    s32 i;
    s32 j;

    det = Hu3DMtxDeterminant(src);
    if (det == 0.0f) {
        return 0;
    }
    det = 1.0f / det;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            sign = ((i + j) - (i + j) / 2 * 2) ? -1 : 1;
            dst[j][i] = Hu3DMtxMinor(src, i, j) * det * sign;
        }
    }
    return 1;
}

const char HuCharStr_c161n_0_DEF[] = "c161n_0_DEF";

const char HuCharStr_c301l_0_DEF[] = "c301l_0_DEF";

const char HuCharStr_c300l_0_DEF[] = "c300l_0_DEF";

const char HuCharStr_c005l_0_DEF[] = "c005l_0_DEF";

const char HuCharStr_c004l_0_DEF[] = "c004l_0_DEF";

const char HuCharStr_c003l_0_DEF[] = "c003l_0_DEF";

const char HuCharStr_c002l_0_DEF[] = "c002l_0_DEF";

const char HuCharStr_c001l_0_DEF[] = "c001l_0_DEF";

const char HuCharStr_c000l_0_DEF[] = "c000l_0_DEF";

const char HuCharStr_c204n_0_DEF[] = "c204n_0_DEF";

const char HuCharStr_c166n_0_DEF[] = "c166n_0_DEF";

const char HuCharStr_c164m_0_DEF[] = "c164m_0_DEF";

const char HuCharStr_c162n_0_DEF[] = "c162n_0_DEF";

const char HuCharStr_c161s_0_DEF[] = "c161s_0_DEF";

const char HuCharStr_c160n_0_DEF[] = "c160n_0_DEF";

const char HuCharStr_c103m_0_DEF[] = "c103m_0_DEF";

const char HuCharStr_c301n_0_DEF[] = "c301n_0_DEF";

const char HuCharStr_c300n_0_DEF[] = "c300n_0_DEF";

const char HuCharStr_c005n_0_DEF[] = "c005n_0_DEF";

const char HuCharStr_c004n_0_DEF[] = "c004n_0_DEF";

const char HuCharStr_c003n_0_DEF[] = "c003n_0_DEF";

const char HuCharStr_c002n_0_DEF[] = "c002n_0_DEF";

const char HuCharStr_c001n_0_DEF[] = "c001n_0_DEF";

const char HuCharStr_c000n_0_DEF[] = "c000n_0_DEF";
