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

// Make one arrow model. arg0 picks the model (all three entries are the same one).
void *MBDArrowCreate(s32 arg0) {
    s32 sp10[3] = { 0x00000017, 0x00000018, 0x00000019 };
    MbdArrow *temp_v0;
    Object *temp_v0_2;

    temp_v0 = HuMemMemoryAllocTemp(sizeof(MbdArrow));
    temp_v0->flags = 0;
    temp_v0_2 = MBDModelCreate(sp10[arg0], 0);
    temp_v0->obj = temp_v0_2;
    Hu3DModelAttrChange(temp_v0_2->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(temp_v0->obj->omObj1->model[0], 0x1400);
    Hu3DModelRemakeStatic(temp_v0->obj->omObj1->model[0]);
    MBDModelTempAllocFree(temp_v0->obj);
    return temp_v0;
}

// Free one arrow model.
void sMBDArrowKill(MbdArrow *arg0) {
    MBDModelKill(arg0->obj);
    HuMemMemoryFreeTemp(arg0);
}

// Make an empty arrow selector.
UnkBE940_2 *MBDArrowSelCreate(void) {
    UnkBE940_2 *temp_v0;

    temp_v0 = HuMemMemoryAllocTemp(sizeof(UnkBE940_2));
    temp_v0->unk_00 = 0;
    temp_v0->unk_02 = 0;
    temp_v0->unk_04 = 0;
    temp_v0->unk_08 = 0;
    temp_v0->unk_0C = 0;
    temp_v0->unk_68 = 0;
    return temp_v0;
}

// Frees the arrows, the process and the work.
void MBDArrowSelKill(MbdArrowList *arg0) {
    MbdArrow **var_s1;
    s32 i;

    if (arg0->num != 0) {
        for (var_s1 = arg0->arrows, i = 0; i < arg0->num; var_s1++, i++) {
            sMBDArrowKill(*var_s1);
        }
        HuMemMemoryFreeTemp(arg0->arrows);
    }

    if (arg0->proc != NULL) {
        omDelPrcObj(arg0->proc);
    }

    HuMemMemoryFreeTemp(arg0);
}

// Add an arrow to the selector. Flag 1 makes it the one selected at the start.
void MBDArrowSelAdd(UnkEA790Struct *arg0, UnkBoard2 *arg1, u16 arg2) {
    UnkBoard2 **newList;
    UnkBoard2 **dst;
    UnkBoard2 **src;
    s32 i;

    newList = HuMemMemoryAllocTemp(++arg0->unk_02 * sizeof(UnkBoard2 *));
    dst = newList;
    if (arg0->unk_04 != NULL) {
        src = arg0->unk_04;
        for (i = 0; i < arg0->unk_02 - 1; i++) {
            *dst++ = *src++;
        }
    }

    if (1) {
        *dst = arg1;
    } else {
        *dst = arg1;
    }

    if (arg0->unk_04 != NULL) {
        HuMemMemoryFreeTemp(arg0->unk_04);
    }
    
    arg0->unk_04 = newList;

    arg1->unk_00 = arg2;
    if (arg2 & 1) {
        arg0->unk_0C = arg0->unk_02 - 1;
    }
}

//unused
// Take one arrow out of the selector. Nothing calls this.
void MBDArrowSelRemove(UnkEA790Struct *arg0, UnkBoard2* arg1) {
    UnkBoard2 **newList;
    UnkBoard2 **dst;
    UnkBoard2 **src;
    s16 count;
    s32 i;

    count = arg0->unk_02;
    newList = NULL;
    if (count >= 2) {
        count--;
        arg0->unk_02 = count;
        newList = HuMemMemoryAllocTemp(count * sizeof(s32));
        dst = newList;
        src = arg0->unk_04;
        for (i = 0; i <= arg0->unk_02; i++) {
            if (*src == arg1) {
                src++;
            } else {
                *dst = *src;
                src++;
                dst++;
            }
        }
    } else {
        arg0->unk_02 = 0;
    }

    if (arg0->unk_04 != NULL) {
        HuMemMemoryFreeTemp(arg0->unk_04);
    }
    arg0->unk_04 = newList;
}

// TODO: is arg0 typed correctly?
MbdArrow *MBDArrowSelArrowGet(MbdArrowList *arg0, s16 arg1) {
    return arg0->arrows[arg1];
}
