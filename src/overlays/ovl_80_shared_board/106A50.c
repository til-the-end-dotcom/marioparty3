#include "common.h"
#include "game/board.h"
#include "101840.h"
#include "106A50.h"
#include "105D50.h"

// The four player status boxes: character, coins, stars, rank, items and panel color,
// plus the VS screen and the coin counter that runs coins up and down.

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

s32 D_80101780_shared_board = -1;
s32 D_80101784_shared_board = -1;
s32 D_80101788_shared_board = -1;
s32 D_8010178C_shared_board = -1;
s32 D_80101790_shared_board = 1;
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
RGB D_8010188C_shared_board[] = {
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

s16 D_801018E4_shared_board[][2] = {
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

u8 D_80101928_shared_board[] = {
    0, 4, 0, 0, 8, 0, 12, 16, 20, 24, 0, 0, 0, 0, 32, 32, 32, 32, 28, 28, 28, 28, 0, 0, 0, 4, 0, 36
};

s32 D_80101944_shared_board[] = {
    0x00130107, 0x00130108, 0x00130109, 0x0013010A, 0x0013010B, 0x0013010C, 0x0013010D, 0x0013010E
};

s16 (*D_80101964_shared_board[])[2] = {
    D_8010184C_shared_board,
    D_8010187C_shared_board,
    D_8010186C_shared_board,
    D_8010185C_shared_board,
    D_8010184C_shared_board,
    D_8010183C_shared_board
};

s32 D_8010197C_shared_board[] = {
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

s32 D_801019D0_shared_board[] = {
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

extern s16 D_80105588_shared_board[];
extern RGB D_8010188C_shared_board[];
extern s16 D_801055C2_shared_board;
extern s16 D_801055C4_shared_board;
extern f32 D_801055C8_shared_board;
extern s16 D_801055E4_shared_board;
extern Vec2f D_801055CC_shared_board;
extern Vec2f D_801055DC_shared_board;
extern Vec2f D_801055D4_shared_board;
extern Process* D_80105580_shared_board;

#define SHARED_BOARD_UNK_SIZE_0 4
extern s16 D_801055FC_shared_board[SHARED_BOARD_UNK_SIZE_0];
extern s16 D_80105608_shared_board[SHARED_BOARD_UNK_SIZE_0][3];

// Redraw coin and star digits when they changed.
static void MBStatusNumUpdate(s32 playerIndex) {
    UnkCoinThing coinDigits;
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
            HuSprAttrSet(status->playerIndex, COINS_ONES_DIGIT, 0x8000);
            coinDigits.digits[TENS] = coinDigits.digits[ONES];
        } else {
            HuSprAttrReset(status->playerIndex, COINS_ONES_DIGIT, 0x8000);
        }

        if (coinDigits.digits[HUNDREDS] == 0) {
            coinDigits.digits[HUNDREDS] = DIGIT_X;
        }
        for (i = 0; i < ARRAY_COUNT(coinDigits.digits); i++) {
            HuSprAnmSet(status->playerIndex, i + COINS_HUNDREDS_DIGIT, coinDigits.digits[i], 0);
            HuSprAnmModeSet(status->playerIndex, i + COINS_HUNDREDS_DIGIT, 1);
        }

        status->prevCoins = GwPlayer[playerIndex].coin;
    }

    if (status->prevStars != GwPlayer[playerIndex].star) {
        if (GwPlayer[playerIndex].star > STARS_MAX) {
            HuSprAnmSet(status->playerIndex, STARS_TENS_DIGIT, 9, 0);
            HuSprAnmSet(status->playerIndex, STARS_ONES_DIGIT, 9, 0);
        } else {
            if (GwPlayer[playerIndex].star > (STARS_MAX % 10)) {
                HuSprAnmSet(status->playerIndex, STARS_TENS_DIGIT, (GwPlayer[playerIndex].star / 10), 0);
            } else {
                HuSprAnmSet(status->playerIndex, STARS_TENS_DIGIT, DIGIT_X, 0);
            }
            HuSprAnmSet(status->playerIndex, STARS_ONES_DIGIT, GwPlayer[playerIndex].star % 10, 0);
        }
        HuSprAnmModeSet(status->playerIndex, STARS_TENS_DIGIT, 1);
        HuSprAnmModeSet(status->playerIndex, STARS_ONES_DIGIT, 1);

        status->prevStars = GwPlayer[playerIndex].star;
    }
    coinDigits.unk_08[0] = GwPlayer[playerIndex].coin;
    coinDigits.unk_08[1] = GwPlayer[playerIndex].star;

    for (i = 0; i < ARRAY_COUNT(coinDigits.unk_08); i++) {
        if ((i != 0 && status->counts[i] != coinDigits.unk_08[i]) || (i == 0 && D_801055E8_shared_board[playerIndex] != NULL)) {
            if (status->unk2[i] == 0) {
                HuSprAnmSpeedSet(status->playerIndex, i + 2, 1.0f);
                status->unk2[i] = 0xF;
            }
        }

        if (status->unk2[i] != 0) {
            status->unk2[i]--;
            if (status->unk2[i] == 0) {
                if (i != 0 || D_801055E8_shared_board[playerIndex] == NULL) {
                    HuSprAnmSet(status->playerIndex, i + 2, 0, 0);
                    HuSprAnmSpeedSet(status->playerIndex, i + 2, 0.0f);
                    HuSprAnmModeSet(status->playerIndex, i + 2, 1);
                }
            }
        }
        status->counts[i] = coinDigits.unk_08[i];
    }
    if (status->unk1 != -1) {
        HuSprAnmSet(status->playerIndex, DIGIT_X, status->unk1, 0);
        HuSprAnmModeSet(status->playerIndex, DIGIT_X, 1);
        return;
    }
    if (status->prevRank != BoardPlayerRankCalc(playerIndex)) {
        HuSprAnmSet(status->playerIndex, DIGIT_X, BoardPlayerRankCalc(playerIndex), 0);
        HuSprAnmModeSet(status->playerIndex, DIGIT_X, 1);
        status->prevRank = BoardPlayerRankCalc(playerIndex);
    }
}

void MBStatusAllSprHide(void) {
    s32 i, j;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        BoardStatus *boardStatus = &mbStatusData[i];
        for (j = 0; j < 14; j++) {
            HuSprAttrSet(boardStatus->playerIndex, j, 0x8000);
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
                if (D_80101780_shared_board != -1 &&
                    D_80101784_shared_board != -1 &&
                    i != D_80101780_shared_board &&
                    i != D_80101784_shared_board) {
                    continue;
                }

                status = &mbStatusData[i];

                if (status->uiUpdatePaused == FALSE) {
                    if (status->uiVisible & 1) {
                        for (j = 0; j < 14; j++) {
                            HuSprAttrSet(status->playerIndex, j, 0x8000);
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

                                HuSprResSet(status->playerIndex, j, D_80105588_shared_board[GwPlayer[i].itemNo[j - 11] + 10], 0);
                                HuSprAnmModeSet(status->playerIndex, j, 0);
                                HuSprPriSet(status->playerIndex, j, (i * 5) + 0x478E);
                                HuSprAttrSet(status->playerIndex, j, 0);
                                posNo = j;
                                if (i >= 2) {
                                    posNo = j + 3;
                                }
                                HuSprPosSet(status->playerIndex, j, D_801018E4_shared_board[posNo][0], D_801018E4_shared_board[posNo][1]);
                                HuSprAttrSet(status->playerIndex, j, 0x8000);
                                if (D_80101790_shared_board != 0) {
                                    break;
                                }
                                continue;
                            case 6:
                                if (GwPlayer[i].coin < 10) {
                                    continue;
                                }
                                break;
                        }
                        HuSprAttrReset(status->playerIndex, j, 0x8000);
                    }
                    MBStatusNumUpdate(i);
                } else {
                    if (status->uiVisible & 1) {
                        for (j = 0; j < 5; j++) {
                            HuSprAttrSet(status->playerIndex, j, 0x8000);
                        }
                        HuSprAttrSet(status->playerIndex, 9, 0x8000);
                        continue;
                    }

                    for (j = 0; j < 2; j++) {
                        HuSprAttrReset(status->playerIndex, j, 0x8000);
                    }

                    for (j = 0; j < 3; j++) {
                        if (status->unk_40[j] != -1) {
                            HuSprAttrReset(status->playerIndex, (j + 2), 0x8000);
                        }
                    }

                    if ((GwPlayer[i].stat & 1) && !(status->uiVisible & 1)) {
                        HuSprAttrReset(status->playerIndex, 9, 0x8000);
                    } else {
                        HuSprAttrSet(status->playerIndex, 9, 0x8000);
                    }
                }
                if (status->unkE > 0) {
                    status->unkE--;
                    status->xPos += status->unk_20;
                    status->yPos += status->unk_24;
                    status->unk_20 += status->unk_28;
                    status->unk_24 += status->unk_2C;
                } else if (status->unkE == -1) {
                    status->unkE = -2;
                } else if (status->unkE != -2) {
                    status->xPos = status->unk_18;
                    status->yPos = status->unk_1C;
                    status->unkE = -1;
                }
                HuSprPosSet(status->playerIndex, 0,
                                    (s16)((s32)(status->xPos + 0.5f) + ITEMS_POS_OFFSET_X),
                                    (s16)((s32)(status->yPos + 0.5f) + ITEMS_POS_OFFSET_Y));
            }

            if (D_801055C2_shared_board != -1) {
                D_801055C8_shared_board += 0.1f;
                if (D_801055C8_shared_board > 1.0f) {
                    D_801055C8_shared_board = 1.0f;
                }
                HuSprScaleSet(D_801055C2_shared_board, 0, D_801055C8_shared_board, D_801055C8_shared_board);
                if (D_801055E4_shared_board > 0) {
                    D_801055E4_shared_board--;
                    D_801055CC_shared_board.x += D_801055D4_shared_board.x;
                    D_801055CC_shared_board.y += D_801055D4_shared_board.y;
                    D_801055D4_shared_board.x += D_801055DC_shared_board.x;
                    D_801055D4_shared_board.y += D_801055DC_shared_board.y;
                    HuSprPosSet(D_801055C2_shared_board, 0,
                                        D_801055CC_shared_board.x,
                                        D_801055CC_shared_board.y);
                }
            }
        }
        HuPrcVSleep();
    }
}

static void MBStatusCharSprCreate(s32 playerIndex) {
    s16 sprGrp;

    sprGrp = mbStatusData[playerIndex].playerIndex;
    HuSprResSet(sprGrp, 1, D_80105588_shared_board[playerIndex + 1], 0);
    HuSprAnmModeSet(sprGrp, 1, 0);
    HuSprPriSet(sprGrp, 1, ((playerIndex * 5) + 0x4790));
    HuSprAttrSet(sprGrp, 1, 0);
    HuSprPosSet(sprGrp, 1, D_801018E4_shared_board[1][0], D_801018E4_shared_board[1][1]);
}

static void MBStatusIconSprCreate(s32 playerNo) {
    s32 i;
    s16 sprGrp = mbStatusData[playerNo].playerIndex;

    for (i = 0; i < 2; i++) {
        HuSprResSet(sprGrp, i + 2, D_80105588_shared_board[i + 5], 0);
        HuSprPriSet(sprGrp, i + 2, ((playerNo * 5) + 0x4790));
        HuSprAttrReset(sprGrp, i + 2, 0xFFFF);
        HuSprAttrSet(sprGrp, i + 2, 0x1000);
        HuSprZRotSet(sprGrp, i + 2, 0.0f);
        HuSprPosSet(sprGrp, i + 2, D_801018E4_shared_board[i + 2][0], D_801018E4_shared_board[i + 2][1]);
        HuSprAnmSpeedSet(sprGrp, i + 2, 0.0f);
        HuSprAlphaSet(sprGrp, i + 2, 0x100);
    }
}

static void MBStatusNumSprCreate(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    s16 sprGrp;
    void *data;
    s32 i;

    status->prevCoins = -1;
    status->prevStars = -1;
    data = DataRead(0x1300CF);
    status->unk_3A = HuSprResRead(data);
    sprGrp = status->playerIndex;
    for (i = 0; i < 5; i++) {
        HuSprResSet(sprGrp, i + 4, status->unk_3A, 0);
        HuSprAnmModeSet(sprGrp, i + 4, 1);
        HuSprAnmSet(sprGrp, i + 4, 0xA, 0);
        HuSprPriSet(sprGrp, i + 4, ((playerNo * 5) + 0x4790));
        HuSprAttrReset(sprGrp, i + 4, 0xFFFF);
        HuSprAttrSet(sprGrp, i + 4, 0);
        HuSprPosSet(sprGrp, i + 4, D_801018E4_shared_board[i + 4][0], D_801018E4_shared_board[i + 4][1]);
        HuSprColorSet(sprGrp, i + 4, 0xFF, 0xFF, 0xFF);
        HuSprAlphaSet(sprGrp, i + 4, 0x100);
        HuSprZRotSet(sprGrp, i + 4, 0.0f);
    }
    DataClose(data);
}

static void MBStatusBackSprCreate(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    s16 sprGrp = HuSprGrpCreate(0xE, 2);

    status->playerIndex = sprGrp;
    HuSprResSet(sprGrp, 0, D_80105588_shared_board[0], 0);
    HuSprPriSet(sprGrp, 0, ((playerNo * 5) + 0x4790));
    HuSprAttrSet(sprGrp, 0, 0x1000);
    HuSprPosSet(sprGrp, 0, 0, 0);
}

static void MBStatusRankSprCreate(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    s16 sprGrp;

    status->prevRank = -1;
    sprGrp = status->playerIndex;
    HuSprResSet(sprGrp, 0xA, D_80105588_shared_board[8], 0);
    HuSprAnmModeSet(sprGrp, 0xA, 1);
    HuSprAnmSet(sprGrp, 0xA, 0, 0);
    HuSprPriSet(sprGrp, 0xA, ((playerNo * 5) + 0x478F));
    HuSprAttrSet(sprGrp, 0xA, 0);
    HuSprPosSet(sprGrp, 0xA, D_801018E4_shared_board[10][0], D_801018E4_shared_board[10][1]);
}

static void MBStatusComSprCreate(s32 playerNo) {
    s16 sprGrp;

    sprGrp = mbStatusData[playerNo].playerIndex;
    HuSprResSet(sprGrp, 9, D_80105588_shared_board[9], 0);
    HuSprAnmModeSet(sprGrp, 9, 0);
    HuSprPriSet(sprGrp, 9, ((playerNo * 5) + 0x478E));
    HuSprAttrSet(sprGrp, 9, 0);
    HuSprPosSet(sprGrp, 9, D_801018E4_shared_board[9][0], D_801018E4_shared_board[9][1]);
    if (!(GwPlayer[playerNo].stat & 1)) {
        HuSprAttrSet(sprGrp, 9, 0x8000);
    }
}

static void MBStatusItemIconSprCreate(s32 playerNo) {
    s32 sprGrp = mbStatusData[playerNo].playerIndex;
    s16 posNo;
    s32 i;
    s32 curItem;

    for (i = 0; i < ARRAY_COUNT(GwPlayer->itemNo); i++) {
        curItem = GwPlayer[playerNo].itemNo[i];
        curItem = (curItem == -1) ? 0 : curItem;
        HuSprResSet(sprGrp, i + 0xB, D_80105588_shared_board[curItem + 10], 0);
        HuSprAnmModeSet(sprGrp, i + 0xB, 0);
        HuSprPriSet(sprGrp, i + 0xB, ((playerNo * 5) + 0x478E));
        HuSprAttrSet(sprGrp, i + 0xB, 0);
        posNo = i + 0xB;
        if (playerNo >= 2) {
            posNo = i + 0xE;
        }
        HuSprPosSet(sprGrp, i + 0xB, D_801018E4_shared_board[posNo][0], D_801018E4_shared_board[posNo][1]);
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

    anims = D_80105588_shared_board;
    // unk sprite id
    data = DataRead(0x13010F);
    anims[0] = HuSprResRead(data);
    DataClose(data);

    // create player sprite ids
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        data = DataRead(D_80101944_shared_board[GwPlayer[i].chr]);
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
        data = DataRead(D_801019D0_shared_board[i]);
        anims[i + 10] = HuSprResRead(data);
        DataClose(data);
    }
}

static void MBStatusAnimKill(void) {
    s32 i;
    s16 *anims = D_80105588_shared_board;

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

static void sMBStatusCreate(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    s32 i;

    for (i = 0; i < ARRAY_COUNT(status->unk2); i++) {
        status->unk2[i] = 0;
    }

    status->counts[0] = GwPlayer[playerNo].coin;
    status->counts[1] = GwPlayer[playerNo].star;
    status->uiVisible = 0;
    status->unk1 = -1;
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
    D_801055E8_shared_board[playerNo] = NULL;
    status->unk30 = 0;
}

// Create the boxes for all four players.
void MBStatusInit(void) {
    s32 i, j;

    MBStatusAnimCreate();

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        sMBStatusCreate(i);
    }

    D_80105580_shared_board = omAddPrcObj(MBStatusMain, 0, 0x2000, 0);
    omPrcSetStatBit(D_80105580_shared_board, 0x80);

    D_801055C4_shared_board = -1;
    D_801055C2_shared_board = -1;
    D_80101780_shared_board = -1;
    D_80101784_shared_board = -1;

    for (i = 0; i < SHARED_BOARD_UNK_SIZE_0; i++) {
        D_801055FC_shared_board[i] = -1;
        for (j = 0; j < ARRAY_COUNT_2D_COLS(D_80105608_shared_board); j++) {
            D_80105608_shared_board[i][j] = -1;
        }
    }
}

static void sMBStatusKill(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    s32 i;

    HuSprGrpKill(status->playerIndex);

    switch (status->uiUpdatePaused) {
        case 0:
            HuSprKill(status->unk_3A);
            break;
        case 1:
            for (i = 0; i < 3; i++) {
                if (status->unk_40[i] != -1) {
                    HuSprKill(status->unk_40[i]);
                    status->unk_40[i] = -1;
                }
            }
    }

    if (status->unk30 != 0) {
        omDelObj(status->unk30);
        status->unk30 = 0;
    }

    if (D_801055E8_shared_board[playerNo] != NULL) {
        omDelObj(D_801055E8_shared_board[playerNo]);
        D_801055E8_shared_board[playerNo] = NULL;
    }
}

void MBStatusClose(void) {
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        sMBStatusKill(i);
    }

    MBStatusAnimKill();
    HuPrcKill(D_80105580_shared_board);
    MBVsSprKill();
    D_80101780_shared_board = -1;
    D_80101784_shared_board = -1;
}

// Tint a box and remember the color as the player's space type.
void MBStatusColorSet(u32 playerNo, s32 color) {
    if (playerNo < MB_MAX_PLAYERS) {
        HuSprColorSet(mbStatusData[playerNo].playerIndex, 0, D_8010188C_shared_board[color].r, D_8010188C_shared_board[color].g, D_8010188C_shared_board[color].b);
        mbStatusData[playerNo].spaceType = color;
    }
}

s32 MBStatusColorGet(s32 playerNo) {
    return mbStatusData[playerNo].spaceType;
}

void MBStatusRankSet(s32 playerNo, s32 rank) {
    mbStatusData[playerNo].unk1 = rank;
}

void MBStatusPosSet(s32 playerIndex, s16 x, s16 y) {
    BoardStatus *status;

    status = &mbStatusData[playerIndex];
    status->unk_18 = x;
    status->xPos = x;
    status->unk_1C = y;
    status->yPos = y;
    status->unk_20 = status->unk_24 = 0;
    status->unkE = -2;
    HuSprPosSet(status->playerIndex, 0, x + ITEMS_POS_OFFSET_X, y + ITEMS_POS_OFFSET_Y);
}

void MBStatusDispSideSet(s32 playerNo, s32 layout) {
    s32 index = (layout * 4) + playerNo;
    MBStatusPosSet(playerNo, PlayerBoardStatusRootPosition[index][0], PlayerBoardStatusRootPosition[index][1]);
}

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
        if ((mode == 22) && (i != D_80101780_shared_board)) continue;
        if ((mode == 23) && (i != D_80101784_shared_board)) continue;
        if ((mode == 24) && (i != D_80101784_shared_board)) continue;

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
            MBStatusPosSet(D_80101780_shared_board,
                           PlayerBoardStatusRootPosition[4][0],
                           PlayerBoardStatusRootPosition[4][1] + 0x20);
            break;
        case 23:
            MBStatusPosSet(D_80101784_shared_board,
                           PlayerBoardStatusRootPosition[5][0],
                           PlayerBoardStatusRootPosition[5][1] + 0x20);
            break;
        case 24:
            MBStatusPosSet(D_80101784_shared_board,
                           PlayerBoardStatusRootPosition[5][0],
                           PlayerBoardStatusRootPosition[5][1]);
            break;
        }

        status->unkE = 19;
        switch (mode) {
        case 25: // 0xCC
        case 26: // 0xD0
            status->unkE = 5;
            goto dummy;
        case 6: // 0x80
        case 7:
        case 8:
        case 9: // 0x8C
            status->unkE = 15;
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
            status->unk_18 = PlayerBoardStatusRootPosition[D_80101928_shared_board[mode] + i][0];
            status->unk_1C = PlayerBoardStatusRootPosition[D_80101928_shared_board[mode] + i][1];
            break;
        case 2: // 0x70
            status->unk_18 = D_80101964_shared_board[group1Count][slot[i]][0];
            status->unk_1C = D_80101964_shared_board[group1Count][slot[i]][1];
            status->unkE = 9;
            break;
        case 5:
            /* Slide off whichever side of the screen it is already on. */
            if (status->xPos >= 160.0f) {
                status->unk_18 = status->xPos + 1920.0f;
            } else {
                status->unk_18 = status->xPos - 1920.0f;
            }
            status->unk_1C = status->yPos;
            status->unkE = 19;
            break;
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
            status->unk_18 = PlayerBoardStatusRootPosition[D_80101928_shared_board[mode] + i][0];
            status->unk_1C = status->yPos;
            break;
        case 22:
            status->unk_18 = PlayerBoardStatusRootPosition[0][0];
            status->unk_1C = PlayerBoardStatusRootPosition[0][1] + 0x20;
            break;
        case 23:
            status->unk_18 = PlayerBoardStatusRootPosition[1][0];
            status->unk_1C = PlayerBoardStatusRootPosition[1][1] + 0x20;
            break;
        case 24:
            status->unk_18 = PlayerBoardStatusRootPosition[1][0];
            status->unk_1C = PlayerBoardStatusRootPosition[1][1];
            break;
        case 27:
            if (i == D_80101788_shared_board) {
                status->unk_18 = PlayerBoardStatusRootPosition[D_80101928_shared_board[mode]][0];
                status->unk_1C = PlayerBoardStatusRootPosition[D_80101928_shared_board[mode]][1];
            } else if (i == D_8010178C_shared_board) {
                status->unk_18 = PlayerBoardStatusRootPosition[D_80101928_shared_board[mode] + 1][0];
                status->unk_1C = PlayerBoardStatusRootPosition[D_80101928_shared_board[mode] + 1][1];
            } else {
                status->unk_18 = PlayerBoardStatusRootPosition[D_80101928_shared_board[mode] + 2 + i][0];
                status->unk_1C = PlayerBoardStatusRootPosition[D_80101928_shared_board[mode] + 2 + i][1];
            }
            break;
        }

        status->unk_20 = status->unk_28 = (2.0f * (status->unk_18 - status->xPos)) / (f32) ((status->unkE + 1) * (status->unkE + 1));
        status->unk_24 = status->unk_2C = (2.0f * (status->unk_1C - status->yPos)) / (f32) ((status->unkE + 1) * (status->unkE + 1));

        if (mode == 5) {
            D_801055D4_shared_board.x = D_801055DC_shared_board.x = 0.0f;
            D_801055D4_shared_board.y = D_801055DC_shared_board.y = 2.0f;
            D_801055E4_shared_board = status->unkE;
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
        if (mbStatusData[i].unkE != -2) {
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

void MBVsSprCreate(void) {
    void *data;

    if (D_801055C2_shared_board == -1) {
        D_801055C2_shared_board = HuSprGrpCreate(1, 0);
        data = DataRead(0x130115);
        D_801055CC_shared_board.y = 158.0f;
        D_801055C4_shared_board = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(D_801055C2_shared_board, 0, D_801055C4_shared_board, 0);
        HuSprPriSet(D_801055C2_shared_board, 0, 0x4780);
        HuSprAttrSet(D_801055C2_shared_board, 0, 0x1000);
        HuSprPosSet(D_801055C2_shared_board, 0, 0xA0, D_801055CC_shared_board.y);
        HuSprScaleSet(D_801055C2_shared_board, 0, 0.0f, 0.0f);
        D_801055C8_shared_board = 0.0f;
        D_801055CC_shared_board.x = 160.0f;
        D_801055D4_shared_board.x = D_801055D4_shared_board.y = 0.0f;

        D_801055E4_shared_board = 0;
    }
}

void MBVsSprCreateY(f32 x, f32 y) {
    void *data;

    if (D_801055C2_shared_board == -1) {
        D_801055C2_shared_board = HuSprGrpCreate(1, 5);
        data = DataRead(0x130115);
        D_801055CC_shared_board.y = y;
        D_801055C4_shared_board = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(D_801055C2_shared_board, 0, D_801055C4_shared_board, 0);
        HuSprPriSet(D_801055C2_shared_board, 0, 0x4780);
        HuSprAttrSet(D_801055C2_shared_board, 0, 0x1000);
        HuSprPosSet(D_801055C2_shared_board, 0, 0xA0, D_801055CC_shared_board.y);
        HuSprScaleSet(D_801055C2_shared_board, 0, 0.0f, 0.0f);
        D_801055C8_shared_board = 0.0f;
        D_801055CC_shared_board.x = x;
        D_801055D4_shared_board.x = D_801055D4_shared_board.y = 0.0f;
        D_801055E4_shared_board = 0;
    }
}

void MBVsSprKill(void) {
    if (D_801055C2_shared_board != -1) {
        HuSprGrpKill(D_801055C2_shared_board);
        D_801055C2_shared_board = -1;
    }
    if (D_801055C4_shared_board != -1) {
        HuSprKill(D_801055C4_shared_board);
        D_801055C4_shared_board = -1;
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
        HuSprScaleSet(status->playerIndex, i, scaleX, scaleY);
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

    if (status->unk30 == NULL) {
        obj = omAddObj(-0x8000, 0, 0, -1, sMBStatusPulseMain);
        status->unk30 = obj;
        obj->rot.x = 0;
        obj->work[0] = playerNo;
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            for (j = 0; j < 0xE; j++) {
                HuSprScaleSet(mbStatusData[i].playerIndex, j, 1.0f, 1.0f);
            }
        }
    }
}

// Stop a box pulsing.
void MBStatusPulseStop(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    s32 i;

    if (status->unk30 != NULL) {
        omDelObj(status->unk30);
        status->unk30 = 0;
        for (i = 0; i < 0xE; i++) {
            HuSprScaleSet(status->playerIndex, i, 1.0f, 1.0f);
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
            D_801055E8_shared_board[obj->work[0]] = NULL;
            omDelObj(obj);
            return;
        }
        obj->scale.y += obj->scale.x;
    }

    obj->scale.y -= 1.0f;
    obj->scale.z += 2.0f;
}

void MBCoinTakeCreateSound(s32 playerIndex, s32 coinAmount, s32 soundF) {
    if (coinAmount != 0) {
        if (D_801055E8_shared_board[playerIndex] != NULL) {
            MBPlayerCoinAdd(playerIndex, coinAmount);
            return;
        }

        if ((GwPlayer[playerIndex].coin == 0) && (coinAmount < 0)) {
            return;
        }

        D_801055E8_shared_board[playerIndex] = omAddObj(-0x8000, 0, 0, -1, sMBCoinTakeMain);
        D_801055E8_shared_board[playerIndex]->work[0] = playerIndex;
        D_801055E8_shared_board[playerIndex]->trans.x = coinAmount;

        D_801055E8_shared_board[playerIndex]->scale.x = coinAmount > 0.0f ? (30.0f / coinAmount) : (30.0f / (0.0f - coinAmount));

        (D_801055E8_shared_board[playerIndex])->scale.y = 0.0f;
        (D_801055E8_shared_board[playerIndex])->scale.z = 3.0f;
        (D_801055E8_shared_board[playerIndex])->work[3] = soundF;
    }
}

void MBCoinTakeCreate(s32 playerNo, s32 coinAmount) {
    MBCoinTakeCreateSound(playerNo, coinAmount, 1);
}

s32 MBCoinTakeCheck(s32 playerNo) {
    if (D_801055E8_shared_board[playerNo]) {
        return TRUE;
    } else {
        return FALSE;
    }
}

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

void MBStatusDuelRivalSet(s32 playerNo) {
    D_80101784_shared_board = playerNo;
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

    D_80105580_shared_board = omAddPrcObj(MBStatusMain, 0, 0x2000, 0);
    omPrcSetStatBit(D_80105580_shared_board, 0x80);
    D_801055C4_shared_board = -1;
    D_801055C2_shared_board = -1;
}

// Remove the two boxes set below.
void MBStatusDuelClose(void) {
    sMBStatusKill(D_80101780_shared_board);
    sMBStatusKill(D_80101784_shared_board);
    MBStatusAnimKill();
    HuPrcKill(D_80105580_shared_board);
    MBVsSprKill();
    D_80101780_shared_board = -1;
    D_80101784_shared_board = -1;
}

void MBStatusDuelPlayerSet(s32 playerNo1, s32 playerNo2) {
    D_80101780_shared_board = playerNo1;
    D_80101784_shared_board = playerNo2;
}

void func_800F5F60_shared_board(void) {
    MBStatusDispMoveSet(0x16);
}

void func_800F5F7C_shared_board(void) {
    MBStatusDispMoveSet(0x17);
}

static void MBStatusItemSprCreate(s32 playerNo, s32 screenPosF) {
    BoardStatus *status = &mbStatusData[playerNo];
    s16 sprGrp = status->playerIndex;
    void *data = NULL;
    s32 x;
    s32 y;
    s16 i;
    
    for (i = 0; i < ARRAY_COUNT(GwPlayer->itemNo); i++) {
        data = NULL;
        if (GwPlayer[playerNo].itemNo[i] != ITEM_NONE) {
            data = DataRead(D_8010197C_shared_board[GwPlayer[playerNo].itemNo[i]]);
        } else {
            if (i == 0) {
                data = DataRead(0x13025E);
            }
        }

        if (data != NULL) {
            status->unk_40[i] = HuSprResRead(data);
            DataClose(data);
            HuSprResSet(sprGrp, i + 2, status->unk_40[i], 0);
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
                    HuSprPosSet(status->playerIndex, i + 2, x, y);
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

                    HuSprPosSet(status->playerIndex, 2, xPos, yPos);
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
            status->unk_40[i] = -1;
        }
    }
}

void MBStatusItemIconSprReinit(s32 playerNo) {
    if (playerNo == CUR_PLAYER) {
        playerNo = GwSystem.current_player_index;
    }
    MBStatusItemIconSprCreate(playerNo);
}

void MBStatusItemSprKill(s32 playerIndex) {
    BoardStatus *status;
    s32 i;

    if (playerIndex == CUR_PLAYER) {
        playerIndex = GwSystem.current_player_index;
    }

    status = &mbStatusData[playerIndex];

    for (i = 0; i < ARRAY_COUNT(status->unk_40); i++) {
        if (status->unk_40[i] != -1) {
            MBStatusSprBmpClear(status->playerIndex, i + 2);
            HuSprKill(status->unk_40[i]);
            status->unk_40[i] = -1;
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
                for (i = 0; i < ARRAY_COUNT(status->unk_40); i++) {
                    if (status->unk_40[i] != -1) {
                        HuSprAttrSet(status->playerIndex, i + 2, 0x8000);
                        HuSprKill(status->unk_40[i]);
                        status->unk_40[i] = -1;
                    }
                }

                MBStatusIconSprCreate(playerNo);
                MBStatusNumSprCreate(playerNo);
                MBStatusRankSprCreate(playerNo);
                MBStatusItemIconSprCreate(playerNo);
                break;

            case TRUE:
                for (i = 0; i < 2; i++) {
                    HuSprAttrSet(status->playerIndex, i + 2, 0x8000);
                    HuSprAnmModeSet(status->playerIndex, i + 2, 0);
                }

                HuSprKill(status->unk_3A);

                for (i = 0; i < 5; i++) {
                    HuSprAttrSet(status->playerIndex, i + 4, 0x8000);
                    HuSprAnmModeSet(status->playerIndex, i + 4, 0);
                }

                status->unk_3A = -1;
                HuSprAttrSet(status->playerIndex, 0xA, 0x8000);
                HuSprAnmModeSet(status->playerIndex, 0xA, 0);

                for (i = 0; i < ARRAY_COUNT(GwPlayer->itemNo); i++) {
                    HuSprAttrSet(status->playerIndex, i + 0x0B, 0x8000);
                    HuSprAnmModeSet(status->playerIndex, i + 0x0B, 0);
                }
                MBStatusItemSprCreate(playerNo, 0);
                break;
        }
    }
}

void MBStatusItemDispSetAll(s32 dispF) {
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        MBStatusItemDispSet(i, dispF);
    }
}

s32 MBStatusItemDispGet(s32 playerNo) {
    return mbStatusData[playerNo].uiUpdatePaused;
}

void MBStatusSprPosGet(s16 sprGrp, s16 memberNo, f32 *x, f32 *y) {
    HuSprite *sprite = HuSprGrpData[sprGrp]->members[memberNo];

    *x = sprite->unk_48;
    *y = sprite->unk_4C;
}

void MBStatusItemOfsApply(s32 playerNo, s32 itemNo, f32 ofsX, f32 ofsY) {
    f32 x;
    f32 y;
    s32 sprGrp;

    sprGrp = mbStatusData[playerNo].playerIndex;
    MBStatusSprPosGet(sprGrp, itemNo + 2, &x, &y);
    x += ofsX;
    y += ofsY;
    HuSprPosSet(sprGrp, itemNo + 2, x, y);
}

void MBStatusItemSprPosGet(s32 playerNo, s32 itemNo, f32 *x, f32 *y) {
    MBStatusSprPosGet(mbStatusData[playerNo].playerIndex, (itemNo + 2), x, y);
}

void MBStatusItemPosSet(s32 playerNo, s32 itemNo, s16 x, s16 y) {
    HuSprPosSet(mbStatusData[playerNo].playerIndex, (itemNo + 2), x, y);
}

void MBStatusItemTPLvlSet(s32 playerNo, s32 itemNo, s16 tpLvl) {
    HuSprAlphaSet(mbStatusData[playerNo].playerIndex, (itemNo + 2), tpLvl);
}

void MBStatusItemRotSet(s32 playerNo, s32 itemNo, f32 angle) {
    HuSprZRotSet(mbStatusData[playerNo].playerIndex, (itemNo + 2), angle);
}

void MBStatusItemScaleSet(s32 playerNo, s32 itemNo, f32 xScale, f32 yScale) {
    HuSprScaleSet(mbStatusData[playerNo].playerIndex, itemNo + 2, xScale, yScale);
}

void MBStatusItemPriSet(s32 playerNo, s32 itemNo, u16 priority) {
    HuSprPriSet(mbStatusData[playerNo].playerIndex, itemNo + 2, priority);
}

void MBStatusItemAttrSet(s32 playerNo, s32 itemNo, u16 attr) {
    HuSprAttrSet(mbStatusData[playerNo].playerIndex, itemNo + 2, attr);
}

void MBStatusItemAttrReset(s32 playerNo, s32 itemNo, u16 attr) {
    HuSprAttrReset(mbStatusData[playerNo].playerIndex, itemNo + 2, attr);
}

void func_800F6A88_shared_board(s16 sprGrp, u16 value) {
    HuSprGrpData[sprGrp]->unk_08 = value;
}

void MBStatusSprBmpClear(s16 sprGrp, s16 memberNo) {
    HuSprGrpData[sprGrp]->members[memberNo]->unk_84 = NULL;
}

void MBStatusScaleSet(s32 playerNo, f32 xScale, f32 yScale) {
    BoardStatus *status = &mbStatusData[playerNo];
    s32 i;

    switch (status->uiUpdatePaused) {
        case FALSE:
            for (i = 0; i < 14; i++) {
                HuSprScaleSet(status->playerIndex, i, xScale, yScale);
            }
            break;
        case TRUE:
            for (i = 0; i < 5; i++) {
                HuSprScaleSet(status->playerIndex, i, xScale, yScale);
            }
            HuSprScaleSet(status->playerIndex, 9, xScale, yScale);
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
                func_800F6A88_shared_board(status->playerIndex, 2);
                HuSprPosSet(status->playerIndex, 1, D_801018E4_shared_board[1][0], D_801018E4_shared_board[1][1]);
                if (GwPlayer[i].itemNo[0] != ITEM_NONE) {
                    // used for item positions when closing items screen
                    for (j = 0; j < ARRAY_COUNT(GwPlayer->itemNo); j++) {
                        switch (j) {
                            case 0:
                                HuSprPosSet(status->playerIndex, j + 2, j * 0x12 + 3, 5);
                                break;
                            case 1:
                                HuSprPosSet(status->playerIndex, j + 2, j * 0x12 + 3, -5);
                                break;
                            case 2:
                                HuSprPosSet(status->playerIndex, j + 2, j * 0x12 + 3, 5);
                                break;
                        }
                    }
                } else {
                    HuSprPosSet(status->playerIndex, 2, 0x12, 0);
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
                func_800F6A88_shared_board(status->playerIndex, 0);
                x = PlayerBoardStatusRootPosition[i][0] + ITEMS_POS_OFFSET_X;
                y = PlayerBoardStatusRootPosition[i][1] + ITEMS_POS_OFFSET_Y;
                HuSprPosSet(status->playerIndex, 1, x, y);
                if (GwPlayer[i].itemNo[0] != ITEM_NONE) {
                    for (j = 0; j < ARRAY_COUNT(GwPlayer->itemNo); j++) {
                        MBStatusItemPosGet(i, j, &x, &y);
                        HuSprPosSet(status->playerIndex, j + 2, x, y);
                    }
                } else {
                    HuSprPosSet(status->playerIndex, 2, (x + 0x12), y);
                }
            }
        }
    }
    HuPrcVSleep();
}

// draw item icons
void func_800F70F8_shared_board(void) {
    D_80101790_shared_board = 1;
}

// hide item icons
void func_800F7108_shared_board(void) {
    D_80101790_shared_board = 0;
}

void MBStatusVsPlayerSet(s32 playerNo1, s32 playerNo2) {
    D_80101788_shared_board = playerNo1;
    D_8010178C_shared_board = playerNo2;
}

//TODO: subsegment align issues. So many things point to rodata aligned to 16, but then certain places have issues at 8...confusing
const u8 padRodata[] = "\0\0\0\0\0\0\0";