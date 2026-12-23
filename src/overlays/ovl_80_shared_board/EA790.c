// Direction arrows the player picks from (for example where paths branch):
// creating the arrows and the list that holds them.

#include "common.h"
#include "game/board.h"
#include "ECA50.h"
#include "malloc.h"

//this file matches BE940.c in ovl_81

// Make one arrow model. modelNo picks the model (all three entries are the same one).
MBArrow *MBArrowCreate(s32 modelNo) {
    s32 models[3] = { 0x00000016, 0x00000016, 0x00000016 };
    MBArrow *arrow;

    arrow = HuMemMemoryAllocTemp(sizeof(MBArrow));
    arrow->unk_00 = 0;
    arrow->obj = MBModelCreate(models[modelNo], NULL);
    Hu3DModelAttrChange(arrow->obj->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(arrow->obj->omObj1->model[0], 0x1400);
    Hu3DModelRemakeStatic(arrow->obj->omObj1->model[0]);
    MBModelTempAllocFree(arrow->obj);
    return arrow;
}

// Delete an arrow's model and free its memory.
static void sMBArrowKill(MBArrow* arrow) {
    MBModelKill(arrow->obj);
    HuMemMemoryFreeTemp(arrow);
}

// Make an empty arrow selector.
MBArrowSel* MBArrowSelCreate(void) {
    MBArrowSel* sel;

    sel = HuMemMemoryAllocTemp(sizeof(MBArrowSel));
    sel->flags = 0;
    sel->num = 0;
    sel->arrows = 0;
    sel->proc = NULL;
    sel->selected = 0;
    sel->player = NULL;
    return sel;
}

// Remove the selector with all of its arrows.
void MBArrowSelKill(MBArrowSel* sel) {
    MBArrow** arrows;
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
void MBArrowSelAdd(MBArrowSel *sel, MBArrow *arrow, u16 flags) {
    MBArrow **newList;
    MBArrow **dst;
    MBArrow **src;
    s32 i;

    newList = HuMemMemoryAllocTemp(++sel->num * sizeof(MBArrow *));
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
void MBArrowSelRemove(MBArrowSel *sel, MBArrow* arrow) {
    MBArrow **newList;
    MBArrow **dst;
    MBArrow **src;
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

// Return the arrow at this index of an arrow selection.
MBArrow* MBArrowSelArrowGet(MBArrowSel* sel, s16 index) {
    return sel->arrows[index];
}
