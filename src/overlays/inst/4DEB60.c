#include "common.h"
#include "inst.h"

void inst_UpdateScene(omObjData *);  /* extern */
void inst_StartMinigame(void);         /* extern */
void inst_CheckExitRequest(omObjData *);  /* extern */
void inst_CreateBackground(void);         /* extern */
void inst_CameraApply(omObjData *);  /* extern */
void inst_CameraReset(void);         /* extern */
void inst_CalcCameraPitch(Vec *, Vec *); /* extern */
void inst_ChooseItems(void);         /* extern */
void inst_ShuffleTeams(void);         /* extern */
void inst_ChoosePreviewFile(void);         /* extern */
void inst_SceneProc(void);         /* extern */
void inst_GuideProc(void);         /* extern */
void inst_ItemHostProc(void);         /* extern */
void inst_GoombaProc(void);         /* extern */
void inst_IconsProc(void);         /* extern */
void inst_WindowProc(void);         /* extern */

extern s8 inst_playerOrder[7];
extern s8 inst_fromPractice;
extern s8 inst_skipIntro;
extern s8 inst_minigameType;
extern s8 inst_minigameNo;
extern s8 inst_hostType;
extern Vec inst_eyeView2;
extern Vec inst_atView2;
void inst_ScenePop(omObjData *obj);
extern void (*inst_sceneFunc)(void);
extern void *inst_previewImage;
extern void *inst_previewAlpha;
extern void *inst_previewHeader;
extern f32 inst_cameraPitch;
extern s8 inst_exitStarted;

extern omObjData *inst_scene;

void inst_SceneTurn(omObjData *obj);

extern f32 D_800CE17C_main[];
extern f32 D_800D5210_main;
extern f32 D_800CB890_main;
extern Vec inst_eye;
extern Vec inst_at;
extern Vec inst_up;

extern s32 inst_guideWait;
void inst_GuideJumpIn(omObjData *);
extern void (*inst_guideFunc)(omObjData *);

extern const s32 inst_backgroundFiles[];
void espAttrSet(u16, u16);

extern s32 inst_itemHostWait;
extern void (*inst_itemHostFunc)(void);
void inst_ItemHostJumpIn(omObjData *obj);
void inst_SetTitleStart(void);

extern Vec inst_eyeView1;
extern Vec inst_atView1;

void inst_ItemHostDelay(omObjData *);

s8 inst_TurnStartCheck(void);
void inst_SceneStartTurn(omObjData *);

// Entry point of the minigame explanation screen: order the players, then either start the game at once or build the screen.
void inst_Main(void) {
    void (*procFunc)(void) = NULL;
    s16 count = 0;
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < MB_MAX_PLAYERS; j++) {
            if (i != GwPlayer[j].group) {
                continue;
            }
            inst_playerOrder[count] = j;
            count++;

            if (count >= 4) {
                break;
            }
        }
        if (count >= 4) {
            break;
        }
    }
    inst_minigameNo = GwSystem.minigame_index - 1;
    inst_minigameType = D_800A6D44_main[inst_minigameNo].minigameType;

    if (_CheckFlag(0xF) != 0) {
        inst_fromPractice = 1;
        inst_skipIntro = 1;
    } else {
        inst_fromPractice = 0;
        if ((GWMgUnlockCheck(inst_minigameNo)) != 0) {
            inst_skipIntro = 1;
        }
    }

    GWMgUnlockSet(-1);
    _ClearFlag(0xF);
    inst_ShuffleTeams();
    inst_ChooseItems();
    inst_ChoosePreviewFile();

    if ((GwSystem.show_minigame_explanations == 1) || (inst_minigameType == 6)) {
        inst_StartMinigame();
        return;
    }

    Hu3DAnimInit(1);
    omInitObjMan(0x1E, 0x1E);
    HuWinInit();
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 15.0f, 500.0f, 8000.0f);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, inst_CameraApply), 0xA0U);
    HmfSprInit(0x28);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    omAddPrcObj(inst_SceneProc, 0x1001, 0x1000, 0);
    omAddPrcObj(inst_WindowProc, 0x1001, 0x1000, 0);
    omAddPrcObj(inst_IconsProc, 0x1001, 0x1000, 0);

    switch (inst_minigameType) {
        case 5:
            procFunc = inst_ItemHostProc;
            inst_hostType = 1;
            break;
        case 4:
            if (omovlhisidx <= 0) {
                break;
            }
            if (GwSystem.playMode & 2) {
                procFunc = inst_GuideProc;
                inst_hostType = 0;
                break;
            }
        case 3:
            procFunc = inst_GoombaProc;
            inst_hostType = 2;
            break;
        case 0:
        case 1:
        case 2:
        case 6:
        case 7:
        case 8:
        default:
            procFunc = inst_GuideProc;
            inst_hostType = 0;
            break;
    }

    omAddPrcObj(procFunc, 0x1001, 0x800, 0);
    omAddObj(0, 0, 0, -1, inst_UpdateScene);
    omAddObj(0, 0, 0, -1, inst_CheckExitRequest);
    inst_CreateBackground();
    inst_CalcCameraPitch(&inst_eyeView2, &inst_atView2);
    inst_CameraReset();
    WipeCreateIn(0xFF, 0x10);
}

extern s32 inst_sceneState;
extern s32 inst_sceneTimer;
extern s16 inst_sceneTimerLow; // low half of inst_sceneTimer
extern s8 inst_unused404;
extern s8 inst_unused405;
extern s8 inst_practiceConfirmed;
extern s8 inst_starting;
extern s32 inst_windowOpen;
extern Vec inst_eyeViews[];
extern Vec inst_atViews[];
void inst_Cleanup(void);
s32 inst_CameraMove(Vec *eyeFrom, Vec *eyeTo, Vec *atFrom, Vec *atTo, s32 frames);
s32 inst_SceneAnimDoneCheck(void);
void inst_SceneAnimRestart(void);
void inst_SceneStartPop(void);
void inst_SetTurnStart(void);
s8 inst_TurnDoneCheck(void);
u16 inst_StartPressedCheck(u16 mask, s16 timer);
void inst_PracticeLabelHide(void);

// Run the intro, wait for Start (or the practice talk), then zoom in and start the minigame.
void inst_UpdateScene(omObjData *obj) {
    s32 i;

    switch (inst_sceneState) {
        case 0:
            HuAudSeqPlay(0x10);
            inst_CameraReset();
            inst_sceneTimer = 0;
            inst_unused405 = 0;
            if (inst_skipIntro != 0) {
                inst_eye.x = inst_eyeView2.x;
                inst_eye.y = inst_eyeView2.y;
                inst_eye.z = inst_eyeView2.z;
                inst_at.x = inst_atView2.x;
                inst_at.y = inst_atView2.y;
                inst_at.z = inst_atView2.z;
                inst_up.x = 0.0f;
                inst_up.y = 1.0f;
                inst_up.z = -1e-6f;
                inst_sceneState = 6;
                break;
            }
            inst_sceneState++;
            break;
        case 1:
            inst_sceneTimer++;
            if (inst_sceneTimer >= 21) {
                inst_SceneAnimRestart();
                inst_sceneState += 2;
            }
            break;
        case 2:
            if (inst_CameraMove(&inst_eyeViews[0], &inst_eyeViews[1], &inst_atViews[0], &inst_atViews[1], 5)) {
                inst_SceneAnimRestart();
                inst_sceneState++;
            }
            break;
        case 3:
            if (inst_SceneAnimDoneCheck()) {
                inst_SetTurnStart();
                inst_sceneState++;
            }
            break;
        case 4:
            if (inst_TurnDoneCheck()) {
                inst_sceneState++;
            }
            break;
        case 5:
            if (inst_CameraMove(&inst_eyeViews[1], &inst_eyeViews[2], &inst_atViews[1], &inst_atViews[2], 7)) {
                inst_SceneStartPop();
                inst_sceneState++;
            }
            break;
        case 6:
            inst_sceneTimer = 60;
            inst_sceneState++;
            break;
        case 7:
            if (inst_windowOpen == 1) {
                inst_sceneTimer--;
                if (inst_StartPressedCheck(0x1000, inst_sceneTimerLow) != 0 || inst_practiceConfirmed == 1) {
                    inst_sceneTimer = 0;
                    switch (inst_minigameType) {
                        case 5:
                        case 6:
                        case 7:
                        case 8:
                            if (!(GwPlayer[inst_playerOrder[0]].stat & 1)) {
                                omVibrate(inst_playerOrder[0], 10, 0, 10);
                            }
                            break;
                        case 4:
                            for (i = 0; i < 2; i++) {
                                if (!(GwPlayer[inst_playerOrder[i]].stat & 1)) {
                                    omVibrate(inst_playerOrder[i], 10, 0, 10);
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
                                    omVibrate(inst_playerOrder[i], 10, 0, 10);
                                }
                            }
                            break;
                    }
                    inst_PracticeLabelHide();
                    inst_starting = 1;
                    inst_sceneState++;
                }
            }
            break;
        case 8:
            inst_sceneTimer++;
            if (inst_sceneTimer >= 15) {
                inst_unused404 = 1;
                inst_sceneState++;
            }
            break;
        case 9:
            WipeColorSet(0xFF, 0xFF, 0xFF);
            WipeCreateOut(0xB, 0x14);
            HuAudSeqFadeOut(0x1E);
            HuAudFXPlay(0x154);
            inst_sceneState++;
            break;
        case 10:
            if (inst_CameraMove(&inst_eyeViews[2], &inst_eyeViews[3], &inst_atViews[2], &inst_atViews[3], 25)) {
                if (WipeStatGet() == 0) {
                    inst_Cleanup();
                    inst_StartMinigame();
                }
            }
            break;
    }
}

typedef struct MinigameOvlEntry {
    /* 0x00 */ s32 overlay;
    /* 0x04 */ char unk04[0x10];
} MinigameOvlEntry; // sizeof 0x14

extern MinigameOvlEntry minigameInfoTbl[];
extern s8 inst_practiceChosen;

// Call the minigame and set which screen follows it.
void inst_StartMinigame(void) {
    s32 unused[6];

    omOvlCallEx(minigameInfoTbl[inst_minigameNo].overlay, 0, 0x14);
    if (inst_practiceChosen == 1) {
        _SetFlag(0xF);
    } else if (_CheckFlag(0xD) != 0) {
        goto back;
    } else {
        switch (inst_minigameType) {
            case 6:
                omOvlHisChg(1, 0x72, 0, 0x14);
                break;
            case 4:
                if (!(GwSystem.playMode & 2)) {
                    goto back;
                }
                omOvlHisChg(1, 0x73, 0, 0x4010);
                break;
            case 3:
                omOvlHisChg(1, 0x74, 0, 0x12);
                break;
            case 5:
            case 7:
            case 8:
            back:
                if (omovlhisidx > 0) {
                    omovlhisidx--;
                }
                break;
            default:
                omOvlHisChg(1, 0x71, 0, 0x12);
                break;
        }
    }
}

// When D_800D530C_main is set, wipe out and leave.
void inst_CheckExitRequest(omObjData *obj) {
    if (D_800D530C_main == 1) {
        if (inst_exitStarted == 0) {
            WipeCreateOut(0, 0x14);
            inst_exitStarted = 1;
            return;
        }
        if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(0x1E);
            inst_Cleanup();
            omOvlReturnEx(1);
        }
    }
}

// Show the background sprite for this minigame type.
void inst_CreateBackground(void) {
    u16 sprite = InitEspriteSlot((s16)espFileLoad(inst_backgroundFiles[inst_minigameType]), 0, 0);

    espPosSet(sprite, 0xA0, 0x78);
    espAttrSet(sprite, 0x4000);
}

// Close down shared things before leaving.
void inst_Cleanup(void) {
    GMesGlyphKill();
    HuWinAllKill();
}

const s32 inst_backgroundFiles[] = { 0x170000, 0x170001, 0x170002, 0x170003, 0x170004, 0x170005, 0x170005, 0x170006, 0x140067, 0 };

extern u32 inst_cameraFrame;

// Ease the camera from one view to another. Returns 1 on arriving.
s32 inst_CameraMove(Vec *eyeFrom, Vec *eyeTo, Vec *atFrom, Vec *atTo, s32 frames) {
    s32 done;

    inst_eye.x = (eyeTo->x - eyeFrom->x) * sindf(inst_cameraFrame * (90.0f / frames)) + eyeFrom->x;
    inst_eye.y = (eyeTo->y - eyeFrom->y) * sindf(inst_cameraFrame * (90.0f / frames)) + eyeFrom->y;
    inst_eye.z = (eyeTo->z - eyeFrom->z) * sindf(inst_cameraFrame * (90.0f / frames)) + eyeFrom->z;
    inst_at.x = (atTo->x - atFrom->x) * sindf(inst_cameraFrame * (90.0f / frames)) + atFrom->x;
    inst_at.y = (atTo->y - atFrom->y) * sindf(inst_cameraFrame * (90.0f / frames)) + atFrom->y;
    inst_at.z = (atTo->z - atFrom->z) * sindf(inst_cameraFrame * (90.0f / frames)) + atFrom->z;
    inst_up.x = 0.0f;
    inst_up.y = 1.0f;
    inst_up.z = -1e-6f;
    done = FALSE;
    if (++inst_cameraFrame > frames) {
        inst_cameraFrame = 0;
        done = TRUE;
    }
    return done;
}

// Every frame: give the camera position to the view.
void inst_CameraApply(omObjData *obj) {
    D_800CE17C_main[0] = inst_eye.x;
    D_800CE17C_main[1] = inst_eye.z;
    D_800CE17C_main[-1] = 0.0f;
    D_800CE17C_main[2] = gCameraList->fov[0];
    D_800CE17C_main[3] = D_800D5210_main;
    D_800CE17C_main[4] = D_800CB890_main;
    Hu3DCamSetPositionOrientation(0, &inst_eye, &inst_at, &inst_up);
    Hu3DCamUpdateMtx(0);
}

// Put the camera at its second view.
void inst_CameraReset(void) {
    inst_eye.x = inst_eyeView1.x;
    inst_eye.y = inst_eyeView1.y;
    inst_eye.z = inst_eyeView1.z;
    inst_at.x = inst_atView1.x;
    inst_at.y = inst_atView1.y;
    inst_at.z = inst_atView1.z;
    inst_up.x = 0.0f;
    inst_up.y = 1.0f;
    inst_up.z = -1e-6f;
}

// Angle the screen has to tilt to face the camera.
void inst_CalcCameraPitch(Vec *eye, Vec *at) {
    inst_cameraPitch = 90.0f - atan2df(eye->y - at->y, eye->z - at->z);
}

extern s8 inst_itemChoices[];
extern u8 inst_itemListA[];
extern u8 inst_itemListB[];
extern const u8 inst_itemWeightsA[][5];
extern const s8 inst_itemWeightColumnA[][3];
extern const u8 inst_itemWeightsB[][5];
extern const s8 inst_itemWeightColumnB[][3];
extern const s8 inst_itemOdds[2][5];
extern const s8 inst_charFavoriteItem[];
extern u16 D_800A11D0_main[];
extern s16 D_800A11DC_main[];
s32 BoardGetTurnTier(s32);
s32 BoardPlayerRankCalc(s32);

// Item minigames: pick the five items on offer and their odds.
void inst_ChooseItems(void) {
    u8 weights[8];
    s8 used[8];
    u8 *items;
    s8 i;
    s8 j;
    s8 tier, tier2;
    s8 rank, rank2;
    s8 total;
    s8 sum;
    s8 found;
    u8 r;
    u16 ofs;
    s8 w;
    s8 item;

    if (inst_minigameType != 5) {
        return;
    }
    if (_CheckFlag(0x1C)) {
        ofs = (u8)(rand8() & 3);
        if (rand8() & 1) {
            for (i = 0; i < 5; i++) {
                inst_itemChoices[i] = inst_itemListA[i + ofs];
            }
        } else {
            for (i = 0; i < 5; i++) {
                inst_itemChoices[i] = inst_itemListB[i + ofs];
            }
        }
        for (i = 0; i < 5; i++) {
            D_800A11D0_main[i] = inst_itemChoices[i];
        }
        return;
    }
    if (inst_fromPractice == 0) {
        for (i = 0; i < 8; i++) {
            used[i] = 0;
        }
        tier2 = tier = BoardGetTurnTier(-1);
        rank2 = rank = BoardPlayerRankCalc(inst_playerOrder[0]);
        if ((u8)(rand8() % 3) == 0) {
            items = inst_itemListA;
            w = inst_itemWeightColumnA[rank][tier];
            for (i = 0; i < 8; i++) {
                weights[i] = inst_itemWeightsA[i][w];
            }
        } else {
            items = inst_itemListB;
            w = inst_itemWeightColumnB[rank2][tier2];
            for (i = 0; i < 8; i++) {
                weights[i] = inst_itemWeightsB[i][w];
            }
        }
        total = 100;
        for (j = 0; j < 5; j++) {
            r = rand8() % (total + 1);
            sum = 0;
            for (i = 0; i < 8; i++) {
                if (used[i] == 0) {
                    sum += weights[i];
                    if (sum >= r) {
                        used[i] = 1;
                        total -= weights[i];
                        inst_itemChoices[j] = items[i];
                        break;
                    }
                }
            }
        }
        for (i = 0; i < 5; i++) {
            D_800A11D0_main[i] = inst_itemChoices[i];
        }
        item = inst_charFavoriteItem[GwPlayer[inst_playerOrder[0]].chr];
        found = -1;
        for (i = 0; i < 5; i++) {
            if (item == D_800A11D0_main[i]) {
                found = i;
                break;
            }
        }
        if (found >= 0) {
            for (i = 0, j = 0; i < 5; i++) {
                if (i == found) {
                    D_800A11DC_main[i] = inst_itemOdds[1][4];
                } else {
                    D_800A11DC_main[i] = inst_itemOdds[1][j];
                    j++;
                }
            }
        } else {
            for (i = 0; i < 5; i++) {
                D_800A11DC_main[i] = inst_itemOdds[0][i];
            }
        }
    } else {
        for (i = 0; i < 5; i++) {
            inst_itemChoices[i] = D_800A11D0_main[i];
        }
    }
}

const u8 inst_itemWeightsA[][5] = {
    { 40, 40, 30, 20, 20 },
    { 20, 20, 10, 10, 10 },
    { 10, 10, 10, 5, 5 },
    { 10, 10, 12, 15, 5 },
    { 2, 2, 5, 10, 10 },
    { 10, 10, 20, 20, 20 },
    { 3, 5, 10, 10, 10 },
    { 5, 3, 3, 10, 20 },
};

const s8 inst_itemWeightColumnA[][3] = { { 0, 1, 2 }, { 0, 0, 3 }, { 0, 0, 4 }, { 0, 0, 4 } };

const u8 inst_itemWeightsB[][5] = {
    { 30, 30, 30, 20, 20 },
    { 20, 20, 10, 10, 10 },
    { 10, 10, 15, 10, 15 },
    { 10, 10, 5, 15, 15 },
    { 10, 10, 10, 5, 5 },
    { 7, 10, 15, 20, 20 },
    { 5, 5, 12, 10, 5 },
    { 8, 5, 3, 10, 20 },
};

const s8 inst_itemWeightColumnB[][3] = { { 0, 1, 2 }, { 0, 0, 3 }, { 0, 0, 4 }, { 0, 0, 4 } };

const s8 inst_itemOdds[2][5] = { { 20, 10, 20, 30, 20 }, { 20, 10, 10, 20, 40 } };

const s8 inst_charFavoriteItem[] = { 10, 1, 6, 5, 8, 3, 4, 2, 0, 0, 0, 0 };

// For some minigames, shuffle who takes which place.
void inst_ShuffleTeams(void) {
    s32 i;
    s32 count;
    s32 a;
    s32 b;
    s32 tmp;

    if (inst_fromPractice == 1) {
        return;
    }
    switch (inst_minigameNo) {
        case 18:
            if (rand8() & 1) {
                tmp = inst_playerOrder[0];
                inst_playerOrder[0] = inst_playerOrder[1];
                inst_playerOrder[1] = tmp;
            }
            if (rand8() & 1) {
                tmp = inst_playerOrder[2];
                inst_playerOrder[2] = inst_playerOrder[3];
                inst_playerOrder[3] = tmp;
            }
            for (i = 0; i < 4; i++) {
                GwPlayer[inst_playerOrder[i]].group = i;
            }
            break;
        case 14:
            if (rand8() & 1) {
                tmp = inst_playerOrder[0];
                inst_playerOrder[0] = inst_playerOrder[1];
                inst_playerOrder[1] = tmp;
            }
            if (rand8() & 1) {
                tmp = inst_playerOrder[2];
                inst_playerOrder[2] = inst_playerOrder[3];
                inst_playerOrder[3] = tmp;
            }
            for (i = 0; i < 4; i++) {
                GwPlayer[inst_playerOrder[i]].group = i;
            }
            break;
        case 13:
            for (i = 0, count = 0; i < 2; i++) {
                if (!(GwPlayer[inst_playerOrder[i]].stat & 1)) {
                    count++;
                }
            }
            if (count == 1) {
                if (GwPlayer[inst_playerOrder[0]].stat & 1) {
                    tmp = inst_playerOrder[0];
                    inst_playerOrder[0] = inst_playerOrder[1];
                    inst_playerOrder[1] = tmp;
                }
            } else if (rand8() & 1) {
                tmp = inst_playerOrder[0];
                inst_playerOrder[0] = inst_playerOrder[1];
                inst_playerOrder[1] = tmp;
            }
            for (i = 0, count = 0; i < 2; i++) {
                if (!(GwPlayer[inst_playerOrder[i + 2]].stat & 1)) {
                    count++;
                }
            }
            if (count == 1) {
                if (GwPlayer[inst_playerOrder[2]].stat & 1) {
                    tmp = inst_playerOrder[2];
                    inst_playerOrder[2] = inst_playerOrder[3];
                    inst_playerOrder[3] = tmp;
                }
            } else if (rand8() & 1) {
                tmp = inst_playerOrder[2];
                inst_playerOrder[2] = inst_playerOrder[3];
                inst_playerOrder[3] = tmp;
            }
            for (i = 0; i < 4; i++) {
                GwPlayer[inst_playerOrder[i]].group = i;
            }
            break;
        case 6:
        case 7:
            for (i = 0; i < 5; i++) {
                a = rand8() % 3;
                b = rand8() % 3;
                if (b == a) {
                    b++;
                    b %= 3;
                }
                tmp = inst_playerOrder[a + 1];
                inst_playerOrder[a + 1] = inst_playerOrder[b + 1];
                inst_playerOrder[b + 1] = tmp;
            }
            for (i = 0; i < 4; i++) {
                GwPlayer[inst_playerOrder[i]].group = i;
            }
            break;
    }
}

typedef struct InstMinigameInfo {
    /* 0x00 */ u8 type;
    /* 0x01 */ char unk01;
    /* 0x02 */ u16 flags;
    /* 0x04 */ char unk04[0x10];
} InstMinigameInfo; // sizeof 0x14, view of MinigameTable

extern u8 D_800CE20A_main;
extern s32 inst_previewFile;

// Work out which preview picture to show, picking a variant where there are several.
void inst_ChoosePreviewFile(void) {
    s32 mess = 0;
    s32 normal = TRUE;
    u32 flags;
    s32 extra;

    if (inst_fromPractice == 1) {
        if (inst_minigameNo == 0x1D || inst_minigameNo == 0x37) {
            mess = ((InstMinigameInfo *)D_800A6D44_main)[inst_minigameNo].flags & 0x7FF;
            mess += D_800CE20A_main * 2;
            normal = FALSE;
        }
    }
    if (normal == TRUE) {
        flags = ((InstMinigameInfo *)D_800A6D44_main)[inst_minigameNo].flags;
        mess = flags & 0x7FF;
        if (flags & 0x4000) {
            if (inst_minigameNo != 0x46) {
                flags = (flags & 0x3800) >> 11;
                extra = rand8();
                D_800CE20A_main = extra % flags;
                extra = extra % flags;
            } else {
                extra = D_800CE20A_main;
            }
            mess += extra * 2;
        } else if (inst_minigameNo == 0x47) {
            D_800CE20A_main = 2;
        } else if (inst_minigameNo == 0x1E && _CheckFlag(0x1C)) {
            D_800CE20A_main = 1;
        } else {
            D_800CE20A_main = 0;
        }
    }
    inst_previewFile = mess;
}
