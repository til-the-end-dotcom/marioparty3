#ifndef MPIQ_H
#define MPIQ_H

// M.P.I.Q. (overlay mpiq). A quiz for four players.
//
// A question is typed out in a window. A player buzzes in with A, which makes them jump
// into the block above them. Once on the ground they answer with A, B or Z. A right
// answer raises their platform one step, and three right answers win. A wrong answer drops
// the block on them and they sit out the next question. After ten questions without a
// winner, the single player with the most right answers wins, if there is one. The winner
// gets 10 coins.
//
// Questions 0-35 are fixed text (choice 0 is the right one). Questions 36-48 use saved game
// data and 49-63 use the current board game's numbers. The last group is skipped when
// system flag 0x1C is set.
//
// Quiz flags (mpiq_QuizFlags): 2 buzzing closed, 4 someone buzzed, 0x10 question fully
// shown and counting down, 0x20 waiting for the answer.
// Answer format flags (mpiq_AnswerFormats): 1 numbers, 2 the question has an inserted
// name, 4 times, 0x20 numbers with two decimals.
//
// There is an endless test mode (mpiq_EndlessF). Nothing in this overlay turns it on.
//
// Unnamed shared functions used (meanings inferred from use):
//   func_800Exxxx_minigame  player objects, their motions and input, and the game flow
//   func_8005xxxx_main      message windows
//   func_8000xxxx_main      models and sprites (8000BB54 shows a sprite, 8000BB94 hides it)
//   func_8001Cxxx_main      model flags and motions (flag 4 hides a model)

typedef struct MpiqBlockWork {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 speed;
    /* 0x0C */ f32 baseY;
    /* 0x10 */ s32 flags;
    /* 0x14 */ s32 timer;
    /* 0x18 */ s32 player;
    /* 0x1C */ f32 scale;
    /* 0x20 */ s32 alpha;
    /* 0x24 */ s16 hitF;
} MpiqBlockWork; // sizeof 0x28

typedef struct MpiqDizzyWork {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 timer;
} MpiqDizzyWork;

typedef struct MpiqPillarWork {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ f32 x;
    /* 0x0C */ char unk0C[0xC];
    /* 0x18 */ f32 y[4];
    /* 0x28 */ f32 scale[4];
    /* 0x38 */ s32 segment;
    /* 0x3C */ u32 flags;
    /* 0x40 */ s32 player;
} MpiqPillarWork;

typedef struct MpiqImpactWork {
    /* 0x00 */ u32 flags;
} MpiqImpactWork;

typedef struct MpiqHostActor {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ f32 angle;
    /* 0x0C */ s32 flags;
} MpiqHostActor;

typedef struct MpiqDizzyData {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 count;
} MpiqDizzyData;

typedef struct MpiqComPlan {
    /* 0x00 */ s32 jumpDelay;
    /* 0x04 */ s32 pressDelay;
    /* 0x08 */ u16 button;
    /* 0x0A */ char unk0A[2];
} MpiqComPlan;

typedef struct MpiqHeightTable {
    /* 0x00 */ f32 height[8];
} MpiqHeightTable;

typedef struct MpiqMarkWork {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ s32 flags;
    /* 0x0C */ f32 scale;
} MpiqMarkWork;

typedef struct MpiqHeights {
    f32 y[3];
} MpiqHeights;

typedef struct MpiqBounceTable {
    /* 0x00 */ f32 y[12];
} MpiqBounceTable;

typedef struct MpiqMotionNos {
    s32 v[8];
} MpiqMotionNos;

typedef struct MpiqPlayerSetup {
    /* 0x000 */ char unk000[0x10C];
    /* 0x10C */ s16 (*isJumpLocked)(void);
} MpiqPlayerSetup;

typedef struct MpiqPlayerData {
    /* 0x00 */ char pad00[0x57];
    /* 0x57 */ s8 pad;
    /* 0x58 */ char pad58;
    /* 0x59 */ s8 player;
    /* 0x5A */ char pad5A[6];
    /* 0x60 */ s32 unused60;
} MpiqPlayerData;

typedef struct MpiqActorWork {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ s8 unk03;
    /* 0x04 */ s8 unk04;
    /* 0x05 */ char unk05[3];
    /* 0x08 */ f32 unk08;
    /* 0x0C */ char unk0C[0xA4];
    /* 0xB0 */ void *unkB0;
} MpiqActorWork; // sizeof 0xB4

typedef struct {
    char unk00[0xC];
    s32 flags;
} MpiqHostView;

extern s16 mpiq_JumpLockedF;
extern s32 mpiq_Winner;
extern s32 fontcolor;
extern u8 D_800D6A90_main;
extern s16 mpiq_Window;
extern omObjData *mpiq_Blocks[];
extern s32 mpiq_PlatformFlags[];
extern s32 mpiq_PlatformSteps[];
extern omObjData *D_800EC598_minigame[];
extern omObjData *mpiq_Platforms[];
extern omObjData *mpiq_Dizzy;
extern omObjData *mpiq_Pillars[];
extern omObjData *mpiq_Impact;
extern omObjData *mpiq_Host;
extern u16 mpiq_TitleSprite;
extern s32 mpiq_CameraNo;
extern f32 mpiq_Heights[];
extern u8 mpiq_FlowResult[];
extern s32 mpiq_Answerer;
extern s16 mpiq_QuizFlags;
extern s32 mpiq_OutFlags[];
extern MpiqComPlan mpiq_ComPlans[];
extern const MpiqHeightTable mpiq_HeadHeights;
extern f32 D_800EB774_minigame;
extern s16 D_800EB930_minigame;
extern s16 D_800EB932_minigame;
extern s32 D_800EBE24_minigame;
extern s16 D_800EBE28_minigame;
extern u8 D_800EBEB0_minigame[];
extern s16 D_800EC280_minigame;
extern u8 mpiq_FlowData[];
extern s8 mpiq_Unused9B8;
extern s16 mpiq_Unused9BA;
extern s32 mpiq_EndlessF;
extern s32 mpiq_QuestionNoBase;
extern s32 mpiq_EndlessNextQuestion;
extern omObjData *mpiq_AnswerMark;
extern u16 mpiq_MarkSprites[3];
extern s16 mpiq_MarkFiles[];
extern const MpiqHeights mpiq_StepHeightValues;
extern f32 mpiq_StepHeights[];
extern s32 mpiq_Answer;
extern s32 mpiq_SecondsLeft;
extern const MpiqBounceTable mpiq_RingOffsets;
extern s16 mpiq_AnswererLow;
extern s32 mpiq_SuffixMessages[];
extern s32 mpiq_UnusedClearedArray[];
extern s32 mpiq_RightAnswer;
extern s32 mpiq_SubjectAnswers[];
extern s16 mpiq_RightChoices[];
extern s32 mpiq_QuestionMessages[];
extern s32 mpiq_Choices[][4];
extern s32 mpiq_WrongPickCount;
extern s32 D_800A178C_main[][6];
extern f32 mpiq_ColumnX[];
extern const MpiqMotionNos mpiq_RecoverMotionNos;
extern s32 mpiq_RightCounts[];
extern s16 mpiq_Question;
extern u16 mpiq_AnswerFormats[];
extern omObjData *D_800EC1C0_minigame[];
extern f32 mpiq_ActorScale;
extern u16 mpiq_ResultSprites[];
extern u16 mpiq_TitleBackSprite;
extern s16 mpiq_SubjectMessages[];
extern s32 mpiq_RightPick;
extern s32 mpiq_WrongPicks[];
extern s32 mpiq_SubjectPick;
extern s16 D_800EB934_minigame;
extern const char mpiq_NumberFormat[];
extern s16 mpiq_QuestionWindow;

void mpiq_InitPlayer(s32 objAddr, s32 player);
void mpiq_UpdateTitlePulse(omObjData *obj);
void HuSprResKillAll(void);
void MgPlayerMotionForce(omObjData *, s32);
void MgPlayerMotionSwap(omObjData *, s32, s32);
void mpiq_UpdateEndlessLabel(omObjData *obj);
void Hu3DModelAttrChange(s16, s32, s32);
s32 print8(u16 x, u16 y, char *src);
void mpiq_UpdateImpact(omObjData *obj);
void mpiq_UpdateDizzy(void);
void *HuMemAllocTag(s32 size, s16 tag);
void espScaleSet(u16, f32, f32);
s32 omCameraViewAdd(void);
void HuAudFXStopAll(void);
s32 MgFlowUpdate(omObjData *);
void mpiq_Exit(void);
void MgPlayerMain(omObjData *);
void mpiq_PressCom(s32 player);
void mpiq_InitCamera(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z);
void mpiq_CreateImpact(void);
void mpiq_CreateDizzy(void);
void mpiq_HideWindowOnPause(void);
void mpiq_InitPlayer0(s32 objAddr);
void mpiq_InitPlayer1(s32 objAddr);
void mpiq_InitPlayer2(s32 objAddr);
void mpiq_InitPlayer3(s32 objAddr);
void Hu3DGridHitListInit(void *, s32);
void CharVoiceInit(void);
void MgPhysicsInit(void);
void MgShadowTypeSet(s32);
void MgFlowInit(void *);
void mpiq_UpdateFlow(omObjData *obj);
void mpiq_CreateScreen(void);
void mpiq_DropTitleProcess(void);
void mpiq_CreatePlatforms(void);
void mpiq_CreateBlocks(void);
void mpiq_CreatePillars(void);
void mpiq_CreateHost(void);
void mpiq_CreateAnswerMarks(void);
void mpiq_PrepareQuestions(void);
void mpiq_QuizProcess(void);
void mpiq_ComInputProcess(void);
void mpiq_UpdateAnswerMark(omObjData *obj);
void mpiq_ReadAnswerProcess(void);
void MgObjBoxWallSet(omObjData *, f32, f32, f32, f32, f32, f32);
void mpiq_UpdatePlatform(omObjData *obj);
void Hu3DModelColorChangeInit(s16);
void mpiq_UpdateBlock(omObjData *obj);
void mpiq_UpdatePillar(omObjData *obj);
void GMesPosSet(s16, f32, f32);
void MgPlayerFallSpeedSet(omObjData *, f32);
s32 mpiq_IsPlayerGrounded(s32 index);
s16 mpiq_IsTouching(omObjData *a, omObjData *b);
void mpiq_PlayImpact(f32 x, f32 y, f32 z);
void MgPlayerSquashStart(omObjData *, s32);
s32 mpiq_CheckQuestion(s32 index, s32 question);
void mpiq_PickSubject(s32 index);
void mpiq_FindAnswer(s32 index);
s16 mpiq_MakeChoice(s32 index, s32 slot);
void mpiq_UpdatePlayer(omObjData *obj);
s16 mpiq_IsJumpLocked(void);
void Hu3DCamScreenTo3D(s32, f32, f32 *, f32 *);
void MgPlayerHitFlagSet(omObjData *, s32, s32);
s16 HuWinStrLen(u8 *str);
void MgStageObjSet(u16);
void mpiq_CreateTitlePulse(void);
void mpiq_UpdateHost(omObjData *obj);
u16 GWMgRecordGet(s16);
s16 MgStoryRankTotalGet(s16);
s32 mpiq_MakeWrongCharacter(s32 index);
s32 mpiq_MakeWrongNumber(s32 index, s32 count, s32 offset, s32 step);
void mpiq_PlanCom(s32 player);
s16 mpiq_ShowQuestion(void);
s16 mpiq_ShowChoices(void);
void mpiq_CountdownProcess(void);
void mpiq_UpdateBuzz(omObjData *obj);
void MgFlowStateSet(s32);
void mpiq_OverlayMain(void);
void mpiq_RaisePlatform(s32 index, s32 value);
void mpiq_DropBlock(s32 index);
void mpiq_StopBlockMotion(s32 index);
void mpiq_BurstBlocks(void);
void mpiq_ShowDizzy(s32 player);
void mpiq_HideDizzy(void);
void mpiq_GrowPillar(s32 player);
void mpiq_TurnHost(s32 flag);
void mpiq_BuzzProcess(void);
void mpiq_CreateEndlessLabel(void);
void mpiq_PrintMotionError(void);

#endif
