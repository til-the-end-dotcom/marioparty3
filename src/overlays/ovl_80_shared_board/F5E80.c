#include "common.h"
#include "F2910.h"
#include "ECA50.h"
#include "FA250.h"
#include "105D50.h"
#include "106A50.h"
#include "10C230.h"
#include "1006F0.h"
#include "113520.h"
#include "FFB10.h"
#include "EE660.h"
#include "F5E80.h"
#include "F5B90.h"
#include "113750.h"
#include "EB2F0.h"
#include "101840.h"
#include "F9DE0.h"
#include "F5070.h"
#include "mallocblock.h"
#include "malloc.h"

// Using items on the board, the turn and minigame banners ("telop"), and the guide
// character shown in the corner during messages.

typedef struct TelopData {
    s32 state;
    s32 playerNo;
    char unk_08[8];
} TelopData;

extern char* D_80101170_shared_board[];
extern Vec D_8010125C_shared_board;
extern s8 D_80101194_shared_board[];
extern f32 D_80102D94_shared_board;
extern u8 D_80102D36_shared_board;
extern s16 mbWarpSwapPlayer1;
extern s16 mbWarpSwapPlayer2;
extern f32 D_801049F8_shared_board[2];
extern s32 D_80101060_shared_board[];
extern s32 D_801010F8_shared_board[];
extern s16 D_80101148_shared_board[];
extern s16 D_80102D34_shared_board;
extern s16 D_80102D38_shared_board;
extern s16 D_80102D3A_shared_board[];
extern omObjData* D_80102D40_shared_board;
extern omObjData* D_80102D44_shared_board;
extern char D_80102CC0_shared_board[0x20];
extern s16 D_80102D48_shared_board[];
extern s16 D_80102D4C_shared_board[];
extern s16 D_801052B8_shared_board[];
extern s16 D_801054B6_shared_board;
extern s16 D_801054B8_shared_board[];
extern s16 D_801054F8_shared_board;
extern Vec D_80102D60_shared_board;
extern Vec D_80102D6C_shared_board;
extern Vec D_80102D78_shared_board;
extern Vec D_80102D84_shared_board;
extern Vec D_80102D90_shared_board;
extern Object* D_80102D54_shared_board;
extern s16 D_80102CE0_shared_board[];
extern s32 D_80102D58_shared_board;
extern s8 D_8010118C_shared_board[];
extern s32 mbItemSelNo;
extern s32 D_80102CB4_shared_board;
extern s16 D_801010E8_shared_board[][2];
extern s32 D_80102CB0_shared_board;
extern s32 (*MBItemFunctions[])(void);
extern s32 D_800D41B0_main[];

typedef struct TelopLast5Frames {
    u8 frame[10];
} TelopLast5Frames;

extern TelopLast5Frames D_80102250_shared_board;
extern s32 D_80102D50_shared_board;

typedef struct TelopPlayerFiles {
    u16 fileNum[8];
} TelopPlayerFiles;

extern TelopPlayerFiles D_8010225C_shared_board;

// s32 mbItemSelNo = -1;
// s8 D_80100F94_shared_board[] = {5, 5, 5, 5, 5, 5, 10, 10, 10, 10, 10, 15, 10, 10, 20, -1, -1, -1, -1, 30};
// s32 D_80100FA8_shared_board[] = {3, 1, 2, 4, 3, 2, 4, 2, 3, 5, 5, 6, 3, 3, 7, 4, 6, 6, 6};
// s32 D_80100FF4_shared_board[] = {3, 1, 2, 4, 3, 2, 4, 2, 3, 5, 5, 8, 1, 3, 10, 1, 7, 6, 9};
// s32 D_80101040_shared_board[] = {0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71};

// TODO: fix (u8*)text hack
// Passes text to HuWinStrConvert with a value from a per-character table (purpose unknown).
void func_800E2260_shared_board(s32 playerNo, char *text) {
    if (playerNo == CUR_PLAYER) {
        playerNo = GwSystem.current_player_index;
    }
    HuWinStrConvert((u8 *)text, D_80101060_shared_board[GwPlayer[playerNo].chr]);
}

void MBItemWarpBlockSwapInit(void) {
    mbWarpSwapPlayer1 = -1;
    mbWarpSwapPlayer2 = -1;
}

// Nonzero if the two values differ in their low 16 bits.
s16 MBPlayerNoDiffCheck(s32 playerNo1, s32 playerNo2) {
    return ((playerNo2 ^ playerNo1) << 0x10) != 0;
}

// Remember the two players to swap, putting the current player first.
static void sMBItemWarpBlockSwapSet(s16 playerNo1, s16 playerNo2) {
    if (playerNo2 == MBPlayerTurnGet()) {
        mbWarpSwapPlayer1 = playerNo2;
        mbWarpSwapPlayer2 = playerNo1;
        return;
    }
    mbWarpSwapPlayer1 = playerNo1;
    mbWarpSwapPlayer2 = playerNo2;
}

s32 MBItemWarpBlockSwapPlayerSet(s16 playerNo) {
    sMBItemWarpBlockSwapSet(MBPlayerGet(CUR_PLAYER)->turn, playerNo);
    return 1;
}

// The two players shrink into warp blocks and come out at each other's spaces.
static void MBItemWarpBlockSwap(void) {
    GW_PLAYER *player1;
    GW_PLAYER *player2;
    GW_PLAYER *playerCopy;
    Object *object1;
    Object *object2;
    Object *model;
    f32 stretch;
    f32 squash;
    s32 i;

    MBCameraFocusModeSet(0);
    player1 = MBPlayerGet(mbWarpSwapPlayer1);
    player2 = MBPlayerGet(mbWarpSwapPlayer2);
    player1->stat |= 4;
    player2->stat |= 4;
    object1 = player1->player_obj;
    object2 = player2->player_obj;
    HuAudFXPlay(0x107);
    model = MBModelCreate(0x1C, NULL);
    MBMotionSet(model, -1, 0);
    HuVecCopy3F(&model->coords, &object1->coords);

    for (i = 0; i < 15; i++) {
        stretch = (f32)i / 15.0f;
        squash = 1.0f - stretch;
        stretch += 1.0f;
        object1->scale.x = squash;
        object1->scale.y = stretch;
        object1->scale.z = squash;
        object1->velocity.x += 6.0f;
        HuPrcVSleep();
    }

    object1->scale.x = 0.0f;
    object1->scale.y = 0.0f;
    object1->scale.z = 0.0f;

    HuPrcVSleep();
    object1->flags &= ~2;
    MBModelDispOff(object1);
    MBModelKill(model);
    HuAudFXPlay(0x107);
    model = MBModelCreate(0x1C, NULL);
    MBMotionSet(model, -1, 0);
    HuVecCopy3F(&model->coords, &object2->coords);

    for (i = 0; i < 15; i++) {
        stretch = (f32)i / 15.0f;
        squash = 1.0f - stretch;
        stretch += 1.0f;
        object2->scale.x = squash;
        object2->scale.y = stretch;
        object2->scale.z = squash;
        object2->velocity.x += 6.0f;
        HuPrcVSleep();
    }

    playerCopy = player1;
    MBModelKill(model);
    MBPlayerMasuSwap(mbWarpSwapPlayer1, mbWarpSwapPlayer2);
    MBPlayerPosMasuSet(mbWarpSwapPlayer1, MBMasuLinkMasuIdGet(playerCopy->clink, player1->cidx));
    MBPlayerPosMasuSet(mbWarpSwapPlayer2, MBMasuLinkMasuIdGet(player2->clink, player2->cidx));
    HuAudFXPlay(0x107);
    model = MBModelCreate(0x1C, NULL);
    MBMotionSet(model, -1, 0);
    HuVecCopy3F(&model->coords, &object2->coords);

    for (i = 14; i >= 0; i--) {
        stretch = (f32)i / 15.0f;
        squash = 1.0f - stretch;
        stretch += 1.0f;
        object2->scale.x = squash;
        object2->scale.y = stretch;
        object2->scale.z = squash;
        object2->velocity.x -= 6.0f;
        HuPrcVSleep();
    }

    MBModelKill(model);
    MBPlayerVibrate(mbWarpSwapPlayer2, 3);
    WipeCreateOut(0, 0x10);
    HuPrcSleep(0x10);
    MBCameraPosWarp(&object1->coords, 0);
    MBPlayerPosFixSet(0, 1);
    MBPlayerPosFixSet(1, 1);
    MBPlayerPosFixSet(2, 1);
    MBPlayerPosFixSet(3, 1);
    WipeCreateIn(0, 0x10);
    HuPrcSleep(0x10);
    HuAudFXPlay(0x107);
    object1->flags |= 2;
    MBModelDispOn(object1);
    model = MBModelCreate(0x1C, NULL);
    MBMotionSet(model, -1, 0);
    HuVecCopy3F(&model->coords, &object1->coords);

    for (i = 14; i >= 0; i--) {
        stretch = (f32)i / 15.0f;
        squash = 1.0f - stretch;
        stretch += 1.0f;
        object1->scale.x = squash;
        object1->scale.y = stretch;
        object1->scale.z = squash;
        object1->velocity.x -= 6.0f;
        HuPrcVSleep();
    }

    MBModelKill(model);
    MBPlayerVibrate(mbWarpSwapPlayer1, 3);
    playerCopy->stat &= ~4;
    player2->stat &= ~4;

    if (mbWarpSwapPlayer1 != MBPlayerTurnGet()) {
        HuPrcSleep(15);
        WipeCreateOut(0, 16);
        HuPrcSleep(16);
        MBCameraPosWarp(&MBPlayerGet(CUR_PLAYER)->player_obj->coords, 0);
        WipeCreateIn(0, 16);
        HuPrcSleep(16);
    }

    HuPrcSleep(15);
    MBDlgWinInsertCreate(-1, 0x3A10, mbCharNameMesTbl[GwPlayer[mbWarpSwapPlayer1].chr], mbCharNameMesTbl[GwPlayer[mbWarpSwapPlayer2].chr], 0, 0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    MBCameraFocusModeSet(1);
    MBItemWarpBlockSwapInit();
    omDelPrcObj(NULL);
}

void MBItemWarpBlockSwapCreate(void) {
    Process *proc;

    proc = HuPrcCurrentGet();
    HuPrcChildLink(proc, omAddPrcObj(MBItemWarpBlockSwap, 0x1003, 0, 0));
    HuPrcChildWait();
}

s16 MBItemWarpBlockSwapPlayerGet(void) {
    return mbWarpSwapPlayer1;
}

// Set one of the board-supplied functions that items call.
void MBItemHookSet(s32 idx, void (*func)()) {
    MBItemSubFunctions[idx] = func;
}

s32 MBItemNullExec(void) {
    MBDlgWinInsertCreate(-1, 0x3A00, mbCharNameMesTbl[GwPlayer[GwSystem.current_player_index].chr], 0, 0, 0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    return 0;
}

// The item functions below run when an item is used. Most remove the item and then
// call a function the board supplied. Returning 0 goes back to the item menu.
s32 MBItemKinokoExec(void) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(CUR_PLAYER);

    if ((MBDiceTypeGet(system->current_player_index) == (MB_MAX_PLAYERS - 1)) && player->rev & 0x80) {
        player->rev &= ~0x80;
        MBDlgWinExec(-1, 0x3A2B);
    } else {
        if (MBDiceTypeGet(system->current_player_index) == (MB_MAX_PLAYERS - 1)) {
            MBDlgWinExec(-1, 0x3A27);
        }
        if (player->rev & 0x80) {
            player->rev &= ~0x80;
            MBDlgWinExec(-1, 0x3A29);
        }
    }

    MBDiceBlockKill(GwSystem.current_player_index);
    MBItemSubFunctions[IFUNC_MUSHROOM]();
    GwPlayer[GwSystem.current_player_index].itemNo[mbItemSelNo] = ITEM_NONE;
    MBItemRemoveEmpty(GwSystem.current_player_index);
    MBDiceNumSet(GwSystem.current_player_index, 2);
    MBPlayerVibrate(CUR_PLAYER, 2);
    MBDiceBlockCreate(GwSystem.current_player_index);
    HuPrcSleep(15);
    return 1;
}

s32 MBItemKeymanExec(void) {
    MBItemSubFunctions[IFUNC_17]();
    return 1;
}

s32 MBItemNKinokoExec(void) {
    MBItemSubFunctions[IFUNC_8]();
    GwPlayer[GwSystem.current_player_index].itemNo[mbItemSelNo] = ITEM_NONE;
    MBItemRemoveEmpty(GwSystem.current_player_index);
    MBItemSubFunctions[IFUNC_10]();
    return 1;
}

s32 MBItemRKinokoExec(void) {

    MBItemSubFunctions[IFUNC_8]();
    GwPlayer[GwSystem.current_player_index].itemNo[mbItemSelNo] = ITEM_NONE;
    MBItemRemoveEmpty(GwSystem.current_player_index);
    MBItemSubFunctions[IFUNC_11]();
    return 1;
}

s32 MBItemShopPhoneExec(void) {
    MBItemSubFunctions[IFUNC_14]();
    return 1;
}

s32 MBItemKoopaPhoneExec(void) {
    MBItemSubFunctions[IFUNC_15]();
    return 1;
}

s32 MBItemStarYokeExec(void) {
    MBItemSubFunctions[IFUNC_16]();
    return 1;
}

s32 MBItemRobBoxExec(void) {
    MBItemSubFunctions[IFUNC_PLUNDER_CHEST]();
    return 1;
}

// Duel Glove: run a duel against another player.
s32 MBItemKettouExec(void) {
    s32 result;

    MBItemSubFunctions[IFUNC_7]();
    GwPlayer[GwSystem.current_player_index].itemNo[mbItemSelNo] = ITEM_NONE;
    MBItemRemoveEmpty(GwSystem.current_player_index);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);

    if (MBDiceTypeGet(GwSystem.current_player_index) == (MB_MAX_PLAYERS - 1)) {
        GWBoardFlagSet(0x17);
    } else {
        GWBoardFlagClear(0x17);
    }

    GwSystem.unk_58 = ~(1 << MBPlayerTurnGet());
    GwSystem.playerIndexVisitingBowser = ((1 << MBPlayerTurnGet()) | 0x8000);
    result = MBKettouExec(MBPlayerGet(CUR_PLAYER)); // The original call omits the second argument.

    if (result != 0) {
        if (result == 1) {
            MBGameModeKettouSet();
            MBHelpBoardKill();
            omAllResume();
            HuPrcSleep(-1);
        }
        MBKettouComResultSet();
        MBKettouResultExec();
    }
    return 1;
}

s32 MBItemWarpBlockExec(void) {
    GW_PLAYER *player;
    GW_SYSTEM *system = &GwSystem;

    player = MBPlayerGet(CUR_PLAYER);
    GwPlayer[system->current_player_index].itemNo[mbItemSelNo] = ITEM_NONE;
    MBItemRemoveEmpty(system->current_player_index);

    if (MBDiceTypeGet(system->current_player_index) == (MB_MAX_PLAYERS - 1) && (player->rev & 0x80)) {
        player->rev = player->rev & 0x7F;
        MBDlgWinExec(-1, 0x3A13);
    } else {
        if (MBDiceTypeGet(system->current_player_index) == (MB_MAX_PLAYERS - 1)) {
            MBDlgWinExec(-1, 0x3A11);
        }

        if (player->rev & 0x80) {
            player->rev = player->rev & 0x7F;
            MBDlgWinExec(-1, 0x3A12);
        }
    }

    MBGameModeWarpSet();
    MBItemSubFunctions[IFUNC_WARP_BLOCK]();
    return 1;
}

s32 MBItemSKinokoExec(void) {
    GW_PLAYER *player;
    GW_SYSTEM *system = &GwSystem;

    player = MBPlayerGet(CUR_PLAYER);
    if (MBDiceTypeGet(system->current_player_index) == (MB_MAX_PLAYERS - 1) && (player->rev & 0x80)) {
        player->rev &= 0x7F;
        MBDlgWinExec(-1, 0x3A2C);
    } else {
        if (MBDiceTypeGet(system->current_player_index) == (MB_MAX_PLAYERS - 1)) {
            MBDlgWinExec(-1, 0x3A28);
        }

        if (player->rev & 0x80) {
            player->rev &= 0x7F;
            MBDlgWinExec(-1, 0x3A2A);
        }
    }

    MBDiceBlockKill(GwSystem.current_player_index);
    MBItemSubFunctions[IFUNC_MUSHROOM]();
    GwPlayer[GwSystem.current_player_index].itemNo[mbItemSelNo] = ITEM_NONE;
    MBItemRemoveEmpty(GwSystem.current_player_index);
    MBDiceNumSet(GwSystem.current_player_index, 3);
    MBPlayerVibrate(-1, 3);
    MBDiceBlockCreate(GwSystem.current_player_index);
    HuPrcSleep(0xF);
    return 1;
}

s32 MBItemTereBellExec(void) {
    GW_PLAYER *player;

    player = MBPlayerGet(CUR_PLAYER);
    MBItemSubFunctions[IFUNC_7]();
    MBMasuCurSet(MBMasuLinkMasuIdGet(player->clink, player->cidx));
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
    MBItemSubFunctions[IFUNC_BOO]();
    GwPlayer[GwSystem.current_player_index].itemNo[mbItemSelNo] = ITEM_NONE;
    MBItemRemoveEmpty(GwSystem.current_player_index);
    MBStatusItemIconSprReinit(-1);
    return 1;
}

s32 MBItemTereYokeSprayExec(void) {
    MBItemSubFunctions[IFUNC_8]();
    GwPlayer[GwSystem.current_player_index].itemNo[mbItemSelNo] = ITEM_NONE;
    MBItemRemoveEmpty(GwSystem.current_player_index);
    MBDlgWinExec(-1, 0x3A1C);
    MBItemSubFunctions[IFUNC_KOOPA_KARD]();
    return 1;
}

s32 MBItemKSuitExec(void) {
    MBItemSubFunctions[IFUNC_MUSHROOM]();
    MBItemSubFunctions[IFUNC_BOWSER_SUIT_BEGIN]();
    GwPlayer[GwSystem.current_player_index].itemTurn = 1;
    GwPlayer[GwSystem.current_player_index].itemNo[mbItemSelNo] = ITEM_NONE;
    MBItemRemoveEmpty(GwSystem.current_player_index);
    return 1;
}

s32 MBItemMajinLampExec(void) {
    GW_PLAYER* player;
    GW_SYSTEM* system = &GwSystem;

    player = MBPlayerGet(CUR_PLAYER);
    GwPlayer[system->current_player_index].itemNo[mbItemSelNo] = ITEM_NONE;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusItemIconSprReinit(-1);
    if (MBDiceTypeGet(system->current_player_index) == 3) {
        if (player->rev & 0x80) {
            player->rev &= ~0x80;
            MBDlgWinExec(-1, 0x3A1B);
            MBItemSubFunctions[IFUNC_MAGIC_LAMP]();
            return 1;
        }
    }
    
    if (MBDiceTypeGet(system->current_player_index) == 3) {
        MBDlgWinExec(-1, 0x3A19);
    }
    if (player->rev & 0x80) {
        player->rev &= ~0x80;
        MBDlgWinExec(-1, 0x3A1A);
    }        
    
    MBItemSubFunctions[IFUNC_MAGIC_LAMP]();
    return 1;
}


s32 MBItemKoopaCardExec(void) {
    MBItemSubFunctions[IFUNC_8]();
    GwPlayer[GwSystem.current_player_index].itemNo[mbItemSelNo] = ITEM_NONE;
    MBItemRemoveEmpty(GwSystem.current_player_index);
    MBDlgWinExec(-1, 0x3A22);
    MBItemSubFunctions[IFUNC_KOOPA_KARD]();
    return 1;
}

s32 MBItemExchangeBoxExec(void) {
    MBItemSubFunctions[IFUNC_EXHANGE_BOX]();
    return 1;
}

s32 MBItemGambleCoinExec(void) {
    MBItemSubFunctions[IFUNC_20]();
    return 1;
}

s32 MBItemAfter5Exec(void) {
    MBItemSubFunctions[IFUNC_21]();
    return 1;
}

void MBItemKoopaNKinokoExec(void) {
    MBItemSubFunctions[IFUNC_12]();
}

void MBItemKoopaRKinokoExec(void) {
    MBItemSubFunctions[IFUNC_13]();
}

//file split starting here? functions kind of change the general idea of what they accomplish at this point
extern Unk3* D_801010D0_shared_board;
extern Unk3* D_801010D4_shared_board;
extern Unk3* D_801010D8_shared_board;
extern Unk3* D_801010DC_shared_board;
extern Unk3* D_801010E0_shared_board;
extern Unk3* D_801010E4_shared_board;

static void MBItemHelpCreate(void) {
    D_801010E4_shared_board = MBHelpWinCreate(0, 0x84, 0);
    D_801010D0_shared_board = MBHelpWinCreate(0xE, 0x92, 0);
    D_801010D4_shared_board = MBHelpWinCreate(4, 0xA0, 0);
    D_801010D8_shared_board = MBHelpWinCreate(3, 0xAE, 0);
    D_801010DC_shared_board = MBHelpWinCreate(0xB, 0xBC, 0);
    D_801010E0_shared_board = MBHelpWinCreate(0xF, 0xCA, 0);
}

static void sMBItemHelpKill(void) {
    if (D_801010D0_shared_board != NULL) {
        MBHelpWinKill(D_801010E4_shared_board);
        MBHelpWinKill(D_801010D0_shared_board);
        MBHelpWinKill(D_801010D4_shared_board);
        MBHelpWinKill(D_801010D8_shared_board);
        MBHelpWinKill(D_801010DC_shared_board);
        MBHelpWinKill(D_801010E0_shared_board);
        D_801010D0_shared_board = NULL;
    }
}

// Pulse the icon of the highlighted item.
static void MBItemScaleEff(void) {
    f32 scale;
    f32 angle;
    s32 *slotPtr;
    s32 prev;

    slotPtr = HuPrcCurrentGet()->user_data;
    angle = 0.0f;
    prev = *slotPtr;
    while (*slotPtr != -1) {
        if (*slotPtr != prev) {
            MBStatusItemScaleSet(GwSystem.current_player_index, prev, 1.0f, 1.0f);
            angle = 0.0f;
            prev = *slotPtr;
        }
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        scale = (sindf(angle) * 0.2f) + 1.0f;
        MBStatusItemScaleSet(GwSystem.current_player_index, *slotPtr, scale, scale);
        HuPrcVSleep();
        angle += 13.0f;
    }
    MBStatusItemScaleSet(GwSystem.current_player_index, prev, 1.0f, 1.0f);
    omDelPrcObj(0);
}

static void MBItemScaleEffCreate(void) {
    if (MBItemFindEmpty(-1) != 0) {
        HuSprAttrReset(mbItemCursorGrpId, 0, 0x8000);
        omAddPrcObj(MBItemScaleEff, 0x1005U, 0, 0)->user_data = &D_80102CB4_shared_board;
    }
}

// The item menu: move the cursor, A uses the item, B leaves, and C buttons open
// item descriptions or the map.
static void MBItemSel(void) {
    f32 pos[2];
    s32 cursorAnim;
    s32 prevSelectedItemSlot;
    s32 playerNo;
    s32 comTimer;
    s32 playerPadNo;
    void *data;

    playerNo = (s32)HuPrcCurrentGet()->user_data;
    playerPadNo = GwPlayer[playerNo].pad;

    MBStatusShrink(-1);
    MBStatusItemDispSetAll(1);
    MBStatusGrow(-1);

    mbItemCursorGrpId = HuSprGrpCreate(1, 5);
    data = DataRead(D_80101040_shared_board[GwPlayer[GwSystem.current_player_index].chr]);
    cursorAnim = HuSprResRead(data);
    DataClose(data);

    HuSprResSet(mbItemCursorGrpId, 0, cursorAnim, 0);
    HuSprPriSet(mbItemCursorGrpId, 0, 0xA);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);

    if (GwSystem.current_player_index & 1) {
        HuSprAttrSet(mbItemCursorGrpId, 0, 0x1001);
    } else {
        HuSprAttrSet(mbItemCursorGrpId, 0, 0x1000);
    }

    comTimer = 20;

    mbItemSelNo = 0;
    D_80102CB4_shared_board = 0;

    if (MBItemFindEmpty(-1) == 0) {
        HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
    } else {
        omAddPrcObj(MBItemScaleEff, 0x1005, 0, 0)->user_data = &D_80102CB4_shared_board;
    }

    MBStatusItemSprPosGet(GwSystem.current_player_index, D_80102CB4_shared_board, &pos[0], &pos[1]);
    MBStatusItemPriSet(GwSystem.current_player_index, D_80102CB4_shared_board, ((GwSystem.current_player_index * 5) + 0x478F));
    HuSprPosSet(mbItemCursorGrpId, 0,
                        D_801010E8_shared_board[GwSystem.current_player_index][0] + pos[0],
                        D_801010E8_shared_board[GwSystem.current_player_index][1] + pos[1]);

    MBItemHelpCreate();

    while (1) {
        prevSelectedItemSlot = mbItemSelNo;

        if (GwPlayer[GwSystem.current_player_index].itemNo[0] != -1) {
            if (D_800C9520_main[playerPadNo] & 0x200) {
                do {
                    if (--mbItemSelNo < 0)
                        mbItemSelNo = ARRAY_COUNT(GwPlayer->itemNo) - 1;
                } while (GwPlayer[GwSystem.current_player_index].itemNo[mbItemSelNo] == -1);
            }

            if ((D_800C9520_main[playerPadNo] & 0x100) || ((mbItemSelNo != D_80102CB0_shared_board) && (comTimer-- == 0) && (MBPlayerComCheck(playerNo) != 0))) {
                comTimer = 20;
                do {
                    if (++mbItemSelNo >= ARRAY_COUNT(GwPlayer->itemNo))
                        mbItemSelNo = 0;
                } while (GwPlayer[GwSystem.current_player_index].itemNo[mbItemSelNo] == -1);
            }

            if (prevSelectedItemSlot != mbItemSelNo) {
                HuAudFXPlay(1);
                D_80102CB4_shared_board = mbItemSelNo;
                MBStatusItemSprPosGet(GwSystem.current_player_index, mbItemSelNo, &pos[0], &pos[1]);
                HuSprPosSet(mbItemCursorGrpId, 0,
                                    D_801010E8_shared_board[GwSystem.current_player_index][0] + pos[0],
                                    D_801010E8_shared_board[GwSystem.current_player_index][1] + pos[1]);
                MBStatusItemPriSet(GwSystem.current_player_index, prevSelectedItemSlot, ((GwSystem.current_player_index * 5) + 0x4790));
                MBStatusItemPriSet(GwSystem.current_player_index, mbItemSelNo, ((GwSystem.current_player_index * 5) + 0x478F));
            }
        }

        if ((D_800C9520_main[playerPadNo] & 0x8000) || ((MBPlayerComCheck(playerNo) != 0) && (D_80102CB0_shared_board == mbItemSelNo))) {
            D_80102CB4_shared_board = -1;
            sMBItemHelpKill();
            GwSystem.cur_player_used_item |= 1;

            if (MBItemFunctions[GwPlayer[playerNo].itemNo[mbItemSelNo] + 1]() == 0) {
                MBItemHelpCreate();
                GwSystem.cur_player_used_item &= ~1;
                MBStatusItemPriSet(GwSystem.current_player_index, D_80102CB4_shared_board, ((GwSystem.current_player_index * 5) + 0x478F));
                HuSprPosSet(mbItemCursorGrpId, 0,
                                    D_801010E8_shared_board[GwSystem.current_player_index][0] + pos[0],
                                    D_801010E8_shared_board[GwSystem.current_player_index][1] + pos[1]);
            } else {
                break;
            }
        }

        if (!(D_800C9520_main[playerPadNo] & 0x4000)) {
            if (D_800C9520_main[playerPadNo] & 8) {
                D_80102CB4_shared_board = -1;
                HuPrcVSleep();
                HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
                sMBItemHelpKill();
                MBItemDescExec(playerNo);
                MBItemHelpCreate();
                D_80102CB4_shared_board = mbItemSelNo;
                MBItemScaleEffCreate();
            }

            if (D_800C9520_main[playerPadNo] & 0x10) {
                D_80102CB4_shared_board = -1;
                HuPrcVSleep();
                HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
                sMBItemHelpKill();
                MBMapScrollExec(playerPadNo);
                MBItemHelpCreate();
                D_800CB99C_main = 1;
                omAllPause();
                D_80102CB4_shared_board = mbItemSelNo;
                MBItemScaleEffCreate();
            }

            if (D_800C9520_main[playerPadNo] & 0x2000) {
                D_80102CB4_shared_board = -1;
                HuPrcVSleep();
                HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
                sMBItemHelpKill();
                MBMapFullExec(playerPadNo);
                MBItemHelpCreate();
                D_800CB99C_main = 1;
                omAllPause();
                D_80102CB4_shared_board = mbItemSelNo;
                MBItemScaleEffCreate();
            }

            HuPrcVSleep();
            continue;
        }
        break;
    }

    sMBItemHelpKill();
    D_80102CB4_shared_board = -1;
    HuSprGrpKill(mbItemCursorGrpId);
    HuSprKill(cursorAnim);

    if (MBStatusItemDispGet(0) != 0) {
        MBStatusShrink(-1);
        MBStatusItemDispSetAll(0);
        MBStatusGrow(-1);
    }

    omDelPrcObj(NULL);
}

// Open the item menu for a player and wait. comSlot is the slot a computer picks.
void MBItemSelExec(s32 playerNo, s32 comSlot) {
    Process* parent;
    Process* proc;

    MBDiceBlockHide(playerNo);
    
    D_800CB99C_main = 1;
    omAllPause();
    D_80102CB0_shared_board = comSlot;
    parent = HuPrcCurrentGet();
    proc = omAddPrcObj(MBItemSel, 0x1005, 0x1000, 0);
    proc->user_data = (void*)playerNo;
    omPrcSetStatBit(proc, 0x80);
    HuPrcChildLink(parent, proc);
    HuPrcChildWait();
    omAllResume();
    D_800CB99C_main = 0;
    MBDiceBlockShow(playerNo);
    MBHelpBoardCreate();
}

static void MBItemView(void) {
    s32 playerIdx;
    s32 padNo;

    playerIdx = (s32)(HuPrcCurrentGet()->user_data);
    padNo = GwPlayer[playerIdx].pad;
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(1);
    MBStatusGrow(-1);
    mbItemSelNo = 0;
    D_801010D4_shared_board = MBHelpWinCreate(4, 0xA0, 0);
    D_801010E0_shared_board = MBHelpWinCreate(0xF, 0xAE, 0);
    while (1) {
        if ((D_800C9520_main[padNo] & B_BUTTON)) {
            break;
        }
        if (D_800C9520_main[padNo] & U_CBUTTONS) {
            MBHelpWinKill(D_801010D4_shared_board);
            MBHelpWinKill(D_801010E0_shared_board);
            MBItemDescExec(playerIdx);
            D_801010D4_shared_board = MBHelpWinCreate(4, 0xA0, 0);
            D_801010E0_shared_board = MBHelpWinCreate(0xF, 0xAE, 0);
        }
        HuPrcVSleep();      
    }

    MBHelpWinKill(D_801010D4_shared_board);
    MBHelpWinKill(D_801010E0_shared_board);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
    omDelPrcObj(NULL);
}

// Show a player their items, without using any.
void MBItemViewExec(s32 playerNo) {
    Process* parent;
    Process* proc;

    D_800CB99C_main = 1;
    omAllPause();
    parent = HuPrcCurrentGet();
    proc = omAddPrcObj(MBItemView, 0x1005, 0, 0);
    proc->user_data = (void*)playerNo;
    omPrcSetStatBit(proc, 0x80);
    HuPrcChildLink(parent, proc);
    HuPrcChildWait();
    omAllResume();
    D_800CB99C_main = 0;
}

// Item description window; C left and right page through all items.
static void MBItemDesc(void) {
    s16 size[2];
    s16 winId;
    s32 playerNo;
    s8 itemID;
    s32 savedItemID;
    s32 padNo;

    playerNo = (s32)(HuPrcCurrentGet()->user_data);
    padNo = GwPlayer[playerNo].pad;
    savedItemID = 0;
    
    if (mbItemSelNo != -1) {
        itemID = GwPlayer[playerNo].itemNo[mbItemSelNo];
        if (itemID != -1) {
            savedItemID = itemID;
        }
    }
    
    HuWinMesRangeSizeGet(size, 0x3E00, 0x3E0A);
    winId = HuWinPortraitCreate(D_80101148_shared_board[savedItemID], 0xA0 - (size[0] / 2), 0x3C, size[0], size[1], 0);
    HuWinBGColSet(winId, 1, 0xBC, 0xE7);
    HuWinMesSet(winId, D_801010F8_shared_board[savedItemID], -1, -1);
    HuWinPortraitOpen(winId);
    D_801010D4_shared_board = MBHelpWinCreate(0x10, 0xA0, 0);
    D_801010D8_shared_board = MBHelpWinCreate(0x11, 0xAE, 0);
    D_801010DC_shared_board = MBHelpWinCreate(4, 0xBC, 0);
    
    while (1) {
        if ((D_800C9520_main[padNo] & B_BUTTON)) {
            break;
        }
        if (D_800D0590_main[padNo] & R_CBUTTONS) {
            savedItemID++;
            savedItemID %= 20;
            HuWinMesClear(winId);
            HuWinMesSet(winId, D_801010F8_shared_board[savedItemID], -1, -1);
            HuWinPortraitChange(winId, D_80101148_shared_board[savedItemID]);
        }
        if (D_800D0590_main[padNo] & L_CBUTTONS) {
            savedItemID -= 1;
            if (savedItemID < 0) {
                savedItemID = 19;
            }
            HuWinMesClear(winId);
            HuWinMesSet(winId, D_801010F8_shared_board[savedItemID], -1, -1);
            HuWinPortraitChange(winId, D_80101148_shared_board[savedItemID]);
        }
        HuPrcVSleep();
             
    }

    MBHelpWinKill(D_801010D4_shared_board);
    MBHelpWinKill(D_801010D8_shared_board);
    MBHelpWinKill(D_801010DC_shared_board);
    HuWinPortraitClose(winId, 0);
    HuWinKill(winId);
    omDelPrcObj(NULL);
}


void MBItemDescExec(s32 playerNo) {
    Process* parent;
    Process* proc;

    parent = HuPrcCurrentGet();
    proc = omAddPrcObj(MBItemDesc, 0x1005, 0, 0);
    proc->user_data = (void*)playerNo;
    omPrcSetStatBit(proc, 0x80);
    HuPrcChildLink(parent, proc);
    HuPrcChildWait();
}

const u32 D_80102188_shared_board[] = { 0x82638260, 0x82688272, 0x82780000 };

const u32 D_80102194_shared_board[] = { 0x82768260, 0x826B8274, 0x82688266, 0x82680000 };

const u32 D_801021A4_shared_board[] = { 0x8263826A, 0 };

const u32 D_801021AC_shared_board[] = { 0x82768260, 0x82718268, 0x826E0000 };

const u32 D_801021B8_shared_board[] = { 0x8278826E, 0x82728267, 0x82680000 };

const u32 D_801021C4_shared_board[] = { 0x826F8264, 0x82608262, 0x82670000 };

const u32 D_801021D0_shared_board[] = { 0x826B8274, 0x82688266, 0x82680000 };

const u32 D_801021DC_shared_board[] = { 0x826C8260, 0x82718268, 0x826E0000 };

// With the Koopa suit on, take up to 20 coins from each player on the same space.
void MBItemKSuitWalkExec(void) {
    s8 passed[4];
    Vec dir;
    char coinText[16];
    s32 restoreF;
    GW_PLAYER *curPlayer;
    s16 absSpace;
    s32 change;
    s32 coinsToLose;
    s32 totalCoinsToLose;
    s32 playersPassed;
    s32 curPlayerIndex;
    s32 i;

    curPlayerIndex = GwSystem.current_player_index;
    curPlayer = MBPlayerGet(CUR_PLAYER);
    if (GwPlayer[curPlayerIndex].itemTurn != 0) {
        for (playersPassed = 0, i = 0; i < MB_MAX_PLAYERS; i++) {
            if (i == curPlayerIndex) {
                continue;
            }
            absSpace = MBMasuLinkMasuIdGet(GwPlayer[curPlayerIndex].clink, GwPlayer[curPlayerIndex].cidx);
            if (absSpace == MBMasuLinkMasuIdGet(GwPlayer[i].clink, GwPlayer[i].cidx)) {
                passed[playersPassed++] = i;
            }
        }
        if (playersPassed != 0) {
            restoreF = MBDiceNumberKill(curPlayerIndex);
            MBKSuitMotionSet(-1, 2);
            MBVecForwardSet(&dir);
            MBVecTurnCreate(&curPlayer->player_obj->rot, &dir, &curPlayer->player_obj->rot, 8);
            HuPrcSleep(8);
            totalCoinsToLose = 0;

            for (i = 0; i < playersPassed; i++) {
                if (GwPlayer[passed[i]].coin != 0) {
                    if (GwPlayer[passed[i]].coin < 20) {
                        coinsToLose = GwPlayer[passed[i]].coin;
                    } else {
                        coinsToLose = 20;
                    }
                    sprintf(coinText, "%2d", coinsToLose);
                    MBDlgWinInsertCreate(-1, 0x3A15, mbCharNameMesTbl[GwPlayer[passed[i]].chr], (s32)coinText, mbCharNameMesTbl[GwPlayer[curPlayerIndex].chr], 0, 0);
                    change = -coinsToLose;
                    MBDlgWinClose();
                    totalCoinsToLose += coinsToLose;
                    MBDlgWinKill();
                    CharFXPlayPlayer(0, passed[i]);
                    MBCoinChangeStatusCreate(passed[i], change);
                    MBCoinTakeCreate(passed[i], change);
                    HuPrcSleep(30);
                } else {
                    MBDlgWinInsertCreate(-1, 0x3A16, mbCharNameMesTbl[GwPlayer[passed[i]].chr], NULL, 0, 0, 0);
                    MBDlgWinClose();
                    MBDlgWinKill();
                    do {
                    } while (0); // TODO: required to match
                }
            }

            if (totalCoinsToLose != 0) {
                MBCoinChangeCreate(curPlayerIndex, totalCoinsToLose);
                MBCoinTakeCreate(curPlayerIndex, totalCoinsToLose);
                HuPrcSleep(30);
            }
            if (restoreF != 0) {
                MBDiceNumberDisp(GwSystem.current_player_index);
            }
            MBKSuitMotionSet(0, 2);
        }
    }

    if (D_800D41B0_main[4] == 0) {
        MBItemKSuitEnd();
    }
}

void MBItemKSuitEnd(void) {
    s32 curPlayerIndex = GwSystem.current_player_index;
    if (GwPlayer[curPlayerIndex].itemTurn) {
        MBItemSubFunctions[IFUNC_BOWSER_SUIT_END]();
        GwPlayer[curPlayerIndex].itemTurn = 0;
    }
}

void MBItemMajinLampStarExec(void) {
    MBItemSubFunctions[IFUNC_9]();
}

// Slot holding the item, or -1.
s32 MBItemFind(s32 playerNo, s32 itemID) {
    s32 i;

    if (playerNo == CUR_PLAYER) {
        playerNo = GwSystem.current_player_index;
    }

    for (i = 0; i < ARRAY_COUNT(GwPlayer->itemNo); i++) {
        if (GwPlayer[playerNo].itemNo[i] == itemID) {
            break;
        }
    }

    if (i == ARRAY_COUNT(GwPlayer->itemNo)) {
        return ITEM_NONE;
    } else {
        return i;
    }
}

s32 MBItemFindEmpty(s32 playerNo) {
    if (playerNo == CUR_PLAYER) {
        playerNo = GwSystem.current_player_index;
    }

    return MBItemFind(playerNo, -1);
}

// Move items down so empty slots are at the end.
void MBItemRemoveEmpty(s32 playerNo) {
    s8 *playerItems;
    s32 i;

    if (playerNo == CUR_PLAYER) {
        playerNo = GwSystem.current_player_index;
    }

    playerItems = GwPlayer[playerNo].itemNo;

    for (i = 0; i < ARRAY_COUNT(GwPlayer->itemNo) - 1; i++) {
        if (playerItems[i] == ITEM_NONE) {
            playerItems[i] = playerItems[i + 1];
            playerItems[i + 1] = ITEM_NONE;
        }
    }
}

void MBItemSelNoClear(void) {
    mbItemSelNo = -1;
}

s32 MBItemSelNoGet(void) {
    return mbItemSelNo;
}

void MBItemSelNoSet(s32 slotNo) {
    mbItemSelNo = slotNo;
}

// For every player, clear rev flags 0x46 and set 0x28, and set the slow dice bit.
void func_800E4A94_shared_board(void) {
    GW_PLAYER* player;
    GW_PLAYER* player2;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        player = MBPlayerGet(i);
        player->rev &= ~(0x40 | 0x04 | 0x02);
        player2 = MBPlayerGet(i);
        player2->rev |= (0x20 | 0x08);
        GwSystem.slow_dice_flags |= (1 << i);
    }
}

// For every player, clear rev flags 0x26 and set 0xD0.
void func_800E4B18_shared_board(void) {
    GW_PLAYER* player;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        player = MBPlayerGet(i);
        player->rev &= ~(0x20 | 0x04 | 0x02);
        player->rev |= (0x80 | 0x40 | 0x10);
    }
}

void MBTelopInit(void) {
    D_80102D34_shared_board = -1;
    D_80102D36_shared_board = 0;
    D_80102D38_shared_board = -1;
    D_80102D3A_shared_board[0] = D_80102D3A_shared_board[1] = -1;
    D_80102D40_shared_board = NULL;
    D_80102D44_shared_board = NULL;
}

void MBTelopClose(void) {
    if (D_80102D36_shared_board & 0x20) {
        GMesKillAllSpr(D_80102CC0_shared_board);
    }
    if (D_80102D36_shared_board & 0x10) {
        HuSprGrpKill(D_80102D38_shared_board);
        HuSprKill(D_80102D3A_shared_board[0]);
        HuSprKill(D_80102D3A_shared_board[1]);
    }
    if (D_80102D40_shared_board != NULL) {
        omDelObj(D_80102D40_shared_board);
        D_80102D40_shared_board = NULL;
    }
    if (D_80102D44_shared_board != NULL) {
        omDelObj(D_80102D44_shared_board);
        D_80102D44_shared_board = NULL;
    }
    D_80102D36_shared_board &= ~(0x20 | 0x10);
}


static void MBTelopLast5Main(omObjData *obj) {
    s32 i;
    f32 scale;

    switch (obj->work[0]) {
    case 0:
        obj->rot.x += 30.0f;
        scale = sindf(obj->rot.x) * 0.5f + 1.0f;
        obj->scale.x = scale;
        HuSprScaleSet(D_80102D48_shared_board[0], 0, scale, scale);
        if (obj->rot.x >= 360.0f) {
            obj->rot.x -= 360.0f;
        }
        break;
    case 1:
        break;

    case 2:
        for (i = 0; i < 2; i++) {
            if (D_80102D4C_shared_board[i] != -1) {
                HuSprKill(D_80102D4C_shared_board[i]);
            }
            if (D_80102D48_shared_board[i] != -1) {
                HuSprGrpKill(D_80102D48_shared_board[i]);
            }
        }
        D_80102D44_shared_board = 0;
        omDelObj(obj);
        break;
    }
}

// Grow the "player's turn" banner, hold it until a button (or a time limit), then fade it.
static void MBTelopPlayerMain(omObjData* obj) {
    GW_PLAYER* player;
    s32 i;

    if (obj->rot.y > 0.0f) {
        obj->rot.y = obj->rot.y - 1.0f;
    }
    
    switch (obj->work[0]) {
    case 0:
        obj->scale.x += 0.2f;
        HuSprScaleSet(D_80102D38_shared_board, 0, obj->scale.x, obj->scale.x);
        if (obj->scale.x >= 1.0f) {
            obj->work[0] = 1;
            obj->work[1] = 0xC;
            return;
        }
        break;
        
    case 1:
        if (obj->work[3] == 6) {
            return;
        }
        
        if (obj->work[1] != 0) {
            obj->work[1]--;
            return;
        }
        
        if (!(GwPlayer[obj->work[3]].stat & 1)) {
            if (!(obj->rot.y <= 0.0f)) {
                if (!(D_800D5558_main[GwPlayer[obj->work[3]].pad] & (A_BUTTON | B_BUTTON))) {
                    return;
                }
            }
        }
        obj->work[0] = 2;
        return;

    case 2:
        obj->scale.x += 0.2f;
        HuSprScaleSet(D_80102D38_shared_board, 0, obj->scale.x, obj->scale.x);
        HuSprAlphaSet(D_80102D38_shared_board, 0, (2.0f - obj->scale.x) * 256.0f);
        if (obj->scale.x >= 2.0f) {
            obj->work[0] = 3;
            return;
        }
        break;
    case 3:
        HuSprGrpKill(D_80102D38_shared_board);
        HuSprKill(D_80102D3A_shared_board[0]);
        D_80102D38_shared_board = -1;
        D_80102D3A_shared_board[0] = -1;
        if (D_80102D44_shared_board != NULL) {
            for (i = 0; i < 2; i++) {
                if (D_80102D4C_shared_board[i] != -1) {
                    HuSprKill(D_80102D4C_shared_board[i]);
                }
                if (D_80102D48_shared_board[i] != -1) {
                    HuSprGrpKill(D_80102D48_shared_board[i]);
                }
            }
            omDelObj(D_80102D44_shared_board);
            D_80102D44_shared_board = NULL;
        }
        D_80102D40_shared_board = 0;
        omDelObj(obj);
        break;
    }
}

static void MBTelopMgTypeMain(omObjData *obj) {
    s32 i;

    if (obj->work[3] != 0) {
        obj->work[3]--;
        if (obj->work[3] < 2 && (obj->work[0] - 4) < 2) {
            HuAudFXPlay(0x206);
        }
    } else {
        HuVecCopyXYZ(&D_80102D54_shared_board->scale,
                     obj->trans.z, 1.0f, 1.0f);
        obj->trans.z += 0.12f;
        if (obj->trans.z > 1.0f) {
            obj->trans.z = 1.0f;
        }
    }

    if (obj->work[2] != 0) {
        obj->work[2]--;
        return;
    }

    obj->scale.x += 0.05f;
    if (obj->scale.x >= 1.0f) {
        obj->scale.x = 1.0f;
        obj->rot.z += 20.0f;
        if (obj->rot.z >= 360.0f) {
            obj->rot.z -= 360.0f;
        }
    }

    HuSprPosSet(D_80102CE0_shared_board[D_80102D34_shared_board],
        0,
        (obj->rot.x + 80.0f),
        (D_80102D58_shared_board + 2.0f * sindf(obj->rot.z)));

    for (i = 1; D_8010118C_shared_board[obj->work[0]] >= i; i++) {
        HuSprAlphaSet(D_80102CE0_shared_board[D_80102D34_shared_board], i, (obj->scale.x * 256.0f));
    }
}

// Extra banner for the last turns.
static void MBTelopLast5Create(void) {
    omObjData *obj;
    void *data;
    TelopLast5Frames frames = D_80102250_shared_board;

    obj = omAddObj(-0x8000, 0, 0, -1, MBTelopLast5Main);
    D_80102D44_shared_board = obj;
    obj->rot.x = 0.0f;

    if (D_80102D50_shared_board == 0) {
        D_80102D48_shared_board[0] = HuSprGrpCreate(1, 0);
        data = DataRead(0x1301E0);
        D_80102D4C_shared_board[0] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(D_80102D48_shared_board[0], 0,
                            D_80102D4C_shared_board[0], 0);
        HuSprPriSet(D_80102D48_shared_board[0], 0, 0x10);
        HuSprAttrSet(D_80102D48_shared_board[0], 0, 0x1000);
        HuSprPosSet(D_80102D48_shared_board[0], 0, 0xA0, 0x32);
        D_80102D4C_shared_board[1] = -1;
        D_80102D48_shared_board[1] = -1;
        obj->work[0] = 1;
        return;
    }

    D_80102D48_shared_board[0] = HuSprGrpCreate(1, 0);
    data = DataRead(0x1301DF);
    D_80102D4C_shared_board[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(D_80102D48_shared_board[0], 0,
                        D_80102D4C_shared_board[0],
                        frames.frame[D_80102D50_shared_board]);
    HuSprPriSet(D_80102D48_shared_board[0], 0, 0x10);
    HuSprAttrSet(D_80102D48_shared_board[0], 0, 0x1000);
    HuSprPosSet(D_80102D48_shared_board[0], 0, 0xA0, 0x32);

    D_80102D48_shared_board[1] = HuSprGrpCreate(1, 0);
    data = DataRead(0x1301DE);
    D_80102D4C_shared_board[1] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(D_80102D48_shared_board[1], 0,
                        D_80102D4C_shared_board[1], 0);
    HuSprPriSet(D_80102D48_shared_board[1], 0, 0x11);
    HuSprAttrSet(D_80102D48_shared_board[1], 0, 0x1000);
    HuSprPosSet(D_80102D48_shared_board[1], 0, 0xA0, 0x32);
    obj->work[0] = 0;
}

static void MBTelopPlayerCreate(s32 playerNo) {
    omObjData* obj;
    void* data;
    TelopPlayerFiles files = D_8010225C_shared_board;

    D_80102D38_shared_board = HuSprGrpCreate(1U, 0);
    data = DataRead(files.fileNum[GwPlayer[playerNo].chr] | 0x130000);
    D_80102D3A_shared_board[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(D_80102D38_shared_board, 0, D_80102D3A_shared_board[0], 0);
    HuSprPriSet(D_80102D38_shared_board, 0, 0x10);
    HuSprAttrSet(D_80102D38_shared_board, 0, 0x1000);
    HuSprPosSet(D_80102D38_shared_board, 0, 0xA0, 0x78);
    obj = omAddObj(-0x8000, 0U, 0U, -1, MBTelopPlayerMain);
    D_80102D40_shared_board = obj;
    
    obj->scale.x = 0;
    obj->rot.x = 180.0f;
    obj->rot.y = 150.0f;
    obj->work[2] = 30;
    obj->work[0] = 0;
    obj->work[1] = 12;
    
    if (D_80102D44_shared_board != 0) {
        obj->work[1] = 24;
    }
    obj->work[3] = playerNo;
    if (playerNo >= 4) {
        obj->work[3] = 4;
    }
}

s32 MBTelopPlayerCheck(void) {
    return D_80102D36_shared_board & 4;
}

void MBTelopPlayerKill(void) {
    HuSprGrpKill(D_80102D38_shared_board);
    HuSprKill(D_80102D3A_shared_board[0]);
    HuSprKill(D_80102D3A_shared_board[1]);
    omDelObj(D_80102D40_shared_board);
    D_80102D40_shared_board = 0;
    D_80102D36_shared_board &= ~(0x20 | 0x10 | 0x08 | 0x04);
}

// Show the minigame type banner and build the matching roulette list.
void MBTelopMgTypeCreate(s32 typeNo, u32 delay) {
    f32 screenPos[2];
    Object* modelObj;
    omObjData* obj;
    s32 i;
    s32 type;

    if (!(D_80102D36_shared_board & 4) && ((type = MBStatusMgTypeGet(), (((~type == 0) | (typeNo != 0)) == 0)) || (type = typeNo + 2, (typeNo != 0)))) {
        modelObj = MBModelFileCreate(0x130204, -1, 1.8f, 0, 0);
        D_80102D54_shared_board = modelObj;
        Hu3DModelAttrChange(modelObj->omObj1->model[0], 0x180, 0);
        Hu3DModelTaskModeSet(D_80102D54_shared_board->omObj1->model[0], 0x1800U);
        Hu3DModelRemakeStatic(D_80102D54_shared_board->omObj1->model[0]);
        MBModelTempAllocFree(D_80102D54_shared_board);
        HuVecCopy3F(&D_80102D54_shared_board->coords, &D_8010125C_shared_board);
        HuVecCopyXYZ(&D_80102D54_shared_board->scale, 0.0f, 1.0f, 1.0f);
        D_80102D54_shared_board->coords.y += 56.0f;
        D_80102D34_shared_board = GMesStrCreateFirst(D_80102CC0_shared_board, D_80101170_shared_board[type], 0, 0, 0U);
        MBCamera3Dto2D(&D_80102D54_shared_board->coords, screenPos);
        D_80102D58_shared_board = (screenPos[1] - 14.0f);
        D_80102D58_shared_board = D_80102D58_shared_board + ((1.3f - MBCameraZoomGet()) * 50.0f);
        HuSprPosSet(D_80102CE0_shared_board[D_80102D34_shared_board], 0, (D_80101194_shared_board[type] + 0x50), D_80102D58_shared_board);
        
        for (i = 1; D_8010118C_shared_board[type] >= i; i++) {
            HuSprAlphaSet(D_80102CE0_shared_board[D_80102D34_shared_board], i, 0);
        }
        
        obj = omAddObj(-0x8000, 0, 0, -1, MBTelopMgTypeMain);
        D_80102D40_shared_board = obj;
        obj->scale.x = 0.0f;
        obj->trans.x = 400.0f;
        obj->trans.z = 0.0f;
        obj->rot.x = D_80101194_shared_board[type];
        obj->rot.y = 0.0f;
        obj->rot.z = 0.0f;
        obj->work[0] = type;
        obj->work[1] = D_80102D34_shared_board;
        obj->work[2] = delay + 8;
        obj->work[3] = delay;
        D_80102D36_shared_board = 38;
        if (type >= 3) {
            MBMgCallListCreate(type - 3);
        } else {
            MBMgCallListCreate(-1);
        }
    }
}

s32 MBTelopMgTypeStatGet(void) {
    return D_80102D36_shared_board & (8 | 4);
}

void MBTelopMgTypeKill(void) {
    MBModelKill(D_80102D54_shared_board);
    omDelObj(D_80102D40_shared_board);
    D_80102D40_shared_board = NULL;
    GMesKillAllSpr(D_80102CC0_shared_board);
    D_80102D36_shared_board &= ~(0x20 | 0x10 | 0x08 | 0x04);
}

static void MBTelopMain(void) {
    s32 state;
    TelopData* data;

    data = HuPrcCurrentGet()->user_data;
    while (1) {
        state = data->state;
        switch (state) {
        case 0:
            HuAudFXPlay(0x10C);
            if (data->playerNo == 0) {
                s32 turnsRemaining = GwSystem.total_turns - GwSystem.current_turn;
                D_80102D50_shared_board = turnsRemaining;
                if (turnsRemaining >= 0) {
                    if (turnsRemaining < 5) {
                        MBTelopLast5Create();
                    } else if (turnsRemaining == 9) {
                        MBTelopLast5Create();
                    }
                }
            }
            MBTelopPlayerCreate(data->playerNo);
            data->state++;
            break;
        case 1:
            if (D_80102D38_shared_board == -1) {
                omDelPrcObj(NULL);
            }
            break;
        }
        HuPrcVSleep();
    }
}

// Show the banner for a player's turn (with the last turns banner when due).
Process* MBTelopCreate(s32 playerNo) {
    Process* proc;
    TelopData* telopData;

    proc = omAddPrcObj(MBTelopMain, 0, 0, 0x40);
    telopData = HuMemMemoryAlloc(proc->heap, sizeof(TelopData));
    proc->user_data = telopData;
    telopData->state = 0;
    telopData->playerNo = playerNo;
    return proc;
}

static void MBGuideCameraCreate(void) {
    Hu3DCamSetPerspective(1, 40.0f, 80.0f, 8000.0f);
    Hu3DCamSetPositionOrientation(1, &D_80102D60_shared_board, &D_80102D6C_shared_board, &D_80102D78_shared_board);
    Hu3DCamUpdateMtx(1);
    CameraViewportSet(1, &D_80102D84_shared_board, &D_80102D90_shared_board);
}

static void MBGuideMain(void) {
    while (1) {
        MBGuideCameraCreate();
        HuPrcVSleep();       
    }
}

// Make the guide model on its own camera, with a message window beside it.
UnkMBGuideData* MBGuideCreate(u32* motionList, s32 ofsY) {
    s32 winY;
    f32 zero;
    f32 one;
    HmfModel* model;
    HmfModel* model2;
    Object* object;
    Process* proc;
    UnkMBGuideData* guide;

    guide = HuMemMemoryAllocTemp(sizeof(UnkMBGuideData));
    if (guide != NULL) {
        object = MBModelCreate(0x3B, motionList);
        guide->obj = object;
        object->flags |= 1;

        Hu3DModelCameraSet(guide->obj->omObj1->model[0], 2);

        model = &HmfModelData[guide->obj->omObj1->model[0]];
        sincosdf(15.0f, &model->mtx[6], &model->mtx[5]);

        HmfModelData[guide->obj->omObj1->model[0]].mtx[9] = -HmfModelData[guide->obj->omObj1->model[0]].mtx[6];

        model2 = &HmfModelData[guide->obj->omObj1->model[0]];
        model2->mtx[10] = model2->mtx[5];

        model2 = &HmfModelData[guide->obj->omObj1->model[0]];
        zero = 0.0f;
        model2->mtx[14] = zero;
        model2->mtx[13] = zero;
        model2->mtx[12] = zero;
        model2->mtx[11] = zero;
        model2->mtx[8] = zero;
        model2->mtx[7] = zero;
        model2->mtx[4] = zero;
        model2->mtx[3] = zero;
        model2->mtx[2] = zero;
        model2->mtx[1] = zero;

        model2 = &HmfModelData[guide->obj->omObj1->model[0]];
        one = 1.0f;
        model2->mtx[15] = one;
        model2->mtx[0] = one;

        proc = omAddPrcObj(MBGuideMain, 0x4000U, 0, 0);
        guide->unk_04 = proc;
        proc->user_data = guide;

        guide->spriteGroup = 0x69;

        D_80102D60_shared_board.x = zero;
        D_80102D60_shared_board.y = zero;
        D_80102D60_shared_board.z = 120.0f;

        D_80102D6C_shared_board.x = zero;
        D_80102D6C_shared_board.y = zero;
        D_80102D6C_shared_board.z = zero;

        D_80102D78_shared_board.x = zero;
        D_80102D78_shared_board.y = one;
        D_80102D78_shared_board.z = zero;

        D_80102D84_shared_board.x = 1280.0f;
        D_80102D84_shared_board.y = 960.0f;
        D_80102D84_shared_board.z = 511.0f;

        D_80102D90_shared_board.x = 240.0f;
        D_80102D90_shared_board.y =
            (f32)guide->spriteGroup * 4.0f + 480.0f;
        D_80102D90_shared_board.z = 511.5f;

        MBGuideCameraCreate();

        if (ofsY != 0) {
            winY = guide->spriteGroup;
            winY = winY + 0x5a + ofsY;        
            guide->amount = HuWinStyledCreate(0x5b, winY, 0x11);
            MBGuidePosSet(guide, 0x69, ofsY);
        } else {
            winY = guide->spriteGroup;
            winY = winY + 0x5a + ofsY;  
            guide->amount = HuWinStyledCreate(0x4b, winY, 0x10);
            MBGuidePosSet(guide, 0x69, ofsY);
        }
    }
    return guide;
}

void MBGuideKill(UnkMBGuideData* guide) {
    if (guide != NULL) {
        MBModelKill(guide->obj);
        omDelPrcObj(guide->unk_04);
        HuWinStyledKill(guide->amount);
        HuMemMemoryFreeTemp(guide);
    }
}

void MBGuidePosSet(UnkMBGuideData* guide, s16 x, s16 ofsY) {
    s16 winX;
    s16 winBaseY;

    guide->spriteGroup = x;
    D_80102D94_shared_board = (x * 4.0f) + 480.0f;
    if ((ofsY) != 0) {
        winX = 0x5B;
        winBaseY = 0x50;
        HuWinPosSet(guide->amount, winX, guide->spriteGroup + (ofsY + winBaseY));
    } else {
        winX = 0x4B;
        winBaseY = 0x5A;
        HuWinPosSet(guide->amount, winX, guide->spriteGroup + (ofsY + winBaseY));
    }
}

//this should not be alone; probably belongs with strings like D_801021F0_shared_board " 1 VS 1 GAME";
const char D_801021EC_shared_board[] = "";
