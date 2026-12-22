#ifndef OPDUEL_H
#define OPDUEL_H

// The opening scene of a duel board: the two players arrive, the board's logo is shown,
// then the board starts. A human player can skip it with Start.

#include "common.h"
#include "../ovl_81_name/ovl_81.h"

typedef struct OpDuelS6 {
    s32 v[6];
} OpDuelS6;

// Data
extern GW_PLAYER *opduel_Players[2];
extern Object *opduel_PartnerModels[2];
// In the board scene this is the Millennium Star (board object 0x3B). In the title scene the same
// variable holds the floating model (0x1301FF) that the players stand on.
extern Object *opduel_HostModel;
extern Object *opduel_StageModel;
extern OpDuelS6 opduel_BackFiles;
extern OpDuelS6 opduel_LogoFiles;
extern OpDuelS6 opduel_NameFiles;
extern OpDuelS6 opduel_NameFilesB;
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
extern s16 opduel_EffectModel;
extern s32 *opduel_MotionTbl[];
extern s32 *opduel_PartnerMotionTbl[];
extern s32 opduel_HostMotionFiles;
extern s32 opduel_SkipF;
extern s32 opduel_StatusShownF;
extern u32 opduel_MotionFileTbl[];
extern u8 opduel_BoardNo;

// Functions
s32 opduel_SwirlParticleAdd(s16 model, f32 x, f32 y, f32 z);
void opduel_HostMove(omObjData *obj);
void opduel_SwirlHook(s16);
void opduel_SceneProc(void);
void opduel_ExitCheck(omObjData *obj);
void opduel_ModelInit(void);
void opduel_BackInit(void);
void opduel_SkipCheck(omObjData *obj);
void opduel_FloatUpdate(omObjData *obj);
void opduel_TitleShow(void);
void opduel_MainProc(void);

#endif
