#include "common.h"
#include "overlays/minigame.h"
#include "etchNCatch.h"

// Overlay entry: creates all objects and the line point pools.
void etchNCatch_OverlayMain(void) {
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
    etchNCatch_InitFlowData(&etchNCatch_FlowData);
    MgFlowInit((MgFlowData *)&etchNCatch_FlowData);
    HmfLightColorSet(1, 0x40, 0x40, 0x40);
    HmfLightDirSet(1, 0.0f, 0.0f, 100.0f);
    omSetStatBit(omAddObj(0, 0, 0, -1, etchNCatch_UpdateRules), 0xA0);
    etchNCatch_CreateCamera();
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = omAddObj(2, 1, 0, -1, etchNCatch_InitLeftBounds);
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = omAddObj(2, 1, 0, -1, etchNCatch_InitRightBounds);
    MgStageObjSet(D_800EBE28_minigame);
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = omAddObj(1, 0, 0, -1, etchNCatch_InitCanvas);
    MgPhysicsInit();
    D_800EB740_minigame = 0.5f;
    for (i = 0; i < 4; i++) {
        D_800EC598_minigame[D_800EC280_minigame++] = omAddObj(3, 5, 60, -1, etchNCatch_InitPlayer);
        omSetStatBit(D_800EC598_minigame[i], 0xA0);
        etchNCatch_PointPools[i] = HuMemAllocTag(0x3800, 0x7918);
        memset(etchNCatch_PointPools[i], 0, 0x3800);
    }
    for (i = 0; i < 2; i++) {
        etchNCatch_Droppers[i] = omAddObj(2, 3, 0, -1, etchNCatch_InitDropper);
        etchNCatch_Critters[i] = omAddObj(2, 7, 2, -1, etchNCatch_InitCritter);
    }
    omAddObj(3, 0, 0, -1, etchNCatch_InitScoreDisplay);
    WipeCreateIn(0xFF, 16);
}

// Fills in the data for the shared minigame flow.
void etchNCatch_InitFlowData(EtchNCatchFlowData *info) {
    s32 i;

    D_800EB932_minigame = 60;
    info->unk_00 = 0;
    info->unk_01 = 1;
    info->unk_02 = 1;
    info->unk_03 = 2;
    info->unk_04 = 0;
    info->unk_05 = 0;
    info->unk_06 = 0;
    info->unk_1C = 90;
    info->unk_1E = 900;
    info->unk_20 = -1;
    info->unk_22 = 75;
    info->unk_24 = 150;
    for (i = 0; i < 4; i++) {
        info->unk_08[i] = 0;
        info->unk_18[i] = 0xFF;
    }
}

// Sets up the single camera above the field.
void etchNCatch_CreateCamera(void) {
    s32 cam;
    HuCamera *camera;

    omCameraInit(1);
    cam = omCameraViewAdd();
    ScissorSet(cam, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cam, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(cam, 27.211f, 80.0f, 8000.0f);
    camera = &gCameraList[cam];
    camera->pos.x = -1.965f;
    camera->pos.y = 1392.72f;
    camera->pos.z = 1374.455f;
    camera->at.x = -1.965f;
    camera->at.y = 60.495f;
    camera->at.z = 20.66f;
    camera->up.x = 0.0f;
    camera->up.y = 0.5f;
    camera->up.z = -0.8660254f;
}

// Ends the game at 5 catches, picks the winners and leaves.
void etchNCatch_UpdateRules(omObjData *obj) {
    s8 i;
    s32 voice;

    if (omPauseChk() + D_800D6A90_main != 0) {
        return;
    }
    if (etchNCatch_PracticeQuitF == 0 && D_800D530C_main == 1) {
        HuAudFXStopAll();
        if (!(D_800A1906_main & 4)) {
            HuAudSeqFadeOut(30);
        } else {
            HuAudSeqStop();
        }
        MgFlowStateSet(5);
        etchNCatch_PracticeQuitF = 1;
    }
    func_800E1840_minigame();
    switch (MgFlowUpdate()) {
        case 0:
            D_800EB930_minigame = 0x38;
            break;
        case 1:
            break;
        case 2:
            if (etchNCatch_LeftScore >= 5 || (s8)etchNCatch_RightScore >= 5) {
                MgFlowStateSet(3);
            }
            break;
        case 3:
            if (MgFlowTimeGet() == 74.0) {
                if (etchNCatch_LeftScore == (s8)etchNCatch_RightScore) {
                    etchNCatch_FlowData.unk_06 = 4;
                } else {
                    etchNCatch_FlowData.unk_06 = 1;
                    for (i = 0; i < 4; i++) {
                        if (etchNCatch_LeftScore > (s8)etchNCatch_RightScore && GwPlayer[i].group == 0) {
                            if (etchNCatch_FlowData.unk_18[0] == 0xFF) {
                                etchNCatch_FlowData.unk_18[0] = i;
                            } else {
                                etchNCatch_FlowData.unk_18[1] = i;
                            }
                            GwPlayer[i].gameCoin += 10;
                        } else if (etchNCatch_LeftScore < (s8)etchNCatch_RightScore && GwPlayer[i].group == 1) {
                            if (etchNCatch_FlowData.unk_18[0] == 0xFF) {
                                etchNCatch_FlowData.unk_18[0] = i;
                            } else {
                                etchNCatch_FlowData.unk_18[1] = i;
                            }
                            GwPlayer[i].gameCoin += 10;
                        }
                    }
                }
            }
            break;
        case 4:
            if (D_800EB934_minigame != 0) {
                for (i = 0; i < 4; i++) {
                    if (etchNCatch_FlowData.unk_06 == 1) {
                        if (i == etchNCatch_FlowData.unk_18[0] || i == etchNCatch_FlowData.unk_18[1]) {
                            MgPlayerMotionSet(D_800EC598_minigame[i], 13);
                            switch (GwPlayer[i].chr) {
                                case 0:
                                default:
                                    voice = 2;
                                    break;
                                case 1:
                                    voice = 3;
                                    break;
                                case 2:
                                    voice = 7;
                                    break;
                                case 3:
                                    voice = 4;
                                    break;
                                case 4:
                                    voice = 5;
                                    break;
                                case 5:
                                    voice = 6;
                                    break;
                                case 6:
                                    voice = 8;
                                    break;
                                case 7:
                                    voice = 9;
                                    break;
                            }
                            HuAudFXStopAll();
                            CharVoicePlay((voice << 16) | 0x2F);
                        } else {
                            MgPlayerMotionSet(D_800EC598_minigame[i], 14);
                        }
                    } else {
                        MgPlayerMotionSet(D_800EC598_minigame[i], 14);
                    }
                }
            }
            break;
        case 5:
            if (etchNCatch_ExitTimer == 0) {
                WipeCreateOut(0, 20);
                etchNCatch_FreeBuffers();
            } else if (WipeStatGet() == 0 && !(D_800A1906_main & 4)) {
                omOvlReturnEx(1);
            }
            etchNCatch_ExitTimer++;
            break;
    }
    Hu3DCamSetPositionOrientation(0, &gCameraList->pos, &gCameraList->at, &gCameraList->up);
    Hu3DCamUpdateMtx(0);
}

// Loads a player, their drawing tool and ink puffs.
void etchNCatch_InitPlayer(omObjData *obj) {
    EtchNCatchSpots leftSpots = etchNCatch_LeftSpots;
    EtchNCatchSpots leftSwapped = etchNCatch_LeftSpotsSwapped;
    EtchNCatchSpots rightSpots = etchNCatch_RightSpots;
    EtchNCatchSpots rightSwapped = etchNCatch_RightSpotsSwapped;
    EtchNCatchPlayerData *work;
    EtchNCatchPenSetup *pen;
    s8 chr;
    s32 modelFile;
    s32 motionFile;
    s32 i;
    f32 headX;
    f32 headZ;
    u8 mask;

    chr = GwPlayer[etchNCatch_PlayerCount].chr;
    modelFile = D_800A178C_main[chr][0];
    motionFile = D_800A178C_main[chr][1];
    MgShadowTypeSet(1);
    MgPlayerCreate(obj, modelFile, motionFile, (u16)etchNCatch_PlayerCount, 0xAA9, 0xAB9);
    work = obj->data;
    D_800EB784_minigame[work->player].a = -1;
    D_800EB784_minigame[work->player].b = -1;
    work->rot = 0.0f;
    etchNCatch_Pens[etchNCatch_PlayerCount] = (pen = HuMemAllocTag(0x20, 0x7918));
    memset(pen, 0, 0x20);
    etchNCatch_ClearPointList((EtchNCatchPenListView *)pen);
    obj->rot.y = 0.0f;
    obj->rot.x = obj->rot.z = obj->rot.y;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.75f;
    if (etchNCatch_PlayerCount == 0) {
        etchNCatch_SpotSwapRand = (rand8() & 0xFF) * 5U >> 7;
    }
    switch (GwPlayer[work->player].group) {
        case 0:
            if (!(etchNCatch_SpotSwapRand & 1)) {
                obj->trans.x = leftSpots.v[etchNCatch_LeftPlayerCount].x;
                obj->trans.y = leftSpots.v[etchNCatch_LeftPlayerCount].y;
                obj->trans.z = leftSpots.v[etchNCatch_LeftPlayerCount].z;
            } else {
                obj->trans.x = leftSwapped.v[etchNCatch_LeftPlayerCount].x;
                obj->trans.y = leftSwapped.v[etchNCatch_LeftPlayerCount].y;
                obj->trans.z = leftSwapped.v[etchNCatch_LeftPlayerCount].z;
            }
            pen->color = 8;
            pen->teamBits = 3;
            if (etchNCatch_LeftPlayerCount == 0) {
                pen->playerBit = 1;
            } else {
                pen->playerBit = 2;
            }
            MgPlayerHitFlagSet(obj, 0, 2);
            MgPlayerHitFlagSet(obj, 1, 1);
            etchNCatch_LeftPlayerCount++;
            pen->prevY = 0;
            break;
        case 1:
            if (!(etchNCatch_SpotSwapRand & 1)) {
                obj->trans.x = rightSpots.v[etchNCatch_RightPlayerCount].x;
                obj->trans.y = rightSpots.v[etchNCatch_RightPlayerCount].y;
                obj->trans.z = rightSpots.v[etchNCatch_RightPlayerCount].z;
            } else {
                obj->trans.x = rightSwapped.v[etchNCatch_RightPlayerCount].x;
                obj->trans.y = rightSwapped.v[etchNCatch_RightPlayerCount].y;
                obj->trans.z = rightSwapped.v[etchNCatch_RightPlayerCount].z;
            }
            pen->color = 1;
            pen->teamBits = 0xC;
            if (etchNCatch_RightPlayerCount == 0) {
                pen->playerBit = 4;
            } else {
                pen->playerBit = 8;
            }
            MgPlayerHitFlagSet(obj, 0, 1);
            MgPlayerHitFlagSet(obj, 1, 2);
            etchNCatch_RightPlayerCount++;
            pen->prevY = 0;
            break;
        default:
            pen->prevY = 0;
            break;
    }
    pen->prevX = 0;
    pen->unused14 = 0;
    pen->unused18 = 0;
    pen->unused17 = 0;
    pen->unused1C = 0;
    pen->drawSeOnF = 0;
    pen->drawSe = 0;
    obj->func = etchNCatch_UpdatePlayer;
    headX = sindf(work->rot) * 65.0f * 0.75f;
    headZ = cosdf(work->rot) * 65.0f * 0.75f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x - headX, 0.0f, obj->trans.z - headZ);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    //     // model[2] is the pen the player rides: blue for the left team, red for the right
    if (pen->color == 8) {
        obj->model[2] = ModelRead3(0x330000, 0xAB9);
    } else {
        obj->model[2] = ModelRead3(0x330001, 0xAB9);
    }
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DMotionAttrChange(obj->model[2], 2, 1);
    obj->model[3] = ModelRead3(3, 0x89D);
    obj->model[4] = ModelRead3(4, 0x89D);
    for (i = 0; i < 3; i++) {
        if (i == 0 && work->player == 0) {
            etchNCatch_PuffModels[0][0] = ModelRead2(0x330006, 0x28D);
        } else {
            etchNCatch_PuffModels[work->player][i] = Hu3DModelLink(etchNCatch_PuffModels[0][0]);
        }
        Hu3DMotionAttrChange(etchNCatch_PuffModels[work->player][i], 2, 2);
        Hu3DModelColorChangeInit(etchNCatch_PuffModels[work->player][i]);
    }
    MgPlayerRadiusSet(obj, 46.875f);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0x47), 1, 0);
    MgPlayerMotionRegisterData(obj, 1, HuCharDataIdGet(chr, 0x48), 1, 0);
    MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x2F), 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x36), 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0x26, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionSet(obj, 0);
    etchNCatch_PlayerCount++;
}

#define ETCH_ABS_LT2(a, b) (((a) - (b) >= 0 ? (a) - (b) : (b) - (a)) < 2)

// Moves a player, draws their line and checks for catches.
void etchNCatch_UpdatePlayer(omObjData *obj) {
    EtchNCatchPoint *nodes[32];
    Vec pos;
    f32 screen[2];
    f32 delta[2];
    f32 tipX[4];
    f32 tipZ[4];
    f32 oldX[4];
    f32 oldZ[4];
    s32 buttons;
    EtchNCatchPlayerData *work;
    EtchNCatchPlayerData *other;
    EtchNCatchPoint *node;
    EtchNCatchPoint *newPoint;
    s32 side;
    s32 i;
    s32 j;
    s32 count;
    s32 linked;
    s16 toadX;
    s16 toadY;
    f32 headX;
    f32 headZ;

    if (omPauseChk() + D_800D6A90_main != 0) {
        return;
    }
    if (MgFlowStateGet() == 5) {
        return;
    }
    work = obj->data;
    etchNCatch_CurPen = etchNCatch_Pens[work->player];
    if (MgFlowStateGet() == 0) {
        if (etchNCatch_Droppers[0]->work[0] != 3) {
            Hu3DModelScaleSet(obj->model[1], 0.0f, 0.0f, 0.0f);
        } else {
            obj->trans.y -= etchNCatch_FallSpeed + 5.0f;
            if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
            } else if (work->player == 0) {
                etchNCatch_FallSpeed += 5.0f;
                etchNCatch_ShadowScale += 0.05f;
                if (etchNCatch_ShadowScale > 0.75f) {
                    etchNCatch_ShadowScale = 0.75f;
                }
            }
            MgPlayerMain(obj);
            Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
            etchNCatch_SetPlayerScale(obj, 0.75f);
            headX = sindf(work->rot) * 65.0f * 0.75f;
            headZ = cosdf(work->rot) * 65.0f * 0.75f;
            Hu3DModelPosSet(obj->model[1], obj->trans.x - headX, 0.0f, obj->trans.z - headZ);
            Hu3DModelScaleSet(obj->model[1], etchNCatch_ShadowScale, obj->scale.y, etchNCatch_ShadowScale);
        }
        return;
    }
    buttons = D_800D5558_main[work->pad];
    D_800D5558_main[work->pad] = 0;
    side = 1;
    if (obj->trans.x < 0.0f) {
        side = 0;
    }
    if (etchNCatch_Critters[side]->work[0] >= 6 || etchNCatch_Droppers[side]->work[0] != 3) {
        D_800CBB6E_main[work->pad] = 0;
        D_800D20A1_main[work->pad] = 0;
    }
    if (GwPlayer[work->player].stat & 1) {
        etchNCatch_UpdateCom(obj);
    }
    work->speed *= 0.9f;
    etchNCatch_LimitTurn(work);
    for (i = 0; i < 4; i++) {
        oldX[i] = D_800EC598_minigame[i]->trans.x;
        oldZ[i] = D_800EC598_minigame[i]->trans.z;
        other = D_800EC598_minigame[i]->data;
        tipX[i] = sindf(other->rot) * 46.875f;
        tipZ[i] = cosdf(other->rot) * 46.875f;
        D_800EC598_minigame[i]->trans.x -= tipX[i];
        D_800EC598_minigame[i]->trans.z -= tipZ[i];
    }
    MgPlayerMain(obj);
    for (i = 0; i < 4; i++) {
        D_800EC598_minigame[i]->trans.x += tipX[i];
        D_800EC598_minigame[i]->trans.z += tipZ[i];
    }
    headX = sindf(work->rot) * 65.0f * 0.75f;
    headZ = cosdf(work->rot) * 65.0f * 0.75f;
    switch (MgFlowStateGet()) {
        case 3:
            if (MgFlowTimeGet() == 0) {
                MgPlayerRadiusSet(obj, 60.0f);
                obj->trans.x -= headX;
                obj->trans.z -= headZ;
            }
            if (work->rot == 0.0f) {
                Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
            } else {
                Hu3DModelPosSet(obj->model[1], obj->trans.x - headX, 0.0f, obj->trans.z - headZ);
            }
            break;
        case 4:
        case 5:
            Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
            break;
        default:
            Hu3DModelPosSet(obj->model[1], obj->trans.x - headX, 0.0f, obj->trans.z - headZ);
            break;
    }
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[2], obj->rot.x, work->rot, obj->rot.z);
    if (MgPlayerStateGet(obj) == 2) {
        Hu3DMotionAttrChange(obj->model[2], 2, 1);
    } else {
        Hu3DMotionAttrChange(obj->model[2], 2, 2);
    }
    switch (MgFlowStateGet()) {
        case 0:
        case 1:
        case 5:
            etchNCatch_SetPlayerScale(obj, 0.75f);
            return;
        case 3:
            if (MgFlowTimeGet() == 0) {
                Hu3DModelAttrChange(obj->model[2], 4, 4);
                MgPlayerMotionSet(obj, 0x26);
            }
            work->rot = etchNCatch_WrapAngle(work->rot);
            if (work->rot < 0.0f) {
                work->rot += 360.0f;
            } else if (work->rot > 360.0f) {
                work->rot -= 360.0f;
            }
            if (work->rot > 10.0f && work->rot < 180.0f) {
                work->rot -= 10.0f;
            } else if (work->rot >= 180.0f && work->rot < 350.0f) {
                work->rot += 10.0f;
            } else {
                work->rot = 0.0f;
            }
            etchNCatch_SetPlayerScale(obj, 0.75f);
            break;
    }
    pos.x = obj->trans.x;
    pos.y = obj->trans.y;
    pos.z = obj->trans.z;
    Hu3DCam3DToViewport(0, &pos, screen);
    if (etchNCatch_CurPen->prevX != etchNCatch_CurPen->x || etchNCatch_CurPen->prevY != etchNCatch_CurPen->y) {
        etchNCatch_CurPen->prevX = etchNCatch_CurPen->x;
        etchNCatch_CurPen->prevY = etchNCatch_CurPen->y;
    }
    etchNCatch_CurPen->x = screen[0];
    etchNCatch_CurPen->y = screen[1];
    if (MgFlowStateGet() == 2) {
        if (etchNCatch_CurPen->drawSeOnF == 0 && (work->flags & 4) && HmfModelData[obj->model[0]].unk40 == 0.0f) {
            etchNCatch_CurPen->drawSe = CharFXPlayPlayer(0x37F, work->player);
            if (etchNCatch_CurPen->color == 8) {
                HuAudFXPanSet(etchNCatch_CurPen->drawSe, 0x20);
            } else {
                HuAudFXPanSet(etchNCatch_CurPen->drawSe, 0x5F);
            }
            etchNCatch_CurPen->drawSeOnF = 1;
        } else if (etchNCatch_CurPen->drawSeOnF == 1 && work->speed == D_800EB770_minigame) {
            HuAudFXStop(etchNCatch_CurPen->drawSe);
            etchNCatch_CurPen->drawSeOnF = 0;
        }
    } else if (MgFlowStateGet() == 3) {
        HuAudFXStop(etchNCatch_CurPen->drawSe);
        etchNCatch_CurPen->drawSeOnF = 0;
    }
    if (MgFlowStateGet() == 2 && etchNCatch_CurPen->prevX != 0 && etchNCatch_CurPen->prevY != 0 && (etchNCatch_CurPen->prevX != etchNCatch_CurPen->x || etchNCatch_CurPen->prevY != etchNCatch_CurPen->y)) {
        do {
            newPoint = etchNCatch_FindFreePoint(work->player);
            memset(newPoint, 0, sizeof(EtchNCatchPoint));
            newPoint->active = 1;
            newPoint->life = 0x6A;
            newPoint->x = etchNCatch_CurPen->prevX;
            newPoint->y = etchNCatch_CurPen->prevY;
            newPoint->player = work->player;
            newPoint->pixelPrev = NULL;
            newPoint->pixelNext = NULL;
            newPoint->next = NULL;
            newPoint->prev = NULL;
            etchNCatch_AddPoint((EtchNCatchPointList *)&etchNCatch_CurPen->points, newPoint);
            newPoint->puffAge = 0;
            newPoint->puffScale = 1.0f;
            switch (rand8() >> 6) {
                case 0:
                    newPoint->puffPos.x = obj->trans.x + 10.0f;
                    newPoint->puffPos.z = obj->trans.z + 10.0f;
                    break;
                case 1:
                    newPoint->puffPos.x = obj->trans.x - 10.0f;
                    newPoint->puffPos.z = obj->trans.z - 10.0f;
                    break;
                case 2:
                    newPoint->puffPos.x = obj->trans.x + 10.0f;
                    newPoint->puffPos.z = obj->trans.z - 10.0f;
                    break;
                default:
                    newPoint->puffPos.x = obj->trans.x - 10.0f;
                    newPoint->puffPos.z = obj->trans.z + 10.0f;
                    break;
            }
            newPoint->puffPos.y = obj->trans.y;
            if (etchNCatch_ReadPixel(etchNCatch_CurPen->prevX, etchNCatch_CurPen->prevY) == etchNCatch_CurPen->color) {
                linked = 0;
                for (i = 0; i < 4; i++) {
                    if (linked == 1) {
                        break;
                    }
                    for (node = etchNCatch_Pens[i]->points; node != NULL; node = node->next) {
                        if (newPoint != node && node->x == newPoint->x && node->y == newPoint->y) {
                            while (node->pixelNext != NULL) {
                                node = node->pixelNext;
                            }
                            linked = 1;
                            node->pixelNext = newPoint;
                            newPoint->pixelPrev = node;
                            break;
                        }
                    }
                }
            }
            newPoint->mask |= etchNCatch_CurPen->playerBit;
            etchNCatch_PaintPixel(etchNCatch_CurPen->prevX, etchNCatch_CurPen->prevY,
                                       etchNCatch_CurPen->color);
            newPoint->color = etchNCatch_CurPen->color;
            etchNCatch_LineMasks[etchNCatch_CurPen->y / 2][etchNCatch_CurPen->x / 2] |= etchNCatch_CurPen->playerBit;
            if ((D_800CBB6E_main[work->pad] != 0 || D_800D20A1_main[work->pad] != 0) && etchNCatch_TouchesLine(etchNCatch_CurPen) != 0) {
                if (obj->trans.x < 0.0f) {
                    etchNCatch_LeftCheckF = 1;
                } else {
                    etchNCatch_RightCheckF = 1;
                }
            }
            etchNCatch_GetDirection(delta, etchNCatch_CurPen->prevX, etchNCatch_CurPen->prevY,
                                       etchNCatch_CurPen->x, etchNCatch_CurPen->y);
            if (delta[0] <= -0.5f) {
                etchNCatch_CurPen->prevX--;
            } else if (delta[0] >= 0.5f) {
                etchNCatch_CurPen->prevX++;
            }
            if (delta[1] <= -0.5f) {
                etchNCatch_CurPen->prevY--;
            } else if (delta[1] >= 0.5f) {
                etchNCatch_CurPen->prevY++;
            }
        } while (etchNCatch_CurPen->prevX != etchNCatch_CurPen->x || etchNCatch_CurPen->prevY != etchNCatch_CurPen->y);
    }
    if (work->player == 3) {
        if (etchNCatch_CheckSide == 0 && etchNCatch_LeftCheckF != 0 && etchNCatch_Droppers[0]->work[0] == 3 && etchNCatch_Critters[0]->work[0] < 5) {
            etchNCatch_Critters[0]->work[1] = etchNCatch_IsCritterCaught(etchNCatch_CritterPixels[0].x, etchNCatch_CritterPixels[0].y);
            if (etchNCatch_Critters[0]->work[1] != 0) {
                etchNCatch_Critters[0]->work[0] = 5;
                for (i = 0; i < 4; i++) {
                    if (etchNCatch_Pens[i]->teamBits == 3) {
                        other = D_800EC598_minigame[i]->data;
                        omVibrate(other->player, 2, 3, 10);
                    }
                }
            }
            etchNCatch_LeftCheckF = 0;
        } else if (etchNCatch_CheckSide != 0 && etchNCatch_RightCheckF != 0 && etchNCatch_Droppers[1]->work[0] == 3 && etchNCatch_Critters[1]->work[0] < 5) {
            etchNCatch_Critters[1]->work[1] = etchNCatch_IsCritterCaught(etchNCatch_CritterPixels[1].x, etchNCatch_CritterPixels[1].y);
            if (etchNCatch_Critters[1]->work[1] != 0) {
                etchNCatch_Critters[1]->work[0] = 5;
                for (i = 0; i < 4; i++) {
                    if (etchNCatch_Pens[i]->teamBits == 12) {
                        other = D_800EC598_minigame[i]->data;
                        omVibrate(other->player, 2, 3, 10);
                    }
                }
            }
            etchNCatch_RightCheckF = 0;
        }
        etchNCatch_CheckSide ^= 1;
    }
    etchNCatch_SetPlayerScale(obj, 0.75f);
    toadX = etchNCatch_CritterPixels[side].x * 2;
    toadY = etchNCatch_CritterPixels[side].y * 2;
    if (etchNCatch_IsLineAt(toadX, toadY) != 0) {
        for (i = 0; i < 32; i++) {
            nodes[i] = NULL;
        }
        count = 0;
        for (node = etchNCatch_CurPen->points; node != NULL; node = node->next) {
            if (ETCH_ABS_LT2(toadX, node->x) && ETCH_ABS_LT2(toadY, node->y)) {
                nodes[count++] = node;
            }
        }
        for (i = 0; i < count; i++) {
            for (node = nodes[i]; node != NULL; node = node->prev) {
                node->life = 0x11;
            }
        }
    }
    if (work->player == 3) {
        for (j = 0; j < 4; j++) {
            etchNCatch_CurPen = etchNCatch_Pens[j];
            if (etchNCatch_CurPen == NULL) {
                continue;
            }
            for (node = etchNCatch_CurPen->points; node != NULL; node = node->next) {
                if (--node->life < 0x11) {
                    if (node->life == 0x10) {
                        for (i = 0; i < 4; i++) {
                            if (node->pixelNext != NULL) {
                                if (node->pixelNext->color != etchNCatch_Pens[i]->color) {
                                    etchNCatch_LineMasks[node->y / 2][node->x / 2] &= ~etchNCatch_Pens[i]->playerBit;
                                }
                            } else {
                                etchNCatch_LineMasks[node->y / 2][node->x / 2] &= ~etchNCatch_Pens[i]->playerBit;
                            }
                        }
                        etchNCatch_ErasePoint(node, etchNCatch_CurPen->color);
                    } else if (node->life > 0) {
                        if (node->puffModel != -1) {
                            etchNCatch_UpdateInkPuff(node);
                        }
                    } else {
                        Hu3DModelAttrChange(node->puffModel, 4, 4);
                        etchNCatch_RemovePoint(&etchNCatch_CurPen->points, node);
                    }
                }
            }
        }
        D_800D5558_main[work->pad] = buttons;
    }
}

// 1 if a point is outside the team's half of the field.
s32 etchNCatch_IsOutsideArea(f32 x, f32 z, u8 *penBytes) {
    if (penBytes[1] == 3) {
        if (((x < -80.0f) & (x > -450.0f)) && ((z < 300.0f) & (z > -400.0f))) {
            return 0;
        }
        return 1;
    }
    if (((x > 80.0f) & (x < 450.0f)) && ((z < 300.0f) & (z > -400.0f))) {
        return 0;
    }
    return 1;
}
#define ENC_FABS(x) ((x) > 0.0f ? (x) : 0.0f - (x))

// Steers a computer player next to the critter and around it.
void etchNCatch_UpdateCom(omObjData *obj) {
    EtchNCatchPlayerData *work = obj->data;
    EtchNCatchPen *pen = etchNCatch_Pens[work->player];
    omObjData *target;
    f32 circleRadius;
    s32 speed;
    s32 side;
    f32 dx;
    f32 dz;
    f32 dir[2];
    f32 tx;
    f32 tz;
    f32 r;

    if ((u8)MgFlowStateGet() != 2) {
        return;
    }
    switch (GwPlayer[work->player].cpu_difficulty) {
        case 3:
            circleRadius = 200.0f;
            speed = 60;
            break;
        case 2:
            circleRadius = 250.0f;
            speed = 60;
            break;
        default:
        case 1:
            circleRadius = 300.0f;
            speed = 57;
            break;
        case 0:
            circleRadius = 350.0f;
            speed = 54;
            break;
    }
    side = obj->trans.x < 0.0f ? 0 : 1;
    if (etchNCatch_Critters[side]->work[0] >= 6 || etchNCatch_Droppers[side]->work[0] != 3) {
        D_800CBB6E_main[work->pad] = 0;
        D_800D20A1_main[work->pad] = 0;
        return;
    }
    if (obj->trans.x < 0.0f) {
        target = etchNCatch_Critters[0];
    } else {
        target = etchNCatch_RightCritter;
    }
    dx = ENC_FABS(target->trans.x - obj->trans.x);
    dz = ENC_FABS(target->trans.z - obj->trans.z);
    if (HuSqrtf(dx * dx + dz * dz) > 375.0f) {
        etchNCatch_ComStep[work->player] = 0;
    }
    switch (etchNCatch_ComStep[work->player]) {
        case 0:
            if (pen->playerBit == 1 || pen->playerBit == 4) {
                etchNCatch_GetDirection(dir, obj->trans.x, obj->trans.z, target->trans.x, target->trans.z - 75.0f);
            } else {
                etchNCatch_GetDirection(dir, obj->trans.x, obj->trans.z, target->trans.x, target->trans.z + 75.0f);
            }
            D_800CBB6E_main[work->pad] = speed * dir[0];
            D_800D20A1_main[work->pad] = -(speed * dir[1]);
            dx = ENC_FABS(target->trans.x - obj->trans.x);
            if (pen->playerBit == 1 || pen->playerBit == 4) {
                dz = ENC_FABS(target->trans.z - 75.0f - obj->trans.z);
            } else {
                dz = ENC_FABS(target->trans.z + 75.0f - obj->trans.z);
            }
            if (HuSqrtf(dx * dx + dz * dz) < 50.0f) {
                etchNCatch_ComStep[work->player] = 1;
            }
            break;
        case 1:
            if (pen->playerBit == 1 || pen->playerBit == 4) {
                work->rot = etchNCatch_WrapAngle(work->rot);
                if (ENC_FABS(work->rot - 90.0f) < 5.0f) {
                    work->rot = 90.0f;
                    etchNCatch_ComStep[work->player] = 2;
                } else {
                    D_800CBB6E_main[work->pad] = speed / 2;
                    D_800D20A1_main[work->pad] = 0;
                }
            }
            if (pen->playerBit == 2 || pen->playerBit == 8) {
                work->rot = etchNCatch_WrapAngle(work->rot);
                if (ENC_FABS(work->rot - 270.0f) < 5.0f) {
                    work->rot = 270.0f;
                    etchNCatch_ComStep[work->player] = 2;
                } else {
                    D_800CBB6E_main[work->pad] = -speed / 2;
                    D_800D20A1_main[work->pad] = 0;
                }
            }
            break;
        case 2:
            work->rot += 5.0f;
            if (work->rot > 360.0f) {
                work->rot -= 360.0f;
            }
            tx = sindf(work->rot) * (circleRadius + 75.0f) + target->trans.x;
            tz = cosdf(work->rot) * (circleRadius + 75.0f) + target->trans.z;
            etchNCatch_GetDirection(dir, obj->trans.x, obj->trans.z, tx, tz);
            D_800CBB6E_main[work->pad] = speed * dir[0];
            D_800D20A1_main[work->pad] = -(speed * dir[1]);
            break;
    }
    tx = sindf(work->rot) * 65.0f * 0.75f + obj->trans.x;
    tz = cosdf(work->rot) * 65.0f * 0.75f + obj->trans.z;
    if (etchNCatch_IsOutsideArea(tx, tz, pen) != 0) {
        work->rot += 20.0f;
        if (work->rot > 360.0f) {
            work->rot -= 360.0f;
        }
        tx = sindf(work->rot) * 10.0f + obj->trans.x;
        tz = cosdf(work->rot) * 10.0f + obj->trans.z;
        etchNCatch_GetDirection(dir, obj->trans.x, obj->trans.z, tx, tz);
        D_800CBB6E_main[work->pad] = speed * dir[0];
        D_800D20A1_main[work->pad] = -(speed * dir[1]);
    }
}

// Lets the stick direction turn at most 30 degrees a frame.
void etchNCatch_LimitTurn(EtchNCatchPlayerData *work) {
    f32 x;
    f32 y;
    f32 angle;
    f32 diff;
    f32 speed;

    x = D_800CBB6E_main[work->pad];
    y = -D_800D20A1_main[work->pad];
    if ((x < 0.0f ? -x : x) < 8.0f && (y < 0.0f ? -y : y) < 8.0f) {
        angle = work->rot;
    } else {
        angle = atan2df(x, y);
    }
    angle = etchNCatch_WrapAngle(angle);
    work->rot = etchNCatch_WrapAngle(work->rot);
    diff = angle - work->rot;
    if (ENC_FABS(diff) > 30.0f) {
        if (((diff > 0.0f) & (diff < 180.0f)) || ((diff < -180.0f) & (diff > -360.0f))) {
            angle = work->rot + 30.0f;
        } else {
            angle = work->rot - 30.0f;
        }
    } else {
        angle = diff + work->rot;
    }
    angle = etchNCatch_WrapAngle(angle);
    speed = HuSqrtf(x * x + y * y);
    D_800CBB6E_main[work->pad] = sindf(angle) * speed;
    D_800D20A1_main[work->pad] = -cosdf(angle) * speed;
}

// Empties a player's line.
void etchNCatch_ClearPointList(EtchNCatchPenListView *pen) {
    pen->head = NULL;
}

// Returns a free line point from a player's pool.
EtchNCatchPoint *etchNCatch_FindFreePoint(s8 pool) {
    s32 i;
    EtchNCatchPoint *node = etchNCatch_PointPools[pool];

    for (i = 0; i < 256; i++, node++) {
        if (node->active == 0) {
            break;
        }
    }
    return node;
}

// Appends a point to a player's line.
void etchNCatch_AddPoint(EtchNCatchPointList *list, EtchNCatchPoint *node) {
    EtchNCatchPoint *tail = list->head;

    if (tail != NULL) {
        while (tail->next != NULL) {
            tail = tail->next;
        }
        node->next = tail->next;
        node->prev = tail;
        tail->next = node;
        if (node->next != NULL) {
            node->next->prev = node;
        }
    } else {
        node->next = list->head;
        node->prev = NULL;
        list->head = node;
        if (tail != NULL) {
            tail->prev = node;
        }
    }
}

// Removes a point from its line and frees it.
void etchNCatch_RemovePoint(EtchNCatchPoint **head, EtchNCatchPoint *node) {
    if (node->next != NULL) {
        node->next->prev = node->prev;
    }
    if (node->prev != NULL) {
        node->prev->next = node->next;
    } else {
        *head = node->next;
    }
    node->active = 0;
}

// 1 if at least 3 line points are next to the pen.
s32 etchNCatch_TouchesLine(EtchNCatchPen *pen) {
    EtchNCatchPoint *node;
    s32 count;
    s32 i;

    count = 0;
    if (etchNCatch_Pens[0]->points == NULL && etchNCatch_Pens[1]->points == NULL && etchNCatch_Pens[2]->points == NULL && etchNCatch_Pens[3]->points == NULL) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        for (node = etchNCatch_Pens[i]->points; node != NULL; node = node->next) {
            if (node->x == pen->x - 1) {
                count += node->y == pen->y - 1;
                count += node->y == pen->y;
                count += node->y == pen->y + 1;
            }
            if (node->x == pen->x) {
                count += node->y == pen->y - 1;
                count += node->y == pen->y + 1;
            }
            if (node->x == pen->x + 1) {
                count += node->y == pen->y - 1;
                count += node->y == pen->y;
                count += node->y == pen->y + 1;
            }
            if (count >= 3) {
                return 1;
            }
        }
    }
    return 0;
}

// Sets the pixels marked by the fill back to 0.
void etchNCatch_ClearFillMarks(u8 **end, u8 *cell, u8 **cur, s32 count) {
    u8 **list = etchNCatch_FillList;
    s32 n = end - list;
    s32 i;
    u8 *s;

    for (i = 0; i < n; i++) {
        s = *list++;
        if (*s == '!') {
            *s = 0;
        }
    }
}

// Fills from the critter. 1 if closed in by both partners.
s32 etchNCatch_IsCritterCaught(s16 x, s16 y) {
    u8 *cell;
    u8 **end;
    u8 **src;
    u8 **dst;
    u8 **cur;
    u8 **next;
    s32 count;
    s32 i;
    s32 off;
    s32 col;
    s32 row;
    s32 drawnBy = 0;
    s32 value;

    cell = (u8 *)(x * 2 + etchNCatch_Canvas + y * (etchNCatch_CanvasWidth << 1));
    end = etchNCatch_FillList;
    *cell = 0x21;
    src = etchNCatch_FillFronts[0];
    *end = cell;
    *src = cell;
    end++;
    count = 1;
    next = etchNCatch_FillFronts[1];
    dst = next;
    cur = etchNCatch_FillFronts[0];
    src = cur;
    do {
        for (i = 0; i < count; i++) {
            cell = *src++;
            *cell = 0x21;
            off = (s32)cell - etchNCatch_Canvas;
            row = off / 320;
            col = (off % 320) >> 1;
            row >>= 1;
            cell++;
            value = *cell;
            if (value == 0) {
                *cell = 0x21;
                *end = cell;
                *dst = cell;
                end++;
                dst++;
            } else if (value == 0x22) {
                etchNCatch_ClearFillMarks(end, cell, cur, count);
                return 0;
            } else if (!(*cell & 9)) {
                *end = cell;
                end++;
            } else {
                drawnBy |= etchNCatch_LineMasks[row][col + 1];
            }
            cell -= 2;
            value = *cell;
            if (value == 0) {
                *cell = 0x21;
                *end = cell;
                *dst = cell;
                end++;
                dst++;
            } else if (value == 0x22) {
                etchNCatch_ClearFillMarks(end, cell, cur, count);
                return 0;
            } else if (!(*cell & 9)) {
                *end = cell;
                end++;
            } else {
                drawnBy |= etchNCatch_LineMasks[row][col - 1];
            }
            cell += etchNCatch_CanvasWidth + 1;
            value = *cell;
            if (value == 0) {
                *cell = 0x21;
                *end = cell;
                *dst = cell;
                end++;
                dst++;
            } else if (value == 0x22) {
                etchNCatch_ClearFillMarks(end, cell, cur, count);
                return 0;
            } else if (!(*cell & 9)) {
                *end = cell;
                end++;
            } else {
                drawnBy |= etchNCatch_LineMasks[row + 1][col];
            }
            cell -= etchNCatch_CanvasWidth * 2;
            value = *cell;
            if (value == 0) {
                *cell = 0x21;
                *end = cell;
                *dst = cell;
                end++;
                dst++;
            } else if (value == 0x22) {
                etchNCatch_ClearFillMarks(end, cell, cur, count);
                return 0;
            } else if (!(*cell & 9)) {
                *end = cell;
                end++;
            } else {
                drawnBy |= etchNCatch_LineMasks[row - 1][col];
            }
        }
        count = dst - next;
        dst = cur;
        cur = next;
        next = dst;
        src = cur;
    } while (count != 0);
    etchNCatch_ClearFillMarks(end, cell, cur, count);
    return (drawnBy == 3) | (drawnBy == 0xC);
}

// Address of a canvas pixel.
u8 *etchNCatch_GetPixel(s16 x, s16 y) {
    return (etchNCatch_CanvasWidth * y) + etchNCatch_Canvas + x;
}

// Value of a canvas pixel.
u8 etchNCatch_ReadPixel(s16 x, s16 y) {
    u8 *row;
    row = (u8 *)((etchNCatch_CanvasWidth * y) + etchNCatch_Canvas);
    return row[x];
}

// Draws a line pixel with softer pixels around it.
void etchNCatch_PaintPixel(s16 x, s16 y, u8 color) {
    u8 *cell;

    *etchNCatch_GetPixel(x, y) = color;
    cell = etchNCatch_GetPixel(x - 1, y);
    if (*cell != color) {
        *cell = color << 1;
    }
    cell = etchNCatch_GetPixel(x + 1, y);
    if (*cell != color) {
        *cell = color << 1;
    }
    cell = etchNCatch_GetPixel(x, y - 1);
    if (*cell != color) {
        *cell = color << 1;
    }
    cell = etchNCatch_GetPixel(x, y + 1);
    if (*cell != color) {
        *cell = color << 1;
    }
    cell = etchNCatch_GetPixel(x - 1, y - 1);
    if (*cell != color && *cell != color * 2) {
        *cell = color << 2;
    }
    cell = etchNCatch_GetPixel(x - 1, y + 1);
    if (*cell != color && *cell != color * 2) {
        *cell = color << 2;
    }
    cell = etchNCatch_GetPixel(x + 1, y + 1);
    if (*cell != color && *cell != color * 2) {
        *cell = color << 2;
    }
    cell = etchNCatch_GetPixel(x + 1, y - 1);
    if (*cell != color && *cell != color * 2) {
        *cell = color << 2;
    }
}

const EtchNCatchSpots etchNCatch_LeftSpots = { { { -350.0f, 1000.0f, -200.0f }, { -150.0f, 1000.0f, 250.0f } } };

const EtchNCatchSpots etchNCatch_LeftSpotsSwapped = { { { -150.0f, 1000.0f, 250.0f }, { -350.0f, 1000.0f, -200.0f } } };

const EtchNCatchSpots etchNCatch_RightSpots = { { { 150.0f, 1000.0f, -200.0f }, { 350.0f, 1000.0f, 250.0f } } };

const EtchNCatchSpots etchNCatch_RightSpotsSwapped = { { { 350.0f, 1000.0f, 250.0f }, { 150.0f, 1000.0f, -200.0f } } };

// Erases a point's pixel and fixes the soft pixels around.
void etchNCatch_ErasePoint(struct EtchNCatchPoint *node, u8 color) {
    u8 *near[8];
    u8 *cell;
    s32 i;
    s32 x;
    s32 y;

    cell = etchNCatch_GetPixel(node->x, node->y);
    if (node->pixelNext == NULL && node->pixelPrev == NULL) {
        *cell = 0;
    }
    if (node->pixelPrev != NULL && node->pixelNext != NULL) {
        node->pixelPrev->pixelNext = node->pixelNext;
        node->pixelNext->pixelPrev = node->pixelPrev;
    } else if (node->pixelPrev != NULL && node->pixelNext == NULL) {
        node->pixelPrev->pixelNext = NULL;
    } else if (node->pixelPrev == NULL && node->pixelNext != NULL) {
        node->pixelNext->pixelPrev = NULL;
    }
    for (i = 0; i < 8; i++) {
        switch (i) {
            case 0:
                x = node->x;
                y = node->y - 1;
                break;
            case 1:
                x = node->x;
                y = node->y + 1;
                break;
            case 2:
                x = node->x - 1;
                y = node->y;
                break;
            case 3:
                x = node->x + 1;
                y = node->y;
                break;
            case 4:
                x = node->x - 1;
                y = node->y - 1;
                break;
            case 5:
                x = node->x + 1;
                y = node->y + 1;
                break;
            case 6:
                x = node->x - 1;
                y = node->y + 1;
                break;
            default:
                x = node->x + 1;
                y = node->y - 1;
                break;
        }
        cell = etchNCatch_GetPixel(x, y);
        if (node->pixelPrev != NULL || node->pixelNext != NULL) {
            switch (i) {
                case 0:
                case 1:
                case 2:
                case 3:
                    if (*cell != color) {
                        *cell = color << 1;
                    }
                    break;
                case 4:
                case 5:
                case 6:
                case 7:
                    if (*cell != color && *cell != color * 2) {
                        *cell = color << 2;
                    }
                    break;
            }
        }
        near[0] = etchNCatch_GetPixel(x, y + 1);
        near[1] = etchNCatch_GetPixel(x, y - 1);
        near[2] = etchNCatch_GetPixel(x - 1, y);
        near[3] = etchNCatch_GetPixel(x + 1, y);
        near[4] = etchNCatch_GetPixel(x - 1, y - 1);
        near[5] = etchNCatch_GetPixel(x + 1, y + 1);
        near[6] = etchNCatch_GetPixel(x - 1, y + 1);
        near[7] = etchNCatch_GetPixel(x + 1, y - 1);
        if (*near[0] != color && *near[1] != color && *near[2] != color && *near[3] != color && *near[4] != color && *near[5] != color && *near[6] != color && *near[7] != color) {
            *cell = 0;
        } else if (*near[0] == color || *near[1] == color || *near[2] == color || *near[3] == color) {
            if (*cell != color) {
                *cell = color << 1;
            }
        } else if (*near[4] == color || *near[5] == color || *near[6] == color || *near[7] == color) {
            if (*cell != color && *cell != color * 2) {
                *cell = color << 2;
            }
        }
    }
}

// Sparkle rising from a line that is about to fade.
void etchNCatch_UpdateInkPuff(EtchNCatchPoint *node) {
    if (node->puffAge == 0) {
        if (etchNCatch_PuffCounter[(u8)node->player] == 0) {
            if (etchNCatch_PuffUsedF[(u8)node->player][0] == 0) {
                node->puffModel = etchNCatch_PuffModels[(u8)node->player][0];
                node->puffSlot = 0;
                etchNCatch_PuffUsedF[(u8)node->player][0] = 1;
            } else if (etchNCatch_PuffUsedF[(u8)node->player][1] == 0) {
                node->puffModel = etchNCatch_PuffModels[(u8)node->player][1];
                node->puffSlot = 1;
                etchNCatch_PuffUsedF[(u8)node->player][1] = 1;
            } else if (etchNCatch_PuffUsedF[(u8)node->player][2] == 0) {
                node->puffModel = etchNCatch_PuffModels[(u8)node->player][2];
                node->puffSlot = 2;
                etchNCatch_PuffUsedF[(u8)node->player][2] = 1;
            } else {
                node->puffModel = -1;
                node->puffSlot = -1;
            }
        } else {
            node->puffModel = -1;
            node->puffSlot = -1;
        }
        etchNCatch_PuffCounter[(u8)node->player]++;
        if (etchNCatch_PuffCounter[(u8)node->player] >= 9) {
            etchNCatch_PuffCounter[(u8)node->player] = 0;
        }
    }
    if (node->puffModel != -1) {
        node->puffAge++;
        node->puffScale += 0.05f;
        if (node->puffScale > 1.5f) {
            node->puffScale = 1.5f;
        }
        Hu3DModelScaleSet(node->puffModel, node->puffScale, node->puffScale, node->puffScale);
        Hu3DModelPosSet(node->puffModel, node->puffPos.x, node->puffPos.y, node->puffPos.z);
        node->puffPos.y += 5.0f;
        if (node->puffAge >= 15) {
            Hu3DModelAttrChange(node->puffModel, 4, 4);
            etchNCatch_PuffUsedF[(u8)node->player][node->puffSlot] = 0;
        } else {
            Hu3DModelTPLvlSet(node->puffModel, ~(node->puffAge * 16));
            Hu3DModelAttrChange(node->puffModel, 4, 0);
        }
    }
}

// Loads a critter, its ground marker and burst models.
void etchNCatch_InitCritter(omObjData *obj) {
    EtchNCatchCritterData *work;
    //     // 0xA0000 is Toad
    s32 file = 0xA0000;
    s32 i;

    if (etchNCatch_CritterCount == 0) {
        etchNCatch_CritterModel = obj->model[0] = ModelRead3(file, 0x8BD);
    } else {
        obj->model[0] = Hu3DModelLink(etchNCatch_CritterModel);
    }
    Hu3DModelAttrChange(obj->model[0], 4, 0);
    obj->data = HuMemAllocTag(sizeof(EtchNCatchCritterData), 0x7918);
    memset(obj->data, 0, sizeof(EtchNCatchCritterData));
    work = obj->data;
    work->unkE8 = HuMemAllocTag(obj->mtncnt * 12, 0x7918);
    work->unk5A = obj->model[0];
    work->unk5B = 0;
    work->side = etchNCatch_CritterCount % 2;
    work->riseSpeed = 0.0f;
    MotionRead(obj, 2, file | 8);
    MotionRead(obj, 3, file);
    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[2]].unk02, 0, 1, 2);
    switch (work->side) {
        case 0:
            obj->trans.x = etchNCatch_DropSpots[0].x;
            break;
        case 1:
            obj->trans.x = -etchNCatch_DropSpots[0].x;
            break;
    }
    obj->trans.y = etchNCatch_DropSpots[0].y;
    obj->trans.z = etchNCatch_DropSpots[0].z;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->work[0] = 10;
    obj->work[1] = 0;
    work->timer = 0;
    work->scale = 0.5f;
    work->angle = work->baseAngle = 0.0f;
    work->swingDir = 0;
    if (etchNCatch_CritterCount == 0) {
        etchNCatch_ShadowModel = obj->model[6] = ModelRead3(9, 0x8BD);
    } else {
        obj->model[6] = Hu3DModelLink(etchNCatch_ShadowModel);
    }
    Hu3DModelPosSet(obj->model[6], obj->trans.x, 0.0f, obj->trans.z);
    for (i = 0; i < 5; i++) {
        if (i == 0) {
            obj->model[1] = ModelRead3(0x330006, 0x8AD);
        } else {
            obj->model[i + 1] = Hu3DModelLink(obj->model[1]);
        }
        Hu3DMotionAttrChange(obj->model[i + 1], 2, 2);
        Hu3DModelColorChangeInit(obj->model[i + 1]);
        work->burstDist = 0.0f;
        work->burstDirs[i].y = 1.0f;
    }
    work->burstDirs[0].x = 0.8660254f;
    work->burstDirs[0].z = -0.5f;
    work->burstDirs[1].x = 0.8660254f;
    work->burstDirs[1].z = 0.5f;
    work->burstDirs[2].x = 0.0f;
    work->burstDirs[2].z = 1.0f;
    work->burstDirs[3].x = -0.8660254f;
    work->burstDirs[3].z = 0.5f;
    work->burstDirs[4].x = -0.8660254f;
    work->burstDirs[4].z = -0.5f;
    etchNCatch_MarkerSprites[work->side] = InitEspriteSlot(espFileLoad(0x330005), 0, 1);
    espAttrSet(etchNCatch_MarkerSprites[work->side], 0x5000);
    espPosSet(etchNCatch_MarkerSprites[work->side], 0, 0);
    espScaleSet(etchNCatch_MarkerSprites[work->side], 0.5f, 0.5f);
    espTPLvlSet(etchNCatch_MarkerSprites[work->side], 0xCC);
    espDispOff(etchNCatch_MarkerSprites[work->side]);
    obj->func = etchNCatch_UpdateCritter;
    etchNCatch_CritterCount++;
}

// The critter: looks around, walks, and flies off when caught.
void etchNCatch_UpdateCritter(omObjData *obj) {
    f32 screen[2];
    Vec pos;
    f32 angles[8] = { 1.0f, 46.0f, 91.0f, 136.0f, 181.0f, 226.0f, 271.0f, 316.0f };
    EtchNCatchCritterData *critter;
    f32 x;
    f32 z;
    s32 i;

    critter = obj->data;
    pos.x = obj->trans.x;
    pos.y = 0.0f;
    pos.z = obj->trans.z;
    Hu3DCam3DToViewport(0, &pos, screen);
    etchNCatch_CritterPixels[critter->side].x = screen[0] / 2.0f;
    etchNCatch_CritterPixels[critter->side].y = screen[1] / 2.0f;
    switch (obj->work[0]) {
        case 0:
            obj->trans.x = etchNCatch_Droppers[critter->side]->trans.x;
            obj->trans.y = 0.0f;
            obj->trans.z = etchNCatch_Droppers[critter->side]->trans.z;
            pos.x = obj->trans.x;
            pos.y = 0.0f;
            pos.z = obj->trans.z;
            Hu3DCam3DToViewport(0, &pos, screen);
            espPosSet(etchNCatch_MarkerSprites[critter->side], screen[0], screen[1]);
            critter->scale = 0.5f;
            espScaleSet(etchNCatch_MarkerSprites[critter->side], 0.5f, 0.5f);
            critter->angle = critter->baseAngle = 0.0f;
            espZRotSet(etchNCatch_MarkerSprites[critter->side], 0.0f);
            espDispOn(etchNCatch_MarkerSprites[critter->side]);
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            Hu3DModelAttrChange(obj->model[6], 4, 4);
            for (i = 0; i < 5; i++) {
                Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
            }
            critter->timer = 0;
            obj->work[0] = 1;
            break;
        case 5:
            critter->riseSpeed += 2.0f;
            obj->trans.y += critter->riseSpeed + 5.0f;
            Hu3DModelPosSet(obj->model[0], obj->trans.x, 0.0f, obj->trans.z);
            Hu3DModelPosSet(obj->model[6], obj->trans.x, 0.0f, obj->trans.z);
            if (etchNCatch_CaughtStep[critter->side] == 0) {
                if (critter->side == 0) {
                    HuAudFXPanSet(HuAudFXPlay(0x37D), 0x20);
                } else {
                    HuAudFXPanSet(HuAudFXPlay(0x37E), 0x5F);
                }
                critter->scale = 1.0f;
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[2]].unk02, 0, 1, 2);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                critter->timer = 0;
                critter->burstDist = 0;
                etchNCatch_CaughtStep[critter->side] = 1;
            } else {
                espDispOff(etchNCatch_MarkerSprites[critter->side]);
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                Hu3DModelAttrChange(obj->model[6], 4, 0);
                for (i = 0; i < 5; i++) {
                    Hu3DMotionTimeSet(obj->model[i + 1], 0.0f);
                }
                etchNCatch_UpdateBurst(obj);
                if (critter->side == 0) {
                    etchNCatch_LeftScore++;
                } else {
                    etchNCatch_RightScore++;
                }
                etchNCatch_CaughtStep[critter->side] = 0;
                critter->timer = 0;
                obj->work[0] = 6;
            }
            break;
        case 6:
            if (critter->timer < 10) {
                etchNCatch_UpdateBurst(obj);
            } else {
                for (i = 0; i < 5; i++) {
                    Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
                }
            }
            if (critter->timer >= D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 / 2.0f - 2.0f) {
                Hu3DMotionAttrChange(obj->model[0], 2, 1);
                obj->work[0] = 8;
                critter->timer = 0;
            } else {
                critter->riseSpeed += 2.0f;
                obj->trans.y += critter->riseSpeed + 5.0f;
                critter->timer++;
            }
            break;
        case 8:
            critter->riseSpeed += 2.0f;
            obj->trans.y += critter->riseSpeed + 5.0f;
            for (i = 0; i < 5; i++) {
                Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
            }
            obj->work[0] = 9;
            etchNCatch_Droppers[critter->side]->work[0] = 0;
            break;
        case 9:
            for (i = 0; i < 5; i++) {
                Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
            }
            critter->timer++;
            obj->trans.y += critter->riseSpeed + 5.0f;
            if (obj->trans.y > 800.0f && critter->scale == 0.0f) {
                critter->riseSpeed = 0.0f;
                critter->timer = 0;
                obj->work[0] = 10;
            } else {
                critter->riseSpeed += 2.0f;
                critter->scale -= 0.05f;
                if (critter->scale < 0.0f) {
                    critter->scale = 0.0f;
                }
            }
            Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
            Hu3DModelScaleSet(obj->model[6], critter->scale, critter->scale, critter->scale);
            break;
        case 10:
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            Hu3DModelAttrChange(obj->model[6], 4, 4);
            critter->scale = 1.0f;
            Hu3DModelScaleSet(obj->model[6], 1.0f, 1.0f, 1.0f);
            break;
        default:
            if (MgFlowStateGet() == 0) {
                break;
            }
            switch (obj->work[0]) {
                case 1:
                    if (critter->timer > 120) {
                        critter->timer = 0;
                        obj->work[0] = 2;
                        break;
                    }
                    if (critter->timer == 0) {
                        critter->baseAngle = critter->angle;
                    }
                    etchNCatch_SwingMarker(critter);
                    critter->timer++;
                    break;
                case 2:
                    if (critter->timer > 16) {
                        critter->timer = 0;
                        critter->scale = 0.5f;
                        espScaleSet(etchNCatch_MarkerSprites[critter->side], 0.5f, 0.5f);
                        obj->work[0] = 3;
                    } else {
                        critter->timer++;
                        etchNCatch_PulseMarker(critter);
                    }
                    break;
                case 3:
                    if (critter->timer == 0) {
                        while (1) {
                            critter->targetAngle = angles[(rand8() >> 5) & 7];
                            x = obj->trans.x - sindf(critter->targetAngle) * 100.0f;
                            z = obj->trans.z - cosdf(critter->targetAngle) * 100.0f;
                            if ((z > -300.0f) & (z < 200.0f)) {
                                if (critter->side == 0) {
                                    if ((x < -180.0f) & (x > -350.0f)) {
                                        break;
                                    }
                                } else {
                                    if ((x > 180.0f) & (x < 350.0f)) {
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    critter->timer++;
                    if (critter->targetAngle == critter->angle) {
                        critter->timer = 0;
                        obj->work[0] = 4;
                    } else {
                        etchNCatch_TurnMarker(critter);
                    }
                    break;
                case 4:
                    obj->trans.x -= sindf(critter->angle) * 3.0f;
                    obj->trans.z -= cosdf(critter->angle) * 3.0f;
                    pos.x = obj->trans.x;
                    pos.y = 0.0f;
                    pos.z = obj->trans.z;
                    Hu3DCam3DToViewport(0, &pos, screen);
                    espPosSet(etchNCatch_MarkerSprites[critter->side], screen[0], screen[1]);
                    etchNCatch_CritterPixels[critter->side].x = screen[0] / 2.0f;
                    etchNCatch_CritterPixels[critter->side].y = screen[1] / 2.0f;
                    if (critter->timer % 10 == 0) {
                        sindf(critter->angle);
                        cosdf(critter->angle);
                    }
                    if (obj->trans.z < -300.0f || obj->trans.z > 200.0f) {
                        critter->timer = 0;
                        obj->work[0] = 1;
                    } else if (critter->side == 0) {
                        if (obj->trans.x > -180.0f || obj->trans.x < -350.0f) {
                            critter->timer = 0;
                            obj->work[0] = 1;
                        }
                    } else if (obj->trans.x < 180.0f || obj->trans.x > 350.0f) {
                        critter->timer = 0;
                        obj->work[0] = 1;
                    }
                    if (critter->timer > 60) {
                        critter->timer = 0;
                        obj->work[0] = 1;
                        break;
                    }
                    if (critter->timer == 0) {
                        critter->baseAngle = critter->angle;
                    }
                    etchNCatch_SwingMarker(critter);
                    critter->timer++;
                    break;
            }
            break;
    }
}

// Spreads out the five burst models.
void etchNCatch_UpdateBurst(omObjData *obj) {
    EtchNCatchCritterData *work = obj->data;
    s32 i;

    work->burstDist += 7.0f;
    for (i = 0; i < 5; i++) {
        Hu3DModelPosSet(obj->model[i + 1], work->burstDirs[i].x * work->burstDist * 1.5f + obj->trans.x, work->burstDirs[i].y * work->burstDist + obj->trans.y, work->burstDirs[i].z * work->burstDist * 1.5f + obj->trans.z);
        Hu3DModelTPLvlSet(obj->model[i + 1], 255.0f - work->burstDist * 8.0f);
        Hu3DModelScaleSet(obj->model[i + 1], 3.0f, 3.0f, 3.0f);
        Hu3DModelRotSet(obj->model[i + 1], 0.0f, 90.0f, 0.0f);
        Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
    }
}

// Swings the marker 30 degrees to each side.
void etchNCatch_SwingMarker(EtchNCatchCritterData *work) {
    f32 diff;

    if (work->swingDir == 0) {
        work->angle += 2.0f;
        diff = work->angle - work->baseAngle;
        if ((diff > 0.0f ? diff : 0.0f - (work->angle - work->baseAngle)) >= 30.0f) {
            work->swingDir = 1;
        }
    } else {
        work->angle -= 2.0f;
        diff = work->angle - work->baseAngle;
        if ((diff > 0.0f ? diff : 0.0f - (work->angle - work->baseAngle)) >= 30.0f) {
            work->swingDir = 0;
        }
    }
    espZRotSet(etchNCatch_MarkerSprites[work->side], work->angle);
}

// Changes the marker's size before a turn.
void etchNCatch_PulseMarker(EtchNCatchCritterData *work) {
    if (work->timer < 16) {
        work->scale -= 0.01f;
    } else if (work->timer < 8) {
        work->scale += 0.01f;
    } else if (work->timer < 10) {
        work->scale -= 0.01;
    } else {
        work->scale += 0.01;
    }
    espScaleSet(etchNCatch_MarkerSprites[work->side], work->scale, work->scale);
}

// Turns the marker 5 degrees a frame to the new direction.
void etchNCatch_TurnMarker(EtchNCatchCritterData *work) {
    f32 diff;

    work->angle = etchNCatch_WrapAngle(work->angle);
    diff = work->targetAngle - work->angle;
    if ((diff > 0.0f ? diff : 0.0f - diff) > 5.0f) {
        if ((diff > 0.0f && diff < 180.0f) || (diff < -180.0f && diff > -360.0f)) {
            work->angle += 5.0f;
        } else {
            work->angle -= 5.0f;
        }
    } else {
        work->angle += diff;
    }
    work->angle = etchNCatch_WrapAngle(work->angle);
    espZRotSet(etchNCatch_MarkerSprites[work->side], work->angle);
}

// 1 if a line is on a pixel or on 3 of its neighbors.
s32 etchNCatch_IsLineAt(s16 x, s16 y) {
    s32 count = 0;

    if (etchNCatch_ReadPixel(x, y)) {
        return 1;
    }
    if (etchNCatch_ReadPixel(x - 1, y)) {
        count++;
    }
    if (etchNCatch_ReadPixel(x + 1, y)) {
        count++;
    }
    if (etchNCatch_ReadPixel(x, y - 1)) {
        count++;
    }
    if (etchNCatch_ReadPixel(x, y + 1)) {
        count++;
    }
    if (count >= 3) {
        return 1;
    }
    return 0;
}

// Loads a dropper above the field.
void etchNCatch_InitDropper(omObjData *obj) {
    EtchNCatchDropperInit *work;

    obj->data = HuMemAllocTag(sizeof(EtchNCatchDropperInit), 0x7918);
    memset(obj->data, 0, sizeof(EtchNCatchDropperInit));
    work = obj->data;
    work->startedF = 0;
    work->side = etchNCatch_DropperCount;
    work->scale = 0;
    work->speed = 0;
    work->shakeCount = 0;
    obj->work[0] = 0;
    switch (work->side) {
        case 0:
            obj->trans.x = etchNCatch_DropSpots[0].x;
            break;
        case 1:
            obj->trans.x = -etchNCatch_DropSpots[0].x;
            break;
    }
    obj->trans.y = 800.0f;
    obj->trans.z = etchNCatch_DropSpots[0].z;
    //     // model[0] is the stamp, model[1] the smoke ring of its landing
    obj->model[0] = ModelRead3(0x330002, 0x8B9);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->model[1] = ModelRead3(0x330008, 0x89D);
    obj->model[2] = ModelRead3(9, 0x8B9);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    obj->func = etchNCatch_UpdateDropper;
    etchNCatch_DropperCount++;
}

// Drops onto a free spot, releases the critter and rises.
void etchNCatch_UpdateDropper(omObjData *obj) {
    omObjData *partner0 = NULL;
    omObjData *partner1 = NULL;
    EtchNCatchDropperData *data = obj->data;
    s32 i;
    u8 spotNo;
    s16 handle;

    switch (obj->work[0]) {
        case 0:
            if (data->startedF != 0 && data->speed == 0.0f) {
                for (i = 0; i < 4; i++) {
                    if (data->side == 0 && etchNCatch_Pens[i]->teamBits == 3) {
                        if (partner0 == NULL) {
                            partner0 = D_800EC598_minigame[i];
                        } else {
                            partner1 = D_800EC598_minigame[i];
                        }
                    } else if (data->side == 1 && etchNCatch_Pens[i]->teamBits == 12) {
                        if (partner0 == NULL) {
                            partner0 = D_800EC598_minigame[i];
                        } else {
                            partner1 = D_800EC598_minigame[i];
                        }
                    }
                }
                spotNo = (rand8() * 3) >> 8;
                switch (data->side) {
                    case 0:
                        obj->trans.x = etchNCatch_DropSpots[spotNo].x;
                        break;
                    case 1:
                        obj->trans.x = -etchNCatch_DropSpots[spotNo].x;
                        break;
                }
                obj->trans.z = etchNCatch_DropSpots[spotNo].z;
                if (ENC_FABS(partner0->trans.x - obj->trans.x) < 75.0f && ENC_FABS(partner0->trans.z - obj->trans.z) < 75.0f) {
                    return;
                }
                if (ENC_FABS(partner1->trans.x - obj->trans.x) < 75.0f && ENC_FABS(partner1->trans.z - obj->trans.z) < 75.0f) {
                    return;
                }
            } else if (data->startedF == 0) {
                data->startedF = 1;
            }
            obj->trans.y -= data->speed + 5.0f;
            if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
                data->speed = 0.0f;
                obj->work[0] = 1;
            } else {
                data->speed += 5.0f;
                data->scale += 0.1f;
                if (data->scale > 1.5f) {
                    data->scale = 1.5f;
                }
                if (data->speed == 45.0f) {
                    Hu3DModelScaleSet(obj->model[1], 3.6f, 3.6f, 3.6f);
                    MgPlayerEffectPlay(obj, 1, obj->trans.x, 0.0f, obj->trans.z, 0.0f, 0.0f);
                } else if (data->speed == 50.0f) {
                    if (data->side == 0) {
                        handle = HuAudFXPlay(0x37B);
                        HuAudFXPanSet(handle, 0x20);
                        if (etchNCatch_LeftScore == 0) {
                            HuAudFXVolSet(handle, 0x66);
                        } else {
                            HuAudFXVolSet(handle, 0x7F);
                        }
                    } else {
                        HuAudFXPanSet(HuAudFXPlay(0x37C), 0x5F);
                    }
                }
            }
            Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
            Hu3DModelPosSet(obj->model[2], obj->trans.x, 0.0f, obj->trans.z);
            Hu3DModelScaleSet(obj->model[2], data->scale, data->scale, data->scale);
            Hu3DModelAttrChange(obj->model[2], 4, 0);
            break;
        case 1:
            if (etchNCatch_Critters[data->side]->work[0] == 10) {
                if (data->shakeCount >= 5) {
                    data->shakeCount = 0;
                    etchNCatch_Critters[data->side]->work[0] = 0;
                    obj->work[0] = 2;
                } else {
                    if (data->shakeCount == 0) {
                        if (data->side == 0) {
                            for (i = 0; i < 4; i++) {
                                if (etchNCatch_Pens[i]->teamBits == 3) {
                                    handle = ((EtchNCatchPlayerData *)D_800EC598_minigame[i]->data)->player;
                                    omVibrate(handle, 10, 0, 10);
                                }
                            }
                        } else {
                            for (i = 0; i < 4; i++) {
                                if (etchNCatch_Pens[i]->teamBits == 12) {
                                    handle = ((EtchNCatchPlayerData *)D_800EC598_minigame[i]->data)->player;
                                    omVibrate(handle, 10, 0, 10);
                                }
                            }
                        }
                    }
                    data->shakeCount++;
                }
            }
            break;
        case 2:
            obj->trans.y += data->speed + 5.0f;
            if (obj->trans.y > 800.0f && data->scale == 0.0f) {
                obj->trans.y = 800.0f;
                data->speed = 0.0f;
                obj->work[0] = 3;
            } else {
                data->speed += 5.0f;
                data->scale -= 0.1f;
                if (data->scale < 0.0f) {
                    data->scale = 0.0f;
                }
            }
            Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
            Hu3DModelScaleSet(obj->model[2], data->scale, data->scale, data->scale);
            break;
        case 3:
            data->scale = 1.0f;
            Hu3DModelAttrChange(obj->model[2], 4, 4);
            break;
    }
}

// Creates both teams' score sprites.
void etchNCatch_InitScoreDisplay(omObjData *obj) {
    s16 pos[2][2] = { { 0x23, 0x26 }, { 0xFC, 0x26 } };
    s16 file;
    s16 i;

    file = espFileLoad(0x21002A);
    for (i = 0; i < 2; i++) {
        espPosSet(InitEspriteSlot(file, 0, 1), pos[i][0], pos[i][1]);
    }
    file = espFileLoad(0x21001B);
    for (i = 0; i < 2; i++) {
        espPosSet(InitEspriteSlot(file, 0, 1), pos[i][0] + 16, pos[i][1]);
    }
    file = espFileLoad(0x31);
    for (i = 0; i < 2; i++) {
        etchNCatch_ScoreSprites[i] = InitEspriteSlot(file, 0, 1);
        espPosSet(etchNCatch_ScoreSprites[i], etchNCatch_ScorePos[i][0], etchNCatch_ScorePos[i][1]);
    }
    obj->func = (void *)etchNCatch_UpdateScoreDisplay;
}

// Shows both teams' number of catches.
void etchNCatch_UpdateScoreDisplay(void) {
    espImageSet(etchNCatch_ScoreSprites[0], (s8)etchNCatch_LeftScore % 10);
    espPosSet(etchNCatch_ScoreSprites[0], etchNCatch_ScorePos[0][0], etchNCatch_ScorePos[0][1]);
    espImageSet(etchNCatch_ScoreSprites[1], (s8)etchNCatch_RightScore % 10);
    espPosSet(etchNCatch_ScoreSprites[1], etchNCatch_ScorePos[1][0], etchNCatch_ScorePos[1][1]);
}

// Creates the drawing image, its palette and the border.
void etchNCatch_InitCanvas(omObjData *obj) {
    HuSprite *sprite;
    EtchNCatchBoundsData *work;
    u16 *palette;
    u8 *pixel;
    s16 anim;
    s16 anim2;
    s32 i;

    anim = espFileLoad(0x330003);
    etchNCatch_BackGroup = HuSprGrpCreate(1, 0);
    HuSprResSet(etchNCatch_BackGroup, 0, anim, 0);
    HuSprAttrReset(etchNCatch_BackGroup, 0, 0xFFFF);
    HuSprAttrSet(etchNCatch_BackGroup, 0, 0x5000);
    HuSprPosSet(etchNCatch_BackGroup, 0, 160, 120);
    anim2 = espFileLoad(0x330004);
    etchNCatch_CanvasGroup = HuSprGrpCreate(1, 0);
    HuSprResSet(etchNCatch_CanvasGroup, 0, anim2, 0);
    HuSprAttrReset(etchNCatch_CanvasGroup, 0, 0xFFFF);
    HuSprAttrSet(etchNCatch_CanvasGroup, 0, 0x5000);
    HuSprPosSet(etchNCatch_CanvasGroup, 0, 160, 120);
    etchNCatch_FillList = HuMemAlloc(0xE100);
    etchNCatch_FillFronts[0] = HuMemAlloc(4000);
    etchNCatch_FillFronts[1] = HuMemAlloc(4000);
    sprite = HuSprGet(etchNCatch_CanvasGroup, 0);
    pixel = *(u8 **)sprite->unk_84->unk00;
    etchNCatch_Canvas = (s32)pixel;
    palette = (u16 *)sprite->unk_84->unk0C;
    etchNCatch_CanvasWidth = sprite->unk_84->unk14;
    etchNCatch_CanvasHeight = sprite->unk_84->unk16;
    palette[0] = 0;
    palette[1] = 0xF801;
    palette[2] = 0xFC21;
    palette[4] = 0xFE31;
    palette[8] = 0x3F;
    palette[16] = 0x843F;
    palette[32] = 0xC63F;
    palette[33] = 0x400;
    palette[34] = 0xFFFE;
    for (i = 0; i < etchNCatch_CanvasWidth * etchNCatch_CanvasHeight; i++) {
        if (i > etchNCatch_CanvasWidth * 50 && i < etchNCatch_CanvasWidth * 51) {
            *pixel++ = 0x22;
        } else if (i > etchNCatch_CanvasWidth * 200 && i < etchNCatch_CanvasWidth * 201) {
            *pixel++ = 0x22;
        } else {
            *pixel++ = 0;
        }
    }
    pixel = (u8 *)etchNCatch_Canvas;
    for (i = 30; i < etchNCatch_CanvasWidth * etchNCatch_CanvasHeight; i += etchNCatch_CanvasWidth) {
        pixel[i] = 0x22;
    }
    for (i = 160; i < etchNCatch_CanvasWidth * etchNCatch_CanvasHeight; i += etchNCatch_CanvasWidth) {
        pixel[i] = 0x22;
    }
    for (i = 290; i < etchNCatch_CanvasWidth * etchNCatch_CanvasHeight; i += etchNCatch_CanvasWidth) {
        pixel[i] = 0x22;
    }
    obj->func = NULL;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    work = obj->data = HuMemAllocTag(sizeof(EtchNCatchBoundsData), 0x7918);
    memset(work, 0, sizeof(EtchNCatchBoundsData));
    work->unk03 = 1;
    work->unk08 = 0.5f;
    MgObjFlagSet(obj, 2, 0.0f);
}

// Frees the fill buffers, line points and pens.
void etchNCatch_FreeBuffers(void) {
    s32 i;
    void *buf;

    HuMemFree(etchNCatch_FillList);
    HuMemFree(etchNCatch_FillFronts[0]);
    HuMemFree(etchNCatch_FillFronts[1]);
    for (i = 0; i < 4; i++) {
        buf = etchNCatch_Pens[i];
        HuMemFree(etchNCatch_PointPools[i]);
        HuMemFree(buf);
    }
}

// Sets the walking area of the left half.
void etchNCatch_InitLeftBounds(omObjData *obj) {
    EtchNCatchBoundsData *work;

    obj->model[0] = -1;
    obj->func = NULL;
    obj->data = work = HuMemAllocTag(0xB4, 0x7918);
    memset(work, 0, 0xB4);
    work->unk03 = 1;
    work->areaNo = 0;
    work->unk08 = 0.5f;
    MgObjBoxSet(obj, 0, -450.0f, -400.0f, -80.0f, 300.0f);
    func_800E1468_minigame(obj);
}

// Sets the walking area of the right half.
void etchNCatch_InitRightBounds(omObjData *obj) {
    EtchNCatchBoundsData *work;

    obj->model[0] = -1;
    obj->func = NULL;
    obj->data = work = HuMemAllocTag(0xB4, 0x7918);
    memset(work, 0, 0xB4);
    work->unk03 = 1;
    work->areaNo = 1;
    work->unk08 = 0.5f;
    MgObjBoxSet(obj, 0, 80.0f, -400.0f, 450.0f, 300.0f);
    func_800E1468_minigame(obj);
}

// Wraps an angle to 0-360.
f32 etchNCatch_WrapAngle(f32 angle) {
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Unit vector from one point to another.
Vec2f *etchNCatch_GetDirection(Vec2f *out, s32 x0, s32 y0, s32 x1, s32 y1) {
    Vec2f dir;
    f32 len;

    dir.x = x1 - x0;
    dir.y = y1 - y0;
    len = HuSqrtf(dir.x * dir.x + dir.y * dir.y);
    if (len == 0.0f) {
        dir.x = dir.y = 0.0f;
    } else {
        dir.x /= len;
        dir.y /= len;
    }
    *out = dir;
    return out;
}

// Scales a player and the two models that go with them.
void etchNCatch_SetPlayerScale(omObjData *obj, f32 scale) {
    obj->scale.x = obj->scale.y = obj->scale.z = scale;
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[2], obj->scale.x, obj->scale.y, obj->scale.z);
}
