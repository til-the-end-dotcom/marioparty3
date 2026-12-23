#include "common.h"
#include "game/board.h"
#include "duelResult2.h"

extern u16 D_800D530C_main;

void duelResult2_ExitAfterFade(omObjData *);

void duelResult2_BoardSystemsClose(void);

void MBDModelInit(void);
void MBDPlayerModelInit(void);
void MBDSprSetInit(void);

void MBDPlayerModelKillAll(void);
void MBDWaitModelKill(void);
void MBDSprSetKillAll(void);

s32 HuAnimDataRead(void *);

extern s16 duelResult2_TumbleFaceLink;
void HmfAnimHide(HmfData *);
void HmfAnimShow(HmfData *);
extern MotionLinkWork *HmfAnimTbl;

extern s16 duelResult2_TumbleFaceAnim;
void HmfAnimFlagSet(s16, s32, s32);

#include "game/board.h"

extern BoardResultSprites *duelResult2_PlaceRow[3];
extern BoardResultSprites *duelResult2_HeadingSprite;

void duelResult2_InitView(void);
void duelResult2_BoardSystemsInit(void);
void duelResult2_WatchEnd(omObjData *);
s32 MBDRand(f32);
void duelResult2_Main(void);
extern s32 duelResult2_TumbleReaction[16];

// Overlay entry point.
void duelResult2_OverlayMain(void) {
    u32 i;

    omInitObjMan(80, 80);
    duelResult2_InitView();
    duelResult2_BoardSystemsInit();
    HuWinInit();
    omAddPrcObj(duelResult2_Main, 0x300, 0x4000, 0);
    omAddObj(0x1000, 0, 0, -1, duelResult2_WatchEnd);
    // Pick a random face for Tumble for each statistic, never the same twice in a row.
    for (i = 0; i < 16; i++) {
        do {
            duelResult2_TumbleReaction[i] = MBDRand(7.0f);
        } while (i != 0 && duelResult2_TumbleReaction[i - 1] == duelResult2_TumbleReaction[i]);
    }
}

// Creates Tumble's face animation and returns its motion.
s16 duelResult2_CreateTumbleFaceAnim(s16 model, s32 dataNum, char *name) {
    void *data = DataRead(dataNum);
    s32 anim;
    s16 motion;

    anim = HmfAnimCreate(HmfModelData[model].hmf, data, 0, name);
    duelResult2_TumbleFaceAnim = anim;
    HmfAnimFlagSet(anim, 1, 1);
    DataClose(data);
    motion = HmfAnimTbl[(s16)anim].unk_00;
    duelResult2_TumbleFaceLink = HmfAnimLink(HmfModelData[model].hmf, anim, 0, name);
    Hu3DModelRemakeStatic(model);
    return motion;
}

// Changes Tumble's face motion, or stops it with -1.
void duelResult2_SetTumbleFace(s16 model, s16 motion) {
    MotionLinkWork *work;

    if (duelResult2_TumbleFaceLink != 0xFF) {
        if (motion == -1) {
            HmfAnimHide(HmfModelData[model].hmf);
        } else {
            HmfAnimShow(HmfModelData[model].hmf);
            work = &HmfAnimTbl[duelResult2_TumbleFaceLink];
            work->unk_00 = motion;
            work->unk_04 = 0;
            work->unk_0A = 0;
            work->unk_06 = 0;
            work->unk_02 = 0;
        }
    }
}

// Loads a face motion file.
s16 duelResult2_LoadFaceMotion(s32 dirAndFile) {
    void *data = DataRead(dirAndFile);
    s16 result = HuAnimDataRead(data);

    DataClose(data);
    return result;
}

typedef struct DuelResult2Arr4 {
    s32 v[4];
} DuelResult2Arr4;
typedef struct DuelResult2Files {
    s32 v[2][3];
} DuelResult2Files;
typedef struct DuelResult2Chars {
    s32 v[8];
} DuelResult2Chars;
extern DuelResult2Files duelResult2_NameFiles;
extern DuelResult2Files duelResult2_RankFiles;
extern DuelResult2Chars duelResult2_PlaceChrFiles;
extern DuelResult2Arr4 duelResult2_PlaceRowX;
extern s16 kakusiMasuItemHis[];
BoardResultSprites *MBDSprSetCreate(s16, s16);

// Create the sprites of the places screen.
void duelResult2_PlaceSpritesCreate(void) {
    DuelResult2Files nameFiles;
    DuelResult2Files rankFiles;
    DuelResult2Chars chrFiles;
    DuelResult2Arr4 rowX;
    void *data;
    s32 i;
    s32 j;

    nameFiles = duelResult2_NameFiles;
    rankFiles = duelResult2_RankFiles;
    chrFiles = duelResult2_PlaceChrFiles;
    rowX = duelResult2_PlaceRowX;
    for (i = 0; i < 2; i++) {
        duelResult2_PlaceRow[i] = MBDSprSetCreate(11, 2);
        for (j = 0; j < 3; j++) {
            data = DataRead(nameFiles.v[i][j]);
            duelResult2_PlaceRow[i]->sprites[j + 1] = HuSprResRead(data);
            DataClose(data);
            HuSprResSet(duelResult2_PlaceRow[i]->group, j + 1, duelResult2_PlaceRow[i]->sprites[j + 1], 0);
            HuSprPriSet(duelResult2_PlaceRow[i]->group, j + 1, 0x62 - j);
            HuSprAttrSet(duelResult2_PlaceRow[i]->group, j + 1, 0x4000);
            HuSprPosSet(duelResult2_PlaceRow[i]->group, j + 1, rowX.v[j], 0);
        }
        data = DataRead(chrFiles.v[GwPlayer[i].chr]);
        j = 4;
        duelResult2_PlaceRow[i]->sprites[4] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(duelResult2_PlaceRow[i]->group, 4, duelResult2_PlaceRow[i]->sprites[4], 0);
        HuSprPriSet(duelResult2_PlaceRow[i]->group, 4, 0x5F);
        HuSprAttrSet(duelResult2_PlaceRow[i]->group, 4, 0x4000);
        HuSprPosSet(duelResult2_PlaceRow[i]->group, 4, rowX.v[3], 1);
        if (GwPlayer[i].star >= 10) {
            data = DataRead(0xC0086);
            duelResult2_PlaceRow[i]->sprites[j + 1] = HuSprResRead(data);
        } else {
            data = DataRead(0xC003C);
            duelResult2_PlaceRow[i]->sprites[j + 1] = HuSprResRead(data);
        }
        DataClose(data);
        HuSprResSet(duelResult2_PlaceRow[i]->group, j + 1, duelResult2_PlaceRow[i]->sprites[j + 1], (s8)(GwPlayer[i].star / 10));
        HuSprPriSet(duelResult2_PlaceRow[i]->group, j + 1, 0x62 - j);
        HuSprAttrSet(duelResult2_PlaceRow[i]->group, j + 1, 0x4000);
        HuSprPosSet(duelResult2_PlaceRow[i]->group, j + 1, 0x44, 4);
        j = 5;
        data = DataRead(0xC0086);
        duelResult2_PlaceRow[i]->sprites[j + 1] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(duelResult2_PlaceRow[i]->group, j + 1, duelResult2_PlaceRow[i]->sprites[j + 1], (s8)(GwPlayer[i].star % 10));
        HuSprPriSet(duelResult2_PlaceRow[i]->group, j + 1, 0x62 - j);
        HuSprAttrSet(duelResult2_PlaceRow[i]->group, j + 1, 0x4000);
        HuSprPosSet(duelResult2_PlaceRow[i]->group, j + 1, 0x54, 4);
        j = 6;
        if (GwPlayer[i].coin >= 100) {
            data = DataRead(0xC0086);
            duelResult2_PlaceRow[i]->sprites[j + 1] = HuSprResRead(data);
        } else {
            data = DataRead(0xC003C);
            duelResult2_PlaceRow[i]->sprites[j + 1] = HuSprResRead(data);
        }
        DataClose(data);
        HuSprResSet(duelResult2_PlaceRow[i]->group, j + 1, duelResult2_PlaceRow[i]->sprites[j + 1], GwPlayer[i].coin / 100);
        HuSprPriSet(duelResult2_PlaceRow[i]->group, j + 1, 0x62 - j);
        HuSprAttrSet(duelResult2_PlaceRow[i]->group, j + 1, 0x4000);
        HuSprPosSet(duelResult2_PlaceRow[i]->group, j + 1, 0x8E, 4);
        j = 7;
        data = DataRead(0xC0086);
        duelResult2_PlaceRow[i]->sprites[j + 1] = HuSprResRead(data);
        DataClose(data);
        if (GwPlayer[i].coin >= 10) {
            HuSprResSet(duelResult2_PlaceRow[i]->group, j + 1, duelResult2_PlaceRow[i]->sprites[j + 1], (s16)(GwPlayer[i].coin / 10) % 10);
        } else {
            HuSprResSet(duelResult2_PlaceRow[i]->group, j + 1, duelResult2_PlaceRow[i]->sprites[j + 1], GwPlayer[i].coin);
        }
        HuSprPriSet(duelResult2_PlaceRow[i]->group, j + 1, 0x62 - j);
        HuSprAttrSet(duelResult2_PlaceRow[i]->group, j + 1, 0x4000);
        HuSprPosSet(duelResult2_PlaceRow[i]->group, j + 1, 0x9E, 4);
        if (GwPlayer[i].coin >= 10) {
            j = 8;
            data = DataRead(0xC0086);
            duelResult2_PlaceRow[i]->sprites[j + 1] = HuSprResRead(data);
            DataClose(data);
            HuSprResSet(duelResult2_PlaceRow[i]->group, j + 1, duelResult2_PlaceRow[i]->sprites[j + 1], GwPlayer[i].coin % 10);
            HuSprPriSet(duelResult2_PlaceRow[i]->group, j + 1, 0x62 - j);
            HuSprAttrSet(duelResult2_PlaceRow[i]->group, j + 1, 0x4000);
            HuSprPosSet(duelResult2_PlaceRow[i]->group, j + 1, 0xAE, 4);
        }
        j = 9;
        if (kakusiMasuItemHis[2] == -1) {
            data = DataRead(rankFiles.v[i][2]);
        } else if (kakusiMasuItemHis[0] == i) {
            data = DataRead(rankFiles.v[i][0]);
        } else {
            data = DataRead(rankFiles.v[i][1]);
        }
        duelResult2_PlaceRow[i]->sprites[j + 1] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(duelResult2_PlaceRow[i]->group, j + 1, duelResult2_PlaceRow[i]->sprites[j + 1], 0);
        HuSprPriSet(duelResult2_PlaceRow[i]->group, j + 1, 0x62 - j);
        HuSprAttrSet(duelResult2_PlaceRow[i]->group, j + 1, 0x4000);
        HuSprPosSet(duelResult2_PlaceRow[i]->group, j + 1, -0x38, 0);
    }
    for (j = 0; j < 2; j++) {
        HuSprPosSet(duelResult2_PlaceRow[j]->group, 0, 0x6F, j * 62 + 0x5B);
    }
    duelResult2_PlaceRow[2] = MBDSprSetCreate(1, 0);
    data = DataRead(0x130046);
    duelResult2_PlaceRow[2]->sprites[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(duelResult2_PlaceRow[2]->group, 0, duelResult2_PlaceRow[2]->sprites[0], 0);
    HuSprPriSet(duelResult2_PlaceRow[2]->group, 0, 0x5A);
    HuSprAttrSet(duelResult2_PlaceRow[2]->group, 0, 0x4000);
    HuSprPosSet(duelResult2_PlaceRow[2]->group, 0, 0xA0, 0x21);
    if (kakusiMasuItemHis[2] != -1) {
        duelResult2_HeadingSprite = MBDSprSetCreate(1, 0);
        data = DataRead(0x130062);
        duelResult2_HeadingSprite->sprites[0] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(duelResult2_HeadingSprite->group, 0, duelResult2_HeadingSprite->sprites[0], 0);
        HuSprPriSet(duelResult2_HeadingSprite->group, 0, 0x59);
        HuSprAttrSet(duelResult2_HeadingSprite->group, 0, 0x4000);
        if (kakusiMasuItemHis[0] == 0) {
            HuSprPosSet(duelResult2_HeadingSprite->group, 0, 0x37, 0x40);
        } else {
            HuSprPosSet(duelResult2_HeadingSprite->group, 0, 0x37, 0x7E);
        }
    } else {
        duelResult2_HeadingSprite = NULL;
    }
}

// Free the places screen.
void duelResult2_PlaceSpritesKill(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        MBDSprSetKill(duelResult2_PlaceRow[i]);
    }
    MBDSprSetKill(duelResult2_PlaceRow[2]);
    if (duelResult2_HeadingSprite != NULL) {
        MBDSprSetKill(duelResult2_HeadingSprite);
    }
}

// The third entry of duelResult2_PlaceRow, used by its own address here.
extern BoardResultSprites *duelResult2_PlaceRowThird;

// Hide the places screen.
void duelResult2_PlaceHide(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 11; j++) {
            HuSprAttrSet(duelResult2_PlaceRow[i]->group, j, 0x8000);
        }
    }
    HuSprAttrSet(duelResult2_PlaceRowThird->group, 0, 0x8000);
    if (duelResult2_HeadingSprite != NULL) {
        HuSprAttrSet(duelResult2_HeadingSprite->group, 0, 0x8000);
    }
}

// Show the places screen.
void duelResult2_PlaceShow(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 11; j++) {
            HuSprAttrReset(duelResult2_PlaceRow[i]->group, j, 0x8000);
        }
    }
    HuSprAttrReset(duelResult2_PlaceRowThird->group, 0, 0x8000);
    if (duelResult2_HeadingSprite != NULL) {
        HuSprAttrReset(duelResult2_HeadingSprite->group, 0, 0x8000);
    }
}

// Bit for each player with the highest value of a statistic, or 0 when both tie. kind is: 0
// strength left, 1 coins, 2 coins won in Mini-Games, 3 most coins held, then the number of 4
// basic, 5 Happening, 6 Mini-Game, 7 Power Up, 8 Game Guy and 9 Reverse spaces landed on.
// The space counts are kept in GwSystem fields that are named for other uses.
s32 duelResult2_StatBestMaskGet(s32 kind) {
    s32 mask;
    s32 i;
    s32 best;

    mask = 0;
    switch (kind) {
        case 0:
            for (i = 0, best = -100000; i < 2; i++) {
                if (best < GwPlayer[i].star) {
                    best = GwPlayer[i].star;
                }
            }
            for (i = 0; i < 2; i++) {
                if (GwPlayer[i].star == best) {
                    mask |= 1 << i;
                }
            }
            break;
        case 1:
            for (i = 0, best = -100000; i < 2; i++) {
                if (best < GwPlayer[i].coin) {
                    best = GwPlayer[i].coin;
                }
            }
            for (i = 0; i < 2; i++) {
                if (GwPlayer[i].coin == best) {
                    mask |= 1 << i;
                }
            }
            break;
        case 2:
            for (i = 0, best = -100000; i < 2; i++) {
                if (best < GwPlayer[i].gamePrize) {
                    best = GwPlayer[i].gamePrize;
                }
            }
            for (i = 0; i < 2; i++) {
                if (GwPlayer[i].gamePrize == best) {
                    mask |= 1 << i;
                }
            }
            break;
        case 3:
            for (i = 0, best = -100000; i < 2; i++) {
                if (best < GwPlayer[i].coinPrize) {
                    best = GwPlayer[i].coinPrize;
                }
            }
            for (i = 0; i < 2; i++) {
                if (GwPlayer[i].coinPrize == best) {
                    mask |= 1 << i;
                }
            }
            break;
        case 4:
            for (i = 0, best = -100000; i < 2; i++) {
                if (best < (&GwSystem.slow_dice_flags)[i]) {
                    best = (&GwSystem.slow_dice_flags)[i];
                }
            }
            for (i = 0; i < 2; i++) {
                if ((&GwSystem.slow_dice_flags)[i] == best) {
                    mask |= 1 << i;
                }
            }
            break;
        case 5:
            for (i = 0, best = -100000; i < 2; i++) {
                if (best < (&GwSystem.boardData.halfWordBytes[2])[i]) {
                    best = (&GwSystem.boardData.halfWordBytes[2])[i];
                }
            }
            for (i = 0; i < 2; i++) {
                if ((&GwSystem.boardData.halfWordBytes[2])[i] == best) {
                    mask |= 1 << i;
                }
            }
            break;
        case 6:
            for (i = 0, best = -100000; i < 2; i++) {
                if (best < (&GwSystem.boardData.halfWordBytes[8])[i]) {
                    best = (&GwSystem.boardData.halfWordBytes[8])[i];
                }
            }
            for (i = 0; i < 2; i++) {
                if ((&GwSystem.boardData.halfWordBytes[8])[i] == best) {
                    mask |= 1 << i;
                }
            }
            break;
        case 7:
            for (i = 0, best = -100000; i < 2; i++) {
                if (best < (&GwSystem.wackyWatchUsedState)[i]) {
                    best = (&GwSystem.wackyWatchUsedState)[i];
                }
            }
            for (i = 0; i < 2; i++) {
                if ((&GwSystem.wackyWatchUsedState)[i] == best) {
                    mask |= 1 << i;
                }
            }
            break;
        case 8:
            for (i = 0, best = -100000; i < 2; i++) {
                if (best < (&GwSystem.boardData.halfWordBytes[4])[i]) {
                    best = (&GwSystem.boardData.halfWordBytes[4])[i];
                }
            }
            for (i = 0; i < 2; i++) {
                if ((&GwSystem.boardData.halfWordBytes[4])[i] == best) {
                    mask |= 1 << i;
                }
            }
            break;
        case 9:
            for (i = 0, best = -100000; i < 2; i++) {
                if (best < (&GwSystem.boardData.halfWordBytes[6])[i]) {
                    best = (&GwSystem.boardData.halfWordBytes[6])[i];
                }
            }
            for (i = 0; i < 2; i++) {
                if ((&GwSystem.boardData.halfWordBytes[6])[i] == best) {
                    mask |= 1 << i;
                }
            }
            break;
    }
    if ((mask ^ 3) == 0) {
        return 0;
    }
    return mask;
}

extern BoardResultSprites *duelResult2_StatLabelSprite;
extern BoardResultSprites *duelResult2_DigitSprite;
extern BoardResultSprites *duelResult2_CursorSprite;
extern s32 duelResult2_StatsTop;
extern s32 duelResult2_StatsCursor;
s32 duelResult2_StatBestMaskGet(s32);

// Draw the four statistics shown and the cursor. The higher value is drawn in the second digit sheet.
void duelResult2_StatsPageDraw(void) {
    u8 buf[8];
    s32 xOffsets[5] = { 0, -30, -25, -20, -15 };
    GW_PLAYER *player;
    s32 i;
    s32 row;
    s32 playerNo;
    s32 j;
    s32 digits;
    s32 value;
    s32 mask;

    for (i = 0; i < 10; i++) {
        HuSprAttrSet(duelResult2_StatLabelSprite->group, i, 0x8000);
    }
    for (i = duelResult2_StatsTop, row = 0; i < duelResult2_StatsTop + 4; i++, row++) {
        HuSprAttrReset(duelResult2_StatLabelSprite->group, i, 0x8000);
        HuSprPosSet(duelResult2_StatLabelSprite->group, i, row * 44 + 145, 73);
    }
    for (i = 0; i < 64; i++) {
        HuSprAttrSet(duelResult2_DigitSprite->group, i, 0x8000);
    }
    for (i = duelResult2_StatsTop, row = 0; i < duelResult2_StatsTop + 4; i++, row++) {
        for (playerNo = 0; playerNo < 2; playerNo++) {
            player = MBDGetPlayerStruct(playerNo);
            mask = duelResult2_StatBestMaskGet(i);
            digits = 1;
            value = 1;
            switch (i) {
            case 0:
                value = player->star;
                digits = 2;
                break;
            case 1:
                value = player->coin;
                digits = 3;
                break;
            case 2:
                value = player->gamePrize;
                if (value >= 1000) {
                    value = 999;
                }
                digits = 3;
                break;
            case 3:
                value = player->coinPrize;
                digits = 3;
                break;
            case 4:
                value = (&GwSystem.slow_dice_flags)[playerNo];
                if (value >= 100) {
                    value = 99;
                }
                digits = 2;
                break;
            case 5:
                value = (&GwSystem.boardData.halfWordBytes[2])[playerNo];
                if (value >= 100) {
                    value = 99;
                }
                digits = 2;
                break;
            case 6:
                value = (&GwSystem.boardData.halfWordBytes[8])[playerNo];
                if (value >= 100) {
                    value = 99;
                }
                digits = 2;
                break;
            case 7:
                value = (&GwSystem.wackyWatchUsedState)[playerNo];
                if (value >= 100) {
                    value = 99;
                }
                digits = 2;
                break;
            case 8:
                value = (&GwSystem.boardData.halfWordBytes[4])[playerNo];
                if (value >= 100) {
                    value = 99;
                }
                digits = 2;
                break;
            case 9:
                value = (&GwSystem.boardData.halfWordBytes[6])[playerNo];
                if (value >= 100) {
                    value = 99;
                }
                digits = 2;
                break;
            }
            if (value < 0) {
                value = 0;
            }
            sprintf((char *)buf, "%4d", value);
            for (j = 0; j < 4; j++) {
                if (buf[j] == ' ') {
                    HuSprAttrSet(duelResult2_DigitSprite->group, row * 16 + playerNo * 4 + j, 0x8000);
                } else {
                    if (mask & (1 << playerNo)) {
                        HuSprResSet(duelResult2_DigitSprite->group, row * 16 + playerNo * 4 + j, duelResult2_DigitSprite->sprites[1], 0);
                    } else {
                        HuSprResSet(duelResult2_DigitSprite->group, row * 16 + playerNo * 4 + j, duelResult2_DigitSprite->sprites[0], 0);
                    }
                    HuSprAttrReset(duelResult2_DigitSprite->group, row * 16 + playerNo * 4 + j, 0x8000);
                    HuSprPosSet(duelResult2_DigitSprite->group, row * 16 + playerNo * 4 + j, row * 44 + (s16)(j * 10 + 145) + xOffsets[digits], playerNo * 26 + 99);
                    HuSprAnmSet(duelResult2_DigitSprite->group, row * 16 + playerNo * 4 + j, buf[j] - '0', 0);
                    HuSprAnmModeSet(duelResult2_DigitSprite->group, row * 16 + playerNo * 4 + j, 1);
                }
            }
        }
    }
    HuSprPosSet(duelResult2_CursorSprite->group, 0, duelResult2_StatsCursor * 44 + 146, 100);
}

typedef struct DuelResult2Arr8 {
    s32 v[8];
} DuelResult2Arr8;
typedef struct DuelResult2Arr11 {
    s32 v[11];
} DuelResult2Arr11;
typedef struct DuelResult2Ani {
    s16 v[7];
} DuelResult2Ani;
extern UnkMBGuideData *duelResult2_Tumble;
extern BoardResultSprites *duelResult2_BoardNameSprite;
extern BoardResultSprites *duelResult2_LengthSprite;
extern BoardResultSprites *duelResult2_HeaderSprite;
extern BoardResultSprites *duelResult2_StatsRow[2];
extern BoardResultSprites *duelResult2_ArrowSprite;
extern DuelResult2Ani duelResult2_TumbleMotion;
UnkMBGuideData *MBDGuideCreate(u32 *, s32);
void MBDGuidePosSet(UnkMBGuideData *, s16, s16);

// Create the sprites and Tumble of the statistics pages.
void duelResult2_StatsSpritesCreate(void) {
    s32 rowFiles[2] = { 0x13004A, 0x130047 };
    DuelResult2Arr8 iconFiles = { { 0x210008, 0x210009, 0x21000A, 0x21000B, 0x21000C, 0x21000D, 0x21000E, 0x21000F } };
    DuelResult2Arr8 nameFiles = { { 0x1301D5, 0x1301D6, 0x1301D7, 0x1301D8, 0x1301D9, 0x1301DA, 0x1301DB, 0x1301DC } };
    s32 turnFiles[2] = { 0x130072, 0x130074 };
    DuelResult2Arr11 labelFiles = {
        {
            0x13005A, 0x13004E, 0x13004F, 0x130050, 0x13005B, 0x13005C, 0x13005D, 0x13005E, 0x13005F,
            0x130060, 0x130061,
        },
    };
    void *data;
    s32 i;

    duelResult2_BoardNameSprite = MBDSprSetCreate(1, 0);
    data = DataRead(0x13006F);
    duelResult2_BoardNameSprite->sprites[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(duelResult2_BoardNameSprite->group, 0, duelResult2_BoardNameSprite->sprites[0], 0);
    HuSprPriSet(duelResult2_BoardNameSprite->group, 0, 0x6E);
    HuSprAttrSet(duelResult2_BoardNameSprite->group, 0, 0x4000);
    HuSprPosSet(duelResult2_BoardNameSprite->group, 0, 0x4A, 0x27);
    duelResult2_LengthSprite = MBDSprSetCreate(2, 0);
    data = DataRead(0x13004B);
    duelResult2_LengthSprite->sprites[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(duelResult2_LengthSprite->group, 0, duelResult2_LengthSprite->sprites[0], 0);
    HuSprPriSet(duelResult2_LengthSprite->group, 0, 0x64);
    HuSprAttrSet(duelResult2_LengthSprite->group, 0, 0x4000);
    HuSprPosSet(duelResult2_LengthSprite->group, 0, 0xD2, 0x24);
    if (GwSystem.playMode & 4) {
        data = DataRead(0x13007C);
    } else {
        if (GwSystem.total_turns == 20) {
            data = DataRead(turnFiles[0]);
        } else {
            data = DataRead(turnFiles[1]);
        }
    }
    duelResult2_LengthSprite->sprites[1] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(duelResult2_LengthSprite->group, 1, duelResult2_LengthSprite->sprites[1], 0);
    HuSprPriSet(duelResult2_LengthSprite->group, 1, 0x63);
    HuSprAttrSet(duelResult2_LengthSprite->group, 1, 0x4000);
    HuSprPosSet(duelResult2_LengthSprite->group, 1, 0xD2, 0x24);
    duelResult2_HeaderSprite = MBDSprSetCreate(1, 0);
    data = DataRead(0x13004C);
    duelResult2_HeaderSprite->sprites[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(duelResult2_HeaderSprite->group, 0, duelResult2_HeaderSprite->sprites[0], 0);
    HuSprPriSet(duelResult2_HeaderSprite->group, 0, 0x63);
    HuSprAttrSet(duelResult2_HeaderSprite->group, 0, 0x4000);
    HuSprPosSet(duelResult2_HeaderSprite->group, 0, 0xDA, 0x49);
    for (i = 0; i < 2; i++) {
        duelResult2_StatsRow[i] = MBDSprSetCreate(10, 2);
        data = DataRead(rowFiles[i]);
        duelResult2_StatsRow[i]->sprites[1] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(duelResult2_StatsRow[i]->group, 1, duelResult2_StatsRow[i]->sprites[1], 0);
        HuSprPriSet(duelResult2_StatsRow[i]->group, 1, 0x62);
        HuSprAttrSet(duelResult2_StatsRow[i]->group, 1, 0x4000);
        HuSprPosSet(duelResult2_StatsRow[i]->group, 1, 0xAC, 0);
        data = DataRead(iconFiles.v[GwPlayer[i].chr]);
        duelResult2_StatsRow[i]->sprites[2] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(duelResult2_StatsRow[i]->group, 2, duelResult2_StatsRow[i]->sprites[2], 0);
        HuSprPriSet(duelResult2_StatsRow[i]->group, 2, 0x61);
        HuSprAttrSet(duelResult2_StatsRow[i]->group, 2, 0x4000);
        HuSprPosSet(duelResult2_StatsRow[i]->group, 2, 0x24, 1);
        data = DataRead(nameFiles.v[GwPlayer[i].chr]);
        duelResult2_StatsRow[i]->sprites[3] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(duelResult2_StatsRow[i]->group, 3, duelResult2_StatsRow[i]->sprites[3], 0);
        HuSprPriSet(duelResult2_StatsRow[i]->group, 3, 0x60);
        HuSprAttrSet(duelResult2_StatsRow[i]->group, 3, 0x4000);
        HuSprPosSet(duelResult2_StatsRow[i]->group, 3, 0x4D, 1);
    }
    for (i = 0; i < 2; i++) {
        HuSprPosSet(duelResult2_StatsRow[i]->group, 0, 0, i * 26 + 0x63);
    }
    duelResult2_ArrowSprite = MBDSprSetCreate(2, 0);
    for (i = 0; i < 2; i++) {
        data = DataRead(0x13002E);
        duelResult2_ArrowSprite->sprites[i] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(duelResult2_ArrowSprite->group, i, duelResult2_ArrowSprite->sprites[i], 0);
        HuSprPriSet(duelResult2_ArrowSprite->group, i, 0x5A);
        HuSprAttrSet(duelResult2_ArrowSprite->group, i, 0x4000);
        HuSprPosSet(duelResult2_ArrowSprite->group, i, i * 154 + 0x85, 0xA1);
    }
    HuSprAttrSet(duelResult2_ArrowSprite->group, 0, 1);
    duelResult2_StatLabelSprite = MBDSprSetCreate(10, 0);
    for (i = 0; i < 10; i++) {
        if (i == 9 && GwSystem.current_board_index == 5) {
            data = DataRead(labelFiles.v[10]);
        } else {
            data = DataRead(labelFiles.v[i]);
        }
        duelResult2_StatLabelSprite->sprites[i] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(duelResult2_StatLabelSprite->group, i, duelResult2_StatLabelSprite->sprites[i], 0);
        HuSprPriSet(duelResult2_StatLabelSprite->group, i, 0x50);
        HuSprAttrSet(duelResult2_StatLabelSprite->group, i, 0xC000);
    }
    duelResult2_DigitSprite = MBDSprSetCreate(64, 0);
    data = DataRead(0x130077);
    duelResult2_DigitSprite->sprites[0] = HuSprResRead(data);
    DataClose(data);
    data = DataRead(0x130078);
    duelResult2_DigitSprite->sprites[1] = HuSprResRead(data);
    DataClose(data);
    for (i = 0; i < 64; i++) {
        HuSprResSet(duelResult2_DigitSprite->group, i, duelResult2_DigitSprite->sprites[0], 0);
        HuSprPriSet(duelResult2_DigitSprite->group, i, 0x46);
        HuSprAttrSet(duelResult2_DigitSprite->group, i, 0xC000);
    }
    duelResult2_CursorSprite = MBDSprSetCreate(1, 0);
    data = DataRead(0x13007B);
    duelResult2_CursorSprite->sprites[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(duelResult2_CursorSprite->group, 0, duelResult2_CursorSprite->sprites[0], 0);
    HuSprPriSet(duelResult2_CursorSprite->group, 0, 0x3C);
    HuSprAttrSet(duelResult2_CursorSprite->group, 0, 0x4000);
    duelResult2_Tumble = MBDGuideCreate(0, 8);
    MBDGuidePosSet(duelResult2_Tumble, 0x69, 8);
    HuVecCopyXYZ(&duelResult2_Tumble->obj->scale, 0.1f, 0.1f, 0.1f);
    HuWinScaleSet(duelResult2_Tumble->amount, 1.0f, 1.0f);
    HuWinAttrChange(duelResult2_Tumble->amount, 0x4000, 0x4000);
    HuWinMesPalSet(duelResult2_Tumble->amount, 2, 0xFF, 0x60, 0x60);
    HuWinMesPalSet(duelResult2_Tumble->amount, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(duelResult2_Tumble->amount, 6, 0x40, 0xFF, 0xFF);
    MBDGuidePosSet(duelResult2_Tumble, 0x71, 8);
    duelResult2_TumbleMotion.v[0] = duelResult2_CreateTumbleFaceAnim(*duelResult2_Tumble->obj->omObj1->model, 0xA007E, "c204n_0_DEF");
    duelResult2_TumbleMotion.v[1] = duelResult2_LoadFaceMotion(0xA007F);
    duelResult2_TumbleMotion.v[2] = duelResult2_LoadFaceMotion(0xA0080);
    duelResult2_TumbleMotion.v[3] = duelResult2_LoadFaceMotion(0xA0081);
    duelResult2_TumbleMotion.v[4] = duelResult2_LoadFaceMotion(0xA0082);
    duelResult2_TumbleMotion.v[5] = duelResult2_LoadFaceMotion(0xA0083);
    duelResult2_TumbleMotion.v[6] = duelResult2_LoadFaceMotion(0xA0084);
    duelResult2_SetTumbleFace(*duelResult2_Tumble->obj->omObj1->model, duelResult2_TumbleMotion.v[0]);
}

// Free the statistics pages.
void duelResult2_StatsSpritesKill(void) {
    s32 i;

    MBDSprSetKill(duelResult2_BoardNameSprite);
    MBDSprSetKill(duelResult2_LengthSprite);
    MBDSprSetKill(duelResult2_HeaderSprite);
    for (i = 0; i < 2; i++) {
        MBDSprSetKill(duelResult2_StatsRow[i]);
    }
    MBDSprSetKill(duelResult2_ArrowSprite);
    MBDSprSetKill(duelResult2_StatLabelSprite);
    MBDSprSetKill(duelResult2_DigitSprite);
    MBDSprSetKill(duelResult2_CursorSprite);
    MBDGuideKill(duelResult2_Tumble);
}

// Hide the statistics pages.
void duelResult2_StatsHide(void) {
    s32 i;
    s32 j;

    HuSprAttrSet(duelResult2_BoardNameSprite->group, 0, 0x8000);
    HuSprAttrSet(duelResult2_LengthSprite->group, 0, 0x8000);
    HuSprAttrSet(duelResult2_LengthSprite->group, 1, 0x8000);
    HuSprAttrSet(duelResult2_HeaderSprite->group, 0, 0x8000);
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 10; i++) {
            HuSprAttrSet(duelResult2_StatsRow[j]->group, i, 0x8000);
        }
    }
    for (i = 0; i < 2; i++) {
        HuSprAttrSet(duelResult2_ArrowSprite->group, i, 0x8000);
    }
    for (i = 0; i < 10; i++) {
        HuSprAttrSet(duelResult2_StatLabelSprite->group, i, 0x8000);
    }
    for (i = 0; i < 64; i++) {
        HuSprAttrSet(duelResult2_DigitSprite->group, i, 0x8000);
    }
    HuSprAttrSet(duelResult2_CursorSprite->group, 0, 0x8000);
    MBDModelDispOff(duelResult2_Tumble->obj);
    HuWinDispOff(duelResult2_Tumble->amount);
}

void duelResult2_StatsPageDraw(void);
// Show the statistics pages.
void duelResult2_StatsShow(void) {
    s32 j;
    s32 i;

    HuSprAttrReset(duelResult2_BoardNameSprite->group, 0, 0x8000);
    HuSprAttrReset(duelResult2_LengthSprite->group, 0, 0x8000);
    HuSprAttrReset(duelResult2_LengthSprite->group, 1, 0x8000);
    HuSprAttrReset(duelResult2_HeaderSprite->group, 0, 0x8000);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 10; j++) {
            HuSprAttrReset(duelResult2_StatsRow[i]->group, j, 0x8000);
        }
    }
    for (j = 0; j < 2; j++) {
        HuSprAttrReset(duelResult2_ArrowSprite->group, j, 0x8000);
    }
    duelResult2_StatsPageDraw();
    HuSprAttrReset(duelResult2_CursorSprite->group, 0, 0x8000);
    MBDModelDispOn(duelResult2_Tumble->obj);
    HuWinDispOn(duelResult2_Tumble->amount);
    if (duelResult2_StatsTop == 0 && duelResult2_StatsCursor == 0) {
        HuSprAttrSet(duelResult2_ArrowSprite->group, 0, 0x8000);
    }
    if (duelResult2_StatsTop == 6 && duelResult2_StatsCursor == 3) {
        HuSprAttrSet(duelResult2_ArrowSprite->group, 1, 0x8000);
    }
}

typedef struct DuelResult2MsgTbl {
    s32 v[10];
} DuelResult2MsgTbl;
extern const DuelResult2MsgTbl duelResult2_StatMessages;
// Let Tumble comment on the statistic under the cursor.
void duelResult2_StatsMessageShow(void) {
    DuelResult2MsgTbl msg;

    msg = duelResult2_StatMessages;
    HuWinMesClear(duelResult2_Tumble->amount);
    HuWinMesSet(duelResult2_Tumble->amount, msg.v[duelResult2_StatsTop + duelResult2_StatsCursor], -1, -1);
    duelResult2_SetTumbleFace(*duelResult2_Tumble->obj->omObj1->model,
                               duelResult2_TumbleMotion.v[duelResult2_TumbleReaction[duelResult2_StatsTop + duelResult2_StatsCursor]]);
}

extern BoardResultSprites *duelResult2_BackSprite;
s32 MBDPlayerComCheck(s16);
s32 MBDHelpWinCreate(s32, s32, s32, s32);
void MgPlayerIndexGet(s32);
void MBDSprSetKill(BoardResultSprites *);
void duelResult2_StatsShow(void);
void duelResult2_StatsMessageShow(void);
void duelResult2_PlaceSpritesCreate(void);
void duelResult2_StatsSpritesCreate(void);
void duelResult2_StatsHide(void);
void duelResult2_PlaceShow(void);
void duelResult2_PlaceHide(void);
void duelResult2_PlaceSpritesKill(void);
void duelResult2_StatsSpritesKill(void);
// Process: show the results and the statistics until A is pressed on the results. In story mode
// the music keeps playing when a computer player won. kakusiMasuItemHis holds the outcome here:
// [0] is the winner and [2] is -1 for a draw.
void duelResult2_Main(void) {
    void *data;
    s32 i;
    s32 allCom;
    s32 timer;
    s32 statsF;
    s32 helpWinA;
    s32 helpWinB;
    s32 oldCursor;
    s32 oldTop;

    helpWinA = 0;
    helpWinB = 0;
    duelResult2_BackSprite = MBDSprSetCreate(6, 0);
    data = DataRead(0x13002F);
    duelResult2_BackSprite->sprites[0] = HuSprResRead(data);
    DataClose(data);
    for (i = 0; i < 6; i++) {
        HuSprResSet(duelResult2_BackSprite->group, i, duelResult2_BackSprite->sprites[0], 0);
        HuSprPriSet(duelResult2_BackSprite->group, i, 200);
        HuSprAttrSet(duelResult2_BackSprite->group, i, 0x4000);
        HuSprPosSet(duelResult2_BackSprite->group, i, (i / 2) * 128 + 64, (i & 1) * 128 + 64);
    }
    statsF = 0;
    duelResult2_PlaceSpritesCreate();
    duelResult2_StatsSpritesCreate();
    duelResult2_StatsMessageShow();
    duelResult2_StatsHide();
    duelResult2_PlaceShow();
    WipeCreateIn(2, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    allCom = 0;
    for (i = 0; i < 2; i++) {
        if (MBDPlayerComCheck(i) == 0) {
            break;
        }
    }
    if (i == 2) {
        allCom = 1;
    }
    timer = 60;
    while (TRUE) {
        if (allCom) {
            if (--timer == 0) {
                break;
            }
            if (helpWinA == 0) {
                helpWinA = MBDHelpWinCreate(0x16, 0x3C, 0xCF, 1);
            }
            if (helpWinB == 0) {
                helpWinB = MBDHelpWinCreate(0x17, 0xC8, 0xCF, 1);
            }
        } else {
            for (i = 0; i < 2; i++) {
                if (MBDPlayerComCheck(i) != 0) {
                    continue;
                }
                if (statsF == 0) {
                    if (helpWinA == 0) {
                        helpWinA = MBDHelpWinCreate(0x16, 0x3C, 0xCF, 1);
                    }
                    if (helpWinB == 0) {
                        helpWinB = MBDHelpWinCreate(0x17, 0xC8, 0xCF, 1);
                    }
                    if (D_800C9520_main[GwPlayer[i].pad] & 0x1000) {
                        statsF = 1;
                        duelResult2_PlaceHide();
                        duelResult2_StatsShow();
                        if (helpWinA != 0) {
                            MgPlayerIndexGet(helpWinA);
                            helpWinA = 0;
                        }
                        if (helpWinB != 0) {
                            MgPlayerIndexGet(helpWinB);
                            helpWinB = 0;
                        }
                    } else if (D_800C9520_main[GwPlayer[i].pad] & 0x8000) {
                        goto end;
                    }
                } else {
                    oldCursor = duelResult2_StatsCursor;
                    oldTop = duelResult2_StatsTop;
                    if (D_800C9520_main[GwPlayer[i].pad] & 0x1000) {
                        statsF = 0;
                        duelResult2_StatsHide();
                        duelResult2_PlaceShow();
                    } else if (D_800D0590_main[GwPlayer[i].pad] & 0x100) {
                        if (++duelResult2_StatsCursor >= 4) {
                            duelResult2_StatsCursor = 3;
                            if (++duelResult2_StatsTop >= 7) {
                                duelResult2_StatsTop = 6;
                            }
                        }
                    } else if (D_800D0590_main[GwPlayer[i].pad] & 0x200) {
                        if (--duelResult2_StatsCursor < 0) {
                            duelResult2_StatsCursor = 0;
                            if (--duelResult2_StatsTop < 0) {
                                duelResult2_StatsTop = 0;
                            }
                        }
                    }
                    if (duelResult2_StatsCursor != oldCursor || duelResult2_StatsTop != oldTop) {
                        duelResult2_StatsMessageShow();
                        duelResult2_StatsPageDraw();
                    }
                }
            }
            if (statsF == 1) {
                if (duelResult2_StatsTop == 0 && duelResult2_StatsCursor == 0) {
                    HuSprAttrSet(duelResult2_ArrowSprite->group, 0, 0x8000);
                } else {
                    HuSprAttrReset(duelResult2_ArrowSprite->group, 0, 0x8000);
                }
                if (duelResult2_StatsTop == 6 && duelResult2_StatsCursor == 3) {
                    HuSprAttrSet(duelResult2_ArrowSprite->group, 1, 0x8000);
                } else {
                    HuSprAttrReset(duelResult2_ArrowSprite->group, 1, 0x8000);
                }
            }
        }
        HuPrcVSleep();
    }
end:
    if (helpWinA != 0) {
        MgPlayerIndexGet(helpWinA);
    }
    if (helpWinB != 0) {
        MgPlayerIndexGet(helpWinB);
    }
    if (!(GwSystem.playMode & 4) || kakusiMasuItemHis[2] == -1 || (GwPlayer[kakusiMasuItemHis[0]].stat & 1)) {
        HuAudSeqFadeOut(60);
    }
    WipeCreateOut(0, 20);
    HuPrcSleep(20);
    duelResult2_PlaceSpritesKill();
    duelResult2_StatsSpritesKill();
    MBDSprSetKill(duelResult2_BackSprite);
    D_800D530C_main = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Free everything and leave once the fade has finished.
void duelResult2_ExitAfterFade(omObjData *obj) {
    if (WipeStatGet() == 0) {
        duelResult2_CloseView();
        duelResult2_BoardSystemsClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Start the exit when the main process asks for it.
void duelResult2_WatchEnd(omObjData *obj) {
    if (D_800D530C_main != 0) {
        obj->func = duelResult2_ExitAfterFade;
    }
}

// Start the shared board systems.
void duelResult2_BoardSystemsInit(void) {
    MBDModelInit();
    MBDPlayerModelInit();
    MBDSprSetInit();
}

// Close the shared board systems.
void duelResult2_BoardSystemsClose(void) {
    MBDPlayerModelKillAll();
    MBDWaitModelKill();
    MBDSprSetKillAll();
}

// Set up the camera and light.
void duelResult2_InitView(void) {
    Hu3DCamInit(2U);
    HmfLightColorSet(1, 0xFFU, 0xFFU, 0xFFU);
}

// Does the view's clean up.
void duelResult2_CloseView(void) {
}

const DuelResult2MsgTbl duelResult2_StatMessages = { { 10240, 10241, 10242, 10243, 10244, 10245, 10246, 10247, 10248, 10249 } };
const u32 duelResult2_Unused[] = { 0, 0 };
