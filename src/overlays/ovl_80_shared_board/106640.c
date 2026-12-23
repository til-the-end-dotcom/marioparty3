// Sprite sets: a sprite group together with its members' sprite ids, scales and
// positions, kept in a list so they can all be removed at once.

#include "common.h"
#include "106640.h"
#include "malloc.h"
#include "mallocblock.h"

extern MBSprSet *mbSprSetHead;
extern u16 mbSprSetNum;

// Forget all sets.
void MBSprSetInit(void) {
    mbSprSetHead = NULL;
    mbSprSetNum = 0;
}

// Remove every set.
void MBSprSetCloseAll(void) {
    while (mbSprSetHead != NULL) {
        MBSprSetKill(mbSprSetHead);
    }
}

// Allocate a set for this many members and link it into the list.
static MBSprSet *sMBSprSetAlloc(s16 memberNum) {
    MBSprSet *set;
    s32 i;

    set = HuMemMemoryAllocTemp(sizeof(MBSprSet));
    if (set != NULL) {
        mbSprSetNum++;
        set->unk_00 = mbSprSetHead;
        set->unk_04 = 0;

        if (mbSprSetHead != NULL) {
            mbSprSetHead->unk_04 = set;
        }

        mbSprSetHead = set;
        set->amount = memberNum;

        set->model = HuMemMemoryAllocTemp(memberNum * (sizeof *set->model));
        for (i = 0; i < memberNum; i++) {
            set->model[i] = -1;
        }

        set->scaleX = HuMemMemoryAllocTemp(memberNum * (sizeof *set->scaleX));
        for (i = 0; i < memberNum; i++) {
            set->scaleX[i] = 1.0f;
        }

        set->scaleY = HuMemMemoryAllocTemp(memberNum * (sizeof *set->scaleY));
        for (i = 0; i < memberNum; i++) {
            set->scaleY[i] = 1.0f;
        }

        set->xPositions = HuMemMemoryAllocTemp(memberNum * (sizeof *set->xPositions));
        for (i = 0; i < memberNum; i++) {
            set->xPositions[i] = 0;
        }

        set->yPositions = HuMemMemoryAllocTemp(memberNum * (sizeof *set->yPositions));
        for (i = 0; i < memberNum; i++) {
            set->yPositions[i] = 0;
        }
    }
    return set;
}

// Make a set with a new sprite group of memberNum members.
MBSprSet *MBSprSetCreate(s16 memberNum, s16 type) {
    MBSprSet *set;

    set = sMBSprSetAlloc(memberNum);
    if (set != NULL) {
        set->spriteGroup = HuSprGrpCreate(memberNum, type);
    }
    return set;
}

// Unlink a set and free its sprites, group and memory.
void MBSprSetKill(MBSprSet* set) {
    s16 model;
    s32 i;

    if (set->unk_00 != NULL) {
        set->unk_00->unk_04 = set->unk_04;
    }

    if (set->unk_04 != NULL) {
        set->unk_04->unk_00 = set->unk_00;
    } else {
        mbSprSetHead = set->unk_00;
    }

    for (i = 0; i < set->amount; i++) {
        model = set->model[i];
        if (model >= 0) {
            HuSprKill(model);
        }
    }

    HuSprGrpKill(set->spriteGroup);
    HuMemMemoryFreeTemp(set->xPositions);
    HuMemMemoryFreeTemp(set->yPositions);
    HuMemMemoryFreeTemp(set->scaleX);
    HuMemMemoryFreeTemp(set->scaleY);
    HuMemMemoryFreeTemp(set->model);
    HuMemMemoryFreeTemp(set);
    mbSprSetNum--;
}

//unused
// Set one member's position. Nothing calls this.
void MBSprSetPosSet(MBSprSet* set, s16 member, s16 x, s16 y) {
    set->xPositions[member] = x;
    set->yPositions[member] = y;
    HuSprPosSet(set->spriteGroup, member, x, y);
}

//unused
// Set one member's scale.
void MBSprSetScaleSet(MBSprSet *set, s16 member, f32 scaleX, f32 scaleY) {
    set->scaleX[member] = scaleX; //rot?
    set->scaleY[member] = scaleY; //scale?
    HuSprScaleSet(set->spriteGroup, member, scaleX, scaleY);
}
