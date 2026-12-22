#include "common.h"
#include "mariosPuzzleParty.h"

extern s32 mariosPuzzleParty_BatchOffsetY[];
extern s16 mariosPuzzleParty_BatchModel;
extern omObjData *mariosPuzzleParty_BatchObj;

extern MariosPuzzlePartyBatch *mariosPuzzleParty_Batch;

void mariosPuzzleParty_BatchDraw(omObjData *);
extern u8 D_800D2008_main;
extern s16 mariosPuzzleParty_BatchCount;
extern Gfx *mariosPuzzleParty_BatchDL[];

extern Gfx mariosPuzzleParty_AnimTbl[];
extern u8 D_800D6A90_main;

// Create the batched sprite drawer.
void mariosPuzzleParty_BatchInit(s16 count) {
    Gfx *dl;
    omObjData *obj;
    s16 i;

    mariosPuzzleParty_Batch = HuMemAllocTag(count * 12, 0x7918);
    mariosPuzzleParty_BatchCount = 0;
    for (i = 0; i < 3; i++) {
        dl = HuMemAllocTag(0x3E80, 0x7918);
        mariosPuzzleParty_BatchDL[i] = dl;
        gSPEndDisplayList(dl);
    }
    obj = omAddObj(2000, 0, 0, -1, mariosPuzzleParty_BatchDraw);
    mariosPuzzleParty_BatchObj = obj;
    omSetStatBit(obj, 0xA0);
    mariosPuzzleParty_BatchModel = Hu3DDisplayListModelCreate(0, mariosPuzzleParty_BatchDL[D_800D2008_main], 2);
}

// Add one sprite image with a number of slots.
void mariosPuzzleParty_BatchGroupAdd(s32 dataNum, s16 count) {
    MariosPuzzlePartyBatchSprite *entries;
    s16 sprite;
    s16 group;
    s16 i;

    mariosPuzzleParty_Batch[mariosPuzzleParty_BatchCount].entries = entries = HuMemAllocTag(count * sizeof(MariosPuzzlePartyBatchSprite), 0x7918);
    sprite = espFileLoad(dataNum);
    mariosPuzzleParty_Batch[mariosPuzzleParty_BatchCount].sprite = sprite;
    group = HuSprGrpCreate(1, 0);
    mariosPuzzleParty_Batch[mariosPuzzleParty_BatchCount].group = group;
    HuSprResSet(group, 0, sprite, 0);
    HuSprAttrReset(group, 0, 0xFFFF);
    HuSprAttrSet(group, 0, 0x8000);
    mariosPuzzleParty_Batch[mariosPuzzleParty_BatchCount].count = count;
    for (i = 0; i < count; i++) {
        entries->active = 0;
        entries++;
    }
    mariosPuzzleParty_BatchCount++;
}

// Build the display list of all batched sprites.
void mariosPuzzleParty_BatchDraw(omObjData *obj) {
    Gfx *gfx;
    MariosPuzzlePartyBatch *group;
    MariosPuzzlePartyBatchSprite *entry;
    HuSprite_Unk84_Struct *anim;
    void *image;
    s16 w;
    s16 h;
    s16 ofsY;
    s16 i;
    s16 j;

    gfx = (Gfx *)(HmfModelData[mariosPuzzleParty_BatchModel].hmf->unk3C = (void *)mariosPuzzleParty_BatchDL[D_800D2008_main]);
    if (mariosPuzzleParty_BatchCount == 0) {
        gSPEndDisplayList(gfx++);
        return;
    }
    group = mariosPuzzleParty_Batch;
    gSPDisplayList(gfx++, osVirtualToPhysical(mariosPuzzleParty_AnimTbl));
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    if ((u16)omPauseChk() + D_800D6A90_main == 0) {
        for (i = 0; i < mariosPuzzleParty_BatchCount; i++, group++) {
            entry = group->entries;
            anim = HuSprGet(group->group, 0)->unk_84;
            image = anim->unk00->unk00;
            h = anim->unk16;
            w = anim->unk14;
            gDPLoadTextureTile(gfx++, image, G_IM_FMT_RGBA, G_IM_SIZ_16b, w, h, 0, 0, w, h, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
            for (j = 0; j < group->count; j++, entry++) {
                if (entry->active & 1) {
                    ofsY = 0;
                    if (i < 28) {
                        ofsY = mariosPuzzleParty_BatchOffsetY[(s16)(i / 7)];
                    }
                    gSPScisTextureRectangle(gfx++, entry->x * 4.0f, (ofsY + entry->y - h * entry->scaleY) * 4.0f, (w * entry->scaleX + entry->x) * 4.0f, (ofsY + entry->y) * 4.0f, 0, 0, 0, 1024.0f / entry->scaleX, 1024.0f / entry->scaleY);
                }
            }
        }
    }
    gSPEndDisplayList(gfx++);
}

// Show a batched sprite.
s16 mariosPuzzleParty_BatchSpriteAdd(s16 grp, f32 x, f32 y) {
    MariosPuzzlePartyBatch *group = &mariosPuzzleParty_Batch[grp];
    MariosPuzzlePartyBatchSprite *entry = group->entries;
    s16 i;

    for (i = 0; i < group->count; i++, entry++) {
        if (entry->active == 0) {
            entry->active = 1;
            entry->x = x;
            entry->y = y;
            entry->scaleX = entry->scaleY = 1.0f;
            break;
        }
    }
    return i + (grp << 10);
}

// Move a batched sprite.
void mariosPuzzleParty_BatchSpritePosSet(s32 id, f32 x, f32 y) {
    MariosPuzzlePartyBatchSprite *entries = mariosPuzzleParty_Batch[(s16)id >> 10].entries;
    MariosPuzzlePartyBatchSprite *entry = &entries[id & 0x3FF];

    entry->x = x;
    entry->y = y;
}

// Scale a batched sprite.
void mariosPuzzleParty_BatchSpriteScaleSet(s32 id, f32 scaleX, f32 scaleY) {
    MariosPuzzlePartyBatchSprite *entries = mariosPuzzleParty_Batch[(s16)id >> 10].entries;
    MariosPuzzlePartyBatchSprite *entry = &entries[id & 0x3FF];

    entry->scaleX = scaleX;
    entry->scaleY = scaleY;
}

// Remove a batched sprite.
void mariosPuzzleParty_BatchSpriteRemove(s32 id) {
    MariosPuzzlePartyBatchSprite *entries = mariosPuzzleParty_Batch[(s16)id >> 10].entries;
    MariosPuzzlePartyBatchSprite *entry = &entries[id & 0x3FF];

    entry->active = 0;
}

// Delete the batched sprite drawer.
void mariosPuzzleParty_BatchKill(void) {
    Hu3DModelKill(mariosPuzzleParty_BatchModel);
    omDelObj(mariosPuzzleParty_BatchObj);
}

// Set the vertical offset of a well's sprites.
void mariosPuzzleParty_BatchOffsetSet(s32 arg0, s32 arg1) {
    mariosPuzzleParty_BatchOffsetY[arg0] = arg1;
}
