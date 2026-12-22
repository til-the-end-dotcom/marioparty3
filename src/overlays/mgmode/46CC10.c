#include "common.h"
#include "mgmode.h"

typedef struct MgTeamSpr {
    s32 id;
    u16 attr;
    s16 x;
    s16 y;
    s16 pad;
} MgTeamSpr;
extern s8 mgmode_PlayerMenuOpenData1[];
extern s8 mgmode_PlayerMenuOpenData2[];
extern u8 mgmode_PlayerMenuOpenData3[];
extern u8 mgmode_PlayerMenuOpenData4[];
extern MgTeamSpr mgmode_PlayerMenuOpenData5[];
extern u8 *mgmode_PlayerMenuOpenData6;
extern s8 mgmode_PlayerMenuOpenData8[];
s32 mgmode_SprSetCreate(MgTeamSpr *);
void mgmode_PlayerIconsPlace(s16, s16);
void mgmode_PlayerFramePlace(s32, s16);

extern const u8 mgmode_ModelsAttachData4[];
extern char mgmode_UnlockNewsShowData2[];
extern u8 mgmode_ModelsAttachData5[];
extern s16 mgmode_CoinTotalSayData1;
void mgmode_TypeSelect(s16);
void mgmode_RecordListShow(s32, s16, s16);

typedef struct MgModeTblEntry {
    s32 unk_00;
    u8 type;
    u8 unk_05;
    u16 flags;
    char unk_08[0xC];
} MgModeTblEntry;
extern MgModeTblEntry minigameInfoTbl[];
extern u8 mgmode_GameListsMakeData1[8][20];
extern u8 mgmode_GameListsMakeData2[8];
extern u8 mgmode_GameListsMakeData3[8][20];
extern u8 mgmode_GameListsMakeData4[8];
extern u8 mgmode_GameListsMakeData5;
extern u8 mgmode_GameListsMakeData6;
extern u8 mgmode_GameListsMakeData7;
extern u16 mgmode_GameListsMakeData8;
extern u16 mgmode_GameListsMakeData9;
extern s16 mgmode_GameListsMakeData10;

extern s16 mgmode_DebugCameraData1;
extern u8 mgmode_DebugOn;

extern const char mgmode_UnlockNewsShowData1[];
u16 GWMgRecordGet(s16);
void espScaleSet(u16, f32, f32);

extern s32 mgmode_PlayerMenuOpenData9;
extern s16 mgmode_PlayerMenuOpenData7;
void mgmode_SprSetKill(s32);

extern s16 mgmode_GameSelectData4[];
extern Vec mgmode_ModelsAttachData6[][25];

void mgmode_ExitUpdate(omObjData *);
extern u8 mgmode_ExitRequestF;
extern s16 mgmode_ExitType;

extern s16 mgmode_SceneSetupData5;
extern Gfx mgmode_DepthClearData1[];

extern s16 D_800CB890_main[];
extern u8 D_800CB8B1_main[];
extern s16 D_800CC698_main;
extern u16 D_800CE298_main[];
extern s8 D_800CE20A_main;
extern s16 D_800D0468_main;
extern s16 D_800D1FE0_main;
extern f32 mgmode_SceneSetupData1;
extern s16 mgmode_SceneSetupData3;
extern f32 mgmode_SceneSetupData4;
extern f32 mgmode_SceneSetupData6;
extern Vec mgmode_SceneSetupData7;
extern Vec mgmode_PrevRot;
extern f32 mgmode_SceneSetupData9;
void mgmode_GameListsMake(s32);
void HmfLightStatSet(s32, s32, s32);
void mgmode_SceneStart(void);
extern s16 mgmode_ControllerNo;
extern u8 mgmode_SceneSetupData8;
extern u8 mgmode_SceneSetupData2;
extern s16 mgmode_TypeCounts[];
void mgmode_CameraProc(void);
void mgmode_BattleSetup(void);
s32 mgmode_GoalCheck(void);
void mgmode_SeriesSetup(void);
void mgmode_CursorProc(void);
void mgmode_FlagsRestore(void);
void mgmode_DepthClear(Gfx **);
void mgmode_ExitWatch(omObjData *);

// Set up the object manager, cameras and lights.
void mgmode_SceneSetup(void) {
    s16 i;
    HmfModel *m;

    omInitObjMan(20, 10);
    Hu3DCamInit(2);
    HuWinInit();
    HmfSprInit(20);
    Hu3DBGColorSet(0, 0, 0);
    D_800CD280_main = 1;
    D_800D6A58_main = 1;
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    ScissorSet(1, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    mgmode_PrevRot.z = 90.0f;
    CZoom = 660.0f;
    Center.x = 0.0f;
    Center.y = 181.0f;
    Center.z = -395.0f;
    mgmode_SceneSetupData1 = 40.0f;
    mgmode_PrevRot = CRot;
    mgmode_SceneSetupData9 = CZoom;
    mgmode_SceneSetupData7 = Center;
    mgmode_SceneSetupData4 = 80.0f;
    mgmode_SceneSetupData6 = 1800.0f;
    Hu3DCamSetPerspective(0, mgmode_SceneSetupData1, 80.0f, 1800.0f);
    Hu3DCamSetPerspective(1, mgmode_SceneSetupData1, mgmode_SceneSetupData4, mgmode_SceneSetupData6);
    HmfLightMaxSet(4);
    HmfLightColorSet(1, 0x40, 0x40, 0x40);
    HmfLightDirSet(1, 0.0f, 119.0f, 0.0f);
    HmfLightStatSet(0, 1, 1);
    HmfLightColorSet(2, 0x96, 0x96, 0x6E);
    HmfLightDirSet(2, 40.0f, 42.0f, 104.0f);
    HmfLightColorSet(3, 0, 0, 0);
    omAddObj(10000, 0, 0, -1, mgmode_ExitWatch);
    omPrcSetStatBit(omAddPrcObj(mgmode_CameraProc, 0x1100, 0x1000, 0), 0xA0);
    omAddPrcObj(mgmode_CursorProc, 0x3F00, 0x800, 0);
    mgmode_GameListsMake(0);
    if ((u16)omovlevtno < 2 || (u16)omovlevtno - 6U < 2) {
        omAddPrcObj(mgmode_SceneStart, 0x3FF6, 0x2000, 0);
        HuAudSeqPlay(8);
    } else if (omovlevtno == 2 || omovlevtno == 4) {
        mgmode_GameListsMake(1);
        HmfLightColorSet(3, 0x82, 0x82, 0x32);
        HmfLightDirSet(3, -17.0f, -101.0f, -61.0f);
        omAddPrcObj(mgmode_BattleSetup, 0x3FF6, 0x2000, 0);
        if (omovlevtno == 4) {
            if (mgmode_GoalCheck() == 0) {
                HuAudSeqPlay(0x4C);
            } else {
                HuAudSeqPlay(0x16);
            }
        } else {
            HuAudSeqPlay(0x4C);
        }
    } else if (omovlevtno == 3 || omovlevtno == 5) {
        omAddPrcObj(mgmode_SeriesSetup, 0x3FF6, 0x2000, 0);
        if (omovlevtno == 5 && D_800D1FE0_main + D_800CB890_main[2] * GwPlayer[0].bonusCoin >= 1000) {
            HuAudSeqPlay(0x46);
        } else {
            HuAudSeqPlay(0x4D);
        }
    }
    if (omovlevtno != 0) {
        for (i = 0; i < 10; i++) {
            if (D_800CE298_main[i + 4] != GwCommon.mgRecord[i]) {
                break;
            }
        }
        if (i != 10) {
            mgmode_FlagsRestore();
        }
    }
    for (i = 0; i < 10; i++) {
        D_800CE298_main[i + 4] = GwCommon.mgRecord[i];
    }
    mgmode_ControllerNo = 0;
    mgmode_SceneSetupData3 = 0;
    _ClearFlag(0xD);
    _SetFlag(0x1C);
    D_800CE20A_main = 0;
    m = &HmfModelData[D_800D0468_main];
    m->unk00 = (m->unk00 & 0xF9) | 3;
    Hu3DModelCameraSet(D_800D0468_main, 1);
    mgmode_SceneSetupData8 = 0;
    mgmode_SceneSetupData2 = 0;
    for (i = 0; i < 6; i++) {
        if (mgmode_TypeCounts[i] >= 3) {
            mgmode_SceneSetupData2 = 1;
            break;
        }
    }
    if (_CheckFlag(0x1D) != 0) {
        mgmode_SceneSetupData8 = 1;
    }
    mgmode_SceneSetupData5 = 0;
    Hu3DModelCameraSet(Hu3DHookFuncCreate(0, (void *)mgmode_DepthClear, 0), 2);
    for (i = 0; i < 4; i++) {
        D_800CB8B1_main[i] = 0;
    }
    D_800CC698_main = 0;
    for (i = 0; i < 4; i++) {
        GwPlayer[i].star = 0;
    }
}

const u8 mgmode_SceneStartData5[] = "00";

const u8 mgmode_SceneStartData6[] = "door_b";

const u8 mgmode_SceneStartData7[] = "door_g";

typedef struct MgModeHmfPart {
    /* 0x00 */ char unk00[0x24];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ char unk26[0x42];
} MgModeHmfPart; // sizeof 0x68

extern u8 mgmode_SceneStartData2[];
extern void *mgmode_Views;
extern u8 mgmode_SceneStartData4[];
extern const u8 mgmode_SceneStartData5[];
extern const u8 mgmode_SceneStartData6[];
extern const u8 mgmode_SceneStartData7[];
extern u8 mgmode_SceneStartData9[];
extern u8 mgmode_SceneStartData10[];
extern u8 mgmode_SceneStartData3[];
extern s8 D_800D2120_main[];
extern s16 mgmode_SceneStartData8;
extern s16 mgmode_InfoWin;
extern s16 mgmode_MesWin;
extern s16 mgmode_SceneStartData11[];
extern s16 mgmode_Models[];
extern s16 mgmode_SceneStartData12;
extern u8 mgmode_ViewNo;
extern s16 mgmode_SceneStartData13;
extern u8 mgmode_SceneStartData1;
void mgmode_ModelsCreate(void *);
void mgmode_ModelsAttach(void);
void mgmode_FloatModelProc(void);
s16 mgmode_UnlockNewsShow(void);
void mgmode_CoinTotalSay(s32);
void mgmode_TypeMenuOpen(void);
void mgmode_ViewSet(s32);
void mgmode_ViewMove(s32, s32, s32, s32);
void mgmode_CursorJump(s32);
void mgmode_CursorPlacesSet(void *);
void mgmode_CursorSpeedSet(s32);
void mgmode_CursorPlaceSet(s32);
void mgmode_CursorDispSet(s32);
s32 Hu3DModelObjGroupGet(s16, void *);
void Hu3DMtxCopy(s32, void *);
void Hu3DMtxRotApply(s32, f32, f32, f32);
s16 Hu3DObjIndexGet(HmfData *, char *);

// Create the room's models and windows and start the screen.
void mgmode_SceneStart(void) {
    s16 size[2];
    HmfData *hmf;
    s32 mdl;
    s16 i;
    s32 mes;

    mgmode_Views = mgmode_SceneStartData2;
    mgmode_ModelsCreate(mgmode_SceneStartData4);
    mgmode_ModelsAttach();
    WipeCreateIn(11, 16);
    omAddPrcObj(mgmode_FloatModelProc, 0x3FF6, 0x1000, 0);
    HuWinMesRangeSizeGet(size, 0x5700, 0x570A);
    mgmode_MesWin = HuWinPortraitCreate(-1, (320 - size[0]) / 2, 224 - size[1], size[0], size[1], 0);
    HuWinPadMaskSet(mgmode_MesWin, 1 << mgmode_ControllerNo);
    HuWinInsertMesSizeSet((u32)mgmode_SceneStartData5, 0);
    HuWinMesRangeSizeGet(size, 0x570B, 0x5728);
    mgmode_InfoWin = HuWinPortraitCreate(-1, (320 - size[0]) / 2, 224 - size[1], size[0], size[1], 0);
    HuWinPadMaskSet(mgmode_InfoWin, 1 << mgmode_ControllerNo);
    if (omovlevtno == 0 || omovlevtno == 6 || omovlevtno == 7) {
        mgmode_SceneStartData8 = 0;
        for (i = 0; i < 10; i++) {
            D_800D2120_main[i + 4] = -1;
        }
        Hu3DMotionSet(mgmode_Models[15], mgmode_SceneStartData11[0]);
        Hu3DMotionAttrChange(mgmode_Models[15], 2, 2);
        if (omovlevtno == 0) {
            mgmode_ViewSet(0);
            while (WipeStatGet() != 0) {
                HuPrcVSleep();
            }
            Hu3DMotionShiftSet(mgmode_Models[15], mgmode_SceneStartData11[1], 0, 15, 2);
            mgmode_ViewMove(1, 30, 1, -1);
            HuAudFXPlay(0x298);
        } else if (omovlevtno == 6) {
            mgmode_ViewSet(0x11);
            while (WipeStatGet() != 0) {
                HuPrcVSleep();
            }
            mdl = Hu3DModelObjGroupGet(mgmode_Models[3], mgmode_SceneStartData6);
            RepeatVibrator(mgmode_ControllerNo, 5, 0, 5);
            HuAudFXPlay(0x2EB);
            for (i = 0; i < 19; i++) {
                HuPrcVSleep();
                Hu3DMtxCopy(mdl + 0x58, mgmode_SceneStartData9);
                Hu3DMtxRotApply(mdl + 0x58, 0.0f, i * 5, 0.0f);
            }
            mgmode_ViewMove(0x12, 20, 1, -1);
            Hu3DMtxCopy(mdl + 0x58, mgmode_SceneStartData9);
            mgmode_ViewMove(1, 30, 1, -1);
        } else if (omovlevtno == 7) {
            mgmode_ViewSet(0x13);
            while (WipeStatGet() != 0) {
                HuPrcVSleep();
            }
            mdl = Hu3DModelObjGroupGet(mgmode_Models[3], mgmode_SceneStartData7);
            RepeatVibrator(mgmode_ControllerNo, 5, 0, 5);
            HuAudFXPlay(0x2EB);
            for (i = 0; i < 19; i++) {
                HuPrcVSleep();
                Hu3DMtxCopy(mdl + 0x58, mgmode_SceneStartData10);
                Hu3DMtxRotApply(mdl + 0x58, 0.0f, -i * 5, 0.0f);
            }
            mgmode_ViewMove(0x14, 20, 1, -1);
            Hu3DMtxCopy(mdl + 0x58, mgmode_SceneStartData10);
            mgmode_ViewMove(1, 30, 1, -1);
        }
        hmf = HmfModelData[mgmode_Models[0]].hmf;
        ((MgModeHmfPart *)hmf->unk60)[Hu3DObjIndexGet(hmf, "fog")].unk24 = 1;
        mgmode_CursorPlacesSet(mgmode_SceneStartData3);
        mgmode_CursorJump(0);
        mgmode_UnlockNewsShow();
        if (omovlevtno == 0 && _CheckFlag(0x11) == 0) {
            _SetFlag(0x11);
            mgmode_SceneStartData1 = 1;
            if (mgmode_TypeCounts[0] + mgmode_TypeCounts[1] + mgmode_TypeCounts[2] + mgmode_TypeCounts[3] +
                    mgmode_TypeCounts[4] + mgmode_TypeCounts[5] + mgmode_TypeCounts[7] <
                0x43) {
                HuWinMesSet(mgmode_MesWin, 0x5700, -1, -1);
            } else {
                HuWinMesSet(mgmode_MesWin, 0x5701, -1, -1);
            }
            HuWinPortraitOpen(mgmode_MesWin);
            while (HuWinStatGet(mgmode_MesWin) != 0) {
                HuPrcVSleep();
            }
            mgmode_CursorDispSet(1);
            HuWinMesSet(mgmode_MesWin, 0x5702, -1, -1);
        } else {
            mgmode_CursorDispSet(1);
            HuWinMesSet(mgmode_MesWin, 0x5702, -1, -1);
            HuWinPortraitOpen(mgmode_MesWin);
        }
        HuPrcSleep(5);
    } else if (omovlevtno == 1) {
        hmf = HmfModelData[mgmode_Models[0]].hmf;
        ((MgModeHmfPart *)hmf->unk60)[Hu3DObjIndexGet(hmf, "fog")].unk24 = 1;
        mgmode_SceneStartData8 = 0;
        mgmode_ViewSet(2);
        Hu3DMotionSet(mgmode_Models[15], mgmode_SceneStartData11[1]);
        Hu3DMotionAttrChange(mgmode_Models[15], 2, 2);
        mgmode_TypeMenuOpen();
        Hu3DMotionShiftSet(mgmode_Models[15], mgmode_SceneStartData11[0], 0, 8, 2);
    }
    if (mgmode_SceneSetupData8 != 0) {
        hmf = HmfModelData[mgmode_Models[3]].hmf;
        ((MgModeHmfPart *)hmf->unk60)[Hu3DObjIndexGet(hmf, "harigami_g")].unk24 = 1;
    }
    if (mgmode_SceneSetupData2 != 0) {
        hmf = HmfModelData[mgmode_Models[3]].hmf;
        ((MgModeHmfPart *)hmf->unk60)[Hu3DObjIndexGet(hmf, "harigami_b")].unk24 = 1;
    }
    while (1) {
        HuPrcVSleep();
        mgmode_CursorSpeedSet(5);
        switch (mgmode_ViewNo) {
            case 1:
                if (D_800D5558_main[mgmode_ControllerNo] & 0x8000) {
                    HuAudFXPlay(2);
                    mgmode_CursorDispSet(0);
                    Hu3DMotionShiftSet(mgmode_Models[15], mgmode_SceneStartData11[1], 0, 8, 2);
                    HuWinPortraitClose(mgmode_MesWin, 0);
                    mgmode_CoinTotalSay(0);
                    Hu3DMotionShiftSet(mgmode_Models[15], mgmode_SceneStartData11[0], 0, 8, 2);
                } else if (D_800C9520_main[mgmode_ControllerNo] & 0x200) {
                    HuAudFXPlay(1);
                    HuWinPortraitClose(mgmode_MesWin, 0);
                    mgmode_SceneStartData8 = 4;
                    mgmode_CursorSpeedSet(20);
                    mgmode_CursorPlaceSet(4);
                    mgmode_ViewMove(3, 20, 1, -1);
                    if (mgmode_SceneSetupData8 != 0) {
                        HuWinMesSet(mgmode_MesWin, 0x5703, -1, -1);
                    } else {
                        HuWinMesSet(mgmode_MesWin, 0x5704, -1, -1);
                    }
                    HuWinPortraitOpen(mgmode_MesWin);
                } else if (D_800C9520_main[mgmode_ControllerNo] & 0x100) {
                    HuAudFXPlay(1);
                    HuWinPortraitClose(mgmode_MesWin, 0);
                    mgmode_SceneStartData8 = 2;
                    mgmode_CursorSpeedSet(20);
                    mgmode_CursorPlaceSet(2);
                    mgmode_ViewMove(4, 20, 1, -1);
                    if (mgmode_SceneSetupData2 != 0) {
                        HuWinMesSet(mgmode_MesWin, 0x5706, -1, -1);
                    } else {
                        HuWinMesSet(mgmode_MesWin, 0x5707, -1, -1);
                    }
                    HuWinPortraitOpen(mgmode_MesWin);
                }
                break;
            case 3:
                if (D_800D5558_main[mgmode_ControllerNo] & 0x8000) {
                    if (mgmode_SceneSetupData8 == 0) {
                        HuAudFXPlay(2);
                        HuWinMesSet(mgmode_MesWin, 0x5705, -1, -1);
                        while (HuWinStatGet(mgmode_MesWin) != 0) {
                            HuPrcVSleep();
                        }
                        HuWinMesSet(mgmode_MesWin, 0x5704, -1, -1);
                    } else {
                        mgmode_CursorDispSet(0);
                        HuWinPortraitClose(mgmode_MesWin, 0);
                        mdl = Hu3DModelObjGroupGet(mgmode_Models[3], mgmode_SceneStartData7);
                        RepeatVibrator(mgmode_ControllerNo, 5, 0, 5);
                        HuAudFXPlay(0x2EB);
                        for (i = 0; i < 19; i++) {
                            HuPrcVSleep();
                            Hu3DMtxCopy(mdl + 0x58, mgmode_SceneStartData10);
                            Hu3DMtxRotApply(mdl + 0x58, 0.0f, -i * 5, 0.0f);
                        }
                        mgmode_ViewMove(0xF, 20, 1, -1);
                        omOvlHisChg(0, 0x69, 7, 0x84);
                        mgmode_ExitRequestF = 1;
                        mgmode_SceneStartData13 = 0x69;
                        mgmode_SceneStartData12 = 3;
                        mgmode_ExitType = 0x82;
                        HuAudSeqFadeOut(60);
                        while (1) {
                            HuPrcVSleep();
                        }
                    }
                } else if (D_800C9520_main[mgmode_ControllerNo] & 0x100) {
                    HuAudFXPlay(1);
                    HuWinPortraitClose(mgmode_MesWin, 0);
                    mgmode_CursorSpeedSet(20);
                    mgmode_SceneStartData8 = 0;
                    mgmode_CursorPlaceSet(0);
                    mgmode_ViewMove(1, 20, 1, -1);
                    HuWinMesSet(mgmode_MesWin, 0x5702, -1, -1);
                    HuWinPortraitOpen(mgmode_MesWin);
                } else if (D_800C9520_main[mgmode_ControllerNo] & 0x200) {
                    HuAudFXPlay(1);
                    HuWinPortraitClose(mgmode_MesWin, 0);
                    mgmode_CursorSpeedSet(10);
                    mgmode_SceneStartData8 = 3;
                    mgmode_CursorPlaceSet(3);
                    mgmode_ViewMove(5, 10, 1, -1);
                    HuWinMesSet(mgmode_MesWin, 0x5709, -1, -1);
                    HuWinPortraitOpen(mgmode_MesWin);
                }
                break;
            case 4:
                if (D_800D5558_main[mgmode_ControllerNo] & 0x8000) {
                    if (mgmode_SceneSetupData2 == 0) {
                        HuAudFXPlay(2);
                        HuWinMesSet(mgmode_MesWin, 0x5708, -1, -1);
                        while (HuWinStatGet(mgmode_MesWin) != 0) {
                            HuPrcVSleep();
                        }
                        HuWinMesSet(mgmode_MesWin, 0x5707, -1, -1);
                    } else {
                        mgmode_CursorDispSet(0);
                        HuWinPortraitClose(mgmode_MesWin, 0);
                        mdl = Hu3DModelObjGroupGet(mgmode_Models[3], mgmode_SceneStartData6);
                        RepeatVibrator(mgmode_ControllerNo, 5, 0, 5);
                        HuAudFXPlay(0x2EB);
                        for (i = 0; i < 19; i++) {
                            HuPrcVSleep();
                            Hu3DMtxCopy(mdl + 0x58, mgmode_SceneStartData9);
                            Hu3DMtxRotApply(mdl + 0x58, 0.0f, i * 5, 0.0f);
                        }
                        mgmode_ViewMove(0xE, 20, 1, -1);
                        omOvlHisChg(0, 0x69, 6, 0x84);
                        mgmode_ExitRequestF = 1;
                        mgmode_SceneStartData13 = 0x69;
                        mgmode_SceneStartData12 = 2;
                        mgmode_ExitType = 0x82;
                        HuAudSeqFadeOut(60);
                        while (1) {
                            HuPrcVSleep();
                        }
                    }
                } else if (D_800C9520_main[mgmode_ControllerNo] & 0x200) {
                    HuAudFXPlay(1);
                    HuWinPortraitClose(mgmode_MesWin, 0);
                    mgmode_CursorSpeedSet(20);
                    mgmode_SceneStartData8 = 0;
                    mgmode_CursorPlaceSet(0);
                    mgmode_ViewMove(1, 20, 1, -1);
                    HuWinMesSet(mgmode_MesWin, 0x5702, -1, -1);
                    HuWinPortraitOpen(mgmode_MesWin);
                } else if (D_800C9520_main[mgmode_ControllerNo] & 0x100) {
                    HuAudFXPlay(1);
                    HuWinPortraitClose(mgmode_MesWin, 0);
                    mgmode_CursorSpeedSet(10);
                    mgmode_SceneStartData8 = 3;
                    mgmode_CursorPlaceSet(3);
                    mgmode_ViewMove(5, 10, 1, -1);
                    HuWinMesSet(mgmode_MesWin, 0x5709, -1, -1);
                    HuWinPortraitOpen(mgmode_MesWin);
                }
                break;
            case 5:
                if (D_800D5558_main[mgmode_ControllerNo] & 0x8000) {
                    HuAudFXPlay(2);
                    HuWinMesSet(mgmode_MesWin, 0x570A, -1, -1);
                    while (HuWinStatGet(mgmode_MesWin) != 0) {
                        HuPrcVSleep();
                    }
                    if ((s16)HuWinChoiceWait(mgmode_MesWin, 0, 0) == 0) {
                        HuWinPortraitClose(mgmode_MesWin, 0);
                        WipeCreateOut(11, 15);
                        HuAudSeqFadeOut(60);
                        mgmode_ViewMove(0x10, 20, 1, -1);
                        mgmode_ExitType = 0x80;
                        mgmode_ExitRequestF = 1;
                        mgmode_SceneStartData1 = 1;
                        while (1) {
                            HuPrcVSleep();
                        }
                    }
                    HuWinMesSet(mgmode_MesWin, 0x5709, -1, -1);
                } else {
                    mgmode_CursorSpeedSet(10);
                    if (D_800C9520_main[mgmode_ControllerNo] & 0x200) {
                        HuAudFXPlay(1);
                        HuWinPortraitClose(mgmode_MesWin, 0);
                        mgmode_SceneStartData8 = 2;
                        mgmode_CursorPlaceSet(2);
                        mgmode_ViewMove(4, 10, 1, -1);
                        if (mgmode_SceneSetupData2 != 0) {
                            HuWinMesSet(mgmode_MesWin, 0x5706, -1, -1);
                        } else {
                            HuWinMesSet(mgmode_MesWin, 0x5707, -1, -1);
                        }
                        HuWinPortraitOpen(mgmode_MesWin);
                    } else if (D_800C9520_main[mgmode_ControllerNo] & 0x100) {
                        HuAudFXPlay(1);
                        HuWinPortraitClose(mgmode_MesWin, 0);
                        mgmode_SceneStartData8 = 4;
                        mgmode_CursorPlaceSet(4);
                        mgmode_ViewMove(3, 10, 1, -1);
                        if (mgmode_SceneSetupData8 != 0) {
                            HuWinMesSet(mgmode_MesWin, 0x5703, -1, -1);
                        } else {
                            HuWinMesSet(mgmode_MesWin, 0x5704, -1, -1);
                        }
                        HuWinPortraitOpen(mgmode_MesWin);
                    }
                }
                break;
        }
        if ((D_800D5558_main[mgmode_ControllerNo] & 0x4000) && mgmode_ViewNo != 5) {
            HuAudFXPlay(1);
            HuWinPortraitClose(mgmode_MesWin, 0);
            mgmode_CursorSpeedSet(20);
            mgmode_SceneStartData8 = 3;
            mgmode_CursorPlaceSet(3);
            mgmode_ViewMove(5, 20, 1, -1);
            HuWinMesSet(mgmode_MesWin, 0x5709, -1, -1);
            HuWinPortraitOpen(mgmode_MesWin);
        }
    }
}

// Announce newly unlocked things; return 0 if there are none.
s16 mgmode_UnlockNewsShow(void) {
    s16 size[2];
    s16 count;
    s16 win;
    s16 total;
    s16 left;

    count = 0;
    if (_CheckFlag(0x1E) && !_CheckFlag(0x2A)) {
        count = 1;
        _SetFlag(0x2A);
    }
    if (mgmode_TypeCounts[0] >= 20 && mgmode_TypeCounts[1] >= 10 && mgmode_TypeCounts[2] >= 10 &&
        mgmode_TypeCounts[3] >= 8 && mgmode_TypeCounts[4] >= 10 && mgmode_TypeCounts[5] >= 6 && !_CheckFlag(0x2B)) {
        count++;
        _SetFlag(0x2B);
    }
    if (_CheckFlag(0x1F) && !_CheckFlag(0x2C)) {
        count++;
        _SetFlag(0x2C);
    }
    if (count == 0) {
        return 0;
    }
    HuWinInsertMesSizeSet((u32)mgmode_SceneStartData5, 0);
    HuWinInsertMesSizeSet((u32)mgmode_SceneStartData5, 1);
    HuWinMesRangeSizeGet(size, 0x570D, 0x5710);
    win = HuWinPortraitCreate(-1, (320 - size[0]) / 2, 224 - size[1], size[0], size[1], 0);
    HuWinPadMaskSet(win, 1 << mgmode_ControllerNo);
    HuWinMesSet(win, 0x570D, -1, -1);
    HuWinPortraitOpen(win);
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    if (count == 3) {
        HuWinMesSet(win, 0x570F, -1, -1);
    } else {
        sprintf(mgmode_UnlockNewsShowData2, mgmode_UnlockNewsShowData1, count);
        HuWinInsertMesSet(win, (u32)mgmode_UnlockNewsShowData2, 0);
        HuWinMesSet(win, 0x570E, -1, -1);
    }
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    total = mgmode_TypeCounts[0] + mgmode_TypeCounts[1] + mgmode_TypeCounts[2] + mgmode_TypeCounts[3] +
            mgmode_TypeCounts[4] + mgmode_TypeCounts[5] + mgmode_TypeCounts[7];
    left = 67 - total;
    if (left == 0) {
        HuWinMesSet(win, 0x5711, -1, -1);
    } else {
        sprintf(mgmode_UnlockNewsShowData2, mgmode_UnlockNewsShowData1, total);
        HuWinInsertMesSet(win, (u32)mgmode_UnlockNewsShowData2, 0);
        HuWinMesSet(win, 0x5710, -1, -1);
    }
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    HuWinPortraitClose(win, 0);
    HuWinKill(win);
    mgmode_FlagsRestore();
    return count;
}

// Make one model float up and down.
void mgmode_FloatModelProc(void) {
    s32 t;

    t = 0;
    Hu3DModelScaleSet(mgmode_Models[5], 0.5f, 0.5f, 0.5f);
    while (TRUE) {
        HuPrcVSleep();
        HmfModelData[mgmode_Models[5]].pos.y = sindf(t) * 20.0f;
        t += 2;
        if (t >= 360 + 1) {
            t -= 360;
        }
    }
}

const char mgmode_UnlockNewsShowData1[] = "%d";

const char mgmode_MenuData1[] = "book_7";

const char mgmode_MenuData2[] = "book_6";

const char mgmode_MenuData3[] = "book_5";

const char mgmode_MenuData4[] = "book_4";

const char mgmode_MenuData5[] = "book_3";

const char mgmode_MenuData6[] = "book_2";

const char mgmode_MenuData7[] = "book_1";

const u8 mgmode_ModelsAttachData4[] = "moniter_R";

extern u8 D_800D1FF0_main;
extern s32 mgmode_ModelsAttachData1[];
extern char *mgmode_ModelsAttachData2[];
extern u8 mgmode_ModelsAttachData3[];
extern u8 mgmode_ModelsAttachData7[][25];

typedef struct MgBoardFace {
    u8 n;
    char pad1[3];
    s16 idx[10];
} MgBoardFace;

typedef struct MgBoardPart {
    char pad0[0x2C];
    s16 start;
    s16 count;
    char pad30[0x38];
} MgBoardPart;

// Attach the extra models to their parts and set them up.
void mgmode_ModelsAttach(void) {
    s16 order[20];
    Vec tmp;
    HmfData *hmf;
    MgBoardFace *face;
    Vtx *vtx;
    s16 model;
    s16 i;
    s16 k;
    s16 j;
    s16 f;
    s16 part;
    s16 n;
    s16 t;
    f32 x;
    f32 y;
    f32 z;
    void *data;

    Hu3DMtxCopy((s32)mgmode_ModelsAttachData5, (void *)(Hu3DModelObjGroupGet(mgmode_Models[6], mgmode_ModelsAttachData4) + 0x58));
    Hu3DMtxCopy((s32)mgmode_SceneStartData9, (void *)(Hu3DModelObjGroupGet(mgmode_Models[3], mgmode_SceneStartData6) + 0x58));
    Hu3DMtxCopy((s32)mgmode_SceneStartData10, (void *)(Hu3DModelObjGroupGet(mgmode_Models[3], mgmode_SceneStartData7) + 0x58));
    model = mgmode_Models[2];
    Hu3DModelObjAllAttrChange(model, 0x20000, 0x20000);
    Hu3DModelRemakeStatic(model);
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelDynamicFree(model);
    hmf = HmfModelData[model].hmf;
    for (i = 0; i < 7; i++) {
        part = Hu3DObjIndexGet(hmf, mgmode_ModelsAttachData2[i]);
        face = (MgBoardFace *)(*(s32 *)&hmf->unkB0) + ((MgBoardPart *)hmf->unk60)[part].start;
        vtx = hmf->unk40;
        n = ((MgBoardPart *)hmf->unk60)[part].count;
        for (k = 0; k < n; k++, face++) {
            x = y = z = 0.0f;
            for (j = 0; j < face->n; j++) {
                x += vtx[face->idx[j]].v.ob[0];
                y += vtx[face->idx[j]].v.ob[1];
                z += vtx[face->idx[j]].v.ob[2];
            }
            mgmode_ModelsAttachData6[i][k].x = x / face->n;
            mgmode_ModelsAttachData6[i][k].y = y / face->n;
            mgmode_ModelsAttachData6[i][k].z = z / face->n;
            order[k] = k;
        }
        for (j = n - 1; j >= 0; j--) {
            for (f = 0; f < j; f++) {
                if (mgmode_ModelsAttachData6[i][f].x > mgmode_ModelsAttachData6[i][f + 1].x) {
                    tmp = mgmode_ModelsAttachData6[i][f];
                    mgmode_ModelsAttachData6[i][f] = mgmode_ModelsAttachData6[i][f + 1];
                    mgmode_ModelsAttachData6[i][f + 1] = tmp;
                    t = order[f];
                    order[f] = order[f + 1];
                    order[f + 1] = t;
                }
            }
        }
        for (k = 0; k < n; k++) {
            face = (MgBoardFace *)(*(s32 *)&hmf->unkB0) + (((MgBoardPart *)hmf->unk60)[part].start + order[k]);
            for (f = 0; f < D_800D1FF0_main; f++) {
                vtx = hmf->unk44[f];
                for (j = 0; j < face->n; j++) {
                    if (mgmode_ModelsAttachData7[mgmode_ModelsAttachData1[i]][k] != 0xFF) {
                        if (i == 6 && k == 0) {
                            vtx[face->idx[j]].v.tc[0] += 0x1000;
                        } else {
                            vtx[face->idx[j]].v.tc[0] += mgmode_ModelsAttachData3[i] << 9;
                        }
                    } else {
                        vtx[face->idx[j]].v.tc[0] += 0xE00;
                    }
                }
            }
        }
    }
    model = mgmode_Models[15];
    data = DataRead(0xA002A);
    HmfAnimCreate(HmfModelData[model].hmf, data, 0, "c160n_0_DEF");
    DataClose(data);
    Hu3DModelRemakeStatic(model);
    Hu3DModelDynamicFree(model);
}

// Show a list of ten mini-game records.
void mgmode_RecordListShow(s32 arg0, s16 arg1, s16 arg2) {
    s16 win[10];
    u8 buf0[32];
    u8 buf1[32];
    u8 buf2[32];
    u8 kinds[10] = { 0, 1, 2, 4, 3, 5, 6, 7, 9, 8 };
    s8 games[10] = { 13, 16, 35, 52, 44, 71, 71, 71, 0, -1 };
    s32 msgs[10] = { 0x4501, 0x4502, 0x4503, 0x4504, 0x4505, 0x4506, 0x4507, 0x4508, 0x4509, 0x450A };
    s16 spr;
    s16 esp;
    s16 cur;
    s16 rec;
    s16 g;
    s32 y;
    s16 y2;
    s16 i;
    s16 j;
    f32 f;
    f32 s;

    HuPrcSleep(3);
    spr = espFileLoad(arg0);
    esp = InitEspriteSlot(spr, 0, 1);
    espPosSet(esp, arg1, arg2);
    espPriSet(esp, 0x8000);
    espScaleSet(esp, 0.0f, 0.0f);
    for (i = 0; i < 10; i++) {
        y = i * 14 - 71;
        win[i] = HuWinPortraitCreate(-1, arg1 - 104, arg2 + y, 0xD5, 0x14, 0);
        HuWinBGTPLvlSet(win[i], 0);
    }
    cur = HuWinPortraitCreate(-1, 0, 0, 0xD2, 0xE, 1);
    HuWinBGColSet(cur, 0xFF, 0xFF, 0xFF);
    HuAudFXPlay(0x2E7);
    for (i = 1; i < 11; i++) {
        f = i;
        s = cosdf(f * 36.0f) * 0.5f + 0.5f;
        espScaleSet(esp, s, sindf(f * 9.0f));
        HuPrcVSleep();
    }
    for (i = 0; i < 10; i++) {
        rec = GWMgRecordGet(kinds[i]);
        if (rec < 0) {
            rec = 0;
        }
        switch (kinds[i]) {
            case 0:
                sprintf((char *)buf0, "%3d", rec);
                HuWinInsertMesSet(win[i], (u32)buf0, 0);
                break;
            case 1:
            case 2:
            case 5:
            case 6:
            case 7:
                sprintf((char *)buf0, mgmode_UnlockNewsShowData1, (s16)(rec / 3600));
                HuWinInsertMesSet(win[i], (u32)buf0, 0);
                rec = rec % 3600;
                sprintf((char *)buf1, "%2d", (s16)(rec / 60));
                if (buf1[0] == ' ') {
                    buf1[0] = '0';
                }
                HuWinInsertMesSet(win[i], (u32)buf1, 1);
                sprintf((char *)buf2, "%2d", (s16)((s16)(rec % 60) / 60.0f * 100.0f));
                if (buf2[0] == ' ') {
                    buf2[0] = '0';
                }
                HuWinInsertMesSet(win[i], (u32)buf2, 2);
                break;
            case 4:
                sprintf((char *)buf0, "%3d", (s16)(rec / 100));
                g = rec % 100;
                HuWinInsertMesSet(win[i], (u32)buf0, 0);
                sprintf((char *)buf1, "%2d", g);
                if (buf1[0] == ' ') {
                    buf1[0] = '0';
                }
                HuWinInsertMesSet(win[i], (u32)buf1, 1);
                break;
            case 3:
            case 9:
                sprintf((char *)buf0, mgmode_UnlockNewsShowData1, (s16)(rec / 1800));
                HuWinInsertMesSet(win[i], (u32)buf0, 0);
                rec = rec % 1800;
                sprintf((char *)buf1, "%2d", (s16)(rec / 30));
                if (buf1[0] == ' ') {
                    buf1[0] = '0';
                }
                HuWinInsertMesSet(win[i], (u32)buf1, 1);
                sprintf((char *)buf2, "%2d", (s16)((s16)(rec % 30) * 0.033333335f * 99.0f));
                if (buf2[0] == ' ') {
                    buf2[0] = '0';
                }
                HuWinInsertMesSet(win[i], (u32)buf2, 2);
                break;
            case 8:
                sprintf((char *)buf0, "%4d", rec);
                HuWinInsertMesSet(win[i], (u32)buf0, 0);
                break;
        }
        HuWinDispOn(win[i]);
        rec = games[i] - 1;
        if (rec == 70 && _CheckFlag(0x2B)) {
            HuWinMesSet(win[i], msgs[i], -1, -1);
        } else if (rec >= 0 && GWMgUnlockCheck(rec)) {
            HuWinMesSet(win[i], msgs[i], -1, -1);
        } else if (rec == -1 && _CheckFlag(0x1E)) {
            HuWinMesSet(win[i], msgs[i], -1, -1);
        } else if (rec == -2 && _CheckFlag(0x1F)) {
            HuWinMesSet(win[i], msgs[i], -1, -1);
        } else {
            HuWinMesSet(win[i], 0x4500, -1, -1);
        }
        HuWinPosSet(cur, arg1, arg2 + (y2 = i * 14 - 62));
        HuWinDispOn(cur);
        HuAudFXPlay(0x2E8);
        for (j = 1; j < 4; j++) {
            HuWinBGTPLvlSet(cur, (1.0f - j / 3.0f) * 256.0f);
            HuPrcVSleep();
        }
    }
    HuWinKill(cur);
    do {
        HuPrcVSleep();
    } while (!(D_800D5558_main[0] & 0xC000));
    for (i = 0; i < 10; i++) {
        HuWinDispOff(win[i]);
    }
    HuAudFXPlay(0x2E9);
    for (i = 1; i < 11; i++) {
        s = 1.0f - sindf(i * 9.0f);
        espScaleSet(esp, s, s);
        HuPrcVSleep();
    }
    for (i = 0; i < 10; i++) {
        HuWinKill(win[i]);
    }
    espKill(esp);
    HuSprKill(spr);
}

// Show how many mini-games there are in all.
void mgmode_CoinTotalSay(s32 arg0) {
    s16 sum;
    s16 ret;
    s16 i;
    s32 mdl;

    sum = mgmode_TypeCounts[0] + mgmode_TypeCounts[1] + mgmode_TypeCounts[2] + mgmode_TypeCounts[3] +
          mgmode_TypeCounts[4] + mgmode_TypeCounts[5] + mgmode_TypeCounts[7];
    if (sum < 0) {
        sum = 0;
    }
    sprintf(mgmode_UnlockNewsShowData2, mgmode_UnlockNewsShowData1, sum);
    HuWinInsertMesSet(mgmode_InfoWin, (u32)mgmode_UnlockNewsShowData2, 0);
    if (arg0 == 0) {
        HuWinMesSet(mgmode_InfoWin, 0x570B, -1, -1);
        HuWinPortraitOpen(mgmode_InfoWin);
        while (HuWinStatGet(mgmode_InfoWin) != 0) {
            HuPrcVSleep();
        }
        HuWinMesSet(mgmode_InfoWin, 0x5712, -1, -1);
        while (HuWinStatGet(mgmode_InfoWin) != 0) {
            HuPrcVSleep();
        }
    } else {
        HuWinMesSet(mgmode_InfoWin, 0x5712, -1, -1);
        HuWinPortraitOpen(mgmode_InfoWin);
        while (HuWinStatGet(mgmode_InfoWin) != 0) {
            HuPrcVSleep();
        }
    }
    ret = HuWinChoiceWait(mgmode_InfoWin, 0, 0);
    HuWinPortraitClose(mgmode_InfoWin, 0);
    if (ret == -1) {
        HuWinMesSet(mgmode_MesWin, 0x5702, -1, -1);
        HuWinPortraitOpen(mgmode_MesWin);
        mgmode_CursorDispSet(1);
        return;
    }
    if (ret == 0) {
        mgmode_CursorDispSet(0);
        mgmode_ViewMove(2, 10, 1, -1);
        HuWinMesSet(mgmode_InfoWin, 0x5713, -1, -1);
        HuWinPortraitOpen(mgmode_InfoWin);
        while (HuWinStatGet(mgmode_InfoWin) != 0) {
            HuPrcVSleep();
        }
        mgmode_TypeSelect(0);
    } else if (ret == 1) {
        mgmode_CursorDispSet(0);
        mdl = Hu3DModelObjGroupGet(mgmode_CoinTotalSayData1, mgmode_ModelsAttachData4);
        HuAudFXPlay(0x245);
        for (i = 0; i < 11; i++) {
            HuPrcVSleep();
            Hu3DMtxCopy(mdl + 0x58, mgmode_ModelsAttachData5);
            Hu3DMtxRotApply(mdl + 0x58, 0.0f, sindf(i * 9) * 117.0f, 0.0f);
        }
        mgmode_ViewMove(6, 10, 1, -1);
        mgmode_RecordListShow(0x12000F, 160, 120);
        mgmode_ViewMove(1, 10, 1, -1);
        HuAudFXPlay(0x245);
        for (i = 0; i < 11; i++) {
            HuPrcVSleep();
            Hu3DMtxCopy(mdl + 0x58, mgmode_ModelsAttachData5);
            Hu3DMtxRotApply(mdl + 0x58, 0.0f, (1.0f - sindf(i * 9)) * 117.0f, 0.0f);
        }
    }
    mgmode_CursorPlacesSet(mgmode_SceneStartData3);
    mgmode_CursorJump(0);
    mgmode_CursorDispSet(1);
    HuWinMesSet(mgmode_MesWin, 0x5702, -1, -1);
    HuWinPortraitOpen(mgmode_MesWin);
}

extern s32 D_800D20AC_main;

// Open the menu of mini-game types.
void mgmode_TypeMenuOpen(void) {
    HuWinDispOn(mgmode_InfoWin);
    mgmode_TypeSelect(((u8 *)&D_800D20AC_main)[4]);
    mgmode_CursorPlacesSet(mgmode_SceneStartData3);
    mgmode_CursorJump(0);
    mgmode_CursorDispSet(1);
    HuWinMesSet(mgmode_MesWin, 0x5702, -1, -1);
    HuWinPortraitOpen(mgmode_MesWin);
}

extern s32 mgmode_TypeCountShowData1[];
extern s16 mgmode_TypeTotals[];

// Show how many mini-games of the chosen type are unlocked.
void mgmode_TypeCountShow(s16 sel) {
    s32 kind;
    s32 msg;

    kind = mgmode_ModelsAttachData1[sel];
    msg = (mgmode_TypeCounts[kind] != 0) ? 7 : 0;
    if (mgmode_TypeCounts[kind] == mgmode_TypeTotals[kind]) {
        msg = 14;
    }
    sprintf(mgmode_UnlockNewsShowData2, mgmode_UnlockNewsShowData1, mgmode_TypeCounts[mgmode_ModelsAttachData1[sel]]);
    HuWinInsertMesSet(mgmode_InfoWin, (u32)mgmode_UnlockNewsShowData2, 0);
    HuWinMesSet(mgmode_InfoWin, mgmode_TypeCountShowData1[msg + sel], -1, -1);
}

extern u8 mgmode_TypeSelectData1[];
void mgmode_TypeCountShow(s16);
void mgmode_GameSelect(s16);
s16 mgmode_CursorNeighborFind(s16, s8);
void mgmode_DpadToStick(void);

// Let the player choose a type of mini-game.
void mgmode_TypeSelect(s16 sel) {
    s16 r;

    mgmode_TypeCountShow(sel);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    mgmode_CursorPlacesSet(mgmode_TypeSelectData1);
    mgmode_CursorJump(sel);
    mgmode_CursorSpeedSet(5);
    mgmode_CursorDispSet(1);
    HuPrcSleep(5);
    while (TRUE) {
        HuPrcVSleep();
        mgmode_DpadToStick();
        if ((D_800CBB6E_main[mgmode_ControllerNo] < 0 ? -D_800CBB6E_main[mgmode_ControllerNo] : D_800CBB6E_main[mgmode_ControllerNo]) >= 31 || (D_800D20A1_main[mgmode_ControllerNo] < 0 ? -D_800D20A1_main[mgmode_ControllerNo] : D_800D20A1_main[mgmode_ControllerNo]) >= 31) {
            r = mgmode_CursorNeighborFind(-D_800CBB6E_main[mgmode_ControllerNo], D_800D20A1_main[mgmode_ControllerNo]);
            if (r != -1) {
                HuAudFXPlay(1);
                mgmode_CursorPlaceSet(r);
                HuPrcSleep(5);
                mgmode_TypeCountShow(r);
                sel = r;
            }
            continue;
        }
        if ((D_800D5558_main[mgmode_ControllerNo] & 0x8000) && mgmode_TypeCounts[mgmode_ModelsAttachData1[sel]] != 0) {
            HuAudFXPlay(2);
            mgmode_CursorDispSet(0);
            HuWinPortraitClose(mgmode_InfoWin, 0);
            mgmode_ViewMove((s16)(sel + 7), 15, 1, -1);
            mgmode_GameSelect(sel);
            mgmode_ViewMove(2, 15, 1, -1);
            mgmode_CursorPlacesSet(mgmode_TypeSelectData1);
            mgmode_CursorJump(sel);
            mgmode_CursorSpeedSet(5);
            mgmode_CursorDispSet(1);
            mgmode_TypeCountShow(sel);
            HuWinPortraitOpen(mgmode_InfoWin);
            continue;
        }
        if (D_800D5558_main[mgmode_ControllerNo] & 0x4000) {
            break;
        }
    }
    HuAudFXPlay(4);
    mgmode_CursorDispSet(0);
    HuWinPortraitClose(mgmode_InfoWin, 0);
    mgmode_ViewMove(1, 10, 1, -1);
}

extern s16 mgmode_GameSelectData1[][2];
extern s16 mgmode_GameSelectData3[][2];
extern u16 mgmode_GameSelectData2[];
extern u16 D_800A6D46_main[];
extern s32 D_800D1FDC_main;
void espAttrSet(u16, u16);
void mgmode_GameCursorMove(s16, s16);
s16 mgmode_PlayerMenuOpen(s16);
s32 mgmode_PictureCreate(void);
void mgmode_PictureLoad(s32);
void mgmode_PictureKill(void);
void mgmode_CursorPlaceBlock(s32);
void mgmode_GameCursorPlace(s16 mode, s16 slot);
void mgmode_PlayerMenuClose(void);

#define MGS_VALID(id) ((id) != 0xFF && (id) < 0x48)
#define MGS_ABS(x) ((x) < 0 ? -(x) : (x))

// Let the player choose a mini-game of one type.
void mgmode_GameSelect(s16 mode) {
    s16 kind;
    s16 count;
    s16 i;
    s16 sel;
    s16 win;
    s16 sprId;
    u16 spr;
    u16 esp;
    s16 r;
    s16 ok;
    Vec pos;
    Vec2f scr;

    kind = mgmode_GameSelectData1[mode][0];
    count = mgmode_TypeTotals[kind];
    for (i = 0; i < count; i++) {
        pos = mgmode_ModelsAttachData6[mode][i];
        Hu3DCam3DToScreen(0, &pos, &scr);
        mgmode_GameSelectData3[i][0] = scr.x;
        mgmode_GameSelectData3[i][1] = scr.y;
    }
    mgmode_GameSelectData3[i][0] = -1;
    mgmode_GameSelectData3[i][1] = -1;
    win = HuWinPortraitCreate(-1, 24, 16, 272, 80, 0);
    HuWinPadMaskSet(win, 1 << mgmode_ControllerNo);
    spr = mgmode_PictureCreate();
    espAttrSet(spr, 8);
    espPosSet(spr, 76, 56);
    espScaleSet(spr, 0.75f, 0.75f);
    sprId = espFileLoad(0x120013);
    esp = InitEspriteSlot(sprId, 0, 1);
    espPriSet(esp, 1);
    espDispOff(esp);
    espPosSet(esp, 76, 84);
    mgmode_CursorPlacesSet(mgmode_GameSelectData3);
    sel = D_800D2120_main[mode + 4];
    for (i = 0; i < count; i++) {
        if (!MGS_VALID(mgmode_ModelsAttachData7[kind][i])) {
            mgmode_CursorPlaceBlock(i);
        } else if (sel == -1) {
            sel = D_800D2120_main[mode + 4] = i;
        }
    }
    mgmode_CursorJump(sel);
    mgmode_CursorDispSet(1);
    mgmode_CursorSpeedSet(3);
    if (MGS_VALID(mgmode_ModelsAttachData7[kind][sel])) {
        mgmode_GameCursorPlace(mode, sel);
    }
    HuWinInsertMesSet(win, mgmode_ModelsAttachData7[kind][sel] + 0x4700, 0);
    HuWinMesSet(win, mgmode_GameSelectData2[mgmode_ModelsAttachData7[kind][sel]], -1, -1);
    HuWinPortraitOpen(win);
    if (MGS_VALID(mgmode_ModelsAttachData7[kind][sel])) {
        espDispOn(spr);
        if (D_800A6D46_main[mgmode_ModelsAttachData7[kind][sel] * 10] >> 15) {
            espDispOn(esp);
        } else {
            espDispOff(esp);
        }
        mgmode_PictureLoad(D_800A6D46_main[mgmode_ModelsAttachData7[kind][sel] * 10] & 0x7FF);
    } else {
        espDispOff(spr);
    }
    while (TRUE) {
        HuPrcVSleep();
        mgmode_DpadToStick();
        if (MGS_ABS(D_800CBB6E_main[mgmode_ControllerNo]) >= 31 || MGS_ABS(D_800D20A1_main[mgmode_ControllerNo]) >= 31) {
            r = mgmode_CursorNeighborFind(-D_800CBB6E_main[mgmode_ControllerNo], D_800D20A1_main[mgmode_ControllerNo]);
            if (r != -1) {
                HuAudFXPlay(1);
                mgmode_CursorPlaceSet(r);
                sel = r;
                D_800D2120_main[mode + 4] = sel;
                for (i = 0; i < 8; i++) {
                    Hu3DModelAttrChange(mgmode_GameSelectData4[i], 4, 4);
                }
                if (MGS_VALID(mgmode_ModelsAttachData7[kind][sel])) {
                    mgmode_GameCursorPlace(mode, sel);
                    espDispOn(spr);
                    if (D_800A6D46_main[mgmode_ModelsAttachData7[kind][sel] * 10] >> 15) {
                        espDispOn(esp);
                    } else {
                        espDispOff(esp);
                    }
                    mgmode_PictureLoad(D_800A6D46_main[mgmode_ModelsAttachData7[kind][sel] * 10] & 0x7FF);
                    HuWinInsertMesSet(win, mgmode_ModelsAttachData7[kind][sel] + 0x4700, 0);
                    HuWinMesSet(win, mgmode_GameSelectData2[mgmode_ModelsAttachData7[kind][sel]], -1, -1);
                } else {
                    espDispOff(spr);
                    HuWinMesSet(win, 0x4401, -1, -1);
                }
                HuPrcSleep(3);
            }
        } else if ((D_800D5558_main[mgmode_ControllerNo] & 0x8000) && mgmode_ModelsAttachData7[kind][sel] != 0xFF) {
            HuAudFXPlay(2);
            for (i = 0; i < 4; i++) {
                GwPlayer[i].group = i;
            }
            ok = 1;
            if (kind == 1 || kind == 2) {
                mgmode_CursorDispSet(0);
                ok = mgmode_PlayerMenuOpen(kind);
                if (ok == 0) {
                    mgmode_PlayerMenuClose();
                    mgmode_CursorDispSet(1);
                    HuPrcSleep(5);
                }
            }
            if (ok != 0) {
                HuWinMesSet(win, 0x4400, -1, -1);
                while (HuWinStatGet(win) != 0) {
                    HuPrcVSleep();
                }
                i = HuWinChoiceWait(win, 0, 0);
                if (kind == 1 || kind == 2) {
                    mgmode_PlayerMenuClose();
                }
                if (i == -1) {
                    mgmode_CursorDispSet(1);
                    HuPrcSleep(2);
                    HuWinMesSet(win, mgmode_GameSelectData2[mgmode_ModelsAttachData7[kind][sel]], -1, -1);
                    continue;
                }
                mgmode_CursorDispSet(0);
                _SetFlag(0xD);
                mgmode_GameCursorMove(mode, sel);
                if (i == 1) {
                    GwSystem.show_minigame_explanations = 1;
                } else {
                    GwSystem.show_minigame_explanations = 0;
                }
                GwSystem.minigame_index = mgmode_ModelsAttachData7[kind][sel] + 1;
                ((u8 *)&D_800D20AC_main)[4] = mode;
                omOvlHisChg(0, 0x69, 1, 0x84);
                mgmode_ExitRequestF = 1;
                mgmode_SceneStartData13 = 0x68;
                if (GwSystem.minigame_index == 0x47 || GwSystem.minigame_index == 0x1F) {
                    mgmode_SceneStartData12 = 0;
                } else {
                    HuAudSeqFadeOut(60);
                    mgmode_SceneStartData12 = 1;
                }
                mgmode_ExitType = 0x82;
                ((s16 *)&D_800D1FDC_main)[2] = 0;
                while (TRUE) {
                    HuPrcVSleep();
                }
            }
        } else if (D_800D5558_main[mgmode_ControllerNo] & 0x4000) {
            break;
        }
    }
    HuAudFXPlay(4);
    mgmode_CursorDispSet(0);
    mgmode_PictureKill();
    espKill(esp);
    HuSprKill(sprId);
    HuWinPortraitClose(win, 0);
    for (i = 0; i < 8; i++) {
        Hu3DModelAttrChange(mgmode_GameSelectData4[i], 4, 4);
    }
    HuWinKill(win);
}

// Put the cursor model on a mini-game's place.
void mgmode_GameCursorPlace(s16 mode, s16 slot) {
    s16 model;
    f32 x;
    f32 z;
    f32 len;

    if (mode == 6 && slot == 0) {
        model = mgmode_GameSelectData4[7];
    } else {
        model = mgmode_GameSelectData4[mode];
    }
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelRotSet(model, 15.0f, CRot.y, 0.0f);
    x = sindf(CRot.y) * cosdf(CRot.x);
    z = cosdf(CRot.y) * cosdf(CRot.x);
    len = HuSqrtf(x * x + z * z);
    x = x / len * 20.0f;
    z = z / len * 20.0f;
    Hu3DModelPosSet(model, x + mgmode_ModelsAttachData6[mode][slot].x, mgmode_ModelsAttachData6[mode][slot].y - 3.0f,
                    z + mgmode_ModelsAttachData6[mode][slot].z);
}

extern s16 mgmode_GameCursorMoveData1;

// Fly the cursor model from a mini-game's place toward the camera.
void mgmode_GameCursorMove(s16 mode, s16 slot) {
    s16 model;
    s16 i;
    f32 x;
    f32 z;
    f32 len;
    f32 rot;
    f32 px;
    f32 py;
    f32 pz;
    f32 endX;
    f32 endY;
    f32 endZ;
    f32 t;

    if (mode == 6 && slot == 0) {
        model = mgmode_GameCursorMoveData1;
    } else {
        model = mgmode_GameSelectData4[mode];
    }
    Hu3DModelRotSet(model, 15.0f, CRot.y, 0.0f);
    x = sindf(CRot.y) * cosdf(CRot.x);
    z = cosdf(CRot.y) * cosdf(CRot.x);
    len = HuSqrtf(x * x + z * z);
    x = x / len * 20.0f;
    z = z / len * 20.0f;
    rot = 15.0f;
    px = x + mgmode_ModelsAttachData6[mode][slot].x;
    py = mgmode_ModelsAttachData6[mode][slot].y - 3.0f;
    pz = z + mgmode_ModelsAttachData6[mode][slot].z;
    endX = Center.x + sindf(CRot.y) * cosdf(CRot.x) * CZoom;
    endX -= 50.0f;
    endY = Center.y + -sindf(CRot.x) * CZoom;
    endZ = Center.z + cosdf(CRot.y) * cosdf(CRot.x) * CZoom;
    for (i = 0; i < 30; i++) {
        HuPrcVSleep();
        if (i == 20) {
            WipeCreateOut(11, 10);
        }
        t = i / 30.0f * 0.5f;
        Hu3DModelPosSet(model, px + (endX - px) * t, py + (endY - py) * t, pz + (endZ - pz) * t);
        Hu3DModelRotSet(model, rot, CRot.y - i * 3, 0.0f);
        rot -= 3.0f;
        if (rot < 0.0f) {
            rot = 0.0f;
        }
    }
}

// Open the player settings menu.
s16 mgmode_PlayerMenuOpen(s16 arg0) {
    s8 *list;
    s16 i;
    s16 sel;
    s16 wait;
    s8 stick;
    s16 ret = 1;

    if (arg0 == 2) {
        mgmode_PlayerMenuOpenData6 = mgmode_PlayerMenuOpenData3;
    } else {
        mgmode_PlayerMenuOpenData6 = mgmode_PlayerMenuOpenData4;
    }
    if (arg0 == 2) {
        list = mgmode_PlayerMenuOpenData1;
    } else {
        list = mgmode_PlayerMenuOpenData2;
    }
    for (i = 0; i < 4; i++) {
        mgmode_PlayerMenuOpenData8[i] = i;
    }
    mgmode_PlayerMenuOpenData7 = HuWinPortraitCreate(-1, 50, 100, 220, 80, 0);
    HuWinPadMaskSet(mgmode_PlayerMenuOpenData7, 1 << mgmode_ControllerNo);
    HuWinMesSet(mgmode_PlayerMenuOpenData7, 0x5729, -2, -1);
    HuWinPortraitOpen(mgmode_PlayerMenuOpenData7);
    for (i = 0; i < 4; i++) {
        mgmode_PlayerMenuOpenData5[i].id = (GwPlayer[i].chr + 0x36) | 0x130000;
    }
    mgmode_PlayerMenuOpenData5[4].id = 0x120012;
    if (arg0 == 1) {
        mgmode_PlayerMenuOpenData5[5].id = 0x120012;
    } else {
        mgmode_PlayerMenuOpenData5[5].id = 0x120011;
    }
    sel = 0;
    mgmode_PlayerMenuOpenData9 = mgmode_SprSetCreate(mgmode_PlayerMenuOpenData5);
    mgmode_PlayerIconsPlace(160, 134);
    mgmode_PlayerFramePlace(160, 134);
    wait = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (wait != 0) {
            wait--;
        }
        mgmode_DpadToStick();
        stick = D_800CBB6E_main[mgmode_ControllerNo];
        if (((stick >= 0) ? stick : -D_800CBB6E_main[mgmode_ControllerNo]) >= 31 && wait == 0) {
            HuAudFXPlay(1);
            if (D_800CBB6E_main[mgmode_ControllerNo] >= 31) {
                sel++;
                if (list[sel * 4] == -1) {
                    sel = 0;
                }
            } else {
                sel--;
                if (sel < 0) {
                    for (i = 0; list[i * 4] != -1; i++) {
                    }
                    sel = i - 1;
                }
            }
            for (i = 0; i < 4; i++) {
                mgmode_PlayerMenuOpenData8[i] = list[sel * 4 + i];
            }
            mgmode_PlayerIconsPlace(160, 134);
            wait = 10;
            continue;
        }
        if (D_800D5558_main[mgmode_ControllerNo] & 0x8000) {
            HuAudFXPlay(2);
            if (arg0 == 2) {
                for (i = 0; i < 4; i++) {
                    GwPlayer[mgmode_PlayerMenuOpenData8[i]].group = D_800CB8B1_main[mgmode_PlayerMenuOpenData8[i]] = (i != 0);
                }
            } else {
                for (i = 0; i < 4; i++) {
                    GwPlayer[mgmode_PlayerMenuOpenData8[i]].group = D_800CB8B1_main[mgmode_PlayerMenuOpenData8[i]] = (i >= 2);
                }
            }
            break;
        }
        if (D_800D5558_main[mgmode_ControllerNo] & 0x4000) {
            HuAudFXPlay(4);
            ret = 0;
            break;
        }
    }
    return ret;
}

// Close the player settings menu.
void mgmode_PlayerMenuClose(void) {
    mgmode_SprSetKill(mgmode_PlayerMenuOpenData9);
    HuWinPortraitClose(mgmode_PlayerMenuOpenData7, 0);
    HuWinKill(mgmode_PlayerMenuOpenData7);
}

void mgmode_SprSetPos(s32, s16, s32, s32);
void mgmode_SprSetDispOn(s32, s16);
void mgmode_SprSetDispOff(s32, s16);

// Place the icons of the four players.
void mgmode_PlayerIconsPlace(s16 x, s16 y) {
    s16 i;

    for (i = 0; i < 4; i++) {
        mgmode_SprSetPos(mgmode_PlayerMenuOpenData9, mgmode_PlayerMenuOpenData8[i], (s16)(x + ((s16 *)mgmode_PlayerMenuOpenData6)[i] - 84), y);
        mgmode_SprSetPos(mgmode_PlayerMenuOpenData9, mgmode_PlayerMenuOpenData8[i] + 10, (s16)(x + ((s16 *)mgmode_PlayerMenuOpenData6)[i] - 84), (s16)(y + 30));
        mgmode_SprSetPos(mgmode_PlayerMenuOpenData9, i + 4, (s16)(x + ((s16 *)mgmode_PlayerMenuOpenData6)[i] - 84), y);
        if (GwPlayer[mgmode_PlayerMenuOpenData8[i]].stat & 1) {
            mgmode_SprSetDispOn(mgmode_PlayerMenuOpenData9, i + 14);
            mgmode_SprSetPos(mgmode_PlayerMenuOpenData9, i + 14, (s16)(x + ((s16 *)mgmode_PlayerMenuOpenData6)[i] - 84), (s16)(y + 14));
        } else {
            mgmode_SprSetDispOff(mgmode_PlayerMenuOpenData9, i + 14);
        }
    }
}

// Place the frame around the player icons.
void mgmode_PlayerFramePlace(s32 x, s16 y) {
    s32 dx;
    u16 *p;

    p = (u16 *)mgmode_PlayerMenuOpenData6;
    dx = x - 84;
    mgmode_SprSetPos(mgmode_PlayerMenuOpenData9, 18, (s16)(p[4] + dx), y);
    mgmode_SprSetPos(mgmode_PlayerMenuOpenData9, 8, (s16)(((u16 *)mgmode_PlayerMenuOpenData6)[0] + x - 112), y);
    mgmode_SprSetPos(mgmode_PlayerMenuOpenData9, 9, (s16)(((u16 *)mgmode_PlayerMenuOpenData6)[3] + x - 56), y);
}

// Count and list the unlocked mini-games of each type.
void mgmode_GameListsMake(s32 arg0) {
    s16 i;
    s16 type;
    s16 n;

    mgmode_GameListsMakeData8 = 0;
    mgmode_GameListsMakeData9 = 0;
    for (i = 0; i < 8; i++) {
        mgmode_TypeTotals[i] = mgmode_TypeCounts[i] = mgmode_GameListsMakeData2[i] = mgmode_GameListsMakeData4[i] = 0;
    }
    for (i = 0; i < 0x47; i++) {
        type = D_800A6D44_main[i].minigameType;
        if (minigameInfoTbl[i].unk_00 == 0x70 || minigameInfoTbl[i].unk_00 == -1) {
            continue;
        }
        if (arg0 != 0 && (i == 0x1B || i == 8 || i == 0x10)) {
            continue;
        }
        if (GWMgUnlockCheck(i) != 0) {
            mgmode_TypeCounts[type]++;
            mgmode_GameListsMakeData9++;
            if (minigameInfoTbl[i].flags >> 15) {
                mgmode_GameListsMakeData1[type][mgmode_GameListsMakeData2[type]] = i;
                mgmode_GameListsMakeData2[type]++;
            } else {
                mgmode_GameListsMakeData3[type][mgmode_GameListsMakeData4[type]] = i;
                mgmode_GameListsMakeData4[type]++;
            }
            mgmode_ModelsAttachData7[type][mgmode_TypeTotals[type]] = i;
        } else {
            if (minigameInfoTbl[i].flags >> 15) {
                mgmode_GameListsMakeData1[type][mgmode_GameListsMakeData2[type]] = 0xFF;
                mgmode_GameListsMakeData2[type]++;
            } else {
                mgmode_GameListsMakeData3[type][mgmode_GameListsMakeData4[type]] = 0xFF;
                mgmode_GameListsMakeData4[type]++;
            }
            mgmode_ModelsAttachData7[type][mgmode_TypeTotals[type]] = 0xFF;
        }
        mgmode_TypeTotals[type]++;
        mgmode_GameListsMakeData8++;
    }
    for (type = 0; type < 7; type++) {
        n = 0;
        for (i = 0; i < mgmode_GameListsMakeData2[type]; i++) {
            mgmode_ModelsAttachData7[type][n++] = mgmode_GameListsMakeData1[type][i];
        }
        for (i = 0; i < mgmode_GameListsMakeData4[type]; i++) {
            mgmode_ModelsAttachData7[type][n++] = mgmode_GameListsMakeData3[type][i];
        }
    }
    mgmode_GameListsMakeData10 = 3;
    mgmode_TypeCounts[7] = 0;
    if (_CheckFlag(0x1E)) {
        mgmode_GameListsMakeData5 = 0x41;
        mgmode_TypeCounts[7]++;
        mgmode_GameListsMakeData9++;
    } else {
        mgmode_GameListsMakeData5 = 0xFF;
    }
    if (mgmode_TypeCounts[0] >= 20 && mgmode_TypeCounts[1] >= 10 && mgmode_TypeCounts[2] >= 10 &&
        mgmode_TypeCounts[3] >= 8 && mgmode_TypeCounts[4] >= 10 && mgmode_TypeCounts[5] >= 6) {
        mgmode_GameListsMakeData6 = 0x46;
        mgmode_TypeCounts[7]++;
        mgmode_GameListsMakeData9++;
    } else {
        mgmode_GameListsMakeData6 = 0xFF;
    }
    if (_CheckFlag(0x1F)) {
        mgmode_GameListsMakeData7 = 0x47;
        mgmode_TypeCounts[7]++;
        mgmode_GameListsMakeData9++;
    } else {
        mgmode_GameListsMakeData7 = 0xFF;
    }
}

// Draw callback: clear the depth buffer.
void mgmode_DepthClear(Gfx **gfx) {
    if (mgmode_SceneSetupData5 != 0) {
        gDPSetDepthImage((*gfx)++, 0x3D0800);
        gDPSetColorImage((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 0x3D0800);
        gSPDisplayList((*gfx)++, mgmode_DepthClearData1);
    }
}

#define MG_ROT_X(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (x) + (1.0f - (x) * (x)) * cosdf(a)) + (vy) * ((x) * (y) * (1.0f - cosdf(a)) - (z) * sindf(a)) + (vz) * ((x) * (z) * (1.0f - cosdf(a)) + (y) * sindf(a)))
#define MG_ROT_Y(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (y) * (1.0f - cosdf(a)) + (z) * sindf(a)) + (vy) * ((y) * (y) + (1.0f - (y) * (y)) * cosdf(a)) + (vz) * ((y) * (z) * (1.0f - cosdf(a)) - (x) * sindf(a)))
#define MG_ROT_Z(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (z) * (1.0f - cosdf(a)) - (y) * sindf(a)) + (vy) * ((y) * (z) * (1.0f - cosdf(a)) + (x) * sindf(a)) + (vz) * ((z) * (z) + (1.0f - (z) * (z)) * cosdf(a)))


// Keep the camera matching the view values.
void mgmode_CameraProc(void) {
    Vec pos;
    Vec at;
    Vec up;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 ux;
    f32 uy;
    f32 uz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;

    while (TRUE) {
        rx = CRot.x;
        ry = CRot.y;
        rz = CRot.z;
        pos.x = sindf(ry) * cosdf(rx) * CZoom + Center.x;
        pos.y = -sindf(rx) * CZoom + Center.y;
        pos.z = cosdf(ry) * cosdf(rx) * CZoom + Center.z;
        at.x = Center.x;
        at.y = Center.y;
        at.z = Center.z;
        ux = sindf(ry) * sindf(rx);
        uy = cosdf(rx);
        uz = cosdf(ry) * sindf(rx);
        dx = at.x - pos.x;
        dy = at.y - pos.y;
        dz = at.z - pos.z;
        len = HuSqrtf(dx * dx + dy * dy + dz * dz);
        dx /= len;
        dy /= len;
        dz /= len;
        up.x = MG_ROT_X(dx, dy, dz, rz, ux, uy, uz);
        up.y = MG_ROT_Y(dx, dy, dz, rz, ux, uy, uz);
        up.z = MG_ROT_Z(dx, dy, dz, rz, ux, uy, uz);
        Hu3DCamSetPerspective(0, mgmode_SceneSetupData1, mgmode_SceneSetupData4, mgmode_SceneSetupData6);
        Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
        Hu3DCamUpdateMtx(0);
        Hu3DCamSetPerspective(1, mgmode_SceneSetupData1, mgmode_SceneSetupData4, mgmode_SceneSetupData6);
        Hu3DCamSetPositionOrientation(1, &pos, &at, &up);
        Hu3DCamUpdateMtx(1);
        HuPrcVSleep();
    }
}

// Debug: move the camera with the controller and print it.
void mgmode_DebugCamera(void) {
    char buf[0x100];
    HmfModel *hmf;
    f32 spd;
    f32 rx;
    f32 ry;
    f32 dx;
    f32 dz;
    f32 len;
    f32 s;

    hmf = &HmfModelData[mgmode_DebugCameraData1];
    if (D_800D5558_main[1] & 0x10) {
        mgmode_DebugOn ^= 1;
        if (mgmode_DebugOn != 0) {
            osSyncPrintf("\t{\n\t{%4.1f,%4.1f,%4.1f},\n", CRot.x, CRot.y, CRot.z);
            osSyncPrintf("\t{%4.1f,%4.1f,%4.1f},\n", Center.x, Center.y, Center.z);
            osSyncPrintf("\t%4.1f,%4.1f\n\t},\n", CZoom, mgmode_SceneSetupData1);
            osSyncPrintf("HMF>%4.1f,%4.1f,%4.1f\n", hmf->rot.x, hmf->rot.y, hmf->rot.z);
        }
    }
    if (D_800CDA7C_main[1] & 0x1000) {
        mgmode_ViewSet(mgmode_ViewNo);
    }
    if (D_800CDA7C_main[1] & 8) {
        CZoom = (D_800CDA7C_main[1] & 0x2000) ? CZoom + 30.0f : CZoom + 10.0f;
    }
    if ((D_800CDA7C_main[1] & 4) && CZoom - 10.0f != 0.0f) {
        CZoom = (D_800CDA7C_main[1] & 0x2000) ? CZoom - 30.0f : CZoom - 10.0f;
    }
    if (D_800CDA7C_main[1] & 2) {
        mgmode_SceneSetupData1 += 1.0f;
    }
    if (D_800CDA7C_main[1] & 1) {
        mgmode_SceneSetupData1 -= 1.0f;
    }
    Hu3DCamSetPerspective(0, mgmode_SceneSetupData1, mgmode_SceneSetupData4, mgmode_SceneSetupData6);
    rx = mgmode_PrevRot.x;
    ry = mgmode_PrevRot.y;
    spd = (D_800CDA7C_main[1] & 0x2000) ? 5.0f : 2.0f;
    ry += (-D_800CBB6E_main[1] / 30) * spd;
    if (ry >= 360.0f) {
        ry -= 360.0f;
    } else if (ry < 0.0f) {
        ry += 360.0f;
    }
    mgmode_PrevRot.y = ry;
    rx += (s8)(D_800D20A1_main[1] / 30) * spd;
    if (rx >= 360.0f) {
        rx -= 360.0f;
    } else if (rx < 0.0f) {
        rx += 360.0f;
    }
    mgmode_PrevRot.x = rx;
    CRot.x = (s16)mgmode_PrevRot.x;
    CRot.y = (s16)mgmode_PrevRot.y;
    spd = (D_800CDA7C_main[1] & 0x2000) ? 10.0f : 2.0f;
    if (D_800CDA7C_main[1] & 0x800) {
        Center.x += sindf(ry) * sindf(rx) * -spd;
        Center.y += cosdf(rx) * -spd;
        Center.z += cosdf(ry) * sindf(rx) * -spd;
    } else if (D_800CDA7C_main[1] & 0x400) {
        Center.x += sindf(ry) * sindf(rx) * spd;
        Center.y += cosdf(rx) * spd;
        Center.z += cosdf(ry) * sindf(rx) * spd;
    } else if (D_800CDA7C_main[1] & 0x200) {
        rx = gCameraList->pos.z - Center.z;
        s = -(gCameraList->pos.x - Center.x);
        len = 1.0f / HuSqrtf(rx * rx + s * s);
        Center.x += rx * len * spd;
        Center.y += 0.0f;
        Center.z += s * len * spd;
    } else if (D_800CDA7C_main[1] & 0x100) {
        rx = -(gCameraList->pos.z - Center.z);
        s = gCameraList->pos.x - Center.x;
        len = 1.0f / HuSqrtf(rx * rx + s * s);
        Center.x += rx * len * spd;
        Center.y += 0.0f;
        Center.z += s * len * spd;
    }
    if (mgmode_DebugOn != 0) {
        sprintf(buf, "CROT %4.1f,%4.1f,%4.1f", CRot.x, CRot.y, CRot.z);
        print8(0x20, 0xB4, buf);
        sprintf(buf, "INT %4.1f,%4.1f,%4.1f", Center.x, Center.y, Center.z);
        print8(0x20, 0xBE, buf);
        sprintf(buf, "CZOOM %4.1f  FOVY %4.1f", CZoom, mgmode_SceneSetupData1);
        print8(0x20, 0xC8, buf);
    }
}

// Start the fade when the screen should be left.
void mgmode_ExitWatch(omObjData *obj) {
    if (mgmode_ExitRequestF != 0 || D_800D530C_main != 0) {
        if (!(mgmode_ExitType & 0x80)) {
            WipeCreateOut(11, 8);
            HuAudSeqFadeOut(60);
        }
        obj->func = mgmode_ExitUpdate;
    }
}

// Leave the overlay once the fade is done.
void mgmode_ExitUpdate(omObjData *obj) {
    if (WipeStatGet() != 0) {
        return;
    }
    HuWinAllKill();
    if (mgmode_SceneStartData1 != 0) {
        mgmode_FlagsRestore();
    }
    mgmode_PictureKill();
    mgmode_ExitType &= 0xF;
    _ClearFlag(0x1C);
    if (mgmode_ExitType == 0) {
        omOvlReturnEx(1);
    } else if (mgmode_ExitType == 2) {
        if (mgmode_SceneStartData13 == 0x68) {
            _SetFlag(0x1C);
        }
        if (mgmode_SceneStartData13 == 0x70) {
            _SetFlag(0x1C);
            omOvlCallEx(mgmode_SceneStartData13, mgmode_SceneStartData12, 0x82);
        } else {
            omOvlCallEx(mgmode_SceneStartData13, mgmode_SceneStartData12, 0x84);
        }
    } else {
        omOvlGotoEx(mgmode_SceneStartData13, mgmode_SceneStartData12, 0x82);
    }
}
