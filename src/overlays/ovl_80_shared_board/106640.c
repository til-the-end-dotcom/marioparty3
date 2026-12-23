#include "common.h"
#include "106640.h"
#include "malloc.h"
#include "mallocblock.h"

// Sprite sets: a sprite group together with its members' sprite ids, scales and
// positions, kept in a list so they can all be removed at once.

extern UnkBoard8 *mbSprSetHead;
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
static UnkBoard8 *sMBSprSetAlloc(s16 memberNum) {
    UnkBoard8 *set;
    s32 i;

    set = HuMemMemoryAllocTemp(sizeof(UnkBoard8));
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

        set->unk_10 = HuMemMemoryAllocTemp(memberNum * (sizeof *set->unk_10));
        for (i = 0; i < memberNum; i++) {
            set->unk_10[i] = 1.0f;
        }

        set->unk_14 = HuMemMemoryAllocTemp(memberNum * (sizeof *set->unk_14));
        for (i = 0; i < memberNum; i++) {
            set->unk_14[i] = 1.0f;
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
UnkBoard8 *MBSprSetCreate(s16 memberNum, s16 type) {
    UnkBoard8 *set;

    set = sMBSprSetAlloc(memberNum);
    if (set != NULL) {
        set->spriteGroup = HuSprGrpCreate(memberNum, type);
    }
    return set;
}

// Unlink a set and free its sprites, group and memory.
void MBSprSetKill(UnkBoard8* set) {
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
    HuMemMemoryFreeTemp(set->unk_10);
    HuMemMemoryFreeTemp(set->unk_14);
    HuMemMemoryFreeTemp(set->model);
    HuMemMemoryFreeTemp(set);
    mbSprSetNum--;
}

//unused
// Set one member's position. Nothing calls this.
void MBSprSetPosSet(UnkBoard8* set, s16 member, s16 x, s16 y) {
    set->xPositions[member] = x;
    set->yPositions[member] = y;
    HuSprPosSet(set->spriteGroup, member, x, y);
}

//unused
// Set one member's scale.
void MBSprSetScaleSet(UnkBoard8 *set, s16 member, f32 scaleX, f32 scaleY) {
    set->unk_10[member] = scaleX; //rot?
    set->unk_14[member] = scaleY; //scale?
    HuSprScaleSet(set->spriteGroup, member, scaleX, scaleY);
}
