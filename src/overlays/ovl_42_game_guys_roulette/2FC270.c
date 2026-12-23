#include "common.h"
#include "gameGuysRoulette.h"

// The definition takes s16, but this file was built with s32 arguments.
void gameGuysRoulette_InitSpots(s32, s32);

// Overlay entry.
void gameGuysRoulette_OverlayMain(void) {
    gameGuysRoulette_Init();
}

// Random whole number from 0 up to but not including range.
s32 gameGuysRoulette_RandomBelow(f32 range) { // 800EEF80 in party mode
    // rand8 returns an unsigned byte
    u8 randomByte1 = rand8();
    u8 randomByte2 = rand8();
    s32 shiftedByte1 = (randomByte1 << 8);

    // Normalize the 16-bit number to the range [0, 1), then multiply by range
    s32 scaledRandom = ((randomByte2 | shiftedByte1) / 65536.0f) * range;

    return scaledRandom;
}

// Sets up the lights.
void gameGuysRoulette_InitLights(void) {
    HmfLightColorSet(0, 0xFFU, 0xFFU, 0xFFU);
    HmfLightColorSet(1, 0xFFU, 0xFFU, 0xFFU);
    HmfLightDirSet(1, 0.0f, 0.0f, 95.0f);
}

// Sets up the camera.
void gameGuysRoulette_InitCamera(void) {
    s16 camera;
    u8 cameraNo;

    omSetStatBit(omAddObj(0x7FDA, 0U, 0U, -1, omOutView), 0xA0U);
    omCameraInit(1U);
    camera = omCameraViewAdd();
    cameraNo = camera & 0xFF;
    ScissorSet(cameraNo, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cameraNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(camera, 19.03f, 80.0f, 8000.0f);
    CZoom = 1498.69f;
    CRot.x = 334.75f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 10.82f;
    Center.z = -505.55f;
}

// Creates the message window.
void gameGuysRoulette_InitWindow(void) {
    HuWinInit();
    gameGuysRoulette_Window = HuWinStyledCreate(0x82, 0x6E, 9);
    HuWinAttrChange(gameGuysRoulette_Window, 2, 2);
    HuWinStyledPriSet(gameGuysRoulette_Window, 1);
    HuWinStyledClose(gameGuysRoulette_Window, 1);
}

// Sets up the object system and the two controller objects.
void gameGuysRoulette_Init(void) {
    Hu3DAnimInit(32);
    HmfSprInit(32);
    omInitObjMan(32, 32);
    omSysObjInit();
    gameGuysRoulette_InitLights();
    gameGuysRoulette_InitCamera();
    gameGuysRoulette_InitWindow();
    omAddObj(1000, 0, 0, -1, gameGuysRoulette_CreateScene);
    omAddObj(2000, 0, 0, -1, gameGuysRoulette_CheckExit);
}

// Creates the objects, then starts the main sequence.
void gameGuysRoulette_CreateScene(omObjData *obj) {
    gameGuysRoulette_InitSpots(160, 86);
    gameGuysRoulette_InitPlayerInfo(&gameGuysRoulette_PlayerInfo);
    gameGuysRoulette_InitWheel();
    gameGuysRoulette_HudObj = omAddObj(0, 10, 10, -1, gameGuysRoulette_InitHud);
    gameGuysRoulette_DealerObj = omAddObj(1, 10, 10, -1, gameGuysRoulette_InitDealer);
    gameGuysRoulette_WheelObj = omAddObj(2, 10, 10, -1, gameGuysRoulette_InitWheelModel);
    gameGuysRoulette_ChipObj = omAddObj(3, 10, 10, -1, gameGuysRoulette_InitChip);
    gameGuysRoulette_BallObj = omAddObj(4, 10, 10, -1, gameGuysRoulette_InitBall);
    omAddObj(5, 10, 10, -1, gameGuysRoulette_InitBackground);
    WipeCreateIn(0xFF, 16);
    obj->func = gameGuysRoulette_UpdateMain;
}

// Finds the betting player and copies their data.
void gameGuysRoulette_InitPlayerInfo(RoulettePlayerInfo *info) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    switch (i) {
        case 0:
            i = 0;
            break;
        case 1:
            i = 1;
            break;
        case 2:
            i = 2;
            break;
        case 3:
            i = 3;
            break;
        default:
            i = 0;
            break;
    }
    info->player = i;
    info->pad = GwPlayer[i].pad;
    info->chr = GwPlayer[i].chr;
    if (GwPlayer[i].stat & 1) {
        info->isCom = 1;
        info->difficulty = GwPlayer[i].cpu_difficulty;
        gameGuysRoulette_TextSpeed = GwCommon.unkA0;
        if (gameGuysRoulette_TextSpeed <= 0) {
            gameGuysRoulette_TextSpeed = 0;
        } else if (gameGuysRoulette_TextSpeed >= 2) {
            gameGuysRoulette_TextSpeed = 2;
        }
    } else {
        info->isCom = 0;
        info->difficulty = 0;
    }
    info->coins = GwPlayer[i].gameCoin;
}

// Picks the winning slot and works out the angles and the ball's speed.
void gameGuysRoulette_InitWheel(void) {
    f32 step = 360.0f / 21.0f;
    f32 half = 360.0f / 42.0f;
    u8 i;
    u32 angle;

    gameGuysRoulette_WinSlot = gameGuysRoulette_RandomBelow(21.0f);
    if (gameGuysRoulette_WinSlot == 0) {
        gameGuysRoulette_WinArea = 5;
    } else if (gameGuysRoulette_WinSlot < 5) {
        gameGuysRoulette_WinArea = 2;
    } else if (gameGuysRoulette_WinSlot < 7) {
        gameGuysRoulette_WinArea = 4;
    } else if (gameGuysRoulette_WinSlot < 13) {
        gameGuysRoulette_WinArea = 0;
    } else if (gameGuysRoulette_WinSlot < 16) {
        gameGuysRoulette_WinArea = 3;
    } else if (gameGuysRoulette_WinSlot < 21) {
        gameGuysRoulette_WinArea = 1;
    }
    if (gameGuysRoulette_PlayerCom.isCom == 1) {
        gameGuysRoulette_ComChoice = gameGuysRoulette_RandomBelow(6.0f);
        if (gameGuysRoulette_PlayerCom.difficulty != 0) {
            gameGuysRoulette_ComChoice -= gameGuysRoulette_RandomBelow(gameGuysRoulette_PlayerCom.difficulty);
            if (gameGuysRoulette_ComChoice <= 0) {
                gameGuysRoulette_ComChoice = 0;
            }
        }
        if (gameGuysRoulette_WinArea == gameGuysRoulette_ComChoice) {
            gameGuysRoulette_WinF = 1;
        } else {
            gameGuysRoulette_WinF = 0;
        }
    }
    gameGuysRoulette_Choice = 0;
    for (i = 0; i < 21; i++) {
        angle = (step * i + 270.0f) * 100.0f;
        if (angle % 100 >= 50) {
            gameGuysRoulette_SlotAngles[i] = (angle / 100 + 1) % 360;
        } else {
            gameGuysRoulette_SlotAngles[i] = angle / 100 % 360;
        }
    }
    gameGuysRoulette_StartSpeed = 2.0f * (gameGuysRoulette_SlotAngles[gameGuysRoulette_WinSlot] + 2520.0f) / 450.0f;
    gameGuysRoulette_Slowing = gameGuysRoulette_StartSpeed / 450.0f;
    gameGuysRoulette_SpeedCorrection = (gameGuysRoulette_StartSpeed + gameGuysRoulette_Slowing) * (gameGuysRoulette_StartSpeed / gameGuysRoulette_Slowing) / 2.0f - (gameGuysRoulette_SlotAngles[gameGuysRoulette_WinSlot] + 2520.0f);
    gameGuysRoulette_StartSpeed = 2.0f * (gameGuysRoulette_SlotAngles[gameGuysRoulette_WinSlot] + 2520.0f - gameGuysRoulette_SpeedCorrection) / 450.0f;
    gameGuysRoulette_Slowing = gameGuysRoulette_StartSpeed / 450.0f;
    gameGuysRoulette_AreaStarts[0] = 270.0f - half;
    gameGuysRoulette_AreaStarts[1] = step + gameGuysRoulette_AreaStarts[0];
    gameGuysRoulette_AreaStarts[2] = step * 4.0f + gameGuysRoulette_AreaStarts[1];
    gameGuysRoulette_AreaStarts[3] = step * 2.0f + gameGuysRoulette_AreaStarts[2] - 360.0f;
    gameGuysRoulette_AreaStarts[4] = step * 6.0f + gameGuysRoulette_AreaStarts[3];
    gameGuysRoulette_AreaStarts[5] = step * 3.0f + gameGuysRoulette_AreaStarts[4];
    gameGuysRoulette_ChipAngles[0] = gameGuysRoulette_SlotAngles[9] + half;
    gameGuysRoulette_ChipAngles[1] = gameGuysRoulette_SlotAngles[18];
    gameGuysRoulette_ChipAngles[2] = gameGuysRoulette_SlotAngles[2] + half;
    gameGuysRoulette_ChipAngles[3] = gameGuysRoulette_SlotAngles[14];
    gameGuysRoulette_ChipAngles[4] = gameGuysRoulette_SlotAngles[5] + half;
    gameGuysRoulette_ChipAngles[5] = 270.0f;
    gameGuysRoulette_State = 0;
}

// Creates the 2D sprites and coin digits.
void gameGuysRoulette_InitHud(omObjData *obj) {
    RouletteFiles6 buttonFiles = gameGuysRoulette_ButtonFiles;
    u8 chr = GwPlayer[gameGuysRoulette_PlayerInfo.player].chr;
    RouletteFiles8 faceFiles = gameGuysRoulette_FaceFiles;
    s16 anim;
    u8 i;

    gameGuysRoulette_LoadSprite((u8 *)&gameGuysRoulette_BackSpr, 0x630000, 0x4008);
    gameGuysRoulette_SetSpriteParams(&gameGuysRoulette_BackSpr, 1000, 0, 0, 0x140, 0xF0, 1.0f, 1.0f);
    gameGuysRoulette_DrawSprite(&gameGuysRoulette_BackSpr, 1);
    gameGuysRoulette_LoadSprite((u8 *)&gameGuysRoulette_LightSpr1, 0x630001, 0x4008);
    gameGuysRoulette_SetSpriteParams(&gameGuysRoulette_LightSpr1, 900, 0, 0, 0x140, 0x80, 1.0f, 1.0f);
    gameGuysRoulette_DrawSprite(&gameGuysRoulette_LightSpr1, 0);
    gameGuysRoulette_LoadSprite((u8 *)&gameGuysRoulette_LightSpr2, 0x630002, 0x4008);
    gameGuysRoulette_SetSpriteParams(&gameGuysRoulette_LightSpr2, 900, 0, 0, 0x140, 0x80, 1.0f, 1.0f);
    gameGuysRoulette_DrawSprite(&gameGuysRoulette_LightSpr2, 0);
    gameGuysRoulette_LoadSprite((u8 *)&gameGuysRoulette_PanelSpr, 0x630003, 8);
    gameGuysRoulette_SetSpriteParams(&gameGuysRoulette_PanelSpr, 800, 0xF2, 0x10, 0x36, 0x90, 1.0f, 1.0f);
    gameGuysRoulette_DrawSprite(&gameGuysRoulette_PanelSpr, 1);
    for (i = 0; i < 6; i++) {
        gameGuysRoulette_LoadSprite((u8 *)&gameGuysRoulette_ButtonSprs[i], buttonFiles.v[i] | 0x630000, 8);
        gameGuysRoulette_SetSpriteParams(&gameGuysRoulette_ButtonSprs[i], 700, 0xF6, i * 22 + 22, 0x16, 0x16, 1.0f, 1.0f);
        gameGuysRoulette_DrawSprite(&gameGuysRoulette_ButtonSprs[i], 0);
    }
    gameGuysRoulette_LoadSprite((u8 *)&gameGuysRoulette_FaceSpr, faceFiles.v[chr] | 0x210000, 8);
    gameGuysRoulette_SetSpriteParams(&gameGuysRoulette_FaceSpr, 600, 0xCE, 1, 0x2E, 0x2E, 1.0f, 1.0f);
    gameGuysRoulette_DrawSprite(&gameGuysRoulette_FaceSpr, 0);
    gameGuysRoulette_LoadSprite((u8 *)&gameGuysRoulette_CoinSpr, 0x21001A, 8);
    gameGuysRoulette_SetSpriteParams(&gameGuysRoulette_CoinSpr, 500, 0x18, 0x10, 0xC, 0xC, 1.0f, 1.0f);
    gameGuysRoulette_DrawSprite(&gameGuysRoulette_CoinSpr, 1);
    gameGuysRoulette_LoadSprite((u8 *)&gameGuysRoulette_TimesSpr, 0x21001B, 8);
    gameGuysRoulette_SetSpriteParams(&gameGuysRoulette_TimesSpr, 500, 0x24, 0x10, 0xC, 0xC, 1.0f, 1.0f);
    gameGuysRoulette_DrawSprite(&gameGuysRoulette_TimesSpr, 1);
    anim = espFileLoad(0x31);
    gameGuysRoulette_DigitSlots[0] = InitEspriteSlot(anim, 0, 1);
    espPosSet(gameGuysRoulette_DigitSlots[0], 0x36, 0x16);
    espPriSet(gameGuysRoulette_DigitSlots[0], 500);
    gameGuysRoulette_DigitSlots[1] = InitEspriteSlot(anim, 0, 1);
    espPosSet(gameGuysRoulette_DigitSlots[1], 0x42, 0x16);
    espPriSet(gameGuysRoulette_DigitSlots[1], 500);
    gameGuysRoulette_DigitSlots[2] = InitEspriteSlot(anim, 0, 1);
    espPosSet(gameGuysRoulette_DigitSlots[2], 0x4E, 0x16);
    espPriSet(gameGuysRoulette_DigitSlots[2], 500);
    obj->func = gameGuysRoulette_UpdateHud;
}

// Creates Game Guy.
void gameGuysRoulette_InitDealer(omObjData *obj) {
    *obj->model = ModelRead3(0xA0063, 0x2B9);
    omSetTra(obj, 0.0f, 193.0f, -117.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    MotionRead(obj, 0U, 0xA0063);
    MotionRead(obj, 1U, 0xA0066);
    MotionRead(obj, 2U, 0xA0067);
    Hu3DMotionShiftSet(*obj->model, (s16)HmfModelData[*obj->motion].motionNo, 0, 0x1E, (s16)2);
    obj->func = NULL;
}

// Creates the wheel and its six areas.
void gameGuysRoulette_InitWheelModel(omObjData *obj) {
    RouletteFiles6 areaFiles = gameGuysRoulette_AreaFiles;
    u8 i;

    obj->model[0] = ModelRead3(0x63000D, 0x2B9);
    omSetTra(obj, 0.0f, 100.0f, 0.0f);
    omSetRot(obj, 15.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    for (i = 1; i < 7; i++) {
        obj->model[i] = ModelRead3(areaFiles.v[i - 1] | 0x630000, 0x2B9);
        Hu3DModelPosSet(obj->model[i], 0.0f, 100.0f, 0.0f);
        Hu3DModelRotSet(obj->model[i], 15.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[i], 1.0f, 1.0f, 1.0f);
    }
    obj->func = NULL;
}

// Creates the player's marker.
void gameGuysRoulette_InitChip(omObjData *obj) {
    RouletteModelTable chipFiles = gameGuysRoulette_ChipFiles;

    obj->model[0] = ModelRead3(chipFiles.file[gameGuysRoulette_PlayerChr] | 0x210000, 0x2B9);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    omSetRot(obj, 15.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    Hu3DModelCameraSet(obj->model[0], 0);
    obj->func = NULL;
}

// Creates the ball and its shadow.
void gameGuysRoulette_InitBall(omObjData *obj) {
    f32 x;
    f32 y;
    f32 z;

    obj->model[0] = ModelRead3(0x63000B, 0x2B9);
    obj->model[1] = ModelRead3(0x63000C, 0x2B9);
    x = cosdf(270.0f) * 85.0f;
    y = cosdf(15.0f) * 100.0f - sindf(270.0f) * 85.0f * sindf(15.0f);
    z = sindf(15.0f) * 100.0f + sindf(270.0f) * 85.0f * cosdf(15.0f);
    omSetTra(obj, x, y + 100.0f, z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->func = NULL;
}

// Creates the background model.
void gameGuysRoulette_InitBackground(omObjData *obj) {
    *obj->model = ModelRead3(0x630014, 0x2B9);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    MotionRead(obj, 0U, 0x630014);
    Hu3DMotionShiftSet(*obj->model, (s16)HmfModelData[*obj->motion].motionNo, 0, 0x1E, (s16)2);
    obj->func = NULL;
}

// Main sequence.
void gameGuysRoulette_UpdateMain(omObjData *obj) {
    switch (gameGuysRoulette_State) {
        case 0:
            gameGuysRoulette_UpdateIntro();
            break;
        case 1:
            gameGuysRoulette_ExplainProcPtr = omAddPrcObj(gameGuysRoulette_ExplainProc, 0x3F00, 0x800, 0);
            gameGuysRoulette_State = 2;
            break;
        case 2:
            if (gameGuysRoulette_ExplainDoneF == 1) {
                gameGuysRoulette_State = 5;
                gameGuysRoulette_ExplainDoneF = 0;
                omDelPrcObj(gameGuysRoulette_ExplainProcPtr);
                omPauseDisableF = 0;
                gameGuysRoulette_BetStartMes = GMesCreate(0x1A, 0xA, 0x9C, 0x38);
            }
            break;
        case 5:
            gameGuysRoulette_UpdateBet();
            break;
        case 6:
            gameGuysRoulette_BetProcPtr = omAddPrcObj(gameGuysRoulette_BetProc, 0x3F00, 0x800, 0);
            gameGuysRoulette_State = 7;
            break;
        case 7:
            if (gameGuysRoulette_FaceSpr.scaleX > 0.0f) {
                gameGuysRoulette_FaceSpr.scaleX = gameGuysRoulette_FaceSpr.scaleY -= 0.25f;
                gameGuysRoulette_DrawSprite(&gameGuysRoulette_FaceSpr, 1);
            } else {
                gameGuysRoulette_FaceSpr.scaleX = gameGuysRoulette_FaceSpr.scaleY = 0.0f;
                gameGuysRoulette_DrawSprite(&gameGuysRoulette_FaceSpr, 0);
            }
            if (gameGuysRoulette_BetMesDoneF == 1 && gameGuysRoulette_FaceSpr.scaleX <= 0.0f) {
                gameGuysRoulette_State = 8;
                gameGuysRoulette_BetMesDoneF = 0;
                omDelPrcObj(gameGuysRoulette_BetProcPtr);
            }
            break;
        case 8:
            gameGuysRoulette_UpdateStartMes();
            break;
        case 9:
            gameGuysRoulette_UpdateSpin();
            break;
        case 10:
            gameGuysRoulette_UpdateFinishMes();
            break;
        case 11:
            gameGuysRoulette_UpdateResult();
            break;
        case 12:
            obj->func = gameGuysRoulette_StartExit;
            break;
    }
}

// Waits for the opening effect to finish.
void gameGuysRoulette_UpdateIntro(void) {
    gameGuysRoulette_SpotsDoneF = gameGuysRoulette_UpdateSpots();
    if (gameGuysRoulette_SpotsDoneF == 1) {
        gameGuysRoulette_State = 1;
    }
}

// Process for the opening questions.
void gameGuysRoulette_ExplainProc(void) {
    s16 done = 0;
    s16 result;

    HuWinMesClear(gameGuysRoulette_Window);
    HuAudFXPlay(0x11D);
    HuWinStyledOpen(gameGuysRoulette_Window, 1);
    HuWinMesSet(gameGuysRoulette_Window, 0x2D00, -1, -1);
    gameGuysRoulette_WaitMessage((s16)gameGuysRoulette_Window);
    HuWinMesSet(gameGuysRoulette_Window, 0x2D01, -1, -1);
    do {
        result = gameGuysRoulette_AskChoice(gameGuysRoulette_Window, gameGuysRoulette_PlayerInfo.pad, gameGuysRoulette_PlayerInfo.isCom, 1);
        if (result == 0) {
            HuWinMesSet(gameGuysRoulette_Window, 0x2D02, -1, -1);
            gameGuysRoulette_WaitMessage((s16)gameGuysRoulette_Window);
            done = 1;
        } else if (result == 1) {
            done = 1;
        }
        HuPrcVSleep();
    } while (done == 0);
    HuWinMesSet(gameGuysRoulette_Window, 0x2D03, -1, -1);
    gameGuysRoulette_WaitMessage((s16)gameGuysRoulette_Window);
    HuWinMesClear(gameGuysRoulette_Window);
    HuWinStyledClose(gameGuysRoulette_Window, 1);
    gameGuysRoulette_ExplainDoneF = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Waits for the message window, pressing through it for a COM player.
void gameGuysRoulette_WaitMessage(s16 win) {
    u8 isCom;
    s16 i;

    HuWinComKeyReset();
    while (1) {
        if (HuWinStatGet(win) == 0) {
            break;
        }
        isCom = gameGuysRoulette_PlayerCom.isCom;
        switch (isCom) {
            case 0:
                if (HuPadBtnDown[gameGuysRoulette_PlayerPad] & 0x8000) {
                    HuWinComKeyGet(-0x8000, -0x8000, -0x8000, -0x8000);
                }
                break;
            case 1:
                for (i = 0; i < 10; i++) {
                    HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, gameGuysRoulette_TextSpeeds[gameGuysRoulette_TextSpeed]);
                }
                while (1) {
                    if (HuWinStatGet(win) == 0) {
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

// Moves the cursor between areas until confirmed or time runs out.
void gameGuysRoulette_UpdateBet(void) {
    u8 confirm = 0;
    u8 dir = 0;
    u8 i;
    s8 stickY;
    f32 x;
    f32 y;
    f32 z;
    f32 tiltY;
    f32 tiltZ;

    if (gameGuysRoulette_PlayerInfo.isCom == 0) {
        confirm = HuPadBtnDown[gameGuysRoulette_PlayerInfo.pad] >> 15;
        stickY = HuPadStkY[gameGuysRoulette_PlayerInfo.pad];
        dir = stickY > 64;
        if (stickY < -64) {
            dir = 2;
        }
    } else if (gameGuysRoulette_PlayerInfo.isCom == 1) {
        if (gameGuysRoulette_ComWait >= 16) {
            if (gameGuysRoulette_Choice == gameGuysRoulette_ComChoice) {
                confirm = 1;
            } else {
                dir = 2;
            }
            gameGuysRoulette_ComWait = 0;
        } else {
            gameGuysRoulette_ComWait++;
        }
    }
    if (gameGuysRoulette_SecondTimer < 30) {
        gameGuysRoulette_SecondTimer++;
    } else {
        gameGuysRoulette_TimeLeft--;
        gameGuysRoulette_SecondTimer = 0;
        if (gameGuysRoulette_TimeLeft == 0) {
            confirm = 1;
        }
    }
    GMesTimerValueSet(gameGuysRoulette_TimeLeft);
    if (gameGuysRoulette_CursorFrames == 0) {
        if (dir == 1 && gameGuysRoulette_Choice != 0) {
            gameGuysRoulette_Choice--;
            gameGuysRoulette_CursorFrames = 5;
            gameGuysRoulette_PulseScale = 1.1f;
            gameGuysRoulette_PulseDelta = 0.1f;
            gameGuysRoulette_CursorDir = 1;
            HuAudFXPlay(1);
        } else if (dir == 2 && gameGuysRoulette_Choice < 5) {
            gameGuysRoulette_Choice++;
            gameGuysRoulette_CursorFrames = 5;
            gameGuysRoulette_PulseScale = 1.1f;
            gameGuysRoulette_PulseDelta = 0.1f;
            gameGuysRoulette_CursorDir = 0;
            HuAudFXPlay(1);
        }
    } else {
        if (gameGuysRoulette_CursorFrames == 5 || gameGuysRoulette_CursorFrames == 1) {
            gameGuysRoulette_CursorStep = 2;
        } else {
            gameGuysRoulette_CursorStep = 6;
        }
        if (gameGuysRoulette_CursorDir == 0) {
            gameGuysRoulette_ButtonSprs[6].y += gameGuysRoulette_CursorStep;
        } else {
            gameGuysRoulette_ButtonSprs[6].y -= gameGuysRoulette_CursorStep;
        }
        gameGuysRoulette_CursorFrames--;
    }
    for (i = 0; i < 6; i++) {
        gameGuysRoulette_DrawSprite(&gameGuysRoulette_ButtonSprs[i], 0);
        Hu3DModelCameraSet(gameGuysRoulette_WheelObj->model[i + 1], 1);
    }
    gameGuysRoulette_ButtonSprs[gameGuysRoulette_Choice].scaleX = gameGuysRoulette_ButtonSprs[gameGuysRoulette_Choice].scaleY = gameGuysRoulette_PulseScale;
    gameGuysRoulette_DrawSprite(&gameGuysRoulette_ButtonSprs[gameGuysRoulette_Choice], 1);
    if (gameGuysRoulette_CursorScale < 1.0f) {
        gameGuysRoulette_CursorScale += 0.25f;
    }
    gameGuysRoulette_ButtonSprs[6].scaleX = gameGuysRoulette_ButtonSprs[6].scaleY = gameGuysRoulette_CursorScale;
    gameGuysRoulette_DrawSprite(&gameGuysRoulette_ButtonSprs[6], 1);
    Hu3DModelCameraSet(gameGuysRoulette_WheelObj->model[gameGuysRoulette_Choice + 1], 0);
    gameGuysRoulette_PulseScale += gameGuysRoulette_PulseDelta;
    if (gameGuysRoulette_PulseScale >= 1.5f || gameGuysRoulette_PulseScale <= 1.1f) {
        gameGuysRoulette_PulseDelta = -gameGuysRoulette_PulseDelta;
    }
    if (confirm == 1) {
        GMesTimerEnd();
        omPauseDisableF = 1;
        HuAudFXPlay(3);
        omVibrate(gameGuysRoulette_PlayerInfo.player, 10, 0, 10);
        gameGuysRoulette_ButtonSprs[gameGuysRoulette_Choice].scaleX = gameGuysRoulette_ButtonSprs[gameGuysRoulette_Choice].scaleY = 1.5f;
        gameGuysRoulette_DrawSprite(&gameGuysRoulette_ButtonSprs[gameGuysRoulette_Choice], 1);
        Hu3DModelCameraSet(gameGuysRoulette_WheelObj->model[gameGuysRoulette_Choice + 1], 1);
        x = cosdf(gameGuysRoulette_ChipAngles[gameGuysRoulette_Choice]) * 40.0f;
        y = 102.5f;
        z = sindf(gameGuysRoulette_ChipAngles[gameGuysRoulette_Choice]) * 40.0f;
        tiltY = y * cosdf(15.0f) - z * sindf(15.0f);
        tiltZ = y * sindf(15.0f) + z * cosdf(15.0f);
        omSetTra(gameGuysRoulette_ChipObj, x, tiltY + 100.0f, tiltZ);
        Hu3DModelCameraSet(gameGuysRoulette_ChipObj->model[0], 1);
        if (gameGuysRoulette_Choice == gameGuysRoulette_WinArea) {
            gameGuysRoulette_WinF = 1;
        } else {
            gameGuysRoulette_WinF = 0;
        }
        gameGuysRoulette_State = 6;
    }
}

// Process that announces the chosen area.
void gameGuysRoulette_BetProc(void) {
    HuWinMesClear(gameGuysRoulette_Window);
    HuWinStyledOpen(gameGuysRoulette_Window, 1);
    HuWinMesSet(gameGuysRoulette_Window, 0x2D04, -1, -1);
    HuWinInsertMesSet(gameGuysRoulette_Window, gameGuysRoulette_Choice + 0x2D05, 0);
    gameGuysRoulette_WaitMessage(gameGuysRoulette_Window);
    HuWinMesClear(gameGuysRoulette_Window);
    HuWinStyledClose(gameGuysRoulette_Window, 1);
    gameGuysRoulette_BetMesDoneF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Shows the start message.
void gameGuysRoulette_UpdateStartMes(void) {
    u16 timer;

    timer = gameGuysRoulette_StartMesTimer + 1;
    gameGuysRoulette_StartMesTimer = timer;
    if ((s16)timer == 1) {
        GMesCreate(9);
        return;
    }
    if (GMesStatGet() == 0) {
        HuAudSeqFadeOut(0x1E);
        gameGuysRoulette_State = 9;
        gameGuysRoulette_StartMesTimer = 0;
    }
}

// Game Guy throws the ball, which rolls and slows to a stop.
void gameGuysRoulette_UpdateSpin(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 speed;
    u8 i;

    if (gameGuysRoulette_ThrowTimer < 31) {
        gameGuysRoulette_ThrowTimer++;
        return;
    }
    if (gameGuysRoulette_ThrowStep == 0) {
        Hu3DMotionCopy(gameGuysRoulette_DealerObj->model[0], gameGuysRoulette_DealerObj->motion[1]);
        gameGuysRoulette_ThrowStep = 1;
    } else if (gameGuysRoulette_ThrowStep == 1) {
        if (gameGuysRoulette_BallThrownF == 0 && HmfModelData[gameGuysRoulette_DealerObj->model[0]].motionTime >= 30.0f) {
            gameGuysRoulette_BallThrownF = 1;
        } else if (gameGuysRoulette_BallThrownF == 1 && HmfModelData[gameGuysRoulette_DealerObj->model[0]].motionTime >= 64.0f) {
            ((void (*)(s32, f32))Hu3DMotionTimeSet)(gameGuysRoulette_DealerObj->model[0], 64.0f);
            gameGuysRoulette_ThrowTimer++;
            if (gameGuysRoulette_ThrowTimer >= 40) {
                HuAudSeqPlay(0x48);
                Hu3DMotionShiftSet(gameGuysRoulette_DealerObj->model[0], HmfModelData[gameGuysRoulette_DealerObj->motion[2]].motionNo, 0, 30, 2);
                gameGuysRoulette_ThrowStep = 2;
            }
        }
    }
    if (gameGuysRoulette_BallThrownF != 1) {
        return;
    }
    if (gameGuysRoulette_BallStep == 0) {
        gameGuysRoulette_RollSound = HuAudFXPlay(0x512);
        gameGuysRoulette_BallSpeed += 2.0f;
        if (gameGuysRoulette_BallSpeed >= 10.0f) {
            gameGuysRoulette_BallStep = 1;
        }
    } else if (gameGuysRoulette_BallStep == 1) {
        if (gameGuysRoulette_BallAngle == 0.0f) {
            gameGuysRoulette_BallStep = 2;
            gameGuysRoulette_BallSpeed = gameGuysRoulette_StartSpeed;
        }
    } else if (gameGuysRoulette_BallStep == 2) {
        gameGuysRoulette_BallSpeed -= gameGuysRoulette_Slowing;
        HuAudFXPitchSet(gameGuysRoulette_RollSound, (s16)(gameGuysRoulette_RollPitch -= 10));
        if (gameGuysRoulette_BallSpeed <= 0.0f) {
            HuAudFXStop(gameGuysRoulette_RollSound);
            if (gameGuysRoulette_WinF == 1) {
                HuAudFXPlay(0x514);
                if (gameGuysRoulette_Choice == 5) {
                    omVibrate(gameGuysRoulette_PlayerInfo.player, 30, 0, 30);
                } else {
                    omVibrate(gameGuysRoulette_PlayerInfo.player, 2, 2, 20);
                }
            } else {
                HuAudFXPlay(0x518);
            }
            gameGuysRoulette_BallSpeed = 0.0f;
            Hu3DMotionShiftSet(gameGuysRoulette_DealerObj->model[0], HmfModelData[gameGuysRoulette_DealerObj->motion[0]].motionNo, 0, 30, 2);
            gameGuysRoulette_State = 10;
        }
    }
    x = cosdf(gameGuysRoulette_BallAngle) * 85.0f;
    y = cosdf(15.0f) * 100.0f - sindf(gameGuysRoulette_BallAngle) * 85.0f * sindf(15.0f);
    z = sindf(15.0f) * 100.0f + sindf(gameGuysRoulette_BallAngle) * 85.0f * cosdf(15.0f);
    omSetTra(gameGuysRoulette_BallObj, x, y + 100.0f, z);
    omSetRot(gameGuysRoulette_BallObj, 0.0f, gameGuysRoulette_BallSpin, 0.0f);
    Hu3DModelPosSet(gameGuysRoulette_BallObj->model[1],
                    HmfModelData[gameGuysRoulette_BallObj->model[0]].pos.x,
                    HmfModelData[gameGuysRoulette_BallObj->model[0]].pos.y,
                    HmfModelData[gameGuysRoulette_BallObj->model[0]].pos.z);
    HmfModelData[gameGuysRoulette_BallObj->model[1]].rot.y = HmfModelData[gameGuysRoulette_BallObj->model[0]].rot.y;
    speed = gameGuysRoulette_BallSpeed - 0.5f;
    if (speed > 0.0f) {
        gameGuysRoulette_BallSpin -= speed * 3.0;
    }
    gameGuysRoulette_BallAngle += gameGuysRoulette_BallSpeed;
    if (gameGuysRoulette_BallAngle >= 360.0f) {
        gameGuysRoulette_BallAngle -= 360.0f;
    }
    for (i = 1; i < 7; i++) {
        Hu3DModelCameraSet(gameGuysRoulette_WheelObj->model[i], 1);
    }
    if (gameGuysRoulette_AreaStarts[0] <= gameGuysRoulette_BallAngle && gameGuysRoulette_BallAngle < gameGuysRoulette_AreaStarts[1]) {
        Hu3DModelCameraSet(gameGuysRoulette_WheelObj->model[6], 0);
        gameGuysRoulette_BallArea = 1;
    } else if (gameGuysRoulette_AreaStarts[1] <= gameGuysRoulette_BallAngle && gameGuysRoulette_BallAngle < gameGuysRoulette_AreaStarts[2]) {
        Hu3DModelCameraSet(gameGuysRoulette_WheelObj->model[3], 0);
        gameGuysRoulette_BallArea = 2;
    } else if ((gameGuysRoulette_AreaStarts[2] <= gameGuysRoulette_BallAngle && gameGuysRoulette_BallAngle < 360.0f) ||
               (gameGuysRoulette_BallAngle >= 0.0f && gameGuysRoulette_BallAngle < gameGuysRoulette_AreaStarts[3])) {
        Hu3DModelCameraSet(gameGuysRoulette_WheelObj->model[5], 0);
        gameGuysRoulette_BallArea = 3;
    } else if (gameGuysRoulette_AreaStarts[3] <= gameGuysRoulette_BallAngle && gameGuysRoulette_BallAngle < gameGuysRoulette_AreaStarts[4]) {
        Hu3DModelCameraSet(gameGuysRoulette_WheelObj->model[1], 0);
        gameGuysRoulette_BallArea = 4;
    } else if (gameGuysRoulette_AreaStarts[4] <= gameGuysRoulette_BallAngle && gameGuysRoulette_BallAngle < gameGuysRoulette_AreaStarts[5]) {
        Hu3DModelCameraSet(gameGuysRoulette_WheelObj->model[4], 0);
        gameGuysRoulette_BallArea = 5;
    } else if (gameGuysRoulette_AreaStarts[5] <= gameGuysRoulette_BallAngle && gameGuysRoulette_BallAngle < gameGuysRoulette_AreaStarts[0]) {
        Hu3DModelCameraSet(gameGuysRoulette_WheelObj->model[2], 0);
        gameGuysRoulette_BallArea = 6;
    }
    if (gameGuysRoulette_PrevBallArea != gameGuysRoulette_BallArea) {
        HuAudFXPlay(0x513);
        gameGuysRoulette_PrevBallArea = gameGuysRoulette_BallArea;
    }
}

// Shows the finish message.
void gameGuysRoulette_UpdateFinishMes(void) {
    u16 timer;

    timer = gameGuysRoulette_ResultState + 1;
    gameGuysRoulette_ResultState = timer;
    if ((s16)timer == 1) {
        GMesCreate(0x14);
        HuAudSeqFadeOut(0x78);
        return;
    }
    if (GMesStatGet() == 0) {
        gameGuysRoulette_State = 0xB;
    }
}

const u32 gameGuysRoulette_NameDaisy[] = { 0x82638260, 0x82688272, 0x82780000 };

const u32 gameGuysRoulette_NameWaluigi[] = { 0x82768260, 0x826B8274, 0x82688266, 0x82680000 };

const u32 gameGuysRoulette_NameDk[] = { 0x8263826A, 0 };

const u32 gameGuysRoulette_NameWario[] = { 0x82768260, 0x82718268, 0x826E0000 };

const u32 gameGuysRoulette_NameYoshi[] = { 0x8278826E, 0x82728267, 0x82680000 };

const u32 gameGuysRoulette_NamePeach[] = { 0x826F8264, 0x82608262, 0x82670000 };

const u32 gameGuysRoulette_NameLuigi[] = { 0x826B8274, 0x82688266, 0x82680000 };

const u32 gameGuysRoulette_NameMario[] = { 0x826C8260, 0x82718268, 0x826E0000 };

const char gameGuysRoulette_LostFormat[] = { 37, 115, 129, 64, 130, 107, 130, 110, 130, 114, 130, 115, 129, 73, 0, 0 };

// Shows who won, or the name followed by LOST.
void gameGuysRoulette_UpdateResult(void) {
    if (((RouletteResultState *)&gameGuysRoulette_ResultState)->state == 0) {
        HuAudFXFadeOutAll(30);
        if (gameGuysRoulette_WinF == 1) {
            HuAudSeqPlay(0x73);
            gameGuysRoulette_ResultMes = GMesCreate(0x16, gameGuysRoulette_PlayerChr);
            GMesDurationSet(gameGuysRoulette_ResultMes, 0x78);
        } else {
            HuAudSeqPlay(0x71);
            sprintf(gameGuysRoulette_MesBuf, gameGuysRoulette_LostFormat, gameGuysRoulette_ChrNames[gameGuysRoulette_PlayerChr]);
            gameGuysRoulette_ResultMes = GMesCreate(0x19, gameGuysRoulette_MesBuf, 0xA0, 0x78, 1.0, 1.0, 1);
            GMesDurationSet(gameGuysRoulette_ResultMes, 0x78);
        }
        ((RouletteResultState *)&gameGuysRoulette_ResultState)->state = 1;
    } else if (((RouletteResultState *)&gameGuysRoulette_ResultState)->state == 1) {
        if (((RouletteResultState *)&gameGuysRoulette_ResultState)->wait++ >= 0x87) {
            gameGuysRoulette_State = 0xC;
        }
    }
}

// Flashes the light sprites and draws the coin count.
void gameGuysRoulette_UpdateHud(omObjData *obj) {
    s16 x = 0;
    u16 digit;

    if (gameGuysRoulette_LightTimer >= 5) {
        if (gameGuysRoulette_LightFrame == 0) {
            gameGuysRoulette_DrawSprite(&gameGuysRoulette_LightSpr1, 0);
            gameGuysRoulette_DrawSprite(&gameGuysRoulette_LightSpr2, 0);
        } else if (gameGuysRoulette_LightFrame == 1) {
            gameGuysRoulette_DrawSprite(&gameGuysRoulette_LightSpr1, 1);
            gameGuysRoulette_DrawSprite(&gameGuysRoulette_LightSpr2, 0);
        } else if (gameGuysRoulette_LightFrame == 2) {
            gameGuysRoulette_DrawSprite(&gameGuysRoulette_LightSpr1, 0);
            gameGuysRoulette_DrawSprite(&gameGuysRoulette_LightSpr2, 1);
        }
        gameGuysRoulette_LightFrame++;
        if (gameGuysRoulette_LightFrame >= 3) {
            gameGuysRoulette_LightFrame = 0;
        }
        gameGuysRoulette_LightTimer = 0;
    }
    gameGuysRoulette_LightTimer++;
    if (gameGuysRoulette_PlayerInfo.coins >= 999) {
        gameGuysRoulette_PlayerInfo.coins = 999;
    }
    if (gameGuysRoulette_PlayerInfo.coins <= 0) {
        gameGuysRoulette_PlayerInfo.coins = 0;
    }
    espDispOn(gameGuysRoulette_DigitSlots[2]);
    if ((digit = gameGuysRoulette_PlayerInfo.coins / 100) == 0) {
        espDispOff(gameGuysRoulette_DigitSlots[2]);
    }
    espImageSet(gameGuysRoulette_DigitSlots[2], digit);
    espPosSet(gameGuysRoulette_DigitSlots[2], x + 0x36, 0x16);
    if (digit != 0) {
        x += 12;
    }
    espDispOn(gameGuysRoulette_DigitSlots[1]);
    if ((digit = (u16)(gameGuysRoulette_PlayerInfo.coins % 100) / 10) == 0 && (u16)(gameGuysRoulette_PlayerInfo.coins / 100) == 0) {
        espDispOff(gameGuysRoulette_DigitSlots[1]);
    }
    espImageSet(gameGuysRoulette_DigitSlots[1], digit);
    espPosSet(gameGuysRoulette_DigitSlots[1], x + 0x36, 0x16);
    if (digit != 0 || (u16)(gameGuysRoulette_PlayerInfo.coins / 100) != 0) {
        x += 12;
    }
    espImageSet(gameGuysRoulette_DigitSlots[0], gameGuysRoulette_PlayerInfo.coins % 10);
    espPosSet(gameGuysRoulette_DigitSlots[0], x + 0x36, 0x16);
}

// Stores the result and starts fading out.
void gameGuysRoulette_StartExit(omObjData *obj) {
    GwPlayer[gameGuysRoulette_PlayerInfo.player].gameCoin = gameGuysRoulette_PlayerInfo.coins;
    if (gameGuysRoulette_WinF == 1) {
        GwPlayer[gameGuysRoulette_PlayerInfo.player].bonusCoin = gameGuysRoulette_Payouts[gameGuysRoulette_Choice];
    } else if (gameGuysRoulette_WinF == 0) {
        GwPlayer[gameGuysRoulette_PlayerInfo.player].bonusCoin = 0;
    }
    WipeCreateOut(0, 20);
    HuAudSeqFadeOut(30);
    HuAudFXFadeOutAll(30);
    obj->func = (void (*)(omObjData *))gameGuysRoulette_ExitAfterFade;
}

// Cleans up and leaves once the fade has finished.
void gameGuysRoulette_ExitAfterFade(void) {
    if (WipeStatGet() == 0) {
        osViBlack(0);
        gameGuysRoulette_HideMasks();
        GMesClose();
        HuWinAllKill();
        HuSprResKillAll();
        omOvlReturnEx(1);
    }
}

// Leaves early when omSysExitReq is 1.
void gameGuysRoulette_CheckExit(omObjData *obj) {
    if (omSysExitReq == 1) {
        obj->func = gameGuysRoulette_StartExit;
    }
}

// Loads a sprite into a slot.
void gameGuysRoulette_LoadSprite(u8 *sprite, s32 fileId, u16 attr) {
    *sprite = InitEspriteSlot((s16)espFileLoad(fileId), 0, 1);
    espAttrSet(*sprite, attr);
}

// Sets priority, position, size and scale.
void gameGuysRoulette_SetSpriteParams(RouletteSprite *params, s32 priority, s32 x, s32 y, s32 w, s32 h, f32 scaleX, f32 scaleY) {
    params->priority = priority;
    params->x = x;
    params->y = y;
    params->w = w;
    params->h = h;
    params->scaleX = scaleX;
    params->scaleY = scaleY;
}

// Applies the settings and shows or hides the sprite.
void gameGuysRoulette_DrawSprite(RouletteSprite *params, u8 show) {
    espPosSet(params->sprite, params->x + params->w / 2, params->y + params->h / 2);
    espScaleSet(params->sprite, params->scaleX, params->scaleY);
    espPriSet(params->sprite, (u16)params->priority);
    if (show == 1) {
        espDispOn(params->sprite);
    } else {
        espDispOff(params->sprite);
    }
}

// Feeds input to a message window question and returns the answer.
s16 gameGuysRoulette_AskChoice(s16 win, s16 pad, s16 isCom, s16 presses) {
    s16 buttons[4] = { 0, 0, 0, 0 };
    s16 padBits[4] = { 1, 2, 4, 8 };
    s16 i;

    switch (isCom) {
        case 0:
            buttons[pad] = -1;
            HuWinAttrChange(win, 2, 0);
            HuWinPadMaskSet(win, padBits[pad]);
            HuWinComKeyGet(buttons[0], buttons[1], buttons[2], buttons[3]);
            break;
        case 1:
            for (i = 0; i < presses; i++) {
                buttons[pad] = 0x400;
                HuWinComKeyWait(buttons[0], buttons[1], buttons[2], buttons[3], gameGuysRoulette_TextSpeeds[gameGuysRoulette_TextSpeed]);
            }
            HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, gameGuysRoulette_TextSpeeds[gameGuysRoulette_TextSpeed]);
            break;
    }
    return HuWinChoiceWait(win, 0, 1);
}
