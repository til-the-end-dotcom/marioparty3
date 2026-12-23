#include "common.h"
#include "endOfTheLine.h"

// Overlay entry: two views, lights, sprites and objects.
void endOfTheLine_OverlayMain(void) {
    omObjData *obj;
    s32 i;

    omInitObjMan(30, 0);
    omSysObjInit();
    CharVoiceInit();
    omCameraInitMulti(2);
    omCameraViewAddMulti(2);
    for (i = 0; i < 2; i++) {
        endOfTheLine_CameraTargets[i].x = 0.0f;
        endOfTheLine_CameraTargets[i].y = 200.0f;
        endOfTheLine_CameraTargets[i].z = 0.0f;
        endOfTheLine_CameraEyes[i].x = 0.0f;
        endOfTheLine_CameraEyes[i].y = 300.0f;
        endOfTheLine_CameraEyes[i].z = 1000.0f;
        endOfTheLine_CameraUps[i].x = 0.0f;
        endOfTheLine_CameraUps[i].y = 0.1f;
        endOfTheLine_CameraUps[i].z = 0.0f;
        Hu3DCamSetPerspective(i, 60.0f, 80.0f, 20000.0f);
        ScissorSet(i, endOfTheLine_Scissors[i].x0, endOfTheLine_Scissors[i].y0, endOfTheLine_Scissors[i].x1, endOfTheLine_Scissors[i].y1);
        ViewportSet(i, endOfTheLine_Viewports[i].x0, endOfTheLine_Viewports[i].y0, 511.0f, endOfTheLine_Viewports[i].x1, endOfTheLine_Viewports[i].y1, 511.0f);
    }
    obj = omAddObj(0x7FDA, 0, 0, -1, endOfTheLine_UpdateCameras);
    obj->work[0] = 2;
    omSetStatBit(obj, 0xA0);
    HmfLightMaxSet(3);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, 3.0f, 89.0f, 80.0f);
    HmfLightStatSet(1, 1, 1);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(3, -115.0f, 6.0f, -33.0f);
    HmfLightStatSet(2, 1, 1);
    omAddObj(0, 0, 0, -1, endOfTheLine_InitJudge);
    {
        omObjData *o = omAddObj(10, 30, 0, -1, endOfTheLine_InitStage);

        endOfTheLine_StageObj = o;
        omSetStatBit(o, 0x100);
    }
    for (i = 0; i < 2; i++) {
        endOfTheLine_Carts[i] = obj = omAddObj(20, 6, 12, -1, endOfTheLine_InitCart);
        obj->work[0] = i;
    }
    endOfTheLine_SpriteFileBack = espFileLoad(0x54001A);
    endOfTheLine_SpriteFileWhite = espFileLoad(0x540018);
    endOfTheLine_SpriteFileBlack = espFileLoad(0x540019);
    endOfTheLine_SpriteFileGoal = espFileLoad(0x540013);
    endOfTheLine_SpriteFileDraw = espFileLoad(0x54001B);
    endOfTheLine_ArrowPickedFiles.right = espFileLoad(0x540015);
    endOfTheLine_ArrowPickedFiles.left = espFileLoad(0x540014);
    endOfTheLine_ArrowOtherFiles.right = espFileLoad(0x540017);
    endOfTheLine_ArrowOtherFiles.left = espFileLoad(0x540016);
    endOfTheLine_SpriteFileDivider = espFileLoad(0x38001F);
    endOfTheLine_CreateSmoke();
    endOfTheLine_CreateStopPuffs();
    MgFlowInit(endOfTheLine_FlowData);
}

// Resets the race flags.
void endOfTheLine_InitJudge(omObjData *obj) {
    s16 *flags;
    s16(*finished)[2];
    int one;
    unsigned short zero;
    endOfTheLine_EndingObj = 0;
    zero = 0;
    endOfTheLine_OpeningObj = zero;
    endOfTheLine_WinnerTeam = -1;
    endOfTheLine_TimeUpF = zero;
    endOfTheLine_DrawF = zero;
    endOfTheLine_FinishedF = zero;
    endOfTheLine_WinnerViewF = zero;
    finished = &endOfTheLine_TeamFinishedF;
    one = 1;
    flags = *finished;
    flags[one] = zero;
    flags[zero] = zero;
    endOfTheLine_ComTeamCount = -one;
    endOfTheLine_ComSmartTeam = -one;
    flags = endOfTheLine_SceneRequest;
    flags[one] = -one;
    flags[zero] = -one;
    obj->func = endOfTheLine_UpdateJudge;
}

// Ends the race and carries out the scene requests.
void endOfTheLine_UpdateJudge(omObjData *obj) {
    omObjData *newObj;
    EotlCartWork *work;
    EotlCartWork *other;
    s32 i;
    s32 count;
    s16 next;
    u8 state;

    if (endOfTheLine_LeavingF == 0) {
        state = MgFlowUpdate();
        switch (state) {
            case 0:
                if (endOfTheLine_OpeningObj == 0) {
                    endOfTheLine_OpeningStep = 0;
                    newObj = omAddObj(4, 0, 0, -1, endOfTheLine_UpdateOpening);
                    endOfTheLine_OpeningObj = (s32)newObj;
                    newObj->work[0] = 0;
                    newObj->work[1] = 0;
                }
                break;
            case 1:
                break;
            case 2:
                if (endOfTheLine_FinishedF == 1) {
                    count = 0;
                    for (i = 0; i < 2; i++) {
                        if ((u16)endOfTheLine_TeamFinishedF[i] == 1) {
                            endOfTheLine_WinnerTeam = i;
                            count++;
                        }
                    }
                    if (count == 2) {
                        endOfTheLine_FlowData[6] = 4;
                        endOfTheLine_DrawF = 1;
                    } else if (endOfTheLine_TimeUpF == 0) {
                        work = endOfTheLine_Carts[(s16)(endOfTheLine_WinnerTeam ^ 1)]->data;
                        if (work->scene == 2) {
                            work->speed = 0.0f;
                        }
                        if (work->rideSe != -1) {
                            HuAudFXStop(work->rideSe);
                            work->rideSe = -1;
                        }
                    }
                    MgFlowStateSet(3);
                } else if (MgFlowTimeGet() == 9000 || endOfTheLine_TimeUpF == 1) {
                    endOfTheLine_TimeUpF = 1;
                    endOfTheLine_DrawF = 1;
                    GMesTimerValueSet(0);
                    work = endOfTheLine_Carts[0]->data;
                    other = endOfTheLine_Carts[1]->data;
                    if (work->scene == 1 && other->scene == 1) {
                        endOfTheLine_FlowData[6] = 4;
                        MgFlowStateSet(3);
                        *(s16 *)&endOfTheLine_FlowData[0x22] = 60;
                        endOfTheLine_EndingObj = (s32)omAddObj(4, 0, 0, -1, (void (*)(omObjData *))endOfTheLine_UpdateEnding);
                        endOfTheLine_EndingStep = 3;
                    }
                }
                break;
            case 3:
                break;
            case 4:
                break;
            case 5:
                WipeCreateOut(0, 20);
                endOfTheLine_LeavingF = 1;
                break;
        }
    } else if (WipeStatGet() == 0) {
        endOfTheLine_Exit();
    }
    for (i = 0; i < 2; i++) {
        next = endOfTheLine_SceneRequest[i];
        if (next >= 0) {
            work = endOfTheLine_Carts[i]->data;
            if ((next & 0xF) == 4) {
                if (endOfTheLine_DrawF == 0) {
                    if (next & 0x10) {
                        endOfTheLine_EndBlackFade((EotlFadeOwner *)work);
                    }
                    if (endOfTheLine_SceneRequest[i] & 0x20) {
                        endOfTheLine_EndWhiteFade(endOfTheLine_Carts[i]->data);
                    }
                    endOfTheLine_SetScene(endOfTheLine_StageObj, endOfTheLine_Carts[i], endOfTheLine_SceneRequest[i] & 0xF);
                    work->step = 7;
                    endOfTheLine_Carts[i]->func = endOfTheLine_UpdateStopping;
                    endOfTheLine_StartSmoke(work->playerNo);
                    work->cameraObj->work[2] = 0;
                    work->cameraObj->func = endOfTheLine_UpdateCameraWinner;
                } else {
                    if (endOfTheLine_SceneRequest[i] & 0x10) {
                        endOfTheLine_EndBlackFade(endOfTheLine_Carts[i]->data);
                    }
                    if (endOfTheLine_SceneRequest[i] & 0x20) {
                        endOfTheLine_EndWhiteFade(endOfTheLine_Carts[i]->data);
                    }
                    endOfTheLine_SetScene(endOfTheLine_StageObj, endOfTheLine_Carts[i], 6);
                    work->step = 7;
                    endOfTheLine_Carts[i]->func = endOfTheLine_UpdateStopping;
                    endOfTheLine_StartSmoke(work->playerNo);
                    work->cameraObj->work[2] = 0;
                    work->cameraObj->func = endOfTheLine_SetCameraFinish;
                }
                if (endOfTheLine_EndingObj == 0) {
                    if (endOfTheLine_DrawF == 0) {
                        endOfTheLine_EndingStep = 0;
                    } else {
                        endOfTheLine_EndingStep = 1;
                    }
                    endOfTheLine_EndingObj = (s32)omAddObj(4, 0, 0, -1, (void (*)(omObjData *))endOfTheLine_UpdateEnding);
                }
            } else {
                if (endOfTheLine_SceneRequest[i] & 0x10) {
                    endOfTheLine_EndBlackFade(endOfTheLine_Carts[i]->data);
                }
                if (endOfTheLine_SceneRequest[i] & 0x20) {
                    endOfTheLine_EndWhiteFade(endOfTheLine_Carts[i]->data);
                }
                endOfTheLine_SetScene(endOfTheLine_StageObj, endOfTheLine_Carts[i], endOfTheLine_SceneRequest[i] & 0xF);
                if (endOfTheLine_SceneRequest[i] & 0x40) {
                    work->riderY = 200.0f;
                }
                if (endOfTheLine_SceneRequest[i] & 0x80) {
                    work->cameraObj->func = work->cameraFunc;
                }
                if ((endOfTheLine_SceneRequest[i] & 0xF) == 3) {
                    omVibrate(work->player, 20, 0, 20);
                }
            }
            endOfTheLine_SceneRequest[i] = -1;
        }
    }
}

// Creates the track, scenery and screen sprites for both views.
void endOfTheLine_InitStage(omObjData *obj) {
    EotlMainWork *work = obj->data = HuMemAllocTag(0x28, 0x7918);
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        if (i == 0) {
            obj->model[0] = ModelRead3(0x540002, 0x6DD);
            obj->model[4] = ModelRead3(0x540003, 0x6DD);
            obj->model[12] = ModelRead3(0x540004, 0x6DD);
            obj->model[14] = ModelRead3(0x540008, 0x6DD);
            obj->model[16] = ModelRead3(0x540009, 0x6DD);
            obj->model[18] = ModelRead3(0x54000A, 0x6DD);
            for (j = 0; j < 5; j++) {
                obj->model[j * 2 + 20] = ModelRead3(endOfTheLine_StreakFiles[j], endOfTheLine_StreakModelFlags[j]);
            }
        } else {
            obj->model[2] = Hu3DModelLink(obj->model[0]);
            obj->model[5] = Hu3DModelLink(obj->model[4]);
            obj->model[13] = Hu3DModelLink(obj->model[12]);
            obj->model[15] = Hu3DModelLink(obj->model[14]);
            obj->model[17] = Hu3DModelLink(obj->model[16]);
            obj->model[19] = Hu3DModelLink(obj->model[18]);
            for (j = 0; j < 5; j++) {
                obj->model[j * 2 + 21] = Hu3DModelLink(obj->model[j * 2 + 20]);
            }
        }
        Hu3DModelCameraSet(obj->model[i * 2], endOfTheLine_ViewMasks[i]);
        Hu3DModelCameraSet(obj->model[i + 4], endOfTheLine_ViewMasks[i]);
        Hu3DModelCameraSet(obj->model[i + 12], endOfTheLine_ViewMasks[i]);
        Hu3DModelCameraSet(obj->model[i + 14], endOfTheLine_ViewMasks[i]);
        Hu3DModelCameraSet(obj->model[i + 16], endOfTheLine_ViewMasks[i]);
        Hu3DModelCameraSet(obj->model[i + 18], endOfTheLine_ViewMasks[i]);
        Hu3DModelObjAllAttrChange(obj->model[i + 18], 0x70000000, 0x70000000);
        for (j = 0; j < 5; j++) {
            Hu3DModelObjAllAttrChange(obj->model[j * 2 + 20 + i], 0x70000000, 0x70000000);
            Hu3DModelCameraSet(obj->model[j * 2 + 20 + i], endOfTheLine_ViewMasks[i]);
        }
        for (j = 0; j < 1; j++) {
            obj->model[i * 2 + 1 + j] = Hu3DModelLink(obj->model[0]);
            Hu3DModelCameraSet(obj->model[i * 2 + 1 + j], endOfTheLine_ViewMasks[i]);
        }
        for (j = 0; j < 3; j++) {
            if (i == 0) {
                obj->model[j + 6] = ModelRead3(endOfTheLine_ForkFiles[j], 0x6DD);
            } else {
                obj->model[j + 9] = Hu3DModelLink(obj->model[j + 6]);
            }
            Hu3DModelCameraSet(obj->model[i * 3 + 6 + j], endOfTheLine_ViewMasks[i]);
        }
        work->backSpr[i] = InitEspriteSlot(endOfTheLine_SpriteFileBack, 0, 0);
        work->backSpr[i + 2] = InitEspriteSlot(endOfTheLine_SpriteFileBlack, 0, 0);
        work->backSpr[i + 4] = InitEspriteSlot(endOfTheLine_SpriteFileWhite, 0, 0);
        work->goalSpr[i] = InitEspriteSlot(endOfTheLine_SpriteFileGoal, 0, 0);
        work->drawSpr[i] = InitEspriteSlot(endOfTheLine_SpriteFileDraw, 0, 0);
        espPosSet(work->backSpr[i], i * 160 + 80, 120);
        espPosSet(work->backSpr[i + 2], i * 160 + 80, 120);
        espPosSet(work->backSpr[i + 4], i * 160 + 80, 120);
        espPosSet(work->drawSpr[i], i * 160 + 80, 120);
        espDispOff(work->backSpr[i]);
        espDispOff(work->backSpr[i + 2]);
        espDispOff(work->backSpr[i + 4]);
        espDispOff(work->goalSpr[i]);
        espDispOff(work->drawSpr[i]);
        espAttrSet(work->backSpr[i], 0x4000);
        espAttrSet(work->goalSpr[i], 0x4008);
        espAttrSet(work->drawSpr[i], 0x4008);
        espPriSet(work->backSpr[i + 2], 0x80C8);
        espPriSet(work->backSpr[i + 4], 0x8190);
    }
    work->drawSpr[2] = InitEspriteSlot(endOfTheLine_SpriteFileDivider, 0, 0);
    espPosSet(work->drawSpr[2], 160, 120);
    espPriSet(work->drawSpr[2], 0x8064);
    for (i = 0; i < 3; i++) {
        endOfTheLine_CorrectChoices[i] = rand8() < 128;
    }
    obj->work[0] = 0;
    obj->func = NULL;
}

// Scrolls the track under both carts, then moves them to the first fork.
void endOfTheLine_UpdateOpeningTrack(omObjData *obj) {
    EotlMainWork *main = obj->data;
    EotlPlayerWork *work;
    omObjData *cart;
    s32 i;
    s32 j;
    s32 far;
    f32 z;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            main->trackZ[i][j] += 37.037037f;
            Hu3DModelPosSet(obj->model[i * 2 + j], 0.0f, 0.0f, main->trackZ[i][j]);
            if (main->trackZ[i][j] >= 3300.0f) {
                main->trackZ[i][j] -= 6600.0f;
            }
        }
        if (obj->work[0] == 1) {
            far = 0;
            if (main->trackZ[0][0] > main->trackZ[0][1]) {
                far = 1;
            }
            endOfTheLine_SetScene(obj, endOfTheLine_Carts[0], 1);
            endOfTheLine_SetScene(obj, endOfTheLine_Carts[1], 1);
            z = main->trackZ[0][far];
            for (j = 0; j < 2; j++) {
                cart = endOfTheLine_Carts[j];
                work = cart->data;
                cart->trans.z -= z;
                work->cartPos.z -= z;
                Hu3DModelPosSet(cart->model[1], work->cartPos.x, work->cartPos.y, work->cartPos.z);
                Hu3DModelRotSet(cart->model[1], work->cartRot.x, work->cartRot.y, work->cartRot.z);
                Hu3DModelPosSet(cart->model[2], work->cartPos.x - sindf(work->cartRot.y) * 20.0f, work->cartPos.y + 100.0f, work->cartPos.z - cosdf(work->cartRot.y) * 20.0f);
                Hu3DModelRotSet(cart->model[2], 0.0f, work->cartRot.y, 0.0f);
                Hu3DModelScaleSet(cart->model[4], 1.0f, 1.0f, 1.0f);
                Hu3DModelPosSet(cart->model[4], work->cartPos.x - sindf(work->cartRot.y) * 20.0f, work->cartPos.y + 100.0f, work->cartPos.z - cosdf(work->cartRot.y) * 20.0f);
            }
            obj->func = NULL;
            return;
        }
    }
}

// Hides one view's scenery and sets up the scene with the given number.
void endOfTheLine_SetScene(omObjData *stage, omObjData *cart, s16 scene) {
    EotlPlayerWork *work;
    EotlMainWork *main;
    u16 idx;
    s32 i;

    work = cart->data;
    idx = work->playerNo;
    main = stage->data;
    Hu3DModelAttrChange(stage->model[idx * 2], 4, 4);
    Hu3DModelAttrChange(stage->model[idx * 2 + 1], 4, 4);
    Hu3DModelAttrChange(stage->model[idx + 4], 4, 4);
    Hu3DModelAttrChange(stage->model[idx + 12], 4, 4);
    Hu3DModelAttrChange(stage->model[idx + 14], 4, 4);
    Hu3DModelAttrChange(stage->model[idx + 16], 4, 4);
    Hu3DModelAttrChange(stage->model[idx + 18], 4, 4);
    for (i = 0; i < 5; i++) {
        Hu3DModelAttrChange(stage->model[i * 2 + 20 + idx], 4, 4);
    }
    Hu3DModelAttrChange(stage->model[idx * 3 + 6], 4, 4);
    Hu3DModelAttrChange(stage->model[idx * 3 + 7], 4, 4);
    Hu3DModelAttrChange(stage->model[idx * 3 + 8], 4, 4);
    Hu3DModelAttrChange(cart->model[0], 4, 4);
    Hu3DModelAttrChange(cart->model[1], 4, 4);
    Hu3DModelAttrChange(cart->model[2], 4, 4);
    Hu3DModelAttrChange(cart->model[3], 4, 4);
    Hu3DModelAttrChange(cart->model[4], 4, 4);
    Hu3DModelAttrChange(cart->model[5], 4, 4);
    espDispOff(main->backSpr[idx]);
    espDispOff(work->arrowSpr[0]);
    espDispOff(work->arrowSpr[1]);
    espDispOff(work->arrowSpr[2]);
    espDispOff(work->arrowSpr[3]);
    HmfLightDirSet(1, 3.0f, 89.0f, 80.0f);
    work->scene = scene;
    work->rideSeVol = 0x48;
    switch (scene) {
        case 0:
            HmfLightDirSet(1, 44.0f, 82.0f, -74.0f);
            Hu3DModelAttrChange(stage->model[idx + 16], 4, 0);
            Hu3DModelAttrChange(cart->model[0], 4, 0);
            Hu3DModelAttrChange(cart->model[1], 4, 0);
            Hu3DModelAttrChange(cart->model[2], 4, 0);
            omSetTra(cart, 0.0f, 0.0f, 2000.0f);
            omSetRot(cart, 0.0f, 180.0f, 0.0f);
            work->cartPos.x = 0.0f;
            work->cartPos.y = 0.0f;
            work->cartPos.z = cart->trans.z + 237.5f + 105.0f + 50.0f;
            work->cartRot.x = 0.0f;
            work->cartRot.y = 180.0f;
            work->cartRot.z = 0.0f;
            Hu3DModelPosSet(cart->model[1], work->cartPos.x, work->cartPos.y, work->cartPos.z);
            Hu3DModelRotSet(cart->model[1], work->cartRot.x, work->cartRot.y, work->cartRot.z);
            work->riderPos.x = 0.0f;
            work->riderPos.y = 0.0f;
            work->riderPos.z = 0.0f;
            work->riderRot.x = 0.0f;
            work->riderRot.y = 180.0f;
            work->riderRot.z = 0.0f;
            Hu3DModelPosSet(cart->model[2], work->riderPos.x, work->riderPos.y, work->riderPos.z);
            Hu3DModelRotSet(cart->model[2], work->riderRot.x, work->riderRot.y, work->riderRot.z);
            espDispOn(main->backSpr[idx]);
            for (i = 0; i < 5; i++) {
                Hu3DModelAttrChange(stage->model[i * 2 + 20 + idx], 4, 0);
            }
            Hu3DModelAttrChange(stage->model[idx + 18], 4, 0);
            Hu3DModelPosSet(stage->model[idx + 18], -1000.0f, 4000.0f, 0.0f);
            Hu3DModelScaleSet(stage->model[idx + 18], 4.5f, 4.5f, 4.5f);
            break;
        case 1:
            Hu3DModelAttrChange(stage->model[idx * 2], 4, 0);
            Hu3DModelAttrChange(stage->model[idx + 4], 4, 0);
            Hu3DModelAttrChange(stage->model[idx * 3 + 6 + work->forkNo], 4, 0);
            Hu3DModelPosSet(stage->model[idx * 2], 0.0f, 0.0f, 0.0f);
            Hu3DModelPosSet(stage->model[idx + 4], 0.0f, 0.0f, -3300.0f);
            Hu3DModelPosSet(stage->model[idx * 3 + 6 + work->forkNo], 0.0f, 0.0f, -3150.0f);
            Hu3DModelAttrChange(cart->model[0], 4, 0);
            Hu3DModelAttrChange(cart->model[1], 4, 0);
            Hu3DModelAttrChange(cart->model[2], 4, 0);
            omSetTra(cart, 0.0f, 0.0f, 0.0f);
            omSetRot(cart, 0.0f, 180.0f, 0.0f);
            work->cartPos.x = 0.0f;
            work->cartPos.y = 0.0f;
            work->cartPos.z = 292.5f;
            work->cartRot.x = 0.0f;
            work->cartRot.y = 180.0f;
            work->cartRot.z = 0.0f;
            work->riderPos.y = 0.0f;
            Hu3DModelPosSet(cart->model[1], work->cartPos.x, work->cartPos.y, work->cartPos.z);
            Hu3DModelRotSet(cart->model[1], work->cartRot.x, work->cartRot.y, work->cartRot.z);
            Hu3DModelPosSet(cart->model[2], work->cartPos.x - sindf(work->cartRot.y) * 20.0f, work->riderPos.y + 100.0f,
                            work->cartPos.z - cosdf(work->cartRot.y) * 20.0f);
            Hu3DModelRotSet(cart->model[2], 0.0f, 180.0f, 0.0f);
            Hu3DModelPosSet(cart->model[4], work->cartPos.x - sindf(work->cartRot.y) * 20.0f, work->riderPos.y + 100.0f,
                            work->cartPos.z - cosdf(work->cartRot.y) * 20.0f);
            Hu3DModelAttrChange(cart->model[4], 4, 0);
            espDispOn(main->backSpr[idx]);
            espPosSet(main->backSpr[work->playerNo], endOfTheLine_ViewSpriteX[work->playerNo] + endOfTheLine_SplitX, 120);
            if (endOfTheLine_TimeUpF == 0 && endOfTheLine_FinishedF == 0) {
                work->speed = 40.0f;
                work->rideSeVol = 0x48;
            } else {
                work->speed = 0.0f;
                work->rideSeVol = 0;
            }
            work->arrowAngle = 0.0f;
            if (work->rideSe != -1) {
                HuSndSeFxMixSet(work->rideSe, 0x16);
            }
            break;
        case 2:
            Hu3DModelAttrChange(stage->model[idx + 14], 4, 0);
            Hu3DModelPosSet(stage->model[idx + 14], 0.0f, 0.0f, -1650.0f);
            omSetTra(cart, 0.0f, 0.0f, 0.0f);
            omSetRot(cart, 0.0f, 180.0f, 0.0f);
            Hu3DModelPosSet(cart->model[2], cart->trans.x, cart->trans.y + 100.0f, cart->trans.z + 20.0f);
            Hu3DModelRotSet(cart->model[2], 0.0f, 180.0f, 0.0f);
            if (endOfTheLine_FinishedF == 0) {
                work->speed = 40.0f;
                work->rideSeVol = 0x48;
            } else {
                work->speed = 0.0f;
                work->rideSeVol = 0;
            }
            break;
        case 3:
            work->rideSeVol = 0;
            work->slope = 345.0f;
            Hu3DModelAttrChange(cart->model[0], 4, 0);
            Hu3DModelAttrChange(cart->model[1], 4, 0);
            Hu3DModelAttrChange(cart->model[2], 4, 0);
            for (i = 0; i < 5; i++) {
                Hu3DModelAttrChange(stage->model[i * 2 + 20 + idx], 4, 0);
            }
            Hu3DModelAttrChange(stage->model[idx + 12], 4, 0);
            Hu3DModelPosSet(stage->model[idx + 12], 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrChange(stage->model[idx + 18], 4, 0);
            Hu3DModelPosSet(stage->model[idx + 18], 1000.0f, 2500.0f, 900.0f);
            Hu3DModelScaleSet(stage->model[idx + 18], 5.0f, 5.0f, 5.0f);
            omSetTra(cart, -500.0f, -sindf(work->slope) * 447.5f, -500.0f);
            omSetRot(cart, work->slope, 0.0f, 0.0f);
            work->cartPos.x = -500.0f;
            work->cartPos.y = -sindf(work->slope) * 105.0f;
            work->cartPos.z = -792.5f;
            work->cartRot.x = work->slope;
            work->cartRot.y = 0.0f;
            work->cartRot.z = 0.0f;
            Hu3DModelPosSet(cart->model[1], work->cartPos.x, work->cartPos.y, work->cartPos.z);
            Hu3DModelRotSet(cart->model[1], work->cartRot.x, work->cartRot.y, work->cartRot.z);
            Hu3DModelPosSet(cart->model[2], work->cartPos.x - sindf(work->cartRot.y) * 20.0f, -sindf(work->slope) * 85.0f + 100.0f,
                            work->cartPos.z - cosdf(work->cartRot.y) * 20.0f);
            Hu3DModelRotSet(cart->model[2], 0.0f, 180.0f, 0.0f);
            espDispOn(main->backSpr[idx]);
            espPosSet(main->backSpr[work->playerNo], endOfTheLine_ViewSpriteX[work->playerNo] + endOfTheLine_SplitX, 120);
            work->speed = 48.0f;
            break;
        case 4:
            Hu3DModelAttrChange(cart->model[0], 4, 0);
            Hu3DModelAttrChange(cart->model[1], 4, 0);
            Hu3DModelAttrChange(cart->model[2], 4, 0);
            omSetTra(cart, 0.0f, 0.0f, 950.0f);
            omSetRot(cart, 0.0f, 180.0f, 0.0f);
            work->cartPos.x = 0.0f;
            work->cartPos.y = 0.0f;
            work->cartPos.z = 1242.5f;
            work->cartRot.x = 0.0f;
            work->cartRot.y = 180.0f;
            work->cartRot.z = 0.0f;
            Hu3DModelPosSet(cart->model[1], work->cartPos.x, work->cartPos.y, work->cartPos.z);
            Hu3DModelRotSet(cart->model[1], work->cartRot.x, work->cartRot.y, work->cartRot.z);
            Hu3DModelPosSet(cart->model[2], work->cartPos.x - sindf(work->cartRot.y) * 20.0f, work->cartPos.y + 100.0f,
                            work->cartPos.z - cosdf(work->cartRot.y) * 20.0f);
            Hu3DModelRotSet(cart->model[2], 0.0f, 180.0f, 0.0f);
            Hu3DModelPosSet(cart->model[4], work->cartPos.x - sindf(work->cartRot.y) * 20.0f, work->cartPos.y + 100.0f,
                            work->cartPos.z - cosdf(work->cartRot.y) * 20.0f);
            Hu3DModelAttrChange(cart->model[4], 4, 0);
            espDispOn(main->goalSpr[idx]);
            if (idx == 0) {
                espPosSet(main->goalSpr[0], 0, 120);
            } else {
                espPosSet(main->goalSpr[idx], 320, 120);
            }
            work->rideSeVol = 0x48;
            if (work->rideSe != -1) {
                HuSndSeFxMixSet(work->rideSe, 0x16);
            }
            break;
        case 5:
            Hu3DModelAttrChange(stage->model[idx * 2], 4, 0);
            Hu3DModelAttrChange(stage->model[idx * 2 + 1], 4, 0);
            main->trackZ[idx][0] = 1650.0f;
            main->trackZ[idx][1] = -1650.0f;
            Hu3DModelPosSet(stage->model[idx * 2], 0.0f, 0.0f, main->trackZ[idx][0]);
            Hu3DModelPosSet(stage->model[idx * 2 + 1], 0.0f, 0.0f, main->trackZ[idx][1]);
            Hu3DModelAttrChange(cart->model[0], 4, 0);
            Hu3DModelAttrChange(cart->model[1], 4, 0);
            Hu3DModelAttrChange(cart->model[2], 4, 0);
            omSetTra(cart, 0.0f, 0.0f, 0.0f);
            omSetRot(cart, 0.0f, 180.0f, 0.0f);
            work->cartPos.x = 0.0f;
            work->cartPos.y = 0.0f;
            work->cartPos.z = 292.5f;
            work->cartRot.x = 0.0f;
            work->cartRot.y = 180.0f;
            work->cartRot.z = 0.0f;
            Hu3DModelPosSet(cart->model[1], work->cartPos.x, work->cartPos.y, work->cartPos.z);
            Hu3DModelRotSet(cart->model[1], work->cartRot.x, work->cartRot.y, work->cartRot.z);
            work->riderPos.x = work->cartPos.x - sindf(work->cartRot.y) * 20.0f;
            work->riderPos.y = work->cartPos.y + 700.0f + 100.0f;
            work->riderPos.z = work->cartPos.z - cosdf(work->cartRot.y) * 20.0f;
            work->riderRot.x = 0.0f;
            work->riderRot.y = 180.0f;
            work->riderRot.z = 0.0f;
            Hu3DModelPosSet(cart->model[2], work->riderPos.x, work->riderPos.y, work->riderPos.z);
            Hu3DModelRotSet(cart->model[2], work->riderRot.x, work->riderRot.y, work->riderRot.z);
            Hu3DModelAttrChange(cart->model[4], 4, 0);
            Hu3DModelPosSet(cart->model[4], work->riderPos.x, 100.0f, work->riderPos.z);
            work->shadowScale = 0.1f;
            espDispOn(main->backSpr[idx]);
            endOfTheLine_StageObj->func = endOfTheLine_UpdateOpeningTrack;
            break;
        case 6:
            Hu3DModelAttrChange(cart->model[0], 4, 0);
            Hu3DModelAttrChange(cart->model[1], 4, 0);
            Hu3DModelAttrChange(cart->model[2], 4, 0);
            omSetTra(cart, 0.0f, 0.0f, 950.0f);
            omSetRot(cart, 0.0f, 180.0f, 0.0f);
            work->cartPos.x = 0.0f;
            work->cartPos.y = 0.0f;
            work->cartPos.z = 1242.5f;
            work->cartRot.x = 0.0f;
            work->cartRot.y = 180.0f;
            work->cartRot.z = 0.0f;
            Hu3DModelPosSet(cart->model[1], work->cartPos.x, work->cartPos.y, work->cartPos.z);
            Hu3DModelRotSet(cart->model[1], work->cartRot.x, work->cartRot.y, work->cartRot.z);
            Hu3DModelPosSet(cart->model[2], work->cartPos.x - sindf(work->cartRot.y) * 20.0f, work->cartPos.y + 100.0f,
                            work->cartPos.z - cosdf(work->cartRot.y) * 20.0f);
            Hu3DModelRotSet(cart->model[2], 0.0f, 180.0f, 0.0f);
            Hu3DModelPosSet(cart->model[4], work->cartPos.x - sindf(work->cartRot.y) * 20.0f, work->cartPos.y + 100.0f,
                            work->cartPos.z - cosdf(work->cartRot.y) * 20.0f);
            Hu3DModelAttrChange(cart->model[4], 4, 0);
            espDispOn(main->drawSpr[idx]);
            if (idx == 0) {
                espPosSet(main->goalSpr[0], 0, 120);
            } else {
                espPosSet(main->goalSpr[idx], 320, 120);
            }
            break;
    }
    if (work->rideSe != -1) {
        HuAudFXVolSet(work->rideSe, work->rideSeVol);
    }
}

// Creates the smoke puffs for both carts.
void endOfTheLine_CreateSmoke(void) {
    EotlSmokeWork *data;
    omObjData *obj;
    s32 i;
    s32 j;
    for (i = 0; i < 2; i++) {
        endOfTheLine_SmokeObjs[i] = (obj = omAddObj(40, 3, 0, -1, 0));
        omSetStatBit(obj, 0x100);
        data = (obj->data = HuMemAllocTag(0x3C, 0x7918));
        for (j = 0; j < 3; j++) {
            data->life[j] = 0;
            obj->model[j] = ModelRead3(0x540010, 0xA8D);
        }

        data->delay = 0;
    }
}

// Starts the smoke of one cart.
void endOfTheLine_StartSmoke(u16 idx) {
    EotlSmokeWork *work = endOfTheLine_SmokeObjs[idx]->data;
    s32 i;

    for (i = 0; i < 3; i++) {
        Hu3DModelCameraSet(endOfTheLine_SmokeObjs[idx]->model[i], endOfTheLine_ViewMasks[idx]);
    }
    work->cart = endOfTheLine_Carts[idx];
    endOfTheLine_SmokeObjs[idx]->func = endOfTheLine_UpdateSmoke;
}

// Emits a puff every few frames and lets the puffs rise.
void endOfTheLine_UpdateSmoke(omObjData *obj) {
    EotlSmokeWork *work = obj->data;
    s32 i;

    if (work->delay == 0) {
        for (i = 0; i < 3; i++) {
            if (work->life[i] == 0) {
                break;
            }
        }
        if (i != 3) {
            Hu3DModelAttrChange(obj->model[i], 4, 0);
            Hu3DMotionTimeSet(obj->model[i], 0.0f);
            Hu3DModelScaleSet(obj->model[i], 2.0f, 2.0f, 2.0f);
            work->pos[i].x = work->cart->trans.x;
            work->pos[i].y = work->cart->trans.y + 340.0f;
            work->pos[i].z = work->cart->trans.z - 70.0f;
            work->life[i] = 15;
            work->delay = 8;
            work->speedY[i] = 13.0f;
        }
    } else {
        work->delay--;
    }
    for (i = 0; i < 3; i++) {
        if (work->life[i] != 0) {
            Hu3DModelPosSet(obj->model[i], work->pos[i].x, work->pos[i].y, work->pos[i].z);
            work->pos[i].y += work->speedY[i];
            work->speedY[i] *= 0.97f;
            work->life[i]--;
            if (work->life[i] == 0) {
                Hu3DModelAttrChange(obj->model[i], 4, 4);
            }
        }
    }
}

// Creates one team's cart, rider, motions and arrow sprites.
void endOfTheLine_InitCart(omObjData *obj) {
    EotlCartWork *work = obj->data = HuMemAllocTag(0x94, 0x7918);
    s32 i;
    s8 chr;

    work->playerNo = obj->work[0];
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == work->playerNo) {
            work->player = i;
            if (GwPlayer[i].stat & 1) {
                endOfTheLine_ComTeamCount++;
            }
            break;
        }
    }
    if (endOfTheLine_ComTeamCount == 1) {
        endOfTheLine_ComSmartTeam = rand8() & 1;
    }
    obj->model[0] = ModelRead3(0x540000, 0xAD9);
    obj->model[1] = ModelRead3(0x540001, 0xAD9);
    obj->model[5] = ModelRead3(0x540011, 0xADD);
    obj->model[3] = ModelRead3(0x82, 0xA8D);
    obj->model[4] = ModelRead2(9, 0xA8D);
    Hu3DModelCameraSet(obj->model[0], endOfTheLine_ViewMasks[work->playerNo]);
    Hu3DModelCameraSet(obj->model[1], endOfTheLine_ViewMasks[work->playerNo]);
    Hu3DModelCameraSet(obj->model[3], endOfTheLine_ViewMasks[work->playerNo]);
    Hu3DModelCameraSet(obj->model[4], endOfTheLine_ViewMasks[work->playerNo]);
    Hu3DModelCameraSet(obj->model[5], endOfTheLine_ViewMasks[work->playerNo]);
    Hu3DModelLightCreate(obj->model[5], 1);
    Hu3DModelLightColorSet(obj->model[5], 0xFF, 0xFF, 0xFF);
    Hu3DModelLightDirSet(obj->model[5], 102.0f, 40.0f, 48.0f);
    chr = GwPlayer[work->player].chr;
    obj->model[2] = ModelRead3(CharModelFileTbl[chr][0] | CharModelFileTbl[chr][1], 0x20AD9);
    Hu3DModelCameraSet(obj->model[2], endOfTheLine_ViewMasks[work->playerNo]);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0x36));
    MotionRead(obj, 6, HuCharDataIdGet(chr, 0x10));
    MotionRead(obj, 5, HuCharDataIdGet(chr, 0x11));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x1A));
    MotionRead(obj, 7, HuCharDataIdGet(chr, 0x6C));
    MotionRead(obj, 8, HuCharDataIdGet(chr, 0x7A));
    MotionRead(obj, 9, HuCharDataIdGet(chr, 0x2C));
    MotionRead(obj, 10, HuCharDataIdGet(chr, 0x2E));
    MotionRead(obj, 11, HuCharDataIdGet(chr, 0x1F));
    Hu3DMotionCopy(obj->model[2], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[2], 2, 2);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    work->cameraObj = omAddObj(0x32, 0, 0, -1, endOfTheLine_UpdateCameraOpening);
    work->cameraObj->data = HuMemAllocTag(0x14, 0x7918);
    work->cameraObj->work[0] = (u32)obj;
    work->cameraObj->work[1] = 1;
    work->lap = 0;
    work->choice = 0;
    work->prevChoice = 0;
    work->fadeObj = NULL;
    work->speed = 40.0f;
    work->anim = 4;
    work->animTimer = 0;
    work->waitTimer = 15;
    work->creakTimer = 20;
    work->seFadeDelay = 0;
    work->rideSe = -1;
    work->pickedArrowSpr[0] = InitEspriteSlot(endOfTheLine_ArrowPickedFiles.right, 0, 0);
    work->pickedArrowSpr[1] = InitEspriteSlot(endOfTheLine_ArrowPickedFiles.left, 0, 0);
    work->otherArrowSpr[0] = InitEspriteSlot(endOfTheLine_ArrowOtherFiles.right, 0, 0);
    work->otherArrowSpr[1] = InitEspriteSlot(endOfTheLine_ArrowOtherFiles.left, 0, 0);
    espTPLvlSet(work->pickedArrowSpr[0], 220);
    espTPLvlSet(work->pickedArrowSpr[1], 220);
    espTPLvlSet(work->otherArrowSpr[0], 220);
    espTPLvlSet(work->otherArrowSpr[1], 220);
    espDispOff(work->pickedArrowSpr[0]);
    espDispOff(work->pickedArrowSpr[1]);
    espDispOff(work->otherArrowSpr[0]);
    espDispOff(work->otherArrowSpr[1]);
    for (i = 0; i < 3; i++) {
        work->choiceMemory[i] = -1;
    }
    work->comSwitchTimer = 0;
    work->comDecidedF = 0;
    endOfTheLine_SetScene(endOfTheLine_StageObj, obj, 0);
    work->launchedF = 0;
    work->seFadeDelay = 3;
    obj->func = endOfTheLine_UpdateOpeningCart;
}

// Opening: the cart rolls in and throws the rider up.
void endOfTheLine_UpdateOpeningCart(omObjData *obj) {
    EotlCartWork *work = obj->data;
    f32 dx;
    f32 dz;
    s32 i;

    if (work->riderY > 600.0f) {
        for (i = 0; i < 5; i++) {
            Hu3DModelAttrChange(endOfTheLine_StageObj->model[i * 2 + 20 + work->playerNo], 4, 0);
        }
    } else {
        for (i = 0; i < 5; i++) {
            Hu3DModelAttrChange(endOfTheLine_StageObj->model[i * 2 + 20 + work->playerNo], 4, 4);
        }
    }
    if (work->creakTimer == 0) {
        HuAudFXPlay(endOfTheLine_CartSounds[work->playerNo][4]);
        work->creakTimer = 30;
    } else {
        work->creakTimer--;
    }
    if (work->waitTimer != 0) {
        work->waitTimer--;
    } else if (work->riderRot.y > 0.0f) {
        if (work->anim != 5 && work->launchedF == 0) {
            Hu3DMotionCopy(obj->model[2], obj->motion[1]);
            Hu3DMotionAttrChange(obj->model[2], 2, 2);
            Hu3DMotionSpeedSet(obj->model[2], 2.0f);
            work->anim = 5;
        }
        work->riderRot.y -= 20.0f;
        if (work->riderRot.y < 0.0f) {
            work->riderRot.y = 0.0f;
        }
    } else if (work->riderRot.y == 0.0f && work->anim != 3 && work->launchedF == 0) {
        Hu3DMotionShiftSet(obj->model[2], HmfModelData[obj->motion[8]].motionNo, 0, 6, 2);
        Hu3DMotionSpeedSet(obj->model[2], 1.0f);
        work->anim = 3;
    }
    if (obj->trans.z < 297.0f && work->launchedF == 0) {
        HuAudFXPlay(endOfTheLine_CartSounds[work->playerNo][6]);
        work->screamSe = CharFXPlayPlayer(0x286, work->player);
        work->launchedF = 1;
        work->riderSpeedY = 80.0f;
        work->creakTimer = 10000;
        Hu3DMotionShiftSet(obj->model[2], HmfModelData[obj->motion[4]].motionNo, 0, 6, 2);
        Hu3DModelAttrChange(obj->model[5], 4, 0);
        Hu3DModelScaleSet(obj->model[5], 1.8f, 1.8f, 1.8f);
        work->flashTimer = 7;
    }
    if (work->launchedF == 1) {
        if (work->seFadeDelay == 0) {
            HuSndSeFxMixSet(work->screamSe, 0x40);
        } else {
            work->seFadeDelay--;
        }
    }
    if (obj->trans.z > -100.0f) {
        dz = cosdf(obj->rot.y) * (work->speed / 1.08f);
        dx = sindf(obj->rot.y) * (work->speed / 1.08f);
        obj->trans.x += dx;
        obj->trans.z += dz;
        dz = cosdf(work->cartRot.y) * (work->speed / 1.08f);
        dx = sindf(work->cartRot.y) * (work->speed / 1.08f);
        work->cartPos.x = dx + work->cartPos.x;
        work->cartPos.z = dz + work->cartPos.z;
        Hu3DModelPosSet(obj->model[1], work->cartPos.x, work->cartPos.y, work->cartPos.z);
        Hu3DModelRotSet(obj->model[1], work->cartRot.x, work->cartRot.y, work->cartRot.z);
    }
    if (work->launchedF == 1) {
        endOfTheLine_UpdateStreaks(0, obj, -1000.0f, 4000.0f, 0.0f);
        work->riderY += work->riderSpeedY;
        work->riderSpeedY *= 0.98f;
        if (work->riderSpeedY < 60.0f) {
            work->riderSpeedY = 60.0f;
        }
        if (work->riderY > 4000.0f) {
            endOfTheLine_SceneRequest[work->playerNo] = 0x85;
            work->riderSpeedY = -6.0f;
            work->step = 0;
            Hu3DMotionCopy(obj->model[2], obj->motion[5]);
            obj->func = endOfTheLine_UpdateRiderLanding;
            work->cameraFunc = endOfTheLine_UpdateCameraFlung;
        }
        if (work->flashTimer != 0) {
            Hu3DModelRotSet(obj->model[5], 0.0f, 0.0f, rand8() / 256.0f * 360.0f);
            if (--work->flashTimer == 0) {
                Hu3DModelAttrChange(obj->model[5], 4, 4);
            }
        }
    }
    Hu3DModelPosSet(obj->model[5], work->riderX, work->riderY + 50.0f, work->riderZ + 100.0f);
    Hu3DModelPosSet(obj->model[2], work->riderX, work->riderY, work->riderZ);
    Hu3DModelRotSet(obj->model[2], work->riderRot.x, work->riderRot.y, work->riderRot.z);
}

// Brings the thrown rider back down over a shadow and into the cart.
void endOfTheLine_UpdateRiderLanding(omObjData *obj) {
    EotlCartWork *work = obj->data;
    EotlSettleData *orbit;
    f32 scale;

    switch (work->step) {
        case 0:
            work->riderY += work->riderSpeedY;
            work->riderSpeedY *= 1.15f;
            scale = 1.0f - work->riderY / 1000.0f;
            if (scale < 0.0f) {
                scale = 0.0f;
            }
            if (scale > 1.0f) {
                scale = 1.0f;
            }
            work->shadowScale = scale;
            if (work->riderY < 100.0f) {
                work->riderY = 100.0f;
                work->riderSpeedY = 40.0f;
                work->step = 1;
                work->shadowScale = 1.0f;
                Hu3DModelAttrChange(obj->model[3], 4, 0);
                Hu3DModelPosSet(obj->model[3], work->riderX, work->riderY, work->riderZ);
                Hu3DMotionTimeSet(obj->model[3], 0.0f);
                ((omObjData *)endOfTheLine_OpeningObj)->work[0] = 1;
                if (work->playerNo == 0) {
                    HuAudSeqPlay(0x34);
                }
            }
            Hu3DModelPosSet(obj->model[2], work->riderX, work->riderY, work->riderZ);
            Hu3DModelScaleSet(obj->model[4], work->shadowScale, work->shadowScale, work->shadowScale);
            Hu3DModelPosSet(obj->model[4], work->riderX, 100.0f, work->riderZ);
            break;
        case 1:
            work->riderY += work->riderSpeedY;
            work->riderSpeedY *= 0.5f;
            if (work->riderSpeedY < 1.0f) {
                work->riderSpeedY = -1.0f;
                work->step = 2;
            }
            Hu3DModelPosSet(obj->model[2], work->riderX, work->riderY, work->riderZ);
            break;
        case 2:
            work->riderY += work->riderSpeedY;
            work->riderSpeedY *= 2.0f;
            if (work->riderY < 100.0f) {
                work->riderY = 100.0f;
                Hu3DMotionCopy(obj->model[2], obj->motion[6]);
                work->step = 3;
                work->waitTimer = 22;
            }
            Hu3DModelPosSet(obj->model[2], work->riderX, work->riderY, work->riderZ);
            break;
        case 3:
            if (work->waitTimer == 0) {
                work->waitTimer = 30;
                Hu3DMotionSpeedSet(obj->model[2], 2.0f);
                Hu3DMotionShiftSet(obj->model[2], HmfModelData[obj->motion[7]].motionNo, 0, 6, 0);
                work->step = 4;
            } else {
                work->waitTimer--;
            }
            break;
        case 4:
            if (work->waitTimer == 0) {
                work->waitTimer = 20;
                Hu3DMotionSpeedSet(obj->model[2], 1.0f);
                Hu3DMotionShiftSet(obj->model[2], HmfModelData[obj->motion[8]].motionNo, 0, 6, 0);
                work->step = 5;
            } else {
                work->waitTimer--;
            }
            break;
        case 5:
            if (work->waitTimer == 0) {
                Hu3DMotionShiftSet(obj->model[2], HmfModelData[obj->motion[9]].motionNo, 0, 6, 2);
                work->anim = 0;
                orbit = work->cameraObj->data;
                orbit->timer = 20;
                orbit->offsetY = 700.0f;
                orbit->offsetZ = 600.0f;
                orbit->stepY = -200.0f / orbit->timer;
                orbit->stepZ = 400.0f / orbit->timer;
                work->cameraObj->func = endOfTheLine_UpdateCameraSettle;
                work->step = 6;
            } else {
                work->waitTimer--;
            }
            break;
    }
}

// Drives the cart, reads the choice and turns at the fork.
void endOfTheLine_UpdateCart(omObjData *obj) {
    f32 lim[2];
    EotlCartWork *work;
    u8 btn;
    f32 dz;
    f32 dx;
    f32 vol;
    f32 pitch;
    f32 sx;

    lim[0] = 157.0f;
    lim[1] = 203.0f;
    work = obj->data;
    if (endOfTheLine_TimeUpF == 1 && work->anim != 2) {
        work->speed *= 0.7f;
        if (work->speed < 2.0f) {
            work->speed = 0.0f;
            if (work->rideSe != -1) {
                HuAudFXStop(work->rideSe);
                work->rideSe = -1;
            }
            obj->func = NULL;
        }
        if (work->rideSe != -1 && work->speed < 8.0f) {
            vol = (work->speed - 1.0f) * 5.142857f + 36.0f;
            pitch = (work->speed - 1.0f) * 42.857143f + 300.0f;
            HuAudFXVolSet(work->rideSe, vol);
            HuAudFXPitchSet(work->rideSe, (s16)pitch);
        }
    } else if (endOfTheLine_FinishedF == 1) {
        work->speed = 0.0f;
        if (work->rideSe != -1) {
            HuAudFXStop(work->rideSe);
            work->rideSe = -1;
        }
    }
    if (GwPlayer[work->player].stat & 1) {
        btn = endOfTheLine_ComChooseStick(obj);
    } else {
        btn = HuPadStkX[GwPlayer[work->player].pad];
    }
    dz = cosdf(obj->rot.y) * (work->speed / 1.08f);
    dx = sindf(obj->rot.y) * (work->speed / 1.08f);
    obj->trans.x += dx;
    obj->trans.z = dz + obj->trans.z;
    if (obj->trans.z < -3300.0f) {
        if (work->choice == 0) {
            if (obj->rot.y > lim[0]) {
                obj->rot.y -= 8.0f;
                if (obj->rot.y < lim[0]) {
                    obj->rot.y = lim[0];
                }
            }
        } else {
            if (obj->rot.y < lim[1]) {
                obj->rot.y += 8.0f;
                if (obj->rot.y > lim[1]) {
                    obj->rot.y = lim[1];
                }
            }
        }
        work->forkChoice = work->choice;
        espDispOff(work->pickedArrowSpr[0]);
        espDispOff(work->pickedArrowSpr[1]);
        espDispOff(work->otherArrowSpr[0]);
        espDispOff(work->otherArrowSpr[1]);
        if (work->anim == 0) {
            Hu3DMotionShiftSet(obj->model[2], HmfModelData[obj->motion[10]].motionNo, 0, 6, 0);
            work->anim = 1;
            work->animTimer = 20;
        }
    } else {
        if ((s8)btn < 0) {
            work->choice = 1;
        } else if ((s8)btn > 0) {
            work->choice = 0;
        }
        if (endOfTheLine_TimeUpF == 0 && endOfTheLine_FinishedF == 0 && (u8)MgFlowStateGet() == 2) {
            if (work->prevChoice != work->choice) {
                HuAudFXPlay(endOfTheLine_ForkSounds[work->playerNo][0]);
            }
            espDispOn(work->pickedArrowSpr[work->choice]);
            sx = sindf(work->arrowAngle) * 0.15f + 0.85f;
            espScaleSet(work->pickedArrowSpr[work->choice], sx, sindf(work->arrowAngle) * 0.15f + 0.85f);
            espPosSet(work->pickedArrowSpr[work->choice], endOfTheLine_ArrowX[work->choice] + work->playerNo * 160, 80);
            espDispOff(work->otherArrowSpr[work->choice]);
            espDispOff(work->pickedArrowSpr[work->choice ^ 1]);
            espDispOn(work->otherArrowSpr[work->choice ^ 1]);
            espPosSet(work->otherArrowSpr[work->choice ^ 1], endOfTheLine_ArrowX[work->choice ^ 1] + work->playerNo * 160, 80);
            espScaleSet(work->otherArrowSpr[work->choice ^ 1], 0.7f, 0.7f);
            work->arrowAngle += 30.0f;
            if (work->arrowAngle >= 360.0f) {
                work->arrowAngle -= 360.0f;
            }
        } else {
            espDispOff(work->pickedArrowSpr[work->choice]);
            espDispOff(work->pickedArrowSpr[work->choice ^ 1]);
            espDispOff(work->otherArrowSpr[work->choice]);
            espDispOff(work->otherArrowSpr[work->choice ^ 1]);
        }
    }
    work->prevChoice = work->choice;
    if (obj->trans.z < -4100.0f && work->cameraObj->work[1] == 1) {
        if (endOfTheLine_FinishedF == 0 && endOfTheLine_TimeUpF == 0) {
            HuAudFXPlay(endOfTheLine_ForkSounds[work->playerNo][6]);
        }
        work->cameraObj->work[1] = 0;
    }
    if (obj->trans.z < -4600.0f) {
        endOfTheLine_StartBlackFade(obj, 10);
        if (work->rideSe != -1) {
            HuSndSeFxMixSet(work->rideSe, 60);
        }
    }
    dz = cosdf(work->cartRot.y) * (work->speed / 1.08f);
    dx = sindf(work->cartRot.y) * (work->speed / 1.08f);
    work->cartPos.x += dx;
    work->cartPos.z = dz + work->cartPos.z;
    if (work->cartPos.z < -3300.0f) {
        if (work->choice == 0) {
            if (work->cartRot.y > lim[0]) {
                work->cartRot.y -= 8.0f;
                if (work->cartRot.y < lim[0]) {
                    work->cartRot.y = lim[0];
                }
            }
        } else {
            if (work->cartRot.y < lim[1]) {
                work->cartRot.y += 8.0f;
                if (work->cartRot.y > lim[1]) {
                    work->cartRot.y = lim[1];
                }
            }
        }
    }
    Hu3DModelPosSet(obj->model[1], work->cartPos.x, work->cartPos.y, work->cartPos.z);
    Hu3DModelRotSet(obj->model[1], work->cartRot.x, work->cartRot.y, work->cartRot.z);
    work->riderX = work->cartPos.x - sindf(work->cartRot.y) * 20.0f;
    work->riderZ = work->cartPos.z - cosdf(work->cartRot.y) * 20.0f;
    if (work->riderY > 0.0f) {
        work->riderY += work->riderSpeedY;
        work->riderSpeedY *= 1.15f;
        if (work->riderY < 0.0f) {
            work->riderY = 0.0f;
            work->animTimer = 7;
            Hu3DMotionAttrChange(obj->model[2], 1, 0);
            Hu3DModelAttrChange(obj->model[3], 4, 0);
            Hu3DMotionTimeSet(obj->model[3], 0.0f);
        }
    } else if (work->anim == 2) {
        if (work->animTimer == 0) {
            Hu3DMotionShiftSet(obj->model[2], HmfModelData[obj->motion[9]].motionNo, 0, 12, 2);
            work->anim = 0;
        } else {
            work->animTimer--;
        }
    }
    Hu3DModelPosSet(obj->model[3], work->riderX, work->riderY + 100.0f, work->riderZ);
    Hu3DModelPosSet(obj->model[2], work->riderX, work->riderY + 100.0f, work->riderZ);
    Hu3DModelRotSet(obj->model[2], 0.0f, work->cartRot.y, 0.0f);
    Hu3DModelPosSet(obj->model[4], work->riderX, work->cartPos.y + 100.0f + 0.0f, work->riderZ);
    if (work->fadeObj != NULL && work->fadeObj->work[1] == 0 && endOfTheLine_WinnerTeam == -1) {
        work->comDecidedF = 0;
        work->comSwitchTimer = 0;
        endOfTheLine_SceneRequest[work->playerNo] = 18;
        work->cameraObj->work[1] = 1;
        obj->func = endOfTheLine_UpdateFork;
        work->cameraObj->func = endOfTheLine_UpdateCameraFork;
    }
    if (work->anim == 1) {
        if (work->animTimer == 0) {
            Hu3DMotionShiftSet(obj->model[2], HmfModelData[obj->motion[0]].motionNo, 0, 15, 2);
            work->anim = 4;
        } else {
            work->animTimer--;
        }
    }
}

// At the fork: passes it, finishes the ride or takes the wrong way.
void endOfTheLine_UpdateFork(omObjData *obj) {
    EotlCartWork *work = obj->data;
    f32 dz;
    f32 dx;
    s16 se;

    dz = cosdf(obj->rot.y) * (work->speed / 1.08f);
    dx = sindf(obj->rot.y) * (work->speed / 1.08f);
    obj->trans.x += dx;
    obj->trans.z = dz + obj->trans.z;
    if (obj->trans.z < -650.0f) {
        endOfTheLine_StartWhiteFade(obj, 6);
        if (endOfTheLine_WinnerViewF == 0 && work->fadeSePlayedF == 0) {
            if (work->fadeSeTimer == 0) {
                HuAudFXPlay(endOfTheLine_CartSounds[work->playerNo][8]);
                work->fadeSePlayedF = 1;
            } else {
                work->fadeSeTimer--;
            }
        }
    }
    if (work->fadeObj != NULL && work->fadeObj->work[1] == 0) {
        work->choice = 0;
        work->prevChoice = 0;
        if (work->forkChoice == endOfTheLine_CorrectChoices[work->lap] || endOfTheLine_TimeUpF == 1) {
            if (endOfTheLine_TimeUpF == 1) {
                work->lap = 0;
            } else {
                work->lap++;
            }
            if (work->lap < 3) {
                endOfTheLine_SceneRequest[work->playerNo] = 33;
                Hu3DMotionCopy(obj->model[2], obj->motion[9]);
                Hu3DMotionAttrChange(obj->model[2], 2, 2);
                work->anim = 0;
                obj->func = endOfTheLine_UpdateCart;
                work->cameraObj->func = endOfTheLine_UpdateCameraChase;
            } else {
                endOfTheLine_FinishedF = 1;
                endOfTheLine_TeamFinishedF[work->playerNo] = 1;
                endOfTheLine_SceneRequest[work->playerNo] = 36;
                Hu3DMotionCopy(obj->model[2], obj->motion[0]);
                work->anim = 4;
                obj->func = NULL;
            }
        } else {
            endOfTheLine_SceneRequest[work->playerNo] = 35;
            obj->func = endOfTheLine_UpdateWrongWay;
            work->cameraObj->func = endOfTheLine_UpdateCameraWrongWay;
            Hu3DMotionCopy(obj->model[2], obj->motion[8]);
            work->anim = 3;
            if (endOfTheLine_WinnerViewF == 0) {
                se = CharFXPlayPlayer(0x286, work->player);
                HuAudFXVolSet(se, 92);
                if (work->playerNo == 0) {
                    HuAudFXPanSet(se, 32);
                } else {
                    HuAudFXPanSet(se, 96);
                }
            }
        }
    }
}

// Runs the cart down the wrong way slope, then restarts the stretch.
void endOfTheLine_UpdateWrongWay(omObjData *obj) {
    EotlCartWork *work = obj->data;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;

    endOfTheLine_UpdateStreaks(1, obj, 1000.0f, 2500.0f, 900.0f);
    dy = fabsf(sindf(work->slope));
    dist = (1.0f - dy) * work->speed;
    dy *= work->speed;
    dz = cosdf(obj->rot.y) * (dist / 1.08f);
    dx = sindf(obj->rot.y) * (dist / 1.08f);
    obj->trans.x += dx;
    obj->trans.z += dz;
    obj->trans.y += dy;
    dz = cosdf(work->cartRot.y) * (dist / 1.08f);
    dx = sindf(work->cartRot.y) * (dist / 1.08f);
    work->cartPos.x = dx + work->cartPos.x;
    work->cartPos.z = dz + work->cartPos.z;
    work->cartPos.y = dy + work->cartPos.y;
    Hu3DModelPosSet(obj->model[1], work->cartPos.x, work->cartPos.y, work->cartPos.z);
    Hu3DModelRotSet(obj->model[1], work->cartRot.x, work->cartRot.y, work->cartRot.z);
    Hu3DModelPosSet(obj->model[2], work->cartPos.x - sindf(work->cartRot.y) * 20.0f, work->cartPos.y + 100.0f, work->cartPos.z - cosdf(work->cartRot.y) * 20.0f);
    Hu3DModelRotSet(obj->model[2], work->slope, work->cartRot.y, 0.0f);
    work->speed *= 0.99f;
    if (obj->trans.z > 200.0f) {
        endOfTheLine_StartWhiteFade(obj, 8);
    }
    if (work->fadeObj != NULL && work->fadeObj->work[1] == 0) {
        work->lap = 0;
        work->choice = 0;
        endOfTheLine_SceneRequest[work->playerNo] = 97;
        work->riderSpeedY = -16.0f;
        work->cameraObj->work[1] = 1;
        Hu3DMotionCopy(obj->model[2], obj->motion[11]);
        Hu3DMotionAttrChange(obj->model[2], 1, 1);
        work->anim = 2;
        obj->func = endOfTheLine_UpdateCart;
        work->cameraObj->func = endOfTheLine_UpdateCameraChase;
    }
}

// Slows the finishing cart to a stop.
void endOfTheLine_UpdateStopping(omObjData *obj) {
    EotlCartWork *work = obj->data;
    f32 vol;
    f32 pitch;

    if (work->cameraObj->work[2] == 1) {
        obj->trans.z -= work->speed;
        work->cartPos.z -= work->speed;
        Hu3DModelPosSet(obj->model[1], work->cartPos.x, work->cartPos.y, work->cartPos.z);
        Hu3DModelRotSet(obj->model[1], work->cartRot.x, work->cartRot.y, work->cartRot.z);
        Hu3DModelPosSet(obj->model[2], work->cartPos.x, work->cartPos.y + 100.0f, work->cartPos.z);
        Hu3DModelRotSet(obj->model[2], 0.0f, work->cartRot.y, 0.0f);
        Hu3DModelPosSet(obj->model[4], work->cartPos.x, work->cartPos.y + 100.0f, work->cartPos.z);
        work->speed *= 0.968f;
        if (work->rideSe != -1 && work->speed < 8.0f) {
            vol = (work->speed - 1.0f) * 5.142857f + 36.0f;
            pitch = (work->speed - 1.0f) * 171.42857f + -600.0f;
            HuAudFXVolSet(work->rideSe, vol);
            HuAudFXPitchSet(work->rideSe, (s16)pitch);
        }
        if (work->speed < 1.0f) {
            work->speed = 0.0f;
            work->faceAngle = 180.0f;
            if (endOfTheLine_DrawF == 0) {
                HuAudFXPlay(endOfTheLine_CartSounds[0][2]);
            } else if (work->playerNo == 0) {
                HuAudFXPlay(endOfTheLine_CartSounds[1][2]);
            }
            if (work->rideSe != -1) {
                HuAudFXStop(work->rideSe);
                work->rideSe = -1;
            }
            endOfTheLine_ShowStopPuff(obj);
            if (endOfTheLine_DrawF == 0) {
                Hu3DMotionShiftSet(obj->model[2], HmfModelData[obj->motion[1]].motionNo, 0, 6, 2);
                work->step = 8;
                obj->func = endOfTheLine_UpdateRiderTurn;
            } else {
                work->step = 9;
            }
        }
    }
}

// Turns the rider around after stopping.
void endOfTheLine_UpdateRiderTurn(omObjData *obj) {
    EotlTurnView *work = obj->data;

    work->faceAngle -= 5.0f;
    if (work->faceAngle < 65.0f) {
        work->faceAngle = 65.0f;
        Hu3DMotionShiftSet(obj->model[2], HmfModelData[obj->motion[0]].motionNo, 0, 6, 2);
        work->anim = 9;
        obj->func = NULL;
    }
    Hu3DModelRotSet(obj->model[2], 0.0f, work->faceAngle, 0.0f);
}

// Gives the winner 10 coins and starts the win pose.
void endOfTheLine_SetWinner(void) {
    omObjData *obj = endOfTheLine_Carts[endOfTheLine_WinnerTeam];
    EotlRiderView *rider = obj->data;

    endOfTheLine_FlowWinner = rider->playerNo;
    GwPlayer[rider->playerNo].bonusCoin = 10;
    Hu3DMotionShiftSet(obj->model[2], HmfModelData[obj->motion[2]].motionNo, 0, 6, 0);
    CharVoicePlayPanPlayer(CharModelFileTbl[GwPlayer[rider->playerNo].chr][0] | 0x2F, -1, 0);
}

// Starts the draw pose.
void endOfTheLine_SetDrawPose(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[2], HmfModelData[obj->motion[3]].motionNo, 0, 6, 0);
    obj->func = NULL;
    MgFlowStateSet(4);
}

// Starts fading a view to black, at the end of the ride up to a fork.
void endOfTheLine_StartBlackFade(omObjData *obj, s32 speed) {
    EotlFadeView *fade = obj->data;
    EotlFadeSprites *data;

    if (fade->fadeObj == NULL) {
        fade->fadeObj = omAddObj(0x28, 0, 0, -1, endOfTheLine_UpdateBlackFade);
        fade->fadeObj->work[0] = fade->playerNo;
        fade->fadeObj->work[1] = 1;
        fade->fadeObj->work[2] = 0;
        fade->fadeObj->work[3] = speed;
        data = endOfTheLine_StageObj->data;
        espDispOn(data->blackSpr[fade->playerNo]);
        espTPLvlSet(data->blackSpr[fade->playerNo], (s16)fade->fadeObj->work[2]);
        espPosSet(data->blackSpr[fade->playerNo], endOfTheLine_ViewSpriteX[fade->playerNo] + endOfTheLine_SplitX, 120);
    }
}

// Raises the opacity of the black fade.
void endOfTheLine_UpdateBlackFade(omObjData *obj) {
    EotlFadeSprites *data = endOfTheLine_StageObj->data;

    obj->work[2] += obj->work[3];
    if (obj->work[2] >= 256) {
        obj->work[2] = 255;
        obj->work[1] = 0;
    }
    espTPLvlSet(data->blackSpr[obj->work[0]], (s16)obj->work[2]);
}

// Hides the black fade and deletes its object.
void endOfTheLine_EndBlackFade(EotlFadeOwner *args) {
    EotlSpriteView *work = endOfTheLine_StageObj->data;

    espDispOff(work->blackSpr[args->playerNo]);
    omDelObj(args->fadeObj);
    args->fadeObj = NULL;
}

// Starts fading a view to white (past the fork and at the end of the wrong way slope) and sets the
// timer of the sound that UpdateFork plays.
void endOfTheLine_StartWhiteFade(omObjData *obj, s32 speed) {
    EotlFadeView *fade = obj->data;
    EotlFadeSprites *data;

    if (fade->fadeObj == NULL) {
        fade->fadeObj = omAddObj(0x28, 0, 0, -1, endOfTheLine_UpdateWhiteFade);
        fade->fadeObj->work[0] = fade->playerNo;
        fade->fadeObj->work[1] = 1;
        fade->fadeObj->work[2] = 0;
        fade->fadeObj->work[3] = speed;
        fade->fadeSeTimer = 15;
        fade->fadeSePlayedF = 0;
        data = endOfTheLine_StageObj->data;
        espDispOn(data->whiteSpr[fade->playerNo]);
        espTPLvlSet(data->whiteSpr[fade->playerNo], (s16)fade->fadeObj->work[2]);
        espPosSet(data->whiteSpr[fade->playerNo], endOfTheLine_ViewSpriteX[fade->playerNo] + endOfTheLine_SplitX, 120);
    }
}

// Raises the opacity of the white fade.
void endOfTheLine_UpdateWhiteFade(omObjData *obj) {
    EotlFadeSprites *data = endOfTheLine_StageObj->data;

    obj->work[2] += obj->work[3];
    if (obj->work[2] >= 256) {
        obj->work[2] = 255;
        obj->work[1] = 0;
    }
    espTPLvlSet(data->whiteSpr[obj->work[0]], (s16)obj->work[2]);
}

// Hides the white fade and deletes its object.
void endOfTheLine_EndWhiteFade(EotlFadeOwner *args) {
    EotlSpriteView *work = endOfTheLine_StageObj->data;

    espDispOff(work->whiteSpr[args->playerNo]);
    omDelObj(args->fadeObj);
    args->fadeObj = NULL;
}

// Stick value for a COM rider, by skill. When both riders are COM, one random team always
// chooses right and the other misses the third fork.
s16 endOfTheLine_ComChooseStick(omObjData *obj) {
    s16 stick[2];
    EotlCartWork *work;
    u16 dir;
    s32 level;

    stick[0] = 50;
    stick[1] = -50;
    work = obj->data;
    if (work->lap == 3) {
        return 50;
    }
    level = GwPlayer[work->player].cpu_difficulty;
    if (obj->trans.z < -3200.0f) {
        if (work->comDecidedF == 0) {
            work->comDecidedF = 1;
            switch (level) {
                case 0:
                    if (rand8() < 190) {
                        dir = endOfTheLine_CorrectChoices[work->lap] ^ 1;
                    } else {
                        dir = endOfTheLine_CorrectChoices[work->lap];
                    }
                    break;
                case 1:
                    if (rand8() < 128) {
                        dir = (rand8() & 0x80) >> 7;
                    } else {
                        dir = endOfTheLine_CorrectChoices[work->lap];
                    }
                    break;
                case 2:
                    if (work->choiceMemory[work->lap] != -1) {
                        if (rand8() < 220) {
                            dir = endOfTheLine_CorrectChoices[work->lap];
                        } else {
                            dir = endOfTheLine_CorrectChoices[work->lap] ^ 1;
                        }
                    } else {
                        dir = (rand8() & 0x80) >> 7;
                    }
                    break;
                case 3:
                    if (work->choiceMemory[work->lap] != -1) {
                        if (rand8() < 220) {
                            dir = endOfTheLine_CorrectChoices[work->lap];
                        } else {
                            dir = endOfTheLine_CorrectChoices[work->lap] ^ 1;
                        }
                    } else {
                        dir = (rand8() & 0x80) >> 7;
                    }
                    break;
            }
            if (endOfTheLine_ComTeamCount != 0) {
                if (endOfTheLine_ComSmartTeam == work->playerNo) {
                    dir = endOfTheLine_CorrectChoices[work->lap];
                } else if (work->lap == 2) {
                    dir = endOfTheLine_CorrectChoices[2] ^ 1;
                }
            }
            work->comChoice = dir;
            work->choiceMemory[work->lap] = dir;
        } else {
            return stick[work->comChoice];
        }
    }
    if (work->comDecidedF == 0) {
        if (work->comSwitchTimer != 0) {
            work->comSwitchTimer--;
        } else {
            work->comChoice = (rand8() & 0x80) >> 7;
            work->comSwitchTimer = rand8() % 30 + 10;
        }
    }
    return stick[work->comChoice];
}

// Opening wipe, then starts the cart sounds.
void endOfTheLine_UpdateOpening(omObjData *obj) {
    EotlCartSeView *cart;
    s32 i;

    switch (endOfTheLine_OpeningStep) {
        case 0:
            WipeCreateIn(0xFF, 0x10);
            endOfTheLine_OpeningStep = 1;
            break;
        case 1:
            if (WipeStatGet() != 0) {
                break;
            }
            obj->work[1] = 1;
            if (obj->work[0] == 1) {
                omDelObj(obj);
                endOfTheLine_OpeningObj = 0;
                MgFlowStateSet(1);
            }
            for (i = 0; i < 2; i++) {
                cart = endOfTheLine_Carts[i]->data;
                if (cart->rideSe == -1) {
                    cart->rideSe = HuAudFXPlay(endOfTheLine_CartSounds[i][0]);
                    cart->rideSeVol = 0x48;
                    HuAudFXVolSet(cart->rideSe, 0x48);
                    HuAudFXPitchSet(cart->rideSe, 0x258);
                    HuSndSeFxMixSet(cart->rideSe, 0x16);
                }
            }
            break;
    }
}

// Waits for the cart to stop, then plays the result poses.
void endOfTheLine_UpdateEnding(void) {
    EotlEndingView *work = endOfTheLine_Carts[endOfTheLine_WinnerTeam]->data;

    switch (endOfTheLine_EndingStep) {
        case 0:
            if (work->step == 8) {
                endOfTheLine_EndingStep = 1;
                work->cameraObj->func = endOfTheLine_UpdateCameraZoomIn;
            }
            break;
        case 1:
            if (work->step == 9) {
                if (endOfTheLine_DrawF == 0) {
                    endOfTheLine_SetWinner();
                } else {
                    endOfTheLine_SetDrawPose(endOfTheLine_Carts[0]);
                    endOfTheLine_SetDrawPose(endOfTheLine_Carts[1]);
                }
                MgFlowStateSet(4);
                endOfTheLine_EndingStep = 2;
            }
            break;
        case 2:
            break;
        case 3:
            if (mgWinMesF == 1) {
                endOfTheLine_SetDrawPose(endOfTheLine_Carts[0]);
                endOfTheLine_SetDrawPose(endOfTheLine_Carts[1]);
            }
            break;
    }
}

// Camera that follows the rider in the opening.
void endOfTheLine_UpdateCameraOpening(omObjData *obj) {
    omObjData *parent = (omObjData *)obj->work[0];
    EotlPlayerWork *work = parent->data;
    s32 index = work->playerNo;

    endOfTheLine_CameraTargets[index].x = work->riderPos.x;
    endOfTheLine_CameraTargets[index].y = work->riderPos.y + 0.0f;
    endOfTheLine_CameraTargets[index].z = work->riderPos.z;
    endOfTheLine_CameraEyes[index].x = work->riderPos.x;
    endOfTheLine_CameraEyes[index].y = 200.0f;
    endOfTheLine_CameraEyes[index].z = endOfTheLine_CameraTargets[index].z - 1000.0f;
}

// Camera above the cart while its rider comes down.
void endOfTheLine_UpdateCameraFlung(omObjData *obj) {
    omObjData *parent = (omObjData *)obj->work[0];
    EotlCameraView *work = parent->data;
    s32 index = work->playerNo;

    if (obj->work[1] == 1) {
        endOfTheLine_CameraTargets[index].x = parent->trans.x;
        endOfTheLine_CameraTargets[index].y = parent->trans.y + 200.0f;
        endOfTheLine_CameraTargets[index].z = parent->trans.z;
        endOfTheLine_CameraEyes[index].x = parent->trans.x;
        endOfTheLine_CameraEyes[index].y = endOfTheLine_CameraTargets[index].y + 700.0f;
        endOfTheLine_CameraEyes[index].z = endOfTheLine_CameraTargets[index].z + 600.0f;
    }
}

// Camera that eases back behind the cart.
void endOfTheLine_UpdateCameraSettle(omObjData *obj) {
    omObjData *parent = (omObjData *)obj->work[0];
    EotlSettleView *work = parent->data;
    EotlSettleData *orbit = work->cameraObj->data;
    s32 index = work->playerNo;

    if (obj->work[1] == 1) {
        if (orbit->timer != 0) {
            endOfTheLine_StageObj->work[0] = 1;
            parent->func = endOfTheLine_UpdateCart;
            endOfTheLine_CameraTargets[index].x = parent->trans.x;
            endOfTheLine_CameraTargets[index].y = parent->trans.y + 200.0f;
            endOfTheLine_CameraTargets[index].z = parent->trans.z;
            orbit->offsetY += orbit->stepY;
            orbit->offsetZ += orbit->stepZ;
            endOfTheLine_CameraEyes[index].y = parent->trans.y + 200.0f + orbit->offsetY;
            endOfTheLine_CameraEyes[index].z = parent->trans.z + orbit->offsetZ;
            orbit->timer--;
        } else {
            work->cameraObj->func = endOfTheLine_UpdateCameraChase;
            endOfTheLine_UpdateCameraChase(obj);
        }
    }
}

// Camera behind and above the cart.
void endOfTheLine_UpdateCameraChase(omObjData *obj) {
    omObjData *parent = (omObjData *)obj->work[0];
    EotlCameraView *work = parent->data;
    s32 index = work->playerNo;

    if (obj->work[1] == 1) {
        endOfTheLine_CameraTargets[index].x = parent->trans.x;
        endOfTheLine_CameraTargets[index].y = parent->trans.y + 200.0f;
        endOfTheLine_CameraTargets[index].z = parent->trans.z;
        endOfTheLine_CameraEyes[index].x = parent->trans.x;
        endOfTheLine_CameraEyes[index].y = endOfTheLine_CameraTargets[index].y + 500.0f;
        endOfTheLine_CameraEyes[index].z = endOfTheLine_CameraTargets[index].z + 1000.0f;
    }
}

// Low camera at the fork.
void endOfTheLine_UpdateCameraFork(omObjData *obj) {
    omObjData *parent = (omObjData *)obj->work[0];
    EotlCameraView *work = parent->data;
    s32 index = work->playerNo;

    if (obj->work[1] == 1) {
        endOfTheLine_CameraTargets[index].x = parent->trans.x;
        endOfTheLine_CameraTargets[index].y = 0.0f;
        endOfTheLine_CameraTargets[index].z = parent->trans.z;
        endOfTheLine_CameraEyes[index].x = parent->trans.x;
        endOfTheLine_CameraEyes[index].y = 0.0f;
        endOfTheLine_CameraEyes[index].z = endOfTheLine_CameraTargets[index].z + 10.0f;
    }
}

// Fixed camera that watches the wrong way slope.
void endOfTheLine_UpdateCameraWrongWay(omObjData *obj) {
    omObjData *parent = (omObjData *)obj->work[0];
    s32 index = *(u16 *)parent->data;

    if (obj->work[1] == 1) {
        endOfTheLine_CameraTargets[index].x = parent->trans.x;
        endOfTheLine_CameraTargets[index].y = parent->trans.y + 100.0f;
        endOfTheLine_CameraTargets[index].z = parent->trans.z;
    }
    endOfTheLine_CameraEyes[index].x = -2200.0f;
    endOfTheLine_CameraEyes[index].y = -1100.0f;
    endOfTheLine_CameraEyes[index].z = 700.0f;
}

// Widens the winner's view to the full screen.
void endOfTheLine_UpdateCameraWinner(omObjData *obj) {
    s32 idx;
    EotlMainWork *main;
    EotlCameraView *other;
    EotlRect *scissor;
    EotlRect *view;
    s16 w;

    idx = ((EotlCameraView *)((omObjData *)obj->work[0])->data)->playerNo;
    main = endOfTheLine_StageObj->data;
    other = endOfTheLine_Carts[idx ^ 1]->data;
    if (obj->work[2] == 0) {
        endOfTheLine_WinnerViewF = 1;
        view = &endOfTheLine_Viewports[idx];
        scissor = &endOfTheLine_Scissors[idx];
        if (idx == 0) {
            endOfTheLine_SplitX += 4.0f;
            if (endOfTheLine_SplitX >= 320.0f) {
                endOfTheLine_SplitX = 320.0f;
                obj->work[2] = 1;
            }
            espPosSet(main->goalSpr[idx], endOfTheLine_SplitX - 160.0f, 120);
            espPosSet(main->goalSpr[1], endOfTheLine_SplitX + 160.0f, 120);
            espPosSet(main->drawSpr[2], endOfTheLine_SplitX, 120);
            espPosSet(main->backSpr[other->playerNo + 4], endOfTheLine_ViewSpriteX[other->playerNo] + endOfTheLine_SplitX, 120);
            espPosSet(main->backSpr[other->playerNo + 2], endOfTheLine_ViewSpriteX[other->playerNo] + endOfTheLine_SplitX, 120);
            espPosSet(main->backSpr[other->playerNo], endOfTheLine_ViewSpriteX[other->playerNo] + endOfTheLine_SplitX, 120);
            scissor->x1 = scissor->x1 + 4.0f;
            ScissorSet(idx, scissor->x0, scissor->y0, scissor->x1, scissor->y1);
            ScissorSet(1, scissor->x1 + 1, endOfTheLine_Scissors[1].y0, endOfTheLine_Scissors[1].x1, endOfTheLine_Scissors[1].y1);
            w = view->x1 + (endOfTheLine_SplitX - 160.0f) * 320.0f / 159.0f;
            ViewportSet(idx, view->x0, view->y0, 511.0f, w, view->y1, 511.0f);
        } else {
            endOfTheLine_SplitX -= 4.0f;
            if (endOfTheLine_SplitX <= 0.0f) {
                endOfTheLine_SplitX = 0.0f;
                obj->work[2] = 1;
            }
            espPosSet(main->goalSpr[idx], endOfTheLine_SplitX + 160.0f, 120);
            espPosSet(main->goalSpr[0], endOfTheLine_SplitX - 160.0f, 120);
            espPosSet(main->drawSpr[2], endOfTheLine_SplitX, 120);
            espPosSet(main->backSpr[other->playerNo + 4], endOfTheLine_ViewSpriteX[other->playerNo] + endOfTheLine_SplitX, 120);
            espPosSet(main->backSpr[other->playerNo + 2], endOfTheLine_ViewSpriteX[other->playerNo] + endOfTheLine_SplitX, 120);
            espPosSet(main->backSpr[other->playerNo], endOfTheLine_ViewSpriteX[other->playerNo] + endOfTheLine_SplitX, 120);
            scissor->x0 = scissor->x0 - 4.0f;
            ScissorSet(idx, scissor->x0, scissor->y0, scissor->x1, scissor->y1);
            ScissorSet(0, endOfTheLine_Scissors[0].x0, endOfTheLine_Scissors[0].y0, endOfTheLine_Scissors[1].x0 - 1, endOfTheLine_Scissors[0].y1);
            w = view->x1 - (160.0f - endOfTheLine_SplitX) * 320.0f / 159.0f;
            ViewportSet(idx, view->x0, view->y0, 511.0f, w, view->y1, 511.0f);
        }
    }
    endOfTheLine_UnusedC668 = 1.0f;
    endOfTheLine_CameraTargets[idx].x = 400.0f;
    endOfTheLine_CameraTargets[idx].y = 400.0f;
    endOfTheLine_CameraTargets[idx].z = 0.0f;
    endOfTheLine_CameraEyes[idx].x = 1660.0f;
    endOfTheLine_CameraEyes[idx].y = 1030.0f;
    endOfTheLine_CameraEyes[idx].z = 810.0f;
    espScaleSet(main->goalSpr[idx], 1.0f, 1.0f);
    Hu3DCamSetPerspective(idx, 33.0f, 80.0f, 20000.0f);
}

// Slowly moves the winner's camera closer.
void endOfTheLine_UpdateCameraZoomIn(omObjData *obj) {
    omObjData *parent = (omObjData *)obj->work[0];
    EotlCameraView *work = parent->data;
    s32 idx = work->playerNo;
    EotlMainWork *main = endOfTheLine_StageObj->data;

    if (endOfTheLine_WinnerZoom > 0.9f) {
        endOfTheLine_WinnerZoom -= 0.01f;
    }
    endOfTheLine_CameraTargets[idx].x = 400.0f;
    endOfTheLine_CameraTargets[idx].y = 400.0f;
    endOfTheLine_CameraTargets[idx].z = 0.0f;
    endOfTheLine_CameraEyes[idx].x = endOfTheLine_WinnerZoom * 1660.0f;
    endOfTheLine_CameraEyes[idx].y = endOfTheLine_WinnerZoom * 1030.0f;
    endOfTheLine_CameraEyes[idx].z = endOfTheLine_WinnerZoom * 810.0f;
    espScaleSet(main->goalSpr[idx], 1.0f - endOfTheLine_WinnerZoom + 1.0f, 1.0f - endOfTheLine_WinnerZoom + 1.0f);
}

// Sets the finish camera.
void endOfTheLine_SetCameraFinish(omObjData *obj) {
    omObjData *parent = (omObjData *)obj->work[0];
    EotlCameraView *work = parent->data;
    s32 idx = work->playerNo;
    EotlMainWork *main = endOfTheLine_StageObj->data;

    endOfTheLine_CameraTargets[idx].x = 400.0f;
    endOfTheLine_CameraTargets[idx].y = 400.0f;
    endOfTheLine_CameraTargets[idx].z = 0.0f;
    endOfTheLine_CameraEyes[idx].x = 1660.0f;
    endOfTheLine_CameraEyes[idx].y = 1030.0f;
    endOfTheLine_CameraEyes[idx].z = 810.0f;
    espScaleSet(main->goalSpr[idx], 1.0f, 1.0f);
    Hu3DCamSetPerspective(idx, 33.0f, 80.0f, 20000.0f);
    obj->work[2] = 1;
}

// Applies both cameras.
void endOfTheLine_UpdateCameras(omObjData *obj) {
    u32 i;

    for (i = 0; i < obj->work[0]; i++) {
        Hu3DCamSetPositionOrientation((s16)i, &endOfTheLine_CameraEyes[i], &endOfTheLine_CameraTargets[i], &endOfTheLine_CameraUps[i]);
        Hu3DCamUpdateMtx((s16)i);
    }
}

// Places the five speed scenery models between a point and the camera.
void endOfTheLine_UpdateStreaks(u16 type, omObjData *obj, f32 x, f32 y, f32 z) {
    Vec at;
    Vec eye;
    Vec pos;
    f32 len;
    s32 index = *(u16 *)obj->data;
    s32 i;

    eye.x = endOfTheLine_CameraEyes[index].x - x;
    eye.y = endOfTheLine_CameraEyes[index].y - y;
    eye.z = endOfTheLine_CameraEyes[index].z - z;
    len = HuSqrtf(eye.x * eye.x + eye.y * eye.y + eye.z * eye.z);
    eye.x /= len;
    eye.y /= len;
    eye.z /= len;
    at.x = endOfTheLine_CameraTargets[index].x - x;
    at.y = endOfTheLine_CameraTargets[index].y - y;
    at.z = endOfTheLine_CameraTargets[index].z - z;
    len = HuSqrtf(at.x * at.x + at.y * at.y + at.z * at.z);
    at.x /= len;
    at.y /= len;
    at.z /= len;
    at.x = eye.x * endOfTheLine_StreakBlend[type].x + (1.0f - endOfTheLine_StreakBlend[type].x) * at.x;
    at.y = eye.y * endOfTheLine_StreakBlend[type].y + (1.0f - endOfTheLine_StreakBlend[type].y) * at.y;
    at.z = eye.z * endOfTheLine_StreakBlend[type].z + (1.0f - endOfTheLine_StreakBlend[type].z) * at.z;
    for (i = 0; i < 5; i++) {
        pos.x = x + at.x * endOfTheLine_StreakDistances[type][i];
        pos.y = y + at.y * endOfTheLine_StreakDistances[type][i];
        pos.z = z + at.z * endOfTheLine_StreakDistances[type][i];
        Hu3DModelPosSet(endOfTheLine_StageObj->model[i * 2 + 20 + index], pos.x, pos.y, pos.z);
        Hu3DModelScaleSet(endOfTheLine_StageObj->model[i * 2 + 20 + index], endOfTheLine_StreakScales[type][i], endOfTheLine_StreakScales[type][i], endOfTheLine_StreakScales[type][i]);
    }
}

// Creates the two steam puffs shown as the carts stop.
void endOfTheLine_CreateStopPuffs(void) {
    omObjData *obj;
    s32 i;

    for (i = 0; i < 2; i++) {
        obj = omAddObj(0x28, 1, 0, -1, NULL);
        endOfTheLine_StopPuffs[i] = obj;
        obj->model[0] = ModelRead3(0x540012, 0xA8D);
    }
}

// Shows the steam puff beside a cart that has stopped.
void endOfTheLine_ShowStopPuff(omObjData *obj) {
    u16 idx = *(u16 *)obj->data;

    omSetTra(endOfTheLine_StopPuffs[idx], obj->trans.x + 150.0f, obj->trans.y + 50.0f, obj->trans.z + 100.0f);
    omSetSca(endOfTheLine_StopPuffs[idx], 3.0f, 3.0f, 3.0f);
    Hu3DModelAttrChange(endOfTheLine_StopPuffs[idx]->model[0], 4, 0);
    Hu3DModelCameraSet(endOfTheLine_StopPuffs[idx]->model[0], endOfTheLine_ViewMasks[idx]);
    Hu3DMotionAttrChange(endOfTheLine_StopPuffs[idx]->model[0], 2, 2);
    endOfTheLine_StopPuffs[idx]->func = (void (*)(omObjData *))endOfTheLine_StopPuffIdle;
}

// Does nothing.
void endOfTheLine_StopPuffIdle(void) {
}
