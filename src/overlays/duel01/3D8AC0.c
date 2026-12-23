#include "common.h"
#include "duel01.h"

extern omObjData *duel01_PieceObj;
extern s16 duel01_GateMasuA0;
extern s16 duel01_GateMasuB0;
extern Object *duel01_MapChar0;
extern s16 duel01_GateMasuA1;
extern s16 duel01_GateMasuB1;
extern Object *duel01_MapChar1;

void MBDStart(s32);
void duel01_ObjectSetup(void);

void duel01_MapCharBounce0(void);

void duel01_MapCharBounce1(void);

typedef struct DuelPrcArgs {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} DuelPrcArgs; // sizeof 0x10

void duel01_PartnerHopProc(void);

void MBDItemWarpBlockSwapInit(void);
void MBDPlayerTurnSwapOther(void);
void MBDItemWarpBlockSwapCreate(void);
void MBDPartnerPosSet(s32);

extern Object *duel01_MapObjExtra;
extern Object *duel01_MapObjModels[];
void duel01_GateCreate(s16 gateNo);

void MBDPartnerMotionLoad(s32);
void MBDPartnerMotionPlay(Object *, s32, s32);
void MBDModelMotionWait(void *);
void MBDMotionSet(Object *, s16, u16);
void MBDPartnerMotionKillAll(void);

typedef struct DuelObjWork {
    /* 0x000 */ char unk_00[0x180];
    /* 0x180 */ s16 unk_180[16];
    /* 0x1A0 */ s16 unk_1A0[16];
} DuelObjWork;

void HmfSprKill(s16);
void HmfSprClose(void);

void MBDCoinChangeCreate(s32, s32);
void MBDCoinTakeCreate(s32, s32);

s16 MBDMasuLinkMasuIdGet(u16, u16);
void duel01_GateOpen(s32);

void MBDHostCreate(Vec *);
void MBDHostLowerQuiet(s32);
void MBDHostBobStart(void);
void *MBDPlayerVibrateObjCreate(s16, s16, s32);
void MBDHostLightAnim(s32);
void MBDPlayerVibrateObjKill(void *);
void MBDHostBobStop(void);
void MBDHostRaiseExec(s32);
void MBDHostKill(void);
void MBDPlayerMotionSetCur(s32, s16, s32);
void MBDModelMotionWait(void *);

Process *MBDHostRaiseCreate(s32);
Process *MBDSideBannerCreate(s32);
void MBDModelKill(Object *);
void Hu3DMotionAttrChange(s16, s16, s16);
Object *MBDGetPlayerPartnerRef(s32, s32);
void Duel_PowerUpPartners(s32);
void Duel_PowerDownPartners(s32);

typedef struct BellMotion {
    char unk_00[0x14];
    f32 unk_14;
} BellMotion;
void Hu3DMotionTrackOff(s16, s32, char *, s32, s32);
BellMotion *Hu3DModelObjGroupGet(s16, char *);
extern Object *duel01_BankMapModel;
extern const char duel01_BankTexName[];

typedef void (*PartnerFunc)(s16, s32, Object *, Object *, s32, s32);
void MBDPartnerFuncSet(PartnerFunc *, PartnerFunc *);
void duel01_KoopaAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel01_GoombaAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel01_ToadAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel01_BobOmbAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel01_ThwompAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel01_BooAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel01_MrBlizzardAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel01_BabyBowserAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel01_ChompAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel01_SnifitAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel01_PiranhaPlantAttackExec(s32, s32, Object *, Object *, s32, s32);

u16 MBDCameraPos2DSet(Vec2f *);
void MBDCameraPos2DGet(Vec2f *);
s32 MBDRand(f32);
void MBDCameraFocusModeSet(s32);

typedef struct DuelItemWindow {
    /* 0x00 */ char unk00[0xA];
    /* 0x0A */ s16 group;
    /* 0x0C */ s16 *sprites;
} DuelItemWindow;
DuelItemWindow *MBDSprSetCreate(s16, s16);
void MBDSprSetKill(DuelItemWindow *);
void MBDStatusFlipOut(s32);
void MBDStatusFlipIn(s32);
Process *MBDShopListViewCreate(void);
extern void (*duel01_MinigameExecTbl[])(void);

extern s32 duel01_GateEventF;

#include "game/board.h"

// A duel map board. Two players take turns, each with partners that walk ahead or behind
// them and attack. This file has the map's setup, the partner attack animations, the
// map's own objects and the computer player's choices.

extern s32 mbdPartnerAttackedF;

extern f32 duel01_SpinSpeed;
extern Object *mbdMgCallModel;

extern s16 mbdDlgWinId;
void MBDPartnerSet(s32, s16, s16);
void MBDPartnerModelChange(s32, s16);
void MBDPartnerClear(s32, s16);
extern s16 duel01_HopMasuTbl[];
extern s32 mbdPartnerNameMesTbl[];

void Duel_SwapPartnerPositions(s16);
void MBDPtclRiseCreate(Vec *);
void MBDPtclRiseStart(void);
void MBDPtclRiseStop(void);
void MBDPtclRiseKill(void);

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
extern const DuelSprPos3 duel01_RouletteSprPos;
extern const DuelFile6 duel01_RouletteSprFiles;
extern const DuelSfx12 duel01_RouletteSfxTbl;
extern s32 duel01_StartPartnerId;
extern s32 duel01_MesWinFlashF;
void MBDArrayShuffle(u8 *, s32);
void MBDHelpWinKill(s32);
s32 MBDPlayerComCheck(s32);
s32 duel01_CpuPartnerSelect(void);
void duel01_MesWinFlashProc(void);

typedef struct DuelVecTbl4 {
    Vec v[4];
} DuelVecTbl4;
extern s16 duel01_HopMasuTbl[];
extern s16 duel01_StartFromMasuTbl[];
extern s16 duel01_StartToMasuTbl[];
extern s32 duel01_StartPartnerId;
extern Object *duel01_ActivePartner;
extern const DuelVecTbl4 duel01_PartnerOfsTbl;
void MBDDlgWinExec(s32, s32);
void MBDVecForwardSet(Vec *);
Process *MBDVecTurnCreate(Vec *, Vec *, Vec *, s32);
Object *MBDPartnerModelCreate(s32);
void MBDFocusObjSet(Object *);
void duel01_MapCharSpinCreate0(Vec *);
void duel01_MapCharSpinStop0(void);
void duel01_MapCharSpinCreate1(Vec *);
void duel01_MapCharSpinStop1(void);
void duel01_RouletteProc(void);

extern s32 mbdPartnerCoinGain;
extern s32 mbdPartnerCoinLoss;
extern s32 mbdPartnerResultF;
extern s32 mbdPartnerResultId2;
extern Object *duel01_BankModel;
void MBDMotionShiftSet(Object *, s32, s32, s32, s32);
void duel01_SmokeAppearExec(Object *, s32);
void duel01_SmokeVanishExec(Object *);
void duel01_PieceCreate(void);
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
void duel01_BooMoveExec(s32, s32, Object *, Object *, s32, s32);
void MBDCoinScatterCreate(Object *, s32, s32, s32, s32);
void MBDCoinScatterCameraSet(s32 *);

extern const char duel01_SparkleFile[];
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
void duel01_PartnerModelSet(s32, s32);

extern s32 mbdPartnerResultF;
extern u8 duel01_PartnerGhostModelTbl[];
Process *MBDModelMtxSpinCreate(Object *, f32, f32, s32);
void MBDModelAnimCreateDelay(s32, Vec *, Vec *, f32, s32);
s32 MBDObjJumpCheck(Object *);
void MBDObjJumpWait(Object *);
void MBDCoinScatterCreate(Object *, s32, s32, s32, s32);
void MBDCoinScatterCameraSet(s32 *);
void duel01_PartnerModelSet(s32, s32);

typedef struct DuelSelB {
    u8 v[4];
} DuelSelB;
typedef struct DuelSelH {
    s16 v[4];
} DuelSelH;
typedef struct DuelVec3 {
    Vec v[3];
} DuelVec3;
extern const DuelSelB duel01_RouletteSelTbl;
extern const DuelSelH duel01_RouletteSelSprTbl;
extern const DuelVec3 duel01_RouletteOfs;
extern const char duel01_MesStrA[];
extern const char duel01_MesStrB[];
extern const char duel01_MesStrC[];
extern const char duel01_MesStrD[];
s32 MBDMesSpeedGet(void);
Process *MBDCameraZoomMotStart(f32);
Process *MBDModelAnimCreate(s32, Vec *, Vec *, f32);
void MBDObjJumpStart(Object *, f32, f32);
void MBDPartnerMotionPlayShift(Object *, s16, s16, s16, s32);
void HuMtxRotXF(f32 *, f32);
s32 MBDPartnerCostTotalGet(s32);
void MBDWinInsertOpen(s32, char *, s32, s32, s32, s32);
void MBDDlgWinTextWaitCur(s32);
void MBDDlgWinCloseCur(void);

SpaceData *MBDMasuGet(s16);
extern Object *duel01_BankMapModel;
extern s32 duel01_CoinModelFiles[];
extern Process *duel01_BankProcess;
void duel01_BankObjMain(void);

void MBDMasuEventTblAdd(event_table_entry *);
void MBDHatenaSpaceFuncSet(void (*)(void));
void MBDMoveStepHookSet(void (*)(void));
extern event_table_entry duel01_MasuEventTblA[];
extern event_table_entry duel01_MasuEventTblB[];
void duel01_RoulettePanelShow(void);
s32 duel01_OpponentAheadGet(void);

void duel01_EventStub(s8 *, s8 *);

void MBDObjectSetup(s32, s16, s32);
void MBDMasuItemTypeApply(void);
void MBDMasuTypeListInit(void);
void duel01_BankObjCreate(void);
void duel01_MapCharACreate(void);
void duel01_MapCharBCreate(void);
void duel01_GateInit(void);
void duel01_PartnerAttackSet(void);

typedef struct DuelSpaces {
    /* 0x00 */ u8 idx[6];
} DuelSpaces;
extern const DuelSpaces duel01_DuelSpaceList0;
extern const DuelSpaces duel01_DuelSpaceList1;

s32 MBDLandingFeeGet(void);

// Front partner effects that finish off the defender at once: instant KO (3) and the 2-HP attack
// (8).
#define DUEL_INSTANT_KO(att, def, ret)                                                               \
    if ((att)->stats.partners.frontID == 8 && (def)->star < 2) {                                     \
        return ret;                                                                                  \
    }                                                                                                \
    if ((att)->stats.partners.frontID == 3 && (def)->star <= (att)->stats.partners.frontPoweredUp) { \
        return ret;                                                                                  \
    }
#define DUEL_UPKEEP() MBDPartnerCostTotalGet(playerNo)
#define DUEL_COIN() GwPlayer[playerNo].coin

// Computer player: random yes or no, by difficulty.
static inline s32 CpuTakesChance(void) {
    s32 ret;

    switch (GwPlayer[MBDGetCurrentPlayerIndex()].chr) {
        case 4:
        case 5:
        case 6:
            ret = MBDRand(100.0f) < 80;
            break;
        case 0:
        case 3:
        case 7:
            ret = MBDRand(100.0f) < 50;
            break;
        default:
            ret = MBDRand(100.0f) < 20;
            break;
    }
    return ret;
}

// Open the map view.
void duel01_MapViewExec(void) {
    mbCameraBtnF = 1;
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    MBDMapScrollExec(GwPlayer[GwSystem.current_player_index].pad);
    omPrcResetStatBit(HuPrcCurrentGet(), 0x80);
    mbCameraBtnF = 0;
    mbItemBtnF = 1;
}

// Show the help text for choosing a way.
void duel01_BranchHelpCreate(void) {
    while (MBDCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    duel01_HelpWin1 = MBDHelpWinPosCreate(0, 0xA0, 1);
    duel01_HelpWin2 = MBDHelpWinPosCreate(0xD, 0xAE, 1);
    duel01_HelpWin3 = MBDHelpWinPosCreate(1, 0xBC, 1);
    duel01_HelpWin4 = MBDHelpWinPosCreate(3, 0xCA, 1);
    HuPrcSleep(3);
    mbCameraBtnF = 1;
    mbBranchHelpF = 1;
}

// Remove the help text for choosing a way.
void duel01_BranchHelpKill(void) {
    mbCameraBtnF = 0;
    mbBranchHelpF = 0;
    MBDHelpWinKill(duel01_HelpWin1);
    MBDHelpWinKill(duel01_HelpWin2);
    MBDHelpWinKill(duel01_HelpWin3);
    MBDHelpWinKill(duel01_HelpWin4);
}

// Make this the current map and go to overlay 0x5A.
void duel01_GameStart(void) {
    GwSystem.current_board_index = 0;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x5A, 0, 0x4190);
}

// Set the starting values of a new game.
void duel01_GameInit(void) {
    s8 link;
    s8 idx;

    omInitObjMan(0xA, 0);
    MBDMasuInit();
    MBDMasuDataRead(0x13, 0x241);
    MBDMasuLinkFind(0x1C, &link, &idx);
    MBDMoveMasuSet(0, link, idx);
    MBDMasuLinkFind(0x1B, &link, &idx);
    MBDMoveMasuSet(1, link, idx);
    GwPlayer[0].nnlink = -1;
    GwPlayer[0].nnidx = -1;
    GwPlayer[1].nnlink = -1;
    GwPlayer[1].nnidx = -1;
    MBDMasuDataKill();
    MBDMasuBmpClose();
    GwSystem.bank_coins = 5;
    GwSystem.playerIndexVisitingBowser = 0;
    MBDMasuItemClearAll();
    omOvlReturnEx(1);
}

// Get the direction from one point to another, turned by 15 degrees.
void duel01_VecTurnedDirGet(s32 from, s32 to, unkStruct01 *dir) {
    f32 angle;

    MBDVecDirGet(from, to, dir);
    angle = MBDVecAngleGet(dir) + 15.0f;
    dir->unk_00 = sindf(angle);
    dir->unk_08 = cosdf(angle);
}

void MBDCamera3Dto2D(Vec *, f32 *);
// Pop up the "MISS!" sprite at a 3D position, bounce it for 20 frames and remove it.
void duel01_MissSprProc(void) {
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
void *duel01_MissSprCreate(unkStruct04 *obj) {
    Process *process;
    unkStruct02 *work;

    process = omAddPrcObj(&duel01_MissSprProc, 0xA, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, sizeof(unkStruct02));
    process->user_data = work;
    work->unk_00.x = obj->unk_0C.x;
    work->unk_00.y = obj->unk_0C.y;
    work->unk_00.z = obj->unk_0C.z;
    return process;
}

extern s32 mbdPauseWork;
extern u16 mbdPartnerAttackMotionBusy;
void MBDVecRotateY(Vec *, f32);
void MBDPartnerAttackMotionSet(Object *, s32, s32);
// An attack that misses: after a delay, show "MISS!" and have the target hop aside and back.
void duel01_PartnerHopProc(void) {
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
    duel01_MissSprCreate((unkStruct04 *)obj);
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
Process *duel01_PartnerHopCreate(s32 player, s32 obj, s32 delay, s32 wait) {
    Process *process = omAddPrcObj(duel01_PartnerHopProc, 10, 0, 0x40);
    DuelPrcArgs *work = HuMemMemoryAlloc(process->heap, sizeof(DuelPrcArgs));

    process->user_data = work;
    work->unk_00 = player;
    work->unk_04 = obj;
    work->unk_08 = delay;
    work->unk_0C = wait;
    return process;
}

// Get where an attack effect should appear.
void duel01_AttackPosGet(Object *obj, Object *target, GW_PLAYER *player, Vec *pos, Vec *prev, f32 dist) {
    Vec offset;
    f32 angle;
    f32 s;

    HuVecCopy3F(prev, &obj->coords);
    if (target != NULL) {
        HuVecCopy3F(pos, &target->coords);
    } else {
        HuVecCopy3F(pos, &player->player_obj->coords);
    }
    MBDVecDirGet((s32)&obj->coords, (s32)pos, (unkStruct01 *)&obj->rot);
    angle = MBDVecAngleGet(&obj->rot) + 180.0f;
    offset.x = sindf(angle) * dist;
    offset.y = 0.0f;
    offset.z = cosdf(angle) * dist;
    HuVecAdd(pos, pos, &offset);
}

// Point the camera at the saved camera point (mbdSavedPlayerPos).
void duel01_CameraStop(void) {
    MBDCameraFocusVecSet(&mbdSavedPlayerPos);
}

// Glide the camera point to the defender, or to the player when hitFlags has neither bit 1 nor 8,
// at speed + 0.5. TODO: defenderObj is a pointer
void duel01_PosMoveFaster(s32 defenderObj, unkStruct05 *player, s32 hitFlags, f32 speed) {
    speed = speed + 0.5f;
    if (hitFlags & 9) {
        MBDPosMoveCreate(&mbdSavedPlayerPos, defenderObj + 0xC, &mbdSavedPlayerPos, speed);
    } else {
        MBDPosMoveCreate(&mbdSavedPlayerPos, player->unk_24 + 0xC, &mbdSavedPlayerPos, speed);
    }
}

// Move the camera point to the defender, or to the player when hitFlags has neither bit 1 nor
// 8. TODO: defenderObj is a pointer
void duel01_PosTurnMove(s32 defenderObj, unkStruct05 *player, s32 hitFlags, f32 speed) {
    if (hitFlags & 9) {
        MBDPlayerPosMoveCreate(&mbdSavedPlayerPos, defenderObj + 0xC, &mbdSavedPlayerPos);
    } else {
        MBDPlayerPosMoveCreate(&mbdSavedPlayerPos, player->unk_24 + 0xC, &mbdSavedPlayerPos);
    }
}

// Shake the camera: move it by random offsets up to strength, lowering strength by decay every two
// frames.
void duel01_CameraMoveProc(void) {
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
Process *duel01_CameraMoveStart(s32 strength, s32 decay) {
    Process *process;
    unkStruct06 *work;

    process = omAddPrcObj(&duel01_CameraMoveProc, 0xA, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, sizeof(unkStruct06));
    process->user_data = work;
    work->unk_00 = strength;
    work->unk_04 = decay;
    return process;
}

extern s32 mbdPauseWork;
extern Object *duel01_FlatBombFrontModel;
extern Object *duel01_FlatBombBackModel;
// Swap a Bob-omb partner (ID 3, read here through the prize fields) for the flattened Bob-omb
// model 0x28 (modes 0 and 2) or put it back (1 and 3). Modes 2 and 3 only handle the partner in
// the attacked place.
void duel01_PartnerModelSet(s32 playerIndex, s32 mode) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);
    Object *partner;
    Object *obj;

    switch (mode) {
        case 0:
            if (player->stats.prize.gamblePrize == 3) {
                partner = MBDGetPlayerPartnerRef(playerIndex, 0);
                obj = MBDModelCreate(0x28, 0);
                duel01_FlatBombFrontModel = obj;
                HuVecCopy3F(&obj->coords, &partner->coords);
                HuVecCopy3F(&obj->rot, &partner->rot);
                MBDModelDispOff(partner);
            }
            if (player->stats.prize.duelNo == 3) {
                partner = MBDGetPlayerPartnerRef(playerIndex, 1);
                obj = MBDModelCreate(0x28, 0);
                duel01_FlatBombBackModel = obj;
                HuVecCopy3F(&obj->coords, &partner->coords);
                HuVecCopy3F(&obj->rot, &partner->rot);
                MBDModelDispOff(partner);
            }
            break;
        case 1:
            if (player->stats.prize.gamblePrize == 3) {
                partner = MBDGetPlayerPartnerRef(playerIndex, 0);
                MBDModelKill(duel01_FlatBombFrontModel);
                MBDModelDispOn(partner);
            }
            if (player->stats.prize.duelNo == 3) {
                partner = MBDGetPlayerPartnerRef(playerIndex, 1);
                MBDModelKill(duel01_FlatBombBackModel);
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
                        duel01_FlatBombFrontModel = obj;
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
                        duel01_FlatBombBackModel = obj;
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
                        MBDModelKill(duel01_FlatBombFrontModel);
                        MBDModelDispOn(partner);
                    }
                    break;
                case 0:
                case 2:
                    if (player->stats.prize.duelNo == 3) {
                        partner = MBDGetPlayerPartnerRef(playerIndex, 1);
                        MBDModelKill(duel01_FlatBombBackModel);
                        MBDModelDispOn(partner);
                    }
                    break;
            }
            break;
    }
}

// Create a hidden effect model for an attack.
void *duel01_PartnerModelCreate(s32 modelNo) {
    Object *obj;

    obj = MBDModelCreate(modelNo & 0xFF, 0);
    Hu3DModelAttrChange(obj->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(obj->omObj1->model[0], 0x1800);
    Hu3DModelRemakeStatic(obj->omObj1->model[0]);
    MBDModelTempAllocFree(obj);
    MBDModelDispOff(obj);
    Hu3DMotionAttrChange(obj->omObj1->model[0], 2, 1);
    return obj;
}

// Show an effect model at a position and start its animation.
void duel01_ModelShow(Object *obj, Vec *pos) {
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
void duel01_KoopaAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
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
        spark = duel01_PartnerModelCreate(0x45);
    }
    ghost = MBDModelCreate(duel01_PartnerGhostModelTbl[level * 4], 0);
    Hu3DModelTaskModeSet(ghost->omObj1->model[0], 0);
    Hu3DModelRemakeStatic(ghost->omObj1->model[0]);
    MBDModelTempAllocFree(ghost);
    MBDModelDispOff(ghost);
    if (level == 2) {
        shadow = MBDModelCreate(0x56, 0);
        MBDModelTempAllocFree(shadow);
        MBDModelDispOff(shadow);
    }
    duel01_CameraStop();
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
    duel01_AttackPosGet(attackerObj, defenderObj, player, &target, &start, 6.0f);
    HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&target, &attackerObj->coords, 3.0f));
    HuVecSubtract(&diff, &attackerObj->coords, &target);
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &attackerObj->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&target, (unkStruct01 *)&ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&target, &ghost->coords, 3.0f));
    if (level == 2) {
        HuPrcChildLink(process, MBDPosMoveCreate(&shadow->coords, (s32)&target, &shadow->coords, 3.0f));
    }
    duel01_PosMoveFaster((s32)defenderObj, (unkStruct05 *)player, hitFlags, 3.0f);
    if (hitFlags & 8) {
        duel01_PartnerHopCreate((s32)player, (s32)defenderObj, HuVecGetLength3F(&diff) / 3.0f, 20);
        HuPrcChildWait();
        MBDModelDispOff(ghost);
    } else {
        HuPrcChildWait();
        MBDModelDispOff(ghost);
        if (level == 1) {
            duel01_ModelShow(spark, &attackerObj->coords);
        }
        if (hitFlags & 1) {
            HuVecAdd(&mid, &defenderObj->coords, &attackerObj->coords);
            HuVecMulScalar(&mid, 0.5f, &mid);
            MBDModelAnimCreate(0x4A, &mid, NULL, 2.0f);
            if (level == 1) {
                duel01_VecTurnedDirGet((s32)&defenderObj->coords, (s32)&spark->coords, (unkStruct01 *)&spark->rot);
                duel01_ModelShow(spark, &defenderObj->coords);
            } else {
                effect = MBDPtclModelCreate(0xB0025, duel01_SparkleFile);
                MBDPtclModelPosSet(effect, &mid);
            }
        } else {
            HuVecAdd(&mid, &player->player_obj->coords, &attackerObj->coords);
            HuVecMulScalar(&mid, 0.5f, &mid);
            MBDModelAnimCreate(0x4A, &mid, NULL, 2.0f);
            if (level == 1) {
                duel01_VecTurnedDirGet((s32)&player->player_obj->coords, (s32)&spark->coords, (unkStruct01 *)&spark->rot);
                duel01_ModelShow(spark, &player->player_obj->coords);
            } else {
                effect = MBDPtclModelCreate(0xB0025, duel01_SparkleFile);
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
    HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&start, &attackerObj->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &attackerObj->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&start, (unkStruct01 *)&ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&start, &ghost->coords, 3.0f));
    if (level == 2) {
        HuPrcChildLink(process, MBDPosMoveCreate(&shadow->coords, (s32)&start, &shadow->coords, 3.0f));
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
void duel01_GoombaAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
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
    spark = duel01_PartnerModelCreate(ids[level - 1]);
    ghost = MBDModelCreate(duel01_PartnerGhostModelTbl[level * 4], 0);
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
    duel01_AttackPosGet(attackerObj, defenderObj, player, &target, &start, 7.0f);
    duel01_CameraStop();
    duel01_PosMoveFaster((s32)defenderObj, (unkStruct05 *)player, hitFlags, 3.0f);
    HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&target, &attackerObj->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &attackerObj->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&target, (unkStruct01 *)&ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&target, &ghost->coords, 3.0f));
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
        duel01_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 20);
    } else {
        HuPrcSleep(3);
        duel01_ModelShow(spark, &attackerObj->coords);
        HuAudFXPlay(0x25B);
        p = &mid;
        if (hitFlags & 1) {
            HuVecAdd(p, &defenderObj->coords, &attackerObj->coords);
        } else {
            HuVecAdd(p, &player->player_obj->coords, &attackerObj->coords);
        }
        HuVecMulScalar(p, 0.5f, p);
        mid.y += attackerObj->velocity.x;
        duel01_ModelShow(spark, p);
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
    MBDVecDirGet((s32)&attackerObj->coords, (s32)&start, (unkStruct01 *)&attackerObj->rot);
    MBDMotionSet(attackerObj, 0, 2);
    HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&start, &attackerObj->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &attackerObj->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&start, (unkStruct01 *)&ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&start, &ghost->coords, 3.0f));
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

const char duel01_SparkleFile[] = "obj1";

void MBDModelHookSet(Object *, char *, s16);
// Toad attack: Toad walks up, swings his hammer at the defender (winding up twice more at level 2)
// and goes back.
void duel01_ToadAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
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
    spark = duel01_PartnerModelCreate(hit[level - 1]);
    ghost = MBDModelCreate(duel01_PartnerGhostModelTbl[level * 4], 0);
    Hu3DModelTaskModeSet(ghost->omObj1->model[0], 0);
    Hu3DModelRemakeStatic(ghost->omObj1->model[0]);
    MBDModelTempAllocFree(ghost);
    MBDModelDispOff(ghost);
    hook = MBDModelCreate(0x3F, 0);
    MBDModelDispOff(hook);
    MBDModelHookSet(attackerObj, "item_hook", hook->omObj1->model[0]);
    MBDMotionSet(attackerObj, 0, 2);
    duel01_AttackPosGet(attackerObj, defenderObj, player, &target, &start, 6.0f);
    duel01_CameraStop();
    duel01_PosMoveFaster((s32)defenderObj, (unkStruct05 *)player, hitFlags, 3.0f);
    HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&target, &attackerObj->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &attackerObj->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&target, (unkStruct01 *)&ghost->rot);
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
        duel01_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 20);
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
            duel01_ModelShow(spark, m);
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
    MBDVecDirGet((s32)&attackerObj->coords, (s32)&start, (unkStruct01 *)&attackerObj->rot);
    MBDMotionSet(attackerObj, 0, 2);
    HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&start, &attackerObj->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &attackerObj->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&start, (unkStruct01 *)&ghost->rot);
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
void duel01_BobOmbAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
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
    spark = duel01_PartnerModelCreate(eff[level - 1]);
    HuVecCopyXYZ(&spark->scale, 2.0f, 2.0f, 2.0f);
    if (level == 2) {
        HuPrcVSleep();
        flash = duel01_PartnerModelCreate(0x5B);
        HuPrcVSleep();
    }
    ghost = MBDModelCreate(duel01_PartnerGhostModelTbl[level * 4], 0);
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
    duel01_CameraStop();
    duel01_PosMoveFaster((s32)defenderObj, (unkStruct05 *)player, hitFlags, 2.0f);
    if (defenderObj != NULL) {
        HuVecCopy3F(&target, &defenderObj->coords);
        MBDVecDirGet((s32)&attackerObj->coords, (s32)&target, (unkStruct01 *)&attackerObj->rot);
        angle = MBDVecAngleGet(&attackerObj->rot) + 180.0f;
        off.x = sindf(angle) * 9.0f;
        off.y = 0.0f;
        off.z = cosdf(angle) * 9.0f;
        HuVecAdd(&target, &target, &off);
        HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&target, &attackerObj->coords, 2.0f));
        MBDModelDispOn(ghost);
        Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
        HuVecCopy3F(&ghost->coords, &attackerObj->coords);
        MBDVecDirGet((s32)&ghost->coords, (s32)&target, (unkStruct01 *)&ghost->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&target, &ghost->coords, 2.0f));
        HuPrcChildWait();
        MBDModelDispOff(ghost);
        HuAudFXPlay(0x256);
        HuVecCopy3F(&target, &player->player_obj->coords);
        MBDVecDirGet((s32)&attackerObj->coords, (s32)&target, (unkStruct01 *)&attackerObj->rot);
        MBDObjJumpStart(attackerObj, 7.5f, -0.825f);
        HuPrcChildLink(process, ((Process * (*)(Vec *, Vec *, Vec *, s32)) MBDPlayerPosMoveCreate)(&attackerObj->coords, &target, &attackerObj->coords, 15));
        HuPrcChildWait();
    } else {
        HuVecCopy3F(&target, &player->player_obj->coords);
        MBDVecDirGet((s32)&attackerObj->coords, (s32)&target, (unkStruct01 *)&attackerObj->rot);
        angle = MBDVecAngleGet(&attackerObj->rot) + 180.0f;
        off.x = sindf(angle) * 6.0f / 2.0f;
        off.y = 0.0f;
        off.z = cosdf(angle) * 6.0f / 2.0f;
        HuVecAdd(&target, &target, &off);
        HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&target, &attackerObj->coords, 2.0f));
        MBDModelDispOn(ghost);
        Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
        HuVecCopy3F(&ghost->coords, &attackerObj->coords);
        MBDVecDirGet((s32)&ghost->coords, (s32)&target, (unkStruct01 *)&ghost->rot);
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
        duel01_ModelShow(flash, &attackerObj->coords);
        Hu3DMotionSpeedSet(flash->omObj1->model[0], 2.0f);
        MBDBackTPLvlSet(0xFF);
        HuPrcVSleep();
        MBDBackTPLvlSet(0x40);
        HuPrcVSleep();
        MBDBackTPLvlSet(0xFF);
        HuPrcVSleep();
        duel01_ModelShow(spark, &mid);
        MBDBackTPLvlSet(0x40);
        HuPrcVSleep();
    }
    if (level == 1) {
        duel01_ModelShow(spark, &mid);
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
void duel01_WhompAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, s32 defenderObj, s32 hitFlags, s32 level) {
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
void duel01_ThwompAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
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
    obj = duel01_PartnerModelCreate(0x55);
    duel01_AttackPosGet(attackerObj, defenderObj, player, &target, &start, 9.0f);
    for (vel = 0.0f; vel <= 20.0f; vel += 2.0f) {
        attackerObj->velocity.x = vel;
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    duel01_CameraStop();
    duel01_PosMoveFaster((s32)defenderObj, (unkStruct05 *)player, hitFlags, 3.0f);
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
        HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&target, &attackerObj->coords, 3.0f));
        HuPrcChildWait();
        HuPrcSleep(10);
        if (hitFlags & 8) {
            if (level == 1) {
                duel01_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 0x37);
            } else {
                duel01_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 0x78);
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
            duel01_PartnerModelSet(enemyIndex, 2);
            if (level == 1) {
                MBDModelFaceCamera(obj);
                duel01_ModelShow(obj, &defenderObj->coords);
                MBDModelAnimCreate(0x47, &defenderObj->coords, NULL, 1.0f);
            } else {
                dust = MBDModelCreate(0x5A, 0);
                MBDModelFadeKillCreate(dust);
                HuVecCopy3F(&dust->coords, &attackerObj->coords);
                effect = MBDPtclModelCreate(0xB0023, duel01_SparkleFile);
                MBDPtclModelPosSet(effect, &attackerObj->coords);
            }
        }
        if (level == 1) {
            duel01_CameraMoveStart(10, 1);
            HuPrcSleep(40);
        } else {
            HuPrcChildLink(process, duel01_CameraMoveStart(5, 2));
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
                    duel01_ModelShow(obj, &attackerObj->coords);
                    MBDModelAnimCreate(0x47, &attackerObj->coords, NULL, 1.0f);
                } else {
                    HuAudFXPlay(0x1E9);
                    dust = MBDModelCreate(0x5A, 0);
                    MBDModelFadeKillCreate(dust);
                    HuVecCopy3F(&dust->coords, &attackerObj->coords);
                }
                HuPrcChildLink(process, duel01_CameraMoveStart(5, 2));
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
        duel01_PartnerModelSet(enemyIndex, 3);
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
void duel01_BooMoveExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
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
    duel01_AttackPosGet(attackerObj, defenderObj, player, &target, &start, 0.0f);
    HuVecSubtract(&diff, &attackerObj->coords, &target);
    duel01_CameraStop();
    duel01_PosMoveFaster((s32)defenderObj, (unkStruct05 *)player, hitFlags, 3.0f);
    target.y -= 5.0f;
    HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&target, &attackerObj->coords, 3.0f));
    n = HuVecGetLength3F(&diff) / 3.0f;
    attackerObj->flags |= 1;
    if (hitFlags & 8) {
        duel01_PartnerHopCreate((s32)player, (s32)defenderObj, HuVecGetLength3F(&diff) / 3.0f, 20);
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
#define F06260P ((Process * (*)(s32, unkStruct05 *, s32, f32)) duel01_PosMoveFaster)

// Boo attack: Boo vanishes, reappears beside the defender and lunges. At level 2 it circles first
// and hits twice.
void duel01_BooAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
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
        duel01_BooMoveExec(playerIndex, enemyIndex, attackerObj, defenderObj, hitFlags, 1);
        return;
    }
    level &= ~0x10;
    MBDMotionSet(attackerObj, 0, 2);
    duel01_AttackPosGet(attackerObj, defenderObj, player, &target, &start, 6.0f);
    duel01_AttackPosGet(attackerObj, defenderObj, player, &back, &start, 8.0f);
    duel01_CameraStop();
    for (i = 0; i < 10; i++) {
        SET_ALPHA(attackerObj, ~(i * 255 / 10));
        HuPrcVSleep();
    }
    Hu3DModelTPLvlSet(attackerObj->omObj1->model[0], 0);
    Hu3DModelTPLvlSet(attackerObj->omObj2->model[0], 0);
    HuPrcChildLink(process, F06260P((s32)defenderObj, (unkStruct05 *)player, hitFlags, 3.0f));
    HuPrcChildWait();
    if (level == 2) {
        sound = HuAudFXPlay(0x1DF);
        MBDVecDirGet((s32)&mbdSavedPlayerPos, (s32)&attackerObj->coords, (unkStruct01 *)&rot);
        base = MBDVecAngleGet(&rot);
        angle = base + 90.0f;
        HuVecCopyXYZ(&attackerObj->coords, SHARED_POS.x + sindf(angle) * 8.0f, SHARED_POS.y, SHARED_POS.z + cosdf(angle) * 8.0f);
        MBDVecDirGet((s32)&attackerObj->coords, (s32)&mbdSavedPlayerPos, (unkStruct01 *)&attackerObj->rot);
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
        MBDVecDirGet((s32)&attackerObj->coords, (s32)&mbdSavedPlayerPos, (unkStruct01 *)&attackerObj->rot);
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
    MBDVecDirGet((s32)&attackerObj->coords, (s32)&mbdSavedPlayerPos, (unkStruct01 *)&attackerObj->rot);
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
            duel01_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 20);
        } else {
            duel01_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 40);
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
#define F062C0 ((void (*)(s32, unkStruct05 *, s32, s32))duel01_PosTurnMove)

// Mr. Blizzard attack: throw a snowball. At level 2 a bigger one that bursts into 16 pieces.
void duel01_MrBlizzardAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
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
        spark2 = duel01_PartnerModelCreate(0x51);
        HuVecCopyXYZ(&spark2->scale, 2.0f, 2.0f, 2.0f);
        HuPrcVSleep();
    }
    spark = duel01_PartnerModelCreate(0x4C);
    HuVecCopyXYZ(&spark->scale, 2.0f, 2.0f, 2.0f);
    HuPrcVSleep();
    if (defenderObj != NULL) {
        HuVecCopy3F(&target, &defenderObj->coords);
    } else {
        HuVecCopy3F(&target, &player->player_obj->coords);
    }
    MBDVecDirGet((s32)&attackerObj->coords, (s32)&target, (unkStruct01 *)&attackerObj->rot);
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
    duel01_CameraStop();
    F062C0((s32)defenderObj, (unkStruct05 *)player, hitFlags, 30);
    if (hitFlags & 8) {
        HuVecCopy3F(&hit, &defenderObj->coords);
        hit.y += 5.0f;
        duel01_PartnerHopCreate((s32)player, (s32)defenderObj, 25, 40);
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
        duel01_ModelShow(spark, &hit);
        if (level == 2) {
            duel01_ModelShow(spark2, &hit);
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
        duel01_ModelShow(spark, &hit);
        if (level == 2) {
            duel01_ModelShow(spark2, &hit);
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

extern char duel01_MapModelFiles[];

// Smoke effect as something appears.
void duel01_SmokeAppearExec(Object *obj, s32 swapF) {
    Object *model;
    f32 scale;
    f32 angle;

    if (swapF != 0) {
        duel01_BankModel = MBDModelCreate(8, (s32)duel01_MapModelFiles);
        MBDModelTempAllocFree(duel01_BankModel);
        MBDModelDispOff(duel01_BankModel);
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
        HuVecCopy3F(&duel01_BankModel->coords, &obj->coords);
        HuVecCopy3F(&duel01_BankModel->rot, &obj->rot);
        MBDModelDispOn(duel01_BankModel);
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
void duel01_SmokeVanishExec(Object *obj) {
    Object *model;
    f32 scale;
    f32 angle;

    model = MBDModelCreate(0x21, 0);
    Hu3DModelAttrChange(model->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(model->omObj1->model[0], 0x800);
    Hu3DModelRemakeStatic(model->omObj1->model[0]);
    HuVecCopy3F(&model->coords, &duel01_BankModel->coords);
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

    HuVecCopy3F(&obj->coords, &duel01_BankModel->coords);
    HuVecCopy3F(&obj->rot, &duel01_BankModel->rot);
    MBDModelKill(duel01_BankModel);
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
void duel01_PieceEmit(omObjData *);
typedef struct SprModelEntry {
    /* 0x00 */ u16 model;
    /* 0x02 */ u8 pad[0x22];
} SprModelEntry;
extern SprModelEntry *HmfSprData;
s16 HmfSprModelLink(s16, s32);
void HmfSprAlphaSet(s16, s32);
void HmfSprColorSet(s16, s32, s32, s32);
// Create the pieces of a particle effect.
void duel01_PieceCreate(void) {
    DuelSmokeWork *w;
    void *data;
    s32 i;

    HmfSprInit(0x1A);
    duel01_PieceObj = omAddObj(500, 0, 0, -1, duel01_PieceEmit);
    w = duel01_PieceObj->data = HuMemAllocTag(sizeof(DuelSmokeWork), 0x7918);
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
    duel01_PieceObj->work[0] = 0;
    w->delay = 0;
}

void HmfSprAttrChange(s16, s32, s32);
void HmfSprRestart(s16);
void MBDVecNormalize(Vec *);
// Move the pieces and start new ones.
void duel01_PieceEmit(omObjData *obj) {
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
                w->vel[i].x = duel01_BankModel->rot.x;
                w->vel[i].y = -0.8f;
                w->vel[i].z = duel01_BankModel->rot.z;
                MBDVecNormalize(&w->vel[i]);
                w->vel[i].x = 2.0f * w->vel[i].x;
                w->vel[i].y = 2.0f * w->vel[i].y;
                w->vel[i].z = 2.0f * w->vel[i].z;
                w->pos[i].x = duel01_BankModel->rot.x * 10.0f + duel01_BankModel->coords.x;
                w->pos[i].z = duel01_BankModel->rot.z * 10.0f + duel01_BankModel->coords.z;
                w->pos[i].y = duel01_BankModel->coords.y + 6.0f;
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
s32 duel01_PieceActiveCheck(void) {
    DuelObjWork *work = duel01_PieceObj->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (work->unk_180[i] != 0) {
            return 1;
        }
    }
    return 0;
}

// Remove the pieces.
void duel01_PieceKill(void) {
    DuelObjWork *work = duel01_PieceObj->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        HmfSprKill(work->unk_1A0[i]);
    }
    omDelObj(duel01_PieceObj);
    HmfSprClose();
}

// Start sending out new pieces.
void duel01_PieceEmitOn(void) {
    duel01_PieceObj->work[0] = 1;
}

// Stop sending out new pieces. Those already out finish their flight.
void duel01_PieceEmitOff(void) {
    duel01_PieceObj->work[0] = 0;
}

// Baby Bowser attack: a Bowser figure (model 8) takes his place behind a puff of smoke and
// attacks. With no hit flags the attack misses.
void duel01_BabyBowserAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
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
        ghost = MBDModelCreate(duel01_PartnerGhostModelTbl[level * 4], 0);
        Hu3DModelTaskModeSet(ghost->omObj1->model[0], 0);
        Hu3DModelRemakeStatic(ghost->omObj1->model[0]);
        MBDModelTempAllocFree(ghost);
        MBDModelDispOff(ghost);
        MBDPartnerMotionPlay(attackerObj, 0, 0);
        MBDModelMotionWait(attackerObj);
        duel01_SmokeAppearExec(attackerObj, 1);
        HuAudFXPlay(0x29C);
        MBDMotionSet(duel01_BankModel, 0, 2);
        HuVecCopy3F(&pos, &duel01_BankModel->coords);
        HuVecCopy3F(&rot, &duel01_BankModel->rot);
        if (defenderObj != NULL) {
            HuVecCopy3F(&target, &defenderObj->coords);
        } else {
            HuVecCopy3F(&target, &player->player_obj->coords);
        }
        MBDVecDirGet((s32)&duel01_BankModel->coords, (s32)&target, (unkStruct01 *)&duel01_BankModel->rot);
        ang = MBDVecAngleGet(&duel01_BankModel->rot) + 180.0f;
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
        HuPrcChildLink(process, MBDPosMoveCreate(&duel01_BankModel->coords, (s32)&target, &duel01_BankModel->coords, 0.5f));
        duel01_CameraStop();
        duel01_PosMoveFaster((s32)defenderObj, (unkStruct05 *)player, hitFlags, 0.8f);
        MBDModelDispOn(ghost);
        Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
        HuVecCopy3F(&ghost->coords, &duel01_BankModel->coords);
        MBDVecDirGet((s32)&ghost->coords, (s32)&target, (unkStruct01 *)&ghost->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&target, &ghost->coords, 0.5f));
        HuPrcChildWait();
        MBDModelDispOff(ghost);
        if (level == 1) {
            MBDMotionSet(duel01_BankModel, 3, 0);
            if (hitFlags & 8) {
                duel01_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 50);
            } else {
                HuPrcSleep(8);
                p = &mid;
                if (hitFlags & 1) {
                    HuVecAdd(p, &defenderObj->coords, &duel01_BankModel->coords);
                } else {
                    HuVecAdd(p, &player->player_obj->coords, &duel01_BankModel->coords);
                }
                HuVecMulScalar(p, 0.5f, p);
                mid.y += 5.0f;
                effect = MBDPtclModelCreate(0xB0025, duel01_SparkleFile);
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
            MBDModelMotionWait(duel01_BankModel);
            MBDMotionSet(duel01_BankModel, -1, 2);
            HuPrcSleep(20);
        } else {
            MBDMotionSet(duel01_BankModel, 1, 0);
            HuPrcSleep(30);
            duel01_PieceCreate();
            duel01_PieceEmitOn();
            HuAudFXPlay(0x1E4);
            if (hitFlags & 8) {
                duel01_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 50);
            }
            MBDModelMotionWait(duel01_BankModel);
            MBDMotionSet(duel01_BankModel, 2, 2);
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
            duel01_PieceEmitOff();
            while ((s16)duel01_PieceActiveCheck() != 0) {
                HuPrcVSleep();
            }
            MBDMotionShiftSet(duel01_BankModel, -1, 0, 5, 2);
            HuPrcSleep(10);
            duel01_PieceKill();
        }
        duel01_SmokeVanishExec(attackerObj);
        MBDVecDirGet((s32)&attackerObj->coords, (s32)&pos, (unkStruct01 *)&attackerObj->rot);
        MBDMotionSet(attackerObj, 0, 2);
        HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&pos, &attackerObj->coords, 3.0f));
        MBDModelDispOn(ghost);
        Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
        HuVecCopy3F(&ghost->coords, &attackerObj->coords);
        MBDVecDirGet((s32)&ghost->coords, (s32)&pos, (unkStruct01 *)&ghost->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&pos, &ghost->coords, 3.0f));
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
        duel01_SmokeAppearExec(attackerObj, 0);
        HuAudFXPlay(0x2A0);
        duel01_MissSprCreate((unkStruct04 *)attackerObj);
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
void duel01_ChompAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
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
    obj = MBDModelCreate(duel01_PartnerGhostModelTbl[level * 4], 0);
    Hu3DModelTaskModeSet(obj->omObj1->model[0], 0);
    Hu3DModelRemakeStatic(obj->omObj1->model[0]);
    MBDModelTempAllocFree(obj);
    MBDModelDispOff(obj);
    HuVecCopy3F(&start, &attackerObj->coords);
    HuVecCopy3F(&target, &player->player_obj->coords);
    MBDVecDirGet((s32)&attackerObj->coords, (s32)&target, (unkStruct01 *)&attackerObj->rot);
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
    duel01_CameraStop();
    duel01_PosMoveFaster((s32)defenderObj, (unkStruct05 *)player, 0, 7.0f);
    if (level == 1) {
        MBDPartnerMotionPlay(attackerObj, 0, 2);
        HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&target, &attackerObj->coords, 7.0f));
        MBDModelDispOn(obj);
        Hu3DMotionTimeSet(obj->omObj1->model[0], 0.0f);
        HuVecCopy3F(&obj->coords, &attackerObj->coords);
        MBDVecDirGet((s32)&obj->coords, (s32)&target, (unkStruct01 *)&obj->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&obj->coords, (s32)&target, &obj->coords, 7.0f));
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
        HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&start, &attackerObj->coords, 3.0f));
        HuVecCopy3F(&obj->coords, &attackerObj->coords);
        MBDVecDirGet((s32)&obj->coords, (s32)&start, (unkStruct01 *)&obj->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&obj->coords, (s32)&start, &obj->coords, 3.0f));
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
        HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&target, &attackerObj->coords, 7.0f));
        MBDModelDispOn(obj);
        Hu3DMotionTimeSet(obj->omObj1->model[0], 0.0f);
        HuVecCopy3F(&obj->coords, &attackerObj->coords);
        MBDVecDirGet((s32)&obj->coords, (s32)&target, (unkStruct01 *)&obj->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&obj->coords, (s32)&target, &obj->coords, 7.0f));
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
        duel01_PartnerModelSet(enemyIndex, 0);
        MBDObjJumpWait(attackerObj);
        HuAudFXPlay(0x1F0);
        HuPrcChildLink(process, duel01_CameraMoveStart(10, 1));
        HuPrcChildWait();
        HuPrcSleep(10);
        for (i = 20; i >= 0; i -= 2) {
            size = i / 10.0f + 1.0f;
            HuVecCopyXYZ(&attackerObj->scale, size, size, size);
            HuPrcVSleep();
        }
        HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&start, &attackerObj->coords, 3.0f));
        MBDModelDispOn(obj);
        Hu3DMotionTimeSet(obj->omObj1->model[0], 0.0f);
        HuVecCopy3F(&obj->coords, &attackerObj->coords);
        MBDVecDirGet((s32)&obj->coords, (s32)&start, (unkStruct01 *)&obj->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&obj->coords, (s32)&start, &obj->coords, 3.0f));
        HuPrcChildWait();
        MBDMotionSet(attackerObj, -1, 2);
        MBDPartnerPosSet(playerIndex);
        MBDModelKill(obj);
        duel01_PartnerModelSet(enemyIndex, 1);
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

Process *MBDPosMoveLineCreate(Vec *, Vec *, Vec *, f32);
void MBDBackTPLvlSet(s32);
// Snifit attack: fire a shot at the defender. Level 2 fires two.
void duel01_SnifitAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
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
        fx1 = duel01_PartnerModelCreate(0x4C);
        HuPrcVSleep();
        fx2 = duel01_PartnerModelCreate(0x53);
        HuPrcVSleep();
    }
    if (defenderObj != 0) {
        HuVecCopy3F(&target, &defenderObj->coords);
    } else {
        HuVecCopy3F(&target, &player->player_obj->coords);
    }
    MBDVecDirGet((s32)(&attackerObj->coords), (s32)(&target), (unkStruct01 *)(&attackerObj->rot));
    bolt = MBDModelCreate(0x58, 0);
    MBDModelDispOff(bolt);
    HuPrcVSleep();
    if (level == 2) {
        bolt2 = MBDModelCreate(0x53, 0);
        MBDModelDispOff(bolt2);
        HuPrcVSleep();
    }
    HuAudFXPlay(0x2A3);
    MBDPartnerMotionPlayShift(attackerObj, level - 1, 0, 5, 2);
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
    duel01_CameraStop();
    MBDModelDispOn(bolt);
    HuPrcChildLink(process, MBDPosMoveLineCreate(p, &target, p, 4.0f));
    HuPrcChildLink(process, ((Process * (*)(s32, unkStruct05 *, s32, f32)) duel01_PosMoveFaster)((s32)defenderObj, (unkStruct05 *)player, hitFlags, 4.0f));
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
        duel01_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 20);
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
            duel01_ModelShow(fx1, &pos);
            HuVecCopyXYZ(&fx1->scale, 2.0f, 2.0f, 2.0f);
            duel01_ModelShow(fx2, &pos);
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
void duel01_PiranhaPlantAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level) {
    Vec target;
    Vec start;
    Vec mid;
    GW_PLAYER *player = MBDGetPlayerStruct(enemyIndex);
    Process *process = HuPrcCurrentGet();
    s32 effect = -1;
    Object *spark = NULL;
    Object *ghost;

    if (level == 1) {
        spark = duel01_PartnerModelCreate(0x45);
    }
    ghost = MBDModelCreate(duel01_PartnerGhostModelTbl[level * 4], 0);
    Hu3DModelTaskModeSet(ghost->omObj1->model[0], 0);
    Hu3DModelRemakeStatic(ghost->omObj1->model[0]);
    MBDModelTempAllocFree(ghost);
    MBDModelDispOff(ghost);
    MBDPartnerMotionLoad(7);
    MBDMotionSet(attackerObj, 0, 2);
    duel01_AttackPosGet(attackerObj, defenderObj, player, &target, &start, 7.5f);
    duel01_CameraStop();
    duel01_PosMoveFaster((s32)defenderObj, (unkStruct05 *)player, hitFlags, 3.0f);
    HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&target, &attackerObj->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &attackerObj->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&target, (unkStruct01 *)&ghost->rot);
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
        duel01_PartnerHopCreate((s32)player, (s32)defenderObj, 0, 30);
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
                duel01_ModelShow(spark, &mid);
            } else {
                effect = MBDPtclModelCreate(0xB0024, duel01_SparkleFile);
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
    MBDVecDirGet((s32)&attackerObj->coords, (s32)&start, (unkStruct01 *)&attackerObj->rot);
    MBDMotionSet(attackerObj, 0, 2);
    HuPrcChildLink(process, MBDPosMoveCreate(&attackerObj->coords, (s32)&start, &attackerObj->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &attackerObj->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&start, (unkStruct01 *)&ghost->rot);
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
void duel01_PartnerAttackSet(void) {
    PartnerFunc funcs[] = {
        duel01_KoopaAttackExec,
        duel01_GoombaAttackExec,
        duel01_ToadAttackExec,
        duel01_BobOmbAttackExec,
        duel01_BooAttackExec,
        duel01_WhompAttackExec,
        duel01_SnifitAttackExec,
        duel01_PiranhaPlantAttackExec,
        duel01_ChompAttackExec,
        duel01_ThwompAttackExec,
        duel01_MrBlizzardAttackExec,
        duel01_BabyBowserAttackExec
    };
    PartnerFunc altFuncs[] = {
        NULL,
        NULL,
        NULL,
        NULL,
        duel01_BooAttackExec,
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
void duel01_ObjectSetup(void) {
    omInitObjMan(160, 80);
    HmfLightColorSet(1, 255, 255, 255);
    HmfLightColorSet(2, 200, 200, 200);
    MBDObjectSetup(24, 0x241, 0);
    MBDMasuItemTypeApply();
    MBDMasuTypeListInit();
    duel01_BankObjCreate();
    duel01_MapCharACreate();
    duel01_MapCharBCreate();
    duel01_GateInit();
    duel01_PartnerAttackSet();
}

// Start the music, set up the objects and register the space events.
void duel01_BoardStart(void) {
    if (GwSystem.playMode & 4) {
        HuAudSeqPlay(0x1F);
    } else {
        HuAudSeqPlay(0x1E);
    }
    Hu3DCamInit(2);
    duel01_ObjectSetup();
    MBDMasuEventTblAdd(duel01_MasuEventTblA);
    MBDMasuEventTblAdd(duel01_MasuEventTblB);
    MBDHatenaSpaceFuncSet(duel01_RoulettePanelShow);
    MBDMoveStepHookSet(duel01_OpponentAheadGet);
    MBDStart(0);
}

// Set the board up again after coming back from another overlay.
void duel01_BoardResume(void) {
    Hu3DCamInit(1U);
    duel01_ObjectSetup();
    MBDStart(1);
}

// Turn the screw part ("neji") of the bank in the middle of the map by duel01_SpinSpeed degrees a
// frame.
void duel01_BankObjMain(void) {
    f32 angle = 0.0f;
    char *name = "neji";
    s16 model;
    BellMotion *motion;

    while (TRUE) {
        model = duel01_BankMapModel->omObj1->model[0];
        Hu3DMotionTrackOff(model, HmfModelData[model].motionNo, name, 0x4C, 0x46);
        motion = Hu3DModelObjGroupGet(duel01_BankMapModel->omObj1->model[0], name);
        angle += duel01_SpinSpeed;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        motion->unk_14 = angle;
        HuPrcVSleep();
    }
}

// Set the number on the bank from its coins (60 motion frames per coin).
void duel01_BankCoinUpdate(void) {
    Hu3DMotionTrackOff(duel01_BankMapModel->omObj1->model[0], HmfModelData[duel01_BankMapModel->omObj1->model[0]].motionNo, duel01_BankTexName, 0x4C, 0x46);
    Hu3DModelObjGroupGet(duel01_BankMapModel->omObj1->model[0], duel01_BankTexName)->unk_14 = (GwSystem.bank_coins - 5) * 60;
}

// Create the bank's object in the middle of the map.
void duel01_BankObjCreate(void) {
    Object *obj = MBDModelCreate(0x34, (s32)duel01_CoinModelFiles);

    MBDModelTempAllocFree(obj);
    duel01_BankMapModel = obj;
    obj->flags |= 2;
    HuVecCopy3F(&obj->coords, &MBDMasuGet(0x1D)->coords);
    duel01_BankCoinUpdate();
    duel01_BankProcess = omAddPrcObj(duel01_BankObjMain, 10, 0, 0);
    omPrcSetStatBit(duel01_BankProcess, 0xA0);
}

// Create the first map character.
void duel01_MapCharACreate(void) {
    Object *obj;
    Vec *startPos;
    s32 startSpace;
    s32 endSpace;

    obj = MBDModelCreate(0x32, 0);
    MBDModelTempAllocFree(obj);
    duel01_MapChar0 = obj;
    obj->flags |= 2;
    Hu3DMotionAttrChange(*obj->omObj1->model, 2, 1);
    startSpace = MBDMasuGet(duel01_GateMasuA0);
    endSpace = MBDMasuGet(duel01_GateMasuB0);
    startPos = startSpace + 8;
    HuVecCopy3F(&obj->coords, startPos);
    MBDVecDirGet((s32)startPos, endSpace + 8, (unkStruct01 *)&obj->rot);
}

extern f32 duel01_MapCharSpinAmount0;
// Spin the first map character's model.
void duel01_MapCharSpinProc0(void) {
    s32 angle = *(s32 *)HuPrcCurrentGet()->user_data;
    f32 a;

    while (TRUE) {
        a = angle;
        angle += 45;
        sincosdf(sindf(a) * duel01_MapCharSpinAmount0, &HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[1], &HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[0]);
        HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[4] = -HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[1];
        HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[5] = HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[0];
        HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[2] = HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[3] =
            HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[7] = HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[6] =
                HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[8] = HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[9] =
                    HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[11] = HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[12] =
                        HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[13] = HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[14] = 0.0f;
        HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[10] = HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[15] = 1.0f;
        if (angle >= 360) {
            angle -= 360;
        }
        HuPrcVSleep();
    }
}

extern Process *duel01_MapCharSpinProcess0;
extern f32 duel01_MapCharSpinAmount0;
void duel01_MapCharSpinProc0(void);
// Start spinning, turning from the side the given point is on.
void duel01_MapCharSpinCreate0(Vec *pos) {
    Process *process;
    s32 *angle;

    duel01_MapCharSpinAmount0 = 10.0f;
    process = duel01_MapCharSpinProcess0 = omAddPrcObj(duel01_MapCharSpinProc0, 10, 0, 0x40);
    angle = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = angle;
    if (pos->x <= duel01_MapChar0->coords.x) {
        *angle = 180;
    } else {
        *angle = 0;
    }
}

extern Process *duel01_MapCharSpinProcess0;
extern f32 duel01_MapCharSpinAmount0;
// Slow the spin down and stop it.
void duel01_MapCharSpinStop0(void) {
    if (duel01_MapCharSpinProcess0 != NULL) {
        while (duel01_MapCharSpinAmount0 >= 0.0f) {
            duel01_MapCharSpinAmount0 -= 1.0f;
            HuPrcVSleep();
        }
        omDelPrcObj(duel01_MapCharSpinProcess0);
        sincosdf(0.0f, &HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[1], &HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[0]);
        HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[4] = -HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[1];
        HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[5] = HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[0];
        HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[2] = HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[3] =
            HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[7] = HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[6] =
                HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[8] = HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[9] =
                    HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[11] = HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[12] =
                        HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[13] = HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[14] = 0.0f;
        HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[10] = HmfModelData[duel01_MapChar0->omObj1->model[0]].mtx[15] = 1.0f;
    }
}

const char duel01_BankTexName[] = "bell";

// Make the map character squash and bounce.
void duel01_MapCharBounce0(void) {
    s32 i;
    f32 amp;
    f32 y;

    Hu3DMotionAttrChange(duel01_MapChar0->omObj1->model[0], 5, 0);
    Hu3DMotionSpeedSet(duel01_MapChar0->omObj1->model[0], 1.5f);
    MBDModelMotionWait(duel01_MapChar0);
    amp = 0.5f;
    i = 0;
    do {
        y = 1.0f - cosdf(i) * amp;
        i += 60;
        amp -= 0.013888888888888888;
        HuVecCopyXYZ(&duel01_MapChar0->scale, 1.0f, y, 1.0f);
        HuPrcVSleep();
    } while (i < 2160);
    HuVecCopyXYZ(&duel01_MapChar0->scale, 1.0f, 1.0f, 1.0f);
    omDelPrcObj(NULL);
}

// Play the first map character's action.
void duel01_MapCharAAction(void) {
    omAddPrcObj(duel01_MapCharBounce0, 10, 0, 0);
}

// Put the first map character back to idle.
void duel01_MapCharAIdle(void) {
    Hu3DMotionAttrChange(*duel01_MapChar0->omObj1->model, 1, 4);
    Hu3DMotionSpeedSet(*duel01_MapChar0->omObj1->model, 1.0f);
}

// Create the second map character.
void duel01_MapCharBCreate(void) {
    Object *obj;
    Vec *startPos;
    s32 startSpace;
    s32 endSpace;

    obj = MBDModelCreate(0x33, 0);
    MBDModelTempAllocFree(obj);
    duel01_MapChar1 = obj;
    obj->flags |= 2;
    Hu3DMotionAttrChange(*obj->omObj1->model, 2, 1);
    startSpace = MBDMasuGet(duel01_GateMasuA1);
    endSpace = MBDMasuGet(duel01_GateMasuB1);
    startPos = startSpace + 8;
    HuVecCopy3F(&obj->coords, startPos);
    MBDVecDirGet((s32)startPos, endSpace + 8, (unkStruct01 *)&obj->rot);
}

extern f32 duel01_MapCharSpinAmount1;
// Spin the second map character's model.
void duel01_MapCharSpinProc1(void) {
    s32 angle = *(s32 *)HuPrcCurrentGet()->user_data;
    f32 a;

    while (TRUE) {
        a = angle;
        angle += 45;
        sincosdf(sindf(a) * duel01_MapCharSpinAmount1, &HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[1], &HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[0]);
        HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[4] = -HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[1];
        HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[5] = HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[0];
        HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[2] = HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[3] =
            HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[7] = HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[6] =
                HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[8] = HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[9] =
                    HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[11] = HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[12] =
                        HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[13] = HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[14] = 0.0f;
        HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[10] = HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[15] = 1.0f;
        if (angle >= 360) {
            angle -= 360;
        }
        HuPrcVSleep();
    }
}

extern Process *duel01_MapCharSpinProcess1;
extern f32 duel01_MapCharSpinAmount1;
void duel01_MapCharSpinProc1(void);
// Start spinning, turning from the side the given point is on.
void duel01_MapCharSpinCreate1(Vec *pos) {
    Process *process;
    s32 *angle;

    duel01_MapCharSpinAmount1 = 10.0f;
    process = duel01_MapCharSpinProcess1 = omAddPrcObj(duel01_MapCharSpinProc1, 10, 0, 0x40);
    angle = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = angle;
    if (pos->x <= duel01_MapChar1->coords.x) {
        *angle = 180;
    } else {
        *angle = 0;
    }
}

extern Process *duel01_MapCharSpinProcess1;
extern f32 duel01_MapCharSpinAmount1;
// Slow the spin down and stop it.
void duel01_MapCharSpinStop1(void) {
    if (duel01_MapCharSpinProcess1 != NULL) {
        while (duel01_MapCharSpinAmount1 >= 0.0f) {
            duel01_MapCharSpinAmount1 -= 1.0f;
            HuPrcVSleep();
        }
        omDelPrcObj(duel01_MapCharSpinProcess1);
        sincosdf(0.0f, &HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[1], &HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[0]);
        HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[4] = -HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[1];
        HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[5] = HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[0];
        HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[2] = HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[3] =
            HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[7] = HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[6] =
                HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[8] = HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[9] =
                    HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[11] = HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[12] =
                        HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[13] = HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[14] = 0.0f;
        HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[10] = HmfModelData[duel01_MapChar1->omObj1->model[0]].mtx[15] = 1.0f;
    }
}

// Make the map character squash and bounce.
void duel01_MapCharBounce1(void) {
    s32 i;
    f32 amp;
    f32 y;

    Hu3DMotionAttrChange(duel01_MapChar1->omObj1->model[0], 5, 0);
    Hu3DMotionSpeedSet(duel01_MapChar1->omObj1->model[0], 1.5f);
    MBDModelMotionWait(duel01_MapChar1);
    amp = 0.5f;
    i = 0;
    do {
        y = 1.0f - cosdf(i) * amp;
        i += 60;
        amp -= 0.013888888888888888;
        HuVecCopyXYZ(&duel01_MapChar1->scale, 1.0f, y, 1.0f);
        HuPrcVSleep();
    } while (i < 2160);
    HuVecCopyXYZ(&duel01_MapChar1->scale, 1.0f, 1.0f, 1.0f);
    omDelPrcObj(NULL);
}

// Play the second map character's action.
void duel01_MapCharBAction(void) {
    omAddPrcObj(duel01_MapCharBounce1, 10, 0, 0);
}

// Put the second map character back to idle.
void duel01_MapCharBIdle(void) {
    Hu3DMotionAttrChange(*duel01_MapChar1->omObj1->model, 1, 4);
    Hu3DMotionSpeedSet(*duel01_MapChar1->omObj1->model, 1.0f);
}

typedef struct D01SpacePair {
    s16 from;
    s16 to;
} D01SpacePair;

extern s16 duel01_MapCharPosMasuTbl[];
extern D01SpacePair duel01_MasuPairTbl[];

// Create the gate objects.
void duel01_GateCreate(s16 gateNo) {
    Object *obj;
    SpaceData *from;
    s32 pad[2];

    if (duel01_MapObjModels[gateNo] != NULL) {
        return;
    }
    if (duel01_MapObjExtra == NULL) {
        obj = MBDModelCreate(0x2D, NULL);
        MBDModelTempAllocFree(obj);
        duel01_MapObjExtra = obj;
    } else {
        obj = MBDModelLinkCreate(duel01_MapObjExtra);
    }
    duel01_MapObjModels[gateNo] = obj;
    obj->flags |= 2;
    Hu3DMotionAttrChange(obj->omObj1->model[0], 2, 1);
    HuVecCopy3F(&obj->coords, &MBDMasuGet(duel01_MapCharPosMasuTbl[gateNo])->coords);
    from = MBDMasuGet(duel01_MasuPairTbl[gateNo].from);
    MBDVecDirGet((s32)&from->coords, (s32)&MBDMasuGet(duel01_MasuPairTbl[gateNo].to)->coords, (unkStruct01 *)&obj->rot);
}

// Set up the gates.
void duel01_GateInit(void) {
    s32 i;

    duel01_MapObjExtra = NULL;
    for (i = 0; i < 2; i++) {
        duel01_MapObjModels[i] = 0;
        duel01_GateCreate(i);
    }
}

// Play the gate opening.
void duel01_GateOpen(s32 index) {
    if (duel01_GateEventF == 0) {
        HuAudFXPlay(0x1C4);
    }
    duel01_GateEventF = 1;
    Hu3DMotionAttrChange(duel01_MapObjModels[index]->omObj1->model[0], 5, 0);
    HuPrcSleep(10);
}

// Play the gate closing.
void duel01_GateClose(s32 index) {
    Hu3DMotionAttrChange(duel01_MapObjModels[index]->omObj1->model[0], 1, 4);
    duel01_GateEventF = 0;
}

GW_PLAYER *MBDGetPlayerStruct(s32);

// Get the number of the other player.
static inline GW_PLAYER *GetOpponent(void) {
    return MBDGetPlayerStruct((s8)(GwSystem.current_player_index ^ 1));
}

// Computer player: score for the roll, from its stars and the opponent's position.
s32 duel01_CpuMoveScoreGet(void) {
    GW_PLAYER *opponent = GetOpponent();
    s8 cur = GwSystem.current_player_index;
    s32 score = (5 - GwPlayer[cur].star) * 10;

    if (mbWalkNum < 4) {
        if (cur == 0) {
            if (opponent->clink == 0) {
                if (opponent->cidx - 8 == mbWalkNum) {
                    score = 0;
                }
                if (opponent->cidx - 8 < mbWalkNum) {
                    score += 20;
                }
            }
        } else if (opponent->clink == 1) {
            if (opponent->cidx - 8 == mbWalkNum) {
                score = 0;
            }
            if (opponent->cidx - 8 < mbWalkNum) {
                score += 20;
            }
        }
    }
    return score;
}

// Computer player: the score of the current front partner, or 0 without one.
s16 duel01_CpuFrontPartnerScoreGet(void) {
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

// Computer player: score a partner.
s16 duel01_CpuPartnerScoreGet(s32 index) {
    s16 table[] = {
        70, 10, 50, 20, 30, 90,
        10, 10, 20, 80, 60, 30
    };

    return table[index];
}

typedef struct DuelCpuPick {
    s8 id;
    s8 chance;
} DuelCpuPick;
extern DuelCpuPick duel01_CpuPartnerPickTbl[];
extern DuelCpuPick *duel01_CpuPartnerPickCharTbl[];
// Computer player: pick which partner to hire.
s32 duel01_CpuPartnerSelect(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 sel = -1;
    s32 i;
    s32 r;

    r = MBDRand(10.0f);
    switch (player->cpu_difficulty) {
        case 0:
        case 1:
            break;
        case 2:
        case 3:
            if ((*(s32 *)&player->stats.partners.frontID & 0xFFFF0000) != 0xFFFF0000) {
                if (r < 6) {
                    if (player->stats.prize.gamblePrize != -1) {
                        sel = player->stats.prize.gamblePrize;
                    }
                    if (player->stats.prize.duelNo != -1) {
                        sel = player->stats.prize.duelNo;
                    }
                    break;
                } else if (r < 8) {
                    for (i = 0; (&duel01_CpuPartnerPickTbl[0].id)[i * 2] != -1; i++) {
                        if ((&duel01_CpuPartnerPickTbl[0].chance)[i * 2] > MBDRand(100.0f)) {
                            break;
                        }
                    }
                    sel = duel01_CpuPartnerPickTbl[i].id;
                    break;
                }
            }
            for (i = 0; -1 != duel01_CpuPartnerPickCharTbl[player->chr][i].id; i++) {
                if (duel01_CpuPartnerPickCharTbl[player->chr][i].chance > MBDRand(100.0f)) {
                    break;
                }
            }
            sel = duel01_CpuPartnerPickCharTbl[player->chr][i].id;
            break;
    }
    if (sel == -1) {
        sel = MBDRand(12.0f);
    }
    if ((u32)sel < 12) {
        return sel;
    }
    return 0;
}

// Pulse the color of a message window.
void duel01_MesWinFlashProc(void) {
    struct {
        s32 unk0;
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
    win = data->unk0;
    ((void (*)(s16, s32, s32, s32))HuWinBGColSet)(win, 0x43, 0x80, 1);
    while (TRUE) {
        if (duel01_MesWinFlashF != 0) {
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
// partner ID in duel01_StartPartnerId.
void duel01_RouletteProc(void) {
    DuelSprPos3 pos = duel01_RouletteSprPos;
    DuelFile6 files = duel01_RouletteSprFiles;
    u8 order[32];
    DuelSfx12 sfx;
    s32 player = *(s32 *)HuPrcCurrentGet()->user_data;
    s32 handle;
    s16 win;
    Process *spin = NULL;
    s32 mode;
    s32 target = -1;
    s32 count = 11;
    DuelItemWindow *w;
    void *data;
    s32 stop;
    s32 wait;
    s32 ang;
    s32 i;
    u8 prev;
    u8 *p;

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
        spin = omAddPrcObj(duel01_MesWinFlashProc, 10, 0, 0x40);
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
        stop = MBDRand(10.0f) + 10;
        target = duel01_CpuPartnerSelect();
        if (mode == 2 && target != -1) {
            stop = 5;
        }
    } else {
        stop = -1;
    }
    handle = MBDHelpWinPosCreate(0x13, 0xB9, 0);
    duel01_MesWinFlashF = 1;
    prev = 0xFF;
    p = order;
    do {
        MBDArrayShuffle(p, 11);
        if (prev == order[0]) {
            prev = p[count];
            p[count] = order[0];
            order[0] = prev;
            prev = 0xFF;
        }
        for (i = 0; i <= count; i++) {
            HuAudFXPlay(0x1C8);
            prev = p[i];
            HuSprAnmSet(w->group, 2, p[i], 0);
            HuSprAnmModeSet(w->group, 2, 1);
            wait = (mode == 2) ? 15 : 1;
            do {
                if (stop > 0) {
                    if (mode != 2 || target == -1 || target == p[i]) {
                        if (--stop == 0) {
                            break;
                        }
                    }
                } else if (ContBtnDown[GwPlayer[player].pad] & 0x8000) {
                    break;
                }
                HuPrcVSleep();
            } while (--wait != 0);
            if (wait != 0) {
                break;
            }
        }
    } while (i == count + 1);
    sfx = duel01_RouletteSfxTbl;
    HuAudFXPlay(sfx.s[order[i]]);
    duel01_MesWinFlashF = 0;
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
    duel01_StartPartnerId = order[i];
    MBDHelpWinKill(handle);
    if (spin != NULL) {
        omDelPrcObj(spin);
    }
    MBDSprSetKill(w);
    HuWinKill(win);
    mbItemBtnF = 1;
    omDelPrcObj(NULL);
}

#define EBF2C4 ((Process * (*)(Vec *, Vec *, Vec *, s32)) MBDPlayerPosMoveCreate)

// Walk a player to their starting box, run the partner roulette and bring the partner out. Returns
// the partner ID.
s32 duel01_StartWalkExec(s32 playerIndex) {
    Vec rot;
    Vec cam;
    Vec pos;
    Object *smoke[4];
    Vec unused[2];
    DuelVecTbl4 offs;
    Vec2f unused2;
    SpaceData *from = MBDMasuGet(duel01_StartFromMasuTbl[playerIndex * 6]);
    SpaceData *to = MBDMasuGet(duel01_StartToMasuTbl[playerIndex * 6]);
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
    HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&cam, (s32)&pos, &cam, 3.0f));
    MBDPlayerMotionSetCur(-1, 0, 2);
    MBDVecDirGet((s32)&player->player_obj->coords, (s32)&from->coords, (unkStruct01 *)&player->player_obj->rot);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&player->player_obj->coords, (s32)&from->coords, &player->player_obj->coords, 3.0f));
    HuPrcChildWait();
    MBDVecDirGet((s32)&player->player_obj->coords, (s32)&to->coords, (unkStruct01 *)&player->player_obj->rot);
    MBDPlayerMotionSetCur(-1, 7, 0);
    HuPrcSleep(8);
    HuAudFXPlay(0x1C9);
    if (playerIndex == 0) {
        duel01_MapCharSpinCreate0(&player->player_obj->coords);
    } else {
        duel01_MapCharSpinCreate1(&player->player_obj->coords);
    }
    MBDModelMotionWait(player->player_obj);
    MBDPlayerMotionSetCur(-1, -1, 2);
    duel01_StartPartnerId = -1;
    process = omAddPrcObj(duel01_RouletteProc, 10, 0, 0x40);
    process->user_data = HuMemMemoryAlloc(process->heap, 0x10);
    *(s32 *)process->user_data = playerIndex;
    space = MBDMasuGet(duel01_HopMasuTbl[playerIndex * 6]);
    MBDVecDirGet((s32)&player->player_obj->coords, (s32)&space->coords, (unkStruct01 *)&player->player_obj->rot);
    MBDPlayerMotionSetCur(-1, 0, 2);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&player->player_obj->coords, (s32)&space->coords, &player->player_obj->coords, 2.0f));
    HuPrcChildWait();
    MBDPlayerMotionSetCur(-1, -1, 2);
    MBDVecForwardSet(&rot);
    MBDVecTurnCreate(&player->player_obj->rot, &rot, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    while (duel01_StartPartnerId == -1) {
        HuPrcVSleep();
    }
    HuVecCopy3F(&pos, &to->coords);
    pos.y += 26.0f;
    HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&cam, (s32)&pos, &cam, 2.0f));
    HuPrcChildWait();
    if (playerIndex == 0) {
        duel01_MapCharSpinStop0();
    } else {
        duel01_MapCharSpinStop1();
    }
    base = MBDModelCreate(0x35, 0);
    MBDModelDispOff(base);
    partner = MBDPartnerModelCreate(duel01_StartPartnerId);
    HuVecCopy3F(&partner->coords, &to->coords);
    partner->coords.y += 26.0f;
    MBDModelDispOff(partner);
    HuAudFXPlay(0x1CA);
    if (playerIndex == 0) {
        duel01_MapCharAAction();
    } else {
        duel01_MapCharBAction();
    }
    HuPrcSleep(20);
    offs = duel01_PartnerOfsTbl;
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
        HuPrcSleep(4);
    }
    HuPrcSleep(25);
    for (i = 0; i < 4; i++) {
        MBDModelKill(smoke[i]);
    }
    MBDModelKill(base);
    MBDCameraFocusModeSet(5);
    MBDFocusObjSet(partner);
    back = &MBDMasuGet(duel01_StartFromMasuTbl[playerIndex * 6])->coords;
    MBDVecDirGet((s32)&partner->coords, (s32)back, (unkStruct01 *)&partner->rot);
    partner->velocity.x = partner->coords.y;
    partner->coords.y = 0.0f;
    MBDObjJumpStart(partner, 2.0f, -0.255f);
    HuPrcChildLink(HuPrcCurrentGet(), EBF2C4(&partner->coords, back, &partner->coords, 20));
    HuPrcChildWait();
    MBDObjJumpWait(partner);
    if (playerIndex == 0) {
        duel01_MapCharAIdle();
    } else {
        duel01_MapCharBIdle();
    }
    MBDCameraFocusModeSet(4);
    MBDCameraFocusVecSet(&cam);
    HuVecCopy3F(&cam, &partner->coords);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&cam, (s32)&player->player_obj->coords, &cam, 2.0f));
    HuPrcChildWait();
    MBDCameraFocusModeSet(1);
    duel01_ActivePartner = partner;
    return duel01_StartPartnerId;
}

// A player's visit to their own start space: give 10 coins, get a partner from the roulette into
// the front or back place (letting one go if it is taken) and give a bonus if both partners are
// the same.
void duel01_LandEventExec(s32 playerIndex) {
    Vec pos;
    DuelSelB tbl;
    DuelSelH sel;
    DuelVec3 ofs;
    Vec a;
    Vec b;
    Vec c;
    Vec d;
    GW_PLAYER *player;
    Object *partner;
    s32 i;
    s32 result;
    s16 choice;
    s32 flag;

    player = MBDGetPlayerStruct(-1);
    tbl = duel01_RouletteSelTbl;
    sel = duel01_RouletteSelSprTbl;
    MBDDiceNumberKill(playerIndex);
    MBDPlayerMotionSet(-1, -1, 2);
    MBDVecForwardSet(&pos);
    MBDVecTurnCreate(&player->player_obj->rot, &pos, &player->player_obj->rot, 8);
    HuPrcChildLink(HuPrcCurrentGet(), MBDCameraZoomMotStart(2.0f));
    HuPrcChildWait();
    if ((player->stats.partners.frontID != -1 && player->stats.partners.frontPoweredUp == 2) ||
        (player->stats.partners.backID != -1 && player->stats.partners.backPoweredUp == 2)) {
        MBDDlgWinExecCenter(0x1F00);
        Duel_PowerDownPartners(playerIndex);
    }
    MBDHostCreate(&MBDMasuGet(duel01_HopMasuTbl[playerIndex * 6])->coords);
    MBDHostLowerSe(0);
    MBDHostBobStart();
    HuAudFXPlay(0x159);
    MBDDlgWinExec(0x16, 0x1F01);
    MBDPlayerMotionSetCur(-1, 6, 0);
    MBDCoinChangeCreate(playerIndex, 10);
    MBDCoinTakeCreate(playerIndex, 10);
    HuPrcSleep(30);
    MBDPlayerMotionSetCur(-1, -1, 2);
    if ((*(s32 *)&player->stats.partners.frontID & 0xFFFF0000) == 0xFFFF0000) {
        MBDDlgWinExec(0x16, 0x1F04);
        result = duel01_StartWalkExec(playerIndex);
    loop1:
        MBDDlgWinSpeakerCreate(0x16, 0x1F05);
        if (MBDPlayerComCheck((s16)playerIndex) == 0) {
            HuWinPadMaskSet(mbdDlgWinId, tbl.v[GwPlayer[playerIndex].pad]);
            sel.v[GwPlayer[playerIndex].pad] = -1;
            HuWinComKeyGet(sel.v[0], sel.v[1], sel.v[2], sel.v[3]);
        } else {
            if (duel01_CpuMoveScoreGet() >= MBDRand(100.0f) || ((s32(*)(s16))duel01_CpuPartnerScoreGet)(result) >= MBDRand(100.0f)) {
                sel.v[GwPlayer[playerIndex].pad] = 0x400;
                HuWinComKeyWait(sel.v[0], sel.v[1], sel.v[2], sel.v[3], MBDMesSpeedGet());
            }
            sel.v[GwPlayer[playerIndex].pad] = -0x8000;
            HuWinComKeyWait(sel.v[0], sel.v[1], sel.v[2], sel.v[3], MBDMesSpeedGet());
            HuWinAttrChange(mbdDlgWinId, 2, 2);
        }
        choice = HuWinChoiceWait(mbdDlgWinId, 0, 1);
        sel.v[GwPlayer[playerIndex].pad] = 0;
        MBDDlgWinClose();
        MBDDlgWinKill();
        if (choice == 2) {
            duel01_MapViewExec();
            goto loop1;
        }
        if (choice == 3) {
            mbItemBtnF = 0;
            MBDPartnerDescExec(playerIndex);
            mbItemBtnF = 1;
            goto loop1;
        }
    } else {
        MBDDlgWinExec(0x16, 0x1F02);
    loop2:
        MBDDlgWinSpeakerCreate(0x16, 0x1F03);
        if (MBDPlayerComCheck((s16)playerIndex) == 0) {
            HuWinPadMaskSet(mbdDlgWinId, tbl.v[GwPlayer[playerIndex].pad]);
            sel.v[GwPlayer[playerIndex].pad] = -1;
            HuWinComKeyGet(sel.v[0], sel.v[1], sel.v[2], sel.v[3]);
        } else {
            if (player->stats.partners.backID == -1 || ((s32(*)(void))duel01_CpuFrontPartnerScoreGet)() >= MBDRand(100.0f)) {
                sel.v[GwPlayer[playerIndex].pad] = 0x400;
                HuWinComKeyWait(sel.v[0], sel.v[1], sel.v[2], sel.v[3], MBDMesSpeedGet());
            }
            sel.v[GwPlayer[playerIndex].pad] = -0x8000;
            HuWinComKeyWait(sel.v[0], sel.v[1], sel.v[2], sel.v[3], MBDMesSpeedGet());
            HuWinAttrChange(mbdDlgWinId, 2, 2);
        }
        choice = HuWinChoiceWait(mbdDlgWinId, 0, 1);
        sel.v[GwPlayer[playerIndex].pad] = 0;
        MBDDlgWinClose();
        MBDDlgWinKill();
        if (choice == 2) {
            duel01_MapViewExec();
            goto loop2;
        }
        if (choice == 3) {
            mbItemBtnF = 0;
            MBDPartnerDescExec(playerIndex);
            mbItemBtnF = 1;
            goto loop2;
        }
        partner = MBDGetPlayerPartnerRef(playerIndex, choice);
        if (partner != NULL) {
            HuVecCopy3F(&pos, &partner->coords);
            pos.y += 2.0f;
            ofs = duel01_RouletteOfs;
            for (i = 0; i < 3; i++) {
                HuPrcChildLink(HuPrcCurrentGet(), MBDModelAnimCreate(0x4E, &pos, &ofs.v[i], 3.0f));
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
        result = duel01_StartWalkExec(playerIndex);
    }
    MBDPartnerOfsGet(playerIndex, &a, &b);
    MBDPlayerPathDirGet(playerIndex, &c, &d);
    MBDMotionShiftSet(duel01_ActivePartner, 0, 0, 5, 2);
    if (GwSystem.current_board_index == 2) {
        MBDObjJumpStart(duel01_ActivePartner, 2.0f, -0.2f);
    }
    if (choice == 0) {
        HuVecAdd(&a, &player->player_obj->coords, &a);
        MBDVecDirGet((s32)&duel01_ActivePartner->coords, (s32)&a, (unkStruct01 *)&duel01_ActivePartner->rot);
        HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&duel01_ActivePartner->coords, (s32)&a, &duel01_ActivePartner->coords, 3.0f));
        HuPrcChildWait();
        HuPrcChildLink(HuPrcCurrentGet(), MBDVecTurnCreate(&duel01_ActivePartner->rot, &c, &duel01_ActivePartner->rot, 7));
    } else {
        HuVecAdd(&b, &player->player_obj->coords, &b);
        MBDVecDirGet((s32)&duel01_ActivePartner->coords, (s32)&b, (unkStruct01 *)&duel01_ActivePartner->rot);
        HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&duel01_ActivePartner->coords, (s32)&b, &duel01_ActivePartner->coords, 3.0f));
        HuPrcChildWait();
        HuPrcChildLink(HuPrcCurrentGet(), MBDVecTurnCreate(&duel01_ActivePartner->rot, &d, &duel01_ActivePartner->rot, 7));
    }
    HuPrcChildWait();
    MBDModelKill(duel01_ActivePartner);
    MBDPartnerSet(playerIndex, result, choice);
    MBDPartnerModelChange(playerIndex, choice);
    MBDPartnerMotionSet(playerIndex, 0, -1, 2);
    MBDPartnerMotionSet(playerIndex, 1, -1, 2);
    MBDPartnerPosSet(playerIndex);
    MBDStatusPartnerFrontSet(playerIndex);
    MBDStatusPartnerBackSet(playerIndex);
    if (player->stats.partners.frontID == player->stats.partners.backID) {
        switch (player->stats.partners.frontID) {
            case 5:
            case 9:
                MBDDlgWinInsertCreate(0x16, 0x1F09, mbdPartnerNameMesTbl[player->stats.partners.frontID], 0, 0, 0, 0);
                MBDDlgWinPromptWait();
                MBDDlgWinPromptWait();
                MBDDlgWinPromptWait();
                MBDDlgWinClose();
                MBDDlgWinKill();
                player->stats.partners.frontCost--;
                player->stats.partners.backCost--;
                HuAudFXPlay(0x205);
                MBDStatusPartGrow(playerIndex, 1);
                MBDStatusPartShrink(playerIndex, 1);
                break;
            default:
                MBDDlgWinInsertCreate(0x16, 0x1F08, mbdPartnerNameMesTbl[player->stats.partners.frontID], 0, 0, 0, 0);
                MBDDlgWinPromptWait();
                MBDDlgWinClose();
                MBDDlgWinKill();
                player->stats.partners.frontPower++;
                player->stats.partners.backPower++;
                HuAudFXPlay(0x205);
                MBDStatusPartGrow(playerIndex, 0);
                MBDStatusPartShrink(playerIndex, 0);
                break;
        }
        if (playerIndex == 0) {
            GWBoardFlagSet(0x12);
        } else {
            GWBoardFlagSet(0x13);
        }
    }
    MBDPartnerPairMesExec();
    MBDDlgWinExec(0x16, 0x1F06);
    MBDHostBobStop();
    MBDHostRaiseExec(0);
    MBDHostKill();
    MBDDiceNumberDraw(playerIndex);
    HuPrcChildLink(HuPrcCurrentGet(), MBDCameraZoomMotStart(1.7f));
    HuPrcChildWait();
}

// Run the first player's start space visit, unless they are walking backward from a Reverse space
// (bit 4 of rev: the Reverse space sets rev to 7).
void duel01_StartPassCheck0(void) {
    GW_PLAYER *player;

    player = MBDGetPlayerStruct(CUR_PLAYER);
    if (MBDGetCurrentPlayerIndex() == 0 && !(player->rev & 4)) {
        MBDPlayerMotionSet(-1, -1, 2);
        duel01_LandEventExec(0);
    }
}

// Run the second player's start space visit, unless they are walking backward from a Reverse space
// (bit 4 of rev: the Reverse space sets rev to 7).
void duel01_StartPassCheck1(void) {
    GW_PLAYER *player;

    player = MBDGetPlayerStruct(CUR_PLAYER);
    if ((MBDGetCurrentPlayerIndex() == 1) && !(player->rev & 4)) {
        MBDPlayerMotionSet(-1, -1, 2);
        duel01_LandEventExec(1);
    }
}

const DuelSprPos3 duel01_RouletteSprPos = { { { 160, -80 }, { 160, -160 }, { 160, -80 } } };

const DuelFile6 duel01_RouletteSprFiles = { { 0x13011C, 0x13011F, 0x13011E, 0x13011D, 0x130120, 0x13011E } };

const DuelSfx12 duel01_RouletteSfxTbl = { { 602, 603, 664, 598, 599, 605, 675, 676, 674, 487, 677, 672 } };

const DuelVecTbl4 duel01_PartnerOfsTbl = { { { 4.0f, 4.0f, -4.0f }, { -4.0f, -2.0f, -4.0f }, { 4.0f, 0.0f, 4.0f }, { -4.0f, 2.0f, 4.0f } } };

const DuelSelB duel01_RouletteSelTbl = { { 1, 2, 4, 8 } };

const DuelSelH duel01_RouletteSelSprTbl = { { 0, 0, 0, 0 } };

const DuelVec3 duel01_RouletteOfs = { { { 0.0f, 0.5f, 0.0f }, { -0.5f, 0.5f, 0.0f }, { 0.5f, 0.5f, 0.0f } } };

const char duel01_MesStrA[] = {
    130, 200, 130, 201, 130, 240, 130, 194, 130, 175, 130, 220, 130, 183, 130, 169, 129, 72, 130, 80, 130,
    111, 130, 220, 130, 166, 141, 115, 129, 64, 129, 131, 131, 109, 131, 82, 131, 109, 131, 82, 129, 132,
    129, 64, 129, 64, 129, 131, 131, 78, 131, 138, 131, 122, 129, 74, 129, 91, 129, 132, 141, 115, 129,
    64, 129, 131, 131, 76, 131, 109, 131, 113, 131, 73, 129, 132, 129, 64, 129, 64, 129, 131, 131, 122,
    129, 74, 131, 128, 130, 214, 130, 162, 129, 132, 141, 115, 129, 64, 129, 131, 131, 101, 131, 140, 131,
    84, 129, 64, 129, 132, 129, 64, 129, 64, 129, 131, 131, 110, 129, 74, 131, 98, 131, 94, 131, 147, 129,
    132, 141, 115, 129, 64, 129, 131, 131, 128, 129, 91, 131, 96, 131, 135, 129, 132, 129, 64, 129, 64,
    129, 131, 131, 116, 131, 137, 131, 143, 129, 91, 129, 132, 141, 115, 129, 64, 129, 131, 131, 143, 131,
    147, 131, 143, 131, 147, 129, 132, 129, 64, 129, 64, 129, 131, 131, 103, 129, 74, 131, 98, 131, 88,
    131, 147, 129, 132, 141, 115, 129, 64, 129, 131, 131, 88, 131, 109, 129, 91, 131, 125, 129, 132, 129,
    64, 129, 64, 129, 131, 131, 126, 131, 106, 131, 78, 131, 110, 129, 132, 141, 115, 0, 0, 0, 0,
};

const char duel01_MesStrB[] = {
    130, 200, 130, 201, 130, 240, 130, 194, 130, 175, 130, 220, 130, 183, 130, 169, 129, 72, 130, 80, 130,
    111, 130, 164, 130, 181, 130, 235, 141, 115, 129, 64, 129, 131, 131, 109, 131, 82, 131, 109, 131, 82,
    129, 132, 129, 64, 129, 64, 129, 131, 131, 78, 131, 138, 131, 122, 129, 74, 129, 91, 129, 132, 141,
    115, 129, 64, 129, 131, 131, 76, 131, 109, 131, 113, 131, 73, 129, 132, 129, 64, 129, 64, 129, 131,
    131, 122, 129, 74, 131, 128, 130, 214, 130, 162, 129, 132, 141, 115, 129, 64, 129, 131, 131, 101, 131,
    140, 131, 84, 129, 64, 129, 132, 129, 64, 129, 64, 129, 131, 131, 110, 129, 74, 131, 98, 131, 94, 131,
    147, 129, 132, 141, 115, 129, 64, 129, 131, 131, 128, 129, 91, 131, 96, 131, 135, 129, 132, 129, 64,
    129, 64, 129, 131, 131, 116, 131, 137, 131, 143, 129, 91, 129, 132, 141, 115, 129, 64, 129, 131, 131,
    143, 131, 147, 131, 143, 131, 147, 129, 132, 129, 64, 129, 64, 129, 131, 131, 103, 129, 74, 131, 98,
    131, 88, 131, 147, 129, 132, 141, 115, 129, 64, 129, 131, 131, 88, 131, 109, 129, 91, 131, 125, 129,
    132, 129, 64, 129, 64, 129, 131, 131, 126, 131, 106, 131, 78, 131, 110, 129, 132, 141, 115, 0, 0,
};

const char duel01_MesStrC[] = {
    130, 200, 130, 201, 130, 240, 130, 194, 130, 175, 130, 220, 130, 183, 130, 169, 129, 72, 130, 81, 130,
    111, 130, 220, 130, 166, 141, 115, 129, 64, 129, 131, 131, 109, 131, 82, 131, 109, 131, 82, 129, 132,
    129, 64, 129, 64, 129, 131, 131, 78, 131, 138, 131, 122, 129, 74, 129, 91, 129, 132, 141, 115, 129,
    64, 129, 131, 131, 76, 131, 109, 131, 113, 131, 73, 129, 132, 129, 64, 129, 64, 129, 131, 131, 122,
    129, 74, 131, 128, 130, 214, 130, 162, 129, 132, 141, 115, 129, 64, 129, 131, 131, 101, 131, 140, 131,
    84, 129, 64, 129, 132, 129, 64, 129, 64, 129, 131, 131, 110, 129, 74, 131, 98, 131, 94, 131, 147, 129,
    132, 141, 115, 129, 64, 129, 131, 131, 128, 129, 91, 131, 96, 131, 135, 129, 132, 129, 64, 129, 64,
    129, 131, 131, 116, 131, 137, 131, 143, 129, 91, 129, 132, 141, 115, 129, 64, 129, 131, 131, 143, 131,
    147, 131, 143, 131, 147, 129, 132, 129, 64, 129, 64, 129, 131, 131, 103, 129, 74, 131, 98, 131, 88,
    131, 147, 129, 132, 141, 115, 129, 64, 129, 131, 131, 88, 131, 109, 129, 91, 131, 125, 129, 132, 129,
    64, 129, 64, 129, 131, 131, 126, 131, 106, 131, 78, 131, 110, 129, 132, 141, 115, 0, 0, 0, 0,
};

const char duel01_MesStrD[] = {
    130, 200, 130, 201, 130, 240, 130, 194, 130, 175, 130, 220, 130, 183, 130, 169, 129, 72, 130, 81, 130,
    111, 130, 164, 130, 181, 130, 235, 141, 115, 129, 64, 129, 131, 131, 109, 131, 82, 131, 109, 131, 82,
    129, 132, 129, 64, 129, 64, 129, 131, 131, 78, 131, 138, 131, 122, 129, 74, 129, 91, 129, 132, 141,
    115, 129, 64, 129, 131, 131, 76, 131, 109, 131, 113, 131, 73, 129, 132, 129, 64, 129, 64, 129, 131,
    131, 122, 129, 74, 131, 128, 130, 214, 130, 162, 129, 132, 141, 115, 129, 64, 129, 131, 131, 101, 131,
    140, 131, 84, 129, 64, 129, 132, 129, 64, 129, 64, 129, 131, 131, 110, 129, 74, 131, 98, 131, 94, 131,
    147, 129, 132, 141, 115, 129, 64, 129, 131, 131, 128, 129, 91, 131, 96, 131, 135, 129, 132, 129, 64,
    129, 64, 129, 131, 131, 116, 131, 137, 131, 143, 129, 91, 129, 132, 141, 115, 129, 64, 129, 131, 131,
    143, 131, 147, 131, 143, 131, 147, 129, 132, 129, 64, 129, 64, 129, 131, 131, 103, 129, 74, 131, 98,
    131, 88, 131, 147, 129, 132, 141, 115, 129, 64, 129, 131, 131, 88, 131, 109, 129, 91, 131, 125, 129,
    132, 129, 64, 129, 64, 129, 131, 131, 126, 131, 106, 131, 78, 131, 110, 129, 132, 141, 115, 0, 0,
};

#define DUEL01_SELECT(win, msg, out, last)                                                       \
    win = HuWinPortraitCreate(-1, 0x50, 0x50, 0xA0, 0x69, 0);                                     \
    HuWinAttrChange(win, 0x40, 0x40);                                                         \
    HuWinPortraitOpen(win);                                                                     \
    HuWinStrConvert(buf, (s32)msg);                                                           \
    HuWinMesSet(win, (s32)buf, -1, -1);                                                   \
    while (HuWinStatGet(win) != 0) {                                                       \
        HuPrcVSleep();                                                                           \
    }                                                                                            \
    if (MBDPlayerComCheck(cur) == 0) {                                                       \
        HuWinPadMaskSet(win, tbl.v[GwPlayer[cur].pad]);                                       \
        sel.v[GwPlayer[cur].pad] = -1;                                                           \
        HuWinComKeyGet(sel.v[0], sel.v[1], sel.v[2], sel.v[3]);                              \
    } else {                                                                                     \
        if (GwPlayer[cur].chr == 5) {                                                            \
            sel.v[GwPlayer[cur].pad] = 0x400;                                                    \
            HuWinComKeyWait(sel.v[0], sel.v[1], sel.v[2], sel.v[3], MBDMesSpeedGet()); \
        }                                                                                        \
        sel.v[GwPlayer[cur].pad] = -0x8000;                                                      \
        HuWinComKeyWait(sel.v[0], sel.v[1], sel.v[2], sel.v[3], MBDMesSpeedGet());     \
        HuWinAttrChange(win, 2, 2);                                                           \
    }                                                                                            \
    out = (s16)HuWinChoiceWait(win, 0, last);                                                 \
    HuWinPortraitClose(win, 0);                                                                  \
    HuWinKill(win)

// Start of a turn: on turn 1 choose both players' partners, let a Snifit partner give a few coins
// at random, and pay the partners' wages. A player who can't pay loses the partners.
void duel01_TurnStartPartnerCheck(void) {
    char buf[0x200];
    DuelSelB tbl;
    DuelSelH sel;
    Vec rot;
    Vec saveRot;
    Vec camPos;
    char num[8];
    Vec fxPos;
    Vec coinPos;
    DuelVec3 ofs;
    s32 cur;
    GW_PLAYER *player;
    Object *partner;
    Object *coin;
    Object *obj;
    s16 win;
    s32 front;
    s32 back;
    s32 count;
    s32 i;
    s32 j;
    s32 m;
    s32 n;
    f32 scale;
    s16 have;

    cur = GwSystem.current_player_index;
    player = MBDGetPlayerStruct(cur);
    tbl = duel01_RouletteSelTbl;
    sel = duel01_RouletteSelSprTbl;
    if (cur == 0 && GwSystem.current_turn == 1 && player->stats.partners.frontID == -1 && player->stats.partners.backID == -1) {
        DUEL01_SELECT(win, duel01_MesStrA, front, 1);
        DUEL01_SELECT(win, duel01_MesStrB, back, 1);
        MBDPartnerSet(cur, front, 0);
        MBDPartnerSet(cur, back, 1);
        MBDPartnerModelInit(cur);
        MBDPartnerPosSet(cur);
        MBDStatusPartnerFrontSet(cur);
        MBDStatusPartnerBackSet(cur);
        if (ContBtn[0] & 0x1000) {
            Duel_PowerUpPartners(cur);
        }
        DUEL01_SELECT(win, duel01_MesStrC, front, 0);
        DUEL01_SELECT(win, duel01_MesStrD, back, 0);
        MBDPartnerSet(1, front, 0);
        MBDPartnerSet(1, back, 1);
        MBDPartnerModelInit(1);
        MBDPartnerPosSet(1);
        MBDStatusPartnerFrontSet(1);
        MBDStatusPartnerBackSet(1);
        if (ContBtn[0] & 0x1000) {
            Duel_PowerUpPartners(1);
        }
    }
    if ((player->stats.partners.frontID == 6 || player->stats.partners.backID == 6) && MBDRand(100.0f) < 34) {
        count = MBDRand(3.0f) + 2;
        MBDPartnerMotionLoad(6);
        if (player->stats.partners.backID == 6) {
            partner = MBDGetPlayerPartnerRef(cur, 1);
        } else {
            partner = MBDGetPlayerPartnerRef(cur, 0);
        }
        HuPrcChildLink(HuPrcCurrentGet(), MBDCameraZoomMotStart(2.0f));
        HuPrcChildWait();
        HuVecCopy3F(&camPos, &player->player_obj->coords);
        MBDCameraFocusModeSet(4);
        MBDCameraFocusVecSet(&camPos);
        HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&camPos, (s32)&partner->coords, &camPos, 2.0f));
        HuPrcChildWait();
        MBDVecDirGet((s32)&partner->coords, (s32)&player->player_obj->coords, (unkStruct01 *)&rot);
        HuVecCopy3F(&saveRot, &partner->rot);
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
                HuVecCopy3F(&fxPos, &partner->coords);
                fxPos.y += 12.0f;
                MBDModelAnimCreate(0x4E, &fxPos, NULL, 1.0f);
                HuPrcSleep(1);
            }
            if (coin != NULL) {
                MBDCoinTakeCreate(cur, 1);
                MBDModelKill(coin);
                HuVecCopy3F(&fxPos, &partner->coords);
                fxPos.y += 12.0f;
                MBDModelAnimCreate(0x4E, &fxPos, NULL, 1.0f);
            }
            coin = MBDModelCreate(0x1C, NULL);
            coin->velocity.x = 13.0f;
            HuVecCopy3F(&coin->coords, &partner->coords);
            HuVecCopyXYZ(&coin->scale, 0.0f, 0.0f, 0.0f);
            MBDObjJumpStart(coin, 2.0f, -0.2f);
            ((Process * (*)(Vec *, Vec *, Vec *, s32)) MBDPlayerPosMoveCreate)(&coin->coords, &player->player_obj->coords, &coin->coords, 10);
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
        MBDCoinTakeCreate(cur, 1);
        MBDModelKill(coin);
        MBDMotionSet(partner, -1, 2);
        for (i = 30; i >= 0; i -= 10) {
            HuMtxRotXF(HmfModelData[partner->omObj1->model[0]].mtx, -i);
            partner->velocity.x -= 2.0f;
            HuPrcVSleep();
        }
        partner->velocity.x = 0.0f;
        MBDVecTurnCreate(&partner->rot, &saveRot, &partner->rot, 4);
        HuPrcSleep(4);
        MBDPartnerMotionKillAll();
        sprintf(num, "%d", count);
        MBDWinInsertOpen(0x4F0C, num, 0, 0, 0, 0);
        MBDDlgWinTextWaitCur(cur);
        MBDDlgWinCloseCur();
        HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&camPos, (s32)&player->player_obj->coords, &camPos, 2.0f));
        HuPrcChildWait();
        MBDCameraFocusModeSet(1);
    }
    if (GwSystem.current_turn != 1) {
        count = MBDPartnerCostTotalGet(cur);
        have = GwPlayer[cur].coin;
        if (have < count) {
            MBDCoinChangeCreate(cur, -have);
            MBDCoinTakeCreate(cur, -have);
            HuPrcSleep(30);
            for (m = 0; m < 2; m++) {
                obj = MBDGetPlayerPartnerRef(cur, m);
                if (obj != NULL) {
                    HuVecCopy3F(&coinPos, &obj->coords);
                    coinPos.y += 2.0f;
                    ofs = duel01_RouletteOfs;
                    for (n = 0; n < 3; n++) {
                        HuPrcChildLink(HuPrcCurrentGet(), MBDModelAnimCreate(0x4E, &coinPos, &ofs.v[n], 3.0f));
                    }
                    MBDModelDispOff(obj);
                }
            }
            HuPrcVSleep();
            HuAudFXPlay(0x1CB);
            HuPrcChildWait();
            MBDPartnerClear(cur, 0);
            MBDPartnerClear(cur, 1);
            MBDPartnerModelKill(cur);
            MBDStatusPartnerFrontHide(cur);
            MBDStatusPartnerBackHide(cur);
            MBDDlgWinExecCenter(0x1E01);
            return;
        }
        if (count != 0) {
            MBDCoinChangeCreate(cur, -count);
            MBDCoinTakeCreate(cur, -count);
            HuPrcSleep(30);
        }
    }
}

// Passing the middle of the map: lower its counter by one. At 0 it opens, names a prize of 20, 30
// or 40 (by turn), moves the other player and starts a minigame.
void duel01_BankEventExec(void) {
    Vec pos;
    char buf[8];
    GW_PLAYER *player;
    SpaceData *space;
    BellMotion *mot;
    s32 i;
    f32 f;
    s16 model;
    GW_SYSTEM *sys = &GwSystem;

    player = MBDGetPlayerStruct(-1);
    space = MBDMasuGet(0x1D);
    MBDDiceNumberKill(sys->current_player_index);
    MBDPlayerMotionSet(-1, -1, 2);
    HuPrcChildLink(HuPrcCurrentGet(), MBDCameraZoomMotStart(2.0f));
    HuVecCopy3F(&pos, &player->player_obj->coords);
    MBDCameraFocusModeSet(4);
    MBDCameraFocusVecSet(&pos);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&pos, &space->coords, &pos, 4.0f));
    MBDMotionSet(duel01_BankMapModel, 2, 0);
    model = duel01_BankMapModel->omObj1->model[0];
    Hu3DMotionTrackOff(model, HmfModelData[model].motionNo, duel01_BankTexName, 0x4C, 0x46);
    Hu3DMotionTrackOff(duel01_BankMapModel->omObj1->model[0], duel01_BankMapModel->omObj1->motion[2], duel01_BankTexName, 0x4C, 0x46);
    i = 0;
    Hu3DModelObjGroupGet(duel01_BankMapModel->omObj1->model[0], duel01_BankTexName)->unk_14 = (GwSystem.bank_coins - 5) * 60;
    while (TRUE) {
        if (MBDMotionCheck(duel01_BankMapModel) & 1) {
            break;
        }
        i++;
        if (i == 8) {
            HuAudFXPlay(0x1C5);
        }
        HuPrcVSleep();
    }
    model = duel01_BankMapModel->omObj1->model[0];
    Hu3DMotionTrackOff(model, HmfModelData[model].motionNo, duel01_BankTexName, 0x4C, 0x46);
    mot = Hu3DModelObjGroupGet(duel01_BankMapModel->omObj1->model[0], duel01_BankTexName);
    mot->unk_14 = (GwSystem.bank_coins - 5) * 60;
    HuAudFXPlay(0x1C7);
    for (f = 0.0f; f >= -60.0f; f -= 4.0f) {
        mot->unk_14 = (GwSystem.bank_coins - 5) * 60 + f;
        HuPrcVSleep();
    }
    HuPrcChildWait();
    if (GwSystem.bank_coins != 0) {
        GwSystem.bank_coins--;
    }
    duel01_BankCoinUpdate();
    duel01_SpinSpeed = 12.0f;
    if (GwSystem.bank_coins != 0) {
        HuAudFXPlay(0x207);
        MBDMotionShiftSet(duel01_BankMapModel, 0, 0, 5, 2);
        Hu3DMotionTrackOff(duel01_BankMapModel->omObj1->model[0], duel01_BankMapModel->omObj1->motion[0], duel01_BankTexName, 0x4C, 0x46);
        Hu3DMotionSpeedSet(duel01_BankMapModel->omObj1->model[0], (5.0f - GwSystem.bank_coins) / 4.0f + 1.0f);
        HuPrcSleep(24);
        MBDMotionSet(duel01_BankMapModel, -1, 2);
    } else {
        HuAudFXPlay(0x1C6);
        MBDMotionShiftSet(duel01_BankMapModel, 1, 0, 5, 2);
        Hu3DMotionTrackOff(duel01_BankMapModel->omObj1->model[0], duel01_BankMapModel->omObj1->motion[1], duel01_BankTexName, 0x4C, 0x46);
        Hu3DMotionSpeedSet(duel01_BankMapModel->omObj1->model[0], 1.0f);
        duel01_BankCoinUpdate();
        MBDStatusFlipOut(-1);
        MBDHostGuideAppear(&pos);
        if (sys->current_turn < 11) {
            sprintf(buf, "20");
        } else if (sys->current_turn >= 20) {
            sprintf(buf, "40");
        } else {
            sprintf(buf, "30");
        }
        HuAudFXPlay(0x2A7);
        MBDDlgWinInsertCreate(0x15, 0x1F30, buf, 0, 0, 0, 0);
        MBDDlgWinPromptWait();
        MBDDlgWinClose();
        MBDDlgWinKill();
        duel01_OpponentWarpExec();
        mbdMgCallModel = duel01_BankMapModel;
        MBDCurPlayerTurnProc();
        HuPrcSleep(-1);
    }
    duel01_SpinSpeed = 3.0f;
    HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&pos, &player->player_obj->coords, &pos, 4.0f));
    MBDDiceNumberDraw(sys->current_player_index);
    HuPrcChildLink(HuPrcCurrentGet(), MBDCameraZoomMotStart(1.7f));
    HuPrcChildWait();
    MBDCameraFocusModeSet(1);
}

// Sets the player's star count back to 5.
void duel01_StarRestoreEventExec(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    void *window;

    MBDHostCreate(&player->player_obj->coords);
    MBDHostLowerQuiet(1);
    MBDHostBobStart();
    HuAudFXPlay(0x1FF);
    window = MBDPlayerVibrateObjCreate(-1, 3, 5);
    MBDHostLightAnim(3);
    MBDPlayerVibrateObjKill(window);
    MBDHostBobStop();
    MBDHostRaiseExec(2);
    MBDHostKill();
    MBDPlayerMotionSetCur(-1, 6, 0);
    CharFXPlayPlayer(0x2BD, GwSystem.current_player_index);
    MBDModelMotionWait(player->player_obj);
    MBDPlayerMotionSetCur(-1, -1, 2);
    GwPlayer[GwSystem.current_player_index].star = 5;
}

// Swap the places of the two players, then put their partners back beside them.
void duel01_PlayerSwapExec(void) {
    MBDItemWarpBlockSwapInit();
    MBDPlayerTurnSwapOther();
    MBDItemWarpBlockSwapCreate();
    MBDPartnerPosSet(0);
    MBDPartnerPosSet(1);
}

// The player loses up to 10 coins.
void duel01_CoinLossEventExec(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 coins = GwPlayer[system->current_player_index].coin;

    if (coins > 10) {
        coins = 10;
    }
    coins = -coins;
    MBDCoinChangeCreate(system->current_player_index, coins);
    MBDCoinTakeCreate(system->current_player_index, coins);
    HuPrcSleep(30);
}

// Space event: the player gets 10 coins.
void duel01_CoinGain10EventExec(void) {
    GW_SYSTEM *sys = &GwSystem;

    MBDCoinChangeCreate(sys->current_player_index, 10);
    MBDCoinTakeCreate(sys->current_player_index, 10);
    HuPrcSleep(30);
}

// Warp the player back to their own start space and run the visit there.
void duel01_WarpEventExec(void) {
    s8 link;
    s8 idx;
    s8 nextLink = -1;
    s8 nextIdx = -1;

    if ((s16)MBDGetCurrentPlayerIndex() == 0) {
        MBDMasuLinkFind(0x1c, &link, &idx);
    } else {
        MBDMasuLinkFind(0x1b, &link, &idx);
    }
    duel01_EventStub(&nextLink, &nextIdx);
    MBDWarpOutCreate(link, idx, nextLink, nextIdx);
    MBDPartnerPosSet(GwSystem.current_player_index);
    duel01_LandEventExec(MBDGetCurrentPlayerIndex());
}

void MBDMasuItemOwnerChange(s32, s16);
void MBDDlgWinClose(void);
void MBDDlgWinKill(void);
extern s32 mbdCharNameMesTbl[];

// Host event: every space the other player owns goes to the current player.
void duel01_HostSpaceTakeExec(void) {
    GW_PLAYER *player;
    Object *model;
    void *vib[2];
    f32 scale;
    f32 angle;
    s32 cur;
    s32 other;

    cur = (s16)MBDGetCurrentPlayerIndex();
    other = (cur + 1) & 1;
    player = MBDGetPlayerStruct(-1);
    MBDHostCreate(&player->player_obj->coords);
    MBDHostLowerQuiet(1);
    MBDHostBobStart();
    HuPrcSleep(10);
    HuAudFXPlay(0x1F6);
    MBDHostLightAnim(1);
    HuPrcSleep(15);

    model = MBDModelCreate(0x21, NULL);
    Hu3DModelAttrChange(model->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(model->omObj1->model[0], 0);
    HuVecCopy3F(&model->coords, &player->player_obj->coords);
    model->coords.y += 30.0f;
    HuAudFXPlay(0x1F9);
    vib[0] = MBDPlayerVibrateObjCreate(0, 3, 5);
    vib[1] = MBDPlayerVibrateObjCreate(1, 3, 5);

    angle = 0.0f;
    for (scale = 1.0f; scale < 20.0f; scale = (f32)((f64)scale + 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBDMasuItemOwnerChange(other, cur);
    MBDMasuItemTypeApply();
    MBDMasuTypeListInit();

    for (; scale >= 1.0f; scale = (f32)((f64)scale - 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBDPlayerVibrateObjKill(vib[0]);
    MBDPlayerVibrateObjKill(vib[1]);
    MBDModelKill(model);
    HuPrcSleep(15);
    HuAudFXPlay(0x159);
    MBDDlgWinInsertCreate(0x16, 0x1F2B, mbdCharNameMesTbl[GwPlayer[GwSystem.current_player_index ^ 1].chr], 0, 0, 0, 0);
    MBDDlgWinClose();
    MBDDlgWinKill();
    MBDHostBobStop();
    MBDHostRaiseExec(2);
    MBDHostKill();
    MBDPlayerMotionSetCur(-1, 6, 0);
    CharFXPlayPlayer(0x2BD, GwSystem.current_player_index);
    MBDModelMotionWait(player->player_obj);
    MBDPlayerMotionSetCur(-1, -1, 2);
}

// Host event: power up the current player's partners.
void duel01_HostPowerUpExec(void) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    void *window;
    Object *partners[2];

    MBDHostCreate(&player->player_obj->coords);
    MBDHostLowerQuiet(1);
    MBDHostBobStart();
    HuAudFXPlay(0x1F6);
    window = MBDPlayerVibrateObjCreate(-1, 0, 5);
    MBDHostLightAnim(0);
    MBDPlayerVibrateObjKill(window);
    MBDHostBobStop();
    HuPrcChildLink(HuPrcCurrentGet(), MBDHostRaiseCreate(2));
    partners[0] = NULL;
    partners[1] = NULL;
    if (player->stats.partners.frontID != -1) {
        partners[0] = MBDModelCreate(0x38, 0);
        MBDModelTempAllocFree(partners[0]);
        HuVecCopy3F(&partners[0]->coords, &MBDGetPlayerPartnerRef(system->current_player_index, 0)->coords);
        Hu3DMotionAttrChange(partners[0]->omObj1->model[0], 2, 0);
    }
    if (player->stats.partners.backID != -1) {
        partners[1] = MBDModelCreate(0x38, 0);
        MBDModelTempAllocFree(partners[1]);
        HuVecCopy3F(&partners[1]->coords, &MBDGetPlayerPartnerRef(system->current_player_index, 1)->coords);
        Hu3DMotionAttrChange(partners[1]->omObj1->model[0], 2, 0);
    }
    HuAudFXPlay(0x1FA);
    if (partners[0] != NULL) {
        MBDModelMotionWait(partners[0]);
        MBDModelKill(partners[0]);
    }
    if (partners[1] != NULL) {
        MBDModelMotionWait(partners[1]);
        MBDModelKill(partners[1]);
    }
    Duel_PowerUpPartners(system->current_player_index);
    HuPrcChildLink(HuPrcCurrentGet(), MBDSideBannerCreate(0));
    HuPrcChildWait();
    MBDHostKill();
}

// Host event: undo the power-up of the current player's partners.
void duel01_HostPowerDownExec(void) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    void *window;
    Object *partners[2];

    MBDHostCreate(&player->player_obj->coords);
    MBDHostLowerQuiet(1);
    MBDHostBobStart();
    HuAudFXPlay(0x1FB);
    window = MBDPlayerVibrateObjCreate(-1, 0, 5);
    MBDHostLightAnim(4);
    MBDPlayerVibrateObjKill(window);
    MBDHostBobStop();
    HuPrcChildLink(HuPrcCurrentGet(), MBDHostRaiseCreate(2));
    partners[0] = NULL;
    partners[1] = NULL;
    if (player->stats.partners.frontID != -1) {
        partners[0] = MBDModelCreate(0x3A, 0);
        MBDModelTempAllocFree(partners[0]);
        HuVecCopy3F(&partners[0]->coords, &MBDGetPlayerPartnerRef(system->current_player_index, 0)->coords);
        Hu3DMotionAttrChange(partners[0]->omObj1->model[0], 2, 0);
    }
    if (player->stats.partners.backID != -1) {
        partners[1] = MBDModelCreate(0x3A, 0);
        MBDModelTempAllocFree(partners[1]);
        HuVecCopy3F(&partners[1]->coords, &MBDGetPlayerPartnerRef(system->current_player_index, 1)->coords);
        Hu3DMotionAttrChange(partners[1]->omObj1->model[0], 2, 0);
    }
    if (partners[0] != NULL) {
        MBDModelMotionWait(partners[0]);
        MBDModelKill(partners[0]);
    }
    if (partners[1] != NULL) {
        MBDModelMotionWait(partners[1]);
        MBDModelKill(partners[1]);
    }
    Duel_PowerDownPartners(system->current_player_index);
    HuAudFXPlay(0x1FC);
    HuPrcChildLink(HuPrcCurrentGet(), MBDSideBannerCreate(1));
    HuPrcChildWait();
    MBDHostKill();
}

// Host event: swap the current player's front and back partners.
void duel01_HostPartnerSwapExec(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 index = MBDGetCurrentPlayerIndex();
    Object *obj;
    void *window;
    f32 ang;

    MBDPtclRiseCreate(&player->player_obj->coords);
    MBDHostCreate(&player->player_obj->coords);
    MBDHostLowerQuiet(1);
    MBDHostBobStart();
    HuAudFXPlay(0x1F6);
    MBDHostLightAnim(1);
    HuAudFXPlay(0x1FD);
    MBDPtclRiseStart();
    window = MBDPlayerVibrateObjCreate(-1, 1, 5);
    for (ang = 0.0f; ang < 120.0f; ang += 5.0f) {
        if (player->stats.prize.gamblePrize != -1) {
            obj = MBDGetPlayerPartnerRef(index, 0);
            obj->velocity.x = ang;
            MODEL_ROTY(obj, ang * 10.0f);
        }
        if (player->stats.prize.duelNo != -1) {
            obj = MBDGetPlayerPartnerRef(index, 1);
            obj->velocity.x = ang;
            MODEL_ROTY(obj, ang * 10.0f);
        }
        HuPrcVSleep();
    }
    Duel_SwapPartnerPositions(index);
    MBDPtclRiseStop();
    for (ang = 120.0f; ang > 0.0f; ang -= 5.0f) {
        if (player->stats.prize.gamblePrize != -1) {
            obj = MBDGetPlayerPartnerRef(index, 0);
            obj->velocity.x = ang;
            MODEL_ROTY(obj, ang * 10.0f);
        }
        if (player->stats.prize.duelNo != -1) {
            obj = MBDGetPlayerPartnerRef(index, 1);
            obj->velocity.x = ang;
            MODEL_ROTY(obj, ang * 10.0f);
        }
        HuPrcVSleep();
    }
    MBDPlayerVibrateObjKill(window);
    if (player->stats.prize.gamblePrize != -1) {
        obj = MBDGetPlayerPartnerRef(index, 0);
        obj->velocity.x = 0.0f;
        MODEL_ROTY(obj, ang * 10.0f);
    }
    if (player->stats.prize.duelNo != -1) {
        obj = MBDGetPlayerPartnerRef(index, 1);
        obj->velocity.x = 0.0f;
        MODEL_ROTY(obj, ang * 10.0f);
    }
    MBDPtclRiseKill();
    HuAudFXPlay(0x159);
    MBDDlgWinExec(0x16, 0x1F2C);
    MBDHostBobStop();
    MBDHostRaiseExec(1);
    MBDHostKill();
}

void MBDMasuItemReset(void);

// Host event: take every owned space away from both players.
void duel01_HostSpaceClearExec(void) {
    GW_PLAYER *player;
    Object *model;
    void *vib[2];
    f32 scale;
    f32 angle;

    player = MBDGetPlayerStruct(-1);
    MBDHostCreate(&player->player_obj->coords);
    MBDHostLowerQuiet(1);
    MBDHostBobStart();
    HuPrcSleep(10);
    HuAudFXPlay(0x1FB);
    MBDHostLightAnim(4);
    HuPrcSleep(15);

    model = MBDModelCreate(0x22, NULL);
    Hu3DModelAttrChange(model->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(model->omObj1->model[0], 0);
    HuVecCopy3F(&model->coords, &player->player_obj->coords);
    model->coords.y += 30.0f;
    HuAudFXPlay(0x1FE);
    vib[0] = MBDPlayerVibrateObjCreate(0, 2, 5);
    vib[1] = MBDPlayerVibrateObjCreate(1, 2, 5);

    angle = 0.0f;
    for (scale = 1.0f; scale < 20.0f; scale = (f32)((f64)scale + 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBDMasuItemReset();
    MBDMasuTypeListInit();

    for (; scale >= 1.0f; scale = (f32)((f64)scale - 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBDPlayerVibrateObjKill(vib[0]);
    MBDPlayerVibrateObjKill(vib[1]);
    MBDModelKill(model);
    HuPrcSleep(15);
    HuAudFXPlay(0x159);
    MBDDlgWinExec(0x16, 0x1F2D);
    MBDHostBobStop();
    MBDHostRaiseExec(2);
    MBDHostKill();
    CharFXPlay(0x286, GwPlayer[GwSystem.current_player_index].chr);
    MBDPlayerMotionSetCur(-1, 5, 0);
    MBDModelMotionWait(player->player_obj);
}

// Space event: the player gets 20 coins.
void duel01_CoinGain20EventExec(void) {
    GW_SYSTEM *sys = &GwSystem;

    MBDCoinChangeCreate(sys->current_player_index, 20);
    MBDCoinTakeCreate(sys->current_player_index, 20);
    HuPrcSleep(30);
}

// Show the panel for the space roulette.
void duel01_RoulettePanelShow(void) {
    DuelItemWindow *window;
    void *data;
    s32 angle;
    s32 offset;
    s32 i;

    mbItemBtnF = 0;
    MBDStatusFlipOut(-1);
    HuAudFXPlay(0x204);
    window = MBDSprSetCreate(2, 2);
    data = DataRead(0x130103);
    window->sprites[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(window->group, 0, window->sprites[0], 0);
    HuSprPriSet(window->group, 0, 1);
    HuSprAttrSet(window->group, 0, 0x1000);
    HuSprPosSet(window->group, 0, 160, -32);
    HuSprScissorSet(window->group, 0, 16, 12, 304, 228);
    data = DataRead(0x130104);
    window->sprites[1] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(window->group, 1, window->sprites[1], 0);
    HuSprPriSet(window->group, 1, 2);
    HuSprAttrSet(window->group, 1, 0x1000);
    HuSprPosSet(window->group, 1, 0, 0);
    HuSprScissorSet(window->group, 0, 16, 12, 304, 228);
    HuSprColorSet(window->group, 1, 0xFB, 0xCB, 0);
    angle = 90;
    do {
        HuSprPosSet(window->group, 0, 160, sindf(angle) * -152.0f + 120.0f);
        angle += 10;
        HuPrcVSleep();
    } while (angle < 180);
    angle = 0;
    do {
        HuSprPosSet(window->group, 0, 160, sindf(angle) * -60.0f + 120.0f);
        angle += 15;
        HuPrcVSleep();
    } while (angle < 180);
    angle = 0;
    do {
        HuSprPosSet(window->group, 0, 160, sindf(angle) * -30.0f + 120.0f);
        angle += 20;
        HuPrcVSleep();
    } while (angle < 180);
    HuSprPosSet(window->group, 0, 160, 120);
    offset = 0;
    for (i = 0; i < 9; i++) {
        offset += i * 2;
        HuSprPosSet(window->group, 0, 160, 120 - offset);
        HuPrcVSleep();
    }
    HuPrcChildLink(HuPrcCurrentGet(), MBDShopListViewCreate());
    HuPrcChildWait();
    MBDSprSetKill(window);
    MBDStatusFlipIn(-1);
    duel01_MinigameExecTbl[GwSystem.minigame_index]();
    mbItemBtnF = 1;
    omDelPrcObj(NULL);
}

// Computer player: decide at a junction from where the opponent stands and what both players'
// partners can do.
s32 duel01_CpuBranchCheck0(void) {
    s32 playerNo = (s16)MBDGetCurrentPlayerIndex();
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *opponent = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;
    DuelSpaces spaces = duel01_DuelSpaceList0;
    s32 turns;
    s32 turnsNow;
    s32 hp;

    switch (opponent->clink) {
        case 0:
            if (opponent->cidx == walk - 6) {
                DUEL_INSTANT_KO(player, opponent, 1)
                if (player->stats.partners.frontID == 10) {
                    if (opponent->stats.partners.frontHp + opponent->star <= player->stats.partners.frontPower) {
                        return 1;
                    }
                } else {
                    if (opponent->stats.partners.backHp + opponent->star <= player->stats.partners.frontPower) {
                        return 1;
                    }
                }
                if (opponent->stats.partners.backID == 4 && player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                    return 0;
                }
                if (DUEL_UPKEEP() == 0) {
                    turns = 100;
                } else {
                    turns = (DUEL_COIN() - 5) / DUEL_UPKEEP();
                }
                if (turns >= 4 && player->stats.partners.frontPower != 0) {
                    return 1;
                }
                return 0;
            }
            if (opponent->cidx < walk - 6) {
                hp = player->star;
                DUEL_INSTANT_KO(player, opponent, 1)
                if (player->stats.partners.frontID == 10) {
                    if (opponent->stats.partners.frontHp + opponent->star <= player->stats.partners.frontPower) {
                        return 1;
                    }
                } else {
                    if (opponent->stats.partners.backHp + opponent->star <= player->stats.partners.frontPower) {
                        return 1;
                    }
                }
                if (opponent->stats.partners.backID == 4) {
                    if (player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                        return 0;
                    }
                    if (player->stats.partners.frontPower > player->stats.partners.frontHp) {
                        hp -= player->stats.partners.frontPower - player->stats.partners.frontHp;
                    }
                }
                if (walk == 10) {
                    if (player->stats.partners.backPower >= opponent->stats.partners.frontHp + opponent->star) {
                        return 1;
                    }
                    if (opponent->stats.partners.frontID == 4 && player->stats.partners.backPower >= hp + player->stats.partners.backHp) {
                        return 0;
                    }
                    return 1;
                }
                if (GwSystem.current_turn != GwSystem.total_turns || playerNo == 0) {
                    DUEL_INSTANT_KO(opponent, player, 0)
                    if (opponent->stats.partners.frontID == 10) {
                        return player->stats.partners.frontHp + player->star > opponent->stats.partners.frontPower;
                    }
                }
                return 0;
            }
            if (walk == 6) {
                if (DUEL_UPKEEP() == 0) {
                    turns = 100;
                    turnsNow = 100;
                } else {
                    turns = DUEL_COIN() / DUEL_UPKEEP();
                    turnsNow = (DUEL_COIN() - 5) / DUEL_UPKEEP();
                }
                if (turns != 0 && (turnsNow > 0 || MBDRand(100.0f) < 50)) {
                    return 1;
                }
                return 0;
            }
            if (walk == 1) {
                if (opponent->cidx >= 6) {
                    if (player->stats.partners.backID == 8 && opponent->star < 2) {
                        return 0;
                    }
                    if (player->stats.partners.backID == 3 && opponent->star <= player->stats.partners.frontPoweredUp) {
                        return 0;
                    }
                    if (player->stats.partners.backID == 10) {
                        if (opponent->stats.partners.backHp + opponent->star <= player->stats.partners.backPower) {
                            return 0;
                        }
                    } else {
                        if (player->stats.partners.backPower > opponent->stats.partners.frontHp + opponent->star) {
                            return 0;
                        }
                    }
                    if (opponent->stats.partners.frontID == 4 && player->stats.partners.backPower >= player->star + player->stats.partners.backHp) {
                        return 1;
                    }
                    return 0;
                }
                if (opponent->stats.partners.frontPower == 0) {
                    return 0;
                }
                if (DUEL_UPKEEP() == 0) {
                    turns = 100;
                } else {
                    turns = (DUEL_COIN() - 5) / DUEL_UPKEEP();
                }
                return turns >= 4;
            }
            return 0;

        case 1:
            if (opponent->cidx == walk - 1) {
                if (player->stats.partners.frontID == 3) {
                    return 0;
                }
                if (opponent->stats.partners.backID == 4 && player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                    return player->stats.partners.frontPower < opponent->stats.partners.backHp + opponent->star;
                }
                return 0;
            }
            if (opponent->cidx < walk - 1) {
                hp = player->star;
                DUEL_INSTANT_KO(player, opponent, 0)
                if (player->stats.partners.frontID == 10) {
                    if (opponent->stats.partners.frontHp + opponent->star <= player->stats.partners.frontPower) {
                        break;
                    }
                } else {
                    if (opponent->stats.partners.backHp + opponent->star <= player->stats.partners.frontPower) {
                        break;
                    }
                }
                if (opponent->stats.partners.backID == 4) {
                    if (player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                        return 1;
                    }
                    if (player->stats.partners.frontPower > player->stats.partners.frontHp) {
                        hp -= player->stats.partners.frontPower - player->stats.partners.frontHp;
                    }
                }
                if (walk == 7) {
                    if (player->stats.partners.backPower >= opponent->stats.partners.frontHp + opponent->star) {
                        return 0;
                    }
                    if (opponent->stats.partners.frontID == 4 && player->stats.partners.backPower >= hp + player->stats.partners.backHp) {
                        return 1;
                    }
                    return 0;
                }
                if (GwSystem.current_turn != GwSystem.total_turns || playerNo == 0) {
                    DUEL_INSTANT_KO(opponent, player, 1)
                    if (opponent->stats.partners.frontID == 10) {
                        return player->stats.partners.frontHp + player->star <= opponent->stats.partners.frontPower;
                    }
                    if (opponent->stats.partners.frontPower > player->stats.partners.backHp + player->star) {
                        return 1;
                    }
                }
                return 0;
            }
            if (walk == 1) {
                return 0;
            }
            if (opponent->cidx >= 8) {
                if (opponent->stats.partners.frontPower == 0) {
                    return 0;
                }
                if (walk == 6) {
                    if (opponent->stats.partners.frontID == 4 && player->stats.partners.backPower >= player->stats.partners.backHp + player->star) {
                        return 0;
                    }
                    return 1;
                }
                return 0;
            }
            return 0;

        case 2:
            if ((opponent->rev & 1) || opponent->nlink == 0) {
                if (opponent->cidx > spaces.idx[walk]) {
                    return 0;
                }
                DUEL_INSTANT_KO(player, opponent, 1)
                if (player->stats.partners.frontID == 10) {
                    if (opponent->stats.partners.frontHp + opponent->star <= player->stats.partners.frontPower) {
                        return 1;
                    }
                } else {
                    if (player->stats.partners.frontPower >= opponent->star + opponent->stats.partners.backHp) {
                        return 1;
                    }
                }
                if (opponent->stats.partners.frontID == 4) {
                    if (player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                        return player->stats.partners.frontPower >= opponent->stats.partners.frontHp + opponent->star;
                    }
                    return 1;
                }
                if (player->stats.partners.frontPower != 0 || opponent->stats.partners.frontPower != 0 || player->stats.partners.frontID == 3) {
                    return 1;
                }
                return 0;
            }
            if (opponent->cidx > spaces.idx[walk]) {
                if (walk == 2 && player->stats.partners.frontPoweredUp != 2) {
                    if (DUEL_UPKEEP() == 0) {
                        turns = 100;
                    } else {
                        turns = (DUEL_COIN() - 5) / (DUEL_UPKEEP() * 2);
                    }
                } else {
                    if (DUEL_UPKEEP() == 0) {
                        turns = 100;
                    } else {
                        turns = (DUEL_COIN() - 5) / (DUEL_UPKEEP() * 2);
                    }
                }
                if (turns >= 4 && player->stats.partners.frontPower != 0) {
                    return 1;
                }
                return 0;
            }
            DUEL_INSTANT_KO(player, opponent, 1)
            if (player->stats.partners.frontID == 10) {
                if (opponent->stats.partners.frontHp + opponent->star <= player->stats.partners.frontPower) {
                    return 1;
                }
            } else {
                if (player->stats.partners.frontPower >= opponent->star + opponent->stats.partners.backHp) {
                    return 1;
                }
            }
            if (opponent->stats.partners.backID == 4) {
                return 0;
            }
            if (walk == 6) {
                return 1;
            }
            if (opponent->cidx == spaces.idx[walk]) {
                if (player->stats.partners.frontPower == 0 && walk == 1) {
                    return 0;
                }
                return 1;
            }
            DUEL_INSTANT_KO(opponent, player, 0)
            if (opponent->stats.partners.frontID == 10) {
                if (player->stats.partners.frontHp + player->star > opponent->stats.partners.frontPower) {
                    return 0;
                }
            } else {
                if (player->star + player->stats.partners.backHp > opponent->stats.partners.frontPower) {
                    return 0;
                }
            }
            return 0;
    }
    return 0;
}

// Computer player: decide at a junction from where the opponent stands and what both players'
// partners can do.
s32 duel01_CpuBranchCheck1(void) {
    s32 playerNo = (s16)MBDGetCurrentPlayerIndex();
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *opponent = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;
    DuelSpaces spaces = duel01_DuelSpaceList0;
    SpaceData *space;
    s32 turns;
    s32 turnsNow;
    s32 hp;

    switch (opponent->clink) {
        case 0:
            if (opponent->cidx == walk - 6) {
                if (opponent->stats.partners.backID == 4 && player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                    return 0;
                }
                return 1;
            }
            if (opponent->cidx < walk - 6) {
                hp = player->star;
                DUEL_INSTANT_KO(player, opponent, 1)
                if (player->stats.partners.frontID == 10) {
                    if (opponent->stats.partners.frontHp + opponent->star <= player->stats.partners.frontPower) {
                        break;
                    }
                } else {
                    if (opponent->stats.partners.backHp + opponent->star <= player->stats.partners.frontPower) {
                        break;
                    }
                }
                if (opponent->stats.partners.backID == 4) {
                    if (player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                        return 0;
                    }
                    if (player->stats.partners.frontPower > player->stats.partners.frontHp) {
                        hp -= player->stats.partners.frontPower - player->stats.partners.frontHp;
                    }
                }
                if (walk == 10) {
                    if (player->stats.partners.backPower >= opponent->stats.partners.frontHp + opponent->star) {
                        return 1;
                    }
                    if (opponent->stats.partners.frontID == 4 && player->stats.partners.backPower >= hp + player->stats.partners.backHp) {
                        return 0;
                    }
                    return 1;
                }
                if (GwSystem.current_turn != GwSystem.total_turns || playerNo == 0) {
                    DUEL_INSTANT_KO(opponent, player, 0)
                    if (opponent->stats.partners.frontID == 10) {
                        return player->stats.partners.frontHp + player->star > opponent->stats.partners.frontPower;
                    }
                    if (opponent->stats.partners.frontPower > player->stats.partners.backHp + player->star) {
                        return 0;
                    }
                }
                if (player->stats.partners.frontPower != 0 || player->stats.partners.backID == 4) {
                    return 1;
                }
                return 0;
            }
            if (walk == 1) {
                if (opponent->cidx >= 6) {
                    if (player->stats.partners.backID == 8 && opponent->star < 2) {
                        return 0;
                    }
                    if (player->stats.partners.backID == 3 && opponent->star <= player->stats.partners.frontPoweredUp) {
                        return 0;
                    }
                    if (player->stats.partners.backID == 10) {
                        if (opponent->stats.partners.backHp + opponent->star <= player->stats.partners.backPower) {
                            return 0;
                        }
                    } else {
                        if (player->stats.partners.backPower > opponent->stats.partners.frontHp + opponent->star) {
                            return 0;
                        }
                    }
                    if (opponent->stats.partners.frontID == 4 && player->stats.partners.backPower >= player->star + player->stats.partners.backHp) {
                        return 1;
                    }
                    return 0;
                }
                if (opponent->stats.partners.frontPower == 0) {
                    return 0;
                }
                DUEL_INSTANT_KO(opponent, player, 1)
                if (opponent->stats.partners.frontID == 10) {
                    if (player->stats.partners.frontHp + player->star <= opponent->stats.partners.frontPower) {
                        return 1;
                    }
                } else {
                    if (opponent->stats.partners.frontPower <= player->stats.partners.backHp) {
                        return 0;
                    }
                    if (opponent->stats.partners.frontPower >= player->stats.partners.backHp + player->star) {
                        return 1;
                    }
                }
                return MBDMasuGet(19)->space_type - 11 == GwPlayer[playerNo].chr;
            }
            if (walk == 6 || walk == 7) {
                return 1;
            }
            if (walk == 3) {
                return MBDRand(100.0f) < 50;
            }
            if (walk == 2 && player->stats.partners.frontPoweredUp != 2) {
                if (DUEL_UPKEEP() == 0) {
                    turns = 100;
                } else {
                    turns = (DUEL_COIN() - 5) / (DUEL_UPKEEP() * 2);
                }
                return turns >= 2;
            }
            if (walk == 7) {
                if (DUEL_UPKEEP() == 0) {
                    turns = 100;
                } else {
                    turns = DUEL_COIN() / DUEL_UPKEEP();
                }
                if (player->stats.partners.frontPower != 0 && player->stats.partners.backHp != 0 && turns >= 4) {
                    return 0;
                }
                DUEL_INSTANT_KO(opponent, player, 1)
                if (opponent->stats.partners.frontID == 10) {
                    if (player->stats.partners.frontHp + player->star <= opponent->stats.partners.frontPower) {
                        return 1;
                    }
                } else {
                    if (opponent->stats.partners.frontPower >= player->stats.partners.backHp + player->star) {
                        return 1;
                    }
                }
            }
            if (DUEL_UPKEEP() == 0) {
                turns = 100;
                turnsNow = 100;
            } else {
                turns = (DUEL_COIN() - 5) / DUEL_UPKEEP();
                turnsNow = DUEL_COIN() / DUEL_UPKEEP();
            }
            if (turns < 2 && turnsNow >= 2) {
                return 0;
            }
            return 1;

        case 1:
            if (opponent->cidx == walk - 1) {
                if (player->stats.partners.frontID == 3) {
                    return 0;
                }
                if (opponent->stats.partners.backID == 4 && player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                    return player->stats.partners.frontPower < opponent->stats.partners.backHp + opponent->star;
                }
                return player->stats.partners.frontPower == 0 && walk != 6;
            }
            if (opponent->cidx < walk - 1) {
                hp = player->star;
                DUEL_INSTANT_KO(player, opponent, 0)
                if (player->stats.partners.frontID == 10) {
                    if (opponent->stats.partners.frontHp + opponent->star <= player->stats.partners.frontPower) {
                        return 0;
                    }
                } else {
                    if (opponent->stats.partners.backHp + opponent->star <= player->stats.partners.frontPower) {
                        return 0;
                    }
                }
                if (opponent->stats.partners.backID == 4) {
                    if (player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                        return 1;
                    }
                    if (player->stats.partners.frontPower > player->stats.partners.frontHp) {
                        hp -= player->stats.partners.frontPower - player->stats.partners.frontHp;
                    }
                }
                if (walk == 7) {
                    if (player->stats.partners.backPower >= opponent->stats.partners.frontHp + opponent->star) {
                        return 0;
                    }
                    if (opponent->stats.partners.frontID == 4 && player->stats.partners.backPower >= hp + player->stats.partners.backHp) {
                        return 1;
                    }
                    return 0;
                }
                if (GwSystem.current_turn != GwSystem.total_turns || playerNo == 0) {
                    DUEL_INSTANT_KO(opponent, player, 1)
                    if (opponent->stats.partners.frontID == 10) {
                        return player->stats.partners.frontHp + player->star <= opponent->stats.partners.frontPower;
                    }
                    if (opponent->stats.partners.frontPower > player->stats.partners.backHp + player->star) {
                        return 1;
                    }
                }
                if (player->stats.partners.frontID == 3 || player->stats.partners.frontID == 8) {
                    return 0;
                }
                if (player->stats.partners.frontID == 10) {
                    if (player->stats.partners.frontPower < opponent->stats.partners.frontHp && opponent->stats.partners.frontPower >= opponent->stats.partners.backHp) {
                        return 1;
                    }
                } else {
                    if (player->stats.partners.frontPower < opponent->stats.partners.backHp && opponent->stats.partners.frontPower >= opponent->stats.partners.backHp) {
                        return 1;
                    }
                }
                if (player->stats.partners.frontPower != 0 || player->stats.partners.backID == 4) {
                    return 0;
                }
                return 1;
            }
            if (walk == 1) {
                return 0;
            }
            if (opponent->cidx >= 8) {
                if (opponent->stats.partners.frontID == 3 || opponent->stats.partners.frontPower != 0) {
                    if (walk == 6) {
                        if (opponent->stats.partners.frontID == 4 && player->stats.partners.backPower >= player->stats.partners.backHp + player->star) {
                            return 0;
                        }
                        return 1;
                    }
                    return 0;
                }
                if (walk == 3) {
                    return MBDRand(100.0f) < 50;
                }
                if (walk == 2 && player->stats.partners.frontPoweredUp != 2) {
                    if (DUEL_UPKEEP() == 0) {
                        turns = 100;
                    } else {
                        turns = (DUEL_COIN() - 5) / (DUEL_UPKEEP() * 2);
                    }
                } else {
                    if (DUEL_UPKEEP() == 0) {
                        turns = 100;
                    } else {
                        turns = (DUEL_COIN() - 5) / DUEL_UPKEEP();
                    }
                }
                return turns > 0;
            }
            if (opponent->cidx >= 5) {
                return walk == 9 || walk == 10;
            }
            return 0;

        case 2:
            if ((opponent->rev & 1) || opponent->nlink == 0) {
                if (opponent->cidx <= spaces.idx[walk]) {
                    if (opponent->stats.partners.frontID == 4 && player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                        return player->stats.partners.frontPower >= opponent->stats.partners.frontHp + opponent->star;
                    }
                    return 1;
                }
                DUEL_INSTANT_KO(opponent, player, 0)
                if (opponent->stats.partners.frontID == 10) {
                    if (player->stats.partners.backHp + player->star <= opponent->stats.partners.frontPower) {
                        return 0;
                    }
                }
                if (!(player->stats.partners.frontHp < opponent->stats.partners.frontPower && player->stats.partners.backHp >= player->stats.partners.frontHp) &&
                    MBDRand(100.0f) < 50) {
                    return 1;
                }
                return 0;
            }
            if (opponent->cidx > spaces.idx[walk]) {
                if (walk == 2 && player->stats.partners.frontPoweredUp != 2) {
                    if (DUEL_UPKEEP() == 0) {
                        turns = 100;
                    } else {
                        turns = (DUEL_COIN() - 5) / (DUEL_UPKEEP() * 2);
                    }
                    return turns >= 2;
                }
                if (walk == 3) {
                    return MBDRand(100.0f) < 50;
                }
                space = MBDMasuGet(19);
                if (walk == 1) {
                    if (space->space_type - 11 == GwPlayer[playerNo].chr) {
                        if (DUEL_UPKEEP() == 0) {
                            turns = 100;
                        } else {
                            turns = (DUEL_COIN() - 5 + MBDLandingFeeGet()) / (DUEL_UPKEEP() * 2);
                        }
                        return turns >= 2;
                    }
                    if (space->space_type == 6) {
                        if (DUEL_UPKEEP() == 0) {
                            turns = 100;
                        } else {
                            turns = (DUEL_COIN() - 5) / DUEL_UPKEEP();
                        }
                        return turns >= 2;
                    }
                    if (DUEL_UPKEEP() == 0) {
                        turns = 100;
                    } else {
                        turns = (DUEL_COIN() - 5 - MBDLandingFeeGet()) / (DUEL_UPKEEP() * 2);
                    }
                    return turns >= 2;
                }
                if (DUEL_UPKEEP() == 0) {
                    turns = 100;
                } else {
                    turns = (DUEL_COIN() - 5) / DUEL_UPKEEP();
                }
                return turns >= 2;
            }
            DUEL_INSTANT_KO(player, opponent, 1)
            if (player->stats.partners.frontID == 10) {
                if (opponent->stats.partners.frontHp + opponent->star <= player->stats.partners.frontPower) {
                    return 1;
                }
            } else {
                if (player->stats.partners.frontPower >= opponent->star + opponent->stats.partners.backHp) {
                    return 1;
                }
            }
            if (opponent->stats.partners.backID == 4) {
                if (player->stats.partners.frontPower >= player->stats.partners.frontHp + player->star) {
                    return 0;
                }
                turns = player->stats.partners.frontHp - player->stats.partners.frontPower;
                if (turns > 0) {
                    turns = 0;
                }
                return player->star + player->stats.partners.backHp - turns > opponent->stats.partners.frontPower;
            }
            if (DUEL_UPKEEP() == 0) {
                turns = 100;
            } else {
                turns = (DUEL_COIN() - 5) / DUEL_UPKEEP();
            }
            if (walk == 6 && turns >= 2) {
                return 1;
            }
            if (opponent->cidx == spaces.idx[walk]) {
                if (player->stats.partners.frontPower == 0 && walk == 1) {
                    return 0;
                }
                return 1;
            }
            DUEL_INSTANT_KO(opponent, player, 0)
            if (opponent->stats.partners.frontID == 10) {
                if (player->stats.partners.frontHp + player->star <= opponent->stats.partners.frontPower) {
                    return 0;
                }
            } else {
                if (player->star + player->stats.partners.backHp <= opponent->stats.partners.frontPower) {
                    return 0;
                }
            }
            if (player->stats.partners.frontPower == 0 && opponent->stats.partners.frontPower != 0) {
                return 0;
            }
            return 1;
    }
    return 1;
}

const DuelSpaces duel01_DuelSpaceList0 = { { 255, 0, 1, 2, 4, 5 } };

// Computer player: decide at a junction from where the opponent stands and what both players'
// partners can do.
s32 duel01_CpuBranchCheck2(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *opponent = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;
    DuelSpaces spaces = duel01_DuelSpaceList0;
    if ((opponent->rev & 1) || opponent->nlink == 0) {
        if (opponent->cidx == spaces.idx[walk]) {
            return 1;
        }
        return opponent->cidx <= spaces.idx[walk];
    }
    if (opponent->cidx >= spaces.idx[walk]) {
        return 1;
    }
    if (opponent->stats.prize.itemPrize >= player->star + player->stats.prize.eventPrize) {
        return 0;
    }
    if (opponent->stats.prize.itemPrize < player->stats.prize.itemPrize) {
        return 1;
    }
    if (player->stats.prize.itemPrize != 0 && CpuTakesChance()) {
        return 1;
    }
    return 0;
}

// Computer player: decide at a junction from where the opponent stands and what both players'
// partners can do.
s32 duel01_CpuBranchCheck3(void) {
    s32 playerNo = (s16)MBDGetCurrentPlayerIndex();
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *opponent = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;
    DuelSpaces spaces = duel01_DuelSpaceList1;
    s32 turns;
    s32 hp;

    switch (opponent->clink) {
        case 1:
            if (opponent->cidx == walk - 6) {
                DUEL_INSTANT_KO(player, opponent, 1)
                if (player->stats.partners.frontID == 10) {
                    if (opponent->stats.partners.frontHp + opponent->star <= player->stats.partners.frontPower) {
                        return 1;
                    }
                } else {
                    if (opponent->stats.partners.backHp + opponent->star <= player->stats.partners.frontPower) {
                        return 1;
                    }
                }
                if (opponent->stats.partners.backID == 4 && player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                    return 0;
                }
                if (DUEL_UPKEEP() == 0) {
                    turns = 100;
                } else {
                    turns = (DUEL_COIN() - 5) / DUEL_UPKEEP();
                }
                if (turns >= 4 && player->stats.partners.frontPower != 0) {
                    return 1;
                }
                return 0;
            }
            if (opponent->cidx < walk - 6) {
                DUEL_INSTANT_KO(player, opponent, 1)
                if (player->stats.partners.frontID == 10) {
                    if (opponent->stats.partners.frontHp + opponent->star <= player->stats.partners.frontPower) {
                        return 1;
                    }
                } else {
                    if (opponent->stats.partners.backHp + opponent->star <= player->stats.partners.frontPower) {
                        return 1;
                    }
                }
                if (opponent->stats.partners.backID == 4 && player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                    return 0;
                }
                if (GwSystem.current_turn != GwSystem.total_turns || playerNo == 0) {
                    DUEL_INSTANT_KO(opponent, player, 0)
                    if (opponent->stats.partners.frontID == 10) {
                        return player->stats.partners.frontHp + player->star > opponent->stats.partners.frontPower;
                    }
                }
                return 0;
            }
            if (walk == 6) {
                if (DUEL_UPKEEP() == 0) {
                    turns = 100;
                } else {
                    turns = (DUEL_COIN() - 5) / DUEL_UPKEEP();
                }
                if (MBDRand(100.0f) < 30 && turns > 0) {
                    return 1;
                }
                return 0;
            }
            if (walk == 1) {
                if (opponent->cidx >= 6) {
                    if (player->stats.partners.backID == 8 && opponent->star < 2) {
                        return 0;
                    }
                    if (player->stats.partners.backID == 3 && opponent->star <= player->stats.partners.frontPoweredUp) {
                        return 0;
                    }
                    if (player->stats.partners.backID == 10) {
                        if (opponent->stats.partners.backHp + opponent->star <= player->stats.partners.backPower) {
                            return 0;
                        }
                    } else {
                        if (player->stats.partners.backPower > opponent->stats.partners.frontHp + opponent->star) {
                            return 0;
                        }
                    }
                    if (opponent->stats.partners.frontID == 4 && player->stats.partners.backPower >= player->star + player->stats.partners.backHp) {
                        return 1;
                    }
                    return 0;
                }
                if (opponent->stats.partners.frontPower == 0) {
                    return 0;
                }
                if (DUEL_UPKEEP() == 0) {
                    turns = 100;
                } else {
                    turns = (DUEL_COIN() - 5) / DUEL_UPKEEP();
                }
                return turns >= 4;
            }
            return 0;

        case 0:
            if (opponent->cidx == walk - 1) {
                if (player->stats.partners.frontID == 3) {
                    return 0;
                }
                if (opponent->stats.partners.backID == 4 && player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                    return player->stats.partners.frontPower < opponent->stats.partners.backHp + opponent->star;
                }
                return 0;
            }
            if (opponent->cidx < walk - 1) {
                hp = player->star;
                DUEL_INSTANT_KO(player, opponent, 0)
                if (player->stats.partners.frontID == 10) {
                    if (opponent->stats.partners.frontHp + opponent->star <= player->stats.partners.frontPower) {
                        break;
                    }
                } else {
                    if (opponent->stats.partners.backHp + opponent->star <= player->stats.partners.frontPower) {
                        break;
                    }
                }
                if (opponent->stats.partners.backID == 4) {
                    if (player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                        return 1;
                    }
                    if (player->stats.partners.frontPower > player->stats.partners.frontHp) {
                        hp -= player->stats.partners.frontPower - player->stats.partners.frontHp;
                    }
                }
                if (walk == 5) {
                    if (player->stats.partners.backPower >= opponent->stats.partners.frontHp + opponent->star) {
                        return 0;
                    }
                    if (opponent->stats.partners.frontID == 4 && player->stats.partners.backPower >= hp + player->stats.partners.backHp) {
                        return 1;
                    }
                    return 0;
                }
                if (GwSystem.current_turn != GwSystem.total_turns || playerNo == 0) {
                    DUEL_INSTANT_KO(opponent, player, 1)
                    if (opponent->stats.partners.frontID == 10) {
                        return player->stats.partners.frontHp + player->star <= opponent->stats.partners.frontPower;
                    }
                    if (opponent->stats.partners.frontPower > player->stats.partners.backHp + player->star) {
                        return 1;
                    }
                }
                return 0;
            }
            if (walk == 1) {
                return 0;
            }
            if (opponent->cidx >= 8) {
                if (opponent->stats.partners.frontID != 3 && opponent->stats.partners.frontPower == 0) {
                    return 0;
                }
                if (walk == 6) {
                    if (opponent->stats.partners.frontID == 4 && player->stats.partners.backPower >= player->stats.partners.backHp + player->star) {
                        return 0;
                    }
                    return 1;
                }
                return 0;
            }
            return 0;

        case 2:
            if (!(opponent->rev & 1) && opponent->nlink != 0) {
                if (opponent->cidx < spaces.idx[walk]) {
                    return 0;
                }
                DUEL_INSTANT_KO(player, opponent, 1)
                if (player->stats.partners.frontID == 10) {
                    if (opponent->stats.partners.frontHp + opponent->star <= player->stats.partners.frontPower) {
                        return 1;
                    }
                } else {
                    if (player->stats.partners.frontPower >= opponent->star + opponent->stats.partners.backHp) {
                        return 1;
                    }
                }
                if (opponent->stats.partners.frontID == 4) {
                    if (player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                        return player->stats.partners.frontPower >= opponent->stats.partners.frontHp + opponent->star;
                    }
                    return 1;
                }
                if (player->stats.partners.frontPower != 0 || opponent->stats.partners.frontPower != 0 || player->stats.partners.frontID == 3) {
                    return 1;
                }
                return 0;
            }
            if (opponent->cidx < spaces.idx[walk]) {
                if (walk == 4 && player->stats.partners.frontPoweredUp != 2) {
                    if (DUEL_UPKEEP() == 0) {
                        turns = 100;
                    } else {
                        turns = (DUEL_COIN() - 5) / (DUEL_UPKEEP() * 2);
                    }
                } else {
                    if (DUEL_UPKEEP() == 0) {
                        turns = 100;
                    } else {
                        turns = (DUEL_COIN() - 5) / (DUEL_UPKEEP() * 2);
                    }
                }
                if (turns >= 4 && player->stats.partners.frontPower != 0) {
                    return 1;
                }
                return 0;
            }
            DUEL_INSTANT_KO(player, opponent, 1)
            if (player->stats.partners.frontID == 10) {
                if (opponent->stats.partners.frontHp + opponent->star <= player->stats.partners.frontPower) {
                    return 1;
                }
            } else {
                if (player->stats.partners.frontPower >= opponent->star + opponent->stats.partners.backHp) {
                    return 1;
                }
            }
            if (opponent->stats.partners.backID == 4) {
                return 0;
            }
            if (walk == 6) {
                return 1;
            }
            if (opponent->cidx == spaces.idx[walk]) {
                if (player->stats.partners.frontPower == 0 && walk == 1) {
                    return 0;
                }
                return 1;
            }
            DUEL_INSTANT_KO(opponent, player, 0)
            if (opponent->stats.partners.frontID == 10) {
                if (player->stats.partners.frontHp + player->star > opponent->stats.partners.frontPower) {
                    return 0;
                }
            } else {
                if (player->star + player->stats.partners.backHp > opponent->stats.partners.frontPower) {
                    return 0;
                }
            }
            return 0;
    }
    return 0;
}

// Computer player: decide at a junction from where the opponent stands and what both players'
// partners can do.
s32 duel01_CpuBranchCheck4(void) {
    s32 playerNo = (s16)MBDGetCurrentPlayerIndex();
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *opponent = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;
    DuelSpaces spaces = duel01_DuelSpaceList1;
    SpaceData *space;
    s32 turns;
    s32 turnsNow;
    s32 hp;

    switch (opponent->clink) {
        case 1:
            if (opponent->cidx == walk - 6) {
                if (opponent->stats.partners.backID == 4 && player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                    return 0;
                }
                return 1;
            }
            if (opponent->cidx < walk - 6) {
                DUEL_INSTANT_KO(player, opponent, 1)
                if (player->stats.partners.frontID == 10) {
                    if (opponent->stats.partners.frontHp + opponent->star <= player->stats.partners.frontPower) {
                        return 1;
                    }
                } else {
                    if (opponent->stats.partners.backHp + opponent->star <= player->stats.partners.frontPower) {
                        return 1;
                    }
                }
                if (opponent->stats.partners.backID == 4) {
                    if (player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                        return 0;
                    }
                }
                if (GwSystem.current_turn != GwSystem.total_turns || playerNo == 0) {
                    DUEL_INSTANT_KO(opponent, player, 0)
                    if (opponent->stats.partners.frontID == 10) {
                        return player->stats.partners.frontHp + player->star > opponent->stats.partners.frontPower;
                    }
                    if (opponent->stats.partners.frontPower > player->stats.partners.backHp + player->star) {
                        return 0;
                    }
                }
                if (player->stats.partners.frontPower != 0 || player->stats.partners.backID == 4) {
                    return 1;
                }
                return 0;
            }
            if (walk == 1) {
                if (opponent->cidx >= 6) {
                    if (player->stats.partners.backID == 8 && opponent->star < 2) {
                        return 0;
                    }
                    if (player->stats.partners.backID == 3 && opponent->star <= player->stats.partners.frontPoweredUp) {
                        return 0;
                    }
                    if (player->stats.partners.backID == 10) {
                        if (opponent->stats.partners.backHp + opponent->star <= player->stats.partners.backPower) {
                            return 0;
                        }
                    } else {
                        if (player->stats.partners.backPower > opponent->stats.partners.frontHp + opponent->star) {
                            return 0;
                        }
                    }
                    if (opponent->stats.partners.frontID == 4 && player->stats.partners.backPower >= player->star + player->stats.partners.backHp) {
                        return 1;
                    }
                    return 0;
                }
                if (opponent->stats.partners.frontPower == 0) {
                    return 0;
                }
                DUEL_INSTANT_KO(opponent, player, 1)
                if (opponent->stats.partners.frontID == 10) {
                    if (player->stats.partners.frontHp + player->star <= opponent->stats.partners.frontPower) {
                        return 1;
                    }
                } else {
                    if (opponent->stats.partners.frontPower <= player->stats.partners.backHp) {
                        return 0;
                    }
                    if (opponent->stats.partners.frontPower >= player->stats.partners.backHp + player->star) {
                        return 1;
                    }
                }
                return MBDMasuGet(15)->space_type - 11 == GwPlayer[playerNo].chr;
            }
            if (walk == 3) {
                return MBDRand(100.0f) < 50;
            }
            if (walk == 6) {
                return 0;
            }
            if (walk == 4 && player->stats.partners.frontPoweredUp != 2) {
                if (DUEL_UPKEEP() == 0) {
                    turns = 100;
                } else {
                    turns = (DUEL_COIN() - 5) / (DUEL_UPKEEP() * 2);
                }
                return turns >= 2;
            }
            if (walk == 5) {
                if (DUEL_UPKEEP() == 0) {
                    turns = 100;
                } else {
                    turns = DUEL_COIN() / DUEL_UPKEEP();
                }
                if (player->stats.partners.frontPower != 0 && player->stats.partners.backHp != 0 && turns >= 4) {
                    return 0;
                }
                DUEL_INSTANT_KO(opponent, player, 1)
                if (opponent->stats.partners.frontID == 10) {
                    if (player->stats.partners.frontHp + player->star <= opponent->stats.partners.frontPower) {
                        return 1;
                    }
                } else {
                    if (opponent->stats.partners.frontPower >= player->stats.partners.backHp + player->star) {
                        return 1;
                    }
                }
            }
            if (DUEL_UPKEEP() == 0) {
                turns = 100;
                turnsNow = 100;
            } else {
                turns = (DUEL_COIN() - 5) / DUEL_UPKEEP();
                turnsNow = DUEL_COIN() / DUEL_UPKEEP();
            }
            if (turns < 2 && turnsNow >= 2) {
                return 0;
            }
            return 1;

        case 0:
            if (opponent->cidx == walk - 1) {
                if (player->stats.partners.frontID == 3) {
                    return 0;
                }
                if (opponent->stats.partners.backID == 4 && player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                    return player->stats.partners.frontPower < opponent->stats.partners.backHp + opponent->star;
                }
                return player->stats.partners.frontPower == 0 && walk != 6;
            }
            if (opponent->cidx < walk - 1) {
                hp = player->star;
                DUEL_INSTANT_KO(player, opponent, 0)
                if (player->stats.partners.frontID == 10) {
                    if (opponent->stats.partners.frontHp + opponent->star <= player->stats.partners.frontPower) {
                        return 0;
                    }
                } else {
                    if (opponent->stats.partners.backHp + opponent->star <= player->stats.partners.frontPower) {
                        return 0;
                    }
                }
                if (opponent->stats.partners.backID == 4) {
                    if (player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                        return 1;
                    }
                    if (player->stats.partners.frontPower > player->stats.partners.frontHp) {
                        hp -= player->stats.partners.frontPower - player->stats.partners.frontHp;
                    }
                }
                if (walk == 5) {
                    if (player->stats.partners.backPower >= opponent->stats.partners.frontHp + opponent->star) {
                        return 0;
                    }
                    if (opponent->stats.partners.frontID == 4 && player->stats.partners.backPower >= hp + player->stats.partners.backHp) {
                        return 1;
                    }
                    return 0;
                }
                if (GwSystem.current_turn != GwSystem.total_turns || playerNo == 0) {
                    DUEL_INSTANT_KO(opponent, player, 1)
                    if (opponent->stats.partners.frontID == 10) {
                        return player->stats.partners.frontHp + player->star <= opponent->stats.partners.frontPower;
                    }
                    if (opponent->stats.partners.frontPower > player->stats.partners.backHp + player->star) {
                        return 1;
                    }
                }
                if (player->stats.partners.frontID == 3 || player->stats.partners.frontID == 8) {
                    return 0;
                }
                if (player->stats.partners.frontID == 10) {
                    if (player->stats.partners.frontPower < opponent->stats.partners.frontHp && opponent->stats.partners.frontPower >= opponent->stats.partners.backHp) {
                        return 1;
                    }
                } else {
                    if (player->stats.partners.frontPower < opponent->stats.partners.backHp && opponent->stats.partners.frontPower >= opponent->stats.partners.backHp) {
                        return 1;
                    }
                }
                if (player->stats.partners.frontPower != 0 || player->stats.partners.backID == 4) {
                    return 0;
                }
                return 1;
            }
            if (walk == 1) {
                return 0;
            }
            if (opponent->cidx >= 8) {
                if (opponent->stats.partners.frontPower != 0) {
                    if (walk == 6) {
                        if (opponent->stats.partners.frontID == 4) {
                            if (player->stats.partners.backPower >= player->stats.partners.backHp + player->star) {
                                return 0;
                            }
                        }
                        return player->stats.partners.backPower != 0;
                    }
                    return 0;
                }
                if (walk == 3) {
                    return MBDRand(100.0f) < 50;
                }
                if (walk == 2 && player->stats.partners.frontPoweredUp != 2) {
                    if (DUEL_UPKEEP() == 0) {
                        turns = 100;
                    } else {
                        turns = (DUEL_COIN() - 5) / (DUEL_UPKEEP() * 2);
                    }
                } else {
                    if (DUEL_UPKEEP() == 0) {
                        turns = 100;
                    } else {
                        turns = (DUEL_COIN() - 5) / DUEL_UPKEEP();
                    }
                }
                return turns > 0;
            }
            if (opponent->cidx >= 5) {
                return walk == 9 || walk == 10;
            }
            return 0;

        case 2:
            if (!(opponent->rev & 1) && opponent->nlink != 0) {
                if (opponent->cidx >= spaces.idx[walk]) {
                    if (opponent->stats.partners.frontID == 4 && player->stats.partners.frontPower >= player->star + player->stats.partners.frontHp) {
                        return player->stats.partners.frontPower >= opponent->stats.partners.frontHp + opponent->star;
                    }
                    return 1;
                }
                DUEL_INSTANT_KO(opponent, player, 0)
                if (opponent->stats.partners.frontID == 10) {
                    if (player->stats.partners.backHp + player->star <= opponent->stats.partners.frontPower) {
                        return 0;
                    }
                }
                if (!(player->stats.partners.frontHp < opponent->stats.partners.frontPower && player->stats.partners.backHp >= player->stats.partners.frontHp) &&
                    MBDRand(100.0f) < 50) {
                    return 1;
                }
                return 0;
            }
            if (opponent->cidx < spaces.idx[walk]) {
                if (walk == 4 && player->stats.partners.frontPoweredUp != 2) {
                    if (DUEL_UPKEEP() == 0) {
                        turns = 100;
                    } else {
                        turns = (DUEL_COIN() - 5) / (DUEL_UPKEEP() * 2);
                    }
                    return turns >= 2;
                }
                if (walk == 3) {
                    return MBDRand(100.0f) < 50;
                }
                space = MBDMasuGet(15);
                if (walk == 1) {
                    if (space->space_type - 11 == GwPlayer[playerNo].chr) {
                        if (DUEL_UPKEEP() == 0) {
                            turns = 100;
                        } else {
                            turns = (DUEL_COIN() - 5 + MBDLandingFeeGet()) / (DUEL_UPKEEP() * 2);
                        }
                        return turns >= 2;
                    }
                    if (space->space_type == 6) {
                        if (DUEL_UPKEEP() == 0) {
                            turns = 100;
                        } else {
                            turns = (DUEL_COIN() - 5) / DUEL_UPKEEP();
                        }
                        return turns >= 2;
                    }
                    if (DUEL_UPKEEP() == 0) {
                        turns = 100;
                    } else {
                        turns = (DUEL_COIN() - 5 - MBDLandingFeeGet()) / (DUEL_UPKEEP() * 2);
                    }
                    return turns >= 2;
                }
                if (DUEL_UPKEEP() == 0) {
                    turns = 100;
                } else {
                    turns = (DUEL_COIN() - 5) / DUEL_UPKEEP();
                }
                return turns >= 2;
            }
            DUEL_INSTANT_KO(player, opponent, 1)
            if (player->stats.partners.frontID == 10) {
                if (opponent->stats.partners.frontHp + opponent->star <= player->stats.partners.frontPower) {
                    return 1;
                }
            } else {
                if (player->stats.partners.frontPower >= opponent->star + opponent->stats.partners.backHp) {
                    return 1;
                }
            }
            if (opponent->stats.partners.backID == 4) {
                if (player->stats.partners.frontPower >= player->stats.partners.frontHp + player->star) {
                    return 0;
                }
                turns = player->stats.partners.frontHp - player->stats.partners.frontPower;
                if (turns > 0) {
                    turns = 0;
                }
                return player->star + player->stats.partners.backHp - turns > opponent->stats.partners.frontPower;
            }
            if (DUEL_UPKEEP() == 0) {
                turns = 100;
            } else {
                turns = (DUEL_COIN() - 5) / DUEL_UPKEEP();
            }
            if (walk == 6 && turns >= 2) {
                return 1;
            }
            if (opponent->cidx == spaces.idx[walk]) {
                if (player->stats.partners.frontPower == 0 && walk == 1) {
                    return 0;
                }
                return 1;
            }
            DUEL_INSTANT_KO(opponent, player, 0)
            if (opponent->stats.partners.frontID == 10) {
                if (player->stats.partners.frontHp + player->star <= opponent->stats.partners.frontPower) {
                    return 0;
                }
            } else {
                if (player->star + player->stats.partners.backHp <= opponent->stats.partners.frontPower) {
                    return 0;
                }
            }
            if (player->stats.partners.frontPower == 0 && opponent->stats.partners.frontPower != 0) {
                return 0;
            }
            return 1;
    }
    return 1;
}

const DuelSpaces duel01_DuelSpaceList1 = { { 255, 5, 4, 2, 1, 0 } };

// Computer player: decide at a junction from where the opponent stands and what both players'
// partners can do.
s32 duel01_CpuBranchCheck5(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *opponent = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;
    DuelSpaces spaces = duel01_DuelSpaceList1;

    if (!(opponent->rev & 1) && opponent->nlink != 0) {
        if (opponent->cidx == spaces.idx[walk]) {
            return 1;
        }
        return opponent->cidx >= spaces.idx[walk];
    }
    if (opponent->cidx <= spaces.idx[walk]) {
        return 1;
    }
    if (opponent->stats.prize.itemPrize >= player->star + player->stats.prize.eventPrize) {
        return 0;
    }
    if (opponent->stats.prize.itemPrize < player->stats.prize.itemPrize) {
        return 1;
    }
    if (player->stats.prize.itemPrize != 0 && CpuTakesChance()) {
        return 1;
    }
    return 0;
}

extern s32 duel01_CpuItemRule0[];
s16 MBDAiChoiceEval(void *);
// Let the player choose a way at the first junction.
void duel01_BranchSelectExec0(void) {
    DuelSelB tbl;
    DuelSelH sel;
    s32 idx;
    GW_PLAYER *player;
    s16 id;
    s16 choice;

    idx = MBDGetCurrentPlayerIndex();
    player = MBDGetPlayerStruct(-1);
    id = MBDMasuLinkMasuIdGet(player->blink, player->bidx);
    if (id == 1) {
        return;
    }
    if (id == 0x13) {
        MBDMoveNextMasuSet(-1, 1, 0);
        duel01_GateClose(0);
        return;
    }
    MBDMoveNextMasuSet(-1, 1, 0);
    MBDPlayerMotionSet(-1, -1, 2);
    MBDPlayerTurnToMasu(-1, 8, 0x23);
    HuPrcSleep(8);
    MBDDiceNumberKill(idx);
    if (player->coin < 5) {
        MBDDlgWinExec(0x12, 0x2103);
    } else {
        tbl = duel01_RouletteSelTbl;
        sel = duel01_RouletteSelSprTbl;
    loop:
        MBDDlgWinSpeakerCreate(0x12, 0x2100);
        if (MBDPlayerComCheck(idx) == 0) {
            HuWinPadMaskSet(mbdDlgWinId, tbl.v[GwPlayer[idx].pad]);
            sel.v[GwPlayer[idx].pad] = -1;
            HuWinComKeyGet(sel.v[0], sel.v[1], sel.v[2], sel.v[3]);
        } else {
            if (MBDAiChoiceEval(&duel01_CpuItemRule0) == 0) {
                sel.v[GwPlayer[idx].pad] = 0x400;
                HuWinComKeyWait(sel.v[0], sel.v[1], sel.v[2], sel.v[3], MBDMesSpeedGet());
            }
            sel.v[GwPlayer[idx].pad] = -0x8000;
            HuWinComKeyWait(sel.v[0], sel.v[1], sel.v[2], sel.v[3], MBDMesSpeedGet());
            HuWinAttrChange(mbdDlgWinId, 2, 2);
        }
        choice = HuWinChoiceWait(mbdDlgWinId, 0, 1);
        sel.v[GwPlayer[idx].pad] = 0;
        MBDDlgWinClose();
        MBDDlgWinKill();
        if (choice == 2) {
            duel01_MapViewExec();
            goto loop;
        }
        if (choice == 3) {
            mbItemBtnF = 0;
            MBDPartnerDescExec(idx);
            mbItemBtnF = 1;
            goto loop;
        }
        if (choice == 0) {
            MBDCoinChangeCreate(idx, -5);
            MBDCoinTakeCreate(idx, -5);
            HuPrcSleep(30);
            MBDMoveNextMasuSet(-1, 2, 0);
            MBDPartnerFrontReturnExec(idx);
            MBDDlgWinExec(0x12, 0x2101);
            duel01_GateOpen(0);
        } else {
            MBDDlgWinExec(0x12, 0x2102);
        }
    }
    MBDDiceNumberDraw(idx);
}

extern s32 duel01_CpuItemRule1[];
void MBDPlayerRevFlagSet(void);
// Let the player choose a way at the second junction.
void duel01_BranchSelectExec1(void) {
    DuelSelB tbl;
    DuelSelH sel;
    s32 idx;
    GW_PLAYER *player;
    s16 id;
    s16 choice;

    idx = MBDGetCurrentPlayerIndex();
    player = MBDGetPlayerStruct(-1);
    id = MBDMasuLinkMasuIdGet(player->blink, player->bidx);
    if (id == 0xD) {
        return;
    }
    if (id == 0xF) {
        MBDMoveNextMasuSet(-1, 0, 0);
        duel01_GateClose(1);
        return;
    }
    MBDPlayerMotionSet(-1, -1, 2);
    MBDMoveNextMasuSet(-1, 0, 0);
    MBDPlayerTurnToMasu(-1, 8, 0x20);
    HuPrcSleep(8);
    MBDDiceNumberKill(idx);
    if (player->coin < 5) {
        MBDDlgWinExec(0x12, 0x2103);
    } else {
        tbl = duel01_RouletteSelTbl;
        sel = duel01_RouletteSelSprTbl;
    loop:
        MBDDlgWinSpeakerCreate(0x12, 0x2100);
        if (MBDPlayerComCheck(idx) == 0) {
            HuWinPadMaskSet(mbdDlgWinId, tbl.v[GwPlayer[idx].pad]);
            sel.v[GwPlayer[idx].pad] = -1;
            HuWinComKeyGet(sel.v[0], sel.v[1], sel.v[2], sel.v[3]);
        } else {
            if (MBDAiChoiceEval(&duel01_CpuItemRule1) == 0) {
                sel.v[GwPlayer[idx].pad] = 0x400;
                HuWinComKeyWait(sel.v[0], sel.v[1], sel.v[2], sel.v[3], MBDMesSpeedGet());
            }
            sel.v[GwPlayer[idx].pad] = -0x8000;
            HuWinComKeyWait(sel.v[0], sel.v[1], sel.v[2], sel.v[3], MBDMesSpeedGet());
            HuWinAttrChange(mbdDlgWinId, 2, 2);
        }
        choice = HuWinChoiceWait(mbdDlgWinId, 0, 1);
        sel.v[GwPlayer[idx].pad] = 0;
        MBDDlgWinClose();
        MBDDlgWinKill();
        if (choice == 2) {
            duel01_MapViewExec();
            goto loop;
        }
        if (choice == 3) {
            mbItemBtnF = 0;
            MBDPartnerDescExec(idx);
            mbItemBtnF = 1;
            goto loop;
        }
        if (choice == 0) {
            MBDCoinChangeCreate(idx, -5);
            MBDCoinTakeCreate(idx, -5);
            HuPrcSleep(30);
            MBDMoveNextMasuSet(-1, 2, 5);
            MBDPlayerRevFlagSet();
            MBDPartnerFrontReturnExec(idx);
            MBDDlgWinExec(0x12, 0x2101);
            duel01_GateOpen(1);
        } else {
            MBDDlgWinExec(0x12, 0x2102);
        }
    }
    MBDDiceNumberDraw(idx);
}

// Path rule: pick the next space when coming back along a chain.
void duel01_LinkRule0(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 id = MBDMasuLinkMasuIdGet(player->blink, player->bidx);

    if (id == MBDMasuLinkMasuIdGet(player->clink, player->cidx + 1)) {
        MBDMasuLinkFind(0x21, &player->nlink, &player->nidx);
    }
}

// Path rule: pick the next space when coming back along a chain.
void duel01_LinkRule1(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 id = MBDMasuLinkMasuIdGet(player->blink, player->bidx);

    if (id == MBDMasuLinkMasuIdGet(player->clink, player->cidx + 1)) {
        MBDMasuLinkFind(0x22, &player->nlink, &player->nidx);
    }
}

// Open the first gate if the player is about to move to its space.
void duel01_GateOpen0Check(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);

    if (MBDMasuLinkMasuIdGet(player->nlink, player->nidx) == 0x22) {
        duel01_GateOpen(0);
    }
}

void MBDPlayerRevFlagClear(void);
// Run the first gate when a player reaches it.
void duel01_GatePass0Check(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 id = MBDMasuLinkMasuIdGet(player->blink, player->bidx);

    if (player->rev & 1) {
        if (mbWalkNum != 0) {
            duel01_GateOpen(0);
        }
    } else {
        duel01_GateClose(0);
    }
    if (player->rev & 1) {
        MBDMasuLinkFind(1, &player->nnlink, &player->nnidx);
    }
    if (id == 0x22) {
        return;
    }
    if (id == MBDMasuLinkMasuIdGet(player->clink, player->cidx + 1)) {
        MBDMasuLinkFind(0x22, &player->nlink, &player->nidx);
        MBDPlayerRevFlagClear();
        return;
    }
    osSyncPrintf("route 3 start error\n");
    while (TRUE) {
    }
}

// Open the second gate if the player is about to move to its space.
void duel01_GateOpen1Check(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);

    if (MBDMasuLinkMasuIdGet(player->nlink, player->nidx) == 0x21) {
        duel01_GateOpen(1);
    }
}

// Run the second gate when a player reaches it.
void duel01_GatePass1Check(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 id = MBDMasuLinkMasuIdGet(player->blink, player->bidx);

    if (player->rev & 1) {
        duel01_GateClose(1);
    } else if (mbWalkNum != 0) {
        duel01_GateOpen(1);
    }
    if (!(player->rev & 1)) {
        MBDMasuLinkFind(0xD, &player->nnlink, &player->nnidx);
    }
    if (id == 0x21) {
        return;
    }
    if (id == MBDMasuLinkMasuIdGet(player->clink, player->cidx - 1)) {
        MBDMasuLinkFind(0x21, &player->nlink, &player->nidx);
        return;
    }
    osSyncPrintf("route 3 end error\n");
    while (TRUE) {
    }
}

// Path rule: set the space after next when walking forward.
void duel01_LinkRule2(void) {
    GW_PLAYER *player;

    player = MBDGetPlayerStruct(-1);
    if (!(player->rev & 1) || (mbWalkNum == 0)) {
        MBDMasuLinkFind(1, &player->nnlink, &player->nnidx);
    }
}

// Path rule: set the space after next when walking in reverse.
void duel01_LinkRule3(void) {
    GW_PLAYER *player;

    player = MBDGetPlayerStruct(-1);
    if ((player->rev & 1) && (mbWalkNum != 0)) {
        MBDMasuLinkFind(0x22, &player->nnlink, &player->nnidx);
    }
}

// Path rule: set the space after next when walking forward.
void duel01_LinkRule4(void) {
    GW_PLAYER *player;

    player = MBDGetPlayerStruct(-1);
    if (!(player->rev & 1) || (mbWalkNum == 0)) {
        MBDMasuLinkFind(0xD, &player->nnlink, &player->nnidx);
    }
}

// Path rule: set the space after next when walking in reverse.
void duel01_LinkRule5(void) {
    GW_PLAYER *player;

    player = MBDGetPlayerStruct(-1);
    if ((player->rev & 1) && (mbWalkNum != 0)) {
        MBDMasuLinkFind(0x21, &player->nnlink, &player->nnidx);
    }
}

// Path rule: set the space after next when walking forward.
void duel01_LinkRule6(void) {
    GW_PLAYER *player;

    player = MBDGetPlayerStruct(-1);
    if (!(player->rev & 1)) {
        MBDMasuLinkFind(0x21, &player->nnlink, &player->nnidx);
    }
}

// Path rule: set the space after next when walking in reverse.
void duel01_LinkRule7(void) {
    GW_PLAYER *player;

    player = MBDGetPlayerStruct(-1);
    if (player->rev & 1) {
        MBDMasuLinkFind(0x22, &player->nnlink, &player->nnidx);
    }
}

// Does nothing.
void duel01_EventStub(s8 *link, s8 *idx) {
}

GW_PLAYER *MBDGetPlayerStruct(s32);

// Return the direction of the attack (0, 1 or 3) if the opponent is on the next space, -1 if not.
s32 duel01_OpponentAheadGet(void) {
    s32 link;
    s32 idx;
    s32 cur = GwSystem.current_player_index;
    s32 opp = (cur + 1) & 1;
    GW_PLAYER *player = MBDGetPlayerStruct(cur);
    GW_PLAYER *opponent = MBDGetPlayerStruct(opp);

    if ((link = player->nlink) != opponent->clink || (idx = player->nidx) != opponent->cidx) {
        return -1;
    }
    if (link == 2) {
        if (player->rev & 1) {
            if (!(opponent->rev & 1) && (idx != 0 || opponent->nlink != 0)) {
                return 3;
            }
        } else {
            if ((opponent->rev & 1) || (player->nidx == 0 && opponent->nlink == 0)) {
                return 3;
            }
        }
        return 0;
    }
    if (player->rev & 4) {
        return TRUE;
    }
    return FALSE;
}

typedef struct DuelCameraPoints {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec at;
    /* 0x18 */ Vec pos;
} DuelCameraPoints;
GW_PLAYER *MBDGetPlayerStruct(s32);
void MBDWarpInCreate(s32, Vec *, Vec *, Vec *);
SpaceData *MBDMasuGet(s16);

// Send the other player to space 0x1E and show it with the camera.
void duel01_OpponentWarpExec(void) {
    s8 link[2];
    s8 player = GwSystem.current_player_index ^ 1;
    GW_PLAYER *gwPlayer = MBDGetPlayerStruct(player);
    SpaceData *spaceA;
    DuelCameraPoints cam;

    MBDMasuLinkFind(0x1E, &link[0], &link[1]);
    MBDMoveMasuSet(player, link[0], link[1]);
    gwPlayer->rev = 0;
    gwPlayer->nnlink = -2;
    gwPlayer->nnidx = -2;
    spaceA = MBDMasuGet(0x1E);
    HuVecAdd(&cam.center, &spaceA->coords, &MBDMasuGet(0x1D)->coords);
    HuVecMulScalar(&cam.center, 0.5f, &cam.center);
    HuVecCopy3F(&cam.at, &cam.center);
    cam.at.x -= 12.0f;
    HuVecCopy3F(&cam.pos, &cam.center);
    cam.pos.x += 12.0f;
    MBDWarpInCreate(player, &cam.center, &cam.at, &cam.pos);
}

extern s32 duel01_CpuItemRule2[];
extern s32 duel01_BranchMasuList[];
void MBDArrowSelKill(s32);
void MBDArrowSelMesgSend(s32, s32);
void MBDArrowSelStart(s32, s32, s32);
s32 MBDArrowSelWait(s32);
s32 MBDArrowSelSpacesExec(s32, void *);
Process *MBDPartnerFrontReturnCreate(s32, s32);
Process *MBDPartnerBackReturnCreate(s32, s32);
// Let the player choose a way at a junction.
void duel01_BranchEventExec(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 h;
    s32 res;
    s32 i;
    s32 n;
    Process *p;
    s8 l;
    s8 x;

    if (player->nnlink == -2 && player->nnidx == -2) {
        player->nnlink = -1;
        player->nnidx = -1;
        MBDPlayerMotionSet(-1, -1, 2);
        HuPrcVSleep();
        duel01_BranchHelpCreate();
        h = MBDArrowSelSpacesExec(GwSystem.current_player_index, duel01_BranchMasuList);
        MBDArrowSelStart(h, GwSystem.current_player_index, 0);
        if (MBDPlayerComCheck(-1) != 0) {
            n = MBDAiChoiceEval(duel01_CpuItemRule2);
            for (i = 0; i < n; i++) {
                MBDArrowSelMesgSend(h, -2);
            }
            MBDArrowSelMesgSend(h, -4);
        }
        res = MBDArrowSelWait(h);
        MBDArrowSelKill(h);
        duel01_BranchHelpKill();
        if (res != 0) {
            l = player->nlink;
            x = player->nidx;
            player->nlink = player->blink;
            player->nidx = player->bidx;
            player->blink = l;
            player->bidx = x;
            MBDPlayerRevFlagSet();
            p = MBDPartnerFrontReturnCreate(GwSystem.current_player_index, 1);
            if (p != NULL) {
                HuPrcChildLink(HuPrcCurrentGet(), p);
            }
            p = MBDPartnerBackReturnCreate(GwSystem.current_player_index, 0);
            if (p != NULL) {
                HuPrcChildLink(HuPrcCurrentGet(), p);
            }
            HuPrcChildWait();
        }
    }
}
