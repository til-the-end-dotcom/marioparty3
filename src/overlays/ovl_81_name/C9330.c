#include "common.h"
#include "ovl_81.h"

typedef struct NameHelpWin {
    s32 unk_00;
    s32 unk_04;
    omObjData *obj;
    s16 winID;
    void *mem;
} NameHelpWin;

s32 MBDHelpWinCreate(s16, s16, s16, u16);

typedef struct NameHelpWinData {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x08 */ omObjData *obj;
    /* 0x0C */ s16 winID;
    /* 0x10 */ char *mem;
} NameHelpWinData; // Size 0x14

extern char *mbdHelpWinMesTbl[];

typedef struct NameScrollWork {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 active;
    /* 0x02 */ char unk02[0xA];
    /* 0x0C */ s16 offset;
} NameScrollWork;
extern u8 D_800D6A90_main;
void sMBDHelpWinClose(NameScrollWork *);
void sMBDHelpWinOpen(NameScrollWork *);

// Open the window, sized to fit its message.
void sMBDHelpWinOpen(NameScrollWork *work) {
    NameHelpWinData *arg0 = (NameHelpWinData *)work;
    s16 size[2];

    if (arg0->mem != NULL) {
        HuWinInsertMesSizeSet((u32)arg0->mem, 0);
    }

    HuWinMesMaxSizeGet(1, size, (s32)mbdHelpWinMesTbl[arg0->type]);
    if (arg0->unk02 == -1) {
        arg0->winID = HuWinCreate(0xA0 - size[0] / 2, arg0->unk04, size[0], size[1], 0, 0);
    } else {
        arg0->winID = HuWinCreate(arg0->unk02, arg0->unk04, size[0], size[1], 0, 4);
    }

    if (arg0->mem != NULL) {
        HuWinInsertMesSet(arg0->winID, (u32)arg0->mem, 0);
    }
    HuWinPriSet(arg0->winID, 5);
    HuWinBGTPLvlSet(arg0->winID, 0);
    HuWinMesSpeedSet(arg0->winID, 0);
    HuWinAttrChange(arg0->winID, 0, 0x20000);
    HuWinMesSet(arg0->winID, (s32)mbdHelpWinMesTbl[arg0->type], -1, -1);
}

// Close the help window.
void sMBDHelpWinClose(NameScrollWork *work) {
    HuWinKill(work->offset);
    work->offset = -1;
}

// for windows that ask to be hidden then.
void sMBDHelpWinMain(omObjData *obj) {
    NameScrollWork *work = obj->data;

    if (work->active == 1 && D_800D6A90_main != 0) {
        if (work->offset >= 0) {
            sMBDHelpWinClose(work);
        }
    } else if (work->offset < 0) {
        sMBDHelpWinOpen(work);
    }
}

extern char mbdHelpWinNumFmt[];
extern s16 D_800D41C2_main;

// Create a help window.
s32 MBDHelpWinCreate(s16 arg0, s16 arg1, s16 arg2, u16 arg3) {
    NameHelpWinData *win;
    char *str;
    omObjData *obj;

    win = HuMemMemoryAllocTemp(sizeof(NameHelpWinData));
    if (win != NULL) {
        win->type = arg0;
        win->unk02 = arg1;
        win->unk04 = arg2;
        win->unk01 = arg3;
        obj = omAddObj(0x100, 0, 0, -1, sMBDHelpWinMain);
        win->obj = obj;
        obj->data = win;
        omSetStatBit(win->obj, 0x80);
        win->winID = -1;
        if (arg0 != 6) {
            win->mem = NULL;
        } else {
            str = HuMemMemoryAllocTemp(8);
            win->mem = str;
            sprintf(str, mbdHelpWinNumFmt, D_800D41C2_main);
            return (s32)win;
        }
    }
    return (s32)win;
}

// Create a help window at a position.
s32 MBDHelpWinPosCreate(s32 arg0, s32 arg1, s32 arg2) {
    return MBDHelpWinCreate(arg0, -1, arg1, arg2);
}

// Remove a help window.
void MBDHelpWinKill(s32 arg) {
    NameHelpWin *arg0 = (NameHelpWin *)arg;

    if (arg0 != NULL) {
        arg0->obj->data = NULL;
        omDelObj(arg0->obj);
        if (arg0->winID >= 0) {
            HuWinKill(arg0->winID);
            if (arg0->mem != NULL) {
                HuMemMemoryFreeTemp(arg0->mem);
            }
        }
        HuMemMemoryFreeTemp(arg0);
    }
}
