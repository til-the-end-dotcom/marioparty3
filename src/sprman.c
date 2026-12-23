// Sprite system. Sprites live in numbered groups; a loaded resource (images, palette, animations)
// is given to a group member to show it. Lower priority values are drawn on top.
// Start with HuSprGrpCreate, then HuSprResRead (load) and HuSprResSet (attach).
// HuSprDraw draws all sprites each frame; HuSprUpdateAll updates them.

#include "game/sprite.h"
#include "game/hmfman.h"
#include "game/camera.h"
#include "mallocblock.h"
#include "include_asm.h"
#include "macros.h"

#define offsetof(st, m) ((u32) & (((st *)0)->m))
#define HUSPR_READ16(p) (((p)[0] << 8) + (p)[1])
#define HUSPR_READ32(p) (((p)[0] << 24) + ((p)[1] << 16) + ((p)[2] << 8) + (p)[3])

typedef struct {
    u8 images[4];
    u8 animations[4];
    u8 pixels[4];
    u8 palette[4];
    u8 imageCount[2];
    u8 animationCount[2];
    u8 width[2];
    u8 height[2];
    u8 pixelBits[2];
    u8 paletteCount;
} HuSprFileHeader;

typedef struct {
    u8 pixels[4];
    u8 width[2];
    u8 height[2];
    u8 centerX[2];
    u8 centerY[2];
} HuSprFileImage;

typedef struct {
    u8 image[2];
    u8 duration[2];
    u8 unk04;
    u8 unk05;
    u8 unk06;
} HuSprFileFrame;

typedef struct {
    HuSprite *last;
    HuSprite *first;
} HuSprPrioBucket;

void *HuMemAlloc(s32 size);
void *HuMemMemoryReallocPerm(void *mem, u32 new_size);
HuSprite *HuSprDrawListBuild(void);

void HuSprMemberInit(HuSprGrp *group, u16 count);
void HuMtxIdent(Mtx *);
void HuSprMemberFree(HuSprite *sprite);
void HuSprPalAnmKill(s16 animNo);
s16 HuSprAnmRefresh(HuSprAnm *anm);
void HuSprAnmUpdate(HuSprAnm *anm);
void HuSprPalAnmUpdate(HuSprAnmDesc **anmPtr);
void HuSprDraw(Gfx **, s32, s32);
void HuSprDrawReplay(Gfx **, Mtx *, HuCamera *);
void HuSprResInit(void);
void HuSprPalAnmInit(void);
void HuSprPalAnmKillAll(void);

extern s32 HuSprSortF; // redraw?
extern Mtx HuSprProjMtx;
extern HuSprite *HuSprDrawList; // head of sorted draw list
extern s16 HuSprHookModelId;
extern s16 D_800D10F2_main;
extern HuSprAnmDesc *HuSprPalAnmTbl[0x100];
extern u16 HuSprPalAnimNum;
extern u16 HuSprResNum;
extern u16 D_800CB8A0_main;
extern HuSprite_Unk84_Struct *HuSprResTbl[];
extern void *HuSprWorkBuf[3];
extern u8 Hu3DBufNo;
extern s32 HuSprGfxBufSize;
extern void *HuSprVtxBufPtr;
extern s8 HmfPauseF;
extern HuSprGrp *HuSprGrpLast;
extern HuSprGrp *HuSprGrpFirst;
HuSprGrp *HuSprGrpData[HUSPR_GRP_MAX] BSS;
extern u16 HuSprGrpNum;
extern f32 HuSprPos3DDepth;
extern s16 Hu3DCamBufNo;
f32 HuSprPos3DSet(s16, s16, s16, f32, f32, f32);
f64 fmod(f64, f64);

// Sets up the sprite system: clears all groups and resource tables, builds the 2D projection and
// registers the two draw callbacks.
void HuSprInit(void) {
    s16 i;
    void **p;

    HuSprGrpNum = 0;
    for (i = 0; i < HUSPR_GRP_MAX; i++) {
        HuSprGrpData[i] = NULL;
    }
    HuSprGrpFirst = NULL;
    HuSprGrpLast = NULL;
    D_800CB8A0_main = 0;
    HuSprWorkBuf[0] =
        HuSprWorkBuf[1] =
            HuSprWorkBuf[2] =
                HuSprVtxBufPtr = NULL;
    HuSprGfxBufSize = NULL;
    guOrtho(&HuSprProjMtx, -160.0f, 160.0f, -120.0f, 120.0f, 0.0f, 8000.0f, 2.0f);
    HuSprHookModelId = Hu3DHookFuncCreate(0, HuSprDraw, 0);
    Hu3DModelCameraSet(HuSprHookModelId, 1);
    D_800D10F2_main = Hu3DHookFuncCreate(0, HuSprDrawReplay, 6);
    HuSprResInit();
    HuSprPalAnmInit();
    HuSprSortF = 1;
}

// Allocates a group with room for memberNum members (type is the hierarchy type) and puts it at the
// head of the group list.
HuSprGrp *HuSprGrpAlloc(s16 memberNum, u16 type) {
    HuSprGrp *group;

    // Allocation assumes 'members' is the last member of HuSprGrp.
    group = HuMemAlloc(offsetof(HuSprGrp, members) + memberNum * sizeof(*group->members));
    if (group == NULL) {
        return NULL;
    }
    group->type = type;
    group->memberNum = memberNum;
    if (HuSprGrpLast == NULL) {
        HuSprGrpLast = group;
    }
    group->next = HuSprGrpFirst;
    if (group->next != NULL) {
        group->next->prev = group;
    }
    group->prev = NULL;
    HuSprGrpFirst = group;
    HuSprGrpNum++;
    HuSprSortF = 1;
    return group;
}

// Frees one member sprite and the buffers it owns.
void HuSprMemberFree(HuSprite *sprite) {
    s16 i;

    for (i = 0; i < 3; i++) {
        if (sprite->unk_128[i] != NULL) {
            HuMemDelayedFree(sprite->unk_128[i]);
        }
        if (sprite->unk_134[i] != NULL) {
            HuMemDelayedFree(sprite->unk_134[i]);
        }
        if (sprite->palBuf[i] != NULL) {
            HuMemDelayedFree(sprite->palBuf[i]);
        }
    }
    HuMemDelayedFree(sprite);
}

// Frees a group and all of its members.
void HuSprGrpKill(s16 groupNo) {
    HuSprGrp *group = HuSprGrpData[groupNo];
    HuSprGrp *next = group->next;
    HuSprGrp *prev = group->prev;

    if (group->members[0] != NULL) {
        s16 i;
        HuSprite **mp = group->members;

        for (i = 0; i < group->memberNum; i++) {
            HuSprMemberFree(*mp++);
        }
    }
    if (next != NULL) {
        next->prev = prev;
    }
    if (prev != NULL) {
        prev->next = next;
    }
    if (HuSprGrpLast == group) {
        HuSprGrpLast = prev;
        if (prev != NULL) {
            prev->next = NULL;
        }
    }
    if (HuSprGrpFirst == group) {
        HuSprGrpFirst = next;
        if (next != NULL) {
            next->prev = NULL;
        }
    }
    HuMemFree(group);
    HuSprGrpData[groupNo] = NULL;
    HuSprGrpNum--;
    HuSprSortF = 1;
}

// Frees every sprite group.
void HuSprGrpKillAll(void) {
    s16 i;

    HuSprGrpNum = 0;
    for (i = 0; i < HUSPR_GRP_MAX; i++) {
        if (HuSprGrpData[i] != NULL) {
            HuSprGrpKill(i);
        }
    }
    HuSprGrpFirst = NULL;
    HuSprGrpLast = NULL;
    D_800CB8A0_main = 0;
    HuSprSortF = 1;
}

// Creates a group of memberNum sprites in the first free slot. type is the hierarchy type (see
// HuSprUpdateAll).
// Returns the group id, or -1.
s16 HuSprGrpCreate(u16 memberNum, u16 type) {
    HuSprGrp *group;
    HuSprite **members;
    HuSprite *sprite;
    s16 groupNo;
    s16 i;

    for (i = 0; i < HUSPR_GRP_MAX; i++) {
        if (HuSprGrpData[i] == NULL) {
            break;
        }
    }
    if (i == HUSPR_GRP_MAX) {
        return -1;
    }
    groupNo = i;
    group = HuSprGrpAlloc(memberNum, type);
    if (group == NULL) {
        return -1;
    }
    HuSprGrpData[groupNo] = group;
    group->memberNum = 0;
    group->dirtyF = 1;
    members = group->members;
    for (i = 0; i < memberNum; i++) {
        *(members++) = sprite = HuMemAlloc(0x210);
        if (sprite == NULL) {
            HuSprGrpKill(groupNo);
            return -1;
        }
        group->memberNum++;
    }
    HuSprMemberInit(group, memberNum);
    return groupNo;
}

// Removes `count` members starting at `member` and shrinks the group. An emptied group is killed.
s32 HuSprGrpMemberKill(s16 group, s16 member, u16 count) {
    HuSprGrp *groupPtr = HuSprGrpData[group];
    HuSprite **mp = &groupPtr->members[member];
    HuSprite *sprite;
    s16 i;

    for (i = 0; i < count; i++) {
        HuSprMemberFree(*mp++);
    }
    groupPtr->memberNum -= count;
    if (groupPtr->memberNum == 0) {
        groupPtr->members[0] = NULL;
        HuSprGrpKill(group);
        return 0;
    }
    HuMemMemoryReallocPerm(groupPtr, offsetof(HuSprGrp, members) + groupPtr->memberNum * sizeof(*groupPtr->members));
    mp = &groupPtr->members[member];
    for (i = 0; i < groupPtr->memberNum - member; i++) {
        *mp = mp[count];
        mp++;
    }
    for (i = 0; i < groupPtr->memberNum; i++) {
        sprite = groupPtr->members[i];
        sprite->memberNo = i;
        sprite->memberNum = groupPtr->memberNum;
    }
    return 0;
}

// Inserts `count` new sprites after `member` (-1 puts them at the front). The group keeps its id.
// The first new sprite gets member 0 as its parent.
s32 HuSprGrpMemberAdd(s16 group, s16 member, u16 count) {
    HuSprGrp *oldGroup = HuSprGrpData[group];
    HuSprGrp *newGroup;
    HuSprite **mp;
    HuSprite *sprite;
    s16 newSlot;
    s16 i;

    for (i = 0; i < HUSPR_GRP_MAX; i++) {
        if (HuSprGrpData[i] == NULL) {
            break;
        }
    }
    if (i == HUSPR_GRP_MAX) {
        return -1;
    }
    newSlot = i;
    newGroup = HuSprGrpAlloc(count + oldGroup->memberNum, oldGroup->type);
    if (newGroup == NULL) {
        return -1;
    }
    HuSprGrpData[newSlot] = newGroup;
    newGroup->memberNum = 0;
    newGroup->dirtyF = 1;
    mp = newGroup->members;
    for (i = 0; i < count; i++) {
        *(mp++) = sprite = HuMemAlloc(0x210);
        if (sprite == NULL) {
            HuSprGrpKill(newSlot);
            return -1;
        }
        newGroup->memberNum++;
    }
    HuSprMemberInit(newGroup, count);
    newGroup->members[0]->parent = 0;
    if (member >= 0) {
        mp = newGroup->members + count - 1;
        for (i = 0; i < count; i++) {
            mp[member + 1] = *mp;
            mp--;
        }
        mp = newGroup->members;
        for (i = 0; i < member + 1; i++) {
            *(mp++) = oldGroup->members[i];
        }
    }
    mp = &newGroup->members[member] + count + 1;
    for (i = 0; i < oldGroup->memberNum - (member + 1); i++) {
        *(mp++) = (oldGroup->members + member)[i + 1];
    }
    newGroup->memberNum = count + oldGroup->memberNum;
    for (i = 0; i < newGroup->memberNum; i++) {
        HuSprite *member_sprite = newGroup->members[i];

        member_sprite->memberNo = i;
        member_sprite->memberNum = newGroup->memberNum;
    }
    oldGroup->members[0] = NULL;
    HuSprGrpKill(group);
    HuSprGrpData[group] = newGroup;
    HuSprGrpData[newSlot] = NULL;
    return 0;
}

// Resets animation playback state: no image resource, normal speed.
void HuSprAnmReset(HuSprAnm *anm) {
    anm->res = NULL;
    anm->flags = 0;
    anm->mode = 0;
    anm->animNo = 0;
    anm->frame = 0;
    anm->time = 0.0f;
    anm->speed = 1.0f;
    anm->imageNo = 0;
    anm->flip = 0;
    anm->ofsY = 0;
    anm->ofsX = 0;
}

// Copies a sprite's saved animation fields into its HuSprAnm before the animation code runs.
void HuSprAnmLoad(HuSprite *sprite) {
    sprite->anm.res = sprite->res;
    sprite->anm.flags = sprite->animFlags;
    sprite->anm.mode = sprite->animMode;
    sprite->anm.frame = sprite->animFrame;
    sprite->anm.animNo = sprite->animNo;
    sprite->anm.time = sprite->animTime;
    sprite->anm.speed = sprite->animSpeed;
    sprite->anm.flip = sprite->frameFlip;
    sprite->anm.imageNo = sprite->imageNo;
    sprite->anm.ofsY = 0;
    sprite->anm.ofsX = 0;
}

// Gives `count` new members their default values.
void HuSprMemberInit(HuSprGrp *group, u16 count) {
    HuSprite *sprite;
    s16 i;
    s16 j;

    for (i = 0; i < count; i++) {
        sprite = group->members[i];
        sprite->x = 0;
        sprite->y = 0;
        sprite->scaleX = sprite->scaleY = 1.0f;
        sprite->prio = 0x8000;
        sprite->rot = 0;
        sprite->drawAttr = 0;
        sprite->color[0] = sprite->color[1] = sprite->color[2] = 0;
        sprite->alpha = 0x100;
        if (i != 0) {
            sprite->parent = 0;
        } else {
            sprite->parent = -1;
        }
        sprite->texScaleX.f = sprite->texScaleY.f = 1.0f;
        sprite->maskS = sprite->maskT = 0;
        sprite->rectX0 = sprite->rectY0 = sprite->rectX1 = sprite->rectY1 = 0;
        sprite->depth = 0;
        sprite->firstChild = sprite->nextSibling = -1;
        sprite->posX = 0.0f;
        sprite->posY = 0.0f;
        sprite->baseScaleX = sprite->baseScaleY = 1.0f;
        sprite->baseRot = 0.0f;
        sprite->attr = 0;
        sprite->depthScaleX = sprite->depthScaleY = 1.0f;
        HuSprAnmReset(&sprite->anm);
        sprite->res = sprite->anm.res;
        sprite->animFlags = sprite->anm.flags;
        sprite->animMode = (u16)sprite->anm.mode;
        sprite->animNo = (u16)sprite->anm.animNo;
        sprite->animTime = sprite->anm.time;
        sprite->animSpeed = sprite->anm.speed;
        sprite->imageNo = (u16)sprite->anm.imageNo;
        sprite->frameFlip = sprite->anm.flip;
        sprite->frameOfsX = sprite->anm.ofsX;
        sprite->frameOfsY = sprite->anm.ofsY;
        sprite->palAnm = NULL;
        sprite->palSpeed.f = 1.0f;
        for (j = 0; j < 0x10; j++) {
            sprite->palCel[j] = 0xFFFF;
            sprite->palTime[j] = 0;
        }
        sprite->palBufNo = 0;
        sprite->palCur = 0;
        sprite->palBuf[0] = sprite->palBuf[1] = sprite->palBuf[2] = NULL;
        sprite->memberNo = i;
        sprite->memberNum = count;
        sprite->drawNext = sprite->drawPrev = NULL;
        sprite->unk_128[0] = sprite->unk_128[1] = sprite->unk_128[2] = NULL;
        sprite->unk_134[0] = sprite->unk_134[1] = sprite->unk_134[2] = NULL;
        HuMtxIdent(&sprite->unk_140[0]);
        HuMtxIdent(&sprite->unk_140[1]);
        HuMtxIdent(&sprite->unk_140[2]);
        sprite->unk_120 = 0;
        sprite->unk_124 = NULL;
        sprite->scissorX0 = sprite->scissorY0 = 0;
        sprite->scissorX1 = 0x140;
        sprite->scissorY1 = 0xF0;
    }
}

// Links all visible sprites into one list, highest priority first, so they are drawn back to front.
// The old list is returned unchanged if nothing affecting the order has changed.
HuSprite *HuSprDrawListBuild(void) {
    HuSprPrioBucket buckets[0x100];
    HuSprGrp *group;
    HuSprite *sprite;
    HuSprite *last;
    s32 i;
    s32 j;
    s32 bucket;
    s32 minBucket = -1;
    s32 maxBucket = 0;
    HuSprite *next = NULL;

    if (HuSprSortF == 0) {
        return HuSprDrawList;
    }
    HuSprSortF = 0;
    D_800CB8A0_main = 0;
    group = HuSprGrpLast;
    bzero(buckets, sizeof(buckets));
    while (group != NULL) {
        for (i = 0; i < group->memberNum; i++) {
            sprite = group->members[i];
            sprite->drawPrev = NULL;
            sprite->drawNext = NULL;
        }
        group = group->prev;
    }
    for (group = HuSprGrpLast; group != NULL; group = group->prev) {
        for (i = 0; i < group->memberNum; i++) {
            sprite = group->members[i];
            if (sprite->drawAttr & 0x8000) {
                continue;
            }
            bucket = sprite->prio >> 8;
            if (minBucket < 0) {
                maxBucket = bucket;
                minBucket = maxBucket;
                buckets[maxBucket].first = sprite;
                buckets[maxBucket].last = sprite;
            } else {
                if (maxBucket < bucket) {
                    next = buckets[maxBucket].first;
                } else {
                    for (j = bucket; j < maxBucket + 1; j++) {
                        next = buckets[j].first;
                        if (next != NULL && sprite->prio <= next->prio) {
                            last = buckets[j].last;
                            if (last != NULL && sprite->prio <= last->prio) {
                                next = last;
                            }
                            break;
                        }
                    }
                    if (j == maxBucket + 1) {
                        next = buckets[maxBucket].first;
                    }
                }
                while (next != NULL) {
                    if (sprite->prio > next->prio) {
                        break;
                    }
                    next = next->drawNext;
                }
                if (next != NULL) {
                    sprite->drawNext = next;
                    sprite->drawPrev = next->drawPrev;
                    if (next->drawPrev != NULL) {
                        next->drawPrev->drawNext = sprite;
                    }
                    next->drawPrev = sprite;
                } else {
                    sprite->drawNext = NULL;
                    sprite->drawPrev = buckets[minBucket].last;
                    buckets[minBucket].last->drawNext = sprite;
                }
                if (buckets[bucket].last == NULL || sprite->prio <= buckets[bucket].last->prio) {
                    buckets[bucket].last = sprite;
                }
                if (buckets[bucket].first == NULL || sprite->prio > buckets[bucket].first->prio) {
                    buckets[bucket].first = sprite;
                }
                if (bucket < minBucket) {
                    minBucket = bucket;
                }
                if (maxBucket < bucket) {
                    maxBucket = bucket;
                }
            }
            D_800CB8A0_main++;
        }
    }
    HuSprDrawList = buckets[maxBucket].first;
    return buckets[maxBucket].first;
}

// Turns each member's parent index into first-child and next-sibling links. Returns the index of
// the root.
s16 HuSprGrpTreeBuild(HuSprGrp *group) {
    HuSprite *sprite;
    s16 root = 0;
    s16 i;
    s16 j;

    for (j = 0; j < group->memberNum; j++) {
        sprite = group->members[j];
        sprite->firstChild = -1;
        sprite->nextSibling = -1;
    }
    for (i = 0; i < group->memberNum; i++) {
        sprite = group->members[i];

        if (sprite->parent >= 0) {
            HuSprite *parent = group->members[sprite->parent];

            if (parent->firstChild < 0) {
                parent->firstChild = i;
            } else {
                for (j = 0; j < i; j++) {
                    HuSprite *other = group->members[j];

                    if (j != i && sprite->parent == other->parent && other->nextSibling < 0) {
                        other->nextSibling = i;
                        break;
                    }
                }
            }
        } else {
            root = i;
        }
    }
    return root;
}

// Multiplies two 3x2 2D matrices: out = a * b.
void HuSprMtxMul(f32 a[][2], f32 b[][2], f32 out[][2]) {
    s16 i;

    for (i = 0; i < 3; i++) {
        out[i][0] = a[i][0] * b[0][0] + a[i][1] * b[1][0];
        out[i][1] = a[i][0] * b[0][1] + a[i][1] * b[1][1];
    }
    out[2][0] += b[2][0];
    out[2][1] += b[2][1];
}

#define SPRITE_STACK_MAX 256

// Updates every sprite before drawing. A dirty group also recomputes screen positions according to
// its type:
// 0 no parents, 1 rotation follows the parent, 2 position follows the parent (scaled offset), 3
//   both,
// 4 full 2D matrix (parent rotation moves the child), 5 same as 4 and rotation is added too.
void HuSprUpdateAll(void) {
    f32 mtx[SPRITE_STACK_MAX][3][2];
    f32 a[3][2];
    f32 b[3][2];
    u16 stack[SPRITE_STACK_MAX];
    HuSprGrp *grp;
    HuSprite *sprite;
    HuSprite *parent;
    u16 depth;
    s32 cur;
    s32 i;
    f32 angle;

    depth = 0;
    for (grp = HuSprGrpLast; grp != NULL; grp = grp->prev) {
        if (grp->dirtyF != 0) {
            grp->dirtyF = 0;
            switch ((u16)grp->type) {
                case 0:
                    for (cur = 0; cur < grp->memberNum; cur++) {
                        sprite = grp->members[cur];
                        HuSprMemberUpdate(sprite);
                        sprite->x = sprite->frameOfsX + sprite->posX;
                        sprite->y = sprite->frameOfsY + sprite->posY;
                        sprite->rot = sprite->baseRot;
                        HuSprDrawPrepare(sprite);
                    }
                    break;
                case 1:
                    cur = HuSprGrpTreeBuild(grp);
                    for (i = 0; i < grp->memberNum; i++) {
                        sprite = grp->members[cur];
                        HuSprMemberUpdate(sprite);
                        if (sprite->parent < 0) {
                            sprite->x = sprite->frameOfsX + sprite->posX;
                            sprite->y = sprite->frameOfsY + sprite->posY;
                            sprite->rot = sprite->baseRot;
                        } else {
                            parent = grp->members[sprite->parent];
                            sprite->x = sprite->frameOfsX + sprite->posX;
                            sprite->y = sprite->frameOfsY + sprite->posY;
                            sprite->rot = parent->rot + sprite->baseRot;
                        }
                        HuSprDrawPrepare(sprite);
                        if (sprite->firstChild >= 0) {
                            stack[depth++] = cur;
                            cur = sprite->firstChild;
                            depth %= SPRITE_STACK_MAX;
                        } else {
                            while (sprite->nextSibling < 0 && depth != 0) {
                                cur = stack[--depth];
                                depth %= SPRITE_STACK_MAX;
                                sprite = grp->members[cur];
                            }
                            cur = sprite->nextSibling;
                        }
                    }
                    break;
                case 2:
                    cur = HuSprGrpTreeBuild(grp);
                    for (i = 0; i < grp->memberNum; i++) {
                        sprite = grp->members[cur];
                        HuSprMemberUpdate(sprite);
                        if (sprite->parent < 0) {
                            sprite->x = sprite->frameOfsX + sprite->posX;
                            sprite->y = sprite->frameOfsY + sprite->posY;
                        } else {
                            parent = grp->members[sprite->parent];
                            sprite->x = (sprite->frameOfsX + sprite->posX) * sprite->scaleX + parent->x;
                            sprite->y = (sprite->frameOfsY + sprite->posY) * sprite->scaleY + parent->y;
                        }
                        sprite->rot = sprite->baseRot;
                        HuSprDrawPrepare(sprite);
                        if (sprite->firstChild >= 0) {
                            stack[depth++] = cur;
                            cur = sprite->firstChild;
                            depth %= SPRITE_STACK_MAX;
                        } else {
                            while (sprite->nextSibling < 0 && depth != 0) {
                                cur = stack[--depth];
                                depth %= SPRITE_STACK_MAX;
                                sprite = grp->members[cur];
                            }
                            cur = sprite->nextSibling;
                        }
                    }
                    break;
                case 3:
                    cur = HuSprGrpTreeBuild(grp);
                    for (i = 0; i < grp->memberNum; i++) {
                        sprite = grp->members[cur];
                        HuSprMemberUpdate(sprite);
                        if (sprite->parent < 0) {
                            sprite->x = sprite->frameOfsX + sprite->posX;
                            sprite->y = sprite->frameOfsY + sprite->posY;
                            sprite->rot = sprite->baseRot;
                        } else {
                            parent = grp->members[sprite->parent];
                            sprite->x = (sprite->frameOfsX + sprite->posX) * sprite->scaleX + parent->x;
                            sprite->y = (sprite->frameOfsY + sprite->posY) * sprite->scaleY + parent->y;
                            sprite->rot = parent->rot + sprite->baseRot;
                        }
                        HuSprDrawPrepare(sprite);
                        if (sprite->firstChild >= 0) {
                            stack[depth++] = cur;
                            cur = sprite->firstChild;
                            depth %= SPRITE_STACK_MAX;
                        } else {
                            while (sprite->nextSibling < 0 && depth != 0) {
                                cur = stack[--depth];
                                depth %= SPRITE_STACK_MAX;
                                sprite = grp->members[cur];
                            }
                            cur = sprite->nextSibling;
                        }
                    }
                    break;
                case 4:
                    cur = HuSprGrpTreeBuild(grp);
                    for (i = 0; i < grp->memberNum; i++) {
                        sprite = grp->members[cur];
                        HuSprMemberUpdate(sprite);
                        if (sprite->parent < 0) {
                            a[0][0] = a[1][1] = 1.0f;
                            a[0][1] = a[1][0] = 0.0f;
                            a[2][0] = sprite->frameOfsX + sprite->posX;
                            a[2][1] = sprite->frameOfsY + sprite->posY;
                            sprite->x = sprite->posX;
                            sprite->y = sprite->posY;
                        } else {
                            b[0][0] = b[1][1] = 1.0f;
                            b[0][1] = b[1][0] = 0.0f;
                            b[2][0] = (sprite->frameOfsX + sprite->posX) * sprite->scaleX;
                            b[2][1] = (sprite->frameOfsY + sprite->posY) * sprite->scaleY;
                            HuSprMtxMul(b, mtx[sprite->parent], a);
                            sprite->x = (s16)a[2][0];
                            sprite->y = (s16)a[2][1];
                        }
                        sprite->rot = sprite->baseRot;
                        angle = -sprite->baseRot * (3.141592654 / 180.0);
                        b[0][0] = b[1][1] = cosf(angle);
                        b[0][1] = sinf(angle);
                        b[1][0] = -b[0][1];
                        b[2][0] = b[2][1] = 0.0f;
                        HuSprMtxMul(b, a, mtx[sprite->memberNo]);
                        HuSprDrawPrepare(sprite);
                        if (sprite->firstChild >= 0) {
                            stack[depth++] = cur;
                            cur = sprite->firstChild;
                            depth %= SPRITE_STACK_MAX;
                        } else {
                            while (sprite->nextSibling < 0 && depth != 0) {
                                cur = stack[--depth];
                                depth %= SPRITE_STACK_MAX;
                                sprite = grp->members[cur];
                            }
                            cur = sprite->nextSibling;
                        }
                    }
                    break;
                case 5:
                    cur = HuSprGrpTreeBuild(grp);
                    for (i = 0; i < grp->memberNum; i++) {
                        sprite = grp->members[cur];
                        HuSprMemberUpdate(sprite);
                        if (sprite->parent < 0) {
                            a[0][0] = a[1][1] = 1.0f;
                            a[0][1] = a[1][0] = 0.0f;
                            a[2][0] = sprite->frameOfsX + sprite->posX;
                            a[2][1] = sprite->frameOfsY + sprite->posY;
                            sprite->x = sprite->posX;
                            sprite->y = sprite->posY;
                            sprite->rot = sprite->baseRot;
                        } else {
                            parent = grp->members[sprite->parent];
                            b[0][0] = b[1][1] = 1.0f;
                            b[0][1] = b[1][0] = 0.0f;
                            b[2][0] = (sprite->frameOfsX + sprite->posX) * sprite->scaleX;
                            b[2][1] = (sprite->frameOfsY + sprite->posY) * sprite->scaleY;
                            HuSprMtxMul(b, mtx[sprite->parent], a);
                            sprite->x = (s16)a[2][0];
                            sprite->y = (s16)a[2][1];
                            sprite->rot = parent->rot + sprite->baseRot;
                        }
                        angle = -sprite->baseRot * (3.141592654 / 180.0);
                        b[0][0] = b[1][1] = cosf(angle);
                        b[0][1] = sinf(angle);
                        b[1][0] = -b[0][1];
                        b[2][0] = b[2][1] = 0.0f;
                        HuSprMtxMul(b, a, mtx[sprite->memberNo]);
                        HuSprDrawPrepare(sprite);
                        if (sprite->firstChild >= 0) {
                            stack[depth++] = cur;
                            cur = sprite->firstChild;
                            depth %= SPRITE_STACK_MAX;
                        } else {
                            while (sprite->nextSibling < 0 && depth != 0) {
                                cur = stack[--depth];
                                depth %= SPRITE_STACK_MAX;
                                sprite = grp->members[cur];
                            }
                            cur = sprite->nextSibling;
                        }
                    }
                    break;
            }
        } else {
            switch ((u16)grp->type) {
                case 0:
                    for (cur = 0; cur < grp->memberNum; cur++) {
                        sprite = grp->members[cur];
                        HuSprMemberUpdate(sprite);
                        HuSprDrawPrepare(sprite);
                    }
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    cur = HuSprGrpTreeBuild(grp);
                    for (i = 0; i < grp->memberNum; i++) {
                        sprite = grp->members[cur];
                        HuSprMemberUpdate(sprite);
                        HuSprDrawPrepare(sprite);
                        if (sprite->firstChild >= 0) {
                            stack[depth++] = cur;
                            cur = sprite->firstChild;
                            depth %= SPRITE_STACK_MAX;
                        } else {
                            while (sprite->nextSibling < 0 && depth != 0) {
                                cur = stack[--depth];
                                depth %= SPRITE_STACK_MAX;
                                sprite = grp->members[cur];
                            }
                            cur = sprite->nextSibling;
                        }
                    }
                    break;
            }
        }
    }
}

// Replaces this frame buffer's sprite work memory with a block of the size counted during the
// update.
void HuSprWorkAlloc(void) {
    if (HuSprWorkBuf[Hu3DBufNo] != NULL) {
        HuMemFree(HuSprWorkBuf[Hu3DBufNo]);
    }
    if (HuSprGfxBufSize != NULL) {
        HuSprWorkBuf[Hu3DBufNo] = HuMemAlloc(HuSprGfxBufSize);
    } else {
        HuSprWorkBuf[Hu3DBufNo] = NULL;
    }
    HuSprVtxBufPtr = HuSprWorkBuf[Hu3DBufNo];
}

extern Gfx *HuSprDispListStart;
extern Vp HuSprViewport;
extern void *HuSprDispListBuf;
void HuSprUpdateAll(void);
void HuSprDisp(Gfx **, HuSprite *, s32);
void HuMemFree(void *);
s16 HuProfGfxSampleStart(u8, u8, u8);
void HuProfGfxSampleEnd(s16 sampleIdx);

// Draw callback for all sprites. Sprites without attribute 0x4000 are also chained into a display
// list that HuSprDrawReplay draws again in a later pass.
void HuSprDraw(Gfx **gfx, s32 mtx, s32 cam) {
    HuSprite *sprite;
    s8 inList;
    Gfx *listStart;
    Gfx *listEnd;
    s16 oldDir;

    inList = 0;
    listStart = NULL;
    listEnd = NULL;
    HuSprGfxBufSize = NULL;
    oldDir = HuProfGfxSampleStart(0, 200, 0);
    HuSprUpdateAll();
    HuProfGfxSampleEnd(oldDir);
    sprite = HuSprDrawListBuild();
    HuSprWorkAlloc();
    HuSprDispListBuf = HuMemAlloc(0x4000);
    oldDir = HuProfGfxSampleStart(0, 0, 200);
    gSPViewport((*gfx)++, &HuSprViewport);
    gSPPerspNormalize((*gfx)++, 0x8000);
    gSPMatrix((*gfx)++, osVirtualToPhysical(&HuSprProjMtx), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    gDPPipeSync((*gfx)++);
    gDPSetTexturePersp((*gfx)++, G_TP_NONE);
    gSPTexture((*gfx)++, 0xFFFF, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gSPClearGeometryMode((*gfx)++, G_CULL_BOTH);
    gSPSetGeometryMode((*gfx)++, G_ZBUFFER | G_TEXTURE_GEN_LINEAR);
    gDPSetBlendColor((*gfx)++, 0, 0, 0, 1);
    gDPSetAlphaCompare((*gfx)++, G_AC_THRESHOLD);
    HuSprDispListStart = NULL;
    for (; sprite != NULL; sprite = sprite->drawNext) {
        if (sprite->drawAttr & 0x4000) {
            if (inList) {
                if (listStart != NULL) {
                    gSPBranchList(listStart, *gfx + 1);
                }
                listEnd = (*gfx)++;
            }
            inList = 0;
        } else {
            if (!inList) {
                if (listEnd != NULL) {
                    gSPBranchList(listEnd, *gfx + 1);
                }
                listStart = (*gfx)++;
                if (HuSprDispListStart == NULL) {
                    HuSprDispListStart = *gfx;
                }
            }
            inList = 1;
        }
        HuSprDisp(gfx, sprite, cam);
    }
    if (inList) {
        gSPEndDisplayList((*gfx)++);
        if (listStart != NULL) {
            gSPBranchList(listStart, *gfx);
        }
    } else if (HuSprDispListStart != NULL) {
        gSPEndDisplayList(listEnd);
    }
    gDPSetTextureLUT((*gfx)++, G_TT_NONE);
    HuMemFree(HuSprDispListBuf);
    gSPMatrix((*gfx)++, (Mtx *)mtx, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix((*gfx)++, (Mtx *)mtx + 1, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, ((HuCamera *)cam)->screenLeft, ((HuCamera *)cam)->screenTop,
                  ((HuCamera *)cam)->screenRight, ((HuCamera *)cam)->screenBottom);
    HuProfGfxSampleEnd(oldDir);
}

extern Gfx *HuSprDispListStart;
extern Vp HuSprViewport;

// Second draw callback: replays the display list saved by HuSprDraw.
void HuSprDrawReplay(Gfx **gfx, Mtx *mtx, HuCamera *cam) {
    if (HuSprDispListStart != NULL) {
        gSPViewport((*gfx)++, &HuSprViewport);
        gSPPerspNormalize((*gfx)++, 0x8000);
        gSPMatrix((*gfx)++, osVirtualToPhysical(&HuSprProjMtx), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
        gDPPipeSync((*gfx)++);
        gDPSetTexturePersp((*gfx)++, G_TP_NONE);
        gSPTexture((*gfx)++, 0xFFFF, 0x8000, 0, G_TX_RENDERTILE, G_ON);
        gSPClearGeometryMode((*gfx)++, G_CULL_BOTH);
        gSPSetGeometryMode((*gfx)++, G_ZBUFFER | G_TEXTURE_GEN_LINEAR);
        gDPSetBlendColor((*gfx)++, 0, 0, 0, 1);
        gDPSetAlphaCompare((*gfx)++, G_AC_THRESHOLD);
        gSPDisplayList((*gfx)++, HuSprDispListStart);
        gDPSetTextureLUT((*gfx)++, G_TT_NONE);
        gSPMatrix((*gfx)++, mtx, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix((*gfx)++, mtx + 1, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, cam->screenLeft, cam->screenTop, cam->screenRight, cam->screenBottom);
    }
}

// Sets a sprite's position. The group is only marked dirty if it changed.
void HuSprPosSet(s16 group, s16 member, s16 x, s16 y) {
    HuSprGrp *group_ptr = HuSprGrpData[group];
    HuSprite *sprite_ptr = group_ptr->members[member];

    if ((sprite_ptr->posX != x) || (sprite_ptr->posY != y)) {
        group_ptr->dirtyF = 1;
        sprite_ptr->posX = x;
        sprite_ptr->posY = y;
    }
}

// Sets the sprite's depth value (the one HuSprPos3DSet computes).
void HuSprDepthSet(s16 group, s16 member, s16 depth) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->depth = depth;
}

void HuMtxL2F(Mtx *, Mtx *);

// Transforms the vector (x, y, z, w) by a fixed-point matrix.
void HuSprVecXform(Mtx *m, f32 x, f32 y, f32 z, f32 w, f32 *ox, f32 *oy, f32 *oz, f32 *ow) {
    f32 fmtx[4][4];

    HuMtxL2F((Mtx *)fmtx, m);
    *ox = x * fmtx[0][0] + y * fmtx[1][0] + z * fmtx[2][0] + fmtx[3][0];
    *oy = x * fmtx[0][1] + y * fmtx[1][1] + z * fmtx[2][1] + fmtx[3][1];
    *oz = x * fmtx[0][2] + y * fmtx[1][2] + z * fmtx[2][2] + fmtx[3][2];
    *ow = x * fmtx[0][3] + y * fmtx[1][3] + z * fmtx[2][3] + fmtx[3][3];
}

// Places a sprite on screen over a 3D point seen by camera `cam`, and sets its depth.
// Returns half the height of the view at that distance.
f32 HuSprPos3DSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z) {
    HuSprGrp *grp = HuSprGrpData[group];
    HuSprite *sprite = grp->members[member];
    HuCamera *c = &gCameraList[cam];
    Mtx persp;
    Mtx lookat;
    u16 perspNorm;
    f32 x1, y1, z1, w1;
    f32 x2, y2, z2, w2;
    s32 depth;
    f32 s;

    guPerspective(&persp, &perspNorm, c->fov[0], 4.0f / 3.0f, c->fov[1], c->fov[2], 1.0f);
    guLookAt(&lookat, c->pos.x, c->pos.y, c->pos.z, c->at.x, c->at.y, c->at.z, c->up.x, c->up.y, c->up.z);
    HuSprVecXform(&lookat, x, y, z, 1.0f, &x1, &y1, &z1, &w1);
    HuSprVecXform(&persp, x1, y1, z1, w1, &x2, &y2, &z2, &w2);
    if (w2 != 0.0f) {
        depth = (c->viewports[Hu3DCamBufNo].vp.vscale[2] << 5) * z2 / w2 + (c->viewports[Hu3DCamBufNo].vp.vtrans[2] << 5);
    } else {
        depth = c->viewports[Hu3DCamBufNo].vp.vtrans[2] << 5;
    }
    if (depth < 0) {
        depth = 0;
    } else if (depth > 0x7FC0) {
        depth = 0x7FC0;
    }
    s = sindf(gCameraList[cam].fov[0] * 0.5) * z1 / cosdf(gCameraList[cam].fov[0] * 0.5);
    HuSprPos3DDepth = (f32)__builtin_fabs(s);
    if (HuSprPos3DDepth != 0.0) {
        sprite->posX = c->viewports[Hu3DCamBufNo].vp.vscale[0] / 4.0 * x1 / HuSprPos3DDepth / 1.33333337306976318 + c->viewports[Hu3DCamBufNo].vp.vtrans[0] / 4.0;
        sprite->posY = c->viewports[Hu3DCamBufNo].vp.vscale[1] / 4.0 * -y1 / HuSprPos3DDepth + c->viewports[Hu3DCamBufNo].vp.vtrans[1] / 4.0;
    }
    sprite->depth = depth;
    grp->dirtyF = 1;
    return HuSprPos3DDepth;
}

// Same as HuSprPos3DSet, and also scales the sprite with distance.
void HuSprPosScale3DSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];
    HuCamera *camera = &gCameraList[cam];

    HuSprPos3DSet(group, member, cam, x, y, z);
    if (HuSprPos3DDepth != 0.0) {
        sprite->depthScaleX = camera->viewports[Hu3DCamBufNo].vp.vscale[0] / 4.0 / HuSprPos3DDepth / 1.33333337306976318;
        sprite->depthScaleY = camera->viewports[Hu3DCamBufNo].vp.vscale[1] / 4.0 / HuSprPos3DDepth;
    }
}

// Sets which image of the resource the sprite shows.
void HuSprImageSet(s16 group, s16 member, s32 imageNo) {
    HuSprGrpData[group]->members[member]->imageNo = imageNo;
}

// Gives a sprite a loaded resource (slot resNo) and restarts it on animation animNo.
void HuSprResSet(s16 group, s16 member, s16 resNo, u16 animNo) {
    HuSprite *sprite_ptr = HuSprGrpData[group]->members[member];

    sprite_ptr->res = HuSprResTbl[resNo];
    if (HuSprResTbl[resNo]->anims != 0) {
        sprite_ptr->animMode = 1;
    }
    sprite_ptr->animNo = animNo;
    sprite_ptr->animTime = 0.0f;
    sprite_ptr->animSpeed = 1.0f;
    sprite_ptr->animFrame = 0;
    sprite_ptr->animFlags = 0;
    sprite_ptr->imageNo = 0;
    HuSprAnmLoad(sprite_ptr);
}

// Sets the animation speed (time added per update).
void HuSprAnmSpeedSet(s16 group, s16 member, f32 speed) {
    HuSprite *sprite_ptr = HuSprGrpData[group]->members[member];

    sprite_ptr->animSpeed = speed;
    HuSprAnmLoad(sprite_ptr);
}

// Sets the playback mode: 0 stopped, 1 frame list, 2 cycle images, 3 ping-pong images.
void HuSprAnmModeSet(s16 group, s16 member, s32 mode) {
    HuSprite *sprite_ptr = HuSprGrpData[group]->members[member];

    sprite_ptr->animFlags &= 0x7F;
    sprite_ptr->animMode = mode;
    HuSprAnmLoad(sprite_ptr);
}

// Selects animation animNo and starts it at the given frame.
void HuSprAnmSet(s16 group, s16 member, u16 animNo, s32 frame) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->animFlags &= 0x7F;
    sprite->animNo = animNo;
    sprite->animFrame = frame;
    sprite->animTime = 0;
    HuSprAnmLoad(sprite);
}

// Returns the loaded sprite resource in slot resNo.
HuSprite_Unk84_Struct *HuSprResGet(s16 resNo) {
    return HuSprResTbl[resNo];
}

// Returns the animation flags: 1 updated, 2 finished, 4 frame changed, 8 looped or bounced.
// Ping-pong playback sets 8, not 4, on every frame change.
u8 HuSprAnmFlagsGet(s16 group, s16 member) {
    return HuSprGrpData[group]->members[member]->animFlags;
}

// Sets a sprite's scale.
void HuSprScaleSet(s16 group, s16 member, f32 x, f32 y) {
    HuSprGrp *group_ptr = HuSprGrpData[group];
    HuSprite *sprite_ptr = group_ptr->members[member];

    if (sprite_ptr->baseScaleX != x || sprite_ptr->baseScaleY != y || sprite_ptr->depthScaleX != 1.0f || sprite_ptr->depthScaleY != 1.0f) {
        group_ptr->dirtyF = 1;
        sprite_ptr->baseScaleX = x;
        sprite_ptr->baseScaleY = y;
        sprite_ptr->depthScaleY = 1.0f;
        sprite_ptr->depthScaleX = 1.0f;
    }
}

// Sets the draw priority. Higher values are drawn first, so lower values end up on top.
void HuSprPriSet(s16 group, s16 member, u16 prio) {
    HuSprite *sprite_ptr = HuSprGrpData[group]->members[member];

    if (sprite_ptr->prio != prio) {
        sprite_ptr->prio = prio;
        HuSprSortF = 1;
    }
}

// Sets the sprite's rotation in degrees.
void HuSprZRotSet(s16 group, s16 member, f32 angle) {
    HuSprGrp *group_ptr = HuSprGrpData[group];
    HuSprite *sprite_ptr = group_ptr->members[member];

    if (sprite_ptr->baseRot != angle) {
        group_ptr->dirtyF = 1;
        sprite_ptr->baseRot = angle;
    }
}

// Clears attribute bits. 0x8000 hides the sprite.
void HuSprAttrReset(s16 group, s16 member, s32 attr) {
    HuSprite *sprite_ptr = HuSprGrpData[group]->members[member];

    if ((sprite_ptr->attr & 0x8000) && (attr & 0x8000)) {
        HuSprSortF = 1;
    }
    if ((sprite_ptr->attr & 0x4000) && (attr & 0x4000)) {
        HuSprSortF = 1;
    }
    sprite_ptr->attr &= ~attr;
    sprite_ptr->drawAttr = sprite_ptr->attr;
}

// Sets attribute bits. 0x8000 hides the sprite.
void HuSprAttrSet(s16 group, s16 member, s32 attr) {
    HuSprite *sprite_ptr = HuSprGrpData[group]->members[member];

    if (!(sprite_ptr->attr & 0x8000) && (attr & 0x8000)) {
        HuSprSortF = 1;
    }
    if (!(sprite_ptr->attr & 0x4000) && (attr & 0x4000)) {
        HuSprSortF = 1;
    }
    sprite_ptr->attr |= attr;
    sprite_ptr->drawAttr = sprite_ptr->attr;
}

// Sets the sprite's primitive color.
void HuSprColorSet(s16 group, s16 member, u8 r, u8 g, u8 b) {
    HuSprite *sprite_ptr = HuSprGrpData[group]->members[member];

    sprite_ptr->color[0] = r;
    sprite_ptr->color[1] = g;
    sprite_ptr->color[2] = b;
}

// Sets the sprite's opacity. 0x100, the default, selects the opaque drawing path.
void HuSprAlphaSet(s16 group, s16 member, u16 alpha) {
    HuSprite *sprite_ptr = HuSprGrpData[group]->members[member];

    sprite_ptr->alpha = alpha;
}

// Sets color and transparency together.
void HuSprColorAlphaSet(s16 group, s16 member, u8 r, u8 g, u8 b, u16 alpha) {
    HuSprite *sprite_ptr = HuSprGrpData[group]->members[member];

    sprite_ptr->color[0] = r;
    sprite_ptr->color[1] = g;
    sprite_ptr->color[2] = b;
    sprite_ptr->alpha = alpha;
}

// Sets the parent member used by grouped transforms (-1 for none).
void HuSprParentSet(s16 group, s16 member, s16 parent) {
    HuSprGrpData[group]->members[member]->parent = parent;
}

// Sets the sprite's frame offset. The next animation update overwrites it.
void HuSprOffsetSet(s16 group, s16 member, u8 x, u8 y) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->frameOfsX = x;
    sprite->frameOfsY = y;
}

// Returns the sprite for a group member.
HuSprite *HuSprGet(s16 group, s16 member) {
    return HuSprGrpData[group]->members[member];
}

// Sets the rectangle (x0, y0, x1, y1) the image is stretched or tiled over.
void HuSprRectSet(s16 group, s16 member, u16 x0, u16 y0, u16 x1, u16 y1) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->rectX0 = x0;
    sprite->rectY0 = y0;
    sprite->rectX1 = x1;
    sprite->rectY1 = y1;
}

// Sets the texture scale. Callers pass floats through these integer arguments.
void HuSprTexScaleSet(s16 group, s16 member, s32 scaleX, s32 scaleY) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->texScaleX.i = scaleX;
    sprite->texScaleY.i = scaleY;
}

// Sets the texture wrap masks (power of two of the repeat size).
void HuSprTexMaskSet(s16 group, s16 member, u16 maskS, u16 maskT) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->maskS = maskS;
    sprite->maskT = maskT;
}

// Sets the sprite's scissor rectangle (default is the whole 320x240 screen).
void HuSprScissorSet(s16 group, s16 member, u16 x0, u16 y0, u16 x1, u16 y1) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->scissorX0 = x0;
    sprite->scissorY0 = y0;
    sprite->scissorX1 = x1;
    sprite->scissorY1 = y1;
}

// Empties the sprite resource table.
void HuSprResInit(void) {
    s16 i;

    HuSprResNum = 0;
    for (i = 0; i < 0x100; i++) {
        HuSprResTbl[i] = NULL;
    }
}

// Frees a loaded sprite resource (not a sprite in a group).
void HuSprKill(s16 resNo) {
    HuSprite_Unk84_Struct *desc = HuSprResTbl[resNo];
    s16 i;

    if (desc->anims != NULL) {
        HuSprCelAnm *cel = *desc->anims;
        if (cel != NULL) {
            for (i = 0; i < desc->animNum; i++) {
                HuMemFree(cel->frames);
                cel++;
            }
        }
        HuMemFree(*desc->anims);
        HuMemFree(desc->anims);
    }
    HuMemDelayedFree(desc->palette);
    {
        HuSprite_Unk84_Unk00_Struct *cel = desc->images;
        for (i = 0; i < desc->imageNum; i++) {
            HuMemDelayedFree(cel->pixels);
            cel++;
        }
    }
    HuMemFree(desc->images);
    HuMemFree(desc);
    HuSprResTbl[resNo] = NULL;
    HuSprResNum--;
}

// Frees every sprite resource.
void HuSprResKillAll(void) {
    s16 i;

    for (i = 0; i < 0x100; i++) {
        if (HuSprResTbl[i] != NULL) {
            HuSprKill(i);
        }
    }
}

// Loads a sprite resource from file data (images, palette, animations). Returns its slot, or -1.
s16 HuSprResRead(void *data) {
    HuSprCelFrame *frames[0x100];
    HuSprite_Unk84_Struct *desc;
    HuSprite_Unk84_Unk00_Struct *image;
    HuSprCelAnm **animations;
    HuSprCelAnm *animation;
    HuSprCelFrame *frame;
    HuSprFileHeader *header = data;
    HuSprFileImage *fileImage;
    u8(*animationOffsets)[4];
    u8 *pixels;
    u8 *palette;
    u8 *dest;
    u8 *src;
    s32 size;
    u32 j;
    s16 i;
    s16 slot;
    s16 k;

    for (i = 0; i < 0x100 && HuSprResTbl[i] != NULL; i++) {
    }
    if (i == 0x100) {
        return -1;
    }
    slot = i;
    desc = HuMemAlloc(sizeof(*desc));
    if (desc == NULL) {
        return -1;
    }
    fileImage = (HuSprFileImage *)((u8 *)header + HUSPR_READ32(header->images));
    animationOffsets = (u8(*)[4])((u8 *)header + HUSPR_READ32(header->animations));
    pixels = (u8 *)header + HUSPR_READ32(header->pixels);
    palette = (u8 *)header + HUSPR_READ32(header->palette);
    desc->imageNum = HUSPR_READ16(header->imageCount);
    desc->animNum = HUSPR_READ16(header->animationCount);
    desc->width = HUSPR_READ16(header->width);
    desc->height = HUSPR_READ16(header->height);
    desc->pixelBits = HUSPR_READ16(header->pixelBits);
    desc->palColorNum = header->paletteCount;
    // A zero palette count represents 256 colors for 8-bit images.
    if (desc->pixelBits == 8 && desc->palColorNum == 0) {
        desc->palColorNum = 0x100;
    }
    desc->images = NULL;
    desc->anims = NULL;
    desc->firstPixels = NULL;
    desc->palette = NULL;
    HuSprResTbl[slot] = desc;
    HuSprResNum++;
    image = HuMemAlloc(desc->imageNum * sizeof(*image));
    if (image != NULL) {
        desc->images = image;
    } else {
        HuSprKill(slot);
        return -1;
    }
    for (i = 0; i < desc->imageNum; i++) {
        image->width = HUSPR_READ16(fileImage->width);
        image->height = HUSPR_READ16(fileImage->height);
        image->centerX = HUSPR_READ16(fileImage->centerX);
        image->centerY = HUSPR_READ16(fileImage->centerY);
        size = image->width * image->height * (desc->pixelBits & 0x7FFF) / 8;
        image->pixels = HuMemAlloc(size);
        if (image->pixels == NULL) {
            desc->imageNum = i;
            HuSprKill(slot);
            return -1;
        }
        for (j = 0; j < size; j++) {
            ((u8 *)image->pixels)[j] = *pixels++;
        }
        fileImage++;
        if (i == 0) {
            desc->firstPixels = image->pixels;
        }
        image++;
    }
    if (desc->palColorNum != 0) {
        dest = HuMemAlloc(desc->palColorNum * 2);
        if (dest != NULL) {
            desc->palette = dest;
        } else {
            HuSprKill(slot);
            return -1;
        }
        for (i = 0; i < desc->palColorNum; i++) {
            *dest++ = palette[i * 2];
            *dest++ = palette[i * 2 + 1];
        }
    }
    if (desc->animNum == 0) {
        return slot;
    }
    animations = HuMemAlloc(desc->animNum * (s32)sizeof(*animations));
    if (animations != NULL) {
        desc->anims = animations;
    } else {
        HuSprKill(slot);
        return -1;
    }
    animation = HuMemAlloc(desc->animNum * (s32)sizeof(*animation));
    if (animation == NULL) {
        HuSprKill(slot);
        return -1;
    }
    for (i = 0; i < desc->animNum; i++) {
        // The original loader scales this index by the record size twice.
        animations[i] = &animation[i * sizeof(*animation)];
    }
    for (k = 0; k < desc->animNum; k++) {
        src = (u8 *)header + HUSPR_READ32(animationOffsets[k]);
        animation->frameNum = HUSPR_READ16(src);
        src += 2;
        frames[k] = HuMemAlloc(animation->frameNum * sizeof(*frame));
        if (frames[k] == NULL) {
            desc->animNum = k;
            HuSprKill(slot);
            return -1;
        }
        animation->frames = frames[k];
        frame = frames[k];
        for (i = 0; i < animation->frameNum; i++) {
            frame->imageNo = HUSPR_READ16(((HuSprFileFrame *)src)->image);
            frame->time = HUSPR_READ16(((HuSprFileFrame *)src)->duration);
            frame->ofsX = ((HuSprFileFrame *)src)->unk04;
            frame->ofsY = ((HuSprFileFrame *)src)->unk05;
            frame->flip = ((HuSprFileFrame *)src)->unk06;
            src += sizeof(HuSprFileFrame);
            frame++;
        }
        animation++;
    }
    return slot;
}

// Creates a blank resource with imageNum images of width x height, `bits` bits per pixel and palNum
// palette colors.
s32 HuSprResCreate(u16 width, u16 height, u16 bits, u16 palNum, u16 imageNum) {
    HuSprite_Unk84_Struct *desc;
    HuSprite_Unk84_Unk00_Struct *cel;
    s16 i;
    s16 slot;

    for (i = 0; i < 0x100 && HuSprResTbl[i] != NULL; i++) {
    }
    if (i == 0x100) {
        return -1;
    }
    slot = i;
    desc = HuMemAlloc(0x1C);
    if (desc == NULL) {
        return -1;
    }
    desc->imageNum = imageNum;
    desc->animNum = 0;
    desc->width = width;
    desc->height = height * imageNum;
    desc->pixelBits = bits;
    desc->palColorNum = palNum;
    desc->images = NULL;
    desc->anims = 0;
    desc->firstPixels = NULL;
    desc->palette = NULL;
    HuSprResTbl[slot] = desc;
    HuSprResNum++;
    cel = HuMemAlloc(desc->imageNum * 0xC);
    if (cel != NULL) {
        desc->images = cel;
    } else {
        HuSprKill(slot);
        return -1;
    }
    for (i = 0; i < desc->imageNum; i++) {
        s32 size;

        cel->width = width;
        cel->height = height;
        cel->centerX = width >> 1;
        cel->centerY = height >> 1;
        size = cel->width * cel->height * (desc->pixelBits & 0x7FFF);
        cel->pixels = HuMemAlloc(size / 8);
        if (cel->pixels == NULL) {
            desc->imageNum = i;
            HuSprKill(slot);
            return -1;
        }
        if (i == 0) {
            desc->firstPixels = cel->pixels;
        }
        cel++;
    }
    if (desc->palColorNum != 0) {
        void *pal = HuMemAlloc(desc->palColorNum * 2);

        if (pal != NULL) {
            desc->palette = pal;
        } else {
            HuSprKill(slot);
            return -1;
        }
    }
    return slot;
}

// Sets up a stand-alone animation on resource resNo, with animation animNo and playback mode mode.
void HuSprAnmInit(HuSprAnm *anm, s16 resNo, u16 animNo, u16 mode) {
    HuSprAnmReset(anm);
    anm->mode = mode;
    anm->animNo = animNo;
    anm->res = HuSprResGet(resNo);
}

// Loads a resource and sets up an animation on it.
s16 HuSprAnmRead(void *data, HuSprAnm *anm, u16 animNo, u16 mode) {
    s16 resNo = HuSprResRead(data);

    HuSprAnmInit(anm, resNo, animNo, mode);
    return resNo;
}

// Returns image entry imageNo of a resource.
HuSprite_Unk84_Unk00_Struct *HuSprResImageGet(HuSprite_Unk84_Struct **desc, u16 imageNo) {
    return &(*desc)->images[imageNo];
}

// Returns image entry imageNo of the resource in slot resNo.
HuSprite_Unk84_Unk00_Struct *HuSprImageGet(s16 resNo, u16 imageNo) {
    return &HuSprResTbl[resNo]->images[imageNo];
}

// Returns the image entry the animation is showing.
HuSprite_Unk84_Unk00_Struct *HuSprAnmImageGet(HuSprAnm *anm) {
    return &anm->res->images[anm->imageNo];
}

// Returns the pixel data of image imageNo.
void *HuSprResPixelsGet(HuSprite_Unk84_Struct **desc, u16 imageNo) {
    HuSprite_Unk84_Unk00_Struct *entry = &(*desc)->images[imageNo];

    return entry->pixels;
}

// Returns the pixel data of image imageNo in slot resNo.
void *HuSprPixelsGet(s16 resNo, u16 imageNo) {
    HuSprite_Unk84_Unk00_Struct *entry = &HuSprResTbl[resNo]->images[imageNo];

    return entry->pixels;
}

// Frees image imageNo's pixel data and replaces it with pixels.
void HuSprResPixelsSet(HuSprite_Unk84_Struct **desc, u16 imageNo, void *pixels) {
    HuSprite_Unk84_Unk00_Struct *entry = &(*desc)->images[imageNo];

    HuMemDelayedFree(entry->pixels);
    entry->pixels = pixels;
}

// Same as HuSprResPixelsSet, by resource slot.
void HuSprPixelsSet(s16 resNo, u16 imageNo, void *pixels) {
    HuSprite_Unk84_Unk00_Struct *entry = &HuSprResTbl[resNo]->images[imageNo];

    HuMemDelayedFree(entry->pixels);
    entry->pixels = pixels;
}

// Returns the pixel data of the image the animation is showing.
void *HuSprAnmPixelsGet(HuSprAnm *anm) {
    HuSprite_Unk84_Unk00_Struct *entry = &anm->res->images[anm->imageNo];

    return entry->pixels;
}

// Returns a resource's palette.
void *HuSprResPaletteGet(HuSprite_Unk84_Struct **desc) {
    return (*desc)->palette;
}

// Returns the palette of the resource in slot resNo.
void *HuSprPaletteGet(s16 resNo) {
    return HuSprResTbl[resNo]->palette;
}

// Frees a resource's palette and replaces it.
void HuSprResPaletteSet(HuSprite_Unk84_Struct **desc, void *pal) {
    HuMemDelayedFree((*desc)->palette);
    (*desc)->palette = pal;
}

// Same as HuSprResPaletteSet, by resource slot.
void HuSprPaletteSet(s16 resNo, void *pal) {
    HuMemDelayedFree(HuSprResTbl[resNo]->palette);
    HuSprResTbl[resNo]->palette = pal;
}

// Fills in the image and offsets for the current frame without advancing time. Returns -1 if there
// is no resource.
s16 HuSprAnmRefresh(HuSprAnm *anm) {
    HuSprite_Unk84_Struct *desc = anm->res;

    if (desc == NULL) {
        return -1;
    }
    if (anm->mode == 1) {
        HuSprCelAnm *cel;
        HuSprCelFrame *frame;

        if (desc->anims == NULL) {
            return 0;
        }
        cel = &(*desc->anims)[anm->animNo];
        frame = &cel->frames[anm->frame];
        anm->imageNo = frame->imageNo;
        anm->ofsX = frame->ofsX;
        anm->ofsY = frame->ofsY;
        anm->flip = frame->flip;
    } else if (anm->mode >= 2) {
        if (anm->mode < 4) {
            anm->imageNo = anm->frame;
        }
    }
    return 0;
}

// Advances an animation by one update according to its playback mode.
void HuSprAnmUpdate(HuSprAnm *anm) {
    HuSprite_Unk84_Struct *desc = anm->res;
    HuSprCelAnm *cel;
    HuSprCelFrame *frame;
    s16 old;

    if (desc != NULL) {
        anm->flags &= 0x80;
        switch (anm->mode) {
            case 0:
                break;
            case 1:
                if (desc->anims != NULL) {
                    cel = &(*desc->anims)[anm->animNo];
                    frame = &cel->frames[anm->frame];
                    anm->time += anm->speed;
                    if ((s16)anm->time > (s16)frame->time) {
                        anm->time = 0.0f;
                        anm->frame++;
                        anm->flags |= 4;
                        if (anm->frame >= cel->frameNum) {
                            anm->mode = 0;
                            anm->flags |= 2;
                        } else if ((s16)cel->frames[anm->frame].time < 0) {
                            anm->frame = 0;
                            anm->flags |= 8;
                        }
                    }
                    anm->imageNo = frame->imageNo;
                    anm->ofsX = frame->ofsX;
                    anm->ofsY = frame->ofsY;
                    anm->flip = frame->flip;
                    anm->flags |= 1;
                }
                break;
            case 2:
                old = anm->frame;
                anm->time += anm->speed;
                anm->frame = (s32)anm->time + anm->frame;
                if (anm->frame != old) {
                    anm->time -= anm->frame - old;
                    anm->flags |= 4;
                }
                if (anm->frame >= anm->res->imageNum) {
                    anm->frame = 0;
                    anm->time = 0.0f;
                    anm->flags |= 8;
                }
                anm->imageNo = anm->frame;
                anm->flags |= 1;
                break;
            case 3:
                old = anm->frame;
                anm->time += anm->speed;
                anm->frame = (s32)anm->time + anm->frame;
                if (anm->frame != old) {
                    anm->time -= anm->frame - old;
                    anm->flags |= 8;
                }
                if (anm->frame < 0 || anm->frame >= anm->res->imageNum) {
                    anm->frame = (anm->speed < 0.0f) ? 1 : anm->res->imageNum - 2;
                    anm->time = 0.0f;
                    anm->speed = -anm->speed;
                    anm->flags |= 8;
                }
                anm->imageNo = anm->frame;
                anm->flags |= 1;
                break;
        }
    }
}

// Runs a sprite's animation (held while paused unless attribute 0x1000000 is set), then copies the
// result back and combines the two scale factors.
void HuSprMemberUpdate(HuSprite *sprite) {
    HuSprAnm *anm = &sprite->anm;

    HuSprAnmLoad(sprite);
    if (!(sprite->anm.flags & 0x80)) {
        if (HuSprAnmRefresh(anm) == 0) {
            sprite->anm.flags |= 0x80;
        }
    } else {
        if (HmfPauseF == 0 || (sprite->drawAttr & 0x1000000)) {
            HuSprAnmUpdate(anm);
        }
    }
    sprite->animFlags = anm->flags;
    sprite->animMode = (u16)anm->mode;
    sprite->imageNo = (u16)anm->imageNo;
    sprite->frameOfsX = anm->ofsX;
    sprite->frameOfsY = anm->ofsY;
    sprite->frameFlip = anm->flip;
    sprite->animFrame = (u16)anm->frame;
    sprite->animTime = anm->time;
    sprite->animSpeed = anm->speed;
    sprite->scaleX = sprite->baseScaleX * sprite->depthScaleX;
    sprite->scaleY = sprite->baseScaleY * sprite->depthScaleY;
    if (sprite->palAnm != NULL) {
        HuSprPalAnmUpdate(&sprite->palAnm);
    }
}

// Works out the draw attributes. A rotated sprite, or one with certain attributes, is drawn in
// strips that fit in texture memory, and the work memory those need is counted or allocated.
void HuSprDrawPrepare(HuSprite *sprite) {
    HuSprite_Unk84_Unk00_Struct *tex;
    s32 shift;
    s32 siz;
    s32 w;
    u32 rows;
    u32 n;
    u32 diff;

    siz = 0;
    shift = 0;
    sprite->drawAttr = (u8)sprite->frameFlip ^ sprite->attr;
    if (sprite->res == NULL || (sprite->drawAttr & 0x8000)) {
        return;
    }
    if (__builtin_fabs(fmod(sprite->rot, 360.0)) > 0.1f || (sprite->drawAttr & 0x3C0C00) || (sprite->drawAttr & 0x30000) == 0x30000 || (sprite->drawAttr & 0x20000000)) {
        tex = &sprite->res->images[sprite->imageNo];
        switch (sprite->res->pixelBits & 0x7FFF) {
            case 4:
                siz = 2;
                shift = 0;
                break;
            case 8:
                siz = 2;
                shift = 1;
                break;
            case 16:
                siz = 0;
                shift = 2;
                break;
            case 24:
                siz = 0;
                shift = 3;
                break;
        }
        w = ((tex->width << shift) >> 4 << 4) >> shift;
        if (w < tex->width) {
            w += 16 >> shift;
        }
        switch (siz) {
            case 2:
                if ((0x1000 >> shift) >= tex->height * w) {
                    rows = tex->height;
                } else {
                    rows = (0x1000 >> shift) / w;
                }
                break;
            case 4:
                rows = tex->height;
                if (tex->height * w > 0x1000) {
                    rows = 0x1000 / w;
                }
                break;
            default:
                if ((0x2000 >> shift) >= tex->height * w) {
                    rows = tex->height;
                } else {
                    rows = (0x2000 >> shift) / w;
                }
                break;
        }
        n = tex->height / rows;
        sprite->drawAttr |= 0x40000000;
        if (!(sprite->drawAttr & 0x8000000)) {
            HuSprGfxBufSize += !(sprite->drawAttr & 0x2000) ? (n + 2) * 32 : (n + 2) * 64;
        } else {
            diff = sprite->drawAttr ^ sprite->prevDrawAttr;
            if (sprite->unk_124 == NULL || (diff & 0x40000000)) {
                sprite->drawAttr |= 0x10000000;
            }
            if (sprite->drawAttr & 0x10000000) {
                if (sprite->unk_128[sprite->unk_120] != NULL) {
                    HuMemFree(sprite->unk_128[sprite->unk_120]);
                    HuMemFree(sprite->unk_134[sprite->unk_120]);
                    sprite->unk_128[sprite->unk_120] = NULL;
                    sprite->unk_134[sprite->unk_120] = NULL;
                }
                sprite->unk_134[sprite->unk_120] = HuMemAlloc(!(sprite->drawAttr & 0x2000) ? (n + 2) * 32 : (n + 2) * 64);
            }
        }
    } else {
        sprite->drawAttr &= ~0x40000000;
        if (sprite->drawAttr & 0x8000000) {
            diff = sprite->drawAttr ^ sprite->prevDrawAttr;
            if (sprite->unk_124 == NULL || (diff & 0x40000000)) {
                sprite->drawAttr |= 0x10000000;
            }
            if ((sprite->drawAttr & 0x10000000) && sprite->unk_128[sprite->unk_120] != NULL) {
                HuMemFree(sprite->unk_128[sprite->unk_120]);
                HuMemFree(sprite->unk_134[sprite->unk_120]);
                sprite->unk_128[sprite->unk_120] = NULL;
                sprite->unk_134[sprite->unk_120] = NULL;
            }
        }
    }
    sprite->prevDrawAttr = sprite->drawAttr;
}

// Frees all groups, resources, palette animations and frame work memory.
void HuSprClose(void) {
    s16 i;

    HuSprGrpKillAll();
    HuSprResKillAll();
    HuSprPalAnmKillAll();
    for (i = 0; i < 3; i++) {
        if (HuSprWorkBuf[i] != NULL) {
            HuMemFree(HuSprWorkBuf[i]);
        }
    }
}

// Calls a few math routines and drops the results. Its purpose is unknown.
void func_80056C28_main(void) {
    f32 mtx0[4][4];
    f32 mtx1[4][4];
    f32 mtx2[4][4];

    fmod(0.0, 0.0);
    guTranslateF(mtx0, 0.0f, 0.0f, 0.0f);
    guMtxCatL((Mtx *)mtx1, (Mtx *)mtx2, (Mtx *)mtx1);
}

// Reads a big-endian u16 and advances the pointer.
u16 HuSprRead16(u8 **src) {
    u8 *p = *src;
    u16 val = (p[0] << 8) + p[1];

    *src = p + 2;
    return val;
}

// Reads a big-endian u32 and advances the pointer.
u32 HuSprRead32(u8 **src) {
    u8 *p = *src;
    u32 val = (p[0] << 24) + (p[1] << 16) + (p[2] << 8) + p[3];

    *src = p + 4;
    return val;
}

// Empties the palette animation table.
void HuSprPalAnmInit(void) {
    s16 i;

    HuSprPalAnimNum = 0;
    for (i = 0; i < 0x100; i++) {
        HuSprPalAnmTbl[i] = NULL;
    }
}

typedef struct SprPalKey {
    /* 0x00 */ u16 index;
    /* 0x02 */ u16 color;
} SprPalKey;

typedef struct SprPalFrame {
    /* 0x00 */ u16 time;
    /* 0x04 */ SprPalKey *keys;
} SprPalFrame;

// Parses palette animation data into a free table slot. Returns the slot, or -1.
s16 HuSprPalAnmRead(u8 *data) {
    u8 *base = data;
    u8 *p;
    HuSprAnmDesc *desc;
    HuSprAnmEntry *grp;
    SprPalFrame *sub;
    SprPalKey *key;
    s32 slot;
    s32 i, j, k;

    for (k = 0; k < 0x100; k++) {
        if (HuSprPalAnmTbl[k] == NULL) {
            break;
        }
    }
    if (k == 0x100) {
        return -1;
    }
    slot = k;
    desc = HuMemAlloc(sizeof(HuSprAnmDesc));
    desc->unk00 = HuSprRead16(&data);
    desc->trackNum = HuSprRead16(&data);
    desc->tracks = HuMemAlloc(desc->trackNum * 4);
    for (i = 0; i < desc->trackNum; i++) {
        desc->tracks[i] = grp = HuMemAlloc(sizeof(HuSprAnmEntry));
        p = base + HuSprRead32(&data);
        grp->unk00 = HuSprRead16(&p);
        if (grp->unk00 != 0) {
            grp->unk02 = HuSprRead16(&p);
            grp->unk04 = HuMemAlloc(grp->unk02 * 4);
            for (j = 0; j < grp->unk02; j++) {
                sub = HuMemAlloc(sizeof(SprPalFrame));
                grp->unk04[j] = (HuSprAnmEntry *)sub;
                sub->time = HuSprRead16(&p);
                key = HuMemAlloc(grp->unk00 * 4);
                sub->keys = key;
                for (k = 0; k < grp->unk00; k++, key++) {
                    key->index = HuSprRead16(&p);
                    key->color = HuSprRead16(&p);
                }
            }
        }
    }
    desc->palNum = HuSprRead16(&data);
    desc->pal = HuMemAlloc(desc->palNum * 2);
    for (k = 0; k < desc->palNum; k++) {
        ((u16 *)desc->pal)[k] = HuSprRead16(&data);
    }
    HuSprPalAnmTbl[slot] = desc;
    HuSprPalAnimNum++;
    return slot;
}

// Frees the palette animation in slot animNo.
void HuSprPalAnmKill(s16 animNo) {
    HuSprAnmDesc *desc = HuSprPalAnmTbl[animNo];
    s32 i;

    for (i = 0; i < desc->trackNum; i++) {
        HuSprAnmEntry *group = desc->tracks[i];

        if (group->unk00 != 0) {
            s32 j;

            for (j = 0; j < group->unk02; j++) {
                HuSprAnmEntry *cel = group->unk04[j];

                HuMemFree(cel->unk04);
                HuMemFree(cel);
            }
            HuMemFree(group->unk04);
        }
        HuMemFree(group);
    }
    HuMemFree(desc->tracks);
    HuMemFree(desc->pal);
    HuMemFree(desc);
    HuSprPalAnmTbl[animNo] = NULL;
    HuSprPalAnimNum--;
}

// Attaches a palette animation to a sprite and rewinds it.
void HuSprPalAnmSet(s16 group, s16 member, s16 animNo) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];
    s32 i;

    sprite->palAnm = HuSprPalAnmTbl[animNo];
    sprite->palSpeed.f = 1.0f;
    for (i = 0; i < 0x10; i++) {
        sprite->palCel[i] = 0xFFFF;
        sprite->palTime[i] = 0;
    }
    sprite->palCur = 0;
}

// Sets the palette animation speed. The argument holds a float.
void HuSprPalAnmSpeedSet(s16 group, s16 member, s32 speed) {
    HuSprGrpData[group]->members[member]->palSpeed.i = speed;
}

// Frees every palette animation.
void HuSprPalAnmKillAll(void) {
    s16 i;

    for (i = 0; i < 0x100; i++) {
        if (HuSprPalAnmTbl[i] != NULL) {
            HuSprPalAnmKill(i);
        }
    }
}

typedef struct SprPalCel {
    /* 0x00 */ s16 time;
    /* 0x04 */ SprPalKey *keys;
} SprPalCel;

typedef struct SprPalTrack {
    /* 0x00 */ u16 keyNum;
    /* 0x02 */ u16 celNum;
    /* 0x04 */ SprPalCel **cels;
} SprPalTrack;

typedef struct SprPalDesc {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 trackNum;
    /* 0x04 */ SprPalTrack **tracks;
    /* 0x08 */ u16 palNum;
    /* 0x0C */ u16 *pal;
} SprPalDesc;

typedef struct SprPalWork {
    /* 0x00 */ SprPalDesc *desc;
    /* 0x04 */ u16 cel[16];
    /* 0x24 */ f32 time[16];
    /* 0x64 */ f32 speed;
    /* 0x68 */ u16 bufNo;
    /* 0x6C */ u16 *cur;
    /* 0x70 */ u16 *buf[3];
} SprPalWork;

// Steps each palette color track. If any changed, builds a new palette in the next of three
// buffers.
void HuSprPalAnmUpdate(HuSprAnmDesc **anmPtr) {
    SprPalWork *work = (SprPalWork *)anmPtr;
    SprPalDesc *desc;
    SprPalTrack *grp;
    SprPalKey *key;
    s32 changed;
    s32 i;
    s32 j;
    s32 t;
    SprPalCel *cel;

    changed = 0;
    desc = work->desc;
    for (j = 0; j < desc->trackNum; j++) {
        grp = desc->tracks[j];
        if (grp->keyNum == 0) {
            continue;
        }
        work->time[j] -= work->speed;
        do {
            if (work->time[j] <= 0.0f) {
                work->cel[j]++;
                if (work->cel[j] >= grp->celNum) {
                    work->cel[j] = 0;
                    cel = grp->cels[0];
                } else {
                    cel = grp->cels[work->cel[j]];
                    if (cel->time <= 0) {
                        work->cel[j] = 0;
                        cel = grp->cels[0];
                    }
                }
                work->time[j] += cel->time;
                changed = 1;
            }
        } while (work->time[j] < 0.0f);
    }
    if (changed) {
        if (work->buf[work->bufNo] == NULL) {
            work->buf[work->bufNo] = HuMemAlloc(desc->palNum * 2);
        }
        work->cur = work->buf[work->bufNo];
        bcopy(desc->pal, work->cur, desc->palNum * 2);
        work->bufNo++;
        if (work->bufNo >= 3) {
            work->bufNo = 0;
        }
        for (i = 0; i < desc->trackNum; i++) {
            grp = desc->tracks[i];
            if (grp->keyNum == 0) {
                continue;
            }
            cel = grp->cels[work->cel[i]];
            key = cel->keys;
            for (j = 0; j < grp->keyNum; j++) {
                work->cur[key->index] = key->color;
                key++;
            }
        }
    }
}
