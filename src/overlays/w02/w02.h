#ifndef W02_H
#define W02_H

// Deep Bloober Sea (board 1; board_index is set to 1 by MB2_BoardInit).
//
// Contents of 335610.c:
// - the star: 8 possible places in a shuffled order, a guide at each, and the 20 coin purchase
// - Boo, the bank, the item shop and the skeleton key gates
// - junctions, and spaces that redirect players coming from a given side
// - every item's effect on this board
// - the board's own events: the crossing guessing game, the whirlpool and the carry event
// - the computer players' item and shop choices
//
// Names start with MB2_ (setup, menus, computer players) or MB2Ev_ (events), following the MB1_ and
// MB1Ev_ names on Chilly Waters (ovl_48_ChillyWaters). Functions that match one there use the same
// name. The original names of the board's own events are not known, so "whirlpool", "crossing" and
// "carry" describe what the code does.
//
// GwSystem.boardData.halfWordBytes[0] holds one bit for each crossing answer already used, and
// halfWordBytes[1] holds the right answer (0 to 3).
//
// GW_PLAYER.rev bits used here: 1 walking a path backwards, 2 to 0x40 mushroom effects, 0x80 reverse
// mushroom.
//
// Shared functions without names that this board uses a lot:
// - func_800E210C_shared_board opens a button help window
// - func_800D771C_shared_board and func_800D7790_shared_board add map icons
// - func_80055024_main and the calls around it set up and move sprites
// - func_8005E1D8_main waits for a choice in a text window
// - func_800EF0D8_shared_board picks a player for a computer or a random choice (unconfirmed)

#include "common.h"
#include "../ovl_80_shared_board/F5E80.h"
#include "../ovl_80_shared_board/101840.h"
#include "../ovl_80_shared_board/113750.h"
#include "../ovl_80_shared_board/ECA50.h"
#include "../ovl_80_shared_board/FA250.h"
#include "../ovl_80_shared_board/10C230.h"
#include "../ovl_80_shared_board/EAB00.h"

typedef struct {
    /* 0x00 */ u16 multiplier;
    /* 0x02 */ u16 threshold;
} GameGuyReward;

typedef struct VecTbl8 {
    Vec v[8];
} VecTbl8;

typedef struct {
    s16 unk0;
    s16 masuId;
} W02MasuEntry;

// Data
extern DecisionTreeNonLeafNode *mb2_comNKinokoTargetTrees[];
extern DecisionTreeNonLeafNode *mb2_comRKinokoSelfTrees[];
extern DecisionTreeNonLeafNode *mb2_comRKinokoTargetTrees[];
extern DecisionTreeNonLeafNode *mb2_comShopExtraTree[2];
extern DecisionTreeNonLeafNode *mb2_comShopMushroomTree[2];
extern DecisionTreeNonLeafNode mb2_comGoldKinokoTree[];
extern DecisionTreeNonLeafNode mb2_comKSuitTree[];
extern DecisionTreeNonLeafNode mb2_comLuckyLampTree[];
extern DecisionTreeNonLeafNode mb2_comMagicLampTree[];
extern DecisionTreeNonLeafNode mb2_comNKinokoSelfTree[];
extern DecisionTreeNonLeafNode mb2_comNKinokoTree[];
extern DecisionTreeNonLeafNode mb2_comRKinokoTree[];
extern DecisionTreeNonLeafNode mb2_comWarpBlockTree[];
extern DecisionTreeNonLeafNode mb2ev_bankComTree[2];
extern DecisionTreeNonLeafNode mb2ev_keyDropComTree[1];
extern GameGuyReward mb2ev_gameGuyReward[7];
extern Object *mb2_bankCoinModelBase;
extern Object *mb2_bankCoinModel[10];
extern Object *mb2_crossCreatureModel;
extern Object *mb2_keyGateModelBase;
extern Object *mb2_keyGateModel[];
extern Object *mb2_starGuideModelBase;
extern Object *mb2_starGuideModel[];
extern Object *mb2_whirlDialModel;
extern Object *mb2ev_after5Model;
extern Object *mb2ev_gameGuyModel;
extern Object *mb2ev_koopaKardCoinModel;
extern Object *mb2ev_koopaKardModel;
extern Object *mb2ev_starGuideInModel;
extern Object *mb2ev_statusMarkModel[];
extern Object *mb2ev_teresaCoinModel;
extern Process *mb2_starGuideEffProc[8];
extern Process *mb2ev_starGuideInProc;
extern RGB mb2ev_after5Color[];
extern RectF mb2_opCameraScissor;
extern Unk3 *mb2_branchHelpWinA;
extern Unk3 *mb2_branchHelpWinB;
extern Unk3 *mb2_branchHelpWinC;
extern Unk3 *mb2_branchHelpWinD;
extern Unk3 *mb2_branchHelpWinE;
extern Vec mb2_bankCoinOfs[];
extern Vec mb2_bankCoinRot[];
extern Vec2f mb2ev_booRepellentPuffOfs[];
extern Vec2f mb2ev_itemStartPos[4];
extern Vec2f mb2ev_itemUsePos[4];
extern Vec2f mb2ev_robItemEndPos[];
extern Vec2f mb2ev_robItemStartPos[];
extern Vec2f mb2ev_teresaSprDir[];
extern Vec2f mb2ev_teresaSprPos[];
extern Vec2f mb2ev_whirlLandOfs[];
extern W02MasuEntry mb2ev_whirlExitMasu[];
extern W02MasuEntry mb2ev_whirlLandMasu[2][3];
extern const VecTbl8 mb2ev_sparkleDir;
extern const f64 mb2ev_itemScaleOfs;
extern const u8 mb2ev_choicePadBit[];
extern event_table_entry mb2ev_eventTbl1[];
extern event_table_entry mb2ev_eventTbl2[];
extern event_table_entry mb2ev_eventTbl3[];
extern event_table_entry mb2ev_eventTbl4[];
extern omObjData *mb2ev_statusMarkObj[];
extern omObjData *mb2ev_whirlFxObj;
extern s16 mb2_bankCoinMasu[];
extern s16 mb2_guessMarkMasu[];
extern s16 mb2_keyGateDirMasu[][2];
extern s16 mb2_keyGateIconMasu[];
extern s16 mb2_keyGateMapIconOfs[][2];
extern s16 mb2_keyGateMasu[];
extern s16 mb2_keyGateModelIconOfs[][2];
extern s16 mb2_masuBlockTblExt[2];
extern s16 mb2_masuBlockTbl[24];
extern s16 mb2_shopIconMasu[];
extern s16 mb2_shopMapIconOfs[][2];
extern s16 mb2_starGuideHideFlag[];
extern s16 mb2_starGuideMapIconOfs[][2];
extern s16 mb2_starGuideModelMasu[];
extern s16 mb2_teresaMapIconOfs[][2];
extern s16 mb2_teresaMasu[];
extern s16 mb2ev_branch1Masu[3][3];
extern s16 mb2ev_branch2Masu[3][3];
extern s16 mb2ev_branch3Masu[3][3];
extern s16 mb2ev_branch4Masu[3][3];
extern s16 mb2ev_branch5Masu[3][3];
extern s16 mb2ev_branch6Masu[3][3];
extern s16 mb2ev_branch7Masu[3][3];
extern s16 mb2ev_branch8Masu[3][3];
extern s16 mb2ev_branch9Masu[3][3];
extern s16 mb2ev_carryMasuPair[20];
extern s16 mb2ev_crossBranchMasu[1][3];
extern s16 mb2ev_crossSideAMasu[];
extern s16 mb2ev_crossSideBMasu[];
extern s16 mb2ev_phoneWaveSprId;
extern s16 mb2ev_starFlag[];
extern s16 mb2ev_starGuideMasu[];
extern s16 mb2ev_starMasu[];
extern s16 mb2ev_starShuffleOrder[];
extern s16 mb2ev_starSwapMinIndex[];
extern s16 mb2ev_whirlFxModel;
extern s32 mb2_comBarterTarget;
extern s32 mb2_comNKinokoTarget;
extern s32 mb2_comPlunderTarget;
extern s32 mb2_comRKinokoTarget;
extern s32 mb2_comShopLeaveF;
extern s32 mb2_comTeresaTarget;
extern s32 mb2_comTeresaType;
extern s32 mb2_guessMarkModel[4];
extern s32 mb2_keyGateCloseSfx[];
extern s32 mb2_keyGateOpenSfx2Delay[];
extern s32 mb2_keyGateOpenSfx2[];
extern s32 mb2_keyGateOpenSfx[];
extern s32 mb2_teresaModelBase;
extern s32 mb2_teresaModel[1];
extern s32 mb2ev_after5SprGrp[4];
extern s32 mb2ev_booRepellentPlayer;
extern s32 mb2ev_booRepellentSprId;
extern s32 mb2ev_branch1Link[];
extern s32 mb2ev_branch2Link[];
extern s32 mb2ev_branch3Link[];
extern s32 mb2ev_branch4Link[];
extern s32 mb2ev_branch5Link[];
extern s32 mb2ev_branch6Link[];
extern s32 mb2ev_branch7Link[];
extern s32 mb2ev_branch8Link[];
extern s32 mb2ev_branch9Link[];
extern s32 mb2ev_crossBranchLink[];
extern s32 mb2ev_crossSideAComTree1[];
extern s32 mb2ev_crossSideAComTree2[];
extern s32 mb2ev_crossSideBComTree1[];
extern s32 mb2ev_crossSideBComTree2[];
extern s32 mb2ev_gameGuyTarget;
extern s32 mb2ev_phoneSprId;
extern s32 mb2ev_phoneWaveAngle[];
extern s32 mb2ev_shopCurList;
extern s32 mb2ev_shopCurShop;
extern s32 mb2ev_shopFullMes[2];
extern s32 mb2ev_shopLastTurnMes[2];
extern s32 mb2ev_shopLeaveMes[2];
extern s32 mb2ev_shopListMesTbl[5][2];
extern s32 mb2ev_shopNoCoinMes[2];
extern s32 mb2ev_shopPhoneComTree[];
extern s32 mb2ev_shopSide;
extern s32 mb2ev_shopWelcomeMes[2];
extern s32 mb2ev_starGetInBooEventF;
extern s32 mb2ev_starGuideFaceTbl[];
extern s32 mb2ev_starGuideMesTbl[];
extern s32 mb2ev_teresaComRankOdds[3];
extern s32 mb2ev_teresaMirrorByBoard[7];
extern s32 mb2ev_whirlFxOn;
extern s32 mb2ev_whirlFxSpawnRate;
extern s8 *mb2_comShopItemOdds[8];
extern s8 mb2ev_shopGiftOdds[2][5][10];
extern s8 mb2ev_shopItemList[2][5][7];
extern u32 *mb2_keyGateMotionByBoard[];
extern u32 *mb2ev_crossMotionTbl[];
extern u32 mb2ev_bankMotionTbl[2];
extern u32 mb2ev_crossMotionFile[];
extern u32 mb2ev_shopMotionTblA[2];
extern u32 mb2ev_shopMotionTblB[2];
extern u8 *mb2_comShopItemPrio[8];
extern u8 *mb2ev_shopItemEnabled;
extern u8 mb2_keyGateModelByBoard[][2];
extern u8 mb2ev_crossModelByChar[][4];
extern u8 mb2ev_gameGuyGameOdds[4];
extern u8 mb2ev_gameGuyGameTbl[4];
extern u8 mb2ev_shopGiftItem[2][10];
extern u8 mb2ev_shopGiftRowByTurnRank[2][3][4];
extern u8 mb2ev_shopListByTurnRank[2][3][4];
extern u8 mb2ev_teresaCoinByTurn[6][3];
extern u8 mb2ev_teresaCoinCutByPress[14][3];
extern u8 mb2ev_teresaResultMesLimit[8];
extern void *mb2_comShopEnterTree[];
extern void *mb2ev_branch1Tree[];
extern void *mb2ev_branch2Tree[];
extern void *mb2ev_branch3Tree[];
extern void *mb2ev_branch4Tree[];
extern void *mb2ev_branch5Tree[];
extern void *mb2ev_branch6Tree[];
extern void *mb2ev_branch7Tree[];
extern void *mb2ev_branch8Tree[];
extern void *mb2ev_branch9Tree[];
extern void *mb2ev_crossBranchTree[];

// Functions
void MB2_BoardInit(void);
void MB2_SaveInit(void);
void MB2_Create(void);
void MB2_BoardReload(void);
void MB2_OpStarMapView(void);
void MB2Ev_StarGuideIn(void);
void MB2Ev_StarGuideScaleWait(omObjData **arg);
void MB2Ev_KeyGateCloseStart(s32);
s32 MB2_TeresaChoiceGet(u8 *, s32, s32);
void MB2_ObjectSetup(void);
void MB2Ev_ActionTimeSpr(void);
void MB2Ev_TeresaCoin(void);
void MB2Ev_KoopaKardCoin(void);
void MB2Ev_KeyGateCloseProc(void);
void MB2Ev_StarGet(void);
void MB2Ev_StarShuffle(void);
void MB2_ComTeresaTypeDecide(void);
void MB2_KeyGateCreate(s16 arg0);
void MB2Ev_KeyGateSoundProc(void);
void MB2Ev_StatusMarkMain(omObjData *obj);
Process *MB2Ev_ItemMoveCreate(s32 spriteGroup, s16 startX, s16 startY, s16 endX, s16 endY, s16 duration);
void MB2Ev_BooRepellentPuff(void);
void MB2Ev_BranchMain(s16 (*)[3], s32 *, void **);
s32 MB2_ComShopItemChoice(void);
void MB2Ev_SparkleMain(omObjData *);
void MB2_TeresaGuideCreate(s16);
void MB2_GuessMarkCreate(s16);
void MB2_GuessMarkUpdate(void);
void MB2Ev_ItemUseStart(void);
s32 MB2Ev_ItemTargetChoiceGet(u8 *, s32);
void MB2Ev_WhirlFxSpawn(s16);
void MB2Ev_Hatena(void);
void MB2Ev_Whirlpool(void);
void MB2Ev_CarryEvent(s16);
void MB2Ev_ItemPhoneMove(void);
void MB2Ev_ShopMasu(void);
void MB2Ev_BooRepellent(void);
void MB2Ev_GameGuyMove(void);
s32 MB2_ComShopEnterChoice(void);
void MB2Ev_Teresa(void);
void MB2Ev_ItemMajinLamp(void);
void MB2Ev_ItemMajinLampStar(void);
void MB2Ev_ItemWarpBlock(void);
void MB2Ev_ItemRobBox(void);
void MB2Ev_KSuitStart(void);
void MB2Ev_KSuitEnd(void);
void MB2Ev_ItemKinoko(void);
void MB2Ev_ItemShake(void);
void MB2Ev_ItemNKinoko(void);
void MB2Ev_ItemRKinoko(void);
void MB2Ev_ItemShopPhone(void);
void MB2Ev_ItemKoopaPhone(void);
void MB2Ev_ItemStarYoke(void);
void MB2Ev_ItemKeyManUse(void);
void MB2Ev_ItemNullUse(void);
void MB2Ev_ItemExchangeBox(void);
void MB2Ev_ItemGambleCoin(void);
void MB2Ev_ItemAfter5(void);
void MB2Ev_ItemKoopaNKinoko(void);
void MB2Ev_ItemKoopaRKinoko(void);
s32 MB2_ComItemDecide(void);
void MB2Ev_WhirlFxSpeedSet(s16, f32, f32);
void MB2Ev_WhirlFxUpdate(s16);
void MB2Ev_WhirlFxMain(void);
void MB2Ev_WhirlFxPosSet(s16, f32, f32, f32);
void MB2_StarGuideEffKill(void);
void MB2Ev_StatusMarkKill(s32);

#endif
