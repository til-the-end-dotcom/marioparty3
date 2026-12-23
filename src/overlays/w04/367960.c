#include "common.h"
#include "../ovl_80_shared_board/105D50.h"
#include "../ovl_80_shared_board/FA250.h"

// Woody Woods, the fourth board. Its forks have arrow signs that decide the way a player goes, and
// events that switch them. The rest is the board code every board has: star and Boo, shops, bank,
// item events, Game Guy, happening spaces and the computer player's decisions.


void MB4_HatenaEventA(void);
void MB4_HatenaEventB(void);
void MB4_ArrowHatenaExec(s32);

void MB4_GateCloseStart(s32);

s32 MB4_ComTeresaChoice(u8 *, s32, s32);

void MBWinCloseKill(void);

extern s16 mb4ev_StarGuideMasu[];

void MB4Ev_ActionTimeSpr(void);

void MB4_SparkProc(void);

void MB4_KardSparkProc(void);

void MB4Ev_KeyGateCloseProc(void);

void MB4_StarGetProc(void);

void MB4Ev_StarShuffle(void);

void MB4_ComTeresaTypeCalc(void);
extern s32 mb4_ComTeresaType;
extern s32 mb4_ComTeresaTarget;

void MB4_ObjectSetup(void);

extern Object *mb4_KeyGateModelBase;
extern Object *mb4_KeyGateModel[];
void MB4_KeyGateCreate(s16 gateNo);

extern Object *mb4_KeyGateModel[];
extern s32 mb4_KeyGateCloseSfx[];

extern Object *mb4_KeyGateModelBase;
extern s16 mb4_BankMapIconMasu[];
extern s16 mb4_BankMapIconOfs[][2];

extern s16 mb4_ShopMapIconMasu[];
extern s16 mb4_ShopMapIconOfs[][2];

extern u8 *mb4ev_ShopItemEnabled;
extern s8 mb4ev_ShopItemList[2][5][7];
extern s32 mb4ev_ShopCurShop;
extern s32 mb4ev_ShopCurList;

Process *MB4Ev_ItemMoveCreate(s32 spriteGroup, s16 startX, s16 startY, s16 endX, s16 endY,
                           s16 duration);

extern Object *mb4ev_KoopaKardModel;

extern omObjData *mb4ev_StatusMarkObj[];
extern Object *mb4ev_StatusMarkModel[];

extern omObjData *mb4ev_StatusMarkObj[];
extern Object *mb4ev_StatusMarkModel[];
void MB4Ev_StatusMarkModelCreate(s32 playerNo, s32 type);
void MB4_StatusModelStart(u32 index);
void MB4_StatusModelObjKillAll(void);

extern s32 mb4ev_BooRepellentPuffSpr;
extern s32 mb4ev_BooRepellentPlayer;
void MB4Ev_BooRepellentPuff(void);

extern Object *mb4_BankCoinMdl[10];

extern s32 D_80101040_shared_board[];
void MB4Ev_ItemUseStart(void);
extern Object *mb4ev_KoopaKardCoinModel;
void MB4_BankCoinUpdate(void);

extern RectF mb4_OpCameraScissor;
void MB4Ev_StarMapView(void);

void MB4Ev_BranchMain(s16 (*)[3], s32 *, void **);
extern s16 mb4ev_RevBranch1EventMasu[3][3];
extern s32 mb4ev_RevBranch1EventLink[];
extern void *mb4ev_RevBranch1EventTree[];

void MB4Ev_BranchMain(s16 (*)[3], s32 *, void **);
extern s16 mb4ev_RevBranch2EventMasu[3][3];
extern s32 mb4ev_RevBranch2EventLink[];
extern void *mb4ev_RevBranch2EventTree[];

void MB4Ev_BranchMain(s16 (*)[3], s32 *, void **);
extern s16 mb4ev_RevBranch3EventMasu[3][3];
extern s32 mb4ev_RevBranch3EventLink[];
extern void *mb4ev_RevBranch3EventTree[];

void MB4Ev_BranchMain(s16 (*)[3], s32 *, void **);
extern s16 mb4ev_RevBranch4EventMasu[3][3];
extern s32 mb4ev_RevBranch4EventLink[];
extern void *mb4ev_RevBranch4EventTree[];

void MB4Ev_BranchMain(s16 (*)[3], s32 *, void **);
extern s16 mb4ev_RevBranch5EventMasu[3][3];
extern s32 mb4ev_RevBranch5EventLink[];
extern void *mb4ev_RevBranch5EventTree[];

void MB4Ev_BranchMain(s16 (*)[3], s32 *, void **);
extern s16 mb4ev_RevBranch6EventMasu[3][3];
extern s32 mb4ev_RevBranch6EventLink[];
extern void *mb4ev_RevBranch6EventTree[];

void MB4Ev_BranchMain(s16 (*)[3], s32 *, void **);
extern s16 mb4ev_RevBranch7EventMasu[3][3];
extern s32 mb4ev_RevBranch7EventLink[];
extern void *mb4ev_RevBranch7EventTree[];

extern Object *mb4ev_MillenniumStarInModel;
extern Process *mb4ev_MillenniumStarInProc;

extern s16 mb4ev_Branch1Masu[3][3];
extern s32 mb4ev_Branch1Link[];
extern void *mb4ev_Branch1Tree[];

typedef struct {
    /* 0x00 */ Object *obj1;
    /* 0x04 */ Object *obj2;
    /* 0x08 */ s32 state;
    /* 0x0C */ s32 flag;
} ModelAnimWork;

typedef struct {
    u8 unk[4];
} Unk4Bytes;
extern const u8 mb4ev_ChoicePadBit[];
s32 MB4_ComShopItemCalc(void);

typedef struct UnkStar {
    /* 0x00 */ char unk_00[8];
    /* 0x08 */ Vec pos;
} UnkStar; // sizeof?

typedef struct UnkStarWork {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ Vec unk_0C;
} UnkStarWork; /* size >= 0x18 */

typedef struct SparkleWork {
    Vec vel;
    f32 alpha;
    f32 grow;
    f32 fade;
    Object *model;
    u16 killF;
    char unk_1E[2];
} SparkleWork; // sizeof 0x20

extern s32 mb4_TeresaModelBase;
extern s32 mb4_TeresaModel[1];
void MB4_TeresaGuideCreate(s16);

s16 MBComTreeExec(void *);
extern s32 mb4_ComShopLeaveF;
extern s32 mb4ev_ShopSide;
extern void *mb4_ComShopEnterTree[];

GW_PLAYER *MBPlayerGet(s32 playerIndex);

s16 MBMasuLinkMasuIdGet(u16 linkIdx, u16 spaceIdx);

void MBMoveNextMasuSet(s16 playerNo, s16 link, s16 idx);

void MBMoveBackMasuSet(s16 playerNo, s16 link, s16 idx);

extern s16 mb4ev_PhoneWaveSprId;
extern s32 mb4ev_PhoneWaveAngle[];

s32 MB4Ev_ItemTargetChoiceGet(u8 *, s32);
extern Vec2f mb4ev_RobItemStartPos[];
extern Vec2f mb4ev_RobItemEndPos[];
extern u32 *D_80101734_shared_board[];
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

extern s16 mb4ev_StarSwapMinIndex[];
extern s16 mb4ev_StarShuffleOrder[];

extern s16 mb4ev_StarFlag[];
extern s16 mb4ev_StarMasu[];
void MBMasuTypeSet(s16 spaceIdx, s32 newSpaceType);

extern Unk3 *mb4_BranchStickHelp;
extern Unk3 *mb4_BranchBtnHelp;
extern Unk3 *mb4_BranchItemHelp;
extern Unk3 *mb4_BranchMapScrollHelp;
extern Unk3 *mb4_BranchMapOverheadHelp;
s32 MBCameraStopCheck(void);
Unk3 *MBHelpWinCreate(s16 type, s16 y, u8 hideable);

extern Unk3 *mb4_BranchStickHelp;
extern Unk3 *mb4_BranchBtnHelp;
extern Unk3 *mb4_BranchItemHelp;
extern Unk3 *mb4_BranchMapScrollHelp;
extern Unk3 *mb4_BranchMapOverheadHelp;
void MBHelpWinKill(Unk3 *work);

extern Object *mb4_MillenniumStarModel[8];
extern Object *mb4_MillenniumStarModelBase;
extern Process *mb4_MillenniumStarEffProc[8];
extern s16 mb4_MillenniumStarModelMasu[];
extern s16 mb4_MillenniumStarMapIconOfs[][2];
SpaceData *MBMasuGet(s16 spaceIdx);
s32 MBMapFullIconObjAdd(s8 type, Object* obj, s16 ofsX, s16 ofsY);
Process *MBModelFloatCreate(Object* model, f32 speed, f32 range);

extern s16 mb4_TeresaMasu[];
extern s16 mb4_TeresaMapIconOfs[][2];
SpaceData *MBMasuGet(s16 spaceIdx);
void MBModelDispOff(Object* object);
Object *MBModelLinkCreate(Object *src);
s32 MBMapFullIconObjAdd(s8 type, Object* obj, s16 ofsX, s16 ofsY);

extern Object *mb4_BankCoinBaseMdl;
extern s16 mb4_BankCoinMasu[];
extern Vec mb4_BankCoinOfs[];
extern Vec mb4_BankCoinRot[];
SpaceData *MBMasuGet(s16 spaceIdx);
void MBModelDispOff(Object* object);
Object *MBModelLinkCreate(Object *src);
void MBModelTempAllocFree(Object* object);

extern s32 mb4_KeyGateOpenSfx2Delay[];
extern s32 mb4_KeyGateOpenSfx2[];

extern s32 mb4_KeyGateOpenSfx[];
extern s32 mb4_KeyGateOpenSfx2[];
void MB4Ev_KeyGateSoundProc(void);
void MBMotionSet(Object *object, s16 motionNo, u16 attr);

extern s16 mb4ev_StarMasu[];
s32 MBMasuEventCall(s16 spaceIdx, s16 type);
s16 func_800FF834_shared_board(void);

extern Vec2f mb4ev_TeresaSprDir[];
extern Vec2f mb4ev_TeresaSprPos[];
extern Vec2f mb4ev_BooRepellentPuffOfs[];
void MBStatusItemPosGet(s32 playerIndex, s32 itemIndex, s32 *xPos, s32 *yPos);

extern s32 mb4_ComBarterTarget;
extern s32 mb4_ComPlunderTarget;
s32 MBWinComWaitGet(void);

void MBStatusItemPosGet(s32 playerIndex, s32 itemIndex, s32 *xPos, s32 *yPos);
void MBStatusItemScaleSet(s32 playerNo, s32 itemNo, f32 xScale, f32 yScale);

u16 MBMotionCheck(Object* object);
void MBMotionSet(Object *object, s16 motionNo, u16 attr);
void MBModelDispFlagOn(Object* object);

extern s32 mb4ev_After5GrpId[4];

extern RGB mb4ev_After5Color[];
extern s32 mb4ev_After5GrpId[4];

extern DecisionTreeNonLeafNode *mb4_ComNKinokoTargetTrees[];
extern DecisionTreeNonLeafNode mb4_ComNKinokoSelfTree[];
void MBComTargetPlayerSet(s32 playerNo);

extern DecisionTreeNonLeafNode *mb4_ComRKinokoSelfTrees[];
extern DecisionTreeNonLeafNode *mb4_ComRKinokoTargetTrees[];
void MBComTargetPlayerSet(s32 playerNo);

s16 MBRandCheck100(s8 percent);

extern GW_PLAYER GwPlayer[5]; // 5 players due to remnants of mp2's bowser bomb
extern GW_SYSTEM GwSystem;
extern s16 mbDlgWinId;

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
void MBStatusItemSprPosGet(s32 playerNo, s32 itemNo, f32 *x, f32 *y);

extern omObjData *mb4_ArrowSignModel[];
void MB4_ArrowSignCreate(s32);
void MB4_ArrowSignUpdate(void);

extern s16 mb4ev_Branch5Masu[][3];
extern s32 mb4ev_Branch5Link[];
extern void *mb4ev_Branch5Tree[];

extern s16 mb4ev_Branch2Masu[][3];
extern s32 mb4ev_Branch2Link[];
extern void *mb4ev_Branch2Tree[];

extern s16 mb4ev_Branch4Masu[][3];
extern s32 mb4ev_Branch4Link[];
extern void *mb4ev_Branch4Tree[];

extern event_table_entry mb4ev_EventTbl1[];
extern event_table_entry mb4ev_EventTbl2[];
extern event_table_entry mb4ev_EventTbl3[];
extern event_table_entry mb4ev_EventTbl4[];
void MB4_HatenaEvent(void);

extern s16 mb4ev_ArrowSignFlag[];

extern s32 mb4ev_PhoneSprId;
extern s32 mb4ev_ShopPhoneComTree[];
void MB4Ev_ItemPhoneMove(void);
void MB4_ShopExec(void);

void MB4Ev_BooRepellent(void);

extern s32 mb4ev_StarGuideFaceTbl[7];
extern s32 mb4ev_StarGuideMesTbl[7];

extern s32 mb4_ComNKinokoTarget;

extern s32 mb4_ComRKinokoTarget;

extern Object *mb4ev_After5Model;

extern Vec2f mb4ev_ItemStartPos[4];

extern Vec2f mb4ev_ItemUsePos[4];

extern Vec2f mb4ev_ItemUsePos[4];
extern DecisionTreeNonLeafNode mb4ev_KeyDropComTree[1];
extern u8 D_800CB99C_main;
extern s32 D_8010197C_shared_board[];

void MBStatusItemRotSet(s32 playerNo, s32 itemNo, f32 angle);

void MBModelJumpSet(Object* object, f32 speed, f32 gravity);

void *MBPlayerVibrateObjCreate(s16 playerNo, s16 vibrateStrength, s32 sleepTime);
void *MBPlayerVibrateObjCreate(s16 playerNo, s16 vibrateStrength, s32 sleepTime);
extern u8 mb4ev_TeresaCoinByTurn[6][3];
extern u8 mb4ev_TeresaCoinCutByPress[14][3];
extern u16 D_800C9520_main[];

u16 MBMotionStartCheck(Object* object);
extern u32 mb4ev_ShopMotionTblB[2];
extern u32 mb4ev_ShopMotionTblA[2];
extern s32 mb4ev_ShopLastTurnMes[2];
extern s32 mb4ev_ShopFullMes[2];
extern s32 mb4ev_ShopNoCoinMes[2];
extern s32 mb4ev_ShopWelcomeMes[2];
extern u8 mb4ev_ShopListByTurnRank[2][3][4];
extern s32 mb4ev_ShopListMesTbl[5][2];
extern u8 mb4ev_ShopGiftRowByTurnRank[2][3][4];
extern s8 mb4ev_ShopGiftOdds[2][5][10];
extern u8 mb4ev_ShopGiftItem[2][10];
extern s32 mb4ev_ShopLeaveMes[2];
extern D_800CCF58_main_Struct *D_800CCF58_main;
extern u8 D_80100F94_shared_board[];
extern HmfModel *HmfModelData;

Process *MBCameraZoomMotStart(f32 zoom);

typedef struct {
    /* 0x00 */ u16 multiplier;
    /* 0x02 */ u16 threshold;
} GameGuyReward;
void MB4Ev_LuckyCharmMove(void);
extern Object *mb4ev_LuckyCharmModel;
extern s32 mb4ev_GameGuyTarget;
extern GameGuyReward mb4ev_GameGuyReward[7];
extern u8 mb4ev_GameGuyGameOdds[4];
extern u8 mb4ev_GameGuyGameTbl[4];

typedef struct BranchLink {
    /* 0x00 */ s16 link;
    /* 0x02 */ s16 idx;
    /* 0x04 */ s16 rev;
} BranchLink;
typedef BranchLink BranchPair[2];
typedef s16 SpaceTriple[3];

s32 MB4_ComShopConfirm(void);

extern s32 mb4ev_TeresaMirrorByBoard[7];
extern s32 mb4ev_RankSteps[3];
extern u8 mb4ev_CoinDiffSteps[8];
extern Object *mb4ev_TeresaCoinModel;
extern s32 mb4ev_StarGetInBooEventF;
void Hu3DModelFaceReverse(s16 modelId);
void MBDDebugComboKill(Object *obj, Vec *pos, s32 frames);

extern s8 *mb4_ComShopItemOdds[8];
extern u8 *mb4_ComShopItemPrio[8];
extern DecisionTreeNonLeafNode *mb4_ComShopKeyTree[2];
extern DecisionTreeNonLeafNode *mb4_ComShopExtraTree[2];

omObjData *MB4Ev_SparkleCreate(Vec *pos, f32 grow, f32 fade, s16 killWhenDone, Vec *velocity, s32 altColor);
typedef struct VecTbl8 {
    Vec v[8];
} VecTbl8;
extern const VecTbl8 mb4ev_SparkleDir;

omObjData *MB4Ev_SparkleCreate(Vec *pos, f32 grow, f32 fade, s16 killWhenDone, Vec *velocity, s32 altColor);
extern const VecTbl8 mb4ev_SparkleDir;
extern s16 D_800CDBC8_main;

extern u32 mb4ev_BankMotionTbl[2];
extern DecisionTreeNonLeafNode mb4ev_BankComTree[2];

extern const f64 mb4ev_ItemScaleOfs;

void MBStatusItemOfsApply(s32 playerNo, s32 itemNo, f32 ofsX, f32 ofsY);

extern u8 mb4_KeyGateModelByBoard[][2];
extern u32 *mb4_KeyGateMotionByBoard[];
extern s16 mb4_KeyGateMasu[];
extern s16 mb4_KeyGateDirMasu[][2];
extern s16 mb4_KeyGateModelIconOfs[][2];

void Hu3DModelScaleSet(s16, f32, f32, f32);
Object *MBModelFileCreate(s32 dataNum, s32 shadowDataNum, f32 scale, f32 shadowScale, u32 *motionList);
void MB4Ev_SparkleMain(omObjData *);
extern void *HuMemAllocTag(s32 size, s16 tag);

void MBModelDispOn(Object *);

extern void *mb4ev_Branch6Tree;
extern s16 mb4ev_Branch6Masu[3];
extern s32 mb4ev_Branch6Link;

extern s16 mb4ev_ArrowSignMasu[];

s32 MBRand(f32);
SpaceData *MBMasuGet(s16 spaceIdx);
extern Object *mb4ev_HatenaModel[];
extern s16 mb4ev_HatenaMasuA[];
extern s16 mb4ev_HatenaMasuB[];

extern s32 mb4ev_ArrowTreeA[];
extern s32 mb4ev_ArrowTreeB[];
void MB4_ArrowChangeExec(s32, s32);

extern omObjData *mb4_ArrowSignModel[];

// Returns the space where the guide shows the current star.
s16 MB4_StarMasuGet(void) {
    return mb4ev_StarGuideMasu[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]];
}

// Shuffles the order of the 8 star places, keeping the swap limits in mb4ev_StarSwapMinIndex.
void MB4Ev_StarShuffle(void) {
    s32 i;
    s32 idx1;
    s32 idx2;
    GW_SYSTEM *loc = &GwSystem;

    for (i = 0; i < 0x3C; i++) {
        idx1 = rand8() & 7;
        idx2 = rand8() & 7;

        if (idx1 != idx2) {
            if (idx1 < mb4ev_StarSwapMinIndex[idx2]) {
                continue;
            }
            if (idx2 < mb4ev_StarSwapMinIndex[idx1]) {
                continue;
            }
            {
                s32 swap = mb4ev_StarShuffleOrder[idx1];
                mb4ev_StarShuffleOrder[idx1] = mb4ev_StarShuffleOrder[idx2];
                mb4ev_StarShuffleOrder[idx2] = swap;
                swap = mb4ev_StarSwapMinIndex[idx1];
                mb4ev_StarSwapMinIndex[idx1] = mb4ev_StarSwapMinIndex[idx2];
                mb4ev_StarSwapMinIndex[idx2] = swap;
            }
        }
    }

    for (i = 0; i < 8; i++) {
        loc->star_spawn_indices[i] = mb4ev_StarShuffleOrder[i];
    }
}

// Moves on to the next star place. After the last one it reshuffles and avoids repeating a place.
void MB4Ev_StarNextPos(void) {
    GW_SYSTEM *loc;
    s32 lastPlace;
    s32 firstPlace;

    loc = &GwSystem;
    loc->current_star_spawn++;
    if (loc->current_star_spawn >= 8) {
        lastPlace = loc->star_spawn_indices[7];
        loc->current_star_spawn = 0;
        GWBoardFlagSet(4);
        MB4Ev_StarShuffle();
        firstPlace = loc->star_spawn_indices[0];
        if ((lastPlace ^ firstPlace) == 0) {
            loc->star_spawn_indices[0] = loc->star_spawn_indices[7];
            loc->star_spawn_indices[7] = firstPlace;
        }
    }
}

// Turns the current star place into a star space.
void MB4Ev_StarMasuInit(void) {
    s32 i;
    GW_SYSTEM *loc = &GwSystem;

    for (i = 0; i < 8; i++) {
        GWBoardFlagSet(mb4ev_StarFlag[i]);
    }
    MBMasuTypeSet(mb4ev_StarMasu[loc->star_spawn_indices[loc->current_star_spawn]], 0xE);
    GWBoardFlagClear(mb4ev_StarFlag[loc->star_spawn_indices[loc->current_star_spawn]]);
}

// Returns 1 if the space is where the star is now.
s32 MB4Ev_StarCheck(s16 space) {
    GW_SYSTEM *sys = &GwSystem;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (space == mb4ev_StarMasu[i]) {
            if (i == sys->star_spawn_indices[sys->current_star_spawn]) {
                sys->unk_0E = mb4ev_StarFlag[i];
                return 1;
            }
            break;
        }
    }
    return 0;
}

// A star grows out of a space and settles.
void MB4Ev_MillenniumStarIn(void) {
    SpaceData *space = HuPrcCurrentGet()->user_data;
    Object *model;
    s32 obj;
    f32 scale;
    f32 angle;
    s32 i;

    HuAudFXPlay(0x11B);
    mb4ev_MillenniumStarInModel = MBModelCreate(0x3A, NULL);
    model = mb4ev_MillenniumStarInModel;
    HuAuraCreateDefault(model->omObj1->model[0]);
    model->flags |= 4;
    MBModelCameraFace(model);
    HuVecCopy3F(&model->coords, &space->coords);
    model->velocity.x = 50.0f;
    obj = HuParticleEmitterCreate(0xB0004, 0xAA9);
    HuParticleEmitterParamSet(obj, 2.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(obj, 30.0f);
    HuParticleEmitterPosSet(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);
    Hu3DModelCameraSet(obj, 1);

    scale = 0.0f;
    for (i = 0; i < 6; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale += 0.5f;
        HuParticleEmitterWidthSet(obj, scale * 30.0f);
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale -= 0.4f;
        HuParticleEmitterWidthSet(obj, scale * 30.0f);
        HuPrcVSleep();
    }

    HuParticleEmitterWidthSet(obj, scale * 30.0f);
    HuPrcSleep(30);
    HuAudFXPlay(0x132);

    angle = 0.0f;
    while (1) {
        HuMtxRotYF(HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        if (scale > 0.6f) {
            scale -= 0.04f;
        }
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        if (model->velocity.x > 10.0f) {
            model->velocity.x -= 1.2f;
        }
        HuParticleEmitterWidthSet(obj, scale * 30.0f);
        HuParticleEmitterPosSet(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);
        if ((model->velocity.x <= 10.0f) & (scale <= 0.6f)) {
            if (angle == 0.0f) {
                break;
            }
        }
        HuPrcVSleep();
    }

    HuMtxRotYF(HmfModelData[model->omObj1->model[0]].mtx, 0.0f);
    HuParticleEmitterKill(obj);
    mb4ev_MillenniumStarInProc = 0;
    omDelPrcObj(NULL);
}

// Makes the guide (Tumble) hop and waits until it has landed.
void MB4Ev_StarGuideJumpWait(UnkMBGuideData *guide) {
    Object *obj;

    obj = guide->obj;
    obj->velocity.y = 4.0f;
    obj->velocity.z = -0.6f;

    HuPrcSleep(3);
    while (obj->velocity.z != 0.0f) {
        HuPrcVSleep();
    }
}

// Board introduction before the first turn.
void MB4Ev_StarMapView(void) {
    struct UnkMBGuideData *data;
    GW_SYSTEM *loc = &GwSystem;
    SpaceData *space;
    s32 idx;

    D_800A12D4_main = 0;
    data = MBGuideCreate(0, 0);
    HuAudSeqPlay(0x12);
    MBGuideFaceCreate(data->obj, 2, 0xF, mb4ev_StarGuideFaceTbl[0]);
    MBPlayerMapModelSet();
    MBModelDispOff(mb4_MillenniumStarModel[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]]);
    WipeCreateIn(2, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    MBBackDecodeSlow();
    MBCameraScrollDivSet(3.0f);
    MB4Ev_StarGuideJumpWait((omObjData **)data);
    HuWinMesSet(
        data->amount,
        (loc->current_star_spawn == 0 && GWBoardFlagCheck(4) == 0)
            ? (((loc->current_board_index == 2) ? 0x5E09 : 0) | 0x5E00)
            : (((loc->current_board_index == 2) ? 0x5E09 : 0) | 0x5E01),
        -1, -1);
    HuWinStyledOpen(data->amount, 1);
    HuAudFXPlay(0x2A7);
    MBWinAnyInputTextWait(data->amount);
    MBMotionShiftSet(data->obj, -1, 0, 6, 2);
    HuWinStyledClose(data->amount, 1);
    Hu3DMotionClear(data->obj->omObj1->model[0]);
    if (loc->current_board_index != 2 || (rand8() & 1)) {
        space = MBMasuGet(mb4ev_StarGuideMasu[loc->star_spawn_indices[loc->current_star_spawn]]);
    }
    MBCameraPos3DSet(&space->coords);
    MBCameraSpeedSet(5.0f);
    HuPrcSleep(5);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    idx = MBRand(7.0f);
    MBGuideFaceSet(data->obj, mb4ev_StarGuideFaceTbl[idx]);
    MBMotionSet(data->obj, -1, 2);
    if (loc->current_board_index != 2) {
        Process *prc = omAddPrcObj(MB4Ev_MillenniumStarIn, 0x4800, 0, 0);
        mb4ev_MillenniumStarInProc = (s32)prc;
        prc->user_data = space;
        HuPrcSleep(30);
    } else {
        mb4ev_MillenniumStarInProc = 0;
    }
    HuWinMesSet(data->amount, mb4ev_StarGuideMesTbl[idx], -1, -1);
    HuWinStyledOpen(data->amount, 1);
    MBWinAnyInputTextWait(data->amount);
    MBMotionShiftSet(data->obj, -1, 0, 6, 2);
    HuWinStyledClose(data->amount, 1);
    HuAudSeqFadeOut(0x5A);
    HuPrcSleep(30);
    WipeCreateOut(2, 0x10);
    HuPrcSleep(0x11);
    D_800A12D4_main = 1;
    MBPlayerMapModelReset();
    HuAuraKill(mb4ev_MillenniumStarInModel->omObj1->model[0]);
    MBModelKill(mb4ev_MillenniumStarInModel);
    MBModelDispOn(mb4_MillenniumStarModel[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]]);
    MBGuideKill(data);
    MBExit();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// The bought star flies to the player, who gains a star.
void MB4_StarGetProc(void) {
    Object *playerModel = HuPrcCurrentGet()->user_data;
    GW_PLAYER *player = MBPlayerGet(-1);
    Object *model;
    Vec camPos;
    f32 scale;
    f32 angle;
    s32 obj;
    s32 i;

    HuAudFXPlay(0x11B);
    model = MBModelCreate(0x1A, NULL);
    model->flags |= 4;
    MBModelCameraFace(model);
    if (MBMasuLinkMasuIdGet(MBPlayerGet(-1)->clink, MBPlayerGet(-1)->cidx) == 0x8D) {
        HuVecCopyXYZ(&model->coords, playerModel->coords.x, playerModel->coords.y + 10.0f, playerModel->coords.z);
        HuVecCopyXYZ(&camPos, gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z);
        model->velocity.x = 15.0f;
    } else {
        HuVecCopyXYZ(&model->coords, playerModel->coords.x, playerModel->coords.y + 10.0f, playerModel->coords.z + 30.0f);
        HuVecCopyXYZ(&camPos, gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z);
        model->velocity.x = 35.0f;
    }

    obj = HuParticleEmitterCreate(0xB0004, 0xAA9);
    HuParticleEmitterParamSet(obj, 1.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(obj, 15.0f);
    Hu3DModelCameraSet(obj, 1);
    HuParticleEmitterPosSet(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);

    scale = 0.0f;
    for (i = 0; i < 6; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale += 0.5f;
        HuParticleEmitterWidthSet(obj, scale * 15.0f);
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale -= 0.4f;
        HuParticleEmitterWidthSet(obj, scale * 15.0f);
        HuPrcVSleep();
    }

    HuParticleEmitterWidthSet(obj, scale * 15.0f);
    HuPrcSleep(20);
    HuAudFXPlay(0x132);

    angle = 0.0f;
    HuVecCopyXYZ(&camPos, player->player_obj->coords.x, player->player_obj->coords.y - 10.0f, player->player_obj->coords.z);
    MBPlayerPosMoveCreate(&model->coords, &camPos, &model->coords, 40);

    for (i = 0; i < 40; i++) {
        HuMtxRotYF(HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        scale -= 0.05f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuParticleEmitterWidthSet(obj, scale * 15.0f);
        HuParticleEmitterPosSet(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);
        HuPrcVSleep();
    }

    MBModelKill(model);
    HuParticleEmitterKill(obj);
    MBVecForwardSet(&player->player_obj->rot);
    MBPlayerVibrate(-1, 5);
    if (mb4ev_StarGetInBooEventF != 0) {
        HuAudSeqVolFadeOut(0xE);
    } else {
        HuAudSeqPlay(0x6F);
    }

    GwPlayer[GwSystem.current_player_index].star += 1;
    if (GwPlayer[GwSystem.current_player_index].star >= 100) {
        GwPlayer[GwSystem.current_player_index].star = 99;
    }

    MBPlayerMotionSet(-1, 6, 0);
    CharFXPlayPlayer(0x262, GwSystem.current_player_index);
    if (mb4ev_StarGetInBooEventF != 0) {
        HuPrcSleep(16);
        HuSndMusPause(D_800CDBC8_main);
        HuAudSubSeqPlaySilent(0x6F);
        HuAudSubSeqVolFadeIn(0);
        HuPrcSleep(110);
        HuSndMusResume(D_800CDBC8_main, 0);
        HuAudSeqVolFadeIn(0xF);
    } else {
        HuPrcSleep(60);
    }
    omDelPrcObj(NULL);
}

// Runs MB4Ev_StarGet and waits for it.
void MB4Ev_StarGetStart(void *source) {
    Process *proc;

    mbItemBtnF = 0;
    proc = omAddPrcObj(MB4_StarGetProc, 0x4800U, 0, 0);
    proc->user_data = source;
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWait();
    mbItemBtnF = 1;
}

// Lets the current player look around the board, then restores the buttons.
void MB4_MapScroll(void) {
    mbCameraBtnF = 1;
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    MBMapScrollExec(GwPlayer[GwSystem.current_player_index].pad);
    omPrcResetStatBit(HuPrcCurrentGet(), 0x80);
    mbCameraBtnF = 0;
    mbItemBtnF = 1;
}

// Same, without touching the camera button or clearing the process status bit.
void MB4_MapScrollCancel(void) {
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    MBMapScrollExec(GwPlayer[GwSystem.current_player_index].pad);
    mbItemBtnF = 1;
}

// Opens the button help windows shown while choosing a direction.
void MB4_BranchHelpStart(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    mb4_BranchStickHelp = MBHelpWinCreate(0, 0x92, 1);
    mb4_BranchBtnHelp = MBHelpWinCreate(1, 0xA0, 1);
    mb4_BranchItemHelp = MBHelpWinCreate(0xD, 0xAE, 1);
    mb4_BranchMapScrollHelp = MBHelpWinCreate(3, 0xBC, 1);
    mb4_BranchMapOverheadHelp = MBHelpWinCreate(0xB, 0xCA, 1);
    HuPrcSleep(3);
    mbCameraBtnF = 1;
    D_800D51F8_main = 1;
}

// Closes those help windows.
void MB4_BranchHelpEnd(void) {
    mbCameraBtnF = 0;
    D_800D51F8_main = 0;
    MBHelpWinKill(mb4_BranchStickHelp);
    MBHelpWinKill(mb4_BranchBtnHelp);
    MBHelpWinKill(mb4_BranchItemHelp);
    MBHelpWinKill(mb4_BranchMapScrollHelp);
    MBHelpWinKill(mb4_BranchMapOverheadHelp);
}

const u8 mb4ev_ChoicePadBit[] = { 1, 2, 4, 8 };

// Shop item menu, answered by the player or by the computer.
s32 MB4_ComShopItemChoice(u8 *enabled) {
    s32 presses = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb4ev_ChoicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                presses = MB4_ComShopItemCalc();
                inputs[GwPlayer[GwSystem.current_player_index].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (presses != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; presses != 0; j++) {
            if (--presses == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    for (i = 0; i < 9; i++) {
        if (enabled[i] == 0) {
            HuWinChoiceDisable(mbDlgWinId, i);
        }
    }

    i = 0;
    do {
        i = HuWinChoiceWait(mbDlgWinId, i, 0);
        if (i == -1) {
            return -1;
        }
    } while (enabled[i] == 0);
    return i;
}

// Shop question menu, answered by the player or by the computer.
s32 MB4_ComShopEnterChoice(void) {
    s32 presses = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb4ev_ChoicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                presses = 1; // dead store; matches sMBKettouChoiceExec
                presses = MB4_ComShopConfirm();
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (presses != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; presses != 0; j++) {
            if (--presses == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    HuWinChoiceWait(mbDlgWinId, 0, 1);
}

// Computer player: decides whether to ask Boo for a star (1), coins (0) or nothing (2).
void MB4_ComTeresaTypeCalc(void) {
    s32 i;
    s32 cur = GwSystem.current_player_index;

    for (i = 0; i < 4; i++) {
        if (i != cur && GwPlayer[i].star != 0) {
            break;
        }
    }
    if (i != 4) {
        if (GwPlayer[cur].coin >= 50) {
            if (MBRand(100.0f) < GwPlayer[cur].coin + 10) {
                mb4_ComTeresaType = 1;
                if (GwPlayer[cur].star < 99) {
                    return;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (i != cur && GwPlayer[i].coin >= 5) {
            break;
        }
    }
    if (i != 4) {
        mb4_ComTeresaType = 0;
    } else {
        mb4_ComTeresaType = 2;
    }
}

// Computer player: also picks who Boo should take from.
void MB4_ComTeresaTargetCalc(void) {
    s32 byRank[MB_MAX_PLAYERS];
    s32 current;
    s32 target;
    s32 rank;
    s32 i;

    current = GwSystem.current_player_index;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        byRank[i] = -1;
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        rank = MBPlayerStealRankGet(i);
        while (1) {
            if (byRank[rank] == -1) {
                break;
            }
            rank++;
        }
        byRank[rank] = i;
    }

    MB4_ComTeresaTypeCalc();

    if (mb4_ComTeresaType == 1) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            target = byRank[i];
            if ((target != current) && (GwPlayer[target].star != 0)) {
                mb4_ComTeresaTarget = target;
                break;
            }
        }
    } else if (mb4_ComTeresaType == 0) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            target = byRank[i];
            if ((target != current) && (GwPlayer[target].coin >= 5)) {
                mb4_ComTeresaTarget = target;
                break;
            }
        }
    }

    if (i == MB_MAX_PLAYERS) {
        mb4_ComTeresaType = 2;
    }
}

// Boo menu, answered by the player or by the computer.
s32 MB4_ComTeresaChoice(u8 *enabled, s32 menuType, s32 noCancel) {
    s32 presses = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb4ev_ChoicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                if (menuType == 0) {
                    MB4_ComTeresaTargetCalc();
                    presses = mb4_ComTeresaType + 1;
                } else {
                    presses = mb4_ComTeresaTarget + 1;
                }
                inputs[GwPlayer[GwSystem.current_player_index].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (presses != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; presses != 0; j++) {
            if (--presses == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (enabled[i] == 0) {
            HuWinChoiceDisable(mbDlgWinId, i);
        }
    }

    i = 0;
    while (1) {
        i = HuWinChoiceWait(mbDlgWinId, i, noCancel);
        if (noCancel == 0) {
            if (i == -1) {
                return -1;
            }
        }
        if (enabled[i] != 0) {
            return i;
        }
    }
}

// Boo menu: coins or a star.
s32 MB4_BooChoiceExecA(s32 enabled) {
    return MB4_ComTeresaChoice(enabled, 0, 1);
}

// Boo menu: which player.
s32 MB4_BooChoiceExecB(s32 enabled) {
    return MB4_ComTeresaChoice(enabled, 1, 0);
}

// Entry 0: records that this is board 3 (Woody Woods, counted from 0) and moves on to another overlay.
void MB4_GameStart(void) {
    GwSystem.current_board_index = 3;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x47, 0, 0x192U);
}

// Entry 1: sets up the board's saved state for a new game.
void MB4_GameInit(void) {
    omInitObjMan(10, 0);
    MBMoveMasuSet(0, 0, 0);
    MBMoveMasuSet(1, 0, 0);
    MBMoveMasuSet(2, 0, 0);
    MBMoveMasuSet(3, 0, 0);
    GWBoardFlagSet(3);
    MB4Ev_StarShuffle();
    GwSystem.bank_coins = 0;
    GwSystem.slow_dice_flags = 0;
    GwSystem.forceShopHost = 0;
    GwSystem.wackyWatchUsedState = 0;
    GwSystem.boardData.halfWordBytes[0] = 1;
    GwSystem.boardData.halfWordBytes[1] = 1;
    GwSystem.boardData.halfWordBytes[2] = 1;
    GwSystem.boardData.halfWordBytes[3] = 0;
    GwSystem.boardData.halfWordBytes[4] = 0;
    omOvlReturnEx(1);
}

void MBObjectSetup(s32 backNo, s16 masuFileNo, s32 mapArg, s32 unused);
f32 MBVecAngleGet(Vec *vec);
void MB4_BooExec(void);
void MB4Ev_ItemMajinLamp(void);
void MB4Ev_ItemMajinLampStar(void);
void MB4Ev_ItemWarpBlock(void);
void MB4Ev_ItemRobBox(void);
void MB4Ev_KSuitStart(void);
void MB4Ev_KSuitEnd(void);
void MB4Ev_ItemKinoko(void);
void MB4Ev_ItemShake(void);
void MB4Ev_ItemNKinoko(void);
void MB4Ev_ItemRKinoko(void);
void MB4Ev_ItemShopPhone(void);
void MB4Ev_ItemKoopaPhone(void);
void MB4Ev_ItemStarYoke(void);
void MB4Ev_ItemKeyManUse(void);
void MB4Ev_ItemNullUse(void);
void MB4Ev_ItemExchangeBox(void);
void MB4Ev_ItemGambleCoin(void);
void MB4_WackyWatchExec(void);
void MB4Ev_ItemKoopaNKinoko(void);
void MB4Ev_ItemKoopaRKinoko(void);
s32 MB4_ComItemDecide(void);
void MB4_MillenniumStarCreateAll(void);
void MB4_BooModelInit(void);
void MB4_BankCoinModelInit(void);
void MB4_GateModelInit(void);
void MB4_BankMapIconCreate(void);
void MB4_ShopMapIconCreate(void);
void MB4_ArrowSignInit(void);
void MB4Ev_StatusMarkCreateAll(void);
extern s16 mb4_MasuBlockTblExt[2];
extern s16 mb4_MasuBlockTbl[24];
// Load the board, register the item functions and create the board's models.
void MB4_ObjectSetup(void) {
    Vec direction;
    SpaceData *space;
    s32 i;

    omInitObjMan(0xA0, 0x28);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(2, 0xC8, 0xC8, 0xC8);
    MBObjectSetup(0xC, 0x23D, 0xE, 0);
    MBMasuBlockTblExtSet(mb4_MasuBlockTblExt);
    MBMasuBlockTblSet(mb4_MasuBlockTbl);
    space = MBMasuGet(0x71);
    MBVecDirGet(&space->coords, &MBMasuGet(0x75)->coords, &direction);
    MBMasuArrowAngleAdd(MBVecAngleGet(&direction) + 180.0f);
    space = MBMasuGet(0x8C);
    MBVecDirGet(&space->coords, &MBMasuGet(0x76)->coords, &direction);
    MBMasuArrowAngleAdd(MBVecAngleGet(&direction) + 180.0f);
    MBItemHookSet(0, &MB4_BooExec); // boo event
    MBItemHookSet(1, &MB4Ev_ItemMajinLamp); // magic lamp
    MBItemHookSet(9, &MB4Ev_ItemMajinLampStar);
    MBItemHookSet(2, &MB4Ev_ItemWarpBlock); // warp block
    MBItemHookSet(3, &MB4Ev_ItemRobBox); // plunder chest
    MBItemHookSet(4, &MB4Ev_KSuitStart); // activate bowser suit
    MBItemHookSet(5, &MB4Ev_KSuitEnd); // when landing on a space as bowser suit
    MBItemHookSet(6, &MB4Ev_ItemKinoko); // mushroom/golden mushroom/bowser suit
    MBItemHookSet(7, &MB4Ev_ItemShake); // dueling glove/boo bell (?)
    MBItemHookSet(8, &MB4Ev_ItemPhoneMove);
    MBItemHookSet(0xA, &MB4Ev_ItemNKinoko); // poison mushroom
    MBItemHookSet(0xB, &MB4Ev_ItemRKinoko); // reverse mushroom
    MBItemHookSet(0xE, &MB4Ev_ItemShopPhone);
    MBItemHookSet(0xF, &MB4Ev_ItemKoopaPhone);  // bowser phone
    MBItemHookSet(0x10, &MB4Ev_ItemStarYoke); // lucky lamp
    MBItemHookSet(0x11, &MB4Ev_ItemKeyManUse); // skeleton key throw away event
    MBItemHookSet(0x12, &MB4Ev_ItemNullUse); // boo repellant/koopa kard thrown away
    MBItemHookSet(0x13, &MB4Ev_ItemExchangeBox); // barter box
    MBItemHookSet(0x14, &MB4Ev_ItemGambleCoin); // game guy coin
    MBItemHookSet(0x15, &MB4_WackyWatchExec); // wacky watch
    MBItemHookSet(0xC, &MB4Ev_ItemKoopaNKinoko);
    MBItemHookSet(0xD, &MB4Ev_ItemKoopaRKinoko);
    MBComItemDecideHookSet(MB4_ComItemDecide);

    for (i = 0; i < 8; i++) {
        MBMasuStarSet(i, mb4ev_StarGuideMasu[i]);
    }

    if (GWBoardFlagCheck(0xE) != 0) {
        GWBoardFlagClear(0xE);
        MB4Ev_StarNextPos();
    }

    MB4Ev_StarMasuInit();
    MB4_MillenniumStarCreateAll();
    MB4_BooModelInit();
    MB4_BankCoinModelInit();
    MB4_GateModelInit();
    MB4_BankMapIconCreate();
    MB4_ShopMapIconCreate();
    MB4_ArrowSignInit();
    MB4Ev_StatusMarkCreateAll();
    MBMasuTypeListCreate();
}

// Entry 2: starts the board normally, with its music and space events.
void MB4_BoardStart(void) {
    HuAudSeqPlay(0x1b);
    D_800CE198_main = 0x1b;
    func_800F8D6C_shared_board(0x1b);
    Hu3DCamInit(2);
    MB4_ObjectSetup();
    MBMasuEventTblAdd(mb4ev_EventTbl1);
    MBMasuEventTblAdd(mb4ev_EventTbl2);
    MBHatenaFuncSet(MB4_HatenaEvent);
    MBMasuEventTblAdd(mb4ev_EventTbl3);
    MBMasuEventTblAdd(mb4ev_EventTbl4);
    MBStart(0);
}

// Entry 3: rebuilds the board when play comes back to it.
void MB4_BoardResume(void) {
    Hu3DCamInit(1U);
    MB4_ObjectSetup();
    MBStart(1U);
}

// Creates the Millennium Star that stands at star place i.
void MB4_MillenniumStarCreate(s16 index) {
    Object *obj;

    if (mb4_MillenniumStarModel[index] != NULL) {
        return;
    }
    obj = MBModelCreate(0x3A, NULL);
    HuAuraCreateDefault(obj->omObj1->model[0]);
    if (mb4_MillenniumStarModelBase == NULL) {
        mb4_MillenniumStarModelBase = obj;
    }
    mb4_MillenniumStarModel[index] = obj;
    obj->flags |= 2;
    HuVecCopyXYZ(&obj->scale, 0.6f, 0.6f, 0.6f);
    obj->velocity.x = 10.0f;
    mb4_MillenniumStarEffProc[index] = MBModelFloatCreate(obj, 6.0f, 2.0f);
    HuVecCopy3F(&obj->coords, &MBMasuGet(mb4_MillenniumStarModelMasu[index])->coords);
    MBMapFullIconObjAdd(0xB, obj, mb4_MillenniumStarMapIconOfs[index][0], mb4_MillenniumStarMapIconOfs[index][1]);
}

// Kills the Millennium Stars' effect processes.
void MB4_StarModelProcKill(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (mb4_MillenniumStarEffProc[i] != NULL) {
            omDelPrcObj(mb4_MillenniumStarEffProc[i]);
            mb4_MillenniumStarEffProc[i] = NULL;
        }
    }
}

extern s16 mb4_MillenniumStarHideFlag[];
void MB4_StarModelProcKill(void);

// Creates a Millennium Star at every star place whose flag is clear.
void MB4_MillenniumStarCreateAll(void) {
    s32 i;

    mb4_MillenniumStarModelBase = NULL;
    for (i = 0; i < 8; i++) {
        mb4_MillenniumStarModel[i] = NULL;
        mb4_MillenniumStarEffProc[i] = NULL;
        MBKinokoEffKillHookSet(MB4_StarModelProcKill);
        if (GWBoardFlagCheck(mb4_MillenniumStarHideFlag[i]) == 0) {
            MB4_MillenniumStarCreate(i);
        }
    }
}

// Creates Boo at his space.
void MB4_TeresaGuideCreate(s16 teresaNo) {
    Object *obj;

    if (mb4_TeresaModel[teresaNo] != NULL) {
        return;
    }
    if (mb4_TeresaModelBase == NULL) {
        obj = MBModelCreate(0xA, NULL);
        Hu3DModelColorChangeInit(obj->omObj1->model[0]);
        Hu3DModelColorChangeInit(obj->omObj2->model[0]);
        mb4_TeresaModelBase = obj;
    } else {
        obj = MBModelLinkCreate(mb4_TeresaModelBase);
    }
    MBModelDispOff(obj);
    mb4_TeresaModel[teresaNo] = obj;
    obj->flags |= 2;
    obj->velocity.x = 15.0f;
    HuVecCopy3F(&obj->coords, &MBMasuGet(mb4_TeresaMasu[teresaNo])->coords);
    MBMapFullIconObjAdd(0xA, obj, mb4_TeresaMapIconOfs[teresaNo][0], mb4_TeresaMapIconOfs[teresaNo][1]);
}

// Creates the board's Boo.
void MB4_BooModelInit(void) {
    s32 i;

    mb4_TeresaModelBase = 0;
    for (i = 0; i < 1; i++) {
        mb4_TeresaModel[i] = 0;
        MB4_TeresaGuideCreate(i);
    }
}

// Shows one coin in each bank pile for every ten coins banked (five at most).
void MB4_BankCoinUpdate(void) {
    s32 count;
    s32 i;
    s32 bank;

    for (bank = 0; bank < 2; bank++) {
        count = (GwSystem.bank_coins + 9) / 10;
        if (count > 5) {
            count = 5;
        }
        for (i = 0; i < count; i++) {
            MBModelDispOn(mb4_BankCoinMdl[(bank * 5) + i]);
        }
        for (; i < 5; i++) {
            MBModelDispOff(mb4_BankCoinMdl[(bank * 5) + i]);
        }
    }
}

// Creates one of the 10 bank coin models.
void MB4_BankCoinCreate(s16 coinNo) {
    Object *obj;

    if (mb4_BankCoinMdl[coinNo] != NULL) {
        return;
    }
    if (mb4_BankCoinBaseMdl == NULL) {
        obj = MBModelCreate(0x1E, NULL);
        MBModelTempAllocFree(obj);
        mb4_BankCoinBaseMdl = obj;
    } else {
        obj = MBModelLinkCreate(mb4_BankCoinBaseMdl);
    }
    mb4_BankCoinMdl[coinNo] = obj;
    obj->flags |= 2;
    HuVecCopy3F(&obj->coords, &MBMasuGet(mb4_BankCoinMasu[coinNo / 5])->coords);
    HuVecAdd(&obj->coords, &mb4_BankCoinOfs[coinNo % 5], &obj->coords);
    obj->omObj1->rot.x = mb4_BankCoinRot[coinNo % 5].x;
    obj->omObj1->rot.z = mb4_BankCoinRot[coinNo % 5].z;
    MBModelDispOff(obj);
}

// Creates all ten bank coins and shows the right number.
void MB4_BankCoinModelInit(void) {
    s32 i;

    mb4_BankCoinBaseMdl = NULL;
    for (i = 0; i < 10; i++) {
        mb4_BankCoinMdl[i] = NULL;
        MB4_BankCoinCreate(i);
    }
    MB4_BankCoinUpdate();
}

// Creates one of the two skeleton key gates.
void MB4_KeyGateCreate(s16 gateNo) {
    Object *obj;
    SpaceData *space;
    char pad[4];

    if (mb4_KeyGateModel[gateNo] == NULL) {
        if (mb4_KeyGateModelBase == NULL) {
            obj = MBModelCreate(mb4_KeyGateModelByBoard[GwSystem.current_board_index][0],
                                mb4_KeyGateMotionByBoard[GwSystem.current_board_index]);
            MBModelTempAllocFree(obj);
            mb4_KeyGateModelBase = obj;
        } else {
            obj = MBModelLinkCreate(mb4_KeyGateModelBase);
        }
        mb4_KeyGateModel[gateNo] = obj;
        obj->flags |= 2;
        Hu3DMotionAttrChange(obj->omObj1->model[0], 2, 1);
        HuVecCopy3F(&obj->coords, &MBMasuGet(mb4_KeyGateMasu[gateNo])->coords);

        space = MBMasuGet(mb4_KeyGateDirMasu[gateNo][0]);
        MBVecDirGet(&MBMasuGet(mb4_KeyGateDirMasu[gateNo][1])->coords,
                    &space->coords, &obj->rot);
        MBMapFullIconObjAdd(0xC, obj,
                                   mb4_KeyGateModelIconOfs[gateNo][0],
                                   mb4_KeyGateModelIconOfs[gateNo][1]);
    }
}

// Creates both locked gates.
void MB4_GateModelInit(void) {
    s32 i;

    mb4_KeyGateModelBase = NULL;
    for (i = 0; i < 2; i++) {
        mb4_KeyGateModel[i] = 0;
        MB4_KeyGateCreate(i);
    }
}

// Process: plays the gate's second sound after a delay.
void MB4Ev_KeyGateSoundProc(void) {
    HuPrcSleep(mb4_KeyGateOpenSfx2Delay[GwSystem.current_board_index]);
    HuAudFXPlay((s16)mb4_KeyGateOpenSfx2[GwSystem.current_board_index]);
    omDelPrcObj(NULL);
}

// Opens a gate with the given motion and sounds.
void MB4Ev_KeyGateOpen(s32 gate, s32 motion) {
    MBMotionSet(mb4_KeyGateModel[gate], motion - 1, 0);
    Hu3DMotionAttrChange(mb4_KeyGateModel[gate]->omObj1->model[0], 5, 0);
    if (mb4_KeyGateOpenSfx[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb4_KeyGateOpenSfx[GwSystem.current_board_index]);
    }

    if (mb4_KeyGateOpenSfx2[GwSystem.current_board_index] != -1) {
        omAddPrcObj(MB4Ev_KeyGateSoundProc, 0x1000, 0, 0);
    }
}

// Waits according to the walk speed, then closes the gate.
void MB4Ev_KeyGateCloseProc(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 gate = (s32)HuPrcCurrentGet()->user_data;
    s32 sleepTime;

    switch (system->walk_speed) {
        case 0:
            HuPrcSleep(5);
            break;
        case 1:
            HuPrcSleep(10);
            break;
        default:
            HuPrcSleep(15);
            break;
    }

    Hu3DMotionAttrChange(mb4_KeyGateModel[gate]->omObj1->model[0], 1, 4);

    if (mb4_KeyGateCloseSfx[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb4_KeyGateCloseSfx[GwSystem.current_board_index]);
    }

    omDelPrcObj(NULL);
}

// Starts closing gate `gateNo`.
void MB4_GateCloseStart(s32 gateNo) {
    Process *process = omAddPrcObj(MB4Ev_KeyGateCloseProc, 0x1000, 0, 0);

    process->user_data = (void *)gateNo;
}

// Adds the map icons for the two banks.
void MB4_BankMapIconCreate(void) {
    s32 i;

    mb4_KeyGateModelBase = NULL;
    for (i = 0; i < 2; i++) {
        MBMapFullIconPosAdd(8, &MBMasuGet(mb4_BankMapIconMasu[i])->coords, mb4_BankMapIconOfs[i][0], mb4_BankMapIconOfs[i][1]);
    }
}

// Adds the map icons for the two shop spaces.
void MB4_ShopMapIconCreate(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        MBMapFullIconPosAdd(9, &MBMasuGet(mb4_ShopMapIconMasu[i])->coords, mb4_ShopMapIconOfs[i][0], mb4_ShopMapIconOfs[i][1]);
    }
}

// Turn each arrow sign to match its board flag.
void MB4_ArrowSignUpdate(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (GwSystem.boardData.halfWordBytes[mb4ev_ArrowSignFlag[i]] == 0) {
            mb4_ArrowSignModel[i]->trans.x = 0.0f;
            mb4_ArrowSignModel[i]->trans.z = -1.0f;
        } else {
            mb4_ArrowSignModel[i]->trans.x = 0.0f;
            mb4_ArrowSignModel[i]->trans.z = 1.0f;
        }
    }
}

// Create one arrow sign at its space, if it is not there yet.
void MB4_ArrowSignCreate(s32 idx) {
    omObjData **slot;
    Object *obj;
    if ((*(idx + mb4_ArrowSignModel)) == 0) {
        obj = MBModelFileCreate(0x130177, 0, 3.0f, 0.0f, 0);
        MBModelTempAllocFree(obj);
        *(idx + mb4_ArrowSignModel) = (omObjData *)obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &MBMasuGet(mb4ev_ArrowSignMasu[idx])->coords);
    }
}

// Creates the three arrow signs and turns them to match the board flags.
void MB4_ArrowSignInit(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        mb4_ArrowSignModel[i] = 0;
        MB4_ArrowSignCreate(i);
    }
    MB4_ArrowSignUpdate();
}

// Path event at the start space: sets the next space, and the space behind for walking in reverse.
void MB4_StartLinkEvent(void) {
    MBMoveNextMasuSet(-1, 1, 0x15);
    MBMoveBackMasuSet(-1, 1, 0x15);
}

// Fork 1: the player always chooses the path.
void MB4_Branch1Event(void) {
    MB4Ev_BranchMain(mb4ev_Branch1Masu, mb4ev_Branch1Link, mb4ev_Branch1Tree);
    omDelPrcObj(NULL);
}

// Fork 2: arrow sign 0 decides the path. Only a player walking in reverse chooses.
void MB4_Branch2Event(void) {
    if (MBPlayerGet(-1)->rev & 0x80) {
        MB4Ev_BranchMain(mb4ev_Branch2Masu, mb4ev_Branch2Link, mb4ev_Branch2Tree);
    } else if (GwSystem.boardData.halfWordBytes[0] == 0) {
        MBMoveNextMasuSet(-1, 4, 0);
    } else {
        MBMoveNextMasuSet(-1, 9, 0);
    }
    omDelPrcObj(NULL);
}

extern s16 mb4ev_Branch3EventMasu[3][3];
extern s32 mb4ev_Branch3EventLink[];
extern void *mb4ev_Branch3EventTree[];

// Fork 3: a player coming from space 0x5C is sent on without a choice, unless walking in reverse.
void MB4_Branch3Event(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x5C && !(player->rev & 0x80)) {
        MBMoveNextMasuSet(-1, 6, 0);
        player->rev &= ~1;
    } else {
        MB4Ev_BranchMain(mb4ev_Branch3EventMasu, mb4ev_Branch3EventLink, mb4ev_Branch3EventTree);
    }
}

// Fork 4: arrow sign 1 decides the path. Only a player walking in reverse chooses.
void MB4_Branch4Event(void) {
    if (MBPlayerGet(-1)->rev & 0x80) {
        MB4Ev_BranchMain(mb4ev_Branch4Masu, mb4ev_Branch4Link, mb4ev_Branch4Tree);
    } else if (GwSystem.boardData.halfWordBytes[1] == 0) {
        MBMoveNextMasuSet(-1, 7, 0);
    } else {
        MBMoveNextMasuSet(-1, 8, 0);
    }
    omDelPrcObj(NULL);
}

// Fork 5: the path is forced after happening event B has turned the player round, otherwise the
// player chooses.
void MB4_Branch5Event(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (GwSystem.boardData.halfWordBytes[4] != 0) {
        MBMoveNextMasuSet(-1, 9, 5);
        player->rev |= 1;
    } else {
        MB4Ev_BranchMain(mb4ev_Branch5Masu, mb4ev_Branch5Link, mb4ev_Branch5Tree);
    }
    omDelPrcObj(NULL);
}

// Fork 6: arrow sign 2 decides the path. A player walking in reverse chooses, and after happening
// event B has turned the player round the path is forced.
void MB4_Branch6Event(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (GwSystem.boardData.halfWordBytes[4] != 0) {
        MBMoveNextMasuSet(-1, 11, 3);
        player->rev |= 1;
    } else if (player->rev & 0x80) {
        MB4Ev_BranchMain((s16(*)[3])mb4ev_Branch6Masu, &mb4ev_Branch6Link, &mb4ev_Branch6Tree);
    } else {
        if (GwSystem.boardData.halfWordBytes[2] == 0) {
            MBMoveNextMasuSet(-1, 12, 0);
        } else {
            MBMoveNextMasuSet(-1, 13, 0);
        }
    }
    omDelPrcObj(NULL);
}

extern s16 mb4ev_Branch7EventMasu[3][3];
extern s32 mb4ev_Branch7EventLink[];
extern void *mb4ev_Branch7EventTree[];

// Fork 7: a player coming from space 0x39 is sent on without a choice, unless walking in reverse.
void MB4_Branch7Event(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x39 && !(player->rev & 0x80)) {
        MBMoveNextMasuSet(-1, 1, 0);
        player->rev &= ~1;
    } else {
        MB4Ev_BranchMain(mb4ev_Branch7EventMasu, mb4ev_Branch7EventLink, mb4ev_Branch7EventTree);
    }
}

// RevBranch 1 to 7: forks that only exist for a player walking in reverse with steps left.
void MB4_RevBranch1Event(void) {
    if ((MBPlayerGet(-1)->rev & 0x80) && mbWalkNum != 0) {
        MB4Ev_BranchMain(mb4ev_RevBranch1EventMasu, mb4ev_RevBranch1EventLink, mb4ev_RevBranch1EventTree);
    }
}

// Fork 2 for a player walking in reverse.
void MB4_RevBranch2Event(void) {
    if ((MBPlayerGet(-1)->rev & 0x80) && mbWalkNum != 0) {
        MB4Ev_BranchMain(mb4ev_RevBranch2EventMasu, mb4ev_RevBranch2EventLink, mb4ev_RevBranch2EventTree);
    }
}

// Fork 3 for a player walking in reverse.
void MB4_RevBranch3Event(void) {
    if ((MBPlayerGet(-1)->rev & 0x80) && mbWalkNum != 0) {
        MB4Ev_BranchMain(mb4ev_RevBranch3EventMasu, mb4ev_RevBranch3EventLink, mb4ev_RevBranch3EventTree);
    }
}

// Fork 4 for a player walking in reverse.
void MB4_RevBranch4Event(void) {
    if ((MBPlayerGet(-1)->rev & 0x80) && mbWalkNum != 0) {
        MB4Ev_BranchMain(mb4ev_RevBranch4EventMasu, mb4ev_RevBranch4EventLink, mb4ev_RevBranch4EventTree);
    }
}

// Fork 5 for a player walking in reverse.
void MB4_RevBranch5Event(void) {
    if ((MBPlayerGet(-1)->rev & 0x80) && mbWalkNum != 0) {
        MB4Ev_BranchMain(mb4ev_RevBranch5EventMasu, mb4ev_RevBranch5EventLink, mb4ev_RevBranch5EventTree);
    }
}

// Fork 6 for a player walking in reverse.
void MB4_RevBranch6Event(void) {
    if ((MBPlayerGet(-1)->rev & 0x80) && mbWalkNum != 0) {
        MB4Ev_BranchMain(mb4ev_RevBranch6EventMasu, mb4ev_RevBranch6EventLink, mb4ev_RevBranch6EventTree);
    }
}

// Fork 7 for a player walking in reverse.
void MB4_RevBranch7Event(void) {
    if ((MBPlayerGet(-1)->rev & 0x80) && mbWalkNum != 0) {
        MB4Ev_BranchMain(mb4ev_RevBranch7EventMasu, mb4ev_RevBranch7EventLink, mb4ev_RevBranch7EventTree);
    }
}

// The MB4_Link events below join the end of one chain of spaces to the next one.
// Coming from space 0x28: set the next space to chain 13, index 11.
void MB4_LinkMasu28Event(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x28) {
        MBMoveNextMasuSet(-1, 0xd, 0xb);
    }
}

// Coming from space 0x5b: set the next space to chain 1, index 25.
void MB4_LinkMasu5BEvent(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x5b) {
        MBMoveNextMasuSet(-1, 1, 0x19);
    }
}

// Coming from space 0x41: set the next space to chain 1, index 25.
void MB4_LinkMasu41Event(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x41) {
        MBMoveNextMasuSet(-1, 1, 0x19);
    }
}

// Coming from space 0x57: set the next space to chain 1, index 18.
void MB4_LinkMasu57Event(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x57) {
        MBMoveNextMasuSet(-1, 1, 0x12);
    }
}

// Coming from space 0x51: set the next space to chain 2, index 7.
void MB4_LinkMasu51Event(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x51) {
        MBMoveNextMasuSet(-1, 2, 7);
    }
}

// Coming from space 0x70: set the next space to chain 4, index 4.
void MB4_LinkMasu70Event(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x70) {
        MBMoveNextMasuSet(-1, 4, 4);
    }
}

// Coming from space 0xc: set the next space to chain 4, index 4.
void MB4_LinkMasu0CEvent(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0xc) {
        MBMoveNextMasuSet(-1, 4, 4);
    }
}

// Coming from space 9: set the next space to chain 6, index 2.
void MB4_LinkMasu09AEvent(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 9) {
        MBMoveNextMasuSet(-1, 6, 2);
    }
}

// Coming from space 9: set the next space to chain 1, index 14.
void MB4_LinkMasu09BEvent(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 9) {
        MBMoveNextMasuSet(-1, 1, 0xe);
    }
}

// Coming from space 0xe: set the next space to chain 6, index 2.
void MB4_LinkMasu0EEvent(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0xe) {
        MBMoveNextMasuSet(-1, 6, 2);
    }
}

// Coming from space 0x10: set the next space to chain 12, index 7.
void MB4_LinkMasu10Event(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x10) {
        MBMoveNextMasuSet(-1, 0xc, 7);
    }
}

// Coming from space 0x4d: set the next space to chain 2, index 7.
void MB4_LinkMasu4DEvent(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x4d) {
        MBMoveNextMasuSet(-1, 2, 7);
    }
}

// Coming from space 0x42: set the next space to chain 9, index 6.
void MB4_LinkMasu42Event(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x42) {
        MBMoveNextMasuSet(-1, 9, 6);
    }
}

// Coming from space 0x58: set the next space to chain 2, index 4.
void MB4_LinkMasu58Event(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x58) {
        MBMoveNextMasuSet(-1, 2, 4);
    }
}

// Coming from space 0x3d: set the next space to chain 9, index 6.
void MB4_LinkMasu3DEvent(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x3d) {
        MBMoveNextMasuSet(-1, 9, 6);
    }
}

// Coming from space 0x19: set the next space to chain 11, index 4.
void MB4_LinkMasu19Event(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x19) {
        MBMoveNextMasuSet(-1, 0xb, 4);
    }
}

// Coming from space 0x37: set the next space to chain 1, index 5.
void MB4_LinkMasu37Event(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x37) {
        MBMoveNextMasuSet(-1, 1, 5);
    }
}

// Coming from space 0x1c: set the next space to chain 11, index 4.
void MB4_LinkMasu1CEvent(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x1c) {
        MBMoveNextMasuSet(-1, 0xb, 4);
    }
}

// Coming from space 0x3a: set the next space to chain 13, index 11.
void MB4_LinkMasu3AEvent(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x3a) {
        MBMoveNextMasuSet(-1, 0xd, 0xb);
    }
}

// Coming from space 0x66: set the space behind to chain 1, index 20.
void MB4_LinkBackMasu66Event(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x66) {
        MBMoveBackMasuSet(-1, 1, 0x14);
    }
}

// Skeleton key gate menu. A computer player takes the first answer.
s32 MB4Ev_YesNoChoiceGet(s32 ignored) {
    s32 presses = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb4ev_ChoicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                presses = 1;
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (presses != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; presses != 0; j++) {
            if (--presses == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], 0x10);
            }
        }
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    HuWinChoiceWait(mbDlgWinId, 0, 1);
}

// A gate in the path: use a Skeleton Key to open it or take the other way.
void MB4_SkeletonGateEvent(void) {
    GW_SYSTEM *loc;
    GW_PLAYER *player;
    s32 flag;
    s32 choice;
    void *prc;
    s16 masu;
    s16 masuId;

    loc = &GwSystem;
    player = MBPlayerGet(GwSystem.current_player_index);
    flag = 1;

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) != 0x6F) {
        if (MBMasuLinkMasuIdGet(player->blink, player->bidx) != 0x6A) {
            if (MBItemFind(GwSystem.current_player_index, 1) != -1) {
                MBDiceNumberKill(GwSystem.current_player_index);
                MBPlayerMotionSet(-1, -1, 2);
                masu = MBMasuLinkMasuIdGet(player->clink, player->cidx);
                switch (masu) {
                    case 0x70:
                    case 0x88:
                        MBPlayerTurnMasu(-1, 8, 0x6F);
                        break;
                    default:
                        MBPlayerTurnMasu(-1, 8, 0x6A);
                        break;
                }
                HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
                HuPrcChildWait();
                MBPlayerVibrate(-1, 1);

                while (1) {
                    MBDlgWinCreate(0x38, 0x4103);
                    choice = MB4Ev_YesNoChoiceGet(0);
                    MBDlgWinClose();
                    MBDlgWinKill();

                    switch (choice) {
                        case 0:
                            MBDlgWinExec(0x38, 0x4104);
                            GwPlayer[loc->current_player_index].itemNo[MBItemFind(loc->current_player_index, 1)] = -1;
                            MBItemRemoveEmpty(GwSystem.current_player_index);
                            MBStatusItemIconSprReinit(-1);
                            masu = MBMasuLinkMasuIdGet(player->clink, player->cidx);
                            switch (masu) {
                                case 0x70:
                                    MB4Ev_KeyGateOpen(0, 0);
                                    break;
                                case 0x88:
                                    MB4Ev_KeyGateOpen(0, 1);
                                    break;
                                case 0x69:
                                    MB4Ev_KeyGateOpen(1, 0);
                                    break;
                                default:
                                    MB4Ev_KeyGateOpen(1, 1);
                                    break;
                            }
                            flag = 0;
                            prc = MBPlayerVibrateObjCreate(-1, 2, 5);
                            HuPrcSleep(0x14);
                            MBPlayerVibrateObjKill(prc);
                            break;
                        case 1:
                            MBDlgWinExec(0x38, 0x4105);
                            break;
                        case 2:
                            MB4_MapScroll();
                            continue;
                        default:
                            break;
                    }
                    break;
                }

                MBDiceNumberDisp(loc->current_player_index);
                HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
                HuPrcChildWait();
            } else {
                MBDlgWinExec(-1, 0x4106);
            }
        }
    }

    if (flag != 0) {
        masuId = MBMasuLinkMasuIdGet(player->clink, player->cidx);
        switch (masuId) {
            case 0x70:
                MBMoveNextMasuSet(-1, 5, 0);
                player->rev |= 1;
                break;
            case 0x88:
                MBMoveNextMasuSet(-1, 3, 2);
                player->rev &= ~1;
                break;
            case 0x69:
                MBMoveNextMasuSet(-1, 0xE, 1);
                player->rev |= 1;
                break;
            default:
                MBMoveNextMasuSet(-1, 0xC, 2);
                player->rev &= ~1;
                break;
        }
    }

    omDelPrcObj(NULL);
}

// Empty function.
void MB4_Empty1(void) {
}

// Empty function.
void MB4_Empty2(void) {
}

// Empty function.
void MB4_Empty3(void) {
}

// Run a choice window for a human or a computer player.
s32 MB4Ev_ChoiceGet(s32 comRule, s32 comChoice) {
    s32 presses = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb4ev_ChoicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                switch (comRule) {
                    case 0:
                        presses = func_800EF0D8_shared_board(0) + 1;
                        break;
                    case 1:
                        presses = func_800EF0D8_shared_board(1) + 1;
                        break;
                    case 2:
                        presses = comChoice + 1;
                        break;
                    default:
                        presses = MBComTreeExec((void *)comRule) + 1;
                        break;
                }
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (presses != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; presses != 0; j++) {
            if (--presses == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    return HuWinChoiceWait(mbDlgWinId, 0, 1);
}

// Shows a message in a window, waits for the player, then closes the window.
void MB4Ev_MesWinShow(s16 charId, s32 mesNum, s16 align, s32 playerNo) {
    s16 winSize[2];
    s16 winId;

    HuWinMesMaxSizeGet(1, winSize, mesNum);
    winId = MBWinCreate(charId, winSize, align);
    mbDlgWinId = winId;
    HuWinMesSet(winId, mesNum, -1, -1);
    HuWinPortraitOpen(winId);
    MBWinPlayerWait(winId, playerNo);
    HuWinPortraitClose(winId, 0);
    HuWinKill(winId);
}

// Process: keeps the selected item icon hidden.
void MB4Ev_ItemHideLoop(void) {
    while (TRUE) {
        MBStatusItemAttrSet(GwSystem.current_player_index, MBItemSelNoGet(), 0x8000);
        HuPrcVSleep();
    }
}

// The star space: buy a star for 20 coins.
void MB4Ev_StarMasu(void) {
    GW_SYSTEM *loc;
    s16 spaceIdx;
    s16 choice;

    spaceIdx = MBMasuCurGet();
    loc = &GwSystem;
    spaceIdx = MB4Ev_StarCheck(spaceIdx);
    if (spaceIdx == 1) {
        MBDiceNumberKill(loc->current_player_index);
        MBPlayerMotionSet(-1, -1, 2);
        MBPlayerTurnMasu(-1, 8, MB4_StarMasuGet());
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWait();
        HuAudFXPlay(0x159);

        if (GwPlayer[loc->current_player_index].itemTurn != 0) {
            MBDlgWinInsertCreate(0x16, 0x4805, GwPlayer[loc->current_player_index].chr + 0x1C00, 0, 0, 0, 0);
            MBDlgWinNextWait();
            MBDlgWinClose();
            MBDlgWinKill();
        }

        if (GwPlayer[loc->current_player_index].star >= 99) {
            MBDlgWinExec(0x16, 0x4804);
        } else {
            if (GwPlayer[loc->current_player_index].coin >= 20) {
            purchaseMenu:
                MBDlgWinInsertCreate(0x16, 0x4800, GwPlayer[loc->current_player_index].chr + 0x1C00, 0, 0, 0, 0);
                choice = MB4Ev_ChoiceGet(2, 0);
                MBDlgWinClose();
                MBDlgWinKill();

                switch (choice) {
                    case 0:
                        MBCoinChangeCreate(loc->current_player_index, -20);
                        MBCoinTakeCreate(loc->current_player_index, -20);
                        HuPrcSleep(30);
                        MBDlgWinExec(0x16, 0x4802);
                        if (D_800A12D0_main != 0) {
                            HuAudSeqStop();
                            HuSndMusFadeOut(D_800C9930_main, 60);
                            D_800C9930_main = -1;
                        } else {
                            HuAudSeqFadeOut(0x5A);
                        }
                        MB4Ev_StarGetStart(mb4_MillenniumStarModelBase);
                        HuPrcSleep(30);
                        func_800EDA58_shared_board();
                        func_800FF7F0_shared_board(2);
                        MB4_Empty2();
                        return;
                    case 1:
                        if (D_800A12D0_main != 0) {
                            HuSndMusFadeOut(D_800C9930_main, 60);
                            HuSndMusStart(D_800CE198_main);
                            HuAudSeqVolFadeOut(0);
                            HuAudSeqVolFadeIn(0x5A);
                            D_800C9930_main = -1;
                        }
                        MBDlgWinExec(0x16, 0x4803);
                        MBDiceNumberDisp(loc->current_player_index);
                        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
                        HuPrcChildWait();
                        MB4_Empty2();
                        return;
                    case 2:
                        MB4_MapScroll();
                        goto purchaseMenu;
                    default:
                        MB4_Empty2();
                        return;
                }
            } else {
                MBDlgWinExec(0x16, 0x4801);
            }
        }

        if (D_800A12D0_main != 0) {
            HuSndMusFadeOut(D_800C9930_main, 60);
            HuSndMusStart(D_800CE198_main);
            HuAudSeqVolFadeOut(0);
            HuAudSeqVolFadeIn(0x5A);
            D_800C9930_main = -1;
        }

        MBDiceNumberDisp(loc->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWait();
    }

    MB4_Empty2();
}

// Koopa Bank: pay 5 coins in, or take everything with a Koopa Kard.
void MB4_BankEvent(void) {
    Object *model;
    Object *effectModel;
    SpaceData *spaceA;
    SpaceData *spaceB;
    GW_SYSTEM *sys;
    Vec *vec;
    s16 mgId;
    s32 choice;
    s32 flag;
    f32 angle;
    f32 speed;
    f32 scaleK;
    f32 scaleBase;
    f32 scaleStep;
    f32 scaleLimit;
    f32 wave;
    char numStr[0x10];
    char totalStr[0x10];
    Vec bankDir;

    flag = 0;
    mgId = MBMasuCurGet();
    sys = &GwSystem;
    spaceA = NULL;
    spaceB = NULL;
    if (MBDiceValGet(sys->current_player_index) <= 0) {
        MBPlayerVibrate(-1, 3);
    }
    MBPlayerMotionSet(-1, -1, 2);

    switch (mgId) {
        case 0x3D:
            MBPlayerTurnMasu(-1, 8, 0x77);
            spaceA = MBMasuGet(0x77);
            spaceB = MBMasuGet(0x3D);
            break;
        case 6:
            MBPlayerTurnMasu(-1, 8, 0x6D);
            spaceA = MBMasuGet(0x6D);
            spaceB = MBMasuGet(6);
            break;
    }

    HuPrcSleep(8);
    if (MBDiceValGet(sys->current_player_index) > 0) {
        MBDiceNumberKill(sys->current_player_index);
    }
    HuAudFXPlay(0x114);

    model = MBModelCreate(0x32, NULL);
    MBModelTempAllocFree(model);
    vec = &bankDir;
    HuVecSubtract(vec, &spaceB->coords, &spaceA->coords);
    MBVecNormalize(vec);
    HuVecCopy3F(&model->rot, vec);
    model->scale.y = 0.0f;
    HuVecCopy3F(&model->coords, &spaceA->coords);
    MBMotionSet(model, -1, 1);
    MBModelDispFlagOn(model);

    effectModel = MBModelCreate(0x35, mb4ev_BankMotionTbl);
    MBModelTempAllocFree(effectModel);
    HuVecCopy3F(&effectModel->rot, vec);
    HuVecCopy3F(&effectModel->coords, &spaceA->coords);
    effectModel->scale.y = effectModel->scale.x = effectModel->scale.z = 1.2f;
    MBModelDispOff(effectModel);

    speed = 1.0f / sindf(50.0f);
    angle = 0.0f;
    scaleK = 0.2f;
    scaleBase = 0.8f;
    scaleStep = 11.25f;
    scaleLimit = 90.0f;
    for (; angle < scaleLimit; angle += scaleStep) {
        model->scale.y = sindf(angle) * speed;
        wave = sindf(angle) * speed;
        model->scale.x = wave * scaleK + scaleBase;
        wave = sindf(angle) * speed;
        model->scale.z = wave * scaleK + scaleBase;
        HuPrcVSleep();
    }

    if (50.0f < angle) {
        scaleK = 0.2f;
        scaleBase = 0.8f;
        scaleStep = 11.25f;
        do {
            model->scale.y = sindf(angle) * speed;
            wave = sindf(angle) * speed;
            model->scale.x = wave * scaleK + scaleBase;
            wave = sindf(angle) * speed;
            model->scale.z = wave * scaleK + scaleBase;
            HuPrcVSleep();
            angle -= scaleStep;
        } while (50.0f < angle);
    }

    model->scale.z = model->scale.x = model->scale.y = 1.0f;
    MBModelDispFlagOn(effectModel);

    if (MBItemFind(-1, 0xF) != -1) {
    dialogLoop:
        MBDlgWinInsertCreate(-1, 0x3A1D, 0, 0, 0, 0, 0);
        choice = MB4Ev_ChoiceGet((s32)mb4ev_BankComTree, 0);
        MBDlgWinClose();
        MBDlgWinKill();
        switch (choice) {
            case 0:
                flag = 1;
                break;
            case 2:
                MB4_MapScroll();
                goto dialogLoop;
        }
    }

    MBMotionSet(model, -1, 0);
    Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
    while (MBMotionCheck(model) == 0) {
        HuPrcVSleep();
    }
    HuAudFXPlay(0x259);
    MBMotionSet(effectModel, 0, 0);
    while (MBMotionCheck(effectModel) == 0) {
        HuPrcVSleep();
    }
    MBMotionSet(effectModel, -1, 2);

    if (flag != 0) {
        sprintf(numStr, "%d", GwSystem.bank_coins);
        if (GwSystem.bank_coins != 0) {
            MBDlgWinInsertCreate(2, 0x3A1E, (s32)numStr, 0, 0, 0, 0);
        } else {
            MBDlgWinInsertCreate(2, 0x3A1F, 0, 0, 0, 0, 0);
        }
        MBDlgWinNextWait();
        MBDlgWinClose();
        MBDlgWinKill();

        if (GwSystem.bank_coins != 0) {
            mbItemBtnF = 0;
            MB4Ev_KoopaKard();
            mbItemBtnF = 1;
        } else {
            MBDlgWinInsertCreate(2, 0x3A21, 0, 0, 0, 0, 0);
            MBDlgWinNextWait();
            MBDlgWinClose();
            MBDlgWinKill();
            GwPlayer[sys->current_player_index].itemNo[MBItemFind(-1, 0xF)] = -1;
            MBItemRemoveEmpty(sys->current_player_index);
            MBStatusItemIconSprReinit(sys->current_player_index);
        }

        if (MBDiceValGet(sys->current_player_index) > 0) {
            MBDiceNumberDisp(sys->current_player_index);
        }
    } else {
        if (MBDiceValGet(sys->current_player_index) > 0) {
            if ((GwPlayer[sys->current_player_index].coin != 0) && (GwPlayer[sys->current_player_index].coin < 5)) {
                sprintf(numStr, "%d", GwPlayer[sys->current_player_index].coin);
                sprintf(totalStr, "%d", GwSystem.bank_coins + GwPlayer[sys->current_player_index].coin);
                MBDlgWinInsertCreate(2, 0x1201, (s32)numStr, (s32)totalStr, 0, 0, 0);
                MBDlgWinClose();
                GwSystem.bank_coins += GwPlayer[sys->current_player_index].coin;
                MB4_BankCoinUpdate();
                MBCoinChangeCreate(sys->current_player_index, -GwPlayer[sys->current_player_index].coin);
                MBCoinTakeCreate(sys->current_player_index, -GwPlayer[sys->current_player_index].coin);
                HuPrcSleep(30);
                MBDlgWinReopen();
            } else if (GwPlayer[sys->current_player_index].coin == 0) {
                sprintf(numStr, "%d", GwSystem.bank_coins);
                MBDlgWinInsertCreate(2, 0x1202, (s32)numStr, 0, 0, 0, 0);
            } else {
                sprintf(numStr, "%d", GwSystem.bank_coins + 5);
                MBDlgWinInsertCreate(2, 0x1200, (s32)numStr, 0, 0, 0, 0);
                MBDlgWinClose();
                GwSystem.bank_coins += 5;
                MB4_BankCoinUpdate();
                MBCoinChangeCreate(sys->current_player_index, -5);
                MBCoinTakeCreate(sys->current_player_index, -5);
                HuPrcSleep(30);
                MBDlgWinReopen();
            }
            MBDlgWinNextWait();
            MBDlgWinClose();
            MBDlgWinKill();
            MBDiceNumberDisp(sys->current_player_index);
            HuPrcSleep(10);
        } else {
            if (GwSystem.bank_coins != 0) {
                sprintf(numStr, "%d", GwSystem.bank_coins);
                MBDlgWinInsertCreate(2, 0x1203, (s32)numStr, 0, 0, 0, 0);
                MBDlgWinNextWait();
                MBDlgWinClose();
                MBCoinChangeCreate(sys->current_player_index, GwSystem.bank_coins);
                MBCoinTakeCreate(sys->current_player_index, GwSystem.bank_coins);
                GwSystem.bank_coins = 0;
                MB4_BankCoinUpdate();
                MBVecForwardSet(&MBPlayerGet(-1)->player_obj->rot);
                MBPlayerMotionSet(-1, 5, 0);
                CharFXPlayPlayer(0x274, sys->current_player_index);
                HuPrcSleep(30);
                MBPlayerMotionSet(-1, -1, 2);
                MBDlgWinReopen();
                MBDlgWinNextWait();
                MBDlgWinClose();
                MBDlgWinKill();
            } else {
                MBDlgWinExec(2, 0x1204);
            }
        }
    }

    HuAudFXPlay(0x115);
    MBMotionSet(model, -1, 4);
    Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
    Hu3DMotionTimeSet(
        model->omObj1->model[0], D_800CCF58_main[HmfModelData[model->omObj1->model[0]].unk02].unk02);
    while (MBMotionStartCheck(model) == 0) {
        HuPrcVSleep();
    }
    MBModelDispOff(effectModel);

    speed = 1.0f / sindf(50.0f);
    angle = 50.0f;
    scaleK = 0.2f;
    scaleBase = 0.8f;
    scaleStep = 11.25f;
    scaleLimit = 90.0f;
    for (; angle < scaleLimit; angle += scaleStep) {
        model->scale.y = sindf(angle) * speed;
        wave = sindf(angle) * speed;
        model->scale.x = wave * scaleK + scaleBase;
        wave = sindf(angle) * speed;
        model->scale.z = wave * scaleK + scaleBase;
        HuPrcVSleep();
    }

    angle = 90.0f;
    scaleK = 0.2f;
    scaleBase = 0.8f;
    scaleStep = 11.25f;
    scaleLimit = 0.0f;
    for (; scaleLimit < angle; angle -= scaleStep) {
        model->scale.y = sindf(angle) * speed;
        wave = sindf(angle) * speed;
        model->scale.x = wave * scaleK + scaleBase;
        wave = sindf(angle) * speed;
        model->scale.z = wave * scaleK + scaleBase;
        HuPrcVSleep();
    }

    model->scale.y = 0;
    model->scale.x = 0;
    model->scale.z = 0;
    MBModelKill(model);
    MBModelKill(effectModel);
    MB4_Empty1();
}

// Returns the position of an item in the shop's current list, or -1.
s32 MB4Ev_ShopItemIndexGet(s32 itemId) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (mb4ev_ShopItemEnabled[i] != 0) {
            if (mb4ev_ShopItemList[mb4ev_ShopCurShop]
                              [mb4ev_ShopCurList][i] == itemId) {
                return i;
            }
        }
    }
    return -1;
}

// Returns the number of items in the current shop list.
s32 MB4_ShopItemNumGet(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (mb4ev_ShopItemList[mb4ev_ShopCurShop]
                          [mb4ev_ShopCurList][i] == -1) {
            break;
        }
    }
    return i;
}

// Process: squashes and stretches an item sprite.
void MB4Ev_ShopItemSprBounce(void) {
    s32 sprite = (s32)HuPrcCurrentGet()->user_data;
    f32 angle;
    f32 scaleX;

    MBPlayerGet(GwSystem.current_player_index);
    MBPlayerVibrate(-1, 2);
    HuAudFXPlay(0x15A);
    for (angle = 0.0f; angle < 180.0f; angle += 20.0f) {
        scaleX = sindf(angle) * 1.5f + 1.0f;
        HuSprScaleSet(sprite, 0, scaleX, 1.0f - sindf(angle) * 0.5f);
        HuPrcVSleep();
    }
    for (; angle < 360.0f; angle += 20.0f) {
        scaleX = sindf(angle) * 0.5f + 1.0f;
        HuSprScaleSet(sprite, 0, scaleX, 1.0f - sindf(angle) * 0.25f);
        HuPrcVSleep();
    }
    HuSprScaleSet(sprite, 0, 1.0f, 1.0f);
    omDelPrcObj(NULL);
}

// The item shop.
void MB4_ShopExec(void) {
    GW_SYSTEM *system = &GwSystem;
    SpaceData *spaceA;
    SpaceData *spaceB;
    Object *model;
    Object *playerObj;
    Unk3 *helpWin;
    void *data;
    Process *prc;
    u8 enabled[9];
    u8 itemFlags[6][4];
    Vec shopDir;
    s32 dlgWin;
    s16 shopIdx;
    s32 flag2;
    s32 id;
    s32 slot;
    s32 row;
    s32 row2;
    s32 sel;
    s32 choice;
    s32 count;
    s32 item;
    s8 *itemPtr;
    s8(*shopTable)[5][7];
    s8(*shopItems)[7];
    s32 timer;
    s32 randVal;
    s32 i;
    s32 j;
    s32 grp;
    s32 grp2;
    s16 spriteId;
    s32 spriteId2;
    s16 sprY;
    s16 masuId;
    s16 camMasu;
    GW_PLAYER *player;
    Object *effectModel;
    f32 angle;
    f32 speed;
    f32 scaleK;
    f32 scaleBase;
    f32 scaleStep;
    f32 scaleLimit;
    f32 wave;
    f32 scale;
    player = MBPlayerGet(-1);
    spaceA = NULL;
    spaceB = NULL;
    model = NULL;
    effectModel = NULL;
    MBPlayerMotionSet(-1, -1, 2);

    masuId = MBMasuLinkMasuIdGet(player->clink, player->cidx);
    switch (masuId) {
        case 0x71:
            camMasu = 0x75;
            spaceA = MBMasuGet(0x75);
            spaceB = MBMasuGet(0x71);
            mb4ev_ShopSide = 0;
            break;
        case 0x8C:
            camMasu = 0x76;
            spaceA = MBMasuGet(0x76);
            spaceB = MBMasuGet(0x8C);
            mb4ev_ShopSide = 1;
            break;
        default:
            camMasu = -1;
            break;
    }

    if (camMasu != -1) {
        MBPlayerTurnMasu(-1, 8, camMasu);
        HuPrcSleep(8);
    }
    MBDiceNumberKill(system->current_player_index);

    switch (GwSystem.forceShopHost) {
        case 0:
            shopIdx = !MBRandCheck100(0x42);
            break;
        case 1:
            shopIdx = 0;
            break;
        default:
            shopIdx = 1;
            break;
    }

    dlgWin = 3;
    if (shopIdx != 0) {
        dlgWin = 5;
    }

    if (camMasu != -1) {
        flag2 = (shopIdx << 1) >> 1;
        id = (-shopIdx & 0x31) | 0x30;
        HuAudFXPlay(0x114);
        model = MBModelCreate(id, NULL);
        MBModelTempAllocFree(model);
        HuVecSubtract(&shopDir, &spaceB->coords, &spaceA->coords);
        MBVecNormalize(&shopDir);
        HuVecCopy3F(&model->rot, &shopDir);
        model->scale.y = 0.0f;
        MBMotionSet(model, -1, 1);
        MBModelDispFlagOn(model);
        HuVecCopy3F(&model->coords, &spaceA->coords);

        if (flag2 != 0) {
            effectModel = MBModelCreate(0x39, mb4ev_ShopMotionTblB);
        } else {
            effectModel = MBModelCreate(0x1B, mb4ev_ShopMotionTblA);
        }
        MBModelTempAllocFree(effectModel);
        HuVecCopy3F(&effectModel->rot, &shopDir);
        HuVecCopy3F(&effectModel->coords, &spaceA->coords);
        effectModel->scale.y = effectModel->scale.x = effectModel->scale.z = 1.2f;
        MBModelDispOff(effectModel);

        speed = 1.0f / sindf(50.0f);
        angle = 0.0f;
        scaleK = 0.2f;
        scaleBase = 0.8f;
        scaleStep = 11.25f;
        scaleLimit = 90.0f;
        for (; angle < scaleLimit; angle += scaleStep) {
            model->scale.y = sindf(angle) * speed;
            wave = sindf(angle) * speed;
            model->scale.x = wave * scaleK + scaleBase;
            wave = sindf(angle) * speed;
            model->scale.z = wave * scaleK + scaleBase;
            HuPrcVSleep();
        }

        for (; 50.0f < angle; angle -= scaleStep) {
            scaleK = 0.2f;
            scaleBase = 0.8f;
            scaleStep = 11.25f;
            model->scale.y = sindf(angle) * speed;
            wave = sindf(angle) * speed;
            model->scale.x = wave * scaleK + scaleBase;
            wave = sindf(angle) * speed;
            model->scale.z = wave * scaleK + scaleBase;
            HuPrcVSleep();
        }

        model->scale.y = model->scale.x = model->scale.z = 1.0f;
        MBModelDispFlagOn(effectModel);
        MBMotionSet(model, -1, 0);
        Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
        while (MBMotionCheck(model) == 0) {
            HuPrcVSleep();
        }
        MBMotionSet(effectModel, 0, 0);

        if (shopIdx != 0) {
            HuAudFXPlay(0x2A0);
        } else {
            if (GwPlayer[system->current_player_index].coin < 5 || MBItemFindEmpty(system->current_player_index) == -1) {
                HuAudFXPlay(0x29A);
            } else if (system->current_turn != system->total_turns) {
                HuAudFXPlay(0x298);
            } else {
                HuAudFXPlay(0x29A);
            }
        }

        while (MBMotionCheck(effectModel) == 0) {
            HuPrcVSleep();
        }
        MBMotionSet(effectModel, -1, 2);
    }

    if (system->current_turn == system->total_turns) {
        MBDlgWinExec(dlgWin, mb4ev_ShopLastTurnMes[shopIdx]);
        goto end;
    }
    if (MBItemFindEmpty(system->current_player_index) == -1) {
        MBDlgWinExec(dlgWin, mb4ev_ShopFullMes[shopIdx]);
        goto end;
    }
    if (GwPlayer[system->current_player_index].coin < 5) {
        MBDlgWinExec(dlgWin, mb4ev_ShopNoCoinMes[shopIdx]);
        goto end;
    }

itemSelect:
    MBDlgWinCreate(dlgWin, mb4ev_ShopWelcomeMes[shopIdx]);
    choice = MB4_ComShopEnterChoice();
    MBDlgWinClose();
    MBDlgWinKill();

    switch (choice) {
        case 0:

        restart:
            i = BoardGetTurnTier(-1);
            row = mb4ev_ShopListByTurnRank[shopIdx][i][BoardPlayerRankCalc(system->current_player_index)];
            count = 0;
            for (j = 0; j < 7; j++) {
                if (mb4ev_ShopItemList[shopIdx][row][j] == -1) {
                    continue;
                }
                if (mb4ev_ShopItemList[shopIdx][row][j] >= 6) {
                    break;
                }
                enabled[j] = 1;
                count++;
            }
            i = 0;
            for (; j < 7; j++, i++) {
                enabled[j] = 1;
                itemFlags[i][0] = 0;
                if (mb4ev_ShopItemList[shopIdx][row][j] == -1) {
                    continue;
                }
                if (D_80100F94_shared_board[mb4ev_ShopItemList[shopIdx][row][j]] >
                    GwPlayer[system->current_player_index].coin) {
                    enabled[j] = 0;
                    itemFlags[i][0] = 1;
                }
                itemFlags[i][1] = 0;
                count++;
            }
            for (; j < 9; j++) {
                enabled[j] = 1;
            }

            MBDlgWinInsertCreate(dlgWin, mb4ev_ShopListMesTbl[row][slot = shopIdx], (s32)itemFlags[0],
                                 (s32)itemFlags[1], (s32)itemFlags[2], (s32)itemFlags[3], (s32)itemFlags[4]);
            func_800ECAA8_shared_board(0);
            mb4ev_ShopCurShop = slot;
            mb4ev_ShopCurList = row;
            mb4ev_ShopItemEnabled = enabled;
            sel = MB4_ComShopItemChoice(enabled);
            MBDlgWinClose();
            MBDlgWinKill();

            if (sel == count) {
                mbItemBtnF = 0;
                MBItemSelNoClear();
                MBItemDescExec(system->current_player_index);
                mbItemBtnF = 1;
                goto restart;
            }
            if (sel == count + 1 || sel == -1) {
                goto itemSelect;
            }

            playerObj = player->player_obj;
            i = shopIdx;
            shopTable = mb4ev_ShopItemList;
            shopItems = shopTable[i];
            itemPtr = (s8 *)(row * 7);
            itemPtr += (s32)shopItems;
            itemPtr += sel;
            MBCoinChangeCreate(system->current_player_index, -D_80100F94_shared_board[*itemPtr]);
            MBCoinTakeCreate(system->current_player_index, -D_80100F94_shared_board[*itemPtr]);
            HuPrcSleep(30);

            if (*itemPtr == 0x13) {
                item = i + 0x13;
            } else {
                GwPlayer[system->current_player_index].itemNo[MBItemFindEmpty(system->current_player_index)] =
                    mb4ev_ShopItemList[shopIdx][row][sel];
                item = mb4ev_ShopItemList[shopIdx][row][sel];
            }

            grp = HuSprGrpCreate(1, 5);
            i = 0;
            data = DataRead(D_8010197C_shared_board[item]);
            spriteId = HuSprResRead(data);
            DataClose(data);
            HuSprResSet(grp, 0, spriteId, 0);
            HuSprPriSet(grp, 0, 0xA);
            HuSprAnmModeSet(grp, 0, 0);
            HuSprAttrSet(grp, 0, 0x180C);
            HuSprPosSet(grp, 0, 0xA0, 0x5A);
            HuSprAlphaSet(grp, 0, 0);
            MBVecForwardSet(&shopDir);
            MBVecTurnCreate(&player->player_obj->rot, &shopDir, &player->player_obj->rot, 0xA);
            HuAudFXPlay(0x19);
            for (; i < 10; i++) {
                HuSprAlphaSet(grp, 0, i * 25);
                HuPrcVSleep();
            }
            HuSprAlphaSet(grp, 0, 0x100);

            if (mb4ev_ShopItemList[shopIdx][row][sel] == 0x13) {
                while (MBItemFindEmpty(system->current_player_index) != -1) {
                    row2 = mb4ev_ShopGiftRowByTurnRank[shopIdx][BoardGetTurnTier(-1)]
                                         [BoardPlayerRankCalc(system->current_player_index)];
                    randVal = MBRand(100.0f);
                    for (i = 0; i < 10; i++) {
                        if (randVal < mb4ev_ShopGiftOdds[shopIdx][row2][i]) {
                            break;
                        }
                    }
                    item = mb4ev_ShopGiftItem[shopIdx][i];

                    if (camMasu != -1) {
                        helpWin = MBHelpWinCreate(0x15, 0xA0, 1);
                    } else {
                        playerObj->flags |= 0x10;
                        helpWin = MBHelpWinCreate(0x15, 0xA0, 0);
                    }
                    timer = 30;

                    if ((*(u16 *)((u8 *)D_800C9520_main + (GwPlayer[system->current_player_index].pad << 1)) & 0x8000) == 0) {
                        row = (s32)D_800C9520_main;
                        while (1) {
                            if (MBPlayerComCheck(-1) != 0) {
                                timer--;
                                if (timer == -1) {
                                    break;
                                }
                            }
                            HuPrcVSleep();
                            if (((u16 *)row)[GwPlayer[system->current_player_index].pad] & 0x8000) {
                                break;
                            }
                        }
                    }
                    MBHelpWinKill(helpWin);

                    MBPlayerMotionSet(system->current_player_index, 2, 0);
                    MBModelJumpSet(playerObj, 2.0f, -0.3f);
                    HuPrcSleep(5);
                    prc = omAddPrcObj(MB4Ev_ShopItemSprBounce, 0x4002, 0, 0);
                    prc->user_data = (void *)grp;
                    MBModelJumpWait(playerObj);
                    MBPlayerMotionSet(-1, -1, 2);

                    grp2 = HuSprGrpCreate(1, 5);
                    i = 0;
                    data = DataRead(D_8010197C_shared_board[item]);
                    spriteId2 = HuSprResRead(data);
                    DataClose(data);
                    HuSprResSet(grp2, 0, spriteId2, 0);
                    HuSprPriSet(grp2, 0, 0xB);
                    HuSprAnmModeSet(grp2, 0, 0);
                    HuSprAttrSet(grp2, 0, 0x1000);
                    HuSprPosSet(grp2, 0, 0xA0, 0x5A);
                    HuSprAlphaSet(grp2, 0, 0);
                    MBVecForwardSet(&shopDir);
                    MBVecTurnCreate(&player->player_obj->rot, &shopDir, &player->player_obj->rot, 0xA);

                    sprY = 0x5A;
                    scale = 0.0f;
                    do {
                        HuSprPosSet(grp2, 0, 0xA0, sprY);
                        HuSprAlphaSet(grp2, 0, i * 25);
                        HuSprScaleSet(grp2, 0, scale, scale);
                        i++;
                        HuPrcVSleep();
                        sprY -= 3;
                        scale += 0.1f;
                    } while (i < 10);
                    HuSprScaleSet(grp2, 0, 1.0f, 1.0f);
                    HuSprAlphaSet(grp2, 0, 0x100);
                    HuPrcSleep(10);
                    GwPlayer[system->current_player_index].itemNo[MBItemFindEmpty(system->current_player_index)] = item;
                    HuSprGrpKill(grp2);
                    HuSprKill(spriteId2);
                }
                if (camMasu == -1) {
                    playerObj->flags &= ~0x10;
                }
            }

            HuPrcSleep(5);
            MBPlayerMotionSet(-1, 5, 0);
            HuPrcSleep(5);
            CharFXPlayPlayer(0x274, system->current_player_index);
            HuPrcSleep(20);
            HuPrcVSleep();
            MBPlayerMotionShiftSet(-1, -1, 0, 5, 2);
            HuPrcSleep(10);
            HuSprGrpKill(grp);
            HuSprKill(spriteId);
            break;
        case 1:
            MBDlgWinExec(dlgWin, mb4ev_ShopLeaveMes[shopIdx]);
            break;
        case 2:
            if (camMasu == -1) {
                MB4_MapScrollCancel();
                D_800CB99C_main = 1;
                omAllPause();
            } else {
                MB4_MapScroll();
            }
            goto itemSelect;
    }

end:
    if (camMasu != -1) {
        HuAudFXPlay(0x115);
        MBMotionSet(model, -1, 4);
        Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
        Hu3DMotionTimeSet(
            model->omObj1->model[0], D_800CCF58_main[HmfModelData[model->omObj1->model[0]].unk02].unk02);
        while (MBMotionStartCheck(model) == 0) {
            HuPrcVSleep();
        }
        MBModelDispOff(effectModel);

        speed = 1.0f / sindf(50.0f);
        angle = 50.0f;
        scaleK = 0.2f;
        scaleBase = 0.8f;
        scaleStep = 11.25f;
        scaleLimit = 90.0f;
        for (; angle < scaleLimit; angle += scaleStep) {
            model->scale.y = sindf(angle) * speed;
            wave = sindf(angle) * speed;
            model->scale.x = wave * scaleK + scaleBase;
            wave = sindf(angle) * speed;
            model->scale.z = wave * scaleK + scaleBase;
            HuPrcVSleep();
        }

        angle = 90.0f;
        scaleK = 0.2f;
        scaleBase = 0.8f;
        scaleStep = 11.25f;
        scaleLimit = 0.0f;
        for (; scaleLimit < angle; angle -= scaleStep) {
            model->scale.y = sindf(angle) * speed;
            wave = sindf(angle) * speed;
            model->scale.x = wave * scaleK + scaleBase;
            wave = sindf(angle) * speed;
            model->scale.z = wave * scaleK + scaleBase;
            HuPrcVSleep();
        }

        model->scale.y = 0;
        model->scale.x = 0;
        model->scale.z = 0;
        MBModelKill(model);
        MBModelKill(effectModel);
    }
    MBDiceNumberDisp(system->current_player_index);
    HuPrcSleep(10);
}

// Fades a model in.
void MB4Ev_TeresaFadeIn(Object *model) {
    s32 i;

    MBModelDispOn(model);

    for (i = 0; i < 256; i += 12, HuPrcVSleep()) {
        Hu3DModelTPLvlSet(model->omObj1->model[0], i);
        Hu3DModelTPLvlSet(model->omObj2->model[0], i);
    }
    Hu3DModelTPLvlSet(model->omObj1->model[0], 0xFF);
    Hu3DModelTPLvlSet(model->omObj2->model[0], 0xFF);
}

// Fades a model out and hides it.
void MB4Ev_TeresaFadeOut(Object *model) {
    s32 i;

    for (i = 255; i >= 0; i -= 12, HuPrcVSleep()) {
        Hu3DModelTPLvlSet(model->omObj1->model[0], i);
        Hu3DModelTPLvlSet(model->omObj2->model[0], i);
    }

    Hu3DModelTPLvlSet(model->omObj1->model[0], 0);
    Hu3DModelTPLvlSet(model->omObj2->model[0], 0);
    MBModelDispOff(model);
}

// Show a star leaving a player. Returns 0 if a Boo Repellent stopped it.
s32 MB4Ev_TeresaStarSteal(s32 playerIndex) {
    s32 hasRareItem = 0;
    s16 grp;
    void *data;
    s16 spriteId;
    s32 i;
    s32 duration;
    Process *process;

    grp = HuSprGrpCreate(1, 5);
    data = DataRead(0x13020E);
    spriteId = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(grp, 0, spriteId, 0);
    HuSprPriSet(grp, 0, 0xA);
    HuSprAnmModeSet(grp, 0, 0);
    HuSprAttrSet(grp, 0, 0x1000);
    HuSprPosSet(grp, 0, mb4ev_TeresaSprPos[playerIndex].x,
                       mb4ev_TeresaSprPos[playerIndex].y);
    HuSprAlphaSet(grp, 0, 0);
    HuAudFXPlay(0x134);

    for (i = 0; i < 0x11; i++) {
        HuSprPosSet(grp, 0,
                           (i * mb4ev_TeresaSprDir[playerIndex].x) +
                               mb4ev_TeresaSprPos[playerIndex].x,
                           (i * mb4ev_TeresaSprDir[playerIndex].y) +
                               mb4ev_TeresaSprPos[playerIndex].y);
        HuSprAlphaSet(grp, 0, i << 4);
        HuPrcVSleep();
    }
    HuSprAlphaSet(grp, 0, 0xFF);

    if (MBItemFind(playerIndex, 0xC) != -1) {
        hasRareItem = 1;
        process = omAddPrcObj(MB4Ev_BooRepellent, 0x4002, 0, 0);
        process->user_data = (void *)playerIndex;
    }

    if (!hasRareItem) {
        GwPlayer[playerIndex].star--;
    }
    MBPlayerVibrate(playerIndex, 5);
    HuAudFXPlay(0x257);

    duration = hasRareItem ? 0x78 : 0x1E;
    for (i = 0; i < duration; i++) {
        HuSprPosSet(grp, 0,
                           (mb4ev_TeresaSprDir[playerIndex].x * 16.0f) +
                               mb4ev_TeresaSprPos[playerIndex].x,
                           (mb4ev_TeresaSprDir[playerIndex].y * 16.0f) +
                               mb4ev_TeresaSprPos[playerIndex].y +
                               (sindf(i * 90) * 4.0f));
        HuPrcVSleep();
    }

    for (i = 0x10; i >= 0; i--) {
        HuSprPosSet(grp, 0,
                           (i * mb4ev_TeresaSprDir[playerIndex].x) +
                               mb4ev_TeresaSprPos[playerIndex].x,
                           (i * mb4ev_TeresaSprDir[playerIndex].y) +
                               mb4ev_TeresaSprPos[playerIndex].y);
        HuSprAlphaSet(grp, 0, i << 4);
        HuPrcVSleep();
    }
    HuSprGrpKill(grp);
    HuSprKill(spriteId);
    return !hasRareItem;
}

// Process: closes the message window and removes it.
void MB4Ev_MesWinCloseProc(void) {
    MBWinCloseKill();
    omDelPrcObj(NULL);
}

// Takes coins from a player, who presses A to lower the loss. Returns the coins taken.
s32 MB4Ev_TeresaSteal(s32 playerIndex) {
    s32 hasRareItem;
    s16 grp;
    void *data;
    s16 spriteId;
    s16 playerGrp;
    s16 playerSpriteId;
    s32 i;
    s32 state;
    s32 playerSpriteVisible;
    s16 delay;
    s32 angle;
    s32 attempts;
    void *dialog;
    Process *process;

    hasRareItem = 0;
    grp = HuSprGrpCreate(1, 5);
    data = DataRead(0x13020E);
    spriteId = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(grp, 0, spriteId, 0);
    HuSprPriSet(grp, 0, 0xA);
    HuSprAnmModeSet(grp, 0, 0);
    HuSprAttrSet(grp, 0, 0x1000);
    HuSprPosSet(grp, 0, mb4ev_TeresaSprPos[playerIndex].x,
                       mb4ev_TeresaSprPos[playerIndex].y);
    HuSprAlphaSet(grp, 0, 0);

    {
        playerGrp = HuSprGrpCreate(1, 5);
        playerSpriteVisible = 0;
        data = DataRead(D_80101040_shared_board[GwPlayer[playerIndex].chr]);
        playerSpriteId = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(playerGrp, 0, playerSpriteId, 0);
        HuSprPriSet(playerGrp, 0, 0xA);
        HuSprAnmModeSet(playerGrp, 0, 1);
        if (playerIndex & 1) {
            HuSprAttrSet(playerGrp, 0, 0x1001);
        } else {
            HuSprAttrSet(playerGrp, 0, 0x1000);
        }
        if (MBItemFind(playerIndex, 0xC) != -1) {
            HuSprAttrSet(playerGrp, 0, 0x8000);
        }
        HuSprPosSet(playerGrp, 0,
                           mb4ev_TeresaSprPos[playerIndex].x -
                               (mb4ev_TeresaSprDir[playerIndex].x * 16.0f) - 8.0f,
                           mb4ev_TeresaSprPos[playerIndex].y +
                               (mb4ev_TeresaSprDir[playerIndex].y * 16.0f));
        HuSprAlphaSet(playerGrp, 0, 0);
        HuAudFXPlay(0x133);

        for (i = 0; i < 0x11; i++) {
            HuSprPosSet(grp, 0,
                               (i * mb4ev_TeresaSprDir[playerIndex].x) +
                                   mb4ev_TeresaSprPos[playerIndex].x,
                               (i * mb4ev_TeresaSprDir[playerIndex].y) +
                                   mb4ev_TeresaSprPos[playerIndex].y);
            HuSprAlphaSet(grp, 0, i << 4);
            HuSprAlphaSet(playerGrp, 0, i << 4);
            HuPrcVSleep();
        }
        HuSprAlphaSet(grp, 0, 0xFF);
        HuSprAlphaSet(playerGrp, 0, 0xFF);

        MBWinInsertOpen(MBItemFind(playerIndex, 0xC) == -1 ? 0x620E : 0x620F,
                        (char *)mbCharNameMesTbl[GwPlayer[playerIndex].chr], 0, 0, 0, 0);
        MBPlayerVibrate(playerIndex, 2);
        MBWinWaitForPlayer(playerIndex);
        if (MBItemFind(playerIndex, 0xC) != -1) {
            omAddPrcObj(MB4Ev_MesWinCloseProc, 0x1000, 0, 0);
            HuPrcSleep(0x14);
        }

        attempts = 0;
        state = 0;
        if (MBItemFind(playerIndex, 0xC) != -1) {
            attempts = 1;
            hasRareItem = 1;
            process = omAddPrcObj(MB4Ev_BooRepellent, 0x4002, 0, 0);
            process->user_data = (void *)playerIndex;
        }
        HuAudFXPlay(0x133);
        dialog = MBPlayerVibrateObjCreate(playerIndex, 3, 5);
        delay = MBRand(10.0f) + 1;
        i = 0;
        angle = 0;

        for (; i < 0x78; i++, delay--) {
            if (delay == 0) {
                HuAudFXPlay(0x257);
                delay = MBRand(15.0f) + 0x1E;
            }
            state -= !(state < 2);
            if (state == 0) {
                HuSprPosSet(
                    grp, 0,
                    (mb4ev_TeresaSprDir[playerIndex].x * 16.0f) +
                        mb4ev_TeresaSprPos[playerIndex].x,
                    (mb4ev_TeresaSprDir[playerIndex].y * 16.0f) +
                        mb4ev_TeresaSprPos[playerIndex].y + (sindf(i * 90) * 2.0f));
            } else if (state == 9) {
                HuSprPosSet(
                    grp, 0,
                    (mb4ev_TeresaSprDir[playerIndex].x * 16.0f) +
                        mb4ev_TeresaSprPos[playerIndex].x + (sindf(angle * 90) * 2.0f),
                    (mb4ev_TeresaSprDir[playerIndex].y * 16.0f) +
                        mb4ev_TeresaSprPos[playerIndex].y);
                HuSprPosSet(
                    playerGrp, 0,
                    mb4ev_TeresaSprPos[playerIndex].x - 8.0f +
                        (sindf(angle * 90) * 2.0f),
                    (mb4ev_TeresaSprDir[playerIndex].y * 16.0f) +
                        mb4ev_TeresaSprPos[playerIndex].y);
                angle++;
            }

            if (GwPlayer[playerIndex].stat & 1) {
                if (state == 0) {
                    goto tryInput;
                } else {
                    if (GwPlayer[playerIndex].cpu_difficulty == 0) {
                        if ((6 - MBRand(3.0f)) >= state) {
                            goto tryInput;
                        }
                    } else if (GwPlayer[playerIndex].cpu_difficulty == 1) {
                        if ((7 - MBRand(3.0f)) >= state) {
                            goto tryInput;
                        }
                    } else if (GwPlayer[playerIndex].cpu_difficulty == 2) {
                        if ((8 - MBRand(3.0f)) >= state) {
                            goto tryInput;
                        }
                    } else if ((9 - MBRand(2.0f)) >= state) {
                        goto tryInput;
                    }
                }
            } else if (D_800C9520_main[GwPlayer[playerIndex].pad] & 0x8000) {
            tryInput:
                if (!hasRareItem) {
                    attempts++;
                    state = 10;
                    if (!playerSpriteVisible) {
                        HuSprAnmSet(playerGrp, 0, 1, 0);
                        HuSprAnmModeSet(playerGrp, 0, 1);
                        playerSpriteVisible = 1;
                        HuSprPosSet(
                            playerGrp, 0, mb4ev_TeresaSprPos[playerIndex].x - 8.0f,
                            (mb4ev_TeresaSprDir[playerIndex].y * 16.0f) +
                                mb4ev_TeresaSprPos[playerIndex].y);
                    }
                }
            }
            if ((state == 0) && (playerSpriteVisible == 1)) {
                HuSprAnmSet(playerGrp, 0, 0, 0);
                HuSprAnmModeSet(playerGrp, 0, 1);
                playerSpriteVisible = 0;
                HuSprPosSet(
                    playerGrp, 0,
                    mb4ev_TeresaSprPos[playerIndex].x -
                        (mb4ev_TeresaSprDir[playerIndex].x * 16.0f) - 8.0f,
                    (mb4ev_TeresaSprDir[playerIndex].y * 16.0f) +
                        mb4ev_TeresaSprPos[playerIndex].y);
            }
            HuPrcVSleep();
        }
    }

    MBPlayerVibrateObjKill(dialog);
    if (!hasRareItem) {
        omAddPrcObj(MB4Ev_MesWinCloseProc, 0x1000, 0, 0);
    }

    if (attempts == 0) {
        for (i = 0x10; i >= 0; i -= 2) {
            HuSprPosSet(grp, 0,
                               (i * mb4ev_TeresaSprDir[playerIndex].x) +
                                   mb4ev_TeresaSprPos[playerIndex].x,
                               (i * mb4ev_TeresaSprDir[playerIndex].y) +
                                   mb4ev_TeresaSprPos[playerIndex].y);
            HuSprAlphaSet(grp, 0, i << 4);
            HuSprAlphaSet(playerGrp, 0, i << 4);
            HuPrcVSleep();
        }
    } else {
        for (i = 0x10; i >= -0x10; i -= 2) {
            HuSprPosSet(grp, 0,
                               (i * mb4ev_TeresaSprDir[playerIndex].x) +
                                   mb4ev_TeresaSprPos[playerIndex].x,
                               (i * mb4ev_TeresaSprDir[playerIndex].y) +
                                   mb4ev_TeresaSprPos[playerIndex].y);
            HuSprPosSet(playerGrp, 0,
                               ((i - 0x10) * mb4ev_TeresaSprDir[playerIndex].x) +
                                   mb4ev_TeresaSprPos[playerIndex].x - 8.0f,
                               (i * mb4ev_TeresaSprDir[playerIndex].y) +
                                   mb4ev_TeresaSprPos[playerIndex].y);
            if (hasRareItem) {
                i -= 2;
            }
            HuPrcVSleep();
        }
        HuSprAnmSet(playerGrp, 0, 0, 0);
        HuSprAnmModeSet(playerGrp, 0, 1);
        for (i = 0x10; i >= 0; i -= 2) {
            HuSprAlphaSet(grp, 0, i << 4);
            HuPrcVSleep();
        }
    }

    HuSprGrpKill(grp);
    HuSprKill(spriteId);
    HuSprGrpKill(playerGrp);
    HuSprKill(playerSpriteId);

    playerSpriteVisible = -2;
    if (!hasRareItem) {
        for (i = 0; i < ARRAY_COUNTU(mb4ev_TeresaCoinByTurn); i++) {
            if ((GwSystem.current_turn >= mb4ev_TeresaCoinByTurn[i][0]) &&
                (GwSystem.current_turn <= mb4ev_TeresaCoinByTurn[i][1])) {
                break;
            }
        }
        playerSpriteVisible = mb4ev_TeresaCoinByTurn[i][2];
        for (i = 0; i < ARRAY_COUNTU(mb4ev_TeresaCoinCutByPress); i++) {
            if ((attempts >= mb4ev_TeresaCoinCutByPress[i][0]) &&
                (attempts <= mb4ev_TeresaCoinCutByPress[i][1])) {
                break;
            }
        }
        playerSpriteVisible -= mb4ev_TeresaCoinCutByPress[i][2];
        if (playerSpriteVisible >= GwPlayer[playerIndex].coin) {
            playerSpriteVisible = -1;
        }
    }
    return playerSpriteVisible;
}

// Process: one coin that moves and spins at Boo while coins are stolen.
void MB4_SparkProc(void) {
    Object *src = HuPrcCurrentGet()->user_data;
    Object *obj = MBModelLinkCreate(mb4ev_TeresaCoinModel);
    f32 angle;

    HuVecCopy3F(&obj->coords, &src->coords);
    HuVecCopyXYZ(&obj->scale, 2.0f, 2.0f, 2.0f);
    obj->velocity.x = src->velocity.x + 10.0f;
    MBModelDispOn(obj);
    angle = MBRand(360.0f);
    while (TRUE) {
        HuPrcVSleep();
        obj->velocity.x += 1.5;
        if (src->velocity.x + 35.0f <= obj->velocity.x) {
            break;
        }
        angle += 40.0f;
        HuMtxRotYF(HmfModelData[obj->omObj1->model[0]].mtx, angle);
    }
    MBModelKill(obj);
    omDelPrcObj(NULL);
}

// Starts one coin effect.
void MB4_SparkCreate(void *target) {
    Process *process = omAddPrcObj(MB4_SparkProc, 0x1000, 0, 0);

    process->user_data = target;
}

// Visit Boo (by the space or the Boo Bell) and steal from another player.
void MB4_BooExec(void) {
    char inserts[4][16];
    u8 choices[8];
    Vec direction;
    s32 rankedPlayers[3];
    Object *model = NULL;
    SpaceData *space;
    Vec *spaceCoords;
    GW_PLAYER *player;
    GW_SYSTEM *sys;
    Process *process;
    void *coinEffect;
    s32 resultAmount;
    s32 selectedByCpu;
    s16 target;
    s32 menuResult;
    s32 playerChoice;
    s32 rank;
    s32 count;
    s32 i;
    s32 j;
    s32 amountDifference;
    s16 spaceId;
    f32 angle;
    f32 scale;
    f32 rate;
    f32 booVelocity;
    Object *boo;
    s32 modelIsLinked;
    s32 estimatedAmount;
    s16 camMasu;
    s16 menu;
    s32 cameraSet;

    resultAmount = 0;
    estimatedAmount = resultAmount;
    MBMasuCurGet();
    sys = &GwSystem;
    player = MBPlayerGet(-1);
    cameraSet = MBDiceNumberKill(sys->current_player_index);
    MBPlayerMotionSet(-1, -1, 2);
    menu = 0;
    spaceId = MBMasuLinkMasuIdGet(player->clink, player->cidx);
    if (spaceId != 0x8D) {
        modelIsLinked = -1;
        camMasu = -1;
        boo = MBModelLinkCreate(mb4_TeresaModelBase);
        MBModelDispOff(boo);
        booVelocity = 30.0f;
        boo->velocity.x = booVelocity;
        space = MBMasuGet(spaceId);
        HuVecCopyXYZ(&boo->coords, space->coords.x, space->coords.y + 10.0f, space->coords.z);
    } else {
        modelIsLinked = 0;
        camMasu = 0x7D;
        space = MBMasuGet(0x7D);
        boo = mb4_TeresaModel[0];
        HuAudFXPlay(0x125);
        model = MBModelCreate(0x33, NULL);
        if (mb4ev_TeresaMirrorByBoard[sys->current_board_index] != 0) {
            Hu3DModelFaceReverse(model->omObj1->model[0]);
        }
        Hu3DModelRemakeStatic(model->omObj1->model[0]);
        MBModelTempAllocFree(model);
        spaceCoords = &space->coords;
        HuVecSubtract(&direction, &MBMasuGet(spaceId)->coords, spaceCoords);
        MBVecNormalize(&direction);
        HuVecCopy3F(&model->rot, &direction);
        model->scale.y = 0.0f;
        HuVecCopy3F(&model->coords, spaceCoords);
        MBMotionSet(model, -1, 1);
        MBModelDispOn(model);
        scale = 1.0f / sindf(50.0f);
        for (angle = 0.0f; angle < 90.0f; angle += 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.99f + 0.01f;
            model->scale.z = sindf(angle) * scale * 0.99f + 0.01f;
            if (mb4ev_TeresaMirrorByBoard[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        for (; angle > 50.0f; angle -= 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.99f + 0.01f;
            model->scale.z = sindf(angle) * scale * 0.99f + 0.01f;
            if (mb4ev_TeresaMirrorByBoard[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        model->scale.y = 1.0f;
        model->scale.x = 1.0f;
        model->scale.z = 1.0f;
        if (mb4ev_TeresaMirrorByBoard[sys->current_board_index] != 0) {
            model->scale.x = -1.0f;
        }
        MBMotionSet(model, -1, 0);
        Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
        while (MBMotionCheck(model) == 0) {
            HuPrcVSleep();
        }
    }
    HuAudFXPlay(0x257);
    MB4Ev_TeresaFadeIn(boo);
    space = MBMasuGet(spaceId);
    spaceId = camMasu;
    if (spaceId != -1) {
        MBDDebugComboKill(boo, &space->coords, 5);
        MBPlayerTurnMasu(-1, 5, spaceId);
        HuPrcSleep(5);
        process = HuPrcCurrentGet();
        HuPrcChildLink(process, MBCameraZoomMotStart(1.6f));
        HuPrcChildWait();
    }

    if (GwPlayer[sys->current_player_index].coin < 5) {
        MBDlgWinExec(7, 0x6201);
        goto finishMenu;
    }

restartMenu:
    for (i = 0; i < 4; i++) {
        if (i != sys->current_player_index &&
            (GwPlayer[i].coin != 0 || GwPlayer[i].star != 0)) {
            break;
        }
    }
    if (i >= 4) {
        MBDlgWinExec(7, 0x6202);
        goto finishMenu;
    }
    for (i = 0; i < 4; i++) {
        if (i != sys->current_player_index && GwPlayer[i].coin != 0) {
            break;
        }
    }
    if (i == 4) {
        inserts[0][0] = 1;
        choices[0] = 0;
    } else {
        inserts[0][0] = 8;
        choices[0] = 1;
    }
    inserts[0][1] = 0;
    for (i = 0; i < 4; i++) {
        if (i != sys->current_player_index && GwPlayer[i].star != 0) {
            break;
        }
    }
    if (i == 4) {
        goto starChoiceUnavailable;
    }
    if (GwPlayer[sys->current_player_index].coin < 50) {
        goto starChoiceUnavailable;
    }
    if (GwPlayer[sys->current_player_index].star < 99) {
        goto starChoiceAvailable;
    }

starChoiceUnavailable: {
    inserts[1][0] = 1;
    choices[1] = 0;
    goto starChoiceDone;
}

starChoiceAvailable: {
    inserts[1][0] = 8;
    choices[1] = 1;
}

starChoiceDone:
    inserts[1][1] = 0;
    choices[3] = 1;
    choices[2] = 1;
    MBDlgWinInsertCreate(7, 0x6200, (s32)inserts[0], (s32)inserts[1], 0, 0, 0);
    menuResult = MB4_BooChoiceExecA(choices);
    menu = menuResult;
    MBDlgWinClose();
    MBDlgWinKill();
    switch ((s16)menuResult) {
        case 0:
        case 1:
            goto selectPlayer;
        case 2:
            goto menuResultTwo;
        case 3:
            goto menuResultThree;
        default:
            goto finishMenu;
    }

selectPlayer:
    i = 0;
    j = 0;
    while (i < 4) {
        if (i == sys->current_player_index) {
            choices[j] = 0;
            inserts[j][0] = 1;
        } else if (menu == 0) {
            if (GwPlayer[i].coin == 0) {
                choices[j] = 0;
                inserts[j][0] = 1;
            } else {
                choices[j] = 1;
                inserts[j][0] = 8;
            }
        } else {
            if (GwPlayer[i].star == 0) {
                choices[j] = 0;
                inserts[j][0] = 1;
            } else {
                choices[j] = 1;
                inserts[j][0] = 8;
            }
        }
        func_800E2260_shared_board(i, &inserts[j][1]);
        i++;
        j++;
    }
    choices[4] = 1;
    choices[5] = 1;
    MBDlgWinInsertCreate(7, 0x5C02, (s32)inserts[0], (s32)inserts[1], (s32)inserts[2], (s32)inserts[3], 0);
    playerChoice = MB4_BooChoiceExecB(choices);
    target = playerChoice;
    MBDlgWinClose();
    selectedByCpu = 0;
    MBDlgWinKill();
    switch ((s16)playerChoice) {
        case -1:
            goto restartMenu;
        case 4:
            goto selectCpuPlayer;
        case 5:
            if (modelIsLinked == -1) {
                MB4_MapScrollCancel();
                D_800CB99C_main = 1;
                omAllPause();
            } else {
                MB4_MapScroll();
            }
            goto selectPlayer;
        default:
            goto playerSelected;
    }

selectCpuPlayer: {
    i = 0;
    count = 0;
    while (i < 4) {
        for (j = 0; j < 4; j++) {
            if (i == BoardPlayerRankCalc(j) && sys->current_player_index != j) {
                rankedPlayers[count++] = j;
            }
        }
        i++;
    }
    rank = MBRand(100.0f);
    for (i = 0; i < 3; i++) {
        if (rank < mb4ev_RankSteps[i]) {
            break;
        }
    }
    if (menu != 0) {
        while (GwPlayer[rankedPlayers[i]].star == 0 || rankedPlayers[i] == sys->current_player_index) {
            i--;
        }
    } else {
        while (i >= 0 &&
               (GwPlayer[rankedPlayers[i]].coin == 0 || rankedPlayers[i] == sys->current_player_index)) {
            i--;
        }
        i = 2;
        while (i >= 0 &&
               (GwPlayer[rankedPlayers[i]].coin == 0 || rankedPlayers[i] == sys->current_player_index)) {
            i--;
        }
    }
    target = rankedPlayers[i];
    selectedByCpu = 1;
}

playerSelected:
    if (menu == 0) {
        MBCoinChangeCreate(sys->current_player_index, -5);
        MBCoinTakeCreate(sys->current_player_index, -5);
    } else {
        MBCoinChangeCreate(sys->current_player_index, -50);
        MBCoinTakeCreate(sys->current_player_index, -50);
    }
    HuPrcSleep(30);
    if (menu == 1) {
        if (selectedByCpu != 0) {
            MBDlgWinExec(7, 0x6206);
        }
    } else {
        for (i = 0; (u32)i < 6; i++) {
            if (GwSystem.current_turn >= mb4ev_TeresaCoinByTurn[i][0] &&
                GwSystem.current_turn <= mb4ev_TeresaCoinByTurn[i][1]) {
                break;
            }
        }
        estimatedAmount = mb4ev_TeresaCoinByTurn[i][2];
        if (selectedByCpu == 0) {
            MBDlgWinExec(7, MBRand(6.0f) + 0x6207);
        } else {
            MBDlgWinExec(7, 0x620D);
        }
    }
    MB4Ev_TeresaFadeOut(boo);
    if (menu == 0) {
        resultAmount = MB4Ev_TeresaSteal(target);
        MB4Ev_TeresaFadeIn(boo);
        if (resultAmount != -2) {
            if (resultAmount == -1) {
                resultAmount = GwPlayer[target].coin;
                sprintf(inserts[0], "%d", resultAmount);
                MBDlgWinInsertCreate(7, 0x6214, (s32)inserts[0], 0, 0, 0, 0);
            } else {
                sprintf(inserts[0], "%d", resultAmount);
                amountDifference = estimatedAmount - resultAmount;
                for (i = 0; i < 4; i++) {
                    if (amountDifference >= mb4ev_CoinDiffSteps[i]) {
                        break;
                    }
                }
                MBDlgWinInsertCreate(7, i + 0x6210, (s32)inserts[0], 0, 0, 0, 0);
            }
            MBDlgWinClose();
            MBDlgWinKill();
        }
        if (resultAmount != -2) {
            mbItemBtnF = 0;
            rate = (f32)resultAmount / 90.0f;
            angle = 0.0f;
            mb4ev_TeresaCoinModel = MBModelCreate(0x19, NULL);
            MBModelTempAllocFree(mb4ev_TeresaCoinModel);
            MBModelDispOff(mb4ev_TeresaCoinModel);
            coinEffect = MBPlayerVibrateObjCreate(target, 3, 5);
            while (resultAmount != 0) {
                angle += rate;
                if (angle >= 1.0f) {
                    angle -= 1.0f;
                    MB4_SparkCreate((s32)boo);
                    MBCoinTakeCreate(sys->current_player_index, 1);
                    MBCoinTakeCreateSound(target, -1, 0);
                    resultAmount--;
                }
                HuPrcVSleep();
            }
            MBPlayerVibrateObjKill(coinEffect);
            HuPrcSleep(20);
            MBModelKill(mb4ev_TeresaCoinModel);
            MBVecForwardSet(&MBPlayerGet(-1)->player_obj->rot);
            MBPlayerMotionSet(-1, 5, 0);
            HuPrcSleep(5);
            CharFXPlayPlayer(0x274, sys->current_player_index);
            HuPrcSleep(45);
            mbItemBtnF = 1;
            goto outcomeDone;
        }
    } else {
        i = MB4Ev_TeresaStarSteal(target);
        MB4Ev_TeresaFadeIn(boo);
        if (i != 0) {
            MBDlgWinExec(7, 0x6205);
            mb4ev_StarGetInBooEventF = 1;
            MB4Ev_StarGetStart(boo);
            mb4ev_StarGetInBooEventF = 0;
            goto outcomeDone;
        } else {
            resultAmount = -2;
        }
    }

outcomeDone:
    if (modelIsLinked == -1) {
        HuPrcSleep(20);
        MBPlayerMotionSet(-1, -1, 2);
    }
    if (resultAmount == -2) {
        HuPrcSleep(30);
        MBDlgWinExec(7, 0x6215);
    }
    goto finishMenu;

menuResultTwo:
    MB4Ev_TeresaFadeOut(boo);
    MBDlgWinExec(7, 0x6203);
    goto finishMenu;

menuResultThree:
    if (modelIsLinked == -1) {
        MB4_MapScrollCancel();
        D_800CB99C_main = 1;
        omAllPause();
    } else {
        MB4_MapScroll();
    }
    goto restartMenu;

finishMenu:
    if (menu != 2) {
        MB4Ev_TeresaFadeOut(boo);
    }
    MBVecForwardSet(&boo->rot);
    if (modelIsLinked == -1) {
        MBModelKill(boo);
    }
    if (camMasu != -1) {
        HuAudFXPlay(0x126);
        MBMotionSet(model, -1, 4);
        Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
        Hu3DMotionTimeSet(
            model->omObj1->model[0], D_800CCF58_main[HmfModelData[model->omObj1->model[0]].unk02].unk02);
        while (MBMotionStartCheck(model) == 0) {
            HuPrcVSleep();
        }
        scale = 1.0f / sindf(50.0f);
        for (angle = 50.0f; angle < 90.0f; angle += 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.2f + 0.8f;
            model->scale.z = sindf(angle) * scale * 0.2f + 0.8f;
            if (mb4ev_TeresaMirrorByBoard[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        for (angle = 90.0f; angle > 0.0f; angle -= 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.2f + 0.8f;
            model->scale.z = sindf(angle) * scale * 0.2f + 0.8f;
            if (mb4ev_TeresaMirrorByBoard[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        model->scale.y = 0.0f;
        model->scale.x = 0.0f;
        model->scale.z = 0.0f;
        MBModelKill(model);
    }
    if (cameraSet != 0) {
        MBDiceNumberDisp(sys->current_player_index);
    }
    if (modelIsLinked != -1) {
        process = HuPrcCurrentGet();
        HuPrcChildLink(process, MBCameraZoomMotStart(1.3f));
        HuPrcChildWait();
    }
    MB4_Empty3();
}

// Close gate 0.
void MB4_Gate0CloseEvent(void) {
    MB4_GateCloseStart(0);
}

// Close gate 1.
void MB4_Gate1CloseEvent(void) {
    MB4_GateCloseStart(1);
}

// Create a light effect that moves, grows and fades.
omObjData *MB4Ev_SparkleCreate(Vec *pos, f32 grow, f32 fade, s16 killWhenDone, Vec *velocity, s32 altColor) {
    Object *model;
    SparkleWork *work;
    omObjData *obj;

    obj = omAddObj(0x1F4, 0, 0, -1, MB4Ev_SparkleMain);
    work = obj->data = HuMemAllocTag(sizeof(SparkleWork), 0x7918);
    work->alpha = 255.0f;
    work->grow = grow;
    work->fade = fade;

    HuVecCopy3F(&work->vel, velocity);
    if (altColor != 0) {
        model = MBModelFileCreate(0x1301F8, 0, 1.0f, 0.0f, 0);
    } else {
        model = MBModelFileCreate(0x1301F7, 0, 1.0f, 0.0f, 0);
    }

    Hu3DModelScaleSet(model->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    model->coords.x = pos->x;
    model->coords.y = pos->y;
    model->coords.z = pos->z;
    Hu3DModelColorChangeInit(model->omObj1->model[0]);
    Hu3DModelTPLvlSet(model->omObj1->model[0], 0xFF);
    work->model = model;
    work->killF = killWhenDone;
    return obj;
}

// Move, grow and fade one light effect, then remove or stop it.
void MB4Ev_SparkleMain(omObjData *object) {
    Object *obj;
    SparkleWork *data;
    f32 value;

    data = object->data;
    obj = data->model;
    HuVecAdd(&obj->coords, &obj->coords, &data->vel);
    value = obj->scale.z + data->grow;
    obj->scale.z = value;
    obj->scale.y = value;
    obj->scale.x = value;
    data->alpha = data->alpha - data->fade;
    if (data->alpha < 0.0f) {
        data->alpha = 0.0f;
        if (data->killF != 0) {
            MBModelKill(data->model);
            omDelObj(object);
            return;
        }
        omSetStatBit(object, 8);
    }
    Hu3DModelTPLvlSet(obj->omObj1->model[0], data->alpha);
}

const VecTbl8 mb4ev_SparkleDir = {
    {
        { 1.0f, 1.0f, 1.0f },
        { 1.0f, 2.0f, 1.0f },
        { 0.0f, 2.0f, 1.0f },
        { -1.0f, 1.0f, 1.0f },
        { -1.0f, -1.0f, 1.0f },
        { 0.0f, -1.0f, 1.0f },
        { -1.0f, 2.0f, 1.0f },
        { 1.0f, -1.0f, 1.0f },
    },
};

// Magic Lamp: takes the player to the star.
void MB4Ev_ItemMajinLamp(void) {
    Vec pos;
    s8 link;
    s8 index;
    GW_PLAYER *player;
    Object *lamp;
    UnkVibrateProcess *vib;
    s32 angle;
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    player = MBPlayerGet(CUR_PLAYER);
    MB4Ev_ItemUseStart();
    lamp = MBModelCreate(0x24, NULL);
    Hu3DModelScaleSet(lamp->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&lamp->coords, &player->player_obj->coords);
    for (lamp->coords.y = 100.0f; lamp->coords.y > 30.0f;) {
        lamp->coords.y -= 1.0f;
        HuPrcVSleep();
    }

    HuAudFXPlay(0x127);
    HuAudSubSeqVolFadeOut(0xB4);
    vib = MBPlayerVibrateObjCreate(CUR_PLAYER, 4, 5);

    angle = 0xB4;
    i = 0;
    while (angle < 0x438) {
        VecTbl8 particleDir = mb4ev_SparkleDir;

        lamp->coords.y = (2.0f * sindf(angle)) + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB4Ev_SparkleCreate(&pos, 0.1f, 2.0f, 1, &particleDir.v[(i / 2) & 7], 0);
        }
        angle += 0x14;
        HuPrcVSleep();
        i++;
    }

    MBPlayerVibrateObjKill(vib);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    MBMasuLinkFind(
        mb4ev_StarMasu[system->star_spawn_indices[system->current_star_spawn]], &link, &index);
    player->clink = link;
    player->cidx = index;
    player->nlink = link;
    player->nidx = index + 1;
    player->blink = link;
    player->bidx = index - 1;
    player->rev &= ~FLAG_REV;
    func_800FC9E0_shared_board();
    HuAudFXPlay(0x128);
    omAllResume();

    while (1) {
        VecTbl8 particleDir2 = mb4ev_SparkleDir;

        lamp->coords.y = (2.0f * sindf(angle)) + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB4Ev_SparkleCreate(&pos, 0.1f, 2.0f, 1, &particleDir2.v[(i / 2) & 7], 0);
        }
        i++;
        HuPrcVSleep();
        angle += 0x14;
        if (angle == 0x500) {
            HuSndMusPause(0);
        }
    }
}

// Runs the star space the Magic Lamp landed on.
void MB4Ev_ItemMajinLampStar(void) {
    s16 ret;

    D_800A12D0_main = 1;
    MBMasuEventCall(mb4ev_StarMasu[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]], 1);
    D_800A12D0_main = 0;
    ret = func_800FF834_shared_board();
    if (ret >= 0) {
        HuPrcSleep(-1);
    }
}

// Warp Block: swaps the player with another one.
void MB4Ev_ItemWarpBlock(void) {
    s32 currentPlayerIndex;
    GW_PLAYER *player;
    s16 playerIndex;
    s16 spaceIndex;
    s16 fxId;
    s16 ret;

    currentPlayerIndex = GwSystem.current_player_index;
    player = MBPlayerGet(CUR_PLAYER);
    MB4Ev_ItemUseStart();
    MBDiceBlockKill(currentPlayerIndex);
    MBPlayerVibrate(CUR_PLAYER, 3);
    GWBoardFlagSet(0x11);
    MBDiceBlockCreate(currentPlayerIndex);
    playerIndex = func_800EF0D8_shared_board(1);
    omAllResume();
    MBHelpBoardKill();
    HuPrcSleep(5);
    HuPrcSleep(25);
    MBPlayerMotionSet(currentPlayerIndex, 2, 0);
    MBModelJumpSet(GwPlayer[currentPlayerIndex].player_obj, 2.0f, -0.3f);
    HuPrcSleep(5);
    MBDiceBlockHit(currentPlayerIndex);
    MBPlayerMotionShiftSet(currentPlayerIndex, CUR_PLAYER, 0, 10, 2);
    HuPrcSleep(20);
    MBItemWarpBlockSwapInit();
    MBItemWarpBlockSwapPlayerSet(playerIndex);
    MBItemWarpBlockSwapCreate();
    GWBoardFlagClear(0x11);
    fxId = MBDiceBlockCreate(currentPlayerIndex);
    HuAudFXStop(fxId);
    MBDiceBlockHide(currentPlayerIndex);
    MBStatusShrink(CUR_PLAYER);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(CUR_PLAYER);
    MBDiceValSet(currentPlayerIndex, CUR_PLAYER);
    spaceIndex = MBMasuLinkMasuIdGet(player->clink, player->cidx);
    MBMasuCurSet(spaceIndex);
    MBMasuEventCall(spaceIndex, 1);
    ret = func_800FF834_shared_board();
    if (ret >= 0) {
        HuPrcSleep(CUR_PLAYER);
    }
    MBDiceSoundStart(currentPlayerIndex);
}

// Process: slides an item sprite and icon from one point to another.
void MB4Ev_ItemMove(void) {
    Process *process = HuPrcCurrentGet();
    WarpBlockSwapWork *work = process->user_data;
    f32 deltaX;
    f32 deltaY;
    f32 spriteX;
    f32 spriteY;
    s32 i;

    deltaX = (f32)(work->endX - work->startX) / (f32)work->duration;
    deltaY = (f32)(work->endY - work->startY) / (f32)work->duration;
    MBStatusItemSprPosGet(GwSystem.current_player_index, MBItemSelNoGet(), &spriteX, &spriteY);

    for (i = 1; i <= work->duration; i++) {
        if (work->spriteGroup != -1) {
            HuSprPosSet(work->spriteGroup, 0,
                               work->startX + (deltaX * i), work->startY + (deltaY * i));
        }

        MBStatusItemPosSet(GwSystem.current_player_index, MBItemSelNoGet(),
                           spriteX + (deltaX * i), spriteY + (deltaY * i));
        HuPrcVSleep();
    }

    if (work->spriteGroup != -1) {
        HuSprPosSet(work->spriteGroup, 0, work->endX, work->endY);
    }

    MBStatusItemPosSet(GwSystem.current_player_index, MBItemSelNoGet(),
                       work->endX + spriteX - work->startX,
                       work->endY + spriteY - work->startY);
    omDelPrcObj(NULL);
}

// Starts sliding an item picture from one point to another. A duration of -1 means 25 frames.
Process *MB4Ev_ItemMoveCreate(s32 spriteGroup, s16 startX, s16 startY, s16 endX, s16 endY, s16 duration) {
    Process *process;
    WarpBlockSwapWork *work;

    process = omAddPrcObj(MB4Ev_ItemMove, 0x4002, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = work;
    work->startX = startX;
    work->startY = startY;
    work->endX = endX;
    work->endY = endY;
    if (duration == -1) {
        duration = 25;
    }
    work->duration = duration;
    work->spriteGroup = spriteGroup;
    return process;
}

// Mushroom items: the item moves to the player and is used.
void MB4Ev_ItemKinoko(void) {
    GW_SYSTEM *system = &GwSystem;
    Process *process;
    f32 position[2];
    s32 i;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MB4Ev_ItemMoveCreate(
                                mbItemCursorGrpId, position[0], position[1],
                                mb4ev_ItemUsePos[system->current_player_index].x,
                                mb4ev_ItemUsePos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    HuSprAnmSet(mbItemCursorGrpId, 0, 0, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);

    for (i = 1; i < 10; i++) {
        MBStatusItemTPLvlSet(system->current_player_index,
                             MBItemSelNoGet(), 255 - (i * 25));
        MBStatusItemOfsApply(system->current_player_index,
                             MBItemSelNoGet(), 0, 2.0f);
        HuPrcVSleep();
    }

    MBStatusItemTPLvlSet(system->current_player_index,
                         MBItemSelNoGet(), 0);
    MBPlayerMotionSet(-1, 5, 0);
    CharFXPlayPlayer(0x274, system->current_player_index);
    HuPrcSleep(50);
    MBPlayerMotionSet(-1, -1, 2);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Moves the chosen item off the list and fades it out.
void MB4Ev_ItemUseStart(void) {
    GW_SYSTEM *system = &GwSystem;
    f32 position[2];
    s32 i;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    MB4Ev_ItemMoveCreate(
        mbItemCursorGrpId, position[0], position[1],
        mb4ev_ItemStartPos[system->current_player_index].x,
        mb4ev_ItemStartPos[system->current_player_index].y, -1);
    HuPrcSleep(20);

    for (i = 1; i < 10; i++) {
        MBStatusItemTPLvlSet(system->current_player_index,
                             MBItemSelNoGet(), 255 - (i * 25));
        HuSprAlphaSet(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    MBStatusItemTPLvlSet(system->current_player_index,
                         MBItemSelNoGet(), 0);
    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
    HuPrcSleep(2);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Moves the item sprite to its slot in the status panel.
void MB4Ev_ItemToStatus(void) {
    f32 position[2];
    s32 targetX;
    s32 targetY;
    Process *process;
    s32 i;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusItemSprPosGet(GwSystem.current_player_index,
                               MBItemSelNoGet(), &position[0], &position[1]);
    MBStatusItemPosGet(-1, MBItemSelNoGet(), &targetX, &targetY);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB4Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                     targetX, targetY, -1));
    HuPrcChildWait();

    for (i = 1; i < 10; i++) {
        HuSprAlphaSet(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// The item moves to the middle, rocks and fades.
void MB4Ev_ItemShake(void) {
    GW_SYSTEM *system = &GwSystem;
    f32 position[2];
    Process *process;
    s32 i;
    s32 j;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB4Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                     mb4ev_ItemUsePos[system->current_player_index].x,
                                     mb4ev_ItemUsePos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    HuSprAnmSet(mbItemCursorGrpId, 0, 0, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);

    for (i = 1; i < 10; i++) {
        HuSprAlphaSet(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
    if ((GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] == 0xB) ||
        (GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] == 8)) {
        HuAudFXPlay(0x141);
    }

    for (i = 0; i <= 1080; i += 30) {
        MBStatusItemRotSet(system->current_player_index,
                           MBItemSelNoGet(), sindf(i) * 30.0f);
        HuPrcVSleep();
    }

    for (j = 1; j < 10; j++) {
        MBStatusItemTPLvlSet(system->current_player_index,
                             MBItemSelNoGet(), 255 - (j * 25));
        MBStatusItemRotSet(system->current_player_index,
                           MBItemSelNoGet(), sindf(i) * 30.0f);
        HuPrcVSleep();
        i += 30;
    }

    MBStatusItemTPLvlSet(system->current_player_index,
                         MBItemSelNoGet(), 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Moves a phone item to the middle.
void MB4Ev_ItemPhoneMove(void) {
    GW_SYSTEM *system = &GwSystem;
    f32 position[2];
    Process *process;
    s32 i;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB4Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                     mb4ev_ItemUsePos[system->current_player_index].x,
                                     mb4ev_ItemUsePos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    HuSprAnmSet(mbItemCursorGrpId, 0, 0, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);

    for (i = 1; i < 10; i++) {
        HuSprAlphaSet(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Moves one item icon to a point, optionally fading it in or out.
void MB4Ev_ItemSlotMove(s32 playerNo, s32 slot, s32 duration, f32 *target, s32 mode) {
    f32 position[2];
    f32 stepX;
    f32 stepY;
    f32 scale;
    s32 i;

    if (mode == 2) {
        HuAudFXPlay(0x145);
    }

    MBStatusItemSprPosGet(playerNo, slot, &position[0], &position[1]);
    stepX = (target[0] - position[0]) / duration;
    stepY = (target[1] - position[1]) / duration;

    for (i = 2; duration != 0; duration--, i++) {
        position[0] += stepX;
        position[1] += stepY;
        MBStatusItemPosSet(playerNo, slot, position[0], position[1]);

        if ((mode == 1) && (i < 11)) {
            MBStatusItemTPLvlSet(playerNo, slot, i * 25);
            scale = i * 0.07f;
            MBStatusItemScaleSet(playerNo, slot, scale + 0.3f,
                                 (f32)((f64)scale + mb4ev_ItemScaleOfs));
        }
        HuPrcVSleep();
    }

    MBStatusItemPosSet(playerNo, slot, target[0], target[1]);

    if (mode == 0) {
        for (i = 1; i < 10; i++) {
            MBStatusItemTPLvlSet(playerNo, slot, 255 - (i * 25));
            MBStatusItemScaleSet(playerNo, slot, 1.0f - (i * 0.1f), 1.0f - (i * 0.1f));
            HuPrcVSleep();
        }
        MBStatusItemTPLvlSet(playerNo, slot, 0);
    }
}

const f64 mb4ev_ItemScaleOfs = 0.3;

// Puts the Bowser Suit on.
void MB4Ev_KSuitStart(void) {
    GW_PLAYER *player;
    Object *model;
    f32 scale;
    f32 angle;

    player = MBPlayerGet(-1);
    MBKSuitCreate();
    MBModelDispOff(D_801011FC_shared_board);
    D_801011FC_shared_board->omObj1->scale.x = 0.0f;
    D_801011FC_shared_board->omObj1->scale.y = 0.0f;
    D_801011FC_shared_board->omObj1->scale.z = 0.0f;
    MBPlayerVibrate(-1, 3);
    HuAudFXPlay(0x143);

    model = MBModelCreate(0x22, NULL);
    Hu3DModelAttrChange(model->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(model->omObj1->model[0], 0x1800);
    Hu3DModelRemakeStatic(model->omObj1->model[0]);
    HuVecCopy3F(&model->coords, &player->player_obj->coords);

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale = (f32)((f64)scale + 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelDispOff(player->player_obj);
    MBModelDispOn(D_801011FC_shared_board);

    for (; scale >= 1.0f; scale = (f32)((f64)scale - 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelKill(model);
    HuPrcSleep(20);
    CharFXPlayPlayer(0x274, GwSystem.current_player_index);
    MBKSuitMotionSet(5, 2);
    HuPrcSleep(40);
    MBKSuitMotionSet(-1, 2);
    MBDlgResultWinExec(0x3A14);
}

// Takes the Bowser Suit off.
void MB4Ev_KSuitEnd(void) {
    Vec direction;
    GW_PLAYER *player;
    Object *model;
    f32 scale;
    f32 angle;

    player = MBPlayerGet(-1);
    MBKSuitMotionSet(-1, 2);
    MBVecForwardSet(&direction);
    MBVecTurnCreate(&player->player_obj->rot, &direction, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    HuAudFXPlay(0x143);

    model = MBModelCreate(0x22, NULL);
    Hu3DModelAttrChange(model->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(model->omObj1->model[0], 0x1800);
    Hu3DModelRemakeStatic(model->omObj1->model[0]);
    HuVecCopy3F(&model->coords, &player->player_obj->coords);

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale = (f32)((f64)scale + 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelDispOn(player->player_obj);
    MBKSuitKill();

    for (; scale >= 1.0f; scale = (f32)((f64)scale - 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelKill(model);
}

// Process: one signal mark flying out of the phone.
void MB4Ev_ItemPhoneWave(void) {
    s32 item = (s32)HuPrcCurrentGet()->user_data;
    void *vibrate = MBPlayerVibrateObjCreate(-1, 1, 5);
    s32 group = (s16)HuSprGrpCreate(1, 0);
    s32 alpha;
    f32 angle;
    f32 x;
    f32 y;

    HuSprResSet(group, 0, mb4ev_PhoneWaveSprId, 0);
    HuSprPriSet(group, 0, 0x4780);
    HuSprAttrSet(group, 0, 0x1000);
    MBStatusItemSprPosGet(GwSystem.current_player_index, MBItemSelNoGet(), &x, &y);
    x += 20.0f;
    y -= 20.0f;
    HuSprPosSet(group, 0, x, y);
    HuSprColorSet(group, 0, 0xFF, 0xFF, 0);
    alpha = 255;
    angle = mb4ev_PhoneWaveAngle[item];
    do {
        x += cosdf(angle) * 5.0f;
        y -= sindf(angle) * 5.0f;
        HuSprPosSet(group, 0, x, y);
        HuSprAlphaSet(group, 0, alpha);
        HuPrcVSleep();
        alpha -= 20;
    } while (alpha >= 0);
    HuSprAlphaSet(group, 0, 0);
    MBPlayerVibrateObjKill(vibrate);
    HuSprGrpKill(group);
    omDelPrcObj(NULL);
}

// Shop phone: choose a shop and buy from here.
void MB4Ev_ItemShopPhone(void) {
    GW_SYSTEM *system = &GwSystem;
    void *data;
    s32 choice;
    s32 i;
    Process *proc;
    s32 sfx;

    data = DataRead(0x1301B8);
    mb4ev_PhoneSprId = HuSprResRead(data);
    DataClose(data);
    MB4Ev_ItemPhoneMove();
retry:
    MBDlgWinInsertCreate(-1, 0x3A01, 0, 0, 0, 0, 0);
    choice = MB4Ev_ChoiceGet((s32)mb4ev_ShopPhoneComTree, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    if (choice < 2) {
        if (choice >= 0) {
            GwSystem.forceShopHost = choice + 1;
            goto chosen;
        }
    }
    {
        proc = omAddPrcObj(MB4Ev_ItemHideLoop, 0, 0, 0);
        omPrcSetStatBit(proc, 0x80);
        MB4_MapScrollCancel();
        D_800CB99C_main = 1;
        omAllPause();
        omDelPrcObj(proc);
        MBHelpBoardKill();
        goto retry;
    }
chosen:
    HuPrcSleep(30);
    HuAudFXPlay(0x147);
    for (i = 0; i < 5; i++) {
        proc = omAddPrcObj(MB4Ev_ItemPhoneWave, 0x4002, 0, 0);
        proc->user_data = (void *)i;
        HuPrcChildLink(HuPrcCurrentGet(), proc);
        HuPrcSleep(3);
    }
    HuPrcChildWait();
    HuPrcSleep(20);
    for (i = 0; i < 5; i++) {
        proc = omAddPrcObj(MB4Ev_ItemPhoneWave, 0x4002, 0, 0);
        proc->user_data = (void *)i;
        HuPrcChildLink(HuPrcCurrentGet(), proc);
        HuPrcSleep(3);
    }
    HuPrcChildWait();
    HuPrcSleep(20);
    GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0);
    HuSprKill(mb4ev_PhoneWaveSprId);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
    sfx = 0x2A0;
    if (choice == 0) {
        sfx = 0x29A;
        if (GwPlayer[system->current_player_index].coin >= 5) {
            sfx = 0x298;
            if (system->current_turn == system->total_turns) {
                goto last_turn;
            }
        }
    }
    HuAudFXPlay(sfx);
    goto done;
last_turn:
    HuAudFXPlay(0x29A);
done:
    MB4_ShopExec();
    GwSystem.forceShopHost = 0;
}

// Bowser Phone: send Bowser to a chosen player.
void MB4Ev_ItemKoopaPhone(void) {
    GW_SYSTEM *loc;
    void *data;
    s32 choice;
    Process *process;
    s32 one;

    loc = &GwSystem;
    data = DataRead(0x001301B8);
    mb4ev_PhoneSprId = HuSprResRead(data);
    DataClose(data);
    MB4Ev_ItemPhoneMove();

    {
        s32 i;

        HuPrcSleep(30);
        HuAudFXPlay(0x147);
        for (i = 0; i < 5; i++) {
            process = omAddPrcObj(MB4Ev_ItemPhoneWave, 0x4002, 0, 0);
            process->user_data = (void *)i;
            HuPrcChildLink(HuPrcCurrentGet(), process);
            HuPrcSleep(3);
        }
        HuPrcChildWait();
        HuPrcSleep(20);

        for (i = 0; i < 5; i++) {
            process = omAddPrcObj(MB4Ev_ItemPhoneWave, 0x4002, 0, 0);
            process->user_data = (void *)i;
            HuPrcChildLink(HuPrcCurrentGet(), process);
            HuPrcSleep(3);
        }
        HuPrcChildWait();
        HuPrcSleep(20);
    }

    HuAudFXPlay(0x29F);
retry:
    MBDlgWinInsertCreate(4, 0x3A0A,
                         mbCharNameMesTbl[GwPlayer[0].chr],
                         mbCharNameMesTbl[GwPlayer[1].chr],
                         mbCharNameMesTbl[GwPlayer[2].chr],
                         mbCharNameMesTbl[GwPlayer[3].chr], 0);
    if (GwPlayer[loc->current_player_index].coin != 0) {
        choice = MB4Ev_ChoiceGet(1, 0);
    } else {
        choice = MB4Ev_ChoiceGet(2, loc->current_player_index);
    }
    MBDlgWinClose();
    MBDlgWinKill();

    switch (choice) {
        case 4:
            choice = func_800EF0D8_shared_board(0);
            MBDlgWinInsertCreate(4, 0x3A0C, 0, 0, 0, 0, 0);
            break;
        case 5:
            process = omAddPrcObj(MB4Ev_ItemHideLoop, 0, 0, 0);
            omPrcSetStatBit(process, 0x80);
            MB4_MapScrollCancel();
            one = 1;
            D_800CB99C_main = one;
            omAllPause();
            omDelPrcObj(process);
            MBHelpBoardKill();
            goto retry;
        default:
            MBDlgWinInsertCreate(4, 0x3A0B,
                                 (s32)((char **)0x801014A0)[GwPlayer[choice].chr],
                                 0, 0, 0, 0);
            break;
    }
    MBDlgWinClose();
    MBDlgWinKill();

    HuAudFXPlay(0x29C);
    GwPlayer[loc->current_player_index].itemNo[MBItemSelNoGet()] = -1;
    MBItemRemoveEmpty(loc->current_player_index);
    MBStatusItemTPLvlSet(loc->current_player_index,
                         MBItemSelNoGet(), 0);
    HuSprKill(mb4ev_PhoneSprId);

    if (MBDiceTypeGet(loc->current_player_index) == 3) {
        GWBoardFlagSet(0x17);
    } else {
        GWBoardFlagClear(0x17);
    }
    GwSystem.playerIndexVisitingBowser = choice;
    func_800FCA4C_shared_board();
    MBExitOvlDataSet(0x50, 0, 3, 1);
    MBHelpBoardKill();
    func_800FF7F0_shared_board(2);
    omAllResume();
    HuPrcSleep(-1);
}

// Lucky Lamp: move the star to another space.
void MB4Ev_ItemStarYoke(void) {
    s32 i;
    s32 j;
    s32 wipeStarted;
    GW_SYSTEM *system = &GwSystem;
    Object *lamp;
    Object *starModel;
    Object *targetStar;
    Process *process;
    Process *dialogProcess;
    Vec direction;
    Vec pos;
    Vec destination;
    s32 angle;
    s32 alpha;
    f32 speed;
    f32 rotation;
    void *dialog;

    {
        GW_PLAYER *player;

        player = MBPlayerGet(-1);
        lamp = MBModelCreate(0x3C, NULL);
        MBMotionSet(lamp, -1, 1);
        Hu3DModelScaleSet(lamp->omObj1->model[0], 0.0f, 0.0f, 0.0f);
        HuVecCopy3F(&lamp->coords, &player->player_obj->coords);
        lamp->velocity.x = 30.0f;
        lamp->flags |= 1;
        HuVecCopyXYZ(&lamp->scale, 0.0f, 0.0f, 0.0f);
        MBModelDispOff(lamp);
        MB4Ev_ItemUseStart();

        {
            s32 itemSlot = MBItemFind(-1, 9);

            GwPlayer[system->current_player_index].itemNo[itemSlot] = -1;
        }
        MBItemRemoveEmpty(system->current_player_index);

        starModel = MBModelCreate(0x3D, NULL);
        Hu3DModelColorChangeInit(starModel->omObj1->model[0]);
        Hu3DModelTPLvlSet(starModel->omObj1->model[0], 0xFF);
        Hu3DModelScaleSet(starModel->omObj1->model[0], 0.0f, 0.0f, 0.0f);
        HuVecCopy3F(&starModel->coords, &player->player_obj->coords);
        starModel->coords.y = 100.0f;
        while (starModel->coords.y > 30.0f) {
            starModel->coords.y -= 1.0f;
            HuPrcVSleep();
        }
    }

    HuAudFXPlay(0x127);
    HuSndMusFadeOut(D_800CDBC8_main, 0xB4);
    dialog = MBPlayerVibrateObjCreate(-1, 3, 5);

    for (angle = 180, i = 0; angle < 1080; angle += 20, i++) {
        VecTbl8 velocities = mb4ev_SparkleDir;

        starModel->coords.y = sindf((f32)angle) * 2.0f + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, starModel->coords.x, starModel->coords.y, starModel->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB4Ev_SparkleCreate(&pos, 0.1f, 2.0f, 1,
                              &velocities.v[(i / 2) & 7], 1);
        }
        HuPrcVSleep();
    }

    alpha = 0xFF;
    speed = 0.0f;
    while (1) {
        VecTbl8 velocities2 = mb4ev_SparkleDir;

        starModel->coords.y = sindf((f32)angle) * 2.0f + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, starModel->coords.x, starModel->coords.y, starModel->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB4Ev_SparkleCreate(&pos, 0.1f, 2.0f, 1,
                              &velocities2.v[(i / 2) & 7], 1);
        }

        if (alpha > 0) {
            Hu3DModelTPLvlSet(starModel->omObj1->model[0], alpha & 0xFF);
            alpha -= 12;
        } else {
            MBModelDispOff(starModel);
            MBModelDispFlagOn(lamp);
            speed += 0.1f;
            lamp->scale.z = speed;
            lamp->scale.y = speed;
            lamp->scale.x = speed;
            if (speed > 1.0f) {
                HuAudSeqPlay(0x3D);
                break;
            }
        }
        i++;
        HuPrcVSleep();
    }

    lamp->scale.x = lamp->scale.y = lamp->scale.z = 1.0f;
    dialogProcess = MBModelFloatCreate(lamp, 3.0f, 2.0f);
    MBPlayerVibrateObjKill(dialog);
    HuPrcSleep(30);
    MBDlgWinExec(0x3C, 0x3A2F);
    omDelPrcObj(dialogProcess);

    i = 1;
    lamp->coords.y -= lamp->velocity.x;
    HuVecSubtract(&direction, &gCameraList->pos, &lamp->coords);
    MBVecNormalize(&direction);
    lamp->coords.y += lamp->velocity.x;

    while (lamp->velocity.x < 1800.0f) {
        lamp->coords.x += direction.x * 40.2f;
        lamp->velocity.x += direction.y * 40.0f;
        lamp->coords.z += direction.z * 40.2f;
        if ((lamp->velocity.x > 300.0f) && (i != 0)) {
            i = 0;
            WipeColorSet(0xFF, 0xFF, 0xFF);
            WipeCreateOut(0xB, 0x32);
            HuAudFXPlay(0x128);
        }
        HuPrcVSleep();
    }

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    {
        SpaceData *space;
        SpaceData *nextSpace;

        space = MBMasuGet(mb4ev_StarMasu[system->star_spawn_indices[system->current_star_spawn]]);
        nextSpace = MBMasuGet(mb4ev_StarGuideMasu[system->star_spawn_indices[system->current_star_spawn]]);
        HuVecCopy3F(&destination, &space->coords);
        MBCameraPos3DSet(&destination);
        MBCameraFocusModeSet(4);
        MBCameraFocusVecSet(&destination);
        lamp->flags &= ~1;
        HuVecCopy3F(&lamp->coords, &space->coords);
        HuVecSubtract(&direction, &nextSpace->coords, &space->coords);
        MBVecNormalize(&direction);
        lamp->coords.x -= direction.x * 20.0f;
        lamp->coords.z -= direction.z * 20.0f;
    }

    HuAudFXPlay(0x129);
    WipeCreateIn(0xB, 0x32);
    lamp->velocity.x = 100.0f;
    while (lamp->velocity.x > 30.0f) {
        HuPrcVSleep();
        lamp->velocity.x -= 3.0f;
    }

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MBVecTurnCreate(&lamp->rot,
                                              &direction,
                                              &lamp->rot, 0x10));
    i = 0;
    HuPrcChildWait();
    dialogProcess = MBModelFloatCreate(lamp, 3.0f, 2.0f);
    MBDlgWinExec(0x3C, 0x3A30);
    HuAudFXPlay(0x12C);
    MBMotionSet(lamp, -1, 0);
    HuPrcSleep(20);

    wipeStarted = 1;
    for (j = 0; j < 8; j++) {
        if (mb4_MillenniumStarEffProc[j] != NULL) {
            omDelPrcObj(mb4_MillenniumStarEffProc[j]);
            mb4_MillenniumStarEffProc[j] = NULL;
        }
    }

    targetStar = mb4_MillenniumStarModel[system->star_spawn_indices[system->current_star_spawn]];
    HuAudSeqFadeOut(0x5A);
    rotation = 0.0f;
    while (targetStar->velocity.x < 400.0f) {
        targetStar->velocity.x += 3.0f;
        targetStar->coords.x += direction.x * 3.0f;
        targetStar->coords.z += direction.z * 3.0f;
        targetStar->rot.x = -sindf(rotation);
        targetStar->rot.z = cosdf(rotation);
        rotation += 45.0f;
        if (rotation > 360.0f) {
            rotation -= 360.0f;
        }
        if ((targetStar->velocity.x > 50.0f) && (wipeStarted != 0)) {
            if (MBDiceTypeGet(system->current_player_index) == 3) {
                GWBoardFlagSet(0x17);
            } else {
                GWBoardFlagClear(0x17);
            }
            wipeStarted = 0;
            WipeColorSet(0, 0, 0);
            omDelPrcObj(dialogProcess);
            func_800EDA58_shared_board();
            MBHelpBoardKill();
            func_800FF7F0_shared_board(2);
            func_800FCA14_shared_board();
            omAllResume();
        }
        HuPrcVSleep();
    }
    HuPrcSleep(-1);
}

// Skeleton Key thrown away from the item menu: may be kept or dropped.
void MB4Ev_ItemKeyManUse(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 player;
    Process *process;
    s32 group;
    void *sprite;
    s32 spriteCount;
    s32 i;
    f32 position[2];
    s32 result;

    player = GwSystem.current_player_index;
    group = HuSprGrpCreate(1, 0);
    sprite = DataRead(D_8010197C_shared_board[1]);
    spriteCount = HuSprResRead(sprite);
    DataClose(sprite);
    HuSprResSet(group, 0, spriteCount, 0);
    HuSprPriSet(group, 0, 0x4780);
    HuSprAttrSet(group, 0, 0x9000);
    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB4Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                     mb4ev_ItemUsePos[system->current_player_index].x,
                                     mb4ev_ItemUsePos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    HuSprAnmSet(mbItemCursorGrpId, 0, 0, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    for (i = 1; i < 10; i++) {
        HuSprAlphaSet(mbItemCursorGrpId, 0, 255 - i * 25);
        HuPrcVSleep();
    }
    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
    GwPlayer[player].itemNo[MBItemSelNoGet()] = -1;
    MBStatusItemTPLvlSet(player, MBItemSelNoGet(), 0);
    MBStatusItemSprPosGet(player, MBItemSelNoGet(), &position[0], &position[1]);
    HuSprPosSet(group, 0, position[0], position[1]);
    HuSprAttrReset(group, 0, 0x8000);
    MBItemRemoveEmpty(player);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
retry:
    MBDlgWinInsertCreate(0x38, 0x4100, 0, 0, 0, 0, 0);
    result = MB4Ev_ChoiceGet((s32)&mb4ev_KeyDropComTree, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    switch (result) {
        case 0:
            MBDlgWinInsertCreate(0x38, 0x4101, 0, 0, 0, 0, 0);
            break;
        case 1:
            MBDlgWinInsertCreate(0x38, 0x4102, 0, 0, 0, 0, 0);
            HuSprAttrSet(group, 0, 0x8000);
            GwPlayer[player].itemNo[MBItemFindEmpty(player)] = 1;
            MBItemRemoveEmpty(player);
            GwSystem.cur_player_used_item &= ~1;
            break;
        default:
            HuSprAttrSet(group, 0, 0x8000);
            MB4_MapScrollCancel();
            D_800CB99C_main = 1;
            omAllPause();
            HuSprAttrReset(group, 0, 0x8000);
            goto retry;
    }
    MBDlgWinClose();
    MBDlgWinKill();
    if (result == 0) {
        HuPrcSleep(10);
        for (i = 1; i < 0x40; i++) {
            HuSprAlphaSet(group, 0, (u16)(255.0f - (f32)i * 3.984f));
            HuPrcVSleep();
        }
        HuSprAlphaSet(group, 0, 0);
    }
    HuSprGrpKill(group);
    HuSprKill(spriteCount);
}

// Process: one puff of spray.
void MB4Ev_BooRepellentPuff(void) {
    s32 playerIndex;
    s32 group;
    s16 setupGroup;
    s32 xPos;
    s16 fadeGroup;
    s32 yPos;
    f32 scale;
    s32 alpha;

    playerIndex = (s32)HuPrcCurrentGet()->user_data;
    group = HuSprGrpCreate(1, 0);
    setupGroup = group;
    HuSprResSet(setupGroup, 0, mb4ev_BooRepellentPuffSpr, 0);
    HuSprPriSet(setupGroup, 0, 9);
    HuSprAttrSet(setupGroup, 0, 0x1000);
    MBStatusItemPosGet(mb4ev_BooRepellentPlayer, 0, &xPos, &yPos);

    xPos = (s32)((mb4ev_TeresaSprDir[mb4ev_BooRepellentPlayer].x * 16.0f) +
                 mb4ev_TeresaSprPos[mb4ev_BooRepellentPlayer].x);
    yPos = (s32)((mb4ev_TeresaSprDir[mb4ev_BooRepellentPlayer].y * 16.0f) +
                 mb4ev_TeresaSprPos[mb4ev_BooRepellentPlayer].y);
    HuSprPosSet(
        setupGroup, 0, (f32)xPos + mb4ev_BooRepellentPuffOfs[playerIndex].x,
        (f32)yPos + mb4ev_BooRepellentPuffOfs[playerIndex].y);
    HuSprColorSet(group, 0, 0xFF, 0xFF, 0xFF);
    HuSprAlphaSet(group, 0, 0xFF);

    scale = 0.0f;
    alpha = 0xFF;
    while (alpha >= 0) {
        HuSprScaleSet(group, 0, scale, scale);
        HuSprAlphaSet(group, 0, alpha);
        HuPrcVSleep();
        alpha -= 10;
        scale += 0.1f;
    }

    HuSprAlphaSet(group, 0, 0);
    HuSprGrpKill(group);
    omDelPrcObj(NULL);
}

// Use up the player's Boo Repellent and show Boo being driven off.
void MB4Ev_BooRepellent(void) {
    Process *proc;
    void *file;
    s32 grpId;
    s32 charmSpr;
    s32 booSpr;
    s32 sfx;
    s32 x;
    s32 startX;
    s32 playerNo;
    s32 y;
    s32 i;
    s32 j;
    s32 alpha;

    playerNo = (s32)HuPrcCurrentGet()->user_data;

    file = DataRead(0x21002C);
    booSpr = HuSprResRead(file);
    DataClose(file);
    file = DataRead(0x1301BA);
    charmSpr = HuSprResRead(file);
    DataClose(file);
    file = DataRead(0x1301B9);
    mb4ev_BooRepellentPuffSpr = HuSprResRead(file);
    DataClose(file);

    grpId = HuSprGrpCreate(2, 2);
    HuSprAnmModeSet(grpId, 0, 1);
    HuSprResSet(grpId, 0, booSpr, 0xC);
    HuSprPriSet(grpId, 0, 9);
    HuSprAttrSet(grpId, 0, 0x1000);
    HuSprParentSet(grpId, 0, -1);
    HuSprResSet(grpId, 1, charmSpr, 0);
    HuSprPriSet(grpId, 1, 9);
    HuSprAttrSet(grpId, 1, 0x9000);
    HuSprColorSet(grpId, 1, 0xFF, 0xFF, 0xFF);
    HuSprAlphaSet(grpId, 1, 0xFF);
    HuSprScaleSet(grpId, 1, 2.0f, 2.0f);
    HuSprParentSet(grpId, 1, 0);

    if (playerNo & 1) {
        x = 0xC8;
        HuSprAttrSet(grpId, 0, 1);
        HuSprAttrSet(grpId, 1, 1);
        HuSprPosSet(grpId, 1, 0x14, -5);
    } else {
        x = 0x78;
        HuSprPosSet(grpId, 1, -0x14, -5);
    }

    if (playerNo < 2) {
        y = -0x20;
    } else {
        y = 0x110;
    }

    HuPrcSleep(0x14);
    GwPlayer[playerNo].itemNo[MBItemFind(playerNo, ITEM_BOO_REPELLENT)] = ITEM_NONE;
    MBItemRemoveEmpty(playerNo);
    MBStatusItemIconSprReinit(playerNo);

    // TODO: this sure is some cod...
    while (1) {
        if (playerNo < 2) {
            y += 5;
            if (y > 50) {
                break;
            }
        } else {
            y -= 5;
            if (y < 210) {
                break;
            }
        }
    loop:
        HuSprPosSet(grpId, 0, x, y);
        HuPrcVSleep();

        if (playerNo < 2) {
            y += 5;
            if (y < 51) {
                goto loop;
            }
            break;
        }
    }

    HuPrcSleep(0xA);
    HuSprAttrReset(grpId, 1, 0x8000);
    sfx = HuAudFXPlay(0x14C);
    mb4ev_BooRepellentPlayer = playerNo;

    for (j = 0; j < 4; j++) {
        for (i = 0; i < 6; i++) {
            proc = omAddPrcObj(MB4Ev_BooRepellentPuff, 0x4002, 0, 0);
            proc->user_data = (void *)i;
            HuPrcSleep(2);
        }
        HuPrcSleep(5);
    }

    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWait();
    HuAudFXStop(sfx);
    HuSprAlphaSet(grpId, 1, 0);

    for (alpha = 0xFF; alpha >= 0; alpha -= 30) {
        HuSprAlphaSet(grpId, 0, alpha);
        HuPrcVSleep();
    }

    HuSprAlphaSet(grpId, 0, 0);
    HuSprGrpKill(grpId);
    HuSprKill(mb4ev_BooRepellentPuffSpr);
    HuSprKill(charmSpr);
    HuSprKill(booSpr);
    omDelPrcObj(NULL);
}

// Fades out an item that has no use from the menu.
void MB4Ev_ItemNullUse(void) {
    s32 i;

    HuPrcSleep(10);
    for (i = 1; i < 64; i++) {
        MBStatusItemTPLvlSet(GwSystem.current_player_index, MBItemSelNoGet(), 255.0f - (i * 3.984f));
        HuPrcVSleep();
    }
    MBStatusItemTPLvlSet(GwSystem.current_player_index, MBItemSelNoGet(), 0);
}

// Process: one coin that moves and spins at the Koopa Kard while the coins are paid out.
void MB4_KardSparkProc(void) {
    Object *src = HuPrcCurrentGet()->user_data;
    Object *obj = MBModelLinkCreate(mb4ev_KoopaKardCoinModel);
    f32 angle;

    HuVecCopy3F(&obj->coords, &src->coords);
    HuVecCopyXYZ(&obj->scale, 2.0f, 2.0f, 2.0f);
    obj->velocity.x = src->velocity.x + 10.0f;
    MBModelDispOn(obj);
    angle = MBRand(360.0f);
    while (TRUE) {
        HuPrcVSleep();
        obj->velocity.x += 1.5;
        if (src->velocity.x + 35.0f <= obj->velocity.x) {
            break;
        }
        angle += 40.0f;
        HuMtxRotYF(HmfModelData[obj->omObj1->model[0]].mtx, angle);
    }
    MBModelKill(obj);
    omDelPrcObj(NULL);
}

// Starts one coin effect.
void MB4_KardSparkCreate(void *target) {
    Process *process = omAddPrcObj(MB4_KardSparkProc, 0x1000, 0, 0);

    process->user_data = target;
}

// Process: spins the card, then shrinks it and uses the item up.
void MB4Ev_KoopaKardSpin(void) {
    s32 *done = HuPrcCurrentGet()->user_data;
    f32 angle = 0.0f;
    f32 scale = 1.0f;
    GW_SYSTEM *system = &GwSystem;

    while (1) {
        mb4ev_KoopaKardModel->rot.x = -sindf(angle);
        mb4ev_KoopaKardModel->rot.z = cosdf(angle);
        angle += 30.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }

        if (*done != 0) {
            mb4ev_KoopaKardModel->scale.x =
                mb4ev_KoopaKardModel->scale.y =
                    mb4ev_KoopaKardModel->scale.z = scale;
            scale -= 0.1f;
            if (scale <= 0.0f) {
                break;
            }
        }
        HuPrcVSleep();
    }

    mb4ev_KoopaKardModel->scale.x =
        mb4ev_KoopaKardModel->scale.y =
            mb4ev_KoopaKardModel->scale.z = 0.0f;
    GwPlayer[system->current_player_index].itemNo[MBItemFind(CUR_PLAYER, ITEM_KOOPA_KARD)] = ITEM_NONE;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusItemIconSprReinit(system->current_player_index);
    MBModelKill(mb4ev_KoopaKardModel);
    omDelPrcObj(NULL);
}

// Koopa Kard: moves all the bank's coins to the player.
void MB4Ev_KoopaKard(void) {
    s32 pos[2];
    UnkVibrateProcess *vib;
    Object *coin;
    void *file;
    s32 sprId;
    s32 amount;
    s32 n;
    f32 step;
    f32 frac;
    s32 done = 0;
    GW_SYSTEM *system = &GwSystem;

    mbItemCursorGrpId = HuSprGrpCreate(1, 5);
    file = DataRead(D_80101040_shared_board[GwPlayer[system->current_player_index].chr]);
    sprId = HuSprResRead(file);
    DataClose(file);
    HuSprResSet(mbItemCursorGrpId, 0, sprId, 0);
    HuSprPriSet(mbItemCursorGrpId, 0, 0xA);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
    MBStatusItemPosGet(-1, 0, &pos[0], &pos[1]);
    HuSprPosSet(mbItemCursorGrpId, 0, pos[0], pos[1]);

    MBStatusShrink(-1);
    MBStatusItemDispSetAll(1);
    MBStatusGrow(-1);
    MBItemSelNoSet(MBItemFind(CUR_PLAYER, 0xF));
    MB4Ev_ItemUseStart();

    mb4ev_KoopaKardModel = MBModelCreate(0x44, NULL);
    HuVecCopy3F(&mb4ev_KoopaKardModel->coords,
                &MBPlayerGet(CUR_PLAYER)->player_obj->coords);
    mb4ev_KoopaKardModel->velocity.x = 100.0f;
    while (mb4ev_KoopaKardModel->velocity.x > 30.0f) {
        mb4ev_KoopaKardModel->velocity.x -= 1.0f;
        HuPrcVSleep();
    }

    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
    omAddPrcObj(MB4Ev_KoopaKardSpin, 0x4002, 0, 0)->user_data = &done;
    vib = MBPlayerVibrateObjCreate(-1, 4, 5);

    amount = GwSystem.bank_coins;
    step = (f32)amount / 30.0f;
    frac = 0.0f;
    coin = MBModelCreate(0x19, NULL);
    mb4ev_KoopaKardCoinModel = coin;
    MBModelTempAllocFree(coin);
    MBModelDispOff(mb4ev_KoopaKardCoinModel);

    while (amount != 0) {
        frac += step;
        n = 0;
        while (frac >= 1.0f) {
            frac -= 1.0f;
            n++;
        }
        if (n != 0) {
            MB4_KardSparkCreate(mb4ev_KoopaKardModel);
            if ((amount - n) < 0) {
                n = amount;
            }
            amount -= n;
            MBPlayerCoinAdd(system->current_player_index, n);
            HuAudFXPlay(0x106);
            GwSystem.bank_coins -= n;
            MB4_BankCoinUpdate();
            HuPrcSleep(5);
        }
    }

    MBPlayerVibrateObjKill(vib);
    done = 1;
    HuPrcSleep(0x14);
    MBModelKill(mb4ev_KoopaKardCoinModel);
    MBVecForwardSet(&MBPlayerGet(CUR_PLAYER)->player_obj->rot);
    MBPlayerMotionSet(-1, 5, 0);
    HuPrcSleep(5);
    CharFXPlayPlayer(0x274, system->current_player_index);
    HuPrcSleep(0x2D);
    MBPlayerMotionSet(-1, -1, 2);
}

// Menu choosing another player for an item.
s32 MB4Ev_ItemTargetChoiceGet(u8 *enabled, s32 barterF) {
    s32 delay = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 buttons[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)buttons = *(Unk4Bytes *)mb4ev_ChoicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                delay = 1; // Required for matching register allocation.
                if (barterF != 0) {
                    delay = mb4_ComBarterTarget + 1;
                } else {
                    delay = mb4_ComPlunderTarget + 1;
                }
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, buttons[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (delay != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; delay != 0; j++) {
            if (--delay == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = 0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3],
                                   MBWinComWaitGet());
            } else {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (enabled[i] == 0) {
            HuWinChoiceDisable(mbDlgWinId, i);
        }
    }

    i = 0;
    do {
        i = HuWinChoiceWait(mbDlgWinId, i, 1);
    } while (enabled[i] == 0);
    return i;
}

// Process: fades out a player's item icons.
void MB4Ev_ItemStatusFadeOut(void) {
    Process *prc = HuPrcCurrentGet();
    s32 playerIdx = (s32)prc->user_data;
    s32 j;
    s32 val;
    s32 unk[2]; // unreferenced; preserves an 8-byte stack slot

    MBPlayerVibrate(((s16 *)&prc->user_data)[1], 4);

    for (val = 0x80; val > 0; val -= 0xA) {
        for (j = 0; j < 3; j++) {
            if (GwPlayer[playerIdx].itemNo[j] != -1) {
                MBStatusItemTPLvlSet(playerIdx, j, val);
            }
        }
        HuPrcVSleep();
    }

    for (j = 0; j < 3; j++) {
        if (GwPlayer[playerIdx].itemNo[j] != -1) {
            MBStatusItemTPLvlSet(playerIdx, j, 0);
        }
    }
    omDelPrcObj(NULL);
}

// Process: puts your icons over another player's slots and fades them in.
void MB4Ev_ItemStatusFadeIn(void) {
    Process *process = HuPrcCurrentGet();
    s32 playerIndex = (s32)process->user_data;
    GW_SYSTEM *system = &GwSystem;
    s32 i;
    s32 alpha;
    s32 itemIndex;
    s32 xPos;
    s16 fadeGroup;
    s32 yPos;

    for (i = 0, itemIndex = 0; i < 3; i++) {
        if (GwPlayer[system->current_player_index].itemNo[i] != -1) {
            MBStatusItemScaleSet(system->current_player_index, i, 1.0f, 1.0f);
            MBStatusItemPosGet(playerIndex, itemIndex, &xPos, &yPos);
            MBStatusItemPosSet(system->current_player_index, i, xPos, yPos);
            itemIndex += (i != MBItemSelNoGet());
        }
    }

    for (alpha = 0; alpha < 0x80; alpha += 0x14) {
        for (i = 0; i < 3; i++) {
            if (GwPlayer[system->current_player_index].itemNo[i] != -1) {
                if (i != MBItemSelNoGet()) {
                    MBStatusItemTPLvlSet(system->current_player_index, i, alpha);
                }
            }
        }
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        if (GwPlayer[system->current_player_index].itemNo[i] != -1) {
            if (i != MBItemSelNoGet()) {
                MBStatusItemTPLvlSet(system->current_player_index, i, 0x80);
            }
        }
    }
    omDelPrcObj(NULL);
}

// Barter Box: swap items with another player.
void MB4Ev_ItemExchangeBox(void) {
    char playerNames[4][16];
    u8 choices[16];
    Vec2f position;
    Vec2f target;
    s32 xPos;
    s16 fadeGroup;
    s32 yPos;
    u16 spriteId;
    Object *box;
    Process *process;
    GW_SYSTEM *system = &GwSystem;
    s32 targetPlayer;
    s32 noAnimation = 0;
    s32 itemCount;
    s32 itemSlot;
    s32 sleepTime;
    s32 i;
    s32 j;
    s32 item;
    f32 angle;
    f32 angleStep;
    f32 spinStep;
    f32 scale;
    f32 scaleY;
    f32 itemAngle;
    f32 scaleZ;
    f32 finalScale;

    MB4Ev_ItemUseStart();
    box = MBModelCreate(0x20, NULL);
    Hu3DModelObjAllAttrChange(box->omObj1->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(box->omObj1->model[0]);
    Hu3DModelVtxBufferCopy(box->omObj1->model[0]);
    Hu3DModelDynamicFree(box->omObj1->model[0]);
    Hu3DModelScaleSet(box->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&box->coords, &MBPlayerGet(-1)->player_obj->coords);
    Hu3DMotionAttrChange(box->omObj1->model[0], 2, 1);
    box->velocity.x = 100.0f;
    HuAudFXPlay(0x142);
    while (box->velocity.x > 30.0f) {
        box->velocity.x -= 1.0f;
        HuPrcVSleep();
    }

    for (itemSlot = 0; itemSlot < 4; itemSlot++) {
        if (GwSystem.current_player_index == itemSlot) {
            playerNames[itemSlot][0] = 1;
            choices[itemSlot] = 0;
        } else {
            playerNames[itemSlot][0] = 8;
            choices[itemSlot] = 1;
        }
        func_800E2260_shared_board(itemSlot, &playerNames[itemSlot][1]);
    }
    choices[4] = 1;
    choices[5] = 1;
    MBDlgWinInsertCreate(-1, 0x5C01, (s32)playerNames[0], (s32)playerNames[1], (s32)playerNames[2],
                         (s32)playerNames[3], 0);
    targetPlayer = MB4Ev_ItemTargetChoiceGet(choices, 1);
    MBDlgWinClose();
    MBDlgWinKill();
    if (targetPlayer == 4) {
        targetPlayer = func_800EF0D8_shared_board(1);
    }

    itemSlot = MBItemSelNoGet();
    if (GwPlayer[GwSystem.current_player_index].itemNo[itemSlot] == 0x10 &&
        MBItemFindEmpty(GwSystem.current_player_index) == 1 && MBItemFindEmpty(targetPlayer) == 0) {
        noAnimation = 1;
    }

    if (!noAnimation) {
        HuAudFXPlay(0x149);
        Hu3DMotionAttrChange(box->omObj1->model[0], 1, 0);
        HuPrcSleep(20);
        position.x = 160.0f;
        position.y = 84.0f;
        for (itemSlot = 0; itemSlot < 3; itemSlot++) {
            for (j = 0; j < 3; j++) {
                spriteId = 0x4790;
                if (j == itemSlot) {
                    spriteId = 0x4786;
                }
                MBStatusItemPriSet(system->current_player_index, j, spriteId);
            }
            if (GwPlayer[system->current_player_index].itemNo[itemSlot] != -1) {
                if (itemSlot != MBItemSelNoGet()) {
                    MB4Ev_ItemSlotMove(system->current_player_index, itemSlot, 10, &position.x, 0);
                    HuPrcSleep(2);
                }
            }
        }
        Hu3DMotionAttrChange(box->omObj1->model[0], 4, 4);
        while (HmfModelData[box->omObj1->model[0]].unk40 != 0.0f) {
            HuPrcVSleep();
        }
        HuAudFXPlay(0x150);
        HuPrcSleep(20);
        process = omAddPrcObj(MB4Ev_ItemStatusFadeOut, 0x4800, 0, 0);
        process->user_data = (void *)targetPlayer;
        HuAudFXPlay(0x151);

        angle = 0.0f;
        spinStep = 5.0f;
        i = 0;
        while (1) {
            box->rot.x = -sindf(angle);
            box->rot.z = cosdf(angle);
            angle += spinStep;
            if (angle > 360.0f) {
                angle -= 360.0f;
            }
            spinStep += 2.0f;
            if (spinStep > 45.0f) {
                spinStep = 45.0f;
                if (i++ >= 31) {
                    break;
                }
            }
            HuPrcVSleep();
        }

        i = 0;
        while (1) {
            box->rot.x = -sindf(angle);
            box->rot.z = cosdf(angle);
            angle += spinStep;
            if (angle > 360.0f) {
                angle -= 360.0f;
                if (++i >= 2) {
                    break;
                }
            }
            spinStep -= 2.0f;
            if (spinStep < 5.0f) {
                spinStep = 5.0f;
            }
            HuPrcVSleep();
        }
        box->rot.x = 0.0f;
        box->rot.z = 1.0f;
        HuAudFXPlay(0x152);
        for (itemSlot = 0; itemSlot < 1441; itemSlot += 40) {
            scale = itemSlot;
            angleStep = sindf(scale) / 1.5f + 1.0f;
            scaleY = sindf(scale) / 1.5f + 1.0f;
            scaleZ = sindf(scale) / 1.5f + 1.0f;
            HuVecCopyXYZ(&box->scale, angleStep, scaleY, scaleZ);
            HuPrcVSleep();
        }

        HuAudFXPlay(0x149);
        Hu3DMotionAttrChange(box->omObj1->model[0], 4, 0);
        HuPrcSleep(20);
        process = omAddPrcObj(MB4Ev_ItemStatusFadeIn, 0x4800, 0, 0);
        process->user_data = (void *)targetPlayer;
        itemCount = MBItemFindEmpty(targetPlayer);
        target.y = 70.0f;

        switch (itemCount) {
            case 0:
                break;
            case 1:
                target.x = 160.0f;
                MBStatusItemPosSet(targetPlayer, 0, 160, 84);
                MB4Ev_ItemSlotMove(targetPlayer, 0, 10, &target.x, 1);
                HuPrcSleep(20);
                MBStatusItemPosGet(system->current_player_index, 0, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 0, 0x4790);
                MB4Ev_ItemSlotMove(targetPlayer, 0, 7, &target.x, 2);
                break;
            case 2:
                target.x = 130.0f;
                MBStatusItemPosSet(targetPlayer, 0, 160, 84);
                MB4Ev_ItemSlotMove(targetPlayer, 0, 10, &target.x, 1);
                target.x = 190.0f;
                MBStatusItemPosSet(targetPlayer, 1, 160, 84);
                MB4Ev_ItemSlotMove(targetPlayer, 1, 10, &target.x, 1);
                HuPrcSleep(20);
                MBStatusItemPosGet(system->current_player_index, 0, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 0, 0x4790);
                MB4Ev_ItemSlotMove(targetPlayer, 0, 7, &target.x, 2);
                MBStatusItemPosGet(system->current_player_index, 1, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 1, 0x478F);
                MB4Ev_ItemSlotMove(targetPlayer, 1, 7, &target.x, 2);
                break;
            default:
                target.x = 110.0f;
                MBStatusItemPosSet(targetPlayer, 0, 160, 84);
                MB4Ev_ItemSlotMove(targetPlayer, 0, 10, &target.x, 1);
                target.x = 210.0f;
                MBStatusItemPosSet(targetPlayer, 1, 160, 84);
                MB4Ev_ItemSlotMove(targetPlayer, 1, 10, &target.x, 1);
                target.x = 160.0f;
                MBStatusItemPosSet(targetPlayer, 2, 160, 84);
                MB4Ev_ItemSlotMove(targetPlayer, 2, 10, &target.x, 1);
                HuPrcSleep(20);
                MBStatusItemPosGet(system->current_player_index, 0, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 0, 0x4790);
                MB4Ev_ItemSlotMove(targetPlayer, 0, 7, &target.x, 2);
                MBStatusItemPosGet(system->current_player_index, 1, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 1, 0x478F);
                MB4Ev_ItemSlotMove(targetPlayer, 1, 7, &target.x, 2);
                MBStatusItemPosGet(system->current_player_index, 2, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 2, 0x478E);
                MB4Ev_ItemSlotMove(targetPlayer, 2, 7, &target.x, 2);
                break;
        }
        HuPrcSleep(2);
    }

    itemSlot = MBItemSelNoGet();
    GwPlayer[system->current_player_index].itemNo[itemSlot] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    for (itemSlot = 0; itemSlot < 3; itemSlot++) {
        item = GwPlayer[targetPlayer].itemNo[itemSlot];
        GwPlayer[targetPlayer].itemNo[itemSlot] = GwPlayer[system->current_player_index].itemNo[itemSlot];
        GwPlayer[system->current_player_index].itemNo[itemSlot] = item;
    }
    if (!noAnimation) {
        MBStatusItemSprKill(-1);
        MBStatusItemSprKill(targetPlayer);
        sleepTime = 10;
    } else {
        sleepTime = 20;
    }
    HuPrcSleep(sleepTime);
    HuAudFXPlay(0x15B);
    finalScale = 0.1f;
    for (i = 0; i < 20; i++) {
        finalScale += 0.044999998f;
        Hu3DModelExplodeSet(box->omObj1->model[0], finalScale, finalScale * 10.0f, 1);
        HuPrcVSleep();
    }
    MBModelKill(box);

    if (noAnimation) {
        CharFXPlayPlayer(0x286, system->current_player_index);
        MBPlayerMotionSet(-1, 3, 0);
        HuPrcSleep(70);
    } else {
        CharFXPlayPlayer(0x274, system->current_player_index);
        MBPlayerMotionSet(-1, 5, 0);
        HuPrcSleep(50);
    }
    MBPlayerMotionShiftSet(-1, -1, 0, 10, 2);
    MBDlgWinInsertCreate(-1, noAnimation ? 0x3A2E : 0x3A2D,
                         mbCharNameMesTbl[GwPlayer[system->current_player_index].chr],
                         mbCharNameMesTbl[GwPlayer[targetPlayer].chr], 0, 0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
}

// Process: plays a short model animation above the Lucky Charm.
void MB4Ev_GameGuyPoof(void) {
    ModelAnimWork *data = HuPrcCurrentGet()->user_data;
    Object *obj1 = data->obj1;
    Object *obj2 = data->obj2;

    MBMotionSet(obj1, -1, data->state);
    HuVecCopy3F(&obj1->coords, &obj2->coords);
    obj1->coords.y += obj2->velocity.x - 10.0f;
    MBModelDispFlagOn(obj1);
    while (MBMotionCheck(obj1) == 0 && data->flag == 0) {
        HuPrcVSleep();
    }
    MBModelKill(obj1);
    omDelPrcObj(0);
}

// Process: flies the Lucky Charm to the chosen player.
void MB4Ev_LuckyCharmMove(void) {
    s32 *processFlag = HuPrcCurrentGet()->user_data;
    Object *luckyCharmModel = mb4ev_LuckyCharmModel;
    Object *model;
    Process *process;
    ModelAnimWork *work;
    s32 effect;
    f32 angle;
    f32 angleStep;
    f32 fallSpeed;
    f32 scale;
    s32 i;

    model = MBModelCreate(0x45, NULL);
    MBModelDispOff(model);
    effect = HuParticleEmitterCreate(0xB0004, 0xAA9);
    HuParticleEmitterParamSet(effect, 1.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(effect, 10.0f);
    Hu3DModelCameraSet(effect, 1);
    HuAudFXPlay(0x24C);

    angle = 0.0f;
    angleStep = 2.0f;
    while (angleStep < 80.0f) {
        luckyCharmModel->rot.x = -sindf(angle);
        luckyCharmModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        angleStep += 1.0f;
        if (angleStep > 80.0f) {
            angleStep = 80.0f;
        }
        HuParticleEmitterPosSet(effect, luckyCharmModel->coords.x,
                           luckyCharmModel->coords.y + luckyCharmModel->velocity.x, luckyCharmModel->coords.z);
        HuPrcVSleep();
    }

    HuAudFXPlay(0x14A);
    while (luckyCharmModel->velocity.x < 110.0f) {
        luckyCharmModel->velocity.x += 7.0f;
        luckyCharmModel->rot.x = -sindf(angle);
        luckyCharmModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        HuParticleEmitterPosSet(effect, luckyCharmModel->coords.x,
                           luckyCharmModel->coords.y + luckyCharmModel->velocity.x, luckyCharmModel->coords.z);
        HuPrcVSleep();
    }

    *processFlag = 0;
    while (*processFlag == 0) {
        if (mb4ev_GameGuyTarget != -1) {
            HuVecCopy3F(&luckyCharmModel->coords,
                        &MBPlayerGet(mb4ev_GameGuyTarget)->player_obj->coords);
            HuParticleEmitterPosSet(effect, luckyCharmModel->coords.x,
                               luckyCharmModel->coords.y + luckyCharmModel->velocity.x, luckyCharmModel->coords.z);
        }
        HuPrcVSleep();
    }

    HuAudFXPlay(0x14B);
    fallSpeed = 3.0f;
    while (luckyCharmModel->velocity.x > 30.0f) {
        luckyCharmModel->velocity.x -= fallSpeed;
        if (fallSpeed > 1.0f) {
            fallSpeed -= 0.2f;
        }
        luckyCharmModel->rot.x = -sindf(angle);
        luckyCharmModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        HuParticleEmitterPosSet(effect, luckyCharmModel->coords.x,
                           luckyCharmModel->coords.y + luckyCharmModel->velocity.x, luckyCharmModel->coords.z);
        HuPrcVSleep();
    }

    while (1) {
        luckyCharmModel->rot.x = -sindf(angle);
        luckyCharmModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        if (angleStep > 15.0f) {
            angleStep -= 3.0f;
        } else {
            angleStep -= 0.5f;
        }
        if (angleStep < 1.0f) {
            break;
        }
        HuParticleEmitterPosSet(effect, luckyCharmModel->coords.x,
                           luckyCharmModel->coords.y + luckyCharmModel->velocity.x, luckyCharmModel->coords.z);
        HuPrcVSleep();
    }

    HuParticleEmitterKill(effect);
    process = omAddPrcObj(MB4Ev_GameGuyPoof, 0x4800, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, 0x20);
    process->user_data = work;
    work->obj1 = model;
    work->obj2 = luckyCharmModel;
    work->state = 0;
    work->flag = 0;
    HuPrcSleep(3);
    *processFlag = 0;
    HuAudFXPlay(0x24D);

    i = 0;
    scale = 0.1f;
    for (; i < 20; i++) {
        scale += 0.044999998f;
        Hu3DModelExplodeSet(luckyCharmModel->omObj1->model[0], scale, scale * 10.0f, 1);
        HuPrcVSleep();
    }
    MBModelKill(luckyCharmModel);
    omDelPrcObj(NULL);
}

// Lucky Charm: Game Guy makes the chosen player stake all their coins on a luck minigame.
void MB4Ev_ItemGambleCoin(void) {
    Object *gameGuyModel;
    Object *luckyCharmModel;
    Object *playerObj;
    Process *process;
    GW_SYSTEM *system;
    s32 choice;
    s32 itemSlot;
    s32 rewardIndex;
    s32 randomValue;
    s32 rewardAmount;
    s32 i;
    struct {
        s32 processFlag;
        s32 pad;
        char rewardText[0x10];
    } locals;

    system = &GwSystem;
    MB4Ev_ItemUseStart();
    itemSlot = MBItemFind(-1, 0x11);
    GwPlayer[system->current_player_index].itemNo[itemSlot] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusItemIconSprReinit(system->current_player_index);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);

    gameGuyModel = MBModelCreate(0x3E, 0);
    Hu3DModelScaleSet(gameGuyModel->omObj1->model[0], 0, 0, 0);
    MBModelTempAllocFree(gameGuyModel);
    gameGuyModel->velocity.x = 30.0f;
    MBModelDispOff(gameGuyModel);

    luckyCharmModel = MBModelCreate(0x43, 0);
    mb4ev_LuckyCharmModel = luckyCharmModel;
    Hu3DModelObjAllAttrChange(luckyCharmModel->omObj1->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(luckyCharmModel->omObj1->model[0]);
    Hu3DModelVtxBufferCopy(luckyCharmModel->omObj1->model[0]);
    Hu3DModelDynamicFree(luckyCharmModel->omObj1->model[0]);
    HuVecCopy3F(&luckyCharmModel->coords, &MBPlayerGet(-1)->player_obj->coords);
    Hu3DMotionAttrChange(luckyCharmModel->omObj1->model[0], 2, 1);
    luckyCharmModel->velocity.x = 100.0f;
    HuAudFXPlay(0x14B);
    while (luckyCharmModel->velocity.x > 30.0f) {
        luckyCharmModel->velocity.x -= 1.0f;
        HuPrcVSleep();
    }

selectPlayer:
    MBDlgWinInsertCreate(-1, 0x5C00, GwPlayer[0].chr + 0x1C00, GwPlayer[1].chr + 0x1C00,
                         GwPlayer[2].chr + 0x1C00, GwPlayer[3].chr + 0x1C00, 0);
    choice = MB4Ev_ChoiceGet(0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    if (choice >= 0) {
        if (choice < 4) {
            goto validChoice;
        }
        if (choice == 4) {
            choice = func_800EF0D8_shared_board(0);
            goto validChoice;
        }
    }
    MB4_MapScrollCancel();
    D_800CB99C_main = 1;
    omAllPause();
    goto selectPlayer;

validChoice:
    locals.processFlag = 1;
    process = omAddPrcObj(MB4Ev_LuckyCharmMove, 0x4002, 0, 0);
    process->user_data = &locals.processFlag;
    while (locals.processFlag != 0) {
        HuPrcVSleep();
    }

    if (choice != system->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        mb4ev_GameGuyTarget = choice;
        MBCameraFocusModeSet(2);
        MBCameraFocusStaticPosSet(&MBPlayerGet(choice)->player_obj->coords);
        MBCameraPos3DSet(&MBPlayerGet(choice)->player_obj->coords);
        HuPrcVSleep();
        HuPrcSleep(10);
        WipeCreateIn(0, 0x10);
        HuPrcSleep(0x10);
    } else {
        HuPrcSleep(30);
        mb4ev_GameGuyTarget = choice;
    }

    locals.processFlag = 1;
    while (locals.processFlag != 0) {
        HuPrcVSleep();
    }

    playerObj = MBPlayerGet(choice)->player_obj;
    process = MBModelFloatCreate(gameGuyModel, 5.0f, 2.0f);
    HuVecCopy3F(&gameGuyModel->coords, &playerObj->coords);
    MBModelDispFlagOn(gameGuyModel);
    gameGuyModel->scale.x = gameGuyModel->scale.y = gameGuyModel->scale.z = 0.0f;
    while (gameGuyModel->scale.x < 1.0f) {
        gameGuyModel->scale.x = gameGuyModel->scale.y = gameGuyModel->scale.z += 0.2f;
        HuPrcVSleep();
    }

    MBPlayerVibrate(choice, 4);
    HuAudFXPlay(0x2A1);
    if (GwPlayer[choice].coin != 0) {
        MB4Ev_MesWinShow(10, 0x2F00, -1, choice);
        GwPlayer[choice].gameCoin = GwPlayer[choice].coin;
        MBCoinChangeCreate(choice, -GwPlayer[choice].coin);
        MBCoinTakeCreate(choice, -GwPlayer[choice].coin);
        HuPrcSleep(30);
        MB4Ev_MesWinShow(10, 0x2F02, -1, choice);
        omDelPrcObj(process);
        while (gameGuyModel->velocity.x >= 10.0f) {
            gameGuyModel->velocity.x -= 2.0f;
            HuPrcVSleep();
        }
        HuPrcSleep(30);
        while (gameGuyModel->velocity.x < 100.0f) {
            gameGuyModel->velocity.x += 4.0f;
            playerObj->velocity.x += 4.0f;
            HuPrcVSleep();
        }
    } else {
        MB4Ev_MesWinShow(10, 0x2F01, -1, choice);
        omDelPrcObj(process);
        while (gameGuyModel->velocity.x <= 100.0f) {
            gameGuyModel->velocity.x += 4.0f;
            HuPrcVSleep();
        }
        MBModelKill(gameGuyModel);
        WipeCreateOut(9, 0x10);
        HuPrcSleep(0x11);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(-1)->player_obj->coords);
        HuPrcSleep(5);
        WipeCreateIn(9, 0x10);
        HuPrcSleep(0x11);
        return;
    }

    if (MBPlayerComCheck((s16)choice) != 0 && system->show_com_minigames != 0) {
        WipeCreateOut(9, 0x10);
        HuPrcSleep(0x11);
        MBModelKill(gameGuyModel);
        MBModelJumpSet(playerObj, 0, 0);
        playerObj->velocity.x = 0.0f;
        HuPrcSleep(5);
        WipeCreateIn(9, 0x10);
        HuPrcSleep(0x11);
        randomValue = MBRand(100.0f) + 1;
        for (rewardIndex = 0; rewardIndex < 7; rewardIndex++) {
            if (randomValue <= mb4ev_GameGuyReward[rewardIndex].threshold) {
                break;
            }
        }
        if (mb4ev_GameGuyReward[rewardIndex].multiplier != 0) {
            rewardAmount = GwPlayer[choice].gameCoin * mb4ev_GameGuyReward[rewardIndex].multiplier;
            if (rewardAmount >= 1000) {
                rewardAmount = 999;
            }
            sprintf(locals.rewardText, "%d", rewardAmount);
            MBDlgWinInsertCreate(-1, 0x2F03, (s32)locals.rewardText, 0, 0, 0, 0);
            MBDlgWinClose();
            MBDlgWinKill();
            MBCoinChangeCreate(choice, rewardAmount);
            MBCoinTakeCreate(choice, rewardAmount);
            HuPrcSleep(20);
        } else {
            MBDlgWinExec(-1, 0x2F04);
        }
        HuPrcSleep(10);
        WipeCreateOut(9, 0x10);
        HuPrcSleep(0x11);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(-1)->player_obj->coords);
        HuPrcSleep(5);
        WipeCreateIn(9, 0x10);
        HuPrcSleep(0x11);
        return;
    }

    if (MBDiceTypeGet(system->current_player_index) == 3) {
        GWBoardFlagSet(0x17);
    } else {
        GWBoardFlagClear(0x17);
    }
    for (i = 0; i < 4; i++) {
        GwPlayer[i].group = 1;
    }
    MBPlayerGet(choice)->group = 0;
    randomValue = MBRand(100.0f);
    for (rewardIndex = 0; (u32)rewardIndex < 3; rewardIndex++) {
        if (randomValue < mb4ev_GameGuyGameOdds[rewardIndex]) {
            break;
        }
    }
    if (rewardIndex == 3) {
        rewardIndex = 2;
    }
    system->minigame_index = mb4ev_GameGuyGameTbl[rewardIndex];
    GwSystem.playerIndexVisitingBowser = choice;
    func_800FC998_shared_board();
    omAllResume();
    func_800FF7F0_shared_board(2);
    HuPrcSleep(-1);
}

// Moves a sprite to a point over some frames.
void MB4Ev_After5ItemMove(s32 grp, s32 duration, f32 *destPos) {
    f32 curX;
    f32 curY;
    f32 stepX;
    f32 stepY;

    MBStatusSprPosGet((s16)grp, 0, &curX, &curY);
    stepX = (destPos[0] - curX) / duration;
    stepY = (destPos[1] - curY) / duration;
    while (duration != 0) {
        curX += stepX;
        curY += stepY;
        HuSprPosSet(grp, 0, curX, curY);
        HuPrcVSleep();
        duration--;
    }
    HuSprPosSet(grp, 0, destPos[0], destPos[1]);
}

// Process: fades in one of the number sprites.
void MB4Ev_After5LineShow(void) {
    s32 idx;
    s32 divisor;
    s32 i;

    idx = (s32)HuPrcCurrentGet()->user_data;
    divisor = 10;

    switch (idx) {
        case 0:
            HuSprPosSet(mb4ev_After5GrpId[idx], 0, 0xB1, 0x2C);
            break;
        case 1:
            HuSprPosSet(mb4ev_After5GrpId[idx], 0, 0x7A, 0x39);
            break;
        default:
            HuSprPosSet(mb4ev_After5GrpId[idx], 0, 0xA0, 0x98);
            divisor = 30;
            break;
    }

    HuSprAttrReset(mb4ev_After5GrpId[idx], 0, 0x8000U);
    for (i = 0; i < 255; i += 255 / divisor) {
        HuSprAlphaSet(mb4ev_After5GrpId[idx], 0, i & 0xFFFF);
        HuPrcVSleep();
    }

    HuSprAlphaSet(mb4ev_After5GrpId[idx], 0, 0xFF);
    omDelPrcObj(0);
}

// Changes the color of the last number.
void MB4Ev_After5NumFade(omObjData *obj) {
    RGB2 color;
    RGB2 step;
    s32 i;
    s32 j;

    for (i = 0; i <= 0; i++) {
        color.r = mb4ev_After5Color[i].r;
        color.g = mb4ev_After5Color[i].g;
        color.b = mb4ev_After5Color[i].b;

        step.r = (mb4ev_After5Color[i + 1].r - color.r) / 30;
        step.g = (mb4ev_After5Color[i + 1].g - color.g) / 30;
        step.b = (mb4ev_After5Color[i + 1].b - color.b) / 30;

        for (j = 0; j < 30; j++) {
            HuSprColorSet(mb4ev_After5GrpId[3], 0, color.r, color.g, color.b);
            color.r += step.r;
            color.g += step.g;
            color.b += step.b;
            HuPrcVSleep();
        }
        HuSprColorSet(mb4ev_After5GrpId[3], 0, mb4ev_After5Color[i + 1].r, mb4ev_After5Color[i + 1].g, mb4ev_After5Color[i + 1].b);
        HuPrcSleep(0xA);
    }

    omDelPrcObj(0);
}

// Process: the growing, spinning effect.
void MB4Ev_After5Effect(void) {
    s32 *state = HuPrcCurrentGet()->user_data;
    Object *model;
    f32 scale;
    f32 angle;
    f32 wait_angle_step;

    HuAudFXPlay(0x143);
    model = mb4ev_After5Model;
    MBModelDispFlagOn(model);

    angle = 0.0f;
    for (scale = 1.0f; scale < 18.0f; scale = (f32)((f64)scale + 0.8)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    if (*state != 1) {
        wait_angle_step = 20.0f;
        while (*state != 1) {
            HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
            angle += wait_angle_step;
            HuPrcVSleep();
        }
    }

    for (; scale < 40.0f; scale = (f32)((f64)scale + 0.8)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    if (*state != 2) {
        scale = 20.0f;
        while (*state != 2) {
            HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
            angle += scale;
            HuPrcVSleep();
        }
    }

    MBModelKill(model);
    omDelPrcObj(0);
}

// Wacky Watch: jump to the last turns.
void MB4_WackyWatchExec(void) {
    s32 sprIds[4];
    f32 target[2];
    s32 iconX;
    s32 iconY;
    f32 startX;
    f32 startY;
    s32 effectState;
    Process *process;
    f32 scaleX;
    f32 angle;
    s32 x;
    s32 itemGrp;
    s32 itemSprId;
    void *vibrate;
    s32 lastShown;
    s32 pastPoint;
    void *data;
    Object *model;
    s32 i;
    s32 j;
    GW_SYSTEM *system = &GwSystem;
    s32 showF;
    s16 grp;

    itemGrp = HuSprGrpCreate(1, 0);
    data = DataRead(D_8010197C_shared_board[18]);
    itemSprId = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(itemGrp, 0, itemSprId, 0);
    HuSprPriSet(itemGrp, 0, 0x4776U);
    HuSprAttrSet(itemGrp, 0, 0x1000U);
    for (i = 0; i < 4; i++) {
        mb4ev_After5GrpId[i] = HuSprGrpCreate(1, 0);
        data = DataRead((i + 0x1BB) | 0x130000);
        sprIds[i] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(mb4ev_After5GrpId[i], 0, sprIds[i], 0);
        HuSprPriSet(mb4ev_After5GrpId[i], 0, 0x4780U);
        HuSprAttrSet(mb4ev_After5GrpId[i], 0, 0x980CU);
        HuSprAlphaSet(mb4ev_After5GrpId[i], 0, 0U);
        HuSprColorSet(mb4ev_After5GrpId[i], 0, 0xFF, 0xFF, 0);
    }
    model = MBModelCreate(0x46, NULL);
    mb4ev_After5Model = model;
    Hu3DModelAttrChange(model->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(model->omObj1->model[0], 0x1800);
    Hu3DModelRemakeStatic(model->omObj1->model[0]);
    grp = itemGrp;
    Hu3DModelScaleSet(model->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&model->coords, &MBPlayerGet(CUR_PLAYER)->player_obj->coords);
    MBModelTempAllocFree(model);
    MBModelDispOff(model);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000U);
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0);
    MBStatusItemPosGet(system->current_player_index, MBItemSelNoGet(), &iconX, &iconY);
    HuSprPosSet(grp, 0, iconX, iconY);
    target[0] = 160.0f;
    target[1] = 76.0f;
    HuAudFXPlay(0x145);
    MB4Ev_After5ItemMove(itemGrp, 0x1E, target);
    GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusShrink(CUR_PLAYER);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(CUR_PLAYER);
    HuPrcSleep(0x1E);
    target[0] = 203.0f;
    target[1] = 44.0f;
    MB4Ev_After5ItemMove(itemGrp, 0xA, target);
    process = omAddPrcObj(MB4Ev_After5LineShow, 0x4002U, 0, 0);
    process->user_data = NULL;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    target[0] -= 76.0f;
    HuAudFXPlay(0x14D);
    MB4Ev_After5ItemMove(itemGrp, 0xA, target);
    HuPrcChildWait();
    HuPrcSleep(0xA);
    process = omAddPrcObj(MB4Ev_After5LineShow, 0x4002U, 0, 0);
    process->user_data = (void *)1;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    target[1] += 64.0f;
    HuAudFXPlay(0x14D);
    MB4Ev_After5ItemMove(itemGrp, 0xA, target);
    HuPrcChildWait();
    HuPrcSleep(0xA);
    HuAudFXPlay(0x14E);
    MBStatusSprPosGet(grp, 0, &startX, &startY);
    for (angle = 0.0f, lastShown = 0; angle < 90.0f; angle += 3.6f) {
        HuSprPosSet(itemGrp, 0, ((cosdf((2.0f * angle) + 270.0f) * 80.0f) + startX), (((1.0f - cosdf(angle)) * 90.0f) + startY));
        if (!(angle > 54.0f)) {
            pastPoint = 0;
        } else {
            pastPoint = 1;
        }
        showF = pastPoint != 0;
        if (showF && lastShown == 0) {
            lastShown = 1;
            process = omAddPrcObj(MB4Ev_After5LineShow, 0x4002U, 0, 0);
            process->user_data = (void *)2;
            HuPrcChildLink(HuPrcCurrentGet(), process);
        }
        HuPrcVSleep();
    }

    x = (s16)(s32)((cosdf(450.0f) * 80.0f) + startX);
    HuSprPosSet(itemGrp, 0, x, (((1.0f - cosdf(90.0f)) * 90.0f) + startY));

    for (j = 255; j > 0; j -= 0x19, HuPrcVSleep()) {
        HuSprAlphaSet(itemGrp, 0, j);
    }

    HuSprGrpKill(itemGrp);
    HuSprKill(itemSprId);
    HuPrcChildWait();

    for (i = 0; i < 3; i++) {
        HuSprAttrSet(mb4ev_After5GrpId[i], 0, 0x8000);
    }

    HuSprAttrReset(mb4ev_After5GrpId[3], 0, 0x8000U);
    HuSprAlphaSet(mb4ev_After5GrpId[3], 0, 0xFFU);
    HuSprPosSet(mb4ev_After5GrpId[3], 0, 0xA0, 0x78);
    HuPrcChildLink(HuPrcCurrentGet(), omAddPrcObj(MB4Ev_After5NumFade, 0x4002U, 0, 0));
    effectState = 0;
    omAddPrcObj(MB4Ev_After5Effect, 0x4002U, 0, 0)->user_data = &effectState;
    HuPrcChildWait();
    HuAudFXPlay(0x14F);
    vibrate = MBPlayerVibrateObjCreate(-1, 4, 5);

    for (i = 0; i <= 2880; i += 50) {
        scaleX = (sindf(i) / 2.0f) + 1.0f;
        HuSprScaleSet(mb4ev_After5GrpId[3], 0, scaleX, (sindf(i) / 3.0f) + 1.0f);
        if (i >= (2880 / 2 + 1)) {
            effectState = 1;
        }
        HuPrcVSleep();
    }

    HuAudFXPlay(0x129);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    WipeCreateOut(0xB, 0x32);
    MBPlayerVibrateObjKill(vibrate);

    for (angle = 0.0f; WipeStatGet() != 0; angle += 0.1f) {
        HuSprScaleSet(mb4ev_After5GrpId[3], 0, angle, angle);
        HuPrcVSleep();
    }

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    effectState = 2;
    for (i = 0; i < 4; i++) {
        HuSprGrpKill(mb4ev_After5GrpId[i]);
        HuSprKill(sprIds[i]);
    }

    WipeCreateIn(0xB, 0x5A);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    MBDlgResultWinExec(0x3A23);
    GwSystem.wackyWatchUsedState = 2;
}

// Let the player (or computer) pick a path at a junction.
void MB4Ev_BranchMain(SpaceTriple *masu, s32 *linkTbl, void **comTrees) {
    BranchPair *links = (BranchPair *)linkTbl;
    DecisionTreeNonLeafNode **trees = (DecisionTreeNonLeafNode **)comTrees;
    GW_PLAYER *player;
    UnkEA790Struct *win;
    BranchLink *link;
    s32 back;
    s32 sel;
    s32 count;
    s32 row;
    s32 col;
    s32 i;
    s16 *choiceTbl;
    DecisionTreeNonLeafNode **tree;

    link = links[0];
    tree = trees;
    MBPlayerMotionSet(-1, -1, 2);
    HuPrcVSleep();
    MB4_BranchHelpStart();
    player = MBPlayerGet(GwSystem.current_player_index);
    back = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 2; col++) {
            if (masu[row][col] == back) {
                break;
            }
        }
        if (col == 2) {
            break;
        }
    }

    choiceTbl = masu[row];
    link += row * 2;
    win = MBArrowSelSpacesCreate(GwSystem.current_player_index, choiceTbl);
    MBArrowSelStart(win, GwSystem.current_player_index, 0);

    if (MBPlayerComCheck(-1)) {
        count = MBComTreeExec(tree[row]);
        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend(win, -2);
        }
        MBArrowSelMesgSend(win, -4);
    }

    sel = MBArrowSelWait(win);
    MBArrowSelKill(win);
    MB4_BranchHelpEnd();

    if (sel) {
        link++;
    }

    MBMoveNextMasuSet(-1, link->link, link->idx);
    switch (link->rev) {
        case 0:
            player->rev &= ~1;
            break;
        case 1:
            player->rev |= 1;
            break;
    }
}

// Remove a player's status model.
void MB4Ev_StatusMarkKill(s32 playerNo) {
    if (mb4ev_StatusMarkObj[playerNo] != NULL) {
        omDelObj(mb4ev_StatusMarkObj[playerNo]);
        mb4ev_StatusMarkObj[playerNo] = NULL;
    }
    if (mb4ev_StatusMarkModel[playerNo] != NULL) {
        MBModelKill(mb4ev_StatusMarkModel[playerNo]);
        mb4ev_StatusMarkModel[playerNo] = NULL;
    }
}

// Deletes the objects that move the mushroom icons.
void MB4_StatusModelObjKillAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (mb4ev_StatusMarkObj[i] != NULL) {
            omDelObj(mb4ev_StatusMarkObj[i]);
            mb4ev_StatusMarkObj[i] = NULL;
        }
    }
}

// Keeps the model circling its player.
void MB4Ev_StatusMarkMain(omObjData *obj) {
    GW_PLAYER *player;
    Object *model;
    s32 playerNo;

    playerNo = obj->work[0];

    if ((GwSystem.current_player_index == 4) && (obj->work[2] == 0)) {
        if (obj->work[1] == 0) {
            obj->work[1] = 0x28;
            return;
        }
        obj->work[1]--;
        if (obj->work[1] != 0) {
            return;
        }
        obj->work[2] = 1;
    }

    player = MBPlayerGet(playerNo);
    model = mb4ev_StatusMarkModel[playerNo];
    HuVecCopy3F(&model->coords, &player->player_obj->coords);
    model->velocity.x = player->player_obj->velocity.x + 20.0f;
    HuVecCopy3F(&model->rot, &player->player_obj->rot);
    model->coords.x += sindf(obj->rot.x) * obj->trans.x;
    model->coords.z += cosdf(obj->rot.x) * obj->trans.x;

    obj->rot.x += 5.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
    if (obj->trans.x <= 5.0f) {
        obj->trans.x += 0.25f;
    }

    if (player->player_obj->flags & 8) {
        MBModelDispFlagOn(model);
    } else {
        MBModelDispOff(model);
    }
}

// The model floating over a player who has a mushroom effect.
void MB4Ev_StatusMarkModelCreate(s32 playerNo, s32 type) {
    GW_PLAYER *player = MBPlayerGet(playerNo);
    Object *obj;
    u8 modelId;

    if (mb4ev_StatusMarkModel[playerNo] == NULL) {
        switch (type) {
            case 0:
                modelId = 0x3F;
                break;
            case 1:
                modelId = 0x40;
                break;
            case 2:
                modelId = 0x41;
                break;
            default:
                modelId = 0x42;
                break;
        }

        obj = MBModelCreate(modelId, NULL);
        MBModelTempAllocFree(obj);
        mb4ev_StatusMarkModel[playerNo] = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &player->player_obj->coords);
        obj->velocity.x = 20.0f;
        MBVecForwardSet(&obj->rot);
    } else {
        MBModelDispFlagOn(mb4ev_StatusMarkModel[playerNo]);
    }
}

// Start a player's status model object.
void MB4_StatusModelStart(u32 index) {
    mb4ev_StatusMarkObj[index] = omAddObj(0x3FFF, 0, 0, -1, MB4Ev_StatusMarkMain);
    mb4ev_StatusMarkObj[index]->work[0] = index;
    mb4ev_StatusMarkObj[index]->work[1] = 0;
    mb4ev_StatusMarkObj[index]->work[2] = 0;
    mb4ev_StatusMarkObj[index]->rot.x = MBRand(360.0f);
    mb4ev_StatusMarkObj[index]->trans.x = 0.0f;
}

// Recreates the models from each player's status bits.
void MB4Ev_StatusMarkCreateAll(void) {
    s32 markType;
    s32 i;

    for (i = 0; i < 4; i++) {
        mb4ev_StatusMarkObj[i] = 0;
        mb4ev_StatusMarkModel[i] = 0;

        if (MBPlayerGet(i)->rev & 2) {
            markType = 0;
        } else {
            markType = -1;
        }

        if (MBPlayerGet(i)->rev & 4) {
            markType = 1;
        }
        if (MBPlayerGet(i)->rev & 0x20) {
            markType = 2;
        }
        if (MBPlayerGet(i)->rev & 0x40) {
            markType = 3;
        }
        if (markType != -1) {
            MB4Ev_StatusMarkModelCreate(i, markType);
            MB4_StatusModelStart(i);
        }
    }

    func_800F8D54_shared_board(&MB4_StatusModelObjKillAll);
}

// Start of turn: announces and clears a Poison Mushroom.
void MB4Ev_NKinokoTurnStart(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 *slowDiceFlags = &loc->slow_dice_flags;
    f32 scale;

    if ((((*slowDiceFlags >> loc->current_player_index) & 1))) {
        GWBoardFlagSet(0x10);
        *slowDiceFlags &= ~(1 << loc->current_player_index);
        if ((player->rev & 0x20) || ((player->rev & 8) && !(player->rev & 2))) {
            MBDlgWinExec(-1, 0x4219);
        } else {
            MBDlgWinExec(-1, 0x3A07);
        }

        if (player->rev & 2) {
            if (mb4ev_StatusMarkModel[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb4ev_StatusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB4Ev_StatusMarkKill(loc->current_player_index);
        }
        if (player->rev & 8) {
            if (mb4ev_StatusMarkModel[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb4ev_StatusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB4Ev_StatusMarkKill(loc->current_player_index);
        }
        player->rev &= 0xD5;
    }
}

void MBDiceBlockKill(s32);
void MBDiceBlockCreate(s32);
void MB4Ev_StatusMarkKill(s32);

// Item hook 0xC: removes the status with bit 8.
void MB4Ev_ItemKoopaNKinoko(void) {
    GW_SYSTEM *sys = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    f32 scale;

    if (player->rev & 8) {
        MBDiceBlockKill(sys->current_player_index);
        GWBoardFlagSet(0x10);
        GwSystem.slow_dice_flags &= ~(1 << sys->current_player_index);
        MBDlgWinExec(-1, 0x4219);
        if (mb4ev_StatusMarkModel[sys->current_player_index] != NULL) {
            for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                HuVecCopyXYZ(&mb4ev_StatusMarkModel[sys->current_player_index]->scale, scale, scale, scale);
                HuPrcVSleep();
            }
        }
        MB4Ev_StatusMarkKill(sys->current_player_index);
        player->rev &= ~0x28;
        MBPlayerVibrate(-1, 2);
        MBDiceBlockCreate(sys->current_player_index);
        HuPrcSleep(15);
    }
}

// Stops a controller rumble after one second.
void MB4Ev_VibrateStopProc() {
    void *data;
    s32 i;

    i = 0x3C;
    data = HuPrcCurrentGet()->user_data;

    while (i != 0) {
        HuPrcVSleep();
        i--;
    }

    MBPlayerVibrateObjKill(data);
    omDelPrcObj(NULL);
}

// Poison Mushroom used on a chosen player.
void MB4Ev_ItemNKinoko(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player;
    s32 choice;
    s16 targetPlayer;
    UnkVibrateProcess *vib;
    s16 previousPlayer;
    f32 scale;
    f32 hudScale;

    MBDlgWinInsertCreate(-1, 0x5C01, GwPlayer[0].chr + 0x1C00, GwPlayer[1].chr + 0x1C00,
                         GwPlayer[2].chr + 0x1C00, GwPlayer[3].chr + 0x1C00, 0);
    choice = MB4Ev_ChoiceGet(2, mb4_ComNKinokoTarget);
    MBDlgWinClose();
    MBDlgWinKill();

    if (choice >= MB_MAX_PLAYERS) {
        targetPlayer = func_800EF0D8_shared_board(0);
    } else if (choice < 0) {
        targetPlayer = func_800EF0D8_shared_board(0);
    } else {
        targetPlayer = choice;
    }

    GwSystem.slow_dice_flags |= 1 << targetPlayer;
    player = MBPlayerGet(targetPlayer);

    for (scale = 1.0f, hudScale = 1.0f; scale > 0.0f;) {
        scale -= 0.1f;
        hudScale += 0.07f;
        MBStatusItemScaleSet(loc->current_player_index, MBItemSelNoGet(), scale, hudScale);
        HuPrcVSleep();
    }

    MBStatusItemTPLvlSet(loc->current_player_index, MBItemSelNoGet(), 0);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);

    if (targetPlayer != loc->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBCameraFocusModeSet(2);
        MBCameraFocusStaticPosSet(&player->player_obj->coords);
        MBCameraPos3DSet(&player->player_obj->coords);
        HuPrcVSleep();
        WipeCreateIn(0, 0x10);
        D_800A12D8_main = 1;
        HuPrcSleep(0x10);
    }

    MB4Ev_StatusMarkKill(targetPlayer);
    player->rev = (player->rev & 0x99) | 2;
    MB4Ev_StatusMarkModelCreate(targetPlayer, 0);
    for (scale = 0.0f; scale <= 1.0f; scale += 0.08f) {
        HuVecCopyXYZ(&mb4ev_StatusMarkModel[targetPlayer]->scale, scale, scale, scale);
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&mb4ev_StatusMarkModel[targetPlayer]->scale, 1.0f, 1.0f, 1.0f);

    if (targetPlayer == loc->current_player_index) {
        MBPlayerMotionSet(targetPlayer, 4, 2);
    } else {
        MBMotionSet(MBPlayerGet(targetPlayer)->player_obj, 4, 2);
    }
    CharFXPlay(0x286, GwPlayer[targetPlayer].chr);
    MB4_StatusModelStart(targetPlayer);
    vib = MBPlayerVibrateObjCreate(targetPlayer, 1, 5);
    omAddPrcObj(MB4Ev_VibrateStopProc, 0x4002, 0, 0)->user_data = vib;
    HuPrcSleep(0x14);

    previousPlayer = loc->current_player_index;
    loc->current_player_index = targetPlayer;
    if (player->rev & 0x80) {
        MBDlgWinExec(-1, 0x3A09);
    }
    MBDlgWinExec(-1, 0x3A06);
    loc->current_player_index = previousPlayer;
    if (targetPlayer == (s8)previousPlayer) {
        MBPlayerMotionSet(-1, -1, 2);
    } else {
        MBMotionSet(MBPlayerGet(targetPlayer)->player_obj, -1, 2);
        D_800A12D8_main = 0;
    }

    if (targetPlayer != loc->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(-1)->player_obj->coords);
        HuPrcVSleep();
        WipeCreateIn(0, 0x10);
        HuPrcSleep(0x10);
    }

    if (targetPlayer == loc->current_player_index) {
        GWBoardFlagSet(0x10);
        MBDlgWinExec(-1, 0x3A07);
        for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
            HuVecCopyXYZ(&mb4ev_StatusMarkModel[targetPlayer]->scale, scale, scale, scale);
            HuPrcVSleep();
        }
        HuVecCopyXYZ(&mb4ev_StatusMarkModel[targetPlayer]->scale, 0.0f, 0.0f, 0.0f);
        MB4Ev_StatusMarkKill(loc->current_player_index);
        MBDiceBlockKill(GwSystem.current_player_index);
        MBPlayerVibrate(-1, 2);
        MBDiceBlockCreate(GwSystem.current_player_index);
        HuPrcSleep(0xF);
        GwSystem.slow_dice_flags &= ~(1 << GwSystem.current_player_index);
        player->rev &= ~2;
    }
}

// Start of turn: announces and clears a Reverse Mushroom.
void MB4Ev_RKinokoTurnStart(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    f32 scale;

    if (player->rev & 0x80) {
        if ((player->rev & 0x40) || ((player->rev & 0x10) && !(player->rev & 4))) {
            MBDlgWinExec(-1, 0x421C);
        } else {
            MBDlgWinExec(-1, 0x3A03);
        }
        if (player->rev & 4) {
            if (mb4ev_StatusMarkModel[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb4ev_StatusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB4Ev_StatusMarkKill(loc->current_player_index);
        }
        if (player->rev & 0x10) {
            if (mb4ev_StatusMarkModel[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb4ev_StatusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB4Ev_StatusMarkKill(loc->current_player_index);
        }
        player->rev &= 0xAB;
    }
}

// Item hook 0xD: removes the status with bit 0x10.
void MB4Ev_ItemKoopaRKinoko(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    f32 scale;

    if (player->rev & 0x10) {
        MBDiceBlockKill(loc->current_player_index);
        MBDlgWinExec(-1, 0x421C);
        if (mb4ev_StatusMarkModel[loc->current_player_index] != NULL) {
            for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                HuVecCopyXYZ(&mb4ev_StatusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                HuPrcVSleep();
            }
        }
        MB4Ev_StatusMarkKill(loc->current_player_index);
        player->rev &= 0xAF;
        MBPlayerVibrate(-1, 2);
        MBDiceBlockCreate(loc->current_player_index);
        HuPrcSleep(0xF);
    }
}

// Reverse Mushroom used on a chosen player.
void MB4Ev_ItemRKinoko(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player;
    s32 choice;
    s16 targetPlayer;
    s16 previousPlayer;
    f32 scale;
    f32 hudScale;
    UnkVibrateProcess *vib;

    MBDlgWinInsertCreate(-1, 0x5C01, GwPlayer[0].chr + 0x1C00, GwPlayer[1].chr + 0x1C00,
                         GwPlayer[2].chr + 0x1C00, GwPlayer[3].chr + 0x1C00, 0);
    choice = MB4Ev_ChoiceGet(2, mb4_ComRKinokoTarget);
    MBDlgWinClose();
    MBDlgWinKill();

    if (choice >= MB_MAX_PLAYERS) {
        targetPlayer = func_800EF0D8_shared_board(0);
    } else if (choice < 0) {
        targetPlayer = func_800EF0D8_shared_board(0);
    } else {
        targetPlayer = choice;
    }

    player = MBPlayerGet(targetPlayer);
    player->rev |= 0x80;

    for (scale = 1.0f, hudScale = 1.0f; scale > 0.0f;) {
        scale -= 0.1f;
        hudScale += 0.07f;
        MBStatusItemScaleSet(loc->current_player_index, MBItemSelNoGet(), scale, hudScale);
        HuPrcVSleep();
    }
    MBStatusItemTPLvlSet(loc->current_player_index, MBItemSelNoGet(), 0);

    if (targetPlayer != loc->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBCameraFocusModeSet(2);
        MBCameraFocusStaticPosSet(&player->player_obj->coords);
        MBCameraPos3DSet(&player->player_obj->coords);
        HuPrcVSleep();
        WipeCreateIn(0, 0x10);
        D_800A12D8_main = 1;
        HuPrcSleep(0x10);
    }

    MB4Ev_StatusMarkKill(targetPlayer);
    player->rev = (player->rev & 0x99) | 4;
    MBPlayerVibrate(targetPlayer, 3);
    MB4Ev_StatusMarkModelCreate(targetPlayer, 1);
    for (scale = 0.0f; scale <= 1.0f; scale += 0.08f) {
        HuVecCopyXYZ(&mb4ev_StatusMarkModel[targetPlayer]->scale, scale, scale, scale);
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&mb4ev_StatusMarkModel[targetPlayer]->scale, 1.0f, 1.0f, 1.0f);

    if (targetPlayer == loc->current_player_index) {
        MBPlayerMotionSet(targetPlayer, 4, 2);
    } else {
        MBMotionSet(MBPlayerGet(targetPlayer)->player_obj, 4, 2);
    }
    CharFXPlay(0x286, GwPlayer[targetPlayer].chr);
    vib = MBPlayerVibrateObjCreate(targetPlayer, 1, 5);
    MB4_StatusModelStart(targetPlayer);
    omAddPrcObj(MB4Ev_VibrateStopProc, 0x4002, 0, 0)->user_data = vib;
    HuPrcSleep(0x14);

    previousPlayer = loc->current_player_index;
    loc->current_player_index = targetPlayer;
    if (((previousPlayer == targetPlayer) && (MBDiceTypeGet(previousPlayer) == 3)) ||
        ((GwSystem.slow_dice_flags >> targetPlayer) & 1)) {
        MBDlgWinExec(-1, 0x3A05);
    }
    MBDlgWinExec(-1, 0x3A02);
    loc->current_player_index = previousPlayer;
    if (targetPlayer == (s8)previousPlayer) {
        MBPlayerMotionSet(-1, -1, 2);
    } else {
        MBMotionSet(MBPlayerGet(targetPlayer)->player_obj, -1, 2);
        D_800A12D8_main = 0;
    }

    if (targetPlayer != loc->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(-1)->player_obj->coords);
        HuPrcVSleep();
        WipeCreateIn(0, 0x10);
        HuPrcSleep(0x10);
    }

    if (targetPlayer == loc->current_player_index) {
        MB4Ev_RKinokoTurnStart();
    }
}

// Plunder Chest: takes a random item from another player.
void MB4Ev_ItemRobBox(void) {
    char playerNames[4][16];
    u8 choices[16];
    Object *chest;
    Process *process;
    GW_SYSTEM *system = &GwSystem;
    s32 targetPlayer = 0;
    s32 itemSlot;
    s32 i;
    f32 angle;
    u32 *motion;

    MB4Ev_ItemUseStart();
    chest = MBModelCreate(0x21, NULL);
    Hu3DModelScaleSet(chest->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&chest->coords, &MBPlayerGet(-1)->player_obj->coords);
    Hu3DMotionAttrChange(chest->omObj1->model[0], 2, 1);
    chest->velocity.x = 100.0f;
    HuAudFXPlay(0x142);
    while (chest->velocity.x > 30.0f) {
        chest->velocity.x -= 1.0f;
        HuPrcVSleep();
    }

    if (targetPlayer != 0) {
        for (i = 0; i < 1081; i += 30) {
            angle = sindf((f32)i) / 2.0f + 1.0f;
            HuVecCopyXYZ(&chest->scale, angle, sindf((f32)i) / 2.0f + 1.0f,
                         sindf((f32)i) / 2.0f + 1.0f);
            HuPrcVSleep();
        }
    }

    HuAudFXPlay(0x149);
    Hu3DMotionAttrChange(chest->omObj1->model[0], 1, 0);
    HuPrcSleep(20);

    for (i = 0; i < 4; i++) {
        if (GwSystem.current_player_index == i) {
            playerNames[i][0] = 1;
            choices[i] = 0;
        } else {
            playerNames[i][0] = 8;
            choices[i] = 1;
        }
        func_800E2260_shared_board(i, &playerNames[i][1]);
    }
    choices[4] = 1;
    choices[5] = 1;
    MBDlgWinInsertCreate(-1, 0x5C01, (s32)playerNames[0], (s32)playerNames[1], (s32)playerNames[2],
                         (s32)playerNames[3], 0);
    targetPlayer = MB4Ev_ItemTargetChoiceGet(choices, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    if (targetPlayer == 4) {
        targetPlayer = func_800EF0D8_shared_board(1);
    }

    if (GwPlayer[targetPlayer].itemNo[0] == -1) {
        MBPlayerMotionSet(-1, 3, 0);
        CharFXPlayPlayer(0x286, system->current_player_index);
        HuPrcSleep(60);
        func_800E2260_shared_board(targetPlayer, playerNames[0]);
        MBWinInsertOpen(0x3A0F, playerNames[0], 0, 0, 0, 0);
        MBWinWaitForPlayer(system->current_player_index);
        MBWinCloseKill();
        MBPlayerMotionShiftSet(-1, -1, 0, 10, 2);
        MBModelKill(chest);
        GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] = -1;
        MBItemRemoveEmpty(system->current_player_index);
        return;
    }

    itemSlot = MBItemFindEmpty(targetPlayer);
    if (itemSlot == -1) {
        itemSlot = 3;
    }
    itemSlot = MBRand((f32)itemSlot);
    GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] =
        GwPlayer[targetPlayer].itemNo[itemSlot];
    GwPlayer[targetPlayer].itemNo[itemSlot] = -1;
    MBItemRemoveEmpty(targetPlayer);
    MBPlayerVibrate((s16)targetPlayer, 3);
    if (MBItemSelNoGet() == itemSlot) {
        MBStatusItemTPLvlSet(targetPlayer, MBItemSelNoGet(), 0);
    }
    MBStatusItemSprKill(-1);
    MBStatusItemPosSet(system->current_player_index, MBItemSelNoGet(),
                       mb4ev_RobItemStartPos[system->current_player_index].x,
                       mb4ev_RobItemStartPos[system->current_player_index].y);
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0x100);
    MBStatusItemTPLvlSet(targetPlayer, itemSlot, 0);
    MBStatusItemPriSet(system->current_player_index, MBItemSelNoGet(), 0x4786);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB4Ev_ItemMoveCreate(-1,
                                     mb4ev_RobItemStartPos[system->current_player_index].x,
                                     mb4ev_RobItemStartPos[system->current_player_index].y,
                                     mb4ev_RobItemEndPos[system->current_player_index].x,
                                     mb4ev_RobItemEndPos[system->current_player_index].y, 5));
    HuPrcChildWait();
    CharFXPlayPlayer(0x274, system->current_player_index);
    MBPlayerMotionLoad(system->current_player_index, 5, 0x31);
    MBPlayerMotionSet(-1, 5, 0);
    HuPrcSleep(50);
    MBPlayerMotionShiftSet(system->current_player_index, -1, 0, 10, 2);
    HuPrcSleep(11);
    motion = D_80101734_shared_board[0];
    for (i = 6; i != 0; i--) {
        motion++;
    }
    MBPlayerMotionLoad(system->current_player_index, 5, ((u16 *)motion)[1]);
    MBModelKill(chest);
    MBDlgWinInsertCreate(-1, 0x3A0D, GwPlayer[targetPlayer].chr + 0x1C00,
                         GwPlayer[system->current_player_index].chr + 0x1C00, 0, 0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    MB4Ev_ItemToStatus();
}

// Process: flips in the sprite that tells players to start pressing.
void MB4Ev_ActionTimeSpr(void) {
    void *data;
    s32 spriteId;
    s32 grp;
    s32 count;
    s32 wrapped;
    s32 fading;
    s32 mask;
    s32 clampedAlpha;
    s32 alpha;
    f32 angle;
    f32 speed;

    data = DataRead(0x1300F7);
    spriteId = HuSprResRead(data);
    DataClose(data);
    grp = HuSprGrpCreate(1, 5);
    HuSprResSet(grp, 0, spriteId, 0);
    HuSprAttrReset(grp, 0, 0xFFFF);
    HuSprAttrSet(grp, 0, 0x1008);
    HuSprPriSet(grp, 0, 0x1000);
    HuSprPosSet(grp, 0, 0xA0, 0x5A);

    angle = 0.0f;
    speed = 30.0f;
    count = 0;
    wrapped = 0;

    while (1) {
        if (angle >= 90.0f && wrapped == 0) {
            wrapped = 1;
            count++;
        }
        if (angle >= 360.0f) {
            wrapped = 0;
            angle -= 360.0f;
        }
        if (angle >= 180.0f && angle <= 360.0f) {
            HuSprAttrSet(grp, 0, 2);
        } else {
            HuSprAttrReset(grp, 0, 2);
        }
        HuSprScaleSet(grp, 0, 1.0f, sindf(angle >= 180.0f ? angle - 180.0f : angle));
        if (count >= 2) {
            break;
        }
        HuPrcVSleep();
        angle += speed;
    }

    HuSprAttrReset(grp, 0, 2);
    HuSprScaleSet(grp, 0, 1.0f, 1.0f);
    HuPrcSleep(20);

    angle = 90.0f;
    count = 0;
    fading = 0;
    wrapped = 0;
    alpha = 255;

    while (1) {
        if (angle >= 360.0f && wrapped == 0) {
            wrapped = 1;
            count++;
        }
        if (angle >= 360.0f) {
            wrapped = 0;
            angle -= 360.0f;
        }
        if (fading == 0 && count != 0) {
            if (angle >= 90.0f && angle < 180.0f) {
                fading = 1;
            }
        }
        if (fading != 0) {
            alpha -= 21;
            mask = -(alpha > 0);
            clampedAlpha = mask & alpha;
            alpha = clampedAlpha;
        }
        HuSprAlphaSet(grp, 0, alpha);
        if (count >= 2) {
            break;
        }
        HuPrcVSleep();
        angle += speed;
    }

    HuSprScaleSet(grp, 0, 1.0f, 0.0f);
    HuSprGrpKill(grp);
    HuSprKill(spriteId);
    omDelPrcObj(NULL);
}

// Start the happening banner process.
void MB4_HatenaBannerCreate(void) {
    omAddPrcObj(MB4Ev_ActionTimeSpr, 4096, 0, 0);
}

// Shake the two happening models by moving them a little each frame.
void MB4_HatenaModelShakeMain(omObjData *obj) {
    s32 i;

    if (obj->work[0] == 0) {
        for (i = 0; i < 2; i++) {
            HuVecCopy3F(&mb4ev_HatenaModel[i]->coords, &MBMasuGet(mb4ev_HatenaMasuA[i])->coords);
            mb4ev_HatenaModel[i]->coords.x += MBRand(30.0f) / 10.0f - 1.5f;
        }
    } else {
        for (i = 0; i < 2; i++) {
            HuVecCopy3F(&mb4ev_HatenaModel[i]->coords, &MBMasuGet(mb4ev_HatenaMasuB[i])->coords);
            mb4ev_HatenaModel[i]->coords.x += MBRand(30.0f) / 10.0f - 1.5f;
        }
    }
}

// Happening event: the player picks one of two objects by pressing left or right.
void MB4_HatenaEventA(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    SpaceData *space = MBMasuGet(0x89);
    SpaceData *curSpace = MBMasuGet(MBMasuCurGet());
    s32 playerNo = GwSystem.current_player_index;
    Vec dir;
    Vec focus;
    s32 rockFiles[2] = { 0x130179, 0x13017A };
    Object *models[2];
    Object *effects[2] = { NULL, NULL };
    s32 itemFiles[2] = { 0x13017B, 0x13017C };
    u8 order[2];
    omObjData *shakeObj;
    Unk3 *helpWinL;
    Unk3 *helpWinR;
    s16 win;
    void *vib;
    s32 sel = -1;
    s32 i;
    s32 count;
    f32 speed;
    f32 scale;
    Vec *dst;

    MBDlgWinInsertCreate(0x3E, 0x900, mbCharNameMesTbl[GwPlayer[playerNo].chr], 0, 0, 0, 0);
    dst = &space->coords;
    MBDlgWinNextWait();
    MBDlgWinNextWait();
    MBDlgWinClose();
    MBDlgWinKill();
    MBVecDirGet(&player->player_obj->coords, dst, &dir);
    HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 5));
    HuPrcChildWait();
    MBPlayerMotionSet(playerNo, 0, 2);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, dst, &player->player_obj->coords, 15));
    player->player_obj->velocity.y = 6.0f;
    player->player_obj->velocity.z = -0.75f;
    HuPrcChildWait();
    MBPlayerMotionSet(playerNo, -1, 2);

    space = MBMasuGet(0x7C);
    MBVecDirGet(&player->player_obj->coords, &space->coords, &dir);
    HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 5));
    HuPrcChildWait();
    HuVecCopy3F(&focus, &player->player_obj->coords);
    MBCameraFocusModeSet(4);
    MBCameraFocusVecSet(&focus);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&focus, &space->coords, &focus, 10));
    HuPrcChildWait();
    MBStatusHideAll();

    for (i = 0; i < 2; i++) {
        mb4ev_HatenaModel[i] = MBModelFileCreate(rockFiles[0], -1, 1.0f, 0.0f, NULL);
        Hu3DModelAttrChange(mb4ev_HatenaModel[i]->omObj1->model[0], 0x180, 0);
        Hu3DModelTaskModeSet(mb4ev_HatenaModel[i]->omObj1->model[0], 0x1800);
        Hu3DModelRemakeStatic(mb4ev_HatenaModel[i]->omObj1->model[0]);
        MBModelTempAllocFree(mb4ev_HatenaModel[i]);
        HuVecCopy3F(&mb4ev_HatenaModel[i]->coords, &MBMasuGet(mb4ev_HatenaMasuA[i])->coords);
    }
    shakeObj = omAddObj(0x1000, 0, 0, -1, MB4_HatenaModelShakeMain);
    shakeObj->work[0] = 0;
    MBArrayShuffle(order, 1);
    for (i = 0; i < 2; i++) {
        models[i] = MBModelFileCreate(itemFiles[order[i]], -1, 1.0f, 0.0f, NULL);
        MBModelTempAllocFree(models[i]);
        HuVecCopy3F(&models[i]->coords, &MBMasuGet(mb4ev_HatenaMasuA[i])->coords);
    }
    HuAudFXPlay(0x1A5);
    vib = MBPlayerVibrateObjCreate(-1, 1, 5);
    HuPrcChildLink(HuPrcCurrentGet(), ((Process * (*)(void)) MB4_HatenaBannerCreate)());
    HuPrcSleep(30);
    win = HuWinCreate(0x5A, 0xB4, 0x8C, 0x2A, 0, 0);
    HuWinBGTPLvlSet(win, 0x100);
    HuWinBGColSet(win, 0x8C, 0x3C, 0xC8);
    helpWinL = MBHelpWinCreate(0x18, 0xB6, 1);
    helpWinR = MBHelpWinCreate(0x19, 0xC8, 1);
    HuPrcChildWait();

    count = MBRand(20.0f) + 20;
    for (i = 0; i < count; i++) {
        if (sel == -1) {
            if (!MBPlayerComCheck(-1)) {
                if (D_800D5546_main[GwPlayer[playerNo].pad] & 0x200) {
                    sel = 0;
                } else if (D_800D5546_main[GwPlayer[playerNo].pad] & 0x100) {
                    sel = 1;
                }
            }
            if (sel != -1) {
                HuVecCopy3F(&dir, &MBMasuGet(mb4ev_HatenaMasuA[sel])->coords);
                dir.y = 0;
                MBVecDirGet(&player->player_obj->coords, &dir, &player->player_obj->rot);
                HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &dir, &player->player_obj->coords, 10));
                MBPlayerMotionSet(playerNo, 1, 2);
            }
        }
        HuPrcVSleep();
    }

    speed = 0.5f;
    scale = 1.0f;
    while (models[0]->coords.y >= 20.0f) {
        for (i = 0; i < 2; i++) {
            models[i]->coords.y -= speed;
            HuVecCopyXYZ(&models[i]->scale, scale, scale, scale);
        }
        scale -= 0.01f;
        speed += 0.2f;
        speed >= 2.0f && (speed = 2.0f);
        if (sel == -1) {
            if (MBPlayerComCheck(-1)) {
                if (MBRand(10.0f) == 0) {
                    sel = MBRand(2.0f) != 0;
                }
            } else if (D_800D5546_main[GwPlayer[playerNo].pad] & 0x200) {
                sel = 0;
            } else if (D_800D5546_main[GwPlayer[playerNo].pad] & 0x100) {
                sel = 1;
            }
            if (sel != -1) {
                HuVecCopy3F(&dir, &MBMasuGet(mb4ev_HatenaMasuA[sel])->coords);
                dir.y = 0;
                MBVecDirGet(&player->player_obj->coords, &dir, &player->player_obj->rot);
                HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &dir, &player->player_obj->coords, 10));
                MBPlayerMotionSet(playerNo, 1, 2);
            }
        }
        HuPrcVSleep();
    }

    MBHelpWinKill(helpWinL);
    MBHelpWinKill(helpWinR);
    HuWinKill(win);
    while (models[0]->scale.x > 0.0f) {
        for (i = 0; i < 2; i++) {
            if (sel != i) {
                MBModelDispOff(models[i]);
                if (effects[i] == NULL) {
                    effects[i] = MBModelFileCreate(0xB003C, -1, 2.0f, 0.0f, NULL);
                    MBModelTempAllocFree(effects[i]);
                    HuVecCopy3F(&effects[i]->coords, &models[i]->coords);
                    Hu3DMotionAttrChange(effects[i]->omObj1->model[0], 2, 0);
                    if (sel == -1 && i == 0) {
                        HuAudFXPlay(0x1A8);
                    }
                }
            }
            models[i]->coords.y -= 0.75f;
            HuVecCopyXYZ(&models[i]->scale, scale, scale, scale);
        }
        scale -= 0.075f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        HuPrcVSleep();
    }

    MBPlayerVibrateObjKill(vib);
    for (i = 0; i < 2; i++) {
        if (sel == i) {
            effects[sel] = MBModelFileCreate(0xB003B, -1, 2.0f, 0.0f, NULL);
            Hu3DModelAttrChange(effects[sel]->omObj1->model[0], 0x180, 0);
            Hu3DModelTaskModeSet(effects[sel]->omObj1->model[0], 0x1800);
            Hu3DModelRemakeStatic(effects[sel]->omObj1->model[0]);
            HuVecCopy3F(&effects[sel]->coords, &models[sel]->coords);
            Hu3DMotionAttrChange(effects[sel]->omObj1->model[0], 2, 0);
            HuAudFXPlay(0x1A6);
            MBPlayerVibrate(-1, 3);
        }
    }
    if (effects[0] != NULL) {
        MBModelMotionWait(effects[0]);
    }
    if (effects[1] != NULL) {
        MBModelMotionWait(effects[1]);
    }
    omDelObj(shakeObj);
    for (i = 0; i < 2; i++) {
        MBModelKill(mb4ev_HatenaModel[i]);
        MBModelKill(models[i]);
        if (effects[i] != NULL) {
            MBModelKill(effects[i]);
        }
    }
    MBVecForwardSet(&player->player_obj->rot);

    if (sel == -1) {
        MBDlgWinExec(0x3E, 0x903);
        models[0] = MBModelFileCreate(itemFiles[1], -1, 1.0f, 0.0f, NULL);
        Hu3DModelColorChangeInit(models[0]->omObj1->model[0]);
        HuVecCopy3F(&models[0]->coords, &player->player_obj->coords);
        models[0]->velocity.x = 60.0f;
        models[0]->coords.x += 3.0f;
        HuAudFXPlay(0x19);
        for (i = 0; i < 256; i += 12) {
            Hu3DModelTPLvlSet(models[0]->omObj1->model[0], i);
            HuPrcVSleep();
        }
        Hu3DModelTPLvlSet(models[0]->omObj1->model[0], 255);
        CharFXPlayPlayer(0x274, playerNo);
        MBPlayerMotionSet(playerNo, 5, 0);
        MBModelMotionWait(player->player_obj);
        MBDlgResultWinExec(0x904);
        MBModelKill(models[0]);
        sel = 0;
        order[0] = 1;
    } else {
        CharFXPlayPlayer(0x274, playerNo);
        MBPlayerMotionSet(playerNo, 5, 0);
        MBModelMotionWait(player->player_obj);
        if (order[sel] == 1) {
            MBDlgResultWinExec(0x902);
        } else {
            MBDlgResultWinExec(0x901);
        }
    }

    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&focus, &player->player_obj->coords, &focus, 10));
    HuPrcChildWait();
    MBCameraFocusModeSet(1);
    MBVecDirGet(&player->player_obj->coords, &curSpace->coords, &player->player_obj->rot);
    MBPlayerMotionSet(playerNo, 0, 2);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &curSpace->coords, &player->player_obj->coords, 20));
    player->player_obj->velocity.y = 6.0f;
    player->player_obj->velocity.z = -0.6f;
    HuPrcChildWait();
    MBPlayerMotionSet(playerNo, -1, 2);
    MBVecForwardSet(&dir);
    HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 5));
    HuPrcChildWait();
    MBStatusShowAll();
    if (sel != -1) {
        if (order[sel] == 1) {
            GwSystem.boardData.halfWordBytes[3] = 1;
            GwSystem.cur_player_used_item = 1;
        } else {
            MBCoinChangeCreate(playerNo, 5);
            MBCoinTakeCreate(playerNo, 5);
            HuPrcSleep(30);
        }
    }
}

// Second happening event, with the same kind of choice.
void MB4_HatenaEventB(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    SpaceData *space = MBMasuGet(0x8A);
    SpaceData *curSpace = MBMasuGet(MBMasuCurGet());
    s32 playerNo = GwSystem.current_player_index;
    Vec dir;
    Vec focus;
    s32 rockFiles[2] = { 0x130179, 0x13017A };
    Object *models[2];
    Object *effects[2] = { NULL, NULL };
    s32 itemFiles[2] = { 0x13017D, 0x13017E };
    u8 order[2];
    omObjData *shakeObj;
    Unk3 *helpWinL;
    Unk3 *helpWinR;
    s16 win;
    void *vib;
    s32 sel = -1;
    s32 i;
    s32 count;
    f32 speed;
    f32 scale;
    Vec *dst;

    MBDlgWinInsertCreate(0x3F, 0x905, mbCharNameMesTbl[GwPlayer[playerNo].chr], 0, 0, 0, 0);
    dst = &space->coords;
    MBDlgWinNextWait();
    MBDlgWinNextWait();
    MBDlgWinClose();
    MBDlgWinKill();
    MBVecDirGet(&player->player_obj->coords, dst, &dir);
    HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 5));
    HuPrcChildWait();
    MBPlayerMotionSet(playerNo, 0, 2);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, dst, &player->player_obj->coords, 15));
    player->player_obj->velocity.y = 6.0f;
    player->player_obj->velocity.z = -0.75f;
    HuPrcChildWait();
    MBPlayerMotionSet(playerNo, -1, 2);

    space = MBMasuGet(0x7E);
    MBVecDirGet(&player->player_obj->coords, &space->coords, &dir);
    HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 5));
    HuPrcChildWait();
    HuVecCopy3F(&focus, &player->player_obj->coords);
    MBCameraFocusModeSet(4);
    MBCameraFocusVecSet(&focus);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&focus, &space->coords, &focus, 10));
    HuPrcChildWait();
    MBStatusHideAll();

    for (i = 0; i < 2; i++) {
        mb4ev_HatenaModel[i] = MBModelFileCreate(rockFiles[1], -1, 1.0f, 0.0f, NULL);
        Hu3DModelAttrChange(mb4ev_HatenaModel[i]->omObj1->model[0], 0x180, 0);
        Hu3DModelTaskModeSet(mb4ev_HatenaModel[i]->omObj1->model[0], 0x1800);
        Hu3DModelRemakeStatic(mb4ev_HatenaModel[i]->omObj1->model[0]);
        MBModelTempAllocFree(mb4ev_HatenaModel[i]);
        HuVecCopy3F(&mb4ev_HatenaModel[i]->coords, &MBMasuGet(mb4ev_HatenaMasuB[i])->coords);
    }
    shakeObj = omAddObj(0x1000, 0, 0, -1, MB4_HatenaModelShakeMain);
    shakeObj->work[0] = 1;
    MBArrayShuffle(order, 1);
    for (i = 0; i < 2; i++) {
        models[i] = MBModelFileCreate(itemFiles[order[i]], -1, 1.0f, 0.0f, NULL);
        MBModelTempAllocFree(models[i]);
        HuVecCopy3F(&models[i]->coords, &MBMasuGet(mb4ev_HatenaMasuB[i])->coords);
    }
    HuAudFXPlay(0x1A5);
    vib = MBPlayerVibrateObjCreate(-1, 1, 5);
    HuPrcChildLink(HuPrcCurrentGet(), ((Process * (*)(void)) MB4_HatenaBannerCreate)());
    HuPrcSleep(30);
    win = HuWinCreate(0x5A, 0xB4, 0x8C, 0x2A, 0, 0);
    HuWinBGTPLvlSet(win, 0x100);
    HuWinBGColSet(win, 0x8C, 0x3C, 0xC8);
    helpWinL = MBHelpWinCreate(0x18, 0xB6, 1);
    helpWinR = MBHelpWinCreate(0x19, 0xC8, 1);
    HuPrcChildWait();

    count = MBRand(20.0f) + 20;
    for (i = 0; i < count; i++) {
        if (sel == -1) {
            if (!MBPlayerComCheck(-1)) {
                if (D_800D5546_main[GwPlayer[playerNo].pad] & 0x200) {
                    sel = 0;
                } else if (D_800D5546_main[GwPlayer[playerNo].pad] & 0x100) {
                    sel = 1;
                }
            }
            if (sel != -1) {
                HuVecCopy3F(&dir, &MBMasuGet(mb4ev_HatenaMasuB[sel])->coords);
                dir.y = 0;
                MBVecDirGet(&player->player_obj->coords, &dir, &player->player_obj->rot);
                HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &dir, &player->player_obj->coords, 10));
                MBPlayerMotionSet(playerNo, 1, 2);
            }
        }
        HuPrcVSleep();
    }

    speed = 0.5f;
    scale = 1.0f;
    while (models[0]->coords.y >= 20.0f) {
        for (i = 0; i < 2; i++) {
            models[i]->coords.y -= speed;
            HuVecCopyXYZ(&models[i]->scale, scale, scale, scale);
        }
        scale -= 0.01f;
        speed += 0.2f;
        speed >= 2.0f && (speed = 2.0f);
        if (sel == -1) {
            if (MBPlayerComCheck(-1)) {
                if (MBRand(10.0f) == 0) {
                    sel = MBRand(2.0f) != 0;
                }
            } else if (D_800D5546_main[GwPlayer[playerNo].pad] & 0x200) {
                sel = 0;
            } else if (D_800D5546_main[GwPlayer[playerNo].pad] & 0x100) {
                sel = 1;
            }
            if (sel != -1) {
                HuVecCopy3F(&dir, &MBMasuGet(mb4ev_HatenaMasuB[sel])->coords);
                dir.y = 0;
                MBVecDirGet(&player->player_obj->coords, &dir, &player->player_obj->rot);
                HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &dir, &player->player_obj->coords, 10));
                MBPlayerMotionSet(playerNo, 1, 2);
            }
        }
        HuPrcVSleep();
    }

    MBHelpWinKill(helpWinL);
    MBHelpWinKill(helpWinR);
    HuWinKill(win);
    while (models[0]->scale.x > 0.0f) {
        for (i = 0; i < 2; i++) {
            if (sel != i) {
                MBModelDispOff(models[i]);
                if (effects[i] == NULL) {
                    effects[i] = MBModelFileCreate(0xB003C, -1, 2.0f, 0.0f, NULL);
                    MBModelTempAllocFree(effects[i]);
                    HuVecCopy3F(&effects[i]->coords, &models[i]->coords);
                    Hu3DMotionAttrChange(effects[i]->omObj1->model[0], 2, 0);
                    if (sel == -1 && i == 0) {
                        HuAudFXPlay(0x1A8);
                    }
                }
            }
            models[i]->coords.y -= 0.75f;
            HuVecCopyXYZ(&models[i]->scale, scale, scale, scale);
        }
        scale -= 0.075f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        HuPrcVSleep();
    }

    MBPlayerVibrateObjKill(vib);
    for (i = 0; i < 2; i++) {
        if (sel == i) {
            effects[sel] = MBModelFileCreate(0xB003B, -1, 2.0f, 0.0f, NULL);
            Hu3DModelAttrChange(effects[sel]->omObj1->model[0], 0x180, 0);
            Hu3DModelTaskModeSet(effects[sel]->omObj1->model[0], 0x1800);
            Hu3DModelRemakeStatic(effects[sel]->omObj1->model[0]);
            HuVecCopy3F(&effects[sel]->coords, &models[sel]->coords);
            Hu3DMotionAttrChange(effects[sel]->omObj1->model[0], 2, 0);
            HuAudFXPlay(0x1A7);
            MBPlayerVibrate(-1, 3);
        }
    }
    if (effects[0] != NULL) {
        MBModelMotionWait(effects[0]);
    }
    if (effects[1] != NULL) {
        MBModelMotionWait(effects[1]);
    }
    omDelObj(shakeObj);
    for (i = 0; i < 2; i++) {
        MBModelKill(mb4ev_HatenaModel[i]);
        MBModelKill(models[i]);
        if (effects[i] != NULL) {
            MBModelKill(effects[i]);
        }
    }
    MBVecForwardSet(&player->player_obj->rot);

    if (sel == -1) {
        MBDlgWinExec(0x3F, 0x908);
        models[0] = MBModelFileCreate(itemFiles[1], -1, 1.0f, 0.0f, NULL);
        Hu3DModelColorChangeInit(models[0]->omObj1->model[0]);
        HuVecCopy3F(&models[0]->coords, &player->player_obj->coords);
        models[0]->velocity.x = 60.0f;
        models[0]->coords.x += 3.0f;
        HuAudFXPlay(0x19);
        for (i = 0; i < 256; i += 12) {
            Hu3DModelTPLvlSet(models[0]->omObj1->model[0], i);
            HuPrcVSleep();
        }
        Hu3DModelTPLvlSet(models[0]->omObj1->model[0], 255);
        CharFXPlayPlayer(0x286, playerNo);
        MBPlayerMotionSet(playerNo, 3, 0);
        MBModelMotionWait(player->player_obj);
        MBDlgResultWinExec(0x909);
        MBModelKill(models[0]);
        sel = 0;
        order[0] = 1;
    } else {
        CharFXPlayPlayer(0x286, playerNo);
        MBPlayerMotionSet(playerNo, 3, 0);
        MBModelMotionWait(player->player_obj);
        if (order[sel] == 1) {
            MBDlgResultWinExec(0x907);
        } else {
            MBDlgResultWinExec(0x906);
        }
    }

    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&focus, &player->player_obj->coords, &focus, 10));
    HuPrcChildWait();
    MBCameraFocusModeSet(1);
    MBVecDirGet(&player->player_obj->coords, &curSpace->coords, &player->player_obj->rot);
    MBPlayerMotionSet(playerNo, 0, 2);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &curSpace->coords, &player->player_obj->coords, 20));
    player->player_obj->velocity.y = 6.0f;
    player->player_obj->velocity.z = -0.6f;
    HuPrcChildWait();
    MBPlayerMotionSet(playerNo, -1, 2);
    MBVecForwardSet(&dir);
    HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 5));
    HuPrcChildWait();
    MBStatusShowAll();
    if (sel != -1) {
        if (order[sel] == 1) {
            GwSystem.boardData.halfWordBytes[3] = 1;
            GwSystem.cur_player_used_item = 1;
            GwSystem.boardData.halfWordBytes[4] = 1;
            player->rev |= 0x80;
            MBDiceTypeNextSet(MBPlayerTurnGet(), 1);
        } else {
            MBCoinChangeCreate(playerNo, -5);
            MBCoinTakeCreate(playerNo, -5);
            HuPrcSleep(30);
        }
    }
}

// Animates the switch and turns arrow sign `index`, or all three signs if it is -1.
// For all three, `mode` picks how the result message is shown.
void MB4_ArrowChangeExec(s32 index, s32 mode) {
    s16 spaces[3] = { 0x81, 0x83, 0x82 };
    Object *effect;
    Object *switchObj;
    omObjData *arrow;
    SpaceData *space;
    f32 base;
    f32 angle;
    s32 played = 0;
    s32 i;

    effect = MBModelFileCreate(0x130178, -1, 1.0f, 0.0f, NULL);
    Hu3DModelTaskModeSet(effect->omObj1->model[0], 0);
    Hu3DModelAttrChange(effect->omObj1->model[0], 0x80000, 0x80000);
    Hu3DModelRemakeStatic(effect->omObj1->model[0]);
    MBModelTempAllocFree(effect);
    if (index == -1) {
        space = MBMasuGet(spaces[0]);
        arrow = mb4_ArrowSignModel[0];
    } else {
        space = MBMasuGet(spaces[index]);
        arrow = mb4_ArrowSignModel[index];
    }
    HuVecCopy3F(&effect->coords, &space->coords);
    switchObj = MBModelFileCreate(0xA0156, -1, 0.9f, 0.0f, NULL);
    HuVecCopyXYZ(&switchObj->scale, 1.8f, 1.8f, 1.8f);
    MBModelTempAllocFree(switchObj);
    HuVecCopy3F(&switchObj->coords, &space->coords);
    switchObj->velocity.x = -30.0f;
    HuAudFXPlay(0x1A2);
    for (angle = 0.0f; angle <= 135.0f; angle += 15.0f) {
        switchObj->velocity.x = sindf(angle) * 35.0f - 30.0f;
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    angle = base = MBVecAngleGet(&arrow->trans);
    for (i = 0; i <= 360; i += 20) {
        sincosdf(i, &HmfModelData[switchObj->omObj1->model[0]].mtx[8], &HmfModelData[switchObj->omObj1->model[0]].mtx[10]);
        HmfModelData[switchObj->omObj1->model[0]].mtx[2] = -HmfModelData[switchObj->omObj1->model[0]].mtx[8];
        HmfModelData[switchObj->omObj1->model[0]].mtx[0] = HmfModelData[switchObj->omObj1->model[0]].mtx[10];
        HmfModelData[switchObj->omObj1->model[0]].mtx[1] = HmfModelData[switchObj->omObj1->model[0]].mtx[3] = HmfModelData[switchObj->omObj1->model[0]].mtx[4] = HmfModelData[switchObj->omObj1->model[0]].mtx[6] = HmfModelData[switchObj->omObj1->model[0]].mtx[7] = HmfModelData[switchObj->omObj1->model[0]].mtx[9] = HmfModelData[switchObj->omObj1->model[0]].mtx[11] = HmfModelData[switchObj->omObj1->model[0]].mtx[12] = HmfModelData[switchObj->omObj1->model[0]].mtx[13] = HmfModelData[switchObj->omObj1->model[0]].mtx[14] = 0.0f;
        HmfModelData[switchObj->omObj1->model[0]].mtx[5] = HmfModelData[switchObj->omObj1->model[0]].mtx[15] = 1.0f;
        if (i > 180) {
            angle -= 20.0f;
            if (played == 0) {
                HuAudFXPlay(0x1A4);
                played = 1;
            }
        }
        arrow->trans.x = sindf(angle);
        arrow->trans.z = cosdf(angle);
        HuPrcVSleep();
    }
    while (angle >= base - 180.0f) {
        arrow->trans.x = sindf(angle);
        arrow->trans.z = cosdf(angle);
        HuPrcVSleep();
        angle -= 20.0f;
    }
    HuAudFXPlay(0x1A3);
    for (angle = 135.0f; angle >= 0.0f; angle -= 20.0f) {
        switchObj->velocity.x = sindf(angle) * 25.0f - 20.0f;
        HuPrcVSleep();
    }
    MBModelKill(switchObj);
    MBModelKill(effect);
    HuPrcSleep(5);
    if (index == -1) {
        for (i = 0; i < 3; i++) {
            GwSystem.boardData.halfWordBytes[mb4ev_ArrowSignFlag[i]] ^= 1;
        }
        MB4_ArrowSignUpdate();
        if (mode == 0) {
            MBDlgResultWinExec(0xB03);
        } else {
            MBDlgWinExecAny(-1, 0xB05);
        }
    } else {
        GwSystem.boardData.halfWordBytes[mb4ev_ArrowSignFlag[index]] ^= 1;
        MB4_ArrowSignUpdate();
        MBDlgResultWinExec(0xA00);
    }
}

void MB4_ArrowChangeExec(s32, s32);

// Happening space that changes the arrows.
void MB4_ArrowHatenaExec(s32 index) {
    Vec pos;
    SpaceData *space = MBMasuGet(mb4ev_ArrowSignMasu[index]);
    GW_PLAYER *player = MBPlayerGet(-1);

    HuVecCopy3F(&pos, &player->player_obj->coords);
    MBCameraFocusModeSet(4);
    MBCameraFocusVecSet(&pos);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&pos, &space->coords, &pos, 15));
    HuPrcChildWait();
    MB4_ArrowChangeExec(index, 0);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&pos, &player->player_obj->coords, &pos, 10));
    HuPrcChildWait();
    MBCameraFocusModeSet(1);
}

// Pay 5 coins to turn an arrow sign.
void MB4_ArrowPayEvent(void) {
    SpaceData *masu = MBMasuGet(mb4ev_ArrowSignMasu[0]);
    s32 cur = MBMasuCurGet();
    GW_SYSTEM *system = &GwSystem;
    s32 *tree;
    s32 sel;

    if (cur == 0x73) {
        tree = mb4ev_ArrowTreeA;
        cur = 0x7F;
    } else {
        tree = mb4ev_ArrowTreeB;
        cur = 0x80;
    }
    MBDiceNumberKill(system->current_player_index);
    MBPlayerMotionSet(-1, -1, 2);
    MBPlayerTurnMasu(-1, 8, cur);
    HuPrcSleep(8);
    if (GwPlayer[system->current_player_index].coin < 5) {
        MBDlgWinExec(0x3D, 0xB01);
    } else {
    choiceLoop:
        MBDlgWinInsertCreate(0x3D, 0xB00, 0, 0, 0, 0, 0);
        sel = MB4Ev_ChoiceGet((s32)tree, 0);
        MBDlgWinClose();
        MBDlgWinKill();
        switch (sel) {
            case 0:
                MBCoinChangeCreate(system->current_player_index, -5);
                MBCoinTakeCreate(system->current_player_index, -5);
                HuPrcSleep(30);
                MBDlgWinExec(0x3D, 0xB02);
                WipeCreateOut(11, 16);
                while (WipeStatGet() != 0) {
                    HuPrcVSleep();
                }
                MBCameraFocusModeSet(0);
                MBCameraPosWarp(&masu->coords, 0);
                HuPrcSleep(5);
                WipeCreateIn(11, 16);
                while (WipeStatGet() != 0) {
                    HuPrcVSleep();
                }
                MB4_ArrowChangeExec(-1, 0);
                WipeCreateOut(11, 16);
                while (WipeStatGet() != 0) {
                    HuPrcVSleep();
                }
                MBCameraFocusModeSet(1);
                HuPrcSleep(5);
                WipeCreateIn(11, 16);
                while (WipeStatGet() != 0) {
                    HuPrcVSleep();
                }
                break;
            case 1:
                MBDlgWinExec(0x3D, 0xB04);
                break;
            default:
                MB4_MapScroll();
                goto choiceLoop;
        }
    }
    MBDiceNumberDisp(system->current_player_index);
    HuPrcSleep(10);
}

// Happening space: starts the event that belongs to the space the player is on.
void MB4_HatenaEvent(void) {
    GW_PLAYER *curPlayer;
    s16 curPlayerSpace;

    curPlayer = MBPlayerGet(CUR_PLAYER);
    curPlayerSpace = MBMasuLinkMasuIdGet(curPlayer->clink, curPlayer->cidx);
    HuPrcSleep(8);
    switch (curPlayerSpace) {
        // spaces of the first and second events, then of the three arrow signs
        case 0x3F:
        case 0x49:
        case 0x4A:
            MB4_HatenaEventA();
            break;
        case 0x1F:
        case 0x21:
        case 0x22:
            MB4_HatenaEventB();
            break;
        case 0x4F:
            MB4_ArrowHatenaExec(0);
            break;
        case 0xC:
            MB4_ArrowHatenaExec(1);
            break;
        case 0x3B:
            MB4_ArrowHatenaExec(2);
            break;
    }
    omDelPrcObj(NULL);
}

void MB4_ArrowChangeExec(s32, s32);

// Switch the direction of an arrow.
void MB4_ArrowChangeEvent(void) {
    Vec pos;
    SpaceData *space = MBMasuGet(mb4ev_ArrowSignMasu[0]);

    if (GwSystem.current_turn >= 2) {
        HuVecCopy3F(&pos, &space->coords);
        MBCameraFocusModeSet(4);
        MBCameraFocusVecSet(&pos);
        HuPrcSleep(2);
        MBPlayerPosFixSet(0, 1);
        MBPlayerPosFixSet(1, 1);
        MBPlayerPosFixSet(2, 1);
        MBPlayerPosFixSet(3, 1);
        HuPrcChildLink(HuPrcCurrentGet(), MBScissorWipeIn());
        HuPrcChildWait();
        MB4_ArrowChangeExec(-1, 1);
        HuPrcChildLink(HuPrcCurrentGet(), MBScissorWipeOut());
        HuPrcChildWait();
        MBCameraFocusModeSet(1);
        HuPrcSleep(5);
    }
}

// Entry 4: sets up the board and shows the star.
void MB4Ev_OpStarMapView() {
    Hu3DCamInit(2);
    CameraScissorSet(1, &mb4_OpCameraScissor);
    MB4_ObjectSetup();
    MBStart(2);
    omAddPrcObj(MB4Ev_StarMapView, 0x1005, 0x1000, 0);
}

// Computer player: picks who gets the Poison Mushroom.
s32 MB4_ComNKinokoTargetGet(void) {
    s32 i;
    DecisionTreeNonLeafNode *data;
    GW_SYSTEM *loc = &GwSystem;

    data = mb4_ComNKinokoTargetTrees[loc->star_spawn_indices[loc->current_star_spawn]];
    MBComTargetPlayerSet(loc->current_player_index);
    if (MBComTreeExec(mb4_ComNKinokoSelfTree) == 0) {
        return loc->current_player_index;
    }
    for (i = 0; i < 4; i++) {
        if (i != loc->current_player_index) {
            MBComTargetPlayerSet(i);
            if (MBComTreeExec(data) == 0) {
                return i;
            }
        }
    }
    MBRand(4.0f);
}

// Computer player: picks who gets the Reverse Mushroom.
s32 MB4_ComRKinokoTargetGet(void) {
    s32 i;
    DecisionTreeNonLeafNode *data1;
    DecisionTreeNonLeafNode *data2;
    GW_SYSTEM *loc = &GwSystem;

    data1 = mb4_ComRKinokoSelfTrees[loc->star_spawn_indices[loc->current_star_spawn]];
    data2 = mb4_ComRKinokoTargetTrees[loc->star_spawn_indices[loc->current_star_spawn]];
    MBComTargetPlayerSet(loc->current_player_index);
    if (MBComTreeExec(data1) == 0) {
        return loc->current_player_index;
    }
    for (i = 0; i < 4; i++) {
        if (i != loc->current_player_index) {
            MBComTargetPlayerSet(i);
            if (MBComTreeExec(data2) == 0) {
                return i;
            }
        }
    }
    MBRand(4.0f);
}

// Computer player: returns 1 if it holds at least as many items as there are turns left.
s32 MB4_ComItemUseUrgent() {
    s32 turnsLeft;
    s32 freeSlot;
    GW_SYSTEM *loc;
    loc = &GwSystem;

    turnsLeft = loc->total_turns - loc->current_turn + 1;

    freeSlot = MBItemFindEmpty(-1);
    if (freeSlot == -1) {
        freeSlot = 3;
    }

    return (freeSlot < turnsLeft) ? 0 : 1;
}

// When another player holds a Plunder Chest or Barter Box, returns 0 with a chance set
// by that player's difficulty, else 1.
s32 MB4_ComThiefItemCheck(s32 baseOdds, s32 oddsPerLevel) {
    s32 result = 1;
    s32 i;

    for (i = 0; i < 4; i++) {
        s32 j;

        if (i == GwSystem.current_player_index) {
            continue;
        }
        for (j = 0; j < 3; j++) {
            if (GwPlayer[i].itemNo[j] == ITEM_PLUNDER_CHEST || GwPlayer[i].itemNo[j] == ITEM_BARTER_BOX) {
                break;
            }
        }
        if (j < 3) {
            break;
        }
    }
    if (i < 4) {
        result &= -!MBRandCheck100((s8)(baseOdds + oddsPerLevel * GwPlayer[i].cpu_difficulty));
    }
    return result;
}

extern DecisionTreeNonLeafNode mb4_ComGoldKinokoTree[];
extern DecisionTreeNonLeafNode mb4_ComKSuitTree[];
extern DecisionTreeNonLeafNode mb4_ComWarpBlockTree[];
extern DecisionTreeNonLeafNode mb4_ComNKinokoTree[];
extern DecisionTreeNonLeafNode mb4_ComRKinokoTree[];
extern s32 D_80100FA8_shared_board[];
extern DecisionTreeNonLeafNode mb4_ComMagicLampTree[];
extern DecisionTreeNonLeafNode mb4_ComLuckyLampTree[];
extern s32 D_80100FF4_shared_board[];

// Computer player: returns the item slot to use, or -1.
s32 MB4_ComItemDecide(void) {
    s32 curPlayer = MBPlayerTurnGet();
    GW_SYSTEM *loc = &GwSystem;
    s32 results[3];
    s32 item;
    s32 i;
    s32 j;
    s32 count;
    s32 best;
    s32 slot;

    if (GwSystem.cur_player_used_item & 1) {
        return -1;
    }
    for (slot = 0; slot < 3; slot++) {
        results[slot] = -1;
        item = GwPlayer[curPlayer].itemNo[slot];
        switch (item) {
            case ITEM_NONE:
                continue;
            case ITEM_SKELETON_KEY:
            case ITEM_BOO_REPELLENT:
            case ITEM_KOOPA_KARD:
                for (i = 0, count = 0; i < 3; i++) {
                    if (GwPlayer[curPlayer].itemNo[i] == item) {
                        count++;
                    }
                }
                if (count < 2) {
                    continue;
                }
                break;
            case ITEM_WACKY_WATCH:
                if (loc->total_turns == loc->current_turn) {
                    if (MBPlayerStealRankGet(loc->current_player_index) != 0) {
                        break;
                    }
                }
                if (loc->total_turns - loc->current_turn < 6) {
                    continue;
                }
                if (MBPlayerStealRankGet(loc->current_player_index) == 0) {
                    break;
                }
                continue;
            case ITEM_MUSHROOM:
            case ITEM_LUCKY_CHARM:
                if (MB4_ComItemUseUrgent() != 0) {
                    break;
                }
                if (MBRandCheck100(80) == 0) {
                    continue;
                }
                break;
            case ITEM_BOWSER_PHONE:
                if (GwPlayer[curPlayer].coin == 0) {
                    break;
                }
                for (i = 0; i < 4; i++) {
                    if (i != curPlayer && GwPlayer[i].coin == 0) {
                        break;
                    }
                }
                if (i >= 4) {
                    break;
                }
                if (MBRandCheck100(70) != 0 && MB4_ComItemUseUrgent() == 0) {
                    continue;
                }
                break;
            case ITEM_GOLDEN_MUSHROOM:
                if (MB4_ComItemUseUrgent() != 0) {
                    break;
                }
                if (MBComTreeExec(mb4_ComGoldKinokoTree) != 0) {
                    continue;
                }
                break;
            case ITEM_BOWSER_SUIT:
                if (MB4_ComItemUseUrgent() != 0) {
                    break;
                }
                if (MBComTreeExec(mb4_ComKSuitTree) != 0) {
                    continue;
                }
                break;
            case ITEM_WARP_BLOCK:
                if (MBComTreeExec(mb4_ComWarpBlockTree) != 0) {
                    continue;
                }
                break;
            case ITEM_POISON_MUSHROOM:
                if (MBComTreeExec(mb4_ComNKinokoTree) == 0) {
                    s32 target = MB4_ComNKinokoTargetGet();

                    mb4_ComNKinokoTarget = target;
                    if ((GwSystem.slow_dice_flags >> target) & 1) {
                        continue;
                    }
                    break;
                }
                continue;
            case ITEM_REVERSE_MUSHROOM:
                if (MBComTreeExec(mb4_ComRKinokoTree) == 0) {
                    s32 target = MB4_ComRKinokoTargetGet();

                    mb4_ComRKinokoTarget = target;
                    if (GwPlayer[target].rev & 0x80) {
                        continue;
                    }
                    break;
                }
                continue;
            case ITEM_PLUNDER_CHEST:
                for (i = 0, best = 0, mb4_ComPlunderTarget = -1; i < 4; i++) {
                    if (i != curPlayer) {
                        for (j = 0; j < 3; j++) {
                            s8 it = GwPlayer[i].itemNo[j];

                            if (it != -1) {
                                if (best < D_80100FA8_shared_board[it]) {
                                    best = D_80100FA8_shared_board[it];
                                    mb4_ComPlunderTarget = i;
                                }
                            }
                        }
                    }
                }
                if (mb4_ComPlunderTarget == -1) {
                    continue;
                }
                if (best >= 4) {
                    break;
                }
                if (MBRandCheck100(5) == 0) {
                    continue;
                }
                break;
            case ITEM_BARTER_BOX:
                for (i = 0, best = 0; i < 3; i++) {
                    if (i != slot) {
                        s8 it = GwPlayer[loc->current_player_index].itemNo[i];

                        if (it != -1) {
                            best += D_80100FA8_shared_board[it];
                        }
                    }
                }
                for (i = 0, mb4_ComBarterTarget = -1; i < 4; i++) {
                    if (i != curPlayer) {
                        count = 0;
                        for (j = 0; j < 3; j++) {
                            s8 it = GwPlayer[i].itemNo[j];

                            if (it != -1) {
                                count += D_80100FA8_shared_board[it];
                            }
                        }
                        if (best < count) {
                            mb4_ComBarterTarget = i;
                            best = count;
                        }
                    }
                }
                if (mb4_ComBarterTarget == -1) {
                    continue;
                }
                break;
            case ITEM_BOO_BELL:
                if (MB4_ComThiefItemCheck(0x32, 0xA) == 0) {
                    break;
                }
                if (GwPlayer[curPlayer].coin < 5) {
                    continue;
                }
                break;
            case ITEM_CELLULAR_SHOPPER:
                if (loc->total_turns == loc->current_turn) {
                    continue;
                }
                if (GwPlayer[curPlayer].coin < 5) {
                    continue;
                }
                break;
            case ITEM_MAGIC_LAMP:
                if (MB4_ComThiefItemCheck(0x3C, 0xA) == 0) {
                    break;
                }
                if (GwPlayer[curPlayer].coin < 20) {
                    continue;
                }
                if (MBComTreeExec(mb4_ComMagicLampTree) != 0) {
                    continue;
                }
                break;
            case ITEM_DUEL_GLOVE:
                if (GwPlayer[curPlayer].coin < 10 && MB4_ComItemUseUrgent() == 0) {
                    continue;
                }
                break;
            case ITEM_LUCKY_LAMP:
                if (MBComTreeExec(mb4_ComLuckyLampTree) != 0) {
                    continue;
                }
                break;
        }
        results[slot] = GwPlayer[curPlayer].itemNo[slot];
    }
    slot = 0;
    i = 0;
    for (j = 0; j < 3; j++) {
        item = results[j];
        if (item == -1) {
            continue;
        }
        if (loc->total_turns == loc->current_turn) {
            if (item == ITEM_WACKY_WATCH) {
                return j;
            }
        }
        if (slot < D_80100FF4_shared_board[results[j]]) {
            i = j;
            slot = D_80100FF4_shared_board[results[j]];
        }
    }
    if (slot == 0) {
        return -1;
    }
    return i;
}

// Computer player: picks what to buy.
s32 MB4_ComShopItemCalc(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    s32 found;
    s32 i;
    u32 flag = 1;

    for (i = 0; i < 16; i++) {
        u8 val = mb4_ComShopItemPrio[player->chr][i];

        found = MB4Ev_ShopItemIndexGet(val);
        if (found == -1) {
            continue;
        }
        if (D_80100F94_shared_board[val] + 20 > GwPlayer[loc->current_player_index].coin) {
            continue;
        }
        if (MBRandCheck100(mb4_ComShopItemOdds[player->chr][i]) != 0) {
            break;
        }
    }
    if (i == 16) {
        found = -1;
    }

    if (found != -1) {
        if (MB4Ev_ShopItemIndexGet(0xE) == found) {
            return found + 1;
        }
        if (MB4Ev_ShopItemIndexGet(0xB) == found && D_80100F94_shared_board[0xB] + 50 <= GwPlayer[loc->current_player_index].coin) {
            return found + 1;
        }
        if (MB4Ev_ShopItemIndexGet(0x4) == found && MBItemFind(loc->current_player_index, 0x4) != -1) {
            found = -1;
            flag = 0;
        }
    }

    if (MBComTreeExec(mb4_ComShopKeyTree[mb4ev_ShopSide]) == 0 && GwPlayer[loc->current_player_index].coin >= D_80100F94_shared_board[1]) {
        s32 route = MB4Ev_ShopItemIndexGet(1);

        if (route != -1) {
            return route + 1;
        }
    }
    if (found != -1) {
        return found + 1;
    }

    i = MBComTreeExec(mb4_ComShopExtraTree[mb4ev_ShopSide]);
    if (i == 0) {
        for (; i < 16; i++) {
            u8 val = mb4_ComShopItemPrio[player->chr][i];

            if (val == 4 && flag == 0) {
                continue;
            }
            found = MB4Ev_ShopItemIndexGet(val);
            if (found == -1) {
                continue;
            }
            if (D_80100F94_shared_board[val] > GwPlayer[loc->current_player_index].coin) {
                continue;
            }
            if (MBRandCheck100(mb4_ComShopItemOdds[player->chr][i]) != 0) {
                return found + 1;
            }
        }
    }

    found = MB4Ev_ShopItemIndexGet(0);
    if (found != -1) {
        return found + 1;
    }
    mb4_ComShopLeaveF = 1;
    return MB4_ShopItemNumGet() + 2;
}

// Computer player: answers the shop question.
s32 MB4_ComShopConfirm(void) {
    if (mb4_ComShopLeaveF != 0) {
        mb4_ComShopLeaveF = 0;
        return 2;
    }
    return MBComTreeExec(mb4_ComShopEnterTree[mb4ev_ShopSide]) + 1;
}
