// The small centered help window that can be shown under board menus.

#include "common.h"
#include "malloc.h"

extern u8 omAllPauseF;
extern char D_80102180_shared_board[];
extern s16 mbHelpWinNum;

s32 mbHelpWinMesTbl[] = {
    0x00003000,
    0x00003001,
    0x00003002,
    0x00003003,
    0x00003004,
    0x00003005,
    0x00003006,
    0x00003007,
    0x00003008,
    0x00003009,
    0x0000300A,
    0x0000300B,
    0x0000300C,
    0x0000300D,
    0x0000300E,
    0x0000300F,
    0x00003010,
    0x00003011,
    0x00003012,
    0x00003013,
    0x00003014,
    0x00003015,
    0x00003016,
    0x00003017,
    0x0000301A,
    0x0000301B
};

// Open the window, sized to fit its message.
static void sMBHelpWinOpen(MBHelpWin *work) {
    s16 size[2];

    if (work->unk_0C != NULL) {
        HuWinInsertMesSizeSet((u32)work->unk_0C, 0);
    }

    HuWinMesMaxSizeGet(1, size, mbHelpWinMesTbl[work->unk_00]);
    work->winID = HuWinCreate(
        0xA0 - size[0] / 2,
        work->unk_02,
        size[0],
        size[1],
        0,
        0);

    if (work->unk_0C != NULL) {
        HuWinInsertMesSet(work->winID, (u32)work->unk_0C, 0);
    }
    HuWinPriSet(work->winID, 5);
    HuWinBGTPLvlSet(work->winID, 0);
    HuWinMesSpeedSet(work->winID, 0);
    HuWinAttrChange(work->winID, 0, 0x20000);
    HuWinMesSet(work->winID, mbHelpWinMesTbl[work->unk_00], -1, -1);
}

// Close a help window's text window but keep its help object.
static void sMBHelpWinClose(MBHelpWin *work) {
    HuWinKill(work->winID);
    work->winID = -1;
}

// Object update: keep the window open, but close it while omAllPauseF is set
// for windows that ask to be hidden then.
static void sMBHelpWinMain(omObjData *obj) {
    MBHelpWin *work;

    work = (MBHelpWin *)obj->data;
    if ((work->unk_01 == 1) && (omAllPauseF != 0)) {
        if (work->winID >= 0) {
            sMBHelpWinClose(work);
        }
    } else if (work->winID < 0) {
        sMBHelpWinOpen(work);
    }
}

// Make a help window. Type picks the message, y its height on screen.
// Type 6 also shows the number in mbHelpWinNum.
MBHelpWin *MBHelpWinCreate(s16 type, s16 y, u8 hideable) {
    MBHelpWin *work;
    char *text;
    omObjData *obj;

    work = HuMemMemoryAllocTemp(sizeof(MBHelpWin));
    if (work != NULL) {
        work->unk_00 = type;
        work->unk_02 = y;
        work->unk_01 = hideable;
        obj = omAddObj(0x100, 0, 0, -1, sMBHelpWinMain);
        work->unk_04 = obj;
        obj->data = work;
        omSetStatBit(work->unk_04, 0x80);
        work->winID = -1;
        if (type != 6) {
            work->unk_0C = NULL;
        } else {
            text = HuMemMemoryAllocTemp(8);
            work->unk_0C = text;
            sprintf(text, "\x03%2d\x08", mbHelpWinNum);
            return work;
        }
    }
    return work;
}

// Delete a help window: its object, its text window and its number text, then the work memory.
void MBHelpWinKill(MBHelpWin *work) {
    if (work != NULL) {
        work->unk_04->data = NULL;
        omDelObj(work->unk_04);
        if (work->winID >= 0) {
            HuWinKill(work->winID);
            if (work->unk_0C != NULL) {
                HuMemMemoryFreeTemp(work->unk_0C);
            }
        }
        HuMemMemoryFreeTemp(work);
    }
}
