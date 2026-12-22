#include "common.h"
#include "FA250.h"

// // The floating "+3" / "-3" coin change display above a player or status box.

#define UNK_SIZE 4
#define UNK_SIZE2 2

extern f32 mbCoinChangePosTbl[UNK_SIZE][UNK_SIZE2];
extern s16 D_80102C20_shared_board[UNK_SIZE];
extern u8 D_80102C48_shared_board;
extern s16 D_80102C28_shared_board[UNK_SIZE][UNK_SIZE2];
extern omObjData *D_80102C38_shared_board[UNK_SIZE];

static void MBCoinChangeKill(s32 arg0);

// // Bob the number up or down, then squash it flat and remove it after 30 frames.
static void sMBCoinChangeMain(omObjData *arg0) {
    Vec sp10;
    f32 sp20[2];
    s32 i;

    if (D_80102C48_shared_board != 0) {
        sp10.x = GwPlayer[arg0->work[3]].player_obj->coords.x;
        sp10.y = GwPlayer[arg0->work[3]].player_obj->coords.y + 30.0f;
        sp10.z = GwPlayer[arg0->work[3]].player_obj->coords.z;
        MBCamera3Dto2D(&sp10, sp20);
    } else {
        sp20[0] = mbCoinChangePosTbl[arg0->work[3]][0];
        sp20[1] = mbCoinChangePosTbl[arg0->work[3]][1];
    }

    if (arg0->work[0] < 10) {
        if (arg0->rot.x > 0.0f) {
            arg0->trans.y -= 1.5f;
        } else {
            arg0->trans.y += 1.5f;
        }
        func_80054904_main(D_80102C20_shared_board[arg0->work[3]], 0, sp20[0], (sp20[1] + arg0->trans.y));
    } else if (arg0->work[0] >= 0x18U) {
        arg0->scale.x += 0.4f;
        arg0->scale.y -= 0.3f;

        if (arg0->scale.x < 0.0f) {
            arg0->scale.x = 0.0f;
        }
        if (arg0->scale.y < 0.0f) {
            arg0->scale.y = 0.0f;
        }

        for (i = 1; i < arg0->work[1]; i++) {
            HuSprScaleSet(D_80102C20_shared_board[arg0->work[3]], i, arg0->scale.x, arg0->scale.y);
        }
    } else if (arg0->work[0] >= 22) {
        arg0->scale.y -= 0.3f;
        if (arg0->scale.y < 0.0f) {
            arg0->scale.y = 0.0f;
        }

        for (i = 1; i < arg0->work[1]; i++) {
            HuSprScaleSet(D_80102C20_shared_board[arg0->work[3]], i, arg0->scale.x, arg0->scale.y);
        }
    }

    if (arg0->work[0] >= 30) {
        MBCoinChangeKill(arg0->work[3]);
        return;
    }

    arg0->work[0]++;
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

static void MBCoinChangeKill(s32 arg0) {
    s32 i;

    if (D_80102C20_shared_board[arg0] != -1) {
        HuSprGrpKill(D_80102C20_shared_board[arg0]);
        D_80102C20_shared_board[arg0] = -1;
    }
    if (D_80102C38_shared_board[arg0] != 0) {
        omDelObj(D_80102C38_shared_board[arg0]);
        D_80102C38_shared_board[arg0] = 0;
    }

    for (i = 0; i < UNK_SIZE2; i++) {
        if (D_80102C28_shared_board[arg0][i] != -1) {
            HuSprKill(D_80102C28_shared_board[arg0][i]);
            D_80102C28_shared_board[arg0][i] = -1;
        }
    }
}

void MBCoinChangeKillAll(void) {
    s32 i;

    for (i = 0; i < UNK_SIZE; i++) {
        MBCoinChangeKill(i);
    }
}

// // Build the sprites: coin icon, sign and up to three digits (amount limited to +-999).
static void sMBCoinChangeExec(s32 player, s32 amount) {
    Vec sp18;
    f32 sp28[2];
    omObjData *temp_v0;
    omObjData **temp_v1;
    s16 temp_v0_2;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    void *temp_v0_3;
    s32 i;

    var_s3 = amount;
    if (D_80102C20_shared_board[player] == -1) {
        if (var_s3 < -999) {
            var_s3 = -999;
        }
        if (var_s3 > 999) {
            var_s3 = 999;
        }
        D_80102C38_shared_board[player] = omAddObj(-0x8000, 0, 0, -1, sMBCoinChangeMain);
        D_80102C38_shared_board[player]->work[0] = 0;
        D_80102C38_shared_board[player]->rot.x = var_s3;
        D_80102C38_shared_board[player]->trans.y = 0.0f;
        D_80102C38_shared_board[player]->scale.x = 1.0f;
        D_80102C38_shared_board[player]->scale.y = 2.0f;
        D_80102C38_shared_board[player]->work[3] = player;
        D_80102C38_shared_board[player]->work[1] = 6;
        D_80102C20_shared_board[player] = temp_v0_2 = HuSprGrpCreate(6, 5);
        temp_v0_3 = DataRead(0x00130112);
        D_80102C28_shared_board[player][0] = func_80055810_main(temp_v0_3);
        DataClose(temp_v0_3);

        if (var_s3 > 0) {
            temp_v0_3 = DataRead(0x00130213);
        } else {
            temp_v0_3 = DataRead(0x00130214);
        }

        D_80102C28_shared_board[player][1] = func_80055810_main(temp_v0_3);
        DataClose(temp_v0_3);
        func_80055024_main(temp_v0_2, 1, D_80102C28_shared_board[player][0], 0);
        HuSprPriSet(temp_v0_2, 1, 0x2010U);
        HuSprAttrSet(temp_v0_2, 1, 0x1000);

        var_s2 = 2;
        func_80055024_main(temp_v0_2, 2, D_80102C28_shared_board[player][1], 0);
        func_800550F4_main(temp_v0_2, 2, 1);

        if (var_s3 > 0) {
            func_80055140_main(temp_v0_2, var_s2, 0xA, 0);
        } else {
            func_80055140_main(temp_v0_2, var_s2, 0xB, 0);
        }

        HuSprPriSet(temp_v0_2, var_s2, 0x2010);
        HuSprAttrSet(temp_v0_2, var_s2, 0x1000);

        var_s2++;
        var_s3 = (var_s3 < 0) ? -var_s3 : var_s3;

        if (var_s3 >= 100) {
            func_80055024_main(temp_v0_2, var_s2, D_80102C28_shared_board[player][1], 0);
            func_800550F4_main(temp_v0_2, var_s2, 1);
            func_80055140_main(temp_v0_2, var_s2, (var_s3 / 100), 0);
            HuSprPriSet(temp_v0_2, var_s2, 0x2010);
            HuSprAttrSet(temp_v0_2, var_s2, 0x1000);
            var_s2++;
        }

        if (var_s3 >= 10) {
            func_80055024_main(temp_v0_2, var_s2, D_80102C28_shared_board[player][1], 0);
            func_800550F4_main(temp_v0_2, var_s2, 1);
            func_80055140_main(temp_v0_2, var_s2, ((var_s3 / 10) % 10), 0);
            HuSprPriSet(temp_v0_2, var_s2, 0x2010U);
            HuSprAttrSet(temp_v0_2, var_s2, 0x1000);
            var_s2 += 1;
        }

        var_s3 = var_s3 % 10;

        func_80055024_main(temp_v0_2, var_s2, D_80102C28_shared_board[player][1], 0);
        func_800550F4_main(temp_v0_2, var_s2, 1);
        func_80055140_main(temp_v0_2, var_s2, var_s3, 0);
        HuSprPriSet(temp_v0_2, var_s2, 0x2010U);
        HuSprAttrSet(temp_v0_2, var_s2, 0x1000);
        var_s2++;

        if (D_80102C48_shared_board != 0) {
            sp18.x = GwPlayer[player].player_obj->coords.x;
            sp18.y = GwPlayer[player].player_obj->coords.y + 30.0f;
            sp18.z = GwPlayer[player].player_obj->coords.z;
            MBCamera3Dto2D(&sp18, sp28);
            func_80054904_main(temp_v0_2, 0, sp28[0], sp28[1]);
        } else {
            func_80054904_main(temp_v0_2, 0, mbCoinChangePosTbl[player][0], mbCoinChangePosTbl[player][1]);
        }

        var_s1 = (var_s2 - 2);
        var_s1 = -(var_s1 * 8);

        for (i = 1; i < var_s2; i++) {
            func_80054904_main(temp_v0_2, i, var_s1, 0);
            var_s1 += 16;
        }

        for (; var_s2 < 6; var_s2++) {
            HuSprAttrSet(temp_v0_2, var_s2, 0x8000);
        }
    }
}

// // Show it over the player's status box.
void MBCoinChangeStatusCreate(s32 arg0, s32 arg1) {
    D_80102C48_shared_board = 0;
    sMBCoinChangeExec(arg0, arg1);
}

// // Show it over the player on the board.
void MBCoinChangeCreate(s32 player, s32 coins) {
    D_80102C48_shared_board = 1;
    sMBCoinChangeExec(player, coins);
}
