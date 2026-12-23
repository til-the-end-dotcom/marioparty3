#include "overlays/ovl_36.h"
#include "gcc/memory.h"
#include "game/esprite.h"
#include "game/hmfman.h"
#include "game/sprite.h"
#include "mallocblock.h"

#define FUNC_GRP_MAX 6
#define FUNC_PRIO_MAX 10
#define SPRITES_MAX 52
#define ANIMMDL_MAX 0

#define VECMagXZ(a) sqrtf(((a)->x * (a)->x) + ((a)->z * (a)->z))
#define M_ID(m, i, j) ((m)[(i) * 4 + (j)])

// EXTERN

typedef struct {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ s16 unk02;
    /* 0x04 */ char unk04[0x14];
} D_800CCF58_main_Struct; // Size 0x18

extern D_800CCF58_main_Struct *Hu3DMotionData; // esprite

// 8EA10
f32 atan2df(f32, f32);

// 8EFF0
f32 cosdf(f32);

// 8FB20
f32 sindf(f32);

// unknown
extern s16 Hu3DMallocTag;
extern u8 Hu3DBufNo;

// LOCAL

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} RGBA;

typedef struct {
    /* 0x00 */ FuncContext *funcCtx;
    /* 0x04 */ s8 maxFuncs;
    /* 0x05 */ u8 sort;
    /* 0x06 */ s8 order[FUNC_PRIO_MAX];
} FuncGroup; // Size 0x10

#define SPRITE_STATE_NOTSET 0
#define SPRITE_STATE_INVISIBLE 1
#define SPRITE_STATE_VISIBLE 2

typedef struct {
    /* 0x00 */ s8 state;
    /* 0x01 */ u8 groupId;
    /* 0x02 */ u8 image;
    /* 0x04 */ u16 frameCount;
    /* 0x06 */ s16 alpha;
} SpriteData; // Size 8

#define ANIMMDL_ATTR_DISPON 1

#define ANIMMDL_STATE_INVISIBLE -1
#define ANIMMDL_STATE_WAIT 0
#define ANIMMDL_STATE_ANIM 1

typedef struct {
    /* 0x00 */ s8 set;
    /* 0x04 */ s32 attr;
    /* 0x08 */ s8 state;
    /* 0x0A */ s16 modelId;
    /* 0x0C */ f32 freq;
    /* 0x10 */ f32 animTimer;
    /* 0x14 */ f32 animStart;
} AnimModelData; // Size 0x18

void m254_InitFuncGroup(FuncGroup *group, s16 maxFuncs);
void m254_SortFuncGroup(FuncGroup *group);
s16 m254_BillModelVtxSet(HuSprite_Unk84_Struct *image, HmfData *hmf, f32 scale, u16 offsetX, u16 offsetY);

extern SpriteData *m254_sprites;
extern AnimModelData *m254_animModels;
extern FuncGroup *m254_funcGroups;

extern Gfx m254_billSetupDL[];

// Allocate the sprite table and the function groups.
void m254_CreateSystem(void) {
    s8 maxFuncs[FUNC_GRP_MAX] = { 4, 4, 4, 2, 8, 8 };
    s16 i;

    m254_sprites = HuMemAllocTag(SPRITES_MAX * sizeof(SpriteData), 31000);
    memset(m254_sprites, 0, SPRITES_MAX * sizeof(SpriteData));
    m254_funcGroups = HuMemAllocTag(FUNC_GRP_MAX * sizeof(FuncGroup), 31000);
    for (i = 0; i < FUNC_GRP_MAX; i++) {
        m254_InitFuncGroup(&m254_funcGroups[i], maxFuncs[i]);
    }
}

// Set up an empty function group.
void m254_InitFuncGroup(FuncGroup *group, s16 maxFuncs) {
    s16 i;

    group->funcCtx = HuMemAllocTag(maxFuncs * sizeof(FuncContext), 31000);
    memset(group->funcCtx, 0, maxFuncs * sizeof(FuncContext));
    memset(group->order, -1, sizeof(group->order));
    for (i = 0; i < maxFuncs; i++) {
        group->funcCtx[i].next = -1;
    }
    group->sort = FALSE;
    group->maxFuncs = maxFuncs;
}

// Add a function to a group.
FuncContext *m254_SetFunc(s8 groupId, s8 prio, s16 param, void *data, void (*func)(FuncContext *), s8 tag, s8 execFunc) {
    FuncGroup *group = &m254_funcGroups[groupId];
    FuncContext *ctx = group->funcCtx;
    s16 i = 0;
    s16 maxFuncs = group->maxFuncs;

    for (i = 0; i < maxFuncs; i++, ctx++) {
        if (!ctx->set) {
            ctx->set = TRUE;
            if (prio > FUNC_PRIO_MAX - 1) {
                prio = FUNC_PRIO_MAX - 1;
            }
            ctx->prio = prio;
            ctx->id = i;
            ctx->param = param;
            ctx->tag = tag;
            ctx->state = 0;
            ctx->data = data;
            ctx->func = func;
            break;
        }
    }
    if (i == maxFuncs) {
        osSyncPrintf("SetFunc Error %d!\n", groupId);
    }
    if (execFunc) {
        ctx->func(ctx);
    }
    group->sort = TRUE;
    return ctx;
}

// Remove one function.
void m254_ResetFunc(s8 groupId, FuncContext *ctx) {
    s8 next = ctx->next;

    memset(ctx, 0, sizeof(FuncContext));
    ctx->next = next;
    m254_funcGroups[groupId].sort = TRUE;
}

// Remove every function with a given tag.
void m254_ResetFuncTag(s8 groupId, s8 tag) {
    FuncGroup *group = &m254_funcGroups[groupId];
    FuncContext *ctx;
    s16 i;

    ctx = group->funcCtx;
    for (i = 0; i < group->maxFuncs; i++, ctx++) {
        if (ctx->tag == tag) {
            m254_ResetFunc(groupId, ctx);
        }
    }
}

// Remove every function in a group.
void m254_ResetFuncGroup(s8 groupId) {
    FuncGroup *group = &m254_funcGroups[groupId];
    s8 i = 0;

    memset(group->funcCtx, 0, group->maxFuncs * sizeof(FuncContext));
    memset(group->order, -1, sizeof(group->order));
    for (i = 0; i < group->maxFuncs; i++) {
        group->funcCtx[i].next = -1;
    }
}

// Run a group's functions in priority order.
void m254_UpdateFuncGroup(s8 groupId) {
    FuncGroup *group = &m254_funcGroups[groupId];
    FuncContext *ctx = group->funcCtx;
    s8 i;

    if (group->sort) {
        m254_SortFuncGroup(group);
    }
    for (i = 0; i < FUNC_PRIO_MAX; i++) {
        s8 funcId = group->order[i];

        while (funcId != -1) {
            group->funcCtx[funcId].func(&ctx[funcId]);
            funcId = group->funcCtx[funcId].next;
        }
    }
}

// Rebuild a group's run order.
void m254_SortFuncGroup(FuncGroup *group) {
    FuncContext *currCtx = group->funcCtx;
    s8 prio;
    s8 i;

    for (i = 0; i < FUNC_PRIO_MAX; i++) {
        group->order[i] = -1;
    }
    for (i = 0; i < group->maxFuncs; i++, currCtx++) {
        if (!currCtx->set) {
            continue;
        }
        prio = currCtx->prio;
        currCtx->next = group->order[prio];
        group->order[prio] = i;
    }
    group->sort = FALSE;
}

// Create a sprite, hidden. Returns its index.
s16 m254_SetSprite(u16 prio, s32 dir, s32 file, u16 animFlag, s32 attr) {
    SpriteData *sprite;
    HuSprite *huSprite;
    s16 i;

    sprite = m254_sprites;
    for (i = 0; i < SPRITES_MAX; i++, sprite++) {
        if (sprite->state == SPRITE_STATE_NOTSET) {
            sprite->image = espFileLoad((dir << 16) | file);
            sprite->groupId = HuSprGrpCreate(1, 0);
            sprite->alpha = 0xFF;
            HuSprAttrReset(sprite->groupId, 0, -1);
            HuSprResSet(sprite->groupId, 0, sprite->image, 0);
            HuSprAttrSet(sprite->groupId, 0, attr);
            HuSprAnmModeSet(sprite->groupId, 0, animFlag);
            HuSprPriSet(sprite->groupId, 0, prio);
            HuSprImageSet(sprite->groupId, 0, 0);
            HuSprAnmSpeedSet(sprite->groupId, 0, 1.0f);
            HuSprScaleSet(sprite->groupId, 0, 1.0f, 1.0f);
            HuSprPosSet(sprite->groupId, 0, 100, 100);
            huSprite = HuSprGet(sprite->groupId, 0);
            if (animFlag == 0) {
                sprite->frameCount = 99;
            } else {
                sprite->frameCount = huSprite->res->imageNum;
            }
            sprite->state = SPRITE_STATE_VISIBLE;
            m254_SetSpriteDispOff(i);
            break;
        }
    }
    return i;
}

// Show a sprite at a screen position.
void m254_SetSpriteDispOn(s16 spriteId, s32 posX, s32 posY) {
    SpriteData *sprite = &m254_sprites[spriteId];

    if (sprite->state != SPRITE_STATE_NOTSET) {
        HuSprImageSet(sprite->groupId, 0, 0);
        HuSprAttrReset(sprite->groupId, 0, 0x8000);
        HuSprPosSet(sprite->groupId, 0, posX, posY);
        sprite->state = SPRITE_STATE_VISIBLE;
    }
}

// Hide a sprite.
void m254_SetSpriteDispOff(s16 spriteId) {
    SpriteData *sprite = &m254_sprites[spriteId];

    if (sprite->state != SPRITE_STATE_NOTSET) {
        HuSprAttrSet(sprite->groupId, 0, 0x8000);
        sprite->state = SPRITE_STATE_INVISIBLE;
    }
}

// Hide animated sprites that have reached their last frame.
void m254_UpdateSprites(void) {
    SpriteData *sprite;
    s16 i;

    sprite = m254_sprites;
    for (i = 0; i < SPRITES_MAX; i++, sprite++) {
        switch (sprite->state) {
            case SPRITE_STATE_VISIBLE:
                if (HuSprGet(sprite->groupId, 0)->imageNo + 1 >= sprite->frameCount) {
                    HuSprAttrSet(sprite->groupId, 0, 0x8000);
                    HuSprImageSet(sprite->groupId, 0, 0);
                }
                break;
        }
    }
}

// Load an animated model, hidden. Returns its index.
s32 m254_SetAnimModel(s32 dir, s32 file, f32 freq, s32 attr, s32 modelAttr) {
    AnimModelData *animModel;
    HmfModel *hmfModel;
    s16 i;

    animModel = m254_animModels;
    for (i = 0; i < ANIMMDL_MAX; i++, animModel++) {
        if (!animModel->set) {
            animModel->modelId = ModelRead3((dir << 16) | file, modelAttr);
            Hu3DModelAttrChange(animModel->modelId, 4, 4);
            hmfModel = &HmfModelData[animModel->modelId];
            hmfModel->motionTime = 0.0f;
            hmfModel->motionSpeed = 0.0f;
            if (hmfModel->hmf->unk98 != NULL) {
                hmfModel->hmf->unk98->unk08 = 0;
            }
            animModel->attr = attr;
            animModel->freq = freq;
            animModel->state = ANIMMDL_STATE_INVISIBLE;
            animModel->set = TRUE;
            break;
        }
    }
    return i;
}

// Show an animated model, starting its animation now or after a delay.
s32 m254_SetAnimModelDispOn(s16 animModelId, f32 posX, f32 posY, f32 posZ, f32 rotX, f32 rotY, f32 rotZ, f32 scale, f32 animStart) {
    AnimModelData *animModel;
    HmfModel *HmfModel;

    if (animModelId >= ANIMMDL_MAX) {
        return FALSE;
    }
    if (!m254_animModels[animModelId].set) {
        return FALSE;
    }
    animModel = &m254_animModels[animModelId];
    HmfModel = &HmfModelData[animModel->modelId];
    if ((HmfModel->attr & 4) && animModel->state == ANIMMDL_STATE_INVISIBLE) {
        Hu3DModelPosSet(animModel->modelId, posX, posY, posZ);
        Hu3DModelRotSet(animModel->modelId, rotX, rotY, rotZ);
        Hu3DModelScaleSet(animModel->modelId, scale, scale, scale);
        if (animStart == 0.0f) {
            Hu3DModelAttrChange(animModel->modelId, 4, 0);
            animModel->state = ANIMMDL_STATE_ANIM;
            animModel->animStart = 0.0f;
            animModel->animTimer = 0.0f;
            HmfModel->motionSpeed = animModel->freq;
        } else {
            animModel->state = ANIMMDL_STATE_WAIT;
            animModel->animStart = animStart;
            animModel->animTimer = 0.0f;
        }
        return TRUE;
    }
    return FALSE;
}

// Start delayed animations and restart or hide finished ones.
void m254_UpdateAnimModels(void) {
    AnimModelData *animModel;
    HmfModel *hmfModel;
    s16 i;

    animModel = m254_animModels;
    for (i = 0; i < ANIMMDL_MAX; i++, animModel++) {
        if (!animModel->set || animModel->state == ANIMMDL_STATE_INVISIBLE) {
            continue;
        }
        hmfModel = &HmfModelData[animModel->modelId];
        switch (animModel->state) {
            default:
                if (Hu3DMotionData[hmfModel->motionNo].unk02 <= hmfModel->motionTime) {
                    hmfModel->motionTime = 0.0f;
                    if (hmfModel->hmf->unk98 != NULL) {
                        hmfModel->hmf->unk98->unk08 = 0;
                    }
                    if (!(animModel->attr & ANIMMDL_ATTR_DISPON)) {
                        Hu3DModelAttrChange(animModel->modelId, 4, 4);
                        animModel->state = ANIMMDL_STATE_INVISIBLE;
                        hmfModel->motionSpeed = 0.0f;
                    }
                }
                break;
            case ANIMMDL_STATE_WAIT:
                if (animModel->animStart <= animModel->animTimer++) {
                    Hu3DModelAttrChange(animModel->modelId, 4, 0);
                    animModel->state = ANIMMDL_STATE_ANIM;
                    hmfModel->motionSpeed = animModel->freq;
                }
                break;
        }
    }
}

// Make a still billboard model, drawing the image as a stack of strips.
// Similar to m257_CreateStripBillModel (ovl_39/M257)
s16 m254_CreateStripBillModel(HuSprite_Unk84_Struct *image, f32 alpha) {
    HmfData *hmf;
    Gfx *dlStart;
    Gfx *dl;
    u32 stripCount;
    s32 dlSize;
    s32 stripBytes;
    s16 modelId;
    s16 strip;

    dlStart = dl = HuMemAlloc(0x10000);
    modelId = Hu3DDisplayListModelCreate(0x4C1, dlStart, 4);
    hmf = HmfModelData[modelId].hmf;
    hmf->unk60->unk50 |= 0x01010000;
    stripCount = m254_BillModelVtxSet(image, hmf, 1.0f, 0, 0x14);
    gSPDisplayList(dl++, osVirtualToPhysical(m254_billSetupDL));
    gDPPipeSync(dl++);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gDPPipeSync(dl++);
    gSPClearGeometryMode(dl++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    gDPSetColorDither(dl++, G_CD_NOISE);
    gDPSetTexturePersp(dl++, G_TP_NONE);
    gDPSetTextureFilter(dl++, G_TF_BILERP);
    gDPSetTextureConvert(dl++, G_TC_FILT);
    gDPSetAlphaDither(dl++, G_AD_PATTERN);
    gDPSetAlphaCompare(dl++, G_AC_NONE);
    gDPSetBlendColor(dl++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(dl++);
    gDPSetRenderMode(dl++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineLERP(dl++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, alpha * 255.0f);
    gDPPipeSync(dl++);
    gSPTexture(dl++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(dl++, G_TP_PERSP);
    if (image->palColorNum >= 2) {
        gDPSetTextureLUT(dl++, G_TT_RGBA16);
        stripBytes = 0x800;
        if (image->pixelBits == 4) {
            gDPLoadTLUT_pal16(dl++, 0, image->palette);
        } else {
            gDPLoadTLUT_pal256(dl++, image->palette);
        }
    } else {
        gDPSetTextureLUT(dl++, G_TT_NONE);
        stripBytes = 0x1000;
    }
    gDPPipeSync(dl++);
    for (strip = 0; strip < stripCount; strip++) {
        gSPSegment(dl++, 0x02, osVirtualToPhysical(image->firstPixels + stripBytes * strip));
        gDPLoadTextureBlock(dl++, 0x02000000, G_IM_FMT_CI, G_IM_SIZ_8b,
                            image->images->width, image->images->height / stripCount, 0,
                            G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                            G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPPipeSync(dl++);
        gSPSegment(dl++, 0x01, osVirtualToPhysical(&hmf->unk44[0][strip * 4]));
        gSPVertex(dl++, 0x01000000, 4, 0);
        gSP2Triangles(dl++, 0, 1, 2, 0, 1, 3, 2, 0);
    }
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);
    dlSize = (u32)dl - (u32)dlStart;
    hmf->unk3C->unk00[0] = HuMemAllocTag(dlSize, hmf->unk0E);
    bcopy(dlStart, hmf->unk3C->unk00[0], dlSize);
    HuMemFree(dlStart);
    return modelId;
}

// Make a billboard model drawn as one quad, whose image can be changed.
// Similar to m257_CreateFrameBillModel (ovl_39/M257)
s16 m254_CreateFrameBillModel(HuSprite_Unk84_Struct *image, f32 alpha) {
    HmfData *hmf;
    Gfx *dlStart;
    Gfx *dl;
    s32 dlSize;
    s16 modelId;
    s16 texFormat;
    s16 buf;

    dlStart = dl = HuMemAlloc(0x10000);
    modelId = Hu3DDisplayListModelCreate(0x4C1, dlStart, 4);
    hmf = HmfModelData[modelId].hmf;
    hmf->unk60->unk50 |= 0x01010000;
    HuMemFree(hmf->unk3C);
    hmf->unk3C = HuMemAllocTag(0x14, Hu3DMallocTag);
    m254_BillModelVtxSet(image, hmf, 1.0f, 0, 6);
    gSPDisplayList(dl++, osVirtualToPhysical(m254_billSetupDL));
    gDPPipeSync(dl++);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gDPPipeSync(dl++);
    gSPClearGeometryMode(dl++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR);
    gDPSetColorDither(dl++, G_CD_NOISE);
    gDPSetTexturePersp(dl++, G_TP_NONE);
    gDPSetTextureFilter(dl++, G_TF_BILERP);
    gDPSetTextureConvert(dl++, G_TC_FILT);
    gDPSetAlphaDither(dl++, G_AD_PATTERN);
    gDPSetAlphaCompare(dl++, G_AC_NONE);
    gDPSetBlendColor(dl++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(dl++);
    gDPSetRenderMode(dl++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    if (image->palColorNum >= 2) {
        gDPSetCombineLERP(dl++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, alpha * 255.0f);
    } else {
        if (image->pixelBits & 0x8000) {
            gDPSetCombineLERP(dl++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        } else {
            gDPSetCombineLERP(dl++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        }
        gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, alpha * 255.0f);
    }
    gDPPipeSync(dl++);
    gSPTexture(dl++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(dl++, G_TP_PERSP);
    if (image->palColorNum >= 2) {
        gDPSetTextureLUT(dl++, G_TT_RGBA16);
        if (image->pixelBits == 4) {
            gDPLoadTLUT_pal16(dl++, 0, image->palette);
        } else {
            gDPLoadTLUT_pal256(dl++, image->palette);
        }
        gDPPipeSync(dl++);
        texFormat = 2;
    } else {
        gDPSetTextureLUT(dl++, G_TT_NONE);
        gDPPipeSync(dl++);
        texFormat = (image->pixelBits & 0x8000) ? 4 : 0;
    }
    switch (image->pixelBits & 0xFFF) {
        case 4:
            gDPLoadTextureBlock_4b(dl++, 0x02000000, texFormat,
                                   image->images->width, image->images->height, 0,
                                   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 8:
            gDPLoadTextureBlock(dl++, 0x02000000, texFormat, G_IM_SIZ_8b,
                                image->images->width, image->images->height, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 16:
            gDPLoadTextureBlock(dl++, 0x02000000, texFormat, G_IM_SIZ_16b,
                                image->images->width, image->images->height, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
    }
    gDPPipeSync(dl++);
    gSPSegment(dl++, 0x01, osVirtualToPhysical(hmf->unk44[0]));
    gSPVertex(dl++, 0x01000000, 4, 0);
    gSP2Triangles(dl++, 0, 1, 2, 0, 1, 3, 2, 0);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);
    dlSize = (u32)dl - (u32)dlStart;
    hmf->unk3C->unk00[0] = hmf->unk3C->unk10 = HuMemAllocTag(dlSize, hmf->unk0E);
    bcopy(dlStart, hmf->unk3C->unk00[0], dlSize);
    HuMemFree(dlStart);
    for (buf = 0; buf < Hu3DBufNum; buf++) {
        dl = *(hmf->unk3C->unk00 + (buf + 1)) = HuMemAllocTag(0x100, hmf->unk0E);
        gDPPipeSync(dl++);
        gSPSegment(dl++, 0x02, osVirtualToPhysical(image->images->pixels));
        gSPDisplayList(dl++, osVirtualToPhysical(hmf->unk3C->unk10));
        gSPEndDisplayList(dl++);
    }
    hmf->unk3C->unk00[0] = hmf->unk3C->unk00[Hu3DBufNo + 1];
    return modelId;
}

// Make a billboard model whose image and color can be changed.
// Identical to m257_CreateTintBillModel (ovl_39/M257)
s16 m254_CreateTintBillModel(HuSprite_Unk84_Struct *image, RGBA *color) {
    HmfData *hmf;
    Gfx *dlStart;
    Gfx *dl;
    s32 dlSize;
    s32 modelId;
    s32 texFormat;
    s32 buf;

    dlStart = dl = HuMemAlloc(0x10000);
    modelId = Hu3DDisplayListModelCreate(0x8C1, dlStart, 4);
    hmf = HmfModelData[modelId].hmf;
    hmf->unk60->unk50 |= 0x01010000;
    HuMemFree(hmf->unk3C);
    hmf->unk3C = HuMemAllocTag(0x18, Hu3DMallocTag);
    m254_BillModelVtxSet(image, hmf, 1.0f, 0, 0);
    gSPDisplayList(dl++, osVirtualToPhysical(m254_billSetupDL));
    gDPPipeSync(dl++);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);
    gDPPipeSync(dl++);
    gSPClearGeometryMode(dl++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR);
    gDPSetColorDither(dl++, G_CD_NOISE);
    gDPSetTexturePersp(dl++, G_TP_NONE);
    gDPSetTextureFilter(dl++, G_TF_BILERP);
    gDPSetTextureConvert(dl++, G_TC_FILT);
    gDPSetAlphaDither(dl++, G_AD_PATTERN);
    gDPSetAlphaCompare(dl++, G_AC_NONE);
    gDPSetBlendColor(dl++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(dl++);
    gDPSetRenderMode(dl++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    if (image->pixelBits & 0x8000) {
        gDPSetCombineLERP(dl++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
    } else {
        gDPSetCombineLERP(dl++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    }
    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);
    dlSize = (u32)dl - (u32)dlStart;
    hmf->unk3C->unk10 = HuMemAllocTag(dlSize, hmf->unk0E);
    bcopy(dlStart, hmf->unk3C->unk10, dlSize);
    HuMemFree(dlStart);
    dlStart = dl = HuMemAlloc(0x10000);
    gSPTexture(dl++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(dl++, G_TP_PERSP);
    if (image->palColorNum >= 2) {
        gDPSetTextureLUT(dl++, G_TT_RGBA16);
        if (image->pixelBits == 4) {
            gDPLoadTLUT_pal16(dl++, 0, image->palette);
        } else {
            gDPLoadTLUT_pal256(dl++, image->palette);
        }
        gDPPipeSync(dl++);
        texFormat = 2;
    } else {
        gDPSetTextureLUT(dl++, G_TT_NONE);
        gDPPipeSync(dl++);
        texFormat = (image->pixelBits & 0x8000) ? 4 : 0;
    }
    switch (image->pixelBits & 0xFFF) {
        case 4:
            gDPLoadTextureBlock_4b(dl++, 0x02000000, texFormat,
                                   image->images->width, image->images->height, 0,
                                   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 8:
            gDPLoadTextureBlock(dl++, 0x02000000, texFormat, G_IM_SIZ_8b,
                                image->images->width, image->images->height, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 16:
            gDPLoadTextureBlock(dl++, 0x02000000, texFormat, G_IM_SIZ_16b,
                                image->images->width, image->images->height, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
    }
    gDPPipeSync(dl++);
    gSPSegment(dl++, 0x01, osVirtualToPhysical(hmf->unk44[0]));
    gSPVertex(dl++, 0x01000000, 4, 0);
    gSP2Triangles(dl++, 0, 1, 2, 0, 1, 3, 2, 0);
    gSPClearGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(dl++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);
    dlSize = (u32)dl - (u32)dlStart;
    hmf->unk3C->unk14 = HuMemAllocTag(dlSize, hmf->unk0E);
    bcopy(dlStart, hmf->unk3C->unk14, dlSize);
    HuMemFree(dlStart);
    for (buf = 0; buf < Hu3DBufNum; buf++) {
        dl = hmf->unk3C->unk00[buf + 1] = HuMemAllocTag(0x100, hmf->unk0E);
        gDPPipeSync(dl++);
        gSPSegment(dl++, 0x02, osVirtualToPhysical(image->images->pixels));
        gSPDisplayList(dl++, osVirtualToPhysical(hmf->unk3C->unk10));
        gDPSetPrimColor(dl++, 0, 0, color->r, color->g, color->b, color->a);
        gDPPipeSync(dl++);
        gSPDisplayList(dl++, osVirtualToPhysical(hmf->unk3C->unk14));
        gDPPipeSync(dl++);
        gSPEndDisplayList(dl++);
    }
    hmf->unk3C->unk00[0] = hmf->unk3C->unk00[Hu3DBufNo + 1];
    return modelId;
}

// Show a given frame on a billboard model.
// Identical to m257_BillModelFrameSet (ovl_39/M257)
void m254_BillModelFrameSet(u16 modelId, HuSprite_Unk84_Struct *image, u16 frame) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *hmf = model->hmf;
    Gfx *dl = hmf->unk3C->unk00[Hu3DBufNo + 1];

    hmf->unk3C->unk00[0] = dl;
    gDPPipeSync(&dl[0]);
    gSPSegment(&dl[1], 0x02, osVirtualToPhysical(image->images[frame].pixels));
    gSPDisplayList(&dl[2], osVirtualToPhysical(hmf->unk3C->unk10));
    gDPPipeSync(&dl[3]);
    gSPEndDisplayList(&dl[4]);
}

// Show a given frame on a billboard model in a given color.
// Identical to m257_BillModelFrameColorSet (ovl_39/M257)
void m254_BillModelFrameColorSet(u16 modelId, HuSprite_Unk84_Struct *image, u16 frame, RGBA *color) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *hmf = model->hmf;
    HmfModelData_Unk64_Unk3C_Struct *dlTable = hmf->unk3C;
    Gfx *dl = dlTable->unk00[Hu3DBufNo + 1];

    dlTable->unk00[0] = dl;
    gDPPipeSync(&dl[0]);
    gSPSegment(&dl[1], 0x02, osVirtualToPhysical(image->images[frame].pixels));
    gSPDisplayList(&dl[2], osVirtualToPhysical(hmf->unk3C->unk10));
    gDPSetPrimColor(&dl[3], 0, 0, color->r, color->g, color->b, color->a);
    gDPPipeSync(&dl[4]);
    gSPDisplayList(&dl[5], osVirtualToPhysical(hmf->unk3C->unk14));
    gDPPipeSync(&dl[6]);
    gSPEndDisplayList(&dl[7]);
}

// Build the vertices for a billboard model. Returns the number of strips the image needs.
// Similar to m257_BillModelVtxSet (ovl_39/M257)
s16 m254_BillModelVtxSet(HuSprite_Unk84_Struct *image, HmfData *hmf, f32 scale, u16 offsetX, u16 offsetY) {
    Vtx *vtxBase;
    Vtx *vtx;
    Vtx_t *vtxOut;
    Vtx_t *vtxIn;
    s32 stripMax;
    s32 width;
    s32 height;
    s32 halfW;
    s32 halfH;
    s32 texBytes;
    s32 stripCount;
    s32 stripTexH;
    s32 stripH;
    s32 vtxCount;
    s32 i;
    s32 j;

    if (image->palColorNum >= 2) {
        stripMax = 0x800;
    } else {
        stripMax = 0x1000;
    }
    width = image->images->width;
    height = image->images->height;
    halfW = width * 20.0 * scale / 32.0;
    halfH = height * 20.0 * scale / 32.0;
    if ((image->pixelBits & 0xFFF) == 4) {
        texBytes = ((width + 1) & 0xFFFE) * height * 4;
    } else {
        texBytes = width * height * image->pixelBits;
    }
    texBytes = (texBytes < 0) ? (texBytes + 7) : texBytes;
    texBytes >>= 3;
    stripCount = texBytes / stripMax;
    if (stripCount <= 0) {
        stripCount = 1;
    }
    stripTexH = height / stripCount;
    stripH = halfH / stripCount;
    vtxCount = stripCount * 4;
    vtxBase = vtx = HuMemAllocTag(vtxCount * sizeof(Vtx), hmf->unk0E);
    memset(vtxBase, 0, vtxCount * sizeof(Vtx));
    for (i = 0; i < stripCount; i++, vtx += 4) {
        vtx[0].v.ob[0] = (s32)(halfW * 0.5);
        vtx[0].v.ob[1] = (s32)(halfH * 0.5 - stripH * i);
        vtx[0].v.tc[0] = (width - 1) * 64;
        vtx[0].v.tc[1] = 0;
        vtx[1].v.ob[0] = (s32)(halfW * 0.5);
        vtx[1].v.ob[1] = (s32)(halfH * 0.5 - stripH * (i + 1));
        vtx[1].v.tc[0] = (width - 1) * 64;
        vtx[1].v.tc[1] = (stripTexH - 1) * 64;
        vtx[2].v.ob[0] = (s32) - (halfW * 0.5);
        vtx[2].v.ob[1] = (s32)(halfH * 0.5 - stripH * i);
        vtx[2].v.tc[0] = 0;
        vtx[2].v.tc[1] = 0;
        vtx[3].v.ob[0] = (s32) - (halfW * 0.5);
        vtx[3].v.ob[1] = (s32)(halfH * 0.5 - stripH * (i + 1));
        vtx[3].v.tc[0] = 0;
        vtx[3].v.tc[1] = (stripTexH - 1) * 64;
        for (j = 0; j < 4; j++) {
            vtx[j].v.ob[0] += offsetX;
            vtx[j].v.ob[1] += offsetY;
            vtx[j].v.ob[2] = 0;
            vtx[j].v.flag = 0;
            vtx[j].v.cn[3] = 0xFF;
            vtx[j].v.cn[0] = vtx[j].v.cn[1] = vtx[j].v.cn[2] = 0;
        }
    }
    vtx = vtxBase;
    for (i = 0; i < Hu3DBufNum; i++) {
        hmf->unk44[i] = HuMemAllocTag(vtxCount * sizeof(Vtx), hmf->unk0E);
        vtxOut = &hmf->unk44[i]->v;
        vtxIn = &vtx->v;
        for (j = 0; j < vtxCount; j++) {
            *(vtxOut++) = *(vtxIn++);
        }
    }
    HuMemFree(vtxBase);
    return stripCount;
}

// Step a value from start to end. Returns TRUE on arriving.
u8 m254_CalcLerp(f32 *out, u8 *timer, f32 start, f32 end, f32 duration) {
    f32 t = *timer / duration;

    *out = start + (end - start) * t;
    if (++(*timer) > duration) {
        *timer = 0;
        *out = end;
        return TRUE;
    }
    return FALSE;
}

// Point on a curve through three control values.
// TODO: doesn't work with -Wa,--vr4300mul-off.
f32 m254_CalcQuadraticBezier(f32 t, f32 p0, f32 p1, f32 p2) {
    if (t > 1.0f) {
        t = 1.0f;
    }
    return (1.0f - t) * (1.0f - t) * p0 + 2.0f * (1.0f - t) * t * p1 + t * t * p2;
}

// Fisher-Yates shuffle on [0, n-1].
void m254_MakeRandPermutation(s16 *out, s16 n) {
    s16 temp;
    s16 i;

    for (i = 0; i < n; i++) {
        out[i] = i;
    }
    for (i = n - 1; i >= 0; i--) {
        s16 rand = rand16() % (i + 1);

        temp = out[i];
        out[i] = out[rand];
        out[rand] = temp;
    }
}

// Copy the model's position, rotation and scale to the object.
void m254_SyncWithModel(omObjData *object) {
    HmfModel *model = &HmfModelData[object->model[0]];

    object->scale.x = model->scale.x;
    object->scale.y = model->scale.y;
    object->scale.z = model->scale.z;
    object->trans.x = model->pos.x;
    object->trans.y = model->pos.y;
    object->trans.z = model->pos.z;
    if (model->rot.x >= 360.0f) {
        model->rot.x -= 360.0f;
    }
    if (model->rot.x < 0.0f) {
        model->rot.x += 360.0f;
    }
    if (model->rot.y >= 360.0f) {
        model->rot.y -= 360.0f;
    }
    if (model->rot.y < 0.0f) {
        model->rot.y += 360.0f;
    }
    if (model->rot.z >= 360.0f) {
        model->rot.z -= 360.0f;
    }
    if (model->rot.z < 0.0f) {
        model->rot.z += 360.0f;
    }
    object->rot.x = model->rot.x;
    object->rot.y = model->rot.y;
    object->rot.z = model->rot.z;
}

// Angles pointing from one point to another.
void m254_CalcPitchAndYaw(Vec from, Vec to, f32 *out) {
    Vec direction;
    f32 fullRot = 360.0f;
    f32 pitch;
    f32 yaw;

    direction.x = to.x - from.x;
    direction.y = to.y - from.y;
    direction.z = to.z - from.z;
    pitch = atan2df(direction.y, VECMagXZ(&direction));
    if (pitch < 0.0f) {
        pitch += fullRot;
    } else if (pitch >= fullRot) {
        pitch -= fullRot;
    }
    *(out++) = pitch;
    yaw = atan2df(direction.x, direction.z);
    if (yaw < 0.0f) {
        yaw += fullRot;
    } else if (yaw >= fullRot) {
        yaw -= fullRot;
    }
    *(out++) = yaw;
}

// Identity matrix.
void m254_MakeIdentityMtx(f32 *out) {
    s16 i, j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            M_ID(out, i, j) = 0.0f;
        }
        M_ID(out, i, i) = 1.0f;
    }
}

// Rotation matrix about X.
void m254_MakeRotXMtx(f32 *out, f32 angle) {
    m254_MakeIdentityMtx(out);
    M_ID(out, 1, 1) = cosdf(angle);
    M_ID(out, 1, 2) = sindf(angle);
    M_ID(out, 2, 1) = -sindf(angle);
    M_ID(out, 2, 2) = cosdf(angle);
}

// Rotation matrix about Y.
void m254_MakeRotYMtx(f32 *out, f32 angle) {
    m254_MakeIdentityMtx(out);
    M_ID(out, 0, 0) = cosdf(angle);
    M_ID(out, 0, 2) = -sindf(angle);
    M_ID(out, 2, 0) = sindf(angle);
    M_ID(out, 2, 2) = cosdf(angle);
}

// Multiply two matrices.
void m254_MultiplyMtx(f32 *a, f32 *b, f32 *out) {
    s16 i, j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            M_ID(out, i, j) = M_ID(a, i, 0) * M_ID(b, 0, j) + M_ID(a, i, 1) * M_ID(b, 1, j) + M_ID(a, i, 2) * M_ID(b, 2, j) + M_ID(a, i, 3) * M_ID(b, 3, j);
        }
    }
}

// Turn an offset by a matrix.
void m254_RotateOffset(f32 *mtx, Vec *offset, f32 *out) {
    *(out++) = offset->x * M_ID(mtx, 0, 0) + offset->y * M_ID(mtx, 1, 0) + offset->z * M_ID(mtx, 2, 0);
    *(out++) = offset->x * M_ID(mtx, 0, 1) + offset->y * M_ID(mtx, 1, 1) + offset->z * M_ID(mtx, 2, 1);
    *(out++) = offset->x * M_ID(mtx, 0, 2) + offset->y * M_ID(mtx, 1, 2) + offset->z * M_ID(mtx, 2, 2);
}
