#include "common.h"
#include "selMenu2.h"
extern u16 selMenu2_TextColors[][2];
extern char selMenu2_SetupTitle[];
extern char selMenu2_BoardFmt[];
extern char *selMenu2_LevelNames[];
extern char *selMenu2_ControlNames[];
extern s16 selMenu2_SetupRow;
extern s16 selMenu2_SetupPlayer;
extern s16 selMenu2_SetupEditF;
extern u16 selMenu2_CursorSlot2;
extern u8 selMenu2_Input[];

void selMenu2_UpdateCharSelect(omObjData *object);

extern Selmenu2Se selMenu2_SoundTbl[];

extern GW_PLAYER selMenu2_PlayerSetup[];

extern s32 fontcolor;

extern Selmenu2Game selMenu2_GameTbl[];
extern s16 selMenu2_Category;
extern s16 selMenu2_CursorSlot;

extern s16 D_800A12B0_main;
extern s16 selMenu2_CharModels[];
extern s16 selMenu2_IdleMotions[];
extern s16 selMenu2_ReadyMotions[];
extern u8 selMenu2_CharSelectF;
extern s32 D_800A178C_main[][6];
extern s16 selMenu2_BackSprId;
extern s16 selMenu2_CursorSprId;
extern s16 selMenu2_SparkleSprId;
extern s16 selMenu2_SparkleSlots[];
void espFilePaletteScale(s16, f32, f32, f32);
extern s8 selMenu2_PrevStickX[];
extern s8 selMenu2_PrevStickY[];
extern u16 selMenu2_RepeatDir[];
extern u16 selMenu2_RepeatTimer[];
extern u16 selMenu2_RepeatWait[];
void omMakeGroup(s32, s32);
void selMenu2_UpdateInput(void);
void selMenu2_Init(omObjData *obj);
void selMenu2_SetCamera(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
void espTPLvlSet(u16, s16);
void espAttrSet(u16, s32);
void espPriSet(u16, s32);
void espScaleSet(u16, f32, f32);

// Set up the menu: models, sprites and the player settings.
void selMenu2_OverlayMain(void) {
    omObjData *obj;
    GW_PLAYER *p;
    s32 i;
    u16 slot;

    selMenu2_CharSelectF = 0;
    _SetFlag(0x12);
    _ClearFlag(0xD);
    GwSystem.show_minigame_explanations = 0;
    if (D_800A12B0_main < 0x47) {
        for (i = 0; i < 4; i++) {
            GwPlayer[i].coin += GwPlayer[i].gameCoin;
            if (GwPlayer[i].coin >= 1000) {
                GwPlayer[i].coin = 999;
            }
            if (GwPlayer[i].coin < 0) {
                GwPlayer[i].coin = 0;
            }
            GwPlayer[i].gameCoin = 0;
        }
    }
    omInitObjMan(50, 0);
    selMenu2_SetCamera(2300.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x80, 0x80, 0x80);
    HmfLightColorSet(1, 0x60, 0x60, 0x10);
    HmfLightDirSet(1, 100.0f, -100.0f, 100.0f);
    omAddObj(0x7FDA, 0, 0, -1, omOutView);
    omAddObj(0, 0, 0, -1, (void (*)(omObjData *))selMenu2_UpdateInput);
    omAddObj(1, 0, 0, -1, selMenu2_Init);
    omMakeGroup(0, 0x20);
    obj = omAddObj(10, 1, 0x50, -1, NULL);
    for (i = 0; i < 8; i++) {
        selMenu2_CharModels[i] = ModelRead3(D_800A178C_main[i][0] | D_800A178C_main[i][1], 0x69D);
        HmfModelData[selMenu2_CharModels[i]].unk03 |= 2;
        MotionRead(obj, 0, HuCharDataIdGet(i, 0));
        selMenu2_IdleMotions[i] = obj->motion[0];
        MotionRead(obj, 1, HuCharDataIdGet(i, 0x2F));
        selMenu2_ReadyMotions[i] = obj->motion[1];
    }
    omDelObj(obj);
    for (i = 0; i < 4; i++) {
        selMenu2_PrevStickY[i] = 0;
        selMenu2_PrevStickX[i] = 0;
    }
    selMenu2_BackSprId = espFileLoad(0x10020);
    espFilePaletteScale(selMenu2_BackSprId, 0.3f, 0.3f, 0.3f);
    for (i = 0; i < 35; i++) {
        slot = InitEspriteSlot(selMenu2_BackSprId, i % 6, 1);
        espDispOn(slot);
        espPriSet(slot, 0xFFFF);
        espAttrSet(slot, 0x4000);
        espTPLvlSet(slot, 0xFF);
        espPosSet(slot, (i % 7) * 48, (i / 7) * 48);
    }
    selMenu2_CursorSprId = espFileLoad(10);
    selMenu2_CursorSlot2 = InitEspriteSlot(selMenu2_CursorSprId, 0, 1);
    espDispOn(selMenu2_CursorSlot2);
    espPosSet(selMenu2_CursorSlot2, 0x80, 0x80);
    espScaleSet(selMenu2_CursorSlot2, 0.25f, 0.25f);
    for (i = 0; i < 40; i++) {
        selMenu2_SparkleSlots[i] = -1;
    }
    selMenu2_SparkleSprId = espFileLoad(12);
    for (i = 0; i < 4; i++) {
        selMenu2_RepeatTimer[i] = 0;
        selMenu2_RepeatWait[i] = 0;
        selMenu2_RepeatDir[i] = 0;
    }
    WipeCreateIn(0xFF, 16);
    HuAudSeqPlay((u8)(rand8() % 9));
    for (i = 0; i < 4; i++) {
        p = &GwPlayer[i];
        p->gamePrize = -1;
        p->coinPrize = -1;
        p->stats.prize.hatenaPrize = 0;
        p->stats.prize.redPrize = 0;
        p->stats.prize.bluePrize = 0;
        p->stats.prize.eventPrize = 0;
        p->stats.prize.kupaPrize = 0;
        p->stats.prize.battlePrize = 0;
        p->stats.prize.itemPrize = 0;
        p->stats.prize.bankPrize = 0;
        p->star = 5;
    }
    GwSystem.bank_coins = 0;
}

// Set the view distance, rotation and centre.
void selMenu2_SetCamera(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    omCameraInit(1U);
    CZoom = arg0;
    CRot.x = arg1;
    CRot.y = arg2;
    CRot.z = arg3;
    Center.x = arg4;
    Center.y = arg5;
    Center.z = arg6;
}

extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[4];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];

// Turns buttons and stick into selMenu2_Input, with key repeat.
void selMenu2_UpdateInput(void) {
    s32 i;
    s32 t;
    s8 x;
    s8 y;

    for (i = 0; i < 4; i++) {
        selMenu2_Input[i] = 0;
        if (!CheckControllerRead(i) || WipeStatGet() == 1) {
            continue;
        }
        x = D_800CBB6E_main[i];
        y = D_800D20A1_main[i];
        if (D_800D5558_main[i] & 0x808) {
            selMenu2_Input[i] |= 1;
        }
        if (D_800D5558_main[i] & 0x404) {
            selMenu2_Input[i] |= 2;
        }
        if (D_800D5558_main[i] & 0x202) {
            selMenu2_Input[i] |= 4;
        }
        if (D_800D5558_main[i] & 0x101) {
            selMenu2_Input[i] |= 8;
        }
        if (y < -10) {
            t = selMenu2_PrevStickY[i];
            if (t < 0) {
                t = -t;
            }
            if (t < 10) {
                selMenu2_Input[i] |= 2;
            }
        }
        if (y > 10) {
            t = selMenu2_PrevStickY[i];
            if (t < 0) {
                t = -t;
            }
            if (t < 10) {
                selMenu2_Input[i] |= 1;
            }
        }
        if (x < -10) {
            t = selMenu2_PrevStickX[i];
            if (t < 0) {
                t = -t;
            }
            if (t < 10) {
                selMenu2_Input[i] |= 4;
            }
        }
        if (x > 10) {
            t = selMenu2_PrevStickX[i];
            if (t < 0) {
                t = -t;
            }
            if (t < 10) {
                selMenu2_Input[i] |= 8;
            }
        }
        selMenu2_PrevStickX[i] = x;
        selMenu2_PrevStickY[i] = y;
        if (D_800D5558_main[i] & 0x2000) {
            selMenu2_Input[i] |= 0x40;
        }
        if ((D_800CDA7C_main[i] & 0x808) || y > 10) {
            if (selMenu2_RepeatDir[i] & 1) {
                selMenu2_RepeatTimer[i]++;
                if (selMenu2_RepeatTimer[i] >= 16) {
                    selMenu2_RepeatTimer[i] = 15;
                }
            } else {
                selMenu2_RepeatTimer[i] = 0;
            }
            if (selMenu2_RepeatDir[i] != 1) {
                selMenu2_RepeatWait[i] = 0;
                selMenu2_RepeatTimer[i] = 0;
            }
            selMenu2_RepeatDir[i] = 1;
            if (selMenu2_RepeatTimer[i] == 15) {
                if (selMenu2_RepeatWait[i] == 0) {
                    selMenu2_Input[i] |= 1;
                    selMenu2_RepeatWait[i] = 2;
                } else {
                    selMenu2_RepeatWait[i]--;
                }
            }
        } else if ((D_800CDA7C_main[i] & 0x404) || y < -10) {
            if (selMenu2_RepeatDir[i] & 2) {
                selMenu2_RepeatTimer[i]++;
                if (selMenu2_RepeatTimer[i] >= 16) {
                    selMenu2_RepeatTimer[i] = 15;
                }
            } else {
                selMenu2_RepeatTimer[i] = 0;
            }
            if (selMenu2_RepeatDir[i] != 2) {
                selMenu2_RepeatWait[i] = 0;
                selMenu2_RepeatTimer[i] = 0;
            }
            selMenu2_RepeatDir[i] = 2;
            if (selMenu2_RepeatTimer[i] == 15) {
                if (selMenu2_RepeatWait[i] == 0) {
                    selMenu2_Input[i] |= 2;
                    selMenu2_RepeatWait[i] = 2;
                } else {
                    selMenu2_RepeatWait[i]--;
                }
            }
        } else if ((D_800CDA7C_main[i] & 0x202) || x < -10) {
            if (selMenu2_RepeatDir[i] & 4) {
                selMenu2_RepeatTimer[i]++;
                if (selMenu2_RepeatTimer[i] >= 16) {
                    selMenu2_RepeatTimer[i] = 15;
                }
            } else {
                selMenu2_RepeatTimer[i] = 0;
            }
            if (selMenu2_RepeatDir[i] != 4) {
                selMenu2_RepeatWait[i] = 0;
                selMenu2_RepeatTimer[i] = 0;
            }
            selMenu2_RepeatDir[i] = 4;
            if (selMenu2_RepeatTimer[i] == 15) {
                if (selMenu2_RepeatWait[i] == 0) {
                    selMenu2_Input[i] |= 4;
                    selMenu2_RepeatWait[i] = 2;
                } else {
                    selMenu2_RepeatWait[i]--;
                }
            }
        } else if ((D_800CDA7C_main[i] & 0x101) || x > 10) {
            if (selMenu2_RepeatDir[i] & 8) {
                selMenu2_RepeatTimer[i]++;
                if (selMenu2_RepeatTimer[i] >= 16) {
                    selMenu2_RepeatTimer[i] = 15;
                }
            } else {
                selMenu2_RepeatTimer[i] = 0;
            }
            if (selMenu2_RepeatDir[i] != 8) {
                selMenu2_RepeatWait[i] = 0;
                selMenu2_RepeatTimer[i] = 0;
            }
            selMenu2_RepeatDir[i] = 8;
            if (selMenu2_RepeatTimer[i] == 15) {
                if (selMenu2_RepeatWait[i] == 0) {
                    selMenu2_Input[i] |= 8;
                    selMenu2_RepeatWait[i] = 2;
                } else {
                    selMenu2_RepeatWait[i]--;
                }
            }
        } else {
            selMenu2_RepeatTimer[i] = 0;
        }
        if (D_800D5558_main[i] & 0x8000) {
            selMenu2_Input[i] |= 0x10;
        }
        if (D_800D5558_main[i] & 0x4000) {
            selMenu2_Input[i] |= 0x20;
        }
        if (D_800D5558_main[i] & 0x1000) {
            selMenu2_Input[i] |= 0x80;
        }
        if ((D_800CDA7C_main[i] & 0x30) == 0x30) {
            omOvlReturnEx(0);
            return;
        }
    }
}

extern u8 selMenu2_CharUsedF[];
extern s16 selMenu2_InitCharNo[4];
extern u8 selMenu2_ReadyF[];
extern f32 selMenu2_CharRotY[];
extern s16 selMenu2_CategoryCursor[8];
extern s32 selMenu2_GameTblMgNo[][4];
void selMenu2_MoveCategory(s32);
void selMenu2_SetDefaultGroups(void);

void selMenu2_UpdateGameList(omObjData *);

// Reset the choices and return to the last game chosen.
void selMenu2_Init(omObjData *obj) {
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++) {
        selMenu2_CharUsedF[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        GwPlayer[i].chr = i;
        selMenu2_InitCharNo[i] = i;
        selMenu2_ReadyF[i] = 0;
        selMenu2_CharRotY[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        if (CheckControllerRead(i)) {
            selMenu2_CharUsedF[i] = 1;
        }
    }
    selMenu2_Category = -1;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            if (selMenu2_GameTbl[i * 10 + j].unk00 != 1) {
                break;
            }
        }
        if (j == 10) {
            selMenu2_CategoryCursor[i] = -1;
        } else {
            selMenu2_CategoryCursor[i] = j;
        }
    }
    selMenu2_MoveCategory(1);
    if (D_800A12B0_main != 999) {
        for (i = 0; i < 80; i++) {
            if (selMenu2_GameTblMgNo[i][0] == D_800A12B0_main) {
                selMenu2_Category = i / 10;
                selMenu2_CursorSlot = i % 10;
                selMenu2_CategoryCursor[selMenu2_Category] = selMenu2_CursorSlot;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        selMenu2_PlayerSetup[i] = GwPlayer[i];
    }
    selMenu2_SetDefaultGroups();
    obj->func = selMenu2_UpdateGameList;
}

extern u8 selMenu2_StartF;
extern char selMenu2_CategoryFmt[];
void selMenu2_UpdatePlayerSetup(omObjData *);
void selMenu2_UpdateTitleAnim(void);
void selMenu2_StartCharSelect(omObjData *);
void selMenu2_PlaySound(u16 index);
void selMenu2_MoveGameCursor(s32 dir);
void selMenu2_DrawShadowText(u16 x, u16 y, char *str, u16 color, u16 shadow);

// Draws the list of games and handles the cursor.
void selMenu2_UpdateGameList(omObjData *obj) {
    Selmenu2Game *game;
    u16 *pal;
    s32 i;
    s32 x;

    rand8();
    game = &selMenu2_GameTbl[selMenu2_Category * 10];
    for (i = 0; i < 10; i++, game++) {
        sprintf(D_800D5218_main, game->name);
        x = strlen(D_800D5218_main);
        x = 0x40;
        pal = selMenu2_GameTbl[selMenu2_Category * 10 + i].unk00 == 0 ? selMenu2_TextColors[0] : selMenu2_TextColors[1];
        if (selMenu2_CursorSlot == i) {
            selMenu2_DrawShadowText(x, (i + 10) * 9, D_800D5218_main, pal[1], pal[0]);
        } else {
            selMenu2_DrawShadowText(x, (i + 10) * 9, D_800D5218_main, pal[0], 0);
        }
    }
    sprintf(D_800D5218_main, selMenu2_CategoryFmt, selMenu2_Category + 1, 8);
    selMenu2_DrawShadowText(0x80, 0x40, D_800D5218_main, 0xF, 7);
    espPosSet(selMenu2_CursorSlot2, 0x3C, (selMenu2_CursorSlot + 11) * 9 - 1);
    for (i = 0; i < 4; i++) {
        if (!CheckControllerRead(i)) {
            continue;
        }
        if ((selMenu2_Input[i] & 0x90) && selMenu2_GameTbl[selMenu2_Category * 10 + selMenu2_CursorSlot].unk00 == 0) {
            if (selMenu2_StartF == 0) {
                omAddObj(2, 0, 0, -1, selMenu2_StartCharSelect);
                selMenu2_StartF = 1;
                espDispOff(selMenu2_CursorSlot2);
                obj->func = selMenu2_UpdateTitleAnim;
                selMenu2_PlaySound(1);
            }
        } else if (selMenu2_Input[i] & 1) {
            selMenu2_MoveGameCursor(-1);
            selMenu2_SetDefaultGroups();
            selMenu2_PlaySound(0);
        } else if (selMenu2_Input[i] & 2) {
            selMenu2_MoveGameCursor(1);
            selMenu2_SetDefaultGroups();
            selMenu2_PlaySound(0);
        } else if (selMenu2_Input[i] & 4) {
            selMenu2_MoveCategory(-1);
            selMenu2_SetDefaultGroups();
            selMenu2_PlaySound(4);
        } else if (selMenu2_Input[i] & 8) {
            selMenu2_MoveCategory(1);
            selMenu2_SetDefaultGroups();
            selMenu2_PlaySound(4);
        } else if (selMenu2_Input[i] & 0x40) {
            selMenu2_SetupRow = 0;
            selMenu2_SetupPlayer = 0;
            selMenu2_SetupEditF = 0;
            obj->func = selMenu2_UpdatePlayerSetup;
        }
    }
}

typedef struct Selmenu2Item {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ char *fmt;
} Selmenu2Item;

extern Selmenu2Item selMenu2_SetupRows[];

void selMenu2_ShuffleGroups(void);
void selMenu2_ShufflePads(void);

// The screen with each player's settings and the board number.
void selMenu2_UpdatePlayerSetup(omObjData *obj) {
    Selmenu2Item *item;
    s32 i;
    s32 j;
    u16 *pal;
    s32 x;
    s32 line;
    s32 y;

    rand8();
    sprintf(D_800D5218_main, selMenu2_SetupTitle);
    selMenu2_DrawShadowText(0x70, 0x40, D_800D5218_main, 0xF, 7);
    for (i = 0; i < 5; i++) {
        item = selMenu2_SetupRows;
        if (i == 4) {
            sprintf(D_800D5218_main, selMenu2_BoardFmt, GwSystem.current_board_index);
            pal = selMenu2_TextColors[0];
            if (selMenu2_SetupPlayer == i) {
                selMenu2_DrawShadowText(0x80, 0x50, D_800D5218_main, pal[1], pal[0]);
            } else {
                selMenu2_DrawShadowText(0x80, 0x50, D_800D5218_main, pal[0], 0);
            }
        } else {
            for (j = 0; j < 6; j++, item++) {
                x = (i % 2) * 144 + 40;
                y = ((i / 2) * 7 + (line = j + 12)) * 8;
                switch (j) {
                    case 0:
                        sprintf(D_800D5218_main, item->fmt, i);
                        break;
                    case 1:
                        sprintf(D_800D5218_main, item->fmt, selMenu2_PlayerSetup[i].pad, selMenu2_LevelNames[selMenu2_PlayerSetup[i].stat & 1]);
                        break;
                    case 2:
                        sprintf(D_800D5218_main, item->fmt, selMenu2_PlayerSetup[i].group);
                        break;
                    case 3:
                        sprintf(D_800D5218_main, item->fmt, selMenu2_ControlNames[selMenu2_PlayerSetup[i].cpu_difficulty]);
                        break;
                    case 4:
                        sprintf(D_800D5218_main, item->fmt, selMenu2_PlayerSetup[i].coin);
                        break;
                    case 5:
                        sprintf(D_800D5218_main, item->fmt, selMenu2_PlayerSetup[i].pad);
                        break;
                }
                switch (selMenu2_SetupEditF) {
                    case 0:
                        if (j == 0) {
                            pal = selMenu2_TextColors[0];
                            if (i == selMenu2_SetupPlayer) {
                                selMenu2_DrawShadowText(x, y, D_800D5218_main, pal[1], pal[0]);
                            } else {
                                selMenu2_DrawShadowText(x, y, D_800D5218_main, pal[0], 0);
                            }
                        } else {
                            pal = selMenu2_TextColors[1];
                            selMenu2_DrawShadowText(x, y, D_800D5218_main, pal[0], 0);
                        }
                        break;
                    case 1:
                        if (i == selMenu2_SetupPlayer) {
                            pal = selMenu2_TextColors[0];
                            if (j == selMenu2_SetupRow) {
                                selMenu2_DrawShadowText(x, y, D_800D5218_main, pal[1], pal[0]);
                            } else {
                                selMenu2_DrawShadowText(x, y, D_800D5218_main, pal[0], 0);
                            }
                        } else {
                            pal = selMenu2_TextColors[1];
                            selMenu2_DrawShadowText(x, y, D_800D5218_main, pal[0], 0);
                        }
                        break;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (CheckControllerRead(i) && (selMenu2_Input[i] & 0x40)) {
            obj->func = selMenu2_UpdateGameList;
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        if (!CheckControllerRead(i)) {
            continue;
        }
        switch (selMenu2_SetupEditF) {
            case 0:
                if (selMenu2_SetupPlayer < 2 && (selMenu2_Input[i] & 1)) {
                    selMenu2_SetupPlayer = 4;
                } else if (selMenu2_SetupPlayer == 4 && (selMenu2_Input[i] & 2)) {
                    selMenu2_SetupPlayer = 0;
                } else if (selMenu2_SetupPlayer == 4 && (selMenu2_Input[i] & 4)) {
                    GwSystem.current_board_index--;
                    if (GwSystem.current_board_index < 0) {
                        GwSystem.current_board_index = 0;
                    }
                } else if (selMenu2_SetupPlayer == 4 && (selMenu2_Input[i] & 8)) {
                    GwSystem.current_board_index++;
                    if (GwSystem.current_board_index > 0) {
                        GwSystem.current_board_index = 0;
                    }
                } else if (selMenu2_SetupPlayer != 4) {
                    if (selMenu2_Input[i] & 0xC) {
                        selMenu2_SetupPlayer ^= 1;
                    } else if (selMenu2_Input[i] & 3) {
                        selMenu2_SetupPlayer ^= 2;
                    }
                    if (selMenu2_Input[i] & 0x20) {
                        obj->func = selMenu2_UpdateGameList;
                        return;
                    }
                    if (selMenu2_Input[i] & 0x10) {
                        selMenu2_SetupEditF = 1;
                        return;
                    }
                    if (selMenu2_Input[i] & 0x80) {
                        selMenu2_ShuffleGroups();
                        selMenu2_ShufflePads();
                    }
                }
                break;
            case 1:
                if (selMenu2_Input[i] & 1) {
                    if (--selMenu2_SetupRow < 0) {
                        selMenu2_SetupRow = 5;
                    }
                } else if (selMenu2_Input[i] & 2) {
                    if (++selMenu2_SetupRow >= 6) {
                        selMenu2_SetupRow = 0;
                    }
                }
                if (selMenu2_Input[i] & 8) {
                    switch (selMenu2_SetupRow) {
                        case 0:
                            break;
                        case 1:
                            selMenu2_PlayerSetup[selMenu2_SetupPlayer].stat ^= 1;
                            break;
                        case 2:
                            if (++selMenu2_PlayerSetup[selMenu2_SetupPlayer].group >= 4) {
                                selMenu2_PlayerSetup[selMenu2_SetupPlayer].group = 0;
                            }
                            break;
                        case 3:
                            if (++selMenu2_PlayerSetup[selMenu2_SetupPlayer].cpu_difficulty >= 4) {
                                selMenu2_PlayerSetup[selMenu2_SetupPlayer].cpu_difficulty = 0;
                            }
                            break;
                        case 4:
                            if (++selMenu2_PlayerSetup[selMenu2_SetupPlayer].coin >= 1000) {
                                selMenu2_PlayerSetup[selMenu2_SetupPlayer].coin = 0;
                            }
                            break;
                        case 5:
                            if (++selMenu2_PlayerSetup[selMenu2_SetupPlayer].pad == 4) {
                                selMenu2_PlayerSetup[selMenu2_SetupPlayer].pad = 0;
                            }
                            break;
                    }
                } else if (selMenu2_Input[i] & 4) {
                    switch (selMenu2_SetupRow) {
                        case 0:
                            break;
                        case 1:
                            selMenu2_PlayerSetup[selMenu2_SetupPlayer].stat ^= 1;
                            break;
                        case 2:
                            if (selMenu2_PlayerSetup[selMenu2_SetupPlayer].group == 0) {
                                selMenu2_PlayerSetup[selMenu2_SetupPlayer].group = 3;
                            } else {
                                selMenu2_PlayerSetup[selMenu2_SetupPlayer].group--;
                            }
                            break;
                        case 3:
                            if (selMenu2_PlayerSetup[selMenu2_SetupPlayer].cpu_difficulty == 0) {
                                selMenu2_PlayerSetup[selMenu2_SetupPlayer].cpu_difficulty = 3;
                            } else {
                                selMenu2_PlayerSetup[selMenu2_SetupPlayer].cpu_difficulty--;
                            }
                            break;
                        case 4:
                            if (--selMenu2_PlayerSetup[selMenu2_SetupPlayer].coin < 0) {
                                selMenu2_PlayerSetup[selMenu2_SetupPlayer].coin = 999;
                            }
                            break;
                        case 5:
                            if (--selMenu2_PlayerSetup[selMenu2_SetupPlayer].pad == 0xFF) {
                                selMenu2_PlayerSetup[selMenu2_SetupPlayer].pad = 3;
                            }
                            break;
                    }
                } else if (selMenu2_Input[i] & 0x30) {
                    selMenu2_SetupEditF = 0;
                    selMenu2_SetupRow = 0;
                    return;
                } else if (selMenu2_Input[i] & 0x80) {
                    switch (selMenu2_SetupRow) {
                        case 2:
                            selMenu2_ShuffleGroups();
                            break;
                        case 5:
                            selMenu2_ShufflePads();
                            break;
                    }
                }
                break;
        }
    }
    if (selMenu2_SetupPlayer != 4) {
        x = (s16)(selMenu2_SetupPlayer % 2) * 144;
        x += 40;
        y = ((selMenu2_SetupPlayer / 2) * 7 + (line = selMenu2_SetupRow + 12) + 1) * 8;
    } else {
        x = 0x80;
        y = 0x58;
    }
    espPosSet(selMenu2_CursorSlot2, x - 4, y);
}

extern s32 selMenu2_TitleRise;
extern u16 selMenu2_TitleRiseLow[];
extern s32 selMenu2_SparkleNum;
extern s32 selMenu2_SparkleWait;
void espSpeedSet(u16, f32);
void espColorSet(u16, s32, s32, s32);
s32 espAttrGet(u16);

// Raises the chosen game's name up the screen, with sparkles.
void selMenu2_UpdateTitleAnim(void) {
    s32 i;
    s32 y;
    u32 x;
    s32 t;
    s32 b;
    s32 a;

    a = 12;
    b = 6;
    do {
        rand8();
    } while (0);
    sprintf(D_800D5218_main, selMenu2_GameTbl[selMenu2_Category * 10 + selMenu2_CursorSlot].name);
    x = (320 - strlen(D_800D5218_main) * 8) / 2;
    y = (selMenu2_CursorSlot + 10) * 9;
    if (y - selMenu2_TitleRise > 48) {
        if (--selMenu2_SparkleWait == 0) {
            selMenu2_SparkleSlots[selMenu2_SparkleNum] = InitEspriteSlot(selMenu2_SparkleSprId, 0, 1);
            espAttrSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 0x4000);
            espPriSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 0x8000);
            espScaleSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 0.75f, 0.75f);
            espSpeedSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 8.0f);
            espPosSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], x, y - selMenu2_TitleRiseLow[0] + b + 8);
            espColorSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 0xFF, 0xFF, 0xBE);
            selMenu2_SparkleNum++;
            selMenu2_SparkleSlots[selMenu2_SparkleNum] = InitEspriteSlot(selMenu2_SparkleSprId, 0, 1);
            espAttrSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 0x4000);
            espPriSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 0x8000);
            espScaleSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 0.75f, 0.75f);
            espSpeedSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 8.0f);
            espPosSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], x + strlen(selMenu2_GameTbl[selMenu2_Category * 10 + selMenu2_CursorSlot].name) * 8, y - selMenu2_TitleRiseLow[0] + b + 8);
            espColorSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 0xFF, 0xFF, 0xBE);
            selMenu2_SparkleNum++;
            selMenu2_SparkleWait = 4;
        }
        selMenu2_TitleRise += 4;
        t = y - selMenu2_TitleRise;
        if (t + a > y) {
            a = t + a - y;
        }
        t = y - selMenu2_TitleRise;
        if (t + b > y) {
            b = t + b - y;
        }
        fontcolor = 9;
        print8(x, y - selMenu2_TitleRiseLow[0] + a, D_800D5218_main);
        fontcolor = 13;
        print8(x, y - selMenu2_TitleRiseLow[0] + b, D_800D5218_main);
    }
    for (i = 0; i < selMenu2_SparkleNum; i++) {
        if (selMenu2_SparkleSlots[i] != -1 && (espAttrGet(selMenu2_SparkleSlots[i]) & 6)) {
            espKill(selMenu2_SparkleSlots[i]);
            selMenu2_SparkleSlots[i] = -1;
        }
    }
    x = (320 - strlen(D_800D5218_main) * 8) / 2;
    fontcolor = 7;
    print8(x + 1, y + 1 - selMenu2_TitleRiseLow[0], D_800D5218_main);
    fontcolor = 15;
    print8(x, y - selMenu2_TitleRiseLow[0], D_800D5218_main);
}

// Switch to the character selection.
void selMenu2_StartCharSelect(omObjData *arg0) {
    arg0->func = selMenu2_UpdateCharSelect;
}

typedef struct Selmenu2MgOvl {
    /* 0x00 */ s32 ovl;
    /* 0x04 */ char unk04[0x10];
} Selmenu2MgOvl;
extern Selmenu2MgOvl minigameInfoTbl[];
extern s16 D_800D1F28_main;
extern char *selMenu2_CharNames[];
extern s16 gNumOfControllers;
void selMenu2_ApplyPlayerSetup(void);

// Choose characters, then start the game.
void selMenu2_UpdateCharSelect(omObjData *object) {
    u8 list[8];
    u16 pad[4];
    s32 num;
    s32 i;
    s32 j;
    u8 count;
    u8 k;
    u8 n;
    s32 chr;
    s32 color;
    u8 r;
    s32 shadow;

    num = 0;
    if (selMenu2_CharSelectF == 1) {
        if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(30);
            selMenu2_ApplyPlayerSetup();
            GwSystem.minigame_index = selMenu2_GameTbl[selMenu2_Category * 10 + selMenu2_CursorSlot].mgNo;
            GwSystem.current_player_index = 0;
            D_800A12B0_main = selMenu2_GameTbl[selMenu2_Category * 10 + selMenu2_CursorSlot].ovl;
            if (D_800A12B0_main >= 0x47) {
                omOvlCallEx(D_800A12B0_main, 0, 0x84);
            } else if (D_800A6D44_main[GwSystem.minigame_index - 1].minigameType != 6) {
                omOvlCallEx(0x70, 0, 0x82);
            } else {
                omOvlCallEx(minigameInfoTbl[GwSystem.minigame_index - 1].ovl, 0, 0x94);
            }
        }
        return;
    }
    for (i = 0; i < 4; i++) {
        num += selMenu2_ReadyF[i] == 1;
    }
    count = 0;
    for (i = 0; i < 4; i++) {
        if (CheckControllerRead(i) == 0) {
            pad[count++] = i;
        }
    }
    if (num == gNumOfControllers) {
        if (num < 4) {
            for (k = 0; k < count; k++) {
                n = 0;
                for (i = 0; i < 8; i++) {
                    list[i] = 0;
                }
                for (i = 0; i < 8; i++) {
                    if (selMenu2_CharUsedF[i] == 0) {
                        list[n++] = i;
                    }
                }
                if (n == 1) {
                    GwPlayer[pad[k]].chr = list[0];
                    selMenu2_CharUsedF[list[0]] = 1;
                } else {
                    r = rand8();
                    r %= n;
                    GwPlayer[pad[k]].chr = list[r];
                    selMenu2_CharUsedF[list[r]] = 1;
                }
            }
        }
        WipeColorSet(0, 0, 0);
        WipeCreateOut(0, 20);
        selMenu2_CharSelectF = 1;
        D_800D1F28_main = 0;
        for (i = 0; i < 4; i++) {
            if (CheckControllerRead(i) && (D_800CDA7C_main[i] & 0x20)) {
                D_800D1F28_main = 1;
                break;
            }
        }
        return;
    }
    for (i = 0; i < 4; i++) {
        if (CheckControllerRead(i) && (D_800D5558_main[i] & 0x1000)) {
            for (j = 0; j < 4; j++) {
                if (CheckControllerRead(j)) {
                    selMenu2_Input[j] |= 0x10;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (CheckControllerRead(i) == 0) {
            sprintf(D_800D5218_main, "------");
            selMenu2_DrawShadowText(i * 56 + 56, 0x90, D_800D5218_main, 15, 7);
            continue;
        }
        Hu3DModelAttrChange(selMenu2_CharModels[GwPlayer[i].chr], 4, 0);
        Hu3DModelPosSet(selMenu2_CharModels[GwPlayer[i].chr], i * 420 - 650.0f - 60.0f + i * 40, -120.0f, 0.0f);
        Hu3DModelScaleSet(selMenu2_CharModels[GwPlayer[i].chr], 2.0f, 2.0f, 2.0f);
        if (selMenu2_ReadyF[i] == 1) {
            selMenu2_CharRotY[i] = 0.0f;
        }
        Hu3DModelRotSet(selMenu2_CharModels[GwPlayer[i].chr], 0.0f, selMenu2_CharRotY[i], 0.0f);
        selMenu2_CharRotY[i] += 1.0f;
        if (selMenu2_CharRotY[i] >= 360.0f) {
            selMenu2_CharRotY[i] -= 360.0f;
        }
        shadow = selMenu2_ReadyF[i] ? 15 : 12;
        do {
            color = shadow;
        } while (0);
        sprintf(D_800D5218_main, selMenu2_CharNames[GwPlayer[i].chr]);
        selMenu2_DrawShadowText(i * 56 + 50 + i * 4, 0x90, D_800D5218_main, color, shadow - 8);
        if ((selMenu2_Input[i] & 0x10) && selMenu2_ReadyF[i] == 0) {
            selMenu2_ReadyF[i] = 1;
            Hu3DMotionCopy(selMenu2_CharModels[GwPlayer[i].chr], selMenu2_ReadyMotions[GwPlayer[i].chr]);
            Hu3DMotionAttrChange(selMenu2_CharModels[GwPlayer[i].chr], 1, 0);
            Hu3DMotionAttrChange(selMenu2_CharModels[GwPlayer[i].chr], 2, 2);
            selMenu2_PlaySound(2);
        } else if (selMenu2_Input[i] & 0x20) {
            if (selMenu2_ReadyF[i] == 1) {
                selMenu2_ReadyF[i] = 0;
                Hu3DMotionCopy(selMenu2_CharModels[GwPlayer[i].chr], selMenu2_IdleMotions[GwPlayer[i].chr]);
                Hu3DMotionAttrChange(selMenu2_CharModels[GwPlayer[i].chr], 1, 0);
                Hu3DMotionAttrChange(selMenu2_CharModels[GwPlayer[i].chr], 2, 2);
                selMenu2_PlaySound(3);
            }
        }
        if (selMenu2_ReadyF[i] == 0) {
            if (selMenu2_Input[i] & 4) {
                chr = GwPlayer[i].chr - 1;
                selMenu2_PlaySound(0);
                while (TRUE) {
                    if (chr < 0) {
                        chr = 7;
                    }
                    if (selMenu2_CharUsedF[chr] == 0) {
                        break;
                    }
                    chr--;
                }
            } else if (selMenu2_Input[i] & 8) {
                chr = GwPlayer[i].chr + 1;
                selMenu2_PlaySound(0);
                while (TRUE) {
                    if (chr >= 8) {
                        chr = 0;
                    }
                    if (selMenu2_CharUsedF[chr] == 0) {
                        break;
                    }
                    chr++;
                }
            } else {
                continue;
            }
            selMenu2_CharUsedF[GwPlayer[i].chr] = 0;
            Hu3DModelAttrChange(selMenu2_CharModels[GwPlayer[i].chr], 4, 4);
            GwPlayer[i].chr = chr;
            selMenu2_CharUsedF[GwPlayer[i].chr] = 1;
            selMenu2_CharRotY[i] = 0.0f;
        }
    }
}

// Play one of the menu's sounds.
void selMenu2_PlaySound(u16 index) {
    HuAudFXVolSet(HuAudFXPlay(selMenu2_SoundTbl[index].seNo), selMenu2_SoundTbl[index].pitch);
}

// Moves the cursor by dir, skipping empty entries.
void selMenu2_MoveGameCursor(s32 dir) {
    s16 col = selMenu2_CursorSlot;

    do {
        col += dir;
        if (col >= 10) {
            col = 0;
        } else if (col < 0) {
            col = 9;
        }
    } while (selMenu2_GameTbl[selMenu2_Category * 10 + col].unk00 == 1);
    selMenu2_CursorSlot = col;
}

// Move to the next category that has a game.
void selMenu2_MoveCategory(s32 dir) {
    s16 old;
    s16 cat;
    u16 found;
    s32 i;

    found = 0;
    old = cat = selMenu2_Category;
    do {
        cat += dir;
        if (cat >= 8) {
            cat = 0;
        } else if (cat < 0) {
            cat = 7;
        }
        for (i = 0; i < 10; i++) {
            if ((u8)selMenu2_GameTbl[cat * 10 + i].unk00 == 0) {
                found = 1;
                break;
            }
        }
    } while (!found);
    selMenu2_Category = cat;
    if (old == -1) {
        selMenu2_CursorSlot = -1;
        selMenu2_MoveGameCursor(1);
        selMenu2_CategoryCursor[selMenu2_Category] = selMenu2_CursorSlot;
    } else {
        selMenu2_CategoryCursor[old] = selMenu2_CursorSlot;
        selMenu2_CursorSlot = selMenu2_CategoryCursor[selMenu2_Category];
    }
}

// Print debug text with a drop shadow.
void selMenu2_DrawShadowText(u16 x, u16 y, char *str, u16 color, u16 shadow) {
    fontcolor = shadow;
    print8(x + 1, y + 1, str);
    fontcolor = color;
    print8(x, y, str);
}

extern u8 selMenu2_GameTblGroupNo[][16];
extern u8 selMenu2_GroupPatterns[][16];

// Gives the players the team layout of the highlighted game.
void selMenu2_SetDefaultGroups(void) {
    u8 *groups = selMenu2_GroupPatterns[selMenu2_GameTblGroupNo[selMenu2_Category * 10 + selMenu2_CursorSlot][0]];
    GW_PLAYER *player = selMenu2_PlayerSetup;

    (player++)->group = groups[0];
    (player++)->group = groups[1];
    (player++)->group = groups[2];
    player->group = groups[3];
}

// Copies the setup screen's settings to GwPlayer.
void selMenu2_ApplyPlayerSetup(void) {
    GW_PLAYER *src;
    GW_PLAYER *dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        src = &selMenu2_PlayerSetup[i];
        dst = &GwPlayer[i];
        dst->stat = src->stat;
        dst->group = src->group;
        dst->pad = src->pad;
        dst->cpu_difficulty = src->cpu_difficulty;
        dst->coin = src->coin;
    }
}

// Deals the four groups to the players at random.
void selMenu2_ShuffleGroups(void) {
    u8 groups[4];
    u8 used[4];
    s32 i;
    s32 r;

    for (i = 0; i < 4; i++) {
        groups[i] = selMenu2_PlayerSetup[i].group;
        used[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        do {
            r = rand8() & 3;
        } while (used[r] == 1);
        used[r] = 1;
        selMenu2_PlayerSetup[i].group = groups[r];
    }
}

// Deals the four controllers to the players at random.
void selMenu2_ShufflePads(void) {
    u8 used[4];
    s32 i;
    s32 pad;

    for (i = 0; i < 4; i++) {
        used[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        do {
            pad = rand8() & 3;
        } while (used[pad] == 1);
        used[pad] = 1;
        selMenu2_PlayerSetup[i].pad = pad;
    }
}
