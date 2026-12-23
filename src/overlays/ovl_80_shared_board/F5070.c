// The floating "+3" / "-3" coin change display above a player or status box.

#include "common.h"
#include "FA250.h"

#define UNK_SIZE 4
#define UNK_SIZE2 2

extern f32 mbCoinChangePosTbl[UNK_SIZE][UNK_SIZE2];
extern s16 mbCoinChangeSpr[UNK_SIZE];
extern u8 mbCoinChangeOverPlayerF;
extern s16 mbCoinChangeSprRes[UNK_SIZE][UNK_SIZE2];
extern omObjData *mbCoinChangeObj[UNK_SIZE];

static void MBCoinChangeKill(s32 arg0);

// Bob the number up or down, then squash it flat and remove it after 30 frames.
static void sMBCoinChangeMain(omObjData *obj) {
    Vec pos;
    f32 screenPos[2];
    s32 i;

    if (mbCoinChangeOverPlayerF != 0) {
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
        HuSprPosSet(mbCoinChangeSpr[obj->work[3]], 0, screenPos[0], (screenPos[1] + obj->trans.y));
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
            HuSprScaleSet(mbCoinChangeSpr[obj->work[3]], i, obj->scale.x, obj->scale.y);
        }
    } else if (obj->work[0] >= 22) {
        obj->scale.y -= 0.3f;
        if (obj->scale.y < 0.0f) {
            obj->scale.y = 0.0f;
        }

        for (i = 1; i < obj->work[1]; i++) {
            HuSprScaleSet(mbCoinChangeSpr[obj->work[3]], i, obj->scale.x, obj->scale.y);
        }
    }

    if (obj->work[0] >= 30) {
        MBCoinChangeKill(obj->work[3]);
        return;
    }

    obj->work[0]++;
}

// Mark every player's coin change display as unused. Run at board setup.
void MBCoinChangeInit(void) {
    s32 i, j;

    for (i = 0; i < UNK_SIZE; i++) {
        mbCoinChangeSpr[i] = -1;
        mbCoinChangeObj[i] = 0;
        for (j = 0; j < UNK_SIZE2; j++) {
            mbCoinChangeSprRes[i][j] = -1;
        }
    }
}

// Delete one player's coin change sprites and object, if any.
static void MBCoinChangeKill(s32 player) {
    s32 i;

    if (mbCoinChangeSpr[player] != -1) {
        HuSprGrpKill(mbCoinChangeSpr[player]);
        mbCoinChangeSpr[player] = -1;
    }
    if (mbCoinChangeObj[player] != 0) {
        omDelObj(mbCoinChangeObj[player]);
        mbCoinChangeObj[player] = 0;
    }

    for (i = 0; i < UNK_SIZE2; i++) {
        if (mbCoinChangeSprRes[player][i] != -1) {
            HuSprKill(mbCoinChangeSprRes[player][i]);
            mbCoinChangeSprRes[player][i] = -1;
        }
    }
}

// Delete every coin change display. Run when the board closes.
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
    if (mbCoinChangeSpr[player] == -1) {
        if (value < -999) {
            value = -999;
        }
        if (value > 999) {
            value = 999;
        }
        mbCoinChangeObj[player] = omAddObj(-0x8000, 0, 0, -1, sMBCoinChangeMain);
        mbCoinChangeObj[player]->work[0] = 0;
        mbCoinChangeObj[player]->rot.x = value;
        mbCoinChangeObj[player]->trans.y = 0.0f;
        mbCoinChangeObj[player]->scale.x = 1.0f;
        mbCoinChangeObj[player]->scale.y = 2.0f;
        mbCoinChangeObj[player]->work[3] = player;
        mbCoinChangeObj[player]->work[1] = 6;
        mbCoinChangeSpr[player] = sprGrp = HuSprGrpCreate(6, 5);
        file = DataRead(0x00130112);
        mbCoinChangeSprRes[player][0] = HuSprResRead(file);
        DataClose(file);

        if (value > 0) {
            file = DataRead(0x00130213);
        } else {
            file = DataRead(0x00130214);
        }

        mbCoinChangeSprRes[player][1] = HuSprResRead(file);
        DataClose(file);
        HuSprResSet(sprGrp, 1, mbCoinChangeSprRes[player][0], 0);
        HuSprPriSet(sprGrp, 1, 0x2010U);
        HuSprAttrSet(sprGrp, 1, 0x1000);

        memberNum = 2;
        HuSprResSet(sprGrp, 2, mbCoinChangeSprRes[player][1], 0);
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
            HuSprResSet(sprGrp, memberNum, mbCoinChangeSprRes[player][1], 0);
            HuSprAnmModeSet(sprGrp, memberNum, 1);
            HuSprAnmSet(sprGrp, memberNum, (value / 100), 0);
            HuSprPriSet(sprGrp, memberNum, 0x2010);
            HuSprAttrSet(sprGrp, memberNum, 0x1000);
            memberNum++;
        }

        if (value >= 10) {
            HuSprResSet(sprGrp, memberNum, mbCoinChangeSprRes[player][1], 0);
            HuSprAnmModeSet(sprGrp, memberNum, 1);
            HuSprAnmSet(sprGrp, memberNum, ((value / 10) % 10), 0);
            HuSprPriSet(sprGrp, memberNum, 0x2010U);
            HuSprAttrSet(sprGrp, memberNum, 0x1000);
            memberNum += 1;
        }

        value = value % 10;

        HuSprResSet(sprGrp, memberNum, mbCoinChangeSprRes[player][1], 0);
        HuSprAnmModeSet(sprGrp, memberNum, 1);
        HuSprAnmSet(sprGrp, memberNum, value, 0);
        HuSprPriSet(sprGrp, memberNum, 0x2010U);
        HuSprAttrSet(sprGrp, memberNum, 0x1000);
        memberNum++;

        if (mbCoinChangeOverPlayerF != 0) {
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
    mbCoinChangeOverPlayerF = 0;
    sMBCoinChangeExec(player, coins);
}

// Show it over the player on the board.
void MBCoinChangeCreate(s32 player, s32 coins) {
    mbCoinChangeOverPlayerF = 1;
    sMBCoinChangeExec(player, coins);
}
