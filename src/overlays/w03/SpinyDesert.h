#ifndef SPINY_DESERT_H
#define SPINY_DESERT_H

// Spiny Desert board (overlay w03).
//
// MB3_Create (first load) and MB3_BoardReload (after a minigame) set the board up with
// MB3_ObjectSetup, which registers this board's item hooks and creates its models. The shared
// board code then runs the turns and calls back here through the hooks and event tables.
//
// MB3_...    board setup, models and computer player choices
// MB3Ev_...  events: spaces, junctions, items, Boo, the sand holes and the jump event
// mb3_...    board data; mb3ev_... event data
//
// Stars: there are eight star places. One has the real star and one other has a decoy
// (GwSystem.boardData.halfWordBytes[0]) that vanishes when the player reaches it.

#include "common.h"
#include "game/board.h"
#include "game/object.h"
#include "../ovl_80_shared_board/FA250.h"
#include "../ovl_80_shared_board/F5E80.h"
#include "../ovl_80_shared_board/101840.h"
#include "../ovl_80_shared_board/113750.h"
#include "../ovl_80_shared_board/ECA50.h"
#include "../ovl_80_shared_board/1006F0.h"
#include "../ovl_80_shared_board/10C230.h"

#define MB3_STAR_NUM 8

// Shared functions used here that this board relies on (meanings inferred from use):
//   MBPlayerTurnMasu  walks a player to a space
//   MBMapFullIconObjAdd  adds a map icon that follows a model
//   MBMapFullIconPosAdd  adds a map icon at a fixed position
//   MBArrowSelSpacesCreate  opens the path choice arrows
//   MBArrowSelWait  returns the path chosen
//   func_800EF0D8_shared_board  picks a random player, weighted by rank
//   MBDiceNumberKill / MBDiceNumberDisp  hide / show a player's turn display

// Work data of MB3_GambleGuyEffect.
typedef struct {
    /* 0x00 */ Object *effect;
    /* 0x04 */ Object *target;
    /* 0x08 */ s32 motion;
    /* 0x0C */ s32 stopF;
} EffectWork;

typedef struct {
    u8 unk[4];
} Unk4Bytes;

// One sparkle made by MB3_SparkleCreate.
typedef struct SparkleWork {
    /* 0x00 */ Vec vel;
    /* 0x0C */ f32 alpha;
    /* 0x10 */ f32 grow;
    /* 0x14 */ f32 fade;
    /* 0x18 */ Object *model;
    /* 0x1C */ u16 killF;
} SparkleWork; // size 0x20

typedef struct ChanceTable {
    /* 0x00 */ s32 entries[4];
} ChanceTable; // size 0x10

typedef struct StarChaseWork {
    /* 0x00 */ Vec dir;
    /* 0x0C */ char pad0C[4];
    /* 0x10 */ Vec pos;
    /* 0x1C */ char pad1C[4];
    /* 0x20 */ ChanceTable chaseChanceA;
    /* 0x30 */ ChanceTable chaseChanceB;
    /* 0x40 */ ChanceTable eventTableA;
    /* 0x50 */ ChanceTable eventTableB;
} StarChaseWork; // size 0x60

typedef struct WarpBlockSwapWork {
    /* 0x00 */ s16 startX;
    /* 0x02 */ s16 startY;
    /* 0x04 */ s16 endX;
    /* 0x06 */ s16 endY;
    /* 0x08 */ s16 duration;
    /* 0x0A */ s16 spriteGroup;
} WarpBlockSwapWork;

typedef struct {
    /* 0x00 */ u16 multiplier;
    /* 0x02 */ u16 threshold;
} GameGuyReward;

typedef struct BranchLink {
    /* 0x00 */ s16 link;
    /* 0x02 */ s16 idx;
    /* 0x04 */ s16 rev;
} BranchLink;

typedef BranchLink BranchPair[2];

typedef s16 SpaceTriple[3];

typedef struct VecTbl8 {
    Vec v[8];
} VecTbl8;

typedef struct W03WarpWork {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ s32 slot;
} W03WarpWork;

extern omObjData *D_800CE194_main;
extern RectF mb3_OpCameraScissor;
extern event_table_entry mb3_CommonEventTbl[];
extern event_table_entry mb3_TeresaEventTbl[];
extern event_table_entry mb3_TurnStatusEventTbl[];
extern event_table_entry mb3_SpecialEventTbl[];
extern s16 mb3ev_StarGuideMasu[];
extern Object *mb3_MillenniumStarModel[];
extern Process *mb3ev_MillenniumStarInProc;
extern Object *mb3ev_MillenniumStarInModel;
extern s32 mb3_ComTeresaType;
extern s32 mb3_ComTeresaTarget;
extern Object *mb3_KeyGateModelBase;
extern Object *mb3_KeyGateModel[];
extern s32 mb3_KeyGateOpenSfx[];
extern s32 mb3_KeyGateOpenSfx2[];
extern s32 mb3_KeyGateCloseSfx[];
extern s16 mb3_BankMapIconMasu[];
extern s16 mb3_BankMapIconOfs[][2];
extern s16 mb3_ShopMapIconMasu[];
extern s16 mb3_ShopMapIconOfs[][2];
extern u8 *mb3ev_ShopItemEnabled;
extern s8 mb3ev_ShopItemList[2][5][7];
extern s32 mb3ev_ShopCurShop;
extern s32 mb3ev_ShopCurList;
extern Object *mb3ev_KoopaKardModel;
extern omObjData *mb3ev_StatusMarkObj[];
extern Object *mb3ev_StatusMarkModel[];
extern s32 mb3ev_BooRepellentPuffSpr;
extern s32 mb3ev_BooRepellentPlayer;
extern Object *mb3_BankCoinMdl[10];
extern s16 mb3ev_Branch8RevMasu[3][3];
extern s32 mb3ev_Branch8RevLink[];
extern void *mb3ev_Branch8RevComTree[];
extern s16 mb3ev_Branch9RevMasu[3][3];
extern s32 mb3ev_Branch9RevLink[];
extern s16 mb3ev_Branch10RevMasu[3][3];
extern s32 mb3ev_Branch10RevLink[];
extern void *mb3ev_Branch10RevComTree[];
extern s16 mb3ev_Branch11RevMasu[3][3];
extern s32 mb3ev_Branch11RevLink[];
extern void *mb3ev_Branch11RevComTree[];
extern s32 D_80101040_shared_board[];
extern Object *mb3ev_KoopaKardCoinModel;
extern s16 mb3ev_Branch3Masu[3][3];
extern s32 mb3ev_Branch3Link[];
extern void *mb3ev_Branch3ComTree[];
extern s16 mb3ev_Branch4Masu[3][3];
extern s32 mb3ev_Branch4Link[];
extern void *mb3ev_Branch4ComTree[];
extern s16 mb3ev_Branch5Masu[3][3];
extern s32 mb3ev_Branch5Link[];
extern void *mb3ev_Branch5ComTree[];
extern s16 mb3ev_Branch7Masu[3][3];
extern s32 mb3ev_Branch7Link[];
extern void *mb3ev_Branch7ComTree[];
extern const u8 mb3ev_ChoicePadBit[];
extern s32 mb3_ComShopLeaveF;
extern s32 mb3ev_ShopSide;
extern void *mb3_ComShopEnterTree[];
extern s32 mb3_TeresaModelBase;
extern s32 mb3_TeresaModel[1];
extern s16 mb3ev_PhoneWaveSprId;
extern s32 mb3ev_PhoneWaveAngle[];
extern Vec2f mb3ev_RobItemStartPos[];
extern Vec2f mb3ev_RobItemEndPos[];
extern u32 *D_80101734_shared_board[];
extern Unk3 *mb3_BranchStickHelp;
extern Unk3 *mb3_BranchBtnHelp;
extern Unk3 *mb3_BranchItemHelp;
extern Unk3 *mb3_BranchMapScrollHelp;
extern Unk3 *mb3_BranchMapOverheadHelp;
extern s16 mb3_TeresaMasu[];
extern s16 mb3_TeresaMapIconOfs[][2];
extern Object *mb3_BankCoinBaseMdl;
extern s16 mb3_BankCoinMasu[];
extern Vec mb3_BankCoinOfs[];
extern Vec mb3_BankCoinRot[];
extern s32 mb3_KeyGateOpenSfx2Delay[];
extern s16 mb3ev_StarMasu[];
extern Vec2f mb3ev_TeresaSprDir[];
extern Vec2f mb3ev_TeresaSprPos[];
extern Vec2f mb3ev_BooRepellentPuffOfs[];
extern s32 mb3_ComBarterTarget;
extern s32 mb3_ComPlunderTarget;
extern s32 mb3ev_After5GrpId[4];
extern RGB mb3ev_After5Color[];
extern GW_SYSTEM GwSystem;
extern DecisionTreeNonLeafNode mb3_ComNKinokoSelfTree;
extern DecisionTreeNonLeafNode mb3_ComRKinokoSelfTree;
extern DecisionTreeNonLeafNode mb3_ComRKinokoTargetTree;
extern Process *mb3_MillenniumStarEffProc[8];
extern s16 mb3_StarAheadFlag[];
extern Object *mb3ev_JumpObj1Mdl;
extern Object *mb3ev_JumpObj2Mdl;
extern s32 mb3ev_PhoneSprId;
extern s32 mb3ev_ShopPhoneComTree[];
extern s32 mb3_ComNKinokoTarget;
extern s32 mb3_ComRKinokoTarget;
extern u32 mb3_ShopMotTbl2[2];
extern u32 mb3_ShopMotTbl1[2];
extern s32 mb3_ShopLastTurnMes[2];
extern s32 mb3_ShopBagFullMes[2];
extern s32 mb3_ShopNoCoinMes[2];
extern s32 mb3_ShopEnterMes[2];
extern u8 mb3_ShopListNoTbl[2][3][4];
extern s32 mb3_ShopListMes[5][2];
extern u8 mb3_ShopRandomListNoTbl[2][3][4];
extern s8 mb3_ShopRandomPctTbl[2][5][10];
extern u8 mb3_ShopRandomItemTbl[2][10];
extern s32 mb3_ShopLeaveMes[2];
extern Object *mb3ev_After5Model;
extern Vec2f mb3ev_ItemStartPos[4];
extern Vec2f mb3ev_ItemUsePos[4];
extern DecisionTreeNonLeafNode mb3ev_KeyDropComTree[1];
extern u8 D_800CB99C_main;
extern s32 D_8010197C_shared_board[];
extern u8 mb3ev_TeresaCoinByTurn[6][3];
extern u8 mb3ev_TeresaCoinCutByPress[14][3];
extern u16 D_800C9520_main[];
extern Object *mb3ev_LuckyCharmModel;
extern s32 mb3ev_GameGuyTarget;
extern GameGuyReward mb3ev_GameGuyReward[7];
extern u8 mb3ev_GameGuyGameOdds[4];
extern u8 mb3ev_GameGuyGameTbl[4];
extern s32 mb3_TeresaMirrorF[7];
extern s32 mb3_TeresaComRankPct[3];
extern u8 mb3_TeresaResultTbl[8];
extern Object *mb3ev_TeresaCoinModel;
extern s32 mb3ev_StarStolenF;
extern D_800CCF58_main_Struct *D_800CCF58_main;
extern HmfModel *HmfModelData;
extern s8 *mb3_ComShopItemOdds[8];
extern u8 *mb3_ComShopItemPrio[8];
extern DecisionTreeNonLeafNode *mb3_ComShopKeyTree[2];
extern DecisionTreeNonLeafNode *mb3_ComShopExtraTree[2];
extern u8 D_80100F94_shared_board[];
extern const VecTbl8 mb3ev_SparkleDir;
extern s16 D_800CDBC8_main;
extern const f64 mb3ev_ItemScaleOfs;
extern u32 mb3_BankMotTbl[2];
extern DecisionTreeNonLeafNode mb3_KoopaKardComTree[2];
extern u8 mb3_KeyGateModelByBoard[][2];
extern u32 *mb3_KeyGateMotionByBoard[];
extern s16 mb3_KeyGateMasu[];
extern s16 mb3_KeyGateDirMasu[][2];
extern s16 mb3_KeyGateModelIconOfs[][2];
extern s16 mb3ev_Branch2Masu[][3];
extern s32 mb3ev_Branch2Link[];
extern void *mb3ev_Branch2ComTree[];
extern s16 mb3ev_Branch6Masu[][3];
extern s32 mb3ev_Branch6Link[];
extern void *mb3ev_Branch6ComTree[];
extern void *mb3ev_Branch1RevComTree;
extern s16 mb3ev_Branch1RevMasu[3];
extern s32 mb3ev_Branch1RevLink;
extern s16 mb3_MillenniumStarFlag[];
extern s32 mb3_MillenniumStarBaseMdl;
extern s16 mb3ev_StarFlag[];
extern Object *mb3ev_SandHoleMdl;
extern s16 mb3ev_StarOrder[];
extern s16 mb3ev_StarMinOrder[];
extern s32 mb3ev_Branch12RevChoice1[];
extern s32 mb3ev_Branch12RevChoice2[];
extern s32 mb3ev_Branch12RevChoice3[];
extern s32 mb3ev_Branch12RevChoice4[];
extern s32 mb3ev_JumpBranchComTreeA[];
extern s32 mb3ev_JumpBranchComTreeB[];
extern s32 mb3ev_JumpBranchChoiceA[];
extern s32 mb3ev_JumpBranchChoiceB[];
extern Vec2f mb3ev_SandWarpOfs[];
extern SpaceData *mb3ev_SandWarpDestMasu;
extern s32 mb3ev_SandWarpNum;
extern Process *mb3ev_JumpGuideProc;
extern s32 mb3ev_JumpGuideState[4];
extern u8 mb3ev_Jump1ComTree[];
extern u8 mb3ev_Jump2ComTree[];
extern u8 mb3ev_JumpStartComTree[];

void MB3Ev_StarMapView(void);
void MB3_ObjectSetup(void);
void MB3Ev_SandHole(void);
void MB3Ev_MillenniumStarIn(void);
void MB3Ev_StarGuideJumpWait(UnkMBGuideData *guide);
void MB3_GateClose(s32 gateNo);
s32 MB3_ComTeresaChoice(u8 *enabled, s32 menuType, s32 noCancel);
void MBWinCloseKill(void);
void MB3Ev_TeresaCoin(void);
void MB3Ev_KoopaKardCoin(void);
void MB3Ev_KeyGateCloseProc(void);
void MB3Ev_StarGet(void);
void MB3_ComTeresaTypeCalc(void);
void MB3_KeyGateCreate(s16 gateNo);
void MB3Ev_KeyGateSoundProc(void);
void MB3Ev_StatusMarkMain(omObjData *obj);
Process *MB3Ev_ItemMoveCreate(s32 spriteGroup, s16 startX, s16 startY, s16 endX, s16 endY, s16 duration);
void MB3Ev_BooRepellentPuff(void);
void MB3Ev_BranchMain(SpaceTriple *masu, s32 *linkTbl, void **comTrees);
GW_PLAYER *MBPlayerGet(s32 playerIndex);
void MB3Ev_ItemUseStart(void);
s32 MB3_ComShopItemCalc(void);
void MB3_SparkleUpdate(omObjData *obj);
s16 MBComTreeExec(void *);
void MB3_TeresaGuideCreate(s16 teresaNo);
s16 MBMasuLinkMasuIdGet(u16 linkIdx, u16 spaceIdx);
void MBMoveNextMasuSet(s16 playerNo, s16 link, s16 idx);
s32 MB3Ev_ItemTargetChoiceGet(u8 *enabled, s32 barterF);
void MBDlgWinClose(void);
void MBDlgWinInsertCreate(s16 portrait, s32 mesNo, s32 str0, s32 str1, s32 str2, s32 str3, s32 str4);
void MBDlgWinKill(void);
s32 MBItemFindEmpty(s32 playerNo);
void MBItemRemoveEmpty(s32 playerNo);
s32 MBItemSelNoGet(void);
Object *MBModelCreate(u8 modelNo, u32* motionList);
void MBModelKill(Object* object);
void MBPlayerMotionLoad(s32 playerNo, s32 motionNo, s32 fileNum);
void MBPlayerVibrate(s16 playerIndex, s16 vibrationStrength);
s32 MBRand(f32 num);
void MBStatusItemPosSet(s32 playerNo, s32 itemNo, s16 x, s16 y);
void MBStatusItemPriSet(s32 playerNo, s32 itemNo, u16 priority);
void MBStatusItemSprKill(s32 playerIndex);
void MBStatusItemTPLvlSet(s32 playerNo, s32 itemNo, s16 tpLvl);
void MBWinInsertOpen(s32 mesNo, char *str0, u32 str1, u32 str2, u32 str3, u32 str4);
void func_800E2260_shared_board(s32 playerNo, char *text);
void MBWinWaitForPlayer(s32 playerNo);
s32 func_800EF0D8_shared_board(s32 notCurrentF);
s32 MBCameraStopCheck(void);
Unk3 *MBHelpWinCreate(s16 type, s16 y, u8 hideable);
void MBHelpWinKill(Unk3 *work);
SpaceData *MBMasuGet(s16 spaceIdx);
void MBModelDispOff(Object* object);
Object *MBModelLinkCreate(Object *src);
s32 MBMapFullIconObjAdd(s8 type, Object* obj, s16 ofsX, s16 ofsY);
void MBModelTempAllocFree(Object* object);
s32 MBWinComWaitGet(void);
s32 MBMasuEventCall(s16 spaceIdx, s16 type);
s16 func_800FF834_shared_board(void);
void MBStatusItemPosGet(s32 playerIndex, s32 itemIndex, s32 *xPos, s32 *yPos);
void MBStatusItemScaleSet(s32 playerNo, s32 itemNo, f32 xScale, f32 yScale);
void MBStatusItemSprPosGet(s32 playerNo, s32 itemNo, f32 *x, f32 *y);
s32 BoardPlayerRankCalc(s32 player);
s16 MBPlayerTurnGet(void);
void MBComTargetPlayerSet(s32 playerNo);
void MB3Ev_ItemPhoneMove(void);
void MB3Ev_ShopMasu(void);
void MB3Ev_BooRepellent(void);
void MBStatusItemRotSet(s32 playerNo, s32 itemNo, f32 angle);
void *MBPlayerVibrateObjCreate(s16 playerNo, s16 vibrateStrength, s32 sleepTime);
s32 MB3Ev_YesNoChoiceGet(s32 comChoice);
Process *MBCameraZoomMotStart(f32 zoom);
s32 MB1Ev_YesNoChoiceGet(DecisionTreeNonLeafNode *arg0, s32 arg1);
void MB3_LuckyCharmFly(void);
s32 MB3_ComShopEnterCalc(void);
void Hu3DModelFaceReverse(s16 modelId);
void MBDDebugComboKill(Object *obj, Vec *pos, s32 frames);
void MBStatusItemOfsApply(s32 playerNo, s32 itemNo, f32 ofsX, f32 ofsY);
void MBModelDispOn(Object *);
void MB3_MillenniumStarCreate(s16 place);
void Hu3DModelObjTexScrollSet(s16, f32, f32, s32, s32, char *, s32);
void MB3Ev_StarShuffle(void);
void MB3Ev_Jump(void);
Process *MBPosStepEndCreate(Vec *, Vec *, Vec *, f32);
Process *MBPosStepCreate(Vec *, Vec *, Vec *, f32);
void MBModelJumpSet(Object *, f32, f32);
s32 MBModelJumpCheck(Object *);
void MBPlayerSpeedSet(s32, f32);

#endif
