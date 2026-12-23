#include "common.h"
#include "ovl_81.h"

typedef struct MbdArrow {
    /* 0x00 */ s16 flags;
    /* 0x02 */ char unk_02;
    /* 0x04 */ Object *obj;
} MbdArrow; // sizeof 0x08

typedef struct UnkBE940_2 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ char unk_0E[0x5A];
    /* 0x68 */ s32 unk_68;
} UnkBE940_2; // sizeof 0x6C

typedef struct MbdArrowList {
    /* 0x00 */ s16 flags;
    /* 0x02 */ s16 num;
    /* 0x04 */ MbdArrow **arrows;
    /* 0x08 */ Process *proc;
} MbdArrowList; // sizeof 0x0C

// Make one arrow model. modelType picks the model (all three entries are the same one).
void *MBDArrowCreate(s32 modelType) {
    s32 objectIds[3] = { 0x00000017, 0x00000018, 0x00000019 };
    MbdArrow *arrow;
    Object *obj;

    arrow = HuMemMemoryAllocTemp(sizeof(MbdArrow));
    arrow->flags = 0;
    obj = MBDModelCreate(objectIds[modelType], 0);
    arrow->obj = obj;
    Hu3DModelAttrChange(obj->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(arrow->obj->omObj1->model[0], 0x1400);
    Hu3DModelRemakeStatic(arrow->obj->omObj1->model[0]);
    MBDModelTempAllocFree(arrow->obj);
    return arrow;
}

// Free one arrow model.
void sMBDArrowKill(MbdArrow *arrow) {
    MBDModelKill(arrow->obj);
    HuMemMemoryFreeTemp(arrow);
}

// Make an empty arrow selector.
UnkBE940_2 *MBDArrowSelCreate(void) {
    UnkBE940_2 *sel;

    sel = HuMemMemoryAllocTemp(sizeof(UnkBE940_2));
    sel->unk_00 = 0;
    sel->unk_02 = 0;
    sel->unk_04 = 0;
    sel->unk_08 = 0;
    sel->unk_0C = 0;
    sel->unk_68 = 0;
    return sel;
}

// Frees the arrows, the process and the work.
void MBDArrowSelKill(MbdArrowList *list) {
    MbdArrow **arrow;
    s32 i;

    if (list->num != 0) {
        for (arrow = list->arrows, i = 0; i < list->num; arrow++, i++) {
            sMBDArrowKill(*arrow);
        }
        HuMemMemoryFreeTemp(list->arrows);
    }

    if (list->proc != NULL) {
        omDelPrcObj(list->proc);
    }

    HuMemMemoryFreeTemp(list);
}

// Add an arrow to the selector. Flag 1 makes it the one selected at the start.
void MBDArrowSelAdd(UnkEA790Struct *sel, UnkBoard2 *arrow, u16 flags) {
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

// Take one arrow out of the selector. Nothing calls this.
void MBDArrowSelRemove(UnkEA790Struct *sel, UnkBoard2* arrow) {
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

// Return one of the selector's arrows. TODO: is sel typed correctly?
MbdArrow *MBDArrowSelArrowGet(MbdArrowList *sel, s16 index) {
    return sel->arrows[index];
}
