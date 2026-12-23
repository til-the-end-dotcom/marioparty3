#ifndef W05_H
#define W05_H

// Creepy Cavern (board_index 4, set by MB5_BoardInit).
//
// Most of 37FFB0.c is the same code as Deep Bloober Sea (w02): the star, Boo, the bank, the item
// shop, the key gates, every item's effect and the computer players. Those functions keep the same
// names with MB5 in place of MB2.
//
// The board's own events:
// - Whomp (MB5Ev_Whomp): blocks the way and asks for one particular item. Giving it flips
//   which way a path goes.
// - Cart ride (MB5Ev_CartRide): for 5 coins a platform carries the player onto the track, and the
//   player presses A to jump onto the cart as it arrives. Players in the way are moved aside.
// - Cart pass (MB5Ev_CartPass): the cart rolls through with no rider.
// "cart" and "platform" describe what the code does. The original names are not known.
//
// GwSystem.boardData.halfWordBytes: [0] the Whomp's path setting, [1] the item the Whomp asks for,
// [2] the item last asked for, [3] and [4] the side each of the two platforms is on.

#include "common.h"
#include "game/board.h"

typedef struct {
    /* 0x00 */ u16 multiplier;
    /* 0x02 */ u16 threshold;
} GameGuyReward;

typedef struct VecTbl8 {
    Vec v[8];
} VecTbl8;

// Data
extern DecisionTreeNonLeafNode *mb5_ComShopExtraTree[2];
extern DecisionTreeNonLeafNode *mb5_ComShopKeyTree[2];
extern DecisionTreeNonLeafNode mb5_ComGoldKinokoTree[];
extern DecisionTreeNonLeafNode mb5_ComKSuitTree[];
extern DecisionTreeNonLeafNode mb5_ComLuckyLampTree[];
extern DecisionTreeNonLeafNode mb5_ComMagicLampTree[];
extern DecisionTreeNonLeafNode mb5_ComNKinokoSelfTree;
extern DecisionTreeNonLeafNode mb5_ComNKinokoTree[];
extern DecisionTreeNonLeafNode mb5_ComRKinokoSelfTree;
extern DecisionTreeNonLeafNode mb5_ComRKinokoTargetTree;
extern DecisionTreeNonLeafNode mb5_ComRKinokoTree[];
extern DecisionTreeNonLeafNode mb5_ComWarpBlockTree[];
extern DecisionTreeNonLeafNode mb5ev_BankComTree[2];
extern DecisionTreeNonLeafNode mb5ev_KeyDropComTree[1];
extern GameGuyReward mb5ev_GameGuyReward[7];
extern Object *mb5_BankCoinBaseMdl;
extern Object *mb5_BankCoinMdl[10];
extern Object *mb5_KeyGateModelBase;
extern Object *mb5_KeyGateModel[];
extern Object *mb5_MillenniumStarModelBase;
extern Object *mb5_MillenniumStarModel[8];
extern Object *mb5ev_After5Model;
extern Object *mb5ev_CartModel;
extern Object *mb5ev_CartPlatform1;
extern Object *mb5ev_CartPlatform2;
extern Object *mb5ev_LuckyCharmModel;
extern Object *mb5ev_KoopaKardCoinModel;
extern Object *mb5ev_KoopaKardModel;
extern Object *mb5ev_MillenniumStarInModel;
extern Object *mb5ev_StatusMarkModel[];
extern Object *mb5ev_TeresaCoinModel;
extern Process *mb5_MillenniumStarEffProc[8];
extern Process *mb5ev_CartPanelProc;
extern Process *mb5ev_MillenniumStarInProc;
extern RGB mb5ev_After5Color[];
extern RectF mb5_OpCameraScissor;
extern MBHelpWin *mb5_BranchStickHelp;
extern MBHelpWin *mb5_BranchBtnHelp;
extern MBHelpWin *mb5_BranchItemHelp;
extern MBHelpWin *mb5_BranchMapScrollHelp;
extern MBHelpWin *mb5_BranchMapOverheadHelp;
extern Vec mb5_BankCoinOfs[];
extern Vec mb5_BankCoinRot[];
extern Vec mb5ev_CartCameraPos;
extern Vec2f mb5ev_BooRepellentPuffOfs[];
extern Vec2f mb5ev_CartDodgeOfsA;
extern Vec2f mb5ev_CartDodgeOfsB;
extern Vec2f mb5ev_CartStandOfs[];
extern Vec2f mb5ev_ItemStartPos[4];
extern Vec2f mb5ev_ItemUsePos[4];
extern Vec2f mb5ev_RobItemEndPos[];
extern Vec2f mb5ev_RobItemStartPos[];
extern Vec2f mb5ev_TeresaSprDir[];
extern Vec2f mb5ev_TeresaSprPos[];
extern const VecTbl8 mb5ev_SparkleDir;
extern const f64 mb5ev_ItemScaleOfs;
extern const u8 mb5ev_ChoicePadBit[];
extern event_table_entry mb5ev_EventTbl1[];
extern event_table_entry mb5ev_EventTbl2[];
extern event_table_entry mb5ev_EventTbl3[];
extern event_table_entry mb5ev_EventTbl4[];
extern omObjData *mb5ev_StatusMarkObj[];
extern s16 *mb5ev_CartHitMasu[];
extern s16 mb5_BankCoinMasu[];
extern s16 mb5_KeyGateDirMasu[][2];
extern s16 mb5_BankIconMasu[];
extern s16 mb5_BankMapIconOfs[][2];
extern s16 mb5_KeyGateMasu[];
extern s16 mb5_KeyGateModelIconOfs[][2];
extern s16 mb5_MasuBlockTblExt[];
extern s16 mb5_MasuBlockTbl[];
extern s16 mb5_ShopMapIconMasu[];
extern s16 mb5_ShopMapIconOfs[][2];
extern s16 mb5_MillenniumStarHideFlag[];
extern s16 mb5_MillenniumStarMapIconOfs[][2];
extern s16 mb5_MillenniumStarModelMasu[];
extern s16 mb5_TeresaMapIconOfs[][2];
extern s16 mb5_TeresaMasu[];
extern s16 mb5ev_Branch1Masu[3][3];
extern s16 mb5ev_Branch2Masu[][3];
extern s16 mb5ev_Branch3Masu[3][3];
extern s16 mb5ev_Branch4Masu[3][3];
extern s16 mb5ev_Branch5Masu[3][3];
extern s16 mb5ev_Branch6Masu[][3];
extern s16 mb5ev_Branch7Masu[][3];
extern s16 mb5ev_BranchRev1Masu[3][3];
extern s16 mb5ev_BranchRev2Masu[3][3];
extern s16 mb5ev_BranchRev3Masu[3][3];
extern s16 mb5ev_BranchRev4Masu[3][3];
extern s16 mb5ev_BranchRev5Masu[3][3];
extern s16 mb5ev_BranchRev6Masu[3][3];
extern s16 mb5ev_BranchRev7Masu[3][3];
extern s16 mb5ev_BranchRev8Masu[][3];
extern s16 mb5ev_CartBranchMasu1[];
extern s16 mb5ev_CartBranchMasu2[];
extern s16 mb5ev_CartBranchMasu3[];
extern s16 mb5ev_CartBranchMasu4[];
extern s16 mb5ev_Junction61Masu[][3];
extern s16 mb5ev_PhoneWaveSprId;
extern s16 mb5ev_StarFlag[];
extern s16 mb5ev_StarGuideMasu[];
extern s16 mb5ev_StarMasu[];
extern s16 mb5ev_StarShuffleOrder[];
extern s16 mb5ev_StarSwapMinIndex[];
extern s32 mb5_ComBarterTarget;
extern s32 mb5_ComNKinokoTarget;
extern s32 mb5_ComPlunderTarget;
extern s32 mb5_ComRKinokoTarget;
extern s32 mb5_ComShopLeaveF;
extern s32 mb5_ComTeresaTarget;
extern s32 mb5_ComTeresaType;
extern s32 mb5_KeyGateCloseSfx[];
extern s32 mb5_KeyGateOpenSfx2Delay[];
extern s32 mb5_KeyGateOpenSfx2[];
extern s32 mb5_KeyGateOpenSfx[];
extern s32 mb5_TeresaModelBase;
extern s32 mb5_TeresaModel[1];
extern s32 mb5ev_After5GrpId[4];
extern s32 mb5ev_BooRepellentPlayer;
extern s32 mb5ev_BooRepellentPuffSpr;
extern s32 mb5ev_Branch1Link[];
extern s32 mb5ev_Branch2Link[];
extern s32 mb5ev_Branch3Link[];
extern s32 mb5ev_Branch4Link[];
extern s32 mb5ev_Branch5Link[];
extern s32 mb5ev_Branch6Link[];
extern s32 mb5ev_Branch7Link[];
extern s32 mb5ev_BranchRev1Link[];
extern s32 mb5ev_BranchRev2Link[];
extern s32 mb5ev_BranchRev3Link[];
extern s32 mb5ev_BranchRev4Link[];
extern s32 mb5ev_BranchRev5Link[];
extern s32 mb5ev_BranchRev6Link[];
extern s32 mb5ev_BranchRev7Link[];
extern s32 mb5ev_BranchRev8Link;
extern s32 mb5ev_CartBranchComTree1[];
extern s32 mb5ev_CartBranchComTree2[];
extern s32 mb5ev_CartBranchComTree3[];
extern s32 mb5ev_CartBranchComTree4[];
extern s32 mb5ev_CartComTree1[];
extern s32 mb5ev_CartComTree2[];
extern s32 mb5ev_CartComTree3[];
extern s32 mb5ev_CartComTree4[];
extern s32 mb5ev_CartDodgeMasu[];
extern s32 mb5ev_CartJumpComTree[];
extern s32 mb5ev_CartPlayerState[4];
extern s32 mb5ev_CartRiding;
extern s32 mb5ev_GameGuyTarget;
extern s32 mb5ev_Junction61Link[];
extern s32 mb5ev_PhoneSprId;
extern s32 mb5ev_PhoneWaveAngle[];
extern s32 mb5ev_ShopCurList;
extern s32 mb5ev_ShopCurShop;
extern s32 mb5ev_ShopFullMes[2];
extern s32 mb5ev_ShopLastTurnMes[2];
extern s32 mb5ev_ShopLeaveMes[2];
extern s32 mb5ev_ShopListMesTbl[5][2];
extern s32 mb5ev_ShopNoCoinMes[2];
extern s32 mb5ev_ShopPhoneComTree[];
extern s32 mb5ev_ShopSide;
extern s32 mb5ev_ShopWelcomeMes[2];
extern s32 mb5ev_StarGetInBooEventF;
extern s32 mb5ev_StarGuideFaceTbl[7];
extern s32 mb5ev_StarGuideMesTbl[7];
extern s32 mb5ev_TeresaComRankOdds[3];
extern s32 mb5ev_TeresaMirrorByBoard[7];
extern s32 mb5ev_WhompAnimRequest;
extern s32 mb5ev_WhompComTree1[];
extern s32 mb5ev_WhompComTree2[];
extern s32 mb5ev_WhompComTree3[];
extern s32 mb5ev_WhompComTree4[];
extern s8 *mb5_ComShopItemOdds[8];
extern s8 mb5ev_ShopGiftOdds[2][5][10];
extern s8 mb5ev_ShopItemList[2][5][7];
extern u32 *mb5_KeyGateMotionByBoard[];
extern u32 mb5ev_BankMotionTbl[2];
extern u32 mb5ev_ShopMotionTblA[2];
extern u32 mb5ev_ShopMotionTblB[2];
extern u32 mb5ev_WhompMotionTbl[];
extern u8 *mb5_ComShopItemPrio[8];
extern u8 *mb5ev_ShopItemEnabled;
extern u8 mb5_KeyGateModelByBoard[][2];
extern u8 mb5ev_CartPlayerLinkTbl[];
extern u8 mb5ev_GameGuyGameOdds[4];
extern u8 mb5ev_GameGuyGameTbl[4];
extern u8 mb5ev_ShopGiftItem[2][10];
extern u8 mb5ev_ShopGiftRowByTurnRank[2][3][4];
extern u8 mb5ev_ShopListByTurnRank[2][3][4];
extern u8 mb5ev_TeresaCoinByTurn[6][3];
extern u8 mb5ev_TeresaCoinCutByPress[14][3];
extern u8 mb5ev_TeresaResultMesLimit[8];
extern void *mb5_ComShopEnterTree[];
extern void *mb5ev_Branch1Tree[];
extern void *mb5ev_Branch2Tree[];
extern void *mb5ev_Branch3Tree[];
extern void *mb5ev_Branch4Tree[];
extern void *mb5ev_Branch5Tree[];
extern void *mb5ev_Branch6Tree[];
extern void *mb5ev_Branch7Tree[];
extern void *mb5ev_BranchRev1Tree[];
extern void *mb5ev_BranchRev2Tree[];
extern void *mb5ev_BranchRev3Tree[];
extern void *mb5ev_BranchRev4Tree[];
extern void *mb5ev_BranchRev5Tree[];
extern void *mb5ev_BranchRev6Tree[];
extern void *mb5ev_BranchRev7Tree[];
extern void *mb5ev_BranchRev8Tree[];
extern void *mb5ev_Junction61Tree[];

// Functions
void MB5_BoardInit(void);
void MB5_SaveInit(void);
void MB5_Create(void);
void MB5_BoardReload(void);
void MB5Ev_OpStarMapView(void);
void MB5Ev_KeyGateCloseStart(s32);
s32 MB5_ComTeresaChoice(u8 *, s32, s32);
void MB5Ev_Redirect(s32, s32, s32);
void MB5Ev_CartRideCheck(void);
void MB5Ev_TeresaCoin(void);
void MB5Ev_KoopaKardCoin(void);
void MB5Ev_KeyGateCloseProc(void);
void MB5Ev_StarShuffle(void);
void MB5_ComTeresaTypeCalc(void);
void MB5_ObjectSetup(void);
void MB5_KeyGateCreate(s16 index);
void MB5Ev_BooRepellentPuff(void);
void MB5Ev_StarMapView(void);
void MB5Ev_BranchMain(s16 (*)[3], s32 *, void **);
void MB5Ev_ItemMove(void);
void MB5Ev_BranchRevOnly(s16 (*)[3], s32 *, void **);
void MB5Ev_CartPass(s32, SpaceData *);
void MB5_TeresaGuideCreate(s16);
void MB5Ev_Whomp(void);
void MB5Ev_ItemUseStart(void);
s32 MB5Ev_ItemTargetChoiceGet(u8 *enabled, s32 barter);
void MB5Ev_ItemToStatus(void);
void MB5Ev_StarGet(void);
void MB5Ev_KeyGateSoundProc(void);
void MB5Ev_Hatena(void);
void MB5Ev_ItemPhoneMove(void);
void MB5Ev_ShopMasu(void);
void MB5Ev_BooRepellent(void);
void MB5Ev_LuckyCharmMove(void);
s32 MB5_ComShopEnterCalc(void);
s32 MB5_ComShopItemCalc(void);
omObjData *MB5Ev_SparkleCreate(Vec *pos, f32 grow, f32 fade, s16 killWhenDone, Vec *velocity, s32 altColor);
void MB5Ev_SparkleMain(omObjData *);
void MB5Ev_WhompDemo();
void MB5Ev_WhompItemRoll(void);
void MB5_MillenniumStarCreateAll(void);
void MB5_TeresaGuideCreateAll(void);
void MB5_BankCoinCreateAll(void);
void MB5_KeyGateCreateAll(void);
void MB5_BankMapIconCreate(void);
void MB5_ShopMapIconCreate(void);
void MB5Ev_Teresa(void);
void MB5Ev_ItemMajinLamp(void);
void MB5Ev_ItemMajinLampStar(void);
void MB5Ev_ItemWarpBlock(void);
void MB5Ev_ItemKinoko(void);
void MB5Ev_ItemShake(void);
void MB5Ev_KSuitStart(void);
void MB5Ev_KSuitEnd(void);
void MB5Ev_ItemShopPhone(void);
void MB5Ev_ItemKoopaPhone(void);
void MB5Ev_ItemStarYoke(void);
void MB5Ev_ItemKeyManUse(void);
void MB5Ev_ItemNullUse(void);
void MB5Ev_ItemExchangeBox(void);
void MB5Ev_ItemGambleCoin(void);
void MB5Ev_ItemAfter5(void);
void MB5Ev_StatusMarkCreateAll(void);
void MB5Ev_ItemKoopaNKinoko(void);
void MB5Ev_ItemNKinoko(void);
void MB5Ev_ItemKoopaRKinoko(void);
void MB5Ev_ItemRKinoko(void);
void MB5Ev_ItemRobBox(void);
void MB5Ev_WhompObjProc(void);
void MB5_CartPlatformProc(void);
s32 MB5_ComItemDecide(void);
void MB5_MillenniumStarEffKill(void);
void MB5_MillenniumStarCreate(s16 index);
s32 MB5Ev_ChoiceGet(s32, s32);
void MB5Ev_StatusMarkKill(s32);
void MB5Ev_WhompDebris(void);
void MB5Ev_CartHitPlayer(void);
void MB5Ev_CartDodgePlayer(void);
void MB5Ev_CartJump(void);
void MB5Ev_CartRide(void);

#endif
