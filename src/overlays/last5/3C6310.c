#include "common.h"
#include "../ovl_80_shared_board/FA250.h"

void MBModelInit(void);
void MBPlayerModelInit(void);
void MBMotionEndShiftInit(void);

void MBModelClose(void);
void MBMotionEndShiftClose(void);
void func_800F27C4_shared_board(void);

void MBStatusClose(void);

void MBStatusPosSet(s32, s16, s16);

typedef struct Last5Size {
    /* 0x00 */ s16 w;
    /* 0x02 */ s16 h;
} Last5Size;

#include "game/window.h"
#include "../ovl_80_shared_board/1006F0.h"
#include "../ovl_80_shared_board/106A50.h"
#include "../ovl_80_shared_board/113520.h"
#include "../ovl_80_shared_board/ECA50.h"
#include "last5.h"
void MBWinAnyInputTextWait(s16);

void MBModelShadowHeightSet(f32);
void MBStatusInit(void);
void func_800F7108_shared_board(void);


s32 MBRand(f32);
s32 BoardPlayerRankCalc(s32 player);

void MBDlgWinExecAny(s32, s32);

// Sets up the "last five turns" scene on the current board's background.
void Last5_OverlayMain(void) {
    s32 i;

    last5_BoardIndex = GwSystem.current_board_index;
    omInitObjMan(50, 50);
    Last5_BackInit();
    Last5_ModelInit();
    MBModelShadowHeightSet(1000.0f);
    HuWinInit();
    MBStatusInit();
    func_800F7108_shared_board();
    for (i = 0; i < 4; i++) {
        MBStatusPosSet(i, 30, -50);
    }
    omAddPrcObj(Last5_MainProc, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, Last5_ExitCheck);
}

// Creates a message window of a given size.
s16 Last5_WinCreate(Last5Size *size, s16 x, s16 y) {
    return HuWinPortraitCreate(-1, x, y, size->w, size->h, 0);
}

// Wait for the current player to answer the window.
void Last5_WinPromptWait(s16 window) {
    D_800CC69C_main[window].unk20 = 1;
    HuPrcVSleep();
    MBWinAnyInputTextWait(window);
}

// Opens a window showing a message with up to five inserted strings.
s16 Last5_MesCreate(s32 mess, u32 ins0, u32 ins1, u32 ins2, u32 ins3, u32 ins4, s16 x, s16 y) {
    Last5Size size;
    s16 window;

    if (ins0 != 0) {
        HuWinInsertMesSizeSet(ins0, 0);
    }
    if (ins1 != 0) {
        HuWinInsertMesSizeSet(ins1, 1);
    }
    if (ins2 != 0) {
        HuWinInsertMesSizeSet(ins2, 2);
    }
    if (ins3 != 0) {
        HuWinInsertMesSizeSet(ins3, 3);
    }
    if (ins4 != 0) {
        HuWinInsertMesSizeSet(ins4, 4);
    }
    HuWinMesMaxSizeGet(1, &size.w, mess);
    window = Last5_WinCreate(&size, x, y);
    if (ins0 != 0) {
        HuWinInsertMesSet(window, ins0, 0);
    }
    if (ins1 != 0) {
        HuWinInsertMesSet(window, ins1, 1);
    }
    if (ins2 != 0) {
        HuWinInsertMesSet(window, ins2, 2);
    }
    if (ins3 != 0) {
        HuWinInsertMesSet(window, ins3, 3);
    }
    if (ins4 != 0) {
        HuWinInsertMesSet(window, ins4, 4);
    }
    HuWinMesSet(window, mess, -1, -1);
    HuWinPortraitOpen(window);
    MBWinAnyInputTextWait(window);
    return window;
}

// Close and remove a window.
void Last5_WinClose(s16 window) {
    HuWinPortraitClose(window, 0);
    HuWinKill(window);
}

// Pulses the title picture, then fades both pictures out.
void Last5_TitlePulse(omObjData *obj) {
    f32 scale;

    obj->work[0]++;
    obj->rot.x += 30.0f;
    obj->scale.x = scale = sindf(obj->rot.x) + 1.0f;
    HuSprScaleSet(last5_TitleSprites->group, 1, scale, scale);
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
    if (obj->work[0] >= 21) {
        HuSprAlphaSet(last5_TitleSprites->group, 0, (31 - obj->work[0]) * 25);
        HuSprAlphaSet(last5_TitleSprites->group, 1, (31 - obj->work[0]) * 25);
    }
}

L5Spr *MBSprSetCreate(s16, s16);
void MBSprSetKill(L5Spr *);

// Show the two-part title at the top of the screen.
void Last5_TitleShow(void) {
    void *data;
    omObjData *obj;

    last5_TitleSprites = MBSprSetCreate(2, 0);
    data = DataRead(0x1301DE);
    last5_TitleSprites->sprites[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(last5_TitleSprites->group, 0, last5_TitleSprites->sprites[0], 0);
    HuSprPriSet(last5_TitleSprites->group, 0, 0x11);
    HuSprAttrSet(last5_TitleSprites->group, 0, 0x1000);
    HuSprPosSet(last5_TitleSprites->group, 0, 160, 100);
    data = DataRead(0x1301DF);
    last5_TitleSprites->sprites[1] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(last5_TitleSprites->group, 1, last5_TitleSprites->sprites[1], 3);
    HuSprPriSet(last5_TitleSprites->group, 1, 0x10);
    HuSprAttrSet(last5_TitleSprites->group, 1, 0x1000);
    HuSprPosSet(last5_TitleSprites->group, 1, 160, 100);
    obj = omAddObj(0x1000, 0, 0, -1, Last5_TitlePulse);
    HuPrcSleep(30);
    omDelObj(obj);
    MBSprSetKill(last5_TitleSprites);
    HuPrcSleep(10);
}

// Process: slides one player's status panel up into its place.
void Last5_StatusSlideProc(void) {
    s32 angle = 0;
    s32 place = *(s32 *)HuPrcCurrentGet()->user_data;

    do {
        MBStatusPosSet(last5_RankPlayer[place], 30, sindf(angle) * 250.0f - (241 - last5_StatusPosY[place]));
        angle += 5;
        HuPrcVSleep();
    } while (angle < 110);
    MBStatusPosSet(last5_RankPlayer[place], 30, last5_StatusPosY[place]);
    omDelPrcObj(NULL);
}

// Start the process that slides the status panels.
Process *Last5_StatusSlideCreate(s32 place) {
    Process *process;
    s32 *work;

    process = omAddPrcObj(Last5_StatusSlideProc, 0xA, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = work;
    *work = place;
    return process;
}

// Announces the standings, then one player loses 10 coins. The player is picked at random,
// with the odds of each place in last5_LossOddsTbl.
void Last5_CoinLossEvent(void) {
    Object *host;
    Object *guide;
    s16 win;
    s32 winner;
    s32 i;
    s32 j;
    s32 k;
    Vec dir;

    host = MBModelFileCreate(0xA002F, 9, 0.7f, 1.4f, last5_LossHostMotionTbl);
    HuVecCopy3F(&host->coords, &last5_HostStartPos);
    MBVecDirGet(&host->coords, &last5_HostPos, &host->rot);
    HuVecCopyXYZ(&host->scale, 2.0f, 2.0f, 2.0f);
    guide = MBModelCreate(0x39, last5_LossGuideMotionTbl);
    HuVecCopy3F(&guide->coords, &last5_GuidePos);
    HuAudSeqPlay(0x13);
    WipeColorSet(255, 255, 255);
    WipeCreateIn(2, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    Last5_TitleShow();
    HuAudFXPlay(0x2A0);
    MBDlgWinExecAny(-1, 0x430A);
    for (i = 0; i < 4; i++) {
        HuPrcChildLink(HuPrcCurrentGet(), Last5_StatusSlideCreate(i));
        {
            s32 mes[] = { 0x430B, 0x430C, 0x430D, 0x430E };

            Last5_WinClose(Last5_MesCreate(mes[BoardPlayerRankCalc(last5_RankPlayer[i])],
                                                    mbCharNameMesTbl[GwPlayer[last5_RankPlayer[i]].chr], 0, 0, 0, 0, 0x8C, 0x6E));
        }
        HuPrcChildWait();
    }
    MBDlgWinExecAny(-1, 0x430F);
    MBMotionSet(host, 0, 2);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&host->coords, &last5_HostPos, &host->coords, 60));
    HuPrcChildWait();
    MBVecForwardSet(&dir);
    HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&host->rot, &dir, &host->rot, 10));
    HuPrcChildWait();
    MBMotionShiftSet(host, -1, 0, 5, 2);
    i = MBRand(100.0f);
    winner = 0;
    for (j = 0; j < 4; j++) {
        if (i < last5_LossOddsTbl[j]) {
            winner = j;
            break;
        }
    }
    HuAudFXPlay(0x29D);
    win = Last5_MesCreate(0x4310, mbCharNameMesTbl[GwPlayer[last5_RankPlayer[winner]].chr], 0, 0, 0, 0, 0xA0, 0x50);
    Last5_WinPromptWait(win);
    Last5_WinClose(win);
    i = 30;
    j = 10;
    do {
        for (k = 0; k < 4; k++) {
            if (winner != k) {
                MBStatusPosSet(last5_RankPlayer[k], i, last5_StatusPosY[k]);
            }
        }
        i -= j;
        j += 2;
        HuPrcVSleep();
    } while (i >= -160);
    i = last5_StatusPosY[winner];
    while (last5_StatusPosY[0] < i) {
        MBStatusPosSet(last5_RankPlayer[winner], 30, i);
        i -= 10;
        HuPrcVSleep();
    }
    MBStatusPosSet(last5_RankPlayer[winner], 30, last5_StatusPosY[0]);
    MBPlayerVibrate(last5_RankPlayer[winner], 2);
    Last5_WinClose(Last5_MesCreate(0x4311, mbCharNameMesTbl[GwPlayer[last5_RankPlayer[winner]].chr], 0, 0, 0, 0, 0x50, 0x64));
    MBCoinTakeCreate(last5_RankPlayer[winner], -10);
    HuPrcSleep(30);
    MBMotionSet(host, 1, 2);
    MBVecDirGet(&host->coords, &last5_HostStartPos, &host->rot);
    i = 30;
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&host->coords, &last5_HostStartPos, &host->coords, 30));
    j = 10;
    do {
        MBStatusPosSet(last5_RankPlayer[winner], i, last5_StatusPosY[0]);
        i -= j;
        j += 2;
        HuPrcVSleep();
    } while (i >= -160);
    HuPrcChildWait();
    MBDlgWinExecAny(-1, 0x4312);
    MBMotionShiftSet(guide, 0, 0, 5, 2);
    HuPrcSleep(20);
}

// Bobs the Millennium Star up and down around the height in rot.y.
void Last5_MillenniumStarHover(omObjData *obj) {
    last5_MillenniumStar->scale.x = sindf(obj->rot.x) * 20.0f + obj->rot.y;
    obj->rot.x += 5.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
}

void MBGuideFaceCreate(Object *arg0, s16 arg1, s16 arg2, s32 arg3);
void MBGuideFaceSet(Object *arg0, s32 arg1);
void HuParticleFlagSet(s16, s32, s32);
void MBDlgWinExecAny(s32, s32);
#define L5_MILLENNIUM_STAR ((Object *)last5_MillenniumStar)

// Announces the standings, then one player is given 10 coins. Usually the Millennium Star comes
// down and picks a player at random, with the odds of each place in last5_GiftOddsTbl. When Mario
// is in the game there is a 1 in 6 chance that a character walks in instead and Mario gets them. Its
// model is the one mb5ev_TollMotionTbl is used with on the board w05.
void Last5_CoinGiftEvent(void) {
    Object *guide;
    s32 marioF = 0;
    omObjData *hover = NULL;
    Object *host;
    s16 sfx;
    s16 win;
    s32 winner;
    s32 i;
    s32 j;
    s32 k;
    Vec dir;

    host = MBModelCreate(0xB, last5_GiftHostMotionTbl);
    HuVecCopy3F(&host->coords, &last5_HostStartPos);
    MBVecDirGet(&host->coords, &last5_HostPos, &host->rot);
    HuVecCopyXYZ(&host->scale, 1.5f, 1.5f, 1.5f);
    last5_MillenniumStar = (omObjData *)MBModelCreate(0x3A, last5_MillenniumStarMotionTbl);
    HuAuraCreateDefault(L5_MILLENNIUM_STAR->omObj1->model[0]);
    HuVecCopy3F(&L5_MILLENNIUM_STAR->coords, &last5_MillenniumStarStartPos);
    last5_MillenniumStar->scale.x = 1000.0f;
    sfx = HuParticleEmitterCreate(0xB0004, 0x6A9);
    HuParticleEmitterParamSet(sfx, 10.0f, 20.0f, 10.0f);
    HuParticleFlagSet(sfx, 1, 0);
    HuParticleEmitterWidthSet(sfx, 300.0f);
    guide = MBModelCreate(9, last5_GuideMotionTbl);
    HuVecCopy3F(&guide->coords, &last5_GuidePos);
    MBGuideFaceCreate(guide, 2, 10, last5_GuideFace1);
    HuAudSeqPlay(0x13);
    WipeColorSet(255, 255, 255);
    WipeCreateIn(2, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    Last5_TitleShow();
    HuAudFXPlay(0x298);
    MBDlgWinExecAny(-1, 0x4300);
    for (i = 0; i < 4; i++) {
        HuPrcChildLink(HuPrcCurrentGet(), Last5_StatusSlideCreate(i));
        {
            s32 mes[] = { 0x4301, 0x4302, 0x4303, 0x4304 };

            Last5_WinClose(Last5_MesCreate(mes[BoardPlayerRankCalc(last5_RankPlayer[i])],
                                                    mbCharNameMesTbl[GwPlayer[last5_RankPlayer[i]].chr], 0, 0, 0, 0, 0x8C, 0x6E));
        }
        HuPrcChildWait();
    }
    MBDlgWinExecAny(-1, 0x4305);
    winner = 3;
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].chr == 0) {
            winner = last5_PlayerRank[i];
            break;
        }
    }
    if (i != 4 && MBRand(6.0f) == 0) {
        marioF = 1;
    }
    if (marioF == 1) {
        MBMotionSet(host, 0, 2);
        i = 30;
        HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&host->coords, &last5_HostPos, &host->coords, 30));
        j = 10;
        HuPrcChildWait();
        MBVecForwardSet(&dir);
        HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&host->rot, &dir, &host->rot, 10));
        HuPrcChildWait();
        MBMotionSet(host, -1, 2);
        HuAudFXPlay(0x25D);
        win = Last5_MesCreate(0x4307, 0, 0, 0, 0, 0, 0xA0, 0x50);
        Last5_WinPromptWait(win);
        Last5_WinClose(win);
    } else {
        HuParticleFlagSet(sfx, 0, 1);
        HuAudFXPlay(0x157);
        while (last5_MillenniumStar->scale.x >= 400.0f) {
            last5_MillenniumStar->scale.x -= 20.0f;
            HuParticleEmitterPosSet(sfx, L5_MILLENNIUM_STAR->coords.x, last5_MillenniumStar->scale.x - 100.0f, L5_MILLENNIUM_STAR->coords.z);
            HuPrcVSleep();
        }
        hover = omAddObj(0x1000, 0, 0, -1, Last5_MillenniumStarHover);
        hover->rot.y = last5_MillenniumStar->scale.x;
        hover->rot.x = 180.0f;
        winner = 3;
        i = MBRand(100.0f);
        for (j = 0; j < 4; j++) {
            if (i < last5_GiftOddsTbl[j]) {
                winner = j;
                break;
            }
        }
        HuAudFXPlay(0x159);
        MBMotionShiftSet(L5_MILLENNIUM_STAR, 0, 0, 5, 2);
        win = Last5_MesCreate(0x4306, mbCharNameMesTbl[GwPlayer[last5_RankPlayer[winner]].chr], 0, 0, 0, 0, 0xA0, 0x50);
        Last5_WinPromptWait(win);
        Last5_WinPromptWait(win);
        Last5_WinClose(win);
        MBMotionShiftSet(L5_MILLENNIUM_STAR, -1, 0, 5, 2);
        i = 30;
        j = 10;
    }
    do {
        for (k = 0; k < 4; k++) {
            if (winner != k) {
                MBStatusPosSet(last5_RankPlayer[k], i, last5_StatusPosY[k]);
            }
        }
        i -= j;
        j += 2;
        HuPrcVSleep();
    } while (i >= -160);
    i = last5_StatusPosY[winner];
    while (last5_StatusPosY[0] < i) {
        MBStatusPosSet(last5_RankPlayer[winner], 30, i);
        i -= 10;
        HuPrcVSleep();
    }
    MBStatusPosSet(last5_RankPlayer[winner], 30, last5_StatusPosY[0]);
    MBPlayerVibrate(last5_RankPlayer[winner], 2);
    Last5_WinClose(Last5_MesCreate(0x4308, mbCharNameMesTbl[GwPlayer[last5_RankPlayer[winner]].chr], 0, 0, 0, 0, 0x50, 0x64));
    MBCoinTakeCreate(last5_RankPlayer[winner], 10);
    HuPrcSleep(30);
    if (marioF != 0) {
        MBMotionSet(host, 0, 2);
        MBVecDirGet(&host->coords, &last5_HostStartPos, &host->rot);
        j = 10;
        HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&host->coords, &last5_HostStartPos, &host->coords, 30));
        i = 30;
        do {
            MBStatusPosSet(last5_RankPlayer[winner], i, last5_StatusPosY[0]);
            i -= j;
            j += 2;
            HuPrcVSleep();
        } while (i >= -160);
        HuPrcChildWait();
    } else {
        i = 30;
        omDelObj(hover);
        j = 10;
        do {
            MBStatusPosSet(last5_RankPlayer[winner], i, last5_StatusPosY[0]);
            i -= j;
            j += 2;
            last5_MillenniumStar->scale.x += 20.0f;
            HuParticleEmitterPosSet(sfx, L5_MILLENNIUM_STAR->coords.x, last5_MillenniumStar->scale.x - 100.0f, L5_MILLENNIUM_STAR->coords.z);
            HuPrcVSleep();
        } while (i >= -160);
        while (last5_MillenniumStar->scale.x <= 1000.0f) {
            last5_MillenniumStar->scale.x += 20.0f;
            HuParticleEmitterPosSet(sfx, L5_MILLENNIUM_STAR->coords.x, last5_MillenniumStar->scale.x - 100.0f, L5_MILLENNIUM_STAR->coords.z);
            HuPrcVSleep();
        }
        HuParticleFlagSet(sfx, 1, 0);
    }
    HuParticleEmitterKill(sfx);
    MBDlgWinExecAny(-1, 0x4309);
    MBGuideFaceSet(guide, last5_GuideFace2);
    MBMotionShiftSet(guide, 0, 0, 5, 2);
    HuPrcSleep(20);
}

// Process: ranks the players, giving tied players consecutive places, then runs one of the two
// events (the coin loss one time in three).
void Last5_MainProc(void) {
    s32 i;
    s32 rank;
    s32 count;

    for (i = 0; i < 4; i++) {
        last5_PlayerRank[i] = BoardPlayerRankCalc(i);
    }
    for (rank = 0; rank < 4; rank++) {
        for (count = 0, i = 0; i < 4; i++) {
            if (last5_PlayerRank[i] == rank) {
                count++;
                if (count >= 2) {
                    last5_PlayerRank[i] = rank + count - 1;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        last5_RankPlayer[last5_PlayerRank[i]] = i;
    }
    if (MBRand(3.0f) == 0) {
        Last5_CoinLossEvent();
    } else {
        Last5_CoinGiftEvent();
    }
    D_800D530C_main = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Once the wipe is done, shut everything down and return to the board.
void Last5_ExitWait(void) {
    if (WipeStatGet() == 0) {
        Last5_BackClose();
        Last5_ModelClose();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Once the event is over, starts the fade to white and then the exit.
void Last5_ExitCheck(omObjData *obj) {
    if (D_800D530C_main != 0) {
        WipeColorSet(255, 255, 255);
        WipeCreateOut(2, 20);
        HuAudSeqFadeOut(60);
        obj->func = (void *)Last5_ExitWait;
    }
}

// Set up the model and player systems.
void Last5_ModelInit(void) {
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
}

// Shut the model and player systems down.
void Last5_ModelClose(void) {
    MBMotionEndShiftClose();
    func_800F27C4_shared_board();
    MBModelClose();
}

// Loads the background of the current board.
void Last5_BackInit(void) {
    s32 last5_BoardBackTbl[] = { 4, 7, 0xA, 0xD, 0x10, 0x13 };

    Hu3DCamInit(1);
    MBBackDataInit((u32)hvq_data_ROM_START);
    MBBackLoad(last5_BoardBackTbl[GwSystem.current_board_index]);
    MBCameraNearFarSet(1000.0f, 10000.0f);
}

// Free the background.
void Last5_BackClose(void) {
    MBBackKill();
    MBBackClose();
}
