#include "common.h"
#include "overlays/minigame.h"
#include "treadmillGrill.h"

// Overlay entry: creates the camera, stage, players and rim fireballs.
void treadmillGrill_OverlayMain(void) {
    u8 cam;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 0x40);
    HmfSprInit(32);
    omInitObjMan(30, 0);
    omSysObjInit();
    omCameraInit(1);
    cam = omCameraViewAdd();
    ScissorSet(cam, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cam, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 20.0f, 80.0f, 8000.0f);
    HmfLightDirSet(1, -35.0f, -114.0f, -3.0f);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    MgPhysicsInit();
    D_800EB77C_minigame = 0;
    MgShadowTypeSet(0);
    MgStageObjSet(D_800EBE28_minigame);
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = omAddObj(1, 1, 0, -1, treadmillGrill_InitCamera);
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = omAddObj(1, 16, 0, -1, treadmillGrill_InitStage);
    D_800EC598_minigame[(u16)D_800EC280_minigame++] = omAddObj(3, 16, 60, -1, treadmillGrill_InitPlayer1);
    D_800EC598_minigame[(u16)D_800EC280_minigame++] = omAddObj(3, 16, 60, -1, treadmillGrill_InitPlayer2);
    D_800EC598_minigame[(u16)D_800EC280_minigame++] = omAddObj(3, 16, 60, -1, treadmillGrill_InitPlayer3);
    D_800EC598_minigame[(u16)D_800EC280_minigame++] = omAddObj(3, 16, 60, -1, treadmillGrill_InitPlayer4);
    D_800EBE70_minigame[(u16)D_800EC1B8_minigame++] = omAddObj(2, 2, 0, -1, treadmillGrill_InitRimObj);
    D_800EBE70_minigame[(u16)D_800EC1B8_minigame++] = omAddObj(2, 2, 0, -1, treadmillGrill_InitRimObj);
    D_800EBE70_minigame[(u16)D_800EC1B8_minigame++] = omAddObj(2, 2, 0, -1, treadmillGrill_InitRimObj);
    D_800EBE70_minigame[(u16)D_800EC1B8_minigame++] = omAddObj(2, 2, 0, -1, treadmillGrill_InitRimObj);
    D_800EBE70_minigame[(u16)D_800EC1B8_minigame++] = omAddObj(2, 2, 0, -1, treadmillGrill_InitRimObj);
    D_800EBE70_minigame[(u16)D_800EC1B8_minigame++] = omAddObj(2, 2, 0, -1, treadmillGrill_InitRimObj);
    D_800EBE70_minigame[(u16)D_800EC1B8_minigame++] = omAddObj(2, 2, 0, -1, treadmillGrill_InitRimObj);
    D_800EBE70_minigame[(u16)D_800EC1B8_minigame++] = omAddObj(2, 2, 0, -1, treadmillGrill_InitRimObj);
    D_800EBE70_minigame[(u16)D_800EC1B8_minigame++] = omAddObj(2, 2, 0, -1, treadmillGrill_InitRimObj);
    D_800EBE70_minigame[(u16)D_800EC1B8_minigame++] = omAddObj(2, 2, 0, -1, treadmillGrill_InitRimObj);
    D_800EBE70_minigame[(u16)D_800EC1B8_minigame++] = omAddObj(2, 2, 0, -1, treadmillGrill_InitRimObj);
    D_800EBE70_minigame[(u16)D_800EC1B8_minigame++] = omAddObj(2, 2, 0, -1, treadmillGrill_InitRimObj);
    D_800EBE70_minigame[(u16)D_800EC1B8_minigame++] = omAddObj(2, 2, 0, -1, treadmillGrill_InitRimObj);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    D_800EB73C_minigame = 10.0f;
    WipeCreateIn(0xFF, 16);
    MgFlowInit(&treadmillGrill_FlowData);
    D_800EB930_minigame = 53;
    D_800EB932_minigame = 20;
    HmfLightDirSet(1, 86.0f, 45.0f, 74.0f);
    treadmillGrill_LoadFireballModels();
}

// Leaves the overlay once the fade has finished.
void treadmillGrill_ExitAfterFade(void) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}

// The fireballs around the edge pop up one after another.
void treadmillGrill_UpdateIntro(omObjData *obj) {
    omObjData *part;
    f32 scale;
    s32 i;

    if (WipeStatGet() == 0) {
        treadmillGrill_SetRimPositions(obj);
        for (i = 0; i < (u16)D_800EC1B8_minigame; i++) {
            part = D_800EBE70_minigame[i];
            part->trans.x = treadmillGrill_RimPositions[i].x;
            part->trans.y = treadmillGrill_RimPositions[i].y;
            part->trans.z = treadmillGrill_RimPositions[i].z;
            part->rot.y = atan2df(-part->trans.x, -part->trans.z);
            scale = treadmillGrill_RimScales[i] += 0.125f;
            if (scale > 2.3f) {
                scale = 2.3f;
            }
            if (scale < 0.0f) {
                scale = 0.0f;
            }
            part->scale.x = part->scale.y = part->scale.z = scale;
            if (scale > 1.0f && treadmillGrill_RimSoundF[i] == 0) {
                HuAudFXPlay(0x39F);
                treadmillGrill_RimSoundF[i]++;
            }
        }
    }
}

// Shrinks the belt fireballs away after the game.
void treadmillGrill_ShrinkFireballs(omObjData *obj) {
    s32 i;
    f32 scale;

    for (i = 0; i < 3; i++) {
        scale = HmfModelData[obj->model[i + 10]].scale.x;
        scale -= 0.1f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        Hu3DModelScaleSet(obj->model[i + 10], scale, scale, scale);
        Hu3DModelScaleSet(obj->model[i + 13], scale, scale, scale);
    }
}

// Ends the game when one player is left, and pays the winner.
void treadmillGrill_UpdateJudge(omObjData *obj) {
    s32 winner = 0;
    s32 alive;
    s32 i;
    omObjData *player;
    TGPlayerWork *work;

    if (omPauseChk() + D_800D6A90_main != 0) {
        return;
    }
    alive = 0;
    for (i = 0; i < D_800EC280_minigame; i++) {
        if (treadmillGrill_OutF[i] == 0) {
            alive++;
            winner = i;
        }
    }
    switch (MgFlowUpdate()) {
        case 0:
            if (MgFlowTimeGet() == 10) {
                HuAudSeqPlay(0);
            }
            break;
        case 2:
            if (alive < 2) {
                MgFlowStateSet(3);
            }
            break;
        case 3:
            if (alive != 1) {
                treadmillGrill_FlowData.resultType = 4;
            } else {
                treadmillGrill_FlowData.winner = winner;
                treadmillGrill_FlowData.resultType = 0;
            }
            break;
        case 4:
            if (D_800EB934_minigame == 1) {
                if ((u8)treadmillGrill_FlowData.resultType == 4) {
                    for (i = 0; i < 4; i++) {
                        player = D_800EC598_minigame[i];
                        if (treadmillGrill_OutF[i] == 0) {
                            MgPlayerMotionForce(player, 0xE);
                        }
                    }
                } else {
                    player = D_800EC598_minigame[winner];
                    MgPlayerMotionForce(player, 0xD);
                    work = player->data;
                    GwPlayer[work->player].bonusCoin += 10;
                    CharVoicePlay(D_800A178C_main[GwPlayer[work->player].chr][0] | 0x2F);
                }
            }
            break;
        case 5:
            WipeCreateOut(0, 0x14);
            obj->func = treadmillGrill_ExitAfterFade;
            break;
    }
    for (i = 0; i < D_800EC280_minigame; i++) {
        ((TGPlayerWork *)D_800EC598_minigame[i]->data)->camDir = CRot.y;
    }
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 0x14);
        HuAudSeqFadeOut(0x1E);
        HuAudFXFadeOutAll(0x1E);
        obj->func = treadmillGrill_ExitAfterFade;
    }
    Center.y = 150.0f;
    Center.z = -350.0f;
}

// Sets up the camera and its object.
void treadmillGrill_InitCamera(omObjData *obj) {
    TreadmillCameraWork *work;

    obj->model[0] = ModelRead(0x360005, 0xA9);
    obj->trans.x = 100.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -1200.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(sizeof(TreadmillCameraWork), 0x7918);
    obj->data = work;
    memset(work, 0, sizeof(TreadmillCameraWork));
    obj->func = treadmillGrill_UpdateJudge;
    work->unused03 = 1;
    CZoom = 3736.0f;
    CRot.x = 319.0f;
    CRot.y = 0.0f;
    Center.x = 0.0f;
    Center.y = 50.0f;
    Center.z = -350.0f;
    func_800E147C_minigame(obj);
    MgObjBoxSet(obj, 0.0f, -1500.0f, -1500.0f, 1500.0f, 1500.0f);
    MgFloorSlowdownSet(obj, 0.2f);
    MgFloorGripSet(obj, D_800EB73C_minigame);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->unused04 = 0;
    Hu3DModelObjAllAttrChange(obj->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    omSetStatBit(obj, 0xA0);
}

// Creates the belts, rollers and belt fireballs.
void treadmillGrill_InitStage(omObjData *obj) {
    TreadmillStageWork *work;

    D_800D51FC_main = 1.0f;
    D_800D5410_main = 1.0f;
    obj->model[0] = ModelRead(0x360000, 0xAA9);
    obj->model[1] = ModelRead(0x360001, 0xAA9);
    obj->model[2] = ModelRead(0x360000, 0xAA9);
    obj->model[3] = ModelRead(0x360001, 0xAA9);
    obj->model[4] = ModelRead(0x360002, 0xA99);
    obj->model[5] = ModelRead(0x360003, 0xA99);
    obj->model[6] = ModelRead(0x360003, 0xA99);
    obj->model[7] = ModelRead(0x360004, 0xA99);
    obj->model[8] = ModelRead(0x360004, 0xA99);
    D_800D51FC_main = 1.0f;
    D_800D5410_main = 1.0f;
    obj->model[9] = ModelRead(0x360006, 0x299);
    obj->model[10] = treadmillGrill_FireballModels[treadmillGrill_NextModel++];
    obj->model[11] = treadmillGrill_FireballModels[treadmillGrill_NextModel++];
    obj->model[12] = treadmillGrill_FireballModels[treadmillGrill_NextModel++];
    Hu3DModelObjAllAttrChange(obj->model[10], 0x70000000, 0);
    Hu3DModelObjAllAttrChange(obj->model[11], 0x70000000, 0);
    Hu3DModelObjAllAttrChange(obj->model[12], 0x70000000, 0);
    Hu3DMotionTrackOff(obj->model[10], HmfModelData[obj->model[10]].unk02, treadmillGrill_EyesPartName, 0x4C, 0x46);
    Hu3DMotionTrackOff(obj->model[11], HmfModelData[obj->model[11]].unk02, treadmillGrill_EyesPartName, 0x4C, 0x46);
    Hu3DMotionTrackOff(obj->model[12], HmfModelData[obj->model[12]].unk02, treadmillGrill_EyesPartName, 0x4C, 0x46);
    // the shadow under each belt fireball: its texture is named "kage", Japanese for shadow
    obj->model[13] = ModelRead(0x360007, 0xAC9);
    obj->model[14] = Hu3DModelLink(obj->model[13]);
    obj->model[15] = Hu3DModelLink(obj->model[13]);
    Hu3DModelObjAllAttrChange(obj->model[13], 0x80000000, 0x80000000);
    Hu3DModelObjAllAttrChange(obj->model[14], 0x80000000, 0x80000000);
    Hu3DModelObjAllAttrChange(obj->model[15], 0x80000000, 0x80000000);
    Hu3DModelRemakeStatic(obj->model[13]);
    Hu3DModelRemakeStatic(obj->model[14]);
    Hu3DModelRemakeStatic(obj->model[15]);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    obj->rot.y = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = obj->data = HuMemAllocTag(sizeof(TreadmillStageWork), 0x7918);
    memset(work, 0, sizeof(TreadmillStageWork));
    obj->func = treadmillGrill_UpdateStage;
    work->unused03 = 1;
    MgObjBoxWallSet(obj, 250.0f, 250.0f, -550.0f, -1050.0f, 550.0f, 150.0f);
    Hu3DModelObjAllAttrChange(obj->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    Hu3DModelObjAllAttrChange(obj->model[2], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[2]);
    Hu3DModelVtxBufferCopy(obj->model[2]);
    Hu3DModelObjAllAttrChange(obj->model[3], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[3]);
    Hu3DModelVtxBufferCopy(obj->model[3]);
    Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, -300.0f);
    Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, -600.0f);
    Hu3DModelPosSet(obj->model[3], 0.0f, 0.0f, -900.0f);
    func_800E147C_minigame(obj);
    MgFloorSlowdownSet(obj, 0.3f);
    MgFloorTiltScaleSet(obj, 15.0f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    work->unused04 = 1;
    Hu3DModelPosSet(obj->model[4], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[5], 480.0f, 150.0f, 165.0f);
    Hu3DModelPosSet(obj->model[6], -480.0f, 150.0f, 165.0f);
    Hu3DModelPosSet(obj->model[7], 430.0f, 220.0f, 155.0f);
    Hu3DModelPosSet(obj->model[8], -430.0f, 220.0f, 155.0f);
    Hu3DModelPosSet(obj->model[9], 0.0f, 0.0f, -450.0f);
    Hu3DModelScaleSet(obj->model[9], 1.1f, 1.0f, 0.8f);
    omSetStatBit(obj, 0xA0);
    treadmillGrill_ScaleBeltTexture(obj);
}

// Creates one player's models, motions and collision callbacks.
void treadmillGrill_InitPlayer(omObjData *obj, s32 dirFile, s32 modelFile, s32 playerNo, f32 x, f32 y, f32 z) {
    TGPlayerWork *work;
    s32 chr;
    s32 i;
    s32 attr;

    attr = 0xA99;
    D_800D51FC_main = 1.0f;
    D_800D5410_main = 1.0f;
    MgPlayerCreate(obj, dirFile, modelFile, playerNo, attr, attr);
    work = obj->data;
    chr = GwPlayer[work->player].chr;
    D_800D51FC_main = 1.0f;
    D_800D5410_main = 1.0f;
    obj->model[3] = ModelRead3(3, 0x89D);
    obj->model[4] = ModelRead3(4, 0x89D);
    obj->model[6] = ModelRead3(5, 0x89D);
    obj->model[5] = ModelRead3(6, 0x89D);
    obj->model[7] = ModelRead3(8, 0x89D);
    obj->model[8] = ModelRead3(7, 0x89D);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 5, HuCharDataIdGet(chr, 3), 0, 0);
    MgPlayerMotionRegisterData(obj, 1, HuCharDataIdGet(chr, 1), 1, 0);
    MgPlayerMotionRegisterData(obj, 2, HuCharDataIdGet(chr, 2), 1, 0);
    MgPlayerMotionRegisterData(obj, 6, HuCharDataIdGet(chr, 4), 1, 0x13);
    MgPlayerMotionRegisterData(obj, 8, HuCharDataIdGet(chr, 6), 1, 0x1B);
    MgPlayerMotionRegisterData(obj, 0x11, HuCharDataIdGet(chr, 0xE), 1, 0xF);
    MgPlayerMotionRegisterData(obj, 0x20, HuCharDataIdGet(chr, 0x22), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x12, HuCharDataIdGet(chr, 0xF), 2, 0);
    MgPlayerMotionRegisterData(obj, 0x15, HuCharDataIdGet(chr, 0x1F), 0, 0);
    MgPlayerMotionRegisterData(obj, 3, HuCharDataIdGet(chr, 0x1D), 1, 0);
    MgPlayerMotionRegisterData(obj, 4, HuCharDataIdGet(chr, 0x1E), 1, 0);
    MgPlayerMotionRegisterData(obj, 0x1E, HuCharDataIdGet(chr, 0x20), 2, 0);
    MgPlayerMotionRegisterData(obj, 0x1F, HuCharDataIdGet(chr, 0x21), 2, 0);
    MgPlayerMotionRegister(obj, 0xD, HuCharDataIdGet(chr, 0x2F), 1, 0x78);
    MgPlayerMotionRegister(obj, 0xE, HuCharDataIdGet(chr, 0x36), 1, 0x78);
    MgPlayerMotionRegister(obj, 0x26, HuCharDataIdGet(chr, 0x1A), 1, 0);
    for (i = 10; i < 14; i++) {
        if (treadmillGrill_DustModel < 0) {
            obj->model[i] = treadmillGrill_DustModel = ModelRead3(0x10014, 0x89D);
        } else {
            obj->model[i] = Hu3DModelLink(treadmillGrill_DustModel);
        }
    }
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    work = obj->data;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerMotionParamSet(work, 0, treadmillGrill_UpdateComInput);
    MgPlayerMotionParamSet(work, 1, treadmillGrill_CheckPlayerOut);
    MgPlayerMotionParamSet(work, 0x14, treadmillGrill_UpdatePlayerFall);
}

// Returns 1. Nothing in this overlay calls it.
s32 treadmillGrill_ReturnTrue(void) {
    return 1;
}

// Puts a player out when they touch a fireball.
// Also feeds a COM player's input back.
void treadmillGrill_CheckPlayerOut(omObjData *obj) {
    TGPlayerWork *work = obj->data;
    s32 player = work->player;
    s32 hit = 0;
    s32 lost;
    s32 i;
    f32 dx;
    f32 dy;
    f32 dz;

    if (treadmillGrill_OutF[player] == 0) {
        for (i = 0; i < 3; i++) {
            dx = obj->trans.x - treadmillGrill_FireballPos[i].x;
            dy = obj->trans.y - treadmillGrill_FireballPos[i].y;
            dz = obj->trans.z - treadmillGrill_FireballPos[i].z;
            if (HuSqrtf(dx * dx + dy * dy + dz * dz) < work->radius + 40.0f) {
                hit = 1;
                break;
            }
        }
        lost = work->floorBox == 0;
        lost |= hit;
        if (lost) {
            treadmillGrill_OutF[player] = 1;
            MgPlayerMotionForce(obj, 0x26);
            work->flags |= 0x400;
            work->fallPhase = -D_800EB744_minigame;
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            HuAudFXPlayPlayerChecked(0x39D, work->player);
            CharFXPlayPlayer(0x286, work->player);
            omVibrate(work->player, 2, 2, 0x14);
        }
    }
    if (GwPlayer[work->player].stat & 1) {
        D_800D5558_main[work->pad] = treadmillGrill_ComSavePressed;
        D_800CDA7C_main[work->pad] = treadmillGrill_ComSaveHeld;
        D_800CBB6E_main[work->pad] = treadmillGrill_ComSaveStickX;
        D_800D20A1_main[work->pad] = treadmillGrill_ComSaveStickY;
    }
}

const char treadmillGrill_EyesPartName[] = "c201_000-eyes";

// Jumping and falling, landing on the belt or the ground with its sound.
void treadmillGrill_UpdatePlayerFall(omObjData *obj, f32 *x, f32 *y, f32 *z) {
    TGPlayerWork *work = obj->data;
    omObjData *stage = D_800EC1C0_minigame[1];
    TGStageBounds *bounds;
    f32 phase;
    s32 sound;
    f32 phaseSq;

    if (HuSqrtf(*x * *x + *z * *z) > 2000.0f) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[10], 4, 4);
        Hu3DModelAttrChange(obj->model[11], 4, 4);
        Hu3DModelAttrChange(obj->model[12], 4, 4);
        Hu3DModelAttrChange(obj->model[13], 4, 4);
        return;
    }
    bounds = stage->data;
    work->dir = atan2df(*x - stage->trans.x, *z - stage->trans.z);
    work->speed = 25.0f;
    phase = work->fallPhase;
    if (phase > D_800EB774_minigame) {
        phase = D_800EB774_minigame;
    }
    phaseSq = phase * phase;
    *y += work->fallPhase >= 0.0f ? phaseSq * -35.0f : phaseSq * 35.0f;
    // z is checked against maxX as well. maxZ is not used here.
    if (*x > bounds->minX && *x < bounds->maxX && *z > bounds->minZ && *z < bounds->maxX) {
        if (*y <= bounds->floorY) {
            work->fallPhase = -D_800EB744_minigame;
            *y = bounds->floorY;
            switch (treadmillGrill_LandCount[work->player]) {
                case 0:
                    sound = 0x39E;
                    break;
                case 1:
                    sound = 0x3A0;
                    break;
                case 2:
                    sound = 0x3A1;
                    break;
                case 3:
                    sound = 0x3A2;
                    break;
                case 4:
                default:
                    sound = 0x3A3;
                    break;
            }
            HuAudFXPlayPlayerChecked(sound, work->player);
            treadmillGrill_LandCount[work->player]++;
        }
    } else if (*y <= 0.0f) {
        work->fallPhase = -D_800EB744_minigame;
        *y = 0.0f;
        switch (treadmillGrill_LandCount[work->player]) {
            case 0:
                sound = 0x39E;
                break;
            case 1:
                sound = 0x3A0;
                break;
            case 2:
                sound = 0x3A1;
                break;
            case 3:
                sound = 0x3A2;
                break;
            case 4:
            default:
                sound = 0x3A3;
                break;
        }
        HuAudFXPlayPlayerChecked(sound, work->player);
        treadmillGrill_LandCount[work->player]++;
    }
    work->fallPhase += D_800EB748_minigame * 0.6f;
    treadmillGrill_UpdateDust(obj, *x, *y, *z);
}

// Chooses a COM player's stick and buttons.
void treadmillGrill_UpdateComInput(omObjData *obj) {
    Vec move;
    s32 difficulty;
    TGPlayerWork *work;
    omObjData *stage;
    TGStageBounds *bounds;
    omObjData *other;
    s32 player;
    s32 pad;
    s32 i;
    s32 j;
    s32 edgeAction;
    s32 bestIdx;
    f32 margin;
    f32 x;
    f32 z;
    f32 f;
    f32 rot;
    f32 maxX;
    f32 minZ;
    f32 maxZ;
    f32 dy;
    f32 dx;
    f32 dz;
    f32 best;
    f32 angleFound;
    f32 bestAngle;
    f32 distFound;

    work = obj->data;
    player = work->player;
    pad = work->pad;
    if (MgFlowStateGet() == 3) {
        work->dir = work->dir * 0.8f;
    }
    if (GwPlayer[work->player].stat & 1) {
        treadmillGrill_ComSavePressed = D_800D5558_main[pad];
        treadmillGrill_ComSaveHeld = D_800CDA7C_main[pad] & 0xFFFF;
        treadmillGrill_ComSaveStickX = D_800CBB6E_main[pad];
        treadmillGrill_ComSaveStickY = D_800D20A1_main[pad];
        D_800D20A1_main[pad] = 0;
        D_800CBB6E_main[pad] = 0;
        D_800D5558_main[pad] = 0;
        D_800CDA7C_main[pad] = 0;
        if (treadmillGrill_OutF[player] != 1) {
            stage = D_800EC1C0_minigame[1];
            bounds = stage->data;
            difficulty = GwPlayer[work->player].cpu_difficulty;
            treadmillGrill_GetLaneAt(obj->trans.x, obj->trans.z);
            D_800D20A1_main[pad] = 0;
            D_800CBB6E_main[pad] = 0;
            D_800D5558_main[pad] = 0;
            margin = treadmillGrill_Widths[0] / 3.0f;
            if (treadmillGrill_ComAction[player] == 0x20 && work->fallPhase != 1000.0f) {
                D_800CBB6E_main[pad] = treadmillGrill_ComStick[player][0];
                D_800D20A1_main[pad] = treadmillGrill_ComStick[player][1];
                D_800CDA7C_main[pad] |= 0x8000;
                for (i = 0; i < 4; i++) {
                    if (treadmillGrill_OutF[i] != 1)
                        if (i != player) {
                            other = D_800EC598_minigame[i];
                            x = other->trans.x - obj->trans.x;
                            z = other->trans.z - obj->trans.z;
                            if (HuSqrtf(x * x + z * z) < 2.0f * work->radius) {
                                D_800D5558_main[pad] |= 0x2000;
                            }
                        }
                }
            } else {
                treadmillGrill_ComTimer[player]++;
                x = obj->trans.x;
                z = obj->trans.z;
                if (treadmillGrill_ComAction[player] == 4) {
                    // f is the low x limit here, and a chance or an angle further down
                    f = stage->trans.x + bounds->minX + margin;
                    maxX = stage->trans.x + bounds->maxX - margin;
                    minZ = stage->trans.z + bounds->minZ + 200.0f;
                    maxZ = stage->trans.z + bounds->maxZ - 200.0f;
                } else if (treadmillGrill_ComAction[player] == 8) {
                    f = stage->trans.x + bounds->minX + margin;
                    maxX = stage->trans.x + bounds->maxX - margin;
                    minZ = stage->trans.z + bounds->minZ + 300.0f;
                    maxZ = stage->trans.z + bounds->maxZ - 300.0;
                } else {
                    f = stage->trans.x + bounds->minX + 200.0f;
                    maxX = stage->trans.x + bounds->maxX - 200.0f;
                    minZ = stage->trans.z + bounds->minZ + 200.0f;
                    maxZ = stage->trans.z + bounds->maxZ - 200.0f;
                }
                edgeAction = 0;
                if (x < f) {
                    D_800CBB6E_main[pad] = treadmillGrill_ComStickScale[difficulty] * 60.0f;
                    edgeAction = 4;
                    treadmillGrill_ComStick[player][0] = D_800CBB6E_main[pad];
                } else if (maxX < x) {
                    D_800CBB6E_main[pad] = treadmillGrill_ComStickScale[difficulty] * -60.0f;
                    edgeAction = 4;
                    treadmillGrill_ComStick[player][0] = D_800CBB6E_main[pad];
                }
                if (z < minZ) {
                    D_800D20A1_main[pad] = treadmillGrill_ComStickScale[difficulty] * -60.0f;
                    edgeAction = 8;
                    treadmillGrill_ComStick[player][1] = D_800D20A1_main[pad];
                } else if (maxZ < z) {
                    D_800D20A1_main[pad] = treadmillGrill_ComStickScale[difficulty] * 60.0f;
                    edgeAction = 8;
                    treadmillGrill_ComStick[player][1] = D_800D20A1_main[pad];
                }
                if (edgeAction != 0) {
                    treadmillGrill_ComAction[player] = edgeAction;
                    if (treadmillGrill_ComTimer[player] > 60) {
                        f = treadmillGrill_ComChance[difficulty] / 4.0f;
                        if ((f32)(rand8() & 0xFF) <= f) {
                            D_800D5558_main[pad] |= 0x8000;
                            treadmillGrill_ComAction[player] = 0x20;
                            treadmillGrill_ComTimer[player] = 0;
                        }
                    }
                } else {
                    best = 2000.0f;
                    bestIdx = -1;
                    for (i = 0; i < 3; i++) {
                        if (treadmillGrill_FireballOffF[i] == 0) {
                            x = obj->trans.x - treadmillGrill_FireballPos[i].x;
                            dy = obj->trans.y - treadmillGrill_FireballPos[i].y;
                            z = obj->trans.z - treadmillGrill_FireballPos[i].z;
                            dy = HuSqrtf(x * x + dy * dy + z * z);
                            if (dy < best) {
                                best = dy;
                                bestIdx = i;
                            }
                        }
                    }
                    if (best < work->radius + 40.0f + 200.0f) {
                        bestAngle = -1.0f;
                        angleFound = -1.0f;
                        best = 10.0f;
                        distFound = 10.0f;
                        for (f = 0.0f; f < 360.0f; f += 60.0f) {
                            x = sindf(f) * (work->radius + 40.0f + 200.0f) + obj->trans.x;
                            z = cosdf(f) * (work->radius + 40.0f + 200.0f) + obj->trans.z;
                            if (treadmillGrill_GetLaneAt(x, z) != -1) {
                                for (j = 0; j < 3; j++) {
                                    dx = x - treadmillGrill_FireballPos[j].x;
                                    dz = z - treadmillGrill_FireballPos[j].z;
                                    dy = HuSqrtf(dx * dx + dz * dz);
                                    if (dy < work->radius + 40.0f + 200.0f) {
                                        angleFound = -1.0f;
                                        distFound = 10.0f;
                                        break;
                                    }
                                    if (distFound < dy) {
                                        distFound = dy;
                                        angleFound = f;
                                    }
                                }
                                if (best < distFound) {
                                    best = distFound;
                                    bestAngle = angleFound;
                                }
                            }
                        }
                        if (bestAngle > 0.0f) {
                            move.x = sindf(bestAngle);
                            move.z = cosdf(bestAngle);
                        } else {
                            move.x = obj->trans.x - treadmillGrill_FireballPos[bestIdx].x;
                            move.y = obj->trans.y - treadmillGrill_FireballPos[bestIdx].y;
                            move.z = obj->trans.z - treadmillGrill_FireballPos[bestIdx].z;
                            HuVecNormalizeCheck(&move);
                        }
                        D_800CBB6E_main[pad] = move.x * 60.0f * treadmillGrill_ComStickScale[difficulty];
                        D_800D20A1_main[pad] = -move.z * 60.0f * treadmillGrill_ComStickScale[difficulty];
                        treadmillGrill_ComAction[player] = 2;
                    } else {
                        bestIdx = -1;
                        best = 2000.0f;
                        if (treadmillGrill_ComChance[difficulty] >= (rand8() & 0xFF)) {
                            for (i = 0; i < 4; i++) {
                                if (treadmillGrill_OutF[i] != 1)
                                    if (i != player) {
                                        other = D_800EC598_minigame[i];
                                        x = obj->trans.x - other->trans.x;
                                        dy = obj->trans.y - other->trans.y;
                                        z = obj->trans.z - other->trans.z;
                                        dy = HuSqrtf(x * x + dy * dy + z * z);
                                        if (dy < best) {
                                            best = dy;
                                            bestIdx = i;
                                        }
                                        if (dy < 2.0f * work->radius + 80.0f) {
                                            rot = work->dir;
                                            if (MgDirDot(x, z, sindf(rot), cosdf(rot)) < -0.8f) {
                                                D_800D5558_main[pad] = 0x4000;
                                                treadmillGrill_ComAction[player] = 0x10;
                                                break;
                                            }
                                        }
                                    }
                            }
                            if (bestIdx != -1 && D_800D5558_main[pad] == 0) {
                                other = D_800EC598_minigame[bestIdx];
                                move.x = obj->trans.x - other->trans.x;
                                move.y = 0.0f;
                                move.z = obj->trans.z - other->trans.z;
                                HuVecNormalizeCheck(&move);
                                D_800CBB6E_main[pad] = -move.x * 60.0f * treadmillGrill_ComStickScale[difficulty];
                                D_800D20A1_main[pad] = move.z * 60.0f * treadmillGrill_ComStickScale[difficulty];
                                treadmillGrill_ComAction[player] = 0x10;
                            }
                        }
                        switch (treadmillGrill_ComAction[player]) {
                            case 4:
                            case 8:
                                if (treadmillGrill_ComTimer[player] > 60) {
                                    f = treadmillGrill_ComChance[difficulty] / 4.0f;
                                    if ((f32)(rand8() & 0xFF) <= f) {
                                        D_800D5558_main[pad] |= 0x8000;
                                        treadmillGrill_ComAction[player] = 0x20;
                                        treadmillGrill_ComTimer[player] = 0;
                                    }
                                }
                                treadmillGrill_ComTimer[player]++;
                                break;
                            default:
                                treadmillGrill_ComStick[player][0] = 0;
                                treadmillGrill_ComStick[player][1] = 0;
                                treadmillGrill_ComTimer[player]++;
                                break;
                        }
                    }
                }
            }
        }
    }
}

// Places player 1 at a random start.
void treadmillGrill_InitPlayer1(omObjData *obj) {
    TreadmillExtra *ext;
    s32 i;
    s32 chr = GwPlayer[0].chr;
    s32 modelFile = D_800A1790_main[chr][0];
    s32 dirFile = D_800A178C_main[chr][0];

    treadmillGrill_InitPlayer(obj, dirFile, modelFile, 0, 0, 250.0f, -500.0f);
    ext = obj->data;
    i = rand8() & 3;
    obj->trans.x = treadmillGrill_StartPositions[i].x;
    obj->trans.y = treadmillGrill_StartPositions[i].y;
    obj->trans.z = treadmillGrill_StartPositions[i].z;
    treadmillGrill_StartPositions[i].x = treadmillGrill_StartPositions[i].y = treadmillGrill_StartPositions[i].z = 0.0f;
    ext->rotY = i * 90.0f + 135.0f;
}

// Places player 2 at a free start.
void treadmillGrill_InitPlayer2(omObjData *obj) {
    TreadmillExtra *ext;
    s32 i;
    s32 chr = GwPlayer[1].chr;
    s32 modelFile = D_800A1790_main[chr][0];
    s32 dirFile = D_800A178C_main[chr][0];

    treadmillGrill_InitPlayer(obj, dirFile, modelFile, 1, 0, 250.0f, -300.0f);
    ext = obj->data;
    do {
        i = rand8() & 3;
    } while (treadmillGrill_StartPositions[i].x == 0.0f);
    obj->trans.x = treadmillGrill_StartPositions[i].x;
    obj->trans.y = treadmillGrill_StartPositions[i].y;
    obj->trans.z = treadmillGrill_StartPositions[i].z;
    treadmillGrill_StartPositions[i].x = treadmillGrill_StartPositions[i].y = treadmillGrill_StartPositions[i].z = 0.0f;
    ext->rotY = i * 90.0f + 135.0f;
}

// Places player 3 at a free start.
void treadmillGrill_InitPlayer3(omObjData *obj) {
    TreadmillExtra *ext;
    s32 i;
    s32 chr = GwPlayer[2].chr;
    s32 modelFile = D_800A1790_main[chr][0];
    s32 dirFile = D_800A178C_main[chr][0];

    treadmillGrill_InitPlayer(obj, dirFile, modelFile, 2, 0, 250.0f, -300.0f);
    ext = obj->data;
    do {
        i = rand8() & 3;
    } while (treadmillGrill_StartPositions[i].x == 0.0f);
    obj->trans.x = treadmillGrill_StartPositions[i].x;
    obj->trans.y = treadmillGrill_StartPositions[i].y;
    obj->trans.z = treadmillGrill_StartPositions[i].z;
    treadmillGrill_StartPositions[i].x = treadmillGrill_StartPositions[i].y = treadmillGrill_StartPositions[i].z = 0.0f;
    ext->rotY = i * 90.0f + 135.0f;
}

// Places player 4 at a free start.
void treadmillGrill_InitPlayer4(omObjData *obj) {
    TreadmillExtra *ext;
    s32 i;
    s32 chr = GwPlayer[3].chr;
    s32 modelFile = D_800A1790_main[chr][0];
    s32 dirFile = D_800A178C_main[chr][0];

    treadmillGrill_InitPlayer(obj, dirFile, modelFile, 3, 0, 250.0f, -300.0f);
    ext = obj->data;
    do {
        i = rand8() & 3;
    } while (treadmillGrill_StartPositions[i].x == 0.0f);
    obj->trans.x = treadmillGrill_StartPositions[i].x;
    obj->trans.y = treadmillGrill_StartPositions[i].y;
    obj->trans.z = treadmillGrill_StartPositions[i].z;
    treadmillGrill_StartPositions[i].x = treadmillGrill_StartPositions[i].y = treadmillGrill_StartPositions[i].z = 0.0f;
    ext->rotY = i * 90.0f + 135.0f;
}

// Creates three belt fireballs and thirteen edge fireballs.
void treadmillGrill_LoadFireballModels(void) {
    u8 *data;
    u16 anim;
    s32 i;
    s16 model;

    D_800D51FC_main = 1.0f;
    D_800D5410_main = 1.0f;
    // 0xA008A is a fireball with eyes
    data = DataRead(0xA008A);
    treadmillGrill_FireballModels[0] = Hu3DModelCreate(data, 0xAC1);
    anim = HmfAnimRead(HmfModelData[treadmillGrill_FireballModels[0]].hmf, 0xA008C, "c201n_00_DEF");
    Hu3DModelRemakeStatic(treadmillGrill_FireballModels[0]);
    Hu3DModelDynamicFree(treadmillGrill_FireballModels[0]);
    for (i = 1; i < 3; i++) {
        s32 id = ((s32(*)(void *, u32))Hu3DModelCreate)(data, 0xAC1);

        model = id;
        HmfAnimLink(HmfModelData[(s16)id].hmf, anim, 0, "c201n_00_DEF");
        Hu3DModelRemakeStatic(id);
        Hu3DModelDynamicFree(id);
        treadmillGrill_FireballModels[i] = model;
    }
    HuMemMemoryFreePerm(data);
    data = DataRead(0xA008A);
    treadmillGrill_FireballModels[i] = Hu3DModelCreate(data, 0xAC1);
    anim = HmfAnimRead(HmfModelData[treadmillGrill_FireballModels[i]].hmf, 0xA008D, "c201n_00_DEF");
    Hu3DModelRemakeStatic(treadmillGrill_FireballModels[i]);
    Hu3DModelDynamicFree(treadmillGrill_FireballModels[i]);
    for (i++; i < 16; i++) {
        s32 id = ((s32(*)(void *, u32))Hu3DModelCreate)(data, 0xAC1);

        model = id;
        HmfAnimLink(HmfModelData[(s16)id].hmf, anim, 0, "c201n_00_DEF");
        Hu3DModelRemakeStatic(id);
        Hu3DModelDynamicFree(id);
        treadmillGrill_FireballModels[i] = model;
    }
    HuMemMemoryFreePerm(data);
    D_800D51FC_main = 1.0f;
    D_800D5410_main = 1.0f;
}

// Grows and ends the dust puffs started behind a player.
void treadmillGrill_UpdateDust(omObjData *obj, f32 x, f32 y, f32 z) {
    s32 player;
    s32 i;
    f32 scale;

    player = ((TGPlayerWork *)obj->data)->player;
    for (i = 0; i < 4; i++) {
        if (treadmillGrill_DustFrames[player][i] >= 0) {
            if (treadmillGrill_DustFrames[player][i] == 0) {
                Hu3DModelPosSet(obj->model[i + 10], x, y + 30.0f, z);
                Hu3DModelAttrChange(obj->model[i + 10], 4, 0);
            }
            if (treadmillGrill_DustFrames[player][i] < 8) {
                scale = treadmillGrill_DustScales[treadmillGrill_DustFrames[player][i] / 2];
                Hu3DModelScaleSet(obj->model[i + 10], scale, scale, 1.0f);
            }
            if (treadmillGrill_DustFrames[player][i] >= 8) {
                treadmillGrill_DustFrames[player][i] = -1;
            }
        }
        treadmillGrill_DustFrames[player][i]++;
    }
}

// Sets up one fireball on the edge.
void treadmillGrill_InitRimObj(omObjData *obj) {
    TreadmillRimWork *work;
    s32 i;

    obj->data = HuMemAllocTag(sizeof(TreadmillRimWork), 0x7918);
    memset(obj->data, 0, sizeof(TreadmillRimWork));
    work = obj->data;
    obj->model[1] = 0;
    obj->model[0] = treadmillGrill_FireballModels[treadmillGrill_NextModel++];
    obj->func = treadmillGrill_UpdateRimObj;
    work->unused44 = 0.3f;
    work->unused48 = 60.0f;
    work->unused34 = 150.0f;
    work->unused3C = 0.0f;
    work->unused78 = 0;
    work->unused52 = 3;
    work->unused7C = 0;
    work->unused50 = 0x20;
    work->unused40 = 0;
    work->unused74 = 0.8f;
    work->unused54 = 1;
    for (i = 0; i < 9; i++) {
        work->unused84[i] = 0;
    }
    work->index = treadmillGrill_RimNum;
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    obj->trans.x = sindf(treadmillGrill_RimNum * 36.0f) * 450.0f;
    obj->trans.y = 500.0f;
    obj->trans.z = cosdf(treadmillGrill_RimNum * 36.0f) * 450.0f + -512.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.0f;
    treadmillGrill_RimNum++;
}

// Moves an edge fireball along the edge and makes it pulse.
void treadmillGrill_UpdateRimObj(omObjData *obj) {
    omObjData *player = D_800EC1C0_minigame[1];
    TreadmillRimWork *work = obj->data;
    f32 scale;

    if (MgFlowStateGet() == 2) {
        obj->trans.x = treadmillGrill_RimPositions[work->index].x;
        obj->trans.y = treadmillGrill_RimPositions[work->index].y;
        obj->trans.z = treadmillGrill_RimPositions[work->index].z;
        obj->rot.y = atan2df(player->trans.x - obj->trans.x, player->trans.z - obj->trans.z);
        scale = sindf(treadmillGrill_RimPhase * 5.0f + work->index * 30) * 0.3f + 2.2f;
        obj->scale.x = obj->scale.y = obj->scale.z = scale;
    }
}

// Spreads the edge fireballs around the stage for the current width.
void treadmillGrill_SetRimPositions(omObjData *obj) {
    Vec dir;
    s32 i;
    s32 n = 0;
    f32 step;
    f32 along;
    f32 dist;
    f32 width;

    width = 2.0f * (treadmillGrill_Widths[0] + 600.0f) + 2000.0f;
    step = width / ((u16)D_800EC1B8_minigame - 1);
    treadmillGrill_RimPath[0].x = sindf(treadmillGrill_RimPhase) * (step / 2.0f) + obj->trans.x + 0.0f;
    treadmillGrill_RimPath[0].y = 50.0f;
    treadmillGrill_RimPath[0].z = 350.0f;
    treadmillGrill_RimPath[1].x = treadmillGrill_Widths[0] / 2.0f + obj->trans.x + 180.0f;
    treadmillGrill_RimPath[1].y = 50.0f;
    treadmillGrill_RimPath[1].z = 350.0f;
    treadmillGrill_RimPath[2].x = treadmillGrill_Widths[0] / 2.0f + obj->trans.x + 180.0f;
    treadmillGrill_RimPath[2].y = 50.0f;
    treadmillGrill_RimPath[2].z = -1150.0f;
    treadmillGrill_RimPath[3].x = obj->trans.x - treadmillGrill_Widths[0] / 2.0f - 180.0f;
    treadmillGrill_RimPath[3].y = 50.0f;
    treadmillGrill_RimPath[3].z = -1150.0f;
    treadmillGrill_RimPath[4].x = obj->trans.x - treadmillGrill_Widths[0] / 2.0f - 180.0f;
    treadmillGrill_RimPath[4].y = 50.0f;
    treadmillGrill_RimPath[4].z = 350.0f;
    treadmillGrill_RimPath[5].x = treadmillGrill_RimPath[0].x;
    treadmillGrill_RimPath[5].y = 50.0f;
    treadmillGrill_RimPath[5].z = 350.0f;
    along = 0.0f;
    for (i = 0; i < 5; i++) {
        dir.x = treadmillGrill_RimPath[i + 1].x - treadmillGrill_RimPath[i].x;
        dir.y = treadmillGrill_RimPath[i + 1].y - treadmillGrill_RimPath[i].y;
        dir.z = treadmillGrill_RimPath[i + 1].z - treadmillGrill_RimPath[i].z;
        dist = HuSqrtf(dir.x * dir.x + dir.z * dir.z);
        HuVecNormalizeCheck(&dir);
        do {
            treadmillGrill_RimPositions[n].x = along * dir.x + treadmillGrill_RimPath[i].x;
            treadmillGrill_RimPositions[n].y = along * dir.y + treadmillGrill_RimPath[i].y;
            treadmillGrill_RimPositions[n].z = along * dir.z + treadmillGrill_RimPath[i].z;
            along += step;
            n++;
        } while (along < dist);
        along -= dist;
    }
}

// Does nothing.
void treadmillGrill_EmptyLaneHook(omObjData *obj, s32 lane) {
}

// Steers one belt fireball and returns its heading.
f32 treadmillGrill_UpdateWander(s32 i, omObjData *obj) {
    f32 angle;
    f32 speed;

    if (treadmillGrill_FireballLoopPos[i].z < 0.0f && treadmillGrill_FireballLoopPos[i].z > -900.0f) {
        if (treadmillGrill_FireballTimer[i] == 0) {
            treadmillGrill_FireballTurn[i] = rand8() / 100.0f;
            treadmillGrill_FireballSpeed[i] = rand8() / 100.0f + 1.0f;
            treadmillGrill_FireballTimer[i] = (rand8() >> 3) + 90;
        }
        if (treadmillGrill_FireballTurn[i] > 0.0f) {
            treadmillGrill_FireballTurn[i] -= 0.05f;
        }
        treadmillGrill_FireballTimer[i]--;
    } else {
        if (treadmillGrill_FireballLoopPos[i].z >= 0.0f) {
            if (treadmillGrill_FireballHeading[i] > 210.0f) {
                treadmillGrill_FireballTurn[i] = -2.0f;
                treadmillGrill_FireballSpeed[i] -= 0.2f;
                if (treadmillGrill_FireballSpeed[i] < 0.0f) {
                    treadmillGrill_FireballSpeed[i] = 0.0f;
                }
            } else if (treadmillGrill_FireballHeading[i] < 150.0f) {
                treadmillGrill_FireballTurn[i] = 2.0f;
                treadmillGrill_FireballSpeed[i] -= 0.2f;
                if (treadmillGrill_FireballSpeed[i] < 0.0f) {
                    treadmillGrill_FireballSpeed[i] = 0.0f;
                }
            } else {
                treadmillGrill_FireballTurn[i] = 0.0f;
                treadmillGrill_FireballSpeed[i] = 2.0f;
            }
        } else if (treadmillGrill_FireballLoopPos[i].z <= -900.0f) {
            if (treadmillGrill_FireballHeading[i] < 330.0f && treadmillGrill_FireballHeading[i] > 180.0f) {
                treadmillGrill_FireballTurn[i] = 2.0f;
                treadmillGrill_FireballSpeed[i] -= 0.2f;
                if (treadmillGrill_FireballSpeed[i] < 0.0f) {
                    treadmillGrill_FireballSpeed[i] = 0.0f;
                }
            } else if (treadmillGrill_FireballHeading[i] > 30.0f && treadmillGrill_FireballHeading[i] < 180.0f) {
                treadmillGrill_FireballTurn[i] = -2.0f;
                treadmillGrill_FireballSpeed[i] -= 0.2f;
                if (treadmillGrill_FireballSpeed[i] < 0.0f) {
                    treadmillGrill_FireballSpeed[i] = 0.0f;
                }
            } else {
                treadmillGrill_FireballTurn[i] = 0.0f;
                treadmillGrill_FireballSpeed[i] = 2.0f;
            }
        }
    }
    treadmillGrill_FireballHeading[i] += treadmillGrill_FireballTurn[i];
    treadmillGrill_FireballHeading[i] = HuAngleWrap(treadmillGrill_FireballHeading[i]);
    angle = treadmillGrill_FireballHeading[i];
    speed = treadmillGrill_FireballSpeed[i];
    treadmillGrill_FireballLoopPos[i].x += sindf(angle) * speed;
    treadmillGrill_FireballLoopPos[i].z += cosdf(angle) * speed;
    return angle;
}

// Carries the belt fireballs along and around the ends of the belts.
void treadmillGrill_UpdateFireballs(omObjData *obj) {
    TreadmillMotion *motion;
    f32 angle;
    f32 length;
    f32 x;
    f32 y;
    f32 rot;
    f32 scale;
    s32 model;
    s32 i;

    if (MgFlowStateGet() == 2 && MgFlowTimeGet() < 150) {
        return;
    }
    for (i = 0; i < 3; i++) {
        angle = treadmillGrill_UpdateWander(i, obj);
        length = treadmillGrill_Widths[i] + 100.0f + 200.0f + 200.0f;
        treadmillGrill_FireballLoopPos[i].x -=
            treadmillGrill_BeltSpeed[treadmillGrill_GetLaneByZ(treadmillGrill_FireballLoopPos[i].z)] * 3.125f;
        if (treadmillGrill_FireballLoopPos[i].x > length) {
            treadmillGrill_FireballLoopPos[i].x -= length;
        }
        if (treadmillGrill_FireballLoopPos[i].x < 0.0f) {
            treadmillGrill_FireballLoopPos[i].x = length + treadmillGrill_FireballLoopPos[i].x;
        }
        if (treadmillGrill_FireballLoopPos[i].x < 100.0f) {
            y = 0.0f;
            x = 0.0f;
            rot = 0.0f;
            scale = 1.0f;
            treadmillGrill_FireballOffF[i] = 1;
        } else if (treadmillGrill_FireballLoopPos[i].x <= 200.0f) {
            y = treadmillGrill_FireballLoopPos[i].x;
            x = -(treadmillGrill_Widths[i] + 100.0f) / 2.0f;
            rot = 90.0f;
            scale = (y - 100.0f) / 100.0f;
            treadmillGrill_FireballOffF[i] = 1;
        } else if (treadmillGrill_FireballLoopPos[i].x <= 250.0f) {
            rot = 90.0f - (treadmillGrill_FireballLoopPos[i].x - 200.0f) / 50.0f * 90.0f;
            y = 250.0f - sindf(rot) * 50.0f;
            x = -(treadmillGrill_Widths[i] / 2.0f) + sindf(-rot) * 50.0f;
            scale = (treadmillGrill_FireballLoopPos[i].x - 200.0f) / 100.0f + 1.0f;
            treadmillGrill_FireballOffF[i] = 0;
        } else if (treadmillGrill_FireballLoopPos[i].x < treadmillGrill_Widths[i] + 250.0f) {
            x = -(treadmillGrill_Widths[i] + 100.0f) / 2.0f + treadmillGrill_FireballLoopPos[i].x - 250.0f;
            y = 250.0f;
            rot = 0.0f;
            scale = 1.5f;
            treadmillGrill_FireballOffF[i] = 0;
        } else if (treadmillGrill_FireballLoopPos[i].x < treadmillGrill_Widths[i] + 250.0f + 50.0f) {
            rot = -((treadmillGrill_FireballLoopPos[i].x - (treadmillGrill_Widths[i] + 250.0f)) / 50.0f) * 90.0f;
            y = sindf(rot) * 50.0f + 250.0f;
            x = treadmillGrill_Widths[i] / 2.0f + sindf(-rot) * 50.0f;
            scale = (treadmillGrill_Widths[i] + 250.0f + 50.0f - treadmillGrill_FireballLoopPos[i].x) / 100.0f + 1.0f;
            treadmillGrill_FireballOffF[i] = 0;
        } else if (treadmillGrill_FireballLoopPos[i].x < treadmillGrill_Widths[i] + 250.0f + 50.0f + 100.0f) {
            y = treadmillGrill_Widths[i] + 250.0f + 50.0f + 100.0f - treadmillGrill_FireballLoopPos[i].x + 100.0f;
            x = (treadmillGrill_Widths[i] + 100.0f) / 2.0f;
            rot = -90.0f;
            scale = (treadmillGrill_Widths[i] + 250.0f + 50.0f + 100.0f - treadmillGrill_FireballLoopPos[i].x) / 100.0f;
            treadmillGrill_FireballOffF[i] = 1;
        } else {
            y = 0.0f;
            x = 0.0f;
            rot = 0.0f;
            scale = 1.0f;
            treadmillGrill_FireballOffF[i] = 1;
        }
        if (y != 0.0f) {
            model = obj->model[i + 10];
            Hu3DModelAttrChange(model, 4, 0);
            Hu3DModelPosSet(model, x + obj->trans.x, y, treadmillGrill_FireballLoopPos[i].z);
            Hu3DModelRotSet(model, CRot.x, 0.0f, 0.0f);
            Hu3DModelScaleSet(model, scale, scale, scale);
            HuMtxRotXYZF(HmfModelData[model].mtx, 0.0f, 0.0f, rot);
            motion = Hu3DModelObjGroupGet(model, treadmillGrill_EyesPartName);
            motion->unk14 = motion->unk38 = angle;
            treadmillGrill_PulseAngle += 5.0f;
            treadmillGrill_PulseAngle = HuAngleWrap(treadmillGrill_PulseAngle);
            scale = scale * 0.5f + sindf(treadmillGrill_PulseAngle) * 0.3f;
            model = obj->model[i + 13];
            Hu3DModelAttrChange(model, 4, 0);
            Hu3DModelPosSet(model, x + obj->trans.x, y - 3.0f, treadmillGrill_FireballLoopPos[i].z);
            Hu3DModelScaleSet(model, scale, scale, scale);
            HuMtxRotXYZF(HmfModelData[model].mtx, 0.0f, 0.0f, rot);
        } else {
            Hu3DModelAttrChange(obj->model[i + 10], 4, 4);
            Hu3DModelAttrChange(obj->model[i + 13], 4, 4);
        }
        treadmillGrill_FireballPos[i].x = x + obj->trans.x;
        treadmillGrill_FireballPos[i].y = y;
        treadmillGrill_FireballPos[i].z = treadmillGrill_FireballLoopPos[i].z;
    }
}

// Scrolls the belts and runs speed changes, shrinking and carrying.
void treadmillGrill_UpdateStage(omObjData *obj) {
    omObjData *player;
    TGPlayerWork *work;
    s32 lane;
    s32 i;

    Hu3DModelTexScrollSet(obj->model[0], treadmillGrill_BeltScroll[0], 0.0f, 0x20, 0x40);
    Hu3DModelTexScrollSet(obj->model[1], treadmillGrill_BeltScroll[1], 0.0f, 0x20, 0x40);
    Hu3DModelTexScrollSet(obj->model[2], treadmillGrill_BeltScroll[2], 0.0f, 0x20, 0x40);
    Hu3DModelTexScrollSet(obj->model[3], treadmillGrill_BeltScroll[3], 0.0f, 0x20, 0x40);
    treadmillGrill_SetBeltWidth(obj);
    if (omPauseChk() + D_800D6A90_main != 0) {
        return;
    }
    if (MgFlowStateGet() == 0) {
        treadmillGrill_UpdateIntro(obj);
    } else if (MgFlowStateGet() == 2) {
        Hu3DModelRotSet(obj->model[5], 0.0f, 0.0f, treadmillGrill_BeltScroll[0] * 1.2f);
        Hu3DModelRotSet(obj->model[6], 0.0f, 0.0f, treadmillGrill_BeltScroll[0] * 1.2f);
        treadmillGrill_BeltScroll[0] += treadmillGrill_BeltSpeed[0];
        treadmillGrill_BeltScroll[1] += treadmillGrill_BeltSpeed[1];
        treadmillGrill_BeltScroll[2] += treadmillGrill_BeltSpeed[2];
        treadmillGrill_BeltScroll[3] += treadmillGrill_BeltSpeed[3];
        treadmillGrill_UpdateFireballs(obj);
        if (treadmillGrill_ShrinkTimer == -1) {
            treadmillGrill_PickBeltSpeeds();
            treadmillGrill_ShrinkTimer = 0;
            treadmillGrill_BeltSounds[0] = HuAudFXPlay(0x397);
            treadmillGrill_BeltSounds[1] = HuAudFXPlay(0x398);
            treadmillGrill_BeltSounds[2] = HuAudFXPlay(0x399);
            treadmillGrill_BeltSounds[3] = HuAudFXPlay(0x39A);
        }
        if (treadmillGrill_ShrinkTimer == 0) {
            if (treadmillGrill_AccelFrames != 0) {
                treadmillGrill_AccelerateBelts(obj);
                treadmillGrill_AccelFrames--;
            }
        } else {
            treadmillGrill_ShrinkTimer--;
            if (treadmillGrill_AccelFrames != 0) {
                treadmillGrill_AccelerateBelts(obj);
                treadmillGrill_AccelFrames--;
            } else {
                treadmillGrill_ShrinkStage(obj);
            }
        }
        if (treadmillGrill_ShrinkTimer == 0) {
            if (++treadmillGrill_SpeedTimer == 90) {
                treadmillGrill_PickBeltSpeeds();
            }
            if (++treadmillGrill_ShrinkWait == 300) {
                treadmillGrill_StartShrink();
                for (i = 0; i < 4; i++) {
                    work = D_800EC598_minigame[i]->data;
                    if (treadmillGrill_OutF[i] == 0) {
                        omVibrate(work->player, 20, 0, 20);
                    }
                }
            }
        }
        for (i = 0; i < D_800EC280_minigame; i++) {
            player = D_800EC598_minigame[i];
            work = player->data;
            if (treadmillGrill_OutF[i] == 0 && work->floorBox == 1) {
                lane = treadmillGrill_GetLaneAt(player->trans.x, player->trans.z);
                switch (lane) {
                    case -1:
                        break;
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                        player->trans.x -= treadmillGrill_BeltSpeed[lane] * 3.125f;
                        break;
                }
            }
        }
        treadmillGrill_RimPhase = HuAngleWrap(treadmillGrill_RimPhase + 3.0f);
        treadmillGrill_SetRimPositions(obj);
    } else if (MgFlowStateGet() == 3) {
        if (treadmillGrill_BeltSounds[0] != -1) {
            HuAudFXStop((s16)treadmillGrill_BeltSounds[0]);
            treadmillGrill_BeltSounds[0] = -1;
        }
        if (treadmillGrill_BeltSounds[1] != -1) {
            HuAudFXStop((s16)treadmillGrill_BeltSounds[1]);
            treadmillGrill_BeltSounds[1] = -1;
        }
        if (treadmillGrill_BeltSounds[2] != -1) {
            HuAudFXStop((s16)treadmillGrill_BeltSounds[2]);
            treadmillGrill_BeltSounds[2] = -1;
        }
        if (treadmillGrill_BeltSounds[3] != -1) {
            HuAudFXStop((s16)treadmillGrill_BeltSounds[3]);
            treadmillGrill_BeltSounds[3] = -1;
        }
        treadmillGrill_ShrinkFireballs(obj);
    }
    treadmillGrill_WidthScale = treadmillGrill_Widths[0] / 1100.0f;
    Hu3DModelScaleSet(obj->model[4], treadmillGrill_WidthScale, 1.0f, 1.0f);
    Hu3DModelPosSet(obj->model[9], 0.0f, 0.0f, -450.0f);
    Hu3DModelScaleSet(obj->model[9], treadmillGrill_WidthScale + 0.1f, 1.0f, 0.8f);
}

// Picks a new target speed for each belt.
void treadmillGrill_PickBeltSpeeds(void) {
    s32 i;
    s32 speed;
    f32 target;
    f32 *speeds;

    HuAudFXPlay(0x39C);
    for (i = 0; i < 4; i++) {
        speeds = treadmillGrill_BeltSpeed;
        do {
            speed = (u8)(rand8() % 6);
            target = treadmillGrill_SpeedTbl[speed];
        } while (speeds[i] == target * 0.5f);
        treadmillGrill_UnusedAccel[i] = (target - speeds[i]) / 20.0f;
        treadmillGrill_BeltAccel[i] = (target - speeds[i]) / 20.0f;
        if (treadmillGrill_BeltSounds[i] >= 0) {
            HuAudFXPitchSet((s16)treadmillGrill_BeltSounds[i], treadmillGrill_PitchTbl[speed]);
        }
    }
    treadmillGrill_AccelFrames = 20;
    treadmillGrill_SpeedTimer = 0;
}

// Stops the belts and starts narrowing the stage, at most twice.
void treadmillGrill_StartShrink(void) {
    s32 i;

    if (treadmillGrill_ShrinkNum++ < 2) {
        treadmillGrill_ShrinkTimer = 50;
        treadmillGrill_ShrinkWait = 0;
        for (i = 0; i < 4; i++) {
            treadmillGrill_UnusedAccel[i] = -treadmillGrill_BeltSpeed[i] / 20.0f;
            treadmillGrill_BeltAccel[i] = -treadmillGrill_BeltSpeed[i] / 20.0f;
        }
        treadmillGrill_AccelFrames = 20;
        treadmillGrill_SpeedTimer = 0;
    }
}

// Narrows the stage a little and moves the parts to match.
void treadmillGrill_ShrinkStage(omObjData *obj) {
    s32 i;
    f32 left;
    f32 right;

    for (i = 0; i < 4; i++) {
        treadmillGrill_PrevWidths[i] = treadmillGrill_Widths[i];
        treadmillGrill_Widths[i] -= 10.0f;
    }
    treadmillGrill_ScaleBeltTexture(obj);
    if (treadmillGrill_ShrinkTimer == 0) {
        treadmillGrill_PickBeltSpeeds();
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, -300.0f);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, -600.0f);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, -900.0f);
    treadmillGrill_RollerX1 += 5.5f;
    treadmillGrill_RollerX2 -= 5.5f;
    Hu3DModelPosSet(obj->model[4], obj->trans.x, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[5], obj->trans.x + treadmillGrill_RollerX1, 150.0f, 165.0f);
    Hu3DModelPosSet(obj->model[6], obj->trans.x + treadmillGrill_RollerX2, 150.0f, 165.0f);
    Hu3DModelPosSet(obj->model[7], obj->trans.x + treadmillGrill_RollerX1 + 50.0f, 220.0f, 155.0f);
    Hu3DModelPosSet(obj->model[8], obj->trans.x + treadmillGrill_RollerX2 - 50.0f, 220.0f, 155.0f);
    left = -treadmillGrill_Widths[0] / 2.0f - 50.0f;
    right = treadmillGrill_Widths[0] / 2.0f + 50.0f;
    MgObjBoxWallSet(obj, 250.0f, 250.0f, left, -1050.0f,
                           right, 150.0f);
}

// Moves the belt speeds toward their targets.
void treadmillGrill_AccelerateBelts(omObjData *obj) {
    s32 i;

    for (i = 0; i < 4; i++) {
        treadmillGrill_EmptyLaneHook(obj, i);
        treadmillGrill_BeltSpeed[i] += treadmillGrill_BeltAccel[i];
    }
}

// Lane under a position, or -1 off the sides.
s32 treadmillGrill_GetLaneAt(f32 x, f32 z) {
    s32 lane = -1;

    if ((x <= 550.0f) & (x >= -550.0f)) {
        if ((z <= 150.0f) & (z > -150.0f)) {
            lane = 0;
        } else if ((z <= -150.0f) & (z > -450.0f)) {
            lane = 1;
        } else if ((z <= -450.0f) & (z > -750.0f)) {
            lane = 2;
        } else {
            lane = 3;
        }
    }
    return lane;
}

// Lane for a z position.
s32 treadmillGrill_GetLaneByZ(f32 z) {
    if (z <= 150.0f & z > -150.0f) {
        return 0;
    }
    if (z <= -150.0f & z > -450.0f) {
        return 1;
    }
    if (z <= -450.0f & z > -750.0f) {
        return 2;
    }
    return 3;
}

// Rewrites the belt vertices for the current width.
void treadmillGrill_SetBeltWidth(omObjData *obj) {
    TreadmillHmfView *hmf;
    TreadmillVertGroup *group;
    TreadmillVert *dst;
    TreadmillVert *src;
    f32 scale;
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 4; i++) {
        hmf = (TreadmillHmfView *)HmfModelData[obj->model[i]].hmf;
        scale = treadmillGrill_Widths[i] / 1000.0f;
        for (j = 0; j < hmf->groupCount; j++) {
            group = &hmf->groups[j];
            if (group->kind == 0x7F) {
                for (k = 0; k < group->count; k++) {
                    dst = &hmf->drawVerts[D_800D2008_main][group->vert[k]];
                    src = &hmf->verts[group->vert[k]];
                    if (src->x > 0) {
                        dst->x = treadmillGrill_Widths[i] * 0.5f;
                    } else {
                        dst->x = -treadmillGrill_Widths[i] * 0.5f;
                    }
                }
            } else {
                for (k = 0; k < group->count; k++) {
                    dst = &hmf->drawVerts[D_800D2008_main][group->vert[k]];
                    src = &hmf->verts[group->vert[k]];
                    dst->x = src->x * scale;
                }
            }
        }
    }
}

// Scales the texture coordinate so the belts do not stretch.
void treadmillGrill_ScaleBeltTexture(omObjData *obj) {
    TreadmillHmfView *hmf;
    TreadmillVertGroup *group;
    TreadmillVert *vert;
    f32 scale;
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 4; i++) {
        hmf = (TreadmillHmfView *)HmfModelData[obj->model[i]].hmf;
        scale = treadmillGrill_Widths[i] / treadmillGrill_PrevWidths[i];
        for (j = 0; j < hmf->groupCount; j++) {
            group = &hmf->groups[j];
            for (k = 0; k < group->count; k++) {
                vert = &hmf->verts[group->vert[k]];
                vert->texS = vert->texS * scale;
            }
        }
    }
}
