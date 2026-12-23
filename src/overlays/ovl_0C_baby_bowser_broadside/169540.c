#include "common.h"

extern u8 Hu3DBufNo;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} RGBA;

typedef struct BabyBowserBroadsideSprite {
    /* 0x00 */ s8 active;
    /* 0x01 */ u8 sprite;
    /* 0x02 */ u8 file;
    /* 0x04 */ u16 frameCount;
    /* 0x06 */ s16 alpha;
} BabyBowserBroadsideSprite; // sizeof 0x8

void m212_SetSpriteDispOff(s16 id);

extern BabyBowserBroadsideSprite *m212_sprites;

typedef struct BroadsideFuncList {
    /* 0x00 */ char unk_00[4];
    /* 0x04 */ void *funcs;
    /* 0x08 */ s16 maxFuncs;
    /* 0x0A */ char unk_0A[6];
    /* 0x10 */ u8 sort;     // set when the run order must be rebuilt
    /* 0x11 */ char unk_11[3];
} BroadsideFuncList; // sizeof 0x14

extern BroadsideFuncList *m212_funcGroups;

typedef struct BroadsideBillModel {
    /* 0x00 */ s8 set;
    /* 0x04 */ s32 attr;
    /* 0x08 */ s16 id;
    /* 0x0A */ u8 file;
    /* 0x0C */ s16 model;
    /* 0x0E */ s16 duration;
    /* 0x10 */ s16 timer;
    /* 0x14 */ f32 *posX;
    /* 0x18 */ f32 *posY;
    /* 0x1C */ f32 *posZ;
    /* 0x20 */ RGBA color;
} BroadsideBillModel;
extern BroadsideBillModel *m212_billModels;

typedef struct BroadsideTask {
    /* 0x00 */ char unk00[0x40];
    /* 0x40 */ void (*func)(void);
} BroadsideTask;
typedef struct BroadsidePlane {
    /* 0x00 */ Vec dir;
    /* 0x0C */ f32 dist;
    /* 0x10 */ s8 axis;
} BroadsidePlane; // sizeof 0x14
typedef struct BroadsideShape {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s8 active;
    /* 0x05 */ char unk05[3];
    /* 0x08 */ f32 *x;
    /* 0x0C */ f32 *y;
    /* 0x10 */ f32 *z;
    /* 0x14 */ f32 *rotX;
    /* 0x18 */ f32 *rotY;
    /* 0x1C */ f32 *rotZ;
    /* 0x20 */ f32 mtx[4][4];
    /* 0x60 */ Vec points[4];
    /* 0x90 */ Vec world[4];
    /* 0xC0 */ s16 count;
    /* 0xC2 */ char unkC2[2];
    /* 0xC4 */ f32 height;
    /* 0xC8 */ BroadsidePlane plane;
    /* 0xDC */ f32 radius;
    /* 0xE0 */ s16 parent;
    /* 0xE2 */ char unkE2[2];
} BroadsideShape; // sizeof 0xE4
extern BroadsideShape *m212_colliders;
void m212_UpdateColliders(void);

void m212_MakeIdentityMtx(HuMtx4F);

typedef struct BroadsideBallInit {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s16 *shapes;  // shape indexes to test, from entry 1; -1 none
    /* 0x08 */ s16 count;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec vel;
    /* 0x24 */ f32 radius;
    /* 0x28 */ s16 model;
} BroadsideBallInit;

s16 m212_BillModelVtxSet(HuSprite_Unk84_Struct *anim, HmfData *hmf, f32 scale, u16 xOfs, u16 yOfs);
extern Gfx m212_billSetupGfx[];

extern s16 Hu3DMallocTag;
extern u8 Hu3DBufNum;
extern HmfModel *HmfModelData;
extern void *HuMemAllocTag(s32 size, s16 tag);

extern Vec CRot;
void Hu3DMtxRotApply(f32 *, f32, f32, f32);

typedef struct {
    /* 0x00 */ s8 s8[16];
    /* 0x10 */ s16 s16[8];
    /* 0x20 */ f32 f32[4];
} Work; // Size 0x30

typedef struct {
    /* 0x00 */ omObjData *object;
    /* 0x04 */ s16 *modelIds;
    /* 0x08 */ s16 maxModels;
} FuncGroupContext; // Size 0xC

typedef struct func_context {
    /* 0x00 */ s8 set;
    /* 0x02 */ s16 id;
    /* 0x04 */ s8 state;
    /* 0x05 */ s8 tag;
    /* 0x08 */ s32 prio;
    /* 0x0C */ Work work;
    /* 0x3C */ void *data;
    /* 0x40 */ void (*func)(FuncGroupContext *, struct func_context *);
} FuncContext; // Size 0x44

typedef struct {
    /* 0x00 */ u32 prio;
    /* 0x04 */ s16 next;
    /* 0x06 */ s16 prev;
    /* 0x08 */ s16 id;
} FuncOrder; // Size 0xC

typedef struct {
    /* 0x00 */ FuncGroupContext *groupCtx;
    /* 0x04 */ FuncContext *funcCtx;
    /* 0x08 */ s16 maxFuncs;
    /* 0x0C */ FuncOrder *order;
    /* 0x10 */ s8 sort;
} FuncGroup; // Size 0x14

typedef struct BroadsideAnimModel {
    /* 0x00 */ s8 set;
    /* 0x01 */ char unk01[3];
    /* 0x04 */ s32 flags;
    /* 0x08 */ s8 state;
    /* 0x09 */ char unk09;
    /* 0x0A */ s16 number;
    /* 0x0C */ s16 model;
    /* 0x0E */ char unk0E[2];
    /* 0x10 */ f32 speed;
    /* 0x14 */ f32 timer;
    /* 0x18 */ f32 delay;
} BroadsideAnimModel;
extern BroadsideAnimModel *m212_animModels;

#define VECMagXZ(a) sqrtf(((a)->x * (a)->x) + ((a)->z * (a)->z))

void m212_SortFuncGroup(FuncGroup *group);

void *memcpy(void *, const void *, unsigned int);
void m212_CalcPlane(Vec *points, BroadsidePlane *plane);

void m212_MakeModelMtx(f32, f32, f32, f32, f32, f32, f32 (*)[4]);
void m212_TransformPoints(Vec *, s16, f32 (*)[4], Vec *);

// Allocate the sprite, model and function tables.
void m212_CreateSystem(void) {
    m212_sprites = HuMemAllocTag(14 * sizeof(BabyBowserBroadsideSprite), 0x7918);
    memset(m212_sprites, 0, 14 * sizeof(BabyBowserBroadsideSprite));
    m212_animModels = HuMemAllocTag(0x1C0, 0x7918);
    memset(m212_animModels, 0, 0x1C0);
    m212_billModels = HuMemAllocTag(8 * sizeof(BroadsideBillModel), 0x7918);
    memset(m212_billModels, 0, 8 * sizeof(BroadsideBillModel));
    m212_funcGroups = HuMemAllocTag(7 * sizeof(BroadsideFuncList), 0x7918);
}

// Set up an empty function group.
FuncGroup *m212_InitFuncGroup(omObjData *object, s8 groupId, s16 maxModels, s16 maxFuncs) {
    FuncGroup *group;

    if (groupId >= 7) {
        return NULL;
    }
    group = (FuncGroup *)&m212_funcGroups[groupId];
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

// Add a function to a group.
s16 m212_SetFunc(s8 id, s32 prio, void *data, void *func, u8 tag) {
    BroadsideFuncList *list = &m212_funcGroups[id];
    FuncContext *ctx = list->funcs;
    s16 i;
    s16 count;

    for (i = 0, count = list->maxFuncs; i < count; i++, ctx++) {
        if (!ctx->set) {
            ctx->set = 1;
            ctx->prio = prio;
            ctx->id = i;
            ctx->tag = tag;
            ctx->state = 0;
            ctx->data = data;
            ctx->func = func;
            break;
        }
    }
    list->sort = 1;
    return i;
}

// Remove one function.
void m212_ResetFunc(s8 id, void *func) {
    memset(func, 0, 0x44);
    m212_funcGroups[id].sort = 1;
}

// Remove every function with a given tag.
void m212_ResetFuncTag(s8 id, s8 tag) {
    BroadsideFuncList *list = &m212_funcGroups[id];
    u8 *p = list->funcs;
    s16 i;

    for (i = 0; i < list->maxFuncs; i++, p += 0x44) {
        if ((s8)p[5] == tag) {
            m212_ResetFunc(id, p);
        }
    }
}

// Remove every function in a group.
void m212_ResetFuncGroup(s8 id) {
    BroadsideFuncList *list = &m212_funcGroups[id];

    memset(list->funcs, 0, list->maxFuncs * 0x44);
    list->sort = 1;
}

// Run a group's functions in priority order.
void m212_UpdateFuncGroup(s8 id) {
    FuncGroup *group = (FuncGroup *)&m212_funcGroups[id];
    FuncContext *ctx;
    s8 i;

    if (group->sort) {
        m212_SortFuncGroup(group);
    }
    i = 0;
    while (group->order[i].next != -1) {
        i = group->order[i].next;
        ctx = &group->funcCtx[group->order[i].id];
        if (ctx->set) {
            ctx->func(group->groupCtx, ctx);
        }
    }
}

// Rebuild a group's run order.
void m212_SortFuncGroup(FuncGroup *group) {
    FuncOrder *order = group->order;
    FuncContext *ctx = group->funcCtx;
    s16 n;
    s16 last;
    s16 i;
    s16 j;
    s16 prev;
    s16 found;

    order[0].next = -1;
    n = 1;
    last = 0;
    for (i = 0; i < group->maxFuncs; i++, ctx++) {
        if (ctx->set == 0) {
            continue;
        }
        prev = last;
        found = 0;
        j = 0;
        while (order[j].next != -1) {
            j = order[j].next;
            if (ctx->prio < order[j].prio) {
                prev = j;
                found = 1;
                break;
            }
        }
        order[n].id = i;
        order[n].prio = ctx->prio;
        if (found) {
            order[n].next = order[order[prev].prev].next;
            order[n].prev = order[prev].prev;
            order[order[prev].prev].next = n;
            order[order[n].next].prev = n;
        } else {
            order[n].next = order[prev].next;
            order[n].prev = prev;
            order[prev].next = n;
            last = n;
        }
        n++;
    }
    group->sort = 0;
}

// Create a sprite, hidden. Returns its index.
s16 m212_SetSprite(u16 prio, s32 dir, s32 file, u16 animated, s32 attr) {
    BabyBowserBroadsideSprite *sprite;
    HuSprite *hu;
    s16 i;

    sprite = m212_sprites;
    for (i = 0; i < 14; i++, sprite++) {
        if (sprite->active == 0) {
            sprite->file = espFileLoad((dir << 16) | file);
            sprite->sprite = HuSprGrpCreate(1, 0);
            sprite->alpha = 0xFF;
            HuSprAttrReset(sprite->sprite, 0, -1);
            HuSprResSet(sprite->sprite, 0, sprite->file, 0);
            HuSprAttrSet(sprite->sprite, 0, attr);
            HuSprAnmModeSet(sprite->sprite, 0, animated);
            HuSprPriSet(sprite->sprite, 0, prio);
            HuSprImageSet(sprite->sprite, 0, 0);
            HuSprAnmSpeedSet(sprite->sprite, 0, 1.0f);
            HuSprScaleSet(sprite->sprite, 0, 1.0f, 1.0f);
            HuSprPosSet(sprite->sprite, 0, 100, 100);
            hu = HuSprGet(sprite->sprite, 0);
            if (animated == 0) {
                sprite->frameCount = 99;
            } else {
                sprite->frameCount = hu->res->imageNum;
            }
            sprite->active = 2;
            m212_SetSpriteDispOff(i);
            break;
        }
    }
    return i;
}

// Show a sprite at a screen position.
void m212_SetSpriteDispOn(s16 id, s32 x, s32 y) {
    BabyBowserBroadsideSprite *entry = &m212_sprites[id];

    if (entry->active != 0) {
        HuSprImageSet(entry->sprite, 0, 0);
        HuSprAttrReset(entry->sprite, 0, 0x8000);
        HuSprPosSet(entry->sprite, 0, x, y);
        entry->active = 2;
    }
}

// Hide a sprite.
void m212_SetSpriteDispOff(s16 id) {
    BabyBowserBroadsideSprite *entry = &m212_sprites[id];

    if (entry->active != 0) {
        HuSprAttrSet(entry->sprite, 0, 0x8000);
        entry->active = 1;
    }
}

// Hide animated sprites that have reached their last frame.
void m212_UpdateSprites(void) {
    BabyBowserBroadsideSprite *sprite;
    s16 i;

    sprite = m212_sprites;
    for (i = 0; i < 14; i++, sprite++) {
        switch (sprite->active) {
            case 2:
                if (HuSprGet(sprite->sprite, 0)->imageNo + 1 >= sprite->frameCount) {
                    HuSprAttrSet(sprite->sprite, 0, 0x8000);
                    HuSprImageSet(sprite->sprite, 0, 0);
                }
                break;
        }
    }
}

// Load an animated model, hidden. Returns its index.
s16 m212_SetAnimModel(s32 dir, s32 file, f32 speed, s16 number, s32 flags, s32 attr) {
    BroadsideAnimModel *entry = m212_animModels;
    HmfModel *m;
    s16 i;

    for (i = 0; i < 16; i++, entry++) {
        if (entry->set == 0) {
            entry->model = ModelRead3((dir << 16) | file, attr);
            Hu3DModelAttrChange(entry->model, 4, 4);
            m = &HmfModelData[entry->model];
            m->motionTime = 0.0f;
            m->motionSpeed = 0.0f;
            if (m->hmf->unk98 != NULL) {
                m->hmf->unk98->unk08 = 0;
            }
            entry->number = number;
            entry->flags = flags;
            entry->speed = speed;
            entry->state = -1;
            entry->set = 1;
            break;
        }
    }
    return i;
}

// Add a linked copy of an animated model, hidden.
s16 m212_LinkAnimModel(s16 model, f32 speed, s16 number, s32 flags) {
    BroadsideAnimModel *entry = m212_animModels;
    HmfModel *m;
    s16 i;

    for (i = 0; i < 16; i++, entry++) {
        if (entry->set == 0) {
            entry->model = Hu3DModelLink(model);
            Hu3DModelAttrChange(entry->model, 4, 4);
            m = &HmfModelData[entry->model];
            m->motionTime = 0.0f;
            m->motionSpeed = 0.0f;
            if (m->hmf->unk98 != NULL) {
                m->hmf->unk98->unk08 = 0;
            }
            entry->number = number;
            entry->flags = flags;
            entry->speed = speed;
            entry->state = -1;
            entry->set = 1;
            break;
        }
    }
    return i;
}

// Index of an idle animated model with a given number, or -1.
s32 m212_FindAnimModel(s16 number) {
    BroadsideAnimModel *entry = m212_animModels;
    s16 i;

    for (i = 0; i < 16; i++, entry++) {
        if (entry->set != 0 && entry->number == number && (HmfModelData[entry->model].attr & 4) && entry->state == -1) {
            goto found;
        }
    }
found:
    if (i == 16) {
        return -1;
    }
    return i;
}

// Show an animated model, starting its animation now or after a delay.
s32 m212_SetAnimModelDispOn(s16 id, f32 posX, f32 posY, f32 posZ, f32 rotX, f32 rotY, f32 rotZ, f32 scale, f32 delay) {
    BroadsideAnimModel *entry;
    HmfModel *m;

    if (id >= 16) {
        return FALSE;
    }
    if (!m212_animModels[id].set) {
        return FALSE;
    }
    entry = &m212_animModels[id];
    m = &HmfModelData[entry->model];
    if ((m->attr & 4) && entry->state == -1) {
        Hu3DModelPosSet(entry->model, posX, posY, posZ);
        Hu3DModelRotSet(entry->model, rotX, rotY, rotZ);
        Hu3DModelScaleSet(entry->model, scale, scale, scale);
        if (delay == 0.0f) {
            Hu3DModelAttrChange(entry->model, 4, 0);
            entry->state = 1;
            entry->delay = 0.0f;
            entry->timer = 0.0f;
            m->motionSpeed = entry->speed;
        } else {
            entry->state = 0;
            entry->delay = delay;
            entry->timer = 0.0f;
        }
        return TRUE;
    }
    return FALSE;
}

// Start delayed animations and restart or hide finished ones.
void m212_UpdateAnimModels(void) {
    BroadsideAnimModel *entry = m212_animModels;
    HmfModel *m;
    s16 i;

    for (i = 0; i < 16; i++, entry++) {
        if (entry->set == 0 || entry->state == -1) {
            continue;
        }
        m = &HmfModelData[entry->model];
        if (entry->state != 0) {
            if (Hu3DMotionData[m->motionNo].unk02 <= m->motionTime) {
                m->motionTime = 0.0f;
                if (m->hmf->unk98 != NULL) {
                    m->hmf->unk98->unk08 = 0;
                }
                if (!(entry->flags & 1)) {
                    Hu3DModelAttrChange(entry->model, 4, 4);
                    entry->state = -1;
                    m->motionSpeed = 0.0f;
                }
            }
        } else if (entry->delay <= entry->timer++) {
            Hu3DModelAttrChange(entry->model, 4, 0);
            entry->state = 1;
            m->motionSpeed = entry->speed;
        }
    }
}

s16 m212_CreateStripBillModel(HuSprite_Unk84_Struct *anim, f32 alpha);
s16 m212_CreateTintBillModel(HuSprite_Unk84_Struct *anim, RGBA *color);

// Create a billboard model in a free slot.
s16 m212_SetBillModel(s32 dir, s32 file, s16 id, s32 attr) {
    BroadsideBillModel *entry = m212_billModels;
    RGBA color = { 0x7F, 0x7F, 0x7F, 0xFF };
    s16 sprite;
    s16 i;

    for (i = 0; i < 8; i++, entry++) {
        if (entry->set == 0) {
            sprite = espFileLoad((dir << 16) | file);
            entry->file = sprite;
            if (attr & 1) {
                entry->model = m212_CreateTintBillModel(HuSprResGet(sprite), &color);
            } else {
                entry->model = m212_CreateStripBillModel(HuSprResGet(sprite), 1.0f);
            }
            if (attr & 8) {
                Hu3DModelAttrChange(entry->model, 4, 4);
            }
            entry->posX = &HmfModelData[entry->model].pos.x;
            entry->posY = &HmfModelData[entry->model].pos.y;
            entry->posZ = &HmfModelData[entry->model].pos.z;
            entry->id = id;
            entry->attr = attr;
            entry->duration = HuSprResGet(sprite)->imageNum;
            entry->timer = 0;
            entry->set = 1;
            break;
        }
    }
    return i;
}

// Index of an idle billboard with a given number, or -1.
s32 m212_FindBillModel(s16 number) {
    BroadsideBillModel *entry = m212_billModels;
    s16 i;

    for (i = 0; i < 8; i++, entry++) {
        if (entry->set != 0 && entry->id == number && (HmfModelData[entry->model].attr & 4) && (entry->attr & 8)) {
            goto found;
        }
    }
found:
    if (i == 8) {
        return -1;
    }
    return i;
}

// Show a billboard at a position in a given color.
void m212_SetBillModelDispOn(s16 id, f32 x, f32 y, f32 z, u8 *color) {
    HmfModel *model;

    if (id < 8) {
        model = &HmfModelData[m212_billModels[id].model];
        model->pos.x = x;
        model->pos.y = y;
        model->pos.z = z;
        Hu3DModelAttrChange(m212_billModels[id].model, 4, 0);
        m212_billModels[id].color.r = color[0];
        m212_billModels[id].color.g = color[1];
        m212_billModels[id].color.b = color[2];
        m212_billModels[id].color.a = color[3];
        m212_billModels[id].attr &= ~0x18;
    }
}

// Show a billboard that follows the given coordinates.
void m212_AttachBillModel(s16 billId, f32 *posX, f32 *posY, f32 *posZ) {
    if (billId < 8) {
        HmfModel *model = &HmfModelData[m212_billModels[billId].model];

        if (posX != NULL) {
            m212_billModels[billId].posX = posX;
        } else {
            m212_billModels[billId].posX = &model->pos.x;
        }
        if (posY != NULL) {
            m212_billModels[billId].posY = posY;
        } else {
            m212_billModels[billId].posY = &model->pos.y;
        }
        if (posZ != NULL) {
            m212_billModels[billId].posZ = posZ;
        } else {
            m212_billModels[billId].posZ = &model->pos.z;
        }
        Hu3DModelAttrChange(m212_billModels[billId].model, 4, 0);
        m212_billModels[billId].attr &= ~0x18;
        m212_billModels[billId].attr |= 0x10;
    }
}

// Billboard slot by index, or NULL.
BroadsideBillModel *m212_GetBillModel(s16 index) {
    if (index >= 8) {
        return NULL;
    }
    return &m212_billModels[index];
}

// Model of a billboard slot, or NULL.
HmfModel *m212_GetBillModelData(s16 index) {
    if (index >= 8) {
        return NULL;
    }
    return &HmfModelData[m212_billModels[index].model];
}

// Turn the shown billboards to the camera and step their animation.
void m212_UpdateBillModels(void) {
    BroadsideBillModel *bill;
    HmfModel *model;
    s16 i;

    bill = m212_billModels;
    for (i = 0; i < 8; i++, bill++) {
        if (!bill->set || (bill->attr & 8)) {
            continue;
        }
        model = &HmfModelData[bill->model];
        if (bill->attr & 0x10) {
            model->pos.x = *bill->posX;
            model->pos.y = *bill->posY;
            model->pos.z = *bill->posZ;
        }
        model->rot.x = CRot.x;
        model->rot.y = CRot.y;
        m212_MakeIdentityMtx(model->mtx);
        Hu3DMtxRotApply(model->mtx, 0.0f, 0.0f, CRot.z);
        if (bill->attr & 1) {
            if (bill->attr & 2) {
                m212_BillModelFrameColorSet((u16)bill->model, HuSprResGet(bill->file), (u16)bill->timer, &bill->color);
                bill->timer++;
                if (bill->timer >= bill->duration) {
                    if (bill->attr & 4) {
                        bill->timer = 0;
                    } else {
                        bill->timer = 0;
                        bill->attr |= 8;
                        Hu3DModelAttrChange(bill->model, 4, 4);
                    }
                }
            }
        }
    }
}

// Make a still billboard model, drawing the image as a stack of strips.
s16 m212_CreateStripBillModel(HuSprite_Unk84_Struct *anim, f32 alpha) {
    HmfData *hmf;
    Gfx *start;
    Gfx *gfx;
    u32 strips;
    s32 size;
    s32 stripBytes;
    s16 model;
    s16 i;

    start = gfx = HuMemAlloc(0x10000);
    model = Hu3DDisplayListModelCreate(0x4C1, start, 4);
    hmf = HmfModelData[model].hmf;
    hmf->unk60->unk50 |= 0x01010000;
    strips = m212_BillModelVtxSet(anim, hmf, 1.0f, 0, 0x64);
    gSPDisplayList(gfx++, osVirtualToPhysical(m212_billSetupGfx));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, alpha * 255.0f);
    gDPPipeSync(gfx++);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    if (anim->palColorNum >= 2) {
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        stripBytes = 0x800;
        if (anim->pixelBits == 4) {
            gDPLoadTLUT_pal16(gfx++, 0, anim->palette);
        } else {
            gDPLoadTLUT_pal256(gfx++, anim->palette);
        }
    } else {
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        stripBytes = 0x1000;
    }
    gDPPipeSync(gfx++);
    for (i = 0; i < strips; i++) {
        gSPSegment(gfx++, 0x02, osVirtualToPhysical(anim->firstPixels + stripBytes * i));
        gDPLoadTextureBlock(gfx++, 0x02000000, G_IM_FMT_CI, G_IM_SIZ_8b,
                            anim->images->width, anim->images->height / strips, 0,
                            G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                            G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x01, osVirtualToPhysical(&hmf->unk44[0][i * 4]));
        gSPVertex(gfx++, 0x01000000, 4, 0);
        gSP2Triangles(gfx++, 0, 1, 2, 0, 1, 3, 2, 0);
    }
    gSPClearGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->unk3C->unk00[0] = HuMemAllocTag(size, hmf->unk0E);
    bcopy(start, hmf->unk3C->unk00[0], size);
    HuMemFree(start);
    return model;
}

// Make a billboard model drawn as one quad, whose image can be changed.
s16 m212_CreateFrameBillModel(HuSprite_Unk84_Struct *anim, f32 alpha) {
    HmfData *hmf;
    Gfx *start;
    Gfx *gfx;
    s32 size;
    s16 model;
    s16 fmt;
    s16 i;

    start = gfx = HuMemAlloc(0x10000);
    model = Hu3DDisplayListModelCreate(0x4C1, start, 4);
    hmf = HmfModelData[model].hmf;
    hmf->unk60->unk50 |= 0x01010000;
    HuMemFree(hmf->unk3C);
    hmf->unk3C = HuMemAllocTag(0x14, Hu3DMallocTag);
    m212_BillModelVtxSet(anim, hmf, 1.0f, 0, 0x1E);
    gSPDisplayList(gfx++, osVirtualToPhysical(m212_billSetupGfx));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    if (anim->palColorNum >= 2) {
        gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, alpha * 255.0f);
    } else {
        if (anim->pixelBits & 0x8000) {
            gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        } else {
            gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        }
        gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, alpha * 255.0f);
    }
    gDPPipeSync(gfx++);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    if (anim->palColorNum >= 2) {
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        if (anim->pixelBits == 4) {
            gDPLoadTLUT_pal16(gfx++, 0, anim->palette);
        } else {
            gDPLoadTLUT_pal256(gfx++, anim->palette);
        }
        gDPPipeSync(gfx++);
        fmt = 2;
    } else {
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        gDPPipeSync(gfx++);
        fmt = (anim->pixelBits & 0x8000) ? 4 : 0;
    }
    switch (anim->pixelBits & 0xFFF) {
        case 4:
            gDPLoadTextureBlock_4b(gfx++, 0x02000000, fmt,
                                   anim->images->width, anim->images->height, 0,
                                   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 8:
            gDPLoadTextureBlock(gfx++, 0x02000000, fmt, G_IM_SIZ_8b,
                                anim->images->width, anim->images->height, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 16:
            gDPLoadTextureBlock(gfx++, 0x02000000, fmt, G_IM_SIZ_16b,
                                anim->images->width, anim->images->height, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
    }
    gDPPipeSync(gfx++);
    gSPSegment(gfx++, 0x01, osVirtualToPhysical(hmf->unk44[0]));
    gSPVertex(gfx++, 0x01000000, 4, 0);
    gSP2Triangles(gfx++, 0, 1, 2, 0, 1, 3, 2, 0);
    gSPClearGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->unk3C->unk00[0] = hmf->unk3C->unk10 = HuMemAllocTag(size, hmf->unk0E);
    bcopy(start, hmf->unk3C->unk00[0], size);
    HuMemFree(start);
    for (i = 0; i < Hu3DBufNum; i++) {
        gfx = *(hmf->unk3C->unk00 + (i + 1)) = HuMemAllocTag(0x100, hmf->unk0E);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x02, osVirtualToPhysical(anim->images->pixels));
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk10));
        gSPEndDisplayList(gfx++);
    }
    hmf->unk3C->unk00[0] = hmf->unk3C->unk00[Hu3DBufNo + 1];
    return model;
}

// Make a billboard model whose image and color can be changed.
s16 m212_CreateTintBillModel(HuSprite_Unk84_Struct *anim, RGBA *color) {
    HmfData *hmf;
    Gfx *start;
    Gfx *gfx;
    s32 size;
    s32 model;
    s32 fmt;
    s32 i;

    start = gfx = HuMemAlloc(0x10000);
    model = Hu3DDisplayListModelCreate(0x8C1, start, 4);
    hmf = HmfModelData[model].hmf;
    hmf->unk60->unk50 |= 0x01010000;
    HuMemFree(hmf->unk3C);
    hmf->unk3C = HuMemAllocTag(0x18, Hu3DMallocTag);
    m212_BillModelVtxSet(anim, hmf, 1.0f, 0, 0);
    gSPDisplayList(gfx++, osVirtualToPhysical(m212_billSetupGfx));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    if (anim->pixelBits & 0x8000) {
        gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
    } else {
        gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    }
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->unk3C->unk10 = HuMemAllocTag(size, hmf->unk0E);
    bcopy(start, hmf->unk3C->unk10, size);
    HuMemFree(start);
    start = gfx = HuMemAlloc(0x10000);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    if (anim->palColorNum >= 2) {
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        if (anim->pixelBits == 4) {
            gDPLoadTLUT_pal16(gfx++, 0, anim->palette);
        } else {
            gDPLoadTLUT_pal256(gfx++, anim->palette);
        }
        gDPPipeSync(gfx++);
        fmt = 2;
    } else {
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        gDPPipeSync(gfx++);
        fmt = (anim->pixelBits & 0x8000) ? 4 : 0;
    }
    switch (anim->pixelBits & 0xFFF) {
        case 4:
            gDPLoadTextureBlock_4b(gfx++, 0x02000000, fmt,
                                   anim->images->width, anim->images->height, 0,
                                   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 8:
            gDPLoadTextureBlock(gfx++, 0x02000000, fmt, G_IM_SIZ_8b,
                                anim->images->width, anim->images->height, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 16:
            gDPLoadTextureBlock(gfx++, 0x02000000, fmt, G_IM_SIZ_16b,
                                anim->images->width, anim->images->height, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
    }
    gDPPipeSync(gfx++);
    gSPSegment(gfx++, 0x01, osVirtualToPhysical(hmf->unk44[0]));
    gSPVertex(gfx++, 0x01000000, 4, 0);
    gSP2Triangles(gfx++, 0, 1, 2, 0, 1, 3, 2, 0);
    gSPClearGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->unk3C->unk14 = HuMemAllocTag(size, hmf->unk0E);
    bcopy(start, hmf->unk3C->unk14, size);
    HuMemFree(start);
    for (i = 0; i < Hu3DBufNum; i++) {
        gfx = hmf->unk3C->unk00[i + 1] = HuMemAllocTag(0x100, hmf->unk0E);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x02, osVirtualToPhysical(anim->images->pixels));
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk10));
        gDPSetPrimColor(gfx++, 0, 0, color->r, color->g, color->b, color->a);
        gDPPipeSync(gfx++);
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk14));
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
    hmf->unk3C->unk00[0] = hmf->unk3C->unk00[Hu3DBufNo + 1];
    return model;
}

// Show a given frame on a billboard model.
void m212_BillModelFrameSet(u16 modelId, HuSprite_Unk84_Struct *anim, u16 frame) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *hmf = model->hmf;
    Gfx *gfx = hmf->unk3C->unk00[Hu3DBufNo + 1];

    hmf->unk3C->unk00[0] = gfx;
    gDPPipeSync(&gfx[0]);
    gSPSegment(&gfx[1], 0x02, osVirtualToPhysical(anim->images[frame].pixels));
    gSPDisplayList(&gfx[2], osVirtualToPhysical(hmf->unk3C->unk10));
    gDPPipeSync(&gfx[3]);
    gSPEndDisplayList(&gfx[4]);
}

// Show a given frame on a billboard model in a given color.
void m212_BillModelFrameColorSet(u16 modelId, HuSprite_Unk84_Struct *anim, u16 frame, RGBA *color) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *hmf = model->hmf;
    HmfModelData_Unk64_Unk3C_Struct *buf = hmf->unk3C;
    Gfx *gfx = buf->unk00[Hu3DBufNo + 1];

    buf->unk00[0] = gfx;
    gDPPipeSync(&gfx[0]);
    gSPSegment(&gfx[1], 0x02, osVirtualToPhysical(anim->images[frame].pixels));
    gSPDisplayList(&gfx[2], osVirtualToPhysical(hmf->unk3C->unk10));
    gDPSetPrimColor(&gfx[3], 0, 0, color->r, color->g, color->b, color->a);
    gDPPipeSync(&gfx[4]);
    gSPDisplayList(&gfx[5], osVirtualToPhysical(hmf->unk3C->unk14));
    gDPPipeSync(&gfx[6]);
    gSPEndDisplayList(&gfx[7]);
}

// Build the vertices for a billboard model. Returns the number of strips the image needs.
s16 m212_BillModelVtxSet(HuSprite_Unk84_Struct *anim, HmfData *hmf, f32 scale, u16 xOfs, u16 yOfs) {
    Vtx *vtxBuf;
    Vtx *vtx;
    Vtx_t *dst;
    Vtx_t *src;
    s32 stripMax;
    s32 width;
    s32 height;
    s32 drawW;
    s32 drawH;
    s32 bytes;
    s32 strips;
    s32 stripHeight;
    s32 stripDrawH;
    s32 vtxCount;
    s32 i;
    s32 j;

    if (anim->palColorNum >= 2) {
        stripMax = 0x800;
    } else {
        stripMax = 0x1000;
    }
    width = anim->images->width;
    height = anim->images->height;
    drawW = (f64)(width * 0x64) * scale / 32.0;
    drawH = (f64)(height * 0x64) * scale / 32.0;
    if ((anim->pixelBits & 0xFFF) == 4) {
        bytes = ((width + 1) & 0xFFFE) * height * 4;
    } else {
        bytes = width * height * anim->pixelBits;
    }
    bytes = (bytes < 0) ? (bytes + 7) : bytes;
    bytes >>= 3;
    strips = bytes / stripMax;
    if (strips <= 0) {
        strips = 1;
    }
    stripHeight = height / strips;
    stripDrawH = drawH / strips;
    vtxCount = strips * 4;
    vtxBuf = vtx = HuMemAllocTag(vtxCount * sizeof(Vtx), hmf->unk0E);
    memset(vtxBuf, 0, vtxCount * sizeof(Vtx));
    for (i = 0; i < strips; i++, vtx += 4) {
        vtx[0].v.ob[0] = (s32)(drawW * 0.5);
        vtx[0].v.ob[1] = (s32)(drawH * 0.5 - stripDrawH * i);
        vtx[0].v.tc[0] = (width - 1) * 64;
        vtx[0].v.tc[1] = 0;
        vtx[1].v.ob[0] = (s32)(drawW * 0.5);
        vtx[1].v.ob[1] = (s32)(drawH * 0.5 - stripDrawH * (i + 1));
        vtx[1].v.tc[0] = (width - 1) * 64;
        vtx[1].v.tc[1] = (stripHeight - 1) * 64;
        vtx[2].v.ob[0] = (s32) - (drawW * 0.5);
        vtx[2].v.ob[1] = (s32)(drawH * 0.5 - stripDrawH * i);
        vtx[2].v.tc[0] = 0;
        vtx[2].v.tc[1] = 0;
        vtx[3].v.ob[0] = (s32) - (drawW * 0.5);
        vtx[3].v.ob[1] = (s32)(drawH * 0.5 - stripDrawH * (i + 1));
        vtx[3].v.tc[0] = 0;
        vtx[3].v.tc[1] = (stripHeight - 1) * 64;
        for (j = 0; j < 4; j++) {
            vtx[j].v.ob[0] += xOfs;
            vtx[j].v.ob[1] += yOfs;
            vtx[j].v.ob[2] = 0;
            vtx[j].v.flag = 0;
            vtx[j].v.cn[3] = 0xFF;
            vtx[j].v.cn[0] = vtx[j].v.cn[1] = vtx[j].v.cn[2] = 0;
        }
    }
    vtx = vtxBuf;
    for (i = 0; i < Hu3DBufNum; i++) {
        hmf->unk44[i] = HuMemAllocTag(vtxCount * sizeof(Vtx), hmf->unk0E);
        dst = &hmf->unk44[i]->v;
        src = &vtx->v;
        for (j = 0; j < vtxCount; j++) {
            *(dst++) = *(src++);
        }
    }
    HuMemFree(vtxBuf);
    return strips;
}

// Allocate the collision shapes and start updating them.
void m212_InitColliders(s32 unused, BroadsideTask *task) {
    m212_colliders = HuMemAllocTag(0xAB0, 31000);
    memset(m212_colliders, 0, 0xAB0);
    task->func = m212_UpdateColliders;
}

// Add a collision shape, following a model unless it is -1. Returns its index.
s16 m212_AddCollider(s16 model, Vec *points, s16 count, f32 radius, f32 height, u32 flags) {
    BroadsideShape *mover = m212_colliders;
    HmfModel *hmf;
    s16 i;

    for (i = 0; i < 12; i++, mover++) {
        if (mover->active == 0) {
            if (model != -1) {
                hmf = &HmfModelData[model];
                mover->x = &hmf->pos.x;
                mover->y = &hmf->pos.y;
                mover->z = &hmf->pos.z;
                mover->rotX = &hmf->rot.x;
                mover->rotY = &hmf->rot.y;
                mover->rotZ = &hmf->rot.z;
            }
            memcpy(mover->points, points, count * sizeof(Vec));
            mover->radius = radius;
            mover->height = height;
            mover->count = count;
            if ((flags & 0x700) <= 0x100) {
                m212_CalcPlane(mover->points, &mover->plane);
                mover->flags = flags;
            } else {
                flags &= ~4;
                mover->flags = flags;
            }
            mover->active = 1;
            break;
        }
    }
    return i;
}

// Add a shape that shares another one's position, with its own flags.
s16 m212_AddColliderCopy(s16 parent, u32 flags) {
    BroadsideShape *mover = m212_colliders;
    BroadsideShape *src = &m212_colliders[parent];
    s16 i;

    for (i = 0; i < 12; i++, mover++) {
        if (mover->active == 0) {
            mover->parent = parent;
            mover->x = src->x;
            mover->y = src->y;
            mover->z = src->z;
            mover->rotX = src->rotX;
            mover->rotY = src->rotY;
            mover->rotZ = src->rotZ;
            memcpy(mover->points, src->points, src->count * sizeof(Vec));
            mover->radius = src->radius;
            mover->height = src->height;
            mover->count = src->count;
            if ((flags & 0x700) <= 0x100) {
                mover->plane.dir = src->plane.dir;
                mover->flags = flags | 0x40;
            } else {
                flags &= ~4;
                mover->flags = flags | 0x40;
            }
            mover->active = 1;
            break;
        }
    }
    return i;
}

// Change a shape's points.
void m212_SetColliderPoints(s16 id, Vec *points, f32 height) {
    BroadsideShape *movers;
    BroadsideShape *mover;

    if (id < 12) {
        movers = m212_colliders;
        mover = (BroadsideShape *)(id * sizeof(BroadsideShape) + (u32)movers);
        if (mover->active) {
            memcpy(mover->points, points, mover->count * sizeof(Vec));
            mover->height = height;
            m212_CalcPlane(mover->points, &mover->plane);
        }
    }
}

// Move the shapes with their models and rebuild their planes.
void m212_UpdateColliders(void) {
    BroadsideShape *mover = m212_colliders;
    s16 i;

    if (mover == NULL) {
        return;
    }
    for (i = 0; i < 12; i++, mover++) {
        if (mover->active == 0 || (mover->flags & 1)) {
            continue;
        }
        if (!(mover->flags & 0x40)) {
            if (mover->flags & 8) {
                m212_MakeModelMtx(*mover->x, *mover->y, *mover->z, *mover->rotX, *mover->rotY, *mover->rotZ, mover->mtx);
                m212_TransformPoints(mover->points, mover->count, mover->mtx, mover->world);
            } else {
                m212_MakeIdentityMtx(mover->mtx);
                m212_TransformPoints(mover->points, mover->count, mover->mtx, mover->world);
            }
            if (mover->flags & 4) {
                m212_CalcPlane(mover->world, &mover->plane);
            }
        } else {
            memcpy(mover->world, m212_colliders[mover->parent].world, mover->count * sizeof(Vec));
            if (mover->flags & 4) {
                mover->plane = m212_colliders[mover->parent].plane;
            }
        }
    }
}

// Set up a moving ball and its list of shapes to test.
void m212_InitMover(BroadsideBallInit *ball, s32 shapeCount, f32 radius, s16 model) {
    if (ball != NULL) {
        ball->count = shapeCount + 1;
        ball->shapes = HuMemAllocTag(ball->count * sizeof(s16), 0x7918);
        memset(ball->shapes, -1, ball->count * sizeof(s16));
        ball->pos.x = ball->pos.y = ball->pos.z = 0.0f;
        ball->vel.x = ball->vel.y = ball->vel.z = 0.0f;
        ball->radius = radius;
        ball->model = model;
    }
}

typedef struct BroadsideRoundShape {
    /* 0x00 */ s32 flags;
    /* 0x04 */ char unk04[0x8C];
    /* 0x90 */ Vec pos;
    /* 0x9C */ char unk9C[0x28];
    /* 0xC4 */ f32 height;
    /* 0xC8 */ char unkC8[0x14];
    /* 0xDC */ f32 radius;
    /* 0xE0 */ char unkE0[4];
} BroadsideRoundShape; // sizeof 0xE4
typedef struct BroadsideBallMove {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s16 *shapes;
    /* 0x08 */ s16 count;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec vel;
    /* 0x24 */ f32 radius;
    /* 0x28 */ s16 model;
    /* 0x2A */ s16 hitPlane;
    /* 0x2C */ s16 hitPoly;
    /* 0x2E */ s16 hitBox;
    /* 0x30 */ s16 hitCylinder;
} BroadsideBallMove;

struct BroadsidePlaneShape;
struct BroadsidePolyShape;

s16 m212_CollideCylinder(BroadsideRoundShape *col, BroadsideBallMove *m);
s16 m212_CollideSphere(BroadsideRoundShape *col, BroadsideBallMove *m);
s16 m212_CollidePlane(struct BroadsidePlaneShape *plane, BroadsideBallMove *m);
s16 m212_CollidePolygonXZ(struct BroadsidePolyShape *p, Object *m);

// Test a ball against its shapes, record what it hit and move it.
void m212_MoveAndCollide(BroadsideBallMove *m) {
    BroadsideRoundShape *col;
    s16 id;
    s16 i;

    if (m212_colliders == NULL) {
        return;
    }
    m->hitCylinder = 0;
    m->hitPlane = 0;
    m->hitPoly = 0;
    m->hitBox = 0;
    m->flags &= ~1;
    if (m->model != -1) {
        m->pos.x = HmfModelData[m->model].pos.x;
        m->pos.y = HmfModelData[m->model].pos.y;
        m->pos.z = HmfModelData[m->model].pos.z;
    }
    for (i = 1; i < m->count; i++) {
        id = m->shapes[i];
        if (id == -1) {
            continue;
        }
        col = (BroadsideRoundShape *)&m212_colliders[id];
        if (col->flags & 1) {
            continue;
        }
        if (col->flags & 0x400) {
            if (m212_CollideCylinder(col, m)) {
                if (col->flags & 0x80) {
                    m->flags |= 1;
                } else {
                    m->hitCylinder = i;
                }
            }
        } else if (col->flags & 0x200) {
            if (m212_CollideSphere(col, m)) {
                if (col->flags & 0x80) {
                    m->flags |= 1;
                } else {
                    m->hitBox = i;
                }
            }
        } else if (col->flags & 0x100) {
            if (m212_CollidePlane((struct BroadsidePlaneShape *)col, m)) {
                m->hitPlane = i;
            }
        } else {
            if (m212_CollidePolygonXZ((struct BroadsidePolyShape *)col, (Object *)m)) {
                if (col->flags & 0x80) {
                    m->flags |= 1;
                } else {
                    m->hitPoly = i;
                }
            }
        }
    }
    m->pos.x += m->vel.x;
    m->pos.y += m->vel.y;
    m->pos.z += m->vel.z;
    if (m->model != -1) {
        HmfModelData[m->model].pos.x = m->pos.x;
        HmfModelData[m->model].pos.y = m->pos.y;
        HmfModelData[m->model].pos.z = m->pos.z;
    }
}

// Test a ball against an upright cylinder and push it out.
s16 m212_CollideCylinder(BroadsideRoundShape *col, BroadsideBallMove *m) {
    f32 range[2];
    Vec pos;
    Vec vel;
    Vec next;
    Vec diff;
    f32 half;
    f32 dist;

    pos.x = m->pos.x;
    pos.y = m->pos.y;
    pos.z = m->pos.z;
    vel.x = m->vel.x;
    vel.y = m->vel.y;
    vel.z = m->vel.z;
    next.x = pos.x + vel.x;
    next.y = pos.y + vel.y;
    next.z = pos.z + vel.z;
    half = m->radius * 0.5f;
    range[0] = col->pos.y - half;
    range[1] = col->pos.y + col->height + half;
    if (!(next.y < range[0])) {
        if (range[1] < next.y) {
            return 0;
        }
        diff.x = col->pos.x - next.x;
        diff.z = col->pos.z - next.z;
        dist = HuSqrtf(diff.x * diff.x + diff.z * diff.z);
        if (!(dist <= m->radius + col->radius)) {
            return 0;
        }
        if (col->flags & 0x10) {
            return 1;
        }
        if (dist != 0.0f) {
            diff.x /= dist;
            diff.x = (m->radius + col->radius) * diff.x;
            diff.z /= dist;
            diff.z = (m->radius + col->radius) * diff.z;
        }
        next.x = col->pos.x - diff.x;
        next.z = col->pos.z - diff.z;
    } else {
        return 0;
    }
    vel.x = next.x - pos.x;
    vel.z = next.z - pos.z;
    m->vel.x = vel.x;
    m->vel.y = vel.y;
    m->vel.z = vel.z;
    return 1;
}

// Test a ball against a sphere and push it out.
s16 m212_CollideSphere(BroadsideRoundShape *col, BroadsideBallMove *m) {
    Vec pos;
    Vec vel;
    Vec next;
    Vec diff;
    f32 dist;

    pos.x = m->pos.x;
    pos.y = m->pos.y;
    pos.z = m->pos.z;
    vel.x = m->vel.x;
    vel.y = m->vel.y;
    vel.z = m->vel.z;
    next.x = pos.x + vel.x;
    next.y = pos.y + vel.y;
    next.z = pos.z + vel.z;
    diff.x = col->pos.x - next.x;
    diff.y = col->pos.y - next.y;
    diff.z = col->pos.z - next.z;
    dist = HuSqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    if (dist <= m->radius + col->radius) {
        if (col->flags & 0x10) {
            return 1;
        }
        if (dist != 0.0f) {
            diff.x /= dist;
            diff.x = (m->radius + col->radius) * diff.x;
            diff.y /= dist;
            diff.y = (m->radius + col->radius) * diff.y;
            diff.z /= dist;
            diff.z = (m->radius + col->radius) * diff.z;
        }
        next.x = col->pos.x - diff.x;
        next.y = col->pos.y - diff.y;
        next.z = col->pos.z - diff.z;
    } else {
        return 0;
    }
    vel.x = next.x - pos.x;
    vel.y = next.y - pos.y;
    vel.z = next.z - pos.z;
    m->vel.x = vel.x;
    m->vel.y = vel.y;
    m->vel.z = vel.z;
    return 1;
}

typedef struct BroadsidePlaneShape {
    /* 0x00 */ u32 flags;
    /* 0x04 */ char unk04[0x8C];
    /* 0x90 */ Vec pts[4];
    /* 0xC0 */ s16 count;
    /* 0xC2 */ char unkC2[6];
    /* 0xC8 */ Vec normal;
    /* 0xD4 */ f32 dist;
    /* 0xD8 */ s8 axis;
} BroadsidePlaneShape;

f32 m212_PlaneDistance(BroadsideShape *mover, Vec *pos);
s16 m212_PointInPolygon(BroadsidePlaneShape *p, Vec *pos);

// Test a ball against a flat four-sided face and push it out.
s16 m212_CollidePlane(BroadsidePlaneShape *plane, BroadsideBallMove *m) {
    Vec n;
    Vec pos;
    Vec vel;
    Vec next;
    Vec hit;
    f32 d;
    f32 side;
    f32 dist;
    s16 result;
    f32 radius;

    n.x = plane->normal.x;
    n.y = plane->normal.y;
    n.z = plane->normal.z;
    d = -plane->dist;
    pos.x = m->pos.x;
    pos.y = m->pos.y;
    pos.z = m->pos.z;
    vel.x = m->vel.x;
    vel.y = m->vel.y;
    vel.z = m->vel.z;
    if (!(plane->flags & 0x20)) {
        side = n.x * pos.x + n.y * pos.y + n.z * pos.z + d;
        if (side < 0.0f) {
            return 0;
        }
    }
    next.x = pos.x + vel.x;
    next.y = pos.y + vel.y;
    next.z = pos.z + vel.z;
    if (!(plane->flags & 0x20)) {
        side = n.x * next.x + n.y * next.y + n.z * next.z + d;
        dist = m212_PlaneDistance((BroadsideShape *)plane, &next);
        if (side > 0.0f) {
            radius = m->radius;
            if ((dist > 0.0f) ? (radius <= dist) : (radius <= -dist)) {
                return 0;
            }
        }
    } else {
        dist = m212_PlaneDistance((BroadsideShape *)plane, &next);
        radius = m->radius;
        if ((dist > 0.0f) ? (radius <= dist) : (radius <= -dist)) {
            return 0;
        }
    }
    hit.x = -n.x * dist + next.x;
    hit.y = -n.y * dist + next.y;
    hit.z = -n.z * dist + next.z;
    result = m212_PointInPolygon(plane, &hit);
    if (result != 0) {
        if (plane->flags & 0x10) {
            return 1;
        }
        next.x = n.x * m->radius * 1.01f + hit.x;
        next.y = n.y * m->radius * 1.01f + hit.y;
        next.z = n.z * m->radius * 1.01f + hit.z;
        vel.x = next.x - pos.x;
        vel.y = next.y - pos.y;
        vel.z = next.z - pos.z;
        m->vel.x = vel.x;
        m->vel.y = vel.y;
        m->vel.z = vel.z;
    }
    return result;
}

// Whether a point lies inside a face. The top-down case also runs the front-on test.
s16 m212_PointInPolygon(BroadsidePlaneShape *p, Vec *pos) {
    Vec e;
    Vec d;
    s16 i;
    s16 next;
    f32 cross;

    switch (p->axis) {
        case 0:
            for (i = 0; i < p->count; i++) {
                next = i + 1;
                if (next == p->count) {
                    next = 0;
                }
                e.y = p->pts[next].y - p->pts[i].y;
                e.z = p->pts[next].z - p->pts[i].z;
                d.y = pos->y - p->pts[i].y;
                d.z = pos->z - p->pts[i].z;
                cross = (e.y * d.z - e.z * d.y);
                if (cross * p->normal.x < 0.0f) {
                    return 0;
                }
            }
            return 1;
        case 1:
            for (i = 0; i < p->count; i++) {
                next = i + 1;
                if (next == p->count) {
                    next = 0;
                }
                e.x = p->pts[next].x - p->pts[i].x;
                e.z = p->pts[next].z - p->pts[i].z;
                d.x = pos->x - p->pts[i].x;
                d.z = pos->z - p->pts[i].z;
                cross = (e.z * d.x - e.x * d.z);
                if (cross * p->normal.y < 0.0f) {
                    return 0;
                }
            }
        case 2:
            for (i = 0; i < p->count; i++) {
                next = i + 1;
                if (next == p->count) {
                    next = 0;
                }
                e.x = p->pts[next].x - p->pts[i].x;
                e.y = p->pts[next].y - p->pts[i].y;
                d.x = pos->x - p->pts[i].x;
                d.y = pos->y - p->pts[i].y;
                cross = (e.x * d.y - e.y * d.x);
                if (cross * p->normal.z < 0.0f) {
                    return 0;
                }
            }
            break;
    }
    return 1;
}

// Distance from a point to a face's plane.
f32 m212_PlaneDistance(BroadsideShape *mover, Vec *pos) {
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;
    Vec n;
    f32 len;

    n.x = mover->plane.dir.x;
    n.y = mover->plane.dir.y;
    n.z = mover->plane.dir.z;
    len = HuSqrtf(n.x * n.x + n.y * n.y + n.z * n.z);
    return (x * n.x + y * n.y + z * n.z - mover->plane.dist) / len;
}

typedef struct BroadsidePolyShape {
    /* 0x00 */ u32 flags;
    /* 0x04 */ char unk04[0x8C];
    /* 0x90 */ Vec pts[4];
    /* 0xC0 */ s16 count;
    /* 0xC4 */ f32 height;
} BroadsidePolyShape;

f32 m212_EdgeSide(Object *obj, Vec *a, Vec *b);

// Whether an object is inside a polygon seen from above, and low enough.
s16 m212_CollidePolygonXZ(BroadsidePolyShape *p, Object *m) {
    f32 side;
    f32 d;
    s16 i;
    s16 next;

    if (!(p->flags & 2) && m->coords.y > p->height) {
        return 0;
    }
    side = m212_EdgeSide(m, &p->pts[0], &p->pts[1]);
    if (side == 0.0f) {
        return 0;
    }
    if (side > 0.0f) {
        for (i = 1; i < p->count; i++) {
            next = i + 1;
            if (next == p->count) {
                next = 0;
            }
            d = m212_EdgeSide(m, &p->pts[i], &p->pts[next]);
            if (d == 0.0f) {
                return 1;
            }
            if (d < 0.0f) {
                return 0;
            }
        }
    } else {
        for (i = 1; i < p->count; i++) {
            next = i + 1;
            if (next == p->count) {
                next = 0;
            }
            d = m212_EdgeSide(m, &p->pts[i], &p->pts[next]);
            if (d == 0.0f) {
                return 1;
            }
            if (d > 0.0f) {
                return 0;
            }
        }
    }
    return 1;
}

// Which side of an edge an object is on, seen from above.
f32 m212_EdgeSide(Object *obj, Vec *a, Vec *b) {
    Vec origin;
    Vec da;
    Vec db;

    origin.x = obj->coords.x;
    origin.z = obj->coords.z;
    da.x = a->x - origin.x;
    da.z = a->z - origin.z;
    db.x = b->x - origin.x;
    db.z = b->z - origin.z;
    return da.z * db.x - da.x * db.z;
}

// Step a value from start to end. Returns TRUE on arriving.
u8 m212_CalcLerp(f32 *out, u8 *timer, f32 start, f32 end, f32 duration) {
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
f32 m212_CalcQuadraticBezier(f32 t, f32 p0, f32 p1, f32 p2) {
    if (t > 1.0f) {
        t = 1.0f;
    }
    return (1.0f - t) * (1.0f - t) * p0 + 2.0f * (1.0f - t) * t * p1 + t * t * p2;
}

// Fisher-Yates shuffle on [0, n-1].
void m212_MakeRandPermutation(s16 *out, s16 n) {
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
void m212_SyncWithModel(omObjData *object) {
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

// Plane through three points, and the axis it faces most.
void m212_CalcPlane(Vec *tri, BroadsidePlane *plane) {
    f32 n[3];
    f32 e1x, e1y, e1z;
    f32 e2x, e2y, e2z;
    f32 len;
    f32 a;
    f32 b;
    s16 best;
    s16 i;

    e1x = tri[1].x - tri[0].x;
    e1y = tri[1].y - tri[0].y;
    e1z = tri[1].z - tri[0].z;
    e2x = tri[2].x - tri[0].x;
    e2y = tri[2].y - tri[0].y;
    e2z = tri[2].z - tri[0].z;
    n[0] = e1y * e2z - e1z * e2y;
    n[1] = e1z * e2x - e1x * e2z;
    n[2] = e1x * e2y - e1y * e2x;
    len = HuSqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
    if (len != 0.0f) {
        n[0] /= len;
        n[1] /= len;
        n[2] /= len;
    }
    plane->dist = n[0] * tri[0].x + n[1] * tri[0].y + n[2] * tri[0].z;
    best = 0;
    for (i = 1; i < 3; i++) {
        a = (n[best] > 0.0f) ? n[best] : -n[best];
        if ((n[i] > 0.0f) ? (a < n[i]) : (a < -n[i])) {
            best = i;
        }
    }
    plane->dir.x = n[0];
    plane->dir.y = n[1];
    plane->dir.z = n[2];
    plane->axis = best;
}

// Angles pointing from one point to another.
void m212_CalcPitchAndYaw(Vec from, Vec to, f32 *out) {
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

#define ABS(x) ((x) > 0 ? (x) : -(x))

// Wrap two angles so that they are no more than 180 degrees apart.
void m212_AlignAngles(f32 *a, f32 *b) {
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
void m212_MakeIdentityMtx(HuMtx4F mtx) {
    f32 *elems = (f32 *)mtx;
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            elems[i * 4 + j] = 0.0f;
        }
        elems[i * 5] = 1.0f;
    }
}

// Translation matrix.
void m212_MakeTransMtx(HuMtx4F mtx, f32 x, f32 y, f32 z) {
    m212_MakeIdentityMtx(mtx);
    mtx[3][0] = x;
    mtx[3][1] = y;
    mtx[3][2] = z;
}

// Rotation matrix about X.
void m212_MakeRotXMtx(HuMtx4F mtx, f32 angle) {
    m212_MakeIdentityMtx(mtx);
    mtx[1][1] = cosdf(angle);
    mtx[1][2] = sindf(angle);
    mtx[2][1] = -sindf(angle);
    mtx[2][2] = cosdf(angle);
}

// Rotation matrix about Y.
void m212_MakeRotYMtx(HuMtx4F mtx, f32 angle) {
    m212_MakeIdentityMtx(mtx);
    mtx[0][0] = cosdf(angle);
    mtx[0][2] = -sindf(angle);
    mtx[2][0] = sindf(angle);
    mtx[2][2] = cosdf(angle);
}

// Multiply two matrices.
void m212_MultiplyMtx(f32 a[4][4], f32 b[4][4], f32 *out) {
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            out[i * 4 + j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j] + a[i][3] * b[3][j];
        }
    }
}

// Turn a matrix's translation by its rotation.
void m212_RotateOffset(f32 mtx[4][4], f32 *out) {
    *out++ = mtx[3][0] * mtx[0][0] + mtx[3][1] * mtx[1][0] + mtx[3][2] * mtx[2][0];
    *out++ = mtx[3][0] * mtx[0][1] + mtx[3][1] * mtx[1][1] + mtx[3][2] * mtx[2][1];
    *out = mtx[3][0] * mtx[0][2] + mtx[3][1] * mtx[1][2] + mtx[3][2] * mtx[2][2];
}

// Matrix from a position and X and Y rotations. The Z rotation is ignored.
void m212_MakeModelMtx(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 out[4][4]) {
    f32 trans[4][4];
    f32 rotX[4][4];
    f32 rotY[4][4];
    f32 tmp[4][4];

    m212_MakeTransMtx(trans, x, y, z);
    m212_MakeRotXMtx(rotX, rx);
    m212_MakeRotYMtx(rotY, ry);
    m212_MultiplyMtx(rotX, rotY, (f32 *)tmp);
    m212_MultiplyMtx(tmp, trans, (f32 *)out);
}

// Apply a matrix to a list of points.
void m212_TransformPoints(Vec *in, s16 count, f32 mtx[4][4], Vec *out) {
    s16 i;

    for (i = 0; i < count; i++) {
        out[i].x = (mtx[3][0] + in[i].x) * mtx[0][0] + (mtx[3][1] + in[i].y) * mtx[1][0] + (mtx[3][2] + in[i].z) * mtx[2][0];
        out[i].y = (mtx[3][0] + in[i].x) * mtx[0][1] + (mtx[3][1] + in[i].y) * mtx[1][1] + (mtx[3][2] + in[i].z) * mtx[2][1];
        out[i].z = (mtx[3][0] + in[i].x) * mtx[0][2] + (mtx[3][1] + in[i].y) * mtx[1][2] + (mtx[3][2] + in[i].z) * mtx[2][2];
    }
}
