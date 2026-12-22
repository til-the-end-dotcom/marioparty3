#include "common.h"

#define UNK_SIZE2 2

typedef struct ItemSlotEntry {
    /* 0x00 */ s16 obj;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 w;
    /* 0x08 */ s16 h;
} ItemSlotEntry; // sizeof 0xA

typedef struct NameRecentMg {
    s16 unk_00;
    char unk_02[6];
    s8 recent[4][10];
} NameRecentMg;
extern NameRecentMg D_800CC4A0_main;
void MBDTelopMgTypeKill(void);

extern u8 mbdMgCallListNumTbl[];
extern u8 mbdMgCallListRandMax[];
extern u8 mbdMgCallListCursorOfs[];
extern u8 mbdMgCallListNameOfsY[];
extern u8 mbdMgCallListRowH[];
extern u8 mbdMgCallListRowY[];
extern s8 mbdMgCallListSpinTbl[];
extern s32 mbdMgCallListMgOfs[];
extern s32 mbdMgCallHelpWin1;
extern s32 mbdMgCallHelpWin2;
extern u16 mbdMgCallListY;
extern s8 mbdMgCallMgTbl[];
extern s8 mbdMgCallType;
extern s8 mbdMgCallListGroup;
extern s8 D_800CC3E0_main[];
s32 MBDHelpWinPosCreate(s32, s32, s32);
void MBDHelpWinKill(s32);
s32 MBDPlayerComCheck(s32);
void MBDPlayerVibrate(s16, s16);
void MBDMgCallClose(void);
void MBDMgCallCursorSprCreate(void);

extern omObjData *mbdShopListObj;
extern u32 D_800D2094_main;
extern u32 mbdMgCallListTick;

void MBDShopListOpen(s32);

s32 MBDRand(f32 arg0);

void MBDCoinChangeKill(s32);

extern s32 mbdMgCallListMode;
void sMBDMgCallListProc(void);
void MBDMgCallListShow(s32);

void sMBDShopListModelProc(void);

extern u8 mbdCoinChangeMode;
void sMBDCoinChangeExec(s32, s32, s32, s32);

typedef struct NameDF1B0Entry {
    /* 0x00 */ s16 id;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 w;
    /* 0x08 */ s16 h;
} NameDF1B0Entry; // sizeof 0xA
extern NameDF1B0Entry mbdMgCallWinTbl[5];
extern s16 mbdMgCallListCursorSpr;
extern s16 mbdMgCallListSpr1;
extern s16 mbdMgCallListSpr2;
extern s16 mbdMgCallListSpr3;

extern s16 mbdCoinChangeSpr[2];
extern s16 mbdCoinChangeDigitSpr[2][2];
extern s32 mbdCoinChangeState[2];

Object *MBDModelFileCreate(s32, s32, f32, f32, u32 *);
void MBDModelTempAllocFree(Object *);
void MBDModelDispOff(Object *);
void MBDModelKill(Object *);
void MBDMapIconCreate(s32, Vec *);
s32 MBDTelopMgTypeStatGet(void);
Object *MBDWarpPipeObjGet(void);
s32 MBDStatusMoveStart(s32);
s32 MBDStatusMoveCheck(void);
void MBDVsSprCreate(void);
void MBDVsSprKill(void);
void MBDShopListCloseReq(void);

typedef struct NameWinPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
} NameWinPos; // sizeof 8
extern NameWinPos mbdMgCallListPos1[];
extern NameWinPos mbdMgCallListPos2[];
extern u8 mbdMgCallListTbl1vs1[];
extern u8 mbdMgCallListTblBattle[];
extern u8 mbdMgCallListTblDuel[];
extern u8 mbdMgCallListColorTbl[];
extern Object *mbdMgCallModel;
s32 MBDMasuTypeCountGet(s32);
GW_PLAYER *MBDGetPlayerStruct(s32);
void sMBDMgCallListMain(omObjData *);
void MBDMgCallListExec(omObjData *);

// Tick sound, at most once every 4 frames.
void MBDMgCallCursorFXPlay(void) {
    if ((u32)D_800D2094_main >= (u32)(mbdMgCallListTick + 4)) {
        HuAudFXPlay(0x104);
        mbdMgCallListTick = D_800D2094_main;
    }
}

// State in work[0]: 0 unfold the list, 4 open it sideways, 1 run the highlight until it
// stops on the chosen entry, 2 remember the result and close, 3 wait.
void MBDMgCallListExec(omObjData *arg0) {
    NameDF1B0Entry *entry;
    s32 i;
    s16 new_var;
    s16 se;

    switch (arg0->work[0]) {
        case 3:
            break;
        case 0:
            if (arg0->work[1] == 0) {
                arg0->scale.y += 0.1f;
                if (arg0->scale.y > 1.0f) {
                    arg0->scale.y = 1.0f;
                }
                for (i = 0; i < mbdMgCallListNumTbl[mbdMgCallType]; i++) {
                    new_var = 0xE0;
                    entry = &mbdMgCallWinTbl[i];
                    HuWinPosSet(entry->id, (entry->x + (entry->w / 2)), (entry->y + ((entry->h / 2) - new_var)));
                    HuWinScaleSet(entry->id, 0.0f, arg0->scale.y);
                }
                new_var = 0xE0;
                HuSprPosSet(mbdMgCallListCursorSpr, 0, 0xA0, (mbdMgCallListY + (mbdMgCallListCursorOfs[mbdMgCallType] - new_var)));
                HuSprScaleSet(mbdMgCallListCursorSpr, 0, sindf(arg0->scale.x), arg0->scale.y);
                if (arg0->scale.y >= 1.0f) {
                    arg0->work[0] = 4;
                    arg0->work[1] = 5;
                }
            } else {
                arg0->work[1] -= 1;
            }
            break;
        case 4:
            if (arg0->work[1] != 0) {
                arg0->work[1] -= 1;
                break;
            }
            arg0->scale.x += 10.0f;
            if (arg0->scale.x > 90.0f) {
                arg0->scale.x = 90.0f;
            }
            for (i = 0; i < mbdMgCallListNumTbl[mbdMgCallType]; i++) {
                new_var = 0xE0;
                entry = &mbdMgCallWinTbl[i];
                HuWinPosSet(entry->id, (entry->x + (entry->w / 2)), (entry->y + ((entry->h / 2) - new_var)));
                HuWinScaleSet(entry->id, sindf(arg0->scale.x), arg0->scale.y);
            }
            new_var = 0xE0;
            HuSprPosSet(mbdMgCallListCursorSpr, 0, 0xA0, (mbdMgCallListY + (mbdMgCallListCursorOfs[mbdMgCallType] - new_var)));
            HuSprScaleSet(mbdMgCallListCursorSpr, 0, sindf(arg0->scale.x), arg0->scale.y);
            if (arg0->scale.x >= 90.0f) {
                MBDMgCallCursorFXPlay();
                arg0->work[0] = 1;
                arg0->scale.x = 1.0f;
                arg0->scale.z = -1.0f;
                arg0->scale.y = 0.0f;
                arg0->work[1] = 0;
                arg0->work[2] = MBDRand((f32)mbdMgCallListNumTbl[mbdMgCallType]);
                arg0->work[3] = 0;
                MBDMgCallCursorSprCreate();
            }
            break;
        case 1:
            arg0->scale.z += arg0->scale.x;
            if (arg0->scale.z >= 1.0f) {
                if ((arg0->work[3] != 0) && (arg0->scale.x <= 0.08f)) {
                    arg0->work[3]--;
                }
                arg0->scale.z -= 1.0f;
                if (arg0->scale.y == 0.0f) {
                    arg0->work[1]++;
                    arg0->work[1] = arg0->work[1] % mbdMgCallListNumTbl[mbdMgCallType];
                } else {
                    arg0->work[1]--;
                    if (arg0->work[1] >= 0x80U) {
                        arg0->work[1] = mbdMgCallListNumTbl[mbdMgCallType] - 1;
                    }
                }
                MBDMgCallCursorFXPlay();
            }
            for (i = 0; i < mbdMgCallListNumTbl[mbdMgCallType]; i++) {
                entry = &mbdMgCallWinTbl[i];
                if (i == arg0->work[1]) {
                    HuWinBGColSet(entry->id, 0, 0xC8, 0);
                    HuWinBGTPLvlSet(entry->id, 0x100);
                    HuWinPriSet(entry->id, 0x2328);
                } else {
                    HuWinBGColSet(entry->id, 0x40, 0x40, 0x80);
                    HuWinBGTPLvlSet(entry->id, 0);
                    HuWinPriSet(entry->id, 0x2710);
                }
            }
            if ((arg0->work[1] == arg0->work[2]) || (arg0->scale.x < 1.0f)) {
                arg0->scale.x -= 0.02;
            }
            if (arg0->scale.x <= 0.08f) {
                arg0->scale.x = 0.08f;
                if ((arg0->work[1] == arg0->work[2]) && (arg0->work[3] == 0) && ((arg0->scale.z + 0.08f) >= 1.0f)) {
                    if ((rand8() & 0xF) || (arg0->scale.y == 1.0f) || (arg0->work[1] == 0)) {
                        if (GwSystem.show_minigame_explanations == 0 || GwSystem.current_board_index == 6) {
                            se = 0x105;
                        } else {
                            se = 0x112;
                        }
                        HuAudFXPlay(se);
                        arg0->work[0] = 2;
                        arg0->work[3] = 0x3C;
                        HuWinNoWaitSet(mbdMgCallWinTbl[arg0->work[1]].id);
                        HuWinMesClear(mbdMgCallWinTbl[arg0->work[1]].id);
                        HuWinMesSet(mbdMgCallWinTbl[arg0->work[1]].id,
                                           mbdMgCallListMgOfs[mbdMgCallType] + mbdMgCallMgTbl[arg0->work[1]] - 1, -2, 4);
                        HuWinMesColSet(mbdMgCallWinTbl[arg0->work[1]].id, 1);
                        HuWinMesPalFirstSet(mbdMgCallWinTbl[arg0->work[1]].id, 0xA0, 0xA0, 0xA0);
                        HuWinBGColSet(mbdMgCallWinTbl[arg0->work[1]].id, 0xFE, 0xFF, 0xD0);
                        HuWinMesSpeedSet(mbdMgCallWinTbl[arg0->work[1]].id, 0);
                    } else {
                        arg0->scale.y = 1.0f;
                        arg0->work[2]--;
                        if (arg0->work[2] >= 0x80U) {
                            arg0->work[2] = mbdMgCallListNumTbl[mbdMgCallType] - 1;
                        }
                    }
                }
            }
            break;
        case 2:
            if (arg0->work[3] != 0) {
                arg0->work[3]--;
            } else {
                D_800CC4A0_main.recent[mbdMgCallType][D_800CC3E0_main[mbdMgCallType]] = mbdMgCallMgTbl[arg0->work[2]];
                D_800CC3E0_main[mbdMgCallType]++;
                D_800CC3E0_main[mbdMgCallType] = D_800CC3E0_main[mbdMgCallType] % (s32)mbdMgCallListRandMax[mbdMgCallType + mbdMgCallListGroup];
                GWMgNoSet(mbdMgCallMgTbl[arg0->work[2]]);
                if ((GwSystem.current_board_index != 6) || (mbdMgCallType == 1)) {
                    MBDTelopMgTypeKill();
                    MBDMgCallClose();
                }
            }
            arg0->rot.z += 1.0f;
            if (arg0->rot.z >= 13.0f) {
                arg0->rot.z -= 13.0f;
            }
            break;
    }
    if (mbdMgCallListSpr2 != -1) {
        for (i = 0; !(arg0->rot.z < (f32)mbdMgCallListSpinTbl[i * 2]); i++) {}
        HuSprPosSet(mbdMgCallListSpr2, 0,
                           (mbdMgCallListNameOfsY[mbdMgCallType] + mbdMgCallListSpinTbl[i * 2 + 1]),
                           (mbdMgCallListRowY[mbdMgCallType] + (mbdMgCallListRowH[mbdMgCallType] * arg0->work[1])));
    }
}

// Animate the minigame roulette list.
void sMBDMgCallListMain(omObjData *arg0) {
    NameDF1B0Entry *entry;
    s32 i;
    s32 r;
    s16 new_var;

    switch (arg0->work[0]) {
        case 3:
            break;
        case 0:
            if (arg0->work[1] == 0) {
                arg0->scale.y += 0.25f;
                if (arg0->scale.y > 1.0f) {
                    arg0->scale.y = 1.0f;
                }
                for (i = 0; i < mbdMgCallListNumTbl[mbdMgCallType]; i++) {
                    new_var = 0xE0;
                    entry = &mbdMgCallWinTbl[i];
                    HuWinPosSet(entry->id, (entry->x + (entry->w / 2)), (entry->y + ((entry->h / 2) - new_var)));
                    HuWinScaleSet(entry->id, 0.0f, arg0->scale.y);
                }
                new_var = 0xE0;
                HuSprPosSet(mbdMgCallListCursorSpr, 0, 0xA0, (mbdMgCallListY + (mbdMgCallListCursorOfs[mbdMgCallType] - new_var)));
                HuSprScaleSet(mbdMgCallListCursorSpr, 0, sindf(arg0->scale.x), arg0->scale.y);
                if (arg0->scale.y >= 1.0f) {
                    arg0->work[0] = 4;
                    arg0->work[1] = 0;
                }
            } else {
                arg0->work[1] -= 1;
            }
            break;
        case 4:
            if (arg0->work[1] != 0) {
                arg0->work[1] -= 1;
                break;
            }
            arg0->scale.x += 30.0f;
            if (arg0->scale.x > 90.0f) {
                arg0->scale.x = 90.0f;
            }
            for (i = 0; i < mbdMgCallListNumTbl[mbdMgCallType]; i++) {
                new_var = 0xE0;
                entry = &mbdMgCallWinTbl[i];
                HuWinPosSet(entry->id, (entry->x + (entry->w / 2)), (entry->y + ((entry->h / 2) - new_var)));
                HuWinScaleSet(entry->id, sindf(arg0->scale.x), arg0->scale.y);
            }
            new_var = 0xE0;
            HuSprPosSet(mbdMgCallListCursorSpr, 0, 0xA0, (mbdMgCallListY + (mbdMgCallListCursorOfs[mbdMgCallType] - new_var)));
            HuSprScaleSet(mbdMgCallListCursorSpr, 0, sindf(arg0->scale.x), arg0->scale.y);
            if (arg0->scale.x >= 90.0f) {
                MBDMgCallCursorFXPlay();
                arg0->work[0] = 1;
                arg0->scale.x = 1.0f;
                arg0->scale.z = -1.0f;
                arg0->scale.y = 0.0f;
                arg0->work[1] = 0;
                arg0->work[2] = MBDRand((f32)mbdMgCallListNumTbl[mbdMgCallType]);
                arg0->work[3] = 0;
                MBDMgCallCursorSprCreate();
                mbdMgCallHelpWin2 = MBDHelpWinPosCreate(1, 0xC0, 1);
                mbdMgCallHelpWin1 = 0;
            }
            break;
        case 1:
            arg0->scale.z += arg0->scale.x;
            if (arg0->scale.z >= 1.0f) {
                if ((arg0->work[3] != 0) && (arg0->scale.x <= 0.08f)) {
                    arg0->work[3]--;
                }
                arg0->scale.z -= 1.0f;
                if (arg0->scale.y >= 0.0f) {
                    arg0->work[1]++;
                    arg0->work[1] = arg0->work[1] % mbdMgCallListNumTbl[mbdMgCallType];
                } else {
                    arg0->work[1]--;
                    if (arg0->work[1] >= 0x80U) {
                        arg0->work[1] = mbdMgCallListNumTbl[mbdMgCallType] - 1;
                    }
                }
                MBDMgCallCursorFXPlay();
            }
            for (i = 0; i < mbdMgCallListNumTbl[mbdMgCallType]; i++) {
                entry = &mbdMgCallWinTbl[i];
                if (i == arg0->work[1]) {
                    HuWinBGColSet(entry->id, 0, 0xC8, 0);
                    HuWinBGTPLvlSet(entry->id, 0x100);
                    HuWinPriSet(entry->id, 0x2328);
                } else {
                    HuWinBGColSet(entry->id, 0x40, 0x40, 0x80);
                    HuWinBGTPLvlSet(entry->id, 0);
                    HuWinPriSet(entry->id, 0x2710);
                }
            }
            if (mbdMgCallHelpWin1 == 0) {
                if (MBDPlayerComCheck(GwSystem.current_player_index) != 0) {
                    mbdMgCallHelpWin1 = 1;
                } else if (D_800C9520_main[GwPlayer[GwSystem.current_player_index].pad] & 0x8000) {
                    mbdMgCallHelpWin1 = 1;
                }
            } else {
                if ((arg0->work[1] == arg0->work[2]) || (arg0->scale.x < 1.0f)) {
                    arg0->scale.x -= 0.02;
                }
                if (arg0->scale.x <= 0.08f) {
                    arg0->scale.x = 0.08f;
                    if ((arg0->work[1] == arg0->work[2]) && (arg0->work[3] == 0) && ((arg0->scale.z + 0.08f) >= 1.0f)) {
                        if (arg0->scale.y != 0.0f) {
                        stop:
                            HuAudFXPlay(0x105);
                            switch (mbdMgCallMgTbl[arg0->work[2]]) {
                                case 1:
                                case 6:
                                    MBDPlayerVibrate(-1, 4);
                                    break;
                                case 2:
                                case 5:
                                case 7:
                                case 8:
                                    MBDPlayerVibrate(-1, 2);
                                    break;
                                case 9:
                                    MBDPlayerVibrate(-1, 1);
                                    break;
                                case 10:
                                    MBDPlayerVibrate(-1, 3);
                                    break;
                            }
                            arg0->work[0] = 2;
                            arg0->work[3] = 0x3C;
                            HuWinNoWaitSet(mbdMgCallWinTbl[arg0->work[1]].id);
                            HuWinMesClear(mbdMgCallWinTbl[arg0->work[1]].id);
                            HuWinMesSet(mbdMgCallWinTbl[arg0->work[1]].id,
                                               mbdMgCallListMgOfs[mbdMgCallType] + mbdMgCallMgTbl[arg0->work[1]] - 1, -2, 4);
                            HuWinMesColSet(mbdMgCallWinTbl[arg0->work[1]].id, 1);
                            HuWinMesPalFirstSet(mbdMgCallWinTbl[arg0->work[1]].id, 0xA0, 0xA0, 0xA0);
                            HuWinBGColSet(mbdMgCallWinTbl[arg0->work[1]].id, 0xFE, 0xFF, 0xD0);
                            HuWinMesSpeedSet(mbdMgCallWinTbl[arg0->work[1]].id, 0);
                        } else {
                            r = MBDRand(100.0f);
                            if (r < 15) {
                                goto stop;
                            }
                            if (r < 65) {
                                arg0->scale.y = 1.0f;
                                arg0->work[2]++;
                                arg0->work[2] = arg0->work[2] % mbdMgCallListNumTbl[mbdMgCallType];
                            } else if (r < 85) {
                                arg0->scale.y = 1.0f;
                                arg0->work[2] += 2;
                                arg0->work[2] = arg0->work[2] % mbdMgCallListNumTbl[mbdMgCallType];
                            } else {
                                if (r < 95) {
                                    arg0->scale.y = -1.0f;
                                } else {
                                    arg0->scale.y = -1.0f;
                                    arg0->work[2]--;
                                    if (arg0->work[2] >= 0x80U) {
                                        arg0->work[2] = mbdMgCallListNumTbl[mbdMgCallType] - 1;
                                    }
                                }
                                arg0->work[2]--;
                                if (arg0->work[2] >= 0x80U) {
                                    arg0->work[2] = mbdMgCallListNumTbl[mbdMgCallType] - 1;
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 2:
            if (arg0->work[3] != 0) {
                arg0->work[3]--;
            } else {
                D_800CC4A0_main.recent[mbdMgCallType][D_800CC3E0_main[mbdMgCallType]] = mbdMgCallMgTbl[arg0->work[2]];
                D_800CC3E0_main[mbdMgCallType]++;
                D_800CC3E0_main[mbdMgCallType] = D_800CC3E0_main[mbdMgCallType] % (s32)mbdMgCallListRandMax[mbdMgCallType + mbdMgCallListGroup];
                GWMgNoSet(mbdMgCallMgTbl[arg0->work[2]]);
                if ((GwSystem.current_board_index != 6) || (mbdMgCallType == 1)) {
                    MBDHelpWinKill(mbdMgCallHelpWin2);
                    MBDMgCallClose();
                }
            }
            arg0->rot.z += 1.0f;
            if (arg0->rot.z >= 13.0f) {
                arg0->rot.z -= 13.0f;
            }
            break;
    }
    if (mbdMgCallListSpr2 != -1) {
        for (i = 0; !(arg0->rot.z < (f32)mbdMgCallListSpinTbl[i * 2]); i++) {}
        HuSprPosSet(mbdMgCallListSpr2, 0,
                           (mbdMgCallListNameOfsY[mbdMgCallType] + mbdMgCallListSpinTbl[i * 2 + 1]),
                           (mbdMgCallListRowY[mbdMgCallType] + (mbdMgCallListRowH[mbdMgCallType] * arg0->work[1])));
    }
}

// Forget which minigames were played recently.
void MBDMgCallHisInit(void) {
    s32 category;
    s32 i;

    for (category = 0; category < 1; category++) {
        for (i = 0; i < 10; i++) {
            D_800CC4A0_main.recent[category][i] = -1;
        }
        D_800CC3E0_main[category] = 0;
    }
}

// Reset the minigame roulette.
void MBDMgCallInit(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        mbdMgCallWinTbl[i].id = -1;
    }
    mbdShopListObj = 0;
    mbdMgCallListSpr1 = -1;
    mbdMgCallListCursorSpr = -1;
    mbdMgCallListSpr3 = -1;
    mbdMgCallListSpr2 = -1;
}

// Remove the minigame roulette.
void MBDMgCallClose(void) {
    ItemSlotEntry *entry;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbdMgCallWinTbl); i++) {
        entry = &mbdMgCallWinTbl[i];
        if (entry->obj != -1) {
            HuWinKill(entry->obj);
            entry->obj = -1;
        }
    }

    if (mbdShopListObj != NULL) {
        omDelObj(mbdShopListObj);
        mbdShopListObj = NULL;
    }

    if (mbdMgCallListCursorSpr != -1) {
        HuSprGrpKill(mbdMgCallListCursorSpr);
        mbdMgCallListCursorSpr = -1;
    }

    if (mbdMgCallListSpr1 != -1) {
        HuSprKill(mbdMgCallListSpr1);
        mbdMgCallListSpr1 = -1;
    }

    if (mbdMgCallListSpr2 != -1) {
        HuSprGrpKill(mbdMgCallListSpr2);
        mbdMgCallListSpr2 = -1;
    }

    if (mbdMgCallListSpr3 != -1) {
        HuSprKill(mbdMgCallListSpr3);
        mbdMgCallListSpr3 = -1;
    }
}

// Create the background sprite of the list.
void MBDMgCallListBgSprCreate(void) {
    void *data;

    if (mbdMgCallListCursorSpr == -1) {
        mbdMgCallListCursorSpr = HuSprGrpCreate(1, 0);
        if (mbdMgCallType == 1) {
            data = DataRead(0x130106);
        } else {
            data = DataRead(0x130116);
        }
        mbdMgCallListSpr1 = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(mbdMgCallListCursorSpr, 0, mbdMgCallListSpr1, 0);
        HuSprPriSet(mbdMgCallListCursorSpr, 0, 0x4770);
        HuSprAttrSet(mbdMgCallListCursorSpr, 0, 0x1000);
        HuSprPosSet(mbdMgCallListCursorSpr, 0, 0xA0, mbdMgCallListCursorOfs[mbdMgCallType] + mbdMgCallListY);
        if (mbdMgCallType != 1) {
            HuSprColorSet(mbdMgCallListCursorSpr, 0, 0xD7, 0x3D, 0xBE);
        } else {
            HuSprColorSet(mbdMgCallListCursorSpr, 0, 0, 0x64, 0);
        }
    }
}

// Create the list cursor sprite.
void MBDMgCallCursorSprCreate(void) {
    s32 files[2] = { 0x130210, 0x130105 };
    void *data;

    if (mbdMgCallListSpr2 == -1) {
        mbdMgCallListSpr2 = HuSprGrpCreate(1, 4);
        data = DataRead(files[mbdMgCallType]);
        mbdMgCallListSpr3 = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(mbdMgCallListSpr2, 0, mbdMgCallListSpr3, 0);
        HuSprPriSet(mbdMgCallListSpr2, 0, 0x100);
        HuSprAttrSet(mbdMgCallListSpr2, 0, 0);
        HuSprPosSet(mbdMgCallListSpr2, 0, mbdMgCallListNameOfsY[mbdMgCallType], 0x9A);
    }
}

// Build the list of minigames for one type.
void MBDMgCallListShow(s32 arg0) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    NameWinPos *pos[2] = { mbdMgCallListPos1, mbdMgCallListPos2 };
    u8 *lists[4] = { mbdMgCallListTbl1vs1, mbdMgCallListTblDuel, mbdMgCallListTblBattle, mbdMgCallListTblDuel };
    u8 counts[4] = { 10, 30, 7, 30 };
    s32 palettes[2] = { 5, 20 };
    ItemSlotEntry *entry;
    omObjData *obj;
    s32 mode;
    s32 ofs;
    s32 i;
    s32 j;
    s32 k;

    mode = arg0;
    mbdMgCallType = mode;
    ofs = (_CheckFlag(0x20) != 0) * 2;
    mbdMgCallListGroup = ofs;
    for (i = 0; i < mbdMgCallListNumTbl[mode]; i++) {
        entry = &mbdMgCallWinTbl[i];
        entry->x = pos[mode][i].x;
        entry->y = pos[mode][i].y;
        entry->w = pos[mode][i].w;
        entry->h = pos[mode][i].h;
        entry->obj = HuWinCreate(entry->x + entry->w / 2, entry->y + entry->h / 2, entry->w, entry->h, 0,
                                        palettes[mode]);
        HuWinPriSet(entry->obj, 9000);
        HuWinStub(entry->obj);
        HuWinCenterPointSet(entry->obj, entry->w / 2, entry->h / 2);
        HuWinBGTPLvlSet(entry->obj, 0);
        while (1) {
            mbdMgCallMgTbl[i] = lists[mode + ofs][MBDRand(counts[mode + ofs])];
            for (j = 0; j < i; j++) {
                if (j != i && mbdMgCallMgTbl[j] == mbdMgCallMgTbl[i]) {
                    break;
                }
            }
            if (j != i) {
                continue;
            }
            if (mode != 1) {
                for (k = 0; k < mbdMgCallListRandMax[mode + ofs]; k++) {
                    if (mbdMgCallMgTbl[i] == D_800CC4A0_main.recent[mode][k]) {
                        break;
                    }
                }
                if (k != mbdMgCallListRandMax[mode + ofs]) {
                    continue;
                }
            } else {
                switch ((s8)(mbdMgCallMgTbl[i] - 1)) {
                    case 0:
                        if (player->star == 5) {
                            continue;
                        }
                        break;
                    case 1:
                        if (GwPlayer[0].clink == GwPlayer[1].clink && GwPlayer[0].cidx == GwPlayer[1].cidx) {
                            continue;
                        }
                        break;
                    case 2:
                        if (GwPlayer[GwSystem.current_player_index].coin == 0) {
                            continue;
                        }
                        break;
                    case 6:
                        if (player->stats.partners.frontID != -1 && player->stats.partners.frontPoweredUp == 2) {
                            continue;
                        }
                        if (player->stats.partners.backID != -1 && player->stats.partners.backPoweredUp == 2) {
                            continue;
                        }
                        if (player->stats.partners.frontID == -1 && player->stats.partners.backID == -1) {
                            continue;
                        }
                        break;
                    case 7:
                        if (player->stats.partners.frontID != -1 && player->stats.partners.frontPoweredUp == 1) {
                            continue;
                        }
                        if (player->stats.partners.backID != -1 && player->stats.partners.backPoweredUp == 1) {
                            continue;
                        }
                        /* fallthrough */
                    case 8:
                        if (player->stats.partners.frontID == -1 && player->stats.partners.backID == -1) {
                            continue;
                        }
                        break;
                    case 9:
                        if (MBDMasuTypeCountGet(GwPlayer[GwSystem.current_player_index].chr + 11) != 0) {
                            break;
                        }
                        /* fallthrough */
                    case 5:
                        if (MBDMasuTypeCountGet(GwPlayer[(s8)(GwSystem.current_player_index ^ 1)].chr + 11) == 0) {
                            continue;
                        }
                        break;
                }
            }
            HuWinNoWaitSet(entry->obj);
            if (mbdMgCallType != 1) {
                if (GWMgUnlockCheck(mbdMgCallMgTbl[i] - 1) == 0) {
                    HuWinMesSet(entry->obj, 0x4748, -2, 4);
                } else {
                    HuWinMesSet(entry->obj, mbdMgCallMgTbl[i] + mbdMgCallListMgOfs[mode] - 1, -2, 4);
                }
            } else {
                HuWinMesSet(entry->obj, mbdMgCallMgTbl[i] + mbdMgCallListMgOfs[mode] - 1, -2, 4);
            }
            HuWinMesColSet(entry->obj, mbdMgCallListColorTbl[mbdMgCallMgTbl[i]]);
            HuWinMesSpeedSet(entry->obj, 0);
            break;
        }
    }
    if (mbdMgCallType != 1) {
        mbdShopListObj = obj = omAddObj(-0x8000, 0, 0, -1, MBDMgCallListExec);
        obj->work[1] = 5;
    } else {
        mbdShopListObj = obj = omAddObj(-0x8000, 0, 0, -1, sMBDMgCallListMain);
        obj->work[1] = 0;
    }
    obj->work[0] = 3;
    obj->trans.y = 0.0f;
    obj->rot.z = 0.0f;
    obj->scale.x = 10.0f;
    obj->scale.y = 0.0f;
    MBDMgCallListBgSprCreate();
}

// Run the roulette and pick a minigame.
void sMBDMgCallListProc(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    NameWinPos *pos[2] = { mbdMgCallListPos1, mbdMgCallListPos2 };
    u8 *lists[4] = { mbdMgCallListTbl1vs1, mbdMgCallListTblDuel, mbdMgCallListTblBattle, mbdMgCallListTblDuel };
    u8 counts[4] = { 10, 30, 7, 30 };
    s32 palettes[2] = { 5, 20 };
    ItemSlotEntry *entry;
    omObjData *obj;
    s32 mode;
    s32 ofs;
    s32 i;
    s32 j;
    s32 k;

    mode = mbdMgCallListMode;
    mbdMgCallType = mode;
    ofs = (_CheckFlag(0x20) != 0) * 2;
    mbdMgCallListGroup = ofs;
    if (mbdMgCallModel != NULL) {
        Hu3DMotionSpeedSet(mbdMgCallModel->omObj1->model[0], 2.0f);
    }
    for (i = 0; i < mbdMgCallListNumTbl[mode]; i++) {
        entry = &mbdMgCallWinTbl[i];
        entry->x = pos[mode][i].x;
        entry->y = pos[mode][i].y;
        entry->w = pos[mode][i].w;
        entry->h = pos[mode][i].h;
        entry->obj = HuWinCreate(entry->x + entry->w / 2, entry->y + entry->h / 2, entry->w, entry->h, 0,
                                        palettes[mode]);
        HuWinPriSet(entry->obj, 9000);
        HuWinStub(entry->obj);
        HuWinCenterPointSet(entry->obj, entry->w / 2, entry->h / 2);
        HuWinBGTPLvlSet(entry->obj, 0);
        HuPrcVSleep();
        while (1) {
            mbdMgCallMgTbl[i] = lists[mode + ofs][MBDRand(counts[mode + ofs])];
            for (j = 0; j < i; j++) {
                if (j != i && mbdMgCallMgTbl[j] == mbdMgCallMgTbl[i]) {
                    break;
                }
            }
            if (j != i) {
                continue;
            }
            if (mode != 1) {
                for (k = 0; k < mbdMgCallListRandMax[mode + ofs]; k++) {
                    if (mbdMgCallMgTbl[i] == D_800CC4A0_main.recent[mode][k]) {
                        break;
                    }
                }
                if (k != mbdMgCallListRandMax[mode + ofs]) {
                    continue;
                }
            } else {
                switch ((s8)(mbdMgCallMgTbl[i] - 1)) {
                    case 0:
                        if (player->star == 5) {
                            continue;
                        }
                        break;
                    case 1:
                        if (GwPlayer[0].clink == GwPlayer[1].clink && GwPlayer[0].cidx == GwPlayer[1].cidx) {
                            continue;
                        }
                        break;
                    case 2:
                        if (GwPlayer[GwSystem.current_player_index].coin == 0) {
                            continue;
                        }
                        break;
                    case 6:
                        if (player->stats.partners.frontID != -1 && player->stats.partners.frontPoweredUp == 2) {
                            continue;
                        }
                        if (player->stats.partners.backID != -1 && player->stats.partners.backPoweredUp == 2) {
                            continue;
                        }
                        if (player->stats.partners.frontID == -1 && player->stats.partners.backID == -1) {
                            continue;
                        }
                        break;
                    case 7:
                        if (player->stats.partners.frontID != -1 && player->stats.partners.frontPoweredUp == 1) {
                            continue;
                        }
                        if (player->stats.partners.backID != -1 && player->stats.partners.backPoweredUp == 1) {
                            continue;
                        }
                        /* fallthrough */
                    case 8:
                        if (player->stats.partners.frontID == -1 && player->stats.partners.backID == -1) {
                            continue;
                        }
                        break;
                    case 9:
                        if (MBDMasuTypeCountGet(GwPlayer[GwSystem.current_player_index].chr + 11) != 0) {
                            break;
                        }
                        /* fallthrough */
                    case 5:
                        if (MBDMasuTypeCountGet(GwPlayer[(s8)(GwSystem.current_player_index ^ 1)].chr + 11) == 0) {
                            continue;
                        }
                        break;
                }
            }
            HuWinNoWaitSet(entry->obj);
            if (mbdMgCallType != 1) {
                if (GWMgUnlockCheck(mbdMgCallMgTbl[i] - 1) == 0) {
                    HuWinMesSet(entry->obj, 0x4748, -2, 4);
                } else {
                    HuWinMesSet(entry->obj, mbdMgCallMgTbl[i] + mbdMgCallListMgOfs[mode] - 1, -2, 4);
                }
            } else {
                HuWinMesSet(entry->obj, mbdMgCallMgTbl[i] + mbdMgCallListMgOfs[mode] - 1, -2, 4);
            }
            HuWinMesColSet(entry->obj, mbdMgCallListColorTbl[mbdMgCallMgTbl[i]]);
            HuWinMesSpeedSet(entry->obj, 0);
            HuPrcVSleep();
            break;
        }
    }
    if (mbdMgCallType != 1) {
        mbdShopListObj = obj = omAddObj(-0x8000, 0, 0, -1, MBDMgCallListExec);
        obj->work[1] = 5;
    } else {
        mbdShopListObj = obj = omAddObj(-0x8000, 0, 0, -1, sMBDMgCallListMain);
        obj->work[1] = 0;
    }
    obj->work[0] = 3;
    obj->trans.y = 0.0f;
    obj->rot.z = 0.0f;
    obj->scale.x = 10.0f;
    obj->scale.y = 0.0f;
    MBDMgCallListBgSprCreate();
    if (mbdMgCallModel != NULL) {
        Hu3DMotionSpeedSet(mbdMgCallModel->omObj1->model[0], 1.0f);
    }
    omDelPrcObj(NULL);
}

// Show the list right away or through its process.
void MBDShopListOpen(s32 mode) {
    mbdMgCallListMode = mode;
    if (mode != 1) {
        omAddPrcObj(sMBDMgCallListProc, 0, 0, 0);
    } else {
        MBDMgCallListShow(mode);
    }
}

// Ask the list to close.
void MBDShopListCloseReq(void) {
    mbdShopListObj->work[0] = 0;
}

// Fisher–Yates shuffle via selection with removal
// Write the numbers 0..count in random order.
void MBDArrayShuffle(u8 *output, s32 count) {
    s8 pool[256];
    s32 i;
    s32 j;
    s32 randIndex;

    for (i = 0; i <= count; i++) {
        pool[i] = i;
    }

    for (i = 0; i <= count; i++) {
        randIndex = MBDRand((f32)(count - i + 1));
        output[i] = pool[randIndex];

        /* Remove picked element by shifting the rest down */
        for (j = randIndex; j < count; j++) {
            pool[j] = pool[j + 1];
        }
    }
}

#define NAME_OBJ_MTX(o) HmfModelData[(o)->omObj1->model[0]].mtx
#define NAME_OBJ_ROT_Y(o, ang)                                                                 \
    sincosdf(ang, &NAME_OBJ_MTX(o)[8], &NAME_OBJ_MTX(o)[10]);                                  \
    NAME_OBJ_MTX(o)                                                                            \
    [2] = -NAME_OBJ_MTX(o)[8];                                                                 \
    NAME_OBJ_MTX(o)                                                                            \
    [0] = NAME_OBJ_MTX(o)[10];                                                                 \
    NAME_OBJ_MTX(o)                                                                            \
    [1] = NAME_OBJ_MTX(o)[3] = NAME_OBJ_MTX(o)[4] = NAME_OBJ_MTX(o)[6] = NAME_OBJ_MTX(o)[7] =  \
        NAME_OBJ_MTX(o)[9] = NAME_OBJ_MTX(o)[11] = NAME_OBJ_MTX(o)[12] = NAME_OBJ_MTX(o)[13] = \
            NAME_OBJ_MTX(o)[14] = 0.0f;                                                        \
    NAME_OBJ_MTX(o)                                                                            \
    [5] = NAME_OBJ_MTX(o)[15] = 1.0f

// Animate the model shown with the list.
void sMBDShopListModelProc(void) {
    Process *process = HuPrcCurrentGet();
    Object *player = MBDWarpPipeObjGet();
    Object *shadow;
    s32 *state;
    s32 i;
    s32 timer = 0;
    f32 angle = 360.0f;
    s32 turning = 0;
    s32 growing = 0;
    s32 turned = 0;
    f32 scale = 0.0f;

    shadow = MBDModelFileCreate(0x130204, -1, 1.4f, 0.0f, 0);
    Hu3DModelAttrChange(shadow->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(shadow->omObj1->model[0], 0x1800);
    Hu3DModelRemakeStatic(shadow->omObj1->model[0]);
    MBDModelTempAllocFree(shadow);
    HuVecCopy3F(&shadow->coords, &player->coords);
    HuVecCopyXYZ(&shadow->scale, 0.0f, 1.0f, 1.0f);
    shadow->coords.y += 38.0f;
    state = process->user_data;
    while (1) {
        if (turning) {
            NAME_OBJ_ROT_Y(player, angle);
            if (angle > 0.0f) {
                angle -= 30.0f;
                if (angle <= 270.0f) {
                    growing = 1;
                }
            } else {
                turned++;
                if (turned >= 2) {
                    MBDModelDispOff(player);
                }
            }
            if (growing == 1) {
                HuVecCopyXYZ(&shadow->scale, scale, 1.0f, 1.0f);
                scale += 0.12f;
                if (scale > 1.0f) {
                    scale = 1.0f;
                }
            }
        }
        switch (*state) {
            case 0:
                *state = 1;
                break;
            case 1:
                HuPrcSleep(1);
                MBDMapIconCreate(0, &shadow->coords);
                HuPrcSleep(15);
                (*state)++;
                break;
            case 2:
                MBDStatusMoveStart(2);
                MBDVsSprCreate();
                (*state)++;
                timer = 0;
                break;
            case 3:
                timer++;
                if (timer >= 5) {
                    if (!turning) {
                        turning = 1;
                        HuAudFXPlay(0x206);
                    }
                }
                if (MBDStatusMoveCheck() == 0) {
                    for (i = 0; i < 2; i++) {
                        if (!(GwPlayer[i].stat & 1)) {
                            break;
                        }
                    }
                    if (i != 2) {
                        for (i = 0; i < 2; i++) {
                            if ((D_800D5558_main[GwPlayer[i].pad] & 0x8000) && !(GwPlayer[i].stat & 1)) {
                                break;
                            }
                        }
                        if (i == 2) {
                            break;
                        }
                    }
                    MBDShopListCloseReq();
                    MBDStatusMoveStart(5);
                    (*state)++;
                }
                break;
            case 4:
                if (MBDTelopMgTypeStatGet() == 0) {
                    MBDVsSprKill();
                    MBDModelKill(shadow);
                    omDelPrcObj(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

// TODO: this and MBDMgCallBattleCreate might potentially use different structs that happen to be the same size. unsure
Process *MBDMgCallCreate(void) {
    Process *process;
    s32 *work;

    process = omAddPrcObj(sMBDShopListModelProc, 0, 0x2000, 0x40);
    work = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = work;
    *work = 0;
    return process;
}

// Show the list and wait until it has closed.
void sMBDShopListViewProc(void) {
    MBDShopListOpen(1);
    HuPrcVSleep();
    MBDShopListCloseReq();
    do {
        HuPrcVSleep();
    } while (mbdShopListObj != NULL);
    omDelPrcObj(NULL);
}

// Start the list view process.
Process *MBDShopListViewCreate(void) {
    return omAddPrcObj(sMBDShopListViewProc, 0, 0x2000, 0);
}

extern f32 mbdCoinChangePos[][2];
extern f32 mbdCoinChangePosTbl[][2];

// Bob the number up or down, then squash it flat and remove it after 30 frames.
void sMBDCoinChangeMain(omObjData *arg0) {
    Vec sp10;
    f32 sp20[2];
    s32 i;

    switch (mbdCoinChangeMode) {
        case 1:
            sp10.x = GwPlayer[arg0->work[3]].player_obj->coords.x;
            sp10.y = GwPlayer[arg0->work[3]].player_obj->coords.y + 30.0f;
            sp10.z = GwPlayer[arg0->work[3]].player_obj->coords.z;
            MBDCamera3Dto2D(&sp10, sp20);
            break;
        case 0:
            sp20[0] = mbdCoinChangePosTbl[arg0->work[3]][0];
            sp20[1] = mbdCoinChangePosTbl[arg0->work[3]][1];
            break;
        default:
            sp20[0] = mbdCoinChangePos[arg0->work[3]][0];
            sp20[1] = mbdCoinChangePos[arg0->work[3]][1];
            break;
    }

    if (arg0->work[0] < 10) {
        if (arg0->rot.x > 0.0f) {
            arg0->trans.y -= 1.5f;
        } else {
            arg0->trans.y += 1.5f;
        }
        HuSprPosSet(mbdCoinChangeSpr[arg0->work[3]], 0, sp20[0], (sp20[1] + arg0->trans.y));
    } else if (arg0->work[0] >= 0x18U) {
        arg0->scale.x += 0.4f;
        arg0->scale.y -= 0.3f;

        if (arg0->scale.x < 0.0f) {
            arg0->scale.x = 0.0f;
        }
        if (arg0->scale.y < 0.0f) {
            arg0->scale.y = 0.0f;
        }

        for (i = 1; i < arg0->work[1]; i++) {
            HuSprScaleSet(mbdCoinChangeSpr[arg0->work[3]], i, arg0->scale.x, arg0->scale.y);
        }
    } else if (arg0->work[0] >= 22) {
        arg0->scale.y -= 0.3f;
        if (arg0->scale.y < 0.0f) {
            arg0->scale.y = 0.0f;
        }

        for (i = 1; i < arg0->work[1]; i++) {
            HuSprScaleSet(mbdCoinChangeSpr[arg0->work[3]], i, arg0->scale.x, arg0->scale.y);
        }
    }

    if (arg0->work[0] >= 30) {
        MBDCoinChangeKill(arg0->work[3]);
        return;
    }

    arg0->work[0]++;
}

// Reset the coin change pop-ups.
void MBDCoinChangeInit(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        mbdCoinChangeSpr[i] = -1;
        mbdCoinChangeState[i] = 0;
        for (j = 0; j < 2; j++) {
            mbdCoinChangeDigitSpr[i][j] = -1;
        }
    }
}

// Remove one player's coin change pop-up.
void MBDCoinChangeKill(s32 arg0) {
    s32 i;

    if (mbdCoinChangeSpr[arg0] != -1) {
        HuSprGrpKill(mbdCoinChangeSpr[arg0]);
        mbdCoinChangeSpr[arg0] = -1;
    }
    if (mbdCoinChangeState[arg0] != 0) {
        omDelObj(mbdCoinChangeState[arg0]);
        mbdCoinChangeState[arg0] = 0;
    }

    for (i = 0; i < UNK_SIZE2; i++) {
        if (mbdCoinChangeDigitSpr[arg0][i] != -1) {
            HuSprKill(mbdCoinChangeDigitSpr[arg0][i]);
            mbdCoinChangeDigitSpr[arg0][i] = -1;
        }
    }
}

// Remove all coin change pop-ups.
void MBDCoinChangeKillAll(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        MBDCoinChangeKill(i);
    }
}

#define N81_OBJ ((omObjData **)mbdCoinChangeState)
extern f32 mbdCoinChangePosTbl[][2];
void sMBDCoinChangeMain(omObjData *);
// Build the sprites: coin icon, sign and up to three digits (amount limited to +-999).
void sMBDCoinChangeExec(s32 arg0, s32 arg1, s32 x, s32 y) {
    Vec sp18;
    f32 sp28[2];
    omObjData *temp_v0;
    omObjData **temp_v1;
    s16 temp_v0_2;
    s32 var_s1;
    s32 var_s2;
    void *temp_v0_3;
    s32 i;

    if (mbdCoinChangeSpr[arg0] == -1) {
        if (arg1 < -999) {
            arg1 = -999;
        }
        if (arg1 > 999) {
            arg1 = 999;
        }
        if (arg1 == 0) {
            HuAudFXPlay(0x203);
        }
        N81_OBJ[arg0] = omAddObj(-0x8000, 0, 0, -1, sMBDCoinChangeMain);
        N81_OBJ[arg0]->work[0] = 0;
        N81_OBJ[arg0]->rot.x = arg1;
        N81_OBJ[arg0]->trans.y = 0.0f;
        N81_OBJ[arg0]->scale.x = 1.0f;
        N81_OBJ[arg0]->scale.y = 2.0f;
        N81_OBJ[arg0]->work[3] = arg0;
        N81_OBJ[arg0]->work[1] = 6;
        mbdCoinChangeSpr[arg0] = temp_v0_2 = HuSprGrpCreate(6, 5);
        temp_v0_3 = DataRead(0x00130112);
        mbdCoinChangeDigitSpr[arg0][0] = HuSprResRead(temp_v0_3);
        DataClose(temp_v0_3);

        if (arg1 > 0) {
            temp_v0_3 = DataRead(0x00130213);
        } else {
            temp_v0_3 = DataRead(0x00130214);
        }

        mbdCoinChangeDigitSpr[arg0][1] = HuSprResRead(temp_v0_3);
        DataClose(temp_v0_3);
        HuSprResSet(temp_v0_2, 1, mbdCoinChangeDigitSpr[arg0][0], 0);
        HuSprPriSet(temp_v0_2, 1, 0x2010U);
        HuSprAttrSet(temp_v0_2, 1, 0x1000);

        var_s2 = 2;
        HuSprResSet(temp_v0_2, 2, mbdCoinChangeDigitSpr[arg0][1], 0);
        HuSprAnmModeSet(temp_v0_2, 2, 1);

        if (arg1 > 0) {
            HuSprAnmSet(temp_v0_2, var_s2, 0xA, 0);
        } else {
            HuSprAnmSet(temp_v0_2, var_s2, 0xB, 0);
        }

        HuSprPriSet(temp_v0_2, var_s2, 0x2010);
        HuSprAttrSet(temp_v0_2, var_s2, 0x1000);

        var_s2++;
        arg1 = (arg1 < 0) ? -arg1 : arg1;

        if (arg1 >= 100) {
            HuSprResSet(temp_v0_2, var_s2, mbdCoinChangeDigitSpr[arg0][1], 0);
            HuSprAnmModeSet(temp_v0_2, var_s2, 1);
            HuSprAnmSet(temp_v0_2, var_s2, (arg1 / 100), 0);
            HuSprPriSet(temp_v0_2, var_s2, 0x2010);
            HuSprAttrSet(temp_v0_2, var_s2, 0x1000);
            var_s2++;
        }

        if (arg1 >= 10) {
            HuSprResSet(temp_v0_2, var_s2, mbdCoinChangeDigitSpr[arg0][1], 0);
            HuSprAnmModeSet(temp_v0_2, var_s2, 1);
            HuSprAnmSet(temp_v0_2, var_s2, ((arg1 / 10) % 10), 0);
            HuSprPriSet(temp_v0_2, var_s2, 0x2010U);
            HuSprAttrSet(temp_v0_2, var_s2, 0x1000);
            var_s2 += 1;
        }

        arg1 = arg1 % 10;

        HuSprResSet(temp_v0_2, var_s2, mbdCoinChangeDigitSpr[arg0][1], 0);
        HuSprAnmModeSet(temp_v0_2, var_s2, 1);
        HuSprAnmSet(temp_v0_2, var_s2, arg1, 0);
        HuSprPriSet(temp_v0_2, var_s2, 0x2010U);
        HuSprAttrSet(temp_v0_2, var_s2, 0x1000);
        var_s2++;

        if (x == -1 && y == -1) {
            if (mbdCoinChangeMode != 0) {
                sp18.x = GwPlayer[arg0].player_obj->coords.x;
                sp18.y = GwPlayer[arg0].player_obj->coords.y + 30.0f;
                sp18.z = GwPlayer[arg0].player_obj->coords.z;
                MBDCamera3Dto2D(&sp18, sp28);
                HuSprPosSet(temp_v0_2, 0, sp28[0], sp28[1]);
            } else {
                HuSprPosSet(temp_v0_2, 0, mbdCoinChangePosTbl[arg0][0], mbdCoinChangePosTbl[arg0][1]);
            }
        } else {
            HuSprPosSet(temp_v0_2, 0, x, y);
        }

        var_s1 = (var_s2 - 2);
        var_s1 = -(var_s1 * 8);

        for (i = 1; i < var_s2; i++) {
            HuSprPosSet(temp_v0_2, i, var_s1, 0);
            var_s1 += 16;
        }

        for (; var_s2 < 6; var_s2++) {
            HuSprAttrSet(temp_v0_2, var_s2, 0x8000);
        }
    }
}

// Show it over the player's status box.
void MBDCoinChangeStatusCreate(s32 arg0, s32 arg1) {
    mbdCoinChangeMode = 0;
    sMBDCoinChangeExec(arg0, arg1, -1, -1);
}

// Show it over the player on the board.
void MBDCoinChangeCreate(s32 arg0, s32 arg1) {
    mbdCoinChangeMode = 1;
    sMBDCoinChangeExec(arg0, arg1, -1, -1);
}

// Show a coin change at a given screen position.
void MBDCoinChangePosCreate(s32 arg0, s32 arg1, s32 x, s32 y) {
    mbdCoinChangeMode = 2;
    mbdCoinChangePos[arg0][0] = x;
    mbdCoinChangePos[arg0][1] = y;
    sMBDCoinChangeExec(arg0, arg1, x, y);
}
