#include "common.h"
#include "game/board.h"
#include "duel10.h"

typedef struct DuelItemWindow {
    /* 0x00 */ char unk00[0xA];
    /* 0x0A */ s16 group;
    /* 0x0C */ s16 *sprites;
} DuelItemWindow;
DuelItemWindow *MBDSprSetCreate(s16, s16);
typedef struct DuelSprPos3 {
    struct {
        s16 x;
        s16 y;
    } p[3];
} DuelSprPos3;
typedef struct DuelFile6 {
    s32 f[6];
} DuelFile6;
typedef struct DuelSfx12 {
    s32 s[12];
} DuelSfx12;
extern const DuelSprPos3 duel10_RouletteSprPos;
extern const DuelFile6 duel10_RouletteSprFiles;
extern const DuelSfx12 duel10_RouletteSfxTbl;
extern s32 duel10_StartPartnerId;
extern s32 duel10_MesWinFlashF;
void MBDArrayShuffle(u8 *, s32);
void MBDHelpWinKill(s32);
s32 MBDPlayerComCheck(s32);
extern s32 duel10_PauseAllowedF;
void duel10_MesWinFlashProc(void);

typedef struct DuelVecTbl4 {
    Vec v[4];
} DuelVecTbl4;
extern s16 duel10_HopMasuTbl[];
extern s16 duel10_StartFromMasuTbl[];
extern s16 duel10_StartToMasuTbl[];
extern s32 duel10_StartPartnerId;
extern Object *duel10_ActivePartner;
extern const DuelVecTbl4 duel10_PartnerOfsTbl;
void MBDDlgWinExec(s32, s32);
void MBDVecForwardSet(Vec *);
Object *MBDPartnerModelCreate(s32);
void MBDFocusObjSet(Object *);
void duel10_MapCharSpinCreate0(Vec *);
void duel10_MapCharSpinStop0(void);
void duel10_MapCharSpinCreate1(Vec *);
void duel10_MapCharSpinStop1(void);
void duel10_RouletteProc(void);

extern s32 mbdPartnerCoinGain;
extern s32 mbdPartnerCoinLoss;
extern s32 mbdPartnerResultF;
extern s32 mbdPartnerResultId2;
extern Object *duel10_BankModel;
void MBDMotionShiftSet(Object *, s32, s32, s32, s32);
void duel10_SmokeAppearExec(Object *, s32);
void duel10_SmokeVanishExec(Object *);
void duel10_PieceCreate(void);
void MBDCoinScatterCreate(Object *, s32, s32, s32, s32);
void MBDCoinScatterCameraSet(s32 *);

extern s32 mbdPartnerCoinGain;
extern s32 mbdPartnerCoinLoss;
extern s32 mbdPartnerResultF;
extern s32 mbdPartnerResultId2;
void MBDCoinScatterCreate(Object *, s32, s32, s32, s32);
void MBDCoinScatterCameraSet(s32 *);

extern s32 mbdPartnerCoinGain;
extern s32 mbdPartnerCoinLoss;
extern s32 mbdPartnerResultF;
extern s32 mbdPartnerResultId2;
Object *MBDModelLinkCreate(Object *);
void MBDModelAnimCreateSpeed(s32, Vec *, Vec *, f32, s32, f32);
void MBDCoinScatterCreate(Object *, s32, s32, s32, s32);
void MBDCoinScatterCameraSet(s32 *);

extern s32 mbdPartnerCoinGain;
extern s32 mbdPartnerCoinLoss;
extern s32 mbdPartnerResultF;
extern s32 mbdPartnerResultId2;
void MBDModelMotionStartWait(Object *);
s32 MBDPtclModelCreate(s32, void *);
void MBDPtclModelKill(s32);
void MBDPtclModelPosSet(s32, Vec *);
s32 MBDModelMotionDoneCheck(s32);
void MBDCoinScatterCreate(Object *, s32, s32, s32, s32);
void MBDCoinScatterCameraSet(s32 *);

extern s32 mbdPartnerCoinGain;
extern s32 mbdPartnerCoinLoss;
extern s32 mbdPartnerResultF;
extern s32 mbdPartnerResultId2;
void duel10_BooMoveExec(s32, s32, Object *, Object *, s32, s32);
void MBDCoinScatterCreate(Object *, s32, s32, s32, s32);
void MBDCoinScatterCameraSet(s32 *);

extern const char duel10_SparkleFile[];
extern s32 mbdPartnerResultF;
extern s32 mbdPartnerResultId2;
void MBDModelFadeKillCreate(void *);
void MBDModelBurstPlainCreate(s32, s32, Vec *, f32, s32);
s32 MBDPtclModelCreate(s32, void *);
void MBDPtclModelKill(s32);
void MBDPtclModelPosSet(s32, Vec *);
s32 MBDModelMotionDoneCheck(s32);
void MBDModelFaceCamera(Object *);
void MBDCoinScatterCreate(Object *, s32, s32, s32, s32);
void MBDCoinScatterCameraSet(s32 *);
void duel10_PartnerModelSet(s32, s32);

extern s32 mbdPartnerResultF;
void MBDObjJumpStart(Object *, f32, f32);
Process *MBDModelAnimCreate(s32, Vec *, Vec *, f32);
extern u8 duel10_PartnerGhostModelTbl[];
Process *MBDModelMtxSpinCreate(Object *, f32, f32, s32);
void MBDModelAnimCreateDelay(s32, Vec *, Vec *, f32, s32);
s32 MBDObjJumpCheck(Object *);
void MBDObjJumpWait(Object *);
void MBDCoinScatterCreate(Object *, s32, s32, s32, s32);
void MBDCoinScatterCameraSet(s32 *);
void duel10_PartnerModelSet(s32, s32);

typedef struct Duel10Work {
    /* 0x00 */ Object *obj;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ s16 window;
} Duel10Work;
extern s32 duel10_SavedMesSpeed;
extern s32 duel10_TutorialMotionTbl[];
extern s32 duel10_TutorialMesWinPos;
extern s32 mbdPartnerResultF;
extern s32 mbdPartnerAttackedF;
extern s16 mbdWinId;
extern void (*mbdCoinScatterFunc)(void);
void MBDMesSpeedLevelSet(s32);
void MBDCameraZoomSet(f32);
u16 MBDCameraPos3DSet(Vec *);
Process *MBDCameraZoomMotStart(f32);
Object *MBDGetPlayerPartnerRef(s32, s32);
void Duel_PowerUpPartners(s32);
void Duel_PowerDownPartners(s32);
void MBDModelKill(Object *);
void MBDMotionShiftSet(Object *, s32, s32, s32, s32);
void MBDDiceRollSfxPlay(s32);
void MBDDiceNumberDraw(s32);
void MBDDiceNumberKill(s32);
void MBDDiceTypeNextSet(s32, s32);
void MBDDiceRollPredecidedSet(s8, s16);
Process *MBDKakusiStarCreate(s8);
void MBDMgCallClose(void);
void MBDShopListOpen(s32);
void MBDShopListCloseReq(void);
void MBDCoinChangeCreate(s32, s32);
Process *MBDTurnStartLogoCreate(void);
Process *MBDSideBannerCreate(s32);
s32 MBDGuideCreate(s32 *, s32);
void MBDGuideKill(s32);
void MBDGuidePosSet(s32, s32, s32);
void MBDBackTileReqOne(void);
void MBDMasuLinkFind(s32, s8 *, s8 *);
void MBDMasuTypeSet(s32, s32);
void MBDWinOpen(s32);
void MBDDlgWinCloseCur(void);
void MBDVecForwardSet(Vec *);
void MBDVecTurnCreate(Vec *, Vec *, Vec *, s32);
void MBDMoveMasuSet(s32, s32, s32);
void MBDHostCreate(Vec *);
void MBDHostKill(void);
Process *MBDObjBobCreate(Object *, f32, f32);
void MBDHostBobStart(void);
void MBDHostBobStop(void);
void MBDHostLowerSe(s32);
void MBDHostLowerQuiet(s32);
void MBDHostRaiseExec(s32);
void MBDHostLightAnim(s32);
void MBDGuideFaceCreate(Object *, s32, s32, s32);
void MBDGuideFaceSet(Object *, s32);
void MBDPlayerMotionSetCur(s32, s32, s32);
void MBDPlayerMotionSet(s32, s32, s32);
void MBDStatusPartnerFrontSet(s32);
void MBDStatusPartnerBackSet(s32);
void MBDCoinTakeCreate(s32, s32);
void MBDStatusFlipOut(s32);
void MBDPartnerEmptyCleanUp(s32);
void MBDPartnerMotionSet(s32, s32, s32, s32);
void MBDPartnerMotionReset(s32);
void MBDPartnerAttackDemoExec(s32, s32, s32, s32, s32, s32, s32);
void MBDOvlCallClose(void);
void MBDExit(void);
void MBDPlayerMakeWay(s32, s32);
struct Duel10SprWork *duel10_SpacePictureCreate(s16, s16, s16);
void duel10_NextTurnStart(void);
void duel10_DiceEventExec(s16 value);
void duel10_DiceHeldRollStart(s16 value);
void duel10_SpaceLandExec(void);
void duel10_GuideMove(MBGuide *, s16);
void duel10_ActorMotionProc(void);
void duel10_PartnerOfferExec(s32, s32);
void duel10_PartnerGive(s32, s32, s32);
void duel10_PartnerAppearExec(s32, s32, s32);
void duel10_PartnerBurstBoth(s32);
void duel10_PartnerCoinBonusExec(void);
void duel10_BankPassExec(void);
void duel10_RoulettePanelShow(void);
void duel10_RouletteListExec(void);
#define EBF2C ((Process * (*)(Vec *, Vec *, Vec *, s32)) MBDPlayerPosMoveCreate)
#define DW ((Duel10Work *)duel10_TutorialWork)

typedef struct BellMotion {
    char unk_00[0x14];
    f32 unk_14;
} BellMotion;
void Hu3DMotionTrackOff(s16, s32, char *, s32, s32);
BellMotion *Hu3DModelObjGroupGet(s16, char *);
extern Object *duel10_BankMapModel;
extern const char duel10_BankTexName[];

typedef void (*PartnerFunc)(s16, s32, Object *, Object *, s32, s32);
void MBDPartnerFuncSet(PartnerFunc *, PartnerFunc *);
void duel10_KoopaAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel10_GoombaAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel10_ToadAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel10_BobOmbAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel10_ThwompAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel10_BooAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel10_MrBlizzardAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel10_BabyBowserAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel10_ChompAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel10_SnifitAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel10_PiranhaPlantAttackExec(s32, s32, Object *, Object *, s32, s32);

extern omObjData *duel10_PieceObj;
extern s8 mbdKakusiStarFlag;
extern Vec mbdSavedPlayerPos;

void MBDCameraFocusVecSet(Vec *);

void MBDCameraSnapPlayer(Vec *);

void duel10_PlayerMoveExec(s32, s32);

void duel10_MapCharBounce0(void);

void duel10_MapCharBounce1(void);

void MBDVecDirGet(s32, s32, Vec *);
f32 MBDVecAngleGet(Vec *);

typedef struct DuelPrcVec {
    /* 0x00 */ Vec pos;
    /* 0x0C */ char unk_0C[4];
} DuelPrcVec; // sizeof 0x10

void duel10_MissSprProc(void);

typedef struct DuelPrcArgs {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} DuelPrcArgs; // sizeof 0x10

void duel10_PartnerHopProc(void);

void MBDModelDispOn(Object *);
void Hu3DMotionAttrChange(s16, s16, s16);

extern Object *duel10_MapChar0;
void Hu3DMotionAttrChange(s16, s16, s16);
void Hu3DMotionSpeedSet(s16, f32);

extern Object *duel10_MapChar1;
void Hu3DMotionAttrChange(s16, s16, s16);
void Hu3DMotionSpeedSet(s16, f32);

void MBDMapScrollExec(u8);

extern s16 mbBranchHelpF;
extern s32 duel10_HelpWin1;
void MBDHelpWinKill(s32);
extern s32 duel10_HelpWin2;
extern s32 duel10_HelpWin3;
extern s32 duel10_HelpWin4;

void duel10_CameraMoveProc(void);

Object *MBDModelCreate(s32, s32);
void Hu3DModelAttrChange(s16, s32, s32);
void Hu3DModelTaskModeSet(s16, u32);
void Hu3DModelRemakeStatic(s16);
void MBDModelTempAllocFree(Object *);
void MBDModelDispOff(Object *);

typedef struct DuelObjWork {
    /* 0x000 */ char unk_00[0x180];
    /* 0x180 */ s16 unk_180[16];
    /* 0x1A0 */ s16 unk_1A0[16];
} DuelObjWork;

void HmfSprKill(s16);
void HmfSprClose(void);

void MBDPartnerMotionLoad(s32);
void MBDPartnerMotionPlay(Object *, s32, s32);
void MBDModelMotionWait(void *);
void MBDMotionSet(Object *, s16, u16);
void MBDPartnerPosSet(s32);
void MBDPartnerMotionKillAll(void);

Process *MBDPosMoveCreate(Vec *, Vec *, Vec *, f32);

void MBDPlayerPosMoveCreate(Vec *, Vec *, Vec *);

void MBDPartnerClear(s32, s32);
void MBDPartnerModelKill(s32);
void MBDStatusPartnerFrontHide(s32);
void MBDStatusPartnerBackHide(s32);

typedef struct Duel10SprWork {
    /* 0x00 */ s16 grpId;
    /* 0x02 */ s16 sprId[3];
} Duel10SprWork;

extern s32 duel10_HelpMesStep;
extern s32 duel10_TutorialWork;
void duel10_MesWinMesShow(s32, s32);

extern s16 duel10_CoinPosMasuA0;
extern s16 duel10_CoinPosMasuB0;
SpaceData *MBDMasuGet(s16);

extern s16 duel10_CoinPosMasuA1;
extern s16 duel10_CoinPosMasuB1;
SpaceData *MBDMasuGet(s16);

void MBDCameraFocusModeSet(s32);
s32 MBDRand(f32);

typedef struct Duel10WindowArgs {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ s16 window;
} Duel10WindowArgs;
void MBDDlgWinChoiceWait(s32);

Process *MBDShopListViewCreate(void);
extern DuelItemWindow *duel10_RoulettePanel;
void MBDSprSetKill(void *);
void MBDStatusFlipIn(s32);
extern s32 duel10_PauseAllowedF;

typedef struct Duel10Actor {
    /* 0x00 */ Object *obj;
} Duel10Actor;
void MBDObjJumpWait(Object *);

GW_PLAYER *MBDGetPlayerStruct(s32);

void MBDPartnerSet(s32, s32, s32);
void MBDPartnerModelChange(s32, s32);

void MBDObjectSetup(s32, s16, s32);
void MBDMasuItemTypeApply(void);
void MBDMasuTypeListInit(void);
void duel10_BankObjCreate(void);
void duel10_PartnerAttackSet(void);

extern s32 duel10_CoinModelFiles[];
extern Object *duel10_BankMapModel;
extern Process *duel10_BankProcess;
void duel10_BankCoinUpdate(void);
void duel10_BankObjMain(void);

s16 MBDMasuLinkMasuIdGet(u16, u16);
void MBDCoinChangeStatusCreate(s8, s32);
void MBDMasuItemAdd(s16, s8);
void MBDDlgWinExecCenter(s32);
s32 MBDLandingFeeGet(void);


// Open the map view.
void duel10_MapViewExec(void) {
    mbCameraBtnF = 1;
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    MBDMapScrollExec(GwPlayer[GwSystem.current_player_index].pad);
    omPrcResetStatBit(HuPrcCurrentGet(), 0x80);
    mbCameraBtnF = 0;
    mbItemBtnF = 1;
}


// Show the help text for choosing a way.
void duel10_BranchHelpCreate(void) {
    while (MBDCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    duel10_HelpWin1 = MBDHelpWinPosCreate(0, 0xA0, 1);
    duel10_HelpWin2 = MBDHelpWinPosCreate(0xD, 0xAE, 1);
    duel10_HelpWin3 = MBDHelpWinPosCreate(1, 0xBC, 1);
    duel10_HelpWin4 = MBDHelpWinPosCreate(3, 0xCA, 1);
    HuPrcSleep(3);
    mbCameraBtnF = 1;
    mbBranchHelpF = 1;
}


// Remove the help text for choosing a way.
void duel10_BranchHelpKill(void) {
    mbCameraBtnF = 0;
    mbBranchHelpF = 0;
    MBDHelpWinKill(duel10_HelpWin1);
    MBDHelpWinKill(duel10_HelpWin2);
    MBDHelpWinKill(duel10_HelpWin3);
    MBDHelpWinKill(duel10_HelpWin4);
}

// Make this the current map and go to overlay 0x5A.
void duel10_GameStart(void) {
    GwSystem.current_board_index = 6;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x5A, 0, 0x4190U);
}

// Set up the board and place both players for a new game. This map also presets the players'
// characters, controllers and coins.
void duel10_GameInit(void) {
    s8 link;
    s8 idx;

    omInitObjMan(0xA, 0);
    MBDMasuInit();
    MBDMasuDataRead(0x13, 0x247);
    MBDMasuLinkFind(0xD, &link, &idx);
    MBDMoveMasuSet(0, link, idx);
    MBDMasuLinkFind(2, &link, &idx);
    MBDMoveMasuSet(1, link, idx);
    GwPlayer[0].nnlink = -1;
    GwPlayer[0].nnidx = -1;
    GwPlayer[1].nnlink = -1;
    GwPlayer[1].nnidx = -1;
    GwPlayer[0].stat = 1;
    GwPlayer[1].stat = 1;
    GwPlayer[2].stat = 1;
    GwPlayer[3].stat = 1;
    GwPlayer[0].chr = 0;
    GwPlayer[1].chr = 1;
    GwPlayer[0].pad = 0;
    GwPlayer[1].pad = 1;
    GwPlayer[2].pad = 2;
    GwPlayer[3].pad = 3;
    GwPlayer[0].coin = 10;
    GwPlayer[1].coin = 10;
    GwSystem.current_turn = 1;
    GwSystem.current_player_index = 0;
    MBDMasuDataKill();
    MBDMasuBmpClose();
    MBDPartnerSet(0, 0, 0);
    MBDPartnerSet(1, 1, 1);
    GwSystem.bank_coins = 5;
    GwSystem.playerIndexVisitingBowser = 0;
    MBDMasuItemClearAll();
    omOvlReturnEx(1);
}


// Get the direction from one point to another, turned by 15 degrees.
void duel10_VecTurnedDirGet(s32 from, s32 to, Vec *dir) {
    f32 angle;

    MBDVecDirGet(from, to, dir);
    angle = MBDVecAngleGet(dir) + 15.0f;
    dir->x = sindf(angle);
    dir->z = cosdf(angle);
}

void MBDCamera3Dto2D(Vec *, f32 *);

// Pop up the "MISS!" sprite at a 3D position, bounce it for 20 frames and remove it.
void duel10_MissSprProc(void) {
    Vec *src = HuPrcCurrentGet()->user_data;
    f32 x = src->x;
    f32 y = src->y;
    f32 z = src->z;
    Vec pos;
    f32 scr[2];
    DuelItemWindow *win;
    void *data;
    f32 amp;
    s32 i;

    HuPrcSleep(5);
    HuVecCopyXYZ(&pos, x, y, z);
    MBDCamera3Dto2D(&pos, scr);
    win = MBDSprSetCreate(1, 0);
    data = DataRead(0x1301EC);
    win->sprites[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(win->group, 0, win->sprites[0], 0);
    HuSprPriSet(win->group, 0, 0x2010);
    HuSprAttrSet(win->group, 0, 0);
    HuSprPosSet(win->group, 0, scr[0], scr[1]);
    HuAudFXPlay(0x202);
    amp = 20.0f;
    for (i = 0; i < 20; i++) {
        HuSprPosSet(win->group, 0, scr[0], scr[1] - fabs(sindf(i * 20) * amp));
        amp -= 1.0f;
        if (amp < 0.0f) {
            amp = 0.0f;
        }
        HuPrcVSleep();
    }
    MBDSprSetKill(win);
    omDelPrcObj(NULL);
}


// Start the "MISS!" pop-up at an object's position.
Process *duel10_MissSprCreate(Object *obj) {
    Process *process = omAddPrcObj(duel10_MissSprProc, 10, 0, 0x40);
    DuelPrcVec *work = HuMemMemoryAlloc(process->heap, sizeof(DuelPrcVec));

    process->user_data = work;
    work->pos.x = obj->coords.x;
    work->pos.y = obj->coords.y;
    work->pos.z = obj->coords.z;
    return process;
}

extern s32 mbdPauseWork;
extern u16 mbdPartnerAttackMotionBusy;
void MBDVecRotateY(Vec *, f32);
void MBDPartnerAttackMotionSet(Object *, s32, s32);

// An attack that misses: after a delay, show "MISS!" and have the target hop aside and back.
void duel10_PartnerHopProc(void) {
    Process *process = HuPrcCurrentGet();
    DuelPrcArgs *args = HuPrcCurrentGet()->user_data;
    GW_PLAYER *player = (GW_PLAYER *)args->unk_00;
    Object *obj = (Object *)args->unk_04;
    s32 delay = args->unk_08;
    s32 wait = args->unk_0C;
    Vec dest;
    Vec home;

    if (delay - 5 > 0) {
        HuPrcSleep(delay - 5);
    }
    duel10_MissSprCreate((void *)obj);
    HuVecSubtract(&dest, &obj->coords, &player->player_obj->coords);
    if (mbdPauseWork == 3 || mbdPauseWork == 1) {
        MBDVecRotateY(&dest, -90.0f);
    } else {
        MBDVecRotateY(&dest, 90.0f);
    }
    HuVecAdd(&dest, &dest, &obj->coords);
    HuVecCopy3F(&home, &obj->coords);
    MBDPartnerAttackMotionSet(obj, 3, 0);
    mbdPartnerAttackMotionBusy++;
    HuPrcChildLink(process, MBDPosMoveCreate(&obj->coords, (s32)&dest, &obj->coords, 2.0f));
    HuPrcChildWait();
    delay = wait;
    HuPrcSleep(delay);
    HuPrcChildLink(process, MBDPosMoveCreate(&obj->coords, (s32)&home, &obj->coords, 2.0f));
    Hu3DMotionAttrChange(obj->omObj1->model[0], 0, 4);
    HuPrcChildWait();
    MBDModelMotionStartWait(obj);
    MBDMotionSet(obj, -1, 2);
    mbdPartnerAttackMotionBusy--;
    omDelPrcObj(NULL);
}


// Start the hop of a target that the attack misses.
Process *duel10_PartnerHopCreate(s32 player, s32 obj, s32 delay, s32 wait) {
    Process *process = omAddPrcObj(duel10_PartnerHopProc, 10, 0, 0x40);
    DuelPrcArgs *work = HuMemMemoryAlloc(process->heap, sizeof(DuelPrcArgs));

    process->user_data = work;
    work->unk_00 = player;
    work->unk_04 = obj;
    work->unk_08 = delay;
    work->unk_0C = wait;
    return process;
}


// Get where an attack effect should appear.
void duel10_AttackPosGet(Object *obj, Object *target, GW_PLAYER *player, Vec *pos, Vec *prev, f32 dist) {
    Vec offset;
    f32 angle;
    f32 s;

    HuVecCopy3F(prev, &obj->coords);
    if (target != NULL) {
        HuVecCopy3F(pos, &target->coords);
    } else {
        HuVecCopy3F(pos, &player->player_obj->coords);
    }
    MBDVecDirGet((s32)&obj->coords, (s32)pos, &obj->rot);
    angle = MBDVecAngleGet(&obj->rot) + 180.0f;
    offset.x = sindf(angle) * dist;
    offset.y = 0.0f;
    offset.z = cosdf(angle) * dist;
    HuVecAdd(pos, pos, &offset);
}


// Point the camera at the saved camera point (mbdSavedPlayerPos).
void duel10_CameraStop(void) {
    MBDCameraFocusVecSet(&mbdSavedPlayerPos);
}


// Glide the camera point to the defender, or to the player when hitFlags has neither bit 1 nor 8,
// at speed + 0.5. TODO: defenderObj is a pointer
void duel10_PosMoveFaster(Object *obj, GW_PLAYER *player, s32 flags, f32 speed) {
    speed += 0.5f;
    if (flags & 9) {
        MBDPosMoveCreate(&mbdSavedPlayerPos, &obj->coords, &mbdSavedPlayerPos, speed);
    } else {
        MBDPosMoveCreate(&mbdSavedPlayerPos, &player->player_obj->coords, &mbdSavedPlayerPos, speed);
    }
}


// Move the camera point to the defender, or to the player when hitFlags has neither bit 1 nor
// 8. TODO: defenderObj is a pointer
void duel10_PosTurnMove(Object *obj, GW_PLAYER *player, s32 flags) {
    if (flags & 9) {
        MBDPlayerPosMoveCreate(&mbdSavedPlayerPos, &obj->coords, &mbdSavedPlayerPos);
    } else {
        MBDPlayerPosMoveCreate(&mbdSavedPlayerPos, &player->player_obj->coords, &mbdSavedPlayerPos);
    }
}


// Shake the camera: move it by random offsets up to strength, lowering strength by decay every two
// frames.
void duel10_CameraMoveProc(void) {
    s32 *args = HuPrcCurrentGet()->user_data;
    s32 strength = args[0];
    s32 decay = args[1];
    Vec2f base;
    Vec2f pos;

    MBDCameraPos2DGet(&base);
    MBDCameraFocusModeSet(0);
    while (strength >= 0) {
        pos.x = MBDRand(strength) + base.x - strength / 2;
        pos.y = MBDRand(strength) + base.y - strength / 2;
        MBDCameraPos2DSet(&pos);
        HuPrcVSleep();
        pos.x = MBDRand(strength) + base.x - strength / 2;
        pos.y = MBDRand(strength) + base.y - strength / 2;
        MBDCameraPos2DSet(&pos);
        HuPrcVSleep();
        strength -= decay;
    }
    MBDCameraFocusModeSet(4);
    omDelPrcObj(NULL);
}


// Start a camera shake.
Process *duel10_CameraMoveStart(s32 strength, s32 decay) {
    Process *process = omAddPrcObj(duel10_CameraMoveProc, 10, 0, 0x40);
    DuelPrcArgs *work = HuMemMemoryAlloc(process->heap, sizeof(DuelPrcArgs));

    process->user_data = work;
    work->unk_00 = strength;
    work->unk_04 = decay;
    return process;
}

extern s32 mbdPauseWork;
extern Object *duel10_FlatBombFrontModel;
extern Object *duel10_FlatBombBackModel;

// Swap a Bob-omb partner (ID 3, read here through the prize fields) for the flattened Bob-omb
// model 0x28 (modes 0 and 2) or put it back (1 and 3). Modes 2 and 3 only handle the partner in
// the attacked place.
void duel10_PartnerModelSet(s32 playerIndex, s32 mode) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);
    Object *partner;
    Object *obj;

    switch (mode) {
        case 0:
            if (player->stats.prize.gamblePrize == 3) {
                partner = MBDGetPlayerPartnerRef(playerIndex, 0);
                obj = MBDModelCreate(0x28, 0);
                duel10_FlatBombFrontModel = obj;
                HuVecCopy3F(&obj->coords, &partner->coords);
                HuVecCopy3F(&obj->rot, &partner->rot);
                MBDModelDispOff(partner);
            }
            if (player->stats.prize.duelNo == 3) {
                partner = MBDGetPlayerPartnerRef(playerIndex, 1);
                obj = MBDModelCreate(0x28, 0);
                duel10_FlatBombBackModel = obj;
                HuVecCopy3F(&obj->coords, &partner->coords);
                HuVecCopy3F(&obj->rot, &partner->rot);
                MBDModelDispOff(partner);
            }
            break;
        case 1:
            if (player->stats.prize.gamblePrize == 3) {
                partner = MBDGetPlayerPartnerRef(playerIndex, 0);
                MBDModelKill(duel10_FlatBombFrontModel);
                MBDModelDispOn(partner);
            }
            if (player->stats.prize.duelNo == 3) {
                partner = MBDGetPlayerPartnerRef(playerIndex, 1);
                MBDModelKill(duel10_FlatBombBackModel);
                MBDModelDispOn(partner);
            }
            break;
        case 2:
            switch (mbdPauseWork) {
                case 1:
                case 3:
                    if (player->stats.prize.gamblePrize == 3) {
                        partner = MBDGetPlayerPartnerRef(playerIndex, 0);
                        obj = MBDModelCreate(0x28, 0);
                        duel10_FlatBombFrontModel = obj;
                        HuVecCopy3F(&obj->coords, &partner->coords);
                        HuVecCopy3F(&obj->rot, &partner->rot);
                        MBDModelDispOff(partner);
                    }
                    break;
                case 0:
                case 2:
                    if (player->stats.prize.duelNo == 3) {
                        partner = MBDGetPlayerPartnerRef(playerIndex, 1);
                        obj = MBDModelCreate(0x28, 0);
                        duel10_FlatBombBackModel = obj;
                        HuVecCopy3F(&obj->coords, &partner->coords);
                        HuVecCopy3F(&obj->rot, &partner->rot);
                        MBDModelDispOff(partner);
                    }
                    break;
            }
            break;
        case 3:
            switch (mbdPauseWork) {
                case 1:
                case 3:
                    if (player->stats.prize.gamblePrize == 3) {
                        partner = MBDGetPlayerPartnerRef(playerIndex, 0);
                        MBDModelKill(duel10_FlatBombFrontModel);
                        MBDModelDispOn(partner);
                    }
                    break;
                case 0:
                case 2:
                    if (player->stats.prize.duelNo == 3) {
                        partner = MBDGetPlayerPartnerRef(playerIndex, 1);
                        MBDModelKill(duel10_FlatBombBackModel);
                        MBDModelDispOn(partner);
                    }
                    break;
            }
            break;
    }
}


// Create a hidden effect model for an attack.
Object *duel10_PartnerModelCreate(s32 modelNo) {
    Object *obj = MBDModelCreate(modelNo & 0xFF, 0);

    Hu3DModelAttrChange(obj->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(obj->omObj1->model[0], 0x1800);
    Hu3DModelRemakeStatic(obj->omObj1->model[0]);
    MBDModelTempAllocFree(obj);
    MBDModelDispOff(obj);
    Hu3DMotionAttrChange(obj->omObj1->model[0], 2, 1);
    return obj;
}


// Show an effect model at a position and start its animation.
void duel10_ModelShow(Object *obj, Vec *pos) {
    MBDModelDispOn(obj);
    Hu3DMotionAttrChange(obj->omObj1->model[0], 3, 0);
    HuVecCopy3F(&obj->coords, pos);
}

#define MODEL_ROTY(o, ang)                                                                                            \
    sincosdf(ang, &HmfModelData[(o)->omObj1->model[0]].mtx[8], &HmfModelData[(o)->omObj1->model[0]].mtx[10]);         \
    HmfModelData[(o)->omObj1->model[0]].mtx[2] = -HmfModelData[(o)->omObj1->model[0]].mtx[8];                         \
    HmfModelData[(o)->omObj1->model[0]].mtx[0] = HmfModelData[(o)->omObj1->model[0]].mtx[10];                         \
    HmfModelData[(o)->omObj1->model[0]].mtx[1] = HmfModelData[(o)->omObj1->model[0]].mtx[3] =                         \
        HmfModelData[(o)->omObj1->model[0]].mtx[4] = HmfModelData[(o)->omObj1->model[0]].mtx[6] =                     \
            HmfModelData[(o)->omObj1->model[0]].mtx[7] = HmfModelData[(o)->omObj1->model[0]].mtx[9] =                 \
                HmfModelData[(o)->omObj1->model[0]].mtx[11] = HmfModelData[(o)->omObj1->model[0]].mtx[12] =           \
                    HmfModelData[(o)->omObj1->model[0]].mtx[13] = HmfModelData[(o)->omObj1->model[0]].mtx[14] = 0.0f; \
    HmfModelData[(o)->omObj1->model[0]].mtx[5] = HmfModelData[(o)->omObj1->model[0]].mtx[15] = 1.0f


// Koopa attack: Koopa dashes to the defender, hits and goes back. At level 2 it spins up first.
void duel10_KoopaAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
    Vec target;
    Vec start;
    Vec diff;
    GW_PLAYER *player = MBDGetPlayerStruct(enemyIndex);
    Process *process = HuPrcCurrentGet();
    Process *spin[2] = { NULL, NULL };
    Vec mid;
    Object *ghost;
    Object *spark = NULL;
    Object *shadow = NULL;
    s32 effect = -1;
    f32 ang;
    f32 spd;

    MBDPartnerMotionLoad(0);
    if (level == 1) {
        spark = duel10_PartnerModelCreate(0x45);
    }
    ghost = MBDModelCreate(duel10_PartnerGhostModelTbl[level * 4], 0);
    Hu3DModelTaskModeSet(ghost->omObj1->model[0], 0);
    Hu3DModelRemakeStatic(ghost->omObj1->model[0]);
    MBDModelTempAllocFree(ghost);
    MBDModelDispOff(ghost);
    if (level == 2) {
        shadow = MBDModelCreate(0x56, 0);
        MBDModelTempAllocFree(shadow);
        MBDModelDispOff(shadow);
    }
    duel10_CameraStop();
    HuAudFXPlay(0x25A);
    MBDPartnerMotionPlay(attackerObj, 0, 0);
    MBDModelMotionWait(attackerObj);
    MBDPartnerMotionPlay(attackerObj, 1, 2);
    if (level == 2) {
        HuAudFXPlay(0x1D6);
        ang = 0.0f;
        for (spd = 0.0f; spd <= 30.0f; spd += 2.0f) {
            HuPrcVSleep();
            ang += spd;
            MODEL_ROTY(attackerObj, ang);
        }
        spin[0] = MBDModelMtxSpinCreate(attackerObj, ang, 30.0f, -1);
        HuVecCopy3F(&shadow->coords, &attackerObj->coords);
        MBDModelDispOn(shadow);
        spin[1] = MBDModelMtxSpinCreate(shadow, 0.0f, 30.0f, -1);
        HuPrcSleep(20);
    }
    duel10_AttackPosGet(attackerObj, defenderObj, player, &target, &start, 6.0f);
    HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, &target, &attackerObj->coords, 3.0f));
    HuVecSubtract(&diff, &attackerObj->coords, &target);
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &attackerObj->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&target, &ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, &target, &ghost->coords, 3.0f));
    if (level == 2) {
        HuPrcChildLink(process, MBDPosMoveCreate(&shadow->coords, &target, &shadow->coords, 3.0f));
    }
    duel10_PosMoveFaster(defenderObj, player, hitFlags, 3.0f);
    if (hitFlags & 8) {
        duel10_PartnerHopCreate((s32)player, (s32)defenderObj, HuVecGetLength3F(&diff) / 3.0f, 20);
        HuPrcChildWait();
        MBDModelDispOff(ghost);
    } else {
        HuPrcChildWait();
        MBDModelDispOff(ghost);
        if (level == 1) {
            duel10_ModelShow(spark, &attackerObj->coords);
        }
        if (hitFlags & 1) {
            HuVecAdd(&mid, &defenderObj->coords, &attackerObj->coords);
            HuVecMulScalar(&mid, 0.5f, &mid);
            MBDModelAnimCreate(0x4A, &mid, NULL, 2.0f);
            if (level == 1) {
                duel10_VecTurnedDirGet((s32)&defenderObj->coords, (s32)&spark->coords, &spark->rot);
                duel10_ModelShow(spark, &defenderObj->coords);
            } else {
                effect = MBDPtclModelCreate(0xB0025, duel10_SparkleFile);
                MBDPtclModelPosSet(effect, &mid);
            }
        } else {
            HuVecAdd(&mid, &player->player_obj->coords, &attackerObj->coords);
            HuVecMulScalar(&mid, 0.5f, &mid);
            MBDModelAnimCreate(0x4A, &mid, NULL, 2.0f);
            if (level == 1) {
                duel10_VecTurnedDirGet((s32)&player->player_obj->coords, (s32)&spark->coords, &spark->rot);
                duel10_ModelShow(spark, &player->player_obj->coords);
            } else {
                effect = MBDPtclModelCreate(0xB0025, duel10_SparkleFile);
                MBDPtclModelPosSet(effect, &mid);
            }
        }
        MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
        if (hitFlags & 1) {
            MBDCoinScatterCreate(defenderObj, mbdPartnerCoinGain, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
            HuAudFXPlay((mbdPartnerResultF & 8) ? 0x1CE : 0x1CD);
        }
        if (hitFlags & 2) {
            MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
            if (!(hitFlags & 1)) {
                HuAudFXPlay((mbdPartnerResultF & 1) ? 0x1CE : 0x1CD);
            }
        }
    }
    HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, &start, &attackerObj->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &attackerObj->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&start, &ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, &start, &ghost->coords, 3.0f));
    if (level == 2) {
        HuPrcChildLink(process, MBDPosMoveCreate(&shadow->coords, &start, &shadow->coords, 3.0f));
    }
    HuPrcChildWait();
    MBDModelDispOff(ghost);
    if (spin[0] != NULL) {
        omDelPrcObj(spin[0]);
    }
    if (level == 2) {
        if (spin[1] != NULL) {
            omDelPrcObj(spin[1]);
        }
        MBDModelDispOff(shadow);
    }
    MODEL_ROTY(attackerObj, 0.0f);
    MBDPartnerMotionPlay(attackerObj, 0, 0);
    Hu3DMotionAttrChange(attackerObj->omObj1->model[0], 0, 4);
    Hu3DMotionTimeSet(attackerObj->omObj1->model[0], 1000.0f);
    MBDModelMotionStartWait(attackerObj);
    MBDMotionSet(attackerObj, -1, 2);
    MBDPartnerPosSet(playerIndex);
    MBDModelKill(ghost);
    if (level == 1) {
        MBDModelKill(spark);
    } else {
        MBDModelKill(shadow);
        if (effect != -1) {
            while (MBDModelMotionDoneCheck(effect) == 0) {
                HuPrcVSleep();
            }
            MBDPtclModelKill(effect);
        }
    }
    MBDPartnerMotionKillAll();
}

#define MODEL_ROTY(o, ang)                                                                                            \
    sincosdf(ang, &HmfModelData[(o)->omObj1->model[0]].mtx[8], &HmfModelData[(o)->omObj1->model[0]].mtx[10]);         \
    HmfModelData[(o)->omObj1->model[0]].mtx[2] = -HmfModelData[(o)->omObj1->model[0]].mtx[8];                         \
    HmfModelData[(o)->omObj1->model[0]].mtx[0] = HmfModelData[(o)->omObj1->model[0]].mtx[10];                         \
    HmfModelData[(o)->omObj1->model[0]].mtx[1] = HmfModelData[(o)->omObj1->model[0]].mtx[3] =                         \
        HmfModelData[(o)->omObj1->model[0]].mtx[4] = HmfModelData[(o)->omObj1->model[0]].mtx[6] =                     \
            HmfModelData[(o)->omObj1->model[0]].mtx[7] = HmfModelData[(o)->omObj1->model[0]].mtx[9] =                 \
                HmfModelData[(o)->omObj1->model[0]].mtx[11] = HmfModelData[(o)->omObj1->model[0]].mtx[12] =           \
                    HmfModelData[(o)->omObj1->model[0]].mtx[13] = HmfModelData[(o)->omObj1->model[0]].mtx[14] = 0.0f; \
    HmfModelData[(o)->omObj1->model[0]].mtx[5] = HmfModelData[(o)->omObj1->model[0]].mtx[15] = 1.0f


// Goomba attack: Goomba walks up, jumps onto the defender and goes back. At level 2 it spins in
// the air.
void duel10_GoombaAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
    Vec target;
    Vec start;
    s32 ids[2];
    Vec mid;
    GW_PLAYER *player = MBDGetPlayerStruct(enemyIndex);
    Process *process = HuPrcCurrentGet();
    Object *shadow = NULL;
    Process *spin;
    Object *spark;
    Object *ghost;
    s32 i;
    Vec *p;
    f32 vy;
    f32 grav;

    ids[0] = 0x48;
    ids[1] = 0x49;
    spin = NULL;
    spark = duel10_PartnerModelCreate(ids[level - 1]);
    ghost = MBDModelCreate(duel10_PartnerGhostModelTbl[level * 4], 0);
    Hu3DModelTaskModeSet(ghost->omObj1->model[0], 0);
    Hu3DModelRemakeStatic(ghost->omObj1->model[0]);
    MBDModelTempAllocFree(ghost);
    MBDModelDispOff(ghost);
    if (level == 2) {
        shadow = MBDModelCreate(0x56, 0);
        MBDModelTempAllocFree(shadow);
        MBDModelDispOff(shadow);
    }
    MBDPartnerMotionLoad(1);
    MBDMotionSet(attackerObj, 0, 2);
    duel10_AttackPosGet(attackerObj, defenderObj, player, &target, &start, 7.0f);
    duel10_CameraStop();
    duel10_PosMoveFaster(defenderObj, player, hitFlags, 3.0f);
    HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, &target, &attackerObj->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &attackerObj->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&target, &ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, &target, &ghost->coords, 3.0f));
    HuPrcChildWait();
    MBDModelDispOff(ghost);
    if (level == 2) {
        HuVecCopy3F(&shadow->coords, &attackerObj->coords);
        MBDModelDispOn(shadow);
        spin = MBDModelMtxSpinCreate(shadow, 0.0f, 30.0f, -1);
        MBDObjJumpStart(shadow, vy = 3.0f, grav = -0.375f);
        MBDModelDispOn(ghost);
        MBDObjJumpStart(ghost, vy, grav);
    }
    MBDPartnerMotionPlay(attackerObj, 0, 2);
    MBDObjJumpStart(attackerObj, level + 1.0f, -(level + 1.0f) / 8.0f);
    if (level == 2) {
        for (i = 0; i < 8; i++) {
            MODEL_ROTY(attackerObj, i * 45.0f);
            HuPrcVSleep();
        }
        MODEL_ROTY(attackerObj, 0.0f);
    } else {
        HuPrcSleep(8);
    }
    attackerObj->velocity.z = 0.0f;
    MBDPartnerMotionPlay(attackerObj, 1, 0);
    if (level == 2) {
        if (spin != NULL) {
            omDelPrcObj(spin);
        }
        MBDModelDispOff(shadow);
        MBDModelDispOff(ghost);
    }
    if (hitFlags & 8) {
        duel10_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 20);
    } else {
        HuPrcSleep(3);
        duel10_ModelShow(spark, &attackerObj->coords);
        HuAudFXPlay(0x25B);
        p = &mid;
        if (hitFlags & 1) {
            HuVecAdd(p, &defenderObj->coords, &attackerObj->coords);
        } else {
            HuVecAdd(p, &player->player_obj->coords, &attackerObj->coords);
        }
        HuVecMulScalar(p, 0.5f, p);
        mid.y += attackerObj->velocity.x;
        duel10_ModelShow(spark, p);
        if (level == 2) {
            MBDModelAnimCreate(0x4B, &mid, NULL, 2.0f);
        }
        MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
        if (hitFlags & 1) {
            MBDCoinScatterCreate(defenderObj, mbdPartnerCoinGain, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
            HuAudFXPlay((mbdPartnerResultF & 8) ? 0x1CE : 0x1CD);
        }
        if (hitFlags & 2) {
            MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
            if (!(hitFlags & 1)) {
                HuAudFXPlay((mbdPartnerResultF & 1) ? 0x1CE : 0x1CD);
            }
        }
    }
    MBDModelMotionWait(attackerObj);
    attackerObj->velocity.z = -(level + 1.0f) / 8.0f;
    MBDObjJumpWait(attackerObj);
    MBDVecDirGet((s32)&attackerObj->coords, (s32)&start, &attackerObj->rot);
    MBDMotionSet(attackerObj, 0, 2);
    HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, &start, &attackerObj->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &attackerObj->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&start, &ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, &start, &ghost->coords, 3.0f));
    HuPrcChildWait();
    MBDMotionSet(attackerObj, -1, 2);
    MBDPartnerPosSet(playerIndex);
    MBDModelKill(spark);
    MBDModelKill(ghost);
    if (level == 2) {
        MBDModelKill(shadow);
    }
    MBDPartnerMotionKillAll();
}

const char duel10_SparkleFile[] = "obj1";

void MBDModelHookSet(Object *, char *, s16);

// Toad attack: Toad walks up, swings his hammer at the defender (winding up twice more at level 2)
// and goes back.
void duel10_ToadAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
    Vec target;
    Vec start;
    GW_PLAYER *player = MBDGetPlayerStruct(enemyIndex);
    Process *process = HuPrcCurrentGet();
    s32 hit[2] = { 0x54, 0x55 };
    s32 eff[2] = { 0x4E, 0x4A };
    Vec mid;
    Object *spark;
    Object *ghost;
    Object *hook;
    Vec *m;

    MBDPartnerMotionLoad(2);
    spark = duel10_PartnerModelCreate(hit[level - 1]);
    ghost = MBDModelCreate(duel10_PartnerGhostModelTbl[level * 4], 0);
    Hu3DModelTaskModeSet(ghost->omObj1->model[0], 0);
    Hu3DModelRemakeStatic(ghost->omObj1->model[0]);
    MBDModelTempAllocFree(ghost);
    MBDModelDispOff(ghost);
    hook = MBDModelCreate(0x3F, 0);
    MBDModelDispOff(hook);
    MBDModelHookSet(attackerObj, "item_hook", hook->omObj1->model[0]);
    MBDMotionSet(attackerObj, 0, 2);
    duel10_AttackPosGet(attackerObj, defenderObj, player, &target, &start, 6.0f);
    duel10_CameraStop();
    duel10_PosMoveFaster((s32)defenderObj, (void *)player, hitFlags, 3.0f);
    HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&target, &attackerObj->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &attackerObj->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&target, (void *)&ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&target, &ghost->coords, 3.0f));
    HuPrcChildWait();
    MBDModelDispOff(ghost);
    MBDModelDispOn(hook);
    if (level == 2) {
        MBDPartnerMotionPlay(attackerObj, 0, 0);
        HuAudFXPlay(0x1D8);
        HuPrcSleep(6);
        Hu3DMotionAttrChange(attackerObj->omObj1->model[0], 0, 4);
        MBDModelMotionStartWait(attackerObj);
        MBDPartnerMotionPlay(attackerObj, 0, 0);
        HuAudFXPlay(0x1D8);
        HuPrcSleep(6);
        Hu3DMotionAttrChange(attackerObj->omObj1->model[0], 0, 4);
        MBDModelMotionStartWait(attackerObj);
    }
    MBDPartnerMotionPlay(attackerObj, 0, 0);
    HuAudFXPlay(0x1D8);
    if (hitFlags & 8) {
        duel10_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 20);
    } else {
        HuPrcSleep(9);
        HuAudFXPlay(0x1D7);
        if (level == 2) {
            HuAudFXPlay(0x1F2);
        }
        m = &mid;
        do {
            if (hitFlags & 1) {
                HuVecAdd(m, &defenderObj->coords, &attackerObj->coords);
            } else {
                HuVecAdd(m, &player->player_obj->coords, &attackerObj->coords);
            }
            HuVecMulScalar(m, 0.5f, m);
            MBDModelFaceCamera(spark);
            duel10_ModelShow(spark, m);
        } while (0);
        MBDModelAnimCreate(eff[level - 1], &mid, NULL, 2.0f);
        MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
        if (hitFlags & 1) {
            MBDCoinScatterCreate(defenderObj, mbdPartnerCoinGain, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
        }
        if (hitFlags & 2) {
            MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
        }
    }
    MBDModelMotionWait(attackerObj);
    MBDModelDispOff(hook);
    MBDVecDirGet((s32)&attackerObj->coords, (s32)&start, (void *)&attackerObj->rot);
    MBDMotionSet(attackerObj, 0, 2);
    HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&start, &attackerObj->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &attackerObj->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&start, (void *)&ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&start, &ghost->coords, 3.0f));
    HuPrcChildWait();
    MBDMotionSet(attackerObj, -1, 2);
    MBDPartnerPosSet(playerIndex);
    MBDModelKill(hook);
    MBDModelKill(spark);
    MBDModelKill(ghost);
    MBDPartnerMotionKillAll();
}

void MBDBackTPLvlSet(s32);

// Bob-omb attack: Bob-omb flashes, walks over to the player and blows up. Level 2 swaps in the
// bomb model 0x27 and adds a second flash.
void duel10_BobOmbAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
    Vec target;
    Vec off;
    s32 eff[2];
    Vec mid;
    GW_PLAYER *player = MBDGetPlayerStruct(enemyIndex);
    Process *process = HuPrcCurrentGet();
    Object *flash = NULL;
    Object *spark;
    Object *ghost;
    Object *old;
    f32 angle;

    eff[0] = 0x4F;
    eff[1] = 0x52;
    spark = duel10_PartnerModelCreate(eff[level - 1]);
    HuVecCopyXYZ(&spark->scale, 2.0f, 2.0f, 2.0f);
    if (level == 2) {
        HuPrcVSleep();
        flash = duel10_PartnerModelCreate(0x5B);
        HuPrcVSleep();
    }
    ghost = MBDModelCreate(duel10_PartnerGhostModelTbl[level * 4], 0);
    Hu3DModelTaskModeSet(ghost->omObj1->model[0], 0);
    Hu3DModelRemakeStatic(ghost->omObj1->model[0]);
    MBDModelTempAllocFree(ghost);
    MBDModelDispOff(ghost);
    MBDPartnerMotionLoad(3);
    if (level == 2) {
        MBDModelDispOff(attackerObj);
        old = attackerObj;
        attackerObj = MBDModelCreate(0x27, 0);
        HuVecCopy3F(&attackerObj->coords, &old->coords);
        HuVecCopy3F(&attackerObj->rot, &old->rot);
    }
    MBDPartnerMotionPlayShift(attackerObj, 0, 0, 5, 2);
    HuAudFXPlay(0x1DC);
    HuPrcSleep(20);
    duel10_CameraStop();
    duel10_PosMoveFaster((s32)defenderObj, (void *)player, hitFlags, 2.0f);
    if (defenderObj != NULL) {
        HuVecCopy3F(&target, &defenderObj->coords);
        MBDVecDirGet((s32)&attackerObj->coords, (s32)&target, (void *)&attackerObj->rot);
        angle = MBDVecAngleGet(&attackerObj->rot) + 180.0f;
        off.x = sindf(angle) * 9.0f;
        off.y = 0.0f;
        off.z = cosdf(angle) * 9.0f;
        HuVecAdd(&target, &target, &off);
        HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&target, &attackerObj->coords, 2.0f));
        MBDModelDispOn(ghost);
        Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
        HuVecCopy3F(&ghost->coords, &attackerObj->coords);
        MBDVecDirGet((s32)&ghost->coords, (s32)&target, (void *)&ghost->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&target, &ghost->coords, 2.0f));
        HuPrcChildWait();
        MBDModelDispOff(ghost);
        HuAudFXPlay(0x256);
        HuVecCopy3F(&target, &player->player_obj->coords);
        MBDVecDirGet((s32)&attackerObj->coords, (s32)&target, (void *)&attackerObj->rot);
        MBDObjJumpStart(attackerObj, 7.5f, -0.825f);
        HuPrcChildLink(process, ((Process * (*)(Vec *, Vec *, Vec *, s32)) MBDPlayerPosMoveCreate)(&attackerObj->coords, &target, &attackerObj->coords, 15));
        HuPrcChildWait();
    } else {
        HuVecCopy3F(&target, &player->player_obj->coords);
        MBDVecDirGet((s32)&attackerObj->coords, (s32)&target, (void *)&attackerObj->rot);
        angle = MBDVecAngleGet(&attackerObj->rot) + 180.0f;
        off.x = sindf(angle) * 6.0f / 2.0f;
        off.y = 0.0f;
        off.z = cosdf(angle) * 6.0f / 2.0f;
        HuVecAdd(&target, &target, &off);
        HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&target, &attackerObj->coords, 2.0f));
        MBDModelDispOn(ghost);
        Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
        HuVecCopy3F(&ghost->coords, &attackerObj->coords);
        MBDVecDirGet((s32)&ghost->coords, (s32)&target, (void *)&ghost->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&target, &ghost->coords, 2.0f));
        HuAudFXPlay(0x256);
        HuPrcChildWait();
        MBDModelDispOff(ghost);
    }
    MBDModelDispOff(attackerObj);
    attackerObj->coords.y += attackerObj->velocity.x;
    HuVecAdd(&mid, &player->player_obj->coords, &attackerObj->coords);
    HuVecMulScalar(&mid, 0.5f, &mid);
    if (level == 2) {
        duel10_ModelShow(flash, &attackerObj->coords);
        Hu3DMotionSpeedSet(flash->omObj1->model[0], 2.0f);
        MBDBackTPLvlSet(0xFF);
        HuPrcVSleep();
        MBDBackTPLvlSet(0x40);
        HuPrcVSleep();
        MBDBackTPLvlSet(0xFF);
        HuPrcVSleep();
        duel10_ModelShow(spark, &mid);
        MBDBackTPLvlSet(0x40);
        HuPrcVSleep();
    }
    if (level == 1) {
        duel10_ModelShow(spark, &mid);
        HuAudFXPlay(0x1DD);
    } else {
        HuAudFXPlay(0x1DE);
    }
    MBDBackTPLvlSet(0xFF);
    HuPrcVSleep();
    MBDBackTPLvlSet(0x40);
    MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
    MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
    HuPrcSleep(30);
    if (level == 2) {
        MBDModelKill(attackerObj);
        MBDModelKill(flash);
    }
    MBDModelKill(ghost);
    MBDModelKill(spark);
    MBDPartnerMotionKillAll();
}


// Whomp attack: only its own animation (twice at level 2); no damage is shown here.
void duel10_WhompAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, s32 defenderObj, s32 hitFlags, s32 level) {
    MBDPartnerMotionLoad(5);
    if (level == 2) {
        HuAudFXPlay(0x25D);
        MBDPartnerMotionPlay(attackerObj, 0, 0);
        MBDModelMotionWait(attackerObj);
    }
    HuAudFXPlay(0x25D);
    MBDPartnerMotionPlay(attackerObj, 0, 0);
    MBDModelMotionWait(attackerObj);
    MBDMotionSet(attackerObj, -1, 2);
    MBDPartnerPosSet(playerIndex);
    MBDPartnerMotionKillAll();
}

#define MODEL_ROTX(o, ang)                                                                                            \
    sincosdf(ang, &HmfModelData[(o)->omObj1->model[0]].mtx[6], &HmfModelData[(o)->omObj1->model[0]].mtx[5]);          \
    HmfModelData[(o)->omObj1->model[0]].mtx[9] = -HmfModelData[(o)->omObj1->model[0]].mtx[6];                         \
    HmfModelData[(o)->omObj1->model[0]].mtx[10] = HmfModelData[(o)->omObj1->model[0]].mtx[5];                         \
    HmfModelData[(o)->omObj1->model[0]].mtx[1] = HmfModelData[(o)->omObj1->model[0]].mtx[2] =                         \
        HmfModelData[(o)->omObj1->model[0]].mtx[3] = HmfModelData[(o)->omObj1->model[0]].mtx[4] =                     \
            HmfModelData[(o)->omObj1->model[0]].mtx[7] = HmfModelData[(o)->omObj1->model[0]].mtx[8] =                 \
                HmfModelData[(o)->omObj1->model[0]].mtx[11] = HmfModelData[(o)->omObj1->model[0]].mtx[12] =           \
                    HmfModelData[(o)->omObj1->model[0]].mtx[13] = HmfModelData[(o)->omObj1->model[0]].mtx[14] = 0.0f; \
    HmfModelData[(o)->omObj1->model[0]].mtx[0] = HmfModelData[(o)->omObj1->model[0]].mtx[15] = 1.0f
#define EBF2C4 ((Process * (*)(Vec *, Vec *, Vec *, s32)) MBDPlayerPosMoveCreate)


// Thwomp attack: Thwomp rises, slams down next to the defender and flattens it. Does nothing
// without a defender.
void duel10_ThwompAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
    Vec target;
    Vec start;
    Vec diff;
    GW_PLAYER *player = MBDGetPlayerStruct(enemyIndex);
    Process *process = HuPrcCurrentGet();
    s32 effect = -1;
    Object *obj;
    Object *dust;
    s32 i;
    f32 vel;
    f32 scale;
    f32 angle;

    if (defenderObj == NULL) {
        HuPrcSleep(20);
        return;
    }
    obj = duel10_PartnerModelCreate(0x55);
    duel10_AttackPosGet(attackerObj, defenderObj, player, &target, &start, 9.0f);
    for (vel = 0.0f; vel <= 20.0f; vel += 2.0f) {
        attackerObj->velocity.x = vel;
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    duel10_CameraStop();
    duel10_PosMoveFaster(defenderObj, player, hitFlags, 3.0f);
    MODEL_ROTX(attackerObj, 20.0f);
    HuVecSubtract(&diff, &target, &attackerObj->coords);
    HuPrcChildLink(process, EBF2C4(&attackerObj->coords, &target, &attackerObj->coords, 10));
    for (i = 20; i > 0; i--) {
        MODEL_ROTX(attackerObj, i);
        HuPrcVSleep();
    }
    MODEL_ROTX(attackerObj, 0.0f);
    HuPrcSleep(5);
    for (vel = 20.0f; vel >= 0.0f; vel -= 10.0f) {
        attackerObj->velocity.x = vel;
        HuPrcVSleep();
    }
    MBDModelBurstPlainCreate(0x5A, 1, &attackerObj->coords, 1.0f, 0);
    HuAudFXPlay(0x1E7);
    HuAudFXPlay(0x1E8);
    HuPrcSleep(10);
    if (defenderObj != NULL) {
        HuPrcSleep(10);
        for (vel = 0.0f; vel <= 24.0f; vel += 2.0f) {
            attackerObj->velocity.x = vel;
            HuPrcVSleep();
        }
        HuVecCopy3F(&target, &defenderObj->coords);
        HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, &target, &attackerObj->coords, 3.0f));
        HuPrcChildWait();
        HuPrcSleep(10);
        if (hitFlags & 8) {
            if (level == 1) {
                duel10_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 0x37);
            } else {
                duel10_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 0x78);
            }
            for (vel = 24.0f; vel >= 0.0f; vel -= 8.0f) {
                attackerObj->velocity.x = vel;
                HuPrcVSleep();
            }
            if (level == 1) {
                HuAudFXPlay(0x1E7);
                HuAudFXPlay(0x1E8);
            } else {
                HuAudFXPlay(0x1E9);
            }
            MBDModelBurstPlainCreate(0x5A, 1, &attackerObj->coords, 1.0f, 0);
        } else {
            for (vel = 24.0f; vel >= 0.0f; vel -= 8.0f) {
                scale = vel / 24.0f;
                attackerObj->velocity.x = vel;
                if (scale > 1.0f) {
                    scale = 1.0f;
                }
                if (scale < 0.1f) {
                    scale = 0.1f;
                }
                HuVecCopyXYZ(&defenderObj->scale, 1.0f, scale, 1.0f);
                HuPrcVSleep();
            }
            HuAudFXPlay((level == 1) ? 0x1F3 : 0x1E9);
            HuVecCopyXYZ(&defenderObj->scale, 1.0f, 0.1f, 1.0f);
            duel10_PartnerModelSet(enemyIndex, 2);
            if (level == 1) {
                MBDModelFaceCamera(obj);
                duel10_ModelShow(obj, &defenderObj->coords);
                MBDModelAnimCreate(0x47, &defenderObj->coords, NULL, 1.0f);
            } else {
                dust = MBDModelCreate(0x5A, 0);
                MBDModelFadeKillCreate(dust);
                HuVecCopy3F(&dust->coords, &attackerObj->coords);
                effect = MBDPtclModelCreate(0xB0023, duel10_SparkleFile);
                MBDPtclModelPosSet(effect, &attackerObj->coords);
            }
        }
        if (level == 1) {
            duel10_CameraMoveStart(10, 1);
            HuPrcSleep(40);
        } else {
            HuPrcChildLink(process, duel10_CameraMoveStart(5, 2));
            HuPrcChildWait();
            for (i = 0; i < 3; i++) {
                for (vel = 0.0f; vel < 9.0f; vel += 3.0f) {
                    attackerObj->velocity.x = vel;
                    HuPrcVSleep();
                }
                for (; vel >= 0.0f; vel -= 4.5f) {
                    attackerObj->velocity.x = vel;
                    HuPrcVSleep();
                }
                if (i == 2) {
                    HuAudFXPlay(0x1F3);
                    MBDModelFaceCamera(obj);
                    duel10_ModelShow(obj, &attackerObj->coords);
                    MBDModelAnimCreate(0x47, &attackerObj->coords, NULL, 1.0f);
                } else {
                    HuAudFXPlay(0x1E9);
                    dust = MBDModelCreate(0x5A, 0);
                    MBDModelFadeKillCreate(dust);
                    HuVecCopy3F(&dust->coords, &attackerObj->coords);
                }
                HuPrcChildLink(process, duel10_CameraMoveStart(5, 2));
                HuPrcChildWait();
            }
            angle = MBDVecAngleGet(&attackerObj->rot);
            for (i = 0; i < 30; i++) {
                attackerObj->rot.x = sindf(angle + sindf(i * 60) * (30 - i));
                attackerObj->rot.z = cosdf(angle + sindf(i * 60) * (30 - i));
                HuPrcVSleep();
            }
            attackerObj->rot.x = sindf(angle);
            attackerObj->rot.z = cosdf(angle);
            HuPrcSleep(10);
        }
    }
    for (vel = 0.0f; vel <= 24.0f; vel += 2.0f) {
        attackerObj->velocity.x = vel;
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    MODEL_ROTX(attackerObj, 20.0f);
    HuVecSubtract(&diff, &start, &attackerObj->coords);
    HuPrcChildLink(process, EBF2C4(&attackerObj->coords, &start, &attackerObj->coords, 20));
    for (i = 20; i > 0; i--) {
        MODEL_ROTX(attackerObj, i);
        HuPrcVSleep();
    }
    MODEL_ROTX(attackerObj, 0.0f);
    HuPrcSleep(5);
    for (vel = 24.0f; vel >= 0.0f; vel -= 6.0f) {
        attackerObj->velocity.x = vel;
        HuPrcVSleep();
    }
    HuAudFXPlay(0x1E7);
    HuAudFXPlay(0x1E8);
    MBDModelBurstPlainCreate(0x5A, 1, &attackerObj->coords, 1.0f, 0);
    MBDPartnerPosSet(playerIndex);
    if (defenderObj != NULL && !(hitFlags & 8)) {
        duel10_PartnerModelSet(enemyIndex, 3);
        for (angle = 1.0f, i = 0; i < 1080; i += 54) {
            HuVecCopyXYZ(&defenderObj->scale, 1.0f, sindf(i) * angle + 1.0f, 1.0f);
            angle -= 0.025f;
            HuPrcVSleep();
        }
        HuVecCopyXYZ(&defenderObj->scale, 1.0f, 1.0f, 1.0f);
        MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
        MBDCoinScatterCreate(defenderObj, -1, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
    }
    MBDModelKill(obj);
    if (effect != -1) {
        while (MBDModelMotionDoneCheck(effect) == 0) {
            HuPrcVSleep();
        }
        MBDPtclModelKill(effect);
    }
}


// Boo fades and grows as it floats into the defender. BooAttackExec uses this for a counterattack.
void duel10_BooMoveExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
    Vec target;
    Vec start;
    Vec diff;
    Vec pos;
    GW_PLAYER *player = MBDGetPlayerStruct(enemyIndex);
    Process *process = HuPrcCurrentGet();
    s32 n;
    s32 i;
    f32 s;

    HuAudFXPlay(0x1F4);
    MBDMotionSet(attackerObj, 0, 2);
    duel10_AttackPosGet(attackerObj, defenderObj, player, &target, &start, 0.0f);
    HuVecSubtract(&diff, &attackerObj->coords, &target);
    duel10_CameraStop();
    duel10_PosMoveFaster((s32)defenderObj, (void *)player, hitFlags, 3.0f);
    target.y -= 5.0f;
    HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&target, &attackerObj->coords, 3.0f));
    n = HuVecGetLength3F(&diff) / 3.0f;
    attackerObj->flags |= 1;
    if (hitFlags & 8) {
        duel10_PartnerHopCreate((s32)player, (s32)defenderObj, HuVecGetLength3F(&diff) / 3.0f, 20);
        for (i = 0; i < n; i++) {
            Hu3DModelTPLvlSet(attackerObj->omObj1->model[0], 255 - i * 128 / n);
            s = 2.0f * i / n + 1.0f;
            HuVecCopyXYZ(&attackerObj->scale, s, s, s);
            HuPrcVSleep();
        }
        for (i = 128; i >= 0; i -= 10) {
            Hu3DModelTPLvlSet(attackerObj->omObj1->model[0], i);
            HuPrcVSleep();
        }
        Hu3DModelTPLvlSet(attackerObj->omObj1->model[0], 0);
    } else {
        for (i = 0; i < n; i++) {
            Hu3DModelTPLvlSet(attackerObj->omObj1->model[0], 255 - i * 128 / 10);
            s = 2.0f * i / n + 1.0f;
            HuVecCopyXYZ(&attackerObj->scale, s, s, s);
            HuPrcVSleep();
        }
        HuVecCopy3F(&pos, &attackerObj->coords);
        pos.y += 10.0f;
        MBDModelAnimCreate(0x44, &pos, NULL, 1.0f);
        HuPrcSleep(10);
        MBDModelAnimCreate(0x44, &pos, NULL, 1.0f);
        HuPrcSleep(12);
        for (i = 128; i >= 0; i -= 10) {
            Hu3DModelTPLvlSet(attackerObj->omObj1->model[0], i);
            HuPrcVSleep();
        }
        Hu3DModelTPLvlSet(attackerObj->omObj1->model[0], 0);
        MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
        if (hitFlags & 1) {
            MBDCoinScatterCreate(defenderObj, mbdPartnerCoinGain, 1, mbdPartnerAttackedF & 8, mbdPartnerResultId2);
        }
        if (hitFlags & 2) {
            MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerAttackedF & 1, -1);
        }
    }
    if (!(mbdPartnerResultF & 0x10)) {
        MBDPartnerPosSet(playerIndex);
        HuVecCopyXYZ(&attackerObj->scale, 1.0f, 1.0f, 1.0f);
        for (i = 0; i < 256; i += 10) {
            Hu3DModelTPLvlSet(attackerObj->omObj1->model[0], i);
            HuPrcVSleep();
        }
        Hu3DModelTPLvlSet(attackerObj->omObj1->model[0], 255);
    }
}

#define SHARED_POS (*(Vec *)&mbdSavedPlayerPos)
#define SET_ALPHA(o, a)                                         \
    Hu3DModelTPLvlSet((o)->omObj1->model[0], alpha = (u8)(a)); \
    Hu3DModelTPLvlSet((o)->omObj2->model[0], alpha)
#define EBF2C4 ((Process * (*)(Vec *, Vec *, Vec *, s32)) MBDPlayerPosMoveCreate)
#define F06260P ((Process * (*)(Object *, GW_PLAYER *, s32, f32)) duel10_PosMoveFaster)


// Boo attack: Boo vanishes, reappears beside the defender and lunges. At level 2 it circles first
// and hits twice.
void duel10_BooAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
    Vec back;
    Vec start;
    Vec target;
    Vec rot;
    Vec mid;
    Vec *p;
    GW_PLAYER *player = MBDGetPlayerStruct(enemyIndex);
    Process *process = HuPrcCurrentGet();
    s32 sound = -1;
    s32 i;
    s32 alpha;
    f32 base;
    s32 angle;

    if (level & 0x10) {
        duel10_BooMoveExec(playerIndex, enemyIndex, attackerObj, defenderObj, hitFlags, 1);
        return;
    }
    level &= ~0x10;
    MBDMotionSet(attackerObj, 0, 2);
    duel10_AttackPosGet(attackerObj, defenderObj, player, &target, &start, 6.0f);
    duel10_AttackPosGet(attackerObj, defenderObj, player, &back, &start, 8.0f);
    duel10_CameraStop();
    for (i = 0; i < 10; i++) {
        SET_ALPHA(attackerObj, ~(i * 255 / 10));
        HuPrcVSleep();
    }
    Hu3DModelTPLvlSet(attackerObj->omObj1->model[0], 0);
    Hu3DModelTPLvlSet(attackerObj->omObj2->model[0], 0);
    HuPrcChildLink(process, F06260P(defenderObj, player, hitFlags, 3.0f));
    HuPrcChildWait();
    if (level == 2) {
        sound = HuAudFXPlay(0x1DF);
        MBDVecDirGet((s32)&mbdSavedPlayerPos, (s32)&attackerObj->coords, &rot);
        base = MBDVecAngleGet(&rot);
        angle = base + 90.0f;
        HuVecCopyXYZ(&attackerObj->coords, SHARED_POS.x + sindf(angle) * 8.0f, SHARED_POS.y, SHARED_POS.z + cosdf(angle) * 8.0f);
        MBDVecDirGet((s32)&attackerObj->coords, (s32)&mbdSavedPlayerPos, &attackerObj->rot);
        for (i = 0; i <= 128; i += 20) {
            SET_ALPHA(attackerObj, i);
            HuPrcVSleep();
        }
        HuAudFXPlay(0x257);
        for (i = 128; i >= 0; i -= 20) {
            SET_ALPHA(attackerObj, i);
            HuPrcVSleep();
        }
        Hu3DModelTPLvlSet(attackerObj->omObj1->model[0], 0);
        Hu3DModelTPLvlSet(attackerObj->omObj2->model[0], 0);
        HuPrcVSleep();
        angle = base + -90.0f;
        HuVecCopyXYZ(&attackerObj->coords, SHARED_POS.x + sindf(angle) * 8.0f, SHARED_POS.y, SHARED_POS.z + cosdf(angle) * 8.0f);
        MBDVecDirGet((s32)&attackerObj->coords, (s32)&mbdSavedPlayerPos, &attackerObj->rot);
        for (i = 0; i <= 128; i += 20) {
            SET_ALPHA(attackerObj, i);
            HuPrcVSleep();
        }
        HuAudFXPlay(0x257);
        for (i = 128; i >= 0; i -= 20) {
            SET_ALPHA(attackerObj, i);
            HuPrcVSleep();
        }
        Hu3DModelTPLvlSet(attackerObj->omObj1->model[0], 0);
        Hu3DModelTPLvlSet(attackerObj->omObj2->model[0], 0);
        HuPrcVSleep();
    }
    HuVecCopy3F(&attackerObj->coords, &back);
    MBDVecDirGet((s32)&attackerObj->coords, (s32)&mbdSavedPlayerPos, &attackerObj->rot);
    for (i = 0; i < 255; i += 10) {
        SET_ALPHA(attackerObj, i);
        HuPrcVSleep();
        if (i == 160) {
            if (sound != -1) {
                HuAudFXStop((s16)sound);
            }
            HuAudFXPlay(0x257);
        }
    }
    Hu3DModelTPLvlSet(attackerObj->omObj1->model[0], 255);
    Hu3DModelTPLvlSet(attackerObj->omObj2->model[0], 255);
    HuPrcSleep((level == 1) ? 10 : 3);
    HuPrcChildLink(process, EBF2C4(&attackerObj->coords, &target, &attackerObj->coords, 3));
    if (hitFlags & 8) {
        if (level == 1) {
            duel10_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 20);
        } else {
            duel10_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 40);
        }
        HuPrcChildWait();
        if (level == 2) {
            HuPrcChildLink(process, EBF2C4(&attackerObj->coords, &back, &attackerObj->coords, 10));
            HuPrcChildWait();
            HuPrcSleep(5);
            HuPrcChildLink(process, EBF2C4(&attackerObj->coords, &target, &attackerObj->coords, 3));
            HuPrcChildWait();
        }
    } else {
        HuPrcChildWait();
        p = &mid;
        if (hitFlags & 1) {
            HuVecAdd(p, &defenderObj->coords, &attackerObj->coords);
        } else {
            HuVecAdd(p, &player->player_obj->coords, &attackerObj->coords);
        }
        HuVecMulScalar(p, 0.5f, p);
        mid.y += 3.0f;
        MBDModelAnimCreate(0x59, &mid, NULL, 1.0f);
        HuAudFXPlay(0x1E0);
        if (level == 2) {
            HuPrcChildLink(process, EBF2C4(&attackerObj->coords, &back, &attackerObj->coords, 10));
            HuPrcChildWait();
            HuPrcSleep(5);
            HuPrcChildLink(process, EBF2C4(&attackerObj->coords, &target, &attackerObj->coords, 3));
            HuPrcChildWait();
            MBDModelAnimCreate(0x59, &mid, NULL, 1.0f);
            HuAudFXPlay(0x1E0);
        }
        MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
        if (hitFlags & 1) {
            MBDCoinScatterCreate(defenderObj, mbdPartnerCoinGain, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
            HuAudFXPlay((mbdPartnerResultF & 8) ? 0x1CE : 0x1CD);
        }
        if (hitFlags & 2) {
            MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
            if (!(hitFlags & 1)) {
                HuAudFXPlay((mbdPartnerResultF & 1) ? 0x1CE : 0x1CD);
            }
        }
    }
    HuPrcChildLink(process, EBF2C4(&attackerObj->coords, &back, &attackerObj->coords, 10));
    HuPrcChildWait();
    for (i = 0; i < 10; i++) {
        SET_ALPHA(attackerObj, ~(i * 255 / 10));
        HuPrcVSleep();
    }
    Hu3DModelTPLvlSet(attackerObj->omObj1->model[0], 0);
    Hu3DModelTPLvlSet(attackerObj->omObj2->model[0], 0);
    MBDPartnerPosSet(playerIndex);
    for (i = 0; i < 256; i += 10) {
        SET_ALPHA(attackerObj, i);
        HuPrcVSleep();
    }
    Hu3DModelTPLvlSet(attackerObj->omObj1->model[0], 255);
    Hu3DModelTPLvlSet(attackerObj->omObj2->model[0], 255);
}

#define EBF2C4 ((Process * (*)(Vec *, Vec *, Vec *, s32)) MBDPlayerPosMoveCreate)
#define F062C0 ((void (*)(Object *, GW_PLAYER *, s32, s32))duel10_PosTurnMove)


// Mr. Blizzard attack: throw a snowball. At level 2 a bigger one that bursts into 16 pieces.
void duel10_MrBlizzardAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
    Vec target;
    Vec rnd;
    Object *bits[16];
    Vec hit;
    Vec from;
    Vec dir;
    GW_PLAYER *player = MBDGetPlayerStruct(enemyIndex);
    Process *process = HuPrcCurrentGet();
    Object *spark2 = NULL;
    Object *spark;
    Object *ball;
    s32 i;
    s32 n;
    Vec *p;

    MBDPartnerMotionLoad(10);
    if (level == 2) {
        spark2 = duel10_PartnerModelCreate(0x51);
        HuVecCopyXYZ(&spark2->scale, 2.0f, 2.0f, 2.0f);
        HuPrcVSleep();
    }
    spark = duel10_PartnerModelCreate(0x4C);
    HuVecCopyXYZ(&spark->scale, 2.0f, 2.0f, 2.0f);
    HuPrcVSleep();
    if (defenderObj != NULL) {
        HuVecCopy3F(&target, &defenderObj->coords);
    } else {
        HuVecCopy3F(&target, &player->player_obj->coords);
    }
    MBDVecDirGet((s32)&attackerObj->coords, (s32)&target, &attackerObj->rot);
    ball = MBDModelCreate(0x57, 0);
    MBDModelDispOff(ball);
    HuVecCopy3F(&ball->coords, &attackerObj->coords);
    ball->coords.y += 5.0f;
    target.y += 5.0f;
    if (level == 2) {
        HuVecCopyXYZ(&ball->scale, 2.0f, 2.0f, 2.0f);
        for (i = 0; i < 16; i++) {
            bits[i] = MBDModelLinkCreate(ball);
            HuVecCopy3F(&bits[i]->coords, &ball->coords);
            MBDModelDispOff(bits[i]);
            HuVecCopyXYZ(&bits[i]->scale, 0.5f, 0.5f, 0.5f);
        }
    }
    MBDPartnerMotionPlay(attackerObj, 0, 0);
    HuPrcSleep(20);
    MBDModelDispOn(ball);
    MBDObjJumpStart(ball, 3.0f, -0.18f);
    HuPrcChildLink(process, EBF2C4(&ball->coords, &target, &ball->coords, 30));
    if (level == 2) {
        for (i = 0; i < 16; i++) {
            HuVecCopy3F(&rnd, &target);
            rnd.x += MBDRand(100.0f) / 15.0f - 3.3f;
            rnd.y += MBDRand(100.0f) / 15.0f - 3.3f;
            rnd.z += MBDRand(100.0f) / 15.0f - 3.3f;
            MBDObjJumpStart(bits[i], 3.0f, -0.18f);
            HuPrcChildLink(process, EBF2C4(&bits[i]->coords, &rnd, &bits[i]->coords, 30));
        }
    }
    HuAudFXPlay(0x1E1);
    duel10_CameraStop();
    F062C0(defenderObj, player, hitFlags, 30);
    if (hitFlags & 8) {
        HuVecCopy3F(&hit, &defenderObj->coords);
        hit.y += 5.0f;
        duel10_PartnerHopCreate((s32)player, (s32)defenderObj, 25, 40);
        if (level == 1) {
            HuPrcSleep(32);
        } else {
            HuPrcSleep(20);
            MBDModelDispOff(ball);
            HuVecCopy3F(&from, &ball->coords);
            from.y += ball->velocity.x;
            HuVecSubtract(&dir, &defenderObj->coords, &from);
            HuVecMulScalar(&dir, 0.05f, &dir);
            MBDModelAnimCreateSpeed(0x4E, &from, &dir, 1.5f, 0, 2.4f);
            for (i = 0; i < 16; i++) {
                MBDModelDispOn(bits[i]);
                bits[i]->velocity.z = MBDRand(100.0f) / 1000.0f + -0.18f - 0.05f;
                bits[i]->velocity.y += MBDRand(100.0f) / 100.0f;
            }
            HuAudFXPlay(0x1E2);
            HuPrcChildWait();
        }
        duel10_ModelShow(spark, &hit);
        if (level == 2) {
            duel10_ModelShow(spark2, &hit);
        }
    } else {
        if (level != 1) {
            HuPrcSleep(20);
            MBDModelDispOff(ball);
            HuVecCopy3F(&hit, &ball->coords);
            hit.y += ball->velocity.x;
            if (hitFlags & 1) {
                p = &dir;
                HuVecSubtract(p, &defenderObj->coords, &hit);
            } else {
                p = &dir;
                HuVecSubtract(p, &player->player_obj->coords, &hit);
            }
            HuVecMulScalar(p, 0.05f, p);
            MBDModelAnimCreateSpeed(0x4E, &hit, &dir, 1.5f, 0, 2.4f);
            for (i = 0; i < 16; i++) {
                MBDModelDispOn(bits[i]);
                bits[i]->velocity.z = MBDRand(100.0f) / 1000.0f + -0.18f - 0.05f;
                bits[i]->velocity.y += MBDRand(100.0f) / 100.0f;
            }
            HuAudFXPlay(0x1E2);
        }
        HuPrcChildWait();
        if (hitFlags & 1) {
            HuVecCopy3F(&hit, &defenderObj->coords);
        } else {
            HuVecCopy3F(&hit, &player->player_obj->coords);
        }
        hit.y += 5.0f;
        duel10_ModelShow(spark, &hit);
        if (level == 2) {
            duel10_ModelShow(spark2, &hit);
        }
        MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
        if (hitFlags & 1) {
            MBDCoinScatterCreate(defenderObj, mbdPartnerCoinGain, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
            HuAudFXPlay((mbdPartnerResultF & 8) ? 0x1CE : 0x1CD);
        }
        if (hitFlags & 2) {
            MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
            if (!(hitFlags & 1)) {
                HuAudFXPlay((mbdPartnerResultF & 1) ? 0x1CE : 0x1CD);
            }
        }
    }
    if (level == 2) {
        while (1) {
            for (n = 0, i = 0; i < 16; i++) {
                if (MBDObjJumpCheck(bits[i]) == 0) {
                    n++;
                    MBDModelDispOff(bits[i]);
                }
            }
            if (i == n) {
                break;
            }
            HuPrcVSleep();
        }
        for (i = 0; i < 16; i++) {
            MBDModelKill(bits[i]);
        }
    }
    MBDModelKill(ball);
    MBDMotionSet(attackerObj, -1, 2);
    MBDPartnerPosSet(playerIndex);
    HuPrcSleep(30);
    MBDModelKill(spark);
    if (level == 2) {
        MBDModelKill(spark2);
    }
    MBDPartnerMotionKillAll();
}

extern char duel10_MapModelFiles[];


// Smoke effect as something appears.
void duel10_SmokeAppearExec(Object *obj, s32 swapF) {
    Object *model;
    f32 scale;
    f32 angle;

    if (swapF != 0) {
        duel10_BankModel = MBDModelCreate(8, (s32)duel10_MapModelFiles);
        MBDModelTempAllocFree(duel10_BankModel);
        MBDModelDispOff(duel10_BankModel);
    } else {
        HuPrcSleep(3);
    }
    model = MBDModelCreate(0x21, 0);
    Hu3DModelAttrChange(model->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(model->omObj1->model[0], 0x800);
    Hu3DModelRemakeStatic(model->omObj1->model[0]);
    HuVecCopy3F(&model->coords, &obj->coords);
    model->coords.y += 5.0f;
    HuAudFXPlay(0x1E3);

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale = (f32)((f64)scale + 1.0)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    if (swapF != 0) {
        HuVecCopy3F(&duel10_BankModel->coords, &obj->coords);
        HuVecCopy3F(&duel10_BankModel->rot, &obj->rot);
        MBDModelDispOn(duel10_BankModel);
        MBDModelDispOff(obj);
    }

    for (; scale >= 1.0f; scale = (f32)((f64)scale - 1.0)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBDModelKill(model);
}


// Smoke effect as something vanishes.
void duel10_SmokeVanishExec(Object *obj) {
    Object *model;
    f32 scale;
    f32 angle;

    model = MBDModelCreate(0x21, 0);
    Hu3DModelAttrChange(model->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(model->omObj1->model[0], 0x800);
    Hu3DModelRemakeStatic(model->omObj1->model[0]);
    HuVecCopy3F(&model->coords, &duel10_BankModel->coords);
    model->coords.y += 5.0f;
    if (GwSystem.current_board_index == 6) {
        HuAudFXPlay(0x1E3);
    }

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale = (f32)((f64)scale + 1.0)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    HuVecCopy3F(&obj->coords, &duel10_BankModel->coords);
    HuVecCopy3F(&obj->rot, &duel10_BankModel->rot);
    MBDModelKill(duel10_BankModel);
    MBDModelDispOn(obj);
    obj->flags &= 0xFFFE;

    for (; scale >= 1.0f; scale = (f32)((f64)scale - 1.0)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBDModelKill(model);
}

typedef struct DuelSmokeWork {
    /* 0x000 */ Vec pos[16];
    /* 0x0C0 */ Vec vel[16];
    /* 0x180 */ s16 active[16];
    /* 0x1A0 */ s16 sfx[16];
    /* 0x1C0 */ s16 model[16];
    /* 0x1E0 */ s16 delay;
    /* 0x1E4 */ f32 timer[16];
    /* 0x224 */ f32 scale[16];
} DuelSmokeWork;
void HmfSprAttrChange(s16, s32, s32);
void duel10_PieceEmit(omObjData *);
typedef struct SprModelEntry {
    /* 0x00 */ u16 model;
    /* 0x02 */ u8 pad[0x22];
} SprModelEntry;
extern SprModelEntry *HmfSprData;
s16 HmfSprModelLink(s16, s32);
void HmfSprAlphaSet(s16, s32);
void HmfSprColorSet(s16, s32, s32, s32);

// Create the pieces of a particle effect.
void duel10_PieceCreate(void) {
    DuelSmokeWork *w;
    void *data;
    s32 i;

    HmfSprInit(0x1A);
    duel10_PieceObj = omAddObj(500, 0, 0, -1, duel10_PieceEmit);
    w = duel10_PieceObj->data = HuMemAllocTag(sizeof(DuelSmokeWork), 0x7918);
    data = DataRead(0xB0047);
    for (i = 0; i < 16; i++) {
        if (i == 0) {
            w->sfx[i] = HmfSprModelCreate(data, 0x1A0D, 8);
        } else {
            w->sfx[i] = HmfSprModelLink(w->sfx[0], 8);
        }
        HmfSprAttrChange(w->sfx[i], 6, 0x180);
        w->model[i] = HmfSprData[w->sfx[i]].model;
        HmfSprColorSet(w->sfx[i], 0xFF, 0x40, 8);
        HmfSprAlphaSet(w->sfx[i], 200);
        Hu3DModelObjAllAttrChange(w->model[i], 0x70000000, 0x70000000);
    }
    DataClose(data);
    for (i = 0; i < 16; i++) {
        w->active[i] = 0;
    }
    duel10_PieceObj->work[0] = 0;
    w->delay = 0;
}

void HmfSprRestart(s16);
void MBDVecNormalize(Vec *);

// Move the pieces and start new ones.
void duel10_PieceEmit(omObjData *obj) {
    DuelSmokeWork *w = obj->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (w->active[i] != 0) {
            w->pos[i].x += w->vel[i].x;
            w->pos[i].y += w->vel[i].y;
            w->pos[i].z += w->vel[i].z;
            if (w->pos[i].y < 0.0f) {
                w->pos[i].y = 0.0f;
            }
            Hu3DModelPosSet(w->model[i], w->pos[i].x, w->pos[i].y, w->pos[i].z);
            w->timer[i] -= 2.0f;
            if (w->timer[i] <= 0.0f) {
                w->active[i] = 0;
                Hu3DModelAttrChange(w->model[i], 4, 4);
                HmfSprAttrChange(w->sfx[i], 0, 0x80);
            }
            w->scale[i] += 0.02f;
            if (w->scale[i] >= 3.0f) {
                w->scale[i] = 3.0f;
            }
            Hu3DModelScaleSet(w->model[i], w->scale[i], w->scale[i], w->scale[i]);
        }
    }
    if (obj->work[0] == 1) {
        if (w->delay == 0) {
            for (i = 0; i < 16; i++) {
                if (w->active[i] == 0) {
                    break;
                }
            }
            if (i != 16) {
                w->active[i] = 1;
                w->delay = 1;
                w->vel[i].x = duel10_BankModel->rot.x;
                w->vel[i].y = -0.8f;
                w->vel[i].z = duel10_BankModel->rot.z;
                MBDVecNormalize(&w->vel[i]);
                w->vel[i].x = 2.0f * w->vel[i].x;
                w->vel[i].y = 2.0f * w->vel[i].y;
                w->vel[i].z = 2.0f * w->vel[i].z;
                w->pos[i].x = duel10_BankModel->rot.x * 10.0f + duel10_BankModel->coords.x;
                w->pos[i].z = duel10_BankModel->rot.z * 10.0f + duel10_BankModel->coords.z;
                w->pos[i].y = duel10_BankModel->coords.y + 6.0f;
                w->timer[i] = 15.0f;
                w->scale[i] = 0.1f;
                Hu3DModelAttrChange(w->model[i], 4, 0);
                HmfSprRestart(w->sfx[i]);
                Hu3DModelPosSet(w->model[i], w->pos[i].x, w->pos[i].y, w->pos[i].z);
                Hu3DModelScaleSet(w->model[i], w->scale[i], w->scale[i], w->scale[i]);
                Hu3DModelCameraSet(w->model[i], 1);
            }
        } else {
            w->delay--;
        }
    }
}


// Returns 1 while any of the 16 pieces is still moving.
s32 duel10_PieceActiveCheck(void) {
    DuelObjWork *work = duel10_PieceObj->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (work->unk_180[i] != 0) {
            return 1;
        }
    }
    return 0;
}


// Remove the pieces.
void duel10_PieceKill(void) {
    DuelObjWork *work = duel10_PieceObj->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        HmfSprKill(work->unk_1A0[i]);
    }
    omDelObj(duel10_PieceObj);
    HmfSprClose();
}


// Start sending out new pieces.
void duel10_PieceEmitOn(void) {
    duel10_PieceObj->work[0] = 1;
}


// Stop sending out new pieces. Those already out finish their flight.
void duel10_PieceEmitOff(void) {
    duel10_PieceObj->work[0] = 0;
}


// Baby Bowser attack: a Bowser figure (model 8) takes his place behind a puff of smoke and
// attacks. With no hit flags the attack misses.
void duel10_BabyBowserAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
    Vec target;
    Vec pos;
    Vec off;
    Vec rot;
    Vec mid;
    GW_PLAYER *player = MBDGetPlayerStruct(enemyIndex);
    Process *process = HuPrcCurrentGet();
    s32 effect = -1;
    Object *ghost;
    f32 ang;
    Vec *p;

    MBDPartnerMotionLoad(11);
    if (hitFlags != 0) {
        ghost = MBDModelCreate(duel10_PartnerGhostModelTbl[level * 4], 0);
        Hu3DModelTaskModeSet(ghost->omObj1->model[0], 0);
        Hu3DModelRemakeStatic(ghost->omObj1->model[0]);
        MBDModelTempAllocFree(ghost);
        MBDModelDispOff(ghost);
        MBDPartnerMotionPlay(attackerObj, 0, 0);
        MBDModelMotionWait(attackerObj);
        duel10_SmokeAppearExec(attackerObj, 1);
        HuAudFXPlay(0x29C);
        MBDMotionSet(duel10_BankModel, 0, 2);
        HuVecCopy3F(&pos, &duel10_BankModel->coords);
        HuVecCopy3F(&rot, &duel10_BankModel->rot);
        if (defenderObj != NULL) {
            HuVecCopy3F(&target, &defenderObj->coords);
        } else {
            HuVecCopy3F(&target, &player->player_obj->coords);
        }
        MBDVecDirGet((s32)&duel10_BankModel->coords, (s32)&target, &duel10_BankModel->rot);
        ang = MBDVecAngleGet(&duel10_BankModel->rot) + 180.0f;
        if (level == 1) {
            off.x = sindf(ang) * 6.0f * 2.5f;
            off.y = 0.0f;
            off.z = cosdf(ang) * 6.0f * 2.5f;
        } else {
            off.x = sindf(ang) * 6.0f * 3.0f;
            off.y = 0.0f;
            off.z = cosdf(ang) * 6.0f * 3.0f;
        }
        HuVecAdd(&target, &target, &off);
        HuPrcChildLink(process, MBDPosMoveCreate(&duel10_BankModel->coords, &target, &duel10_BankModel->coords, 0.5f));
        duel10_CameraStop();
        duel10_PosMoveFaster(defenderObj, player, hitFlags, 0.8f);
        MBDModelDispOn(ghost);
        Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
        HuVecCopy3F(&ghost->coords, &duel10_BankModel->coords);
        MBDVecDirGet((s32)&ghost->coords, (s32)&target, &ghost->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, &target, &ghost->coords, 0.5f));
        HuPrcChildWait();
        MBDModelDispOff(ghost);
        if (level == 1) {
            MBDMotionSet(duel10_BankModel, 3, 0);
            if (hitFlags & 8) {
                duel10_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 50);
            } else {
                HuPrcSleep(8);
                p = &mid;
                if (hitFlags & 1) {
                    HuVecAdd(p, &defenderObj->coords, &duel10_BankModel->coords);
                } else {
                    HuVecAdd(p, &player->player_obj->coords, &duel10_BankModel->coords);
                }
                HuVecMulScalar(p, 0.5f, p);
                mid.y += 5.0f;
                effect = MBDPtclModelCreate(0xB0025, duel10_SparkleFile);
                MBDPtclModelPosSet(effect, &mid);
                MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
                if (hitFlags & 1) {
                    MBDCoinScatterCreate(defenderObj, mbdPartnerCoinGain, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
                    HuAudFXPlay((mbdPartnerResultF & 8) ? 0x1CE : 0x1CD);
                }
                if (hitFlags & 2) {
                    MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
                    if (!(hitFlags & 1)) {
                        HuAudFXPlay((mbdPartnerResultF & 1) ? 0x1CE : 0x1CD);
                    }
                }
            }
            MBDModelMotionWait(duel10_BankModel);
            MBDMotionSet(duel10_BankModel, -1, 2);
            HuPrcSleep(20);
        } else {
            MBDMotionSet(duel10_BankModel, 1, 0);
            HuPrcSleep(30);
            duel10_PieceCreate();
            duel10_PieceEmitOn();
            HuAudFXPlay(0x1E4);
            if (hitFlags & 8) {
                duel10_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 50);
            }
            MBDModelMotionWait(duel10_BankModel);
            MBDMotionSet(duel10_BankModel, 2, 2);
            if (!(hitFlags & 8)) {
                MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
                if (hitFlags & 1) {
                    MBDCoinScatterCreate(defenderObj, mbdPartnerCoinGain, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
                }
                if (hitFlags & 2) {
                    MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
                }
            }
            HuPrcSleep(30);
            duel10_PieceEmitOff();
            while ((s16)duel10_PieceActiveCheck() != 0) {
                HuPrcVSleep();
            }
            MBDMotionShiftSet(duel10_BankModel, -1, 0, 5, 2);
            HuPrcSleep(10);
            duel10_PieceKill();
        }
        duel10_SmokeVanishExec(attackerObj);
        MBDVecDirGet((s32)&attackerObj->coords, (s32)&pos, &attackerObj->rot);
        MBDMotionSet(attackerObj, 0, 2);
        HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, &pos, &attackerObj->coords, 3.0f));
        MBDModelDispOn(ghost);
        Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
        HuVecCopy3F(&ghost->coords, &attackerObj->coords);
        MBDVecDirGet((s32)&ghost->coords, (s32)&pos, &ghost->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, &pos, &ghost->coords, 3.0f));
        HuPrcChildWait();
        MBDMotionSet(attackerObj, -1, 2);
        MBDPartnerPosSet(playerIndex);
        MBDModelKill(ghost);
        if (level == 1) {
            if (effect != -1) {
                while (MBDModelMotionDoneCheck(effect) == 0) {
                    HuPrcVSleep();
                }
                MBDPtclModelKill(effect);
            }
        }
    } else {
        MBDPartnerMotionPlay(attackerObj, 0, 0);
        MBDModelMotionWait(attackerObj);
        duel10_SmokeAppearExec(attackerObj, 0);
        HuAudFXPlay(0x2A0);
        duel10_MissSprCreate(attackerObj);
        HuPrcSleep(10);
        MBDPartnerMotionPlay(attackerObj, 1, 0);
        MBDModelMotionWait(attackerObj);
        MBDMotionSet(attackerObj, -1, 2);
    }
    MBDPartnerMotionKillAll();
}

#define PARTNER_HIT(o, n, bit)                                                       \
    HuAudFXPlay((mbdPartnerResultF & bit) ? 0x1CE : 0x1E5);                         \
    spin[n] = MBDModelMtxSpinCreate(o, MBDVecAngleGet(&(o)->rot), 50.0f, -1); \
    MBDObjJumpStart(o, 7.0f, -0.4f);                                           \
    hit[n] = -1;                                                                     \
    HuVecCopy3F(&fxPos, &(o)->coords);                                               \
    fxPos.y += 5.0f;                                                                 \
    MBDModelAnimCreate(0x4A, &fxPos, NULL, 1.5f)
#define PARTNER_HIT2(o, n)                                                           \
    spin[n] = MBDModelMtxSpinCreate(o, MBDVecAngleGet(&(o)->rot), 50.0f, -1); \
    MBDObjJumpStart(o, 7.0f, -0.4f);                                           \
    HuVecCopy3F(&fxPos, &(o)->coords);                                               \
    fxPos.y += 5.0f;                                                                 \
    MBDModelAnimCreate(0x4A, &fxPos, NULL, 1.5f)
#define PARTNER_RESET(o, n)                                                                                           \
    sincosdf(0.0f, &HmfModelData[(o)->omObj1->model[0]].mtx[8], &HmfModelData[(o)->omObj1->model[0]].mtx[10]);        \
    HmfModelData[(o)->omObj1->model[0]].mtx[2] = -HmfModelData[(o)->omObj1->model[0]].mtx[8];                         \
    HmfModelData[(o)->omObj1->model[0]].mtx[0] = HmfModelData[(o)->omObj1->model[0]].mtx[10];                         \
    HmfModelData[(o)->omObj1->model[0]].mtx[1] = HmfModelData[(o)->omObj1->model[0]].mtx[3] =                         \
        HmfModelData[(o)->omObj1->model[0]].mtx[4] = HmfModelData[(o)->omObj1->model[0]].mtx[6] =                     \
            HmfModelData[(o)->omObj1->model[0]].mtx[7] = HmfModelData[(o)->omObj1->model[0]].mtx[9] =                 \
                HmfModelData[(o)->omObj1->model[0]].mtx[11] = HmfModelData[(o)->omObj1->model[0]].mtx[12] =           \
                    HmfModelData[(o)->omObj1->model[0]].mtx[13] = HmfModelData[(o)->omObj1->model[0]].mtx[14] = 0.0f; \
    HmfModelData[(o)->omObj1->model[0]].mtx[5] = HmfModelData[(o)->omObj1->model[0]].mtx[15] = 1.0f;                  \
    omDelPrcObj(spin[n]);                                                                                             \
    spin[n] = NULL


// Chain Chomp attack: level 1 charges through the player and both partners; level 2 grows huge and
// stomps them flat.
void duel10_ChompAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
    GW_PLAYER *player = MBDGetPlayerStruct(enemyIndex);
    Process *process = HuPrcCurrentGet();
    Object *front = NULL;
    Object *back = NULL;
    s32 frontNo = -1;
    s32 backNo = -1;
    Vec target;
    Vec start;
    Vec diff;
    s32 hit[3] = { -1, -1, -1 };
    Process *spin[3] = { NULL, NULL, NULL };
    Vec fxPos;
    Object *obj;
    s32 i;
    f32 scale;
    f32 size;
    f32 amp;

    MBDPartnerMotionLoad(8);
    obj = MBDModelCreate(duel10_PartnerGhostModelTbl[level * 4], 0);
    Hu3DModelTaskModeSet(obj->omObj1->model[0], 0);
    Hu3DModelRemakeStatic(obj->omObj1->model[0]);
    MBDModelTempAllocFree(obj);
    MBDModelDispOff(obj);
    HuVecCopy3F(&start, &attackerObj->coords);
    HuVecCopy3F(&target, &player->player_obj->coords);
    MBDVecDirGet((s32)&attackerObj->coords, (s32)&target, &attackerObj->rot);
    HuVecSubtract(&diff, &attackerObj->coords, &player->player_obj->coords);
    hit[0] = HuVecGetLength3F(&diff) / 7.0f - 1.0f;
    if (hit[0] < 0) {
        hit[0] = 0;
    }
    if (player->stats.partners.frontID != -1) {
        front = MBDGetPlayerPartnerRef(enemyIndex, 0);
        frontNo = GwPlayer[enemyIndex].stats.partners.frontID;
        HuVecSubtract(&diff, &attackerObj->coords, &front->coords);
        hit[1] = HuVecGetLength3F(&diff) / 7.0f - 1.0f;
        if (hit[1] < 0) {
            hit[1] = 0;
        }
    }
    if (player->stats.partners.backID != -1) {
        back = MBDGetPlayerPartnerRef(enemyIndex, 1);
        backNo = GwPlayer[enemyIndex].stats.partners.backID;
        HuVecSubtract(&diff, &attackerObj->coords, &back->coords);
        hit[2] = HuVecGetLength3F(&diff) / 7.0f - 1.0f;
        if (hit[2] < 0) {
            hit[2] = 0;
        }
    }
    duel10_CameraStop();
    duel10_PosMoveFaster(defenderObj, player, 0, 7.0f);
    if (level == 1) {
        MBDPartnerMotionPlay(attackerObj, 0, 2);
        HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, &target, &attackerObj->coords, 7.0f));
        MBDModelDispOn(obj);
        Hu3DMotionTimeSet(obj->omObj1->model[0], 0.0f);
        HuVecCopy3F(&obj->coords, &attackerObj->coords);
        MBDVecDirGet((s32)&obj->coords, (s32)&target, &obj->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&obj->coords, &target, &obj->coords, 7.0f));
        for (i = 0;; i++) {
            if (i == hit[0]) {
                PARTNER_HIT(player->player_obj, 0, 1);
            }
            if (i == hit[1]) {
                PARTNER_HIT(front, 1, 2);
            }
            if (i == hit[2]) {
                PARTNER_HIT(back, 2, 4);
            }
            if (HuPrcChildGet(process) == 0) {
                break;
            }
            HuPrcVSleep();
        }
        if (hit[0] != -1) {
            PARTNER_HIT2(player->player_obj, 0);
        }
        if (hit[1] != -1) {
            PARTNER_HIT2(front, 1);
        }
        if (hit[2] != -1) {
            PARTNER_HIT2(back, 2);
        }
        HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, &start, &attackerObj->coords, 3.0f));
        HuVecCopy3F(&obj->coords, &attackerObj->coords);
        MBDVecDirGet((s32)&obj->coords, (s32)&start, &obj->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&obj->coords, &start, &obj->coords, 3.0f));
        HuPrcChildWait();
        MBDMotionSet(attackerObj, -1, 2);
        MBDPartnerPosSet(playerIndex);
        MBDModelKill(obj);
        while (TRUE) {
            if (spin[0] != NULL && MBDObjJumpCheck(player->player_obj) == 0) {
                PARTNER_RESET(player->player_obj, 0);
            }
            if (spin[1] != NULL && MBDObjJumpCheck(front) == 0) {
                PARTNER_RESET(front, 1);
            }
            if (spin[2] != NULL && MBDObjJumpCheck(back) == 0) {
                PARTNER_RESET(back, 2);
            }
            if (spin[0] == NULL && spin[1] == NULL && spin[2] == NULL) {
                break;
            }
            HuPrcVSleep();
        }
    } else {
        target.y = 20.0f;
        HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, &target, &attackerObj->coords, 7.0f));
        MBDModelDispOn(obj);
        Hu3DMotionTimeSet(obj->omObj1->model[0], 0.0f);
        HuVecCopy3F(&obj->coords, &attackerObj->coords);
        MBDVecDirGet((s32)&obj->coords, (s32)&target, &obj->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&obj->coords, &target, &obj->coords, 7.0f));
        HuPrcChildWait();
        MBDModelDispOff(obj);
        attackerObj->velocity.x = attackerObj->coords.y;
        attackerObj->coords.y = 0.0f;
        HuPrcSleep(10);
        HuAudFXPlay(0x1E6);
        for (i = 0; i < 20; i++) {
            size = i / 10.0f + 1.0f;
            HuVecCopyXYZ(&attackerObj->scale, size, size, size);
            HuPrcVSleep();
        }
        HuPrcSleep(10);
        if (front != NULL) {
            MBDModelAnimCreateDelay(0x4C, &front->coords, NULL, 2.0f, 4);
        }
        if (back != NULL) {
            MBDModelAnimCreateDelay(0x4C, &back->coords, NULL, 2.0f, 4);
        }
        MBDModelAnimCreateDelay(0x51, &player->player_obj->coords, NULL, 3.0f, 4);
        MBDObjJumpStart(attackerObj, -1.0f, -2.0f);
        player->stat |= 4;
        for (i = 0; i < 6; i++) {
            scale = (10 - i) * 0.9f / 10.0f + 0.1f;
            if (scale > 1.0f) {
                scale = 1.0f;
            }
            HuVecCopyXYZ(&player->player_obj->scale, 1.0f, scale, 1.0f);
            if (front != NULL) {
                HuVecCopyXYZ(&front->scale, 1.0f, scale, 1.0f);
            }
            if (back != NULL) {
                HuVecCopyXYZ(&back->scale, 1.0f, scale, 1.0f);
            }
            HuPrcVSleep();
        }
        duel10_PartnerModelSet(enemyIndex, 0);
        MBDObjJumpWait(attackerObj);
        HuAudFXPlay(0x1F0);
        HuPrcChildLink(process, duel10_CameraMoveStart(10, 1));
        HuPrcChildWait();
        HuPrcSleep(10);
        for (i = 20; i >= 0; i -= 2) {
            size = i / 10.0f + 1.0f;
            HuVecCopyXYZ(&attackerObj->scale, size, size, size);
            HuPrcVSleep();
        }
        HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, &start, &attackerObj->coords, 3.0f));
        MBDModelDispOn(obj);
        Hu3DMotionTimeSet(obj->omObj1->model[0], 0.0f);
        HuVecCopy3F(&obj->coords, &attackerObj->coords);
        MBDVecDirGet((s32)&obj->coords, (s32)&start, &obj->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&obj->coords, &start, &obj->coords, 3.0f));
        HuPrcChildWait();
        MBDMotionSet(attackerObj, -1, 2);
        MBDPartnerPosSet(playerIndex);
        MBDModelKill(obj);
        duel10_PartnerModelSet(enemyIndex, 1);
        for (amp = 1.0f, i = 0; i < 1080; i += 54) {
            HuVecCopyXYZ(&player->player_obj->scale, 1.0f, sindf(i) * amp + 1.0f, 1.0f);
            if (front != NULL) {
                HuVecCopyXYZ(&front->scale, 1.0f, sindf(i) * amp + 1.0f, 1.0f);
            }
            if (back != NULL) {
                HuVecCopyXYZ(&back->scale, 1.0f, sindf(i) * amp + 1.0f, 1.0f);
            }
            amp -= 0.025f;
            HuPrcVSleep();
        }
        HuVecCopyXYZ(&player->player_obj->scale, 1.0f, 1.0f, 1.0f);
        if (front != NULL) {
            HuVecCopyXYZ(&front->scale, 1.0f, 1.0f, 1.0f);
        }
        if (back != NULL) {
            HuVecCopyXYZ(&back->scale, 1.0f, 1.0f, 1.0f);
        }
        player->stat &= ~4;
    }
    MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
    if (hitFlags & 0x20) {
        MBDCoinScatterCreate(player->player_obj, 4, 3, mbdPartnerResultF & 1, -1);
        if (front != NULL) {
            MBDCoinScatterCreate(front, 4, 1, mbdPartnerResultF & 2, frontNo);
        }
        if (back != NULL) {
            MBDCoinScatterCreate(back, 4, 1, mbdPartnerResultF & 4, backNo);
        }
    } else if (hitFlags & 0x10) {
        MBDCoinScatterCreate(player->player_obj, 2, 3, mbdPartnerResultF & 1, -1);
        if (front != NULL) {
            MBDCoinScatterCreate(front, 2, 1, mbdPartnerResultF & 2, frontNo);
        }
        if (back != NULL) {
            MBDCoinScatterCreate(back, 2, 1, mbdPartnerResultF & 4, backNo);
        }
    } else {
        MBDCoinScatterCreate(player->player_obj, 1, 3, mbdPartnerResultF & 1, -1);
        if (front != NULL) {
            MBDCoinScatterCreate(front, 1, 1, mbdPartnerResultF & 2, frontNo);
        }
        if (back != NULL) {
            MBDCoinScatterCreate(back, 1, 1, mbdPartnerResultF & 4, backNo);
        }
    }
    MBDPartnerMotionKillAll();
}

#define F06260Q ((Process * (*)(s32, void *, s32, f32)) duel10_PosMoveFaster)
Process *MBDPosMoveLineCreate(Vec *, Vec *, Vec *, f32);
void MBDBackTPLvlSet(s32);
// Snifit attack: fire a shot at the defender. Level 2 fires two.
void duel10_SnifitAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
    Vec target;
    Vec pos;
    GW_PLAYER *player = MBDGetPlayerStruct(enemyIndex);
    Process *process = HuPrcCurrentGet();
    s32 se;
    s32 eff[2] = { 0x4D, 0x53 };
    Object *bolt;
    Object *bolt2 = 0;
    Object *fx1 = 0;
    Object *fx2 = 0;
    s32 i;
    s32 t;
    Vec *p;
    MBDPartnerMotionLoad(6);
    if (level == 2) {
        fx1 = duel10_PartnerModelCreate(0x4C);
        HuPrcVSleep();
        fx2 = duel10_PartnerModelCreate(0x53);
        HuPrcVSleep();
    }
    if (defenderObj != 0) {
        HuVecCopy3F(&target, &defenderObj->coords);
    } else {
        HuVecCopy3F(&target, &player->player_obj->coords);
    }
    MBDVecDirGet((s32)(&attackerObj->coords), (s32)(&target), (void *)(&attackerObj->rot));
    bolt = MBDModelCreate(0x58, 0);
    MBDModelDispOff(bolt);
    HuPrcVSleep();
    if (level == 2) {
        bolt2 = MBDModelCreate(0x53, 0);
        MBDModelDispOff(bolt2);
        HuPrcVSleep();
    }
    HuAudFXPlay(0x2A3);
    MBDPartnerMotionPlayShift(attackerObj, (s16)(level - 1), 0, 5, 2);
    t = 15;
    if (level == 1) {
        i = 0;
        t = 7;
    }
    p = &bolt->coords;
    HuPrcSleep(t);
    MBDModelDispOn(bolt);
    HuVecCopy3F(p, &attackerObj->coords);
    bolt->velocity.x = 5.0f;
    MBDModelDispOff(bolt);
    duel10_CameraStop();
    MBDModelDispOn(bolt);
    HuPrcChildLink(process, MBDPosMoveLineCreate(p, &target, p, 4.0f));
    HuPrcChildLink(process, F06260Q((s32)defenderObj, (void *)player, hitFlags, 4.0f));
    HuVecCopy3F(&pos, &attackerObj->rot);
    MBDVecNormalize(&pos);
    HuVecMulScalar(&pos, 6.0f, &pos);
    HuVecAdd(&pos, &pos, p);
    pos.y += 5.0f;
    MBDModelAnimCreate(0x4E, &pos, 0, 0.5f);
    if (level == 2) {
        MBDModelDispOn(bolt2);
        Hu3DModelAttrChange(bolt2->omObj1->model[0], 0x180, 0);
        Hu3DModelTaskModeSet(bolt2->omObj1->model[0], 0x800);
        HuVecCopy3F(&bolt2->coords, p);
        bolt2->velocity.x = 5.0f;
        HuPrcChildLink(process, MBDPosMoveLineCreate(&bolt2->coords, &target, &bolt2->coords, 4.0f));
        HuAudFXPlay(0x1DA);
    } else {
        HuAudFXPlay(0x1D9);
    }
    if (hitFlags & 8) {
        duel10_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 20);
        HuPrcChildWait();
        MBDCameraFocusModeSet(3);
        MBDModelDispOff(bolt);
        if (level == 2) {
            MBDModelDispOff(bolt2);
        }
    } else {
        HuPrcChildWait();
        MBDModelDispOff(bolt);
        if (level == 2) {
            MBDModelDispOff(bolt2);
        }
        if (hitFlags & 1) {
            HuVecCopy3F(&pos, &defenderObj->coords);
        } else {
            HuVecCopy3F(&pos, &player->player_obj->coords);
        }
        pos.y += bolt->velocity.x;
        if (level == 1) {
            MBDModelAnimCreate(eff[0], &pos, 0, 2.0f);
        } else {
            duel10_ModelShow(fx1, &pos);
            HuVecCopyXYZ(&fx1->scale, 2.0f, 2.0f, 2.0f);
            duel10_ModelShow(fx2, &pos);
            HuVecCopyXYZ(&fx2->scale, 2.0f, 2.0f, 2.0f);
        }
        MBDCoinScatterCameraSet((s32 *)(&mbdSavedPlayerPos));
        if (hitFlags & 1) {
            MBDCoinScatterCreate(defenderObj, mbdPartnerCoinGain, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
            if (level == 2) {
                if (mbdPartnerResultF & 8) {
                    HuAudFXPlay(0x1EF);
                } else {
                    HuAudFXPlay(0x1EE);
                }
            } else {
                HuAudFXPlay((mbdPartnerResultF & 8) ? (0x1CE) : (0x1CD));
            }
        }
        if (hitFlags & 2) {
            MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
            if (level == 2) {
                if (!(hitFlags & 1)) {
                    if (mbdPartnerResultF & 1) {
                        HuAudFXPlay(0x1EF);
                    } else {
                        HuAudFXPlay(0x1EE);
                    }
                }
            } else if (!(hitFlags & 1)) {
                HuAudFXPlay((mbdPartnerResultF & 1) ? (0x1CE) : (0x1CD));
            }
        }
        if (level == 2) {
            for (i = 0; i < 3; i++) {
                MBDBackTPLvlSet(0xFF);
                HuPrcVSleep();
                MBDBackTPLvlSet(0x40);
                HuPrcVSleep();
            }
        }
    }
    MBDModelKill(bolt);
    MBDMotionSet(attackerObj, -1, 2);
    MBDPartnerPosSet(playerIndex);
    if (level == 2) {
        HuPrcSleep(30);
        MBDModelKill(fx1);
        MBDModelKill(fx2);
        MBDModelKill(bolt2);
    }
    MBDPartnerMotionKillAll();
}


// Piranha Plant attack: Piranha Plant moves up to the defender, bites and goes back.
void duel10_PiranhaPlantAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
    Vec target;
    Vec start;
    Vec mid;
    GW_PLAYER *player = MBDGetPlayerStruct(enemyIndex);
    Process *process = HuPrcCurrentGet();
    s32 effect = -1;
    Object *spark = NULL;
    Object *ghost;

    if (level == 1) {
        spark = duel10_PartnerModelCreate(0x45);
    }
    ghost = MBDModelCreate(duel10_PartnerGhostModelTbl[level * 4], 0);
    Hu3DModelTaskModeSet(ghost->omObj1->model[0], 0);
    Hu3DModelRemakeStatic(ghost->omObj1->model[0]);
    MBDModelTempAllocFree(ghost);
    MBDModelDispOff(ghost);
    MBDPartnerMotionLoad(7);
    MBDMotionSet(attackerObj, 0, 2);
    duel10_AttackPosGet(attackerObj, defenderObj, player, &target, &start, 7.5f);
    duel10_CameraStop();
    duel10_PosMoveFaster((s32)defenderObj, (void *)player, hitFlags, 3.0f);
    HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&target, &attackerObj->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &attackerObj->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&target, (void *)&ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&target, &ghost->coords, 3.0f));
    HuPrcChildWait();
    MBDModelDispOff(ghost);
    if (level == 1) {
        MBDPartnerMotionPlay(attackerObj, 0, 2);
    } else {
        MBDPartnerMotionPlay(attackerObj, 1, 0);
    }
    if (hitFlags & 8) {
        if (level == 2) {
            HuPrcSleep(10);
        }
        duel10_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 30);
        if (level == 1) {
            HuPrcSleep(30);
        } else {
            MBDModelMotionWait(attackerObj);
        }
    } else {
        HuPrcSleep(level == 1 ? 10 : 17);
        {
            Vec *m = &mid;

            if (hitFlags & 1) {
                HuVecAdd(&mid, &defenderObj->coords, &attackerObj->coords);
            } else {
                HuVecAdd(m, &player->player_obj->coords, &attackerObj->coords);
            }
            HuVecMulScalar(m, 0.5f, m);
            mid.y += 5.0f;
            if (level == 1) {
                MBDModelAnimCreate(0x4B, &mid, NULL, 2.0f);
                MBDModelFaceCamera(spark);
                duel10_ModelShow(spark, &mid);
            } else {
                effect = MBDPtclModelCreate(0xB0024, duel10_SparkleFile);
                MBDPtclModelPosSet(effect, &mid);
                HuAudFXPlay(0x1DB);
                HuAudFXPlay(0x1F1);
            }
        }
        MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
        if (hitFlags & 1) {
            MBDCoinScatterCreate(defenderObj, mbdPartnerCoinGain, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
            HuAudFXPlay((mbdPartnerResultF & 8) ? 0x1CE : 0x1CD);
        }
        if (hitFlags & 2) {
            MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
            if (!(hitFlags & 1)) {
                HuAudFXPlay((mbdPartnerResultF & 1) ? 0x1CE : 0x1CD);
            }
        }
        if (level == 2) {
            MBDModelMotionWait(attackerObj);
        } else {
            HuPrcSleep(10);
        }
    }
    MBDVecDirGet((s32)&attackerObj->coords, (s32)&start, (void *)&attackerObj->rot);
    MBDMotionSet(attackerObj, 0, 2);
    HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&start, &attackerObj->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &attackerObj->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&start, (void *)&ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&start, &ghost->coords, 3.0f));
    HuPrcChildWait();
    MBDMotionSet(attackerObj, -1, 2);
    MBDPartnerPosSet(playerIndex);
    MBDModelKill(ghost);
    if (level == 2) {
        if (effect != -1) {
            while (MBDModelMotionDoneCheck(effect) == 0) {
                HuPrcVSleep();
            }
            MBDPtclModelKill(effect);
        }
    } else {
        MBDModelKill(spark);
    }
    MBDPartnerMotionKillAll();
}


// Register the attack animation for each partner.
void duel10_PartnerAttackSet(void) {
    PartnerFunc funcs[] = {
        duel10_KoopaAttackExec,
        duel10_GoombaAttackExec,
        duel10_ToadAttackExec,
        duel10_BobOmbAttackExec,
        duel10_BooAttackExec,
        duel10_WhompAttackExec,
        duel10_SnifitAttackExec,
        duel10_PiranhaPlantAttackExec,
        duel10_ChompAttackExec,
        duel10_ThwompAttackExec,
        duel10_MrBlizzardAttackExec,
        duel10_BabyBowserAttackExec
    };
    PartnerFunc altFuncs[] = {
        NULL,
        NULL,
        NULL,
        NULL,
        duel10_BooAttackExec,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL
    };

    MBDPartnerFuncSet(funcs, altFuncs);
}

// Create the board's objects and register the partner attacks.
void duel10_ObjectSetup(void) {
    omInitObjMan(160, 80);
    HmfLightColorSet(1, 255, 255, 255);
    HmfLightColorSet(2, 200, 200, 200);
    MBDObjectSetup(30, 0x247, 0);
    MBDMasuItemTypeApply();
    MBDMasuTypeListInit();
    duel10_BankObjCreate();
    duel10_MapCharACreate();
    duel10_MapCharBCreate();
    duel10_PartnerAttackSet();
}

// Show the banner and wait for it.
void duel10_BannerShowWait0(void) {
    Process *process;

    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MBDScissorWipeOutStart());
    HuPrcChildWait();
}

// Show the banner and wait for it.
void duel10_BannerShowWait1(void) {
    Process *process;

    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MBDScissorWipeInStart());
    HuPrcChildWait();
}

extern s32 duel10_SpacePictureTbl[];

// Show a window with an enlarged picture of a kind of space, at (x, y).
Duel10SprWork *duel10_SpacePictureCreate(s16 index, s16 x, s16 y) {
    Duel10SprWork *work = HuMemMemoryAllocPerm(sizeof(Duel10SprWork));
    void *data;

    work->grpId = HuSprGrpCreate(3, 0);
    data = DataRead(0x130000);
    work->sprId[0] = HuSprResRead(data);
    HuSprResSet(work->grpId, 0, work->sprId[0], 0);
    HuSprPriSet(work->grpId, 0, 11);
    HuSprAttrSet(work->grpId, 0, 0x1000);
    HuSprPosSet(work->grpId, 0, x + 5, y);
    DataClose(data);
    data = DataRead(0x130001);
    work->sprId[1] = HuSprResRead(data);
    HuSprResSet(work->grpId, 1, work->sprId[1], 0);
    HuSprPriSet(work->grpId, 1, 12);
    HuSprAttrSet(work->grpId, 1, 0x1000);
    HuSprPosSet(work->grpId, 1, x + 5, y);
    HuSprColorSet(work->grpId, 1, 0x1F, 0xB0, 0x3F);
    DataClose(data);
    data = DataRead(duel10_SpacePictureTbl[index]);
    work->sprId[2] = HuSprResRead(data);
    HuSprResSet(work->grpId, 2, work->sprId[2], 0);
    HuSprPriSet(work->grpId, 2, 10);
    HuSprAttrSet(work->grpId, 2, 0x1000);
    HuSprPosSet(work->grpId, 2, x, y);
    DataClose(data);
    return work;
}

// Remove a space picture.
void duel10_SpacePictureKill(Duel10SprWork *work) {
    HuSprKill(work->sprId[0]);
    HuSprKill(work->sprId[1]);
    HuSprKill(work->sprId[2]);
    HuSprGrpKill(work->grpId);
    HuMemMemoryFreePerm(work);
}

// Ask whether to quit the tutorial. Returns 1 for yes.
s16 duel10_QuitPromptExec(s32 player) {
    DuelItemWindow *back;
    DuelItemWindow *frame;
    void *data;
    s16 size[2];
    s16 win;
    s16 choice;

    HuAudSeqVolSet(0x60);
    back = MBDSprSetCreate(1, 0);
    data = DataRead(0x13025D);
    back->sprites[0] = HuSprResRead(data);
    HuSprResSet(back->group, 0, back->sprites[0], 0);
    HuSprPriSet(back->group, 0, 9);
    HuSprAttrSet(back->group, 0, 0x1000);
    HuSprPosSet(back->group, 0, 0xA0, 0x78);
    HuSprScaleSet(back->group, 0, 40.0f, 30.0f);
    HuSprColorAlphaSet(back->group, 0, 0, 0, 0, 0xC0);
    DataClose(data);
    frame = MBDSprSetCreate(1, 0);
    data = DataRead(0x130009);
    frame->sprites[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(frame->group, 0, frame->sprites[0], 0);
    HuSprPriSet(frame->group, 0, 8);
    HuSprAttrSet(frame->group, 0, 0x1000);
    HuSprPosSet(frame->group, 0, 0xA0, 0x78);
    HuSprColorSet(frame->group, 0, 0x89, 0xCA, 0xB2);
    HuWinMesMaxSizeGet(1, size, 0x253A);
    win = HuWinCreate(0xA0 - size[0] / 2, 0x78 - size[1] / 2, size[0], size[1], 0, 2);
    HuWinPriSet(win, 5);
    HuWinBGTPLvlSet(win, 0);
    HuWinStub(win);
    HuWinMesPalSet(win, 7, 0, 0, 0xE0);
    HuWinMesPalSet(win, 0, 0x89, 0xCA, 0xB2);
    HuWinMesPalSet(win, 4, 0, 0x80, 0);
    HuWinBGColSet(win, 0x89, 0xCA, 0xB2);
    HuWinMesSet(win, 0x253A, -1, -1);
    HuWinMesSpeedSet(win, 0);
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    HuWinPadMaskSet(win, 1 << player);
    choice = HuWinChoiceWait(win, 0, 0);
    HuWinKill(win);
    HuAudSeqVolSet(0x7F);
    MBDSprSetKill(back);
    MBDSprSetKill(frame);
    return choice == 1;
}

extern u8 WipeState;
extern u8 duel10_SavedMesSpeedByte;
s16 MBDGetCurrentPlayerIndex(void);
s16 duel10_QuitPromptExec(s32);
void MBDDiceRollSfxPause(s32);
void MBDDiceRollSfxResume(s32);

// Watch for START and, if the player confirms, leave the tutorial.
void duel10_PadProc(void) {
    Vec2f pos;
    s32 player;
    s32 i;

    while (1) {
        HuPrcVSleep();
        if (WipeStatGet() != 0 || WipeState == 3) {
            continue;
        }
        player = MBDGetCurrentPlayerIndex();
        for (i = 0; i < 4; i++) {
            if (!(ContBtnDown[i] & 0x1000) || duel10_PauseAllowedF == 0) {
                continue;
            }
            MBDDiceRollSfxPause(player);
            MBDCameraPos2DGet(&pos);
            MBDCameraPos2DSet(&pos);
            HuWinPauseF = 1;
            omAllPause();
            HmfPauseF = 1;
            if (duel10_QuitPromptExec(i) != 0) {
                GwSystem.message_speed = duel10_SavedMesSpeedByte;
                HuAudSeqFadeOut(90);
                WipeCreateOut(0, 16);
                HuPrcSleep(17);
                MBDExit();
                MBDOvlCallClose();
                omOvlReturnEx(1);
                omOvlKill();
                HuPrcVSleep();
            }
            HmfPauseF = 0;
            omAllResume();
            HuWinPauseF = 0;
            MBDDiceRollSfxResume(player);
            break;
        }
    }
}

// Does nothing.
void duel10_EventStub0(void) {
}


// Does nothing.
void duel10_EventStub1(void) {
}

void MBDPlayerForwardSet(s16 playerNo);

// Pass the turn and reset both players for it.
void duel10_NextTurnStart(void) {
    GW_PLAYER *player;
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    system->current_player_index++;
    if (system->current_player_index >= 2) {
        system->current_player_index = 0;
    }
    for (i = 0; i < 2; i++) {
        player = MBDGetPlayerStruct(i);
        MBDPlayerForwardSet(i);
        MBDMotionSet(player->player_obj, -1, 2);
        MBDPlayerMakeWay(i, 1);
    }
    HuPrcVSleep();
    MBDCameraZoomSet(1.4f);
}

// Jump the camera to a position.
void duel10_CameraSnap(Vec *pos) {
    MBDCameraSnapPlayer(pos);
}

// Show the turn start logo and wait.
void duel10_TurnLogoShow(void) {
    Process *process;

    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MBDTelopCreate(GwSystem.current_player_index));
    HuPrcChildWait();
}

extern GW_SYSTEM GwSystem;

// Zoom the camera and roll a die that will show value.
void duel10_DiceEventExec(s16 value) {
    Process *self;
    Process *child;
    MBDDiceRollPredecidedSet(GwSystem.current_player_index, value);
    self = HuPrcCurrentGet();
    if (1) {
        HuPrcChildLink(self, MBDCameraZoomMotStart(1.7f));
        do {
        } while (0);
        child = MBDKakusiStarCreate(GwSystem.current_player_index);
        HuPrcChildWait();
        HuPrcChildLink(self, child);
    }
    HuPrcChildWait();
}

// Start a roll that will show value, with the die held so that it cannot be hit until it is
// released.
void duel10_DiceHeldRollStart(s16 value) {
    Process *self;
    Process *child;
    do {
        MBDDiceRollPredecidedSet(GwSystem.current_player_index, value);
    } while (0);
    mbdKakusiStarFlag = 1;
    self = HuPrcCurrentGet();
    HuPrcChildLink(self, MBDCameraZoomMotStart(1.7f));
    child = MBDKakusiStarCreate(GwSystem.current_player_index);
    HuPrcChildWait();
    HuPrcChildLink(self, child);
}

// Release the held die and wait for the roll.
void duel10_DiceHeldRollRelease(void) {
    mbdKakusiStarFlag = 0;
    HuPrcChildWait();
}

typedef struct DuelBoardObj {
    /* 0x00 */ Object obj;
    /* 0x48 */ s16 unk48;
} DuelBoardObj;
s16 MBDMasuLinkMasuIdGet(u16, u16);
void MBDDiceNumberDecrement(s32);
s16 MBDDiceRollValueGet(s32);
void MBDMasuPopCreate(s16);
void MBDMasuCurSet(s16);
void MBDPlayerWalkExec(s16, f32);
void MBDPlayerRotReset(s32);
void MBDPlayerMotionShiftAll(s32, s32, s32, s32, s32);
void MBDPlayerMotionSpeedSet(s32, f32);
void MBDPartnerAttackExec(s32);
void MBDMasuPassSoundPlay(s16);
void MBDMasuStopSoundPlay(s16);
s32 duel10_OpponentAheadGet(void);

// Move the current player by the roll, or by fixedSteps if it is not 0, stopping after count
// spaces (-1 for no limit).
void duel10_PlayerMoveExec(s32 count, s32 fixedSteps) {
    Vec rot;
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 speed = 1;
    Process *self = HuPrcCurrentGet();
    SpaceData *space;
    s16 steps;
    s16 id;

    if (fixedSteps != 0) {
        steps = fixedSteps;
    } else {
        steps = MBDDiceRollValueGet(system->current_player_index);
    }
    MBDPlayerRotReset(system->current_player_index);
    MBDPlayerMotionShiftAll(-1, 0, 0, 5, (player->rev & 2) ? 6 : 2);
    while (steps != 0 && count != 0) {
        s32 item;
        s16 link;
        s16 idx;

        if (duel10_OpponentAheadGet() != 0) {
            item = duel10_OpponentAheadGet();
            if (item != -1) {
                MBDPlayerMotionSet(-1, -1, 2);
                MBDDiceNumberKill(player->turn);
                MBDPartnerAttackExec(item);
                MBDDiceNumberDraw(player->turn);
                HuPrcChildLink(self, MBDCameraZoomMotStart(1.7f));
                HuPrcChildWait();
                if (!(player->rev & 2)) {
                    MBDPlayerMotionShiftAll(-1, 0, 0, 5, 2);
                } else {
                    MBDPlayerMotionShiftAll(-1, 0, 0, 5, 6);
                }
            }
        }
        link = player->clink;
        idx = player->cidx;
        player->clink = player->nlink;
        player->cidx = player->nidx;
        MBDPlayerMakeWay((s8)(system->current_player_index ^ 1), (s16)(speed * 7 + 8));
        player->clink = link;
        player->cidx = idx;
        MBDMasuGet(MBDMasuLinkMasuIdGet(player->nlink, player->nidx));
        if (((DuelBoardObj *)player->player_obj)->unk48 != 0) {
            if (!(player->rev & 2)) {
                MBDPlayerMotionShiftAll(-1, 0, 0, 5, 2);
            } else {
                MBDPlayerMotionShiftAll(-1, 0, 0, 5, 6);
            }
        }
        switch (speed) {
            case 0:
                MBDPlayerMotionSpeedSet(-1, 1.5f);
                MBDPlayerWalkExec(system->current_player_index, 5.0f);
                break;
            case 1:
                MBDPlayerMotionSpeedSet(-1, 1.0f);
                MBDPlayerWalkExec(system->current_player_index, 4.0f);
                break;
            case 2:
                MBDPlayerMotionSpeedSet(-1, 0.75f);
                MBDPlayerWalkExec(system->current_player_index, 3.0f);
                break;
        }
        MBDPlayerMotionSpeedSet(-1, 1.0f);
        player->blink = player->clink;
        player->bidx = player->cidx;
        player->clink = player->nlink;
        player->cidx = player->nidx;
        if (!(player->rev & 1)) {
            player->nidx++;
        } else {
            player->nidx--;
        }
        id = MBDMasuLinkMasuIdGet(player->clink, player->cidx);
        space = MBDMasuGet(id);
        MBDMasuCurSet(id);
        switch (space->space_type) {
            case 2:
            case 3:
            case 5:
            case 6:
            case 8:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
                steps--;
                MBDDiceNumberDecrement(system->current_player_index);
                count--;
                MBDMasuPopCreate(id);
                break;
        }
        if (fixedSteps == 0) {
            if (steps != 0) {
                MBDMasuPassSoundPlay(space->space_type);
            } else {
                MBDMasuStopSoundPlay(space->space_type);
            }
        }
    }
    MBDPlayerMotionSet(-1, -1, 2);
    MBDVecForwardSet(&rot);
    MBDVecTurnCreate(&player->player_obj->rot, &rot, &player->player_obj->rot, 8);
}

// Move the current player with the dice roll.
void duel10_PlayerMoveStart(void) {
    duel10_PlayerMoveExec(-1, 0);
}

// Run the event of the space the player stopped on.
void duel10_SpaceLandExec(void) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    Process *process = HuPrcCurrentGet();
    s16 spaceIndex = MBDMasuLinkMasuIdGet(player->clink, player->cidx);
    SpaceData *space = MBDMasuGet(spaceIndex);
    Vec dir;
    Vec pos;
    Object *partner;
    s32 coins;

    switch (space->space_type) {
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            coins = MBDLandingFeeGet();
            if (space->space_type - 11 == GwPlayer[system->current_player_index].chr) {
                MBDCoinChangeCreate(system->current_player_index, coins);
                MBDCoinTakeCreate(system->current_player_index, coins);
                HuPrcSleep(30);
                break;
            }
            if (player->stats.prize.gamblePrize == 2 || player->stats.prize.duelNo == 2) {
                if (player->stats.prize.duelNo == 2) {
                    partner = MBDGetPlayerPartnerRef(system->current_player_index, 1);
                } else {
                    partner = MBDGetPlayerPartnerRef(system->current_player_index, 0);
                }
                HuPrcChildLink(process, MBDCameraZoomMotStart(2.0f));
                HuPrcChildWait();
                HuVecCopy3F(&pos, &player->player_obj->coords);
                MBDCameraFocusModeSet(4);
                MBDCameraFocusVecSet(&pos);
                HuPrcChildLink(process, MBDPosMoveCreate(&pos, &partner->coords, &pos, 2.0f));
                HuPrcChildWait();
                MBDVecForwardSet(&dir);
                MBDVecTurnCreate(&partner->rot, &dir, &partner->rot, 8);
                HuPrcSleep(8);
                MBDPartnerMotionLoad(2);
                MBDPartnerMotionPlay(partner, 1, 0);
                MBDModelMotionWait(partner);
                MBDMotionSet(partner, -1, 2);
                MBDPartnerMotionKillAll();
                MBDDlgWinExecCenter(0x1F1C);
                break;
            }
            if (GwPlayer[system->current_player_index].coin == 0) {
                coins = 0;
                MBDDlgWinExecCenter(0x1F1B);
            } else if (GwPlayer[system->current_player_index].coin < coins) {
                coins = GwPlayer[system->current_player_index].coin;
            }
            if (coins != 0) {
                MBDCoinChangeCreate(system->current_player_index, -coins);
                MBDCoinTakeCreate(system->current_player_index, -coins);
                HuPrcSleep(30);
                MBDCoinChangeStatusCreate(system->current_player_index ^ 1, coins);
                MBDCoinTakeCreate((s8)(system->current_player_index ^ 1), coins);
                HuPrcSleep(30);
            }
            break;
        case 6:
            HuPrcSleep(8);
            MBDMasuItemAdd(spaceIndex, system->current_player_index);
            MBDMasuItemTypeApply();
            MBDMasuTypeListInit();
            HuAudFXPlay(0x201);
            break;
    }
}

// Turn the current player around and set the rev flags to 7.
void duel10_PlayerTurnBack0(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s8 link = player->nlink;
    s8 idx = player->nidx;

    player->nlink = player->blink;
    player->nidx = player->bidx;
    player->blink = link;
    player->bidx = idx;
    player->rev = 7;
}

// Turn the current player around again and clear the rev flags.
void duel10_PlayerTurnBack1(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s8 link = player->nlink;
    s8 idx = player->nidx;

    player->nlink = player->blink;
    player->nidx = player->bidx;
    player->blink = link;
    player->bidx = idx;
    player->rev = 0;
}

typedef struct DuelMesWin {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ s16 window;
} DuelMesWin;
extern s32 duel10_TutorialMesShownF;

// Show a message in an open window and wait.
void duel10_MesWinMesShow(s32 winWork, s32 mesNo) {
    DuelMesWin *win = (DuelMesWin *)winWork;

    HuWinMesSet(win->window, mesNo, -1, -1);
    HuWinStyledOpen(win->window, 1);
    MBDDlgWinChoiceWait(win->window);
    duel10_TutorialMesShownF = 1;
    HuWinStyledClose(win->window, 1);
    HuWinMesClear(win->window);
    HuPrcVSleep();
}

// Change the message of a window.
void duel10_MesWinMesSet(Duel10WindowArgs *args, s32 mesNo) {
    HuWinMesSet(args->window, mesNo, -1, -1);
    HuWinStyledOpen(args->window, 1);
}

// Wait for a window to be closed.
void duel10_MesWinWait(Duel10WindowArgs *args) {
    MBDDlgWinChoiceWait(args->window);
    HuWinStyledClose(args->window, 1);
    HuWinMesClear(args->window);
    HuPrcVSleep();
}

// Make an actor hop.
void duel10_ActorJump(Duel10Actor *actor) {
    Object *obj = actor->obj;

    obj->velocity.y = 4.0f;
    obj->velocity.z = -0.6f;
    MBDObjJumpWait(actor->obj);
    MBDMotionSet(actor->obj, -1, 2);
}

// Make the guide hop while its window slides to the height targetY.
void duel10_GuideMove(MBGuide *guide, s16 targetY) {
    s32 i;
    Object *obj;
    s16 step;
    s16 y = guide->x;

    obj = guide->obj;
    obj->velocity.y = 4.0f;
    obj->velocity.z = -0.5f;
    step = (targetY - y) / 14;

    for (i = 0; i < 14; i++) {
        y = guide->x;
        MBDGuidePosSet((s32)guide, (s16)(y + step), 0);
        HuPrcVSleep();
    }
    MBDGuidePosSet((s32)guide, targetY, 0);
    MBDMotionSet(guide->obj, -1, 2);
}

u16 MBDMotionCheck(Object *);
extern s16 duel10_ActorMotionReq;

// Play a motion on request, then go back to idle.
void duel10_ActorMotionProc(void) {
    Object **obj = HuPrcCurrentGet()->user_data;

    while (TRUE) {
        do {
            HuPrcVSleep();
        } while (duel10_ActorMotionReq == -1);
        MBDMotionShiftSet(*obj, duel10_ActorMotionReq, 0, 10, 0);
        duel10_ActorMotionReq = -1;
        while (!MBDMotionCheck(*obj) && duel10_ActorMotionReq == -1) {
            HuPrcVSleep();
        }
        MBDMotionSet(*obj, -1, 2);
    }
}

extern HmfModel *HmfModelData;
extern f32 duel10_SpinSpeed;

// Turn the screw part ("neji") of the bank by duel10_SpinSpeed degrees a frame.
void duel10_BankObjMain(void) {
    f32 angle = 0.0f;
    char *name = "neji";
    BellMotion *motion;
    s16 model;

    while (TRUE) {
        model = duel10_BankMapModel->omObj1->model[0];
        Hu3DMotionTrackOff(model, HmfModelData[model].motionNo, name, 0x4C, 0x46);
        motion = Hu3DModelObjGroupGet(duel10_BankMapModel->omObj1->model[0], name);
        angle += duel10_SpinSpeed;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        motion->unk_14 = angle;
        HuPrcVSleep();
    }
}


// Set the number on the bank from its coins (60 motion frames per coin).
void duel10_BankCoinUpdate(void) {
    Hu3DMotionTrackOff(duel10_BankMapModel->omObj1->model[0], HmfModelData[duel10_BankMapModel->omObj1->model[0]].motionNo, duel10_BankTexName, 0x4C, 0x46);
    Hu3DModelObjGroupGet(duel10_BankMapModel->omObj1->model[0], duel10_BankTexName)->unk_14 = (GwSystem.bank_coins - 5) * 60;
}

// Create the bank's object at its space.
void duel10_BankObjCreate(void) {
    Object *obj = MBDModelCreate(0x34, (s32)duel10_CoinModelFiles);

    MBDModelTempAllocFree(obj);
    duel10_BankMapModel = obj;
    obj->flags |= 2;
    HuVecCopy3F(&obj->coords, &MBDMasuGet(0x14)->coords);
    duel10_BankCoinUpdate();
    duel10_BankProcess = omAddPrcObj(duel10_BankObjMain, 10, 0, 0);
    omPrcSetStatBit(duel10_BankProcess, 0xA0);
}


// Create the first map character.
void duel10_MapCharACreate(void) {
    Object *obj;
    SpaceData *start;
    SpaceData *end;

    obj = MBDModelCreate(0x32, 0);
    MBDModelTempAllocFree(obj);
    duel10_MapChar0 = obj;
    obj->flags |= 2;
    Hu3DMotionAttrChange(obj->omObj1->model[0], 2, 1);
    start = MBDMasuGet(duel10_CoinPosMasuA0);
    end = MBDMasuGet(duel10_CoinPosMasuB0);
    HuVecCopy3F(&obj->coords, &start->coords);
    MBDVecDirGet((s32)&start->coords, (s32)&end->coords, &obj->rot);
}

extern f32 duel10_MapCharSpinAmount0;

// Spin the first map character's model.
void duel10_MapCharSpinProc0(void) {
    s32 angle = *(s32 *)HuPrcCurrentGet()->user_data;
    f32 a;

    while (TRUE) {
        a = angle;
        angle += 45;
        sincosdf(sindf(a) * duel10_MapCharSpinAmount0, &HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[1], &HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[0]);
        HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[4] = -HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[1];
        HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[5] = HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[0];
        HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[2] = HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[3] =
            HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[7] = HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[6] =
                HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[8] = HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[9] =
                    HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[11] = HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[12] =
                        HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[13] = HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[14] = 0.0f;
        HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[10] = HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[15] = 1.0f;
        if (angle >= 360) {
            angle -= 360;
        }
        HuPrcVSleep();
    }
}

extern Process *duel10_MapCharSpinProcess0;
extern f32 duel10_MapCharSpinAmount0;
void duel10_MapCharSpinProc0(void);

// Start spinning, turning from the side the given point is on.
void duel10_MapCharSpinCreate0(Vec *pos) {
    Process *process;
    s32 *angle;

    duel10_MapCharSpinAmount0 = 10.0f;
    process = duel10_MapCharSpinProcess0 = omAddPrcObj(duel10_MapCharSpinProc0, 10, 0, 0x40);
    angle = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = angle;
    if (pos->x <= duel10_MapChar0->coords.x) {
        *angle = 180;
    } else {
        *angle = 0;
    }
}

extern Process *duel10_MapCharSpinProcess0;
extern f32 duel10_MapCharSpinAmount0;

// Slow the spin down and stop it.
void duel10_MapCharSpinStop0(void) {
    if (duel10_MapCharSpinProcess0 != NULL) {
        while (duel10_MapCharSpinAmount0 >= 0.0f) {
            duel10_MapCharSpinAmount0 -= 1.0f;
            HuPrcVSleep();
        }
        omDelPrcObj(duel10_MapCharSpinProcess0);
        sincosdf(0.0f, &HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[1], &HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[0]);
        HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[4] = -HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[1];
        HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[5] = HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[0];
        HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[2] = HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[3] =
            HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[7] = HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[6] =
                HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[8] = HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[9] =
                    HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[11] = HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[12] =
                        HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[13] = HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[14] = 0.0f;
        HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[10] = HmfModelData[duel10_MapChar0->omObj1->model[0]].mtx[15] = 1.0f;
    }
}

const char duel10_BankTexName[] = "bell";


// Make the map character squash and bounce.
void duel10_MapCharBounce0(void) {
    s32 i;
    f32 amp;
    f32 y;

    Hu3DMotionAttrChange(duel10_MapChar0->omObj1->model[0], 5, 0);
    Hu3DMotionSpeedSet(duel10_MapChar0->omObj1->model[0], 1.5f);
    MBDModelMotionWait(duel10_MapChar0);
    amp = 0.5f;
    i = 0;
    do {
        y = 1.0f - cosdf(i) * amp;
        i += 60;
        amp -= 0.013888888888888888;
        HuVecCopyXYZ(&duel10_MapChar0->scale, 1.0f, y, 1.0f);
        HuPrcVSleep();
    } while (i < 2160);
    HuVecCopyXYZ(&duel10_MapChar0->scale, 1.0f, 1.0f, 1.0f);
    omDelPrcObj(NULL);
}


// Play the first map character's action.
void duel10_MapCharAAction(void) {
    omAddPrcObj(duel10_MapCharBounce0, 10, 0, 0);
}


// Put the first map character back to idle.
void duel10_MapCharAIdle(void) {
    Hu3DMotionAttrChange(duel10_MapChar0->omObj1->model[0], 1, 4);
    Hu3DMotionSpeedSet(duel10_MapChar0->omObj1->model[0], 1.0f);
}


// Create the second map character.
void duel10_MapCharBCreate(void) {
    Object *obj;
    SpaceData *start;
    SpaceData *end;

    obj = MBDModelCreate(0x33, 0);
    MBDModelTempAllocFree(obj);
    duel10_MapChar1 = obj;
    obj->flags |= 2;
    Hu3DMotionAttrChange(obj->omObj1->model[0], 2, 1);
    start = MBDMasuGet(duel10_CoinPosMasuA1);
    end = MBDMasuGet(duel10_CoinPosMasuB1);
    HuVecCopy3F(&obj->coords, &start->coords);
    MBDVecDirGet((s32)&start->coords, (s32)&end->coords, &obj->rot);
}

extern f32 duel10_MapCharSpinAmount1;

// Spin the second map character's model.
void duel10_MapCharSpinProc1(void) {
    s32 angle = *(s32 *)HuPrcCurrentGet()->user_data;
    f32 a;

    while (TRUE) {
        a = angle;
        angle += 45;
        sincosdf(sindf(a) * duel10_MapCharSpinAmount1, &HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[1], &HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[0]);
        HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[4] = -HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[1];
        HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[5] = HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[0];
        HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[2] = HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[3] =
            HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[7] = HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[6] =
                HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[8] = HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[9] =
                    HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[11] = HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[12] =
                        HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[13] = HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[14] = 0.0f;
        HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[10] = HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[15] = 1.0f;
        if (angle >= 360) {
            angle -= 360;
        }
        HuPrcVSleep();
    }
}

extern Process *duel10_MapCharSpinProcess1;
extern f32 duel10_MapCharSpinAmount1;
void duel10_MapCharSpinProc1(void);

// Start spinning, turning from the side the given point is on.
void duel10_MapCharSpinCreate1(Vec *pos) {
    Process *process;
    s32 *angle;

    duel10_MapCharSpinAmount1 = 10.0f;
    process = duel10_MapCharSpinProcess1 = omAddPrcObj(duel10_MapCharSpinProc1, 10, 0, 0x40);
    angle = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = angle;
    if (pos->x <= duel10_MapChar1->coords.x) {
        *angle = 180;
    } else {
        *angle = 0;
    }
}

extern Process *duel10_MapCharSpinProcess1;
extern f32 duel10_MapCharSpinAmount1;

// Slow the spin down and stop it.
void duel10_MapCharSpinStop1(void) {
    if (duel10_MapCharSpinProcess1 != NULL) {
        while (duel10_MapCharSpinAmount1 >= 0.0f) {
            duel10_MapCharSpinAmount1 -= 1.0f;
            HuPrcVSleep();
        }
        omDelPrcObj(duel10_MapCharSpinProcess1);
        sincosdf(0.0f, &HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[1], &HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[0]);
        HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[4] = -HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[1];
        HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[5] = HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[0];
        HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[2] = HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[3] =
            HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[7] = HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[6] =
                HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[8] = HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[9] =
                    HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[11] = HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[12] =
                        HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[13] = HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[14] = 0.0f;
        HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[10] = HmfModelData[duel10_MapChar1->omObj1->model[0]].mtx[15] = 1.0f;
    }
}


// Make the map character squash and bounce.
void duel10_MapCharBounce1(void) {
    s32 i;
    f32 amp;
    f32 y;

    Hu3DMotionAttrChange(duel10_MapChar1->omObj1->model[0], 5, 0);
    Hu3DMotionSpeedSet(duel10_MapChar1->omObj1->model[0], 1.5f);
    MBDModelMotionWait(duel10_MapChar1);
    amp = 0.5f;
    i = 0;
    do {
        y = 1.0f - cosdf(i) * amp;
        i += 60;
        amp -= 0.013888888888888888;
        HuVecCopyXYZ(&duel10_MapChar1->scale, 1.0f, y, 1.0f);
        HuPrcVSleep();
    } while (i < 2160);
    HuVecCopyXYZ(&duel10_MapChar1->scale, 1.0f, 1.0f, 1.0f);
    omDelPrcObj(NULL);
}


// Play the second map character's action.
void duel10_MapCharBAction(void) {
    omAddPrcObj(duel10_MapCharBounce1, 10, 0, 0);
}


// Put the second map character back to idle.
void duel10_MapCharBIdle(void) {
    Hu3DMotionAttrChange(duel10_MapChar1->omObj1->model[0], 1, 4);
    Hu3DMotionSpeedSet(duel10_MapChar1->omObj1->model[0], 1.0f);
}

// Show the next tutorial message.
void duel10_HelpMesNext(void) {
    if (duel10_HelpMesStep == 1) {
        duel10_MesWinMesShow(duel10_TutorialWork, 0x2524);
    }
    duel10_HelpMesStep++;
}

// Run the scripted tutorial turn.
void duel10_TutorialProc(void) {
    s8 link1, idx1;
    s8 link2, idx2;
    s8 link3, idx3;
    s8 link4, idx4;
    s8 link5, idx5;
    s8 link6, idx6;
    s8 link7, idx7;
    s8 link8, idx8;
    GW_SYSTEM *sys;
    GW_PLAYER *player;
    Process *process;
    Duel10SprWork *spr;
    Object *obj;
    Process *prc;
    Object *obj2;
    Object *partner;
    Object *partner2;
    Process *prc2;
    SpaceData *space;
    GW_PLAYER *player2;
    BellMotion *mot;
    s16 model;
    s32 i;
    f32 f;

    sys = &GwSystem;
    player = MBDGetPlayerStruct(0);
    process = HuPrcCurrentGet();
    duel10_SavedMesSpeed = GwSystem.message_speed;
    GwSystem.message_speed = 1;
    MBDMesSpeedLevelSet(1);
    MBDCameraFocusModeSet(1);
    MBDPlayerMakeWay(0, 1);
    MBDPlayerMakeWay(1, 1);
    MBDCameraZoomSet(1.4f);
    MBDCameraPos3DSet(&MBDGetPlayerStruct(-1)->player_obj->coords);
    HuPrcSleep(1);
    WipeCreateIn(2, 0x10);
    MBDBackTileReqOne();
    duel10_TutorialWork = MBDGuideCreate(&duel10_TutorialMesWinPos, 0);
    HuVecCopyXYZ(&DW->obj->scale, 1.1f, 1.1f, 1.1f);
    DW->obj->coords.x -= 1.0f;
    DW->obj->coords.y -= 2.0f;
    MBDGuideFaceCreate(DW->obj, 2, 0xF, duel10_TutorialMotionTbl[0]);
    MBDGuidePosSet(duel10_TutorialWork, 0x5A, 0);
    omAddPrcObj(duel10_ActorMotionProc, 0x4800, 0, 0)->user_data = DW;
    HuWinAttrChange(DW->window, 0x40, 0x40);
    duel10_EventStub0();
    duel10_EventStub1();
    MBDMasuTypeSet(5, 0xC);
    MBDMasuTypeSet(6, 0xB);
    MBDMasuTypeListInit();
    MBDPlayerMotionSet(-1, -1, 2);
    Hu3DMotionClear(MBDGetPlayerStruct(1)->player_obj->omObj1->model[0]);
    MBDPartnerMotionReset(1);
    HuPrcSleep(3);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(3);
    duel10_ActorJump((Duel10Actor *)duel10_TutorialWork);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x250D);
    sys->current_player_index = 0;
    duel10_TurnLogoShow();
    duel10_DiceEventExec(1);
    duel10_PlayerMoveStart();
    spr = duel10_SpacePictureCreate(0, 0x64, 0x64);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x250E);
    duel10_SpacePictureKill(spr);
    duel10_SpaceLandExec();
    HuPrcSleep(0xA);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x250F);
    duel10_DiceEventExec(1);
    duel10_PlayerMoveStart();
    spr = duel10_SpacePictureCreate(2, 0x64, 0x64);
    duel10_MesWinMesSet((Duel10WindowArgs *)duel10_TutorialWork, 0x2510);
    MBDGuideFaceSet(DW->obj, duel10_TutorialMotionTbl[2]);
    duel10_MesWinWait((Duel10WindowArgs *)duel10_TutorialWork);
    duel10_SpacePictureKill(spr);
    duel10_SpaceLandExec();
    MBDGuideFaceSet(DW->obj, duel10_TutorialMotionTbl[0]);
    duel10_DiceEventExec(1);
    duel10_PlayerMoveStart();
    spr = duel10_SpacePictureCreate(1, 0x64, 0x64);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2511);
    duel10_SpacePictureKill(spr);
    duel10_SpaceLandExec();
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2512);
    duel10_DiceEventExec(1);
    duel10_PlayerMoveStart();
    spr = duel10_SpacePictureCreate(5, 0x64, 0x64);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2513);
    duel10_SpacePictureKill(spr);
    MBDStatusFlipOut(-1);
    duel10_GuideMove(duel10_TutorialWork, -0x1E);
    duel10_PauseAllowedF = 0;
    HuPrcSleep(1);
    GwSystem.minigame_index = -1;
    MBDShopListOpen(0);
    HuPrcSleep(0xF);
    MBDShopListCloseReq();
    while (GwSystem.minigame_index == -1) {
        HuPrcVSleep();
    }
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2514);
    MBDMgCallClose();
    duel10_PauseAllowedF = 1;
    duel10_GuideMove(duel10_TutorialWork, 0x5A);
    MBDStatusFlipIn(-1);
    duel10_DiceEventExec(1);
    duel10_PlayerMoveStart();
    obj = MBDModelCreate(0x3D, 0);
    MBDModelTempAllocFree(obj);
    HuVecCopy3F(&obj->coords, &player->player_obj->coords);
    obj->velocity.x = 100.0f;
    do {
        obj->velocity.x -= 3.0f;
        HuPrcVSleep();
    } while (obj->velocity.x >= 30.0f);
    prc = MBDObjBobCreate(obj, 5.0f, 2.0f);
    spr = duel10_SpacePictureCreate(7, 0x64, 0x64);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2515);
    duel10_SpacePictureKill(spr);
    omDelPrcObj(prc);
    while (obj->velocity.x <= 100.0f) {
        obj->velocity.x += 5.0f;
        HuPrcVSleep();
    }
    MBDModelKill(obj);
    duel10_DiceEventExec(1);
    duel10_PlayerMoveStart();
    MBDHostCreate(&player->player_obj->coords);
    MBDHostLowerQuiet(1);
    MBDHostBobStart();
    HuAudFXPlay(0x1F6);
    MBDHostLightAnim(0);
    MBDHostBobStop();
    MBDHostRaiseExec(2);
    MBDHostKill();
    obj2 = MBDModelCreate(0x38, 0);
    MBDModelTempAllocFree(obj2);
    HuVecCopy3F(&obj2->coords, &MBDGetPlayerPartnerRef(sys->current_player_index, 0)->coords);
    Hu3DMotionAttrChange(obj2->omObj1->model[0], 2, 0);
    HuAudFXPlay(0x1FA);
    MBDModelMotionWait(obj2);
    MBDModelKill(obj2);
    Duel_PowerUpPartners(sys->current_player_index);
    HuPrcChildLink(process, MBDSideBannerCreate(0));
    HuPrcChildWait();
    spr = duel10_SpacePictureCreate(6, 0x64, 0x64);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2516);
    duel10_SpacePictureKill(spr);
    Duel_PowerDownPartners(sys->current_player_index);
    duel10_DiceEventExec(2);
    duel10_PlayerMoveStart();
    MBDDiceTypeNextSet(sys->current_player_index, 1);
    duel10_PlayerTurnBack0();
    duel10_DiceHeldRollStart(1);
    spr = duel10_SpacePictureCreate(4, 0x64, 0x64);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2517);
    duel10_SpacePictureKill(spr);
    duel10_DiceHeldRollRelease();
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2518);
    duel10_PlayerMoveStart();
    player->rev = 0;
    duel10_RoulettePanelShow();
    spr = duel10_SpacePictureCreate(3, 0x64, 0x64);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2519);
    duel10_SpacePictureKill(spr);
    duel10_RouletteListExec();
    duel10_MesWinMesShow(duel10_TutorialWork, 0x251A);
    HuPrcSleep(0xA);
    duel10_ActorJump((Duel10Actor *)duel10_TutorialWork);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x251B);
    MBDStatusFlipOut(-1);
    Hu3DMotionClear(MBDGetPlayerStruct(0)->player_obj->omObj1->model[0]);
    Hu3DMotionClear(MBDGetPlayerStruct(1)->player_obj->omObj1->model[0]);
    MBDPartnerMotionReset(0);
    MBDPartnerMotionReset(1);
    duel10_PauseAllowedF = 0;
    {
        Vec camPos;

        space = MBDMasuGet(0x14);
        MBDCameraFocusModeSet(4);
        MBDCameraFocusVecSet(&camPos);
        HuVecCopy3F(&camPos, &player->player_obj->coords);
        HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&camPos, &space->coords, &camPos, 4.0f));
    }
    i = 0;
    HuPrcChildWait();
    duel10_PauseAllowedF = 1;
    duel10_MesWinMesShow(duel10_TutorialWork, 0x251C);
    duel10_BankPassExec();
    HuPrcSleep(0xA);
    do {
        model = duel10_BankMapModel->omObj1->model[0];
        Hu3DMotionTrackOff(model, HmfModelData[model].motionNo, duel10_BankTexName, 0x4C, 0x46);
        mot = Hu3DModelObjGroupGet(duel10_BankMapModel->omObj1->model[0], duel10_BankTexName);
        mot->unk_14 = (GwSystem.bank_coins - 5) * 60;
        HuAudFXPlay(0x1C7);
        for (f = 0.0f; f >= -60.0f; f -= 4.0f) {
            mot->unk_14 = (GwSystem.bank_coins - 5) * 60 + f;
            HuPrcVSleep();
        }
        if (GwSystem.bank_coins != 0) {
            GwSystem.bank_coins--;
        }
        i++;
        duel10_BankCoinUpdate();
        HuPrcSleep(0xA);
    } while (i < 3);
    duel10_BankPassExec();
    duel10_MesWinMesShow(duel10_TutorialWork, 0x251D);
    duel10_BannerShowWait0();
    MBDCameraFocusModeSet(1);
    MBDMotionSet(duel10_BankMapModel, -1, 2);
    Hu3DMotionClear(duel10_BankMapModel->omObj1->model[0]);
    MBDMasuLinkFind(0xD, &link1, &idx1);
    MBDMoveMasuSet(0, link1, idx1);
    MBDPlayerMakeWay(0, 1);
    MBDPartnerClear(0, 0);
    MBDPartnerEmptyCleanUp(0);
    MBDStatusPartnerFrontHide(0);
    sys->current_player_index = 0;
    duel10_CameraSnap(NULL);
    duel10_BannerShowWait1();
    MBDHostCreate(&player->player_obj->coords);
    MBDHostLowerSe(0);
    MBDHostBobStart();
    duel10_MesWinMesShow(duel10_TutorialWork, 0x251E);
    MBDPlayerMotionSetCur(-1, 6, 0);
    MBDCoinChangeCreate(0, 0xA);
    MBDCoinTakeCreate(0, 0xA);
    HuPrcSleep(0x1E);
    MBDPlayerMotionSetCur(-1, -1, 2);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x251F);
    duel10_PartnerOfferExec(0, 0);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2520);
    duel10_PartnerBurstBoth(0);
    GwSystem.playerIndexVisitingBowser = 2;
    duel10_PartnerOfferExec(0, 1);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2521);
    duel10_BannerShowWait0();
    MBDHostBobStop();
    MBDHostKill();
    MBDMasuLinkFind(7, &link2, &idx2);
    MBDMoveMasuSet(0, link2, idx2);
    MBDMasuLinkFind(8, &link2, &idx2);
    MBDMoveMasuSet(1, link2, idx2);
    MBDPlayerMakeWay(0, 1);
    MBDPlayerMakeWay(1, 1);
    MBDPartnerClear(0, 0);
    MBDPartnerClear(0, 1);
    MBDPartnerClear(1, 0);
    MBDPartnerClear(1, 1);
    MBDPartnerEmptyCleanUp(0);
    MBDPartnerEmptyCleanUp(1);
    MBDStatusPartnerFrontHide(0);
    MBDStatusPartnerBackHide(0);
    MBDStatusPartnerFrontHide(1);
    MBDStatusPartnerBackHide(1);
    MBDPartnerSet(0, 1, 0);
    MBDPartnerSet(1, 2, 1);
    MBDPartnerModelChange(0, 0);
    MBDPartnerModelChange(1, 1);
    MBDPartnerMotionSet(0, 0, -1, 2);
    MBDPartnerMotionSet(1, 1, -1, 2);
    MBDPartnerPosSet(0);
    MBDPartnerPosSet(1);
    MBDStatusPartnerFrontSet(0);
    MBDStatusPartnerBackSet(1);
    MBDMasuTypeSet(9, 5);
    MBDMasuTypeListInit();
    sys->current_player_index = 0;
    duel10_CameraSnap(NULL);
    duel10_BannerShowWait1();
    MBDStatusFlipIn(-1);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2522);
    duel10_PauseAllowedF = 0;
    HuPrcChildLink(process, MBDTurnStartLogoCreate());
    HuPrcChildWait();
    duel10_PauseAllowedF = 1;
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2523);
    duel10_HelpMesStep = 0;
    mbdCoinScatterFunc = duel10_HelpMesNext;
    mbdPartnerResultF = 0xA;
    duel10_PauseAllowedF = 0;
    MBDPartnerAttackDemoExec(0, 0, 1, 1, 1, 0, 0);
    duel10_PauseAllowedF = 1;
    mbdCoinScatterFunc = NULL;
    MBDPartnerSet(1, 2, 1);
    MBDPartnerModelChange(1, 1);
    MBDPartnerMotionSet(1, 1, -1, 2);
    MBDPartnerPosSet(1);
    MBDStatusPartnerBackSet(1);
    duel10_PauseAllowedF = 0;
    HuPrcChildLink(process, MBDTurnStartLogoCreate());
    HuPrcChildWait();
    duel10_PauseAllowedF = 1;
    mbdPartnerResultF = 0xC;
    duel10_PauseAllowedF = 0;
    MBDPartnerAttackDemoExec(0, 0, 1, 0, 0, 0, 0);
    duel10_PauseAllowedF = 1;
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2525);
    duel10_BannerShowWait0();
    duel10_NextTurnStart();
    duel10_CameraSnap(NULL);
    duel10_BannerShowWait1();
    MBDGetPlayerStruct(1);
    duel10_TurnLogoShow();
    duel10_DiceEventExec(1);
    duel10_PlayerMoveStart();
    MBDDiceTypeNextSet(sys->current_player_index, 1);
    duel10_PlayerTurnBack0();
    duel10_DiceEventExec(4);
    duel10_PlayerMoveExec(1, 0);
    MBDDiceNumberKill(1);
    duel10_PauseAllowedF = 0;
    HuPrcChildLink(process, MBDTurnStartLogoCreate());
    HuPrcChildWait();
    duel10_PauseAllowedF = 1;
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2526);
    mbdPartnerResultF = 0xA;
    duel10_PauseAllowedF = 0;
    MBDPartnerAttackDemoExec(1, 1, 0, 0, 1, 0, 0);
    duel10_PauseAllowedF = 1;
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2527);
    duel10_PauseAllowedF = 0;
    HuPrcChildLink(process, MBDTurnStartLogoCreate());
    HuPrcChildWait();
    duel10_PauseAllowedF = 1;
    mbdPartnerResultF = 0;
    duel10_PauseAllowedF = 0;
    MBDPartnerAttackDemoExec(1, 1, -1, 1, 0, 0, 0);
    duel10_PauseAllowedF = 1;
    MBDDiceNumberDraw(1);
    HuPrcChildLink(process, MBDCameraZoomMotStart(1.7f));
    HuPrcChildWait();
    duel10_PlayerMoveStart();
    duel10_PlayerTurnBack1();
    HuPrcSleep(0xA);
    duel10_TurnLogoShow();
    duel10_DiceEventExec(2);
    duel10_PlayerMoveExec(1, 0);
    MBDDiceNumberKill(1);
    HuPrcChildLink(process, MBDCameraZoomMotStart(1.0f));
    HuPrcChildWait();
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2528);
    MBDWinOpen(0x1E00);
    MBDDlgWinChoiceWait(mbdWinId);
    MBDDlgWinCloseCur();
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2529);
    duel10_BannerShowWait0();
    GwPlayer[0].star = 5;
    GwPlayer[1].star = 5;
    MBDMasuLinkFind(5, &link3, &idx3);
    MBDMoveMasuSet(0, link3, idx3);
    MBDMasuLinkFind(6, &link3, &idx3);
    MBDMoveMasuSet(1, link3, idx3);
    MBDPlayerMakeWay(0, 1);
    MBDPlayerMakeWay(1, 1);
    MBDPartnerClear(0, 0);
    MBDPartnerClear(0, 1);
    MBDPartnerClear(1, 0);
    MBDPartnerClear(1, 1);
    MBDPartnerEmptyCleanUp(0);
    MBDPartnerEmptyCleanUp(1);
    MBDStatusPartnerFrontHide(0);
    MBDStatusPartnerBackHide(0);
    MBDStatusPartnerFrontHide(1);
    MBDStatusPartnerBackHide(1);
    MBDMasuTypeSet(6, 0xC);
    MBDMasuTypeSet(5, 0xB);
    MBDMasuTypeSet(0, 6);
    MBDMasuTypeListInit();
    sys->current_player_index = 1;
    duel10_CameraSnap(NULL);
    duel10_BannerShowWait1();
    duel10_MesWinMesShow(duel10_TutorialWork, 0x252A);
    duel10_PartnerAppearExec(1, 1, 0);
    mbdPartnerResultF = 0;
    duel10_PauseAllowedF = 0;
    MBDPartnerAttackDemoExec(1, 1, -1, 1, 0, 0, 0);
    duel10_PauseAllowedF = 1;
    duel10_MesWinMesShow(duel10_TutorialWork, 0x252B);
    {
        Vec camPos;

        player2 = MBDGetPlayerStruct(1);
        HuVecCopy3F(&camPos, &player2->player_obj->coords);
        MBDCameraFocusModeSet(4);
        MBDCameraFocusVecSet(&camPos);
        HuPrcChildLink(process, MBDPosMoveCreate(&camPos, &MBDGetPlayerStruct(0)->player_obj->coords, &camPos, 3.0f));
        HuPrcChildWait();
    }
    sys->current_player_index = 0;
    MBDCameraFocusModeSet(1);
    duel10_PartnerAppearExec(0, 0, 1);
    mbdPartnerResultF = 0xC;
    duel10_PauseAllowedF = 0;
    MBDPartnerAttackDemoExec(0, 0, 1, 0, 2, 0, 0);
    duel10_PauseAllowedF = 1;
    MBDCameraFocusModeSet(3);
    sys->current_player_index = 1;
    duel10_PlayerMoveExec(1, 1);
    sys->current_player_index = 0;
    MBDCameraFocusModeSet(1);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x252C);
    duel10_PartnerBurstBoth(0);
    duel10_PartnerAppearExec(0, 0, 2);
    duel10_DiceEventExec(1);
    duel10_PlayerMoveStart();
    partner = MBDGetPlayerPartnerRef(sys->current_player_index, 0);
    HuPrcChildLink(process, MBDCameraZoomMotStart(2.0f));
    HuPrcChildWait();
    {
        Vec camPos;
        Vec dir;

        player = MBDGetPlayerStruct(0);
        HuVecCopy3F(&camPos, &player->player_obj->coords);
        MBDCameraFocusModeSet(4);
        MBDCameraFocusVecSet(&camPos);
        HuPrcChildLink(process, MBDPosMoveCreate(&camPos, &partner->coords, &camPos, 2.0f));
        HuPrcChildWait();
        MBDVecForwardSet(&dir);
        MBDVecTurnCreate(&partner->rot, &dir, &partner->rot, 8);
        HuPrcSleep(8);
        MBDPartnerMotionLoad(2);
        HuAudFXPlay(0x298);
        MBDPartnerMotionPlay(partner, 1, 0);
        MBDModelMotionWait(partner);
        MBDMotionSet(partner, -1, 2);
        MBDPartnerMotionKillAll();
        HuPrcChildLink(process, MBDPosMoveCreate(&camPos, &player->player_obj->coords, &camPos, 2.0f));
        HuPrcChildWait();
    }
    MBDCameraFocusModeSet(1);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x252D);
    duel10_PartnerBurstBoth(0);
    MBDMasuLinkFind(8, &link4, &idx4);
    MBDMoveMasuSet(1, link4, idx4);
    MBDPlayerMakeWay(1, 1);
    duel10_PartnerGive(1, 1, 1);
    MBDCameraFocusModeSet(3);
    sys->current_player_index = 1;
    duel10_PlayerTurnBack0();
    duel10_PlayerMoveExec(1, 1);
    duel10_PlayerTurnBack1();
    sys->current_player_index = 0;
    MBDCameraFocusModeSet(1);
    duel10_PartnerAppearExec(0, 0, 3);
    mbdPartnerResultF = 0;
    duel10_PauseAllowedF = 0;
    MBDPartnerAttackDemoExec(0, 0, 1, 1, 0, 0, 0);
    duel10_PauseAllowedF = 1;
    MBDCameraFocusModeSet(3);
    sys->current_player_index = 1;
    duel10_PlayerMoveExec(1, 1);
    sys->current_player_index = 0;
    MBDCameraFocusModeSet(1);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x252E);
    MBDMasuLinkFind(5, &link5, &idx5);
    MBDMoveMasuSet(1, link5, idx5);
    MBDPlayerMakeWay(1, 1);
    duel10_PartnerRemove(1, 1);
    HuPrcVSleep();
    duel10_PartnerAppearExec(0, 1, 4);
    HuPrcVSleep();
    duel10_PartnerGive(1, 0, 2);
    {
        Vec camPos;

        player2 = MBDGetPlayerStruct(0);
        HuVecCopy3F(&camPos, &player2->player_obj->coords);
        MBDCameraFocusModeSet(4);
        MBDCameraFocusVecSet(&camPos);
        HuPrcChildLink(process, MBDPosMoveCreate(&camPos, &MBDGetPlayerStruct(1)->player_obj->coords, &camPos, 3.0f));
        HuPrcChildWait();
    }
    sys->current_player_index = 1;
    MBDCameraFocusModeSet(1);
    mbdPartnerAttackedF = 0xA;
    mbdPartnerResultF = 0x10;
    duel10_PauseAllowedF = 0;
    MBDPartnerAttackDemoExec(1, 0, 1, 0, 1, 0, 1);
    duel10_PauseAllowedF = 1;
    duel10_MesWinMesShow(duel10_TutorialWork, 0x252F);
    {
        Vec camPos;

        player2 = MBDGetPlayerStruct(1);
        HuVecCopy3F(&camPos, &player2->player_obj->coords);
        MBDCameraFocusModeSet(4);
        MBDCameraFocusVecSet(&camPos);
        HuPrcChildLink(process, MBDPosMoveCreate(&camPos, &MBDGetPlayerStruct(0)->player_obj->coords, &camPos, 3.0f));
        HuPrcChildWait();
    }
    sys->current_player_index = 0;
    MBDCameraFocusModeSet(1);
    MBDMasuLinkFind(8, &link6, &idx6);
    MBDMoveMasuSet(1, link6, idx6);
    MBDPlayerMakeWay(1, 1);
    duel10_PartnerGive(1, 0, 2);
    duel10_PartnerGive(1, 1, 5);
    MBDCameraFocusModeSet(3);
    sys->current_player_index = 1;
    duel10_PlayerTurnBack0();
    duel10_PlayerMoveExec(1, 1);
    sys->current_player_index = 0;
    MBDCameraFocusModeSet(1);
    {
        Vec camPos;

        player2 = MBDGetPlayerStruct(0);
        HuVecCopy3F(&camPos, &player2->player_obj->coords);
        MBDCameraFocusModeSet(4);
        MBDCameraFocusVecSet(&camPos);
        HuPrcChildLink(process, MBDPosMoveCreate(&camPos, &MBDGetPlayerStruct(1)->player_obj->coords, &camPos, 3.0f));
        HuPrcChildWait();
    }
    sys->current_player_index = 1;
    MBDCameraFocusModeSet(1);
    mbdPartnerResultF = 0;
    duel10_PauseAllowedF = 0;
    MBDPartnerAttackDemoExec(1, 1, -1, 0, 0, 0, 0);
    duel10_PauseAllowedF = 1;
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2530);
    {
        Vec camPos;

        player2 = MBDGetPlayerStruct(1);
        HuVecCopy3F(&camPos, &player2->player_obj->coords);
        MBDCameraFocusModeSet(4);
        MBDCameraFocusVecSet(&camPos);
        HuPrcChildLink(process, MBDPosMoveCreate(&camPos, &MBDGetPlayerStruct(0)->player_obj->coords, &camPos, 3.0f));
        HuPrcChildWait();
    }
    sys->current_player_index = 0;
    MBDCameraFocusModeSet(1);
    duel10_PartnerAppearExec(0, 0, 8);
    mbdPartnerResultF = 0xA;
    duel10_PauseAllowedF = 0;
    MBDPartnerAttackDemoExec(0, 0, 1, 0, 0xC8, 0, 0);
    duel10_PauseAllowedF = 1;
    MBDPartnerMotionReset(1);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2531);
    duel10_PartnerBurstBoth(0);
    duel10_PartnerAppearExec(0, 0, 9);
    mbdPartnerResultF = 0xC;
    duel10_PauseAllowedF = 0;
    MBDPartnerAttackDemoExec(0, 0, 1, 0, 3, 0, 0);
    duel10_PauseAllowedF = 1;
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2532);
    duel10_PartnerBurstBoth(0);
    duel10_PartnerAppearExec(0, 0, 0xA);
    HuPrcVSleep();
    duel10_PartnerGive(1, 0, 2);
    mbdPartnerResultF = 0xA;
    duel10_PauseAllowedF = 0;
    MBDPartnerAttackDemoExec(0, 0, 0, 0, 1, 0, 0);
    duel10_PauseAllowedF = 1;
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2533);
    duel10_PartnerBurstBoth(0);
    GwPlayer[0].star = 5;
    GwPlayer[1].star = 5;
    duel10_PartnerAppearExec(0, 0, 0xB);
    mbdPartnerResultF = 0;
    duel10_PauseAllowedF = 0;
    MBDPartnerAttackDemoExec(0, 0, -1, 3, 0, 0, 0);
    duel10_PauseAllowedF = 1;
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2534);
    mbdPartnerResultF = 0;
    duel10_PauseAllowedF = 0;
    MBDPartnerAttackDemoExec(0, 0, -1, 0, 0, -1, -1);
    duel10_PauseAllowedF = 1;
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2535);
    duel10_PartnerBurstBoth(0);
    duel10_PartnerAppearExec(0, 1, 6);
    duel10_PartnerCoinBonusExec();
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2536);
    MBDMasuLinkFind(9, &link7, &idx7);
    MBDMoveMasuSet(1, link7, idx7);
    MBDPlayerMakeWay(1, 1);
    duel10_PartnerAppearExec(0, 0, 7);
    duel10_DiceEventExec(1);
    duel10_PlayerMoveStart();
    {
        Vec dir;
        Vec oldRot;

        player = MBDGetPlayerStruct(0);
        MBDVecForwardSet(&dir);
        MBDVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 8);
        MBDPlayerMotionSet(-1, -1, 2);
        MBDPartnerMotionLoad(7);
        partner2 = MBDGetPlayerPartnerRef(sys->current_player_index, 0);
        MBDVecDirGet((s32)&partner2->coords, (s32)&player->player_obj->coords, &dir);
        HuVecCopy3F(&oldRot, &partner2->rot);
        MBDVecTurnCreate(&partner2->rot, &dir, &partner2->rot, 2);
        MBDPartnerMotionPlay(partner2, 2, 0);
        HuPrcSleep(5);
        HuPrcChildLink(HuPrcCurrentGet(), MBDCameraZoomMotStart(2.0f));
        MBDDiceRollPredecidedSet(sys->current_player_index, 1);
        MBDDiceTypeNextSet(sys->current_player_index, 2);
        prc2 = MBDKakusiStarCreate(sys->current_player_index);
        GWBoardFlagSet(0x11);
        MBDModelMotionWait(partner2);
        MBDPartnerMotionPlay(partner2, 3, 2);
        HuPrcSleep(0x14);
        MBDMotionShiftSet(partner2, -1, 0, 5, 2);
        MBDVecTurnCreate(&partner2->rot, &oldRot, &partner2->rot, 6);
        HuPrcSleep(6);
        MBDPartnerMotionKillAll();
        MBDCameraFocusModeSet(1);
        GWBoardFlagClear(0x11);
        MBDDiceRollSfxPlay(sys->current_player_index);
        HuPrcChildLink(process, prc2);
        HuPrcChildWait();
    }
    duel10_PlayerMoveStart();
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2537);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2538);
    MBDCoinChangeCreate(sys->current_player_index, -0x1E);
    MBDCoinTakeCreate(sys->current_player_index, -0x1E);
    HuPrcSleep(0x1E);
    duel10_PartnerBurstBoth(0);
    MBDCameraFocusModeSet(3);
    MBDMasuLinkFind(9, &link8, &idx8);
    MBDMoveMasuSet(1, link8, idx8);
    MBDPlayerMakeWay(1, 1);
    {
        Vec pos[2];

        space = MBDMasuGet(8);
        HuVecCopy3F(&pos[0], &space->coords);
        pos[0].x += 10.0f;
        HuVecCopy3F(&pos[1], &space->coords);
        pos[1].x -= 10.0f;
        player = MBDGetPlayerStruct(0);
        MBDVecDirGet((s32)&player->player_obj->coords, (s32)&pos[0], &player->player_obj->rot);
        MBDMotionSet(player->player_obj, 0, 2);
        HuPrcChildLink(process, EBF2C(&player->player_obj->coords, &pos[0], &player->player_obj->coords, 0x1E));
        player = MBDGetPlayerStruct(1);
        MBDVecDirGet((s32)&player->player_obj->coords, (s32)&pos[0], &player->player_obj->rot);
        MBDMotionSet(player->player_obj, 0, 2);
        HuPrcChildLink(process, EBF2C(&player->player_obj->coords, &pos[1], &player->player_obj->coords, 0x1E));
        HuPrcChildWait();
        MBDVecForwardSet(&pos[0]);
        MBDVecForwardSet(&pos[1]);
        player = MBDGetPlayerStruct(0);
        MBDMotionSet(player->player_obj, -1, 2);
        MBDVecTurnCreate(&player->player_obj->rot, &pos[0], &player->player_obj->rot, 8);
        player = MBDGetPlayerStruct(1);
        MBDMotionSet(player->player_obj, -1, 2);
        MBDVecTurnCreate(&player->player_obj->rot, &pos[1], &player->player_obj->rot, 8);
    }
    HuPrcSleep(8);
    duel10_MesWinMesShow(duel10_TutorialWork, 0x2539);
    MBDGuideFaceSet(DW->obj, duel10_TutorialMotionTbl[6]);
    HuPrcSleep(0x1E);
    GwSystem.message_speed = duel10_SavedMesSpeed;
    HuAudSeqFadeOut(0x3C);
    WipeCreateOut(2, 0x10);
    HuPrcSleep(0x10);
    MBDGuideKill(duel10_TutorialWork);
    MBDExit();
    MBDOvlCallClose();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

s32 duel10_OpponentAheadGet(void);
void MBDMasuEventTblAdd(void *);
void MBDMoveStepHookSet(void *);
void MBDHatenaSpaceFuncSet(void *);
void MBDCameraFocusProc(void);
extern s32 duel10_TutorialEventTblA;
extern s32 duel10_TutorialEventTblB;

// Set up the board overlay.
void duel10_OvlStart(void) {
    HuAudSeqPlay(11);
    Hu3DCamInit(2);
    duel10_ObjectSetup();
    omSysObjInit();
    MBDMasuEventTblAdd(&duel10_TutorialEventTblA);
    MBDMasuEventTblAdd(&duel10_TutorialEventTblB);
    MBDHatenaSpaceFuncSet(duel10_RoulettePanelShow);
    MBDMoveStepHookSet(duel10_OpponentAheadGet);
    omAddPrcObj(duel10_TutorialProc, 0xEFFF, 0x2000, 0);
    omAddPrcObj(MBDCameraFocusProc, 0x1005, 0, 0);
    omPrcSetStatBit(omAddPrcObj(duel10_PadProc, 0x1005, 0, 0), 0x80);
}


// Computer player: the score of the current front partner, or 0 without one.
s16 duel10_CpuFrontPartnerScoreGet(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s16 table[] = {
        40, 90, 30, 50, 90, 10,
        80, 15, 60, 80, 70, 90
    };

    if (player->stats.partners.frontID == -1) {
        return 0;
    }
    return table[player->stats.partners.frontID];
}

// Pulse the color of a message window.
void duel10_MesWinFlashProc(void) {
    struct {
        s32 win;
    } *data;
    f32 b;
    f32 a;
    s32 win;
    u8 c;
    s32 t;
    s16 x;
    s16 y;

    c = 0x43;
    data = HuPrcCurrentGet()->user_data;
    b = 0.0f;
    a = 90.0f;
    win = data->win;
    ((void (*)(s16, s32, s32, s32))HuWinBGColSet)(win, 0x43, 0x80, 1);
    while (TRUE) {
        if (duel10_MesWinFlashF != 0) {
            t = (s16)(sindf(a) * 128.0f);
            if (t < 0) {
                t = -t;
            }
            x = t;
            a += 6.0f;
            if (a > 360.0f) {
                a -= 360.0f;
            }
            t = (s16)(sindf(b) * 64.0f);
            if (t < 0) {
                t = -t;
            }
            y = t;
            b += 3.0f;
            if (b > 360.0f) {
                b -= 360.0f;
            }
            ((void (*)(s16, s32, s32, s32))HuWinBGColSet)(win, c, x & 0xFF, y & 0xFF);
        }
        HuPrcVSleep();
    }
}

// Spin the partner roulette until the player presses A (or the computer stops it) and leave the
// partner ID in duel10_StartPartnerId.
void duel10_RouletteProc(void) {
    DuelSprPos3 pos = duel10_RouletteSprPos;
    DuelFile6 files = duel10_RouletteSprFiles;
    u8 order[32];
    DuelSfx12 sfx;
    s32 player = *(s32 *)HuPrcCurrentGet()->user_data;
    s32 handle;
    s16 win;
    Process *spin = NULL;
    s32 mode;
    s32 count = 11;
    DuelItemWindow *w;
    void *data;
    s32 stop;
    s32 wait;
    s32 ang;
    s32 i;
    u8 *p;

    duel10_PauseAllowedF = 0;
    mbItemBtnF = 0;
    if (player == 0) {
        mode = GwSystem.playerIndexVisitingBowser & 0xFF;
    } else {
        mode = (GwSystem.playerIndexVisitingBowser / 256) & 0xFF;
    }
    win = HuWinCreate(60, -160, 200, 160, 0, 0);
    HuWinBGColSet(win, 0x43, 5, 1);
    HuWinBGTPLvlSet(win, 0xC0);
    if (mode == 2) {
        spin = omAddPrcObj(duel10_MesWinFlashProc, 10, 0, 0x40);
        spin->user_data = HuMemMemoryAlloc(spin->heap, 0x10);
        *(s32 *)spin->user_data = win;
    }
    w = MBDSprSetCreate(3, 0);
    for (i = 0; i < 3; i++) {
        data = DataRead(files.f[player * 3 + i]);
        w->sprites[i] = HuSprResRead(data);
        HuSprResSet(w->group, i, w->sprites[i], 0);
        HuSprPriSet(w->group, i, i + 1);
        HuSprAttrSet(w->group, i, 0);
        HuSprPosSet(w->group, i, pos.p[i].x, pos.p[i].y);
        DataClose(data);
        if (i == 2) {
            HuSprAnmSet(w->group, 2, MBDRand(12.0f), 0);
        }
    }
    for (ang = 90; ang < 180; ang += 15) {
        for (i = 0; i < 3; i++) {
            HuSprPosSet(w->group, i, pos.p[i].x, pos.p[i].y + 215 + sindf(ang) * -200.0f);
        }
        HuWinPosSet(win, 60, sindf(ang) * -200.0f + 55.0f);
        HuPrcVSleep();
    }
    for (ang = 0; ang < 180; ang += 20) {
        for (i = 0; i < 3; i++) {
            HuSprPosSet(w->group, i, pos.p[i].x, pos.p[i].y + 215 + sindf(ang) * -50.0f);
        }
        HuWinPosSet(win, 60, sindf(ang) * -50.0f + 55.0f);
        HuPrcVSleep();
    }
    for (ang = 0; ang < 180; ang += 20) {
        for (i = 0; i < 3; i++) {
            HuSprPosSet(w->group, i, pos.p[i].x, pos.p[i].y + 215 + sindf(ang) * -30.0f);
        }
        HuWinPosSet(win, 60, sindf(ang) * -30.0f + 55.0f);
        HuPrcVSleep();
    }
    if (MBDPlayerComCheck(-1) != 0) {
        stop = MBDRand(10.0f) + 100;
    } else {
        stop = -1;
    }
    handle = MBDHelpWinPosCreate(0x13, 0xB9, 0);
    duel10_MesWinFlashF = 1;
    do {
        MBDArrayShuffle(order, 11);
        for (i = 0; i <= count; i++) {
            HuAudFXPlay(0x1C8);
            HuSprAnmSet(w->group, 2, order[i], 0);
            HuSprAnmModeSet(w->group, 2, 1);
            wait = (mode == 2) ? 15 : 1;
            while (1) {
                if (stop > 0) {
                    if (--stop == 0) {
                        break;
                    }
                } else if (ContBtnDown[GwPlayer[player].pad] & 0x8000) {
                    break;
                }
                HuPrcVSleep();
                if (--wait == 0) {
                    break;
                }
            }
            if (wait != 0) {
                break;
            }
        }
    } while (i == count + 1);
    sfx = duel10_RouletteSfxTbl;
    HuAudFXPlay(sfx.s[order[i]]);
    duel10_MesWinFlashF = 0;
    if (player == 0) {
        if (mode == 2) {
            GwSystem.playerIndexVisitingBowser &= 0xFF00;
        } else {
            GwSystem.playerIndexVisitingBowser++;
        }
    } else {
        if (mode == 2) {
            GwSystem.playerIndexVisitingBowser &= 0xFF;
        } else {
            GwSystem.playerIndexVisitingBowser += 0x100;
        }
    }
    HuPrcSleep(30);
    duel10_StartPartnerId = order[i];
    MBDHelpWinKill(handle);
    if (spin != NULL) {
        omDelPrcObj(spin);
    }
    MBDSprSetKill(w);
    HuWinKill(win);
    duel10_PauseAllowedF = 1;
    mbItemBtnF = 1;
    omDelPrcObj(NULL);
}

#define EBF2C4 ((Process * (*)(Vec *, Vec *, Vec *, s32)) MBDPlayerPosMoveCreate)

// Walk a player to their starting box, run the partner roulette and bring the partner out. Returns
// the partner ID.
s32 duel10_StartWalkExec(s32 playerIndex) {
    Vec rot;
    Vec cam;
    Vec pos;
    Object *smoke[4];
    Vec unused[2];
    DuelVecTbl4 offs;
    Vec2f unused2;
    SpaceData *from = MBDMasuGet(duel10_StartFromMasuTbl[playerIndex * 6]);
    SpaceData *to = MBDMasuGet(duel10_StartToMasuTbl[playerIndex * 6]);
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);
    Process *process;
    Object *base;
    Object *partner;
    SpaceData *space;
    Vec *back;
    s32 mode;
    s32 i;

    if (playerIndex == 0) {
        mode = GwSystem.playerIndexVisitingBowser & 0xFF;
    } else {
        mode = (GwSystem.playerIndexVisitingBowser / 256) & 0xFF;
    }
    if (mode == 2) {
        MBDDlgWinExec(0x16, 0x1F07);
    }
    HuVecCopy3F(&cam, &player->player_obj->coords);
    MBDCameraFocusModeSet(4);
    MBDCameraFocusVecSet(&cam);
    HuVecCopy3F(&pos, &from->coords);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&cam, &pos, &cam, 3.0f));
    MBDPlayerMotionSetCur(-1, 0, 2);
    MBDVecDirGet((s32)&player->player_obj->coords, (s32)&from->coords, &player->player_obj->rot);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&player->player_obj->coords, &from->coords, &player->player_obj->coords, 3.0f));
    HuPrcChildWait();
    MBDVecDirGet((s32)&player->player_obj->coords, (s32)&to->coords, &player->player_obj->rot);
    MBDPlayerMotionSetCur(-1, 7, 0);
    HuPrcSleep(8);
    HuAudFXPlay(0x1C9);
    if (playerIndex == 0) {
        duel10_MapCharSpinCreate0(&player->player_obj->coords);
    } else {
        duel10_MapCharSpinCreate1(&player->player_obj->coords);
    }
    MBDModelMotionWait(player->player_obj);
    MBDPlayerMotionSetCur(-1, -1, 2);
    duel10_StartPartnerId = -1;
    process = omAddPrcObj(duel10_RouletteProc, 10, 0, 0x40);
    process->user_data = HuMemMemoryAlloc(process->heap, 0x10);
    *(s32 *)process->user_data = playerIndex;
    space = MBDMasuGet(duel10_HopMasuTbl[playerIndex * 6]);
    MBDVecDirGet((s32)&player->player_obj->coords, (s32)&space->coords, &player->player_obj->rot);
    MBDPlayerMotionSetCur(-1, 0, 2);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&player->player_obj->coords, &space->coords, &player->player_obj->coords, 2.0f));
    HuPrcChildWait();
    MBDPlayerMotionSetCur(-1, -1, 2);
    MBDVecForwardSet(&rot);
    MBDVecTurnCreate(&player->player_obj->rot, &rot, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    while (duel10_StartPartnerId == -1) {
        HuPrcVSleep();
    }
    HuVecCopy3F(&pos, &to->coords);
    pos.y += 26.0f;
    HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&cam, &pos, &cam, 2.0f));
    HuPrcChildWait();
    if (playerIndex == 0) {
        duel10_MapCharSpinStop0();
    } else {
        duel10_MapCharSpinStop1();
    }
    base = MBDModelCreate(0x35, 0);
    MBDModelDispOff(base);
    partner = MBDPartnerModelCreate(duel10_StartPartnerId);
    HuVecCopy3F(&partner->coords, &to->coords);
    partner->coords.y += 26.0f;
    MBDModelDispOff(partner);
    HuAudFXPlay(0x1CA);
    if (playerIndex == 0) {
        duel10_MapCharAAction();
    } else {
        duel10_MapCharBAction();
    }
    HuPrcSleep(20);
    offs = duel10_PartnerOfsTbl;
    for (i = 0; i < 4; i++) {
        smoke[i] = MBDModelLinkCreate(base);
        Hu3DModelTaskModeSet(smoke[i]->omObj1->model[0], 0x800);
        Hu3DModelAttrChange(smoke[i]->omObj1->model[0], 0x180, 0);
        Hu3DMotionAttrChange(smoke[i]->omObj1->model[0], 2, 0);
        HuVecCopy3F(&smoke[i]->coords, &to->coords);
        smoke[i]->velocity.x = 26.0f;
        smoke[i]->coords.x += offs.v[i].x;
        smoke[i]->coords.y += offs.v[i].y;
        smoke[i]->coords.z += offs.v[i].z;
        if (i == 3) {
            MBDModelDispOn(partner);
        }
        HuPrcSleep(5);
    }
    HuPrcSleep(25);
    for (i = 0; i < 4; i++) {
        MBDModelKill(smoke[i]);
    }
    MBDModelKill(base);
    MBDCameraFocusModeSet(5);
    MBDFocusObjSet(partner);
    back = &MBDMasuGet(duel10_StartFromMasuTbl[playerIndex * 6])->coords;
    MBDVecDirGet((s32)&partner->coords, (s32)back, &partner->rot);
    partner->velocity.x = partner->coords.y;
    partner->coords.y = 0.0f;
    MBDObjJumpStart(partner, 2.0f, -0.255f);
    HuPrcChildLink(HuPrcCurrentGet(), EBF2C4(&partner->coords, back, &partner->coords, 20));
    HuPrcChildWait();
    MBDObjJumpWait(partner);
    if (playerIndex == 0) {
        duel10_MapCharAIdle();
    } else {
        duel10_MapCharBIdle();
    }
    MBDCameraFocusModeSet(4);
    MBDCameraFocusVecSet(&cam);
    HuVecCopy3F(&cam, &partner->coords);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&cam, &player->player_obj->coords, &cam, 2.0f));
    HuPrcChildWait();
    MBDCameraFocusModeSet(1);
    duel10_ActivePartner = partner;
    return duel10_StartPartnerId;
}

typedef struct DuelComKeys {
    /* 0x00 */ s16 v[4];
} DuelComKeys;

typedef struct DuelPadMasks {
    /* 0x00 */ u8 v[4];
} DuelPadMasks;

typedef struct Duel10Vec3 {
    Vec v[3];
} Duel10Vec3;

extern const Duel10Vec3 duel10_BurstDirTbl;
extern s16 mbdDlgWinId;
extern const DuelPadMasks duel10_TutorialPadMasks;
extern const DuelComKeys duel10_TutorialComKeys;
void MBDDlgWinSpeakerCreate(s32, s32);
void MBDDlgWinClose(void);
void MBDDlgWinKill(void);
void MBDPartnerOfsGet(s32, Vec *, Vec *);
void MBDPlayerPathDirGet(s32, Vec *, Vec *);
s32 MBDMesSpeedGet(void);
void MBDPartnerDescExec(s32);

// Offer a partner to a player.
void duel10_PartnerOfferExec(s32 playerIndex, s32 moveCursorF) {
    Vec pos;
    DuelPadMasks masks;
    DuelComKeys keys;
    Duel10Vec3 dirs;
    Vec left;
    Vec right;
    Vec leftDir;
    Vec rightDir;
    GW_PLAYER *player;
    Object *partner;
    s32 i;
    s32 result;
    s16 choice;

    player = MBDGetPlayerStruct(-1);
    masks = duel10_TutorialPadMasks;
    keys = duel10_TutorialComKeys;
    if ((*(s32 *)&player->stats.partners.frontID & 0xFFFF0000) == 0xFFFF0000) {
        HuAudFXPlay(0x159);
        MBDDlgWinExec(0x16, 0x1F04);
        result = duel10_StartWalkExec(playerIndex);
    retry1:
        MBDDlgWinSpeakerCreate(0x16, 0x1F05);
        if (MBDPlayerComCheck((s16)playerIndex) == 0) {
            HuWinPadMaskSet(mbdDlgWinId, masks.v[GwPlayer[playerIndex].pad]);
            keys.v[GwPlayer[playerIndex].pad] = -1;
            HuWinComKeyGet(keys.v[0], keys.v[1], keys.v[2], keys.v[3]);
        } else {
            if (moveCursorF != 0) {
                keys.v[GwPlayer[playerIndex].pad] = 0x400;
                HuWinComKeyWait(keys.v[0], keys.v[1], keys.v[2], keys.v[3], MBDMesSpeedGet());
            }
            keys.v[GwPlayer[playerIndex].pad] = -0x8000;
            HuWinComKeyWait(keys.v[0], keys.v[1], keys.v[2], keys.v[3], MBDMesSpeedGet());
            HuWinAttrChange(mbdDlgWinId, 2, 2);
        }
        choice = HuWinChoiceWait(mbdDlgWinId, 0, 1);
        keys.v[GwPlayer[playerIndex].pad] = 0;
        MBDDlgWinClose();
        MBDDlgWinKill();
        if (choice == 2) {
            duel10_MapViewExec();
            goto retry1;
        }
        if (choice == 3) {
            mbItemBtnF = 0;
            MBDPartnerDescExec(playerIndex);
            mbItemBtnF = 1;
            goto retry1;
        }
    } else {
        MBDDlgWinExec(0x16, 0x1F02);
    retry2:
        MBDDlgWinSpeakerCreate(0x16, 0x1F03);
        if (MBDPlayerComCheck((s16)playerIndex) == 0) {
            HuWinPadMaskSet(mbdDlgWinId, masks.v[GwPlayer[playerIndex].pad]);
            keys.v[GwPlayer[playerIndex].pad] = -1;
            HuWinComKeyGet(keys.v[0], keys.v[1], keys.v[2], keys.v[3]);
        } else {
            if (player->stats.partners.backID == -1 || ((s32(*)(void))duel10_CpuFrontPartnerScoreGet)() >= MBDRand(100.0f)) {
                keys.v[GwPlayer[playerIndex].pad] = 0x400;
                HuWinComKeyWait(keys.v[0], keys.v[1], keys.v[2], keys.v[3], MBDMesSpeedGet());
            }
            keys.v[GwPlayer[playerIndex].pad] = -0x8000;
            HuWinComKeyWait(keys.v[0], keys.v[1], keys.v[2], keys.v[3], MBDMesSpeedGet());
            HuWinAttrChange(mbdDlgWinId, 2, 2);
        }
        choice = HuWinChoiceWait(mbdDlgWinId, 0, 1);
        keys.v[GwPlayer[playerIndex].pad] = 0;
        MBDDlgWinClose();
        MBDDlgWinKill();
        if (choice == 2) {
            duel10_MapViewExec();
            goto retry2;
        }
        if (choice == 3) {
            mbItemBtnF = 0;
            MBDPartnerDescExec(playerIndex);
            mbItemBtnF = 1;
            goto retry2;
        }
        partner = MBDGetPlayerPartnerRef(playerIndex, choice);
        if (partner != NULL) {
            HuVecCopy3F(&pos, &partner->coords);
            pos.y += 2.0f;
            dirs = duel10_BurstDirTbl;
            for (i = 0; i < 3; i++) {
                HuPrcChildLink(HuPrcCurrentGet(), MBDModelAnimCreate(0x4E, &pos, &dirs.v[i], 3.0f));
            }
            HuPrcVSleep();
            HuAudFXPlay(0x1CB);
            MBDModelDispOff(partner);
            HuPrcChildWait();
            MBDPartnerClear(playerIndex, choice);
            MBDPartnerEmptyCleanUp(playerIndex);
            MBDStatusPartnerFrontHide(playerIndex);
            MBDStatusPartnerBackHide(playerIndex);
        }
        result = duel10_StartWalkExec(playerIndex);
    }
    MBDPartnerOfsGet(playerIndex, &left, &right);
    MBDPlayerPathDirGet(playerIndex, &leftDir, &rightDir);
    MBDMotionShiftSet(duel10_ActivePartner, 0, 0, 5, 2);
    if (choice == 0) {
        HuVecAdd(&left, &player->player_obj->coords, &left);
        MBDVecDirGet((s32)&duel10_ActivePartner->coords, (s32)&left, &duel10_ActivePartner->rot);
        HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&duel10_ActivePartner->coords, &left, &duel10_ActivePartner->coords, 3.0f));
        HuPrcChildWait();
        HuPrcChildLink(HuPrcCurrentGet(),
                       ((Process * (*)(Vec *, Vec *, Vec *, s32)) MBDVecTurnCreate)(&duel10_ActivePartner->rot, &leftDir, &duel10_ActivePartner->rot, 7));
    } else {
        HuVecAdd(&right, &player->player_obj->coords, &right);
        MBDVecDirGet((s32)&duel10_ActivePartner->coords, (s32)&right, &duel10_ActivePartner->rot);
        HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&duel10_ActivePartner->coords, &right, &duel10_ActivePartner->coords, 3.0f));
        HuPrcChildWait();
        HuPrcChildLink(HuPrcCurrentGet(),
                       ((Process * (*)(Vec *, Vec *, Vec *, s32)) MBDVecTurnCreate)(&duel10_ActivePartner->rot, &rightDir, &duel10_ActivePartner->rot, 7));
    }
    HuPrcChildWait();
    MBDModelKill(duel10_ActivePartner);
    MBDPartnerSet(playerIndex, (s16)result, choice);
    MBDPartnerModelChange(playerIndex, choice);
    MBDPartnerMotionSet(playerIndex, 0, -1, 2);
    MBDPartnerMotionSet(playerIndex, 1, -1, 2);
    MBDPartnerPosSet(playerIndex);
    MBDStatusPartnerFrontSet(playerIndex);
    MBDStatusPartnerBackSet(playerIndex);
}

// Give a player a partner and show it.
void duel10_PartnerGive(s32 player, s32 slot, s32 partnerNo) {
    MBDPartnerSet(player, partnerNo, slot);
    MBDPartnerModelChange(player, slot);
    MBDPartnerMotionSet(player, slot, -1, 2);
    MBDPartnerPosSet(player);
    MBDStatusPartnerFrontSet(player);
    MBDStatusPartnerBackSet(player);
}

// Take a partner away from a player.
void duel10_PartnerRemove(s32 player, s32 slot) {
    MBDPartnerClear(player, slot);
    MBDPartnerModelKill(player);
    MBDStatusPartnerFrontHide(player);
    MBDStatusPartnerBackHide(player);
}

extern const Duel10Vec3 duel10_BurstDirTbl;
void MBDPartnerOfsGet(s32, Vec *, Vec *);

// Show a burst effect at the side of a player.
void duel10_PartnerSideBurstExec(s32 player, s32 side) {
    Vec left;
    Vec right;
    Vec pos;
    Duel10Vec3 dirs;
    GW_PLAYER *gp;
    s32 i;

    gp = MBDGetPlayerStruct(player);
    MBDPartnerOfsGet(player, &left, &right);
    HuVecAdd(&left, &gp->player_obj->coords, &left);
    HuVecAdd(&right, &gp->player_obj->coords, &right);
    HuVecCopy3F(&pos, (side == 0) ? &left : &right);
    pos.y += 2.0f;
    dirs = duel10_BurstDirTbl;
    for (i = 0; i < 3; i++) {
        HuPrcChildLink(HuPrcCurrentGet(), MBDModelAnimCreate(0x4E, &pos, &dirs.v[i], 3.0f));
    }
    HuAudFXPlay(0x1CB);
}

// Give a player a partner, which appears out of a burst.
void duel10_PartnerAppearExec(s32 player, s32 slot, s32 partnerNo) {
    Vec pos;
    Duel10Vec3 dirs;
    Object *partner;
    s32 i;

    duel10_PartnerGive(player, slot, partnerNo);
    partner = MBDGetPlayerPartnerRef(player, slot);
    MBDModelDispOff(partner);
    HuVecCopy3F(&pos, &partner->coords);
    pos.y += 2.0f;
    dirs = duel10_BurstDirTbl;
    for (i = 0; i < 3; i++) {
        HuPrcChildLink(HuPrcCurrentGet(), MBDModelAnimCreate(0x4E, &pos, &dirs.v[i], 3.0f));
    }
    HuAudFXPlay(0x1CB);
    HuPrcSleep(20);
    MBDModelDispOn(partner);
    HuPrcChildWait();
}

// Take both of a player's partners away in a burst.
void duel10_PartnerBurstBoth(s32 player) {
    Vec pos;
    Duel10Vec3 dirs;
    Object *partner;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        partner = MBDGetPlayerPartnerRef(player, i);
        if (partner != NULL) {
            HuVecCopy3F(&pos, &partner->coords);
            pos.y += 2.0f;
            dirs = duel10_BurstDirTbl;
            for (j = 0; j < 3; j++) {
                HuPrcChildLink(HuPrcCurrentGet(), MBDModelAnimCreate(0x4E, &pos, &dirs.v[j], 3.0f));
            }
            MBDModelDispOff(partner);
        }
    }
    HuAudFXPlay(0x1CB);
    HuPrcChildWait();
    MBDPartnerClear(player, 0);
    MBDPartnerClear(player, 1);
    MBDPartnerModelKill(player);
    MBDStatusPartnerFrontHide(player);
    MBDStatusPartnerBackHide(player);
}

void MBDPartnerMotionPlayShift(Object *, s16, s16, s16, s32);
void HuMtxRotXF(f32 *, f32);

// If the current player has Snifit, show its bonus of 4 coins.
void duel10_PartnerCoinBonusExec(void) {
    Vec rot;
    Vec oldRot;
    Vec cam;
    Vec pos;
    s32 playerNo = GwSystem.current_player_index;
    GW_PLAYER *player = MBDGetPlayerStruct(playerNo);
    s32 count = 4;
    Object *partner;
    Object *coin;
    f32 scale;
    s32 i;
    s32 j;

    if (player->stats.partners.frontID == 6 || player->stats.partners.backID == 6) {
        MBDPartnerMotionLoad(6);
        if (player->stats.partners.backID == 6) {
            partner = MBDGetPlayerPartnerRef(playerNo, 1);
        } else {
            partner = MBDGetPlayerPartnerRef(playerNo, 0);
        }
        HuPrcChildLink(HuPrcCurrentGet(), MBDCameraZoomMotStart(2.0f));
        HuPrcChildWait();
        HuVecCopy3F(&cam, &player->player_obj->coords);
        MBDCameraFocusModeSet(4);
        MBDCameraFocusVecSet(&cam);
        HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&cam, &partner->coords, &cam, 2.0f));
        HuPrcChildWait();
        MBDVecDirGet((s32)&partner->coords, (s32)&player->player_obj->coords, &rot);
        HuVecCopy3F(&oldRot, &partner->rot);
        MBDVecTurnCreate(&partner->rot, &rot, &partner->rot, 8);
        HuPrcSleep(8);
        for (i = 0; i < 31; i += 5) {
            HuMtxRotXF(HmfModelData[partner->omObj1->model[0]].mtx, -i);
            partner->velocity.x += 1.0f;
            HuPrcVSleep();
        }
        MBDPartnerMotionPlayShift(partner, 2, 0, 5, 2);
        coin = NULL;
        for (i = 0; i < count; i++) {
            if (coin != NULL) {
                for (j = 6; j < 12; j++) {
                    scale = j / 6.0f + 0.5f;
                    if (scale > 1.0f) {
                        scale = 1.0f;
                    }
                    HuVecCopyXYZ(&coin->scale, scale, scale, scale);
                    HuMtxRotYF(HmfModelData[coin->omObj1->model[0]].mtx, j * 40);
                    HuPrcVSleep();
                }
            } else {
                HuPrcSleep(3);
                HuVecCopy3F(&pos, &partner->coords);
                pos.y += 12.0f;
                MBDModelAnimCreate(0x4E, &pos, NULL, 1.0f);
                HuPrcSleep(1);
            }
            if (coin != NULL) {
                MBDCoinTakeCreate(playerNo, 1);
                MBDModelKill(coin);
                HuVecCopy3F(&pos, &partner->coords);
                pos.y += 12.0f;
                MBDModelAnimCreate(0x4E, &pos, NULL, 1.0f);
            }
            coin = MBDModelCreate(0x1C, 0);
            coin->velocity.x = 13.0f;
            HuVecCopy3F(&coin->coords, &partner->coords);
            HuVecCopyXYZ(&coin->scale, 0.0f, 0.0f, 0.0f);
            MBDObjJumpStart(coin, 2.0f, -0.2f);
            EBF2C4(&coin->coords, &player->player_obj->coords, &coin->coords, 10);
            HuAudFXPlay(0x200);
            for (j = 0; j < 6; j++) {
                scale = j / 6.0f;
                if (scale > 1.0f) {
                    scale = 1.0f;
                }
                HuVecCopyXYZ(&coin->scale, scale, scale, scale);
                HuMtxRotYF(HmfModelData[coin->omObj1->model[0]].mtx, j * 40);
                HuPrcVSleep();
            }
        }
        for (j = 6; j < 12; j++) {
            scale = j / 6.0f;
            if (scale > 1.0f) {
                scale = 1.0f;
            }
            HuVecCopyXYZ(&coin->scale, scale, scale, scale);
            HuMtxRotYF(HmfModelData[coin->omObj1->model[0]].mtx, j * 40);
            HuPrcVSleep();
        }
        MBDCoinTakeCreate(playerNo, 1);
        MBDModelKill(coin);
        MBDMotionSet(partner, -1, 2);
        for (i = 30; i >= 0; i -= 10) {
            HuMtxRotXF(HmfModelData[partner->omObj1->model[0]].mtx, -i);
            partner->velocity.x -= 2.0f;
            HuPrcVSleep();
        }
        partner->velocity.x = 0.0f;
        MBDVecTurnCreate(&partner->rot, &oldRot, &partner->rot, 4);
        HuPrcSleep(4);
        MBDPartnerMotionKillAll();
        HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&cam, &player->player_obj->coords, &cam, 2.0f));
        HuPrcChildWait();
        MBDCameraFocusModeSet(1);
    }
}

// Play the bank's animation for passing it, which takes one coin from the bank.
void duel10_BankPassExec(void) {
    BellMotion *motion;
    f32 frame;

    MBDMotionSet(duel10_BankMapModel, 2, 0);
    Hu3DMotionTrackOff(duel10_BankMapModel->omObj1->model[0], HmfModelData[duel10_BankMapModel->omObj1->model[0]].motionNo, duel10_BankTexName, 0x4C, 0x46);
    Hu3DMotionTrackOff(duel10_BankMapModel->omObj1->model[0], duel10_BankMapModel->omObj1->motion[2], duel10_BankTexName, 0x4C, 0x46);
    Hu3DModelObjGroupGet(duel10_BankMapModel->omObj1->model[0], duel10_BankTexName)->unk_14 = (GwSystem.bank_coins - 5) * 60;
    HuPrcSleep(10);
    HuAudFXPlay(0x1C5);
    MBDModelMotionWait(duel10_BankMapModel);
    HuAudFXPlay(0x1C7);
    Hu3DMotionTrackOff(duel10_BankMapModel->omObj1->model[0], HmfModelData[duel10_BankMapModel->omObj1->model[0]].motionNo, duel10_BankTexName, 0x4C, 0x46);
    motion = Hu3DModelObjGroupGet(duel10_BankMapModel->omObj1->model[0], duel10_BankTexName);
    motion->unk_14 = (GwSystem.bank_coins - 5) * 60;
    HuAudFXPlay(0x1C7);
    for (frame = 0.0f; frame >= -60.0f; frame -= 4.0f) {
        motion->unk_14 = (GwSystem.bank_coins - 5) * 60 + frame;
        HuPrcVSleep();
    }
    if (GwSystem.bank_coins != 0) {
        GwSystem.bank_coins--;
    }
    duel10_BankCoinUpdate();
    duel10_SpinSpeed = 12.0f;
    if (GwSystem.bank_coins != 0) {
        MBDMotionShiftSet(duel10_BankMapModel, 0, 0, 5, 2);
        Hu3DMotionTrackOff(duel10_BankMapModel->omObj1->model[0], duel10_BankMapModel->omObj1->motion[0], duel10_BankTexName, 0x4C, 0x46);
        Hu3DMotionSpeedSet(duel10_BankMapModel->omObj1->model[0], (5.0f - GwSystem.bank_coins) / 4.0f + 1.0f);
        HuPrcSleep(24);
        MBDMotionSet(duel10_BankMapModel, -1, 2);
    } else {
        HuAudFXPlay(0x1C6);
        MBDMotionShiftSet(duel10_BankMapModel, 1, 0, 5, 2);
        Hu3DMotionTrackOff(duel10_BankMapModel->omObj1->model[0], duel10_BankMapModel->omObj1->motion[1], duel10_BankTexName, 0x4C, 0x46);
        Hu3DMotionSpeedSet(duel10_BankMapModel->omObj1->model[0], 1.0f);
        duel10_BankCoinUpdate();
    }
    duel10_SpinSpeed = 3.0f;
}

// Show the panel for the roulette of board events.
void duel10_RoulettePanelShow(void) {
    void *data;
    s32 angle;
    s32 offset;
    s32 i;

    duel10_PauseAllowedF = 0;
    mbItemBtnF = 0;
    MBDStatusFlipOut(-1);
    HuAudFXPlay(0x204);
    duel10_RoulettePanel = MBDSprSetCreate(2, 2);
    data = DataRead(0x130103);
    duel10_RoulettePanel->sprites[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(duel10_RoulettePanel->group, 0, duel10_RoulettePanel->sprites[0], 0);
    HuSprPriSet(duel10_RoulettePanel->group, 0, 11);
    HuSprAttrSet(duel10_RoulettePanel->group, 0, 0x1000);
    HuSprPosSet(duel10_RoulettePanel->group, 0, 160, -32);
    HuSprScissorSet(duel10_RoulettePanel->group, 0, 16, 12, 304, 228);
    data = DataRead(0x130104);
    duel10_RoulettePanel->sprites[1] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(duel10_RoulettePanel->group, 1, duel10_RoulettePanel->sprites[1], 0);
    HuSprPriSet(duel10_RoulettePanel->group, 1, 12);
    HuSprAttrSet(duel10_RoulettePanel->group, 1, 0x1000);
    HuSprPosSet(duel10_RoulettePanel->group, 1, 0, 0);
    HuSprScissorSet(duel10_RoulettePanel->group, 0, 16, 12, 304, 228);
    HuSprColorSet(duel10_RoulettePanel->group, 1, 0xFB, 0xCB, 0);
    angle = 90;
    do {
        HuSprPosSet(duel10_RoulettePanel->group, 0, 160, sindf(angle) * -152.0f + 120.0f);
        angle += 10;
        HuPrcVSleep();
    } while (angle < 180);
    angle = 0;
    do {
        HuSprPosSet(duel10_RoulettePanel->group, 0, 160, sindf(angle) * -60.0f + 120.0f);
        angle += 15;
        HuPrcVSleep();
    } while (angle < 180);
    angle = 0;
    do {
        HuSprPosSet(duel10_RoulettePanel->group, 0, 160, sindf(angle) * -30.0f + 120.0f);
        angle += 20;
        HuPrcVSleep();
    } while (angle < 180);
    HuSprPosSet(duel10_RoulettePanel->group, 0, 160, 120);
    offset = 0;
    for (i = 0; i < 9; i++) {
        offset += i * 2;
        HuSprPosSet(duel10_RoulettePanel->group, 0, 160, 120 - offset);
        HuPrcVSleep();
    }
}

// Run the roulette of board events and remove its panel.
void duel10_RouletteListExec(void) {
    HuPrcChildLink(HuPrcCurrentGet(), MBDShopListViewCreate());
    HuPrcChildWait();
    MBDSprSetKill(duel10_RoulettePanel);
    MBDStatusFlipIn(-1);
    duel10_PauseAllowedF = 1;
    mbItemBtnF = 1;
}

// Return 0 if the opponent is on the next space, -1 if not.
s32 duel10_OpponentAheadGet(void) {
    s32 current = GwSystem.current_player_index;
    s32 other = (current + 1) & 1;
    GW_PLAYER *player = MBDGetPlayerStruct(current);
    GW_PLAYER *opponent = MBDGetPlayerStruct(other);

    if (player->nlink == opponent->clink && player->nidx == opponent->cidx) {
        return 0;
    }
    return -1;
}

const DuelSprPos3 duel10_RouletteSprPos = { { { 160, -80 }, { 160, -160 }, { 160, -80 } } };

const DuelFile6 duel10_RouletteSprFiles = { { 0x13011C, 0x13011F, 0x13011E, 0x13011D, 0x130120, 0x13011E } };

const DuelSfx12 duel10_RouletteSfxTbl = { { 602, 603, 664, 598, 599, 605, 675, 676, 674, 487, 677, 672 } };

const DuelVecTbl4 duel10_PartnerOfsTbl = { { { 4.0f, 4.0f, -4.0f }, { -4.0f, -2.0f, -4.0f }, { 4.0f, 0.0f, 4.0f }, { -4.0f, 2.0f, 4.0f } } };

const DuelPadMasks duel10_TutorialPadMasks = { { 1, 2, 4, 8 } };

const DuelComKeys duel10_TutorialComKeys = { { 0, 0, 0, 0 } };

const Duel10Vec3 duel10_BurstDirTbl = { { { 0.0f, 0.5f, 0.0f }, { -0.5f, 0.5f, 0.0f }, { 0.5f, 0.5f, 0.0f } } };
const u32 duel10_TutorialDiceTbl[] = { 0, 0, 0 };
