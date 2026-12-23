#include "common.h"
#include "gameGuysSweetSurprise.h"

// Declared here because this file passes wider integers than the definition takes.
void sweetSurprise_InitSpotlights(s32, s32);

// Overlay entry.
void sweetSurprise_OverlayMain(void) {
    sweetSurprise_Start();
}

// Random number from 0 to range - 1.
s32 sweetSurprise_Random(f32 range) { // 800EEF80 in party mode
    // rand8 returns an unsigned byte
    u8 randomByte1 = rand8();
    u8 randomByte2 = rand8();
    s32 shiftedByte1 = (randomByte1 << 8);

    // Normalize the 16-bit number to the range [0, 1), then multiply by range
    s32 scaledRandom = ((randomByte2 | shiftedByte1) / 65536.0f) * range;

    return scaledRandom;
}

// Sets up the object manager, camera, player and game objects.
void sweetSurprise_Start(void) {
    Hu3DAnimInit(32);
    HmfSprInit(32);
    omInitObjMan(32, 32);
    omSysObjInit();
    sweetSurprise_CreateCamera();
    sweetSurprise_InitWindows();
    sweetSurprise_InitPlayerData();
    omAddObj(1000, 0, 0, -1, sweetSurprise_InitGame);
    omAddObj(2000, 0, 0, -1, sweetSurprise_WatchPracticeEnd);
}

// Sets up the camera.
void sweetSurprise_CreateCamera(void) {
    s16 cam;
    u8 camNo;

    omSetStatBit(omAddObj(0x7FDA, 0U, 0U, -1, omOutView), 0xA0U);
    omCameraInit(1U);
    cam = omCameraViewAdd();
    camNo = cam & 0xFF;
    ScissorSet(camNo, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(cam, 12.37f, 2000.0f, 8000.0f);
    CZoom = 3275.61f;
    CRot.x = -8.7f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 187.6f;
    Center.z = -16.89f;
}

// Initializes the message windows.
void sweetSurprise_InitWindows(void) {
    HuWinInit();
}

// Picks the player and copies their settings and coins.
void sweetSurprise_InitPlayerData(void) {
    s16 i = 0;
    SweetSurpriseShorts4 order = sweetSurprise_PlayerOrder;

    for (; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    if (i < 4) {
        sweetSurprise_Game.player = order.v[i];
    } else {
        sweetSurprise_Game.player = order.v[0];
    }
    sweetSurprise_Game.port = GwPlayer[sweetSurprise_Game.player].pad;
    sweetSurprise_Game.chr = GwPlayer[sweetSurprise_Game.player].chr;
    if (GwPlayer[sweetSurprise_Game.player].stat & 1) {
        sweetSurprise_Game.comF = 1;
        sweetSurprise_Game.level = GwPlayer[sweetSurprise_Game.player].cpu_difficulty;
        sweetSurprise_ComTextSpeed = (s8)GwCommon.unkA0;
        if (sweetSurprise_ComTextSpeed <= 0) {
            sweetSurprise_ComTextSpeed = 0;
        } else if (sweetSurprise_ComTextSpeed >= 2) {
            sweetSurprise_ComTextSpeed = 2;
        }
    } else {
        sweetSurprise_Game.comF = 0;
        sweetSurprise_Game.level = 0;
    }
    sweetSurprise_Game.startCoins = sweetSurprise_Game.coins = GwPlayer[sweetSurprise_Game.player].gameCoin;
}

// Sets up the bet and creates all the game objects.
void sweetSurprise_InitGame(omObjData *obj) {
    sweetSurprise_InitSpotlights(160, 180);
    sweetSurprise_InitBet();
    sweetSurprise_SpriteObj = omAddObj(10, 10, 10, -1, sweetSurprise_InitSprites);
    sweetSurprise_FaceMarkerObj = omAddObj(20, 10, 10, -1, sweetSurprise_InitFaceMarker);
    sweetSurprise_GameGuyObj = omAddObj(30, 10, 20, -1, sweetSurprise_InitGameGuy);
    sweetSurprise_LeftChompObj = omAddObj(40, 10, 20, -1, sweetSurprise_InitLeftChomp);
    sweetSurprise_RightChompObj = omAddObj(50, 10, 20, -1, sweetSurprise_InitRightChomp);
    sweetSurprise_GongObj = omAddObj(60, 10, 10, -1, sweetSurprise_InitGong);
    sweetSurprise_BiteEffectObj = omAddObj(70, 10, 10, -1, sweetSurprise_CreateBiteEffects);
    obj->func = sweetSurprise_UpdateFlow;
}

// Picks the payout, the matching odds and the names. The right side pays 4, 8, 16, 32 or 64,
// and the left one then gets each turn 5, 6, 7, 8 or 9 times in 10. The computer takes the
// right side 1 time in 2, 4, 8 or 16, by level.
void sweetSurprise_InitBet(void) {
    SweetSurpriseShorts6 payouts = sweetSurprise_Payouts;
    SweetSurpriseShorts6 chances = sweetSurprise_LeftChances;
    s16 row;

    sweetSurprise_WonF = 0;
    sweetSurprise_Choice = 0;
    if (sweetSurprise_Game.comF == 1) {
        sweetSurprise_ComChoice = 0;
        if (sweetSurprise_Game.level == 0) {
            sweetSurprise_ComChoice = sweetSurprise_Random(2.0f);
        } else if (sweetSurprise_Game.level == 1) {
            if (sweetSurprise_Random(4.0f) == 0) {
                sweetSurprise_ComChoice = 1;
            }
        } else if (sweetSurprise_Game.level == 2) {
            if (sweetSurprise_Random(8.0f) == 0) {
                sweetSurprise_ComChoice = 1;
            }
        } else if (sweetSurprise_Game.level == 3) {
            if (sweetSurprise_Random(16.0f) == 0) {
                sweetSurprise_ComChoice = 1;
            }
        }
    }
    row = sweetSurprise_Random(5.0f) + 1;
    sweetSurprise_Odds[0] = 2;
    sweetSurprise_Odds[1] = payouts.v[row];
    if (sweetSurprise_ChompNames[0] == sweetSurprise_ChompNames[1]) {
        do {
            sweetSurprise_ChompNames[0] = sweetSurprise_Random(10.0f);
            sweetSurprise_ChompNames[1] = sweetSurprise_Random(10.0f);
        } while (sweetSurprise_ChompNames[0] == sweetSurprise_ChompNames[1]);
    }
    sweetSurprise_ChanceTotal = 10;
    sweetSurprise_LeftChance = chances.v[row];
}

const u32 sweetSurprise_NameDaisy[] = { 0x82638260, 0x82688272, 0x82780000 };

const u32 sweetSurprise_NameWaluigi[] = { 0x82768260, 0x826B8274, 0x82688266, 0x82680000 };

const u32 sweetSurprise_NameDk[] = { 0x8263826A, 0 };

const u32 sweetSurprise_NameWario[] = { 0x82768260, 0x82718268, 0x826E0000 };

const u32 sweetSurprise_NameYoshi[] = { 0x8278826E, 0x82728267, 0x82680000 };

const u32 sweetSurprise_NamePeach[] = { 0x826F8264, 0x82608262, 0x82670000 };

const u32 sweetSurprise_NameLuigi[] = { 0x826B8274, 0x82688266, 0x82680000 };

const u32 sweetSurprise_NameMario[] = { 0x826C8260, 0x82718268, 0x826E0000 };

const char sweetSurprise_LostFormat[] = { 37, 115, 129, 64, 130, 107, 130, 110, 130, 114, 130, 115, 129, 73, 0, 0 };

// Order of the whole minigame, from fade in to the result.
void sweetSurprise_UpdateFlow(omObjData *obj) {
    switch (sweetSurprise_FlowStep) {
        case 0:
            WipeCreateIn(0xFF, 16);
            sweetSurprise_FlowStep++;
            break;
        case 1:
            obj->func = sweetSurprise_UpdateIntro;
            sweetSurprise_FlowStep++;
            break;
        case 2:
            sweetSurprise_FlowTimer++;
            if (sweetSurprise_FlowTimer == 1) {
                GMesCreate(9);
            } else if (sweetSurprise_FlowTimer == 70) {
                sweetSurprise_GameGuyMotion = 3;
            } else if (sweetSurprise_FlowTimer == 80) {
                sweetSurprise_GongPulseF = 1;
                HuAudFXPlay(0x538);
            } else if (GMesStatGet() == 0) {
                sweetSurprise_GameGuyMotion = 2;
                sweetSurprise_FlowStep++;
                sweetSurprise_FlowTimer = 0;
            }
            break;
        case 3:
            obj->func = sweetSurprise_RunContest;
            sweetSurprise_FlowStep++;
            break;
        case 4:
            sweetSurprise_FlowTimer++;
            if (sweetSurprise_FlowTimer == 1) {
                sweetSurprise_LeftMove = 3;
                sweetSurprise_RightMove = 3;
                GMesCreate(20);
                HuAudSeqFadeOut(120);
            } else if (GMesStatGet() == 0) {
                sweetSurprise_FlowStep++;
                sweetSurprise_FlowTimer = 0;
            }
            break;
        case 5:
            obj->func = sweetSurprise_JudgeResult;
            sweetSurprise_FlowStep++;
            break;
        case 6:
            sweetSurprise_FlowTimer++;
            if (sweetSurprise_FlowTimer == 1) {
                switch (sweetSurprise_WonF) {
                    case 1:
                        HuAudFXPlay(0x517);
                        HuAudSeqPlay(0x73);
                        sweetSurprise_ResultWindow = GMesCreate(22, sweetSurprise_PlayerChr);
                        GMesDurationSet(sweetSurprise_ResultWindow, 120);
                        break;
                    case 0:
                        HuAudFXPlay(0x518);
                        HuAudSeqPlay(0x71);
                        sprintf(sweetSurprise_MessageText, sweetSurprise_LostFormat, sweetSurprise_CharNames[sweetSurprise_PlayerChr]);
                        sweetSurprise_ResultWindow = GMesCreate(25, sweetSurprise_MessageText, 160, 120, 1.0, 1.0, 1);
                        GMesDurationSet(sweetSurprise_ResultWindow, 120);
                        break;
                }
            } else if (sweetSurprise_FlowTimer >= 135) {
                sweetSurprise_FlowStep++;
                sweetSurprise_FlowTimer = 0;
            }
            break;
        case 7:
            obj->func = sweetSurprise_PayAndLeave;
            break;
    }
}

// Spotlights, rules, the two Chomps and the bet.
void sweetSurprise_UpdateIntro(omObjData *obj) {
    switch (sweetSurprise_IntroStep) {
        case 0:
            if (WipeStatGet() != 1) {
                sweetSurprise_IntroStep++;
            }
            break;
        case 1:
            sweetSurprise_IntroStep += sweetSurprise_UpdateSpotlights();
            break;
        case 2:
            sweetSurprise_ProcDoneF = 0;
            sweetSurprise_WindowProc = omAddPrcObj(sweetSurprise_RulesProc, 0x3F00, 0x800, 0);
            sweetSurprise_IntroStep++;
            break;
        case 3:
            if (sweetSurprise_ProcDoneF == 1) {
                HuPrcKill(sweetSurprise_WindowProc);
                sweetSurprise_ProcDoneF = 0;
                sweetSurprise_IntroStep++;
            }
            break;
        case 4:
            sweetSurprise_NameProc = omAddPrcObj(sweetSurprise_NameWindowsProc, 0x3F00, 0x800, 0);
            sweetSurprise_IntroStep++;
            break;
        case 5:
            obj->func = sweetSurprise_UpdateChoice;
            sweetSurprise_IntroStep++;
            break;
        case 6:
            sweetSurprise_ProcDoneF = 0;
            sweetSurprise_WindowProc = omAddPrcObj(sweetSurprise_ConfirmProc, 0x3F00, 0x800, 0);
            sweetSurprise_IntroStep++;
            break;
        case 7:
            if (sweetSurprise_ProcDoneF == 1) {
                HuPrcKill(sweetSurprise_WindowProc);
                sweetSurprise_ProcDoneF = 0;
                sweetSurprise_IntroStep++;
            }
            break;
        case 8:
            obj->func = sweetSurprise_UpdateReveal;
            sweetSurprise_IntroStep++;
            break;
        case 9:
            HuPrcKill(sweetSurprise_NameProc);
            obj->func = sweetSurprise_UpdateFlow;
            break;
    }
}

// Game Guy's greeting and, if asked for, the rules.
void sweetSurprise_RulesProc(void) {
    s16 done = 0;
    s16 window;

    sweetSurprise_ProcDoneF = 0;
    window = sweetSurprise_OpenWindow(130, 150, 12);
    HuAudFXPlay(0x11D);
    HuWinStyledOpen(window, 1);
    HuWinMesSet(window, 0x2E00, -1, -1);
    sweetSurprise_WaitWindow(window, sweetSurprise_Game.port, sweetSurprise_Game.comF);
    HuWinMesSet(window, 0x2E01, -1, -1);
    while (done == 0) {
        switch (sweetSurprise_AskChoice(window, sweetSurprise_Game.port, sweetSurprise_Game.comF, 1)) {
            case 0:
                HuWinMesSet(window, 0x2E02, -1, -1);
                sweetSurprise_WaitWindow(window, sweetSurprise_Game.port, sweetSurprise_Game.comF);
            case 1:
                done = 1;
                break;
        }
        HuPrcVSleep();
    }
    HuWinMesSet(window, 0x2E03, -1, -1);
    sweetSurprise_WaitWindow(window, sweetSurprise_Game.port, sweetSurprise_Game.comF);
    sweetSurprise_CloseWindow(window);
    sweetSurprise_ProcDoneF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Shows both Chomps' names and marks the chosen one.
void sweetSurprise_NameWindowsProc(void) {
    s16 winL;
    s16 winR;
    s16 done = 0;

    winL = HuWinCreate(37, 180, 106, 34, 0, 1);
    HuWinBGColSet(winL, 0, 0, 255);
    HuWinBGTPLvlSet(winL, 150);
    HuWinMesSet(winL, sweetSurprise_ChompNames[0] + 0x2E07, -1, -1);
    winR = HuWinCreate(177, 180, 106, 34, 0, 1);
    HuWinBGColSet(winR, 255, 0, 0);
    HuWinBGTPLvlSet(winR, 150);
    HuWinMesSet(winR, sweetSurprise_ChompNames[1] + 0x2E07, -1, -1);
    HuWinDispOff(winL);
    HuWinDispOff(winR);
    do {
        if (sweetSurprise_ChoosingF == 1) {
            switch (sweetSurprise_Choice) {
                case 0:
                    HuWinDispOn(winL);
                    HuWinDispOff(winR);
                    break;
                case 1:
                    HuWinDispOff(winL);
                    HuWinDispOn(winR);
                    break;
            }
        } else if (sweetSurprise_ChoosingF == 0 && sweetSurprise_CursorShownF == 1) {
            done = 1;
        }
        HuPrcVSleep();
    } while (!done);
    HuWinKill(winL);
    HuWinKill(winR);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// The player picks a side within 10 seconds. When the time runs out the marked side is taken.
void sweetSurprise_UpdateChoice(omObjData *obj) {
    s16 input = 0;

    switch (sweetSurprise_ChoiceStep) {
        case 0:
            GMesCreate(0x1A, 10, 156, 56);
            sweetSurprise_Countdown = 10;
            sweetSurprise_CountdownFrames = 0;
            omPauseDisableF = 0;
            sweetSurprise_ChoosingF = 1;
            sweetSurprise_ChoiceStep++;
            break;
        case 1:
            if (sweetSurprise_ChoiceRepeatTimer <= 0) {
                switch (sweetSurprise_Game.comF) {
                    case 0:
                        if (HuPadStkY[sweetSurprise_Game.port] < -64 && sweetSurprise_Choice != 1) {
                            input = 1;
                            sweetSurprise_ChoiceRepeatTimer = 5;
                        }
                        if (HuPadStkY[sweetSurprise_Game.port] > 64 && sweetSurprise_Choice != 0) {
                            input = -1;
                            sweetSurprise_ChoiceRepeatTimer = 5;
                        }
                        if (HuPadBtnDown[sweetSurprise_Game.port] & 0x8000) {
                            input = 10;
                        }
                        break;
                    case 1:
                        if (sweetSurprise_ComChoice != sweetSurprise_Choice) {
                            input = 1;
                            sweetSurprise_ChoiceRepeatTimer = 30;
                        } else {
                            input = 10;
                        }
                        break;
                }
            } else {
                sweetSurprise_ChoiceRepeatTimer--;
            }
            if (sweetSurprise_CountdownFrames++ >= 30) {
                sweetSurprise_Countdown--;
                sweetSurprise_CountdownFrames = 0;
                GMesTimerValueSet(sweetSurprise_Countdown);
                if (sweetSurprise_Countdown == 0) {
                    input = 10;
                } else if (sweetSurprise_Countdown < 6) {
                    HuAudFXPlay(8);
                }
            }
            switch (input) {
                case 1:
                    HuAudFXPlay(1);
                    sweetSurprise_Choice = 1;
                    break;
                case -1:
                    HuAudFXPlay(1);
                    sweetSurprise_Choice = 0;
                    break;
                case 10:
                    HuAudFXPlay(3);
                    omVibrate(sweetSurprise_Game.player, 10, 0, 10);
                    sweetSurprise_FaceDropF = 1;
                    sweetSurprise_ChoosingF = 0;
                    sweetSurprise_ChoiceStep++;
                    break;
            }
            break;
        case 2:
            omPauseDisableF = 1;
            GMesTimerEnd();
            obj->func = sweetSurprise_UpdateIntro;
            break;
    }
}

// Game Guy repeats the chosen name.
void sweetSurprise_ConfirmProc(void) {
    s16 window;

    window = sweetSurprise_OpenWindow(130, 150, 12);
    HuWinStyledOpen(window, 1);
    HuWinMesSet(window, 0x2E04, -1, -1);
    HuWinInsertMesSet(window, sweetSurprise_Choice + 0x2E05, 0);
    sweetSurprise_WaitWindow(window, sweetSurprise_Game.port, sweetSurprise_Game.comF);
    sweetSurprise_CloseWindow(window);
    sweetSurprise_ProcDoneF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Game Guy jumps back and then the cakes drop.
void sweetSurprise_UpdateReveal(omObjData *obj) {
    switch (sweetSurprise_RevealStep) {
        case 0:
            sweetSurprise_GameGuyJumpF = 1;
            sweetSurprise_GongEffectF = 1;
            sweetSurprise_RevealStep++;
            break;
        case 1:
            if (sweetSurprise_GameGuyJumpF == 0) {
                sweetSurprise_CakeDropF = 1;
                sweetSurprise_RevealStep++;
            }
            break;
        case 2:
            obj->func = sweetSurprise_UpdateIntro;
            break;
    }
}

// Runs the eating and then Game Guy's reaction.
void sweetSurprise_RunContest(omObjData *obj) {
    switch (sweetSurprise_ContestStep) {
        case 0:
            obj->func = sweetSurprise_UpdateEating;
            sweetSurprise_ContestStep++;
            break;
        case 1:
            if (sweetSurprise_ContestEndTimer++ >= 8 && sweetSurprise_ContestEndTimer % 5 == 0) {
                if (sweetSurprise_GongPulseCount == 0) {
                    HuAudFXPlay(0x539);
                }
                if (sweetSurprise_GongPulseCount++ < 4) {
                    sweetSurprise_GongPulseF = 1;
                }
            }
            if (HmfModelData[sweetSurprise_GameGuyObj->model[0]].motionTime >= Hu3DMotionData[HmfModelData[sweetSurprise_GameGuyObj->model[0]].motionNo].unk02) {
                sweetSurprise_ContestStep++;
            }
            break;
        case 2:
            sweetSurprise_GameGuyMotion = 0;
            obj->func = sweetSurprise_UpdateFlow;
            break;
    }
}

// Gives out bites until one side has 6.
void sweetSurprise_UpdateEating(omObjData *obj) {
    s16 i;

    switch (sweetSurprise_EatingStep) {
        case 0:
            sweetSurprise_LeftMotion = 2;
            sweetSurprise_RightMotion = 2;
            sweetSurprise_EatingStep++;
            break;
        case 1:
            if (sweetSurprise_BiteTimer++ >= 30) {
                if (sweetSurprise_Random(sweetSurprise_ChanceTotal) < sweetSurprise_LeftChance) {
                    if (sweetSurprise_Random(10.0f) < 6) {
                        sweetSurprise_BiteCounts[0]++;
                    } else {
                        sweetSurprise_BiteCounts[0] += 2;
                    }
                    if (sweetSurprise_Choice == 0) {
                        omVibrate(sweetSurprise_Game.player, 10, 0, 10);
                    }
                    sweetSurprise_LeftMotion = 3;
                    sweetSurprise_RightMotion = 2;
                } else {
                    if (sweetSurprise_Random(10.0f) < 6) {
                        sweetSurprise_BiteCounts[1]++;
                    } else {
                        sweetSurprise_BiteCounts[1] += 2;
                    }
                    if (sweetSurprise_Choice == 1) {
                        omVibrate(sweetSurprise_Game.player, 10, 0, 10);
                    }
                    sweetSurprise_RightBiteF = 1;
                    sweetSurprise_LeftMotion = 2;
                    sweetSurprise_RightMotion = 3;
                }
                sweetSurprise_BiteTimer = 0;
            } else if (sweetSurprise_BiteTimer % 7 == 0) {
                if (sweetSurprise_Random(2.0f) == 0) {
                    sweetSurprise_LeftBiteF = 1;
                } else {
                    sweetSurprise_RightBiteF = 1;
                }
            }
            break;
    }
    for (i = 0; i < 2; i++) {
        if (sweetSurprise_BiteCounts[i] >= 6) {
            sweetSurprise_BiteCounts[i] = 6;
        }
    }
    for (i = 0; i < 2; i++) {
        if (sweetSurprise_BiteCounts[i] == 6) {
            sweetSurprise_LeftMotion = 0;
            sweetSurprise_RightMotion = 0;
            sweetSurprise_WinningSide = i;
            sweetSurprise_GameGuyMotion = 4;
            obj->func = sweetSurprise_RunContest;
        }
    }
}

// Sets the winner's and loser's reactions and the result.
void sweetSurprise_JudgeResult(omObjData *obj) {
    if (sweetSurprise_JudgeWaitF == 0) {
        if (sweetSurprise_WinningSide == 0) {
            sweetSurprise_RightMotion = 1;
            sweetSurprise_LeftMove = 1;
            sweetSurprise_RightMove = 2;
        } else {
            sweetSurprise_LeftMotion = 1;
            sweetSurprise_LeftMove = 2;
            sweetSurprise_RightMove = 1;
        }
        if (sweetSurprise_Choice == sweetSurprise_WinningSide) {
            sweetSurprise_WonF = 1;
        } else {
            sweetSurprise_WonF = 0;
        }
        HuAudSeqFadeOut(30);
        obj->func = sweetSurprise_UpdateFlow;
    }
}

// Writes the coins and bonus coins and fades out.
void sweetSurprise_PayAndLeave(omObjData *obj) {
    GwPlayer[sweetSurprise_Game.player].gameCoin = sweetSurprise_Game.coins;
    switch (sweetSurprise_WonF) {
        case 1:
            GwPlayer[sweetSurprise_Game.player].bonusCoin = sweetSurprise_Odds[sweetSurprise_Choice];
            break;
        case 0:
            GwPlayer[sweetSurprise_Game.player].bonusCoin = 0;
            break;
    }
    WipeCreateOut(0, 20);
    HuAudSeqFadeOut(30);
    HuAudFXFadeOutAll(30);
    obj->func = sweetSurprise_Exit;
}

// Cleans up and leaves once the fade is done.
void sweetSurprise_Exit(void) {
    if (WipeStatGet() != 1) {
        osViBlack(0);
        sweetSurprise_HideSpotlights();
        GMesClose();
        HuWinAllKill();
        HuSprResKillAll();
        omOvlReturnEx(1);
    }
}

// Leaves when practice is quit.
void sweetSurprise_WatchPracticeEnd(omObjData *obj) {
    if (omSysExitReq == 1) {
        obj->func = sweetSurprise_PayAndLeave;
    }
}

// Creates all sprites.
void sweetSurprise_InitSprites(omObjData *obj) {
    sweetSurprise_InitBackground();
    sweetSurprise_InitOddsPanel();
    sweetSurprise_InitOddsNumbers();
    sweetSurprise_InitOddsMarks();
    sweetSurprise_InitFaceCursor();
    sweetSurprise_InitCakes();
    sweetSurprise_InitCoinDisplay();
    obj->func = sweetSurprise_UpdateSprites;
}

// Creates the background and its two blink frames.
void sweetSurprise_InitBackground(void) {
    sweetSurprise_Sprites[0] = sweetSurprise_CreateSprite(0x660000, 0x4000, 1000, 160, 120);
    sweetSurprise_Sprites[1] = sweetSurprise_CreateSprite(0x660001, 0x4000, 1000, 160, 120);
    sweetSurprise_Sprites[2] = sweetSurprise_CreateSprite(0x660002, 0x4000, 1000, 160, 120);
    espDispOff(sweetSurprise_Sprites[1]);
    espDispOff(sweetSurprise_Sprites[2]);
}

// Creates the payout panel.
void sweetSurprise_InitOddsPanel(void) {
    sweetSurprise_PanelSprite = sweetSurprise_CreateSprite(0x660003, 0, 900, 269, 44);
}

// Creates both payout numbers.
void sweetSurprise_InitOddsNumbers(void) {
    s16 i;
    s16 base = 10;
    s16 x = 280;
    s16 y;

    for (i = 0, y = 33; i < 2; i++) {
        switch (sweetSurprise_Odds[i]) {
            case 4:
                sweetSurprise_Sprites[base + i] = sweetSurprise_CreateSprite(0x66000A, 0, 800, x, y + i * 22);
                break;
            case 8:
                sweetSurprise_Sprites[base + i] = sweetSurprise_CreateSprite(0x660006, 0, 800, x, y + i * 22);
                break;
            case 16:
                sweetSurprise_Sprites[base + i] = sweetSurprise_CreateSprite(0x660007, 0, 800, x, y + i * 22);
                break;
            case 32:
                sweetSurprise_Sprites[base + i] = sweetSurprise_CreateSprite(0x660008, 0, 800, x, y + i * 22);
                break;
            case 64:
                sweetSurprise_Sprites[base + i] = sweetSurprise_CreateSprite(0x660009, 0, 800, x, y + i * 22);
                break;
        }
    }
}

// Creates the hidden marks on the two payouts.
void sweetSurprise_InitOddsMarks(void) {
    s32 spr = 15;

    sweetSurprise_Sprites[spr] = sweetSurprise_CreateSprite(0x660004, 0, 800, 257, 33);
    sweetSurprise_Sprites[spr + 1] = sweetSurprise_CreateSprite(0x660005, 0, 800, 257, 55);
    espDispOff(sweetSurprise_Sprites[spr]);
    espDispOff(sweetSurprise_Sprites[spr + 1]);
    sweetSurprise_CursorShownF = 0;
}

// Creates the player's face used as the cursor.
void sweetSurprise_InitFaceCursor(void) {
    s32 chr = GwPlayer[sweetSurprise_Game.player].chr;
    s32 faces[] = { 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17 };
    s32 spr = 20;

    sweetSurprise_Sprites[spr] = sweetSurprise_CreateSprite(faces[chr] | 0x210000, 0, 700, 0, 0);
    espDispOff(sweetSurprise_Sprites[spr]);
    sweetSurprise_ChoosingF = 0;
}

// Creates both cakes above the screen.
void sweetSurprise_InitCakes(void) {
    Vec2f pos;
    void *data;
    s16 anim;
    s16 i;
    s16 base = 25;

    for (i = 0; i < 2; i++) {
        data = DataRead(0x66000B);
        anim = HuSprResRead(data);
        DataClose(data);
        sweetSurprise_Sprites[base + i] = HuSprGrpCreate(1, 0);
        HuSprResSet(sweetSurprise_Sprites[base + i], 0, anim, 0);
        HuSprPriSet(sweetSurprise_Sprites[base + i], 0, 100);
        if (i == 0) {
            HuSprAttrReset(sweetSurprise_Sprites[base + i], 0, 0xFFFF);
            HuSprAttrSet(sweetSurprise_Sprites[base + i], 0, 0);
            pos = sweetSurprise_GetScreenPos(-80.0f, 600.0f, -400.0f);
            HuSprPosSet(sweetSurprise_Sprites[base + i], 0, pos.x, pos.y);
        } else if (i == 1) {
            HuSprAttrReset(sweetSurprise_Sprites[base + i], 0, 0xFFFF);
            HuSprAttrSet(sweetSurprise_Sprites[base + i], 0, 1);
            pos = sweetSurprise_GetScreenPos(80.0f, 600.0f, -400.0f);
            HuSprPosSet(sweetSurprise_Sprites[base + i], 0, pos.x, pos.y);
        }
        sweetSurprise_BiteCounts[i] = 0;
    }
}

// Creates the player's coin count.
void sweetSurprise_InitCoinDisplay(void) {
    s32 i = 30;

    sweetSurprise_Sprites[i] = sweetSurprise_CreateSprite(0x21001A, 0, 600, i, 22);
    sweetSurprise_Sprites[31] = sweetSurprise_CreateSprite(0x21001B, 0, 600, 42, 22);
    sweetSurprise_Sprites[32] = sweetSurprise_CreateSprite(0x31, 0, 600, 54, 22);
    sweetSurprise_Sprites[33] = sweetSurprise_CreateSprite(0x31, 0, 600, 66, 22);
    sweetSurprise_Sprites[34] = sweetSurprise_CreateSprite(0x31, 0, 600, 78, 22);
}

// Updates all sprites each frame.
void sweetSurprise_UpdateSprites(void) {
    sweetSurprise_AnimateBackground();
    sweetSurprise_UpdateOddsMark();
    sweetSurprise_UpdateFaceCursor();
    sweetSurprise_UpdateCakes();
    sweetSurprise_UpdateCoinDisplay();
}

// Steps through the background frames.
void sweetSurprise_AnimateBackground(void) {
    s16 spr = 0;

    if (sweetSurprise_BackTimer++ >= 5) {
        sweetSurprise_BackTimer = 0;
        switch (sweetSurprise_BackFrame) {
            case 0:
                espDispOn(sweetSurprise_Sprites[spr + 1]);
                espDispOff(sweetSurprise_Sprites[spr + 2]);
                sweetSurprise_BackFrame++;
                break;
            case 1:
                espDispOff(sweetSurprise_Sprites[spr + 1]);
                espDispOn(sweetSurprise_Sprites[spr + 2]);
                sweetSurprise_BackFrame++;
                break;
            case 2:
                espDispOff(sweetSurprise_Sprites[spr + 1]);
                espDispOff(sweetSurprise_Sprites[spr + 2]);
                sweetSurprise_BackFrame = 0;
                break;
        }
    }
}

// Shows and pulses the mark on the chosen payout.
void sweetSurprise_UpdateOddsMark(void) {
    s32 spr = 15;

    if (sweetSurprise_CursorShownF == 1) {
        switch (sweetSurprise_MarkStep) {
            case 0:
                sweetSurprise_MarkScale = 1.0f;
                sweetSurprise_UnusedMarkValue = 0;
                sweetSurprise_MarkStep++;
                break;
            case 1:
                espScaleSet(sweetSurprise_Sprites[spr + sweetSurprise_Choice], sweetSurprise_MarkScale, sweetSurprise_MarkScale);
                if (sweetSurprise_MarkScale < 1.5f) {
                    sweetSurprise_MarkScale += 0.1f;
                } else {
                    sweetSurprise_MarkStep++;
                }
                break;
            case 2:
                espScaleSet(sweetSurprise_Sprites[spr + sweetSurprise_Choice], sweetSurprise_MarkScale, sweetSurprise_MarkScale);
                if (sweetSurprise_MarkScale > 1.1f) {
                    sweetSurprise_MarkScale -= 0.1f;
                } else {
                    sweetSurprise_MarkStep--;
                }
                break;
        }
        if (sweetSurprise_ChoosingF == 0) {
            sweetSurprise_MarkScale = 1.5f;
            sweetSurprise_MarkStep += 2;
            espScaleSet(sweetSurprise_Sprites[spr + sweetSurprise_Choice], sweetSurprise_MarkScale, sweetSurprise_MarkScale);
        }
        if (sweetSurprise_MarkedChoice != sweetSurprise_Choice) {
            switch (sweetSurprise_Choice) {
                case 0:
                    espDispOn(sweetSurprise_Sprites[spr]);
                    espDispOff(sweetSurprise_Sprites[spr + 1]);
                    sweetSurprise_MarkStep = 0;
                    break;
                case 1:
                    espDispOff(sweetSurprise_Sprites[spr]);
                    espDispOn(sweetSurprise_Sprites[spr + 1]);
                    sweetSurprise_MarkStep = 0;
                    break;
            }
            espScaleSet(sweetSurprise_Sprites[spr], 1.0f, 1.0f);
            espScaleSet(sweetSurprise_Sprites[spr + 1], 1.0f, 1.0f);
            sweetSurprise_MarkedChoice = sweetSurprise_Choice;
        }
    }
}

// Grows, moves and shrinks the face cursor.
void sweetSurprise_UpdateFaceCursor(void) {
    s32 spr = 20;

    if (sweetSurprise_ChoosingF == 1) {
        switch (sweetSurprise_CursorStep) {
            case 0:
                espPosSet(sweetSurprise_Sprites[spr], sweetSurprise_CursorX[sweetSurprise_Choice][0], sweetSurprise_CursorY[sweetSurprise_Choice][0]);
                espScaleSet(sweetSurprise_Sprites[spr], 0.0f, 0.0f);
                espDispOn(sweetSurprise_Sprites[spr]);
                sweetSurprise_CursorShownF = 1;
                sweetSurprise_CursorStep++;
                break;
            case 1:
                sweetSurprise_CursorScale += 0.25f;
                espScaleSet(sweetSurprise_Sprites[spr], sweetSurprise_CursorScale, sweetSurprise_CursorScale);
                if (sweetSurprise_CursorScale >= 1.0f) {
                    sweetSurprise_CursorScale = 1.0f;
                    sweetSurprise_CursorStep++;
                }
                break;
            case 2:
                espPosSet(sweetSurprise_Sprites[spr], sweetSurprise_CursorX[sweetSurprise_Choice][0], sweetSurprise_CursorY[sweetSurprise_Choice][0]);
                break;
        }
    } else if (sweetSurprise_ChoosingF == 0) {
        switch (sweetSurprise_CursorStep) {
            case 2:
                espPosSet(sweetSurprise_Sprites[spr], sweetSurprise_CursorX[sweetSurprise_Choice][0], sweetSurprise_CursorY[sweetSurprise_Choice][0]);
                espScaleSet(sweetSurprise_Sprites[spr], 1.0f, 1.0f);
                sweetSurprise_CursorStep++;
                break;
            case 3:
                sweetSurprise_CursorScale -= 0.25f;
                espScaleSet(sweetSurprise_Sprites[spr], sweetSurprise_CursorScale, sweetSurprise_CursorScale);
                if (sweetSurprise_CursorScale <= 0.0f) {
                    sweetSurprise_CursorScale = 0.0f;
                    sweetSurprise_CursorStep++;
                }
                break;
            case 4:
                espDispOff(sweetSurprise_Sprites[spr]);
                sweetSurprise_CursorStep++;
                break;
        }
    }
}

// Shows how much of each cake is left and drops them in.
void sweetSurprise_UpdateCakes(void) {
    Vec2f pos;
    s16 i;
    s16 spr;

    for (i = 0, spr = 25; i < 2; i++) {
        if (sweetSurprise_BiteCounts[i] == 6) {
            HuSprAttrReset(sweetSurprise_Sprites[spr + i], 0, 0xFFFF);
            HuSprAttrSet(sweetSurprise_Sprites[spr + i], 0, 0x8000);
        } else {
            HuSprAttrReset(sweetSurprise_Sprites[spr + i], 0, 0x8000);
            HuSprAnmSet(sweetSurprise_Sprites[spr + i], 0, sweetSurprise_BiteCounts[i], 0);
            HuSprAnmModeSet(sweetSurprise_Sprites[spr + i], 0, 1);
        }
    }
    if (sweetSurprise_CakeDropF == 1) {
        switch (sweetSurprise_CakeDropStep) {
            case 0:
                sweetSurprise_CakeHeight = 600.0f;
                sweetSurprise_CakeDropTime = 0.0f;
                HuAudFXPlay(0x53C);
                sweetSurprise_CakeDropStep++;
                break;
            case 1:
                sweetSurprise_CakeHeight += sweetSurprise_CakeDropTime * sweetSurprise_CakeDropTime * -17.5f;
                if (sweetSurprise_CakeDropTime >= 1.47f) {
                    sweetSurprise_CakeDropTime = 1.47f;
                } else {
                    sweetSurprise_CakeDropTime += 0.22f;
                }
                if (sweetSurprise_CakeHeight <= 0.0f) {
                    sweetSurprise_CakeDropStep++;
                    sweetSurprise_CakeHeight = 0.0f;
                }
                break;
            case 2:
                sweetSurprise_CakeDropF = 0;
                break;
        }
        pos = sweetSurprise_GetScreenPos(-80.0f, sweetSurprise_CakeHeight, -400.0f);
        HuSprPosSet(sweetSurprise_Sprites[spr], 0, pos.x, pos.y);
        pos = sweetSurprise_GetScreenPos(80.0f, sweetSurprise_CakeHeight, -400.0f);
        HuSprPosSet(sweetSurprise_Sprites[spr + 1], 0, pos.x, pos.y);
    }
}

// Shows the coin count without leading zeros.
void sweetSurprise_UpdateCoinDisplay(void) {
    s32 spr = 30;
    s16 x = 54;
    s16 y = 22;
    s16 digit;

    if (sweetSurprise_Game.startCoins >= 999) {
        sweetSurprise_Game.startCoins = 999;
    } else if (sweetSurprise_Game.startCoins <= 0) {
        sweetSurprise_Game.startCoins = 0;
    }
    digit = sweetSurprise_Game.startCoins / 100;
    if (digit == 0) {
        espDispOff(sweetSurprise_Sprites[spr + 2]);
    } else {
        espImageSet(sweetSurprise_Sprites[spr + 2], digit);
        espPosSet(sweetSurprise_Sprites[spr + 2], x, y);
        espDispOn(sweetSurprise_Sprites[spr + 2]);
        x += 12;
    }
    digit = sweetSurprise_Game.startCoins % 100 / 10;
    if (digit == 0 && (s16)(sweetSurprise_Game.startCoins / 100) == 0) {
        espDispOff(sweetSurprise_Sprites[spr + 3]);
    } else {
        espImageSet(sweetSurprise_Sprites[spr + 3], digit);
        espPosSet(sweetSurprise_Sprites[spr + 3], x, y);
        espDispOn(sweetSurprise_Sprites[spr + 3]);
        x += 12;
    }
    espImageSet(sweetSurprise_Sprites[spr + 4], sweetSurprise_Game.startCoins % 10);
    espPosSet(sweetSurprise_Sprites[spr + 4], x, y);
    espDispOn(sweetSurprise_Sprites[spr + 4]);
}

// Loads the hidden face model of the player.
void sweetSurprise_InitFaceMarker(omObjData *obj) {
    s32 models[8] = { 0x21001C, 0x21001D, 0x21001E, 0x21001F, 0x210020, 0x210021, 0x210022, 0x210023 };

    obj->model[0] = ModelRead3(models[sweetSurprise_PlayerChr], 0x2A9);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    omSetRot(obj, 90.0f, 0.0f, 0.0f);
    omSetSca(obj, 2.0f, 2.0f, 2.0f);
    Hu3DModelCameraSet(obj->model[0], 0);
    sweetSurprise_FaceDropF = 0;
    obj->func = sweetSurprise_UpdateFaceMarker;
}

// Drops the face onto the chosen side and spins it.
void sweetSurprise_UpdateFaceMarker(omObjData *obj) {
    s32 state;

    if (sweetSurprise_FaceDropF == 1) {
        state = sweetSurprise_FaceDropStep;
        if (state == 0) {
            Hu3DModelCameraSet(obj->model[0], 1);
            obj->trans.x = sweetSurprise_FaceSpots[sweetSurprise_Choice].x;
            obj->trans.y = 600.0f;
            obj->trans.z = sweetSurprise_FaceSpots[sweetSurprise_Choice].z;
            obj->rot.y = 0.0f;
            sweetSurprise_FaceDropTime = 0.0f;
            sweetSurprise_FaceDropStep++;
        } else {
            if (state >= 0) {
                if (state < 4) {
                    if (sweetSurprise_FaceDropStep == 1 || sweetSurprise_FaceDropStep == 2) {
                        obj->trans.y += sweetSurprise_FaceDropTime * sweetSurprise_FaceDropTime * (sweetSurprise_FaceDropTime >= 0.0f ? -17.5f : 17.5f);
                    } else {
                        obj->trans.y += sweetSurprise_FaceDropTime * sweetSurprise_FaceDropTime * (sweetSurprise_FaceDropTime >= 0.0f ? -8.75f : 8.75f);
                    }
                    if (sweetSurprise_FaceDropTime < 1.7f) {
                        sweetSurprise_FaceDropTime += 0.11f;
                    } else {
                        sweetSurprise_FaceDropTime = 1.7f;
                    }
                    if (obj->trans.y < sweetSurprise_FaceSpots[sweetSurprise_Choice].y && sweetSurprise_FaceDropTime >= 0.0f) {
                        obj->trans.y = sweetSurprise_FaceSpots[sweetSurprise_Choice].y;
                        if (sweetSurprise_FaceDropStep != 3) {
                            sweetSurprise_FaceDropTime = -1.47f;
                        } else {
                            sweetSurprise_FaceDropTime = 0.0f;
                        }
                        sweetSurprise_FaceDropStep++;
                    }
                }
            }
        }
        obj->rot.y += 10.0f;
    }
}

// Loads Game Guy and the model in their hand.
void sweetSurprise_InitGameGuy(omObjData *obj) {
    s16 i = 0;
    s32 attr = 0x2A9;
    s32 models[3] = { 0xA0063, 0xA0064, 9 };
    s32 motions[5] = { 0xA0065, 0xA006E, 0xA006C, 0xA006F, 0xA0071 };

    for (; i < 3; i++) {
        obj->model[i] = ModelRead3(models[i], attr);
    }
    omSetTra(obj, 0.0f, 0.0f, 200.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelRotSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[2], 1.0f, 1.0f, 1.0f);
    for (i = 0; i < 5; i++) {
        MotionRead(obj, i, motions[i]);
    }
    sweetSurprise_GameGuyMotion = 0;
    Hu3DModelCameraSet(obj->model[1], 0);
    Hu3DModelObjReplace(obj->model[1], "c203n30-r_hand", obj->model[0], "c203_000_new-r_hand");
    sweetSurprise_GameGuyJumpF = 0;
    obj->func = sweetSurprise_UpdateGameGuy;
}

// Changes Game Guy's motion and does the jump back.
void sweetSurprise_UpdateGameGuy(omObjData *obj) {
    if (sweetSurprise_GameGuyShownMotion != sweetSurprise_GameGuyMotion) {
        switch (sweetSurprise_GameGuyMotion) {
            case 0:
            case 2:
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[sweetSurprise_GameGuyMotion]].motionNo, 0, 30, 2);
                break;
            case 1:
            case 3:
            case 4:
                Hu3DMotionCopy(obj->model[0], obj->motion[sweetSurprise_GameGuyMotion]);
                break;
        }
        sweetSurprise_GameGuyShownMotion = sweetSurprise_GameGuyMotion;
    }
    if (sweetSurprise_GameGuyJumpF == 1) {
        switch (sweetSurprise_GameGuyJumpStep) {
            case 0:
                sweetSurprise_GameGuyMotion = 1;
                sweetSurprise_GameGuyJumpTime = -1.47f;
                sweetSurprise_GameGuyJumpTimer = 0;
                obj->trans.y = 0.0f;
                obj->trans.z = 200.0f;
                sweetSurprise_GameGuyJumpStep++;
                break;
            case 1:
                if (sweetSurprise_GameGuyJumpTimer++ >= 25) {
                    sweetSurprise_GameGuyJumpStep++;
                }
                break;
            case 2:
                obj->trans.y += sweetSurprise_GameGuyJumpTime * sweetSurprise_GameGuyJumpTime * (sweetSurprise_GameGuyJumpTime >= 0.0f ? -35.0f : 35.0f);
                if (obj->trans.y <= 0.0f && sweetSurprise_GameGuyJumpTime >= 0.0f) {
                    sweetSurprise_GameGuyJumpStep++;
                    obj->trans.y = 0.0f;
                }
                if (sweetSurprise_GameGuyJumpTime >= 1.47f) {
                    sweetSurprise_GameGuyJumpTime = 1.47f;
                } else {
                    sweetSurprise_GameGuyJumpTime += 0.11f;
                }
                obj->trans.z -= 22.5f;
                break;
            case 3:
                sweetSurprise_GameGuyMotion = 0;
                sweetSurprise_GameGuyJumpF = 0;
                break;
        }
    }
    sweetSurprise_GameGuyShadowScale = 1.0f - obj->trans.y * 0.001f;
    Hu3DModelPosSet(obj->model[2], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[2], sweetSurprise_GameGuyShadowScale, sweetSurprise_GameGuyShadowScale, sweetSurprise_GameGuyShadowScale);
}

// Loads the left Chomp and its chain.
void sweetSurprise_InitLeftChomp(omObjData *obj) {
    s16 i = 0;
    s32 attr = 0x2A9;
    s32 models[3] = { 0xA00D9, 9, 0xA00E4 };
    SweetSurpriseFiles4 motions = sweetSurprise_ChompMotions;
    void *data;
    s16 anim;

    sweetSurprise_ChompModel = obj->model[0] = ModelRead3(models[0], attr);
    obj->model[1] = ModelRead3(models[1], attr);
    omSetTra(obj, -210.0f, 0.0f, -50.0f);
    omSetRot(obj, 0.0f, 90.0f, 0.0f);
    omSetSca(obj, 0.6f, 0.6f, 0.6f);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 1.0f, 2.0f);
    for (; i < 4; i++) {
        MotionRead(obj, i, motions.v[i]);
    }
    sweetSurprise_LeftMotion = 0;
    data = DataRead(0xA00E5);
    anim = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, sweetSurprise_ChompTextureName);
    DataClose(data);
    Hu3DModelRemakeStatic(obj->model[0]);
    HmfAnimBankSet(anim, 0);
    HmfAnimFlagSet(anim, 1, 0);
    for (i = 0; i < 4; i++) {
        obj->model[i + 2] = ModelRead3(models[2], attr);
        Hu3DModelRotSet(obj->model[i + 2], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[i + 2], 0.5f, 0.5f, 0.5f);
    }
    Hu3DModelPosSet(obj->model[2], -350.0f, 0.0f, -150.0f);
    Hu3DModelPosSet(obj->model[3], -320.0f, 0.0f, -149.0f);
    Hu3DModelPosSet(obj->model[4], -290.0f, 0.0f, -148.0f);
    Hu3DModelPosSet(obj->model[5], -290.0f, 0.0f, -147.0f);
    obj->func = sweetSurprise_UpdateLeftChomp;
}

// The left Chomp: eating, chain, lunge and turning.
void sweetSurprise_UpdateLeftChomp(omObjData *obj) {
    f32 spacing;
    f32 angle;
    f32 amp;

    if (sweetSurprise_LeftShownMotion != sweetSurprise_LeftMotion) {
        if (sweetSurprise_LeftMotion < 4) {
            if (sweetSurprise_LeftMotion >= 0) {
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[sweetSurprise_LeftMotion]].motionNo, 0, 30, 2);
            }
        }
        sweetSurprise_LeftShownMotion = sweetSurprise_LeftMotion;
    }
    if (sweetSurprise_LeftMove == 0) {
        if (sweetSurprise_LeftMotion == 2 || sweetSurprise_LeftMotion == 3) {
            if (obj->trans.x < -190.0f) {
                obj->trans.x += 5.0f;
            } else {
                sweetSurprise_LeftSway += sweetSurprise_LeftSwayStep;
                if (sweetSurprise_LeftSway <= -20.0f || sweetSurprise_LeftSway >= 20.0f) {
                    sweetSurprise_LeftSwayStep = -sweetSurprise_LeftSwayStep;
                }
                obj->rot.y = sweetSurprise_LeftSway + 90.0f;
                if (sweetSurprise_LeftSway > 0.0f) {
                    obj->trans.x = sweetSurprise_LeftSway / 2.0f + -190.0f;
                } else {
                    obj->trans.x = -190.0f - sweetSurprise_LeftSway / 2.0f;
                }
            }
        }
        if (sweetSurprise_LeftMotion == 2) {
            if (HmfModelData[obj->model[0]].motionTime == 4.0f) {
                HuAudFXPlay(0x53A);
            }
        } else if (sweetSurprise_LeftMotion == 3) {
            if (HmfModelData[obj->model[0]].motionTime == 8.0f) {
                HuAudFXPlay(0x53A);
            }
        }
    }
    sweetSurprise_LeftShadowScale = 2.0f - obj->trans.y * 0.002f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], sweetSurprise_LeftShadowScale, sweetSurprise_LeftShadowScale, sweetSurprise_LeftShadowScale);
    spacing = ((obj->trans.x - 90.0f) - HmfModelData[obj->model[2]].pos.x) / 3.0f;
    HmfModelData[obj->model[3]].pos.x = spacing + HmfModelData[obj->model[2]].pos.x;
    HmfModelData[obj->model[4]].pos.x = spacing + HmfModelData[obj->model[3]].pos.x;
    HmfModelData[obj->model[5]].pos.x = spacing + HmfModelData[obj->model[4]].pos.x;
    if (sweetSurprise_LeftChainBob >= 4) {
        sweetSurprise_LeftChainBobStep = -1;
    } else if (sweetSurprise_LeftChainBob < -3) {
        sweetSurprise_LeftChainBobStep = 1;
    }
    sweetSurprise_LeftChainBob += sweetSurprise_LeftChainBobStep;
    amp = 10.0f;
    angle = spacing * 3.0f * 0.45f;
    HmfModelData[obj->model[3]].pos.y = sindf(sindf(angle) * 30.0f) * amp + sweetSurprise_LeftChainBob;
    HmfModelData[obj->model[4]].pos.y = sindf(sindf(angle) * 60.0f) * 20.0f - sweetSurprise_LeftChainBob;
    HmfModelData[obj->model[5]].pos.y = sindf(sindf(angle) * 90.0f) * 30.0f + sweetSurprise_LeftChainBob;
    if (sweetSurprise_LeftMove == 1) {
        switch (sweetSurprise_LeftLungeStep) {
            case 0:
                sweetSurprise_LeftLungeTimer = 0;
                sweetSurprise_LeftLungeX = obj->trans.x;
                sweetSurprise_LeftLungeStep++;
                break;
            case 1:
                obj->trans.x = sindf(sweetSurprise_LeftLungeTimer++ * 4.5f) * 100.0f + sweetSurprise_LeftLungeX;
                if (sweetSurprise_LeftLungeTimer >= 21) {
                    sweetSurprise_LeftLungeTimer = 0;
                    sweetSurprise_LeftLungeStep++;
                }
                break;
            case 2:
                obj->rot.y = 90.0f - sindf(sweetSurprise_LeftLungeTimer++ * 9.0f) * 90.0f;
                if (obj->rot.y <= 0.0f || sweetSurprise_LeftLungeTimer >= 11) {
                    sweetSurprise_LeftLungeStep++;
                }
                break;
            case 3:
                HuAudFXPlay(0x53E);
                sweetSurprise_LeftMotion = 2;
                sweetSurprise_LeftLungeStep++;
                break;
        }
    }
    if (sweetSurprise_LeftMove == 3) {
        if (obj->rot.y == 90.0f) {
            sweetSurprise_LeftMove = 0;
        } else if (obj->rot.y > 90.0f) {
            obj->rot.y -= 1.0f;
            if (obj->rot.y <= 90.0f) {
                obj->rot.y = 90.0f;
                sweetSurprise_LeftMove = 0;
            }
        } else if (obj->rot.y < 90.0f) {
            obj->rot.y += 1.0f;
            if (obj->rot.y >= 90.0f) {
                obj->rot.y = 90.0f;
                sweetSurprise_LeftMove = 0;
            }
        }
    }
}

// Loads the smaller right Chomp and its chain.
void sweetSurprise_InitRightChomp(omObjData *obj) {
    s16 i = 0;
    SweetSurpriseFiles4 models = sweetSurprise_RightChompFiles;
    SweetSurpriseFiles4 motions = sweetSurprise_ChompMotions;
    void *data;
    s16 anim;
    s32 attr;

    attr = 0x2A9;
    obj->model[0] = Hu3DModelLink(sweetSurprise_ChompModel);
    obj->model[1] = ModelRead3(models.v[1], attr);
    omSetTra(obj, 195.0f, 0.0f, -100.0f);
    omSetRot(obj, 0.0f, 270.0f, 0.0f);
    omSetSca(obj, 0.3f, 0.3f, 0.3f);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
    for (; i < 4; i++) {
        MotionRead(obj, i, motions.v[i]);
    }
    sweetSurprise_RightMotion = 0;
    data = DataRead(0xA00E5);
    anim = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, sweetSurprise_ChompTextureName);
    DataClose(data);
    Hu3DModelRemakeStatic(obj->model[0]);
    HmfAnimBankSet(anim, 0);
    HmfAnimFlagSet(anim, 1, 0);
    for (i = 0; i < 4; i++) {
        obj->model[i + 2] = ModelRead3(models.v[2], attr);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelRotSet(obj->model[i + 2], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[i + 2], 0.3f, 0.3f, 0.3f);
    }
    Hu3DModelPosSet(obj->model[2], 350.0f, 0.0f, -150.0f);
    Hu3DModelPosSet(obj->model[3], 320.0f, 0.0f, -150.0f);
    Hu3DModelPosSet(obj->model[4], 290.0f, 0.0f, -150.0f);
    Hu3DModelPosSet(obj->model[5], 280.0f, 70.0f, -150.0f);
    obj->func = sweetSurprise_UpdateRightChomp;
}

// The right Chomp: eating, chain, lunge and turning.
void sweetSurprise_UpdateRightChomp(omObjData *obj) {
    f32 d;

    if (sweetSurprise_RightShownMotion != sweetSurprise_RightMotion) {
        if (sweetSurprise_RightMotion < 4) {
            if (sweetSurprise_RightMotion >= 0) {
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[sweetSurprise_RightMotion]].motionNo, 0, 30, 2);
            }
        }
        sweetSurprise_RightShownMotion = sweetSurprise_RightMotion;
    }
    if (sweetSurprise_RightMove == 0) {
        if (sweetSurprise_RightMotion == 2 || sweetSurprise_RightMotion == 3) {
            if (obj->trans.x > 175.0f) {
                obj->trans.x -= 5.0f;
            } else {
                sweetSurprise_RightSway += sweetSurprise_RightSwayStep;
                if (sweetSurprise_RightSway <= -20.0f || sweetSurprise_RightSway >= 20.0f) {
                    sweetSurprise_RightSwayStep = -sweetSurprise_RightSwayStep;
                }
                obj->rot.y = sweetSurprise_RightSway + 270.0f;
                if (sweetSurprise_RightSway > 0.0f) {
                    obj->trans.x = 175.0f - sweetSurprise_RightSway / 2.0f;
                } else {
                    obj->trans.x = sweetSurprise_RightSway / 2.0f + 175.0f;
                }
            }
        }
        if (sweetSurprise_RightMotion == 2) {
            if (HmfModelData[obj->model[0]].motionTime == 4.0f) {
                HuAudFXPlay(0x53B);
            }
        } else if (sweetSurprise_RightMotion == 3) {
            if (HmfModelData[obj->model[0]].motionTime == 8.0f) {
                HuAudFXPlay(0x53B);
            }
        }
    }
    sweetSurprise_RightShadowScale = 1.0f - obj->trans.y * 0.001f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], sweetSurprise_RightShadowScale, sweetSurprise_RightShadowScale, sweetSurprise_RightShadowScale);
    sweetSurprise_RightChainSpacing = (obj->trans.x + 60.0f - HmfModelData[obj->model[2]].pos.x) / 3.0f;
    HmfModelData[obj->model[3]].pos.x = HmfModelData[obj->model[2]].pos.x + sweetSurprise_RightChainSpacing;
    HmfModelData[obj->model[4]].pos.x = HmfModelData[obj->model[3]].pos.x + sweetSurprise_RightChainSpacing;
    HmfModelData[obj->model[5]].pos.x = HmfModelData[obj->model[4]].pos.x + sweetSurprise_RightChainSpacing;
    if (sweetSurprise_RightChainBob >= 2) {
        sweetSurprise_RightChainBobStep = -1;
    } else if (sweetSurprise_RightChainBob < -1) {
        sweetSurprise_RightChainBobStep = 1;
    }
    sweetSurprise_RightChainBob += sweetSurprise_RightChainBobStep;
    sweetSurprise_RightChainWave = 6.6666665f;
    HmfModelData[obj->model[3]].pos.y = sindf(sindf(sweetSurprise_RightChainSpacing * 3.0f * -0.225f) * 30.0f) * sweetSurprise_RightChainWave + sweetSurprise_RightChainBob;
    HmfModelData[obj->model[4]].pos.y = 2.0f * sweetSurprise_RightChainWave * sindf(sindf(sweetSurprise_RightChainSpacing * 3.0f * -0.225f) * 60.0f) - sweetSurprise_RightChainBob;
    HmfModelData[obj->model[5]].pos.y = sweetSurprise_RightChainWave * 3.0f * sindf(sindf(sweetSurprise_RightChainSpacing * 3.0f * -0.225f) * 90.0f) + sweetSurprise_RightChainBob;
    if (sweetSurprise_RightMove == 1) {
        switch (sweetSurprise_RightLungeStep) {
            case 0:
                sweetSurprise_RightLungeTimer = 0;
                sweetSurprise_RightLungeX = obj->trans.x;
                sweetSurprise_RightLungeStep++;
                break;
            case 1:
                obj->trans.x = sweetSurprise_RightLungeX - sindf(sweetSurprise_RightLungeTimer++ * 4.5f) * 100.0f;
                if (sweetSurprise_RightLungeTimer >= 21) {
                    sweetSurprise_RightLungeTimer = 0;
                    sweetSurprise_RightLungeStep++;
                }
                break;
            case 2:
                obj->rot.y = sindf(sweetSurprise_RightLungeTimer++ * 9.0f) * 90.0f + 270.0f;
                if (obj->rot.y >= 360.0f || sweetSurprise_RightLungeTimer >= 11) {
                    sweetSurprise_RightLungeStep++;
                }
                break;
            case 3:
                HuAudFXPlay(0x53F);
                sweetSurprise_RightMotion = 2;
                sweetSurprise_RightLungeStep++;
                break;
        }
    }
    if (sweetSurprise_RightMove == 3) {
        if (obj->rot.y == 270.0f) {
            sweetSurprise_RightMove = 0;
        } else if (obj->rot.y > 270.0f) {
            obj->rot.y -= 1.0f;
            if (obj->rot.y <= 270.0f) {
                obj->rot.y = 270.0f;
                sweetSurprise_RightMove = 0;
            }
        } else if (obj->rot.y < 270.0f) {
            obj->rot.y += 1.0f;
            if (obj->rot.y >= 270.0f) {
                obj->rot.y = 270.0f;
                sweetSurprise_RightMove = 0;
            }
        }
    }
}

// Loads the gong that pops up at the back.
void sweetSurprise_InitGong(omObjData *obj) {
    s16 i = 0;
    s32 attr = 0x2A9;
    s32 models[2] = { 0x66000D, 9 };

    for (; i < 2; i++) {
        obj->model[i] = ModelRead3(models[i], attr);
    }
    omSetTra(obj, 125.0f, 200.0f, -430.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
    omAddObj(100, 10, 10, -1, sweetSurprise_InitGongEffect);
    Hu3DModelCameraSet(obj->model[0], 0);
    Hu3DModelCameraSet(obj->model[1], 0);
    sweetSurprise_GongPulseF = 0;
    obj->func = sweetSurprise_UpdateGong;
}

// Loads the effect next to the gong.
void sweetSurprise_InitGongEffect(omObjData *obj) {
    obj->model[0] = ModelRead3(0xB0006, 0x2A9);
    omSetTra(obj, 125.0f, 125.0f, -400.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 2.0f, 2.0f, 2.0f);
    MotionRead(obj, 0, 0xB0006);
    obj->func = sweetSurprise_UpdateGongEffect;
    sweetSurprise_GongEffectF = 0;
}

// Pops the gong up and flickers it.
void sweetSurprise_UpdateGong(omObjData *obj) {
    f32 shadow;

    if (sweetSurprise_GongPulseF == 1) {
        obj->scale.x = obj->scale.y = obj->scale.z = sweetSurprise_GongScale = 1.5f;
        sweetSurprise_GongFlickerCount = 0;
        sweetSurprise_GongPulseF = 0;
    }
    if (sweetSurprise_GameGuyJumpF == 1) {
        switch (sweetSurprise_GongStep) {
            case 0:
                HuAudFXPlay(0x53D);
                obj->scale.x = obj->scale.y = obj->scale.z = 0.0f;
                Hu3DModelCameraSet(obj->model[0], 1);
                Hu3DModelCameraSet(obj->model[1], 1);
                sweetSurprise_GongStep++;
                break;
            case 1:
                if (obj->scale.x < 2.0f) {
                    obj->scale.x = obj->scale.y = obj->scale.z = obj->scale.z + 1.0f;
                } else {
                    sweetSurprise_GongStep++;
                }
                break;
            case 2:
                if (obj->scale.x > 1.0f) {
                    obj->scale.x = obj->scale.y = obj->scale.z = obj->scale.z - 0.5f;
                } else {
                    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
                    sweetSurprise_GongStep++;
                }
                break;
        }
    } else if (sweetSurprise_GongScale > 1.0f) {
        if (!(sweetSurprise_GongFlickerCount++ & 1)) {
            obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        } else {
            obj->scale.x = obj->scale.y = obj->scale.z = sweetSurprise_GongScale = sweetSurprise_GongScale - 0.05f;
        }
    } else {
        obj->scale.x = obj->scale.y = obj->scale.z = sweetSurprise_GongScale = 1.0f;
    }
    shadow = 1.0f - obj->trans.y * 0.001f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], shadow, shadow, shadow);
}

// Restarts the effect when asked.
void sweetSurprise_UpdateGongEffect(omObjData *obj) {
    if (sweetSurprise_GongEffectF == 1) {
        Hu3DMotionCopy(obj->model[0], obj->motion[0]);
        sweetSurprise_GongEffectF = 0;
    }
}

// Creates both bite effect objects.
void sweetSurprise_CreateBiteEffects(omObjData *obj) {
    omAddObj(200, 10, 10, -1, sweetSurprise_InitLeftBiteEffect);
    omAddObj(300, 10, 10, -1, sweetSurprise_InitRightBiteEffect);
    obj->func = NULL;
}

// Loads the left bite effect.
void sweetSurprise_InitLeftBiteEffect(omObjData *obj) {
    obj->model[0] = ModelRead3(0x66000E, 0x2A9);
    omSetTra(obj, -80.0f, 0.0f, -400.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 2.0f, 2.0f, 2.0f);
    MotionRead(obj, 0, 0x66000E);
    obj->func = sweetSurprise_UpdateLeftBiteEffect;
    sweetSurprise_LeftBiteF = 0;
}

// Loads the right bite effect.
void sweetSurprise_InitRightBiteEffect(omObjData *obj) {
    obj->model[0] = ModelRead3(0x66000E, 0x2A9);
    omSetTra(obj, 80.0f, 0.0f, -400.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 2.0f, 2.0f, 2.0f);
    MotionRead(obj, 0, 0x66000E);
    obj->func = sweetSurprise_UpdateRightBiteEffect;
    sweetSurprise_RightBiteF = 0;
}

// Plays the left bite effect, sometimes larger.
void sweetSurprise_UpdateLeftBiteEffect(omObjData *obj) {
    if (sweetSurprise_LeftBiteF == 1) {
        if (sweetSurprise_Random(3.0f) == 0) {
            obj->scale.x = obj->scale.y = obj->scale.z = 1.5f;
        } else {
            obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        }
        Hu3DMotionCopy(obj->model[0], obj->motion[0]);
        sweetSurprise_LeftBiteF = 0;
    }
}

// Plays the right bite effect, sometimes larger.
void sweetSurprise_UpdateRightBiteEffect(omObjData *obj) {
    if (sweetSurprise_RightBiteF == 1) {
        if (sweetSurprise_Random(3.0f) == 0) {
            obj->scale.x = obj->scale.y = obj->scale.z = 1.25f;
        } else {
            obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        }
        Hu3DMotionCopy(obj->model[0], obj->motion[0]);
        sweetSurprise_RightBiteF = 0;
    }
}

// Creates a sprite at a position.
s16 sweetSurprise_CreateSprite(s32 file, s32 attr, u16 prio, s16 x, s16 y) {
    s16 id = InitEspriteSlot(espFileLoad(file), 0, 0);

    espAttrSet(id, attr | 8);
    espPriSet(id, prio);
    espPosSet(id, x, y);
    return id;
}

// Opens a message window.
s16 sweetSurprise_OpenWindow(s16 x, s16 y, s16 rows) {
    s16 window;

    window = HuWinStyledCreate((s32)x, (s32)y, (s32)rows);
    HuWinAttrChange(window, 2, 2);
    HuWinStyledPriSet(window, 1);
    HuWinMesSpeedSet(window, 0);
    HuWinMesClear(window);
    return window;
}

// Waits for the message to be read. A COM presses by itself.
void sweetSurprise_WaitWindow(s16 window, s16 port, s16 comF) {
    s16 i;

    HuWinComKeyReset();
    while (TRUE) {
        if (HuWinStatGet(window) == 0) {
            break;
        }
        switch (comF) {
            case 0:
                if (HuPadBtnDown[port] & 0x8000) {
                    HuWinComKeyGet(-0x8000, -0x8000, -0x8000, -0x8000);
                }
                break;
            case 1:
                for (i = 0; i < 10; i++) {
                    HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, sweetSurprise_TextSpeeds[sweetSurprise_ComTextSpeed]);
                }
                while (TRUE) {
                    if (HuWinStatGet(window) == 0) {
                        break;
                    }
                    HuPrcVSleep();
                }
                break;
        }
        HuPrcVSleep();
    }
    HuWinComKeyReset();
}

// Lets the player or COM answer a window's choice.
s16 sweetSurprise_AskChoice(s16 window, s16 port, s16 comF, s16 comMoves) {
    SweetSurpriseShorts4 inputs = sweetSurprise_ChoiceInputs;
    SweetSurpriseShorts4 padBits = sweetSurprise_ChoicePadBits;
    s16 i;

    switch (comF) {
        case 0:
            inputs.v[port] = -1;
            HuWinAttrChange(window, 2, 0);
            HuWinPadMaskSet(window, padBits.v[port]);
            HuWinComKeyGet(inputs.v[0], inputs.v[1], inputs.v[2], inputs.v[3]);
            break;
        case 1:
            for (i = 0; i < comMoves; i++) {
                HuWinComKeyWait(0x400, 0x400, 0x400, 0x400, sweetSurprise_TextSpeeds[sweetSurprise_ComTextSpeed]);
            }
            HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, sweetSurprise_TextSpeeds[sweetSurprise_ComTextSpeed]);
            break;
    }
    return HuWinChoiceWait(window, 0, 1);
}

// Closes a message window.
void sweetSurprise_CloseWindow(s16 window) {
    HuWinMesClear(window);
    HuWinStyledClose(window, 1);
    HuWinStyledKill(window);
}

// Screen position of a point in the world.
Vec2f sweetSurprise_GetScreenPos(f32 x, f32 y, f32 z) {
    Vec pos;
    Vec2f screen;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    Hu3DCam3DToScreen(0, &pos, &screen);
    return screen;
}

const SweetSurpriseFiles4 sweetSurprise_ChompMotions = { { 0xA00DA, 0xA00DE, 0xA00E1, 0xA00E2 } };

const char sweetSurprise_ChompTextureName[] = "c165n_4_DEF";

const SweetSurpriseFiles4 sweetSurprise_RightChompFiles = { { 0xA00D9, 9, 0xA00E4, 0 } };

const SweetSurpriseShorts4 sweetSurprise_ChoiceInputs = { { 0, 0, 0, 0 } };

const SweetSurpriseShorts4 sweetSurprise_ChoicePadBits = { { 1, 2, 4, 8 } };
const SweetSurpriseShorts4 sweetSurprise_UnusedShorts = { { 0, 0, 0, 0 } };
const u32 sweetSurprise_UnusedWord[] = { 0 };
