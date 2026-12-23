// Chilly Waters (board_index 0).
//
// Shared board features (star, Boo, bank, item shop, key gates, items, computer players) use the
// same names as the other boards, with MB1. Its own events are the snowman (MB1Ev_Snowman*), the
// slide (MB1Ev_Turuturu*) and the frozen lake (MB1Ev_Lake*), where the ice can break under two
// players. Words such as "puff", "splash" and "crack" describe what the code appears to draw.

#include "common.h"
#include "mallocblock.h"
#include "game/board.h"


void MB1Ev_StarShuffle(void);
void MB1Ev_StarNextPos(void);
void MB1Ev_StarMasuInit(void);
void MB1Ev_StarMapView(void);
void MB1_MillenniumStarCreateAll(void);
void MB1_TeresaGuideCreateAll(void);
void MB1_BankCoinCreateAll(void);
void MB1_KeyGateCreateAll(void);
void MB1_BankMapIconCreate(void);
void MB1_ShopMapIconCreate(void);
void MB1Ev_BranchMerge(s32 masuAbsIndex, s16 arg1, s16 arg2);
void MB1Ev_StatusMarkCreateAll(void);
void MB1Ev_TuruturuMain(void);
void MB1Ev_SnowmanObjMain(void);
s32 MB1Ev_SnowmanPathGet(s32);
void MB1Ev_Teresa(void);
void MB1Ev_ItemMajinLamp(void);
void MB1Ev_ItemMajinLampStar(void);
void MB1Ev_ItemWarpBlock(void);
void MB1Ev_ItemKinoko(void);
void MB1Ev_ItemShake(void);
void MB1Ev_ItemPhoneMove(void);
void MB1Ev_KSuitStart(void);
void MB1Ev_KSuitEnd(void);
void MB1Ev_ItemShopPhone(void);
void MB1Ev_ItemKoopaPhone(void);
void MB1Ev_ItemStarYoke(void);
void MB1Ev_ItemKeyManUse(void);
void MB1Ev_ItemNullUse(void);
void MB1Ev_ItemExchangeBox(void);
void MB1Ev_ItemGambleCoin(void);
void MB1Ev_ItemAfter5(void);
void MB1Ev_ItemKoopaNKinoko(void);
void MB1Ev_ItemNKinoko(void);
void MB1Ev_ItemKoopaRKinoko(void);
void MB1Ev_ItemRKinoko(void);
void MB1Ev_ItemRobBox(void);
s32 MB1_ComItemDecide(void);
void MB1_ObjectSetup(void);
void MB1Ev_SnowmanStart(void);
void MB1_BankCoinUpdate(void);
void MB1_BankCoinCreate(s16);

typedef struct BranchLink {
    /* 0x00 */ s16 link;
    /* 0x02 */ s16 idx;
    /* 0x04 */ s16 rev;
} BranchLink; /* size 6 */

s16 MBComTreeExec(DecisionTreeNonLeafNode *tree);
void MB1_BranchHelpEnd(void);
void MB1Ev_BranchMain(s16 (*masu)[3], BranchLink (*links)[2], DecisionTreeNonLeafNode **trees);

void MB1Ev_After5LineShow(omObjData*);
void MB1Ev_After5NumFade(omObjData*);
void MB1Ev_After5Effect(void);
void MB1Ev_After5ItemMove(s32, s32, f32*);
s32 MB1_ComShopBuyDecide(void);
s32 MB1_ComShopEnterCalc(void);
s32 MB1Ev_YesNoChoiceGet(DecisionTreeNonLeafNode *arg0, s32 arg1);

extern s32 mbWalkNum;
extern RGB mb1ev_After5ColorTbl[2];
extern s32 mb1_After5GrpId[4];
extern void* mb1ev_After5EffData;
extern s16 mb1ev_After5NumData;
extern Object *mb1ev_SnowmanModelA;
extern Object *mb1ev_SnowmanModelB;

extern Object* mb1_BankCoinBaseMdl;
extern Object* mb1_BankCoinMdl[10];
extern omObjData *omPracticeQuitObj;
extern event_table_entry mb1_CommonEventTbl[]; //unknown type
extern event_table_entry mb1_TeresaEventTbl[]; //unknown type
extern event_table_entry mb1_TurnStatusEventTbl[]; //unknown type
extern event_table_entry mb1_SpecialEventTbl[]; //unknown type
extern RectF mb1_OpCameraScissor;
extern s16 mb1ev_StarGuideMasu[8];
extern s16 mb1_ObjectSetupData1; //unknown type
extern s16 mb1_ObjectSetupData2[]; //unknown type

extern s16 mb1ev_StarFlag[STAR_POSITIONS_TOTAL];
extern s16 mb1ev_StarMasu[STAR_POSITIONS_TOTAL];
extern s16 mb1ev_StarShuffleTbl1[STAR_POSITIONS_TOTAL];
extern s16 mb1ev_StarShuffleTbl2[STAR_POSITIONS_TOTAL];
extern MBHelpWin* mb1_BranchStickHelp;
extern MBHelpWin* mb1_BranchBtnHelp;
extern MBHelpWin* mb1_BranchMapScrollHelp;
extern MBHelpWin* mb1_BranchMapOverheadHelp;
extern MBHelpWin* mb1_BranchItemHelp;
extern Object *mb1ev_SnowmanPuffModel;



extern DecisionTreeNonLeafNode *mb1ev_Branch3RevComTree[];  // ai
extern s16 mb1ev_Branch3RevMasu[][3];                       // spaces
extern BranchLink mb1ev_Branch3RevLink[][2];                // chain
extern DecisionTreeNonLeafNode *mb1ev_Branch2ComTree[];     // ai
extern s16 mb1ev_Branch2Masu[][3];                          // spaces
extern BranchLink mb1ev_Branch2Link[][2];                   // chain

extern s16 mb1ev_Branch2RevMasu[][3];             // spaces
extern BranchLink mb1ev_Branch2RevLink[][2];      // chain
extern DecisionTreeNonLeafNode *mb1ev_Branch2RevTree[];  // ai

extern s16 mb1ev_Branch14Masu[][3];             // spaces
extern BranchLink mb1ev_Branch14Link[][2];      // chain
extern DecisionTreeNonLeafNode *mb1ev_Branch14Tree[];  // ai

extern DecisionTreeNonLeafNode *mb1ev_Branch3Tree[];  // ai
extern s16 mb1ev_Branch3Masu[][3];                    // spaces
extern BranchLink mb1ev_Branch3Link[][2];             // links
extern DecisionTreeNonLeafNode *mb1ev_Branch12Tree[];
extern s16 mb1ev_Branch12Masu[][3];
extern BranchLink mb1ev_Branch12Link[][2];
