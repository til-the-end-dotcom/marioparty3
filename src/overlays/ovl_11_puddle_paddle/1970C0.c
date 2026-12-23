#include "common.h"
#include "puddle_paddle.h"

void puddlePaddle_UpdateFuncGroup(s8 groupId);
void puddlePaddle_SyncWithModel(s32);
extern u8 D_800D2008_main;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} RGBA;
typedef struct PuddlePaddleSprite {
    /* 0x00 */ s8 active;
    /* 0x01 */ u8 sprite;
    /* 0x02 */ u8 sprFile;
    /* 0x04 */ u16 frameCount;
    /* 0x06 */ s16 unk06;
} PuddlePaddleSprite; // sizeof 0x8
extern PuddlePaddleSprite *puddlePaddle_Sprites;
typedef struct PuddleSortNode {
    /* 0x00 */ u32 key;
    /* 0x04 */ s16 next;
    /* 0x06 */ s16 prev;
    /* 0x08 */ s16 index;
} PuddleSortNode; // sizeof 0xC
typedef struct PuddlePaddleBuf {
    /* 0x00 */ char unk_00[4];
    /* 0x04 */ void *buf;
    /* 0x08 */ s16 count;
    /* 0x0A */ char unk_0A[2];
    /* 0x0C */ PuddleSortNode *nodes;
    /* 0x10 */ u8 dirty;
    /* 0x11 */ char unk_11[3];
} PuddlePaddleBuf; // sizeof 0x14
extern PuddlePaddleBuf *puddlePaddle_FuncGroups;
typedef struct PuddlePaddleBill {
    /* 0x00 */ s8 active;
    /* 0x01 */ char unk01[3];
    /* 0x04 */ s32 flags;
    /* 0x08 */ s16 id;
    /* 0x0A */ u8 sprite;
    /* 0x0B */ char unk0B;
    /* 0x0C */ s16 model;
    /* 0x0E */ s16 frames;
    /* 0x10 */ s16 frame;
    /* 0x12 */ s16 timer;
    /* 0x14 */ s16 delay;
    /* 0x16 */ char unk16[2];
    /* 0x18 */ f32 *px;
    /* 0x1C */ f32 *py;
    /* 0x20 */ f32 *pz;
} PuddlePaddleBill;
extern PuddlePaddleBill *puddlePaddle_BillModels;
void puddlePaddle_UpdateSprites(void);
void puddlePaddle_UpdateAnimModels(void);
void puddlePaddle_UpdateBillModels(void);
void puddlePaddle_MakeIdentityMtx(HuMtx4F);
typedef struct PuddlePaddleF410Arg {
    /* 0x00 */ char unk00[5];
    /* 0x05 */ s8 index;
} PuddlePaddleF410Arg;
void puddlePaddle_ResetFunc(s8 id, void *entry);
typedef struct PuddlePaddleAnimModel {
    /* 0x00 */ s8 active;
    /* 0x01 */ char unk01[3];
    /* 0x04 */ s32 flags;
    /* 0x08 */ s8 playState;
    /* 0x09 */ char unk09;
    /* 0x0A */ s16 id;
    /* 0x0C */ s16 model;
    /* 0x0E */ char unk0E[2];
    /* 0x10 */ f32 animSpeed;
    /* 0x14 */ f32 delayTimer;
    /* 0x18 */ f32 startDelay;
    /* 0x1C */ Vec rot;
} PuddlePaddleAnimModel; // sizeof 0x28
extern PuddlePaddleAnimModel *puddlePaddle_AnimModels;
typedef struct PuddleTrail {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s16 *buf;
    /* 0x08 */ s16 count;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec rot;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ s16 unk28;
} PuddleTrail;
s16 puddlePaddle_BillModelVtxSet(HuSprite_Unk84_Struct *arg0, HmfData *arg1, f32 arg2, u16 arg3, u16 arg4);
extern Gfx puddlePaddle_BillModelInitGfx[];
extern s16 D_800CDD6A_main;
extern u8 D_800D1FF0_main;
extern HmfModel *HmfModelData;
extern void *HuMemAllocTag(s32 size, s16 tag);
extern u8 D_800D1FF0_main;
extern void *HuMemAllocTag(s32 size, s16 tag);
void puddlePaddle_CreateSystem(void);
void *puddlePaddle_InitFuncGroup(omObjData *obj, s8 id, s16 arg2, s16 arg3);
s16 puddlePaddle_SetFunc(s8 id, s32 arg1, s32 arg2, s32 arg3, s8 arg4);
s16 puddlePaddle_SetSprite(u16 prio, s32 dir, s32 file, u16 arg3, s32 attr);
void puddlePaddle_SetSpriteDispOn(s16 id, s32 x, s32 y);
s16 puddlePaddle_SetAnimModel(s16 dir, s32 file, f32 arg2, s16 id, s32 arg4, s32 arg5);
s16 puddlePaddle_SetBillModel(s32 dir, s32 file, s16 delay, s16 id, s32 flags);
void *puddlePaddle_InitFuncGroup(omObjData *obj, s8 id, s16 arg2, s16 arg3);
s16 puddlePaddle_SetFunc(s8 id, s32 arg1, s32 arg2, s32 arg3, s8 arg4);
s16 puddlePaddle_SetFunc(s8 id, s32 arg1, s32 arg2, s32 arg3, s8 arg4);
void puddlePaddle_AlignAngles(f32 *a, f32 *b);
s16 puddlePaddle_FindAnimModel(s16 id);
s32 puddlePaddle_SetAnimModelDispOn(s16 index, f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 scale, f32 speed);
void HuMtxRotXYZF(f32 *, f32, f32, f32);
s16 puddlePaddle_FindBillModel(s16 id);
void puddlePaddle_SetBillModelDispOn(s16 index, f32 x, f32 y, f32 z);
s16 puddlePaddle_FindAnimModel(s16);
s32 puddlePaddle_SetAnimModelDispOn(s16, f32, f32, f32, f32, f32, f32, f32, f32);

// Allocate the sprite, model and function tables.
void puddlePaddle_CreateSystem(void) {
    puddlePaddle_Sprites = HuMemAllocTag(20 * sizeof(PuddlePaddleSprite), 0x7918);
    memset(puddlePaddle_Sprites, 0, 20 * sizeof(PuddlePaddleSprite));
    puddlePaddle_AnimModels = HuMemAllocTag(0x280, 0x7918);
    memset(puddlePaddle_AnimModels, 0, 0x280);
    puddlePaddle_BillModels = HuMemAllocTag(0x240, 0x7918);
    memset(puddlePaddle_BillModels, 0, 0x240);
    puddlePaddle_FuncGroups = HuMemAllocTag(0xA0, 0x7918);
}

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

// Set up an empty function group.
void *puddlePaddle_InitFuncGroup(omObjData *object, s8 groupId, s16 maxModels, s16 maxFuncs) {
    FuncGroup *group;

    if (groupId >= 8) {
        return NULL;
    }
    group = (FuncGroup *)&puddlePaddle_FuncGroups[groupId];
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

typedef struct PuddleBufEntry {
    /* 0x00 */ s8 active;
    /* 0x01 */ char unk01;
    /* 0x02 */ s16 index;
    /* 0x04 */ s8 state;
    /* 0x05 */ s8 tag;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ s32 prio;
    /* 0x0C */ char unk0C[0x30];
    /* 0x3C */ s32 data;
    /* 0x40 */ s32 func;
} PuddleBufEntry; // sizeof 0x44

// Add a function to a group.
s16 puddlePaddle_SetFunc(s8 id, s32 arg1, s32 arg2, s32 arg3, s8 arg4) {
    PuddlePaddleBuf *entry = &puddlePaddle_FuncGroups[id];
    PuddleBufEntry *buf = entry->buf;
    s16 count = entry->count;
    s16 i;

    for (i = 0; i < count; i++, buf++) {
        if (buf->active == 0) {
            buf->active = 1;
            buf->prio = arg1;
            buf->index = i;
            buf->tag = arg4;
            buf->state = 0;
            buf->data = arg2;
            buf->func = arg3;
            break;
        }
    }
    entry->dirty = 1;
    return i;
}

// Remove one function.
void puddlePaddle_ResetFunc(s8 id, void *entry) {
    memset(entry, 0, sizeof(PuddleBufEntry));
    puddlePaddle_FuncGroups[id].dirty = 1;
}

// Remove every function with a given tag.
void puddlePaddle_ResetFuncTag(s8 id, s8 type) {
    PuddlePaddleBuf *entry = &puddlePaddle_FuncGroups[id];
    PuddleBufEntry *buf = entry->buf;
    s16 i;

    for (i = 0; i < entry->count; i++, buf++) {
        if (buf->tag == type) {
            puddlePaddle_ResetFunc(id, buf);
        }
    }
}

// Remove every function in a group.
void puddlePaddle_ResetFuncGroup(s8 id) {
    PuddlePaddleBuf *entry = &puddlePaddle_FuncGroups[id];

    memset(entry->buf, 0, entry->count * 0x44);
    entry->dirty = 1;
}

// Run a group's functions in priority order.
void puddlePaddle_UpdateFuncGroup(s8 groupId) {
    FuncGroup *group = &puddlePaddle_FuncGroups[groupId];
    FuncContext *ctx;
    s8 orderId;

    if (group->sort) {
        puddlePaddle_SortFuncGroup(group);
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

// Rebuild a group's run order.
void puddlePaddle_SortFuncGroup(PuddlePaddleBuf *pb) {
    PuddleSortNode *nodes = pb->nodes;
    PuddleBufEntry *e = pb->buf;
    s16 n;
    s16 last;
    s16 i;
    s16 j;
    s16 prev;
    s16 found;

    nodes[0].next = -1;
    n = 1;
    last = 0;
    for (i = 0; i < pb->count; i++, e++) {
        if (e->active == 0) {
            continue;
        }
        prev = last;
        found = 0;
        j = 0;
        while (nodes[j].next != -1) {
            j = nodes[j].next;
            if (e->prio < nodes[j].key) {
                prev = j;
                found = 1;
                break;
            }
        }
        nodes[n].index = i;
        nodes[n].key = e->prio;
        if (found) {
            nodes[n].next = nodes[nodes[prev].prev].next;
            nodes[n].prev = nodes[prev].prev;
            nodes[nodes[prev].prev].next = n;
            nodes[nodes[n].next].prev = n;
        } else {
            nodes[n].next = nodes[prev].next;
            nodes[n].prev = prev;
            nodes[prev].next = n;
            last = n;
        }
        n++;
    }
    pb->dirty = 0;
}

void puddlePaddle_SetSpriteDispOff(s16 id);

// Create a sprite, hidden. Returns its index.
s16 puddlePaddle_SetSprite(u16 prio, s32 dir, s32 file, u16 arg3, s32 attr) {
    PuddlePaddleSprite *sprite;
    HuSprite *temp_v0_2;
    s16 i;

    sprite = puddlePaddle_Sprites;
    for (i = 0; i < 20; i++, sprite++) {
        if (sprite->active == 0) {
            sprite->sprFile = espFileLoad((dir << 16) | file);
            sprite->sprite = HuSprGrpCreate(1, 0);
            sprite->unk06 = 0xFF;
            HuSprAttrReset(sprite->sprite, 0, -1);
            HuSprResSet(sprite->sprite, 0, sprite->sprFile, 0);
            HuSprAttrSet(sprite->sprite, 0, attr);
            HuSprAnmModeSet(sprite->sprite, 0, arg3);
            HuSprPriSet(sprite->sprite, 0, prio);
            HuSprImageSet(sprite->sprite, 0, 0);
            HuSprAnmSpeedSet(sprite->sprite, 0, 1.0f);
            HuSprScaleSet(sprite->sprite, 0, 1.0f, 1.0f);
            HuSprPosSet(sprite->sprite, 0, 100, 100);
            temp_v0_2 = HuSprGet(sprite->sprite, 0);
            if (arg3 == 0) {
                sprite->frameCount = 99;
            } else {
                sprite->frameCount = temp_v0_2->unk_84->unk10;
            }
            sprite->active = 2;
            puddlePaddle_SetSpriteDispOff(i);
            break;
        }
    }
    return i;
}

// Show a sprite at a screen position.
void puddlePaddle_SetSpriteDispOn(s16 id, s32 x, s32 y) {
    PuddlePaddleSprite *entry = &puddlePaddle_Sprites[id];

    if (entry->active != 0) {
        HuSprImageSet(entry->sprite, 0, 0);
        HuSprAttrReset(entry->sprite, 0, 0x8000);
        HuSprPosSet(entry->sprite, 0, x, y);
        entry->active = 2;
    }
}

// Hide a sprite.
void puddlePaddle_SetSpriteDispOff(s16 id) {
    PuddlePaddleSprite *entry = &puddlePaddle_Sprites[id];

    if (entry->active != 0) {
        HuSprAttrSet(entry->sprite, 0, 0x8000);
        entry->active = 1;
    }
}

// Hide animated sprites that have reached their last frame.
void puddlePaddle_UpdateSprites(void) {
    PuddlePaddleSprite *sprite;
    s16 i;

    sprite = puddlePaddle_Sprites;
    for (i = 0; i < 20; i++, sprite++) {
        switch (sprite->active) {
            case 2:
                if (HuSprGet(sprite->sprite, 0)->unk_90 + 1 >= sprite->frameCount) {
                    HuSprAttrSet(sprite->sprite, 0, 0x8000);
                    HuSprImageSet(sprite->sprite, 0, 0);
                }
                break;
        }
    }
}

// Load an animated model, hidden. Returns its index.
s16 puddlePaddle_SetAnimModel(s16 dir, s32 file, f32 arg2, s16 id, s32 arg4, s32 arg5) {
    PuddlePaddleAnimModel *entry = puddlePaddle_AnimModels;
    HmfModel *model;
    s16 i;

    for (i = 0; i < 16; i++, entry++) {
        if (entry->active == 0) {
            entry->model = ModelRead3((dir << 16) | file, arg5);
            Hu3DModelAttrChange(entry->model, 4, 4);
            model = &HmfModelData[entry->model];
            model->unk40 = 0.0f;
            model->unk44 = 0.0f;
            if (model->hmf->unk98 != NULL) {
                model->hmf->unk98->unk08 = 0;
            }
            entry->id = id;
            entry->flags = arg4;
            entry->animSpeed = arg2;
            entry->playState = -1;
            entry->active = 1;
            break;
        }
    }
    return i;
}

// Add a linked copy of an animated model, hidden.
s16 puddlePaddle_LinkAnimModel(s16 link, f32 arg1, s16 id, s32 arg3) {
    PuddlePaddleAnimModel *entry = puddlePaddle_AnimModels;
    HmfModel *model;
    s16 i;

    for (i = 0; i < 16; i++, entry++) {
        if (entry->active == 0) {
            entry->model = Hu3DModelLink(link);
            Hu3DModelAttrChange(entry->model, 4, 4);
            model = &HmfModelData[entry->model];
            model->unk40 = 0.0f;
            model->unk44 = 0.0f;
            if (model->hmf->unk98 != NULL) {
                model->hmf->unk98->unk08 = 0;
            }
            entry->id = id;
            entry->flags = arg3;
            entry->animSpeed = arg1;
            entry->playState = -1;
            entry->active = 1;
            break;
        }
    }
    return i;
}

// Index of an idle animated model with a given number, or -1.
s16 puddlePaddle_FindAnimModel(s16 id) {
    PuddlePaddleAnimModel *entry = puddlePaddle_AnimModels;
    s16 i;

    for (i = 0; i < 16; i++, entry++) {
        if (entry->active != 0 && entry->id == id && (HmfModelData[entry->model].unk18 & 4) && entry->playState == -1) {
            break;
        }
    }
    if (i == 16) {
        return -1;
    }
    return i;
}

// Show an animated model, starting its animation now or after a delay.
s32 puddlePaddle_SetAnimModelDispOn(s16 index, f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 scale, f32 speed) {
    PuddlePaddleAnimModel *entry;
    HmfModel *model;

    if (index >= 16) {
        return 0;
    }
    if (puddlePaddle_AnimModels[index].active == 0) {
        return 0;
    }
    entry = &puddlePaddle_AnimModels[index];
    model = &HmfModelData[entry->model];
    if ((model->unk18 & 4) && entry->playState == -1) {
        Hu3DModelPosSet(entry->model, x, y, z);
        Hu3DModelScaleSet(entry->model, scale, scale, scale);
        entry->rot.x = rx;
        entry->rot.y = ry;
        entry->rot.z = rz;
        if (speed == 0.0f) {
            Hu3DModelAttrChange(entry->model, 4, 0);
            entry->playState = 1;
            entry->startDelay = 0.0f;
            entry->delayTimer = 0.0f;
            model->unk44 = entry->animSpeed;
        } else {
            entry->playState = 0;
            entry->startDelay = speed;
            entry->delayTimer = 0.0f;
        }
        return 1;
    }
    return 0;
}

void HuMtxRotXYZF(f32 *, f32, f32, f32);

// Start delayed animations and restart or hide finished ones.
void puddlePaddle_UpdateAnimModels(void) {
    PuddlePaddleAnimModel *entry = puddlePaddle_AnimModels;
    HmfModel *model;
    f32 time;
    s16 i;

    for (i = 0; i < 16; i++, entry++) {
        if (entry->active == 0) {
            continue;
        }
        if (entry->playState == -1) {
            continue;
        }
        model = &HmfModelData[entry->model];
        HuMtxRotXYZF(model->mtx, entry->rot.x, entry->rot.y, entry->rot.z);
        if (entry->playState != 0) {
            if (model->unk40 >= D_800CCF58_main[HmfModelData[entry->model].unk02].unk02) {
                model->unk40 = 0.0f;
                if (model->hmf->unk98 != NULL) {
                    model->hmf->unk98->unk08 = 0;
                }
                if (!(entry->flags & 1)) {
                    Hu3DModelAttrChange(entry->model, 4, 4);
                    entry->playState = -1;
                    model->unk44 = 0.0f;
                }
            }
        } else {
            time = entry->delayTimer;
            entry->delayTimer = time + 1.0f;
            if (time >= entry->startDelay) {
                Hu3DModelAttrChange(entry->model, 4, 0);
                entry->playState = 1;
                model->unk44 = entry->animSpeed;
            }
        }
    }
}

s16 puddlePaddle_CreateStripBillModel(HuSprite_Unk84_Struct *arg0, f32 arg1);
s16 puddlePaddle_CreateFrameBillModel(HuSprite_Unk84_Struct *arg0, f32 arg1);

// Create a billboard model in a free slot.
s16 puddlePaddle_SetBillModel(s32 dir, s32 file, s16 delay, s16 id, s32 flags) {
    PuddlePaddleBill *entry = puddlePaddle_BillModels;
    s16 sprite;
    s16 i;

    for (i = 0; i < 16; i++, entry++) {
        if (entry->active == 0) {
            sprite = espFileLoad((dir << 16) | file);
            entry->sprite = sprite;
            if (flags & 1) {
                entry->model = puddlePaddle_CreateFrameBillModel(HuSprResGet(sprite), 1.0f);
            } else {
                entry->model = puddlePaddle_CreateStripBillModel(HuSprResGet(sprite), 1.0f);
            }
            if (flags & 8) {
                Hu3DModelAttrChange(entry->model, 4, 4);
            }
            entry->px = &HmfModelData[entry->model].pos.x;
            entry->py = &HmfModelData[entry->model].pos.y;
            entry->pz = &HmfModelData[entry->model].pos.z;
            entry->id = id;
            entry->flags = flags;
            entry->frames = HuSprResGet(sprite)->unk10;
            entry->frame = 0;
            entry->timer = 0;
            entry->delay = delay;
            entry->active = 1;
            break;
        }
    }
    return i;
}

// Index of an idle billboard with a given number, or -1.
s16 puddlePaddle_FindBillModel(s16 id) {
    PuddlePaddleBill *entry = puddlePaddle_BillModels;
    s16 i;

    for (i = 0; i < 16; i++, entry++) {
        if (entry->active != 0 && entry->id == id && (HmfModelData[entry->model].unk18 & 4) && (entry->flags & 8)) {
            break;
        }
    }
    if (i == 16) {
        return -1;
    }
    return i;
}

// Show a billboard at a position.
void puddlePaddle_SetBillModelDispOn(s16 billId, f32 posX, f32 posY, f32 posZ) {
    if (billId < 16) {
        HmfModel *model = &HmfModelData[puddlePaddle_BillModels[billId].model];

        model->pos.x = posX;
        model->pos.y = posY;
        model->pos.z = posZ;
        Hu3DModelAttrChange(puddlePaddle_BillModels[billId].model, 4, 0);
        puddlePaddle_BillModels[billId].flags &= ~0x18;
    }
}

// Show a billboard that follows the given coordinates.
void puddlePaddle_AttachBillModel(s16 billId, f32 *posX, f32 *posY, f32 *posZ) {
    if (billId < 16) {
        HmfModel *model = &HmfModelData[puddlePaddle_BillModels[billId].model];

        if (posX != NULL) {
            puddlePaddle_BillModels[billId].px = posX;
        } else {
            puddlePaddle_BillModels[billId].px = &model->pos.x;
        }
        if (posY != NULL) {
            puddlePaddle_BillModels[billId].py = posY;
        } else {
            puddlePaddle_BillModels[billId].py = &model->pos.y;
        }
        if (posZ != NULL) {
            puddlePaddle_BillModels[billId].pz = posZ;
        } else {
            puddlePaddle_BillModels[billId].pz = &model->pos.z;
        }
        Hu3DModelAttrChange(puddlePaddle_BillModels[billId].model, 4, 0);
        puddlePaddle_BillModels[billId].flags &= ~0x18;
        puddlePaddle_BillModels[billId].flags |= 0x10;
    }
}

// Billboard slot by index, or NULL.
PuddlePaddleBill *puddlePaddle_GetBillModel(s16 index) {
    if (index >= 16) {
        return NULL;
    }
    return &puddlePaddle_BillModels[index];
}

// Model of a billboard slot, or NULL.
HmfModel *puddlePaddle_GetBillModelData(s16 index) {
    if (index >= 16) {
        return NULL;
    }
    return &HmfModelData[puddlePaddle_BillModels[index].model];
}

void puddlePaddle_BillModelFrameSet(u16 model, HuSprite_Unk84_Struct *spr, u16 frame);

// Turn the shown billboards to the camera and step their animation.
void puddlePaddle_UpdateBillModels(void) {
    PuddlePaddleBill *entry = puddlePaddle_BillModels;
    HmfModel *model;
    s32 flags;
    s16 i;

    for (i = 0; i < 16; i++, entry++) {
        if (entry->active == 0) {
            continue;
        }
        flags = entry->flags;
        if (flags & 8) {
            continue;
        }
        model = &HmfModelData[entry->model];
        if (flags & 0x10) {
            model->pos.x = *entry->px;
            model->pos.y = *entry->py;
            model->pos.z = *entry->pz;
        }
        model->rot.x = CRot.x;
        model->rot.y = CRot.y;
        if (!(entry->flags & 1)) {
            continue;
        }
        if (!(entry->flags & 2)) {
            continue;
        }
        if (++entry->timer > entry->delay) {
            entry->timer = 0;
            puddlePaddle_BillModelFrameSet(entry->model, HuSprResGet(entry->sprite), entry->frame);
            if (++entry->frame >= entry->frames) {
                if (entry->flags & 4) {
                    entry->frame = 0;
                } else {
                    entry->frame = 0;
                    entry->flags |= 8;
                    Hu3DModelAttrChange(entry->model, 4, 4);
                }
            }
        }
    }
}

// Make a still billboard model, drawing the image as a stack of strips.
s16 puddlePaddle_CreateStripBillModel(HuSprite_Unk84_Struct *arg0, f32 arg1) {
    HmfData *temp_s6;
    Gfx *temp_v0_0;
    Gfx *temp_v0;
    u32 temp_s5;
    s32 temp_s0;
    s32 var_s7;
    s16 temp_v0_2;
    s16 var_s4;

    temp_v0_0 = temp_v0 = HuMemAlloc(0x10000);
    temp_v0_2 = Hu3DDisplayListModelCreate(0x4C1, temp_v0_0, 4);
    temp_s6 = HmfModelData[temp_v0_2].hmf;
    temp_s6->unk60->unk50 |= 0x01010000;
    temp_s5 = puddlePaddle_BillModelVtxSet(arg0, temp_s6, 1.0f, 0, 0x64);
    gSPDisplayList(temp_v0++, osVirtualToPhysical(puddlePaddle_BillModelInitGfx));
    gDPPipeSync(temp_v0++);
    gDPSetCycleType(temp_v0++, G_CYC_1CYCLE);
    gDPPipeSync(temp_v0++);
    gSPClearGeometryMode(temp_v0++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(temp_v0++, G_ZBUFFER | G_SHADE | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    gDPSetColorDither(temp_v0++, G_CD_NOISE);
    gDPSetTexturePersp(temp_v0++, G_TP_NONE);
    gDPSetTextureFilter(temp_v0++, G_TF_BILERP);
    gDPSetTextureConvert(temp_v0++, G_TC_FILT);
    gDPSetAlphaDither(temp_v0++, G_AD_PATTERN);
    gDPSetAlphaCompare(temp_v0++, G_AC_NONE);
    gDPSetBlendColor(temp_v0++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(temp_v0++);
    gDPSetRenderMode(temp_v0++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineLERP(temp_v0++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetPrimColor(temp_v0++, 0, 0, 0xFF, 0xFF, 0xFF, arg1 * 255.0f);
    gDPPipeSync(temp_v0++);
    gSPTexture(temp_v0++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(temp_v0++, G_TP_PERSP);
    if (arg0->unk1A >= 2) {
        gDPSetTextureLUT(temp_v0++, G_TT_RGBA16);
        var_s7 = 0x800;
        if (arg0->unk18 == 4) {
            gDPLoadTLUT_pal16(temp_v0++, 0, arg0->unk0C);
        } else {
            gDPLoadTLUT_pal256(temp_v0++, arg0->unk0C);
        }
    } else {
        gDPSetTextureLUT(temp_v0++, G_TT_NONE);
        var_s7 = 0x1000;
    }
    gDPPipeSync(temp_v0++);
    for (var_s4 = 0; var_s4 < temp_s5; var_s4++) {
        gSPSegment(temp_v0++, 0x02, osVirtualToPhysical(arg0->unk08 + var_s7 * var_s4));
        gDPLoadTextureBlock(temp_v0++, 0x02000000, G_IM_FMT_CI, G_IM_SIZ_8b,
                            arg0->unk00->unk04, arg0->unk00->unk06 / temp_s5, 0,
                            G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                            G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPPipeSync(temp_v0++);
        gSPSegment(temp_v0++, 0x01, osVirtualToPhysical(&temp_s6->unk44[0][var_s4 * 4]));
        gSPVertex(temp_v0++, 0x01000000, 4, 0);
        gSP2Triangles(temp_v0++, 0, 1, 2, 0, 1, 3, 2, 0);
    }
    gSPClearGeometryMode(temp_v0++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(temp_v0++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(temp_v0++);
    gSPEndDisplayList(temp_v0++);
    temp_s0 = (u32)temp_v0 - (u32)temp_v0_0;
    temp_s6->unk3C->unk00[0] = HuMemAllocTag(temp_s0, temp_s6->unk0E);
    bcopy(temp_v0_0, temp_s6->unk3C->unk00[0], temp_s0);
    HuMemFree(temp_v0_0);
    return temp_v0_2;
}

// Make a billboard model drawn as one quad, whose image can be changed.
s16 puddlePaddle_CreateFrameBillModel(HuSprite_Unk84_Struct *arg0, f32 arg1) {
    HmfData *temp_s4;
    Gfx *temp_v0_0;
    Gfx *temp_v0;
    s32 temp_s0;
    s16 temp_v0_2;
    s16 var_a2;
    s16 var_s1;

    temp_v0_0 = temp_v0 = HuMemAlloc(0x10000);
    temp_v0_2 = Hu3DDisplayListModelCreate(0x4C1, temp_v0_0, 4);
    temp_s4 = HmfModelData[temp_v0_2].hmf;
    temp_s4->unk60->unk50 |= 0x01010000;
    HuMemFree(temp_s4->unk3C);
    temp_s4->unk3C = HuMemAllocTag(0x14, D_800CDD6A_main);
    puddlePaddle_BillModelVtxSet(arg0, temp_s4, 1.0f, 0, 0x1E);
    gSPDisplayList(temp_v0++, osVirtualToPhysical(puddlePaddle_BillModelInitGfx));
    gDPPipeSync(temp_v0++);
    gDPSetCycleType(temp_v0++, G_CYC_1CYCLE);
    gDPPipeSync(temp_v0++);
    gSPClearGeometryMode(temp_v0++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(temp_v0++, G_ZBUFFER | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR);
    gDPSetColorDither(temp_v0++, G_CD_NOISE);
    gDPSetTexturePersp(temp_v0++, G_TP_NONE);
    gDPSetTextureFilter(temp_v0++, G_TF_BILERP);
    gDPSetTextureConvert(temp_v0++, G_TC_FILT);
    gDPSetAlphaDither(temp_v0++, G_AD_PATTERN);
    gDPSetAlphaCompare(temp_v0++, G_AC_NONE);
    gDPSetBlendColor(temp_v0++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(temp_v0++);
    gDPSetRenderMode(temp_v0++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    if (arg0->unk1A >= 2) {
        gDPSetCombineLERP(temp_v0++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        gDPSetPrimColor(temp_v0++, 0, 0, 0xFF, 0xFF, 0xFF, arg1 * 255.0f);
    } else {
        if (arg0->unk18 & 0x8000) {
            gDPSetCombineLERP(temp_v0++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        } else {
            gDPSetCombineLERP(temp_v0++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        }
        gDPSetPrimColor(temp_v0++, 0, 0, 0xFF, 0xFF, 0xFF, arg1 * 255.0f);
    }
    gDPPipeSync(temp_v0++);
    gSPTexture(temp_v0++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(temp_v0++, G_TP_PERSP);
    if (arg0->unk1A >= 2) {
        gDPSetTextureLUT(temp_v0++, G_TT_RGBA16);
        if (arg0->unk18 == 4) {
            gDPLoadTLUT_pal16(temp_v0++, 0, arg0->unk0C);
        } else {
            gDPLoadTLUT_pal256(temp_v0++, arg0->unk0C);
        }
        gDPPipeSync(temp_v0++);
        var_a2 = 2;
    } else {
        gDPSetTextureLUT(temp_v0++, G_TT_NONE);
        gDPPipeSync(temp_v0++);
        var_a2 = (arg0->unk18 & 0x8000) ? 4 : 0;
    }
    switch (arg0->unk18 & 0xFFF) {
        case 4:
            gDPLoadTextureBlock_4b(temp_v0++, 0x02000000, var_a2,
                                   arg0->unk00->unk04, arg0->unk00->unk06, 0,
                                   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 8:
            gDPLoadTextureBlock(temp_v0++, 0x02000000, var_a2, G_IM_SIZ_8b,
                                arg0->unk00->unk04, arg0->unk00->unk06, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 16:
            gDPLoadTextureBlock(temp_v0++, 0x02000000, var_a2, G_IM_SIZ_16b,
                                arg0->unk00->unk04, arg0->unk00->unk06, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
    }
    gDPPipeSync(temp_v0++);
    gSPSegment(temp_v0++, 0x01, osVirtualToPhysical(temp_s4->unk44[0]));
    gSPVertex(temp_v0++, 0x01000000, 4, 0);
    gSP2Triangles(temp_v0++, 0, 1, 2, 0, 1, 3, 2, 0);
    gSPClearGeometryMode(temp_v0++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(temp_v0++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(temp_v0++);
    gSPEndDisplayList(temp_v0++);
    temp_s0 = (u32)temp_v0 - (u32)temp_v0_0;
    temp_s4->unk3C->unk00[0] = temp_s4->unk3C->unk10 = HuMemAllocTag(temp_s0, temp_s4->unk0E);
    bcopy(temp_v0_0, temp_s4->unk3C->unk00[0], temp_s0);
    HuMemFree(temp_v0_0);
    for (var_s1 = 0; var_s1 < D_800D1FF0_main; var_s1++) {
        temp_v0 = *(temp_s4->unk3C->unk00 + (var_s1 + 1)) = HuMemAllocTag(0x100, temp_s4->unk0E);
        gDPPipeSync(temp_v0++);
        gSPSegment(temp_v0++, 0x02, osVirtualToPhysical(arg0->unk00->unk00));
        gSPDisplayList(temp_v0++, osVirtualToPhysical(temp_s4->unk3C->unk10));
        gSPEndDisplayList(temp_v0++);
    }
    temp_s4->unk3C->unk00[0] = temp_s4->unk3C->unk00[D_800D2008_main + 1];
    return temp_v0_2;
}

// Make a billboard model whose image and color can be changed.
s16 puddlePaddle_CreateTintBillModel(HuSprite_Unk84_Struct *arg0, RGBA *arg1) {
    HmfData *temp_s4;
    Gfx *temp_v0_0;
    Gfx *temp_v0_2;
    s32 temp_s0;
    s32 temp_v0;
    s32 var_a2;
    s32 var_s1;

    temp_v0_0 = temp_v0_2 = HuMemAlloc(0x10000);
    temp_v0 = Hu3DDisplayListModelCreate(0x8C1, temp_v0_0, 4);
    temp_s4 = HmfModelData[temp_v0].hmf;
    temp_s4->unk60->unk50 |= 0x01010000;
    HuMemFree(temp_s4->unk3C);
    temp_s4->unk3C = HuMemAllocTag(0x18, D_800CDD6A_main);
    puddlePaddle_BillModelVtxSet(arg0, temp_s4, 1.0f, 0, 0);
    gSPDisplayList(temp_v0_2++, osVirtualToPhysical(puddlePaddle_BillModelInitGfx));
    gDPPipeSync(temp_v0_2++);
    gDPSetCycleType(temp_v0_2++, G_CYC_1CYCLE);
    gDPPipeSync(temp_v0_2++);
    gSPClearGeometryMode(temp_v0_2++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(temp_v0_2++, G_ZBUFFER | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR);
    gDPSetColorDither(temp_v0_2++, G_CD_NOISE);
    gDPSetTexturePersp(temp_v0_2++, G_TP_NONE);
    gDPSetTextureFilter(temp_v0_2++, G_TF_BILERP);
    gDPSetTextureConvert(temp_v0_2++, G_TC_FILT);
    gDPSetAlphaDither(temp_v0_2++, G_AD_PATTERN);
    gDPSetAlphaCompare(temp_v0_2++, G_AC_NONE);
    gDPSetBlendColor(temp_v0_2++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(temp_v0_2++);
    gDPSetRenderMode(temp_v0_2++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    if (arg0->unk18 & 0x8000) {
        gDPSetCombineLERP(temp_v0_2++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
    } else {
        gDPSetCombineLERP(temp_v0_2++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    }
    gDPPipeSync(temp_v0_2++);
    gSPEndDisplayList(temp_v0_2++);
    temp_s0 = (u32)temp_v0_2 - (u32)temp_v0_0;
    temp_s4->unk3C->unk10 = HuMemAllocTag(temp_s0, temp_s4->unk0E);
    bcopy(temp_v0_0, temp_s4->unk3C->unk10, temp_s0);
    HuMemFree(temp_v0_0);
    temp_v0_0 = temp_v0_2 = HuMemAlloc(0x10000);
    gSPTexture(temp_v0_2++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(temp_v0_2++, G_TP_PERSP);
    if (arg0->unk1A >= 2) {
        gDPSetTextureLUT(temp_v0_2++, G_TT_RGBA16);
        if (arg0->unk18 == 4) {
            gDPLoadTLUT_pal16(temp_v0_2++, 0, arg0->unk0C);
        } else {
            gDPLoadTLUT_pal256(temp_v0_2++, arg0->unk0C);
        }
        gDPPipeSync(temp_v0_2++);
        var_a2 = 2;
    } else {
        gDPSetTextureLUT(temp_v0_2++, G_TT_NONE);
        gDPPipeSync(temp_v0_2++);
        var_a2 = (arg0->unk18 & 0x8000) ? 4 : 0;
    }
    switch (arg0->unk18 & 0xFFF) {
        case 4:
            gDPLoadTextureBlock_4b(temp_v0_2++, 0x02000000, var_a2,
                                   arg0->unk00->unk04, arg0->unk00->unk06, 0,
                                   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 8:
            gDPLoadTextureBlock(temp_v0_2++, 0x02000000, var_a2, G_IM_SIZ_8b,
                                arg0->unk00->unk04, arg0->unk00->unk06, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 16:
            gDPLoadTextureBlock(temp_v0_2++, 0x02000000, var_a2, G_IM_SIZ_16b,
                                arg0->unk00->unk04, arg0->unk00->unk06, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
    }
    gDPPipeSync(temp_v0_2++);
    gSPSegment(temp_v0_2++, 0x01, osVirtualToPhysical(temp_s4->unk44[0]));
    gSPVertex(temp_v0_2++, 0x01000000, 4, 0);
    gSP2Triangles(temp_v0_2++, 0, 1, 2, 0, 1, 3, 2, 0);
    gSPClearGeometryMode(temp_v0_2++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(temp_v0_2++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(temp_v0_2++);
    gSPEndDisplayList(temp_v0_2++);
    temp_s0 = (u32)temp_v0_2 - (u32)temp_v0_0;
    temp_s4->unk3C->unk14 = HuMemAllocTag(temp_s0, temp_s4->unk0E);
    bcopy(temp_v0_0, temp_s4->unk3C->unk14, temp_s0);
    HuMemFree(temp_v0_0);
    for (var_s1 = 0; var_s1 < D_800D1FF0_main; var_s1++) {
        temp_v0_2 = temp_s4->unk3C->unk00[var_s1 + 1] = HuMemAllocTag(0x100, temp_s4->unk0E);
        gDPPipeSync(temp_v0_2++);
        gSPSegment(temp_v0_2++, 0x02, osVirtualToPhysical(arg0->unk00->unk00));
        gSPDisplayList(temp_v0_2++, osVirtualToPhysical(temp_s4->unk3C->unk10));
        gDPSetPrimColor(temp_v0_2++, 0, 0, arg1->r, arg1->g, arg1->b, arg1->a);
        gDPPipeSync(temp_v0_2++);
        gSPDisplayList(temp_v0_2++, osVirtualToPhysical(temp_s4->unk3C->unk14));
        gDPPipeSync(temp_v0_2++);
        gSPEndDisplayList(temp_v0_2++);
    }
    temp_s4->unk3C->unk00[0] = temp_s4->unk3C->unk00[D_800D2008_main + 1];
    return temp_v0;
}

// Show a given frame on a billboard model.
void puddlePaddle_BillModelFrameSet(u16 modelId, HuSprite_Unk84_Struct *arg1, u16 arg2) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *temp_s2 = model->hmf;
    Gfx *temp_s0 = temp_s2->unk3C->unk00[D_800D2008_main + 1];

    temp_s2->unk3C->unk00[0] = temp_s0;
    gDPPipeSync(&temp_s0[0]);
    gSPSegment(&temp_s0[1], 0x02, osVirtualToPhysical(arg1->unk00[arg2].unk00));
    gSPDisplayList(&temp_s0[2], osVirtualToPhysical(temp_s2->unk3C->unk10));
    gDPPipeSync(&temp_s0[3]);
    gSPEndDisplayList(&temp_s0[4]);
}

// Show a given frame on a billboard model in a given color.
void puddlePaddle_BillModelFrameColorSet(u16 modelId, HuSprite_Unk84_Struct *arg1, u16 arg2, RGBA *arg3) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *temp_s3 = model->hmf;
    HmfModelData_Unk64_Unk3C_Struct *temp_v1 = temp_s3->unk3C;
    Gfx *temp_s0 = temp_v1->unk00[D_800D2008_main + 1];

    temp_v1->unk00[0] = temp_s0;
    gDPPipeSync(&temp_s0[0]);
    gSPSegment(&temp_s0[1], 0x02, osVirtualToPhysical(arg1->unk00[arg2].unk00));
    gSPDisplayList(&temp_s0[2], osVirtualToPhysical(temp_s3->unk3C->unk10));
    gDPSetPrimColor(&temp_s0[3], 0, 0, arg3->r, arg3->g, arg3->b, arg3->a);
    gDPPipeSync(&temp_s0[4]);
    gSPDisplayList(&temp_s0[5], osVirtualToPhysical(temp_s3->unk3C->unk14));
    gDPPipeSync(&temp_s0[6]);
    gSPEndDisplayList(&temp_s0[7]);
}

// Build the vertices for a billboard model. Returns the number of strips the image needs.
s16 puddlePaddle_BillModelVtxSet(HuSprite_Unk84_Struct *arg0, HmfData *arg1, f32 arg2, u16 arg3, u16 arg4) {
    Vtx *temp_s7;
    Vtx *var_s1;
    Vtx_t *var_t0;
    Vtx_t *var_a3;
    s32 var_a2;
    s32 temp_s4;
    s32 temp_a1;
    s32 sp24;
    s32 temp_f2;
    s32 var_s0;
    s32 var_s2;
    s32 sp2C;
    s32 temp_lo;
    s32 temp_s3;
    s32 var_s0_2;
    s32 var_a2_2;

    if (arg0->unk1A >= 2) {
        var_a2 = 0x800;
    } else {
        var_a2 = 0x1000;
    }
    temp_s4 = arg0->unk00->unk04;
    temp_a1 = arg0->unk00->unk06;
    sp24 = (f64)(temp_s4 * 0x64) * arg2 / 32.0;
    temp_f2 = (f64)(temp_a1 * 0x64) * arg2 / 32.0;
    if ((arg0->unk18 & 0xFFF) == 4) {
        var_s0 = ((temp_s4 + 1) & 0xFFFE) * temp_a1 * 4;
    } else {
        var_s0 = temp_s4 * temp_a1 * arg0->unk18;
    }
    var_s0 = (var_s0 < 0) ? (var_s0 + 7) : var_s0;
    var_s0 >>= 3;
    var_s2 = var_s0 / var_a2;
    if (var_s2 <= 0) {
        var_s2 = 1;
    }
    sp2C = temp_a1 / var_s2;
    temp_lo = temp_f2 / var_s2;
    temp_s3 = var_s2 * 4;
    temp_s7 = var_s1 = HuMemAllocTag(temp_s3 * sizeof(Vtx), arg1->unk0E);
    memset(temp_s7, 0, temp_s3 * sizeof(Vtx));
    for (var_s0_2 = 0; var_s0_2 < var_s2; var_s0_2++, var_s1 += 4) {
        var_s1[0].v.ob[0] = (s32)(sp24 * 0.5);
        var_s1[0].v.ob[1] = (s32)(temp_f2 * 0.5 - temp_lo * var_s0_2);
        var_s1[0].v.tc[0] = (temp_s4 - 1) * 64;
        var_s1[0].v.tc[1] = 0;
        var_s1[1].v.ob[0] = (s32)(sp24 * 0.5);
        var_s1[1].v.ob[1] = (s32)(temp_f2 * 0.5 - temp_lo * (var_s0_2 + 1));
        var_s1[1].v.tc[0] = (temp_s4 - 1) * 64;
        var_s1[1].v.tc[1] = (sp2C - 1) * 64;
        var_s1[2].v.ob[0] = (s32) - (sp24 * 0.5);
        var_s1[2].v.ob[1] = (s32)(temp_f2 * 0.5 - temp_lo * var_s0_2);
        var_s1[2].v.tc[0] = 0;
        var_s1[2].v.tc[1] = 0;
        var_s1[3].v.ob[0] = (s32) - (sp24 * 0.5);
        var_s1[3].v.ob[1] = (s32)(temp_f2 * 0.5 - temp_lo * (var_s0_2 + 1));
        var_s1[3].v.tc[0] = 0;
        var_s1[3].v.tc[1] = (sp2C - 1) * 64;
        for (var_a2_2 = 0; var_a2_2 < 4; var_a2_2++) {
            var_s1[var_a2_2].v.ob[0] += arg3;
            var_s1[var_a2_2].v.ob[1] += arg4;
            var_s1[var_a2_2].v.ob[2] = 0;
            var_s1[var_a2_2].v.flag = 0;
            var_s1[var_a2_2].v.cn[3] = 0xFF;
            var_s1[var_a2_2].v.cn[0] = var_s1[var_a2_2].v.cn[1] = var_s1[var_a2_2].v.cn[2] = 0;
        }
    }
    var_s1 = temp_s7;
    for (var_s0_2 = 0; var_s0_2 < D_800D1FF0_main; var_s0_2++) {
        arg1->unk44[var_s0_2] = HuMemAllocTag(temp_s3 * sizeof(Vtx), arg1->unk0E);
        var_t0 = &arg1->unk44[var_s0_2]->v;
        var_a3 = &var_s1->v;
        for (var_a2_2 = 0; var_a2_2 < temp_s3; var_a2_2++) {
            *(var_t0++) = *(var_a3++);
        }
    }
    HuMemFree(temp_s7);
    return var_s2;
}

// Remove the function whose work is passed in.
void puddlePaddle_ResetCurrentFunc(s32 unused, PuddlePaddleF410Arg *arg) {
    puddlePaddle_ResetFunc(arg->index, arg);
}

// Returns 0.
s32 puddlePaddle_ReturnZeroA(void) {
    s32 sp0[6];

    return 0;
}

// Returns 0.
s32 puddlePaddle_ReturnZeroB(void) {
    s32 sp0[6];

    return 0;
}

typedef struct PuddleTriPlane {
    /* 0x00 */ Vec normal;
    /* 0x0C */ f32 dist;
    /* 0x10 */ s8 axis;
} PuddleTriPlane;

typedef struct PuddleCollider {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s8 active;
    /* 0x05 */ char unk05[0x5B];
    /* 0x60 */ Vec points[4];
    /* 0x90 */ Vec pos;
    /* 0x9C */ char unk9C[0x24];
    /* 0xC0 */ s16 count;
    /* 0xC2 */ char unkC2[2];
    /* 0xC4 */ f32 height;
    /* 0xC8 */ PuddleTriPlane plane;
    /* 0xDC */ f32 radius;
    /* 0xE0 */ char unkE0[4];
} PuddleCollider; // sizeof 0xE4

extern PuddleCollider *puddlePaddle_Colliders;
void puddlePaddle_CalcPlane(Vec *tri, PuddleTriPlane *plane);

// Change a shape's points. It only acts on a negative index.
void puddlePaddle_SetColliderPoints(s16 id, Vec *points, f32 height) {
    PuddleCollider *cols;
    PuddleCollider *col;

    if (id < 0) {
        cols = puddlePaddle_Colliders;
        col = (PuddleCollider *)(id * sizeof(PuddleCollider) + (u32)cols);
        if (col->active) {
            memcpy(col->points, points, col->count * sizeof(Vec));
            col->height = height;
            puddlePaddle_CalcPlane(col->points, &col->plane);
        }
    }
}

// Does nothing.
void puddlePaddle_Nothing(void) {
    s32 sp0[8];
}

// Set up a list of model numbers for a trail, all -1.
void puddlePaddle_InitTrail(PuddleTrail *trail, s32 length, f32 arg2, s16 arg3) {
    if (trail != NULL) {
        trail->count = length + 1;
        trail->buf = HuMemAllocTag(trail->count * sizeof(s16), 0x7918);
        memset(trail->buf, -1, trail->count * sizeof(s16));
        trail->pos.x = trail->pos.y = trail->pos.z = 0.0f;
        trail->rot.x = trail->rot.y = trail->rot.z = 0.0f;
        trail->unk24 = arg2;
        trail->unk28 = arg3;
    }
}

typedef struct PuddleMover {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s16 *list;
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
} PuddleMover;

struct PuddlePlane;
struct PuddlePoly;

s16 puddlePaddle_CollideCylinder(PuddleCollider *col, PuddleMover *m);
s16 puddlePaddle_CollideSphere(PuddleCollider *col, PuddleMover *m);
s16 puddlePaddle_CollidePlane(struct PuddlePlane *plane, PuddleMover *m);
s16 puddlePaddle_CollidePolygonXZ(struct PuddlePoly *p, Object *m);

// Test a ball against its shapes, record what it hit and move it.
void puddlePaddle_MoveAndCollide(PuddleMover *m) {
    PuddleCollider *col;
    s16 id;
    s16 i;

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
        id = m->list[i];
        if (id == -1) {
            continue;
        }
        col = &puddlePaddle_Colliders[id];
        if (col->flags & 1) {
            continue;
        }
        if (col->flags & 0x400) {
            if (puddlePaddle_CollideCylinder(col, m)) {
                if (col->flags & 0x80) {
                    m->flags |= 1;
                } else {
                    m->hitCylinder = i;
                }
            }
        } else if (col->flags & 0x200) {
            if (puddlePaddle_CollideSphere(col, m)) {
                if (col->flags & 0x80) {
                    m->flags |= 1;
                } else {
                    m->hitBox = i;
                }
            }
        } else if (col->flags & 0x100) {
            if (puddlePaddle_CollidePlane((struct PuddlePlane *)col, m)) {
                m->hitPlane = i;
            }
        } else {
            if (puddlePaddle_CollidePolygonXZ((struct PuddlePoly *)col, (Object *)m)) {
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
s16 puddlePaddle_CollideCylinder(PuddleCollider *col, PuddleMover *m) {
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
s16 puddlePaddle_CollideSphere(PuddleCollider *col, PuddleMover *m) {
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

typedef struct PuddlePlane {
    /* 0x00 */ u32 flags;
    /* 0x04 */ char unk04[0x8C];
    /* 0x90 */ Vec pts[4];
    /* 0xC0 */ s16 count;
    /* 0xC2 */ char unkC2[6];
    /* 0xC8 */ Vec normal;
    /* 0xD4 */ f32 dist;
    /* 0xD8 */ s8 axis;
} PuddlePlane;

f32 puddlePaddle_PlaneDistance(PuddlePlane *plane, Vec *pos);
s16 puddlePaddle_PointInPolygon(PuddlePlane *plane, Vec *pos);

// Test a ball against a flat four-sided face and push it out.
s16 puddlePaddle_CollidePlane(PuddlePlane *plane, PuddleMover *m) {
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
        dist = puddlePaddle_PlaneDistance(plane, &next);
        if (side > 0.0f) {
            radius = m->radius;
            if ((dist > 0.0f) ? (radius <= dist) : (radius <= -dist)) {
                return 0;
            }
        }
    } else {
        dist = puddlePaddle_PlaneDistance(plane, &next);
        radius = m->radius;
        if ((dist > 0.0f) ? (radius <= dist) : (radius <= -dist)) {
            return 0;
        }
    }
    hit.x = -n.x * dist + next.x;
    hit.y = -n.y * dist + next.y;
    hit.z = -n.z * dist + next.z;
    result = puddlePaddle_PointInPolygon(plane, &hit);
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
s16 puddlePaddle_PointInPolygon(PuddlePlane *p, Vec *pos) {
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
f32 puddlePaddle_PlaneDistance(PuddlePlane *plane, Vec *pos) {
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;
    Vec n;
    f32 len;

    n.x = plane->normal.x;
    n.y = plane->normal.y;
    n.z = plane->normal.z;
    len = HuSqrtf(n.x * n.x + n.y * n.y + n.z * n.z);
    return (x * n.x + y * n.y + z * n.z - plane->dist) / len;
}

typedef struct PuddlePoly {
    /* 0x00 */ u32 flags;
    /* 0x04 */ char unk04[0x8C];
    /* 0x90 */ Vec pts[4];
    /* 0xC0 */ s16 count;
    /* 0xC4 */ f32 height;
} PuddlePoly;

f32 puddlePaddle_EdgeSide(Object *obj, Vec *a, Vec *b);

// Whether an object is inside a polygon seen from above, and low enough.
s16 puddlePaddle_CollidePolygonXZ(PuddlePoly *p, Object *m) {
    f32 side;
    f32 d;
    s16 i;
    s16 next;

    if (!(p->flags & 2) && m->coords.y > p->height) {
        return 0;
    }
    side = puddlePaddle_EdgeSide(m, &p->pts[0], &p->pts[1]);
    if (side == 0.0f) {
        return 0;
    }
    if (side > 0.0f) {
        for (i = 1; i < p->count; i++) {
            next = i + 1;
            if (next == p->count) {
                next = 0;
            }
            d = puddlePaddle_EdgeSide(m, &p->pts[i], &p->pts[next]);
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
            d = puddlePaddle_EdgeSide(m, &p->pts[i], &p->pts[next]);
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
f32 puddlePaddle_EdgeSide(Object *obj, Vec *a, Vec *b) {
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
u8 puddlePaddle_CalcLerp(f32 *out, u8 *timer, f32 start, f32 end, f32 duration) {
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
f32 puddlePaddle_CalcQuadraticBezier(f32 t, f32 p0, f32 p1, f32 p2) {
    if (t > 1.0f) {
        t = 1.0f;
    }
    return (1.0f - t) * (1.0f - t) * p0 + 2.0f * (1.0f - t) * t * p1 + t * t * p2;
}

// Fisher-Yates shuffle on [0, n-1].
void puddlePaddle_MakeRandPermutation(s16 *out, s16 n) {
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
void puddlePaddle_SyncWithModel(s32 arg0) {
    omObjData *obj = (omObjData *)arg0;
    HmfModel *model = &HmfModelData[obj->model[0]];

    obj->scale.x = model->scale.x;
    obj->scale.y = model->scale.y;
    obj->scale.z = model->scale.z;
    obj->trans.x = model->pos.x;
    obj->trans.y = model->pos.y;
    obj->trans.z = model->pos.z;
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
    obj->rot.x = model->rot.x;
    obj->rot.y = model->rot.y;
    obj->rot.z = model->rot.z;
}

// Plane through three points, and the axis it faces most.
void puddlePaddle_CalcPlane(Vec *tri, PuddleTriPlane *plane) {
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
    plane->normal.x = n[0];
    plane->normal.y = n[1];
    plane->normal.z = n[2];
    plane->axis = best;
}

// Angles pointing from one point to another.
void puddlePaddle_CalcPitchAndYaw(Vec from, Vec to, f32 *out) {
    f32 range = 360.0f;
    Vec diff;
    f32 angle;

    diff.x = to.x - from.x;
    diff.y = to.y - from.y;
    diff.z = to.z - from.z;
    angle = atan2df(diff.y, sqrtf(diff.x * diff.x + diff.z * diff.z));
    if (angle < 0.0f) {
        angle += range;
    } else if (angle >= range) {
        angle -= range;
    }
    *out++ = angle;
    angle = atan2df(diff.x, diff.z);
    if (angle < 0.0f) {
        angle += range;
    } else if (angle >= range) {
        angle -= range;
    }
    *out = angle;
}

// Wrap two angles so that they are no more than 180 degrees apart.
void puddlePaddle_AlignAngles(f32 *a, f32 *b) {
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
    diff = *b - *a;
    if (!(diff > 0.0f)) {
        diff = -diff;
    }
    if (diff > 180.0f) {
        if (*a < *b) {
            *b -= 360.0f;
        } else {
            *a -= 360.0f;
        }
    }
}

// Identity matrix.
void puddlePaddle_MakeIdentityMtx(HuMtx4F mtx) {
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
void puddlePaddle_MakeTransMtx(HuMtx4F mtx, f32 x, f32 y, f32 z) {
    puddlePaddle_MakeIdentityMtx(mtx);
    mtx[3][0] = x;
    mtx[3][1] = y;
    mtx[3][2] = z;
}

// Rotation matrix about X.
void puddlePaddle_MakeRotXMtx(HuMtx4F mtx, f32 angle) {
    puddlePaddle_MakeIdentityMtx(mtx);
    mtx[1][1] = cosdf(angle);
    mtx[1][2] = sindf(angle);
    mtx[2][1] = -sindf(angle);
    mtx[2][2] = cosdf(angle);
}

// Rotation matrix about Y.
void puddlePaddle_MakeRotYMtx(HuMtx4F mtx, f32 angle) {
    puddlePaddle_MakeIdentityMtx(mtx);
    mtx[0][0] = cosdf(angle);
    mtx[0][2] = -sindf(angle);
    mtx[2][0] = sindf(angle);
    mtx[2][2] = cosdf(angle);
}

// Multiply two matrices.
void puddlePaddle_MultiplyMtx(HuMtx4F a, HuMtx4F b, f32 *out) {
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            out[i * 4 + j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j] + a[i][3] * b[3][j];
        }
    }
}

// Turn a matrix's translation by its rotation.
void puddlePaddle_RotateOffset(f32 mtx[4][4], f32 *out) {
    *out++ = mtx[3][0] * mtx[0][0] + mtx[3][1] * mtx[1][0] + mtx[3][2] * mtx[2][0];
    *out++ = mtx[3][0] * mtx[0][1] + mtx[3][1] * mtx[1][1] + mtx[3][2] * mtx[2][1];
    *out = mtx[3][0] * mtx[0][2] + mtx[3][1] * mtx[1][2] + mtx[3][2] * mtx[2][2];
}

// Matrix from a position and X and Y rotations. The Z rotation is ignored.
void puddlePaddle_MakeModelMtx(f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, HuMtx4F out) {
    HuMtx4F trans;
    HuMtx4F mtxX;
    HuMtx4F mtxY;
    HuMtx4F rot;

    puddlePaddle_MakeTransMtx(trans, x, y, z);
    puddlePaddle_MakeRotXMtx(mtxX, rotX);
    puddlePaddle_MakeRotYMtx(mtxY, rotY);
    puddlePaddle_MultiplyMtx(mtxX, mtxY, rot);
    puddlePaddle_MultiplyMtx(rot, trans, out);
}

// Apply a matrix to a list of points.
void puddlePaddle_TransformPoints(Vec *in, s16 count, HuMtx4F mtx, Vec *out) {
    s16 i;

    for (i = 0; i < count; i++) {
        out[i].x = (mtx[3][0] + in[i].x) * mtx[0][0] + (mtx[3][1] + in[i].y) * mtx[1][0] + (mtx[3][2] + in[i].z) * mtx[2][0];
        out[i].y = (mtx[3][0] + in[i].x) * mtx[0][1] + (mtx[3][1] + in[i].y) * mtx[1][1] + (mtx[3][2] + in[i].z) * mtx[2][1];
        out[i].z = (mtx[3][0] + in[i].x) * mtx[0][2] + (mtx[3][1] + in[i].y) * mtx[1][2] + (mtx[3][2] + in[i].z) * mtx[2][2];
    }
}
