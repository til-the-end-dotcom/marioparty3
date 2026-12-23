#ifndef ENDOFTHELINE_H
#define ENDOFTHELINE_H

// End of the Line (overlay end_of_the_line).
//
// A two-team mine cart ride on a split screen. Each team's cart comes to a fork three times.
// The team picks left or right with the control stick before the fork, and the choice is
// checked against the correct one, which is random at each of the three forks. A wrong
// choice sends the cart over a slope and back to the start of the same stretch. The first
// cart through all three forks reaches the end and wins 10 coins for its rider.
//
// In the opening each cart throws its rider into the air, and the rider comes back down
// before the ride starts.
//
// The result is a draw if both carts finish on the same frame, or if the timer reaches 9000
// while both carts are still driving.
//
// Scene numbers (endOfTheLine_SetScene): 0 opening, 1 ride up to the fork, 2 fork close-up,
// 3 wrong way slope, 4 finish, 5 rider flying over the track, 6 draw.
// Scene requests are sent through endOfTheLine_SceneRequest[team]: bits 0-3 the scene,
// 0x10 free the black fade, 0x20 free the white fade, 0x40 start the rider 200 up,
// 0x80 give the camera its previous function back.
//
// The first opening camera and the riders of both teams are driven by separate objects.
// Several structs here are views of the same object memory, kept apart as the code uses them.
//
// MgFlowData (endOfTheLine_FlowData) fields used: 0x06 resultType, 0x18 winner,
// 0x22 finishDelay.
//
// Unnamed shared functions used (meanings inferred from use):
//   func_8001Cxxx_main  model flags, motions and camera masks (flag 4 hides a model)
//   func_8000Bxxx_main  sprite show, hide, position and scale
//   MgFlowStateGet / MgFlowStateSet (func_800E6E8C/6F0C_minigame)  minigame phase

typedef struct EotlSpriteView {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ u16 blackSpr[2];
    /* 0x08 */ u16 whiteSpr[1];
} EotlSpriteView;

typedef struct EotlFadeOwner {
    /* 0x00 */ u16 playerNo;
    /* 0x02 */ char unk02[0x1E];
    /* 0x20 */ omObjData *fadeObj;
} EotlFadeOwner;

typedef struct EotlFadeSprites {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ u16 blackSpr[2];
    /* 0x08 */ u16 whiteSpr[2];
} EotlFadeSprites;

typedef struct EotlCameraView {
    /* 0x00 */ u16 playerNo;
} EotlCameraView;

typedef struct EotlTurnView {
    char pad[0x58];
    f32 faceAngle;
    s16 anim;
} EotlTurnView;

typedef struct EotlMainWork {
    /* 0x00 */ u16 backSpr[6];  // [0-1] sky, [2-3] black fade, [4-5] white fade
    /* 0x0C */ u16 goalSpr[2];  // station picture of the finish
    /* 0x10 */ u16 drawSpr[4];  // [0-1] station picture of a draw, [2] divider
    /* 0x18 */ f32 trackZ[2][2];
} EotlMainWork;

typedef struct EotlPlayerWork {
    /* 0x00 */ u16 playerNo;
    /* 0x02 */ char unk02[0xA];
    /* 0x0C */ f32 speed;
    /* 0x10 */ char unk10[6];
    /* 0x16 */ u16 forkNo;
    /* 0x18 */ s16 scene;
    /* 0x1A */ char unk1A[0xA];
    /* 0x24 */ Vec cartPos;
    /* 0x30 */ Vec cartRot;
    /* 0x3C */ Vec riderPos;
    /* 0x48 */ Vec riderRot;
    /* 0x54 */ f32 slope;
    /* 0x58 */ char unk58[6];
    /* 0x5E */ u16 arrowSpr[4];
    /* 0x66 */ char unk66[2];
    /* 0x68 */ f32 arrowAngle;
    /* 0x6C */ f32 shadowScale;
    /* 0x70 */ char unk70[0x16];
    /* 0x86 */ s16 rideSe;
    /* 0x88 */ s16 rideSeVol;
} EotlPlayerWork;

typedef struct EotlRiderView {
    char pad0[2];
    u16 playerNo;
} EotlRiderView;

typedef struct EotlSmokeWork {
    /* 0x00 */ Vec pos[3];
    /* 0x24 */ f32 speedY[3];
    /* 0x30 */ s16 life[3];
    /* 0x36 */ s16 delay;
    /* 0x38 */ omObjData *cart;
} EotlSmokeWork;

typedef struct EotlCartSeView {
    /* 0x00 */ char unk00[0x86];
    /* 0x86 */ s16 rideSe;
    /* 0x88 */ s16 rideSeVol;
} EotlCartSeView;

typedef struct EotlFadeView {
    /* 0x00 */ u16 playerNo;
    /* 0x02 */ char unk02[0x1E];
    /* 0x20 */ omObjData *fadeObj;
    /* 0x24 */ char unk24[0x6C];
    /* 0x90 */ s16 fadeSeTimer;
    /* 0x92 */ s16 fadeSePlayedF;
} EotlFadeView;

typedef struct EotlSettleData {
    /* 0x00 */ f32 offsetY;
    /* 0x04 */ f32 offsetZ;
    /* 0x08 */ f32 stepY;
    /* 0x0C */ f32 stepZ;
    /* 0x10 */ u16 timer;
} EotlSettleData;

typedef struct EotlSettleView {
    /* 0x00 */ u16 playerNo;
    /* 0x04 */ omObjData *cameraObj;
} EotlSettleView;

typedef struct EotlRect {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} EotlRect;

typedef struct EotlSprPair {
    s16 right;
    s16 left;
} EotlSprPair;

typedef struct EotlCartWork {
    /* 0x00 */ u16 playerNo;
    /* 0x02 */ u16 player;
    /* 0x04 */ omObjData *cameraObj;
    /* 0x08 */ void (*cameraFunc)(omObjData *);
    /* 0x0C */ f32 speed;
    /* 0x10 */ u16 choice; // 0 right, 1 left
    /* 0x12 */ u16 forkChoice;
    /* 0x14 */ u16 prevChoice;
    /* 0x16 */ u16 lap;
    /* 0x18 */ u16 scene;
    /* 0x1A */ u16 anim;
    /* 0x1C */ u16 animTimer;
    /* 0x1E */ u16 flashTimer;
    /* 0x20 */ omObjData *fadeObj;
    /* 0x24 */ Vec cartPos;
    /* 0x30 */ Vec cartRot;
    /* 0x3C */ f32 riderX;
    /* 0x40 */ f32 riderY;
    /* 0x44 */ f32 riderZ;
    /* 0x48 */ Vec riderRot;
    /* 0x54 */ f32 slope;
    /* 0x58 */ f32 faceAngle;
    /* 0x5C */ u16 step;
    /* 0x5E */ u16 pickedArrowSpr[2];
    /* 0x62 */ u16 otherArrowSpr[2];
    /* 0x66 */ char unk66[2];
    /* 0x68 */ f32 arrowAngle;
    /* 0x6C */ f32 shadowScale;
    /* 0x70 */ u16 launchedF;
    /* 0x72 */ char unk72[2];
    /* 0x74 */ f32 riderSpeedY;
    /* 0x78 */ s16 waitTimer;
    /* 0x7A */ s16 choiceMemory[3];
    /* 0x80 */ u16 comSwitchTimer;
    /* 0x82 */ u16 comDecidedF;
    /* 0x84 */ u16 comChoice;
    /* 0x86 */ s16 rideSe;
    /* 0x88 */ char unk88[2];
    /* 0x8A */ u16 creakTimer;
    /* 0x8C */ s16 seFadeDelay;
    /* 0x8E */ s16 screamSe;
    /* 0x90 */ s16 fadeSeTimer;
    /* 0x92 */ s16 fadeSePlayedF;
} EotlCartWork;

typedef struct EotlEndingView {
    /* 0x00 */ char pad0[4];
    /* 0x04 */ omObjData *cameraObj;
    /* 0x08 */ char pad8[0x54];
    /* 0x5C */ u16 step;
} EotlEndingView;

extern omObjData *endOfTheLine_StageObj;
extern omObjData *endOfTheLine_StopPuffs[];
extern Vec endOfTheLine_CameraTargets[];
extern Vec endOfTheLine_CameraEyes[];
extern Vec endOfTheLine_CameraUps[];
extern s32 endOfTheLine_OpeningObj;
extern s32 endOfTheLine_EndingObj;
extern u16 endOfTheLine_FinishedF;
extern u16 endOfTheLine_TimeUpF;
extern u16 endOfTheLine_DrawF;
extern s16 endOfTheLine_TeamFinishedF[2];
extern s16 endOfTheLine_ComTeamCount;
extern s16 endOfTheLine_ComSmartTeam;
extern u16 endOfTheLine_WinnerViewF;
extern u16 endOfTheLine_CorrectChoices[];
extern s16 endOfTheLine_SceneRequest[2];
extern s16 endOfTheLine_WinnerTeam;
extern omObjData *endOfTheLine_Carts[];
extern u8 endOfTheLine_FlowWinner;
extern s32 D_800A178C_main[][6];
extern omObjData *endOfTheLine_SmokeObjs[];
extern s16 endOfTheLine_ViewMasks[];
extern u16 endOfTheLine_EndingStep;
extern s16 D_800EB934_minigame;
extern s16 endOfTheLine_CartSounds[][12];
extern u16 endOfTheLine_OpeningStep;
extern f32 endOfTheLine_SplitX;
extern f32 endOfTheLine_ViewSpriteX[];
extern EotlRect endOfTheLine_Scissors[];
extern EotlRect endOfTheLine_Viewports[];
extern u8 endOfTheLine_FlowData[];
extern s16 endOfTheLine_SpriteFileBack;
extern s16 endOfTheLine_SpriteFileWhite;
extern s16 endOfTheLine_SpriteFileBlack;
extern s16 endOfTheLine_SpriteFileGoal;
extern s16 endOfTheLine_SpriteFileDraw;
extern EotlSprPair endOfTheLine_ArrowPickedFiles;
extern EotlSprPair endOfTheLine_ArrowOtherFiles;
extern s16 endOfTheLine_SpriteFileDivider;
extern f32 endOfTheLine_StreakDistances[][5];
extern f32 endOfTheLine_StreakScales[][5];
extern Vec endOfTheLine_StreakBlend[];
extern f32 endOfTheLine_WinnerZoom;
extern u16 endOfTheLine_LeavingF;
extern s32 endOfTheLine_StreakFiles[];
extern s32 endOfTheLine_StreakModelFlags[];
extern s32 endOfTheLine_ForkFiles[];
extern s16 endOfTheLine_ForkSounds[][12];
extern u16 endOfTheLine_ArrowX[];
extern f32 endOfTheLine_UnusedC668;

void espDispOff(u16);
void espTPLvlSet(u16, s16);
void endOfTheLine_UpdateJudge(omObjData *obj);
void endOfTheLine_StopPuffIdle(void);
void endOfTheLine_UpdateCameraZoomIn(omObjData *obj);
void HuSndSeFxMixSet(s16, s32);
void MgFlowStateSet(s32);
void endOfTheLine_UpdateBlackFade(omObjData *obj);
void endOfTheLine_UpdateWhiteFade(omObjData *obj);
void endOfTheLine_UpdateCart(omObjData *obj);
void endOfTheLine_UpdateCameraChase(omObjData *obj);
void HmfLightStatSet(s32, s32, s32);
void omCameraViewAddMulti(s32);
void CharVoiceInit(void);
void MgFlowInit(void *);
void endOfTheLine_InitJudge(omObjData *obj);
void endOfTheLine_InitStage(omObjData *obj);
void endOfTheLine_CreateSmoke(void);
void endOfTheLine_InitCart(omObjData *obj);
void endOfTheLine_UpdateCameras(omObjData *obj);
void endOfTheLine_CreateStopPuffs(void);
void endOfTheLine_SetScene(omObjData *stage, omObjData *cart, s16 scene);
void endOfTheLine_UpdateStreaks(u16 type, omObjData *obj, f32 x, f32 y, f32 z);
void endOfTheLine_UpdateCameraWrongWay(omObjData *obj);
void endOfTheLine_StartWhiteFade(omObjData *obj, s32 speed);
void endOfTheLine_UpdateRiderTurn(omObjData *obj);
void endOfTheLine_ShowStopPuff(omObjData *obj);
void endOfTheLine_UpdateWrongWay(omObjData *obj);
void HuAudFXPanSet(s16, s8);
u16 MgFlowTimeGet(void);
void endOfTheLine_Exit(void);
void endOfTheLine_UpdateOpening(omObjData *obj);
void endOfTheLine_UpdateEnding(void);
void endOfTheLine_EndBlackFade(EotlFadeOwner *args);
void endOfTheLine_EndWhiteFade(EotlFadeOwner *args);
void endOfTheLine_StartSmoke(u16 idx);
void endOfTheLine_UpdateStopping(omObjData *obj);
void endOfTheLine_UpdateCameraWinner(omObjData *obj);
void endOfTheLine_SetCameraFinish(omObjData *obj);
void espAttrSet(u16, s32);
void endOfTheLine_UpdateOpeningTrack(omObjData *obj);
void endOfTheLine_UpdateSmoke(omObjData *obj);
void endOfTheLine_UpdateOpeningCart(omObjData *obj);
void endOfTheLine_UpdateCameraOpening(omObjData *obj);
s16 ModelRead2(s32, s32);
void Hu3DModelLightCreate(s16, s32);
void Hu3DModelLightColorSet(s16, s32, s32, s32);
void Hu3DModelLightDirSet(s16, f32, f32, f32);
void endOfTheLine_UpdateRiderLanding(omObjData *obj);
void endOfTheLine_UpdateCameraFlung(omObjData *obj);
void endOfTheLine_UpdateCameraSettle(omObjData *obj);
s16 endOfTheLine_ComChooseStick(omObjData *obj);
void endOfTheLine_StartBlackFade(omObjData *obj, s32 speed);
void endOfTheLine_UpdateFork(omObjData *obj);
void endOfTheLine_UpdateCameraFork(omObjData *obj);
void espScaleSet(u16, f32, f32);
s32 MgFlowStateGet();
void endOfTheLine_OverlayMain(void);
void endOfTheLine_SetWinner(void);
void endOfTheLine_SetDrawPose(omObjData *obj);

#endif
