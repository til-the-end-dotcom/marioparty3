#ifndef OVL_81_H
#define OVL_81_H

#include "common.h"
#include "game/object.h"
#include "game/board.h"
#include "game/window.h"
#include "malloc.h"

// ovl_81_name: the duel boards' copy of the shared board code (MBD = board code, duel).
// It runs the board itself: spaces and paths, the background and camera, players and
// their two partners, dice, message windows, status panels, the pause menu and the
// switch to minigames. Duel board overlays call into it.

// Why the board is being left (mbdExitType). -1 means keep running.
typedef enum MbdExitType {
    MBD_EXIT_EVENT = 8,       // run an event overlay, then come back
    MBD_EXIT_MINIGAME = 0x10, // play a minigame
    MBD_EXIT_OVL = 0x40       // leave for another overlay
} MbdExitType;

typedef void (*PartnerFunc)(s16, s32, Object *, Object *, s32, s32);

typedef enum PartnerObjIndex {
    /* 0 */ PARTNEROBJINDEX_FRONT,
    /* 1 */ PARTNEROBJINDEX_BACK,
    /* 2 */ PARTNEROBJINDEX_MAX = MBD_MAX_PLAYERS,
} PartnerObjIndex;

#define POWERUP_NONE 1
#define POWERUP_ACTIVE 2

#define PARTNER_FRONT 0
#define PARTNER_BACK 1

typedef struct PartnerBaseAttributes {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 hp;
    /* 0x02 */ s8 power;
    /* 0x03 */ s8 cost;
    /* 0x04 */ void (*func1)(s32, s32, Object *, Object *, s32, s32);
    /* 0x08 */ void (*func2)(s32, s32, Object *, Object *, s32, s32);
    /* 0x0C */ void (*func3)(void);
    /* 0x10 */ void (*func4)(void);
} PartnerBaseAttributes; // sizeof 0x14

// A set of sprites sharing a group; all sets are kept in a list (mbdSprSetHead).
typedef struct MBDSprSet {
    /* 0x00 */ struct MBDSprSet *next;
    /* 0x04 */ struct MBDSprSet *prev;
    /* 0x08 */ s16 num;
    /* 0x0A */ s16 group;
    /* 0x0C */ s16 *sprites;
    /* 0x10 */ f32 *scaleX;
    /* 0x14 */ f32 *scaleY;
    /* 0x18 */ s16 *posX;
    /* 0x1C */ s16 *posY;
} MBDSprSet; // sizeof 0x20

typedef struct MBDSprSetView {
    /* 0x00 */ u8 *unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s16 *sprites;
    /* 0x10 */ f32 *scaleX;
    /* 0x14 */ f32 *scaleY;
    /* 0x18 */ s16 *posX;
    /* 0x1C */ s16 *posY;
} MBDSprSetView; // sizeof 0x20

extern MBDSprSet *mbdSprSetHead;
extern u16 mbdSprSetNum;
extern PartnerBaseAttributes PartnersBaseStats[];
extern Object *Duel_PartnerObjects[][PARTNEROBJINDEX_MAX];
extern process_func mbdHatenaFunc;
extern s32 mbdMoveStepHook;
extern s32 mbdMgReturnHook;
extern s16 mbdExitType;
extern s16 mbdExitArg;
extern u8 *mbdCoinScatterNum;
extern s32 mbdCoinScatterTurn;
extern Object *mbdCoinScatterModel;
extern s32 *mbdPartnerMotionFileTbl[];
extern Process *mbdPartnerProc;
extern s32 *mbdPartnerMotionTbl[];
extern s16 mbdPartnerMotionNum;
extern s16 mbdPartnerMotions[];
extern s32 *mbdPartnerAttackMotionTbl[];
extern s16 mbdPartnerAttackMotions[];
extern s16 mbdPartnerAttackMotionNum;
extern s32 mbdPartnerChoiceMes[];
extern s16 mbdPartnerChoiceSpeaker[];
extern s16 mbdDlgWinId;
extern s16 mbdDlgWinTabSize;

void MBDBackKill(void);
void MBDBackClose(void);
void MBDMesSpeedLevelSet(s32);
void MBDSaveInit(void);
void MBDExit(void);
void MBDOvlCallClose(void);
void MBDModelKillAll(void);
void MBDDiceKillAll(void);
void MBDMgCallClose(void);
void MBDCoinChangeKillAll(void);
void MBDTelopClose(void);
void MBDBackStateInit(void);
void MBDBoardSprKillAll(void);
void MBDMasuBmpClose(void);
void MBDMasuDataKill(void);
void MBDPlayerModelKillAll(void);
void MBDSprSetKillAll(void);
void MBDHelpBarClose(void);
void MBDDiceValueClearAll(void);
void MBDMgCallHisInit(void);
s32 MBDPlayerComCheck(s16 playerIndex);
s32 MBDHelpWinPosCreate(s32, s32, s32);
void MBDHelpWinKill(s32);
Process *MBDMgCallCreate(void);
void MBDMapScrollExec(s32);
void MBDBackTileReqAll(void);
void MBDBackDecodeStart(void);
void MBDBackDecodeStop(void);
void MBDCameraZoomSpeedSet(f32);
void MBDCameraSpeedSet(f32);
f32 MBDCameraSpeedGet(void);
void MBDCameraZoomSet(f32);
void MBDCamera3Dto2D(Vec *, Vec2f *);
f32 MBDCameraZoomGet(void);
Process *MBDCameraZoomMotStart(f32);
u16 MBDCameraPos3DSet(Vec *);
u16 MBDCameraPos2DSet(Vec2f *);
void MBDCameraPos2DGet(Vec2f *);
f32 MBDCameraSpeedGet(void);
void sMBDBackLayerScroll(MBDSprSet *, s32);
Object *MBDModelFileCreate(s32, s32, f32, f32, u32 *);
void MBDPlayerMakeWay(s32, s32);
void MBDModelDispOn(Object *);
void MBDModelKill(Object *);
void MBDPartnerMotionReset(s32);
void MBDPlayerSmallModelCreate(void);
s32 MBDPartnerMotionSet(s32 playerIndex, s32 frontOrBackIndex, s16 motion, u16 attr);
void MBDPlayerSmallModelRestore(void);
void MBDBackTileReqAll(void);
void MBDBackTileReqOne(void);
void sMBDMapScrollProc(void);
void sMBDMapScrollFollowProc(void);
void MBDDiceNumberDraw(s32);
s32 MBDDiceNumberKill(s32);
void MBDDiceBlockDispOff(s32);
void MBDDiceBlockDispOn(s32);
s32 MBDHelpWinPosCreate(s32, s32, s32);
void MBDHelpWinKill(s32);
void MBDBackTileReqAll(void);
void MBDBackDecodeStart(void);
void MBDBackDecodeStop(void);
void MBDCameraZoomSpeedSet(f32);
f32 MBDCameraScrollDivGet(void);
void MBDStatusHideAll(void);
void MBDStatusShowAll(void);
s16 MBDOvlReturnCheck(void);
void sMBDMapScrollEnd(void);
void MBDMapViewRestore(void);
MBDSprSet *sMBDMapScrollArrowCreate(void);
void sMBDMapScrollArrowDispSet(MBDSprSet *set, u16 hideBits);
void MBDCameraSpeedSet(f32);
s16 MBDWinCreate(s16, s16 *, s16);
void MBDWinInputWait(s32, s32);
void MBDWinAnyInputWait(s32);
MBDSprSet *MBDSprSetCreate(s16 memberNum, s16 type);
s32 MBDHelpWinPosCreate(s32, s32, s32);
void MBDHelpWinKill(s32);
void MBDSprSetKill(MBDSprSet *);
void MBDPartnerMotionLoad(s32 partnerID);
void MBDModelDispOff(Object *);
GW_PLAYER *MBDGetPlayerStruct(s32 playerIndex);
Object *MBDGetPlayerPartnerRef(s32 playerIndex, s32 frontOrBackIndex);
void MBDPartnerOfsGet(s32, Vec *, Vec *);
void MBDVecNormalize(Vec *);
void MBDVecRotateY(Vec *, f32);
void MBDModelInit(void);
void MBDModelTempAllocFree(Object *);
void MBDDiceInit(void);
void MBDMgCallInit(void);
void MBDCoinChangeInit(void);
void MBDTelopInit(void);
void MBDBackArchiveInit(Addr);
void MBDBackLoad(s32);
void MBDBoardSprInit(void);
void MBDMasuInit(void);
s32 MBDMasuDataRead(s32, s32);
void MBDDlgWinFlagInit(void);
void MBDLandSlotClear(void);
void MBDMotionEndShiftKillAll(void);
void MBDPlayerModelRebuild(s32);
void MBDPlayerModelInit(void);
void MBDScissorFullSet(void);
void MBDSprSetInit(void);
void MBDStatusPartnerFrontSet(s32 playerIndex);
void MBDStatusPartnerBackSet(s32);
void MBDStatusInit(void);
void sMBDPlayerVoiceProc(omObjData *);
void MBDCameraNearFarSet(f32, f32);
void MBDBackArchiveInit(Addr);
void MBDBackScaleProcKill(void);
void MBDCameraNearFarSet(f32, f32);
void MBDPartnerPosSet(s32 playerIndex);
void MBDPartnerModelKill(s32);
Object *MBDModelCreate(u8, s32 *);
Object *MBDPartnerModelCreateDefault(s32);
Object *MBDPartnerModelCreate(s32);
void MBDPartnerModelInit(s32 playerIndex);
void MBDPartnerClear(s32 playerIndex, s32 frontOrBackIndex);
void MBDMotionSet(Object *, s16, u16);
s16 MBDGetCurrentPlayerIndex(void);
void MBDMotionShiftSet(Object *, s16, s16, s16, u16);
s32 MBDRand(f32);
void sMBDPartnerDescProc(void);
void MBDMotionSet(Object *, s16, u16);
void MBDPartnerAttackMotionLoad(s32);
void MBDPartnerAttackMotionPlay(Object *, s16, u16);
void MBDDlgWinClose(void);
void MBDDlgWinKill(void);
void MBDDlgWinPromptWait(void);
void sMBDCoinScatterProc(void);
void MBDCameraFocusVecSet(Vec *);
void sMBDDlgWinTextWait(s32, s32);

extern Vec mbdCoinScatterCameraPos;
extern s32 mbdPartnerChoiceMesTbl[][2];
extern s32 mbdDuelCoinMesTbl[];
extern s32 mbdPartnerNameMesTbl[];
extern s16 mbdPartnerAttackMotionNum;
extern s16 mbdPartnerAttackMotionBusy;
extern s8 *mbdPartnerDamagePtr;
extern s8 *mbdPartnerEnemyFrontHpPtr;
extern s8 *mbdPartnerEnemyBackHpPtr;
extern s8 *mbdPartnerBackIdPtr;
extern s8 *mbdPartnerEnemyFrontIdPtr;
extern s8 *mbdPartnerEnemyBackIdPtr;
extern Vec mbdSavedPlayerPos;
extern s32 mbdPartnerAttackedF;
extern s32 mbdPartnerCoinGain;
extern s32 mbdPartnerCoinLoss;
extern s32 mbdPauseWork;
extern s32 mbdPartnerResultId1;
extern s32 mbdPartnerResultF;
extern s32 mbdPartnerResultId2;

Process *MBDTurnStartLogoCreate(void);
Process *MBDDicePanelCreate(s32, s32, Vec *, Vec *, s32);
void MBDBackTileReqAll(void);
void MBDBackTileReqOne(void);
void MBDBackTPLvlSet(u8);
void MBDDlgWinExecCenter(s32);
Process *MBDPosMoveCreate(Vec *, Vec *, Vec *, f32);
void MBDModelMotionWait(void *);
void MBDStatusPartnerFrontHide(s32);
void MBDStatusPartnerBackHide(s32);
void MBDStatusFlipOut(s32);
void MBDStatusFlipIn(s32);
void MBDPartnerEmptyCleanUp(s32);
void MBDPartnerPairGet(s32, s32 *, s32 *);
void MBDPartnerDamageAdjust(u32 partnerID, s32 defenderId, s32 *damageAmount, s32 *backfire, s32 unused);
void MBDCoinScatterInit(void);
void MBDCoinScatterClose(void);
void MBDPartnerAttackMotionReset(void);
void MBDPartnerAttackMotionKill(void);
void MBDCameraFocusModeSet(s32);
void MBDCameraFocusVecSet(Vec *);
Vec *MBDFocusPlayerGet(void);
void MBDPlayerVibrate(s16, s16);
void MBDDlgWinInsertCreate(s16 portrait, s32 mesNo, s32 str0, s32 str1, s32 str2, s32 str3, s32 str4);
void MBDModelScaleBaseSet(f32);
void MBDModelShadowHeightSet(f32);
void MBDChoicePlayerNumSet(s32);

#endif
