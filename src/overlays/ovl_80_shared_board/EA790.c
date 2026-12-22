#include "common.h"
#include "game/board.h"
#include "ECA50.h"
#include "malloc.h"

// // Direction arrows the player picks from (for example where paths branch):
// // creating the arrows and the list that holds them.

//this file matches BE940.c in ovl_81

// // Make one arrow model. arg0 picks the model (all three entries are the same one).
UnkBoard2 *MBArrowCreate(s32 arg0) {
    s32 models[3] = { 0x00000016, 0x00000016, 0x00000016 };
    UnkBoard2 *arrow;
    Object *temp_v0_2;

    arrow = HuMemMemoryAllocTemp(sizeof(UnkBoard2));
    arrow->unk_00 = 0;
    arrow->obj = MBModelCreate(models[arg0], NULL);
    func_8001C258_main(arrow->obj->omObj1->model[0], 0x180, 0);
    func_8001C8E4_main(arrow->obj->omObj1->model[0], 0x1400);
    func_8001C448_main(arrow->obj->omObj1->model[0]);
    MBModelTempAllocFree(arrow->obj);
    return arrow;
}

static void sMBArrowKill(UnkBoard2* arg0) {
    MBModelKill(arg0->obj);
    HuMemMemoryFreeTemp(arg0);
}

// // Make an empty arrow selector.
UnkEA790Struct* MBArrowSelCreate(void) {
    UnkEA790Struct* sel;

    sel = HuMemMemoryAllocTemp(sizeof(UnkEA790Struct));
    sel->unk_00 = 0;
    sel->unk_02 = 0;
    sel->unk_04 = 0;
    sel->proc = NULL;
    sel->unk_0C = 0;
    sel->player = NULL;
    return sel;
}

// // Remove the selector with all of its arrows.
void func_800D6CA0_shared_board(UnkEA790Struct* sel) {
    UnkBoard2** arrows;
    s32 i;

    if (sel->unk_02 != 0) {
        arrows = sel->unk_04;
        for (i = 0; i < sel->unk_02; i++) {
            sMBArrowKill(*arrows++);
        }
        HuMemMemoryFreeTemp(sel->unk_04);
    }
    
    if (sel->proc != NULL) {
        omDelPrcObj(sel->proc);
    }
    
    HuMemMemoryFreeTemp(sel);
}

// // Add an arrow to the selector. Flag 1 makes it the one selected at the start.
void MBArrowSelAdd(UnkEA790Struct *sel, UnkBoard2 *arrow, u16 flags) {
    UnkBoard2 **newList;
    UnkBoard2 **dst;
    UnkBoard2 **src;
    s32 i;

    newList = HuMemMemoryAllocTemp(++sel->unk_02 * sizeof(UnkBoard2 *));
    dst = newList;
    if (sel->unk_04 != NULL) {
        src = sel->unk_04;
        for (i = 0; i < sel->unk_02 - 1; i++) {
            *dst++ = *src++;
        }
    }

    if (1) {
        *dst = arrow;
    } else {
        *dst = arrow;
    }

    if (sel->unk_04 != NULL) {
        HuMemMemoryFreeTemp(sel->unk_04);
    }
    
    sel->unk_04 = newList;

    arrow->unk_00 = flags;
    if (flags & 1) {
        sel->unk_0C = sel->unk_02 - 1;
    }
}

//unused
// // Take one arrow out of the selector. Nothing calls this.
void MBArrowSelRemove(UnkEA790Struct *sel, UnkBoard2* arrow) {
    UnkBoard2 **newList;
    UnkBoard2 **dst;
    UnkBoard2 **src;
    s16 count;
    s32 i;

    count = sel->unk_02;
    newList = NULL;
    if (count >= 2) {
        count--;
        sel->unk_02 = count;
        newList = HuMemMemoryAllocTemp(count * sizeof(s32));
        dst = newList;
        src = sel->unk_04;
        for (i = 0; i <= sel->unk_02; i++) {
            if (*src == arrow) {
                src++;
            } else {
                *dst = *src;
                src++;
                dst++;
            }
        }
    } else {
        sel->unk_02 = 0;
    }

    if (sel->unk_04 != NULL) {
        HuMemMemoryFreeTemp(sel->unk_04);
    }
    sel->unk_04 = newList;
}

UnkBoard2* MBArrowSelArrowGet(UnkEA790Struct* sel, s16 index) {
    return sel->unk_04[index];
}
