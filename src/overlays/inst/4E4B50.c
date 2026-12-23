#include "common.h"
extern s8 inst_turnStart;
extern s8 inst_turnDone;
extern s8 inst_titleStart;
typedef struct {
    /* 0x00 */ s16 window;
    /* 0x02 */ s16 rulesSprites[3];
    /* 0x08 */ s16 practiceSprites[2];
    /* 0x0C */ s16 pageMark;
} InstWindowInfo;

extern InstWindowInfo inst_window;
extern s8 inst_skipIntro;
extern s32 inst_windowOpen;
extern void (*inst_iconsFunc)(void);
void inst_IconsStartTurn(omObjData *obj);
typedef struct InstSpriteTable {
    /* 0x00 */ s16 index;
    /* 0x02 */ char unk02[0x16];
    /* 0x18 */ s16 groups[0x20];
    /* 0x58 */ f32 x;
    /* 0x5C */ f32 y;
} InstSpriteTable;
extern InstSpriteTable inst_titleText;
extern void (*inst_windowFunc)();
void inst_TitleSlideIn(void);
extern InstSpriteTable inst_practiceText;
u16 inst_ButtonsPressedGet(s32);
void inst_RulesShow(void);
void inst_UpdatePages(void);
extern s8 inst_starting;

typedef struct InstModelGroup {
    /* 0x00 */ s16 *playerHooks;
    /* 0x04 */ s16 *itemHooks;
} InstModelGroup;

extern s8 inst_minigameType;
extern InstModelGroup inst_hookLists[];

typedef struct InstPageInfo {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ s16 page1Mes;
    /* 0x0A */ s16 page2Mes;
    /* 0x0C */ s16 page3Mes;
    /* 0x0E */ s16 page4Mes;
    /* 0x10 */ s16 page5Mes;
    /* 0x12 */ s16 lastPageMes;
} InstPageInfo;

typedef struct InstWindowObj {
    /* 0x00 */ char unk00[0x29];
    /* 0x29 */ u8 unk29;
} InstWindowObj;

extern omObjData *inst_windowObj;
extern InstPageInfo *inst_pageInfo;
extern InstPageInfo minigameInfoTbl[];
extern u16 inst_titleSprites[2];
extern u16 inst_coinDigitSprites[3];
extern const s32 inst_coinDigitX[];
extern u16 D_800CC698_main;
extern s32 inst_pageMes;
extern s8 inst_hostType;
extern s8 inst_minigameNo;
extern s8 inst_pageState;
void inst_TitleCreate(s32 mes, s16 x, s16 y);
void inst_PracticeLabelCreate(void);
void inst_PracticeLabelHide(void);
void inst_WindowPlayersSet(void);
void inst_WindowDestroy(void);
void inst_WindowWaitTitle(void);
InstWindowObj *HuWinGet(s16 window);
void espAnimFrameSet(u16, u16, u16);

extern s32 inst_titleFrame;
extern s32 inst_titleY;

s32 HuWinStyledDispOn(s16);

// Process: create the title, the text window and the labels, then run the window function.
void inst_WindowProc(void) {
    omObjData *obj;
    s32 digits[3];
    s32 coins;
    s32 sprite;
    s32 i;

    obj = omAddObj(0x14, 5, 0, -1, NULL);
    inst_windowObj = obj;
    inst_pageInfo = &minigameInfoTbl[inst_minigameNo];
    inst_titleSprites[0] = InitEspriteSlot(espFileLoad(0x170008), 0, 1);
    espAttrSet(inst_titleSprites[0], 0x1000);
    espTPLvlSet(inst_titleSprites[0], 0xFF);
    espPosSet(inst_titleSprites[0], 0xA0, -0x64);
    inst_TitleCreate(inst_minigameNo + 0x4700, 0xA0, -0x64);
    inst_PracticeLabelCreate();
    inst_PracticeLabelHide();
    if (inst_minigameType == 3) {
        inst_titleSprites[1] = InitEspriteSlot(espFileLoad(0x17000E), 0, 1);
        espAttrSet(inst_titleSprites[1], 0x1000);
        espTPLvlSet(inst_titleSprites[1], 0xFF);
        espPosSet(inst_titleSprites[1], 0xA0, -0x4E);
        coins = D_800CC698_main;
        sprite = espFileLoad(0x1300CF);
        if (coins > 999) {
            coins = 999;
        } else if (coins < 0) {
            coins = 0;
        }
        digits[0] = coins / 100 % 10;
        digits[1] = coins / 10 % 10;
        digits[2] = coins % 10;
        for (i = 0; i < 3; i++) {
            inst_coinDigitSprites[i] = InitEspriteSlot(sprite, 0, 0);
            espPosSet(inst_coinDigitSprites[i], inst_coinDigitX[i], -0x4E);
            espAnimFrameSet(inst_coinDigitSprites[i], digits[i], 0);
        }
    }
    inst_window.window = HuWinStyledCreate(0x48, 0xBC, 7);
    HuWinMesPalSet(inst_window.window, 2, 0, 0xFF, 0xFF);
    HuWinMesPalSet(inst_window.window, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(inst_window.window, 6, 0xFF, 0xFF, 0x40);
    HuWinGet(inst_window.window)->unk29 = 1;
    inst_WindowPlayersSet();
    inst_window.rulesSprites[0] = HuWinSprAdd(inst_window.window, 0x17000B, 0x3C, -0x21, 0);
    inst_window.rulesSprites[1] = HuWinSprAdd(inst_window.window, 0x170009, 0x94, -0x21, 0);
    inst_window.rulesSprites[2] = HuWinSprAdd(inst_window.window, 0x17000A, 0xC8, -0x21, 0);
    inst_window.practiceSprites[0] = HuWinSprAdd(inst_window.window, 0x17000D, 0x3C, -0x21, 0);
    inst_window.practiceSprites[1] = HuWinSprAdd(inst_window.window, 0x17000F, 0xC8, -0x21, 0);
    inst_window.pageMark = HuWinSprAdd(inst_window.window, 0x17000C, 0x26, -0x21, 0);
    inst_pageState = 0;
    inst_pageMes = inst_pageInfo->page1Mes;
    if (inst_minigameType == 4 && inst_hostType != 2) {
        inst_pageMes++;
    }
    HuWinMesSet(inst_window.window, inst_pageMes, -1, -1);
    omPrcSetDestructor(NULL, inst_WindowDestroy);
    inst_windowFunc = inst_WindowWaitTitle;
    while (TRUE) {
        inst_windowFunc(obj);
        HuPrcVSleep();
    }
}

// Wait until the title may appear.
void inst_WindowWaitTitle(void) {
    if (inst_skipIntro == 1) {
        inst_titleStart = 1;
    }
    if (inst_titleStart == 1) {
        inst_windowFunc = inst_TitleSlideIn;
    }
}

// Do nothing.
void inst_WindowIdle(void) {
}

// Slide the title down, then show the rules.
void inst_TitleSlideIn(void) {
    s32 i;
    s32 value;

    if (inst_skipIntro == 0) {
        espPosSet(inst_titleSprites[0], 0xA0, inst_titleY);
        inst_TitleMove(0xA0, (s16)inst_titleY);
        if (inst_minigameType == 3) {
            espPosSet(inst_titleSprites[1], 0xA0, inst_titleY + 0x16);
            for (i = 0; i < 3; i++) {
                espPosSet(inst_coinDigitSprites[i], inst_coinDigitX[i], inst_titleY + 0x16);
            }
        }
        value = inst_titleFrame;
        value++;
        inst_titleFrame = value;
        inst_titleY = sindf(value * 6) * 96.0f + -64.0f;
        if (inst_titleFrame >= 15) {
            inst_titleFrame = 0;
            inst_titleY = -0x40;
            espPosSet(inst_titleSprites[0], 0xA0, 0x20);
            inst_TitleMove(0xA0, 0x20);
            if (inst_minigameType == 3) {
                espPosSet(inst_titleSprites[1], 0xA0, 0x36);
                for (i = 0; i < 3; i++) {
                    espPosSet(inst_coinDigitSprites[i], inst_coinDigitX[i], 0x36);
                }
            }
            inst_RulesShow();
            inst_windowFunc = inst_UpdatePages;
        }
    } else {
        espPosSet(inst_titleSprites[0], 0xA0, 0x20);
        inst_TitleMove(0xA0, 0x20);
        if (inst_minigameType == 3) {
            espPosSet(inst_titleSprites[1], 0xA0, 0x36);
            for (i = 0; i < 3; i++) {
                espPosSet(inst_coinDigitSprites[i], inst_coinDigitX[i], 0x36);
            }
        }
        HuWinStyledDispOn(inst_window.window);
        value = 1;
        inst_windowOpen = value;
        inst_RulesShow();
        inst_windowFunc = inst_UpdatePages;
    }
}

const s32 inst_coinDigitX[] = { 95, 105, 115 };

const s16 inst_practiceMesUsualAndItem[2][3] = { { 0x3900, 0x3901, 0x3902 }, { 0x3908, 0x3909, 0x390A } };

const s16 inst_practiceMesDuelAndBattle[2][3] = { { 0x3910, 0x3912, 0x3914 }, { 0x390C, 0x390D, 0x390E } };

const s16 inst_practiceMesShort[] = { 14596, 14597, 14598, 0 };

const s16 inst_practiceMesType8AndNo70[2][3] = { { 0x3803, 0x3804, 0x3805 }, { 0x380A, 0x380B, 0x380C } };

const s16 inst_practiceMesType7[] = { 14353, 14354, 14355, 0 };

void inst_PageMarkSet(u8 page);
void inst_PracticeShow(void);
void inst_PracticeTalk(void);

// A turns to the next page of the rules; R switches to the practice talk.
void inst_UpdatePages(void) {
    if (inst_starting == 1) {
        return;
    }
    if (inst_ButtonsPressedGet(0x10) != 0) {
        inst_PracticeShow();
        inst_windowFunc = inst_PracticeTalk;
        return;
    }
    switch (inst_pageState) {
        case 0:
            if (inst_ButtonsPressedGet(1) != 0) {
                inst_pageMes = inst_pageInfo->page2Mes;
                if (inst_pageInfo->page3Mes < 0) {
                    inst_PageMarkSet(1);
                    inst_pageState = 1;
                } else {
                    inst_PageMarkSet(3);
                    inst_pageState = 3;
                }
                HuWinMesSet(inst_window.window, inst_pageMes, -1, -1);
            }
            break;
        case 1:
            if (inst_ButtonsPressedGet(1) != 0) {
                inst_pageMes = inst_pageInfo->lastPageMes;
                if (inst_minigameType == 4 && inst_hostType != 2) {
                    inst_pageMes++;
                }
                HuWinMesSet(inst_window.window, inst_pageMes, -1, -1);
                inst_PageMarkSet(2);
                inst_pageState = 2;
            }
            break;
        case 3:
            if (inst_ButtonsPressedGet(1) != 0) {
                if (inst_pageInfo->page3Mes < 0) {
                    inst_pageMes = inst_pageInfo->lastPageMes;
                    if (inst_minigameType == 4 && inst_hostType != 2) {
                        inst_pageMes++;
                    }
                    inst_PageMarkSet(2);
                    inst_pageState = 2;
                } else {
                    inst_pageMes = inst_pageInfo->page3Mes;
                    inst_PageMarkSet(4);
                    inst_pageState = 4;
                }
                HuWinMesSet(inst_window.window, inst_pageMes, -1, -1);
            }
            break;
        case 4:
            if (inst_ButtonsPressedGet(1) != 0) {
                if (inst_pageInfo->page4Mes < 0) {
                    inst_pageMes = inst_pageInfo->lastPageMes;
                    if (inst_minigameType == 4 && inst_hostType != 2) {
                        inst_pageMes++;
                    }
                    inst_PageMarkSet(2);
                    inst_pageState = 2;
                } else {
                    inst_pageMes = inst_pageInfo->page4Mes;
                    inst_PageMarkSet(6);
                    inst_pageState = 6;
                }
                HuWinMesSet(inst_window.window, inst_pageMes, -1, -1);
            }
            break;
        case 6:
            if (inst_ButtonsPressedGet(1) != 0) {
                if (inst_pageInfo->page5Mes < 0) {
                    inst_pageMes = inst_pageInfo->lastPageMes;
                    if (inst_minigameType == 4 && inst_hostType != 2) {
                        inst_pageMes++;
                    }
                    inst_PageMarkSet(2);
                    inst_pageState = 2;
                } else {
                    inst_pageMes = inst_pageInfo->page5Mes;
                    inst_PageMarkSet(7);
                    inst_pageState = 7;
                }
                HuWinMesSet(inst_window.window, inst_pageMes, -1, -1);
            }
            break;
        case 7:
            if (inst_ButtonsPressedGet(1) != 0) {
                inst_pageMes = inst_pageInfo->lastPageMes;
                inst_PageMarkSet(2);
                inst_pageState = 2;
                if (inst_minigameType == 4 && inst_hostType != 2) {
                    inst_pageMes++;
                }
                HuWinMesSet(inst_window.window, inst_pageMes, -1, -1);
            }
            break;
        case 2:
            if (inst_ButtonsPressedGet(1) != 0) {
                inst_pageMes = inst_pageInfo->page1Mes;
                if (inst_minigameType == 4 && inst_hostType != 2) {
                    inst_pageMes++;
                }
                HuWinMesSet(inst_window.window, inst_pageMes, -1, -1);
                inst_PageMarkSet(0);
                inst_pageState = 0;
            }
            break;
    }
}

// R goes back from the practice talk to the rules. Returns 1 if it did.
s32 inst_PracticeCancelCheck(void) {
    s32 result = 0;

    if (inst_ButtonsPressedGet(0x10) != 0 && inst_starting != 1) {
        inst_RulesShow();
        result = 1;
        inst_windowFunc = inst_UpdatePages;
    }
    HuPrcVSleep();
    return result;
}

extern s8 inst_practiceConfirmed;
extern const s16 inst_practiceMesUsualAndItem[2][3];
extern const s16 inst_practiceMesDuelAndBattle[2][3];
extern const s16 inst_practiceMesShort[];
extern const s16 inst_practiceMesType8AndNo70[2][3];
extern const s16 inst_practiceMesType7[];

// Show the practice messages; pressing A at the end starts practice.
void inst_PracticeTalk(void) {
    s32 mes;
    s8 i;

    if (inst_starting == 1) {
        return;
    }
    for (i = 0; i < 3; i++) {
        switch (inst_minigameNo) {
            case 8:
            case 16:
            case 27:
                mes = inst_practiceMesShort[i];
                break;
            default:
                switch (inst_minigameType) {
                    case 5:
                        mes = inst_practiceMesUsualAndItem[1][i];
                        break;
                    case 4:
                        mes = inst_practiceMesDuelAndBattle[0][i];
                        mes += (inst_hostType != 2);
                        break;
                    case 3:
                        mes = inst_practiceMesDuelAndBattle[1][i];
                        break;
                    case 7:
                        if (inst_minigameNo == 70) {
                            mes = inst_practiceMesType8AndNo70[1][i];
                        } else {
                            mes = inst_practiceMesType7[i];
                        }
                        break;
                    case 8:
                        mes = inst_practiceMesType8AndNo70[0][i];
                        break;
                    case 0:
                    case 1:
                    case 2:
                    case 6:
                    default:
                        mes = inst_practiceMesUsualAndItem[0][i];
                        break;
                }
                break;
        }
        HuWinMesSet(inst_window.window, mes, -1, -1);
        while (HuWinStatGet(inst_window.window) != 0) {
            if (inst_PracticeCancelCheck() != 0) {
                return;
            }
        }
    }
    mes = inst_pageInfo->lastPageMes;
    if (inst_minigameType == 4) {
        mes += (inst_hostType != 2);
    }
    HuWinMesSet(inst_window.window, mes, -1, -1);
    while (HuWinStatGet(inst_window.window) != 0) {
        if (inst_PracticeCancelCheck() != 0) {
            return;
        }
    }
    while (inst_ButtonsPressedGet(0x8000) == 0) {
        if (inst_PracticeCancelCheck() != 0) {
            return;
        }
    }
    inst_practiceConfirmed = 1;
    inst_windowFunc = inst_WindowIdle;
}

// Open the text window.
void inst_OpenWindow(void) {
    if (inst_skipIntro == 0) {
        HuAudFXPlay(0x11D);
        HuWinStyledOpen(inst_window.window, 0);
        inst_windowOpen = 1;
    }
}

// Close the text window. Nothing in this overlay calls it.
void inst_CloseWindow(void) {
    HuWinStyledClose(inst_window.window, 1);
}

// Close the message display.
void inst_WindowDestroy(void) {
    GMesClose();
}

// Let the title appear.
void inst_SetTitleStart(void) {
    inst_titleStart = 1;
}

extern s8 inst_playerOrder[7];

// Buttons pressed by the human players who control this screen, limited to a mask.
u16 inst_ButtonsPressedGet(s32 mask) {
    u16 ret = 0;
    s8 i;

    switch (inst_minigameType) {
        case 5:
        case 6:
        case 7:
        case 8:
            if (!(GwPlayer[inst_playerOrder[0]].stat & 1)) {
                ret = D_800D5558_main[GwPlayer[inst_playerOrder[0]].pad] & mask;
            }
            break;
        case 4:
            for (i = 0; i < 2; i++) {
                if (!(GwPlayer[inst_playerOrder[i]].stat & 1)) {
                    ret = D_800D5558_main[GwPlayer[inst_playerOrder[i]].pad] & mask;
                    if (ret != 0) {
                        break;
                    }
                }
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        default:
            for (i = 0; i < 4; i++) {
                if (!(GwPlayer[inst_playerOrder[i]].stat & 1)) {
                    ret = D_800D5558_main[GwPlayer[inst_playerOrder[i]].pad] & mask;
                    if (ret != 0) {
                        break;
                    }
                }
            }
            break;
    }
    return ret;
}

// Returns non-zero when the game should start: Start was pressed, or nobody can press it.
u16 inst_StartPressedCheck(u16 mask, s16 timer) {
    u8 found = 0;
    u16 ret = 0;
    s8 i = 0;

    switch (inst_minigameType) {
        case 5:
        case 6:
        case 7:
        case 8:
            found = GwPlayer[inst_playerOrder[0]].stat & 1;
            break;
        case 4:
            if ((GwPlayer[inst_playerOrder[0]].stat & 1) && (GwPlayer[inst_playerOrder[1]].stat & 1)) {
                found = 1;
            }
            break;
    }
    for (i = 0; i < 4; i++) {
        if (!(GwPlayer[i].stat & 1)) {
            break;
        }
    }
    if ((i < 4) & !found) {
        ret = inst_ButtonsPressedGet(mask);
    } else if (timer == 0) {
        ret = 1;
    }
    return ret;
}

// Show the mark for the current page.
void inst_PageMarkSet(u8 page) {
    TextWindow *window = &D_800CC69C_main[inst_window.window];

    HuSprResSet(window->unk_6C, inst_window.pageMark, window->unk_6E[inst_window.pageMark], page);
}

// Set the character names in the window and who may control it.
void inst_WindowPlayersSet(void) {
    s32 mask;
    s8 i;

    for (i = 0; i < 4; i++) {
        HuWinInsertMesSet(inst_window.window, GwPlayer[inst_playerOrder[i]].chr + 0x1C00, i);
    }
    mask = 0;
    switch (inst_minigameType) {
        case 5:
        case 6:
        case 7:
        case 8:
            mask |= 1 << GwPlayer[inst_playerOrder[0]].pad;
            break;
        case 4:
            for (i = 0; i < 2; i++) {
                if (!(GwPlayer[inst_playerOrder[i]].stat & 1)) {
                    mask |= 1 << GwPlayer[inst_playerOrder[i]].pad;
                }
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        default:
            for (i = 0; i < 4; i++) {
                if (!(GwPlayer[inst_playerOrder[i]].stat & 1)) {
                    mask |= 1 << GwPlayer[inst_playerOrder[i]].pad;
                }
            }
            break;
    }
    HuWinPadMaskSet(inst_window.window, mask);
}

s16 GMesStrCreate(void *gMes, const char *arg1, u8 arg2, s16 arg3, s16 arg4);

// Create the minigame's name.
void inst_TitleCreate(s32 mes, s16 x, s16 y) {
    char *str = HuStrRead(mes);

    inst_titleText.index = -1;
    inst_titleText.index = GMesStrCreate((u8 *)&inst_titleText - 8, str + 1, 0, -1, -1);
    inst_titleText.x = x;
    inst_titleText.y = y;
    HuSprPosSet(inst_titleText.groups[inst_titleText.index], 0, inst_titleText.x, inst_titleText.y);
    HuStrFree(str);
}

// Move the name.
void inst_TitleMove(s16 x, s16 y) {
    HuSprPosSet(inst_titleText.groups[inst_titleText.index], 0, x, y);
}

extern u8 inst_practiceGmes[];

// Create the PRACTICE label.
void inst_PracticeLabelCreate(void) {
    inst_practiceText.index = GMesStrCreate(inst_practiceGmes, "PRACTICE", 0, -1, -1);
    inst_practiceText.x = 216.0f;
    inst_practiceText.y = 90.0f;
    HuSprPosSet(inst_practiceText.groups[inst_practiceText.index], 0, 216, 90);
}

// Show the PRACTICE label.
void inst_PracticeLabelShow(void) {
    inst_practiceText.x = 216.0f;
    inst_practiceText.y = 90.0f;
    HuSprPosSet(inst_practiceText.groups[inst_practiceText.index], 0, 216, 90);
}

// Move the PRACTICE label off the screen.
void inst_PracticeLabelHide(void) {
    inst_practiceText.x = 512.0f;
    inst_practiceText.y = 512.0f;
    HuSprPosSet(inst_practiceText.groups[inst_practiceText.index], 0, 512, 512);
}

extern s8 inst_practiceChosen;

// Show the first page of the rules.
void inst_RulesShow(void) {
    TextWindow *window = &D_800CC69C_main[inst_window.window];
    s8 i;

    if (inst_starting != 1) {
        inst_PracticeLabelHide();
        HuSprAttrReset(window->unk_6C, inst_window.pageMark, 0x8000);
        for (i = 0; i < 3; i++) {
            if (i != 1) {
                HuSprAttrReset(window->unk_6C, inst_window.rulesSprites[i], 0x8000);
            }
        }
        for (i = 0; i < 2; i++) {
            HuSprAttrSet(window->unk_6C, inst_window.practiceSprites[i], 0x8000);
        }
        inst_pageMes = inst_pageInfo->page1Mes;
        if (inst_minigameType == 4 && inst_hostType != 2) {
            inst_pageMes++;
        }
        HuWinMesSet(inst_window.window, inst_pageMes, -1, -1);
        inst_PageMarkSet(0);
        inst_pageState = 0;
        inst_practiceChosen = 0;
    }
}


// Show the practice label and first practice message, and choose practice.
void inst_PracticeShow(void) {
    TextWindow *window = &D_800CC69C_main[inst_window.window];
    s32 mes;
    s8 i;

    if (inst_starting != 1) {
        inst_PracticeLabelShow();
        for (i = 0; i < 2; i++) {
            HuSprAttrReset(window->unk_6C, inst_window.practiceSprites[i], 0x8000);
        }
        HuSprAttrSet(window->unk_6C, inst_window.pageMark, 0x8000);
        for (i = 0; i < 3; i++) {
            if (i != 1) {
                HuSprAttrSet(window->unk_6C, inst_window.rulesSprites[i], 0x8000);
            }
        }
        switch (inst_minigameNo) {
            case 8:
            case 16:
            case 27:
                mes = inst_practiceMesShort[0];
                break;
            default:
                switch (inst_minigameType) {
                    case 5:
                        mes = inst_practiceMesUsualAndItem[1][0];
                        break;
                    case 4:
                        mes = inst_practiceMesDuelAndBattle[0][0];
                        mes += (inst_hostType != 2);
                        break;
                    case 3:
                        mes = inst_practiceMesDuelAndBattle[1][0];
                        break;
                    case 7:
                        if (inst_minigameNo == 70) {
                            mes = inst_practiceMesType8AndNo70[1][0];
                        } else {
                            mes = inst_practiceMesType7[0];
                        }
                        break;
                    case 8:
                        mes = inst_practiceMesType8AndNo70[0][0];
                        break;
                    case 0:
                    case 1:
                    case 2:
                    case 6:
                    default:
                        mes = inst_practiceMesUsualAndItem[0][0];
                        break;
                }
                break;
        }
        HuWinMesSet(inst_window.window, mes, -1, -1);
        inst_practiceChosen = 1;
    }
}
