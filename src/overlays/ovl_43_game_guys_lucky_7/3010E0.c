#include "common.h"
#include "lucky7.h"

extern u16 lucky7_Turn;
extern u16 lucky7_GuySteps;
extern u16 lucky7_PlayerSteps;
extern u16 lucky7_Round;
extern u16 lucky7_Won;
extern f32 lucky7_DieX;
extern f32 lucky7_DieY;
extern f32 lucky7_DieZ;
extern u16 lucky7_HitEffectStart;
extern u16 lucky7_StarEffectStart;

void lucky7_Init(void);

void lucky7_BannerBlink(void);
void lucky7_StepSpritesUpdate(void);
void lucky7_CoinsDraw(void);

extern u16 omSysExitReq;

void lucky7_Exit(omObjData *);

void HuSprResKillAll(void);
void lucky7_ShadeHide(void);

void lucky7_BannerCreate(void);
void lucky7_StepSpritesCreate(void);
void lucky7_CoinSpritesCreate(void);
void lucky7_HudUpdate(void);

extern s16 lucky7_CoinFrame;
extern s16 lucky7_CoinModel[];
void lucky7_CoinSpawn(s16 model);

void lucky7_Nothing(void);
void lucky7_CameraInit(void);
void lucky7_WindowInit(void);
void lucky7_PlayerInfoSet(void);
void lucky7_ObjectsCreate(omObjData *);
void lucky7_ResetCheck(omObjData *);
extern u16 lucky7_GuyEffectReset;
extern u16 lucky7_GuyHop;
extern f32 lucky7_GuyX;
extern f32 lucky7_GuyY;
extern f32 lucky7_GuyZ;
extern f32 lucky7_GuyAngle;
extern u16 lucky7_GuyAnim;
extern u16 lucky7_GuyAnimSpeed;
void lucky7_GuyUpdate(omObjData *obj);

void lucky7_DieUpdate(omObjData *);
extern u16 lucky7_DieState;

void lucky7_StarEffectUpdate(omObjData *);

void lucky7_SmokeUpdate(omObjData *);
extern s16 lucky7_SmokeStart;

extern f32 lucky7_PlayerX;

extern u16 lucky7_BannerTimer;
extern u16 lucky7_BannerLight;
extern s16 lucky7_BannerLightSprite[];

void lucky7_MainUpdate(omObjData *);
void lucky7_PlayerCreate(omObjData *);
void lucky7_HitEffectCreate(omObjData *);
void lucky7_SmokeCreate(omObjData *);
void lucky7_StarEffectCreate(omObjData *);
void lucky7_NumbersCreate(omObjData *);
void lucky7_TotalsReset(void);
void lucky7_HudCreate(omObjData *);
void lucky7_GuyCreate(omObjData *);
void lucky7_DieCreate(omObjData *);
void lucky7_SpotlightInit(s32, s32);

void espScaleSet(u16, f32, f32);
extern u16 lucky7_StepSprite[];
extern f32 lucky7_StepSpriteLast[];
extern f32 lucky7_StepScale[];

extern u16 lucky7_TurnStep;
extern u16 lucky7_DecideWait;
extern u16 lucky7_ResultStep;
extern u16 lucky7_GuyBustStep;
extern f32 lucky7_GuyBustSpeed;
extern s16 lucky7_GuyMotionState;
extern u16 lucky7_PlayerAnim;
extern u16 lucky7_RollStep;
extern u16 lucky7_RollWait;
extern u16 lucky7_SecondTimer;
extern u16 lucky7_SecondsLeft;
extern u16 lucky7_MainStep;
extern u16 lucky7_MainTimer;
void lucky7_TurnUpdate(omObjData *);
void lucky7_PlayerBust(omObjData *);
void lucky7_ResultUpdate(omObjData *);
void lucky7_IntroUpdate(omObjData *);
void lucky7_MoveUpdate(omObjData *);
s32 lucky7_SevenLightsUpdate(s32);
void GMesDurationSet(s16, s32);
extern u16 lucky7_ChoiceResult;
extern Process *lucky7_TurnProcess;
void lucky7_MainUpdate(omObjData *);
void lucky7_RollUpdate(omObjData *);
extern Lucky7Game lucky7_Game;
void lucky7_ExitWait(void);

extern s16 lucky7_TextSpeeds[];
extern s16 lucky7_ComTextSpeed;

extern const Lucky7SpriteTable lucky7_CoinSpriteDefs;
extern u16 lucky7_CoinSprite[];

extern const Lucky7BannerTable lucky7_BannerDefs;
extern u16 lucky7_BannerSprite[];
void espAttrSet(u16, s32);

extern const Lucky7Win4 lucky7_ChoiceInputs;
extern const Lucky7Win4 lucky7_ChoicePadBits;

void lucky7_GuyDecide(void);
void lucky7_PlayerDecide(void);
extern s16 lucky7_GuyMotionState;

void espImageSet(u16, s16);

extern const Lucky7Files lucky7_NumberFile;
extern u16 lucky7_NumberShow;
extern u16 lucky7_Roll;
void lucky7_NumberUpdate(omObjData *);

s32 lucky7_SevenLightsUpdate(s32);
void lucky7_CoinRainStart(void);
void lucky7_SpotlightReset(void);
extern u16 lucky7_PlayerAnim;

extern Lucky7WindowPos lucky7_WindowPos[];
s16 lucky7_WindowOpen(s16 arg0, s16 arg1, s16 arg2);
void lucky7_WindowClose(s16 arg0);
void lucky7_WindowWait(s16 win, s16 pad, s16 mode);

extern u16 lucky7_PlayerBustStep;
extern f32 lucky7_PlayerBustSpeed;
extern s16 lucky7_PlayerBustUnused;
extern u16 lucky7_PlayerEffectReset;
extern f32 lucky7_PlayerBustShadow;
extern f32 lucky7_PlayerY;
extern f32 lucky7_PlayerAngle;

extern u16 lucky7_NumberStep;
extern f32 lucky7_NumberY;
extern f32 lucky7_NumberScale;
extern u16 lucky7_NumberWait;

extern char *lucky7_ChrName[];
extern char lucky7_LostText[];
extern s16 lucky7_MessageWindow;

s16 lucky7_ChoiceAsk(s16 window, s16 choice, s16 mode, s16 count);

// Overlay entry point.
void lucky7_OverlayMain(void) {
    lucky7_Init();
}

// Random number from 0 to one less than the limit.
s32 lucky7_RandomGet(f32 limit) { // 800EEF80 in party mode
    // rand8 returns an unsigned byte
    u8 randomByte1 = rand8();
    u8 randomByte2 = rand8();
    s32 shiftedByte1 = (randomByte1 << 8);

    // Normalize the 16-bit number to the range [0, 1), then multiply by limit
    s32 scaledRandom = ((randomByte2 | shiftedByte1) / 65536.0f) * limit;

    return scaledRandom;
}

// Set up objects, the camera and the game.
void lucky7_Init(void) {
    Hu3DAnimInit(32);
    HmfSprInit(32);
    omInitObjMan(32, 32);
    omSysObjInit();
    lucky7_Nothing();
    lucky7_CameraInit();
    lucky7_WindowInit();
    lucky7_PlayerInfoSet();
    omAddObj(1000, 0, 0, -1, lucky7_ObjectsCreate);
    omAddObj(2000, 0, 0, -1, lucky7_ResetCheck);
}

// Does nothing.
void lucky7_Nothing(void) {
}

// Set up the view and camera.
void lucky7_CameraInit(void) {
    s16 view;
    u8 viewByte;

    omSetStatBit(omAddObj(0x7FDA, 0U, 0U, -1, omOutView), 0xA0U);
    omCameraInit(1U);
    view = omCameraViewAdd();
    viewByte = view & 0xFF;
    ScissorSet(viewByte, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(viewByte, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(view, 6.57f, 2000.0f, 8500.0f);
    CZoom = 8075.0f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 350.0f;
    Center.z = 0.0f;
}

// Set up text windows.
void lucky7_WindowInit(void) {
    HuWinInit();
}

// Read the player's number, character, level and coins.
void lucky7_PlayerInfoSet(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    switch (i) {
        case 1:
            lucky7_Game.player = 1;
            break;
        case 2:
            lucky7_Game.player = 2;
            break;
        case 3:
            lucky7_Game.player = 3;
            break;
        case 0:
        default:
            lucky7_Game.player = 0;
            break;
    }
    lucky7_Game.pad = GwPlayer[lucky7_Game.player].pad;
    lucky7_Game.chr = GwPlayer[lucky7_Game.player].chr;
    if (GwPlayer[lucky7_Game.player].stat & 1) {
        lucky7_Game.com = 1;
        lucky7_Game.level = GwPlayer[lucky7_Game.player].cpu_difficulty;
        lucky7_ComTextSpeed = (s8)GwCommon.unkA0;
        if (lucky7_ComTextSpeed <= 0) {
            lucky7_ComTextSpeed = 0;
        } else if (lucky7_ComTextSpeed >= 2) {
            lucky7_ComTextSpeed = 2;
        }
    } else {
        lucky7_Game.com = 0;
        lucky7_Game.level = 0;
    }
    lucky7_Game.startCoins = lucky7_Game.coins = GwPlayer[lucky7_Game.player].gameCoin;
    if (lucky7_Game.startCoins >= 999) {
        lucky7_Game.startCoins = 999;
        lucky7_Game.coins = 999;
    } else if (lucky7_Game.startCoins == 0) {
        lucky7_Game.startCoins = 0;
        lucky7_Game.coins = 0;
    }
}

// Create all the game objects.
void lucky7_ObjectsCreate(omObjData *obj) {
    lucky7_TotalsReset();
    lucky7_SpotlightInit(0xA0, 0xC2);
    omAddObj(10, 10, 10, -1, lucky7_HudCreate);
    omAddObj(20, 10, 20, -1, lucky7_PlayerCreate);
    omAddObj(30, 10, 20, -1, lucky7_GuyCreate);
    omAddObj(40, 10, 10, -1, lucky7_DieCreate);
    omAddObj(41, 10, 10, -1, lucky7_HitEffectCreate);
    omAddObj(42, 10, 10, -1, lucky7_SmokeCreate);
    omAddObj(42, 10, 10, -1, lucky7_StarEffectCreate);
    omAddObj(50, 10, 10, -1, lucky7_NumbersCreate);
    obj->func = lucky7_MainUpdate;
}

const u32 lucky7_NameDaisy[] = { 0x82638260, 0x82688272, 0x82780000 };

const u32 lucky7_NameWaluigi[] = { 0x82768260, 0x826B8274, 0x82688266, 0x82680000 };

const u32 lucky7_NameDk[] = { 0x8263826A, 0 };

const u32 lucky7_NameWario[] = { 0x82768260, 0x82718268, 0x826E0000 };

const u32 lucky7_NameYoshi[] = { 0x8278826E, 0x82728267, 0x82680000 };

const u32 lucky7_NamePeach[] = { 0x826F8264, 0x82608262, 0x82670000 };

const u32 lucky7_NameLuigi[] = { 0x826B8274, 0x82688266, 0x82680000 };

const u32 lucky7_NameMario[] = { 0x826C8260, 0x82718268, 0x826E0000 };

// Run the game from the start to the result.
void lucky7_MainUpdate(omObjData *obj) {
    switch (lucky7_MainStep) {
        case 0:
            WipeCreateIn(0xFF, 16);
            lucky7_MainStep++;
            break;
        case 1:
            obj->func = lucky7_IntroUpdate;
            lucky7_MainStep++;
            break;
        case 2:
            if (lucky7_MainTimer++ == 0) {
                GMesCreate(9);
                lucky7_MainTimer = 1;
            } else if (GMesStatGet() == 0) {
                lucky7_MainTimer = 0;
                lucky7_MainStep++;
            }
            break;
        case 3:
            obj->func = lucky7_TurnUpdate;
            lucky7_MainStep++;
            break;
        case 4:
            if (lucky7_MainTimer++ == 0) {
                GMesCreate(0x14);
                HuAudSeqFadeOut(120);
            } else if (lucky7_MainTimer == 15) {
                if (lucky7_PlayerSteps >= 8) {
                    obj->func = lucky7_PlayerBust;
                }
            } else if (GMesStatGet() == 0) {
                lucky7_MainTimer = 0;
                lucky7_MainStep++;
            }
            break;
        case 5:
            obj->func = lucky7_ResultUpdate;
            lucky7_MainStep++;
            break;
        case 6:
            if (lucky7_MainTimer++ == 0) {
                if (lucky7_Won != 0) {
                    if (lucky7_Won == 1) {
                        HuAudSeqPlay(0x73);
                        lucky7_MessageWindow = GMesCreate(0x16, lucky7_Game.chr);
                        GMesDurationSet(lucky7_MessageWindow, 120);
                    }
                } else {
                    HuAudSeqPlay(0x71);
                    sprintf(lucky7_LostText, "%s\x81\x40\x82\x6B\x82\x6E\x82\x72\x82\x73\x81\x49", lucky7_ChrName[lucky7_Game.chr]);
                    lucky7_MessageWindow = GMesCreate(0x19, lucky7_LostText, 160, 120, 1.0, 1.0, 1);
                    GMesDurationSet(lucky7_MessageWindow, 120);
                }
            } else if (lucky7_MainTimer >= 135) {
                lucky7_MainStep++;
            }
            break;
        case 7:
            obj->func = lucky7_Exit;
            break;
        case 999:
            break;
        case 1000:
            lucky7_SevenLightsUpdate(0x44);
            break;
    }
}

extern s16 lucky7_IntroStep;
extern s16 lucky7_IntroTimer;
extern Process *lucky7_IntroProcess;
void lucky7_IntroTalk(void);
void lucky7_GuyEnter(omObjData *);
s16 lucky7_SpotlightIntroUpdate(void);
// Spotlights, Game Guy's greeting and Game Guy walking in.
void lucky7_IntroUpdate(omObjData *obj) {
    switch (lucky7_IntroStep) {
        case 0:
            lucky7_IntroStep = lucky7_SpotlightIntroUpdate();
            if (lucky7_IntroTimer++ >= 115) {
                lucky7_IntroStep++;
            }
            break;
        case 1:
            lucky7_ChoiceResult = 0;
            lucky7_IntroProcess = omAddPrcObj(lucky7_IntroTalk, 0x3F00, 0x800, 0);
            lucky7_IntroStep++;
            break;
        case 2:
            if (lucky7_ChoiceResult != 0) {
                HuPrcKill(lucky7_IntroProcess);
                lucky7_ChoiceResult = 0;
                lucky7_IntroStep++;
            }
            break;
        case 3:
            obj->func = lucky7_GuyEnter;
            lucky7_IntroStep++;
            break;
        case 4:
            obj->func = lucky7_MainUpdate;
            break;
        case 999:
            break;
    }
}

// Game Guy explains the game and can repeat it.
void lucky7_IntroTalk(void) {
    s16 done = 0;
    s16 window = lucky7_WindowOpen(lucky7_WindowPos[0].x, lucky7_WindowPos[0].y, lucky7_WindowPos[0].w);
    s16 result;

    HuAudFXPlay(0x11D);
    HuWinStyledOpen(window, 1);
    HuWinMesSet(window, 0x2B00, -1, -1);
    lucky7_WindowWait(window, lucky7_Game.pad, lucky7_Game.com);
    HuWinMesSet(window, 0x2B01, -1, -1);
    while (!done) {
        result = lucky7_ChoiceAsk(window, lucky7_Game.pad, lucky7_Game.com, 1);
        if (result == 0) {
            HuWinMesSet(window, 0x2B02, -1, -1);
            lucky7_WindowWait(window, lucky7_Game.pad, lucky7_Game.com);
            done = 1;
        } else if (result == 1) {
            done = 1;
        }
        HuPrcVSleep();
    }
    HuWinMesSet(window, 0x2B03, -1, -1);
    lucky7_WindowWait(window, lucky7_Game.pad, lucky7_Game.com);
    lucky7_WindowClose(window);
    lucky7_ChoiceResult = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

s16 lucky7_SpotlightIntroUpdate(void);
void lucky7_IntroUpdate(omObjData *);
extern u16 lucky7_EnterStep;
extern u16 lucky7_IntroDone;
extern f32 lucky7_EnterSpeed;
extern u16 lucky7_GuyDropWait;
extern s16 lucky7_GuyFrame;
extern u16 lucky7_PlayerAnim;
extern f32 lucky7_PlayerAngle;

// Game Guy jumps in.
void lucky7_GuyEnter(omObjData *obj) {
    if (lucky7_IntroDone == 0) {
        lucky7_IntroDone = lucky7_SpotlightIntroUpdate();
    }
    switch (lucky7_EnterStep) {
        case 0:
            lucky7_EnterSpeed = -1.7f;
            lucky7_GuyAnim = 7;
            lucky7_PlayerAnim = 1;
            lucky7_PlayerX = 1000.0f;
            lucky7_PlayerAngle = 270.0f;
            lucky7_EnterStep++;
            break;
        case 1:
            if (lucky7_PlayerX > 350.0f) {
                lucky7_PlayerX -= 10.0f;
            } else if (lucky7_PlayerAngle < 360.0f) {
                lucky7_PlayerAngle += 10.0f;
            } else {
                lucky7_PlayerAnim = 0;
                lucky7_PlayerAngle = 360.0f;
            }
            if (lucky7_GuyFrame >= 25 && lucky7_GuyAnimSpeed != 0.0f) {
                lucky7_EnterSpeed += 0.11f;
                if (lucky7_EnterSpeed > 1.7f) {
                    lucky7_EnterSpeed = 1.7f;
                }
                lucky7_GuyY += lucky7_EnterSpeed * lucky7_EnterSpeed * (lucky7_EnterSpeed >= 0.0f ? -17.5f : 26.0f);
            } else if (lucky7_GuyAnimSpeed == 0.0f && lucky7_GuyDropWait++ >= 30) {
                lucky7_GuyAnimSpeed = 1;
            }
            if (lucky7_GuyFrame == 30) {
                lucky7_GuyAnimSpeed = 0;
                lucky7_EnterSpeed = 0.0f;
                lucky7_GuyX = 450.0f;
                lucky7_GuyY = 800.0f;
                lucky7_GuyZ = -100.0f;
                lucky7_GuyAngle = 360.0f;
            }
            if (lucky7_GuyY <= 0.0f) {
                lucky7_PlayerAngle = 360.0f;
                lucky7_GuyAnim = 0;
                lucky7_GuyY = 0.0f;
                lucky7_GuyEffectReset = 2;
                lucky7_EnterStep++;
            }
            break;
        case 2:
            obj->func = lucky7_IntroUpdate;
            break;
    }
}

// Let Game Guy and then the player decide whether to roll.
void lucky7_TurnUpdate(omObjData *obj) {
    switch (lucky7_TurnStep) {
        case 0:
            obj->func = lucky7_RollUpdate;
            lucky7_TurnStep++;
            break;
        case 1:
            lucky7_ChoiceResult = 0;
            lucky7_TurnProcess = omAddPrcObj(lucky7_GuyDecide, 0x3F00, 0x800, 0);
            lucky7_TurnStep++;
            break;
        case 2:
            if (lucky7_ChoiceResult != 0) {
                HuPrcKill(lucky7_TurnProcess);
                if (lucky7_ChoiceResult == 2) {
                    lucky7_Turn = 0;
                    obj->func = lucky7_RollUpdate;
                }
                lucky7_TurnStep++;
                lucky7_ChoiceResult = 0;
            }
            break;
        case 3:
            lucky7_ChoiceResult = 0;
            lucky7_Turn = 1;
            lucky7_TurnProcess = omAddPrcObj(lucky7_PlayerDecide, 0x3F00, 0x800, 0);
            lucky7_TurnStep++;
            break;
        case 4:
            if (lucky7_ChoiceResult != 0 && lucky7_DecideWait++ >= 15) {
                HuPrcKill(lucky7_TurnProcess);
                if (lucky7_ChoiceResult == 1) {
                    if (lucky7_GuySteps >= 8) {
                        lucky7_GuyAnim = lucky7_GuyMotionState = 5;
                    }
                    obj->func = lucky7_RollUpdate;
                } else if (lucky7_ChoiceResult == 2) {
                    obj->func = lucky7_MainUpdate;
                }
            }
            break;
    }
}

// Show the die and wait for the hit.
void lucky7_RollUpdate(omObjData *obj) {
    switch (lucky7_RollStep) {
        case 0:
            lucky7_DieState = 1;
            if (lucky7_Turn == 1) {
                GMesCreate(0x1A, 10, 156, 56);
            }
            lucky7_RollStep++;
            break;
        case 1:
            if (lucky7_RollWait++ >= 10) {
                lucky7_RollWait = 0;
                lucky7_RollStep++;
            }
            break;
        case 2:
            if (lucky7_Turn == 0) {
                if (lucky7_RollWait++ >= 30) {
                    lucky7_GuyAnim = 2;
                    lucky7_RollWait = 0;
                    lucky7_RollStep++;
                }
            } else if (lucky7_Turn == 1) {
                if (lucky7_SecondTimer++ >= 30) {
                    lucky7_SecondsLeft--;
                    lucky7_SecondTimer = 0;
                }
                GMesTimerValueSet(lucky7_SecondsLeft);
                switch (lucky7_Game.com) {
                    case 0:
                        if ((HuPadBtnDown[lucky7_Game.pad] & 0x8000) || lucky7_SecondsLeft == 0) {
                            lucky7_PlayerAnim = 3;
                            lucky7_RollWait = 0;
                            lucky7_RollStep++;
                        }
                        break;
                    case 1:
                        if (lucky7_RollWait++ >= 60) {
                            lucky7_PlayerAnim = 3;
                            lucky7_RollWait = 0;
                            lucky7_RollStep++;
                        }
                        break;
                }
            }
            break;
        case 3:
            if (lucky7_RollWait++ >= 31) {
                lucky7_RollWait = 0;
                lucky7_RollStep++;
            } else if (lucky7_RollWait == 5) {
                lucky7_HitEffectStart = 1;
                lucky7_StarEffectStart = 1;
                lucky7_NumberShow = 1;
                lucky7_DieState = 2;
                lucky7_Roll = lucky7_RandomGet(6.0f);
                if (lucky7_Turn == 1) {
                    GMesTimerEnd();
                }
            }
            break;
        case 4:
            lucky7_SecondTimer = 0;
            lucky7_SecondsLeft = 10;
            lucky7_RollStep = 0;
            lucky7_RollWait = 0;
            obj->func = lucky7_MoveUpdate;
            break;
        case 999:
            if (HuPadBtnDown[0] & 2) {
                lucky7_RollStep = 0;
            }
            break;
    }
}

void lucky7_TurnUpdate(omObjData *);
void lucky7_RollUpdate(omObjData *);
void lucky7_GuyBust(omObjData *);
extern u16 lucky7_MoveCount;
extern u16 lucky7_MoveWait;
extern u8 lucky7_GameChrLo;
extern u16 lucky7_PlayerHop;
extern u16 lucky7_Roll;

// Hop the roller up the rolled number of steps.
void lucky7_MoveUpdate(omObjData *obj) {
    if (lucky7_Turn == 0) {
        if (lucky7_MoveCount != lucky7_Roll + 1 && lucky7_GuyHop == 0 && (u16)lucky7_GuySteps < 8) {
            lucky7_GuyHop = 1;
            lucky7_MoveCount++;
        } else if ((lucky7_MoveCount == lucky7_Roll + 1 || (u16)lucky7_GuySteps == 8) && lucky7_GuyHop == 0) {
            if ((u16)lucky7_GuySteps >= 8) {
                lucky7_MoveCount = 0;
                lucky7_Turn = 1;
                lucky7_MoveWait = 0;
                obj->func = lucky7_GuyBust;
            } else if (lucky7_MoveWait++ >= 6) {
                if (lucky7_GuyAngle <= 360.0f) {
                    lucky7_GuyAnim = 0;
                    lucky7_GuyAngle += 10.0f;
                } else {
                    lucky7_MoveCount = 0;
                    lucky7_GuyAngle = 360.0f;
                    lucky7_Turn = 1;
                    lucky7_MoveWait = 0;
                    if ((u16)lucky7_Round == 0) {
                        obj->func = lucky7_RollUpdate;
                    } else if ((u16)lucky7_Round == 1) {
                        obj->func = lucky7_TurnUpdate;
                    }
                }
            }
        }
    } else if (lucky7_Turn == 1) {
        if (lucky7_MoveCount != lucky7_Roll + 1 && lucky7_PlayerHop == 0 && (u16)lucky7_PlayerSteps < 8) {
            lucky7_PlayerHop = 1;
            lucky7_MoveCount++;
        } else if ((lucky7_MoveCount == lucky7_Roll + 1 || (u16)lucky7_PlayerSteps == 8) && lucky7_PlayerHop == 0) {
            if ((u16)lucky7_PlayerSteps >= 8) {
                CharFXPlay(0x286, lucky7_GameChrLo);
                lucky7_PlayerAnim = 7;
                obj->func = lucky7_MainUpdate;
            } else if (lucky7_MoveWait++ >= 6) {
                if (lucky7_PlayerAngle <= 360.0f) {
                    lucky7_PlayerAnim = 1;
                    lucky7_PlayerAngle += 10.0f;
                } else {
                    if ((u16)lucky7_PlayerSteps == 7) {
                        omVibrate(lucky7_Game.player, 30, 0, 30);
                    }
                    lucky7_PlayerAnim = 0;
                    lucky7_MoveWait = 0;
                    lucky7_MoveCount = 0;
                    lucky7_PlayerAngle = 360.0f;
                    lucky7_Turn = 0;
                    if ((u16)lucky7_Round == 0) {
                        lucky7_Round = 1;
                        obj->func = lucky7_TurnUpdate;
                    } else if ((u16)lucky7_Round == 1) {
                        obj->func = lucky7_MainUpdate;
                    }
                }
            }
        }
    }
}

// Game Guy chooses to roll again or stay. He rolls again if the player has at least as many
// steps. When ahead he always does on 3 or less, 30% of the time on 4, 10% on 5, never on 6.
void lucky7_GuyDecide(void) {
    s16 rollAgain = 0;
    s16 window;

    if (lucky7_PlayerSteps >= lucky7_GuySteps) {
        rollAgain = 1;
    } else {
        switch (lucky7_GuySteps) {
            case 1:
                if (lucky7_RandomGet(100.0f) < 100) {
                    rollAgain = 1;
                }
                break;
            case 2:
                if (lucky7_RandomGet(100.0f) < 100) {
                    rollAgain = 1;
                }
                break;
            case 3:
                if (lucky7_RandomGet(100.0f) < 100) {
                    rollAgain = 1;
                }
                break;
            case 4:
                if (lucky7_RandomGet(100.0f) < 30) {
                    rollAgain = 1;
                }
                break;
            case 5:
                if (lucky7_RandomGet(100.0f) < 10) {
                    rollAgain = 1;
                }
                break;
        }
    }
    window = lucky7_WindowOpen(lucky7_WindowPos[lucky7_GuySteps].x, lucky7_WindowPos[lucky7_GuySteps].y, lucky7_WindowPos[lucky7_GuySteps].w);
    HuAudFXPlay(0x11D);
    HuWinStyledOpen(window, 1);
    if (rollAgain == 1) {
        HuWinMesSet(window, 0x2B04, -1, -1);
    } else {
        HuWinMesSet(window, 0x2B05, -1, -1);
    }
    lucky7_WindowWait(window, lucky7_Game.pad, lucky7_Game.com);
    lucky7_WindowClose(window);
    if (rollAgain == 0) {
        lucky7_ChoiceResult = 1;
    } else if (rollAgain == 1) {
        lucky7_ChoiceResult = 2;
    }
    while (TRUE) {
        HuPrcVSleep();
    }
}

s16 lucky7_WindowOpen(s16, s16, s16);
void lucky7_WindowClose(s16);
void lucky7_WindowWait(s16, s16, s16);
s16 lucky7_ChoiceAsk(s16, s16, s16, s16);
s16 lucky7_ChoiceAskAhead(s16, s16, s16, s16);
extern u16 lucky7_ChoiceResult;

// Ask the player to roll again or stop.
void lucky7_PlayerDecide(void) {
    s16 presses = 1;
    s16 levelBonus[4] = { 30, 20, 10, 0 };
    s16 ahead = 0;
    s16 window;
    s16 result;

    if (lucky7_Game.com == 1) {
        if (lucky7_PlayerSteps < lucky7_GuySteps && lucky7_GuySteps < 8) {
            presses = 0;
        } else {
            switch (lucky7_PlayerSteps) {
                case 1:
                    if (lucky7_RandomGet(100.0f) < levelBonus[lucky7_Game.level] + 100) {
                        presses = 0;
                    }
                    break;
                case 2:
                    if (lucky7_RandomGet(100.0f) < levelBonus[lucky7_Game.level] + 100) {
                        presses = 0;
                    }
                    break;
                case 3:
                    if (lucky7_RandomGet(100.0f) < levelBonus[lucky7_Game.level] + 100) {
                        presses = 0;
                    }
                    break;
                case 4:
                    if (lucky7_RandomGet(100.0f) < levelBonus[lucky7_Game.level] + 30) {
                        presses = 0;
                    }
                    break;
                case 5:
                    if (lucky7_RandomGet(100.0f) < levelBonus[lucky7_Game.level] + 10) {
                        presses = 0;
                    }
                    break;
                case 6:
                    if (lucky7_RandomGet(100.0f) < levelBonus[lucky7_Game.level]) {
                        presses = 0;
                    }
                    break;
            }
        }
    }
    window = lucky7_WindowOpen(lucky7_WindowPos[lucky7_GuySteps].x, lucky7_WindowPos[lucky7_GuySteps].y, lucky7_WindowPos[lucky7_GuySteps].w);
    HuAudFXPlay(0x11D);
    HuWinStyledOpen(window, 1);
    if (lucky7_GuySteps <= lucky7_PlayerSteps || lucky7_GuySteps >= 8) {
        if (lucky7_PlayerSteps == 1) {
            HuWinMesSet(window, 0x2B09, -1, -1);
            lucky7_WindowWait(window, lucky7_Game.pad, lucky7_Game.com);
            HuWinMesSet(window, 0x2B0A, -1, -1);
        } else {
            HuWinMesSet(window, 0x2B07, -1, -1);
            HuWinInsertMesSet(window, lucky7_PlayerSteps + 0x2B09, 0);
            lucky7_WindowWait(window, lucky7_Game.pad, lucky7_Game.com);
            HuWinMesSet(window, 0x2B08, -1, -1);
        }
        ahead = 1;
        presses = presses == 1 ? 0 : 1;
    } else {
        HuWinMesSet(window, 0x2B06, -1, -1);
    }
    while (lucky7_ChoiceResult == 0) {
        if (ahead == 0) {
            result = lucky7_ChoiceAsk(window, lucky7_Game.pad, lucky7_Game.com, presses);
        } else {
            result = lucky7_ChoiceAskAhead(window, lucky7_Game.pad, lucky7_Game.com, presses);
        }
        switch (result) {
            case 0:
                lucky7_ChoiceResult = 1;
                lucky7_WindowClose(window);
                break;
            case 1:
                lucky7_ChoiceResult = 2;
                lucky7_WindowClose(window);
                break;
        }
        HuPrcVSleep();
    }
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Decide who won and show it.
void lucky7_ResultUpdate(omObjData *obj) {
    switch (lucky7_ResultStep) {
        case 0:
            if (lucky7_PlayerSteps < 8) {
                if (lucky7_PlayerSteps >= lucky7_GuySteps) {
                    lucky7_Won = 1;
                }
                if (lucky7_GuySteps >= 8) {
                    lucky7_Won = 1;
                }
            } else {
                lucky7_Won = 0;
            }
            lucky7_ResultStep++;
            break;
        case 1:
            if (lucky7_Won == 1) {
                if (lucky7_PlayerSteps == 7) {
                    HuAudFXPlay(0x522);
                } else {
                    HuAudFXPlay(0x535);
                }
            } else {
                HuAudFXPlay(0x518);
            }
            lucky7_ResultStep++;
            break;
        case 2:
            if (lucky7_PlayerSteps == 7) {
                lucky7_SpotlightReset();
                lucky7_ResultStep++;
            } else {
                lucky7_ResultStep += 2;
            }
        case 3:
            lucky7_ResultStep += lucky7_SevenLightsUpdate(0x44);
            break;
        case 4:
            if (lucky7_Won == 1) {
                if (lucky7_PlayerSteps == 7) {
                    lucky7_CoinRainStart();
                }
                lucky7_PlayerAnim = 5;
                lucky7_GuyAnim = 4;
            } else if (lucky7_Won == 0) {
                lucky7_GuyAnim = 3;
                if (lucky7_PlayerSteps < 8) {
                    lucky7_PlayerAnim = 6;
                }
            }
            lucky7_ResultStep++;
            break;
        case 5:
            obj->func = lucky7_MainUpdate;
            break;
    }
}

// Game Guy falls off after going past seven.
void lucky7_GuyBust(omObjData *obj) {
    switch (lucky7_GuyBustStep) {
        case 0:
            lucky7_GuyBustSpeed = 0.0f;
            HuAudFXPlay(0x51D);
            lucky7_GuyBustStep = 2;
            break;
        case 1:
            break;
        case 2:
            lucky7_GuyBustSpeed += 0.11f;
            if (lucky7_GuyBustSpeed >= 1.7f) {
                lucky7_GuyBustSpeed = 1.7f;
            }
            lucky7_GuyY = lucky7_GuyBustSpeed * lucky7_GuyBustSpeed * -17.75f + lucky7_GuyY;
            if (lucky7_GuyY <= 0.0f) {
                HuAudFXPlay(0x520);
                lucky7_GuyEffectReset = 1;
                lucky7_GuyBustStep++;
                lucky7_GuyBustSpeed = -1.47f;
            }
            break;
        case 3:
            lucky7_GuyBustSpeed += 0.22f;
            if (lucky7_GuyBustSpeed >= 1.7f) {
                lucky7_GuyBustSpeed = 1.7f;
            }
            lucky7_GuyY += lucky7_GuyBustSpeed * lucky7_GuyBustSpeed * (lucky7_GuyBustSpeed >= 0.0f ? -17.5f : 17.5f);
            lucky7_GuyAngle = (lucky7_GuyAngle < 360.0f) ? lucky7_GuyAngle + 10.0f : 360.0f;
            if (lucky7_GuyY <= 0.0f && lucky7_GuyBustSpeed >= 0.0f) {
                lucky7_GuyMotionState = 4;
                lucky7_GuyY = 0.0f;
                lucky7_GuyBustStep++;
            }
            break;
        case 4:
            if (lucky7_GuyAnim == 0) {
                obj->func = lucky7_TurnUpdate;
            }
            break;
    }
}

// The player falls off after going past seven.
void lucky7_PlayerBust(omObjData *obj) {
    switch (lucky7_PlayerBustStep) {
        case 0:
            lucky7_PlayerAnim = 7;
            HuAudFXPlay(0x51D);
            lucky7_PlayerBustSpeed = 0.0f;
            lucky7_PlayerBustStep++;
            break;
        case 1:
            lucky7_PlayerBustShadow = 1.0f;
            lucky7_PlayerAnim = 8;
            lucky7_PlayerBustStep++;
            break;
        case 2:
            lucky7_PlayerBustSpeed += 0.11f;
            if (lucky7_PlayerBustSpeed >= 1.7f) {
                lucky7_PlayerBustSpeed = 1.7f;
            }
            lucky7_PlayerY = lucky7_PlayerBustSpeed * lucky7_PlayerBustSpeed * -17.5f + lucky7_PlayerY;
            if (lucky7_PlayerY < 0.0f) {
                HuAudFXPlay(0x520);
                lucky7_PlayerY = 0.0f;
                lucky7_PlayerEffectReset = 1;
                lucky7_PlayerBustStep++;
                lucky7_PlayerBustSpeed = -1.47f;
                omVibrate(lucky7_Game.player, 2, 2, 20);
            }
            break;
        case 3:
            lucky7_PlayerBustSpeed += 0.15f;
            if (lucky7_PlayerBustSpeed >= 1.7f) {
                lucky7_PlayerBustSpeed = 1.7f;
            }
            lucky7_PlayerY += lucky7_PlayerBustSpeed * lucky7_PlayerBustSpeed * (lucky7_PlayerBustSpeed >= 0.0f ? -17.5f : 17.5f);
            lucky7_PlayerAngle = (lucky7_PlayerAngle < 360.0f) ? lucky7_PlayerAngle + 10.0f : 360.0f;
            if (lucky7_PlayerY <= 0.0f && lucky7_PlayerBustSpeed >= 0.0f) {
                HuAudFXPlay(0x51E);
                CharFXPlay(0x31, lucky7_Game.chr);
                lucky7_SmokeStart = 1;
                lucky7_PlayerY = 0.0f;
                lucky7_PlayerBustShadow = 0.0f;
                lucky7_PlayerAnim = 9;
                obj->func = lucky7_MainUpdate;
                lucky7_PlayerBustUnused = 0;
                lucky7_PlayerBustStep = 0;
            }
            break;
    }
}

// Store the result and fade out.
void lucky7_Exit(omObjData *obj) {
    GwPlayer[lucky7_Game.player].gameCoin = lucky7_Game.coins;
    if (lucky7_Won == 0) {
        GwPlayer[lucky7_Game.player].bonusCoin = 0;
    } else if (lucky7_Won == 1) {
        if (lucky7_PlayerSteps == 7) {
            GwPlayer[lucky7_Game.player].bonusCoin = 10;
        } else {
            GwPlayer[lucky7_Game.player].bonusCoin = 2;
        }
    }
    WipeCreateOut(0, 20);
    HuAudSeqFadeOut(30);
    HuAudFXFadeOutAll(30);
    obj->func = (omObjFunc)lucky7_ExitWait;
}

// Leave the minigame after the fade.
void lucky7_ExitWait(void) {
    if (WipeStatGet() != 1) {
        osViBlack(0);
        lucky7_ShadeHide();
        GMesClose();
        HuWinAllKill();
        HuSprResKillAll();
        omOvlReturnEx(1);
    }
}

// Leave when a reset is requested.
void lucky7_ResetCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        obj->func = lucky7_Exit;
    }
}

// Clear the turn and step totals.
void lucky7_TotalsReset(void) {
    lucky7_Turn = 0;
    lucky7_GuySteps = 0;
    lucky7_PlayerSteps = 0;
    lucky7_Round = 0;
    lucky7_Won = 0;
}

// Create the banner, step numbers and coin count.
void lucky7_HudCreate(omObjData *obj) {
    lucky7_BannerCreate();
    lucky7_StepSpritesCreate();
    lucky7_CoinSpritesCreate();
    obj->func = (omObjFunc)lucky7_HudUpdate;
}

// Create the title banner sprites.
void lucky7_BannerCreate(void) {
    Lucky7BannerTable defs = lucky7_BannerDefs;
    u16 i;

    for (i = 0; i < 3; i++) {
        lucky7_BannerSprite[i] = InitEspriteSlot(espFileLoad(defs.entries[i].file), 0, 0);
        espAttrSet(lucky7_BannerSprite[i], 0x4000);
        espPriSet(lucky7_BannerSprite[i], (u16)defs.entries[i].attr);
        espPosSet(lucky7_BannerSprite[i], defs.entries[i].x, defs.entries[i].y);
    }
    espDispOff(lucky7_BannerLightSprite[0]);
    espDispOff(lucky7_BannerLightSprite[1]);
}

typedef struct Lucky7SpriteTable7 {
    /* 0x00 */ Lucky7SpriteDef entries[7];
} Lucky7SpriteTable7; // sizeof 0x54

extern const Lucky7SpriteTable7 lucky7_StepSpriteDefs;

// Create the seven step number sprites.
void lucky7_StepSpritesCreate(void) {
    Lucky7SpriteTable7 defs = lucky7_StepSpriteDefs;
    u16 i;

    for (i = 0; i < 7; i++) {
        lucky7_StepSprite[i] = InitEspriteSlot(espFileLoad(defs.entries[i].file), 0, 0);
        if (i != 0) {
            espAttrSet(lucky7_StepSprite[i], 0x4000);
        }
        espPriSet(lucky7_StepSprite[i], 0x2BC);
        espPosSet(lucky7_StepSprite[i], defs.entries[i].x, defs.entries[i].y);
        espScaleSet(lucky7_StepSprite[i], 0.5f, 0.5f);
    }
    for (i = 0; i < 7; i++) {
        lucky7_StepScale[i] = 0.5f;
    }
}

// Create the coin count sprites.
void lucky7_CoinSpritesCreate(void) {
    Lucky7SpriteTable defs = lucky7_CoinSpriteDefs;
    u16 i;

    for (i = 0; i < 5; i++) {
        lucky7_CoinSprite[i] = InitEspriteSlot(espFileLoad(defs.entries[i].file), 0, 0);
        espPriSet(lucky7_CoinSprite[i], 0x2BC);
        espPosSet(lucky7_CoinSprite[i], defs.entries[i].x, defs.entries[i].y);
    }
}

// Update the banner, step numbers and coin count.
void lucky7_HudUpdate(void) {
    lucky7_BannerBlink();
    lucky7_StepSpritesUpdate();
    lucky7_CoinsDraw();
}

// Blink the banner lights.
void lucky7_BannerBlink(void) {
    if (lucky7_BannerTimer >= 10) {
        switch (lucky7_BannerLight) {
            case 0:
                espDispOn(lucky7_BannerLightSprite[0]);
                espDispOff(lucky7_BannerLightSprite[1]);
                lucky7_BannerLight++;
                break;
            case 1:
                espDispOff(lucky7_BannerLightSprite[0]);
                espDispOn(lucky7_BannerLightSprite[1]);
                lucky7_BannerLight++;
                break;
            case 2:
                espDispOff(lucky7_BannerLightSprite[0]);
                espDispOff(lucky7_BannerLightSprite[1]);
                lucky7_BannerLight = 0;
                break;
        }
        lucky7_BannerTimer = 0;
    } else {
        lucky7_BannerTimer++;
    }
}

// Enlarge the number of the player's step.
void lucky7_StepSpritesUpdate(void) {
    u16 i;

    for (i = 0; i < 7; i++) {
        if (i == lucky7_PlayerSteps - 1) {
            if (lucky7_StepScale[lucky7_PlayerSteps - 1] < 1.0f) {
                lucky7_StepScale[lucky7_PlayerSteps - 1] += 0.125f;
            } else {
                lucky7_StepScale[lucky7_PlayerSteps - 1] = 1.0f;
            }
        } else {
            if (lucky7_StepScale[i] > 0.5f) {
                lucky7_StepScale[i] -= 0.1f;
            } else {
                lucky7_StepScale[i] = 0.5f;
            }
        }
    }
    for (i = 0; i < 7; i++) {
        espScaleSet(lucky7_StepSprite[i], lucky7_StepScale[i], lucky7_StepScale[i]);
    }
}

// Show the player's coins.
void lucky7_CoinsDraw(void) {
    s16 x = 0;
    u16 digit;

    if (lucky7_Game.startCoins >= 999) {
        lucky7_Game.startCoins = 999;
    } else if (lucky7_Game.startCoins == 0) {
        lucky7_Game.startCoins = 0;
    }
    if ((digit = lucky7_Game.startCoins / 100) == 0) {
        espDispOff(lucky7_CoinSprite[2]);
    } else {
        espImageSet(lucky7_CoinSprite[2], digit);
        espPosSet(lucky7_CoinSprite[2], 0x36, 0x16);
        x += 12;
        espDispOn(lucky7_CoinSprite[2]);
    }
    if ((digit = (u16)(lucky7_Game.startCoins % 100) / 10) == 0 && (u16)(lucky7_Game.startCoins / 100) == 0) {
        espDispOff(lucky7_CoinSprite[3]);
    } else {
        espImageSet(lucky7_CoinSprite[3], digit);
        espPosSet(lucky7_CoinSprite[3], x + 0x36, 0x16);
        x += 12;
        espDispOn(lucky7_CoinSprite[3]);
    }
    espImageSet(lucky7_CoinSprite[4], lucky7_Game.startCoins % 10);
    espPosSet(lucky7_CoinSprite[4], x + 0x36, 0x16);
    espDispOn(lucky7_CoinSprite[4]);
}

void lucky7_PlayerUpdate(omObjData *);
extern s32 CharModelFileTbl[][6];
extern u16 lucky7_PlayerEffectReset;
extern u16 lucky7_PlayerHop;
extern f32 lucky7_PlayerY;

// Load the player's model and motions.
void lucky7_PlayerCreate(omObjData *obj) {
    s32 files[4];
    s32 attr = 0x2A9;
    s32 chr = lucky7_Game.chr;
    u16 i;

    files[0] = CharModelFileTbl[chr][0] | CharModelFileTbl[chr][1];
    files[1] = 9;
    files[2] = 0x82;
    files[3] = 0x83;
    {
        s32 motion[10] = {
            HuCharDataIdGet(chr, 0),
            HuCharDataIdGet(chr, 1),
            HuCharDataIdGet(chr, 4),
            HuCharDataIdGet(chr, 43),
            HuCharDataIdGet(chr, 31),
            HuCharDataIdGet(chr, 47),
            HuCharDataIdGet(chr, 54),
            HuCharDataIdGet(chr, 41),
            HuCharDataIdGet(chr, 15),
            HuCharDataIdGet(chr, 21),
        };

        obj->model[0] = ModelRead3(files[0], attr);
        omSetTra(obj, 0.0f, 0.0f, 0.0f);
        omSetRot(obj, 0.0f, 0.0f, 0.0f);
        omSetSca(obj, 1.0f, 1.0f, 1.0f);
        for (i = 0; i < 10; i++) {
            MotionRead(obj, i, motion[i]);
        }
        Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].motionNo, 0, 4, 2);
        for (i = 1; i < 4; i++) {
            obj->model[i] = ModelRead3(files[i], attr);
        }
        Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(obj->model[1], 15.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[1], 0.0f, 0.0f, 0.0f);
        Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(obj->model[2], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[2], 1.0f, 1.0f, 1.0f);
        Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(obj->model[2], 15.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[2], 1.0f, 1.0f, 1.0f);
        lucky7_PlayerEffectReset = 0;
        lucky7_PlayerHop = 0;
        lucky7_PlayerAnim = 0;
        lucky7_PlayerX = 1340.0f;
        lucky7_PlayerY = 0.0f;
        lucky7_PlayerAngle = 270.0f;
        obj->func = lucky7_PlayerUpdate;
    }
}

const Lucky7BannerTable lucky7_BannerDefs = { { { 0x640000, 1000, 160, 120 }, { 0x640001, 900, 160, 57 }, { 0x640002, 900, 160, 57 } } };

const Lucky7SpriteTable7 lucky7_StepSpriteDefs = {
    {
        { 0x640003, 225, 202 },
        { 0x640004, 199, 202 },
        { 0x640005, 173, 202 },
        { 0x640006, 147, 202 },
        { 0x640007, 121, 202 },
        { 0x640008, 95, 202 },
        { 0x640009, 68, 200 },
    },
};

const Lucky7SpriteTable lucky7_CoinSpriteDefs = { { { 0x21001A, 30, 22 }, { 0x21001B, 42, 22 }, { 49, 54, 22 }, { 49, 66, 22 }, { 49, 78, 22 } } };

void CharVoicePlay(s32);
extern u16 lucky7_PlayerAnimShown;
extern u16 lucky7_PlayerHopStep;
extern u16 lucky7_PlayerHopWait;
extern f32 lucky7_PlayerHopSpeed;
extern u16 lucky7_PlayerHopCount;
extern Vec lucky7_PlayerStepPos[];

// Animate and move the player.
void lucky7_PlayerUpdate(omObjData *obj) {
    f32 scale;
    u16 i;

    if (lucky7_PlayerAnimShown != lucky7_PlayerAnim) {
        switch (lucky7_PlayerAnim) {
            case 4:
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[lucky7_PlayerAnim]].motionNo, 0, 10, 0);
                break;
            case 0:
            case 1:
            case 9:
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[lucky7_PlayerAnim]].motionNo, 0, 4, 2);
                break;
            case 2:
            case 3:
                Hu3DMotionCopy(obj->model[0], obj->motion[lucky7_PlayerAnim]);
                break;
            case 5:
                Hu3DMotionCopy(obj->model[0], obj->motion[5]);
                CharVoicePlay(CharModelFileTbl[lucky7_Game.chr][0] | 0x2F);
                break;
            case 6:
                Hu3DMotionCopy(obj->model[0], obj->motion[6]);
                CharVoicePlay(CharModelFileTbl[lucky7_Game.chr][0] | 0x36);
                break;
            case 7:
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[lucky7_PlayerAnim]].motionNo, 0, 10, 2);
                break;
            case 8:
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[lucky7_PlayerAnim]].motionNo, 0, 30, 1);
                break;
        }
        lucky7_PlayerAnimShown = lucky7_PlayerAnim;
    }
    if (lucky7_PlayerHop == 1) {
        switch (lucky7_PlayerHopStep) {
            case 0:
                lucky7_PlayerHopSpeed = -1.47f;
                if (lucky7_PlayerAngle != 270.0f) {
                    lucky7_PlayerAnim = 1;
                    lucky7_PlayerHopStep++;
                } else {
                    lucky7_PlayerHopStep += 2;
                }
                break;
            case 1:
                lucky7_PlayerAngle -= 10.0f;
                if (lucky7_PlayerAngle <= 270.0f) {
                    lucky7_PlayerAngle = 270.0f;
                    lucky7_PlayerHopStep++;
                }
                break;
            case 2:
                if (lucky7_PlayerHopWait++ == 0) {
                    lucky7_PlayerAnim = 2;
                    CharFXPlay(0x3A, lucky7_GameChrLo);
                } else if (lucky7_PlayerHopWait >= 5) {
                    lucky7_PlayerHopWait = 0;
                    lucky7_PlayerHopStep++;
                }
                break;
            case 3:
                if (lucky7_PlayerHopSpeed >= 1.7f) {
                    lucky7_PlayerHopSpeed = 1.7f;
                }
                if (lucky7_PlayerHopCount == 7 && lucky7_PlayerHopSpeed >= 0.5f) {
                    lucky7_PlayerAnim = 7;
                }
                lucky7_PlayerX -= 7.14f;
                lucky7_PlayerY += lucky7_PlayerHopSpeed * lucky7_PlayerHopSpeed * (lucky7_PlayerHopSpeed >= 0.0f ? -35.0f : 35.0f);
                if (lucky7_PlayerY < lucky7_PlayerStepPos[lucky7_PlayerHopCount].x && lucky7_PlayerHopSpeed >= 0.0f) {
                    lucky7_PlayerY = lucky7_PlayerStepPos[lucky7_PlayerHopCount].x;
                    lucky7_PlayerSteps++;
                    if (lucky7_PlayerHopCount != 7) {
                        lucky7_PlayerAnim = 4;
                        HuAudFXPlay((u16)lucky7_PlayerSteps + 0x523);
                    }
                    lucky7_PlayerHopStep += 2;
                }
                lucky7_PlayerHopSpeed += 0.22f;
                break;
            case 4:
                if (lucky7_PlayerHopWait++ != 0) {
                    lucky7_PlayerHopWait = 0;
                    lucky7_PlayerHopStep++;
                }
                break;
            case 5:
                lucky7_PlayerHopSpeed = 0.0f;
                lucky7_PlayerHopStep = 0;
                lucky7_PlayerHopWait = 0;
                lucky7_PlayerHopCount++;
                lucky7_PlayerHop = 0;
                break;
        }
    }
    omSetTra(obj, lucky7_PlayerX, lucky7_PlayerY, 0.0f);
    omSetRot(obj, 0.0f, lucky7_PlayerAngle, 0.0f);
    if (lucky7_PlayerEffectReset == 1) {
        for (i = 2; i < 4; i++) {
            Hu3DMotionTimeSet(obj->model[i], 0.0f);
        }
        lucky7_PlayerEffectReset = 0;
    }
    scale = (1340.0f - lucky7_PlayerY) * 0.00074626866f;
    if (lucky7_PlayerX >= 300.0f || lucky7_PlayerX <= -400.0f) {
        for (i = 1; i < 4; i++) {
            Hu3DModelPosSet(obj->model[i], lucky7_PlayerX, 0.0f, 10.0f);
        }
        Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
    } else {
        Hu3DModelPosSet(obj->model[1], lucky7_PlayerX, 5000.0f, 0.0f);
    }
}

// Load Game Guy's model and motions.
void lucky7_GuyCreate(omObjData *obj) {
    s32 attr = 0x2A9;
    s32 files[4] = { 0xA0063, 9, 0x82, 0x83 };
    s32 motions[10] = { 0xA0065, 0xA006A, 0xA0069, 0xA0067, 0xA006B, 0xA0073, 0xA0074, 0xA006E, 0xA006D, 0xA0070 };
    u16 i;

    obj->model[0] = ModelRead3(files[0], attr);
    omSetTra(obj, 0.0f, 190.0f, 5100.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    for (i = 0; i < 10; i++) {
        MotionRead(obj, i, motions[i]);
    }
    for (i = 1; i < 4; i++) {
        obj->model[i] = ModelRead3(files[i], attr);
    }
    Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(obj->model[1], 15.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[2], 1.0f, 1.0f, 1.0f);
    Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(obj->model[2], 15.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[2], 1.0f, 1.0f, 1.0f);
    lucky7_GuyEffectReset = 0;
    lucky7_GuyHop = 0;
    lucky7_GuyX = 0.0f;
    lucky7_GuyY = 190.0f;
    lucky7_GuyZ = 5100.0f;
    lucky7_GuyAngle = 0;
    lucky7_GuyAnim = 0;
    lucky7_GuyAnimSpeed = 1;
    obj->func = lucky7_GuyUpdate;
}

extern u16 lucky7_GuyAnimShown;
extern u16 lucky7_GuyHopStep;
extern u16 lucky7_GuyHopWait;
extern f32 lucky7_GuyHopSpeed;
extern u16 lucky7_GuyHopCount;
extern Vec lucky7_GuyStepPos[];
extern s16 lucky7_GuyFrame;
extern s16 lucky7_GuyMotionState;

// Animate and move Game Guy.
void lucky7_GuyUpdate(omObjData *obj) {
    f32 scale;
    u16 i;

    if (lucky7_GuyAnimShown != lucky7_GuyAnim) {
        switch (lucky7_GuyAnim) {
            case 9:
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[lucky7_GuyAnim]].motionNo, 0, 10, 0);
                break;
            case 0:
            case 3:
            case 5:
            case 8:
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[lucky7_GuyAnim]].motionNo, 0, 4, 2);
                break;
            case 1:
            case 2:
            case 4:
            case 7:
                Hu3DMotionCopy(obj->model[0], obj->motion[lucky7_GuyAnim]);
                break;
            case 6:
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[lucky7_GuyAnim]].motionNo, 0, 15, 0);
                break;
        }
        lucky7_GuyAnimShown = lucky7_GuyAnim;
    }
    if (lucky7_GuyMotionState == 3) {
        if (lucky7_GuyAnim == 6 && HmfModelData[obj->model[0]].motionTime >= 30.0f) {
            Hu3DMotionTimeSet(obj->model[0], 15.0f);
            lucky7_GuyAnimSpeed = 0;
            Hu3DMotionSpeedSet(obj->model[0], 0.0f);
            lucky7_GuyMotionState = 0;
        }
    }
    if (lucky7_GuyMotionState == 4) {
        lucky7_GuyAnimSpeed = 1;
        Hu3DMotionSpeedSet(obj->model[0], 1.0f);
        if (HmfModelData[obj->model[0]].motionTime == Hu3DMotionData[HmfModelData[obj->model[0]].motionNo].unk02) {
            lucky7_GuyAnim = 0;
            lucky7_GuyMotionState = 0;
        }
    }
    if (lucky7_GuyHop == 1) {
        switch (lucky7_GuyHopStep) {
            case 0:
                lucky7_GuyHopSpeed = -1.47f;
                if (lucky7_GuyAngle == 270.0f) {
                    lucky7_GuyHopStep += 2;
                } else {
                    lucky7_GuyAnim = 0;
                    lucky7_GuyHopStep++;
                }
                break;
            case 1:
                lucky7_GuyAngle -= 10.0f;
                if (lucky7_GuyAngle <= 270.0f) {
                    lucky7_GuyAngle = 270.0f;
                    lucky7_GuyAnim = 0;
                    lucky7_GuyHopStep++;
                }
                break;
            case 2:
                if (lucky7_GuyHopWait >= 4) {
                    lucky7_GuyHopWait = 0;
                    lucky7_GuyHopStep++;
                    HuAudFXPlay(0x519);
                    lucky7_GuyAnim = 3;
                } else {
                    lucky7_GuyHopWait++;
                }
                break;
            case 3:
                if (lucky7_GuyHopSpeed >= 1.7f) {
                    lucky7_GuyHopSpeed = 1.7f;
                }
                if (lucky7_GuyHopCount == 7 && lucky7_GuyHopSpeed >= 0.8f) {
                    lucky7_GuySteps++;
                    lucky7_GuyHopStep += 2;
                    lucky7_GuyMotionState = 3;
                    lucky7_GuyAnim = 6;
                } else {
                    if (lucky7_GuyHopCount == 0) {
                        lucky7_GuyX -= 11.5f;
                    } else if (lucky7_GuyHopCount == 7) {
                        lucky7_GuyX -= 17.0f;
                        lucky7_GuyAngle += 5.0f;
                    } else {
                        lucky7_GuyX -= 7.14f;
                    }
                    lucky7_GuyY += lucky7_GuyHopSpeed * lucky7_GuyHopSpeed * (lucky7_GuyHopSpeed >= 0.0f ? -35.0f : 35.0f);
                    if (lucky7_GuyY < lucky7_GuyStepPos[lucky7_GuyHopCount].x && lucky7_GuyHopSpeed >= 0.0f) {
                        lucky7_GuyY = lucky7_GuyStepPos[lucky7_GuyHopCount].x;
                        HuAudFXPlay(0x51A);
                        if (lucky7_GuySteps != 7) {
                            lucky7_GuyAnim = 9;
                        }
                        lucky7_GuySteps++;
                        lucky7_GuyHopStep += 2;
                    }
                    lucky7_GuyHopSpeed += 0.22f;
                }
                break;
            case 4:
                if (lucky7_GuyHopWait >= 3) {
                    lucky7_GuyHopWait = 0;
                    lucky7_GuyHopStep++;
                    lucky7_GuyAnim = 0;
                } else {
                    lucky7_GuyHopWait++;
                }
                break;
            case 5:
                lucky7_GuyHopSpeed = 0.0f;
                lucky7_GuyHopStep = 0;
                lucky7_GuyHopWait = 0;
                lucky7_GuyHopCount++;
                lucky7_GuyHop = 0;
                break;
        }
    }
    omSetTra(obj, lucky7_GuyX, lucky7_GuyY, lucky7_GuyZ);
    omSetRot(obj, 0.0f, lucky7_GuyAngle, 0.0f);
    Hu3DMotionSpeedSet(obj->model[0], lucky7_GuyAnimSpeed);
    if (lucky7_GuyEffectReset == 1) {
        for (i = 2; i < 4; i++) {
            Hu3DMotionTimeSet(obj->model[i], 0.0f);
        }
        lucky7_GuyEffectReset = 0;
    }
    if (lucky7_GuyEffectReset == 2) {
        Hu3DMotionTimeSet(obj->model[2], 0.0f);
        lucky7_GuyEffectReset = 0;
        Hu3DModelPosSet(obj->model[2], lucky7_GuyX, lucky7_GuyY, -100.0f);
    }
    scale = (1340.0f - lucky7_GuyY) * 0.00074626866f;
    if (lucky7_GuyX >= 350.0f || lucky7_GuyX <= -400.0f) {
        for (i = 1; i < 4; i++) {
            Hu3DModelPosSet(obj->model[i], lucky7_GuyX, 0.0f, -100.0f);
        }
        Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
    } else {
        Hu3DModelPosSet(obj->model[1], lucky7_GuyX, 5000.0f, -100.0f);
    }
    lucky7_GuyFrame = (s16)HmfModelData[obj->model[0]].motionTime / 2;
    if (lucky7_GuyMotionState == 5) {
        if (obj->trans.z < 900.0f) {
            obj->trans.z += 100.0f;
            lucky7_GuyZ = obj->trans.z;
        } else if (obj->trans.x < 0.0f) {
            obj->rot.y = 90.0f;
            lucky7_GuyAngle = 90.0f;
            obj->trans.x += 15.0f;
            lucky7_GuyX = obj->trans.x;
        } else if (obj->rot.y > 0.0f) {
            obj->rot.y -= 10.0f;
            lucky7_GuyAngle = obj->rot.y;
            if (obj->rot.y <= 0.0f) {
                obj->rot.y = 0.0f;
                lucky7_GuyAngle = 0.0f;
                lucky7_GuyMotionState = 0;
                lucky7_GuyAnim = 0;
            }
        }
    }
}

void lucky7_HitEffectUpdate(omObjData *);

// Create the effect for hitting the die.
void lucky7_HitEffectCreate(omObjData *obj) {
    obj->model[0] = ModelRead3(0x83, 0x2A9);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    MotionRead(obj, 0, 0x83);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    lucky7_HitEffectStart = 0;
    obj->func = lucky7_HitEffectUpdate;
}

// Play that effect on request.
void lucky7_HitEffectUpdate(omObjData *obj) {
    if (lucky7_HitEffectStart == 1) {
        Hu3DMotionCopy(*obj->model, *obj->motion);
        lucky7_HitEffectStart = 0;
    }
    omSetTra(obj, lucky7_DieX, lucky7_DieY - 50.0f, lucky7_DieZ + 120.0f);
}

// Create the landing smoke effect.
void lucky7_SmokeCreate(omObjData *obj) {
    obj->model[0] = ModelRead3(0xB002F, 0x2A9);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    MotionRead(obj, 0, 0xB002F);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DModelCameraSet(obj->model[0], 0);
    lucky7_SmokeStart = 0;
    obj->func = lucky7_SmokeUpdate;
}

// Play it where a faller lands.
void lucky7_SmokeUpdate(omObjData *obj) {
    if ((u16)lucky7_SmokeStart == 1) {
        Hu3DModelCameraSet(obj->model[0], 1);
        Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
        lucky7_SmokeStart = 0;
        if (lucky7_PlayerSteps >= 8) {
            omSetTra(obj, lucky7_PlayerX, 125.0f, 0.0f);
        } else if (lucky7_GuySteps >= 8) {
            omSetTra(obj, lucky7_GuyX, 125.0f, -100.0f);
        }
    }
}

// Create the second die hit effect.
void lucky7_StarEffectCreate(omObjData *obj) {
    obj->model[0] = ModelRead3(0xB0006, 0x2A9);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 2.0f, 2.0f, 2.0f);
    MotionRead(obj, 0, 0xB0006);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    lucky7_StarEffectStart = 0;
    obj->func = lucky7_StarEffectUpdate;
}

// Play that effect on request.
void lucky7_StarEffectUpdate(omObjData *obj) {
    if (lucky7_StarEffectStart == 1) {
        Hu3DMotionCopy(*obj->model, *obj->motion);
        lucky7_StarEffectStart = 0;
    }
    omSetTra(obj, lucky7_DieX, lucky7_DieY - 50.0f, lucky7_DieZ + 120.0f);
}

// Create the die.
void lucky7_DieCreate(omObjData *obj) {
    obj->model[0] = ModelRead3(0x64000B, 0x2A9);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    lucky7_DieState = 0;
    lucky7_DieX = 0.0f;
    lucky7_DieY = 0.0f;
    lucky7_DieZ = 0.0f;
    obj->func = lucky7_DieUpdate;
}

extern u16 lucky7_DieStep;
extern f32 lucky7_DieRotX;
extern f32 lucky7_DieRotY;
extern f32 lucky7_DieScaleX;
extern f32 lucky7_DieScaleY;
extern f32 lucky7_DieSpinWait;
extern f32 lucky7_PlayerY;

// Grow, spin and hide the die.
void lucky7_DieUpdate(omObjData *obj) {
    if (lucky7_DieState == 1) {
        switch (lucky7_DieStep) {
            case 0:
                lucky7_DieRotX = lucky7_RandomGet(4.0f) * 90;
                lucky7_DieRotY = lucky7_RandomGet(4.0f) * 90;
                lucky7_DieScaleX = 0.0f;
                lucky7_DieScaleY = 0.0f;
                if (lucky7_Turn == 0) {
                    lucky7_DieX = lucky7_GuyX;
                    lucky7_DieY = lucky7_GuyY + 250.0f;
                    lucky7_DieZ = -100.0f;
                } else if (lucky7_Turn == 1) {
                    lucky7_DieX = lucky7_PlayerX;
                    lucky7_DieY = lucky7_PlayerY + 250.0f;
                    lucky7_DieZ = 0.0f;
                }
                lucky7_DieStep++;
                break;
            case 1:
                lucky7_DieScaleX = lucky7_DieScaleX < 0.99f ? lucky7_DieScaleX + 0.4f : 1.0f;
                lucky7_DieScaleY = lucky7_DieScaleY < 0.99f ? lucky7_DieScaleY + 0.8f : 1.0f;
                if (lucky7_DieSpinWait++ >= 10.0f) {
                    lucky7_DieSpinWait = 0.0f;
                    lucky7_DieRotX = 0.0f;
                    lucky7_DieRotY = 0.0f;
                    HuAudFXPlay(0x51B);
                    lucky7_DieStep++;
                }
                break;
            case 2:
                lucky7_DieRotX += 36.0f;
                if (lucky7_DieRotX >= 360.0f) {
                    lucky7_DieRotX -= 360.0f;
                } else if (lucky7_DieRotX < 0.0f) {
                    lucky7_DieRotX += 360.0f;
                }
                break;
        }
    } else if (lucky7_DieState == 2) {
        HuAudFXPlay(0x51C);
        lucky7_DieState = 0;
    } else if (lucky7_DieState == 0) {
        if (lucky7_DieScaleX > 0.0f) {
            lucky7_DieScaleX -= 0.2f;
        } else {
            lucky7_DieScaleX = 0.0f;
        }
        if (lucky7_DieScaleY > 0.0f) {
            lucky7_DieScaleY -= 0.2f;
        } else {
            lucky7_DieScaleY = 0.0f;
        }
        lucky7_DieStep = 0;
    }
    omSetTra(obj, lucky7_DieX, lucky7_DieY, lucky7_DieZ);
    omSetRot(obj, lucky7_DieRotX, lucky7_DieRotY, 0.0f);
    omSetSca(obj, lucky7_DieScaleX, lucky7_DieScaleY, lucky7_DieScaleY);
}

// Load the six number models.
void lucky7_NumbersCreate(omObjData *obj) {
    u16 i = 0;
    s32 attr = 0x2A9;
    Lucky7Files files = lucky7_NumberFile;

    for (; i < 6; i++) {
        obj->model[i] = ModelRead3(files.v[i], attr);
    }
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    for (i = 1; i < 6; i++) {
        Hu3DModelPosSet(obj->model[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(obj->model[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[i], 1.0f, 1.0f, 1.0f);
    }
    for (i = 0; i < 6; i++) {
        Hu3DModelCameraSet(obj->model[i], 0);
    }
    lucky7_NumberShow = 0;
    lucky7_Roll = 0;
    obj->func = lucky7_NumberUpdate;
}

// Show the rolled number for a moment.
void lucky7_NumberUpdate(omObjData *obj) {
    if (lucky7_NumberShow == 1) {
        switch (lucky7_NumberStep) {
            case 0:
                lucky7_NumberY = lucky7_DieY;
                lucky7_NumberScale = 0.0f;
                lucky7_NumberWait = 0;
                Hu3DModelCameraSet(obj->model[lucky7_Roll], 1);
                lucky7_NumberStep++;
                break;
            case 1:
                if (lucky7_NumberScale < 1.0f) {
                    lucky7_NumberScale += 0.1f;
                } else {
                    lucky7_NumberScale = 1.0f;
                    lucky7_NumberStep++;
                }
                lucky7_NumberY += 0.0f;
                break;
            case 2:
                if (lucky7_NumberWait >= 15) {
                    lucky7_NumberWait = 0;
                    lucky7_NumberStep++;
                } else {
                    lucky7_NumberWait++;
                }
                break;
            case 3:
                lucky7_NumberStep = 0;
                lucky7_NumberShow = 0;
                break;
        }
    } else if (lucky7_NumberShow == 0) {
        if (lucky7_NumberScale > 0.0f) {
            lucky7_NumberScale -= 0.1f;
        } else {
            lucky7_NumberScale = 0.0f;
            Hu3DModelCameraSet(obj->model[lucky7_Roll], 0);
        }
    }
    if (lucky7_Roll == 0) {
        omSetTra(obj, lucky7_DieX, lucky7_NumberY, lucky7_DieZ);
        omSetSca(obj, lucky7_NumberScale, lucky7_NumberScale, lucky7_NumberScale);
    } else {
        Hu3DModelPosSet(obj->model[lucky7_Roll], lucky7_DieX, lucky7_NumberY, lucky7_DieZ);
        Hu3DModelScaleSet(obj->model[lucky7_Roll], lucky7_NumberScale, lucky7_NumberScale, lucky7_NumberScale);
    }
}

// Open a text window.
s16 lucky7_WindowOpen(s16 x, s16 y, s16 w) {
    s16 window;

    window = HuWinStyledCreate((s32)x, (s32)y, (s32)w);
    HuWinAttrChange(window, 2, 2);
    HuWinStyledPriSet(window, 1);
    HuWinMesSpeedSet(window, 0);
    HuWinMesClear(window);
    return window;
}

// Close a text window.
void lucky7_WindowClose(s16 window) {
    HuWinMesClear(window);
    HuWinStyledClose(window, 1);
    HuWinStyledKill(window);
}

// Wait until the message is read.
void lucky7_WindowWait(s16 win, s16 pad, s16 com) {
    s16 i;

    HuWinComKeyReset();
    while (TRUE) {
        if (HuWinStatGet(win) == 0) {
            break;
        }
        switch (com) {
            case 0:
                if (HuPadBtnDown[pad] & 0x8000) {
                    HuWinComKeyGet(-0x8000, -0x8000, -0x8000, -0x8000);
                }
                break;
            case 1:
                for (i = 0; i < 10; i++) {
                    HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, lucky7_TextSpeeds[lucky7_ComTextSpeed]);
                }
                while (TRUE) {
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

// Ask a two way question.
s16 lucky7_ChoiceAsk(s16 window, s16 pad, s16 com, s16 presses) {
    Lucky7Win4 inputs = lucky7_ChoiceInputs;
    Lucky7Win4 padBits = lucky7_ChoicePadBits;
    s16 i;

    switch (com) {
        case 0:
            inputs.v[pad] = -1;
            HuWinAttrChange(window, 2, 0);
            HuWinPadMaskSet(window, padBits.v[pad]);
            HuWinComKeyGet(inputs.v[0], inputs.v[1], inputs.v[2], inputs.v[3]);
            break;
        case 1:
            for (i = 0; i < presses; i++) {
                inputs.v[pad] = 0x400;
                HuWinComKeyWait(inputs.v[0], inputs.v[1], inputs.v[2], inputs.v[3], lucky7_TextSpeeds[lucky7_ComTextSpeed]);
            }
            inputs.v[pad] = -0x8000;
            HuWinComKeyWait(inputs.v[0], inputs.v[1], inputs.v[2], inputs.v[3], lucky7_TextSpeeds[lucky7_ComTextSpeed]);
            break;
    }
    return HuWinChoiceWait(window, 0, 1);
}

// The same, used when the player is not behind: passes 1 instead of 0 to HuWinChoiceWait
// (meaning unknown). The computer's cursor presses are flipped for it.
s16 lucky7_ChoiceAskAhead(s16 window, s16 pad, s16 com, s16 presses) {
    Lucky7Win4 inputs = lucky7_ChoiceInputs;
    Lucky7Win4 padBits = lucky7_ChoicePadBits;
    s16 i;

    switch (com) {
        case 0:
            inputs.v[pad] = -1;
            HuWinAttrChange(window, 2, 0);
            HuWinPadMaskSet(window, padBits.v[pad]);
            HuWinComKeyGet(inputs.v[0], inputs.v[1], inputs.v[2], inputs.v[3]);
            break;
        case 1:
            for (i = 0; i < presses; i++) {
                inputs.v[pad] = 0x400;
                HuWinComKeyWait(inputs.v[0], inputs.v[1], inputs.v[2], inputs.v[3], lucky7_TextSpeeds[lucky7_ComTextSpeed]);
            }
            inputs.v[pad] = -0x8000;
            HuWinComKeyWait(inputs.v[0], inputs.v[1], inputs.v[2], inputs.v[3], lucky7_TextSpeeds[lucky7_ComTextSpeed]);
            break;
    }
    return HuWinChoiceWait(window, 1, 1);
}

const Lucky7Files lucky7_NumberFile = { { 0x64000C, 0x64000D, 0x64000E, 0x64000F, 0x640010, 0x640011 } };

const Lucky7Win4 lucky7_ChoiceInputs = { { 0, 0, 0, 0 } };

const Lucky7Win4 lucky7_ChoicePadBits = { { 1, 2, 4, 8 } };

void lucky7_CoinRainUpdate(void);
void lucky7_CoinMove(s16 model);
extern s32 lucky7_CoinModelFile[];
s16 HmfAnimRead(HmfData *, s32, char *);
void HuParticleSetup(s16, s32, s32, void (*)(s16));

// Start the falling coins for a win on seven.
void lucky7_CoinRainStart(void) {
    s16 i;
    s16 model;

    for (i = 0; i < 4; i++) {
        model = ModelRead3(lucky7_CoinModelFile[i], 0x2A9);
        lucky7_CoinModel[i] = model;
        HmfAnimFrameSet(HmfAnimRead(HmfModelData[model].hmf, 0xB0048, "e268p01_I8"), i * 2);
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelObjAllAttrChange(model, 0x20000, 0x20000);
        Hu3DModelRemakeStatic(model);
        Hu3DModelVtxBufferCopy(model);
        Hu3DModelDynamicFree(model);
        HuParticleSetup(model, -1, 0, lucky7_CoinMove);
    }
    omAddObj(10, 10, 10, -1, (void (*)(omObjData *))lucky7_CoinRainUpdate);
}

// Drop new coins at intervals.
void lucky7_CoinRainUpdate(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        if (((lucky7_CoinFrame + i) & 7) == 0) {
            lucky7_CoinSpawn(lucky7_CoinModel[i]);
        }
    }
    lucky7_CoinFrame++;
}

// Start one coin at the top of the screen.
void lucky7_CoinSpawn(s16 model) {
    FallParticle *coin;
    HmfData *hmf;
    s16 count;
    s16 i;
    f32 x;

    hmf = HmfModelData[model].hmf;
    coin = ((FallParticleOwner *)HmfModelData[model].unkBC)->list;
    count = hmf->unk1A;
    for (i = 0; i < count; i++, coin++) {
        x = coin->pos.y;
        if (x <= 0.0f) {
            x = (u8)(rand8() % 200) + -450.0f;
            coin->pos.x = x;
            coin->pos.y = 1000.0f;
            coin->pos.z = (rand8() * 125 >> 5) - 500;
            x = ((s32)((u32)(rand8() * 5) >> 7) - 5);
            coin->vel.x = x / 2.0f;
            coin->vel.y = 0.0f;
            coin->vel.z = ((s32)((u32)(rand8() * 5) >> 7) - 5) / 2.0f;
            coin->life = 5.0f;
            return;
        }
    }
}

// Move the falling coins.
void lucky7_CoinMove(s16 model) {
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
            p->pos.y = (p->vel.y - 10.0f) + p->pos.y;
            p->pos.z += p->vel.z;
        } else {
            p->life = 0.0f;
        }
    }
}
