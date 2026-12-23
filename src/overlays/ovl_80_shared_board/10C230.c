// The main board loop: turn order, movement, what each space does, duels, battle games,
// and leaving the board for another overlay (minigames, events) and coming back.

#include "common.h"
#include "game/object.h"
#include "game/board.h"
#include "FFB10.h"
#include "105D50.h"
#include "FA250.h"
#include "1006F0.h"
#include "EB2F0.h"
#include "ECA50.h"
#include "F9DE0.h"
#include "106640.h"
#include "F2910.h"
#include "F5070.h"
#include "F5E80.h"
#include "106A50.h"
#include "EE660.h"
#include "1063F0.h"
#include "10C230.h"
#include "EC3B0.h"
#include "101840.h"
#include "113520.h"
#include "113750.h"
#include "F5B90.h"
#include "10AD50.h"
#include "EDDB0.h"

enum DIFFICULTIES {
    EASY = 0,
    NORMAL = 1,
    HARD = 2,
    VERY_HARD = 3
};

extern u8 WipeState;
extern s16 D_800D1380_main;
extern s32 D_800A12CC_main;
extern s16 mbdMgCallHis;
extern s16 mbKakusiCoinForceF;
extern s32 mbMasuEventResult;
extern s16 mbItemUseBtnF;
extern s16 kakusiMasuStarHisIdx;
extern s16 kakusiMasuCoinHisIdx;
extern s16 mbKakusiItemForceF;
extern s16 kakusiMasuItemHisIdx;
extern u8 D_800CB8B1_main[];
extern s16 D_800CE206;
extern s32 mbExitOvlId;
extern s16 mbExitOvlEvent;
extern s16 HuAudSubSeqId;
extern s32 mbTurnOnF;
extern s16 mbCameraFocusMode;
extern Vec mbCameraFocusStaticPos;
extern Vec *mbCameraFocusVec;
extern Vec mbPlayerPosFixTbl[];
extern Object *mbBattleKuriboMdl;
extern Object *mbBattleKuriboUpperMdl;
extern omObjData *mbBattleKuriboObj;
extern s16 mbReturnWipeType;
extern f32 mbCameraZoomKeep;
extern s32 mbWalkNum;
extern s16 D_800D4080_main;
extern u16 D_800D03FC;
extern u16 D_800CE208;
extern u16 mbKakusiBlockSetCnt;
extern s16 kakusiMasuItemHis[10];
extern s16 kakusiMasuCoinHis[10];
extern s16 kakusiMasuStarHis[10];
extern u16 mbBattleFeeLimitTbl[];
extern u16 mbBattleFeeTbl[];
extern s16 mbBattleCoinNum;
extern s16 mbExitReq;
extern s16 mbExitMusFadeF;

static void MBSaveInit(void);

s32 mbOvlCallIdTbl[] = {
    ChillyWaters,
    w02,
    w03,
    w04,
    w05,
    w06,
    w10,
    ChillyWaters,
    selmenu2
};

void (*D_80101B64_shared_board)(void) = NULL;
void (*mbKinokoEffKillHook)(void) = NULL;
void (*mbHatenaFunc)(void) = NULL;

f32 mbPlayerOfsTbl3[][2] = {
    { -7.0f, -7.0f },
    { 7.0f, -7.0f },
    { 7.0f, 7.0f },
    { -7.0f, 7.0f }
};

f32 mbPlayerOfsTbl2[][2] = {
    { -7.0f, 4.0f },
    { 0.0f, -8.0f },
    { 7.0f, 4.0f },
};

f32 mbPlayerOfsTbl1[][2] = {
    { -5.0f, 0.0f },
    { 5.0f, 0.0f },
};

f32 mbPlayerOfsCurTbl3[][2] = {
    { -10.0f, -10.0f },
    { 10.0f, -10.0f },
    { 10.0f, 10.0f },
    { -10.0f, 10.0f },
};

f32 mbPlayerOfsCurTbl2[][2] = {
    { -10.0f, 0.0f },
    { 0.0f, -10.0f },
    { 10.0f, 0.0f },
};

f32 mbPlayerOfsCurTbl1[][2] = {
    { -7.0f, -7.0f },
    { 7.0f, -7.0f }
};

u8 D_80101C00_shared_board[] = {
    MINIGAME_ID(game_guys_roulette),
    MINIGAME_ID(game_guys_lucky_7),
    MINIGAME_ID(game_guys_magic_boxes),
    MINIGAME_ID(game_guys_sweet_surprise)
};

u8 D_80101C04_shared_board[] = {
    5,  // 5% game_guys_roulette
    30, // 25% game_guys_lucky_7
    65, // 35% game_guys_magic_boxes
    100 // 35% game_guys_sweet_surprise
};

// there's probably a better way to do this
#define GAME_GUY_RANDOM_MAX 1000

typedef struct CPU_GAMEGUY_STATS {
    u16 multiplier;
    u16 weight;
} CPU_GAMEGUY_STATS;

CPU_GAMEGUY_STATS mbGameGuyComStatTbl[] = {
    { 0, 500 },  // 0x multiplier - rolls 1-500 (50.0%)
    { 2, 870 },  // 2x multiplier - rolls 501-870 (37.0%)
    { 4, 950 },  // 4x multiplier - rolls 871-950 (8.0%)
    { 8, 985 },  // 8x multiplier - rolls 951-985 (3.5%)
    { 16, 995 }, // 16x multiplier - rolls 986-995 (1.0%)
    { 32, 999 }, // 32x multiplier - rolls 996-999 (0.4%)
    { 64, 1000 } // 64x multiplier - roll 1000 (0.1%)
};

// chance that a computer player wins the item space game, by difficulty
u16 D_80101C24_shared_board[] = {
    [EASY] 75,
    [NORMAL] 85,
    [HARD] 90,
    [VERY_HARD] 95
};

u16 D_80101C2C_shared_board[][8] = {
    [SHOP_TOAD] {
        ITEM_MUSHROOM,
            ITEM_SKELETON_KEY,
            ITEM_CELLULAR_SHOPPER,
            ITEM_WARP_BLOCK,
            ITEM_DUEL_GLOVE,
            ITEM_GOLDEN_MUSHROOM,
            ITEM_BOO_REPELLENT,
            ITEM_MAGIC_LAMP
    },

    [SHOP_BABY_BOWSER] {
        ITEM_SKELETON_KEY,
            ITEM_POISON_MUSHROOM,
            ITEM_REVERSE_MUSHROOM,
            ITEM_PLUNDER_CHEST,
            ITEM_BOWSER_PHONE,
            ITEM_LUCKY_LAMP,
            ITEM_BOWSER_SUIT,
            ITEM_BOO_BELL
    },
};

// messages for the item won, by host
s32 D_80101C4C_shared_board[][8] = {
    [SHOP_TOAD] {
        0x00003C23,
            0x00003C24,
            0x00003C27,
            0x00003C28,
            0x00003C2B,
            0x00003C2D,
            0x00003C2F,
            0x00003C31
    },
    [SHOP_BABY_BOWSER] {
        0x00003C24,
            0x00003C25,
            0x00003C26,
            0x00003C29,
            0x00003C2A,
            0x00003C2C,
            0x00003C2E,
            0x00003C30
    },
};

u16 D_80101C8C_shared_board[][5][8] = {
    {
        { 30, 50, 60, 70, 70, 90, 90, 100 },
        { 15, 30, 40, 50, 50, 85, 100, 100 },
        { 15, 30, 45, 60, 60, 100, 100, 100 },
        { 10, 22, 32, 32, 47, 67, 85, 100 },
        { 10, 20, 20, 20, 37, 57, 70, 100 },
    },
    {
        { 30, 50, 60, 70, 70, 70, 90, 100 },
        { 15, 30, 40, 50, 50, 80, 100, 100 },
        { 15, 30, 50, 60, 80, 90, 100, 100 },
        { 10, 10, 30, 40, 55, 75, 85, 100 },
        { 10, 10, 25, 40, 50, 70, 70, 100 },
    },
};

u16 D_80101D2C_shared_board[][4][3] = {
    {
        { 0x0000, 0x0001, 0x0002 },
        { 0x0000, 0x0000, 0x0003 },
        { 0x0000, 0x0000, 0x0004 },
        { 0x0000, 0x0000, 0x0004 },
    },
    {
        { 0x0000, 0x0001, 0x0002 },
        { 0x0000, 0x0000, 0x0003 },
        { 0x0000, 0x0000, 0x0004 },
        { 0x0000, 0x0000, 0x0004 },
    },
};

f32 mbMasuHopAngleTbl[][2] = {
    { 0.0f, 0.0f },
    { 200.0f, 250.0f },
    { 110.0f, 250.0f },
    { 70.0f, 290.0f },
    { 0.0f, 360.0f },
};

f32 mbMasuHopOfsTbl[][2] = {
    { 0.0f, 0.0f },
    { 20.0f, 70.0f },
    { -70.0f, 70.0f },
    { 70.0f, 290.0f },
    { 0.0f, 360.0f },
};

s8 D_80101DAC_shared_board[][4][2] = {
    {
        { -1, 1 },
        { 3, 2 },
        { 3, 3 },
        { 3, 3 },
    },
    {
        { 0, 1 },
        { -1, 1 },
        { 1, 2 },
        { 1, 2 },
    },
    {
        { 0, 1 },
        { 0, 1 },
        { -1, 1 },
        { 1, 2 },
    },
    {
        { 0, 0 },
        { 0, 1 },
        { 0, 1 },
        { -1, -1 },
    },
};

s16 D_80101DCC_shared_board[][3] = {
    { 45, 90, 100 },
    { 70, 95, 100 },
    { 85, 95, 100 }
};

u16 mbBattleFeeLimitTbl[] = { 20, 30, 50 };

u8 mbTurnTierTbl[9][3] = {
    { 4, 7, 11 },   // 10 turns
    { 6, 11, 16 },  // 15 turns
    { 6, 16, 21 },  // 20 turns
    { 9, 17, 26 },  // 25 turns
    { 11, 21, 31 }, // 30 turns
    { 11, 21, 36 }, // 35 turns
    { 14, 27, 41 }, // 40 turns
    { 16, 31, 46 }, // 45 turns
    { 16, 36, 51 }, // 50 turns
};

// outcomes for how many coins are wagered for battle minigames
// If it's early game, a 30% chance is rolled. If successful, the battle minigame will be for 0
// coins. Otherwise, run the table below each row is a running total of the chances of: 0, 10, 20,
// 30 and 50 coins richest player has under 20 coins
u8 D_80101E04_shared_board[3][5] = {
    { 10, 95, 100, 0, 0 }, // early game
    { 10, 85, 100, 0, 0 }, // mid game
    { 10, 75, 100, 0, 0 }, // late game
};

// richest player has 20 to 29 coins
u8 D_80101E14_shared_board[3][5] = {
    { 5, 75, 95, 100, 0 }, // early game
    { 5, 65, 90, 100, 0 }, // mid game
    { 5, 55, 85, 100, 0 }, // late game
};

// richest player has 30 to 49 coins
u8 D_80101E24_shared_board[3][5] = {
    { 5, 65, 85, 95, 100 }, // early game
    { 5, 50, 80, 95, 100 }, // mid game
    { 5, 40, 70, 90, 100 }, // late game
};

// richest player has 50 coins or more
u8 D_80101E34_shared_board[3][5] = {
    { 5, 50, 80, 95, 100 }, // early game
    { 5, 35, 70, 90, 100 }, // mid game
    { 5, 25, 60, 85, 100 }, // late game
};

// battle game fees (fee number -> coins)
u16 mbBattleFeeTbl[] = {
    0, 10, 20, 30, 50
};

u8 (*D_80101E50_shared_board[])[3][5] = {
    &D_80101E04_shared_board,
    &D_80101E14_shared_board,
    &D_80101E24_shared_board,
    &D_80101E34_shared_board
};

MBHelpWin *D_80101E60_shared_board = NULL;
MBHelpWin *mbHelpBoardItemWin = NULL;
MBHelpWin *D_80101E68_shared_board = NULL;
MBHelpWin *D_80101E6C_shared_board = NULL;

u8 D_80101E70_shared_board[][2] = {
    { ITEM_SKELETON_KEY, 72 },
    { ITEM_MAGIC_LAMP, 80 },
    { ITEM_KOOPA_KARD, 85 },
    { ITEM_WACKY_WATCH, 90 },
    { ITEM_LUCKY_CHARM, 95 },
    { ITEM_BARTER_BOX, 100 },
};

// unused? padding?
u8 D_80101E7C_shared_board[2] = { 0, 0 };

u8 mbVibrateTimeTbl[] = {
    5, 10, 10, 20, 20, 30
};

// Remember an overlay to go to; MBOvlCallExec takes it off the stack and goes there.
// An id of -1 means the current overlay, -2 the current board.
void MBOvlCall(s32 id, s16 event, u16 stat) {
    omOvlHisData *entry = &mbovlhis[mbovlhisidx++];

    if (id != -2) {
        if (id == -1) {
            id = omovlhis[omovlhisidx].overlayID;
            entry->overlayID = id;
        } else {
            entry->overlayID = id;
        }
    } else {
        id = mbOvlCallIdTbl[GwSystem.current_board_index];
        entry->overlayID = id;
    }

    entry->event = event;
    entry->stat = stat;

    if (mbovlhisidx >= ARRAY_COUNT(mbovlhis)) {
        mbovlhisidx = ARRAY_COUNT(mbovlhis) - 1;
    }
}

// Set up the board when a game starts: unless board flag 1 is set, list the overlays around the
// opening; then reset the saved state.
void MBOvlCallInit(void) {
    D_800CD2A0_main.unk_02 = 1;
    mbovlhisidx = 0;

    if (GWBoardFlagCheck(1) == 0) {
        if ((GwSystem.current_board_index != 6) && (MBOvlCall(-2, 4, 0x192), (GwSystem.current_board_index != 6))) {
            MBOvlCall(0x53, 0, 0x192);
        } else {
            MBOvlCall(0x54, 0, 0x192);
        }

        MBOvlCall(-2, 1, 0x192);
    }

    MBSaveInit();
    MBWinComWaitSpeedSet(GwSystem.message_speed);
    _ClearFlag(0xC);
    mbOvlExitF = 0;
}

// Go to the next overlay on the list. With the list empty, go back to the current board, or leave
// the game if MBOvlBoardEnd was called.
void MBOvlCallExec(void) {
    omOvlHisData *entry;

    D_800D4190_main.stat = 1;
    if (mbovlhisidx != 0) {
        mbovlhisidx--;
        entry = &mbovlhis[mbovlhisidx];
        omOvlCallEx(entry->overlayID, entry->event, entry->stat);
        return;
    }
    if (D_800CD2A0_main.unk_02 != 0) {
        D_800D4190_main.stat = 0;
        omOvlCallEx(mbOvlCallIdTbl[GwSystem.current_board_index], 2, 0x192);
        return;
    }
    if (mbOvlExitF != 0) {
        _SetFlag(0xC);
    } else {
        _ClearFlag(0xC);
    }
    omOvlReturnEx(1);
}

// Make MBOvlCallExec leave the game, not return to the board, once its list is empty.
void MBOvlBoardEnd(void) {
    D_800CD2A0_main.unk_02 = 0;
}

// Return 1 if MBOvlCallExec came here from its overlay list, 0 if it reloaded the board.
s16 MBOvlReturnCheck(void) {
    return D_800D4190_main.stat;
}

// Unused. Put the last overlay taken off the stack back with a new event, push the board
// on top of it and return to the previous overlay.
static void sMBOvlEventCall(s16 event) {
    s16 idx = mbovlhisidx;

    mbovlhis[mbovlhisidx].event = event;
    mbovlhisidx = idx + 1;
    if (mbovlhisidx >= ARRAY_COUNT(mbovlhis)) {
        mbovlhisidx = ARRAY_COUNT(mbovlhis) - 1;
    }
    MBOvlCall(-2, 3, 0x192);
    omOvlReturnEx(1);
}

// If board flag 0x17 is set, set flag 0x10 (the next dice block rolls 1 to 3).
void MBDiceLowFlagApply(void) {
    if (GWBoardFlagCheck(0x17)) {
        GWBoardFlagSet(0x10);
    }
}

// Return the main turn loop's current mode. Not called by any C code.
s32 MBGameModeGet(void) {
    return mbGameMode;
}

// Let a human player who is not busy play their character's voice with the L button.
void sMBPlayerVoiceProc(void) {
    s32 *playerNo = HuPrcCurrentGet()->user_data;

    while (1) {
        if (
            (MBPlayerComCheck(playerNo[0]) == 0) &&
            (mbPlayerVoiceDisableF == 0) &&
            ((GwSystem.current_player_index != playerNo[0]) || (D_800A12D4_main == 0)) &&
            (ContBtnDown[GwPlayer[playerNo[0]].pad] & 0x20)) {
            CharFXPlayPlayer(0x2BD, playerNo[0]);
        }
        HuPrcVSleep();
    }
}

// Set up everything a board needs: background, spaces, map, player models, status boxes and more.
// Each board's object setup calls it.
void MBObjectSetup(s32 backNo, s16 masuFileNo, s32 mapArg, s32 unused) {
    Process *proc;
    UnkOvl81_1 *data;
    u8 playerIndex;
    Object *obj;
    s32 i;
    GW_SYSTEM *system;

    MBBoardSprInit();
    MBBackDataInit((u32)hvq_data_ROM_START);

    if (backNo >= 0) {
        MBBackLoad(backNo);
    }

    MBMasuInit();
    if (masuFileNo >= 0) {
        MBMasuCreate(0x13, (s32)masuFileNo);
    }

    MBMapFullInit(mapArg);
    MBModelInit();
    MBPlayerModelInit();
    MBKSuitInit();
    MBPlayerModelDefaultCreate(0);
    MBPlayerModelDefaultCreate(1);
    MBPlayerModelDefaultCreate(2);
    MBPlayerModelDefaultCreate(3);

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        MBModelTempAllocFree(MBPlayerGet(i)->player_obj);
        obj = MBPlayerGet(i)->player_obj;
        obj->flags |= 2;
        MBModelDispOn(MBPlayerGet(i)->player_obj);
    }

    system = &GwSystem;
    playerIndex = system->current_player_index;
    if ((playerIndex < 4) && (GwPlayer[system->current_player_index].itemTurn != 0)) {
        MBKSuitCreate();
        MBModelDispOff(GwPlayer[system->current_player_index].player_obj);
    }

    Hu3DMotionClear(MBPlayerGet(0)->player_obj->omObj1->model[0]);
    Hu3DMotionClear(MBPlayerGet(1)->player_obj->omObj1->model[0]);
    Hu3DMotionClear(MBPlayerGet(2)->player_obj->omObj1->model[0]);
    Hu3DMotionClear(MBPlayerGet(3)->player_obj->omObj1->model[0]);
    MBSprSetInit();
    MBMgCallInit();
    MBCoinChangeInit();
    MBTelopInit();
    MBStatusInit();
    MBDiceInit();
    HuWinInit();
    MBDlgWinFlagInit();
    mbExitReq = -1;
    D_800D1360.unk_20 = 0;
    mbExitMusFadeF = 0;
    MBScissorFullSet();
    D_80101B64_shared_board = NULL;
    mbKinokoEffKillHook = NULL;
    mbHatenaFunc = NULL;
    HuAudFadeCreate();

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        proc = omAddPrcObj(sMBPlayerVoiceProc, 0, 0, 0x40);
        data = HuMemMemoryAlloc(proc->heap, sizeof(UnkOvl81_1));
        proc->user_data = data;
        data->unk_00 = i;
        omPrcSetStatBit(proc, 0xA0);
    }
}

// Shut down everything the board created.
void MBExit(void) {
    MBDiceKillAll();
    MBStatusClose();
    MBTelopClose();
    MBCoinChangeKillAll();
    MBMgCallClose();
    MBSprSetCloseAll();
    HuWinAllKill();
    MBKSuitClose();
    func_800F27C4_shared_board();
    MBModelClose();
    MBMapFullClose();
    MBMasuKill();
    MBMasuClose();
    MBBackKill();
    MBBackClose();
    MBBackStateInit();
    MBBoardSprKillAll();
    if (D_80101B64_shared_board != NULL) {
        D_80101B64_shared_board();
    }
    if (mbKinokoEffKillHook != NULL) {
        mbKinokoEffKillHook();
    }
    MBHelpBoardKill();
}

// Set the board's event for happening spaces. Each board calls it at setup.
void MBHatenaFuncSet(void (*func)(void)) {
    mbHatenaFunc = func;
}

// Set a board's cleanup function that MBExit calls first. Boards use it for their status marks.
void MBExitHookSet(void (*func)(void)) {
    D_80101B64_shared_board = func;
}

// Set a board's second cleanup function for MBExit. Boards use it for the Millennium Star.
void MBKinokoEffKillHookSet(void (*func)()) {
    mbKinokoEffKillHook = func;
}

// Remember the number of the board's music.
void MBBoardMusicNoSet(s32 value) {
    mbBoardMusicNo = value;
}

// Returns the number of the board's music.
s16 MBBoardMusicNoGet(void) {
    return mbBoardMusicNo;
}

// Reset the saved board state for a new game.
static void MBSaveInit(void) {
    GW_PLAYER *player;
    s32 i, j;
    GW_SYSTEM *system = &GwSystem;
    GW_COMMON *common = &GwCommon;

    mbGameMode = 0;
    mbWalkNum = 0;
    mbKakusiBlockSetCnt = 0;
    D_800CE208 = 0;
    D_800D03FC = 0;
    kakusiMasuItem = -1;
    kakusiMasuStar = -1;
    kakusiMasuCoin = -1;
    mbKakusiItemForceF = 0;
    D_800D4080_main = 0;
    mbKakusiCoinForceF = 0;

    for (i = 0; i < 10; i++) {
        kakusiMasuCoinHis[i] =
            kakusiMasuStarHis[i] =
                kakusiMasuItemHis[i] = -1;
    }

    kakusiMasuItemHisIdx = 0;
    kakusiMasuStarHisIdx = 0;
    kakusiMasuCoinHisIdx = 0;
    mbCameraZoomKeep = 1.0f;

    MBMgCallHisInit();
    MBDiceValInit(); // clear lucky 7 flag for buffing golden mushrooms

    mbReturnWipeType = -1;
    D_800C9930_main = -1;
    D_800CE206 = 0;
    D_800A12D4_main = 1;
    mbPlayerVoiceDisableF = 0;

    func_800F2484_shared_board(0);
    func_800F2484_shared_board(1);
    func_800F2484_shared_board(2);
    func_800F2484_shared_board(3);

    if (((common->unk9E == 3) | (common->unk9E == 1)) != 0) {
        common->unk9E = 2;
    }
    if (common->unk9F == 3) {
        common->unk9F = 0;
    }
    if (common->unkA0 == 3) {
        common->unkA0 = 1;
    }
    if (common->unkA1 == 3) {
        common->unkA1 = 1;
    }
    if (common->unkA2 == 3) {
        common->unkA2 = 0;
    }

    system->save_mode = common->unk9E;
    system->show_minigame_explanations = common->unk9F;
    system->message_speed = common->unkA0;
    system->walk_speed = common->unkA1;
    system->show_com_minigames = common->unkA2;

    if (GWBoardFlagCheck(1) == 0) {
        system->current_star_spawn = 0;
        system->current_turn = 1;
        system->current_player_index = 0;
        system->minigame_index = 0;

        // clear all 5 "players" (bowser bomb remnants)
        for (i = 0; i < ARRAY_COUNT(GwPlayer); i++) {
            player = MBPlayerGet(i);
            player->coin = 0;
            player->gamePrize = 0;
            player->coinPrize = 0;
            player->stats.prize.hatenaPrize = 0;
            player->stats.prize.redPrize = 0;
            player->stats.prize.bluePrize = 0;
            player->stats.prize.eventPrize = 0;
            player->stats.prize.gamblePrize = 0;
            player->stats.prize.kupaPrize = 0;
            player->stats.prize.battlePrize = 0;
            player->stats.prize.itemPrize = 0;
            player->stats.prize.bankPrize = 0;
            player->rev = 0;
            for (j = 0; j < ARRAY_COUNT(player->itemNo); j++) {
                player->itemNo[j] = -1;
            }
            player->itemTurn = 0;
        }

        // TODO: 16?
        for (i = 0; i < 16; i++) {
            GwSystem.boardData.halfWordBytes[i] = 0;
        }

        GWBoardFlagClear(6);
        GWBoardFlagClear(7);
        GWBoardFlagClear(8);
        GWBoardFlagClear(9);
        GWBoardFlagClear(10);
        GWBoardFlagClear(11);
        GWBoardFlagClear(12);
        GWBoardFlagClear(13);
        GWBoardFlagClear(18);
        GWBoardFlagClear(19);
        GWBoardFlagClear(20);
        GWBoardFlagClear(21);
        GWBoardFlagClear(22);
        GWBoardFlagClear(23);
        GWBoardFlagClear(2);
        GWBoardFlagClear(3);
        GWBoardFlagClear(4);
        GWBoardFlagClear(14);
        GWBoardFlagClear(1);
        GWBoardFlagClear(17);
        GWBoardFlagClear(16);

        if (_CheckFlag(0x1B) != 0) {
            GWBoardFlagSet(0xF);
        } else {
            GWBoardFlagClear(0xF);
        }

        if (GwSystem.playMode & 4) {
            if (_CheckFlag(0x28) != 0) {
                GWBoardFlagSet(0);
                return;
            }
            GWBoardFlagClear(0);
            return;
        }

        if (_CheckFlag(0x16) != 0) {
            GWBoardFlagSet(0);
            return;
        }

        GWBoardFlagClear(0);
    }
}

// 1 follow the current player, 2 a fixed position, 4 a given vector, 3 stay put.
void MBCameraFocusModeSet(s16 modeNo) {
    mbCameraFocusMode = modeNo;
}

// Return what the camera is following (see sMBCameraFocusProc).
s16 MBCameraFocusModeGet(void) {
    return mbCameraFocusMode;
}

// Copy the fixed point the camera looks at in focus mode 2.
void MBCameraFocusStaticPosSet(Vec *pos) {
    mbCameraFocusStaticPos = *pos;
}

// Set the point the camera follows in focus mode 4.
void MBCameraFocusVecSet(Vec *pos) {
    mbCameraFocusVec = pos;
}

// Process: each frame aim the camera by the focus mode: 1 current player, 2 fixed point, 4 followed
// point, 3 stay. Started by MBStart.
static void sMBCameraFocusProc(void) {
    Vec2f pos;

    while (1) {
        switch (mbCameraFocusMode) {
            case 1:
                MBCameraPos3DSet(&GwPlayer[GwSystem.current_player_index].player_obj->coords);
                break;
            case 2:
                MBCameraPos3DSet(&mbCameraFocusStaticPos);
                break;
            case 4:
                MBCameraPos3DSet(mbCameraFocusVec);
                break;
            case 3:
                MBCameraPos2DGet(&pos);
                MBCameraPos2DSet(&pos);
                break;
        }
        HuPrcVSleep();
    }
}

// Pass the turn to the next player. After the fourth, count up the turn (at most 99); a used Wacky
// Watch sets it to five turns from the end instead.
static void MBNextPlayerTurn(void) {
    GW_SYSTEM *system = &GwSystem;

    system->current_player_index++;

    if (system->current_player_index >= MB_MAX_PLAYERS) {
        system->current_player_index = 0;
        if (mbTurnOnF == 0) {
            if (GwSystem.wackyWatchUsedState != WATCH_USED) {
                system->current_turn++;
            } else {
                GwSystem.wackyWatchUsedState = WATCH_SPENT;
                system->current_turn = system->total_turns - 4;
            }
            if (system->current_turn >= 99) {
                system->current_turn = 99;
            }
        }
    }
}

// At the end of a round: whether the last five turns start now.
static s32 MBLast5Check(void) {
    GW_SYSTEM *system = &GwSystem;

    // TODO: is there another way to write this?
    if ((system->current_player_index == MB_MAX_PLAYERS - 1) || (system->current_player_index < 0) || (system->current_player_index >= MB_MAX_PLAYERS)) {
        if (system->total_turns >= 0) {
            if (system->current_turn == (system->total_turns - 5)) {
                return 1;
            }
        }

        if (GwSystem.wackyWatchUsedState == WATCH_USED) {
            return 1;
        }
    }

    return 0;
}

// Wait for a request to leave the board, fade out and go.
static void sMBExitProc(void) {
    s32 i;

    do {
        HuPrcVSleep();
    } while (WipeStatGet() != 0);

    while (1) {
        HuPrcVSleep();
        if (omSysExitReq == 0 && mbExitReq < 0) {
            continue;
        }

        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }

        if (mbExitMusFadeF != 0) {
            HuAudSeqFadeOut(0x5A);
            if (D_800C9930_main != -1) {
                HuSndMusFadeOut(D_800C9930_main, 0x5A);
                D_800C9930_main = -1;
                HuAudSeqStop();
            }
            if (D_800CE206 != 0) {
                HuAudSeqStop();
                D_800CE206 = 0;
            }
        }

        WipeCreateOut(D_800D1360.unk_20, 0x10);
        HuPrcSleep(0x11);
        MBExit();

        if (mbExitReq & 0x20) {
            mbOvlExitF = 1;
            if (GwSystem.current_board_index == WALUIGIS_ISLAND) {
                _CheckFlag(9);
            }
            MBOvlCall(0x4F, 0, 0x4190);
            MBOvlBoardEnd();
        }

        if (mbExitReq & 1) {
            if (MBLast5Check() != 0) {
                MBOvlCall(0x51, 0, 0x192);
            }
            MBNextPlayerTurn();
        }

        if (mbExitReq & 2) {
            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                if (mbStatusData[i].spaceType == SPACE_BLUE) {
                    D_800CB8B1_main[i] = 0;
                } else {
                    D_800CB8B1_main[i] = 1;
                }
            }
            MBOvlCall(0x70, 0, 0x192);
        }

        if (mbExitReq & 8) {
            MBOvlCall(mbExitOvlId, mbExitOvlEvent, 0x192);
        }

        GWBoardFlagClear(5);
        omOvlReturnEx(1);
        omOvlKill();
        HuPrcVSleep();
    }
}

// Play the sound for a player passing over a space of the given kind.
static void sMBMasuPassSoundPlay(s16 spaceType) {
    switch (--spaceType) {
        case 13:
            if (GwSystem.current_player_index != MB_MAX_PLAYERS) {
                HuAudFXPlay(0x123);
                return;
            }
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        case 11:
        case 14:
            HuAudFXPlay(0x101);
            break;
    }
}

// Play the sound for a player stopping on a space of the given kind.
static void sMBMasuStopSoundPlay(s16 spaceType) {
    switch (--spaceType) {
        case 3:
        case 5:
            HuAudFXPlay(0x108);
            break;
        case 0:
            HuAudFXPlay(0x121);
            break;
        case 1:
            HuAudFXPlay(0x122);
            break;
        case 11:
            HuAudFXPlay(0x124);
            break;
        case 4:
            HuAudFXPlay(0x12F);
            break;
        case 8:
        case 14:
            HuAudFXPlay(0x12E);
            break;
        case 6:
            HuAudFXPlay(0x130);
            break;
        case 13:
            HuAudFXPlay(0x123);
            break;
    }
}

// Put players sharing a space side by side. Fewer than 2 frames moves them at once.
void MBPlayerPosFixSet(s32 playerNo, s32 frames) {
    GW_PLAYER *player;
    GW_PLAYER *current;
    SpaceData *space;
    s32 num;
    s32 order;
    s32 curHereF;
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    player = MBPlayerGet(playerNo);
    space = MBMasuGet(MBMasuLinkMasuIdGet(player->clink, player->cidx));
    if (system->current_player_index == playerNo) {
        HuVecCopy3F(&player->player_obj->coords, &space->coords);
        return;
    }

    curHereF = 0;
    current = MBPlayerGet(system->current_player_index);
    order = 0;

    if (player->clink == current->clink) {
        curHereF = player->cidx == current->cidx;
    }

    num = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if ((playerNo != i) && (i != system->current_player_index)) {
            GW_PLAYER *other = MBPlayerGet(i);
            if ((player->clink == other->clink) && (player->cidx == other->cidx)) {
                num += 1;
                order += i < playerNo;
            }
        }
    }

    if (curHereF == 1) {
        if (num == 2) {
            HuVecCopyXYZ(&mbPlayerPosFixTbl[playerNo], space->coords.x + mbPlayerOfsCurTbl2[order][0], space->coords.y, space->coords.z + mbPlayerOfsCurTbl2[order][1]);
        } else if (num == 3) {
            HuVecCopyXYZ(&mbPlayerPosFixTbl[playerNo], space->coords.x + mbPlayerOfsCurTbl3[order][0], space->coords.y, space->coords.z + mbPlayerOfsCurTbl3[order][1]);
        } else {
            HuVecCopyXYZ(&mbPlayerPosFixTbl[playerNo], space->coords.x + mbPlayerOfsCurTbl1[order][0], space->coords.y, space->coords.z + mbPlayerOfsCurTbl1[order][1]);
        }
    } else {
        if (num == 0) {
            HuVecCopy3F(&mbPlayerPosFixTbl[playerNo], &space->coords);
        } else if (num == 2) {
            HuVecCopyXYZ(&mbPlayerPosFixTbl[playerNo], space->coords.x + mbPlayerOfsTbl2[order][0], space->coords.y, space->coords.z + mbPlayerOfsTbl2[order][1]);
        } else if (num == 3) {
            HuVecCopyXYZ(&mbPlayerPosFixTbl[playerNo], space->coords.x + mbPlayerOfsTbl3[order][0], space->coords.y, space->coords.z + mbPlayerOfsTbl3[order][1]);
        } else {
            HuVecCopyXYZ(&mbPlayerPosFixTbl[playerNo], space->coords.x + mbPlayerOfsTbl1[order][0], space->coords.y, space->coords.z + mbPlayerOfsTbl1[order][1]);
        }
    }

    if (frames < 2) {
        HuVecCopy3F(&player->player_obj->coords, &mbPlayerPosFixTbl[playerNo]);
        return;
    }
    MBPlayerPosMoveCreate(&player->player_obj->coords, &mbPlayerPosFixTbl[playerNo], &player->player_obj->coords, frames);
}

// Whether the player has to hop to the next space because others stand in the way.
s32 MBPlayerJumpCheck(s32 playerNo) {
    Vec dir;
    GW_PLAYER *mover;
    GW_PLAYER *other;
    f32 angle;
    SpaceData *space;
    SpaceData *nextSpace;
    s32 nextNum;
    s32 hereNum;
    s32 i;
    Vec *temp;

    mover = MBPlayerGet(playerNo);
    nextNum = 0;
    hereNum = 0;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == playerNo) {
            continue;
        }
        other = MBPlayerGet(i);
        if (mover->clink == other->clink) {
            hereNum += mover->cidx == other->cidx;
        }
        if (mover->nlink == other->clink) {
            nextNum += mover->nidx == other->cidx;
        }
    }

    space = MBMasuGet(MBMasuLinkMasuIdGet(mover->clink, mover->cidx));
    HuVecSubtract(&dir, &MBMasuGet(MBMasuLinkMasuIdGet(mover->nlink, mover->nidx))->coords, &space->coords);
    angle = MBVecAngleGet(&dir);
    if ((hereNum == 0) || (!(mbMasuHopAngleTbl[hereNum][0] < angle)) || (!(angle <= mbMasuHopAngleTbl[hereNum][1]))) {
        if (nextNum != 0) {
            if (mbMasuHopOfsTbl[nextNum][0] < 0.0f) {
                angle -= 360.0f;
            }
            if (!(mbMasuHopOfsTbl[nextNum][0] < angle) || (!(angle <= mbMasuHopOfsTbl[nextNum][1]))) {
                return 0;
            } else {
                return 1;
            }
        } else {
            return 0;
        }
    } else {
        return 1;
    }
}

// Stop the second song (duel or battle music) half a second later, once it has faded out.
static void MBSubSeqStopProc(void) {
    HuPrcSleep(30);
    HuSndMusStop(HuAudSubSeqId);
    D_800CE206 = 0;
    omDelPrcObj(NULL);
}

// Object: bob the battle minigame's Goomba up and down.
static void MBBattleKuriboObjMain(omObjData *obj) {
    mbBattleKuriboMdl->coords.y = sindf(obj->rot.x) * 3.0f;
    mbBattleKuriboUpperMdl->coords.y = sindf(obj->rot.x) * 3.0f;
    obj->rot.x += 10.0f;
}

// Computer player: pick whom to duel, preferring the best placed. Returns 4 for nobody.
static s32 sMBKettouComRivalGet(void) {
    s32 i;
    s32 num;
    s32 bestRank;
    s32 foundF;
    s32 list[MB_MAX_PLAYERS];
    GW_SYSTEM *system = &GwSystem;

    for (i = 0, bestRank = 99; i < MB_MAX_PLAYERS; i++) {
        if ((i != system->current_player_index) && ((GwSystem.unk_58 >> i) & 1) && (BoardPlayerRankCalc(i) < bestRank) && GwPlayer[i].coin != 0) {
            bestRank = BoardPlayerRankCalc(i);
        }
    }

    num = 0;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if ((i != system->current_player_index) && ((GwSystem.unk_58 >> i) & 1) && (BoardPlayerRankCalc(i) == bestRank)) {
            list[num] = i;
            num += 1;
        }
    }

    if (MBPlayerGet(CUR_PLAYER)->coin >= 20) {
        if (MBPlayerGet(list[0])->coin < 20) {
            for (i = 0, bestRank = 99, foundF = 0; i < MB_MAX_PLAYERS; i++) {
                if ((i != system->current_player_index) && (MBPlayerGet(i)->coin >= 20)) {
                    foundF = 1;
                    if (BoardPlayerRankCalc(i) < bestRank) {
                        bestRank = BoardPlayerRankCalc(i);
                    }
                }
            }

            if (foundF != 0) {
                for (i = 0, num = 0; i < MB_MAX_PLAYERS; i++) {
                    if ((i != system->current_player_index) && ((GwSystem.unk_58 >> i) & 1) && (BoardPlayerRankCalc(i) == bestRank) && GwPlayer[i].coin != 0) {
                        list[num] = i;
                        num++;
                    }
                }
            }
        }
    }
    i = list[MBRand(num)];
    if (GwPlayer[i].coin == 0) {
        i = 4;
    }
    return i;
}

// Computer player: how many coins to wager, a share of its own set by rank and stars.
static s32 sMBKettouComCoinGet(s32 rivalNo) {
    s32 percent;
    s32 minPercent;
    s32 starDiff;
    s32 rank;
    GW_SYSTEM *system = &GwSystem;

    starDiff = GwPlayer[system->current_player_index].star - GwPlayer[rivalNo].star;

    if ((GwPlayer[system->current_player_index].star - GwPlayer[rivalNo].star) < 0) {
        starDiff = GwPlayer[rivalNo].star - GwPlayer[system->current_player_index].star;
    }

    //@bug this should've been  if (starDiff >= 1) {
    if (starDiff <= 1) {
        starDiff = 1;
    }

    rank = BoardPlayerRankCalc(system->current_player_index);
    switch (D_80101DAC_shared_board[rank][rivalNo][starDiff]) {
        case 0:
            percent = 10;
            minPercent = 90;
            break;
        case 1:
            percent = 20;
            minPercent = 60;
            break;
        case 2:
            percent = 20;
            minPercent = 20;
            break;
        default:
            percent = 9;
            minPercent = 1;
            break;
    }
    percent = (minPercent + MBRand(percent)) + 1;
    return GwPlayer[system->current_player_index].coin * (percent / 100.0f);
}

// Run the duel rival menu. A computer player steps the cursor to its rival, a human
// picks. Choices whose enabledF entry is 0 cannot be taken.
static s32 sMBKettouChoiceExec(u8 *enabledF) {
    s32 steps = 0;
    s16 buttons[4];
    u8 padBits[4] = { 1, 2, 4, 8 };
    s32 j;
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == system->current_player_index) {
            if (GwPlayer[i].stat & 1) {
                steps = 1; // why does this change codegen
                steps = sMBKettouComRivalGet() + 1;
                buttons[GwPlayer[i].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, padBits[GwPlayer[i].pad]);
                buttons[GwPlayer[i].pad] = -1;
            }
        } else {
            buttons[GwPlayer[i].pad] = 0;
        }
    }

    if (steps != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; steps != 0; j++) {
            steps--;
            if (steps == 0) {
                buttons[GwPlayer[system->current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(buttons[0], buttons[1], buttons[2], buttons[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(buttons[0], buttons[1], buttons[2], buttons[3], 5);
            }
        }
    } else {
        HuWinComKeyGet(buttons[0], buttons[1], buttons[2], buttons[3]);
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (enabledF[i] == 0) {
            HuWinChoiceDisable(mbDlgWinId, i);
        }
    }

    i = 0;
    do {
        i = HuWinChoiceWait(mbDlgWinId, i, 1);
    } while (enabledF[i] == 0);
    return i;
}

// Raise the battle minigame's Goomba out of view and delete it.
static void MBBattleKuriboEnd(void) {
    omDelObj(mbBattleKuriboObj);

    while (mbBattleKuriboMdl->velocity.x <= 120.0f) {
        HuPrcVSleep();
        mbBattleKuriboMdl->velocity.x += 3.0f;
        mbBattleKuriboUpperMdl->velocity.x += 3.0f;
    }

    MBModelKill(mbBattleKuriboMdl);
    MBModelKill(mbBattleKuriboUpperMdl);
}

// Pay out a duel: both get the wager back on a draw, else the winner gets both.
void MBKettouResultExec(void) {
    char numStr[4];
    s32 pot;
    s32 winnerNo;
    GW_SYSTEM *system = &GwSystem;

    if ((GwPlayer[system->current_player_index].bonusCoin == 0) && (GwPlayer[GwSystem.unk_58].bonusCoin == 0)) {
        MBDlgWinExecY(6, 0x4006, 0x88);
        MBCoinChangeStatusCreate(system->current_player_index, GwSystem.playerIndexVisitingBowser);
        MBCoinTakeCreateSound(system->current_player_index, GwSystem.playerIndexVisitingBowser, 0);
        MBCoinChangeStatusCreate(GwSystem.unk_58, GwSystem.playerIndexVisitingBowser);
        MBCoinTakeCreateSound(GwSystem.unk_58, GwSystem.playerIndexVisitingBowser, 1);
    } else {
        winnerNo = (GwPlayer[system->current_player_index].bonusCoin != 0) ? system->current_player_index : GwSystem.unk_58;
        pot = GwSystem.playerIndexVisitingBowser * 2;
        sprintf(numStr, "%d", pot);
        MBDlgWinInsertCreateY(6, 0x4005, mbCharNameMesTbl[GwPlayer[winnerNo].chr], (u32)numStr, 0, 0, 0, 0x88);
        MBDlgWinClose();
        MBDlgWinKill();
        if (GwPlayer[system->current_player_index].bonusCoin != 0) {
            MBCoinChangeStatusCreate(system->current_player_index, pot);
            MBCoinTakeCreateSound(system->current_player_index, pot, 1);
        }
        if (GwPlayer[GwSystem.unk_58].bonusCoin != 0) {
            MBCoinChangeStatusCreate(GwSystem.unk_58, pot);
            MBCoinTakeCreateSound(GwSystem.unk_58, pot, 1);
        }
    }

    MBBattleKuriboEnd();
}

// Bring down the Goomba (two models) over a player, at once if instantF is set.
void MBBattleKuriboStart(GW_PLAYER *player, s32 instantF) {
    mbBattleKuriboMdl = MBModelCreate(0xC, NULL);
    Hu3DModelScaleSet(mbBattleKuriboMdl->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    Hu3DMotionClear(mbBattleKuriboMdl->omObj1->model[0]);

    mbBattleKuriboMdl->flags |= 1;
    mbBattleKuriboUpperMdl = MBModelCreate(0x1F, NULL);

    Hu3DModelScaleSet(mbBattleKuriboUpperMdl->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&mbBattleKuriboMdl->coords, &player->player_obj->coords);
    HuVecCopy3F(&mbBattleKuriboUpperMdl->coords, &player->player_obj->coords);

    mbBattleKuriboMdl->velocity.x = 120.0f;
    mbBattleKuriboUpperMdl->velocity.x = 122.0f;

    while (mbBattleKuriboMdl->velocity.x > 30.0f) {
        if (instantF == 0) {
            HuPrcVSleep();
        }
        mbBattleKuriboMdl->velocity.x -= 1.0f;
        mbBattleKuriboUpperMdl->velocity.x -= 1.0f;
    }
    mbBattleKuriboObj = omAddObj(0x1F4, 0, 0, -1, MBBattleKuriboObjMain);
    mbBattleKuriboObj->rot.x = 180.0f;
}

// In the last five turns, a mask of the other players on the current player's space.
s32 MBKettouPlayerBitGet(s32 vibrateF) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player;
    s16 spaceIdx;
    s16 mask;
    s32 i;

    mask = 0;
    if ((system->total_turns - system->current_turn) >= 5) {
        return 0;
    }

    spaceIdx = MBMasuLinkMasuIdGet(MBPlayerGet(CUR_PLAYER)->clink, MBPlayerGet(CUR_PLAYER)->cidx);

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i != MBPlayerGet(CUR_PLAYER)->turn) {
            if (spaceIdx == MBMasuLinkMasuIdGet(MBPlayerGet(i)->clink, MBPlayerGet(i)->cidx)) {
                mask |= 1 << i;
                if (vibrateF != 0) {
                    MBPlayerVibrate(i, 3);
                }
            }
        }
    }
    return mask;
}

// Both players are computers: draw the winner instead of playing the duel. The
// stronger one is favored.
void MBKettouComResultSet(void) {
    s32 diff;
    s32 roll;
    s32 strongNo;
    s32 weakNo;
    s32 swapNo;
    s32 i;
    GW_SYSTEM *system = &GwSystem;
    s32 rivalNo;

    WipeCreateOut(8, 0x10);
    HuPrcSleep(17);
    HuPrcSleep(5);
    rivalNo = GwSystem.unk_58;
    diff = GwPlayer[system->current_player_index].cpu_difficulty - GwPlayer[rivalNo].cpu_difficulty;

    if ((GwPlayer[system->current_player_index].cpu_difficulty - GwPlayer[rivalNo].cpu_difficulty) < 0) {
        diff = GwPlayer[GwSystem.unk_58].cpu_difficulty - GwPlayer[system->current_player_index].cpu_difficulty;
    }

    // if cpu difficulty difference was greater than 2, clamp to 2
    if (diff > 2) {
        diff = 2;
    }

    roll = MBRand(100.0f);

    for (i = 0; i < 3; i++) {
        if (!(D_80101DCC_shared_board[diff][i] < roll)) {
            break;
        }
    }

    strongNo = system->current_player_index;
    weakNo = rivalNo;
    swapNo = strongNo;

    if (GwPlayer[strongNo].cpu_difficulty < GwPlayer[weakNo].cpu_difficulty) {
        strongNo = weakNo;
        weakNo = swapNo;
    }

    GwPlayer[strongNo].bonusCoin = 0;
    GwPlayer[weakNo].bonusCoin = 0;

    switch (i) {
        case 0:
            GwPlayer[strongNo].bonusCoin = 10;
            break;
        case 1:
            GwPlayer[weakNo].bonusCoin = 10;
            break;
    }

    mbItemBtnF = 0;
    HuAudSubSeqVolFadeOut(0x1E);
    HuPrcSleep(0xF);
    HuAudSeqVolFadeIn(0x1E);
    mbItemBtnF = 1;
    D_800C9930_main = -1;
    D_800CE206 = 0;
    omPrcSetStatBit(omAddPrcObj(MBSubSeqStopProc, 0, 0, 0), 0xA0);
    WipeCreateIn(8, 0x10);
    HuPrcSleep(17);
}

// Set up a duel: choose the rival and the wager. Returns 0 if no duel happens, 1 to
// play it, 2 to draw the result between computers.
s32 MBKettouExec(GW_PLAYER *player, s32 happeningF) {
    char names[MB_MAX_PLAYERS][16];
    u8 enabledF[MB_MAX_PLAYERS + 2]; //+2?
    s16 winSize[2];
    s32 winId;

    Process *proc;
    s32 coins;
    s32 maxCoins;
    s32 prevCoins;
    s32 comDelay;
    s32 num;
    s32 comCoins;
    s32 rivalNo;
    s32 rivalMask;
    s32 rivalNum;
    s32 i;
    s8 *showComMinigames = &GwSystem.show_com_minigames;

    rivalNum = 0;
    rivalNo = 0;
    mbItemBtnF = 0;
    HuAudSeqVolFadeOut(0xF);
    HuPrcSleep(0x10);
    D_800C9930_main = HuAudSubSeqPlay(0x3E);
    mbItemBtnF = 1;
    mbBattleKuriboMdl = MBModelCreate(0xC, NULL);
    Hu3DModelScaleSet(mbBattleKuriboMdl->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    Hu3DMotionClear(mbBattleKuriboMdl->omObj1->model[0]);
    mbBattleKuriboMdl->flags |= 1;
    mbBattleKuriboUpperMdl = MBModelCreate(0x1F, NULL);
    Hu3DModelScaleSet(mbBattleKuriboUpperMdl->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&mbBattleKuriboMdl->coords, &player->player_obj->coords);
    HuVecCopy3F(&mbBattleKuriboUpperMdl->coords, &player->player_obj->coords);
    mbBattleKuriboMdl->velocity.x = 120.0f;
    mbBattleKuriboUpperMdl->velocity.x = 122.0f;

    while (mbBattleKuriboMdl->velocity.x > 30.0f) {
        HuPrcVSleep();
        mbBattleKuriboMdl->velocity.x -= 1.0f;
        mbBattleKuriboUpperMdl->velocity.x -= 1.0f;
    }

    mbBattleKuriboObj = omAddObj(0x1F4, 0, 0, -1, MBBattleKuriboObjMain);
    mbBattleKuriboObj->rot.x = 180.0f;
    HuAudFXPlay(0x25B);
    num = 0;

    if (GwPlayer[player->turn].coin != 0) {
        rivalMask = 0;

        do { // reg alloc hack
            // Count valid duel targets
            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                if ((GwSystem.unk_58 >> i) & 1 && GwPlayer[i].coin != 0) {
                    rivalNum++; // valid duel target
                    rivalNo = i;
                    num++;
                    names[rivalNo][0] = 8;
                    enabledF[rivalNo] = 1;
                    rivalMask |= 1 << rivalNo;
                } else {
                    names[i][0] = 1; // invalid duel target (disable prompt?)
                    enabledF[i] = 0;
                }

                MBPlayerNameCopy(i, &names[i][1]);
            }
        } while (0);

        if (num == 0) {
            MBDlgWinExecY(6, 0x4002, 0x88);
            MBBattleKuriboEnd();
            mbItemBtnF = 0;
            HuAudSubSeqVolFadeOut(0x1E);
            HuPrcSleep(0xF);
            HuAudSeqVolFadeIn(0x1E);
            mbItemBtnF = 1;
            D_800C9930_main = -1;
            D_800CE206 = 0;
            omPrcSetStatBit(omAddPrcObj(MBSubSeqStopProc, 0, 0, 0), 0xA0);
            HuPrcSleep(0x1F);
            return 0;
        } else {
            MBDlgWinExecY(6, 0x4000, 0x88);
        }
    } else {
        MBDlgWinExecY(6, 0x4001, 0x88);
        MBBattleKuriboEnd();
        mbItemBtnF = 0;
        HuAudSubSeqVolFadeOut(0x1E);
        HuPrcSleep(0xF);
        HuAudSeqVolFadeIn(0x1E);
        mbItemBtnF = 1;
        D_800C9930_main = -1;
        D_800CE206 = 0;
        omPrcSetStatBit(omAddPrcObj(MBSubSeqStopProc, 0, 0, 0), 0xA0);
        HuPrcSleep(0x1F);
        return 0;
    }

    // Target selection loop
    while (1) {
        if (rivalNum >= 2 || (GwSystem.playerIndexVisitingBowser & 0x8000)) {
        selectRival:
            //?
            enabledF[4] = 1;
            enabledF[5] = 1;
            MBDlgWinInsertCreate(6, 0x5C02, (u32)names[0], (u32)names[1], (u32)names[2], (u32)names[3], 0);
            rivalNo = sMBKettouChoiceExec(enabledF);
            MBDlgWinClose();
            MBDlgWinKill();

            switch (rivalNo) {
                case 4:
                    i = 0;
                    num = rivalNum;
                    for (i = 0; i < MB_MAX_PLAYERS; i++) {
                        if (rivalMask & (1 << i)) {
                            if (num-- != 0) {
                                break;
                            }
                        }
                    }
                    rivalNo = i;
                    break;
                case 5:
                    mbCameraBtnF = 1;
                    mbItemBtnF = 0;
                    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
                    MBMapScrollExec(GwPlayer[GwSystem.current_player_index].pad);
                    omPrcResetStatBit(HuPrcCurrentGet(), 0x80);
                    mbCameraBtnF = 0;
                    mbItemBtnF = 1;
                    MBHelpBoardKill();
                    goto selectRival; // Go back to selection menu
            }
        }

        comCoins = 0;
        break; // Exit selection loop
    }

    // Coin wager selection
    sprintf(names[0], "%d", 999);
    HuWinInsertMesSizeSet((u32)names[0], 0);
    HuWinMesMaxSizeGet(1, winSize, 0x4003);
    winId = MBWinCreate(6, winSize, 0x64);

    coins = 1;

    prevCoins = 1;

    if (GwPlayer[GwSystem.current_player_index].coin <= GwPlayer[rivalNo].coin) {
        maxCoins = GwPlayer[GwSystem.current_player_index].coin;
    } else {
        maxCoins = GwPlayer[rivalNo].coin;
    }

    sprintf(names[0], "%d", coins);
    HuWinInsertMesSet(winId, (u32)&names, 0);
    HuWinMesSet(winId, 0x4003, -1, -1);
    HuWinPortraitOpen(winId);

    if (MBPlayerComCheck(-1) != 0) {
        comCoins = sMBKettouComCoinGet(rivalNo);
        do { // reg alloc hack
            if (maxCoins < comCoins) {
                comCoins = maxCoins;
            }
            if (comCoins <= 0) {
                comCoins = 1;
            }
        } while (0);
    }

    comDelay = 5;

    // Coin amount input loop
    while (1) {
        if (MBPlayerComCheck(-1) == 0) {
            // Player controlled input
            if (ContBtnDown[GwPlayer[GwSystem.current_player_index].pad] & 0x8000) {
                // Player confirmed selection
                break;
            }

            if (ContBtnRep[GwPlayer[GwSystem.current_player_index].pad] & 0x800) {
                coins++;
            }
            if (ContBtnRep[GwPlayer[GwSystem.current_player_index].pad] & 0x400) {
                coins--;
            }
            if (ContBtnRep[GwPlayer[GwSystem.current_player_index].pad] & 0x200) {
                coins -= 0xA;
            }
            if (ContBtnRep[GwPlayer[GwSystem.current_player_index].pad] & 0x100) {
                coins += 0xA;
            }
        } else {
            comDelay--;
            // AI controlled input
            if (comDelay == -1) {
                if (comCoins != coins) {
                    if ((comCoins % 10) != (coins % 10)) {
                        coins += 1;
                        comDelay = 5;
                    } else if ((comCoins / 10) != (coins / 10)) {
                        coins += 0xA;
                        comDelay = 5;
                    }
                } else {
                    break; // AI finished selecting amount
                }
            }
        }

        // Clamp value to valid range
        if (prevCoins == 1 && coins < 1) {
            coins = maxCoins;
        }
        if (prevCoins == maxCoins && maxCoins < coins) {
            coins = 1;
        }
        if (coins <= 0) {
            coins = 1;
        }
        if (maxCoins < coins) {
            coins = maxCoins;
        }

        if (prevCoins != coins) {
            HuAudFXPlay(0x246);
        }

        prevCoins = coins;

        sprintf(names[0], "%d", coins);
        HuWinInsertMesSet(winId, (u32)&names, 0);
        HuWinMesSet(winId, 0x4003, -1, -1);

        HuPrcVSleep();
    }

    HuAudFXPlay(0x247);
    HuWinPortraitClose(winId, 0);
    HuWinKill(winId);
    HuPrcSleep(0xA);
    MBCoinChangeStatusCreate(GwSystem.current_player_index, -coins);
    MBCoinTakeCreateSound(GwSystem.current_player_index, -coins, 0);
    MBCoinChangeStatusCreate(rivalNo, -coins);
    MBCoinTakeCreateSound(rivalNo, -coins, 1);
    HuPrcSleep(0x1E);
    MBDlgWinExecY(6, 0x4004, 0x88);

    if (MBPlayerComCheck(-1) != 0) {
        if ((MBPlayerComCheck(rivalNo) != 0)) {
            if (*showComMinigames != 0) {
                GwSystem.unk_58 = rivalNo;
                GwSystem.playerIndexVisitingBowser = coins;
                return 2;
            }
        }
    }

    mbItemBtnF = 0;
    MBStatusItemIconHide();
    proc = MBMgCallDuelCreate(GwSystem.current_player_index, rivalNo);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWait();

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        GwPlayer[i].group = 2;
    }

    player->group = 0;
    GwPlayer[rivalNo].group = 1;
    GwSystem.unk_58 = rivalNo;
    GwSystem.playerIndexVisitingBowser = coins;

    mbGameMode = (happeningF == 0) ? 8 : 9;

    mbExitReq = 2;
    mbExitMusFadeF = 1;
    D_800D1380_main = 8;
    return 1;
}

/**
 * @brief Gets the current game phase based on the given turn number.
 *
 * This function determines which phase of the game the given turn falls into:
 * early game (0), mid game (1), or late game (2). The thresholds for these
 * phases depend on the total number of turns set for the game and are defined
 * in a lookup table.
 *
 * If the special value `CUR_TURN` is passed, the current turn from GwSystem
 * is used.
 *
 * @param turn The turn number to check. Pass `CUR_TURN` to use the current game turn.
 * @return An integer representing the game phase:
 *         - 0: Early game
 *         - 1: Mid game
 *         - 2: Late game
 */
s32 BoardGetTurnTier(s32 turn) {
    u32 turnTierIndex;
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    if (turn == CUR_TURN) {
        turn = system->current_turn;
    }

    turnTierIndex = (system->total_turns / 5) - 2;

    if (system->total_turns < turn) {
        turn = system->total_turns;
    }

    if (turnTierIndex >= 9) {
        turnTierIndex = 0;
    }

    for (i = 0; i < 3; i++) {
        if (mbTurnTierTbl[turnTierIndex][i] > turn) {
            break;
        }
    }

    return i;
}

// The battle space: decide the fee and collect it from everyone. Returns 0 if no
// battle game is played.
static s32 sMBBattleExec(GW_PLAYER* player) {
    char numStr[16];
    omObjData* kuriboObj;
    s32 overshootF;
    s32 panelAnim;
    s32 coinAnim;
    f32 scale;
    f32 angle;
    s32 mostCoins;
    s32 turnTier; // s3
    s32 delay;
    s32 num;
    s32 count;
    s32 fee;
    s32 sprGrp;
    s32 feeNo;
    void* data;
    s32 i; // s0
    s32 j;
    u8 *odds;
    
    mbItemBtnF = 0;
    HuAudSeqVolFadeOut(0xF);
    HuPrcSleep(0x10);
    D_800C9930_main = HuAudSubSeqPlay(0x3E);
    mbItemBtnF = 1;
    
    mbBattleKuriboMdl = MBModelCreate(0xCU, 0);
    Hu3DModelScaleSet(mbBattleKuriboMdl->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    Hu3DMotionClear(mbBattleKuriboMdl->omObj1->model[0]);
    
    mbBattleKuriboMdl->flags |= 1;
    mbBattleKuriboUpperMdl = MBModelCreate(0x1F, 0);
    
    Hu3DModelScaleSet(mbBattleKuriboUpperMdl->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&mbBattleKuriboMdl->coords, &player->player_obj->coords);
    HuVecCopy3F(&mbBattleKuriboUpperMdl->coords, &player->player_obj->coords);
    
    mbBattleKuriboMdl->velocity.x = 120.0f;
    mbBattleKuriboUpperMdl->velocity.x = 122.0f;
    
    while (mbBattleKuriboMdl->velocity.x > 30.0f) {
        HuPrcVSleep();
        mbBattleKuriboMdl->velocity.x -= 1.0f;
        mbBattleKuriboUpperMdl->velocity.x -= 1.0f;
    }
    
    kuriboObj = omAddObj(0x1F4, 0, 0, -1, MBBattleKuriboObjMain);
    kuriboObj->rot.x = 180.0f;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (GwPlayer[i].coin >= 10) {
            break;
        }
    }
    
    HuAudFXPlay(0x25B);
    feeNo = 0;
    if (i == MB_MAX_PLAYERS) {
        MBDlgWinExecYAny(6, 0x1301, 0x88);
    } else {
        turnTier = BoardGetTurnTier(-1);
        for (i = 0, fee = 0; i < MB_MAX_PLAYERS; i++) {
            if (fee < GwPlayer[i].coin) {
                fee = GwPlayer[i].coin;
            }
        }
        
        for (j = 0; j < 3; j++) {
            if (fee < mbBattleFeeLimitTbl[j]) {
                break;
            }
        }

        
        
        num = MBRand(100.0f);
        
        for (i = 0, odds = D_80101E50_shared_board[j][0][0]; i < 5; i++) {
            if (num < odds[(turnTier * 5) + i]) {
                break;
            }
        }

        fee = mbBattleFeeTbl[i];
        feeNo = i;
        overshootF = MBRandCheck100(10);
        if ((turnTier == 0) && ((MBRandCheck100(30)) != 0)) {
            feeNo = 0;
            fee = mbBattleFeeTbl[0];
        }
        MBDlgWinInsertCreateYAny(6, 0x1300, NULL, 0, 0, 0, 0, 0x88);
        MBDlgWinNextWaitAny();
        MBDlgWinClose();
        MBDlgWinKill();
        sprGrp = HuSprGrpCreate(2U, 2U);
        data = DataRead(0x130113);
        panelAnim = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(sprGrp, 0, panelAnim, 0);
        HuSprPriSet(sprGrp, 0, 0x14U);
        HuSprAnmModeSet(sprGrp, 0, 0);
        HuSprAttrSet(sprGrp, 0, 0x1000);
        HuSprPosSet(sprGrp, 0, 0xA0, 0x78);
        HuSprParentSet(sprGrp, 0, -1);
        data = DataRead(0x130114);
        coinAnim = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(sprGrp, 1, coinAnim, 0);
        HuSprPriSet(sprGrp, 1, 0xAU);
        HuSprAnmModeSet(sprGrp, 1, 1);
        HuSprAttrSet(sprGrp, 1, 0x1000);
        HuSprPosSet(sprGrp, 1, -0x28, 0x10);
        HuSprParentSet(sprGrp, 1, 0);
        
        for (scale = 0.0f; scale < 1.0f; scale += 0.1f) {
            HuSprScaleSet(sprGrp, 0, scale, scale);
            HuSprScaleSet(sprGrp, 1, scale, scale);
            HuPrcVSleep();            
        }
        
        HuSprScaleSet(sprGrp, 0, 1.0f, 1.0f);
        HuSprScaleSet(sprGrp, 1, 1.0f, 1.0f);
        i = 0;  /* current index */
        count = 0;    /* tick counter */
        delay = 1;  /* spin speed */
        num = 0;    /* slowdown counter */
    
        for (;; HuPrcVSleep()) {
            /* Update sprite to current index */
            HuSprResSet(sprGrp, 1, coinAnim, i);
    
            /* Count frames before next tick */
            count++;
            if (count > delay) {
                count = 0;
                HuAudFXPlay(0x116);
    
                i++;
                if (i >= 5) {
                    i = 0;
                }
            }
    
            /* Slow down the spinner gradually */
            num++;
            if (num < 9) {
                continue;
            }
            num = 0;
            delay++;
            if (delay <= 6) {
                continue;
            }
            delay = 6;
            
            /* Check stop conditions */
            if (overshootF != 0) {
                /* Overshoot case (10% RNG) */
                if (feeNo != 4) {
                    if (i == (feeNo + 1)) {
                        break;
                    }
                } else {
                    if (i == 0) {
                        break;
                    }
                }
            } else {
                /* Normal stop */
                if (i == feeNo) {
                    break;
                }
            }
        }
        HuSprResSet(sprGrp, 1, coinAnim, i);
        HuPrcSleep(0x14);
        if (overshootF != 0) {
            HuAudFXPlay(0x116);
            HuSprResSet(sprGrp, 1, coinAnim, feeNo);
            HuPrcSleep(0xA);
        }

        if (feeNo != 0) {
            HuAudFXPlay(0x117);
        } else {
            HuAudFXPlay(0x118);
        }
        
        func_800F6A88_shared_board(sprGrp, 0);
        HuSprPosSet(sprGrp, 1, 0x78, 0x88);
        if (feeNo == 4) {
            for (angle = 0.0f; angle <= 1080.0f; angle += 50.0f) {
                scale = (sindf(angle) * 0.5f) + 1.0f;
                HuSprScaleSet(sprGrp, 1, scale, scale);
                HuPrcVSleep();                
            }

            for (; angle <= 1440.0f; angle += 40.0f) {
                scale = (sindf(angle) * 0.5f) + 1.0f;
                HuSprScaleSet(sprGrp, 1, scale, scale);
                HuPrcVSleep();               
            }
        } else {
            for (angle = 0.0f; angle <= 720.0f; angle += 40.0f) {
                scale = (sindf(angle) * 0.5f) + 1.0f;
                HuSprScaleSet(sprGrp, 1, scale, scale);
                HuPrcVSleep();                
            }

            for (; angle <= 1080.0f; angle += 30.0f) {
                scale = (sindf(angle) * 0.5f) + 1.0f;
                HuSprScaleSet(sprGrp, 1, scale, scale);
                HuPrcVSleep();               
            }
        }
        HuSprScaleSet(sprGrp, 1, 1.0f, 1.0f);
        func_800F6A88_shared_board(sprGrp, 2U);
        HuSprPosSet(sprGrp, 1, -0x28, 0x10);
        HuPrcSleep(0x1E);
        
        for (scale = 1.0f; scale > 0.0f; scale -= 0.1f) {
            HuSprScaleSet(sprGrp, 0, scale, scale);
            HuSprScaleSet(sprGrp, 1, scale, scale);
            HuPrcVSleep();            
        }

        HuSprScaleSet(sprGrp, 0, 0.0f, 0.0f);
        HuSprScaleSet(sprGrp, 1, 0.0f, 0.0f);
        HuSprGrpKill(sprGrp);
        HuSprKill(panelAnim);
        HuSprKill(coinAnim);
        HuPrcSleep(3);

        if (fee == 0) {
            count = -1;
            feeNo = 0;
            MBDlgWinInsertCreateYAny(6, 0x1304, NULL, 0, 0, 0, 0, 0x88);
            MBDlgWinNextWaitAny();
            MBDlgWinClose();
            MBDlgWinKill();
        } else {
            feeNo = 1;
            count = -1;
            mostCoins = 0;
            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                if (GwPlayer[i].coin >= fee) {
                    count = i;
                    break;
                } else {
                    if (mostCoins < GwPlayer[i].coin) {
                        count = i;
                        mostCoins = GwPlayer[i].coin;
                    }
                }
            }
            
            num = 0; //coin total
            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                if (GwPlayer[i].coin < fee) {
                    GwPlayer[i].checkCoin = GwPlayer[i].coin;
                    num += GwPlayer[i].coin;
                    MBCoinChangeStatusCreate(i, -GwPlayer[i].coin);
                    if (i == count) {
                        MBCoinTakeCreateSound(i, -GwPlayer[i].coin, 1);
                    } else {
                        MBCoinTakeCreateSound(i, -GwPlayer[i].coin, 0);
                    }
                } else {
                    GwPlayer[i].checkCoin = fee;
                    num += fee;
                    MBCoinChangeStatusCreate(i, -fee);
                    if (i == count) {
                        MBCoinTakeCreateSound(i, -fee, 1);
                    } else {
                        MBCoinTakeCreateSound(i, -fee, 0);
                    }
                }
            }

            HuPrcSleep(0x1E);
            sprintf(numStr, "%d", num);
            if (num < (fee * 4)) {
                MBDlgWinInsertCreateYAny(6, 0x1303, (u32)numStr, 0, 0, 0, 0, 0x88);
                MBDlgWinNextWaitAny();
            } else {
                MBDlgWinInsertCreateYAny(6, 0x1302, (u32)numStr, 0, 0, 0, 0, 0x88);
            }
            MBDlgWinNextWaitAny();
            MBDlgWinClose();
            MBDlgWinKill();
            mbBattleCoinNum = num;
        }
    }
    
    if (feeNo == 0) {
        omDelObj(kuriboObj);
        while (mbBattleKuriboMdl->velocity.x <= 120.0f) {
            HuPrcVSleep();
            mbBattleKuriboMdl->velocity.x += 3.0f;
            mbBattleKuriboUpperMdl->velocity.x += 3.0f;
        }
        MBModelKill(mbBattleKuriboMdl);
        MBModelKill(mbBattleKuriboUpperMdl);
        mbItemBtnF = 0;
        HuAudSubSeqVolFadeOut(0x1E);
        HuPrcSleep(0xF);
        HuAudSeqVolFadeIn(0x1E);
        mbItemBtnF = 1;
        D_800C9930_main = -1;
        D_800CE206 = 0;
        omPrcSetStatBit(omAddPrcObj(MBSubSeqStopProc, 0U, 0, 0), 0xA0);
        HuPrcSleep(2);
        return 0;
    } else {
        return 1;
    }
}

// Nobody won the battle game: give each player back the fee they paid (checkCoin).
static void sMBBattleRefundExec(void) {
    s32 mostCoins;
    s32 topNo;
    s32 i, j;

    MBDlgWinExecY(6, 0x1305, 0x88);
    topNo = 0;
    mostCoins = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (mostCoins < GwPlayer[i].checkCoin) {
            mostCoins = GwPlayer[i].checkCoin;
            topNo = i;
        }
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (GwPlayer[i].checkCoin != 0) {
            MBCoinChangeStatusCreate(i, GwPlayer[i].checkCoin);
        }
        if (i == topNo) {
            MBCoinTakeCreateSound(i, GwPlayer[i].checkCoin, 1);
        } else {
            if (GwPlayer[i].checkCoin != 0) {
                MBCoinTakeCreateSound(i, GwPlayer[i].checkCoin, 0);
            }
        }
    }

    MBBattleKuriboEnd();
}

// Pay the recorded player gameCoin x bonusCoin coins.
static void sMBCoinPrizeExec(void) {
    if (GwPlayer[GwSystem.playerIndexVisitingBowser].gameCoin != 0) {
        if (GwPlayer[GwSystem.playerIndexVisitingBowser].bonusCoin != 0) {
            MBCoinChangeStatusCreate(GwSystem.playerIndexVisitingBowser, GwPlayer[GwSystem.playerIndexVisitingBowser].gameCoin * GwPlayer[GwSystem.playerIndexVisitingBowser].bonusCoin);
            MBCoinTakeCreateSound(GwSystem.playerIndexVisitingBowser, GwPlayer[GwSystem.playerIndexVisitingBowser].gameCoin * GwPlayer[GwSystem.playerIndexVisitingBowser].bonusCoin, 1);
        }
    }
    HuPrcSleep(30);
}

// Give the hidden blocks new spaces.
static void MBBlockMasuUpdate(void) {
    s32 i;

    if (GWBoardFlagCheck(0xF)) {
        while (kakusiMasuCoin == -1 || kakusiMasuCoin == kakusiMasuStar || kakusiMasuCoin == kakusiMasuItem) {
            kakusiMasuCoin = MBMasuKakusiBlockGet(D_800D03FC);
            D_800D03FC++;
            for (i = 0; i < ARRAY_COUNT(kakusiMasuCoinHis); i++) {
                if (kakusiMasuCoin == kakusiMasuCoinHis[i]) {
                    break;
                }
            }
            if (i != ARRAY_COUNT(kakusiMasuCoinHis)) {
                kakusiMasuCoin = -1;
            }
        }
        while (kakusiMasuStar == -1 || kakusiMasuCoin == kakusiMasuStar || kakusiMasuItem == kakusiMasuStar) {
            kakusiMasuStar = MBMasuKakusiBlockGet(D_800CE208);
            D_800CE208++;
            for (i = 0; i < ARRAY_COUNT(kakusiMasuStarHis); i++) {
                if (kakusiMasuStar == kakusiMasuStarHis[i]) {
                    break;
                }
            }
            if (i != ARRAY_COUNT(kakusiMasuStarHis)) {
                kakusiMasuStar = -1;
            }
        }

        while (kakusiMasuItem == -1 || kakusiMasuCoin == kakusiMasuItem || kakusiMasuStar == kakusiMasuItem) {
            kakusiMasuItem = MBMasuKakusiBlockGet(mbKakusiBlockSetCnt);
            mbKakusiBlockSetCnt++;
            for (i = 0; i < ARRAY_COUNT(kakusiMasuItemHis); i++) {
                if (kakusiMasuItem == kakusiMasuItemHis[i]) {
                    break;
                }
            }
            if (i != ARRAY_COUNT(kakusiMasuItemHis)) {
                kakusiMasuItem = -1;
            }
        }
    }
}

// Show the button help windows at the bottom of the board screen; one is left out after an item was
// used.
void MBHelpBoardCreate(void) {
    s32 posY = 0xA0;

    if (D_80101E60_shared_board == NULL) {
        D_80101E60_shared_board = MBHelpWinCreate(2, posY, 1);
    }
    if ((mbHelpBoardItemWin == NULL) && !(GwSystem.cur_player_used_item & 1)) {
        posY += 14;
        mbHelpBoardItemWin = MBHelpWinCreate(0xD, posY, 1);
    }
    if (D_80101E68_shared_board == NULL) {
        posY += 14;
        D_80101E68_shared_board = MBHelpWinCreate(3, posY, 1);
    }
    if (D_80101E6C_shared_board == NULL) {
        posY += 14;
        D_80101E6C_shared_board = MBHelpWinCreate(0xB, posY, 1);
    }
}

// Close the button help windows made by MBHelpBoardCreate.
void MBHelpBoardKill(void) {
    if (D_80101E60_shared_board != NULL) {
        MBHelpWinKill(D_80101E60_shared_board);
        D_80101E60_shared_board = NULL;
    }
    if (mbHelpBoardItemWin != NULL) {
        MBHelpWinKill(mbHelpBoardItemWin);
        mbHelpBoardItemWin = NULL;
    }
    if (D_80101E68_shared_board != NULL) {
        MBHelpWinKill(D_80101E68_shared_board);
        D_80101E68_shared_board = NULL;
    }
    if (D_80101E6C_shared_board != NULL) {
        MBHelpWinKill(D_80101E6C_shared_board);
        D_80101E6C_shared_board = NULL;
    }
}

// Set game mode 10 and close the help windows. Used by the Warp Block.
void MBGameModeWarpSet(void) {
    mbGameMode = 0xA;
    D_800D1380_main = 8;
    MBHelpBoardKill();
}

// Set game mode 12, whose turn loop step shows the duel result. Used by the Dueling Glove.
void MBGameModeKettouSet(void) {
    mbGameMode = 0xC;
    D_800D1380_main = 8;
    MBHelpBoardKill();
}

// Set game mode 13 (coin prize) and ask to leave the board with exit flag 2. Used by the Lucky
// Charm.
void MBGameModeLuckyCharmSet(void) {
    mbGameMode = 0xD;
    mbExitReq = 2;
    mbExitMusFadeF = 1;
    D_800D1380_main = 9;
    MBHelpBoardKill();
}

// Set game mode 11 and ask to leave the board for overlay 0x52. Used by the Magic Lamp.
void MBGameModeMajinLampSet(void) {
    mbGameMode = 0xB;
    MBHelpBoardKill();
    MBExitOvlSet(0x52, 0, 0xB);
}

// Set game mode 15 and close the help windows. Used by the boards' Lucky Lamp events.
void MBGameModeStarYokeSet(void) {
    mbGameMode = 0xF;
    D_800D1380_main = 0xB;
    mbExitMusFadeF = 0;
    MBHelpBoardKill();
}

// Set game mode 14 and close the help windows. Used by the boards' Bowser Phone events.
void MBGameModeKoopaPhoneSet(void) {
    mbGameMode = 0xE;
    D_800D1380_main = 3;
    MBHelpBoardKill();
}

// The turn loop.
static void MBMain(void) {
    Process *mainProc;
    s32 i;
    s16 introWin;
    s32 introWin2;
    GW_PLAYER *player;
    s16 spaceIdx;
    SpaceData *space;
    Vec fwd;
    Process *childProc;
    u8 linkSwap;
    u8 idxSwap;
    s16 winId;
    s32 duelResult;
    s32 mult;
    s32 coins;
    s16 rivalMask;
    GW_PLAYER *other;
    s32 itemRoll;
    s32 hostNo;
    s32 rank;
    s32 rowNo;
    s32 roll;
    s32 sprGrp;
    void *data;
    s32 anim;
    Object *guy;
    s32 gameRoll;
    u32 gameNo;
    s32 multRoll;
    s32 multiplier;
    s32 prize;
    s32 statusNo;
    GW_SYSTEM *system = &GwSystem;
    s16 winSize[2];
    s16 coinWinSize[2];
    s16 itemWinSize[2];
    char numStr[16]; // unknown buffer size
    s32 flag;
    s32 state;
    s32 eight;

    mainProc = HuPrcCurrentGet();

    while (1) { // Main game loop
        if ((mbGameMode == 0 || mbGameMode == 1) && system->current_player_index == 0) {
            // Clear every player's space color
            for (i = 0; i < 4; i++) {
                MBPlayerGet(i)->color = 0;
                MBStatusItemIconShow();
            }

            // Check if we're in the last 5 turns
            if (system->total_turns >= 0) {
                short turnsLeft = (system->total_turns - system->current_turn) + 1;
                if (turnsLeft < 6) {
                    if (turnsLeft > 0) {
                        GWBoardFlagSet(2); // Last 5 turns flag
                    }
                }
            }

            if (!GWBoardFlagCheck(1) && system->current_turn >= 2) {
                switch (system->save_mode) {
                    case 1:
                        system->save_mode = 2;
                    case 0:
                        _SetFlag(0);
                        GWBoardFlagSet(0);

                        HuWinMesMaxSizeGet(1, winSize, 0x5900);
                        introWin = HuWinCreate(0, 0, winSize[0], winSize[1], 0, 2);
                        HuWinBGTPLvlSet(introWin, 0);
                        HuWinMesSet(introWin, 0x5900, -1, -1);
                        HuWinMesSpeedSet(introWin, 0);

                        while (HuWinStatGet(introWin) != 0) {
                            HuPrcVSleep();
                        }

                        if (system->playMode & 4) {
                            _SetFlag(0x18);
                            _SetFlag(0x28);
                            SLSaveStory(1);
                        } else {
                            _SetFlag(0x16);
                            SLSaveBoard(1);
                        }

                        HuWinKill(introWin);
                        HuWinMesMaxSizeGet(1, winSize, 0x5901);
                        introWin2 = HuWinCreate(0, 0, winSize[0], winSize[1], 0, 2);
                        HuWinBGTPLvlSet(introWin2, 0);
                        HuWinMesSet(introWin2, 0x5901, -1, -1);
                        HuWinMesSpeedSet(introWin2, 0);
                        HuPrcSleep(0xF);
                        HuWinKill(introWin2);
                        break;
                }
            }

            GWBoardFlagClear(1);
            D_800A12D4_main = 0;
            mbMasuEventResult = MBMasuEventCall(-2, 7);
        }

        D_800A12D4_main = 1;

        i = 0;
        eight = 8; // definitely a hack
        for (; i < 4; i++) {
            MBStatusColorSet(i, MBPlayerGet(i)->color);
            MBPlayerPosFixSet(i, 1);

            state = mbGameMode;

            if (state == eight) {
                // skip
            } else if (state < 8) {
                flag = 1;
                GwSystem.cur_player_used_item &= ~flag;
            } else if (state >= 0x10) {
                flag = 1;
                GwSystem.cur_player_used_item &= ~flag;
            } else if (state < 0xA) {
                flag = 1;
                GwSystem.cur_player_used_item &= ~flag;
            }
        }

        MBBlockMasuUpdate();
        player = MBPlayerGet(system->current_player_index);
        spaceIdx = MBMasuLinkMasuIdGet(player->clink, player->cidx);
        space = MBMasuGet(spaceIdx);
        MBMasuCurSet(spaceIdx);

        state = mbGameMode;

        if (state == 0 || state == 1) {
            goto newTurn;
        }

        switch (state) {
            case 8:
            case 9:
            case 0xC:
                MBBattleKuriboStart(player, 1);
                break;

            case 0x12:
                i = 0;
                for (; i < 4; i++) {
                    if (GwPlayer[i].bonusCoin != 3)
                        break;
                }
                if (i >= 4) {
                    MBBattleKuriboStart(player, 1);
                }
                break;

            default:
                break;
        }

        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }

        mbItemBtnF = 1;

        switch (mbGameMode) {
            case 12:
                MBKettouResultExec();
                MBDiceLowFlagApply();
                goto turnStart;

            case 13: // back from an overlay that pays a coin prize
                sMBCoinPrizeExec();

            case 15: // unknown event
                MBDiceLowFlagApply();
                goto turnStart;
            case 14:
                MBItemKoopaNKinokoExec();
                MBItemKoopaRKinokoExec();
                MBDiceLowFlagApply();
                goto turnStart;

            case 11:
                mbGameMode = 0xA;
                MBItemMajinLampStarExec();
                MBVecForwardSet(&fwd);
                MBVecTurnCreate(&player->player_obj->rot, &fwd,
                                                  &player->player_obj->rot, 8);
                HuPrcSleep(8);
                goto turnStart;

            newTurn:
                MBMasuEventCall(-4, 7);
                // Hide all player models
                Hu3DMotionClear(MBPlayerGet(0)->player_obj->omObj1->model[0]);
                Hu3DMotionClear(MBPlayerGet(1)->player_obj->omObj1->model[0]);
                Hu3DMotionClear(MBPlayerGet(2)->player_obj->omObj1->model[0]);
                Hu3DMotionClear(MBPlayerGet(3)->player_obj->omObj1->model[0]);

                MBPlayerMotionSet(-1, -1, 2);
                MBCameraFocusModeSet(1);

                if (system->current_player_index == 4) {
                    MBKSuitMasuPut();
                }

                // Camera setup
                if (D_800A12CC_main == 0) {
                    mbCameraZoomKeep = 1.0f;
                    MBCameraZoomSet(1.0f);
                    HuPrcChildLink(mainProc, MBScissorWipeIn());
                } else if (system->current_player_index == 4 || system->current_player_index == 0) {
                    mbCameraZoomKeep = 1.0f;
                    MBCameraZoomSet(1.0f);
                    HuPrcChildLink(mainProc, MBScissorWipeIn());
                } else {
                    mbCameraZoomKeep = 1.0f;
                    HuPrcChildLink(mainProc, MBCameraZoomMotStart(1.0f));
                }

                HuPrcChildWait();
            default:
                HuPrcSleep(4);
                MBPlayerVibrate(-1, 3);
                HuPrcChildLink(mainProc, MBTelopCreate(system->current_player_index));
                HuPrcChildWait();
                MBMasuEventCall(-5, 7);
                goto turnStart;
            case 6:
            case 16:
                HuPrcSleep(0x1E);
                goto spaceDone;

            case 9:
                MBKettouResultExec();
                goto spaceDone;

            case 10:
            turnStart:
                // STATE 10: Dice roll and movement
                MBHelpBoardCreate();
                mbCameraZoomKeep = 1.3f;
                HuPrcChildLink(mainProc, MBCameraZoomMotStart(1.3f));
                childProc = MBDiceRollCreate(system->current_player_index);
                HuPrcChildWait();
                HuPrcSleep(1);

                if (system->current_player_index != 4) {
                    mbCameraBtnF = 1;
                    mbItemBtnF = 1;
                    mbItemUseBtnF = 1;
                    mbdMgCallHis = 1;
                }

                HuPrcChildLink(mainProc, childProc);
                HuPrcChildWait();
                MBHelpBoardKill();

                mbCameraBtnF = 0;
                mbItemUseBtnF = 0;
                mbWalkNum = MBDiceValGet(system->current_player_index);

                if (mbMasuEventResult == 0 && (player->rev & 0x80)) {
                    player->nlink = player->blink;
                    player->nidx = player->bidx;
                    player->rev ^= 1;
                }

                spaceIdx = MBMasuCurGet();
                mbMasuEventResult = MBMasuEventCall(spaceIdx, 9);
                MBPlayerMotionSet(-1, 0, 2);

                while (mbWalkNum != 0) {
                    short oldLink;
                    short oldIdx;
                    MBMasuEventCall(spaceIdx, 8);

                    // Save current position
                    oldLink = player->clink;
                    oldIdx = player->cidx;

                    // Update to next position
                    player->clink = player->nlink;
                    player->cidx = player->nidx;

                    // Update walk speed animations
                    for (i = 0; i < 4; i++) {
                        MBPlayerPosFixSet(i, (system->walk_speed * 5) + 5);
                    }

                    // Restore position temporarily
                    player->clink = oldLink;
                    player->cidx = oldIdx;

                    // Check if next space requires jumping
                    space = MBMasuGet(MBMasuLinkMasuIdGet(player->nlink, player->nidx));

                    if ((space->unk_02 & 0x8000) || MBPlayerJumpCheck(system->current_player_index)) {
                        // Jump animation
                        CharFXPlayPlayer(0x3A, system->current_player_index);
                        MBPlayerMotionSet(-1, 2, 0);

                        switch (system->walk_speed) {
                            case 0:
                                player->player_obj->velocity.y = 8.0f;
                                player->player_obj->velocity.z = -2.0f;
                                MBPlayerPosMoveSet(system->current_player_index, 7);
                                break;
                            case 1:
                                player->player_obj->velocity.y = 4.0f;
                                player->player_obj->velocity.z = -0.5f;
                                MBPlayerPosMoveSet(system->current_player_index, 0xF);
                                break;
                            case 2:
                                player->player_obj->velocity.y = 2.0f;
                                player->player_obj->velocity.z = -0.125f;
                                MBPlayerPosMoveSet(system->current_player_index, 0x1E);
                                break;
                        }
                    } else {
                        // Normal walk animation
                        if (player->player_obj->unk46 != 0) {
                            MBPlayerMotionSet(-1, 0, 2);
                        }

                        switch (system->walk_speed) {
                            case 0:
                                Hu3DMotionSpeedSet(player->player_obj->omObj1->model[0], 2.0f);
                                MBPlayerPosMoveSet(system->current_player_index, 5);
                                break;
                            case 1:
                                Hu3DMotionSpeedSet(player->player_obj->omObj1->model[0], 1.0f);
                                MBPlayerPosMoveSet(system->current_player_index, 0xA);
                                break;
                            case 2:
                                Hu3DMotionSpeedSet(player->player_obj->omObj1->model[0], 0.75f);
                                MBPlayerPosMoveSet(system->current_player_index, 0xF);
                                break;
                        }
                        Hu3DMotionSpeedSet(player->player_obj->omObj1->model[0], 1.0f);
                    }

                    // Update position
                    player->blink = player->clink;
                    player->bidx = player->cidx;
                    player->clink = player->nlink;
                    player->cidx = player->nidx;

                    // Calculate next index based on direction
                    if (player->rev & 1) {
                        player->nidx = player->nidx - 1;
                    } else {
                        player->nidx = player->nidx + 1;
                    }

                    spaceIdx = MBMasuLinkMasuIdGet(player->clink, player->cidx);
                    space = MBMasuGet(spaceIdx);
                    MBMasuCurSet(spaceIdx);

                    // Handle passing over certain space types
                    switch (space->space_type) {
                        case SPACE_BLUE:
                        case SPACE_RED:
                        case SPACE_HAPPENING:
                        case SPACE_CHANCE_TIME:
                        case SPACE_ITEM:
                        case SPACE_BANK:
                        case SPACE_BATTLE:
                        case SPACE_BOWSER:
                        case SPACE_GAME_GUY:
                            MBDiceNumberDec(system->current_player_index);
                            mbWalkNum--;
                            MBMasuPopStart(spaceIdx);
                            break;
                    }

                    // Play appropriate sound effect
                    if (mbWalkNum != 0) {
                        sMBMasuPassSoundPlay(space->space_type);
                    } else {
                        sMBMasuStopSoundPlay(space->space_type);
                    }

                    MBItemKSuitWalkExec();
                    mbMasuEventResult = MBMasuEventCall(spaceIdx, 1);

                    if (mbExitReq < 0) {
                        continue;
                    }

                    mbGameMode = 2;
                    HuPrcSleep(-1);
                    case 2:
                        if (mbMasuEventResult & 1) {
                            spaceIdx = MBMasuCurGet();
                            mbMasuEventResult = MBMasuEventCall(spaceIdx, 2);
                            if (mbExitReq >= 0) {
                                mbGameMode = 3;
                                HuPrcSleep(-1);
                            }
                        }
                        /* fallthrough */
                    case 3:
                        if (mbMasuEventResult & 2) {
                            mbWalkNum = 0;
                            continue;
                        }
                        MBDiceNumberDisp(system->current_player_index);
                        HuPrcSleep(0xA);
                }

                if (system->current_board_index == 3) {
                    GwSystem.boardData.halfWordBytes[4] = 0;
                }

                // Handle reverse direction cleanup
                if (player->rev & 0x80) {
                    if (player->rev & 1) {
                        // Swap blink/nlink and bidx/nidx
                        linkSwap = player->blink;
                        player->blink = player->nlink;
                        player->nlink = linkSwap;

                        idxSwap = player->bidx;
                        player->bidx = player->nidx;
                        player->nidx = idxSwap;
                    }
                    player->rev &= ~(0x80 | 0x1);
                }

                MBPlayerMotionSet(-1, -1, 2);
                spaceIdx = MBMasuLinkMasuIdGet(player->clink, player->cidx);

                switch (MBMasuGet(spaceIdx)->space_type) {
                    case SPACE_HAPPENING:
                        MBPlayerVibrate(-1, 3);
                        player->stats.prize.hatenaPrize++;
                        break;
                    case SPACE_RED:
                        MBPlayerVibrate(-1, 1);
                        player->stats.prize.redPrize++;
                        break;
                    case SPACE_BLUE:
                        player->stats.prize.bluePrize++;
                        break;
                    case SPACE_CHANCE_TIME:
                        MBPlayerVibrate(-1, 4);
                        player->stats.prize.eventPrize++;
                        break;
                    case SPACE_GAME_GUY:
                        MBPlayerVibrate(-1, 4);
                        player->stats.prize.gamblePrize++;
                        break;
                    case SPACE_BOWSER:
                        MBPlayerVibrate(-1, 2);
                        player->stats.prize.kupaPrize++;
                        break;
                    case SPACE_BATTLE:
                        MBPlayerVibrate(0, 2);
                        MBPlayerVibrate(1, 2);
                        MBPlayerVibrate(2, 2);
                        MBPlayerVibrate(3, 2);
                        player->stats.prize.battlePrize++;
                        break;
                    case SPACE_ITEM:
                        MBPlayerVibrate(-1, 2);
                        player->stats.prize.itemPrize++;
                        break;
                    case SPACE_BANK:
                        MBPlayerVibrate(-1, 3);
                        player->stats.prize.bankPrize++;
                        break;
                }

                mbGameMode = 4;
                mbMasuEventResult = MBMasuEventCall(spaceIdx, 3);

                if (mbExitReq < 0) {
                    goto moveDone;
                }
                HuPrcSleep(-1);
                /* fallthrough */
            case 4:
                // STATE 4 & 5: Additional space handling
                if (mbMasuEventResult & 1) {
                    mbMasuEventResult = MBMasuEventCall(MBMasuCurGet(), 4);

                    if (mbExitReq >= 0) {
                        mbGameMode = 5;
                        HuPrcSleep(-1);
                    }
                }
                /* fallthrough */
            case 5:
                HuPrcSleep(30);
            moveDone:

                // Return player to space position
                MBVecForwardSet(&fwd);
                MBVecSpinCreate(&player->player_obj->rot, &fwd,
                                                  &player->player_obj->rot, 8);

                spaceIdx = MBMasuLinkMasuIdGet(player->clink, player->cidx);
                space = MBMasuGet(spaceIdx);

                if (kakusiMasuStar == spaceIdx || D_800D4080_main != 0) {
                    MBPlayerVibrate(-1, 5);
                    HuPrcChildLink(mainProc, MBCameraZoomMotStart(1.6f));
                    childProc = MBKakusiStarCreate(system->current_player_index);
                    MBHitBlockWaitSet();

                    // Display message window
                    HuWinMesMaxSizeGet(1, winSize, 0x3F00);
                    winId = HuWinPortraitCreate(-1, 0xA0 - (winSize[0] / 2), 0x96, winSize[0], winSize[1], 0);
                    HuWinMesSet(winId, 0x3F00, -1, -1);
                    HuWinPortraitOpen(winId);
                    HuWinInputLockSet(winId, 1);
                    HuPrcChildWait();

                    HuWinInputLockSet(winId, 0);
                    MBWinInputWait(winId, player->turn);
                    HuWinPortraitClose(winId, 0);
                    HuWinKill(winId);
                    MBHitBlockWaitReset();

                    // Wait for player input
                    while (!(MBHitBlockWaitGet())) {
                        HuPrcVSleep();
                    }

                    // Display follow-up message
                    HuWinMesMaxSizeGet(1, winSize, 0x3F01);
                    winId = HuWinPortraitCreate(-1, 0xA0 - (winSize[0] / 2), 0x96, winSize[0], winSize[1], 0);
                    HuWinMesSet(winId, 0x3F01, -1, -1);
                    HuWinPortraitOpen(winId);
                    MBWinInputWait(winId, player->turn);
                    HuWinPortraitClose(winId, 0);
                    HuWinKill(winId);
                    MBHitBlockWaitReset();

                    HuPrcChildLink(mainProc, childProc);
                    HuPrcChildWait();
                    HuPrcChildLink(mainProc, MBCameraZoomMotStart(1.3f));
                    HuPrcChildWait();
                    HuPrcSleep(1);

                    // Update star block history
                    kakusiMasuStarHis[kakusiMasuStarHisIdx++] = kakusiMasuStar;
                    kakusiMasuStarHisIdx = kakusiMasuStarHisIdx % 10;
                    kakusiMasuStar = -1;
                    MBBlockMasuUpdate();
                }

                // COIN BLOCK HANDLING (similar structure to star block)
                if (kakusiMasuCoin == spaceIdx || mbKakusiCoinForceF != 0) {
                    MBPlayerVibrate(-1, 5);
                    HuPrcChildLink(mainProc, MBCameraZoomMotStart(1.6f));
                    childProc = MBKakusiCoinCreate(system->current_player_index);
                    MBHitBlockWaitSet();
                    HuWinMesMaxSizeGet(1, coinWinSize, 0x3F00);
                    winId = HuWinPortraitCreate(-1, 0xA0 - (coinWinSize[0] / 2), 0x96, coinWinSize[0], coinWinSize[1], 0);
                    HuWinMesSet(winId, 0x3F00, -1, -1);
                    HuWinPortraitOpen(winId);
                    HuWinInputLockSet(winId, 1);
                    HuPrcChildWait();
                    HuWinInputLockSet(winId, 0);
                    MBWinInputWait(winId, player->turn);
                    HuWinPortraitClose(winId, 0);
                    HuWinKill(winId);
                    MBHitBlockWaitReset();

                    while (!MBHitBlockWaitGet()) {
                        HuPrcVSleep();
                    }

                    HuPrcChildLink(mainProc, childProc);
                    HuPrcChildWait();
                    HuWinMesMaxSizeGet(1, coinWinSize, 0x3F02);
                    winId = HuWinPortraitCreate(-1, 0xA0 - (coinWinSize[0] / 2), 0x96, coinWinSize[0], coinWinSize[1], 0);
                    HuWinMesSet(winId, 0x3F02, -1, -1);
                    HuWinPortraitOpen(winId);
                    MBWinInputWait(winId, player->turn);
                    HuWinPortraitClose(winId, 0);
                    HuWinKill(winId);
                    HuPrcChildLink(mainProc, MBCameraZoomMotStart(1.3f));
                    HuPrcChildWait();
                    HuPrcSleep(1);
                    kakusiMasuCoinHis[kakusiMasuCoinHisIdx++] = kakusiMasuCoin;
                    kakusiMasuCoinHisIdx = kakusiMasuCoinHisIdx % 10;
                    kakusiMasuCoin = -1;
                    MBBlockMasuUpdate();
                }

                // ITEM BLOCK HANDLING
                if (kakusiMasuItem == spaceIdx || mbKakusiItemForceF != 0) {
                    short itemNo;
                    short roll2;
                    MBPlayerVibrate(-1, 5);

                    // Random item selection with weighted probabilities
                    do {
                        itemNo = 0;
                        roll2 = MBRand(100.0f) + 1;

                        while (1) {
                            if (roll2 <= D_80101E70_shared_board[itemNo][1])
                                break;
                            itemNo++;
                        }

                    } while (GwSystem.wackyWatchUsedState != WATCH_AVAILABLE && D_80101E70_shared_board[itemNo][0] == ITEM_WACKY_WATCH);

                    HuPrcChildLink(mainProc, MBCameraZoomMotStart(1.6f));
                    MBKakusiItemCreate(system->current_player_index,
                                                     D_80101E70_shared_board[itemNo][0]);
                    MBHitBlockWaitSet();

                    // Display item message window
                    HuWinMesMaxSizeGet(1, itemWinSize, 0x3F00);
                    winId = HuWinPortraitCreate(-1, 0xA0 - (itemWinSize[0] / 2), 0x96, itemWinSize[0], itemWinSize[1], 0);
                    HuWinMesSet(winId, 0x3F00, -1, -1);
                    HuWinPortraitOpen(winId);
                    HuWinInputLockSet(winId, 1);
                    HuPrcChildWait();

                    HuWinInputLockSet(winId, 0);
                    MBWinInputWait(winId, player->turn);
                    HuWinPortraitClose(winId, 0);
                    HuWinKill(winId);
                    MBHitBlockWaitReset();

                    // Wait for input
                    while (!(MBHitBlockWaitGet() & 0xFF)) {
                        HuPrcVSleep();
                    }

                    MBHitBlockWaitReset();
                    HuWinInsertMesSizeSet(itemNo + 0x3F04, 0);

                    // Display item received message
                    HuWinMesMaxSizeGet(1, itemWinSize, 0x3F03);
                    winId = HuWinPortraitCreate(-1, 0xA0 - (itemWinSize[0] / 2), 0x96, itemWinSize[0], itemWinSize[1], 0);
                    HuWinInsertMesSet(winId, itemNo + 0x3F04, 0);
                    HuWinMesSet(winId, 0x3F03, -1, -1);
                    HuWinPortraitOpen(winId);
                    MBWinInputWait(winId, player->turn);
                    HuWinPortraitClose(winId, 0);
                    HuWinKill(winId);

                    // Check if player has empty item slot
                    if (MBItemFindEmpty(system->current_player_index) == -1) {
                        MBDlgResultWinExec(0x3F0A); // Inventory full message
                    }

                    MBHitBlockWaitSet();
                    HuPrcSleep(5);

                    // Wait for input
                    while (!(MBHitBlockWaitGet() & 0xFF)) {
                        HuPrcVSleep();
                    }

                    HuPrcSleep(0xA);
                    HuPrcChildLink(mainProc, MBCameraZoomMotStart(1.3f));
                    HuPrcChildWait();
                    HuPrcSleep(1);

                    // Update item block history
                    kakusiMasuItemHis[kakusiMasuItemHisIdx++] = kakusiMasuItem;
                    kakusiMasuItemHisIdx = kakusiMasuItemHisIdx % 10;
                    kakusiMasuItem = -1;
                    MBBlockMasuUpdate();
                }

                // Duel check (a happening space does this after its event)
                if (space->space_type == 4) {
                    goto landed;
                } else {
                    short mask;
                    mask = MBKettouPlayerBitGet(1);

                    if (mask == 0) {
                        goto landed;
                    } else {
                        GwSystem.unk_58 = mask;
                        GwSystem.playerIndexVisitingBowser = (1 << player->turn); //?
                        MBPlayerVibrate(player->turn, 3);

                        duelResult = MBKettouExec(player, 0);

                        if (duelResult == 0) {
                            goto landed; //?
                            MBKettouResultExec();
                        } else if (duelResult == 1) {
                            HuPrcSleep(-1);
                        }
                        MBKettouComResultSet();
                    }
                }
                /* fallthrough */
            case 8:
                MBKettouResultExec();
            landed:
                MBPlayerMasuColorSet(-1, space->space_type);
                MBStatusColorSet(system->current_player_index, player->color);

                switch (space->space_type) {
                    case SPACE_BLUE:
                        mult = (GWBoardFlagCheck(2) != 0) ? 2 : 1; // Last 5 turns doubles coins
                        coins = mult * 2;
                        coins += mult;

                    giveCoins:
                        MBCoinChangeCreate(system->current_player_index, coins);
                        MBCoinTakeCreate(system->current_player_index, coins);
                        HuPrcSleep(0x1E);
                        goto spaceDone;

                    case SPACE_RED:
                        mult = (GWBoardFlagCheck(2) != 0) ? 2 : 1;
                        coins = mult * 2;
                        coins += mult;
                        coins = -coins;
                        goto giveCoins;

                    case SPACE_HAPPENING:
                        if (mbHatenaFunc == NULL) {
                            goto spaceDone;
                        }

                        // Execute board-specific happening event
                        HuPrcChildLink(mainProc, omAddPrcObj(mbHatenaFunc, 0x4800, 0, 0));
                        HuPrcChildWait();

                        // Special handling for board 3
                        if (system->current_board_index == 3 && GwSystem.boardData.halfWordBytes[3] != 0) {
                            GwSystem.boardData.halfWordBytes[3] = 0;
                            goto turnStart; // Jump back to state 10 (dice roll)
                        }

                        // Check for another duel minigame
                        rivalMask = MBKettouPlayerBitGet(1);

                        if (rivalMask == 0) {
                            goto spaceDone;
                        }
                        GwSystem.unk_58 = rivalMask;
                        // ?
                        GwSystem.playerIndexVisitingBowser = (1 << MBPlayerGet(CUR_PLAYER)->turn);
                        MBPlayerVibrate(MBPlayerGet(CUR_PLAYER)->turn, 3);

                        duelResult = MBKettouExec(player, 1);

                        if (duelResult == 0) {
                            goto spaceDone;
                        } else if (duelResult == 1) {
                            HuPrcSleep(-1);
                        }
                        MBKettouComResultSet();
                        MBKettouResultExec();
                        goto spaceDone;

                    case SPACE_CHANCE_TIME:
                        mbGameMode = 0x10;

                        // Set up team groups
                        for (i = 0; i < 4; i++) {
                            other = MBPlayerGet(i);
                            other->group = (i != MBPlayerTurnGet());
                        }

                        // Trigger event minigame
                        MBExitOvlDataSet(0x6A, 0, 5, 1);
                        HuPrcSleep(-1);
                        HuPrcSleep(0x1E);
                        goto spaceDone;

                    case SPACE_ITEM:
                        mbItemBtnF = 0;
                        HuPrcSleep(8);

                        // Check if last turn
                        if (system->current_turn == system->total_turns) {
                            MBDlgResultWinExec(0x3C01); // Last turn message
                            goto spaceDone;
                        }

                        // Check if inventory full
                        if (MBItemFindEmpty(system->current_player_index) == -1) {
                            MBDlgResultWinExec(0x3C00); // Inventory full
                            goto spaceDone;
                        }

                        // Toad, Baby Bowser, or most often an item minigame
                        itemRoll = MBRand(5.0f);

                        switch (itemRoll) {
                            case 0:
                                MBItemMasuToadExec(); // Toad
                                goto spaceDone;
                            case 1:
                                MBItemMasuKoopaExec(); // Baby Bowser
                                goto spaceDone;
                            default:
                                // Item minigame
                                if (MBPlayerComCheck(-1) == 0 || system->show_com_minigames == 0) {
                                    goto itemGame;
                                }
                                // COM item minigame logic
                                WipeCreateOut(6, 0x10);
                                HuPrcSleep(0x11);
                                HuPrcSleep(5);
                                WipeCreateIn(6, 0x10);
                                HuPrcSleep(0x11);

                                hostNo = MBRandCheck100(66) ? 0 : 1;

                                // AI decision logic
                                if (!(MBRand(100.0f) >= D_80101C24_shared_board[GwPlayer[system->current_player_index].cpu_difficulty])) {
                                    // AI accepts - determine item
                                    i = 0;
                                    rank = BoardPlayerRankCalc(system->current_player_index);
                                    rowNo = D_80101D2C_shared_board[hostNo][rank][BoardGetTurnTier(-1)];
                                    roll = MBRand(100.0f);

                                    // Find item based on weighted table
                                    for (i = 0; i < 8; i++) {
                                        if (D_80101C8C_shared_board[hostNo][rowNo][i] > roll) {
                                            break;
                                        }
                                    }

                                    // Display message
                                    MBDlgWinInsertCreate(-1, 0x3C22, D_80101C4C_shared_board[hostNo][i], 0, 0, 0, 0);
                                    MBDlgWinClose();
                                    MBDlgWinKill();

                                    // Store item
                                    GwPlayer[system->current_player_index].bonusCoin = D_80101C2C_shared_board[hostNo][i];

                                    // Display item sprite with animation
                                    sprGrp = HuSprGrpCreate(1, 5);
                                    data = DataRead(mbItemSprFileTbl[D_80101C2C_shared_board[hostNo][i]]);
                                    anim = HuSprResRead(data);
                                    DataClose(data);

                                    HuSprResSet(sprGrp, 0, anim, 0);
                                    HuSprPriSet(sprGrp, 0, 0xA);
                                    HuSprAnmModeSet(sprGrp, 0, 0);
                                    HuSprAttrSet(sprGrp, 0, 0x180C);
                                    HuSprPosSet(sprGrp, 0, 0xA0, 0x5A);
                                    HuSprAlphaSet(sprGrp, 0, 0);
                                    HuAudFXPlay(0x10);

                                    // Animate sprite appearing
                                    for (i = 0; i < 0xA; i++) {
                                        HuSprAlphaSet(sprGrp, 0, (i * 25));
                                        HuPrcVSleep();
                                    }

                                    HuSprAlphaSet(sprGrp, 0, 0x100);
                                    HuPrcSleep(5);
                                    MBPlayerMotionSet(-1, 5, 0);
                                    HuPrcSleep(5);
                                    CharFXPlayPlayer(0x2BD, system->current_player_index);
                                    HuPrcSleep(0x14);
                                    MBPlayerMotionShiftSet(-1, -1, 0, 5, 2);
                                    HuPrcSleep(0xA);

                                    // Clean up sprite
                                    HuSprGrpKill(sprGrp);
                                    HuSprKill(anim);
                                    goto giveItem;
                                }

                                MBDlgResultWinExec(0x3C32);
                                goto spaceDone;

                            itemGame:
                                MBStatusItemIconHide();

                                for (i = 0; i < 4; i++) {
                                    GwPlayer[i].group = 1;
                                }

                                player->group = 0;
                                HuPrcChildLink(mainProc, MBMgCallItemCreate());
                                HuPrcChildWait();

                                mbGameMode = 0x11;
                                mbExitReq = 2;
                                mbExitMusFadeF = 1;
                                D_800D1360.unk_20 = 6;
                                HuPrcSleep(-1);
                                goto spaceDone;
                        }

                    giveItem:

                        GwPlayer[system->current_player_index].itemNo[MBItemFindEmpty(system->current_player_index)] =
                            GwPlayer[system->current_player_index].bonusCoin;
                        HuPrcSleep(0x1E);
                        goto spaceDone;
                    case SPACE_BATTLE:
                        if (!(sMBBattleExec(player))) {
                            goto spaceDone;
                        } else {
                            mbItemBtnF = 0;
                            MBStatusItemIconHide();
                            HuPrcChildLink(mainProc, MBMgCallBattleCreate());
                            HuPrcChildWait();
                            mbGameMode = 0x12;
                            mbExitReq = 2;
                            mbExitMusFadeF = 1;
                            D_800D1380_main = 8;
                            HuPrcSleep(-1);
                        }

                    battleDone:
                        for (i = 0; i < 4; i++) {
                            if (GwPlayer[i].bonusCoin != 3) {
                                break;
                            }
                        }

                        if (i >= 4) {
                            // Everyone is in last place, so nobody won
                            sMBBattleRefundExec();
                        }

                        goto spaceDone;
                    case SPACE_BOWSER:
                        mbGameMode = 6;
                        GwSystem.playerIndexVisitingBowser = system->current_player_index;
                        MBExitOvlDataSet(0x50, 0, 3, 1);
                        HuPrcSleep(-1);
                        HuPrcSleep(0x1E);
                        goto spaceDone;

                    case SPACE_GAME_GUY:
                        HuPrcSleep(8);

                        // Create game guy object
                        guy = MBModelCreate(0x3E, NULL);
                        MBModelTempAllocFree(guy);
                        HuVecCopy3F(&guy->coords, &player->player_obj->coords);
                        guy->velocity.x = 100.0f;

                        // Animate game guy appearing on screen
                        while (guy->velocity.x >= 30.0f) {
                            guy->velocity.x -= 2.0f;
                            HuPrcVSleep();
                        }

                        childProc = MBModelFloatCreate(guy, 5.0f, 2.0f);
                        HuAudFXPlay(0x2A1);

                        if (GwPlayer[system->current_player_index].coin != 0) {
                            // Take all coins
                            MBDlgWinExec(0xA, 0x2F00);
                            GwPlayer[system->current_player_index].gameCoin =
                                GwPlayer[system->current_player_index].coin;

                            MBCoinChangeCreate(system->current_player_index,
                                               -GwPlayer[system->current_player_index].coin);
                            MBCoinTakeCreate(system->current_player_index,
                                                              -GwPlayer[system->current_player_index].coin);
                            HuPrcSleep(0x1E);
                            MBDlgWinExec(0xA, 0x2F02);
                            omDelPrcObj(childProc);

                            // Animate game guy leaving with player
                            while (guy->velocity.x >= 10.0f) {
                                guy->velocity.x -= 2.0f;
                                HuPrcVSleep();
                            }

                            MBModelJumpSet(guy, 2.0f, 0.0001f);
                            MBModelJumpSet(player->player_obj, 2.0f, 0.0001f);
                            HuPrcSleep(0x1E);
                        } else {
                            MBDlgWinExec(0xA, 0x2F01);
                            omDelPrcObj(childProc);
                            // Animate game guy leaving alone
                            while (guy->velocity.x <= 100.0f) {
                                guy->velocity.x += 4.0f;
                                HuPrcVSleep();
                            }
                            MBModelKill(guy);
                            goto turnEnd;
                        }

                        if (MBPlayerComCheck(-1) != 0 && system->show_com_minigames != 0) {
                            // COM game guy - immediate result
                            WipeCreateOut(9, 0x10);
                            HuPrcSleep(0x11);
                            MBModelKill(guy);
                            MBModelJumpSet(player->player_obj, 0, 0);
                            player->player_obj->velocity.x = 0.0f;
                            HuPrcSleep(5);
                            WipeCreateIn(9, 0x10);
                            HuPrcSleep(0x11);

                            // Weighted random multiplier
                            multRoll = MBRand(GAME_GUY_RANDOM_MAX) + 1;

                            for (i = 0; i < ARRAY_COUNT(mbGameGuyComStatTbl); i++) {
                                if (mbGameGuyComStatTbl[i].weight >= multRoll) {
                                    break;
                                }
                            }

                            multiplier = mbGameGuyComStatTbl[i].multiplier;

                            if (multiplier != 0) {
                                // Won multiplier
                                prize = GwPlayer[system->current_player_index].gameCoin * multiplier;

                                if (prize > 999) {
                                    prize = 999;
                                }

                                sprintf(numStr, "%d", prize);
                                MBDlgWinInsertCreate(-1, 0x2F03, (s32)numStr, 0, 0, 0, 0);
                                MBDlgWinClose();
                                MBDlgWinKill();

                                MBCoinChangeCreate(system->current_player_index, prize);
                                MBCoinTakeCreate(system->current_player_index, prize);
                                HuPrcSleep(0x14);
                                MBPlayerMotionSet(-1, 5, 0);
                                CharFXPlayPlayer(0x274, system->current_player_index);
                                MBPlayerMotionWait(-1);
                            } else {
                                // Lost everything
                                MBDlgWinExec(-1, 0x2F04);
                                MBPlayerMotionSet(-1, 3, 0);
                                CharFXPlayPlayer(0x286, system->current_player_index);
                                MBPlayerMotionWait(-1);
                                HuPrcSleep(0x14);
                            }

                            MBPlayerMotionShiftSet(-1, -1, 0, 5, 2);
                            HuPrcSleep(0xA);
                            goto turnEnd;
                        } else {
                            // Setup for game guy minigame
                            mbGameMode = 0x13;
                            mbExitReq = 2;
                            mbExitMusFadeF = 1;
                            D_800D1360.unk_20 = 9;

                            for (i = 0; i < 4; i++) {
                                GwPlayer[i].group = 1;
                            }
                            player->group = 0;

                            // Select minigame based on weighted random
                            gameRoll = MBRand(100.0f);
                            gameNo = 0;

                            for (gameNo = 0; gameNo < ARRAY_COUNT(D_80101C04_shared_board); gameNo++) {
                                if (D_80101C04_shared_board[gameNo] > gameRoll) {
                                    break;
                                }
                            }

                            if (gameNo == ARRAY_COUNT(D_80101C04_shared_board)) {
                                gameNo = ARRAY_COUNT(D_80101C04_shared_board) - 1;
                            }

                            system->minigame_index = D_80101C00_shared_board[gameNo];
                            GwSystem.playerIndexVisitingBowser = system->current_player_index;
                        }

                        HuPrcSleep(-1);
                        goto coinPrize;

                    case SPACE_UNK:
                    case SPACE_BANK:
                    case SPACE_START:
                    case SPACE_UNK2: // Mushroom space? (from mp1)
                    case SPACE_UNK3:
                    case SPACE_ARROW:
                    case SPACE_STAR:
                    default:
                        goto spaceDone;
                }
            case 17:
                goto giveItem;
            case 18:
                goto battleDone;
            case 19:
            coinPrize:
                sMBCoinPrizeExec();
            spaceDone:
                mbGameMode = 7;
                mbMasuEventResult = MBMasuEventCall(spaceIdx, 5);
                if (mbExitReq < 0) {
                    goto turnEnd;
                }
                HuPrcSleep(-1);
            case 7:
                HuPrcSleep(0x1E);
            turnEnd:
                mbItemBtnF = 0;

                // END OF TURN: Check for end of round minigames
                if (system->current_player_index >= 3) {
                    MBMasuEventCall(-3, 7);
                    Hu3DMotionClear(MBPlayerGet(3)->player_obj->omObj1->model[0]);
                    D_800A12D4_main = 0;
                    MBStatusItemIconHide();

                    HuPrcChildLink(mainProc, MBMgCallCreate());
                    HuPrcChildWait();

                    if (system->minigame_index >= 0) {
                        mbGameMode = 0;

                        // After the minigame: 3 is the next turn, 0x23 the end of the game
                        if (system->total_turns >= 0 && system->current_turn >= system->total_turns) {
                            if (GwSystem.wackyWatchUsedState == WATCH_USED) {
                                mbExitReq = 3;
                            } else {
                                mbExitReq = 0x23;
                            }
                        } else {
                            mbExitReq = 3;
                        }
                        mbExitMusFadeF = 1;
                        D_800D1360.unk_20 = 0xA;

                        for (statusNo = 0; statusNo < 4; statusNo++) {
                            MBStatusColorGet(statusNo);
                        }

                        HuPrcSleep(-1);
                    }
                }

                // Check for game end condition
                if (MBLast5Check() != 0) {
                    mbGameMode = 0;
                    mbExitReq = 1;
                    HuPrcSleep(-1);
                }

                HuPrcSleep(4);

                HuPrcChildLink(mainProc, MBScissorWipeOut());
                HuPrcChildWait();

                MBNextPlayerTurn();

                // Hide all players
                for (i = 0; i < 4; i++) {
                    MBPlayerForwardSet(i);
                    MBMotionSet(MBPlayerGet(i)->player_obj, -1, 2);
                }

                HuPrcVSleep();

                if (GwSystem.current_board_index == CHILLY_WATERS && GWBoardFlagCheck(0x12) != 0) {
                    MBMasuDispOn();
                    GWBoardFlagClear(0x12);
                }

                MBCameraViewSnap(NULL);
                mbGameMode = 1;
        }
    }
}

// Let the player look around the map, then leave the board.
static void MBMapViewExitProc(void) {
    HuPrcVSleep();
    MBMapScrollExec(GwPlayer[GwSystem.current_player_index].pad);
    MBExit();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Watch the buttons for the pause menu and the other controls usable during a turn.
static void sMBPadProc(void) {
    Vec2f camPos;
    s32 turnNo;
    s32 i;
    s32 comItem;
    s32 padNo;

    while (1) {
        HuPrcVSleep();
        if (WipeStatGet() != 0) {
            continue;
        }
        if (mbItemBtnF == 0) {
            continue;
        }
        if (WipeState == 3) {
            continue;
        }
        turnNo = MBPlayerTurnGet();
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            if ((ContBtnDown[i] & START_BUTTON) && GwPlayer[GwSystem.current_player_index].itemTurn == 0) {
                MBDiceSoundStop(turnNo);
                MBCameraPos2DGet(&camPos);
                MBCameraPos2DSet(&camPos);
                MBPauseCreate(i);
                MBDiceSoundResume(turnNo);
                break;
            }
            if (MBPlayerComCheck(i) == 0) {
                padNo = GwPlayer[i].pad;
                if (i == turnNo) {
                    if (mbItemUseBtnF != 0 && (ContBtnDown[padNo] & B_BUTTON)) {
                        if (!(GwSystem.cur_player_used_item & 1)) {
                            MBHelpBoardKill();
                            MBDiceSoundStop(i);
                            MBItemSelExec(i, -1);
                            MBDiceSoundResume(i);
                        }
                        break;
                    }
                    if (mbBranchHelpF != 0 && (ContBtnDown[padNo] & B_BUTTON)) {
                        MBDiceSoundStop(turnNo);
                        MBItemViewExec(turnNo);
                        MBDiceSoundResume(turnNo);
                        break;
                    }
                    if (mbCameraBtnF != 0 && (ContBtnDown[padNo] & R_TRIG)) {
                        MBDiceSoundStop(turnNo);
                        MBMapScrollExec(padNo);
                        MBDiceSoundResume(turnNo);
                        break;
                    }
                    if (mbCameraBtnF != 0 && (ContBtnDown[padNo] & Z_TRIG)) {
                        MBDiceSoundStop(turnNo);
                        MBMapFullExec(padNo);
                        MBDiceSoundResume(turnNo);
                        break;
                    }
                }
            } else if (mbItemUseBtnF != 0 && mbdMgCallHis != 0) {
                if (i == turnNo) {
                    comItem = MBComItemDecide();
                    if (comItem == -1) {
                        mbdMgCallHis = 0;
                    } else {
                        MBHelpBoardKill();
                        MBDiceSoundStop(turnNo);
                        MBItemSelExec(turnNo, comItem);
                        MBDiceSoundResume(turnNo);
                    }
                }
            }
        }
    }
}

// Entry point: set the board up and start the loop.
void MBStart(u32 startNo) {
    GW_PLAYER *player;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        s16 masuId;
        player = MBPlayerGet(i);
        masuId = MBMasuLinkMasuIdGet(player->clink, player->cidx);
        MBPlayerPosMasuSet(i, masuId);
    }

    MBBackDecodeFast();
    MBCameraScrollDivSet(1.0f);
    MBCameraSpeedSet(-1.0f);
    Hu3DBGColorF = 1;
    switch (startNo) {
        case 0:
            switch (mbGameMode) {
                case 0:
                case 1:
                    WipeCreateIn(0, 0);
                    MBScissorClosedSet();
                    break;
                default:
                    if (mbReturnWipeType != -1) {
                        if (mbReturnWipeType == 0) {
                            WipeColorSet(255, 255, 255);
                        } else {
                            WipeColorSet(0, 0, 0);
                        }
                        WipeCreateIn(mbReturnWipeType, 0x10);
                        mbReturnWipeType = -1;
                        MBPlayerVibrate(0, 0);
                        MBPlayerVibrate(1, 0);
                        MBPlayerVibrate(2, 0);
                        MBPlayerVibrate(3, 0);
                    } else {
                        WipeCreateIn(0xFF, 0x10);
                    }
                    MBCameraZoomSet(mbCameraZoomKeep);
                    MBScissorFullSet();
                    break;
            }
            MBCameraPos3DSet(&GwPlayer[GwSystem.current_player_index].player_obj->coords);
            omAddPrcObj(MBMain, 0xEFFF, 0x3000, 0);
            omAddPrcObj(sMBExitProc, 0x1005, 0, 0);
            omPrcSetStatBit(omAddPrcObj(sMBPadProc, 0x1001, 0, 0), 0x80);
            mbCameraBtnF = 0;
            mbItemBtnF = 0;
            mbItemUseBtnF = 0;
            mbBranchHelpF = 0;
            omAddPrcObj(sMBCameraFocusProc, 0x1005, 0, 0);
            MBCameraFocusModeSet(1);
            if (HuSndMusVolGet(HuAudSeqId) < 0x7F) {
                MBMusicFadeUp();
                return;
            }
            return;
        case 1:
            MBCameraPos3DSet(&GwPlayer[GwSystem.current_player_index].player_obj->coords);
            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                MBStatusColorSet(i, MBPlayerGet(i)->color);
            }
            omAddPrcObj(sMBExitProc, 0x1005, 0, 0);
            omPrcSetStatBit(omAddPrcObj(MBMapViewExitProc, 0x1005, 0, 0), 0x80);
            mbCameraBtnF = 1;
            return;
        case 2:
            MBStatusHideAll();
            MBCameraFocusModeSet(0);
            break;
    }
}

// Ask to leave the board with exit flag 0x40 and have the board loaded again. Not called by any C
// code.
void func_800FF75C_shared_board(s16 wipeType) {
    D_800CD2A0_main.unk_02 = 1;
    mbExitReq = 0x40;
    D_800D1380_main = wipeType;
    mbExitMusFadeF = 0;
}

// Set the kind of fade used when the board next fades in. Not called by any C code.
void MBExitWipeSet(s32 wipeType) {
    mbReturnWipeType = wipeType;
}

// Ask to leave the board for another overlay.
void MBExitOvlDataSet(s32 ovlId, s32 event, s32 wipeType, s32 fadeF) {
    mbExitOvlId = ovlId;
    mbExitOvlEvent = event;
    mbExitReq = 8;
    D_800D1380_main = wipeType;
    mbExitMusFadeF = fadeF;
}

// Ask to leave the board and call another overlay, with a wipe of the given kind.
void MBExitOvlSet(s32 ovlId, s16 event, s16 wipeType) {
    MBExitOvlDataSet(ovlId, event, wipeType, 0);
}

// Let the board's exit process leave even with no exit flag set. The argument is not used.
void MBExitReqSet(s32 unused) {
    omSysExitReq = 1;
}

// Ask to leave the board for good, with the given wipe and music fade. Not called by any C code.
void func_800FF800_shared_board(s16 wipeType, s16 fadeF) {
    mbExitReq = 0x10;
    D_800D1380_main = wipeType;
    mbExitMusFadeF = fadeF;
    MBOvlBoardEnd();
}

// Return the exit flags, -1 while no exit has been asked for.
s16 MBExitTypeGet(void) {
    return mbExitReq;
}

// Reload the background tiles and jump the camera to pos (the current player if NULL).
void MBCameraViewSnap(Vec *pos) {
    f32 div;
    f32 speed;

    MBBackDecodeStop();
    MBBackDecodeStart();
    speed = MBCameraSpeedGet();
    MBCameraSpeedSet(-1.0f);
    div = MBCameraScrollDivGet();
    MBCameraScrollDivSet(1.0f);
    MBBackDecodeFast();

    if (pos == NULL) {
        pos = &MBPlayerGet(CUR_PLAYER)->player_obj->coords;
    }

    MBCameraPos3DSet(pos);
    HuPrcVSleep();
    MBCameraScrollDivSet(div);
    MBCameraSpeedSet(speed);
}
