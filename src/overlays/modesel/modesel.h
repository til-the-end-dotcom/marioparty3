#ifndef MODESEL_H
#define MODESEL_H

// The mode select menu. The player moves a cursor between choices in a 3D scene, with the
// Millennium Star (model slot 10, file 0xA0122) floating in it.
//
// modesel_ChoiceExec carries out a choice. Its return value picks the screen to open next;
// -1 stays in the menu. Choice 5 continues a saved game: with both saved, a panel shows
// the board game on the left and the duel on the right.
//
// Choices 0 to 2 are the story records at the top, one per character: left and right pick the
// character (modesel_RecordChr) and A shows that character's story result.
//
// Names with "Duel" are read from the saved duel game, the others from the saved board game.
// In BoardTurns and DuelTurns, entry 0 is the current turn and entry 1 the number of turns
// (DuelTotalTurns is the same word as DuelTurns[1]). A duel of 20 turns shows its turn
// count; any other length shows a different picture instead.

#include "common.h"

typedef struct ModeselObj18 {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk_04[0x14];
} ModeselObj18; // sizeof 0x18

typedef struct ModeselObjC {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk_04[8];
} ModeselObjC; // sizeof 0xC

typedef struct ModeselEntry18 {
    /* 0x00 */ s32 cnt;
    /* 0x04 */ s32 dur;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ char unk0C[0xC];
} ModeselEntry18; // sizeof 0x18

typedef struct ModeselEntryC {
    /* 0x00 */ s32 cnt;
    /* 0x04 */ s32 dur;
    /* 0x08 */ s32 unk08;
} ModeselEntryC; // sizeof 0xC

typedef struct ModeselMotion {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ char unk_28[0x18];
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ char unk_4C[0xC];
    f32 mtx[4][4];
} ModeselMotion;

typedef struct ModeselStar {
    /* 0x00 */ ModeselMotion *star;
    /* 0x04 */ ModeselMotion *kage;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ f32 z;
    /* 0x14 */ f32 h;
    /* 0x18 */ f32 rot; // also modesel_StarRot[].angle
} ModeselStar;          // sizeof 0x1C

typedef struct ModeselCamMove {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s32 cnt;
    /* 0x08 */ s32 dur;
    /* 0x0C */ s32 choice;
    /* 0x10 */ Vec from;
} ModeselCamMove; // sizeof 0x1C

typedef struct ModeselCam {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s32 cnt;
    /* 0x08 */ s32 flip;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec target;
    /* 0x24 */ Vec up;
} ModeselCam;

// Data
extern ModeselEntry18 modesel_StarState[3];
extern ModeselEntryC modesel_PulseState[21];
extern ModeselMotion *modesel_CannonMotion;
extern ModeselObj18 modesel_StarObj[];
extern ModeselObjC modesel_PulseObj[];
extern ModeselStar modesel_Stars[3];
extern OvlEntrypoint modesel_OvlEvtTbl;
extern Process *modesel_CameraModelProc;
extern Process *modesel_MainProcess;
extern Vec modesel_CameraMoveTarget;
extern Vec modesel_CameraStartPos;
extern Vec modesel_CameraStartTarget;
extern Vec modesel_CameraStartUp;
extern Vec modesel_MillenniumStarFrom;
extern Vec modesel_MillenniumStarHopEnd;
extern Vec modesel_MillenniumStarTo;
extern Vec modesel_ModelPosTbl[];
extern Vec modesel_StarPos[];
extern const u8 modesel_EmptyMes[];
extern f32 modesel_CameraFar;
extern f32 modesel_CameraFov;
extern f32 modesel_CameraNear;
extern omObjData *modesel_MillenniumStarObj;
extern s16 modesel_ExtraWinIds[];
extern s16 modesel_RecordChrLo;
extern s32 modesel_BoardTurns[2];
extern s32 modesel_DuelGameLength;
extern s32 modesel_GameLength;
extern s32 modesel_RecordChr;
extern s32 modesel_PanelState[6];
extern s32 modesel_PlayerChrs[];
extern s32 modesel_PlayerComF[4];
extern s32 modesel_DuelPlayerComF[2];
extern s32 modesel_DuelPlayerChrs[];
extern s32 modesel_RankMesTbl[];
extern s32 modesel_RumbleTimer;
extern s32 modesel_StickHeld;
extern s32 modesel_DuelTotalTurns;
extern s32 modesel_DuelTurns[2];
extern u16 modesel_HelpWinY;
extern u8 modesel_ByteTbl2[];
extern u8 modesel_StageBoardTbl[];

// Functions
void modesel_SceneSetup(void);
void modesel_Start(void);
void modesel_CursorPosGet(s32, s32 *, s32 *);
void modesel_PulseStop(s32);
void modesel_RumbleUpdate(omObjData *);
void modesel_ModelMotionAttrPulseUpdate(omObjData *);
void modesel_StarFlyUpdate(omObjData *);
void modesel_StarMtxUpdate(s32);
void modesel_MainProc(void);
void modesel_MillenniumStarDropUpdate(omObjData *);
void modesel_MillenniumStarHoverUpdate(omObjData *);
void modesel_MillenniumStarHopUpdate(omObjData *);
void modesel_MillenniumStarLeaveUpdate(omObjData *);
void modesel_MillenniumStarArriveUpdate(omObjData *);
s32 modesel_StickButtonsGet(s32);
s32 modesel_ChoiceExec(s32, s32);
s32 modesel_ChoiceNext(s32, s32);
void modesel_ChoiceMesShow(s32);
void modesel_PulseStart(s32);
omObjData *modesel_StarSettleStart(s32);
omObjData *modesel_StarHoverStart(s32);
void modesel_StarPosApply(s32, f32, f32, f32, f32);
void modesel_StarRotSet(s32, s32);
void modesel_CameraShakeUpdate(omObjData *);
void modesel_StarStateClear(void);
void modesel_RecordRead(void);
void modesel_ModelsCreate(void);
void modesel_PulseStateClear(void);
void modesel_CameraTurnClear(void);
void modesel_PanelSprCreate(void);
void modesel_PanelSprDispOn(void);
Process *modesel_CameraModelStart(void);
void modesel_PanelSprDispOff(void);
omObjData *modesel_MillenniumStarHoverStart(s32);
omObjData *modesel_MillenniumStarArriveStart(s32);
s32 modesel_StageBoardGet(s32);
u32 modesel_ChoiceRun(void);
void modesel_CameraModelStop(Process *);
void modesel_PanelSprKill(void);
void modesel_PulseStopAll(void);
void modesel_ModelsKill(void);
void modesel_CameraMoveStop(void);
void modesel_CameraMoveUpdate(omObjData *);
void modesel_ChoiceModelPosGet(s32, f32 *, f32 *, f32 *);
void modesel_AngleBlend(Vec *, Vec *, f32, Vec *);
void modesel_CameraTurnUpdate(omObjData *);
void modesel_StarHoverUpdate(omObjData *);
void modesel_StarSettleUpdate(omObjData *);
void modesel_StarSpin(s32, f32);
void modesel_StarFallWait(omObjData *);
f32 modesel_AngleOfVec(f32, f32);
s32 modesel_StageMapGet(s32);
s32 modesel_StageKindGet(s32);
void modesel_GuideRun(void);
void modesel_ChoiceCameraStart(s32);
void modesel_CursorMove(s32, s32);
void modesel_PulseUpdate(omObjData *);

#endif
