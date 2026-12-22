#ifndef W02_H
#define W02_H

// Deep Bloober Sea (board 1; board_index is set to 1 by MB2_BoardInit).
//
// Contents of 335610.c:
// - the star: 8 possible places in a shuffled order, the Millennium Star at each, and the 20 coin purchase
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
// Shared functions used here that this board uses a lot:
// - MBHelpWinCreate opens a button help window
// - MBMapFullIconObjAdd and MBMapFullIconPosAdd add map icons
// - HuSprResSet and the calls around it set up and move sprites
// - HuWinChoiceWait waits for a choice in a text window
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
extern DecisionTreeNonLeafNode *mb2_ComNKinokoTargetTrees[];
extern DecisionTreeNonLeafNode *mb2_ComRKinokoSelfTrees[];
extern DecisionTreeNonLeafNode *mb2_ComRKinokoTargetTrees[];
extern DecisionTreeNonLeafNode *mb2_ComShopExtraTree[2];
extern DecisionTreeNonLeafNode *mb2_ComShopKeyTree[2];
extern DecisionTreeNonLeafNode mb2_ComGoldKinokoTree[];
extern DecisionTreeNonLeafNode mb2_ComKSuitTree[];
extern DecisionTreeNonLeafNode mb2_ComLuckyLampTree[];
extern DecisionTreeNonLeafNode mb2_ComMagicLampTree[];
extern DecisionTreeNonLeafNode mb2_ComNKinokoSelfTree[];
extern DecisionTreeNonLeafNode mb2_ComNKinokoTree[];
extern DecisionTreeNonLeafNode mb2_ComRKinokoTree[];
extern DecisionTreeNonLeafNode mb2_ComWarpBlockTree[];
extern DecisionTreeNonLeafNode mb2ev_BankComTree[2];
extern DecisionTreeNonLeafNode mb2ev_KeyDropComTree[1];
extern GameGuyReward mb2ev_GameGuyReward[7];
extern Object *mb2_BankCoinBaseMdl;
extern Object *mb2_BankCoinMdl[10];
extern Object *mb2_CrossCreatureModel;
extern Object *mb2_KeyGateModelBase;
extern Object *mb2_KeyGateModel[];
extern Object *mb2_MillenniumStarModelBase;
extern Object *mb2_MillenniumStarModel[];
extern Object *mb2_WhirlDialModel;
extern Object *mb2ev_After5Model;
extern Object *mb2ev_LuckyCharmModel;
extern Object *mb2ev_KoopaKardCoinModel;
extern Object *mb2ev_KoopaKardModel;
extern Object *mb2ev_MillenniumStarInModel;
extern Object *mb2ev_StatusMarkModel[];
extern Object *mb2ev_TeresaCoinModel;
extern Process *mb2_MillenniumStarEffProc[8];
extern Process *mb2ev_MillenniumStarInProc;
extern RGB mb2ev_After5Color[];
extern RectF mb2_OpCameraScissor;
extern Unk3 *mb2_BranchStickHelp;
extern Unk3 *mb2_BranchBtnHelp;
extern Unk3 *mb2_BranchItemHelp;
extern Unk3 *mb2_BranchMapScrollHelp;
extern Unk3 *mb2_BranchMapOverheadHelp;
extern Vec mb2_BankCoinOfs[];
extern Vec mb2_BankCoinRot[];
extern Vec2f mb2ev_BooRepellentPuffOfs[];
extern Vec2f mb2ev_ItemStartPos[4];
extern Vec2f mb2ev_ItemUsePos[4];
extern Vec2f mb2ev_RobItemEndPos[];
extern Vec2f mb2ev_RobItemStartPos[];
extern Vec2f mb2ev_TeresaSprDir[];
extern Vec2f mb2ev_TeresaSprPos[];
extern Vec2f mb2ev_WhirlLandOfs[];
extern W02MasuEntry mb2ev_WhirlExitMasu[];
extern W02MasuEntry mb2ev_WhirlLandMasu[2][3];
extern const VecTbl8 mb2ev_SparkleDir;
extern const f64 mb2ev_ItemScaleOfs;
extern const u8 mb2ev_ChoicePadBit[];
extern event_table_entry mb2ev_EventTbl1[];
extern event_table_entry mb2ev_EventTbl2[];
extern event_table_entry mb2ev_EventTbl3[];
extern event_table_entry mb2ev_EventTbl4[];
extern omObjData *mb2ev_StatusMarkObj[];
extern omObjData *mb2ev_WhirlFxObj;
extern s16 mb2_BankCoinMasu[];
extern s16 mb2_GuessMarkMasu[];
extern s16 mb2_KeyGateDirMasu[][2];
extern s16 mb2_BankMapIconMasu[];
extern s16 mb2_BankMapIconOfs[][2];
extern s16 mb2_KeyGateMasu[];
extern s16 mb2_KeyGateModelIconOfs[][2];
extern s16 mb2_MasuBlockTblExt[2];
extern s16 mb2_MasuBlockTbl[24];
extern s16 mb2_ShopMapIconMasu[];
extern s16 mb2_ShopMapIconOfs[][2];
extern s16 mb2_MillenniumStarHideFlag[];
extern s16 mb2_MillenniumStarMapIconOfs[][2];
extern s16 mb2_MillenniumStarModelMasu[];
extern s16 mb2_TeresaMapIconOfs[][2];
extern s16 mb2_TeresaMasu[];
extern s16 mb2ev_Branch1Masu[3][3];
extern s16 mb2ev_Branch2Masu[3][3];
extern s16 mb2ev_Branch3Masu[3][3];
extern s16 mb2ev_Branch4Masu[3][3];
extern s16 mb2ev_Branch5Masu[3][3];
extern s16 mb2ev_Branch6Masu[3][3];
extern s16 mb2ev_Branch7Masu[3][3];
extern s16 mb2ev_Branch8Masu[3][3];
extern s16 mb2ev_Branch9Masu[3][3];
extern s16 mb2ev_CarryMasuPair[20];
extern s16 mb2ev_CrossBranchMasu[1][3];
extern s16 mb2ev_CrossSideAMasu[];
extern s16 mb2ev_CrossSideBMasu[];
extern s16 mb2ev_PhoneWaveSprId;
extern s16 mb2ev_StarFlag[];
extern s16 mb2ev_StarGuideMasu[];
extern s16 mb2ev_StarMasu[];
extern s16 mb2ev_StarShuffleOrder[];
extern s16 mb2ev_StarSwapMinIndex[];
extern s16 mb2ev_WhirlFxModel;
extern s32 mb2_ComBarterTarget;
extern s32 mb2_ComNKinokoTarget;
extern s32 mb2_ComPlunderTarget;
extern s32 mb2_ComRKinokoTarget;
extern s32 mb2_ComShopLeaveF;
extern s32 mb2_ComTeresaTarget;
extern s32 mb2_ComTeresaType;
extern s32 mb2_GuessMarkModel[4];
extern s32 mb2_KeyGateCloseSfx[];
extern s32 mb2_KeyGateOpenSfx2Delay[];
extern s32 mb2_KeyGateOpenSfx2[];
extern s32 mb2_KeyGateOpenSfx[];
extern s32 mb2_TeresaModelBase;
extern s32 mb2_TeresaModel[1];
extern s32 mb2ev_After5GrpId[4];
extern s32 mb2ev_BooRepellentPlayer;
extern s32 mb2ev_BooRepellentPuffSpr;
extern s32 mb2ev_Branch1Link[];
extern s32 mb2ev_Branch2Link[];
extern s32 mb2ev_Branch3Link[];
extern s32 mb2ev_Branch4Link[];
extern s32 mb2ev_Branch5Link[];
extern s32 mb2ev_Branch6Link[];
extern s32 mb2ev_Branch7Link[];
extern s32 mb2ev_Branch8Link[];
extern s32 mb2ev_Branch9Link[];
extern s32 mb2ev_CrossBranchLink[];
extern s32 mb2ev_CrossSideAComTree1[];
extern s32 mb2ev_CrossSideAComTree2[];
extern s32 mb2ev_CrossSideBComTree1[];
extern s32 mb2ev_CrossSideBComTree2[];
extern s32 mb2ev_GameGuyTarget;
extern s32 mb2ev_PhoneSprId;
extern s32 mb2ev_PhoneWaveAngle[];
extern s32 mb2ev_ShopCurList;
extern s32 mb2ev_ShopCurShop;
extern s32 mb2ev_ShopFullMes[2];
extern s32 mb2ev_ShopLastTurnMes[2];
extern s32 mb2ev_ShopLeaveMes[2];
extern s32 mb2ev_ShopListMesTbl[5][2];
extern s32 mb2ev_ShopNoCoinMes[2];
extern s32 mb2ev_ShopPhoneComTree[];
extern s32 mb2ev_ShopSide;
extern s32 mb2ev_ShopWelcomeMes[2];
extern s32 mb2ev_StarGetInBooEventF;
extern s32 mb2ev_StarGuideFaceTbl[];
extern s32 mb2ev_StarGuideMesTbl[];
extern s32 mb2ev_TeresaComRankOdds[3];
extern s32 mb2ev_TeresaMirrorByBoard[7];
extern s32 mb2ev_WhirlFxOn;
extern s32 mb2ev_WhirlFxSpawnRate;
extern s8 *mb2_ComShopItemOdds[8];
extern s8 mb2ev_ShopGiftOdds[2][5][10];
extern s8 mb2ev_ShopItemList[2][5][7];
extern u32 *mb2_KeyGateMotionByBoard[];
extern u32 *mb2ev_CrossMotionTbl[];
extern u32 mb2ev_BankMotionTbl[2];
extern u32 mb2ev_CrossMotionFile[];
extern u32 mb2ev_ShopMotionTblA[2];
extern u32 mb2ev_ShopMotionTblB[2];
extern u8 *mb2_ComShopItemPrio[8];
extern u8 *mb2ev_ShopItemEnabled;
extern u8 mb2_KeyGateModelByBoard[][2];
extern u8 mb2ev_CrossModelByChar[][4];
extern u8 mb2ev_GameGuyGameOdds[4];
extern u8 mb2ev_GameGuyGameTbl[4];
extern u8 mb2ev_ShopGiftItem[2][10];
extern u8 mb2ev_ShopGiftRowByTurnRank[2][3][4];
extern u8 mb2ev_ShopListByTurnRank[2][3][4];
extern u8 mb2ev_TeresaCoinByTurn[6][3];
extern u8 mb2ev_TeresaCoinCutByPress[14][3];
extern u8 mb2ev_TeresaResultMesLimit[8];
extern void *mb2_ComShopEnterTree[];
extern void *mb2ev_Branch1Tree[];
extern void *mb2ev_Branch2Tree[];
extern void *mb2ev_Branch3Tree[];
extern void *mb2ev_Branch4Tree[];
extern void *mb2ev_Branch5Tree[];
extern void *mb2ev_Branch6Tree[];
extern void *mb2ev_Branch7Tree[];
extern void *mb2ev_Branch8Tree[];
extern void *mb2ev_Branch9Tree[];
extern void *mb2ev_CrossBranchTree[];

// Functions
void MB2_BoardInit(void);
void MB2_SaveInit(void);
void MB2_Create(void);
void MB2_BoardReload(void);
void MB2Ev_OpStarMapView(void);
void MB2Ev_MillenniumStarIn(void);
void MB2Ev_StarGuideJumpWait(omObjData **arg);
void MB2Ev_KeyGateCloseStart(s32);
s32 MB2_ComTeresaChoice(u8 *, s32, s32);
void MB2_ObjectSetup(void);
void MB2Ev_ActionTimeSpr(void);
void MB2Ev_TeresaCoin(void);
void MB2Ev_KoopaKardCoin(void);
void MB2Ev_KeyGateCloseProc(void);
void MB2Ev_StarGet(void);
void MB2Ev_StarShuffle(void);
void MB2_ComTeresaTypeCalc(void);
void MB2_KeyGateCreate(s16 arg0);
void MB2Ev_KeyGateSoundProc(void);
void MB2Ev_StatusMarkMain(omObjData *obj);
Process *MB2Ev_ItemMoveCreate(s32 spriteGroup, s16 startX, s16 startY, s16 endX, s16 endY, s16 duration);
void MB2Ev_BooRepellentPuff(void);
void MB2Ev_BranchMain(s16 (*)[3], s32 *, void **);
s32 MB2_ComShopItemCalc(void);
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
void MB2Ev_LuckyCharmMove(void);
s32 MB2_ComShopEnterCalc(void);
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
void MB2_MillenniumStarEffKill(void);
void MB2Ev_StatusMarkKill(s32);

#endif
