#include "common.h"
#include "overlays/minigame.h"
#include "pictureImperfect.h"

extern s16 pictureImperfect_Part0SprIds[];
extern s16 pictureImperfect_Part1SprIds[];
extern s16 pictureImperfect_Part2SprIds[];
extern s16 pictureImperfect_Part3SprIds[];
extern s16 pictureImperfect_Part4SprIds[];

#define PIM_GRP()                                                                                         \
    HuSprResSet(pictureImperfect_BoardGrps[pictureImperfect_InitPlayerNo] = HuSprGrpCreate(1, 0), \
                       0, pictureImperfect_BoardSprId, 0);                                               \
    HuSprAttrReset(pictureImperfect_BoardGrps[pictureImperfect_InitPlayerNo], 0, 0xFFFF);                \
    HuSprAttrSet(pictureImperfect_BoardGrps[pictureImperfect_InitPlayerNo], 0, 0x5000);                  \
    HuSprPosSet(pictureImperfect_BoardGrps[pictureImperfect_InitPlayerNo], 0,                     \
                       pictureImperfect_BoardPos[pictureImperfect_InitPlayerNo][0],                     \
                       pictureImperfect_BoardPos[pictureImperfect_InitPlayerNo][1]);                    \
    HuSprPriSet(pictureImperfect_BoardGrps[pictureImperfect_InitPlayerNo], 0, 0xFFFF)

#define PIM_ESPR(tbl, src)                                                             \
    tbl[pictureImperfect_InitPlayerNo][i] = InitEspriteSlot(src[i], 0, 1);              \
    espPosSet(tbl[pictureImperfect_InitPlayerNo][i],                           \
                       pictureImperfect_BoardPos[pictureImperfect_InitPlayerNo][0],  \
                       pictureImperfect_BoardPos[pictureImperfect_InitPlayerNo][1]); \
    espAttrSet(tbl[pictureImperfect_InitPlayerNo][i], 0x5000);                  \
    espPriSet(tbl[pictureImperfect_InitPlayerNo][i], 0xFFF0);                  \
    espDispOff(tbl[pictureImperfect_InitPlayerNo][i])

#define PIM_ONE(tbl, src)                                                              \
    tbl[pictureImperfect_InitPlayerNo] = InitEspriteSlot(src, 0, 1);                    \
    espPosSet(tbl[pictureImperfect_InitPlayerNo],                              \
                       pictureImperfect_BoardPos[pictureImperfect_InitPlayerNo][0],  \
                       pictureImperfect_BoardPos[pictureImperfect_InitPlayerNo][1]); \
    espAttrSet(tbl[pictureImperfect_InitPlayerNo], 0x1000);                     \
    espPriSet(tbl[pictureImperfect_InitPlayerNo], 0xF);                        \
    espDispOff(tbl[pictureImperfect_InitPlayerNo])

extern s16 pictureImperfect_Part0SprIds[5];
extern s16 pictureImperfect_Part1SprIds[5];
extern s16 pictureImperfect_Part2SprIds[5];
extern s16 pictureImperfect_Part3SprIds[5];
extern s16 pictureImperfect_Part4SprIds[5];

// Overlay entry: sets up the cameras, sprites, objects and players.
void pictureImperfect_OverlayMain(void) {
    omObjData *obj;
    s32 i;

    Hu3DAnimInit(32);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 0x40);
    HmfSprInit(0x40);
    omInitObjMan(32, 0);
    omSysObjInit();
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    func_800E1804_minigame();
    pictureImperfect_InitCameras();
    pictureImperfect_Level = 2 - D_800CE20A_main;
    pictureImperfect_LoadSprites();
    pictureImperfect_InitFlowData(&pictureImperfect_FlowData);
    MgFlowInit((MgFlowData *)&pictureImperfect_FlowData);
    HmfLightColorSet(1, 0x40, 0x40, 0x40);
    HmfLightDirSet(1, 0.0f, 0.0f, 100.0f);
    pictureImperfect_FaceSet = (rand8() & 0xFF) >> 6;
    omSetStatBit(omAddObj(0, 0, 0, -1, (void (*)(omObjData *))pictureImperfect_UpdateSystem), 0xA0);
    MgStageObjSet(D_800EBE28_minigame);
    obj = omAddObj(0, 1, 0, -1, pictureImperfect_InitHud);
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = obj;
    for (i = 0; i < 4; i++) {
        omSetStatBit(D_800EC598_minigame[i] = omAddObj(1, 4, 60, -1, pictureImperfect_InitPlayer), 0xA0);
    }
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    omSetStatBit(obj, 0xA0);
    obj->work[0] = 4;
    WipeCreateIn(0xFF, 16);
}

// Loads the face part sprites for the current level.
void pictureImperfect_LoadSprites(void) {
    s32 i;

    switch (pictureImperfect_Level) {
        case 0:
            pictureImperfect_BoardSprId = espFileLoad(0x3F0005);
            for (i = 0; i < 5; i++) {
                pictureImperfect_Part0SprIds[i] = espFileLoad((i + 0xE) | 0x3F0000);
                pictureImperfect_Part1SprIds[i] = espFileLoad((i + 0x13) | 0x3F0000);
                pictureImperfect_Part2SprIds[i] = espFileLoad((i + 0x18) | 0x3F0000);
                pictureImperfect_Part3SprIds[i] = espFileLoad((i + 0x1D) | 0x3F0000);
                pictureImperfect_Part4SprIds[i] = espFileLoad((i + 0x22) | 0x3F0000);
            }
            break;
        case 1:
            pictureImperfect_BoardSprId = espFileLoad(0x3F0006);
            for (i = 0; i < 5; i++) {
                pictureImperfect_Part0SprIds[i] = espFileLoad((i + 0x27) | 0x3F0000);
                pictureImperfect_Part1SprIds[i] = espFileLoad((i + 0x2C) | 0x3F0000);
                pictureImperfect_Part2SprIds[i] = espFileLoad((i + 0x31) | 0x3F0000);
                pictureImperfect_Part3SprIds[i] = espFileLoad((i + 0x36) | 0x3F0000);
            }
            break;
        case 2:
        default:
            pictureImperfect_BoardSprId = espFileLoad(0x3F0007);
            for (i = 0; i < 5; i++) {
                pictureImperfect_Part0SprIds[i] = espFileLoad((i + 0x3B) | 0x3F0000);
                pictureImperfect_Part1SprIds[i] = espFileLoad((i + 0x40) | 0x3F0000);
                pictureImperfect_Part2SprIds[i] = espFileLoad((i + 0x45) | 0x3F0000);
            }
            break;
    }
    pictureImperfect_PlusSprId = espFileLoad(0x40001C);
    pictureImperfect_PointDigitSprId = espFileLoad(0x40001B);
    pictureImperfect_PointsSprId = espFileLoad(0x40001D);
    pictureImperfect_DigitSprId = espFileLoad(0x2E);
    pictureImperfect_TotalLabelSprId = espFileLoad(0x3E0019);
}

// Fills in the data for MgFlowInit (MgFlowInit).
void pictureImperfect_InitFlowData(MinigameSetupInfo *info) {
    s32 i;

    D_800EB932_minigame = 10;
    info->state = 0;
    info->type = 0;
    info->timerMode = 1;
    info->timeDisplay = 2;
    info->unk_04 = 0;
    info->unk_05 = 0;
    info->resultType = 9;
    info->openDelay = -1;
    info->timer = 1800;
    info->timeLimit = -1;
    info->finishDelay = 360;
    info->closeDelay = 162;
    for (i = 0; i < 4; i++) {
        info->gauge[i] = 0;
        info->winners[i] = 0xFF;
    }
}

// Sets up one camera and viewport per player.
void pictureImperfect_InitCameras(void) {
    s32 i;

    omCameraViewAddMulti(4);
    omCameraInit(4);
    for (i = 0; i < 4; i++) {
        CenterM[i].x = -200.0f;
        CenterM[i].y = 100.0f;
        CenterM[i].z = 0.0f;
        CRotM[i].x = CRotM[i].y = CRotM[i].z = 0.0f;
        CZoomM[i] = 2100.0f;
        Hu3DCamSetPerspective(i, 30.0f, 80.0f, 8000.0f);
    }
    ScissorSet(0, 0.0f, 0.0f, 160.0f, 120.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 320.0f, 240.0f, 511.0f);
    ScissorSet(1, 160.0f, 0.0f, 320.0f, 120.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 960.0f, 240.0f, 511.0f);
    ScissorSet(2, 0.0f, 120.0f, 160.0f, 240.0f);
    ViewportSet(2, 640.0f, 480.0f, 511.0f, 320.0f, 720.0f, 511.0f);
    ScissorSet(3, 160.0f, 120.0f, 320.0f, 240.0f);
    ViewportSet(3, 640.0f, 480.0f, 511.0f, 960.0f, 720.0f, 511.0f);
}

// Watches for a forced quit and leaves when the minigame is over.
void pictureImperfect_UpdateSystem(void) {
    if (omPauseChk() + D_800D6A90_main == 0) {
        if (pictureImperfect_QuitF == 0 && D_800D530C_main == 1) {
            HuAudFXStopAll();
            if (!(D_800A1906_main & 4)) {
                HuAudSeqFadeOut(30);
            } else {
                HuAudSeqStop();
            }
            MgFlowStateSet(5);
            pictureImperfect_QuitF = 1;
        }
        func_800E1840_minigame();
        switch (MgFlowUpdate()) {
            case 0:
                D_800EB930_minigame = 0x31;
                break;
            case 5:
                if (pictureImperfect_ExitTimer == 0) {
                    WipeCreateOut(0, 20);
                } else if (WipeStatGet() == 0 && !(D_800A1906_main & 4)) {
                    GMesGlyphKill();
                    omOvlReturnEx(1);
                }
                pictureImperfect_ExitTimer++;
                break;
            case 1:
                break;
            case 2:
                break;
            case 3:
                break;
            case 4:
                break;
        }
    }
}

// Creates the next player with their block and face sprites.
void pictureImperfect_InitPlayer(omObjData *obj) {
    func_800E1BA8_minigame_ObjData *data;
    PictureImperfectWork *w;
    s8 chr;
    s32 dir;
    s32 file;
    s16 v;
    s32 i;

    chr = GwPlayer[pictureImperfect_InitPlayerNo].chr;
    dir = D_800A178C_main[chr][0];
    file = D_800A178C_main[chr][1];
    MgShadowTypeSet(1);
    MgPlayerCreate(obj, dir, file, pictureImperfect_InitPlayerNo, 0x2A9, 0x2B9);
    data = obj->data;
    data->unk158 = (s32)HuMemAllocTag(0x1C, 0x7918);
    memset((void *)data->unk158, 0, 0x1C);
    w = (PictureImperfectWork *)data->unk158;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->trans.x = 0.0f;
    obj->trans.y = -8.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    w->blockY = 272.0f;
    obj->model[2] = ModelRead3(0x3F0000, 0x2B9);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, w->blockY, obj->trans.z);
    Hu3DModelScaleSet(obj->model[2], 1.2f, 1.2f, 1.2f);
    obj->model[3] = ModelRead3(8, 0x88D);
    switch (pictureImperfect_InitPlayerNo) {
        case 0:
        default:
            v = 1;
            break;
        case 1:
            v = 2;
            break;
        case 2:
            v = 4;
            break;
        case 3:
            v = 8;
            break;
    }
    Hu3DModelCameraSet(obj->model[0], v);
    Hu3DModelCameraSet(obj->model[1], v);
    Hu3DModelCameraSet(obj->model[2], v);
    Hu3DModelCameraSet(obj->model[3], v);
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 6, HuCharDataIdGet(chr, 4), 1, 19);
    MgPlayerMotionRegisterData(obj, 0x15, HuCharDataIdGet(chr, 0x1F), 0, 0);
    MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x2F), 1, 120);
    MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x36), 1, 120);
    MgPlayerMotionSet(obj, 0);
    obj->func = pictureImperfect_UpdatePlayer;
    w->part = 0;
    w->piece = 0;
    w->unused2 = 0;
    w->flashTimer = 0;
    w->points = 0;
    w->total = 0;
    w->popupAlpha = 0xFF;
    w->popupScale = 1.0f;
    w->blockBounce = 0.0f;
    w->blockHitF = 0;
    w->doneF = 0;
    w->betterNum = 0;
    w->comWait = ((rand8() * 15) >> 7) + 30;
    switch (pictureImperfect_Level) {
        case 0:
            PIM_GRP();
            for (i = 0; i < 5; i++) {
                PIM_ESPR(pictureImperfect_Part0Slots, pictureImperfect_Part0SprIds);
                PIM_ESPR(pictureImperfect_Part1Slots, pictureImperfect_Part1SprIds);
                PIM_ESPR(pictureImperfect_Part2Slots, pictureImperfect_Part2SprIds);
                PIM_ESPR(pictureImperfect_Part3Slots, pictureImperfect_Part3SprIds);
                PIM_ESPR(pictureImperfect_Part4Slots, pictureImperfect_Part4SprIds);
            }
            break;
        case 1:
            PIM_GRP();
            for (i = 0; i < 5; i++) {
                PIM_ESPR(pictureImperfect_Part0Slots, pictureImperfect_Part0SprIds);
                PIM_ESPR(pictureImperfect_Part1Slots, pictureImperfect_Part1SprIds);
                PIM_ESPR(pictureImperfect_Part2Slots, pictureImperfect_Part2SprIds);
                PIM_ESPR(pictureImperfect_Part3Slots, pictureImperfect_Part3SprIds);
            }
            break;
        case 2:
        default:
            PIM_GRP();
            for (i = 0; i < 5; i++) {
                PIM_ESPR(pictureImperfect_Part0Slots, pictureImperfect_Part0SprIds);
                PIM_ESPR(pictureImperfect_Part1Slots, pictureImperfect_Part1SprIds);
                PIM_ESPR(pictureImperfect_Part2Slots, pictureImperfect_Part2SprIds);
            }
            break;
    }
    PIM_ONE(pictureImperfect_PlusSlots, pictureImperfect_PlusSprId);
    PIM_ONE(pictureImperfect_PointTensSlots, pictureImperfect_PointDigitSprId);
    PIM_ONE(pictureImperfect_PointOnesSlots, pictureImperfect_PointDigitSprId);
    PIM_ONE(pictureImperfect_PointsSlots, pictureImperfect_PointsSprId);
    PIM_ONE(pictureImperfect_TotalTensSlots, pictureImperfect_DigitSprId);
    PIM_ONE(pictureImperfect_TotalOnesSlots, pictureImperfect_DigitSprId);
    PIM_ONE(pictureImperfect_TotalLabelSlots, pictureImperfect_TotalLabelSprId);
    pictureImperfect_InitPlayerNo++;
}

// Per-player update: play, totals and winners, then the reactions.
void pictureImperfect_UpdatePlayer(omObjData *obj) {
    func_800E1BA8_minigame_ObjData *p = obj->data;
    PictureImperfectWork *w = (PictureImperfectWork *)p->unk158;
    s32 n;
    s32 m;
    s16 id;
    PictureImperfectWork *w2;
    s8 i;
    s8 k;

    switch (MgFlowStateGet()) {
        case 0:
            MgPlayerMain(obj);
            break;
        case 2:
            i = p->unk57;
            D_800D20A1_main[i] = 0;
            D_800CBB6E_main[i] = 0;
            if (omPauseChk() + D_800D6A90_main != 0) {
                pictureImperfect_UpdatePick(obj);
                break;
            }
            if (GwPlayer[p->unk59].stat & 1) {
                pictureImperfect_UpdateComInput(obj);
            }
            if (w->blockHitF == 0 && w->doneF == 0 && p->unk38 != 1000.0f && 200.0f - p->unk34 <= obj->trans.y) {
                id = HuAudFXPlayPlayerChecked(0x3F3, p->unk59);
                if (p->unk59 & 1) {
                    HuAudFXPanSet(id, 0x5C);
                } else {
                    HuAudFXPanSet(id, 0x20);
                }
                omVibrate(p->unk59, 2, 3, 10);
                MgPlayerEffectPlay(obj, 3, obj->trans.x, w->blockY - 25.0f, obj->trans.z, 180.0f, 0);
                w->blockBounce = 0.0f;
                w->blockHitF = 1;
                pictureImperfect_BlockHits++;
                switch (pictureImperfect_Level) {
                    case 0:
                    default:
                        n = 5;
                        break;
                    case 1:
                        n = 4;
                        break;
                    case 2:
                        n = 3;
                        break;
                }
                if (n * 4 == pictureImperfect_BlockHits && pictureImperfect_FlashSound != -1) {
                    HuAudFXStop(pictureImperfect_FlashSound);
                    pictureImperfect_FlashSound = -1;
                    pictureImperfect_FlashSoundF = 0;
                }
            }
            if (w->blockHitF == 1) {
                if (w->blockBounce == 180.0f) {
                    w->blockY = 272.0f;
                    w->blockBounce = 0.0f;
                    w->blockHitF = 0;
                } else {
                    w->blockBounce += 20.0f;
                    w->blockY = sindf(w->blockBounce) * 100.0f + 272.0f;
                }
                Hu3DModelPosSet(obj->model[2], obj->trans.x, w->blockY, obj->trans.z);
            }
            if (w->doneF == 1 || w->points != 0) {
                D_800CDA7C_main[p->unk57] &= 0x7FFF;
                D_800D5558_main[p->unk57] &= 0x7FFF;
            }
            pictureImperfect_UpdatePieceCycle(p->unk59);
            pictureImperfect_UpdatePick(obj);
            pictureImperfect_UpdatePointsPopup(w, p->unk59);
            D_800EB748_minigame = 0.7f;
            MgPlayerMain(obj);
            break;
        case 3:
            if (pictureImperfect_FlashSound != -1) {
                HuAudFXStop(pictureImperfect_FlashSound);
                pictureImperfect_FlashSound = -1;
                pictureImperfect_FlashSoundF = 0;
            }
            if (omPauseChk() + D_800D6A90_main == 0) {
                if (w->points == 0) {
                    pictureImperfect_HidePieces(w, p->unk59);
                }
                switch (pictureImperfect_ResultState) {
                    case 1:
                        pictureImperfect_UpdateTotalScore(w, p->unk59);
                        break;
                    case 2:
                        for (i = 0; i < 4; i++) {
                            if (obj != D_800EC598_minigame[i]) {
                                w2 = (PictureImperfectWork *)((func_800E1BA8_minigame_ObjData *)D_800EC598_minigame[i]->data)->unk158;
                                if (w->total < w2->total) {
                                    w->betterNum++;
                                }
                            }
                        }
                        k = 0;
                        if (p->unk59 == 3) {
                            pictureImperfect_WinnerNum = 0;
                            for (i = 0; i < 4; i++) {
                                w2 = (PictureImperfectWork *)((func_800E1BA8_minigame_ObjData *)D_800EC598_minigame[i]->data)->unk158;
                                if (w2->betterNum == 0) {
                                    pictureImperfect_WinnerNum++;
                                    pictureImperfect_Winners[k] = i;
                                    k++;
                                }
                            }
                            pictureImperfect_ResultState = 8;
                        }
                        break;
                    case 8:
                        if (p->unk59 == 3) {
                            if (pictureImperfect_WinnerNum == 1) {
                                pictureImperfect_FlowWinners[0] = pictureImperfect_Winners[0];
                            } else if (pictureImperfect_WinnerNum == 2) {
                                pictureImperfect_FlowWinners[0] = pictureImperfect_Winners[0];
                                pictureImperfect_FlowWinners[1] = pictureImperfect_Winners[1];
                            } else if (pictureImperfect_WinnerNum == 3) {
                                pictureImperfect_FlowWinners[0] = pictureImperfect_Winners[0];
                                pictureImperfect_FlowWinners[1] = pictureImperfect_Winners[1];
                                pictureImperfect_FlowWinners[2] = pictureImperfect_Winners[2];
                            } else if (w->total != 0) {
                                pictureImperfect_FlowWinners[0] = pictureImperfect_Winners[0];
                                pictureImperfect_FlowWinners[1] = pictureImperfect_Winners[1];
                                pictureImperfect_FlowWinners[2] = pictureImperfect_Winners[2];
                                pictureImperfect_FlowWinners[3] = pictureImperfect_Winners[3];
                            } else {
                                pictureImperfect_Winners[0] = pictureImperfect_Winners[1] =
                                    pictureImperfect_Winners[2] = pictureImperfect_Winners[3] = -1;
                            }
                            pictureImperfect_ResultState = 16;
                            if (p->unk59 == 3) {
                                MgFlowStateSet(4);
                            }
                        }
                        break;
                }
                MgPlayerMain(obj);
            }
            break;
        case 4:
            if (MgFlowTimeGet() == 12) {
                if (pictureImperfect_ResultState == 16) {
                    if (p->unk59 == pictureImperfect_Winners[0] || p->unk59 == pictureImperfect_Winners[1] || p->unk59 == pictureImperfect_Winners[2] || p->unk59 == pictureImperfect_Winners[3]) {
                        MgPlayerMotionSet(obj, 13);
                        switch (GwPlayer[p->unk59].chr) {
                            case 0:
                            default:
                                m = 2;
                                break;
                            case 1:
                                m = 3;
                                break;
                            case 2:
                                m = 7;
                                break;
                            case 3:
                                m = 4;
                                break;
                            case 4:
                                m = 5;
                                break;
                            case 5:
                                m = 6;
                                break;
                            case 6:
                                m = 8;
                                break;
                            case 7:
                                m = 9;
                                break;
                        }
                        CharVoicePlay((m << 16) | 0x2F);
                        GwPlayer[p->unk59].bonusCoin += 10;
                    } else {
                        MgPlayerMotionSet(obj, 14);
                    }
                    MgPlayerMain(obj);
                }
                if (p->unk59 == 3) {
                    if (pictureImperfect_WinnerNum == 1) {
                        GMesCreate(0x16, GwPlayer[pictureImperfect_FlowWinners[0]].chr);
                        HuAudSeqPlay(0x65);
                    } else if (pictureImperfect_WinnerNum == 2) {
                        GMesCreate(0x1E, GwPlayer[pictureImperfect_FlowWinners[0]].chr,
                                   GwPlayer[pictureImperfect_FlowWinners[1]].chr);
                        HuAudSeqPlay(0x66);
                    } else if (pictureImperfect_WinnerNum == 3) {
                        GMesCreate(0x22, GwPlayer[pictureImperfect_FlowWinners[0]].chr,
                                   GwPlayer[pictureImperfect_FlowWinners[1]].chr,
                                   GwPlayer[pictureImperfect_FlowWinners[2]].chr);
                        HuAudSeqPlay(0x66);
                    } else if (w->total != 0) {
                        GMesCreate(0x23, GwPlayer[pictureImperfect_FlowWinners[0]].chr,
                                   GwPlayer[pictureImperfect_FlowWinners[1]].chr,
                                   GwPlayer[pictureImperfect_FlowWinners[2]].chr,
                                   GwPlayer[pictureImperfect_FlowWinners[3]].chr);
                        HuAudSeqPlay(0x66);
                    } else {
                        GMesCreate(0x20);
                        HuAudSeqPlay(0x6C);
                    }
                    pictureImperfect_FlowResultType = 9;
                }
            } else {
                pictureImperfect_FlowResultType = 9;
            }
            break;
    }
    Hu3DModelAttrChange(obj->model[1], 4, 4);
}

// COM: after a pause, presses A when the piece it rolled for is showing.
// The branch for piece 1 cannot be reached.
void pictureImperfect_UpdateComInput(omObjData *obj) {
    func_800E1BA8_minigame_ObjData *p = obj->data;
    PictureImperfectWork *w = (PictureImperfectWork *)p->unk158;
    s32 limit2;
    s32 limit3;
    s32 limit4;
    u8 roll;

    if (w->comWait != 0) {
        w->comWait--;
        return;
    }
    switch (GwPlayer[p->unk59].cpu_difficulty) {
        case 3:
            limit2 = 9;
            limit3 = 7;
            limit4 = 5;
            break;
        case 2:
            limit2 = 30;
            limit3 = 10;
            limit4 = 5;
            break;
        case 1:
            limit2 = 75;
            limit3 = 40;
            limit4 = 20;
            break;
        default:
            limit2 = 75;
            limit3 = 40;
            limit4 = 20;
            break;
        case 0:
            limit2 = 90;
            limit3 = 70;
            limit4 = 40;
            break;
    }
    roll = (rand8() * 25) >> 6;
    if (roll < limit4) {
        if (w->piece == 4) {
            D_800D5558_main[p->unk57] |= 0x8000;
            w->comWait = ((rand8() * 15) >> 6) + 30;
        }
    } else if (roll < limit3) {
        if (w->piece == 3) {
            D_800D5558_main[p->unk57] |= 0x8000;
            w->comWait = ((rand8() * 15) >> 6) + 30;
        }
    } else if (roll < limit2) {
        if (w->piece == 2) {
            D_800D5558_main[p->unk57] |= 0x8000;
            w->comWait = ((rand8() * 15) >> 6) + 30;
        }
    } else if (roll < limit3) {
        if (w->piece == 1) {
            D_800D5558_main[p->unk57] |= 0x8000;
            w->comWait = ((rand8() * 15) >> 6) + 30;
        }
    } else if (w->piece == 0) {
        D_800D5558_main[p->unk57] |= 0x8000;
        w->comWait = ((rand8() * 15) >> 6) + 30;
    }
}

// For player 0, advances each part's flashing order. Player 3 counts the frames.
void pictureImperfect_UpdatePieceCycle(s8 mode) {
    if (mode == 0) {
        if (pictureImperfect_CycleFrame % 10 == 9) {
            if (++pictureImperfect_CyclePos[0] >= 5) {
                pictureImperfect_CyclePos[0] = 0;
            }
            if (pictureImperfect_FlashSound == -1 && pictureImperfect_FlashSoundF == 1) {
                pictureImperfect_FlashSound = HuAudFXPlay(0x3F4);
            }
        }
        if (pictureImperfect_CycleFrame % 8 == 7) {
            if (++pictureImperfect_CyclePos[2] >= 5) {
                pictureImperfect_CyclePos[2] = 0;
            }
            if (pictureImperfect_FlashSound == -1 && pictureImperfect_FlashSoundF == 1) {
                pictureImperfect_FlashSound = HuAudFXPlay(0x3F4);
            }
        }
        if (pictureImperfect_CycleFrame % 6 == 5) {
            if (++pictureImperfect_CyclePos[3] >= 5) {
                pictureImperfect_CyclePos[3] = 0;
            }
            if (pictureImperfect_FlashSound == -1 && pictureImperfect_FlashSoundF == 1) {
                pictureImperfect_FlashSound = HuAudFXPlay(0x3F4);
            }
        }
        if (pictureImperfect_CycleFrame % 4 == 3) {
            if (++pictureImperfect_CyclePos[4] >= 5) {
                pictureImperfect_CyclePos[4] = 0;
            }
            if (pictureImperfect_FlashSound == -1 && pictureImperfect_FlashSoundF == 1) {
                pictureImperfect_FlashSound = HuAudFXPlay(0x3F4);
            }
        }
        if (pictureImperfect_CycleFrame % 2 == 1) {
            if (++pictureImperfect_CyclePos[1] >= 5) {
                pictureImperfect_CyclePos[1] = 0;
            }
            if (pictureImperfect_FlashSound == -1 && pictureImperfect_FlashSoundF == 1) {
                pictureImperfect_FlashSound = HuAudFXPlay(0x3F4);
            }
        }
    } else if (mode == 3) {
        pictureImperfect_CycleFrame++;
    }
}

// Shows the flashing piece and, on A, scores it and moves to the next part.
void pictureImperfect_UpdatePick(omObjData *obj) {
    func_800E1BA8_minigame_ObjData *p = obj->data;
    PictureImperfectWork *w = (PictureImperfectWork *)p->unk158;
    s8 player = p->unk59;
    s16 flashSpeed;
    s16(*slots)[5];
    s8 i;
    s32 moreParts;

    switch (w->part) {
        case 0:
            slots = pictureImperfect_Part0Slots;
            switch (pictureImperfect_Level) {
                case 0:
                default:
                    flashSpeed = 10;
                    break;
                case 1:
                    flashSpeed = 8;
                    break;
                case 2:
                    flashSpeed = 6;
                    break;
            }
            break;
        case 1:
            slots = pictureImperfect_Part1Slots;
            flashSpeed = 2;
            break;
        case 2:
            slots = pictureImperfect_Part2Slots;
            switch (pictureImperfect_Level) {
                case 0:
                default:
                    flashSpeed = 8;
                    break;
                case 1:
                    flashSpeed = 6;
                    break;
                case 2:
                    flashSpeed = 4;
                    break;
            }
            break;
        case 3:
            slots = pictureImperfect_Part3Slots;
            flashSpeed = (pictureImperfect_Level == 0) ? 6 : 4;
            break;
        case 4:
            slots = pictureImperfect_Part4Slots;
            flashSpeed = 4;
            break;
        default:
            if (p->unk38 == 1000.0f) {
                w->doneF = 1;
            }
            return;
    }
    if (omPauseChk() + D_800D6A90_main != 0) {
        for (i = 0; i < 5; i++) {
            espDispOff(slots[player][i]);
        }
        return;
    }
    w->piece = pictureImperfect_CycleTbl[(u8)pictureImperfect_FaceSet][pictureImperfect_CyclePos[w->part]];
    if (w->flashTimer == 0) {
        w->flashTimer = flashSpeed;
    } else {
        w->flashTimer--;
    }
    for (i = 0; i < 5; i++) {
        if (w->piece == i) {
            espDispOn(slots[player][w->piece]);
        } else {
            espDispOff(slots[player][i]);
        }
    }
    if (D_800D5558_main[p->unk57] & 0x8000) {
        w->flashTimer = flashSpeed - 2;
        switch (w->piece) {
            case 0:
                w->points = 10;
                break;
            case 1:
                w->points = 7;
                break;
            case 2:
                w->points = 5;
                break;
            case 3:
                w->points = 3;
                break;
            case 4:
                w->points = 1;
                break;
        }
        w->total += w->points;
        pictureImperfect_Picked[player][w->part] = w->piece;
        w->piece = (rand8() * 5) >> 8;
        if (w->part == 0) {
            w->part = 2;
        } else if (w->part == 1) {
            w->part = 10;
        } else {
            w->part++;
            switch (pictureImperfect_Level) {
                case 0:
                    moreParts = w->part < 5;
                    break;
                case 1:
                    moreParts = w->part < 4;
                    break;
                case 2:
                default:
                    moreParts = w->part < 3;
                    break;
            }
            if (!moreParts) {
                w->part = 1;
            }
        }
    }
}

// Hides the pieces of the part in progress.
void pictureImperfect_HidePieces(PictureImperfectWork *w, s8 player) {
    s32 i;

    switch (w->part) {
        case 0:
            for (i = 0; i < 5; i++) {
                espDispOff(pictureImperfect_Part0Slots[player][i]);
            }
            break;
        case 1:
            for (i = 0; i < 5; i++) {
                espDispOff(pictureImperfect_Part1Slots[player][i]);
            }
            break;
        case 2:
            for (i = 0; i < 5; i++) {
                espDispOff(pictureImperfect_Part2Slots[player][i]);
            }
            break;
        case 3:
            for (i = 0; i < 5; i++) {
                espDispOff(pictureImperfect_Part3Slots[player][i]);
            }
            break;
        case 4:
            for (i = 0; i < 5; i++) {
                espDispOff(pictureImperfect_Part4Slots[player][i]);
            }
            break;
    }
}

// Flashes, grows and fades the points just won.
void pictureImperfect_UpdatePointsPopup(PictureImperfectWork *w, s8 player) {
    u8 color[3];
    s32 row;
    s32 y;
    s32 partNum;

    if (w->points != 0) {
        switch (w->points) {
            case 1:
                if (pictureImperfect_PopupBlink[player] != 0) {
                    color[0] = 0;
                    color[1] = 0;
                    color[2] = 0x80;
                } else {
                    color[0] = 0;
                    color[1] = 0;
                    color[2] = 0xFF;
                }
                break;
            case 3:
                if (pictureImperfect_PopupBlink[player] != 0) {
                    color[0] = 0;
                    color[1] = 0x80;
                    color[2] = 0x80;
                } else {
                    color[0] = 0;
                    color[1] = 0xFF;
                    color[2] = 0xFF;
                }
                break;
            case 5:
                if (pictureImperfect_PopupBlink[player] != 0) {
                    color[0] = 0;
                    color[1] = 0x80;
                    color[2] = 0;
                } else {
                    color[0] = 0;
                    color[1] = 0xFF;
                    color[2] = 0;
                }
                break;
            case 7:
                if (pictureImperfect_PopupBlink[player] != 0) {
                    color[0] = 0x80;
                    color[1] = 0x40;
                    color[2] = 0;
                } else {
                    color[0] = 0xFF;
                    color[1] = 0x80;
                    color[2] = 0;
                }
                break;
            case 10:
                if (pictureImperfect_PopupBlink[player] != 0) {
                    color[0] = 0x80;
                    color[1] = 0;
                    color[2] = 0;
                } else {
                    color[0] = 0xFF;
                    color[1] = 0;
                    color[2] = 0;
                }
                break;
        }
        switch (pictureImperfect_Level) {
            case 0:
                row = w->part - 1;
                break;
            case 1:
                if (w->part == 1) {
                    row = 0;
                } else if (w->part == 2) {
                    row = 1;
                } else if (w->part == 3) {
                    row = 2;
                } else {
                    row = 4;
                }
                break;
            case 2:
            default:
                if (w->part == 1) {
                    row = 1;
                } else if (w->part == 2) {
                    row = 3;
                } else {
                    row = 4;
                }
                break;
        }
        y = pictureImperfect_ScreenPos[player].y + pictureImperfect_PopupOffsetY[row];
        espColorSet(pictureImperfect_PlusSlots[player], color[0], color[1], color[2]);
        espScaleSet(pictureImperfect_PlusSlots[player], w->popupScale, w->popupScale);
        espTPLvlSet(pictureImperfect_PlusSlots[player], w->popupAlpha);
        espPosSet(pictureImperfect_PlusSlots[player], pictureImperfect_ScreenPos[player].x - 25, y);
        espDispOn(pictureImperfect_PlusSlots[player]);
        if (w->points == 10) {
            espColorSet(pictureImperfect_PointTensSlots[player], color[0], color[1], color[2]);
            espScaleSet(pictureImperfect_PointTensSlots[player], w->popupScale, w->popupScale);
            espTPLvlSet(pictureImperfect_PointTensSlots[player], w->popupAlpha);
            espImageSet(pictureImperfect_PointTensSlots[player], (s8)(w->points / 10));
            espPosSet(pictureImperfect_PointTensSlots[player], pictureImperfect_ScreenPos[player].x - 14, y);
            espDispOn(pictureImperfect_PointTensSlots[player]);
        } else {
            espDispOff(pictureImperfect_PointTensSlots[player]);
        }
        espColorSet(pictureImperfect_PointOnesSlots[player], color[0], color[1], color[2]);
        espScaleSet(pictureImperfect_PointOnesSlots[player], w->popupScale, w->popupScale);
        espTPLvlSet(pictureImperfect_PointOnesSlots[player], w->popupAlpha);
        espImageSet(pictureImperfect_PointOnesSlots[player], (s8)(w->points % 10));
        espPosSet(pictureImperfect_PointOnesSlots[player], pictureImperfect_ScreenPos[player].x + 2, y);
        espDispOn(pictureImperfect_PointOnesSlots[player]);
        espColorSet(pictureImperfect_PointsSlots[player], color[0], color[1], color[2]);
        espScaleSet(pictureImperfect_PointsSlots[player], w->popupScale, w->popupScale);
        espTPLvlSet(pictureImperfect_PointsSlots[player], w->popupAlpha);
        espPosSet(pictureImperfect_PointsSlots[player], pictureImperfect_ScreenPos[player].x + 30, y);
        espDispOn(pictureImperfect_PointsSlots[player]);
        if (pictureImperfect_PopupTimer[player] > 10) {
            w->popupScale += 0.05f;
            w->popupAlpha -= 10;
            pictureImperfect_PopupBlink[player] = 0;
        } else {
            pictureImperfect_PopupTimer[player]++;
            pictureImperfect_PopupBlink[player] ^= 1;
        }
        if (w->popupAlpha <= 0) {
            w->popupScale = 1.0f;
            w->popupAlpha = 0xFF;
            w->points = 0;
            pictureImperfect_PopupTimer[player] = 0;
            pictureImperfect_PopupBlink[player] = 0;
            switch (pictureImperfect_Level) {
                case 0:
                default:
                    partNum = 5;
                    break;
                case 1:
                    partNum = 4;
                    break;
                case 2:
                    partNum = 3;
                    break;
            }
            pictureImperfect_PopupsDone++;
            if (partNum * 4 == pictureImperfect_PopupsDone) {
                MgFlowStateSet(3);
            }
        }
    } else {
        espDispOff(pictureImperfect_PlusSlots[player]);
        espDispOff(pictureImperfect_PointTensSlots[player]);
        espDispOff(pictureImperfect_PointOnesSlots[player]);
        espDispOff(pictureImperfect_PointsSlots[player]);
    }
}

// Rolls the digits, then shows the player's total.
void pictureImperfect_UpdateTotalScore(PictureImperfectWork *w, s8 player) {
    if (pictureImperfect_TotalTimer[player] < 30) {
        if (pictureImperfect_TotalTimer[player] == 0) {
            HuAudFXPlay(0x3EC);
        }
        espImageSet(pictureImperfect_TotalTensSlots[player], (u32)(rand8() * 5) >> 7);
        espPosSet(pictureImperfect_TotalTensSlots[player], pictureImperfect_ScreenPos[player].x - 32, pictureImperfect_ScreenPos[player].y);
        espDispOn(pictureImperfect_TotalTensSlots[player]);
        espImageSet(pictureImperfect_TotalOnesSlots[player], (u32)(rand8() * 5) >> 7);
        espPosSet(pictureImperfect_TotalOnesSlots[player], pictureImperfect_ScreenPos[player].x - 12, pictureImperfect_ScreenPos[player].y);
        espDispOn(pictureImperfect_TotalOnesSlots[player]);
        espPosSet(pictureImperfect_TotalLabelSlots[player], pictureImperfect_ScreenPos[player].x + 20, pictureImperfect_ScreenPos[player].y + 4);
        espDispOn(pictureImperfect_TotalLabelSlots[player]);
    } else if (pictureImperfect_TotalTimer[player] == 30) {
        HuAudFXPlay(0x3ED);
        if (w->total >= 10) {
            espImageSet(pictureImperfect_TotalTensSlots[player], (s8)(w->total / 10));
            espPosSet(pictureImperfect_TotalTensSlots[player], pictureImperfect_ScreenPos[player].x - 32, pictureImperfect_ScreenPos[player].y);
        } else {
            espDispOff(pictureImperfect_TotalTensSlots[player]);
        }
        espImageSet(pictureImperfect_TotalOnesSlots[player], (s8)(w->total % 10));
        espPosSet(pictureImperfect_TotalOnesSlots[player], pictureImperfect_ScreenPos[player].x - 12, pictureImperfect_ScreenPos[player].y);
    } else if (pictureImperfect_TotalTimer[player] == 90) {
        espDispOff(pictureImperfect_TotalOnesSlots[player]);
        espDispOff(pictureImperfect_TotalTensSlots[player]);
        espDispOff(pictureImperfect_TotalLabelSlots[player]);
        if (player == 3) {
            pictureImperfect_ResultState = 2;
        }
    }
    pictureImperfect_TotalTimer[player]++;
}

// Creates the frames, the target face and the part counter.
void pictureImperfect_InitHud(omObjData *obj) {
    PimCursorWork *work;
    s32 i;
    s32 x;
    s32 y;

    obj->func = pictureImperfect_UpdateHud;
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            pictureImperfect_HudSprId = espFileLoad(0x3F0002);
        }
        HuSprResSet(pictureImperfect_FrameGrp = HuSprGrpCreate(1, 0), 0, pictureImperfect_HudSprId, 0);
        HuSprAttrReset(pictureImperfect_FrameGrp, 0, 0xFFFF);
        HuSprAttrSet(pictureImperfect_FrameGrp, 0, 0x5000);
        HuSprPosSet(pictureImperfect_FrameGrp, 0, pictureImperfect_ScreenPos[i].x, pictureImperfect_ScreenPos[i].y);
        HuSprPriSet(pictureImperfect_FrameGrp, 0, 0xFF);
    }
    pictureImperfect_HudSprId = espFileLoad(0x3F0003);
    HuSprResSet(pictureImperfect_CoverGrp = HuSprGrpCreate(1, 0), 0, pictureImperfect_HudSprId, 0);
    HuSprAttrReset(pictureImperfect_CoverGrp, 0, 0xFFFF);
    HuSprAttrSet(pictureImperfect_CoverGrp, 0, 0x1000);
    HuSprPosSet(pictureImperfect_CoverGrp, 0, 160, 120);
    HuSprPriSet(pictureImperfect_CoverGrp, 0, 0xF0);
    pictureImperfect_HudSprId = espFileLoad(0x3F0001);
    pictureImperfect_TargetFrameSlot = InitEspriteSlot(pictureImperfect_HudSprId, 0, 1);
    espPosSet(pictureImperfect_TargetFrameSlot, 160, 120);
    espAttrSet(pictureImperfect_TargetFrameSlot, 0x1000);
    espPriSet(pictureImperfect_TargetFrameSlot, 0xF);
    espDispOn(pictureImperfect_TargetFrameSlot);
    x = 128;
    y = 108;
    switch (pictureImperfect_Level) {
        case 0:
        default:
            pictureImperfect_HudSprId = espFileLoad(0x3F0008);
            break;
        case 1:
            pictureImperfect_HudSprId = espFileLoad(0x3F000A);
            break;
        case 2:
            pictureImperfect_HudSprId = espFileLoad(0x3F000C);
            break;
    }
    pictureImperfect_TargetSlot = InitEspriteSlot(pictureImperfect_HudSprId, 0, 1);
    espPosSet(pictureImperfect_TargetSlot, x, y);
    espAttrSet(pictureImperfect_TargetSlot, 0x1000);
    espPriSet(pictureImperfect_TargetSlot, 0xF);
    espDispOn(pictureImperfect_TargetSlot);
    switch (pictureImperfect_Level) {
        case 0:
        default:
            pictureImperfect_HudSprId = espFileLoad(0x3F0009);
            break;
        case 1:
            pictureImperfect_HudSprId = espFileLoad(0x3F000B);
            break;
        case 2:
            pictureImperfect_HudSprId = espFileLoad(0x3F000D);
            break;
    }
    pictureImperfect_TargetCoverSlot = InitEspriteSlot(pictureImperfect_HudSprId, 0, 1);
    espPosSet(pictureImperfect_TargetCoverSlot, x, y);
    espAttrSet(pictureImperfect_TargetCoverSlot, 0x1000);
    espPriSet(pictureImperfect_TargetCoverSlot, 0xF);
    espDispOn(pictureImperfect_TargetCoverSlot);
    pictureImperfect_PartNumSlot = InitEspriteSlot(pictureImperfect_DigitSprId, 0, 1);
    espPosSet(pictureImperfect_PartNumSlot, 225, 100);
    espAttrSet(pictureImperfect_PartNumSlot, 0x1000);
    espPriSet(pictureImperfect_PartNumSlot, 0xF);
    espDispOff(pictureImperfect_PartNumSlot);
    pictureImperfect_PartNum2Slot = InitEspriteSlot(pictureImperfect_DigitSprId, 0, 1);
    espPosSet(pictureImperfect_PartNum2Slot, 245, 100);
    espAttrSet(pictureImperfect_PartNum2Slot, 0x1000);
    espPriSet(pictureImperfect_PartNum2Slot, 0xF);
    espDispOff(pictureImperfect_PartNum2Slot);
    pictureImperfect_PartLabelSlot = InitEspriteSlot(pictureImperfect_TotalLabelSprId, 0, 1);
    espPosSet(pictureImperfect_PartLabelSlot, 277, 104);
    espAttrSet(pictureImperfect_PartLabelSlot, 0x1000);
    espPriSet(pictureImperfect_PartLabelSlot, 0xF);
    espDispOff(pictureImperfect_PartLabelSlot);
    obj->data = work = HuMemAllocTag(sizeof(PimCursorWork), 0x7918);
    memset(work, 0, sizeof(PimCursorWork));
    work->unk3 = 1;
    work->unk4 = 0;
    work->unk8 = 0.5f;
    MgObjFlagSet(obj, 2, -8.0f);
}

// Shows the target face before the start and again with the results.
void pictureImperfect_UpdateHud(omObjData *obj) {
    f32 ratio;
    f32 inv;
    s16 x;
    s16 y;

    if (MgFlowStateGet() == 0) {
        switch (pictureImperfect_Level) {
            case 0:
            default:
                espImageSet(pictureImperfect_PartNumSlot, 5);
                break;
            case 1:
                espImageSet(pictureImperfect_PartNumSlot, 4);
                break;
            case 2:
                espImageSet(pictureImperfect_PartNumSlot, 3);
                break;
        }
        espImageSet(pictureImperfect_PartNum2Slot, 0);
        if (MgFlowTimeGet() == 1) {
            espDispOn(pictureImperfect_PartNumSlot);
            espDispOn(pictureImperfect_PartNum2Slot);
            espDispOn(pictureImperfect_PartLabelSlot);
        } else if (MgFlowTimeGet() >= 27) {
            switch (pictureImperfect_RevealStep) {
                case 0:
                    if (pictureImperfect_RevealAlpha == 0xFF) {
                        HuAudFXPlay(0x3F6);
                    }
                    espTPLvlSet(pictureImperfect_TargetCoverSlot, pictureImperfect_RevealAlpha);
                    pictureImperfect_RevealAlpha -= 5;
                    if (pictureImperfect_RevealAlpha == 0) {
                        espDispOff(pictureImperfect_PartNumSlot);
                        espDispOff(pictureImperfect_PartNum2Slot);
                        espDispOff(pictureImperfect_PartLabelSlot);
                        pictureImperfect_RevealStep++;
                    }
                    break;
                case 1:
                    pictureImperfect_TargetScale -= 0.04f;
                    ratio = pictureImperfect_RevealTimer / 50.0f;
                    inv = 1.0f - ratio;
                    x = inv * 128.0f + ratio * 160.0f;
                    y = inv * 108.0f + ratio * 120.0f;
                    if (pictureImperfect_RevealTimer == 0) {
                        pictureImperfect_ShrinkSound = HuAudFXPlay(0x3F5);
                    }
                    pictureImperfect_RevealTimer++;
                    if (pictureImperfect_TargetScale > 0.02f) {
                        espScaleSet(pictureImperfect_TargetFrameSlot, pictureImperfect_TargetScale, pictureImperfect_TargetScale);
                        espScaleSet(pictureImperfect_TargetSlot, pictureImperfect_TargetScale, pictureImperfect_TargetScale);
                        espPosSet(pictureImperfect_TargetSlot, x, y);
                    } else {
                        pictureImperfect_TargetScale = 0.0f;
                        pictureImperfect_RevealTimer = 0;
                        pictureImperfect_RevealStep++;
                    }
                    break;
                case 2:
                    espDispOff(pictureImperfect_TargetFrameSlot);
                    espDispOff(pictureImperfect_TargetSlot);
                    espDispOff(pictureImperfect_TargetCoverSlot);
                    if (pictureImperfect_RevealTimer >= 11) {
                        pictureImperfect_RevealStep++;
                    } else {
                        pictureImperfect_RevealTimer++;
                    }
                    break;
                case 3:
                    pictureImperfect_RevealTimer = 0;
                    MgFlowStateSet(1);
                    HuAudFXStop(pictureImperfect_ShrinkSound);
                    break;
            }
        }
    } else if (MgFlowStateGet() == 3) {
        if (GMesStatGet() == 0 && MgFlowTimeGet() >= 11) {
            pictureImperfect_TargetScale += 0.04f;
            if (pictureImperfect_TargetScale > 0.5f) {
                pictureImperfect_TargetScale = 0.5f;
                if (pictureImperfect_ResultState == 0) {
                    pictureImperfect_ResultState = 1;
                }
            }
        }
        switch (pictureImperfect_ResultState) {
            case 4:
            case 8:
            case 16:
                HuSprAttrSet(pictureImperfect_CoverGrp, 0, 0x5000);
                break;
            default:
                espScaleSet(pictureImperfect_TargetSlot, pictureImperfect_TargetScale, pictureImperfect_TargetScale);
                espPosSet(pictureImperfect_TargetSlot, 160, 120);
                espDispOn(pictureImperfect_TargetSlot);
                espScaleSet(pictureImperfect_TargetCoverSlot, pictureImperfect_TargetScale, pictureImperfect_TargetScale);
                espTPLvlSet(pictureImperfect_TargetCoverSlot, 0xFF);
                espPosSet(pictureImperfect_TargetCoverSlot, 160, 120);
                espDispOn(pictureImperfect_TargetCoverSlot);
                break;
        }
    }
}
