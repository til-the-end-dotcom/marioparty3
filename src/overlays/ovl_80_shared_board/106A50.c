// The four player status boxes: character, coins, stars, rank, items and panel color,
// plus the VS screen and the coin counter that runs coins up and down.

#include "common.h"
#include "game/board.h"
#include "101840.h"
#include "106A50.h"
#include "105D50.h"

#define HUNDREDS 0
#define TENS 1
#define ONES 2
#define DIGIT_X 10

#define COINS_HUNDREDS_DIGIT 4
#define COINS_TENS_DIGIT 5
#define COINS_ONES_DIGIT 6

#define STARS_TENS_DIGIT 7
#define STARS_ONES_DIGIT 8

#define ITEMS_POS_OFFSET_X 56
#define ITEMS_POS_OFFSET_Y 19

s32 mbStatusPairNo1 = -1;
s32 mbStatusPairNo2 = -1;
s32 mbStatusVsPlayerNo1 = -1;
s32 mbStatusVsPlayerNo2 = -1;
s32 mbStatusItemIconDispF = 1;
s16 PlayerBoardStatusRootPosition[8][2] = {
    { 24, 16 }, { 191, 16 }, { 24, 186 }, { 191, 186 }, { -224, 16 }, { 432, 16 }, { -224, 186 }, { 432, 186 }
};

s16 PlayerBoardStatusRootPositionExtras[][2] = {
    { 0x0030, 0x004C },
    { 0x00A0, 0x004C },
    { 0x0030, 0x007E },
    { 0x00A0, 0x007E },
    { 0x0068, 0x0073 },
    { 0x01B0, 0x0010 },
    { 0xFF20, 0x00BA },
    { 0x01B0, 0x00BA },
    { 0xFF20, 0x0010 },
    { 0x0068, 0x0073 },
    { 0xFF20, 0x00BA },
    { 0x01B0, 0x00BA },
    { 0xFF20, 0x0010 },
    { 0x01B0, 0x0010 },
    { 0x0068, 0x0073 },
    { 0x01B0, 0x00BA },
    { 0xFF20, 0x0010 },
    { 0x01B0, 0x0010 },
    { 0xFF20, 0x00BA },
    { 0x0068, 0x0073 },
    { 0x0220, 0x0018 },
    { 0x0220, 0x004A },
    { 0x0220, 0x007C },
    { 0x0220, 0x00AE },
    { 0x00B8, 0x0018 },
    { 0x00B8, 0x004A },
    { 0x00B8, 0x007C },
    { 0x00B8, 0x00AE },
    { 0x0017, 0x008C },
    { 0x00BE, 0x008C },
    { 0xFF20, 0x0010 },
    { 0x01B0, 0x0010 },
    { 0xFF20, 0x00BA },
    { 0x01B0, 0x00BA }
};

s16 D_8010183C_shared_board[4][2] = {
    {0x0028, 0x005C}, {0x00A8, 0x005C}, {0x0028, 0x00B8}, {0x00A8, 0x00B8}
};

s16 D_8010184C_shared_board[4][2] = {
    {0x0028, 0x005C}, {0x00A8, 0x005C}, {0x0028, 0x00B8}, {0x00A8, 0x00B8}
};

s16 D_8010185C_shared_board[4][2] = {
    {0x00A8, 0x005C}, {0x00A8, 0x008A}, {0x00A8, 0x00B8}, {0x0028, 0x008A}
};

s16 D_8010186C_shared_board[4][2] = {
    {0x0028, 0x005C}, {0x0028, 0x00B8}, {0x00A8, 0x005C}, {0x00A8, 0x00B8}
};

s16 D_8010187C_shared_board[4][2] = {
    {0x0020, 0x008A}, {0x00B0, 0x005C}, {0x00B0, 0x008A}, {0x00B0, 0x00B8}
};

// TODO: this probably isn't all RGB data
RGB mbStatusColorTbl[] = {
    { 0x80, 0x80, 0x80 },
    { 0x1A, 0x84, 0xFF },
    { 0xFF, 0x1A, 0x2D },
    { 0xFF, 0xFF, 0x00 },
    { 0x1A, 0xFF, 0x5F },
    { 0x40, 0xC0, 0x00 },
    { 0x80, 0x80, 0x00 },
    { 0xC0, 0x40, 0x00 },
    { 0xFF, 0x00, 0x00 },
    { 0xFF, 0x00, 0x00 },
    { 0xFF, 0x00, 0x00 },
    { 0xC0, 0x40, 0x00 },
    { 0x80, 0x80, 0x00 },
    { 0x40, 0xC0, 0x00 },
    { 0x00, 0xFF, 0x00 },
    { 0x00, 0xFF, 0x00 },
    { 0x00, 0xFF, 0x00 },
    { 0x00, 0xC0, 0x40 },
    { 0x00, 0x80, 0x80 },
    { 0x00, 0x40, 0xC0 },
    { 0x00, 0x00, 0xFF },
    { 0x00, 0x00, 0xFF },
    { 0x00, 0x00, 0xFF },
    { 0x00, 0x40, 0xC0 },
    { 0x00, 0x80, 0x80 },
    { 0x00, 0xC0, 0x40 },
    { 0x00, 0xFF, 0x00 },
    { 0x00, 0xFF, 0x00 },
    { 0x00, 0xFF, 0x00 },
};

s16 mbStatusSprPosTbl[][2] = {
    { 0x0000, 0x0000 },
    { 0x0000, 0x0000 },
    { 0x0003, 0x0007 },
    { 0x0003, 0xFFF7 },
    { 0x0010, 0x000A },
    { 0x001A, 0x000A },
    { 0x0024, 0x000A },
    { 0x0010, 0xFFFA },
    { 0x001A, 0xFFFA },
    { 0xFFEC, 0x000E },
    { 0xFFD3, 0x0000 },
    { 0x0003, 0x0017 },
    { 0x0014, 0x0017 },
    { 0x0025, 0x0017 },
    { 0x0003, 0xFFE9 },
    { 0x0014, 0xFFE9 },
    { 0x0025, 0xFFE9 }
};

u8 mbStatusLayoutPosIdxTbl[] = {
    0, 4, 0, 0, 8, 0, 12, 16, 20, 24, 0, 0, 0, 0, 32, 32, 32, 32, 28, 28, 28, 28, 0, 0, 0, 4, 0, 36
};

s32 mbStatusCharFileTbl[] = {
    0x00130107, 0x00130108, 0x00130109, 0x0013010A, 0x0013010B, 0x0013010C, 0x0013010D, 0x0013010E
};

s16 (*mbStatusDispPosTbl[])[2] = {
    D_8010184C_shared_board,
    D_8010187C_shared_board,
    D_8010186C_shared_board,
    D_8010185C_shared_board,
    D_8010184C_shared_board,
    D_8010183C_shared_board
};

s32 mbItemSprFileTbl[] = {
    0x0013018E,
    0x0013018F,
    0x00130190,
    0x00130191,
    0x00130192,
    0x00130193,
    0x00130194,
    0x00130195,
    0x00130196,
    0x00130197,
    0x00130198,
    0x00130199,
    0x0013019A,
    0x0013019B,
    0x0013019C,
    0x0013019E,
    0x0013019F,
    0x001301A0,
    0x001301A1,
    0x0013019D,
    0x001301B6
};

s32 mbStatusAnimFileTbl[] = {
    0x001301A2,
    0x001301A3,
    0x001301A4,
    0x001301A5,
    0x001301A6,
    0x001301A7,
    0x001301A8,
    0x001301A9,
    0x001301AA,
    0x001301AB,
    0x001301AC,
    0x001301AD,
    0x001301AE,
    0x001301AF,
    0x001301B0,
    0x001301B2,
    0x001301B3,
    0x001301B4,
    0x001301B5,
};

extern s16 mbStatusSprResNo[];
extern RGB mbStatusColorTbl[];
extern s16 mbVsSprGrp;
extern s16 mbVsSprResNo;
extern f32 mbStatusSprScale;
extern s16 mbStatusMoveTime;
extern Vec2f mbVsSprPos;
extern Vec2f mbStatusMoveAccel;
extern Vec2f mbVsSprVel;
extern Process* mbStatusProc;

#define SHARED_BOARD_UNK_SIZE_0 4
extern s16 D_801055FC_shared_board[SHARED_BOARD_UNK_SIZE_0];
extern s16 D_80105608_shared_board[SHARED_BOARD_UNK_SIZE_0][3];

// Redraw coin and star digits when they changed.
static void MBStatusNumUpdate(s32 playerIndex) {
    MBStatusDigits coinDigits;
    BoardStatus *status;
    s32 digitNum;
    s32 i;

    status = &mbStatusData[playerIndex];
    if (status->prevCoins != GwPlayer[playerIndex].coin) {
        coinDigits.digits[HUNDREDS] = GwPlayer[playerIndex].coin / 100;
        coinDigits.digits[TENS] = GwPlayer[playerIndex].coin / 10 % 10;
        coinDigits.digits[ONES] = GwPlayer[playerIndex].coin % 10;
        if (coinDigits.digits[HUNDREDS] != 0) {
            digitNum = ((coinDigits.digits[HUNDREDS] != 0) ? 3 : 2);
        } else if (coinDigits.digits[TENS] != 0) {
            digitNum = ((coinDigits.digits[HUNDREDS] != 0) ? 3 : 2);
        } else {
            digitNum = 1;
        }

        if (digitNum == 1) {
            HuSprAttrSet(status->sprGrp, COINS_ONES_DIGIT, 0x8000);
            coinDigits.digits[TENS] = coinDigits.digits[ONES];
        } else {
            HuSprAttrReset(status->sprGrp, COINS_ONES_DIGIT, 0x8000);
        }

        if (coinDigits.digits[HUNDREDS] == 0) {
            coinDigits.digits[HUNDREDS] = DIGIT_X;
        }
        for (i = 0; i < ARRAY_COUNT(coinDigits.digits); i++) {
            HuSprAnmSet(status->sprGrp, i + COINS_HUNDREDS_DIGIT, coinDigits.digits[i], 0);
            HuSprAnmModeSet(status->sprGrp, i + COINS_HUNDREDS_DIGIT, 1);
        }

        status->prevCoins = GwPlayer[playerIndex].coin;
    }

    if (status->prevStars != GwPlayer[playerIndex].star) {
        if (GwPlayer[playerIndex].star > STARS_MAX) {
            HuSprAnmSet(status->sprGrp, STARS_TENS_DIGIT, 9, 0);
            HuSprAnmSet(status->sprGrp, STARS_ONES_DIGIT, 9, 0);
        } else {
            if (GwPlayer[playerIndex].star > (STARS_MAX % 10)) {
                HuSprAnmSet(status->sprGrp, STARS_TENS_DIGIT, (GwPlayer[playerIndex].star / 10), 0);
            } else {
                HuSprAnmSet(status->sprGrp, STARS_TENS_DIGIT, DIGIT_X, 0);
            }
            HuSprAnmSet(status->sprGrp, STARS_ONES_DIGIT, GwPlayer[playerIndex].star % 10, 0);
        }
        HuSprAnmModeSet(status->sprGrp, STARS_TENS_DIGIT, 1);
        HuSprAnmModeSet(status->sprGrp, STARS_ONES_DIGIT, 1);

        status->prevStars = GwPlayer[playerIndex].star;
    }
    coinDigits.counts[0] = GwPlayer[playerIndex].coin;
    coinDigits.counts[1] = GwPlayer[playerIndex].star;

    for (i = 0; i < ARRAY_COUNT(coinDigits.counts); i++) {
        if ((i != 0 && status->counts[i] != coinDigits.counts[i]) || (i == 0 && mbCoinTakeObj[playerIndex] != NULL)) {
            if (status->popTimer[i] == 0) {
                HuSprAnmSpeedSet(status->sprGrp, i + 2, 1.0f);
                status->popTimer[i] = 0xF;
            }
        }

        if (status->popTimer[i] != 0) {
            status->popTimer[i]--;
            if (status->popTimer[i] == 0) {
                if (i != 0 || mbCoinTakeObj[playerIndex] == NULL) {
                    HuSprAnmSet(status->sprGrp, i + 2, 0, 0);
                    HuSprAnmSpeedSet(status->sprGrp, i + 2, 0.0f);
                    HuSprAnmModeSet(status->sprGrp, i + 2, 1);
                }
            }
        }
        status->counts[i] = coinDigits.counts[i];
    }
    if (status->rankOverride != -1) {
        HuSprAnmSet(status->sprGrp, DIGIT_X, status->rankOverride, 0);
        HuSprAnmModeSet(status->sprGrp, DIGIT_X, 1);
        return;
    }
    if (status->prevRank != BoardPlayerRankCalc(playerIndex)) {
        HuSprAnmSet(status->sprGrp, DIGIT_X, BoardPlayerRankCalc(playerIndex), 0);
        HuSprAnmModeSet(status->sprGrp, DIGIT_X, 1);
        status->prevRank = BoardPlayerRankCalc(playerIndex);
    }
}

// Hide every sprite of all four status boxes. Not called by any C code.
void MBStatusAllSprHide(void) {
    s32 i, j;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        BoardStatus *boardStatus = &mbStatusData[i];
        for (j = 0; j < 14; j++) {
            HuSprAttrSet(boardStatus->sprGrp, j, 0x8000);
        }
    }
}

// Per-frame update of the boxes: visibility, numbers and rank.
static void MBStatusMain(omObjData *obj) {
    BoardStatus *status;
    s32 posNo;
    s32 i, j;

    while (1) {
        if (HmfPauseF == 0) {
            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                if (mbStatusPairNo1 != -1 &&
                    mbStatusPairNo2 != -1 &&
                    i != mbStatusPairNo1 &&
                    i != mbStatusPairNo2) {
                    continue;
                }

                status = &mbStatusData[i];

                if (status->uiUpdatePaused == FALSE) {
                    if (status->uiVisible & 1) {
                        for (j = 0; j < 14; j++) {
                            HuSprAttrSet(status->sprGrp, j, 0x8000);
                        }
                        continue;
                    }

                    for (j = 0; j < 14; j++) {
                        switch (j) {
                            case 9:
                                if (GwPlayer[i].stat & 1) {
                                    break;
                                }
                                continue;
                            case 11:
                            case 12:
                            case 13:
                                if (GwPlayer[i].itemNo[j - 11] == ITEM_NONE) {
                                    continue;
                                }

                                HuSprResSet(status->sprGrp, j, mbStatusSprResNo[GwPlayer[i].itemNo[j - 11] + 10], 0);
                                HuSprAnmModeSet(status->sprGrp, j, 0);
                                HuSprPriSet(status->sprGrp, j, (i * 5) + 0x478E);
                                HuSprAttrSet(status->sprGrp, j, 0);
                                posNo = j;
                                if (i >= 2) {
                                    posNo = j + 3;
                                }
                                HuSprPosSet(status->sprGrp, j, mbStatusSprPosTbl[posNo][0], mbStatusSprPosTbl[posNo][1]);
                                HuSprAttrSet(status->sprGrp, j, 0x8000);
                                if (mbStatusItemIconDispF != 0) {
                                    break;
                                }
                                continue;
                            case 6:
                                if (GwPlayer[i].coin < 10) {
                                    continue;
                                }
                                break;
                        }
                        HuSprAttrReset(status->sprGrp, j, 0x8000);
                    }
                    MBStatusNumUpdate(i);
                } else {
                    if (status->uiVisible & 1) {
                        for (j = 0; j < 5; j++) {
                            HuSprAttrSet(status->sprGrp, j, 0x8000);
                        }
                        HuSprAttrSet(status->sprGrp, 9, 0x8000);
                        continue;
                    }

                    for (j = 0; j < 2; j++) {
                        HuSprAttrReset(status->sprGrp, j, 0x8000);
                    }

                    for (j = 0; j < 3; j++) {
                        if (status->itemAnim[j] != -1) {
                            HuSprAttrReset(status->sprGrp, (j + 2), 0x8000);
                        }
                    }

                    if ((GwPlayer[i].stat & 1) && !(status->uiVisible & 1)) {
                        HuSprAttrReset(status->sprGrp, 9, 0x8000);
                    } else {
                        HuSprAttrSet(status->sprGrp, 9, 0x8000);
                    }
                }
                if (status->moveFrames > 0) {
                    status->moveFrames--;
                    status->xPos += status->speedX;
                    status->yPos += status->speedY;
                    status->speedX += status->accelX;
                    status->speedY += status->accelY;
                } else if (status->moveFrames == -1) {
                    status->moveFrames = -2;
                } else if (status->moveFrames != -2) {
                    status->xPos = status->targetX;
                    status->yPos = status->targetY;
                    status->moveFrames = -1;
                }
                HuSprPosSet(status->sprGrp, 0,
                                    (s16)((s32)(status->xPos + 0.5f) + ITEMS_POS_OFFSET_X),
                                    (s16)((s32)(status->yPos + 0.5f) + ITEMS_POS_OFFSET_Y));
            }

            if (mbVsSprGrp != -1) {
                mbStatusSprScale += 0.1f;
                if (mbStatusSprScale > 1.0f) {
                    mbStatusSprScale = 1.0f;
                }
                HuSprScaleSet(mbVsSprGrp, 0, mbStatusSprScale, mbStatusSprScale);
                if (mbStatusMoveTime > 0) {
                    mbStatusMoveTime--;
                    mbVsSprPos.x += mbVsSprVel.x;
                    mbVsSprPos.y += mbVsSprVel.y;
                    mbVsSprVel.x += mbStatusMoveAccel.x;
                    mbVsSprVel.y += mbStatusMoveAccel.y;
                    HuSprPosSet(mbVsSprGrp, 0,
                                        mbVsSprPos.x,
                                        mbVsSprPos.y);
                }
            }
        }
        HuPrcVSleep();
    }
}

// Add the character picture to a player's status box when the box is created.
static void MBStatusCharSprCreate(s32 playerIndex) {
    s16 sprGrp;

    sprGrp = mbStatusData[playerIndex].sprGrp;
    HuSprResSet(sprGrp, 1, mbStatusSprResNo[playerIndex + 1], 0);
    HuSprAnmModeSet(sprGrp, 1, 0);
    HuSprPriSet(sprGrp, 1, ((playerIndex * 5) + 0x4790));
    HuSprAttrSet(sprGrp, 1, 0);
    HuSprPosSet(sprGrp, 1, mbStatusSprPosTbl[1][0], mbStatusSprPosTbl[1][1]);
}

// Add the two icons to a player's status box; also used when the box leaves the item list.
static void MBStatusIconSprCreate(s32 playerNo) {
    s32 i;
    s16 sprGrp = mbStatusData[playerNo].sprGrp;

    for (i = 0; i < 2; i++) {
        HuSprResSet(sprGrp, i + 2, mbStatusSprResNo[i + 5], 0);
        HuSprPriSet(sprGrp, i + 2, ((playerNo * 5) + 0x4790));
        HuSprAttrReset(sprGrp, i + 2, 0xFFFF);
        HuSprAttrSet(sprGrp, i + 2, 0x1000);
        HuSprZRotSet(sprGrp, i + 2, 0.0f);
        HuSprPosSet(sprGrp, i + 2, mbStatusSprPosTbl[i + 2][0], mbStatusSprPosTbl[i + 2][1]);
        HuSprAnmSpeedSet(sprGrp, i + 2, 0.0f);
        HuSprAlphaSet(sprGrp, i + 2, 0x100);
    }
}

// Add the five digit sprites to a player's status box and mark both counts to be redrawn.
static void MBStatusNumSprCreate(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    s16 sprGrp;
    void *data;
    s32 i;

    status->prevCoins = -1;
    status->prevStars = -1;
    data = DataRead(0x1300CF);
    status->numAnim = HuSprResRead(data);
    sprGrp = status->sprGrp;
    for (i = 0; i < 5; i++) {
        HuSprResSet(sprGrp, i + 4, status->numAnim, 0);
        HuSprAnmModeSet(sprGrp, i + 4, 1);
        HuSprAnmSet(sprGrp, i + 4, 0xA, 0);
        HuSprPriSet(sprGrp, i + 4, ((playerNo * 5) + 0x4790));
        HuSprAttrReset(sprGrp, i + 4, 0xFFFF);
        HuSprAttrSet(sprGrp, i + 4, 0);
        HuSprPosSet(sprGrp, i + 4, mbStatusSprPosTbl[i + 4][0], mbStatusSprPosTbl[i + 4][1]);
        HuSprColorSet(sprGrp, i + 4, 0xFF, 0xFF, 0xFF);
        HuSprAlphaSet(sprGrp, i + 4, 0x100);
        HuSprZRotSet(sprGrp, i + 4, 0.0f);
    }
    DataClose(data);
}

// Create a status box's sprite group and add its background.
static void MBStatusBackSprCreate(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    s16 sprGrp = HuSprGrpCreate(0xE, 2);

    status->sprGrp = sprGrp;
    HuSprResSet(sprGrp, 0, mbStatusSprResNo[0], 0);
    HuSprPriSet(sprGrp, 0, ((playerNo * 5) + 0x4790));
    HuSprAttrSet(sprGrp, 0, 0x1000);
    HuSprPosSet(sprGrp, 0, 0, 0);
}

// Add the rank sprite to a status box and mark it to be redrawn.
static void MBStatusRankSprCreate(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    s16 sprGrp;

    status->prevRank = -1;
    sprGrp = status->sprGrp;
    HuSprResSet(sprGrp, 0xA, mbStatusSprResNo[8], 0);
    HuSprAnmModeSet(sprGrp, 0xA, 1);
    HuSprAnmSet(sprGrp, 0xA, 0, 0);
    HuSprPriSet(sprGrp, 0xA, ((playerNo * 5) + 0x478F));
    HuSprAttrSet(sprGrp, 0xA, 0);
    HuSprPosSet(sprGrp, 0xA, mbStatusSprPosTbl[10][0], mbStatusSprPosTbl[10][1]);
}

// Add the computer player mark to a status box; hidden for a human.
static void MBStatusComSprCreate(s32 playerNo) {
    s16 sprGrp;

    sprGrp = mbStatusData[playerNo].sprGrp;
    HuSprResSet(sprGrp, 9, mbStatusSprResNo[9], 0);
    HuSprAnmModeSet(sprGrp, 9, 0);
    HuSprPriSet(sprGrp, 9, ((playerNo * 5) + 0x478E));
    HuSprAttrSet(sprGrp, 9, 0);
    HuSprPosSet(sprGrp, 9, mbStatusSprPosTbl[9][0], mbStatusSprPosTbl[9][1]);
    if (!(GwPlayer[playerNo].stat & 1)) {
        HuSprAttrSet(sprGrp, 9, 0x8000);
    }
}

// Add the small item icons to a status box from the player's items; empty slots are hidden.
static void MBStatusItemIconSprCreate(s32 playerNo) {
    s32 sprGrp = mbStatusData[playerNo].sprGrp;
    s16 posNo;
    s32 i;
    s32 curItem;

    for (i = 0; i < ARRAY_COUNT(GwPlayer->itemNo); i++) {
        curItem = GwPlayer[playerNo].itemNo[i];
        curItem = (curItem == -1) ? 0 : curItem;
        HuSprResSet(sprGrp, i + 0xB, mbStatusSprResNo[curItem + 10], 0);
        HuSprAnmModeSet(sprGrp, i + 0xB, 0);
        HuSprPriSet(sprGrp, i + 0xB, ((playerNo * 5) + 0x478E));
        HuSprAttrSet(sprGrp, i + 0xB, 0);
        posNo = i + 0xB;
        if (playerNo >= 2) {
            posNo = i + 0xE;
        }
        HuSprPosSet(sprGrp, i + 0xB, mbStatusSprPosTbl[posNo][0], mbStatusSprPosTbl[posNo][1]);
        if (GwPlayer[playerNo].itemNo[i] == -1) {
            HuSprAttrSet(sprGrp, i + 0xB, 0x8000);
        }
    }
}

// create sprite IDs for hud elements
static void MBStatusAnimCreate(void) {
    void *data;
    s32 i;
    s16 *anims;
    s32 coinStarData[2] = { 0x130112, 0x130111 };

    anims = mbStatusSprResNo;
    // unk sprite id
    data = DataRead(0x13010F);
    anims[0] = HuSprResRead(data);
    DataClose(data);

    // create player sprite ids
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        data = DataRead(mbStatusCharFileTbl[GwPlayer[i].chr]);
        anims[i + 1] = HuSprResRead(data);
        DataClose(data);
    }

    // create coin and star sprite ids
    for (i = 0; i < ARRAY_COUNT(coinStarData); i++) {
        data = DataRead(coinStarData[i]);
        anims[i + 5] = HuSprResRead(data);
        DataClose(data);
    }

    // create placement sprite id
    data = DataRead(0x130110);
    anims[8] = HuSprResRead(data);
    DataClose(data);

    // create COM text sprite id
    data = DataRead(0x1300D1);
    anims[9] = HuSprResRead(data);
    DataClose(data);

    // create item sprite ids
    for (i = 0; i < ITEMS_END; i++) {
        data = DataRead(mbStatusAnimFileTbl[i]);
        anims[i + 10] = HuSprResRead(data);
        DataClose(data);
    }
}

// Free the pictures shared by the status boxes when the boxes are removed.
static void MBStatusAnimKill(void) {
    s32 i;
    s16 *anims = mbStatusSprResNo;

    HuSprKill(anims[0]);
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        HuSprKill(anims[i + 1]);
    }

    for (i = 0; i < 2; i++) {
        HuSprKill(anims[i + 5]);
    }

    HuSprKill(anims[8]);
    HuSprKill(anims[9]);

    for (i = 0; i < ITEMS_END; i++) {
        HuSprKill(anims[i + 10]);
    }
}

// Create one player's status box with all its sprites.
static void sMBStatusCreate(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    s32 i;

    for (i = 0; i < ARRAY_COUNT(status->popTimer); i++) {
        status->popTimer[i] = 0;
    }

    status->counts[0] = GwPlayer[playerNo].coin;
    status->counts[1] = GwPlayer[playerNo].star;
    status->uiVisible = 0;
    status->rankOverride = -1;
    status->prevCoins = -1;
    status->prevStars = -1;
    status->prevRank = -1;
    status->uiUpdatePaused = FALSE;
    MBStatusBackSprCreate(playerNo);
    MBStatusColorSet(playerNo, 0);
    MBStatusPosSet(playerNo, PlayerBoardStatusRootPosition[playerNo][0], PlayerBoardStatusRootPosition[playerNo][1]);
    MBStatusCharSprCreate(playerNo);
    MBStatusIconSprCreate(playerNo);
    MBStatusNumSprCreate(playerNo);
    MBStatusRankSprCreate(playerNo);
    MBStatusComSprCreate(playerNo);
    MBStatusItemIconSprCreate(playerNo);
    MBStatusNumUpdate(playerNo);
    mbCoinTakeObj[playerNo] = NULL;
    status->pulseObj = 0;
}

// Create the boxes for all four players.
void MBStatusInit(void) {
    s32 i, j;

    MBStatusAnimCreate();

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        sMBStatusCreate(i);
    }

    mbStatusProc = omAddPrcObj(MBStatusMain, 0, 0x2000, 0);
    omPrcSetStatBit(mbStatusProc, 0x80);

    mbVsSprResNo = -1;
    mbVsSprGrp = -1;
    mbStatusPairNo1 = -1;
    mbStatusPairNo2 = -1;

    for (i = 0; i < SHARED_BOARD_UNK_SIZE_0; i++) {
        D_801055FC_shared_board[i] = -1;
        for (j = 0; j < ARRAY_COUNT_2D_COLS(D_80105608_shared_board); j++) {
            D_80105608_shared_board[i][j] = -1;
        }
    }
}

// Remove one player's status box, its pictures and any running effect objects.
static void sMBStatusKill(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    s32 i;

    HuSprGrpKill(status->sprGrp);

    switch (status->uiUpdatePaused) {
        case 0:
            HuSprKill(status->numAnim);
            break;
        case 1:
            for (i = 0; i < 3; i++) {
                if (status->itemAnim[i] != -1) {
                    HuSprKill(status->itemAnim[i]);
                    status->itemAnim[i] = -1;
                }
            }
    }

    if (status->pulseObj != 0) {
        omDelObj(status->pulseObj);
        status->pulseObj = 0;
    }

    if (mbCoinTakeObj[playerNo] != NULL) {
        omDelObj(mbCoinTakeObj[playerNo]);
        mbCoinTakeObj[playerNo] = NULL;
    }
}

// Remove all status boxes and the VS picture. Called by MBExit and before some scenes.
void MBStatusClose(void) {
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        sMBStatusKill(i);
    }

    MBStatusAnimKill();
    HuPrcKill(mbStatusProc);
    MBVsSprKill();
    mbStatusPairNo1 = -1;
    mbStatusPairNo2 = -1;
}

// Tint a box and remember the color as the player's space type.
void MBStatusColorSet(u32 playerNo, s32 color) {
    if (playerNo < MB_MAX_PLAYERS) {
        HuSprColorSet(mbStatusData[playerNo].sprGrp, 0, mbStatusColorTbl[color].r, mbStatusColorTbl[color].g, mbStatusColorTbl[color].b);
        mbStatusData[playerNo].spaceType = color;
    }
}

// Return the color last set on a player's status box.
s32 MBStatusColorGet(s32 playerNo) {
    return mbStatusData[playerNo].spaceType;
}

// Store a rank to override the one a status box shows. Not called by any C code.
void MBStatusRankSet(s32 playerNo, s32 rank) {
    mbStatusData[playerNo].rankOverride = rank;
}

// Put a player's status box at a screen position and stop any move.
void MBStatusPosSet(s32 playerIndex, s16 x, s16 y) {
    BoardStatus *status;

    status = &mbStatusData[playerIndex];
    status->targetX = x;
    status->xPos = x;
    status->targetY = y;
    status->yPos = y;
    status->speedX = status->speedY = 0;
    status->moveFrames = -2;
    HuSprPosSet(status->sprGrp, 0, x + ITEMS_POS_OFFSET_X, y + ITEMS_POS_OFFSET_Y);
}

// Put a player's status box in its place in the given layout. Used to show the turn order.
void MBStatusDispSideSet(s32 playerNo, s32 layout) {
    s32 index = (layout * 4) + playerNo;
    MBStatusPosSet(playerNo, PlayerBoardStatusRootPosition[index][0], PlayerBoardStatusRootPosition[index][1]);
}

// Put a player's status box at one of the eight standard positions. Not called by any C code.
void MBStatusSideSet(s32 playerNo, s32 posNo) {
    MBStatusPosSet(playerNo, PlayerBoardStatusRootPosition[posNo][0], PlayerBoardStatusRootPosition[posNo][1]);
}

// Start a sliding move of the boxes between layouts.
s32 MBStatusDispMoveSet(s32 mode) {
    u8 slot[8];
    u8 group1[8];
    u8 group2[8];
    BoardStatus *status;
    s32 i;
    u8 group1Count;
    u8 group2Count;
    u8 otherCount;

    group1Count = 0;
    group2Count = 0;

    if (mode == 2) {
        otherCount = 0;
        group1Count = 0;
        for (i = 0; i < 4; i++) {
            switch (mbStatusData[i].spaceType) {
            case 1:
                group1[group1Count++] = i;
                break;
            case 2:
                group2[group2Count++] = i;
                break;
            default:
                otherCount++;
                break;
            }
        }

        if (otherCount != 0) {
            for (i = 0; i < 5; i++) {
                group1[i] = i;
            }
            group1Count = 5;
            group2Count = 0;
        }
        otherCount = 0;
        for (i = 0; i < group1Count; i++) {
            slot[group1[i]] = otherCount++;
        }
        for (i = 0; i < group2Count; i++) {
            slot[group2[i]] = otherCount++;
        }
    }

    for (i = 0; i < 4; i++) {
        status = &mbStatusData[i];

        /* Modes 10-13, 14-17 and 18-21 target one specific player only. */
        if ((mode >= 10) && (mode <= 13) && (i != mode - 10)) continue;
        if ((mode >= 14) && (mode <= 17) && (i != mode - 14)) continue;
        if ((mode >= 18) && (mode <= 21) && (i != mode - 18)) continue;
        if ((mode == 22) && (i != mbStatusPairNo1)) continue;
        if ((mode == 23) && (i != mbStatusPairNo2)) continue;
        if ((mode == 24) && (i != mbStatusPairNo2)) continue;

        switch (mode) {
        case 0:
        case 10:
        case 11:
        case 12:
        case 13:
            MBStatusPosSet(i, PlayerBoardStatusRootPosition[i + 4][0],
                              PlayerBoardStatusRootPosition[i + 4][1]);
            break;
        case 22:
            MBStatusPosSet(mbStatusPairNo1,
                           PlayerBoardStatusRootPosition[4][0],
                           PlayerBoardStatusRootPosition[4][1] + 0x20);
            break;
        case 23:
            MBStatusPosSet(mbStatusPairNo2,
                           PlayerBoardStatusRootPosition[5][0],
                           PlayerBoardStatusRootPosition[5][1] + 0x20);
            break;
        case 24:
            MBStatusPosSet(mbStatusPairNo2,
                           PlayerBoardStatusRootPosition[5][0],
                           PlayerBoardStatusRootPosition[5][1]);
            break;
        }

        status->moveFrames = 19;
        switch (mode) {
        case 25: // 0xCC
        case 26: // 0xD0
            status->moveFrames = 5;
            goto dummy;
        case 6: // 0x80
        case 7:
        case 8:
        case 9: // 0x8C
            status->moveFrames = 15;
            goto dummy;
        case 0: // 0x68
        case 1: // 0x6C
        case 3: // 0x74
        case 4: // 0x78
        case 10: // 0x90
        case 11:
        case 12:
        case 13: // 0x9C
            dummy:
            status->targetX = PlayerBoardStatusRootPosition[mbStatusLayoutPosIdxTbl[mode] + i][0];
            status->targetY = PlayerBoardStatusRootPosition[mbStatusLayoutPosIdxTbl[mode] + i][1];
            break;
        case 2: // 0x70
            status->targetX = mbStatusDispPosTbl[group1Count][slot[i]][0];
            status->targetY = mbStatusDispPosTbl[group1Count][slot[i]][1];
            status->moveFrames = 9;
            break;
        case 5:
            /* Slide off whichever side of the screen it is already on. */
            if (status->xPos >= 160.0f) {
                status->targetX = status->xPos + 1920.0f;
            } else {
                status->targetX = status->xPos - 1920.0f;
            }
            status->targetY = status->yPos;
            status->moveFrames = 19;
            break;
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
            status->targetX = PlayerBoardStatusRootPosition[mbStatusLayoutPosIdxTbl[mode] + i][0];
            status->targetY = status->yPos;
            break;
        case 22:
            status->targetX = PlayerBoardStatusRootPosition[0][0];
            status->targetY = PlayerBoardStatusRootPosition[0][1] + 0x20;
            break;
        case 23:
            status->targetX = PlayerBoardStatusRootPosition[1][0];
            status->targetY = PlayerBoardStatusRootPosition[1][1] + 0x20;
            break;
        case 24:
            status->targetX = PlayerBoardStatusRootPosition[1][0];
            status->targetY = PlayerBoardStatusRootPosition[1][1];
            break;
        case 27:
            if (i == mbStatusVsPlayerNo1) {
                status->targetX = PlayerBoardStatusRootPosition[mbStatusLayoutPosIdxTbl[mode]][0];
                status->targetY = PlayerBoardStatusRootPosition[mbStatusLayoutPosIdxTbl[mode]][1];
            } else if (i == mbStatusVsPlayerNo2) {
                status->targetX = PlayerBoardStatusRootPosition[mbStatusLayoutPosIdxTbl[mode] + 1][0];
                status->targetY = PlayerBoardStatusRootPosition[mbStatusLayoutPosIdxTbl[mode] + 1][1];
            } else {
                status->targetX = PlayerBoardStatusRootPosition[mbStatusLayoutPosIdxTbl[mode] + 2 + i][0];
                status->targetY = PlayerBoardStatusRootPosition[mbStatusLayoutPosIdxTbl[mode] + 2 + i][1];
            }
            break;
        }

        status->speedX = status->accelX = (2.0f * (status->targetX - status->xPos)) / (f32) ((status->moveFrames + 1) * (status->moveFrames + 1));
        status->speedY = status->accelY = (2.0f * (status->targetY - status->yPos)) / (f32) ((status->moveFrames + 1) * (status->moveFrames + 1));

        if (mode == 5) {
            mbVsSprVel.x = mbStatusMoveAccel.x = 0.0f;
            mbVsSprVel.y = mbStatusMoveAccel.y = 2.0f;
            mbStatusMoveTime = status->moveFrames;
        }
    }

    if ((mode == 2) && (group1Count != 5)) {
        if ((group1Count == 4) || (group1Count == 0)) {
            /* Free-for-all: everyone in their own group. */
            for (i = 0; i < 4; i++) {
                GwPlayer[i].group = i;
            }
        } else if (group1Count == 3) {
            for (i = 0; i < group1Count; i++) {
                GwPlayer[group1[i]].group = 1;
            }
            for (i = 0; i < group2Count; i++) {
                GwPlayer[group2[i]].group = 0;
            }
        } else {
            for (i = 0; i < group1Count; i++) {
                GwPlayer[group1[i]].group = 0;
            }
            for (i = 0; i < group2Count; i++) {
                GwPlayer[group2[i]].group = 1;
            }
        }
    }

    if ((mode == 6) || (mode == 7) || (mode == 8) || (mode == 9)) {
        for (i = 0; i < 4; i++) {
            if (i == mode - 6) {
                GwPlayer[i].group = 0;
            } else {
                GwPlayer[i].group = 1;
            }
        }
    }

    return 0;
}


// TRUE while any box is still moving.
s32 MBStatusMoveCheck(void) {
    s32 moving = FALSE;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (mbStatusData[i].moveFrames != -2) {
            moving = TRUE;
        }
    }
    return moving;
}

// Work out the minigame type from the box colors, or -1 if a box is neither blue nor red.
s32 MBStatusMgTypeGet(void) {
    u8 bluePlayers[4];
    u8 redPlayers[4];
    u8 otherCount = 0;
    u8 redCount = 0;
    u8 blueCount = 0;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        switch (mbStatusData[i].spaceType) {
            case SPACE_BLUE:
                bluePlayers[blueCount++] = i;
                break;
            case SPACE_RED:
                redPlayers[redCount++] = i;
                break;
            default:
                otherCount++;
        }
    }

    // Determine result based on counts
    if (otherCount > 0) {
        return -1;
    }

    if (blueCount == 0 || blueCount == 4) {
        return 0;
    }

    if (blueCount == 1) {
        D_801055F8_shared_board = bluePlayers[0];
        return 1;
    }

    if (blueCount == 3) {
        D_801055F8_shared_board = redPlayers[0];
        return 1;
    }

    return 2;
}

// Create the VS picture, at size 0, unless it already exists. Used before minigames.
void MBVsSprCreate(void) {
    void *data;

    if (mbVsSprGrp == -1) {
        mbVsSprGrp = HuSprGrpCreate(1, 0);
        data = DataRead(0x130115);
        mbVsSprPos.y = 158.0f;
        mbVsSprResNo = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(mbVsSprGrp, 0, mbVsSprResNo, 0);
        HuSprPriSet(mbVsSprGrp, 0, 0x4780);
        HuSprAttrSet(mbVsSprGrp, 0, 0x1000);
        HuSprPosSet(mbVsSprGrp, 0, 0xA0, mbVsSprPos.y);
        HuSprScaleSet(mbVsSprGrp, 0, 0.0f, 0.0f);
        mbStatusSprScale = 0.0f;
        mbVsSprPos.x = 160.0f;
        mbVsSprVel.x = mbVsSprVel.y = 0.0f;

        mbStatusMoveTime = 0;
    }
}

// Like MBVsSprCreate with a given position. Not called by any C code.
void MBVsSprCreateY(f32 x, f32 y) {
    void *data;

    if (mbVsSprGrp == -1) {
        mbVsSprGrp = HuSprGrpCreate(1, 5);
        data = DataRead(0x130115);
        mbVsSprPos.y = y;
        mbVsSprResNo = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(mbVsSprGrp, 0, mbVsSprResNo, 0);
        HuSprPriSet(mbVsSprGrp, 0, 0x4780);
        HuSprAttrSet(mbVsSprGrp, 0, 0x1000);
        HuSprPosSet(mbVsSprGrp, 0, 0xA0, mbVsSprPos.y);
        HuSprScaleSet(mbVsSprGrp, 0, 0.0f, 0.0f);
        mbStatusSprScale = 0.0f;
        mbVsSprPos.x = x;
        mbVsSprVel.x = mbVsSprVel.y = 0.0f;
        mbStatusMoveTime = 0;
    }
}

// Remove the VS picture if it exists.
void MBVsSprKill(void) {
    if (mbVsSprGrp != -1) {
        HuSprGrpKill(mbVsSprGrp);
        mbVsSprGrp = -1;
    }
    if (mbVsSprResNo != -1) {
        HuSprKill(mbVsSprResNo);
        mbVsSprResNo = -1;
    }
}

// Grow and shrink a box in a loop.
static void sMBStatusPulseMain(omObjData *obj) {
    BoardStatus *status = &mbStatusData[obj->work[0]];
    f32 scaleX;
    f32 scaleY;
    s32 i;

    for (i = 0; i < 0xE; i++) {
        if ((sindf(obj->rot.x) * 0.15f) > 0.0f) {
            scaleX = (sindf(obj->rot.x) * 0.15f) + 1.0f;
        } else {
            scaleX = (0.0f - (sindf(obj->rot.x) * 0.15f)) + 1.0f;
        }

        if ((sindf(obj->rot.x) * 0.15f) > 0.0f) {
            scaleY = (sindf(obj->rot.x) * 0.15f) + 1.0f;
        } else {
            scaleY = (0.0f - (sindf(obj->rot.x) * 0.15f)) + 1.0f;
        }
        HuSprScaleSet(status->sprGrp, i, scaleX, scaleY);
    }

    obj->rot.x += 10.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
}

// Start a box pulsing (and reset the size of all boxes).
void MBStatusPulseStart(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    omObjData *obj;
    s32 i, j;

    if (status->pulseObj == NULL) {
        obj = omAddObj(-0x8000, 0, 0, -1, sMBStatusPulseMain);
        status->pulseObj = obj;
        obj->rot.x = 0;
        obj->work[0] = playerNo;
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            for (j = 0; j < 0xE; j++) {
                HuSprScaleSet(mbStatusData[i].sprGrp, j, 1.0f, 1.0f);
            }
        }
    }
}

// Stop a box pulsing.
void MBStatusPulseStop(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    s32 i;

    if (status->pulseObj != NULL) {
        omDelObj(status->pulseObj);
        status->pulseObj = 0;
        for (i = 0; i < 0xE; i++) {
            HuSprScaleSet(status->sprGrp, i, 1.0f, 1.0f);
        }
    }
}

// Move coins to or from the player one at a time, with sounds.
static void sMBCoinTakeMain(omObjData *obj) {
    s32 playedF = 0;

    while (obj->scale.y <= 0.0f) {
        if (obj->trans.x > 0.0f) {
            MBPlayerCoinAdd(obj->work[0], 1);
            if (((obj->work[3] != 0) & (playedF == 0)) && (obj->scale.z >= 3.0f)) {
                HuAudFXPlay(0x106);
                playedF = 1;
                obj->scale.z -= 3.0f;
            }
            obj->trans.x -= 1.0f;

        } else {
            MBPlayerCoinAdd(obj->work[0], -1);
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
            mbCoinTakeObj[obj->work[0]] = NULL;
            omDelObj(obj);
            return;
        }
        obj->scale.y += obj->scale.x;
    }

    obj->scale.y -= 1.0f;
    obj->scale.z += 2.0f;
}

// Count a player's coins up or down on the status box; soundF picks whether it makes sound. If a
// count is already running, the coins are added at once.
void MBCoinTakeCreateSound(s32 playerIndex, s32 coinAmount, s32 soundF) {
    if (coinAmount != 0) {
        if (mbCoinTakeObj[playerIndex] != NULL) {
            MBPlayerCoinAdd(playerIndex, coinAmount);
            return;
        }

        if ((GwPlayer[playerIndex].coin == 0) && (coinAmount < 0)) {
            return;
        }

        mbCoinTakeObj[playerIndex] = omAddObj(-0x8000, 0, 0, -1, sMBCoinTakeMain);
        mbCoinTakeObj[playerIndex]->work[0] = playerIndex;
        mbCoinTakeObj[playerIndex]->trans.x = coinAmount;

        mbCoinTakeObj[playerIndex]->scale.x = coinAmount > 0.0f ? (30.0f / coinAmount) : (30.0f / (0.0f - coinAmount));

        (mbCoinTakeObj[playerIndex])->scale.y = 0.0f;
        (mbCoinTakeObj[playerIndex])->scale.z = 3.0f;
        (mbCoinTakeObj[playerIndex])->work[3] = soundF;
    }
}

// Give or take coins with the counting effect and sound.
void MBCoinTakeCreate(s32 playerNo, s32 coinAmount) {
    MBCoinTakeCreateSound(playerNo, coinAmount, 1);
}

// Return TRUE while a player's coin count effect is running. Not called by any C code.
s32 MBCoinTakeCheck(s32 playerNo) {
    if (mbCoinTakeObj[playerNo]) {
        return TRUE;
    } else {
        return FALSE;
    }
}

// Return TRUE unless the status boxes are hidden. The pause menu uses it to restore them.
s32 MBStatusHideCheck(void) {
    if (mbStatusData->uiVisible & 1) {
        return FALSE;
    } else {
        return TRUE;
    }
}

// toggle hide player UI bit on
void MBStatusHideAll(void) {
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        mbStatusData[i].uiVisible |= 1;
    }
}

// toggle hide player UI bit off
void MBStatusShowAll(void) {
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        mbStatusData[i].uiVisible &= ~1;
    }
}

// Set the player that status box moves 23 and 24 act on (-1 for none). The Koopa scene uses it.
void MBStatusDuelRivalSet(s32 playerNo) {
    mbStatusPairNo2 = playerNo;
}

// Create the boxes in the second layout, keeping each player's color.
void MBStatusDuelMapInit(void) {
    s32 i;

    MBStatusAnimCreate();
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        sMBStatusCreate(i);
        MBStatusPosSet(i, PlayerBoardStatusRootPosition[i + 4][0], PlayerBoardStatusRootPosition[i + 4][1]);
        MBStatusColorSet(i, GwPlayer[i].color);
    }

    mbStatusProc = omAddPrcObj(MBStatusMain, 0, 0x2000, 0);
    omPrcSetStatBit(mbStatusProc, 0x80);
    mbVsSprResNo = -1;
    mbVsSprGrp = -1;
}

// Remove the two boxes set below.
void MBStatusDuelClose(void) {
    sMBStatusKill(mbStatusPairNo1);
    sMBStatusKill(mbStatusPairNo2);
    MBStatusAnimKill();
    HuPrcKill(mbStatusProc);
    MBVsSprKill();
    mbStatusPairNo1 = -1;
    mbStatusPairNo2 = -1;
}

// Set the two players of the Chance Time trade, used by moves 22 and 23.
void MBStatusDuelPlayerSet(s32 playerNo1, s32 playerNo2) {
    mbStatusPairNo1 = playerNo1;
    mbStatusPairNo2 = playerNo2;
}

// Start status box move 22, which moves the first player of the Chance Time trade.
void func_800F5F60_shared_board(void) {
    MBStatusDispMoveSet(0x16);
}

// Start status box move 23, which moves the second player of the Chance Time trade.
void func_800F5F7C_shared_board(void) {
    MBStatusDispMoveSet(0x17);
}

// Load a player's item pictures and place them, on screen if screenPosF is set, else inside the
// box. With no items a placeholder picture is used.
static void MBStatusItemSprCreate(s32 playerNo, s32 screenPosF) {
    BoardStatus *status = &mbStatusData[playerNo];
    s16 sprGrp = status->sprGrp;
    void *data = NULL;
    s32 x;
    s32 y;
    s16 i;
    
    for (i = 0; i < ARRAY_COUNT(GwPlayer->itemNo); i++) {
        data = NULL;
        if (GwPlayer[playerNo].itemNo[i] != ITEM_NONE) {
            data = DataRead(mbItemSprFileTbl[GwPlayer[playerNo].itemNo[i]]);
        } else {
            if (i == 0) {
                data = DataRead(0x13025E);
            }
        }

        if (data != NULL) {
            status->itemAnim[i] = HuSprResRead(data);
            DataClose(data);
            HuSprResSet(sprGrp, i + 2, status->itemAnim[i], 0);
            if (i != 0) {
                HuSprPriSet(sprGrp, i + 2, (playerNo * 5) + 0x4790);
            } else {
                HuSprPriSet(sprGrp, i + 2, ((playerNo * 5) + 0x478F) & 0xFFFF);
            }
            HuSprAttrSet(sprGrp, i + 2, 0x180C);
            HuSprAttrReset(sprGrp, i + 2, 0x8000);
            HuSprZRotSet(sprGrp, i + 2, 0.0f);
            if (GwPlayer[playerNo].itemNo[0] != ITEM_NONE) {
                if (screenPosF != 0) {
                    MBStatusItemPosGet(playerNo, i, &x, &y);
                    HuSprPosSet(status->sprGrp, i + 2, x, y);
                } else {
                    switch (i) {
                        case 0:
                            HuSprPosSet(sprGrp, i + 2, (i * 0x12) + 3, 5);
                            break;
                        case 1:
                            HuSprPosSet(sprGrp, i + 2, (i * 0x12) + 3, -5);
                            break;
                        case 2:
                            HuSprPosSet(sprGrp, i + 2, (i * 0x12) + 3, 5);
                            break;
                    }
                }
            } else {
                if (screenPosF != 0) {
                    f32 xPos, yPos;
                    xPos = (PlayerBoardStatusRootPosition[playerNo][0] + 0x38);
                    yPos = (PlayerBoardStatusRootPosition[playerNo][1] + 0x13);
                    xPos = xPos + 22.0f;
                    xPos = xPos - 4.0f;

                    HuSprPosSet(status->sprGrp, 2, xPos, yPos);
                } else {
                    HuSprPosSet(sprGrp, 2, 0x12, 0);
                }
            }
            HuSprScaleSet(sprGrp, i + 2, 1.0f, 1.0f);
            HuSprAnmSpeedSet(sprGrp, i + 2, 0.0f);
            if (playerNo == GwSystem.current_player_index) {
                HuSprAlphaSet(sprGrp, i + 2, 0x100);
            } else {
                HuSprAlphaSet(sprGrp, i + 2, 0x80);
            }

        } else {
            status->itemAnim[i] = -1;
        }
    }
}

// Redraw a player's small item icons after the items change (CUR_PLAYER for the current one).
void MBStatusItemIconSprReinit(s32 playerNo) {
    if (playerNo == CUR_PLAYER) {
        playerNo = GwSystem.current_player_index;
    }
    MBStatusItemIconSprCreate(playerNo);
}

// Rebuild a player's item pictures: free them and create them again from the current items.
// Despite the name it does not just delete them.
void MBStatusItemSprKill(s32 playerIndex) {
    BoardStatus *status;
    s32 i;

    if (playerIndex == CUR_PLAYER) {
        playerIndex = GwSystem.current_player_index;
    }

    status = &mbStatusData[playerIndex];

    for (i = 0; i < ARRAY_COUNT(status->itemAnim); i++) {
        if (status->itemAnim[i] != -1) {
            MBStatusSprBmpClear(status->sprGrp, i + 2);
            HuSprKill(status->itemAnim[i]);
            status->itemAnim[i] = -1;
        }
    }

    MBStatusItemSprCreate(playerIndex, 1);
}

// Switch a box between its normal face and its item list.
void MBStatusItemDispSet(s32 playerNo, s32 dispF) {
    BoardStatus *status;
    s32 i;

    status = &mbStatusData[playerNo];
    if (status->uiUpdatePaused != dispF) {
        status->uiUpdatePaused = dispF;
        switch (dispF) {
            case FALSE:
                for (i = 0; i < ARRAY_COUNT(status->itemAnim); i++) {
                    if (status->itemAnim[i] != -1) {
                        HuSprAttrSet(status->sprGrp, i + 2, 0x8000);
                        HuSprKill(status->itemAnim[i]);
                        status->itemAnim[i] = -1;
                    }
                }

                MBStatusIconSprCreate(playerNo);
                MBStatusNumSprCreate(playerNo);
                MBStatusRankSprCreate(playerNo);
                MBStatusItemIconSprCreate(playerNo);
                break;

            case TRUE:
                for (i = 0; i < 2; i++) {
                    HuSprAttrSet(status->sprGrp, i + 2, 0x8000);
                    HuSprAnmModeSet(status->sprGrp, i + 2, 0);
                }

                HuSprKill(status->numAnim);

                for (i = 0; i < 5; i++) {
                    HuSprAttrSet(status->sprGrp, i + 4, 0x8000);
                    HuSprAnmModeSet(status->sprGrp, i + 4, 0);
                }

                status->numAnim = -1;
                HuSprAttrSet(status->sprGrp, 0xA, 0x8000);
                HuSprAnmModeSet(status->sprGrp, 0xA, 0);

                for (i = 0; i < ARRAY_COUNT(GwPlayer->itemNo); i++) {
                    HuSprAttrSet(status->sprGrp, i + 0x0B, 0x8000);
                    HuSprAnmModeSet(status->sprGrp, i + 0x0B, 0);
                }
                MBStatusItemSprCreate(playerNo, 0);
                break;
        }
    }
}

// Switch all four status boxes between the normal face and the item list.
void MBStatusItemDispSetAll(s32 dispF) {
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        MBStatusItemDispSet(i, dispF);
    }
}

// Return whether a player's status box shows the item list.
s32 MBStatusItemDispGet(s32 playerNo) {
    return mbStatusData[playerNo].uiUpdatePaused;
}

// Get the position of one sprite in a sprite group.
void MBStatusSprPosGet(s16 sprGrp, s16 memberNo, f32 *x, f32 *y) {
    HuSprite *sprite = HuSprGrpData[sprGrp]->members[memberNo];

    *x = sprite->posX;
    *y = sprite->posY;
}

// Move a player's item picture by an offset.
void MBStatusItemOfsApply(s32 playerNo, s32 itemNo, f32 ofsX, f32 ofsY) {
    f32 x;
    f32 y;
    s32 sprGrp;

    sprGrp = mbStatusData[playerNo].sprGrp;
    MBStatusSprPosGet(sprGrp, itemNo + 2, &x, &y);
    x += ofsX;
    y += ofsY;
    HuSprPosSet(sprGrp, itemNo + 2, x, y);
}

// Get the position of a player's item picture.
void MBStatusItemSprPosGet(s32 playerNo, s32 itemNo, f32 *x, f32 *y) {
    MBStatusSprPosGet(mbStatusData[playerNo].sprGrp, (itemNo + 2), x, y);
}

// Set the position of a player's item picture.
void MBStatusItemPosSet(s32 playerNo, s32 itemNo, s16 x, s16 y) {
    HuSprPosSet(mbStatusData[playerNo].sprGrp, (itemNo + 2), x, y);
}

// Set the transparency level of a player's item picture.
void MBStatusItemTPLvlSet(s32 playerNo, s32 itemNo, s16 tpLvl) {
    HuSprAlphaSet(mbStatusData[playerNo].sprGrp, (itemNo + 2), tpLvl);
}

// Set the rotation of a player's item picture.
void MBStatusItemRotSet(s32 playerNo, s32 itemNo, f32 angle) {
    HuSprZRotSet(mbStatusData[playerNo].sprGrp, (itemNo + 2), angle);
}

// Set the scale of a player's item picture.
void MBStatusItemScaleSet(s32 playerNo, s32 itemNo, f32 xScale, f32 yScale) {
    HuSprScaleSet(mbStatusData[playerNo].sprGrp, itemNo + 2, xScale, yScale);
}

// Set the draw priority of a player's item picture.
void MBStatusItemPriSet(s32 playerNo, s32 itemNo, u16 priority) {
    HuSprPriSet(mbStatusData[playerNo].sprGrp, itemNo + 2, priority);
}

// Set attribute bits on a player's item picture.
void MBStatusItemAttrSet(s32 playerNo, s32 itemNo, u16 attr) {
    HuSprAttrSet(mbStatusData[playerNo].sprGrp, itemNo + 2, attr);
}

// Clear attribute bits on a player's item picture. Not called by any C code.
void MBStatusItemAttrReset(s32 playerNo, s32 itemNo, u16 attr) {
    HuSprAttrReset(mbStatusData[playerNo].sprGrp, itemNo + 2, attr);
}

// Set the type field of a sprite group. Used by the status box squash and grow effects.
void func_800F6A88_shared_board(s16 sprGrp, u16 value) {
    HuSprGrpData[sprGrp]->type = value;
}

// Clear a sprite's picture pointer before the picture is freed.
void MBStatusSprBmpClear(s16 sprGrp, s16 memberNo) {
    HuSprGrpData[sprGrp]->members[memberNo]->res = NULL;
}

// Scale the sprites of a player's status box, for the squash and grow effects.
void MBStatusScaleSet(s32 playerNo, f32 xScale, f32 yScale) {
    BoardStatus *status = &mbStatusData[playerNo];
    s32 i;

    switch (status->uiUpdatePaused) {
        case FALSE:
            for (i = 0; i < 14; i++) {
                HuSprScaleSet(status->sprGrp, i, xScale, yScale);
            }
            break;
        case TRUE:
            for (i = 0; i < 5; i++) {
                HuSprScaleSet(status->sprGrp, i, xScale, yScale);
            }
            HuSprScaleSet(status->sprGrp, 9, xScale, yScale);
            break;
    }
}

// Squash the boxes away sideways, before their contents change.
void MBStatusShrink(s32 playerNo) {
    BoardStatus *status;
    f32 angle;
    s32 i, j;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (playerNo == CUR_PLAYER || playerNo == i) {
            status = &mbStatusData[i];
            if (status->uiUpdatePaused == TRUE) {
                func_800F6A88_shared_board(status->sprGrp, 2);
                HuSprPosSet(status->sprGrp, 1, mbStatusSprPosTbl[1][0], mbStatusSprPosTbl[1][1]);
                if (GwPlayer[i].itemNo[0] != ITEM_NONE) {
                    // used for item positions when closing items screen
                    for (j = 0; j < ARRAY_COUNT(GwPlayer->itemNo); j++) {
                        switch (j) {
                            case 0:
                                HuSprPosSet(status->sprGrp, j + 2, j * 0x12 + 3, 5);
                                break;
                            case 1:
                                HuSprPosSet(status->sprGrp, j + 2, j * 0x12 + 3, -5);
                                break;
                            case 2:
                                HuSprPosSet(status->sprGrp, j + 2, j * 0x12 + 3, 5);
                                break;
                        }
                    }
                } else {
                    HuSprPosSet(status->sprGrp, 2, 0x12, 0);
                }
            }
        }
    }

    for (angle = 0.0f; angle <= 90.0f; angle += 15.0f) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            if (playerNo == CUR_PLAYER || playerNo == i) {
                MBStatusScaleSet(i, cosdf(angle), 1.0f);
            }
        }
        HuPrcVSleep();
    }
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (playerNo == CUR_PLAYER || playerNo == i) {
            MBStatusScaleSet(i, 0.0f, 0);
        }
    }
    HuPrcVSleep();
}

// sets item positions when pressing B and you have control of hand cursor
void MBStatusItemPosGet(s32 playerIndex, s32 itemIndex, s32 *xPos, s32 *yPos) {
    s32 xPosTemp;

    if (playerIndex == CUR_PLAYER) {
        playerIndex = GwSystem.current_player_index;
    }

    *xPos = PlayerBoardStatusRootPosition[playerIndex][0] + ITEMS_POS_OFFSET_X;
    *yPos = PlayerBoardStatusRootPosition[playerIndex][1] + ITEMS_POS_OFFSET_Y;

    xPosTemp = *xPos + 3;
    *xPos = xPosTemp + (itemIndex * 18);
    // if item index is 1, move item up on the screen 5 units
    // if item index 0 or 2, move down on the screen 5 units
    if (itemIndex == 1) {
        *yPos -= 5;
    } else {
        *yPos += 5;
    }
}

// Bring squashed boxes back to full width.
void MBStatusGrow(s32 playerNo) {
    s32 x;
    s32 y;
    BoardStatus *status;
    f32 angle;
    s32 i, j;

    for (angle = 90.0f; angle >= 0.0f; angle -= 15.0f) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            if (playerNo == CUR_PLAYER || playerNo == i) {
                MBStatusScaleSet(i, cosdf(angle), 1.0f);
            }
        }
        HuPrcVSleep();
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (playerNo == CUR_PLAYER || playerNo == i) {
            MBStatusScaleSet(i, 1.0f, 1.0f);
            status = &mbStatusData[i];
            if (status->uiUpdatePaused == TRUE) {
                func_800F6A88_shared_board(status->sprGrp, 0);
                x = PlayerBoardStatusRootPosition[i][0] + ITEMS_POS_OFFSET_X;
                y = PlayerBoardStatusRootPosition[i][1] + ITEMS_POS_OFFSET_Y;
                HuSprPosSet(status->sprGrp, 1, x, y);
                if (GwPlayer[i].itemNo[0] != ITEM_NONE) {
                    for (j = 0; j < ARRAY_COUNT(GwPlayer->itemNo); j++) {
                        MBStatusItemPosGet(i, j, &x, &y);
                        HuSprPosSet(status->sprGrp, j + 2, x, y);
                    }
                } else {
                    HuSprPosSet(status->sprGrp, 2, (x + 0x12), y);
                }
            }
        }
    }
    HuPrcVSleep();
}

// draw item icons
void MBStatusItemIconShow(void) {
    mbStatusItemIconDispF = 1;
}

// hide item icons
void MBStatusItemIconHide(void) {
    mbStatusItemIconDispF = 0;
}

// Set the two players of a duel, read by status box move 27.
void MBStatusVsPlayerSet(s32 playerNo1, s32 playerNo2) {
    mbStatusVsPlayerNo1 = playerNo1;
    mbStatusVsPlayerNo2 = playerNo2;
}

// TODO: subsegment align issues. So many things point to rodata aligned to 16, but then certain
// places have issues at 8...confusing
const u8 padRodata[] = "\0\0\0\0\0\0\0";