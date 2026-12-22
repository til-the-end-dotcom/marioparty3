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

// Shared functions without names that this board relies on (meanings inferred from use):
//   func_800ED20C_shared_board  walks a player to a space
//   func_800D771C_shared_board  adds a map icon that follows a model
//   func_800D7790_shared_board  adds a map icon at a fixed position
//   func_800D76A0_shared_board  opens the path choice arrows
//   func_800D7518_shared_board  returns the path chosen
//   func_800EF0D8_shared_board  picks a random player, weighted by rank
//   func_800DBEC0_shared_board / func_800DB884_shared_board  hide / show a player's turn display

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
extern RectF mb3_OpScissorRect;
extern event_table_entry mb3_CommonEventTbl[];
extern event_table_entry mb3_TeresaEventTbl[];
extern event_table_entry mb3_TurnStatusEventTbl[];
extern event_table_entry mb3_SpecialEventTbl[];
extern s16 mb3ev_StarGuideMasu[];
extern Object *mb3_StarGuideMdl[];
extern Process *mb3ev_StarGuideInProc;
extern Object *mb3ev_StarGuideInMdl;
extern s32 mb3_ComTeresaType;
extern s32 mb3_ComTeresaPlayer;
extern Object *mb3_GateBaseMdl;
extern Object *mb3_GateMdl[];
extern s32 mb3_GateOpenSfx[];
extern s32 mb3_GateLateSfx[];
extern s32 mb3_GateCloseSfx[];
extern s16 mb3_BankMapMasu[];
extern s16 mb3_BankMapPos[][2];
extern s16 mb3_ShopMapMasu[];
extern s16 mb3_ShopMapPos[][2];
extern u8 *mb3_ShopMenuEnable;
extern s8 mb3_ShopItemTbl[2][5][7];
extern s32 mb3_ShopMenuHost;
extern s32 mb3_ShopMenuList;
extern Object *mb3_KoopaKardMdl;
extern omObjData *mb3_KinokoIconObj[];
extern Object *mb3_KinokoIconMdl[];
extern s32 mb3_BooPuffSpr;
extern s32 mb3_BooPuffPlayer;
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
extern Object *mb3_BankCoinFlyBaseMdl;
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
extern const u8 mb3_PadBitTbl[];
extern s32 mb3_ComShopLeaveF;
extern s32 mb3_ShopNo;
extern void *mb3_ComShopEnterTree[];
extern s32 mb3_TeresaGuideBaseMdl;
extern s32 mb3_TeresaGuideMdl[1];
extern s16 mb3_PhoneSprLo;
extern s32 mb3_PhoneEffectAngle[];
extern Vec2f mb3_RobItemSrcPos[];
extern Vec2f mb3_RobItemDestPos[];
extern u32 *D_80101734_shared_board[];
extern Unk3 *mb3_BranchStickHelp;
extern Unk3 *mb3_BranchBtnHelp;
extern Unk3 *mb3_BranchItemHelp;
extern Unk3 *mb3_BranchMapScrollHelp;
extern Unk3 *mb3_BranchMapOverheadHelp;
extern s16 mb3_TeresaGuideMasu[];
extern s16 mb3_TeresaGuideMapPos[][2];
extern Object *mb3_BankCoinBaseMdl;
extern s16 mb3_BankCoinMasu[];
extern Vec mb3_BankCoinOfs[];
extern Vec mb3_BankCoinRot[];
extern s32 mb3_GateLateSfxDelay[];
extern s16 mb3ev_StarMasu[];
extern Vec2f mb3_TeresaSprDir[];
extern Vec2f mb3_TeresaSprPos[];
extern Vec2f mb3_BooPuffOfs[];
extern s32 mb3_ComBarterTarget;
extern s32 mb3_ComRobTarget;
extern s32 mb3_After5GrpId[4];
extern RGB mb3_After5ColorTbl[];
extern GW_SYSTEM GwSystem;
extern DecisionTreeNonLeafNode mb3_ComNKinokoTargetTree;
extern DecisionTreeNonLeafNode mb3_ComRKinokoPickTree;
extern DecisionTreeNonLeafNode mb3_ComRKinokoTargetTree;
extern Process *mb3_StarGuideFloatProc[8];
extern s16 mb3_StarAheadFlag[];
extern Object *mb3ev_JumpObj1Mdl;
extern Object *mb3ev_JumpObj2Mdl;
extern s32 mb3_PhoneSpr;
extern s32 mb3_ShopPhoneComTree[];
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
extern Object *mb3_After5EffectMdl;
extern Vec2f mb3_ItemUsePos[4];
extern Vec2f mb3_ItemMoveDestPos[4];
extern DecisionTreeNonLeafNode mb3_KeyUseComTree[1];
extern u8 D_800CB99C_main;
extern s32 D_8010197C_shared_board[];
extern u8 mb3_TeresaCoinTurnTbl[6][3];
extern u8 mb3_TeresaCoinSaveTbl[14][3];
extern u16 D_800C9520_main[];
extern Object *mb3_GambleGuyMdl;
extern s32 mb3_GambleTarget;
extern GameGuyReward mb3_GambleRewardTbl[7];
extern u8 mb3_GambleMgPct[4];
extern u8 mb3_GambleMgTbl[4];
extern s32 mb3_TeresaMirrorF[7];
extern s32 mb3_TeresaComRankPct[3];
extern u8 mb3_TeresaResultTbl[8];
extern Object *mb3_TeresaCoinBaseMdl;
extern s32 mb3ev_StarStolenF;
extern D_800CCF58_main_Struct *D_800CCF58_main;
extern HmfModel *HmfModelData;
extern s8 *mb3_ComShopItemPct[8];
extern u8 *mb3_ComShopItemTbl[8];
extern DecisionTreeNonLeafNode *mb3_ComShopKeyTree[2];
extern DecisionTreeNonLeafNode *mb3_ComShopSkipTree[2];
extern u8 D_80100F94_shared_board[];
extern const VecTbl8 mb3_SparkleDirTbl;
extern s16 D_800CDBC8_main;
extern const f64 mb3_ItemSprScaleOfs;
extern u32 mb3_BankMotTbl[2];
extern DecisionTreeNonLeafNode mb3_KoopaKardComTree[2];
extern u8 mb3_GateMdlTbl[][2];
extern u32 *mb3_GateMotTbl[];
extern s16 mb3_GateMasu[];
extern s16 mb3_GateDirMasu[][2];
extern s16 mb3_GateMapPos[][2];
extern s16 mb3ev_Branch2Masu[][3];
extern s32 mb3ev_Branch2Link[];
extern void *mb3ev_Branch2ComTree[];
extern s16 mb3ev_Branch6Masu[][3];
extern s32 mb3ev_Branch6Link[];
extern void *mb3ev_Branch6ComTree[];
extern void *mb3ev_Branch1RevComTree;
extern s16 mb3ev_Branch1RevMasu[3];
extern s32 mb3ev_Branch1RevLink;
extern s16 mb3_StarGuideFlag[];
extern s32 mb3_StarGuideBaseMdl;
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
void MB3Ev_StarGuideIn(void);
void MB3Ev_StarGuideJump(UnkMBGuideData *guide);
void MB3_GateClose(s32 gateNo);
s32 MB3_ComTeresaChoice(u8 *enabled, s32 menuType, s32 noCancel);
void func_800EC3E4_shared_board(void);
void MB3Ev_TeresaCoin(void);
void MB3_BankCoinFly(void);
void MB3_GateCloseProc(void);
void MB3Ev_StarGet(void);
void MB3_ComTeresaTypeCalc(void);
void MB3_GateCreate(s16 gateNo);
void MB3_GateLateSfx(void);
void MB3_KinokoIconUpdate(omObjData *obj);
Process *MB3Ev_ItemMoveCreate(s32 spriteGroup, s16 startX, s16 startY, s16 endX, s16 endY, s16 duration);
void MB3_BooRepellentPuff(void);
void MB3Ev_BranchMain(SpaceTriple *masu, s32 *linkTbl, void **comTrees);
GW_PLAYER *MBPlayerGet(s32 playerIndex);
void MB3_ItemUseIn(void);
s32 MB3_ComShopItemCalc(void);
void MB3_SparkleUpdate(omObjData *obj);
s16 MBComTreeExec(void *);
void MB3_TeresaGuideCreate(s16 teresaNo);
s16 MBMasuLinkMasuIdGet(u16 linkIdx, u16 spaceIdx);
void MBMoveNextMasuSet(s16 playerNo, s16 arg1, s16 arg2);
s32 MB3_ComTargetPlayerChoice(u8 *enabled, s32 barterF);
void MBDlgWinClose(void);
void MBDlgWinInsertCreate(s16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void MBDlgWinKill(void);
s32 MBItemFindEmpty(s32 arg0);
void MBItemRemoveEmpty(s32 arg0);
s32 MBItemSelNoGet(void);
Object *MBModelCreate(u8 arg0, u32 *arg1);
void MBModelKill(Object *arg0);
void MBPlayerMotionLoad(s32 arg0, s32 arg1, s32 arg2);
void MBPlayerVibrate(s16 playerIndex, s16 vibrationStrength);
s32 MBRand(f32 arg0);
void MBStatusItemPosSet(s32 playerNo, s32 arg1, s16 arg2, s16 arg3);
void MBStatusItemPriSet(s32 playerNo, s32 arg1, u16 arg2);
void MBStatusItemSprKill(s32 playerIndex);
void MBStatusItemTPLvlSet(s32 playerNo, s32 arg1, s16 arg2);
void MBWinInsertOpen(s32 arg0, char *arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5);
void func_800E2260_shared_board(s32 arg0, char *arg1);
void func_800EC3C0_shared_board(s32 arg0);
s32 func_800EF0D8_shared_board(s32 arg0);
s32 MBCameraStopCheck(void);
Unk3 *func_800E210C_shared_board(s16 arg0, s16 arg1, u8 arg2);
void MBHelpWinKill(Unk3 *arg0);
SpaceData *MBMasuGet(s16 arg0);
void MBModelDispOff(Object *arg0);
Object *MBModelLinkCreate(Object *src);
s32 func_800D771C_shared_board(s8 arg0, Object *arg1, s16 arg2, s16 arg3);
void MBModelTempAllocFree(Object *arg0);
s32 func_800EDC40_shared_board(void);
s32 MBMasuEventCall(s16 arg0, s16 arg1);
s16 func_800FF834_shared_board(void);
void MBStatusItemPosGet(s32 playerIndex, s32 itemIndex, s32 *xPos, s32 *yPos);
void MBStatusItemScaleSet(s32 playerNo, s32 arg1, f32 arg2, f32 arg3);
void func_800F6848_shared_board(s32 playerNo, s32 arg1, f32 *arg2, f32 *arg3);
s32 BoardPlayerRankCalc(s32 player);
s16 MBPlayerTurnGet(void);
void func_800DA778_shared_board(s32 arg0);
void MB3Ev_ItemPhoneMove(void);
void MB3Ev_ShopMasu(void);
void MB3_BooRepellentUse(void);
void MBStatusItemRotSet(s32 playerNo, s32 arg1, f32 arg2);
void *MBPlayerVibrateObjCreate(s16 playerNo, s16 vibrateStrength, s32 sleepTime);
s32 MB3Ev_YesNoChoiceGet(s32 comChoice);
Process *MBCameraZoomMotStart(f32 arg0);
s32 MB1Ev_YesNoChoiceGet(DecisionTreeNonLeafNode *arg0, s32 arg1);
void MB3_GambleGuyFly(void);
s32 MB3_ComShopEnterCalc(void);
void func_8001ED54_main(s16 arg0);
void func_800D9F5C_name_81(Object *arg0, Vec *arg1, s32 arg2);
void MBStatusItemOfsApply(s32 playerNo, s32 arg1, f32 arg2, f32 arg3);
void MBModelDispOn(Object *);
void MB3_StarGuideCreate(s16 place);
void func_8001E888_main(s16, f32, f32, s32, s32, char *, s32);
void MB3Ev_StarShuffle(void);
void MB3Ev_Jump(void);
Process *func_800ED75C_shared_board(Vec *, Vec *, Vec *, f32);
Process *func_800ED5E0_shared_board(Vec *, Vec *, Vec *, f32);
void func_800EE688_shared_board(Object *, f32, f32);
s32 func_800EE694_shared_board(Object *);
void MBPlayerSpeedSet(s32, f32);

#endif
