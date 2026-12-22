#include "common.h"
#include "slError.h"

#define SLE_ADD(file, idx)                                       \
    slError_SprId[idx] = spr = espFileLoad(file);    \
    slError_SprSlot[idx] = slot = InitEspriteSlot(spr, 0, 1); \
    espPosSet(slot, 0xA0, 0x78);                        \
    espAttrReset(slot, 0xFFFF);                            \
    espAttrSet(slot, 0x1000);                            \
    espColorSet(slot, 0xFF, 0xFF, 0xFF);                  \
    espDispOff(slot)

// Shows the pictures for the flagged problems one at a time, then leaves.
// Flag 0x10 skips the screen. When all of the low four bits are set, one picture covers them.
void slError_Main(void) {
    u16 slot;
    s16 spr;
    u16 num;
    u16 i;

    if (D_800D20EC_main & 0x10) {
        omOvlGotoEx(0x58, 0, 0x81);
        omOvlKill();
        HuPrcVSleep();
    }
    HuWinInit();
    if (D_800D20EC_main == 0xF) {
        num = 1;
        slError_SprSlot[0] = slot = InitEspriteSlot(slError_SprId[0] = espFileLoad(0x200000), 0, 1);
        espPosSet(slot, 0xA0, 0x78);
        espAttrReset(slot, 0xFFFF);
        espAttrSet(slot, 0x1000);
        espColorSet(slot, 0xFF, 0xFF, 0xFF);
        espDispOff(slot);
    } else {
        num = 0;
        if (D_800D20EC_main & 8) {
            SLE_ADD(0x200004, 0);
            num = 1;
        }
        if (D_800D20EC_main & 1) {
            SLE_ADD(0x200001, num);
            num++;
        }
        if (D_800D20EC_main & 2) {
            SLE_ADD(0x200002, num);
            num++;
        }
        if (D_800D20EC_main & 4) {
            SLE_ADD(0x200003, num);
            num++;
        }
    }
    for (i = 0; i < num; i++) {
        espDispOn(slError_SprSlot[i]);
        WipeCreateIn(0xB, 8);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        do {
            HuPrcVSleep();
        } while ((D_800D5558_main[0] | D_800D5558_main[1] | D_800D5558_main[2] | D_800D5558_main[3]) == 0);
        WipeCreateOut(0xB, 8);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        espDispOff(slError_SprSlot[i]);
    }
    for (i = 0; i < num; i++) {
        espKill(slError_SprSlot[i]);
        HuSprKill(slError_SprId[i]);
    }
    HuWinAllKill();
    omOvlGotoEx(0x58, 0, 0x81);
    omOvlKill();
    HuPrcVSleep();
}

// Entry point: starts the screen.
void slError_Entry0(void) {
    omInitObjMan(0xA, 0xA);
    omSysObjInit();
    omAddPrcObj(slError_Main, 0x1005, 0, 0);
}

// Second entry point, the same as slError_Entry0.
void slError_Entry1(void) {
    omInitObjMan(10, 10);
    omSysObjInit();
    omAddPrcObj(slError_Main, 0x1005, 0, 0);
}
