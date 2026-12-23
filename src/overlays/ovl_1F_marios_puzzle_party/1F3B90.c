#include "common.h"
#include "mallocblock.h"
#include "mariosPuzzleParty.h"

extern s32 mariosPuzzleParty_BoardCount;
extern s32 mariosPuzzleParty_Out[];
extern Process *mariosPuzzleParty_BoardProcess[];

extern s32 mariosPuzzleParty_BreakCount;
extern MariosPuzzlePartyBreakCell mariosPuzzleParty_BreakList[];

extern MariosPuzzlePartyCell mariosPuzzleParty_Cell[][6][40];

extern s32 mariosPuzzleParty_Ending;

extern u8 D_800D6A90_main;
extern MariosPuzzlePartyBreakEffect mariosPuzzleParty_BreakEffect[160];
extern s32 mariosPuzzleParty_TimeLeft;
extern s32 mariosPuzzleParty_ThwompGroup[4];
extern MariosPuzzlePartyPiece mariosPuzzleParty_CurrentPiece[4];
extern MariosPuzzlePartyPiece mariosPuzzleParty_NextPiece[4];
u8 MgFlowStateGet(void);
s32 mariosPuzzleParty_ColumnTop(s32, s32);
s32 mariosPuzzleParty_ColumnBlockCount(s32, s32);
s32 mariosPuzzleParty_ColumnFullBlockCount(s32, s32);
void mariosPuzzleParty_MatchResolve(s32, s32);
void mariosPuzzleParty_ColumnSquash(void);
void mariosPuzzleParty_BreakEffectUpdate(omObjData *);
void mariosPuzzleParty_BreakEffectSpawn(s32, s32, s32);
void mariosPuzzleParty_BoardShake(void);
void mariosPuzzleParty_TimeDigitsSet(s32, s32);
s16 mariosPuzzleParty_BatchSpriteAdd(s32, f32, f32);
void mariosPuzzleParty_BatchSpritePosSet(s16, f32, f32);
void mariosPuzzleParty_BatchSpriteRemove(s16);

extern s32 mariosPuzzleParty_ShakeOffsetY[];

void mariosPuzzleParty_BlockPlace(s32 board, s32 type, s32 kind, s32 row, s32 col);
void mariosPuzzleParty_BlockFall();

s32 mariosPuzzleParty_BlockSpriteCreate(s32, s32, s32, s32, s32);

void mariosPuzzleParty_BlockRemove(s32, s32, s32);
void mariosPuzzleParty_HardBlocksRemove(s32, s32, s32, s32, s32);
extern s32 mariosPuzzleParty_Chain[];
extern s32 mariosPuzzleParty_TurnScore[];
extern s32 mariosPuzzleParty_ChainScore[];

extern s16 D_800CDA7C_main[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];
extern MariosPuzzlePartyComInput mariosPuzzleParty_ComInput[];

extern s16 D_800EB930_minigame;
extern u8 D_800EBEB0_minigame[];
extern u8 mariosPuzzleParty_FlowData[];
extern MariosPuzzlePartySparkInit mariosPuzzleParty_SparkInit[];
s32 omCameraViewAdd();
void Hu3DGridHitListInit(void *, s32);
void func_800E1804_minigame(void);
void MgFlowInit(void *);
void mariosPuzzleParty_ExitWatch(void);
void mariosPuzzleParty_BoardMain(void);
void mariosPuzzleParty_SparkMain(void);
void mariosPuzzleParty_PauseWatch(void);
void mariosPuzzleParty_BoardSway(void);
void mariosPuzzleParty_MatchFlow(void);

// Set up objects, the view, the players and the processes.
void mariosPuzzleParty_Init(void) {
    Process *prc;
    MariosPuzzlePartySparkNew *work;
    u8 cam;
    s32 i;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 0x40);
    HmfSprInit(32);
    omInitObjMan(170, 200);
    omSysObjInit();
    func_800E1804_minigame();
    HuWinInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omCameraInit(1);
    cam = omCameraViewAdd();
    ScissorSet(cam, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cam, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 16.0f, 500.0f, 5000.0f);
    CZoom = 800.0f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 0.0f;
    Center.z = 0.0f;
    omAddPrcObj(mariosPuzzleParty_MatchFlow, 0x4001, 0x800, 0);
    for (i = 0; i < 4; i++) {
        mariosPuzzleParty_BoardProcess[i] = prc = omAddPrcObj(mariosPuzzleParty_BoardMain, 0x4001, 0x3000, 0);
        prc->user_data = (void *)i;
    }
    mariosPuzzleParty_BoardCount = i;
    omAddPrcObj(mariosPuzzleParty_BoardSway, 0x4001, 0x800, 0);
    for (i = 0; i < 8; i++) {
        prc = omAddPrcObj(mariosPuzzleParty_SparkMain, 0x4001, 0x800, 0);
        prc->user_data = work = HuMemAlloc(sizeof(MariosPuzzlePartySparkNew));
        work->x = mariosPuzzleParty_SparkInit[i].x;
        work->y = mariosPuzzleParty_SparkInit[i].y;
        work->velX = mariosPuzzleParty_SparkInit[i].velX;
        work->velY = mariosPuzzleParty_SparkInit[i].velY;
        work->spread = mariosPuzzleParty_SparkInit[i].spread;
        work->dir = mariosPuzzleParty_SparkInit[i].dir;
    }
    mariosPuzzleParty_GameInit();
    omAddPrcObj(mariosPuzzleParty_ExitWatch, 0x4001, 0x800, 0);
    omPrcSetStatBit(omAddPrcObj(mariosPuzzleParty_PauseWatch, 0x4001, 0x800, 0), 0xA0);
    MgFlowInit(mariosPuzzleParty_FlowData);
    D_800EB930_minigame = 56;
    WipeCreateIn(0xFF, 16);
}

// Leave the overlay when asked to.
void mariosPuzzleParty_ExitWatch(void) {
    s32 exit = 0;

    while (TRUE) {
        if (D_800D530C_main == 1) {
            exit = 1;
        }
        if (exit) {
            mariosPuzzleParty_Ending = 1;
            WipeCreateOut(0, 20);
            HuAudSeqFadeOut(30);
            HuAudFXFadeOutAll(30);
            while (WipeStatGet() != 0) {
                HuPrcVSleep();
            }
            Hu3DBGColorSet(0, 0, 0);
            HuWinAllKill();
            omOvlKill();
            omOvlReturnEx(1);
        }
        HuPrcVSleep();
    }
}

typedef struct MariosPuzzlePartyOrigin {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
} MariosPuzzlePartyOrigin;
extern s32 mariosPuzzleParty_BoardOrigin[4][2];

// Put a block into a well.
void mariosPuzzleParty_BlockPlace(s32 board, s32 type, s32 kind, s32 row, s32 col) {
    MariosPuzzlePartyCellView *cell;
    MariosPuzzlePartyCellView *next;

    cell = (MariosPuzzlePartyCellView *)&mariosPuzzleParty_Cell[board][row][col];
    cell->color = type;
    cell->x = mariosPuzzleParty_BoardOrigin[board][0] + row * 14;
    cell->y = mariosPuzzleParty_BoardOrigin[board][1] - col * 7;
    cell->state = kind;
    cell->sprite = mariosPuzzleParty_BlockSpriteCreate(board, cell->color, cell->state, cell->x, cell->y);
    if (kind == 1) {
        next = (MariosPuzzlePartyCellView *)&mariosPuzzleParty_Cell[board][row][col + 1];
        next->color = type;
        next->x = cell->x;
        next->y = cell->y - 7;
        next->state = 2;
        next->sprite = cell->sprite;
    }
}

// Directions and buttons held by a player or computer player.
u16 mariosPuzzleParty_PadHeld(s32 player) {
    u16 btn;

    if (!(GwPlayer[player].stat & 1)) {
        btn = D_800CDA7C_main[GwPlayer[player].pad];
        btn &= 0xF0FF;
        if (D_800CBB6E_main[GwPlayer[player].pad] > 30.0f) {
            btn |= 0x100;
        }
        if (D_800CBB6E_main[GwPlayer[player].pad] < -30.0f) {
            btn |= 0x200;
        }
        if (D_800D20A1_main[GwPlayer[player].pad] < -30.0f) {
            btn |= 0x400;
        }
    } else {
        btn = mariosPuzzleParty_ComInput[player].btn;
    }
    return btn;
}

typedef struct MariosPuzzlePartyCom {
    /* 0x00 */ s32 height[4];
    /* 0x10 */ s32 match[2][4];
    /* 0x30 */ s32 mode;
    /* 0x34 */ s32 column;
    /* 0x38 */ s32 swap;
    /* 0x3C */ s32 wait;
    /* 0x40 */ u16 btn;
    /* 0x42 */ u16 btnDown;
} MariosPuzzlePartyCom; // sizeof 0x44
extern MariosPuzzlePartyCom mariosPuzzleParty_Com[];

// Buttons newly pressed by a player or computer player.
u16 mariosPuzzleParty_PadPressed(s32 player, u16 mask) {
    MariosPuzzlePartyCom *cpu;
    u16 btn;

    if (!(GwPlayer[player].stat & 1)) {
        btn = D_800D5558_main[GwPlayer[player].pad];
        btn &= mask;
    } else {
        cpu = &mariosPuzzleParty_Com[player];
        btn = cpu->btnDown;
        btn &= mask;
        cpu->btnDown &= ~mask;
    }
    return btn;
}

typedef struct MariosPuzzlePartyColorPair {
    /* 0x00 */ s32 colorA;
    /* 0x04 */ s32 colorB;
} MariosPuzzlePartyColorPair;
extern u8 D_800CE20A_main;
extern s16 D_800CB890_main[];
extern s32 mariosPuzzleParty_BlockSprite[];
extern s32 mariosPuzzleParty_SparkSprite;
extern s32 mariosPuzzleParty_BoardBackSprite;
extern s32 mariosPuzzleParty_OutSprite0;
extern s32 mariosPuzzleParty_BoardFrameSprite;
extern s32 mariosPuzzleParty_BoardShadeSprite;
extern s32 mariosPuzzleParty_RecordDigitSprite;
extern s32 mariosPuzzleParty_RecordLabelSprite;
extern s32 mariosPuzzleParty_TimeDigitSprite;
extern s32 mariosPuzzleParty_ThwompSprite;
extern s32 mariosPuzzleParty_BannerSprite;
extern s32 mariosPuzzleParty_ThrowerSprite;
extern s32 mariosPuzzleParty_ThrowerThwompSprite;
extern s32 mariosPuzzleParty_FaceSprite[];
extern s32 mariosPuzzleParty_ScoreDigitSprite;
extern s32 mariosPuzzleParty_ScoreLabelSprite;
extern s32 mariosPuzzleParty_ChainDigitSprite;
extern s32 mariosPuzzleParty_ChainSignSprite;
extern s32 mariosPuzzleParty_ChainLabelSprite;
extern s32 mariosPuzzleParty_Garbage[];
extern s32 mariosPuzzleParty_Mode;
extern s32 mariosPuzzleParty_TargetScore;
extern s32 mariosPuzzleParty_Stopped[];
extern s32 mariosPuzzleParty_BlocksBroken[];
extern s32 mariosPuzzleParty_Unused[];
extern s32 mariosPuzzleParty_BoardOffsetY[];
extern s32 mariosPuzzleParty_SlideOffset[];
extern s32 mariosPuzzleParty_PieceOrderIndex[];
extern MariosPuzzlePartyColorPair mariosPuzzleParty_PieceOrder[];
extern s32 mariosPuzzleParty_SoloBoardOrigin[4][2];
void espAttrSet(u16, s32);
void espFilePaletteScale(s16, f32, f32, f32);
void mariosPuzzleParty_RecordDisplay(void);
void mariosPuzzleParty_TimerMain(void);
void mariosPuzzleParty_ThwompRain(void);
void mariosPuzzleParty_BatchInit(s32);
void mariosPuzzleParty_BatchGroupAdd(s32, s32);

// Load the sprites, clear the wells and choose the piece order.
void mariosPuzzleParty_GameInit(void) {
    s32 v;
    u16 spr;
    void *file;
    s32 i;
    s32 j;
    s32 k;
    MariosPuzzlePartyCell *cell;
    MariosPuzzlePartyColorPair *p;
    s32 a;
    s32 tmp;

    switch (D_800CE20A_main) {
        case 1:
            mariosPuzzleParty_Mode = 1;
            v = D_800CB890_main[2];
            break;
        case 2:
            mariosPuzzleParty_Mode = 2;
            v = 9999;
            break;
        default:
            mariosPuzzleParty_Mode = 0;
            v = 100;
            break;
    }
    mariosPuzzleParty_TargetScore = v;
    spr = InitEspriteSlot(espFileLoad(0x400000), 0, 1);
    espAttrSet(spr, 0x4000);
    espPosSet(spr, 160, 120);
    espPriSet(spr, 0xFFFF);
    file = DataRead(0x210028);
    mariosPuzzleParty_SparkSprite = HuSprResRead(file);
    DataClose(file);
    file = DataRead(0x400001);
    mariosPuzzleParty_BoardBackSprite = HuSprResRead(file);
    DataClose(file);
    file = DataRead(0x400002);
    mariosPuzzleParty_OutSprite0 = HuSprResRead(file);
    DataClose(file);
    file = DataRead(0x400003);
    mariosPuzzleParty_BoardFrameSprite = HuSprResRead(file);
    DataClose(file);
    file = DataRead(0x400004);
    mariosPuzzleParty_BoardShadeSprite = HuSprResRead(file);
    DataClose(file);
    for (i = 0; i < 4; i++) {
        file = DataRead((GwPlayer[i].chr + 5) | 0x400000);
        mariosPuzzleParty_FaceSprite[i] = HuSprResRead(file);
        DataClose(file);
    }
    file = DataRead(0x400014);
    mariosPuzzleParty_ThwompSprite = HuSprResRead(file);
    DataClose(file);
    file = DataRead(0x400015);
    mariosPuzzleParty_BannerSprite = HuSprResRead(file);
    DataClose(file);
    file = DataRead(0x400016);
    mariosPuzzleParty_ThrowerSprite = HuSprResRead(file);
    DataClose(file);
    file = DataRead(0x400017);
    mariosPuzzleParty_ThrowerThwompSprite = HuSprResRead(file);
    DataClose(file);
    file = DataRead(0x40001A);
    mariosPuzzleParty_ScoreDigitSprite = HuSprResRead(file);
    DataClose(file);
    if (mariosPuzzleParty_Mode == 0) {
        file = DataRead(0x400019);
        mariosPuzzleParty_ScoreLabelSprite = HuSprResRead(file);
        DataClose(file);
    } else {
        file = DataRead(0x400018);
        mariosPuzzleParty_ScoreLabelSprite = HuSprResRead(file);
        DataClose(file);
    }
    file = DataRead(0x40001B);
    mariosPuzzleParty_ChainDigitSprite = HuSprResRead(file);
    DataClose(file);
    file = DataRead(0x40001C);
    mariosPuzzleParty_ChainSignSprite = HuSprResRead(file);
    DataClose(file);
    file = DataRead(0x40001D);
    mariosPuzzleParty_ChainLabelSprite = HuSprResRead(file);
    DataClose(file);
    mariosPuzzleParty_BatchInit(0x1D);
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 7; i++) {
            mariosPuzzleParty_BatchGroupAdd((i + 13) | 0x400000, 50);
        }
    }
    mariosPuzzleParty_BatchGroupAdd(0x40001E, 160);
    for (i = 0; i < 7; i++) {
        file = DataRead((i + 13) | 0x400000);
        mariosPuzzleParty_BlockSprite[i] = HuSprResRead(file);
        DataClose(file);
    }
    if (mariosPuzzleParty_Mode == 2) {
        file = DataRead(0x31);
        mariosPuzzleParty_RecordDigitSprite = HuSprResRead(file);
        DataClose(file);
        espFilePaletteScale(mariosPuzzleParty_RecordDigitSprite, 0.0f, 1.0f, 0.0f);
        file = DataRead(0x40001F);
        mariosPuzzleParty_RecordLabelSprite = HuSprResRead(file);
        DataClose(file);
        espFilePaletteScale(mariosPuzzleParty_RecordLabelSprite, 0.0f, 1.0f, 0.0f);
        omAddPrcObj(mariosPuzzleParty_RecordDisplay, 0x4001, 0, 0);
        file = DataRead(0x31);
        mariosPuzzleParty_TimeDigitSprite = HuSprResRead(file);
        DataClose(file);
        omAddPrcObj(mariosPuzzleParty_TimerMain, 0x4001, 0, 0);
        omAddPrcObj(mariosPuzzleParty_ThwompRain, 0x4001, 0, 0)->user_data = (void *)30;
        omAddPrcObj(mariosPuzzleParty_ThwompRain, 0x4001, 0, 0)->user_data = (void *)70;
        omAddPrcObj(mariosPuzzleParty_ThwompRain, 0x4001, 0, 0)->user_data = (void *)100;
        omAddPrcObj(mariosPuzzleParty_ThwompRain, 0x4001, 0, 0)->user_data = (void *)220;
        omAddPrcObj(mariosPuzzleParty_ThwompRain, 0x4001, 0, 0)->user_data = (void *)270;
        omAddPrcObj(mariosPuzzleParty_ThwompRain, 0x4001, 0, 0)->user_data = (void *)300;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 6; j++) {
            for (k = 0; k < 40; k++) {
                cell = &mariosPuzzleParty_Cell[i][j][k];
                cell->color = -1;
                if (j == 0 || j == 5 || k == 0) {
                    cell->state = -1;
                } else {
                    cell->state = 0;
                }
            }
        }
    }
    mariosPuzzleParty_Ending = 0;
    for (i = 0; i < 4; i++) {
        mariosPuzzleParty_Garbage[i] = 0;
        mariosPuzzleParty_Out[i] = 0;
        mariosPuzzleParty_Stopped[i] = 0;
        mariosPuzzleParty_BlocksBroken[i] = 0;
        mariosPuzzleParty_Unused[i] = mariosPuzzleParty_BoardOffsetY[i] = 0;
        mariosPuzzleParty_PieceOrderIndex[i] = 0;
        mariosPuzzleParty_SlideOffset[i] = 0;
    }
    for (i = 0; i < 30; i++) {
        p = &mariosPuzzleParty_PieceOrder[i];
        p->colorA = (u8)(rand8() % 6);
        do {
            p->colorB = (u8)(rand8() % 6);
        } while (p->colorA == p->colorB);
    }
    for (i = 0; i < 8; i++) {
        j = rand8() & 3;
        do {
            k = rand8() & 3;
        } while (j == k);
        tmp = mariosPuzzleParty_BoardOrigin[j][0];
        mariosPuzzleParty_BoardOrigin[j][0] = mariosPuzzleParty_BoardOrigin[k][0];
        mariosPuzzleParty_BoardOrigin[k][0] = tmp;
    }
    if (mariosPuzzleParty_Mode == 2) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 2; j++) {
                mariosPuzzleParty_BoardOrigin[i][j] = mariosPuzzleParty_SoloBoardOrigin[i][j];
            }
        }
        for (i = 1; i < mariosPuzzleParty_BoardCount; i++) {
            for (j = 1; j < 20; j += 2) {
                mariosPuzzleParty_BlockPlace(i, 1, 3, 1, j);
                mariosPuzzleParty_BlockPlace(i, 0, 3, 2, j);
                mariosPuzzleParty_BlockPlace(i, 1, 3, 3, j);
                mariosPuzzleParty_BlockPlace(i, 0, 3, 4, j);
                mariosPuzzleParty_BlockPlace(i, 0, 3, 1, j + 1);
                mariosPuzzleParty_BlockPlace(i, 1, 3, 2, j + 1);
                mariosPuzzleParty_BlockPlace(i, 0, 3, 3, j + 1);
                mariosPuzzleParty_BlockPlace(i, 1, 3, 4, j + 1);
            }
        }
    }
}

void mariosPuzzleParty_BatchSpriteScaleSet(s32 id, f32 scaleX, f32 scaleY);

// Create the sprite of one block.
s32 mariosPuzzleParty_BlockSpriteCreate(s32 board, s32 col, s32 state, s32 x, s32 y) {
    s32 sprite = mariosPuzzleParty_BatchSpriteAdd((s16)(board * 7 + col), x, y);

    if (state != 1) {
        mariosPuzzleParty_BatchSpriteScaleSet(sprite, 1.0f, 0.5f);
    }
    return sprite;
}

typedef struct MariosPuzzlePartyPieceView {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ s32 spriteA;
    /* 0x0C */ s32 spriteB;
    /* 0x10 */ char unk10[4];
    /* 0x14 */ s32 column;
    /* 0x18 */ s32 height;
    /* 0x1C */ s32 colorA;
    /* 0x20 */ s32 colorB;
    /* 0x24 */ s32 moveDir;
    /* 0x28 */ char unk28[4];
    /* 0x2C */ f32 x;
    /* 0x30 */ f32 y;
} MariosPuzzlePartyPieceView;

// 1 when a piece cannot move to the side.
s32 mariosPuzzleParty_PieceSideCheck(s32 board, MariosPuzzlePartyPieceView *pair, s32 dir) {
    MariosPuzzlePartyCell *cell;
    s32 hit = TRUE;
    s32 off = (dir > 0) ? 14 : -14;
    s32 row = (off + pair->x - mariosPuzzleParty_BoardOrigin[board][0]) / 14.0f;
    s32 col = (mariosPuzzleParty_BoardOrigin[board][1] - pair->y) / 7.0f;

    cell = &mariosPuzzleParty_Cell[board][row][col];
    if (cell->state == 0) {
        hit = FALSE;
    }
    return hit;
}

// 1 when a Thwomp cannot move to the side.
s32 mariosPuzzleParty_ThwompSideCheck(s32 board, MariosPuzzlePartyPieceView *pair, s32 dir) {
    MariosPuzzlePartyCell *cell;
    s32 hit = TRUE;
    s32 off = (dir > 0) ? 14 : -28;
    s32 row = (off + pair->x - mariosPuzzleParty_BoardOrigin[board][0]) / 14.0f;
    s32 col = (mariosPuzzleParty_BoardOrigin[board][1] - (pair->y + 14.0f)) / 7.0f;

    cell = &mariosPuzzleParty_Cell[board][row][col];
    if (cell->state == 0) {
        hit = FALSE;
    }
    return hit;
}

// Move a piece down unless blocks are in the way.
s32 mariosPuzzleParty_PieceFall(s32 board, MariosPuzzlePartyPiece *piece, s32 speed) {
    s32 row;
    s32 col;
    s32 side;
    s32 free;
    MariosPuzzlePartyCell *cell;
    MariosPuzzlePartyCell *next;

    piece->y += speed;
    row = (piece->x - mariosPuzzleParty_BoardOrigin[board][0]) / 14.0f;
    col = (mariosPuzzleParty_BoardOrigin[board][1] - piece->y) / 7.0f;
    cell = &mariosPuzzleParty_Cell[board][row][col];
    free = 1;
    if (piece->moveDir != 0) {
        if (row * 14 - piece->x > 0.0f) {
            side = row - 1;
        } else {
            side = row + 1;
        }
        next = &mariosPuzzleParty_Cell[board][side][col];
        if (cell->state == 0 && next->state == 0) {
            piece->column = row;
            piece->height = col;
            free = 0;
        }
    } else {
        if (cell->state == 0) {
            piece->column = row;
            piece->height = col;
            free = 0;
        }
    }
    if (free) {
        piece->y -= speed;
    }
    return free;
}

// Move a Thwomp down unless blocks are in the way.
s32 mariosPuzzleParty_ThwompFall(s32 board, MariosPuzzlePartyPieceView *pair, s32 step) {
    MariosPuzzlePartyCell *cell;
    MariosPuzzlePartyCell *below;
    s32 hit = TRUE;
    s32 col;
    s32 row;
    s32 side;
    MariosPuzzlePartyCell *next;

    pair->y += step;
    col = (mariosPuzzleParty_BoardOrigin[board][1] - pair->y - 14.0f) / 7.0f;
    row = (pair->x - (mariosPuzzleParty_BoardOrigin[board][0] + 22)) / 14.0f + 1.0f;
    cell = &mariosPuzzleParty_Cell[board][row][col];
    below = &mariosPuzzleParty_Cell[board][row + 1][col];
    if (pair->moveDir != 0) {
        side = row + 2;
        if (pair->moveDir < 0) {
            side = row - 1;
        }
        next = &mariosPuzzleParty_Cell[board][side][col];
        if (cell->state == 0 && below->state == 0 && next->state == 0) {
            hit = FALSE;
        }
    } else if (cell->state == 0 && below->state == 0) {
        hit = FALSE;
    }
    if (hit) {
        pair->y -= step;
    }
    return hit;
}

// Height of the first empty cell of a column.
s32 mariosPuzzleParty_ColumnTop(s32 board, s32 row) {
    s32 i = 1;
    MariosPuzzlePartyCell *cells = mariosPuzzleParty_Cell[board][row];
    MariosPuzzlePartyCell *cell;

    for (; i < 40; i++) {
        cell = &cells[i];
        if (cell->state == 0) {
            break;
        }
    }
    return i;
}

// Number of blocks in a column.
s32 mariosPuzzleParty_ColumnBlockCount(s32 board, s32 row) {
    s32 i;
    s32 count;
    MariosPuzzlePartyCell *cell;

    for (i = 1, count = 0; i < 40; i++) {
        cell = &mariosPuzzleParty_Cell[board][row][i];
        if (cell->state == 0) {
            break;
        }
        if (cell->state == 1) {
            i++;
            count++;
        }
        if (cell->state == 3) {
            count++;
        }
    }
    return count;
}

// Number of blocks in a column that are not flattened.
s32 mariosPuzzleParty_ColumnFullBlockCount(s32 board, s32 row) {
    s32 i;
    s32 count;
    MariosPuzzlePartyCell *cell;

    for (i = 1, count = 0; i < 40; i++) {
        cell = &mariosPuzzleParty_Cell[board][row][i];
        if (cell->state == 0) {
            break;
        }
        if (cell->state == 1) {
            i++;
            count++;
        }
    }
    return count;
}

// 1 when a cell is already in the list of blocks to break.
s32 mariosPuzzleParty_BreakListFind(s32 x, s32 y) {
    s32 i;
    MariosPuzzlePartyBreakCell *piece;

    for (i = 0; i < mariosPuzzleParty_BreakCount; i++) {
        piece = &mariosPuzzleParty_BreakList[i];
        if (x == piece->column && y == piece->height) {
            return 1;
        }
        if (piece->state == 1 && x == piece->column && y == piece->height + 1) {
            return 1;
        }
    }
    return 0;
}

// Break one block.
void mariosPuzzleParty_BlockRemove(s32 board, s32 row, s32 col) {
    MariosPuzzlePartyCell *cell = &mariosPuzzleParty_Cell[board][row][col];

    if (cell->color != 6) {
        mariosPuzzleParty_BlocksBroken[board]++;
    }
    mariosPuzzleParty_BreakEffectSpawn(board, row, col);
    if (cell->state == 2) {
        col--;
        cell = &mariosPuzzleParty_Cell[board][row][col];
    }
    mariosPuzzleParty_BatchSpriteRemove(cell->sprite);
    cell->sprite = -1;
    if (cell->state == 1) {
        cell = &mariosPuzzleParty_Cell[board][row][col + 1];
        cell->color = -1;
        cell->state = 0;
    }
    cell = &mariosPuzzleParty_Cell[board][row][col];
    cell->color = -1;
    cell->state = 0;
}

// List a block and the same colored blocks connected to it.
void mariosPuzzleParty_MatchCollect(s32 board, s32 x, s32 y, s32 color, s32 type) {
    MariosPuzzlePartyCell *cell;

    if (type == 2) {
        y--;
        type = 1;
    }
    mariosPuzzleParty_BreakList[mariosPuzzleParty_BreakCount].column = x;
    mariosPuzzleParty_BreakList[mariosPuzzleParty_BreakCount].height = y;
    mariosPuzzleParty_BreakList[mariosPuzzleParty_BreakCount].state = type;
    mariosPuzzleParty_BreakCount++;
    if (mariosPuzzleParty_BreakCount >= 80) {
        osSyncPrintf("BlockDelete Over\n");
        while (1) {
            HuPrcVSleep();
        }
    }
    if (color != 6) {
        if (mariosPuzzleParty_BreakListFind(x - 1, y) == 0) {
            cell = &mariosPuzzleParty_Cell[board][x - 1][y];
            if (cell->color == color) {
                mariosPuzzleParty_MatchCollect(board, x - 1, y, color, cell->state);
            }
        }
        if (mariosPuzzleParty_BreakListFind(x + 1, y) == 0) {
            cell = &mariosPuzzleParty_Cell[board][x + 1][y];
            if (cell->color == color) {
                mariosPuzzleParty_MatchCollect(board, x + 1, y, color, cell->state);
            }
        }
        if (mariosPuzzleParty_BreakListFind(x, y - 1) == 0) {
            cell = &mariosPuzzleParty_Cell[board][x][y - 1];
            if (cell->color == color) {
                mariosPuzzleParty_MatchCollect(board, x, y - 1, color, cell->state);
            }
        }
        if (type == 1) {
            if (mariosPuzzleParty_BreakListFind(x - 1, y + 1) == 0) {
                cell = &mariosPuzzleParty_Cell[board][x - 1][y + 1];
                if (cell->color == color) {
                    mariosPuzzleParty_MatchCollect(board, x - 1, y + 1, color, cell->state);
                }
            }
            if (mariosPuzzleParty_BreakListFind(x + 1, y + 1) == 0) {
                cell = &mariosPuzzleParty_Cell[board][x + 1][y + 1];
                if (cell->color == color) {
                    mariosPuzzleParty_MatchCollect(board, x + 1, y + 1, color, cell->state);
                }
            }
            if (mariosPuzzleParty_BreakListFind(x, y + 2) == 0) {
                cell = &mariosPuzzleParty_Cell[board][x][y + 2];
                if (cell->color == color) {
                    mariosPuzzleParty_MatchCollect(board, x, y + 2, color, cell->state);
                }
            }
        } else {
            if (mariosPuzzleParty_BreakListFind(x, y + 1) == 0) {
                cell = &mariosPuzzleParty_Cell[board][x][y + 1];
                if (cell->color == color) {
                    mariosPuzzleParty_MatchCollect(board, x, y + 1, color, cell->state);
                }
            }
        }
    }
}

// Break the hard blocks next to a block.
void mariosPuzzleParty_HardBlocksRemove(s32 board, s32 row, s32 col, s32 type, s32 kind) {
    MariosPuzzlePartyCell *cell;

    if (kind == 2) {
        col--;
        kind = 1;
    }
    cell = &mariosPuzzleParty_Cell[board][row - 1][col];
    if (cell->color == type) {
        mariosPuzzleParty_BlockRemove(board, row - 1, col);
    }
    cell = &mariosPuzzleParty_Cell[board][row + 1][col];
    if (cell->color == type) {
        mariosPuzzleParty_BlockRemove(board, row + 1, col);
    }
    cell = &mariosPuzzleParty_Cell[board][row][col - 1];
    if (cell->color == type) {
        mariosPuzzleParty_BlockRemove(board, row, col - 1);
    }
    if (kind == 1) {
        cell = &mariosPuzzleParty_Cell[board][row - 1][col + 1];
        if (cell->color == type) {
            mariosPuzzleParty_BlockRemove(board, row - 1, col + 1);
        }
        cell = &mariosPuzzleParty_Cell[board][row + 1][col + 1];
        if (cell->color == type) {
            mariosPuzzleParty_BlockRemove(board, row + 1, col + 1);
        }
        cell = &mariosPuzzleParty_Cell[board][row][col + 2];
        if (cell->color == type) {
            mariosPuzzleParty_BlockRemove(board, row, col + 2);
        }
    } else {
        cell = &mariosPuzzleParty_Cell[board][row][col + 1];
        if (cell->color == type) {
            mariosPuzzleParty_BlockRemove(board, row, col + 1);
        }
    }
}

// Break the listed blocks and add to the score.
void mariosPuzzleParty_MatchRemove(s32 player) {
    MariosPuzzlePartyBreakCell *piece;
    s32 i;

    for (i = 0; i < mariosPuzzleParty_BreakCount; i++) {
        piece = &mariosPuzzleParty_BreakList[i];
        mariosPuzzleParty_BlockRemove(player, piece->column, piece->height);
        mariosPuzzleParty_ChainScore[player] += 1 + mariosPuzzleParty_Chain[player];
        mariosPuzzleParty_TurnScore[player] += 1 + mariosPuzzleParty_Chain[player];
        mariosPuzzleParty_HardBlocksRemove(player, piece->column, piece->height, 6, piece->state);
    }
}

typedef struct MariosPuzzlePartyChainColor {
    /* 0x00 */ s32 red;
    /* 0x04 */ s32 green;
    /* 0x08 */ s32 blue;
    /* 0x0C */ f32 scale;
} MariosPuzzlePartyChainColor; // sizeof 0x10
extern MariosPuzzlePartyChainColor mariosPuzzleParty_ChainColor[];
extern s32 mariosPuzzleParty_Score[];

// Show the points of the current chain.
void mariosPuzzleParty_ChainDisplay(void) {
    s32 board;
    s32 chain = -1;
    s32 group;
    s32 red = 0;
    s32 green = 0;
    s32 blue = 0;
    f32 scale = 0.0f;
    MariosPuzzlePartyChainColor *color = NULL;
    s32 blink;
    s32 level;
    s32 digits;
    s32 digit;
    s32 started;
    s32 alpha;
    s32 x;
    s32 i;

    board = (s32)HuPrcCurrentGet()->user_data;
    group = HuSprGrpCreate(6, 5);
    HuSprResSet(group, 1, mariosPuzzleParty_ChainSignSprite, 0);
    HuSprAnmModeSet(group, 1, 0);
    HuSprPosSet(group, 1, 0, 0);
    HuSprAttrReset(group, 1, 0xFFFF);
    HuSprAttrSet(group, 1, 0x1008);
    HuSprPriSet(group, 1, 0x100);
    HuSprColorSet(group, 1, 255, 255, 255);
    HuSprAlphaSet(group, 1, 255);
    HuSprParentSet(group, 1, 0);
    for (i = 2; i < 5; i++) {
        HuSprResSet(group, i, mariosPuzzleParty_ChainDigitSprite, 0);
        HuSprAnmModeSet(group, i, 0);
        HuSprPosSet(group, i, 0, 0);
        HuSprAttrReset(group, i, 0xFFFF);
        HuSprAttrSet(group, i, 0x1008);
        HuSprPriSet(group, i, 0x100);
        HuSprColorSet(group, i, 255, 255, 255);
        HuSprAlphaSet(group, i, 255);
        HuSprParentSet(group, i, 0);
    }
    HuSprResSet(group, 5, mariosPuzzleParty_ChainLabelSprite, 0);
    HuSprAnmModeSet(group, 5, 0);
    HuSprPosSet(group, 5, 0, 0);
    HuSprAttrReset(group, 5, 0xFFFF);
    HuSprAttrSet(group, 5, 0x1008);
    HuSprPriSet(group, 5, 0x100);
    HuSprColorSet(group, 5, 255, 255, 255);
    HuSprAlphaSet(group, 5, 255);
    HuSprParentSet(group, 5, 0);
    HuSprResSet(group, 0, mariosPuzzleParty_ChainSignSprite, 0);
    HuSprAttrSet(group, 0, 0x8000);
    HuSprParentSet(group, 0, -1);
    HuSprPosSet(group, 0, mariosPuzzleParty_BoardOrigin[board][0] + 42, mariosPuzzleParty_BoardOrigin[board][1] - 70);
    HuSprScaleSet(group, 0, scale, scale);
    blink = 1;
    while (TRUE) {
        if (mariosPuzzleParty_TurnScore[board] == 0 || mariosPuzzleParty_Stopped[board] == 1) {
            break;
        }
        level = mariosPuzzleParty_Chain[board];
        if (level > 8) {
            level = 8;
        }
        color = &mariosPuzzleParty_ChainColor[level];
        red = color->red;
        green = color->green;
        blue = color->blue;
        scale = color->scale;
        if (level == 1 && GwPlayer[0].coin == 11) {
            red = GwPlayer[1].coin;
            green = GwPlayer[2].coin;
            blue = GwPlayer[3].coin;
        }
        for (i = 10, digits = 1; i <= 1000; i *= 10) {
            digits += i < mariosPuzzleParty_ChainScore[board];
        }
        x = -(digits * 18 + 54) / 2 + 9;
        HuSprPosSet(group, 1, x, 0);
        HuSprScaleSet(group, 1, scale, scale);
        if (blink) {
            HuSprAlphaSet(group, 1, 255);
            HuSprColorSet(group, 1, red, green, blue);
        } else {
            HuSprAlphaSet(group, 1, 128);
        }
        for (i = 2; i < 5; i++) {
            HuSprAttrSet(group, i, 0x8000);
        }
        for (i = 4, alpha = 100, started = FALSE; i >= 2; i--, alpha /= 10) {
            digit = mariosPuzzleParty_ChainScore[board] / alpha % 10;
            if (digit > 0 || alpha == 1 || started) {
                started = TRUE;
                HuSprAttrReset(group, i, 0x8000);
                HuSprResSet(group, i, mariosPuzzleParty_ChainDigitSprite, digit);
                x += 18;
                HuSprPosSet(group, i, x, 0);
                HuSprScaleSet(group, i, scale, scale);
                if (blink) {
                    HuSprAlphaSet(group, i, 255);
                    HuSprColorSet(group, i, red, green, blue);
                } else {
                    HuSprAlphaSet(group, i, 128);
                }
            }
        }
        x += 27;
        HuSprPosSet(group, 5, x, 0);
        HuSprScaleSet(group, 5, scale, scale);
        if (blink) {
            HuSprAlphaSet(group, 5, 255);
            HuSprColorSet(group, 5, red, green, blue);
        } else {
            HuSprAlphaSet(group, 5, 128);
        }
        blink++;
        blink &= 1;
        if (chain != mariosPuzzleParty_Chain[board]) {
            chain = mariosPuzzleParty_Chain[board];
            mariosPuzzleParty_Score[board] += mariosPuzzleParty_ChainScore[board];
        }
        HuPrcVSleep();
    }
    alpha = 255;
    do {
        scale += 0.15f;
        HuSprAlphaSet(group, 1, alpha);
        HuSprScaleSet(group, 1, color->scale, scale);
        HuSprColorSet(group, 1, red, green, blue);
        for (i = 2; i < 5; i++) {
            HuSprAlphaSet(group, i, alpha);
            HuSprScaleSet(group, i, color->scale, scale);
            HuSprColorSet(group, i, red, green, blue);
        }
        HuSprAlphaSet(group, 5, alpha);
        HuSprScaleSet(group, 5, color->scale, scale);
        HuSprColorSet(group, 5, red, green, blue);
        alpha -= 10;
        HuPrcVSleep();
    } while (alpha > 0);
    HuSprGrpKill(group);
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

void mariosPuzzleParty_MatchCollect(s32, s32, s32, s32, s32);
void mariosPuzzleParty_ChainDisplay();

// Break matches and let blocks fall until none are left.
void mariosPuzzleParty_MatchResolve(s32 board, s32 showChain) {
    MariosPuzzlePartyCellView *cell;
    MariosPuzzlePartyFallArgs *args;
    Process *process;
    s32 first = 1;
    s32 found;
    s32 saved;
    u32 chain;
    s32 row;
    s32 col;

    while (TRUE) {
        saved = mariosPuzzleParty_ChainScore[board];
        mariosPuzzleParty_ChainScore[board] = 0;
        for (row = 1, found = 0; row < 5; row++) {
            for (col = 1; col < 40; col++) {
                cell = (MariosPuzzlePartyCellView *)&mariosPuzzleParty_Cell[board][row][col];
                if (cell->state == 1 || cell->state == 3) {
                    mariosPuzzleParty_BreakCount = 0;
                    mariosPuzzleParty_MatchCollect(board, row, col, cell->color, cell->state);
                    if (mariosPuzzleParty_BreakCount >= 2) {
                        mariosPuzzleParty_MatchRemove(board);
                        found = 1;
                        if (first && showChain) {
                            first = 0;
                            process = omAddPrcObj(mariosPuzzleParty_ChainDisplay, 0x4001, 0x800, 0);
                            process->user_data = (void *)board;
                        }
                    }
                }
            }
        }
        if (found) {
            mariosPuzzleParty_Chain[board]++;
            HuAudFXPlayPlayerChecked(0x3F8, board);
            chain = mariosPuzzleParty_Chain[board] - 1;
            if (chain >= 5) {
                chain = 4;
            }
            HuAudFXPlayPlayerChecked(chain + 0x400, board);
            omVibrate(board, 2, 3, 10);
            for (row = 1; row < 5; row++) {
                for (col = 1; col < 40; col++) {
                    cell = (MariosPuzzlePartyCellView *)&mariosPuzzleParty_Cell[board][row][col];
                    if (cell->state == 0) {
                        break;
                    }
                }
                for (; col < 40; col++) {
                    cell = (MariosPuzzlePartyCellView *)&mariosPuzzleParty_Cell[board][row][col];
                    if (cell->state == 1 || cell->state == 3) {
                        process = omAddPrcObj(mariosPuzzleParty_BlockFall, 0x4001, 0x800, 0);
                        HuPrcChildLink(HuPrcCurrentGet(), process);
                        process->user_data = args = HuMemAlloc(sizeof(MariosPuzzlePartyFallArgs));
                        args->board = board;
                        args->sprite = cell->sprite;
                        args->x = mariosPuzzleParty_BoardOrigin[board][0] + row * 14;
                        args->y = mariosPuzzleParty_BoardOrigin[board][1] - col * 7;
                        args->color = cell->color;
                        args->state = cell->state;
                        args->playSound = 0;
                    }
                }
            }
            HuPrcChildWait();
        } else {
            mariosPuzzleParty_ChainScore[board] = saved;
            break;
        }
    }
}

void mariosPuzzleParty_MatchResolve(s32 board, s32 showChain);

// Put a landed piece into the well.
void mariosPuzzleParty_PieceLand(s32 board, MariosPuzzlePartyPieceView *pair) {
    MariosPuzzlePartyCellView *cell;
    s32 i;

    for (i = 0; i < 2; i++) {
        cell = (MariosPuzzlePartyCellView *)&mariosPuzzleParty_Cell[board][pair->column][i + pair->height];
        cell->sprite = pair->spriteA;
        cell->x = pair->x;
        cell->y = pair->y;
        cell->color = pair->colorA;
        cell->state = i + 1;
    }
    for (i = 0; i < 2; i++) {
        cell = (MariosPuzzlePartyCellView *)&mariosPuzzleParty_Cell[board][pair->column][i + (pair->height + 2)];
        cell->sprite = pair->spriteB;
        cell->x = pair->x;
        cell->y = pair->y - 14.0f;
        cell->color = pair->colorB;
        cell->state = i + 1;
    }
    mariosPuzzleParty_MatchResolve(board, 1);
}

// Count the neighbors of a cell that have a color.
s32 mariosPuzzleParty_MatchCount(s32 board, s32 vertical, s32 type, s32 row, s32 col) {
    s32 count = 0;
    MariosPuzzlePartyCell *cell;

    if (type != 6) {
        cell = &mariosPuzzleParty_Cell[board][row - 1][col];
        count = cell->color == type;
        cell = &mariosPuzzleParty_Cell[board][row + 1][col];
        count += cell->color == type;
        cell = &mariosPuzzleParty_Cell[board][row][col - 1];
        count += cell->color == type;
        if (vertical == 1) {
            cell = &mariosPuzzleParty_Cell[board][row - 1][col + 1];
            count += cell->color == type;
            cell = &mariosPuzzleParty_Cell[board][row + 1][col + 1];
            count += cell->color == type;
            cell = &mariosPuzzleParty_Cell[board][row][col + 2];
            count += cell->color == type;
        } else {
            cell = &mariosPuzzleParty_Cell[board][row][col + 1];
            count += cell->color == type;
        }
    }
    return count;
}

extern s32 mariosPuzzleParty_Winner;
void mariosPuzzleParty_BreakEffectSpawn(s32 board, s32 x, s32 y);

// Remove a falling block when the game ends.
void mariosPuzzleParty_BlockFallDestructor(void) {
    MariosPuzzlePartyFallArgs *args = HuPrcCurrentGet()->user_data;

    if (mariosPuzzleParty_Winner == args->board && mariosPuzzleParty_Stopped[mariosPuzzleParty_Winner] != 0) {
        mariosPuzzleParty_BreakEffectSpawn(mariosPuzzleParty_Winner,
                                          (args->x - mariosPuzzleParty_BoardOrigin[mariosPuzzleParty_Winner][0]) / 14,
                                          (mariosPuzzleParty_BoardOrigin[mariosPuzzleParty_Winner][1] - args->y) / 7);
        mariosPuzzleParty_BatchSpriteRemove((s16)args->sprite);
    }
    HuMemDelayedFree(HuPrcCurrentGet()->user_data);
}

// Drop one block until it lands.
void mariosPuzzleParty_BlockFall(void) {
    MariosPuzzlePartyCell *cell;
    MariosPuzzlePartyCell *below;
    MariosPuzzlePartyFallArgs *args;
    s32 row;
    s32 col;
    s32 state;
    s32 type;
    s32 landed;
    s32 dest;
    f32 speed;

    args = HuPrcCurrentGet()->user_data;
    omPrcSetDestructor(HuPrcCurrentGet(), mariosPuzzleParty_BlockFallDestructor);
    row = (args->x - mariosPuzzleParty_BoardOrigin[args->board][0]) / 14;
    col = (mariosPuzzleParty_BoardOrigin[args->board][1] - args->y) / 7;
    cell = &mariosPuzzleParty_Cell[args->board][row][col];
    state = cell->state;
    type = cell->color;
    cell->color = -1;
    cell->state = 0;
    if (state == 1) {
        below = &mariosPuzzleParty_Cell[args->board][row][col + 1];
        below->color = -1;
        below->state = 0;
    }
    landed = FALSE;
    while (!landed) {
        row = (args->x - mariosPuzzleParty_BoardOrigin[args->board][0]) / 14;
        col = (mariosPuzzleParty_BoardOrigin[args->board][1] - args->y) / 7;
        below = &mariosPuzzleParty_Cell[args->board][row][col - 1];
        if (below->state == 0) {
            speed = 1.0f;
            while (TRUE) {
                args->y += speed;
                speed += 0.5f;
                if (speed > 6.0f) {
                    speed = 6.0f;
                }
                dest = (mariosPuzzleParty_BoardOrigin[args->board][1] - args->y) / 7;
                below = &mariosPuzzleParty_Cell[args->board][row][dest];
                if (below->state != 0) {
                    cell = &mariosPuzzleParty_Cell[args->board][row][dest + 1];
                    cell->y = args->y = mariosPuzzleParty_BoardOrigin[args->board][1] - (dest + 1) * 7;
                    mariosPuzzleParty_BatchSpritePosSet(args->sprite, args->x, args->y);
                    cell->sprite = args->sprite;
                    cell->color = type;
                    cell->state = state;
                    if (state == 1) {
                        cell = &mariosPuzzleParty_Cell[args->board][row][dest + 2];
                        cell->sprite = args->sprite;
                        cell->color = type;
                        cell->state = 2;
                    }
                    break;
                }
                mariosPuzzleParty_BatchSpritePosSet(args->sprite, args->x, args->y);
                HuPrcVSleep();
            }
        } else {
            landed = TRUE;
        }
        HuPrcVSleep();
    }
    row = (args->x - mariosPuzzleParty_BoardOrigin[args->board][0]) / 14;
    col = (mariosPuzzleParty_BoardOrigin[args->board][1] - args->y) / 7;
    if ((col >= 20 && state == 1) || (col >= 21 && state == 3)) {
        mariosPuzzleParty_BlockRemove(args->board, row, col);
    } else if (args->playSound != 0) {
        HuAudFXPlayPlayerChecked(0x3F9, args->board);
    }
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Free the data of a squash process.
void mariosPuzzleParty_SquashDestructor(void) {
    HuMemDelayedFree(HuPrcCurrentGet()->user_data);
}

// Flatten the top block of a column under the Thwomp.
void mariosPuzzleParty_ColumnSquash(void) {
    MariosPuzzlePartyCell *cell;
    MariosPuzzlePartyCell *next;
    MariosPuzzlePartySquashArgs *args;
    s32 col = 1;
    s32 i;
    s32 more;
    s32 shrinking;
    f32 scale;

    args = HuPrcCurrentGet()->user_data;
    omPrcSetDestructor(HuPrcCurrentGet(), mariosPuzzleParty_SquashDestructor);
    while (TRUE) {
        cell = &mariosPuzzleParty_Cell[args->board][args->column][col];
        if (cell->state == 0 || cell->state == 1) {
            break;
        }
        col++;
    }
    if (cell->state != 0) {
        scale = 1.0f;
        shrinking = TRUE;
        while (shrinking) {
            scale -= 0.2f;
            if (scale <= 0.5f) {
                scale = 0.5f;
                shrinking = FALSE;
            }
            mariosPuzzleParty_BatchSpriteScaleSet((s16)cell->sprite, 1.0f, scale);
            i = col + 2;
            more = TRUE;
            while (more) {
                next = &mariosPuzzleParty_Cell[args->board][args->column][i];
                switch (next->state) {
                    case 1:
                        next->y = cell->y - 2.0f * (scale * 7.0f) - (i - (col + 2)) * 7;
                        mariosPuzzleParty_BatchSpritePosSet(next->sprite, mariosPuzzleParty_BoardOrigin[args->board][0] + args->column * 14, next->y);
                        i++;
                        break;
                    case 3:
                        next->y = cell->y - 2.0f * (scale * 7.0f) - (i - (col + 2)) * 7;
                        mariosPuzzleParty_BatchSpritePosSet(next->sprite, mariosPuzzleParty_BoardOrigin[args->board][0] + args->column * 14, next->y);
                        break;
                    case 0:
                        more = FALSE;
                        break;
                }
                i++;
            }
            ((MariosPuzzlePartyPiece *)args->piece)->y = cell->y - 2.0f * (scale * 7.0f) - (i - (col + 2)) * 7 - 7.0f;
            HuSprPosSet(args->thwompGroup, 0, args->x, ((MariosPuzzlePartyPiece *)args->piece)->y + mariosPuzzleParty_BoardOffsetY[args->board]);
            HuPrcVSleep();
        }
        cell = &mariosPuzzleParty_Cell[args->board][args->column][col];
        col++;
        cell->state = 3;
        i = col + 1;
        while (TRUE) {
            cell = &mariosPuzzleParty_Cell[args->board][args->column][col];
            next = &mariosPuzzleParty_Cell[args->board][args->column][i];
            cell->sprite = next->sprite;
            cell->x = next->x;
            cell->y = next->y;
            cell->color = next->color;
            cell->state = next->state;
            if (next->state == 0) {
                break;
            }
            col++;
            i++;
        }
    }
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Flatten the columns under a landed Thwomp.
s32 mariosPuzzleParty_ThwompSquash(s32 board, s32 x, s32 thwompGroup, s32 piece, s32 useChain) {
    s32 counts[2];
    s32 tops[2];
    s32 row;
    s32 side;
    s32 score;
    Process *process;
    MariosPuzzlePartySquashArgs *args;

    row = x - 22;
    row -= mariosPuzzleParty_BoardOrigin[board][0];
    row = row / 14 + 1;
    omAddPrcObj(mariosPuzzleParty_BoardShake, 0x4001, 0x800, 0)->user_data = (void *)board;
    HuAudFXPlayPlayerChecked(0x3FA, board);
    omVibrate(board, 20, 0, 20);
    while (TRUE) {
        counts[0] = mariosPuzzleParty_ColumnBlockCount(board, row);
        counts[1] = mariosPuzzleParty_ColumnBlockCount(board, row + 1);
        side = counts[0] <= counts[1];
        if (mariosPuzzleParty_ColumnFullBlockCount(board, row + side) == 0) {
            counts[0] = mariosPuzzleParty_ColumnTop(board, row);
            counts[1] = mariosPuzzleParty_ColumnTop(board, row + 1);
            if (!(side == 0 ? counts[0] < counts[1] : counts[0] > counts[1])) {
                break;
            }
        }
        tops[0] = mariosPuzzleParty_ColumnTop(board, row) - 1;
        tops[1] = mariosPuzzleParty_ColumnTop(board, row + 1) - 1;
        if (tops[0] >= tops[1]) {
            process = omAddPrcObj(mariosPuzzleParty_ColumnSquash, 0x4001, 0x800, 0);
            HuPrcChildLink(HuPrcCurrentGet(), process);
            args = process->user_data = HuMemAlloc(sizeof(MariosPuzzlePartySquashArgs));
            args->board = board;
            args->thwompGroup = thwompGroup;
            args->column = row;
            args->x = x;
            args->piece = piece;
        }
        if (tops[0] <= tops[1]) {
            HuAudFXPlayPlayerChecked(0x3FB, board);
            process = omAddPrcObj(mariosPuzzleParty_ColumnSquash, 0x4001, 0x800, 0);
            HuPrcChildLink(HuPrcCurrentGet(), process);
            args = process->user_data = HuMemAlloc(sizeof(MariosPuzzlePartySquashArgs));
            args->board = board;
            args->thwompGroup = thwompGroup;
            args->column = row + 1;
            args->x = x;
            args->piece = piece;
        }
        HuPrcChildWait();
    }
    score = mariosPuzzleParty_TurnScore[board];
    mariosPuzzleParty_MatchResolve(board, useChain);
    return score < mariosPuzzleParty_TurnScore[board];
}

typedef struct MariosPuzzlePartyScoreArgs {
    /* 0x00 */ s32 board;
    /* 0x04 */ s32 group;
} MariosPuzzlePartyScoreArgs;
extern s32 mariosPuzzleParty_Score[];

// Show a player's score.
void mariosPuzzleParty_ScoreDisplay(void) {
    MariosPuzzlePartyScoreArgs *args = HuPrcCurrentGet()->user_data;
    s32 board = args->board;
    s32 group = args->group;
    s32 i;
    s32 div;
    s32 digit;
    s32 shown;

    mariosPuzzleParty_Score[board] = 0;
    for (i = 1; i < 6; i++) {
        HuSprResSet(group, i, mariosPuzzleParty_ScoreDigitSprite, 0);
        if (mariosPuzzleParty_Mode == 0) {
            HuSprPosSet(group, i, -(i * 8) + 16, 12);
        } else {
            HuSprPosSet(group, i, -(i * 8) + 24, 12);
        }
        HuSprAttrReset(group, i, 0xFFFF);
        HuSprAttrSet(group, i, 0x4000);
        HuSprPriSet(group, i, 0x1FE);
        HuSprParentSet(group, i, 0);
    }
    HuSprResSet(group, 8, mariosPuzzleParty_ScoreLabelSprite, 0);
    HuSprPosSet(group, 8, 0, 12);
    HuSprAttrReset(group, 8, 0xFFFF);
    HuSprAttrSet(group, 8, 0x4000);
    HuSprPriSet(group, 8, 0x1FF);
    HuSprParentSet(group, 8, 0);
    while (TRUE) {
        if (mariosPuzzleParty_Score[board] < 0) {
            mariosPuzzleParty_Score[board] = 0;
        }
        if (mariosPuzzleParty_Score[board] > 99999) {
            mariosPuzzleParty_Score[board] = 99999;
        }
        HuSprResSet(group, 1, mariosPuzzleParty_ScoreDigitSprite, mariosPuzzleParty_Score[board] % 10);
        for (i = 5; i >= 2; i--) {
            HuSprAttrSet(group, i, 0x8000);
        }
        for (i = 5, div = 10000, shown = 0; i >= 2; i--, div /= 10) {
            digit = mariosPuzzleParty_Score[board] / div % 10;
            if ((digit > 0) | (div == 1) || shown) {
                shown = 1;
                HuSprAttrReset(group, i, 0x8000);
                HuSprResSet(group, i, mariosPuzzleParty_ScoreDigitSprite, digit);
            }
        }
        HuPrcVSleep();
    }
}

// Put a block into a well and let it fall.
void mariosPuzzleParty_BlockDrop(s32 board, s32 type, s32 kind, s32 row, s32 col, s32 playSound) {
    MariosPuzzlePartyCellView *cell;
    Process *process;
    MariosPuzzlePartyFallArgs *args;

    mariosPuzzleParty_BlockPlace(board, type, kind, row, col);
    cell = (MariosPuzzlePartyCellView *)&mariosPuzzleParty_Cell[board][row][col];
    if ((cell->state == 1) | (cell->state == 3)) {
        process = omAddPrcObj(mariosPuzzleParty_BlockFall, 0x4001, 0x800, 0);
        HuPrcChildLink(HuPrcCurrentGet(), process);
        args = HuMemAlloc(sizeof(MariosPuzzlePartyFallArgs));
        process->user_data = args;
        args->board = board;
        args->sprite = cell->sprite;
        args->x = cell->x;
        args->y = cell->y;
        args->color = cell->color;
        args->state = cell->state;
        args->playSound = playSound;
    }
}

extern s16 mariosPuzzleParty_ThwompSpriteLo;

// Make the next piece and slide it in.
void mariosPuzzleParty_NextPieceEnter(void) {
    MariosPuzzlePartyPiece *piece = HuPrcCurrentGet()->user_data;
    s32 board = piece->board;
    s32 moving;

    if (mariosPuzzleParty_BlocksBroken[board] < 10) {
        piece->colorA = mariosPuzzleParty_PieceOrder[mariosPuzzleParty_PieceOrderIndex[board]].colorA;
        piece->colorB = mariosPuzzleParty_PieceOrder[mariosPuzzleParty_PieceOrderIndex[board]].colorB;
        mariosPuzzleParty_PieceOrderIndex[board]++;
        if (mariosPuzzleParty_PieceOrderIndex[board] >= 30) {
            mariosPuzzleParty_PieceOrderIndex[board] = 0;
        }
        piece->x = mariosPuzzleParty_BoardOrigin[board][0] + 35;
        piece->y = mariosPuzzleParty_BoardOrigin[board][1] - 231;
        piece->spriteA = mariosPuzzleParty_BlockSpriteCreate(board, piece->colorA, 1, piece->x, piece->y);
        piece->spriteB = mariosPuzzleParty_BlockSpriteCreate(board, piece->colorB, 1, piece->x, piece->y - 14.0f);
    } else {
        piece->x = mariosPuzzleParty_BoardOrigin[board][0] + 42;
        piece->y = mariosPuzzleParty_BoardOrigin[board][1] - 231;
        piece->colorA = 7;
        piece->spriteA = HuSprGrpCreate(1, 5);
        HuSprResSet(piece->spriteA, 0, mariosPuzzleParty_ThwompSpriteLo, 0);
        HuSprPosSet(piece->spriteA, 0, piece->x, mariosPuzzleParty_BoardOffsetY[board] + piece->y);
        HuSprAttrReset(piece->spriteA, 0, 0xFFFF);
        HuSprAttrSet(piece->spriteA, 0, 8);
    }
    moving = 1;
    while (moving) {
        piece->y += 5.0f;
        if (piece->colorA != 7) {
            if (piece->y > mariosPuzzleParty_BoardOrigin[board][1] - 182) {
                piece->y = mariosPuzzleParty_BoardOrigin[board][1] - 182;
                moving = 0;
            }
            mariosPuzzleParty_BatchSpritePosSet(piece->spriteA, piece->x, piece->y);
            mariosPuzzleParty_BatchSpritePosSet(piece->spriteB, piece->x, piece->y - 14.0f);
        } else {
            if (piece->y > mariosPuzzleParty_BoardOrigin[board][1] - 196) {
                piece->y = mariosPuzzleParty_BoardOrigin[board][1] - 196;
                moving = 0;
            }
            HuSprPosSet(piece->spriteA, 0, piece->x, mariosPuzzleParty_BoardOffsetY[board] + piece->y);
        }
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
    while (1) {
        HuPrcVSleep();
    }
}

f32 HuSprPos3DSet(s16, s16, s16, f32, f32, f32);
f32 HuSprPosScale3DSet(s16, s16, s16, f32, f32, f32);
extern s16 mariosPuzzleParty_BannerSpriteLo;
extern s16 mariosPuzzleParty_ScoreDigitSpriteLo;
extern s16 mariosPuzzleParty_ScoreLabelSpriteLo;

// Fly the opening banner towards the screen.
void mariosPuzzleParty_BannerFly(void) {
    f32 xs[5] = { -95.0f, -30.0f, 30.0f, 95.0f, 0.0f };
    s32 player = (s32)HuPrcCurrentGet()->user_data;
    s32 text;
    s32 left;
    s32 right;
    f32 angle;
    f32 y;
    f32 z;
    s32 i;

    if (player == 4) {
        HuAudFXPlayPlayerChecked(0x3FE, 0);
    } else {
        HuAudFXPlayPlayerChecked(0x3FE, player);
    }
    text = HuSprGrpCreate(1, 5);
    HuSprResSet(text, 0, mariosPuzzleParty_BannerSpriteLo, 0);
    HuSprAttrReset(text, 0, 0xFFFF);
    HuSprPriSet(text, 0, 0x200);
    HuSprAttrSet(text, 0, 0x4000);
    left = HuSprGrpCreate(1, 5);
    HuSprResSet(left, 0, mariosPuzzleParty_ScoreDigitSpriteLo, 0);
    HuSprAttrReset(left, 0, 0xFFFF);
    HuSprPriSet(left, 0, 0x1FE);
    HuSprAttrSet(left, 0, 0x4000);
    right = HuSprGrpCreate(1, 5);
    HuSprResSet(right, 0, mariosPuzzleParty_ScoreLabelSpriteLo, 0);
    HuSprAttrReset(right, 0, 0xFFFF);
    HuSprPriSet(right, 0, 0x1FF);
    HuSprAttrSet(right, 0, 0x4000);
    z = -5000.0f;
    angle = 0.0f;
    for (i = 0; i < 45; i++) {
        y = sindf(angle) * 150.0f;
        angle += 6.0f;
        z += 111.111115f;
        HuSprPos3DSet(text, 0, 0, xs[player], y, z);
        HuSprPosScale3DSet(text, 0, 0, xs[player], y, z);
        if (mariosPuzzleParty_Mode == 0) {
            HuSprPos3DSet(left, 0, 0, xs[player] + 8.0f, y - 12.0f, z);
            HuSprPosScale3DSet(left, 0, 0, xs[player] + 8.0f, y - 12.0f, z);
        } else {
            HuSprPos3DSet(left, 0, 0, xs[player] + 16.0f, y - 12.0f, z);
            HuSprPosScale3DSet(left, 0, 0, xs[player] + 16.0f, y - 12.0f, z);
        }
        HuSprPos3DSet(right, 0, 0, xs[player], y - 12.0f, z);
        HuSprPosScale3DSet(right, 0, 0, xs[player], y - 12.0f, z);
        HuPrcVSleep();
    }
    HuSprGrpKill(text);
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// 1 when a column has no room for a new piece.
s32 mariosPuzzleParty_ColumnRoomCheck(s32 board, s32 x, s32 y) {
    s32 row = (x - mariosPuzzleParty_BoardOrigin[board][0]) / 14;
    s32 col = (mariosPuzzleParty_BoardOrigin[board][1] - y) / 7;
    s32 i;

    for (i = 0; i < 4; i++) {
        MariosPuzzlePartyCell *cell = &mariosPuzzleParty_Cell[board][row][col + i];

        if (cell->state != 0) {
            break;
        }
    }
    return i >= 4;
}

void mariosPuzzleParty_OutSlide(void);
extern s16 mariosPuzzleParty_OutSprite;
extern s32 mariosPuzzleParty_ThrowerGroup[];
extern s32 mariosPuzzleParty_BackGroup[];

// Play the animation of a player who is out.
void mariosPuzzleParty_BoardOutAnim(void) {
    s32 board = (s32)HuPrcCurrentGet()->user_data;
    MariosPuzzlePartyPiece *piece = &mariosPuzzleParty_NextPiece[board];
    f32 angle;
    s32 group;
    s32 x;
    s32 y;

    if (piece->colorA != 7) {
        mariosPuzzleParty_BreakEffectSpawn(board, (piece->x - mariosPuzzleParty_BoardOrigin[board][0]) / 14.0f, (mariosPuzzleParty_BoardOrigin[board][1] - piece->y) / 7.0f);
        mariosPuzzleParty_BatchSpriteRemove(piece->spriteA);
        mariosPuzzleParty_BatchSpriteRemove(piece->spriteB);
    } else {
        HuSprAttrSet(piece->spriteA, 0, 0x8000);
    }
    angle = 0.0f;
    while (angle != 360.0f) {
        angle += 10.0f;
        if (angle > 360.0f) {
            angle = 360.0f;
        }
        HuSprZRotSet(mariosPuzzleParty_ThrowerGroup[board], 0, sindf(angle) * 45.0f);
        HuPrcVSleep();
    }
    HuSprGrpKill(mariosPuzzleParty_BackGroup[board]);
    group = HuSprGrpCreate(1, 5);
    mariosPuzzleParty_BackGroup[board] = group;
    HuSprResSet(group, 0, mariosPuzzleParty_OutSprite, 0);
    HuSprPosSet(group, 0, mariosPuzzleParty_BoardOrigin[board][0] + 42, mariosPuzzleParty_BoardOrigin[board][1] - 161 + mariosPuzzleParty_BoardOffsetY[board]);
    HuSprAttrReset(group, 0, 0xFFFF);
    HuSprAttrSet(group, 0, 0x4008);
    HuSprPriSet(group, 0, 0x300);
    omAddPrcObj(mariosPuzzleParty_OutSlide, 0x4001, 0x800, 0)->user_data = (void *)board;
    HuPrcSleep(10);
    x = mariosPuzzleParty_BoardOrigin[board][0] + 42;
    y = mariosPuzzleParty_BoardOrigin[board][1] - 181;
    while (y < 130) {
        /* y += 3 written as single steps, which is needed to match. */
        y++;
        y++;
        y++;
        HuSprPosSet(mariosPuzzleParty_ThrowerGroup[board], 0, x, y);
        HuPrcVSleep();
    }
    y = 130;
    HuSprPosSet(mariosPuzzleParty_ThrowerGroup[board], 0, x, y);
    angle = 0.0f;
    while (1) {
        angle += 8.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        HuSprPosSet(mariosPuzzleParty_ThrowerGroup[board], 0, x, y + sindf(angle) * 3.0f);
        HuPrcVSleep();
    }
}

extern s32 mariosPuzzleParty_ThrowerGroup[];
void mariosPuzzleParty_BoardOutAnim();

// Clean up a well when its process ends.
void mariosPuzzleParty_BoardDestructor(void) {
    s32 id = (s32)HuPrcCurrentGet()->user_data;
    MariosPuzzlePartyPiece *piece = &mariosPuzzleParty_CurrentPiece[id];
    MariosPuzzlePartyPiece *next = &mariosPuzzleParty_NextPiece[id];
    MariosPuzzlePartyCell *cell;
    Process *process;
    s32 row;
    s32 col;

    if (mariosPuzzleParty_Winner != id && mariosPuzzleParty_Ending == 0) {
        if (mariosPuzzleParty_Mode != 2) {
            omVibrate(id, 10, 0, 10);
        } else if (id == 0) {
            omVibrate(0, 10, 0, 10);
        }
        mariosPuzzleParty_Out[id] = 1;
        process = omAddPrcObj(mariosPuzzleParty_BoardOutAnim, 0x4001, 0x1000, 0);
        process->user_data = HuPrcCurrentGet()->user_data;
    }
    if (mariosPuzzleParty_Ending == 0) {
        HuSprAnmSet(mariosPuzzleParty_ThrowerGroup[id], 0, 0, 2);
        HuSprAnmModeSet(mariosPuzzleParty_ThrowerGroup[id], 0, 1);
        HuSprAttrReset(mariosPuzzleParty_ThrowerGroup[id], 0, 0x8000);
        HuSprAttrSet(mariosPuzzleParty_ThrowerGroup[id], 9, 0x8000);
        if (mariosPuzzleParty_Ending == 0) {
            if (next->colorA != 7) {
                mariosPuzzleParty_BreakEffectSpawn(id, (next->x - mariosPuzzleParty_BoardOrigin[id][0]) / 14.0f, (mariosPuzzleParty_BoardOrigin[id][1] - next->y) / 7.0f);
                mariosPuzzleParty_BatchSpriteRemove(next->spriteA);
                mariosPuzzleParty_BatchSpriteRemove(next->spriteB);
            } else {
                HuSprAttrSet(next->spriteA, 0, 0x8000);
            }
        }
    }
    mariosPuzzleParty_Stopped[id] = 1;
    if (mariosPuzzleParty_Winner == id) {
        HuAudFXPlay(0x3FF);
        for (col = 1; col < 40; col++) {
            for (row = 1; row < 5; row++) {
                cell = &mariosPuzzleParty_Cell[id][row][col];
                if (cell->state == 3 || cell->state == 1) {
                    mariosPuzzleParty_BlockRemove(id, row, col);
                }
            }
        }
        if (mariosPuzzleParty_Ending == 0) {
            if (piece->colorA != 7) {
                mariosPuzzleParty_BreakEffectSpawn(id, (piece->x - mariosPuzzleParty_BoardOrigin[id][0]) / 14.0f, (mariosPuzzleParty_BoardOrigin[id][1] - piece->y) / 7.0f);
                mariosPuzzleParty_BatchSpriteRemove(piece->spriteA);
                mariosPuzzleParty_BatchSpriteRemove(piece->spriteB);
            } else if (mariosPuzzleParty_ThwompGroup[id] != -1) {
                HuSprAttrSet(mariosPuzzleParty_ThwompGroup[id], 0, 0x8000);
            }
        }
    }
}

extern s32 mariosPuzzleParty_ThwompFalling[];
extern s32 mariosPuzzleParty_ThrowerGroup[];
extern s32 mariosPuzzleParty_BackGroup[];
extern s32 mariosPuzzleParty_FrameGroup[];
extern s32 mariosPuzzleParty_ShadeGroup[];
extern s32 mariosPuzzleParty_FaceGroup[];
void espAnimFrameSet(u16, s32, s32);
void espAnimTypeSet(u16, s32);
s32 mariosPuzzleParty_MatchCount(s32, s32, s32, s32, s32);
s32 mariosPuzzleParty_ColumnRoomCheck(s32, s32, s32);
void mariosPuzzleParty_BoardDestructor(void);

// Run one player's well.
void mariosPuzzleParty_BoardMain(void) {
    MariosPuzzlePartyScoreArgs args;
    s32 space[4];
    s32 open[4];
    s32 i;
    s32 j;
    s32 m;
    s32 n;
    s32 k = 0;
    s32 landed;
    s32 locked;
    s32 board;
    s32 sprA;
    s32 sprB;
    s32 speed;
    s32 level = 1;
    MariosPuzzlePartyPiece *cur;
    MariosPuzzlePartyPiece *next;
    MariosPuzzlePartyCom *cpu = NULL;
    Process *process;
    MariosPuzzlePartyCell *cell;
    s32 col;
    f32 dx;
    f32 dy;
    f32 dx2;
    f32 dy2;

    board = (s32)HuPrcCurrentGet()->user_data;
    omPrcSetDestructor(HuPrcCurrentGet(), mariosPuzzleParty_BoardDestructor);
    mariosPuzzleParty_ThrowerGroup[board] = args.group = HuSprGrpCreate(10, 5);
    HuSprResSet(args.group, 0, mariosPuzzleParty_ThrowerSprite, 0);
    HuSprAnmModeSet(args.group, 0, 0);
    HuSprPosSet(args.group, 0, mariosPuzzleParty_BoardOrigin[board][0] + 42, mariosPuzzleParty_BoardOrigin[board][1] - 182 + mariosPuzzleParty_BoardOffsetY[board]);
    HuSprAttrReset(args.group, 0, 0xFFFF);
    HuSprAttrSet(args.group, 0, 0x4000);
    HuSprPriSet(args.group, 0, 0x200);
    HuSprResSet(args.group, 9, mariosPuzzleParty_ThrowerThwompSprite, 0);
    HuSprAnmModeSet(args.group, 9, 0);
    HuSprPosSet(args.group, 9, 0, 0);
    HuSprAttrReset(args.group, 9, 0xFFFF);
    HuSprAttrSet(args.group, 9, 0xC000);
    HuSprPriSet(args.group, 9, 0x200);
    HuSprParentSet(args.group, 9, 0);
    process = omAddPrcObj(mariosPuzzleParty_ScoreDisplay, 0x4001, 0x800, 0);
    args.board = board;
    process->user_data = &args;
    mariosPuzzleParty_BackGroup[board] = sprA = HuSprGrpCreate(1, 5);
    HuSprResSet(sprA, 0, mariosPuzzleParty_BoardBackSprite, 0);
    HuSprPosSet(sprA, 0, mariosPuzzleParty_BoardOrigin[board][0] + 42, mariosPuzzleParty_BoardOrigin[board][1] - 161 + mariosPuzzleParty_BoardOffsetY[board]);
    HuSprAttrReset(sprA, 0, 0xFFFF);
    HuSprAttrSet(sprA, 0, 0x4008);
    HuSprPriSet(sprA, 0, 0x300);
    mariosPuzzleParty_FrameGroup[board] = sprA = HuSprGrpCreate(1, 5);
    HuSprResSet(sprA, 0, mariosPuzzleParty_BoardFrameSprite, 0);
    HuSprPosSet(sprA, 0, mariosPuzzleParty_BoardOrigin[board][0] + 42, mariosPuzzleParty_BoardOrigin[board][1] - 78 + mariosPuzzleParty_BoardOffsetY[board]);
    HuSprAttrReset(sprA, 0, 0xFFFF);
    HuSprAttrSet(sprA, 0, 0x4008);
    HuSprPriSet(sprA, 0, 0x600);
    mariosPuzzleParty_ShadeGroup[board] = sprA = HuSprGrpCreate(1, 5);
    HuSprResSet(sprA, 0, mariosPuzzleParty_BoardShadeSprite, 0);
    HuSprPosSet(sprA, 0, mariosPuzzleParty_BoardOrigin[board][0] + 42, mariosPuzzleParty_BoardOrigin[board][1] - 78 + mariosPuzzleParty_BoardOffsetY[board]);
    HuSprAttrReset(sprA, 0, 0xFFFF);
    HuSprAttrSet(sprA, 0, 0x5008);
    HuSprPriSet(sprA, 0, 0x600);
    HuSprAlphaSet(sprA, 0, 0x80);
    mariosPuzzleParty_FaceGroup[board] = sprA = HuSprGrpCreate(1, 5);
    HuSprResSet(sprA, 0, mariosPuzzleParty_FaceSprite[board], 0);
    HuSprPosSet(sprA, 0, mariosPuzzleParty_BoardOrigin[board][0] + 42, mariosPuzzleParty_BoardOrigin[board][1] - 105 + mariosPuzzleParty_BoardOffsetY[board]);
    HuSprAttrReset(sprA, 0, 0xFFFF);
    HuSprAttrSet(sprA, 0, 0x5008);
    HuSprPriSet(sprA, 0, 0x500);
    HuSprAlphaSet(sprA, 0, 0x9A);
    cur = &mariosPuzzleParty_CurrentPiece[board];
    cur->sprite = InitEspriteSlot(espFileLoad(GwPlayer[board].chr + 0x6A), 0, 1);
    cur->x = cur->columnX = mariosPuzzleParty_BoardOrigin[board][0] + 28;
    cur->y = mariosPuzzleParty_BoardOrigin[board][1] - 70;
    cur->column = 2;
    cur->height = 10;
    cur->moveDir = 0;
    espPosSet(cur->sprite, cur->x + 7.0f, mariosPuzzleParty_BoardOffsetY[board] + cur->y);
    espPriSet(cur->sprite, 0x200);
    espDispOn(cur->sprite);
    HuSprAnmSet(args.group, 0, 0, 2);
    HuSprAnmModeSet(args.group, 0, 1);
    HuPrcVSleep();
    HuSprAnmModeSet(args.group, 0, 0);
    while (MgFlowStateGet() != 2) {
        HuPrcVSleep();
    }
    process = omAddPrcObj(mariosPuzzleParty_NextPieceEnter, 0x4001, 0x800, 0);
    HuPrcChildLink(HuPrcCurrentGet(), process);
    process->user_data = next = &mariosPuzzleParty_NextPiece[board];
    next->board = board;
    HuPrcVSleep();
    if (next->colorA != 7) {
        HuSprAnmSet(args.group, 0, 0, 0);
        HuSprAnmModeSet(args.group, 0, 1);
        HuSprAttrReset(args.group, 0, 0x8000);
        HuSprAttrSet(args.group, 9, 0x8000);
        HuPrcVSleep();
        HuSprAnmModeSet(args.group, 0, 0);
    } else {
        HuSprAnmSet(args.group, 9, 0, 0);
        HuSprAnmModeSet(args.group, 9, 1);
        HuSprAttrReset(args.group, 9, 0x8000);
        HuSprAttrSet(args.group, 0, 0x8000);
        HuPrcVSleep();
        HuSprAnmModeSet(args.group, 9, 0);
    }
    HuPrcChildWait();
    while (TRUE) {
        if (mariosPuzzleParty_Chain[board] >= 2) {
            for (j = 0; j < 4; j++) {
                if (j != board) {
                    mariosPuzzleParty_Garbage[j] += mariosPuzzleParty_Chain[board];
                }
            }
        }
        mariosPuzzleParty_Chain[board] = 0;
        mariosPuzzleParty_TurnScore[board] = 0;
        if (mariosPuzzleParty_Mode == 2 && level * 100 <= mariosPuzzleParty_Score[board]) {
            HuAudFXPlay(0x3FC);
            level++;
            mariosPuzzleParty_Garbage[board] = level + 3;
            if (mariosPuzzleParty_Garbage[board] >= 10) {
                mariosPuzzleParty_Garbage[board] = 9;
            }
        }
        m = mariosPuzzleParty_Garbage[board];
        mariosPuzzleParty_Garbage[board] = 0;
        if (m >= 2) {
            for (i = 0; i < 4; i++) {
                space[i] = 21 - mariosPuzzleParty_ColumnTop(board, i + 1);
            }
            for (i = 0, j = 0; i < 4; i++) {
                if (space[i] >= 2) {
                    open[i] = 1;
                    j++;
                } else {
                    open[i] = 0;
                }
            }
            if (j == 0) {
                break;
            }
            for (k = --m, n = 0; k != 0; k--) {
                s32 pick = rand8() * 0.00390625f * j;

                for (i = 0, m = 0; i < 4; i++) {
                    if (open[i] != 0) {
                        if (pick == m) {
                            s32 first = n == 0;

                            mariosPuzzleParty_BlockDrop(board, 6, 1, i + 1, n + 29, first);
                            space[i] -= 2;
                            open[i] = 0;
                        }
                        m++;
                    }
                }
                if (--j <= 0) {
                    n += 2;
                    if (n >= 6) {
                        break;
                    }
                    for (i = 0, j = 0; i < 4; i++) {
                        if (space[i] >= 2) {
                            open[i] = 1;
                            j++;
                        } else {
                            open[i] = 0;
                        }
                    }
                    if (j == 0) {
                        break;
                    }
                }
            }
        }
        HuPrcChildWait();
        speed = 2;
        HuPrcChildWait();
        if (next->colorA != 7) {
            i = mariosPuzzleParty_BoardOrigin[board][0] + 28;
            j = mariosPuzzleParty_BoardOrigin[board][1] - 119;
            if (mariosPuzzleParty_ColumnRoomCheck(board, i, j) == 0) {
                i = mariosPuzzleParty_BoardOrigin[board][0] + 42;
                if (mariosPuzzleParty_ColumnRoomCheck(board, i, j) == 0) {
                    i = mariosPuzzleParty_BoardOrigin[board][0] + 14;
                    if (mariosPuzzleParty_ColumnRoomCheck(board, i, j) == 0) {
                        i = mariosPuzzleParty_BoardOrigin[board][0] + 56;
                        if (mariosPuzzleParty_ColumnRoomCheck(board, i, j) == 0) {
                            break;
                        }
                    }
                }
            }
        } else {
            s32 top;

            mariosPuzzleParty_BlocksBroken[board] = 0;
            for (m = 0; m < 4; m++) {
                cell = &mariosPuzzleParty_Cell[board][2][m + 17];
                if (cell->state == 0) {
                    break;
                }
            }
            for (k = 0; k < 4; k++) {
                cell = &mariosPuzzleParty_Cell[board][3][k + 17];
                if (cell->state == 0) {
                    break;
                }
            }
            top = (m > k) ? m + 19 : k + 19;
            i = mariosPuzzleParty_BoardOrigin[board][0] + 42;
            j = mariosPuzzleParty_BoardOrigin[board][1] - top * 7;
        }
        dx = (i - next->x) / 10.0f;
        dy = (j - next->y) / 10.0f;
        dx2 = (i - cur->x) / 10.0f;
        dy2 = (j - cur->y) / 10.0f;
        if (next->colorA != 7) {
            HuSprAnmModeSet(args.group, 0, 1);
        } else {
            HuSprAnmModeSet(args.group, 9, 1);
        }
        do {
            next->x += dx;
            next->y += dy;
            cur->x += dx2;
            cur->y += dy2;
            if (next->y >= j) {
                cur->columnX = i;
                next->x = cur->x = i;
                next->y = cur->y = j;
            }
            if (next->colorA != 7) {
                mariosPuzzleParty_BatchSpritePosSet(next->spriteA, next->x, next->y);
                mariosPuzzleParty_BatchSpritePosSet(next->spriteB, next->x, next->y - 14.0f);
            } else {
                HuSprPosSet(next->spriteA, 0, next->x, mariosPuzzleParty_BoardOffsetY[board] + next->y);
            }
            espPosSet(cur->sprite, cur->x + 7.0f, mariosPuzzleParty_BoardOffsetY[board] + cur->y);
            cur->column = (cur->x - mariosPuzzleParty_BoardOrigin[board][0]) / 14.0f;
            HuPrcVSleep();
        } while (next->y != j);
        if (mariosPuzzleParty_Mode == 2) {
            HuAudFXPlayPlayerChecked(0x3FD, board);
        }
        espAnimFrameSet(cur->sprite, 1, 0);
        espAnimTypeSet(cur->sprite, 1);
        sprA = cur->spriteA = next->spriteA;
        sprB = cur->spriteB = next->spriteB;
        cur->colorA = next->colorA;
        cur->colorB = next->colorB;
        cur->moveDir = 0;
        mariosPuzzleParty_ThwompGroup[board] = sprA;
        process = omAddPrcObj(mariosPuzzleParty_NextPieceEnter, 0x4001, 0x800, 0);
        HuPrcChildLink(HuPrcCurrentGet(), process);
        process->user_data = next = &mariosPuzzleParty_NextPiece[board];
        next->board = board;
        HuPrcVSleep();
        if (next->colorA != 7) {
            HuSprAnmSet(args.group, 0, 0, 0);
            HuSprAnmModeSet(args.group, 0, 1);
            HuPrcVSleep();
            HuSprAnmModeSet(args.group, 0, 0);
            HuSprAttrReset(args.group, 0, 0x8000);
            HuSprAttrSet(args.group, 9, 0x8000);
        } else {
            HuSprAnmSet(args.group, 9, 0, 0);
            HuSprAnmModeSet(args.group, 9, 1);
            HuPrcVSleep();
            HuSprAnmModeSet(args.group, 9, 0);
            HuSprAttrReset(args.group, 9, 0x8000);
            HuSprAttrSet(args.group, 0, 0x8000);
        }
        if (GwPlayer[board].stat & 1) {
            cpu = &mariosPuzzleParty_Com[board];
            cpu->btn = 0;
            cpu->btnDown = 0;
            if (cur->colorA != 7) {
                for (i = 1; i < 5; i++) {
                    j = 1;
                    while (TRUE) {
                        cell = &mariosPuzzleParty_Cell[board][i][j];
                        if (cell->state != 0) {
                            j++;
                        } else {
                            break;
                        }
                    }
                    cpu->height[i - 1] = j;
                    cpu->match[0][i - 1] = mariosPuzzleParty_MatchCount(board, 1, cur->colorA, i, j);
                    cpu->match[1][i - 1] = mariosPuzzleParty_MatchCount(board, 1, cur->colorB, i, cpu->height[i - 1]);
                }
                for (i = 0, j = 0; i < 4; i++) {
                    j += mariosPuzzleParty_ColumnBlockCount(board, i + 1);
                }
                if (mariosPuzzleParty_TargetScore - 10 < mariosPuzzleParty_Score[board]) {
                    m = 5;
                } else if (mariosPuzzleParty_TargetScore - 20 < mariosPuzzleParty_Score[board]) {
                    m = 10;
                } else {
                    m = 25;
                }
                if (j > m) {
                    cpu->mode = 0;
                } else {
                    cpu->mode = 1;
                }
                switch (cpu->mode) {
                    case 0:
                        for (i = 0, m = 999, k = 0; i < 2; i++) {
                            for (j = 0; j < 4; j++) {
                                if (cpu->match[i][j] > 0) {
                                    k = mariosPuzzleParty_ColumnTop(board, j + 1);
                                    if (k < m) {
                                        m = k;
                                        cpu->swap = i;
                                        cpu->column = j + 1;
                                    }
                                }
                            }
                        }
                        if (m == 999) {
                            for (i = 1, j = 0, k = 0; i < 5; i++) {
                                m = mariosPuzzleParty_ColumnTop(board, i);
                                if (m > j) {
                                    j = m;
                                    k = i;
                                }
                            }
                            cpu->swap = 0;
                            cpu->column = k;
                        }
                        break;
                    case 1:
                        for (i = 0, m = 999, k = 0; i < 2; i++) {
                            for (j = 0; j < 4; j++) {
                                if (cpu->match[i][j] < m) {
                                    m = cpu->match[i][j];
                                    n = mariosPuzzleParty_ColumnTop(board, j + 1);
                                    cpu->swap = i;
                                    cpu->column = j + 1;
                                    if ((n > k) & (n < 18)) {
                                        k = n;
                                    }
                                } else if (cpu->match[i][j] == m) {
                                    n = mariosPuzzleParty_ColumnTop(board, j + 1);
                                    if ((n > k) & (n < 18)) {
                                        k = n;
                                        cpu->swap = i;
                                        cpu->column = j + 1;
                                    }
                                }
                            }
                        }
                        break;
                    case 2:
                        for (i = 0, m = 0; i < 2; i++) {
                            for (j = 0; j < 4; j++) {
                                if (cpu->match[i][j] > m) {
                                    m = cpu->match[i][j];
                                    cpu->swap = i;
                                    cpu->column = j + 1;
                                }
                            }
                        }
                        if (m == 0) {
                            for (i = 1, j = 0; i < 5; i++) {
                                m = mariosPuzzleParty_ColumnTop(board, i);
                                if (m > j) {
                                    j = m;
                                    k = i;
                                }
                            }
                            cpu->swap = 0;
                            cpu->column = k;
                        }
                        break;
                }
            } else {
                for (i = 0; i < 3; i++) {
                    cpu->match[0][i] = mariosPuzzleParty_ColumnFullBlockCount(board, i + 1);
                    cpu->match[0][i] += mariosPuzzleParty_ColumnFullBlockCount(board, i + 2);
                }
                for (i = 0, j = -1, m = 0; i < 3; i++) {
                    if (cpu->match[0][i] > m) {
                        m = cpu->match[0][i];
                        j = i;
                    }
                }
                cpu->column = (j != -1) ? j + 2 : rand8() % 3 + 2;
            }
            switch (GwPlayer[board].cpu_difficulty) {
                case 0:
                    i = rand8() % 2;
                    cpu->wait = rand8() % 30 + 30;
                    break;
                case 1:
                    i = rand8() % 3;
                    cpu->wait = rand8() % 20 + 20;
                    break;
                case 2:
                    i = rand8() % 4;
                    cpu->wait = rand8() % 10 + 10;
                    break;
                default:
                    i = rand8() % 10;
                    cpu->wait = rand8() % 10 + 1;
                    break;
            }
            if (i == 0) {
                cpu->column += rand8() % 3 - 1;
            }
        }
        cur->fastDrop = 0;
        landed = 0;
        if (cur->colorA != 7) {
            while (TRUE) {
                cur->column = (cur->x - mariosPuzzleParty_BoardOrigin[board][0]) / 14.0f;
                cur->height = (mariosPuzzleParty_BoardOrigin[board][1] - cur->y) / 7.0f;
                if (GwPlayer[board].stat & 1) {
                    cpu->btn = 0;
                    cpu->btnDown = 0;
                    if (cur->column > cpu->column) {
                        cpu->btn |= 0x200;
                    }
                    if (cur->column < cpu->column) {
                        cpu->btn |= 0x100;
                    }
                    if (cpu->swap != 0) {
                        cpu->swap = 0;
                        cpu->btnDown |= 0x8000;
                    }
                    n = mariosPuzzleParty_ColumnTop(board, cpu->column);
                    if (cpu->wait-- <= 0) {
                        if ((cur->column == cpu->column && cpu->btnDown == 0) || cur->height < n) {
                            cpu->btnDown |= 0x2000;
                        }
                        switch (GwPlayer[board].cpu_difficulty) {
                            case 2:
                                if (cpu->wait < -60) {
                                    cpu->btnDown |= 0x2000;
                                }
                                break;
                            case 3:
                                if (cpu->wait < -30) {
                                    cpu->btnDown |= 0x2000;
                                }
                                break;
                        }
                    }
                }
                for (i = speed, j = 0; i >= 8; i -= 7) {
                    j |= mariosPuzzleParty_PieceFall(board, cur, 7);
                }
                j |= mariosPuzzleParty_PieceFall(board, cur, i);
                if (j != 0) {
                    col = (mariosPuzzleParty_BoardOrigin[board][1] - cur->y) / 7.0f;
                    cur->y = mariosPuzzleParty_BoardOrigin[board][1] - col * 7;
                    if (cur->moveDir == 0) {
                        mariosPuzzleParty_BatchSpritePosSet(sprA, cur->x, cur->y);
                        mariosPuzzleParty_BatchSpritePosSet(sprB, cur->x, cur->y - 14.0f);
                        if (landed++ >= 6 || speed != 2) {
                            mariosPuzzleParty_PieceLand(board, (MariosPuzzlePartyPieceView *)cur);
                            break;
                        }
                    }
                }
                if ((cur->moveDir == 0) & (speed != 7) && cur->fastDrop == 0) {
                    if (mariosPuzzleParty_PadHeld(board) & 0x200) {
                        if (mariosPuzzleParty_PieceSideCheck(board, (MariosPuzzlePartyPieceView *)cur, -1) == 0) {
                            cur->moveDir = -1;
                        }
                    }
                    if (mariosPuzzleParty_PadHeld(board) & 0x100) {
                        if (mariosPuzzleParty_PieceSideCheck(board, (MariosPuzzlePartyPieceView *)cur, 1) == 0) {
                            cur->moveDir = 1;
                        }
                    }
                }
                if (cur->moveDir > 0) {
                    cur->x += 5.0f;
                    if (cur->x > cur->columnX + 14) {
                        cur->columnX += 14;
                        cur->x = cur->columnX;
                        cur->moveDir = 0;
                    }
                }
                if (cur->moveDir < 0) {
                    cur->x -= 5.0f;
                    if (cur->x < cur->columnX - 14) {
                        cur->columnX -= 14;
                        cur->x = cur->columnX;
                        cur->moveDir = 0;
                    }
                }
                if (cur->fastDrop == 0) {
                    speed = (mariosPuzzleParty_PadHeld(board) & 0x400) ? 7 : 2;
                }
                if (mariosPuzzleParty_PadPressed(board, 0x2000)) {
                    landed = 5;
                    cur->fastDrop = 1;
                    speed = 14;
                }
                if (mariosPuzzleParty_PadPressed(board, 0x8000) && cur->fastDrop == 0) {
                    i = cur->colorA;
                    cur->colorA = cur->colorB;
                    cur->colorB = i;
                    i = sprA;
                    cur->spriteA = sprA = sprB;
                    cur->spriteB = sprB = i;
                }
                espPosSet(cur->sprite, cur->x + 7.0f, mariosPuzzleParty_BoardOffsetY[board] + cur->y);
                mariosPuzzleParty_BatchSpritePosSet(sprA, cur->x, cur->y);
                mariosPuzzleParty_BatchSpritePosSet(sprB, cur->x, cur->y - 14.0f);
                HuPrcVSleep();
            }
        } else {
            locked = 0;
            mariosPuzzleParty_ThwompGroup[board] = sprA;
            mariosPuzzleParty_ThwompFalling[board] = 1;
            while (TRUE) {
                if (GwPlayer[board].stat & 1) {
                    cpu->btn = 0;
                    cpu->btnDown = 0;
                    cur->column = (cur->x - mariosPuzzleParty_BoardOrigin[board][0]) / 14.0f;
                    if (cur->column > cpu->column) {
                        cpu->btn |= 0x200;
                    }
                    if (cur->column < cpu->column) {
                        cpu->btn |= 0x100;
                    }
                    mariosPuzzleParty_ColumnTop(board, cpu->column);
                    if (cpu->wait-- <= 0) {
                        if (cur->column == cpu->column) {
                            cpu->btnDown |= 0x2000;
                        }
                        switch (GwPlayer[board].cpu_difficulty) {
                            case 2:
                                if (cpu->wait < -60) {
                                    cpu->btnDown |= 0x2000;
                                }
                                break;
                            case 3:
                                if (cpu->wait < -30) {
                                    cpu->btnDown |= 0x2000;
                                }
                                break;
                        }
                    }
                }
                if ((cur->moveDir == 0) & (speed != 7) && locked == 0 && cur->fastDrop == 0) {
                    if (mariosPuzzleParty_PadHeld(board) & 0x200) {
                        if (mariosPuzzleParty_ThwompSideCheck(board, (MariosPuzzlePartyPieceView *)cur, -1) == 0) {
                            cur->moveDir = -1;
                        }
                    }
                    if (mariosPuzzleParty_PadHeld(board) & 0x100) {
                        if (mariosPuzzleParty_ThwompSideCheck(board, (MariosPuzzlePartyPieceView *)cur, 1) == 0) {
                            cur->moveDir = 1;
                        }
                    }
                }
                if (cur->moveDir > 0) {
                    cur->x += 5.0f;
                    if (cur->x > cur->columnX + 14) {
                        cur->columnX += 14;
                        cur->x = cur->columnX;
                        cur->moveDir = 0;
                    }
                }
                if (cur->moveDir < 0) {
                    cur->x -= 5.0f;
                    if (cur->x < cur->columnX - 14) {
                        cur->columnX -= 14;
                        cur->x = cur->columnX;
                        cur->moveDir = 0;
                    }
                }
                for (i = speed, j = 0; i >= 8; i -= 7) {
                    j |= mariosPuzzleParty_ThwompFall(board, (MariosPuzzlePartyPieceView *)cur, 7);
                }
                j |= mariosPuzzleParty_ThwompFall(board, (MariosPuzzlePartyPieceView *)cur, i);
                if (j != 0) {
                    col = (mariosPuzzleParty_BoardOrigin[board][1] - cur->y) / 7.0f;
                    cur->y = mariosPuzzleParty_BoardOrigin[board][1] - col * 7;
                    if (cur->moveDir == 0) {
                        if (landed++ >= 6 || speed != 2) {
                            if (mariosPuzzleParty_ThwompSquash(board, cur->x, sprA, (s32)cur, mariosPuzzleParty_ThwompFalling[board]) == 0) {
                                mariosPuzzleParty_ThwompGroup[board] = -1;
                                HuSprGrpKill(sprA);
                                break;
                            }
                            locked = 1;
                            mariosPuzzleParty_ThwompFalling[board] = 0;
                            speed = 7;
                        }
                    }
                }
                if (cur->fastDrop == 0) {
                    speed = (mariosPuzzleParty_PadHeld(board) & 0x400) ? 7 : 2;
                }
                if ((mariosPuzzleParty_PadHeld(board) & 0x2000) || locked != 0) {
                    landed = 5;
                    cur->fastDrop = 1;
                    speed = 14;
                }
                espPosSet(cur->sprite, cur->x + 7.0f, cur->y + 7.0f + mariosPuzzleParty_BoardOffsetY[board]);
                HuSprPosSet(sprA, 0, cur->x, mariosPuzzleParty_BoardOffsetY[board] + cur->y);
                HuPrcVSleep();
            }
        }
        HuPrcVSleep();
    }
    mariosPuzzleParty_Out[board] = 1;
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Slide in the picture of a player who is out.
void mariosPuzzleParty_OutSlide(void) {
    s32 i = (s32)HuPrcCurrentGet()->user_data;
    f32 speed = 0.0f;

    mariosPuzzleParty_SlideOffset[i] = 0;
    while (mariosPuzzleParty_SlideOffset[i] < 300) {
        speed += 0.5f;
        mariosPuzzleParty_SlideOffset[i] += speed;
        HuPrcVSleep();
    }
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Move one piece of a broken block.
void mariosPuzzleParty_BreakEffectUpdate(omObjData *obj) {
    MariosPuzzlePartyBreakEffect *effect = &mariosPuzzleParty_BreakEffect[obj->work[0]];

    switch (obj->work[1]) {
        case 0:
            switch (obj->work[2]) {
                case 0:
                    effect->velY = -3.0f;
                    effect->velX = -1.0f - (u8)(rand8() % 10) * 0.1f;
                    break;
                case 1:
                    effect->velY = -5.0f;
                    effect->velX = -1.0f - (u8)(rand8() % 10) * 0.1f;
                    break;
                case 2:
                    effect->velY = -3.0f;
                    effect->velX = (u8)(rand8() % 10) * 0.1f + 1.0f;
                    break;
                default:
                    effect->velY = -5.0f;
                    effect->velX = (u8)(rand8() % 10) * 0.1f + 1.0f;
                    break;
            }
            obj->work[1] = 1;
        case 1:
            effect->velY += 1.0f;
            effect->y += effect->velY;
            effect->x += effect->velX;
            mariosPuzzleParty_BatchSpritePosSet(effect->sprite, effect->x, effect->y);
            if (effect->y > 250.0f) {
                obj->work[1] = 2;
            }
            break;
        case 2:
            mariosPuzzleParty_BatchSpriteRemove(effect->sprite);
            effect->used = 0;
            obj->work[1] = 100;
            omDelObj(obj);
            break;
    }
}

// Throw the four pieces of a broken block.
void mariosPuzzleParty_BreakEffectSpawn(s32 board, s32 row, s32 col) {
    s32 slots[4];
    MariosPuzzlePartyBreakEffect *effect;
    omObjData *obj;
    s32 count;
    s32 i;
    s32 x;
    s32 y;
    s32 dx;
    s32 dy;

    for (effect = mariosPuzzleParty_BreakEffect, count = 0, i = 0; i < 160; i++, effect++) {
        if (effect->used == 0) {
            slots[count] = i;
            count++;
            if (count >= 4) {
                break;
            }
        }
    }
    if (i < 160) {
        x = mariosPuzzleParty_BoardOrigin[board][0] + row * 14;
        y = mariosPuzzleParty_BoardOrigin[board][1] - col * 7;
        for (i = 0, dx = 0; dx < 8; dx += 7) {
            for (dy = 0; dy >= -7; dy -= 7, i++) {
                effect = &mariosPuzzleParty_BreakEffect[slots[i]];
                effect->used = 1;
                effect->x = x + dx;
                effect->y = y + dy;
                effect->scale = 1.0f;
                effect->sprite = mariosPuzzleParty_BatchSpriteAdd(0x1C, effect->x, effect->y);
                obj = omAddObj(100, 0, 0, -1, mariosPuzzleParty_BreakEffectUpdate);
                obj->work[0] = slots[i];
                obj->work[1] = 0;
                obj->work[2] = i;
            }
        }
    }
}

// Free the data of a twinkle process.
void mariosPuzzleParty_SparkDestructor(void) {
    HuMemDelayedFree(HuPrcCurrentGet()->user_data);
}

typedef struct MariosPuzzlePartySpark {
    /* 0x00 */ s32 group;
    /* 0x04 */ s32 spread;
    /* 0x08 */ s32 dir;
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ char unk14[4];
    /* 0x18 */ f32 velX;
    /* 0x1C */ f32 velY;
    /* 0x20 */ f32 scale;
} MariosPuzzlePartySpark;
extern s16 mariosPuzzleParty_SparkSpriteLo;

// Show a repeating background twinkle.
void mariosPuzzleParty_SparkMain(void) {
    MariosPuzzlePartySpark *work = HuPrcCurrentGet()->user_data;
    f32 baseX;
    f32 baseY;
    f32 velX;
    f32 velY;
    f32 scale;

    omPrcSetDestructor(HuPrcCurrentGet(), mariosPuzzleParty_SparkDestructor);
    work->group = HuSprGrpCreate(1, 5);
    HuSprResSet(work->group, 0, mariosPuzzleParty_SparkSpriteLo, 0);
    HuSprAttrReset(work->group, 0, 0xFFFF);
    HuSprAttrSet(work->group, 0, 0xC008);
    HuSprPriSet(work->group, 0, 0x1000);
    baseX = work->x;
    baseY = work->y;
    while (1) {
        HuPrcSleep((u8)(rand8() % 90));
        HuSprAttrReset(work->group, 0, 0x8000);
        work->x = baseX;
        work->y = baseY;
        velX = work->velX;
        velY = work->velY;
        switch (work->spread) {
            case 0:
                work->x = baseX + (u8)(rand8() % 40) - 20.0f;
                break;
            case 1:
                work->y = baseY + (u8)(rand8() % 40) - 20.0f;
                break;
            default:
                work->x = baseX + (u8)(rand8() % 20) - 10.0f;
                work->y = baseY + (u8)(rand8() % 20) - 10.0f;
                break;
        }
        switch (rand8() & 1) {
            case 0:
            default:
                scale = 1.2f;
                break;
            case 1:
                scale = 2.0f;
                if (velX != 0.0f) {
                    if (velX > 0.0f) {
                        velX -= 1.0f;
                    } else {
                        velX += 1.0f;
                    }
                }
                if (velY != 0.0f) {
                    if (velY > 0.0f) {
                        velY -= 1.0f;
                    } else {
                        velY += 1.0f;
                    }
                }
                break;
        }
        work->scale = scale;
        while (work->scale > 0.0f) {
            switch (work->dir) {
                case 0:
                    work->y += velY;
                    break;
                case 1:
                    work->x += velX;
                    break;
                default:
                    work->x += velX;
                    work->y += velY;
                    break;
            }
            HuSprPosSet(work->group, 0, work->x, work->y);
            HuSprScaleSet(work->group, 0, work->scale, work->scale);
            HuPrcVSleep();
            work->scale -= 0.03f;
        }
        HuSprAttrSet(work->group, 0, 0x8000);
    }
}

// Shake a well after a Thwomp lands.
void mariosPuzzleParty_BoardShake(void) {
    s32 index = HuPrcCurrentGet()->user_data;
    f32 angle = 0.0f;

    while (TRUE) {
        angle += 90.0f;
        if (angle > 1080.0f) {
            break;
        }
        mariosPuzzleParty_ShakeOffsetY[index] = 2.0f * sindf(angle);
        HuPrcVSleep();
    }
    mariosPuzzleParty_ShakeOffsetY[index] = 0;
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Hide sprites while the game is paused.
void mariosPuzzleParty_PauseWatch(void) {
    MariosPuzzlePartyPiece *next;
    MariosPuzzlePartyPiece *held;
    s32 i;

    while (TRUE) {
        for (i = 0; i < 4; i++) {
            next = &mariosPuzzleParty_CurrentPiece[i];
            if (next->colorA == 7 && mariosPuzzleParty_ThwompGroup[i] != -1) {
                if (omPauseChk() + D_800D6A90_main != 0 || mariosPuzzleParty_Stopped[i] != 0) {
                    HuSprAttrSet(mariosPuzzleParty_ThwompGroup[i], 0, 0x8000);
                } else {
                    HuSprAttrReset(mariosPuzzleParty_ThwompGroup[i], 0, 0x8000);
                }
            }
            held = &mariosPuzzleParty_NextPiece[i];
            if (held->colorA == 7) {
                if (omPauseChk() + D_800D6A90_main != 0 || mariosPuzzleParty_Stopped[i] != 0) {
                    HuSprAttrSet(held->spriteA, 0, 0x8000);
                } else {
                    HuSprAttrReset(held->spriteA, 0, 0x8000);
                }
            }
            if (omPauseChk() + D_800D6A90_main != 0 || mariosPuzzleParty_Stopped[i] != 0) {
                espDispOff(next->sprite);
            } else {
                espDispOn(next->sprite);
            }
        }
        HuPrcVSleep();
    }
}

typedef struct MariosPuzzlePartySway {
    /* 0x00 */ s32 done[4];
    /* 0x10 */ f32 angle[4];
    /* 0x20 */ f32 offset[4];
} MariosPuzzlePartySway; // sizeof 0x30
extern s32 mariosPuzzleParty_ThrowerGroup[];
extern s32 mariosPuzzleParty_BackGroup[];
extern s32 mariosPuzzleParty_FrameGroup[];
extern s32 mariosPuzzleParty_ShadeGroup[];
extern s32 mariosPuzzleParty_FaceGroup[];
void mariosPuzzleParty_BatchOffsetSet(s32, s32);

// Sway the wells and place their sprites.
void mariosPuzzleParty_BoardSway(void) {
    MariosPuzzlePartySway work;
    MariosPuzzlePartyPiece *next;
    MariosPuzzlePartyPiece *held;
    s32 i;

    for (i = 0; i < 4; i++) {
        work.offset[i] = 0.0f;
        work.angle[i] = 0.0f;
        work.done[i] = 0;
    }
    while (TRUE) {
        for (i = 0; i < 4; i++) {
            if (work.done[i] == 0 && MgFlowStateGet() != 0) {
                work.angle[i] += 8.0f;
                work.offset[i] = sindf(i * 45.0f + work.angle[i]) * 3.0f;
                if (work.angle[i] > 360.0f) {
                    work.angle[i] -= 360.0f;
                }
                if ((work.angle[i] > 360.0f || work.angle[i] > 180.0f) && mariosPuzzleParty_Out[i] != 0) {
                    work.done[i] = 1;
                    work.offset[i] = 0.0f;
                }
            }
            mariosPuzzleParty_BoardOffsetY[i] = (s32)work.offset[i] + mariosPuzzleParty_ShakeOffsetY[i] + mariosPuzzleParty_SlideOffset[i];
            mariosPuzzleParty_BatchOffsetSet(i, mariosPuzzleParty_BoardOffsetY[i]);
            if (work.done[i] == 0) {
                HuSprPosSet(mariosPuzzleParty_ThrowerGroup[i], 0, mariosPuzzleParty_BoardOrigin[i][0] + 42, mariosPuzzleParty_BoardOffsetY[i] + mariosPuzzleParty_BoardOrigin[i][1] - 181);
            }
            HuSprPosSet(mariosPuzzleParty_BackGroup[i], 0, mariosPuzzleParty_BoardOrigin[i][0] + 42, mariosPuzzleParty_BoardOffsetY[i] + mariosPuzzleParty_BoardOrigin[i][1] - 160);
            HuSprPosSet(mariosPuzzleParty_FrameGroup[i], 0, mariosPuzzleParty_BoardOrigin[i][0] + 42, mariosPuzzleParty_BoardOffsetY[i] + mariosPuzzleParty_BoardOrigin[i][1] - 76);
            HuSprPosSet(mariosPuzzleParty_ShadeGroup[i], 0, mariosPuzzleParty_BoardOrigin[i][0] + 42, mariosPuzzleParty_BoardOffsetY[i] + mariosPuzzleParty_BoardOrigin[i][1] - 76);
            HuSprPosSet(mariosPuzzleParty_FaceGroup[i], 0, mariosPuzzleParty_BoardOrigin[i][0] + 42, mariosPuzzleParty_BoardOffsetY[i] + mariosPuzzleParty_BoardOrigin[i][1] - 104);
            next = &mariosPuzzleParty_CurrentPiece[i];
            if (next->colorA != 7) {
                espPosSet(next->sprite, next->x + 7.0f, mariosPuzzleParty_BoardOffsetY[i] + next->y);
            } else {
                if (mariosPuzzleParty_ThwompGroup[i] != -1) {
                    HuSprPosSet(next->spriteA, 0, next->x, mariosPuzzleParty_BoardOffsetY[i] + next->y);
                    if (omPauseChk() + D_800D6A90_main != 0) {
                        HuSprAttrSet(next->spriteA, 0, 0x8000);
                    } else {
                        HuSprAttrReset(next->spriteA, 0, 0x8000);
                    }
                }
                espPosSet(next->sprite, next->x + 7.0f, next->y + 7.0f + mariosPuzzleParty_BoardOffsetY[i]);
            }
            held = &mariosPuzzleParty_NextPiece[i];
            if (held->colorA == 7) {
                HuSprPosSet(held->spriteA, 0, held->x, mariosPuzzleParty_BoardOffsetY[i] + held->y);
                if (omPauseChk() + D_800D6A90_main != 0) {
                    HuSprAttrSet(held->spriteA, 0, 0x8000);
                } else {
                    HuSprAttrReset(held->spriteA, 0, 0x8000);
                }
            }
        }
        HuPrcVSleep();
    }
}

u16 GWMgRecordGet(s16);

// Show the record and replace it when beaten.
void mariosPuzzleParty_RecordDisplay(void) {
    s32 group = HuSprGrpCreate(6, 5);
    s32 record;
    s32 started;
    s32 digit;
    s32 num;
    s32 i;
    f32 angle;
    s32 ofs;
    s32 newDigit;
    s32 newOfs;
    s32 width;
    s32 unused[8];

    HuSprResSet(group, 0, mariosPuzzleParty_RecordDigitSprite, 0);
    HuSprAttrReset(group, 0, 0xFFFF);
    HuSprAttrSet(group, 0, 0x8000);
    HuSprParentSet(group, 0, -1);
    HuSprPriSet(group, 0, 0x100);
    record = GWMgRecordGet(8);
    for (i = 1, num = 1000, started = FALSE; i < 5; i++, num /= 10) {
        HuSprResSet(group, i, mariosPuzzleParty_RecordDigitSprite, digit = record / num - record / num / 10 * 10);
        HuSprAnmModeSet(group, i, 1);
        HuSprAttrReset(group, i, 0xFFFF);
        HuSprAttrSet(group, i, 8);
        if (!started) {
            if (digit == 0 && i != 4) {
                HuSprAttrSet(group, i, 0x8000);
            } else {
                started = TRUE;
            }
        }
        HuSprPriSet(group, i, 0x100);
        HuSprParentSet(group, i, 0);
    }
    for (num = 4, i = 1000; num >= 2; num--, i /= 10) {
        if (record / i != 0) {
            break;
        }
    }
    ofs = 58;
    num = num * 12 + 10;
    for (i = 1; i < 5; i++) {
        HuSprPosSet(group, i, i * 12 - ofs + (num >> 1), 0);
    }
    HuSprPosSet(group, 5, 65 - ofs + (num >> 1), 0);
    HuSprPosSet(group, 0, 90 - (num >> 1), 30);
    HuSprResSet(group, 5, mariosPuzzleParty_RecordLabelSprite, 0);
    HuSprAnmModeSet(group, 5, 0);
    HuSprAttrReset(group, 5, 0xFFFF);
    HuSprAttrSet(group, 5, 8);
    HuSprPriSet(group, 5, 0x100);
    HuSprParentSet(group, 5, 0);
    while (mariosPuzzleParty_FlowData[0] != 4) {
        HuPrcVSleep();
    }
    if (mariosPuzzleParty_Winner != -1 && record < mariosPuzzleParty_Score[0]) {
        record = mariosPuzzleParty_Score[0];
        for (i = 1, num = 1000, started = FALSE; i < 5; i++, num /= 10) {
            HuSprResSet(group, i, mariosPuzzleParty_RecordDigitSprite, newDigit = record / num - record / num / 10 * 10);
            HuSprAnmModeSet(group, i, 1);
            HuSprAttrReset(group, i, 0xFFFF);
            HuSprAttrSet(group, i, 8);
            if (!started) {
                if (newDigit == 0 && i != 4) {
                    HuSprAttrSet(group, i, 0x8000);
                } else {
                    started = TRUE;
                }
            }
            HuSprPriSet(group, i, 0x100);
            HuSprParentSet(group, i, 0);
        }
        for (num = 4, i = 1000; num >= 2; num--, i /= 10) {
            if (record / i != 0) {
                break;
            }
        }
        newOfs = 58;
        width = num * 12 + 10;
        for (i = 1; i < 5; i++) {
            HuSprPosSet(group, i, i * 12 - newOfs + (width >> 1), 0);
        }
        HuSprPosSet(group, 5, 65 - newOfs + (width >> 1), 0);
        HuSprPosSet(group, 0, 90 - (width >> 1), 30);
        angle = 0.0f;
        do {
            for (i = 0; i < 6; i++) {
                HuSprScaleSet(group, i, sindf(angle) + 1.0f, sindf(angle) + 1.0f);
            }
            HuPrcVSleep();
            angle += 9.0f;
        } while (angle < 180.0f);
        for (i = 0; i < 6; i++) {
            HuSprScaleSet(group, i, 1.0f, 1.0f);
        }
    }
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Show a time on the digit sprites.
void mariosPuzzleParty_TimeDigitsSet(s32 group, s32 time) {
    s32 minutes;
    s32 tensSec;
    s32 seconds;
    s32 tenths;

    HuSprAnmSet(group, 1, minutes = time / 3600, 0);
    HuSprAnmModeSet(group, 1, 1);
    time -= minutes * 3600;
    HuSprAnmSet(group, 2, 10, 0);
    HuSprAnmModeSet(group, 2, 1);
    tensSec = time / 600;
    HuSprAnmSet(group, 3, tensSec, 0);
    HuSprAnmModeSet(group, 3, 1);
    time -= tensSec * 600;
    seconds = time / 60;
    HuSprAnmSet(group, 4, seconds, 0);
    HuSprAnmModeSet(group, 4, 1);
    time = time * 100 / 60 - seconds * 100;
    HuSprAnmSet(group, 5, 11, 0);
    HuSprAnmModeSet(group, 5, 1);
    tenths = time / 10;
    HuSprAnmSet(group, 6, tenths, 0);
    HuSprAnmModeSet(group, 6, 1);
    HuSprAnmSet(group, 7, time - tenths * 10, 0);
    HuSprAnmModeSet(group, 7, 1);
}

// Run the time limit of the one player game.
void mariosPuzzleParty_TimerMain(void) {
    s32 group = HuSprGrpCreate(8, 5);
    s32 i;
    s32 x;

    HuSprResSet(group, 0, mariosPuzzleParty_TimeDigitSprite, 0);
    HuSprAttrReset(group, 0, 0xFFFF);
    HuSprAttrSet(group, 0, 0x8000);
    HuSprParentSet(group, 0, -1);
    HuSprPriSet(group, 0, 0x100);
    HuSprPosSet(group, 0, 215, 30);
    mariosPuzzleParty_TimeLeft = 5400;
    for (i = 1, x = 0; i < 8; i++) {
        HuSprAnmModeSet(group, i, 1);
        HuSprResSet(group, i, mariosPuzzleParty_TimeDigitSprite, 0);
        HuSprAttrReset(group, i, 0xFFFF);
        HuSprAttrSet(group, i, 8);
        HuSprPriSet(group, i, 0x100);
        HuSprParentSet(group, i, 0);
        HuSprPosSet(group, i, x, 0);
        switch (i) {
            case 1:
                x += 4;
                break;
            case 4:
                x += 8;
                break;
            default:
                x += 12;
                break;
        }
    }
    mariosPuzzleParty_TimeDigitsSet(group, mariosPuzzleParty_TimeLeft * 2);
    while (MgFlowStateGet() != 2) {
        HuPrcVSleep();
    }
    while (mariosPuzzleParty_TimeLeft != 0 && mariosPuzzleParty_Out[0] == 0) {
        mariosPuzzleParty_TimeDigitsSet(group, mariosPuzzleParty_TimeLeft * 2);
        HuPrcVSleep();
        mariosPuzzleParty_TimeLeft--;
    }
    mariosPuzzleParty_TimeDigitsSet(group, mariosPuzzleParty_TimeLeft * 2);
    omDelPrcObj(NULL);
}

// Drop small Thwomps in the background.
void mariosPuzzleParty_ThwompRain(void) {
    s32 x = (s32)HuPrcCurrentGet()->user_data;
    s32 group = HuSprGrpCreate(1, 5);
    f32 posX;
    f32 y;
    f32 vel;

    HuSprResSet(group, 0, mariosPuzzleParty_ThwompSprite, 0);
    HuSprAttrReset(group, 0, 0xFFFF);
    HuSprAttrSet(group, 0, 8);
    HuSprScaleSet(group, 0, 0.8f, 0.8f);
    posX = x;
    while (TRUE) {
        HuPrcSleep((u8)(rand8() % 30) + 300);
        if (mariosPuzzleParty_TimeLeft < 300 || mariosPuzzleParty_Out[0] != 0) {
            break;
        }
        y = -30.0f;
        vel = 0.0f;
        do {
            vel += 0.3f;
            if (vel > 7.0f) {
                vel = 7.0f;
            }
            y += vel;
            HuSprPosSet(group, 0, posX, y);
            HuPrcVSleep();
        } while (y < 270.0f);
    }
    omDelPrcObj(NULL);
}

// Stop the wells that are still playing.
void mariosPuzzleParty_BoardsStop(void) {
    s32 i;

    for (i = 0; i < mariosPuzzleParty_BoardCount; i++) {
        if (mariosPuzzleParty_Out[i] == 0) {
            omDelPrcObj(mariosPuzzleParty_BoardProcess[i]);
        }
    }
}

extern s16 D_800EB932_minigame;
extern u16 D_800D530C_main;
extern s16 mariosPuzzleParty_FinishTimer;
void MgFlowOpenDelaySet(s32);
u16 MgFlowTimeGet(void);
void MgFlowStateNext(void);
u8 MgFlowUpdate(void);
u16 GWMgRecordGet(s16);

// Run the start, the winner check and the result.
void mariosPuzzleParty_MatchFlow(void) {
    s32 tie = FALSE;
    s32 timer = 0;
    u8 *result;
    Process *process;
    s32 running;
    s32 winner;
    s32 best;
    s32 count;
    s32 pick;
    s32 i;

    mariosPuzzleParty_Winner = -1;
    result = mariosPuzzleParty_FlowData;
    MgFlowOpenDelaySet(0);
    D_800EB932_minigame = 60;
    for (count = 0; count < 4; count++) {
        mariosPuzzleParty_SlideOffset[count] = 240;
    }
    if (mariosPuzzleParty_Mode == 2) {
        count = 4;
        process = omAddPrcObj(mariosPuzzleParty_BannerFly, 0x4001, 0x800, 0);
        HuPrcChildLink(HuPrcCurrentGet(), process);
        process->user_data = (void *)count;
    } else {
        for (count = 0; count < 4; count++) {
            process = omAddPrcObj(mariosPuzzleParty_BannerFly, 0x4001, 0x800, 0);
            HuPrcChildLink(HuPrcCurrentGet(), process);
            process->user_data = (void *)count;
        }
    }
    HuPrcChildWait();
    while (mariosPuzzleParty_SlideOffset[0] > 0) {
        for (count = 0; count < 4; count++) {
            mariosPuzzleParty_SlideOffset[count] -= 5;
        }
        HuPrcVSleep();
    }
    for (count = 0; count < 4; count++) {
        mariosPuzzleParty_SlideOffset[count] = 0;
    }
    running = TRUE;
    while (running) {
        switch (MgFlowUpdate()) {
            case 0:
                MgFlowStateNext();
                break;
            case 1:
                break;
            case 2:
                for (i = 0, best = 0, winner = 0, tie = FALSE; i < mariosPuzzleParty_BoardCount; i++) {
                    if (mariosPuzzleParty_Score[i] >= mariosPuzzleParty_TargetScore) {
                        if (best < mariosPuzzleParty_Score[i]) {
                            best = mariosPuzzleParty_Score[i];
                            winner = i;
                            tie = FALSE;
                        } else if (best == mariosPuzzleParty_Score[i]) {
                            tie = TRUE;
                        }
                    }
                }
                if (best != 0) {
                    if (!tie) {
                        mariosPuzzleParty_Winner = winner;
                        mariosPuzzleParty_BoardsStop();
                        MgFlowStateNext();
                    } else {
                        for (i = 0, count = 0; i < 4; i++) {
                            count += mariosPuzzleParty_Score[i] == best;
                        }
                        pick = rand8() * (1.0f / 256.0f) * count;
                        for (i = 0, count = 0; i < 4; i++) {
                            if (mariosPuzzleParty_Score[i] == best) {
                                if (pick == count) {
                                    mariosPuzzleParty_Winner = i;
                                    mariosPuzzleParty_BoardsStop();
                                    MgFlowStateNext();
                                    break;
                                }
                                count++;
                            }
                        }
                    }
                }
                if (mariosPuzzleParty_Mode != 2) {
                    for (i = 0, count = 0; i < mariosPuzzleParty_BoardCount; i++) {
                        if (mariosPuzzleParty_Out[i] == 0) {
                            winner = i;
                            count++;
                        }
                    }
                    if (count == 1) {
                        mariosPuzzleParty_Winner = winner;
                        mariosPuzzleParty_BoardsStop();
                        MgFlowStateNext();
                    }
                }
                for (i = 0; i < mariosPuzzleParty_BoardCount; i++) {
                    if (mariosPuzzleParty_Out[i] == 0) {
                        break;
                    }
                }
                if (i >= mariosPuzzleParty_BoardCount) {
                    mariosPuzzleParty_BoardsStop();
                    MgFlowStateNext();
                }
                if (mariosPuzzleParty_Mode == 2 && mariosPuzzleParty_TimeLeft == 0) {
                    mariosPuzzleParty_Winner = 0;
                    mariosPuzzleParty_BoardsStop();
                    MgFlowStateNext();
                }
                break;
            case 3:
                if (MgFlowTimeGet() == 1) {
                    if (mariosPuzzleParty_Mode == 2) {
                        if (mariosPuzzleParty_Score[0] > mariosPuzzleParty_TargetScore) {
                            mariosPuzzleParty_Score[0] = mariosPuzzleParty_TargetScore;
                        }
                        if (mariosPuzzleParty_Winner != -1) {
                            if (GWMgRecordGet(8) < mariosPuzzleParty_Score[0]) {
                                tie = TRUE;
                                result[4] = 1;
                                GWMgRecordSet(8, mariosPuzzleParty_Score[0]);
                                timer = 0;
                                mariosPuzzleParty_FinishTimer = 0x73;
                            } else {
                                tie = FALSE;
                                timer = 0;
                                mariosPuzzleParty_FinishTimer = 0x64;
                            }
                        } else {
                            timer = 0;
                            mariosPuzzleParty_FinishTimer = 0x6B;
                        }
                        result[6] = 9;
                    } else if (mariosPuzzleParty_Winner != -1) {
                        mariosPuzzleParty_FinishTimer = 0x96;
                        result[6] = 0;
                        result[0x18] = mariosPuzzleParty_Winner;
                        GwPlayer[mariosPuzzleParty_Winner].bonusCoin += 10;
                    } else {
                        mariosPuzzleParty_FinishTimer = 0xA0;
                        result[6] = 4;
                    }
                }
                break;
            case 4:
                if (mariosPuzzleParty_Mode == 2 && --timer == -1) {
                    if (mariosPuzzleParty_Winner != -1) {
                        if (tie) {
                            HuAudSeqPlay(0x6A);
                        } else {
                            HuAudSeqPlay(0x65);
                        }
                    } else {
                        HuAudSeqPlay(0x6B);
                    }
                }
                break;
            case 5:
                running = FALSE;
                break;
        }
        HuPrcVSleep();
    }
    D_800D530C_main = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}
