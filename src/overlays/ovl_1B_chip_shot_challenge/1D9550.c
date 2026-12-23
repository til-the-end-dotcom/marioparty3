#include "common.h"
#include "overlays/minigame.h"
#include "chipShotChallenge.h"

// Overlay entry: creates the objects and works out the turn order.
void chipShotChallenge_OverlayMain(void) {
    u8 cam;
    u16 sprite;
    s32 i;
    s32 j;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 0x40);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
    func_800E1804_minigame();
    omCameraInit(1);
    cam = omCameraViewAdd();
    ScissorSet(cam, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cam, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 40.0f, 80.0f, 8000.0f);
    HmfLightDirSet(1, 32.0f, 99.0f, 59.0f);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    MgPhysicsInit();
    MgShadowTypeSet(1);
    D_800EB77C_minigame = 0;
    MgStageObjSet(D_800EBE28_minigame);
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = omAddObj(1, 12, 0, -1, chipShotChallenge_InitCourse);
    D_800EC598_minigame[(u16)D_800EC280_minigame++] = omAddObj(2, 10, 10, -1, chipShotChallenge_InitGolfer1);
    D_800EC598_minigame[(u16)D_800EC280_minigame++] = omAddObj(2, 10, 10, -1, chipShotChallenge_InitGolfer2);
    D_800EC598_minigame[(u16)D_800EC280_minigame++] = omAddObj(2, 10, 10, -1, chipShotChallenge_InitGolfer3);
    D_800EC598_minigame[(u16)D_800EC280_minigame++] = omAddObj(2, 10, 10, -1, chipShotChallenge_InitGolfer4);
    omAddObj(3, 25, 10, -1, chipShotChallenge_InitHud);
    chipShotChallenge_BallObj = omAddObj(3, 10, 0, -1, chipShotChallenge_InitBall);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    sprite = InitEspriteSlot(espFileLoad(0x3C001E), 0, 1);
    espDispOn(sprite);
    espPosSet(sprite, 160, 120);
    espAttrSet(sprite, 0x4000);
    WipeCreateIn(0xFF, 16);
    MgFlowInit((MgFlowData *)chipShotChallenge_FlowData);
    D_800EB930_minigame = 45;
    D_800EB932_minigame = 60;
    Center.x = 0.0f;
    Center.y = 200.0f;
    Center.z = 0.0f;
    CRot.x = 350.0f;
    CRot.y = 0.0f;
    CZoom = 750.0f;
    for (i = 0; i < 4; i++) {
        j = chipShotChallenge_GetStanding(i);
        while ((&chipShotChallenge_TurnOrder)[j] != -1) {
            j++;
        }
        (&chipShotChallenge_TurnOrder)[j] = i;
    }
}

// Number of players ahead of this one in stars and coins.
s32 chipShotChallenge_GetStanding(s32 player) {
    s32 score[4];
    s32 i;
    s32 rank;

    for (i = 0; i < 4; i++) {
        score[i] = GwPlayer[i].star * 1000 + GwPlayer[i].coin;
    }
    for (i = 0, rank = 0; i < 4; i++) {
        if (i != player && score[player] < score[i]) {
            rank++;
        }
    }
    return rank;
}

// Leaves the overlay once the fade has finished.
void chipShotChallenge_ExitAfterFade(void) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}

// Camera move while Lakitu flies in and drops the flag at the hole. The code calls Lakitu
// the carrier.
void chipShotChallenge_UpdateIntro(omObjData *obj) {
    s32 time = MgFlowTimeGet();

    if (time == 1) {
        HuAudFXPlay(0x3E0);
    }
    if (time < 5) {
        Center.x = chipShotChallenge_HolePos.x;
        Center.y = chipShotChallenge_HolePos.y + 200.0f;
        Center.z = chipShotChallenge_HolePos.z;
        chipShotChallenge_CarrierPos.x = chipShotChallenge_HolePos.x + 1000.0f;
        chipShotChallenge_CarrierPos.y = chipShotChallenge_HolePos.y + 300.0f;
        chipShotChallenge_CarrierPos.z = chipShotChallenge_HolePos.z;
        Hu3DModelPosSet(obj->model[5], chipShotChallenge_CarrierPos.x, chipShotChallenge_CarrierPos.y, chipShotChallenge_CarrierPos.z);
    } else if (time < 35) {
        Hu3DModelAttrChange(obj->model[6], 4, 0);
        Hu3DModelAttrChange(obj->model[4], 4, 0);
        Hu3DModelPosSet(obj->model[6], chipShotChallenge_CarrierPos.x, chipShotChallenge_CarrierPos.y, chipShotChallenge_CarrierPos.z);
        Hu3DModelPosSet(obj->model[5], chipShotChallenge_CarrierPos.x, chipShotChallenge_CarrierPos.y, chipShotChallenge_CarrierPos.z);
        chipShotChallenge_CarrierPos.x -= 33.333332f;
        chipShotChallenge_CarrierPos.y -= 3.3333333f;
        chipShotChallenge_CarrierPos.z += 0.0f;
        if (time < 21) {
            chipShotChallenge_FlagHeight = chipShotChallenge_CarrierPos.y;
            chipShotChallenge_FlagPos.x -= 66.666664f;
            chipShotChallenge_FlagWobbleSize = 30.0f;
        } else {
            chipShotChallenge_FlagPos.x = chipShotChallenge_CarrierPos.x;
            chipShotChallenge_FlagPos.y = chipShotChallenge_CarrierPos.y;
            chipShotChallenge_FlagPos.z = chipShotChallenge_CarrierPos.z;
        }
    } else if (time < 65) {
        Hu3DModelPosSet(obj->model[6], chipShotChallenge_CarrierPos.x, chipShotChallenge_CarrierPos.y, chipShotChallenge_CarrierPos.z);
        chipShotChallenge_IntroCamDir.x = chipShotChallenge_HolePos.x;
        chipShotChallenge_IntroCamDir.y = chipShotChallenge_HolePos.y;
        chipShotChallenge_IntroCamDir.z = chipShotChallenge_HolePos.z;
        HuVecNormalizeCheck(&chipShotChallenge_IntroCamDir);
        chipShotChallenge_IntroCamSpeed = HuSqrtf(chipShotChallenge_HolePos.x * chipShotChallenge_HolePos.x + chipShotChallenge_HolePos.y * chipShotChallenge_HolePos.y + chipShotChallenge_HolePos.z * chipShotChallenge_HolePos.z) / 30.0f;
        chipShotChallenge_CarrierPos.x -= 33.333332f;
        chipShotChallenge_CarrierPos.y += 3.3333333f;
        chipShotChallenge_CarrierPos.z += 0.0f;
        chipShotChallenge_FlagPos.x -= 66.666664f;
        if (chipShotChallenge_FlagPos.x < chipShotChallenge_HolePos.x) {
            chipShotChallenge_FlagPos.x = chipShotChallenge_HolePos.x;
            if (chipShotChallenge_FlagSoundF != 0) {
                HuAudFXPlayPlayerChecked(0x3DE, 0);
                chipShotChallenge_FlagSoundF = 0;
            }
        }
    } else {
        Hu3DModelAttrChange(obj->model[6], 4, 4);
        Center.x -= chipShotChallenge_IntroCamDir.x * chipShotChallenge_IntroCamSpeed;
        Center.y -= chipShotChallenge_IntroCamDir.y * chipShotChallenge_IntroCamSpeed;
        Center.z -= chipShotChallenge_IntroCamDir.z * chipShotChallenge_IntroCamSpeed;
    }
    if (chipShotChallenge_FlagHeight > -1000.0f) {
        chipShotChallenge_FlagHeight += chipShotChallenge_FlagFallPhase * chipShotChallenge_FlagFallPhase * (chipShotChallenge_FlagFallPhase >= 0.0f ? -37.5f : 37.5f);
        chipShotChallenge_FlagFallPhase += D_800EB72C_minigame;
        if (chipShotChallenge_FlagFallPhase > 1.2f) {
            chipShotChallenge_FlagFallPhase = 1.2f;
        }
        if (chipShotChallenge_FlagHeight < 0.0f) {
            chipShotChallenge_FlagHeight = 0.0f;
        }
        if (chipShotChallenge_FlagHeight == 0.0f) {
            chipShotChallenge_FlagWobbleSize *= 0.9f;
            chipShotChallenge_FlagWobble += 50.0f;
        }
        chipShotChallenge_FlagPos.y = chipShotChallenge_FlagHeight;
        Hu3DModelRotSet(obj->model[5], 0.0f, 0.0f, sindf(chipShotChallenge_FlagWobble) * chipShotChallenge_FlagWobbleSize);
        Hu3DModelPosSet(obj->model[5], chipShotChallenge_FlagPos.x, chipShotChallenge_HolePos.y + chipShotChallenge_FlagPos.y, chipShotChallenge_FlagPos.z);
    } else {
        Hu3DModelPosSet(obj->model[6], chipShotChallenge_CarrierPos.x, chipShotChallenge_CarrierPos.y, chipShotChallenge_CarrierPos.z);
        Hu3DModelRotSet(obj->model[5], 0.0f, 0.0f, 30.0f);
    }
}

// Picks the winners, runs the end camera and moves the scenery.
void chipShotChallenge_UpdateCourse(omObjData *obj) {
    ChipShotActorWork *work;
    omObjData *player;
    f32 minDist;
    f32 scale;
    s32 time;
    s32 file;
    s32 i;
    s32 j;
    s32 chr;

    if (omPauseChk() + D_800D6A90_main == 0) {
        time = MgFlowTimeGet();
        switch (MgFlowUpdate()) {
            case 0:
                chipShotChallenge_UpdateIntro(obj);
                break;
            case 1:
                Hu3DModelRotSet(obj->model[5], 0.0f, 0.0f, 0.0f);
                break;
            case 2:
                if (chipShotChallenge_TurnNo < 0) {
                    chipShotChallenge_TurnNo = 0;
                }
                chipShotChallenge_EndCamDir.x = Center.x;
                chipShotChallenge_EndCamDir.y = Center.y - 200.0f;
                chipShotChallenge_EndCamDir.z = Center.z;
                HuVecNormalizeCheck(&chipShotChallenge_EndCamDir);
                chipShotChallenge_EndCamSpeed = HuSqrtf(Center.x * Center.x + Center.y * Center.y + Center.z * Center.z) / 30.0f;
                break;
            case 3:
                if (time == 0) {
                    minDist = 10000.0f;
                    for (i = 0; i < 4; i++) {
                        if (chipShotChallenge_Distances[i] < minDist) {
                            minDist = chipShotChallenge_Distances[i];
                            chipShotChallenge_Closest = i;
                        }
                        if (chipShotChallenge_Distances[i] == 0.0f) {
                            chipShotChallenge_WinnerNum++;
                            chipShotChallenge_LoserF[i] = 0;
                        }
                    }
                    if (chipShotChallenge_WinnerNum != 0) {
                        chipShotChallenge_FlowData[6] = chipShotChallenge_WinnerNum - 1;
                        for (i = 0, j = 0; i < 4; i++) {
                            if (chipShotChallenge_Distances[i] == 0.0f) {
                                chipShotChallenge_FlowData[0x18 + j++] = i;
                            }
                        }
                    } else {
                        for (i = 0; i < 4; i++) {
                            if (i != chipShotChallenge_Closest && (s32)minDist == (s32)chipShotChallenge_Distances[i]) {
                                chipShotChallenge_Closest = -1;
                            }
                        }
                        if (chipShotChallenge_Closest == -1) {
                            chipShotChallenge_FlowData[6] = 4;
                        } else {
                            chipShotChallenge_FlowData[6] = 0;
                            chipShotChallenge_FlowData[0x18] = chipShotChallenge_Closest;
                            chipShotChallenge_LoserF[chipShotChallenge_Closest] = 0;
                            chipShotChallenge_WinnerNum++;
                        }
                    }
                }
                Center.x -= chipShotChallenge_EndCamDir.x * chipShotChallenge_EndCamSpeed;
                Center.y -= chipShotChallenge_EndCamDir.y * chipShotChallenge_EndCamSpeed;
                Center.z -= chipShotChallenge_EndCamDir.z * chipShotChallenge_EndCamSpeed;
                CRot.y *= 0.9f;
                if (Center.z >= 0.0f) {
                    Center.x = 0.0f;
                    Center.y = 200.0f;
                    Center.z = 0.0f;
                    CRot.y = 0.0f;
                }
                break;
            case 4:
                if (D_800EB934_minigame == 1) {
                    for (i = 0; i < 4; i++) {
                        player = D_800EC598_minigame[i];
                        if (chipShotChallenge_LoserF[(&chipShotChallenge_TurnOrder)[i]] == 0) {
                            work = player->data;
                            MgPlayerMotionSet(player, 5);
                            chr = GwPlayer[work->player].chr;
                            file = D_800A178C_main[chr][0];
                            HuCharTexAnimStart(player->model[0], 2, chr, player->model[4]);
                            CharVoicePlay(file | 0x2F);
                            GwPlayer[work->player].bonusCoin += 10;
                        } else {
                            MgPlayerMotionSet(player, 6);
                        }
                    }
                }
                break;
            case 5:
                WipeCreateOut(0, 20);
                obj->func = (void (*)(omObjData *))chipShotChallenge_ExitAfterFade;
                break;
        }
        MgShadowConform(obj->model[4], &chipShotChallenge_HoleNormal);
        for (i = 0; i < 5; i++) {
            Hu3DModelPosSet(obj->model[i + 7], sindf(chipShotChallenge_DecorAngles[i]) * chipShotChallenge_DecorRadii[i], chipShotChallenge_DecorHeights[i], cosdf(chipShotChallenge_DecorAngles[i]) * chipShotChallenge_DecorRadii[i] - 1000.0f);
            Hu3DModelRotSet(obj->model[i + 7], 0.0f, CRot.y, 0.0f);
            scale = sindf(chipShotChallenge_DecorPhases[i]) * 0.25f + 2.5f;
            Hu3DModelScaleSet(obj->model[i + 7], scale, scale, scale);
            chipShotChallenge_DecorPhases[i] = HuAngleWrap(chipShotChallenge_DecorPhases[i] + chipShotChallenge_DecorSpeeds[i] * 30.0f);
            chipShotChallenge_DecorAngles[i] = HuAngleWrap(chipShotChallenge_DecorAngles[i] + chipShotChallenge_DecorSpeeds[i]);
            if (chipShotChallenge_DecorAngles[i] > 260.0f) {
                chipShotChallenge_DecorAngles[i] = 100.0f;
            }
        }
        for (i = 0; i < D_800EC280_minigame; i++) {
            ((ChipShotActorWork *)D_800EC598_minigame[i]->data)->camDir = CRot.y;
        }
        if (D_800D530C_main == 1) {
            WipeCreateOut(0, 20);
            HuAudSeqFadeOut(30);
            HuAudFXFadeOutAll(30);
            obj->func = (void (*)(omObjData *))chipShotChallenge_ExitAfterFade;
        }
    }
}

// Creates the course and places the hole at random.
void chipShotChallenge_InitCourse(omObjData *obj) {
    Vec4f pos;
    ChipShotCourseWork *work;
    f32 angle;
    f32 dist;
    f32 y;
    s32 attr = 0x2B9;

    D_800EB73C_minigame = 20.0f;
    if (rand8() > 128) {
        obj->model[0] = ModelRead(0x3C0000, attr);
    } else {
        obj->model[0] = ModelRead(0x3C0001, attr);
    }
    obj->model[1] = ModelRead(0x3C0002, attr);
    obj->model[2] = ModelRead(0x3C0003, attr);
    obj->model[3] = ModelRead(0x3C0004, attr);
    obj->model[4] = ModelRead(0x3C0005, attr);
    obj->model[5] = ModelRead(0x3C0009, attr);
    MgModelVtxBufCopy(obj->model[4]);
    chipShotChallenge_CarrierWord = obj->model[6] = ModelRead(0xA0089, attr);
    obj->model[7] = ModelRead(0x210029, attr);
    obj->model[8] = Hu3DModelLink(obj->model[7]);
    obj->model[9] = Hu3DModelLink(obj->model[7]);
    obj->model[10] = Hu3DModelLink(obj->model[7]);
    obj->model[11] = Hu3DModelLink(obj->model[7]);
    Hu3DModelScaleSet(obj->model[7], 2.0f, 2.0f, 2.0f);
    Hu3DModelScaleSet(obj->model[8], 2.0f, 2.0f, 2.0f);
    Hu3DModelScaleSet(obj->model[9], 2.0f, 2.0f, 2.0f);
    Hu3DModelScaleSet(obj->model[10], 2.0f, 2.0f, 2.0f);
    Hu3DModelScaleSet(obj->model[11], 2.0f, 2.0f, 2.0f);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -1000.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    work = obj->data = HuMemAllocTag(sizeof(ChipShotCourseWork), 31000);
    memset(work, 0, sizeof(ChipShotCourseWork));
    obj->func = chipShotChallenge_UpdateCourse;
    work->unused03 = 1;
    func_800E147C_minigame(obj);
    MgObjFlagSet(obj, 1, 0);
    MgFloorSlowdownSet(obj, 0.1f);
    MgFloorGripSet(obj, D_800EB73C_minigame);
    MgFloorTiltScaleSet(obj, 25.0f);
    func_800E1468_minigame(obj);
    work->unused04 = 0;
    omSetStatBit(obj, 0xA0);
    while (TRUE) {
        angle = rand8() * 1.4117647f;
        if (angle > 10.0f && !(angle > 170.0f && angle < 190.0f) && angle < 350.0f) {
            break;
        }
    }
    dist = rand8() * 1.5f;
    if (dist < 200.0f) {
        dist = 200.0f;
    }
    chipShotChallenge_HolePos.x = sindf(angle) * dist;
    y = 50.0f;
    chipShotChallenge_HolePos.y = y;
    chipShotChallenge_HolePos.z = cosdf(angle) * dist + -1000.0f;
    pos.x = chipShotChallenge_HolePos.x;
    pos.y = y;
    pos.z = chipShotChallenge_HolePos.z;
    chipShotChallenge_HolePos.y = chipShotChallenge_GetGroundHeight(&pos, &chipShotChallenge_HoleNormal);
    Hu3DModelScaleSet(obj->model[4], 0.625f, 0.625f, 0.625f);
    Hu3DModelPosSet(obj->model[4], chipShotChallenge_HolePos.x, chipShotChallenge_HolePos.y + 5.0f, chipShotChallenge_HolePos.z);
    Hu3DModelPosSet(obj->model[5], chipShotChallenge_HolePos.x, chipShotChallenge_HolePos.y - 10.0f, chipShotChallenge_HolePos.z);
    chipShotChallenge_InitConfetti();
}

// Creates the confetti models.
void chipShotChallenge_InitConfetti(void) {
    ChipShotFileTable files = { { 0xB002B, 0xB002C, 0xB002D, 0xB002E } };
    s16 i;
    s16 model;

    for (i = 0; i < 4; i++) {
        model = ModelRead3(files.file[i], 0xAA9);
        chipShotChallenge_Confetti[i].model = model;
        HmfAnimFrameSet(HmfAnimRead(HmfModelData[model].hmf, 0xB0048, "e268p01_I8"), i * 2);
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelObjAllAttrChange(model, 0x20000, 0x20000);
        Hu3DModelRemakeStatic(model);
        Hu3DModelVtxBufferCopy(model);
        Hu3DModelDynamicFree(model);
        HuParticleSetup(model, -1, 0, chipShotChallenge_UpdateParticles);
    }
}

// Adds a piece to some of the confetti models.
void chipShotChallenge_SpawnConfetti(void) {
    s16 i = 0;
    ChipShotSlot *slots = chipShotChallenge_Confetti;

    for (; i < 4; i++) {
        if (((chipShotChallenge_ConfettiTimer + i) & 3) == 0) {
            chipShotChallenge_SpawnParticle(slots[i].model);
        }
    }
    chipShotChallenge_ConfettiTimer++;
}

// Restarts one finished particle above the hole.
void chipShotChallenge_SpawnParticle(s16 model) {
    FallParticle *p;
    HmfData *hmf;
    s16 count;
    s16 i;

    hmf = HmfModelData[model].hmf;
    p = ((FallParticleOwner *)HmfModelData[model].unkBC)->list;
    count = hmf->unk1A;
    for (i = 0; i < count; i++, p++) {
        if (p->pos.y <= 0.0f) {
            p->pos.x = (rand8() - 127.0f) * 2.0f;
            p->pos.y = chipShotChallenge_HoleY + 700.0f;
            p->pos.z = (rand8() * 125 >> 5) - 500;
            p->vel.x = ((s32)((u32)(rand8() * 5) >> 7) - 5) / 2.0f;
            p->vel.y = 0.0f;
            p->vel.z = ((s32)((u32)(rand8() * 5) >> 7) - 5) / 2.0f;
            p->life = 5.0f;
            return;
        }
    }
}

// Moves the particles of a confetti model.
void chipShotChallenge_UpdateParticles(s16 model) {
    HmfData *hmf = HmfModelData[model].hmf;
    FallParticleOwner *owner = (FallParticleOwner *)HmfModelData[model].unkBC;
    u16 count = hmf->unk1A;
    FallParticle *p;
    s16 i;

    if (owner->init == 0) {
        owner->flags &= ~4;
        p = owner->list;
        for (i = 0; i < (s16)count; i++, p++) {
            p->pos.x = p->pos.y = p->pos.z = 0.0f;
            p->rot.x = p->rot.y = p->rot.z = 0.0f;
            p->life = 0.0f;
            p->scale = 1.0f;
        }
        owner->init++;
    }
    p = owner->list;
    for (i = 0; i < (s16)count; i++, p++) {
        if (p->pos.y > 0.0f) {
            p->pos.x += p->vel.x;
            p->pos.y = (p->vel.y - 15.0f) + p->pos.y;
            p->pos.z += p->vel.z;
        } else {
            p->life = 0.0f;
        }
    }
}

// Creates the aim arc, distance digits and result signs.
void chipShotChallenge_InitHud(omObjData *obj) {
    void *file;
    s16 digits;
    s16 marks;
    s16 grp;
    s32 sprId;
    s16 x;
    s16 i;

    D_800D51FC_main = D_800D5410_main = 0.0f;
    obj->model[1] = ModelRead(0x3C0007, 0xAD9);
    obj->model[2] = ModelRead(0x3C0007, 0xAD9);
    obj->model[3] = ModelRead(0x3C0007, 0xAD9);
    obj->model[4] = ModelRead(0x3C0007, 0xAD9);
    obj->model[5] = ModelRead(0x3C0007, 0xAD9);
    obj->model[6] = ModelRead(0x3C0007, 0xAD9);
    obj->model[7] = ModelRead(0x3C0007, 0xAD9);
    obj->model[8] = ModelRead(0x3C0007, 0xAD9);
    obj->model[9] = ModelRead(0x3C0007, 0xAD9);
    obj->model[10] = ModelRead(0x3C0007, 0xAD9);
    D_800D51FC_main = D_800D5410_main = 1.0f;
    obj->func = chipShotChallenge_UpdateAimArc;
    file = DataRead(0x2D);
    digits = HuSprResRead(file);
    DataClose(file);
    file = DataRead(0x3C001F);
    marks = HuSprResRead(file);
    DataClose(file);
    sprId = HuSprGrpCreate(4, 5);
    chipShotChallenge_DigitGrpWord = sprId;
    grp = sprId;
    HuSprResSet(grp, 0, digits, 0);
    HuSprAttrReset(grp, 0, 0xFFFF);
    HuSprAttrSet(grp, 0, 0x8000);
    HuSprPosSet(grp, 0, 128, 100);
    HuSprPriSet(grp, 0, 1);
    x = 15;
    for (i = 1; i < 4; i++) {
        HuSprPriSet(grp, i, 1);
        HuSprResSet(grp, i, digits, 0);
        HuSprPosSet(grp, i, x, 0);
        HuSprAttrReset(grp, i, 0xFFFF);
        HuSprAttrSet(grp, i, 0x8000);
        if (i == 1) {
            x += 20;
        } else {
            x += 15;
        }
        HuSprParentSet(grp, i, 0);
    }
    HuSprAttrReset(grp, 2, 0x8000);
    grp = HuSprGrpCreate(2, 5);
    chipShotChallenge_MarkGrpWord = grp;
    HuSprResSet(grp, 0, marks, 0);
    HuSprAttrReset(grp, 0, 0xFFFF);
    HuSprAttrSet(grp, 0, 0x8000);
    HuSprPosSet(grp, 0, 159, 100);
    HuSprPriSet(grp, 0, 1);
    HuSprPriSet(grp, 1, 1);
    HuSprResSet(grp, 1, marks, 0);
    HuSprPosSet(grp, 1, 35, 0);
    HuSprAttrReset(grp, 1, 0xFFFF);
    HuSprAttrSet(grp, 1, 0x8000);
    HuSprParentSet(grp, 1, 0);
    HuSprAttrReset(grp, 2, 0x8000);
    chipShotChallenge_OutSignWord = ModelRead(0x3C001D, 0xAD9);
    chipShotChallenge_CupInSignWord = ModelRead(0x3C001C, 0xAD9);
}

// Shows the ball's distance from the hole.
void chipShotChallenge_ShowDistance(s16 value) {
    s16 *group;
    s16 *digits;
    s16 digit;
    s16 rest;

    if ((s16)(value / 1000) != 0) {
        group = &chipShotChallenge_DigitGrp;
        HuSprAttrReset(*group, 0, 0x8000);
        HuSprAnmSet(*group, 0, value / 1000, 0);
        HuSprAnmModeSet(*group, 0, 1);
    }
    rest = value - (s16)(value / 1000) * 1000;
    digits = &chipShotChallenge_DigitGrp;
    HuSprAttrReset(*digits, 1, 0x8000);
    digit = rest / 100;
    HuSprAnmSet(*digits, 1, digit, 0);
    HuSprAnmModeSet(*digits, 1, 1);
    rest -= digit * 100;
    HuSprAttrReset(*digits, 2, 0x8000);
    digit = rest / 10;
    HuSprAnmSet(*digits, 2, digit, 0);
    HuSprAnmModeSet(*digits, 2, 1);
    value = rest - digit * 10;
    HuSprAttrReset(*digits, 3, 0x8000);
    HuSprAnmSet(*digits, 3, value, 0);
    HuSprAnmModeSet(*digits, 3, 1);
    group = &chipShotChallenge_MarkGrp;
    HuSprAttrReset(*group, 0, 0x8000);
    HuSprImageSet(*group, 0, 1);
    HuSprAttrReset(*group, 1, 0x8000);
    HuSprImageSet(*group, 1, 0);
}

// Celebration when the ball goes in.
void chipShotChallenge_ShowCupIn(void) {
    Vec dir;
    f32 x;
    f32 y;
    f32 z;
    s16 *sign;
    s16 *lakitu;

    x = dir.x = chipShotChallenge_BallObj->trans.x;
    dir.y = chipShotChallenge_BallObj->trans.y;
    z = dir.z = chipShotChallenge_BallObj->trans.z;
    HuVecNormalizeCheck(&dir);
    if (chipShotChallenge_RestTimer < 31) {
        y = chipShotChallenge_HolePos.y + 700.0f - chipShotChallenge_RestTimer * 10.0f;
        Center.y *= 1.02f;
        chipShotChallenge_BobAngle = -9.0f;
        if (chipShotChallenge_CupSoundF != 0) {
            HuAudFXPlay(0x3DF);
            chipShotChallenge_CupSoundF = 0;
        }
    } else {
        y = chipShotChallenge_HolePos.y + 400.0f + sindf(chipShotChallenge_BobAngle) * 100.0f;
        chipShotChallenge_BobAngle -= 9.0f;
        Center.y *= 1.02f;
        chipShotChallenge_CupSoundF = -1;
    }
    if (chipShotChallenge_RestTimer < 101) {
        chipShotChallenge_SpawnConfetti();
    }
    Hu3DModelPosSet(chipShotChallenge_Confetti[0].model, chipShotChallenge_HolePos.x, chipShotChallenge_HolePos.y, chipShotChallenge_HolePos.z);
    Hu3DModelPosSet(chipShotChallenge_Confetti[1].model, chipShotChallenge_HolePos.x, chipShotChallenge_HolePos.y, chipShotChallenge_HolePos.z);
    Hu3DModelPosSet(chipShotChallenge_Confetti[2].model, chipShotChallenge_HolePos.x, chipShotChallenge_HolePos.y, chipShotChallenge_HolePos.z);
    Hu3DModelPosSet(chipShotChallenge_Confetti[3].model, chipShotChallenge_HolePos.x, chipShotChallenge_HolePos.y, chipShotChallenge_HolePos.z);
    if (chipShotChallenge_HolePos.y + 400.0f < Center.y) {
        Center.y = chipShotChallenge_HolePos.y + 400.0f;
    }
    lakitu = &chipShotChallenge_Carrier;
    Hu3DModelPosSet(*lakitu, x, y, z);
    sign = &chipShotChallenge_CupInSign;
    Hu3DModelPosSet(*sign, x, y, z);
    Hu3DModelRotSet(*lakitu, 0.0f, CRot.y, 0.0f);
    Hu3DModelRotSet(*sign, 0.0f, CRot.y, 0.0f);
    Hu3DModelAttrChange(*sign, 4, 0);
    Hu3DModelAttrChange(*lakitu, 4, 0);
}

// Sign for a ball that is out.
void chipShotChallenge_ShowOut(void) {
    Vec dir;
    f32 x;
    f32 y;
    f32 z;
    s16 *sign;
    s16 *lakitu;

    x = dir.x = chipShotChallenge_BallObj->trans.x;
    dir.y = chipShotChallenge_BallObj->trans.y;
    z = dir.z = chipShotChallenge_BallObj->trans.z;
    HuVecNormalizeCheck(&dir);
    if (chipShotChallenge_RestTimer == 1) {
        HuAudFXPlayPlayerChecked(0x3DC, chipShotChallenge_TurnNo);
    }
    if (chipShotChallenge_RestTimer < 31) {
        y = chipShotChallenge_RestTimer * 10.0f + -200.0f;
    } else {
        y = 100.0f;
    }
    x += dir.x * 200.0f;
    z += dir.z * 200.0f;
    lakitu = &chipShotChallenge_Carrier;
    Hu3DModelPosSet(*lakitu, x, y, z);
    sign = &chipShotChallenge_OutSign;
    Hu3DModelPosSet(*sign, x, y, z);
    Hu3DModelRotSet(*lakitu, 0.0f, CRot.y, 0.0f);
    Hu3DModelRotSet(*sign, 0.0f, CRot.y, 0.0f);
    Hu3DModelAttrChange(*sign, 4, 0);
    Hu3DModelAttrChange(*lakitu, 4, 0);
}

// Hides the distance and the signs.
void chipShotChallenge_HideResults(void) {
    s16 *group = &chipShotChallenge_DigitGrp;

    HuSprAttrSet(*group, 0, 0x8000);
    HuSprAttrSet(*group, 1, 0x8000);
    HuSprAttrSet(*group, 2, 0x8000);
    HuSprAttrSet(*group, 3, 0x8000);
    group = &chipShotChallenge_MarkGrp;
    HuSprAttrSet(*group, 0, 0x8000);
    HuSprAttrSet(*group, 1, 0x8000);
    Hu3DModelAttrChange(chipShotChallenge_OutSign, 4, 4);
    Hu3DModelAttrChange(chipShotChallenge_CupInSign, 4, 4);
    if ((u32)(MgFlowStateGet() & 0xFF) >= 2) {
        Hu3DModelAttrChange(chipShotChallenge_Carrier, 4, 4);
    }
}

// Creates the ball and its shadow.
void chipShotChallenge_InitBall(omObjData *obj) {
    ChipShotBallWork *work;
    s32 i;

    obj->data = HuMemAllocTag(sizeof(ChipShotBallWork), 31000);
    memset(obj->data, 0, sizeof(ChipShotBallWork));
    work = obj->data;
    obj->model[0] = ModelRead(0x3C0008, 0xAB9);
    obj->model[1] = ModelRead2(9, 0xAB9);
    MgModelVtxBufCopy(obj->model[1]);
    work->unused44 = 0.3f;
    work->unused48 = 60.0f;
    work->snapDist = 50.0f;
    work->unused3C = 0;
    work->unused78 = 0;
    work->unused52 = 7;
    work->unused7C = 0;
    work->unused50 = 0;
    work->unused40 = 0;
    work->fallPhase = 1000.0f;
    work->unused74 = 0.5f;
    work->unused54 = 1;
    for (i = 0; i < 9; i++) {
        work->unused84[i] = 0;
    }
    MgPlayerHitFlagSet(obj, 0, 2);
    obj->scale.x = obj->scale.y = obj->scale.z = 0.5f;
    Hu3DModelScaleSet(obj->model[1], 0.4f, 0.4f, 0.4f);
    obj->func = chipShotChallenge_UpdateBall;
}

// Creates a golfer with their club.
ChipShotGolferWork *chipShotChallenge_InitGolfer(omObjData *obj, s32 player) {
    ChipShotGolferWork *work;
    s32 chr;
    s32 modelFile;
    s32 modelDir;
    s32 attr;
    s32 i;

    modelFile = D_800A178C_main[GwPlayer[player].chr][2];
    modelDir = D_800A178C_main[GwPlayer[player].chr][0];
    attr = 0xAA9;
    chr = GwPlayer[player].chr;
    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    work = obj->data = HuMemAllocTag(sizeof(ChipShotGolferWork), 31000);
    memset(work, 0, sizeof(ChipShotGolferWork));
    work->motion = HuMemAllocTag(obj->mtncnt * 0xC, 31000);
    obj->model[0] = ModelRead(modelDir | modelFile, attr);
    obj->model[1] = ModelRead(9, attr);
    HuCharTexAnimLoad(obj->model[0], 2, chr, HuCharDataIdTableGet(chr, 2, 0));
    obj->model[4] = HuSprAnimDataLoad(HuCharDataIdTableGet(chr, 2, 1));
    MgPlayerMotionRegister(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegister(obj, 1, HuCharDataIdGet(chr, 1), 1, 0);
    MgPlayerMotionRegister(obj, 2, HuCharDataIdGet(chr, 0x5E), 1, 0);
    MgPlayerMotionRegister(obj, 3, HuCharDataIdGet(chr, 0x5F), 0, 0);
    MgPlayerMotionRegister(obj, 5, HuCharDataIdGet(chr, 0x2F), 0, 0);
    MgPlayerMotionRegister(obj, 6, HuCharDataIdGet(chr, 0x36), 0, 0);
    obj->model[2] = ModelRead((chr + 10) | 0x3C0000, attr);
    obj->model[3] = ModelRead((chr + 18) | 0x3C0000, 0x4AD);
    Hu3DModelHookSet(obj->model[2], obj->model[0], "item_hook");
    Hu3DModelAttrChange(obj->model[2], 0x4000, 0x4000);
    Hu3DModelColorChangeInit(obj->model[3]);
    Hu3DModelTPLvlSet(obj->model[3], 0x80);
    work->power = 50.0f;
    obj->func = chipShotChallenge_UpdateGolfer;
    work->step = 0;
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    obj->rot.y = 90.0f;
    work->player = player;
    work->pad = GwPlayer[player].pad;
    return work;
}

// Creates the first golfer in the turn order.
void chipShotChallenge_InitGolfer1(omObjData *obj) {
    ChipShotGolferWork *work = chipShotChallenge_InitGolfer(obj, chipShotChallenge_TurnOrder);

    obj->trans.x = -300.0f;
    obj->trans.z = 20.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    work->turnNo = 0;
}

// Creates the second golfer in the turn order.
void chipShotChallenge_InitGolfer2(omObjData *obj) {
    ChipShotGolferWork *work = chipShotChallenge_InitGolfer(obj, chipShotChallenge_TurnOrder1);

    obj->trans.x = -600.0f;
    obj->trans.z = 20.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    work->turnNo = 1;
}

// Creates the third golfer in the turn order.
void chipShotChallenge_InitGolfer3(omObjData *obj) {
    ChipShotGolferWork *work = chipShotChallenge_InitGolfer(obj, chipShotChallenge_TurnOrder2);

    obj->trans.x = -900.0f;
    obj->trans.z = 20.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    work->turnNo = 2;
}

// Creates the last golfer in the turn order.
void chipShotChallenge_InitGolfer4(omObjData *obj) {
    ChipShotGolferWork *work = chipShotChallenge_InitGolfer(obj, chipShotChallenge_TurnOrder3);

    obj->trans.x = -1200.0f;
    obj->trans.z = 20.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    work->turnNo = 3;
}

// Walk up, aim, swing, follow the ball, then pass the turn.
void chipShotChallenge_UpdateGolfer(omObjData *obj) {
    ChipShotActorWork *work = obj->data;
    Vec up = { 0.0f, 1.0f, 0.0f };
    s32 stickX;
    s32 stickY;
    s32 buttons;
    ChipShotActorWork *ball;
    ChipShotActorWork *hitBall;
    s32 pad;
    s32 player;
    s32 i;

    pad = work->pad;
    player = work->player;
    if (MgFlowStateGet() == 2) {
        stickX = D_800CBB6E_main[pad];
        stickY = D_800D20A1_main[pad];
        buttons = (u16)D_800CDA7C_main[pad];
        if (stickX > 60) {
            stickX = 60;
        }
        if (stickY > 60) {
            stickY = 60;
        }
        if (stickX < -60) {
            stickX = -60;
        }
        if (stickY < -60) {
            stickY = -60;
        }
    } else {
        stickX = stickY = buttons = 0;
    }
    if (chipShotChallenge_TurnNo == work->turnNo) {
        chipShotChallenge_ComInput(obj, &stickX, &stickY, &buttons);
        switch (work->step) {
            case 0:
                MgPlayerMotionSet(obj, 1);
                work->step = 1;
                break;
            case 1:
                obj->trans.x += 5.0f;
                if (obj->trans.x > -90.0f) {
                    MgPlayerMotionSet(obj, 2);
                    work->step = 2;
                    chipShotChallenge_AimingF = 1;
                    obj->trans.x = -90.0f;
                    GMesCreate(0x1A, 10, 0xA0, 0x18);
                    chipShotChallenge_AimTimer = 300;
                }
                MgShadowConform(chipShotChallenge_BallObj->model[1], &up);
                chipShotChallenge_UnusedA96C -= 5;
                if (chipShotChallenge_UnusedA96C < 100) {
                    chipShotChallenge_UnusedA96C = 100;
                }
                break;
            case 2:
                GMesTimerValueSet(chipShotChallenge_AimTimer / 30 + 1);
                if ((buttons & 0x8000) || chipShotChallenge_AimTimer == 0) {
                    MgPlayerMotionSet(obj, 3);
                    work->step = 3;
                    chipShotChallenge_AimingF = 0;
                    chipShotChallenge_SwingTimer = 0;
                    GMesTimerEnd();
                }
                work->dir -= stickX / 50.0f;
                if (work->dir > 30.0f) {
                    work->dir = 30.0f;
                }
                if (work->dir < -30.0f) {
                    work->dir = -30.0f;
                }
                work->power -= stickY / 50.0f;
                if (work->power > 100.0f) {
                    work->power = 100.0f;
                }
                if (work->power < 60.0f) {
                    work->power = 60.0f;
                }
                chipShotChallenge_AimDir = work->dir;
                chipShotChallenge_AimPower = work->power;
                chipShotChallenge_UnusedA830 = chipShotChallenge_AimPower / 20.0f;
                obj->trans.x = sindf(work->dir + 90.0f) * -90.0f;
                obj->trans.z = cosdf(work->dir + 90.0f) * -90.0f + 20.0f;
                obj->rot.y = work->dir + 90.0f;
                CRot.y = work->dir / 40.0f;
                chipShotChallenge_AimTimer--;
                break;
            case 3:
                if (chipShotChallenge_SwingTimer == 38) {
                    work->step = 4;
                    hitBall = chipShotChallenge_BallObj->data;
                    hitBall->power = work->power / 5.0f;
                    hitBall->dir = work->dir + 180.0f;
                    hitBall->fallPhase = -1.2f - work->power / 300.0f;
                    chipShotChallenge_BallHitF = 1;
                    chipShotChallenge_CupState = 0;
                    chipShotChallenge_OutOfBoundsF = 0;
                    HuAudFXPlayPlayerChecked(0x3DA, player);
                    omVibrate(player, 5, 0, 5);
                }
                chipShotChallenge_SwingTimer++;
                chipShotChallenge_UnusedA96C += 2;
                if (chipShotChallenge_UnusedA96C > 240) {
                    chipShotChallenge_UnusedA96C = 240;
                }
                break;
            case 4:
                if (fabs(CRot.y) < fabs(work->dir)) {
                    CRot.y *= 1.05f;
                }
                chipShotChallenge_UnusedA96C += 2;
                if (chipShotChallenge_UnusedA96C > 240) {
                    chipShotChallenge_UnusedA96C = 240;
                }
                chipShotChallenge_AimDir -= chipShotChallenge_Curve;
                Center.x += sindf(chipShotChallenge_AimDir + 180.0f) * chipShotChallenge_BallSpeed;
                Center.z += cosdf(chipShotChallenge_AimDir + 180.0f) * chipShotChallenge_BallSpeed;
                if (chipShotChallenge_RestTimer >= 70) {
                    ball = chipShotChallenge_BallObj->data;
                    if (chipShotChallenge_CupState != 1 || chipShotChallenge_RestTimer >= 151) {
                        chipShotChallenge_TurnNo++;
                        ball->slideX = 0.0f;
                        ball->camDir = 0.0f;
                        ball->slideZ = 0.0f;
                        if (chipShotChallenge_TurnNo == 4) {
                            MgFlowStateSet(3);
                            for (i = 0; i < 4; i++) {
                                D_800EC598_minigame[i]->trans.x = chipShotChallenge_EndPositions[i][0];
                                D_800EC598_minigame[i]->trans.y = chipShotChallenge_EndPositions[i][1];
                                D_800EC598_minigame[i]->trans.z = chipShotChallenge_EndPositions[i][2];
                                D_800EC598_minigame[i]->rot.y = 0.0f;
                                Hu3DModelPosSet(D_800EC598_minigame[i]->model[1], chipShotChallenge_EndPositions[i][0], chipShotChallenge_EndPositions[i][1], chipShotChallenge_EndPositions[i][2]);
                                Hu3DModelAttrChange(D_800EC598_minigame[i]->model[0], 4, 0);
                                Hu3DModelAttrChange(D_800EC598_minigame[i]->model[1], 4, 0);
                                Hu3DModelAttrChange(D_800EC598_minigame[i]->model[2], 4, 4);
                                if (chipShotChallenge_OutOfBoundsF != 1) {
                                    Hu3DModelAttrChange(obj->model[3], 4, 0);
                                    Hu3DModelPosSet(obj->model[3], chipShotChallenge_BallObj->trans.x, chipShotChallenge_BallObj->trans.y - 50.0f, chipShotChallenge_BallObj->trans.z);
                                }
                            }
                            Hu3DModelAttrChange(chipShotChallenge_BallObj->model[0], 4, 4);
                            Hu3DModelAttrChange(chipShotChallenge_BallObj->model[1], 4, 4);
                        } else {
                            D_800EC598_minigame[chipShotChallenge_TurnNo]->trans.x = -200.0f;
                            work->step = 5;
                            Hu3DModelPosSet(chipShotChallenge_BallObj->model[1], 0.0f, 3.0f, 0.0f);
                            MgShadowConform(chipShotChallenge_BallObj->model[1], &up);
                            Hu3DModelAttrChange(chipShotChallenge_BallObj->model[1], 4, 0);
                            if (chipShotChallenge_OutOfBoundsF != 1) {
                                Hu3DModelAttrChange(obj->model[3], 4, 0);
                                Hu3DModelPosSet(obj->model[3], chipShotChallenge_BallObj->trans.x, chipShotChallenge_BallObj->trans.y - 50.0f, chipShotChallenge_BallObj->trans.z);
                            }
                            chipShotChallenge_BallHitF = 0;
                            obj->trans.x = -90.0f;
                            chipShotChallenge_BallObj->trans.x = chipShotChallenge_BallObj->trans.y = chipShotChallenge_BallObj->trans.z = 0.0f;
                            ball->dir = ball->power = 0.0f;
                            ball->fallPhase = 1000.0f;
                            Hu3DModelAttrChange(obj->model[0], 4, 4);
                            Hu3DModelAttrChange(obj->model[1], 4, 4);
                            Hu3DModelAttrChange(obj->model[2], 4, 4);
                            Center.x = 0.0f;
                            Center.y = 200.0f;
                            Center.z = 0.0f;
                            CRot.y = 0.0f;
                        }
                        MgPlayerMotionSet(obj, 0);
                        chipShotChallenge_RestTimer = 0;
                        chipShotChallenge_AimDir = chipShotChallenge_AimPower = 0.0f;
                    }
                }
                break;
            case 6:
                break;
        }
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    }
    MgPlayerMotionUpdate(obj);
    if (chipShotChallenge_RestTimer == 0) {
        chipShotChallenge_HideResults();
    }
}

// Draws the expected path while aiming.
void chipShotChallenge_UpdateAimArc(omObjData *obj) {
    Vec delta;
    f32 pitch;
    f32 x;
    f32 y;
    f32 z;
    f32 vel;
    f32 base;
    f32 step;
    f32 frame;
    s32 i;

    if (chipShotChallenge_AimingF == 1) {
        pitch = 90.0f;
        z = 0.0f;
        x = 0.0f;
        y = 20.0f;
        vel = chipShotChallenge_AimPower / 3.0f;
        base = (chipShotChallenge_AimPower - 60.0f) / 40.0f * 20.0f;
        step = chipShotChallenge_AimPower / 100.0f;
        for (i = 0; i < 10; i++) {
            Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
            delta.x = x;
            delta.y = y;
            delta.z = z;
            y += vel;
            vel -= 0.1f;
            x += sindf(chipShotChallenge_AimDir + 180.0f) * vel;
            z += cosdf(chipShotChallenge_AimDir + 180.0f) * vel;
            delta.x -= x;
            delta.y -= y;
            delta.z -= z;
            Hu3DModelPosSet(obj->model[i + 1], x, y, z);
            Hu3DModelRotSet(obj->model[i + 1], pitch, 0.0f, 0.0f);
            frame = base + step * i + sindf(chipShotChallenge_ArcWave) * 0.5f;
            if (frame >= 30.0f) {
                frame = 30.0f;
            }
            Hu3DMotionTimeSet(obj->model[i + 1], frame);
            pitch -= 7.0f;
        }
        chipShotChallenge_ArcWave += chipShotChallenge_AimPower / 10.0f;
        chipShotChallenge_ArcAngle = HuAngleWrap(chipShotChallenge_ArcAngle + 10.0f);
    } else {
        for (i = 0; i < 20; i++) {
            Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
        }
    }
}

// Ball flight, bounces, rolling and the result of the shot.
void chipShotChallenge_UpdateBall(omObjData *obj) {
    ChipShotActorWork *work = obj->data;
    f32 x;
    f32 y;
    f32 z;
    f32 dir;
    f32 ground;
    s32 hit;

    HuMtxTransF(HmfModelData[obj->model[0]].mtx, 0.0f, 30.0f, 0.0f);
    if (MgFlowStateGet() == 2) {
        D_800EBE2C_minigame = D_800EC5D8_minigame = 0.0f;
        if (chipShotChallenge_BallHitF != 1) {
            chipShotChallenge_OutSoundF = -1;
            return;
        }
        x = obj->trans.x;
        y = obj->trans.y;
        z = obj->trans.z;
        dir = work->dir;
        if (work->fallPhase != 1000.0f) {
            work->power -= 0.08f;
        } else {
            work->power -= 0.2f;
        }
        if (work->power < 0.0f) {
            work->power = 0.0f;
        }
        x += sindf(dir) * work->power;
        z += cosdf(dir) * work->power;
        if (work->power != 0.0f) {
            x += work->slideX;
            z += work->slideZ;
        }
        chipShotChallenge_BallSpeed = work->power;
        if (work->fallPhase != 1000.0f) {
            y += work->fallPhase * work->fallPhase * (work->fallPhase >= 0.0f ? -25.0f : 25.0f);
            work->fallPhase += D_800EB72C_minigame;
            if (work->fallPhase > D_800EB720_minigame) {
                work->fallPhase = D_800EB720_minigame;
            }
            if (chipShotChallenge_CupState == 1) {
                if (y <= chipShotChallenge_HolePos.y - 40.0f) {
                    work->power = 0.0f;
                }
                Hu3DModelAttrChange(obj->model[1], 4, 4);
            } else {
                ground = chipShotChallenge_MoveBall(obj, x, y, z);
                if (y < ground) {
                    // The one-pass loop is needed to match; it was probably a macro.
                    do {
                        y = ground;
                        HuAudFXPlayPlayerChecked(0x3DD, (s16)chipShotChallenge_TurnNo);
                        hit = 1;
                    } while (0);
                    if (hit) {
                        work->fallPhase = -work->fallPhase * 0.45f;
                        if (work->fallPhase >= -0.3f) {
                            work->fallPhase = 1000.0f;
                        }
                    }
                }
            }
        } else {
            y = chipShotChallenge_MoveBall(obj, x, y, z);
        }
        MgObjTransSet(obj, x + D_800EBE2C_minigame, y, z + D_800EC5D8_minigame);
        chipShotChallenge_BallRollX -= cosdf(dir) * work->power + D_800EC5D8_minigame;
        chipShotChallenge_BallRollX = HuAngleWrap(chipShotChallenge_BallRollX);
        chipShotChallenge_BallRollZ = HuAngleWrap(chipShotChallenge_BallRollZ);
        obj->rot.y = dir;
        Hu3DMtxRotApply(HmfModelData[obj->model[0]].mtx, chipShotChallenge_BallRollX, 0.0f, 0.0f);
        if (chipShotChallenge_BallObj->trans.y < -100.0f || (chipShotChallenge_BallSpeed == 0.0f && chipShotChallenge_CupState != 1)) {
            chipShotChallenge_RestTimer++;
            if (!(chipShotChallenge_BallObj->trans.y < -100.0f) && chipShotChallenge_GroundF == 1) {
                x -= chipShotChallenge_HolePos.x;
                y -= chipShotChallenge_HolePos.y;
                z -= chipShotChallenge_HolePos.z;
                chipShotChallenge_ShowDistance(HuSqrtf(x * x + y * y + z * z));
            } else if (chipShotChallenge_CupState == 1) {
                chipShotChallenge_ShowCupIn();
                if (chipShotChallenge_OutSoundF == -1) {
                    HuAudFXPlayPlayerChecked(0x3DE, (s16)chipShotChallenge_TurnNo);
                    chipShotChallenge_OutSoundF = 0;
                    omVibrate(((ChipShotActorWork *)D_800EC598_minigame[chipShotChallenge_TurnNo]->data)->player, 10, 0, 10);
                }
            } else {
                chipShotChallenge_ShowOut();
                chipShotChallenge_Distances[(&chipShotChallenge_TurnOrder)[chipShotChallenge_TurnNo]] = 10000.0f;
            }
        }
        if (chipShotChallenge_BallObj->trans.y < -100.0f) {
            chipShotChallenge_OutOfBoundsF = 1;
        }
    }
}

// Checks the hole, then returns the ball's height at its new position.
f32 chipShotChallenge_MoveBall(omObjData *obj, f32 x, f32 y, f32 z) {
    ChipShotBallSize *work = obj->data;
    Vec4f pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    pos.w = work->radius;
    chipShotChallenge_CheckCup(obj, x, y, z);
    return chipShotChallenge_ApplyGround(obj, &pos);
}

// Drops the ball in the hole, or bends its path around the rim.
void chipShotChallenge_CheckCup(omObjData *obj, f32 x, f32 y, f32 z) {
    ChipShotActorWork *work = obj->data;
    f32 dx = chipShotChallenge_HolePos.x - x;
    f32 dy = chipShotChallenge_HolePos.y - y;
    f32 dz = chipShotChallenge_HolePos.z - z;
    f32 dist = HuSqrtf(dx * dx + dy * dy + dz * dz);
    f32 angle;

    if (dist < 11.875f) {
        if (chipShotChallenge_CupState != 1) {
            work->power = 0.5f;
            chipShotChallenge_CupState = 1;
        }
        if (work->fallPhase == 1000.0f) {
            work->fallPhase = 0.0f;
        }
        chipShotChallenge_Curve = 0.0f;
        chipShotChallenge_Distances[(&chipShotChallenge_TurnOrder)[chipShotChallenge_TurnNo]] = 0.0f;
    } else if (dist < 25.0f) {
        chipShotChallenge_Distances[(&chipShotChallenge_TurnOrder)[chipShotChallenge_TurnNo]] = dist;
        if (work->fallPhase == 1000.0f) {
            dist = 1.0f - (25.0f - dist) / 13.125f;
            angle = work->dir - 90.0f;
            chipShotChallenge_Curve = MgDirDot(dx, dz, sindf(angle), cosdf(angle)) * dist * 20.0f;
            work->dir -= chipShotChallenge_Curve;
            work->power -= dist * 0.5f;
            if (work->power < 2.0f) {
                work->dir = atan2df(dx, dz);
                work->power = 5.0f;
                chipShotChallenge_Curve = 0.0f;
            }
        }
    } else {
        chipShotChallenge_Distances[(&chipShotChallenge_TurnOrder)[chipShotChallenge_TurnNo]] = dist;
        chipShotChallenge_Curve = 0.0f;
    }
}

// Keeps the ball on the ground and updates its shadow and slope.
f32 chipShotChallenge_ApplyGround(omObjData *obj, Vec4f *pos) {
    ChipShotBallWork *work = obj->data;
    Vec up = chipShotChallenge_UpVec;
    f32 y = pos->y;
    f32 ground = chipShotChallenge_GetGroundHeight(pos, &up);
    f32 height = ground;

    if (ground < y - work->snapDist || y + work->snapDist <= ground) {
        if (work->fallPhase == 1000.0f) {
            work->fallPhase = 0.0f;
        }
        height = y;
    }
    chipShotChallenge_SetSlope(obj, &up);
    chipShotChallenge_UpdateBallShadow(obj, pos->x, height, pos->z, ground, &up);
    return height;
}

const Vec chipShotChallenge_UpVec = { 0.0f, 1.0f, 0.0f };

// Places the ball's shadow on the ground.
void chipShotChallenge_UpdateBallShadow(omObjData *obj, f32 x, f32 y, f32 z, f32 groundY, Vec *normal) {
    ChipShotBallWork *work = obj->data;
    f32 scale = 0.5f;
    f32 height = y - groundY;

    if (groundY == -65536.0f) {
        Hu3DModelAttrChange(obj->model[1], 4, 4);
    } else {
        if (height != 0.0f) {
            if (height > 400.0f) {
                scale = 0.1f;
            } else {
                scale = 0.5 - fabs(height) / 1000.0;
            }
            work->unused53 = -1;
        }
        Hu3DModelPosSet(obj->model[1], x, groundY + 3.0f, z);
        Hu3DModelScaleSet(obj->model[1], scale, 0.5f, scale);
        MgShadowConform(obj->model[1], normal);
        Hu3DModelAttrChange(obj->model[1], 4, 0);
    }
}

// Height and normal of the course under a position.
f32 chipShotChallenge_GetGroundHeight(Vec4f *pos, Vec *normal) {
    Vec local;
    Vec v;
    Vec dir;
    omObjData *obj;
    s16(*verts)[3];
    s16 *face;
    s16 model;
    f32 x;
    f32 y;
    f32 z;
    f32 top;
    f32 height;
    u8 rotated;

    chipShotChallenge_GroundF = 0;
    obj = D_800EC1C0_minigame[0];
    x = pos->x;
    y = pos->y;
    z = pos->z;
    local.x = x;
    local.y = y;
    local.z = z;
    MgObjMtxInvGet(D_800EC240_minigame, D_800EBE30_minigame, &local, obj);
    top = -65536.0f;
    model = obj->model[0];
    verts = (s16(*)[3])HmfModelData[model].hmf->unk50;
    Hu3DGridHitCheck(model, D_800EBEB0_minigame, MgFaceCallInsideCheck, &local);
    face = Hu3DGridHitListNext(D_800EBEB0_minigame);
    while (face != NULL) {
        rotated = 0;
        if (HmfModelData[model].pos.x != 0.0f || HmfModelData[model].pos.y != 0.0f || HmfModelData[model].pos.z != 0.0f ||
            HmfModelData[model].rot.x != 0.0f || HmfModelData[model].rot.y != 0.0f || HmfModelData[model].rot.z != 0.0f) {
            v.x = x;
            v.y = y + 10.0f;
            v.z = z;
            MgMtxMultVec(D_800EBE30_minigame, &v);
            dir.x = v.x - local.x;
            dir.y = v.y - local.y;
            dir.z = v.z - local.z;
            HuVecNormalizeCheck(&dir);
            MgTriHeightGet(local.x, local.y, local.z, verts, face, &dir, &local);
            MgMtxMultVecY(D_800EC240_minigame, &local);
            height = local.y;
            rotated = 1;
        } else {
            height = HuFaceHeightGet(local.x, local.y, local.z, verts, face);
        }
        if (height >= top && height < y + 150.0f) {
            chipShotChallenge_GroundF = 1;
            top = height;
            if (normal != NULL) {
                HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], normal);
                if (rotated == 1) {
                    v.x = normal->x;
                    v.y = normal->y;
                    v.z = normal->z;
                    MgMtxRotVec(D_800EC240_minigame, &v);
                    normal->x = v.x;
                    normal->y = v.y;
                    normal->z = v.z;
                    HuVecNormalizeCheck(normal);
                }
            }
        }
        face = Hu3DGridHitListNext(D_800EBEB0_minigame);
    }
    return top;
}

// Sets the push from a slope while the ball is on the ground.
void chipShotChallenge_SetSlope(omObjData *obj, Vec *up) {
    ChipShotBallWork *work = obj->data;

    if (chipShotChallenge_GroundF == 1 && work->fallPhase == 1000.0f) {
        work->slide.x = up->x * chipShotChallenge_SlopeFactor;
        work->slide.y = up->y;
        work->slide.z = up->z * chipShotChallenge_SlopeFactor;
    } else {
        work->slide.x = 0.0f;
        work->slide.y = 0.0f;
        work->slide.z = 0.0f;
    }
}

// Makes the stick and button input for a COM golfer.
void chipShotChallenge_ComInput(omObjData *obj, s32 *stickX, s32 *stickY, s32 *button) {
    ChipShotActorWork *work = obj->data;
    f32 x;
    f32 y;
    f32 z;
    f32 power;
    f32 angle;
    s32 player;
    u8 level;

    if (GwPlayer[work->player].stat & 1) {
        *stickX = *stickY = *button = 0;
        x = chipShotChallenge_HolePos.x;
        y = chipShotChallenge_HolePos.y;
        z = chipShotChallenge_HolePos.z;
        player = work->player;
        level = GwPlayer[player].cpu_difficulty;
        if (chipShotChallenge_ComAimError[player] == 1000.0f) {
            angle = (rand8() - 127.0f) / 128.0f * 5.0f * chipShotChallenge_ComErrorScale[level];
            chipShotChallenge_ComAimError[player] = angle;
        }
        if (chipShotChallenge_ComPowerError[player] == 1000.0f) {
            power = (rand8() - 127.0f) / 128.0f * 10.0f * chipShotChallenge_ComErrorScale[level];
            chipShotChallenge_ComPowerError[player] = power;
        }
        power = HuSqrtf(x * x + y * y + z * z);
        angle = atan2df(x, z) + chipShotChallenge_ComAimError[player];
        if (angle < 0.0f) {
            angle += 180.0f;
        } else {
            angle -= 180.0f;
        }
        if (fabs(angle - work->dir) > 1.0) {
            if (work->dir < angle) {
                *stickX = -30;
            }
            if (work->dir > angle) {
                *stickX = 30;
            }
        }
        power = ((power - 150.0f) / 10.0f + chipShotChallenge_ComPowerError[player]) * 1.1f;
        if (power < 65.0f) {
            power = 65.0f;
        }
        if (power > 100.0f) {
            power = 100.0f;
        }
        if (fabs(power - work->power) > 10.0) {
            if (work->power < power) {
                *stickY = -30;
            } else {
                *stickY = 30;
            }
        }
        if (*stickX == 0 && *stickY == 0) {
            *button |= 0x8000;
        }
    }
}
