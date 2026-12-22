#include "common.h"

void func_801059D0_slerror(void);

extern u8 D_800D20EC_main;
extern s16 D_80105F40_slerror[];
extern s16 D_80105F48_slerror[];

#define SLE_ADD(file, idx)                                       \
    D_80105F40_slerror[idx] = spr = espFileLoad(file);    \
    D_80105F48_slerror[idx] = slot = InitEspriteSlot(spr, 0, 1); \
    espPosSet(slot, 0xA0, 0x78);                        \
    espAttrReset(slot, 0xFFFF);                            \
    espAttrSet(slot, 0x1000);                            \
    espColorSet(slot, 0xFF, 0xFF, 0xFF);                  \
    espDispOff(slot)

void func_801059D0_slerror(void) {
    u16 slot;
    s16 spr;
    u16 n;
    u16 i;

    if (D_800D20EC_main & 0x10) {
        omOvlGotoEx(0x58, 0, 0x81);
        omOvlKill();
        HuPrcVSleep();
    }
    HuWinInit();
    if (D_800D20EC_main == 0xF) {
        n = 1;
        D_80105F48_slerror[0] = slot = InitEspriteSlot(D_80105F40_slerror[0] = espFileLoad(0x200000), 0, 1);
        espPosSet(slot, 0xA0, 0x78);
        espAttrReset(slot, 0xFFFF);
        espAttrSet(slot, 0x1000);
        espColorSet(slot, 0xFF, 0xFF, 0xFF);
        espDispOff(slot);
    } else {
        n = 0;
        if (D_800D20EC_main & 8) {
            SLE_ADD(0x200004, 0);
            n = 1;
        }
        if (D_800D20EC_main & 1) {
            SLE_ADD(0x200001, n);
            n++;
        }
        if (D_800D20EC_main & 2) {
            SLE_ADD(0x200002, n);
            n++;
        }
        if (D_800D20EC_main & 4) {
            SLE_ADD(0x200003, n);
            n++;
        }
    }
    for (i = 0; i < n; i++) {
        espDispOn(D_80105F48_slerror[i]);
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
        espDispOff(D_80105F48_slerror[i]);
    }
    for (i = 0; i < n; i++) {
        espKill(D_80105F48_slerror[i]);
        HuSprKill(D_80105F40_slerror[i]);
    }
    HuWinAllKill();
    omOvlGotoEx(0x58, 0, 0x81);
    omOvlKill();
    HuPrcVSleep();
}

void func_80105E9C_slerror(void) {
    omInitObjMan(0xA, 0xA);
    omSysObjInit();
    omAddPrcObj(func_801059D0_slerror, 0x1005, 0, 0);
}

void func_80105EDC_slerror(void) {
    omInitObjMan(10, 10);
    omSysObjInit();
    omAddPrcObj(func_801059D0_slerror, 0x1005, 0, 0);
}
