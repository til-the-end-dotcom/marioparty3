#include "common.h"
#include "mpiq.h"

#define MPIQ_ANSWER(btn, answer, mark)                                                                         \
    if ((pad & 0xE000) == (btn)) {                                                                             \
        mpiq_Answer = (answer);                                                                            \
        MgPlayerMotionSwap(obj, 0x26, 0);                                                                  \
        MgPlayerMotionForce(obj, 0x27);                                                                     \
        while (HmfModelData[obj->model[0]].unk40 < D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02) { \
            HuPrcVSleep();                                                                                     \
        }                                                                                                      \
        MgPlayerMotionForce(obj, 0x28);                                                                     \
        HuPrcSleep(2);                                                                                         \
        work->flags |= (mark) | 1;                                                                             \
        HuPrcSleep(30);                                                                                        \
        work->flags |= 2;                                                                                      \
        mpiq_QuizFlags &= ~0x20;                                                                              \
    }

// Overlay entry. Sets up the scene, objects, processes and questions.
void mpiq_OverlayMain(void) {
    omObjData *obj;

    omInitObjMan(40, 20);
    Hu3DAnimInit(16);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 0x40);
    HmfSprInit(0x40);
    CharVoiceInit();
    omSysObjInit();
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutView);
    omSetStatBit(obj, 0xA0);
    mpiq_InitCamera(2000.0f, 0.0f, 0.0f, 0.0f, 0.0f, 420.0f, 0.0f);
    omOutView(obj);
    Hu3DBGColorSet(0, 0, 0);
    MgFlowInit(mpiq_FlowData);
    WipeCreateIn(0xFF, 16);
    D_800EBE28_minigame = 0;
    D_800EC280_minigame = 0;
    MgPhysicsInit();
    D_800EB774_minigame = 1.0f;
    mpiq_EndlessF = 0;
    mpiq_EndlessNextQuestion = 0x3A;
    MgShadowTypeSet(1);
    HuWinInit();
    mpiq_CreateScreen();
    mpiq_CreatePlatforms();
    mpiq_Window = -1;
    omSetStatBit(omAddObj(0x5000, 0, 0, -1, (void (*)(omObjData *))mpiq_HideWindowOnPause), 0xA0);
    omAddObj(4, 10, 60, -1, (void (*)(omObjData *))mpiq_InitPlayer0);
    omAddObj(4, 10, 60, -1, (void (*)(omObjData *))mpiq_InitPlayer1);
    omAddObj(4, 10, 60, -1, (void (*)(omObjData *))mpiq_InitPlayer2);
    omAddObj(4, 10, 60, -1, (void (*)(omObjData *))mpiq_InitPlayer3);
    mpiq_JumpLockedF = 1;
    mpiq_CreateAnswerMarks();
    mpiq_QuestionNoBase = 0;
    mpiq_PrepareQuestions();
    omAddPrcObj(mpiq_QuizProcess, 0x5000, 0x1000, 0);
    mpiq_CreateHost();
    mpiq_CreatePillars();
    omAddPrcObj(mpiq_DropTitleProcess, 0x4700, 0x1000, 0);
    omAddObj(0x5000, 0, 0, -1, mpiq_UpdateFlow);
    mpiq_CreateBlocks();
    mpiq_CreateImpact();
    mpiq_CreateDizzy();
    mpiq_Unused9B8 = 0;
    mpiq_Unused9BA = 0;
    D_800EBE24_minigame = 0;
    D_800EB930_minigame = 49;
    D_800EB932_minigame = 60;
}

// Gives the winner to the game flow, pays 10 coins and leaves.
void mpiq_UpdateFlow(omObjData *obj) {
    if (D_800D530C_main != 0) {
        HuAudFXStopAll();
        HuAudSeqFadeOut(30);
        WipeCreateOut(0, 20);
    }
    switch ((u8)MgFlowUpdate(obj)) {
        case 3:
            if (mpiq_Winner != -1) {
                mpiq_FlowResult[0] = 0;
                mpiq_FlowResult[0x12] = mpiq_Winner;
            } else {
                mpiq_FlowResult[0] = 4;
            }
            break;
        case 5:
            if (mpiq_Winner != -1) {
                GwPlayer[mpiq_Winner].bonusCoin += 10;
            }
            WipeCreateOut(0, 20);
            obj->func = (void (*)(omObjData *))mpiq_Exit;
            break;
        case 0:
        case 1:
        case 2:
        case 4:
            break;
    }
}

// Leaves the overlay once the fade has finished.
void mpiq_Exit(void) {
    if (WipeStatGet() == 0) {
        HuWinAllKill();
        GMesClose();
        HuSprResKillAll();
        omOvlReturnEx(1);
    }
}

// Creates player 1.
void mpiq_InitPlayer0(s32 objAddr) {
    mpiq_InitPlayer(objAddr, 0);
}

// Creates player 2.
void mpiq_InitPlayer1(s32 objAddr) {
    mpiq_InitPlayer(objAddr, 1);
}

// Creates player 3.
void mpiq_InitPlayer2(s32 objAddr) {
    mpiq_InitPlayer(objAddr, 2);
}

// Creates player 4.
void mpiq_InitPlayer3(s32 objAddr) {
    mpiq_InitPlayer(objAddr, 3);
}

const MpiqMotionNos mpiq_IdleMotionNos = { { 155, 155, 155, 155, 155, 155, 155, 155 } };
const MpiqMotionNos mpiq_Slot06MotionNos = { { 43, 43, 43, 43, 43, 43, 43, 43 } };
const MpiqMotionNos mpiq_Slot15MotionNos = { { 31, 31, 31, 31, 31, 31, 31, 31 } };
const MpiqMotionNos mpiq_LoseMotionNos = { { 55, 55, 55, 55, 55, 55, 55, 55 } };
const MpiqMotionNos mpiq_WinMotionNos = { { 47, 47, 47, 47, 47, 47, 47, 47 } };
const MpiqMotionNos mpiq_AnswerStartMotionNos = { { 44, 44, 44, 44, 44, 44, 44, 44 } };
const MpiqMotionNos mpiq_AnswerMotionNos = { { 45, 45, 45, 45, 45, 45, 45, 45 } };
const MpiqMotionNos mpiq_AnswerEndMotionNos = { { 46, 46, 46, 46, 46, 46, 46, 46 } };
const MpiqMotionNos mpiq_RightMotionNos = { { 51, 51, 51, 51, 51, 51, 51, 51 } };
const MpiqMotionNos mpiq_WrongMotionNos = { { 58, 58, 58, 58, 58, 58, 58, 58 } };
const MpiqMotionNos mpiq_DazedMotionNos = { { 21, 21, 21, 21, 21, 21, 21, 21 } };

// Loads a player's character and motions and places them.
void mpiq_InitPlayer(s32 objAddr, s32 player) {
    f32 in[2];
    f32 out[3];
    MpiqMotionNos t0 = mpiq_IdleMotionNos;
    MpiqMotionNos t1 = mpiq_Slot06MotionNos;
    MpiqMotionNos t2 = mpiq_Slot15MotionNos;
    MpiqMotionNos t3 = mpiq_LoseMotionNos;
    MpiqMotionNos t4 = mpiq_WinMotionNos;
    MpiqMotionNos t5 = mpiq_AnswerStartMotionNos;
    MpiqMotionNos t6 = mpiq_AnswerMotionNos;
    MpiqMotionNos t7 = mpiq_AnswerEndMotionNos;
    MpiqMotionNos t8 = mpiq_RightMotionNos;
    MpiqMotionNos t9 = mpiq_WrongMotionNos;
    MpiqMotionNos t10 = mpiq_DazedMotionNos;
    MpiqMotionNos t11 = mpiq_RecoverMotionNos;
    omObjData *obj = (omObjData *)objAddr;
    MpiqPlayerSetup *data;
    s32 chr;
    s32 m0;
    s32 m1;
    s32 k1;
    s32 k2;

    D_800EC598_minigame[(u16)D_800EC280_minigame++] = obj;
    m0 = D_800A178C_main[GwPlayer[player].chr][0];
    m1 = D_800A178C_main[GwPlayer[player].chr][1];
    k1 = 0x20AB9;
    k2 = 0x20A99;
    MgPlayerCreate(obj, m0, m1, (u16)player, k1, k2);
    data = obj->data;
    chr = GwPlayer[player].chr;
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, t0.v[chr]), 1, 0);
    MgPlayerMotionRegisterData(obj, 6, HuCharDataIdGet(chr, t1.v[chr]), 1, 0x13);
    MgPlayerMotionRegisterData(obj, 0x15, HuCharDataIdGet(chr, t2.v[chr]), 0, 0);
    MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, t3.v[chr]), 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, t4.v[chr]), 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0x26, HuCharDataIdGet(chr, t5.v[chr]), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x27, HuCharDataIdGet(chr, t6.v[chr]), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x28, HuCharDataIdGet(chr, t7.v[chr]), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x29, HuCharDataIdGet(chr, t8.v[chr]), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x2A, HuCharDataIdGet(chr, t9.v[chr]), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x2B, HuCharDataIdGet(chr, t10.v[chr]), 1, 0);
    MgPlayerMotionRegisterData(obj, 0x21, HuCharDataIdGet(chr, t11.v[chr]), 1, 0);
    in[0] = mpiq_ColumnX[player];
    in[1] = 180.0f;
    Hu3DCamScreenTo3D(0, CZoom, in, out);
    omSetTra(obj, out[0], 0.0f, 0.0f);
    obj->trans.x = out[0];
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    obj->rot.y = 180.0f;
    MgPlayerHitFlagSet(obj, 0, 1);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerHitFlagSet(obj, 2, 2);
    MgPlayerHitFlagSet(obj, 3, 2);
    MgPlayerHitFlagSet(obj, 4, 2);
    MgPlayerMotionSet(obj, 0);
    mpiq_RightCounts[player] = 0;
    mpiq_OutFlags[player] = 0;
    data->isJumpLocked = mpiq_IsJumpLocked;
    obj->func = mpiq_UpdatePlayer;
}

// Runs a player without moving sideways, with input limited.
void mpiq_UpdatePlayer(omObjData *obj) {
    MpiqPlayerData *work = obj->data;
    f32 x = obj->trans.x;
    f32 z = obj->trans.z;

    D_800CBB6E_main[work->pad] = 0;
    D_800D20A1_main[work->pad] = 0;
    if (mpiq_OutFlags[work->player] & 1) {
        D_800CDA7C_main[work->pad] = 0;
        D_800D5558_main[work->pad] = 0;
    }
    if (mpiq_JumpLockedF == 1 && !(GwPlayer[work->player].stat & 1)) {
        D_800CDA7C_main[work->pad] &= 0x7FFF;
        D_800D5558_main[work->pad] &= 0x7FFF;
    }
    MgPlayerMain(obj);
    work->unused60 = 0;
    obj->trans.x = x;
    obj->trans.z = z;
}

// Returns whether players may not jump now.
s16 mpiq_IsJumpLocked(void) {
    return mpiq_JumpLockedF;
}

const MpiqMotionNos mpiq_RecoverMotionNos = { { 35, 35, 35, 35, 35, 35, 35, 35 } };

// Decides when a COM buzzes and what it answers.
void mpiq_PlanCom(s32 player) {
    s16 buttons[3] = { 0x8000, 0x4000, 0x2000 };
    s32 skill = 0;
    void *data = HuStrRead(mpiq_QuestionMessages[mpiq_Question]);
    s32 length = HuWinStrLen(data) * 5 - 40;
    s32 base = 0;
    s32 spread = 0;
    s32 delay = 0;
    s32 range = 0;
    s32 pick;

    mpiq_ComPlans[player].button = 0;
    switch (GwPlayer[player].cpu_difficulty) {
        case 0:
            range = 60;
            delay = 90;
            spread = 2;
            base = 8;
            skill = 1;
            break;
        case 1:
            range = 75;
            delay = 60;
            spread = 6;
            base = 4;
            skill = 3;
            break;
        case 2:
            range = 90;
            delay = 30;
            spread = 8;
            base = 2;
            skill = 5;
            break;
        case 3:
            range = 105;
            delay = 0;
            spread = 9;
            base = 1;
            skill = 8;
            break;
    }
    mpiq_ComPlans[player].jumpDelay = length + delay + (rand8() % (range + 1) - (range >> 1));
    if (mpiq_ComPlans[player].jumpDelay <= 30) {
        mpiq_ComPlans[player].jumpDelay = 30;
    }
    mpiq_ComPlans[player].pressDelay = (rand8() % spread + base) * 10;
    if ((u8)(rand8() % 10) == 0 ? skill > 1 : skill > 0) {
        mpiq_ComPlans[player].button = buttons[mpiq_RightChoices[mpiq_Question]];
    } else {
        pick = (u8)(rand8() % 3);
        if (pick == mpiq_RightChoices[mpiq_Question]) {
            pick = (pick + 1) % 3;
        }
        mpiq_ComPlans[player].button = buttons[pick];
    }
    HuStrFree(data);
}

// Presses the COM's buttons when its delays run out.
void mpiq_PressCom(s32 player) {
    MpiqPlayerData *work = D_800EC598_minigame[player]->data;

    if (mpiq_OutFlags[player] & 1) {
        return;
    }
    if (mpiq_JumpLockedF == 0 && mpiq_ComPlans[player].jumpDelay != 0) {
        mpiq_ComPlans[player].jumpDelay--;
        if (mpiq_ComPlans[player].jumpDelay == 0) {
            D_800CDA7C_main[work->pad] |= 0x8000;
            D_800D5558_main[work->pad] |= 0x8000;
        }
    } else if (player == mpiq_Answerer && mpiq_ComPlans[player].pressDelay != 0) {
        mpiq_ComPlans[player].pressDelay--;
        if (mpiq_ComPlans[player].pressDelay == 0) {
            D_800CDA7C_main[work->pad] |= mpiq_ComPlans[player].button;
            D_800D5558_main[work->pad] |= mpiq_ComPlans[player].button;
        }
    }
}

// Creates the backdrop, result marks and title board.
void mpiq_CreateScreen(void) {
    omObjData *obj;
    MpiqActorWork *work;
    u16 sprite;

    obj = omAddObj(5, 2, 0, -1, NULL);
    work = HuMemAllocTag(sizeof(MpiqActorWork), 31000);
    obj->data = work;
    obj->model[0] = 0;
    mpiq_ActorScale = 1.0f;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    MgStageObjSet(D_800EBE28_minigame);
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = obj;
    memset(obj->data, 0, sizeof(MpiqActorWork));
    work->unk03 = 1;
    work->unk08 = 0.5f;
    work->unk04 = 0;
    sprite = InitEspriteSlot(espFileLoad(0x420000), 0, 1);
    espAttrSet(sprite, 0x4008);
    espPosSet(sprite, 160, 120);
    espDispOn(sprite);
    espScaleSet(sprite, 1.0f, 1.0f);
    espPriSet(sprite, 0xFF);
    mpiq_ResultSprites[0] = InitEspriteSlot(espFileLoad(0x42000C), 0, 1);
    espAttrSet(mpiq_ResultSprites[0], 0x4008);
    espPosSet(mpiq_ResultSprites[0], 158, 86);
    espDispOff(mpiq_ResultSprites[0]);
    espScaleSet(mpiq_ResultSprites[0], 1.0f, 1.0f);
    espPriSet(mpiq_ResultSprites[0], 3);
    mpiq_ResultSprites[1] = InitEspriteSlot(espFileLoad(0x42000D), 0, 1);
    espAttrSet(mpiq_ResultSprites[1], 0x4008);
    espPosSet(mpiq_ResultSprites[1], 158, 86);
    espDispOff(mpiq_ResultSprites[1]);
    espScaleSet(mpiq_ResultSprites[1], 1.0f, 1.0f);
    espPriSet(mpiq_ResultSprites[1], 3);
    mpiq_TitleSprite = InitEspriteSlot(espFileLoad(0x420001), 0, 1);
    espAttrSet(mpiq_TitleSprite, 0x4008);
    espPosSet(mpiq_TitleSprite, 160, -90);
    espDispOn(mpiq_TitleSprite);
    espScaleSet(mpiq_TitleSprite, 1.0f, 1.0f);
    espPriSet(mpiq_TitleSprite, 0xFE);
    mpiq_TitleBackSprite = InitEspriteSlot(espFileLoad(0x420002), 0, 1);
    espAttrSet(mpiq_TitleBackSprite, 0x4008);
    espPosSet(mpiq_TitleBackSprite, 160, -90);
    espDispOn(mpiq_TitleBackSprite);
    espScaleSet(mpiq_TitleBackSprite, 1.0f, 1.0f);
    espTPLvlSet(mpiq_TitleBackSprite, 0xE6);
    espPriSet(mpiq_TitleBackSprite, 0xFF);
    mpiq_CreateTitlePulse();
    obj->func = NULL;
}

// Process: brings in the title board and lets it bounce.
void mpiq_DropTitleProcess(void) {
    f32 in[2];
    f32 out[3];
    s32 i;
    s32 ofs;

    HuPrcSleep(15);
    HuAudFXPlay(0x413);
    for (i = 0; i < 30; i++) {
        in[0] = 260.0f;
        in[1] = (i - 30.0f) * 4.0f;
        Hu3DCamScreenTo3D(0, CZoom, in, out);
        mpiq_Host->trans.y = out[1];
        ofs = (30 - i) * 6;
        espPosSet(mpiq_TitleSprite, 160, 90 - ofs);
        espPosSet(mpiq_TitleBackSprite, 158, 82 - ofs);
        HuPrcVSleep();
    }
    espPosSet(mpiq_TitleSprite, 160, 84);
    espPosSet(mpiq_TitleBackSprite, 158, 78);
    HuPrcVSleep();
    espPosSet(mpiq_TitleSprite, 160, 94);
    espPosSet(mpiq_TitleBackSprite, 158, 88);
    HuPrcVSleep();
    espPosSet(mpiq_TitleSprite, 160, 88);
    espPosSet(mpiq_TitleBackSprite, 158, 82);
    HuPrcVSleep();
    espPosSet(mpiq_TitleSprite, 160, 92);
    espPosSet(mpiq_TitleBackSprite, 158, 86);
    HuPrcVSleep();
    espPosSet(mpiq_TitleSprite, 160, 89);
    espPosSet(mpiq_TitleBackSprite, 158, 83);
    HuPrcVSleep();
    espPosSet(mpiq_TitleSprite, 160, 91);
    espPosSet(mpiq_TitleBackSprite, 158, 85);
    HuPrcVSleep();
    espPosSet(mpiq_TitleSprite, 160, 90);
    espPosSet(mpiq_TitleBackSprite, 158, 84);
    omDelPrcObj(NULL);
}

// Creates the object that makes the title pulse.
void mpiq_CreateTitlePulse(void) {
    omObjData *obj;
    s32 *work;

    obj = omAddObj(5, 0, 0, -1, mpiq_UpdateTitlePulse);
    work = HuMemAllocTag(4, 0x7918);
    obj->data = work;
    *work = 0;
}

// Pulses the title.
void mpiq_UpdateTitlePulse(omObjData *obj) {
    f32 *angle = obj->data;
    f32 scale = sindf(*angle) * 0.02f + 1.02;

    espScaleSet(mpiq_TitleSprite, scale, scale);
    *angle += 5.0f;
    if (*angle >= 360.0f) {
        *angle -= 360.0f;
    }
}

// Creates the four platforms.
void mpiq_CreatePlatforms(void) {
    f32 in[2];
    f32 out[3];
    MpiqHeights heights = mpiq_StepHeightValues;
    omObjData *obj;
    MpiqActorWork *work;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        obj = omAddObj(2, 2, 0, -1, mpiq_UpdatePlatform);
        obj->data = HuMemAllocTag(sizeof(MpiqActorWork), 31000);
        mpiq_Platforms[i] = obj;
        work = obj->data;
        work->unkB0 = HuMemAllocTag(0x14, 31000);
        if (i == 0) {
            obj->model[0] = ModelRead(0x42000E, 0x29D);
        } else {
            obj->model[0] = Hu3DModelLink(mpiq_Platforms[0]->model[0]);
        }
        mpiq_ActorScale = 1.0f;
        in[0] = mpiq_ColumnX[i];
        in[1] = 180.0f;
        Hu3DCamScreenTo3D(0, CZoom, in, out);
        omSetTra(obj, out[0], 0.0f, 0.0f);
        D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = obj;
        memset(obj->data, 0, sizeof(MpiqActorWork));
        work->unk03 = 1;
        work->unk08 = 0.5f;
        work->unk04 = i + 1;
        MgObjBoxWallSet(obj, 0.0f, 100.0f, -100.0f, -100.0f, 100.0f, 100.0f);
        mpiq_PlatformFlags[i] = 0;
        mpiq_PlatformSteps[i] = 0;
    }
    for (j = 0; j < 3; j++) {
        mpiq_StepHeights[j] = heights.y[j];
    }
    obj->func = mpiq_UpdatePlatform;
}

// Raises a platform and its block to the next step.
void mpiq_UpdatePlatform(omObjData *obj) {
    s32 i;
    s32 *flags;
    MpiqBlockWork *data;
    for (i = 0; i < 4; i++) {
        if (obj == mpiq_Platforms[i]) {
            break;
        }
    }

    ;
    if ((*(&mpiq_PlatformFlags[i])) & 1) {
        obj->trans.y += 4.7f;
        data = mpiq_Blocks[i]->data;
        data->y += 4.7f;
        if (obj->trans.y >= mpiq_Heights[mpiq_PlatformSteps[i]]) {
            obj->trans.y = mpiq_Heights[mpiq_PlatformSteps[i]];
            data->baseY = data->y;
            *(&mpiq_PlatformFlags[i]) &= ~1;
        }
    }
}

// Starts raising a platform to a step.
void mpiq_RaisePlatform(s32 index, s32 value) {
    mpiq_PlatformSteps[index] = value;
    mpiq_PlatformFlags[index] |= 1;
}

// Creates the block above each player.
void mpiq_CreateBlocks(void) {
    f32 in[2];
    f32 out[3];
    omObjData *obj;
    MpiqBlockWork *work;
    s32 attr = 0x699;
    s32 attr2 = 0xA89;
    s32 i;

    for (i = 0; i < 4; i++) {
        obj = omAddObj(10, 3, 0, -1, mpiq_UpdateBlock);
        mpiq_Blocks[i] = obj;
        obj->data = HuMemAllocTag(sizeof(MpiqBlockWork), 31000);
        work = obj->data;
        if (i == 0) {
            obj->model[0] = ModelRead(0x42000B, attr);
            obj->model[1] = ModelRead(0x42000F, attr2 | 4);
            Hu3DModelColorChangeInit(obj->model[1]);
            obj->model[2] = ModelRead3(0x5D0008, attr | 4);
        } else {
            obj->model[0] = Hu3DModelLink(mpiq_Blocks[0]->model[0]);
            obj->model[1] = Hu3DModelLink(mpiq_Blocks[0]->model[1]);
            obj->model[2] = Hu3DModelLink(mpiq_Blocks[0]->model[2]);
        }
        Hu3DMotionAttrChange(obj->model[0], 1, 1);
        in[0] = mpiq_ColumnX[i];
        in[1] = 52.0f;
        Hu3DCamScreenTo3D(0, CZoom, in, out);
        omSetTra(obj, out[0], out[1], 0.0f);
        work->x = out[0];
        work->y = out[1];
        work->baseY = out[1];
        work->flags = 0;
        work->speed = 0.0f;
        work->player = i;
        work->hitF = 0;
        Hu3DModelPosSet(obj->model[1], work->x, work->y, 0.0f);
    }
}

// Falls, rises, bursts and reacts when its player hits it.
void mpiq_UpdateBlock(omObjData *obj) {
    MpiqBounceTable bounce = mpiq_RingOffsets;
    MpiqBlockWork *work = obj->data;
    s32 i;

    obj->trans.y = work->y;
    if (work->flags & 1) {
        work->y -= work->speed;
        work->speed += 8.0f;
        if (work->y <= mpiq_Platforms[work->player]->trans.y + 30.0f) {
            work->y = mpiq_Platforms[work->player]->trans.y + 30.0f;
            work->flags &= ~1;
            work->flags |= 2;
            mpiq_PlayImpact(obj->trans.x, obj->trans.y - 50.0f, obj->trans.z);
        }
    }
    if (work->flags & 2) {
        work->y += 16.0f;
        if (work->y >= work->baseY) {
            work->y = work->baseY;
            work->flags &= ~2;
        }
    }
    if (work->flags & 8) {
        Hu3DMotionAttrChange(obj->model[0], 4, 4);
        work->flags &= ~8;
    }
    if (work->flags & 0x10) {
        if (--work->timer == 12) {
            Hu3DModelAttrChange(obj->model[0], 4, 4);
        }
        if (HmfModelData[obj->model[2]].unk40 >= D_800CCF58_main[HmfModelData[obj->model[2]].unk02].unk02) {
            Hu3DModelAttrChange(obj->model[2], 4, 4);
            work->flags &= ~0x10;
        }
    }
    if (work->flags & 0x20) {
        work->timer--;
        Hu3DModelScaleSet(obj->model[1], work->scale, work->scale, work->scale);
        Hu3DModelPosSet(obj->model[1], work->x, work->y + bounce.y[7 - work->timer], 0.0f);
        Hu3DModelTPLvlSet(obj->model[1], work->alpha);
        work->scale += 0.2f;
        work->alpha -= 35;
        if (work->timer == 0) {
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            work->flags &= ~0x20;
        }
    }
    if (mpiq_IsTouching(obj, D_800EC598_minigame[mpiq_Answerer]) != 0) {
        if (work->flags & 3) {
            if (work->hitF == 0) {
                HuAudFXPlayPlayer(0x411, mpiq_AnswererLow);
                work->hitF = 1;
            }
            MgPlayerSquashStart(D_800EC598_minigame[mpiq_Answerer], 1);
            omVibrate(mpiq_AnswererLow, 20, 0, 20);
        } else if (mpiq_JumpLockedF == 0) {
            Hu3DMotionAttrChange(obj->model[0], 4, 0);
            Hu3DMotionAttrChange(obj->model[0], 1, 0);
            MgPlayerMotionSwap(D_800EC598_minigame[mpiq_Answerer], 0x26, 0);
            mpiq_JumpLockedF = 1;
            for (i = 0; i < 4; i++) {
                MgPlayerFallSpeedSet(D_800EC598_minigame[i], 1000.0f);
            }
            work->flags |= 0x20;
            work->timer = 7;
            Hu3DModelAttrChange(obj->model[1], 4, 0);
            work->scale = 1.0f;
            work->alpha = 0xFF;
        }
    } else {
        work->hitF = 0;
    }
}

// Drops a block on its player.
void mpiq_DropBlock(s32 index) {
    MpiqBlockWork *data = mpiq_Blocks[index]->data;

    data->flags |= 1;
    data->speed = 4.0f;
    data->player = index;
}

// Stops a block's motion.
void mpiq_StopBlockMotion(s32 index) {
    MpiqBlockWork *work = mpiq_Blocks[index]->data;

    work->flags |= 8;
}

// Bursts all four blocks.
void mpiq_BurstBlocks(void) {
    MpiqBlockWork *work;
    f32 x;
    f32 y;
    f32 z;
    s32 i;

    for (i = 0; i < 4; i++) {
        x = mpiq_Blocks[i]->trans.x;
        y = mpiq_Blocks[i]->trans.y;
        z = mpiq_Blocks[i]->trans.z + 200.0f;
        work = mpiq_Blocks[i]->data;
        work->flags |= 0x10;
        work->timer = 15;
        Hu3DModelPosSet(mpiq_Blocks[i]->model[2], x, y, z);
        Hu3DModelScaleSet(mpiq_Blocks[i]->model[2], 1.0f, 1.0f, 1.0f);
        Hu3DModelAttrChange(mpiq_Blocks[i]->model[2], 4, 0);
    }
}

// Creates the impact effect.
void mpiq_CreateImpact(void) {
    omObjData *obj = omAddObj(0xFF, 1, 0, -1, mpiq_UpdateImpact);
    s32 *work;

    mpiq_Impact = obj;
    work = HuMemAllocTag(4, 0x7918);
    obj->data = work;
    *work = 0;
    obj->model[0] = ModelRead3(8, 0x69D);
}

// Hides the impact effect when it ends.
void mpiq_UpdateImpact(omObjData *obj) {
    s32 *flags = obj->data;
    s16 model;

    if (*flags & 1) {
        model = obj->model[0];
        if (D_800CCF58_main[HmfModelData[model].unk02].unk02 <= HmfModelData[model].unk40) {
            Hu3DModelAttrChange(model, 4, 4);
            *flags &= ~1;
        }
    }
}

// Plays the impact effect at a position.
void mpiq_PlayImpact(f32 x, f32 y, f32 z) {
    ((MpiqImpactWork *)mpiq_Impact->data)->flags |= 1;
    Hu3DModelAttrChange(mpiq_Impact->model[0], 4, 0);
    Hu3DMotionTimeSet(mpiq_Impact->model[0], 0.0f);
    omSetTra(mpiq_Impact, x, y, z);
}

// Creates the effect shown over a player who is out.
void mpiq_CreateDizzy(void) {
    omObjData *obj = omAddObj(0xFF, 1, 0, -1, (omObjFunc)mpiq_UpdateDizzy);
    MpiqDizzyData *data;

    mpiq_Dizzy = obj;
    data = HuMemAllocTag(sizeof(MpiqDizzyData), 0x7918);
    obj->data = data;
    data->flags = 0;
    obj->model[0] = ModelRead3(0x230009, 0x69D);
    Hu3DModelScaleSet(obj->model[0], 1.5f, 1.5f, 1.5f);
    data->count = 0;
}

// Does nothing.
void mpiq_UpdateDizzy(void) {
}

// Shows the effect over a player's head.
void mpiq_ShowDizzy(s32 player) {
    MpiqHeightTable heights = mpiq_HeadHeights;
    omObjData *playerObj = D_800EC598_minigame[player];
    s32 chr = GwPlayer[player].chr;
    f32 x = playerObj->trans.x;
    f32 y = playerObj->trans.y + heights.height[chr];
    f32 z = playerObj->trans.z;
    MpiqDizzyWork *work = mpiq_Dizzy->data;

    work->flags |= 1;
    if (work->timer == 0) {
        Hu3DModelAttrChange(mpiq_Dizzy->model[0], 4, 0);
        Hu3DMotionTimeSet(mpiq_Dizzy->model[0], 0.0f);
        Hu3DMotionAttrChange(mpiq_Dizzy->model[0], 2, 2);
    }
    omSetTra(mpiq_Dizzy, x, y, z);
    work->timer++;
}

// Removes one use of the effect and hides it after the last.
void mpiq_HideDizzy(void) {
    omObjData *obj = mpiq_Dizzy;
    MpiqDizzyWork *work = obj->data;

    if (--work->timer == 0) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        work->flags &= ~1;
    }
}

// Creates the pillar under each platform.
void mpiq_CreatePillars(void) {
    f32 in[2];
    f32 out[3];
    omObjData *obj;
    MpiqPillarWork *work;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        obj = omAddObj(2, 5, 0, -1, mpiq_UpdatePillar);
        mpiq_Pillars[i] = obj;
        obj->data = HuMemAllocTag(sizeof(MpiqPillarWork), 31000);
        work = obj->data;
        omSetSca(obj, 2.0f, 3.0f, 2.0f);
        if (i == 0) {
            obj->model[0] = ModelRead3(0x42000A, 0x6B9);
            obj->model[1] = ModelRead3(0x420007, 0x6BD);
            obj->model[2] = ModelRead3(0x420008, 0x6BD);
            obj->model[3] = ModelRead3(0x420009, 0x6BD);
            obj->model[4] = ModelRead3(0x420006, 0x6B9);
        } else {
            obj->model[0] = Hu3DModelLink(mpiq_Pillars[0]->model[0]);
            obj->model[1] = Hu3DModelLink(mpiq_Pillars[0]->model[1]);
            obj->model[2] = Hu3DModelLink(mpiq_Pillars[0]->model[2]);
            obj->model[3] = Hu3DModelLink(mpiq_Pillars[0]->model[3]);
            obj->model[4] = Hu3DModelLink(mpiq_Pillars[0]->model[4]);
        }
        work->segment = 0;
        work->flags = 0;
        in[0] = mpiq_ColumnX[i];
        in[1] = 180.0f;
        Hu3DCamScreenTo3D(0, CZoom, in, out);
        omSetTra(obj, out[0], -144.0f, 0.0f);
        omSetSca(obj, 2.0f, 4.0f, 2.0f);
        work->x = out[0];
        work->y[0] = 0.0f;
        Hu3DModelPosSet(obj->model[4], out[0], work->y[0], 0.0f);
        Hu3DModelScaleSet(obj->model[4], 2.0f, 1.0f, 2.0f);
        for (j = 0; j < 3; j++) {
            Hu3DModelScaleSet(obj->model[j + 1], 2.0f, 2.0f, 2.0f);
            work->y[j + 1] = j * 50.0f - 44.0f;
            Hu3DModelPosSet(obj->model[j + 1], out[0], work->y[j + 1], 0.0f);
            work->scale[j] = 0.0f;
        }
    }
}

// Grows the next pillar segment while the platform rises.
void mpiq_UpdatePillar(omObjData *obj) {
    MpiqPillarWork *work;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (obj == mpiq_Pillars[i]) {
            break;
        }
    }
    work = obj->data;
    for (i = 0; i < 3; i++) {
        HmfModelData[obj->model[i + 1]].scale.y = work->scale[i];
    }
    if (work->flags & 1) {
        work->scale[work->segment] += 0.2f;
        HmfModelData[obj->model[4]].pos.y = mpiq_Platforms[mpiq_Answerer]->trans.y;
        if (work->scale[work->segment] >= 2.0f) {
            work->scale[work->segment] = 2.0f;
        }
        if (!(mpiq_PlatformFlags[work->player] & 1)) {
            work->segment++;
            work->flags &= ~1;
        }
    }
}

// Starts a new pillar segment for a player.
void mpiq_GrowPillar(s32 player) {
    MpiqPillarWork *work = mpiq_Pillars[player]->data;

    work->flags |= 1;
    work->player = player;
    Hu3DModelAttrChange(mpiq_Pillars[player]->model[work->segment + 1], 4, 0);
    HuAudFXPlayPlayer(0x410, player);
    omVibrate(player, 10, 0, 10);
}

// Creates the quiz host.
void mpiq_CreateHost(void) {
    omObjData *obj;
    MpiqHostActor *work;
    f32 out[3];
    f32 in[2];

    obj = omAddObj(10, 1, 1, -1, mpiq_UpdateHost);
    obj->data = HuMemAllocTag(sizeof(MpiqHostActor), 31000);
    mpiq_Host = obj;
    work = obj->data;
    obj->model[0] = ModelRead3(0xA005D, 0x6D9);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    in[0] = 260.0f;
    in[1] = -120.0f;
    Hu3DCamScreenTo3D(0, CZoom, in, out);
    omSetTra(obj, out[0], out[1], 200.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.1f, 1.1f, 1.1f);
    MotionRead(obj, 0, 0xA005F);
    MotionRead(obj, 1, 0xA0060);
    MotionRead(obj, 2, 0xA0061);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    work->angle = 0;
}

// Turns the host and returns it to its idle motion.
void mpiq_UpdateHost(omObjData *obj) {
    MpiqHostActor *work = obj->data;

    omSetRot(obj, 0.0f, work->angle, 0.0f);
    if (work->flags & 1) {
        if (HmfModelData[obj->model[0]].unk40 >= D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02) {
            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].unk02, 0, 10, 0);
            Hu3DMotionAttrChange(obj->model[0], 2, 2);
            work->flags &= ~1;
        }
    }
    if (work->flags & 4) {
        work->angle -= 12.0f;
        if (work->angle <= -120.0f) {
            work->angle = -120.0f;
            work->flags &= ~4;
        }
    }
    if (work->flags & 2) {
        work->angle += 12.0f;
        if (work->angle >= 0.0f) {
            work->angle = 0.0f;
            work->flags &= ~2;
        }
    }
}

// Starts the host turning (2 back to front, 4 to the side).
void mpiq_TurnHost(s32 flag) {
    MpiqHostActor *work = mpiq_Host->data;

    s32 flags = work->flags;

    flags &= ~2;
    flags &= ~4;
    work->flags = flag | flags;
}

// Returns whether two objects are within 150 of each other.
s16 mpiq_IsTouching(omObjData *a, omObjData *b) {
    s32 close = 0;
    f32 ax = a->trans.x;
    f32 ay = a->trans.y;
    f32 bx = b->trans.x;
    f32 by = b->trans.y;

    if (HuSqrtf((bx - ax) * (bx - ax) + (by - ay) * (by - ay)) < 150.0f) {
        close = 1;
    }
    return close;
}

// Sets up the camera and view.
void mpiq_InitCamera(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    omCameraInit(1);
    mpiq_CameraNo = omCameraViewAdd();
    ScissorSet((u8)mpiq_CameraNo, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet((u8)mpiq_CameraNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    Hu3DCamSetPerspective((s16)mpiq_CameraNo, 30.0f, 80.0f, 8000.0f);
}

const MpiqHeights mpiq_StepHeightValues = { { 47.0f, 94.0f, 141.0f } };

const MpiqBounceTable mpiq_RingOffsets = { { 0.0f, 10.0f, 25.0f, 40.0f, 52.0f, 50.0f, 50.0f, 48.0f, 38.0f, 29.0f, 25.0f, 160.0f } };

const MpiqHeightTable mpiq_HeadHeights = { { 100.0f, 110.0f, 100.0f, 110.0f, 100.0f, 120.0f, 110.0f, 100.0f } };

// Creates the A, B and Z marks and the input processes.
void mpiq_CreateAnswerMarks(void) {
    s32 files[3] = { 3, 4, 5 };
    omObjData *obj;
    MpiqMarkWork *work;
    s32 i;

    obj = omAddObj(10, 0, 0, -1, mpiq_UpdateAnswerMark);
    obj->data = work = HuMemAllocTag(sizeof(MpiqMarkWork), 0x7918);
    mpiq_AnswerMark = obj;
    work->flags = 0;
    work->scale = 0.0f;
    work->x = 0.0f;
    work->y = 0.0f;
    for (i = 0; i < 3; i++) {
        mpiq_MarkFiles[i] = espFileLoad(files[i] | 0x420000);
        mpiq_MarkSprites[i] = InitEspriteSlot(mpiq_MarkFiles[i], 0, 1);
        espAttrSet(mpiq_MarkSprites[i], 8);
        espPosSet(mpiq_MarkSprites[i], 160, 120);
        espDispOn(mpiq_MarkSprites[i]);
        espScaleSet(mpiq_MarkSprites[i], 1.0f, 1.0f);
        espPriSet(mpiq_MarkSprites[i], 0xFF);
    }
    omAddPrcObj(mpiq_ReadAnswerProcess, 0x4800, 0, 0);
    omAddPrcObj(mpiq_ComInputProcess, 0x5100, 0, 0);
}

// Process: limits COM buttons and presses them.
void mpiq_ComInputProcess(void) {
    s32 i;

    while (TRUE) {
        for (i = 0; i < 4; i++) {
            if (GwPlayer[i].stat & 1) {
                D_800CDA7C_main[GwPlayer[i].pad] &= 0x1FFF;
                D_800D5558_main[GwPlayer[i].pad] &= 0x1FFF;
            }
            if ((MgFlowStateGet() & 0xFF) == 2 && (GwPlayer[i].stat & 1)) {
                mpiq_PressCom(i);
            }
        }
        HuPrcVSleep();
    }
}

// Shows and scales the chosen answer mark.
void mpiq_UpdateAnswerMark(omObjData *obj) {
    MpiqMarkWork *work = obj->data;
    s32 i;

    if (work->flags & 4) {
        espDispOn(mpiq_MarkSprites[0]);
    } else {
        espDispOff(mpiq_MarkSprites[0]);
    }
    if (work->flags & 8) {
        espDispOn(mpiq_MarkSprites[1]);
    } else {
        espDispOff(mpiq_MarkSprites[1]);
    }
    if (work->flags & 0x10) {
        espDispOn(mpiq_MarkSprites[2]);
    } else {
        espDispOff(mpiq_MarkSprites[2]);
    }
    for (i = 0; i < 3; i++) {
        espPosSet(mpiq_MarkSprites[i], work->x, work->y);
        espScaleSet(mpiq_MarkSprites[i], work->scale, work->scale);
    }
    if (work->flags & 1) {
        work->scale += 0.2f;
        if (work->scale >= 1.0f) {
            work->scale = 1.0f;
            work->flags &= ~1;
        }
    }
    if (work->flags & 2) {
        work->scale -= 0.2f;
        if (work->scale <= 0.2f) {
            work->scale = 0.2f;
            work->flags &= ~0x1E;
            mpiq_QuizFlags &= ~0x20;
        }
    }
}

// Process: takes the buzzing player's answer.
void mpiq_ReadAnswerProcess(void) {
    Vec2f screen;
    Vec pos;
    omObjData *obj;
    MpiqMarkWork *work;
    u16 pad;

    while (TRUE) {
        obj = D_800EC598_minigame[mpiq_Answerer];
        if (mpiq_JumpLockedF == 1 && mpiq_Answer == -1 && (mpiq_QuizFlags & 4) && mpiq_IsPlayerGrounded(mpiq_Answerer) != 0) {
            pad = D_800D5558_main[GwPlayer[mpiq_Answerer].pad];
            work = mpiq_AnswerMark->data;
            pos.x = obj->trans.x;
            pos.y = obj->trans.y;
            pos.z = obj->trans.z;
            Hu3DCam3DToScreen(0, &pos, &screen);
            work->x = screen.x + 28.0f;
            work->y = screen.y - 46.0f;
            work->scale = 0.0f;
            MPIQ_ANSWER(0x8000, 0, 4)
            MPIQ_ANSWER(0x4000, 1, 8)
            MPIQ_ANSWER(0x2000, 2, 0x10)
        }
        HuPrcVSleep();
    }
}

// Picks ten questions, their choices and the right ones.
void mpiq_PrepareQuestions(void) {
    s32 used[64];
    s32 taken[3];
    s32 question;
    s32 choice;
    s32 mess = 0;
    s32 i;
    s32 j;

    for (i = 0; i < 64; i++) {
        used[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        mpiq_AnswerFormats[i] = 0;
        while (TRUE) {
            question = rand8() % 64;
            if (mpiq_EndlessF != 0) {
                question = mpiq_EndlessNextQuestion;
                if (++mpiq_EndlessNextQuestion >= 65) {
                    mpiq_EndlessNextQuestion = 0;
                }
            }
            if (question >= 0x24) {
                if (question < 0x31) {
                    mess = (question - 0x24) * 2 + 0x5300;
                } else {
                    mess = (question - 0x31) * 2 + 0x5400;
                }
                mpiq_QuestionMessages[i] = mess;
                mpiq_PickSubject(i);
            }
            if (used[question] != 0 || mpiq_CheckQuestion(i, question) == 0) {
                continue;
            }
            if (question < 0x24) {
                mess = question * 4 + 0x5500;
                mpiq_QuestionMessages[i] = mess;
                mpiq_SuffixMessages[i] = 0x5307;
            }
            if (mpiq_EndlessF == 0) {
                used[question]++;
            }
            for (j = 0; j < 3; j++) {
                taken[j] = 0;
                mpiq_Choices[i][j] = -1;
            }
            if (question >= 0x24) {
                mpiq_FindAnswer(i);
            }
            mpiq_WrongPickCount = 0;
            for (j = 0; j < 3; j++) {
                while (TRUE) {
                    choice = (u8)((rand8() & 0xFF) % 3);
                    if (taken[choice] != 0) {
                        continue;
                    }
                    if (question < 0x24) {
                        mpiq_Choices[i][j] = mess + 1 + choice;
                    } else {
                        mpiq_Choices[i][j] = mpiq_MakeChoice(i, choice);
                    }
                    if (choice == 0) {
                        mpiq_RightChoices[i] = j;
                    }
                    taken[choice]++;
                    break;
                }
            }
            break;
        }
    }
}

// Returns whether a question can be asked with the game's data.
s32 mpiq_CheckQuestion(s32 index, s32 question) {
    s32 vals[6];
    s32 idxs[6];
    s32 ret;
    s32 id;
    s32 i;
    s32 j;
    s32 k;
    s32 cnt;
    s32 hits;
    s32 val;
    s32 tmp;

    ret = 1;
    if (mpiq_EndlessF != 0) {
        return 1;
    }
    if (question >= 0x24) {
        if (question >= 0x31 && _CheckFlag(0x1C) != 0) {
            return 0;
        }
        if (question < 0x31) {
            id = question * 2 + 0x52B8;
        } else {
            id = question * 2 + 0x539E;
        }
        switch (id) {
            case 0x5302:
                cnt = mpiq_SubjectMessages[index] - 0x1C60;
                val = MgStoryRankTotalGet(cnt);
                if (val == -1) {
                    return 0;
                }
                break;
            case 0x5304:
                if (GWMgUnlockCheck(0xC) == 0) {
                    ret = 0;
                }
                break;
            case 0x5306:
                if (GWMgUnlockCheck(0x22) == 0) {
                    ret = 0;
                }
                break;
            case 0x5308:
                if (GWMgUnlockCheck(0x33) == 0) {
                    ret = 0;
                }
                break;
            case 0x530A:
                if (GWMgUnlockCheck(0x2B) == 0) {
                    ret = 0;
                }
                break;
            case 0x530C:
                if (GWMgUnlockCheck(0x46) == 0 || GWMgRecordGet(5) == 1800) {
                    ret = 0;
                }
                break;
            case 0x530E:
                if (GWMgUnlockCheck(0x46) == 0 || GWMgRecordGet(6) == 1800) {
                    ret = 0;
                }
                break;
            case 0x5310:
                if (GWMgUnlockCheck(0x46) == 0 || GWMgRecordGet(7) == 1800) {
                    ret = 0;
                }
                break;
            case 0x5312:
            case 0x5314:
                for (i = 0; i < 6; i++) {
                    if (id == 0x5312) {
                        vals[i] = GwCommon.unk1F[i].total;
                    } else {
                        vals[i] = GwCommon.unk55[i].total;
                    }
                    idxs[i] = i;
                }
                for (i = 0; i < 6; i++) {
                    for (j = i; j < 6; j++) {
                        if (vals[j] >= vals[i]) {
                            tmp = vals[i];
                            vals[i] = vals[j];
                            vals[j] = tmp;
                            tmp = idxs[i];
                            idxs[i] = idxs[j];
                            idxs[j] = tmp;
                        }
                    }
                }
                val = 0;
                for (i = 0; i < 6; i++) {
                    val += (vals[i] == vals[0]);
                }
                if (val >= 5) {
                    return 0;
                }
                k = 0;
                if (val != 0) {
                    k = rand8() % val;
                }
                mpiq_RightPick = idxs[k];
                for (i = 0; i < 2; i++) {
                    do {
                        k = rand8() % (6 - val) + val;
                        hits = 0;
                        for (j = 0; j < i + 1; j++) {
                            hits += (idxs[k] == (&mpiq_RightPick)[j]);
                        }
                    } while (hits != 0);
                    mpiq_WrongPicks[i] = idxs[k];
                }
                break;
            case 0x5316:
                cnt = 0;
                for (i = 0; i < 6; i++) {
                    if (GwCommon.unk1F[i].total != 0) {
                        vals[cnt++] = i;
                    }
                }
                if (cnt == 0) {
                    ret = 0;
                } else {
                    mpiq_SubjectPick = vals[rand8() % cnt];
                }
                break;
            case 0x5318:
                cnt = 0;
                for (i = 0; i < 6; i++) {
                    if (GwCommon.unk55[i].total != 0) {
                        vals[cnt++] = i;
                    }
                }
                if (cnt == 0) {
                    ret = 0;
                } else {
                    mpiq_SubjectPick = vals[rand8() % cnt];
                }
                break;
            case 0x5404:
            case 0x5412:
            case 0x5414:
                cnt = 0;
                for (i = 0; i < 4; i++) {
                    switch (id) {
                        case 0x5404:
                            val = GwPlayer[i].gamePrize;
                            break;
                        case 0x5412:
                            val = GwPlayer[i].star;
                            break;
                        default:
                            val = GwPlayer[i].coin;
                            break;
                    }
                    cnt += (val == 0);
                }
                if (cnt == 4) {
                    ret = 0;
                }
                break;
            case 0x5400:
                cnt = 0;
                for (i = 0; i < 4; i++) {
                    cnt += GwPlayer[i].star;
                }
                if (cnt == 0) {
                    ret = 0;
                }
                break;
            case 0x5402:
                cnt = 0;
                for (i = 0; i < 4; i++) {
                    cnt += GwPlayer[i].coin;
                }
                if (cnt == 0) {
                    ret = 0;
                }
                break;
            case 0x5406:
                cnt = 0;
                for (i = 0; i < 4; i++) {
                    cnt += GwPlayer[i].stats.prize.redPrize;
                }
                if (cnt == 0) {
                    ret = 0;
                }
                break;
            case 0x5408:
                cnt = 0;
                for (i = 0; i < 4; i++) {
                    cnt += GwPlayer[i].stats.prize.bluePrize;
                }
                if (cnt == 0) {
                    ret = 0;
                }
                break;
            case 0x540A:
                cnt = 0;
                for (i = 0; i < 4; i++) {
                    cnt += GwPlayer[i].stats.prize.hatenaPrize;
                }
                if (cnt == 0) {
                    ret = 0;
                }
                break;
            case 0x540C:
                if (GwSystem.bank_coins == 0) {
                    ret = 0;
                }
                break;
            case 0x541A:
                cnt = mpiq_SubjectMessages[index] - 0x1C60;
                for (i = 0; i < 4; i++) {
                    if (GwPlayer[i].chr == cnt) {
                        break;
                    }
                }
                if (GwPlayer[i].coin == 0) {
                    ret = 0;
                }
                break;
            case 0x541C:
                cnt = mpiq_SubjectMessages[index] - 0x1C60;
                for (i = 0; i < 4; i++) {
                    if (GwPlayer[i].chr == cnt) {
                        break;
                    }
                }
                if (GwPlayer[i].star == 0) {
                    ret = 0;
                }
                break;

            case 0x5410:
                ret = 0;
                break;
        }
    } else {
        switch (question * 4) {
            case 0x78:
                if (GwCommon.unk1F[0].total == 0) {
                    ret = 0;
                }
                break;
            case 0x7C:
                if (GwCommon.unk1F[1].total == 0) {
                    ret = 0;
                }
                break;
            case 0x80:
                if (GwCommon.unk1F[2].total == 0) {
                    ret = 0;
                }
                break;
            case 0x84:
                if (GwCommon.unk1F[3].total == 0) {
                    ret = 0;
                }
                break;
            case 0x88:
                if (GwCommon.unk1F[4].total == 0) {
                    ret = 0;
                }
                break;
            case 0x8C:
                if (GwCommon.unk1F[5].total == 0) {
                    ret = 0;
                }
                break;
        }
    }
    return ret;
}

// Picks the name inserted into a question.
void mpiq_PickSubject(s32 index) {
    s32 value;

    switch (mpiq_QuestionMessages[index]) {
        case 0x5300:
            value = rand8() & 0xF;
            mpiq_SubjectMessages[index] = value + 0x531B;
            mpiq_AnswerFormats[index] |= 2;
            break;
        case 0x5302:
            value = rand8() % 6;
            mpiq_SubjectMessages[index] = value + 0x1C60;
            mpiq_AnswerFormats[index] |= 2;
            break;
        case 0x5316:
            value = mpiq_SubjectPick;
            mpiq_SubjectMessages[index] = value + 0x532B;
            mpiq_AnswerFormats[index] |= 2;
            break;
        case 0x5318:
            value = mpiq_SubjectPick;
            mpiq_SubjectMessages[index] = value + 0x5331;
            mpiq_AnswerFormats[index] |= 2;
            break;
        case 0x541A:
        case 0x541C:
            value = rand8() & 3;
            mpiq_SubjectMessages[index] = GwPlayer[value].chr + 0x1C60;
            mpiq_AnswerFormats[index] |= 2;
            break;
        default:
            mpiq_SubjectMessages[index] = 0;
            break;
    }
}

// Works out the right answer of a data question.
void mpiq_FindAnswer(s32 index) {
    s32 list[4];
    s32 i;
    s32 sum;
    s32 cmp;
    s32 cnt;
    s32 val;
    for (i = 0; i < 256; i++) {
        mpiq_UnusedClearedArray[i] = 0;
    }
    switch (mpiq_QuestionMessages[index]) {
        case 0x5300:
            mpiq_AnswerFormats[index] |= 1;
            sum = mpiq_SubjectMessages[index] - 0x531B;
            mpiq_RightAnswer = mpiq_SubjectAnswers[sum];
            break;
        case 0x5302:
            sum = mpiq_SubjectMessages[index] - 0x1C60;
            cmp = MgStoryRankTotalGet(sum);
            val = 0x533B;
            mpiq_RightAnswer = val - cmp;
            if (mpiq_EndlessF != 0) {
                mpiq_RightAnswer = 0x5337;
            }
            break;
        case 0x5304:
            mpiq_AnswerFormats[index] |= 1;
            mpiq_RightAnswer = GWMgRecordGet(0);
            break;
        case 0x5306:
            mpiq_AnswerFormats[index] |= 4;
            mpiq_RightAnswer = GWMgRecordGet(2);
            break;
        case 0x5308:
            mpiq_AnswerFormats[index] |= 0x20;
            mpiq_RightAnswer = GWMgRecordGet(4);
            break;
        case 0x530A:
            mpiq_AnswerFormats[index] |= 4;
            mpiq_RightAnswer = GWMgRecordGet(3) * 2;
            break;
        case 0x530C:
            mpiq_AnswerFormats[index] |= 4;
            mpiq_RightAnswer = GWMgRecordGet(5);
            break;
        case 0x530E:
            mpiq_AnswerFormats[index] |= 4;
            mpiq_RightAnswer = GWMgRecordGet(6);
            break;
        case 0x5310:
            mpiq_AnswerFormats[index] |= 4;
            mpiq_RightAnswer = GWMgRecordGet(7);
            break;
        case 0x5312:
            mpiq_RightAnswer = mpiq_RightPick + 0x532B;
            break;
        case 0x5314:
            mpiq_RightAnswer = mpiq_RightPick + 0x5331;
            break;
        case 0x5316:
            mpiq_AnswerFormats[index] |= 1;
            sum = mpiq_SubjectMessages[index] - 0x532B;
            mpiq_RightAnswer = GwCommon.unk1F[sum].total;
            break;
        case 0x5318:
            mpiq_AnswerFormats[index] |= 1;
            sum = mpiq_SubjectMessages[index] - 0x5331;
            mpiq_RightAnswer = GwCommon.unk55[sum].total;
            break;
        case 0x5400:
            mpiq_AnswerFormats[index] |= 1;
            sum = 0;
            for (i = 0; i < 4; i++) {
                sum += GwPlayer[i].star & 0x7F;
            }
            mpiq_RightAnswer = sum;
            break;
        case 0x5402:
            mpiq_AnswerFormats[index] |= 1;
            sum = 0;
            for (i = 0; i < 4; i++) {
                sum += GwPlayer[i].coin;
            }
            mpiq_RightAnswer = sum;
            break;
        case 0x5404:
        case 0x5412:
        case 0x5414:
        case 0x5416:
        case 0x5418:
            sum = 1000;
            if (mpiq_QuestionMessages[index] == 0x5404 || mpiq_QuestionMessages[index] == 0x5412 || mpiq_QuestionMessages[index] == 0x5414) {
                sum = 0;
            }
            for (i = 0; i < 4; i++) {
                switch (mpiq_QuestionMessages[index]) {
                    case 0x5404:
                        val = GwPlayer[i].gamePrize;
                        break;
                    case 0x5412:
                    case 0x5416:
                        val = GwPlayer[i].star & 0x7F;
                        break;
                    default:
                        val = GwPlayer[i].coin;
                        break;
                }
                if (mpiq_QuestionMessages[index] == 0x5404 || mpiq_QuestionMessages[index] == 0x5412 || mpiq_QuestionMessages[index] == 0x5414) {
                    cmp = sum < val;
                } else {
                    cmp = val < sum;
                }
                if (cmp) {
                    sum = val;
                }
            }
            cnt = 0;
            for (i = 0; i < 4; i++) {
                switch (mpiq_QuestionMessages[index]) {
                    case 0x5404:
                        val = GwPlayer[i].gamePrize;
                        break;
                    case 0x5412:
                    case 0x5416:
                        val = GwPlayer[i].star & 0x7F;
                        break;
                    default:
                        val = GwPlayer[i].coin;
                        break;
                }
                if (val == sum) {
                    list[cnt++] = i;
                }
            }
            sum = rand8() % cnt;
            mpiq_RightAnswer = GwPlayer[list[sum]].chr + 0x1C60;
            break;
        case 0x5406:
        case 0x5408:
        case 0x540A:
            mpiq_AnswerFormats[index] |= 1;
            sum = 0;
            for (i = 0; i < 4; i++) {
                switch (mpiq_QuestionMessages[index]) {
                    case 0x5406:
                        sum += GwPlayer[i].stats.prize.redPrize & 0x7F;
                        break;
                    case 0x5408:
                        sum += GwPlayer[i].stats.prize.bluePrize & 0x7F;
                        break;
                    default:
                        sum += GwPlayer[i].stats.prize.hatenaPrize & 0x7F;
                        break;
                }
            }
            mpiq_RightAnswer = sum;
            break;
        case 0x540C:
            mpiq_AnswerFormats[index] |= 1;
            mpiq_RightAnswer = GwSystem.bank_coins;
            break;
        case 0x540E:
            mpiq_AnswerFormats[index] |= 1;
            mpiq_RightAnswer = index + mpiq_QuestionNoBase + 1;
            break;
        case 0x5410:
            mpiq_AnswerFormats[index] |= 1;
            mpiq_RightAnswer = (GwSystem.current_turn + 1) & 0x7F;
            break;
        case 0x541A:
        case 0x541C:
            mpiq_AnswerFormats[index] |= 1;
            sum = mpiq_SubjectMessages[index] - 0x1C60;
            for (i = 0; i < 4; i++) {
                if (GwPlayer[i].chr == sum) {
                    break;
                }
            }
            if (mpiq_QuestionMessages[index] == 0x541A) {
                mpiq_RightAnswer = GwPlayer[i].coin;
            } else {
                mpiq_RightAnswer = GwPlayer[i].star & 0x7F;
            }
            break;
    }
    mpiq_SuffixMessages[index] = mpiq_QuestionMessages[index] + 1;
}

// Returns one choice: the right one or a wrong one.
s16 mpiq_MakeChoice(s32 index, s32 slot) {
    s32 value = 0;
    s32 used;
    s32 pick;
    s32 i;

    if (slot == 0) {
        value = mpiq_RightAnswer;
    } else {
        switch (mpiq_QuestionMessages[index]) {
            case 0x5300:
            case 0x540C:
                value = mpiq_MakeWrongNumber(index, 11, -5, 1);
                break;
            case 0x5302:
                do {
                    pick = rand8() & 3;
                    used = 0;
                    if (mpiq_EndlessF != 0) {
                        return pick + 0x5337;
                    }
                    for (i = 0; i < 3; i++) {
                        value = pick + 0x5337;
                        if (value == mpiq_Choices[index][i]) {
                            used++;
                            break;
                        }
                        if (value == mpiq_RightAnswer || value < 0) {
                            used++;
                            break;
                        }
                    }
                } while (used != 0);
                break;
            case 0x5304:
                value = mpiq_MakeWrongNumber(index, 16, -5, 10);
                break;
            case 0x5306:
            case 0x530A:
            case 0x530C:
            case 0x530E:
            case 0x5310:
                value = mpiq_MakeWrongNumber(index, 9, -3, 60);
                break;
            case 0x5308:
                value = mpiq_MakeWrongNumber(index, 16, -5, 100);
                break;
            case 0x5312:
                value = mpiq_WrongPicks[mpiq_WrongPickCount] + 0x532B;
                mpiq_WrongPickCount++;
                break;
            case 0x5314:
                value = mpiq_WrongPicks[mpiq_WrongPickCount] + 0x5331;
                mpiq_WrongPickCount++;
                break;
            case 0x5316:
            case 0x5318:
            case 0x540E:
            case 0x541C:
                value = mpiq_MakeWrongNumber(index, 4, -1, 1);
                break;
            case 0x5400:
                value = mpiq_MakeWrongNumber(index, 5, -2, 1);
                break;
            case 0x5402:
            case 0x541A:
                value = mpiq_MakeWrongNumber(index, 21, -10, 1);
                break;
            case 0x5404:
            case 0x5412:
            case 0x5414:
            case 0x5416:
            case 0x5418:
                value = mpiq_MakeWrongCharacter(index);
                break;
            case 0x5406:
            case 0x5408:
            case 0x540A:
                value = mpiq_MakeWrongNumber(index, 7, -3, 1);
                break;
            case 0x5410:
                value = mpiq_MakeWrongNumber(index, 9, -3, 1);
                break;
        }
    }
    return value;
}

// Picks an unused character who is not playing.
s32 mpiq_MakeWrongCharacter(s32 index) {
    s32 value = 0;
    s32 done;
    s32 chr;
    s32 i;

    do {
        done = 0;
        chr = rand8() & 7;
        for (i = 0; i < 4; i++) {
            if (GwPlayer[i].chr == chr) {
                break;
            }
        }
        if (i == 4) {
            value = chr + 0x1C60;
            for (i = 0; i < 3; i++) {
                if (value == mpiq_Choices[index][i]) {
                    break;
                }
            }
            if (i == 3) {
                done++;
            }
        }
    } while (done == 0);
    return value;
}

// Picks an unused positive number near the answer.
s32 mpiq_MakeWrongNumber(s32 index, s32 count, s32 offset, s32 step) {
    s32 tries = 0;
    s32 base;
    s32 value;
    s32 found;
    s32 i;
    s32 done;

    for (;;) {
        base = ((u8)rand8() % count + offset) * step;
        found = 0;
        for (i = 0; i < 3; i++) {
            value = base + mpiq_RightAnswer;
            if (value == mpiq_Choices[index][i] || value == mpiq_RightAnswer || value <= 0) {
                found++;
                break;
            }
        }
        if (found == 0) {
            break;
        }
        done = mpiq_EndlessF != 0 && tries == 100;
        tries++;
        if (done) {
            break;
        }
    }
    return value;
}

// Process: asks the questions, scores them and picks the winner.
void mpiq_QuizProcess(void) {
    s32 timer[4];
    omObjData *obj;
    MpiqHostView *work;
    s32 round;
    s32 i;
    s32 cnt;
    s32 hits;
    s32 want;

    while ((u8)MgFlowStateGet() != 2) {
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        timer[i] = 0;
    }
    mpiq_Winner = -1;
    while (1) {
        for (round = 0; round < 10; round++) {
            mpiq_QuizFlags = 0;
            mpiq_Question = round;
            mpiq_Answer = -1;
            for (i = 0; i < 4; i++) {
                mpiq_PlanCom(i);
            }
            mpiq_TurnHost(4);
            mpiq_Window = mpiq_ShowQuestion();
            omAddPrcObj(mpiq_CountdownProcess, 0x4900, 0, 0);
            HuPrcVSleep();
            mpiq_JumpLockedF = 0;
            omAddObj(6, 0, 0, -1, mpiq_UpdateBuzz);
            while (1) {
                if (HuWinStatGet(mpiq_Window) != 0) {
                    if (mpiq_QuizFlags & 4) {
                        break;
                    }
                    HuPrcVSleep();
                } else {
                    if (!(mpiq_QuizFlags & 4)) {
                        mpiq_QuizFlags |= 0x10;
                        while (mpiq_QuizFlags & 0x10) {
                            HuPrcVSleep();
                        }
                    }
                    break;
                }
            }
            HuWinKill(mpiq_Window);
            mpiq_Window = -1;
            if (mpiq_QuizFlags & 4) {
                HuAudFXPlayPlayer(0x40D, mpiq_Answerer);
                CharFXPlayPlayer(0xCA, mpiq_Answerer);
                mpiq_Window = mpiq_ShowChoices();
                mpiq_TurnHost(2);
                mpiq_QuizFlags |= 0x20;
                while (mpiq_QuizFlags & 0x20) {
                    HuPrcVSleep();
                }
                HuWinKill(mpiq_Window);
                mpiq_Window = -1;
                mpiq_StopBlockMotion(mpiq_Answerer);
                obj = D_800EC598_minigame[mpiq_Answerer];
                work = mpiq_Host->data;
                if (mpiq_Answer == mpiq_RightChoices[round]) {
                    HuAudFXPlayPlayer(0x40E, mpiq_Answerer);
                    CharFXPlayPlayer(0x274, mpiq_Answerer);
                    espDispOn(mpiq_ResultSprites[0]);
                    MgPlayerMotionForce(obj, 0x29);
                    Hu3DMotionShiftSet(*mpiq_Host->model, HmfModelData[mpiq_Host->motion[1]].unk02, 0, 10, 0);
                    work->flags |= 1;
                    HuPrcSleep(30);
                    if (mpiq_EndlessF == 0) {
                        mpiq_RaisePlatform(mpiq_Answerer, ++mpiq_RightCounts[mpiq_Answerer]);
                        mpiq_GrowPillar(mpiq_Answerer);
                        HuPrcSleep(30);
                    }
                } else {
                    HuAudFXPlayPlayer(0x40F, mpiq_Answerer);
                    CharFXPlayPlayer(0x286, mpiq_Answerer);
                    espDispOn(mpiq_ResultSprites[1]);
                    MgPlayerMotionForce(obj, 0x2A);
                    Hu3DMotionShiftSet(*mpiq_Host->model, HmfModelData[mpiq_Host->motion[2]].unk02, 0, 10, 0);
                    work->flags |= 1;
                    HuPrcSleep(30);
                    mpiq_DropBlock(mpiq_Answerer);
                    HuPrcSleep(70);
                    if (mpiq_Answer == -1) {
                        MgPlayerMotionSwap(obj, 0x26, 0);
                    }
                    MgPlayerMotionForce(obj, 0x2B);
                    mpiq_OutFlags[mpiq_Answerer] |= 1;
                    timer[mpiq_Answerer] = 2;
                    HuPrcSleep(20);
                    mpiq_ShowDizzy(mpiq_Answerer);
                }
                espDispOff(mpiq_ResultSprites[0]);
                espDispOff(mpiq_ResultSprites[1]);
            }
            cnt = 0;
            for (i = 0; i < 4; i++) {
                obj = D_800EC598_minigame[i];
                if (mpiq_OutFlags[i] & 1) {
                    timer[i]--;
                    if (round == 9) {
                        timer[i] = 0;
                    }
                    if (timer[i] == 0) {
                        MgPlayerMotionForce(obj, 0x21);
                        cnt++;
                        mpiq_HideDizzy();
                    }
                }
            }
            if (cnt != 0) {
                HuPrcSleep(30);
            }
            for (i = 0; i < 4; i++) {
                obj = D_800EC598_minigame[i];
                if ((mpiq_OutFlags[i] & 1) && timer[i] == 0) {
                    MgPlayerMotionForce(obj, 0);
                    mpiq_OutFlags[i] &= ~1;
                }
            }
            HuPrcSleep(30);
            for (i = 0; i < 4; i++) {
                if (mpiq_RightCounts[i] == 3) {
                    mpiq_Winner = i;
                }
            }
            if (mpiq_Winner != -1) {
                break;
            }
        }
        if (mpiq_EndlessF == 0) {
            break;
        }
        mpiq_QuestionNoBase += 10;
        mpiq_PrepareQuestions();
    }
    if (mpiq_Winner == -1) {
        for (round = 0; round < 2; round++) {
            want = 2 - round;
            hits = 0;
            mpiq_Winner = -1;
            for (i = 0; i < 4; i++) {
                if (mpiq_RightCounts[i] == want) {
                    hits++;
                    mpiq_Winner = i;
                }
            }
            if (hits == 1) {
                break;
            }
            if (hits >= 2) {
                mpiq_Winner = -1;
                break;
            }
        }
    }
    MgFlowStateSet(3);
    mpiq_BurstBlocks();
    mpiq_TurnHost(2);
    for (i = 0; i < 16; i++) {
        for (round = 0; round < 4; round++) {
            D_800EC598_minigame[round]->rot.y = i * 12 + 180.0f;
        }
        HuPrcVSleep();
    }
    while (D_800EB934_minigame != 1) {
        HuPrcVSleep();
    }
    for (round = 0; round < 4; round++) {
        if (round == mpiq_Winner) {
            MgPlayerMotionForce(D_800EC598_minigame[round], 0xD);
            CharVoicePlay(D_800A178C_main[GwPlayer[round].chr][0] | 0x2F);
        } else {
            MgPlayerMotionForce(D_800EC598_minigame[round], 0xE);
        }
    }
    omDelPrcObj(NULL);
}

// Process: waits for someone to buzz in. Nothing calls it.
void mpiq_BuzzProcess(void) {
    s32 players[4];
    s32 count;
    s32 i;
    s32 mask;

    while (!(mpiq_QuizFlags & 2)) {
        count = 0;
        for (i = 0; i < 4; i++) {
            if (!(mpiq_OutFlags[i] & 1) && (D_800D5558_main[GwPlayer[i].pad] & 0x8000)) {
                players[count] = i;
                count++;
                mask = ~0x10;
                mpiq_QuizFlags &= mask;
                mpiq_QuizFlags |= 4;
            }
        }
        if (count != 0) {
            mpiq_Answerer = players[rand8() % count];
            break;
        }
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

// Waits for someone to buzz in.
void mpiq_UpdateBuzz(omObjData *obj) {
    s32 players[4];
    s32 count;
    s32 i;

    s32 mask;

    if (!(mpiq_QuizFlags & 2)) {
        count = 0;
        for (i = 0; i < 4; i++) {
            mask = ~0x10;
            if (D_800D5558_main[GwPlayer[i].pad] & 0x8000) {
                players[count] = i;
                count++;
                mpiq_QuizFlags = (mpiq_QuizFlags & mask) | 4;
            }
        }
        if (count == 0) {
            return;
        }
        mpiq_Answerer = players[rand8() % count];
    }
    omDelObj(obj);
}

// Opens the question window.
s16 mpiq_ShowQuestion(void) {
    s16 size[4];
    char text[0x100];
    s32 mesg = mpiq_QuestionMessages[mpiq_Question];
    s16 win;
    char *str = text;
    s32 no = mpiq_QuestionNoBase + 1;

    sprintf(str, mpiq_NumberFormat, mpiq_Question + no);
    HuWinInsertMesSizeSet((u32)str, 1);
    if (mpiq_AnswerFormats[mpiq_Question] & 2) {
        HuWinInsertMesSizeSet(mpiq_SubjectMessages[mpiq_Question], 0);
    }
    HuWinMesMaxSizeGet(1, size, mesg);
    win = HuWinCreate(79, 45, 165, 80, 0, 0);
    mpiq_QuestionWindow = win;
    HuWinAttrChange(win, 0x40, 0x40);
    HuWinMesSpeedSet(win, 5);
    HuWinStub(win);
    HuWinBGTPLvlSet(win, 0);
    HuWinPadMaskSet(win, 0x10000 << GwPlayer[0].pad >> 0x10);
    HuWinInsertMesSet(win, (u32)text, 1);
    if (mpiq_AnswerFormats[mpiq_Question] & 2) {
        HuWinInsertMesSet(win, mpiq_SubjectMessages[mpiq_Question], 0);
    }
    HuWinMesClear(win);
    HuWinMesSet(win, mesg, -1, -1);
    return win;
}

const char mpiq_NumberFormat[] = "%d";

// Opens the window with the three choices.
s16 mpiq_ShowChoices(void) {
    s16 size[4];
    char text0[0x100];
    char text1[0x100];
    char text2[0x100];
    char *str[3];
    s32 mesg = 0x533C;
    s32 count;
    s32 i;
    s32 time;
    s32 min;
    s16 win;

    count = 0;
    if (mpiq_AnswerFormats[mpiq_Question] & 1) {
        sprintf(text0, mpiq_NumberFormat, mpiq_Choices[mpiq_Question][0]);
        sprintf(text1, mpiq_NumberFormat, mpiq_Choices[mpiq_Question][1]);
        sprintf(text2, mpiq_NumberFormat, mpiq_Choices[mpiq_Question][2]);
        HuWinInsertMesSizeSet((u32)text0, 0);
        HuWinInsertMesSizeSet((u32)text1, 1);
        HuWinInsertMesSizeSet((u32)text2, 2);
        HuWinInsertMesSizeSet(mpiq_SuffixMessages[mpiq_Question], 3);
        count++;
    }
    if (mpiq_AnswerFormats[mpiq_Question] & 4) {
        s32 sec;
        s32 frac;
        s32 rest;

        str[0] = text0;
        str[1] = text1;
        str[2] = text2;
        for (i = 0; i < 3; i++) {
            time = mpiq_Choices[mpiq_Question][i];
            min = time / 3600;
            time %= 3600;
            sec = time / 60;
            rest = time % 60;
            frac = rest * 100 / 60;
            if (mpiq_QuestionMessages[mpiq_Question] == 0x530A) {
                frac = rest * 99 / 60;
            }
            sprintf(str[i], "%02d%c%02d%c%02d", min, 0x5C, sec, 0x5B, frac);
            HuWinInsertMesSizeSet((u32)str[i], i);
        }
        count++;
    }
    if (mpiq_AnswerFormats[mpiq_Question] & 0x20) {
        str[0] = text0;
        str[1] = text1;
        str[2] = text2;
        for (i = 0; i < 3; i++) {
            time = mpiq_Choices[mpiq_Question][i];
            min = time / 100;
            time %= 100;
            sprintf(str[i], "%d%c%02d", min, 0x85, time);
            HuWinInsertMesSizeSet((u32)str[i], i);
        }
        count++;
    }
    if (count == 0) {
        for (i = 0; i < 3; i++) {
            HuWinInsertMesSizeSet(mpiq_Choices[mpiq_Question][i], (s8)i);
        }
    }
    HuWinMesMaxSizeGet(1, size, mesg);
    win = HuWinCreate(79, 45, 165, 80, 0, 0);
    HuWinAttrChange(win, 0x40, 0x40);
    HuWinMesSpeedSet(win, 0);
    HuWinStub(win);
    HuWinBGTPLvlSet(win, 0);
    HuWinPadMaskSet(win, 0x10000 << GwPlayer[0].pad >> 0x10);
    count = 0;
    if (mpiq_AnswerFormats[mpiq_Question] & 0x21) {
        HuWinInsertMesSet(win, (u32)text0, 0);
        HuWinInsertMesSet(win, (u32)text1, 1);
        HuWinInsertMesSet(win, (u32)text2, 2);
        HuWinInsertMesSet(win, mpiq_SuffixMessages[mpiq_Question], 3);
        count++;
    }
    if (mpiq_AnswerFormats[mpiq_Question] & 4) {
        HuWinInsertMesSet(win, (u32)text0, 0);
        HuWinInsertMesSet(win, (u32)text1, 1);
        HuWinInsertMesSet(win, (u32)text2, 2);
        count++;
    }
    if (count == 0) {
        for (i = 0; i < 3; i++) {
            HuWinInsertMesSet(win, mpiq_Choices[mpiq_Question][i], i);
        }
        HuWinInsertMesSet(win, mpiq_SuffixMessages[mpiq_Question], 3);
    }
    HuWinMesClear(win);
    HuWinMesSet(win, mesg, -1, -1);
    return win;
}

// Process: counts down 5 seconds to answer.
void mpiq_CountdownProcess(void) {
    s32 frames;
    s32 state;
    s32 i;
    s16 flags;

    mpiq_SecondsLeft = 5;
    frames = 30;
    while (TRUE) {
        if (mpiq_QuizFlags & 0x10) {
            state = 1;
            break;
        }
        if (mpiq_QuizFlags & 4) {
            state = 2;
            break;
        }
        HuPrcVSleep();
    }
    GMesPosSet(GMesCreate(0x1A, mpiq_SecondsLeft, 160, 28), 154.0f, 28.0f);
    while (mpiq_SecondsLeft > 0) {
        if (--frames == 0) {
            frames = 30;
            mpiq_SecondsLeft--;
        }
        GMesTimerValueSet(mpiq_SecondsLeft);
        if (state == 1 && (mpiq_QuizFlags & 4)) {
            mpiq_SecondsLeft = 5;
            frames = 30;
            state = 3;
        }
        if (mpiq_Answer != -1 || mpiq_SecondsLeft == 0) {
            break;
        }
        HuPrcVSleep();
    }
    flags = mpiq_QuizFlags | 2;
    flags &= ~0x14;
    mpiq_QuizFlags = flags;
    mpiq_JumpLockedF = 1;
    if (mpiq_SecondsLeft == 0) {
        mpiq_QuizFlags = flags & ~0x34;
        for (i = 0; i < 4; i++) {
            MgPlayerFallSpeedSet(D_800EC598_minigame[i], 1000.0f);
        }
    }
    GMesTimerEnd();
    omDelPrcObj(NULL);
}

// Returns whether a player is standing on their platform.
s32 mpiq_IsPlayerGrounded(s32 index) {
    s32 result = 0;

    if (D_800EC598_minigame[index]->trans.y == mpiq_Platforms[index]->trans.y) {
        result = 1;
    }
    return result;
}

// Creates the endless mode label. Nothing calls it.
void mpiq_CreateEndlessLabel(void) {
    omObjData *obj = omAddObj(10, 0, 0, -1, mpiq_UpdateEndlessLabel);
    s32 *work = HuMemAllocTag(sizeof(s32), 31000);

    obj->data = work;
    *work = 0;
}

// Blinks the endless mode label.
void mpiq_UpdateEndlessLabel(omObjData *obj) {
    s32 *timer = obj->data;

    if (++*timer & 0x10) {
        fontcolor = 15;
        sprintf(D_800D5218_main, "ENDLESS");
        print8(232, 16, D_800D5218_main);
    }
}

// Hides the message window while paused.
void mpiq_HideWindowOnPause(void) {
    if (((omPauseChk() & 0xFFFF) + D_800D6A90_main) != 0) {
        if (mpiq_Window != -1) {
            HuWinDispOff(mpiq_Window);
        }
    } else if (mpiq_Window != -1) {
        HuWinDispOn(mpiq_Window);
    }
}

// Prints a debug error message. Nothing calls it.
void mpiq_PrintMotionError(void) {
    fontcolor = 0xF;
    sprintf(D_800D5218_main, "MOTION ERROR! WINNER=%d\n", mpiq_Winner);
    print8(0x20U, 0xB0U, D_800D5218_main);
}
