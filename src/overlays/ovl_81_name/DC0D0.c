#include "common.h"
#include "ovl_81.h"

// Empty the sprite set list.
void MBDSprSetInit(void) {
    mbdSprSetHead = 0;
    mbdSprSetNum = 0;
}

// Remove every sprite set.
void MBDSprSetKillAll(void) {
    while (mbdSprSetHead != 0) {
        MBDSprSetKill(mbdSprSetHead);
    }
}

// Allocate a set for this many members and link it into the list.
MBDSprSet *sMBDSprSetAlloc(s16 memberNum) {
    MBDSprSet *set;
    s32 i;

    set = HuMemMemoryAllocTemp(sizeof(MBDSprSet));
    if (set != NULL) {
        mbdSprSetNum++;

        set->next = (void *)mbdSprSetHead;
        set->prev = NULL;

        if (mbdSprSetHead != NULL) {
            mbdSprSetHead->prev = set;
        }

        mbdSprSetHead = set;
        set->num = memberNum;

        set->sprites = HuMemMemoryAllocTemp(memberNum * sizeof(*set->sprites));
        for (i = 0; i < memberNum; i++) {
            set->sprites[i] = -1;
        }

        set->scaleX = HuMemMemoryAllocTemp(memberNum * sizeof(*set->scaleX));
        for (i = 0; i < memberNum; i++) {
            set->scaleX[i] = 1.0f;
        }

        set->scaleY = HuMemMemoryAllocTemp(memberNum * sizeof(*set->scaleY));
        for (i = 0; i < memberNum; i++) {
            set->scaleY[i] = 1.0f;
        }

        set->posX = HuMemMemoryAllocTemp(memberNum * sizeof(*set->posX));
        for (i = 0; i < memberNum; i++) {
            set->posX[i] = 0;
        }

        set->posY = HuMemMemoryAllocTemp(memberNum * sizeof(*set->posY));
        for (i = 0; i < memberNum; i++) {
            set->posY[i] = 0;
        }
    }
    return set;
}

// Create a set of sprites with its own group.
MBDSprSet *MBDSprSetCreate(s16 memberNum, s16 type) {
    MBDSprSet *set;

    set = sMBDSprSetAlloc(memberNum);
    if (set != NULL) {
        set->group = HuSprGrpCreate(memberNum, type);
    }
    return set;
}

// Remove a sprite set.
void MBDSprSetKill(MBDSprSet *set) {
    s32 i;

    if (set->next != NULL) {
        set->next->prev = set->prev;
    }

    if (set->prev != NULL) {
        set->prev->next = set->next;
    } else {
        mbdSprSetHead = set->next;
    }

    for (i = 0; i < set->num; i++) {
        if (set->sprites[i] >= 0) {
            HuSprKill(set->sprites[i]);
        }
    }

    HuSprGrpKill(set->group);
    HuMemMemoryFreeTemp(set->posX);
    HuMemMemoryFreeTemp(set->posY);
    HuMemMemoryFreeTemp(set->scaleX);
    HuMemMemoryFreeTemp(set->scaleY);
    HuMemMemoryFreeTemp(set->sprites);
    HuMemMemoryFreeTemp(set);
    mbdSprSetNum -= 1;
}

//unused
// Set one member's position. Nothing calls this.
void MBDSprSetPosSet(MBDSprSet *set, s16 member, s16 x, s16 y) {
    set->posX[member] = x;
    set->posY[member] = y;
    HuSprPosSet(set->group, member, x, y);
}

//unused
// Set one member's scale.
void MBDSprSetScaleSet(MBDSprSet *set, s16 member, f32 scaleX, f32 scaleY) {
    set->scaleX[member] = scaleX;
    set->scaleY[member] = scaleY;
    HuSprScaleSet(set->group, member, scaleX, scaleY);
}
