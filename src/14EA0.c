#include "common.h"

// Four related things live here:
//  1. HmfSpr models: flat animated sprites placed in the 3D world (D_800CBB60_main).
//  2. Baking a motion into a table of matrices and playing it back.
//  3. Texture animations on character models (D_800D20B8_main[chr][variant]).
//  4. Matrix and curve math. Angles are in degrees.
//
// HmfSpr flags (unk10): 1 paused, 2 stop on the last frame, 4 hide when finished,
// 0x18 texture filter, 0x40 color fade, 0x80 hide at the next update, 0x100 no depth compare.
// An animation loops when its last frame has duration -1 and flag 2 is clear.

extern u8 D_800D20B8_main[][3];
extern s16 D_800A06FC_main[];
extern s32 D_800A0728_main[];
extern u16 D_800A0748_main[];
s16 Hu3DMtxInverse33(f32 (*)[4], f32 (*)[4]);
void func_8007DE20_main(f32 (*)[4], s32, f32 (*)[4]);
void HmfAnimFlagSet(s16, u8, u8);

void Hu3DMtxSubMatrix(f32 (*)[4], s32, s32, f32 (*)[3]);
f32 Hu3DMtxDeterminant33(f32 *);

typedef struct UnkStruct_800CBB60 {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ u8 unk17;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 unk19;
    /* 0x1A */ u8 unk1A;
    /* 0x1B */ u8 unk1B;
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ char unk1E[2];
    /* 0x20 */ s32 unk20;
} UnkStruct_800CBB60; // size: 0x24

extern UnkStruct_800CBB60 *D_800CBB60_main;
extern u8 D_800A0620_main;
extern u16 D_800CDD4E_main;
void HmfSprAttrChange(s16, s32, s32);

typedef struct UnkStruct_800D1714 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ char unk8[2];
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
} UnkStruct_800D1714; // size: 0xC

extern UnkStruct_800D1714 *HmfAnimTbl;
void HmfAnimHide(HmfData *);
void HmfAnimShow(HmfData *);

typedef struct UnkStruct_80016784 {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ void *unk04;
    /* 0x08 */ void *unk08;
} UnkStruct_80016784; // size: 0xC

extern void *D_800D1358_main;
extern void *D_800D04B4_main;
extern s16 D_800CD1B0_main;
extern f32 D_800D5A00_main[][4][4];
extern s16 D_800D138A_main;
void Hu3DMotionExec(HmfData *, f32, D_800CCF58_main_Struct *, s32);
void Hu3DNodeMtxWalk(HmfData *, s16, s16);
void Hu3DMotionBakeMain(s16, s16, UnkStruct_80016784 *, s16);
s32 Hu3DObjIndexGet(HmfData *, s32);

extern u8 D_800D1FF0_main;
extern void *D_800CC080_main[];
void HmfSprBufferSet(void);

// Allocate room for count HmfSpr models and their vertex and display list buffers.
void HmfSprInit(s32 max) {
    s16 count = max;
    s16 i;

    D_800CDD4E_main = count;
    for (i = 0; i < D_800D1FF0_main; i++) {
        D_800CC080_main[i] = HuMemAllocTag(count * 128, 30000);
        ((void **)&D_800D1360)[i] = HuMemAllocTag(count * 256, 30000);
    }
    D_800CBB60_main = HuMemAllocTag(count * sizeof(UnkStruct_800CBB60), 30000);
    for (i = 0; i < count; i++) {
        D_800CBB60_main[i].unk00 = -1;
    }
    D_800A0620_main = 1;
    HmfSprBufferSet();
}

extern u8 D_800D2008_main;
extern void *D_800CC080_main[];
extern Vtx *D_800CDD54_main;
extern Gfx *D_800D1F30_main;

// Point at this frame's vertex and display list buffers.
void HmfSprBufferSet(void) {
    if (D_800A0620_main != 0) {
        D_800CDD54_main = D_800CC080_main[D_800D2008_main];
        D_800D1F30_main = ((void **)&D_800D1360)[D_800D2008_main];
    }
}

typedef struct UnkStruct_800D408C_Frame {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ char unk7;
} UnkStruct_800D408C_Frame; // size: 0x8

typedef struct UnkStruct_800D408C_Entry {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ UnkStruct_800D408C_Frame *unk4;
} UnkStruct_800D408C_Entry; // size: 0x8

typedef struct UnkStruct_800D408C_Tex {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0C */ void *unkC;
    /* 0x10 */ void *unk10;
} UnkStruct_800D408C_Tex; // size: 0x14

typedef struct UnkStruct_800D408C {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ u16 unk08;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ UnkStruct_800D408C_Tex *unk0C;
    /* 0x10 */ UnkStruct_800D408C_Entry *unk10;
    /* 0x14 */ void *unk14;
} UnkStruct_800D408C; // size: 0x18

extern UnkStruct_800D408C *HuAnimDataTbl;

s16 HuAnimDataRead(void *);

// Make an HmfSpr model from sprite animation data (-1 for none). Returns 0xFFFF on failure.
s32 HmfSprModelCreate(void *data, s32 model, u16 attr) {
    s16 i;
    s16 index;

    for (i = 0; i < D_800CDD4E_main; i++) {
        if (D_800CBB60_main[i].unk00 == -1) {
            break;
        }
    }
    if (i == D_800CDD4E_main) {
        return 0xFFFF;
    }
    index = Hu3DDisplayListModelCreate(model, NULL, 4);
    if (index == -1) {
        return 0xFFFF;
    }
    D_800CBB60_main[i].unk00 = index;
    if (data != (void *)-1) {
        index = HuAnimDataRead(data);
        HuAnimDataTbl[index].unk08 = 1;
        if (index == -1) {
            Hu3DModelKill(D_800CBB60_main[i].unk00);
            D_800CBB60_main[i].unk00 = -1;
        }
    } else {
        index = -1;
    }
    D_800CBB60_main[i].unk02 = index;
    D_800CBB60_main[i].unk10 = attr;
    D_800CBB60_main[i].unk12 = D_800CBB60_main[i].unk13 = D_800CBB60_main[i].unk14 = D_800CBB60_main[i].unk15 = 0xFF;
    D_800CBB60_main[i].unk08 = D_800CBB60_main[i].unk0A = 0;
    D_800CBB60_main[i].unk06 = D_800CBB60_main[i].unk04 = 0;
    D_800CBB60_main[i].unk20 = 0;
    return (u16)i;
}

// Make a second HmfSpr model that shares another's animation.
u16 HmfSprModelLink(s16 spr, u16 flags) {
    s16 id = HmfSprModelCreate((void *)-1, HmfModelData[D_800CBB60_main[spr].unk00].unk18, flags);

    D_800CBB60_main[id].unk02 = D_800CBB60_main[spr].unk02;
    HuAnimDataTbl[(s16)D_800CBB60_main[id].unk02].unk08++;
    return id;
}

// Clear then set flags of an HmfSpr model.
void HmfSprAttrChange(s16 spr, s32 clearBits, s32 setBits) {
    UnkStruct_800CBB60 *p = &D_800CBB60_main[spr];

    p->unk10 = setBits | (p->unk10 & ~clearBits);
}

// Set the current frame.
void HmfSprFrameSet(s16 spr, s16 frame) {
    D_800CBB60_main[spr].unk04 = frame;
}

// Switch to another animation, from its first frame.
void HmfSprAnimSet(s16 spr, s16 anim) {
    D_800CBB60_main[spr].unk06 = anim;
    D_800CBB60_main[spr].unk04 = 0;
    D_800CBB60_main[spr].unk08 = 0;
}

// Current frame.
u16 HmfSprFrameGet(s16 spr) {
    return D_800CBB60_main[spr].unk04;
}

// Set opacity (0xFF is solid).
void HmfSprAlphaSet(s16 spr, u8 alpha) {
    s32 flag;

    if (spr != -1) {
        D_800CBB60_main[spr].unk12 = alpha;
        flag = (alpha != 0xFF) ? 0x10000 : 0;
        Hu3DModelObjAllAttrChange(D_800CBB60_main[spr].unk00, 0x10000, flag);
    }
}

// Set the color used by intensity images.
void HmfSprColorSet(s16 spr, s32 r, s32 g, s32 b) {
    if (spr != -1) {
        D_800CBB60_main[spr].unk13 = r;
        D_800CBB60_main[spr].unk14 = g;
        D_800CBB60_main[spr].unk15 = b;
    }
}

// Restart the animation and show the model.
void HmfSprRestart(s16 spr) {
    UnkStruct_800CBB60 *p = &D_800CBB60_main[spr];

    p->unk0A = 0;
    p->unk04 = 0;
    p->unk10 &= 0xFF7F;
    Hu3DModelAttrChange(p->unk00, 4, 0);
}

// Fade from one color and opacity to another over the length of the animation.
void HmfSprColorFadeSet(s16 spr, u8 r0, u8 g0, u8 b0, u8 a0, u8 r1, u8 g1, u8 b1, u8 a1) {
    if (spr != -1) {
        HmfSprAttrChange(spr, 0x40, 0x40);
        D_800CBB60_main[spr].unk16 = r0;
        D_800CBB60_main[spr].unk17 = g0;
        D_800CBB60_main[spr].unk18 = b0;
        D_800CBB60_main[spr].unk19 = a0;
        D_800CBB60_main[spr].unk1A = r1;
        D_800CBB60_main[spr].unk1B = g1;
        D_800CBB60_main[spr].unk1C = b1;
        D_800CBB60_main[spr].unk1D = a1;
    }
}

// Drive color and opacity from a table of (time, r, g, b, a) bytes, ended by 0xFF.
void HmfSprColorKeySet(s16 spr, s32 table) {
    if (spr != -1) {
        HmfSprAttrChange(spr, 0x40, 0x40);
        D_800CBB60_main[spr].unk20 = table;
        D_800CBB60_main[spr].unk0E = 0;
        D_800CBB60_main[spr].unk0C = 0;
    }
}

extern s16 D_800A0624_main[];
extern s8 HmfPauseF;
#define HMFSPR_TEX_MASK(n) ((n) < 3 ? 1 : (n) < 5 ? 2 : (n) < 9 ? 3 : (n) < 17 ? 4 : (n) < 33 ? 5 : (n) < 65 ? 6 : (n) < 129 ? 7 : (n) < 257 ? 8 : 9)

// Each frame: build the display list and quad of every HmfSpr model and advance it.
void HmfSprExec(s32 steps) {
    s16 i;
    s16 j;
    UnkStruct_800CBB60 *p;
    HmfData *hmf;
    UnkStruct_800D408C *anim;
    UnkStruct_800D408C_Entry *entry;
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

    if (D_800A0620_main == 0) {
        return;
    }
    for (i = 0; i < D_800CDD4E_main; i++) {
        if (D_800CBB60_main[i].unk00 == -1) {
            continue;
        }
        p = &D_800CBB60_main[i];
        if (HmfModelData[p->unk00].unk18 & 4) {
            continue;
        }
        if (p->unk02 == 0xFFFF) {
            continue;
        }
        if (p->unk10 & 0x80) {
            Hu3DModelAttrChange(p->unk00, 4, 4);
            p->unk10 &= 0xFF7F;
            continue;
        }
        hmf = HmfModelData[p->unk00].hmf;
        *hmf->unk3C->unk00 = D_800D1F30_main;
        anim = &HuAnimDataTbl[p->unk02];
        entry = &anim->unk10[p->unk06];
        gDPSetCycleType(D_800D1F30_main++, G_CYC_1CYCLE);
        if (p->unk10 & 0x40) {
            if (p->unk20 != 0) {
                key = (u8 *)p->unk20;
                for (; *key != 0xFF; key += 5) {
                    if (p->unk0A < *key) {
                        break;
                    }
                }
                if (*key == 0xFF) {
                    end = entry->unk2;
                } else {
                    end = *key;
                }
                prev = key - 5;
                num = p->unk0A - prev[0];
                den = end - prev[0];
                t = (f32)num / (f32)den;
                p->unk13 = prev[1] + (key[1] - prev[1]) * t;
                p->unk14 = prev[2] + (key[2] - prev[2]) * t;
                p->unk15 = prev[3] + (key[3] - prev[3]) * t;
                p->unk12 = prev[4] + (key[4] - prev[4]) * t;
            } else {
                t = (f32)p->unk0A / (f32)entry->unk2;
                p->unk13 = p->unk16 + (p->unk1A - p->unk16) * t;
                p->unk14 = p->unk17 + (p->unk1B - p->unk17) * t;
                p->unk15 = p->unk18 + (p->unk1C - p->unk18) * t;
                p->unk12 = p->unk19 + (p->unk1D - p->unk19) * t;
            }
        }
        if (anim->unk04 == 0) {
            if (anim->unk06 & 0x8000) {
                gDPSetCombine(D_800D1F30_main++, 0xFF97FF, 0xFF2DFEFF);
            } else {
                gDPSetCombine(D_800D1F30_main++, 0x119623, 0xFF2FFFFF);
            }
            hmf->unk60->unk50 |= 0x10000;
            if (p->unk10 & 0x100) {
                gDPSetRenderMode(D_800D1F30_main++, 0x5041C8, 0);
            } else {
                gDPSetRenderMode(D_800D1F30_main++, 0x5049D8, 0);
            }
            gDPSetAlphaCompare(D_800D1F30_main++, G_AC_THRESHOLD);
            gDPSetBlendColor(D_800D1F30_main++, 0, 0, 0, 1);
            gDPSetPrimColor(D_800D1F30_main++, 0, 0, p->unk13, p->unk14, p->unk15, p->unk12);
        } else if (p->unk12 == 0xFF) {
            if (p->unk10 & 0x100) {
                gDPSetRenderMode(D_800D1F30_main++, 0x553048, 0);
            } else {
                gDPSetRenderMode(D_800D1F30_main++, 0x553078, 0);
            }
            gDPSetCombine(D_800D1F30_main++, 0xFFFFFF, 0xFFFCF279);
        } else {
            hmf->unk60->unk50 |= 0x10000;
            gDPSetAlphaCompare(D_800D1F30_main++, G_AC_THRESHOLD);
            gDPSetBlendColor(D_800D1F30_main++, 0, 0, 0, 1);
            gDPSetPrimColor(D_800D1F30_main++, 0, 0, 0, 0, 0, p->unk12);
            if (p->unk10 & 0x100) {
                gDPSetRenderMode(D_800D1F30_main++, 0x5041C8, 0);
            } else {
                gDPSetRenderMode(D_800D1F30_main++, 0x5049D8, 0);
            }
            gDPSetCombine(D_800D1F30_main++, 0x121624, 0xFF2FFFFF);
        }
        gDPSetTextureFilter(D_800D1F30_main++, D_800A0624_main[(p->unk10 & 0x18) >> 3]);
        gSPClearGeometryMode(D_800D1F30_main++, G_LIGHTING | G_CULL_BACK);
        gSPSetGeometryMode(D_800D1F30_main++, G_ZBUFFER);
        tex = &anim->unk0C[entry->unk4[p->unk04].unk0];
        w = tex->unk0;
        h = tex->unk2;
        if (anim->unk04 == 0) {
            gDPSetTextureLUT(D_800D1F30_main++, G_TT_NONE);
            if (anim->unk06 & 0x8000) {
                gDPLoadTextureBlock_4b(D_800D1F30_main++, tex->unk10, G_IM_FMT_I, w, h, 0, G_TX_CLAMP,
                                       G_TX_CLAMP, HMFSPR_TEX_MASK((s16)tex->unk0),
                                       HMFSPR_TEX_MASK((s16)tex->unk2), G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTextureBlock(D_800D1F30_main++, tex->unk10, G_IM_FMT_IA, G_IM_SIZ_8b, w, h, 0,
                                    G_TX_CLAMP, G_TX_CLAMP,
                                    HMFSPR_TEX_MASK((s16)tex->unk0), HMFSPR_TEX_MASK((s16)tex->unk2), G_TX_NOLOD,
                                    G_TX_NOLOD);
            }
        } else {
            gDPSetTextureLUT(D_800D1F30_main++, G_TT_RGBA16);
            if (anim->unk04 < 17) {
                gDPLoadTLUT_pal16(D_800D1F30_main++, 0, anim->unk14);
                gDPLoadTextureBlock_4b(D_800D1F30_main++, tex->unk10, G_IM_FMT_CI, w, h, 0, G_TX_CLAMP,
                                       G_TX_CLAMP, HMFSPR_TEX_MASK((s16)tex->unk0),
                                       HMFSPR_TEX_MASK((s16)tex->unk2), G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTLUT_pal256(D_800D1F30_main++, anim->unk14);
                gDPLoadTextureBlock(D_800D1F30_main++, tex->unk10, G_IM_FMT_CI, G_IM_SIZ_8b, w, h, 0,
                                    G_TX_CLAMP, G_TX_CLAMP,
                                    HMFSPR_TEX_MASK((s16)tex->unk0), HMFSPR_TEX_MASK((s16)tex->unk2), G_TX_NOLOD,
                                    G_TX_NOLOD);
            }
        }
        gSPVertex(D_800D1F30_main++, osVirtualToPhysical(D_800CDD54_main), 4, 0);
        gSP1Quadrangle(D_800D1F30_main++, 0, 1, 2, 3, 0);
        nh = -h;
        x = -tex->unk4;
        y = tex->unk6;
        D_800CDD54_main->v.ob[0] = x;
        D_800CDD54_main->v.ob[1] = y;
        D_800CDD54_main->v.ob[2] = 0;
        D_800CDD54_main->n.n[0] = D_800CDD54_main->n.n[1] = D_800CDD54_main->n.n[2] = -1;
        D_800CDD54_main->v.tc[0] = 0;
        D_800CDD54_main->v.tc[1] = 0;
        D_800CDD54_main->n.a = 255;
        D_800CDD54_main++;
        D_800CDD54_main->v.ob[0] = x;
        D_800CDD54_main->v.ob[1] = nh + y;
        D_800CDD54_main->v.ob[2] = 0;
        D_800CDD54_main->n.n[0] = D_800CDD54_main->n.n[1] = D_800CDD54_main->n.n[2] = -1;
        D_800CDD54_main->v.tc[0] = 0;
        D_800CDD54_main->v.tc[1] = (-nh - 1) << 5;
        D_800CDD54_main->n.a = 255;
        D_800CDD54_main++;
        D_800CDD54_main->v.ob[0] = w + x;
        D_800CDD54_main->v.ob[1] = nh + y;
        D_800CDD54_main->v.ob[2] = 0;
        D_800CDD54_main->n.n[0] = D_800CDD54_main->n.n[1] = D_800CDD54_main->n.n[2] = -1;
        D_800CDD54_main->v.tc[0] = (w - 1) << 5;
        D_800CDD54_main->v.tc[1] = (-nh - 1) << 5;
        D_800CDD54_main->n.a = 255;
        D_800CDD54_main++;
        D_800CDD54_main->v.ob[0] = w + x;
        D_800CDD54_main->v.ob[1] = y;
        D_800CDD54_main->v.ob[2] = 0;
        D_800CDD54_main->n.n[0] = D_800CDD54_main->n.n[1] = D_800CDD54_main->n.n[2] = -1;
        D_800CDD54_main->v.tc[0] = (w - 1) << 5;
        D_800CDD54_main->v.tc[1] = 0;
        D_800CDD54_main->n.a = 255;
        D_800CDD54_main++;
        gSPEndDisplayList(D_800D1F30_main++);
        if (!(p->unk10 & 1) && (HmfPauseF == 0 || (HmfModelData[p->unk00].unk18 & 0x8000))) {
            for (j = 0; j < steps; j++) {
                p->unk08++;
                p->unk0A++;
                if (p->unk08 >= entry->unk4[p->unk04].unk2) {
                    p->unk04++;
                    p->unk08 = 0;
                    if (entry->unk0 <= p->unk04) {
                        if (p->unk10 & 4) {
                            p->unk10 |= 0x80;
                        }
                        if ((p->unk10 & 2) || entry->unk4[p->unk04 - 1].unk2 != -1) {
                            p->unk04--;
                            p->unk0A--;
                            break;
                        }
                        p->unk04 = 0;
                        p->unk0A = 0;
                    }
                }
            }
        }
    }
}


// Delete an HmfSpr model.
void HmfSprKill(s32 spr) {
    if (D_800A0620_main != 0) {
        if (D_800CBB60_main[spr].unk02 != 0xFFFF) {
            HuAnimDataRelease(D_800CBB60_main[spr].unk02);
        }
        Hu3DModelKill(D_800CBB60_main[spr].unk00);
        D_800CBB60_main[spr].unk00 = -1;
    }
}

// Delete all HmfSpr models and free their memory.
void HmfSprClose(void) {
    s16 i;

    if (D_800A0620_main != 0) {
        for (i = 0; i < D_800CDD4E_main; i++) {
            if (D_800CBB60_main[i].unk00 != -1) {
                HuAnimDataRelease(D_800CBB60_main[i].unk02);
            }
        }
        HuMemDelayedFreeAllWithTag(30000);
        D_800A0620_main = 0;
    }
}

// Bake the model's current motion into matrices, one set every step frames.
UnkStruct_80016784 *Hu3DMotionBake(s16 modelId, s16 step) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    D_800CCF58_main_Struct *motion = &D_800CCF58_main[HmfModelData[modelId].unk02];
    UnkStruct_80016784 *bake = HuMemMemoryAllocPerm(sizeof(UnkStruct_80016784));

    bake->unk08 = HuMemMemoryAllocPerm(((motion->unk02 + step) / step) * (s32)sizeof(Mtx) * hmf->unk16);
    bake->unk04 = HuMemMemoryAllocPerm(hmf->unk16 * sizeof(s16));
    bake->unk00 = motion->unk02;
    bake->unk02 = step;
    Hu3DMotionBakeMain(modelId, step, bake, -1);
    return bake;
}

// Bake the motion for one named object only.
UnkStruct_80016784 *Hu3DMotionObjBake(s16 modelId, s16 step, s32 objName) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    D_800CCF58_main_Struct *motion = &D_800CCF58_main[HmfModelData[modelId].unk02];
    s32 objIdx = Hu3DObjIndexGet(hmf, objName);
    UnkStruct_80016784 *bake = HuMemMemoryAllocPerm(sizeof(UnkStruct_80016784));

    bake->unk08 = HuMemMemoryAllocPerm((motion->unk02 + step) / step * sizeof(Mtx));
    bake->unk04 = HuMemMemoryAllocPerm(hmf->unk16 * sizeof(s16));
    bake->unk00 = motion->unk02;
    bake->unk02 = step;
    Hu3DMotionBakeMain(modelId, step, bake, objIdx);
    return bake;
}

// Fill a baked table by stepping through the motion.
void Hu3DMotionBakeMain(s16 modelId, s16 step, UnkStruct_80016784 *bake, s16 objIdx) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    D_800CCF58_main_Struct *motion = &D_800CCF58_main[HmfModelData[modelId].unk02];
    s16 i;

    D_800D1358_main = bake->unk08;
    D_800D04B4_main = bake->unk04;
    D_800CD1B0_main = 0;
    guMtxIdentF(D_800D5A00_main[0]);
    for (i = 0; i < motion->unk02; i += step) {
        Hu3DMotionExec(hmf, i, motion, 1);
        D_800D138A_main = 0;
        Hu3DNodeMtxWalk(hmf, 0, objIdx);
    }
}

// Get the matrix of one named object at one frame of the current motion.
void Hu3DMotionObjMtxGet(s16 modelId, s16 frame, s32 objName, void *out) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    s32 objIdx = Hu3DObjIndexGet(hmf, objName);
    D_800CCF58_main_Struct *motion = &D_800CCF58_main[HmfModelData[modelId].unk02];
    s16 buf[4];

    D_800D1358_main = out;
    D_800D04B4_main = buf;
    D_800CD1B0_main = 0;
    guMtxIdentF(D_800D5A00_main[0]);
    Hu3DMotionExec(hmf, frame, motion, 1);
    D_800D138A_main = 0;
    Hu3DNodeMtxWalk(hmf, 0, objIdx);
    if (D_800CD1B0_main >= 2) {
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
    HmfData_Unk80_Entry *node = &hmf->unk80[nodeIdx];
    f32 mtx[4][4];
    s8 changed;
    s16 i;

    changed = 0;
    HuMtxIdentF((Mtx *)mtx);
    if (node->unk28.x != 0.0f || node->unk28.y != 0.0f || node->unk28.z != 0.0f) {
        Hu3DMtxTransApply((Mtx *)mtx, node->unk28.x, node->unk28.y, node->unk28.z);
        changed = 1;
    }
    if (node->unk34.x != 0.0f || node->unk34.y != 0.0f || node->unk34.z != 0.0f) {
        Hu3DMtxRotApply(mtx, node->unk34.x, node->unk34.y, node->unk34.z);
        changed = 1;
    }
    if (node->unk40.x != 1.0f || node->unk40.y != 1.0f || node->unk40.z != 1.0f) {
        Hu3DMtxScaleApply(mtx, node->unk40.x, node->unk40.y, node->unk40.z);
        changed = 1;
    }
    if (changed) {
        D_800D138A_main++;
        Hu3DMtxCat(mtx, D_800D5A00_main[D_800D138A_main - 1], D_800D5A00_main[D_800D138A_main]);
    }
    for (i = 0; i < node->unk00; i++) {
        if (node->unk50[i] & 0x8000) {
            if (node->unk50[i] == -1) {
                if (D_800CD1B0_main < hmf->unk16 & objIdx == -1) {
                    ((s16 *)D_800D04B4_main)[D_800CD1B0_main] = nodeIdx;
                    Hu3DMtxCopy((f32(*)[4])((Mtx *)D_800D1358_main + D_800CD1B0_main++), D_800D5A00_main[D_800D138A_main]);
                }
            } else {
                Hu3DNodeMtxWalk(hmf, node->unk50[i] & 0x7FFF, objIdx);
            }
        } else if (objIdx == -1 || objIdx == (node->unk50[i] & 0x7FFF)) {
            if (D_800CD1B0_main < hmf->unk16) {
                ((s16 *)D_800D04B4_main)[D_800CD1B0_main] = nodeIdx;
            }
            Hu3DMtxCopy((f32(*)[4])((Mtx *)D_800D1358_main + D_800CD1B0_main++), D_800D5A00_main[D_800D138A_main]);
        }
    }
    if (changed) {
        D_800D138A_main--;
    }
}

void Hu3DMtxCopy(f32 (*dst)[4], f32 (*src)[4]);

// Pose a model from a baked table at the given frame, and stop its own motion.
void Hu3DMotionBakeSet(s16 modelId, UnkStruct_80016784 *bake, s16 frame) {
    HmfData *hmf;
    s16 i;
    s16 idx;

    if (frame >= bake->unk00) {
        frame = bake->unk00 - 1;
    }
    if (frame < 0) {
        frame = 0;
    }
    hmf = HmfModelData[modelId].hmf;
    HmfModelData[modelId].unk02 = 0xFF;
    idx = hmf->unk16 * (frame / bake->unk02);
    D_800CD1B0_main = 0;
    D_800D1358_main = (Mtx *)bake->unk08 + idx;
    for (i = 0; i < hmf->unk16; i++) {
        Hu3DMtxCopy(hmf->unk80[i].unk58, (f32(*)[4])((Mtx *)D_800D1358_main + ((s16 *)bake->unk04)[i]));
    }
}

typedef struct UnkMtxAnim {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 step;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ f32 (*mtx)[4][4];
} UnkMtxAnim;

void HuMtxIdentF(Mtx *);
void Hu3DMtxRotApply(f32 mf[4][4], f32 x, f32 y, f32 z);
void Hu3DMtxScaleApply(f32 mf[4][4], f32 x, f32 y, f32 z);

// Build a world matrix from the model's transform and one baked matrix.
void Hu3DMotionBakeMtxGet(s16 model, UnkMtxAnim *anim, Mtx *mtx, s16 frame) {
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
    func_8007DE20_main(anim->mtx[frame / anim->step], (s32)mtx, (f32(*)[4])mtx);
}

typedef struct UnkStruct_80017320 {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ void *unk04;
    /* 0x08 */ void *unk08;
} UnkStruct_80017320;

// Free a baked table.
void Hu3DMotionBakeKill(UnkStruct_80017320 *bake) {
    HuMemMemoryFreePerm(bake->unk08);
    HuMemMemoryFreePerm(bake->unk04);
    HuMemMemoryFreePerm(bake);
}

// Make an object of the second model use an object of the first, both found by name.
// The two strcmp calls get the address of the pointer instead of the name (a bug in the original), so in
// practice only the name hash is compared.
void Hu3DModelObjReplace(s16 srcModelId, char *name1, s16 dstModelId, char *name2) {
    HmfData *src;
    HmfData *dst;
    s16 key;
    s16 key2;
    s16 i;
    s16 j;
    s16 k;
    s16 m;
    HmfData_Unk68_Entry *entry;
    HmfData_Unk80_Entry *node;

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
    if (dst->unk80 == (HmfData_Unk80_Entry *)-1) {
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
        D_800D20B8_main[k][0] = D_800D20B8_main[k][1] = D_800D20B8_main[k][2] = 0xFF;
    }
}

extern u8 D_800D5570_main[][3];
extern char *D_800A063C_main[];

// Load a character's texture animation (from data dataNum) onto a model.
s16 HuCharTexAnimLoad(s16 model, s16 variant, s16 chr, s32 dataNum) {
    void *data;
    s32 anim;
    u16 frame;

    if (D_800D20B8_main[chr][variant] != 0xFF) {
        HmfAnimKill(D_800D20B8_main[chr][variant]);
        HmfAnimKill(D_800D5570_main[chr][variant]);
    }
    data = DataRead(dataNum);
    anim = HmfAnimCreate(HmfModelData[model].hmf, data, 0, D_800A063C_main[chr + variant * 16]);
    D_800D5570_main[chr][variant] = anim;
    HmfAnimFlagSet((s16)anim, 1, 1);
    DataClose(data);
    frame = HmfAnimTbl[(s16)anim].unk0;
    D_800D20B8_main[chr][variant] = HmfAnimLink(HmfModelData[model].hmf, anim, 0, D_800A063C_main[chr + variant * 16]);
    Hu3DModelRemakeStatic(model);
    return frame;
}

// Start a character's texture animation at entry anim, or turn it off with -1.
void HuCharTexAnimStart(s16 modelId, s16 variant, s16 chr, s16 anim) {
    UnkStruct_800D1714 *p;

    if (D_800D20B8_main[chr][variant] != 0xFF) {
        if (anim == -1) {
            HmfAnimHide(HmfModelData[modelId].hmf);
        } else {
            HmfAnimShow(HmfModelData[modelId].hmf);
            p = &HmfAnimTbl[D_800D20B8_main[chr][variant]];
            p->unk0 = anim;
            p->unk4 = 0;
            p->unkA = 0;
            p->unk6 = 0;
            p->unk2 = 0;
        }
    }
}

// Set the position inside a character's texture animation.
void HuCharTexAnimTimeSet(s32 unused, s16 variant, s16 chr, s16 key, s16 time) {
    UnkStruct_800D1714 *p = &HmfAnimTbl[D_800D20B8_main[chr][variant]];

    p->unk2 = key;
    p->unk6 = time;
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
    HmfAnimFlagSet(D_800D20B8_main[chr][variant], clearBits, setBits);
}

// Data id for a character file picked from a table by two indices.
void HuCharDataIdTableGet(s16 chr, s16 column, s16 row) {
    HuCharDataIdGet(chr, D_800A06FC_main[row * 3 + column]);
}

// Data id of file number fileNum for a character. Character 7 uses its own table.
s32 HuCharDataIdGet(s16 chr, s16 fileNum) {
    u16 value;

    if (chr == 7) {
        value = D_800A0748_main[fileNum];
        return ((value & 0xFF00) << 8) | (value & 0xFF);
    }
    return D_800A0728_main[chr] | fileNum;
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
        func_8007DE20_main(mtx, src, dst);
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

const char D_800A6A98_main[] = "c161n_0_DEF";

const char D_800A6AA4_main[] = "c301l_0_DEF";

const char D_800A6AB0_main[] = "c300l_0_DEF";

const char D_800A6ABC_main[] = "c005l_0_DEF";

const char D_800A6AC8_main[] = "c004l_0_DEF";

const char D_800A6AD4_main[] = "c003l_0_DEF";

const char D_800A6AE0_main[] = "c002l_0_DEF";

const char D_800A6AEC_main[] = "c001l_0_DEF";

const char D_800A6AF8_main[] = "c000l_0_DEF";

const char D_800A6B04_main[] = "c204n_0_DEF";

const char D_800A6B10_main[] = "c166n_0_DEF";

const char D_800A6B1C_main[] = "c164m_0_DEF";

const char D_800A6B28_main[] = "c162n_0_DEF";

const char D_800A6B34_main[] = "c161s_0_DEF";

const char D_800A6B40_main[] = "c160n_0_DEF";

const char D_800A6B4C_main[] = "c103m_0_DEF";

const char D_800A6B58_main[] = "c301n_0_DEF";

const char D_800A6B64_main[] = "c300n_0_DEF";

const char D_800A6B70_main[] = "c005n_0_DEF";

const char D_800A6B7C_main[] = "c004n_0_DEF";

const char D_800A6B88_main[] = "c003n_0_DEF";

const char D_800A6B94_main[] = "c002n_0_DEF";

const char D_800A6BA0_main[] = "c001n_0_DEF";

const char D_800A6BAC_main[] = "c000n_0_DEF";
