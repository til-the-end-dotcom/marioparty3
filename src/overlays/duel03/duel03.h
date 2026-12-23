#ifndef DUEL03_H
#define DUEL03_H

// duel03: a duel map board. Two players take turns, each with partners that walk ahead or
// behind them and attack. The overlay has the map's setup, the partner attack
// animations, the map's own objects and space events, and the computer player's
// choices at junctions. It runs on the duel board code in ovl_81_name.
//
// On this map four pipes (at spaces 25, 27, 32 and 33) join parts of the board. A player
// who reaches a pipe's junction is asked whether to go in, and comes out of one of the
// other three pipes, picked at random.

typedef struct DuelPrcVec {
    /* 0x00 */ Vec pos;
    /* 0x0C */ char unk_0C[4];
} DuelPrcVec; // sizeof 0x10

typedef struct DuelPrcArgs {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} DuelPrcArgs; // sizeof 0x10

typedef struct DuelObjWork {
    /* 0x000 */ char unk_00[0x180];
    /* 0x180 */ s16 unk_180[16];
    /* 0x1A0 */ s16 unk_1A0[16];
} DuelObjWork;

typedef struct BellMotion {
    char unk_00[0x14];
    f32 unk_14;
} BellMotion;

typedef void (*PartnerFunc)(s16, s32, Object *, Object *, s32, s32);

typedef struct DuelItemWindow {
    /* 0x00 */ char unk00[0xA];
    /* 0x0A */ s16 group;
    /* 0x0C */ s16 *sprites;
} DuelItemWindow;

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

typedef struct DuelVecTbl4 {
    Vec v[4];
} DuelVecTbl4;

typedef struct DuelSelB {
    u8 v[4];
} DuelSelB;

typedef struct DuelSelH {
    s16 v[4];
} DuelSelH;

typedef struct DuelVec3 {
    Vec v[3];
} DuelVec3;

typedef struct Duel03Tbl4 {
    s32 v[4];
} Duel03Tbl4;

typedef struct DuelCameraPoints {
    Vec center;
    Vec at;
    Vec pos;
} DuelCameraPoints;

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

typedef struct SprModelEntry {
    /* 0x00 */ u16 model;
    /* 0x02 */ u8 pad[0x22];
} SprModelEntry;

typedef struct DuelGameChance {
    /* 0x00 */ s8 game;
    /* 0x01 */ s8 chance;
} DuelGameChance;

extern omObjData *duel03_PieceObj;
extern Vec mbdSavedPlayerPos;
extern Object *duel03_MapChar0;
extern Object *duel03_MapChar1;
extern s16 D_800D51F8_main;
extern s32 duel03_HelpWin1;
extern s32 duel03_HelpWin2;
extern s32 duel03_HelpWin3;
extern s32 duel03_HelpWin4;
extern s16 duel03_CoinPosMasuA0;
extern s16 duel03_CoinPosMasuB0;
extern s16 duel03_CoinPosMasuA1;
extern s16 duel03_CoinPosMasuB1;
extern Object *duel03_BankMapModel;
extern const char duel03_BankTexName[];
extern void (*duel03_MinigameExecTbl[])(void);
extern s32 duel03_PipeObj[];
extern f32 duel03_SpinSpeed;
extern Object *mbdMgCallModel;
extern s16 mbdDlgWinId;
extern s16 duel03_HopMasuTbl[];
extern s32 mbdPartnerNameMesTbl[];
extern const DuelSprPos3 duel03_RouletteSprPos;
extern const DuelFile6 duel03_RouletteSprFiles;
extern const DuelSfx12 duel03_RouletteSfxTbl;
extern s32 duel03_StartPartnerId;
extern s32 duel03_MesWinFlashF;
extern s16 duel03_StartFromMasuTbl[];
extern s16 duel03_StartToMasuTbl[];
extern Object *duel03_ActivePartner;
extern const DuelVecTbl4 duel03_PartnerOfsTbl;
extern s32 mbdPartnerCoinGain;
extern s32 mbdPartnerCoinLoss;
extern s32 mbdPartnerResultF;
extern s32 mbdPartnerResultId2;
extern Object *duel03_BankModel;
extern const char duel03_SparkleFile[];
extern u8 duel03_PartnerGhostModelTbl[];
extern const DuelSelB duel03_RouletteSelTbl;
extern const DuelSelH duel03_RouletteSelSprTbl;
extern const DuelVec3 duel03_RouletteOfs;
extern const char duel03_MesStrA[];
extern const char duel03_MesStrB[];
extern const char duel03_MesStrC[];
extern const char duel03_MesStrD[];
extern event_table_entry duel03_MasuEventTblA[];
extern event_table_entry duel03_MasuEventTblB[];
extern s32 duel03_CoinModelFiles[];
extern Process *duel03_BankProcess;
extern GW_SYSTEM GwSystem;
extern Process *duel03_MapCharSpinProcess0;
extern f32 duel03_MapCharSpinAmount0;
extern Process *duel03_MapCharSpinProcess1;
extern f32 duel03_MapCharSpinAmount1;
extern u8 duel03_PipeMesData0[];
extern u8 duel03_CpuPipeTree0[];
extern u8 duel03_PipeMesData1[];
extern u8 duel03_CpuPipeTree1[];
extern u8 duel03_PipeMesData2[];
extern u8 duel03_CpuPipeTree2[];
extern const Duel03Tbl4 duel03_PipeModelIds;
extern s16 duel03_PipeMasu[];
extern u8 duel03_PipeMesData3[];
extern u8 duel03_CpuPipeTree3[];
extern u8 duel03_CpuPathTblA[];
extern u8 duel03_CpuPathTblC[];
extern u8 duel03_CpuPathTblB[];
extern u8 duel03_CpuPathTblD[];
extern s32 mbdPauseWork;
extern u16 mbdPartnerAttackMotionBusy;
extern Object *duel03_FlatBombFrontModel;
extern Object *duel03_FlatBombBackModel;
extern s32 mbdPartnerAttackedF;
extern char duel03_MapModelFiles[];
extern SprModelEntry *D_800CBB60_main;
extern s8 duel03_GameChanceTbl[];
extern s8 duel03_GameChanceRateTbl[];
extern DuelGameChance *duel03_GameChanceCharTbl[];
extern s32 D_80101200_shared_board[];
extern s16 duel03_PipeEntryMasu[];
extern s16 duel03_PipeExitMasu[];

void duel03_GameStart(void);
void duel03_GameInit(void);
void duel03_BoardStart(void);
void duel03_BoardResume(void);
void MBDCameraFocusVecSet(Vec *);
void MBDStart(s32);
void duel03_ObjectSetup(void);
void duel03_MapCharBounce0(void);
void duel03_MapCharBounce1(void);
void MBDVecDirGet(s32, s32, Vec *);
f32 MBDVecAngleGet(Vec *);
void duel03_MissSprProc(void);
void duel03_PartnerHopProc(void);
void MBDModelDispOn(Object *);
void Hu3DMotionAttrChange(s16, s16, s16);
void Hu3DMotionSpeedSet(s16, f32);
void MBDItemWarpBlockSwapInit(void);
void MBDPlayerTurnSwapOther(void);
void MBDItemWarpBlockSwapCreate(void);
void MBDPartnerPosSet(s32);
void MBDMapScrollExec(u8);
void MgPlayerIndexGet(s32);
void duel03_CameraMoveProc(void);
Object *MBDModelCreate(s32, s32);
void Hu3DModelAttrChange(s16, s32, s32);
void Hu3DModelTaskModeSet(s16, u32);
void Hu3DModelRemakeStatic(s16);
void MBDModelTempAllocFree(Object *);
void MBDModelDispOff(Object *);
void HmfSprKill(s16);
void HmfSprClose(void);
void MBDPartnerMotionLoad(s32);
void MBDPartnerMotionPlay(Object *, s32, s32);
void MBDModelMotionWait(void *);
void MBDMotionSet(Object *, s16, u16);
void MBDPartnerMotionKillAll(void);
Process *MBDPosMoveCreate(Vec *, Vec *, Vec *, f32);
Process *MBDPlayerPosMoveCreate();
void MBDCoinChangeCreate(s32, s32);
void MBDCoinTakeCreate(s32, s32);
void MBDMasuLinkFind(s32, s8 *, s8 *);
void MBDPlayerMotionSet(s32, s32, s32);
void duel03_LandEventExec(s32 playerIndex);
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
Process *MBDHostRaiseCreate(s32);
Process *MBDSideBannerCreate(s32);
void MBDModelKill(Object *);
Object *MBDGetPlayerPartnerRef(s32, s32);
void Duel_PowerUpPartners(s32);
void Duel_PowerDownPartners(s32);
SpaceData *MBDMasuGet(s16);
void Hu3DMotionTrackOff(s16, s32, char *, s32, s32);
BellMotion *Hu3DModelObjGroupGet(s16, char *);
void MBDPartnerFuncSet(PartnerFunc *, PartnerFunc *);
void duel03_KoopaAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel03_GoombaAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel03_ToadAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel03_BobOmbAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel03_ThwompAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel03_BooAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel03_MrBlizzardAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel03_BabyBowserAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel03_ChompAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel03_SnifitAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel03_PiranhaPlantAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
u16 MBDCameraPos2DSet(Vec2f *);
void MBDCameraPos2DGet(Vec2f *);
s32 MBDRand(f32);
void MBDCameraFocusModeSet(s32);
DuelItemWindow *MBDSprSetCreate(s16, s16);
void MBDSprSetKill(DuelItemWindow *);
void MBDStatusFlipOut(s32);
void MBDStatusFlipIn(s32);
Process *MBDShopListViewCreate(void);
void duel03_PipeCreate(s16 index);
void MBDPartnerSet(s32, s16, s16);
void MBDPartnerModelChange(s32, s16);
void MBDPartnerClear(s32, s16);
s16 MBDGetCurrentPlayerIndex(void);
void Duel_SwapPartnerPositions(s16);
void MBDPtclRiseCreate(Vec *);
void MBDPtclRiseStart(void);
void MBDPtclRiseStop(void);
void MBDPtclRiseKill(void);
void MBDArrayShuffle(u8 *, s32);
s32 MBDPlayerComCheck(s32);
s32 duel03_CpuPartnerSelect(void);
void duel03_MesWinFlashProc(void);
void MBDDlgWinExec(s32, s32);
void MBDVecForwardSet(Vec *);
Process *MBDVecTurnCreate(Vec *, Vec *, Vec *, s32);
Object *MBDPartnerModelCreate(s32);
void MBDFocusObjSet(Object *);
void duel03_MapCharSpinCreate0(Vec *pos);
void duel03_MapCharSpinStop0(void);
void duel03_MapCharSpinCreate1(Vec *pos);
void duel03_MapCharSpinStop1(void);
void duel03_RouletteProc(void);
void MBDMotionShiftSet(Object *, s32, s32, s32, s32);
void duel03_SmokeAppearExec(Object *obj, s32 swapF);
void duel03_SmokeVanishExec(Object *obj);
void duel03_PieceCreate(void);
void MBDCoinScatterCreate(Object *, s32, s32, s32, s32);
void MBDCoinScatterCameraSet(s32 *);
Object *MBDModelLinkCreate(Object *);
void MBDModelAnimCreateSpeed(s32, Vec *, Vec *, f32, s32, f32);
void MBDModelMotionStartWait(Object *);
s32 MBDPtclModelCreate(s32, void *);
void MBDPtclModelKill(s32);
void MBDPtclModelPosSet(s32, Vec *);
s32 MBDModelMotionDoneCheck(s32);
void duel03_BooMoveExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void MBDModelFadeKillCreate(void *);
void MBDModelBurstPlainCreate(s32, s32, Vec *, f32, s32);
void MBDModelFaceCamera(Object *);
void duel03_PartnerModelSet(s32 playerIndex, s32 mode);
Process *MBDModelMtxSpinCreate(Object *, f32, f32, s32);
void MBDModelAnimCreateDelay(s32, Vec *, Vec *, f32, s32);
s32 MBDObjJumpCheck(Object *);
void MBDObjJumpWait(Object *);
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
void MBDMasuEventTblAdd(event_table_entry *);
void MBDHatenaSpaceFuncSet(void (*)(void));
void MBDMoveStepHookSet(void (*)(void));
void duel03_RoulettePanelShow(void);
s32 duel03_OpponentAheadCheck(void);
GW_PLAYER *MBDGetPlayerStruct(s32);
void duel03_EventStub0(s8 *link, s8 *idx);
void MBDObjectSetup(s32, s16, s32);
void MBDMasuItemTypeApply(void);
void MBDMasuTypeListInit(void);
void duel03_BankObjCreate(void);
void duel03_MapCharACreate(void);
void duel03_MapCharBCreate(void);
void duel03_PipesCreate(void);
void duel03_PartnerAttackSet(void);
void duel03_BankObjMain(void);
void MBDMasuInit(void);
void MBDMasuBmpClose(void);
void MBDMasuDataRead(s32, s32);
void MBDMasuDataKill(void);
void MBDMasuItemClearAll(void);
void MBDMoveMasuSet(s32, s8, s8);
void duel03_MapCharSpinProc0(void);
void duel03_MapCharSpinProc1(void);
s16 MBDMasuLinkMasuIdGet(u16, u16);
void MBDArrowSelKill(void *);
s32 MBDArrowSelMesgSend(void *, s32);
s32 MBDArrowSelStart(void *, s16, s32);
s32 MBDArrowSelWait(void *);
void *MBDArrowSelSpacesExec(s16, void *);
s16 MBDAiChoiceEval(void *);
void duel03_PipeTravelExec(s16 space);
void MBDWarpInCreate(s32, Vec *, Vec *, Vec *);
void MBDMoveNextMasuSet(s32, s32, s32);
void MBDCamera3Dto2D(Vec *, f32 *);
void MBDVecRotateY(Vec *, f32);
void MBDPartnerAttackMotionSet(Object *, s32, s32);
void MBDModelHookSet(Object *, char *, s16);
void MBDBackTPLvlSet(s32);
void HmfSprAttrChange(s16, s32, s32);
void duel03_PieceEmit(omObjData *obj);
s16 HmfSprModelLink(s16, s32);
void HmfSprAlphaSet(s16, s32);
void HmfSprColorSet(s16, s32, s32, s32);
void HmfSprRestart(s16);
void MBDVecNormalize(Vec *);
Process *MBDPosMoveLineCreate(Vec *, Vec *, Vec *, f32);
void MBDMasuItemOwnerChange(s32, s16);
void MBDDlgWinClose(void);
void MBDDlgWinKill(void);
void MBDMasuItemReset(void);
void MBDDiceNumberDraw(s32);
void MBDCameraSnap(Vec *, s32);
void duel03_OvlMain(void);
void duel03_MapViewExec(void);
void duel03_BranchHelpCreate(void);
void duel03_BranchHelpKill(void);
void duel03_VecSideDirGet(s32 from, s32 to, Vec *dir);
Process *duel03_MissSprCreate(Object *obj);
Process *duel03_PartnerHopCreate(s32 player, s32 obj, s32 delay, s32 wait);
void duel03_AttackPosGet(Object *obj, Object *target, GW_PLAYER *player, Vec *pos, Vec *prev, f32 dist);
void duel03_CameraStop(void);
void duel03_PosMoveFaster(Object *obj, GW_PLAYER *player, s32 flags, f32 speed);
void duel03_PosTurnMove(Object *obj, GW_PLAYER *player, s32 flags);
Process *duel03_CameraMoveStart(s32 strength, s32 decay);
Object *duel03_PartnerModelCreate(s32 modelNo);
void duel03_ModelShow(Object *obj, Vec *pos);
void duel03_WhompAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, s32 defenderObj, s32 hitFlags, s32 level);
s32 duel03_PieceActiveCheck(void);
void duel03_PieceKill(void);
void duel03_PieceDispOn(void);
void duel03_PieceDispOff(void);
void duel03_BankCoinUpdate(void);
void duel03_MapCharAAction(void);
void duel03_MapCharAIdle(void);
void duel03_MapCharBAction(void);
void duel03_MapCharBIdle(void);
s32 duel03_CpuMoveScoreGet(void);
s16 duel03_CpuFrontPartnerScoreGet(void);
s16 duel03_CpuPartnerScoreGet(s32 index);
s32 duel03_StartWalkExec(s32 playerIndex);
void duel03_StartPassCheck0(void);
void duel03_StartPassCheck1(void);
void duel03_TurnStartPartnerCheck(void);
void duel03_BankEventExec(void);
void duel03_StarRestoreEventExec(void);
void duel03_MapViewRefresh(void);
void duel03_CoinLossEventExec(void);
void duel03_CoinGain10EventExec(void);
void duel03_WarpEventExec(void);
void duel03_HostSpaceTakeExec(void);
void duel03_HostPowerUpExec(void);
void duel03_HostPowerDownExec(void);
void duel03_HostPartnerSwapExec(void);
void duel03_HostSpaceClearExec(void);
void duel03_CoinGain20EventExec(void);
s32 duel03_CpuPipe25P2Check(void);
s32 duel03_CpuPipe25P1Check(void);
s32 duel03_CpuPipe27P2Check(void);
s32 duel03_CpuPipe27P1Check(void);
s32 duel03_CpuPipe32P1Check(void);
s32 duel03_CpuPipe32P2Check(void);
s32 duel03_CpuPipe33P1Check(void);
s32 duel03_CpuPipe33P2Check(void);
void duel03_PipeEventExec0(void);
void duel03_PipeEventExec1(void);
void duel03_PipeEventExec2(void);
void duel03_PipeEventExec3(void);
void duel03_LinkRule0(void);
void duel03_LinkRule1(void);
void duel03_LinkRule2(void);
void duel03_OpponentWarpExec(void);
void duel03_EventStub1(void);

#endif
