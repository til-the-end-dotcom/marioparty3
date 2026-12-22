#include "common.h"
#include "game/board.h"
#include "duel04.h"

extern omObjData *duel04_PieceObj;
extern void *duel04_MapAnimData;
extern s16 duel04_MapAnim;

extern Object *duel04_MapObj;
extern Vec mbdSavedPlayerPos;

void MBDCameraFocusVecSet(Vec *);
void duel04_MapObjInit(void);
void duel04_MapObjEventExec(void);
void duel04_JunctionEventExec4(void);

void MBDStart(s32);
void duel04_ObjectSetup(void);

void duel04_MapCharBounce0(void);

void duel04_MapCharBounce1(void);

void MBDVecDirGet(s32, s32, Vec *);
f32 MBDVecAngleGet(Vec *);

typedef struct DuelPrcVec {
    /* 0x00 */ Vec pos;
    /* 0x0C */ char unk_0C[4];
} DuelPrcVec; // sizeof 0x10

void duel04_CoinSprProc(void);

typedef struct DuelPrcArgs {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} DuelPrcArgs; // sizeof 0x10

void duel04_PartnerHopProc(void);

void MBDModelDispOn(Object *);
void Hu3DMotionAttrChange(s16, s16, s16);

extern Object *duel04_MapChar0;
void Hu3DMotionAttrChange(s16, s16, s16);
void Hu3DMotionSpeedSet(s16, f32);

extern Object *duel04_MapChar1;
void Hu3DMotionAttrChange(s16, s16, s16);
void Hu3DMotionSpeedSet(s16, f32);

void MBDItemWarpBlockSwapInit(void);
void MBDPlayerTurnSwapOther(void);
void MBDItemWarpBlockSwapCreate(void);
void MBDPartnerPosSet(s32);

void MBDMapScrollExec(u8);

extern s16 D_800D51F8_main;
extern s32 duel04_HelpWin1;
void MgPlayerIndexGet(s32);
extern s32 duel04_HelpWin2;
extern s32 duel04_HelpWin3;
extern s32 duel04_HelpWin4;

void duel04_CameraMoveProc(void);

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
void MBDStatusItemDispSetAll(void);

Process *MBDPosMoveCreate(Vec *, Vec *, Vec *, f32);

void MBDPlayerPosMoveCreate(Vec *, Vec *, Vec *);

void MBDCoinChangeCreate(s32, s32);
void MBDCoinTakeCreate(s32, s32);

void MBDPlayerMotionSet(s32, s32, s32);
void duel04_LandEventExec(s32);

void MBDWarpPipeCreate(Vec *);
void MBDWarpPipeLowerQuiet(s32);
void MBDWarpPipeBobStart(void);
void *MBDPlayerVibrateObjCreate(s16, s16, s32);
void MBDWarpPipeLightAnim(s32);
void MBDPlayerVibrateObjKill(void *);
void MBDWarpPipeBobStop(void);
void MBDWarpPipeRaiseExec(s32);
void MBDWarpPipeKill(void);
void MBDPlayerMotionSetCur(s32, s16, s32);
void MBDModelMotionWait(void *);

Process *MBDWarpPipeRaiseCreate(s32);
Process *MBDSideBannerCreate(s32);
void MBDModelKill(Object *);
Object *MBDGetPlayerPartnerRef(s32, s32);
void Duel_PowerUpPartners(s32);
void Duel_PowerDownPartners(s32);

extern s16 duel04_CoinPosMasuA0;
extern s16 duel04_CoinPosMasuB0;
SpaceData *MBDMasuGet(s16);

extern s16 duel04_CoinPosMasuA1;
extern s16 duel04_CoinPosMasuB1;
SpaceData *MBDMasuGet(s16);

typedef struct BellMotion {
    char unk_00[0x14];
    f32 unk_14;
} BellMotion;
void Hu3DMotionTrackOff(s16, s32, char *, s32, s32);
BellMotion *Hu3DModelObjGroupGet(s16, char *);
extern Object *duel04_BankMapModel;
extern const char duel04_BankTexName[];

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
extern void (*duel04_MinigameExecTbl[])(void);

void MBDMasuLinkFind(s32, s8 *, s8 *);

#include "game/board.h"

void MBDKinokoEffKillHookSet(void (*)(void));
void duel04_MapAnimKill(void);

extern f32 duel04_SpinSpeed;
extern Object *mbdMgCallModel;

extern s16 mbdDlgWinId;
void MBDPartnerSet(s32, s16, s16);
void MBDPartnerModelChange(s32, s16);
void MBDPartnerClear(s32, s16);
extern s16 duel04_HopMasuTbl[];
extern s32 mbdPartnerNameMesTbl[];

s16 MBDGetCurrentPlayerIndex(void);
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
extern const DuelSprPos3 duel04_CoinSprPos;
extern const DuelFile6 duel04_CoinSprFiles;
extern const DuelSfx12 duel04_RouletteSfxTbl;
extern s32 duel04_StartMesPlayer;
extern s32 duel04_MesWinFlashF;
void MBDArrayShuffle(u8 *, s32);
void MgPlayerIndexGet(s32);
s32 MBDPlayerComCheck(s32);
s32 duel04_CpuPartnerSelect(void);
void duel04_MesWinFlashProc(void);

typedef struct DuelVecTbl4 {
    Vec v[4];
} DuelVecTbl4;
extern s16 duel04_HopMasuTbl[];
extern s16 duel04_StartFromMasuTbl[];
extern s16 duel04_StartToMasuTbl[];
extern s32 duel04_StartMesPlayer;
extern Object *duel04_ActivePartner;
extern const DuelVecTbl4 duel04_PartnerOfsTbl;
void MBDDlgWinExec(s32, s32);
void MBDVecForwardSet(Vec *);
Process *MBDVecTurnCreate(Vec *, Vec *, Vec *, s32);
Object *MBDPartnerModelCreate(s32);
void MBDFocusObjSet(Object *);
void duel04_MapCharSpinCreate0(Vec *);
void duel04_MapCharSpinStop0(void);
void duel04_MapCharSpinCreate1(Vec *);
void duel04_MapCharSpinStop1(void);
void duel04_RouletteProc(void);

extern s32 mbdPartnerCoinGain;
extern s32 mbdPartnerCoinLoss;
extern s32 mbdPartnerResultF;
extern s32 mbdPartnerResultId2;
extern Object *duel04_BankModel;
void MBDMotionShiftSet(Object *, s32, s32, s32, s32);
void duel04_SmokeAppearExec(Object *, s32);
void duel04_SmokeVanishExec(Object *);
void duel04_PieceCreate(void);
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
void duel04_BooMoveExec(s32, s32, Object *, Object *, s32, s32);
void MBDCoinScatterCreate(Object *, s32, s32, s32, s32);
void MBDCoinScatterCameraSet(s32 *);

extern const char duel04_SparkleFile[];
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
void duel04_PartnerModelSet(s32, s32);

extern s32 mbdPartnerResultF;
extern u8 duel04_PartnerGhostModelTbl[];
Process *MBDModelMtxSpinCreate(Object *, f32, f32, s32);
void MBDModelAnimCreateDelay(s32, Vec *, Vec *, f32, s32);
s32 MBDObjJumpCheck(Object *);
void MBDObjJumpWait(Object *);
void MBDCoinScatterCreate(Object *, s32, s32, s32, s32);
void MBDCoinScatterCameraSet(s32 *);
void duel04_PartnerModelSet(s32, s32);

typedef struct DuelSelB {
    u8 v[4];
} DuelSelB;
typedef struct DuelSelH {
    s16 v[4];
} DuelSelH;
typedef struct DuelVec3 {
    Vec v[3];
} DuelVec3;
extern const DuelSelB duel04_RouletteSelTbl;
extern const DuelSelH duel04_RouletteSelSprTbl;
extern const DuelVec3 duel04_RouletteOfs;
extern const char duel04_MesStrA[];
extern const char duel04_MesStrB[];
extern const char duel04_MesStrC[];
extern const char duel04_MesStrD[];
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

typedef void (*PartnerFunc)(s16, s32, Object *, Object *, s32, s32);
void MBDPartnerFuncSet(PartnerFunc *, PartnerFunc *);
void duel04_KoopaAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel04_GoombaAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel04_ToadAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel04_BobOmbAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel04_ThwompAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel04_BooAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel04_MrBlizzardAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel04_BabyBowserAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel04_ChompAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel04_SnifitAttackExec(s32, s32, Object *, Object *, s32, s32);
void duel04_PiranhaPlantAttackExec(s32, s32, Object *, Object *, s32, s32);

void MBDMasuEventTblAdd(event_table_entry *);
void MBDHatenaSpaceFuncSet(void (*)(void));
void MBDTurnStartArgSet(void (*)(void));
extern event_table_entry duel04_MasuEventTblA[];
extern event_table_entry duel04_MasuEventTblB[];
void duel04_RoulettePanelShow(void);
s32 duel04_OpponentAheadCheck(void);
void MBDMgPickCntSet(void (*)(void));
void duel04_SpaceEventSetup(void);

void duel04_EventStub(s8 *, s8 *);

void MBDObjectSetup(s32, s16, s32);
void MBDMasuItemTypeApply(void);
void MBDMasuTypeListInit(void);
void duel04_BankObjCreate(void);
void duel04_MapCharACreate(void);
void duel04_MapCharBCreate(void);
void duel04_GateInit(void);
void duel04_PartnerAttackSet(void);

extern s32 duel04_CoinModelFiles[];
extern Process *duel04_BankProcess;
void duel04_BankObjMain(void);

extern u8 duel04_CpuReachTbl5[];
extern u8 duel04_CpuReachTbl16[];
s32 MBDRand(f32);

extern u8 duel04_CpuReachTbl13[];
extern u8 duel04_CpuReachTbl20[];
s32 MBDRand(f32);

extern u8 duel04_CpuReachTbl15[];
extern u8 duel04_CpuReachTbl22[];
s32 MBDRand(f32);

extern u8 duel04_CpuReachTbl7[];
extern u8 duel04_CpuReachTbl18[];
s32 MBDRand(f32);

extern s32 duel04_CpuRuleTbl20[];
extern s32 duel04_CpuRuleTbl21[];
extern s32 duel04_CpuRuleTbl22[];
extern s32 duel04_BranchMasuList16[];

// Open the map view.
void duel04_MapViewExec(void) {
    mbCameraBtnF = 1;
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    MBDMapScrollExec(GwPlayer[GwSystem.current_player_index].pad);
    omPrcResetStatBit(HuPrcCurrentGet(), 0x80);
    mbCameraBtnF = 0;
    mbItemBtnF = 1;
}

// Show the help text for choosing a way.
void duel04_BranchHelpCreate(void) {
    while (MBDCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    duel04_HelpWin1 = MBDHelpWinPosCreate(0, 0xA0, 1);
    duel04_HelpWin2 = MBDHelpWinPosCreate(0xD, 0xAE, 1);
    duel04_HelpWin3 = MBDHelpWinPosCreate(1, 0xBC, 1);
    duel04_HelpWin4 = MBDHelpWinPosCreate(3, 0xCA, 1);
    HuPrcSleep(3);
    mbCameraBtnF = 1;
    D_800D51F8_main = 1;
}

// Remove the help text for choosing a way.
void duel04_BranchHelpKill(void) {
    mbCameraBtnF = 0;
    D_800D51F8_main = 0;
    MgPlayerIndexGet(duel04_HelpWin1);
    MgPlayerIndexGet(duel04_HelpWin2);
    MgPlayerIndexGet(duel04_HelpWin3);
    MgPlayerIndexGet(duel04_HelpWin4);
}

// Set up the board and both players for a new game.
void duel04_GameStart(void) {
    GwSystem.current_board_index = 3;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x5A, 0, 0x4190U);
}

// Set the starting values of a new game.
void duel04_GameInit(void) {
    s8 sp10;
    s8 sp11;

    omInitObjMan(0xA, 0);
    MBDMasuInit();
    MBDMasuDataRead(0x13, 0x244);
    MBDMasuLinkFind(0x1B, &sp10, &sp11);
    MBDMoveMasuSet(0, sp10, sp11);
    MBDMasuLinkFind(0x1A, &sp10, &sp11);
    MBDMoveMasuSet(1, sp10, sp11);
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

// Get the direction sideways from a vector.
void duel04_VecSideDirGet(s32 arg0, s32 arg1, Vec *arg2) {
    f32 angle;

    MBDVecDirGet(arg0, arg1, arg2);
    angle = MBDVecAngleGet(arg2) + 15.0f;
    arg2->x = sindf(angle);
    arg2->z = cosdf(angle);
}

void MBDCamera3Dto2D(Vec *, f32 *);
// Keep the coin display up to date.
void duel04_CoinSprProc(void) {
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

// Create the coin display in the middle of the map.
Process *duel04_CoinSprCreate(Object *arg0) {
    Process *process = omAddPrcObj(duel04_CoinSprProc, 10, 0, 0x40);
    DuelPrcVec *work = HuMemMemoryAlloc(process->heap, sizeof(DuelPrcVec));

    process->user_data = work;
    work->pos.x = arg0->coords.x;
    work->pos.y = arg0->coords.y;
    work->pos.z = arg0->coords.z;
    return process;
}

extern s32 mbdPauseWork;
extern u16 mbdPartnerAttackMotionBusy;
void MBDVecRotateY(Vec *, f32);
void MBDPartnerAttackMotionSet(Object *, s32, s32);
// Make a partner hop over to a space after a short delay.
void duel04_PartnerHopProc(void) {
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
    duel04_CoinSprCreate((void *)obj);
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

// Start a partner's hop.
Process *duel04_PartnerHopCreate(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Process *process = omAddPrcObj(duel04_PartnerHopProc, 10, 0, 0x40);
    DuelPrcArgs *work = HuMemMemoryAlloc(process->heap, sizeof(DuelPrcArgs));

    process->user_data = work;
    work->unk_00 = arg0;
    work->unk_04 = arg1;
    work->unk_08 = arg2;
    work->unk_0C = arg3;
    return process;
}

// Get where an attack effect should appear.
void duel04_AttackPosGet(Object *obj, Object *target, GW_PLAYER *player, Vec *pos, Vec *prev, f32 dist) {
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

// Stop the camera move.
void duel04_CameraStop(void) {
    MBDCameraFocusVecSet(&mbdSavedPlayerPos);
}

// Speed up and move the saved position toward the target.
void duel04_PosMoveFaster(Object *obj, GW_PLAYER *player, s32 flags, f32 speed) {
    speed += 0.5f;
    if (flags & 9) {
        MBDPosMoveCreate(&mbdSavedPlayerPos, &obj->coords, &mbdSavedPlayerPos, speed);
    } else {
        MBDPosMoveCreate(&mbdSavedPlayerPos, &player->player_obj->coords, &mbdSavedPlayerPos, speed);
    }
}

// Move the saved position toward the target.
void duel04_PosTurnMove(Object *obj, GW_PLAYER *player, s32 flags) {
    if (flags & 9) {
        MBDPlayerPosMoveCreate(&mbdSavedPlayerPos, &obj->coords, &mbdSavedPlayerPos);
    } else {
        MBDPlayerPosMoveCreate(&mbdSavedPlayerPos, &player->player_obj->coords, &mbdSavedPlayerPos);
    }
}

// Move the camera toward its target.
void duel04_CameraMoveProc(void) {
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

// Start a camera move.
Process *duel04_CameraMoveStart(s32 arg0, s32 arg1) {
    Process *process = omAddPrcObj(duel04_CameraMoveProc, 10, 0, 0x40);
    DuelPrcArgs *work = HuMemMemoryAlloc(process->heap, sizeof(DuelPrcArgs));

    process->user_data = work;
    work->unk_00 = arg0;
    work->unk_04 = arg1;
    return process;
}

extern s32 mbdPauseWork;
extern Object *duel04_CoinModel;
extern Object *duel04_CoinDigitModel;
// Set up a partner's model for an attack.
void duel04_PartnerModelSet(s32 arg0, s32 arg1) {
    GW_PLAYER *player = MBDGetPlayerStruct(arg0);
    Object *partner;
    Object *obj;

    switch (arg1) {
        case 0:
            if (player->stats.prize.gamblePrize == 3) {
                partner = MBDGetPlayerPartnerRef(arg0, 0);
                obj = MBDModelCreate(0x28, 0);
                duel04_CoinModel = obj;
                HuVecCopy3F(&obj->coords, &partner->coords);
                HuVecCopy3F(&obj->rot, &partner->rot);
                MBDModelDispOff(partner);
            }
            if (player->stats.prize.duelNo == 3) {
                partner = MBDGetPlayerPartnerRef(arg0, 1);
                obj = MBDModelCreate(0x28, 0);
                duel04_CoinDigitModel = obj;
                HuVecCopy3F(&obj->coords, &partner->coords);
                HuVecCopy3F(&obj->rot, &partner->rot);
                MBDModelDispOff(partner);
            }
            break;
        case 1:
            if (player->stats.prize.gamblePrize == 3) {
                partner = MBDGetPlayerPartnerRef(arg0, 0);
                MBDModelKill(duel04_CoinModel);
                MBDModelDispOn(partner);
            }
            if (player->stats.prize.duelNo == 3) {
                partner = MBDGetPlayerPartnerRef(arg0, 1);
                MBDModelKill(duel04_CoinDigitModel);
                MBDModelDispOn(partner);
            }
            break;
        case 2:
            switch (mbdPauseWork) {
                case 1:
                case 3:
                    if (player->stats.prize.gamblePrize == 3) {
                        partner = MBDGetPlayerPartnerRef(arg0, 0);
                        obj = MBDModelCreate(0x28, 0);
                        duel04_CoinModel = obj;
                        HuVecCopy3F(&obj->coords, &partner->coords);
                        HuVecCopy3F(&obj->rot, &partner->rot);
                        MBDModelDispOff(partner);
                    }
                    break;
                case 0:
                case 2:
                    if (player->stats.prize.duelNo == 3) {
                        partner = MBDGetPlayerPartnerRef(arg0, 1);
                        obj = MBDModelCreate(0x28, 0);
                        duel04_CoinDigitModel = obj;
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
                        partner = MBDGetPlayerPartnerRef(arg0, 0);
                        MBDModelKill(duel04_CoinModel);
                        MBDModelDispOn(partner);
                    }
                    break;
                case 0:
                case 2:
                    if (player->stats.prize.duelNo == 3) {
                        partner = MBDGetPlayerPartnerRef(arg0, 1);
                        MBDModelKill(duel04_CoinDigitModel);
                        MBDModelDispOn(partner);
                    }
                    break;
            }
            break;
    }
}

// Create a copy of a partner's model for an attack.
Object *duel04_PartnerModelCreate(s32 arg0) {
    Object *obj = MBDModelCreate(arg0 & 0xFF, 0);

    Hu3DModelAttrChange(obj->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(obj->omObj1->model[0], 0x1800);
    Hu3DModelRemakeStatic(obj->omObj1->model[0]);
    MBDModelTempAllocFree(obj);
    MBDModelDispOff(obj);
    Hu3DMotionAttrChange(obj->omObj1->model[0], 2, 1);
    return obj;
}

// Show a model.
void duel04_ModelShow(Object *arg0, Vec *arg1) {
    MBDModelDispOn(arg0);
    Hu3DMotionAttrChange(arg0->omObj1->model[0], 3, 0);
    HuVecCopy3F(&arg0->coords, arg1);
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

// Koopa's attack. The partner attack functions are picked by partner number (see
// the table registered below).
void duel04_KoopaAttackExec(s32 arg0, s32 arg1, Object *arg2, Object *arg3, s32 arg4, s32 arg5) {
    Vec target;
    Vec start;
    Vec diff;
    GW_PLAYER *player = MBDGetPlayerStruct(arg1);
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
    if (arg5 == 1) {
        spark = duel04_PartnerModelCreate(0x45);
    }
    ghost = MBDModelCreate(duel04_PartnerGhostModelTbl[arg5 * 4], 0);
    Hu3DModelTaskModeSet(ghost->omObj1->model[0], 0);
    Hu3DModelRemakeStatic(ghost->omObj1->model[0]);
    MBDModelTempAllocFree(ghost);
    MBDModelDispOff(ghost);
    if (arg5 == 2) {
        shadow = MBDModelCreate(0x56, 0);
        MBDModelTempAllocFree(shadow);
        MBDModelDispOff(shadow);
    }
    duel04_CameraStop();
    HuAudFXPlay(0x25A);
    MBDPartnerMotionPlay(arg2, 0, 0);
    MBDModelMotionWait(arg2);
    MBDPartnerMotionPlay(arg2, 1, 2);
    if (arg5 == 2) {
        HuAudFXPlay(0x1D6);
        ang = 0.0f;
        for (spd = 0.0f; spd <= 30.0f; spd += 2.0f) {
            HuPrcVSleep();
            ang += spd;
            MODEL_ROTY(arg2, ang);
        }
        spin[0] = MBDModelMtxSpinCreate(arg2, ang, 30.0f, -1);
        HuVecCopy3F(&shadow->coords, &arg2->coords);
        MBDModelDispOn(shadow);
        spin[1] = MBDModelMtxSpinCreate(shadow, 0.0f, 30.0f, -1);
        HuPrcSleep(20);
    }
    duel04_AttackPosGet(arg2, arg3, player, &target, &start, 6.0f);
    HuPrcChildLink(process, MBDPosMoveCreate(&arg2->coords, &target, &arg2->coords, 3.0f));
    HuVecSubtract(&diff, &arg2->coords, &target);
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &arg2->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&target, &ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, &target, &ghost->coords, 3.0f));
    if (arg5 == 2) {
        HuPrcChildLink(process, MBDPosMoveCreate(&shadow->coords, &target, &shadow->coords, 3.0f));
    }
    duel04_PosMoveFaster(arg3, player, arg4, 3.0f);
    if (arg4 & 8) {
        duel04_PartnerHopCreate((s32)player, (s32)arg3, HuVecGetLength3F(&diff) / 3.0f, 20);
        HuPrcChildWait();
        MBDModelDispOff(ghost);
    } else {
        HuPrcChildWait();
        MBDModelDispOff(ghost);
        if (arg5 == 1) {
            duel04_ModelShow(spark, &arg2->coords);
        }
        if (arg4 & 1) {
            HuVecAdd(&mid, &arg3->coords, &arg2->coords);
            HuVecMulScalar(&mid, 0.5f, &mid);
            MBDModelAnimCreate(0x4A, &mid, NULL, 2.0f);
            if (arg5 == 1) {
                duel04_VecSideDirGet((s32)&arg3->coords, (s32)&spark->coords, &spark->rot);
                duel04_ModelShow(spark, &arg3->coords);
            } else {
                effect = MBDPtclModelCreate(0xB0025, duel04_SparkleFile);
                MBDPtclModelPosSet(effect, &mid);
            }
        } else {
            HuVecAdd(&mid, &player->player_obj->coords, &arg2->coords);
            HuVecMulScalar(&mid, 0.5f, &mid);
            MBDModelAnimCreate(0x4A, &mid, NULL, 2.0f);
            if (arg5 == 1) {
                duel04_VecSideDirGet((s32)&player->player_obj->coords, (s32)&spark->coords, &spark->rot);
                duel04_ModelShow(spark, &player->player_obj->coords);
            } else {
                effect = MBDPtclModelCreate(0xB0025, duel04_SparkleFile);
                MBDPtclModelPosSet(effect, &mid);
            }
        }
        MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
        if (arg4 & 1) {
            MBDCoinScatterCreate(arg3, mbdPartnerCoinGain, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
            HuAudFXPlay((mbdPartnerResultF & 8) ? 0x1CE : 0x1CD);
        }
        if (arg4 & 2) {
            MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
            if (!(arg4 & 1)) {
                HuAudFXPlay((mbdPartnerResultF & 1) ? 0x1CE : 0x1CD);
            }
        }
    }
    HuPrcChildLink(process, MBDPosMoveCreate(&arg2->coords, &start, &arg2->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &arg2->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&start, &ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, &start, &ghost->coords, 3.0f));
    if (arg5 == 2) {
        HuPrcChildLink(process, MBDPosMoveCreate(&shadow->coords, &start, &shadow->coords, 3.0f));
    }
    HuPrcChildWait();
    MBDModelDispOff(ghost);
    if (spin[0] != NULL) {
        omDelPrcObj(spin[0]);
    }
    if (arg5 == 2) {
        if (spin[1] != NULL) {
            omDelPrcObj(spin[1]);
        }
        MBDModelDispOff(shadow);
    }
    MODEL_ROTY(arg2, 0.0f);
    MBDPartnerMotionPlay(arg2, 0, 0);
    Hu3DMotionAttrChange(arg2->omObj1->model[0], 0, 4);
    Hu3DMotionTimeSet(arg2->omObj1->model[0], 1000.0f);
    MBDModelMotionStartWait(arg2);
    MBDMotionSet(arg2, -1, 2);
    MBDPartnerPosSet(arg0);
    MBDModelKill(ghost);
    if (arg5 == 1) {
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
    MBDStatusItemDispSetAll();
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

// Goomba partner's attack.
void duel04_GoombaAttackExec(s32 arg0, s32 arg1, Object *arg2, Object *arg3, s32 arg4, s32 arg5) {
    Vec target;
    Vec start;
    s32 ids[2];
    Vec mid;
    GW_PLAYER *player = MBDGetPlayerStruct(arg1);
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
    spark = duel04_PartnerModelCreate(ids[arg5 - 1]);
    ghost = MBDModelCreate(duel04_PartnerGhostModelTbl[arg5 * 4], 0);
    Hu3DModelTaskModeSet(ghost->omObj1->model[0], 0);
    Hu3DModelRemakeStatic(ghost->omObj1->model[0]);
    MBDModelTempAllocFree(ghost);
    MBDModelDispOff(ghost);
    if (arg5 == 2) {
        shadow = MBDModelCreate(0x56, 0);
        MBDModelTempAllocFree(shadow);
        MBDModelDispOff(shadow);
    }
    MBDPartnerMotionLoad(1);
    MBDMotionSet(arg2, 0, 2);
    duel04_AttackPosGet(arg2, arg3, player, &target, &start, 7.0f);
    duel04_CameraStop();
    duel04_PosMoveFaster(arg3, player, arg4, 3.0f);
    HuPrcChildLink(process, MBDPosMoveCreate(&arg2->coords, &target, &arg2->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &arg2->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&target, &ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, &target, &ghost->coords, 3.0f));
    HuPrcChildWait();
    MBDModelDispOff(ghost);
    if (arg5 == 2) {
        HuVecCopy3F(&shadow->coords, &arg2->coords);
        MBDModelDispOn(shadow);
        spin = MBDModelMtxSpinCreate(shadow, 0.0f, 30.0f, -1);
        MBDObjJumpStart(shadow, vy = 3.0f, grav = -0.375f);
        MBDModelDispOn(ghost);
        MBDObjJumpStart(ghost, vy, grav);
    }
    MBDPartnerMotionPlay(arg2, 0, 2);
    MBDObjJumpStart(arg2, arg5 + 1.0f, -(arg5 + 1.0f) / 8.0f);
    if (arg5 == 2) {
        for (i = 0; i < 8; i++) {
            MODEL_ROTY(arg2, i * 45.0f);
            HuPrcVSleep();
        }
        MODEL_ROTY(arg2, 0.0f);
    } else {
        HuPrcSleep(8);
    }
    arg2->velocity.z = 0.0f;
    MBDPartnerMotionPlay(arg2, 1, 0);
    if (arg5 == 2) {
        if (spin != NULL) {
            omDelPrcObj(spin);
        }
        MBDModelDispOff(shadow);
        MBDModelDispOff(ghost);
    }
    if (arg4 & 8) {
        duel04_PartnerHopCreate((s32)player, (s32)arg3, 0, 20);
    } else {
        HuPrcSleep(3);
        duel04_ModelShow(spark, &arg2->coords);
        HuAudFXPlay(0x25B);
        p = &mid;
        if (arg4 & 1) {
            HuVecAdd(p, &arg3->coords, &arg2->coords);
        } else {
            HuVecAdd(p, &player->player_obj->coords, &arg2->coords);
        }
        HuVecMulScalar(p, 0.5f, p);
        mid.y += arg2->velocity.x;
        duel04_ModelShow(spark, p);
        if (arg5 == 2) {
            MBDModelAnimCreate(0x4B, &mid, NULL, 2.0f);
        }
        MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
        if (arg4 & 1) {
            MBDCoinScatterCreate(arg3, mbdPartnerCoinGain, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
            HuAudFXPlay((mbdPartnerResultF & 8) ? 0x1CE : 0x1CD);
        }
        if (arg4 & 2) {
            MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
            if (!(arg4 & 1)) {
                HuAudFXPlay((mbdPartnerResultF & 1) ? 0x1CE : 0x1CD);
            }
        }
    }
    MBDModelMotionWait(arg2);
    arg2->velocity.z = -(arg5 + 1.0f) / 8.0f;
    MBDObjJumpWait(arg2);
    MBDVecDirGet((s32)&arg2->coords, (s32)&start, &arg2->rot);
    MBDMotionSet(arg2, 0, 2);
    HuPrcChildLink(process, MBDPosMoveCreate(&arg2->coords, &start, &arg2->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &arg2->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&start, &ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, &start, &ghost->coords, 3.0f));
    HuPrcChildWait();
    MBDMotionSet(arg2, -1, 2);
    MBDPartnerPosSet(arg0);
    MBDModelKill(spark);
    MBDModelKill(ghost);
    if (arg5 == 2) {
        MBDModelKill(shadow);
    }
    MBDStatusItemDispSetAll();
}

const char duel04_SparkleFile[] = "obj1";

void MBDModelHookSet(Object *, char *, s16);
// Toad partner's attack.
void duel04_ToadAttackExec(s32 arg0, s32 arg1, Object *arg2, Object *arg3, s32 arg4, s32 arg5) {
    Vec target;
    Vec start;
    GW_PLAYER *player = MBDGetPlayerStruct(arg1);
    Process *process = HuPrcCurrentGet();
    s32 hit[2] = { 0x54, 0x55 };
    s32 eff[2] = { 0x4E, 0x4A };
    Vec mid;
    Object *spark;
    Object *ghost;
    Object *hook;
    Vec *m;

    MBDPartnerMotionLoad(2);
    spark = duel04_PartnerModelCreate(hit[arg5 - 1]);
    ghost = MBDModelCreate(duel04_PartnerGhostModelTbl[arg5 * 4], 0);
    Hu3DModelTaskModeSet(ghost->omObj1->model[0], 0);
    Hu3DModelRemakeStatic(ghost->omObj1->model[0]);
    MBDModelTempAllocFree(ghost);
    MBDModelDispOff(ghost);
    hook = MBDModelCreate(0x3F, 0);
    MBDModelDispOff(hook);
    MBDModelHookSet(arg2, "item_hook", hook->omObj1->model[0]);
    MBDMotionSet(arg2, 0, 2);
    duel04_AttackPosGet(arg2, arg3, player, &target, &start, 6.0f);
    duel04_CameraStop();
    duel04_PosMoveFaster((s32)arg3, (void *)player, arg4, 3.0f);
    HuPrcChildLink(process, MBDPosMoveCreate(&arg2->coords, (s32)&target, &arg2->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &arg2->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&target, (void *)&ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&target, &ghost->coords, 3.0f));
    HuPrcChildWait();
    MBDModelDispOff(ghost);
    MBDModelDispOn(hook);
    if (arg5 == 2) {
        MBDPartnerMotionPlay(arg2, 0, 0);
        HuAudFXPlay(0x1D8);
        HuPrcSleep(6);
        Hu3DMotionAttrChange(arg2->omObj1->model[0], 0, 4);
        MBDModelMotionStartWait(arg2);
        MBDPartnerMotionPlay(arg2, 0, 0);
        HuAudFXPlay(0x1D8);
        HuPrcSleep(6);
        Hu3DMotionAttrChange(arg2->omObj1->model[0], 0, 4);
        MBDModelMotionStartWait(arg2);
    }
    MBDPartnerMotionPlay(arg2, 0, 0);
    HuAudFXPlay(0x1D8);
    if (arg4 & 8) {
        duel04_PartnerHopCreate((s32)player, (s32)arg3, 0, 20);
    } else {
        HuPrcSleep(9);
        HuAudFXPlay(0x1D7);
        if (arg5 == 2) {
            HuAudFXPlay(0x1F2);
        }
        m = &mid;
        do {
            if (arg4 & 1) {
                HuVecAdd(m, &arg3->coords, &arg2->coords);
            } else {
                HuVecAdd(m, &player->player_obj->coords, &arg2->coords);
            }
            HuVecMulScalar(m, 0.5f, m);
            MBDModelFaceCamera(spark);
            duel04_ModelShow(spark, m);
        } while (0);
        MBDModelAnimCreate(eff[arg5 - 1], &mid, NULL, 2.0f);
        MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
        if (arg4 & 1) {
            MBDCoinScatterCreate(arg3, mbdPartnerCoinGain, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
        }
        if (arg4 & 2) {
            MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
        }
    }
    MBDModelMotionWait(arg2);
    MBDModelDispOff(hook);
    MBDVecDirGet((s32)&arg2->coords, (s32)&start, (void *)&arg2->rot);
    MBDMotionSet(arg2, 0, 2);
    HuPrcChildLink(process, MBDPosMoveCreate(&arg2->coords, (s32)&start, &arg2->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &arg2->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&start, (void *)&ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&start, &ghost->coords, 3.0f));
    HuPrcChildWait();
    MBDMotionSet(arg2, -1, 2);
    MBDPartnerPosSet(arg0);
    MBDModelKill(hook);
    MBDModelKill(spark);
    MBDModelKill(ghost);
    MBDStatusItemDispSetAll();
}

void MBDBackTPLvlSet(s32);
// Bob-omb partner's attack.
void duel04_BobOmbAttackExec(s32 arg0, s32 arg1, Object *arg2, Object *arg3, s32 arg4, s32 arg5) {
    Vec target;
    Vec off;
    s32 eff[2];
    Vec mid;
    GW_PLAYER *player = MBDGetPlayerStruct(arg1);
    Process *process = HuPrcCurrentGet();
    Object *flash = NULL;
    Object *spark;
    Object *ghost;
    Object *old;
    f32 angle;

    eff[0] = 0x4F;
    eff[1] = 0x52;
    spark = duel04_PartnerModelCreate(eff[arg5 - 1]);
    HuVecCopyXYZ(&spark->scale, 2.0f, 2.0f, 2.0f);
    if (arg5 == 2) {
        HuPrcVSleep();
        flash = duel04_PartnerModelCreate(0x5B);
        HuPrcVSleep();
    }
    ghost = MBDModelCreate(duel04_PartnerGhostModelTbl[arg5 * 4], 0);
    Hu3DModelTaskModeSet(ghost->omObj1->model[0], 0);
    Hu3DModelRemakeStatic(ghost->omObj1->model[0]);
    MBDModelTempAllocFree(ghost);
    MBDModelDispOff(ghost);
    MBDPartnerMotionLoad(3);
    if (arg5 == 2) {
        MBDModelDispOff(arg2);
        old = arg2;
        arg2 = MBDModelCreate(0x27, 0);
        HuVecCopy3F(&arg2->coords, &old->coords);
        HuVecCopy3F(&arg2->rot, &old->rot);
    }
    MBDPartnerMotionPlayShift(arg2, 0, 0, 5, 2);
    HuAudFXPlay(0x1DC);
    HuPrcSleep(20);
    duel04_CameraStop();
    duel04_PosMoveFaster((s32)arg3, (void *)player, arg4, 2.0f);
    if (arg3 != NULL) {
        HuVecCopy3F(&target, &arg3->coords);
        MBDVecDirGet((s32)&arg2->coords, (s32)&target, (void *)&arg2->rot);
        angle = MBDVecAngleGet(&arg2->rot) + 180.0f;
        off.x = sindf(angle) * 9.0f;
        off.y = 0.0f;
        off.z = cosdf(angle) * 9.0f;
        HuVecAdd(&target, &target, &off);
        HuPrcChildLink(process, MBDPosMoveCreate(&arg2->coords, (s32)&target, &arg2->coords, 2.0f));
        MBDModelDispOn(ghost);
        Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
        HuVecCopy3F(&ghost->coords, &arg2->coords);
        MBDVecDirGet((s32)&ghost->coords, (s32)&target, (void *)&ghost->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&target, &ghost->coords, 2.0f));
        HuPrcChildWait();
        MBDModelDispOff(ghost);
        HuAudFXPlay(0x256);
        HuVecCopy3F(&target, &player->player_obj->coords);
        MBDVecDirGet((s32)&arg2->coords, (s32)&target, (void *)&arg2->rot);
        MBDObjJumpStart(arg2, 7.5f, -0.825f);
        HuPrcChildLink(process, ((Process * (*)(Vec *, Vec *, Vec *, s32)) MBDPlayerPosMoveCreate)(&arg2->coords, &target, &arg2->coords, 15));
        HuPrcChildWait();
    } else {
        HuVecCopy3F(&target, &player->player_obj->coords);
        MBDVecDirGet((s32)&arg2->coords, (s32)&target, (void *)&arg2->rot);
        angle = MBDVecAngleGet(&arg2->rot) + 180.0f;
        off.x = sindf(angle) * 6.0f / 2.0f;
        off.y = 0.0f;
        off.z = cosdf(angle) * 6.0f / 2.0f;
        HuVecAdd(&target, &target, &off);
        HuPrcChildLink(process, MBDPosMoveCreate(&arg2->coords, (s32)&target, &arg2->coords, 2.0f));
        MBDModelDispOn(ghost);
        Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
        HuVecCopy3F(&ghost->coords, &arg2->coords);
        MBDVecDirGet((s32)&ghost->coords, (s32)&target, (void *)&ghost->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&target, &ghost->coords, 2.0f));
        HuAudFXPlay(0x256);
        HuPrcChildWait();
        MBDModelDispOff(ghost);
    }
    MBDModelDispOff(arg2);
    arg2->coords.y += arg2->velocity.x;
    HuVecAdd(&mid, &player->player_obj->coords, &arg2->coords);
    HuVecMulScalar(&mid, 0.5f, &mid);
    if (arg5 == 2) {
        duel04_ModelShow(flash, &arg2->coords);
        Hu3DMotionSpeedSet(flash->omObj1->model[0], 2.0f);
        MBDBackTPLvlSet(0xFF);
        HuPrcVSleep();
        MBDBackTPLvlSet(0x40);
        HuPrcVSleep();
        MBDBackTPLvlSet(0xFF);
        HuPrcVSleep();
        duel04_ModelShow(spark, &mid);
        MBDBackTPLvlSet(0x40);
        HuPrcVSleep();
    }
    if (arg5 == 1) {
        duel04_ModelShow(spark, &mid);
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
    if (arg5 == 2) {
        MBDModelKill(arg2);
        MBDModelKill(flash);
    }
    MBDModelKill(ghost);
    MBDModelKill(spark);
    MBDStatusItemDispSetAll();
}

// Whomp partner's attack.
void duel04_WhompAttackExec(s32 arg0, s32 arg1, Object *arg2, s32 arg3, s32 arg4, s32 arg5) {
    MBDPartnerMotionLoad(5);
    if (arg5 == 2) {
        HuAudFXPlay(0x25D);
        MBDPartnerMotionPlay(arg2, 0, 0);
        MBDModelMotionWait(arg2);
    }
    HuAudFXPlay(0x25D);
    MBDPartnerMotionPlay(arg2, 0, 0);
    MBDModelMotionWait(arg2);
    MBDMotionSet(arg2, -1, 2);
    MBDPartnerPosSet(arg0);
    MBDStatusItemDispSetAll();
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

// Thwomp partner's attack.
void duel04_ThwompAttackExec(s32 arg0, s32 arg1, Object *arg2, Object *arg3, s32 arg4, s32 arg5) {
    Vec target;
    Vec start;
    Vec diff;
    GW_PLAYER *player = MBDGetPlayerStruct(arg1);
    Process *process = HuPrcCurrentGet();
    s32 effect = -1;
    Object *obj;
    Object *dust;
    s32 i;
    f32 vel;
    f32 scale;
    f32 angle;

    if (arg3 == NULL) {
        HuPrcSleep(20);
        return;
    }
    obj = duel04_PartnerModelCreate(0x55);
    duel04_AttackPosGet(arg2, arg3, player, &target, &start, 9.0f);
    for (vel = 0.0f; vel <= 20.0f; vel += 2.0f) {
        arg2->velocity.x = vel;
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    duel04_CameraStop();
    duel04_PosMoveFaster(arg3, player, arg4, 3.0f);
    MODEL_ROTX(arg2, 20.0f);
    HuVecSubtract(&diff, &target, &arg2->coords);
    HuPrcChildLink(process, EBF2C4(&arg2->coords, &target, &arg2->coords, 10));
    for (i = 20; i > 0; i--) {
        MODEL_ROTX(arg2, i);
        HuPrcVSleep();
    }
    MODEL_ROTX(arg2, 0.0f);
    HuPrcSleep(5);
    for (vel = 20.0f; vel >= 0.0f; vel -= 10.0f) {
        arg2->velocity.x = vel;
        HuPrcVSleep();
    }
    MBDModelBurstPlainCreate(0x5A, 1, &arg2->coords, 1.0f, 0);
    HuAudFXPlay(0x1E7);
    HuAudFXPlay(0x1E8);
    HuPrcSleep(10);
    if (arg3 != NULL) {
        HuPrcSleep(10);
        for (vel = 0.0f; vel <= 24.0f; vel += 2.0f) {
            arg2->velocity.x = vel;
            HuPrcVSleep();
        }
        HuVecCopy3F(&target, &arg3->coords);
        HuPrcChildLink(process, MBDPosMoveCreate(&arg2->coords, &target, &arg2->coords, 3.0f));
        HuPrcChildWait();
        HuPrcSleep(10);
        if (arg4 & 8) {
            if (arg5 == 1) {
                duel04_PartnerHopCreate((s32)player, (s32)arg3, 0, 0x37);
            } else {
                duel04_PartnerHopCreate((s32)player, (s32)arg3, 0, 0x78);
            }
            for (vel = 24.0f; vel >= 0.0f; vel -= 8.0f) {
                arg2->velocity.x = vel;
                HuPrcVSleep();
            }
            if (arg5 == 1) {
                HuAudFXPlay(0x1E7);
                HuAudFXPlay(0x1E8);
            } else {
                HuAudFXPlay(0x1E9);
            }
            MBDModelBurstPlainCreate(0x5A, 1, &arg2->coords, 1.0f, 0);
        } else {
            for (vel = 24.0f; vel >= 0.0f; vel -= 8.0f) {
                scale = vel / 24.0f;
                arg2->velocity.x = vel;
                if (scale > 1.0f) {
                    scale = 1.0f;
                }
                if (scale < 0.1f) {
                    scale = 0.1f;
                }
                HuVecCopyXYZ(&arg3->scale, 1.0f, scale, 1.0f);
                HuPrcVSleep();
            }
            HuAudFXPlay((arg5 == 1) ? 0x1F3 : 0x1E9);
            HuVecCopyXYZ(&arg3->scale, 1.0f, 0.1f, 1.0f);
            duel04_PartnerModelSet(arg1, 2);
            if (arg5 == 1) {
                MBDModelFaceCamera(obj);
                duel04_ModelShow(obj, &arg3->coords);
                MBDModelAnimCreate(0x47, &arg3->coords, NULL, 1.0f);
            } else {
                dust = MBDModelCreate(0x5A, 0);
                MBDModelFadeKillCreate(dust);
                HuVecCopy3F(&dust->coords, &arg2->coords);
                effect = MBDPtclModelCreate(0xB0023, duel04_SparkleFile);
                MBDPtclModelPosSet(effect, &arg2->coords);
            }
        }
        if (arg5 == 1) {
            duel04_CameraMoveStart(10, 1);
            HuPrcSleep(40);
        } else {
            HuPrcChildLink(process, duel04_CameraMoveStart(5, 2));
            HuPrcChildWait();
            for (i = 0; i < 3; i++) {
                for (vel = 0.0f; vel < 9.0f; vel += 3.0f) {
                    arg2->velocity.x = vel;
                    HuPrcVSleep();
                }
                for (; vel >= 0.0f; vel -= 4.5f) {
                    arg2->velocity.x = vel;
                    HuPrcVSleep();
                }
                if (i == 2) {
                    HuAudFXPlay(0x1F3);
                    MBDModelFaceCamera(obj);
                    duel04_ModelShow(obj, &arg2->coords);
                    MBDModelAnimCreate(0x47, &arg2->coords, NULL, 1.0f);
                } else {
                    HuAudFXPlay(0x1E9);
                    dust = MBDModelCreate(0x5A, 0);
                    MBDModelFadeKillCreate(dust);
                    HuVecCopy3F(&dust->coords, &arg2->coords);
                }
                HuPrcChildLink(process, duel04_CameraMoveStart(5, 2));
                HuPrcChildWait();
            }
            angle = MBDVecAngleGet(&arg2->rot);
            for (i = 0; i < 30; i++) {
                arg2->rot.x = sindf(angle + sindf(i * 60) * (30 - i));
                arg2->rot.z = cosdf(angle + sindf(i * 60) * (30 - i));
                HuPrcVSleep();
            }
            arg2->rot.x = sindf(angle);
            arg2->rot.z = cosdf(angle);
            HuPrcSleep(10);
        }
    }
    for (vel = 0.0f; vel <= 24.0f; vel += 2.0f) {
        arg2->velocity.x = vel;
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    MODEL_ROTX(arg2, 20.0f);
    HuVecSubtract(&diff, &start, &arg2->coords);
    HuPrcChildLink(process, EBF2C4(&arg2->coords, &start, &arg2->coords, 20));
    for (i = 20; i > 0; i--) {
        MODEL_ROTX(arg2, i);
        HuPrcVSleep();
    }
    MODEL_ROTX(arg2, 0.0f);
    HuPrcSleep(5);
    for (vel = 24.0f; vel >= 0.0f; vel -= 6.0f) {
        arg2->velocity.x = vel;
        HuPrcVSleep();
    }
    HuAudFXPlay(0x1E7);
    HuAudFXPlay(0x1E8);
    MBDModelBurstPlainCreate(0x5A, 1, &arg2->coords, 1.0f, 0);
    MBDPartnerPosSet(arg0);
    if (arg3 != NULL && !(arg4 & 8)) {
        duel04_PartnerModelSet(arg1, 3);
        for (angle = 1.0f, i = 0; i < 1080; i += 54) {
            HuVecCopyXYZ(&arg3->scale, 1.0f, sindf(i) * angle + 1.0f, 1.0f);
            angle -= 0.025f;
            HuPrcVSleep();
        }
        HuVecCopyXYZ(&arg3->scale, 1.0f, 1.0f, 1.0f);
        MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
        MBDCoinScatterCreate(arg3, -1, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
    }
    MBDModelKill(obj);
    if (effect != -1) {
        while (MBDModelMotionDoneCheck(effect) == 0) {
            HuPrcVSleep();
        }
        MBDPtclModelKill(effect);
    }
}

extern s32 mbdPartnerAttackedF;
// Move Boo during its attack.
void duel04_BooMoveExec(s32 arg0, s32 arg1, Object *arg2, Object *arg3, s32 arg4, s32 arg5) {
    Vec target;
    Vec start;
    Vec diff;
    Vec pos;
    GW_PLAYER *player = MBDGetPlayerStruct(arg1);
    Process *process = HuPrcCurrentGet();
    s32 n;
    s32 i;
    f32 s;

    HuAudFXPlay(0x1F4);
    MBDMotionSet(arg2, 0, 2);
    duel04_AttackPosGet(arg2, arg3, player, &target, &start, 0.0f);
    HuVecSubtract(&diff, &arg2->coords, &target);
    duel04_CameraStop();
    duel04_PosMoveFaster((s32)arg3, (void *)player, arg4, 3.0f);
    target.y -= 5.0f;
    HuPrcChildLink(process, MBDPosMoveCreate(&arg2->coords, (s32)&target, &arg2->coords, 3.0f));
    n = HuVecGetLength3F(&diff) / 3.0f;
    arg2->flags |= 1;
    if (arg4 & 8) {
        duel04_PartnerHopCreate((s32)player, (s32)arg3, HuVecGetLength3F(&diff) / 3.0f, 20);
        for (i = 0; i < n; i++) {
            Hu3DModelTPLvlSet(arg2->omObj1->model[0], 255 - i * 128 / n);
            s = 2.0f * i / n + 1.0f;
            HuVecCopyXYZ(&arg2->scale, s, s, s);
            HuPrcVSleep();
        }
        for (i = 128; i >= 0; i -= 10) {
            Hu3DModelTPLvlSet(arg2->omObj1->model[0], i);
            HuPrcVSleep();
        }
        Hu3DModelTPLvlSet(arg2->omObj1->model[0], 0);
    } else {
        for (i = 0; i < n; i++) {
            Hu3DModelTPLvlSet(arg2->omObj1->model[0], 255 - i * 128 / 10);
            s = 2.0f * i / n + 1.0f;
            HuVecCopyXYZ(&arg2->scale, s, s, s);
            HuPrcVSleep();
        }
        HuVecCopy3F(&pos, &arg2->coords);
        pos.y += 10.0f;
        MBDModelAnimCreate(0x44, &pos, NULL, 1.0f);
        HuPrcSleep(10);
        MBDModelAnimCreate(0x44, &pos, NULL, 1.0f);
        HuPrcSleep(12);
        for (i = 128; i >= 0; i -= 10) {
            Hu3DModelTPLvlSet(arg2->omObj1->model[0], i);
            HuPrcVSleep();
        }
        Hu3DModelTPLvlSet(arg2->omObj1->model[0], 0);
        MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
        if (arg4 & 1) {
            MBDCoinScatterCreate(arg3, mbdPartnerCoinGain, 1, mbdPartnerAttackedF & 8, mbdPartnerResultId2);
        }
        if (arg4 & 2) {
            MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerAttackedF & 1, -1);
        }
    }
    if (!(mbdPartnerResultF & 0x10)) {
        MBDPartnerPosSet(arg0);
        HuVecCopyXYZ(&arg2->scale, 1.0f, 1.0f, 1.0f);
        for (i = 0; i < 256; i += 10) {
            Hu3DModelTPLvlSet(arg2->omObj1->model[0], i);
            HuPrcVSleep();
        }
        Hu3DModelTPLvlSet(arg2->omObj1->model[0], 255);
    }
}

#define SHARED_POS (*(Vec *)&mbdSavedPlayerPos)
#define SET_ALPHA(o, a)                                         \
    Hu3DModelTPLvlSet((o)->omObj1->model[0], alpha = (u8)(a)); \
    Hu3DModelTPLvlSet((o)->omObj2->model[0], alpha)
#define EBF2C4 ((Process * (*)(Vec *, Vec *, Vec *, s32)) MBDPlayerPosMoveCreate)
#define F06260P ((Process * (*)(Object *, GW_PLAYER *, s32, f32)) duel04_PosMoveFaster)

// Boo partner's attack.
void duel04_BooAttackExec(s32 arg0, s32 arg1, Object *arg2, Object *arg3, s32 arg4, s32 arg5) {
    Vec back;
    Vec start;
    Vec target;
    Vec rot;
    Vec mid;
    Vec *p;
    GW_PLAYER *player = MBDGetPlayerStruct(arg1);
    Process *process = HuPrcCurrentGet();
    s32 sound = -1;
    s32 i;
    s32 alpha;
    f32 base;
    s32 angle;

    if (arg5 & 0x10) {
        duel04_BooMoveExec(arg0, arg1, arg2, arg3, arg4, 1);
        return;
    }
    arg5 &= ~0x10;
    MBDMotionSet(arg2, 0, 2);
    duel04_AttackPosGet(arg2, arg3, player, &target, &start, 6.0f);
    duel04_AttackPosGet(arg2, arg3, player, &back, &start, 8.0f);
    duel04_CameraStop();
    for (i = 0; i < 10; i++) {
        SET_ALPHA(arg2, ~(i * 255 / 10));
        HuPrcVSleep();
    }
    Hu3DModelTPLvlSet(arg2->omObj1->model[0], 0);
    Hu3DModelTPLvlSet(arg2->omObj2->model[0], 0);
    HuPrcChildLink(process, F06260P(arg3, player, arg4, 3.0f));
    HuPrcChildWait();
    if (arg5 == 2) {
        sound = HuAudFXPlay(0x1DF);
        MBDVecDirGet((s32)&mbdSavedPlayerPos, (s32)&arg2->coords, &rot);
        base = MBDVecAngleGet(&rot);
        angle = base + 90.0f;
        HuVecCopyXYZ(&arg2->coords, SHARED_POS.x + sindf(angle) * 8.0f, SHARED_POS.y, SHARED_POS.z + cosdf(angle) * 8.0f);
        MBDVecDirGet((s32)&arg2->coords, (s32)&mbdSavedPlayerPos, &arg2->rot);
        for (i = 0; i <= 128; i += 20) {
            SET_ALPHA(arg2, i);
            HuPrcVSleep();
        }
        HuAudFXPlay(0x257);
        for (i = 128; i >= 0; i -= 20) {
            SET_ALPHA(arg2, i);
            HuPrcVSleep();
        }
        Hu3DModelTPLvlSet(arg2->omObj1->model[0], 0);
        Hu3DModelTPLvlSet(arg2->omObj2->model[0], 0);
        HuPrcVSleep();
        angle = base + -90.0f;
        HuVecCopyXYZ(&arg2->coords, SHARED_POS.x + sindf(angle) * 8.0f, SHARED_POS.y, SHARED_POS.z + cosdf(angle) * 8.0f);
        MBDVecDirGet((s32)&arg2->coords, (s32)&mbdSavedPlayerPos, &arg2->rot);
        for (i = 0; i <= 128; i += 20) {
            SET_ALPHA(arg2, i);
            HuPrcVSleep();
        }
        HuAudFXPlay(0x257);
        for (i = 128; i >= 0; i -= 20) {
            SET_ALPHA(arg2, i);
            HuPrcVSleep();
        }
        Hu3DModelTPLvlSet(arg2->omObj1->model[0], 0);
        Hu3DModelTPLvlSet(arg2->omObj2->model[0], 0);
        HuPrcVSleep();
    }
    HuVecCopy3F(&arg2->coords, &back);
    MBDVecDirGet((s32)&arg2->coords, (s32)&mbdSavedPlayerPos, &arg2->rot);
    for (i = 0; i < 255; i += 10) {
        SET_ALPHA(arg2, i);
        HuPrcVSleep();
        if (i == 160) {
            if (sound != -1) {
                HuAudFXStop((s16)sound);
            }
            HuAudFXPlay(0x257);
        }
    }
    Hu3DModelTPLvlSet(arg2->omObj1->model[0], 255);
    Hu3DModelTPLvlSet(arg2->omObj2->model[0], 255);
    HuPrcSleep((arg5 == 1) ? 10 : 3);
    HuPrcChildLink(process, EBF2C4(&arg2->coords, &target, &arg2->coords, 3));
    if (arg4 & 8) {
        if (arg5 == 1) {
            duel04_PartnerHopCreate((s32)player, (s32)arg3, 0, 20);
        } else {
            duel04_PartnerHopCreate((s32)player, (s32)arg3, 0, 40);
        }
        HuPrcChildWait();
        if (arg5 == 2) {
            HuPrcChildLink(process, EBF2C4(&arg2->coords, &back, &arg2->coords, 10));
            HuPrcChildWait();
            HuPrcSleep(5);
            HuPrcChildLink(process, EBF2C4(&arg2->coords, &target, &arg2->coords, 3));
            HuPrcChildWait();
        }
    } else {
        HuPrcChildWait();
        p = &mid;
        if (arg4 & 1) {
            HuVecAdd(p, &arg3->coords, &arg2->coords);
        } else {
            HuVecAdd(p, &player->player_obj->coords, &arg2->coords);
        }
        HuVecMulScalar(p, 0.5f, p);
        mid.y += 3.0f;
        MBDModelAnimCreate(0x59, &mid, NULL, 1.0f);
        HuAudFXPlay(0x1E0);
        if (arg5 == 2) {
            HuPrcChildLink(process, EBF2C4(&arg2->coords, &back, &arg2->coords, 10));
            HuPrcChildWait();
            HuPrcSleep(5);
            HuPrcChildLink(process, EBF2C4(&arg2->coords, &target, &arg2->coords, 3));
            HuPrcChildWait();
            MBDModelAnimCreate(0x59, &mid, NULL, 1.0f);
            HuAudFXPlay(0x1E0);
        }
        MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
        if (arg4 & 1) {
            MBDCoinScatterCreate(arg3, mbdPartnerCoinGain, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
            HuAudFXPlay((mbdPartnerResultF & 8) ? 0x1CE : 0x1CD);
        }
        if (arg4 & 2) {
            MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
            if (!(arg4 & 1)) {
                HuAudFXPlay((mbdPartnerResultF & 1) ? 0x1CE : 0x1CD);
            }
        }
    }
    HuPrcChildLink(process, EBF2C4(&arg2->coords, &back, &arg2->coords, 10));
    HuPrcChildWait();
    for (i = 0; i < 10; i++) {
        SET_ALPHA(arg2, ~(i * 255 / 10));
        HuPrcVSleep();
    }
    Hu3DModelTPLvlSet(arg2->omObj1->model[0], 0);
    Hu3DModelTPLvlSet(arg2->omObj2->model[0], 0);
    MBDPartnerPosSet(arg0);
    for (i = 0; i < 256; i += 10) {
        SET_ALPHA(arg2, i);
        HuPrcVSleep();
    }
    Hu3DModelTPLvlSet(arg2->omObj1->model[0], 255);
    Hu3DModelTPLvlSet(arg2->omObj2->model[0], 255);
}

#define EBF2C4 ((Process * (*)(Vec *, Vec *, Vec *, s32)) MBDPlayerPosMoveCreate)
#define F062C0 ((void (*)(Object *, GW_PLAYER *, s32, s32))duel04_PosTurnMove)

// Mr. Blizzard partner's attack.
void duel04_MrBlizzardAttackExec(s32 arg0, s32 arg1, Object *arg2, Object *arg3, s32 arg4, s32 arg5) {
    Vec target;
    Vec rnd;
    Object *bits[16];
    Vec hit;
    Vec from;
    Vec dir;
    GW_PLAYER *player = MBDGetPlayerStruct(arg1);
    Process *process = HuPrcCurrentGet();
    Object *spark2 = NULL;
    Object *spark;
    Object *ball;
    s32 i;
    s32 n;
    Vec *p;

    MBDPartnerMotionLoad(10);
    if (arg5 == 2) {
        spark2 = duel04_PartnerModelCreate(0x51);
        HuVecCopyXYZ(&spark2->scale, 2.0f, 2.0f, 2.0f);
        HuPrcVSleep();
    }
    spark = duel04_PartnerModelCreate(0x4C);
    HuVecCopyXYZ(&spark->scale, 2.0f, 2.0f, 2.0f);
    HuPrcVSleep();
    if (arg3 != NULL) {
        HuVecCopy3F(&target, &arg3->coords);
    } else {
        HuVecCopy3F(&target, &player->player_obj->coords);
    }
    MBDVecDirGet((s32)&arg2->coords, (s32)&target, &arg2->rot);
    ball = MBDModelCreate(0x57, 0);
    MBDModelDispOff(ball);
    HuVecCopy3F(&ball->coords, &arg2->coords);
    ball->coords.y += 5.0f;
    target.y += 5.0f;
    if (arg5 == 2) {
        HuVecCopyXYZ(&ball->scale, 2.0f, 2.0f, 2.0f);
        for (i = 0; i < 16; i++) {
            bits[i] = MBDModelLinkCreate(ball);
            HuVecCopy3F(&bits[i]->coords, &ball->coords);
            MBDModelDispOff(bits[i]);
            HuVecCopyXYZ(&bits[i]->scale, 0.5f, 0.5f, 0.5f);
        }
    }
    MBDPartnerMotionPlay(arg2, 0, 0);
    HuPrcSleep(20);
    MBDModelDispOn(ball);
    MBDObjJumpStart(ball, 3.0f, -0.18f);
    HuPrcChildLink(process, EBF2C4(&ball->coords, &target, &ball->coords, 30));
    if (arg5 == 2) {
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
    duel04_CameraStop();
    F062C0(arg3, player, arg4, 30);
    if (arg4 & 8) {
        HuVecCopy3F(&hit, &arg3->coords);
        hit.y += 5.0f;
        duel04_PartnerHopCreate((s32)player, (s32)arg3, 25, 40);
        if (arg5 == 1) {
            HuPrcSleep(32);
        } else {
            HuPrcSleep(20);
            MBDModelDispOff(ball);
            HuVecCopy3F(&from, &ball->coords);
            from.y += ball->velocity.x;
            HuVecSubtract(&dir, &arg3->coords, &from);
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
        duel04_ModelShow(spark, &hit);
        if (arg5 == 2) {
            duel04_ModelShow(spark2, &hit);
        }
    } else {
        if (arg5 != 1) {
            HuPrcSleep(20);
            MBDModelDispOff(ball);
            HuVecCopy3F(&hit, &ball->coords);
            hit.y += ball->velocity.x;
            if (arg4 & 1) {
                p = &dir;
                HuVecSubtract(p, &arg3->coords, &hit);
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
        if (arg4 & 1) {
            HuVecCopy3F(&hit, &arg3->coords);
        } else {
            HuVecCopy3F(&hit, &player->player_obj->coords);
        }
        hit.y += 5.0f;
        duel04_ModelShow(spark, &hit);
        if (arg5 == 2) {
            duel04_ModelShow(spark2, &hit);
        }
        MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
        if (arg4 & 1) {
            MBDCoinScatterCreate(arg3, mbdPartnerCoinGain, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
            HuAudFXPlay((mbdPartnerResultF & 8) ? 0x1CE : 0x1CD);
        }
        if (arg4 & 2) {
            MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
            if (!(arg4 & 1)) {
                HuAudFXPlay((mbdPartnerResultF & 1) ? 0x1CE : 0x1CD);
            }
        }
    }
    if (arg5 == 2) {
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
    MBDMotionSet(arg2, -1, 2);
    MBDPartnerPosSet(arg0);
    HuPrcSleep(30);
    MBDModelKill(spark);
    if (arg5 == 2) {
        MBDModelKill(spark2);
    }
    MBDStatusItemDispSetAll();
}

extern char duel04_MapModelFiles[];

// Smoke effect as something appears.
void duel04_SmokeAppearExec(Object *arg0, s32 arg1) {
    Object *model;
    f32 scale;
    f32 angle;

    if (arg1 != 0) {
        duel04_BankModel = MBDModelCreate(8, (s32)duel04_MapModelFiles);
        MBDModelTempAllocFree(duel04_BankModel);
        MBDModelDispOff(duel04_BankModel);
    } else {
        HuPrcSleep(3);
    }
    model = MBDModelCreate(0x21, 0);
    Hu3DModelAttrChange(model->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(model->omObj1->model[0], 0x800);
    Hu3DModelRemakeStatic(model->omObj1->model[0]);
    HuVecCopy3F(&model->coords, &arg0->coords);
    model->coords.y += 5.0f;
    HuAudFXPlay(0x1E3);

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale = (f32)((f64)scale + 1.0)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    if (arg1 != 0) {
        HuVecCopy3F(&duel04_BankModel->coords, &arg0->coords);
        HuVecCopy3F(&duel04_BankModel->rot, &arg0->rot);
        MBDModelDispOn(duel04_BankModel);
        MBDModelDispOff(arg0);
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
void duel04_SmokeVanishExec(Object *arg0) {
    Object *model;
    f32 scale;
    f32 angle;

    model = MBDModelCreate(0x21, 0);
    Hu3DModelAttrChange(model->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(model->omObj1->model[0], 0x800);
    Hu3DModelRemakeStatic(model->omObj1->model[0]);
    HuVecCopy3F(&model->coords, &duel04_BankModel->coords);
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

    HuVecCopy3F(&arg0->coords, &duel04_BankModel->coords);
    HuVecCopy3F(&arg0->rot, &duel04_BankModel->rot);
    MBDModelKill(duel04_BankModel);
    MBDModelDispOn(arg0);
    arg0->flags &= 0xFFFE;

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
void duel04_PieceEmit(omObjData *);
typedef struct SprModelEntry {
    /* 0x00 */ u16 model;
    /* 0x02 */ u8 pad[0x22];
} SprModelEntry;
extern SprModelEntry *D_800CBB60_main;
s16 HmfSprModelLink(s16, s32);
void HmfSprAlphaSet(s16, s32);
void HmfSprColorSet(s16, s32, s32, s32);
// Create the pieces of a particle effect.
void duel04_PieceCreate(void) {
    DuelSmokeWork *w;
    void *data;
    s32 i;

    HmfSprInit(0x1A);
    duel04_PieceObj = omAddObj(500, 0, 0, -1, duel04_PieceEmit);
    w = duel04_PieceObj->data = HuMemAllocTag(sizeof(DuelSmokeWork), 0x7918);
    data = DataRead(0xB0047);
    for (i = 0; i < 16; i++) {
        if (i == 0) {
            w->sfx[i] = HmfSprModelCreate(data, 0x1A0D, 8);
        } else {
            w->sfx[i] = HmfSprModelLink(w->sfx[0], 8);
        }
        HmfSprAttrChange(w->sfx[i], 6, 0x180);
        w->model[i] = D_800CBB60_main[w->sfx[i]].model;
        HmfSprColorSet(w->sfx[i], 0xFF, 0x40, 8);
        HmfSprAlphaSet(w->sfx[i], 200);
        Hu3DModelObjAllAttrChange(w->model[i], 0x70000000, 0x70000000);
    }
    DataClose(data);
    for (i = 0; i < 16; i++) {
        w->active[i] = 0;
    }
    duel04_PieceObj->work[0] = 0;
    w->delay = 0;
}

void HmfSprAttrChange(s16, s32, s32);
void HmfSprRestart(s16);
void MBDVecNormalize(Vec *);
// Move the pieces and start new ones.
void duel04_PieceEmit(omObjData *obj) {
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
                w->vel[i].x = duel04_BankModel->rot.x;
                w->vel[i].y = -0.8f;
                w->vel[i].z = duel04_BankModel->rot.z;
                MBDVecNormalize(&w->vel[i]);
                w->vel[i].x = 2.0f * w->vel[i].x;
                w->vel[i].y = 2.0f * w->vel[i].y;
                w->vel[i].z = 2.0f * w->vel[i].z;
                w->pos[i].x = duel04_BankModel->rot.x * 10.0f + duel04_BankModel->coords.x;
                w->pos[i].z = duel04_BankModel->rot.z * 10.0f + duel04_BankModel->coords.z;
                w->pos[i].y = duel04_BankModel->coords.y + 6.0f;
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
s32 duel04_PieceActiveCheck(void) {
    DuelObjWork *work = duel04_PieceObj->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (work->unk_180[i] != 0) {
            return 1;
        }
    }
    return 0;
}

// Remove the pieces.
void duel04_PieceKill(void) {
    DuelObjWork *work = duel04_PieceObj->data;
    s32 i;

    for (i = 0; i < 16; i++) {
        HmfSprKill(work->unk_1A0[i]);
    }
    omDelObj(duel04_PieceObj);
    HmfSprClose();
}

// Show all the pieces.
void duel04_PieceDispOn(void) {
    duel04_PieceObj->work[0] = 1;
}

// Hide all the pieces.
void duel04_PieceDispOff(void) {
    duel04_PieceObj->work[0] = 0;
}

// Baby Bowser partner's attack.
void duel04_BabyBowserAttackExec(s32 arg0, s32 arg1, Object *arg2, Object *arg3, s32 arg4, s32 arg5) {
    Vec target;
    Vec pos;
    Vec off;
    Vec rot;
    Vec mid;
    GW_PLAYER *player = MBDGetPlayerStruct(arg1);
    Process *process = HuPrcCurrentGet();
    s32 effect = -1;
    Object *ghost;
    f32 ang;
    Vec *p;

    MBDPartnerMotionLoad(11);
    if (arg4 != 0) {
        ghost = MBDModelCreate(duel04_PartnerGhostModelTbl[arg5 * 4], 0);
        Hu3DModelTaskModeSet(ghost->omObj1->model[0], 0);
        Hu3DModelRemakeStatic(ghost->omObj1->model[0]);
        MBDModelTempAllocFree(ghost);
        MBDModelDispOff(ghost);
        MBDPartnerMotionPlay(arg2, 0, 0);
        MBDModelMotionWait(arg2);
        duel04_SmokeAppearExec(arg2, 1);
        HuAudFXPlay(0x29C);
        MBDMotionSet(duel04_BankModel, 0, 2);
        HuVecCopy3F(&pos, &duel04_BankModel->coords);
        HuVecCopy3F(&rot, &duel04_BankModel->rot);
        if (arg3 != NULL) {
            HuVecCopy3F(&target, &arg3->coords);
        } else {
            HuVecCopy3F(&target, &player->player_obj->coords);
        }
        MBDVecDirGet((s32)&duel04_BankModel->coords, (s32)&target, &duel04_BankModel->rot);
        ang = MBDVecAngleGet(&duel04_BankModel->rot) + 180.0f;
        if (arg5 == 1) {
            off.x = sindf(ang) * 6.0f * 2.5f;
            off.y = 0.0f;
            off.z = cosdf(ang) * 6.0f * 2.5f;
        } else {
            off.x = sindf(ang) * 6.0f * 3.0f;
            off.y = 0.0f;
            off.z = cosdf(ang) * 6.0f * 3.0f;
        }
        HuVecAdd(&target, &target, &off);
        HuPrcChildLink(process, MBDPosMoveCreate(&duel04_BankModel->coords, &target, &duel04_BankModel->coords, 0.5f));
        duel04_CameraStop();
        duel04_PosMoveFaster(arg3, player, arg4, 0.8f);
        MBDModelDispOn(ghost);
        Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
        HuVecCopy3F(&ghost->coords, &duel04_BankModel->coords);
        MBDVecDirGet((s32)&ghost->coords, (s32)&target, &ghost->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, &target, &ghost->coords, 0.5f));
        HuPrcChildWait();
        MBDModelDispOff(ghost);
        if (arg5 == 1) {
            MBDMotionSet(duel04_BankModel, 3, 0);
            if (arg4 & 8) {
                duel04_PartnerHopCreate((s32)player, (s32)arg3, 0, 50);
            } else {
                HuPrcSleep(8);
                p = &mid;
                if (arg4 & 1) {
                    HuVecAdd(p, &arg3->coords, &duel04_BankModel->coords);
                } else {
                    HuVecAdd(p, &player->player_obj->coords, &duel04_BankModel->coords);
                }
                HuVecMulScalar(p, 0.5f, p);
                mid.y += 5.0f;
                effect = MBDPtclModelCreate(0xB0025, duel04_SparkleFile);
                MBDPtclModelPosSet(effect, &mid);
                MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
                if (arg4 & 1) {
                    MBDCoinScatterCreate(arg3, mbdPartnerCoinGain, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
                    HuAudFXPlay((mbdPartnerResultF & 8) ? 0x1CE : 0x1CD);
                }
                if (arg4 & 2) {
                    MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
                    if (!(arg4 & 1)) {
                        HuAudFXPlay((mbdPartnerResultF & 1) ? 0x1CE : 0x1CD);
                    }
                }
            }
            MBDModelMotionWait(duel04_BankModel);
            MBDMotionSet(duel04_BankModel, -1, 2);
            HuPrcSleep(20);
        } else {
            MBDMotionSet(duel04_BankModel, 1, 0);
            HuPrcSleep(30);
            duel04_PieceCreate();
            duel04_PieceDispOn();
            HuAudFXPlay(0x1E4);
            if (arg4 & 8) {
                duel04_PartnerHopCreate((s32)player, (s32)arg3, 0, 50);
            }
            MBDModelMotionWait(duel04_BankModel);
            MBDMotionSet(duel04_BankModel, 2, 2);
            if (!(arg4 & 8)) {
                MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
                if (arg4 & 1) {
                    MBDCoinScatterCreate(arg3, mbdPartnerCoinGain, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
                }
                if (arg4 & 2) {
                    MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
                }
            }
            HuPrcSleep(30);
            duel04_PieceDispOff();
            while ((s16)duel04_PieceActiveCheck() != 0) {
                HuPrcVSleep();
            }
            MBDMotionShiftSet(duel04_BankModel, -1, 0, 5, 2);
            HuPrcSleep(10);
            duel04_PieceKill();
        }
        duel04_SmokeVanishExec(arg2);
        MBDVecDirGet((s32)&arg2->coords, (s32)&pos, &arg2->rot);
        MBDMotionSet(arg2, 0, 2);
        HuPrcChildLink(process, MBDPosMoveCreate(&arg2->coords, &pos, &arg2->coords, 3.0f));
        MBDModelDispOn(ghost);
        Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
        HuVecCopy3F(&ghost->coords, &arg2->coords);
        MBDVecDirGet((s32)&ghost->coords, (s32)&pos, &ghost->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, &pos, &ghost->coords, 3.0f));
        HuPrcChildWait();
        MBDMotionSet(arg2, -1, 2);
        MBDPartnerPosSet(arg0);
        MBDModelKill(ghost);
        if (arg5 == 1) {
            if (effect != -1) {
                while (MBDModelMotionDoneCheck(effect) == 0) {
                    HuPrcVSleep();
                }
                MBDPtclModelKill(effect);
            }
        }
    } else {
        MBDPartnerMotionPlay(arg2, 0, 0);
        MBDModelMotionWait(arg2);
        duel04_SmokeAppearExec(arg2, 0);
        HuAudFXPlay(0x2A0);
        duel04_CoinSprCreate(arg2);
        HuPrcSleep(10);
        MBDPartnerMotionPlay(arg2, 1, 0);
        MBDModelMotionWait(arg2);
        MBDMotionSet(arg2, -1, 2);
    }
    MBDStatusItemDispSetAll();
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

// Chain Chomp partner's attack.
void duel04_ChompAttackExec(s32 arg0, s32 arg1, Object *arg2, Object *arg3, s32 arg4, s32 arg5) {
    GW_PLAYER *player = MBDGetPlayerStruct(arg1);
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
    obj = MBDModelCreate(duel04_PartnerGhostModelTbl[arg5 * 4], 0);
    Hu3DModelTaskModeSet(obj->omObj1->model[0], 0);
    Hu3DModelRemakeStatic(obj->omObj1->model[0]);
    MBDModelTempAllocFree(obj);
    MBDModelDispOff(obj);
    HuVecCopy3F(&start, &arg2->coords);
    HuVecCopy3F(&target, &player->player_obj->coords);
    MBDVecDirGet((s32)&arg2->coords, (s32)&target, &arg2->rot);
    HuVecSubtract(&diff, &arg2->coords, &player->player_obj->coords);
    hit[0] = HuVecGetLength3F(&diff) / 7.0f - 1.0f;
    if (hit[0] < 0) {
        hit[0] = 0;
    }
    if (player->stats.partners.frontID != -1) {
        front = MBDGetPlayerPartnerRef(arg1, 0);
        frontNo = GwPlayer[arg1].stats.partners.frontID;
        HuVecSubtract(&diff, &arg2->coords, &front->coords);
        hit[1] = HuVecGetLength3F(&diff) / 7.0f - 1.0f;
        if (hit[1] < 0) {
            hit[1] = 0;
        }
    }
    if (player->stats.partners.backID != -1) {
        back = MBDGetPlayerPartnerRef(arg1, 1);
        backNo = GwPlayer[arg1].stats.partners.backID;
        HuVecSubtract(&diff, &arg2->coords, &back->coords);
        hit[2] = HuVecGetLength3F(&diff) / 7.0f - 1.0f;
        if (hit[2] < 0) {
            hit[2] = 0;
        }
    }
    duel04_CameraStop();
    duel04_PosMoveFaster(arg3, player, 0, 7.0f);
    if (arg5 == 1) {
        MBDPartnerMotionPlay(arg2, 0, 2);
        HuPrcChildLink(process, MBDPosMoveCreate(&arg2->coords, &target, &arg2->coords, 7.0f));
        MBDModelDispOn(obj);
        Hu3DMotionTimeSet(obj->omObj1->model[0], 0.0f);
        HuVecCopy3F(&obj->coords, &arg2->coords);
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
        HuPrcChildLink(process, MBDPosMoveCreate(&arg2->coords, &start, &arg2->coords, 3.0f));
        HuVecCopy3F(&obj->coords, &arg2->coords);
        MBDVecDirGet((s32)&obj->coords, (s32)&start, &obj->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&obj->coords, &start, &obj->coords, 3.0f));
        HuPrcChildWait();
        MBDMotionSet(arg2, -1, 2);
        MBDPartnerPosSet(arg0);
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
        HuPrcChildLink(process, MBDPosMoveCreate(&arg2->coords, &target, &arg2->coords, 7.0f));
        MBDModelDispOn(obj);
        Hu3DMotionTimeSet(obj->omObj1->model[0], 0.0f);
        HuVecCopy3F(&obj->coords, &arg2->coords);
        MBDVecDirGet((s32)&obj->coords, (s32)&target, &obj->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&obj->coords, &target, &obj->coords, 7.0f));
        HuPrcChildWait();
        MBDModelDispOff(obj);
        arg2->velocity.x = arg2->coords.y;
        arg2->coords.y = 0.0f;
        HuPrcSleep(10);
        HuAudFXPlay(0x1E6);
        for (i = 0; i < 20; i++) {
            size = i / 10.0f + 1.0f;
            HuVecCopyXYZ(&arg2->scale, size, size, size);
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
        MBDObjJumpStart(arg2, -1.0f, -2.0f);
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
        duel04_PartnerModelSet(arg1, 0);
        MBDObjJumpWait(arg2);
        HuAudFXPlay(0x1F0);
        HuPrcChildLink(process, duel04_CameraMoveStart(10, 1));
        HuPrcChildWait();
        HuPrcSleep(10);
        for (i = 20; i >= 0; i -= 2) {
            size = i / 10.0f + 1.0f;
            HuVecCopyXYZ(&arg2->scale, size, size, size);
            HuPrcVSleep();
        }
        HuPrcChildLink(process, MBDPosMoveCreate(&arg2->coords, &start, &arg2->coords, 3.0f));
        MBDModelDispOn(obj);
        Hu3DMotionTimeSet(obj->omObj1->model[0], 0.0f);
        HuVecCopy3F(&obj->coords, &arg2->coords);
        MBDVecDirGet((s32)&obj->coords, (s32)&start, &obj->rot);
        HuPrcChildLink(process, MBDPosMoveCreate(&obj->coords, &start, &obj->coords, 3.0f));
        HuPrcChildWait();
        MBDMotionSet(arg2, -1, 2);
        MBDPartnerPosSet(arg0);
        MBDModelKill(obj);
        duel04_PartnerModelSet(arg1, 1);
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
    if (arg4 & 0x20) {
        MBDCoinScatterCreate(player->player_obj, 4, 3, mbdPartnerResultF & 1, -1);
        if (front != NULL) {
            MBDCoinScatterCreate(front, 4, 1, mbdPartnerResultF & 2, frontNo);
        }
        if (back != NULL) {
            MBDCoinScatterCreate(back, 4, 1, mbdPartnerResultF & 4, backNo);
        }
    } else if (arg4 & 0x10) {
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
    MBDStatusItemDispSetAll();
}

#define F06260Q ((Process * (*)(s32, void *, s32, f32)) duel04_PosMoveFaster)
Process *MBDPosMoveLineCreate(Vec *, Vec *, Vec *, f32);
void MBDBackTPLvlSet(s32);
// Snifit partner's attack.
void duel04_SnifitAttackExec(s32 arg0, s32 arg1, Object *arg2, Object *arg3, s32 arg4, s32 arg5) {
    Vec target;
    Vec pos;
    GW_PLAYER *player = MBDGetPlayerStruct(arg1);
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
    if (arg5 == 2) {
        fx1 = duel04_PartnerModelCreate(0x4C);
        HuPrcVSleep();
        fx2 = duel04_PartnerModelCreate(0x53);
        HuPrcVSleep();
    }
    if (arg3 != 0) {
        HuVecCopy3F(&target, &arg3->coords);
    } else {
        HuVecCopy3F(&target, &player->player_obj->coords);
    }
    MBDVecDirGet((s32)(&arg2->coords), (s32)(&target), (void *)(&arg2->rot));
    bolt = MBDModelCreate(0x58, 0);
    MBDModelDispOff(bolt);
    HuPrcVSleep();
    if (arg5 == 2) {
        bolt2 = MBDModelCreate(0x53, 0);
        MBDModelDispOff(bolt2);
        HuPrcVSleep();
    }
    HuAudFXPlay(0x2A3);
    MBDPartnerMotionPlayShift(arg2, arg5 - 1, 0, 5, 2);
    t = 15;
    if (arg5 == 1) {
        i = 0;
        t = 7;
    }
    p = &bolt->coords;
    HuPrcSleep(t);
    MBDModelDispOn(bolt);
    HuVecCopy3F(p, &arg2->coords);
    bolt->velocity.x = 5.0f;
    MBDModelDispOff(bolt);
    duel04_CameraStop();
    MBDModelDispOn(bolt);
    HuPrcChildLink(process, MBDPosMoveLineCreate(p, &target, p, 4.0f));
    HuPrcChildLink(process, F06260Q((s32)arg3, (void *)player, arg4, 4.0f));
    HuVecCopy3F(&pos, &arg2->rot);
    MBDVecNormalize(&pos);
    HuVecMulScalar(&pos, 6.0f, &pos);
    HuVecAdd(&pos, &pos, p);
    pos.y += 5.0f;
    MBDModelAnimCreate(0x4E, &pos, 0, 0.5f);
    if (arg5 == 2) {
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
    if (arg4 & 8) {
        duel04_PartnerHopCreate((s32)player, (s32)arg3, 0, 20);
        HuPrcChildWait();
        MBDCameraFocusModeSet(3);
        MBDModelDispOff(bolt);
        if (arg5 == 2) {
            MBDModelDispOff(bolt2);
        }
    } else {
        HuPrcChildWait();
        MBDModelDispOff(bolt);
        if (arg5 == 2) {
            MBDModelDispOff(bolt2);
        }
        if (arg4 & 1) {
            HuVecCopy3F(&pos, &arg3->coords);
        } else {
            HuVecCopy3F(&pos, &player->player_obj->coords);
        }
        pos.y += bolt->velocity.x;
        if (arg5 == 1) {
            MBDModelAnimCreate(eff[0], &pos, 0, 2.0f);
        } else {
            duel04_ModelShow(fx1, &pos);
            HuVecCopyXYZ(&fx1->scale, 2.0f, 2.0f, 2.0f);
            duel04_ModelShow(fx2, &pos);
            HuVecCopyXYZ(&fx2->scale, 2.0f, 2.0f, 2.0f);
        }
        MBDCoinScatterCameraSet((s32 *)(&mbdSavedPlayerPos));
        if (arg4 & 1) {
            MBDCoinScatterCreate(arg3, mbdPartnerCoinGain, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
            if (arg5 == 2) {
                if (mbdPartnerResultF & 8) {
                    HuAudFXPlay(0x1EF);
                } else {
                    HuAudFXPlay(0x1EE);
                }
            } else {
                HuAudFXPlay((mbdPartnerResultF & 8) ? (0x1CE) : (0x1CD));
            }
        }
        if (arg4 & 2) {
            MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
            if (arg5 == 2) {
                if (!(arg4 & 1)) {
                    if (mbdPartnerResultF & 1) {
                        HuAudFXPlay(0x1EF);
                    } else {
                        HuAudFXPlay(0x1EE);
                    }
                }
            } else if (!(arg4 & 1)) {
                HuAudFXPlay((mbdPartnerResultF & 1) ? (0x1CE) : (0x1CD));
            }
        }
        if (arg5 == 2) {
            for (i = 0; i < 3; i++) {
                MBDBackTPLvlSet(0xFF);
                HuPrcVSleep();
                MBDBackTPLvlSet(0x40);
                HuPrcVSleep();
            }
        }
    }
    MBDModelKill(bolt);
    MBDMotionSet(arg2, -1, 2);
    MBDPartnerPosSet(arg0);
    if (arg5 == 2) {
        HuPrcSleep(30);
        MBDModelKill(fx1);
        MBDModelKill(fx2);
        MBDModelKill(bolt2);
    }
    MBDStatusItemDispSetAll();
}

// Piranha Plant partner's attack.
void duel04_PiranhaPlantAttackExec(s32 arg0, s32 arg1, Object *arg2, Object *arg3, s32 arg4, s32 arg5) {
    Vec target;
    Vec start;
    Vec mid;
    GW_PLAYER *player = MBDGetPlayerStruct(arg1);
    Process *process = HuPrcCurrentGet();
    s32 effect = -1;
    Object *spark = NULL;
    Object *ghost;

    if (arg5 == 1) {
        spark = duel04_PartnerModelCreate(0x45);
    }
    ghost = MBDModelCreate(duel04_PartnerGhostModelTbl[arg5 * 4], 0);
    Hu3DModelTaskModeSet(ghost->omObj1->model[0], 0);
    Hu3DModelRemakeStatic(ghost->omObj1->model[0]);
    MBDModelTempAllocFree(ghost);
    MBDModelDispOff(ghost);
    MBDPartnerMotionLoad(7);
    MBDMotionSet(arg2, 0, 2);
    duel04_AttackPosGet(arg2, arg3, player, &target, &start, 7.5f);
    duel04_CameraStop();
    duel04_PosMoveFaster((s32)arg3, (void *)player, arg4, 3.0f);
    HuPrcChildLink(process, MBDPosMoveCreate(&arg2->coords, (s32)&target, &arg2->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &arg2->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&target, (void *)&ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&target, &ghost->coords, 3.0f));
    HuPrcChildWait();
    MBDModelDispOff(ghost);
    if (arg5 == 1) {
        MBDPartnerMotionPlay(arg2, 0, 2);
    } else {
        MBDPartnerMotionPlay(arg2, 1, 0);
    }
    if (arg4 & 8) {
        if (arg5 == 2) {
            HuPrcSleep(10);
        }
        duel04_PartnerHopCreate((s32)player, (s32)arg3, 0, 30);
        if (arg5 == 1) {
            HuPrcSleep(30);
        } else {
            MBDModelMotionWait(arg2);
        }
    } else {
        HuPrcSleep(arg5 == 1 ? 10 : 17);
        {
            Vec *m = &mid;

            if (arg4 & 1) {
                HuVecAdd(&mid, &arg3->coords, &arg2->coords);
            } else {
                HuVecAdd(m, &player->player_obj->coords, &arg2->coords);
            }
            HuVecMulScalar(m, 0.5f, m);
            mid.y += 5.0f;
            if (arg5 == 1) {
                MBDModelAnimCreate(0x4B, &mid, NULL, 2.0f);
                MBDModelFaceCamera(spark);
                duel04_ModelShow(spark, &mid);
            } else {
                effect = MBDPtclModelCreate(0xB0024, duel04_SparkleFile);
                MBDPtclModelPosSet(effect, &mid);
                HuAudFXPlay(0x1DB);
                HuAudFXPlay(0x1F1);
            }
        }
        MBDCoinScatterCameraSet((s32 *)&mbdSavedPlayerPos);
        if (arg4 & 1) {
            MBDCoinScatterCreate(arg3, mbdPartnerCoinGain, 1, mbdPartnerResultF & 8, mbdPartnerResultId2);
            HuAudFXPlay((mbdPartnerResultF & 8) ? 0x1CE : 0x1CD);
        }
        if (arg4 & 2) {
            MBDCoinScatterCreate(player->player_obj, mbdPartnerCoinLoss, 3, mbdPartnerResultF & 1, -1);
            if (!(arg4 & 1)) {
                HuAudFXPlay((mbdPartnerResultF & 1) ? 0x1CE : 0x1CD);
            }
        }
        if (arg5 == 2) {
            MBDModelMotionWait(arg2);
        } else {
            HuPrcSleep(10);
        }
    }
    MBDVecDirGet((s32)&arg2->coords, (s32)&start, (void *)&arg2->rot);
    MBDMotionSet(arg2, 0, 2);
    HuPrcChildLink(process, MBDPosMoveCreate(&arg2->coords, (s32)&start, &arg2->coords, 3.0f));
    MBDModelDispOn(ghost);
    Hu3DMotionTimeSet(ghost->omObj1->model[0], 0.0f);
    HuVecCopy3F(&ghost->coords, &arg2->coords);
    MBDVecDirGet((s32)&ghost->coords, (s32)&start, (void *)&ghost->rot);
    HuPrcChildLink(process, MBDPosMoveCreate(&ghost->coords, (s32)&start, &ghost->coords, 3.0f));
    HuPrcChildWait();
    MBDMotionSet(arg2, -1, 2);
    MBDPartnerPosSet(arg0);
    MBDModelKill(ghost);
    if (arg5 == 2) {
        if (effect != -1) {
            while (MBDModelMotionDoneCheck(effect) == 0) {
                HuPrcVSleep();
            }
            MBDPtclModelKill(effect);
        }
    } else {
        MBDModelKill(spark);
    }
    MBDStatusItemDispSetAll();
}

// Register the attack animation for each partner.
void duel04_PartnerAttackSet(void) {
    PartnerFunc funcs[] = {
        duel04_KoopaAttackExec,
        duel04_GoombaAttackExec,
        duel04_ToadAttackExec,
        duel04_BobOmbAttackExec,
        duel04_BooAttackExec,
        duel04_WhompAttackExec,
        duel04_SnifitAttackExec,
        duel04_PiranhaPlantAttackExec,
        duel04_ChompAttackExec,
        duel04_ThwompAttackExec,
        duel04_MrBlizzardAttackExec,
        duel04_BabyBowserAttackExec
    };
    PartnerFunc altFuncs[] = {
        NULL,
        NULL,
        NULL,
        NULL,
        duel04_BooAttackExec,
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
void duel04_ObjectSetup(void) {
    omInitObjMan(160, 80);
    HmfLightColorSet(1, 255, 255, 255);
    HmfLightColorSet(2, 200, 200, 200);
    MBDObjectSetup(27, 0x244, 0);
    MBDMasuItemTypeApply();
    MBDMasuTypeListInit();
    duel04_BankObjCreate();
    duel04_MapCharACreate();
    duel04_MapCharBCreate();
    duel04_GateInit();
    duel04_PartnerAttackSet();
}

// Set up the board and both players for a new game.
void duel04_BoardStart(void) {
    if (GwSystem.playMode & 4) {
        HuAudSeqPlay(0x1F);
    } else {
        HuAudSeqPlay(0x1E);
    }
    Hu3DCamInit(2);
    duel04_ObjectSetup();
    MBDMasuEventTblAdd(duel04_MasuEventTblA);
    MBDMasuEventTblAdd(duel04_MasuEventTblB);
    MBDHatenaSpaceFuncSet(duel04_RoulettePanelShow);
    MBDTurnStartArgSet(duel04_OpponentAheadCheck);
    MBDMgPickCntSet(duel04_SpaceEventSetup);
    MBDStart(0);
}

// Set the board up again after coming back from another overlay.
void duel04_BoardResume(void) {
    Hu3DCamInit(1U);
    duel04_ObjectSetup();
    MBDStart(1);
}

// Keeps the coin display object in the middle of the map up to date.
void duel04_BankObjMain(void) {
    f32 angle = 0.0f;
    char *name = "neji";
    s16 model;
    BellMotion *motion;

    while (TRUE) {
        model = duel04_BankMapModel->omObj1->model[0];
        Hu3DMotionTrackOff(model, HmfModelData[model].unk02, name, 0x4C, 0x46);
        motion = Hu3DModelObjGroupGet(duel04_BankMapModel->omObj1->model[0], name);
        angle += duel04_SpinSpeed;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        motion->unk_14 = angle;
        HuPrcVSleep();
    }
}

// Updates the object's picture from the number of coins in the bank.
void duel04_BankCoinUpdate(void) {
    Hu3DMotionTrackOff(duel04_BankMapModel->omObj1->model[0], HmfModelData[duel04_BankMapModel->omObj1->model[0]].unk02, duel04_BankTexName, 0x4C, 0x46);
    Hu3DModelObjGroupGet(duel04_BankMapModel->omObj1->model[0], duel04_BankTexName)->unk_14 = (GwSystem.bank_coins - 5) * 60;
}

// Create the bank's object in the middle of the map.
void duel04_BankObjCreate(void) {
    Object *obj = MBDModelCreate(0x34, (s32)duel04_CoinModelFiles);

    MBDModelTempAllocFree(obj);
    duel04_BankMapModel = obj;
    obj->flags |= 2;
    HuVecCopy3F(&obj->coords, &MBDMasuGet(0x1F)->coords);
    duel04_BankCoinUpdate();
    duel04_BankProcess = omAddPrcObj(duel04_BankObjMain, 10, 0, 0);
    omPrcSetStatBit(duel04_BankProcess, 0xA0);
}

// Create the first map character.
void duel04_MapCharACreate(void) {
    Object *obj;
    SpaceData *start;
    SpaceData *end;

    obj = MBDModelCreate(0x32, 0);
    MBDModelTempAllocFree(obj);
    duel04_MapChar0 = obj;
    obj->flags |= 2;
    Hu3DMotionAttrChange(obj->omObj1->model[0], 2, 1);
    start = MBDMasuGet(duel04_CoinPosMasuA0);
    end = MBDMasuGet(duel04_CoinPosMasuB0);
    HuVecCopy3F(&obj->coords, &start->coords);
    MBDVecDirGet((s32)&start->coords, (s32)&end->coords, &obj->rot);
}

extern f32 duel04_MapCharSpinAmount0;
// Spin the map character's model.
void duel04_MapCharSpinProc0(void) {
    s32 angle = *(s32 *)HuPrcCurrentGet()->user_data;
    f32 a;

    while (TRUE) {
        a = angle;
        angle += 45;
        sincosdf(sindf(a) * duel04_MapCharSpinAmount0, &HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[1], &HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[0]);
        HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[4] = -HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[1];
        HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[5] = HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[0];
        HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[2] = HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[3] =
            HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[7] = HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[6] =
                HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[8] = HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[9] =
                    HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[11] = HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[12] =
                        HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[13] = HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[14] = 0.0f;
        HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[10] = HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[15] = 1.0f;
        if (angle >= 360) {
            angle -= 360;
        }
        HuPrcVSleep();
    }
}

extern Process *duel04_MapCharSpinProcess0;
extern f32 duel04_MapCharSpinAmount0;
void duel04_MapCharSpinProc0(void);
// Start spinning, turning from the side the given point is on.
void duel04_MapCharSpinCreate0(Vec *arg0) {
    Process *process;
    s32 *angle;

    duel04_MapCharSpinAmount0 = 10.0f;
    process = duel04_MapCharSpinProcess0 = omAddPrcObj(duel04_MapCharSpinProc0, 10, 0, 0x40);
    angle = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = angle;
    if (arg0->x <= duel04_MapChar0->coords.x) {
        *angle = 180;
    } else {
        *angle = 0;
    }
}

extern Process *duel04_MapCharSpinProcess0;
extern f32 duel04_MapCharSpinAmount0;
// Slow the spin down and stop it.
void duel04_MapCharSpinStop0(void) {
    if (duel04_MapCharSpinProcess0 != NULL) {
        while (duel04_MapCharSpinAmount0 >= 0.0f) {
            duel04_MapCharSpinAmount0 -= 1.0f;
            HuPrcVSleep();
        }
        omDelPrcObj(duel04_MapCharSpinProcess0);
        sincosdf(0.0f, &HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[1], &HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[0]);
        HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[4] = -HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[1];
        HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[5] = HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[0];
        HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[2] = HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[3] =
            HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[7] = HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[6] =
                HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[8] = HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[9] =
                    HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[11] = HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[12] =
                        HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[13] = HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[14] = 0.0f;
        HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[10] = HmfModelData[duel04_MapChar0->omObj1->model[0]].mtx[15] = 1.0f;
    }
}

const char duel04_BankTexName[] = "bell";

// Make the map character squash and bounce.
void duel04_MapCharBounce0(void) {
    s32 i;
    f32 amp;
    f32 y;

    Hu3DMotionAttrChange(duel04_MapChar0->omObj1->model[0], 5, 0);
    Hu3DMotionSpeedSet(duel04_MapChar0->omObj1->model[0], 1.5f);
    MBDModelMotionWait(duel04_MapChar0);
    amp = 0.5f;
    i = 0;
    do {
        y = 1.0f - cosdf(i) * amp;
        i += 60;
        amp -= 0.013888888888888888;
        HuVecCopyXYZ(&duel04_MapChar0->scale, 1.0f, y, 1.0f);
        HuPrcVSleep();
    } while (i < 2160);
    HuVecCopyXYZ(&duel04_MapChar0->scale, 1.0f, 1.0f, 1.0f);
    omDelPrcObj(NULL);
}

// Play the first map character's action.
void duel04_MapCharAAction(void) {
    omAddPrcObj(duel04_MapCharBounce0, 10, 0, 0);
}

// Put the first map character back to idle.
void duel04_MapCharAIdle(void) {
    Hu3DMotionAttrChange(duel04_MapChar0->omObj1->model[0], 1, 4);
    Hu3DMotionSpeedSet(duel04_MapChar0->omObj1->model[0], 1.0f);
}

// Create the second map character.
void duel04_MapCharBCreate(void) {
    Object *obj;
    SpaceData *start;
    SpaceData *end;

    obj = MBDModelCreate(0x33, 0);
    MBDModelTempAllocFree(obj);
    duel04_MapChar1 = obj;
    obj->flags |= 2;
    Hu3DMotionAttrChange(obj->omObj1->model[0], 2, 1);
    start = MBDMasuGet(duel04_CoinPosMasuA1);
    end = MBDMasuGet(duel04_CoinPosMasuB1);
    HuVecCopy3F(&obj->coords, &start->coords);
    MBDVecDirGet((s32)&start->coords, (s32)&end->coords, &obj->rot);
}

extern f32 duel04_MapCharSpinAmount1;
// Spin the map character's model.
void duel04_MapCharSpinProc1(void) {
    s32 angle = *(s32 *)HuPrcCurrentGet()->user_data;
    f32 a;

    while (TRUE) {
        a = angle;
        angle += 45;
        sincosdf(sindf(a) * duel04_MapCharSpinAmount1, &HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[1], &HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[0]);
        HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[4] = -HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[1];
        HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[5] = HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[0];
        HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[2] = HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[3] =
            HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[7] = HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[6] =
                HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[8] = HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[9] =
                    HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[11] = HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[12] =
                        HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[13] = HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[14] = 0.0f;
        HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[10] = HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[15] = 1.0f;
        if (angle >= 360) {
            angle -= 360;
        }
        HuPrcVSleep();
    }
}

extern Process *duel04_MapCharSpinProcess1;
extern f32 duel04_MapCharSpinAmount1;
void duel04_MapCharSpinProc1(void);
// Start spinning, turning from the side the given point is on.
void duel04_MapCharSpinCreate1(Vec *arg0) {
    Process *process;
    s32 *angle;

    duel04_MapCharSpinAmount1 = 10.0f;
    process = duel04_MapCharSpinProcess1 = omAddPrcObj(duel04_MapCharSpinProc1, 10, 0, 0x40);
    angle = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = angle;
    if (arg0->x <= duel04_MapChar1->coords.x) {
        *angle = 180;
    } else {
        *angle = 0;
    }
}

extern Process *duel04_MapCharSpinProcess1;
extern f32 duel04_MapCharSpinAmount1;
// Slow the spin down and stop it.
void duel04_MapCharSpinStop1(void) {
    if (duel04_MapCharSpinProcess1 != NULL) {
        while (duel04_MapCharSpinAmount1 >= 0.0f) {
            duel04_MapCharSpinAmount1 -= 1.0f;
            HuPrcVSleep();
        }
        omDelPrcObj(duel04_MapCharSpinProcess1);
        sincosdf(0.0f, &HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[1], &HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[0]);
        HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[4] = -HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[1];
        HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[5] = HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[0];
        HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[2] = HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[3] =
            HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[7] = HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[6] =
                HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[8] = HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[9] =
                    HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[11] = HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[12] =
                        HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[13] = HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[14] = 0.0f;
        HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[10] = HmfModelData[duel04_MapChar1->omObj1->model[0]].mtx[15] = 1.0f;
    }
}

// Make the map character squash and bounce.
void duel04_MapCharBounce1(void) {
    s32 i;
    f32 amp;
    f32 y;

    Hu3DMotionAttrChange(duel04_MapChar1->omObj1->model[0], 5, 0);
    Hu3DMotionSpeedSet(duel04_MapChar1->omObj1->model[0], 1.5f);
    MBDModelMotionWait(duel04_MapChar1);
    amp = 0.5f;
    i = 0;
    do {
        y = 1.0f - cosdf(i) * amp;
        i += 60;
        amp -= 0.013888888888888888;
        HuVecCopyXYZ(&duel04_MapChar1->scale, 1.0f, y, 1.0f);
        HuPrcVSleep();
    } while (i < 2160);
    HuVecCopyXYZ(&duel04_MapChar1->scale, 1.0f, 1.0f, 1.0f);
    omDelPrcObj(NULL);
}

// Play the second map character's action.
void duel04_MapCharBAction(void) {
    omAddPrcObj(duel04_MapCharBounce1, 10, 0, 0);
}

// Put the second map character back to idle.
void duel04_MapCharBIdle(void) {
    Hu3DMotionAttrChange(duel04_MapChar1->omObj1->model[0], 1, 4);
    Hu3DMotionSpeedSet(duel04_MapChar1->omObj1->model[0], 1.0f);
}

// Create the map's animated object and load its animation.
void duel04_MapObjInit(void) {
    Object *obj;

    if (duel04_MapObj == 0) {
        obj = MBDModelCreate(0x2F, 0);
        duel04_MapObj = (s32)obj;
        obj->flags |= 2;
        Hu3DMotionAttrChange(obj->omObj1->model[0], 2, 1);
        HuVecCopy3F(&obj->coords, &MBDMasuGet(0x20)->coords);
    }
    duel04_MapAnimData = DataRead(0x13013A);
    duel04_MapAnim = HmfAnimCreate(HmfModelData[((Object *)duel04_MapObj)->omObj1->model[0]].hmf, duel04_MapAnimData, 0, "tura_DEF");
    HmfAnimBankSet(duel04_MapAnim, 0);
    Hu3DModelRemakeStatic(((Object *)duel04_MapObj)->omObj1->model[0]);
    MBDKinokoEffKillHookSet(duel04_MapAnimKill);
}

// Set up the gates.
void duel04_GateInit(void) {
    duel04_MapObj = 0;
    duel04_MapObjInit();
}

// Free the map object's animation.
void duel04_MapAnimKill(void) {
    if (duel04_MapAnimData != NULL) {
        DataClose(duel04_MapAnimData);
        duel04_MapAnimData = NULL;
    }
    if (duel04_MapAnim != -1) {
        HmfAnimKill2(duel04_MapAnim);
        duel04_MapAnim = -1;
    }
}

// Start the map object's animation and particles.
void duel04_MapObjStart(void) {
    f32 t;
    s32 i;

    Hu3DMotionAttrChange(duel04_MapObj->omObj1->model[0], 1, 2);
    HmfAnimBankSet(duel04_MapAnim, 1);
    Hu3DModelRemakeStatic(duel04_MapObj->omObj1->model[0]);
    MBDPtclRiseCreate(&duel04_MapObj->coords);
    for (i = 0, t = 0.0f; t <= 1.0f; i++) {
        Hu3DMotionSpeedSet(duel04_MapObj->omObj1->model[0], t);
        HuPrcVSleep();
        if (i == 10) {
            MBDPtclRiseStart();
        }
        t += 0.05f;
    }
    Hu3DMotionSpeedSet(duel04_MapObj->omObj1->model[0], 1.0f);
}

// Slow the map object's animation and stop it.
void duel04_MapObjStop(void) {
    f32 t;

    MBDPtclRiseStop();
    for (t = 1.0f; t >= 0.0f; t -= 0.05f) {
        Hu3DMotionSpeedSet(duel04_MapObj->omObj1->model[0], t);
        HuPrcVSleep();
    }
    Hu3DMotionSpeedSet(duel04_MapObj->omObj1->model[0], 0.0f);
    Hu3DMotionAttrChange(duel04_MapObj->omObj1->model[0], 2, 1);
    HmfAnimBankSet(duel04_MapAnim, 0);
    Hu3DModelRemakeStatic(duel04_MapObj->omObj1->model[0]);
    MBDPtclRiseKill();
}

// Computer player: score for the roll, from its stars and the opponent's position.
s32 duel04_CpuMoveScoreGet(void) {
    return (5 - GwPlayer[GwSystem.current_player_index].star) * 10;
}

// Computer player: score a partner for the front position.
s16 duel04_CpuFrontPartnerScoreGet(void) {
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
s16 duel04_CpuPartnerScoreGet(s32 index) {
    s16 table[] = {
        70, 10, 50, 20, 30, 90,
        10, 10, 20, 80, 60, 30
    };

    return table[index];
}

typedef struct DuelGameChance {
    /* 0x00 */ s8 game;
    /* 0x01 */ s8 chance;
} DuelGameChance;
extern s8 duel04_GameChanceTbl[];
extern s8 duel04_GameChanceRateTbl[];
extern DuelGameChance *duel04_GameChanceCharTbl[];
// Computer player: pick which partner to hire.
s32 duel04_CpuPartnerSelect(void) {
    GW_PLAYER *player;
    s32 game;
    s32 r;
    s32 i;

    player = MBDGetPlayerStruct(-1);
    game = -1;
    r = MBDRand(10.0f);
    switch (player->cpu_difficulty) {
        case 0:
        case 1:
            break;
        case 2:
        case 3:
            if (player->stats.prize.gamblePrize == -1 && player->stats.prize.duelNo == -1) {
                goto chrsel;
            }
            if (r < 6) {
                if (player->stats.prize.gamblePrize != -1) {
                    game = player->stats.prize.gamblePrize;
                }
                if (player->stats.prize.duelNo != -1) {
                    game = player->stats.prize.duelNo;
                }
            } else if (r < 8) {
                for (i = 0; duel04_GameChanceTbl[i * 2] != -1; i++) {
                    if (duel04_GameChanceRateTbl[i * 2] > MBDRand(100.0f)) {
                        break;
                    }
                }
                game = duel04_GameChanceTbl[i * 2];
            } else {
            chrsel:
                for (i = 0; duel04_GameChanceCharTbl[player->chr][i].game != -1; i++) {
                    if (duel04_GameChanceCharTbl[player->chr][i].chance > MBDRand(100.0f)) {
                        break;
                    }
                }
                game = duel04_GameChanceCharTbl[player->chr][i].game;
            }
            break;
    }
    if (game == -1) {
        game = MBDRand(12.0f);
    }
    return ((u32)game < 12) ? game : 0;
}

// Pulse the color of a message window.
void duel04_MesWinFlashProc(void) {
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
        if (duel04_MesWinFlashF != 0) {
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

// Run the space roulette.
void duel04_RouletteProc(void) {
    DuelSprPos3 pos = duel04_CoinSprPos;
    DuelFile6 files = duel04_CoinSprFiles;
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
        spin = omAddPrcObj(duel04_MesWinFlashProc, 10, 0, 0x40);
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
        target = duel04_CpuPartnerSelect();
        if (mode == 2 && target != -1) {
            stop = 5;
        }
    } else {
        stop = -1;
    }
    handle = MBDHelpWinPosCreate(0x13, 0xB9, 0);
    duel04_MesWinFlashF = 1;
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
                } else if (D_800C9520_main[GwPlayer[player].pad] & 0x8000) {
                    break;
                }
                HuPrcVSleep();
            } while (--wait != 0);
            if (wait != 0) {
                break;
            }
        }
    } while (i == count + 1);
    sfx = duel04_RouletteSfxTbl;
    HuAudFXPlay(sfx.s[order[i]]);
    duel04_MesWinFlashF = 0;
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
    duel04_StartMesPlayer = order[i];
    MgPlayerIndexGet(handle);
    if (spin != NULL) {
        omDelPrcObj(spin);
    }
    MBDSprSetKill(w);
    HuWinKill(win);
    mbItemBtnF = 1;
    omDelPrcObj(NULL);
}

#define EBF2C4 ((Process * (*)(Vec *, Vec *, Vec *, s32)) MBDPlayerPosMoveCreate)

// Walk a player from the starting space onto the board.
s32 duel04_StartWalkExec(s32 arg0) {
    Vec rot;
    Vec cam;
    Vec pos;
    Object *smoke[4];
    Vec unused[2];
    DuelVecTbl4 offs;
    Vec2f unused2;
    SpaceData *from = MBDMasuGet(duel04_StartFromMasuTbl[arg0 * 6]);
    SpaceData *to = MBDMasuGet(duel04_StartToMasuTbl[arg0 * 6]);
    GW_PLAYER *player = MBDGetPlayerStruct(arg0);
    Process *process;
    Object *base;
    Object *partner;
    SpaceData *space;
    Vec *back;
    s32 mode;
    s32 i;

    if (arg0 == 0) {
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
    if (arg0 == 0) {
        duel04_MapCharSpinCreate0(&player->player_obj->coords);
    } else {
        duel04_MapCharSpinCreate1(&player->player_obj->coords);
    }
    MBDModelMotionWait(player->player_obj);
    MBDPlayerMotionSetCur(-1, -1, 2);
    duel04_StartMesPlayer = -1;
    process = omAddPrcObj(duel04_RouletteProc, 10, 0, 0x40);
    process->user_data = HuMemMemoryAlloc(process->heap, 0x10);
    *(s32 *)process->user_data = arg0;
    space = MBDMasuGet(duel04_HopMasuTbl[arg0 * 6]);
    MBDVecDirGet((s32)&player->player_obj->coords, (s32)&space->coords, &player->player_obj->rot);
    MBDPlayerMotionSetCur(-1, 0, 2);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&player->player_obj->coords, &space->coords, &player->player_obj->coords, 2.0f));
    HuPrcChildWait();
    MBDPlayerMotionSetCur(-1, -1, 2);
    MBDVecForwardSet(&rot);
    MBDVecTurnCreate(&player->player_obj->rot, &rot, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    while (duel04_StartMesPlayer == -1) {
        HuPrcVSleep();
    }
    HuVecCopy3F(&pos, &to->coords);
    pos.y += 26.0f;
    HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&cam, &pos, &cam, 2.0f));
    HuPrcChildWait();
    if (arg0 == 0) {
        duel04_MapCharSpinStop0();
    } else {
        duel04_MapCharSpinStop1();
    }
    base = MBDModelCreate(0x35, 0);
    MBDModelDispOff(base);
    partner = MBDPartnerModelCreate(duel04_StartMesPlayer);
    HuVecCopy3F(&partner->coords, &to->coords);
    partner->coords.y += 26.0f;
    MBDModelDispOff(partner);
    HuAudFXPlay(0x1CA);
    if (arg0 == 0) {
        duel04_MapCharAAction();
    } else {
        duel04_MapCharBAction();
    }
    HuPrcSleep(20);
    offs = duel04_PartnerOfsTbl;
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
    back = &MBDMasuGet(duel04_StartFromMasuTbl[arg0 * 6])->coords;
    MBDVecDirGet((s32)&partner->coords, (s32)back, &partner->rot);
    partner->velocity.x = partner->coords.y;
    partner->coords.y = 0.0f;
    MBDObjJumpStart(partner, 2.0f, -0.255f);
    HuPrcChildLink(HuPrcCurrentGet(), EBF2C4(&partner->coords, back, &partner->coords, 20));
    HuPrcChildWait();
    MBDObjJumpWait(partner);
    if (arg0 == 0) {
        duel04_MapCharAIdle();
    } else {
        duel04_MapCharBIdle();
    }
    MBDCameraFocusModeSet(4);
    MBDCameraFocusVecSet(&cam);
    HuVecCopy3F(&cam, &partner->coords);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&cam, &player->player_obj->coords, &cam, 2.0f));
    HuPrcChildWait();
    MBDCameraFocusModeSet(1);
    duel04_ActivePartner = partner;
    return duel04_StartMesPlayer;
}

// Show the roulette for the space the player landed on and run it.
void duel04_LandEventExec(s32 arg0) {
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
    tbl = duel04_RouletteSelTbl;
    sel = duel04_RouletteSelSprTbl;
    MBDDiceNumberKill(arg0);
    MBDPlayerMotionSet(-1, -1, 2);
    MBDVecForwardSet(&pos);
    MBDVecTurnCreate(&player->player_obj->rot, &pos, &player->player_obj->rot, 8);
    HuPrcChildLink(HuPrcCurrentGet(), MBDCameraZoomMotStart(2.0f));
    HuPrcChildWait();
    if ((player->stats.partners.frontID != -1 && player->stats.partners.frontPoweredUp == 2) ||
        (player->stats.partners.backID != -1 && player->stats.partners.backPoweredUp == 2)) {
        MBDDlgWinExecCenter(0x1F00);
        Duel_PowerDownPartners(arg0);
    }
    MBDWarpPipeCreate(&MBDMasuGet(duel04_HopMasuTbl[arg0 * 6])->coords);
    MBDWarpPipeLowerSe(0);
    MBDWarpPipeBobStart();
    HuAudFXPlay(0x159);
    MBDDlgWinExec(0x16, 0x1F01);
    MBDPlayerMotionSetCur(-1, 6, 0);
    MBDCoinChangeCreate(arg0, 10);
    MBDCoinTakeCreate(arg0, 10);
    HuPrcSleep(30);
    MBDPlayerMotionSetCur(-1, -1, 2);
    if ((*(s32 *)&player->stats.partners.frontID & 0xFFFF0000) == 0xFFFF0000) {
        MBDDlgWinExec(0x16, 0x1F04);
        result = duel04_StartWalkExec(arg0);
    loop1:
        MBDDlgWinSpeakerCreate(0x16, 0x1F05);
        if (MBDPlayerComCheck((s16)arg0) == 0) {
            HuWinPadMaskSet(mbdDlgWinId, tbl.v[GwPlayer[arg0].pad]);
            sel.v[GwPlayer[arg0].pad] = -1;
            HuWinComKeyGet(sel.v[0], sel.v[1], sel.v[2], sel.v[3]);
        } else {
            if (duel04_CpuMoveScoreGet() >= MBDRand(100.0f) || ((s32(*)(s16))duel04_CpuPartnerScoreGet)(result) >= MBDRand(100.0f)) {
                sel.v[GwPlayer[arg0].pad] = 0x400;
                HuWinComKeyWait(sel.v[0], sel.v[1], sel.v[2], sel.v[3], MBDMesSpeedGet());
            }
            sel.v[GwPlayer[arg0].pad] = -0x8000;
            HuWinComKeyWait(sel.v[0], sel.v[1], sel.v[2], sel.v[3], MBDMesSpeedGet());
            HuWinAttrChange(mbdDlgWinId, 2, 2);
        }
        choice = HuWinChoiceWait(mbdDlgWinId, 0, 1);
        sel.v[GwPlayer[arg0].pad] = 0;
        MBDDlgWinClose();
        MBDDlgWinKill();
        if (choice == 2) {
            duel04_MapViewExec();
            goto loop1;
        }
        if (choice == 3) {
            mbItemBtnF = 0;
            MBDPartnerChoiceExec(arg0);
            mbItemBtnF = 1;
            goto loop1;
        }
    } else {
        MBDDlgWinExec(0x16, 0x1F02);
    loop2:
        MBDDlgWinSpeakerCreate(0x16, 0x1F03);
        if (MBDPlayerComCheck((s16)arg0) == 0) {
            HuWinPadMaskSet(mbdDlgWinId, tbl.v[GwPlayer[arg0].pad]);
            sel.v[GwPlayer[arg0].pad] = -1;
            HuWinComKeyGet(sel.v[0], sel.v[1], sel.v[2], sel.v[3]);
        } else {
            if (player->stats.partners.backID == -1 || ((s32(*)(void))duel04_CpuFrontPartnerScoreGet)() >= MBDRand(100.0f)) {
                sel.v[GwPlayer[arg0].pad] = 0x400;
                HuWinComKeyWait(sel.v[0], sel.v[1], sel.v[2], sel.v[3], MBDMesSpeedGet());
            }
            sel.v[GwPlayer[arg0].pad] = -0x8000;
            HuWinComKeyWait(sel.v[0], sel.v[1], sel.v[2], sel.v[3], MBDMesSpeedGet());
            HuWinAttrChange(mbdDlgWinId, 2, 2);
        }
        choice = HuWinChoiceWait(mbdDlgWinId, 0, 1);
        sel.v[GwPlayer[arg0].pad] = 0;
        MBDDlgWinClose();
        MBDDlgWinKill();
        if (choice == 2) {
            duel04_MapViewExec();
            goto loop2;
        }
        if (choice == 3) {
            mbItemBtnF = 0;
            MBDPartnerChoiceExec(arg0);
            mbItemBtnF = 1;
            goto loop2;
        }
        partner = MBDGetPlayerPartnerRef(arg0, choice);
        if (partner != NULL) {
            HuVecCopy3F(&pos, &partner->coords);
            pos.y += 2.0f;
            ofs = duel04_RouletteOfs;
            for (i = 0; i < 3; i++) {
                HuPrcChildLink(HuPrcCurrentGet(), MBDModelAnimCreate(0x4E, &pos, &ofs.v[i], 3.0f));
            }
            HuPrcVSleep();
            HuAudFXPlay(0x1CB);
            MBDModelDispOff(partner);
            HuPrcChildWait();
            MBDPartnerClear(arg0, choice);
            MBDPartnerEmptyCleanUp(arg0);
            MBDStatusPartnerFrontHide(arg0);
            MBDStatusPartnerBackHide(arg0);
        }
        result = duel04_StartWalkExec(arg0);
    }
    MBDPartnerOfsGet(arg0, &a, &b);
    MBDPlayerPathDirGet(arg0, &c, &d);
    MBDMotionShiftSet(duel04_ActivePartner, 0, 0, 5, 2);
    if (GwSystem.current_board_index == 2) {
        MBDObjJumpStart(duel04_ActivePartner, 2.0f, -0.2f);
    }
    if (choice == 0) {
        HuVecAdd(&a, &player->player_obj->coords, &a);
        MBDVecDirGet((s32)&duel04_ActivePartner->coords, (s32)&a, &duel04_ActivePartner->rot);
        HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&duel04_ActivePartner->coords, &a, &duel04_ActivePartner->coords, 3.0f));
        HuPrcChildWait();
        HuPrcChildLink(HuPrcCurrentGet(), MBDVecTurnCreate(&duel04_ActivePartner->rot, &c, &duel04_ActivePartner->rot, 7));
    } else {
        HuVecAdd(&b, &player->player_obj->coords, &b);
        MBDVecDirGet((s32)&duel04_ActivePartner->coords, (s32)&b, &duel04_ActivePartner->rot);
        HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&duel04_ActivePartner->coords, &b, &duel04_ActivePartner->coords, 3.0f));
        HuPrcChildWait();
        HuPrcChildLink(HuPrcCurrentGet(), MBDVecTurnCreate(&duel04_ActivePartner->rot, &d, &duel04_ActivePartner->rot, 7));
    }
    HuPrcChildWait();
    MBDModelKill(duel04_ActivePartner);
    MBDPartnerSet(arg0, result, choice);
    MBDPartnerModelChange(arg0, choice);
    MBDPartnerMotionSet(arg0, 0, -1, 2);
    MBDPartnerMotionSet(arg0, 1, -1, 2);
    MBDPartnerPosSet(arg0);
    MBDStatusPartnerFrontSet(arg0);
    MBDStatusPartnerBackSet(arg0);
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
                MBDStatusPartGrow(arg0, 1);
                MBDStatusPartShrink(arg0, 1);
                break;
            default:
                MBDDlgWinInsertCreate(0x16, 0x1F08, mbdPartnerNameMesTbl[player->stats.partners.frontID], 0, 0, 0, 0);
                MBDDlgWinPromptWait();
                MBDDlgWinClose();
                MBDDlgWinKill();
                player->stats.partners.frontPower++;
                player->stats.partners.backPower++;
                HuAudFXPlay(0x205);
                MBDStatusPartGrow(arg0, 0);
                MBDStatusPartShrink(arg0, 0);
                break;
        }
        if (arg0 == 0) {
            GWBoardFlagSet(0x12);
        } else {
            GWBoardFlagSet(0x13);
        }
    }
    MBDPartnerSwapExec();
    MBDDlgWinExec(0x16, 0x1F06);
    MBDWarpPipeBobStop();
    MBDWarpPipeRaiseExec(0);
    MBDWarpPipeKill();
    MBDDiceNumberDraw(arg0);
    HuPrcChildLink(HuPrcCurrentGet(), MBDCameraZoomMotStart(1.7f));
    HuPrcChildWait();
}

// Run the player's pass event if walking forward as the first player.
void duel04_StartPassCheck0(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);

    if ((s16)MBDGetCurrentPlayerIndex() == 0 && !(player->rev & 4)) {
        MBDPlayerMotionSet(-1, -1, 2);
        duel04_LandEventExec(0);
    }
}

// Run the player's pass event if walking forward as the first player.
void duel04_StartPassCheck1(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);

    if ((s16)MBDGetCurrentPlayerIndex() == 1 && !(player->rev & 4)) {
        MBDPlayerMotionSet(-1, -1, 2);
        duel04_LandEventExec(1);
    }
}

const DuelSprPos3 duel04_CoinSprPos = { { { 160, -80 }, { 160, -160 }, { 160, -80 } } };

const DuelFile6 duel04_CoinSprFiles = { { 0x13011C, 0x13011F, 0x13011E, 0x13011D, 0x130120, 0x13011E } };

const DuelSfx12 duel04_RouletteSfxTbl = { { 602, 603, 664, 598, 599, 605, 675, 676, 674, 487, 677, 672 } };

const DuelVecTbl4 duel04_PartnerOfsTbl = { { { 4.0f, 4.0f, -4.0f }, { -4.0f, -2.0f, -4.0f }, { 4.0f, 0.0f, 4.0f }, { -4.0f, 2.0f, 4.0f } } };

const DuelSelB duel04_RouletteSelTbl = { { 1, 2, 4, 8 } };

const DuelSelH duel04_RouletteSelSprTbl = { { 0, 0, 0, 0 } };

const DuelVec3 duel04_RouletteOfs = { { { 0.0f, 0.5f, 0.0f }, { -0.5f, 0.5f, 0.0f }, { 0.5f, 0.5f, 0.0f } } };

const char duel04_MesStrA[] = {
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

const char duel04_MesStrB[] = {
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

const char duel04_MesStrC[] = {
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

const char duel04_MesStrD[] = {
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

#define DUEL04_SELECT(win, msg, out, last)                                                       \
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

// Let a player with no partner get one at the start of the first turn.
void duel04_TurnStartPartnerCheck(void) {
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
    tbl = duel04_RouletteSelTbl;
    sel = duel04_RouletteSelSprTbl;
    if (cur == 0 && GwSystem.current_turn == 1 && player->stats.partners.frontID == -1 && player->stats.partners.backID == -1) {
        DUEL04_SELECT(win, duel04_MesStrA, front, 1);
        DUEL04_SELECT(win, duel04_MesStrB, back, 1);
        MBDPartnerSet(cur, front, 0);
        MBDPartnerSet(cur, back, 1);
        MBDPartnerModelInit(cur);
        MBDPartnerPosSet(cur);
        MBDStatusPartnerFrontSet(cur);
        MBDStatusPartnerBackSet(cur);
        if (D_800D5546_main[0] & 0x1000) {
            Duel_PowerUpPartners(cur);
        }
        DUEL04_SELECT(win, duel04_MesStrC, front, 0);
        DUEL04_SELECT(win, duel04_MesStrD, back, 0);
        MBDPartnerSet(1, front, 0);
        MBDPartnerSet(1, back, 1);
        MBDPartnerModelInit(1);
        MBDPartnerPosSet(1);
        MBDStatusPartnerFrontSet(1);
        MBDStatusPartnerBackSet(1);
        if (D_800D5546_main[0] & 0x1000) {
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
        HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&camPos, &partner->coords, &camPos, 2.0f));
        HuPrcChildWait();
        MBDVecDirGet((s32)&partner->coords, (s32)&player->player_obj->coords, &rot);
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
        MBDStatusItemDispSetAll();
        sprintf(num, "%d", count);
        MBDWinInsertOpen(0x4F0C, num, 0, 0, 0, 0);
        MBDDlgWinTextWaitCur(cur);
        MBDDlgWinCloseCur();
        HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&camPos, &player->player_obj->coords, &camPos, 2.0f));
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
                    ofs = duel04_RouletteOfs;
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

// Landing on or passing the bank.
void duel04_BankEventExec(void) {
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
    space = MBDMasuGet(0x1F);
    duel04_JumpEventExec();
    MBDDiceNumberKill(sys->current_player_index);
    MBDPlayerMotionSet(-1, -1, 2);
    HuPrcChildLink(HuPrcCurrentGet(), MBDCameraZoomMotStart(2.0f));
    HuVecCopy3F(&pos, &player->player_obj->coords);
    MBDCameraFocusModeSet(4);
    MBDCameraFocusVecSet(&pos);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&pos, &space->coords, &pos, 4.0f));
    MBDMotionSet(duel04_BankMapModel, 2, 0);
    model = duel04_BankMapModel->omObj1->model[0];
    Hu3DMotionTrackOff(model, HmfModelData[model].unk02, duel04_BankTexName, 0x4C, 0x46);
    Hu3DMotionTrackOff(duel04_BankMapModel->omObj1->model[0], duel04_BankMapModel->omObj1->motion[2], duel04_BankTexName, 0x4C, 0x46);
    i = 0;
    Hu3DModelObjGroupGet(duel04_BankMapModel->omObj1->model[0], duel04_BankTexName)->unk_14 = (GwSystem.bank_coins - 5) * 60;
    while (TRUE) {
        if (MBDMotionCheck(duel04_BankMapModel) & 1) {
            break;
        }
        i++;
        if (i == 8) {
            HuAudFXPlay(0x1C5);
        }
        HuPrcVSleep();
    }
    model = duel04_BankMapModel->omObj1->model[0];
    Hu3DMotionTrackOff(model, HmfModelData[model].unk02, duel04_BankTexName, 0x4C, 0x46);
    mot = Hu3DModelObjGroupGet(duel04_BankMapModel->omObj1->model[0], duel04_BankTexName);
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
    duel04_BankCoinUpdate();
    duel04_SpinSpeed = 12.0f;
    if (GwSystem.bank_coins != 0) {
        HuAudFXPlay(0x207);
        MBDMotionShiftSet(duel04_BankMapModel, 0, 0, 5, 2);
        Hu3DMotionTrackOff(duel04_BankMapModel->omObj1->model[0], duel04_BankMapModel->omObj1->motion[0], duel04_BankTexName, 0x4C, 0x46);
        Hu3DMotionSpeedSet(duel04_BankMapModel->omObj1->model[0], (5.0f - GwSystem.bank_coins) / 4.0f + 1.0f);
        HuPrcSleep(24);
        MBDMotionSet(duel04_BankMapModel, -1, 2);
    } else {
        HuAudFXPlay(0x1C6);
        MBDMotionShiftSet(duel04_BankMapModel, 1, 0, 5, 2);
        Hu3DMotionTrackOff(duel04_BankMapModel->omObj1->model[0], duel04_BankMapModel->omObj1->motion[1], duel04_BankTexName, 0x4C, 0x46);
        Hu3DMotionSpeedSet(duel04_BankMapModel->omObj1->model[0], 1.0f);
        duel04_BankCoinUpdate();
        MBDStatusFlipOut(-1);
        MBDWarpPipeAppear(&pos);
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
        duel04_OpponentSendToStart();
        mbdMgCallModel = duel04_BankMapModel;
        MBDCurPlayerTurnProc();
        HuPrcSleep(-1);
    }
    duel04_SpinSpeed = 3.0f;
    HuPrcChildLink(HuPrcCurrentGet(), MBDPosMoveCreate(&pos, &player->player_obj->coords, &pos, 4.0f));
    MBDDiceNumberDraw(sys->current_player_index);
    HuPrcChildLink(HuPrcCurrentGet(), MBDCameraZoomMotStart(1.7f));
    HuPrcChildWait();
    MBDCameraFocusModeSet(1);
    duel04_SpaceEventSetup();
}

// Sets the player's star count back to 5.
void duel04_StarRestoreEventExec(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    void *window;

    MBDWarpPipeCreate(&player->player_obj->coords);
    MBDWarpPipeLowerQuiet(1);
    MBDWarpPipeBobStart();
    HuAudFXPlay(0x1FF);
    window = MBDPlayerVibrateObjCreate(-1, 3, 5);
    MBDWarpPipeLightAnim(3);
    MBDPlayerVibrateObjKill(window);
    MBDWarpPipeBobStop();
    MBDWarpPipeRaiseExec(2);
    MBDWarpPipeKill();
    MBDPlayerMotionSetCur(-1, 6, 0);
    CharFXPlayPlayer(0x2BD, GwSystem.current_player_index);
    MBDModelMotionWait(player->player_obj);
    MBDPlayerMotionSetCur(-1, -1, 2);
    GwPlayer[GwSystem.current_player_index].star = 5;
}

// Redraw the map view and put the partners back.
void duel04_MapViewRefresh(void) {
    MBDItemWarpBlockSwapInit();
    MBDPlayerTurnSwapOther();
    MBDItemWarpBlockSwapCreate();
    MBDPartnerPosSet(0);
    MBDPartnerPosSet(1);
}

// The player loses up to 10 coins.
void duel04_CoinLossEventExec(void) {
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
void duel04_CoinGain10EventExec(void) {
    GW_SYSTEM *sys = &GwSystem;

    MBDCoinChangeCreate(sys->current_player_index, 10);
    MBDCoinTakeCreate(sys->current_player_index, 10);
    HuPrcSleep(30);
}

// Warp the player to the other side of the board.
void duel04_WarpEventExec(void) {
    s8 link;
    s8 idx;
    s8 nextLink = -1;
    s8 nextIdx = -1;

    if ((s16)MBDGetCurrentPlayerIndex() == 0) {
        MBDMasuLinkFind(0x1b, &link, &idx);
    } else {
        MBDMasuLinkFind(0x1a, &link, &idx);
    }
    duel04_EventStub(&nextLink, &nextIdx);
    MBDWarpOutCreate(link, idx, nextLink, nextIdx);
    MBDPartnerPosSet(GwSystem.current_player_index);
    duel04_LandEventExec((s16)MBDGetCurrentPlayerIndex());
}

void MBDMasuItemOwnerChange(s32, s16);
void MBDDlgWinClose(void);
void MBDDlgWinKill(void);
extern s32 D_80101200_shared_board[];

// Take the player off the board with the warp pipe effect.
void duel04_WarpAwayExec(void) {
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
    MBDWarpPipeCreate(&player->player_obj->coords);
    MBDWarpPipeLowerQuiet(1);
    MBDWarpPipeBobStart();
    HuPrcSleep(10);
    HuAudFXPlay(0x1F6);
    MBDWarpPipeLightAnim(1);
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
    MBDDlgWinInsertCreate(0x16, 0x1F2B, D_80101200_shared_board[GwPlayer[GwSystem.current_player_index ^ 1].chr], 0, 0, 0, 0);
    MBDDlgWinClose();
    MBDDlgWinKill();
    MBDWarpPipeBobStop();
    MBDWarpPipeRaiseExec(2);
    MBDWarpPipeKill();
    MBDPlayerMotionSetCur(-1, 6, 0);
    CharFXPlayPlayer(0x2BD, GwSystem.current_player_index);
    MBDModelMotionWait(player->player_obj);
    MBDPlayerMotionSetCur(-1, -1, 2);
}

// Run a space event shown with the warp pipe.
void duel04_PipeVisitExec0(void) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    void *window;
    Object *partners[2];

    MBDWarpPipeCreate(&player->player_obj->coords);
    MBDWarpPipeLowerQuiet(1);
    MBDWarpPipeBobStart();
    HuAudFXPlay(0x1F6);
    window = MBDPlayerVibrateObjCreate(-1, 0, 5);
    MBDWarpPipeLightAnim(0);
    MBDPlayerVibrateObjKill(window);
    MBDWarpPipeBobStop();
    HuPrcChildLink(HuPrcCurrentGet(), MBDWarpPipeRaiseCreate(2));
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
    MBDWarpPipeKill();
}

// Run a space event shown with the warp pipe.
void duel04_PipeVisitExec1(void) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    void *window;
    Object *partners[2];

    MBDWarpPipeCreate(&player->player_obj->coords);
    MBDWarpPipeLowerQuiet(1);
    MBDWarpPipeBobStart();
    HuAudFXPlay(0x1FB);
    window = MBDPlayerVibrateObjCreate(-1, 0, 5);
    MBDWarpPipeLightAnim(4);
    MBDPlayerVibrateObjKill(window);
    MBDWarpPipeBobStop();
    HuPrcChildLink(HuPrcCurrentGet(), MBDWarpPipeRaiseCreate(2));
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
    MBDWarpPipeKill();
}

// Run a warp pipe event with a particle effect.
void duel04_PipeCoinExec(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 index = MBDGetCurrentPlayerIndex();
    Object *obj;
    void *window;
    f32 ang;

    MBDPtclRiseCreate(&player->player_obj->coords);
    MBDWarpPipeCreate(&player->player_obj->coords);
    MBDWarpPipeLowerQuiet(1);
    MBDWarpPipeBobStart();
    HuAudFXPlay(0x1F6);
    MBDWarpPipeLightAnim(1);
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
    MBDWarpPipeBobStop();
    MBDWarpPipeRaiseExec(1);
    MBDWarpPipeKill();
}

void MBDMasuItemReset(void);

// Run a warp pipe event that brings out a model.
void duel04_PipeModelExec(void) {
    GW_PLAYER *player;
    Object *model;
    void *vib[2];
    f32 scale;
    f32 angle;

    player = MBDGetPlayerStruct(-1);
    MBDWarpPipeCreate(&player->player_obj->coords);
    MBDWarpPipeLowerQuiet(1);
    MBDWarpPipeBobStart();
    HuPrcSleep(10);
    HuAudFXPlay(0x1FB);
    MBDWarpPipeLightAnim(4);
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
    MBDWarpPipeBobStop();
    MBDWarpPipeRaiseExec(2);
    MBDWarpPipeKill();
    CharFXPlay(0x286, GwPlayer[GwSystem.current_player_index].chr);
    MBDPlayerMotionSetCur(-1, 5, 0);
    MBDModelMotionWait(player->player_obj);
}

// Space event: the player gets 20 coins.
void duel04_CoinGain20EventExec(void) {
    GW_SYSTEM *sys = &GwSystem;

    MBDCoinChangeCreate(sys->current_player_index, 20);
    MBDCoinTakeCreate(sys->current_player_index, 20);
    HuPrcSleep(30);
}

// Show the panel for the space roulette.
void duel04_RoulettePanelShow(void) {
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
    duel04_MinigameExecTbl[GwSystem.minigame_index]();
    mbItemBtnF = 1;
    omDelPrcObj(NULL);
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck0(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    s32 side;

    switch (rival->clink) {
        case 0:
            return rival->rev & 1;
        case 1:
            if (walk < 6 && rival->cidx == duel04_CpuReachTbl5[walk]) {
                return TRUE;
            }
            if (walk >= 6 || rival->cidx < duel04_CpuReachTbl5[walk]) {
                if (!(rival->rev & 1)) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            side = rival->rev & 1;
            return side == 0;
        case 4:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl16[walk]) {
                return FALSE;
            }
            if (walk >= 3 || rival->cidx < duel04_CpuReachTbl16[walk]) {
                if (!(rival->rev & 1)) {
                    return player->stats.partners.frontPower == 0;
                }
                return FALSE;
            }
            return rival->rev & 1;
        default:
            return MBDRand(2.0f) != 0;
    }
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck1(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    s32 side;

    switch (rival->clink) {
        case 0:
            return rival->rev & 1;
        case 1:
            if (walk < 6 && rival->cidx == duel04_CpuReachTbl5[walk]) {
                return TRUE;
            }
            if (walk >= 6 || rival->cidx < duel04_CpuReachTbl5[walk]) {
                if (!(rival->rev & 1)) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            side = rival->rev & 1;
            return side == 0;
        case 4:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl16[walk]) {
                return FALSE;
            }
            if (walk >= 3 || rival->cidx < duel04_CpuReachTbl16[walk]) {
                if (!(rival->rev & 1)) {
                    return player->stats.partners.frontPower == 0;
                }
                return FALSE;
            }
            return rival->rev & 1;
        default:
            return FALSE;
    }
}

extern u8 duel04_CpuReachTbl3[];

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck2(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 0:
            if (walk < 5 && rival->cidx == duel04_CpuReachTbl3[walk]) {
                return TRUE;
            }
            if (walk < 5 && rival->cidx <= duel04_CpuReachTbl3[walk]) {
                return FALSE;
            }
            if (rival->rev & 1) {
                return player->stats.partners.frontPower != 0;
            }
            return TRUE;
        case 1:
            if (walk < 6 && rival->cidx == duel04_CpuReachTbl5[walk]) {
                return FALSE;
            }
            if (walk >= 6 || rival->cidx < duel04_CpuReachTbl5[walk]) {
                if (rival->rev & 1) {
                    return FALSE;
                }
            } else if (!(rival->rev & 1)) {
                return FALSE;
            }
            return rival->stats.partners.frontPower != 0;
        case 2:
            return FALSE;
    }
    return FALSE;
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck3(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    if (rival->clink != 1) {
        return TRUE;
    }
    if (walk >= 6 || rival->cidx == duel04_CpuReachTbl5[walk]) {
        return player->stats.partners.frontPower == 0;
    }
    if (walk >= 6 || rival->cidx < duel04_CpuReachTbl5[walk]) {
        return player->stats.partners.frontPower == 0;
    }
    return TRUE;
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck4(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 0:
            if (walk < 5 && rival->cidx == duel04_CpuReachTbl3[walk]) {
                return TRUE;
            }
            if (walk < 5 && rival->cidx <= duel04_CpuReachTbl3[walk]) {
                return FALSE;
            }
            if (rival->rev & 1) {
                return player->stats.partners.frontPower != 0;
            }
            return TRUE;
        case 1:
            return FALSE;
        case 4:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl16[walk]) {
                return FALSE;
            }
            if (walk >= 3 || rival->cidx < duel04_CpuReachTbl16[walk]) {
                if (rival->rev & 1) {
                    return FALSE;
                }
                return player->stats.partners.frontPower == 0;
            }
            return rival->rev & 1;
    }
    return FALSE;
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck5(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 0:
            return TRUE;
        case 1:
            return TRUE;
        case 4:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl16[walk]) {
                return FALSE;
            }
            if (walk < 3 && rival->cidx >= duel04_CpuReachTbl16[walk]) {
                return TRUE;
            }
            if (!(rival->rev & 1)) {
                return player->stats.partners.frontPower == 0;
            }
            return TRUE;
    }
    return TRUE;
}

extern u8 duel04_CpuReachTbl9[];

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck6(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 0:
            return FALSE;
        case 2:
            if (walk < 5 && rival->cidx == duel04_CpuReachTbl9[walk]) {
                return TRUE;
            }
            if (walk < 5 && rival->cidx >= duel04_CpuReachTbl9[walk]) {
                return FALSE;
            }
            if (!(rival->rev & 1)) {
                return player->stats.partners.frontPower != 0;
            }
            return TRUE;
        case 5:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl18[walk]) {
                return FALSE;
            }
            if (walk >= 3 || rival->cidx < duel04_CpuReachTbl18[walk]) {
                if (rival->rev & 1) {
                    return FALSE;
                }
                return player->stats.partners.frontPower == 0;
            }
            return rival->rev & 1;
    }
    return FALSE;
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck7(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 0:
            return TRUE;
        case 2:
            return TRUE;
        case 5:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl18[walk]) {
                return FALSE;
            }
            if (walk < 3 && rival->cidx >= duel04_CpuReachTbl18[walk]) {
                return TRUE;
            }
            if (!(rival->rev & 1)) {
                return player->stats.partners.frontPower == 0;
            }
            return TRUE;
    }
    return TRUE;
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck8(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 2:
            if (walk < 5 && rival->cidx == duel04_CpuReachTbl9[walk]) {
                return FALSE;
            }
            if (walk < 5 && rival->cidx >= duel04_CpuReachTbl9[walk]) {
                return TRUE;
            }
            if (!(rival->rev & 1)) {
                return player->stats.partners.frontPower == 0;
            }
            return FALSE;
        case 1:
            if (walk < 6 && rival->cidx == duel04_CpuReachTbl7[walk]) {
                return TRUE;
            }
            if (walk >= 6 || rival->cidx > duel04_CpuReachTbl7[walk]) {
                if (!(rival->rev & 1)) {
                    return TRUE;
                }
            } else if (rival->rev & 1) {
                return TRUE;
            }
            return rival->stats.partners.frontPower == 0;
        case 3:
            return TRUE;
    }
    return TRUE;
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck9(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 1:
            if (walk >= 6 || rival->cidx == duel04_CpuReachTbl7[walk]) {
                return player->stats.partners.frontPower != 0;
            }
            if (walk >= 6 || duel04_CpuReachTbl7[walk] < rival->cidx) {
                return player->stats.partners.frontPower != 0;
            }
            return FALSE;
        case 2:
            return FALSE;
        case 3:
            return FALSE;
    }
    return FALSE;
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck10(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;
    s32 side;

    switch (rival->clink) {
        case 2:
            side = rival->rev & 1;
            return side == 0;
        case 1:
            if (walk < 6 && rival->cidx == duel04_CpuReachTbl7[walk]) {
                return TRUE;
            }
            if (walk >= 6 || rival->cidx > duel04_CpuReachTbl7[walk]) {
                if (rival->rev & 1) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            return rival->rev & 1;
        case 5:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl18[walk]) {
                return FALSE;
            }
            if (walk >= 3 || rival->cidx < duel04_CpuReachTbl18[walk]) {
                if (!(rival->rev & 1)) {
                    return player->stats.partners.frontPower == 0;
                }
                return FALSE;
            }
            return rival->rev & 1;
        default:
            return MBDRand(2.0f) != 0;
    }
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck11(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;
    s32 side;

    switch (rival->clink) {
        case 2:
            side = rival->rev & 1;
            return side == 0;
        case 1:
            if (walk < 6 && rival->cidx == duel04_CpuReachTbl7[walk]) {
                return TRUE;
            }
            if (walk >= 6 || rival->cidx > duel04_CpuReachTbl7[walk]) {
                if (rival->rev & 1) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            return rival->rev & 1;
        case 5:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl18[walk]) {
                return FALSE;
            }
            if (walk >= 3 || rival->cidx < duel04_CpuReachTbl18[walk]) {
                if (!(rival->rev & 1)) {
                    return player->stats.partners.frontPower == 0;
                }
                return FALSE;
            }
            return rival->rev & 1;
        default:
            return FALSE;
    }
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck12(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;
    s32 side;

    switch (rival->clink) {
        case 2:
            return rival->rev & 1;
        case 3:
            if (walk < 6 && rival->cidx == duel04_CpuReachTbl13[walk]) {
                return TRUE;
            }
            if (walk >= 6 || rival->cidx < duel04_CpuReachTbl13[walk]) {
                if (!(rival->rev & 1)) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            side = rival->rev & 1;
            return side == 0;
        case 6:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl20[walk]) {
                return FALSE;
            }
            if (walk >= 3 || rival->cidx < duel04_CpuReachTbl20[walk]) {
                if (!(rival->rev & 1)) {
                    return player->stats.partners.frontPower == 0;
                }
                return FALSE;
            }
            return rival->rev & 1;
        default:
            return MBDRand(2.0f) != 0;
    }
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck13(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;
    s32 side;

    switch (rival->clink) {
        case 2:
            return rival->rev & 1;
        case 3:
            if (walk < 6 && rival->cidx == duel04_CpuReachTbl13[walk]) {
                return TRUE;
            }
            if (walk >= 6 || rival->cidx < duel04_CpuReachTbl13[walk]) {
                if (!(rival->rev & 1)) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            side = rival->rev & 1;
            return side == 0;
        case 6:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl20[walk]) {
                return FALSE;
            }
            if (walk >= 3 || rival->cidx < duel04_CpuReachTbl20[walk]) {
                if (!(rival->rev & 1)) {
                    return player->stats.partners.frontPower == 0;
                }
                return FALSE;
            }
            return rival->rev & 1;
        default:
            return FALSE;
    }
}

extern u8 duel04_CpuReachTbl11[];

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck14(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 2:
            if (walk < 5 && rival->cidx == duel04_CpuReachTbl11[walk]) {
                return TRUE;
            }
            if (walk < 5 && rival->cidx <= duel04_CpuReachTbl11[walk]) {
                return FALSE;
            }
            if (rival->rev & 1) {
                return player->stats.partners.frontPower != 0;
            }
            return TRUE;
        case 3:
            if (walk < 6 && rival->cidx == duel04_CpuReachTbl13[walk]) {
                return FALSE;
            }
            if (walk >= 6 || rival->cidx < duel04_CpuReachTbl13[walk]) {
                if (rival->rev & 1) {
                    return FALSE;
                }
            } else if (!(rival->rev & 1)) {
                return FALSE;
            }
            return rival->stats.partners.frontPower != 0;
        case 4:
            return FALSE;
    }
    return FALSE;
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck15(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    if (rival->clink != 3) {
        return TRUE;
    }
    if (walk >= 6 || rival->cidx == duel04_CpuReachTbl13[walk]) {
        return player->stats.partners.frontPower == 0;
    }
    if (walk >= 6 || rival->cidx < duel04_CpuReachTbl13[walk]) {
        return player->stats.partners.frontPower == 0;
    }
    return TRUE;
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck16(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 2:
            if (walk < 5 && rival->cidx == duel04_CpuReachTbl11[walk]) {
                return TRUE;
            }
            if (walk < 5 && rival->cidx <= duel04_CpuReachTbl11[walk]) {
                return FALSE;
            }
            if (rival->rev & 1) {
                return player->stats.partners.frontPower != 0;
            }
            return TRUE;
        case 3:
            return FALSE;
        case 6:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl20[walk]) {
                return FALSE;
            }
            if (walk >= 3 || rival->cidx < duel04_CpuReachTbl20[walk]) {
                if (rival->rev & 1) {
                    return FALSE;
                }
                return player->stats.partners.frontPower == 0;
            }
            return rival->rev & 1;
    }
    return FALSE;
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck17(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 0:
            return TRUE;
        case 3:
            return TRUE;
        case 6:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl20[walk]) {
                return FALSE;
            }
            if (walk < 3 && rival->cidx >= duel04_CpuReachTbl20[walk]) {
                return TRUE;
            }
            if (!(rival->rev & 1)) {
                return player->stats.partners.frontPower == 0;
            }
            return TRUE;
    }
    return TRUE;
}

extern u8 duel04_CpuReachTbl1[];

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck18(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 0:
            if (walk < 5 && rival->cidx == duel04_CpuReachTbl1[walk]) {
                return TRUE;
            }
            if (walk < 5 && rival->cidx >= duel04_CpuReachTbl1[walk]) {
                return FALSE;
            }
            if (!(rival->rev & 1)) {
                return player->stats.partners.frontPower != 0;
            }
            return TRUE;
        case 3:
            return FALSE;
        case 7:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl22[walk]) {
                return FALSE;
            }
            if (walk >= 3 || rival->cidx < duel04_CpuReachTbl22[walk]) {
                if (rival->rev & 1) {
                    return FALSE;
                }
                return player->stats.partners.frontPower == 0;
            }
            return rival->rev & 1;
    }
    return FALSE;
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck19(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 0:
            return TRUE;
        case 3:
            return TRUE;
        case 7:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl22[walk]) {
                return FALSE;
            }
            if (walk < 3 && rival->cidx >= duel04_CpuReachTbl22[walk]) {
                return TRUE;
            }
            if (!(rival->rev & 1)) {
                return player->stats.partners.frontPower == 0;
            }
            return TRUE;
    }
    return TRUE;
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck20(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 0:
            if (walk < 5 && rival->cidx == duel04_CpuReachTbl1[walk]) {
                return FALSE;
            }
            if (walk < 5 && rival->cidx >= duel04_CpuReachTbl1[walk]) {
                return TRUE;
            }
            if (!(rival->rev & 1)) {
                return player->stats.partners.frontPower == 0;
            }
            return FALSE;
        case 3:
            if (walk < 6 && rival->cidx == duel04_CpuReachTbl15[walk]) {
                return TRUE;
            }
            if (walk >= 6 || rival->cidx > duel04_CpuReachTbl15[walk]) {
                if (!(rival->rev & 1)) {
                    return TRUE;
                }
            } else if (rival->rev & 1) {
                return TRUE;
            }
            return rival->stats.partners.frontPower == 0;
        case 7:
            return TRUE;
    }
    return TRUE;
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck21(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    if (rival->clink != 3) {
        return FALSE;
    }
    if (walk >= 6 || rival->cidx == duel04_CpuReachTbl15[walk]) {
        return player->stats.partners.frontPower != 0;
    }
    if (walk >= 6 || duel04_CpuReachTbl15[walk] < rival->cidx) {
        return player->stats.partners.frontPower != 0;
    }
    return FALSE;
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck22(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;
    s32 side;

    switch (rival->clink) {
        case 0:
            side = rival->rev & 1;
            return side == 0;
        case 3:
            if (walk < 6 && rival->cidx == duel04_CpuReachTbl15[walk]) {
                return TRUE;
            }
            if (walk >= 6 || rival->cidx > duel04_CpuReachTbl15[walk]) {
                if (rival->rev & 1) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            return rival->rev & 1;
        case 7:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl22[walk]) {
                return FALSE;
            }
            if (walk >= 3 || rival->cidx < duel04_CpuReachTbl22[walk]) {
                if (!(rival->rev & 1)) {
                    return player->stats.partners.frontPower == 0;
                }
                return FALSE;
            }
            return rival->rev & 1;
        default:
            return MBDRand(2.0f) != 0;
    }
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck23(void) {
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;
    s32 side;

    switch (rival->clink) {
        case 0:
            side = rival->rev & 1;
            return side == 0;
        case 3:
            if (walk < 6 && rival->cidx == duel04_CpuReachTbl15[walk]) {
                return TRUE;
            }
            if (walk >= 6 || rival->cidx > duel04_CpuReachTbl15[walk]) {
                if (rival->rev & 1) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            return rival->rev & 1;
        case 7:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl22[walk]) {
                return FALSE;
            }
            if (walk >= 3 || rival->cidx < duel04_CpuReachTbl22[walk]) {
                if (!(rival->rev & 1)) {
                    return player->stats.partners.frontPower == 0;
                }
                return FALSE;
            }
            return rival->rev & 1;
        default:
            return FALSE;
    }
}

extern u8 duel04_CpuReachTbl10[];
extern u8 duel04_CpuReachTbl12[];
extern u8 duel04_CpuReachTbl21[];
extern u8 duel04_CpuReachTbl0[];
extern u8 duel04_CpuReachTbl14[];
extern u8 duel04_CpuReachTbl23[];
extern u8 duel04_CpuReachTbl2[];
extern u8 duel04_CpuReachTbl4[];
extern u8 duel04_CpuReachTbl17[];
extern u8 duel04_CpuReachTbl6[];
extern u8 duel04_CpuReachTbl8[];
extern u8 duel04_CpuReachTbl19[];

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck24(void) {
    s32 cur = MBDGetCurrentPlayerIndex();
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 4:
            if (!(rival->rev & 1)) {
                if (cur == 0) {
                    return FALSE;
                }
                return MBDRand(100.0f) < 50;
            }
            if (walk >= 8 || rival->stats.partners.frontPower == 0) {
                return FALSE;
            }
            return TRUE;
        case 6:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl21[walk]) {
                return TRUE;
            }
            if (walk >= 3 || duel04_CpuReachTbl21[walk] < rival->cidx) {
                if (rival->rev & 1) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            if (cur != 0) {
                return MBDRand(100.0f) < 50;
            }
            return FALSE;
        case 2:
            if (walk >= 3 && walk < 7 && rival->cidx == duel04_CpuReachTbl10[walk]) {
                if (cur == 0) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            if (walk >= 7 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl10[walk])) {
                return player->stats.partners.frontPower != 0;
            }
            if (cur != 0) {
                if (!(rival->rev & 1) && rival->stats.partners.frontPower != 0) {
                    return FALSE;
                }
                return TRUE;
            }
            return FALSE;
        case 3:
            if (walk >= 3 && walk < 8 && rival->cidx == duel04_CpuReachTbl12[walk]) {
                return TRUE;
            }
            if (walk >= 8 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl12[walk])) {
                return player->stats.partners.frontPower != 0;
            }
            if (cur != 0) {
                if ((rival->rev & 1) && rival->stats.partners.frontPower != 0) {
                    return FALSE;
                }
                return TRUE;
            }
            return FALSE;
        default:
            if (cur == 0) {
                return FALSE;
            }
            break;
        case 5:
        case 7:
            return FALSE;
    }
    return MBDRand(100.0f) < 50;
}

extern u8 duel04_CpuReachTbl0[];
extern u8 duel04_CpuReachTbl6[];
extern u8 duel04_CpuReachTbl8[];
extern u8 duel04_CpuReachTbl14[];
extern u8 duel04_CpuReachTbl19[];
extern u8 duel04_CpuReachTbl23[];

// Computer player: shared part of the junction checks.
static inline s32 duel04_CpuBranchCheckCommonA(GW_PLAYER *player, GW_PLAYER *rival, s32 walk, s32 cur) {
    switch (rival->clink) {
        case 5:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl19[walk]) {
                return FALSE;
            }
            if (walk >= 3 || rival->cidx > duel04_CpuReachTbl19[walk]) {
                if (rival->rev & 1) {
                    return player->stats.partners.frontPower == 0;
                }
                return FALSE;
            }
            break;
        case 1:
            if (walk >= 3 && walk < 8 && rival->cidx == duel04_CpuReachTbl6[walk]) {
                return FALSE;
            }
            if (walk >= 8 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl6[walk])) {
                return player->stats.partners.frontPower == 0;
            }
            if (cur == 0) {
                // TRUE either way, but the check is needed to match
                if (rival->stats.partners.frontPower != 0) {
                    return TRUE;
                }
                return TRUE;
            }
            return rival->stats.partners.frontPower != 0;
        case 2:
            if (walk >= 3 && walk < 7 && rival->cidx == duel04_CpuReachTbl8[walk]) {
                if (cur == 0) {
                    return player->stats.partners.frontPower == 0;
                }
                return FALSE;
            }
            if (walk >= 7 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl8[walk])) {
                return player->stats.partners.frontPower == 0;
            }
            if (cur == 0) {
                // TRUE either way, but the check is needed to match
                if (rival->stats.partners.frontPower != 0) {
                    return TRUE;
                }
                return TRUE;
            }
            return rival->stats.partners.frontPower != 0;
    }
    return cur == 0;
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck25(void) {
    s32 cur = (s16)MBDGetCurrentPlayerIndex();
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 4:
            if (rival->rev & 1) {
                if (walk >= 8 || rival->stats.partners.frontPower == 0) {
                    return cur == 0;
                }
                return FALSE;
            }
            return cur == 0;
        case 7:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl23[walk]) {
                return TRUE;
            }
            if (walk >= 3 || rival->cidx > duel04_CpuReachTbl23[walk]) {
                if (rival->rev & 1) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            break;
        case 3:
            if (walk >= 3 && walk < 8 && rival->cidx == duel04_CpuReachTbl14[walk]) {
                return TRUE;
            }
            if (walk >= 8 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl14[walk])) {
                return player->stats.partners.frontPower != 0;
            }
            if (cur == 0) {
                if (!(rival->rev & 1) && rival->stats.partners.frontPower != 0) {
                    return FALSE;
                }
                return TRUE;
            }
            return FALSE;
        case 0:
            if (walk >= 3 && walk < 7 && rival->cidx == duel04_CpuReachTbl0[walk]) {
                if (cur != 0) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            if (walk >= 7 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl0[walk])) {
                return player->stats.partners.frontPower != 0;
            }
            if (cur == 0) {
                if ((rival->rev & 1) && rival->stats.partners.frontPower != 0) {
                    return FALSE;
                }
                return TRUE;
            }
            return FALSE;
    }
    return duel04_CpuBranchCheckCommonA(player, rival, walk, cur);
}

extern u8 duel04_CpuReachTbl10[];
extern u8 duel04_CpuReachTbl12[];
extern u8 duel04_CpuReachTbl21[];
extern u8 duel04_CpuReachTbl0[];
extern u8 duel04_CpuReachTbl14[];
extern u8 duel04_CpuReachTbl23[];
extern u8 duel04_CpuReachTbl2[];
extern u8 duel04_CpuReachTbl4[];
extern u8 duel04_CpuReachTbl17[];
extern u8 duel04_CpuReachTbl6[];
extern u8 duel04_CpuReachTbl8[];
extern u8 duel04_CpuReachTbl19[];

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck26(void) {
    s32 cur = MBDGetCurrentPlayerIndex();
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 5:
            if (!(rival->rev & 1)) {
                if (cur == 0) {
                    return MBDRand(100.0f) < 50;
                }
                return FALSE;
            }
            if (walk >= 8 || rival->stats.partners.frontPower == 0) {
                return FALSE;
            }
            return TRUE;
        case 7:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl23[walk]) {
                return TRUE;
            }
            if (walk >= 3 || duel04_CpuReachTbl23[walk] < rival->cidx) {
                if (rival->rev & 1) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            if (cur == 0) {
                return MBDRand(100.0f) < 50;
            }
            break;
        case 3:
            if (walk >= 3 && walk < 8 && rival->cidx == duel04_CpuReachTbl14[walk]) {
                return TRUE;
            }
            if (walk >= 8 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl14[walk])) {
                return player->stats.partners.frontPower != 0;
            }
            if (cur == 0) {
                if (!(rival->rev & 1) && rival->stats.partners.frontPower != 0) {
                    return FALSE;
                }
                return TRUE;
            }
            break;
        case 0:
            if (walk >= 3 && walk < 7 && rival->cidx == duel04_CpuReachTbl0[walk]) {
                if (cur != 0) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            if (walk >= 7 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl0[walk])) {
                return player->stats.partners.frontPower != 0;
            }
            if (cur == 0) {
                if ((rival->rev & 1) && rival->stats.partners.frontPower != 0) {
                    return FALSE;
                }
                return TRUE;
            }
            break;
        default:
            if (cur == 0) {
                return MBDRand(100.0f) < 50;
            }
            break;
        case 4:
        case 6:
            break;
    }
    return FALSE;
}

extern u8 duel04_CpuReachTbl2[];
extern u8 duel04_CpuReachTbl4[];
extern u8 duel04_CpuReachTbl10[];
extern u8 duel04_CpuReachTbl12[];
extern u8 duel04_CpuReachTbl17[];
extern u8 duel04_CpuReachTbl21[];

// Computer player: shared part of the junction checks.
static inline s32 duel04_CpuBranchCheckCommonB(GW_PLAYER *player, GW_PLAYER *rival, s32 walk, s32 cur) {
    switch (rival->clink) {
        case 6:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl21[walk]) {
                return FALSE;
            }
            if (walk >= 3 || rival->cidx > duel04_CpuReachTbl21[walk]) {
                if (rival->rev & 1) {
                    return player->stats.partners.frontPower == 0;
                }
                return FALSE;
            }
            break;
        case 2:
            if (walk >= 3 && walk < 7 && rival->cidx == duel04_CpuReachTbl10[walk]) {
                if (cur == 0) {
                    return player->stats.partners.frontPower == 0;
                }
                return FALSE;
            }
            if (walk >= 7 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl10[walk])) {
                return player->stats.partners.frontPower == 0;
            }
            if (cur == 0) {
                // TRUE either way, but the check is needed to match
                if (rival->stats.partners.frontPower != 0) {
                    return TRUE;
                }
                return TRUE;
            }
            return rival->stats.partners.frontPower != 0;
        case 3:
            if (walk >= 3 && walk < 8 && rival->cidx == duel04_CpuReachTbl12[walk]) {
                return FALSE;
            }
            if (walk >= 8 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl12[walk])) {
                return player->stats.partners.frontPower == 0;
            }
            if (cur == 0) {
                // TRUE either way, but the check is needed to match
                if (rival->stats.partners.frontPower != 0) {
                    return TRUE;
                }
                return TRUE;
            }
            return rival->stats.partners.frontPower != 0;
    }
    return cur == 0;
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck27(void) {
    s32 cur = (s16)MBDGetCurrentPlayerIndex();
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 5:
            if (rival->rev & 1) {
                if (walk >= 8 || rival->stats.partners.frontPower == 0) {
                    return cur == 0;
                }
                return FALSE;
            }
            return cur == 0;
        case 4:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl17[walk]) {
                return TRUE;
            }
            if (walk >= 3 || rival->cidx > duel04_CpuReachTbl17[walk]) {
                if (rival->rev & 1) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            break;
        case 0:
            if (walk >= 3 && walk < 7 && rival->cidx == duel04_CpuReachTbl2[walk]) {
                if (cur == 0) {
                    return TRUE;
                }
                return player->stats.partners.frontPower != 0;
            }
            if (walk >= 7 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl2[walk])) {
                return player->stats.partners.frontPower != 0;
            }
            if (cur == 0) {
                if (!(rival->rev & 1) && rival->stats.partners.frontPower != 0) {
                    return FALSE;
                }
                return TRUE;
            }
            return FALSE;
        case 1:
            if (walk >= 3 && walk < 8 && rival->cidx == duel04_CpuReachTbl4[walk]) {
                return TRUE;
            }
            if (walk >= 8 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl4[walk])) {
                return player->stats.partners.frontPower != 0;
            }
            if (cur == 0) {
                if ((rival->rev & 1) && rival->stats.partners.frontPower != 0) {
                    return FALSE;
                }
                return TRUE;
            }
            return FALSE;
    }
    return duel04_CpuBranchCheckCommonB(player, rival, walk, cur);
}

extern u8 duel04_CpuReachTbl10[];
extern u8 duel04_CpuReachTbl12[];
extern u8 duel04_CpuReachTbl21[];
extern u8 duel04_CpuReachTbl0[];
extern u8 duel04_CpuReachTbl14[];
extern u8 duel04_CpuReachTbl23[];
extern u8 duel04_CpuReachTbl2[];
extern u8 duel04_CpuReachTbl4[];
extern u8 duel04_CpuReachTbl17[];
extern u8 duel04_CpuReachTbl6[];
extern u8 duel04_CpuReachTbl8[];
extern u8 duel04_CpuReachTbl19[];

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck28(void) {
    s32 cur = MBDGetCurrentPlayerIndex();
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 6:
            if (!(rival->rev & 1)) {
                if (cur == 0) {
                    return MBDRand(100.0f) < 50;
                }
                return FALSE;
            }
            if (walk >= 8 || rival->stats.partners.frontPower == 0) {
                return FALSE;
            }
            return TRUE;
        case 4:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl17[walk]) {
                return TRUE;
            }
            if (walk >= 3 || duel04_CpuReachTbl17[walk] < rival->cidx) {
                if (rival->rev & 1) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            if (cur == 0) {
                return MBDRand(100.0f) < 50;
            }
            break;
        case 0:
            if (walk >= 3 && walk < 7 && rival->cidx == duel04_CpuReachTbl2[walk]) {
                if (cur == 0) {
                    return TRUE;
                }
                return player->stats.partners.frontPower != 0;
            }
            if (walk >= 7 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl2[walk])) {
                return player->stats.partners.frontPower != 0;
            }
            if (cur == 0) {
                if (!(rival->rev & 1) && rival->stats.partners.frontPower != 0) {
                    return FALSE;
                }
                return TRUE;
            }
            break;
        case 1:
            if (walk >= 3 && walk < 8 && rival->cidx == duel04_CpuReachTbl4[walk]) {
                return TRUE;
            }
            if (walk >= 8 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl4[walk])) {
                return player->stats.partners.frontPower != 0;
            }
            if (cur == 0) {
                if ((rival->rev & 1) && rival->stats.partners.frontPower != 0) {
                    return FALSE;
                }
                return TRUE;
            }
            break;
        default:
            if (cur == 0) {
                return MBDRand(100.0f) < 50;
            }
            break;
        case 5:
        case 7:
            break;
    }
    return FALSE;
}

extern u8 duel04_CpuReachTbl0[];
extern u8 duel04_CpuReachTbl6[];
extern u8 duel04_CpuReachTbl8[];
extern u8 duel04_CpuReachTbl14[];
extern u8 duel04_CpuReachTbl19[];
extern u8 duel04_CpuReachTbl23[];

// Computer player: shared part of the junction checks.
static inline s32 duel04_CpuBranchCheckCommonC(GW_PLAYER *player, GW_PLAYER *rival, s32 walk, s32 cur) {
    switch (rival->clink) {
        case 7:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl23[walk]) {
                return FALSE;
            }
            if (walk >= 3 || rival->cidx > duel04_CpuReachTbl23[walk]) {
                if (rival->rev & 1) {
                    return player->stats.partners.frontPower == 0;
                }
                return FALSE;
            }
            break;
        case 3:
            if (walk >= 3 && walk < 8 && rival->cidx == duel04_CpuReachTbl14[walk]) {
                return FALSE;
            }
            if (walk >= 8 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl14[walk])) {
                return player->stats.partners.frontPower == 0;
            }
            if (cur == 0) {
                return rival->stats.partners.frontPower != 0;
            }
            return TRUE;
        case 0:
            if (walk >= 3 && walk < 7 && rival->cidx == duel04_CpuReachTbl0[walk]) {
                if (cur != 0) {
                    return player->stats.partners.frontPower == 0;
                }
                return FALSE;
            }
            if (walk >= 7 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl0[walk])) {
                return player->stats.partners.frontPower == 0;
            }
            if (cur == 0) {
                return rival->stats.partners.frontPower != 0;
            }
            return TRUE;
    }
    return cur != 0;
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck29(void) {
    s32 cur = (s16)MBDGetCurrentPlayerIndex();
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;
    s32 pad[8];

    switch (rival->clink) {
        case 6:
            if (rival->rev & 1) {
                if (walk >= 8 || rival->stats.partners.frontPower == 0) {
                    return cur != 0;
                }
                return FALSE;
            }
            return cur != 0;
        case 5:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl19[walk]) {
                return TRUE;
            }
            if (walk >= 3 || rival->cidx > duel04_CpuReachTbl19[walk]) {
                if (rival->rev & 1) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            break;
        case 1:
            if (walk >= 3 && walk < 8 && rival->cidx == duel04_CpuReachTbl6[walk]) {
                return TRUE;
            }
            if (walk >= 8 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl6[walk])) {
                return player->stats.partners.frontPower != 0;
            }
            if (cur != 0) {
                if (!(rival->rev & 1) && rival->stats.partners.frontPower != 0) {
                    return FALSE;
                }
                return TRUE;
            }
            return FALSE;
        case 2:
            if (walk >= 3 && walk < 7 && rival->cidx == duel04_CpuReachTbl8[walk]) {
                if (cur == 0) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            if (walk >= 7 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl8[walk])) {
                return player->stats.partners.frontPower != 0;
            }
            if (cur != 0) {
                if ((rival->rev & 1) && rival->stats.partners.frontPower != 0) {
                    return FALSE;
                }
                return TRUE;
            }
            return FALSE;
    }
    return duel04_CpuBranchCheckCommonC(player, rival, walk, cur);
}

extern u8 duel04_CpuReachTbl10[];
extern u8 duel04_CpuReachTbl12[];
extern u8 duel04_CpuReachTbl21[];
extern u8 duel04_CpuReachTbl0[];
extern u8 duel04_CpuReachTbl14[];
extern u8 duel04_CpuReachTbl23[];
extern u8 duel04_CpuReachTbl2[];
extern u8 duel04_CpuReachTbl4[];
extern u8 duel04_CpuReachTbl17[];
extern u8 duel04_CpuReachTbl6[];
extern u8 duel04_CpuReachTbl8[];
extern u8 duel04_CpuReachTbl19[];

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck30(void) {
    s32 cur = MBDGetCurrentPlayerIndex();
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;

    switch (rival->clink) {
        case 7:
            if (!(rival->rev & 1)) {
                if (cur == 0) {
                    return FALSE;
                }
                return MBDRand(100.0f) < 50;
            }
            if (walk >= 8 || rival->stats.partners.frontPower == 0) {
                return FALSE;
            }
            return TRUE;
        case 5:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl19[walk]) {
                return TRUE;
            }
            if (walk >= 3 || duel04_CpuReachTbl19[walk] < rival->cidx) {
                if (rival->rev & 1) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            if (cur != 0) {
                return MBDRand(100.0f) < 50;
            }
            return FALSE;
        case 1:
            if (walk >= 3 && walk < 8 && rival->cidx == duel04_CpuReachTbl6[walk]) {
                return TRUE;
            }
            if (walk >= 8 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl6[walk])) {
                return player->stats.partners.frontPower != 0;
            }
            if (cur != 0) {
                if (!(rival->rev & 1) && rival->stats.partners.frontPower != 0) {
                    return FALSE;
                }
                return TRUE;
            }
            return FALSE;
        case 2:
            if (walk >= 3 && walk < 7 && rival->cidx == duel04_CpuReachTbl8[walk]) {
                if (cur == 0) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            if (walk >= 7 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl8[walk])) {
                return player->stats.partners.frontPower != 0;
            }
            if (cur != 0) {
                if ((rival->rev & 1) && rival->stats.partners.frontPower != 0) {
                    return FALSE;
                }
                return TRUE;
            }
            return FALSE;
        default:
            if (cur == 0) {
                return FALSE;
            }
            break;
        case 4:
        case 6:
            return FALSE;
    }
    return MBDRand(100.0f) < 50;
}

extern u8 duel04_CpuReachTbl2[];
extern u8 duel04_CpuReachTbl4[];
extern u8 duel04_CpuReachTbl10[];
extern u8 duel04_CpuReachTbl12[];
extern u8 duel04_CpuReachTbl17[];
extern u8 duel04_CpuReachTbl21[];

// Computer player: shared part of the junction checks.
static inline s32 duel04_CpuBranchCheckCommonD(GW_PLAYER *player, GW_PLAYER *rival, s32 walk, s32 cur) {
    switch (rival->clink) {
        case 4:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl17[walk]) {
                return FALSE;
            }
            if (walk >= 3 || rival->cidx > duel04_CpuReachTbl17[walk]) {
                if (rival->rev & 1) {
                    return player->stats.partners.frontPower == 0;
                }
                return FALSE;
            }
            break;
        case 0:
            if (walk >= 3 && walk < 7 && rival->cidx == duel04_CpuReachTbl2[walk]) {
                if (cur == 0) {
                    return FALSE;
                }
                return player->stats.partners.frontPower == 0;
            }
            if (walk >= 7 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl2[walk])) {
                return player->stats.partners.frontPower == 0;
            }
            if (cur == 0) {
                return rival->stats.partners.frontPower != 0;
            }
            return TRUE;
        case 1:
            if (walk >= 3 && walk < 8 && rival->cidx == duel04_CpuReachTbl4[walk]) {
                return FALSE;
            }
            if (walk >= 8 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl4[walk])) {
                return player->stats.partners.frontPower == 0;
            }
            if (cur == 0) {
                return rival->stats.partners.frontPower != 0;
            }
            return TRUE;
    }
    return cur != 0;
}

// Computer player: decide at a junction from where the opponent stands.
s32 duel04_CpuBranchCheck31(void) {
    s32 cur = (s16)MBDGetCurrentPlayerIndex();
    s32 other = (s16)(MBDGetCurrentPlayerIndex() ^ 1);
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    GW_PLAYER *rival = MBDGetPlayerStruct(other);
    s32 walk = mbWalkNum;
    s32 pad[8];

    switch (rival->clink) {
        case 7:
            if (rival->rev & 1) {
                if (walk >= 8 || rival->stats.partners.frontPower == 0) {
                    return cur != 0;
                }
                return FALSE;
            }
            return cur != 0;
        case 6:
            if (walk < 3 && rival->cidx == duel04_CpuReachTbl21[walk]) {
                return TRUE;
            }
            if (walk >= 3 || rival->cidx > duel04_CpuReachTbl21[walk]) {
                if (rival->rev & 1) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            break;
        case 2:
            if (walk >= 3 && walk < 7 && rival->cidx == duel04_CpuReachTbl10[walk]) {
                if (cur == 0) {
                    return player->stats.partners.frontPower != 0;
                }
                return TRUE;
            }
            if (walk >= 7 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl10[walk])) {
                return player->stats.partners.frontPower != 0;
            }
            if (cur != 0) {
                if (!(rival->rev & 1) && rival->stats.partners.frontPower != 0) {
                    return FALSE;
                }
                return TRUE;
            }
            return FALSE;
        case 3:
            if (walk >= 3 && walk < 8 && rival->cidx == duel04_CpuReachTbl12[walk]) {
                return TRUE;
            }
            if (walk >= 8 || (walk >= 3 && rival->cidx > duel04_CpuReachTbl12[walk])) {
                return player->stats.partners.frontPower != 0;
            }
            if (cur != 0) {
                if ((rival->rev & 1) && rival->stats.partners.frontPower != 0) {
                    return FALSE;
                }
                return TRUE;
            }
            return FALSE;
    }
    return duel04_CpuBranchCheckCommonD(player, rival, walk, cur);
}

s16 MBDMasuLinkMasuIdGet(u16, u16);
void MBDPlayerRevFlagClear(void);
void MBDMoveNextMasuSet(s32, s32, s32);
void MBDPlayerRevFlagSet(void);
void MBDPartnerFrontReturnExec(s32);
void MBDArrowSelKill(s32);
void MBDArrowSelMesgSend(s32, s32);
void MBDArrowSelStart(s32, s32, s32);
s32 MBDArrowSelWait(s32);
s32 MBDArrowSelSpacesExec(s32, void *);
s16 MBDAiChoiceEval(void *);
extern u8 duel04_CpuRuleTbl0[];
extern u8 duel04_CpuRuleTbl1[];
extern u8 duel04_CpuRuleTbl2[];
extern u8 duel04_BranchMasuList0[];
extern u8 duel04_BranchMasuList1[];
extern u8 duel04_BranchMasuList2[];

// Choose the way on from a junction, depending on which space the player came from.
void duel04_JunctionEventExec0(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 masu;
    s32 h;
    s32 res;
    s32 i;

    masu = MBDMasuLinkMasuIdGet(player->blink, player->bidx);
    MBDPlayerRevFlagClear();
    switch (masu) {
        case 20:
            MBDPlayerMotionSet(-1, -1, 2);
            MBDMoveNextMasuSet(-1, 1, 0);
            HuPrcVSleep();
            duel04_BranchHelpCreate();
            h = MBDArrowSelSpacesExec(GwSystem.current_player_index, duel04_BranchMasuList0);
            MBDArrowSelStart(h, GwSystem.current_player_index, 0);
            if (MBDPlayerComCheck(-1) != 0) {
                s32 n = MBDAiChoiceEval(duel04_CpuRuleTbl0);
                for (i = 0; i < n; i++) {
                    MBDArrowSelMesgSend(h, -2);
                }
                MBDArrowSelMesgSend(h, -4);
            }
            res = MBDArrowSelWait(h);
            MBDArrowSelKill(h);
            duel04_BranchHelpKill();
            if (res != 0) {
                MBDMasuLinkFind(22, &player->nlink, &player->nidx);
                MBDPartnerFrontReturnExec(GwSystem.current_player_index);
            }
            break;
        case 22:
            MBDPlayerMotionSet(-1, -1, 2);
            MBDMoveNextMasuSet(-1, 0, 4);
            HuPrcVSleep();
            duel04_BranchHelpCreate();
            h = MBDArrowSelSpacesExec(GwSystem.current_player_index, duel04_BranchMasuList1);
            MBDArrowSelStart(h, GwSystem.current_player_index, 0);
            if (MBDPlayerComCheck(-1) != 0) {
                s32 n = MBDAiChoiceEval(duel04_CpuRuleTbl1);
                for (i = 0; i < n; i++) {
                    MBDArrowSelMesgSend(h, -2);
                }
                MBDArrowSelMesgSend(h, -4);
            }
            res = MBDArrowSelWait(h);
            MBDArrowSelKill(h);
            duel04_BranchHelpKill();
            if (res != 0) {
                MBDMasuLinkFind(18, &player->nlink, &player->nidx);
                MBDPartnerFrontReturnExec(GwSystem.current_player_index);
            } else {
                MBDPlayerRevFlagSet();
            }
            break;
        default:
            MBDPlayerMotionSet(-1, -1, 2);
            MBDMoveNextMasuSet(-1, 0, 4);
            HuPrcVSleep();
            duel04_BranchHelpCreate();
            h = MBDArrowSelSpacesExec(GwSystem.current_player_index, duel04_BranchMasuList2);
            MBDArrowSelStart(h, GwSystem.current_player_index, 0);
            if (MBDPlayerComCheck(-1) != 0) {
                s32 n = MBDAiChoiceEval(duel04_CpuRuleTbl2);
                for (i = 0; i < n; i++) {
                    MBDArrowSelMesgSend(h, -2);
                }
                MBDArrowSelMesgSend(h, -4);
            }
            res = MBDArrowSelWait(h);
            MBDArrowSelKill(h);
            duel04_BranchHelpKill();
            if (res != 0) {
                MBDMasuLinkFind(22, &player->nlink, &player->nidx);
                MBDPartnerFrontReturnExec(GwSystem.current_player_index);
            } else {
                MBDPlayerRevFlagSet();
            }
            break;
    }
}

extern u8 duel04_CpuRuleTbl3[];
extern u8 duel04_CpuRuleTbl4[];
extern u8 duel04_CpuRuleTbl5[];
extern u8 duel04_BranchMasuList3[];
extern u8 duel04_BranchMasuList4[];
extern u8 duel04_BranchMasuList5[];

// Choose the way on from a junction, depending on which space the player came from.
void duel04_JunctionEventExec1(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 masu;
    s32 h;
    s32 res;
    s32 i;

    masu = MBDMasuLinkMasuIdGet(player->blink, player->bidx);
    MBDPlayerRevFlagClear();
    switch (masu) {
        case 0xE:
            MBDPlayerMotionSet(-1, -1, 2);
            MBDMoveNextMasuSet(-1, 2, 0);
            HuPrcVSleep();
            duel04_BranchHelpCreate();
            h = MBDArrowSelSpacesExec(GwSystem.current_player_index, duel04_BranchMasuList3);
            MBDArrowSelStart(h, GwSystem.current_player_index, 0);
            if (MBDPlayerComCheck(-1) != 0) {
                s32 n = MBDAiChoiceEval(duel04_CpuRuleTbl3);
                for (i = 0; i < n; i++) {
                    MBDArrowSelMesgSend(h, -2);
                }
                MBDArrowSelMesgSend(h, -4);
            }
            res = MBDArrowSelWait(h);
            MBDArrowSelKill(h);
            duel04_BranchHelpKill();
            if (res != 0) {
                MBDMasuLinkFind(12, &player->nlink, &player->nidx);
                MBDPartnerFrontReturnExec(GwSystem.current_player_index);
            }
            break;
        case 0xC:
            MBDPlayerMotionSet(-1, -1, 2);
            MBDMoveNextMasuSet(-1, 1, 4);
            HuPrcVSleep();
            duel04_BranchHelpCreate();
            h = MBDArrowSelSpacesExec(GwSystem.current_player_index, duel04_BranchMasuList4);
            MBDArrowSelStart(h, GwSystem.current_player_index, 0);
            if (MBDPlayerComCheck(-1) != 0) {
                s32 n = MBDAiChoiceEval(duel04_CpuRuleTbl4);
                for (i = 0; i < n; i++) {
                    MBDArrowSelMesgSend(h, -2);
                }
                MBDArrowSelMesgSend(h, -4);
            }
            res = MBDArrowSelWait(h);
            MBDArrowSelKill(h);
            duel04_BranchHelpKill();
            if (res != 0) {
                MBDMasuLinkFind(11, &player->nlink, &player->nidx);
                MBDPartnerFrontReturnExec(GwSystem.current_player_index);
            } else {
                MBDPlayerRevFlagSet();
            }
            break;
        default:
            MBDPlayerMotionSet(-1, -1, 2);
            MBDMoveNextMasuSet(-1, 1, 4);
            HuPrcVSleep();
            duel04_BranchHelpCreate();
            h = MBDArrowSelSpacesExec(GwSystem.current_player_index, duel04_BranchMasuList5);
            MBDArrowSelStart(h, GwSystem.current_player_index, 0);
            if (MBDPlayerComCheck(-1) != 0) {
                s32 n = MBDAiChoiceEval(duel04_CpuRuleTbl5);
                for (i = 0; i < n; i++) {
                    MBDArrowSelMesgSend(h, -2);
                }
                MBDArrowSelMesgSend(h, -4);
            }
            res = MBDArrowSelWait(h);
            MBDArrowSelKill(h);
            duel04_BranchHelpKill();
            if (res != 0) {
                MBDMasuLinkFind(12, &player->nlink, &player->nidx);
                MBDPartnerFrontReturnExec(GwSystem.current_player_index);
            } else {
                MBDPlayerRevFlagSet();
            }
            break;
    }
}

extern u8 duel04_CpuRuleTbl6[];
extern u8 duel04_CpuRuleTbl7[];
extern u8 duel04_CpuRuleTbl8[];
extern u8 duel04_BranchMasuList6[];
extern u8 duel04_BranchMasuList7[];
extern u8 duel04_BranchMasuList8[];

// Choose the way on from a junction, depending on which space the player came from.
void duel04_JunctionEventExec2(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 masu;
    s32 h;
    s32 res;
    s32 i;

    masu = MBDMasuLinkMasuIdGet(player->blink, player->bidx);
    MBDPlayerRevFlagClear();
    switch (masu) {
        case 8:
            MBDPlayerMotionSet(-1, -1, 2);
            MBDMoveNextMasuSet(-1, 3, 0);
            HuPrcVSleep();
            duel04_BranchHelpCreate();
            h = MBDArrowSelSpacesExec(GwSystem.current_player_index, duel04_BranchMasuList6);
            MBDArrowSelStart(h, GwSystem.current_player_index, 0);
            if (MBDPlayerComCheck(-1) != 0) {
                s32 n = MBDAiChoiceEval(duel04_CpuRuleTbl6);
                for (i = 0; i < n; i++) {
                    MBDArrowSelMesgSend(h, -2);
                }
                MBDArrowSelMesgSend(h, -4);
            }
            res = MBDArrowSelWait(h);
            MBDArrowSelKill(h);
            duel04_BranchHelpKill();
            if (res != 0) {
                MBDMasuLinkFind(6, &player->nlink, &player->nidx);
                MBDPartnerFrontReturnExec(GwSystem.current_player_index);
            }
            break;
        case 6:
            MBDPlayerMotionSet(-1, -1, 2);
            MBDMoveNextMasuSet(-1, 2, 4);
            HuPrcVSleep();
            duel04_BranchHelpCreate();
            h = MBDArrowSelSpacesExec(GwSystem.current_player_index, duel04_BranchMasuList7);
            MBDArrowSelStart(h, GwSystem.current_player_index, 0);
            if (MBDPlayerComCheck(-1) != 0) {
                s32 n = MBDAiChoiceEval(duel04_CpuRuleTbl7);
                for (i = 0; i < n; i++) {
                    MBDArrowSelMesgSend(h, -2);
                }
                MBDArrowSelMesgSend(h, -4);
            }
            res = MBDArrowSelWait(h);
            MBDArrowSelKill(h);
            duel04_BranchHelpKill();
            if (res != 0) {
                MBDMasuLinkFind(5, &player->nlink, &player->nidx);
                MBDPartnerFrontReturnExec(GwSystem.current_player_index);
            } else {
                MBDPlayerRevFlagSet();
            }
            break;
        default:
            MBDPlayerMotionSet(-1, -1, 2);
            MBDMoveNextMasuSet(-1, 2, 4);
            HuPrcVSleep();
            duel04_BranchHelpCreate();
            h = MBDArrowSelSpacesExec(GwSystem.current_player_index, duel04_BranchMasuList8);
            MBDArrowSelStart(h, GwSystem.current_player_index, 0);
            if (MBDPlayerComCheck(-1) != 0) {
                s32 n = MBDAiChoiceEval(duel04_CpuRuleTbl8);
                for (i = 0; i < n; i++) {
                    MBDArrowSelMesgSend(h, -2);
                }
                MBDArrowSelMesgSend(h, -4);
            }
            res = MBDArrowSelWait(h);
            MBDArrowSelKill(h);
            duel04_BranchHelpKill();
            if (res != 0) {
                MBDMasuLinkFind(6, &player->nlink, &player->nidx);
                MBDPartnerFrontReturnExec(GwSystem.current_player_index);
            } else {
                MBDPlayerRevFlagSet();
            }
            break;
    }
}

extern u8 duel04_CpuRuleTbl9[];
extern u8 duel04_CpuRuleTbl10[];
extern u8 duel04_CpuRuleTbl11[];
extern u8 duel04_BranchMasuList9[];
extern u8 duel04_BranchMasuList10[];
extern u8 duel04_BranchMasuList11[];

// Choose the way on from a junction, depending on which space the player came from.
void duel04_JunctionEventExec3(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 masu;
    s32 h;
    s32 res;
    s32 i;

    masu = MBDMasuLinkMasuIdGet(player->blink, player->bidx);
    MBDPlayerRevFlagClear();
    switch (masu) {
        case 3:
            MBDPlayerMotionSet(-1, -1, 2);
            MBDMoveNextMasuSet(-1, 0, 0);
            HuPrcVSleep();
            duel04_BranchHelpCreate();
            h = MBDArrowSelSpacesExec(GwSystem.current_player_index, duel04_BranchMasuList9);
            MBDArrowSelStart(h, GwSystem.current_player_index, 0);
            if (MBDPlayerComCheck(-1) != 0) {
                s32 n = MBDAiChoiceEval(duel04_CpuRuleTbl9);
                for (i = 0; i < n; i++) {
                    MBDArrowSelMesgSend(h, -2);
                }
                MBDArrowSelMesgSend(h, -4);
            }
            res = MBDArrowSelWait(h);
            MBDArrowSelKill(h);
            duel04_BranchHelpKill();
            if (res != 0) {
                MBDMasuLinkFind(24, &player->nlink, &player->nidx);
                MBDPartnerFrontReturnExec(GwSystem.current_player_index);
            }
            break;
        case 24:
            MBDPlayerMotionSet(-1, -1, 2);
            MBDMoveNextMasuSet(-1, 3, 4);
            HuPrcVSleep();
            duel04_BranchHelpCreate();
            h = MBDArrowSelSpacesExec(GwSystem.current_player_index, duel04_BranchMasuList10);
            MBDArrowSelStart(h, GwSystem.current_player_index, 0);
            if (MBDPlayerComCheck(-1) != 0) {
                s32 n = MBDAiChoiceEval(duel04_CpuRuleTbl10);
                for (i = 0; i < n; i++) {
                    MBDArrowSelMesgSend(h, -2);
                }
                MBDArrowSelMesgSend(h, -4);
            }
            res = MBDArrowSelWait(h);
            MBDArrowSelKill(h);
            duel04_BranchHelpKill();
            if (res != 0) {
                MBDMasuLinkFind(1, &player->nlink, &player->nidx);
                MBDPartnerFrontReturnExec(GwSystem.current_player_index);
            } else {
                MBDPlayerRevFlagSet();
            }
            break;
        default:
            MBDPlayerMotionSet(-1, -1, 2);
            MBDMoveNextMasuSet(-1, 3, 4);
            HuPrcVSleep();
            duel04_BranchHelpCreate();
            h = MBDArrowSelSpacesExec(GwSystem.current_player_index, duel04_BranchMasuList11);
            MBDArrowSelStart(h, GwSystem.current_player_index, 0);
            if (MBDPlayerComCheck(-1) != 0) {
                s32 n = MBDAiChoiceEval(duel04_CpuRuleTbl11);
                for (i = 0; i < n; i++) {
                    MBDArrowSelMesgSend(h, -2);
                }
                MBDArrowSelMesgSend(h, -4);
            }
            res = MBDArrowSelWait(h);
            MBDArrowSelKill(h);
            duel04_BranchHelpKill();
            if (res != 0) {
                MBDMasuLinkFind(24, &player->nlink, &player->nidx);
                MBDPartnerFrontReturnExec(GwSystem.current_player_index);
            } else {
                MBDPlayerRevFlagSet();
            }
            break;
    }
}

// Path rule: set the next two spaces when walking in reverse.
void duel04_LinkRule0(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);

    if (player->rev & 1) {
        MBDMasuLinkFind(0x21, &player->nlink, &player->nidx);
        MBDMasuLinkFind(3, &player->nnlink, &player->nnidx);
    }
}

// Path rule: set the next two spaces when walking in reverse.
void duel04_LinkRule1(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);

    if (!(player->rev & 1)) {
        MBDMasuLinkFind(0x1E, &player->nlink, &player->nidx);
        MBDMasuLinkFind(0x12, &player->nnlink, &player->nnidx);
    }
}

// Path rule: set the next two spaces when walking in reverse.
void duel04_LinkRule2(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);

    if (player->rev & 1) {
        MBDMasuLinkFind(30, &player->nlink, &player->nidx);
        MBDMasuLinkFind(20, &player->nnlink, &player->nnidx);
    }
}

// Path rule: set the next two spaces when walking in reverse.
void duel04_LinkRule3(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);

    if (!(player->rev & 1)) {
        MBDMasuLinkFind(0x25, &player->nlink, &player->nidx);
        MBDMasuLinkFind(0xB, &player->nnlink, &player->nnidx);
    }
}

// Path rule: set the next two spaces when walking in reverse.
void duel04_LinkRule4(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);

    if (player->rev & 1) {
        MBDMasuLinkFind(0x25, &player->nlink, &player->nidx);
        MBDMasuLinkFind(0xE, &player->nnlink, &player->nnidx);
    }
}

// Path rule: set the next two spaces when walking in reverse.
void duel04_LinkRule5(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);

    if (!(player->rev & 1)) {
        MBDMasuLinkFind(0x22, &player->nlink, &player->nidx);
        MBDMasuLinkFind(5, &player->nnlink, &player->nnidx);
    }
}

// Path rule: set the next two spaces when walking in reverse.
void duel04_LinkRule6(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);

    if (player->rev & 1) {
        MBDMasuLinkFind(0x22, &player->nlink, &player->nidx);
        MBDMasuLinkFind(8, &player->nnlink, &player->nnidx);
    }
}

// Path rule: set the next two spaces when walking in reverse.
void duel04_LinkRule7(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);

    if (!(player->rev & 1)) {
        MBDMasuLinkFind(0x21, &player->nlink, &player->nidx);
        MBDMasuLinkFind(1, &player->nnlink, &player->nnidx);
    }
}

// Path rule: pick the next spaces by walking direction.
void duel04_LinkRule8(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 event;

    if (!(player->rev & 1)) {
        event = 0x20;
    } else {
        MBDMasuLinkFind(0x1e, &player->nlink, &player->nidx);
        event = 0x14;
    }
    MBDMasuLinkFind(event, &player->nnlink, &player->nnidx);
}

// Path rule: pick the next spaces by walking direction.
void duel04_LinkRule9(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 mesNo;

    if (!(player->rev & 1)) {
        MBDMasuLinkFind(32, &player->nlink, &player->nidx);
        mesNo = 7;
    } else {
        mesNo = 30;
    }
    MBDMasuLinkFind(mesNo, &player->nnlink, &player->nnidx);
}

// Path rule: pick the next spaces by walking direction.
void duel04_LinkRule10(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 event;

    if (!(player->rev & 1)) {
        event = 0x20;
    } else {
        MBDMasuLinkFind(0x25, &player->nlink, &player->nidx);
        event = 0xe;
    }
    MBDMasuLinkFind(event, &player->nnlink, &player->nnidx);
}

// Path rule: pick the next spaces by walking direction.
void duel04_LinkRule11(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 mesNo;

    if (!(player->rev & 1)) {
        MBDMasuLinkFind(32, &player->nlink, &player->nidx);
        mesNo = 25;
    } else {
        mesNo = 37;
    }
    MBDMasuLinkFind(mesNo, &player->nnlink, &player->nnidx);
}

// Path rule: pick the next spaces by walking direction.
void duel04_LinkRule12(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 event;

    if (!(player->rev & 1)) {
        event = 0x20;
    } else {
        MBDMasuLinkFind(0x22, &player->nlink, &player->nidx);
        event = 0x8;
    }
    MBDMasuLinkFind(event, &player->nnlink, &player->nnidx);
}

// Path rule: pick the next spaces by walking direction.
void duel04_LinkRule13(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 mesNo;

    if (!(player->rev & 1)) {
        MBDMasuLinkFind(32, &player->nlink, &player->nidx);
        mesNo = 19;
    } else {
        mesNo = 34;
    }
    MBDMasuLinkFind(mesNo, &player->nnlink, &player->nnidx);
}

// Path rule: pick the next spaces by walking direction.
void duel04_LinkRule14(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 event;

    if (!(player->rev & 1)) {
        event = 0x20;
    } else {
        MBDMasuLinkFind(0x21, &player->nlink, &player->nidx);
        event = 0x3;
    }
    MBDMasuLinkFind(event, &player->nnlink, &player->nnidx);
}

// Path rule: pick the next spaces by walking direction.
void duel04_LinkRule15(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 event;

    if (!(player->rev & 1)) {
        MBDMasuLinkFind(0x20, &player->nlink, &player->nidx);
        event = 0xD;
    } else {
        event = 0x21;
    }
    MBDMasuLinkFind(event, &player->nnlink, &player->nnidx);
}

// Path rule: set the space after next when walking forward.
void duel04_LinkRule16(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);

    if (!(player->rev & 1)) {
        MBDMasuLinkFind(0x1E, &player->nnlink, &player->nnidx);
    }
}

// Path rule: set the space after next when walking forward.
void duel04_LinkRule17(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);

    if (player->rev & 1) {
        MBDMasuLinkFind(0x21, &player->nnlink, &player->nnidx);
    }
}

// Path rule: set the space after next when walking forward.
void duel04_LinkRule18(void) {
    GW_PLAYER *temp_v0;

    temp_v0 = MBDGetPlayerStruct(-1);
    if (!(temp_v0->rev & 1)) {
        MBDMasuLinkFind(0x21, &temp_v0->nnlink, &temp_v0->nnidx);
    }
}

// Path rule: set the space after next when walking forward.
void duel04_LinkRule19(void) {
    GW_PLAYER *temp_v0;

    temp_v0 = MBDGetPlayerStruct(-1);
    if (temp_v0->rev & 1) {
        MBDMasuLinkFind(0x22, &temp_v0->nnlink, &temp_v0->nnidx);
    }
}

// Path rule: set the space after next when walking forward.
void duel04_LinkRule20(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);

    if (!(player->rev & 1)) {
        MBDMasuLinkFind(0x22, &player->nnlink, &player->nnidx);
    }
}

// Path rule: set the space after next when walking forward.
void duel04_LinkRule21(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);

    if (player->rev & 1) {
        MBDMasuLinkFind(0x25, &player->nnlink, &player->nnidx);
    }
}

// Path rule: set the space after next when walking forward.
void duel04_LinkRule22(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);

    if (!(player->rev & 1)) {
        MBDMasuLinkFind(0x25, &player->nnlink, &player->nnidx);
    }
}

// Path rule: set the space after next when walking forward.
void duel04_LinkRule23(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);

    if (player->rev & 1) {
        MBDMasuLinkFind(0x1E, &player->nnlink, &player->nnidx);
    }
}

// Does nothing.
void duel04_EventStub(s8 *link, s8 *idx) {
}

// Check whether the opponent is on the next space.
s32 duel04_OpponentAheadCheck(void) {
    s32 current = GwSystem.current_player_index;
    s32 other = (current + 1) & 1;
    GW_PLAYER *player = MBDGetPlayerStruct(current);
    GW_PLAYER *opponent = MBDGetPlayerStruct(other);

    if (player->nlink == opponent->clink && player->nidx == opponent->cidx) {
        s32 dir;
        if (player->rev & 1) {
            s32 b = opponent->rev & 1;
            dir = b == 0;
        } else {
            dir = opponent->rev & 1;
        }
        return -dir & 3;
    }
    return -1;
}

extern u8 duel04_BranchMasuList12[];
extern u8 duel04_CpuRuleTbl12[];
extern u8 duel04_CpuRuleTbl13[];
extern u8 duel04_BranchMasuList13[];
extern u8 duel04_CpuRuleTbl14[];
extern u8 duel04_CpuRuleTbl15[];
extern u8 duel04_BranchMasuList14[];
extern u8 duel04_CpuRuleTbl16[];
extern u8 duel04_CpuRuleTbl17[];
extern u8 duel04_BranchMasuList15[];
extern u8 duel04_CpuRuleTbl18[];
extern u8 duel04_CpuRuleTbl19[];

// Choose the way on from a junction, depending on which space the player came from.
void duel04_JunctionEventExec4(void) {
    GW_PLAYER *player;
    s32 masu;
    s32 cur;
    s32 result;
    s32 win;
    s32 count;
    s32 i;

    player = MBDGetPlayerStruct(-1);
    masu = MBDMasuLinkMasuIdGet(player->blink, player->bidx);
    cur = MBDGetCurrentPlayerIndex();
    MBDPlayerRevFlagClear();
    switch (masu) {
        case 19: {
            s16 idx = cur;

            MBDPlayerMotionSet(-1, -1, 2);
            MBDMasuLinkFind(7, &player->nlink, &player->nidx);
            HuPrcVSleep();
            duel04_BranchHelpCreate();
            win = MBDArrowSelSpacesExec(idx, duel04_BranchMasuList12);
            MBDArrowSelStart(win, idx, 0);
            if (MBDPlayerComCheck(-1) != 0) {
                count = MBDAiChoiceEval(duel04_CpuRuleTbl12);
                if (count != 0) {
                    count = 1;
                    if (MBDAiChoiceEval(duel04_CpuRuleTbl13) != 0) {
                        count = 2;
                    }
                } else {
                    count = 0;
                }
                for (i = 0; i < count; i++) {
                    MBDArrowSelMesgSend(win, -2);
                }
                MBDArrowSelMesgSend(win, -4);
            }
            result = MBDArrowSelWait(win);
            MBDArrowSelKill(win);
            duel04_BranchHelpKill();
            if (result != 0) {
                if (result == 1) {
                    MBDMasuLinkFind(25, &player->nlink, &player->nidx);
                } else {
                    MBDMasuLinkFind(13, &player->nlink, &player->nidx);
                }
                MBDPartnerFrontReturnExec(cur);
            }
            MBDPlayerRevFlagSet();
            break;
        }
        case 13: {
            s16 idx = cur;

            MBDPlayerMotionSet(-1, -1, 2);
            MBDMasuLinkFind(25, &player->nlink, &player->nidx);
            HuPrcVSleep();
            duel04_BranchHelpCreate();
            win = MBDArrowSelSpacesExec(idx, duel04_BranchMasuList13);
            MBDArrowSelStart(win, idx, 0);
            if (MBDPlayerComCheck(-1) != 0) {
                count = MBDAiChoiceEval(duel04_CpuRuleTbl14);
                if (count != 0) {
                    count = 1;
                    if (MBDAiChoiceEval(duel04_CpuRuleTbl15) != 0) {
                        count = 2;
                    }
                } else {
                    count = 0;
                }
                for (i = 0; i < count; i++) {
                    MBDArrowSelMesgSend(win, -2);
                }
                MBDArrowSelMesgSend(win, -4);
            }
            result = MBDArrowSelWait(win);
            MBDArrowSelKill(win);
            duel04_BranchHelpKill();
            if (result != 0) {
                if (result == 1) {
                    MBDMasuLinkFind(19, &player->nlink, &player->nidx);
                } else {
                    MBDMasuLinkFind(7, &player->nlink, &player->nidx);
                }
                MBDPartnerFrontReturnExec(cur);
            }
            MBDPlayerRevFlagSet();
            break;
        }
        case 7: {
            s16 idx = cur;

            MBDPlayerMotionSet(-1, -1, 2);
            MBDMasuLinkFind(19, &player->nlink, &player->nidx);
            HuPrcVSleep();
            duel04_BranchHelpCreate();
            win = MBDArrowSelSpacesExec(idx, duel04_BranchMasuList14);
            MBDArrowSelStart(win, idx, 0);
            if (MBDPlayerComCheck(-1) != 0) {
                count = MBDAiChoiceEval(duel04_CpuRuleTbl16);
                if (count != 0) {
                    count = 1;
                    if (MBDAiChoiceEval(duel04_CpuRuleTbl17) != 0) {
                        count = 2;
                    }
                } else {
                    count = 0;
                }
                for (i = 0; i < count; i++) {
                    MBDArrowSelMesgSend(win, -2);
                }
                MBDArrowSelMesgSend(win, -4);
            }
            result = MBDArrowSelWait(win);
            MBDArrowSelKill(win);
            duel04_BranchHelpKill();
            if (result != 0) {
                if (result == 1) {
                    MBDMasuLinkFind(13, &player->nlink, &player->nidx);
                } else {
                    MBDMasuLinkFind(25, &player->nlink, &player->nidx);
                }
                MBDPartnerFrontReturnExec(cur);
            }
            MBDPlayerRevFlagSet();
            break;
        }
        case 25: {
            s16 idx = cur;

            MBDPlayerMotionSet(-1, -1, 2);
            MBDMasuLinkFind(13, &player->nlink, &player->nidx);
            HuPrcVSleep();
            duel04_BranchHelpCreate();
            win = MBDArrowSelSpacesExec(idx, duel04_BranchMasuList15);
            MBDArrowSelStart(win, idx, 0);
            if (MBDPlayerComCheck(-1) != 0) {
                count = MBDAiChoiceEval(duel04_CpuRuleTbl18);
                if (count != 0) {
                    count = 1;
                    if (MBDAiChoiceEval(duel04_CpuRuleTbl19) != 0) {
                        count = 2;
                    }
                } else {
                    count = 0;
                }
                for (i = 0; i < count; i++) {
                    MBDArrowSelMesgSend(win, -2);
                }
                MBDArrowSelMesgSend(win, -4);
            }
            result = MBDArrowSelWait(win);
            MBDArrowSelKill(win);
            duel04_BranchHelpKill();
            if (result != 0) {
                if (result == 1) {
                    MBDMasuLinkFind(7, &player->nlink, &player->nidx);
                } else {
                    MBDMasuLinkFind(19, &player->nlink, &player->nidx);
                }
                MBDPartnerFrontReturnExec(cur);
            }
            MBDPlayerRevFlagSet();
            break;
        }
    }
}
void duel04_MapObjStart(void);
void duel04_MapObjStop(void);
void MBDDiceNumberDraw(s16);
void MBDDiceNumberKill(s16);

// Play the map object's event on the current player.
void duel04_MapObjEventExec(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 index = MBDGetCurrentPlayerIndex();
    Object *obj;
    void *window;
    f32 ang;

    MBDDiceNumberKill(index);
    HuAudFXPlay(0x1EB);
    duel04_MapObjStart();
    window = MBDPlayerVibrateObjCreate(-1, 1, 6);
    for (ang = 0.0f; ang < 120.0f; ang += 5.0f) {
        player->player_obj->velocity.x = ang;
        MODEL_ROTY(player->player_obj, ang * 10.0f);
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
    for (ang = 120.0f; ang > 0.0f; ang -= 5.0f) {
        player->player_obj->velocity.x = ang;
        MODEL_ROTY(player->player_obj, ang * 10.0f);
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
    player->player_obj->velocity.x = 0.0f;
    MODEL_ROTY(player->player_obj, ang * 10.0f);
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
    duel04_MapObjStop();
    MBDDiceNumberDraw(index);
}

// Send the player to the paired space.
void duel04_JumpEventExec(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 dest;

    switch (MBDMasuLinkMasuIdGet(player->blink, player->bidx)) {
        case 7:
            dest = 19;
            break;
        case 25:
            dest = 13;
            break;
        case 19:
            dest = 7;
            break;
        case 13:
            dest = 25;
            break;
        default:
            return;
    }
    MBDMasuLinkFind(dest, &player->nlink, &player->nidx);
}

// Set up the map's space events.
void duel04_SpaceEventSetup(void) {
    duel04_MapObjEventExec();
    duel04_JunctionEventExec4();
}

typedef struct DuelCameraPoints {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec at;
    /* 0x18 */ Vec pos;
} DuelCameraPoints;
void MBDWarpInCreate(s32, Vec *, Vec *, Vec *);

// Moves the other player back to space 0x1E and shows it with the camera.
void duel04_OpponentSendToStart(void) {
    s8 player = GwSystem.current_player_index ^ 1;
    GW_PLAYER *gwPlayer = MBDGetPlayerStruct(player);
    SpaceData *spaceA;
    DuelCameraPoints cam;

    MBDMasuLinkFind(0x20, &gwPlayer->clink, &gwPlayer->cidx);
    MBDMasuLinkFind(0x13, &gwPlayer->nlink, &gwPlayer->nidx);
    MBDMasuLinkFind(0xD, &gwPlayer->blink, &gwPlayer->bidx);
    gwPlayer->rev = 0;
    gwPlayer->nnlink = -2;
    gwPlayer->nnidx = -2;
    spaceA = MBDMasuGet(0x20);
    HuVecAdd(&cam.center, &spaceA->coords, &MBDMasuGet(0x1F)->coords);
    HuVecMulScalar(&cam.center, 0.5f, &cam.center);
    HuVecCopy3F(&cam.at, &cam.center);
    cam.at.z -= 12.0f;
    HuVecCopy3F(&cam.pos, &cam.center);
    cam.pos.x += 12.0f;
    MBDWarpInCreate(player, &cam.center, &cam.at, &cam.pos);
}

// Let the player choose a way at a junction.
void duel04_BranchEventExec(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 cur = MBDGetCurrentPlayerIndex();
    s32 h;
    s32 res;
    s32 i;
    s32 n;
    Process *p;

    if (player->nnlink == -2 && player->nnidx == -2) {
        player->nnlink = -1;
        player->nnidx = -1;
        MBDPlayerMotionSet(-1, -1, 2);
        HuPrcVSleep();
        duel04_BranchHelpCreate();
        h = MBDArrowSelSpacesExec(GwSystem.current_player_index, duel04_BranchMasuList16);
        MBDArrowSelStart(h, GwSystem.current_player_index, 0);
        n = MBDPlayerComCheck(-1);
        if (n != 0) {
            if (MBDAiChoiceEval(duel04_CpuRuleTbl20) == 0) {
                n = 0;
            } else if (MBDAiChoiceEval(duel04_CpuRuleTbl21) == 0) {
                n = 1;
            } else {
                n = 2;
                if (MBDAiChoiceEval(duel04_CpuRuleTbl22)) {
                    n |= 1;
                }
            }
            for (i = 0; i < n; i++) {
                MBDArrowSelMesgSend(h, -2);
            }
            MBDArrowSelMesgSend(h, -4);
        }
        res = MBDArrowSelWait(h);
        MBDArrowSelKill(h);
        duel04_BranchHelpKill();
        switch (res) {
            case 0:
                break;
            case 1:
                MBDMasuLinkFind(13, &player->nlink, &player->nidx);
                MBDMasuLinkFind(19, &player->blink, &player->bidx);
                p = MBDPartnerFrontReturnCreate(cur, 1);
                if (p != NULL) {
                    HuPrcChildLink(HuPrcCurrentGet(), p);
                }
                p = MBDPartnerBackReturnCreate(cur, 0);
                if (p != NULL) {
                    HuPrcChildLink(HuPrcCurrentGet(), p);
                }
                HuPrcChildWait();
                break;
            case 2:
                MBDMasuLinkFind(7, &player->nlink, &player->nidx);
                MBDPartnerFrontReturnExec(cur);
                break;
            case 3:
                MBDMasuLinkFind(25, &player->nlink, &player->nidx);
                MBDPartnerFrontReturnExec(cur);
                break;
        }
        MBDPlayerRevFlagSet();
    }
}
