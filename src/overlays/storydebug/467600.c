#include "common.h"
#include "storyDebug.h"

#define DEFAULT_X_POS 24
#define DEFAULT_Y_POS 16

#define GET_TEXT_X_POSITION(j) ((j) * 20 + 48)
#define INCREMENT_TEXT_Y_POSITION() (TextYPos += 8)

//.data
// screen scissor dimensions
RectF ScissorDimensions = { 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT };
s16 StringBufferIndex = 0; // only used once and never written to?
u16 TextYPos = DEFAULT_Y_POS;

// Sets up the camera and lights and starts the story data screen.
void storyDebug_Init(void) {
    omInitObjMan(10, 10);
    omSysObjInit();
    Hu3DCamInit(1);
    CameraScissorSet(0, &ScissorDimensions);
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 120, 120, 120);
    HmfLightColorSet(1, 64, 64, 96);
    HmfLightDirSet(1, -100.0f, 100.0f, 100.0f);
    omAddPrcObj(storyDebug_StoryViewProc, 0xE000, 0, 0);
    omAddObj(0x500, 0, 0, -1, storyDebug_CheckExit);
    WipeCreateIn(0, 0);
}

// Prints 16 lines of eight bytes of storyDebug_MemDumpBuf in hex.
void storyDebug_DrawMemDump(void) {
    s32 offset;
    s32 i, j;

    offset = StringBufferIndex;
    fontcolor = 15;

    for (i = 0; i < 16 && (i * 8) < ARRAY_COUNT(storyDebug_MemDumpBuf); i++) {
        sprintf(omDbgStrBuf, "%3X:", offset);
        print8(40, (i * 10 + 48), omDbgStrBuf);
        for (j = 0; j < 8; j++) {
            sprintf(omDbgStrBuf, "%02X", storyDebug_MemDumpBuf[offset + j]);
            print8((j * 24 + 80), (i * 10 + 48), omDbgStrBuf);
        }
        offset += 8;
    }
}

// Shows the data of two players at a time. A switches to the other two.
void storyDebug_PlayerViewProc(void) {
    s16 firstPlayer;
    s16 i;

    firstPlayer = 0;
    SLCurBoxNoSet(0);
    SLLoadDuel();
    while (1) {
        HuPrcVSleep();
        if (HuPadBtnDown[0] & 0x8000) {
            firstPlayer = (firstPlayer == 0) ? 2 : 0;
        }

        TextYPos = DEFAULT_Y_POS;

        for (i = firstPlayer; i < firstPlayer + 2; i++) {
            storyDebug_DrawPlayer(i);
        }
    }
}

// Prints the GwPlayer fields of one player.
void storyDebug_DrawPlayer(s16 playerIndex) {
    char buffer[256];

    fontcolor = 10;
    sprintf(buffer, "PLAYER%d", playerIndex);
    print8(DEFAULT_X_POS, TextYPos, buffer);
    INCREMENT_TEXT_Y_POSITION();

    fontcolor = 15;

    sprintf(buffer, "PAD:%2X,CHR:%2X,STAT:%2x,GCOIN:%4X", GwPlayer[playerIndex].pad, GwPlayer[playerIndex].chr, GwPlayer[playerIndex].stat, GwPlayer[playerIndex].gameCoin);
    print8(DEFAULT_X_POS, TextYPos, buffer);
    INCREMENT_TEXT_Y_POSITION();

    sprintf(buffer, "BCOIN:%4X,COIN:%4X,CCOIN:%4x", GwPlayer[playerIndex].bonusCoin, GwPlayer[playerIndex].coin, GwPlayer[playerIndex].checkCoin);
    print8(DEFAULT_X_POS, TextYPos, buffer);
    INCREMENT_TEXT_Y_POSITION();

    sprintf(buffer, "STAR:%2X,CLINK:%2X,CIDX:%2x,NLINK:%2X", GwPlayer[playerIndex].star, GwPlayer[playerIndex].clink, GwPlayer[playerIndex].cidx, GwPlayer[playerIndex].nlink);
    print8(DEFAULT_X_POS, TextYPos, buffer);
    INCREMENT_TEXT_Y_POSITION();

    sprintf(buffer, "NIDX:%2X,NNLINK:%2X,NNIDX:%2X,BLINK:%2X", GwPlayer[playerIndex].nidx, GwPlayer[playerIndex].nnlink, GwPlayer[playerIndex].nnidx, GwPlayer[playerIndex].blink);
    print8(DEFAULT_X_POS, TextYPos, buffer);
    INCREMENT_TEXT_Y_POSITION();

    sprintf(buffer, "BIDX:%2X,REV:%2X,ITEM0#%2d,ITEM1#%2d", GwPlayer[playerIndex].bidx, GwPlayer[playerIndex].rev, GwPlayer[playerIndex].itemNo[0], GwPlayer[playerIndex].itemNo[1]);
    print8(DEFAULT_X_POS, TextYPos, buffer);
    INCREMENT_TEXT_Y_POSITION();

    sprintf(buffer, "ITEM2#%2d,ITURN:%2X,COL:%2X,TURN:%2X", GwPlayer[playerIndex].itemNo[2], GwPlayer[playerIndex].itemTurn, GwPlayer[playerIndex].color, GwPlayer[playerIndex].turn);
    print8(DEFAULT_X_POS, TextYPos, buffer);
    INCREMENT_TEXT_Y_POSITION();

    sprintf(buffer, "GPRZ:%4X,CPRZ:%4X,HPRZ:%4X", GwPlayer[playerIndex].gamePrize, GwPlayer[playerIndex].coinPrize, GwPlayer[playerIndex].stats.prize.hatenaPrize);
    print8(DEFAULT_X_POS, TextYPos, buffer);
    INCREMENT_TEXT_Y_POSITION();

    sprintf(buffer, "RPRZ:%2X,BPRZ:%2X,EPRZ:%2X,KPRZ:%2X", GwPlayer[playerIndex].stats.prize.redPrize, GwPlayer[playerIndex].stats.prize.bluePrize, GwPlayer[playerIndex].stats.prize.eventPrize, GwPlayer[playerIndex].stats.prize.kupaPrize);
    print8(DEFAULT_X_POS, TextYPos, buffer);
    INCREMENT_TEXT_Y_POSITION();

    sprintf(buffer, "BTLPRZ:%2X,IPRZ:%2X,BNKPRZ:%2X", GwPlayer[playerIndex].stats.prize.battlePrize, GwPlayer[playerIndex].stats.prize.itemPrize, GwPlayer[playerIndex].stats.prize.bankPrize);
    print8(DEFAULT_X_POS, TextYPos, buffer);
    INCREMENT_TEXT_Y_POSITION();

    sprintf(buffer, "GBPRZ#%2d,DUEL#%2d", GwPlayer[playerIndex].stats.prize.gamblePrize, GwPlayer[playerIndex].stats.prize.duelNo);
    print8(DEFAULT_X_POS, TextYPos, buffer);
    INCREMENT_TEXT_Y_POSITION();
}

// Leaves the overlay when omSysExitReq is set.
void storyDebug_CheckExit(omObjData *obj) {
    if (omSysExitReq != 0) {
        omOvlReturnEx(1);
    }
}

// Redraws the story data every frame. A clears the arrays and saves.
void storyDebug_StoryViewProc(void) {
    s16 i, j;

    SLCurBoxNoSet(0);
    SLLoadStory();
    while (1) {
        HuPrcVSleep();
        storyDebug_DrawStory();
        if (HuPadBtnDown[0] & 0x8000) {
            for (j = 0; j < ARRAY_COUNT(GwStory.grades); j++) {
                GwStory.grades[j] = 0;
            }
            for (i = 0; i < ARRAY_COUNT_2D_ROWS(GwStory.recordGrades); i++) {
                for (j = 0; j < ARRAY_COUNT_2D_COLS(GwStory.recordGrades); j++) {
                    GwStory.recordGrades[i][j] = 0;
                }
            }
            for (j = 0; j < ARRAY_COUNT(GwStory.recordLastGrade); j++) {
                GwStory.recordLastGrade[j] = 0;
            }
            for (j = 0; j < ARRAY_COUNT(GwStory.recordDifficulty); j++) {
                GwStory.recordDifficulty[j] = 0;
            }
            SLSaveStory(1);
        }
        TextYPos = DEFAULT_Y_POS;
    }
}

// Prints the GwStory fields.
void storyDebug_DrawStory(void) {
    char buffer[0x120];
    s16 i, j;

    fontcolor = 15;
    sprintf(buffer, "INDEX:%2X,CHR:%2X,DIF:%2X,LAST:%2X", GwStory.stage, GwStory.chr, GwStory.difficulty, GwStory.lastGrade);
    print8(DEFAULT_X_POS, TextYPos, buffer);
    INCREMENT_TEXT_Y_POSITION();

    print8(DEFAULT_X_POS, TextYPos, "SC:");
    // iterate over first half of the array
    for (j = 0; j < ARRAY_COUNT(GwStory.grades) / 2; j++) {
        sprintf(buffer, "%2X", GwStory.grades[j]);
        print8(GET_TEXT_X_POSITION(j), TextYPos, buffer);
    }

    INCREMENT_TEXT_Y_POSITION();

    // iterate over last half of the array
    for (j = 0; j < ARRAY_COUNT(GwStory.grades) / 2; j++) {
        sprintf(buffer, "%2X", GwStory.grades[j + 6]);
        print8(GET_TEXT_X_POSITION(j), TextYPos, buffer);
    }

    INCREMENT_TEXT_Y_POSITION();

    print8(DEFAULT_X_POS, TextYPos, "HS:");

    for (i = 0; i < ARRAY_COUNT_2D_ROWS(GwStory.recordGrades); i++) {
        // iterate over first half of array
        for (j = 0; j < ARRAY_COUNT_2D_COLS(GwStory.recordGrades) / 2; j++) {
            sprintf(buffer, "%2X", GwStory.recordGrades[i][j]);
            print8(GET_TEXT_X_POSITION(j), TextYPos, buffer);
        }

        INCREMENT_TEXT_Y_POSITION();

        // iterate over last half of array
        for (j = 0; j < ARRAY_COUNT_2D_COLS(GwStory.recordGrades) / 2; j++) {
            sprintf(buffer, "%2X", GwStory.recordGrades[i][j + 6]);
            print8(GET_TEXT_X_POSITION(j), TextYPos, buffer);
        }

        INCREMENT_TEXT_Y_POSITION();
    }

    print8(DEFAULT_X_POS, TextYPos, "HL:");

    for (j = 0; j < ARRAY_COUNT(GwStory.recordLastGrade); j++) {
        sprintf(buffer, "%2X", GwStory.recordLastGrade[j]);
        print8(GET_TEXT_X_POSITION(j), TextYPos, buffer);
    }

    INCREMENT_TEXT_Y_POSITION();

    print8(DEFAULT_X_POS, TextYPos, "HD:");

    for (j = 0; j < ARRAY_COUNT(GwStory.recordDifficulty); j++) {
        sprintf(buffer, "%2X", GwStory.recordDifficulty[j]);
        print8(GET_TEXT_X_POSITION(j), TextYPos, buffer);
    }

    INCREMENT_TEXT_Y_POSITION();
}
