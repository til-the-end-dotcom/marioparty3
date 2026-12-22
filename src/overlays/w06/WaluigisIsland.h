#ifndef WALUIGIS_ISLAND_BOARD_H
#define WALUIGIS_ISLAND_BOARD_H

// Waluigi's Island board (overlay w06).
//
// MB6_Create (first load) and MB6_BoardReload (after a minigame) set the board up with
// MB6_ObjectSetup, which registers this board's item hooks and creates its models. The shared
// board code then runs the turns and calls back here through the hooks and event tables.
//
// MB6_...    board setup, models and computer player choices
// MB6Ev_...  events: spaces, junctions, items, Boo, the bomb, path switch, warp holes,
//            pitfall and roulette
// mb6_...    board data; mb6ev_... event data
//
// Board state kept in GwSystem.boardData.halfWordBytes:
//   [0]  path switch position (0 or 1)
//   [1]  bomb countdown (starts at 5)
//   [2]  index of the space type drawn for the random spaces (-1 before the first draw)

#include "common.h"
#include "game/board.h"

// Shared functions used here that this board relies on (meanings inferred from use):
//   MBPlayerTurnMasu  walks a player to a space
//   MBMapFullIconObjAdd  adds a map icon that follows a model
//   MBMapFullIconPosAdd  adds a map icon at a fixed position
//   MBArrowSelSpacesCreate  opens the path choice arrows
//   MBArrowSelWait  returns the path chosen
//   func_800EF0D8_shared_board  picks a random player, weighted by rank
//   MBDiceNumberKill / MBDiceNumberDisp  hide / show a player's turn display

typedef struct MasuIdTable {
    /* 0x00 */ s32 entries[3];
} MasuIdTable; // size 0xC

typedef struct ModelIdTable {
    /* 0x00 */ s32 entries[3];
} ModelIdTable; // size 0xC

typedef struct MessageTable {
    /* 0x00 */ s32 entries[4];
} MessageTable; // size 0x10

typedef struct BranchLink {
    /* 0x00 */ s16 link;
    /* 0x02 */ s16 idx;
    /* 0x04 */ s16 rev;
} BranchLink; // size 0x6

typedef struct {
    /* 0x00 */ u16 multiplier;
    /* 0x02 */ u16 threshold;
} GameGuyReward;

typedef s16 SpaceTriple[3];
typedef s16 SpacePair[2];
typedef BranchLink BranchPair[2];

typedef struct {
    u8 unk[4];
} Unk4Bytes;

typedef struct ChanceTable {
    /* 0x00 */ s32 entries[4];
} ChanceTable; // size 0x10

// Work data of MB6Ev_Roulette.
typedef struct RouletteWork {
    /* 0x00 */ Vec dir;
    /* 0x0C */ char pad0C[4];
    /* 0x10 */ Vec pos;
    /* 0x1C */ char pad1C[4];
    /* 0x20 */ ChanceTable comHitPct;  // computer, arrow on its chosen place
    /* 0x30 */ ChanceTable comPct;     // computer, any time
    /* 0x40 */ ChanceTable linkTbl;    // s16 pairs, one per arrow place
    /* 0x50 */ ChanceTable linkIdxTbl; // s16 pairs, one per arrow place
} RouletteWork; // size 0x60

typedef struct WarpBlockSwapWork {
    /* 0x00 */ s16 startX;
    /* 0x02 */ s16 startY;
    /* 0x04 */ s16 endX;
    /* 0x06 */ s16 endY;
    /* 0x08 */ s16 duration;
    /* 0x0A */ s16 spriteGroup;
} WarpBlockSwapWork;

// Work data of MB6_GambleGuyEffect.
typedef struct {
    /* 0x00 */ Object *effect;
    /* 0x04 */ Object *target;
    /* 0x08 */ s32 motion;
    /* 0x0C */ s32 stopF;
} EffectWork;

// One sparkle made by MB6_SparkleCreate.
typedef struct SparkleWork {
    /* 0x00 */ Vec vel;
    /* 0x0C */ f32 alpha;
    /* 0x10 */ f32 grow;
    /* 0x14 */ f32 fade;
    /* 0x18 */ Object *model;
    /* 0x1C */ u16 killF;
} SparkleWork; // size 0x20

void MB6Ev_BranchMerge1(void);
void MB6Ev_Branch1(void);
void MB6Ev_Branch2(void);
void MB6Ev_Branch3(void);
void MB6Ev_Branch4(void);
void MB6Ev_Branch5(void);
void MB6Ev_Branch6(void);
void MB6Ev_Branch7(void);
void MB6Ev_Branch8(void);
void MB6Ev_Branch9(void);
void MB6Ev_Branch10(void);
void MB6Ev_Branch11(void);
void MB6Ev_Branch12(void);
void MB6Ev_Branch13Rev(void);
void MB6Ev_Branch14Rev(void);
void MB6Ev_Branch15Rev(void);
void MB6Ev_Branch16Rev(void);
void MB6Ev_Branch18Rev(void);
void MB6Ev_Branch19Rev(void);
void MB6Ev_BranchMerge2(void);
void MB6Ev_BranchMerge3(void);
void MB6Ev_BranchMerge4(void);
void MB6Ev_BranchMerge5(void);
void MB6Ev_BranchMerge6(void);
void MB6Ev_BranchMerge7(void);
void MB6Ev_BranchMerge8(void);
void MB6Ev_BranchMerge9(void);
void MB6Ev_BranchMerge10(void);
void MB6Ev_BranchMerge11(void);
void MB6Ev_BranchMerge12(void);
void MB6Ev_BranchMerge13(void);
void MB6Ev_BranchMerge14(void);
void MB6Ev_BranchMerge15(void);
void MB6Ev_BranchMerge16(void);
void MB6Ev_BranchMerge17(void);
void MB6Ev_BranchMerge18(void);
void MB6Ev_BranchMerge19(void);
void MB6Ev_Pitfall(void);
void MB6Ev_BranchMerge20(void);
void MB6Ev_KeyManMasu(void);
void MB6Ev_StarMasu(void);
void MB6Ev_BankMasu(void);
void MB6Ev_ShopMasu(void);
void MB6_GateClose0(void);
void MB6_GateClose1(void);
void MB6Ev_NKinokoTurnStart(void);
void MB6Ev_RKinokoTurnStart(void);
void MB6Ev_RandomMasuPick(void);
void MB6Ev_WarpHole(void);
s32 MB6_ComTeresaChoice(u8 *enabled, s32 menuType, s32 noCancel);
void MB6_ObjectSetup(void);
void MB6_BombAnimKill(void);
void MB6Ev_BranchMain(s16 (*masu)[3], BranchLink (*links)[2], DecisionTreeNonLeafNode **trees);
s32 MB6_ComShopItemCalc(void);
s32 MB6_ComShopEnterCalc(void);
void MB6Ev_StarMapView(void);
void MB6_MillenniumStarCreate(s16 place);
void MB6Ev_Hatena(void);
void MB6Ev_Roulette(void);
void MB6Ev_Bomb(void);
void MB6Ev_PathSwitch(s32 masuId);
void MB6_GateCloseProc(void);
void MB6Ev_ActionTimeSpr(void);
void MB6Ev_TeresaCoin(void);
void MB6_BankCoinFly(void);
void MB6_BombBlast(void);
void MB6Ev_StarGet(void);
void MB6_GateCreate(s16 gateNo);
void MB6_KinokoIconUpdate(omObjData *obj);
void MB6_TeresaGuideCreate(s16 teresaNo);
void MB6_BankCoinCreate(s16 coinNo);
void MB6_BankCoinHide(void);
void MB6_BooRepellentUse(void);
void MB6Ev_Teresa(void);
void MB6Ev_ItemMajinLamp(void);
void MB6Ev_ItemUseStart(void);
void MB6Ev_ItemMajinLampStar(void);
void MB6Ev_ItemWarpBlock(void);
void MB6Ev_ItemRobBox(void);
void MB6Ev_KSuitStart(void);
void MB6Ev_KSuitEnd(void);
void MB6Ev_ItemKinoko(void);
void MB6Ev_ItemShake(void);
void MB6Ev_ItemPhoneMove(void);
void MB6Ev_ItemNKinoko(void);
void MB6Ev_ItemRKinoko(void);
void MB6Ev_ItemShopPhone(void);
void MB6Ev_ItemKoopaPhone(void);
void MB6Ev_ItemStarYoke(void);
void MB6Ev_ItemKeyManUse(void);
void MB6Ev_ItemNullUse(void);
void MB6Ev_ItemExchangeBox(void);
s32 MB6Ev_ItemTargetChoiceGet(u8 *enabled, s32 barterF);
void MB6Ev_ItemGambleCoin(void);
void MB6Ev_ItemAfter5(void);
void MB6Ev_ItemKoopaNKinoko(void);
void MB6Ev_ItemKoopaRKinoko(void);
s32 MB6_ComItemDecide(void);
void MB6_MillenniumStarCreateAll(void);
void MB6_TeresaGuideCreateAll(void);
void MB6_BankCoinCreateAll(void);
void MB6_GateCreateAll(void);
void MB6_BankMapIconCreate(void);
void MB6_ShopMapIconCreate(void);
void MB6_WarpExitCreate(void);
void MB6_WarpHoleCreateAll(void);
void MB6_BombCreate(void);
void MB6_PathSwitchCreate(void);
void MB6Ev_RandomMasuSet(void);
void MB6_KinokoIconInitAll(void);
void MB6_LuckyCharmFly(void);
void MB6Ev_KoopaKard(void);
void MB6_SparkleUpdate(omObjData *obj);

#endif
