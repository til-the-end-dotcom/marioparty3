#ifndef ETCHNCATCH_H
#define ETCHNCATCH_H

// Etch 'n' Catch (overlay etch_n_catch). Two teams of two.
//
// A giant stamp (the "dropper" in the names; its model is called "stump") lands on each half of the
// field and leaves a Toad behind (the "critter"). The players then draw lines on the ground with
// their team's color by moving around. A catch counts when the line around the Toad is made by both
// partners, one bit each in the line mask. A line that runs over the Toad is erased there. Lines
// also fade out after a while. The first team to 5 catches wins, or else the team with more when
// the game ends. Each winner gets 10 coins.
//
// The drawing is a paletted image laid over the field (etchNCatch_Canvas). A palette index of 8 is
// the left team's blue line, 1 the right team's red one, 0x22 the field border and 0x21 a temporary
// mark of the fill that tests whether the Toad is closed in. etchNCatch_LineMasks keeps, for each
// block of 2 by 2 pixels, which players drew there.
//
// Unnamed shared functions used (meanings inferred from use):
//   func_8001Cxxx_main     model flags and motions (flag 4 hides a model)
//   func_8000Bxxx_main     models and sprites (8000BB54 shows one, 8000BB94 hides it)
//   func_800E5xxx_minigame player motions
//   func_800E6xxx_minigame the minigame's state and timer

// The pen's memory seen as only the head of its line. etchNCatch_ClearPointList uses it.
typedef struct EtchNCatchPenListView {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ struct EtchNCatchNode *head;
    /* 0x10 */ char unk_10[0x10];
} EtchNCatchPenListView; // sizeof 0x20

typedef struct EtchNCatchPoint {
    /* 0x00 */ u8 active;
    /* 0x01 */ char unk01[3];
    /* 0x04 */ struct EtchNCatchPoint *prev;
    /* 0x08 */ struct EtchNCatchPoint *next;
    /* 0x0c */ struct EtchNCatchPoint *pixelNext;
    /* 0x10 */ struct EtchNCatchPoint *pixelPrev;
    /* 0x14 */ u8 mask;
    /* 0x15 */ u8 color;
    /* 0x16 */ s16 life;
    /* 0x18 */ s16 x;
    /* 0x1a */ s16 y;
    /* 0x1c */ s8 player;
    /* 0x1d */ char unk1D[0x1];
    /* 0x1e */ s16 puffModel;
    /* 0x20 */ Vec puffPos;
    /* 0x2c */ s8 puffAge;
    /* 0x2d */ char unk2D[0x3];
    /* 0x30 */ f32 puffScale;
    /* 0x34 */ u8 puffSlot;
    /* 0x35 */ char unk35[0x3];
} EtchNCatchPoint;

typedef struct EtchNCatchPointList {
    /* 0x00 */ EtchNCatchPoint *head;
} EtchNCatchPointList;

typedef struct EtchNCatchFlowData {
    /* 0x00 */ u8 unk_00;      // flow state
    /* 0x01 */ u8 unk_01;      // start/finish message type
    /* 0x02 */ u8 unk_02;      // timer mode
    /* 0x03 */ u8 unk_03;      // time display
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;      // result type: 1 a team wins, 4 draw
    /* 0x07 */ char unk_07;
    /* 0x08 */ s32 unk_08[4];  // gauges
    /* 0x18 */ u8 unk_18[4];   // winners, 0xFF none
    /* 0x1C */ s16 unk_1C;     // open delay
    /* 0x1E */ s16 unk_1E;     // timer, in frames (30 a second)
    /* 0x20 */ s16 unk_20;     // time limit
    /* 0x22 */ s16 unk_22;     // finish delay
    /* 0x24 */ s16 unk_24;     // close delay
} EtchNCatchFlowData;

typedef struct EtchNCatchBoundsData {
    u8 unk00[3];
    u8 unk03;
    u8 areaNo;
    u8 unk05[3];
    f32 unk08;
    u8 unk0C[0xA8];
} EtchNCatchBoundsData;

typedef struct EtchNCatchDropperInit {
    /* 0x00 */ u8 side;
    /* 0x01 */ u8 startedF;
    /* 0x02 */ u8 shakeCount;
    /* 0x04 */ s32 scale;
    /* 0x08 */ s32 speed;
} EtchNCatchDropperInit; // sizeof 0xC

typedef struct EtchNCatchPen {
    /* 0x00 */ u8 playerBit;
    /* 0x01 */ u8 teamBits;
    /* 0x02 */ u8 color;
    /* 0x03 */ char unk03;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 prevX;
    /* 0x0A */ s16 prevY;
    /* 0x0C */ struct EtchNCatchPoint *points;
    /* 0x10 */ s16 drawSe;
    /* 0x12 */ u8 drawSeOnF;
} EtchNCatchPen;

typedef struct EtchNCatchPlayerData {
    /* 0x00 */ char unk00[0x3C];
    /* 0x3C */ f32 rot;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk44[0x13];
    /* 0x57 */ s8 pad;
    /* 0x58 */ char unk58;
    /* 0x59 */ s8 player;
    /* 0x5A */ char unk5A[2];
    /* 0x5C */ s32 flags;
} EtchNCatchPlayerData;

typedef struct EtchNCatchSpots {
    Vec v[2];
} EtchNCatchSpots;

typedef struct EtchNCatchPenSetup {
    /* 0x00 */ u8 playerBit;
    /* 0x01 */ u8 teamBits;
    /* 0x02 */ u8 color;
    /* 0x03 */ char unk03;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 prevX;
    /* 0x0A */ s16 prevY;
    /* 0x0C */ void *points;
    /* 0x10 */ s16 drawSe;
    /* 0x12 */ u8 drawSeOnF;
    /* 0x13 */ char unk13;
    /* 0x14 */ s16 unused14;
    /* 0x16 */ char unk16;
    /* 0x17 */ u8 unused17;
    /* 0x18 */ s32 unused18;
    /* 0x1C */ s16 unused1C;
} EtchNCatchPenSetup;

typedef struct EtchNCatchCursorSlot {
    /* 0x00 */ s16 a;
    /* 0x02 */ s16 b;
    /* 0x04 */ char unk04[0x18];
} EtchNCatchCursorSlot;

typedef struct EtchNCatchPixel {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} EtchNCatchPixel;

typedef struct EtchNCatchCritterData {
    /* 0x00 */ char unk000[0x5A];
    /* 0x5a */ u8 unk5A;
    /* 0x5b */ u8 unk5B;
    /* 0x5c */ char unk5C[0x8C];
    /* 0xe8 */ void *unkE8;
    /* 0xec */ char unkEC[0x70];
    /* 0x15c */ s32 timer;
    /* 0x160 */ u8 side;
    /* 0x161 */ u8 swingDir;
    /* 0x162 */ char unk162[2];
    /* 0x164 */ f32 scale;
    /* 0x168 */ f32 riseSpeed;
    /* 0x16c */ f32 targetAngle;
    /* 0x170 */ f32 angle;
    /* 0x174 */ f32 baseAngle;
    /* 0x178 */ Vec burstDirs[5];
    /* 0x1b4 */ f32 burstDist;
} EtchNCatchCritterData;

typedef struct EtchNCatchDropperData {
    /* 0x00 */ u8 side;
    /* 0x01 */ u8 startedF;
    /* 0x02 */ u8 shakeCount;
    /* 0x03 */ char unk03;
    /* 0x04 */ f32 scale;
    /* 0x08 */ f32 speed;
} EtchNCatchDropperData;

extern s16 etchNCatch_CanvasWidth;
extern s32 etchNCatch_Canvas;
extern EtchNCatchPoint *etchNCatch_PointPools[];
extern s16 D_800EB932_minigame;
extern void *etchNCatch_FillList;
extern void *etchNCatch_FillFronts[];
extern Vec etchNCatch_DropSpots[];
extern u8 etchNCatch_DropperCount;
extern omObjData *etchNCatch_Critters[];
extern omObjData *etchNCatch_Droppers[];
extern f32 D_800EB740_minigame;
extern u8 D_800EBEB0_minigame[];
extern EtchNCatchFlowData etchNCatch_FlowData;
extern s16 etchNCatch_ScorePos[2][2];
extern u16 etchNCatch_ScoreSprites[2];
extern u8 etchNCatch_PuffUsedF[][3];
extern u8 etchNCatch_PuffCounter[];
extern u8 D_800D6A90_main;
extern u16 D_800A1906_main;
extern s16 D_800EB930_minigame;
extern s16 D_800EB934_minigame;
extern s8 etchNCatch_LeftScore;
extern u8 etchNCatch_RightScore;
extern s32 etchNCatch_ExitTimer;
extern s8 etchNCatch_PracticeQuitF;
extern EtchNCatchPen *etchNCatch_Pens[];
extern s32 D_800A178C_main[][6];
extern EtchNCatchCursorSlot D_800EB784_minigame[];
extern s8 etchNCatch_PlayerCount;
extern s8 etchNCatch_LeftPlayerCount;
extern s8 etchNCatch_RightPlayerCount;
extern const EtchNCatchSpots etchNCatch_LeftSpots;
extern const EtchNCatchSpots etchNCatch_LeftSpotsSwapped;
extern const EtchNCatchSpots etchNCatch_RightSpots;
extern const EtchNCatchSpots etchNCatch_RightSpotsSwapped;
extern u8 etchNCatch_SpotSwapRand;
extern s16 etchNCatch_PuffModels[][3];
extern EtchNCatchPixel etchNCatch_CritterPixels[];
extern f32 D_800EB770_minigame;
extern f32 etchNCatch_ShadowScale;
extern u8 etchNCatch_LeftCheckF;
extern u8 etchNCatch_RightCheckF;
extern u8 etchNCatch_CheckSide;
extern f32 etchNCatch_FallSpeed;
extern EtchNCatchPen *etchNCatch_CurPen;
extern u8 etchNCatch_LineMasks[][0xA0];
extern u8 etchNCatch_ComStep[];
extern omObjData *etchNCatch_RightCritter;
extern s8 etchNCatch_CritterCount;
extern s16 etchNCatch_CritterModel;
extern s16 etchNCatch_ShadowModel;
extern u16 etchNCatch_MarkerSprites[];
extern u8 etchNCatch_CaughtStep[];
extern D_800CCF58_main_Struct *D_800CCF58_main;
extern s16 etchNCatch_BackGroup;
extern s16 etchNCatch_CanvasGroup;
extern s16 etchNCatch_CanvasHeight;

f32 etchNCatch_WrapAngle(f32 angle);
void MgObjBoxSet(omObjData *, s32, f32, f32, f32, f32);
void func_800E1468_minigame(omObjData *);
void etchNCatch_UpdateDropper(omObjData *obj);
void Hu3DGridHitListInit(void *, s32);
void MgStageObjSet(u16);
void func_800E1804_minigame(void);
void etchNCatch_CreateCamera(void);
void etchNCatch_UpdateRules(omObjData *obj);
void etchNCatch_InitPlayer(omObjData *obj);
void etchNCatch_InitCritter(omObjData *obj);
void etchNCatch_InitDropper(omObjData *obj);
void etchNCatch_InitScoreDisplay(omObjData *obj);
void etchNCatch_UpdateScoreDisplay(void);
void etchNCatch_InitCanvas(omObjData *obj);
void etchNCatch_InitLeftBounds(omObjData *obj);
void etchNCatch_InitRightBounds(omObjData *obj);
void HuAudFXStopAll(void);
void func_800E1840_minigame(void);
u16 MgFlowTimeGet(void);
void MgFlowStateSet(s32);
void etchNCatch_FreeBuffers(void);
void MgPlayerRadiusSet(omObjData *, f32);
void etchNCatch_UpdatePlayer(omObjData *obj);
void etchNCatch_ClearPointList(EtchNCatchPenListView *pen);
s16 ModelRead2(s32, s32);
void MgPlayerHitFlagSet(omObjData *, s32, s32);
EtchNCatchPoint *etchNCatch_FindFreePoint(s8 pool);
void MgPlayerMain(omObjData *);
s32 MgPlayerStateGet(omObjData *);
void etchNCatch_AddPoint(EtchNCatchPointList *list, EtchNCatchPoint *node);
void etchNCatch_RemovePoint(EtchNCatchPoint **head, EtchNCatchPoint *node);
void etchNCatch_UpdateCom(omObjData *obj);
void etchNCatch_LimitTurn(EtchNCatchPlayerData *work);
s32 etchNCatch_TouchesLine(EtchNCatchPen *pen);
s32 etchNCatch_IsCritterCaught(s16 x, s16 y);
u8 etchNCatch_ReadPixel(s16 x, s16 y);
void etchNCatch_PaintPixel(s16 x, s16 y, u8 color);
void etchNCatch_ErasePoint(struct EtchNCatchPoint *node, u8 color);
void etchNCatch_UpdateInkPuff(struct EtchNCatchPoint *);
s32 etchNCatch_IsLineAt(s16 x, s16 y);
Vec2f *etchNCatch_GetDirection(Vec2f *out, s32 x0, s32 y0, s32 x1, s32 y1);
void etchNCatch_SetPlayerScale(omObjData *obj, f32 scale);
void Hu3DCam3DToViewport(s32, Vec *, f32 *);
void HuAudFXPanSet(s16, s16);
void etchNCatch_UpdateCritter(omObjData *obj);
void espTPLvlSet(u16, s32);
void espAttrSet(u16, s32);
void espScaleSet(u16, f32, f32);
void espZRotSet(u16, f32);
void etchNCatch_UpdateBurst(omObjData *obj);
void etchNCatch_SwingMarker(EtchNCatchCritterData *work);
void etchNCatch_PulseMarker(EtchNCatchCritterData *work);
void etchNCatch_TurnMarker(EtchNCatchCritterData *work);
void Hu3DModelTPLvlSet(s16, u8);
void MgPlayerEffectPlay(omObjData *, s32, f32, f32, f32, f32, f32);
void espImageSet(u16, s8);
void MgObjFlagSet(omObjData *, s32, f32);
void etchNCatch_OverlayMain(void);
void etchNCatch_InitFlowData(EtchNCatchFlowData *info);
s32 etchNCatch_IsOutsideArea(f32 x, f32 z, u8 *penBytes);
void etchNCatch_ClearFillMarks(u8 **end, u8 *cell, u8 **cur, s32 count);
u8 *etchNCatch_GetPixel(s16 x, s16 y);

#endif
