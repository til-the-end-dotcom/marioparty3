#include "ChillyWaters.h"
#include "../ovl_80_shared_board/FA250.h"
#include "../ovl_80_shared_board/ECA50.h"
#include "../ovl_80_shared_board/1006F0.h"
#include "../ovl_80_shared_board/F5E80.h"
#include "../ovl_80_shared_board/113750.h"
#include "../ovl_80_shared_board/101840.h"
#include "../ovl_80_shared_board/10C230.h"
#include "../ovl_80_shared_board/105D50.h"
#include "../ovl_80_shared_board/113520.h"
#include "../ovl_80_shared_board/F5B90.h"
#include "../ovl_80_shared_board/EC3B0.h"
#include "../ovl_80_shared_board/EDDB0.h"
#include "../ovl_80_shared_board/EB2F0.h"
#include "../ovl_80_shared_board/EE660.h"
#include "../ovl_80_shared_board/FFB10.h"
#include "../ovl_80_shared_board/106A50.h"
#include "../ovl_80_shared_board/F5070.h"
#include "../ovl_80_shared_board/F9DE0.h"
#include "../ovl_80_shared_board/EA790.h"
#include "../ovl_80_shared_board/EAB00.h"
extern u32 mb1ev_ShopMotionTbl2[];
extern u32 mb1ev_ShopMotionTbl1[];
extern s32 mb1ev_ShopTbl4[2];
extern s32 mb1ev_ShopTbl3[2];
extern s32 mb1ev_ShopTbl2[2];
extern s32 mb1ev_ShopTbl1[2];
extern u8 mb1ev_ShopItemTbl[2][3][4];
extern s32 mb1ev_ShopItemPos[5][2];
extern u8 mb1ev_ShopItemCountTbl[2][3][4];
extern s8 mb1ev_ShopPatternTbl[2][5][10];
extern u8 mb1ev_ShopPatternPickTbl[2][10];
extern s32 mb1ev_ShopTbl5[2];

extern DecisionTreeNonLeafNode mb1_ComGoldKinokoTree[];
extern DecisionTreeNonLeafNode mb1_ComKSuitTree[];
extern DecisionTreeNonLeafNode mb1_ComWarpBlockTree[];
extern DecisionTreeNonLeafNode mb1_ComMagicLampTree[];
extern DecisionTreeNonLeafNode mb1_ComNKinokoTree[];
extern DecisionTreeNonLeafNode mb1_ComRKinokoTree[];
extern DecisionTreeNonLeafNode mb1_ComLuckyLampTree[];

extern s32 mb1ev_TeresaMotionTbl[];
extern s32 mb1ev_TeresaResultMesLimit[];
extern u8 mb1ev_TeresaComRankOdds[];
void MBModelTurnCreate(Object* model, Vec* target, s32 frames);
void Hu3DModelFaceReverse(s16);

#define GET_STAR_MODEL() mb1_MillenniumStarModel[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]]

// TODO: this is all kinds of a mess, what was this originally?
#define MOTION_ID_GET(n, tmp, cnt)                               \
    for ((tmp) = (u16 *)D_80101734_shared_board[0], (cnt) = (n); \
         (cnt) != 0;                                             \
         (cnt)--, (tmp) += 2) {                                  \
    }                                                            \
    motId = tmp[1];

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

typedef struct SnowmanPuffWork {
    Object *model;
    Object *target;
    s32 motionAttr;
    s32 stopF;
    char unk_10[0x10];
} SnowmanPuffWork;

typedef struct SnowmanMoveWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec dest;
    /* 0x18 */ Vec *out;
    /* 0x1C */ f32 speed;
} SnowmanMoveWork;

typedef struct SnowmanRollWork {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ s32 num;
    /* 0x08 */ s32 order;
    /* 0x0C */ s32 path;
    /* 0x10 */ s32 count;
    /* 0x14 */ char unk14[0xC];
} SnowmanRollWork; // sizeof 0x20

extern f32 mb1ev_SnowmanTopSpeed;
extern f32 mb1ev_SnowmanSpeed;
extern u16 mb1ev_GameGuyRewardTbl[][2];
extern Object *mb1ev_GameGuyCoinModel;
extern u8 mb1ev_GameGuyTbl1[];
extern u8 mb1ev_GameGuyTbl2[];
extern s32 mb1ev_GameGuyPlayer;
extern DecisionTreeNonLeafNode mb1_ComRKinokoSelfTree;
extern DecisionTreeNonLeafNode mb1_ComRKinokoTargetTree;
extern DecisionTreeNonLeafNode mb1_ComNKinokoSelfTree;
extern DecisionTreeNonLeafNode mb1ev_BankComTree;
extern u32 mb1ev_BankMotionTbl[];
extern s16 mbItemBtnF;
extern const char mb1ev_FormatStr[];
extern DecisionTreeNonLeafNode mb1ev_ShopPhoneComTree;
extern s32 mb1ev_PhoneTarget;
extern s16 mb1ev_PhoneWaveSpr;
extern s32 mb1ev_PhoneWaveAngle[];
extern s16 mb1ev_PhoneWaveSpr;
extern f32 mb1ev_ItemStartPos[][2];
extern s8 mb1ev_ShopItemList[2][5][7];
extern s32 mb1ev_ShopCurShop;
extern s32 mb1ev_ShopCurList;
extern u8 *mb1ev_ShopItemEnabled;
extern f32 mb1ev_TeresaSprPos[][2];
extern f32 mb1ev_TeresaSprVel[][2];
extern s16 mb1_ShopMapIconOfs[][2];
extern s16 mb1_ShopMapIconMasu[];
extern s16 mb1_BankMapIconOfs[][2];
extern s16 mb1_BankMapIconMasu[];
extern s32 mb1_KeyGateOpenSfx2[];
extern s32 mb1ev_KeyGateSfxDelay[];
extern s32 mb1_KeyGateOpenSfx[];
extern s32 mb1_KeyGateCloseSfx[];
extern s16 mb1_KeyGateModelIconOfs[][2];
extern s16 mb1_KeyGateDirMasu[][2];
extern s16 mb1_KeyGateMasu[];
extern u8 mb1_KeyGateModelByBoard[][2];
extern u32 *mb1_KeyGateMotionByBoard[];
extern Object *mb1_KeyGateModelBase;
extern Object *mb1_KeyGateModel[];
extern Process *mb1_MillenniumStarProc[8];
extern Object *mb1_StarModel;
extern s16 mb1_MillenniumStarIndexTbl[8];
extern s16 mb1_MillenniumStarPos[][2];
extern s16 mb1_MillenniumStarMasu[];
extern Object *mb1ev_TeresaCoinModel;
extern s32 mb1_ComTeresaType;
extern s32 mb1_ComTeresaTarget;
extern s32 mb1ev_StarGuideFaceTbl[];
extern s32 mb1ev_StarGuideMesTbl[];
extern Object *mb1_MillenniumStarModel[];
extern Process *mb1ev_StarViewProc;
extern Object *mb1ev_StarViewModel;
extern s16 mb1ev_StarGuideMasu[];
extern s32 mb1ev_StarGetVar;
extern s16 mbDlgWinId;
extern Object *mb1_TeresaModel[];
extern Object *mb1_TeresaGuideModel;
extern s16 mb1_TeresaGuideMasu[];
extern s16 mb1_TeresaGuidePos[][2];
extern s16 mb1_BankCoinMasu[];
extern Vec mb1_BankCoinOfs[5];
extern Vec mb1_BankCoinPos[];
extern DecisionTreeNonLeafNode *mb1ev_Branch5Tree[];
extern s16 mb1ev_Branch5Masu[][3];
extern BranchLink mb1ev_Branch5Link[][2];
extern DecisionTreeNonLeafNode *mb1ev_Branch6Tree[];
extern s16 mb1ev_Branch6Masu[][3];
extern BranchLink mb1ev_Branch6Link[][2];
extern DecisionTreeNonLeafNode *mb1ev_Branch7Tree[];
extern s16 mb1ev_Branch7Masu[][3];
extern BranchLink mb1ev_Branch7Link[][2];
extern DecisionTreeNonLeafNode *mb1ev_Branch8Tree[];
extern s16 mb1ev_Branch8Masu[][3];
extern BranchLink mb1ev_Branch8Link[][2];
extern DecisionTreeNonLeafNode *mb1ev_Branch9Tree[];
extern s16 mb1ev_Branch9Masu[][3];
extern BranchLink mb1ev_Branch9Link[][2];
extern DecisionTreeNonLeafNode *mb1ev_Branch10Tree[];
extern s16 mb1ev_Branch10Masu[][3];
extern BranchLink mb1ev_Branch10Link[][2];
extern DecisionTreeNonLeafNode *mb1ev_Branch11Tree[];
extern s16 mb1ev_Branch11Masu[][3];
extern BranchLink mb1ev_Branch11Link[][2];
extern DecisionTreeNonLeafNode *mb1ev_Branch13Tree[];
extern s16 mb1ev_Branch13Masu[][3];
extern BranchLink mb1ev_Branch13Link[][2];
extern f32 mb1ev_ExchangeSprPos[][2];
extern s32 mb1ev_BooRepellentPuffSpr;
extern s32 mb1ev_BooRepellentPlayer;
extern Object *mb1ev_KoopaKardCoinModel;
extern DecisionTreeNonLeafNode *mb1_ComShopEnterTree[];
extern u8 D_80100F94_shared_board[];
extern s32 mb1ev_ShopSide;
extern s32 mb1_ComShopLeaveF;
extern u8 *mb1_ComShopItemPrefTbl[16]; // pointers to item IDs for cpu preference?
extern s8 *mb1_ComShopItemChanceTbl[];   // pointers to item chances for cpu preference decision?
extern DecisionTreeNonLeafNode *mb1_ComShopSkeletonKeyTree[2];
extern DecisionTreeNonLeafNode *mb1_ComShopFallbackTree[];
extern u8 mb1ev_TeresaCoinByTurn[6][3];
extern u8 mb1ev_TeresaCoinTbl[14][3];
extern s32 D_80101040_shared_board[];
extern s16 mb1ev_LakeMasuTbl[];
extern u32 *D_80101734_shared_board[];
extern DecisionTreeNonLeafNode mb1ev_Branch4ComTree;
extern s16 mb1ev_Branch4Exits1[];
extern s16 mb1ev_Branch4Exits2[];
extern s16 mb1ev_Branch4Exits3[];
extern s16 mb1ev_Branch4Exits4[];
extern s16 mb1ev_Branch4Exits5[];
extern s16 mb1ev_Branch4Exits6[];
extern s16 mb1ev_Branch4Exits7[];
extern DecisionTreeNonLeafNode mb1ev_SnowmanComTree;
extern s8 D_800A12D0_main;
extern omObjData *D_800CE194_main;
extern s16 D_800CE198_main;
extern Object *mb1ev_KoopaKardModel;
extern s32 mb1_ComBarterTarget;
extern s32 mb1_ComPlunderTarget;
extern Object *mb1ev_StatusMarkModel[];
extern omObjData *mb1ev_StatusMarkObj[];
extern s32 mb1_ComRKinokoTarget;
extern s16 *mb1ev_SnowmanPathTbl[];
extern s32 mb1ev_ActionSprId[];
extern s32 mb1ev_SnowmanActiveF;
extern Object *mb1ev_SnowmanObj;
extern Object *mb1ev_SnowmanModel;
extern Process *mb1ev_SnowmanProc;
extern s16 mb1ev_SnowmanMasuTbl1[];
extern s16 mb1ev_SnowmanMasuTbl2[];
extern s16 mb1ev_SnowmanMasuTbl3[];
extern f32 mb1ev_SnowmanOfsTbl1[][2];
extern f32 mb1ev_SnowmanOfsTbl2[][2];
extern f32 mb1ev_SnowmanOfsTbl3[][2];
void MB1Ev_SnowmanRoll(void);
extern f32 mb1ev_SnowmanLastSpeed;
extern f32 mb1ev_SnowmanTopSpeed;
extern s32 mb1ev_LakeSplashTbl[][2];
extern f32 mb1ev_LakeLandOfs[][2];

s16 MB1Ev_StarGuideMasuGet(void);
s32 MB1Ev_YesNoChoiceGet(DecisionTreeNonLeafNode *comTree, s32 comChoice);
void MB1Ev_StarGetStart(Object *);
s32 MB1Ev_CrackSprCreate(s16, s16);
void MB1Ev_CrackSprKill(s32);
void MB1Ev_LakeSplashProc(void);
void MB1Ev_LakeJumpPlayer(void);
void MB1Ev_LakeIceBreak(void);
void MB1Ev_KoopaKard(void);
void MB1Ev_BooRepellent(void);
void MB1Ev_SparkleMain(omObjData *);
void MB1Ev_ItemUseStart(void);
void MB1Ev_ShopMasu(void);
void MB1Ev_LuckyCharmMove(void);

// Get toad space index for current start space index.
s16 MB1Ev_StarGuideMasuGet(void) {
    return mb1ev_StarGuideMasu[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]];
}

// Shuffle the order of the Star positions.
void MB1Ev_StarShuffle(void) {
    s32 swap;
    s32 a;
    s32 b;
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    for (i = 0; i < 60; i++) {
        a = rand8() % STAR_POSITIONS_TOTAL;
        b = rand8() % STAR_POSITIONS_TOTAL;
        if (a != b) {
            if (a >= mb1ev_StarShuffleTbl2[b]) {
                if (b >= mb1ev_StarShuffleTbl2[a]) {
                    swap = mb1ev_StarShuffleTbl1[a];
                    mb1ev_StarShuffleTbl1[a] = mb1ev_StarShuffleTbl1[b];
                    mb1ev_StarShuffleTbl1[b] = swap;

                    swap = mb1ev_StarShuffleTbl2[a];
                    mb1ev_StarShuffleTbl2[a] = mb1ev_StarShuffleTbl2[b];
                    mb1ev_StarShuffleTbl2[b] = swap;
                }
            }
        }
    }

    for (i = 0; i < STAR_POSITIONS_TOTAL; i++) {
        system->star_spawn_indices[i] = mb1ev_StarShuffleTbl1[i];
    }
}

// Go on to the next Star position in the order.
void MB1Ev_StarNextPos(void) {
    s32 last;
    GW_SYSTEM *system = &GwSystem;

    if (++system->current_star_spawn >= STAR_POSITIONS_TOTAL) {
        last = system->star_spawn_indices[STAR_POSITIONS_TOTAL - 1];
        system->current_star_spawn = 0;
        GWBoardFlagSet(4);
        MB1Ev_StarShuffle();
        if (last == system->star_spawn_indices[0]) {
            last = system->star_spawn_indices[0];
            system->star_spawn_indices[0] = system->star_spawn_indices[STAR_POSITIONS_TOTAL - 1];
            system->star_spawn_indices[STAR_POSITIONS_TOTAL - 1] = last;
        }
    }
}

// Mark the Star spaces and turn the current position into the Star.
void MB1Ev_StarMasuInit(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;
    for (i = 0; i < STAR_POSITIONS_TOTAL; i++) {
        GWBoardFlagSet(mb1ev_StarFlag[i]);
    }

    MBMasuTypeSet(mb1ev_StarMasu[system->star_spawn_indices[system->current_star_spawn]], 0xE);
    GWBoardFlagClear(mb1ev_StarFlag[system->star_spawn_indices[system->current_star_spawn]]);
}

// Check whether a space is the current Star position.
s16 MB1Ev_StarCheck(s16 space) {
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    for (i = 0; i < STAR_POSITIONS_TOTAL; i++) {
        if (space == mb1ev_StarMasu[i]) {
            if (i == system->star_spawn_indices[system->current_star_spawn]) {
                system->unk_0E = mb1ev_StarFlag[i];
                return 1;
            }
            break;
        }
    }
    return 0;
}

// Show the Millennium Star arriving at its new position.
void MB1Ev_MillenniumStarIn(void) {
    UnkStar *unkStar;
    Object *star;
    s32 light;
    f32 scale;
    f32 angle;
    s32 i;

    unkStar = HuPrcCurrentGet()->user_data;

    HuAudFXPlay(0x11B);
    star = mb1ev_StarViewModel = MBModelCreate(0x3A, NULL);
    HuAuraCreateDefault(star->omObj1->model[0]);
    star->flags |= 4;
    MBModelCameraFace(star);
    HuVecCopy3F(&star->coords, &unkStar->pos);
    star->velocity.x = 50.0f;

    light = HuParticleEmitterCreate(0xB0004, 0xAA9);
    HuParticleEmitterParamSet(light, 2.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(light, 30.0f);
    HuParticleEmitterPosSet(light, star->coords.x, star->coords.y + star->velocity.x, star->coords.z);
    Hu3DModelCameraSet(light, 1);

    scale = 0.0f;

    for (i = 0; i < 6; i++) {
        HuVecCopyXYZ(&star->scale, scale, scale, scale);
        scale += 0.5f;
        HuParticleEmitterWidthSet(light, scale * 30.0f);
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&star->scale, scale, scale, scale);
        scale -= 0.4f;
        HuParticleEmitterWidthSet(light, scale * 30.0f);
        HuPrcVSleep();
    }

    HuParticleEmitterWidthSet(light, scale * 30.0f);

    HuPrcSleep(30);
    HuAudFXPlay(0x132);

    angle = 0.0f;
    while (1) {
        HuMtxRotYF(HmfModelData[star->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        if (scale > 0.6f) {
            scale -= 0.04f;
        }
        HuVecCopyXYZ(&star->scale, scale, scale, scale);

        if (star->velocity.x > 10.0f) {
            star->velocity.x -= 1.2f;
        }

        HuParticleEmitterWidthSet(light, scale * 30.0f);
        HuParticleEmitterPosSet(light, star->coords.x, star->coords.y + star->velocity.x, star->coords.z);

        if ((star->velocity.x <= 10.0f) && (scale <= 0.6f) && (angle == 0.0f)) {
            break;
        }
        HuPrcVSleep();
    }

    HuMtxRotYF(HmfModelData[star->omObj1->model[0]].mtx, 0.0f);
    HuParticleEmitterKill(light);
    mb1ev_StarViewProc = 0;
    omDelPrcObj(NULL);
}

// Makes the guide (Tumble) hop and waits until it has landed.
void MB1Ev_StarGuideJumpWait(UnkMBGuideData *guide) {
    Object *obj;

    obj = guide->obj;
    obj->velocity.y = 4.0f;
    obj->velocity.z = -0.6f;

    HuPrcSleep(3);
    while (obj->velocity.z != 0.0f) {
        HuPrcVSleep();
    }
}

// Look at the new Star position on the map with the guide.
void MB1Ev_StarMapView(void) {
    UnkMBGuideData *guide;
    Process *proc;
    SpaceData *space;
    s32 face;
    s32 mesNum;
    GW_SYSTEM *system = &GwSystem;

    D_800A12D4_main = 0;
    guide = MBGuideCreate(0, 0);
    HuAudSeqPlay(0x12);
    MBGuideFaceCreate(guide->obj, 2, 0xF, mb1ev_StarGuideFaceTbl[0]);
    MBPlayerMapModelSet();
    MBModelDispOff(GET_STAR_MODEL());
    WipeCreateIn(2, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    MBBackDecodeSlow();
    MBCameraScrollDivSet(3.0f);
    MB1Ev_StarGuideJumpWait(guide);

    if ((system->current_star_spawn == 0) && (GWBoardFlagCheck(4) == 0)) {
        if (system->current_board_index == 2) {
            mesNum = 0x5E09;
        } else {
            mesNum = 0x5E00;
        }
    } else {
        if (system->current_board_index == 2) {
            mesNum = 0x5E09;
        } else {
            mesNum = 0x5E01;
        }
    }
    HuWinMesSet(guide->amount, mesNum, -1, -1);
    HuWinStyledOpen(guide->amount, 1);
    HuAudFXPlay(0x2A7);
    MBWinAnyInputTextWait(guide->amount);
    MBMotionShiftSet(guide->obj, -1, 0, 6, 2);
    HuWinStyledClose(guide->amount, 1);
    Hu3DMotionClear(guide->obj->omObj1->model[0]);

    if ((system->current_board_index != SPINY_DESERT) || (rand8() % 2)) {
        space = MBMasuGet(mb1ev_StarGuideMasu[system->star_spawn_indices[system->current_star_spawn]]);
    }

    //@bug: this can be uninitialized (Spiny Desert's copy has different code here)
    MBCameraPos3DSet(&space->coords);
    MBCameraSpeedSet(5.0f);
    HuPrcSleep(5);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(5);

    face = MBRand(7.0f);
    MBGuideFaceSet(guide->obj, mb1ev_StarGuideFaceTbl[face]);
    MBMotionSet(guide->obj, -1, 2);

    if (system->current_board_index != 2) {
        proc = omAddPrcObj(MB1Ev_MillenniumStarIn, 0x4800, 0, 0);
        mb1ev_StarViewProc = proc;
        proc->user_data = space;
        HuPrcSleep(30);
    } else {
        mb1ev_StarViewProc = NULL;
    }

    HuWinMesSet(guide->amount, mb1ev_StarGuideMesTbl[face], -1, -1);
    HuWinStyledOpen(guide->amount, 1);
    MBWinAnyInputTextWait(guide->amount);
    MBMotionShiftSet(guide->obj, -1, 0, 6, 2);
    HuWinStyledClose(guide->amount, 1);

    HuAudSeqFadeOut(0x5A);
    HuPrcSleep(30);
    WipeCreateOut(2, 0x10);
    HuPrcSleep(0x11);
    D_800A12D4_main = 1;
    MBPlayerMapModelReset();
    HuAuraKill(mb1ev_StarViewModel->omObj1->model[0]);
    MBModelKill(mb1ev_StarViewModel);
    MBModelDispOn(GET_STAR_MODEL());
    MBGuideKill(guide);
    MBExit();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Animation of the player receiving a Star.
void MB1Ev_StarGet(void) {
    Vec camPos;
    GW_PLAYER *player;
    Object *star;
    Object *playerObj;
    Vec *coords;
    UnkStarWork *work;
    s32 light;
    f32 scale;
    f32 angle;
    s32 i;

    work = HuPrcCurrentGet()->user_data;
    player = MBPlayerGet(CUR_PLAYER);

    HuAudFXPlay(0x11B);
    star = MBModelCreate(0x1A, NULL);
    star->flags |= 4;
    MBModelCameraFace(star);

    if (MBMasuLinkMasuIdGet(MBPlayerGet(CUR_PLAYER)->clink, MBPlayerGet(CUR_PLAYER)->cidx) == 0x92) {
        HuVecCopyXYZ(&star->coords, work->unk_0C.x, work->unk_0C.y + 10.0f, work->unk_0C.z);
        HuVecCopyXYZ(&camPos, gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z);
        star->velocity.x = 15.0f;
    } else {
        HuVecCopyXYZ(&star->coords, work->unk_0C.x, work->unk_0C.y + 10.0f, work->unk_0C.z + 30.0f);
        HuVecCopyXYZ(&camPos, gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z);
        star->velocity.x = 35.0f;
    }

    light = HuParticleEmitterCreate(0xB0004, 0xAA9);
    HuParticleEmitterParamSet(light, 1.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(light, 15.0f);
    Hu3DModelCameraSet(light, 1);
    HuParticleEmitterPosSet(light, star->coords.x, star->coords.y + star->velocity.x, star->coords.z);

    scale = 0.0f;
    for (i = 0; i < 6; i++) {
        HuVecCopyXYZ(&star->scale, scale, scale, scale);
        scale += 0.5f;
        HuParticleEmitterWidthSet(light, scale * 15.0f);
        HuPrcVSleep();
    }
    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&star->scale, scale, scale, scale);
        scale -= 0.4f;
        HuParticleEmitterWidthSet(light, scale * 15.0f);
        HuPrcVSleep();
    }
    HuParticleEmitterWidthSet(light, scale * 15.0f);

    HuPrcSleep(20);
    HuAudFXPlay(0x132);

    angle = 0.0f;
    playerObj = player->player_obj;
    HuVecCopyXYZ(&camPos, playerObj->coords.x, playerObj->coords.y - 10.0f, playerObj->coords.z);
    coords = &star->coords;
    MBPlayerPosMoveCreate(coords, &camPos, coords, 40);

    for (i = 0; i < 40; i++) {
        HuMtxRotYF(HmfModelData[star->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        scale -= 0.05f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        HuVecCopyXYZ(&star->scale, scale, scale, scale);
        HuParticleEmitterWidthSet(light, scale * 15.0f);
        HuParticleEmitterPosSet(light, star->coords.x, star->coords.y + star->velocity.x, star->coords.z);
        HuPrcVSleep();
    }

    MBModelKill(star);
    HuParticleEmitterKill(light);
    MBVecForwardSet(&player->player_obj->rot);
    MBPlayerVibrate(-1, 5);

    if (mb1ev_StarGetVar != 0) {
        HuAudSeqVolFadeOut(0xE);
    } else {
        HuAudSeqPlay(0x6F);
    }

    GwPlayer[GwSystem.current_player_index].star++;
    if (GwPlayer[GwSystem.current_player_index].star > STARS_MAX) {
        GwPlayer[GwSystem.current_player_index].star = STARS_MAX;
    }

    MBPlayerMotionSet(-1, 6, 0);
    CharFXPlayPlayer(0x262, GwSystem.current_player_index);

    if (mb1ev_StarGetVar != 0) {
        HuPrcSleep(0x10);
        HuSndMusPause(D_800CDBC8_main);
        HuAudSubSeqPlaySilent(0x6F);
        HuAudSubSeqVolFadeIn(0);
        HuPrcSleep(0x6E);
        HuSndMusResume(D_800CDBC8_main, 0);
        HuAudSeqVolFadeIn(0xF);
    } else {
        HuPrcSleep(60);
    }
    omDelPrcObj(NULL);
}

// Runs MB1Ev_StarGet and waits for it.
void MB1Ev_StarGetStart(Object *source) {
    Process *prc;

    mbItemBtnF = 0;
    prc = omAddPrcObj(MB1Ev_StarGet, 0x4800U, 0, 0);
    prc->user_data = (void *)source;
    HuPrcChildLink(HuPrcCurrentGet(), prc);
    HuPrcChildWait();
    mbItemBtnF = 1;
}

// View board map
void MB1_MapScroll(void) {
    mbCameraBtnF = 1;
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    MBMapScrollExec(GwPlayer[GwSystem.current_player_index].pad);
    omPrcResetStatBit(HuPrcCurrentGet(), 0x80);
    mbCameraBtnF = 0;
    mbItemBtnF = 1;
}

// Exit the board map?
void MB1_MapScrollCancel(void) {
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    MBMapScrollExec(GwPlayer[GwSystem.current_player_index].pad);
    mbItemBtnF = 1;
}

// setup arrows used during player direction decisions.
void MB1_BranchHelpStart(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    mb1_BranchStickHelp = MBHelpWinCreate(0, 0x92, 1);
    mb1_BranchBtnHelp = MBHelpWinCreate(1, 0xA0, 1);
    mb1_BranchItemHelp = MBHelpWinCreate(0xD, 0xAE, 1);
    mb1_BranchMapScrollHelp = MBHelpWinCreate(3, 0xBC, 1);
    mb1_BranchMapOverheadHelp = MBHelpWinCreate(0xB, 0xCA, 1);
    HuPrcSleep(3);
    mbCameraBtnF = 1;
    D_800D51F8_main = 1;
}

// teardown arrows
void MB1_BranchHelpEnd(void) {
    mbCameraBtnF = 0;
    D_800D51F8_main = 0;
    MBHelpWinKill(mb1_BranchStickHelp);
    MBHelpWinKill(mb1_BranchBtnHelp);
    MBHelpWinKill(mb1_BranchItemHelp);
    MBHelpWinKill(mb1_BranchMapScrollHelp);
    MBHelpWinKill(mb1_BranchMapOverheadHelp);
}

// Get the shop item choice from a computer player.
s32 MB1_ComShopItemChoice(u8 *enabled) {
    s32 count = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS] = { 1, 2, 4, 8 };
    s32 i;
    s32 j;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                count = MB1_ComShopBuyDecide();
                inputs[GwPlayer[GwSystem.current_player_index].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (count != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; count != 0; j++) {
            if (--count == 0) {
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

    for (i = 0;;) {
        i = HuWinChoiceWait(mbDlgWinId, i, 0);
        if (i == -1) {
            return -1;
        }
        if (enabled[i] != 0) {
            return i;
        }
    }
}

// Get the answer about entering the shop from a computer player.
s32 MB1_ComShopEnterChoice(void) {
    s32 count = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS] = { 1, 2, 4, 8 };
    s32 i;
    s32 j;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                count = MB1_ComShopEnterCalc();
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (count != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; count != 0; j++) {
            if (--count == 0) {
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

extern s32 mb1_ComTeresaType;

// Computer player: decides whether to ask Boo for a star (1), coins (0) or nothing (2).
void MB1_ComTeresaTypeCalc(void) {
    s32 current;
    s32 i;
    s32 j;

    current = GwSystem.current_player_index;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if ((i != current) && (GwPlayer[i].star != 0)) {
            break;
        }
    }

    if (i != MB_MAX_PLAYERS) {
        if (GwPlayer[current].coin >= 50) {
            if (MBRand(100.0f) < (GwPlayer[current].coin + 10)) {
                mb1_ComTeresaType = 1;
                if (GwPlayer[current].star < STARS_MAX) {
                    return;
                }
            }
        }
    }

    for (j = 0; j < MB_MAX_PLAYERS; j++) {
        if ((j != current) && (GwPlayer[j].coin >= 5)) {
            break;
        }
    }

    if (j != MB_MAX_PLAYERS) {
        mb1_ComTeresaType = 0;
        return;
    }
    mb1_ComTeresaType = 2;
}

// Computer player: also picks who Boo should take from.
void MB1_ComTeresaTargetCalc(void) {
    s32 playerByRank[MB_MAX_PLAYERS];
    s32 current;
    s32 target;
    s32 rank;
    s32 i;

    current = GwSystem.current_player_index;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        playerByRank[i] = -1;
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        rank = MBPlayerStealRankGet(i);
        while (1) {
            if (playerByRank[rank] == -1) {
                break;
            }
            rank++;
        }
        playerByRank[rank] = i;
    }

    MB1_ComTeresaTypeCalc();

    if (mb1_ComTeresaType == 1) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            target = playerByRank[i];
            if ((target != current) && (GwPlayer[target].star != 0)) {
                mb1_ComTeresaTarget = target;
                break;
            }
        }
    } else if (mb1_ComTeresaType == 0) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            target = playerByRank[i];
            if ((target != current) && (GwPlayer[target].coin >= 5)) {
                mb1_ComTeresaTarget = target;
                break;
            }
        }
    }

    if (i == MB_MAX_PLAYERS) {
        mb1_ComTeresaType = 2;
    }
}

// Get a Boo choice (whom or what to steal) from a computer player.
s32 MB1_ComTeresaChoice(u8 *enabled, s32 askPlayer, s32 cancelMode) {
    s32 pct;
    s32 ret;
    s16 sel;
    s32 i;
    s32 j;
    s32 count = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS] = { 1, 2, 4, 8 };

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                if (askPlayer == 0) {
                    MB1_ComTeresaTargetCalc();
                    count = mb1_ComTeresaType + 1;
                } else {
                    count = mb1_ComTeresaTarget + 1;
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

    if (count != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; count != 0; j++) {
            if (--count == 0) {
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

    for (i = 0;;) {
        i = HuWinChoiceWait(mbDlgWinId, i, cancelMode);
        if (cancelMode == 0) {
            if (i == -1) {
                return -1;
            }
        }

        if (enabled[i] != 0) {
            return i;
        }
    }
}

// Computer player's choice of what Boo should steal.
s32 MB1_ComTeresaTypeChoice(u8 *enabled) {
    return MB1_ComTeresaChoice(enabled, 0, 1);
}

// Computer player's choice of whom Boo should steal from.
s32 MB1_ComTeresaPlayerChoice(u8 *enabled) {
    return MB1_ComTeresaChoice(enabled, 1, 0);
}

// entrypoint 0
void MB1_BoardInit(void) {
    GwSystem.current_board_index = 0;
    omInitObjMan(10, 0);
    omOvlGotoEx(0x47, 0, 0x192);
}

// entrypoint 1
void MB1_SaveInit(void) {
    omInitObjMan(0xA, 0);
    MBMoveMasuSet(0, 0, 0);
    MBMoveMasuSet(1, 0, 0);
    MBMoveMasuSet(2, 0, 0);
    MBMoveMasuSet(3, 0, 0);
    GWBoardFlagSet(3);
    MB1Ev_StarShuffle();
    GWBoardFlagClear(0x12);
    GwSystem.bank_coins = 0;
    GwSystem.slow_dice_flags = 0;
    GwSystem.forceShopHost = 0;
    GwSystem.boardData.halfWordBytes[1] = 0;
    omOvlReturnEx(1);
}

// Set up the object manager, lights and board objects.
void MB1_ObjectSetup(void) {
    Vec direction;
    SpaceData *space;
    s32 i;

    omInitObjMan(0xA0, 0x28);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(2, 0xC8, 0xC8, 0xC8);
    MBObjectSetup(3, 0x23A, 5, 0);
    MBMasuBlockTblExtSet(&mb1_ObjectSetupData1);
    MBMasuBlockTblSet(mb1_ObjectSetupData2);
    space = MBMasuGet(0x77);
    MBVecDirGet(&space->coords, &MBMasuGet(0x73)->coords, &direction);
    MBMasuArrowAngleAdd(MBVecAngleGet(&direction) + 180.0f);
    space = MBMasuGet(0x7C);
    MBVecDirGet(&space->coords, &MBMasuGet(0x6E)->coords, &direction);
    MBMasuArrowAngleAdd(MBVecAngleGet(&direction) + 180.0f);
    space = MBMasuGet(0x8F);
    MBVecDirGet(&space->coords, &MBMasuGet(0x80)->coords, &direction);
    MBMasuArrowAngleAdd(MBVecAngleGet(&direction) + 180.0f);
    MBItemHookSet(0, &MB1Ev_Teresa);        // boo event
    MBItemHookSet(1, &MB1Ev_ItemMajinLamp); // magic lamp
    MBItemHookSet(9, &MB1Ev_ItemMajinLampStar);
    MBItemHookSet(2, &MB1Ev_ItemWarpBlock); // warp block
    MBItemHookSet(3, &MB1Ev_ItemRobBox);    // plunder chest
    MBItemHookSet(4, &MB1Ev_KSuitStart);    // activate bowser suit
    MBItemHookSet(5, &MB1Ev_KSuitEnd);      // when landing on a space as bowser suit
    MBItemHookSet(6, &MB1Ev_ItemKinoko);    // mushroom/golden mushroom/bowser suit
    MBItemHookSet(7, &MB1Ev_ItemShake);     // dueling glove/boo bell (?)
    MBItemHookSet(8, &MB1Ev_ItemPhoneMove);
    MBItemHookSet(0xA, &MB1Ev_ItemNKinoko); // poison mushroom
    MBItemHookSet(0xB, &MB1Ev_ItemRKinoko); // reverse mushroom
    MBItemHookSet(0xE, &MB1Ev_ItemShopPhone);
    MBItemHookSet(0xF, &MB1Ev_ItemKoopaPhone);   // bowser phone
    MBItemHookSet(0x10, &MB1Ev_ItemStarYoke);    // lucky lamp
    MBItemHookSet(0x11, &MB1Ev_ItemKeyManUse);   // skeleton key throw away event
    MBItemHookSet(0x12, &MB1Ev_ItemNullUse);     // boo repellant/koopa kard thrown away
    MBItemHookSet(0x13, &MB1Ev_ItemExchangeBox); // barter box
    MBItemHookSet(0x14, &MB1Ev_ItemGambleCoin);  // game guy coin
    MBItemHookSet(0x15, &MB1Ev_ItemAfter5);      // wacky watch
    MBItemHookSet(0xC, &MB1Ev_ItemKoopaNKinoko);
    MBItemHookSet(0xD, &MB1Ev_ItemKoopaRKinoko);
    MBComItemDecideHookSet(&MB1_ComItemDecide);

    for (i = 0; i < ARRAY_COUNT(mb1ev_StarGuideMasu); i++) {
        MBMasuStarSet(i, mb1ev_StarGuideMasu[i]);
    }

    if (GWBoardFlagCheck(0xE) != 0) {
        GWBoardFlagClear(0xE);
        MB1Ev_StarNextPos();
    }

    MB1Ev_StarMasuInit();
    MB1_MillenniumStarCreateAll();
    MB1_TeresaGuideCreateAll();
    MB1_BankCoinCreateAll();
    MB1_KeyGateCreateAll();
    MB1_BankMapIconCreate();
    MB1_ShopMapIconCreate();
    MB1Ev_StatusMarkCreateAll();
    MBMasuTypeListCreate();
    omAddPrcObj(MB1Ev_SnowmanObjMain, 0x4800, 0, 0);
}

// entrypoint 2
void MB1_Create(void) {
    HuAudSeqPlay(0x18);
    D_800CE198_main = 0x18;
    func_800F8D6C_shared_board(0x18);
    Hu3DCamInit(2);
    MB1_ObjectSetup();
    MBMasuEventTblAdd(mb1_CommonEventTbl);
    MBMasuEventTblAdd(mb1_SpecialEventTbl);
    MBHatenaFuncSet(&MB1Ev_SnowmanStart);
    MBMasuEventTblAdd(mb1_TeresaEventTbl);
    MBMasuEventTblAdd(mb1_TurnStatusEventTbl);
    MBStart(0);
}

// entrypoint 3
void MB1_BoardReload(void) {
    Hu3DCamInit(1);
    MB1_ObjectSetup();
    MBStart(1);
}

// Create the Millennium Star shown at one star position.
void MB1_MillenniumStarCreate(s16 index) {
    Object *obj;

    if (mb1_MillenniumStarModel[index] == 0) {

        obj = MBModelCreate(0x3A, NULL);
        HuAuraCreateDefault(obj->omObj1->model[0]);
        if (mb1_StarModel == NULL) {
            mb1_StarModel = obj;
        }

        mb1_MillenniumStarModel[index] = obj;
        obj->flags |= 2;
        HuVecCopyXYZ(&obj->scale, 0.6f, 0.6f, 0.6f);
        obj->velocity.x = 10.0f;
        mb1_MillenniumStarProc[index] = MBModelFloatCreate(obj, 6.0f, 2.0f);
        HuVecCopy3F(&obj->coords, &MBMasuGet(mb1_MillenniumStarMasu[index])->coords);
        MBMapFullIconObjAdd(0xB, obj, mb1_MillenniumStarPos[index][0], mb1_MillenniumStarPos[index][1]);
    }
}

// Stop the processes of the Star position models.
void MB1_MillenniumStarKill(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mb1_MillenniumStarProc); i++) {
        if (mb1_MillenniumStarProc[i] != NULL) {
            omDelPrcObj(mb1_MillenniumStarProc[i]);
            mb1_MillenniumStarProc[i] = NULL;
        }
    }
}

// Create the models for all Star positions.
void MB1_MillenniumStarCreateAll(void) {
    s32 i;

    mb1_StarModel = NULL;

    for (i = 0; i < ARRAY_COUNT(mb1_MillenniumStarIndexTbl); i++) {
        mb1_MillenniumStarModel[i] = 0;
        mb1_MillenniumStarProc[i] = 0;
        MBKinokoEffKillHookSet(&MB1_MillenniumStarKill);
        if (GWBoardFlagCheck(mb1_MillenniumStarIndexTbl[i]) == 0) {
            MB1_MillenniumStarCreate(i);
        }
    }
}

// Create one Boo model.
void MB1_TeresaGuideCreate(s16 index) {
    Object *teresa;

    if (mb1_TeresaModel[index] == NULL) {
        if (mb1_TeresaGuideModel == NULL) {
            teresa = MBModelCreate(0xA, NULL);
            Hu3DModelColorChangeInit(teresa->omObj1->model[0]);
            Hu3DModelColorChangeInit(teresa->omObj2->model[0]);
            mb1_TeresaGuideModel = teresa;
        } else {
            teresa = MBModelLinkCreate(mb1_TeresaGuideModel);
        }
        MBModelDispOff(teresa);
        mb1_TeresaModel[index] = teresa;
        teresa->flags |= 2;
        teresa->velocity.x = 15.0f;
        HuVecCopy3F(&teresa->coords, &MBMasuGet(mb1_TeresaGuideMasu[index])->coords);
        MBMapFullIconObjAdd(0xA, teresa,
                                   mb1_TeresaGuidePos[index][0],
                                   mb1_TeresaGuidePos[index][1]);
    }
}

// Create the Boo models.
void MB1_TeresaGuideCreateAll(void) {
    s32 i;

    mb1_TeresaGuideModel = 0;
    for (i = 0; i < 1; i++) {
        mb1_TeresaModel[i] = 0;
        MB1_TeresaGuideCreate(i);
    }
}

// Shows one coin in each bank pile for every ten coins banked (five at most).
void MB1_BankCoinUpdate(void) {
    s32 count;
    s32 i;
    s32 bank;

    for (bank = 0; bank < 2; bank++) {
        count = (GwSystem.bank_coins + 9) / 10;
        if (count > 5) {
            count = 5;
        }
        for (i = 0; i < count; i++) {
            MBModelDispOn(mb1_BankCoinMdl[(bank * 5) + i]);
        }
        for (; i < 5; i++) {
            MBModelDispOff(mb1_BankCoinMdl[(bank * 5) + i]);
        }
    }
}

// Create the coin model of one bank.
void MB1_BankCoinCreate(s16 coinNo) {
    Object *coin;
    Vec *pos;
    s32 bank;
    s16 slot;

    if (mb1_BankCoinMdl[coinNo] == NULL) {
        if (mb1_BankCoinBaseMdl == NULL) {
            coin = MBModelCreate(0x1E, NULL);
            MBModelTempAllocFree(coin);
            mb1_BankCoinBaseMdl = coin;
        } else {
            coin = MBModelLinkCreate(mb1_BankCoinBaseMdl);
        }
        mb1_BankCoinMdl[coinNo] = coin;
        coin->flags |= 2;

        bank = coinNo / 5;
        pos = &coin->coords;
        HuVecCopy3F(pos, &MBMasuGet(mb1_BankCoinMasu[bank])->coords);

        slot = coinNo % ARRAY_COUNT(mb1_BankCoinOfs);
        HuVecAdd(pos, &mb1_BankCoinOfs[slot], pos);
        coin->omObj1->rot.x = mb1_BankCoinPos[slot].x;
        coin->omObj1->rot.z = mb1_BankCoinPos[slot].z;
        MBModelDispOff(coin);
    }
}

// Create the coin models of the banks.
void MB1_BankCoinCreateAll(void) {
    s32 i;

    mb1_BankCoinBaseMdl = NULL;
    for (i = 0; i < ARRAY_COUNT(mb1_BankCoinMdl); i++) {
        mb1_BankCoinMdl[i] = 0;
        MB1_BankCoinCreate(i);
    }
    MB1_BankCoinUpdate();
}

// Creates one of the two skeleton key gates.
void MB1_KeyGateCreate(s16 index) {
    Object *obj;
    SpaceData *space;
    char pad[4];

    if (mb1_KeyGateModel[index] == NULL) {
        if (mb1_KeyGateModelBase == NULL) {
            obj = MBModelCreate(mb1_KeyGateModelByBoard[GwSystem.current_board_index][1],
                                mb1_KeyGateMotionByBoard[GwSystem.current_board_index]);
            MBModelTempAllocFree(obj);
            mb1_KeyGateModelBase = obj;
        } else {
            obj = MBModelLinkCreate(mb1_KeyGateModelBase);
        }
        mb1_KeyGateModel[index] = obj;
        obj->flags |= 2;
        Hu3DMotionAttrChange(obj->omObj1->model[0], 2, 1);
        HuVecCopy3F(&obj->coords, &MBMasuGet(mb1_KeyGateMasu[index])->coords);

        space = MBMasuGet(mb1_KeyGateDirMasu[index][0]);
        MBVecDirGet(&MBMasuGet(mb1_KeyGateDirMasu[index][1])->coords,
                    &space->coords, &obj->rot);
        MBMapFullIconObjAdd(0xC, obj,
                                   mb1_KeyGateModelIconOfs[index][0],
                                   mb1_KeyGateModelIconOfs[index][1]);
    }
}

// Create both Skeleton Key gates.
void MB1_KeyGateCreateAll(void) {
    s32 i;

    mb1_KeyGateModelBase = NULL;
    for (i = 0; i < 2; i++) {
        mb1_KeyGateModel[i] = 0;
        MB1_KeyGateCreate(i);
    }
}

// Play the gate's second opening sound after a delay.
void MB1Ev_KeyGateSoundProc(void) {
    HuPrcSleep(mb1ev_KeyGateSfxDelay[GwSystem.current_board_index]);
    HuAudFXPlay(mb1_KeyGateOpenSfx2[GwSystem.current_board_index]);
    omDelPrcObj(NULL);
}

// Opens a gate with the given motion and sounds.
void MB1Ev_KeyGateOpen(s32 gate, s32 motion) {
    MBMotionSet(mb1_KeyGateModel[gate], (motion - 1), 0);
    Hu3DMotionAttrChange(mb1_KeyGateModel[gate]->omObj1->model[0], 5, 0);

    if (mb1_KeyGateOpenSfx[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb1_KeyGateOpenSfx[GwSystem.current_board_index]);
    }

    if (mb1_KeyGateOpenSfx2[GwSystem.current_board_index] != -1) {
        omAddPrcObj(MB1Ev_KeyGateSoundProc, 0x1000U, 0, 0);
    }
}

// Process: closes a gate after a delay that depends on the walking speed.
void MB1Ev_KeyGateCloseProc(void) {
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

    Hu3DMotionAttrChange(mb1_KeyGateModel[gate]->omObj1->model[0], 1, 4);

    if (mb1_KeyGateCloseSfx[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb1_KeyGateCloseSfx[GwSystem.current_board_index]);
    }

    omDelPrcObj(NULL);
}

// Start closing a gate.
void MB1Ev_KeyGateCloseStart(s32 gate) {
    omAddPrcObj(MB1Ev_KeyGateCloseProc, 0x1000, 0, 0)->user_data = (void *)gate;
}

// Adds the map icons for the two banks.
void MB1_BankMapIconCreate(void) {
    s32 i;

    mb1_KeyGateModelBase = NULL;
    for (i = 0; i < 2; i++) {
        MBMapFullIconPosAdd(8, &MBMasuGet(mb1_BankMapIconMasu[i])->coords, mb1_BankMapIconOfs[i][0], mb1_BankMapIconOfs[i][1]);
    }
}

// Adds the map icons for the two shop spaces.
void MB1_ShopMapIconCreate(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        MBMapFullIconPosAdd(9, &MBMasuGet(mb1_ShopMapIconMasu[i])->coords, mb1_ShopMapIconOfs[i][0], mb1_ShopMapIconOfs[i][1]);
    }
}

// Where paths join: if the player came from the given space, choose the way on.
void MB1Ev_BranchMerge(s32 masuAbsIndex, s16 link, s16 idx) {
    GW_PLAYER *player = MBPlayerGet(CUR_PLAYER);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == masuAbsIndex) {
        MBMoveNextMasuSet(-1, link, idx);
    }
}

// Passing event of a junction with no choice: set the next space to chain 1, index 6.
void MB1Ev_Branch1(void) {
    MBMoveNextMasuSet(-1, 1, 6);
}

// Coming from space 0x6B: set the space behind to chain 1, index 6.
void MB1Ev_Branch1Rev(void) {
    GW_PLAYER *player = MBPlayerGet(CUR_PLAYER);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x6B) {
        MBMoveBackMasuSet(-1, 1, 6);
    }
}

// Passing event of a junction: let the player choose the way.
void MB1Ev_Branch2(void) {
    MB1Ev_BranchMain(mb1ev_Branch2Masu, mb1ev_Branch2Link, mb1ev_Branch2ComTree);
    omDelPrcObj(0);
}

// Passing event of a junction, approached in the other direction.
void MB1Ev_Branch2Rev(void) {
    MB1Ev_BranchMain(mb1ev_Branch2RevMasu, mb1ev_Branch2RevLink, mb1ev_Branch2RevTree);
    omDelPrcObj(NULL);
}

// Passing event of a junction: let the player choose the way.
void MB1Ev_Branch3(void) {
    MB1Ev_BranchMain(mb1ev_Branch3Masu, mb1ev_Branch3Link, mb1ev_Branch3Tree);
    omDelPrcObj(NULL);
}

// Coming from space 0x4B without flag 0x80: go on to chain 10, index 0. Otherwise the junction.
void MB1Ev_Branch3Rev(void) {
    GW_PLAYER *player;

    player = MBPlayerGet(CUR_PLAYER);
    if ((MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x4B) && !(player->rev & FLAG_UNK_80)) {
        MBMoveNextMasuSet(-1, 0xA, 0);
        player->rev &= ~FLAG_REV;
    } else {
        MB1Ev_BranchMain(mb1ev_Branch3RevMasu, mb1ev_Branch3RevLink, mb1ev_Branch3RevComTree);
    }
    omDelPrcObj(0);
}

// Passing event of a junction: let the player choose the way.
void MB1Ev_Branch4(void) {
    GW_PLAYER *player;
    DecisionTreeNonLeafNode *tree;
    UnkEA790Struct *win;
    s32 sel;
    s32 sel2;
    s32 i;

    player = MBPlayerGet(CUR_PLAYER);
    MBPlayerMotionSet(-1, -1, 2);
    HuPrcVSleep();
    MB1_BranchHelpStart();

    if (!(player->rev & FLAG_UNK_80)) {
        if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x3D) {
            player->rev &= ~1;
            win = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb1ev_Branch4Exits2);
        } else {
            win = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb1ev_Branch4Exits1);
        }
    } else {
        switch (MBMasuLinkMasuIdGet(player->blink, player->bidx)) {
            case 0x3C:
                win = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb1ev_Branch4Exits3);
                break;
            case 0x57:
                win = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb1ev_Branch4Exits4);
                break;
            case 0x46:
                win = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb1ev_Branch4Exits5);
                break;
            case 0x3D:
                win = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb1ev_Branch4Exits6);
                break;
            default:
                win = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb1ev_Branch4Exits7);
                break;
        }
    }

    MBArrowSelStart(win, GwSystem.current_player_index, 0);

    if (MBPlayerComCheck(-1) != 0) {
        sel = MBComTreeExec(&mb1ev_Branch4ComTree);
        for (i = 0; i < sel; i++) {
            MBArrowSelMesgSend(win, -2);
        }
        MBArrowSelMesgSend(win, -4);
    }

    sel2 = MBArrowSelWait(win);
    MBArrowSelKill(win);
    MB1_BranchHelpEnd();

    if (!(player->rev & FLAG_UNK_80)) {
        if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x3D) {
            if (sel2 == 0) {
                MBMoveNextMasuSet(-1, 7, 0);
            } else {
                MBMoveNextMasuSet(-1, 8, 0);
            }
        } else {
            switch (sel2) {
                case 0:
                    MBMoveNextMasuSet(-1, 7, 0);
                    break;
                case 1:
                    MBMoveNextMasuSet(-1, 8, 0);
                    break;
                default:
                    MBMoveNextMasuSet(-1, 9, 0);
                    break;
            }
        }
    } else {
        switch (MBMasuLinkMasuIdGet(player->blink, player->bidx)) {
            case 0x3C:
                switch (sel2) {
                    case 0:
                        MBMoveNextMasuSet(-1, 7, 0);
                        break;
                    case 1:
                        MBMoveNextMasuSet(-1, 8, 0);
                        break;
                    case 2:
                        MBMoveNextMasuSet(-1, 9, 0);
                        break;
                    default:
                        MBMoveNextMasuSet(-1, 0xB, 7);
                        player->rev |= 1;
                        break;
                }
                break;
            case 0x57:
                switch (sel2) {
                    case 0:
                        MBMoveNextMasuSet(-1, 2, 6);
                        break;
                    case 1:
                        MBMoveNextMasuSet(-1, 8, 0);
                        player->rev &= ~1;
                        break;
                    case 2:
                        MBMoveNextMasuSet(-1, 9, 0);
                        player->rev &= ~1;
                        break;
                    default:
                        MBMoveNextMasuSet(-1, 0xB, 7);
                        break;
                }
                break;
            case 0x46:
                switch (sel2) {
                    case 0:
                        MBMoveNextMasuSet(-1, 2, 6);
                        break;
                    case 1:
                        MBMoveNextMasuSet(-1, 7, 0);
                        player->rev &= ~1;
                        break;
                    case 2:
                        MBMoveNextMasuSet(-1, 9, 0);
                        player->rev &= ~1;
                        break;
                    default:
                        MBMoveNextMasuSet(-1, 0xB, 7);
                        break;
                }
                break;
            case 0x3D:
                switch (sel2) {
                    case 0:
                        MBMoveNextMasuSet(-1, 2, 6);
                        break;
                    case 1:
                        MBMoveNextMasuSet(-1, 7, 0);
                        player->rev &= ~1;
                        break;
                    case 2:
                        MBMoveNextMasuSet(-1, 8, 0);
                        player->rev &= ~1;
                        break;
                    default:
                        MBMoveNextMasuSet(-1, 0xB, 7);
                        break;
                }
                break;
            default:
                switch (sel2) {
                    case 0:
                        MBMoveNextMasuSet(-1, 2, 6);
                        player->rev |= 1;
                        break;
                    case 1:
                        MBMoveNextMasuSet(-1, 7, 0);
                        break;
                    case 2:
                        MBMoveNextMasuSet(-1, 8, 0);
                        break;
                    default:
                        MBMoveNextMasuSet(-1, 9, 0);
                        break;
                }
                break;
        }
    }
    omDelPrcObj(NULL);
}

// Passing event of a junction: let the player choose the way.
void MB1Ev_Branch5(void) {
    MB1Ev_BranchMain(mb1ev_Branch5Masu, mb1ev_Branch5Link, mb1ev_Branch5Tree);
    omDelPrcObj(NULL);
}

// Passing event of a junction: let the player choose the way.
void MB1Ev_Branch6(void) {
    MB1Ev_BranchMain(mb1ev_Branch6Masu, mb1ev_Branch6Link, mb1ev_Branch6Tree);
    omDelPrcObj(NULL);
}

// Passing event of a junction: let the player choose the way.
void MB1Ev_Branch7(void) {
    MB1Ev_BranchMain(mb1ev_Branch7Masu, mb1ev_Branch7Link, mb1ev_Branch7Tree);
}

// Runs junction 7 for a player walking backwards with steps left.
void MB1Ev_Branch7Rev(void) {
    if ((MBPlayerGet(CUR_PLAYER)->rev & FLAG_UNK_80) && (mbWalkNum != 0)) {
        MB1Ev_Branch7();
    }
}

// Passing event of a junction: let the player choose the way.
void MB1Ev_Branch8(void) {
    MB1Ev_BranchMain(mb1ev_Branch8Masu, mb1ev_Branch8Link, mb1ev_Branch8Tree);
}

// Runs junction 8 for a player walking backwards with steps left.
void MB1Ev_Branch8Rev(void) {
    if ((MBPlayerGet(CUR_PLAYER)->rev & FLAG_UNK_80) && (mbWalkNum != 0)) {
        MB1Ev_Branch8();
    }
}

// Passing event of a junction: let the player choose the way.
void MB1Ev_Branch9(void) {
    MB1Ev_BranchMain(mb1ev_Branch9Masu, mb1ev_Branch9Link, mb1ev_Branch9Tree);
}

// Runs junction 9 for a player walking backwards with steps left.
void MB1Ev_Branch9Rev(void) {
    if ((MBPlayerGet(CUR_PLAYER)->rev & FLAG_UNK_80) && (mbWalkNum != 0)) {
        MB1Ev_Branch9();
    }
}

// Passing event of a junction: let the player choose the way.
void MB1Ev_Branch10(void) {
    MB1Ev_BranchMain(mb1ev_Branch10Masu, mb1ev_Branch10Link, mb1ev_Branch10Tree);
}

// Runs junction 10 for a player walking backwards with steps left.
void MB1Ev_Branch10Rev(void) {
    if ((MBPlayerGet(CUR_PLAYER)->rev & FLAG_UNK_80) && (mbWalkNum != 0)) {
        MB1Ev_Branch10();
    }
}

// Passing event of a junction: let the player choose the way.
void MB1Ev_Branch11(void) {
    MB1Ev_BranchMain(mb1ev_Branch11Masu, mb1ev_Branch11Link, mb1ev_Branch11Tree);
}

// Runs junction 11 for a player walking backwards with steps left.
void MB1Ev_Branch11Rev(void) {
    if ((MBPlayerGet(CUR_PLAYER)->rev & FLAG_UNK_80) && (mbWalkNum != 0)) {
        MB1Ev_Branch11();
    }
}

// Passing event of a junction: let the player choose the way.
void MB1Ev_Branch12(void) {
    MB1Ev_BranchMain(mb1ev_Branch12Masu, mb1ev_Branch12Link, mb1ev_Branch12Tree);
}

// Runs junction 12 for a player walking backwards with steps left.
void MB1Ev_Branch12Rev(void) {
    if ((MBPlayerGet(CUR_PLAYER)->rev & FLAG_UNK_80) && (mbWalkNum != 0)) {
        MB1Ev_Branch12();
    }
}

// The redirect functions below set the next space when the player came from a given space.
// Coming from space 0x36: set the next space to chain 1, index 13.
void MB1Ev_RedirectFrom36(void) {
    GW_PLAYER *player = MBPlayerGet(CUR_PLAYER);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x36) {
        MBMoveNextMasuSet(-1, 1, 0xD);
    }
}

// If the player came from space 0x2E, set the next space to path 15, step 10.
void MB1Ev_Merge1(void) {
    MB1Ev_BranchMerge(0x2E, 0xF, 0xA);
}

// If the player came from space 0x34, set the next space to path 3, step 6.
void MB1Ev_Merge2(void) {
    MB1Ev_BranchMerge(0x34, 3, 6);
}

// If the player came from space 0x33, set the next space to path 15, step 2.
void MB1Ev_Merge3(void) {
    MB1Ev_BranchMerge(0x33, 15, 2);
}

// Send the player on a set way unless they came from space 0x8D.
void MB1Ev_RedirectUnlessFrom8D(void) {
    GW_PLAYER *player = MBPlayerGet(CUR_PLAYER);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) != 0x8D) {
        MBMoveNextMasuSet(-1, 5, 0xB);
    }
}

// If the player came from space 0x4C, set the next space to path 7, step 6.
void MB1Ev_Merge4(void) {
    MB1Ev_BranchMerge(0x4C, 7, 6);
}

// If the player came from space 0x59, set the next space to path 2, step 7.
void MB1Ev_Merge5() {
    MB1Ev_BranchMerge(0x59, 2, 7);
}

// If the player came from space 0x47, set the next space to path 2, step 7.
void MB1Ev_Merge6() {
    MB1Ev_BranchMerge(0x47, 2, 7);
}

// If the player came from space 0x7C, set the next space to path 10, step 2.
void MB1Ev_Merge7() {
    MB1Ev_BranchMerge(0x7C, 10, 2);
}

// Send the player on a set way unless they came from space 0x7D.
void MB1Ev_RedirectUnlessFrom7D(void) {
    GW_PLAYER *player = MBPlayerGet(CUR_PLAYER);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) != 0x7D) {
        MBMoveNextMasuSet(-1, 2, 7);
    }
}

// If the player came from space 0x3F, set the next space to path 14, step 3.
void MB1Ev_Merge8(void) {
    MB1Ev_BranchMerge(0x3F, 0xE, 3);
}

// If the player came from space 0x15, set the next space to path 5, step 11.
void MB1Ev_Merge9() {
    MB1Ev_BranchMerge(0x15, 5, 11);
}

// If the player came from space 0x50, set the next space to path 10, step 11.
void MB1Ev_Merge10(void) {
    MB1Ev_BranchMerge(0x50, 0xA, 0xB);
}

// If the player came from space 0x55, set the next space to path 2, step 7.
void MB1Ev_Merge11(void) {
    MB1Ev_BranchMerge(0x55, 2, 7);
}

// If the player came from space 0x60, set the next space to path 12, step 4.
void MB1Ev_Merge12(void) {
    MB1Ev_BranchMerge(0x60, 0xC, 4);
}

// If the player came from space 0x60, set the next space to path 11, step 4.
void MB1Ev_Merge13(void) {
    MB1Ev_BranchMerge(0x60, 0xB, 4);
}

// If the player came from space 0x24, set the next space to path 12, step 4.
void MB1Ev_Merge14(void) {
    MB1Ev_BranchMerge(0x24, 0xC, 4);
}

// If the player came from space 0x44, set the next space to path 1, step 8.
void MB1Ev_Merge15(void) {
    MB1Ev_BranchMerge(0x44, 1, 8);
}

// Clears bit 0 of the player's direction flags.
void MB1Ev_RevClear(void) {
    GW_PLAYER *player = MBPlayerGet(CUR_PLAYER);

    if (player->rev & 1) {
        player->rev &= ~1;
    }
}

// Set the player's next space and clear the reverse flag.
void MB1Ev_RedirectForward(void) {
    GW_PLAYER *player = MBPlayerGet(CUR_PLAYER);

    MBMoveNextMasuSet(-1, 0x10, 1);
    player->rev &= ~1;
}

// If the player came from space 0x9, set the next space to path 15, step 10.
void MB1Ev_Merge16(void) {
    MB1Ev_BranchMerge(9, 0xF, 0xA);
}

// If the player came from space 0x27, set the next space to path 14, step 3.
void MB1Ev_Merge17(void) {
    MB1Ev_BranchMerge(0x27, 0xE, 3);
}

// If the player came from space 0x20, set the next space to path 10, step 11.
void MB1Ev_Merge18(void) {
    MB1Ev_BranchMerge(0x20, 0xA, 0xB);
}

// Gate event: open the way if the player has and uses a Skeleton Key.
void MB1Ev_KeyManMasu(void) {
    GW_PLAYER *player;
    Process *proc;
    UnkVibrateProcess *vib;
    s32 masu;
    s32 faceSpace;
    s32 next;
    s32 ret;
    s32 a;
    s32 b;
    s32 blocked = 1;
    GW_SYSTEM *system = &GwSystem;

    player = MBPlayerGet(CUR_PLAYER);
    masu = MBMasuLinkMasuIdGet(player->clink, player->cidx);

    if ((((masu == 0x7B) | (masu == 0x79)) == 0 || !(player->rev & FLAG_REV)) &&
        (((masu == 0x4C) | (masu == 0x3F)) == 0 || (player->rev & FLAG_REV))) {
        MBPlayerMotionSet(-1, -1, 2);

        if (MBItemFind(system->current_player_index, ITEM_SKELETON_KEY) != -1) {
            MBDiceNumberKill(system->current_player_index);
            switch (masu) {
                case 0x4C:
                case 0x7B:
                    MBPlayerTurnMasu(-1, 8, 0x6D);
                    break;
                default:
                    MBPlayerTurnMasu(-1, 8, 0x93);
            }

            proc = HuPrcCurrentGet();
            HuPrcChildLink(proc, MBCameraZoomMotStart(1.6f));
            HuPrcChildWait();
            MBPlayerVibrate(-1, 1);

            while (1) {
                MBDlgWinCreate(0x38, 0x4103);
                ret = MB1Ev_YesNoChoiceGet((void *)2, 0);
                MBDlgWinClose();
                MBDlgWinKill();
                switch (ret) {
                    case 0:
                        MBDlgWinExec(0x38, 0x4104);
                        GwPlayer[system->current_player_index]
                            .itemNo[MBItemFind(system->current_player_index, ITEM_SKELETON_KEY)] = ITEM_NONE;

                        MBItemRemoveEmpty(GwSystem.current_player_index);
                        MBStatusItemIconSprReinit(-1);

                        switch (masu) {
                            case 0x7B:
                                MB1Ev_KeyGateOpen(0, 0);
                                break;
                            case 0x79:
                                MB1Ev_KeyGateOpen(1, 0);
                                break;
                            case 0x4C:
                                MB1Ev_KeyGateOpen(0, 1);
                                break;
                            default:
                                MB1Ev_KeyGateOpen(1, 1);
                                break;
                        }
                        blocked = 0;
                        vib = MBPlayerVibrateObjCreate(-1, 2, 5);
                        HuPrcSleep(0x14);
                        MBPlayerVibrateObjKill(vib);
                        break;
                    case 1:
                        MBDlgWinExec(0x38, 0x4105);
                        break;
                    case 2:
                        MB1_MapScroll();
                        continue;
                }
                break;
            }
            MBDiceNumberDisp(system->current_player_index);
            proc = HuPrcCurrentGet();
            HuPrcChildLink(proc, MBCameraZoomMotStart(1.3f));
            HuPrcChildWait();
        } else {
            MBDlgWinExec(-1, 0x4106);
        }

        if (blocked != 0) {
            switch (masu) {
                case 0x7B:
                    MBMoveNextMasuSet(-1, 6, 0);
                    player->rev |= 1;
                    break;
                case 0x4C:
                    MBMoveNextMasuSet(-1, 6, 4);
                    player->rev &= ~1;
                    break;
                case 0x79:
                    MBMoveNextMasuSet(-1, 9, 2);
                    player->rev |= 1;
                    break;
                default:
                    MBMoveNextMasuSet(-1, 9, 6);
                    player->rev &= ~1;
                    break;
            }
        }
    }
    omDelPrcObj(NULL);
}

// Passing event of a junction: let the player choose the way.
void MB1Ev_Branch13(void) {
    MB1Ev_BranchMain(mb1ev_Branch13Masu, mb1ev_Branch13Link, mb1ev_Branch13Tree);
}

// Runs junction 13 for a player walking backwards with steps left.
void MB1Ev_Branch13Rev(void) {
    if ((MBPlayerGet(CUR_PLAYER)->rev & FLAG_UNK_80) && (mbWalkNum != 0)) {
        MB1Ev_Branch13();
    }
}

// Junction 13, only on space 0x17.
void MB1Ev_Branch13RevAt17(void) {
    GW_PLAYER *player = MBPlayerGet(CUR_PLAYER);

    if (MBMasuLinkMasuIdGet(player->clink, player->cidx) == 0x17) {
        MB1Ev_Branch13Rev();
    }
}

// Set the player's next space, depending on where they came from.
void MB1Ev_RedirectAt5EOr4D(void) {
    GW_PLAYER *player = MBPlayerGet(CUR_PLAYER);
    s16 masu = MBMasuLinkMasuIdGet(player->clink, player->cidx);

    switch (masu) {
        case 0x5E:
            if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x5D) {
                MBMoveNextMasuSet(-1, 5, 3);
                return;
            }
            return;
        case 0x4D:
            if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x58) {
                MBMoveNextMasuSet(-1, 1, 0xD);
            }
            if (player->bidx == -1) {
                player->blink = 1;
                player->bidx = 0xD;
            }
            break;
    }
}

// Passing event of a junction: let the player choose the way.
void MB1Ev_Branch14(void) {
    MB1Ev_BranchMain(mb1ev_Branch14Masu, mb1ev_Branch14Link, mb1ev_Branch14Tree);
}

// On space 0x92: the junction when walking backwards, otherwise a redirect.
void MB1Ev_Branch14At92(void) {
    GW_PLAYER *player = MBPlayerGet(CUR_PLAYER);

    if (MBMasuLinkMasuIdGet(player->clink, player->cidx) == 0x92) {
        if (player->rev & FLAG_UNK_80) {
            if (mbWalkNum != 0) {
                MB1Ev_Branch14();
                return;
            }
        }
        MBMoveNextMasuSet(-1, 1, 0);
    }
}

// Get a yes or no answer from the player or computer.
s32 MB1Ev_YesNoChoiceGet(DecisionTreeNonLeafNode *comTree, s32 comChoice) {
    s32 count = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS] = { 1, 2, 4, 8 };
    s32 pct;
    s32 i;
    s32 j;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                switch ((s32)comTree) {
                    case 0:
                        count = func_800EF0D8_shared_board(0) + 1;
                        break;
                    case 1:
                        count = func_800EF0D8_shared_board(1) + 1;
                        break;
                    case 2:
                        count = comChoice + 1;
                        break;
                    default:
                        count = MBComTreeExec(comTree) + 1;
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

    if (count != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; count != 0; j++) {
            if (--count == 0) {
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
void MB1Ev_MesWinShow(s16 winType, s32 mesId, s16 winArg, s32 playerIndex) {
    s16 size[2];
    s16 winId;

    HuWinMesMaxSizeGet(1, size, mesId);
    winId = MBWinCreate(winType, size, winArg);
    mbDlgWinId = winId;
    HuWinMesSet(winId, mesId, -1, -1);
    HuWinPortraitOpen(winId);
    MBWinPlayerWait(winId, playerIndex);
    HuWinPortraitClose(winId, 0);
    HuWinKill(winId);
}

// Process: keeps the selected item icon hidden.
void MB1Ev_ItemHideLoop(void) {
    while (TRUE) {
        MBStatusItemAttrSet(GwSystem.current_player_index, MBItemSelNoGet(), 0x8000);
        HuPrcVSleep();
    }
}

// Star space event: offer a Star if the player is at the current position.
void MB1Ev_StarMasu(void) {
    Process *process;
    s16 ret;
    s32 choice;
    s16 space = MBMasuCurGet();
    GW_SYSTEM *system = &GwSystem;

    if (MB1Ev_StarCheck(space) == 1) {
        MBDiceNumberKill(system->current_player_index);
        MBPlayerMotionSet(-1, -1, 2U);
        MBPlayerTurnMasu(-1, 8, MB1Ev_StarGuideMasuGet());
        process = HuPrcCurrentGet();
        HuPrcChildLink(process, MBCameraZoomMotStart(1.6f));
        HuPrcChildWait();
        HuAudFXPlay(0x159);
        if (GwPlayer[system->current_player_index].itemTurn != 0) {
            MBDlgWinInsertCreate(0x16, 0x4805, GwPlayer[system->current_player_index].chr + 0x1C00, 0, 0, 0, 0);
            MBDlgWinNextWait();
            MBDlgWinClose();
            MBDlgWinKill();
        }
        if (GwPlayer[system->current_player_index].star >= STARS_MAX) {
            MBDlgWinExec(0x16, 0x4804);
            if (D_800A12D0_main != 0) {
                HuSndMusFadeOut(D_800C9930_main, 0x3C);
                HuSndMusStart(D_800CE198_main);
                HuAudSeqVolFadeOut(0);
                HuAudSeqVolFadeIn(0x5A);
                D_800C9930_main = -1;
            }
            MBDiceNumberDisp(system->current_player_index);
            process = HuPrcCurrentGet();
            HuPrcChildLink(process, MBCameraZoomMotStart(1.3f));
            HuPrcChildWait();
        } else if (GwPlayer[system->current_player_index].coin >= 20) {
        choiceLoop:
            MBDlgWinInsertCreate(0x16, 0x4800, GwPlayer[system->current_player_index].chr + 0x1C00, 0, 0, 0, 0);
            ret = MB1Ev_YesNoChoiceGet((void *)2, 0);
            MBDlgWinClose();
            MBDlgWinKill();
            switch (ret) {
                case 0:
                    MBCoinChangeCreate(system->current_player_index, -0x14);
                    MBCoinTakeCreate(system->current_player_index, -0x14);
                    HuPrcSleep(30);
                    MBDlgWinExec(0x16, 0x4802);
                    if (D_800A12D0_main != 0) {
                        HuAudSeqStop();
                        HuSndMusFadeOut(D_800C9930_main, 0x3C);
                        ret = -1;
                        D_800C9930_main = -1;
                    } else {
                        HuAudSeqFadeOut(0x5A);
                    }
                    MB1Ev_StarGetStart(mb1_StarModel);
                    HuPrcSleep(30);
                    func_800EDA58_shared_board();
                    func_800FF7F0_shared_board(2);
                    break;
                case 1:
                    if (D_800A12D0_main != 0) {
                        HuSndMusFadeOut(D_800C9930_main, 0x3C);
                        HuSndMusStart(D_800CE198_main);
                        HuAudSeqVolFadeOut(0);
                        HuAudSeqVolFadeIn(0x5A);
                        D_800C9930_main = -1;
                    }
                    MBDlgWinExec(0x16, 0x4803);
                    MBDiceNumberDisp(system->current_player_index);
                    process = HuPrcCurrentGet();
                    HuPrcChildLink(process, MBCameraZoomMotStart(1.3f));
                    HuPrcChildWait();
                    break;
                case 2:
                    MB1_MapScroll();
                    goto choiceLoop;
            }
        } else {
            MBDlgWinExec(0x16, 0x4801);
            if (D_800A12D0_main != 0) {
                HuSndMusFadeOut(D_800C9930_main, 0x3C);
                HuSndMusStart(D_800CE198_main);
                HuAudSeqVolFadeOut(0);
                HuAudSeqVolFadeIn(0x5A);
                D_800C9930_main = -1;
            }
            MBDiceNumberDisp(system->current_player_index);
            process = HuPrcCurrentGet();
            HuPrcChildLink(process, MBCameraZoomMotStart(1.3f));
            HuPrcChildWait();
        }
    }
    MB1Ev_RedirectAt5EOr4D();
    return;
}

// Bank space event: pay in when passing, collect when landing on it.
void MB1Ev_BankMasu(void) {
    char numStr[16];
    char totalStr[16];
    Vec dir;
    SpaceData *bankSpace;
    SpaceData *pos;
    Object *bank;
    Object *coins;
    f32 base;
    f32 angle;
    s16 masu = MBMasuCurGet();
    s32 useItem = 0;
    s32 ret;
    s32 idx;
    s16 coin;
    GW_SYSTEM *system = &GwSystem;

    pos = NULL;
    bankSpace = NULL;

    if (MBDiceValGet(system->current_player_index) <= 0) {
        MBPlayerVibrate(-1, 3);
    }
    MBPlayerMotionSet(-1, -1, 2);

    switch (masu) {
        case 0x37:
            MBPlayerTurnMasu(-1, 8, 0x71);
            pos = MBMasuGet(0x71);
            bankSpace = MBMasuGet(0x37);
            break;
        case 0x17:
            MBPlayerTurnMasu(-1, 8, 0x6F);
            pos = MBMasuGet(0x6F);
            bankSpace = MBMasuGet(0x17);
            break;
    }

    HuPrcSleep(8);
    if (MBDiceValGet(system->current_player_index) > 0) {
        MBDiceNumberKill(system->current_player_index);
    }

    HuAudFXPlay(0x114);
    bank = MBModelCreate(0x32, NULL);
    MBModelTempAllocFree(bank);
    HuVecSubtract(&dir, &bankSpace->coords, &pos->coords);
    MBVecNormalize(&dir);
    HuVecCopy3F(&bank->rot, &dir);
    bank->scale.y = 0.0f;
    HuVecCopy3F(&bank->coords, &pos->coords);
    MBMotionSet(bank, -1, 1);
    MBModelDispFlagOn(bank);

    coins = MBModelCreate(0x35, mb1ev_BankMotionTbl);
    MBModelTempAllocFree(coins);
    HuVecCopy3F(&coins->rot, &dir);
    HuVecCopy3F(&coins->coords, &pos->coords);
    coins->scale.z = 1.2f;
    coins->scale.x = 1.2f;
    coins->scale.y = 1.2f;
    MBModelDispOff(coins);

    base = 1.0f / sindf(50.0f);
    for (angle = 0.0f; angle < 90.0f; angle += 11.25f) {
        bank->scale.y = sindf(angle) * base;
        bank->scale.x = (sindf(angle) * base * 0.2f) + 0.8f;
        bank->scale.z = (sindf(angle) * base * 0.2f) + 0.8f;
        HuPrcVSleep();
    }
    for (; 50.0f < angle; angle -= 11.25f) {
        bank->scale.y = sindf(angle) * base;
        bank->scale.x = (sindf(angle) * base * 0.2f) + 0.8f;
        bank->scale.z = (sindf(angle) * base * 0.2f) + 0.8f;
        HuPrcVSleep();
    }
    bank->scale.y = 1.0f;
    bank->scale.x = 1.0f;
    bank->scale.z = 1.0f;
    MBModelDispFlagOn(coins);

    if (MBItemFind(-1, 0xF) != -1) {
    loopstart:
        MBDlgWinInsertCreate(-1, 0x3A1D, 0, 0, 0, 0, 0);
        ret = MB1Ev_YesNoChoiceGet(&mb1ev_BankComTree, 0);
        MBDlgWinClose();
        MBDlgWinKill();

        switch (ret) {
            case 0:
                useItem = 1;
                break;
            case 2:
                MB1_MapScroll();
                goto loopstart;
        }
    }

    MBMotionSet(bank, -1, 0);
    Hu3DMotionSpeedSet(bank->omObj1->model[0], 1.2f);
    while (MBMotionCheck(bank) == 0) {
        HuPrcVSleep();
    }
    HuAudFXPlay(0x259);
    MBMotionSet(coins, 0, 0);
    while (MBMotionCheck(coins) == 0) {
        HuPrcVSleep();
    }
    MBMotionSet(coins, -1, 2);

    if (useItem != 0) {
        sprintf(numStr, mb1ev_FormatStr, GwSystem.bank_coins);
        if (GwSystem.bank_coins != 0) {
            MBDlgWinInsertCreate(2, 0x3A1E, (s32)numStr, 0, 0, 0, 0);
        } else {
            MBDlgWinInsertCreate(2, 0x3A1F, (s32)NULL, 0, 0, 0, 0);
        }
        MBDlgWinNextWait();
        MBDlgWinClose();
        MBDlgWinKill();

        if (GwSystem.bank_coins != 0) {
            mbItemBtnF = 0;
            MB1Ev_KoopaKard();
            mbItemBtnF = 1;
        } else {
            MBDlgWinInsertCreate(2, 0x3A21, 0, 0, 0, 0, 0);
            MBDlgWinNextWait();
            MBDlgWinClose();
            MBDlgWinKill();
            idx = MBItemFind(-1, 0xF);
            GwPlayer[system->current_player_index].itemNo[idx] = -1;
            MBItemRemoveEmpty(system->current_player_index);
            MBStatusItemIconSprReinit(system->current_player_index);
        }
        if (MBDiceValGet(system->current_player_index) > 0) {
            MBDiceNumberDisp(system->current_player_index);
        }
    } else if (MBDiceValGet(system->current_player_index) > 0) {
        coin = GwPlayer[system->current_player_index].coin;
        if ((coin != 0) & (coin < 5)) {
            sprintf(numStr, mb1ev_FormatStr, coin);
            sprintf(totalStr, mb1ev_FormatStr,
                    GwSystem.bank_coins + GwPlayer[system->current_player_index].coin);
            MBDlgWinInsertCreate(2, 0x1201, (s32)numStr, (s32)totalStr, 0, 0, 0);
            MBDlgWinClose();
            GwSystem.bank_coins += GwPlayer[system->current_player_index].coin;
            MB1_BankCoinUpdate();
            MBCoinChangeCreate(system->current_player_index,
                               -GwPlayer[system->current_player_index].coin);
            MBCoinTakeCreate(system->current_player_index,
                             -GwPlayer[system->current_player_index].coin);
            HuPrcSleep(30);
            MBDlgWinReopen();
        } else if (GwPlayer[system->current_player_index].coin == 0) {
            sprintf(numStr, mb1ev_FormatStr, GwSystem.bank_coins);
            MBDlgWinInsertCreate(2, 0x1202, (s32)numStr, 0, 0, 0, 0);
        } else {
            sprintf(numStr, mb1ev_FormatStr, GwSystem.bank_coins + 5);
            MBDlgWinInsertCreate(2, 0x1200, (s32)numStr, 0, 0, 0, 0);
            MBDlgWinClose();
            GwSystem.bank_coins += 5;
            MB1_BankCoinUpdate();
            MBCoinChangeCreate(system->current_player_index, -5);
            MBCoinTakeCreate(system->current_player_index, -5);
            HuPrcSleep(30);
            MBDlgWinReopen();
        }
        MBDlgWinNextWait();
        MBDlgWinClose();
        MBDlgWinKill();
        MBDiceNumberDisp(system->current_player_index);
        HuPrcSleep(10);
    } else if (GwSystem.bank_coins != 0) {
        sprintf(numStr, mb1ev_FormatStr, GwSystem.bank_coins);
        MBDlgWinInsertCreate(2, 0x1203, (s32)numStr, 0, 0, 0, 0);
        MBDlgWinNextWait();
        MBDlgWinClose();
        MBCoinChangeCreate(system->current_player_index, GwSystem.bank_coins);
        MBCoinTakeCreate(system->current_player_index, GwSystem.bank_coins);
        GwSystem.bank_coins = 0;
        MB1_BankCoinUpdate();
        MBVecForwardSet(&MBPlayerGet(CUR_PLAYER)->player_obj->rot);
        MBPlayerMotionSet(-1, 5, 0);
        CharFXPlayPlayer(0x274, system->current_player_index);
        HuPrcSleep(30);
        MBPlayerMotionSet(-1, -1, 2);
        MBDlgWinReopen();
        MBDlgWinNextWait();
        MBDlgWinClose();
        MBDlgWinKill();
    } else {
        MBDlgWinExec(2, 0x1204);
    }

    HuAudFXPlay(0x115);
    MBMotionSet(bank, -1, 4);
    Hu3DMotionSpeedSet(bank->omObj1->model[0], 1.2f);
    Hu3DMotionTimeSet(bank->omObj1->model[0],
                       (f32)D_800CCF58_main[HmfModelData[bank->omObj1->model[0]].unk02].unk02);
    while (MBMotionStartCheck(bank) == 0) {
        HuPrcVSleep();
    }
    MBModelDispOff(coins);

    base = 1.0f / sindf(50.0f);
    for (angle = 50.0f; angle < 90.0f; angle += 11.25f) {
        bank->scale.y = sindf(angle) * base;
        bank->scale.x = (sindf(angle) * base * 0.2f) + 0.8f;
        bank->scale.z = (sindf(angle) * base * 0.2f) + 0.8f;
        HuPrcVSleep();
    }
    for (angle = 90.0f; 0.0f < angle; angle -= 11.25f) {
        bank->scale.y = sindf(angle) * base;
        bank->scale.x = (sindf(angle) * base * 0.2f) + 0.8f;
        bank->scale.z = (sindf(angle) * base * 0.2f) + 0.8f;
        HuPrcVSleep();
    }
    bank->scale.y = 0.0f;
    bank->scale.x = 0.0f;
    bank->scale.z = 0.0f;

    MBModelKill(bank);
    MBModelKill(coins);
    MB1Ev_Branch13RevAt17();
}

// Returns the position of an item in the shop's current list, or -1.
s32 MB1Ev_ShopItemIndexGet(s32 item) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (mb1ev_ShopItemEnabled[i] != 0) {
            if (mb1ev_ShopItemList[mb1ev_ShopCurShop]
                                       [mb1ev_ShopCurList][i] == item) {
                return i;
            }
        }
    }
    return -1;
}

// Returns how many items the shop's current list has.
s32 MB1Ev_ShopItemCountGet(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (mb1ev_ShopItemList[mb1ev_ShopCurShop]
                                   [mb1ev_ShopCurList][i] == -1) {
            break;
        }
    }
    return i;
}

// Process: squashes and stretches a sprite once.
void MB1Ev_ShopItemSprBounce(void) {
    f32 angle;
    s32 sprite;
    f32 scaleX;

    sprite = (s32)HuPrcCurrentGet()->user_data;
    MBPlayerGet(GwSystem.current_player_index);
    MBPlayerVibrate(-1, 2);
    HuAudFXPlay(0x15A);
    for (angle = 0.0f; angle < 180.0f; angle += 20.0f) {
        scaleX = (sindf(angle) * 1.5f) + 1.0f;
        HuSprScaleSet(sprite, 0, scaleX, 1.0f - (sindf(angle) * 0.5f));
        HuPrcVSleep();
    }

    for (; angle < 360.0f; angle += 20.0f) {
        scaleX = (sindf(angle) * 0.5f) + 1.0f;
        HuSprScaleSet(sprite, 0, scaleX, 1.0f - (sindf(angle) * 0.25f));
        HuPrcVSleep();
    }
    HuSprScaleSet(sprite, 0, 1.0f, 1.0f);
    omDelPrcObj(NULL);
}

// Item shop event.
void MB1Ev_ShopMasu(void) {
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
        case 0x77:
            camMasu = 0x73;
            spaceA = MBMasuGet(0x73);
            spaceB = MBMasuGet(0x77);
            mb1ev_ShopSide = 0;
            break;
        case 0x7C:
            camMasu = 0x6E;
            spaceA = MBMasuGet(0x6E);
            spaceB = MBMasuGet(0x7C);
            mb1ev_ShopSide = 1;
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
            effectModel = MBModelCreate(0x39, mb1ev_ShopMotionTbl2);
        } else {
            effectModel = MBModelCreate(0x1B, mb1ev_ShopMotionTbl1);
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
        MBDlgWinExec(dlgWin, mb1ev_ShopTbl4[shopIdx]);
        goto end;
    }
    if (MBItemFindEmpty(system->current_player_index) == -1) {
        MBDlgWinExec(dlgWin, mb1ev_ShopTbl3[shopIdx]);
        goto end;
    }
    if (GwPlayer[system->current_player_index].coin < 5) {
        MBDlgWinExec(dlgWin, mb1ev_ShopTbl2[shopIdx]);
        goto end;
    }

itemSelect:
    MBDlgWinCreate(dlgWin, mb1ev_ShopTbl1[shopIdx]);
    choice = MB1_ComShopEnterChoice();
    MBDlgWinClose();
    MBDlgWinKill();

    switch (choice) {
        case 0:

        restart:
            i = BoardGetTurnTier(-1);
            row = mb1ev_ShopItemTbl[shopIdx][i][BoardPlayerRankCalc(system->current_player_index)];
            count = 0;
            for (j = 0; j < 7; j++) {
                if (mb1ev_ShopItemList[shopIdx][row][j] == -1) {
                    continue;
                }
                if (mb1ev_ShopItemList[shopIdx][row][j] >= 6) {
                    break;
                }
                enabled[j] = 1;
                count++;
            }
            i = 0;
            for (; j < 7; j++, i++) {
                enabled[j] = 1;
                itemFlags[i][0] = 0;
                if (mb1ev_ShopItemList[shopIdx][row][j] == -1) {
                    continue;
                }
                if (D_80100F94_shared_board[mb1ev_ShopItemList[shopIdx][row][j]] >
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

            MBDlgWinInsertCreate(dlgWin, mb1ev_ShopItemPos[row][slot = shopIdx], (s32)itemFlags[0],
                                 (s32)itemFlags[1], (s32)itemFlags[2], (s32)itemFlags[3], (s32)itemFlags[4]);
            func_800ECAA8_shared_board(0);
            mb1ev_ShopCurShop = slot;
            mb1ev_ShopCurList = row;
            mb1ev_ShopItemEnabled = enabled;
            sel = MB1_ComShopItemChoice(enabled);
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
            shopTable = mb1ev_ShopItemList;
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
                    mb1ev_ShopItemList[shopIdx][row][sel];
                item = mb1ev_ShopItemList[shopIdx][row][sel];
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

            if (mb1ev_ShopItemList[shopIdx][row][sel] == 0x13) {
                while (MBItemFindEmpty(system->current_player_index) != -1) {
                    row2 = mb1ev_ShopItemCountTbl[shopIdx][BoardGetTurnTier(-1)]
                                                  [BoardPlayerRankCalc(system->current_player_index)];
                    randVal = MBRand(100.0f);
                    for (i = 0; i < 10; i++) {
                        if (randVal < mb1ev_ShopPatternTbl[shopIdx][row2][i]) {
                            break;
                        }
                    }
                    item = mb1ev_ShopPatternPickTbl[shopIdx][i];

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
                    prc = omAddPrcObj(MB1Ev_ShopItemSprBounce, 0x4002, 0, 0);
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
            MBDlgWinExec(dlgWin, mb1ev_ShopTbl5[shopIdx]);
            break;
        case 2:
            if (camMasu == -1) {
                MB1_MapScrollCancel();
                D_800CB99C_main = 1;
                omAllPause();
            } else {
                MB1_MapScroll();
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
void MB1Ev_TeresaFadeIn(Object *obj) {
    s32 i;

    MBModelDispOn(obj);

    for (i = 0; i < 256; i += 12, HuPrcVSleep()) {
        Hu3DModelTPLvlSet(obj->omObj1->model[0], i);
        Hu3DModelTPLvlSet(obj->omObj2->model[0], i);
    }
    Hu3DModelTPLvlSet(obj->omObj1->model[0], 0xFF);
    Hu3DModelTPLvlSet(obj->omObj2->model[0], 0xFF);
}

// Fades a model out and hides it.
void MB1Ev_TeresaFadeOut(Object *obj) {
    s32 i;

    for (i = 255; i >= 0; i -= 12, HuPrcVSleep()) {
        Hu3DModelTPLvlSet(obj->omObj1->model[0], i);
        Hu3DModelTPLvlSet(obj->omObj2->model[0], i);
    }

    Hu3DModelTPLvlSet(obj->omObj1->model[0], 0);
    Hu3DModelTPLvlSet(obj->omObj2->model[0], 0);
    MBModelDispOff(obj);
}

// Takes one star from a player unless they hold a Boo Repellant. Returns 1 if the star was lost.
s32 MB1Ev_TeresaStarSteal(s32 playerIndex) {
    void *data;
    s16 grpId;
    s16 sprId;
    s32 hasCharm;
    s32 frames;
    s32 i;

    hasCharm = 0;
    grpId = HuSprGrpCreate(1, 5);
    data = DataRead(0x13020E);
    sprId = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(grpId, 0, sprId, 0);
    HuSprPriSet(grpId, 0, 0xA);
    HuSprAnmModeSet(grpId, 0, 0);
    HuSprAttrSet(grpId, 0, 0x1000);
    HuSprPosSet(grpId, 0,
                       mb1ev_TeresaSprPos[playerIndex][0],
                       mb1ev_TeresaSprPos[playerIndex][1]);
    HuSprAlphaSet(grpId, 0, 0);
    HuAudFXPlay(0x134);

    for (i = 0; i < 17; i++) {
        HuSprPosSet(grpId, 0,
                           (i * mb1ev_TeresaSprVel[playerIndex][0]) + mb1ev_TeresaSprPos[playerIndex][0],
                           (i * mb1ev_TeresaSprVel[playerIndex][1]) + mb1ev_TeresaSprPos[playerIndex][1]);
        HuSprAlphaSet(grpId, 0, i * 0x10);
        HuPrcVSleep();
    }
    HuSprAlphaSet(grpId, 0, 0xFF);

    if (MBItemFind(playerIndex, ITEM_BOO_REPELLENT) != -1) {
        hasCharm = 1;
        omAddPrcObj(MB1Ev_BooRepellent, 0x4002, 0, 0)->user_data = (void *)playerIndex;
    }

    if (hasCharm == 0) {
        GwPlayer[playerIndex].star--;
    }

    MBPlayerVibrate(playerIndex, 5);
    HuAudFXPlay(0x257);

    if (hasCharm != 0) {
        frames = 120;
    } else {
        frames = 30;
    }

    for (i = 0; i < frames; i++) {
        HuSprPosSet(grpId, 0,
                           (mb1ev_TeresaSprVel[playerIndex][0] * 16.0f) + mb1ev_TeresaSprPos[playerIndex][0],
                           (mb1ev_TeresaSprVel[playerIndex][1] * 16.0f) + mb1ev_TeresaSprPos[playerIndex][1] + (sindf(i * 90) * 4.0f));
        HuPrcVSleep();
    }

    for (i = 16; i >= 0; i--) {
        HuSprPosSet(grpId, 0,
                           (i * mb1ev_TeresaSprVel[playerIndex][0]) + mb1ev_TeresaSprPos[playerIndex][0],
                           (i * mb1ev_TeresaSprVel[playerIndex][1]) + mb1ev_TeresaSprPos[playerIndex][1]);
        HuSprAlphaSet(grpId, 0, i * 0x10);
        HuPrcVSleep();
    }

    HuSprGrpKill(grpId);
    HuSprKill(sprId);
    return hasCharm == 0;
}

// Process: closes the message window and removes it.
void MB1Ev_MesWinCloseProc(void) {
    MBWinCloseKill();
    omDelPrcObj(NULL);
}

// TODO: gotos and why is "i" compared against unsigned values in the loop at the end?
s32 MB1Ev_TeresaSteal(s32 playerIndex) {
    s32 hasCharm;
    s16 booGrp;
    s16 booSpr;
    s16 chrGrp;
    s16 chrSpr;
    UnkVibrateProcess *vib;
    void *file;
    s16 sfxTimer;
    s32 count;
    s32 hold;
    s32 shake;
    s32 pulled;
    s16 pull;
    s32 mesNum;
    f32 angle;
    s32 i;
    s32 j;
    s32 coinsRet;
    s32 rand;
    s32 base;

    hasCharm = 0;
    booGrp = HuSprGrpCreate(1, 5);
    file = DataRead(0x13020E);
    booSpr = HuSprResRead(file);
    DataClose(file);
    HuSprResSet(booGrp, 0, booSpr, 0);
    HuSprPriSet(booGrp, 0, 0xA);
    HuSprAnmModeSet(booGrp, 0, 0);
    HuSprAttrSet(booGrp, 0, 0x1000);
    HuSprPosSet(booGrp, 0,
                       mb1ev_TeresaSprPos[playerIndex][0],
                       mb1ev_TeresaSprPos[playerIndex][1]);
    HuSprAlphaSet(booGrp, 0, 0);

    chrGrp = HuSprGrpCreate(1, 5);
    pulled = 0;
    file = DataRead(D_80101040_shared_board[GwPlayer[playerIndex].chr]);
    chrSpr = HuSprResRead(file);
    DataClose(file);
    HuSprResSet(chrGrp, 0, chrSpr, 0);
    HuSprPriSet(chrGrp, 0, 0xA);
    HuSprAnmModeSet(chrGrp, 0, 1);

    if (playerIndex & 1) {
        HuSprAttrSet(chrGrp, 0, 0x1001);
    } else {
        HuSprAttrSet(chrGrp, 0, 0x1000);
    }

    if (MBItemFind(playerIndex, ITEM_BOO_REPELLENT) != -1) {
        HuSprAttrSet(chrGrp, 0, 0x8000);
    }

    HuSprPosSet(chrGrp, 0,
                       (mb1ev_TeresaSprPos[playerIndex][0] -
                        (mb1ev_TeresaSprVel[playerIndex][0] * 16.0f)) -
                           8.0f,
                       (mb1ev_TeresaSprVel[playerIndex][1] * 16.0f) +
                           mb1ev_TeresaSprPos[playerIndex][1]);
    HuSprAlphaSet(chrGrp, 0, 0);

    HuAudFXPlay(0x133);
    for (i = 0; i < 17; i++, HuPrcVSleep()) {
        HuSprPosSet(booGrp, 0,
                           (i * mb1ev_TeresaSprVel[playerIndex][0]) + mb1ev_TeresaSprPos[playerIndex][0],
                           (i * mb1ev_TeresaSprVel[playerIndex][1]) + mb1ev_TeresaSprPos[playerIndex][1]);
        HuSprAlphaSet(booGrp, 0, i * 0x10);
        HuSprAlphaSet(chrGrp, 0, i * 0x10);
    }
    HuSprAlphaSet(booGrp, 0, 0xFF);
    HuSprAlphaSet(chrGrp, 0, 0xFF);

    if (MBItemFind(playerIndex, ITEM_BOO_REPELLENT) != -1) {
        mesNum = 0x620F;
    } else {
        mesNum = 0x620E;
    }
    MBWinInsertOpen(mesNum, (char *)mbCharNameMesTbl[GwPlayer[playerIndex].chr], 0, 0, 0, 0);
    MBPlayerVibrate(playerIndex, 2);
    MBWinWaitForPlayer(playerIndex);

    if (MBItemFind(playerIndex, ITEM_BOO_REPELLENT) != -1) {
        omAddPrcObj(MB1Ev_MesWinCloseProc, 0x1000, 0, 0);
        HuPrcSleep(0x14);
    }

    count = 0;
    hold = 0;
    if (MBItemFind(playerIndex, ITEM_BOO_REPELLENT) != -1) {
        count = 1;
        hasCharm = 1;
        omAddPrcObj(MB1Ev_BooRepellent, 0x4002, 0, 0)->user_data = (void *)playerIndex;
    }

    HuAudFXPlay(0x133);
    vib = MBPlayerVibrateObjCreate(playerIndex, 3, 5);
    sfxTimer = MBRand(10.0f) + 1;

    for (i = 0, shake = 0; i < 0x78; i++, HuPrcVSleep(), sfxTimer--) {
        if (sfxTimer == 0) {
            HuAudFXPlay(0x257);
            sfxTimer = MBRand(15.0f) + 30;
        }
        if (hold >= 2) {
            hold--;
        }

        if (hold == 0) {
            HuSprPosSet(booGrp, 0,
                               (mb1ev_TeresaSprVel[playerIndex][0] * 16.0f) +
                                   mb1ev_TeresaSprPos[playerIndex][0],
                               (mb1ev_TeresaSprVel[playerIndex][1] * 16.0f) +
                                   mb1ev_TeresaSprPos[playerIndex][1] + (2.0f * sindf(i * 90)));
        } else if (hold == 9) {
            angle = shake * 90;
            HuSprPosSet(booGrp, 0,
                               (mb1ev_TeresaSprVel[playerIndex][0] * 16.0f) +
                                   mb1ev_TeresaSprPos[playerIndex][0] + (2.0f * sindf(angle)),
                               (mb1ev_TeresaSprVel[playerIndex][1] * 16.0f) +
                                   mb1ev_TeresaSprPos[playerIndex][1]);
            HuSprPosSet(chrGrp, 0,
                               (mb1ev_TeresaSprPos[playerIndex][0] - 8.0f) + (2.0f * sindf(angle)),
                               (mb1ev_TeresaSprVel[playerIndex][1] * 16.0f) +
                                   mb1ev_TeresaSprPos[playerIndex][1]);
            shake++;
        }

        if (GwPlayer[playerIndex].stat & 1) {
            if (hold != 0) {
                if (GwPlayer[playerIndex].cpu_difficulty == CPU_EASY) {
                    if ((6 - MBRand(3.0f)) >= hold) {
                        goto skip;
                    }
                } else if (GwPlayer[playerIndex].cpu_difficulty == CPU_NORMAL) {
                    if ((7 - MBRand(3.0f)) >= hold) {
                        goto skip;
                    }
                } else if (GwPlayer[playerIndex].cpu_difficulty == CPU_HARD) {
                    if ((8 - MBRand(3.0f)) >= hold) {
                        goto skip;
                    }
                } else {
                    if ((9 - MBRand(2.0f)) >= hold) { // CPU_VERY_HARD
                        goto skip;
                    }
                }
                goto dummy;
            }
            goto skip;
        } else {
            pull = D_800C9520_main[GwPlayer[playerIndex].pad] & A_BUTTON;
        }

        if (pull != 0) {
        skip:
            if (hasCharm == 0) {
                count++;
                hold = 0xA;
                if (pulled == 0) {
                    HuSprAnmSet(chrGrp, 0, 1, 0);
                    HuSprAnmModeSet(chrGrp, 0, 1);
                    pulled = 1;
                    HuSprPosSet(chrGrp, 0,
                                       mb1ev_TeresaSprPos[playerIndex][0] - 8.0f,
                                       (mb1ev_TeresaSprVel[playerIndex][1] * 16.0f) +
                                           mb1ev_TeresaSprPos[playerIndex][1]);
                }
            }
        }

    dummy:
        if ((hold == 0) && (pulled == 1)) {
            HuSprAnmSet(chrGrp, 0, 0, 0);
            HuSprAnmModeSet(chrGrp, 0, 1);
            pulled = 0;
            HuSprPosSet(chrGrp, 0,
                               (mb1ev_TeresaSprPos[playerIndex][0] -
                                (mb1ev_TeresaSprVel[playerIndex][0] * 16.0f)) -
                                   8.0f,
                               (mb1ev_TeresaSprVel[playerIndex][1] * 16.0f) +
                                   mb1ev_TeresaSprPos[playerIndex][1]);
        }
    }

    MBPlayerVibrateObjKill(vib);
    if (hasCharm == 0) {
        omAddPrcObj(MB1Ev_MesWinCloseProc, 0x1000, 0, 0);
    }

    if (count == 0) {
        for (i = 0x10; i >= 0; i -= 2, HuPrcVSleep()) {
            HuSprPosSet(booGrp, 0,
                               (i * mb1ev_TeresaSprVel[playerIndex][0]) +
                                   mb1ev_TeresaSprPos[playerIndex][0],
                               (i * mb1ev_TeresaSprVel[playerIndex][1]) +
                                   mb1ev_TeresaSprPos[playerIndex][1]);
            HuSprAlphaSet(booGrp, 0, i * 0x10);
            HuSprAlphaSet(chrGrp, 0, i * 0x10);
        }
    } else {
        for (i = 0x10; i >= -0x10; i -= 2, HuPrcVSleep()) {
            HuSprPosSet(booGrp, 0,
                               (i * mb1ev_TeresaSprVel[playerIndex][0]) +
                                   mb1ev_TeresaSprPos[playerIndex][0],
                               (i * mb1ev_TeresaSprVel[playerIndex][1]) +
                                   mb1ev_TeresaSprPos[playerIndex][1]);
            HuSprPosSet(chrGrp, 0,
                               (((i - 0x10) * mb1ev_TeresaSprVel[playerIndex][0]) +
                                mb1ev_TeresaSprPos[playerIndex][0]) -
                                   8.0f,
                               (i * mb1ev_TeresaSprVel[playerIndex][1]) +
                                   mb1ev_TeresaSprPos[playerIndex][1]);
            if (hasCharm != 0) {
                i -= 2;
            }
        }

        HuSprAnmSet(chrGrp, 0, 0, 0);
        HuSprAnmModeSet(chrGrp, 0, 1);
        for (i = 0x10; i >= 0; i -= 2, HuPrcVSleep()) {
            HuSprAlphaSet(booGrp, 0, i * 0x10);
        }
    }

    HuSprGrpKill(booGrp);
    HuSprKill(booSpr);
    HuSprGrpKill(chrGrp);
    HuSprKill(chrSpr);

    pulled = -2;
    if (hasCharm == 0) {
        for (i = 0; i < sizeof(mb1ev_TeresaCoinByTurn) / sizeof(mb1ev_TeresaCoinByTurn[0]); i++) {
            if ((GwSystem.current_turn >= mb1ev_TeresaCoinByTurn[i][0]) &&
                (GwSystem.current_turn <= mb1ev_TeresaCoinByTurn[i][1])) {
                break;
            }
        }
        pulled = mb1ev_TeresaCoinByTurn[i][2];
        for (i = 0; i < (sizeof(mb1ev_TeresaCoinTbl) / sizeof(u8)) / 3; i++) {
            if ((count >= mb1ev_TeresaCoinTbl[i][0]) &&
                (count <= mb1ev_TeresaCoinTbl[i][1])) {
                break;
            }
        }
        pulled = pulled - mb1ev_TeresaCoinTbl[i][2];
        if (pulled >= GwPlayer[playerIndex].coin) {
            pulled = -1;
        }
    }
    return pulled;
}

const char mb1ev_FormatStr[] = "%d";

// A coin flies from one player's Boo theft to the other.
void MB1Ev_TeresaCoin(void) {
    Object *coin;
    Object *src;
    f32 angle;
    f32 y;

    src = HuPrcCurrentGet()->user_data;

    coin = MBModelLinkCreate(mb1ev_TeresaCoinModel);
    HuVecCopy3F(&coin->coords, &src->coords);
    HuVecCopyXYZ(&coin->scale, 2.0f, 2.0f, 2.0f);
    coin->velocity.x = src->velocity.x + 10.0f;
    MBModelDispOn(coin);

    angle = MBRand(360.0f);
    while (1) {
        HuPrcVSleep();
        coin->velocity.x += 1.5;
        if ((src->velocity.x + 35.0f) <= coin->velocity.x) {
            break;
        }
        angle += 40.0f;
        HuMtxRotYF(HmfModelData[coin->omObj1->model[0]].mtx, angle);
    }
    MBModelKill(coin);
    omDelPrcObj(NULL);
}

// Start one of Boo's flying coins.
void MB1Ev_TeresaCoinCreate(void *teresa) {
    omAddPrcObj(MB1Ev_TeresaCoin, 0x1000, 0, 0)->user_data = teresa;
}

// Boo event: pay to have Boo steal coins or a Star.
void MB1Ev_Teresa(void) {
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
    if (spaceId != 0x92) {
        modelIsLinked = -1;
        camMasu = -1;
        boo = MBModelLinkCreate(mb1_TeresaGuideModel);
        MBModelDispOff(boo);
        booVelocity = 30.0f;
        boo->velocity.x = booVelocity;
        space = MBMasuGet(spaceId);
        HuVecCopyXYZ(&boo->coords, space->coords.x, space->coords.y + 10.0f, space->coords.z);
    } else {
        modelIsLinked = 0;
        camMasu = 0x6A;
        space = MBMasuGet(0x6A);
        boo = mb1_TeresaModel[0];
        HuAudFXPlay(0x125);
        model = MBModelCreate(0x33, NULL);
        if (mb1ev_TeresaMotionTbl[sys->current_board_index] != 0) {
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
            if (mb1ev_TeresaMotionTbl[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        for (; angle > 50.0f; angle -= 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.99f + 0.01f;
            model->scale.z = sindf(angle) * scale * 0.99f + 0.01f;
            if (mb1ev_TeresaMotionTbl[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        model->scale.y = 1.0f;
        model->scale.x = 1.0f;
        model->scale.z = 1.0f;
        if (mb1ev_TeresaMotionTbl[sys->current_board_index] != 0) {
            model->scale.x = -1.0f;
        }
        MBMotionSet(model, -1, 0);
        Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
        while (MBMotionCheck(model) == 0) {
            HuPrcVSleep();
        }
    }
    HuAudFXPlay(0x257);
    MB1Ev_TeresaFadeIn(boo);
    space = MBMasuGet(spaceId);
    spaceId = camMasu;
    if (spaceId != -1) {
        MBModelTurnCreate(boo, &space->coords, 5);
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
    menuResult = MB1_ComTeresaTypeChoice(choices);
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
    playerChoice = MB1_ComTeresaPlayerChoice(choices);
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
                MB1_MapScrollCancel();
                D_800CB99C_main = 1;
                omAllPause();
            } else {
                MB1_MapScroll();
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
        if (rank < mb1ev_TeresaResultMesLimit[i]) {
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
            if (GwSystem.current_turn >= mb1ev_TeresaCoinByTurn[i][0] &&
                GwSystem.current_turn <= mb1ev_TeresaCoinByTurn[i][1]) {
                break;
            }
        }
        estimatedAmount = mb1ev_TeresaCoinByTurn[i][2];
        if (selectedByCpu == 0) {
            MBDlgWinExec(7, MBRand(6.0f) + 0x6207);
        } else {
            MBDlgWinExec(7, 0x620D);
        }
    }
    MB1Ev_TeresaFadeOut(boo);
    if (menu == 0) {
        resultAmount = MB1Ev_TeresaSteal(target);
        MB1Ev_TeresaFadeIn(boo);
        if (resultAmount != -2) {
            if (resultAmount == -1) {
                resultAmount = GwPlayer[target].coin;
                sprintf(inserts[0], mb1ev_FormatStr, resultAmount);
                MBDlgWinInsertCreate(7, 0x6214, (s32)inserts[0], 0, 0, 0, 0);
            } else {
                sprintf(inserts[0], mb1ev_FormatStr, resultAmount);
                amountDifference = estimatedAmount - resultAmount;
                for (i = 0; i < 4; i++) {
                    if (amountDifference >= mb1ev_TeresaComRankOdds[i]) {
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
            mb1ev_TeresaCoinModel = MBModelCreate(0x19, NULL);
            MBModelTempAllocFree(mb1ev_TeresaCoinModel);
            MBModelDispOff(mb1ev_TeresaCoinModel);
            coinEffect = MBPlayerVibrateObjCreate(target, 3, 5);
            while (resultAmount != 0) {
                angle += rate;
                if (angle >= 1.0f) {
                    angle -= 1.0f;
                    MB1Ev_TeresaCoinCreate(boo);
                    MBCoinTakeCreate(sys->current_player_index, 1);
                    MBCoinTakeCreateSound(target, -1, 0);
                    resultAmount--;
                }
                HuPrcVSleep();
            }
            MBPlayerVibrateObjKill(coinEffect);
            HuPrcSleep(20);
            MBModelKill(mb1ev_TeresaCoinModel);
            MBVecForwardSet(&MBPlayerGet(-1)->player_obj->rot);
            MBPlayerMotionSet(-1, 5, 0);
            HuPrcSleep(5);
            CharFXPlayPlayer(0x274, sys->current_player_index);
            HuPrcSleep(45);
            mbItemBtnF = 1;
            goto outcomeDone;
        }
    } else {
        i = MB1Ev_TeresaStarSteal(target);
        MB1Ev_TeresaFadeIn(boo);
        if (i != 0) {
            MBDlgWinExec(7, 0x6205);
            mb1ev_StarGetVar = 1;
            MB1Ev_StarGetStart(boo);
            mb1ev_StarGetVar = 0;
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
    MB1Ev_TeresaFadeOut(boo);
    MBDlgWinExec(7, 0x6203);
    goto finishMenu;

menuResultThree:
    if (modelIsLinked == -1) {
        MB1_MapScrollCancel();
        D_800CB99C_main = 1;
        omAllPause();
    } else {
        MB1_MapScroll();
    }
    goto restartMenu;

finishMenu:
    if (menu != 2) {
        MB1Ev_TeresaFadeOut(boo);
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
            if (mb1ev_TeresaMotionTbl[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        for (angle = 90.0f; angle > 0.0f; angle -= 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.2f + 0.8f;
            model->scale.z = sindf(angle) * scale * 0.2f + 0.8f;
            if (mb1ev_TeresaMotionTbl[sys->current_board_index] != 0) {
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
    MB1Ev_Branch14At92();
}

// Close the first gate.
void MB1Ev_KeyGate1Close(void) {
    MB1Ev_KeyGateCloseStart(0);
}

// Close the second gate.
void MB1Ev_KeyGate2Close(void) {
    MB1Ev_KeyGateCloseStart(1);
}

// Creates one sparkle that drifts, grows and fades.
omObjData *MB1Ev_SparkleCreate(Vec *pos, f32 grow, f32 fade, s16 killWhenDone, Vec *velocity, s32 altColor) {
    Object *model;
    SparkleWork *work;
    omObjData *sparkle;

    sparkle = omAddObj(0x1F4, 0, 0, -1, MB1Ev_SparkleMain);
    work = sparkle->data = HuMemAllocTag(sizeof(SparkleWork), 0x7918);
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
    return sparkle;
}

// Move, grow and fade one light effect, then remove or stop it.
void MB1Ev_SparkleMain(omObjData *object) {
    Object *obj;
    SparkleWork *work;
    f32 value;

    work = object->data;
    obj = work->model;
    HuVecAdd(&obj->coords, &obj->coords, &work->vel);
    value = obj->scale.z + work->grow;
    obj->scale.z = value;
    obj->scale.y = value;
    obj->scale.x = value;
    work->alpha = work->alpha - work->fade;
    if (work->alpha < 0.0f) {
        work->alpha = 0.0f;
        if (work->killF != 0) {
            MBModelKill(work->model);
            omDelObj(object);
            return;
        }
        omSetStatBit(object, 8);
    }
    Hu3DModelTPLvlSet(obj->omObj1->model[0], work->alpha);
}

// Item use: the Magic Lamp takes the player toward the Star.
void MB1Ev_ItemMajinLamp(void) {
    Vec pos;
    s8 link;
    s8 idx;
    GW_PLAYER *player;
    Object *lamp;
    UnkVibrateProcess *vib;
    f32 y;
    s32 angle;
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    player = MBPlayerGet(CUR_PLAYER);
    MB1Ev_ItemUseStart();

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
        Vec particleDir[8] = {
            {
                1.0f,
                1.0f,
                1.0f,
            },
            { 1.0f, 2.0f, 1.0f },
            { 0.0f, 2.0f, 1.0f },
            { -1.0f, 1.0f, 1.0f },
            { -1.0f, -1.0f, 1.0f },
            { 0.0f, -1.0f, 1.0f },
            { -1.0f, 2.0f, 1.0f },
            { 1.0f, -1.0f, 1.0f }
        };

        lamp->coords.y = (2.0f * sindf(angle)) + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB1Ev_SparkleCreate(&pos, 0.1f, 2.0f, 1, &particleDir[(i / 2) & 7], 0);
        }
        angle += 0x14;
        HuPrcVSleep();
        i++;
    }

    MBPlayerVibrateObjKill(vib);
    WipeColorSet(0xFF, 0xFF, 0xFF);

    MBMasuLinkFind(
        mb1ev_StarMasu[system->star_spawn_indices[system->current_star_spawn]], &link, &idx);
    player->clink = link;
    player->cidx = idx;
    player->nlink = link;
    player->nidx = idx + 1;
    player->blink = link;
    player->bidx = idx - 1;
    player->rev &= ~FLAG_REV;

    func_800FC9E0_shared_board();
    HuAudFXPlay(0x128);
    omAllResume();
    while (1) {
        // for (; angle != 0x500; i++, HuPrcVSleep(), angle += 0x14) {
        Vec particleDir2[8] = {
            {
                1.0f,
                1.0f,
                1.0f,
            },
            { 1.0f, 2.0f, 1.0f },
            { 0.0f, 2.0f, 1.0f },
            { -1.0f, 1.0f, 1.0f },
            { -1.0f, -1.0f, 1.0f },
            { 0.0f, -1.0f, 1.0f },
            { -1.0f, 2.0f, 1.0f },
            { 1.0f, -1.0f, 1.0f }
        };

        lamp->coords.y = (2.0f * sindf(angle)) + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB1Ev_SparkleCreate(&pos, 0.1f, 2.0f, 1, &particleDir2[(i / 2) & 7], 0);
        }

        i++;
        HuPrcVSleep();
        angle += 0x14;

        if (angle == 0x500) {
            HuSndMusPause(0);
        }
    }
}

// Run the Star space event after the Magic Lamp.
void MB1Ev_ItemMajinLampStar(void) {
    D_800A12D0_main = 1;
    MBMasuEventCall(mb1ev_StarMasu[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]], 1);
    D_800A12D0_main = 0;
    if ((func_800FF834_shared_board()) >= 0) {
        HuPrcSleep(-1);
    }
}

// Item use: the Warp Block swaps the player's place with another player.
void MB1Ev_ItemWarpBlock(void) {
    s16 masu;
    s32 target;
    s32 currentPlayerIndex = GwSystem.current_player_index;
    GW_PLAYER *player = MBPlayerGet(CUR_PLAYER);

    MB1Ev_ItemUseStart();
    MBDiceBlockKill(currentPlayerIndex);
    MBPlayerVibrate(-1, 3);
    GWBoardFlagSet(0x11);
    MBDiceBlockCreate(currentPlayerIndex);
    target = func_800EF0D8_shared_board(1);
    omAllResume();
    MBHelpBoardKill();
    HuPrcSleep(5);
    HuPrcSleep(0x19);
    MBPlayerMotionSet(currentPlayerIndex, 2, 0);
    MBModelJumpSet(GwPlayer[currentPlayerIndex].player_obj, 2.0f, -0.3f);
    HuPrcSleep(5);
    MBDiceBlockHit(currentPlayerIndex);
    MBPlayerMotionShiftSet(currentPlayerIndex, -1, 0, 0xA, 2);
    HuPrcSleep(0x14);
    MBItemWarpBlockSwapInit();
    MBItemWarpBlockSwapPlayerSet(target);
    MBItemWarpBlockSwapCreate();
    GWBoardFlagClear(0x11);
    HuAudFXStop(MBDiceBlockCreate(currentPlayerIndex));
    MBDiceBlockHide(currentPlayerIndex);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
    MBDiceValSet(currentPlayerIndex, -1);
    masu = MBMasuLinkMasuIdGet(player->clink, player->cidx);
    MBMasuCurSet(masu);
    MBMasuEventCall(masu, 1);
    if (func_800FF834_shared_board() >= 0) {
        HuPrcSleep(-1);
    }
    MBDiceSoundStart(currentPlayerIndex);
}

void MBStatusItemPosSet(s32 playerNo, s32 itemNo, s16 x, s16 y);

typedef struct ItemMoveWork {
    /* 0x00 */ s16 startX;
    /* 0x02 */ s16 startY;
    /* 0x04 */ s16 endX;
    /* 0x06 */ s16 endY;
    /* 0x08 */ s16 frames;
    /* 0x0A */ s16 sprGrp;
} ItemMoveWork;

// Move the used item's icon to a position.
void MB1Ev_ItemMove(void) {
    f32 iconPos[2];
    ItemMoveWork *work;
    f32 stepX;
    f32 stepY;
    s32 i;

    work = HuPrcCurrentGet()->user_data;
    stepX = (f32)(work->endX - work->startX) / work->frames;
    stepY = (f32)(work->endY - work->startY) / work->frames;

    MBStatusItemSprPosGet(GwSystem.current_player_index, MBItemSelNoGet(), &iconPos[0], &iconPos[1]);

    for (i = 1; i <= work->frames; i++) {
        if (work->sprGrp != -1) {
            HuSprPosSet(work->sprGrp, 0, work->startX + (stepX * i), work->startY + (stepY * i));
        }
        MBStatusItemPosSet(GwSystem.current_player_index, MBItemSelNoGet(),
                           (stepX * i) + iconPos[0],
                           (stepY * i) + iconPos[1]);
        HuPrcVSleep();
    }

    if (work->sprGrp != -1) {
        HuSprPosSet(work->sprGrp, 0, work->endX, work->endY);
    }
    MBStatusItemPosSet(GwSystem.current_player_index, MBItemSelNoGet(),
                       (work->endX + iconPos[0]) - work->startX,
                       (work->endY + iconPos[1]) - work->startY);
    omDelPrcObj(NULL);
}

// Starts sliding an item picture from one point to another. A duration of -1 means 25 frames.
Process *MB1Ev_ItemMoveCreate(s32 sprGrp, s16 startX, s16 startY, s16 endX, s16 endY, s16 frames) {
    Process *process;
    ItemMoveWork *work;

    process = omAddPrcObj(MB1Ev_ItemMove, 0x4002, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = work;
    work->startX = startX;
    work->startY = startY;
    work->endX = endX;
    work->endY = endY;

    if (frames == -1) {
        frames = 25;
    }

    work->frames = frames;
    work->sprGrp = sprGrp;
    return process;
}

extern f32 mb1ev_ItemStatusOfs[4][2];

// ItemFunctions[IFUNC_MUSHROOM]
void MB1Ev_ItemKinoko(void) {
    f32 position[2];
    Process *process;
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MB1Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1], mb1ev_ItemStatusOfs[system->current_player_index][0], mb1ev_ItemStatusOfs[GwSystem.current_player_index][1], -1));
    HuPrcChildWait();
    HuPrcSleep(0xA);
    HuSprAnmSet(mbItemCursorGrpId, 0, 0, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);

    for (i = 1; i < 10; i++) {
        MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), (255 - (i * 25)));
        MBStatusItemOfsApply(system->current_player_index, MBItemSelNoGet(), 0, 2.0f);
        HuPrcVSleep();
    }

    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0);
    MBPlayerMotionSet(-1, 5, 0);
    CharFXPlayPlayer(0x274, system->current_player_index);
    HuPrcSleep(50);
    MBPlayerMotionSet(-1, -1, 2);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Moves the chosen item off the list and fades it out.
void MB1Ev_ItemUseStart(void) {
    GW_SYSTEM *system = &GwSystem;
    f32 position[2];
    s32 i;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(0x14);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    MB1Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1], mb1ev_ItemStartPos[system->current_player_index][0], mb1ev_ItemStartPos[system->current_player_index][1], -1);
    HuPrcSleep(0x14);
    for (i = 1; i < 10; i++, HuPrcVSleep()) {
        MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 255 - (i * 25));
        HuSprAlphaSet(mbItemCursorGrpId, 0, 255 - (i * 25));
    }

    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0);
    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
    HuPrcSleep(2);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Flies the used item back to the status panel and fades it out.
void MB1Ev_ItemToStatus(void) {
    f32 position[2];
    s32 targetX;
    s32 targetY;
    Process *process;
    s32 i;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1U, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(0x14);
    HuAudFXPlay(0x145);
    MBStatusItemSprPosGet(GwSystem.current_player_index, MBItemSelNoGet(), &position[0], &position[1]);
    MBStatusItemPosGet(-1, MBItemSelNoGet(), &targetX, &targetY);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MB1Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1], targetX, targetY, -1));
    HuPrcChildWait();
    for (i = 1; i < 10; i++, HuPrcVSleep()) {
        HuSprAlphaSet(mbItemCursorGrpId, 0, 255 - (i * 25));
    }
    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Shake the used item's icon.
void MB1Ev_ItemShake(void) {
    f32 position[2];
    Process *process;
    s32 j;
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(0x14);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);

    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB1Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                        mb1ev_ItemStatusOfs[system->current_player_index][0],
                                        mb1ev_ItemStatusOfs[system->current_player_index][1],
                                        -1));
    HuPrcChildWait();
    HuPrcSleep(0xA);

    HuSprAnmSet(mbItemCursorGrpId, 0, 0, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);

    for (i = 1; i < 10; i++, HuPrcVSleep()) {
        HuSprAlphaSet(mbItemCursorGrpId, 0, (255 - (i * 25)));
    }

    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);

    if ((GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] == ITEM_BOO_BELL) ||
        ((GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] == ITEM_DUEL_GLOVE))) {
        HuAudFXPlay(0x141);
    }

    for (i = 0; i <= (30 * 36); i += 30) {
        MBStatusItemRotSet(system->current_player_index, MBItemSelNoGet(), sindf((f32)i) * 30.0f);
        HuPrcVSleep();
    }

    for (j = 1; j < 10; j++, i += 30, HuPrcVSleep()) {
        MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), (255 - (j * 25)));
        MBStatusItemRotSet(system->current_player_index, MBItemSelNoGet(), sindf((f32)i) * 30.0f);
    }

    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Move the phone item's icon into place.
void MB1Ev_ItemPhoneMove(void) {
    f32 position[2];
    Process *proc;
    s32 i;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(0x14);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    proc = HuPrcCurrentGet();
    HuPrcChildLink(proc, MB1Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1], mb1ev_ItemStatusOfs[GwSystem.current_player_index][0], mb1ev_ItemStatusOfs[GwSystem.current_player_index][1], -1));
    HuPrcChildWait();
    HuPrcSleep(0xA);
    HuSprAnmSet(mbItemCursorGrpId, 0, 0, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);

    for (i = 1; i < 0xA; i++, HuPrcVSleep()) {
        HuSprAlphaSet(mbItemCursorGrpId, 0, (255 - (i * 25)));
    }

    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Slides a status panel item icon to a position.
void MB1Ev_ItemSlotMove(s32 playerIndex, s32 slot, s32 duration, f32 *target, s32 mode) {
    f32 position[2];
    f32 stepY;
    f32 stepX;
    s32 i;

    if (mode == 2) {
        HuAudFXPlay(0x145);
    }

    MBStatusItemSprPosGet(playerIndex, slot, &position[0], &position[1]);
    stepX = (target[0] - position[0]) / duration;
    stepY = (target[1] - position[1]) / duration;

    for (i = 2; duration != 0; duration--, HuPrcVSleep(), i++) {
        position[0] += stepX;
        position[1] += stepY;
        MBStatusItemPosSet(playerIndex, slot, position[0], position[1]);
        if ((mode == 1) & (i < 0xB)) {
            MBStatusItemTPLvlSet(playerIndex, slot, (i * 25));
            MBStatusItemScaleSet(playerIndex, slot, (i * 0.07f + 0.3f), (i * 0.07f + 0.3));
        }
    }

    MBStatusItemPosSet(playerIndex, slot, target[0], target[1]);

    if (mode == 0) {
        for (i = 1; i < 10; i++, HuPrcVSleep()) {
            MBStatusItemTPLvlSet(playerIndex, slot, (255 - (i * 25)));
            MBStatusItemScaleSet(playerIndex, slot, (1.0f - i * 0.1f), (1.0f - i * 0.1f));
        }
        MBStatusItemTPLvlSet(playerIndex, slot, 0);
    }
}

// Put the Bowser Suit on the player.
void MB1Ev_KSuitStart(void) {
    GW_PLAYER *player = MBPlayerGet(CUR_PLAYER);
    Object *obj;
    f32 scale;
    f32 angle;

    MBKSuitCreate();
    MBModelDispOff(D_801011FC_shared_board);
    D_801011FC_shared_board->omObj1->scale.x = 0.0f;
    D_801011FC_shared_board->omObj1->scale.y = 0.0f;
    D_801011FC_shared_board->omObj1->scale.z = 0.0f;
    MBPlayerVibrate(-1, 3);
    HuAudFXPlay(0x143);
    obj = MBModelCreate(0x22U, NULL);
    Hu3DModelAttrChange(obj->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(obj->omObj1->model[0], 0x1800);
    Hu3DModelRemakeStatic(obj->omObj1->model[0]);
    HuVecCopy3F(&obj->coords, &player->player_obj->coords);

    for (angle = 0.0f, scale = 1.0f; scale < 10.0f; angle += 20.0f, HuPrcVSleep(), scale += 0.5) {
        HuVecCopyXYZ(&obj->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[obj->omObj1->model[0]].mtx, angle);
    }

    MBModelDispOff(player->player_obj);
    MBModelDispOn(D_801011FC_shared_board);

    for (; scale >= 1.0f; angle += 20.0f, HuPrcVSleep(), scale -= 0.5) {
        HuVecCopyXYZ(&obj->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[obj->omObj1->model[0]].mtx, angle);
    }

    MBModelKill(obj);
    HuPrcSleep(0x14);
    CharFXPlayPlayer(0x274, GwSystem.current_player_index);
    MBKSuitMotionSet(5, 2);
    HuPrcSleep(0x28);
    MBKSuitMotionSet(-1, 2);
    MBDlgResultWinExec(0x3A14);
}

// Take the Bowser Suit off the player.
void MB1Ev_KSuitEnd(void) {
    GW_PLAYER *player = MBPlayerGet(CUR_PLAYER);
    Vec direction;
    Object *obj;
    f32 scale;
    f32 angle;

    MBKSuitMotionSet(-1, 2);
    MBVecForwardSet(&direction);
    MBVecTurnCreate(&player->player_obj->rot, &direction, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    HuAudFXPlay(0x143);
    obj = MBModelCreate(0x22U, NULL);
    Hu3DModelAttrChange(obj->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(obj->omObj1->model[0], 0x1800U);
    Hu3DModelRemakeStatic(obj->omObj1->model[0]);
    HuVecCopy3F(&obj->coords, &player->player_obj->coords);

    for (angle = 0.0f, scale = 1.0f; scale < 10.0f; angle += 20.0f, HuPrcVSleep(), scale += 0.5) {
        HuVecCopyXYZ(&obj->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[obj->omObj1->model[0]].mtx, angle);
    }

    MBModelDispOn(player->player_obj);
    MBKSuitKill();

    for (; scale >= 1.0f; angle += 20.0f, HuPrcVSleep(), scale -= 0.5) {
        HuVecCopyXYZ(&obj->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[obj->omObj1->model[0]].mtx, angle);
    }
    MBModelKill(obj);
}

// Process: one wave coming out of the phone.
void MB1Ev_ItemPhoneWave(void) {
    f32 pos[2];
    UnkVibrateProcess *vib;
    f32 angle;
    s32 grp;
    s32 waveNo;
    s32 i;

    waveNo = (s32)HuPrcCurrentGet()->user_data;
    vib = MBPlayerVibrateObjCreate(-1, 1, 5);
    grp = HuSprGrpCreate(1, 0);
    HuSprResSet(grp, 0, mb1ev_PhoneWaveSpr, 0);
    HuSprPriSet(grp, 0, 0x4780);
    HuSprAttrSet(grp, 0, 0x1000);
    MBStatusItemSprPosGet(GwSystem.current_player_index, MBItemSelNoGet(), &pos[0], &pos[1]);
    pos[0] += 20.0f;
    pos[1] -= 20.0f;
    HuSprPosSet(grp, 0, pos[0], pos[1]);
    HuSprColorSet(grp, 0, 0xFF, 0xFF, 0);

    for (i = 255, angle = mb1ev_PhoneWaveAngle[waveNo]; i >= 0; i -= 20, HuPrcVSleep()) {
        pos[0] += (cosdf(angle) * 5.0f);
        pos[1] -= (sindf(angle) * 5.0f);
        HuSprPosSet(grp, 0, pos[0], pos[1]);
        HuSprAlphaSet(grp, 0, i);
    }

    HuSprAlphaSet(grp, 0, 0);
    MBPlayerVibrateObjKill(vib);
    HuSprGrpKill(grp);
    omDelPrcObj(NULL);
}

// Item use: call the shop by phone.
void MB1Ev_ItemShopPhone(void) {
    Process *proc;
    void *file;
    s32 sel;
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    file = DataRead(0x1301B8);
    mb1ev_PhoneTarget = HuSprResRead(file);
    DataClose(file);
    MB1Ev_ItemPhoneMove();

label:
    MBDlgWinInsertCreate(-1, 0x3A01, 0, 0, 0, 0, 0);
    sel = MB1Ev_YesNoChoiceGet(&mb1ev_ShopPhoneComTree, 0);
    MBDlgWinClose();
    MBDlgWinKill();

    switch (sel) {
        case 0:
        case 1:
            GwSystem.forceShopHost = sel + 1;
            break;
        default:
            proc = omAddPrcObj(MB1Ev_ItemHideLoop, 0, 0, 0);
            omPrcSetStatBit(proc, 0x80);
            MB1_MapScrollCancel();
            D_800CB99C_main = 1;
            omAllPause();
            omDelPrcObj(proc);
            MBHelpBoardKill();
            goto label;
    }

    HuPrcSleep(30);
    HuAudFXPlay(0x147);

    for (i = 0; i < 5; i++) {
        proc = omAddPrcObj(MB1Ev_ItemPhoneWave, 0x4002, 0, 0);
        proc->user_data = (void *)i;
        HuPrcChildLink(HuPrcCurrentGet(), proc);
        HuPrcSleep(3);
    }
    HuPrcChildWait();
    HuPrcSleep(20);

    for (i = 0; i < 5; i++) {
        proc = omAddPrcObj(MB1Ev_ItemPhoneWave, 0x4002, 0, 0);
        proc->user_data = (void *)i;
        HuPrcChildLink(HuPrcCurrentGet(), proc);
        HuPrcSleep(3);
    }
    HuPrcChildWait();
    HuPrcSleep(20);

    GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] = ITEM_NONE;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0);
    HuSprKill(mb1ev_PhoneWaveSpr);
    MBStatusShrink(CUR_PLAYER);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(CUR_PLAYER);

    if (sel != 0) {
        HuAudFXPlay(0x2A0);
    } else if (GwPlayer[system->current_player_index].coin < 5 || system->current_turn == system->total_turns) {
        HuAudFXPlay(0x29A);
    } else {
        HuAudFXPlay(0x298);
    }

    MB1Ev_ShopMasu();
    GwSystem.forceShopHost = 0;
}

// Item use: call Bowser by phone and send him to a player.
void MB1Ev_ItemKoopaPhone(void) {
    Process *proc;
    void *file;
    DecisionTreeNonLeafNode *tree;
    s32 one;
    s32 sel;
    s32 mesNum;
    s32 insert;
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    file = DataRead(0x1301B8);
    mb1ev_PhoneTarget = HuSprResRead(file);
    DataClose(file);

    MB1Ev_ItemPhoneMove();
    HuPrcSleep(30);
    HuAudFXPlay(0x147);

    for (i = 0; i < 5; i++) {
        proc = omAddPrcObj(MB1Ev_ItemPhoneWave, 0x4002, 0, 0);
        proc->user_data = (void *)i;
        HuPrcChildLink(HuPrcCurrentGet(), proc);
        HuPrcSleep(3);
    }
    HuPrcChildWait();
    HuPrcSleep(20);

    for (i = 0; i < 5; i++) {
        proc = omAddPrcObj(MB1Ev_ItemPhoneWave, 0x4002, 0, 0);
        proc->user_data = (void *)i;
        HuPrcChildLink(HuPrcCurrentGet(), proc);
        HuPrcSleep(3);
    }
    HuPrcChildWait();
    HuPrcSleep(20);
    HuAudFXPlay(0x29F);

choiceLoop:
    MBDlgWinInsertCreate(4, 0x3A0A,
                         mbCharNameMesTbl[GwPlayer[0].chr],
                         mbCharNameMesTbl[GwPlayer[1].chr],
                         mbCharNameMesTbl[GwPlayer[2].chr],
                         mbCharNameMesTbl[GwPlayer[3].chr], 0);

    if (GwPlayer[system->current_player_index].coin != 0) {
        sel = MB1Ev_YesNoChoiceGet((DecisionTreeNonLeafNode *)1, 0);
    } else {
        sel = MB1Ev_YesNoChoiceGet((DecisionTreeNonLeafNode *)2, system->current_player_index);
    }

    MBDlgWinClose();
    MBDlgWinKill();

    switch (sel) {
        case 4:
            sel = func_800EF0D8_shared_board(0);
            MBDlgWinInsertCreate(4, 0x3A0C, 0, 0, 0, 0, 0);
            break;
        case 5:
            proc = omAddPrcObj(MB1Ev_ItemHideLoop, 0, 0, 0);
            omPrcSetStatBit(proc, 0x80);
            MB1_MapScrollCancel();
            D_800CB99C_main = 1;
            omAllPause();
            omDelPrcObj(proc);
            MBHelpBoardKill();
            goto choiceLoop;
        default:
            MBDlgWinInsertCreate(4, 0x3A0B, mbCharNameMesTbl[GwPlayer[sel].chr], 0, 0, 0, 0);
            break;
    }

    MBDlgWinClose();
    MBDlgWinKill();
    HuAudFXPlay(0x29C);

    GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] = ITEM_NONE;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0);
    HuSprKill(mb1ev_PhoneTarget);

    if (MBDiceTypeGet(system->current_player_index) == 3) {
        GWBoardFlagSet(0x17);
    } else {
        GWBoardFlagClear(0x17);
    }

    GwSystem.playerIndexVisitingBowser = sel;
    func_800FCA4C_shared_board();
    MBExitOvlDataSet(0x50, 0, 3, 1);
    MBHelpBoardKill();
    func_800FF7F0_shared_board(2);
    omAllResume();
    HuPrcSleep(-1);
}

// Item use: the Lucky Lamp moves the Star.
void MB1Ev_ItemStarYoke(void) {
    Vec dir;
    Vec pos;
    Vec starPos;
    UnkVibrateProcess *vib;
    GW_PLAYER *player;
    Object *star;
    Object *lamp;
    Object *starMdl;
    Process *proc;
    Process *shake;
    SpaceData *guideSpace;
    SpaceData *starSpace;
    f32 y;
    f32 scale;
    f32 spin;
    s32 alpha;
    s32 angle;
    s32 i, j;
    s32 wiped;
    s32 flagged;
    GW_SYSTEM *system = &GwSystem;

    player = MBPlayerGet(CUR_PLAYER);
    star = MBModelCreate(0x3C, NULL);
    MBMotionSet(star, -1, 1);
    Hu3DModelScaleSet(star->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&star->coords, &player->player_obj->coords);
    star->velocity.x = 30.0f;
    star->flags |= 1;
    HuVecCopyXYZ(&star->scale, 0.0f, 0.0f, 0.0f);
    MBModelDispOff(star);

    MB1Ev_ItemUseStart();
    GwPlayer[system->current_player_index].itemNo[MBItemFind(CUR_PLAYER, ITEM_LUCKY_LAMP)] = ITEM_NONE;
    MBItemRemoveEmpty(system->current_player_index);

    lamp = MBModelCreate(0x3D, NULL);
    Hu3DModelColorChangeInit(lamp->omObj1->model[0]);
    Hu3DModelTPLvlSet(lamp->omObj1->model[0], 0xFF);
    Hu3DModelScaleSet(lamp->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&lamp->coords, &player->player_obj->coords);

    lamp->coords.y = 100.0f;
    while (lamp->coords.y > 30.0f) {
        lamp->coords.y -= 1.0f;
        HuPrcVSleep();
    }

    HuAudFXPlay(0x127);
    HuSndMusFadeOut(D_800CDBC8_main, 0xB4);
    vib = MBPlayerVibrateObjCreate(CUR_PLAYER, 3, 5);

    for (angle = 0xB4, i = 0; angle < 0x438;) {
        Vec particleDir[8] = {
            {
                1.0f,
                1.0f,
                1.0f,
            },
            { 1.0f, 2.0f, 1.0f },
            { 0.0f, 2.0f, 1.0f },
            { -1.0f, 1.0f, 1.0f },
            { -1.0f, -1.0f, 1.0f },
            { 0.0f, -1.0f, 1.0f },
            { -1.0f, 2.0f, 1.0f },
            { 1.0f, -1.0f, 1.0f }
        };
        lamp->coords.y = (2.0f * sindf(angle)) + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB1Ev_SparkleCreate(&pos, 0.1f, 2.0f, 1, &particleDir[(i / 2) & 7], 1);
        }
        angle += 0x14;
        HuPrcVSleep();
        i++;
    }

    alpha = 0xFF;
    scale = 0.0f;
    while (1) {
        Vec particleDir2[8] = {
            {
                1.0f,
                1.0f,
                1.0f,
            },
            { 1.0f, 2.0f, 1.0f },
            { 0.0f, 2.0f, 1.0f },
            { -1.0f, 1.0f, 1.0f },
            { -1.0f, -1.0f, 1.0f },
            { 0.0f, -1.0f, 1.0f },
            { -1.0f, 2.0f, 1.0f },
            { 1.0f, -1.0f, 1.0f }
        };

        lamp->coords.y = (2.0f * sindf(angle)) + 30.0f;

        if (i & 1) {
            HuVecCopyXYZ(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB1Ev_SparkleCreate(&pos, 0.1f, 2.0f, 1, &particleDir2[(i / 2) & 7], 1);
        }

        if (alpha <= 0) {
            MBModelDispOff(lamp);
            MBModelDispFlagOn(star);
            scale += 0.1f;
            star->scale.z = scale;
            star->scale.y = scale;
            star->scale.x = scale;
            if (1.0f < scale) {
                HuAudSeqPlay(0x3D);
                break;
            }
        } else {
            Hu3DModelTPLvlSet(lamp->omObj1->model[0], alpha);
            alpha -= 0xC;
        }

        i++;
        HuPrcVSleep();
    }

    star->scale.z = 1.0f;
    star->scale.y = 1.0f;
    star->scale.x = 1.0f;
    shake = MBModelFloatCreate(star, 3.0f, 2.0f);
    MBPlayerVibrateObjKill(vib);
    HuPrcSleep(30);
    MBDlgWinExec(0x3C, 0x3A2F);
    omDelPrcObj(shake);

    wiped = 1;
    star->coords.y -= star->velocity.x;
    HuVecSubtract(&dir, &gCameraList->pos, &star->coords);
    MBVecNormalize(&dir);
    star->coords.y += star->velocity.x;
    while (star->velocity.x < 1800.0f) {
        star->coords.x += dir.x * 40.2f;
        star->velocity.x += dir.y * 40.0f;
        star->coords.z += dir.z * 40.2f;
        if ((star->velocity.x > 300.0f) & (wiped != 0)) {
            wiped = 0;
            WipeColorSet(0xFF, 0xFF, 0xFF);
            WipeCreateOut(0xB, 0x32);
            HuAudFXPlay(0x128);
        }
        HuPrcVSleep();
    }

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    starSpace = MBMasuGet(mb1ev_StarMasu[system->star_spawn_indices[system->current_star_spawn]]);
    guideSpace = MBMasuGet(mb1ev_StarGuideMasu[system->star_spawn_indices[system->current_star_spawn]]);
    HuVecCopy3F(&starPos, &starSpace->coords);
    MBCameraPos3DSet(&starPos);
    MBCameraFocusModeSet(4);
    MBCameraFocusVecSet(&starPos);
    star->flags &= ~1;
    HuVecCopy3F(&star->coords, &starSpace->coords);
    HuVecSubtract(&dir, &guideSpace->coords, &starSpace->coords);
    MBVecNormalize(&dir);
    star->coords.x -= dir.x * 20.0f;
    star->coords.z -= dir.z * 20.0f;
    HuAudFXPlay(0x129);
    WipeCreateIn(0xB, 0x32);

    for (star->velocity.x = 100.0f; star->velocity.x > 30.0f; star->velocity.x -= 3.0f) {
        HuPrcVSleep();
    }

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    proc = HuPrcCurrentGet();
    HuPrcChildLink(proc, MBVecTurnCreate(&star->rot, &dir, &star->rot, 0x10));
    HuPrcChildWait();

    shake = MBModelFloatCreate(star, 3.0f, 2.0f);
    MBDlgWinExec(0x3C, 0x3A30);
    HuAudFXPlay(0x12C);
    MBMotionSet(star, -1, 0);
    HuPrcSleep(20);

    for (flagged = 1, j = 0; j < 8; j++) {
        if (mb1_MillenniumStarProc[j] != NULL) {
            omDelPrcObj(mb1_MillenniumStarProc[j]);
            mb1_MillenniumStarProc[j] = NULL;
        }
    }

    starMdl = mb1_MillenniumStarModel[system->star_spawn_indices[system->current_star_spawn]];
    HuAudSeqFadeOut(0x5A);
    spin = 0.0f;
    while (starMdl->velocity.x < 400.0f) {
        starMdl->velocity.x += 3.0f;
        starMdl->coords.x += dir.x * 3.0f;
        starMdl->coords.z += dir.z * 3.0f;
        starMdl->rot.x = -sindf(spin);
        starMdl->rot.z = cosdf(spin);
        spin += 45.0f;
        if (spin > 360.0f) {
            spin -= 360.0f;
        }
        if ((starMdl->velocity.x > 50.0f) & (flagged != 0)) {
            if (MBDiceTypeGet(system->current_player_index) == 3) {
                GWBoardFlagSet(0x17);
            } else {
                GWBoardFlagClear(0x17);
            }
            flagged = 0;
            WipeColorSet(0, 0, 0);
            omDelPrcObj(shake);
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

extern DecisionTreeNonLeafNode mb1ev_KeyManComTree;
Process *MB1Ev_ItemMoveCreate(s32 sprGrp, s16 startX, s16 startY, s16 endX, s16 endY, s16 frames);
// ItemFunctions[IFUNC_KEYMAN] - throwing away a skeleton key
void MB1Ev_ItemKeyManUse(void) {
    f32 position[2];
    Process *proc;
    void *file;
    s32 grpId;
    s32 sprId;
    s32 ret;
    s32 i;
    GW_SYSTEM *system = &GwSystem;
    s32 curPlayer = GwSystem.current_player_index;

    grpId = HuSprGrpCreate(1, 0);
    file = DataRead(D_8010197C_shared_board[1]);
    sprId = HuSprResRead(file);
    DataClose(file);
    HuSprResSet(grpId, 0, sprId, 0);
    HuSprPriSet(grpId, 0, 0x4780);
    HuSprAttrSet(grpId, 0, 0x9000);

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(0x14);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);

    proc = HuPrcCurrentGet();
    HuPrcChildLink(proc,
                   MB1Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                        mb1ev_ItemStatusOfs[system->current_player_index][0],
                                        mb1ev_ItemStatusOfs[system->current_player_index][1],
                                        -1));
    HuPrcChildWait();
    HuPrcSleep(0xA);

    HuSprAnmSet(mbItemCursorGrpId, 0, 0, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);

    for (i = 1; i < 0xA; i++, HuPrcVSleep()) {
        HuSprAlphaSet(mbItemCursorGrpId, 0, (255 - (i * 25)));
    }

    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);

    GwPlayer[curPlayer].itemNo[MBItemSelNoGet()] = ITEM_NONE;
    MBStatusItemTPLvlSet(curPlayer, MBItemSelNoGet(), 0);
    MBStatusItemSprPosGet(curPlayer, MBItemSelNoGet(), &position[0], &position[1]);
    HuSprPosSet(grpId, 0, position[0], position[1]);
    HuSprAttrReset(grpId, 0, 0x8000);
    MBItemRemoveEmpty(curPlayer);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);

choiceLoop:
    MBDlgWinInsertCreate(0x38, 0x4100, 0, 0, 0, 0, 0);
    ret = MB1Ev_YesNoChoiceGet(&mb1ev_KeyManComTree, 0);
    MBDlgWinClose();
    MBDlgWinKill();

    switch (ret) {
        case 0:
            MBDlgWinInsertCreate(0x38, 0x4101, 0, 0, 0, 0, 0);
            break;
        case 1:
            MBDlgWinInsertCreate(0x38, 0x4102, 0, 0, 0, 0, 0);
            HuSprAttrSet(grpId, 0, 0x8000);
            GwPlayer[curPlayer].itemNo[MBItemFindEmpty(curPlayer)] = ITEM_SKELETON_KEY;
            MBItemRemoveEmpty(curPlayer);
            GwSystem.cur_player_used_item &= ~1;
            break;
        default:
            HuSprAttrSet(grpId, 0, 0x8000);
            MB1_MapScrollCancel();
            D_800CB99C_main = 1;
            omAllPause();
            HuSprAttrReset(grpId, 0, 0x8000);
            goto choiceLoop;
    }

    MBDlgWinClose();
    MBDlgWinKill();

    if (ret == 0) {
        HuPrcSleep(0xA);
        for (i = 1; i < 0x40; i++, HuPrcVSleep()) {
            HuSprAlphaSet(grpId, 0, 255.0f - (i * 3.984f));
        }
        HuSprAlphaSet(grpId, 0, 0);
    }

    HuSprGrpKill(grpId);
    HuSprKill(sprId);
}

// Process: one expanding, fading puff at the player's status panel.
void MB1Ev_BooRepellentPuff(void) {
    s32 x;
    s32 y;
    s32 grpId;
    s32 idx;
    f32 scale;
    s32 alpha;

    idx = (s32)HuPrcCurrentGet()->user_data;

    grpId = HuSprGrpCreate(1, 0);
    HuSprResSet(grpId, 0, mb1ev_BooRepellentPuffSpr, 0);
    HuSprPriSet(grpId, 0, 9);
    HuSprAttrSet(grpId, 0, 0x1000);

    MBStatusItemPosGet(mb1ev_BooRepellentPlayer, 0, &x, &y);
    x = (mb1ev_TeresaSprVel[mb1ev_BooRepellentPlayer][0] * 16.0f) +
        mb1ev_TeresaSprPos[mb1ev_BooRepellentPlayer][0];
    y = (mb1ev_TeresaSprVel[mb1ev_BooRepellentPlayer][1] * 16.0f) +
        mb1ev_TeresaSprPos[mb1ev_BooRepellentPlayer][1];

    HuSprPosSet(grpId, 0,
                       x + mb1ev_ExchangeSprPos[idx][0],
                       y + mb1ev_ExchangeSprPos[idx][1]);
    HuSprColorSet(grpId, 0, 0xFF, 0xFF, 0xFF);
    HuSprAlphaSet(grpId, 0, 0xFF);

    for (scale = 0.0f, alpha = 0xFF; alpha >= 0; alpha -= 0xA, scale += 0.1f) {
        HuSprScaleSet(grpId, 0, scale, scale);
        HuSprAlphaSet(grpId, 0, alpha);
        HuPrcVSleep();
    }

    HuSprAlphaSet(grpId, 0, 0);
    HuSprGrpKill(grpId);
    omDelPrcObj(NULL);
}

// Process: uses up Boo Repellent and drives Boo away.
void MB1Ev_BooRepellent(void) {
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
    mb1ev_BooRepellentPuffSpr = HuSprResRead(file);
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
    mb1ev_BooRepellentPlayer = playerNo;

    for (j = 0; j < 4; j++) {
        for (i = 0; i < 6; i++) {
            proc = omAddPrcObj(MB1Ev_BooRepellentPuff, 0x4002, 0, 0);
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
    HuSprKill(mb1ev_BooRepellentPuffSpr);
    HuSprKill(charmSpr);
    HuSprKill(booSpr);
    omDelPrcObj(NULL);
}

// Fade out the icon of the used item.
void MB1Ev_ItemNullUse() {
    s32 i;

    HuPrcSleep(10);
    for (i = 1; i < 64; i++) {
        MBStatusItemTPLvlSet(GwSystem.current_player_index, MBItemSelNoGet(), 255.0f - (i * 3.984f));
        HuPrcVSleep();
    }

    MBStatusItemTPLvlSet(GwSystem.current_player_index, MBItemSelNoGet(), 0);
}

// Process: one coin flying from the card.
void MB1Ev_KoopaKardCoin(void) {
    Object *modelObj;
    f32 angle;
    Object *obj;

    obj = HuPrcCurrentGet()->user_data;
    modelObj = MBModelLinkCreate(mb1ev_KoopaKardCoinModel);
    HuVecCopy3F(&modelObj->coords, &obj->coords);
    HuVecCopyXYZ(&modelObj->scale, 2.0f, 2.0f, 2.0f);
    modelObj->velocity.x = obj->velocity.x + 10.0f;
    MBModelDispOn(modelObj);
    angle = MBRand(360.0f);
    while (1) {
        HuPrcVSleep();
        modelObj->velocity.x += 1.5;
        if ((obj->velocity.x + 35.0f) <= modelObj->velocity.x) {
            break;
        }
        angle += 40.0f;
        HuMtxRotYF(HmfModelData[modelObj->omObj1->model[0]].mtx, angle);
    }

    MBModelKill(modelObj);
    omDelPrcObj(NULL);
}

// Start a flying coin for Koopa Kard.
void MB1Ev_KoopaKardCoinCreate(Object *card) {
    omAddPrcObj(MB1Ev_KoopaKardCoin, 0x1000, 0, 0)->user_data = card;
}

// Process: spins the card, then shrinks it and uses the item up.
void MB1Ev_KoopaKardSpin(void) {
    s32 *done = HuPrcCurrentGet()->user_data;
    f32 angle = 0.0f;
    f32 scale = 1.0f;
    GW_SYSTEM *system = &GwSystem;

    while (1) {
        mb1ev_KoopaKardModel->rot.x = -sindf(angle);
        mb1ev_KoopaKardModel->rot.z = cosdf(angle);
        angle += 30.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }

        if (*done != 0) {
            mb1ev_KoopaKardModel->scale.x =
                mb1ev_KoopaKardModel->scale.y =
                    mb1ev_KoopaKardModel->scale.z = scale;
            scale -= 0.1f;
            if (scale <= 0.0f) {
                break;
            }
        }
        HuPrcVSleep();
    }

    mb1ev_KoopaKardModel->scale.x =
        mb1ev_KoopaKardModel->scale.y =
            mb1ev_KoopaKardModel->scale.z = 0.0f;
    GwPlayer[system->current_player_index].itemNo[MBItemFind(CUR_PLAYER, ITEM_KOOPA_KARD)] = ITEM_NONE;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusItemIconSprReinit(system->current_player_index);
    MBModelKill(mb1ev_KoopaKardModel);
    omDelPrcObj(NULL);
}

extern Object *mb1ev_KoopaKardCoinModel;
extern Object *mb1ev_KoopaKardModel;
void MB1Ev_KoopaKardCoinCreate(Object *);

// Koopa Kard: moves all the bank's coins to the player.
void MB1Ev_KoopaKard(void) {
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
    MB1Ev_ItemUseStart();

    mb1ev_KoopaKardModel = MBModelCreate(0x44, NULL);
    HuVecCopy3F(&mb1ev_KoopaKardModel->coords,
                &MBPlayerGet(CUR_PLAYER)->player_obj->coords);
    mb1ev_KoopaKardModel->velocity.x = 100.0f;
    while (mb1ev_KoopaKardModel->velocity.x > 30.0f) {
        mb1ev_KoopaKardModel->velocity.x -= 1.0f;
        HuPrcVSleep();
    }

    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
    omAddPrcObj(MB1Ev_KoopaKardSpin, 0x4002, 0, 0)->user_data = &done;
    vib = MBPlayerVibrateObjCreate(-1, 4, 5);

    amount = GwSystem.bank_coins;
    step = (f32)amount / 30.0f;
    frac = 0.0f;
    coin = MBModelCreate(0x19, NULL);
    mb1ev_KoopaKardCoinModel = coin;
    MBModelTempAllocFree(coin);
    MBModelDispOff(mb1ev_KoopaKardCoinModel);

    while (amount != 0) {
        frac += step;
        n = 0;
        while (frac >= 1.0f) {
            frac -= 1.0f;
            n++;
        }
        if (n != 0) {
            MB1Ev_KoopaKardCoinCreate(mb1ev_KoopaKardModel);
            if ((amount - n) < 0) {
                n = amount;
            }
            amount -= n;
            MBPlayerCoinAdd(system->current_player_index, n);
            HuAudFXPlay(0x106);
            GwSystem.bank_coins -= n;
            MB1_BankCoinUpdate();
            HuPrcSleep(5);
        }
    }

    MBPlayerVibrateObjKill(vib);
    done = 1;
    HuPrcSleep(0x14);
    MBModelKill(mb1ev_KoopaKardCoinModel);
    MBVecForwardSet(&MBPlayerGet(CUR_PLAYER)->player_obj->rot);
    MBPlayerMotionSet(-1, 5, 0);
    HuPrcSleep(5);
    CharFXPlayPlayer(0x274, system->current_player_index);
    HuPrcSleep(0x2D);
    MBPlayerMotionSet(-1, -1, 2);
}

// Get the choice of a target player for an item.
s32 MB1Ev_ItemTargetChoiceGet(u8 *enabled, s32 barter) {
    s32 count = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 buttons[MB_MAX_PLAYERS] = { 1, 2, 4, 8 };
    s32 i;
    s32 j;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                if (barter != 0) {
                    count = mb1_ComBarterTarget + 1;
                } else {
                    count = mb1_ComPlunderTarget + 1;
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

    if (count != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; count != 0; j++) {
            if (--count == 0) {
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
    do {
        i = HuWinChoiceWait(mbDlgWinId, i, 1);
    } while (enabled[i] == 0);
    return i;
}

// Fade out a player's item icons.
void MB1Ev_ItemStatusFadeOut(void) {
    Process *proc;
    s32 playerNo;
    s32 alpha;
    s32 i;

    proc = HuPrcCurrentGet();
    playerNo = (s32)proc->user_data;
    MBPlayerVibrate(playerNo, 4);

    for (alpha = 0x80; alpha > 0; alpha -= 0xA, HuPrcVSleep()) {
        for (i = 0; i < 3; i++) {
            if (GwPlayer[playerNo].itemNo[i] != ITEM_NONE) {
                MBStatusItemTPLvlSet(playerNo, i, alpha);
            }
        }
    }

    for (i = 0; i < 3; i++) {
        if (GwPlayer[playerNo].itemNo[i] != ITEM_NONE) {
            MBStatusItemTPLvlSet(playerNo, i, 0);
        }
    }

    omDelPrcObj(NULL);
}

// Fade the current player's item icons back in.
void MB1Ev_ItemStatusFadeIn(void) {
    s32 pos[2];
    s32 alpha;
    s32 i;
    s32 slot;
    s32 playerNo = (s32)HuPrcCurrentGet()->user_data;
    GW_SYSTEM *system = &GwSystem;

    for (i = 0, slot = 0; i < 3; i++) {
        if (GwPlayer[system->current_player_index].itemNo[i] != ITEM_NONE) {
            MBStatusItemScaleSet(system->current_player_index, i, 1.0f, 1.0f);
            MBStatusItemPosGet(playerNo, slot, &pos[0], &pos[1]);
            MBStatusItemPosSet(system->current_player_index, i, pos[0], pos[1]);
            slot += i != MBItemSelNoGet();
        }
    }

    for (alpha = 0; alpha < 0x80; alpha += 0x14, HuPrcVSleep()) {
        for (i = 0; i < 3; i++) {
            if ((GwPlayer[system->current_player_index].itemNo[i] != ITEM_NONE) &&
                (i != MBItemSelNoGet())) {
                MBStatusItemTPLvlSet(system->current_player_index, i, alpha);
            }
        }
    }

    for (i = 0; i < 3; i++) {
        if ((GwPlayer[system->current_player_index].itemNo[i] != ITEM_NONE) &&
            (i != MBItemSelNoGet())) {
            MBStatusItemTPLvlSet(system->current_player_index, i, 0x80);
        }
    }

    omDelPrcObj(NULL);
}

// Barter Box: swaps all items with another player.
void MB1Ev_ItemExchangeBox(void) {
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

    MB1Ev_ItemUseStart();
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
    targetPlayer = MB1Ev_ItemTargetChoiceGet(choices, 1);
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
                    MB1Ev_ItemSlotMove(system->current_player_index, itemSlot, 10, &position.x, 0);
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
        process = omAddPrcObj(MB1Ev_ItemStatusFadeOut, 0x4800, 0, 0);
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
        process = omAddPrcObj(MB1Ev_ItemStatusFadeIn, 0x4800, 0, 0);
        process->user_data = (void *)targetPlayer;
        itemCount = MBItemFindEmpty(targetPlayer);
        target.y = 70.0f;

        switch (itemCount) {
            case 0:
                break;
            case 1:
                target.x = 160.0f;
                MBStatusItemPosSet(targetPlayer, 0, 160, 84);
                MB1Ev_ItemSlotMove(targetPlayer, 0, 10, &target.x, 1);
                HuPrcSleep(20);
                MBStatusItemPosGet(system->current_player_index, 0, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 0, 0x4790);
                MB1Ev_ItemSlotMove(targetPlayer, 0, 7, &target.x, 2);
                break;
            case 2:
                target.x = 130.0f;
                MBStatusItemPosSet(targetPlayer, 0, 160, 84);
                MB1Ev_ItemSlotMove(targetPlayer, 0, 10, &target.x, 1);
                target.x = 190.0f;
                MBStatusItemPosSet(targetPlayer, 1, 160, 84);
                MB1Ev_ItemSlotMove(targetPlayer, 1, 10, &target.x, 1);
                HuPrcSleep(20);
                MBStatusItemPosGet(system->current_player_index, 0, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 0, 0x4790);
                MB1Ev_ItemSlotMove(targetPlayer, 0, 7, &target.x, 2);
                MBStatusItemPosGet(system->current_player_index, 1, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 1, 0x478F);
                MB1Ev_ItemSlotMove(targetPlayer, 1, 7, &target.x, 2);
                break;
            default:
                target.x = 110.0f;
                MBStatusItemPosSet(targetPlayer, 0, 160, 84);
                MB1Ev_ItemSlotMove(targetPlayer, 0, 10, &target.x, 1);
                target.x = 210.0f;
                MBStatusItemPosSet(targetPlayer, 1, 160, 84);
                MB1Ev_ItemSlotMove(targetPlayer, 1, 10, &target.x, 1);
                target.x = 160.0f;
                MBStatusItemPosSet(targetPlayer, 2, 160, 84);
                MB1Ev_ItemSlotMove(targetPlayer, 2, 10, &target.x, 1);
                HuPrcSleep(20);
                MBStatusItemPosGet(system->current_player_index, 0, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 0, 0x4790);
                MB1Ev_ItemSlotMove(targetPlayer, 0, 7, &target.x, 2);
                MBStatusItemPosGet(system->current_player_index, 1, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 1, 0x478F);
                MB1Ev_ItemSlotMove(targetPlayer, 1, 7, &target.x, 2);
                MBStatusItemPosGet(system->current_player_index, 2, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 2, 0x478E);
                MB1Ev_ItemSlotMove(targetPlayer, 2, 7, &target.x, 2);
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

// Show a puff of smoke for Game Guy, then remove it.
void MB1Ev_GameGuyPoof(void) {
    Object *puff;
    Object *obj2;
    SnowmanPuffWork *data;

    data = HuPrcCurrentGet()->user_data;
    puff = data->model;
    obj2 = data->target;
    MBMotionSet(puff, -1, data->motionAttr);
    HuVecCopy3F(&puff->coords, &obj2->coords);
    puff->coords.y += obj2->velocity.x - 10.0f;
    MBModelDispFlagOn(puff);
    while (!(MBMotionCheck(puff)) && (data->stopF == 0)) {
        HuPrcVSleep();
    }
    MBModelKill(puff);
    omDelPrcObj(NULL);
}

// Process: spins and moves the coin of the Lucky Charm event.
void MB1Ev_LuckyCharmMove(void) {
    Object *coin;
    Object *obj;
    Process *proc;
    SnowmanPuffWork *work;
    s32 *flag;
    s32 light;
    f32 angle;
    f32 speed;
    f32 decel;
    f32 scale;
    s32 i;

    flag = HuPrcCurrentGet()->user_data;
    coin = mb1ev_GameGuyCoinModel;
    obj = MBModelCreate(0x45, NULL);
    MBModelDispOff(obj);

    light = HuParticleEmitterCreate(0xB0004, 0xAA9);
    HuParticleEmitterParamSet(light, 1.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(light, 10.0f);
    Hu3DModelCameraSet(light, 1);
    HuAudFXPlay(0x24C);

    for (angle = 0.0f, speed = 2.0f; speed < 80.0f; HuPrcVSleep()) {
        coin->rot.x = -sindf(angle);
        coin->rot.z = cosdf(angle);
        angle += speed;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        speed += 1.0f;
        if (speed > 80.0f) {
            speed = 80.0f;
        }
        HuParticleEmitterPosSet(light, coin->coords.x, coin->coords.y + coin->velocity.x,
                           coin->coords.z);
    }

    HuAudFXPlay(0x14A);

    while (coin->velocity.x < 110.0f) {
        coin->velocity.x += 7.0f;
        coin->rot.x = -sindf(angle);
        coin->rot.z = cosdf(angle);
        angle += speed;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        HuParticleEmitterPosSet(light, coin->coords.x, coin->coords.y + coin->velocity.x,
                           coin->coords.z);
        HuPrcVSleep();
    }

    for (*flag = 0; *flag == 0; HuPrcVSleep()) {
        if (mb1ev_GameGuyPlayer != -1) {
            HuVecCopy3F(&coin->coords,
                        &MBPlayerGet(mb1ev_GameGuyPlayer)->player_obj->coords);
            HuParticleEmitterPosSet(light, coin->coords.x, coin->coords.y + coin->velocity.x,
                               coin->coords.z);
        }
    }

    HuAudFXPlay(0x14B);

    decel = 3.0f;
    while (coin->velocity.x > 30.0f) {
        coin->velocity.x -= decel;
        if (decel > 1.0f) {
            decel -= 0.2f;
        }
        coin->rot.x = -sindf(angle);
        coin->rot.z = cosdf(angle);
        angle += speed;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        HuParticleEmitterPosSet(light, coin->coords.x, coin->coords.y + coin->velocity.x,
                           coin->coords.z);
        HuPrcVSleep();
    }

    while (1) {
        coin->rot.x = -sindf(angle);
        coin->rot.z = cosdf(angle);
        angle += speed;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        if (speed > 15.0f) {
            speed -= 3.0f;
        } else {
            speed -= 0.5f;
        }
        if (speed < 1.0f) {
            break;
        }
        HuParticleEmitterPosSet(light, coin->coords.x, coin->coords.y + coin->velocity.x,
                           coin->coords.z);
        HuPrcVSleep();
    }

    HuParticleEmitterKill(light);
    proc = omAddPrcObj(MB1Ev_GameGuyPoof, 0x4800, 0, 0x40);
    work = HuMemMemoryAlloc(proc->heap, sizeof(SnowmanPuffWork));
    proc->user_data = work;
    work->model = obj;
    work->target = coin;
    work->motionAttr = 0;
    work->stopF = 0;
    HuPrcSleep(3);

    *flag = 0;
    HuAudFXPlay(0x24D);

    for (i = 0, scale = 0.1f; i < 0x14; i++) {
        scale += 0.044999998f;
        Hu3DModelExplodeSet(coin->omObj1->model[0], scale, scale * 10.0f, 1);
        HuPrcVSleep();
    }

    MBModelKill(coin);
    omDelPrcObj(NULL);
}

// Lucky Charm: Game Guy makes the chosen player stake all their coins on a luck minigame.
void MB1Ev_ItemGambleCoin(void) {
    s32 waitF;
    GW_SYSTEM *system = &GwSystem;
    Object *playerObj;
    Object *gameGuyModel;
    Object *luckyCharmModel;
    Process *floatProc;
    s32 roll;
    s32 rewardAmount;
    s32 sel;
    s32 i;
    u32 rewardIndex;

    MB1Ev_ItemUseStart();
    GwPlayer[system->current_player_index].itemNo[MBItemFind(-1, 0x11)] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusItemIconSprReinit(system->current_player_index);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
    gameGuyModel = MBModelCreate(0x3EU, NULL);
    Hu3DModelScaleSet(gameGuyModel->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    MBModelTempAllocFree(gameGuyModel);
    gameGuyModel->velocity.x = 30.0f;
    MBModelDispOff(gameGuyModel);
    luckyCharmModel = MBModelCreate(0x43U, NULL);
    mb1ev_GameGuyCoinModel = luckyCharmModel;
    Hu3DModelObjAllAttrChange(luckyCharmModel->omObj1->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(luckyCharmModel->omObj1->model[0]);
    Hu3DModelVtxBufferCopy(luckyCharmModel->omObj1->model[0]);
    Hu3DModelDynamicFree(luckyCharmModel->omObj1->model[0]);
    HuVecCopy3F(&luckyCharmModel->coords, &MBPlayerGet(CUR_PLAYER)->player_obj->coords);
    Hu3DMotionAttrChange(luckyCharmModel->omObj1->model[0], 2, 1);
    luckyCharmModel->velocity.x = 100.0f;
    HuAudFXPlay(0x14B);
    while (luckyCharmModel->velocity.x > 30.0f) {
        luckyCharmModel->velocity.x -= 1.0f;
        HuPrcVSleep();
    }
loop:
    MBDlgWinInsertCreate(-1, 0x5C00, GwPlayer[0].chr + 0x1C00, GwPlayer[1].chr + 0x1C00, GwPlayer[2].chr + 0x1C00, GwPlayer[3].chr + 0x1C00, 0);
    sel = MB1Ev_YesNoChoiceGet(NULL, 0);
    MBDlgWinClose();
    MBDlgWinKill();

    switch (sel) {
        case 0:
        case 1:
        case 2:
        case 3:
            break;
        case 4:
            sel = func_800EF0D8_shared_board(0);
            break;
        default:
            MB1_MapScrollCancel();
            D_800CB99C_main = 1;
            omAllPause();
            goto loop;
    }

    waitF = 1;
    omAddPrcObj(MB1Ev_LuckyCharmMove, 0x4002U, 0, 0)->user_data = &waitF;
    while (waitF) {
        HuPrcVSleep();
    }

    if (sel != system->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        mb1ev_GameGuyPlayer = sel;
        MBCameraFocusModeSet(2);
        MBCameraFocusStaticPosSet(&MBPlayerGet(sel)->player_obj->coords);
        MBCameraPos3DSet(&MBPlayerGet(sel)->player_obj->coords);
        HuPrcVSleep();
        HuPrcSleep(0xA);
        WipeCreateIn(0, 0x10);
        HuPrcSleep(0x10);
    } else {
        HuPrcSleep(0x1E);
        mb1ev_GameGuyPlayer = sel;
    }
    waitF = 1;
    while (waitF) {
        HuPrcVSleep();
    }

    playerObj = MBPlayerGet(sel)->player_obj;
    floatProc = MBModelFloatCreate(gameGuyModel, 5.0f, 2.0f);
    HuVecCopy3F(&gameGuyModel->coords, &playerObj->coords);
    MBModelDispFlagOn(gameGuyModel);
    gameGuyModel->scale.x = gameGuyModel->scale.y = gameGuyModel->scale.z = 0.0f;
    while (gameGuyModel->scale.x < 1.0f) {
        gameGuyModel->scale.x = gameGuyModel->scale.y = gameGuyModel->scale.z += 0.2f;
        HuPrcVSleep();
    }
    MBPlayerVibrate(sel, 4);
    HuAudFXPlay(0x2A1);
    if (GwPlayer[sel].coin != 0) {
        MB1Ev_MesWinShow(0xA, 0x2F00, -1, sel);
        GwPlayer[sel].gameCoin = GwPlayer[sel].coin;
        MBCoinChangeCreate(sel, -GwPlayer[sel].coin);
        MBCoinTakeCreate(sel, -GwPlayer[sel].coin);
        HuPrcSleep(0x1E);
        MB1Ev_MesWinShow(0xA, 0x2F02, -1, sel);
        omDelPrcObj(floatProc);
        while (10.0f <= gameGuyModel->velocity.x) {
            gameGuyModel->velocity.x -= 2.0f;
            HuPrcVSleep();
        }
        HuPrcSleep(0x1E);
        while (gameGuyModel->velocity.x < 100.0f) {
            gameGuyModel->velocity.x += 4.0f;
            playerObj->velocity.x += 4.0f;
            HuPrcVSleep();
        }
    } else {
        MB1Ev_MesWinShow(0xA, 0x2F01, -1, sel);
        omDelPrcObj(floatProc);
        while (gameGuyModel->velocity.x <= 100.0f) {
            gameGuyModel->velocity.x += 4.0f;
            HuPrcVSleep();
        }
        MBModelKill(gameGuyModel);
        WipeCreateOut(9, 0x10);
        HuPrcSleep(0x11);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(CUR_PLAYER)->player_obj->coords);
        HuPrcSleep(5);
        WipeCreateIn(9, 0x10);
        HuPrcSleep(0x11);
        return;
    }

    if ((MBPlayerComCheck(sel) != 0) && (system->show_com_minigames != 0)) {
        WipeCreateOut(9, 0x10);
        HuPrcSleep(0x11);
        MBModelKill(gameGuyModel);
        MBModelJumpSet(playerObj, 0.0f, 0.0f);
        playerObj->velocity.x = 0.0f;
        HuPrcSleep(5);
        WipeCreateIn(9, 0x10);
        HuPrcSleep(0x11);
        roll = MBRand(100.0f) + 1;
        for (i = 0; i < 7; i++) {
            if (mb1ev_GameGuyRewardTbl[i][1] >= roll) {
                break;
            }
        }
        if (mb1ev_GameGuyRewardTbl[i][0] != 0) {
            char rewardStr[16]; // required to be here or the codegen changes(?!)

            rewardAmount = GwPlayer[sel].gameCoin * mb1ev_GameGuyRewardTbl[i][0];
            if (rewardAmount >= 1000) {
                rewardAmount = 999;
            }
            sprintf(rewardStr, mb1ev_FormatStr, rewardAmount);
            MBDlgWinInsertCreate(-1, 0x2F03, (s32)rewardStr, 0, 0, 0, 0);
            MBDlgWinClose();
            MBDlgWinKill();
            MBCoinChangeCreate(sel, rewardAmount);
            MBCoinTakeCreate(sel, rewardAmount);
            HuPrcSleep(0x14);
        } else {
            MBDlgWinExec(-1, 0x2F04);
        }
        HuPrcSleep(0xA);
        WipeCreateOut(9, 0x10);
        HuPrcSleep(0x11);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(CUR_PLAYER)->player_obj->coords);
        HuPrcSleep(5);
        WipeCreateIn(9, 0x10);
        HuPrcSleep(0x11);
    } else {
        if (MBDiceTypeGet(system->current_player_index) == 3) {
            GWBoardFlagSet(0x17);
        } else {
            GWBoardFlagClear(0x17);
        }
        for (i = 0; i < 4; i++) {
            GwPlayer[i].group = 1;
        }
        MBPlayerGet(sel)->group = 0;
        roll = MBRand(100.0f);
        for (rewardIndex = 0; rewardIndex < 3; rewardIndex++) {
            if (roll < mb1ev_GameGuyTbl2[rewardIndex]) {
                break;
            }
        }

        if (rewardIndex == 3) {
            rewardIndex = 2;
        }
        system->minigame_index = mb1ev_GameGuyTbl1[rewardIndex];
        GwSystem.playerIndexVisitingBowser = sel;
        func_800FC998_shared_board();
        omAllResume();
        func_800FF7F0_shared_board(2);
        HuPrcSleep(-1);
    }
}

// Slide a sprite to a position (last five turns).
void MB1Ev_After5ItemMove(s32 sprGrp, s32 frames, f32 *dest) {
    f32 x;
    f32 y;
    f32 stepX;
    f32 stepY;
    s32 i;

    MBStatusSprPosGet(sprGrp, 0, &x, &y);
    stepX = (dest[0] - x) / frames;
    stepY = (dest[1] - y) / frames;

    for (; frames != 0; frames--) {
        x += stepX;
        y += stepY;
        HuSprPosSet(sprGrp, 0, x, y);
        HuPrcVSleep();
    }

    HuSprPosSet(sprGrp, 0, dest[0], dest[1]);
}

// Slide in one line of the last five turns screen.
void MB1Ev_After5LineShow(omObjData *obj) {
    s32 idx;
    s32 frames;
    s32 divisor;
    s32 i;

    idx = (s32)HuPrcCurrentGet()->user_data;
    frames = 10;

    switch (idx) {
        case 0:
            HuSprPosSet(mb1_After5GrpId[idx], 0, 0xB1, 0x2C);
            break;
        case 1:
            HuSprPosSet(mb1_After5GrpId[idx], 0, 0x7A, 0x39);
            break;
        default:
            HuSprPosSet(mb1_After5GrpId[idx], 0, 0xA0, 0x98);
            frames = 30;
            break;
    }

    HuSprAttrReset(mb1_After5GrpId[idx], 0, 0x8000);
    for (i = 0; i < 255; i += 255 / frames) {
        HuSprAlphaSet(mb1_After5GrpId[idx], 0, i);
        HuPrcVSleep();
    }

    HuSprAlphaSet(mb1_After5GrpId[idx], 0, 0xFF);
    omDelPrcObj(0);
}

// Cycle the colors of the last five turns number.
void MB1Ev_After5NumFade(omObjData *obj) {
    RGB2 color;
    RGB2 step;
    s32 i, j;

    for (i = 0; i <= 0; i++) {
        color.r = mb1ev_After5ColorTbl[i].r;
        color.g = mb1ev_After5ColorTbl[i].g;
        color.b = mb1ev_After5ColorTbl[i].b;

        step.r = (mb1ev_After5ColorTbl[i + 1].r - color.r) / 30;
        step.g = (mb1ev_After5ColorTbl[i + 1].g - color.g) / 30;
        step.b = (mb1ev_After5ColorTbl[i + 1].b - color.b) / 30;

        for (j = 0; j < 30; j++) {
            HuSprColorSet(mb1ev_After5NumData, 0, color.r, color.g, color.b);
            color.r += step.r;
            color.g += step.g;
            color.b += step.b;
            HuPrcVSleep();
        }
        HuSprColorSet(mb1ev_After5NumData, 0, mb1ev_After5ColorTbl[i + 1].r, mb1ev_After5ColorTbl[i + 1].g, mb1ev_After5ColorTbl[i + 1].b);
        HuPrcSleep(0xA);
    }

    omDelPrcObj(0);
}

// Spinning effect of the last five turns sequence.
void MB1Ev_After5Effect(void) {
    Object *obj;
    s32 *state;
    f32 spin;
    f32 scale;

    state = HuPrcCurrentGet()->user_data;
    HuAudFXPlay(0x143);
    obj = mb1ev_After5EffData;
    MBModelDispFlagOn(obj);

    for (spin = 0.0f, scale = 1.0f; scale < 18.0f; scale += 0.8) {
        HuVecCopyXYZ(&obj->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[obj->omObj1->model[0]].mtx, spin);
        spin += 20.0f;
        HuPrcVSleep();
    }

    while (*state != 1) {
        HuMtxRotZF(&HmfModelData[obj->omObj1->model[0]].mtx, spin);
        spin += 20.0f;
        HuPrcVSleep();
    }

    for (; scale < 40.0f; scale += 0.8) {
        HuVecCopyXYZ(&obj->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[obj->omObj1->model[0]].mtx, spin);
        spin += 20.0f;
        HuPrcVSleep();
    }

    while (*state != 2) {
        HuMtxRotZF(&HmfModelData[obj->omObj1->model[0]].mtx, spin);
        spin += 20.0f;
        HuPrcVSleep();
    }

    MBModelKill(obj);
    omDelPrcObj(NULL);
}

// Wacky Watch: plays the animation and sets the "last five turns" state.
void MB1Ev_ItemAfter5(void) {
    s32 numSpr[4];
    f32 destPos[2];
    s32 iconX;
    s32 iconY;
    f32 startX;
    f32 startY;
    s32 effectState;
    Process *proc;
    f32 scale;
    f32 angle;
    s32 endX;
    s32 watchGrp;
    s32 watchSpr;
    void *vib;
    s32 shownF;
    s32 passedF;
    void *file;
    Object *effectMdl;
    s32 i;
    s32 j;
    GW_SYSTEM *system = &GwSystem;
    s32 showF;

    watchGrp = HuSprGrpCreate(1, 0);
    file = DataRead(D_8010197C_shared_board[18]);
    watchSpr = HuSprResRead(file);
    DataClose(file);
    HuSprResSet(watchGrp, 0, watchSpr, 0);
    HuSprPriSet(watchGrp, 0, 0x4776U);
    HuSprAttrSet(watchGrp, 0, 0x1000U);
    for (i = 0; i < 4; i++) {
        mb1_After5GrpId[i] = HuSprGrpCreate(1, 0);
        file = DataRead((i + 0x1BB) | 0x130000);
        numSpr[i] = HuSprResRead(file);
        DataClose(file);
        HuSprResSet(mb1_After5GrpId[i], 0, numSpr[i], 0);
        HuSprPriSet(mb1_After5GrpId[i], 0, 0x4780U);
        HuSprAttrSet(mb1_After5GrpId[i], 0, 0x980CU);
        HuSprAlphaSet(mb1_After5GrpId[i], 0, 0U);
        HuSprColorSet(mb1_After5GrpId[i], 0, 0xFF, 0xFF, 0);
    }
    effectMdl = MBModelCreate(0x46, NULL);
    mb1ev_After5EffData = effectMdl;
    Hu3DModelAttrChange(effectMdl->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(effectMdl->omObj1->model[0], 0x1800);
    Hu3DModelRemakeStatic(effectMdl->omObj1->model[0]);
    Hu3DModelScaleSet(effectMdl->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&effectMdl->coords, &MBPlayerGet(CUR_PLAYER)->player_obj->coords);
    MBModelTempAllocFree(effectMdl);
    MBModelDispOff(effectMdl);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000U);
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0);
    MBStatusItemPosGet(system->current_player_index, MBItemSelNoGet(), &iconX, &iconY);
    HuSprPosSet(watchGrp, 0, iconX, iconY);
    destPos[0] = 160.0f;
    destPos[1] = 76.0f;
    HuAudFXPlay(0x145);
    MB1Ev_After5ItemMove(watchGrp, 0x1E, destPos);
    GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusShrink(CUR_PLAYER);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(CUR_PLAYER);
    HuPrcSleep(0x1E);
    destPos[0] = 203.0f;
    destPos[1] = 44.0f;
    MB1Ev_After5ItemMove(watchGrp, 0xA, destPos);
    proc = omAddPrcObj(MB1Ev_After5LineShow, 0x4002, 0, 0);
    proc->user_data = NULL;
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    destPos[0] -= 76.0f;
    HuAudFXPlay(0x14D);
    MB1Ev_After5ItemMove(watchGrp, 0xA, destPos);
    HuPrcChildWait();
    HuPrcSleep(0xA);
    proc = omAddPrcObj(MB1Ev_After5LineShow, 0x4002, 0, 0);
    proc->user_data = (void *)1;
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    destPos[1] += 64.0f;
    HuAudFXPlay(0x14D);
    MB1Ev_After5ItemMove(watchGrp, 0xA, destPos);
    HuPrcChildWait();
    HuPrcSleep(0xA);
    HuAudFXPlay(0x14E);
    MBStatusSprPosGet(watchGrp, 0, &startX, &startY);
    for (angle = 0.0f, shownF = 0; angle < 90.0f; angle += 3.6f) {
        HuSprPosSet(watchGrp, 0, ((cosdf((2.0f * angle) + 270.0f) * 80.0f) + startX), (((1.0f - cosdf(angle)) * 90.0f) + startY));
        if (!(angle > 54.0f)) {
            passedF = 0;
        } else {
            passedF = 1;
        }
        showF = passedF != 0;
        if (showF && shownF == 0) {
            shownF = 1;
            proc = omAddPrcObj(MB1Ev_After5LineShow, 0x4002, 0, 0);
            proc->user_data = (void *)2;
            HuPrcChildLink(HuPrcCurrentGet(), proc);
        }
        HuPrcVSleep();
    }

    endX = (s16)(s32)((cosdf(450.0f) * 80.0f) + startX);
    HuSprPosSet(watchGrp, 0, endX, (((1.0f - cosdf(90.0f)) * 90.0f) + startY));

    for (j = 255; j > 0; j -= 0x19, HuPrcVSleep()) {
        HuSprAlphaSet(watchGrp, 0, j);
    }

    HuSprGrpKill(watchGrp);
    HuSprKill(watchSpr);
    HuPrcChildWait();

    for (i = 0; i < 3; i++) {
        HuSprAttrSet(mb1_After5GrpId[i], 0, 0x8000);
    }

    HuSprAttrReset(mb1ev_After5NumData, 0, 0x8000U);
    HuSprAlphaSet(mb1ev_After5NumData, 0, 0xFFU);
    HuSprPosSet(mb1ev_After5NumData, 0, 0xA0, 0x78);
    HuPrcChildLink(HuPrcCurrentGet(), omAddPrcObj(MB1Ev_After5NumFade, 0x4002, 0, 0));
    effectState = 0;
    omAddPrcObj(MB1Ev_After5Effect, 0x4002, 0, 0)->user_data = &effectState;
    HuPrcChildWait();
    HuAudFXPlay(0x14F);
    vib = MBPlayerVibrateObjCreate(-1, 4, 5);

    for (i = 0; i <= 2880; i += 50) {
        scale = (sindf(i) / 2.0f) + 1.0f;
        HuSprScaleSet(mb1ev_After5NumData, 0, scale, (sindf(i) / 3.0f) + 1.0f);
        if (i >= (2880 / 2 + 1)) {
            effectState = 1;
        }
        HuPrcVSleep();
    }

    HuAudFXPlay(0x129);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    WipeCreateOut(0xB, 0x32);
    MBPlayerVibrateObjKill(vib);

    for (angle = 0.0f; WipeStatGet() != 0; angle += 0.1f) {
        HuSprScaleSet(mb1ev_After5NumData, 0, angle, angle);
        HuPrcVSleep();
    }

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    effectState = 2;
    for (i = 0; i < 4; i++) {
        HuSprGrpKill(mb1_After5GrpId[i]);
        HuSprKill(numSpr[i]);
    }

    WipeCreateIn(0xB, 0x5A);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    MBDlgResultWinExec(0x3A23);
    GwSystem.wackyWatchUsedState = WATCH_USED;
}

// Run a junction: find which way the player came from and let them choose the way on.
void MB1Ev_BranchMain(s16 (*masu)[3], BranchLink (*links)[2], DecisionTreeNonLeafNode **trees) {
    GW_PLAYER *player;
    UnkEA790Struct *win;
    BranchLink *link;
    s32 back;
    s32 sel;
    s32 count;
    s32 row;
    s32 col;
    s32 i;
    s16 *spaces;

    MBPlayerMotionSet(-1, -1, 2);
    HuPrcVSleep();
    MB1_BranchHelpStart();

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

    // Both arms are the same. This form is needed to match.
    if (spaces) {
        spaces = masu[row];
        link = links[row];
        win = MBArrowSelSpacesCreate(GwSystem.current_player_index, spaces);
        MBArrowSelStart(win, GwSystem.current_player_index, 0);
    } else {
        spaces = masu[row];
        link = links[row];
        win = MBArrowSelSpacesCreate(GwSystem.current_player_index, spaces);
        MBArrowSelStart(win, GwSystem.current_player_index, 0);
    }

    if (MBPlayerComCheck(-1)) {
        count = MBComTreeExec(trees[row]);
        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend(win, -2);
        }
        MBArrowSelMesgSend(win, -4);
    }

    sel = MBArrowSelWait(win);
    MBArrowSelKill(win);
    MB1_BranchHelpEnd();

    if (sel) {
        link++;
    }

    MBMoveNextMasuSet(-1, link->link, link->idx);

    switch (link->rev) {
        case 0:
            player->rev &= ~FLAG_REV;
            break;
        case 1:
            player->rev |= FLAG_REV;
            break;
    }
}

// Removes the model that follows a player with a mushroom effect.
void MB1Ev_StatusMarkKill(s32 playerIndex) {
    if (mb1ev_StatusMarkObj[playerIndex] != NULL) {
        omDelObj(mb1ev_StatusMarkObj[playerIndex]);
        mb1ev_StatusMarkObj[playerIndex] = NULL;
    }
    if (mb1ev_StatusMarkModel[playerIndex] != NULL) {
        MBModelKill(mb1ev_StatusMarkModel[playerIndex]);
        mb1ev_StatusMarkModel[playerIndex] = NULL;
    }
}

// Delete the status marks of all players.
void MB1Ev_StatusMarkObjKillAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (mb1ev_StatusMarkObj[i] != NULL) {
            omDelObj(mb1ev_StatusMarkObj[i]);
            mb1ev_StatusMarkObj[i] = NULL;
        }
    }
}

// Keeps the model circling its player.
void MB1Ev_StatusMarkMain(omObjData *obj) {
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
    model = mb1ev_StatusMarkModel[playerNo];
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

// Creates or re-shows a player's mushroom icon of the given type.
void MB1Ev_StatusMarkModelCreate(s32 playerNo, s32 type) {
    GW_PLAYER *player;
    Object *obj;
    s32 modelId;

    player = MBPlayerGet(playerNo);

    if (mb1ev_StatusMarkModel[playerNo] == NULL) {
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
        mb1ev_StatusMarkModel[playerNo] = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &player->player_obj->coords);
        obj->velocity.x = 20.0f;
        MBVecForwardSet(&obj->rot);
    } else {
        MBModelDispFlagOn(mb1ev_StatusMarkModel[playerNo]);
    }
}

// Starts the circling movement for a player's icon.
void MB1Ev_StatusMarkObjCreate(u32 playerIndex) {
    omObjData *obj = omAddObj(0x3FFF, 0, 0, -1, MB1Ev_StatusMarkMain);

    mb1ev_StatusMarkObj[playerIndex] = obj;
    obj->work[0] = playerIndex;
    mb1ev_StatusMarkObj[playerIndex]->work[1] = 0;
    mb1ev_StatusMarkObj[playerIndex]->work[2] = 0;
    mb1ev_StatusMarkObj[playerIndex]->rot.x = MBRand(360.0f);
    mb1ev_StatusMarkObj[playerIndex]->trans.x = 0.0f;
}

// Recreates the models from each player's status bits.
void MB1Ev_StatusMarkCreateAll(void) {
    s32 markType;
    s32 i;

    for (i = 0; i < 4; i++) {
        mb1ev_StatusMarkObj[i] = 0;
        mb1ev_StatusMarkModel[i] = 0;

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
            MB1Ev_StatusMarkModelCreate(i, markType);
            MB1Ev_StatusMarkObjCreate(i);
        }
    }

    func_800F8D54_shared_board(&MB1Ev_StatusMarkObjKillAll);
}

// At the start of a turn, announce a Poison Mushroom and clear its status.
void MB1Ev_NKinokoTurnStart(void) {
    GW_PLAYER *player;
    f32 scale;
    s32 mesNum;
    GW_SYSTEM *system = &GwSystem;

    player = MBPlayerGet(CUR_PLAYER);

    if ((GwSystem.slow_dice_flags >> system->current_player_index) & 1) {
        GWBoardFlagSet(0x10);
        system->slow_dice_flags &= ~(1 << system->current_player_index);
        if ((player->rev & 0x20) || ((player->rev & 0x8) && !(player->rev & 0x2))) {
            MBDlgWinExec(-1, 0x4219);
        } else {
            MBDlgWinExec(-1, 0x3A07);
        }

        if (player->rev & 2) {
            if (mb1ev_StatusMarkModel[system->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(
                        &mb1ev_StatusMarkModel[system->current_player_index]->scale,
                        scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB1Ev_StatusMarkKill(system->current_player_index);
        }

        if (player->rev & 8) {
            if (mb1ev_StatusMarkModel[system->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(
                        &mb1ev_StatusMarkModel[system->current_player_index]->scale,
                        scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB1Ev_StatusMarkKill(system->current_player_index);
        }

        player->rev &= ~(0x20 | 0x8 | 0x2);
    }
}

// Ends Bowser's form of the Poison Mushroom effect, with its message. It is status bit 8, which
// func_800E4A94_shared_board sets for every player.
void MB1Ev_ItemKoopaNKinoko(void) {
    GW_PLAYER *player;
    f32 scale;
    GW_SYSTEM *system = &GwSystem;

    player = MBPlayerGet(CUR_PLAYER);

    if (player->rev & 8) {
        MBDiceBlockKill(system->current_player_index);
        GWBoardFlagSet(0x10);
        GwSystem.slow_dice_flags &= ~(1 << system->current_player_index);
        MBDlgWinExec(-1, 0x4219);

        if (mb1ev_StatusMarkModel[system->current_player_index] != NULL) {
            for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                HuVecCopyXYZ(
                    &mb1ev_StatusMarkModel[system->current_player_index]->scale,
                    scale, scale, scale);
                HuPrcVSleep();
            }
        }
        MB1Ev_StatusMarkKill(system->current_player_index);

        player->rev &= ~(0x20 | 0x08);
        MBPlayerVibrate(-1, 2);
        MBDiceBlockCreate(system->current_player_index);
        HuPrcSleep(0xF);
    }
}

// Process: stops a rumble after 60 frames.
void MB1Ev_VibrateStopProc() {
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

extern s32 mb1_ComNKinokoTarget;

// Item use: give a chosen player the Poison Mushroom.
void MB1Ev_ItemNKinoko(void) {
    GW_PLAYER *player;
    UnkVibrateProcess *vib;
    f32 scaleX;
    f32 scaleY;
    f32 scale;
    s16 target;
    s16 saved;
    s32 sel;
    GW_SYSTEM *system = &GwSystem;

    MBDlgWinInsertCreate(-1, 0x5C01,
                         GwPlayer[0].chr + 0x1C00, GwPlayer[1].chr + 0x1C00,
                         GwPlayer[2].chr + 0x1C00, GwPlayer[3].chr + 0x1C00, 0);
    sel = MB1Ev_YesNoChoiceGet((DecisionTreeNonLeafNode *)2, mb1_ComNKinokoTarget);
    MBDlgWinClose();
    MBDlgWinKill();

    if (sel >= MB_MAX_PLAYERS) {
        target = func_800EF0D8_shared_board(0);
    } else if (sel < 0) {
        target = func_800EF0D8_shared_board(0);
    } else {
        target = sel;
    }

    GwSystem.slow_dice_flags |= 1 << target;
    player = MBPlayerGet(target);

    for (scaleX = 1.0f, scaleY = 1.0f; scaleX > 0.0f;) {
        scaleX -= 0.1f;
        scaleY += 0.07f;
        MBStatusItemScaleSet(system->current_player_index, MBItemSelNoGet(), scaleX, scaleY);
        HuPrcVSleep();
    }
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);

    if (target != system->current_player_index) {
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

    MB1Ev_StatusMarkKill(target);
    player->rev = (player->rev & 0x99) | 2;
    MB1Ev_StatusMarkModelCreate(target, 0);

    for (scale = 0.0f; scale <= 1.0f; scale += 0.08f) {
        HuVecCopyXYZ(&mb1ev_StatusMarkModel[target]->scale, scale, scale, scale);
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&mb1ev_StatusMarkModel[target]->scale, 1.0f, 1.0f, 1.0f);

    if (target == system->current_player_index) {
        MBPlayerMotionSet(target, 4, 2);
    } else {
        MBMotionSet(MBPlayerGet(target)->player_obj, 4, 2);
    }

    CharFXPlay(0x286, GwPlayer[target].chr);
    MB1Ev_StatusMarkObjCreate(target);
    vib = MBPlayerVibrateObjCreate(target, 1, 5);
    omAddPrcObj(MB1Ev_VibrateStopProc, 0x4002, 0, 0)->user_data = vib;
    HuPrcSleep(0x14);

    saved = system->current_player_index;
    system->current_player_index = target;
    if (player->rev & 0x80) {
        MBDlgWinExec(-1, 0x3A09);
    }
    MBDlgWinExec(-1, 0x3A06);
    system->current_player_index = saved;

    if (target == (s8)saved) { // TODO: casting hack
        MBPlayerMotionSet(-1, -1, 2);
    } else {
        MBMotionSet(MBPlayerGet(target)->player_obj, -1, 2);
        D_800A12D8_main = 0;
    }

    if (target != system->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(CUR_PLAYER)->player_obj->coords);
        HuPrcVSleep();
        WipeCreateIn(0, 0x10);
        HuPrcSleep(0x10);
    }

    if (target == system->current_player_index) {
        GWBoardFlagSet(0x10);
        MBDlgWinExec(-1, 0x3A07);
        for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
            HuVecCopyXYZ(&mb1ev_StatusMarkModel[target]->scale, scale, scale, scale);
            HuPrcVSleep();
        }
        HuVecCopyXYZ(&mb1ev_StatusMarkModel[target]->scale, 0.0f, 0.0f, 0.0f);
        MB1Ev_StatusMarkKill(system->current_player_index);
        MBDiceBlockKill(GwSystem.current_player_index);
        MBPlayerVibrate(-1, 2);
        MBDiceBlockCreate(GwSystem.current_player_index);
        HuPrcSleep(0xF);
        GwSystem.slow_dice_flags &= ~(1 << GwSystem.current_player_index);
        player->rev &= ~2;
    }
}

// At the start of a turn, announce a Reverse Mushroom and clear its status.
void MB1Ev_RKinokoTurnStart(void) {
    GW_PLAYER *player;
    f32 scale;
    GW_SYSTEM *system = &GwSystem;

    player = MBPlayerGet(CUR_PLAYER);

    if (player->rev & 0x80) {
        // TODO: why is it loading this as a u32?
        if ((player->rev & 0x40) || ((*((u32 *)&player->nnidx) & 0x14) == 0x10)) {
            MBDlgWinExec(-1, 0x421C);
        } else {
            MBDlgWinExec(-1, 0x3A03);
        }

        if (player->rev & 4) {
            if (mb1ev_StatusMarkModel[system->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(
                        &mb1ev_StatusMarkModel[system->current_player_index]->scale,
                        scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB1Ev_StatusMarkKill(system->current_player_index);
        }

        if (player->rev & 0x10) {
            if (mb1ev_StatusMarkModel[system->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(
                        &mb1ev_StatusMarkModel[system->current_player_index]->scale,
                        scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB1Ev_StatusMarkKill(system->current_player_index);
        }

        player->rev &= ~0x54;
    }
}

// Ends Bowser's form of the Reverse Mushroom effect, with its message. It is status bit 0x10, which
// func_800E4B18_shared_board sets for every player.
void MB1Ev_ItemKoopaRKinoko(void) {
    GW_PLAYER *player;
    f32 scale;
    GW_SYSTEM *system = &GwSystem;

    player = MBPlayerGet(CUR_PLAYER);

    if (player->rev & 0x10) {
        MBDiceBlockKill(system->current_player_index);
        MBDlgWinExec(-1, 0x421C);

        if (mb1ev_StatusMarkModel[system->current_player_index] != NULL) {
            for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                HuVecCopyXYZ(
                    &mb1ev_StatusMarkModel[system->current_player_index]->scale,
                    scale, scale, scale);
                HuPrcVSleep();
            }
        }
        MB1Ev_StatusMarkKill(system->current_player_index);

        player->rev &= ~0x50;
        MBPlayerVibrate(-1, 2);
        MBDiceBlockCreate(system->current_player_index);
        HuPrcSleep(0xF);
    }
}

// Item use: give a chosen player the Reverse Mushroom.
void MB1Ev_ItemRKinoko(void) {
    GW_PLAYER *player;
    UnkVibrateProcess *vib;
    f32 scaleX;
    f32 scaleY;
    f32 scale;
    s16 target;
    s16 saved;
    s32 sel;
    GW_SYSTEM *system = &GwSystem;

    MBDlgWinInsertCreate(-1, 0x5C01,
                         GwPlayer[0].chr + 0x1C00, GwPlayer[1].chr + 0x1C00,
                         GwPlayer[2].chr + 0x1C00, GwPlayer[3].chr + 0x1C00, 0);
    sel = MB1Ev_YesNoChoiceGet((DecisionTreeNonLeafNode *)2, mb1_ComRKinokoTarget);
    MBDlgWinClose();
    MBDlgWinKill();

    if (sel >= MB_MAX_PLAYERS) {
        target = func_800EF0D8_shared_board(0);
    } else if (sel < 0) {
        target = func_800EF0D8_shared_board(0);
    } else {
        target = sel;
    }

    player = MBPlayerGet(target);
    player->rev |= 0x80;

    for (scaleX = 1.0f, scaleY = 1.0f; scaleX > 0.0f;) {
        scaleX -= 0.1f;
        scaleY += 0.07f;
        MBStatusItemScaleSet(system->current_player_index, MBItemSelNoGet(), scaleX, scaleY);
        HuPrcVSleep();
    }
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0);

    if (target != system->current_player_index) {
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

    MB1Ev_StatusMarkKill(target);
    player->rev = (player->rev & 0x99) | 4;
    MBPlayerVibrate(target, 3);
    MB1Ev_StatusMarkModelCreate(target, 1);

    for (scale = 0.0f; scale <= 1.0f; scale += 0.08f) {
        HuVecCopyXYZ(&mb1ev_StatusMarkModel[target]->scale, scale, scale, scale);
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&mb1ev_StatusMarkModel[target]->scale, 1.0f, 1.0f, 1.0f);

    if (target == system->current_player_index) {
        MBPlayerMotionSet(target, 4, 2);
    } else {
        MBMotionSet(MBPlayerGet(target)->player_obj, 4, 2);
    }

    CharFXPlay(0x286, GwPlayer[target].chr);
    vib = MBPlayerVibrateObjCreate(target, 1, 5);
    MB1Ev_StatusMarkObjCreate(target);
    omAddPrcObj(MB1Ev_VibrateStopProc, 0x4002, 0, 0)->user_data = vib;
    HuPrcSleep(0x14);

    saved = system->current_player_index;
    system->current_player_index = target;
    if (((saved == target) && (MBDiceTypeGet(saved) == 3)) ||
        ((GwSystem.slow_dice_flags >> target) & 1)) {
        MBDlgWinExec(-1, 0x3A05);
    }
    MBDlgWinExec(-1, 0x3A02);
    system->current_player_index = saved;

    if (target == (s8)saved) {
        MBPlayerMotionSet(-1, -1, 2);
    } else {
        MBMotionSet(MBPlayerGet(target)->player_obj, -1, 2);
        D_800A12D8_main = 0;
    }

    if (target != system->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(CUR_PLAYER)->player_obj->coords);
        HuPrcVSleep();
        WipeCreateIn(0, 0x10);
        HuPrcSleep(0x10);
    }

    if (target == system->current_player_index) {
        MB1Ev_RKinokoTurnStart();
    }
}

extern f32 mb1ev_RobBoxSprPos1[][2];
extern f32 mb1ev_RobBoxSprPos2[][2];

// Item use: run the RobBox item on another player.
void MB1Ev_ItemRobBox(void) {
    char inserts[4][0x10];
    u8 enabled[6];
    Object *box;
    s32 slot;
    s32 count;
    f32 scale;
    GW_SYSTEM *system = &GwSystem;
    s32 i;
    s32 j;
    u16 *motPtr;
    u16 motId;
    char pad[8];
    s32 target = 0;

    MB1Ev_ItemUseStart();
    box = MBModelCreate(0x21, NULL);
    Hu3DModelScaleSet(box->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&box->coords, &MBPlayerGet(CUR_PLAYER)->player_obj->coords);
    Hu3DMotionAttrChange(box->omObj1->model[0], 2, 1);
    box->velocity.x = 100.0f;
    HuAudFXPlay(0x142);

    while (box->velocity.x > 30.0f) {
        box->velocity.x -= 1.0f;
        HuPrcVSleep();
    }

    if (target != 0) {
        for (i = 0; i < 0x439; i += 0x1E) {
            HuVecCopyXYZ(&box->scale, (sindf(i) / 2.0f) + 1.0f, (sindf(i) / 2.0f) + 1.0f, (sindf(i) / 2.0f) + 1.0f);
            HuPrcVSleep();
        }
    }

    HuAudFXPlay(0x149);
    Hu3DMotionAttrChange(box->omObj1->model[0], 1, 0);
    HuPrcSleep(0x14);

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (GwSystem.current_player_index == i) {
            inserts[i][0] = 1;
            enabled[i] = 0;
        } else {
            inserts[i][0] = 8;
            enabled[i] = 1;
        }
        func_800E2260_shared_board(i, &inserts[i][1]);
    }
    enabled[4] = 1;
    enabled[5] = 1;

    MBDlgWinInsertCreate(-1, 0x5C01, (s32)inserts[0], (s32)inserts[1],
                         (s32)inserts[2], (s32)inserts[3], 0);
    target = MB1Ev_ItemTargetChoiceGet(enabled, 0);
    MBDlgWinClose();
    MBDlgWinKill();

    if (target == MB_MAX_PLAYERS) {
        target = func_800EF0D8_shared_board(1);
    }

    if (GwPlayer[target].itemNo[0] == ITEM_NONE) {
        MBPlayerMotionSet(-1, 3, 0);
        CharFXPlayPlayer(0x286, system->current_player_index);
        HuPrcSleep(0x3C);
        func_800E2260_shared_board(target, inserts[0]);
        MBWinInsertOpen(0x3A0F, inserts[0], 0, 0, 0, 0);
        MBWinWaitForPlayer(system->current_player_index);
        MBWinCloseKill();
        MBPlayerMotionShiftSet(-1, -1, 0, 0xA, 2);
        MBModelKill(box);
        GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] = ITEM_NONE;
        MBItemRemoveEmpty(system->current_player_index);
        return;
    }

    i = MBItemFindEmpty(target);
    if (i == -1) {
        i = ARRAY_COUNT(GwPlayer->itemNo);
    }
    slot = MBRand(i);

    GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] =
        GwPlayer[target].itemNo[slot];
    GwPlayer[target].itemNo[slot] = ITEM_NONE;
    MBItemRemoveEmpty(target);
    MBPlayerVibrate(target, 3);

    if (MBItemSelNoGet() == slot) {
        MBStatusItemTPLvlSet(target, MBItemSelNoGet(), 0);
    }
    MBStatusItemSprKill(-1);
    MBStatusItemPosSet(system->current_player_index, MBItemSelNoGet(),
                       mb1ev_RobBoxSprPos2[system->current_player_index][0],
                       mb1ev_RobBoxSprPos2[system->current_player_index][1]);
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0x100);
    MBStatusItemTPLvlSet(target, slot, 0);
    MBStatusItemPriSet(system->current_player_index, MBItemSelNoGet(), 0x4786);

    HuPrcChildLink(HuPrcCurrentGet(),
                   MB1Ev_ItemMoveCreate(-1,
                                        mb1ev_RobBoxSprPos2[system->current_player_index][0],
                                        mb1ev_RobBoxSprPos2[system->current_player_index][1],
                                        mb1ev_RobBoxSprPos1[system->current_player_index][0],
                                        mb1ev_RobBoxSprPos1[system->current_player_index][1],
                                        5));
    HuPrcChildWait();

    CharFXPlayPlayer(0x274, system->current_player_index);
    MBPlayerMotionLoad(system->current_player_index, 5, 0x31);
    MBPlayerMotionSet(-1, 5, 0);
    HuPrcSleep(0x32);
    MBPlayerMotionShiftSet(system->current_player_index, -1, 0, 0xA, 2);
    HuPrcSleep(0xB);

    MOTION_ID_GET(6, motPtr, i);

    MBPlayerMotionLoad(system->current_player_index, 5,
                       motId);
    MBModelKill(box);

    MBDlgWinInsertCreate(-1, 0x3A0D,
                         GwPlayer[target].chr + 0x1C00,
                         GwPlayer[system->current_player_index].chr + 0x1C00, 0, 0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    MB1Ev_ItemToStatus();
}

Process *MBPosStepEndCreate(Vec *, Vec *, Vec *, f32);

// Slippery path: the player crosses it and may slip.
void MB1Ev_TuruturuMain(void) {
    Vec pos;
    Vec dir;
    s32 success;
    s32 seNo = 0;
    GW_PLAYER *other = NULL;
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player;
    GW_PLAYER *playerP;
    Object *obj;
    SpaceData *space;
    SpaceData *back;
    SpaceData *side;
    Process *child;
    u32 *motion;
    s32 stopped;
    s32 i;
    f32 angle;
    f32 speed;

    MBPlayerMotionLoad(system->current_player_index, 5, 0xA);
    MBPlayerMotionLoad(system->current_player_index, 6, 0x10);
    if ((GwSystem.boardData.halfWordBytes[1] >> system->current_player_index) & 1) {
        success = MBRandCheck100(90) != 0;
    } else {
        success = MBRandCheck100(70) != 0;
    }
    if (!success) {
        GwSystem.boardData.halfWordBytes[1] |= 1 << system->current_player_index;
        mbWalkNum = 0;
    } else {
        GwSystem.boardData.halfWordBytes[1] &= ~(1 << system->current_player_index);
    }
    MBDiceNumberKill(system->current_player_index);
    player = MBPlayerGet(CUR_PLAYER);
    switch (MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
        case 0x5A:
            MBMasuGet(0x5B);
            space = MBMasuGet(0x74);
            back = MBMasuGet(0x5A);
            side = MBMasuGet(0x8A);
            break;
        case 0x47:
            MBMasuGet(0x48);
            space = MBMasuGet(0x75);
            back = MBMasuGet(0x47);
            side = MBMasuGet(0x8B);
            break;
        default:
            MBMasuGet(0x79);
            space = MBMasuGet(0x76);
            back = MBMasuGet(0x3E);
            side = MBMasuGet(0x8C);
            break;
    }
    playerP = MBPlayerGet(CUR_PLAYER);
    obj = playerP->player_obj;
    HuVecCopy3F(&dir, &space->coords);
    MBVecDirGet(&obj->coords, &dir, &obj->rot);
    MBPlayerMotionSet(-1, 0, 2);
    angle = atan2df(obj->rot.x, -obj->rot.z) + 180.0f;
    speed = 2.0f;
    for (i = 0; i < 3; i++) {
        obj->coords.x += sindf(angle) * speed;
        obj->coords.z -= cosdf(angle) * speed;
        HuPrcVSleep();
    }
    MBPlayerMotionShiftSet(-1, -1, 0, 2, 2);
    HuPrcSleep(2);
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
    HuPrcChildWait();
    MBPlayerMotionSet(-1, 1, 2);
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i != system->current_player_index) {
            GW_PLAYER *p = MBPlayerGet(i);
            Vec *coords;

            switch (MBMasuLinkMasuIdGet(p->clink, p->cidx)) {
                case 0x5A:
                    coords = &p->player_obj->coords;
                    HuVecCopy3F(&pos, coords);
                    pos.x += 5.0f;
                    pos.z -= 5.0f;
                    MBPosStepEndCreate(coords, &pos, coords, 2.0f);
                    break;
                case 0x47:
                    coords = &p->player_obj->coords;
                    HuVecCopy3F(&pos, coords);
                    pos.x += 10.0f;
                    pos.z -= 5.0f;
                    MBPosStepEndCreate(coords, &pos, coords, 2.0f);
                    break;
            }
        }
    }
    MBPlayerVibrate(-1, 1);
    angle -= 180.0f;
    speed = 4.0f;
    for (i = 0, stopped = 0; i < 30; i++) {
        obj->coords.x += sindf(angle) * speed;
        obj->coords.z -= cosdf(angle) * speed;
        if (speed > 0.0f) {
            speed -= 0.25f;
        } else if (stopped == 0) {
            stopped = 1;
            seNo = HuAudFXPlay(0x187);
            MBPlayerSpeedSet(system->current_player_index, 2.0f);
        }
        HuPrcVSleep();
    }
    HuAudFXStop(seNo);
    if (success) {
        MBDiceNumberDisp(system->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWait();
        switch (MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
            case 0x5A:
                playerP->clink = 7;
                playerP->cidx = 3;
                playerP->nlink = 7;
                playerP->nidx = 4;
                playerP->blink = 7;
                playerP->bidx = 2;
                break;
            case 0x47:
                playerP->clink = 8;
                playerP->cidx = 2;
                playerP->nlink = 8;
                playerP->nidx = 3;
                playerP->blink = 8;
                playerP->bidx = 1;
                break;
            default:
                playerP->clink = 9;
                playerP->cidx = 2;
                playerP->nlink = 9;
                playerP->nidx = 3;
                playerP->blink = 9;
                playerP->bidx = 1;
                break;
        }
    } else {
        MBPlayerVibrate(-1, 3);
        HuAudFXPlay(0x188);
        MBPlayerMotionSet(-1, 5, 0);
        MBPlayerMotionWait(-1);
        MBPlayerMotionSet(-1, 6, 1);
        HuVecCopy3F(&pos, &back->coords);
        MBVecDirGet(&pos, &obj->coords, &obj->rot);
        child = MBPosStepEndCreate(&obj->coords, &pos, &obj->coords, 2.0f);
        HuPrcChildLink(HuPrcCurrentGet(), child);
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            if (system->current_player_index == i) {
                continue;
            }
            other = MBPlayerGet(i);
            if (MBMasuLinkMasuIdGet(player->clink, player->cidx) == MBMasuLinkMasuIdGet(other->clink, other->cidx)) {
                break;
            }
        }
        if (i < MB_MAX_PLAYERS) {
            MBPosStepCreate(&other->player_obj->coords, &side->coords, &other->player_obj->coords, 2.0f);
        }
        HuPrcChildWait();
        MBWinOpen(0x300);
        MBWinTextWait(system->current_player_index);
        MBWinCloseKill();
        MBPlayerMotionSet(-1, 6, 0);
        MBPlayerMotionWait(-1);
        MBPlayerMotionSet(-1, -1, 2);
    }
    motion = D_80101734_shared_board[0];
    for (i = 6; i != 0; i--) {
        motion++;
    }
    MBPlayerMotionLoad(system->current_player_index, 5, ((u16 *)motion)[1]);
    motion = D_80101734_shared_board[0];
    for (i = 7; i != 0; i--) {
        motion++;
    }
    MBPlayerMotionLoad(system->current_player_index, 6, ((u16 *)motion)[1]);
    if (!success) {
        HuPrcSleep(5);
        MBItemKSuitEnd();
    }
}

// Passing event of the slippery path.
void MB1Ev_Turuturu() {
    GW_PLAYER *player;

    player = MBPlayerGet(CUR_PLAYER);
    if (mbWalkNum != 0) {
        if (!(player->rev & FLAG_REV)) {
            HuPrcSleep(0xA);
            MB1Ev_TuruturuMain();
        }
    }
}

// Runs the slide event if a forward-walking player is on one of its spaces.
void MB1Ev_TuruturuCheck(void) {
    GW_PLAYER *player = MBPlayerGet(CUR_PLAYER);

    if (!(player->rev & FLAG_REV)) {
        switch (MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
            case 0x3E:
            case 0x47:
            case 0x5A:
                MB1Ev_TuruturuMain();
                break;
        }
    }
}

// Create the snowman and keep its models in place.
void MB1Ev_SnowmanObjMain(void) {
    Object *obj;
    SpaceData *space;
    f32 baseZ;
    f32 angle;

    obj = MBModelCreate(0x2F, NULL);
    mb1ev_SnowmanObj = obj;
    space = MBMasuGet(0x83);

    mb1ev_SnowmanModelA = MBModelCreate(0x2D, NULL);
    HuVecCopy3F(&mb1ev_SnowmanModelA->coords, &MBMasuGet(0x81)->coords);
    mb1ev_SnowmanModelA->coords.x += 1.0f;
    mb1ev_SnowmanModelA->coords.z -= 20.0f;
    mb1ev_SnowmanModelA->scale.x = 1.2f;
    mb1ev_SnowmanModelA->scale.z = 1.2f;
    MBModelDispOn(mb1ev_SnowmanModelA);

    while (1) {
        Hu3DMotionAttrChange(obj->omObj1->model[0], 1, 1);
        HuVecCopy3F(&obj->coords, &space->coords);
        obj->coords.x -= 10.0f;
        MBModelDispOn(obj);

        while (mb1ev_SnowmanActiveF == 0) {
            HuPrcVSleep();
        }

        for (angle = 0.0f, baseZ = obj->coords.z; angle < 720.0f; angle += 40.0f) {
            obj->coords.z = baseZ + (2.0f * sindf(angle));
            HuPrcVSleep();
        }
        obj->coords.z = baseZ;
        HuAudFXPlay(0x189);

        while (mb1ev_SnowmanActiveF != 0) {
            obj->coords.y += 10.0f;
            HuPrcVSleep();
        }

        MBModelDispOff(obj);
    }
}

// Swaps in the second model on the snowman's space.
void MB1Ev_SnowmanModelBShow() {
    Object *obj;
    Object *cur;
    Object *model;

    cur = mb1ev_SnowmanModelB;
    if (cur == NULL) {
        model = MBModelCreate(0x2E, 0);
        mb1ev_SnowmanModelB = model;
        MBModelTempAllocFree(model);
        HuVecCopy3F(&(mb1ev_SnowmanModelB->coords), &(MBMasuGet(0x81)->coords));
        obj = mb1ev_SnowmanModelB;
        obj->coords.x = obj->coords.x + 1.0f;
        obj->coords.z = obj->coords.z - 20.0f;
        obj->scale.x = 1.2f;
        obj->scale.z = 1.2f;
        MBModelDispOn(obj);
        MBModelKill(mb1ev_SnowmanModelA);
        mb1ev_SnowmanModelA = NULL;
    }
}

// Swaps in the first model on the snowman's space.
void MB1Ev_SnowmanModelAShow() {
    Object *obj;
    Object *cur;
    Object *model;

    cur = mb1ev_SnowmanModelA;
    if (cur == NULL) {
        model = MBModelCreate(0x2D, 0);
        mb1ev_SnowmanModelA = model;
        MBModelTempAllocFree(model);
        HuVecCopy3F(&(mb1ev_SnowmanModelA->coords), &(MBMasuGet(0x81)->coords));
        obj = mb1ev_SnowmanModelA;
        obj->coords.x = obj->coords.x + 1.0f;
        obj->coords.z = obj->coords.z - 20.0f;
        obj->scale.x = 1.2f;
        obj->scale.z = 1.2f;
        MBModelDispOn(obj);
        MBModelKill(mb1ev_SnowmanModelB);
        mb1ev_SnowmanModelB = NULL;
    }
}

Process *MB1Ev_SnowmanMoveCreate(Vec *, Vec *, Vec *, f32);
extern DecisionTreeNonLeafNode *mb1ev_SnowmanRollComTree[];

// Move one player who is caught by the rolling snowball.
void MB1Ev_SnowmanRoll(void) {
    Vec pos;
    Vec ballPos;
    SnowmanRollWork *work = HuPrcCurrentGet()->user_data;
    f32 width = 20.0f;
    Object *ball = mb1ev_SnowmanModel;
    GW_PLAYER *player = MBPlayerGet(work->playerNo);
    Object *obj = player->player_obj;
    s32 order = work->order;
    s32 path = work->path;
    s16 *list = mb1ev_SnowmanPathTbl[path];
    Process *proc = HuPrcCurrentGet();
    UnkVibrateProcess *vibrate;
    SpaceData *space;
    s32 state;
    s32 frames;
    s32 count;
    s32 idx;
    s32 next;
    u16 *motPtr;
    s32 i;
    s32 no;
    f32 dist;
    f32 y;
    f32 speed;
    f32 grav;

    MBPlayerMotionLoad(work->playerNo, 6, 0x70);
    if (path & 1) {
        width = 15.0f;
    }
    vibrate = MBPlayerVibrateObjCreate(work->playerNo, 0, 5);
    state = 0;
    while (TRUE) {
        space = MBMasuGet(MBMasuLinkMasuIdGet(player->clink, player->cidx));
        HuVecCopy3F(&pos, &obj->coords);
        HuVecCopy3F(&ballPos, &ball->coords);
        if (path & 1) {
            pos.x = ballPos.x = 0.0f;
        } else {
            pos.z = ballPos.z = 0.0f;
        }
        if (HuVecDistance(&pos, &ballPos) < 2.0f * mb1ev_SnowmanTopSpeed + 100.0f + order * width && state == 0) {
            mb1ev_ActionSprId[work->playerNo] = 2;
        }
        if (HuVecDistance(&pos, &ballPos) < order * width + 100.0f) {
            if ((D_800C9520_main[GwPlayer[work->playerNo].pad] & 0x8000) && state != 0) {
                if (state != 2) {
                    mb1ev_ActionSprId[work->playerNo] = 4;
                    if (work->playerNo == GwSystem.current_player_index) {
                        MBPlayerMotionSet(-1, 4, 2);
                    } else {
                        MBMotionSet(obj, 4, 2);
                    }
                }
                state = 2;
            }
            if ((D_800C9520_main[GwPlayer[work->playerNo].pad] & 0x8000) && state == 0) {
                state = 1;
            }
        } else {
            if ((D_800C9520_main[GwPlayer[work->playerNo].pad] & 0x8000) && state == 0) {
                if (state != 2) {
                    mb1ev_ActionSprId[work->playerNo] = 4;
                    if (work->playerNo == GwSystem.current_player_index) {
                        MBPlayerMotionSet(-1, 4, 2);
                    } else {
                        MBMotionSet(obj, 4, 2);
                    }
                }
                state = 2;
            }
        }
        if (HuVecDistance(&pos, &ballPos) < order * width + 31.0f) {
            break;
        }
        MBVecDirGet(&obj->coords, &ball->coords, &obj->rot);
        HuPrcVSleep();
    }
    if (MBPlayerComCheck(work->playerNo) && MBComTreeExec(mb1ev_SnowmanRollComTree[path])) {
        state = 1;
    }
    if (state == 1) {
        MBPlayerVibrateObjKill(vibrate);
        mb1ev_ActionSprId[work->playerNo] = 3;
        if (work->playerNo == GwSystem.current_player_index) {
            MBPlayerMotionSet(-1, 2, 0);
        } else {
            MBMotionSet(obj, 2, 0);
        }
        CharFXPlayPlayer(0x274, work->playerNo);
        CharFXPlayPlayer(0x3A, work->playerNo);
        dist = HuVecDistance(&pos, &ballPos);
        if (mb1ev_SnowmanTopSpeed > mb1ev_SnowmanSpeed) {
            frames = (dist + 50.0f) / mb1ev_SnowmanTopSpeed;
        } else {
            frames = (dist + 40.0f) / mb1ev_SnowmanTopSpeed;
        }
        grav = -0.5f;
        do {
            for (y = 0.0f, speed = 7.0f, count = 0; y >= 0.0f; count++) {
                speed += grav;
                y += speed;
            }
            if (frames < count) {
                break;
            }
            grav += 0.05f;
        } while (grav < -0.2f);
        MBModelJumpSet(obj, 7.0f, grav);
        MBModelJumpWait(obj);
        CharFXPlayPlayer(0x31, work->playerNo);
        MBPlayerMotionShiftSet(work->playerNo, -1, 0, 5, 2);
        if (work->playerNo == GwSystem.current_player_index) {
            MBPlayerMotionSet(-1, -1, 2);
        } else {
            MBMotionSet(obj, -1, 2);
        }
    } else {
        mb1ev_ActionSprId[work->playerNo] = 4;
        if (work->playerNo == GwSystem.current_player_index) {
            MBPlayerMotionSet(-1, 6, 2);
        } else {
            MBMotionSet(obj, 1, 2);
        }
        while (*list != -1) {
            space = MBMasuGet(*list);
            list++;
        }
        HuVecCopy3F(&pos, &space->coords);
        MBVecDirGet(&obj->coords, &pos, &obj->rot);
        CharFXPlayPlayer(0x286, work->playerNo);
        HuPrcChildLink(proc, MB1Ev_SnowmanMoveCreate(&obj->coords, &pos, &obj->coords, mb1ev_SnowmanSpeed));
        HuPrcChildWait();
        HuVecCopy3F(&pos, &MBMasuGet(mb1ev_SnowmanMasuTbl1[path])->coords);
        idx = order + 1;
        idx -= work->count;
        next = order + 1;
        if (next - work->count < 0) {
            idx = work->count - next;
        }
        switch (work->count) {
            case 2:
                pos.x += mb1ev_SnowmanOfsTbl1[idx][0];
                pos.z += mb1ev_SnowmanOfsTbl1[idx][1];
                break;
            case 3:
                pos.x += mb1ev_SnowmanOfsTbl2[idx][0];
                pos.z += mb1ev_SnowmanOfsTbl2[idx][1];
                break;
            case 4:
                pos.x += mb1ev_SnowmanOfsTbl3[idx][0];
                pos.z += mb1ev_SnowmanOfsTbl3[idx][1];
                break;
        }
        if (path == 1) {
            pos.x -= 20.0f;
        }
        MBVecDirGet(&obj->coords, &pos, &obj->rot);
        HuPrcChildLink(proc, MBPosStepCreate(&obj->coords, &pos, &obj->coords, mb1ev_SnowmanTopSpeed));
        HuPrcChildWait();
        if (!(path & 1)) {
            pos.z += 35.0f;
            MBVecDirGet(&obj->coords, &pos, &obj->rot);
            HuPrcChildLink(proc, MBPosStepCreate(&obj->coords, &pos, &obj->coords, mb1ev_SnowmanTopSpeed));
            HuPrcChildWait();
        }
        MBPlayerVibrateObjKill(vibrate);
        if (work->playerNo == GwSystem.current_player_index) {
            MBPlayerMotionSet(-1, -1, 2);
        } else {
            MBMotionSet(obj, -1, 2);
        }
        if (!(path & 1)) {
            MBPlayerTurnMasu(work->playerNo, 0xA, mb1ev_SnowmanMasuTbl2[path]);
        }
        switch (path) {
            case 0:
                player->clink = 12;
                player->cidx = 1;
                player->nlink = 12;
                player->nidx = 2;
                player->blink = 10;
                player->bidx = 11;
                break;
            case 1:
                player->clink = 1;
                player->cidx = 1;
                player->nlink = 1;
                player->nidx = 2;
                player->blink = 1;
                player->bidx = 0;
                break;
            case 2:
                player->clink = 5;
                player->cidx = 7;
                player->nlink = 5;
                player->nidx = 8;
                player->blink = 5;
                player->bidx = 6;
                break;
            default:
                player->clink = 3;
                player->cidx = 0;
                player->nlink = 3;
                player->nidx = 1;
                player->blink = 15;
                player->bidx = 10;
                break;
        }
        if (GwSystem.current_player_index == work->playerNo && (player->rev & 0x80)) {
            no = player->nlink;
            player->nlink = player->blink;
            player->blink = no;
            no = player->nidx;
            player->nidx = player->bidx;
            player->bidx = no;
        }
    }
    for (motPtr = (u16 *)D_80101734_shared_board[0], i = 7; i != 0; i--, motPtr += 2) {
    }
    MBPlayerMotionLoad(work->playerNo, 6, motPtr[1]);
    omDelPrcObj(NULL);
}

// Count the players standing on one snowball path.
s32 MB1Ev_SnowmanPathGet(s32 path) {
    GW_PLAYER *player;
    s16 *list;
    s32 count;
    s32 i;

    list = mb1ev_SnowmanPathTbl[path];
    count = 0;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        mb1ev_ActionSprId[i] = 0;
    }

    do {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            player = MBPlayerGet(i);
            if (*list == MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
                mb1ev_ActionSprId[i] = 1;
                count++;
            }
        }
        list++;
    } while (*list != -1);

    return count;
}

// Count the players on a path and on the next one.
s32 MB1Ev_SnowmanPathPairGet(s32 path) {
    s32 count;

    count = MB1Ev_SnowmanPathGet(path++);
    return count + MB1Ev_SnowmanPathGet(path);
}

// Sets the snowball's top speed from four choices; -1 picks one other than the last.
void MB1Ev_SnowmanSpeedSet(s32 choice) {

    if (choice == -1) {
        do {
            choice = rand8() % 4;
        } while (mb1ev_SnowmanLastSpeed == (f32)choice);
        mb1ev_SnowmanLastSpeed = (f32)choice;
    }
    switch (choice) {
        case 0:
            mb1ev_SnowmanTopSpeed = 2.0f;
            break;
        case 1:
            mb1ev_SnowmanTopSpeed = 2.3f;
            break;
        case 2:
            mb1ev_SnowmanTopSpeed = 2.5f;
            break;
        default:
            mb1ev_SnowmanTopSpeed = 2.7f;
            break;
    }
}

// Process: moves toward a point, speeding up to the top speed.
void MB1Ev_SnowmanMoveProc(void) {
    SnowmanMoveWork *work;
    f32 speed;

    work = HuPrcCurrentGet()->user_data;
    speed = work->speed;

    while (!(speed > HuVecDistance(&work->pos, &work->dest))) {
        HuVecSubtract(work->out, &work->dest, &work->pos);
        MBVecNormalize(work->out);
        HuVecMulScalar(work->out, speed, work->out);
        HuVecAdd(work->out, work->out, &work->pos);
        HuVecCopy3F(&work->pos, work->out);

        if (speed < mb1ev_SnowmanTopSpeed) {
            speed += 0.05f;
        }
        if (mb1ev_SnowmanTopSpeed < speed) {
            speed = mb1ev_SnowmanTopSpeed;
        }
        mb1ev_SnowmanSpeed = speed;
        HuPrcVSleep();
    }

    HuVecCopy3F(work->out, &work->dest);
    omDelPrcObj(NULL);
}

// Start a process that moves something between two points.
Process *MB1Ev_SnowmanMoveCreate(Vec *from, Vec *to, Vec *out, f32 speed) {
    Process *process;
    SnowmanMoveWork *work;

    process = omAddPrcObj(MB1Ev_SnowmanMoveProc, 0x4002, 0, 0x50);
    work = HuMemMemoryAlloc(process->heap, sizeof(SnowmanMoveWork));
    process->user_data = work;
    work->pos = *from;
    work->dest = *to;
    work->out = out;
    work->speed = speed;
    return process;
}

// Show the sprites that prompt the player to act.
void MB1Ev_ActionTimeSpr(void) {
    s32 spr[3][4];
    s32 base;
    s32 num;
    s32 grp;
    Process *proc;
    Unk3 *help;
    void *data;
    s32 cgrp;
    f32 f;
    f32 angle;
    f32 step;
    s32 i;
    s32 j;
    s32 count;
    s32 flag;
    s32 done;
    s32 alpha;

    i = 0;
    proc = HuPrcCurrentGet();
    data = DataRead(0x1300F7);
    base = HuSprResRead(data);
    DataClose(data);
    data = DataRead(0x1300F8);
    spr[0][0] = HuSprResRead(data);
    DataClose(data);
    data = DataRead(0x1300FB);
    spr[0][1] = HuSprResRead(data);
    DataClose(data);
    data = DataRead(0x1300F9);
    spr[0][2] = HuSprResRead(data);
    DataClose(data);
    data = DataRead(0x1300FA);
    spr[0][3] = HuSprResRead(data);
    DataClose(data);
    data = DataRead(0x1300FC);
    num = HuSprResRead(data);
    DataClose(data);
    do {
        data = DataRead((GwPlayer[i].chr + 8) | 0x210000);
        spr[1][i] = HuSprResRead(data);
        DataClose(data);
        i++;
    } while (i < 4);

    grp = HuSprGrpCreate(1, 5);
    HuSprResSet(grp, 0, base, 0);
    HuSprAttrReset(grp, 0, 0xFFFF);
    HuSprAttrSet(grp, 0, 0x1008);
    HuSprPriSet(grp, 0, 0x1000);
    HuSprPosSet(grp, 0, 0xA0, 0x5A);

    f = 0.0f;
    step = 30.0f;
    count = 0;
    flag = 0;
    while (TRUE) {
        if (f >= 90.0f && flag == 0) {
            flag = 1;
            count++;
        }
        if (f >= 360.0f) {
            flag = 0;
            f -= 360.0f;
        }
        if (f >= 180.0f && f <= 360.0f) {
            HuSprAttrSet(grp, 0, 2);
        } else {
            HuSprAttrReset(grp, 0, 2);
        }
        angle = f;
        if (f >= 180.0f) {
            angle = f - 180.0f;
        }
        HuSprScaleSet(grp, 0, 1.0f, sindf(angle));
        if (count >= 2) {
            break;
        }
        HuPrcVSleep();
        f += step;
    }
    HuSprAttrReset(grp, 0, 2);
    HuSprScaleSet(grp, 0, 1.0f, 1.0f);

    help = MBHelpWinCreate(0x14, 0xA0, 1);
    for (i = 0; i < 4; i++) {
        cgrp = spr[2][i] = HuSprGrpCreate(6, 5);
        HuSprResSet(cgrp, 0, num, 0);
        HuSprAnmModeSet(cgrp, 0, 0);
        HuSprAttrReset(cgrp, 0, 0xFFFF);
        if (mb1ev_ActionSprId[i] != 0) {
            HuSprAttrSet(cgrp, 0, 8);
        } else {
            HuSprAttrSet(cgrp, 0, 0x8000);
        }
        HuSprPriSet(cgrp, 0, 0x1000);
        HuSprParentSet(cgrp, 0, -1);
        HuSprResSet(cgrp, 1, spr[1][i], 0);
        HuSprAnmModeSet(cgrp, 1, 0);
        HuSprAttrReset(cgrp, 1, 0xFFFF);
        if (mb1ev_ActionSprId[i] != 0) {
            HuSprAttrSet(cgrp, 1, 8);
        } else {
            HuSprAttrSet(cgrp, 1, 0x8000);
        }
        HuSprPriSet(cgrp, 1, 0x1000);
        HuSprPosSet(cgrp, 1, 0, -9);
        HuSprParentSet(cgrp, 1, 0);
        for (j = 0; j < 4; j++) {
            HuSprResSet(cgrp, j + 2, spr[0][j], 0);
            HuSprAnmModeSet(cgrp, j + 2, 1);
            HuSprAttrReset(cgrp, j + 2, 0xFFFF);
            if (mb1ev_ActionSprId[i] == j + 1) {
                HuSprAttrSet(cgrp, j + 2, 8);
            } else {
                HuSprAttrSet(cgrp, j + 2, 0x8000);
            }
            HuSprPriSet(cgrp, j + 2, 0x1000);
            HuSprPosSet(cgrp, j + 2, 0, 9);
            HuSprParentSet(cgrp, j + 2, 0);
        }
        HuSprPosSet(cgrp, 0, i * 70 + 55, 200);
    }
    HuPrcSleep(20);

    f = 90.0f;
    count = 0;
    done = 0;
    flag = 0;
    alpha = 255;
    while (TRUE) {
        if (f >= 360.0f && flag == 0) {
            flag = 1;
            count++;
        }
        if (f >= 360.0f) {
            flag = 0;
            f -= 360.0f;
        }
        if (done == 0 && count != 0) {
            if (f >= 90.0f && f < 180.0f) {
                done = 1;
            }
        }
        if (done != 0) {
            alpha -= 21;
            if (alpha <= 0) {
                alpha = 0;
            }
        }
        HuSprAlphaSet(grp, 0, alpha);
        if (count >= 2) {
            break;
        }
        HuPrcVSleep();
        f += step;
    }
    HuSprScaleSet(grp, 0, 1.0f, 0.0f);
    HuSprGrpKill(grp);
    HuSprKill(base);
    proc->user_data = (void *)1;

    i = 0;
    while (TRUE) {
        switch (mb1ev_ActionSprId[i]) {
            case 0:
                for (j = 0; j < 6; j++) {
                    HuSprAttrSet(spr[2][i], j, 0x8000);
                }
                break;
            case 1:
                for (j = 0; j < 6; j++) {
                    HuSprAttrReset(spr[2][i], j, 0x8000);
                }
                for (j = 0; j < 4; j++) {
                    HuSprAttrSet(spr[2][i], j + 2, 0x8000);
                }
                HuSprAttrReset(spr[2][i], 2, 0x8000);
                break;
            case 2:
                for (j = 0; j < 6; j++) {
                    HuSprAttrReset(spr[2][i], j, 0x8000);
                }
                for (j = 0; j < 4; j++) {
                    HuSprAttrSet(spr[2][i], j + 2, 0x8000);
                }
                HuSprAttrReset(spr[2][i], 3, 0x8000);
                break;
            case 3:
                for (j = 0; j < 6; j++) {
                    HuSprAttrReset(spr[2][i], j, 0x8000);
                }
                for (j = 0; j < 4; j++) {
                    HuSprAttrSet(spr[2][i], j + 2, 0x8000);
                }
                HuSprAttrReset(spr[2][i], 4, 0x8000);
                break;
            case 4:
                for (j = 0; j < 6; j++) {
                    HuSprAttrReset(spr[2][i], j, 0x8000);
                }
                for (j = 0; j < 4; j++) {
                    HuSprAttrSet(spr[2][i], j + 2, 0x8000);
                }
                HuSprAttrReset(spr[2][i], 5, 0x8000);
                break;
            default:
                goto end;
        }
        i++;
        if (i >= 4) {
            i = 0;
            HuPrcVSleep();
        }
    }
end:
    MBHelpWinKill(help);
    HuSprKill(num);
    for (i = 0; i < 4; i++) {
        HuSprKill(spr[0][i]);
        HuSprKill(spr[1][i]);
        HuSprGrpKill(spr[2][i]);
    }
    omDelPrcObj(NULL);
}

// Loads the hidden puff model that each puff is copied from.
void MB1Ev_SnowmanPuffModelCreate() {
    Object *model;

    model = MBModelCreate(0x36, 0);
    mb1ev_SnowmanPuffModel = model;
    MBModelDispOff(model);
}

// Process: plays one copy of the puff model at an object's position.
void MB1Ev_SnowmanPuffProc(void) {
    SnowmanPuffWork *work;
    Object *obj;
    Object *src;

    // TODO: matching hack
    if (work) {
        work = HuPrcCurrentGet()->user_data;
        src = work->target;
        obj = MBModelLinkCreate(mb1ev_SnowmanPuffModel);
        MBMotionSet(obj, -1, work->motionAttr);
        HuVecCopy3F(&obj->coords, &src->coords);
    } else {
        work = HuPrcCurrentGet()->user_data;
        src = work->target;
        obj = MBModelLinkCreate(mb1ev_SnowmanPuffModel);
        MBMotionSet(obj, -1, work->motionAttr);
        HuVecCopy3F(&obj->coords, &src->coords);
    }

    while ((MBMotionCheck(obj) == 0) && (work->stopF == 0)) {
        HuPrcVSleep();
    }

    MBModelKill(obj);
    omDelPrcObj(NULL);
}

// Starts a puff at the position of `target`. `motionAttr` is the motion setting.
Process *MB1Ev_SnowmanPuffCreate(Object *model, Object *target, s32 motionAttr) {
    Process *process;
    SnowmanPuffWork *work;

    process = omAddPrcObj(MB1Ev_SnowmanPuffProc, 0x4800U, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, sizeof(SnowmanPuffWork));
    process->user_data = work;
    work->model = model;
    work->target = target;
    work->motionAttr = motionAttr;
    work->stopF = 0;
    return process;
}

// Removes the puff model.
void MB1Ev_SnowmanPuffModelKill() {
    MBModelKill(mb1ev_SnowmanPuffModel);
}

// Run the rolling snowball over the players on its path.
void MB1Ev_SnowmanStart(void) {
    Vec pos;
    Vec dir;
    s32 orderX[4];
    s32 orderZ[4];
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player;
    SpaceData *space;
    SpaceData *prevSpace;
    Process *proc;
    Object *obj;
    s16 *list;
    s32 path;
    s16 count;
    s16 num;
    s16 sfx;
    f32 x;
    f32 z;
    s32 tmp;
    s32 countOrMasu; // players on the start space, later a second space to check
    s32 order;
    s32 i;
    s32 j; // also holds the space the snowman starts from

    MBPlayerGet(-1);
    mbItemBtnF = 0;
    D_800A12D8_main = 1;
    path = (rand8() & 1) ? 2 : 0;
    count = MB1Ev_SnowmanPathGet(path);
    if (count != 0) {
        MB1Ev_SnowmanSpeedSet(-1);
    } else {
        MB1Ev_SnowmanSpeedSet(3);
    }
    MB1Ev_SnowmanPuffModelCreate();
    MBStatusHideAll();
    MBDiceNumberKill(system->current_player_index);
    MBPlayerMotionSet(-1, -1, 2);
    WipeCreateOut(4, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    HuVecCopy3F(&pos, &MBMasuGet(0x8F)->coords);
    MBCameraFocusModeSet(4);
    MBCameraFocusVecSet(&pos);
    MBCameraZoomSet(1.0f);
    if (MB1Ev_SnowmanPathPairGet(path) != 0) {
        MBMasuDispOff();
    }
    space = MBMasuGet(mb1ev_SnowmanMasuTbl1[path]);
    j = mb1ev_SnowmanMasuTbl1[path];
    for (i = 0, countOrMasu = 0; i < 4; i++) {
        countOrMasu += MBMasuLinkMasuIdGet(MBPlayerGet(i)->clink, MBPlayerGet(i)->cidx) == j;
    }
    count += countOrMasu;
    countOrMasu = 15;
    if (path == 0) {
        countOrMasu = 32;
    }
    for (i = 0, num = 0; i < 4; i++) {
        player = MBPlayerGet(i);
        if (MBMasuLinkMasuIdGet(player->clink, player->cidx) == j) {
            switch (count) {
                case 2:
                    x = mb1ev_SnowmanOfsTbl1[num][0];
                    z = mb1ev_SnowmanOfsTbl1[num][1];
                    break;
                case 3:
                    x = mb1ev_SnowmanOfsTbl2[num][0];
                    z = mb1ev_SnowmanOfsTbl2[num][1];
                    break;
                case 4:
                    x = mb1ev_SnowmanOfsTbl3[num][0];
                    z = mb1ev_SnowmanOfsTbl3[num][1];
                    break;
                default:
                    z = x = 0.0f;
                    break;
            }
            player->player_obj->coords.x = x + space->coords.x;
            player->player_obj->coords.z = z + space->coords.z + 35.0f;
            num++;
        } else if (MBMasuLinkMasuIdGet(player->clink, player->cidx) == countOrMasu) {
            player->player_obj->coords.z += 15.0f;
        }
    }
    WipeCreateIn(4, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    if (MB1Ev_SnowmanPathPairGet(path) == 0) {
        MBDlgResultWinExec(0x200);
        WipeCreateOut(4, 16);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        HuPrcSleep(5);
        MBCameraFocusModeSet(1);
        MBCameraZoomSet(1.3f);
        MBMasuDispOn();
        WipeCreateIn(4, 16);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
    } else {
        MB1Ev_SnowmanModelBShow();
        HuPrcSleep(20);
        mb1ev_SnowmanActiveF = 1;
        HuPrcSleep(38);
        WipeCreateOut(4, 16);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        HuPrcSleep(5);
        MB1Ev_SnowmanModelAShow();
        HuVecCopy3F(&pos, &MBMasuGet(mb1ev_SnowmanMasuTbl3[path])->coords);
        MBCameraFocusModeSet(4);
        MBCameraFocusVecSet(&pos);
        WipeCreateIn(4, 16);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        MB1Ev_SnowmanPathGet(path);
        mb1ev_SnowmanProc = omAddPrcObj(MB1Ev_ActionTimeSpr, 0x4800, 0, 0);
        mb1ev_SnowmanModel = obj = MBModelLinkCreate(mb1ev_SnowmanObj);
        Hu3DMotionAttrChange(obj->omObj1->model[0], 1, 1);
        HuVecCopy3F(&obj->coords, &MBMasuGet(*mb1ev_SnowmanPathTbl[path])->coords);
        MBVecDirGet(&obj->coords, &MBMasuGet(mb1ev_SnowmanMasuTbl2[path])->coords, &obj->rot);
        obj->velocity.x = 100.0f;
        MBModelJumpSet(obj, 0.0f, -1.0f);
        MBModelJumpWait(obj);
        MB1Ev_SnowmanPuffCreate(NULL, mb1ev_SnowmanModel, 0);
        x = 8.0f;
        while (mb1ev_SnowmanProc->user_data == NULL) {
            for (i = 0; i < 4; i++) {
                if (mb1ev_ActionSprId[i] != 0) {
                    MBPlayerVibrate(i, 4);
                }
            }
            HuAudFXPlay(0x186);
            MBModelJumpSet(obj, x, -1.0f);
            MBModelJumpWait(obj);
            x -= 1.0f;
            if (x <= 0.0f) {
                x = 3.0f;
            }
        }
        list = mb1ev_SnowmanPathTbl[path];
        for (i = 0; i < 4; i++) {
            orderX[i] = i;
        }
        for (i = 0; i < 3; i++) {
            for (j = i + 1; j < 4; j++) {
                tmp = 0;
                if (path != 0) {
                    if (MBPlayerGet(orderX[i])->player_obj->coords.x < MBPlayerGet(orderX[j])->player_obj->coords.x) {
                        tmp = 1;
                    }
                } else {
                    if (MBPlayerGet(orderX[i])->player_obj->coords.x > MBPlayerGet(orderX[j])->player_obj->coords.x) {
                        tmp = 1;
                    }
                }
                if (tmp != 0) {
                    tmp = orderX[i];
                    orderX[i] = orderX[j];
                    orderX[j] = tmp;
                }
            }
        }
        order = 0;
        do {
            for (i = 0; i < 4; i++) {
                GW_PLAYER *mover = MBPlayerGet(orderX[i]);
                if (*list == MBMasuLinkMasuIdGet(mover->clink, mover->cidx)) {
                    SnowmanRollWork *work;

                    proc = omAddPrcObj(MB1Ev_SnowmanRoll, 0x4800, 0, 0x40);
                    work = HuMemMemoryAlloc(proc->heap, sizeof(SnowmanRollWork));
                    proc->user_data = work;
                    work->playerNo = orderX[i];
                    work->num = num;
                    work->order = order;
                    work->path = path;
                    work->count = count;
                    order++;
                }
            }
            list++;
        } while (*list != -1);
        MBBackDecodeSlow();
        sfx = HuAudFXPlay(0x185);
        MBMotionSet(obj, -1, 2);
        proc = MB1Ev_SnowmanMoveCreate(&obj->coords, &MBMasuGet(mb1ev_SnowmanMasuTbl2[path])->coords, &obj->coords, 0.0f);
        space = MBMasuGet(mb1ev_SnowmanMasuTbl3[path]);
        HuPrcChildLink(HuPrcCurrentGet(), MB1Ev_SnowmanMoveCreate(&pos, &space->coords, &pos, 0.0f));
        HuPrcChildWait();
        MB1Ev_SnowmanMoveCreate(&pos, &MBMasuGet(mb1ev_SnowmanMasuTbl3[path + 1])->coords, &pos, 0.0f);
        HuPrcChildLink(HuPrcCurrentGet(), proc);
        HuPrcChildWait();
        HuAudFXStop(sfx);
        path++;
        MBVecDirGet(&obj->coords, &MBMasuGet(mb1ev_SnowmanMasuTbl2[path])->coords, &obj->rot);
        Hu3DMotionAttrChange(obj->omObj1->model[0], 1, 1);
        HuAudFXPlay(0x186);
        MBModelJumpSet(obj, 5.0f, -0.2f);
        MBModelJumpWait(obj);
        count = MB1Ev_SnowmanPathGet(path);
        MB1Ev_SnowmanPuffCreate(NULL, mb1ev_SnowmanModel, 0);
        for (i = 0; i < 4; i++) {
            if (mb1ev_ActionSprId[i] != 0) {
                MBPlayerVibrate(i, 4);
            }
        }
        MBMotionSet(obj, -1, 2);
        HuAudFXPlay(0x186);
        MBModelJumpSet(obj, 4.0f, -0.5f);
        MBModelJumpWait(obj);
        for (i = 0; i < 4; i++) {
            if (mb1ev_ActionSprId[i] != 0) {
                MBPlayerVibrate(i, 4);
            }
        }
        HuAudFXPlay(0x186);
        MBModelJumpSet(obj, 2.0f, -0.5f);
        MBModelJumpWait(obj);
        for (i = 0; i < 4; i++) {
            if (mb1ev_ActionSprId[i] != 0) {
                MBPlayerVibrate(i, 4);
            }
        }
        if (MB1Ev_SnowmanPathGet(path) == 0) {
            mb1ev_ActionSprId[0] = -1;
            sfx = HuAudFXPlay(0x185);
        } else {
            MB1Ev_SnowmanSpeedSet(-1);
            space = MBMasuGet(mb1ev_SnowmanMasuTbl1[path]);
            j = mb1ev_SnowmanMasuTbl1[path];
            for (i = 0, countOrMasu = 0; i < 4; i++) {
                countOrMasu += MBMasuLinkMasuIdGet(MBPlayerGet(i)->clink, MBPlayerGet(i)->cidx) == j;
            }
            num = 0;
            count += countOrMasu;
            for (i = 0; i < 4; i++) {
                player = MBPlayerGet(i);
                if (MBMasuLinkMasuIdGet(player->clink, player->cidx) == j) {
                    switch (count) {
                        case 2:
                            x = mb1ev_SnowmanOfsTbl1[num][0];
                            z = mb1ev_SnowmanOfsTbl1[num][1];
                            break;
                        case 3:
                            x = mb1ev_SnowmanOfsTbl2[num][0];
                            z = mb1ev_SnowmanOfsTbl2[num][1];
                            break;
                        case 4:
                            x = mb1ev_SnowmanOfsTbl3[num][0];
                            z = mb1ev_SnowmanOfsTbl3[num][1];
                            break;
                        default:
                            z = x = 0.0f;
                            break;
                    }
                    player->player_obj->coords.x = x + space->coords.x;
                    player->player_obj->coords.z = z + space->coords.z;
                    if (path == 1) {
                        f32 ofs = 20.0f;

                        player->player_obj->coords.x -= ofs;
                    }
                    num++;
                }
            }
            list = mb1ev_SnowmanPathTbl[path];
            for (i = 0; i < 4; i++) {
                orderZ[i] = i;
            }
            for (i = 0; i < 3; i++) {
                for (j = i + 1; j < 4; j++) {
                    if (MBPlayerGet(orderZ[i])->player_obj->coords.z > MBPlayerGet(orderZ[j])->player_obj->coords.z) {
                        s32 swap = orderZ[i];
                        orderZ[i] = orderZ[j];
                        orderZ[j] = swap;
                    }
                }
            }
            order = 0;
            do {
                for (i = 0; i < 4; i++) {
                    GW_PLAYER *mover = MBPlayerGet(orderZ[i]);
                    if (*list == MBMasuLinkMasuIdGet(mover->clink, mover->cidx)) {
                        SnowmanRollWork *work;

                        proc = omAddPrcObj(MB1Ev_SnowmanRoll, 0x4800, 0, 0x40);
                        work = HuMemMemoryAlloc(proc->heap, sizeof(SnowmanRollWork));
                        proc->user_data = work;
                        work->playerNo = orderZ[i];
                        work->num = num;
                        work->order = order;
                        work->path = path;
                        work->count = count;
                        order++;
                    }
                }
                list++;
            } while (*list != -1);
            sfx = HuAudFXPlay(0x185);
            space = MBMasuGet(mb1ev_SnowmanMasuTbl2[path]);
            HuPrcChildLink(HuPrcCurrentGet(), MB1Ev_SnowmanMoveCreate(&obj->coords, &space->coords, &obj->coords, 0.0f));
            MB1Ev_SnowmanMoveCreate(&pos, &MBMasuGet(mb1ev_SnowmanMasuTbl2[path])->coords, &pos, 0.0f);
            HuPrcChildWait();
            mb1ev_ActionSprId[0] = -1;
        }
        WipeCreateOut(4, 16);
        space = MBMasuGet(mb1ev_SnowmanMasuTbl2[path]);
        prevSpace = MBMasuGet(mb1ev_SnowmanMasuTbl2[path - 1]);
        while (WipeStatGet() != 0) {
            MBVecDirGet(&prevSpace->coords, &space->coords, &dir);
            x = atan2df(dir.x, -dir.z);
            obj->coords.x += sindf(x) * mb1ev_SnowmanTopSpeed;
            obj->coords.z -= cosdf(x) * mb1ev_SnowmanTopSpeed;
            HuPrcVSleep();
        }
        HuPrcSleep(5);
        HuAudFXStop(sfx);
        for (i = 0; i < 4; i++) {
            MBPlayerPosFixSet(i, 1);
        }
        MBCameraFocusModeSet(1);
        MBModelKill(obj);
        mb1ev_SnowmanActiveF = 0;
        MBMasuDispOn();
        MBBackDecodeFast();
        WipeCreateIn(4, 16);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
    }
    MB1Ev_SnowmanPuffModelKill();
    MBStatusShowAll();
    D_800A12D8_main = 0;
    mbItemBtnF = 1;
    omDelPrcObj(NULL);
}

// Snowball event: the current player starts the snowball.
void MB1Ev_Snowman(void) {
    Process *proc;
    Process *objProc;
    s32 sel;
    GW_SYSTEM *system = &GwSystem;

    MBDiceNumberKill(system->current_player_index);
    MBPlayerMotionSet(-1, -1, 2);
    MBPlayerTurnMasu(-1, 8, 0x80);
    proc = HuPrcCurrentGet();
    HuPrcChildLink(proc, MBCameraZoomMotStart(1.6f));
    HuPrcChildWait();
    MB1Ev_SnowmanModelBShow();
    HuPrcSleep(10);
    if (GwPlayer[system->current_player_index].coin < 5) {
        MBDlgWinExec(0x37, 0x204);
        MB1Ev_SnowmanModelAShow();
    } else {
    choiceLoop:
        MBDlgWinInsertCreate(0x37, 0x201, 0, 0, 0, 0, 0);
        sel = MB1Ev_YesNoChoiceGet(&mb1ev_SnowmanComTree, 0);
        MBDlgWinClose();
        MBDlgWinKill();
        switch (sel) {
            case 0:
                MBCoinChangeCreate(system->current_player_index, -5);
                MBCoinTakeCreate(system->current_player_index, -5);
                HuPrcSleep(0x1E);
                MBDlgWinExec(0x37, 0x202);
                objProc = omAddPrcObj(MB1Ev_SnowmanStart, 0x4800, 0, 0);
                HuPrcChildLink(HuPrcCurrentGet(), objProc);
                HuPrcChildWait();
                break;
            case 1:
                MBDlgWinExec(0x37, 0x203);
                MB1Ev_SnowmanModelAShow();
                break;
            default:
                MB1_MapScroll();
                goto choiceLoop;
        }
    }
    MBDiceNumberDisp(system->current_player_index);
    objProc = HuPrcCurrentGet();
    HuPrcChildLink(objProc, MBCameraZoomMotStart(1.3f));
    HuPrcChildWait();
    omDelPrcObj(NULL);
}

// Process: after a delay, grows an effect model on one space.
void MB1Ev_LakeSplashProc(void) {
    SpaceData *space;
    f32 scale;
    s32 model;
    s32 idx;
    s32 i;

    idx = (s32)HuPrcCurrentGet()->user_data;

    HuPrcSleep(mb1ev_LakeSplashTbl[idx][1]);
    model = ModelRead(0x130165, 0x689);
    Hu3DModelObjAllAttrChange(model, 0x20000, 0x20000);
    Hu3DModelRemakeStatic(model);
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelDynamicFree(model);
    Hu3DModelScaleSet(model, MBBackMdlScaleGet(), MBBackMdlScaleGet(), MBBackMdlScaleGet());
    Hu3DModelCameraSet(model, 1);

    space = MBMasuGet(mb1ev_LakeSplashTbl[idx][0]);
    Hu3DModelScaleSet(model, MBBackMdlScaleGet(), MBBackMdlScaleGet(), MBBackMdlScaleGet());
    Hu3DModelPosSet(model, space->coords.x, space->coords.y, space->coords.z);

    for (i = 0, scale = 0.1f; i < 0x1E; i++) {
        scale += 0.03f;
        Hu3DModelExplodeSet(model, scale, scale * 10.0f, 1);
        HuPrcVSleep();
    }

    Hu3DModelKill(model);
    omDelPrcObj(NULL);
}

// Frames a player waits before moving, by the space they are on.
s32 MB1Ev_LakeDelayGet(s32 masuId) {
    s32 delay = 1;

    switch (masuId) {
        case 0x46:
        case 0x47:
        case 0x57:
        case 0x5A:
            delay = 1;
            break;
        case 0x3A:
        case 0x3B:
        case 0x3C:
        case 0x54:
        case 0x55:
        case 0x56:
            delay = 0x14;
            break;
        case 0x3D:
        case 0x3E:
            delay = 0x28;
            break;
    }
    return delay;
}

// Process: brings one player to space 0x78.
void MB1Ev_LakeJumpPlayer(void) {
    Vec dest;
    GW_PLAYER *player;
    Object *obj;
    Vec *coords;
    s32 other;
    s32 playerNo;
    s32 side;
    GW_SYSTEM *system = &GwSystem;

    playerNo = (s32)HuPrcCurrentGet()->user_data;
    player = MBPlayerGet(playerNo);
    obj = player->player_obj;

    HuPrcSleep(MB1Ev_LakeDelayGet(
        MBMasuLinkMasuIdGet(player->clink, player->cidx)));
    MBPlayerTurnMasu(playerNo, 8, 0x8E);
    HuPrcSleep(8);
    MBModelJumpSet(obj, 5.0f, -1.0f);
    HuPrcSleep(0xA);
    MBPlayerTurnMasu(playerNo, 1, 0x78);
    MBPlayerMotionLoad(playerNo, 5, 0x1A);
    MBMotionSet(obj, 1, 2);

    if (playerNo == GwSystem.current_player_index) {
        player = MBPlayerGet(GwSystem.boardData.halfWordBytes[0]);
    } else {
        player = MBPlayerGet(-1);
    }

    if (obj->coords.x < player->player_obj->coords.x) {
        side = 0;
    } else {
        side = 1;
    }

    CharFXPlayPlayer(0x286, playerNo);
    HuVecCopy3F(&dest, &MBMasuGet(0x78)->coords);
    dest.x += mb1ev_LakeLandOfs[side][0];
    dest.z += mb1ev_LakeLandOfs[side][1];
    HuPrcChildLink(HuPrcCurrentGet(),
                   MBPosStepCreate(&obj->coords, &dest, &obj->coords, 2.0f));
    HuPrcChildWait();
    omDelPrcObj(NULL);
}

// The ice shakes and breaks, and both players end up at the start of link 0x10.
void MB1Ev_LakeIceBreak(void) {
    Vec pos;
    f32 screenPos[2];
    Vec offset;
    GW_PLAYER *player;
    GW_PLAYER *other;
    Object *playerObj;
    Object *otherObj;
    Process *proc;
    SpaceData *space;
    s32 sprId;
    s32 motId;
    f32 angle;
    s32 i;
    u32 j;
    u16 *motPtr;
    f32 tempFloat;

    playerObj = MBPlayerGet(CUR_PLAYER)->player_obj;
    otherObj = MBPlayerGet(GwSystem.boardData.halfWordBytes[0])->player_obj;

    MBStatusHideAll();
    MBMasuDispOff();
    D_800A12D8_main = 1;

    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.0f));
    HuPrcChildWait();

    space = MBMasuGet(0x7D);
    HuVecCopy3F(&pos, &playerObj->coords);
    MBCameraFocusModeSet(4);
    MBCameraFocusVecSet(&pos);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&pos, &space->coords, &pos, 5));
    HuPrcChildWait();
    HuPrcSleep(0xF);

    MBPlayerVibrate(-1, 4);
    MBPlayerVibrate(GwSystem.boardData.halfWordBytes[0], 4);
    HuAudFXPlay(0x183);

    tempFloat = pos.z;

    for (angle = 0.0f; angle < 2700.0f; angle += 90.0f) {
        HuVecCopyXYZ(&pos, pos.x, pos.y, tempFloat + (sindf(angle) * 3.0f));
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&pos, pos.x, pos.y, pos.z);

    MBPlayerVibrate(-1, 2);
    MBPlayerVibrate(GwSystem.boardData.halfWordBytes[0], 2);
    HuAudFXPlay(0x184);

    HuVecCopyXYZ(&offset, 0.0f, 0.0f, -12.0f);
    MBCamera3Dto2D(&offset, &screenPos[0]);
    sprId = MB1Ev_CrackSprCreate(screenPos[0], screenPos[1]);

    proc = (void *)0;
    omAddPrcObj(MB1Ev_LakeSplashProc, 0x4800, 0, 0)->user_data = (void *)proc;
    proc = (void *)1;
    omAddPrcObj(MB1Ev_LakeSplashProc, 0x4800, 0, 0)->user_data = (void *)proc;
    proc = (void *)2;
    omAddPrcObj(MB1Ev_LakeSplashProc, 0x4800, 0, 0)->user_data = (void *)proc;
    proc = (void *)3;
    omAddPrcObj(MB1Ev_LakeSplashProc, 0x4800, 0, 0)->user_data = (void *)proc;

    proc = omAddPrcObj(MB1Ev_LakeJumpPlayer, 0x4800, 0, 0);
    proc->user_data = (void *)(s32)GwSystem.current_player_index;
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    proc = omAddPrcObj(MB1Ev_LakeJumpPlayer, 0x4800, 0, 0);
    proc->user_data = (void *)(s32)GwSystem.boardData.halfWordBytes[0];
    HuPrcChildLink(HuPrcCurrentGet(), proc);

    HuPrcSleep(0x32);
    HuPrcSleep(0xA);
    WipeCreateOut(0xB, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    // TODO: matching hack. The if and else have the same code, so the if statement is pointless
    if (angle) {
        HuPrcChildWait();
        player = MBPlayerGet(CUR_PLAYER);
        other = MBPlayerGet(GwSystem.boardData.halfWordBytes[0]);
    } else {
        HuPrcChildWait();
        player = MBPlayerGet(CUR_PLAYER);
        other = MBPlayerGet(GwSystem.boardData.halfWordBytes[0]);
    }
    player->clink = other->clink = 0x10;
    player->cidx = other->cidx = 0;
    player->nlink = other->nlink = 0x10;
    player->nidx = other->nidx = 1;
    player->blink = other->blink = 0x10;
    player->bidx = other->bidx = 1;
    player->rev &= ~FLAG_REV;
    other->rev &= ~FLAG_REV;
    HuVecCopyXYZ(&playerObj->rot, 0.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&otherObj->rot, 0.0f, 0.0f, 0.0f);

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        MBPlayerPosFixSet(i, 1);
    }
    HuPrcVSleep();

    // TODO: this is all kinds of a mess, what was this originally?
    MOTION_ID_GET(6, motPtr, j);

    MBPlayerMotionLoad(GwSystem.current_player_index, 5, motId);
    MBPlayerMotionLoad(GwSystem.boardData.halfWordBytes[0], 5, motId);
    MBPlayerMotionShiftSet(-1, -1, 0, 5, 2);
    MBMotionShiftSet(otherObj, -1, 0, 5, 2);

    MBCameraFocusModeSet(1);
    MBCameraZoomSet(1.3f);
    MBStatusShowAll();
    MB1Ev_CrackSprKill(sprId);
    WipeCreateIn(0xB, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    HuPrcSleep(0xA);
    MBDlgResultWinExec(0x101);
    GWBoardFlagSet(0x12);
    HuPrcSleep(0x14);
    D_800A12D8_main = 0;
    omDelPrcObj(NULL);
}

// Process for the frozen lake: if another player is already on it, the ice breaks under both.
// Otherwise only a message is shown.
void MB1Ev_Lake(void) {
    GW_PLAYER *player;
    s16 *masu;
    s32 i;

    masu = mb1ev_LakeMasuTbl;

    while (*masu != -1) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            if (i != GwSystem.current_player_index) {
                player = MBPlayerGet(i);
                if (MBMasuLinkMasuIdGet(player->clink, player->cidx) == *masu) {
                    goto exit;
                }
            }
        }
        masu++;
    }

exit:
    if (*masu != -1) {
        GwSystem.boardData.halfWordBytes[0] = i;
        HuPrcChildLink(HuPrcCurrentGet(),
                       omAddPrcObj(MB1Ev_LakeIceBreak, 0x4800, 0, 0));
        HuPrcChildWait();
    } else {
        MBDlgResultWinExec(0x100);
    }

    omDelPrcObj(NULL);
}

// entrypoint 4
void MB1Ev_OpStarMapView() {
    Hu3DCamInit(2);
    CameraScissorSet(1, &mb1_OpCameraScissor);
    MB1_ObjectSetup();
    MBStart(2);
    omAddPrcObj(MB1Ev_StarMapView, 0x1005, 0x1000, 0);
}

// Computer player: picks the best ranked rival to poison.
s32 MB1_ComNKinokoTargetGet(void) {
    s32 best;
    s32 bestRank;
    s32 i;

    for (i = 0, bestRank = 99, best = MBPlayerTurnGet(); i < 4; i++) {
        if (i != MBPlayerTurnGet()) {
            MBComTargetPlayerSet(i);
            if ((MBComTreeExec(&mb1_ComNKinokoSelfTree) == 0) &&
                (BoardPlayerRankCalc(i) < bestRank)) {
                bestRank = BoardPlayerRankCalc(i);
                best = i;
            }
        }
    }
    return best;
}

// Computer player: picks a rival (or itself) for the Reverse Mushroom.
s32 MB1_ComRKinokoTargetGet(void) {
    s32 best;
    s32 bestRank;
    s32 i;

    best = MBPlayerTurnGet();
    if (MBComTreeExec(&mb1_ComRKinokoSelfTree) != 0) {
        for (i = 0, bestRank = 99; i < 4; i++) {
            if (i != MBPlayerTurnGet()) {
                MBComTargetPlayerSet(i);
                if ((MBComTreeExec(&mb1_ComRKinokoTargetTree) == 0) &&
                    (BoardPlayerRankCalc(i) < bestRank)) {
                    bestRank = BoardPlayerRankCalc(i);
                    best = i;
                }
            }
        }
    }
    return best;
}

// Computer player: returns 1 if it holds at least as many items as there are turns left.
s32 MB1_ComItemUseUrgent() {
    s32 turnsLeft;
    s32 itemCount;
    GW_SYSTEM *loc;
    loc = &GwSystem;

    turnsLeft = loc->total_turns - loc->current_turn + 1;

    itemCount = MBItemFindEmpty(-1);
    if (itemCount == -1) {
        itemCount = 3;
    }

    return (itemCount < turnsLeft) ? 0 : 1;
}

// Returns 0, by chance, if a rival holds a Plunder Chest or Barter Box, otherwise 1.
s32 MB1_ComThiefItemCheck(s32 basePct, s32 levelPct) {
    s32 ret;
    s32 i;
    s32 j;

    ret = 1;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i != GwSystem.current_player_index) {
            for (j = 0; j < ARRAY_COUNT(GwPlayer->itemNo); j++) {
                if ((GwPlayer[i].itemNo[j] == ITEM_PLUNDER_CHEST) ||
                    (GwPlayer[i].itemNo[j] == ITEM_BARTER_BOX)) {
                    break;
                }
            }
            if (j < 3) {
                break;
            }
        }
    }

    if ((i < MB_MAX_PLAYERS) && MBRandCheck100(basePct + (levelPct * GwPlayer[i].cpu_difficulty)) != 0) {
        ret = 0;
    }

    return ret;
}

// Computer player: returns the item slot to use, or -1.
s32 MB1_ComItemDecide(void) {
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
                if (MB1_ComItemUseUrgent() != 0) {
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
                if (MBRandCheck100(70) != 0 && MB1_ComItemUseUrgent() == 0) {
                    continue;
                }
                break;
            case ITEM_GOLDEN_MUSHROOM:
                if (MB1_ComItemUseUrgent() != 0) {
                    break;
                }
                if (MBComTreeExec(mb1_ComGoldKinokoTree) != 0) {
                    continue;
                }
                break;
            case ITEM_BOWSER_SUIT:
                if (MB1_ComItemUseUrgent() != 0) {
                    break;
                }
                if (MBComTreeExec(mb1_ComKSuitTree) != 0) {
                    continue;
                }
                break;
            case ITEM_WARP_BLOCK:
                if (MBComTreeExec(mb1_ComWarpBlockTree) != 0) {
                    continue;
                }
                break;
            case ITEM_POISON_MUSHROOM:
                if (MBComTreeExec(mb1_ComNKinokoTree) == 0) {
                    s32 target = MB1_ComNKinokoTargetGet();

                    mb1_ComNKinokoTarget = target;
                    if ((GwSystem.slow_dice_flags >> target) & 1) {
                        continue;
                    }
                    break;
                }
                continue;
            case ITEM_REVERSE_MUSHROOM:
                if (MBComTreeExec(mb1_ComRKinokoTree) == 0) {
                    s32 target = MB1_ComRKinokoTargetGet();

                    mb1_ComRKinokoTarget = target;
                    if (GwPlayer[target].rev & 0x80) {
                        continue;
                    }
                    break;
                }
                continue;
            case ITEM_PLUNDER_CHEST:
                for (i = 0, best = 0, mb1_ComPlunderTarget = -1; i < 4; i++) {
                    if (i != curPlayer) {
                        for (j = 0; j < 3; j++) {
                            s8 it = GwPlayer[i].itemNo[j];

                            if (it != -1) {
                                if (best < D_80100FA8_shared_board[it]) {
                                    best = D_80100FA8_shared_board[it];
                                    mb1_ComPlunderTarget = i;
                                }
                            }
                        }
                    }
                }
                if (mb1_ComPlunderTarget == -1) {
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
                for (i = 0, mb1_ComBarterTarget = -1; i < 4; i++) {
                    if (i != curPlayer) {
                        count = 0;
                        for (j = 0; j < 3; j++) {
                            s8 it = GwPlayer[i].itemNo[j];

                            if (it != -1) {
                                count += D_80100FA8_shared_board[it];
                            }
                        }
                        if (best < count) {
                            mb1_ComBarterTarget = i;
                            best = count;
                        }
                    }
                }
                if (mb1_ComBarterTarget == -1) {
                    continue;
                }
                break;
            case ITEM_BOO_BELL:
                if (MB1_ComThiefItemCheck(0x32, 0xA) == 0) {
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
                if (MB1_ComThiefItemCheck(0x3C, 0xA) == 0) {
                    break;
                }
                if (GwPlayer[curPlayer].coin < 20) {
                    continue;
                }
                if (MBComTreeExec(mb1_ComMagicLampTree) != 0) {
                    continue;
                }
                break;
            case ITEM_DUEL_GLOVE:
                if (GwPlayer[curPlayer].coin < 10 && MB1_ComItemUseUrgent() == 0) {
                    continue;
                }
                break;
            case ITEM_LUCKY_LAMP:
                if (MBComTreeExec(mb1_ComLuckyLampTree) != 0) {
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

// Computer player: picks which shop item to buy.
s32 MB1_ComShopBuyDecide(void) {
    s32 shopperOkF;
    GW_PLAYER *player;
    s32 keyIdx;
    s32 pick;
    s32 index;
    s32 item;
    u8 nextItem;
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    player = MBPlayerGet(CUR_PLAYER);
    shopperOkF = 1;

    for (i = 0; i < 16; i++) {
        item = mb1_ComShopItemPrefTbl[player->chr][i];
        pick = MB1Ev_ShopItemIndexGet(item);
        if (pick != -1 && D_80100F94_shared_board[item] + 20 <= GwPlayer[system->current_player_index].coin &&
            MBRandCheck100(mb1_ComShopItemChanceTbl[player->chr][i])) {
            break;
        }
    }
    if (i == 16) {
        pick = -1;
    }

    if (pick != -1) {
        if ((MB1Ev_ShopItemIndexGet(0xE) != pick) &&
            ((MB1Ev_ShopItemIndexGet(0xB) != pick) ||
             ((D_80100F94_shared_board[0xB] + 50) > (GwPlayer[system->current_player_index].coin)) != 0)) {
            if ((MB1Ev_ShopItemIndexGet(4) == pick) &&
                (MBItemFind(system->current_player_index, 4) != -1)) {
                pick = -1;
                shopperOkF = 0;
            }
        } else {
            return pick + 1;
        }
    }
    if ((MBComTreeExec(mb1_ComShopSkeletonKeyTree[mb1ev_ShopSide]) == 0) && GwPlayer[system->current_player_index].coin >= D_80100F94_shared_board[1]) {
        keyIdx = MB1Ev_ShopItemIndexGet(1);
        if (keyIdx != -1) {
            return keyIdx + 1;
        }
    }
    if (pick == -1) {
        i = MBComTreeExec(mb1_ComShopFallbackTree[mb1ev_ShopSide]);
        if (i == 0) {
            do {
                nextItem = mb1_ComShopItemPrefTbl[player->chr][i];
                // this line below has to be written very specific
                if ((nextItem == 4 && shopperOkF == 0) == 0) {
                    index = MB1Ev_ShopItemIndexGet(nextItem);
                    if ((index != -1) && !(D_80100F94_shared_board[nextItem] > (GwPlayer[system->current_player_index].coin))) {
                        if ((MBRandCheck100(mb1_ComShopItemChanceTbl[player->chr][i]))) {
                            return index + 1;
                        }
                    }
                }
            } while (++i < 16);
        }

        index = MB1Ev_ShopItemIndexGet(0);
        if (index == -1) {
            mb1_ComShopLeaveF = 1;
            return MB1Ev_ShopItemCountGet() + 2;
        }
        return index + 1;
    }
    return pick + 1;
}

// Computer player: answers the shop question.
s32 MB1_ComShopEnterCalc(void) {
    if (mb1_ComShopLeaveF != 0) {
        mb1_ComShopLeaveF = 0;
        return 2;
    }
    return MBComTreeExec(mb1_ComShopEnterTree[mb1ev_ShopSide]) + 1;
}
