#include "common.h"
#include "106640.h"
#include "malloc.h"
#include "mallocblock.h"

// // Sprite sets: a sprite group together with its members' sprite ids, scales and
// // positions, kept in a list so they can all be removed at once.

extern UnkBoard8 *mbSprSetHead;
extern u16 mbSprSetNum;

void func_800F2A20_shared_board(void) {
    mbSprSetHead = NULL;
    mbSprSetNum = 0;
}

void func_800F2A34_shared_board(void) {
    while (mbSprSetHead != NULL) {
        func_800F2CA4_shared_board(mbSprSetHead);
    }
}

// // Allocate a set for this many members and link it into the list.
static UnkBoard8 *sMBSprSetAlloc(s16 amount) {
    UnkBoard8 *temp_v0;
    s32 i;

    temp_v0 = HuMemMemoryAllocTemp(sizeof(UnkBoard8));
    if (temp_v0 != NULL) {
        mbSprSetNum++;
        temp_v0->unk_00 = mbSprSetHead;
        temp_v0->unk_04 = 0;

        if (mbSprSetHead != NULL) {
            mbSprSetHead->unk_04 = temp_v0;
        }

        mbSprSetHead = temp_v0;
        temp_v0->amount = amount;

        temp_v0->model = HuMemMemoryAllocTemp(amount * (sizeof *temp_v0->model));
        for (i = 0; i < amount; i++) {
            temp_v0->model[i] = -1;
        }

        temp_v0->unk_10 = HuMemMemoryAllocTemp(amount * (sizeof *temp_v0->unk_10));
        for (i = 0; i < amount; i++) {
            temp_v0->unk_10[i] = 1.0f;
        }

        temp_v0->unk_14 = HuMemMemoryAllocTemp(amount * (sizeof *temp_v0->unk_14));
        for (i = 0; i < amount; i++) {
            temp_v0->unk_14[i] = 1.0f;
        }

        temp_v0->xPositions = HuMemMemoryAllocTemp(amount * (sizeof *temp_v0->xPositions));
        for (i = 0; i < amount; i++) {
            temp_v0->xPositions[i] = 0;
        }

        temp_v0->yPositions = HuMemMemoryAllocTemp(amount * (sizeof *temp_v0->yPositions));
        for (i = 0; i < amount; i++) {
            temp_v0->yPositions[i] = 0;
        }
    }
    return temp_v0;
}

UnkBoard8 *func_800F2C48_shared_board(s16 amount, s16 arg1) {
    UnkBoard8 *temp_v0;

    temp_v0 = sMBSprSetAlloc(amount);
    if (temp_v0 != NULL) {
        temp_v0->spriteGroup = HuSprGrpCreate(amount, arg1);
    }
    return temp_v0;
}

// // Unlink a set and free its sprites, group and memory.
void func_800F2CA4_shared_board(UnkBoard8* set) {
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
// // Set one member's position. Nothing calls this.
void MBSprSetPosSet(UnkBoard8* set, s16 member, s16 x, s16 y) {
    set->xPositions[member] = x;
    set->yPositions[member] = y;
    func_80054904_main(set->spriteGroup, member, x, y);
}

//unused
// // Set one member's scale.
void MBSprSetScaleSet(UnkBoard8 *set, s16 member, f32 scaleX, f32 scaleY) {
    set->unk_10[member] = scaleX; //rot?
    set->unk_14[member] = scaleY; //scale?
    HuSprScaleSet(set->spriteGroup, member, scaleX, scaleY);
}
