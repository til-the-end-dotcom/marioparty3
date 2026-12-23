#include "overlays/ovl_39.h"
#include "gcc/memory.h"
#include "game/esprite.h"
#include "game/sprite.h"
#include "mallocblock.h"
#include "macros.h"

#define FUNC_GRP_MAX 5
#define SPRITES_MAX 8
#define ANIMMDL_MAX 8
#define BILLS_MAX 2
#define COLLIDERS_MAX 2

#define VECMagXZ(a) sqrtf(((a)->x * (a)->x) + ((a)->z * (a)->z))
#define M_ID(m, i, j) ((m)[(i) * 4 + (j)])

// 14EA0
void Hu3DMtxRotApply(f32 *, f32, f32, f32);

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

void m257_SortFuncGroup(FuncGroup *group);
s32 m257_CreateStripBillModel(HuSprite_Unk84_Struct *image, f32 alpha);
s32 m257_CreateFrameBillModel(HuSprite_Unk84_Struct *image, f32 alpha);
void m257_BillModelFrameSet(u16 modelId, HuSprite_Unk84_Struct *image, u16 frame);
s16 m257_BillModelVtxSet(HuSprite_Unk84_Struct *image, HmfData *hmf, f32 scale, u16 offsetX, u16 offsetY);
void m257_UpdateColliders(FuncGroupContext *groupCtx, FuncContext *ctx);
f32 m257_CalcSideOfEdge(QuadCollider *collider, ModelTracker *model, Vec *a, Vec *b);

BillboardData *m257_billboards BSS;
FuncGroup *m257_funcGroups BSS;
SpriteData *m257_sprites BSS;
AnimModelData *m257_animModels BSS;
QuadCollider *m257_colliders BSS;

// TODO: the following arrays work but trigger multiple warnings: "missing braces around
// initializer" Ideally we should use these and remove the u32 arrays below.
/*
Gfx m257_billModeDL[] = {
    gsSPSegment(0x00, 0x00000000),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPPipelineMode(G_PM_1PRIMITIVE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTileSize(G_TX_RENDERTILE, 0, 0, 0, 0),
    gsDPSetTileSize(1, 0, 0, 0, 0),
    gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_4b, 0, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD),
    gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_4b, 0, 0x0000, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetCombineMode(G_CC_SHADE, G_CC_SHADE),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetDepthSource(G_ZS_PIXEL),
    gsDPSetRenderMode(G_RM_OPA_SURF, G_RM_OPA_SURF2),
    gsDPNoOp(),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPPipeSync(),
    gsSPEndDisplayList()
};

Gfx D_8010E568_tick_tock_hop[] = {
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA),
    gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_OFF),
    gsSPSetGeometryMode(G_SHADE | G_SHADING_SMOOTH),
    gsSPEndDisplayList()
};

Gfx D_8010E588_tick_tock_hop[] = {
    gsSPDisplayList(D_8010E568_tick_tock_hop),
    gsSPDisplayList(m257_billModeDL),
    gsSPEndDisplayList()
};

Gfx m257_billSetupDL[] = {
    gsDPPipeSync(),
    gsSPDisplayList(D_8010E588_tick_tock_hop),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPSetGeometryMode(G_ZBUFFER | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH),
    gsDPSetBlendColor(0x00, 0x00, 0x00, 0x00),
    gsDPSetPrimColor(0, 0, 0x00, 0x00, 0x00, 0xFF),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList()
};
*/

u32 m257_billModeDL[] = {
    0xDB060000, 0x00000000, 0xE7000000, 0x00000000, 0xE3000A01, 0x00000000, 0xE3000800, 0x00800000,
    0xE3000F00, 0x00000000, 0xE3001001, 0x00000000, 0xE3000D01, 0x00000000, 0xE3000C00, 0x00000000,
    0xF2000000, 0x00000000, 0xF2000000, 0x01000000, 0xF5000000, 0x00000000, 0xF5000000, 0x01000000,
    0xE3001201, 0x00002000, 0xE3001402, 0x00000C00, 0xFCFFFFFF, 0xFFFE793C, 0xE3001700, 0x00000000,
    0xE2001E01, 0x00000000, 0xE2001D00, 0x00000000, 0xE200001C, 0x0F0A4000, 0x00000000, 0x00000000,
    0xE3001801, 0x000000C0, 0xE7000000, 0x00000000, 0xDF000000, 0x00000000, 0xD9000000, 0x00000000,
    0xD7000000, 0x00000000, 0xD9FFFFFF, 0x00200004, 0xDF000000, 0x00000000, 0xDE000000, 0x8010E568,
    0xDE000000, 0x8010E4B0, 0xDF000000, 0x00000000
};

u32 m257_billSetupDL[] = {
    0xE7000000, 0x00000000, 0xDE000000, 0x8010E588, 0xE3000A01, 0x00000000, 0xD9FFFFFF, 0x00220401,
    0xF9000000, 0x00000000, 0xFA000000, 0x000000FF, 0xD7000002, 0xFFFFFFFF, 0xDF000000, 0x00000000
};

u8 m257_quadEdges[][3] = { { 0, 1 }, { 1, 2 }, { 2, 3 }, { 3, 0 } };

// Allocate the sprite, animated model, billboard and function group tables.
void m257_CreateSystem(void) {
    m257_sprites = HuMemAllocTag(SPRITES_MAX * sizeof(SpriteData), 31000);
    memset(m257_sprites, 0, SPRITES_MAX * sizeof(SpriteData));
    m257_animModels = HuMemAllocTag(ANIMMDL_MAX * sizeof(AnimModelData), 31000);
    memset(m257_animModels, 0, ANIMMDL_MAX * sizeof(AnimModelData));
    m257_billboards = HuMemAllocTag(BILLS_MAX * sizeof(BillboardData), 31000);
    memset(m257_billboards, 0, BILLS_MAX * sizeof(BillboardData));
    m257_funcGroups = HuMemAllocTag(5 * sizeof(FuncGroup), 31000);
}

// Set up a group of functions that run in priority order.
FuncGroup *m257_CreateFuncGroup(omObjData *object, s8 groupId, s16 maxModels, s16 maxFuncs) {
    FuncGroup *group;

    if (groupId >= FUNC_GRP_MAX) {
        return NULL;
    }
    group = &m257_funcGroups[groupId];
    if (maxFuncs != 0) {
        group->funcCtx = HuMemAllocTag(maxFuncs * sizeof(FuncContext), 31000);
        memset(group->funcCtx, 0, maxFuncs * sizeof(FuncContext));
        group->order = HuMemAllocTag((maxFuncs + 1) * sizeof(FuncOrder), 31000);
    }
    group->maxFuncs = maxFuncs;
    group->groupCtx = HuMemAllocTag(sizeof(FuncGroupContext), 31000);
    if (maxModels != 0) {
        group->groupCtx->modelIds = HuMemAllocTag(maxModels * sizeof(s16), 31000);
        memset(group->groupCtx->modelIds, 0, maxModels * sizeof(s16));
    }
    group->groupCtx->maxModels = maxModels;
    group->sort = TRUE;
    group->groupCtx->object = object;
    return group;
}

// Add a function to a group. Returns its slot, or -1 if the group is full.
s16 m257_SetFunc(s8 groupId, s32 prio, void *data, void (*func)(FuncGroupContext *, FuncContext *), s8 tag) {
    FuncGroup *group = &m257_funcGroups[groupId];
    FuncContext *ctx = group->funcCtx;
    s16 maxFuncs = group->maxFuncs;
    s16 i;

    for (i = 0; i < maxFuncs; i++, ctx++) {
        if (!ctx->set) {
            ctx->set = TRUE;
            ctx->prio = prio;
            ctx->id = i;
            ctx->tag = tag;
            ctx->state = 0;
            ctx->data = data;
            ctx->func = func;
            break;
        }
    }
    if (i == maxFuncs) {
        osSyncPrintf("SetFunc Error %d!\n", groupId);
        return -1;
    }
    group->sort = TRUE;
    return i;
}

// Remove one function.
void m257_ResetFunc(s8 groupId, FuncContext *ctx) {
    memset(ctx, 0, sizeof(FuncContext));
    m257_funcGroups[groupId].sort = TRUE;
}

// Remove every function with a given tag.
void m257_ResetFuncTag(s8 groupId, s8 tag) {
    FuncGroup *group = &m257_funcGroups[groupId];
    FuncContext *ctx;
    s16 i;

    ctx = group->funcCtx;
    for (i = 0; i < group->maxFuncs; i++, ctx++) {
        if (ctx->tag == tag) {
            m257_ResetFunc(groupId, ctx);
        }
    }
}

// Remove every function in a group.
void m257_ResetFuncGroup(s8 groupId) {
    FuncGroup *group = &m257_funcGroups[groupId];

    memset(group->funcCtx, 0, group->maxFuncs * sizeof(FuncContext));
    group->sort = TRUE;
}

// Run a group's functions in order.
void m257_UpdateFuncGroup(s8 groupId) {
    FuncGroup *group = &m257_funcGroups[groupId];
    FuncContext *ctx;
    s8 orderId;

    if (group->sort) {
        m257_SortFuncGroup(group);
    }
    orderId = 0;
    while (group->order[orderId].next != -1) {
        orderId = group->order[orderId].next;
        ctx = &group->funcCtx[group->order[orderId].id];
        if (ctx->set) {
            ctx->func(group->groupCtx, ctx);
        }
    }
}

// Rebuild a group's run order. Each function goes right after the first one with a lower
// priority, or to the front if there is none.
void m257_SortFuncGroup(FuncGroup *group) {
    FuncOrder *order = group->order;
    FuncContext *currCtx = group->funcCtx;
    s16 orderId;
    s16 prevId;
    s16 i, j;

    order[0].next = -1;
    orderId = 1;
    for (i = 0; i < group->maxFuncs; i++, currCtx++) {
        if (!currCtx->set) {
            continue;
        }
        prevId = j = 0;
        while (order[j].next != -1) {
            j = order[j].next;
            if (order[j].prio < currCtx->prio) {
                prevId = j;
                break;
            }
        }
        order[orderId].id = i;
        order[orderId].prio = currCtx->prio;
        order[orderId].next = order[prevId].next;
        order[orderId].prev = prevId;
        order[prevId].next = orderId;
        if (order[orderId].next != -1) {
            order[order[orderId].next].prev = orderId;
        }
        orderId++;
    }
    group->sort = FALSE;
}

// Create a sprite, hidden. Returns its index.
s16 m257_SetSprite(u16 prio, s32 dir, s32 file, u16 animFlag, s32 attr) {
    SpriteData *sprite;
    HuSprite *huSprite;
    s16 i;

    sprite = m257_sprites;
    for (i = 0; i < SPRITES_MAX; i++, sprite++) {
        if (sprite->state == SPRITE_STATE_NOTSET) {
            sprite->image = espFileLoad((dir << 16) | file); // esprite.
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
            m257_SetSpriteDispOff(i);
            break;
        }
    }
    return i;
}

// Show a sprite at a screen position.
void m257_SetSpriteDispOn(s16 spriteId, s32 posX, s32 posY) {
    SpriteData *sprite = &m257_sprites[spriteId];

    if (sprite->state != SPRITE_STATE_NOTSET) {
        HuSprImageSet(sprite->groupId, 0, 0);
        HuSprAttrReset(sprite->groupId, 0, 0x8000);
        HuSprPosSet(sprite->groupId, 0, posX, posY);
        sprite->state = SPRITE_STATE_VISIBLE;
    }
}

// Hide a sprite.
void m257_SetSpriteDispOff(s16 spriteId) {
    SpriteData *sprite = &m257_sprites[spriteId];

    if (sprite->state != SPRITE_STATE_NOTSET) {
        HuSprAttrSet(sprite->groupId, 0, 0x8000);
        sprite->state = SPRITE_STATE_INVISIBLE;
    }
}

// Hide animated sprites that have reached their last frame.
void m257_UpdateSprites(void) {
    SpriteData *sprite;
    s16 i;

    sprite = m257_sprites;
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
s32 m257_SetAnimModel(s32 dir, s32 file, f32 freq, s32 attr, s32 modelAttr) {
    AnimModelData *animModel;
    HmfModel *hmfModel;
    s16 i;

    animModel = m257_animModels;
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
s32 m257_SetAnimModelDispOn(s16 animModelId, f32 posX, f32 posY, f32 posZ, f32 rotX, f32 rotY, f32 rotZ, f32 scale, f32 animStart) {
    AnimModelData *animModel;
    HmfModel *hmfModel;

    if (animModelId >= ANIMMDL_MAX) {
        return FALSE;
    }
    if (!m257_animModels[animModelId].set) {
        return FALSE;
    }
    animModel = &m257_animModels[animModelId];
    hmfModel = &HmfModelData[animModel->modelId];
    if ((hmfModel->attr & 4) && animModel->state == ANIMMDL_STATE_INVISIBLE) {
        Hu3DModelPosSet(animModel->modelId, posX, posY, posZ);
        Hu3DModelRotSet(animModel->modelId, rotX, rotY, rotZ);
        Hu3DModelScaleSet(animModel->modelId, scale, scale, scale);
        if (animStart == 0.0f) {
            Hu3DModelAttrChange(animModel->modelId, 4, 0);
            animModel->state = ANIMMDL_STATE_ANIM;
            animModel->animStart = 0.0f;
            animModel->animTimer = 0.0f;
            hmfModel->motionSpeed = animModel->freq;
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
void m257_UpdateAnimModels(void) {
    AnimModelData *animModel;
    HmfModel *hmfModel;
    s16 i;

    animModel = m257_animModels;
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

// Create a billboard from a sprite file. Returns its index.
s32 m257_SetBill(s32 dir, s32 file, s32 attr) {
    BillboardData *bill;
    s16 esprite;
    s16 i;

    bill = m257_billboards;
    for (i = 0; i < BILLS_MAX; i++, bill++) {
        if (!bill->set) {
            bill->image = esprite = espFileLoad((dir << 16) | file);
            if (attr & BILL_ATTR_01) {
                bill->modelId = m257_CreateFrameBillModel(HuSprResGet(esprite), 1.0f);
            } else {
                bill->modelId = m257_CreateStripBillModel(HuSprResGet(esprite), 1.0f);
            }
            if (attr & BILL_ATTR_DISPOFF) {
                Hu3DModelAttrChange(bill->modelId, 4, 4);
            }
            bill->posX = &HmfModelData[bill->modelId].pos.x;
            bill->posY = &HmfModelData[bill->modelId].pos.y;
            bill->posZ = &HmfModelData[bill->modelId].pos.z;
            bill->attr = attr;
            bill->duration = HuSprResGet(esprite)->imageNum;
            bill->timer = 0;
            bill->set = TRUE;
            break;
        }
    }
    if (i == BILLS_MAX) {
        osSyncPrintf("SetBill Error! \n");
    }
    return i;
}

// Show a billboard at a fixed position.
void m257_SetBillDispOn(s16 billId, f32 posX, f32 posY, f32 posZ) {
    if (billId < BILLS_MAX) {
        HmfModel *model = &HmfModelData[m257_billboards[billId].modelId];

        model->pos.x = posX;
        model->pos.y = posY;
        model->pos.z = posZ;
        Hu3DModelAttrChange(m257_billboards[billId].modelId, 4, 0);
        m257_billboards[billId].attr &= ~(BILL_ATTR_DISPOFF | BILL_ATTR_REF);
    }
}

// Show a billboard that follows the given coordinates.
void m257_SetBillDispOnRef(s16 billId, f32 *posX, f32 *posY, f32 *posZ) {
    if (billId < BILLS_MAX) {
        HmfModel *model = &HmfModelData[m257_billboards[billId].modelId];

        if (posX != NULL) {
            m257_billboards[billId].posX = posX;
        } else {
            m257_billboards[billId].posX = &model->pos.x;
        }
        if (posY != NULL) {
            m257_billboards[billId].posY = posY;
        } else {
            m257_billboards[billId].posY = &model->pos.y;
        }
        if (posZ != NULL) {
            m257_billboards[billId].posZ = posZ;
        } else {
            m257_billboards[billId].posZ = &model->pos.z;
        }
        Hu3DModelAttrChange(m257_billboards[billId].modelId, 4, 0);
        m257_billboards[billId].attr &= ~(BILL_ATTR_DISPOFF | BILL_ATTR_REF);
        m257_billboards[billId].attr |= BILL_ATTR_REF;
    }
}

// Get a billboard's data.
BillboardData *m257_GetBill(s16 billId) {
    if (billId >= BILLS_MAX) {
        return NULL;
    }
    return &m257_billboards[billId];
}

// Get a billboard's model.
HmfModel *m257_GetBillModel(s16 billId) {
    if (billId >= BILLS_MAX) {
        return NULL;
    }
    return &HmfModelData[m257_billboards[billId].modelId];
}

// Turn billboards to the camera and advance their animation.
void m257_UpdateBills(void) {
    BillboardData *bill;
    HmfModel *model;
    s16 i;

    bill = m257_billboards;
    for (i = 0; i < BILLS_MAX; i++, bill++) {
        if (!bill->set || (bill->attr & BILL_ATTR_DISPOFF)) {
            continue;
        }
        model = &HmfModelData[bill->modelId];
        if (bill->attr & BILL_ATTR_REF) {
            model->pos.x = *bill->posX;
            model->pos.y = *bill->posY;
            model->pos.z = *bill->posZ;
        }
        model->rot.x = CRot.x;
        model->rot.y = CRot.y;
        m257_MakeIdentityMtx(model->mtx);
        Hu3DMtxRotApply(model->mtx, 0.0f, 0.0f, CRot.z);
        if (bill->attr & BILL_ATTR_01) {
            if (bill->attr & BILL_ATTR_ANIM) {
                m257_BillModelFrameSet(bill->modelId, HuSprResGet(bill->image), bill->timer);
                bill->timer++;
                if (bill->timer >= bill->duration) {
                    if (bill->attr & BILL_ATTR_LOOP) {
                        bill->timer = 0;
                    } else {
                        bill->timer = 0;
                        bill->attr |= BILL_ATTR_DISPOFF;
                        Hu3DModelAttrChange(bill->modelId, 4, 4);
                    }
                }
            }
        }
    }
}

// Make a still billboard model, drawing the image as a stack of strips.
// Similar to m254_CreateStripBillModel (ovl_36/M254)
s32 m257_CreateStripBillModel(HuSprite_Unk84_Struct *image, f32 alpha) {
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
    stripCount = m257_BillModelVtxSet(image, hmf, 1.0f, 0, 0x64);
    gSPDisplayList(dl++, osVirtualToPhysical(m257_billSetupDL));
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
// Similar to m254_CreateFrameBillModel (ovl_36/M254)
s32 m257_CreateFrameBillModel(HuSprite_Unk84_Struct *image, f32 alpha) {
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
    m257_BillModelVtxSet(image, hmf, 1.0f, 0, 0x1E);
    gSPDisplayList(dl++, osVirtualToPhysical(m257_billSetupDL));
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

// Make a billboard model whose image and color can be changed. Nothing in this overlay calls it.
// Identical to m254_CreateTintBillModel (ovl_36/M254)
s16 m257_CreateTintBillModel(HuSprite_Unk84_Struct *image, RGBA *color) {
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
    m257_BillModelVtxSet(image, hmf, 1.0f, 0, 0);
    gSPDisplayList(dl++, osVirtualToPhysical(m257_billSetupDL));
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
// Identical to m254_BillModelFrameSet (ovl_36/M254)
void m257_BillModelFrameSet(u16 modelId, HuSprite_Unk84_Struct *image, u16 frame) {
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
// Identical to m254_BillModelFrameColorSet (ovl_36/M254)
void m257_BillModelFrameColorSet(u16 modelId, HuSprite_Unk84_Struct *image, u16 frame, RGBA *color) {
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
// Similar to m254_BillModelVtxSet (ovl_36/M254)
s16 m257_BillModelVtxSet(HuSprite_Unk84_Struct *image, HmfData *hmf, f32 scale, u16 offsetX, u16 offsetY) {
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
    halfW = (f64)(width * 0x64) * scale / 32.0;
    halfH = (f64)(height * 0x64) * scale / 32.0;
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

// Allocate the colliders and start checking them.
void m257_CreateColliders(FuncGroupContext *groupCtx, FuncContext *ctx) {
    m257_colliders = HuMemAllocTag(COLLIDERS_MAX * sizeof(QuadCollider), 31000);
    memset(m257_colliders, 0, COLLIDERS_MAX * sizeof(QuadCollider));
    ctx->func = m257_UpdateColliders;
}

// Add a four-sided collider that moves with a model.
s32 m257_SetCollider(s16 modelId, Quad *baseQuad, f32 height, s16 maxTrackers, s32 attr) {
    HmfModel *model = &HmfModelData[modelId];
    QuadCollider *collider;
    s16 i;

    collider = m257_colliders;
    for (i = 0; i < COLLIDERS_MAX; i++, collider++) {
        if (!collider->set) {
            collider->posX = &model->pos.x;
            collider->posY = &model->pos.y;
            collider->posZ = &model->pos.z;
            collider->rotX = &model->rot.x;
            collider->rotY = &model->rot.y;
            collider->rotZ = &model->rot.z;
            collider->baseQuad = *baseQuad;
            collider->height = height;
            collider->vertexCount = 4;
            if (maxTrackers != 0) {
                collider->modelTrackers = HuMemAllocTag(maxTrackers * sizeof(ModelTracker), 31000);
            }
            collider->maxTrackers = maxTrackers;
            collider->trackerCount = 0;
            collider->attr = attr;
            collider->set = TRUE;
            break;
        }
    }
    if (i == COLLIDERS_MAX) {
        return -1;
    }
    return i;
}

// Add a model to be tested against a collider.
ModelTracker *m257_SetModelTracker(s16 colliderId, s16 modelId) {
    ModelTracker *tracker;
    HmfModel *model;

    if (colliderId >= COLLIDERS_MAX) {
        return NULL;
    }
    if (!m257_colliders[colliderId].set) {
        return NULL;
    }
    if (m257_colliders[colliderId].trackerCount >= m257_colliders[colliderId].maxTrackers) {
        return NULL;
    }
    tracker = &m257_colliders[colliderId].modelTrackers[m257_colliders[colliderId].trackerCount];
    model = &HmfModelData[modelId];
    tracker->posX = &model->pos.x;
    tracker->posY = &model->pos.y;
    tracker->posZ = &model->pos.z;
    m257_colliders[colliderId].trackerCount++;
    return tracker;
}

// Change a collider's shape.
void m257_SetColliderBaseQuad(s16 colliderId, Quad *baseQuad, f32 height) {
    if (colliderId < COLLIDERS_MAX && m257_colliders[colliderId].set) {
        QuadCollider *collider = &m257_colliders[colliderId];

        memcpy(&collider->baseQuad, baseQuad, collider->vertexCount * sizeof(Vec));
        collider->height = height;
    }
}

// Mark which tracked models are inside each collider.
void m257_UpdateColliders(FuncGroupContext *groupCtx, FuncContext *ctx) {
    QuadCollider *collider;
    Vec currQuad[4];
    f32 side;
    s16 i, j, k;

    collider = m257_colliders;
    for (i = 0; i < COLLIDERS_MAX; i++, collider++) {
        if (!collider->set) {
            continue;
        }
        if (collider->attr & COLLIDER_ATTR_DISABLED) {
            for (j = 0; j < collider->trackerCount; j++) {
                collider->modelTrackers[j].colliding = FALSE;
            }
            continue;
        }
        m257_MakeTransformMtx(*collider->posX, *collider->posY, *collider->posZ, *collider->rotX, *collider->rotY, *collider->rotZ, collider->transMtx);
        m257_ApplyTransformMtx(collider->baseQuad.vertices, 4, collider->transMtx, currQuad);
        for (j = 0; j < collider->trackerCount; j++) {
            ModelTracker *model = &collider->modelTrackers[j];

            if (!(collider->attr & COLLIDER_ATTR_HEIGHT_DISABLED)) {
                if (*model->posY > collider->height) {
                    model->colliding = FALSE;
                    continue;
                }
            }
            side = m257_CalcSideOfEdge(collider, model, &currQuad[m257_quadEdges[0][0]], &currQuad[m257_quadEdges[0][1]]);
            if (side == 0.0f) {
                model->colliding = FALSE;
                continue;
            }
            if (side > 0.0f) {
                model->colliding = TRUE;
                for (k = 1; k < 4; k++) {
                    side = m257_CalcSideOfEdge(collider, model, &currQuad[m257_quadEdges[k][0]], &currQuad[m257_quadEdges[k][1]]);
                    if (side == 0.0f) {
                        model->colliding = TRUE;
                        break;
                    }
                    if (side < 0.0f) {
                        model->colliding = FALSE;
                        break;
                    }
                }
            } else {
                model->colliding = TRUE;
                for (k = 1; k < 4; k++) {
                    side = m257_CalcSideOfEdge(collider, model, &currQuad[m257_quadEdges[k][0]], &currQuad[m257_quadEdges[k][1]]);
                    if (side == 0.0f) {
                        model->colliding = TRUE;
                        break;
                    }
                    if (side > 0.0f) {
                        model->colliding = FALSE;
                        break;
                    }
                }
            }
        }
    }
}

// Which side of an edge a model is on, seen from above.
// TODO: doesn't work with -Wa,--vr4300mul-off.
f32 m257_CalcSideOfEdge(QuadCollider *collider, ModelTracker *model, Vec *a, Vec *b) {
    Vec modelPos;
    Vec ma;
    Vec mb;

    modelPos.x = *model->posX;
    modelPos.z = *model->posZ;
    ma.x = a->x - modelPos.x;
    ma.z = a->z - modelPos.z;
    mb.x = b->x - modelPos.x;
    mb.z = b->z - modelPos.z;
    return ma.z * mb.x - ma.x * mb.z;
}

// Step a value from start to end. Returns TRUE on arriving.
u8 m257_CalcLerp(f32 *out, u8 *timer, f32 start, f32 end, f32 duration) {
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
f32 m257_CalcQuadraticBezier(f32 t, f32 p0, f32 p1, f32 p2) {
    if (t > 1.0f) {
        t = 1.0f;
    }
    return (1.0f - t) * (1.0f - t) * p0 + 2.0f * (1.0f - t) * t * p1 + t * t * p2;
}

// Fisher-Yates shuffle on [0, n-1].
void m257_MakeRandPermutation(s16 *out, s16 n) {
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
void m257_SyncWithModel(omObjData *object) {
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
// TODO: doesn't work with -Wa,--vr4300mul-off.
void m257_CalcPitchAndYaw(Vec from, Vec to, f32 *out) {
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

// Wrap two angles so they are no more than 180 degrees apart.
void m257_MinimizeAngleDiff(f32 *a, f32 *b) {
    f32 diff;

    while (*b < 0.0f) {
        *b += 360.0f;
    }
    while (*b >= 360.0f) {
        *b -= 360.0f;
    }
    while (*a < 0.0f) {
        *a += 360.0f;
    }
    while (*a >= 360.0f) {
        *a -= 360.0f;
    }
    diff = ABS(*b - *a);
    if (diff > 180.0f) {
        if (*a < *b) {
            *b -= 360.0f;
        } else {
            *a -= 360.0f;
        }
    }
}

// Identity matrix.
void m257_MakeIdentityMtx(f32 *out) {
    s16 i, j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            M_ID(out, i, j) = 0.0f;
        }
        M_ID(out, i, i) = 1.0f;
    }
}

// Translation matrix.
void m257_MakeTranslationMtx(f32 *out, f32 x, f32 y, f32 z) {
    m257_MakeIdentityMtx(out);
    M_ID(out, 3, 0) = x;
    M_ID(out, 3, 1) = y;
    M_ID(out, 3, 2) = z;
}

// Rotation matrix about X.
void m257_MakeRotXMtx(f32 *out, f32 angle) {
    m257_MakeIdentityMtx(out);
    M_ID(out, 1, 1) = cosdf(angle);
    M_ID(out, 1, 2) = sindf(angle);
    M_ID(out, 2, 1) = -sindf(angle);
    M_ID(out, 2, 2) = cosdf(angle);
}

// Rotation matrix about Y.
void m257_MakeRotYMtx(f32 *out, f32 angle) {
    m257_MakeIdentityMtx(out);
    M_ID(out, 0, 0) = cosdf(angle);
    M_ID(out, 0, 2) = -sindf(angle);
    M_ID(out, 2, 0) = sindf(angle);
    M_ID(out, 2, 2) = cosdf(angle);
}

// Multiply two matrices.
void m257_MultiplyMtx(f32 *a, f32 *b, f32 *out) {
    s16 i, j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            M_ID(out, i, j) = M_ID(a, i, 0) * M_ID(b, 0, j) + M_ID(a, i, 1) * M_ID(b, 1, j) + M_ID(a, i, 2) * M_ID(b, 2, j) + M_ID(a, i, 3) * M_ID(b, 3, j);
        }
    }
}

// Multiply a matrix's translation by its rotation part. Nothing in this overlay calls it.
void m257_MtxMulTranslation(f32 *arg0, f32 *out) {
    *(out++) = M_ID(arg0, 3, 0) * M_ID(arg0, 0, 0) + M_ID(arg0, 3, 1) * M_ID(arg0, 1, 0) + M_ID(arg0, 3, 2) * M_ID(arg0, 2, 0);
    *(out++) = M_ID(arg0, 3, 0) * M_ID(arg0, 0, 1) + M_ID(arg0, 3, 1) * M_ID(arg0, 1, 1) + M_ID(arg0, 3, 2) * M_ID(arg0, 2, 1);
    *(out++) = M_ID(arg0, 3, 0) * M_ID(arg0, 0, 2) + M_ID(arg0, 3, 1) * M_ID(arg0, 1, 2) + M_ID(arg0, 3, 2) * M_ID(arg0, 2, 2);
}

// Matrix for a position and X and Y rotation. rotZ is ignored.
void m257_MakeTransformMtx(f32 transX, f32 transY, f32 transZ, f32 rotX, f32 rotY, f32 rotZ, f32 *out) {
    f32 translationMtx[16];
    f32 rotXMtx[16];
    f32 rotYMtx[16];
    f32 rotMtx[16];

    m257_MakeTranslationMtx(translationMtx, transX, transY, transZ);
    m257_MakeRotXMtx(rotXMtx, rotX);
    m257_MakeRotYMtx(rotYMtx, rotY);
    m257_MultiplyMtx(rotXMtx, rotYMtx, rotMtx);
    m257_MultiplyMtx(rotMtx, translationMtx, out);
}

// Transform a list of points.
void m257_ApplyTransformMtx(Vec *in, s16 n, f32 *mtx, Vec *out) {
    s16 i;

    for (i = 0; i < n; i++) {
        out[i].x = (M_ID(mtx, 3, 0) + in[i].x) * M_ID(mtx, 0, 0) + (M_ID(mtx, 3, 1) + in[i].y) * M_ID(mtx, 1, 0) + (M_ID(mtx, 3, 2) + in[i].z) * M_ID(mtx, 2, 0);
        out[i].y = (M_ID(mtx, 3, 0) + in[i].x) * M_ID(mtx, 0, 1) + (M_ID(mtx, 3, 1) + in[i].y) * M_ID(mtx, 1, 1) + (M_ID(mtx, 3, 2) + in[i].z) * M_ID(mtx, 2, 1);
        out[i].z = (M_ID(mtx, 3, 0) + in[i].x) * M_ID(mtx, 0, 2) + (M_ID(mtx, 3, 1) + in[i].y) * M_ID(mtx, 1, 2) + (M_ID(mtx, 3, 2) + in[i].z) * M_ID(mtx, 2, 2);
    }
}
