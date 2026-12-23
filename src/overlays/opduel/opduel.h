#ifndef OPDUEL_H
#define OPDUEL_H

// The opening scene of a duel board. The two players ride a floating platform down while the
// board's logo is shown; Start skips that part. Then the Millennium Star spins to pick who goes
// first, each player chooses with A or B to put their partner in front or at the back, and
// everyone gets 10 coins.

#include "common.h"
#include "../ovl_81_name/ovl_81.h"

typedef struct OpDuelFiles {
    s32 file[6];
} OpDuelFiles;

// Data
extern GW_PLAYER *opduel_Players[2];
extern Object *opduel_PartnerModels[2];
// In the board scene this is the Millennium Star (board object 0x3B). In the title scene the same
// variable holds the floating model (0x1301FF) that the players stand on.
extern Object *opduel_HostModel;
extern Object *opduel_ShadowModel;
extern OpDuelFiles opduel_BackFiles;
extern OpDuelFiles opduel_LogoFiles;
extern OpDuelFiles opduel_NameFiles;
extern OpDuelFiles opduel_NameFilesB;
extern Process *opduel_MainProcess;
extern Process *opduel_SubProc;
extern UnkBoard4 *opduel_LogoSprSet;
extern UnkBoard4 *opduel_NameSprSet;
extern Vec opduel_BoardPos[2];
extern Vec opduel_ChoiceTarget[];
extern Vec opduel_PartnerPos[2];
extern Vec opduel_PartnerTarget[2];
extern Vec opduel_HostPos;
extern Vec opduel_PlayerDirTarget[2];
extern Vec opduel_PlayerMoveTarget[2];
extern Vec opduel_PlayerPos[2];
extern Vec opduel_PlayerTurnDir[2];
extern Vec opduel_StagePos;
extern omObjData *opduel_FloatObj;
extern omObjData *opduel_SkipObj;
extern s16 opduel_Sparkle;
extern s32 *opduel_MotionTbl[];
extern s32 *opduel_PartnerMotionTbl[];
extern s32 opduel_HostMotionFiles;
extern s32 opduel_SkipF;
extern s32 opduel_StatusShownF;
extern u32 opduel_MotionFileTbl[];
extern u8 opduel_BoardNo;

// Functions
s32 opduel_SpawnSwirlParticle(s16 model, f32 x, f32 y, f32 z);
void opduel_HostMove(omObjData *obj);
void opduel_UpdateSwirl(s16);
void opduel_SceneProc(void);
void opduel_ExitCheck(omObjData *obj);
void opduel_ModelInit(void);
void opduel_BackInit(void);
void opduel_SkipCheck(omObjData *obj);
void opduel_FloatUpdate(omObjData *obj);
void opduel_TitleShow(void);
void opduel_MainProc(void);

#endif
