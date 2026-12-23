// Using items on the board, the turn and minigame banners ("telop"), and the guide
// character shown in the corner during messages.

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

typedef struct TelopData {
    s32 state;
    s32 playerNo;
    char unk_08[8];
} TelopData;

extern char* D_80101170_shared_board[];
extern Vec mbCameraPos3D;
extern s8 mbTelopMgTypeOfsTbl[];
extern f32 D_80102D94_shared_board;
extern u8 mbTelopStat;
extern s16 mbWarpSwapPlayer1;
extern s16 mbWarpSwapPlayer2;
extern f32 mbBackScroll[2];
extern s32 D_80101060_shared_board[];
extern s32 mbItemDescMesTbl[];
extern s16 mbItemNameMesTbl[];
extern s16 mbTelopStrNo;
extern s16 mbTelopPlayerSprGrp;
extern s16 mbTelopPlayerSprRes[];
extern omObjData* mbTelopPlayerObj;
extern omObjData* mbTelopLast5Obj;
extern char mbTelopMgTypeStr[0x20];
extern s16 mbTelopLast5SprGrp[];
extern s16 mbTelopSprRes[];
extern s16 mbMasuBlockExcludeExtTbl[];
extern s16 mbMasuBlockTblExtNum;
extern s16 mbMasuBlockExcludeTbl[];
extern s16 mbMasuBlockTblNum;
extern Vec mbGuideCameraPos;
extern Vec mbGuideCameraAt;
extern Vec mbGuideCameraUp;
extern Vec mbGuideViewportScale;
extern Vec mbGuideViewportTrans;
extern Object* mbTelopMgTypeModel;
extern s16 mbTelopMgTypeSprPosTbl[];
extern s32 mbTelopMgTypeY;
extern s8 mbTelopMgTypeSprNumTbl[];
extern s32 mbItemSelNo;
extern s32 mbItemScaleEffNo;
extern s16 mbItemSelPosTbl[][2];
extern s32 mbItemSelComSlot;
extern s32 (*MBItemFunctions[])(void);
extern s32 D_800D41B0_main[];

typedef struct TelopLast5Frames {
    u8 frame[10];
} TelopLast5Frames;

extern TelopLast5Frames mbTelopLast5FrameTbl;
extern s32 mbTelopTurnsLeft;

typedef struct TelopPlayerFiles {
    u16 fileNum[8];
} TelopPlayerFiles;

extern TelopPlayerFiles mbTelopPlayerFileTbl;

// TODO: fix (u8*)text hack
// Passes text to HuWinStrConvert with a value from a per-character table (purpose unknown).
void MBPlayerNameCopy(s32 playerNo, char *text) {
    if (playerNo == CUR_PLAYER) {
        playerNo = GwSystem.current_player_index;
    }
    HuWinStrConvert((u8 *)text, D_80101060_shared_board[GwPlayer[playerNo].chr]);
}

// Forget the two players of the last Warp Block swap.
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

// Record a Warp Block swap between the current player and playerNo. Always returns 1.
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

// Run the Warp Block swap as a child process and wait for it to end.
void MBItemWarpBlockSwapCreate(void) {
    Process *proc;

    proc = HuPrcCurrentGet();
    HuPrcChildLink(proc, omAddPrcObj(MBItemWarpBlockSwap, 0x1003, 0, 0));
    HuPrcChildWait();
}

// The first player of the recorded Warp Block swap. Not called by any C code.
s16 MBItemWarpBlockSwapPlayerGet(void) {
    return mbWarpSwapPlayer1;
}

// Set one of the board-supplied functions that items call.
void MBItemHookSet(s32 idx, void (*func)()) {
    MBItemSubFunctions[idx] = func;
}

// MBItemFunctions entry for no item: show message 0x3A00 with the player's name. Returns 0.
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

// Use entry for the Skeleton Key: run the board's "key thrown away" hook.
s32 MBItemKeymanExec(void) {
    MBItemSubFunctions[IFUNC_17]();
    return 1;
}

// Use a Poison Mushroom: run the item use hook, remove the item, then run the board's hook for it.
s32 MBItemNKinokoExec(void) {
    MBItemSubFunctions[IFUNC_8]();
    GwPlayer[GwSystem.current_player_index].itemNo[mbItemSelNo] = ITEM_NONE;
    MBItemRemoveEmpty(GwSystem.current_player_index);
    MBItemSubFunctions[IFUNC_10]();
    return 1;
}

// Use a Reverse Mushroom: run the item use hook, remove the item, then run the board's hook for
// it.
s32 MBItemRKinokoExec(void) {

    MBItemSubFunctions[IFUNC_8]();
    GwPlayer[GwSystem.current_player_index].itemNo[mbItemSelNo] = ITEM_NONE;
    MBItemRemoveEmpty(GwSystem.current_player_index);
    MBItemSubFunctions[IFUNC_11]();
    return 1;
}

// Use the Cellular Shopper: run the board's hook for it.
s32 MBItemShopPhoneExec(void) {
    MBItemSubFunctions[IFUNC_14]();
    return 1;
}

// Use the Bowser Phone: run the board's hook for it.
s32 MBItemKoopaPhoneExec(void) {
    MBItemSubFunctions[IFUNC_15]();
    return 1;
}

// Use the Lucky Lamp: run the board's hook for it.
s32 MBItemStarYokeExec(void) {
    MBItemSubFunctions[IFUNC_16]();
    return 1;
}

// Use the Plunder Chest: run the board's hook for it.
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

// Use a Warp Block: remove it, end a Reverse Mushroom's effect (rev flag 0x80), with a message for
// that and for slow dice (dice type 3, from a Poison Mushroom), then run the board's warp hook.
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

// Use a Golden Mushroom: end a Reverse Mushroom's effect (rev flag 0x80), run the mushroom hook,
// give three dice and remake the dice block.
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

// Use the Boo Bell: run its opening hook, hide the status item icons and run the board's Boo
// event.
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

// Use entry for Boo Repellent: show message 0x3A1C and run the board's "thrown away" hook.
s32 MBItemTereYokeSprayExec(void) {
    MBItemSubFunctions[IFUNC_8]();
    GwPlayer[GwSystem.current_player_index].itemNo[mbItemSelNo] = ITEM_NONE;
    MBItemRemoveEmpty(GwSystem.current_player_index);
    MBDlgWinExec(-1, 0x3A1C);
    MBItemSubFunctions[IFUNC_KOOPA_KARD]();
    return 1;
}

// Use the Bowser Suit: run the mushroom and suit-on hooks and mark the turn as a suit turn.
s32 MBItemKSuitExec(void) {
    MBItemSubFunctions[IFUNC_MUSHROOM]();
    MBItemSubFunctions[IFUNC_BOWSER_SUIT_BEGIN]();
    GwPlayer[GwSystem.current_player_index].itemTurn = 1;
    GwPlayer[GwSystem.current_player_index].itemNo[mbItemSelNo] = ITEM_NONE;
    MBItemRemoveEmpty(GwSystem.current_player_index);
    return 1;
}

// Use the Magic Lamp: remove it, end a Reverse Mushroom's effect (rev flag 0x80), with a message
// for that and for slow dice (dice type 3, from a Poison Mushroom), then run the board's lamp
// hook.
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


// Use entry for the Koopa Kard: show message 0x3A22 and run the board's "thrown away" hook.
s32 MBItemKoopaCardExec(void) {
    MBItemSubFunctions[IFUNC_8]();
    GwPlayer[GwSystem.current_player_index].itemNo[mbItemSelNo] = ITEM_NONE;
    MBItemRemoveEmpty(GwSystem.current_player_index);
    MBDlgWinExec(-1, 0x3A22);
    MBItemSubFunctions[IFUNC_KOOPA_KARD]();
    return 1;
}

// Use the Barter Box: run the board's hook for it.
s32 MBItemExchangeBoxExec(void) {
    MBItemSubFunctions[IFUNC_EXHANGE_BOX]();
    return 1;
}

// Use the Lucky Charm: run the board's hook for it.
s32 MBItemGambleCoinExec(void) {
    MBItemSubFunctions[IFUNC_20]();
    return 1;
}

// Use the Wacky Watch: run the board's hook for it.
s32 MBItemAfter5Exec(void) {
    MBItemSubFunctions[IFUNC_21]();
    return 1;
}

// Run the board's hook for Bowser's Poison Mushrooms. Called from MBMain.
void MBItemKoopaNKinokoExec(void) {
    MBItemSubFunctions[IFUNC_12]();
}

// Run the board's hook for Bowser's Reverse Mushrooms. Called from MBMain.
void MBItemKoopaRKinokoExec(void) {
    MBItemSubFunctions[IFUNC_13]();
}

// file split starting here? functions kind of change the general idea of what they accomplish at
// this point
extern MBHelpWin* mbItemHelpWinUpper;
extern MBHelpWin* mbItemHelpWin;
extern MBHelpWin* mbItemHelpWinMid;
extern MBHelpWin* mbItemHelpWinLower;
extern MBHelpWin* mbItemHelpWin2;
extern MBHelpWin* mbItemHelpWinTop;

// Make the six button help lines of the item menu.
static void MBItemHelpCreate(void) {
    mbItemHelpWinTop = MBHelpWinCreate(0, 0x84, 0);
    mbItemHelpWinUpper = MBHelpWinCreate(0xE, 0x92, 0);
    mbItemHelpWin = MBHelpWinCreate(4, 0xA0, 0);
    mbItemHelpWinMid = MBHelpWinCreate(3, 0xAE, 0);
    mbItemHelpWinLower = MBHelpWinCreate(0xB, 0xBC, 0);
    mbItemHelpWin2 = MBHelpWinCreate(0xF, 0xCA, 0);
}

// Delete the item menu's help lines, if they exist.
static void sMBItemHelpKill(void) {
    if (mbItemHelpWinUpper != NULL) {
        MBHelpWinKill(mbItemHelpWinTop);
        MBHelpWinKill(mbItemHelpWinUpper);
        MBHelpWinKill(mbItemHelpWin);
        MBHelpWinKill(mbItemHelpWinMid);
        MBHelpWinKill(mbItemHelpWinLower);
        MBHelpWinKill(mbItemHelpWin2);
        mbItemHelpWinUpper = NULL;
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

// If the player has an item, show the cursor again and start the pulse effect on the selected
// item.
static void MBItemScaleEffCreate(void) {
    if (MBItemFindEmpty(-1) != 0) {
        HuSprAttrReset(mbItemCursorGrpId, 0, 0x8000);
        omAddPrcObj(MBItemScaleEff, 0x1005U, 0, 0)->user_data = &mbItemScaleEffNo;
    }
}

// The item menu: move the cursor, A uses the item, B leaves, C-Up opens the item
// descriptions, R the map and Z the overhead map.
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
    mbItemScaleEffNo = 0;

    if (MBItemFindEmpty(-1) == 0) {
        HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
    } else {
        omAddPrcObj(MBItemScaleEff, 0x1005, 0, 0)->user_data = &mbItemScaleEffNo;
    }

    MBStatusItemSprPosGet(GwSystem.current_player_index, mbItemScaleEffNo, &pos[0], &pos[1]);
    MBStatusItemPriSet(GwSystem.current_player_index, mbItemScaleEffNo, ((GwSystem.current_player_index * 5) + 0x478F));
    HuSprPosSet(mbItemCursorGrpId, 0,
                        mbItemSelPosTbl[GwSystem.current_player_index][0] + pos[0],
                        mbItemSelPosTbl[GwSystem.current_player_index][1] + pos[1]);

    MBItemHelpCreate();

    while (1) {
        prevSelectedItemSlot = mbItemSelNo;

        if (GwPlayer[GwSystem.current_player_index].itemNo[0] != -1) {
            if (ContBtnDown[playerPadNo] & 0x200) {
                do {
                    if (--mbItemSelNo < 0)
                        mbItemSelNo = ARRAY_COUNT(GwPlayer->itemNo) - 1;
                } while (GwPlayer[GwSystem.current_player_index].itemNo[mbItemSelNo] == -1);
            }

            if ((ContBtnDown[playerPadNo] & 0x100) || ((mbItemSelNo != mbItemSelComSlot) && (comTimer-- == 0) && (MBPlayerComCheck(playerNo) != 0))) {
                comTimer = 20;
                do {
                    if (++mbItemSelNo >= ARRAY_COUNT(GwPlayer->itemNo))
                        mbItemSelNo = 0;
                } while (GwPlayer[GwSystem.current_player_index].itemNo[mbItemSelNo] == -1);
            }

            if (prevSelectedItemSlot != mbItemSelNo) {
                HuAudFXPlay(1);
                mbItemScaleEffNo = mbItemSelNo;
                MBStatusItemSprPosGet(GwSystem.current_player_index, mbItemSelNo, &pos[0], &pos[1]);
                HuSprPosSet(mbItemCursorGrpId, 0,
                                    mbItemSelPosTbl[GwSystem.current_player_index][0] + pos[0],
                                    mbItemSelPosTbl[GwSystem.current_player_index][1] + pos[1]);
                MBStatusItemPriSet(GwSystem.current_player_index, prevSelectedItemSlot, ((GwSystem.current_player_index * 5) + 0x4790));
                MBStatusItemPriSet(GwSystem.current_player_index, mbItemSelNo, ((GwSystem.current_player_index * 5) + 0x478F));
            }
        }

        if ((ContBtnDown[playerPadNo] & 0x8000) || ((MBPlayerComCheck(playerNo) != 0) && (mbItemSelComSlot == mbItemSelNo))) {
            mbItemScaleEffNo = -1;
            sMBItemHelpKill();
            GwSystem.cur_player_used_item |= 1;

            if (MBItemFunctions[GwPlayer[playerNo].itemNo[mbItemSelNo] + 1]() == 0) {
                MBItemHelpCreate();
                GwSystem.cur_player_used_item &= ~1;
                MBStatusItemPriSet(GwSystem.current_player_index, mbItemScaleEffNo, ((GwSystem.current_player_index * 5) + 0x478F));
                HuSprPosSet(mbItemCursorGrpId, 0,
                                    mbItemSelPosTbl[GwSystem.current_player_index][0] + pos[0],
                                    mbItemSelPosTbl[GwSystem.current_player_index][1] + pos[1]);
            } else {
                break;
            }
        }

        if (!(ContBtnDown[playerPadNo] & 0x4000)) {
            if (ContBtnDown[playerPadNo] & 8) {
                mbItemScaleEffNo = -1;
                HuPrcVSleep();
                HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
                sMBItemHelpKill();
                MBItemDescExec(playerNo);
                MBItemHelpCreate();
                mbItemScaleEffNo = mbItemSelNo;
                MBItemScaleEffCreate();
            }

            if (ContBtnDown[playerPadNo] & 0x10) {
                mbItemScaleEffNo = -1;
                HuPrcVSleep();
                HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
                sMBItemHelpKill();
                MBMapScrollExec(playerPadNo);
                MBItemHelpCreate();
                HuWinPauseF = 1;
                omAllPause();
                mbItemScaleEffNo = mbItemSelNo;
                MBItemScaleEffCreate();
            }

            if (ContBtnDown[playerPadNo] & 0x2000) {
                mbItemScaleEffNo = -1;
                HuPrcVSleep();
                HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
                sMBItemHelpKill();
                MBMapFullExec(playerPadNo);
                MBItemHelpCreate();
                HuWinPauseF = 1;
                omAllPause();
                mbItemScaleEffNo = mbItemSelNo;
                MBItemScaleEffCreate();
            }

            HuPrcVSleep();
            continue;
        }
        break;
    }

    sMBItemHelpKill();
    mbItemScaleEffNo = -1;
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
    
    HuWinPauseF = 1;
    omAllPause();
    mbItemSelComSlot = comSlot;
    parent = HuPrcCurrentGet();
    proc = omAddPrcObj(MBItemSel, 0x1005, 0x1000, 0);
    proc->user_data = (void*)playerNo;
    omPrcSetStatBit(proc, 0x80);
    HuPrcChildLink(parent, proc);
    HuPrcChildWait();
    omAllResume();
    HuWinPauseF = 0;
    MBDiceBlockShow(playerNo);
    MBHelpBoardCreate();
}

// Show a player's items until B is pressed. C-up opens the descriptions.
static void MBItemView(void) {
    s32 playerIdx;
    s32 padNo;

    playerIdx = (s32)(HuPrcCurrentGet()->user_data);
    padNo = GwPlayer[playerIdx].pad;
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(1);
    MBStatusGrow(-1);
    mbItemSelNo = 0;
    mbItemHelpWin = MBHelpWinCreate(4, 0xA0, 0);
    mbItemHelpWin2 = MBHelpWinCreate(0xF, 0xAE, 0);
    while (1) {
        if ((ContBtnDown[padNo] & B_BUTTON)) {
            break;
        }
        if (ContBtnDown[padNo] & U_CBUTTONS) {
            MBHelpWinKill(mbItemHelpWin);
            MBHelpWinKill(mbItemHelpWin2);
            MBItemDescExec(playerIdx);
            mbItemHelpWin = MBHelpWinCreate(4, 0xA0, 0);
            mbItemHelpWin2 = MBHelpWinCreate(0xF, 0xAE, 0);
        }
        HuPrcVSleep();      
    }

    MBHelpWinKill(mbItemHelpWin);
    MBHelpWinKill(mbItemHelpWin2);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
    omDelPrcObj(NULL);
}

// Show a player their items, without using any.
void MBItemViewExec(s32 playerNo) {
    Process* parent;
    Process* proc;

    HuWinPauseF = 1;
    omAllPause();
    parent = HuPrcCurrentGet();
    proc = omAddPrcObj(MBItemView, 0x1005, 0, 0);
    proc->user_data = (void*)playerNo;
    omPrcSetStatBit(proc, 0x80);
    HuPrcChildLink(parent, proc);
    HuPrcChildWait();
    omAllResume();
    HuWinPauseF = 0;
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
    winId = HuWinPortraitCreate(mbItemNameMesTbl[savedItemID], 0xA0 - (size[0] / 2), 0x3C, size[0], size[1], 0);
    HuWinBGColSet(winId, 1, 0xBC, 0xE7);
    HuWinMesSet(winId, mbItemDescMesTbl[savedItemID], -1, -1);
    HuWinPortraitOpen(winId);
    mbItemHelpWin = MBHelpWinCreate(0x10, 0xA0, 0);
    mbItemHelpWinMid = MBHelpWinCreate(0x11, 0xAE, 0);
    mbItemHelpWinLower = MBHelpWinCreate(4, 0xBC, 0);
    
    while (1) {
        if ((ContBtnDown[padNo] & B_BUTTON)) {
            break;
        }
        if (ContBtnRep[padNo] & R_CBUTTONS) {
            savedItemID++;
            savedItemID %= 20;
            HuWinMesClear(winId);
            HuWinMesSet(winId, mbItemDescMesTbl[savedItemID], -1, -1);
            HuWinPortraitChange(winId, mbItemNameMesTbl[savedItemID]);
        }
        if (ContBtnRep[padNo] & L_CBUTTONS) {
            savedItemID -= 1;
            if (savedItemID < 0) {
                savedItemID = 19;
            }
            HuWinMesClear(winId);
            HuWinMesSet(winId, mbItemDescMesTbl[savedItemID], -1, -1);
            HuWinPortraitChange(winId, mbItemNameMesTbl[savedItemID]);
        }
        HuPrcVSleep();
             
    }

    MBHelpWinKill(mbItemHelpWin);
    MBHelpWinKill(mbItemHelpWinMid);
    MBHelpWinKill(mbItemHelpWinLower);
    HuWinPortraitClose(winId, 0);
    HuWinKill(winId);
    omDelPrcObj(NULL);
}


// Run the item description screen for a player as a child process and wait for it.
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

// If the current player's turn is a suit turn, run the board's suit-off hook and clear the mark.
void MBItemKSuitEnd(void) {
    s32 curPlayerIndex = GwSystem.current_player_index;
    if (GwPlayer[curPlayerIndex].itemTurn) {
        MBItemSubFunctions[IFUNC_BOWSER_SUIT_END]();
        GwPlayer[curPlayerIndex].itemTurn = 0;
    }
}

// Run the board's Magic Lamp star hook. Called from MBMain.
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

// First empty item slot of a player (the current one for CUR_PLAYER), or -1 if all are full.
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

// Set the selected item slot to none (-1).
void MBItemSelNoClear(void) {
    mbItemSelNo = -1;
}

// The selected item slot.
s32 MBItemSelNoGet(void) {
    return mbItemSelNo;
}

// Set the selected item slot.
void MBItemSelNoSet(s32 slotNo) {
    mbItemSelNo = slotNo;
}

// For every player, clear rev flags 0x46 and set 0x28, and set the slow dice bit.
void MBPoisonKinokoAllSet(void) {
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
void MBReverseKinokoAllSet(void) {
    GW_PLAYER* player;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        player = MBPlayerGet(i);
        player->rev &= ~(0x20 | 0x04 | 0x02);
        player->rev |= (0x80 | 0x40 | 0x10);
    }
}

// Forget all banner sprites and objects. Run at board setup.
void MBTelopInit(void) {
    mbTelopStrNo = -1;
    mbTelopStat = 0;
    mbTelopPlayerSprGrp = -1;
    mbTelopPlayerSprRes[0] = mbTelopPlayerSprRes[1] = -1;
    mbTelopPlayerObj = NULL;
    mbTelopLast5Obj = NULL;
}

// Free whatever banner sprites and objects still exist. Run when the board closes.
void MBTelopClose(void) {
    if (mbTelopStat & 0x20) {
        GMesKillAllSpr(mbTelopMgTypeStr);
    }
    if (mbTelopStat & 0x10) {
        HuSprGrpKill(mbTelopPlayerSprGrp);
        HuSprKill(mbTelopPlayerSprRes[0]);
        HuSprKill(mbTelopPlayerSprRes[1]);
    }
    if (mbTelopPlayerObj != NULL) {
        omDelObj(mbTelopPlayerObj);
        mbTelopPlayerObj = NULL;
    }
    if (mbTelopLast5Obj != NULL) {
        omDelObj(mbTelopLast5Obj);
        mbTelopLast5Obj = NULL;
    }
    mbTelopStat &= ~(0x20 | 0x10);
}


// Last turns banner: pulse its picture (state 0), hold (1), or delete the sprites and itself (2).
static void MBTelopLast5Main(omObjData *obj) {
    s32 i;
    f32 scale;

    switch (obj->work[0]) {
    case 0:
        obj->rot.x += 30.0f;
        scale = sindf(obj->rot.x) * 0.5f + 1.0f;
        obj->scale.x = scale;
        HuSprScaleSet(mbTelopLast5SprGrp[0], 0, scale, scale);
        if (obj->rot.x >= 360.0f) {
            obj->rot.x -= 360.0f;
        }
        break;
    case 1:
        break;

    case 2:
        for (i = 0; i < 2; i++) {
            if (mbTelopSprRes[i] != -1) {
                HuSprKill(mbTelopSprRes[i]);
            }
            if (mbTelopLast5SprGrp[i] != -1) {
                HuSprGrpKill(mbTelopLast5SprGrp[i]);
            }
        }
        mbTelopLast5Obj = 0;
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
        HuSprScaleSet(mbTelopPlayerSprGrp, 0, obj->scale.x, obj->scale.x);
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
                if (!(HuPadBtnDown[GwPlayer[obj->work[3]].pad] & (A_BUTTON | B_BUTTON))) {
                    return;
                }
            }
        }
        obj->work[0] = 2;
        return;

    case 2:
        obj->scale.x += 0.2f;
        HuSprScaleSet(mbTelopPlayerSprGrp, 0, obj->scale.x, obj->scale.x);
        HuSprAlphaSet(mbTelopPlayerSprGrp, 0, (2.0f - obj->scale.x) * 256.0f);
        if (obj->scale.x >= 2.0f) {
            obj->work[0] = 3;
            return;
        }
        break;
    case 3:
        HuSprGrpKill(mbTelopPlayerSprGrp);
        HuSprKill(mbTelopPlayerSprRes[0]);
        mbTelopPlayerSprGrp = -1;
        mbTelopPlayerSprRes[0] = -1;
        if (mbTelopLast5Obj != NULL) {
            for (i = 0; i < 2; i++) {
                if (mbTelopSprRes[i] != -1) {
                    HuSprKill(mbTelopSprRes[i]);
                }
                if (mbTelopLast5SprGrp[i] != -1) {
                    HuSprGrpKill(mbTelopLast5SprGrp[i]);
                }
            }
            omDelObj(mbTelopLast5Obj);
            mbTelopLast5Obj = NULL;
        }
        mbTelopPlayerObj = 0;
        omDelObj(obj);
        break;
    }
}

// Minigame type banner: after a delay widen the board model, then fade in and bob the text
// sprites.
static void MBTelopMgTypeMain(omObjData *obj) {
    s32 i;

    if (obj->work[3] != 0) {
        obj->work[3]--;
        if (obj->work[3] < 2 && (obj->work[0] - 4) < 2) {
            HuAudFXPlay(0x206);
        }
    } else {
        HuVecCopyXYZ(&mbTelopMgTypeModel->scale,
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

    HuSprPosSet(mbTelopMgTypeSprPosTbl[mbTelopStrNo],
        0,
        (obj->rot.x + 80.0f),
        (mbTelopMgTypeY + 2.0f * sindf(obj->rot.z)));

    for (i = 1; mbTelopMgTypeSprNumTbl[obj->work[0]] >= i; i++) {
        HuSprAlphaSet(mbTelopMgTypeSprPosTbl[mbTelopStrNo], i, (obj->scale.x * 256.0f));
    }
}

// Extra banner for the last turns.
static void MBTelopLast5Create(void) {
    omObjData *obj;
    void *data;
    TelopLast5Frames frames = mbTelopLast5FrameTbl;

    obj = omAddObj(-0x8000, 0, 0, -1, MBTelopLast5Main);
    mbTelopLast5Obj = obj;
    obj->rot.x = 0.0f;

    if (mbTelopTurnsLeft == 0) {
        mbTelopLast5SprGrp[0] = HuSprGrpCreate(1, 0);
        data = DataRead(0x1301E0);
        mbTelopSprRes[0] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(mbTelopLast5SprGrp[0], 0,
                            mbTelopSprRes[0], 0);
        HuSprPriSet(mbTelopLast5SprGrp[0], 0, 0x10);
        HuSprAttrSet(mbTelopLast5SprGrp[0], 0, 0x1000);
        HuSprPosSet(mbTelopLast5SprGrp[0], 0, 0xA0, 0x32);
        mbTelopSprRes[1] = -1;
        mbTelopLast5SprGrp[1] = -1;
        obj->work[0] = 1;
        return;
    }

    mbTelopLast5SprGrp[0] = HuSprGrpCreate(1, 0);
    data = DataRead(0x1301DF);
    mbTelopSprRes[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(mbTelopLast5SprGrp[0], 0,
                        mbTelopSprRes[0],
                        frames.frame[mbTelopTurnsLeft]);
    HuSprPriSet(mbTelopLast5SprGrp[0], 0, 0x10);
    HuSprAttrSet(mbTelopLast5SprGrp[0], 0, 0x1000);
    HuSprPosSet(mbTelopLast5SprGrp[0], 0, 0xA0, 0x32);

    mbTelopLast5SprGrp[1] = HuSprGrpCreate(1, 0);
    data = DataRead(0x1301DE);
    mbTelopSprRes[1] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(mbTelopLast5SprGrp[1], 0,
                        mbTelopSprRes[1], 0);
    HuSprPriSet(mbTelopLast5SprGrp[1], 0, 0x11);
    HuSprAttrSet(mbTelopLast5SprGrp[1], 0, 0x1000);
    HuSprPosSet(mbTelopLast5SprGrp[1], 0, 0xA0, 0x32);
    obj->work[0] = 0;
}

// Make the turn banner for a player (index 4 and up share one) and start MBTelopPlayerMain.
static void MBTelopPlayerCreate(s32 playerNo) {
    omObjData* obj;
    void* data;
    TelopPlayerFiles files = mbTelopPlayerFileTbl;

    mbTelopPlayerSprGrp = HuSprGrpCreate(1U, 0);
    data = DataRead(files.fileNum[GwPlayer[playerNo].chr] | 0x130000);
    mbTelopPlayerSprRes[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(mbTelopPlayerSprGrp, 0, mbTelopPlayerSprRes[0], 0);
    HuSprPriSet(mbTelopPlayerSprGrp, 0, 0x10);
    HuSprAttrSet(mbTelopPlayerSprGrp, 0, 0x1000);
    HuSprPosSet(mbTelopPlayerSprGrp, 0, 0xA0, 0x78);
    obj = omAddObj(-0x8000, 0U, 0U, -1, MBTelopPlayerMain);
    mbTelopPlayerObj = obj;
    
    obj->scale.x = 0;
    obj->rot.x = 180.0f;
    obj->rot.y = 150.0f;
    obj->work[2] = 30;
    obj->work[0] = 0;
    obj->work[1] = 12;
    
    if (mbTelopLast5Obj != 0) {
        obj->work[1] = 24;
    }
    obj->work[3] = playerNo;
    if (playerNo >= 4) {
        obj->work[3] = 4;
    }
}

// Nonzero while banner flag 4 is set. Not called by any C code.
s32 MBTelopPlayerCheck(void) {
    return mbTelopStat & 4;
}

// Delete the turn banner at once. Not called by any C code.
void MBTelopPlayerKill(void) {
    HuSprGrpKill(mbTelopPlayerSprGrp);
    HuSprKill(mbTelopPlayerSprRes[0]);
    HuSprKill(mbTelopPlayerSprRes[1]);
    omDelObj(mbTelopPlayerObj);
    mbTelopPlayerObj = 0;
    mbTelopStat &= ~(0x20 | 0x10 | 0x08 | 0x04);
}

// Show the minigame type banner and build the matching roulette list.
void MBTelopMgTypeCreate(s32 typeNo, u32 delay) {
    f32 screenPos[2];
    Object* modelObj;
    omObjData* obj;
    s32 i;
    s32 type;

    if (!(mbTelopStat & 4) && ((type = MBStatusMgTypeGet(), (((~type == 0) | (typeNo != 0)) == 0)) || (type = typeNo + 2, (typeNo != 0)))) {
        modelObj = MBModelFileCreate(0x130204, -1, 1.8f, 0, 0);
        mbTelopMgTypeModel = modelObj;
        Hu3DModelAttrChange(modelObj->omObj1->model[0], 0x180, 0);
        Hu3DModelTaskModeSet(mbTelopMgTypeModel->omObj1->model[0], 0x1800U);
        Hu3DModelRemakeStatic(mbTelopMgTypeModel->omObj1->model[0]);
        MBModelTempAllocFree(mbTelopMgTypeModel);
        HuVecCopy3F(&mbTelopMgTypeModel->coords, &mbCameraPos3D);
        HuVecCopyXYZ(&mbTelopMgTypeModel->scale, 0.0f, 1.0f, 1.0f);
        mbTelopMgTypeModel->coords.y += 56.0f;
        mbTelopStrNo = GMesStrCreateFirst(mbTelopMgTypeStr, D_80101170_shared_board[type], 0, 0, 0U);
        MBCamera3Dto2D(&mbTelopMgTypeModel->coords, screenPos);
        mbTelopMgTypeY = (screenPos[1] - 14.0f);
        mbTelopMgTypeY = mbTelopMgTypeY + ((1.3f - MBCameraZoomGet()) * 50.0f);
        HuSprPosSet(mbTelopMgTypeSprPosTbl[mbTelopStrNo], 0, (mbTelopMgTypeOfsTbl[type] + 0x50), mbTelopMgTypeY);
        
        for (i = 1; mbTelopMgTypeSprNumTbl[type] >= i; i++) {
            HuSprAlphaSet(mbTelopMgTypeSprPosTbl[mbTelopStrNo], i, 0);
        }
        
        obj = omAddObj(-0x8000, 0, 0, -1, MBTelopMgTypeMain);
        mbTelopPlayerObj = obj;
        obj->scale.x = 0.0f;
        obj->trans.x = 400.0f;
        obj->trans.z = 0.0f;
        obj->rot.x = mbTelopMgTypeOfsTbl[type];
        obj->rot.y = 0.0f;
        obj->rot.z = 0.0f;
        obj->work[0] = type;
        obj->work[1] = mbTelopStrNo;
        obj->work[2] = delay + 8;
        obj->work[3] = delay;
        mbTelopStat = 38;
        if (type >= 3) {
            MBMgCallListCreate(type - 3);
        } else {
            MBMgCallListCreate(-1);
        }
    }
}

// Banner flags 8 and 4; nonzero while the minigame type banner is busy. Used by MBMgCallExec.
s32 MBTelopMgTypeStatGet(void) {
    return mbTelopStat & (8 | 4);
}

// Delete the minigame type banner and its model. Called when the minigame list runs.
void MBTelopMgTypeKill(void) {
    MBModelKill(mbTelopMgTypeModel);
    omDelObj(mbTelopPlayerObj);
    mbTelopPlayerObj = NULL;
    GMesKillAllSpr(mbTelopMgTypeStr);
    mbTelopStat &= ~(0x20 | 0x10 | 0x08 | 0x04);
}

// Start of turn: play a sound, show the player's banner (and the last turns one for player 0 with
// 0 to 4 or 9 turns left), then end.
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
                mbTelopTurnsLeft = turnsRemaining;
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
            if (mbTelopPlayerSprGrp == -1) {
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

// Set up camera 1, which draws the guide character.
static void MBGuideCameraCreate(void) {
    Hu3DCamSetPerspective(1, 40.0f, 80.0f, 8000.0f);
    Hu3DCamSetPositionOrientation(1, &mbGuideCameraPos, &mbGuideCameraAt, &mbGuideCameraUp);
    Hu3DCamUpdateMtx(1);
    CameraViewportSet(1, &mbGuideViewportScale, &mbGuideViewportTrans);
}

// Set the guide's camera up again every frame.
static void MBGuideMain(void) {
    while (1) {
        MBGuideCameraCreate();
        HuPrcVSleep();       
    }
}

// Make the guide model on its own camera, with a message window beside it.
MBGuide* MBGuideCreate(u32* motionList, s32 ofsY) {
    s32 winY;
    f32 zero;
    f32 one;
    HmfModel* model;
    HmfModel* model2;
    Object* object;
    Process* proc;
    MBGuide* guide;

    guide = HuMemMemoryAllocTemp(sizeof(MBGuide));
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
        guide->process = proc;
        proc->user_data = guide;

        guide->x = 0x69;

        mbGuideCameraPos.x = zero;
        mbGuideCameraPos.y = zero;
        mbGuideCameraPos.z = 120.0f;

        mbGuideCameraAt.x = zero;
        mbGuideCameraAt.y = zero;
        mbGuideCameraAt.z = zero;

        mbGuideCameraUp.x = zero;
        mbGuideCameraUp.y = one;
        mbGuideCameraUp.z = zero;

        mbGuideViewportScale.x = 1280.0f;
        mbGuideViewportScale.y = 960.0f;
        mbGuideViewportScale.z = 511.0f;

        mbGuideViewportTrans.x = 240.0f;
        mbGuideViewportTrans.y =
            (f32)guide->x * 4.0f + 480.0f;
        mbGuideViewportTrans.z = 511.5f;

        MBGuideCameraCreate();

        if (ofsY != 0) {
            winY = guide->x;
            winY = winY + 0x5a + ofsY;        
            guide->winId = HuWinStyledCreate(0x5b, winY, 0x11);
            MBGuidePosSet(guide, 0x69, ofsY);
        } else {
            winY = guide->x;
            winY = winY + 0x5a + ofsY;  
            guide->winId = HuWinStyledCreate(0x4b, winY, 0x10);
            MBGuidePosSet(guide, 0x69, ofsY);
        }
    }
    return guide;
}

// Delete the guide's model, process and message window.
void MBGuideKill(MBGuide* guide) {
    if (guide != NULL) {
        MBModelKill(guide->obj);
        omDelPrcObj(guide->process);
        HuWinStyledKill(guide->winId);
        HuMemMemoryFreeTemp(guide);
    }
}

// Move the guide and its window up or down. y is a screen y; ofsY also shifts the window.
void MBGuidePosSet(MBGuide* guide, s16 y, s16 ofsY) {
    s16 winX;
    s16 winBaseY;

    guide->x = y;
    D_80102D94_shared_board = (y * 4.0f) + 480.0f;
    if ((ofsY) != 0) {
        winX = 0x5B;
        winBaseY = 0x50;
        HuWinPosSet(guide->winId, winX, guide->x + (ofsY + winBaseY));
    } else {
        winX = 0x4B;
        winBaseY = 0x5A;
        HuWinPosSet(guide->winId, winX, guide->x + (ofsY + winBaseY));
    }
}

const char D_801021EC_shared_board[] = "";
