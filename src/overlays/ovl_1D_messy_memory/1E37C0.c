#include "common.h"
#include "messyMemory.h"

void messyMemory_CursorInit(omObjData *obj);

void messyMemory_CharaInit(omObjData *);

void messyMemory_GameStateInit(omObjData *obj);
void messyMemory_ViewsSet(void);
extern s16 D_800EBE28_minigame;
extern s16 D_800EC1B8_minigame;
extern s16 D_800EC280_minigame;
extern const s16 messyMemory_PreloadChars[];

void messyMemory_ScoreInit(omObjData *obj);

extern u8 messyMemory_CpuKnows[4][10];

// The same slot as MessyMemoryObjSlot below, which explains how each kind of object uses the fields.
typedef struct MessyMemoryActor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 counter;
    /* 0x06 */ s16 step;
    /* 0x08 */ s16 piece;
    /* 0x0A */ s16 spot;
    /* 0x0C */ s16 spot2;
    /* 0x0E */ s16 tries;
    /* 0x10 */ s16 wait;
    /* 0x12 */ s16 plan;
    /* 0x14 */ s16 solved;
    /* 0x16 */ s16 readyF;
    /* 0x18 */ f32 scale;
    /* 0x1C */ s32 targetX;
    /* 0x20 */ s32 targetY;
    /* 0x24 */ s32 moveX;
    /* 0x28 */ s32 moveY;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 savedX;
    /* 0x3C */ s32 savedY;
    /* 0x40 */ s16 sprFile;
    /* 0x42 */ s16 sprite;
    /* 0x44 */ Vec pos;
    /* 0x50 */ Vec unk_50;
    /* 0x5C */ Vec unk_5C;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ Vec unk_78;
} MessyMemoryActor; // sizeof 0x84

omObjData *CharVoicePlay(u32 arg0);
extern s16 messyMemory_StepSounds[];
extern s16 messyMemory_StepSound;
extern s32 messyMemory_ChrVoiceTbl[];
f32 messyMemory_AngleAdd(f32 angle, f32 delta);

extern u8 messyMemory_Ranking[];
extern u8 messyMemory_PulseDownF;
extern u8 messyMemory_ResultKind;
extern s16 messyMemory_RumbleTimer;
extern f32 messyMemory_ScoreScale;
extern s16 messyMemory_StateTimer;

extern u8 messyMemory_State;

void messyMemory_Init(void);

extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];

void messyMemory_ExitWait(omObjData *obj);

typedef struct MessyFadeSlot84 {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 fade;
    /* 0x08 */ char unk08[0x7C];
} MessyFadeSlot84; // sizeof 0x84

extern MessyFadeSlot84 messyMemory_Veil[];
void messyMemory_VeilInit(omObjData *obj);

void messyMemory_DividersDraw(Gfx **);

extern HuSprite_Unk84_Struct *messyMemory_LineSprH;
extern HuSprite_Unk84_Struct *messyMemory_LineSprV;
extern omObjData *messyMemory_DividersObj;

// One object and its sprite. The fields from 0x04 to 0x18 are named for the hands; other
// objects reuse them:
//   hand (CPU): counter = how many toys it remembers on top of those it was sure of
//   character:  counter = walking step, step = frames since the last footstep, piece = frames waited
//   piece:      counter = 1 once scored, step = drop spot, piece = 1 once pushed sideways,
//               scale = sideways speed, targetX = falling speed
//   Toad:       counter = frames waited, step = frames before the music starts
//   curtain:    counter = frames waited
//   score:      counter = digit shown, step = sounds played
typedef struct MessyMemoryObjSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 counter;
    /* 0x06 */ s16 step;
    /* 0x08 */ s16 piece;
    /* 0x0A */ s16 spot;
    /* 0x0C */ s16 spot2;
    /* 0x0E */ s16 tries;
    /* 0x10 */ s16 wait;
    /* 0x12 */ s16 plan;
    /* 0x14 */ s16 solved;
    /* 0x16 */ s16 readyF;
    /* 0x18 */ f32 scale;
    /* 0x1C */ f32 targetX;
    /* 0x20 */ f32 targetY;
    /* 0x24 */ f32 moveX;
    /* 0x28 */ f32 moveY;
    /* 0x2C */ char unk2C[0xC];
    /* 0x38 */ f32 savedX;
    /* 0x3C */ f32 savedY;
    /* 0x40 */ s16 sprFile;
    /* 0x42 */ u16 sprite;
    /* 0x44 */ f32 x;
    /* 0x48 */ f32 y;
    /* 0x4C */ char unk4C[0x10];
    /* 0x5C */ f32 scaleX;
    /* 0x60 */ f32 scaleY;
    /* 0x64 */ char unk64[0x20];
} MessyMemoryObjSlot; // sizeof 0x84
extern MessyMemoryObjSlot messyMemory_Pictures[];
extern MessyMemoryObjSlot messyMemory_Charas[];

int abs(int);
typedef struct MessyMemoryPos16 {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} MessyMemoryPos16;

typedef struct MessyMemoryVec2 {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} MessyMemoryVec2;

extern MessyMemoryPos16 messyMemory_BoardOrigin[];
extern MessyMemoryPos16 messyMemory_PictureSpots[];
extern MessyMemoryPos16 messyMemory_BoardSpots[];
extern MessyMemoryPos16 messyMemory_DropSpots[];
extern MessyMemoryVec2 messyMemory_SpotSpread[];
extern MessyMemoryVec2 messyMemory_CharaWalk[];
extern u8 messyMemory_PiecesDealt;
extern u8 messyMemory_CheckNo;
extern f32 messyMemory_PictureScale;
extern u8 messyMemory_PieceTotal;
extern f32 messyMemory_PulseScale;
extern u8 messyMemory_Answer[];
extern u8 messyMemory_HeldF[];
extern u8 messyMemory_SpotPiece[];
extern MessyMemoryObjSlot messyMemory_Slots[];
extern MessyMemoryObjSlot messyMemory_AnswerSlots[];
extern f32 messyMemory_FlySpeed[][2];
extern u8 messyMemory_Scores[];
extern u8 messyMemory_PickedPieces[];
extern u8 messyMemory_DoneState;
void espAttrReset(u16, s32);
void espScaleSet(u16, f32, f32);
void messyMemory_PictureInit(omObjData *obj);
extern u8 messyMemory_CurtainState[];
extern MessyMemoryActor messyMemory_Toads[];
extern MessyMemoryActor messyMemory_Curtains[];
extern f32 messyMemory_CurtainFrames;
extern s32 messyMemory_ShadowFile;
extern s32 messyMemory_ToadModel;
void messyMemory_CurtainInit(omObjData *obj);

void messyMemory_CurtainUpdate(omObjData *obj);

extern f32 messyMemory_ToadRots[][4];
void HuMtxTransF(f32 *, f32, f32, f32);
void messyMemory_ToadUpdate(omObjData *obj);

extern HuSprite_Unk84_Struct *messyMemory_CursorSprs[];
extern u8 messyMemory_CursorAlpha[];
extern u8 messyMemory_CursorShownF[];
extern s32 messyMemory_CursorFrame[];

extern HuSprite_Unk84_Struct *messyMemory_CursorSprs[];
extern u8 messyMemory_CursorAlpha[];
extern u8 messyMemory_CursorShownF[];
extern s32 messyMemory_CursorFrame[];

extern f32 messyMemory_ToadPaths[][4];
extern u8 messyMemory_VeilStep;

extern HuSprite_Unk84_Struct *messyMemory_CursorSprs[];
extern u8 messyMemory_CursorShownF[];
void messyMemory_CpuUpdate(omObjData *);
void messyMemory_CursorControl(omObjData *);

extern HuSprite_Unk84_Struct *messyMemory_CursorSprs[];
extern u8 messyMemory_CursorAlpha[];
extern u8 messyMemory_CursorShownF[];
extern s32 messyMemory_CursorFrame[];

// Entry point.
void messyMemory_OvlEntry(void) {
    messyMemory_Init();
}

// Add to an angle and keep it from 0 to 360.
f32 messyMemory_AngleAdd(f32 angle, f32 delta) {
    angle += delta;
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Zero the object slots.
void messyMemory_SlotsClear(void) {
    MessyMemoryActor *work;
    u32 i;

    for (i = 0, work = messyMemory_Slots; i < 136; i++, work++) {
        work->obj = NULL;
        work->counter = 0;
        work->step = 0;
        work->piece = 0;
        work->spot = 0;
        work->spot2 = 0;
        work->tries = 0;
        work->wait = 0;
        work->plan = 0;
        work->solved = 0;
        work->readyF = 0;
        work->scale = 0;
        work->targetX = 0;
        work->targetY = 0;
        work->moveX = 0;
        work->moveY = 0;
        work->unk_2C = 0;
        work->unk_30 = 0;
        work->unk_34 = 0;
        work->savedX = 0;
        work->savedY = 0;
        work->sprFile = -1;
        work->sprite = -1;
        work->pos.x = work->pos.y = work->pos.z = 0.0f;
        work->unk_50.x = work->unk_50.y = work->unk_50.z = 0.0f;
        work->unk_5C.x = work->unk_5C.y = work->unk_5C.z = 0.0f;
        work->unk_68 = 0.0f;
        work->unk_6C = 0.0f;
        work->unk_70 = 0.0f;
        work->unk_74 = 0.0f;
        work->unk_78.x = work->unk_78.y = work->unk_78.z = 0.0f;
    }
}

// Unused: clear a player's pad input.
void messyMemory_PadClear(s32 player) {
    D_800CDA7C_main[GwPlayer[player].pad] = 0;
    D_800D5558_main[GwPlayer[player].pad] = 0;
    D_800CBB6E_main[GwPlayer[player].pad] = 0;
    D_800D20A1_main[GwPlayer[player].pad] = 0;
}

// Change the minigame state.
void messyMemory_StateSet(u8 state) {
    messyMemory_State = state;
}

// Draw the lines between the four boards.
void messyMemory_DividersDraw(Gfx **gfxp) {
    s32 y;
    s32 posX;
    s32 posY;
    Gfx *gfx = *gfxp;

    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, 0x3F0604);
    gSPSetGeometryMode(gfx++, 0x200404);
    gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, 255);
    gDPSetRenderMode(gfx++, 0x553048, 0);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal16(gfx++, 0, messyMemory_LineSprH->unk0C);
    posX = 0;
    for (y = 0, posY = 108; y < 24; y += 6) {
        gDPLoadTextureTile_4b(gfx++, messyMemory_LineSprH->unk08, G_IM_FMT_CI, 320, 24, 0, y, 320, y + 6, 0, 0, 0, 0, 0, 0, 0);
        gDPSetTileSize(gfx++, 0, 0, 0, 320 << 2, 6 << 2);
        gSPTextureRectangle(gfx++, posX << 2, (posY + y) << 2, (posX + 320) << 2, (posY + y + 6) << 2, 0, 0, 0, 1 << 10, 1 << 10);
    }
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal16(gfx++, 0, messyMemory_LineSprV->unk0C);
    posX = 148;
    for (y = 0, posY = 0; y < 240; y += 16) {
        gDPLoadTextureTile_4b(gfx++, messyMemory_LineSprV->unk08, G_IM_FMT_CI, 24, 240, 0, y, 24, y + 16, 0, 0, 0, 0, 0, 0, 0);
        gDPSetTileSize(gfx++, 0, 0, 0, 24 << 2, 16 << 2);
        gSPTextureRectangle(gfx++, posX << 2, (posY + y) << 2, (posX + 24) << 2, (posY + y + 16) << 2, 0, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

// Show the lines while the players sort.
void messyMemory_DividersUpdate(omObjData *obj) {
    switch (messyMemory_State) {
        case MEMORY_READY:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            break;
        case MEMORY_SHOW_PICTURE:
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            break;
    }
}

// Create the drawing callback for the lines.
void messyMemory_DividersInit(omObjData *obj) {
    obj->model[0] = Hu3DHookFuncCreate(0, messyMemory_DividersDraw, 2);
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->func = messyMemory_DividersUpdate;
}

// Load the line images.
void messyMemory_DividersCreate(void) {
    omObjData *obj;

    messyMemory_LineSprH = HuSprResGet(espFileLoad(0x3E0002));
    messyMemory_LineSprV = HuSprResGet(espFileLoad(0x3E0004));
    obj = omAddObj(200, 1, 0, -1, messyMemory_DividersInit);
    obj->work[0] = 0;
    messyMemory_DividersObj = obj;
}

const u32 messyMemory_NameDaisy[] = { 0x82638260, 0x82688272, 0x82780000 };

const u32 messyMemory_NameWaluigi[] = { 0x82768260, 0x826B8274, 0x82688266, 0x82680000 };

const u32 messyMemory_NameDonkey[] = { 0x8263826E, 0x826D826A, 0x82648278, 0 };

const u32 messyMemory_NameWario[] = { 0x82768260, 0x82718268, 0x826E0000 };

const u32 messyMemory_NameYoshi[] = { 0x8278826E, 0x82728267, 0x82680000 };

const u32 messyMemory_NamePeach[] = { 0x826F8264, 0x82608262, 0x82670000 };

const u32 messyMemory_NameLuigi[] = { 0x826B8274, 0x82688266, 0x82680000 };

const u32 messyMemory_NameMario[] = { 0x826C8260, 0x82718268, 0x826E0000 };

// Shrink the picture away after the memorizing, and grow it back after.
void messyMemory_PictureUpdate(omObjData *obj) {
    MessyMemoryObjSlot *slot;
    f32 scale;

    switch (messyMemory_State) {
        case MEMORY_DEAL:
            if (obj->work[0] == 0) {
                espAttrReset(messyMemory_Pictures[0].sprite, 0x4000);
            }
            break;
        case MEMORY_HIDE_PICTURE:
            if (obj->work[0] == 0) {
                slot = &messyMemory_Pictures[0];
                if (slot->counter == 0) {
                    HuAudFXPlay(0x3F1);
                    slot->counter = 1;
                }
                slot->scaleX = slot->scaleY = messyMemory_PictureScale;
                espScaleSet(slot->sprite, slot->scaleX, slot->scaleY);
                if (slot->scaleX <= 0.01 || slot->scaleY <= 0.01) {
                    messyMemory_DoneState = MEMORY_HIDE_PICTURE;
                    espDispOff(slot->sprite);
                }
            }
            break;
        case MEMORY_SHOW_PICTURE:
            if (obj->work[0] == 0) {
                scale = messyMemory_PictureScale;
                messyMemory_Pictures->scaleY = scale;
                messyMemory_Pictures->scaleX = scale;
                espScaleSet(messyMemory_Pictures->sprite, messyMemory_Pictures->scaleX, messyMemory_Pictures->scaleY);
                espDispOn(messyMemory_Pictures->sprite);
                espAttrSet(messyMemory_Pictures->sprite, 0x4000);
                if (messyMemory_Pictures->scaleX >= 0.23f || messyMemory_Pictures->scaleY >= 0.23f) {
                    messyMemory_DoneState = MEMORY_SHOW_PICTURE;
                }
            }
            break;
    }
}

void espAttrSet(u16, s32);
void messyMemory_PictureUpdate(omObjData *);

// Create one of the two picture backgrounds.
void messyMemory_PictureInit(omObjData *obj) {
    MessyMemoryObjSlot *slot = &messyMemory_Pictures[obj->work[0]];

    if (obj->work[0] == 0) {
        slot->x = 160.0f;
        slot->y = 120.0f;
        slot->sprFile = espFileLoad(0x3E0000);
        slot->sprite = InitEspriteSlot(slot->sprFile, 0, 0);
        espAttrSet(slot->sprite, 0x4000);
        espPosSet(slot->sprite, slot->x, slot->y);
        espPriSet(slot->sprite, 0x5555);
    }
    if (obj->work[0] == 1) {
        slot->x = 160.0f;
        slot->y = 120.0f;
        slot->sprFile = espFileLoad(0x3E0001);
        slot->sprite = InitEspriteSlot(slot->sprFile, 0, 0);
        espAttrSet(slot->sprite, 0x4000);
        espPosSet(slot->sprite, slot->x, slot->y);
        espPriSet(slot->sprite, 0xFFFF);
    }
    obj->func = messyMemory_PictureUpdate;
}

// Create the picture backgrounds.
void messyMemory_PicturesCreate(void) {
    u8 i;
    MessyMemoryObjSlot *slot;
    omObjData *obj;

    for (i = 0; i < 2; i++) {
        slot = &messyMemory_Pictures[i];
        obj = omAddObj(950, 0, 0, -1, messyMemory_PictureInit);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

// Draw mode for a solid sprite.
Gfx **messyMemory_GfxSetupSolid(Gfx **gfxp) {
    Gfx *gfx;
    s32 mode = 0x200404;

    gfx = *gfxp;

    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, 0x3F0604);
    gSPSetGeometryMode(gfx++, mode);
    gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, 255);
    gDPSetRenderMode(gfx++, 0x553048, 0);
    *gfxp = gfx;
    return gfxp;
}

// Draw mode for a see through sprite.
Gfx **messyMemory_GfxSetupClear(Gfx **gfxp) {
    Gfx *gfx;
    s32 mode = 0x200404;

    gfx = *gfxp;

    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, 0x3F0604);
    gSPSetGeometryMode(gfx++, mode);
    gDPSetCombine(gfx++, 0x119623, 0xFF2FFFFF);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetRenderMode(gfx++, 0x504240, 0);
    *gfxp = gfx;
    return gfxp;
}

// Set the opacity of a see through sprite.
Gfx **messyMemory_GfxAlphaSet(Gfx **gfx, u8 alpha) {
    Gfx *g = *gfx;

    gDPSetPrimColor(g++, 0, 0, 255, 255, 255, alpha);
    *gfx = g;
    return gfx;
}

// Draw the four hand cursors.
void messyMemory_CursorsDraw(Gfx **gfxp, s32 unused1, s32 unused2) {
    Gfx *gfx;
    MessyMemoryObjSlot *slot;
    omObjData *obj;
    HuSprite_Unk84_Unk00_Struct *frame;
    s32 cut;
    s32 i;

    for (i = 0; i < 4; i++) {
        slot = &messyMemory_Slots[i];
        obj = slot->obj;
        if (obj->work[0] < 2) {
            cut = slot->y - 98.0f > 0.0f ? slot->y - 98.0f : 0;
        } else {
            cut = 0;
        }
        cut *= slot->scale;
        if (messyMemory_CursorShownF[obj->work[0]] != 0) {
            if (messyMemory_CursorAlpha[obj->work[0]] < 0xFF) {
                gfxp = messyMemory_GfxSetupClear(gfxp);
                gfxp = messyMemory_GfxAlphaSet(gfxp, messyMemory_CursorAlpha[obj->work[0]]);
            } else {
                gfxp = messyMemory_GfxSetupSolid(gfxp);
            }
            gfx = *gfxp;
            gDPSetTextureLUT(gfx++, G_TT_RGBA16);
            gDPLoadTLUT_pal16(gfx++, 0, messyMemory_CursorSprs[obj->work[0]]->unk0C);
            frame = &messyMemory_CursorSprs[obj->work[0]]->unk00[messyMemory_CursorFrame[obj->work[0]]];
            gDPLoadTextureTile_4b(gfx++, frame->unk00, G_IM_FMT_CI, 32, 32, 0, 0, 32, 32 - cut, 0, 0, 0, 0, 0, 0, 0);
            gDPSetTileSize(gfx++, 0, 0, 0, 32 << 2, (32 - cut) << 2);
            gSPTextureRectangle(gfx++, (s32)(slot->x - 8.0f + 16.0f - slot->scale * 16.0f) << 2, (s32)(slot->y - 8.0f + 16.0f - slot->scale * 16.0f) << 2, (s32)(slot->x - 8.0f + 16.0f + slot->scale * 16.0f) << 2, (s32)(slot->y - 8.0f + 16.0f + slot->scale * 16.0f - cut) << 2, 0, 0, 0, (s32)(1024.0f / slot->scale), (s32)(1024.0f / slot->scale));
            *gfxp = gfx;
        }
    }
}

extern s16 messyMemory_PickSound;
extern s16 messyMemory_PlaceSound;
extern s32 messyMemory_CursorFrame[];
extern u8 messyMemory_HoldingF[];
extern u8 messyMemory_CursorAlpha[];

// A player moves the hand, picks up and puts down pieces, and draws the curtain.
void messyMemory_CursorControl(omObjData *obj) {
    MessyMemoryObjSlot *cur;
    MessyMemoryObjSlot *cell;
    MessyMemoryObjSlot *cell2;
    omObjData *o;
    s32 row;
    s32 row2;
    s32 idx;
    f32 a;
    f32 b;
    u16 pid;
    u8 j;
    u8 k;
    u8 m;
    u8 hit;
    u8 free;

    pid = obj->work[0];
    cur = &messyMemory_Slots[pid];
    if (D_800D5558_main[GwPlayer[pid].pad] & 0x2000) {
        switch (messyMemory_CurtainState[pid]) {
            case 0:
                messyMemory_CurtainState[pid] = 1;
                break;
            case 1:
                messyMemory_CurtainState[pid] = 2;
                break;
        }
    }
    if (messyMemory_CurtainState[pid] != 0) {
        return;
    }
    free = 1;
    hit = 0;
    messyMemory_CursorAlpha[obj->work[0]] = 0xFF;
    for (k = 0; k < 10; k++) {
        a = messyMemory_BoardSpots[k].x + messyMemory_BoardOrigin[pid].x;
        if (a - 7.0f <= cur->x && cur->x <= a + 7.0f) {
            b = messyMemory_BoardSpots[k].y + messyMemory_BoardOrigin[pid].y;
            if (b - 15.0f <= cur->y && cur->y <= b + 6.0f) {
                free = 0;
            }
        }
    }
    for (k = 10; k < 20; k++) {
        a = messyMemory_BoardSpots[k].x + messyMemory_BoardOrigin[pid].x;
        if (a - 7.0f <= cur->x && cur->x <= a + 7.0f) {
            b = messyMemory_BoardSpots[k].y + messyMemory_BoardOrigin[pid].y;
            if (b - 7.0f <= cur->y && cur->y <= b + 6.0f) {
                free = 0;
            }
        }
    }
    if (messyMemory_HoldingF[pid] == 1) {
        for (j = 0; j < 10; j++) {
            row = pid * 10 + 8;
            cell = &messyMemory_Slots[j + row];
            o = cell->obj;
            if (cur->x == cell->x && cur->y == cell->y) {
                for (k = 0; k < 10; k++) {
                    cell2 = &messyMemory_Slots[k + row];
                    if (o->work[1] * 10 + o->work[0] != cell2->obj->work[1] * 10 + cell2->obj->work[0]) {
                        for (m = 0; m < 20; m++) {
                            if (messyMemory_BoardSpots[m].x + messyMemory_BoardOrigin[pid].x <= cell2->x && cell2->x <= messyMemory_BoardSpots[m].x + messyMemory_BoardOrigin[pid].x) {
                                if (m < 10) {
                                    if (cell2->x - 7.0f <= cur->x && cur->x <= cell2->x + 7.0f && cell2->y - 15.0f <= cur->y && cur->y <= cell2->y + 6.0f) {
                                        hit = 1;
                                    }
                                } else {
                                    if (cell2->x - 7.0f <= cur->x && cur->x <= cell2->x + 7.0f && cell2->y - 7.0f <= cur->y && cur->y <= cell2->y + 6.0f) {
                                        hit = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (free | hit) {
        messyMemory_CursorAlpha[obj->work[0]] = 0x96;
    }
    if (D_800D5558_main[GwPlayer[pid].pad] & 0x8000) {
        switch (messyMemory_HoldingF[pid]) {
            case 0:
                for (j = 0; j < 10; j++) {
                    for (k = 0; k < 4; k++) {
                        idx = k * 10 + 8;
                        cell = &messyMemory_Slots[j + idx];
                        for (m = 0; m < 20; m++) {
                            if (messyMemory_BoardSpots[m].x + messyMemory_BoardOrigin[pid].x <= cell->x && cell->x <= messyMemory_BoardSpots[m].x + messyMemory_BoardOrigin[pid].x) {
                                if (m < 10) {
                                    if (cell->x - 7.0f <= cur->x && cur->x <= cell->x + 7.0f && cell->y - 15.0f <= cur->y && cur->y <= cell->y + 6.0f) {
                                        messyMemory_HeldF[k * 10 + j] = 1;
                                        messyMemory_CursorFrame[obj->work[0]] = 1;
                                        HuAudFXPlayPlayerChecked(messyMemory_PickSound, obj->work[0]);
                                        messyMemory_HoldingF[pid] = 1;
                                        omVibrate(pid, 5, 0, 5);
                                    }
                                } else {
                                    if (cell->x - 7.0f <= cur->x && cur->x <= cell->x + 7.0f && cell->y - 7.0f <= cur->y && cur->y <= cell->y + 6.0f) {
                                        messyMemory_HeldF[k * 10 + j] = 1;
                                        messyMemory_CursorFrame[obj->work[0]] = 1;
                                        HuAudFXPlayPlayerChecked(messyMemory_PickSound, obj->work[0]);
                                        messyMemory_HoldingF[pid] = 1;
                                        omVibrate(pid, 5, 0, 5);
                                    }
                                }
                            }
                        }
                    }
                }
                break;
            case 1:
                hit = 0;
                for (j = 0; j < 10; j++) {
                    row2 = pid * 10 + 8;
                    cell = &messyMemory_Slots[j + row2];
                    o = cell->obj;
                    if (cur->x == cell->x && cur->y == cell->y) {
                        for (k = 0; k < 10; k++) {
                            cell2 = &messyMemory_Slots[k + row2];
                            if (o->work[1] * 10 + o->work[0] != cell2->obj->work[1] * 10 + cell2->obj->work[0]) {
                                for (m = 0; m < 20; m++) {
                                    if (messyMemory_BoardSpots[m].x + messyMemory_BoardOrigin[pid].x <= cell2->x && cell2->x <= messyMemory_BoardSpots[m].x + messyMemory_BoardOrigin[pid].x) {
                                        if (m < 10) {
                                            if (cell2->x - 7.0f <= cur->x && cur->x <= cell2->x + 7.0f && cell2->y - 15.0f <= cur->y && cur->y <= cell2->y + 6.0f) {
                                                hit = 1;
                                            }
                                        } else {
                                            if (cell2->x - 7.0f <= cur->x && cur->x <= cell2->x + 7.0f && cell2->y - 7.0f <= cur->y && cur->y <= cell2->y + 6.0f) {
                                                hit = 1;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        if (hit == 0) {
                            for (k = 0; k < 10; k++) {
                                if (messyMemory_BoardSpots[k].x + messyMemory_BoardOrigin[pid].x - 7.0f <= cur->x && cur->x <= messyMemory_BoardSpots[k].x + messyMemory_BoardOrigin[pid].x + 7.0f) {
                                    b = messyMemory_BoardSpots[k].y + messyMemory_BoardOrigin[pid].y;
                                    if (b - 15.0f <= cur->y && cur->y <= b + 6.0f) {
                                        messyMemory_HeldF[obj->work[0] * 10 + j] = 0;
                                        cell->x = messyMemory_BoardSpots[k].x + messyMemory_BoardOrigin[pid].x;
                                        cell->y = messyMemory_BoardSpots[k].y + messyMemory_BoardOrigin[pid].y;
                                        messyMemory_CursorFrame[obj->work[0]] = 0;
                                        HuAudFXPlayPlayerChecked(messyMemory_PlaceSound, obj->work[0]);
                                        messyMemory_HoldingF[pid] = 0;
                                        omVibrate(pid, 2, 3, 10);
                                    }
                                }
                            }
                            for (k = 10; k < 20; k++) {
                                if (messyMemory_BoardSpots[k].x + messyMemory_BoardOrigin[pid].x - 7.0f <= cur->x && cur->x <= messyMemory_BoardSpots[k].x + messyMemory_BoardOrigin[pid].x + 7.0f) {
                                    b = messyMemory_BoardSpots[k].y + messyMemory_BoardOrigin[pid].y;
                                    if (b - 7.0f <= cur->y && cur->y <= b + 6.0f) {
                                        messyMemory_HeldF[obj->work[0] * 10 + j] = 0;
                                        cell->x = messyMemory_BoardSpots[k].x + messyMemory_BoardOrigin[pid].x;
                                        cell->y = messyMemory_BoardSpots[k].y + messyMemory_BoardOrigin[pid].y;
                                        messyMemory_CursorFrame[obj->work[0]] = 0;
                                        HuAudFXPlayPlayerChecked(messyMemory_PlaceSound, obj->work[0]);
                                        messyMemory_HoldingF[pid] = 0;
                                        omVibrate(pid, 2, 3, 10);
                                    }
                                }
                            }
                        }
                    }
                }
                break;
        }
    }
    if (D_800CBB6E_main[GwPlayer[pid].pad] < -29) {
        cur->x -= 2.0f;
        if (cur->x < messyMemory_BoardOrigin[pid].x + 30.0f) {
            cur->x = messyMemory_BoardOrigin[pid].x + 30.0f;
        }
    }
    if (D_800CBB6E_main[GwPlayer[pid].pad] >= 30) {
        cur->x += 2.0f;
        if (messyMemory_BoardOrigin[pid].x + 140.0f < cur->x) {
            cur->x = messyMemory_BoardOrigin[pid].x + 140.0f;
        }
    }
    if (D_800D20A1_main[GwPlayer[pid].pad] >= 30) {
        cur->y -= 2.0f;
        if (cur->y < messyMemory_BoardOrigin[pid].y + 20.0f) {
            cur->y = messyMemory_BoardOrigin[pid].y + 20.0f;
        }
    }
    if (D_800D20A1_main[GwPlayer[pid].pad] < -29) {
        cur->y += 2.0f;
        if (messyMemory_BoardOrigin[pid].y + 108.0f < cur->y) {
            cur->y = messyMemory_BoardOrigin[pid].y + 108.0f;
        }
    }
}

#define MM_STEER(cur)                 \
    cur->moveX = 0.0f;                \
    cur->moveY = 0.0f;                \
    if (cur->targetX + 5.0f < cur->x) { \
        cur->moveX = 1.0f;            \
    }                                 \
    if (cur->x < cur->targetX - 5.0f) { \
        cur->moveX = 2.0f;            \
    }                                 \
    if (cur->targetY + 5.0f < cur->y) { \
        cur->moveY = 1.0f;            \
    }                                 \
    if (cur->y < cur->targetY - 5.0f) { \
        cur->moveY = 2.0f;            \
    }

// The CPU remembers some pieces and sorts the rest with some mistakes.
void messyMemory_CpuControl(omObjData *obj, s32 player) {
    MessyMemoryObjSlot *cur;
    MessyMemoryObjSlot *cell;
    MessyMemoryObjSlot *cell2;
    omObjData *o;
    f32 a;
    f32 b;
    u16 pid;
    u8 i;
    u8 k;
    u8 m;
    u8 r;
    u8 hit;
    u8 free;
    u8 found;
    s32 row;

    pid = obj->work[0];
    cur = &messyMemory_Slots[pid];
    if (cur->solved >= 7) {
        if (cur->plan == 0) {
            switch (GwPlayer[pid].cpu_difficulty) {
                case 0:
                    if (rand8() < 30) {
                        cur->plan = 1;
                    }
                    break;
                case 1:
                    if (rand8() < 20) {
                        cur->plan = 1;
                    }
                    break;
                case 2:
                    if (rand8() < 20) {
                        cur->plan = 1;
                    }
                    break;
                case 3:
                    if (rand8() < 30) {
                        cur->plan = 1;
                    }
                    break;
            }
        }
        if (cur->plan == 2) {
            if (messyMemory_StateTimer == 300 || messyMemory_StateTimer == 210) {
                switch (GwPlayer[pid].cpu_difficulty) {
                    case 0:
                        if (rand8() < 250) {
                            cur->plan = 3;
                        }
                        break;
                    case 1:
                        if (rand8() < 200) {
                            cur->plan = 3;
                        }
                        break;
                    case 2:
                        if (rand8() < 150) {
                            cur->plan = 3;
                        }
                        break;
                    case 3:
                        if (rand8() < 50) {
                            cur->plan = 3;
                        }
                        break;
                }
            }
        }
        if (cur->plan == 5) {
            switch (GwPlayer[pid].cpu_difficulty) {
                case 0:
                    if (rand8() < 250) {
                        cur->plan = 6;
                    }
                    break;
                case 1:
                    if (rand8() < 250) {
                        cur->plan = 6;
                    }
                    break;
                case 2:
                    if (rand8() < 250) {
                        cur->plan = 6;
                    }
                    break;
                case 3:
                    if (rand8() < 250) {
                        cur->plan = 6;
                    }
                    break;
            }
        }
    }
    if (cur->plan == 1 || cur->plan == 3 || cur->plan == 6) {
        switch (messyMemory_CurtainState[pid]) {
            case 0:
                messyMemory_CurtainState[pid] = 1;
                cur->plan++;
                cur->step = 0;
                break;
            case 1:
                messyMemory_CurtainState[pid] = 2;
                cur->plan++;
                cur->step = 0;
                break;
        }
    }
    if (messyMemory_CurtainState[pid] != 0) {
        return;
    }
    free = 1;
    hit = 0;
    messyMemory_CursorAlpha[obj->work[0]] = 0xFF;
    for (i = 0; i < 10; i++) {
        a = messyMemory_BoardSpots[i].x + messyMemory_BoardOrigin[pid].x;
        if (a - 7.0f <= cur->x && cur->x <= a + 7.0f) {
            if (messyMemory_BoardSpots[i].y + messyMemory_BoardOrigin[pid].y - 15.0f <= cur->y && cur->y <= messyMemory_BoardSpots[i].y + messyMemory_BoardOrigin[pid].y + 6.0f) {
                free = 0;
            }
        }
    }
    for (i = 10; i < 20; i++) {
        a = messyMemory_BoardSpots[i].x + messyMemory_BoardOrigin[pid].x;
        if (a - 7.0f <= cur->x && cur->x <= a + 7.0f) {
            if (messyMemory_BoardSpots[i].y + messyMemory_BoardOrigin[pid].y - 7.0f <= cur->y && cur->y <= messyMemory_BoardSpots[i].y + messyMemory_BoardOrigin[pid].y + 6.0f) {
                free = 0;
            }
        }
    }
    if (messyMemory_HoldingF[pid] == 1) {
        for (k = 0; k < 10; k++) {
            row = pid * 10 + 8;
            cell = &messyMemory_Slots[k + row];
            o = cell->obj;
            if (cur->x == cell->x && cur->y == cell->y) {
                for (i = 0; i < 10; i++) {
                    cell2 = &messyMemory_Slots[i + row];
                    if (o->work[1] * 10 + o->work[0] != cell2->obj->work[1] * 10 + cell2->obj->work[0]) {
                        for (m = 0; m < 20; m++) {
                            if (messyMemory_BoardSpots[m].x + messyMemory_BoardOrigin[pid].x <= cell2->x && cell2->x <= messyMemory_BoardSpots[m].x + messyMemory_BoardOrigin[pid].x) {
                                if (m < 10) {
                                    if (cell2->x - 7.0f <= cur->x && cur->x <= cell2->x + 7.0f && cell2->y - 15.0f <= cur->y && cur->y <= cell2->y + 6.0f) {
                                        hit = 1;
                                    }
                                } else {
                                    if (cell2->x - 7.0f <= cur->x && cur->x <= cell2->x + 7.0f && cell2->y - 7.0f <= cur->y && cur->y <= cell2->y + 6.0f) {
                                        hit = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (free | hit) {
        messyMemory_CursorAlpha[obj->work[0]] = 0x96;
    }
    if (cur->plan == 0) {
        switch (cur->step) {
            case 0:
                r = rand8() % 10;
                cell = &messyMemory_Slots[r + 8 + pid * 10];
                if (messyMemory_BoardOrigin[pid].y + 80.0f < cell->y) {
                    cur->piece = r;
                    cur->targetX = cell->x;
                    cur->targetY = cell->y;
                    cur->step = 1;
                }
                if (cur->step != 1 && messyMemory_CpuKnows[pid][r] == 0 && messyMemory_StateTimer >= 451) {
                    cur->piece = r;
                    cur->targetX = cell->x;
                    cur->targetY = cell->y;
                    cur->step = 10;
                }
                break;
            case 10:
                MM_STEER(cur);
                cell = &messyMemory_Slots[cur->piece + 8 + pid * 10];
                if (cell->x - 5.0f <= cur->x && cur->x <= cell->x + 5.0f && cell->y - 5.0f <= cur->y && cur->y <= cell->y + 5.0f) {
                    cur->step = 0;
                }
                break;
            case 9:
                for (k = 0; k < 10; k++) {
                    if (k != cur->piece) {
                        cell = &messyMemory_Slots[k + 8 + pid * 10];
                        if (messyMemory_BoardOrigin[pid].y + 80.0f < cell->y) {
                            cur->piece = k;
                            cur->targetX = cell->x;
                            cur->targetY = cell->y;
                            cur->step = 1;
                        }
                    }
                }
                if (cur->step != 1) {
                    cur->step = 0;
                }
                break;
            case 1:
                MM_STEER(cur);
                cell = &messyMemory_Slots[cur->piece + 8 + pid * 10];
                if (cell->x - 5.0f <= cur->x && cur->x <= cell->x + 5.0f && cell->y - 5.0f <= cur->y && cur->y <= cell->y + 5.0f) {
                    messyMemory_HeldF[pid * 10 + cur->piece] = 1;
                    messyMemory_CursorFrame[obj->work[0]] = 1;
                    HuAudFXPlayPlayerChecked(messyMemory_PickSound, obj->work[0]);
                    messyMemory_HoldingF[pid] = 1;
                    if (messyMemory_CpuKnows[pid][cur->piece] == 1) {
                        cur->step = 2;
                    } else {
                        cur->step = 3;
                    }
                }
                break;
            case 2:
                o = messyMemory_Slots[cur->piece + 8 + pid * 10].obj;
                for (k = 0; k < 10; k++) {
                    if (messyMemory_Answer[k] == o->work[0]) {
                        cur->targetX = messyMemory_BoardSpots[k].x + messyMemory_BoardOrigin[pid].x;
                        cur->targetY = messyMemory_BoardSpots[k].y + messyMemory_BoardOrigin[pid].y;
                        cur->spot = k;
                        cur->step = 4;
                    }
                }
                break;
            case 3:
                cell = &messyMemory_Slots[cur->piece + 8 + pid * 10];
                o = cell->obj;
                r = rand8() % 10;
                found = 0;
                for (k = 0; k < 10; k++) {
                    cell2 = &messyMemory_Slots[k + 8 + pid * 10];
                    if (messyMemory_BoardSpots[r].x + messyMemory_BoardOrigin[pid].x == cell2->x && messyMemory_BoardSpots[r].y + messyMemory_BoardOrigin[pid].y == cell2->y) {
                        found = 1;
                    }
                }
                for (k = 0; k < 10; k++) {
                    if (messyMemory_CpuKnows[pid][k] == 1 && messyMemory_Answer[r] == k) {
                        found = 1;
                    }
                }
                if (!found && messyMemory_Answer[r] != o->work[0]) {
                    cur->targetX = messyMemory_BoardSpots[r].x + messyMemory_BoardOrigin[pid].x;
                    cur->targetY = messyMemory_BoardSpots[r].y + messyMemory_BoardOrigin[pid].y;
                    cur->spot = r;
                    cur->step = 4;
                    cur->tries = 0;
                }
                if (!found && messyMemory_Answer[r] == o->work[0] && cur->solved >= 6) {
                    cur->targetX = messyMemory_BoardSpots[10].x + messyMemory_BoardOrigin[pid].x;
                    cur->targetY = messyMemory_BoardSpots[10].y + messyMemory_BoardOrigin[pid].y;
                    cur->spot = r;
                    cur->spot2 = 10;
                    cur->step = 5;
                    cur->tries = 0;
                }
                cur->tries++;
                if (cur->tries >= 50) {
                    cur->tries = 0;
                    cur->step = 9;
                    for (i = 0; i < 20; i++) {
                        if (messyMemory_BoardSpots[i].x + messyMemory_BoardOrigin[pid].x - 7.0f <= cur->x && cur->x <= messyMemory_BoardSpots[i].x + messyMemory_BoardOrigin[pid].x + 7.0f) {
                            if (messyMemory_BoardSpots[i].y + messyMemory_BoardOrigin[pid].y - 7.0f <= cur->y && cur->y <= messyMemory_BoardSpots[i].y + messyMemory_BoardOrigin[pid].y + 6.0f) {
                                messyMemory_HeldF[pid * 10 + cur->piece] = 0;
                                cell->x = messyMemory_BoardSpots[i].x + messyMemory_BoardOrigin[pid].x;
                                cell->y = messyMemory_BoardSpots[i].y + messyMemory_BoardOrigin[pid].y;
                                messyMemory_CursorFrame[obj->work[0]] = 0;
                                HuAudFXPlayPlayerChecked(messyMemory_PlaceSound, obj->work[0]);
                                messyMemory_HoldingF[pid] = 0;
                            }
                        }
                    }
                }
                break;
            case 4:
                MM_STEER(cur);
                if (messyMemory_StateTimer >= 151) {
                    switch (GwPlayer[pid].cpu_difficulty) {
                        case 0:
                            if (rand8() < 30) {
                                cur->step = 8;
                            }
                            break;
                        case 1:
                            if (rand8() < 7) {
                                cur->step = 8;
                            }
                            break;
                        case 2:
                            if (rand8() < 5) {
                                cur->step = 8;
                            }
                            break;
                        case 3:
                            if (rand8() < 3) {
                                cur->step = 8;
                            }
                            break;
                    }
                }
                cell = &messyMemory_Slots[cur->piece + 8 + pid * 10];
                if (cur->targetX - 5.0f <= cur->x && cur->x <= cur->targetX + 5.0f && cur->targetY - 5.0f <= cur->y && cur->y <= cur->targetY + 5.0f) {
                    messyMemory_HeldF[pid * 10 + cur->piece] = 0;
                    messyMemory_CursorFrame[obj->work[0]] = 0;
                    HuAudFXPlayPlayerChecked(messyMemory_PlaceSound, obj->work[0]);
                    messyMemory_HoldingF[pid] = 0;
                    cell->x = messyMemory_BoardSpots[cur->spot].x + messyMemory_BoardOrigin[pid].x;
                    cell->y = messyMemory_BoardSpots[cur->spot].y + messyMemory_BoardOrigin[pid].y;
                    cur->step = 0;
                    cur->solved++;
                }
                break;
            case 8:
                cur->wait++;
                if (cur->wait % 10 == 0) {
                    cur->moveX = 0.0f;
                    cur->moveY = 0.0f;
                    r = rand8();
                    if (r % 2 == 0) {
                        cur->moveX = 1.0f;
                    }
                    if (r % 2 == 1) {
                        cur->moveX = 2.0f;
                    }
                    if (r % 3 == 0) {
                        cur->moveY = 1.0f;
                    }
                    if (r % 3 == 1) {
                        cur->moveY = 2.0f;
                    }
                }
                if (cur->wait >= 31) {
                    cur->wait = 0;
                    cur->step = 4;
                }
                break;
            case 5:
                MM_STEER(cur);
                cell = &messyMemory_Slots[cur->piece + 8 + pid * 10];
                if (cur->targetX - 5.0f <= cur->x && cur->x <= cur->targetX + 5.0f && cur->targetY - 5.0f <= cur->y && cur->y <= cur->targetY + 5.0f) {
                    messyMemory_HeldF[pid * 10 + cur->piece] = 0;
                    messyMemory_CursorFrame[obj->work[0]] = 0;
                    HuAudFXPlayPlayerChecked(messyMemory_PlaceSound, obj->work[0]);
                    messyMemory_HoldingF[pid] = 0;
                    cell->x = messyMemory_BoardSpots[cur->spot2].x + messyMemory_BoardOrigin[pid].x;
                    cell->y = messyMemory_BoardSpots[cur->spot2].y + messyMemory_BoardOrigin[pid].y;
                    cur->step = 6;
                }
                break;
            case 6:
                r = rand8() % 10;
                cell = &messyMemory_Slots[r + 8 + pid * 10];
                if (cell->y < messyMemory_BoardOrigin[pid].y + 80.0f && messyMemory_CpuKnows[pid][r] != 1) {
                    cur->piece = r;
                    cur->targetX = cell->x;
                    cur->targetY = cell->y;
                    cur->step = 7;
                }
                break;
            case 7:
                MM_STEER(cur);
                cell = &messyMemory_Slots[cur->piece + 8 + pid * 10];
                if (cell->x - 5.0f <= cur->x && cur->x <= cell->x + 5.0f && cell->y - 5.0f <= cur->y && cur->y <= cell->y + 5.0f) {
                    messyMemory_HeldF[pid * 10 + cur->piece] = 1;
                    messyMemory_CursorFrame[obj->work[0]] = 1;
                    HuAudFXPlayPlayerChecked(messyMemory_PickSound, obj->work[0]);
                    messyMemory_HoldingF[pid] = 1;
                    cur->targetX = messyMemory_BoardSpots[cur->spot].x + messyMemory_BoardOrigin[pid].x;
                    cur->targetY = messyMemory_BoardSpots[cur->spot].y + messyMemory_BoardOrigin[pid].y;
                    cur->step = 4;
                    cur->solved--;
                }
                break;
        }
    }
    if (cur->plan == 4) {
        switch (cur->step) {
            case 0:
                r = rand8() % 10;
                cell = &messyMemory_Slots[r + 8 + pid * 10];
                if (cell->y < messyMemory_BoardOrigin[pid].y + 80.0f) {
                    cur->piece = r;
                    cur->savedX = cur->targetX = cell->x;
                    cur->savedY = cur->targetY = cell->y;
                    cur->step = 1;
                }
                break;
            case 1:
                MM_STEER(cur);
                cell = &messyMemory_Slots[cur->piece + 8 + pid * 10];
                if (cell->x - 5.0f <= cur->x && cur->x <= cell->x + 5.0f && cell->y - 5.0f <= cur->y && cur->y <= cell->y + 5.0f) {
                    messyMemory_HeldF[pid * 10 + cur->piece] = 1;
                    messyMemory_CursorFrame[obj->work[0]] = 1;
                    HuAudFXPlayPlayerChecked(messyMemory_PickSound, obj->work[0]);
                    messyMemory_HoldingF[pid] = 1;
                    cur->solved--;
                    cur->step = 2;
                }
                break;
            case 2:
                r = rand8() % 10;
                cur->targetX = messyMemory_BoardSpots[r + 10].x + messyMemory_BoardOrigin[pid].x;
                cur->targetY = messyMemory_BoardSpots[r + 10].y + messyMemory_BoardOrigin[pid].y;
                cur->spot = r + 10;
                cur->step = 3;
                break;
            case 3:
                MM_STEER(cur);
                cell = &messyMemory_Slots[cur->piece + 8 + pid * 10];
                if (cur->targetX - 5.0f <= cur->x && cur->x <= cur->targetX + 5.0f && cur->targetY - 5.0f <= cur->y && cur->y <= cur->targetY + 5.0f) {
                    messyMemory_HeldF[pid * 10 + cur->piece] = 0;
                    messyMemory_CursorFrame[obj->work[0]] = 0;
                    HuAudFXPlayPlayerChecked(messyMemory_PlaceSound, obj->work[0]);
                    messyMemory_HoldingF[pid] = 0;
                    cell->x = messyMemory_BoardSpots[cur->spot].x + messyMemory_BoardOrigin[pid].x;
                    cell->y = messyMemory_BoardSpots[cur->spot].y + messyMemory_BoardOrigin[pid].y;
                    cur->step = 4;
                }
                break;
            case 4:
                r = rand8() % 10;
                cell = &messyMemory_Slots[r + 8 + pid * 10];
                if (cell->y < messyMemory_BoardOrigin[pid].y + 80.0f) {
                    cur->piece = r;
                    cur->targetX = cell->x;
                    cur->targetY = cell->y;
                    cur->step = 5;
                }
                break;
            case 5:
                MM_STEER(cur);
                cell = &messyMemory_Slots[cur->piece + 8 + pid * 10];
                if (cell->x - 5.0f <= cur->x && cur->x <= cell->x + 5.0f && cell->y - 5.0f <= cur->y && cur->y <= cell->y + 5.0f) {
                    messyMemory_HeldF[pid * 10 + cur->piece] = 1;
                    messyMemory_CursorFrame[obj->work[0]] = 1;
                    HuAudFXPlayPlayerChecked(messyMemory_PickSound, obj->work[0]);
                    messyMemory_HoldingF[pid] = 1;
                    cur->solved--;
                    cur->step = 6;
                }
                break;
            case 6:
                for (k = 0; k < 10; k++) {
                    if (cur->savedX == messyMemory_BoardSpots[k].x + messyMemory_BoardOrigin[pid].x && cur->savedY == messyMemory_BoardSpots[k].y + messyMemory_BoardOrigin[pid].y) {
                        cur->targetX = messyMemory_BoardSpots[k].x + messyMemory_BoardOrigin[pid].x;
                        cur->targetY = messyMemory_BoardSpots[k].y + messyMemory_BoardOrigin[pid].y;
                        cur->spot = k;
                        cur->step = 7;
                    }
                }
                break;
            case 7:
                MM_STEER(cur);
                cell = &messyMemory_Slots[cur->piece + 8 + pid * 10];
                if (cur->targetX - 5.0f <= cur->x && cur->x <= cur->targetX + 5.0f && cur->targetY - 5.0f <= cur->y && cur->y <= cur->targetY + 5.0f) {
                    messyMemory_HeldF[pid * 10 + cur->piece] = 0;
                    messyMemory_CursorFrame[obj->work[0]] = 0;
                    HuAudFXPlayPlayerChecked(messyMemory_PlaceSound, obj->work[0]);
                    messyMemory_HoldingF[pid] = 0;
                    cell->x = messyMemory_BoardSpots[cur->spot].x + messyMemory_BoardOrigin[pid].x;
                    cell->y = messyMemory_BoardSpots[cur->spot].y + messyMemory_BoardOrigin[pid].y;
                    cur->step = 8;
                    cur->solved++;
                }
                break;
            case 8:
                for (k = 0; k < 10; k++) {
                    cell = &messyMemory_Slots[k + 8 + pid * 10];
                    if (messyMemory_BoardOrigin[pid].y + 80.0f < cell->y) {
                        cur->piece = k;
                        cur->targetX = cell->x;
                        cur->targetY = cell->y;
                        cur->step = 9;
                    }
                }
                break;
            case 9:
                MM_STEER(cur);
                cell = &messyMemory_Slots[cur->piece + 8 + pid * 10];
                if (cell->x - 5.0f <= cur->x && cur->x <= cell->x + 5.0f && cell->y - 5.0f <= cur->y && cur->y <= cell->y + 5.0f) {
                    messyMemory_HeldF[pid * 10 + cur->piece] = 1;
                    messyMemory_CursorFrame[obj->work[0]] = 1;
                    HuAudFXPlayPlayerChecked(messyMemory_PickSound, obj->work[0]);
                    messyMemory_HoldingF[pid] = 1;
                    cur->step = 10;
                }
                break;
            case 10:
                for (k = 0; k < 10; k++) {
                    found = 0;
                    for (i = 0; i < 10; i++) {
                        cell2 = &messyMemory_Slots[i + 8 + pid * 10];
                        if (messyMemory_BoardSpots[k].x + messyMemory_BoardOrigin[pid].x == cell2->x && messyMemory_BoardSpots[k].y + messyMemory_BoardOrigin[pid].y == cell2->y) {
                            found = 1;
                        }
                    }
                    if (!found) {
                        cur->targetX = messyMemory_BoardSpots[k].x + messyMemory_BoardOrigin[pid].x;
                        cur->targetY = messyMemory_BoardSpots[k].y + messyMemory_BoardOrigin[pid].y;
                        cur->spot = k;
                        cur->step = 11;
                    }
                }
                break;
            case 11:
                MM_STEER(cur);
                cell = &messyMemory_Slots[cur->piece + 8 + pid * 10];
                if (cur->targetX - 5.0f <= cur->x && cur->x <= cur->targetX + 5.0f && cur->targetY - 5.0f <= cur->y && cur->y <= cur->targetY + 5.0f) {
                    messyMemory_HeldF[pid * 10 + cur->piece] = 0;
                    messyMemory_CursorFrame[obj->work[0]] = 0;
                    HuAudFXPlayPlayerChecked(messyMemory_PlaceSound, obj->work[0]);
                    messyMemory_HoldingF[pid] = 0;
                    cell->x = messyMemory_BoardSpots[cur->spot].x + messyMemory_BoardOrigin[pid].x;
                    cell->y = messyMemory_BoardSpots[cur->spot].y + messyMemory_BoardOrigin[pid].y;
                    cur->step = 12;
                    cur->solved++;
                    cur->plan = 5;
                }
                break;
        }
    }
    if (cur->moveX == 1.0f) {
        cur->x -= 2.0f;
        if (cur->x < messyMemory_BoardOrigin[pid].x + 30.0f) {
            cur->x = messyMemory_BoardOrigin[pid].x + 30.0f;
        }
    }
    if (cur->moveX == 2.0f) {
        cur->x += 2.0f;
        if (messyMemory_BoardOrigin[pid].x + 140.0f < cur->x) {
            cur->x = messyMemory_BoardOrigin[pid].x + 140.0f;
        }
    }
    if (cur->moveY == 1.0f) {
        cur->y -= 2.0f;
        if (cur->y < messyMemory_BoardOrigin[pid].y + 20.0f) {
            cur->y = messyMemory_BoardOrigin[pid].y + 20.0f;
        }
    }
    if (cur->moveY == 2.0f) {
        cur->y += 2.0f;
        if (messyMemory_BoardOrigin[pid].y + 108.0f < cur->y) {
            cur->y = messyMemory_BoardOrigin[pid].y + 108.0f;
        }
    }
}

typedef struct MessyMemoryObjWork {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 player;
} MessyMemoryObjWork;

// Run the CPU hand while the players sort.
void messyMemory_CpuUpdate(omObjData *obj) {
    MessyMemoryObjWork *work = OM_GET_WORK_PTR(obj, MessyMemoryObjWork);
    s32 player = work->player;
    s32 difficulty;

    if (messyMemory_State == MEMORY_SORT) {
        difficulty = GwPlayer[player].cpu_difficulty;
        if (difficulty < 4) {
            if (difficulty >= 0) {
                messyMemory_CpuControl(obj, player);
            }
        }
    }
}

// Show the hand, choose how much a CPU remembers, and move it.
void messyMemory_CursorUpdate(omObjData *obj) {
    u16 player = obj->work[0];
    MessyMemoryObjSlot *slot = &messyMemory_Slots[player];
    s8 count;
    s8 found;
    s8 i;
    s8 j;
    s8 r;

    switch (messyMemory_State) {
        case MEMORY_READY:
            messyMemory_CursorShownF[obj->work[0]] = 1;
            slot->scale += 0.05;
            if (slot->scale > 1.0f) {
                slot->scale = 1.0f;
            }
            if ((GwPlayer[player].stat & 1) && slot->readyF == 0) {
                slot->readyF = 1;
                count = 0;
                r = (rand8() & 0xFF) % 100;
                if (GwPlayer[player].cpu_difficulty == 0) {
                    if (r >= 1 && r < 30) {
                        slot->counter = 0;
                    }
                    if (r >= 30 && r < 80) {
                        slot->counter = 1;
                    }
                    if (r >= 80 && r < 90) {
                        slot->counter = 2;
                    }
                    if (r >= 90 && r < 95) {
                        slot->counter = 3;
                    }
                    if (r >= 95 && r < 98) {
                        slot->counter = 4;
                    }
                    if (r >= 98 && r < 100) {
                        slot->counter = 5;
                    }
                }
                if (GwPlayer[player].cpu_difficulty == 1) {
                    if (r >= 1 && r < 10) {
                        slot->counter = 0;
                    }
                    if (r >= 10 && r < 40) {
                        slot->counter = 1;
                    }
                    if (r >= 40 && r < 65) {
                        slot->counter = 2;
                    }
                    if (r >= 65 && r < 85) {
                        slot->counter = 3;
                    }
                    if (r >= 85 && r < 95) {
                        slot->counter = 4;
                    }
                    if (r >= 95 && r < 100) {
                        slot->counter = 5;
                    }
                }
                if (GwPlayer[player].cpu_difficulty == 2) {
                    if (r >= 0 && r < 10) {
                        slot->counter = 1;
                    }
                    if (r >= 10 && r < 30) {
                        slot->counter = 2;
                    }
                    if (r >= 30 && r < 55) {
                        slot->counter = 3;
                    }
                    if (r >= 55 && r < 80) {
                        slot->counter = 4;
                    }
                    if (r >= 80 && r < 95) {
                        slot->counter = 5;
                    }
                    if (r >= 95 && r < 100) {
                        slot->counter = 7;
                    }
                }
                if (GwPlayer[player].cpu_difficulty == 3) {
                    if (r >= 1 && r < 5) {
                        slot->counter = 2;
                    }
                    if (r >= 5 && r < 15) {
                        slot->counter = 3;
                    }
                    if (r >= 15 && r < 30) {
                        slot->counter = 4;
                    }
                    if (r >= 30 && r < 80) {
                        slot->counter = 5;
                    }
                    if (r >= 80 && r < 100) {
                        slot->counter = 7;
                    }
                }
                for (j = 0; j < 10; j++) {
                    for (i = 0; i < 10; i++) {
                        if (messyMemory_SpotPiece[i] == j) {
                            messyMemory_CpuKnows[player][messyMemory_SpotPiece[i]] = 1;
                        }
                    }
                }
                for (j = 9; j >= 0; j--) {
                    found = 0;
                    if (count >= slot->counter) {
                        break;
                    }
                    for (i = 0; i < 10; i++) {
                        if (messyMemory_SpotPiece[i] == j) {
                            found = 1;
                        }
                    }
                    if (found == 0) {
                        if (messyMemory_CpuKnows[player][j] != 1) {
                            messyMemory_CpuKnows[player][j] = 1;
                            count++;
                        }
                    }
                }
            }
            break;
        case MEMORY_SORT:
            if (messyMemory_StateTimer > 0) {
                if (GwPlayer[player].stat & 1) {
                    messyMemory_CpuUpdate(obj);
                } else {
                    messyMemory_CursorControl(obj);
                }
            }
            break;
        case MEMORY_CURTAINS_OPEN:
            slot->scale -= 0.03;
            if (slot->scale <= 0.05f) {
                slot->scale = 0.05f;
                messyMemory_CursorShownF[obj->work[0]] = 0;
            }
            break;
    }
}

extern s32 messyMemory_CursorFiles[][2];
extern HuSprite_Unk84_Struct *messyMemory_CursorSprs[];
extern u8 messyMemory_CursorAlpha[];
extern u8 messyMemory_CursorShownF[];
void messyMemory_CursorsDraw(Gfx **, s32, s32);
void messyMemory_CursorUpdate(omObjData *);

// Create one player's hand.
void messyMemory_CursorInit(omObjData *obj) {
    MessyMemoryObjSlot *slot;
    s16 i;
    s32 chr = GwPlayer[obj->work[0]].chr;

    slot = &messyMemory_Slots[obj->work[0]];

    slot->sprFile = espFileLoad(messyMemory_CursorFiles[chr][0]);
    messyMemory_CursorSprs[obj->work[0]] = HuSprResGet(slot->sprFile);
    for (i = 0; i < 4; i++) {
        if (obj->work[0] == i) {
            slot->x = messyMemory_BoardOrigin[obj->work[0]].x + 88.0f;
            slot->y = messyMemory_BoardOrigin[obj->work[0]].y + 63.0f;
        }
    }
    slot->scaleX = slot->scaleY = slot->scale = 0.1f;
    messyMemory_CursorAlpha[obj->work[0]] = 0xFF;
    messyMemory_CursorShownF[obj->work[0]] = 0;
    if (obj->work[0] == 3) {
        Hu3DModelCameraSet(Hu3DHookFuncCreate(0, messyMemory_CursorsDraw, 2), 1);
    }
    obj->func = messyMemory_CursorUpdate;
}

// Create the four hands.
void messyMemory_CursorsCreate(void) {
    u16 type;
    s16 i;
    omObjData *obj;
    MessyMemoryObjSlot *slot;

    for (i = 0; i < 4; i++) {
        switch (i) {
            case 0:
                type = 0;
                break;
            case 1:
                type = 1;
                break;
            case 2:
                type = 2;
                break;
            case 3:
                type = 3;
                break;
            default:
                type = 0;
                break;
        }
        slot = &messyMemory_Slots[i];
        obj = omAddObj(150, 4, 1, -1, messyMemory_CursorInit);
        obj->work[0] = type;
        slot->obj = obj;
    }
}

// The characters walk off, come back and react to the result.
void messyMemory_CharaUpdate(omObjData *obj) {
    MessyMemoryObjSlot *slot;
    MessyMemoryObjSlot *s;
    HmfModel *m;
    s16 i;
    s16 found;
    u16 player;

    player = obj->work[0];
    slot = &messyMemory_Charas[obj->work[0]];
    switch (messyMemory_State) {
        case MEMORY_HIDE_PICTURE:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            Hu3DModelAttrChange(obj->model[1], 4, 0);
            break;
        case MEMORY_CHARAS_LEAVE:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            switch (slot->counter) {
                case 0:
                    Hu3DMotionCopy(obj->model[0], obj->motion[2]);
                    slot->counter = 1;
                    break;
                case 1:
                    if (player == 0 || player == 2) {
                        obj->rot.y = messyMemory_AngleAdd(obj->rot.y, 20.0f);
                    } else {
                        obj->rot.y = messyMemory_AngleAdd(obj->rot.y, -20.0f);
                    }
                    if ((s16)obj->rot.y == 180) {
                        slot->counter = 2;
                        obj->rot.y = 180.0f;
                        Hu3DMotionCopy(obj->model[0], obj->motion[0]);
                    }
                    break;
                case 2:
                    slot->piece++;
                    if (slot->piece >= 5) {
                        slot->counter = 3;
                        Hu3DMotionCopy(obj->model[0], obj->motion[5]);
                        CharFXPlayPlayer(0x286, obj->work[0]);
                    }
                    break;
                case 3:
                    if (D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 <= HmfModelData[obj->model[0]].unk40) {
                        slot->counter = 4;
                        Hu3DMotionCopy(obj->model[0], obj->motion[2]);
                        Hu3DMotionAttrChange(obj->model[0], 2, 2);
                    }
                    break;
                case 4:
                    if (player == 0 || player == 2) {
                        obj->rot.y = messyMemory_AngleAdd(obj->rot.y, 15.0f);
                    } else {
                        obj->rot.y = messyMemory_AngleAdd(obj->rot.y, -15.0f);
                    }
                    if ((s16)obj->rot.y == 90 || (s16)obj->rot.y == 270) {
                        slot->counter = 5;
                    }
                    break;
                case 5:
                    obj->trans.x -= messyMemory_CharaWalk[player].x;
                    if (obj->work[0] == 3) {
                        found = 0;
                        for (i = 0; i < 4; i++) {
                            s = &messyMemory_Charas[i];
                            if (abs((s32)s->obj->trans.x) < 651) {
                                found = 1;
                            }
                        }
                        if (found == 0) {
                            messyMemory_DoneState = MEMORY_CHARAS_LEAVE;
                            for (i = 0; i < 4; i++) {
                                s = &messyMemory_Charas[i];
                                Hu3DModelAttrChange(s->obj->model[0], 4, 4);
                            }
                        }
                    }
                    break;
            }
            break;
        case MEMORY_CHECK:
            switch (player) {
                case 0:
                    obj->trans.x = -650.0f;
                    obj->trans.y = -180.0f;
                    obj->trans.z = -1000.0f;
                    obj->rot.y = 90.0f;
                    break;
                case 1:
                    obj->trans.x = 650.0f;
                    obj->trans.y = -180.0f;
                    obj->trans.z = -1000.0f;
                    obj->rot.y = 270.0f;
                    break;
                case 2:
                    obj->trans.x = -650.0f;
                    obj->trans.y = -435.0f;
                    obj->trans.z = -610.0f;
                    obj->rot.y = 90.0f;
                    break;
                case 3:
                    obj->trans.x = 650.0f;
                    obj->trans.y = -435.0f;
                    obj->trans.z = -610.0f;
                    obj->rot.y = 270.0f;
                    break;
            }
            obj->rot.x = 0.0f;
            obj->rot.z = 0.0f;
            Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
            slot->counter = 0;
            break;
        case MEMORY_CHARAS_ENTER:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            switch (slot->counter) {
                case 0:
                    obj->trans.x += messyMemory_CharaWalk[player].x;
                    if (slot->step >= 8) {
                        if (messyMemory_StepSounds[obj->work[0]] != -1) {
                            HuAudFXStop(messyMemory_StepSounds[obj->work[0]]);
                        }
                        messyMemory_StepSounds[obj->work[0]] = CharFXPlayPlayer(messyMemory_StepSound, obj->work[0]);
                        slot->step = 0;
                    } else {
                        slot->step++;
                    }
                    if (abs((s32)obj->trans.x) <= abs((s32)messyMemory_CharaWalk[player].y)) {
                        obj->trans.x = messyMemory_CharaWalk[player].y;
                        slot->counter = 1;
                        Hu3DMotionCopy(obj->model[0], obj->motion[1]);
                    }
                    break;
                case 1:
                    if (obj->rot.y >= 270.0f) {
                        obj->rot.y = messyMemory_AngleAdd(obj->rot.y, 15.0f);
                    } else if (obj->rot.y <= 90.0f) {
                        obj->rot.y = messyMemory_AngleAdd(obj->rot.y, -15.0f);
                    }
                    if ((s16)obj->rot.y == 0) {
                        slot->counter = 2;
                        Hu3DMotionCopy(obj->model[0], obj->motion[0]);
                        if (player == 3) {
                            messyMemory_DoneState = MEMORY_CHARAS_ENTER;
                        }
                    }
                    break;
            }
            break;
        case MEMORY_RESULT:
            if (messyMemory_StateTimer >= 0 && slot->counter == 2) {
                if (messyMemory_ResultKind == 0) {
                    if (player == messyMemory_Ranking[0]) {
                        Hu3DMotionCopy(obj->model[0], obj->motion[3]);
                        CharVoicePlay((messyMemory_ChrVoiceTbl[GwPlayer[obj->work[0]].chr] << 16) | 0x2F);
                    } else {
                        Hu3DMotionCopy(obj->model[0], obj->motion[4]);
                    }
                }
                if (messyMemory_ResultKind == 1) {
                    if (player == messyMemory_Ranking[0] || player == messyMemory_Ranking[1]) {
                        Hu3DMotionCopy(obj->model[0], obj->motion[3]);
                        CharVoicePlay((messyMemory_ChrVoiceTbl[GwPlayer[obj->work[0]].chr] << 16) | 0x2F);
                    } else {
                        Hu3DMotionCopy(obj->model[0], obj->motion[4]);
                    }
                }
                if (messyMemory_ResultKind == 2) {
                    if (player == messyMemory_Ranking[0] || player == messyMemory_Ranking[1] || player == messyMemory_Ranking[2]) {
                        Hu3DMotionCopy(obj->model[0], obj->motion[3]);
                        CharVoicePlay((messyMemory_ChrVoiceTbl[GwPlayer[obj->work[0]].chr] << 16) | 0x2F);
                    } else {
                        Hu3DMotionCopy(obj->model[0], obj->motion[4]);
                    }
                }
                if (messyMemory_ResultKind == 3) {
                    Hu3DMotionCopy(obj->model[0], obj->motion[3]);
                    CharVoicePlay((messyMemory_ChrVoiceTbl[GwPlayer[obj->work[0]].chr] << 16) | 0x2F);
                }
                if (messyMemory_ResultKind == 4) {
                    Hu3DMotionCopy(obj->model[0], obj->motion[4]);
                }
                slot->counter = 3;
            }
            break;
    }
    if (GwPlayer[obj->work[0]].chr != 5) {
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y - 5.0f, obj->trans.z);
    } else {
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y - 10.0f, obj->trans.z + 30.0f);
    }
}

extern s32 D_800A178C_main[][6];
extern Vec2f messyMemory_CharaStartPos[];
void HuMtxTransF(f32 *, f32, f32, f32);

// Create one player's character.
void messyMemory_CharaInit(omObjData *obj) {
    s32 player = obj->work[0];
    u16 pos = obj->work[0];
    s8 chr = GwPlayer[player].chr;

    obj->model[0] = ModelRead3(D_800A178C_main[chr][0] | D_800A178C_main[chr][1], 0x2A9);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    obj->model[1] = ModelRead(0, 0x14C9);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 15.0f, 0.0f);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 2));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x36));
    MotionRead(obj, 5, HuCharDataIdGet(chr, 0x7A));
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionTimeSet(obj->model[0], 0.0f);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    switch (pos) {
        case 0:
        case 1:
            obj->trans.x = messyMemory_CharaStartPos[pos].x;
            obj->trans.y = -180.0f;
            obj->trans.z = -1000.0f;
            break;
        case 2:
        case 3:
            obj->trans.x = messyMemory_CharaStartPos[pos].x;
            obj->trans.y = -435.0f;
            obj->trans.z = -610.0f;
            break;
    }
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    obj->func = messyMemory_CharaUpdate;
}

// Create the four characters.
void messyMemory_CharasCreate(void) {
    u16 type;
    s16 i;
    omObjData *obj;
    MessyMemoryObjSlot *slot;

    for (i = 0; i < 4; i++) {
        switch (i) {
            case 0:
                type = 0;
                break;
            case 1:
                type = 1;
                break;
            case 2:
                type = 2;
                break;
            case 3:
                type = 3;
                break;
            default:
                type = 0;
                break;
        }
        slot = &messyMemory_Charas[i];
        obj = omAddObj(850, 9, 60, -1, messyMemory_CharaInit);
        obj->work[0] = type;
        slot->obj = obj;
    }
}

// Deal the pieces, hide the answer, carry held pieces and check them.
void messyMemory_PieceUpdate(omObjData *obj) {
    MessyMemoryObjSlot *slot;
    MessyMemoryObjSlot *other;
    u8 i;
    u8 r;
    u8 found;
    s32 d0;
    s32 d1;
    s32 idx;
    s32 idx0;
    s32 idx5;
    s32 idx10;
    MessyMemoryObjSlot *src;

    idx0 = obj->work[1] * 10 + 8;
    slot = &messyMemory_Slots[idx0 + obj->work[0]];
    switch (messyMemory_State) {
        case MEMORY_TOADS_IN:
            messyMemory_PieceTotal = 7;
            break;
        case MEMORY_TOADS_OUT:
            if (obj->work[1] == 4 && messyMemory_PickedPieces[obj->work[0]] == 10 && messyMemory_PiecesDealt < messyMemory_PieceTotal) {
                r = rand8() % 10;
                if (r != messyMemory_PickedPieces[0] && r != messyMemory_PickedPieces[1] && r != messyMemory_PickedPieces[2] && r != messyMemory_PickedPieces[3] && r != messyMemory_PickedPieces[4] && r != messyMemory_PickedPieces[5] && r != messyMemory_PickedPieces[6] && r != messyMemory_PickedPieces[7] && r != messyMemory_PickedPieces[8] && r != messyMemory_PickedPieces[9]) {
                    messyMemory_PickedPieces[obj->work[0]] = r;
                    messyMemory_PiecesDealt++;
                    for (i = 0; i < 10; i++) {
                        if (r == i) {
                            slot->x = messyMemory_PictureSpots[r + 10].x;
                            slot->y = messyMemory_PictureSpots[r + 10].y;
                        }
                    }
                }
            }
            if (messyMemory_PiecesDealt < messyMemory_PieceTotal) {
                break;
            }
            if (obj->work[1] == 4) {
                espPriSet(slot->sprite, 0x1111);
                espPosSet(slot->sprite, slot->x, slot->y);
            }
            for (i = 0; i < 10; i++) {
                u8 j;

                slot = &messyMemory_AnswerSlots[i];
                obj = slot->obj;
                for (j = 0; j < 20; j++) {
                    if (slot->x == messyMemory_PictureSpots[j].x && slot->y == messyMemory_PictureSpots[j].y) {
                        messyMemory_SpotPiece[j] = obj->work[0];
                    }
                }
            }
            break;
        case MEMORY_DEAL:
            if (obj->work[1] == 4) {
                espAttrReset(slot->sprite, 0x4000);
            }
            if (obj->work[1] < 4) {
                for (i = 0; i < 20; i++) {
                    if (messyMemory_SpotPiece[i] == obj->work[0]) {
                        slot->x = messyMemory_BoardSpots[i].x + messyMemory_BoardOrigin[obj->work[1]].x;
                        slot->y = messyMemory_BoardSpots[i].y + messyMemory_BoardOrigin[obj->work[1]].y;
                        espPosSet(slot->sprite, slot->x, slot->y);
                        espScaleSet(slot->sprite, slot->scaleX, slot->scaleY);
                        if (i < 15) {
                            espPriSet(slot->sprite, 0xDDDD);
                        } else {
                            espPriSet(slot->sprite, 0xBBBB);
                        }
                    }
                }
                if (obj->work[1] * 10 + obj->work[0] == 39) {
                    messyMemory_DoneState = MEMORY_DEAL;
                }
            }
            break;
        case MEMORY_HIDE_PICTURE:
            if (obj->work[1] == 4) {
                idx5 = obj->work[0] + 48;
                slot = &messyMemory_Slots[idx5];
                for (i = 0; i < 20; i++) {
                    if (slot->x == messyMemory_PictureSpots[i].x && slot->y == messyMemory_PictureSpots[i].y) {
                        messyMemory_FlySpeed[obj->work[0]][0] = messyMemory_SpotSpread[i].x * 2;
                        messyMemory_FlySpeed[obj->work[0]][1] = messyMemory_SpotSpread[i].y * 2;
                    }
                }
                slot->x += messyMemory_FlySpeed[obj->work[0]][0];
                slot->y += messyMemory_FlySpeed[obj->work[0]][1];
                espPosSet(slot->sprite, slot->x, slot->y);
                slot->scaleX = slot->scaleY = messyMemory_PictureScale;
                espScaleSet(slot->sprite, slot->scaleX, slot->scaleY);
                if (slot->scaleX <= 0.01 || slot->scaleY <= 0.01) {
                    espDispOff(slot->sprite);
                    for (i = 0; i < 10; i++) {
                        if (obj->work[0] == messyMemory_Answer[i]) {
                            slot->x = messyMemory_PictureSpots[i].x;
                            slot->y = messyMemory_PictureSpots[i].y;
                        }
                    }
                    for (i = 0; i < 20; i++) {
                        if (slot->x == messyMemory_PictureSpots[i].x && slot->y == messyMemory_PictureSpots[i].y) {
                            messyMemory_FlySpeed[obj->work[0]][0] = -messyMemory_SpotSpread[i].x;
                            messyMemory_FlySpeed[obj->work[0]][1] = -messyMemory_SpotSpread[i].y;
                            slot->x = 160.0f;
                            slot->y = 120.0f;
                        }
                    }
                }
            }
            break;
        case MEMORY_SORT:
            if (obj->work[1] < 4) {
                switch (messyMemory_HeldF[obj->work[1] * 10 + obj->work[0]]) {
                    case 0:
                        espPriSet(slot->sprite, 0xDDDD);
                        for (i = 15; i < 21; i++) {
                            if (slot->x == messyMemory_BoardSpots[i].x + messyMemory_BoardOrigin[obj->work[1]].x && slot->y == messyMemory_BoardSpots[i].y + messyMemory_BoardOrigin[obj->work[1]].y) {
                                espPriSet(slot->sprite, 0xBBBB);
                            }
                        }
                        break;
                    case 1:
                        src = &messyMemory_Slots[obj->work[1]];
                        slot->x = src->x;
                        slot->y = src->y;
                        espPriSet(slot->sprite, 0xAAAA);
                        break;
                }
                espPosSet(slot->sprite, slot->x, slot->y);
                espScaleSet(slot->sprite, slot->scaleX, slot->scaleY);
            }
            break;
        case MEMORY_TIME_UP:
            if (obj->work[1] < 4) {
                if (messyMemory_HeldF[obj->work[1] * 10 + obj->work[0]] == 1) {
                    idx10 = obj->work[1] * 10 + 86;
                    other = &messyMemory_Slots[idx10 + obj->work[0]];
                    if (messyMemory_BoardOrigin[obj->work[1]].y + 93.0f <= slot->y) {
                        for (i = 1; i < 4; i++) {
                            d0 = abs((s32)(messyMemory_BoardOrigin[obj->work[1]].x + messyMemory_DropSpots[slot->step].x - slot->x));
                            d1 = abs((s32)(messyMemory_BoardOrigin[obj->work[1]].x + messyMemory_DropSpots[i].x - slot->x));
                            if (d1 < d0) {
                                slot->step = i;
                            }
                        }
                        slot->x = messyMemory_BoardOrigin[obj->work[1]].x + messyMemory_DropSpots[slot->step].x;
                        slot->y = messyMemory_BoardOrigin[obj->work[1]].y + messyMemory_DropSpots[slot->step].y;
                        espPriSet(other->sprite, 0xABBB);
                    }
                    if (slot->y < messyMemory_BoardOrigin[obj->work[1]].y + 93.0f) {
                        if (slot->x <= messyMemory_BoardOrigin[obj->work[1]].x + 80.0f && slot->piece == 0) {
                            slot->scale = 2.0f;
                            slot->piece = 1;
                        }
                        if (messyMemory_BoardOrigin[obj->work[1]].x + 80.0f < slot->x && slot->piece == 0) {
                            slot->scale = -2.0f;
                            slot->piece = 1;
                        }
                        slot->targetX += 0.5f;
                        slot->x += slot->scale;
                        slot->y += slot->targetX;
                        espPriSet(slot->sprite, 0xCDDD);
                        espPriSet(other->sprite, 0xCDEE);
                    }
                    if (messyMemory_BoardOrigin[obj->work[1]].y + 93.0f <= slot->y) {
                        messyMemory_HeldF[obj->work[1] * 10 + obj->work[0]] = 0;
                        espDispOn(other->sprite);
                        espPosSet(other->sprite, slot->x, slot->y + 1.0f);
                    }
                }
                found = 0;
                for (i = 0; i < 40; i++) {
                    if (messyMemory_HeldF[i] == 1) {
                        found = 1;
                    }
                }
                if (found == 0) {
                    messyMemory_DoneState = MEMORY_TIME_UP;
                }
                espPosSet(slot->sprite, slot->x, slot->y);
            }
            break;
        case MEMORY_CURTAINS_OPEN:
            if (obj->work[1] == 4) {
                slot->x = 160.0f;
                slot->y = 120.0f;
            }
            break;
        case MEMORY_SHOW_PICTURE:
            if (obj->work[1] == 4) {
                idx = obj->work[0] + 48;
                slot = &messyMemory_Slots[idx];
                slot->x += messyMemory_FlySpeed[obj->work[0]][0];
                slot->y += messyMemory_FlySpeed[obj->work[0]][1];
                espPosSet(slot->sprite, slot->x, slot->y);
                slot->scaleX = slot->scaleY = messyMemory_PictureScale;
                espScaleSet(slot->sprite, slot->scaleX, slot->scaleY);
                espDispOn(slot->sprite);
            }
            break;
        case MEMORY_CHECK:
            if (obj->work[1] < 4) {
                if (slot->y < messyMemory_BoardOrigin[obj->work[1]].y + 80.0f) {
                    espPriSet(slot->sprite, 0xDDDD);
                    if (messyMemory_Answer[messyMemory_CheckNo] == obj->work[0]) {
                        for (i = 0; i < 10; i++) {
                            if (slot->x == messyMemory_BoardSpots[i].x + messyMemory_BoardOrigin[obj->work[1]].x && slot->y == messyMemory_BoardSpots[i].y + messyMemory_BoardOrigin[obj->work[1]].y) {
                                messyMemory_SpotPiece[i] = obj->work[0];
                                if (messyMemory_Answer[i] == messyMemory_SpotPiece[i]) {
                                    espPriSet(slot->sprite, 0x1111);
                                    if (slot->counter == 0) {
                                        messyMemory_Scores[obj->work[1]]++;
                                        slot->counter = 1;
                                    }
                                    slot->scaleX = slot->scaleY = messyMemory_PulseScale;
                                    espScaleSet(slot->sprite, slot->scaleX, slot->scaleY);
                                }
                            }
                        }
                    }
                }
            }
            if (obj->work[1] == 4) {
                espPriSet(slot->sprite, 0x3333);
                if (messyMemory_Answer[messyMemory_CheckNo] == obj->work[0]) {
                    espPriSet(slot->sprite, 0x1111);
                    slot->scaleX = slot->scaleY = messyMemory_PictureScale;
                    espScaleSet(slot->sprite, slot->scaleX, slot->scaleY);
                }
            }
            break;
    }
}

typedef struct MessyMemorySprite {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 file;
} MessyMemorySprite;

extern MessyMemorySprite messyMemory_SmallPieceFiles[];
extern MessyMemorySprite messyMemory_BigPieceFiles[];
extern s32 messyMemory_PieceFiles[];

// Create one piece sprite; row 4 is the picture to remember.
void messyMemory_PieceInit(omObjData *obj) {
    MessyMemoryObjSlot *slot;
    s32 index;
    s16 i;
    u8 n;

    index = obj->work[1] * 10 + 8;
    index += obj->work[0];
    slot = &messyMemory_Slots[index];
    if (obj->work[1] == 0) {
        for (i = 0; i < 10; i++) {
            if (obj->work[0] == i) {
                messyMemory_PieceFiles[i] = espFileLoad((&messyMemory_SmallPieceFiles[i])->file);
            }
        }
    }
    if (obj->work[1] < 4) {
        for (i = 0; i < 11; i++) {
            if (i == obj->work[0]) {
                slot->sprite = InitEspriteSlot(messyMemory_PieceFiles[i], 0, 0);
            }
        }
    } else {
        for (i = 0; i < 10; i++) {
            if (obj->work[0] == i) {
                slot->sprFile = espFileLoad((&messyMemory_BigPieceFiles[i])->file);
                slot->sprite = InitEspriteSlot(slot->sprFile, 0, 0);
            }
        }
    }
    if (obj->work[1] == 4) {
        n = rand8() % 10;
        while (1) {
            if (n != messyMemory_PickedPieces[0] && n != messyMemory_PickedPieces[1] && n != messyMemory_PickedPieces[2] && n != messyMemory_PickedPieces[3] && n != messyMemory_PickedPieces[4] && n != messyMemory_PickedPieces[5] && n != messyMemory_PickedPieces[6] && n != messyMemory_PickedPieces[7] && n != messyMemory_PickedPieces[8]) {
                messyMemory_PickedPieces[obj->work[0]] = n;
                break;
            }
            n++;
            if (n >= 10) {
                n = 0;
            }
        }
        for (i = 0; i < 10; i++) {
            if (n == i) {
                slot->x = messyMemory_PictureSpots[n].x;
                slot->y = messyMemory_PictureSpots[n].y;
                messyMemory_Answer[n] = obj->work[0];
            }
        }
    }
    slot->scaleY = slot->scaleX = 1.0f;
    espAttrSet(slot->sprite, 0x5008);
    espPosSet(slot->sprite, slot->x, slot->y);
    espScaleSet(slot->sprite, slot->scaleX, slot->scaleY);
    espPriSet(slot->sprite, 0xDDDD);
    if (obj->work[1] == 4) {
        espPriSet(slot->sprite, 0x3333);
    }
    obj->func = messyMemory_PieceUpdate;
}

void messyMemory_PieceInit(omObjData *);

// Create the picture's pieces and every player's set.
void messyMemory_PiecesCreate(void) {
    omObjData *obj;
    MessyMemoryObjSlot *p;
    s16 i;
    s16 j;
    s16 k;
    s32 row;

    for (j = 0; j < 5; j++) {
        for (i = 0; i < 10; i++) {
            row = j * 10 + 8;
            p = &messyMemory_Slots[i + row];
            obj = omAddObj(300, 0, 0, -1, messyMemory_PieceInit);
            for (k = 0; k < 10; k++) {
                if ((s16)(i % 10) == k) {
                    obj->work[0] = i;
                }
            }
            p->obj = obj;
            obj->work[1] = j;
        }
    }
}

void espAttrReset(u16, s32);
void espScaleSet(u16, f32, f32);

// Keep a piece's shadow under it.
void messyMemory_ShadowUpdate(omObjData *obj) {
    MessyMemoryObjSlot *slot;
    MessyMemoryObjSlot *cell;
    s16 i;

    slot = &messyMemory_Slots[obj->work[0] + 86 + obj->work[1] * 10];
    cell = &messyMemory_Slots[obj->work[0] + 8 + obj->work[1] * 10];
    switch (messyMemory_State) {
        case MEMORY_TOADS_OUT:
            if (obj->work[1] == 4) {
                for (i = 0; i < 21; i++) {
                    if (cell->x == messyMemory_PictureSpots[i].x + messyMemory_BoardOrigin[obj->work[1]].x && cell->y == messyMemory_PictureSpots[i].y + messyMemory_BoardOrigin[obj->work[1]].y) {
                        slot->x = cell->x;
                        slot->y = cell->y;
                        espDispOn(slot->sprite);
                        espPosSet(slot->sprite, slot->x, slot->y + 2.0f);
                        if (i < 15) {
                            espPriSet(slot->sprite, 0x4444);
                        } else {
                            espPriSet(slot->sprite, 0x2222);
                        }
                    }
                }
            }
            break;
        case MEMORY_DEAL:
            if (obj->work[1] == 4) {
                espAttrReset(slot->sprite, 0x4000);
            }
            break;
        case MEMORY_HIDE_PICTURE:
            if (obj->work[1] == 4) {
                for (i = 0; i < 20; i++) {
                    if (cell->x == messyMemory_PictureSpots[i].x && cell->y == messyMemory_PictureSpots[i].y) {
                        messyMemory_FlySpeed[obj->work[0]][0] = messyMemory_SpotSpread[i].x * 2.0f;
                        messyMemory_FlySpeed[obj->work[0]][1] = messyMemory_SpotSpread[i].y * 2.0f;
                    }
                }
                slot->x += messyMemory_FlySpeed[obj->work[0]][0];
                slot->y += messyMemory_FlySpeed[obj->work[0]][1];
                espPosSet(slot->sprite, slot->x, slot->y + 2.0f);
                slot->scaleX = slot->scaleY = messyMemory_PictureScale;
                espScaleSet(slot->sprite, slot->scaleX, slot->scaleY);
                if (slot->scaleX <= 0.01 || slot->scaleY <= 0.01) {
                    espDispOff(slot->sprite);
                }
            }
            if (obj->work[1] < 4) {
                for (i = 0; i < 21; i++) {
                    if (cell->x == messyMemory_BoardSpots[i].x + messyMemory_BoardOrigin[obj->work[1]].x && cell->y == messyMemory_BoardSpots[i].y + messyMemory_BoardOrigin[obj->work[1]].y) {
                        slot->x = cell->x;
                        slot->y = cell->y;
                        espDispOn(slot->sprite);
                        espPosSet(slot->sprite, slot->x, slot->y + 1.0f);
                        espDispOn(slot->sprite);
                        if (i < 15) {
                            espPriSet(slot->sprite, 0xEEEE);
                        } else {
                            espPriSet(slot->sprite, 0xCCCC);
                        }
                    }
                }
            }
            break;
        case MEMORY_READY:
            if (obj->work[1] < 4) {
                for (i = 0; i < 21; i++) {
                    if (cell->x == messyMemory_BoardSpots[i].x + messyMemory_BoardOrigin[obj->work[1]].x && cell->y == messyMemory_BoardSpots[i].y + messyMemory_BoardOrigin[obj->work[1]].y) {
                        slot->x = cell->x;
                        slot->y = cell->y;
                        espDispOn(slot->sprite);
                        espPosSet(slot->sprite, slot->x, slot->y + 1.0f);
                        espDispOn(slot->sprite);
                        if (i < 15) {
                            espPriSet(slot->sprite, 0xEEEE);
                        } else {
                            espPriSet(slot->sprite, 0xCCCC);
                        }
                    }
                }
            }
            break;
        case MEMORY_SORT:
        case MEMORY_TIME_UP:
        case MEMORY_CURTAINS_OPEN:
            if (obj->work[1] < 4) {
                for (i = 0; i < 21; i++) {
                    if (cell->x == messyMemory_BoardSpots[i].x + messyMemory_BoardOrigin[obj->work[1]].x && cell->y == messyMemory_BoardSpots[i].y + messyMemory_BoardOrigin[obj->work[1]].y) {
                        slot->x = cell->x;
                        slot->y = cell->y;
                        espDispOn(slot->sprite);
                        espPosSet(slot->sprite, slot->x, slot->y + 1.0f);
                        if (i < 15) {
                            espPriSet(slot->sprite, 0xEEEE);
                        } else {
                            espPriSet(slot->sprite, 0xCCCC);
                        }
                    }
                }
                if (messyMemory_HeldF[obj->work[1] * 10 + obj->work[0]] == 1) {
                    espDispOff(slot->sprite);
                }
            }
            break;
        case MEMORY_SHOW_PICTURE:
            if (obj->work[1] < 4) {
                espPriSet(slot->sprite, 0xEEEE);
            }
            break;
    }
}

// Create one piece's shadow.
void messyMemory_ShadowInit(omObjData *obj) {
    s32 slotNo = obj->work[1] * 10 + 86;
    MessyMemoryObjSlot *slot = &messyMemory_Slots[slotNo + obj->work[0]];
    s32 cardNo = obj->work[1] * 10 + 8;
    MessyMemoryObjSlot *card = &messyMemory_Slots[cardNo + obj->work[0]];
    s16 i;

    if (obj->work[0] == 0 && obj->work[1] == 0) {
        messyMemory_ShadowFile = espFileLoad(0x3E0003);
    }
    slot->sprite = InitEspriteSlot(messyMemory_ShadowFile, 0, 0);
    if (obj->work[1] == 4) {
        slot->scaleY = slot->scaleX = 1.0f;
    } else {
        slot->scaleY = slot->scaleX = 0.5f;
    }
    espDispOff(slot->sprite);
    espPriSet(slot->sprite, 0xEEEE);
    if (obj->work[1] == 4) {
        for (i = 0; i < 21; i++) {
            if (card->x == messyMemory_PictureSpots[i].x + messyMemory_BoardOrigin[obj->work[1]].x && card->y == messyMemory_PictureSpots[i].y + messyMemory_BoardOrigin[obj->work[1]].y) {
                slot->x = card->x;
                slot->y = card->y;
                espPriSet(slot->sprite, 0x4444);
                espDispOn(slot->sprite);
                espPosSet(slot->sprite, slot->x, slot->y + 2.0f);
            }
        }
    }
    espAttrSet(slot->sprite, 0x5000);
    espScaleSet(slot->sprite, slot->scaleX, slot->scaleY);
    obj->func = messyMemory_ShadowUpdate;
}

void messyMemory_ShadowInit(omObjData *);

// Create the shadows.
void messyMemory_ShadowsCreate(void) {
    omObjData *obj;
    MessyMemoryObjSlot *p;
    s16 i;
    s16 j;
    s16 k;
    s32 row;

    for (j = 0; j < 5; j++) {
        for (i = 0; i < 10; i++) {
            row = j * 10 + 86;
            p = &messyMemory_Slots[i + row];
            obj = omAddObj(400, 0, 0, -1, messyMemory_ShadowInit);
            for (k = 0; k < 10; k++) {
                if ((s16)(i % 10) == k) {
                    obj->work[0] = i;
                }
            }
            p->obj = obj;
            obj->work[1] = j;
        }
    }
}

// The Toads run in, pause and run out again.
void messyMemory_ToadUpdate(omObjData *obj) {
    MessyMemoryActor *slot = &messyMemory_Toads[obj->work[0]];
    omObjData *base = messyMemory_Toads[0].obj;

    switch (messyMemory_State) {
        case MEMORY_COUNTDOWN:
            if (obj->work[0] == 0) {
                if (slot->step == 48) {
                    HuAudFXPlay(0x3F0);
                    HuAudFXVolSet(HuAudFXPlay(0x298), 0x73);
                    HuAudSeqPlay(0x4F);
                }
                if (slot->step < 50) {
                    slot->step++;
                }
            }
            break;
        case MEMORY_TOADS_IN:
        case MEMORY_TOADS_OUT:
            switch (obj->work[1]) {
                case 0:
                    obj->trans.z += messyMemory_ToadPaths[obj->work[0]][0];
                    obj->trans.x += messyMemory_ToadPaths[obj->work[0]][1];
                    if (obj->trans.z <= messyMemory_ToadPaths[obj->work[0]][2]) {
                        obj->work[1] = 1;
                        messyMemory_RumbleTimer = 1;
                        if ((obj->work[0] == 4) | (obj->work[0] == 6)) {
                            Hu3DMotionCopy(obj->model[0], base->motion[3]);
                        } else {
                            Hu3DMotionCopy(obj->model[0], base->motion[4]);
                            if (HmfModelData[obj->model[0]].unk40 == 0.0f) {
                                HuAudFXVolSet(HuAudFXPlay(0x3EE), 0x73);
                            }
                        }
                        Hu3DMotionAttrChange(obj->model[0], 2, 2);
                        Hu3DMotionTimeSet(obj->model[0], 0.0f);
                    }
                    break;
                case 1:
                    if ((obj->work[0] != 4) & (obj->work[0] != 6)) {
                        if (HmfModelData[obj->model[0]].unk40 == 0.0f) {
                            HuAudFXVolSet(HuAudFXPlay(0x3EE), 0x73);
                        }
                    }
                    slot->counter++;
                    if (messyMemory_State == MEMORY_TOADS_IN && obj->work[0] == 2 && slot->counter == 5) {
                        messyMemory_VeilStep = 1;
                    }
                    if (messyMemory_State == MEMORY_TOADS_IN && obj->work[0] == 6 && slot->counter == 10) {
                        messyMemory_DoneState = MEMORY_TOADS_IN;
                    }
                    if (obj->work[0] < 4 && slot->counter >= 70) {
                        slot->counter = 0;
                        obj->work[1] = 2;
                    }
                    if (obj->work[0] >= 4 && slot->counter >= 20) {
                        slot->counter = 0;
                        obj->work[1] = 2;
                        if (obj->work[0] == 4) {
                            HuAudFXPlay(0x3F2);
                        }
                    }
                    break;
                case 2:
                    obj->rot.y = messyMemory_AngleAdd(obj->rot.y, 180.0f);
                    Hu3DMotionCopy(obj->model[0], base->motion[2]);
                    Hu3DMotionAttrChange(obj->model[0], 2, 2);
                    Hu3DMotionTimeSet(obj->model[0], 0.0f);
                    if (obj->work[0] == 2) {
                        messyMemory_VeilStep = 2;
                        HuAudFXVolSet(HuAudFXPlay(0x298), 0x73);
                    }
                    obj->work[1] = 3;
                    break;
                case 3:
                    obj->trans.z -= messyMemory_ToadPaths[obj->work[0]][0];
                    obj->trans.x -= messyMemory_ToadPaths[obj->work[0]][1];
                    if (obj->trans.z >= 170.0f) {
                        obj->work[1] = 4;
                        if (obj->work[0] == 3) {
                            messyMemory_DoneState = MEMORY_TOADS_OUT;
                        }
                    }
                    if (obj->work[0] == 3 && obj->trans.z == -50.0f) {
                        HuAudFXVolSet(HuAudFXPlay(0x29B), 0x73);
                    }
                    break;
                case 4:
                    Hu3DModelAttrChange(obj->model[0], 4, 4);
                    break;
            }
            Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
            break;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z + 0.0f);
}

// Create one of the seven Toads.
void messyMemory_ToadInit(omObjData *obj) {
    s32 no = obj->work[0];
    omObjData *player = messyMemory_Toads[0].obj;
    u8 i;

    if (no == 0) {
        obj->model[0] = ModelRead3(0xA0000, 0xB9);
        messyMemory_ToadModel = obj->model[0];
        MotionRead(obj, 0, 0xA0001);
        MotionRead(obj, 1, 0xA0002);
        MotionRead(obj, 2, 0xA0006);
        MotionRead(obj, 3, 0xA0007);
        MotionRead(obj, 4, 0xA0009);
    } else {
        obj->model[0] = Hu3DModelLink(messyMemory_ToadModel);
    }
    obj->model[1] = ModelRead(0, 0xA9);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 15.0f, 0.0f);
    Hu3DMotionCopy(obj->model[0], player->motion[2]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    Hu3DMotionTimeSet(obj->model[0], 0.0f);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    for (i = 0; i < 7; i++) {
        if (i == obj->work[0]) {
            obj->trans.z = i * 80 + 120.0f;
        }
    }
    obj->rot.x = 0.0f;
    obj->rot.y = messyMemory_ToadRots[obj->work[0]][0];
    obj->rot.z = 0.0f;
    obj->scale.x = 0.8f;
    obj->scale.y = 0.8f;
    obj->scale.z = 0.8f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[1], 2);
    obj->func = messyMemory_ToadUpdate;
}

void messyMemory_ToadInit(omObjData *obj);

// Create the Toads.
void messyMemory_ToadsCreate(void) {
    s16 i;
    MessyMemoryActor *slot;
    omObjData *obj;

    for (i = 0; i < 7; i++) {
        slot = &messyMemory_Toads[i];
        obj = omAddObj(500, 1, 10, -1, messyMemory_ToadInit);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

extern u8 messyMemory_VeilStep;
extern s16 messyMemory_VeilSoundF;
// Fade in the veil over the picture while the Toads are there, then out.
void messyMemory_VeilUpdate(omObjData *obj) {
    MessyFadeSlot84 *slot = &messyMemory_Veil[obj->work[0]];
    s16 phase;

    if ((phase = messyMemory_State) < MEMORY_DEAL && phase > MEMORY_COUNTDOWN) {
        if (messyMemory_VeilStep == 1) {
            if (messyMemory_VeilSoundF == 0) {
                HuAudFXPlay(0x3E9);
                messyMemory_VeilSoundF = 1;
                HuAudFXPlay(0x127);
            }
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            Hu3DModelTPLvlSet(obj->model[0], slot->fade);
            slot->fade += 20;
            if (slot->fade >= 0xFF) {
                slot->fade = 0xFF;
            }
        }
        if (messyMemory_VeilStep == 2) {
            Hu3DModelTPLvlSet(obj->model[0], slot->fade);
            slot->fade -= 10;
            if (slot->fade <= 0) {
                slot->fade = 0;
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                messyMemory_RumbleTimer = 0;
            }
        }
    }
}

void messyMemory_VeilUpdate(omObjData *obj);

// Create the veil.
void messyMemory_VeilInit(omObjData *obj) {
    obj->model[0] = ModelRead3(0x3E001C, 0xA9);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DModelColorChangeInit(obj->model[0]);
    Hu3DModelTPLvlSet(obj->model[0], 100);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    obj->scale.x = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.z = 1.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelCameraSet(obj->model[0], 2);
    obj->func = messyMemory_VeilUpdate;
}

// Add the veil object.
void messyMemory_VeilCreate(void) {
    omObjData *obj = omAddObj(250, 1, 10, -1, messyMemory_VeilInit);

    obj->work[0] = 0;
    messyMemory_Veil[0].obj = obj;
}

// Close or open a player's curtain.
void messyMemory_CurtainUpdate(omObjData *obj) {
    MessyMemoryActor *work = &messyMemory_Curtains[obj->work[0]];

    switch (messyMemory_State) {
        case MEMORY_SORT:
            switch (messyMemory_CurtainState[obj->work[0]]) {
                case 2:
                    if (HmfModelData[obj->model[0]].unk40 == messyMemory_CurtainFrames) {
                        Hu3DMotionAttrChange(obj->model[0], 4, 4);
                    }
                    if (HmfModelData[obj->model[0]].unk40 == 0.0f) {
                        messyMemory_CurtainState[obj->work[0]] = 0;
                    }
                    break;
                case 1:
                    if (HmfModelData[obj->model[0]].unk40 == 0.0f) {
                        Hu3DMotionCopy(obj->model[0], obj->motion[0]);
                        Hu3DMotionAttrChange(obj->model[0], 2, 0);
                    }
                    break;
            }
            break;
        case MEMORY_CURTAINS_OPEN:
            if (messyMemory_CurtainState[obj->work[0]] == 1 || HmfModelData[obj->model[0]].unk40 == messyMemory_CurtainFrames) {
                Hu3DMotionAttrChange(obj->model[0], 4, 4);
                messyMemory_CurtainState[obj->work[0]] = 0;
            }
            if (obj->work[0] == 3) {
                work->counter++;
                if (work->counter > 50) {
                    messyMemory_DoneState = MEMORY_CURTAINS_OPEN;
                    work->counter = 0;
                }
            }
            break;
    }
}

// Create one player's curtain.
void messyMemory_CurtainInit(omObjData *obj) {
    obj->model[0] = ModelRead3(0x3E001A, 0xB9);
    MotionRead(obj, 0, 0x3E001B);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    messyMemory_CurtainFrames = D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02;
    Hu3DMotionAttrChange(obj->model[0], 2, 1);
    switch (obj->work[0]) {
        case 0:
            obj->trans.x = -106.0f;
            obj->trans.y = 265.0f;
            obj->trans.z = -87.5f;
            obj->scale.y = 1.05f;
            break;
        case 1:
            obj->trans.x = 106.0f;
            obj->trans.y = 265.0f;
            obj->trans.z = -87.5f;
            obj->scale.y = 1.05f;
            break;
        case 2:
            obj->trans.x = -106.0f;
            obj->trans.y = 115.0f;
            obj->trans.z = -30.0f;
            obj->scale.y = 1.0f;
            break;
        case 3:
            obj->trans.x = 106.0f;
            obj->trans.y = 115.0f;
            obj->trans.z = -30.0f;
            obj->scale.y = 1.0f;
            break;
    }
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    obj->scale.x = 1.0f;
    obj->scale.z = 1.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelCameraSet(obj->model[0], 2);
    obj->func = messyMemory_CurtainUpdate;
}

// Create the four curtains.
void messyMemory_CurtainsCreate(void) {
    s16 i;
    MessyMemoryActor *slot;
    omObjData *obj;

    for (i = 0; i < 4; i++) {
        slot = &messyMemory_Curtains[i];
        obj = omAddObj(470, 1, 3, -1, messyMemory_CurtainInit);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

void espImageSet(u16, s16);

// Count and show each player's number of correct pieces.
void messyMemory_ScoreUpdate(omObjData *obj) {
    MessyMemoryObjSlot *slot;
    s32 index;
    s32 last;
    u8 i;

    index = obj->work[1] * 3 + 74;
    index += obj->work[0];
    slot = &messyMemory_Slots[index];
    switch (messyMemory_State) {
        case MEMORY_CHECK:
            if (obj->work[0] == 0 && obj->work[1] == 0 && slot->step == 0) {
                HuAudFXPlay(0x3EC);
                slot->step = 1;
            }
            break;
        case MEMORY_CHARAS_ENTER:
            slot->scaleX = slot->scaleY = messyMemory_ScoreScale;
            if (obj->work[0] == 1) {
                espDispOn(slot->sprite);
                slot->counter++;
                if (slot->counter >= 10) {
                    slot->counter = 0;
                }
                espImageSet(slot->sprite, slot->counter);
            }
            if (obj->work[0] == 2) {
                espDispOn(slot->sprite);
            }
            break;
        case MEMORY_SCORES:
            if (obj->work[0] == 0 && obj->work[1] == 0 && slot->step == 1) {
                HuAudFXPlay(0x3ED);
                slot->step = 2;
            }
            for (i = 0; i < 10; i++) {
                if (messyMemory_Scores[obj->work[1]] == i) {
                    slot = &messyMemory_Slots[obj->work[1] * 3 + 75];
                    espImageSet(slot->sprite, i);
                }
            }
            if (messyMemory_Scores[obj->work[1]] == 10) {
                slot = &messyMemory_Slots[obj->work[1] * 3 + 74];
                espDispOn(slot->sprite);
                espImageSet(slot->sprite, 1);
                slot = &messyMemory_Slots[obj->work[1] * 3 + 75];
                espImageSet(slot->sprite, 0);
            }
            last = obj->work[1] * 3 + 74;
            last += obj->work[0];
            slot = &messyMemory_Slots[last];
            slot->scaleX = slot->scaleY = messyMemory_ScoreScale;
            if (slot->scaleX < 0.01f || slot->scaleY < 0.01f) {
                slot->scaleX = slot->scaleY = 0.01f;
                espDispOff(slot->sprite);
                messyMemory_DoneState = MEMORY_SCORES;
            }
            break;
    }
    espScaleSet(slot->sprite, slot->scaleX, slot->scaleY);
    espPosSet(slot->sprite, slot->x, slot->y);
}

typedef struct MessyCardPosRow {
    Vec2f pos[3];
} MessyCardPosRow;
extern MessyCardPosRow messyMemory_ScorePos[];
void messyMemory_ScoreUpdate(omObjData *);

// Create one sprite of a score.
void messyMemory_ScoreInit(omObjData *obj) {
    MessyMemoryObjSlot *slot = &messyMemory_Slots[obj->work[0] + 0x4A + obj->work[1] * 3];
    Vec2f *pos;
    u8 i;

    switch (obj->work[0]) {
        case 0:
        case 1:
            slot->sprFile = espFileLoad(0x2E);
            slot->sprite = InitEspriteSlot(slot->sprFile, 0, 0);
            espAttrSet(slot->sprite, 0x1000);
            espPriSet(slot->sprite, 0);
            break;
        case 2:
            slot->sprFile = espFileLoad(0x3E0019);
            slot->sprite = InitEspriteSlot(slot->sprFile, 0, 0);
            espAttrSet(slot->sprite, 0x1000);
            espPriSet(slot->sprite, 0x500);
            break;
    }
    for (i = 0; i < 3; i++) {
        if (obj->work[0] == i) {
            pos = messyMemory_ScorePos[obj->work[1]].pos;
            slot->x = pos[i].x;
            pos = messyMemory_ScorePos[obj->work[1]].pos; // the second load is required to match
            slot->y = pos[i].y;
        }
    }
    espDispOff(slot->sprite);
    obj->func = messyMemory_ScoreUpdate;
}

// Create the score sprites.
void messyMemory_ScoresCreate(void) {
    u8 i;
    u8 j;
    omObjData *obj;
    omObjData **slot;
    s32 k;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            k = j + 74;
            slot = &messyMemory_Slots[i * 3 + k].obj;
            obj = omAddObj(900, 1, 10, -1, messyMemory_ScoreInit);
            obj->work[0] = j;
            obj->work[1] = i;
            *slot = obj;
        }
    }
}

// Set both cameras.
void messyMemory_CamerasSet(void) {
    u32 i;

    for (i = 0; i < 2; i++) {
        CZoomM[i] = 495.05002f;
        CRotM[i].x = 335.14f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
        CenterM[i].x = 0.0f;
        CenterM[i].y = 204.0f;
        CenterM[i].z = -47.0f;
    }
}

// Black out and leave.
void messyMemory_OvlExit(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Leave once the screen is dark.
void messyMemory_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = messyMemory_OvlExit;
    }
}

// Fade out when the minigame is quit.
void messyMemory_QuitCheck(omObjData *obj) {
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 20);
        obj->func = messyMemory_ExitWait;
        HuAudSeqFadeOut(30);
        HuAudFXFadeOutAll(30);
    }
}

// Run the states from the countdown to the result.
void messyMemory_GameUpdate(omObjData *obj) {
    u8 chr[4];
    u8 i;
    u8 j;
    s32 coin;

    switch (messyMemory_State) {
        case MEMORY_WAIT:
            if (messyMemory_StateTimer > 0) {
                messyMemory_StateTimer--;
            }
            if (messyMemory_StateTimer < 91) {
                GMesCreate(0x1A, messyMemory_StateTimer / 30, 0xA0, 0x1C);
                messyMemory_StateTimer = 91;
                messyMemory_StateSet(MEMORY_COUNTDOWN);
            }
            break;
        case MEMORY_COUNTDOWN:
            if (messyMemory_StateTimer > 0) {
                messyMemory_StateTimer--;
                if (messyMemory_StateTimer == 88) {
                    HuAudFXPlay(8);
                }
                GMesTimerValueSet((messyMemory_StateTimer + 29) / 30);
            } else {
                GMesTimerEnd();
                messyMemory_StateTimer = 0;
                messyMemory_StateSet(MEMORY_TOADS_IN);
            }
            break;
        case MEMORY_TOADS_IN:
            if (messyMemory_DoneState == MEMORY_TOADS_IN) {
                for (i = 0; i < 10; i++) {
                    messyMemory_PickedPieces[i] = 10;
                }
                messyMemory_StateSet(MEMORY_TOADS_OUT);
            }
            break;
        case MEMORY_TOADS_OUT:
            if (messyMemory_DoneState == MEMORY_TOADS_OUT) {
                messyMemory_StateSet(MEMORY_DEAL);
            }
            break;
        case MEMORY_DEAL:
            if (messyMemory_DoneState == MEMORY_DEAL) {
                messyMemory_StateSet(MEMORY_HIDE_PICTURE);
            }
            break;
        case MEMORY_HIDE_PICTURE:
            messyMemory_PictureScale -= 0.02f;
            if (messyMemory_DoneState == MEMORY_HIDE_PICTURE) {
                messyMemory_StateSet(MEMORY_CHARAS_LEAVE);
            }
            break;
        case MEMORY_CHARAS_LEAVE:
            if (messyMemory_DoneState == MEMORY_CHARAS_LEAVE) {
                messyMemory_StateSet(MEMORY_READY);
                messyMemory_StateTimer = 0;
            }
            break;
        case MEMORY_PAUSE:
            if (--messyMemory_StateTimer <= 0) {
                messyMemory_StateSet(MEMORY_READY);
                messyMemory_StateTimer = 0;
            }
            break;
        case MEMORY_READY:
            if (messyMemory_StateTimer == 0) {
                GMesCreate(3);
                messyMemory_StateTimer++;
            } else if (messyMemory_StateTimer >= 43) {
                HuAudSeqPlay(0x31);
            } else {
                messyMemory_StateTimer++;
            }
            if (GMesStatGet() == 0) {
                messyMemory_StateSet(MEMORY_SORT);
                GMesCreate(0x1A, 30, 0xA0, 0x1C);
                messyMemory_StateTimer = 901;
            }
            break;
        case MEMORY_SORT:
            if (messyMemory_StateTimer > 0) {
                messyMemory_StateTimer--;
                GMesTimerValueSet((messyMemory_StateTimer + 29) / 30);
            } else {
                GMesTimerEnd();
                messyMemory_StateSet(MEMORY_TIME_UP);
                messyMemory_PictureScale = 0.01f;
                GMesCreate(0xE);
                HuAudSeqFadeOut(120);
            }
            break;
        case MEMORY_TIME_UP:
            if (messyMemory_DoneState == MEMORY_TIME_UP && GMesStatGet() == 0) {
                messyMemory_StateSet(MEMORY_CURTAINS_OPEN);
            }
            break;
        case MEMORY_CURTAINS_OPEN:
            if (messyMemory_DoneState == MEMORY_CURTAINS_OPEN) {
                messyMemory_StateSet(MEMORY_SHOW_PICTURE);
            }
            break;
        case MEMORY_SHOW_PICTURE:
            messyMemory_PictureScale += 0.01f;
            if (messyMemory_DoneState == MEMORY_SHOW_PICTURE) {
                messyMemory_StateSet(MEMORY_CHECK);
            }
            break;
        case MEMORY_CHECK:
            if (messyMemory_PulseDownF == 0) {
                if (messyMemory_PulseScale == 1.0f) {
                    HuAudFXPlay(0x3EF);
                }
                messyMemory_PictureScale += 0.1f;
                messyMemory_PulseScale += 0.05f;
                if (messyMemory_PulseScale >= 1.5f) {
                    messyMemory_PulseDownF = 1;
                }
            }
            if (messyMemory_PulseDownF == 1) {
                messyMemory_PictureScale -= 0.1f;
                messyMemory_PulseScale -= 0.05f;
                if (messyMemory_PulseScale <= 1.0f) {
                    messyMemory_PulseScale = 1.0f;
                    messyMemory_CheckNo++;
                    messyMemory_PulseDownF = 0;
                    if (messyMemory_CheckNo >= 10) {
                        for (i = 0; i < 4; i++) {
                            messyMemory_Ranking[i] = i;
                        }
                        for (i = 0; i < 4; i++) {
                            for (j = 0; j < 3; j++) {
                                if (messyMemory_Scores[messyMemory_Ranking[j]] < messyMemory_Scores[messyMemory_Ranking[j + 1]]) {
                                    messyMemory_Ranking[j] ^= messyMemory_Ranking[j + 1] ^= messyMemory_Ranking[j] ^= messyMemory_Ranking[j + 1];
                                }
                            }
                        }
                        for (i = 0; i < 3; i++) {
                            if (messyMemory_Scores[messyMemory_Ranking[0]] == messyMemory_Scores[messyMemory_Ranking[i + 1]]) {
                                messyMemory_ResultKind++;
                            }
                        }
                        if (messyMemory_Scores[messyMemory_Ranking[0]] < 4) {
                            messyMemory_ResultKind = 4;
                        }
                        messyMemory_StateTimer = 30;
                        messyMemory_StateSet(MEMORY_CHARAS_ENTER);
                    }
                }
            }
            break;
        case MEMORY_CHARAS_ENTER:
            messyMemory_ScoreScale += 0.05f;
            if (messyMemory_ScoreScale >= 1.0f) {
                messyMemory_ScoreScale = 1.0f;
            }
            if (messyMemory_DoneState == MEMORY_CHARAS_ENTER) {
                messyMemory_StateSet(MEMORY_SCORES);
            }
            break;
        case MEMORY_SCORES:
            if (--messyMemory_StateTimer < 0) {
                messyMemory_ScoreScale -= 0.045f;
            }
            if (messyMemory_DoneState == MEMORY_SCORES) {
                messyMemory_StateSet(MEMORY_RESULT);
                messyMemory_StateTimer = -15;
            }
            break;
        case MEMORY_RESULT:
            if (GMesStatGet() == 0 && messyMemory_StateTimer == 0) {
                messyMemory_StateTimer = 1;
                switch (messyMemory_ResultKind) {
                    case 0:
                        chr[0] = GwPlayer[messyMemory_Ranking[0]].chr;
                        GwPlayer[messyMemory_Ranking[0]].bonusCoin = 10;
                        GMesCreate(0x16, chr[0]);
                        HuAudSeqPlay(0x65);
                        break;
                    case 1:
                        for (i = 0; i < 2; i++) {
                            chr[i] = GwPlayer[messyMemory_Ranking[i]].chr;
                            GwPlayer[messyMemory_Ranking[i]].bonusCoin = coin = 10;
                        }
                        GMesCreate(0x1E, chr[0], chr[1], coin);
                        HuAudSeqPlay(0x66);
                        break;
                    case 2:
                        for (i = 0; i < 3; i++) {
                            chr[i] = GwPlayer[messyMemory_Ranking[i]].chr;
                            GwPlayer[messyMemory_Ranking[i]].bonusCoin = 10;
                        }
                        GMesCreate(0x22, chr[0], chr[1], chr[2]);
                        HuAudSeqPlay(0x66);
                        break;
                    case 3:
                        for (i = 0; i < 4; i++) {
                            chr[i] = GwPlayer[messyMemory_Ranking[i]].chr;
                            GwPlayer[messyMemory_Ranking[i]].bonusCoin = 10;
                        }
                        GMesCreate(0x23, chr[0], chr[1], chr[2], chr[3]);
                        HuAudSeqPlay(0x66);
                        break;
                    case 4:
                        GMesCreate(0x20);
                        HuAudSeqPlay(0x6C);
                        break;
                }
            }
            if (messyMemory_StateTimer > 0) {
                if (GMesStatGet() == 0) {
                    messyMemory_StateSet(MEMORY_EXIT);
                    messyMemory_StateTimer = 15;
                }
            } else if (messyMemory_StateTimer < 0) {
                messyMemory_StateTimer++;
            }
            break;
        case MEMORY_EXIT:
            if (messyMemory_StateTimer > 0) {
                messyMemory_StateTimer--;
            } else {
                WipeCreateOut(0, 20);
                obj->func = messyMemory_ExitWait;
            }
            break;
    }
    if (messyMemory_RumbleTimer > 0) {
        if (messyMemory_RumbleTimer % 5 == 1) {
            for (i = 0; i < 4; i++) {
                if (!(GwPlayer[i].stat & 1)) {
                    omVibrate(i, 2, 3, 10);
                }
            }
        }
        messyMemory_RumbleTimer++;
    }
    if (messyMemory_RumbleTimer > 30000) {
        messyMemory_RumbleTimer = 1;
    }
}

extern s32 messyMemory_PieceFiles[];

// Clear the variables and create every object.
void messyMemory_GameStateInit(omObjData *obj) {
    u8 i;
    u8 j;

    messyMemory_StateTimer = 0x67;
    messyMemory_State = MEMORY_WAIT;
    messyMemory_DoneState = 50;
    messyMemory_PiecesDealt = 0;
    messyMemory_PulseScale = messyMemory_PictureScale = 1.0f;
    messyMemory_PulseDownF = 0;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 2; j++) {
            messyMemory_FlySpeed[i][j] = 0.0f;
        }
    }
    for (i = 0; i < 10; i++) {
        messyMemory_Answer[i] = 10;
    }
    for (i = 0; i < 20; i++) {
        messyMemory_SpotPiece[i] = 10;
    }
    for (i = 0; i < 4; i++) {
        messyMemory_Scores[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        messyMemory_PickedPieces[i] = 10;
    }
    for (i = 0; i < 4; i++) {
        messyMemory_HoldingF[i] = 0;
    }
    for (i = 0; i < 40; i++) {
        messyMemory_HeldF[i] = 0;
    }
    messyMemory_CheckNo = 0;
    for (i = 0; i < 4; i++) {
        messyMemory_CurtainState[i] = 0;
    }
    messyMemory_CurtainFrames = 0.0f;
    for (i = 0; i < 4; i++) {
        messyMemory_Ranking[i] = 0;
    }
    messyMemory_ResultKind = 0;
    messyMemory_VeilStep = 0;
    messyMemory_PieceTotal = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 10; j++) {
            messyMemory_CpuKnows[i][j] = 0;
        }
    }
    messyMemory_ScoreScale = 0.1f;
    for (i = 0; i < 10; i++) {
        messyMemory_PieceFiles[i] = 0;
    }
    messyMemory_ShadowFile = 0;
    messyMemory_ToadModel = 0;
    for (i = 0; i < 4; i++) {
        messyMemory_StepSounds[i] = -1;
    }
    messyMemory_VeilSoundF = 0;
    messyMemory_RumbleTimer = 0;
    messyMemory_CamerasSet();
    messyMemory_PicturesCreate();
    messyMemory_DividersCreate();
    messyMemory_CursorsCreate();
    messyMemory_PiecesCreate();
    messyMemory_ToadsCreate();
    messyMemory_CurtainsCreate();
    messyMemory_VeilCreate();
    messyMemory_CharasCreate();
    messyMemory_ScoresCreate();
    messyMemory_ShadowsCreate();
    WipeCreateIn(0xFF, 16);
    obj->func = messyMemory_GameUpdate;
}

// Does nothing.
void messyMemory_Empty(void) {
}

typedef struct CamViewDef {
    /* 0x00 */ f32 scissor[4];
    /* 0x10 */ f32 viewport[6];
    /* 0x28 */ f32 fov;
} CamViewDef; // sizeof 0x2C
extern CamViewDef messyMemory_Views[];
// Set up the two views.
void messyMemory_ViewsSet(void) {
    omObjData *obj;
    s32 i;

    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 2;
    omSetStatBit(obj, 0xA0);
    omCameraInit(2);
    omCameraViewAddMulti(2);
    for (i = 0; i < 2; i++) {
        ScissorSet(i, messyMemory_Views[i].scissor[0], messyMemory_Views[i].scissor[1], messyMemory_Views[i].scissor[2], messyMemory_Views[i].scissor[3]);
        ViewportSet(i, messyMemory_Views[i].viewport[0], messyMemory_Views[i].viewport[1], messyMemory_Views[i].viewport[2], messyMemory_Views[i].viewport[3], messyMemory_Views[i].viewport[4], messyMemory_Views[i].viewport[5]);
        Hu3DCamSetPerspective(i, messyMemory_Views[i].fov, 80.0f, 8000.0f);
    }
}

// Set up the managers, lights, views and main objects.
void messyMemory_Init(void) {
    Hu3DAnimInit(50);
    HmfSprInit(32);
    omInitObjMan(150, 0);
    omSysObjInit();
    HmfLightColorSet(0, 0x40, 0x40, 0x60);
    HmfLightColorSet(1, 0x40, 0x40, 0x40);
    HmfLightDirSet(1, 0.0f, 85.0f, 100.0f);
    messyMemory_ViewsSet();
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    GMesPreload(messyMemory_PreloadChars, 0);
    GMesPreload(messyMemory_PreloadChars, 1);
    omAddObj(1000, 0, 0, -1, messyMemory_GameStateInit);
    omAddObj(1000, 0, 0, -1, messyMemory_QuitCheck);
    messyMemory_SlotsClear();
}

const s16 messyMemory_PreloadChars[] = { -32160, -32159, -32158, 0, 0, 0 };
