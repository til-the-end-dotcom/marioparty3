#include "common.h"
#include "FA250.h"

// The floating "+3" / "-3" coin change display above a player or status box.

#define UNK_SIZE 4
#define UNK_SIZE2 2

extern f32 mbCoinChangePosTbl[UNK_SIZE][UNK_SIZE2];
extern s16 D_80102C20_shared_board[UNK_SIZE];
extern u8 D_80102C48_shared_board;
extern s16 D_80102C28_shared_board[UNK_SIZE][UNK_SIZE2];
extern omObjData *D_80102C38_shared_board[UNK_SIZE];

static void MBCoinChangeKill(s32 arg0);

// Bob the number up or down, then squash it flat and remove it after 30 frames.
static void sMBCoinChangeMain(omObjData *obj) {
    Vec pos;
    f32 screenPos[2];
    s32 i;

    if (D_80102C48_shared_board != 0) {
        pos.x = GwPlayer[obj->work[3]].player_obj->coords.x;
        pos.y = GwPlayer[obj->work[3]].player_obj->coords.y + 30.0f;
        pos.z = GwPlayer[obj->work[3]].player_obj->coords.z;
        MBCamera3Dto2D(&pos, screenPos);
    } else {
        screenPos[0] = mbCoinChangePosTbl[obj->work[3]][0];
        screenPos[1] = mbCoinChangePosTbl[obj->work[3]][1];
    }

    if (obj->work[0] < 10) {
        if (obj->rot.x > 0.0f) {
            obj->trans.y -= 1.5f;
        } else {
            obj->trans.y += 1.5f;
        }
        HuSprPosSet(D_80102C20_shared_board[obj->work[3]], 0, screenPos[0], (screenPos[1] + obj->trans.y));
    } else if (obj->work[0] >= 0x18U) {
        obj->scale.x += 0.4f;
        obj->scale.y -= 0.3f;

        if (obj->scale.x < 0.0f) {
            obj->scale.x = 0.0f;
        }
        if (obj->scale.y < 0.0f) {
            obj->scale.y = 0.0f;
        }

        for (i = 1; i < obj->work[1]; i++) {
            HuSprScaleSet(D_80102C20_shared_board[obj->work[3]], i, obj->scale.x, obj->scale.y);
        }
    } else if (obj->work[0] >= 22) {
        obj->scale.y -= 0.3f;
        if (obj->scale.y < 0.0f) {
            obj->scale.y = 0.0f;
        }

        for (i = 1; i < obj->work[1]; i++) {
            HuSprScaleSet(D_80102C20_shared_board[obj->work[3]], i, obj->scale.x, obj->scale.y);
        }
    }

    if (obj->work[0] >= 30) {
        MBCoinChangeKill(obj->work[3]);
        return;
    }

    obj->work[0]++;
}

void MBCoinChangeInit(void) {
    s32 i, j;

    for (i = 0; i < UNK_SIZE; i++) {
        D_80102C20_shared_board[i] = -1;
        D_80102C38_shared_board[i] = 0;
        for (j = 0; j < UNK_SIZE2; j++) {
            D_80102C28_shared_board[i][j] = -1;
        }
    }
}

static void MBCoinChangeKill(s32 player) {
    s32 i;

    if (D_80102C20_shared_board[player] != -1) {
        HuSprGrpKill(D_80102C20_shared_board[player]);
        D_80102C20_shared_board[player] = -1;
    }
    if (D_80102C38_shared_board[player] != 0) {
        omDelObj(D_80102C38_shared_board[player]);
        D_80102C38_shared_board[player] = 0;
    }

    for (i = 0; i < UNK_SIZE2; i++) {
        if (D_80102C28_shared_board[player][i] != -1) {
            HuSprKill(D_80102C28_shared_board[player][i]);
            D_80102C28_shared_board[player][i] = -1;
        }
    }
}

void MBCoinChangeKillAll(void) {
    s32 i;

    for (i = 0; i < UNK_SIZE; i++) {
        MBCoinChangeKill(i);
    }
}

// Build the sprites: coin icon, sign and up to three digits (amount limited to +-999).
static void sMBCoinChangeExec(s32 player, s32 amount) {
    Vec pos;
    f32 screenPos[2];
    s16 sprGrp;
    s32 digitX;
    s32 memberNum;
    s32 value;
    void *file;
    s32 i;

    value = amount;
    if (D_80102C20_shared_board[player] == -1) {
        if (value < -999) {
            value = -999;
        }
        if (value > 999) {
            value = 999;
        }
        D_80102C38_shared_board[player] = omAddObj(-0x8000, 0, 0, -1, sMBCoinChangeMain);
        D_80102C38_shared_board[player]->work[0] = 0;
        D_80102C38_shared_board[player]->rot.x = value;
        D_80102C38_shared_board[player]->trans.y = 0.0f;
        D_80102C38_shared_board[player]->scale.x = 1.0f;
        D_80102C38_shared_board[player]->scale.y = 2.0f;
        D_80102C38_shared_board[player]->work[3] = player;
        D_80102C38_shared_board[player]->work[1] = 6;
        D_80102C20_shared_board[player] = sprGrp = HuSprGrpCreate(6, 5);
        file = DataRead(0x00130112);
        D_80102C28_shared_board[player][0] = HuSprResRead(file);
        DataClose(file);

        if (value > 0) {
            file = DataRead(0x00130213);
        } else {
            file = DataRead(0x00130214);
        }

        D_80102C28_shared_board[player][1] = HuSprResRead(file);
        DataClose(file);
        HuSprResSet(sprGrp, 1, D_80102C28_shared_board[player][0], 0);
        HuSprPriSet(sprGrp, 1, 0x2010U);
        HuSprAttrSet(sprGrp, 1, 0x1000);

        memberNum = 2;
        HuSprResSet(sprGrp, 2, D_80102C28_shared_board[player][1], 0);
        HuSprAnmModeSet(sprGrp, 2, 1);

        if (value > 0) {
            HuSprAnmSet(sprGrp, memberNum, 0xA, 0);
        } else {
            HuSprAnmSet(sprGrp, memberNum, 0xB, 0);
        }

        HuSprPriSet(sprGrp, memberNum, 0x2010);
        HuSprAttrSet(sprGrp, memberNum, 0x1000);

        memberNum++;
        value = (value < 0) ? -value : value;

        if (value >= 100) {
            HuSprResSet(sprGrp, memberNum, D_80102C28_shared_board[player][1], 0);
            HuSprAnmModeSet(sprGrp, memberNum, 1);
            HuSprAnmSet(sprGrp, memberNum, (value / 100), 0);
            HuSprPriSet(sprGrp, memberNum, 0x2010);
            HuSprAttrSet(sprGrp, memberNum, 0x1000);
            memberNum++;
        }

        if (value >= 10) {
            HuSprResSet(sprGrp, memberNum, D_80102C28_shared_board[player][1], 0);
            HuSprAnmModeSet(sprGrp, memberNum, 1);
            HuSprAnmSet(sprGrp, memberNum, ((value / 10) % 10), 0);
            HuSprPriSet(sprGrp, memberNum, 0x2010U);
            HuSprAttrSet(sprGrp, memberNum, 0x1000);
            memberNum += 1;
        }

        value = value % 10;

        HuSprResSet(sprGrp, memberNum, D_80102C28_shared_board[player][1], 0);
        HuSprAnmModeSet(sprGrp, memberNum, 1);
        HuSprAnmSet(sprGrp, memberNum, value, 0);
        HuSprPriSet(sprGrp, memberNum, 0x2010U);
        HuSprAttrSet(sprGrp, memberNum, 0x1000);
        memberNum++;

        if (D_80102C48_shared_board != 0) {
            pos.x = GwPlayer[player].player_obj->coords.x;
            pos.y = GwPlayer[player].player_obj->coords.y + 30.0f;
            pos.z = GwPlayer[player].player_obj->coords.z;
            MBCamera3Dto2D(&pos, screenPos);
            HuSprPosSet(sprGrp, 0, screenPos[0], screenPos[1]);
        } else {
            HuSprPosSet(sprGrp, 0, mbCoinChangePosTbl[player][0], mbCoinChangePosTbl[player][1]);
        }

        digitX = (memberNum - 2);
        digitX = -(digitX * 8);

        for (i = 1; i < memberNum; i++) {
            HuSprPosSet(sprGrp, i, digitX, 0);
            digitX += 16;
        }

        for (; memberNum < 6; memberNum++) {
            HuSprAttrSet(sprGrp, memberNum, 0x8000);
        }
    }
}

// Show it over the player's status box.
void MBCoinChangeStatusCreate(s32 player, s32 coins) {
    D_80102C48_shared_board = 0;
    sMBCoinChangeExec(player, coins);
}

// Show it over the player on the board.
void MBCoinChangeCreate(s32 player, s32 coins) {
    D_80102C48_shared_board = 1;
    sMBCoinChangeExec(player, coins);
}
