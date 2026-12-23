#include "common.h"
#include "game/board.h"
#include "ECA50.h"
#include "malloc.h"

// Direction arrows the player picks from (for example where paths branch):
// creating the arrows and the list that holds them.

//this file matches BE940.c in ovl_81

// Make one arrow model. modelNo picks the model (all three entries are the same one).
UnkBoard2 *MBArrowCreate(s32 modelNo) {
    s32 models[3] = { 0x00000016, 0x00000016, 0x00000016 };
    UnkBoard2 *arrow;

    arrow = HuMemMemoryAllocTemp(sizeof(UnkBoard2));
    arrow->unk_00 = 0;
    arrow->obj = MBModelCreate(models[modelNo], NULL);
    Hu3DModelAttrChange(arrow->obj->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(arrow->obj->omObj1->model[0], 0x1400);
    Hu3DModelRemakeStatic(arrow->obj->omObj1->model[0]);
    MBModelTempAllocFree(arrow->obj);
    return arrow;
}

static void sMBArrowKill(UnkBoard2* arrow) {
    MBModelKill(arrow->obj);
    HuMemMemoryFreeTemp(arrow);
}

// Make an empty arrow selector.
UnkEA790Struct* MBArrowSelCreate(void) {
    UnkEA790Struct* sel;

    sel = HuMemMemoryAllocTemp(sizeof(UnkEA790Struct));
    sel->flags = 0;
    sel->num = 0;
    sel->arrows = 0;
    sel->proc = NULL;
    sel->selected = 0;
    sel->player = NULL;
    return sel;
}

// Remove the selector with all of its arrows.
void MBArrowSelKill(UnkEA790Struct* sel) {
    UnkBoard2** arrows;
    s32 i;

    if (sel->num != 0) {
        arrows = sel->arrows;
        for (i = 0; i < sel->num; i++) {
            sMBArrowKill(*arrows++);
        }
        HuMemMemoryFreeTemp(sel->arrows);
    }
    
    if (sel->proc != NULL) {
        omDelPrcObj(sel->proc);
    }
    
    HuMemMemoryFreeTemp(sel);
}

// Add an arrow to the selector. Flag 1 makes it the one selected at the start.
void MBArrowSelAdd(UnkEA790Struct *sel, UnkBoard2 *arrow, u16 flags) {
    UnkBoard2 **newList;
    UnkBoard2 **dst;
    UnkBoard2 **src;
    s32 i;

    newList = HuMemMemoryAllocTemp(++sel->num * sizeof(UnkBoard2 *));
    dst = newList;
    if (sel->arrows != NULL) {
        src = sel->arrows;
        for (i = 0; i < sel->num - 1; i++) {
            *dst++ = *src++;
        }
    }

    if (1) {
        *dst = arrow;
    } else {
        *dst = arrow;
    }

    if (sel->arrows != NULL) {
        HuMemMemoryFreeTemp(sel->arrows);
    }
    
    sel->arrows = newList;

    arrow->unk_00 = flags;
    if (flags & 1) {
        sel->selected = sel->num - 1;
    }
}

//unused
// Take one arrow out of the selector. Nothing calls this.
void MBArrowSelRemove(UnkEA790Struct *sel, UnkBoard2* arrow) {
    UnkBoard2 **newList;
    UnkBoard2 **dst;
    UnkBoard2 **src;
    s16 count;
    s32 i;

    count = sel->num;
    newList = NULL;
    if (count >= 2) {
        count--;
        sel->num = count;
        newList = HuMemMemoryAllocTemp(count * sizeof(s32));
        dst = newList;
        src = sel->arrows;
        for (i = 0; i <= sel->num; i++) {
            if (*src == arrow) {
                src++;
            } else {
                *dst = *src;
                src++;
                dst++;
            }
        }
    } else {
        sel->num = 0;
    }

    if (sel->arrows != NULL) {
        HuMemMemoryFreeTemp(sel->arrows);
    }
    sel->arrows = newList;
}

UnkBoard2* MBArrowSelArrowGet(UnkEA790Struct* sel, s16 index) {
    return sel->arrows[index];
}
