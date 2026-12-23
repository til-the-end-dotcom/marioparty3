#include "common.h"
#include "boardResult2.h"

extern u16 D_800D530C_main;

void boardResult2_ExitAfterFade(omObjData *);

void func_80107140_opening(s32, s32, s32, s32, s32);

void func_801110C0_option(s32, s32, s32, s32, s32);

void boardResult2_BoardSystemsClose(void);

void MBDModelInit(void);
void MBDPlayerModelInit(void);
void MBDSprSetInit(void);

void MBDPlayerModelKillAll(void);
void MBDWaitModelKill(void);
void MBDSprSetKillAll(void);

s32 HuAnimDataRead(void *);

extern s16 boardResult2_TumbleFaceLink;
void HmfAnimHide(HmfData *);
void HmfAnimShow(HmfData *);
extern MotionLinkWork *HmfAnimTbl;

extern s16 boardResult2_TumbleFaceAnim;
void HmfAnimFlagSet(s16, s32, s32);

extern BoardResultSprites *boardResult2_TitleSprite;

void MBDSprSetKill(void *);
extern BoardResultSprites *boardResult2_ColumnSprite;
extern BoardResultSprites *boardResult2_LabelSprite;
extern BoardResultSprites *boardResult2_PlaceRow[4];
extern BoardResultSprites *boardResult2_HeadingSprite;

void boardResult2_InitView(void);
void boardResult2_BoardSystemsInit(void);
void boardResult2_WatchEnd(omObjData *);
s32 MBDRand(f32);
void boardResult2_Main(void);
extern s32 boardResult2_TumbleReaction[16];

// Overlay entry point. Also picks a random face for Tumble for each statistic, never the same
// twice in a row.
void boardResult2_OverlayMain(void) {
    u32 i;

    omInitObjMan(80, 80);
    boardResult2_InitView();
    boardResult2_BoardSystemsInit();
    HuWinInit();
    omAddPrcObj(boardResult2_Main, 0x300, 0x4000, 0);
    omAddObj(0x1000, 0, 0, -1, boardResult2_WatchEnd);
    for (i = 0; i < 16; i++) {
        do {
            boardResult2_TumbleReaction[i] = MBDRand(7.0f);
        } while (i != 0 && boardResult2_TumbleReaction[i - 1] == boardResult2_TumbleReaction[i]);
    }
}

// Creates Tumble's face animation and returns its motion.
s16 boardResult2_CreateTumbleFaceAnim(s16 model, s32 dataNum, char *name) {
    void *data = DataRead(dataNum);
    s32 anim;
    s16 motion;

    anim = HmfAnimCreate(HmfModelData[model].hmf, data, 0, name);
    boardResult2_TumbleFaceAnim = anim;
    HmfAnimFlagSet(anim, 1, 1);
    DataClose(data);
    motion = HmfAnimTbl[(s16)anim].unk_00;
    boardResult2_TumbleFaceLink = HmfAnimLink(HmfModelData[model].hmf, anim, 0, name);
    Hu3DModelRemakeStatic(model);
    return motion;
}

// Changes Tumble's face motion, or stops it with -1.
void boardResult2_SetTumbleFace(s16 model, s16 motion) {
    MotionLinkWork *work;

    if (boardResult2_TumbleFaceLink != 0xFF) {
        if (motion == -1) {
            HmfAnimHide(HmfModelData[model].hmf);
        } else {
            HmfAnimShow(HmfModelData[model].hmf);
            work = &HmfAnimTbl[boardResult2_TumbleFaceLink];
            work->unk_00 = motion;
            work->unk_04 = 0;
            work->unk_0A = 0;
            work->unk_06 = 0;
            work->unk_02 = 0;
        }
    }
}

// Loads a face motion file.
s16 boardResult2_LoadFaceMotion(s32 dirAndFile) {
    void *data = DataRead(dirAndFile);
    s16 result = HuAnimDataRead(data);

    DataClose(data);
    return result;
}

typedef struct BoardResult2Arr4 {
    s32 v[4];
} BoardResult2Arr4;
typedef struct BoardResult2Files {
    s32 v[4][3];
} BoardResult2Files;
typedef struct BoardResult2Arr8 {
    s32 v[8];
} BoardResult2Arr8;
extern BoardResult2Arr4 boardResult2_ColumnX;
extern BoardResult2Files boardResult2_NameFiles;
extern BoardResult2Arr8 boardResult2_PlaceChrFiles;
extern BoardResult2Arr4 boardResult2_PlaceRowX;
extern s16 kakusiMasuItemHis[];
BoardResultSprites *MBDSprSetCreate(s16, s16);

// Create the sprites of the places screen.
void boardResult2_PlaceSpritesCreate(void) {
    BoardResult2Arr4 columnX;
    BoardResult2Files nameFiles;
    BoardResult2Arr8 chrFiles;
    BoardResult2Arr4 rowX;
    void *data;
    s32 i;
    s32 j;

    columnX = boardResult2_ColumnX;
    nameFiles = boardResult2_NameFiles;
    chrFiles = boardResult2_PlaceChrFiles;
    rowX = boardResult2_PlaceRowX;
    boardResult2_ColumnSprite = MBDSprSetCreate(4, 0);
    data = DataRead(0x130030);
    boardResult2_ColumnSprite->sprites[0] = HuSprResRead(data);
    DataClose(data);
    for (j = 0; j < 4; j++) {
        HuSprResSet(boardResult2_ColumnSprite->group, j, boardResult2_ColumnSprite->sprites[0], 0);
        HuSprPriSet(boardResult2_ColumnSprite->group, j, 0x63);
        HuSprAttrSet(boardResult2_ColumnSprite->group, j, 0x4000);
        HuSprPosSet(boardResult2_ColumnSprite->group, j, columnX.v[j], 0x68);
    }
    boardResult2_LabelSprite = MBDSprSetCreate(1, 0);
    data = DataRead(0x130031);
    boardResult2_LabelSprite->sprites[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(boardResult2_LabelSprite->group, 0, boardResult2_LabelSprite->sprites[0], 0);
    HuSprPriSet(boardResult2_LabelSprite->group, 0, 0x63);
    HuSprAttrSet(boardResult2_LabelSprite->group, 0, 0x4000);
    HuSprPosSet(boardResult2_LabelSprite->group, 0, 0x37, 0x81);
    for (i = 0; i < 4; i++) {
        boardResult2_PlaceRow[i] = MBDSprSetCreate(10, 2);
        for (j = 0; j < 3; j++) {
            data = DataRead(nameFiles.v[i][j]);
            boardResult2_PlaceRow[i]->sprites[j + 1] = HuSprResRead(data);
            DataClose(data);
            HuSprResSet(boardResult2_PlaceRow[i]->group, j + 1, boardResult2_PlaceRow[i]->sprites[j + 1], 0);
            HuSprPriSet(boardResult2_PlaceRow[i]->group, j + 1, 0x62 - j);
            HuSprAttrSet(boardResult2_PlaceRow[i]->group, j + 1, 0x4000);
            HuSprPosSet(boardResult2_PlaceRow[i]->group, j + 1, rowX.v[j], 0);
        }
        data = DataRead(chrFiles.v[GwPlayer[kakusiMasuItemHis[i]].chr]);
        j = 4;
        boardResult2_PlaceRow[i]->sprites[4] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(boardResult2_PlaceRow[i]->group, 4, boardResult2_PlaceRow[i]->sprites[4], 0);
        HuSprPriSet(boardResult2_PlaceRow[i]->group, 4, 0x5F);
        HuSprAttrSet(boardResult2_PlaceRow[i]->group, 4, 0x4000);
        HuSprPosSet(boardResult2_PlaceRow[i]->group, 4, rowX.v[3], 1);
        if (GwPlayer[kakusiMasuItemHis[i]].star >= 10) {
            data = DataRead(0xC0086);
            boardResult2_PlaceRow[i]->sprites[j + 1] = HuSprResRead(data);
        } else {
            data = DataRead(0xC003C);
            boardResult2_PlaceRow[i]->sprites[j + 1] = HuSprResRead(data);
        }
        DataClose(data);
        HuSprResSet(boardResult2_PlaceRow[i]->group, j + 1, boardResult2_PlaceRow[i]->sprites[j + 1], (s8)(GwPlayer[kakusiMasuItemHis[i]].star / 10));
        HuSprPriSet(boardResult2_PlaceRow[i]->group, j + 1, 0x62 - j);
        HuSprAttrSet(boardResult2_PlaceRow[i]->group, j + 1, 0x4000);
        HuSprPosSet(boardResult2_PlaceRow[i]->group, j + 1, 0x44, 4);
        j = 5;
        data = DataRead(0xC0086);
        boardResult2_PlaceRow[i]->sprites[j + 1] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(boardResult2_PlaceRow[i]->group, j + 1, boardResult2_PlaceRow[i]->sprites[j + 1], (s8)(GwPlayer[kakusiMasuItemHis[i]].star % 10));
        HuSprPriSet(boardResult2_PlaceRow[i]->group, j + 1, 0x62 - j);
        HuSprAttrSet(boardResult2_PlaceRow[i]->group, j + 1, 0x4000);
        HuSprPosSet(boardResult2_PlaceRow[i]->group, j + 1, 0x54, 4);
        j = 6;
        if (GwPlayer[kakusiMasuItemHis[i]].coin >= 100) {
            data = DataRead(0xC0086);
            boardResult2_PlaceRow[i]->sprites[j + 1] = HuSprResRead(data);
        } else {
            data = DataRead(0xC003C);
            boardResult2_PlaceRow[i]->sprites[j + 1] = HuSprResRead(data);
        }
        DataClose(data);
        HuSprResSet(boardResult2_PlaceRow[i]->group, j + 1, boardResult2_PlaceRow[i]->sprites[j + 1], GwPlayer[kakusiMasuItemHis[i]].coin / 100);
        HuSprPriSet(boardResult2_PlaceRow[i]->group, j + 1, 0x62 - j);
        HuSprAttrSet(boardResult2_PlaceRow[i]->group, j + 1, 0x4000);
        HuSprPosSet(boardResult2_PlaceRow[i]->group, j + 1, 0x8E, 4);
        j = 7;
        data = DataRead(0xC0086);
        boardResult2_PlaceRow[i]->sprites[j + 1] = HuSprResRead(data);
        DataClose(data);
        if (GwPlayer[kakusiMasuItemHis[i]].coin >= 10) {
            HuSprResSet(boardResult2_PlaceRow[i]->group, j + 1, boardResult2_PlaceRow[i]->sprites[j + 1], (s16)(GwPlayer[kakusiMasuItemHis[i]].coin / 10) % 10);
        } else {
            HuSprResSet(boardResult2_PlaceRow[i]->group, j + 1, boardResult2_PlaceRow[i]->sprites[j + 1], GwPlayer[kakusiMasuItemHis[i]].coin);
        }
        HuSprPriSet(boardResult2_PlaceRow[i]->group, j + 1, 0x62 - j);
        HuSprAttrSet(boardResult2_PlaceRow[i]->group, j + 1, 0x4000);
        HuSprPosSet(boardResult2_PlaceRow[i]->group, j + 1, 0x9E, 4);
        if (GwPlayer[kakusiMasuItemHis[i]].coin >= 10) {
            j = 8;
            data = DataRead(0xC0086);
            boardResult2_PlaceRow[i]->sprites[j + 1] = HuSprResRead(data);
            DataClose(data);
            HuSprResSet(boardResult2_PlaceRow[i]->group, j + 1, boardResult2_PlaceRow[i]->sprites[j + 1], GwPlayer[kakusiMasuItemHis[i]].coin % 10);
            HuSprPriSet(boardResult2_PlaceRow[i]->group, j + 1, 0x62 - j);
            HuSprAttrSet(boardResult2_PlaceRow[i]->group, j + 1, 0x4000);
            HuSprPosSet(boardResult2_PlaceRow[i]->group, j + 1, 0xAE, 4);
        }
    }
    for (j = 0; j < 4; j++) {
        HuSprPosSet(boardResult2_PlaceRow[j]->group, 0, 0x6F, j * 40 + 0x45);
    }
    boardResult2_TitleSprite = MBDSprSetCreate(1, 0);
    data = DataRead(0x130046);
    boardResult2_TitleSprite->sprites[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(boardResult2_TitleSprite->group, 0, boardResult2_TitleSprite->sprites[0], 0);
    HuSprPriSet(boardResult2_TitleSprite->group, 0, 0x5A);
    HuSprAttrSet(boardResult2_TitleSprite->group, 0, 0x4000);
    HuSprPosSet(boardResult2_TitleSprite->group, 0, 0xA0, 0x21);
    boardResult2_HeadingSprite = MBDSprSetCreate(1, 0);
    data = DataRead(0x130062);
    boardResult2_HeadingSprite->sprites[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(boardResult2_HeadingSprite->group, 0, boardResult2_HeadingSprite->sprites[0], 0);
    HuSprPriSet(boardResult2_HeadingSprite->group, 0, 0x59);
    HuSprAttrSet(boardResult2_HeadingSprite->group, 0, 0x4000);
    HuSprPosSet(boardResult2_HeadingSprite->group, 0, 0x37, 0x29);
}

// Free the places screen.
void boardResult2_PlaceSpritesKill(void) {
    s32 i;

    MBDSprSetKill(boardResult2_ColumnSprite);
    MBDSprSetKill(boardResult2_LabelSprite);
    for (i = 0; i < 4; i++) {
        MBDSprSetKill(boardResult2_PlaceRow[i]);
    }
    MBDSprSetKill(boardResult2_TitleSprite);
    MBDSprSetKill(boardResult2_HeadingSprite);
}

// Hide the places screen.
void boardResult2_PlaceHide(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        HuSprAttrSet(boardResult2_ColumnSprite->group, i, 0x8000);
    }
    HuSprAttrSet(boardResult2_LabelSprite->group, 0, 0x8000);
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 10; i++) {
            HuSprAttrSet(boardResult2_PlaceRow[j]->group, i, 0x8000);
        }
    }
    HuSprAttrSet(boardResult2_TitleSprite->group, 0, 0x8000);
    HuSprAttrSet(boardResult2_HeadingSprite->group, 0, 0x8000);
}

// Show the places screen.
void boardResult2_PlaceShow(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        HuSprAttrReset(boardResult2_ColumnSprite->group, i, 0x8000);
    }
    HuSprAttrReset(boardResult2_LabelSprite->group, 0, 0x8000);
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 10; i++) {
            HuSprAttrReset(boardResult2_PlaceRow[j]->group, i, 0x8000);
        }
    }
    HuSprAttrReset(boardResult2_TitleSprite->group, 0, 0x8000);
    HuSprAttrReset(boardResult2_HeadingSprite->group, 0, 0x8000);
}

#define BR2_CASE(n, field)                                   \
    case n:                                                  \
        for (i = 0, max = -100000; i < 4; i++) {             \
            if (max < GwPlayer[kakusiMasuItemHis[i]].field)  \
                max = GwPlayer[kakusiMasuItemHis[i]].field;  \
        }                                                    \
        for (i = 0; i < 4; i++) {                            \
            if (GwPlayer[kakusiMasuItemHis[i]].field == max) \
                mask |= 1 << i;                              \
        }                                                    \
        break;

// Bit for each place with the highest value of a statistic; none if all tie. kind picks the
// statistic, in the order of the cases below: stars, coins, Mini-Game coins, most coins held,
// then the number of spaces of each kind landed on.
s32 boardResult2_StatBestMaskGet(u32 kind) {
    s32 i;
    s32 max;
    s32 mask = 0;

    switch (kind) {
        BR2_CASE(0, star)
        BR2_CASE(1, coin)
        BR2_CASE(2, gamePrize)
        BR2_CASE(3, coinPrize)
        BR2_CASE(4, stats.prize.bluePrize)
        BR2_CASE(5, stats.prize.redPrize)
        BR2_CASE(6, stats.prize.hatenaPrize)
        BR2_CASE(7, stats.prize.eventPrize)
        BR2_CASE(8, stats.prize.kupaPrize)
        BR2_CASE(9, stats.prize.battlePrize)
        BR2_CASE(10, stats.prize.itemPrize)
        BR2_CASE(11, stats.prize.bankPrize)
        BR2_CASE(12, stats.prize.gamblePrize)
    }
    if (mask == 0xF) {
        mask = 0;
    }
    return mask;
}

extern s32 boardResult2_StatsTop;
extern BoardResultSprites *boardResult2_StatLabelSprite;
extern BoardResultSprites *boardResult2_DigitSprite;
extern BoardResultSprites *boardResult2_CursorSprite;
GW_PLAYER *MBDGetPlayerStruct(s32);
extern s32 boardResult2_StatsCursor;
// Draw the four statistics on screen and the cursor.
void boardResult2_StatsPageDraw(void) {
    u8 buf[8];
    s32 xOffsets[5] = { 0, -30, -25, -20, -15 };
    GW_PLAYER *player;
    s32 i;
    s32 row;
    s32 place;
    s32 j;
    s32 digits;
    s32 value;
    s32 mask;

    for (i = 0; i < 13; i++) {
        HuSprAttrSet(boardResult2_StatLabelSprite->group, i, 0x8000);
    }
    for (i = boardResult2_StatsTop, row = 0; i < boardResult2_StatsTop + 4; i++, row++) {
        HuSprAttrReset(boardResult2_StatLabelSprite->group, i, 0x8000);
        HuSprPosSet(boardResult2_StatLabelSprite->group, i, row * 44 + 145, 52);
    }
    for (i = 0; i < 64; i++) {
        HuSprAttrSet(boardResult2_DigitSprite->group, i, 0x8000);
    }
    for (i = boardResult2_StatsTop, row = 0; i < boardResult2_StatsTop + 4; i++, row++) {
        for (place = 0; place < 4; place++) {
            player = MBDGetPlayerStruct(kakusiMasuItemHis[place]);
            digits = 1;
            mask = boardResult2_StatBestMaskGet(i);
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
                    value = player->stats.prize.bluePrize;
                    digits = 2;
                    break;
                case 5:
                    value = player->stats.prize.redPrize;
                    digits = 2;
                    break;
                case 6:
                    value = player->stats.prize.hatenaPrize;
                    digits = 2;
                    break;
                case 7:
                    value = player->stats.prize.eventPrize;
                    digits = 2;
                    break;
                case 8:
                    value = player->stats.prize.kupaPrize;
                    digits = 2;
                    break;
                case 9:
                    value = player->stats.prize.battlePrize;
                    digits = 2;
                    break;
                case 10:
                    value = player->stats.prize.itemPrize;
                    digits = 2;
                    break;
                case 11:
                    value = player->stats.prize.bankPrize;
                    digits = 2;
                    break;
                case 12:
                    value = player->stats.prize.gamblePrize;
                    digits = 2;
                    break;
            }
            sprintf((char *)buf, "%4d", value);
            for (j = 0; j < 4; j++) {
                if (buf[j] == ' ') {
                    HuSprAttrSet(boardResult2_DigitSprite->group, row * 16 + place * 4 + j, 0x8000);
                    continue;
                }
                if (mask & (1 << place)) {
                    HuSprResSet(boardResult2_DigitSprite->group, row * 16 + place * 4 + j, boardResult2_DigitSprite->sprites[1], 0);
                } else {
                    HuSprResSet(boardResult2_DigitSprite->group, row * 16 + place * 4 + j, boardResult2_DigitSprite->sprites[0], 0);
                }
                HuSprAttrReset(boardResult2_DigitSprite->group, row * 16 + place * 4 + j, 0x8000);
                HuSprPosSet(boardResult2_DigitSprite->group, row * 16 + place * 4 + j, row * 44 + (s16)(j * 10 + 145) + xOffsets[digits], place * 22 + 73);
                HuSprAnmSet(boardResult2_DigitSprite->group, row * 16 + place * 4 + j, buf[j] - '0', 0);
                HuSprAnmModeSet(boardResult2_DigitSprite->group, row * 16 + place * 4 + j, 1);
            }
        }
    }
    HuSprPosSet(boardResult2_CursorSprite->group, 0, boardResult2_StatsCursor * 44 + 146, 96);
}

#include "game/board.h"

typedef struct BoardResult2Arr6 {
    s32 v[6];
} BoardResult2Arr6;
typedef struct BoardResult2Arr13 {
    s32 v[13];
} BoardResult2Arr13;
typedef struct BoardResult2Ani {
    s16 v[7];
} BoardResult2Ani;
extern UnkMBGuideData *boardResult2_Tumble;
extern BoardResultSprites *boardResult2_BoardNameSprite;
extern BoardResultSprites *boardResult2_LengthSprite;
extern BoardResultSprites *boardResult2_HeaderSprite;
extern BoardResultSprites *boardResult2_StatsRow[4];
extern BoardResultSprites *boardResult2_ArrowSprite;
extern BoardResult2Ani boardResult2_TumbleMotion;
UnkMBGuideData *MBDGuideCreate(u32 *, s32);
void MBDGuidePosSet(UnkMBGuideData *, s16, s16);
s16 boardResult2_LoadFaceMotion(s32);

// Create the sprites and Tumble of the statistics pages.
void boardResult2_StatsSpritesCreate(void) {
    BoardResult2Arr4 rowFiles = { { 0x130047, 0x130048, 0x130049, 0x13004A } };
    BoardResult2Arr6 boards = { { 0x130069, 0x13006A, 0x13006B, 0x13006C, 0x13006D, 0x13006E } };
    BoardResult2Arr8 iconFiles = { { 0x210008, 0x210009, 0x21000A, 0x21000B, 0x21000C, 0x21000D, 0x21000E, 0x21000F } };
    BoardResult2Arr8 nameFiles = { { 0x1301D5, 0x1301D6, 0x1301D7, 0x1301D8, 0x1301D9, 0x1301DA, 0x1301DB, 0x1301DC } };
    BoardResult2Arr4 turnFiles = { { 0x130072, 0x130073, 0x130074, 0x130075 } };
    BoardResult2Arr13 labelFiles = {
        {
            0x13004D, 0x13004E, 0x13004F, 0x130050, 0x130051, 0x130052, 0x130053, 0x130054, 0x130055,
            0x130056, 0x130057, 0x130058, 0x130059,
        },
    };
    void *data;
    s32 i;

    boardResult2_BoardNameSprite = MBDSprSetCreate(1, 0);
    data = DataRead(boards.v[GwSystem.current_board_index]);
    boardResult2_BoardNameSprite->sprites[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(boardResult2_BoardNameSprite->group, 0, boardResult2_BoardNameSprite->sprites[0], 0);
    HuSprPriSet(boardResult2_BoardNameSprite->group, 0, 0x6E);
    HuSprAttrSet(boardResult2_BoardNameSprite->group, 0, 0x4000);
    HuSprPosSet(boardResult2_BoardNameSprite->group, 0, 0x4A, 0x27);
    boardResult2_LengthSprite = MBDSprSetCreate(2, 0);
    data = DataRead(0x13004B);
    boardResult2_LengthSprite->sprites[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(boardResult2_LengthSprite->group, 0, boardResult2_LengthSprite->sprites[0], 0);
    HuSprPriSet(boardResult2_LengthSprite->group, 0, 0x64);
    HuSprAttrSet(boardResult2_LengthSprite->group, 0, 0x4000);
    HuSprPosSet(boardResult2_LengthSprite->group, 0, 0xD2, 0x1C);
    if (GwSystem.playMode & 4) {
        data = DataRead(0x13007C);
    } else {
        data = DataRead(turnFiles.v[GwSystem.current_game_length]);
    }
    boardResult2_LengthSprite->sprites[1] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(boardResult2_LengthSprite->group, 1, boardResult2_LengthSprite->sprites[1], 0);
    HuSprPriSet(boardResult2_LengthSprite->group, 1, 0x63);
    HuSprAttrSet(boardResult2_LengthSprite->group, 1, 0x4000);
    HuSprPosSet(boardResult2_LengthSprite->group, 1, 0xD2, 0x1C);
    boardResult2_HeaderSprite = MBDSprSetCreate(1, 0);
    data = DataRead(0x13004C);
    boardResult2_HeaderSprite->sprites[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(boardResult2_HeaderSprite->group, 0, boardResult2_HeaderSprite->sprites[0], 0);
    HuSprPriSet(boardResult2_HeaderSprite->group, 0, 0x63);
    HuSprAttrSet(boardResult2_HeaderSprite->group, 0, 0x4000);
    HuSprPosSet(boardResult2_HeaderSprite->group, 0, 0xDA, 0x33);
    for (i = 0; i < 4; i++) {
        boardResult2_StatsRow[i] = MBDSprSetCreate(10, 2);
        data = DataRead(rowFiles.v[i]);
        boardResult2_StatsRow[i]->sprites[1] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(boardResult2_StatsRow[i]->group, 1, boardResult2_StatsRow[i]->sprites[1], 0);
        HuSprPriSet(boardResult2_StatsRow[i]->group, 1, 0x62);
        HuSprAttrSet(boardResult2_StatsRow[i]->group, 1, 0x4000);
        HuSprPosSet(boardResult2_StatsRow[i]->group, 1, 0xAC, 0);
        data = DataRead(iconFiles.v[GwPlayer[kakusiMasuItemHis[i]].chr]);
        boardResult2_StatsRow[i]->sprites[2] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(boardResult2_StatsRow[i]->group, 2, boardResult2_StatsRow[i]->sprites[2], 0);
        HuSprPriSet(boardResult2_StatsRow[i]->group, 2, 0x61);
        HuSprAttrSet(boardResult2_StatsRow[i]->group, 2, 0x4000);
        HuSprPosSet(boardResult2_StatsRow[i]->group, 2, 0x24, 1);
        data = DataRead(nameFiles.v[GwPlayer[kakusiMasuItemHis[i]].chr]);
        boardResult2_StatsRow[i]->sprites[3] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(boardResult2_StatsRow[i]->group, 3, boardResult2_StatsRow[i]->sprites[3], 0);
        HuSprPriSet(boardResult2_StatsRow[i]->group, 3, 0x60);
        HuSprAttrSet(boardResult2_StatsRow[i]->group, 3, 0x4000);
        HuSprPosSet(boardResult2_StatsRow[i]->group, 3, 0x4D, 1);
    }
    for (i = 0; i < 4; i++) {
        HuSprPosSet(boardResult2_StatsRow[i]->group, 0, 0, i * 22 + 0x49);
    }
    boardResult2_ArrowSprite = MBDSprSetCreate(2, 0);
    for (i = 0; i < 2; i++) {
        data = DataRead(0x13002E);
        boardResult2_ArrowSprite->sprites[i] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(boardResult2_ArrowSprite->group, i, boardResult2_ArrowSprite->sprites[i], 0);
        HuSprPriSet(boardResult2_ArrowSprite->group, i, 0x5A);
        HuSprAttrSet(boardResult2_ArrowSprite->group, i, 0x4000);
        HuSprPosSet(boardResult2_ArrowSprite->group, i, i * 154 + 0x85, 0xA1);
    }
    HuSprAttrSet(boardResult2_ArrowSprite->group, 0, 1);
    boardResult2_StatLabelSprite = MBDSprSetCreate(13, 0);
    for (i = 0; i < 13; i++) {
        data = DataRead(labelFiles.v[i]);
        boardResult2_StatLabelSprite->sprites[i] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(boardResult2_StatLabelSprite->group, i, boardResult2_StatLabelSprite->sprites[i], 0);
        HuSprPriSet(boardResult2_StatLabelSprite->group, i, 0x50);
        HuSprAttrSet(boardResult2_StatLabelSprite->group, i, 0xC000);
    }
    boardResult2_DigitSprite = MBDSprSetCreate(64, 0);
    data = DataRead(0x130077);
    boardResult2_DigitSprite->sprites[0] = HuSprResRead(data);
    DataClose(data);
    data = DataRead(0x130078);
    boardResult2_DigitSprite->sprites[1] = HuSprResRead(data);
    DataClose(data);
    for (i = 0; i < 64; i++) {
        HuSprResSet(boardResult2_DigitSprite->group, i, boardResult2_DigitSprite->sprites[0], 0);
        HuSprPriSet(boardResult2_DigitSprite->group, i, 0x46);
        HuSprAttrSet(boardResult2_DigitSprite->group, i, 0xC000);
    }
    boardResult2_CursorSprite = MBDSprSetCreate(1, 0);
    data = DataRead(0x130076);
    boardResult2_CursorSprite->sprites[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(boardResult2_CursorSprite->group, 0, boardResult2_CursorSprite->sprites[0], 0);
    HuSprPriSet(boardResult2_CursorSprite->group, 0, 0x3C);
    HuSprAttrSet(boardResult2_CursorSprite->group, 0, 0x4000);
    boardResult2_Tumble = MBDGuideCreate(0, 8);
    MBDGuidePosSet(boardResult2_Tumble, 0x69, 8);
    HuVecCopyXYZ(&boardResult2_Tumble->obj->scale, 0.1f, 0.1f, 0.1f);
    HuWinScaleSet(boardResult2_Tumble->amount, 1.0f, 1.0f);
    HuWinAttrChange(boardResult2_Tumble->amount, 0x4000, 0x4000);
    HuWinMesPalSet(boardResult2_Tumble->amount, 2, 0xFF, 0x60, 0x60);
    HuWinMesPalSet(boardResult2_Tumble->amount, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(boardResult2_Tumble->amount, 6, 0x40, 0xFF, 0xFF);
    MBDGuidePosSet(boardResult2_Tumble, 0x71, 8);
    boardResult2_TumbleMotion.v[0] = boardResult2_CreateTumbleFaceAnim(*boardResult2_Tumble->obj->omObj1->model, 0xA007E, "c204n_0_DEF");
    boardResult2_TumbleMotion.v[1] = boardResult2_LoadFaceMotion(0xA007F);
    boardResult2_TumbleMotion.v[2] = boardResult2_LoadFaceMotion(0xA0080);
    boardResult2_TumbleMotion.v[3] = boardResult2_LoadFaceMotion(0xA0081);
    boardResult2_TumbleMotion.v[4] = boardResult2_LoadFaceMotion(0xA0082);
    boardResult2_TumbleMotion.v[5] = boardResult2_LoadFaceMotion(0xA0083);
    boardResult2_TumbleMotion.v[6] = boardResult2_LoadFaceMotion(0xA0084);
    boardResult2_SetTumbleFace(*boardResult2_Tumble->obj->omObj1->model, boardResult2_TumbleMotion.v[0]);
}

// Free the statistics pages.
void boardResult2_StatsSpritesKill(void) {
    s32 i;

    MBDSprSetKill(boardResult2_BoardNameSprite);
    MBDSprSetKill(boardResult2_LengthSprite);
    MBDSprSetKill(boardResult2_HeaderSprite);
    for (i = 0; i < 4; i++) {
        MBDSprSetKill(boardResult2_StatsRow[i]);
    }
    MBDSprSetKill(boardResult2_ArrowSprite);
    MBDSprSetKill(boardResult2_StatLabelSprite);
    MBDSprSetKill(boardResult2_DigitSprite);
    MBDSprSetKill(boardResult2_CursorSprite);
    MBDGuideKill(boardResult2_Tumble);
}

void MBDModelDispOff(Object *);

// Hide the statistics pages.
void boardResult2_StatsHide(void) {
    s32 i;
    s32 j;

    HuSprAttrSet(boardResult2_BoardNameSprite->group, 0, 0x8000);
    HuSprAttrSet(boardResult2_LengthSprite->group, 0, 0x8000);
    HuSprAttrSet(boardResult2_LengthSprite->group, 1, 0x8000);
    HuSprAttrSet(boardResult2_HeaderSprite->group, 0, 0x8000);
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 10; i++) {
            HuSprAttrSet(boardResult2_StatsRow[j]->group, i, 0x8000);
        }
    }
    for (i = 0; i < 2; i++) {
        HuSprAttrSet(boardResult2_ArrowSprite->group, i, 0x8000);
    }
    for (i = 0; i < 13; i++) {
        HuSprAttrSet(boardResult2_StatLabelSprite->group, i, 0x8000);
    }
    for (i = 0; i < 64; i++) {
        HuSprAttrSet(boardResult2_DigitSprite->group, i, 0x8000);
    }
    HuSprAttrSet(boardResult2_CursorSprite->group, 0, 0x8000);
    MBDModelDispOff(boardResult2_Tumble->obj);
    HuWinDispOff(boardResult2_Tumble->amount);
}

void MBDModelDispOn(Object *);

// Show the statistics pages.
void boardResult2_StatsShow(void) {
    s32 j;
    s32 i;

    HuSprAttrReset(boardResult2_BoardNameSprite->group, 0, 0x8000);
    HuSprAttrReset(boardResult2_LengthSprite->group, 0, 0x8000);
    HuSprAttrReset(boardResult2_LengthSprite->group, 1, 0x8000);
    HuSprAttrReset(boardResult2_HeaderSprite->group, 0, 0x8000);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 10; j++) {
            HuSprAttrReset(boardResult2_StatsRow[i]->group, j, 0x8000);
        }
    }
    for (j = 0; j < 2; j++) {
        HuSprAttrReset(boardResult2_ArrowSprite->group, j, 0x8000);
    }
    boardResult2_StatsPageDraw();
    HuSprAttrReset(boardResult2_CursorSprite->group, 0, 0x8000);
    MBDModelDispOn(boardResult2_Tumble->obj);
    HuWinDispOn(boardResult2_Tumble->amount);
    if (boardResult2_StatsTop == 0 && boardResult2_StatsCursor == 0) {
        HuSprAttrSet(boardResult2_ArrowSprite->group, 0, 0x8000);
    }
    if (boardResult2_StatsTop == 9 && boardResult2_StatsCursor == 3) {
        HuSprAttrSet(boardResult2_ArrowSprite->group, 1, 0x8000);
    }
}

typedef struct BoardResult2MsgTbl {
    s32 v[13];
} BoardResult2MsgTbl;

// Let Tumble comment on the statistic under the cursor.
void boardResult2_StatsMessageShow(void) {
    BoardResult2MsgTbl msg = { { 6400, 6401, 6402, 6403, 6404, 6405, 6406, 6407, 6408, 6409, 6410, 6411, 6412 } };

    HuWinMesClear(boardResult2_Tumble->amount);
    HuWinMesSet(boardResult2_Tumble->amount, msg.v[boardResult2_StatsTop + boardResult2_StatsCursor], -1, -1);
    boardResult2_SetTumbleFace(*boardResult2_Tumble->obj->omObj1->model,
                               boardResult2_TumbleMotion.v[boardResult2_TumbleReaction[boardResult2_StatsTop + boardResult2_StatsCursor]]);
}

// Process: slide one player's row in.
void boardResult2_PlaceRowSlideIn(void) {
    s32 i;
    f32 angle;
    f32 amp;

    i = *(s32 *)HuPrcCurrentGet()->user_data;
    for (angle = 90.0f; angle < 180.0f; angle += 10.0f) {
        HuSprPosSet(boardResult2_PlaceRow[i]->group, 0, 0x6F, (i * 40 + 69) + sindf(angle) * -(i * 40 + 109));
        HuPrcVSleep();
    }
    amp = -8.0f;
    HuAudFXPlay(0x178);
    for (angle = 0.0f; angle <= 1260.0f; angle += 50.0f) {
        HuSprPosSet(boardResult2_PlaceRow[i]->group, 0, 0x6F, (i * 40 + 69) + sindf(angle) * amp);
        amp += 0.3174603f;
        if (amp > 0.0f) {
            amp = 0.0f;
        }
        HuPrcVSleep();
    }
    HuSprPosSet(boardResult2_PlaceRow[i]->group, 0, 0x6F, i * 40 + 69);
    omDelPrcObj(NULL);
}

// Process: drop the title in.
void boardResult2_TitleDropIn(void) {
    f32 angle;
    f32 amp;

    for (angle = 90.0f; angle < 180.0f; angle += 10.0f) {
        HuSprPosSet(boardResult2_TitleSprite->group, 0, 160, sindf(angle) * -73.0f + 33.0f);
        HuPrcVSleep();
    }
    amp = -4.0f;
    HuAudFXPlay(0x179);
    for (angle = 0.0f; angle <= 720.0f; angle += 50.0f) {
        HuSprPosSet(boardResult2_TitleSprite->group, 0, 160, sindf(angle) * amp + 33.0f);
        amp += 0.2777778f;
        if (0.0f < amp) {
            amp = 0.0f;
        }
        HuPrcVSleep();
    }
    HuSprPosSet(boardResult2_TitleSprite->group, 0, 160, 33);
    omDelPrcObj(NULL);
}

extern BoardResultSprites *boardResult2_BackSprite;
s32 MBDHelpWinCreate(s32, s32, s32, s32);
void MgPlayerIndexGet(s32);
s32 MBDPlayerComCheck(s16);
void boardResult2_PlaceRowSlideIn(void);
void boardResult2_TitleDropIn(void);
void boardResult2_PlaceSpritesCreate(void);
void boardResult2_StatsSpritesCreate(void);
void boardResult2_StatsMessageShow(void);
void boardResult2_StatsHide(void);
void boardResult2_PlaceShow(void);
void boardResult2_PlaceHide(void);
void boardResult2_StatsShow(void);
void boardResult2_PlaceSpritesKill(void);
void boardResult2_StatsSpritesKill(void);
void boardResult2_StatsPageDraw(void);
// Process: show the results and the statistics until A is pressed on the results. In story mode
// the music keeps playing when a computer player won.
void boardResult2_Main(void) {
    void *data;
    Process *proc;
    s32 *work;
    s32 i;
    s32 allCom;
    s32 timer;
    s32 statsF;
    s32 helpWinA;
    s32 helpWinB;
    s32 oldCursor;
    s32 oldTop;
    f32 t;
    f32 amp;

    helpWinA = 0;
    helpWinB = 0;
    boardResult2_BackSprite = MBDSprSetCreate(6, 0);
    data = DataRead(0x13002F);
    boardResult2_BackSprite->sprites[0] = HuSprResRead(data);
    DataClose(data);
    for (i = 0; i < 6; i++) {
        HuSprResSet(boardResult2_BackSprite->group, i, boardResult2_BackSprite->sprites[0], 0);
        HuSprPriSet(boardResult2_BackSprite->group, i, 200);
        HuSprAttrSet(boardResult2_BackSprite->group, i, 0x4000);
        HuSprPosSet(boardResult2_BackSprite->group, i, (i / 2) * 128 + 64, (i & 1) * 128 + 64);
    }
    statsF = 0;
    boardResult2_PlaceSpritesCreate();
    boardResult2_StatsSpritesCreate();
    boardResult2_StatsMessageShow();
    boardResult2_StatsHide();
    boardResult2_PlaceShow();
    for (i = 0; i < 4; i++) {
        HuSprPosSet(boardResult2_PlaceRow[i]->group, 0, 0x6F, -40);
    }
    HuSprPosSet(boardResult2_TitleSprite->group, 0, 0xA0, -40);
    HuSprPosSet(boardResult2_HeadingSprite->group, 0, 0x37, -40);
    WipeCreateIn(2, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    for (i = 3; i >= 0; i--) {
        proc = omAddPrcObj(boardResult2_PlaceRowSlideIn, 0x1000, 0, 0x40);
        work = HuMemMemoryAlloc(proc->heap, 0x20);
        proc->user_data = work;
        *work = i;
        HuPrcSleep(15);
    }
    omAddPrcObj(boardResult2_TitleDropIn, 0x1000, 0, 0);
    HuPrcSleep(20);
    for (t = 90.0f; t < 180.0f; t += 10.0f) {
        HuSprPosSet(boardResult2_HeadingSprite->group, 0, 0x37, sindf(t) * -73.0f + 41.0f);
        HuPrcVSleep();
    }
    amp = -4.0f;
    HuAudFXPlay(0x17A);
    for (t = 0.0f; t <= 720.0f; t += 50.0f) {
        HuSprPosSet(boardResult2_HeadingSprite->group, 0, 0x37, sindf(t) * amp + 41.0f);
        amp += 0.2777778f;
        if (amp > 0.0f) {
            amp = 0.0f;
        }
        HuPrcVSleep();
    }
    HuSprPosSet(boardResult2_HeadingSprite->group, 0, 0x37, 41);
    allCom = 0;
    for (i = 0; i < 4; i++) {
        if (MBDPlayerComCheck(i) == 0) {
            break;
        }
    }
    if (i == 4) {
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
            for (i = 0; i < 4; i++) {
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
                        boardResult2_PlaceHide();
                        boardResult2_StatsShow();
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
                    oldCursor = boardResult2_StatsCursor;
                    oldTop = boardResult2_StatsTop;
                    if (D_800C9520_main[GwPlayer[i].pad] & 0x1000) {
                        statsF = 0;
                        boardResult2_StatsHide();
                        boardResult2_PlaceShow();
                    } else if (D_800D0590_main[GwPlayer[i].pad] & 0x100) {
                        if (++boardResult2_StatsCursor >= 4) {
                            boardResult2_StatsCursor = 3;
                            if (++boardResult2_StatsTop >= 10) {
                                boardResult2_StatsTop = 9;
                            }
                        }
                    } else if (D_800D0590_main[GwPlayer[i].pad] & 0x200) {
                        if (--boardResult2_StatsCursor < 0) {
                            boardResult2_StatsCursor = 0;
                            if (--boardResult2_StatsTop < 0) {
                                boardResult2_StatsTop = 0;
                            }
                        }
                    }
                    if (boardResult2_StatsCursor != oldCursor || boardResult2_StatsTop != oldTop) {
                        boardResult2_StatsMessageShow();
                        boardResult2_StatsPageDraw();
                    }
                }
            }
            if (statsF == 1) {
                if (boardResult2_StatsTop == 0 && boardResult2_StatsCursor == 0) {
                    HuSprAttrSet(boardResult2_ArrowSprite->group, 0, 0x8000);
                } else {
                    HuSprAttrReset(boardResult2_ArrowSprite->group, 0, 0x8000);
                }
                if (boardResult2_StatsTop == 9 && boardResult2_StatsCursor == 3) {
                    HuSprAttrSet(boardResult2_ArrowSprite->group, 1, 0x8000);
                } else {
                    HuSprAttrReset(boardResult2_ArrowSprite->group, 1, 0x8000);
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
    if (!(GwSystem.playMode & 4) || (GwPlayer[kakusiMasuItemHis[0]].stat & 1)) {
        HuAudSeqFadeOut(60);
    }
    WipeCreateOut(0, 20);
    HuPrcSleep(20);
    boardResult2_PlaceSpritesKill();
    boardResult2_StatsSpritesKill();
    MBDSprSetKill(boardResult2_BackSprite);
    D_800D530C_main = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Free everything and leave once the fade has finished.
void boardResult2_ExitAfterFade(omObjData *obj) {
    if (WipeStatGet() == 0) {
        boardResult2_CloseView();
        boardResult2_BoardSystemsClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Start the exit when the main process asks for it.
void boardResult2_WatchEnd(omObjData *obj) {
    if (D_800D530C_main != 0) {
        obj->func = boardResult2_ExitAfterFade;
    }
}

// Start the shared board systems.
void boardResult2_BoardSystemsInit(void) {
    MBDModelInit();
    MBDPlayerModelInit();
    MBDSprSetInit();
}

// Close the shared board systems.
void boardResult2_BoardSystemsClose(void) {
    MBDPlayerModelKillAll();
    MBDWaitModelKill();
    MBDSprSetKillAll();
}

// Set up the camera and light.
void boardResult2_InitView(void) {
    Hu3DCamInit(2U);
    HmfLightColorSet(1, 0xFFU, 0xFFU, 0xFFU);
}

// Does the view's clean up.
void boardResult2_CloseView(void) {
}

