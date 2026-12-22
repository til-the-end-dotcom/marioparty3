#include "common.h"
#include "game/window.h"

typedef struct MgModeGMes {
    /* 0x00 */ u8 mesNo;
    /* 0x01 */ u8 stat;
    /* 0x02 */ s8 unk02;
    /* 0x03 */ u8 unk03;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 len;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s16 strGId[16];
    /* 0x40 */ s16 strSprId[16];
} MgModeGMes; // GAMEMES from gamemes.c
extern MgModeGMes mgmode_NameInitData1;
void GMesSprKill(MgModeGMes *);

typedef struct MgModeMdlSlot {
    s32 mdl;
    u8 pad[0x20];
} MgModeMdlSlot; // sizeof 0x24
extern s16 mgmode_Models[];
extern MgModeMdlSlot mgmode_SeriesSetupData4[];
extern u8 mgmode_SeriesSetupData2[];
extern u8 mgmode_SeriesSetupData3[];
extern u8 mgmode_SeriesSetupData5[];
extern void *mgmode_Views;
extern f32 mgmode_SceneSetupData6;
extern s16 mgmode_SeriesSetupData6;
extern s16 mgmode_SeriesSetupData7;
extern s16 mgmode_SeriesSetupData8;
extern s16 mgmode_BattleSetupData9;
extern s16 mgmode_BattleSetupData10;
extern s16 mgmode_SceneSetupData5;
extern u8 mgmode_ViewNo;
extern s8 mgmode_ExitRequestF;
extern s16 mgmode_ExitType;
extern s32 mgmode_SeriesSetupData1;
extern s16 mgmode_MesWin;
extern s16 mgmode_SceneSetupData3;
extern s16 mgmode_ControllerNo;
extern u16 D_800D5558_main[4];
s32 HuCharDataIdTableGet(s16, s32, s32);
s32 Hu3DModelObjGroupGet(s16, char *);
void Hu3DMtxCopy(void *, void *);
void Hu3DMtxRotApply(void *, f32, f32, f32);
void mgmode_SeriesGameGuyIn(void);
void mgmode_SeriesStart(void);
void mgmode_SeriesGameGuyOut(void);
s32 mgmode_SeriesNextShow(void);
void mgmode_PlayerWalkOut(void);
void mgmode_NameInit(void);
void mgmode_SpotlightInit(void);
void mgmode_ModelsCreate(void *);
void mgmode_ViewSet(s32);
void mgmode_ViewMove(s32, s32, s32, s32);
void mgmode_CursorJump(s32);
void mgmode_CursorPlacesSet(void *);
void mgmode_CursorSpeedSet(s32);
void mgmode_CursorPlaceSet(s32);
void mgmode_CursorDispSet(s32);
s16 mgmode_SparklesCreate(f32, f32, f32, f32);
s16 HuWinStatGet(s16);
s32 HuWinChoiceWait(s16, s16, s32);
void HuWinPortraitOpen(s16);
void HuWinPortraitClose(s16, s16);

extern s32 mgmode_CoinBoxCreateData1;

void mgmode_SprSetKill(s32);

extern s32 mgmode_BoardPopUpData1;
void mgmode_NumberDraw(s32, s16, s16, s16);

s32 mgmode_SprSetCreate(void *);
extern u8 mgmode_CoinBoxCreateData2[];
void mgmode_CoinBoxSet(s16);

extern void *mgmode_SpotlightInitData1[3];

void mgmode_SprSetDispOff(s32, s16);

// Game Guy's room: a single player series where coins are bet on each mini-game.
// Models here: 0 to 3 the room, 4 Game Guy, 8 the player's character, 15 a book, 17 the
// shadow under the player, 18 the coin stand. mgmode_BattleSetupData11 is mgmode_Models + 4
// and mgmode_PayoutShowData2 is mgmode_Models + 8.
// Set up the room.
void mgmode_SeriesSetup(void) {
    s16 size[2];
    s32 mdl;
    s16 i;
    s16 choice;
    s16 flag;

    HuWinMesRangeSizeGet(size, 0x5800, 0x5813);
    mgmode_MesWin = HuWinPortraitCreate(-1, (320 - size[0]) / 2, 224 - size[1], size[0], size[1], 0);
    HuWinPadMaskSet(mgmode_MesWin, 1 << mgmode_ControllerNo);
    HuWinPriSet(mgmode_MesWin, 10);
    mgmode_NameInit();
    mgmode_SpotlightInit();
    mgmode_Views = mgmode_SeriesSetupData2;
    mgmode_SceneSetupData6 = 2500.0f;
    mgmode_SeriesSetupData7 = GwPlayer[mgmode_SceneSetupData3].chr;
    mgmode_SeriesSetupData4[0].mdl = HuCharDataIdGet(mgmode_SeriesSetupData7, 0xA1);
    mgmode_SeriesSetupData4[1].mdl = HuCharDataIdGet(mgmode_SeriesSetupData7, 2);
    mgmode_SeriesSetupData4[2].mdl = HuCharDataIdGet(mgmode_SeriesSetupData7, 0x33);
    mgmode_SeriesSetupData4[3].mdl = HuCharDataIdGet(mgmode_SeriesSetupData7, 0x3A);
    mgmode_SeriesSetupData4[4].mdl = HuCharDataIdGet(mgmode_SeriesSetupData7, 0x2F);
    mgmode_SeriesSetupData4[5].mdl = HuCharDataIdGet(mgmode_SeriesSetupData7, 0x37);
    mgmode_SeriesSetupData4[6].mdl = HuCharDataIdGet(mgmode_SeriesSetupData7, 0x9B);
    mgmode_ModelsCreate(mgmode_SeriesSetupData4 - 8);
    Hu3DModelCameraSet(mgmode_Models[4], 2);
    Hu3DModelCameraSet(mgmode_Models[8], 2);
    mgmode_SeriesSetupData6 = HuCharTexAnimLoad(mgmode_Models[8], 1, mgmode_SeriesSetupData7, HuCharDataIdTableGet(mgmode_SeriesSetupData7, 1, 0));
    Hu3DModelDynamicFree(mgmode_Models[8]);
    Hu3DModelAttrChange(mgmode_Models[18], 0x180, 0);
    Hu3DModelRemakeStatic(mgmode_Models[18]);
    Hu3DModelDynamicFree(mgmode_Models[18]);
    Hu3DModelPosSet(mgmode_Models[18], -208.0f, 0.0f, -332.0f);
    Hu3DModelCameraSet(mgmode_Models[15], 2);
    mgmode_SeriesSetupData8 = mgmode_SparklesCreate(2.0f, 400.0f, -332.0f, 50.0f);
    mdl = Hu3DModelObjGroupGet(mgmode_Models[0], "door");
    Hu3DMtxCopy(mgmode_SeriesSetupData5, (void *)(mdl + 0x58));
    if (omovlevtno == 3) {
        Hu3DMotionSet(mgmode_Models[4], mgmode_BattleSetupData10);
        Hu3DMotionAttrChange(mgmode_Models[4], 2, 2);
        mgmode_ViewSet(0);
        WipeCreateIn(0xFF, 0);
        mdl = Hu3DModelObjGroupGet(mgmode_Models[0], "door");
        RepeatVibrator(mgmode_ControllerNo, 5, 0, 5);
        HuAudFXPlay(0x2EB);
        for (i = 0; i < 19; i++) {
            HuPrcVSleep();
            Hu3DMtxCopy((void *)(mdl + 0x58), mgmode_SeriesSetupData5);
            Hu3DMtxRotApply((void *)(mdl + 0x58), 0.0f, i * 5, 0.0f);
        }
        mgmode_ViewMove(1, 10, 1, -1);
        HuPrcSleep(5);
        Hu3DMtxCopy((void *)(mdl + 0x58), mgmode_SeriesSetupData5);
        mgmode_ViewMove(2, 20, 1, -1);
        HuAudFXPlay(0x2A1);
    } else {
        mgmode_SceneSetupData5 = 1;
        if (mgmode_SeriesNextShow() != 0) {
            mgmode_SeriesStart();
            mgmode_PlayerWalkOut();
        }
        mgmode_SeriesGameGuyOut();
        if (mgmode_SeriesSetupData1 != 0) {
            HuAudSeqPlay(0x4D);
        }
        Hu3DMotionSet(mgmode_Models[4], mgmode_BattleSetupData10);
        Hu3DMotionAttrChange(mgmode_Models[4], 2, 2);
        mgmode_SceneSetupData5 = 0;
    }
    mgmode_CursorPlacesSet(mgmode_SeriesSetupData3);
    mgmode_CursorJump(0);
    mgmode_CursorDispSet(1);
    HuWinMesSet(mgmode_MesWin, 0x5800, -1, -1);
    HuWinPortraitOpen(mgmode_MesWin);
    while (1) {
        HuPrcVSleep();
        mgmode_CursorSpeedSet(5);
        switch (mgmode_ViewNo) {
            case 2:
                flag = 0;
                if (D_800D5558_main[mgmode_ControllerNo] & 0x8000) {
                    HuAudFXPlay(2);
                    Hu3DMotionShiftSet(mgmode_Models[4], mgmode_BattleSetupData9, 0, 8, 2);
                    mgmode_CursorDispSet(0);
                    while (1) {
                        HuWinMesSet(mgmode_MesWin, 0x5803, -1, -1);
                        while (HuWinStatGet(mgmode_MesWin) != 0) {
                            HuPrcVSleep();
                        }
                        HuWinMesSet(mgmode_MesWin, 0x5804, -1, -1);
                        while (HuWinStatGet(mgmode_MesWin) != 0) {
                            HuPrcVSleep();
                        }
                        if ((s16)HuWinChoiceWait(mgmode_MesWin, 0, 0) != 0) {
                            choice = -1;
                            break;
                        }
                        HuWinMesSet(mgmode_MesWin, 0x5805, -1, -1);
                        while (HuWinStatGet(mgmode_MesWin) != 0) {
                            HuPrcVSleep();
                        }
                        choice = HuWinChoiceWait(mgmode_MesWin, 0, 0);
                        if (choice != -1) {
                            if (choice == 0) {
                                HuWinMesSet(mgmode_MesWin, 0x5806, -1, -1);
                                while (HuWinStatGet(mgmode_MesWin) != 0) {
                                    HuPrcVSleep();
                                }
                            }
                            break;
                        }
                    }
                    if (choice != -1) {
                        HuWinMesSet(mgmode_MesWin, 0x5807, -1, -1);
                        while (HuWinStatGet(mgmode_MesWin) != 0) {
                            HuPrcVSleep();
                        }
                        mgmode_SeriesGameGuyIn();
                    }
                    mgmode_CursorDispSet(1);
                    HuWinMesSet(mgmode_MesWin, 0x5800, -1, -1);
                    HuWinPortraitOpen(mgmode_MesWin);
                } else if ((D_800C9520_main[mgmode_ControllerNo] & 0x200) || (D_800D5558_main[mgmode_ControllerNo] & 0x4000)) {
                    HuAudFXPlay(1);
                    HuWinPortraitClose(mgmode_MesWin, 0);
                    mgmode_CursorSpeedSet(20);
                    mgmode_CursorPlaceSet(1);
                    mgmode_ViewMove(3, 20, 1, -1);
                    flag = 1;
                } else if (D_800C9520_main[mgmode_ControllerNo] & 0x100) {
                    HuAudFXPlay(1);
                    HuWinPortraitClose(mgmode_MesWin, 0);
                    mgmode_CursorSpeedSet(30);
                    mgmode_CursorPlaceSet(1);
                    mgmode_ViewMove(5, 15, 0, -1);
                    mgmode_ViewMove(3, 15, 1, -1);
                    flag = 1;
                }
                if (flag) {
                    HuWinMesSet(mgmode_MesWin, 0x5801, -1, -1);
                    HuWinPortraitOpen(mgmode_MesWin);
                }
                break;
            case 3:
                flag = 0;
                if (D_800D5558_main[mgmode_ControllerNo] & 0x8000) {
                    HuAudFXPlay(2);
                    HuWinMesSet(mgmode_MesWin, 0x5802, -1, -1);
                    while (HuWinStatGet(mgmode_MesWin) != 0) {
                        HuPrcVSleep();
                    }
                    if ((s16)HuWinChoiceWait(mgmode_MesWin, 0, 0) != 0) {
                        HuWinMesSet(mgmode_MesWin, 0x5801, -1, -1);
                        while (HuWinStatGet(mgmode_MesWin) != 0) {
                            HuPrcVSleep();
                        }
                        break;
                    } else {
                        mgmode_CursorDispSet(0);
                        HuWinPortraitClose(mgmode_MesWin, 0);
                        HuPrcSleep(10);
                        mdl = Hu3DModelObjGroupGet(mgmode_Models[0], "door");
                        RepeatVibrator(mgmode_ControllerNo, 5, 0, 5);
                        HuAudFXPlay(0x2EB);
                        for (i = 0; i < 19; i++) {
                            HuPrcVSleep();
                            Hu3DMtxCopy((void *)(mdl + 0x58), mgmode_SeriesSetupData5);
                            Hu3DMtxRotApply((void *)(mdl + 0x58), 0.0f, i * 5, 0.0f);
                        }
                        mgmode_ViewMove(4, 20, 1, -1);
                        mgmode_ExitRequestF = 1;
                        mgmode_ExitType = 0x80;
                        HuAudSeqFadeOut(60);
                        while (1) {
                            HuPrcVSleep();
                        }
                    }
                } else if (D_800C9520_main[mgmode_ControllerNo] & 0x100) {
                    HuAudFXPlay(1);
                    HuWinPortraitClose(mgmode_MesWin, 0);
                    mgmode_CursorSpeedSet(20);
                    mgmode_CursorPlaceSet(0);
                    mgmode_ViewMove(2, 20, 1, -1);
                    flag = 1;
                } else if (D_800C9520_main[mgmode_ControllerNo] & 0x200) {
                    HuAudFXPlay(1);
                    HuWinPortraitClose(mgmode_MesWin, 0);
                    mgmode_CursorSpeedSet(30);
                    mgmode_CursorPlaceSet(0);
                    mgmode_ViewMove(5, 15, 0, -1);
                    mgmode_ViewMove(2, 15, 1, -1);
                    flag = 1;
                }
                if (flag) {
                    HuWinMesSet(mgmode_MesWin, 0x5800, -1, -1);
                    HuWinPortraitOpen(mgmode_MesWin);
                }
                break;
        }
        if (HmfModelData[mgmode_Models[4]].unk02 != mgmode_BattleSetupData10 && HmfModelData[mgmode_Models[4]].unk04 != mgmode_BattleSetupData10) {
            Hu3DMotionShiftSet(mgmode_Models[4], mgmode_BattleSetupData10, 0, 8, 2);
        }
    }
}

extern s16 mgmode_BattleSetupData11[];
extern s16 mgmode_PlayersWalkOutData1;
void mgmode_PlayerWalkIn(void);

// Hop Game Guy onto the coin stand, walk the player in, run the series, then undo both.
void mgmode_SeriesGameGuyIn(void) {
    s16 i;
    f32 t;
    f32 r;

    HuWinPortraitClose(mgmode_MesWin, 0);
    Hu3DModelAttrChange(mgmode_BattleSetupData11[14], 4, 0);
    Hu3DModelScaleSet(mgmode_BattleSetupData11[14], 1.0f, 0.0f, 1.0f);
    mgmode_ViewMove(6, 20, 1, -1);
    r = 144.0f;
    Hu3DModelPosSet(mgmode_BattleSetupData11[0], -352.0f, 637.5f, -332.0f);
    Hu3DMotionShiftSet(mgmode_BattleSetupData11[0], mgmode_PlayersWalkOutData1, 0, 10, 0);
    for (i = 0; i < 11; i++) {
        if (i < 6) {
            Hu3DModelScaleSet(mgmode_BattleSetupData11[14], 1.0f, sindf(i / 5.0f * 90.0f), 1.0f);
        }
        t = i / 10.0f * 90.0f;
        HmfModelData[mgmode_BattleSetupData11[0]].pos.x = sindf(t) * r + -352.0;
        HmfModelData[mgmode_BattleSetupData11[0]].pos.y = cosdf(t) * 200.0f + 63.75f;
        HmfModelData[mgmode_BattleSetupData11[0]].rot.y = cosdf(t) * 75.0f + 15.0f;
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(mgmode_BattleSetupData11[0], mgmode_BattleSetupData9, 0, 8, 2);
    HuAudFXPlay(0x51A);
    mgmode_PlayerWalkIn();
    mgmode_SeriesStart();
    mgmode_PlayerWalkOut();
    mgmode_SeriesGameGuyOut();
}

extern s16 D_800D1F2C_main;
extern s32 D_800CE298_main;
extern s16 D_800CE29C_main;
extern s16 D_800D1FE0_main;
extern s16 D_800CB894_main;
void mgmode_SeriesListMake(void);
void mgmode_CoinBoxCreate(s32);
extern s16 mgmode_SceneStartData13;
extern s16 mgmode_SceneStartData12;
s16 mgmode_GameRoll(void);
s16 mgmode_BetInput(void);

// Start a series: make the list and take the bet.
void mgmode_SeriesStart(void) {
    s16 i;

    D_800D1FE0_main = 10;
    D_800D1F2C_main = 0;
    mgmode_SeriesListMake();
    mgmode_CoinBoxCreate(D_800D1FE0_main);
    HuPrcVSleep();
    mgmode_BoardPopUp(1);
    HuWinMesSet(mgmode_MesWin, 0x5808, -1, -1);
    HuWinPortraitOpen(mgmode_MesWin);
    D_800CE29C_main = mgmode_GameRoll();
    HuWinInsertMesSet(mgmode_MesWin, D_800CE29C_main + 0x4700, 0);
    HuWinMesSet(mgmode_MesWin, 0x580A, -1, -1);
    while (HuWinStatGet(mgmode_MesWin) != 0) {
        HuPrcVSleep();
    }
    HuWinMesSet(mgmode_MesWin, 0x580B, -1, -1);
    D_800CB894_main = -1;
    do {
        D_800CB894_main = mgmode_BetInput();
        if (D_800CB894_main < 0) {
            HuWinMesSet(mgmode_MesWin, 0x5813, -1, -1);
            while (HuWinStatGet(mgmode_MesWin) != 0) {
                HuPrcVSleep();
            }
            if ((s16)HuWinChoiceWait(mgmode_MesWin, 0, 0) == 0) {
                return;
            }
            HuWinMesSet(mgmode_MesWin, 0x580B, -1, -1);
        }
    } while (D_800CB894_main < 0);
    D_800D1FE0_main -= D_800CB894_main;
    GwPlayer[0].gameCoin = D_800CB894_main;
    GwPlayer[0].group = 0;
    for (i = 1; i < 4; i++) {
        GwPlayer[i].group = 1;
    }
    _SetFlag(0xD);
    GwSystem.minigame_index = ((u8 *)&D_800CE298_main)[5] + 1;
    omOvlHisChg(0, 0x69, 5, 0x84);
    mgmode_ExitRequestF = 1;
    mgmode_SceneStartData13 = 0x70;
    mgmode_SceneStartData12 = 0;
    mgmode_ExitType = 2;
    while (TRUE) {
        HuPrcVSleep();
    }
}

extern s16 mgmode_SeriesPictureSpr;
extern s16 mgmode_PlayersWalkInData1;
void mgmode_NameKill(void);
void mgmode_CoinsRowHide(void);
void mgmode_PictureKill(void);
void mgmode_BoardHide(void);
void mgmode_CoinBoxKill(void);

// Hop Game Guy down and take the coin stand away.
void mgmode_SeriesGameGuyOut(void) {
    s16 i;
    f32 t;
    f32 r;

    HuWinPortraitClose(mgmode_MesWin, 0);
    mgmode_NameKill();
    mgmode_CoinsRowHide();
    mgmode_PictureKill();
    mgmode_SeriesPictureSpr = -1;
    mgmode_BoardHide();
    mgmode_CoinBoxKill();
    HuAudFXPlay(0x519);
    Hu3DMotionShiftSet(mgmode_BattleSetupData11[0], mgmode_PlayersWalkInData1, 0, 8, 0);
    r = 144.0f;
    for (i = 0; i < 9; i++) {
        if (i < 6) {
            Hu3DModelScaleSet(mgmode_BattleSetupData11[14], 1.0f, cosdf(i / 5.0f * 90.0f), 1.0f);
        }
        t = i / 8.0f * 90.0f;
        HmfModelData[mgmode_BattleSetupData11[0]].pos.x = cosdf(t) * r + -352.0;
        HmfModelData[mgmode_BattleSetupData11[0]].pos.y = sindf(t) * 100.0f + 63.75f;
        HmfModelData[mgmode_BattleSetupData11[0]].rot.y = -sindf(t) * 100.0f + 15.0f;
        HuPrcVSleep();
    }
    Hu3DModelPosSet(mgmode_BattleSetupData11[0], -436.0f, 0.0f, 92.0f);
    HmfModelData[mgmode_BattleSetupData11[0]].rot.y = 100.0f;
    Hu3DMotionShiftSet(mgmode_BattleSetupData11[0], mgmode_BattleSetupData9, 0, 8, 0);
    mgmode_ViewMove(2, 20, 1, -1);
    Hu3DModelAttrChange(mgmode_BattleSetupData11[14], 4, 4);
}

extern u16 empstrline;
extern s16 mgmode_SeriesListMakeData1[];
extern u8 mgmode_SeriesListMakeData2[];
extern u8 mgmode_SeriesListMakeData3[];
#define MGQ_LIST ((s16 *)&empstrline + 4)

// Make a random list of eight mini-game types without repeats in a row.
void mgmode_SeriesListMake(void) {
    u8 cnt[4] = { 0, 0, 0, 0 };
    s16 i;
    s16 tries;
    s16 r;

    tries = 0;
    do {
        for (i = 0; i < 4; i++) {
            cnt[i] = 0;
        }
        r = (u8)(rand8() & 3);
        MGQ_LIST[0] = r;
        cnt[r]++;
        for (i = 1; i < 8; i++) {
            do {
                r = (u8)(rand8() & 3);
            } while (MGQ_LIST[i - 1] == r);
            cnt[r]++;
            if (mgmode_SeriesListMakeData2[r] < cnt[r]) {
                break;
            }
            MGQ_LIST[i] = r;
        }
        if (i == 8 && MGQ_LIST[0] != MGQ_LIST[7]) {
            break;
        }
        tries++;
    } while (tries < 100);
    if (tries == 100) {
        for (i = 0; i < 8; i++) {
            MGQ_LIST[i] = mgmode_SeriesListMakeData3[i];
        }
    }
    for (i = 0; i < 8; i++) {
        MGQ_LIST[i] = mgmode_SeriesListMakeData1[MGQ_LIST[i]];
    }
}

extern s32 D_800D1FDC_main;
#define MGQ_MG D_800CE29C_main
#define MGQ_COIN D_800D1FE0_main
extern u16 D_800A6D46_main[];
extern s32 mgmode_SeriesNextShowData1;
extern s16 mgmode_SeriesNextShowData2;
extern s16 mgmode_SeriesNextShowData3;
void espAttrSet(u16, s32);
void espPosSet(u16 spriteId, s16 x, s16 y);
void espPriSet(u16, s32);
s32 mgmode_SeriesContinueAsk(void);
void mgmode_BoardPopUp(s32);
void mgmode_PayoutShow(void);
void mgmode_MotionEndWait(s16);
void mgmode_BoardDigitsHide(void);
void mgmode_PictureFadeOut(void);
void mgmode_BookDropIn(void);
void mgmode_SpotlightShow(void);
void mgmode_NameShow(s32, s32, s32);
u16 mgmode_PictureCreate(void);
void mgmode_PictureLoad(s32);
void mgmode_FlagsRestore(void);
void Hu3DModelAttrChange(s16 arg0, s32 arg1, s32 arg2);
void Hu3DMotionShiftSet(s16, s16, s16, s16, s16);
s32 HuAudFXPlayPlayer(s16 arg0, s16 arg1);
s32 HuWinAttrGet(s16);
void HuWinInsertMesSet(s16 win_id, u32 arg1, s8 arg2);

// Show the next mini-game of the series.
s32 mgmode_SeriesNextShow(void) {
    s16 first = 0;
    s16 i;
    s16 ret;

    D_800D1F2C_main++;
    D_800D1F2C_main %= 8;
    mgmode_ViewSet(6);
    mgmode_BoardPopUp(0);
    mgmode_SeriesPictureSpr = mgmode_PictureCreate();
    espPriSet(mgmode_SeriesPictureSpr, 15);
    espAttrSet(mgmode_SeriesPictureSpr, 0x5008);
    espPosSet(mgmode_SeriesPictureSpr, 0xB8, 0x84);
    mgmode_PictureLoad(D_800A6D46_main[MGQ_MG * 10] & 0x7FF);
    mgmode_NameShow(MGQ_MG + 0x4700, 0xB8, 0x3E);
    mgmode_CoinBoxCreate(MGQ_COIN);
    Hu3DModelPosSet(mgmode_BattleSetupData11[0], -208.0f, 63.75f, -332.0f);
    HmfModelData[mgmode_BattleSetupData11[0]].rot.y = 15.0f;
    Hu3DModelAttrChange(mgmode_BattleSetupData11[4], 4, 0);
    Hu3DModelPosSet(mgmode_BattleSetupData11[4], 2.0f, 0.0f, -332.0f);
    Hu3DModelAttrChange(mgmode_BattleSetupData11[13], 4, 0);
    Hu3DModelPosSet(mgmode_BattleSetupData11[13], 2.0f, 63.75f, -332.0f);
    WipeCreateIn(0xFF, 10);
    Hu3DModelAttrChange(mgmode_BattleSetupData11[14], 4, 0);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mgmode_PictureFadeOut();
    HuWinMesSet(mgmode_MesWin, 0x580C, -1, -1);
    HuWinPortraitOpen(mgmode_MesWin);
    mgmode_PayoutShow();
    while (!(D_800D5558_main[mgmode_ControllerNo] & 0xC000)) {
        HuPrcVSleep();
    }
    if (MGQ_COIN <= 0) {
        HuWinMesSet(mgmode_MesWin, 0x5811, -1, -1);
        while (HuWinStatGet(mgmode_MesWin) != 0) {
            HuPrcVSleep();
        }
        Hu3DMotionShiftSet(mgmode_BattleSetupData11[4], mgmode_SeriesNextShowData3, 0, 4, 0);
        HuAudFXPlayPlayer(GwPlayer[0].chr + 0x26C, 0);
        HuWinMesSet(mgmode_MesWin, 0x5812, -1, -1);
        while (HuWinStatGet(mgmode_MesWin) != 0) {
            HuPrcVSleep();
        }
        ret = HuWinChoiceWait(mgmode_MesWin, 0, 0);
        mgmode_MotionEndWait(8);
        mgmode_BoardDigitsHide();
        Hu3DMotionShiftSet(mgmode_BattleSetupData11[4], mgmode_SeriesNextShowData2, 0, 8, 2);
        if (ret == 0) {
            mgmode_CoinBoxKill();
            HuWinPortraitClose(mgmode_MesWin, 0);
            return 1;
        }
    } else if (MGQ_COIN >= 1000) {
        omAddPrcObj(mgmode_SpotlightShow, 0x3F00, 0x800, 0);
        HuWinMesSet(mgmode_MesWin, 0x580D, -1, -1);
        while (HuWinStatGet(mgmode_MesWin) != 0) {
            HuPrcVSleep();
        }
        while (mgmode_SeriesNextShowData1 == 0) {
            HuPrcVSleep();
        }
        mgmode_SeriesNextShowData1 = 0;
        if (_CheckFlag(0x1F) != 0) {
            HuWinInsertMesSet(mgmode_MesWin, GwPlayer[mgmode_SceneSetupData3].chr + 0x1C00, 0);
            HuWinMesSet(mgmode_MesWin, 0x5810, -1, -1);
            while (HuWinStatGet(mgmode_MesWin) != 0) {
                HuPrcVSleep();
            }
        } else {
            _SetFlag(0x1F);
            HuWinMesSet(mgmode_MesWin, 0x580E, -1, -1);
            while (HuWinStatGet(mgmode_MesWin) != 0) {
                HuPrcVSleep();
            }
            mgmode_BookDropIn();
            HuWinMesSet(mgmode_MesWin, 0x580F, -1, -1);
            while (HuWinStatGet(mgmode_MesWin) != 0) {
                HuPrcVSleep();
            }
            HuWinInsertMesSet(mgmode_MesWin, GwPlayer[mgmode_SceneSetupData3].chr + 0x1C00, 0);
            HuWinMesSet(mgmode_MesWin, 0x5810, -1, -1);
            while (HuWinStatGet(mgmode_MesWin) != 0) {
                HuPrcVSleep();
            }
            mgmode_MotionEndWait(8);
            first = 1;
        }
        mgmode_BoardDigitsHide();
        mgmode_PlayerWalkOut();
        HuAudSeqFadeOut(60);
        mgmode_SeriesSetupData1 = 1;
        if (first != 0) {
            mgmode_FlagsRestore();
            return 0;
        }
        return 0;
    } else {
        if (!(D_800D5558_main[mgmode_ControllerNo] & 0x4000) || (HuAudFXPlay(4), mgmode_SeriesContinueAsk() == 0)) {
            Hu3DMotionShiftSet(mgmode_BattleSetupData11[4], mgmode_SeriesNextShowData2, 0, 10, 2);
            HuWinMesSet(mgmode_MesWin, 0x5809, -1, -1);
            while (HuWinStatGet(mgmode_MesWin) != 0) {
                HuPrcVSleep();
            }
            if (HuWinAttrGet(mgmode_MesWin) & 8) {
                HuWinPortraitOpen(mgmode_MesWin);
            }
            mgmode_BoardDigitsHide();
            MGQ_MG = mgmode_GameRoll();
            HuWinInsertMesSet(mgmode_MesWin, MGQ_MG + 0x4700, 0);
            HuWinMesSet(mgmode_MesWin, 0x580A, -1, -1);
            while (HuWinStatGet(mgmode_MesWin) != 0) {
                HuPrcVSleep();
            }
            if (HuWinAttrGet(mgmode_MesWin) & 8) {
                HuWinPortraitOpen(mgmode_MesWin);
            }
            if (!(D_800CC69C_main[mgmode_MesWin].unkA8 & 0x4000) || (HuAudFXPlay(4), mgmode_SeriesContinueAsk() == 0)) {
                HuWinMesSet(mgmode_MesWin, 0x580B, -1, -1);
                if (HuWinAttrGet(mgmode_MesWin) & 8) {
                    HuWinPortraitOpen(mgmode_MesWin);
                }
                D_800CB894_main = -1;
                do {
                    D_800CB894_main = mgmode_BetInput();
                    if (D_800CB894_main < 0) {
                        if (mgmode_SeriesContinueAsk() != 0) {
                            goto cancel;
                        }
                        HuWinMesSet(mgmode_MesWin, 0x580B, -1, -1);
                        if (HuWinAttrGet(mgmode_MesWin) & 8) {
                            HuWinPortraitOpen(mgmode_MesWin);
                        }
                    }
                } while (D_800CB894_main < 0);
                MGQ_COIN -= D_800CB894_main;
                GwPlayer[0].gameCoin = D_800CB894_main;
                GwPlayer[0].group = 0;
                for (i = 1; i < 4; i++) {
                    GwPlayer[i].group = 1;
                }
                _SetFlag(0xD);
                GwSystem.minigame_index = ((u8 *)&D_800CE298_main)[5] + 1;
                omOvlHisChg(0, 0x69, 5, 0x84);
                mgmode_ExitRequestF = 1;
                mgmode_SceneStartData13 = 0x70;
                mgmode_SceneStartData12 = 0;
                mgmode_ExitType = 2;
                while (TRUE) {
                    HuPrcVSleep();
                }
            }
        }
    cancel:
        mgmode_BoardDigitsHide();
        Hu3DMotionShiftSet(mgmode_BattleSetupData11[4], mgmode_SeriesNextShowData2, 0, 8, 2);
    }
    mgmode_PlayerWalkOut();
    return 0;
}

void HuWinKill(s16);
s32 HuWinPortraitCreate(s16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u16 arg5);
void HuWinPadMaskSet(s16, s16);

// Ask whether to go on; return 1 to continue.
s32 mgmode_SeriesContinueAsk(void) {
    s16 size[2];
    s16 win;
    s16 ret;
    s32 res;

    res = 0;
    HuWinMesSet(mgmode_MesWin, 0x5813, -1, -1);
    while (HuWinStatGet(mgmode_MesWin) != 0) {
        HuPrcVSleep();
    }
    if ((s16)HuWinChoiceWait(mgmode_MesWin, 0, 0) == 0) {
        if (((s16 *)&D_800D1FDC_main)[2] < 11) {
            res = 1;
        } else {
            HuWinPortraitClose(mgmode_MesWin, 0);
            HuWinMesMaxSizeGet(1, size, 0x5814);
            win = HuWinPortraitCreate(-1, (320 - size[0]) / 2, 224 - size[1], size[0], size[1], 0);
            HuWinPadMaskSet(win, 1 << mgmode_ControllerNo);
            HuWinPortraitOpen(win);
            HuWinMesSet(win, 0x5814, -1, -1);
            while (HuWinStatGet(win) != 0) {
                HuPrcVSleep();
            }
            ret = HuWinChoiceWait(win, 0, 0);
            HuWinPortraitClose(win, 0);
            HuWinKill(win);
            if (ret == 0) {
                res = 1;
            }
        }
    }
    return res;
}

extern u8 mgmode_BoardPopUpData2[];
void mgmode_SprSetPri(s32, s16, u16);
void mgmode_SprSetScale(s32, s32, f32, f32);

// Make the series sign pop up.
void mgmode_BoardPopUp(s32 anim) {
    s16 i;
    f32 t;
    f32 sy;
    f32 sx;

    if (mgmode_BoardPopUpData1 == -1) {
        mgmode_BoardPopUpData1 = mgmode_SprSetCreate(mgmode_BoardPopUpData2);
        if (anim) {
            HuAudFXPlay(0x243);
            mgmode_SprSetScale(mgmode_BoardPopUpData1, 0, 0.0f, 0.0f);
            HuPrcSleep(5);
            for (i = 0; i < 11; i++) {
                t = i / 10.0f;
                sx = sindf(t * 90.0f);
                sy = cosdf(t * 270.0f + 90.0f);
                if (sy < 0.0f) {
                    sy = -sy;
                }
                mgmode_SprSetScale(mgmode_BoardPopUpData1, 0, sx, sy);
                HuPrcVSleep();
            }
        }
        mgmode_SprSetPri(mgmode_BoardPopUpData1, 0, 20);
    }
}


// Shrink the series sign away.
void mgmode_BoardHide(void) {
    f32 s;
    s16 i;

    HuAudFXPlay(0x244);
    for (i = 0; i < 11; i++) {
        s = cosdf(i / 10.0f * 90.0f);
        mgmode_SprSetScale(mgmode_BoardPopUpData1, 0, s, s);
        HuPrcVSleep();
    }
    mgmode_SprSetKill(mgmode_BoardPopUpData1);
    mgmode_BoardPopUpData1 = -1;
}

extern s16 mgmode_PlayersWalkInData2;
extern s16 mgmode_PayoutShowData1;
extern s16 mgmode_PayoutShowData2[];
void mgmode_PayoutSet(s16, s16, s16);
void mgmode_CoinsRowSet(s16);
void mgmode_CoinsRowPlace(s16, s16, s16);
void mgmode_SprSetPos(s32, s32, s32, s32);
void mgmode_SprSetDispOn(s32, s32);

// Count up the coins won.
void mgmode_PayoutShow(void) {
    s16 bet;
    s16 mult;
    s16 i;

    bet = D_800CB894_main;
    mult = GwPlayer[0].bonusCoin;
    mgmode_SprSetDispOn(mgmode_BoardPopUpData1, 1);
    mgmode_SprSetPos(mgmode_BoardPopUpData1, 1, 0xB8, 0x2E);
    mgmode_SprSetDispOn(mgmode_BoardPopUpData1, 2);
    mgmode_SprSetPos(mgmode_BoardPopUpData1, 2, 0xB8, 0x62);
    mgmode_CoinsRowPlace(0xB8, 0x7A, MGQ_COIN);
    mgmode_PayoutSet(bet, 0, 0);
    mgmode_CoinsRowSet(MGQ_COIN);
    mgmode_CoinBoxSet(MGQ_COIN);
    HuPrcSleep(10);
    for (i = 0; i <= mult; i++) {
        mgmode_PayoutSet(bet, i, bet * i);
        mgmode_CoinsRowSet(MGQ_COIN + bet * i);
        mgmode_CoinBoxSet(MGQ_COIN + bet * i);
        HuAudFXPlay(9);
        HuPrcSleep(2);
    }
    MGQ_COIN += mult * bet;
    if (mult == 0) {
        Hu3DMotionShiftSet(mgmode_PayoutShowData2[0], mgmode_PlayersWalkInData2, 0, 8, 0);
        HuAudFXPlayPlayer(GwPlayer[0].chr + 0x287, 0);
    } else {
        Hu3DMotionShiftSet(mgmode_PayoutShowData2[0], mgmode_PayoutShowData1, 0, 8, 0);
        HuAudFXPlayPlayer(GwPlayer[0].chr + 0x275, 0);
    }
    mgmode_MotionEndWait(8);
}

// Wait for a model's motion to finish.
void mgmode_MotionEndWait(s16 i) {
    while (Hu3DMotionShiftTimeGet(mgmode_Models[i]) != -1.0f || HmfModelData[mgmode_Models[i]].unk40 < D_800CCF58_main[HmfModelData[mgmode_Models[i]].unk02].unk02) {
        HuPrcVSleep();
    }
}

// Shrink the numbers on the sign away.
void mgmode_BoardDigitsHide(void) {
    s16 i;
    s16 j;
    f32 s;

    for (i = 0; i < 10; i++) {
        s = 1.0f - i / 10.0f;
        for (j = 1; j < 21; j++) {
            mgmode_SprSetScale(mgmode_BoardPopUpData1, j, s, s);
        }
        HuPrcVSleep();
    }
    for (j = 1; j < 21; j++) {
        mgmode_SprSetDispOff(mgmode_BoardPopUpData1, j);
        mgmode_SprSetScale(mgmode_BoardPopUpData1, j, 1.0f, 1.0f);
    }
}

void mgmode_SprSetBank(s32, s16, s16);

// Write the bet, the multiplier and the total.
void mgmode_PayoutSet(s16 a, s16 b, s16 c) {
    s16 i;

    if (c >= 10000) {
        c = 9999;
    }
    mgmode_NumberDraw(mgmode_BoardPopUpData1, 3, a, 3);
    for (i = 0; i < 3; i++) {
        mgmode_SprSetPos(mgmode_BoardPopUpData1, (s16)(i + 3), (s16)(i * 16 + 104), 70);
    }
    mgmode_NumberDraw(mgmode_BoardPopUpData1, 8, b, 2);
    for (i = 0; i < 2; i++) {
        mgmode_SprSetPos(mgmode_BoardPopUpData1, (s16)(i + 8), (s16)(i * 16 + 168), 70);
    }
    mgmode_NumberDraw(mgmode_BoardPopUpData1, 11, c, 4);
    for (i = 0; i < 4; i++) {
        mgmode_SprSetPos(mgmode_BoardPopUpData1, (s16)(i + 11), (s16)(i * 16 + 216), 70);
    }
    mgmode_SprSetDispOn(mgmode_BoardPopUpData1, 7);
    mgmode_SprSetPos(mgmode_BoardPopUpData1, 7, 152, 70);
    mgmode_SprSetDispOn(mgmode_BoardPopUpData1, 10);
    mgmode_SprSetBank(mgmode_BoardPopUpData1, 10, 3);
    mgmode_SprSetPos(mgmode_BoardPopUpData1, 10, 200, 70);
}

typedef struct MgModeTblEntry {
    s32 unk_00;
    u8 type;
    u8 unk_05;
    u16 flags;
    char unk_08[0xC];
} MgModeTblEntry;
extern MgModeTblEntry minigameInfoTbl[];
void espTPLvlSet(u16, s16);

// Pick a random mini-game with a spinning display.
s16 mgmode_GameRoll(void) {
    s16 i;
    s16 r;
    s16 prev;
    s16 mg;

    if (mgmode_SeriesPictureSpr == -1) {
        mgmode_SeriesPictureSpr = mgmode_PictureCreate();
        espPriSet(mgmode_SeriesPictureSpr, 15);
        espAttrSet(mgmode_SeriesPictureSpr, 0x5008);
        espPosSet(mgmode_SeriesPictureSpr, 0xB8, 0x84);
        for (i = 0; i < 10; i++) {
            espTPLvlSet(mgmode_SeriesPictureSpr, i / 10.0f * 255.0f);
            HuPrcVSleep();
        }
    }
    prev = -1;
    r = (u8)(rand8() & 3);
    mgmode_PictureLoad(minigameInfoTbl[mgmode_SeriesListMakeData1[r]].flags & 0x7FF);
    mgmode_NameShow(mgmode_SeriesListMakeData1[r] + 0x4700, 0xB8, 0x3E);
    for (i = 0; i < 30; i++) {
        HuPrcVSleep();
        if (r == prev) {
            do {
                r = (u8)(rand8() & 3);
            } while (r == prev);
        }
        prev = r;
        mgmode_NameKill();
        mgmode_PictureLoad(minigameInfoTbl[mgmode_SeriesListMakeData1[r]].flags & 0x7FF);
        mgmode_NameShow(mgmode_SeriesListMakeData1[r] + 0x4700, 0xB8, 0x3E);
        HuAudFXPlay(0x104);
    }
    HuPrcVSleep();
    mg = (&empstrline)[4 + D_800D1F2C_main];
    mgmode_NameKill();
    mgmode_PictureLoad(minigameInfoTbl[mg].flags & 0x7FF);
    mgmode_NameShow(mg + 0x4700, 0xB8, 0x3E);
    HuPrcVSleep();
    HuAudFXPlay(0x105);
    return mg;
}


// Let the player choose the number of coins to bet.
s16 mgmode_BetInput(void) {
    s16 n;
    s16 d;

    n = 0;
    mgmode_CoinsRowPlace(0xB8, 0x7E, 0);
    while (TRUE) {
        HuPrcVSleep();
        if ((D_800D5558_main[mgmode_ControllerNo] & 0x8000) && n != 0) {
            HuAudFXPlay(0x247);
            break;
        }
        if (D_800D5558_main[mgmode_ControllerNo] & 0x4000) {
            HuAudFXPlay(4);
            n = -1;
            break;
        }
        if (D_800D0590_main[mgmode_ControllerNo] & 0x200) {
            d = 10;
        } else if (D_800D0590_main[mgmode_ControllerNo] & 0x100) {
            d = -10;
        } else if (D_800D0590_main[mgmode_ControllerNo] & 0x800) {
            d = 1;
        } else if (D_800D0590_main[mgmode_ControllerNo] & 0x400) {
            d = -1;
        } else {
            d = 0;
        }
        if (d != 0) {
            HuAudFXPlay(0x246);
        }
        if ((n == MGQ_COIN || n == 100) && d > 0) {
            n = 0;
        } else if (n + d >= 100 || MGQ_COIN < n + d) {
            n = MGQ_COIN;
            if (n > 100) {
                n = 100;
            }
        } else if (n + d < 0) {
            n = MGQ_COIN;
            if (n > 100) {
                n = 100;
            }
        } else {
            n += d;
        }
        mgmode_CoinsRowSet(n);
        mgmode_CoinBoxSet(MGQ_COIN - n);
    }
    return n;
}

// Fade out the mini-game picture.
void mgmode_PictureFadeOut(void) {
    s16 i;
    s16 a;

    for (i = 0; i < 10; i++) {
        a = (1.0f - i / 10.0f) * 255.0f;
        espTPLvlSet(mgmode_SeriesPictureSpr, a);
        mgmode_NameTPLvlSet(a);
        HuPrcVSleep();
    }
    mgmode_NameKill();
    mgmode_PictureKill();
    mgmode_SeriesPictureSpr = -1;
}

extern s16 mgmode_BookDropPlayerMotion;
void HuMtxTransF(f32 (*)[4], f32, f32, f32);

// Drop a book down to the player with a sparkle, the first time a series is completed (flag 0x1F).
void mgmode_BookDropIn(void) {
    s16 model;
    s16 eff;
    s16 i;
    f32 y;
    f32 scale;

    model = mgmode_PayoutShowData2[7];
    eff = HuParticleEmitterCreate(0xB0004, 0x2A9);
    Hu3DModelCameraSet(eff, 2);
    HuParticleEmitterWidthSet(eff, 50.0f);
    HuParticleEmitterParamSet(eff, 2.0f, 20.0f, 0.0f);
    Hu3DMotionShiftSet(mgmode_PayoutShowData2[0], mgmode_SeriesNextShowData2, 0, 8, 0);
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelPosSet(model, 2.0f, 500.0f, -382.0f);
    HuParticleEmitterPosSet(eff, 2.0f, 500.0f, -332.0f);
    Hu3DModelRotSet(model, 30.0f, 80.0f, 3.0f);
    HuMtxTransF(HmfModelData[model].mtx, 0.0f, 0.0f, 20.0f);
    scale = 1.0f;
    HuAudFXPlay(0x249);
    for (i = 0; i < 51; i++) {
        y = (1.0f - sindf(i / 50.0f * 90.0f)) * 400.0f + 100.0f;
        HmfModelData[model].pos.y = y;
        HuParticleEmitterPosSet(eff, 2.0f, y + 30.0f, -332.0f);
        if (i == 10) {
            Hu3DMotionShiftSet(mgmode_PayoutShowData2[0], mgmode_BookDropPlayerMotion, 0, 8, 0);
        }
        if (i == 40) {
            Hu3DMotionShiftSet(mgmode_PayoutShowData2[0], mgmode_PayoutShowData1, 0, 8, 0);
            RepeatVibrator(mgmode_ControllerNo, 20, 0, 20);
        }
        if (i >= 31) {
            scale -= 0.1f;
            if (scale < 0.0f) {
                scale = 0.0f;
            }
            Hu3DModelScaleSet(model, scale, scale, scale);
        }
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(model, 4, 4);
    HuParticleEmitterKill(eff);
}

extern s16 mgmode_SpotlightShowData1;
extern s16 mgmode_SpotlightShowData2;
void mgmode_SpotlightClear(void);
void mgmode_SpotlightDraw(f32, f32);
void mgmode_SparklesOn(s16);
void mgmode_SparklesOff(s16);

// Darken the screen with a spotlight.
void mgmode_SpotlightShow(void) {
    s16 i;

    mgmode_SeriesNextShowData1 = 0;
    HuAudFXPlay(0x248);
    mgmode_SpotlightClear();
    HuSprAttrReset(mgmode_SpotlightShowData1, 0, 0x8000);
    for (i = 0; i < 31; i++) {
        if (i == 15) {
            mgmode_SparklesOn(mgmode_SeriesSetupData8);
        }
        if (i == 25) {
            Hu3DMotionShiftSet(mgmode_BattleSetupData11[4], mgmode_SpotlightShowData2, 0, 8, 0);
            HuAudFXPlayPlayer(GwPlayer[0].chr + 0x263, 0);
        }
        HuSprAlphaSet(mgmode_SpotlightShowData1, 0, i / 30.0f * 220.0f);
        mgmode_SpotlightDraw(186.0f, sindf(i / 30.0f * 90.0f) * 10.0f);
        HuPrcVSleep();
    }
    mgmode_MotionEndWait(8);
    mgmode_SeriesNextShowData1 = 1;
    while (mgmode_SeriesNextShowData1 != 0) {
        HuPrcVSleep();
    }
    for (i = 0; i < 11; i++) {
        HuSprAlphaSet(mgmode_SpotlightShowData1, 0, (1.0f - i / 30.0f) * 220.0f);
        HuPrcVSleep();
    }
    HuSprAttrSet(mgmode_SpotlightShowData1, 0, 0x8000);
    mgmode_SparklesOff(mgmode_SeriesSetupData8);
    omDelPrcObj(NULL);
}

extern s16 mgmode_PlayerWalkMotion;
void mgmode_ModelPosCopy(s16, s16);

// Walk the player's character in.
void mgmode_PlayerWalkIn(void) {
    u16 shadow;
    s16 model;
    s16 i;
    f32 dx;
    f32 dz;
    f32 rot;
    f32 t;
    f32 ex;

    model = mgmode_PayoutShowData2[0];
    shadow = mgmode_PayoutShowData2[9];
    dx = 198.0f;
    dz = 210.0f;
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(shadow, 4, 0);
    Hu3DMotionSet(model, mgmode_PlayerWalkMotion);
    Hu3DMotionAttrChange(model, 2, 2);
    rot = atan2df(dx, dz) + 180.0f;
    Hu3DModelPosSet(model, 200.0f, 0.0f, -122.0f);
    Hu3DModelRotSet(model, 0.0f, rot, 0.0f);
    for (i = 0; i < 16; i++) {
        t = 1.0f - i / 15.0f;
        ex = 2.0f;
        Hu3DModelPosSet(model, dx * t + ex, 0.0f, dz * t + -332.0f);
        mgmode_ModelPosCopy(shadow, model);
        if (i < 12 && i % 5 == 0) {
            HuAudFXPlayPlayer(GwPlayer[0].chr + 0x29, 0);
        }
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, mgmode_SeriesNextShowData2, 0, 8, 2);
    for (i = 0; i < 9; i++) {
        t = 1.0f - i / 8.0f;
        HmfModelData[model].rot.y = t * rot;
        HuPrcVSleep();
    }
}


// Walk the player's character out.
void mgmode_PlayerWalkOut(void) {
    u16 shadow;
    s16 model;
    s16 i;
    f32 dx;
    f32 dz;
    f32 rot;
    f32 t;
    f32 ex;

    model = mgmode_PayoutShowData2[0];
    shadow = mgmode_PayoutShowData2[9];
    dx = -198.0f;
    dz = -210.0f;
    Hu3DMotionShiftSet(mgmode_PayoutShowData2[0], mgmode_PlayerWalkMotion, 0, 8, 2);
    rot = atan2df(dx, dz) + 180.0f;
    for (i = 0; i < 9; i++) {
        t = i / 8.0f;
        HmfModelData[model].rot.y = t * rot;
        HuPrcVSleep();
    }
    for (i = 0; i < 16; i++) {
        t = 1.0f - i / 15.0f;
        ex = 200.0f;
        Hu3DModelPosSet(model, dx * t + ex, 0.0f, dz * t + -122.0f);
        mgmode_ModelPosCopy(shadow, model);
        if (i < 12 && i % 5 == 0) {
            HuAudFXPlayPlayer(GwPlayer[0].chr + 0x29, 0);
        }
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(model, 4, 4);
    Hu3DModelAttrChange(shadow, 4, 4);
}

// Place the coin counter sprites.
void mgmode_CoinsRowPlace(s16 x, s16 y, s16 val) {
    s16 i;
    s16 x0;

    x0 = x - 40;
    mgmode_SprSetPos(mgmode_BoardPopUpData1, 15, x0, y);
    mgmode_SprSetDispOn(mgmode_BoardPopUpData1, 15);
    mgmode_SprSetPos(mgmode_BoardPopUpData1, 16, (s16)(x - 24), y);
    mgmode_SprSetDispOn(mgmode_BoardPopUpData1, 16);
    for (i = 0; i < 4; i++) {
        mgmode_SprSetPos(mgmode_BoardPopUpData1, (s16)(i + 17), (s16)(x0 + (s16)(i * 16 + 32)), y);
    }
    mgmode_CoinsRowSet(val);
}

// Write the number of coins.
void mgmode_CoinsRowSet(s16 arg0) {
    mgmode_NumberDraw(mgmode_BoardPopUpData1, 0x11, arg0, 4);
}

// Hide the coin counter.
void mgmode_CoinsRowHide(void) {
    s16 i;

    mgmode_SprSetDispOff(mgmode_BoardPopUpData1, 15);
    mgmode_SprSetDispOff(mgmode_BoardPopUpData1, 16);
    for (i = 0; i < 4; i++) {
        mgmode_SprSetDispOff(mgmode_BoardPopUpData1, i + 17);
    }
}

// Create the small coin box.
void mgmode_CoinBoxCreate(s32 arg0) {
    if (mgmode_CoinBoxCreateData1 == -1) {
        mgmode_CoinBoxCreateData1 = mgmode_SprSetCreate(mgmode_CoinBoxCreateData2);
        mgmode_CoinBoxSet(arg0);
    }
}

// Write the coins in the small box.
void mgmode_CoinBoxSet(s16 arg0) {
    mgmode_NumberDraw(mgmode_CoinBoxCreateData1, 2, arg0, 4);
}


// Show a number with digit sprites.
void mgmode_NumberDraw(s32 grp, s16 base, s16 val, s16 n) {
    char buf[8];
    s16 off;
    s16 i;
    s16 idx;

    if (val >= 10000) {
        val = 9999;
    }
    sprintf(buf, "%4d", val);
    off = 4 - n;
    for (i = 0; i < n; i++) {
        if ((u8)buf[off + i] < '0') {
            mgmode_SprSetDispOff(grp, base + i);
        } else {
            idx = base + i;
            mgmode_SprSetDispOn(grp, idx);
            mgmode_SprSetBank(grp, idx, (u8)(buf[off + i] & 0xF));
        }
    }
}

// Delete the small coin box.
void mgmode_CoinBoxKill(void) {
    mgmode_SprSetKill(mgmode_CoinBoxCreateData1);
    mgmode_CoinBoxCreateData1 = -1;
}

// Forget the sprites of the mini-game name.
void mgmode_NameInit(void) {
    s16 i;

    for (i = 0; i < 16; i++) {
        mgmode_NameInitData1.strSprId[i] = mgmode_NameInitData1.strGId[i] = -1;
    }
}

extern u8 mgmode_NameShowData1[];
void GMesStrCreate(MgModeGMes *, u8 *, s32, s32, s32);

// Write the name of a mini-game with sprites.
void mgmode_NameShow(s32 mes, s32 x, s32 y) {
    u8 *str;
    s16 len;
    s16 i;
    s16 n;

    str = HuStrRead((void *)mes);
    len = strlen(str);
    n = 0;
    for (i = 0; i <= len; i++) {
        if (str[i] >= '0') {
            mgmode_NameShowData1[n++] = str[i];
        }
    }
    mgmode_NameShowData1[n] = 0;
    HuStrFree(str);
    mgmode_NameInitData1.len = n;
    GMesStrCreate(&mgmode_NameInitData1, mgmode_NameShowData1, 0, -1, -1);
    for (i = 0; i < mgmode_NameInitData1.len; i++) {
        HuSprPriSet(mgmode_NameInitData1.strGId[0], i + 1, 10);
        HuSprScaleSet(mgmode_NameInitData1.strGId[0], i + 1, 0.7f, 1.0f);
    }
    HuSprPosSet(mgmode_NameInitData1.strGId[0], 0, x, y);
}

// Delete the name sprites.
void mgmode_NameKill(void) {
    s16 i;

    if (mgmode_NameInitData1.strGId[0] != -1) {
        GMesSprKill(&mgmode_NameInitData1);
        for (i = 0; i < 16; i++) {
            mgmode_NameInitData1.strSprId[i] = mgmode_NameInitData1.strGId[i] = -1;
        }
    }
}

// Set how solid the name is.
void mgmode_NameTPLvlSet(u16 attr) {
    s16 i;

    for (i = 0; i < mgmode_NameInitData1.len; i++) {
        HuSprAlphaSet(mgmode_NameInitData1.strGId[0], i + 1, attr);
    }
}

extern s16 mgmode_SpotlightInitData2;
void *HuMemAllocTag(s32 size, s16 tag);
void HuMemFree(void *data);

// Create the spotlight image.
void mgmode_SpotlightInit(void) {
    HuSprite *spr;

    mgmode_SpotlightInitData2 = espFileLoad(0x12003D);
    mgmode_SpotlightShowData1 = HuSprGrpCreate(5, 0);
    HuSprResSet(mgmode_SpotlightShowData1, 0, mgmode_SpotlightInitData2, 0);
    HuSprAttrReset(mgmode_SpotlightShowData1, 0, 0xFFFF);
    HuSprAttrSet(mgmode_SpotlightShowData1, 0, 0x9008);
    HuSprPosSet(mgmode_SpotlightShowData1, 0, 160, 120);
    HuSprPriSet(mgmode_SpotlightShowData1, 0, 15);
    HuSprScaleSet(mgmode_SpotlightShowData1, 0, 1.0f, 2.0f);
    spr = HuSprGet(mgmode_SpotlightShowData1, 0);
    HuMemFree(spr->unk_84->unk00->unk00);
    mgmode_SpotlightInitData1[0] = HuMemAllocTag(0x4B00, 0x7918);
    mgmode_SpotlightInitData1[1] = HuMemAllocTag(0x4B00, 0x7918);
    mgmode_SpotlightInitData1[2] = HuMemAllocTag(0x4B00, 0x7918);
    spr->unk_84->unk00->unk00 = mgmode_SpotlightInitData1[0];
    mgmode_SpotlightClear();
}

// Reset the spotlight images.
void mgmode_SpotlightClear(void) {
    memset(mgmode_SpotlightInitData1[0], 0xFF, 0x4B00);
    memset(mgmode_SpotlightInitData1[1], 0xFF, 0x4B00);
    memset(mgmode_SpotlightInitData1[2], 0xFF, 0x4B00);
}

extern u8 D_800D2008_main;
#define PIX_SET(buf, row, x, v)                           \
    {                                                     \
        u8 *pp = &(buf)[((row) + (x)) / 2];               \
        u8 cc = *pp;                                      \
        *pp = ((x) & 1) ? (cc & 0xF0) : (cc & 0xF);       \
        cc = *pp;                                         \
        *pp = ((x) & 1) ? (cc | (v)) : (cc | ((v) << 4)); \
    }
#define PIXB(buf, i, x, v)                                \
    {                                                     \
        u8 *pp = &(buf)[(i) / 2];                         \
        u8 cc;                                            \
        *pp &= ((x) & 1) ? 0xF0 : 0xF;                    \
        cc = *pp;                                         \
        *pp = ((x) & 1) ? (cc | (v)) : (cc | ((v) << 4)); \
    }

// Draw the cone of the spotlight into its image.
void mgmode_SpotlightDraw(f32 cx, f32 ang) {
    u8 *p;
    u8 c;
    s16 y;
    s16 x;
    s16 l;
    s16 r;
    f32 s;
    f32 w;

    p = ((u8 *)mgmode_SpotlightInitData1[D_800D2008_main]);
    s = sindf(ang);
    for (y = 0; y < 120; y++) {
        w = s * (y + 100);
        l = cx - w;
        r = cx + w;
        for (x = 0; x < 320; x++) {
            if (l < x && x < r) {
                c = *p;
                *p = (x & 1) ? (c & 0xF0) : (c & 0xF);
            } else {
                c = *p;
                *p = (x & 1) ? (c | 0xF) : (c | 0xF0);
            }
            p += x & 1;
        }
        PIXB(((u8 *)mgmode_SpotlightInitData1[D_800D2008_main]), y * 320 + l - 1, l - 1, 0xA);
        PIXB(((u8 *)mgmode_SpotlightInitData1[D_800D2008_main]), y * 320 + r + 1, r + 1, 0xA);
        PIX_SET(((u8 *)mgmode_SpotlightInitData1[D_800D2008_main]), y * 320, l, 4);
        PIX_SET(((u8 *)mgmode_SpotlightInitData1[D_800D2008_main]), y * 320, r, 4);
    }
    HuSprGet(mgmode_SpotlightShowData1, 0)->unk_84->unk00->unk00 = mgmode_SpotlightInitData1[D_800D2008_main];
}
