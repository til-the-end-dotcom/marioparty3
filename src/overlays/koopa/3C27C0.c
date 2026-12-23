#include "common.h"
#include "../ovl_80_shared_board/ECA50.h"
#include "../ovl_80_shared_board/106A50.h"
#include "../ovl_80_shared_board/FA250.h"
#include "../ovl_80_shared_board/F5B90.h"
#include "../ovl_80_shared_board/101840.h"
#include "../ovl_80_shared_board/105D50.h"
#include "../ovl_80_shared_board/10C230.h"
#include "../ovl_80_shared_board/FFB10.h"
#include "../ovl_80_shared_board/113520.h"
#include "koopaEvent.h"

void HuWinInit(void);
void koopaEvent_Main(void);
void koopaEvent_WatchEnd(omObjData *);
void koopaEvent_InitBoard(void);
void koopaEvent_InitView(void);
void koopaEvent_StatusShow(void);
s32 koopaEvent_SuitGive(void);
s32 koopaEvent_PhoneGive(void);
s32 koopaEvent_SlowAll(void);
s32 koopaEvent_ReverseAll(void);
s32 koopaEvent_SpaceShuffle(void);
s32 koopaEvent_CoinShare(void);
s32 koopaEvent_Leave(void);
s32 koopaEvent_CoinTake(void);
s32 koopaEvent_CoinTakeAll(void);

extern s16 koopaEvent_PlayerNoLow;
extern Object *koopaEvent_Model;
extern char koopaEvent_NumStr[];

extern u8 koopaEvent_BoardNo;
extern s32 koopaEvent_PlayerNo;
extern u32 D_800D2094_main;
extern s32 koopaEvent_Unused;
extern omObjData *koopaEvent_RouletteObj;
extern s16 koopaEvent_Window[5][5];
extern s16 koopaEvent_LampSpr[2];
extern s16 koopaEvent_LampBmp;
extern s16 koopaEvent_FrameSpr;
extern s16 koopaEvent_FrameBmp;
extern s16 koopaEvent_TitleSpr;
extern s16 koopaEvent_TitleBmp;
extern s16 koopaEvent_PointerSpr;
extern s16 koopaEvent_PointerBmp;
extern s32 koopaEvent_Result;
extern s32 koopaEvent_StopOffset;
extern s32 koopaEvent_NothingF;
extern s16 koopaEvent_WindowX[];

//.data
void *koopaEvent_HelpWin = 0;

s32 koopaEvent_ResultMesList[] = {
    0x00004200,
    0x00004201,
    0x00004202,
    0x00004203,
    0x00004204,
    0x00004205,
    0x00004206,
    0x00004207,
    0x00004208,
    0x00004209,
};

KoopaEventRect koopaEvent_WindowRectList[] = {
    { 64, -206, 200, 20 },
    { 64, -186, 200, 20 },
    { 64, -166, 200, 20 },
    { 64, -146, 200, 20 },
    { 64, -126, 200, 20 }
};

u8 koopaEvent_PointerY = 94;
u8 koopaEvent_PointerFrameList[][2] = {
    { 1, 0 },
    { 9, 15 },
    { 11, 8 },
    { 13, 0 }
};
Vec koopaEvent_StartPos = { 0.0f, 0.0f, 2250.0f };
Vec koopaEvent_LeavePos = { 0.0f, 0.0f, -1000.0f };

UnkBowser2 koopaEvent_MotionList = {
    0x00000008, 0x000A0035, 0x000A0032, 0x000A0038,
    0x000A0040, 0x000A0043, 0x000A0041, 0x000A0042, 0x000A0044
};

void *koopaEvent_ResultFuncList[] = {
    koopaEvent_CoinTake,
    koopaEvent_CoinTakeAll,
    koopaEvent_SuitGive,
    koopaEvent_PhoneGive,
    koopaEvent_SlowAll,
    koopaEvent_ReverseAll,
    koopaEvent_SpaceShuffle,
    koopaEvent_CoinShare,
    koopaEvent_Leave,
    koopaEvent_Leave
};

u32 koopaEvent_CursorFXTime = 0;
s16 koopaEvent_SwapBlockSpaceList[] = { 90, 89, 87, 71, 70, 84, 85, 86, 62, 61, 58, 59, 60, -1 };
u16 koopaEvent_CoinCostList[2][3][4] = {
    { { 20, 20, 10, 10 },
      { 20, 20, 15, 15 },
      { 30, 30, 20, 20 } },
    { { 10, 10, 10, 10 },
      { 20, 20, 20, 20 },
      { 30, 30, 30, 30 } }
};

// Coins given to a player who has none, by stage of the game and rank. koopaEvent_CoinGiftGet
// reads it as row 2 of koopaEvent_CoinCostList, just past the end of that table.
s16 koopaEvent_CoinGiftList[][2] = {
    { 20, 20 },
    { 30, 30 },
    { 30, 30 },
    { 40, 40 },
    { 30, 40 },
    { 50, 50 },
    { 0, 0 }
};

//.text
void koopaEvent_CloseBoard(void);

void MBSprSetCloseAll(void);
void MBMotionEndShiftClose(void);
void func_800F27C4_shared_board(void);
void MBModelClose(void);

void MBModelInit(void);
void MBPlayerModelInit(void);
void MBSprSetInit(void);

void koopaEvent_SpellPlay(s32);

void MBPlayerMasuSwap(s16 playerNoOne, s16 playerNoTwo);

// Set up the board systems, the message data and the event.
void koopaEvent_OverlayMain(void) {
    s32 i;

    koopaEvent_BoardNo = GwSystem.current_board_index;
    koopaEvent_PlayerNo = GwSystem.playerIndexVisitingBowser;
    omInitObjMan(0x32, 0x32);
    koopaEvent_InitView();
    koopaEvent_InitBoard();
    MBModelShadowHeightSet(1000.0f);
    HuWinInit();
    MBStatusInit();
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        MBStatusPosSet(i, 0x1E, -0x32);
    }
    omAddPrcObj(koopaEvent_Main, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, koopaEvent_WatchEnd);
    MBMasuInit();
    MBMasuCreate(0x13, 0x23A);
    omSysObjInit();
}

// Play the roulette tick, at most once every four frames.
void koopaEvent_CursorFXPlay(void) {
    if (D_800D2094_main >= (koopaEvent_CursorFXTime + 4)) {
        HuAudFXPlay(0x104);
        koopaEvent_CursorFXTime = D_800D2094_main;
    }
}

extern u8 koopaEvent_KindList[];
void *MgPlayerMotionLoad(s32, s32, s32);

// Slide the roulette in, spin it, stop it and slide it out. work[0] is the state, work[1] the lit
// window, work[2] the window it stops on and work[3] a countdown. scale.x is the speed in windows
// per frame and scale.z the progress to the next window. After slowing down it moves one more
// step at a time until rot.y, koopaEvent_StopOffset, reaches 0. With koopaEvent_NothingF set the
// target is the "nothing" window, and otherwise it is never that window.
void koopaEvent_RouletteUpdate(omObjData *obj) {
    s16 *window;
    s32 i;
    s32 slot = 0;
    u16 speed;

    switch (obj->work[0]) {
        case 0:
            obj->trans.y += 16.0f;
            for (i = 0; i < 5; i++) {
                window = koopaEvent_Window[i];
                HuWinPosSet(window[0], window[1] + window[3] / 2, window[2] + window[4] / 2 + (s16)obj->trans.y);
            }
            if (koopaEvent_TitleSpr != -1) {
                HuSprPosSet(koopaEvent_TitleSpr, 0, koopaEvent_WindowX[0] + 0x64, (s32)obj->trans.y + koopaEvent_WindowX[1] + 0x32);
            }
            if (koopaEvent_FrameSpr != -1) {
                HuSprPosSet(koopaEvent_FrameSpr, 0, koopaEvent_WindowX[0] + 0x64, (s32)obj->trans.y + koopaEvent_WindowX[1] - 0x1E);
            }
            for (i = 0; i < 2; i++) {
                if (koopaEvent_LampSpr[i] != -1) {
                    HuSprPosSet(koopaEvent_LampSpr[i], 0, koopaEvent_WindowX[0] + i * 200, (s32)obj->trans.y + koopaEvent_WindowX[1] - 0x28);
                }
            }
            if (obj->trans.y >= 288.0f) {
                koopaEvent_CursorFXPlay();
                koopaEvent_HelpWin = MgPlayerMotionLoad(0x17, 0xC8, 1);
                obj->work[0] = 1;
                obj->scale.x = 0.5f;
                obj->scale.z = -1.0f;
                obj->scale.y = 0.0f;
                obj->work[1] = 0;
                obj->work[3] = 0;
                obj->trans.z = 0.0f;
                obj->rot.y = koopaEvent_StopOffset;
                if (koopaEvent_NothingF != 0) {
                    for (i = 0; i < 5; i++) {
                        if (koopaEvent_KindList[i] >= 8) {
                            slot = i - (s32)obj->rot.y;
                            break;
                        }
                    }
                    if (slot < 0) {
                        slot += 5;
                    } else {
                        slot %= 5;
                    }
                    obj->work[2] = slot;
                } else {
                    obj->work[2] = 0;
                }
                i = MBRand(100.0f);
                obj->mdlcnt = (i < 60) ? 20 : (i < 90) ? 14
                                                       : 8;
                obj->mtncnt = 0;
                koopaEvent_PointerCreate();
            }
            break;
        case 1:
            if (obj->trans.z == 0.0f) {
                if (GwPlayer[koopaEvent_PlayerNo].stat & 1) {
                    obj->trans.z = 1.0f;
                } else if (D_800C9520_main[GwPlayer[koopaEvent_PlayerNo].pad] & 0x8000) {
                    obj->trans.z = 1.0f;
                }
                if (obj->trans.z == 1.0f && koopaEvent_HelpWin != NULL) {
                    MBHelpWinKill(koopaEvent_HelpWin);
                    koopaEvent_HelpWin = NULL;
                }
                if (koopaEvent_NothingF == 0) {
                    for (i = 0;; i++) {
                        slot = i + obj->work[1];
                        if (slot < 0) {
                            slot += 5;
                        } else {
                            slot %= 5;
                        }
                        if (koopaEvent_KindList[slot] < 8) {
                            slot -= (s32)obj->rot.y;
                            if (slot < 0) {
                                slot += 5;
                            } else {
                                slot %= 5;
                            }
                            break;
                        }
                    }
                    obj->work[2] = slot;
                }
            }
            if (obj->mtncnt != 0) {
                obj->scale.x = obj->mdlcnt / 100.0f;
            }
            obj->scale.z += obj->scale.x;
            if (obj->scale.z >= 1.0f) {
                if (obj->work[3] != 0 && obj->scale.x <= 0.08f) {
                    obj->work[3]--;
                }
                obj->scale.z -= 1.0f;
                if (obj->scale.y == 0.0f) {
                    obj->work[1] = (obj->work[1] + 1) % 5;
                } else {
                    obj->work[1]--;
                    if (obj->work[1] >= 0x80) {
                        obj->work[1] = 4;
                    }
                }
                koopaEvent_CursorFXPlay();
            }
            for (i = 0; i < 5; i++) {
                window = koopaEvent_Window[i];
                if (i == obj->work[1]) {
                    HuWinBGColSet(window[0], 0, 0xC8, 0);
                    HuWinBGTPLvlSet(window[0], 0x100);
                    HuWinPriSet(window[0], 0x2328);
                } else {
                    HuWinBGColSet(window[0], 0x40, 0x40, 0x80);
                    HuWinBGTPLvlSet(window[0], 0);
                    HuWinPriSet(window[0], 0x2710);
                }
            }
            if (obj->trans.z != 0.0f) {
                if (obj->work[1] == obj->work[2] || obj->scale.x < 1.0f) {
                    if (obj->mtncnt == 0) {
                        obj->scale.x -= 0.01f;
                    }
                }
            }
            if (obj->scale.x <= 0.08f || obj->mtncnt != 0) {
                if (obj->mtncnt == 0) {
                    obj->scale.x = 0.08f;
                }
                if (obj->work[1] == obj->work[2] && obj->work[3] == 0 && obj->scale.z + obj->scale.x >= 1.0f) {
                    if ((obj->rot.y > 0.0f ? obj->rot.y : 0.0f - obj->rot.y) <= 0.5f) {
                        HuAudFXPlay(0x105);
                        switch (koopaEvent_KindList[obj->work[2]]) {
                            case 0:
                            case 2:
                            case 3:
                            case 8:
                            case 9:
                                MBPlayerVibrate(koopaEvent_PlayerNoLow, 2);
                                break;
                            case 1:
                                MBPlayerVibrate(0, 2);
                                MBPlayerVibrate(1, 2);
                                MBPlayerVibrate(2, 2);
                                MBPlayerVibrate(3, 2);
                                break;
                            case 4:
                            case 5:
                                MBPlayerVibrate(0, 3);
                                MBPlayerVibrate(1, 3);
                                MBPlayerVibrate(2, 3);
                                MBPlayerVibrate(3, 3);
                                break;
                            case 6:
                                MBPlayerVibrate(0, 4);
                                MBPlayerVibrate(1, 4);
                                MBPlayerVibrate(2, 4);
                                MBPlayerVibrate(3, 4);
                                break;
                            case 7:
                                MBPlayerVibrate(0, 5);
                                MBPlayerVibrate(1, 5);
                                MBPlayerVibrate(2, 5);
                                MBPlayerVibrate(3, 5);
                                break;
                        }
                        obj->work[0] = 2;
                        obj->work[3] = 0x3C;
                        HuWinMesClear(koopaEvent_Window[obj->work[1]][0]);
                        if (koopaEvent_KindList[obj->work[1]] == 0) {
                            HuWinInsertMesSet(koopaEvent_Window[obj->work[1]][0], (u32)koopaEvent_NumStr, 0);
                            HuWinInsertMesSizeSet((u32)koopaEvent_NumStr, 0);
                        }
                        HuWinMesSet(koopaEvent_Window[obj->work[1]][0], koopaEvent_ResultMesList[koopaEvent_KindList[obj->work[1]]], -2, 4);
                        HuWinMesColSet(koopaEvent_Window[obj->work[1]][0], 1);
                        HuWinMesPalFirstSet(koopaEvent_Window[obj->work[1]][0], 0xA0, 0xA0, 0xA0);
                        HuWinBGColSet(koopaEvent_Window[obj->work[1]][0], 0xFE, 0xFF, 0xD0);
                        HuWinMesSpeedSet(koopaEvent_Window[obj->work[1]][0], 0);
                    } else {
                        obj->mtncnt = 1;
                        if (obj->rot.y >= 0.5f) {
                            obj->rot.y -= 1.0f;
                            obj->work[2] = (obj->work[2] + 1) % 5;
                        } else {
                            obj->rot.y += 1.0f;
                            obj->scale.y = 1.0f;
                            obj->work[2]--;
                            if (obj->work[2] >= 0x80) {
                                obj->work[2] = 4;
                            }
                        }
                    }
                }
            }
            break;
        case 2:
            if (obj->work[3] == 0) {
                obj->work[0] = 4;
                koopaEvent_PointerKill();
            } else {
                obj->work[3]--;
                obj->rot.z += 1.0f;
                if (obj->rot.z >= 13.0f) {
                    obj->rot.z -= 13.0f;
                }
            }
            break;
        case 3:
            break;
        case 4:
            obj->trans.y -= 32.0f;
            for (i = 0; i < 5; i++) {
                window = koopaEvent_Window[i];
                HuWinPosSet(window[0], window[1] + window[3] / 2, window[2] + window[4] / 2 + (s16)obj->trans.y);
            }
            if (koopaEvent_TitleSpr != -1) {
                HuSprPosSet(koopaEvent_TitleSpr, 0, koopaEvent_WindowX[0] + 0x64, (s32)obj->trans.y + koopaEvent_WindowX[1] + 0x32);
            }
            if (koopaEvent_FrameSpr != -1) {
                HuSprPosSet(koopaEvent_FrameSpr, 0, koopaEvent_WindowX[0] + 0x64, (s32)obj->trans.y + koopaEvent_WindowX[1] - 0x1E);
            }
            for (i = 0; i < 2; i++) {
                if (koopaEvent_LampSpr[i] != -1) {
                    HuSprPosSet(koopaEvent_LampSpr[i], 0, koopaEvent_WindowX[0] + i * 200, (s32)obj->trans.y + koopaEvent_WindowX[1] - 0x28);
                }
            }
            if (obj->trans.y <= 0.0f) {
                koopaEvent_Result = koopaEvent_KindList[obj->work[2]];
                koopaEvent_RouletteKill();
            }
            break;
    }
    if (koopaEvent_PointerSpr != -1) {
        for (i = 0; !(obj->rot.z < *(s8 *)koopaEvent_PointerFrameList[i]); i++) {
        }
        HuSprPosSet(koopaEvent_PointerSpr, 0, (s8)koopaEvent_PointerFrameList[i][1] + 0x32, koopaEvent_PointerY + obj->work[1] * 20);
    }
}

// Outcome the roulette landed on.
s32 koopaEvent_ResultGet(void) {
    return koopaEvent_Result;
}

// Returns a value nothing sets.
s32 koopaEvent_UnusedGet(void) {
    return koopaEvent_Unused;
}

// State of the roulette, or -1 if there is none.
s32 koopaEvent_RouletteStateGet(void) {
    if (koopaEvent_RouletteObj == NULL) {
        return -1;
    }
    return koopaEvent_RouletteObj->work[0];
}

// Mark every window and sprite as not created.
void koopaEvent_RouletteInit(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(koopaEvent_Window); i++) {
        koopaEvent_Window[i][0] = -1;
    }

    koopaEvent_RouletteObj = NULL;

    for (i = 0; i < ARRAY_COUNT(koopaEvent_LampSpr); i++) {
        koopaEvent_LampSpr[i] = -1;
    }

    koopaEvent_LampBmp = -1;
    koopaEvent_FrameBmp = -1;
    koopaEvent_FrameSpr = -1;
    koopaEvent_TitleBmp = -1;
    koopaEvent_TitleSpr = -1;
    koopaEvent_PointerBmp = -1;
    koopaEvent_PointerSpr = -1;
    koopaEvent_Result = -1;
    koopaEvent_HelpWin = 0;
}

// Free the pointer sprite.
void koopaEvent_PointerKill(void) {
    if (koopaEvent_PointerSpr != -1) {
        HuSprGrpKill(koopaEvent_PointerSpr);
        koopaEvent_PointerSpr = -1;
    }
    if (koopaEvent_PointerBmp != -1) {
        HuSprKill(koopaEvent_PointerBmp);
        koopaEvent_PointerBmp = -1;
    }
}

// Free the windows, the object and the sprites.
void koopaEvent_RouletteKill(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(koopaEvent_Window); i++) {
        s16 *window = koopaEvent_Window[i];
        if (window[0] != -1) {
            HuWinKill(window[0]);
            window[0] = -1;
        }
    }

    if (koopaEvent_HelpWin != 0) {
        MBHelpWinKill(koopaEvent_HelpWin);
        koopaEvent_HelpWin = 0;
    }

    if (koopaEvent_RouletteObj != NULL) {
        omDelObj(koopaEvent_RouletteObj);
        koopaEvent_RouletteObj = NULL;
    }

    if (koopaEvent_TitleSpr != -1) {
        HuSprGrpKill(koopaEvent_TitleSpr);
        koopaEvent_TitleSpr = -1;
    }

    if (koopaEvent_TitleBmp != -1) {
        HuSprKill(koopaEvent_TitleBmp);
        koopaEvent_TitleBmp = -1;
    }

    if (koopaEvent_FrameSpr != -1) {
        HuSprGrpKill(koopaEvent_FrameSpr);
        koopaEvent_FrameSpr = -1;
    }

    if (koopaEvent_FrameBmp != -1) {
        HuSprKill(koopaEvent_FrameBmp);
        koopaEvent_FrameBmp = -1;
    }

    for (i = 0; i < ARRAY_COUNT(koopaEvent_LampSpr); i++) {
        if (koopaEvent_LampSpr[i] != -1) {
            HuSprGrpKill(koopaEvent_LampSpr[i]);
            koopaEvent_LampSpr[i] = -1;
        }
    }

    if (koopaEvent_LampBmp != -1) {
        HuSprKill(koopaEvent_LampBmp);
        koopaEvent_LampBmp = -1;
    }

    koopaEvent_PointerKill();
}

// Create the title, frame and lamp sprites. The lamps are red, except on 1 in 5 visits with a
// result, where they hint at koopaEvent_StopOffset: blue for 0, yellow for 1 or -1, else red.
void koopaEvent_SpritesCreate(void) {
    s32 randVal;
    s32 offset;
    void *data;
    s32 i;

    if (koopaEvent_TitleSpr == -1) {
        koopaEvent_TitleSpr = HuSprGrpCreate(1, 5);
        data = DataRead(0x1301EB);
        koopaEvent_TitleBmp = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(koopaEvent_TitleSpr, 0, koopaEvent_TitleBmp, 0);
        HuSprPriSet(koopaEvent_TitleSpr, 0, 0x4770);
        HuSprAttrSet(koopaEvent_TitleSpr, 0, 0x1000);
        HuSprPosSet(koopaEvent_TitleSpr, 0, koopaEvent_WindowX[0] + 0x64, koopaEvent_WindowX[1] + 0x32);
        HuSprColorSet(koopaEvent_TitleSpr, 0, 0, 0, 0);
        koopaEvent_FrameSpr = HuSprGrpCreate(1, 5);
        data = DataRead(0x1301E9);
        koopaEvent_FrameBmp = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(koopaEvent_FrameSpr, 0, koopaEvent_FrameBmp, 0);
        HuSprPriSet(koopaEvent_FrameSpr, 0, 0x4770);
        HuSprAttrSet(koopaEvent_FrameSpr, 0, 0x1000);
        HuSprPosSet(koopaEvent_FrameSpr, 0, koopaEvent_WindowX[0] + 0x64, koopaEvent_WindowX[1] - 0x1E);
        data = DataRead(0x130260);
        koopaEvent_LampBmp = HuSprResRead(data);
        DataClose(data);
        randVal = MBRand(5.0f);
        for (i = 0; i < ARRAY_COUNT(koopaEvent_LampSpr); i++) {
            koopaEvent_LampSpr[i] = HuSprGrpCreate(1, 5);
            HuSprResSet(koopaEvent_LampSpr[i], 0, koopaEvent_LampBmp, 1);
            HuSprPriSet(koopaEvent_LampSpr[i], 0, 0x4770);
            HuSprAttrSet(koopaEvent_LampSpr[i], 0, 0x1000);
            HuSprPosSet(koopaEvent_LampSpr[i], 0, koopaEvent_WindowX[0] + (i * 0xC8), (koopaEvent_WindowX[1] - 0x28));
            if ((randVal == 0) && (koopaEvent_NothingF == 0)) {
                offset = koopaEvent_StopOffset;
                if (offset == 0) {
                    HuSprColorSet(koopaEvent_LampSpr[i], 0, 0, 0, 0xFF);
                } else {
                    if (offset < 0) {
                        offset = -offset;
                    }
                    if (offset < 2) {
                        HuSprColorSet(koopaEvent_LampSpr[i], 0, 0xFF, 0xFF, 0);
                    } else {
                        HuSprColorSet(koopaEvent_LampSpr[i], 0, 0xFF, 0, 0);
                    }
                }
            } else {
                HuSprColorSet(koopaEvent_LampSpr[i], 0, 0xFF, 0, 0);
            }
        }
    }
}

// Create the pointer sprite.
void koopaEvent_PointerCreate(void) {
    void *data;

    if (koopaEvent_PointerSpr == -1) {
        koopaEvent_PointerSpr = HuSprGrpCreate(1, 5);
        data = DataRead(0x1301EA);
        koopaEvent_PointerBmp = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(koopaEvent_PointerSpr, 0, koopaEvent_PointerBmp, 0);
        HuSprPriSet(koopaEvent_PointerSpr, 0, 0x100);
        HuSprAttrSet(koopaEvent_PointerSpr, 0, 0x1000);
        HuSprPosSet(koopaEvent_PointerSpr, 0, 0x32, koopaEvent_PointerY);
    }
}

// Returns 1 on Chilly Waters when two or more players stand on the listed spaces.
s32 koopaEvent_SwapBlocked(void) {
    s32 count;
    GW_PLAYER *player;
    s32 i, j;

    if (GwSystem.current_board_index == CHILLY_WATERS) {
        for (count = 0, i = 0; i < MB_MAX_PLAYERS; i++) {
            player = MBPlayerGet(i);
            for (j = 0; koopaEvent_SwapBlockSpaceList[j] != -1; j++) {
                if (MBMasuLinkMasuIdGet(player->clink, player->cidx) == koopaEvent_SwapBlockSpaceList[j]) {
                    count++;
                    break;
                }
            }
        }
        if (count < 2) {
            return 0;
        } else {
            return 1;
        }
    }
    return 0;
}

const char koopaEvent_NumFormat[] = "%d";
const char koopaEvent_EmptyStr[] = "";

void MBArrayShuffle(u8 *arr, s32 count);
void koopaEvent_RouletteUpdate(omObjData *obj);
s32 koopaEvent_CoinCostGet(s32 kind, s32 playerNo);

// Choose the five outcomes, how far the roulette slips and whether it lands on "nothing", then
// create it. Outcomes are indexes into koopaEvent_ResultFuncList.
void koopaEvent_RouletteCreate(void) {
    u8 order[8];
    u8 kind[5];
    KoopaEventRect *rect = koopaEvent_WindowRectList;
    s16 *window;
    s32 roll;
    s32 i;

    i = MBRand(256.0f);
    if (i < 70) {
        koopaEvent_StopOffset = 0;
    } else if (i < 115) {
        koopaEvent_StopOffset = 1;
    } else if (i < 160) {
        koopaEvent_StopOffset = 2;
    } else if (i < 185) {
        koopaEvent_StopOffset = 3;
    } else if (i < 200) {
        koopaEvent_StopOffset = 4;
    } else if (i < 225) {
        koopaEvent_StopOffset = -1;
    } else if (i < 240) {
        koopaEvent_StopOffset = -2;
    } else {
        koopaEvent_StopOffset = -3;
    }
    if (MBRand(70.0f) == 0) {
        koopaEvent_NothingF = 1;
    } else {
        koopaEvent_NothingF = 0;
    }
    for (i = 0; i < 5; i++) {
        window = koopaEvent_Window[i];
        window[1] = rect[i].x;
        window[2] = rect[i].y;
        window[3] = rect[i].w;
        window[4] = rect[i].h;
        window[0] = HuWinCreate(window[1] + window[3] / 2, window[2] + window[4] / 2, window[3], window[4], 0, 4);
        HuWinStub(window[0]);
        HuWinCenterPointSet(window[0], window[3] / 2, window[4] / 2);
        HuWinBGTPLvlSet(window[0], 0);
        switch (i) {
            case 0:
            case 1:
                kind[i] = 0;
                break;
            case 2:
                kind[i] = MBRand(2.0f) + 8;
                break;
            case 3:
            case 4:
            retry:
                roll = MBRand(100.0f);
                if (roll < 20) {
                    if (i == 4 && kind[3] == 1) {
                        goto retry;
                    }
                    kind[i] = 1;
                } else if (roll < 60) {
                    if (i == 4 && kind[3] >= 2 && kind[3] < 4) {
                        goto retry;
                    }
                    kind[i] = MBRand(2.0f) + 2;
                } else if (roll < 90) {
                    if (i == 4 && kind[3] >= 4 && kind[3] < 6) {
                        goto retry;
                    }
                    kind[i] = MBRand(2.0f) + 4;
                } else {
                    if (i == 4 && kind[3] >= 6 && kind[3] < 8) {
                        goto retry;
                    }
                    kind[i] = MBRand(2.0f) + 6;
                    if (kind[i] == 6 && koopaEvent_SwapBlocked() != 0) {
                        goto retry;
                    }
                }
                break;
        }
    }
    MBArrayShuffle(order, 4);
    for (i = 0; i < 5; i++) {
        koopaEvent_KindList[i] = kind[order[i]];
    }
    for (i = 0; i < 5; i++) {
        window = koopaEvent_Window[i];
        if (koopaEvent_KindList[i] == 0) {
            sprintf(koopaEvent_NumStr, koopaEvent_NumFormat, koopaEvent_CoinCostGet(0, koopaEvent_PlayerNo));
            HuWinInsertMesSet(window[0], (u32)koopaEvent_NumStr, 0);
            HuWinInsertMesSizeSet((u32)koopaEvent_NumStr, 0);
        }
        HuWinMesSet(window[0], koopaEvent_ResultMesList[koopaEvent_KindList[i]], -2, 4);
        HuWinMesSpeedSet(window[0], 0);
    }
    koopaEvent_RouletteObj = omAddObj(0x8000, 0, 0, -1, koopaEvent_RouletteUpdate);
    koopaEvent_RouletteObj->work[0] = 3;
    koopaEvent_RouletteObj->trans.y = 0.0f;
    koopaEvent_RouletteObj->rot.z = 0.0f;
    koopaEvent_SpritesCreate();
}

// Start the roulette.
void koopaEvent_RouletteStart(void) {
    koopaEvent_RouletteObj->work[0] = 0;
}

// Coins the player pays (kind 0) or every player pays (kind 1), by stage of the game and the
// visiting player's rank.
s32 koopaEvent_CoinCostGet(s32 kind, s32 playerNo) {
    s32 turnTier;
    s32 playerRank;

    turnTier = BoardGetTurnTier(CUR_TURN);
    playerRank = BoardPlayerRankCalc(playerNo);
    return koopaEvent_CoinCostList[kind][turnTier][playerRank];
}

// Coins given to a player who has none.
s32 koopaEvent_CoinGiftGet(s32 playerIndex) {
    s32 turnTier;
    s32 playerRank;

    turnTier = BoardGetTurnTier(CUR_TURN);
    playerRank = BoardPlayerRankCalc(playerIndex);
    return koopaEvent_CoinCostList[2][turnTier][playerRank];
}

// Bring up the visiting player's status, then wait.
void koopaEvent_StatusShow(void) {
    MBStatusDuelRivalSet(koopaEvent_PlayerNo);
    MBStatusDispMoveSet(0x18);
    MBStatusDuelRivalSet(-1);
    HuPrcSleep(20);
}

// Bring up the visiting player's status.
void koopaEvent_StatusShowNoWait(void) {
    MBStatusDuelRivalSet(koopaEvent_PlayerNo);
    MBStatusDispMoveSet(0x18);
    MBStatusDuelRivalSet(-1);
}

// Outcome: the player pays coins.
s32 koopaEvent_CoinTake(void) {
    s32 cost;

    cost = koopaEvent_CoinCostGet(0, koopaEvent_PlayerNo);
    sprintf(koopaEvent_NumStr, koopaEvent_NumFormat, cost);
    if (GwPlayer[koopaEvent_PlayerNo].coin >= cost) {
        MBWinInsertOpen(0x420D, koopaEvent_NumStr, 0, 0, 0, 0);
    } else {
        MBWinInsertOpen(0x420E, koopaEvent_NumStr, 0, 0, 0, 0);
    }

    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    koopaEvent_StatusShow();
    MBMotionShiftSet(koopaEvent_Model, 2, 0, 5, 0);
    MBMotionEndShiftSet(koopaEvent_Model, -1, 2);
    HuPrcSleep(14);
    HuAudFXPlay(0x29F);
    MBCoinTakeCreate(koopaEvent_PlayerNo, -cost);
    MBPlayerVibrate(koopaEvent_PlayerNoLow, 3);
    HuPrcSleep(30);
    MBWinOpen(0x420F);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    return 0;
}

// Outcome: every player pays coins.
s32 koopaEvent_CoinTakeAll(void) {
    s32 cost;
    s32 coinsLeft;
    s32 mostLeft;
    s32 soundPlayer;
    s32 i;

    cost = koopaEvent_CoinCostGet(1, koopaEvent_PlayerNo);
    sprintf(koopaEvent_NumStr, koopaEvent_NumFormat, cost);
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (GwPlayer[i].coin < cost) {
            break;
        }
    }

    if (i == 4) {
        MBWinInsertOpen(0x4210, koopaEvent_NumStr, 0, 0, 0, 0);
    } else {
        MBWinInsertOpen(0x4211, koopaEvent_NumStr, 0, 0, 0, 0);
    }

    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    MBStatusDispMoveSet(0);
    HuPrcSleep(20);
    MBMotionShiftSet(koopaEvent_Model, 2, 0, 5, 0);
    MBMotionEndShiftSet(koopaEvent_Model, -1, 2);
    HuPrcSleep(14);
    HuAudFXPlay(0x29F);
    mostLeft = -10000;
    soundPlayer = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        coinsLeft = GwPlayer[i].coin - cost;
        if (mostLeft < coinsLeft) {
            mostLeft = coinsLeft;
            soundPlayer = i;
        }
    }
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        MBCoinTakeCreateSound(i, -cost, i == soundPlayer);
        MBPlayerVibrate(i, 3);
    }

    HuPrcSleep(30);
    MBWinOpen(0x420F);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    return 0;
}

UnkBoard8 *MBSprSetCreate(s16 memberNum, s16 type);
void MBSprSetKill(UnkBoard8* set);
s32 MBItemFindEmpty(s32 playerNo);
void koopaEvent_StatusShowNoWait(void);

// Outcome: a Bowser Suit. Returns 1 if the player has no room.
s32 koopaEvent_SuitGive(void) {
    UnkBoard8 *spr;
    void *data;
    s32 i;
    f32 scale;

    MBWinOpen(0x4212);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    if (MBItemFindEmpty(koopaEvent_PlayerNo) == -1) {
        koopaEvent_StatusShow();
        MBWinOpen(0x4213);
        MBWinWaitForPlayer(koopaEvent_PlayerNo);
        MBWinCloseKill();
        HuAudFXPlay(0x29E);
        MBMotionShiftSet(koopaEvent_Model, 4, 0, 20, 0);
        MBModelMotionWait(koopaEvent_Model);
        MBMotionShiftSet(koopaEvent_Model, 7, 0, 5, 2);
        HuPrcSleep(10);
        return 1;
    }
    spr = MBSprSetCreate(1, 0);
    data = DataRead(0x21003A);
    spr->model[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(spr->spriteGroup, 0, spr->model[0], 0);
    HuSprAttrReset(spr->spriteGroup, 0, 0xFFFF);
    HuSprAttrSet(spr->spriteGroup, 0, 0x1000);
    HuSprPriSet(spr->spriteGroup, 0, 0x1000);
    HuSprPosSet(spr->spriteGroup, 0, 160, -32);
    koopaEvent_StatusShowNoWait();
    for (i = 0; i <= 120; i += 4) {
        HuSprPosSet(spr->spriteGroup, 0, 160, i - 32);
        HuPrcVSleep();
    }
    HuPrcSleep(15);
    for (i = 0; i < 70; i += 5) {
        HuSprPosSet(spr->spriteGroup, 0, sindf(i) * 90.0f + 160.0f, sindf(i + 90) * 50.0f + 38.0f);
        HuSprAlphaSet(spr->spriteGroup, 0, 256 - i * 2);
        scale = 1.0f - i / 140.0f;
        HuSprScaleSet(spr->spriteGroup, 0, scale, scale);
        HuPrcVSleep();
    }
    MBSprSetKill(spr);
    HuAudFXPlay(0x10);
    GwPlayer[koopaEvent_PlayerNo].itemNo[MBItemFindEmpty(koopaEvent_PlayerNo)] = 13;
    MBStatusItemIconSprReinit(koopaEvent_PlayerNo);
    MBWinOpen(0x420F);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    return 0;
}

// Outcome: a Bowser Phone, sometimes two. Returns 1 if the player has no room.
s32 koopaEvent_PhoneGive(void) {
    UnkBoard8 *spr;
    void *data;
    s32 i;
    f32 scale;

    MBWinOpen(0x4214);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    if (MBItemFindEmpty(koopaEvent_PlayerNo) == -1) {
        koopaEvent_StatusShow();
        MBWinOpen(0x4215);
        MBWinWaitForPlayer(koopaEvent_PlayerNo);
        MBWinCloseKill();
        HuAudFXPlay(0x29E);
        MBMotionShiftSet(koopaEvent_Model, 4, 0, 20, 0);
        MBModelMotionWait(koopaEvent_Model);
        MBMotionShiftSet(koopaEvent_Model, 7, 0, 5, 2);
        HuPrcSleep(10);
        return 1;
    }
    spr = MBSprSetCreate(1, 0);
    data = DataRead(0x210034);
    spr->model[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(spr->spriteGroup, 0, spr->model[0], 0);
    HuSprAttrReset(spr->spriteGroup, 0, 0xFFFF);
    HuSprAttrSet(spr->spriteGroup, 0, 0x1000);
    HuSprPriSet(spr->spriteGroup, 0, 0x1000);
    HuSprPosSet(spr->spriteGroup, 0, 160, -32);
    koopaEvent_StatusShowNoWait();
    for (i = 0; i <= 120; i += 4) {
        HuSprPosSet(spr->spriteGroup, 0, 160, i - 32);
        HuPrcVSleep();
    }
    HuPrcSleep(15);
    for (i = 0; i < 70; i += 5) {
        HuSprPosSet(spr->spriteGroup, 0, sindf(i) * 90.0f + 160.0f, sindf(i + 90) * 50.0f + 38.0f);
        HuSprAlphaSet(spr->spriteGroup, 0, 256 - i * 2);
        scale = 1.0f - i / 140.0f;
        HuSprScaleSet(spr->spriteGroup, 0, scale, scale);
        HuPrcVSleep();
    }
    HuSprAttrSet(spr->spriteGroup, 0, 0x8000);
    HuAudFXPlay(0x10);
    GwPlayer[koopaEvent_PlayerNo].itemNo[MBItemFindEmpty(koopaEvent_PlayerNo)] = 7;
    MBStatusItemIconSprReinit(koopaEvent_PlayerNo);
    if (MBItemFindEmpty(koopaEvent_PlayerNo) != -1 && MBRand(10.0f) == 0) {
        MBWinOpen(0x4216);
        MBWinWaitForPlayer(koopaEvent_PlayerNo);
        MBWinCloseKill();
        HuSprAttrReset(spr->spriteGroup, 0, 0x8000);
        HuSprAlphaSet(spr->spriteGroup, 0, 256);
        for (i = 0; i <= 10; i++) {
            HuSprPosSet(spr->spriteGroup, 0, 160, 88);
            scale = i / 10.0f;
            HuSprScaleSet(spr->spriteGroup, 0, scale, scale);
            HuPrcVSleep();
        }
        HuPrcSleep(15);
        for (i = 0; i < 70; i += 5) {
            HuSprPosSet(spr->spriteGroup, 0, sindf(i) * 90.0f + 160.0f, sindf(i + 90) * 50.0f + 38.0f);
            HuSprAlphaSet(spr->spriteGroup, 0, 256 - i * 2);
            scale = 1.0f - i / 140.0f;
            HuSprScaleSet(spr->spriteGroup, 0, scale, scale);
            HuPrcVSleep();
        }
        HuSprAttrSet(spr->spriteGroup, 0, 0x8000);
        HuAudFXPlay(0x10);
        GwPlayer[koopaEvent_PlayerNo].itemNo[MBItemFindEmpty(koopaEvent_PlayerNo)] = 7;
        MBStatusItemIconSprReinit(koopaEvent_PlayerNo);
    }
    MBSprSetKill(spr);
    MBWinOpen(0x420F);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    return 0;
}

// Bowser casts, with an object that grows and shrinks over them.
void koopaEvent_SpellPlay(s32 file) {
    Object *model;
    f32 scale;
    f32 rot;
    s32 i;

    MBMotionShiftSet(koopaEvent_Model, 5, 0, 5, 0);
    model = MBModelFileCreate(file, -1, 1.0f, 0.0f, NULL);
    Hu3DModelAttrChange(model->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(model->omObj1->model[0], 0);
    HuVecCopy3F(&model->coords, &koopaEvent_Model->coords);
    model->coords.y += 200.0f;
    rot = 0.0f;
    for (scale = 1.0f, i = 0; scale < 12.0f; scale += 0.25, i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(HmfModelData[model->omObj1->model[0]].mtx, rot);
        rot += 20.0f;
        if (i == 5) {
            HuAudFXPlay(0x12D);
        }
        HuPrcVSleep();
    }
    for (i = 0; scale >= 1.0f; scale -= 0.25, i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(HmfModelData[model->omObj1->model[0]].mtx, rot);
        rot += 20.0f;
        if (i == 32) {
            HuAudFXPlay(0x13E);
        }
        HuPrcVSleep();
    }
    MBModelKill(model);
    MBModelMotionWait(koopaEvent_Model);
    MBMotionShiftSet(koopaEvent_Model, -1, 0, 5, 2);
}

// Outcome: everyone's dice are slowed.
s32 koopaEvent_SlowAll(void) {
    MBWinOpen(0x4217);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    koopaEvent_SpellPlay(0xB0036);
    MBWinOpen(0x4218);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    MBWinOpen(0x420F);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    func_800E4A94_shared_board();
    return 0;
}

// Outcome: everyone is reversed.
s32 koopaEvent_ReverseAll(void) {
    MBWinOpen(0x421A);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    koopaEvent_SpellPlay(0xB0037);
    MBWinOpen(0x421B);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    MBWinOpen(0x420F);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    func_800E4B18_shared_board();
    return 0;
}

// Outcome: the players swap spaces in pairs.
s32 koopaEvent_SpaceShuffle(void) {
    s32 first;
    s32 second;
    s32 a;
    s32 b;
    s32 i;

    MBWinOpen(0x421D);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    first = 0;
    MBWinCloseKill();
    koopaEvent_SpellPlay(0xB0038);
    second = MBRand(3.0f) + 1;
    MBPlayerMasuSwap(first, second);
    b = -1;
    a = -1;
    for (i = 0; i < 4; i++) {
        if ((i != first) & (i != second)) {
            if (a == -1) {
                a = i;
            } else {
                b = i;
            }
        }
    }
    MBPlayerMasuSwap(a, b);
    MBWinOpen(0x421E);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    MBWinOpen(0x420F);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    return 0;
}

// Process: give every player the average number of coins.
void koopaEvent_CoinShareProc(void) {
    s32 avg;
    s32 maxGain;
    s32 maxPlayer;
    s32 i;
    s32 isMax;

    avg = 0;
    for (i = 0; i < 4; i++) {
        avg += GwPlayer[i].coin;
    }
    HuAudFXPlay(0x152);
    avg /= 4;
    maxGain = 0;
    maxPlayer = 0;
    for (i = 0; i < 4; i++) {
        MBStatusPulseStart(i);
        if (maxGain < avg - GwPlayer[i].coin) {
            maxGain = avg - GwPlayer[i].coin;
            maxPlayer = i;
        }
    }
    for (i = 0; i < 60; i++) {
        MBStatusColorSet(0, i % 5);
        MBStatusColorSet(1, i % 5);
        MBStatusColorSet(2, i % 5);
        MBStatusColorSet(3, i % 5);
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        isMax = i == maxPlayer;
        MBCoinTakeCreateSound(i, -(GwPlayer[i].coin - avg), isMax);
    }
    for (i = 0; i < 30; i++) {
        MBStatusColorSet(0, i % 5);
        MBStatusColorSet(1, i % 5);
        MBStatusColorSet(2, i % 5);
        MBStatusColorSet(3, i % 5);
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        MBStatusColorSet(i, GwPlayer[i].color);
        MBStatusPulseStop(i);
    }
    omDelPrcObj(0);
}

void koopaEvent_CoinShareProc(void);

// Outcome: all coins are shared equally.
s32 koopaEvent_CoinShare(void) {
    s32 total = 0;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        total += GwPlayer[i].coin;
    }
    if (total < 4) {
        MBWinOpen(0x4220);
        MBWinWaitForPlayer(koopaEvent_PlayerNo);
        MBWinCloseKill();
        HuAudFXPlay(0x29E);
        MBMotionShiftSet(koopaEvent_Model, 4, 0, 20, 0);
        MBModelMotionWait(koopaEvent_Model);
        MBMotionShiftSet(koopaEvent_Model, 7, 0, 5, 2);
        HuPrcSleep(10);
        return 1;
    }
    MBWinOpen(0x421F);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    MBStatusDispMoveSet(0);
    HuPrcSleep(20);
    HuPrcChildLink(HuPrcCurrentGet(), omAddPrcObj(koopaEvent_CoinShareProc, 0x300, 0x2000, 0));
    koopaEvent_SpellPlay(0xB0039);
    HuPrcChildWait();
    MBWinOpen(0x4221);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    MBWinOpen(0x420F);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    return 0;
}

void MBVecDirGet(Vec *from, Vec *to, Vec *dir);
Process *MBPlayerPosMoveCreate(Vec *from, Vec *to, Vec *outVec, s32 interpolationTime);
Process *MBVecTurnCreate(Vec* from, Vec* to, Vec* out, s32 frames);

// Outcome: Bowser leaves without doing anything.
s32 koopaEvent_Leave(void) {
    Vec dir;
    s32 i;
    f32 scale;

    HuPrcSleep(15);
    MBMotionSet(koopaEvent_Model, 6, 2);
    Hu3DMotionSpeedSet(koopaEvent_Model->omObj1->model[0], 2.0f);
    MBVecDirGet(&koopaEvent_Model->coords, &koopaEvent_LeavePos, &dir);
    HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&koopaEvent_Model->rot, &dir, &koopaEvent_Model->rot, 10));
    HuPrcChildWait();
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&koopaEvent_Model->coords, &koopaEvent_LeavePos, &koopaEvent_Model->coords, 30));
    for (i = 0; i < 30; i++) {
        HuVecCopyXYZ(&koopaEvent_Model->scale, scale = 2.0f - i / 15.0f, scale, scale);
        HuPrcVSleep();
    }
    MBModelDispOff(koopaEvent_Model);
    MBWinOpen(0x4222);
    MBWinWaitForPlayer(koopaEvent_PlayerNo);
    MBWinCloseKill();
    return 1;
}

extern s32 koopaEvent_LaughF;

// Process: Bowser's visit from arrival to leaving.
void koopaEvent_Main(void) {
    s32 leftF = 0;

    Hu3DFogSet(0x3CA, 1000, 0, 0, 0);
    koopaEvent_Model = MBModelFileCreate(0xA002F, 9, 0.7f, 1.4f, (u32 *)&koopaEvent_MotionList);
    HuVecCopy3F(&koopaEvent_Model->coords, &koopaEvent_StartPos);
    HuVecCopyXYZ(&koopaEvent_Model->scale, 2.0f, 2.0f, 2.0f);
    if (MBRand(5.0f) == 0) {
        MBMotionSet(koopaEvent_Model, 7, 2);
        koopaEvent_LaughF = 1;
    } else {
        MBMotionSet(koopaEvent_Model, 1, 2);
        koopaEvent_LaughF = 0;
    }
    koopaEvent_RouletteInit();
    koopaEvent_RouletteCreate();
    HuAudSeqPlay(0x24);
    WipeCreateIn(3, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    if (koopaEvent_LaughF == 0) {
        HuPrcSleep(20);
        MBMotionShiftSet(koopaEvent_Model, -1, 0, 10, 2);
    } else {
        HuPrcSleep(20);
        MBMotionSet(koopaEvent_Model, 4, 4);
        Hu3DMotionTimeSet(koopaEvent_Model->omObj1->model[0], 1024.0f);
        while (!MBMotionStartCheck(koopaEvent_Model)) {
            HuPrcVSleep();
        }
        MBMotionShiftSet(koopaEvent_Model, -1, 0, 10, 2);
        HuPrcSleep(10);
        MBMotionShiftSet(koopaEvent_Model, 1, 0, 5, 2);
        HuPrcSleep(36);
        MBMotionShiftSet(koopaEvent_Model, -1, 0, 10, 2);
    }
    HuPrcSleep(10);
    HuAudFXPlay(0x29D);
    if (GwPlayer[koopaEvent_PlayerNo].coin == 0) {
        sprintf(koopaEvent_NumStr, koopaEvent_NumFormat, koopaEvent_CoinGiftGet(koopaEvent_PlayerNo));
        MBWinInsertOpen(0x420B, (s8 *)mbCharNameMesTbl[GwPlayer[koopaEvent_PlayerNo].chr], (u32)koopaEvent_NumStr, 0, 0, 0);
        MBWinWaitForPlayer(koopaEvent_PlayerNo);
        MBWinCloseKill();
        koopaEvent_StatusShow();
        MBMotionShiftSet(koopaEvent_Model, 2, 0, 5, 0);
        MBMotionEndShiftSet(koopaEvent_Model, -1, 2);
        HuPrcSleep(14);
        MBCoinTakeCreate(koopaEvent_PlayerNo, koopaEvent_CoinGiftGet(koopaEvent_PlayerNo));
        HuPrcSleep(30);
        MBWinOpen(0x420C);
        MBWinWaitForPlayer(koopaEvent_PlayerNo);
        MBWinCloseKill();
    } else {
        MBWinInsertOpen(0x420A, (s8 *)mbCharNameMesTbl[GwPlayer[koopaEvent_PlayerNo].chr], 0, 0, 0, 0);
        MBWinWaitForPlayer(koopaEvent_PlayerNo);
        MBWinCloseKill();
        MBMotionShiftSet(koopaEvent_Model, 2, 0, 5, 0);
        MBMotionEndShiftSet(koopaEvent_Model, -1, 2);
        HuPrcSleep(14);
        koopaEvent_RouletteStart();
        while (koopaEvent_RouletteObj != NULL) {
            HuPrcVSleep();
        }
        leftF = ((s32(*)(void))koopaEvent_ResultFuncList[koopaEvent_Result])();
    }
    if (leftF == 0) {
        HuAudFXPlay(0x29C);
        MBMotionShiftSet(koopaEvent_Model, 3, 0, 5, 2);
    }
    HuPrcSleep(20);
    D_800D530C_main = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Frees everything and leaves once the fade has finished.
void koopaEvent_ExitAfterFade(void) {
    if (WipeStatGet() == 0) {
        koopaEvent_BackClose();
        koopaEvent_CloseBoard();
        MBStatusClose();
        HuWinAllKill();
        MBMasuKill();
        MBMasuClose();
        omOvlReturnEx(1);
    }
}

// Start the fade out when the event asks for it.
void koopaEvent_WatchEnd(omObjData *obj) {
    if (D_800D530C_main != 0) {
        WipeCreateOut(3, 20);
        HuAudSeqFadeOut(60);
        obj->func = (void *)koopaEvent_ExitAfterFade;
    }
}

// Sets up the shared board systems.
void koopaEvent_InitBoard(void) {
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBSprSetInit();
}

// Frees the shared board systems.
void koopaEvent_CloseBoard(void) {
    MBSprSetCloseAll();
    MBMotionEndShiftClose();
    func_800F27C4_shared_board();
    MBModelClose();
}

// Set up the camera and background.
void koopaEvent_InitView(void) {
    Hu3DCamInit(1);
    MBBackDataInit((u32)hvq_data_ROM_START);
    MBBackLoad(2);
    MBCameraNearFarSet(100.0f, 10000.0f);
}

// Free the background.
void koopaEvent_BackClose(void) {
    MBBackKill();
    MBBackClose();
}
