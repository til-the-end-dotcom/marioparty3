#include "common.h"
#include "boot.h"

/* .bss */

/* .data */
s32 boot_SkippableF = 0;
s32 boot_SkipF = 0;

// Starts the logo screens. On the second entry the Start button can skip them.
void Boot_Init(void) {
    Hu3DCamInit(1);
    omInitObjMan(0x10, 4);
    D_800D6A58_main = 1;

    if (boot_SkippableF == 0) {
        GWContErrorSet();
        boot_LogoProcess = omAddPrcObj(Boot_LogoProc, 0xA, 0, 0);
        omAddObj(0x3E8, 0, 0, -1, Boot_ExitCheck);
    } else {
        boot_LogoProcess = omAddPrcObj(Boot_LogoProc, 0xA, 0, 0);
        omAddObj(0x3E8, 0, 0, -1, Boot_ExitCheck);
        omAddObj(0xA, 0, 0, -1, Boot_SkipCheck);
    }
}

// Entry 0: first boot.
void Boot_Entry0(void) {
    boot_SkippableF = 0;
    Boot_Init();
}

// Entry 1: the logos are shown again and can be skipped.
void Boot_Entry1(void) {
    boot_SkippableF = 1;
    Boot_Init();
}

// Starts fading out once the logos are done or were skipped.
void Boot_ExitCheck(omObjData *arg0) {
    if (((D_800D530C_main != 0) || (boot_SkipF != 0)) && (WipeStatGet() == 0)) {
        WipeColorSet(0, 0, 0U);
        WipeCreateOut(0xB, 9);
        arg0->func = &Boot_ExitWait;

        if ((D_800D530C_main != 0) && (WipeStatGet() == 0)) {
            WipeColorSet(0, 0, 0U);
            WipeCreateOut(0xB, 9);
            arg0->func = &Boot_ExitWait;
        }
    }
}

// Goes to the opening when the fade has finished.
void Boot_ExitWait(omObjData *arg0) {
    if (WipeStatGet() == 0) {
        HuWinAllKill();
        if (boot_SkippableF != 0) {
            omOvlGotoEx(opening, 2, 0x92);
            return;
        }
        omOvlCallEx(opening, 2, 0x92);
        omOvlHisChg(1, opening, 2, 0x92);
    }
}

// Records a Start press on the first controller.
void Boot_SkipCheck(omObjData *arg0) {
    s32 temp_v0;

    if (WipeStatGet() == 0) {
        temp_v0 = GWContErrorGet();
        if ((temp_v0 == 1) && (CheckControllerRead(0) != 0) && (D_800D5558_main[0] & 0x1000)) {
            boot_SkipF = temp_v0;
        }
    }
}

// Process: shows the three logo pictures one after another.
void Boot_LogoProc(void) {
    u16 temp_v0;
    u16 temp_v0_3;
    u16 temp_s0_3;
    u16 temp_v0_2;
    u16 temp_v0_4;

    temp_v0 = espFileLoad(0x00110000);
    temp_v0_2 = InitEspriteSlot(temp_v0, 0, 1);
    espPosSet(temp_v0_2, 0xA0, 0x78);
    espDispOn(temp_v0_2);
    espPriSet(temp_v0_2, 0xFFFF);
    WipeCreateIn(0xB, 30);

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    HuPrcSleep(37);
    WipeCreateOut(0xB, 9);

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    espKill(temp_v0_2);
    HuSprKill(temp_v0);
    HuPrcSleep(9);
    temp_v0_3 = espFileLoad(0x00110001);
    temp_v0_4 = InitEspriteSlot(temp_v0_3, 0, 1);
    espPosSet(temp_v0_4, 0xA0, 0x78);
    espDispOn(temp_v0_4);
    espPriSet(temp_v0_4, 0xFFFF);
    WipeCreateIn(0xB, 9);

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    HuPrcSleep(37);
    WipeCreateOut(0xB, 9);

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    espKill(temp_v0_4);
    HuSprKill(temp_v0_3);
    HuPrcSleep(9);
    temp_s0_3 = InitEspriteSlot(espFileLoad(0x110002), 0, 1);
    espPosSet(temp_s0_3, 0xA0, 0x78);
    espDispOn(temp_s0_3);
    espPriSet(temp_s0_3, 0xFFFF);
    WipeCreateIn(0xB, 9);

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    HuPrcSleep(37);
    D_800D530C_main = 1;

    while (1) {
        HuPrcVSleep();
    }
}
