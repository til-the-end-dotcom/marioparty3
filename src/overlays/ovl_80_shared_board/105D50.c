// Player helpers for the board: lookups, coins, motions and the player models.

#include "common.h"
#include "105D50.h"
#include "101840.h"
#include "ECA50.h"
#include "F9DE0.h"

u8 D_80101630_shared_board[] = { 0, 1, 2, 3 };

u32 D_80101634_shared_board[] = {
    7,
    0x00020001,
    0x00020002,
    0x00020004,
    0x00020036,
    0x00020015,
    0x00020032,
    0x00020035,
};

u32 D_80101654_shared_board[] = {
    7,
    0x00030001,
    0x00030002,
    0x00030004,
    0x00030036,
    0x00030015,
    0x00030032,
    0x00030035
};

u32 D_80101674_shared_board[] = {
    7,
    0x00070001,
    0x00070002,
    0x00070004,
    0x00070036,
    0x00070015,
    0x00070032,
    0x00070035,
};

u32 D_80101694_shared_board[] = {
    7,
    0x00040001,
    0x00040002,
    0x00040004,
    0x00040036,
    0x00040015,
    0x00040032,
    0x00040035,
};

u32 D_801016B4_shared_board[] = {
    7,
    0x00050001,
    0x00050002,
    0x00050004,
    0x00050036,
    0x00050015,
    0x00050032,
    0x00050035,
};

u32 D_801016D4_shared_board[] = {
    7,
    0x00060001,
    0x00060002,
    0x00060004,
    0x00060036,
    0x00060015,
    0x00060032,
    0x00060035,
};

u32 D_801016F4_shared_board[] = {
    7,
    0x00020001,
    0x00020002,
    0x00020004,
    0x00020036,
    0x00020015,
    0x00020032,
    0x00020035,
};

u32 D_80101714_shared_board[] = {
    7,
    0x00070001,
    0x00070002,
    0x00070004,
    0x00070036,
    0x00070015,
    0x00070032,
    0x00070035,
};

u32 *mbCharMotTbl[] = {
    D_80101634_shared_board,
    D_80101654_shared_board,
    D_80101674_shared_board,
    D_80101694_shared_board,
    D_801016B4_shared_board,
    D_801016D4_shared_board,
    D_801016F4_shared_board,
    D_80101714_shared_board
};

u8 D_80101754_shared_board[] = {
    0, 1, 2, 3, 4, 5, 6, 7
};

u8 mbPlayerModelTbl[] = {
    14, 15, 16, 17, 18, 19, 20, 21
};

// Index of the player whose turn it is.
s16 MBPlayerTurnGet(void) {
    return GwSystem.current_player_index;
}

// Player data by index; a negative index means the current player.
GW_PLAYER *MBPlayerGet(s32 playerNo) {
    if (playerNo < 0) {
        playerNo = MBPlayerTurnGet();
    }
    return &GwPlayer[playerNo];
}

// Return TRUE if it is this player's turn. Not called by any C code.
s32 MBPlayerCurrentCheck(s16 playerNo) {
    if (playerNo == GwSystem.current_player_index) {
        return TRUE;
    } else {
        return FALSE;
    }
}

// Nonzero if the player is computer controlled.
s32 MBPlayerComCheck(s16 playerNo) {
    return MBPlayerGet(playerNo)->stat & PLAYER_IS_CPU;
}

// Change coins, kept within 0..999, and record the most ever held.
void MBPlayerCoinAdd(s32 playerNo, s32 amount) {
    GW_PLAYER *player;

    player = MBPlayerGet(playerNo);
    player->coin = player->coin + amount;
    if (player->coin > 999) {
        player->coin = 999;
    }
    if (player->coin < 0) {
        player->coin = 0;
    }
    if (player->coinPrize <= player->coin) {
        player->coinPrize = player->coin;
    }
}

// TRUE if the player has at least this many coins.
s32 MBPlayerCoinCheck(s32 playerNo, s32 requiredCoins) {
    if (MBPlayerGet(playerNo)->coin >= requiredCoins) {
        return TRUE;
    } else {
        return FALSE;
    }
}

// Set the animation speed of the player's model (or of the Koopa suit).
void MBPlayerSpeedSet(s32 playerNo, f32 speed) {
    GW_PLAYER *player = MBPlayerGet(playerNo);

    if (player->itemTurn != 0) {
        Hu3DMotionSpeedSet(mbKSuitModel->omObj1->model[0], speed);
    } else {
        Hu3DMotionSpeedSet(player->player_obj->omObj1->model[0], speed);
    }
}

// Wait for the player's (or the Koopa suit's) motion to end.
void MBPlayerMotionWait(s32 playerNo) {
    GW_PLAYER *player = MBPlayerGet(playerNo);

    if (player->itemTurn != 0) {
        MBModelMotionWait(mbKSuitModel);
    } else {
        MBModelMotionWait(player->player_obj);
    }
}

// Set the motion of the current player's model; the Koopa suit follows for motions 0 to 6.
void MBPlayerMotionSet(s32 playerNo, s16 motionNo, u16 attr) {
    GW_PLAYER *player = MBPlayerGet(playerNo);

    if (player == MBPlayerGet(CUR_PLAYER)) {
        MBMotionSet(player->player_obj, motionNo, attr);
        if ((player->itemTurn != 0) & (motionNo < 7)) {
            MBKSuitMotionSet(motionNo, attr);
        }
    }
}

// The same as MBPlayerMotionSet, with a blend into the new motion.
void MBPlayerMotionShiftSet(s32 playerNo, s16 motionNo, s16 start, s16 blendTime, u16 attr) {
    GW_PLAYER *player = MBPlayerGet(playerNo);

    if (player == MBPlayerGet(CUR_PLAYER)) {
        MBMotionShiftSet(player->player_obj, motionNo, start, blendTime, attr);
        if ((player->itemTurn != 0) & (motionNo < 7)) {
            MBKSuitMotionShiftSet(motionNo, start, blendTime, attr);
        }
    }
}

// Set a computer player's difficulty. The pause menu's controller page calls it.
void MBPlayerComLevelSet(s32 playerNo, u8 level) {
    MBPlayerGet(playerNo)->cpu_difficulty = D_80101630_shared_board[level];
}

// Empty.
void func_800F2484_shared_board(s32 arg0) {
}

// Hold the player model at normal size unless flag 0x04 is set.
static void sMBPlayerScaleProc(void) {
    GW_PLAYER *player = HuPrcCurrentGet()->user_data;

    while (1) {
        HuPrcVSleep();
        if (player->stat & PLAYER_UNK_04) {
            continue;
        }
        HuVecCopyXYZ(&player->player_obj->scale, 1.0f, 1.0f, 1.0f);
    }
}

// Make a player's board model and its helper process. tableNo picks which of the two
// model tables to use.
void MBPlayerModelCreate(s16 playerNo, u32 *motionList, s32 tableNo) {
    GW_PLAYER *player = MBPlayerGet(playerNo);
    Process *proc;
    u8 chr;

    player->turn = playerNo;
    chr = player->chr;

    switch (tableNo) {
        case 0:
            player->player_obj = MBModelCreate(D_80101754_shared_board[chr], motionList);
            break;
        case 1:
        case 2:
            player->player_obj = MBModelCreate(mbPlayerModelTbl[chr], motionList);
            break;
    }

    proc = omAddPrcObj(sMBPlayerScaleProc, 0x5000, 0, 0);
    player->scaleProc = proc;
    proc->user_data = player;
}

// Create a player's model with a list of motions. Not called by any C code.
void MBPlayerModelMotCreate(s16 playerNo, u32 *motionList) {
    MBPlayerModelCreate(playerNo, motionList, 0);
}

// Make the model with the character's usual motion list.
void MBPlayerModelDefaultCreate(s16 playerNo) {
    GW_PLAYER *player = MBPlayerGet(playerNo);

    MBPlayerModelCreate(playerNo, mbCharMotTbl[player->chr], 0);
}

// Create a player's model with no motion list. Not called by any C code.
void MBPlayerModelNoMotCreate(s16 playerNo) {
    // remnants of a debug build or the below function was changed to take a playerNo
    GW_PLAYER *player = MBPlayerGet(playerNo);

    MBPlayerModelCreate(playerNo, 0, 0);
}

// Return the table entry (14 to 21) for a player's character. Not called by any C code.
u8 MBPlayerModelIdGet(s16 playerNo) {
    return mbPlayerModelTbl[MBPlayerGet(playerNo)->chr];
}

// Remove a player's board model and its helper process.
void MBPlayerModelKill(s16 playerNo) {
    GW_PLAYER *player = MBPlayerGet(playerNo);

    if (player->player_obj != NULL) {
        if (player->scaleProc != NULL) {
            omDelPrcObj(player->scaleProc);
        }
        MBModelKill(player->player_obj);
        player->player_obj = NULL;
    }
}

// Clear the player model pointers and fill in each character's motion list
// from the first list.
void MBPlayerModelInit(void) {
    s32 i, j;

    for (j = 0; j < ARRAY_COUNT(GwPlayer); j++) { // clear all 5 "players" (bowser bomb remnants)
        MBPlayerGet(j)->player_obj = NULL;
    }

    for (i = 1; i < 8; i++) {
        for (j = 0; j < D_80101634_shared_board[0]; j++) {
            mbCharMotTbl[i][j + 1] = HuCharDataIdGet(i, D_80101634_shared_board[j + 1]);
        }
    }
}

// Empty.
void func_800F27C4_shared_board(void) {
}
