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
    NameHelpWinData *win = (NameHelpWinData *)work;
    s16 size[2];

    if (win->mem != NULL) {
        HuWinInsertMesSizeSet((u32)win->mem, 0);
    }

    HuWinMesMaxSizeGet(1, size, (s32)mbdHelpWinMesTbl[win->type]);
    if (win->unk02 == -1) {
        win->winID = HuWinCreate(0xA0 - size[0] / 2, win->unk04, size[0], size[1], 0, 0);
    } else {
        win->winID = HuWinCreate(win->unk02, win->unk04, size[0], size[1], 0, 4);
    }

    if (win->mem != NULL) {
        HuWinInsertMesSet(win->winID, (u32)win->mem, 0);
    }
    HuWinPriSet(win->winID, 5);
    HuWinBGTPLvlSet(win->winID, 0);
    HuWinMesSpeedSet(win->winID, 0);
    HuWinAttrChange(win->winID, 0, 0x20000);
    HuWinMesSet(win->winID, (s32)mbdHelpWinMesTbl[win->type], -1, -1);
}

// Close the help window.
void sMBDHelpWinClose(NameScrollWork *work) {
    HuWinKill(work->offset);
    work->offset = -1;
}

// Open and close the window as needed: windows that ask for it are hidden while D_800D6A90_main
// is set.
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
s32 MBDHelpWinCreate(s16 type, s16 x, s16 y, u16 flags) {
    NameHelpWinData *win;
    char *str;
    omObjData *obj;

    win = HuMemMemoryAllocTemp(sizeof(NameHelpWinData));
    if (win != NULL) {
        win->type = type;
        win->unk02 = x;
        win->unk04 = y;
        win->unk01 = flags;
        obj = omAddObj(0x100, 0, 0, -1, sMBDHelpWinMain);
        win->obj = obj;
        obj->data = win;
        omSetStatBit(win->obj, 0x80);
        win->winID = -1;
        if (type != 6) {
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
s32 MBDHelpWinPosCreate(s32 type, s32 y, s32 flags) {
    return MBDHelpWinCreate(type, -1, y, flags);
}

// Remove a help window.
void MBDHelpWinKill(s32 handle) {
    NameHelpWin *win = (NameHelpWin *)handle;

    if (win != NULL) {
        win->obj->data = NULL;
        omDelObj(win->obj);
        if (win->winID >= 0) {
            HuWinKill(win->winID);
            if (win->mem != NULL) {
                HuMemMemoryFreeTemp(win->mem);
            }
        }
        HuMemMemoryFreeTemp(win);
    }
}
