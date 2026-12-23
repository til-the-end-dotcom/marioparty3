#ifndef DUEL06_H
#define DUEL06_H

// duel06: a duel map board. Two players take turns, each with partners that walk ahead or
// behind them and attack. The overlay has the map's setup, the partner attack
// animations, the map's own objects and space events, and the computer player's
// choices at junctions. It runs on the duel board code in ovl_81_name.
//
// On this map the walking direction can change. Five signs (model 0x130153) show it,
// and GwSystem.boardData.halfWordBytes[0] holds it. A space event turns both players and
// their partners around.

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

typedef struct Duel06CameraPoints {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec at;
    /* 0x18 */ Vec pos;
} Duel06CameraPoints;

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

extern OvlEntrypoint duel06_OvlEntryTbl;
extern omObjData *duel06_PieceObj;
extern Vec mbdSavedPlayerPos;
extern Object *duel06_MapChar0;
extern Object *duel06_MapChar1;
extern s16 D_800D51F8_main;
extern s32 duel06_HelpWin1;
extern s32 duel06_HelpWin2;
extern s32 duel06_HelpWin3;
extern s32 duel06_HelpWin4;
extern s16 duel06_CoinPosMasuA0;
extern s16 duel06_CoinPosMasuB0;
extern s16 duel06_CoinPosMasuA1;
extern s16 duel06_CoinPosMasuB1;
extern Object *duel06_BankMapModel;
extern const char duel06_BankTexName[];
extern void (*duel06_MinigameExecTbl[])(void);
extern f32 duel06_SpinSpeed;
extern Object *mbdMgCallModel;
extern s16 mbdDlgWinId;
extern s16 duel06_HopMasuTbl[];
extern s32 mbdPartnerNameMesTbl[];
extern const DuelSprPos3 duel06_RouletteSprPos;
extern const DuelFile6 duel06_RouletteSprFiles;
extern const DuelSfx12 duel06_RouletteSfxTbl;
extern s32 duel06_StartPartnerId;
extern s32 duel06_MesWinFlashF;
extern s16 duel06_StartFromMasuTbl[];
extern s16 duel06_StartToMasuTbl[];
extern Object *duel06_ActivePartner;
extern const DuelVecTbl4 duel06_PartnerOfsTbl;
extern s32 mbdPartnerCoinGain;
extern s32 mbdPartnerCoinLoss;
extern s32 mbdPartnerResultF;
extern s32 mbdPartnerResultId2;
extern Object *duel06_BankModel;
extern const char duel06_SparkleFile[];
extern u8 duel06_PartnerGhostModelTbl[];
extern const DuelSelB duel06_RouletteSelTbl;
extern const DuelSelH duel06_RouletteSelSprTbl;
extern const DuelVec3 duel06_RouletteOfs;
extern const char duel06_MesStrA[];
extern const char duel06_MesStrB[];
extern const char duel06_MesStrC[];
extern const char duel06_MesStrD[];
extern event_table_entry duel06_MasuEventTblA[];
extern event_table_entry duel06_MasuEventTblB[];
extern s32 duel06_CoinModelFiles[];
extern Process *duel06_BankProcess;
extern s32 mbdPauseWork;
extern u16 mbdPartnerAttackMotionBusy;
extern Object *duel06_FlatBombFrontModel;
extern Object *duel06_FlatBombBackModel;
extern s32 mbdPartnerAttackedF;
extern char duel06_MapModelFiles[];
extern SprModelEntry *D_800CBB60_main;
extern f32 duel06_MapCharSpinAmount0;
extern Process *duel06_MapCharSpinProcess0;
extern f32 duel06_MapCharSpinAmount1;
extern Process *duel06_MapCharSpinProcess1;
extern s16 duel06_DirSignModels[];
extern s16 duel06_DirSignMotions[];
extern f32 duel06_DirSignAngles[];
extern s16 duel06_DirSignMasu[];
extern s8 duel06_GameChanceTbl[];
extern s8 duel06_GameChanceRateTbl[];
extern DuelGameChance *duel06_GameChanceCharTbl[];
extern s32 D_80101200_shared_board[];
extern s16 duel06_DirSignEventTbl[];

void MBDCameraFocusVecSet(Vec *);
void MBDStart(s32);
void duel06_ObjectSetup(void);
void duel06_MapCharBounce0(void);
void duel06_MapCharBounce1(void);
void MBDVecDirGet(s32, s32, Vec *);
f32 MBDVecAngleGet(Vec *);
void duel06_MissSprProc(void);
void duel06_PartnerHopProc(void);
void MBDModelDispOn(Object *);
void Hu3DMotionAttrChange(s16, s16, s16);
void Hu3DMotionSpeedSet(s16, f32);
void MBDItemWarpBlockSwapInit(void);
void MBDPlayerTurnSwapOther(void);
void MBDItemWarpBlockSwapCreate(void);
void MBDPartnerPosSet(s32);
void MBDMapScrollExec(u8);
void MgPlayerIndexGet(s32);
void duel06_CameraMoveProc(void);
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
void MBDPlayerPosMoveCreate(Vec *, Vec *, Vec *);
void MBDCoinChangeCreate(s32, s32);
void MBDCoinTakeCreate(s32, s32);
void MBDPlayerMotionSet(s32, s32, s32);
void duel06_LandEventExec(s32 playerIndex);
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
void duel06_KoopaAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel06_GoombaAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel06_ToadAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel06_BobOmbAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel06_ThwompAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel06_BooAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel06_MrBlizzardAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel06_BabyBowserAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel06_ChompAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel06_SnifitAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void duel06_PiranhaPlantAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
u16 MBDCameraPos2DSet(Vec2f *);
void MBDCameraPos2DGet(Vec2f *);
s32 MBDRand(f32);
void MBDCameraFocusModeSet(s32);
DuelItemWindow *MBDSprSetCreate(s16, s16);
void MBDSprSetKill(DuelItemWindow *);
void MBDStatusFlipOut(s32);
void MBDStatusFlipIn(s32);
Process *MBDShopListViewCreate(void);
void duel06_PlayerDirReverse(s32 player);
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
s32 duel06_CpuPartnerSelect(void);
void duel06_MesWinFlashProc(void);
void MBDDlgWinExec(s32, s32);
void MBDVecForwardSet(Vec *);
Process *MBDVecTurnCreate(Vec *, Vec *, Vec *, s32);
Object *MBDPartnerModelCreate(s32);
void MBDFocusObjSet(Object *);
void duel06_MapCharSpinCreate0(Vec *pos);
void duel06_MapCharSpinStop0(void);
void duel06_MapCharSpinCreate1(Vec *pos);
void duel06_MapCharSpinStop1(void);
void duel06_RouletteProc(void);
void MBDMotionShiftSet(Object *, s32, s32, s32, s32);
void duel06_SmokeAppearExec(Object *obj, s32 swapF);
void duel06_SmokeVanishExec(Object *obj);
void duel06_PieceCreate(void);
void MBDCoinScatterCreate(Object *, s32, s32, s32, s32);
void MBDCoinScatterCameraSet(s32 *);
Object *MBDModelLinkCreate(Object *);
void MBDModelAnimCreateSpeed(s32, Vec *, Vec *, f32, s32, f32);
void MBDModelMotionStartWait(Object *);
s32 MBDPtclModelCreate(s32, void *);
void MBDPtclModelKill(s32);
void MBDPtclModelPosSet(s32, Vec *);
s32 MBDModelMotionDoneCheck(s32);
void duel06_BooMoveExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, Object *defenderObj, s32 hitFlags, s32 level);
void MBDModelFadeKillCreate(void *);
void MBDModelBurstPlainCreate(s32, s32, Vec *, f32, s32);
void MBDModelFaceCamera(Object *);
void duel06_PartnerModelSet(s32 playerIndex, s32 mode);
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
void duel06_RoulettePanelShow(void);
s32 duel06_OpponentAheadGet(void);
GW_PLAYER *MBDGetPlayerStruct(s32);
void duel06_EventStub0(s8 *link, s8 *idx);
void MBDObjectSetup(s32, s16, s32);
void MBDMasuItemTypeApply(void);
void MBDMasuTypeListInit(void);
void duel06_BankObjCreate(void);
void duel06_MapCharACreate(void);
void duel06_MapCharBCreate(void);
void duel06_DirSignsCreate(void);
void duel06_PartnerAttackSet(void);
void duel06_BankObjMain(void);
void MBDCamera3Dto2D(Vec *, f32 *);
void MBDVecRotateY(Vec *, f32);
void MBDPartnerAttackMotionSet(Object *, s32, s32);
void MBDModelHookSet(Object *, char *, s16);
void MBDBackTPLvlSet(s32);
void HmfSprAttrChange(s16, s32, s32);
void duel06_PieceEmit(omObjData *obj);
s16 HmfSprModelLink(s16, s32);
void HmfSprAlphaSet(s16, s32);
void HmfSprColorSet(s16, s32, s32, s32);
void HmfSprRestart(s16);
void MBDVecNormalize(Vec *);
Process *MBDPosMoveLineCreate(Vec *, Vec *, Vec *, f32);
void duel06_MapCharSpinProc0(void);
void duel06_MapCharSpinProc1(void);
s16 ModelReadTemp(s32);
void Hu3DMotionCopyAll(s16, s16);
void duel06_DirSignCreate(s16 index);
void MBDMasuItemOwnerChange(s32, s16);
void MBDDlgWinClose(void);
void MBDDlgWinKill(void);
void MBDMasuItemReset(void);
s16 MBDMasuLinkMasuIdGet(u16, u16);
void MBDMasuLinkFind(s32, u8 *, u8 *);
s16 MBDMasuCurGet(void);
void duel06_DirSignsTurn(void);
void duel06_OvlMain(void);
void duel06_MapViewExec(void);
void duel06_BranchHelpCreate(void);
void duel06_BranchHelpKill(void);
void duel06_GameStart(void);
void duel06_GameInit(void);
void duel06_VecSideDirGet(s32 from, s32 to, Vec *dir);
Process *duel06_MissSprCreate(Object *obj);
Process *duel06_PartnerHopCreate(s32 player, s32 obj, s32 delay, s32 wait);
void duel06_AttackPosGet(Object *obj, Object *target, GW_PLAYER *player, Vec *pos, Vec *prev, f32 dist);
void duel06_CameraStop(void);
void duel06_PosMoveFaster(Object *obj, GW_PLAYER *player, s32 flags, f32 speed);
void duel06_PosTurnMove(Object *obj, GW_PLAYER *player, s32 flags);
Process *duel06_CameraMoveStart(s32 strength, s32 decay);
Object *duel06_PartnerModelCreate(s32 modelNo);
void duel06_ModelShow(Object *obj, Vec *pos);
void duel06_WhompAttackExec(s32 playerIndex, s32 enemyIndex, Object *attackerObj, s32 defenderObj, s32 hitFlags, s32 level);
s32 duel06_PieceActiveCheck(void);
void duel06_PieceKill(void);
void duel06_PieceDispOn(void);
void duel06_PieceDispOff(void);
void duel06_BoardStart(void);
void duel06_BoardResume(void);
void duel06_BankCoinUpdate(void);
void duel06_MapCharAAction(void);
void duel06_MapCharAIdle(void);
void duel06_MapCharBAction(void);
void duel06_MapCharBIdle(void);
s32 duel06_CpuMoveScoreGet(void);
s16 duel06_CpuFrontPartnerScoreGet(void);
s16 duel06_CpuPartnerScoreGet(s32 index);
s32 duel06_StartWalkExec(s32 playerIndex);
void duel06_StartPassCheck0(void);
void duel06_StartPassCheck1(void);
void duel06_TurnStartPartnerCheck(void);
void duel06_BankEventExec(void);
void duel06_StarRestoreEventExec(void);
void duel06_MapViewRefresh(void);
void duel06_CoinLossEventExec(void);
void duel06_CoinGain10EventExec(void);
void duel06_WarpEventExec(void);
void duel06_HostSpaceTakeExec(void);
void duel06_HostPowerUpExec(void);
void duel06_HostPowerDownExec(void);
void duel06_HostPartnerSwapExec(void);
void duel06_HostSpaceClearExec(void);
void duel06_CoinGain20EventExec(void);
void duel06_LinkRule0(void);
void duel06_LinkRule1(void);
void duel06_LinkRule2(void);
void duel06_LinkRule3(void);
void duel06_DirEventExec(void);
void duel06_OpponentWarpExec(void);
void duel06_EventStub1(void);

#endif
