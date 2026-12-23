#include "common.h"

void mgmode_ModelPosCopy(s16, s16);
extern s16 mgmode_GameGuyWalkMotion;
extern s16 mgmode_PlayerIdleMotions[];
extern s16 mgmode_TeamModels[];

extern s16 mgmode_TypeTotals[];
extern u8 mgmode_MonitorFaceTbl[][25];
extern s16 mgmode_TypeCounts[];
extern u16 empstrline;

#define MGS_ABS(x) ((x) < 0 ? -(x) : (x))
extern s16 mgmode_RuleCursorPlaces[][2];
extern s16 mgmode_RuleRowY[];
extern s16 omobjlast;
void mgmode_SprSetPos(s32, s16, s32, s32);
void mgmode_SprSetDispOn(s32, s16);
void mgmode_SprSetScale(s32, s32, f32, f32);
s16 mgmode_CursorNeighborFind(s16, s8);
void mgmode_DpadToStick(void);

void mgmode_SprSetScale(s32, s32, f32, f32);

extern s16 mgmode_GameCount;
extern s16 mgmode_GameType;
extern s16 mgmode_GameNo;
extern s16 omOutViewBack[];
extern s16 omobjlast;
extern s16 mgmode_TypeCounts[];
extern struct MgModeSpr mgmode_RuleSignSprDefs;
extern s16 mgmode_RuleSignRandomSpr;
extern s16 mgmode_PlayerMarks[];
extern u8 rmonRdbReadBuf[];
extern s16 mgmode_ExitEventNo;
extern s16 mgmode_ExitOvlNo;
extern u8 mgmode_ExitRequestF;
extern u16 mgmode_ExitType;
s32 mgmode_SprSetCreate(struct MgModeSpr *);
void mgmode_SprSetPos(s32, s16, s32, s32);
void mgmode_SprSetDispOn(s32, s16);
void mgmode_SprSetAttrSet(s32, s16, s32);
void mgmode_SprSetScale(s32, s32, f32, f32);
void mgmode_PictureKill(void);
void mgmode_RuleSignHide(void);
void mgmode_SprSetKill(s32);
void mgmode_PlayersWalkOut(s16);
s16 mgmode_RouletteShow(s16);
s16 mgmode_TeamMenuRun(s16);
void mgmode_TeamMenuClose(void);
s16 mgmode_RuleRowsOpen(s32);
void mgmode_RuleRowsClose(void);
s16 mgmode_TypeRowsShow(s32);
void mgmode_GameOrderShuffle(void);
void mgmode_TypeRowsHide(void);
void mgmode_PlayersWalkIn(s16);

#define MGS_ABS(x) ((x) < 0 ? -(x) : (x))
typedef struct MgModeXY {
    s16 x;
    s16 y;
} MgModeXY;
extern MgModeXY mgmode_TypeRowPlacesSrc[];
extern MgModeXY mgmode_TypeRowPlaces[];
extern omOvlHisData D_800D4190_main;
void mgmode_SprSetPos(s32, s16, s32, s32);
void mgmode_SprSetDispOn(s32, s16);
void mgmode_SprSetScale(s32, s32, f32, f32);
s16 mgmode_CursorNeighborFind(s16, s8);
void mgmode_DpadToStick(void);

typedef struct MgModeSpr {
    /* 0x00 */ s32 id;
    /* 0x04 */ u16 attr;
    /* 0x06 */ s16 x;
    /* 0x08 */ s16 y;
    /* 0x0A */ s16 pad;
} MgModeSpr; // sizeof 0xC

void mgmode_SprSetDispOff(s32, s16);
extern s32 mgmode_RuleSignSprs;
extern s16 mgmode_UsableTypeCount;
extern s16 mgmode_UsableTypes[];

typedef struct MgModeObj24 {
    /* 0x00 */ s32 dataNum;
    /* 0x04 */ char unk4[8];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ char unk10[4];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ char unk18[0xC];
} MgModeObj24; // sizeof 0x24
extern u8 mgmode_BattleViews[];
extern u8 mgmode_BattleCursorPlaces[];
extern u8 mgmode_ChrMotionTbl[];
extern MgModeObj24 mgmode_ModelPoses[];
extern u8 mgmode_DoorTexR[];
extern s16 mgmode_PlayerEyeAnims[];
extern s16 mgmode_PlayerChrs[];
extern s16 mgmode_PlayerSparkles[];
extern s16 mgmode_MesWin;
extern s16 mgmode_GameGuyMotionA;
extern s16 mgmode_GameGuyMotionB;
extern s16 mgmode_ControllerNo;
extern s16 mgmode_DepthClearF;
extern f32 mgmode_CameraFar;
extern u16 mgmode_Models[];
extern u16 mgmode_GameGuyModel;
extern s16 mgmode_TypeModels[];
extern void *mgmode_Views;
extern u8 mgmode_ViewNo;
extern u8 mgmode_ExitRequestF;
extern u16 mgmode_ExitType;
s32 HuCharDataIdTableGet(s16, s32, s32);
void Hu3DMtxRotApply(s32, f32, f32, f32);
s32 Hu3DModelObjGroupGet(s16, void *);
void Hu3DMtxCopy(s32, void *);
void mgmode_MatchPlay(void);
void mgmode_ModelsCreate(void *);
void mgmode_ViewSet(s32);
void mgmode_ViewMove(s32, s32, s32, s32);
void mgmode_CursorJump(s32);
void mgmode_CursorPlacesSet(void *);
void mgmode_CursorSpeedSet(s32);
void mgmode_CursorPlaceSet(s32);
void mgmode_CursorDispSet(s32);
s16 mgmode_SparklesCreate(f32, f32, s32, f32);
s32 mgmode_MatchContinue(void);

// Set up and run the match room, where Game Guy takes the rules and then gives out mini-games
// until a player or team has won enough of them.
void mgmode_BattleSetup(void) {
    s16 size[2];
    s16 chr;
    s16 i;
    s16 mdl;
    u16 mdl2;
    s32 door;
    s16 r;
    s16 flag;
    void *data;
    HmfModel *m;
    MgModeObj24 *p;

    mgmode_Views = mgmode_BattleViews;
    mgmode_CameraFar = 2500.0f;
    HuWinMesRangeSizeGet(size, 0x5600, 0x560E);
    mgmode_MesWin = HuWinPortraitCreate(-1, (320 - size[0]) / 2, 224 - size[1], size[0], size[1], 0);
    HuWinPadMaskSet(mgmode_MesWin, 1 << mgmode_ControllerNo);
    HuWinPriSet(mgmode_MesWin, 5);
    for (i = 0; i < 4; i++) {
        chr = mgmode_PlayerChrs[i] = GwPlayer[i].chr;
        mgmode_ModelPoses[i + 7].dataNum = HuCharDataIdGet(chr, 0xA1);
        mgmode_ModelPoses[i + 11].dataNum = HuCharDataIdGet(chr, 2);
        mgmode_ModelPoses[i + 15].dataNum = HuCharDataIdGet(chr, 0x33);
        mgmode_ModelPoses[i + 19].dataNum = HuCharDataIdGet(chr, 0x3A);
        mgmode_ModelPoses[i + 23].dataNum = HuCharDataIdGet(chr, 0x2F);
        mgmode_ModelPoses[i + 27].dataNum = HuCharDataIdGet(chr, mgmode_ChrMotionTbl[chr]);
        p = &mgmode_ModelPoses[i + 7];
        mgmode_PlayerSparkles[i] = mgmode_SparklesCreate(p->unkC, 400.0f, p->unk14, 30.0f);
    }
    mgmode_ModelsCreate(mgmode_ModelPoses);
    door = Hu3DModelObjGroupGet(mgmode_Models[0], "door");
    Hu3DMtxCopy((s32)mgmode_DoorTexR, (void *)(door + 0x58));
    Hu3DModelCameraSet(mgmode_Models[4], 2);
    Hu3DModelScaleSet(mgmode_Models[4], 0.7f, 0.7f, 0.7f);
    Hu3DModelScaleSet(mgmode_Models[31], 0.7f, 0.7f, 0.7f);
    for (i = 0; i < 4; i++) {
        mdl = mgmode_TypeModels[i];
        Hu3DModelCameraSet(mdl, 2);
        Hu3DModelAttrChange(mdl, 4, 4);
        Hu3DModelScaleSet(mdl, 0.7f, 0.7f, 0.7f);
        Hu3DModelScaleSet(mdl, 0.7f, 0.7f, 0.7f);
        mgmode_PlayerEyeAnims[i] = HuCharTexAnimLoad(mdl, 1, mgmode_PlayerChrs[i], HuCharDataIdTableGet(mgmode_PlayerChrs[i], 1, 0));
        Hu3DModelDynamicFree(mdl);
    }
    mdl2 = mgmode_Models[4];
    data = DataRead(0xA002A);
    HmfAnimCreate(HmfModelData[(s16)mdl2].hmf, data, 0, "c180n_0_DEF");
    DataClose(data);
    Hu3DModelRemakeStatic(mdl2);
    Hu3DModelDynamicFree(mdl2);
    if (omovlevtno != 4) {
        Hu3DMotionSet(mgmode_Models[4], mgmode_GameGuyMotionB);
        Hu3DMotionAttrChange(mgmode_Models[4], 2, 2);
        mgmode_ViewSet(0);
        WipeCreateIn(0xFF, 0);
        RepeatVibrator(mgmode_ControllerNo, 5, 0, 5);
        HuAudFXPlay(0x2EB);
        for (i = 0; i < 19; i++) {
            HuPrcVSleep();
            Hu3DMtxCopy(door + 0x58, mgmode_DoorTexR);
            Hu3DMtxRotApply(door + 0x58, 0.0f, -i * 5, 0.0f);
        }
        mgmode_ViewMove(1, 10, 1, -1);
        HuPrcSleep(5);
        Hu3DMtxCopy(door + 0x58, mgmode_DoorTexR);
        mgmode_ViewMove(5, 20, 1, -1);
        mgmode_CursorPlacesSet(mgmode_BattleCursorPlaces);
        mgmode_CursorJump(0);
        mgmode_CursorDispSet(1);
        HuWinMesSet(mgmode_MesWin, 0x5600, -1, -1);
        HuWinPortraitOpen(mgmode_MesWin);
    } else {
        mgmode_DepthClearF = 1;
        if (mgmode_MatchContinue() == 0) {
            mgmode_ViewMove(5, 10, 1, -1);
            HuAudSeqPlay(0x4C);
            mgmode_CursorPlacesSet(mgmode_BattleCursorPlaces);
            mgmode_CursorJump(0);
            mgmode_CursorDispSet(1);
            HuWinMesSet(mgmode_MesWin, 0x5600, -1, -1);
            HuWinPortraitOpen(mgmode_MesWin);
        } else {
            HuWinPortraitOpen(mgmode_MesWin);
            HuAudSeqPlay(0x4C);
            mgmode_MatchPlay();
        }
    }
    while (1) {
        HuPrcVSleep();
        mgmode_CursorSpeedSet(5);
        switch (mgmode_ViewNo) {
            case 5:
                if (HuPadBtnDown[mgmode_ControllerNo] & 0x8000) {
                    HuAudFXPlay(2);
                    Hu3DMotionShiftSet(mgmode_GameGuyModel, mgmode_GameGuyMotionA, 0, 8, 2);
                    mgmode_CursorDispSet(0);
                    HuAudFXPlay(0x299);
                    HuWinMesSet(mgmode_MesWin, 0x5603, -1, -1);
                    while (HuWinStatGet(mgmode_MesWin) != 0) {
                        HuPrcVSleep();
                    }
                    while (1) {
                        HuWinMesSet(mgmode_MesWin, 0x5604, -1, -1);
                        while (HuWinStatGet(mgmode_MesWin) != 0) {
                            HuPrcVSleep();
                        }
                        if ((s16)HuWinChoiceWait(mgmode_MesWin, 0, 0) != 0) {
                            r = -1;
                            break;
                        }
                        HuWinMesSet(mgmode_MesWin, 0x5605, -1, -1);
                        while (HuWinStatGet(mgmode_MesWin) != 0) {
                            HuPrcVSleep();
                        }
                        r = HuWinChoiceWait(mgmode_MesWin, 0, 0);
                        if (r != -1) {
                            if (r == 0) {
                                HuWinMesSet(mgmode_MesWin, 0x5606, -1, -1);
                                while (HuWinStatGet(mgmode_MesWin) != 0) {
                                    HuPrcVSleep();
                                }
                            }
                            break;
                        }
                    }
                    if (r == -1) {
                        mgmode_CursorDispSet(1);
                        HuWinMesSet(mgmode_MesWin, 0x5600, -1, -1);
                        while (HuWinStatGet(mgmode_MesWin) != 0) {
                            HuPrcVSleep();
                        }
                    } else {
                        mgmode_MatchPlay();
                    }
                } else {
                    flag = 0;
                    if ((ContBtnDown[mgmode_ControllerNo] & 0x200) || (HuPadBtnDown[mgmode_ControllerNo] & 0x4000)) {
                        HuAudFXPlay(1);
                        HuWinPortraitClose(mgmode_MesWin, 0);
                        mgmode_CursorSpeedSet(20);
                        mgmode_CursorPlaceSet(1);
                        mgmode_ViewMove(3, 20, 1, -1);
                        flag = 1;
                    }
                    if (ContBtnDown[mgmode_ControllerNo] & 0x100) {
                        HuAudFXPlay(1);
                        HuWinPortraitClose(mgmode_MesWin, 0);
                        mgmode_CursorSpeedSet(25);
                        mgmode_CursorPlaceSet(1);
                        mgmode_ViewMove(6, 10, 0, -1);
                        mgmode_ViewMove(3, 15, 1, -1);
                        flag = 1;
                    }
                    if (flag) {
                        HuWinMesSet(mgmode_MesWin, 0x5601, -1, -1);
                        HuWinPortraitOpen(mgmode_MesWin);
                    }
                }
                break;
            case 3:
                if (HuPadBtnDown[mgmode_ControllerNo] & 0x8000) {
                    HuAudFXPlay(2);
                    HuWinMesSet(mgmode_MesWin, 0x5602, -1, -1);
                    while (HuWinStatGet(mgmode_MesWin) != 0) {
                        HuPrcVSleep();
                    }
                    if ((s16)HuWinChoiceWait(mgmode_MesWin, 0, 0) != 0) {
                        HuWinMesSet(mgmode_MesWin, 0x5601, -1, -1);
                        while (HuWinStatGet(mgmode_MesWin) != 0) {
                            HuPrcVSleep();
                        }
                    } else {
                        mgmode_CursorDispSet(0);
                        HuWinPortraitClose(mgmode_MesWin, 0);
                        mgmode_ViewMove(3, 20, 1, -1);
                        door = Hu3DModelObjGroupGet(mgmode_Models[0], "door");
                        RepeatVibrator(mgmode_ControllerNo, 5, 0, 5);
                        HuAudFXPlay(0x2EB);
                        for (i = 0; i < 19; i++) {
                            HuPrcVSleep();
                            Hu3DMtxCopy(door + 0x58, mgmode_DoorTexR);
                            Hu3DMtxRotApply(door + 0x58, 0.0f, -i * 5, 0.0f);
                        }
                        mgmode_ViewMove(4, 20, 1, -1);
                        mgmode_ExitRequestF = 1;
                        mgmode_ExitType = 0x80;
                        HuAudSeqFadeOut(60);
                        while (1) {
                            HuPrcVSleep();
                        }
                    }
                } else {
                    flag = 0;
                    if (ContBtnDown[mgmode_ControllerNo] & 0x200) {
                        HuAudFXPlay(1);
                        HuWinPortraitClose(mgmode_MesWin, 0);
                        mgmode_CursorSpeedSet(25);
                        mgmode_CursorPlaceSet(0);
                        mgmode_ViewMove(6, 10, 0, -1);
                        mgmode_ViewMove(5, 15, 1, -1);
                        flag = 1;
                    }
                    if (ContBtnDown[mgmode_ControllerNo] & 0x100) {
                        HuAudFXPlay(1);
                        HuWinPortraitClose(mgmode_MesWin, 0);
                        mgmode_CursorSpeedSet(20);
                        mgmode_CursorPlaceSet(0);
                        mgmode_ViewMove(5, 20, 1, -1);
                        flag = 1;
                    }
                    if (flag) {
                        HuWinMesSet(mgmode_MesWin, 0x5600, -1, -1);
                        HuWinPortraitOpen(mgmode_MesWin);
                    }
                }
                break;
        }
        if (HmfModelData[(s16)mgmode_GameGuyModel].motionNo != mgmode_GameGuyMotionB && HmfModelData[(s16)mgmode_GameGuyModel].nextMotionNo != mgmode_GameGuyMotionB) {
            Hu3DMotionShiftSet(mgmode_GameGuyModel, mgmode_GameGuyMotionB, 0, 8, 2);
        }
    }
}

// Choose the rules of a match and start its first mini-game. Returns if the players back out
// before it starts.
void mgmode_MatchPlay(void) {
    HuWinMesSet(mgmode_MesWin, 0x5607, -1, -1);
    while (HuWinStatGet(mgmode_MesWin) != 0) {
        HuPrcVSleep();
    }
    mgmode_ViewMove(2, 10, 1, -1);
    mgmode_MatchSetupRun();
    mgmode_ViewMove(5, 10, 1, -1);
    mgmode_CursorPlacesSet(mgmode_BattleCursorPlaces);
    mgmode_CursorJump(0);
    mgmode_CursorDispSet(1);
    HuWinMesSet(mgmode_MesWin, 0x5600, -1, -1);
    while (HuWinStatGet(mgmode_MesWin) != 0) {
        HuPrcVSleep();
    }
}

// Pop up the rule sign and let the players choose the number of wins, the type of mini-game and
// the teams, then start the first mini-game.
void mgmode_MatchSetupRun(void) {
    s16 i;
    s16 state;
    s32 back;
    s16 r;
    f32 t;
    f32 s;
    f32 c;

    HuPrcSleep(3);
    mgmode_RuleSignSprs = mgmode_SprSetCreate(&mgmode_RuleSignSprDefs);
    mgmode_SprSetPos(mgmode_RuleSignSprs, 0, 180, 110);
    for (i = 0; i < 9; i++) {
        mgmode_SprSetDispOff(mgmode_RuleSignSprs, i);
        mgmode_SprSetAttrSet(mgmode_RuleSignSprs, i, 0x4000);
    }
    HuAudFXPlay(0x243);
    HuPrcSleep(5);
    mgmode_SprSetDispOn(mgmode_RuleSignSprs, 0);
    for (i = 0; i < 11; i++) {
        t = i / 10.0f;
        s = sindf(t * 90.0f);
        c = cosdf(t * 270.0f + 90.0f);
        if (c < 0.0f) {
            c = -c;
        }
        mgmode_SprSetScale(mgmode_RuleSignSprs, 0, s, c);
        HuPrcVSleep();
    }
    for (i = 0, mgmode_UsableTypeCount = 0; i < 5; i++) {
        if (mgmode_TypeCounts[i] >= 3) {
            mgmode_UsableTypes[mgmode_UsableTypeCount] = i;
            mgmode_UsableTypeCount++;
        }
    }
    mgmode_GameCount = 0;
    state = 0;
    back = 0;
    while (state != 4) {
        switch (state) {
            case 0:
                (&omobjlast)[4] = mgmode_RuleRowsOpen(back);
                if ((&omobjlast)[4] == -1) {
                    state = 4;
                    mgmode_RuleRowsClose();
                } else {
                    back = 0;
                    state++;
                }
                break;
            case 1:
                r = mgmode_TypeRowsShow(back);
                if (r == -1) {
                    back = 1;
                    mgmode_TypeRowsHide();
                    state--;
                } else {
                    mgmode_GameType = mgmode_UsableTypes[r];
                    if (mgmode_GameType != 1 && mgmode_GameType != 2) {
                        for (i = 0; i < 4; i++) {
                            GwPlayer[i].group = i;
                        }
                        state++;
                    }
                    state++;
                }
                break;
            case 2:
                HuWinMesSet(mgmode_MesWin, 0x560A, -1, -1);
                while (HuWinStatGet(mgmode_MesWin) != 0) {
                    HuPrcVSleep();
                }
                r = mgmode_TeamMenuRun(mgmode_GameType);
                mgmode_TeamMenuClose();
                if (r == 0) {
                    back = 1;
                    state--;
                } else {
                    state++;
                }
                break;
            case 3:
                for (i = 0; i < 4; i++) {
                    rmonRdbReadBuf[0x800 + i] = GwPlayer[i].group;
                }
                mgmode_PlayersWalkIn(mgmode_GameType);
                mgmode_GameOrderShuffle();
                HuWinMesSet(mgmode_MesWin, 0x560B, -1, -1);
                while (HuWinStatGet(mgmode_MesWin) != 0) {
                    HuPrcVSleep();
                }
                mgmode_GameNo = mgmode_RouletteShow(mgmode_GameType);
                HuPrcSleep(20);
                HuWinInsertMesSet(mgmode_MesWin, mgmode_GameNo + 0x4700, 0);
                HuWinMesSet(mgmode_MesWin, 0x560D, -1, -1);
                while (HuWinStatGet(mgmode_MesWin) != 0) {
                    HuPrcVSleep();
                }
                HuWinMesSet(mgmode_MesWin, 0x560E, -1, -1);
                while (HuWinStatGet(mgmode_MesWin) != 0) {
                    HuPrcVSleep();
                }
                r = HuWinChoiceWait(mgmode_MesWin, 0, 0);
                if (r == -1) {
                    mgmode_PlayersWalkOut(mgmode_GameType);
                    mgmode_PictureKill();
                    mgmode_RuleSignRandomSpr = -1;
                    state -= 2;
                    if (mgmode_GameType == 1 || mgmode_GameType == 2) {
                        state++;
                    }
                    break;
                }
                if (r == 0) {
                    GwSystem.show_minigame_explanations = 1;
                } else {
                    GwSystem.show_minigame_explanations = 0;
                }
                _SetFlag(0xD);
                for (i = 0; i < 4; i++) {
                    mgmode_PlayerMarks[i + 1] = 0;
                }
                GwSystem.minigame_index = mgmode_GameNo + 1;
                omOutViewBack[2] = 100;
                omOvlHisChg(0, 0x69, 4, 0x84);
                mgmode_ExitRequestF = 1;
                mgmode_ExitOvlNo = 0x70;
                mgmode_ExitEventNo = 0;
                mgmode_ExitType = 2;
                if (mgmode_GameType == 0 || mgmode_GameType == 3) {
                    for (i = 0; i < 4; i++) {
                        GwPlayer[i].star = mgmode_PlayerMarks[i + 1];
                        GwPlayer[i].coin = rand8() & 0xF;
                    }
                }
                while (TRUE) {
                    HuPrcVSleep();
                }
        }
    }
    mgmode_RuleSignHide();
    mgmode_PictureKill();
    mgmode_RuleSignRandomSpr = -1;
    mgmode_CursorDispSet(0);
    mgmode_SprSetKill(mgmode_RuleSignSprs);
}

void mgmode_SprSetScale(s32, s32, f32, f32);

// Shrink the rule sign away.
void mgmode_RuleSignHide(void) {
    f32 s;
    s16 i;

    HuAudFXPlay(0x244);
    for (i = 0; i < 11; i++) {
        s = cosdf(i / 10.0f * 90.0f);
        mgmode_SprSetScale(mgmode_RuleSignSprs, 0, s, s);
        HuPrcVSleep();
    }
}

// Show the three match lengths and let the player choose one; returns 0 to 2, or -1 to cancel.
s16 mgmode_RuleRowsOpen(s32 back) {
    s16 i;
    s16 t;
    s16 k;
    s16 sel;
    s16 r;
    f32 dy;

    if (back != 0) {
        for (t = 1; t < 6; t++) {
            mgmode_SprSetScale(mgmode_RuleSignSprs, (s16)((&omobjlast)[4] + 1), 1.0f, cosdf(t / 5.0f * 90.0f));
            HuPrcVSleep();
        }
        mgmode_SprSetDispOff(mgmode_RuleSignSprs, (&omobjlast)[4] + 1);
    }
    HuWinMesSet(mgmode_MesWin, 0x5608, -1, -1);
    while (HuWinStatGet(mgmode_MesWin) != 0) {
        HuPrcVSleep();
    }
    mgmode_SprSetPos(mgmode_RuleSignSprs, 1, 180, 91);
    mgmode_SprSetPos(mgmode_RuleSignSprs, 2, 180, 121);
    mgmode_SprSetPos(mgmode_RuleSignSprs, 3, 180, 151);
    for (t = 1; t < 15; t++) {
        for (i = 0; i < 3; i++) {
            k = t - i * 3;
            if (k < 0) {
                mgmode_SprSetDispOff(mgmode_RuleSignSprs, i + 1);
            } else if (k < 9) {
                mgmode_SprSetDispOn(mgmode_RuleSignSprs, i + 1);
                mgmode_SprSetScale(mgmode_RuleSignSprs, (s16)(i + 1), 1.0f, sindf(k / 8.0f * 90.0f));
            }
        }
        HuPrcVSleep();
    }
    sel = 0;
    mgmode_CursorPlacesSet(mgmode_RuleCursorPlaces);
    mgmode_CursorJump(0);
    mgmode_CursorSpeedSet(5);
    mgmode_CursorDispSet(1);
    while (TRUE) {
        HuPrcVSleep();
        mgmode_DpadToStick();
        if (MGS_ABS(HuPadStkX[mgmode_ControllerNo]) >= 31 || MGS_ABS(HuPadStkY[mgmode_ControllerNo]) >= 31) {
            r = mgmode_CursorNeighborFind(-HuPadStkX[mgmode_ControllerNo], HuPadStkY[mgmode_ControllerNo]);
            if (r != -1) {
                HuAudFXPlay(1);
                mgmode_CursorPlaceSet(r);
                HuPrcSleep(5);
                sel = r;
            }
        } else if (HuPadBtnDown[mgmode_ControllerNo] & 0x8000) {
            HuAudFXPlay(2);
            dy = 47 - mgmode_RuleRowY[sel];
            for (t = 1; t < 6; t++) {
                for (i = 0; i < 3; i++) {
                    if (i == sel) {
                        mgmode_SprSetPos(mgmode_RuleSignSprs, sel + 1, 180, (s16)(s32)(mgmode_RuleRowY[i] + dy * sindf(t / 5.0f * 90.0f)));
                    } else {
                        mgmode_SprSetScale(mgmode_RuleSignSprs, (s16)(i + 1), 1.0f, cosdf(t / 5.0f * 90.0f));
                    }
                }
                HuPrcVSleep();
            }
            mgmode_SprSetDispOff(mgmode_RuleSignSprs, 1);
            mgmode_SprSetDispOff(mgmode_RuleSignSprs, 2);
            mgmode_SprSetDispOff(mgmode_RuleSignSprs, 3);
            mgmode_SprSetDispOn(mgmode_RuleSignSprs, sel + 1);
            break;
        } else if (HuPadBtnDown[mgmode_ControllerNo] & 0x4000) {
            HuAudFXPlay(4);
            sel = -1;
            break;
        }
    }
    mgmode_CursorDispSet(0);
    HuPrcSleep(5);
    return sel;
}

// Turn the three rows of the sign away.
void mgmode_RuleRowsClose(void) {
    s16 t;
    s16 i;
    s16 k;

    for (t = 1; t < 15; t++) {
        for (i = 0; i < 3; i++) {
            k = t - (2 - i) * 3;
            if (k >= 0) {
                if (k >= 9) {
                    mgmode_SprSetDispOff(mgmode_RuleSignSprs, i + 1);
                } else {
                    mgmode_SprSetScale(mgmode_RuleSignSprs, (s16)(i + 1), 1.0f, cosdf(k / 8.0f * 90.0f));
                }
            }
        }
        HuPrcVSleep();
    }
}

// Show a row for each type that has at least three mini-games and let the player choose;
// returns an index into mgmode_UsableTypes, or -1 to cancel.
s16 mgmode_TypeRowsShow(s32 back) {
    s16 i;
    s16 t;
    s16 k;
    s16 sel;
    s16 r;
    f32 dy;
    Vec2f scr;

    if (back != 0) {
        for (t = 1; t < 6; t++) {
            mgmode_SprSetScale(mgmode_RuleSignSprs, (s16)(D_800D4190_main.event + 4), 1.0f, cosdf(t / 5.0f * 90.0f));
            HuPrcVSleep();
        }
        mgmode_SprSetDispOff(mgmode_RuleSignSprs, D_800D4190_main.event + 4);
    }
    HuWinMesSet(mgmode_MesWin, 0x5609, -1, -1);
    while (HuWinStatGet(mgmode_MesWin) != 0) {
        HuPrcVSleep();
    }
    for (t = 1; t <= mgmode_UsableTypeCount * 3 + 8; t++) {
        for (i = 0; i < mgmode_UsableTypeCount; i++) {
            mgmode_SprSetPos(mgmode_RuleSignSprs, mgmode_UsableTypes[i] + 4, 180, (s16)(i * 22 + 79));
            k = t - i * 3;
            if (k < 0) {
                mgmode_SprSetDispOff(mgmode_RuleSignSprs, mgmode_UsableTypes[i] + 4);
            } else if (k < 9) {
                mgmode_SprSetDispOn(mgmode_RuleSignSprs, mgmode_UsableTypes[i] + 4);
                mgmode_SprSetScale(mgmode_RuleSignSprs, (s16)(mgmode_UsableTypes[i] + 4), 1.0f, sindf(k / 8.0f * 90.0f));
            }
        }
        HuPrcVSleep();
    }
    for (i = 0; i < mgmode_UsableTypeCount; i++) {
        mgmode_TypeRowPlaces[i] = mgmode_TypeRowPlacesSrc[i];
    }
    mgmode_TypeRowPlaces[i].y = -1;
    mgmode_TypeRowPlaces[i].x = -1;
    sel = 0;
    mgmode_CursorPlacesSet(mgmode_TypeRowPlaces);
    mgmode_CursorJump(0);
    mgmode_CursorSpeedSet(5);
    mgmode_CursorDispSet(1);
    while (TRUE) {
        HuPrcVSleep();
        mgmode_DpadToStick();
        if (MGS_ABS(HuPadStkX[mgmode_ControllerNo]) >= 31 || MGS_ABS(HuPadStkY[mgmode_ControllerNo]) >= 31) {
            r = mgmode_CursorNeighborFind(-HuPadStkX[mgmode_ControllerNo], HuPadStkY[mgmode_ControllerNo]);
            if (r != -1) {
                HuAudFXPlay(1);
                mgmode_CursorPlaceSet(r);
                HuPrcSleep(5);
                sel = r;
            }
        } else if (HuPadBtnDown[mgmode_ControllerNo] & 0x8000) {
            HuAudFXPlay(2);
            dy = -9 - sel * 22;
            for (t = 1; t < 6; t++) {
                for (i = 0; i < mgmode_UsableTypeCount; i++) {
                    if (i == sel) {
                        mgmode_SprSetPos(mgmode_RuleSignSprs, mgmode_UsableTypes[i] + 4, 180, (s16)(s32)((i * 22 + 79) + dy * sindf(t / 5.0f * 90.0f)));
                    } else {
                        mgmode_SprSetScale(mgmode_RuleSignSprs, (s16)(mgmode_UsableTypes[i] + 4), 1.0f, cosdf(t / 5.0f * 90.0f));
                    }
                }
                HuPrcVSleep();
            }
            for (i = 0; i < 5; i++) {
                mgmode_SprSetDispOff(mgmode_RuleSignSprs, mgmode_UsableTypes[i] + 4);
            }
            mgmode_SprSetDispOn(mgmode_RuleSignSprs, mgmode_UsableTypes[sel] + 4);
            break;
        } else if (HuPadBtnDown[mgmode_ControllerNo] & 0x4000) {
            HuAudFXPlay(4);
            sel = -1;
            break;
        }
    }
    mgmode_CursorDispSet(0);
    HuPrcSleep(5);
    return sel;
}

// Shuffle the mini-games of the chosen type.
void mgmode_GameOrderShuffle(void) {
    s16 list[20];
    s16 mode;
    s16 n;
    s16 i;
    s16 tmp;
    s16 k;
    s16 r;

    mode = D_800D4190_main.event;
    n = 0;
    for (i = 0; i < mgmode_TypeTotals[mode]; i++) {
        if (mgmode_MonitorFaceTbl[mode][i] != 0xFF) {
            list[n++] = mgmode_MonitorFaceTbl[mode][i];
        }
    }
    for (i = 0; i < n * 2; i++) {
        k = i % n;
        r = (rand8() * n) >> 8;
        tmp = list[k];
        list[k] = list[r];
        list[r] = tmp;
    }
    for (i = 0; i < mgmode_TypeCounts[mode]; i++) {
        (&empstrline)[4 + i] = list[i];
    }
}

// Hide the rows of the usable types.
void mgmode_TypeRowsHide(void) {
    s16 i;

    for (i = 0; i < mgmode_UsableTypeCount; i++) {
        mgmode_SprSetDispOff(mgmode_RuleSignSprs, mgmode_UsableTypes[i] + 4);
    }
}

// Order the player models by their group.
void mgmode_TeamsOrder(s16 mode) {
    Vec pos[4];
    s16 grp[4];
    s16 n;
    s16 i;
    s16 k;
    s16 g;

    n = (mode != 4) ? 4 : 2;
    for (i = 0; i < n; i++) {
        grp[i] = rmonRdbReadBuf[0x800 + i];
    }
    g = k = 0;
    for (g = k = 0; g < n || k < n; g++) {
        for (i = 0; i < n; i++) {
            if (g == grp[i]) {
                pos[i].x = k * 80 - 122;
                pos[i].y = 26.0f;
                pos[i].z = -312.0f;
                grp[i] = -1;
                k++;
            }
        }
    }
    for (i = 0; i < n; i++) {
        Hu3DModelAttrChange(mgmode_TypeModels[i], 4, 0);
        Hu3DModelPosSet(mgmode_TypeModels[i], pos[i].x, pos[i].y, pos[i].z);
        Hu3DModelAttrChange(mgmode_TeamModels[i], 4, 0);
        Hu3DModelPosSet(mgmode_TeamModels[i], pos[i].x, pos[i].y, pos[i].z);
    }
}

void Hu3DMotionTrackOff(s16, u8, char *, s32, s32);
extern s16 mgmode_PlayerMotionTbl[][4];
typedef struct MgModeBone {
    /* 0x00 */ char unk00[0x14];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ char unk18[0x20];
    /* 0x38 */ f32 unk38;
} MgModeBone;

// Walk the players in, lined up by team, while Game Guy turns his head to watch.
void mgmode_PlayersWalkIn(s16 type) {
    Vec pos[4];
    Vec d[4];
    s16 grp[4];
    f32 rot[4];
    s16 n;
    s16 i;
    s16 t;
    s16 g;
    s16 k;
    s16 model;
    f32 f;
    s16 *eff;
    s16 *mdl;
    s16 *fx;
    f32 ang;
    MgModeBone *bone;

    ang = 0.0f;
    n = (type != 4) ? 4 : 2;
    for (i = 0; i < n; i++) {
        grp[i] = rmonRdbReadBuf[0x800 + i];
    }
    g = k = 0;
    for (g = k = 0; g < n || k < n; g++) {
        for (i = 0; i < n; i++) {
            if (g == grp[i]) {
                pos[i].x = k * 80 - 122;
                pos[i].y = 26.0f;
                pos[i].z = -312.0f;
                grp[i] = -1;
                k++;
            }
        }
    }
    for (i = 0; i < n; i++) {
        d[i].x = 400.0f - pos[i].x;
        d[i].z = 900.0f - pos[i].z;
        mdl = mgmode_TypeModels;
        fx = mgmode_TeamModels;
        Hu3DModelAttrChange(mdl[i], 4, 0);
        Hu3DMotionSet(mdl[i], mgmode_PlayerIdleMotions[i]);
        Hu3DMotionAttrChange(mdl[i], 2, 2);
        Hu3DModelAttrChange(fx[i], 4, 0);
        rot[i] = atan2df(d[i].x, d[i].z) + 180.0f;
        Hu3DModelRotSet(mdl[i], 0.0f, rot[i], 0.0f);
    }
    model = mgmode_GameGuyModel;
    Hu3DMotionTrackOff(model, HmfModelData[model].motionNo, "c100_1-atama", 0x4C, 0x46);
    bone = (MgModeBone *)Hu3DModelObjGroupGet(model, "c100_1-atama");
    eff = mgmode_TeamModels;
    for (t = 0; t < 31; t++) {
        f = 1.0f - sindf(t * 3.0f);
        for (i = 0; i < n; i++) {
            Hu3DModelPosSet(mgmode_TypeModels[i], pos[i].x + f * d[i].x, pos[i].y, pos[i].z + f * d[i].x);
            mgmode_ModelPosCopy(eff[i], mgmode_TypeModels[i]);
            if (t < 25 && (s16)(t % 5) == 0) {
                HuAudFXPlayPlayer(GwPlayer[i].chr + 0x29, i);
            }
        }
        if (t < 10) {
            ang = (atan2df(HmfModelData[mgmode_TypeModels[0]].pos.x - HmfModelData[mgmode_TypeModels[-3]].pos.x,
                           HmfModelData[mgmode_TypeModels[0]].pos.z - HmfModelData[mgmode_TypeModels[-3]].pos.z) -
                   HmfModelData[mgmode_TypeModels[-3]].rot.y) *
                  (t / 10.0f);
        } else if (t < 20) {
            ang = atan2df(HmfModelData[mgmode_TypeModels[0]].pos.x - HmfModelData[mgmode_TypeModels[-3]].pos.x,
                          HmfModelData[mgmode_TypeModels[0]].pos.z - HmfModelData[mgmode_TypeModels[-3]].pos.z) -
                  HmfModelData[mgmode_TypeModels[-3]].rot.y;
        } else {
            ang -= 5.0f;
        }
        bone->unk38 = ang;
        bone->unk14 = ang;
        HuPrcVSleep();
    }
    for (i = 0; i < n; i++) {
        Hu3DMotionShiftSet(mgmode_TypeModels[i], mgmode_PlayerMotionTbl[0][i], 0, 8, 2);
    }
    for (t = 0; t < 9; t++) {
        f = 1.0f - t / 8.0f;
        for (i = 0; i < n; i++) {
            Hu3DModelRotSet(mgmode_TypeModels[i], 0.0f, f * rot[i], 0.0f);
        }
        ang -= 5.0f;
        if (ang < 0.0f) {
            ang = 0.0f;
        }
        bone->unk38 = ang;
        bone->unk14 = ang;
        HuPrcVSleep();
    }
}

// Walk the players out again.
void mgmode_PlayersWalkOut(s16 type) {
    Vec pos[4];
    Vec d[4];
    f32 rot[4];
    s16 n;
    s16 i;
    s16 t;
    f32 f;
    s16 *eff;

    n = 2;
    if (type != 4) {
        n = 4;
    }
    for (i = 0; i < n; i++) {
        pos[i].x = HmfModelData[mgmode_TypeModels[i]].pos.x;
        pos[i].y = HmfModelData[mgmode_TypeModels[i]].pos.y;
        pos[i].z = HmfModelData[mgmode_TypeModels[i]].pos.z;
        d[i].x = 400.0f - pos[i].x;
        d[i].z = 900.0f - pos[i].z;
        Hu3DModelAttrChange(mgmode_TypeModels[i], 4, 0);
        Hu3DMotionShiftSet(mgmode_TypeModels[i], mgmode_PlayerIdleMotions[i], 0, 8, 2);
        rot[i] = atan2df(d[i].x, d[i].z);
    }
    for (t = 0; t < 9; t++) {
        f = t / 8.0f;
        for (i = 0; i < n; i++) {
            Hu3DModelRotSet(mgmode_TypeModels[i], 0.0f, f * rot[i], 0.0f);
        }
        HuPrcVSleep();
    }
    eff = mgmode_TeamModels;
    for (t = 0; t < 31; t++) {
        if (t == 10) {
            Hu3DMotionShiftSet(mgmode_GameGuyModel, mgmode_GameGuyWalkMotion, 0, 8, 2);
        }
        f = 1.0f - sindf(t / 30.0f * 90.0f + 90.0f);
        for (i = 0; i < n; i++) {
            Hu3DModelPosSet(mgmode_TypeModels[i], pos[i].x + f * d[i].x, pos[i].y, pos[i].z + f * d[i].z);
            mgmode_ModelPosCopy(eff[i], mgmode_TypeModels[i]);
            if (t < 25 && (s16)(t % 5) == 0) {
                HuAudFXPlayPlayer(GwPlayer[i].chr + 0x29, i);
            }
        }
        HuPrcVSleep();
    }
    for (i = 0; i < n; i++) {
        Hu3DModelAttrChange(mgmode_TypeModels[i], 4, 4);
        Hu3DModelAttrChange(mgmode_TeamModels[i], 4, 4);
    }
    Hu3DMotionShiftSet(mgmode_GameGuyModel, mgmode_GameGuyMotionA, 0, 8, 2);
}

extern s16 mgmode_GameCount;
extern u16 minigameInfoTblFlags[];
extern s16 mgmode_RuleSignRandomSpr;
u16 mgmode_PictureCreate(void);
void mgmode_PictureLoad(s32);
void espAttrSet(u16, s32);
void espTPLvlSet(u16, s16);

// Spin through the pictures of the mini-games of one type, then stop on the next one of the
// shuffled list and return its number.
s16 mgmode_RouletteShow(s16 mode) {
    u16 *tbl;
    s16 list[32];
    s16 i;
    s16 cnt;
    s16 prev;
    s16 sel;

    if (mgmode_RuleSignRandomSpr == -1) {
        mgmode_RuleSignRandomSpr = mgmode_PictureCreate();
        espAttrSet(mgmode_RuleSignRandomSpr, 0x4008);
        espPosSet(mgmode_RuleSignRandomSpr, 180, 134);
        for (i = 0; i < 10; i++) {
            espTPLvlSet(mgmode_RuleSignRandomSpr, i / 10.0f * 255.0f);
            HuPrcVSleep();
        }
    }
    cnt = 0;
    for (i = 0; i < mgmode_TypeTotals[mode]; i++) {
        if (mgmode_MonitorFaceTbl[mode][i] != 0xFF) {
            list[cnt++] = mgmode_MonitorFaceTbl[mode][i];
        }
    }
    prev = -1;
    sel = (rand8() * cnt) >> 8;
    mgmode_PictureLoad(minigameInfoTblFlags[list[sel] * 10] & 0x7FF);
    for (i = 0; i < 30; i++) {
        HuPrcVSleep();
        if (sel == prev) {
            do {
                sel = (rand8() * cnt) >> 8;
            } while (sel == prev);
            prev = sel;
        } else {
            prev = sel;
        }
        tbl = &minigameInfoTblFlags[list[sel] * 10];
        mgmode_PictureLoad(*tbl & 0x7FF);
        HuAudFXPlay(0x104);
    }
    HuPrcVSleep();
    prev = (&empstrline)[4 + mgmode_GameCount];
    mgmode_PictureLoad(minigameInfoTblFlags[prev * 10] & 0x7FF);
    HuPrcVSleep();
    HuAudFXPlay(0x105);
    return prev;
}

extern s16 mgmode_GameCount;
extern s16 mgmode_GameType;
extern u16 D_800CC438_main;
extern s16 mgmode_GameNo;
extern s16 mgmode_TypeCounts[];
extern MgModeSpr mgmode_RuleSignSprDefs;
extern s16 mgmode_RuleSignRandomSpr;
extern s16 pauseInfoProc[];
extern u16 minigameInfoTblFlags[];
extern s16 omobjlast;
extern u8 mgmode_Winners[];
extern u8 mgmode_WinnerCount;
extern s16 mgmode_TypeModels[];
extern s16 mgmode_PlayerMotionTbl[][4];
extern u8 mgmode_PlayerVoiceChrs[];
extern s16 mgmode_PlayerMarks[];
extern u8 rmonRdbReadBuf[];
extern omOvlHisData D_800D4190_main;
extern s16 mgmode_MesWin;
extern s16 mgmode_ExitEventNo;
extern s16 mgmode_ExitOvlNo;
extern u8 mgmode_ExitRequestF;
extern u16 mgmode_ExitType;
void mgmode_ViewSet(s32);
void mgmode_TeamsOrder(s16);
void mgmode_PlayersWalkOut(s16);
s16 mgmode_RouletteShow(s16);
s16 mgmode_WinnersGet(s16);
void mgmode_MarksCreate(void);
s32 mgmode_MarksAward(void);
void mgmode_MarksKill(void);
void mgmode_TypeRowShrink(void);
void mgmode_GoalRowShrink(void);
void mgmode_WinnerSparklesSet(s32);
s32 mgmode_SprSetCreate(MgModeSpr *);
void mgmode_SprSetPos(s32, s16, s32, s32);
void mgmode_SprSetDispOn(s32, s16);
void mgmode_SprSetAttrSet(s32, s16, s32);
void mgmode_SprSetScale(s32, s32, f32, f32);
u16 mgmode_PictureCreate(void);
void mgmode_PictureLoad(s32);
void mgmode_PictureKill(void);
void mgmode_RuleSignHide(void);
void mgmode_SprSetKill(s32);
void espAttrSet(u16, s32);
void GMesPosSet(s16, f32, f32);
void GMesKill(s16);

// After a mini-game of a match, add the marks of the winners. Then start the next mini-game,
// or, once someone has won enough, ask whether to play another match. Returns 1 to set up a
// new match and 0 to go back to the room.
s32 mgmode_MatchContinue(void) {
    s16 n;
    s16 i;
    s16 mes;
    s16 sel;

    mgmode_GameCount++;
    if (mgmode_TypeCounts[mgmode_GameType] <= mgmode_GameCount) {
        mgmode_GameCount = 0;
    }
    mgmode_ViewSet(2);
    mgmode_TeamsOrder(mgmode_GameType);
    mgmode_RuleSignSprs = mgmode_SprSetCreate(&mgmode_RuleSignSprDefs);
    mgmode_SprSetPos(mgmode_RuleSignSprs, 0, 180, 110);
    for (i = 0; i < 9; i++) {
        if (i != 0) {
            mgmode_SprSetDispOff(mgmode_RuleSignSprs, i);
        }
        mgmode_SprSetAttrSet(mgmode_RuleSignSprs, i, 0x4000);
    }
    mgmode_SprSetDispOn(mgmode_RuleSignSprs, D_800CC438_main + 1);
    mgmode_SprSetPos(mgmode_RuleSignSprs, D_800CC438_main + 1, 180, 42);
    mgmode_SprSetScale(mgmode_RuleSignSprs, (s16)(D_800CC438_main + 1), 0.7f, 0.7f);
    mgmode_SprSetAttrSet(mgmode_RuleSignSprs, D_800CC438_main + 1, 8);
    mgmode_SprSetDispOn(mgmode_RuleSignSprs, mgmode_GameType + 4);
    mgmode_SprSetPos(mgmode_RuleSignSprs, mgmode_GameType + 4, 180, 59);
    mgmode_SprSetScale(mgmode_RuleSignSprs, (s16)(mgmode_GameType + 4), 0.7f, 0.7f);
    mgmode_SprSetAttrSet(mgmode_RuleSignSprs, mgmode_GameType + 4, 8);
    mgmode_RuleSignRandomSpr = mgmode_PictureCreate();
    espAttrSet(mgmode_RuleSignRandomSpr, 0x4008);
    espPosSet(mgmode_RuleSignRandomSpr, 180, 134);
    mgmode_PictureLoad(minigameInfoTblFlags[mgmode_GameNo * 10] & 0x7FF);
    WipeCreateIn(11, 10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    mgmode_MarksCreate();
    n = mgmode_WinnersGet(mgmode_GameNo);
    for (i = 0; i < n; i++) {
        HuWinInsertMesSet(mgmode_MesWin, GwPlayer[mgmode_Winners[i]].chr + 0x1C00, i);
        Hu3DMotionShiftSet(mgmode_TypeModels[mgmode_Winners[i]], mgmode_PlayerMotionTbl[2][mgmode_Winners[i]], 0, 8, 0);
        CharVoicePlay((mgmode_PlayerVoiceChrs[GwPlayer[mgmode_Winners[i]].chr] << 16) | 0x33);
    }
    for (i = 0; i < 4; i++) {
        if (HmfModelData[mgmode_TypeModels[i]].nextMotionNo == 0xFF) {
            Hu3DMotionShiftSet(mgmode_TypeModels[i], mgmode_PlayerMotionTbl[3][i], 0, 8, 0);
        }
    }
    switch (n) {
        case 0:
            HuWinMesSet(mgmode_MesWin, 0x5613, -1, -1);
            break;
        case 1:
            HuWinMesSet(mgmode_MesWin, 0x560F, -1, -1);
            break;
        case 2:
            HuWinMesSet(mgmode_MesWin, 0x5610, -1, -1);
            break;
        case 3:
            HuWinMesSet(mgmode_MesWin, 0x5611, -1, -1);
            break;
        case 4:
            HuWinMesSet(mgmode_MesWin, 0x5612, -1, -1);
            break;
    }
    HuWinPortraitOpen(mgmode_MesWin);
    if (mgmode_MarksAward() != 0) {
        for (i = 0; i < mgmode_WinnerCount; i++) {
            HuWinInsertMesSet(mgmode_MesWin, GwPlayer[mgmode_Winners[i]].chr + 0x1C00, i);
        }
        switch (mgmode_WinnerCount) {
            case 1:
                HuWinMesSet(mgmode_MesWin, 0x5614, -1, -1);
                break;
            case 2:
                HuWinMesSet(mgmode_MesWin, 0x5615, -1, -1);
                break;
            case 3:
                HuWinMesSet(mgmode_MesWin, 0x5616, -1, -1);
                break;
            case 4:
                HuWinMesSet(mgmode_MesWin, 0x5617, -1, -1);
                break;
        }
        while (HuWinStatGet(mgmode_MesWin) != 0) {
            HuPrcVSleep();
        }
        HuWinPortraitClose(mgmode_MesWin, 0);
        if (mgmode_WinnerCount != 4) {
            for (i = 0; i < mgmode_WinnerCount; i++) {
                Hu3DMotionShiftSet(mgmode_TypeModels[mgmode_Winners[i]], mgmode_PlayerMotionTbl[4][mgmode_Winners[i]], 0, 8, 0);
                HuAudFXPlayPlayer(GwPlayer[mgmode_Winners[i]].chr + 0x27E, i);
            }
            HuAudFXPlay(0x248);
            mgmode_WinnerSparklesSet(1);
        }
        for (i = 0; i < 4; i++) {
            if (HmfModelData[mgmode_TypeModels[i]].nextMotionNo == 0xFF) {
                Hu3DMotionShiftSet(mgmode_TypeModels[i], mgmode_PlayerMotionTbl[5][i], 0, 8, 0);
            }
        }
        sel = -1;
        switch (mgmode_WinnerCount) {
            case 1:
                sel = GMesCreate(0x16, GwPlayer[mgmode_Winners[0]].chr);
                GMesPosSet(sel, 160.0f, 120.0f);
                break;
            case 2:
                sel = GMesCreate(0x1E, GwPlayer[mgmode_Winners[0]].chr, GwPlayer[mgmode_Winners[1]].chr);
                break;
            case 3:
                sel = GMesCreate(0x22, GwPlayer[mgmode_Winners[0]].chr, GwPlayer[mgmode_Winners[1]].chr,
                                 GwPlayer[mgmode_Winners[2]].chr);
                break;
            case 4:
                GMesCreate(0x20);
                sel = -1;
                break;
        }
        if (sel != -1) {
            while (!(GMesStatGet() & 2)) {
                HuPrcVSleep();
            }
        }
        for (i = 0; i < 60; i++) {
            if (HuPadBtnDown[0] & 0xC000) {
                break;
            }
            HuPrcVSleep();
        }
        mgmode_WinnerSparklesSet(0);
        HuWinPortraitOpen(mgmode_MesWin);
        HuWinMesSet(mgmode_MesWin, 0x5618, -1, -1);
        while (HuWinStatGet(mgmode_MesWin) != 0) {
            HuPrcVSleep();
        }
        mes = (s16)HuWinChoiceWait(mgmode_MesWin, 0, 0) == 0;
        if (sel != -1) {
            GMesKill(sel);
        }
        mgmode_MarksKill();
        HuWinPortraitClose(mgmode_MesWin, 0);
        HuAudSeqFadeOut(60);
        mgmode_PlayersWalkOut(mgmode_GameType);
        mgmode_TypeRowShrink();
        mgmode_GoalRowShrink();
        mgmode_PictureKill();
        mgmode_RuleSignRandomSpr = -1;
        mgmode_RuleSignHide();
        mgmode_SprSetKill(mgmode_RuleSignSprs);
        return mes;
    }
    for (i = 0; i < 90; i++) {
        if (HuPadBtnDown[0] & 0xC000) {
            break;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        Hu3DMotionShiftSet(mgmode_TypeModels[i], mgmode_PlayerMotionTbl[0][i], 0, 8, 2);
    }
    HuWinMesSet(mgmode_MesWin, 0x560C, -1, -1);
    HuPrcSleep(10);
    mgmode_MarksKill();
    mgmode_GameNo = mgmode_RouletteShow(mgmode_GameType);
    HuPrcSleep(20);
    HuWinInsertMesSet(mgmode_MesWin, mgmode_GameNo + 0x4700, 0);
    HuWinMesSet(mgmode_MesWin, 0x560D, -1, -1);
    while (HuWinStatGet(mgmode_MesWin) != 0) {
        HuPrcVSleep();
    }
    while (1) {
        HuWinMesSet(mgmode_MesWin, 0x560E, -1, -1);
        while (HuWinStatGet(mgmode_MesWin) != 0) {
            HuPrcVSleep();
        }
        mes = HuWinChoiceWait(mgmode_MesWin, 0, 0);
        if (mes != -1) {
            break;
        }
        HuWinMesSet(mgmode_MesWin, 0x5619, -1, -1);
        while (HuWinStatGet(mgmode_MesWin) != 0) {
            HuPrcVSleep();
        }
        if ((s16)HuWinChoiceWait(mgmode_MesWin, 0, 0) == 0) {
            mgmode_PlayersWalkOut(mgmode_GameType);
            HuWinPortraitClose(mgmode_MesWin, 0);
            mgmode_TypeRowShrink();
            mgmode_GoalRowShrink();
            mgmode_PictureKill();
            mgmode_RuleSignRandomSpr = -1;
            mgmode_RuleSignHide();
            mgmode_SprSetKill(mgmode_RuleSignSprs);
            return 0;
        }
    }
    if (mes == 0) {
        GwSystem.show_minigame_explanations = 1;
    } else {
        GwSystem.show_minigame_explanations = 0;
    }
    _SetFlag(0xD);
    for (i = 0; i < 4; i++) {
        GwPlayer[i].group = rmonRdbReadBuf[0x800 + i];
    }
    GwSystem.minigame_index = ((s8 *)&mgmode_GameNo)[1] + 1;
    omOvlHisChg(0, 0x69, 4, 0x84);
    mgmode_ExitRequestF = 1;
    mgmode_ExitOvlNo = 0x70;
    mgmode_ExitEventNo = 0;
    mgmode_ExitType = 2;
    if (mgmode_GameType == 0 || mgmode_GameType == 3) {
        for (i = 0; i < 4; i++) {
            GwPlayer[i].star = mgmode_PlayerMarks[i + 1];
            GwPlayer[i].coin = rand8() & 0xF;
        }
    }
    while (1) {
        HuPrcVSleep();
    }
}

// List the winners of the mini-game just played and return how many: the players who got at
// least 10 coins, or for Battle games (type 3) those whose bonus coin count is 0.
s16 mgmode_WinnersGet(s16 mg) {
    s16 i;

    mgmode_WinnerCount = 0;
    if (D_800A6D44_main[mg].minigameType != 3) {
        for (i = 0; i < 4; i++) {
            if (GwPlayer[i].bonusCoin + GwPlayer[i].gameCoin >= 10) {
                mgmode_Winners[mgmode_WinnerCount] = i;
                mgmode_WinnerCount++;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (GwPlayer[i].bonusCoin == 0) {
                mgmode_Winners[mgmode_WinnerCount] = i;
                mgmode_WinnerCount++;
            }
        }
    }
    return mgmode_WinnerCount;
}

extern s16 mgmode_MarkPicData;
extern s16 mgmode_MarkSprs[];
extern s16 mgmode_MarkCount;
extern s32 mgmode_MarkBackSprs;
extern MgModeSpr mgmode_MarkSprDefs[];
extern s32 mgmode_MarkPicTblSingle[];
extern s32 mgmode_MarkPicTblTeam[];
extern s32 mgmode_MarkPicTblOther[];
extern s16 mgmode_MarkXTbl[];
extern s16 omobjlast;
extern s16 mgmode_PlayerMarks[];
extern u8 rmonRdbReadBuf[];
extern omOvlHisData D_800D4190_main;
void espAttrSet(u16, s32);
void espScaleSet(u16, f32, f32);
s32 mgmode_SprSetCreate(MgModeSpr *);
void mgmode_SprSetScale(s32, s32, f32, f32);
void mgmode_SprSetTPLvl(s32, s16, s16);
extern const f64 mgmode_FadeStepsA;
extern const f64 mgmode_FadeAlphaA;
extern const f64 mgmode_FadeAlphaBack;
extern const f64 mgmode_FadeStepsB;
extern const f64 mgmode_FadeAlphaB;

#define MGMODE_GOAL ((&omobjlast)[4])

// Create the sprites that show the players' scores.
void mgmode_MarksCreate(void) {
    s16 chars[4];
    s16 counts[8];
    MgModeSpr *p;
    s16 i;
    s16 j;
    s16 n;
    s16 y;
    s16 mode;
    s16 event;
    u16 id;
    f32 scale;
    f32 sx;
    f32 sy;

    mgmode_MarkPicData = espFileLoad(0x12002C);
    for (i = 0; i < 0x1C; i++) {
        id = mgmode_MarkSprs[i] = InitEspriteSlot(mgmode_MarkPicData, 0, 1);
        espDispOff(id);
        espAttrSet(id, 0x4008);
        espPriSet(id, 8);
    }
    mgmode_MarkCount = 0;
    p = &mgmode_MarkSprDefs[1];
    mgmode_MarkSprDefs[0].x = 0xB4;
    mgmode_MarkSprDefs[0].y = 0x74;
    switch (D_800D4190_main.event) {
        case 0:
        case 3:
            mode = MGMODE_GOAL;
            for (i = 0; i < 4; i++, p++) {
                p->id = mgmode_MarkPicTblSingle[mode];
                p->x = 0xB4;
                p->y = i * 24 + 0x50;
                p->attr &= 0x7FFF;
            }
            for (i = 0; i < 4; i++) {
                chars[i] = GwPlayer[i].chr;
            }
            for (i = 0; i < 4; i++) {
                for (j = 0; j < mgmode_PlayerMarks[i + 1]; j++) {
                    espDispOn(mgmode_MarkSprs[mgmode_MarkCount]);
                    espPosSet(mgmode_MarkSprs[mgmode_MarkCount], mgmode_MarkXTbl[MGMODE_GOAL * 7 + j] + 0xB4, i * 24 + 0x50);
                    mgmode_MarkCount++;
                }
            }
            break;
        case 1:
            mode = MGMODE_GOAL;
            for (i = 0; i < 2; i++, p++) {
                p->id = mgmode_MarkPicTblTeam[mode];
                p->x = 0xB4;
                p->y = i * 48 + 0x5D;
                p->attr &= 0x7FFF;
            }
            j = 0;
            for (i = 0; i < 4; i++) {
                if (rmonRdbReadBuf[0x800 + i] == 0) {
                    chars[j++] = GwPlayer[i].chr;
                    counts[0] = mgmode_PlayerMarks[i + 1];
                }
            }
            for (i = 0; i < 4; i++) {
                if (rmonRdbReadBuf[0x800 + i] == 1) {
                    chars[j++] = GwPlayer[i].chr;
                    counts[1] = mgmode_PlayerMarks[i + 1];
                }
            }
            for (i = 0; i < 2; i++) {
                for (j = 0; j < counts[i]; j++) {
                    espDispOn(mgmode_MarkSprs[mgmode_MarkCount]);
                    espPosSet(mgmode_MarkSprs[mgmode_MarkCount], mgmode_MarkXTbl[MGMODE_GOAL * 7 + j] + 0xB4, i * 48 + 0x5D);
                    mgmode_MarkCount++;
                }
            }
            break;
        case 2:
            mode = MGMODE_GOAL;
            p->id = mgmode_MarkPicTblSingle[mode];
            p->x = 0xB4;
            p->y = 0x50;
            p->attr &= 0x7FFF;
            p++;
            p->id = mgmode_MarkPicTblOther[mode];
            p->x = 0xB4;
            p->y = 0x80;
            p->attr &= 0x7FFF;
            j = 0;
            for (i = 0; i < 4; i++) {
                if (rmonRdbReadBuf[0x800 + i] == 0) {
                    chars[j++] = GwPlayer[i].chr;
                    counts[0] = mgmode_PlayerMarks[i + 1];
                }
            }
            for (i = 0; i < 4; i++) {
                if (rmonRdbReadBuf[0x800 + i] == 1) {
                    chars[j++] = GwPlayer[i].chr;
                    counts[1] = mgmode_PlayerMarks[i + 1];
                }
            }
            for (i = 0; i < 2; i++) {
                y = 0x80;
                if (i == 0) {
                    y = 0x50;
                }
                for (j = 0; j < counts[i]; j++) {
                    espDispOn(mgmode_MarkSprs[mgmode_MarkCount]);
                    espPosSet(mgmode_MarkSprs[mgmode_MarkCount], mgmode_MarkXTbl[MGMODE_GOAL * 7 + j] + 0xB4, y);
                    mgmode_MarkCount++;
                }
            }
            break;
        case 4:
            mode = MGMODE_GOAL;
            for (i = 0; i < 2; i++, p++) {
                p->id = mgmode_MarkPicTblSingle[mode];
                p->x = 0xB4;
                p->y = i * 24 + 0x68;
                p->attr &= 0x7FFF;
            }
            for (i = 0; i < 2; i++) {
                chars[i] = GwPlayer[i].chr;
            }
            for (i = 2; i < 4; i++) {
                chars[i] = -1;
            }
            for (i = 0; i < 2; i++) {
                for (j = 0; j < mgmode_PlayerMarks[i + 1]; j++) {
                    espDispOn(mgmode_MarkSprs[mgmode_MarkCount]);
                    espPosSet(mgmode_MarkSprs[mgmode_MarkCount], mgmode_MarkXTbl[MGMODE_GOAL * 7 + j] + 0xB4, i * 24 + 0x68);
                    mgmode_MarkCount++;
                }
            }
            break;
    }
    p = &mgmode_MarkSprDefs[5];
    mode = MGMODE_GOAL;
    event = D_800D4190_main.event;
    for (i = 0; i < 4; i++, p++) {
        if (chars[i] != -1) {
            p->id += chars[i];
            if (mode == 0) {
                p->x = 0x95;
            } else if (mode == 1) {
                p->x = 0x80;
            } else {
                p->x = 0x6B;
            }
            if (event != 4) {
                p->y = i * 24 + 0x50;
            } else {
                p->y = i * 24 + 0x68;
            }
        } else {
            p->attr |= 0x8000;
        }
    }
    mgmode_MarkBackSprs = mgmode_SprSetCreate(mgmode_MarkSprDefs);
    mgmode_SprSetTPLvl(mgmode_MarkBackSprs, 0, 0);
    if (MGMODE_GOAL == 0) {
        sx = 8.6f;
    } else if (MGMODE_GOAL == 1) {
        sx = 12.8f;
    } else {
        sx = 17.0f;
    }
    if (D_800D4190_main.event == 4) {
        mgmode_SprSetScale(mgmode_MarkBackSprs, 0, sx, 4.9f);
    } else {
        mgmode_SprSetScale(mgmode_MarkBackSprs, 0, sx, 9.8f);
    }
    for (i = 0; i < 0x1C; i++) {
        espScaleSet(mgmode_MarkSprs[i], 0.0f, 0.0f);
    }
    for (i = 0; i < 4; i++) {
        mgmode_SprSetTPLvl(mgmode_MarkBackSprs, i + 5, 0);
    }
    for (j = 0; j < 6; j++) {
        for (i = 0; i < 4; i++) {
            mgmode_SprSetTPLvl(mgmode_MarkBackSprs, i + 1, (j / mgmode_FadeStepsA) * mgmode_FadeAlphaA);
        }
        mgmode_SprSetTPLvl(mgmode_MarkBackSprs, 0, (j / mgmode_FadeStepsA) * mgmode_FadeAlphaBack);
        HuPrcVSleep();
    }
    for (j = 0; j < 6; j++) {
        for (i = 0; i < 4; i++) {
            mgmode_SprSetTPLvl(mgmode_MarkBackSprs, i + 5, (j / mgmode_FadeStepsB) * mgmode_FadeAlphaB);
        }
        for (i = 0, scale = j / mgmode_FadeStepsB; i < 0x1C; i++) {
            espScaleSet(mgmode_MarkSprs[i], scale, scale);
        }
        HuPrcVSleep();
    }
}

const f64 mgmode_FadeStepsA = 5.0;
const f64 mgmode_FadeAlphaA = 255.0;
const f64 mgmode_FadeAlphaBack = 192.0;
const f64 mgmode_FadeStepsB = 5.0;
const f64 mgmode_FadeAlphaB = 255.0;

extern u8 mgmode_WinGoalTbl[];

// Add the marks for the players who won.
s32 mgmode_MarksAward(void) {
    s16 sprites[4];
    s16 i;
    s16 j;
    s16 count;
    s16 done;
    s16 y;
    s16 player;
    f32 alpha;
    f32 scale;

    count = 0;
    if (mgmode_WinnerCount == 0) {
        return 0;
    }
    switch (D_800D4190_main.event) {
        case 0:
        case 3:
            for (i = 0; i < mgmode_WinnerCount; i++) {
                player = mgmode_Winners[i];
                sprites[i] = mgmode_MarkSprs[mgmode_MarkCount];
                count++;
                espDispOn(sprites[i]);
                espPosSet(sprites[i],
                                   mgmode_MarkXTbl[MGMODE_GOAL * 7 + mgmode_PlayerMarks[player + 1]] + 0xB4,
                                   player * 24 + 0x50);
                mgmode_MarkCount += 1;
            }
            break;
        case 1:
            done = 0;
            for (i = 0; i < mgmode_WinnerCount; i++) {
                player = mgmode_Winners[i];
                if (!((done >> rmonRdbReadBuf[0x800 + player]) & 1)) {
                    done |= 1 << rmonRdbReadBuf[0x800 + player];
                    sprites[count] = mgmode_MarkSprs[mgmode_MarkCount];
                    espDispOn(sprites[count]);
                    espPosSet(sprites[count],
                                       mgmode_MarkXTbl[MGMODE_GOAL * 7 + mgmode_PlayerMarks[player + 1]] + 0xB4,
                                       rmonRdbReadBuf[0x800 + player] * 48 + 0x5D);
                    count++;
                    mgmode_MarkCount++;
                }
            }
            break;
        case 2:
            done = 0;
            for (i = 0; i < mgmode_WinnerCount; i++) {
                player = mgmode_Winners[i];
                if (!((done >> rmonRdbReadBuf[0x800 + player]) & 1)) {
                    done |= 1 << rmonRdbReadBuf[0x800 + player];
                    sprites[count] = mgmode_MarkSprs[mgmode_MarkCount];
                    y = 0x80;
                    if (rmonRdbReadBuf[0x800 + player] == 0) {
                        y = 0x50;
                    }
                    espDispOn(sprites[count]);
                    espPosSet(sprites[count],
                                       mgmode_MarkXTbl[MGMODE_GOAL * 7 + mgmode_PlayerMarks[player + 1]] + 0xB4, y);
                    count++;
                    mgmode_MarkCount++;
                }
            }
            break;
        case 4:
            for (i = 0; i < mgmode_WinnerCount; i++) {
                player = mgmode_Winners[i];
                sprites[count] = mgmode_MarkSprs[mgmode_MarkCount];
                /* No effect, but needed to match: y is not used in this case. */
                y = 0x80;
                if (i == 0) {
                    y = 0x50;
                }
                espDispOn(sprites[count]);
                espPosSet(sprites[count],
                                   mgmode_MarkXTbl[MGMODE_GOAL * 7 + mgmode_PlayerMarks[player + 1]] + 0xB4,
                                   player * 24 + 0x68);
                count++;
                mgmode_MarkCount++;
            }
            break;
    }
    for (i = 0; i < mgmode_WinnerCount; i++) {
        mgmode_PlayerMarks[mgmode_Winners[i] + 1]++;
    }
    for (i = 0, mgmode_WinnerCount = 0; i < 4; i++) {
        if (mgmode_PlayerMarks[i + 1] >= mgmode_WinGoalTbl[MGMODE_GOAL]) {
            mgmode_Winners[mgmode_WinnerCount] = i;
            mgmode_WinnerCount++;
            if (!(GwPlayer[i].stat & 1)) {
                RepeatVibrator(GwPlayer[i].pad, 10, 0, 10);
            }
        }
    }
    if (mgmode_WinnerCount != 0) {
        HuAudFXPlay(0x24B);
    } else {
        HuAudFXPlay(0x24A);
    }
    for (i = 0; i < 31; i++) {
        alpha = sindf(i * 3.0f) * 255.0f;
        scale = sindf(i * 5.0f) * 2.0f;
        for (j = 0; j < count; j++) {
            espTPLvlSet(sprites[j], alpha);
            espScaleSet(sprites[j], scale, scale);
        }
        HuPrcVSleep();
    }
    return mgmode_WinnerCount != 0;
}

extern u8 mgmode_WinGoalTbl[];

// Return 1 if one more win finishes the match.
s32 mgmode_GoalCheck(void) {
    s16 i;

    mgmode_WinnersGet(pauseInfoProc[2]);
    for (i = 0; i < mgmode_WinnerCount; i++) {
        if (mgmode_PlayerMarks[mgmode_Winners[i] + 1] + 1 >= mgmode_WinGoalTbl[(&omobjlast)[4]]) {
            return 1;
        }
    }
    return 0;
}

// Fade the score board out and delete it.
void mgmode_MarksKill(void) {
    s16 i;
    s16 j;

    for (i = 0; i < 28; i++) {
        espScaleSet(mgmode_MarkSprs[i], 0.0f, 0.0f);
    }
    for (i = 0; i < 4; i++) {
        mgmode_SprSetTPLvl(mgmode_MarkBackSprs, i + 5, 0);
    }
    for (j = 0; j < 6; j++) {
        for (i = 0; i < 4; i++) {
            mgmode_SprSetTPLvl(mgmode_MarkBackSprs, i + 5, (1.0 - j / 5.0) * 255.0);
        }
        for (i = 0; i < 28; i++) {
            espScaleSet(mgmode_MarkSprs[i], 1.0 - j / 5.0, 1.0 - j / 5.0);
        }
        HuPrcVSleep();
    }
    for (j = 0; j < 6; j++) {
        for (i = 0; i < 4; i++) {
            mgmode_SprSetTPLvl(mgmode_MarkBackSprs, i + 1, (1.0 - j / 5.0) * 255.0);
        }
        mgmode_SprSetTPLvl(mgmode_MarkBackSprs, 0, (1.0 - j / 5.0) * 192.0);
        HuPrcVSleep();
    }
    mgmode_SprSetKill(mgmode_MarkBackSprs);
    for (i = 0; i < 28; i++) {
        espKill(mgmode_MarkSprs[i]);
    }
    HuSprKill(mgmode_MarkPicData);
}

// Shrink the sign's row for the mini-game type.
void mgmode_TypeRowShrink(void) {
    s16 i;

    for (i = 0; i < 6; i++) {
        mgmode_SprSetScale(mgmode_RuleSignSprs, (s16)(D_800D4190_main.event + 4), 0.7f, (1.0f - i / 5.0f) * 0.7f);
        HuPrcVSleep();
    }
}

// Shrink the sign's row for the number of wins.
void mgmode_GoalRowShrink(void) {
    s16 i;

    for (i = 0; i < 6; i++) {
        mgmode_SprSetScale(mgmode_RuleSignSprs, (s16)(((u16 *)&omobjlast)[4] + 1), 0.7f, (1.0f - i / 5.0f) * 0.7f);
        HuPrcVSleep();
    }
}

void mgmode_SparklesOn(s16);
void mgmode_SparklesOff(s16);

// Turn the sparkles of the winning groups on or off.
void mgmode_WinnerSparklesSet(s32 on) {
    s16 grp[4];
    s16 i;
    s16 j;
    s16 g;
    s16 k;

    for (i = 0; i < 4; i++) {
        grp[i] = rmonRdbReadBuf[0x800 + i];
    }
    k = 0;
    for (g = 0; g < 4; g++) {
        for (i = 0; i < 4; i++) {
            if (g == grp[i]) {
                for (j = 0; j < mgmode_WinnerCount; j++) {
                    if (mgmode_Winners[j] == i) {
                        break;
                    }
                }
                if (j != mgmode_WinnerCount) {
                    if (on) {
                        mgmode_SparklesOn(k);
                    } else {
                        mgmode_SparklesOff(k);
                    }
                    grp[i] = -1;
                }
                k++;
            }
        }
    }
}
