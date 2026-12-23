#include "common.h"
#include "ovl_81.h"

extern struct Name81Point *mbdStatusSprPosTbl[];

extern s16 mbdStatusMoveTime;
extern f32 mbdStatusAnimCnt;
extern Vec2f mbdStatusAnimPos;
extern Vec2f mbdStatusAnimVel;

void sMBDCoinTakeMain(omObjData *obj);

typedef struct MbdStatusPanel {
    /* 0x00 */ u8 flags;
    /* 0x01 */ s8 prevStars;
    /* 0x02 */ s16 prevCoins;
    /* 0x04 */ s16 group;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ s16 state;
    /* 0x0a */ char unk0A[2];
    /* 0x0c */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 destX;
    /* 0x18 */ f32 destY;
    /* 0x1c */ f32 velX;
    /* 0x20 */ f32 velY;
    /* 0x24 */ f32 accelX;
    f32 accelY;
    /* 0x2c */ omObjData *unk2C;
    /* 0x30 */ char unk30[4];
    /* 0x34 */ s16 numSpr;
    /* 0x36 */ char unk36[4];
    /* 0x3a */ s16 frontSpr[11];
    /* 0x50 */ s16 backSpr[11];
    /* 0x66 */ char unk66[4];
    /* 0x6a */ s8 frontCost;
    /* 0x6b */ s8 backCost;
} MbdStatusPanel; // sizeof 0x6C
extern MbdStatusPanel mbdStatusData[];
extern omObjData *mbdStatusMoveObj[];

extern s32 mbdStatusValueUpdateF;
extern s32 mbdStatusFlag;
extern s16 mbdStatusAnimTimer1;
extern s16 mbdStatusAnimTimer2;

void MBDCoinTakeCreateSound(s32 playerIndex, s32 coinAmount, s32 soundF);

void MBDPlayerCoinAdd(s32 playerNo, s32 amount);

typedef struct Name81Point {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} Name81Point;
extern Name81Point mbdStatusPosTbl[];
extern Name81Point mbdStatusIconPosTbl1[];
extern Name81Point mbdStatusIconPosTbl2[];
void MBDStatusPosSet(s32 playerNo, s16 x, s16 y);

void sMBDStatusKill(s32 playerNo);
void MBDStatusGfxKill(void);
extern Process *mbdStatusProc;

void MBDStatusScaleSet(s32 index, f32 x, f32 y);

extern s16 mbdStatusSprFiles[];

void MBDStatusGfxLoad(void);
extern s32 mbdStatusCharFileTbl[];
void MBDStatusSprInit(s32);
void sMBDStatusMain(void);

extern s8 mbdStatusPartSprTbl[][3];

extern s8 mbdStatusPartSprTbl[][3];

extern s32 mbdStatusPartnerFileTbl[];

extern Vec2f mbdStatusAnimAccel;
void sMBDStatusValueUpdate(s32 playerNo);

extern Name81Point *mbdStatusOrderPosTbl[];
extern u8 mbdStatusMoveSlotTbl[];

// Redraw a player's coin and star numbers when they change.
void sMBDStatusValueUpdate(s32 playerNo) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerNo);
    MbdStatusPanel *panel = &mbdStatusData[playerNo];
    u8 digits[3];
    s32 numDigits;
    s32 i;

    if (mbdStatusValueUpdateF != 0) {
        if (panel->prevCoins != GwPlayer[playerNo].coin) {
            digits[0] = GwPlayer[playerNo].coin / 100;
            digits[1] = GwPlayer[playerNo].coin / 10 % 10;
            digits[2] = GwPlayer[playerNo].coin % 10;
            numDigits = (digits[0] != 0 || digits[1] != 0) ? (digits[0] != 0 ? 3 : 2) : 1;
            if (numDigits == 1) {
                HuSprAttrSet(panel->group, 5, 0x8000);
                digits[1] = digits[2];
            } else {
                HuSprAttrReset(panel->group, 5, 0x8000);
            }
            if (digits[0] == 0) {
                digits[0] = 10;
            }
            for (i = 0; i < 3; i++) {
                HuSprAnmSet(panel->group, i + 3, digits[i], 0);
                HuSprAnmModeSet(panel->group, i + 3, 1);
            }
            panel->prevCoins = GwPlayer[playerNo].coin;
        }
        if (panel->prevStars != GwPlayer[playerNo].star) {
            if (GwPlayer[playerNo].star >= 5) {
                HuSprAnmSet(panel->group, 2, 5, 0);
            } else {
                HuSprAnmSet(panel->group, 2, GwPlayer[playerNo].star, 0);
            }
            HuSprAnmModeSet(panel->group, 2, 1);
            panel->prevStars = GwPlayer[playerNo].star;
        }
        if (player->stats.partners.frontID != -1) {
            HuSprAnmSet(panel->group, 0xC, player->stats.partners.frontHp, 0);
            HuSprAnmSet(panel->group, 0xD, player->stats.partners.frontPower, 0);
            HuSprAnmSet(panel->group, 0xE, 0xC, 0);
            if (player->stats.partners.frontCost >= 10) {
                HuSprAnmSet(panel->group, 0xF, (s8)(player->stats.partners.frontCost / 10), 0);
                HuSprAnmSet(panel->group, 0x10, (s8)(player->stats.partners.frontCost % 10), 0);
                if (panel->frontCost != player->stats.partners.frontCost && mbdStatusFlag != 0) {
                    for (i = 0; i < 3; i++) {
                        HuSprPosSet(panel->group, i + 0xE, mbdStatusIconPosTbl1[i].x, -mbdStatusIconPosTbl1[i].y);
                    }
                }
            } else {
                HuSprAnmSet(panel->group, 0xF, player->stats.partners.frontCost, 0);
                HuSprAttrSet(panel->group, 0x10, 0x8000);
                if (panel->frontCost != player->stats.partners.frontCost && mbdStatusFlag != 0) {
                    for (i = 0; i < 3; i++) {
                        HuSprPosSet(panel->group, i + 0xE, mbdStatusIconPosTbl2[i].x, -mbdStatusIconPosTbl2[i].y);
                    }
                }
            }
            panel->frontCost = player->stats.partners.frontCost;
            for (i = 5; i < 10; i++) {
                HuSprAnmModeSet(panel->group, i + 7, 1);
            }
        }
        if (player->stats.partners.backID != -1) {
            HuSprAnmSet(panel->group, 0x17, player->stats.partners.backHp, 0);
            HuSprAnmSet(panel->group, 0x18, player->stats.partners.backPower, 0);
            HuSprAnmSet(panel->group, 0x19, 0xC, 0);
            if (player->stats.partners.backCost >= 10) {
                HuSprAnmSet(panel->group, 0x1A, (s8)(player->stats.partners.backCost / 10), 0);
                HuSprAnmSet(panel->group, 0x1B, (s8)(player->stats.partners.backCost % 10), 0);
                if (panel->backCost != player->stats.partners.backCost && mbdStatusFlag != 0) {
                    for (i = 0; i < 3; i++) {
                        HuSprPosSet(panel->group, i + 0x19, mbdStatusIconPosTbl1[i].x, mbdStatusIconPosTbl1[i].y);
                    }
                }
            } else {
                HuSprAnmSet(panel->group, 0x1A, player->stats.partners.backCost, 0);
                HuSprAttrSet(panel->group, 0x1B, 0x8000);
                if (panel->backCost != player->stats.partners.backCost && mbdStatusFlag != 0) {
                    for (i = 0; i < 3; i++) {
                        HuSprPosSet(panel->group, i + 0x19, mbdStatusIconPosTbl2[i].x, mbdStatusIconPosTbl2[i].y);
                    }
                }
            }
            panel->backCost = player->stats.partners.backCost;
            for (i = 5; i < 10; i++) {
                HuSprAnmModeSet(panel->group, i + 0x12, 1);
            }
        }
    }
    if (player->stats.prize.hatenaPrize == 2) {
        HuSprAttrReset(panel->group, 0x11, 0x8000);
    } else {
        HuSprAttrSet(panel->group, 0x11, 0x8000);
    }
    if (player->stats.prize.redPrize == 2) {
        HuSprAttrReset(panel->group, 0x1C, 0x8000);
    } else {
        HuSprAttrSet(panel->group, 0x1C, 0x8000);
    }
}

// Hide every status sprite.
void MBDStatusAllSprHide(void) {
    MbdStatusPanel *panel;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        panel = &mbdStatusData[i];
        for (j = 0; j < 29; j++) {
            HuSprAttrSet(panel->group, j, 0x8000);
        }
    }
}

// Per-frame update of the status panels.
void sMBDStatusMain(void) {
    MbdStatusPanel *panel;
    s32 i;
    s32 j;

    while (TRUE) {
        if (HmfPauseF == 0) {
            for (i = 0; i < 2; i++) {
                panel = &mbdStatusData[i];
                if (panel->flags & 1) {
                    for (j = 0; j < 29; j++) {
                        HuSprAttrSet(panel->group, j, 0x8000);
                    }
                    continue;
                }
                for (j = 0; j < 29; j++) {
                    if (j >= 7 && j < 18) {
                        if (GwPlayer[i].stats.partners.frontID != -1) {
                            goto show;
                        }
                    } else if (j >= 18 && j < 29) {
                        if (GwPlayer[i].stats.partners.backID != -1) {
                            goto show;
                        }
                    } else {
                        switch (j) {
                            case 6:
                                if (GwPlayer[i].stat & 1) {
                                    goto show;
                                }
                                break;
                            case 5:
                                if (GwPlayer[i].coin >= 10) {
                                    goto show;
                                }
                                break;
                            default:
                                goto show;
                        }
                    }
                    continue;
                show:
                    HuSprAttrReset(panel->group, j, 0x8000);
                }
                sMBDStatusValueUpdate(i);
                if (panel->state > 0) {
                    panel->state--;
                    panel->x += panel->velX;
                    panel->y += panel->velY;
                    panel->velX += panel->accelX;
                    panel->velY += panel->accelY;
                } else if (panel->state == -1) {
                    panel->state = -2;
                } else if (panel->state != -2) {
                    panel->x = panel->destX;
                    panel->y = panel->destY;
                    panel->state = -1;
                }
                HuSprPosSet(panel->group, 0, (s32)(panel->x + 0.5f) + 0x30, (s32)(panel->y + 0.5f) + 0x18);
            }
            if (mbdStatusAnimTimer1 != -1) {
                mbdStatusAnimCnt -= 1.0f;
                if (mbdStatusAnimCnt < 1.0f) {
                    mbdStatusAnimCnt = 1.0f;
                }
                HuSprScaleSet(mbdStatusAnimTimer1, 0, mbdStatusAnimCnt, mbdStatusAnimCnt);
                if (mbdStatusMoveTime > 0) {
                    mbdStatusMoveTime--;
                    mbdStatusAnimPos.x += mbdStatusAnimVel.x;
                    mbdStatusAnimPos.y += mbdStatusAnimVel.y;
                    mbdStatusAnimVel.x += mbdStatusAnimAccel.x;
                    mbdStatusAnimVel.y += mbdStatusAnimAccel.y;
                    HuSprPosSet(mbdStatusAnimTimer1, 0, mbdStatusAnimPos.x, mbdStatusAnimPos.y);
                }
            }
        }
        HuPrcVSleep();
    }
}

// Create the character face on a status panel.
void MBDStatusCharSprCreate(s32 playerNo) {
    s16 group;

    group = mbdStatusData[playerNo].group;
    HuSprResSet(group, 1, mbdStatusSprFiles[playerNo + 1], 0);
    HuSprAnmModeSet(group, 1, 0);
    HuSprPriSet(group, 1, ((playerNo * 5) + 0x4790));
    HuSprAttrSet(group, 1, 0);
    HuSprPosSet(group, 1, mbdStatusSprPosTbl[playerNo][1].x, mbdStatusSprPosTbl[playerNo][1].y);
    if (playerNo != 0 && GwPlayer[playerNo].chr != 1 && GwPlayer[playerNo].chr != 6) {
        HuSprAttrSet(group, 1, 1);
    }
}

// Create the icon on a status panel.
void MBDStatusIconSprCreate(s32 playerNo) {
    s16 group = mbdStatusData[playerNo].group;

    HuSprResSet(group, 2, mbdStatusSprFiles[3], 0);
    HuSprPriSet(group, 2, (playerNo * 5) + 0x4790);
    HuSprAttrSet(group, 2, 0);
    HuSprZRotSet(group, 2, 0.0f);
    HuSprPosSet(group, 2, mbdStatusSprPosTbl[playerNo][2].x, mbdStatusSprPosTbl[playerNo][2].y);
    HuSprAnmSpeedSet(group, 2, 0.0f);
    HuSprAlphaSet(group, 2, 0x100);
}

// Create the number sprites of a status panel.
void MBDStatusNumSprCreate(s32 playerNo) {
    MbdStatusPanel *panel = &mbdStatusData[playerNo];
    s16 group;
    void *data;
    s32 i;

    panel->prevCoins = -1;
    panel->prevStars = -1;
    data = DataRead(0x1300CF);
    panel->numSpr = HuSprResRead(data);
    group = panel->group;
    for (i = 0; i < 3; i++) {
        HuSprResSet(group, i + 3, panel->numSpr, 0);
        HuSprAnmModeSet(group, i + 3, 1);
        HuSprAnmSet(group, i + 3, 0xA, 0);
        HuSprPriSet(group, i + 3, (playerNo * 5) + 0x4790);
        HuSprAttrSet(group, i + 3, 0);
        HuSprPosSet(group, i + 3, mbdStatusSprPosTbl[playerNo][i + 3].x, mbdStatusSprPosTbl[playerNo][i + 3].y);
    }
    DataClose(data);
}

// Create the panel background.
void MBDStatusBackSprCreate(s32 playerNo) {
    MbdStatusPanel *panel = &mbdStatusData[playerNo];
    s16 group = HuSprGrpCreate(0x1D, 2);

    panel->group = group;
    HuSprResSet(group, 0, mbdStatusSprFiles[0], 0);
    HuSprPriSet(group, 0, ((playerNo * 5) + 0x4790));
    HuSprAttrSet(group, 0, 0);
    HuSprPosSet(group, 0, 0, 0);
}

// Create the computer player mark.
void MBDStatusComSprCreate(s32 playerNo) {
    s16 group;

    group = mbdStatusData[playerNo].group;
    HuSprResSet(group, 6, mbdStatusSprFiles[5], 0);
    HuSprAnmModeSet(group, 6, 0);
    HuSprPriSet(group, 6, ((playerNo * 5) + 0x478E));
    HuSprAttrSet(group, 6, 0);
    HuSprPosSet(group, 6, mbdStatusSprPosTbl[playerNo][6].x, mbdStatusSprPosTbl[playerNo][6].y);
    if (!(GwPlayer[playerNo].stat & 1)) {
        HuSprAttrSet(group, 6, 0x8000);
    }
}

// Hide the front partner box if there is none.
void MBDStatusPartnerFrontHide(s32 player) {
    MbdStatusPanel *panel;
    s32 i;

    if (MBDGetPlayerStruct(player)->stats.partners.frontID == -1) {
        panel = &mbdStatusData[player];
        for (i = 0; i < 11; i++) {
            HuSprAttrSet(panel->group, i + 7, 0x8000);
        }
    }
}

// Create the sprites of a partner box.
void sMBDStatusPartnerSprSet(s32 playerNo, s32 id, s16 *sprites, s32 base) {
    s32 files[11] = { 0x1300D5, 0, 0x1300D2, 0x1300D3, 0x1300D4, 0x1300CF, 0x1300CF, 0x1300D0, 0x1300D0, 0x1300D0, 0x1300F6 };
    s16 group = mbdStatusData[playerNo].group;
    void *data;
    s32 i;

    for (i = 0; i < 11; i++) {
        if (i == 1) {
            if (playerNo != 0) {
                HuSprAttrSet(group, base + i, 1);
            } else {
                HuSprAttrReset(group, base + i, 1);
            }
            data = DataRead(mbdStatusPartnerFileTbl[id]);
            if (sprites[i] != -1) {
                HuSprKill(sprites[i]);
            }
            sprites[i] = HuSprResRead(data);
            DataClose(data);
        } else if (sprites[i] == -1) {
            data = DataRead(files[i]);
            sprites[i] = HuSprResRead(data);
            DataClose(data);
        }
        HuSprResSet(group, base + i, sprites[i], 0);
        HuSprAnmModeSet(group, base + i, 1);
        if (i == 0) {
            HuSprPriSet(group, base + i, playerNo * 5 + 0x4793);
        } else {
            HuSprPriSet(group, base + i, playerNo * 5 + 0x4792);
        }
        HuSprAttrReset(group, base + i, 0x8000);
        HuSprPosSet(group, base + i, mbdStatusSprPosTbl[playerNo][base + i].x, mbdStatusSprPosTbl[playerNo][base + i].y);
        if (i == 0) {
            HuSprAttrSet(group, base + i, 0x1000);
            HuSprAlphaSet(group, base + i, 0xA4);
        } else if (i == 10) {
            HuSprAttrSet(group, base + i, 0x1000);
        } else {
            HuSprAttrSet(group, base + i, 0);
        }
        if (i == 10) {
            HuSprAttrSet(group, base + i, 0x8000);
            HuSprColorSet(group, base + i, 0, 0xFF, 0);
            HuSprAlphaSet(group, base + i, 0xC0);
        }
    }
}

void MBDStatusPartnerFrontHide(s32 player);

// Refresh the front partner box.
void MBDStatusPartnerFrontSet(s32 player) {
    GW_PLAYER *gp = MBDGetPlayerStruct(player);
    s16 group;
    s32 i;

    MBDStatusPartnerFrontHide(player);
    if (gp->stats.prize.gamblePrize == -1) {
        return;
    }
    mbdStatusData[player].frontCost = -1;
    sMBDStatusPartnerSprSet(player, gp->stats.prize.gamblePrize, mbdStatusData[player].frontSpr, 7);
    group = mbdStatusData[player].group;
    HuSprAnmSet(group, 0xC, gp->stats.prize.bluePrize, 0);
    HuSprAnmSet(group, 0xD, gp->stats.prize.itemPrize, 0);
    HuSprAnmSet(group, 0xE, 0xC, 0);
    if (gp->stats.prize.kupaPrize >= 10) {
        HuSprAnmSet(group, 0xF, (s8)(gp->stats.prize.kupaPrize / 10), 0);
        HuSprAnmSet(group, 0x10, (s8)(gp->stats.prize.kupaPrize % 10), 0);
        for (i = 0; i < 3; i++) {
            HuSprPosSet(group, i + 0xE, mbdStatusIconPosTbl1[i].x, -mbdStatusIconPosTbl1[i].y);
        }
    } else {
        HuSprAnmSet(group, 0xF, gp->stats.prize.kupaPrize, 0);
        HuSprAttrSet(group, 0x10, 0x8000);
        for (i = 0; i < 3; i++) {
            HuSprPosSet(group, i + 0xE, mbdStatusIconPosTbl2[i].x, -mbdStatusIconPosTbl2[i].y);
        }
    }
}

// Hide the back partner box if there is none.
void MBDStatusPartnerBackHide(s32 player) {
    MbdStatusPanel *panel;
    s32 i;

    if (MBDGetPlayerStruct(player)->stats.partners.backID == -1) {
        panel = &mbdStatusData[player];
        for (i = 0; i < 11; i++) {
            HuSprAttrSet(panel->group, i + 18, 0x8000);
        }
    }
}

void sMBDStatusPartnerSprSet(s32, s32, s16 *, s32);

// Refresh the back partner box.
void MBDStatusPartnerBackSet(s32 player) {
    GW_PLAYER *gp = MBDGetPlayerStruct(player);
    s16 group;
    s32 i;

    MBDStatusPartnerBackHide(player);
    if (gp->stats.partners.backID == -1) {
        return;
    }
    mbdStatusData[player].backCost = -1;
    sMBDStatusPartnerSprSet(player, gp->stats.partners.backID, mbdStatusData[player].backSpr, 0x12);
    group = mbdStatusData[player].group;
    HuSprAnmSet(group, 0x17, gp->stats.partners.backHp, 0);
    HuSprAnmSet(group, 0x18, gp->stats.partners.backPower, 0);
    HuSprAnmSet(group, 0x19, 0xC, 0);
    if (gp->stats.partners.backCost >= 10) {
        HuSprAnmSet(group, 0x1A, (s8)(gp->stats.partners.backCost / 10), 0);
        HuSprAnmSet(group, 0x1B, (s8)(gp->stats.partners.backCost % 10), 0);
        for (i = 0; i < 3; i++) {
            HuSprPosSet(group, i + 0x19, mbdStatusIconPosTbl1[i].x, mbdStatusIconPosTbl1[i].y);
        }
    } else {
        HuSprAnmSet(group, 0x1A, gp->stats.partners.backCost, 0);
        HuSprAttrSet(group, 0x1B, 0x8000);
        for (i = 0; i < 3; i++) {
            HuSprPosSet(group, i + 0x19, mbdStatusIconPosTbl2[i].x, mbdStatusIconPosTbl2[i].y);
        }
    }
}

// Load the status panel pictures.
void MBDStatusGfxLoad(void) {
    s16 *sprites = mbdStatusSprFiles;
    void *data;
    s32 i;

    data = DataRead(0x1300D6);
    sprites[0] = HuSprResRead(data);
    DataClose(data);
    for (i = 0; i < 2; i++) {
        data = DataRead(mbdStatusCharFileTbl[i * 8 + GwPlayer[i].chr]);
        sprites[i + 1] = HuSprResRead(data);
        DataClose(data);
    }
    data = DataRead(0x1300D7);
    sprites[3] = HuSprResRead(data);
    DataClose(data);
    data = DataRead(0x1300D1);
    sprites[5] = HuSprResRead(data);
    DataClose(data);
}

// Free the status panel pictures.
void MBDStatusGfxKill(void) {
    s16 *sprites = mbdStatusSprFiles;
    s32 i;

    HuSprKill(sprites[0]);
    for (i = 0; i < 2; i++) {
        HuSprKill(sprites[i + 1]);
    }
    HuSprKill(sprites[3]);
    HuSprKill(sprites[5]);
}

void sMBDStatusValueUpdate(s32 playerNo);

// Set up one player's status panel.
void MBDStatusSprInit(s32 playerNo) {
    MbdStatusPanel *panel = &mbdStatusData[playerNo];
    s32 i;

    panel->flags = 0;
    panel->prevCoins = -1;
    panel->prevStars = -1;
    MBDStatusBackSprCreate(playerNo);
    MBDStatusPosSet(playerNo, mbdStatusPosTbl[playerNo].x, mbdStatusPosTbl[playerNo].y);
    MBDStatusCharSprCreate(playerNo);
    MBDStatusIconSprCreate(playerNo);
    MBDStatusNumSprCreate(playerNo);
    MBDStatusComSprCreate(playerNo);
    for (i = 0; i < 11; i++) {
        panel->frontSpr[i] = -1;
        panel->backSpr[i] = -1;
    }
    panel->frontCost = -1;
    panel->backCost = -1;
    MBDStatusPartnerFrontSet(playerNo);
    MBDStatusPartnerBackSet(playerNo);
    sMBDStatusValueUpdate(playerNo);
    mbdStatusMoveObj[playerNo] = NULL;
    panel->unk2C = NULL;
}

// Set up the status panels.
void MBDStatusInit(void) {
    s32 i;

    MBDStatusGfxLoad();
    for (i = 0; i < 2; i++) {
        MBDStatusSprInit(i);
    }
    mbdStatusProc = omAddPrcObj(sMBDStatusMain, 0, 0x2000, 0);
    omPrcSetStatBit(mbdStatusProc, 0x80);
    mbdStatusAnimTimer1 = mbdStatusAnimTimer2 = -1;
}

// Remove one status panel.
void sMBDStatusKill(s32 playerNo) {
    MbdStatusPanel *panel = &mbdStatusData[playerNo];
    s32 i;

    HuSprKill(panel->numSpr);
    HuSprGrpKill(panel->group);
    for (i = 0; i < 11; i++) {
        if (panel->frontSpr[i] != -1) {
            HuSprKill(panel->frontSpr[i]);
        }
        if (panel->backSpr[i] != -1) {
            HuSprKill(panel->backSpr[i]);
        }
    }
    if (panel->unk2C != NULL) {
        omDelObj(panel->unk2C);
        panel->unk2C = NULL;
    }
    if (mbdStatusMoveObj[playerNo] != NULL) {
        omDelObj(mbdStatusMoveObj[playerNo]);
        mbdStatusMoveObj[playerNo] = NULL;
    }
}

// Remove all status panels.
void MBDStatusKillAll(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        sMBDStatusKill(i);
    }
    MBDStatusGfxKill();
    HuPrcKill(mbdStatusProc);
    MBDVsSprKill();
}

// Set where a status panel is.
void MBDStatusPosSet(s32 playerNo, s16 x, s16 y) {
    MbdStatusPanel *panel = &mbdStatusData[playerNo];

    panel->destX = x;
    panel->x = x;
    panel->destY = y;
    panel->y = y;
    panel->velX = panel->velY = 0;
    panel->state = -2;
    HuSprPosSet(panel->group, 0, x + 48, y + 24);
}

// Get where a status panel is.
void MBDStatusPosGet(s32 index, s16 *x, s16 *y) {
    MbdStatusPanel *panel = &mbdStatusData[index];

    *x = panel->x;
    *y = panel->y;
}

// Put a panel in a row of the position table.
void MBDStatusRowPosSet(s32 panelNo, s32 row) {
    MBDStatusPosSet(panelNo, mbdStatusPosTbl[row * 2 + panelNo].x, mbdStatusPosTbl[row * 2 + panelNo].y);
}

// Put a panel in a slot of the position table.
void MBDStatusSlotPosSet(s32 panelNo, s32 index) {
    MBDStatusPosSet(panelNo, mbdStatusPosTbl[index].x, mbdStatusPosTbl[index].y);
}

// Slide the status panels into a layout.
s32 MBDStatusMoveStart(s32 type) {
    u8 order[4];
    u8 teamA[4];
    u8 teamB[4];
    MbdStatusPanel *panel;
    u8 numA = 0;
    u8 numB = 0;
    u8 rank;
    s32 i;

    if (type == 2) {
        for (i = 0; i < 3; i++) {
            teamA[i] = i;
        }
        numA = 3;
        numB = 0;
        rank = 0;
        for (i = 0; i < numA; i++) {
            order[teamA[i]] = rank++;
        }
    }
    for (i = 0; i < 2; i++) {
        panel = &mbdStatusData[i];
        if (type >= 8 && type < 10 && i != type - 8) {
            continue;
        }
        if (type >= 10 && type < 12 && i != type - 10) {
            continue;
        }
        if (type >= 12 && type < 14 && i != type - 12) {
            continue;
        }
        switch (type) {
            case 0:
            case 8:
            case 9:
                MBDStatusPosSet(i, mbdStatusPosTbl[i + 2].x, mbdStatusPosTbl[i + 2].y);
                break;
        }
        panel->state = 19;
        switch (type) {
            case 14:
            case 15:
                panel->state = 5;
                goto setTarget;
            case 6:
            case 7:
                panel->state = 15;
            case 0:
            case 1:
            case 3:
            case 4:
            case 8:
            case 9:
            setTarget:
                panel->destX = mbdStatusPosTbl[mbdStatusMoveSlotTbl[type] + i].x;
                panel->destY = mbdStatusPosTbl[mbdStatusMoveSlotTbl[type] + i].y;
                break;
            case 2:
                panel->destX = mbdStatusOrderPosTbl[numA][order[i]].x;
                panel->destY = mbdStatusOrderPosTbl[numA][order[i]].y;
                panel->state = 9;
                break;
            case 5:
                if (panel->x >= 160.0f) {
                    panel->destX = panel->x + 1920.0f;
                } else {
                    panel->destX = panel->x - 1920.0f;
                }
                panel->destY = panel->y;
                panel->state = 19;
                break;
            case 10:
            case 11:
            case 12:
            case 13:
                panel->destX = mbdStatusPosTbl[mbdStatusMoveSlotTbl[type] + i].x;
                panel->destY = panel->y;
                break;
        }
        panel->velX = panel->accelX = (panel->destX - panel->x) * 2.0f / ((panel->state + 1) * (panel->state + 1));
        panel->velY = panel->accelY = (panel->destY - panel->y) * 2.0f / ((panel->state + 1) * (panel->state + 1));
        if (type == 5) {
            mbdStatusAnimVel.x = mbdStatusAnimAccel.x = 0.0f;
            mbdStatusAnimVel.y = mbdStatusAnimAccel.y = 2.0f;
            mbdStatusMoveTime = panel->state;
        }
    }
    if (type == 2 && numA != 5) {
        if (numA == 4 || numA == 0) {
            for (i = 0; i < 2; i++) {
                GwPlayer[i].group = i;
            }
        } else if (numA == 3) {
            for (i = 0; i < numA; i++) {
                GwPlayer[teamA[i]].group = 1;
            }
            for (i = 0; i < numB; i++) {
                GwPlayer[teamB[i]].group = 0;
            }
        } else {
            for (i = 0; i < numA; i++) {
                GwPlayer[teamA[i]].group = 0;
            }
            for (i = 0; i < numB; i++) {
                GwPlayer[teamB[i]].group = 1;
            }
        }
    }
    if (type >= 6 && type < 8) {
        for (i = 0; i < 2; i++) {
            if (i == type - 6) {
                GwPlayer[i].group = 0;
            } else {
                GwPlayer[i].group = 1;
            }
        }
    }
    return 0;
}

// TRUE while any box is still moving.
s32 MBDStatusMoveCheck(void) {
    s32 result = 0;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (mbdStatusData[i].state != -2) {
            result = 1;
        }
    }
    return result;
}

// Create the versus sprite.
void MBDVsSprCreate(void) {
    void *data;

    if (mbdStatusAnimTimer1 == -1) {
        mbdStatusAnimTimer1 = HuSprGrpCreate(1, 0);
        data = DataRead(0x130115);
        mbdStatusAnimPos.y = 158.0f;
        mbdStatusAnimTimer2 = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(mbdStatusAnimTimer1, 0, mbdStatusAnimTimer2, 0);
        HuSprPriSet(mbdStatusAnimTimer1, 0, 0x4780);
        HuSprAttrSet(mbdStatusAnimTimer1, 0, 0x1000);
        HuSprPosSet(mbdStatusAnimTimer1, 0, 0xA0, mbdStatusAnimPos.y);
        HuSprScaleSet(mbdStatusAnimTimer1, 0, 0.0f, 0.0f);
        mbdStatusAnimCnt = 10.0f;
        mbdStatusAnimPos.x = 160.0f;
        mbdStatusAnimVel.x = mbdStatusAnimVel.y = 0.0f;

        mbdStatusMoveTime = 0;
    }
}

// Create the versus sprite at a height.
void MBDVsSprCreateY(f32 x, f32 y) {
    void *data;

    if (mbdStatusAnimTimer1 == -1) {
        mbdStatusAnimTimer1 = HuSprGrpCreate(1, 5);
        data = DataRead(0x130261);
        mbdStatusAnimPos.y = y;
        mbdStatusAnimTimer2 = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(mbdStatusAnimTimer1, 0, mbdStatusAnimTimer2, 0);
        HuSprPriSet(mbdStatusAnimTimer1, 0, 0x4780);
        HuSprAttrSet(mbdStatusAnimTimer1, 0, 0x1000);
        HuSprPosSet(mbdStatusAnimTimer1, 0, 0xA0, mbdStatusAnimPos.y);
        HuSprScaleSet(mbdStatusAnimTimer1, 0, 0.0f, 0.0f);
        mbdStatusAnimCnt = 0.0f;
        mbdStatusAnimPos.x = x;
        mbdStatusAnimVel.x = mbdStatusAnimVel.y = 0.0f;
        mbdStatusMoveTime = 0;
    }
}

// Remove the versus sprite.
void MBDVsSprKill(void) {
    if (mbdStatusAnimTimer1 != -1) {
        HuSprGrpKill(mbdStatusAnimTimer1);
        mbdStatusAnimTimer1 = -1;
    }
    if (mbdStatusAnimTimer2 != -1) {
        HuSprKill(mbdStatusAnimTimer2);
        mbdStatusAnimTimer2 = -1;
    }
}

// Move coins to or from the player one at a time, with sounds.
void sMBDCoinTakeMain(omObjData *obj) {
    s32 playedF = 0;

    while (obj->scale.y <= 0.0f) {
        if (obj->trans.x > 0.0f) {
            MBDPlayerCoinAdd(obj->work[0], 1);
            if (((obj->work[3] != 0) & (playedF == 0)) && (obj->scale.z >= 3.0f)) {
                HuAudFXPlay(0x106);
                playedF = 1;
                obj->scale.z -= 3.0f;
            }
            obj->trans.x -= 1.0f;

        } else {
            MBDPlayerCoinAdd(obj->work[0], -1);
            obj->trans.x += 1.0f;
            if (obj->work[3] != 0) {
                if ((playedF == 0) && (obj->scale.z >= 3.0f)) {
                    HuAudFXPlay(0x109);
                    playedF = 1;
                    obj->scale.z -= 3.0f;
                }
                if ((obj->trans.x == 0.0f) || (GwPlayer[obj->work[0]].coin == 0)) {
                    HuAudFXPlay(0x10A);
                }
            }
        }

        if ((obj->trans.x == 0.0f) || (GwPlayer[obj->work[0]].coin == 0)) {
            mbdStatusMoveObj[obj->work[0]] = NULL;
            omDelObj(obj);
            return;
        }
        obj->scale.y += obj->scale.x;
    }

    obj->scale.y -= 1.0f;
    obj->scale.z += 2.0f;
}

// Give or take a player's coins one at a time (with sounds if soundF).
void MBDCoinTakeCreateSound(s32 playerIndex, s32 coinAmount, s32 soundF) {
    if (coinAmount != 0) {
        if (mbdStatusMoveObj[playerIndex] != NULL) {
            MBDPlayerCoinAdd(playerIndex, coinAmount);
            return;
        }

        if ((GwPlayer[playerIndex].coin == 0) && (coinAmount < 0)) {
            return;
        }

        mbdStatusMoveObj[playerIndex] = omAddObj(-0x8000, 0, 0, -1, sMBDCoinTakeMain);
        mbdStatusMoveObj[playerIndex]->work[0] = playerIndex;
        mbdStatusMoveObj[playerIndex]->trans.x = coinAmount;

        mbdStatusMoveObj[playerIndex]->scale.x = coinAmount > 0.0f ? (30.0f / coinAmount) : (30.0f / (0.0f - coinAmount));

        (mbdStatusMoveObj[playerIndex])->scale.y = 0.0f;
        (mbdStatusMoveObj[playerIndex])->scale.z = 3.0f;
        (mbdStatusMoveObj[playerIndex])->work[3] = soundF;
    }
}

// Give or take a player's coins one at a time, with sounds.
void MBDCoinTakeCreate(s32 playerIndex, s32 coinAmount) {
    MBDCoinTakeCreateSound(playerIndex, coinAmount, 1);
}

// Whether a player's coins are still counting up or down.
s32 MBDStatusFlagCheck(s32 playerNo) {
    return mbdStatusMoveObj[playerNo] != 0;
}

// Return 1 if the panels are shown, 0 if they are hidden.
s32 MBDStatusHideCheck(void) {
    if (mbdStatusData[0].flags & 1) {
        return FALSE;
    }
    return TRUE;
}

// toggle hide player UI bit on
void MBDStatusHideAll(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        mbdStatusData[i].flags |= 1;
    }
}

// toggle hide player UI bit off
void MBDStatusShowAll(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        mbdStatusData[i].flags &= ~1;
    }
}

// Set the size of a status panel.
void MBDStatusScaleSet(s32 index, f32 x, f32 y) {
    MbdStatusPanel *panel = &mbdStatusData[index];
    s32 i;

    for (i = 0; i < 29; i++) {
        HuSprScaleSet(panel->group, i, x, y);
    }
}

// Flip status panels away.
void MBDStatusFlipOut(s32 player) {
    f32 angle;
    s32 i;

    for (angle = 0.0f; angle <= 90.0f; angle += 15.0f) {
        for (i = 0; i < 2; i++) {
            if (player == -1 || player == i) {
                MBDStatusScaleSet(i, cosdf(angle), 1.0f);
            }
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        if (player == -1 || player == i) {
            MBDStatusScaleSet(i, 0.0f, 0.0f);
        }
    }
    HuPrcVSleep();
}

// Flip status panels back.
void MBDStatusFlipIn(s32 player) {
    f32 angle;
    s32 i;

    for (angle = 90.0f; angle >= 0.0f; angle -= 15.0f) {
        for (i = 0; i < 2; i++) {
            if (player == -1 || player == i) {
                MBDStatusScaleSet(i, cosdf(angle), 1.0f);
            }
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        if (player == -1 || player == i) {
            MBDStatusScaleSet(i, 1.0f, 1.0f);
        }
    }
    HuPrcVSleep();
}

// Move a partner box.
void MBDStatusPartnerPosSet(s32 playerNo, s16 x, s16 y, s32 type) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerNo);
    s32 base = 18;
    s32 i;
    s32 digit;
    s16 group;

    if (type == 0) {
        base = 7;
    }
    group = mbdStatusData[playerNo].group;
    for (i = base; i < base + 11; i++) {
        HuSprPosSet(group, i, x + mbdStatusSprPosTbl[playerNo][i].x, y + mbdStatusSprPosTbl[playerNo][i].y);
    }
    if (type == 0) {
        if (player->stats.prize.kupaPrize >= 10) {
            for (i = 0; i < 3; i++) {
                HuSprPosSet(group, base + (s16)(i + 7), x + mbdStatusIconPosTbl1[i].x, y - mbdStatusIconPosTbl1[i].y);
            }
        } else {
            for (i = 0; i < 3; i++) {
                HuSprPosSet(group, base + (s16)(i + 7), x + mbdStatusIconPosTbl2[i].x, y - mbdStatusIconPosTbl2[i].y);
            }
        }
    } else {
        if (player->stats.prize.battlePrize >= 10) {
            for (i = 0; i < 3; i++) {
                HuSprPosSet(group, base + (s16)(i + 7), x + mbdStatusIconPosTbl1[i].x, y + mbdStatusIconPosTbl1[i].y);
            }
        } else {
            for (i = 0; i < 3; i++) {
                HuSprPosSet(group, base + (s16)(i + 7), x + mbdStatusIconPosTbl2[i].x, y + mbdStatusIconPosTbl2[i].y);
            }
        }
    }
}

// Turn number updating on or off.
void MBDStatusValueUpdateSet(s32 on) {
    mbdStatusValueUpdateF = on;
}

// While on, a change of partner cost also moves the cost digits into place.
void MBDStatusFlagSet(s32 on) {
    mbdStatusFlag = on;
}

// Bounce status panels into view.
void MBDStatusBounceIn(s32 player) {
    s32 mask;
    s32 i;
    f32 scale;
    f32 angle;

    if (player == -1) {
        mask = 3;
    } else {
        mask = 1 << player;
    }
    for (i = 0; i < 2; i++) {
        if (mask & (1 << i)) {
            MBDStatusScaleSet(i, 0.0f, 0.0f);
        }
    }
    HuPrcVSleep();
    scale = 1.0f;
    for (angle = 0.0f; angle < 720.0f; angle += 60.0f) {
        for (i = 0; i < 2; i++) {
            if (mask & (1 << i)) {
                MBDStatusScaleSet(i, 1.0f - cosdf(angle) * scale, 1.0f - cosdf(angle) * scale);
            }
        }
        scale -= 0.083333336f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        if (mask & (1 << i)) {
            MBDStatusScaleSet(i, 1.0f, 1.0f);
        }
    }
    HuPrcVSleep();
}

// Grow part of a status panel.
void MBDStatusPartGrow(s32 player, s32 type) {
    s32 mask;
    s32 size;
    s32 i;
    s32 j;
    f32 scale;
    s8 *ids;
    MbdStatusPanel *panel;
    Name81Point *pos;

    if (player == -1) {
        mask = 3;
    } else {
        mask = 1 << player;
    }
    for (size = 10; size <= 30; size += 10) {
        for (i = 0; i < 2; i++) {
            if (mask & (1 << i)) {
                panel = &mbdStatusData[i];
                ids = mbdStatusPartSprTbl[type];
                for (j = 0; j < 29; j++) {
                    if (j == *ids) {
                        ids++;
                        scale = size / 10.0f;
                        HuSprScaleSet(panel->group, j, scale, scale);
                        HuSprPosSet(panel->group, j, mbdStatusSprPosTbl[player][j].x / scale, mbdStatusSprPosTbl[player][j].y / scale);
                        HuSprPriSet(panel->group, j, 1);
                    }
                }
            }
        }
        HuPrcVSleep();
    }
}

// Shrink part of a status panel back.
void MBDStatusPartShrink(s32 player, s32 type) {
    s32 mask;
    s32 size;
    s32 i;
    s32 j;
    f32 scale;
    s8 *ids;
    MbdStatusPanel *panel;
    Name81Point *pos;

    if (player == -1) {
        mask = 3;
    } else {
        mask = 1 << player;
    }
    for (size = 30; size >= 10; size -= 2) {
        for (i = 0; i < 2; i++) {
            if (mask & (1 << i)) {
                panel = &mbdStatusData[i];
                ids = mbdStatusPartSprTbl[type];
                for (j = 0; j < 29; j++) {
                    if (j == *ids) {
                        ids++;
                        scale = size / 10.0f;
                        HuSprScaleSet(panel->group, j, scale, scale);
                        HuSprPosSet(panel->group, j, mbdStatusSprPosTbl[player][j].x / scale, mbdStatusSprPosTbl[player][j].y / scale);
                        if (size == 10) {
                            HuSprPriSet(panel->group, j, i * 5 + 0x4792);
                        }
                    }
                }
            }
        }
        HuPrcVSleep();
    }
}
