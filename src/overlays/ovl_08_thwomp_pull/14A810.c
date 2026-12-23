#include "common.h"
#include "thwompPull.h"
typedef struct {
    /* 0x00 */ s8 playerNo;  // Index into GwPlayer.
    /* 0x01 */ s8 slot;      // 0 plays alone, 1 to 3 are the team.
    /* 0x02 */ s8 pad;       // Controller number.
    /* 0x03 */ s8 chr;
    /* 0x04 */ s8 cpuLevel;  // -1 for a human.
    /* 0x05 */ char unk05[1];
    /* 0x06 */ s16 eyeAnim;
    /* 0x08 */ s16 mouthAnim;
    /* 0x0C */ s32 winVoice; // Sound played when this player wins.
} ThwompPlayer; // Size 0x10

// The result part of thwompPull_FlowData, from its offset 0x06 on.
typedef struct {
    /* 0x00 */ u8 resultType;
    /* 0x01 */ char unk01[0x11];
    /* 0x12 */ u8 winner;
    /* 0x13 */ u8 otherWinner1;
    /* 0x14 */ u8 otherWinner2;
    /* 0x15 */ char unk15[7];
    /* 0x1C */ s16 finishDelay; // Frames.
    /* 0x1E */ s16 closeDelay;  // Frames.
} ThwompResult;

#include "overlays/minigame.h"
#include "game/pause.h"
#include "game/hmfman.h"
#include "game/audio.h"
#include "game/wipe.h"
#include "game/gamework_data.h"
u8 HuSprAnimDataLoad(s32);
typedef struct ThwompHookMot {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ char unk10[0xC];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ char unk28[0x24];
    /* 0x4C */ u8 unk4C;
} ThwompHookMot;
ThwompHookMot *Hu3DModelObjGroupGet(s16, char *);
void Hu3DModelHookSet(s16, s16, char *);
extern u32 thwompPull_FrameCount;
extern f32 thwompPull_PullZ[2];
extern u8 thwompPull_StepTimer[2];
extern u8 thwompPull_MissTimer[2][3];
extern u16 thwompPull_PressTimer[2];
extern u8 thwompPull_PressF[2];
extern u8 thwompPull_OrderStep[2];
extern u8 thwompPull_ButtonOrder[2][3];
extern u8 thwompPull_CrackNo[2];
extern f32 thwompPull_CrackZ[2][2];
extern u8 thwompPull_CrackFrame[2][2];
extern f32 thwompPull_BallX[2][4];
extern f32 thwompPull_BallY[2][4];
extern f32 thwompPull_BallZ[2][4];
extern f32 thwompPull_BallVelX[2][4];
extern f32 thwompPull_BallVelY[2][4];
extern f32 thwompPull_BallVelZ[2][4];
extern u8 thwompPull_BallState[2];
extern f32 thwompPull_BallBreakTime[2];
extern u8 thwompPull_ThrowTimer[2];
extern s8 thwompPull_CpuTimer[4];
extern u8 thwompPull_CpuMissF[4];
extern u8 thwompPull_StunTimer[4];
extern u8 thwompPull_ReachTimer[4];
extern u16 thwompPull_ThrowFrame[2];
extern u8 thwompPull_DustTimer[2][3];
extern f32 thwompPull_DustZ[2][3];
extern u8 thwompPull_BreakModelTimer[2];
extern f32 thwompPull_HopHeights[];

void Hu3DModelLightDirSet(s16, f32, f32, f32);
void Hu3DModelLightColorSet(s16, s32, s32, s32);
void Hu3DModelLightCreate(s16, s32);
s32 Hu3DMotionBake(s32, s32);
void Hu3DMotionBakeSet(s32, s32, s16);
void HmfAnimHide(HmfData *);

// Tables whose data gcc shares with initializers in thwompPull_SideCreate, so they are copied as
// structs.
typedef struct {
    f32 v[4];
} ThwompF4;
typedef struct {
    s32 v[8];
} ThwompS8;
extern const ThwompF4 thwompPull_WinJumpShiftX;
extern const ThwompF4 thwompPull_WinJumpShiftZ;
extern const ThwompS8 thwompPull_ChrIndexTbl;

void Hu3DMotionBakeKill(s32);
extern s16 mgWinMesF;
extern ThwompResult thwompPull_Result;
extern u32 thwompPull_WinJumpTimer;
extern f32 thwompPull_WinX[3];
extern f32 thwompPull_WinY[3];
extern f32 thwompPull_WinZ[3];
extern f32 thwompPull_WinVelX[3];
extern f32 thwompPull_WinVelY[3];
extern f32 thwompPull_WinVelZ[3];
extern ThwompPlayer *thwompPull_Players[4];
extern f32 thwompPull_PlayerY[];
extern s32 thwompPull_RopeAnim;
extern s16 thwompPull_State;
extern f32 thwompPull_PlayerZ[];
extern omObjData *thwompPull_TeamObj;
extern u16 thwompPull_ExitF;
extern f32 thwompPull_PlayerX[];
extern s32 thwompPull_StateTimer;
extern u8 thwompPull_QuitTimer;
extern s32 thwompPull_SnowmanAnims[2];

extern f32 thwompPull_ShakeY[2];
extern s32 thwompPull_IntroTimer;
extern u8 thwompPull_ShakeFrames[];
extern u8 thwompPull_ShakeFramesTeam;
extern s8 thwompPull_WinSide;
extern omObjData *thwompPull_SideObjs[];
extern f32 thwompPull_ZoomRate;
void thwompPull_ViewDraw(s16 *, s16 *, s16 *, s16 *);

void thwompPull_SideCreate(omObjData *, s32);

void thwompPull_SideUpdate(omObjData *);

typedef struct ThwompPullUnk98 {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ f32 unk08;
} ThwompPullUnk98;

typedef struct ThwompFileList {
    /* 0x00 */ s32 file[10];
} ThwompFileList;
extern const ThwompFileList thwompPull_SprFiles;
extern s16 thwompPull_SprData[];
extern s16 thwompPull_Sprites[];
void thwompPull_ViewUpdate(void);

void thwompPull_GameInit(omObjData *);
void thwompPull_SprCreate(omObjData *);
void thwompPull_SoloSideInit(omObjData *);
void thwompPull_TeamSideInit(omObjData *);
extern omObjData *thwompPull_CameraObj;
extern omObjData *thwompPull_SideObjs[2];
extern const s16 thwompPull_PreloadChars[];
extern MgFlowData thwompPull_FlowData;
void Hu3DBGColorSet(s32, s32, s32);

extern u8 thwompPull_ProgressDrawSkipF;

// Entry point: set up the split screen, the objects and the game flow data.
void thwompPull_OvlEntry(void) {
    omObjData *cameraObj;
    omObjData *viewObj;
    s16 n;

    HmfSprInit(0x20);
    omInitObjMan(50, 0);
    omSysObjInit();
    Hu3DBGColorF = 1;
    omCameraInit(2);
    omCameraViewAddMulti(2);
    ScissorSet(0, 0.0f, 0.0f, 140.0f, 240.0f);
    ScissorSet(1, 180.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 320.0f, 480.0f, 511.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 960.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 65.0f, 500.0f, 3000.0f);
    Hu3DCamSetPerspective(1, 65.0f, 500.0f, 3000.0f);
    Hu3DFogSet(950, 1000, 0xFF, 0xFF, 0xFF);
    Hu3DBGColorSet(0xFF, 0xFF, 0xFF);
    HmfLightMaxSet(2);
    HmfLightDirSet(0, 0.0f, 0.0f, 90.0f);
    HmfLightColorSet(0, 0x90, 0x90, 0x90);
    HmfLightDirSet(1, -39.0f, 45.0f, 104.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    CenterM[0].x = 0.0f;
    CenterM[0].y = 115.0f;
    CenterM[0].z = -500.0f;
    CRotM[0].x = -16.0f;
    CRotM[0].y = 0.0f;
    CRotM[0].z = 0.0f;
    CZoomM[0] = 1260.0f;
    CenterM[1].x = 0.0f;
    CenterM[1].y = 115.0f;
    CenterM[1].z = -500.0f;
    CRotM[1].x = -16.0f;
    CRotM[1].y = 0.0f;
    CRotM[1].z = 0.0f;
    CZoomM[1] = 1260.0f;
    omAddObj(0, 0, 0, -1, thwompPull_GameInit);
    cameraObj = omAddObj(8, 1, 1, -1, thwompPull_SprCreate);
    thwompPull_CameraObj = cameraObj;
    omSetStatBit(cameraObj, 0xA0);
    thwompPull_SideObjs[0] = omAddObj(3, 52, 21, -1, thwompPull_SoloSideInit);
    thwompPull_SideObjs[1] = omAddObj(3, 52, 21, -1, thwompPull_TeamSideInit);
    viewObj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    viewObj->work[0] = 2;
    omSetStatBit(viewObj, 0xA0);
    GMesPreload(thwompPull_PreloadChars, 1);
    WipeCreateIn(0xFF, 0x10);
    thwompPull_FlowData.type = 2; // type: which start and finish messages
    n = -1;
    thwompPull_FlowData.openDelay = 75; // openDelay
    thwompPull_FlowData.timer = 1800; // timer: 1800 frames
    thwompPull_FlowData.timeDisplay = 2; // timeDisplay: seconds
    thwompPull_FlowData.timerMode = 1; // timerMode: counts down
    thwompPull_FlowData.finishDelay = 45; // finishDelay
    thwompPull_FlowData.closeDelay = 165; // closeDelay
    thwompPull_FlowData.newRecordF = 0;
    thwompPull_FlowData.gaugeType = 0;
    thwompPull_FlowData.timeLimit = n; // timeLimit: off (-1)
    MgFlowInit(&thwompPull_FlowData);
}

extern f32 thwompPull_Progress[4];
extern ThwompPlayer thwompPull_PlayerData[4];
extern u8 thwompPull_SlotOfPlayer[];
void thwompPull_ProgressDraw(Gfx **, s32, s32);
void thwompPull_GameUpdate(void);

// Reset the game and put each player in a slot: slot 0 is alone, slots 1 to 3 are the team.
void thwompPull_GameInit(omObjData *obj) {
    s32 i;
    s32 group;

    thwompPull_ExitF = 0;
    thwompPull_State = THWOMP_INTRO;
    thwompPull_StateTimer = 0;
    thwompPull_IntroTimer = 0;
    thwompPull_WinSide = SIDE_NONE;
    thwompPull_QuitTimer = 0;
    thwompPull_ZoomRate = thwompPull_Progress[0] = thwompPull_Progress[1] = thwompPull_Progress[2] =
        thwompPull_Progress[3] = 0.0f;
    thwompPull_ShakeFrames[0] = thwompPull_ShakeFrames[1] = 0;
    for (i = 0; i < 4; i++) {
        thwompPull_Players[i] = &thwompPull_PlayerData[i];
        bzero(thwompPull_Players[i], sizeof(ThwompPlayer));
    }
    for (i = 0; i < 4; i++) {
        group = GwPlayer[i].group;
        group = (group == 3) ? 1 : ((group == 1) ? 3 : group);
        thwompPull_SlotOfPlayer[i] = group;
        thwompPull_Players[group]->playerNo = i;
        thwompPull_Players[group]->pad = GwPlayer[i].pad;
        thwompPull_Players[group]->chr = GwPlayer[i].chr;
        thwompPull_Players[group]->slot = group;
        thwompPull_Players[group]->cpuLevel = (GwPlayer[i].stat & 1) ? GwPlayer[i].cpu_difficulty : -1;
    }
    Hu3DHookFuncCreate(0, thwompPull_ProgressDraw, 2);
    obj->func = (void (*)(omObjData *))thwompPull_GameUpdate;
}

const s16 thwompPull_PreloadChars[] = {
    -32160, -32159, -32158, -32157, -32156, -32155, -32154, -32153, -32152, -32151, -32150, -32149,
    -32148, -32147, -32146, -32145, -32144, -32143, -32142, -32141, -32140, -32139, -32138, -32137,
    -32136, -32135, 0, 0,
};

const ThwompF4 thwompPull_WinJumpShiftX = { { -23.0f, -98.0f, -86.0f, -98.0f } };

const ThwompF4 thwompPull_WinJumpShiftZ = { { -46.0f, -3.0f, -35.0f, -3.0f } };

const ThwompS8 thwompPull_ChrIndexTbl = { { 0, 1, 2, 3, 4, 5, 6, 7 } };

// Run the stages of the game, give the coins to the winners and leave the overlay.
void thwompPull_GameUpdate(void) {
    s32 k;
    ThwompF4 shiftX;
    ThwompF4 shiftZ;
    ThwompS8 chrFaceTbl;
    omObjData *obj;
    s32 i;
    s8 n;
    u8 j;

    thwompPull_StateTimer++;
    thwompPull_IntroTimer++;
    MgFlowUpdate();
    switch (thwompPull_State) {
        case THWOMP_INTRO:
            if (thwompPull_StateTimer == 1 && thwompPull_ExitF == 0 && omSysExitReq == 0) {
                HuAudFXPlay(0x335);
            }
            if (MgFlowStateGet() == 1) {
                thwompPull_State = THWOMP_START;
                thwompPull_StateTimer = 0;
            }
            break;
        case THWOMP_START:
            if (thwompPull_StateTimer == 31 && thwompPull_ExitF == 0 && omSysExitReq == 0) {
                HuAudSeqPlay(0x2E);
            }
            if (MgFlowStateGet() == 2) {
                thwompPull_State = THWOMP_PLAY;
                thwompPull_StateTimer = 0;
            }
            break;
        case THWOMP_PLAY:
            if (thwompPull_WinSide != SIDE_NONE || MgFlowStateGet() == 3) {
                if (thwompPull_WinSide == SIDE_NONE) {
                    thwompPull_State = THWOMP_DRAW;
                    thwompPull_WinSide = SIDE_DRAW;
                } else {
                    thwompPull_State = THWOMP_WIN;
                }
                thwompPull_StateTimer = 0;
            }
            if (thwompPull_State != THWOMP_WIN) {
                break;
            }
            /* fallthrough */
        case THWOMP_WIN:
        case THWOMP_WIN_POSE:
            if (thwompPull_StateTimer == 0) {
                if (MgFlowStateGet() != 3) {
                    MgFlowStateNext();
                }
                if (thwompPull_WinSide == SIDE_SOLO) {
                    thwompPull_Result.resultType = 0;
                    thwompPull_Result.winner = thwompPull_Players[0]->playerNo;
                    GwPlayer[thwompPull_Players[0]->playerNo].bonusCoin = 10;
                } else {
                    thwompPull_Result.resultType = 2;
                    thwompPull_Result.winner = thwompPull_Players[1]->playerNo;
                    thwompPull_Result.otherWinner1 = thwompPull_Players[3]->playerNo;
                    thwompPull_Result.otherWinner2 = thwompPull_Players[2]->playerNo;
                    GwPlayer[thwompPull_Players[1]->playerNo].bonusCoin = 10;
                    GwPlayer[thwompPull_Players[2]->playerNo].bonusCoin = 10;
                    GwPlayer[thwompPull_Players[3]->playerNo].bonusCoin = 10;
                }
            }
            if (thwompPull_StateTimer == 2) {
                MgFlowResultDelaySet(30);
            }
            if (thwompPull_StateTimer >= 31 && thwompPull_StateTimer < 62) {
                thwompPull_ZoomRate = (thwompPull_StateTimer - 31) / 30.0;
            }
            if (thwompPull_StateTimer >= 32 && thwompPull_StateTimer < 80) {
                n = thwompPull_WinSide;
                if (n < 2) {
                    obj = thwompPull_SideObjs[n];
                    if (thwompPull_WinJumpTimer == 0) {
                        for (i = 0; i < thwompPull_WinSide * 2 + 1; i++) {
                            thwompPull_WinX[i] = thwompPull_PlayerX[thwompPull_WinSide + i];
                            thwompPull_WinY[i] = thwompPull_PlayerY[thwompPull_WinSide + i];
                            thwompPull_WinZ[i] = thwompPull_PlayerZ[thwompPull_WinSide + i];
                            thwompPull_WinVelX[i] = (thwompPull_WinSide != SIDE_SOLO) ? (1 - i) * 1.5 : 0.0f;
                            thwompPull_WinVelY[i] = 38.0f;
                            thwompPull_WinVelZ[i] = 20.0f;
                            Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
                            Hu3DModelAttrChange(obj->model[i + 39], 4, 0);
                            Hu3DModelPosSet(obj->model[i + 39], thwompPull_WinX[i], thwompPull_WinY[i],
                                            thwompPull_WinZ[i]);
                            Hu3DModelRotSet(obj->model[i + 39], 0.0f, 0.0f, 0.0f);
                            Hu3DMotionShiftSet(obj->model[i + 39], HmfModelData[obj->motion[i + 15]].motionNo, 8, 4, 1);
                        }
                    } else if (thwompPull_WinJumpTimer > 0 && thwompPull_WinJumpTimer < 100) {
                        for (i = 0; i < thwompPull_WinSide * 2 + 1; i++) {
                            if (thwompPull_WinJumpTimer < 5) {
                                shiftX = thwompPull_WinJumpShiftX;
                                shiftZ = thwompPull_WinJumpShiftZ;

                                thwompPull_PlayerY[thwompPull_WinSide + i] += shiftX.v[thwompPull_WinSide + i] / 4.0;
                                thwompPull_PlayerZ[thwompPull_WinSide + i] += shiftZ.v[thwompPull_WinSide + i] / 4.0;
                                if (thwompPull_WinSide == SIDE_TEAM && i == 0) {
                                    thwompPull_PlayerZ[thwompPull_WinSide + i] = shiftZ.v[thwompPull_WinSide + i];
                                }
                            }
                            thwompPull_WinX[i] += thwompPull_WinVelX[i];
                            thwompPull_WinY[i] += thwompPull_WinVelY[i];
                            thwompPull_WinZ[i] += thwompPull_WinVelZ[i];
                            thwompPull_WinVelY[i] -= 4.0f;
                            Hu3DModelPosSet(obj->model[i + 39], thwompPull_WinX[i], thwompPull_WinY[i],
                                            thwompPull_WinZ[i]);
                            Hu3DModelPosSet(obj->model[i + 42], thwompPull_WinX[i],
                                            (thwompPull_WinJumpTimer == 1) ? 30.0f : 0.0f, thwompPull_WinZ[i]);
                            if (thwompPull_WinJumpTimer == 2) {
                                Hu3DModelTaskModeSet(obj->model[i + 42], 0x400);
                            }
                            if (thwompPull_WinJumpTimer == 1) {
                                Hu3DMotionShiftSet(obj->model[i + 39], HmfModelData[obj->motion[i + 12]].motionNo, 14, 4, 0);
                            }
                        }
                        if (thwompPull_WinY[0] <= 0.0f) {
                            thwompPull_WinJumpTimer = 100;
                            thwompPull_WinY[0] = 0.0f;
                            thwompPull_WinY[1] = 0.0f;
                            thwompPull_WinY[2] = 0.0f;
                            for (i = 0; i < thwompPull_WinSide * 2 + 1; i++) {
                                Hu3DMotionShiftSet(obj->model[i + 39], HmfModelData[obj->motion[i + 15]].motionNo, 10, 4, 0);
                                Hu3DModelPosSet(obj->model[i + 39], thwompPull_WinX[i], 0.0f, thwompPull_WinZ[i]);
                                Hu3DModelPosSet(obj->model[i + 42], thwompPull_WinX[i], 0.0f, thwompPull_WinZ[i]);
                            }
                        }
                    } else if (thwompPull_WinJumpTimer == 102) {
                        for (i = 0; i < thwompPull_WinSide * 2 + 1; i++) {
                            Hu3DMotionShiftSet(obj->model[i + 39], HmfModelData[obj->motion[i]].motionNo, 0, 30, 2);
                        }
                    }
                    thwompPull_WinJumpTimer += (thwompPull_WinJumpTimer != 99);
                }
            }
            if (mgWinMesF != 0) {
                chrFaceTbl = thwompPull_ChrIndexTbl;

                if (thwompPull_WinSide == SIDE_SOLO) {
                    HuCharTexAnimStart(thwompPull_SideObjs[0]->model[39], 1, chrFaceTbl.v[thwompPull_Players[0]->chr],
                                       thwompPull_Players[0]->mouthAnim);
                    Hu3DMotionCopy(thwompPull_SideObjs[0]->model[39], thwompPull_SideObjs[0]->motion[9]);
                    Hu3DMotionAttrChange(thwompPull_SideObjs[0]->model[39], 3, 0);
                    CharVoicePlay(thwompPull_Players[0]->winVoice);
                } else if (thwompPull_WinSide == SIDE_TEAM) {
                    for (k = 0; k < 3; k++) {
                        HuCharTexAnimStart(thwompPull_TeamObj->model[k + 39], 1,
                                           chrFaceTbl.v[thwompPull_Players[k + 1]->chr], thwompPull_Players[k + 1]->mouthAnim);
                        Hu3DMotionCopy(thwompPull_TeamObj->model[k + 39], thwompPull_TeamObj->motion[k + 9]);
                        Hu3DMotionAttrChange(thwompPull_TeamObj->model[k + 39], 3, 0);
                        CharVoicePlayPanPlayer(thwompPull_Players[k + 1]->winVoice, -1, thwompPull_Players[k + 1]->playerNo);
                    }
                }
            }
            if (thwompPull_State == THWOMP_WIN && MgFlowStateGet() == 4) {
                thwompPull_State = THWOMP_WIN_POSE;
            }
            if (MgFlowStateGet() == 5) {
                thwompPull_State = THWOMP_EXIT;
                thwompPull_StateTimer = 0;
            }
            break;
        case THWOMP_DRAW:
            if (thwompPull_StateTimer == 1) {
                thwompPull_Result.resultType = 4;
                thwompPull_Result.finishDelay = 75;
                thwompPull_Result.closeDelay = 144;
            }
            if (MgFlowStateGet() == 4) {
                thwompPull_State = THWOMP_DRAW_END;
                thwompPull_StateTimer = 0;
            }
            break;
        case THWOMP_DRAW_END:
            if (MgFlowStateGet() == 5) {
                thwompPull_State = THWOMP_EXIT;
                thwompPull_StateTimer = 0;
            }
            break;
        case THWOMP_EXIT:
            if (thwompPull_StateTimer == 1) {
                WipeCreateOut(0, 20);
            } else if (thwompPull_StateTimer >= 32) {
                thwompPull_ExitF = 1;
            }
            break;
    }
    if (_CheckFlag(0xF) && omSysExitReq == 0 && thwompPull_QuitTimer == 0 && thwompPull_State == 2U) {
        for (j = 0; j < 2; j++) {
            if (thwompPull_Players[j]->cpuLevel == -1 && (HuPadBtnDown[thwompPull_Players[j]->pad] & 0x10)) {
                thwompPull_QuitTimer = 1;
            }
        }
    }
    if (thwompPull_ExitF == 0 && omSysExitReq == 0 && thwompPull_QuitTimer == 0) {
        return;
    }
    if (omSysExitReq != 0 && thwompPull_QuitTimer == 0) {
        thwompPull_QuitTimer = 1;
    }
    if (thwompPull_QuitTimer != 0) {
        if (thwompPull_QuitTimer == 1) {
            WipeCreateOut(0, 20);
            HuAudSeqFadeOut(20);
            HuAudFXFadeOutAll(20);
        }
        thwompPull_QuitTimer++;
        if (thwompPull_QuitTimer < 25) {
            return;
        }
    }
    HuAudSeqFadeOut(30);
    Hu3DMotionBakeKill(thwompPull_RopeAnim);
    Hu3DMotionBakeKill(thwompPull_SnowmanAnims[0]);
    Hu3DMotionBakeKill(thwompPull_SnowmanAnims[1]);
    omOvlReturnEx(1);
}

// Load the sprites used to draw the screen.
void thwompPull_SprCreate(omObjData *obj) {
    ThwompFileList files = thwompPull_SprFiles;
    s16 i;

    for (i = 0; i < 10; i++) {
        thwompPull_SprData[i] = espFileLoad(files.file[i]);
        thwompPull_Sprites[i] = InitEspriteSlot(thwompPull_SprData[i], 0, 0);
        espDispOff(thwompPull_Sprites[i]);
    }
    obj->func = thwompPull_ViewUpdate;
}

const ThwompFileList thwompPull_SprFiles = {
    {
        0x29001F, 0x290020, 0x210008, 0x210009, 0x21000A, 0x21000B, 0x21000C, 0x21000D, 0x21000E,
        0x21000F,
    },
};

// Move the two cameras and split screen views: intro, start, play and the winner's close-up.
void thwompPull_ViewUpdate(void) {
    s16 x0[2];
    s16 y0[2];
    s16 x1[2];
    s16 y1[2];
    f32 sciL[2];
    f32 sciR[2];
    f32 scale[2];
    f32 vpX[2];
    f32 vpY[2];
    f32 p;
    f32 inv;
    f32 t;
    f32 u;
    f32 k;
    f32 m;
    s32 d;
    s32 other;
    s32 i;
    s32 n;
    u8 c;
    u8 *q;
    omObjData *obj;

    x0[0] = 0;
    x0[1] = 160;
    y0[0] = 0;
    y0[1] = 0;
    x1[0] = 160;
    x1[1] = 320;
    y1[0] = 240;
    y1[1] = 240;
    if (thwompPull_IntroTimer == 100) {
        CenterM[0].x = CenterM[1].x = 0.0f;
        CenterM[0].y = CenterM[1].y = 115.0f;
        CenterM[0].z = CenterM[1].z = -500.0f;
        CRotM[0].x = CRotM[1].x = -16.0f;
        CRotM[0].y = CRotM[1].y = 0.0f;
        CRotM[0].z = CRotM[1].z = 0.0f;
        CZoomM[0] = CZoomM[1] = 1260.0f;
        Hu3DCamSetPerspective(0, 65.0f, 500.0f, 3000.0f);
        Hu3DCamSetPerspective(1, 65.0f, 500.0f, 3000.0f);
    }
    // Reading thwompPull_WinSide as an offset from thwompPull_ShakeFrames keeps gcc from reusing
    // this load below.
    if (thwompPull_ZoomRate > 0.0f && ((s8 *)&thwompPull_ShakeFrames)[2] < 2) {
        p = thwompPull_ZoomRate;
        inv = 1.0f - p;
        sciL[0] = 0.0f;
        sciL[1] = 180.0f;
        sciR[0] = 140.0f;
        sciR[1] = 320.0f;
        scale[0] = 1.0f;
        scale[1] = 1.0f;
        vpX[0] = 320.0f;
        vpX[1] = 960.0f;
        vpY[0] = 480.0f;
        vpY[1] = 480.0f;
        CenterM[thwompPull_WinSide].y = inv * 115.0f - p * 80.0f;
        CRotM[thwompPull_WinSide].x = inv * -16.0f - p * 6.0f;
        CZoomM[thwompPull_WinSide] =
            inv * 1260.0f + (thwompPull_WinSide * 150 + 1600) * p;
        scale[thwompPull_WinSide] = p + 1.0f;
        sciL[thwompPull_WinSide] = inv * sciL[thwompPull_WinSide] + p * 0.0f;
        sciR[thwompPull_WinSide] = inv * sciR[thwompPull_WinSide] + p * 320.0f;
        vpX[thwompPull_WinSide] = inv * vpX[thwompPull_WinSide] + p * 640.0f;
        vpY[thwompPull_WinSide] =
            inv * vpY[thwompPull_WinSide] + p * (thwompPull_WinSide != SIDE_SOLO ? 780.0 : 720.0);
        x0[thwompPull_WinSide] = x0[thwompPull_WinSide] * inv + p * 0.0f;
        x1[thwompPull_WinSide] = x1[thwompPull_WinSide] * inv + p * 320.0f;
        y0[thwompPull_WinSide] =
            y0[thwompPull_WinSide] * inv + p * (thwompPull_WinSide != SIDE_SOLO ? -30.0f : -60.0f);
        y1[thwompPull_WinSide] =
            y1[thwompPull_WinSide] * inv + p * (thwompPull_WinSide != SIDE_SOLO ? 450.0f : 420.0f);
        if (thwompPull_WinSide == SIDE_SOLO) {
            sciL[1] = inv * sciL[1] + p * 318.0f;
            sciR[1] = inv * sciR[1] + p * 320.0f;
            vpX[1] += p * 712.0f;
            d = p * 178.0f;
            x0[1] += d;
            x1[1] += d;
        } else {
            sciL[0] = inv * sciL[0] + p * 0.0f;
            sciR[0] = inv * sciR[0] + 2.0f * p;
            vpX[0] -= p * 712.0f;
            d = p * 178.0f;
            x0[0] -= d;
            x1[0] -= d;
        }
        ScissorSet(0, sciL[0], 0.0f, sciR[0], 240.0f);
        ScissorSet(1, sciL[1], 0.0f, sciR[1], 240.0f);
        ViewportSet(0, scale[0] * 640.0f, scale[0] * 480.0f, 511.0f, vpX[0], vpY[0], 511.0f);
        ViewportSet(1, scale[1] * 640.0f, scale[1] * 480.0f, 511.0f, vpX[1], vpY[1], 511.0f);
        thwompPull_ViewDraw(x0, y0, x1, y1);
        if (thwompPull_ZoomRate == 1.0f) {
            obj = thwompPull_SideObjs[1 - thwompPull_WinSide];
            other = 1 - thwompPull_WinSide;
            Hu3DModelAttrChange(obj->model[7], 4, 4);
            for (i = 0; i < other * 2 + 1; i++) {
                Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
            }
            for (i = 0; i < 3; i++) {
                Hu3DModelAttrChange(obj->model[i + 4], 4, 4);
            }
            for (i = 0; i < 4; i++) {
                Hu3DModelAttrChange(obj->model[i + 12], 4, 4);
                Hu3DModelAttrChange(obj->model[i + 18], 4, 4);
            }
        }
    } else if (thwompPull_IntroTimer < 100) {
        if (thwompPull_IntroTimer < 80) {
            t = thwompPull_IntroTimer / 80.0;
        } else {
            t = 1.0f;
        }
        u = 1.0f - t;
        CenterM[0].x = CenterM[1].x = t * 435.0f - u * 60.0f;
        CenterM[0].y = CenterM[1].y = 140.0f;
        CenterM[0].z = CenterM[1].z = -660.0f;
        CRotM[0].x = CRotM[1].x = -8.0f;
        CRotM[0].y = CRotM[1].y = -225.0f;
        CRotM[0].z = CRotM[1].z = 0.0f;
        CZoomM[0] = CZoomM[1] = 100.0f;
        CenterM[1].x = -CenterM[0].x;
        CRotM[1].y = -CRotM[0].y;
        Hu3DCamSetPerspective(0, 65.0f, 50.0f, 4000.0f);
        Hu3DCamSetPerspective(1, 65.0f, 50.0f, 4000.0f);
        y0[0] += thwompPull_ShakeY[0];
        y1[0] += thwompPull_ShakeY[0];
        y0[1] += thwompPull_ShakeY[1];
        y1[1] += thwompPull_ShakeY[1];
        thwompPull_ViewDraw(x0, y0, x1, y1);
        ViewportSet(0, 640.0f, 480.0f, 511.0f, 320.0f, thwompPull_ShakeY[0] * 4.0f + 480.0f, 511.0f);
        ViewportSet(1, 640.0f, 480.0f, 511.0f, 960.0f, thwompPull_ShakeY[1] * 4.0f + 480.0f, 511.0f);
    } else {
        if (thwompPull_IntroTimer < 150) {
            if (thwompPull_IntroTimer >= 100) {
                if (thwompPull_IntroTimer < 115) {
                    k = (thwompPull_IntroTimer - 100) / 15.0;
                } else {
                    k = 1.0f;
                }
            } else {
                k = 0.0f;
            }
            k = ((1.0f - k) * (1.0f - k) * (1.0f - k) * 0.75 + (1.0f - k) * 0.25) * 0.5 + 1.0;
            ViewportSet(0, k * 640.0f, k * 480.0f, 511.0f, 320.0f, 480.0f, 511.0f);
            ViewportSet(1, k * 640.0f, k * 480.0f, 511.0f, 960.0f, 480.0f, 511.0f);
            x0[0] = (x0[0] - 80) * k + 80.0f;
            y0[0] = (y0[0] - 120) * k + 120.0f;
            x1[0] = (x1[0] - 80) * k + 80.0f;
            y1[0] = (y1[0] - 120) * k + 120.0f;
            x0[1] = (x0[1] - 240) * k + 240.0f;
            y0[1] = (y0[1] - 120) * k + 120.0f;
            x1[1] = (x1[1] - 240) * k + 240.0f;
            y1[1] = (y1[1] - 120) * k + 120.0f;
            Hu3DCamSetPerspective(0, 65.0f, 500.0f, 3000.0f);
            Hu3DCamSetPerspective(1, 65.0f, 500.0f, 3000.0f);
        } else {
            if (thwompPull_IntroTimer >= 90) {
                if (thwompPull_IntroTimer < 120) {
                    m = 2.5 - (thwompPull_IntroTimer - 90) / 30.0 * 1.5;
                } else {
                    m = 1.0f;
                }
            } else {
                m = 2.5f;
            }
            ViewportSet(0, m * 640.0f, m * 480.0f, 511.0f, 320.0f, thwompPull_ShakeY[0] * 4.0f + 480.0f, 511.0f);
            ViewportSet(1, m * 640.0f, m * 480.0f, 511.0f, 960.0f, thwompPull_ShakeY[1] * 4.0f + 480.0f, 511.0f);
            x0[0] = (x0[0] - 80) * m + 80.0f;
            y0[0] = (y0[0] - 120) * m + 120.0f;
            x1[0] = (x1[0] - 80) * m + 80.0f;
            y1[0] = (y1[0] - 120) * m + 120.0f;
            x0[1] = (x0[1] - 240) * m + 240.0f;
            y0[1] = (y0[1] - 120) * m + 120.0f;
            x1[1] = (x1[1] - 240) * m + 240.0f;
            y1[1] = (y1[1] - 120) * m + 120.0f;
            y0[0] += thwompPull_ShakeY[0];
            y1[0] += thwompPull_ShakeY[0];
            y0[1] += thwompPull_ShakeY[1];
            y1[1] += thwompPull_ShakeY[1];
        }
        thwompPull_ViewDraw(x0, y0, x1, y1);
    }
    if (!omPauseChk()) {
        n = thwompPull_ShakeFrames[0];
        thwompPull_ShakeY[0] = ((n & 1) ? -n : n) * 0.5;
        q = &thwompPull_ShakeFrames[0];
        c = *q;
        if (c != 0) {
            c--;
        }
        *q = c;
        n = thwompPull_ShakeFramesTeam;
        thwompPull_ShakeY[1] = ((n & 1) ? -n : n) * 0.5;
        q = &thwompPull_ShakeFramesTeam;
        c = *q;
        if (c != 0) {
            c--;
        }
        *q = c;
    }
}

typedef struct ThwompSprSlot {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s16 unk04;
    /* 0x06 */ char unk06[0x1E];
} ThwompSprSlot; // sizeof 0x24
extern ThwompSprSlot *espData;
extern Gfx thwompPull_SprSetupDl[];
extern Gfx *gMainGfxPos;

typedef struct ThwompWipeView {
    /* 0x00 */ s32 left[2];
    /* 0x08 */ s32 right[2];
    /* 0x10 */ f32 scaleX[2];
    /* 0x18 */ f32 posX[2];
    /* 0x20 */ f32 scaleY[2];
    /* 0x28 */ f32 posY[2];
    /* 0x30 */ s32 dsdx[2];
    /* 0x38 */ s32 dtdy[2];
} ThwompWipeView;

// Draw each half's picture stretched to the current view rectangle.
void thwompPull_ViewDraw(s16 *x0, s16 *y0, s16 *x1, s16 *y1) {
    ThwompWipeView view;
    HuSprite *spr;
    HuSprite_Unk84_Unk00_Struct *tex;
    s32 row;
    s32 col;
    s32 i;

    for (i = 0; i < 2; i++) {
        view.scaleX[i] = (x1[i] - x0[i]) / 160.0;
        view.posX[i] = x0[i];
        view.dsdx[i] = 1.0 / view.scaleX[i] * 1024.0;
        view.scaleY[i] = (y1[i] - y0[i]) / 240.0;
        view.posY[i] = y0[i];
        view.dtdy[i] = 1.0 / view.scaleY[i] * 1024.0;
        view.left[i] = i != 0 ? 180 : 0;
        view.right[i] = i != 0 ? 320 : 140;
    }
    if (thwompPull_ZoomRate > 0.0f && thwompPull_WinSide < 2) {
        f32 rate = thwompPull_ZoomRate;
        f32 inv = 1.0f - rate;

        i = thwompPull_WinSide;
        view.left[i] = view.left[i] * inv + rate * 0.0f;
        view.right[i] = view.right[i] * inv + rate * 320.0f;
        if (i == 0) {
            view.left[1] = view.left[1] * inv + rate * 318.0f;
            view.right[1] = view.right[1] * inv + rate * 320.0f;
        } else {
            view.left[0] = view.left[0] * inv + rate * 0.0f;
            view.right[0] = view.right[0] * inv + rate * 2.0f;
        }
    }
    gSPDisplayList(gMainGfxPos++, thwompPull_SprSetupDl);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    spr = HuSprGet(espData[thwompPull_Sprites[0]].unk04, 0);
    tex = &spr->res->images[spr->imageNo];
    gDPLoadTLUT_pal256(gMainGfxPos++, spr->res->palette);
    for (row = 0; row < 3; row++) {
        f32 top = row * 40;
        f32 bottom = top + 40.0f + (row == 2 ? -0.75 : 1.0);

        for (col = 0; col < 4; col++) {
            f32 left = col * 40;
            f32 right = left + 40.0f + (col < 3 ? 1.0f : 0.0f);

            gDPLoadTextureTile(gMainGfxPos++, tex->pixels, G_IM_FMT_CI, G_IM_SIZ_8b, 160, 0, (s32)left, (s32)top, (s32)right, (s32)bottom, 0, 0, 0, 0, 0, 0, 0);
            for (i = 0; i < 2; i++) {
                s32 xl;
                s32 yl;
                s32 xh;
                s32 yh;

                if (thwompPull_ZoomRate == 1.0f && i != thwompPull_WinSide) {
                    continue;
                }
                xl = (left * view.scaleX[i] + view.posX[i]) * 4.0f;
                yl = ((top - 1.0f) * view.scaleY[i] + view.posY[i]) * 4.0f;
                xh = (right * view.scaleX[i] + view.posX[i]) * 4.0f;
                yh = ((bottom - 1.0f) * view.scaleY[i] + view.posY[i]) * 4.0f;
                if (xl > 1280 || yl > 960) {
                    continue;
                }
                if (xh < 0 || yh < 0) {
                    continue;
                }
                gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, view.left[i], 0, view.right[i], 240);
                gSPScisTextureRectangle(gMainGfxPos++, xl, yl, xh, yh, 0, left * 32.0f, top * 32.0f, view.dsdx[i], view.dtdy[i]);
            }
        }
    }
}

// Draw callback: the middle bar with a head icon for how far each side has come.
void thwompPull_ProgressDraw(Gfx **unusedGfx, s32 unused1, s32 unused2) {
    HuSprite *spr;
    HuSprite_Unk84_Unk00_Struct *tex;
    s32 offset = 0;
    s32 i;
    s32 j;
    f32 y;
    f32 bottom;

    thwompPull_ProgressDrawSkipF = (thwompPull_ProgressDrawSkipF == 0);
    if (thwompPull_ProgressDrawSkipF != 0) {
        return;
    }
    if (thwompPull_ZoomRate > 0.0f) {
        f32 shift = thwompPull_ZoomRate * 178.0f;

        offset = thwompPull_WinSide != SIDE_SOLO ? -shift * 4.0f : shift * 4.0f;
    }
    gSPDisplayList(gMainGfxPos++, thwompPull_SprSetupDl);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    spr = HuSprGet(espData[thwompPull_Sprites[1]].unk04, 0);
    tex = &spr->res->images[spr->imageNo];
    gDPLoadTLUT_pal16(gMainGfxPos++, 0, spr->res->palette);
    gDPSetRenderMode(gMainGfxPos++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
    gDPSetAlphaCompare(gMainGfxPos++, G_AC_NONE);
    gDPSetBlendColor(gMainGfxPos++, 0, 0, 0, 0);
    for (i = 0; i < 4; i++) {
        f32 clip;

        gDPLoadTextureTile_4b(gMainGfxPos++, tex->pixels, G_IM_FMT_CI, 40, 0, 0, i * 60, 40, i * 60 + 60, 0, 0, 0, 0, 0, 0, 0);
        y = i * 60;
        bottom = i * 60 + 61;
        bottom = bottom > 240.0f ? 240.0f : bottom;
        gDPLoadTLUT_pal16(gMainGfxPos++, 0, spr->res->palette);
        gSPScisTextureRectangle(gMainGfxPos++, offset + 140 * 4, (s32)(y * 4.0f), offset + 180 * 4, (s32)(bottom * 4.0f), 0, 0, i * 60 * 32, 1 << 10, 1 << 10);
    }
    gDPSetCombineMode(gMainGfxPos++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode(gMainGfxPos++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
    gDPSetBlendColor(gMainGfxPos++, 0, 0, 0, 0xE0);
    for (j = 0; j < 4; j++) {
        s32 order[4] = { 3, 1, 2, 0 };
        s32 index = order[j];
        f32 x;
        f32 right;
        f32 step;

        spr = HuSprGet(espData[thwompPull_Sprites[thwompPull_Players[index]->chr + 2]].unk04, 0);
        tex = &spr->res->images[spr->imageNo];
        if (thwompPull_Players[index]->chr == 7) {
            gDPLoadTLUT_pal256(gMainGfxPos++, spr->res->palette);
        } else {
            gDPLoadTLUT_pal16(gMainGfxPos++, 0, spr->res->palette);
        }
        if (thwompPull_Players[index]->chr == 7) {
            gDPLoadTextureTile(gMainGfxPos++, tex->pixels, G_IM_FMT_CI, G_IM_SIZ_8b, 18, 18, 0, 0, 18, 18, 0, 0, 0, 0, 0, 0, 0);
        } else {
            gDPLoadTextureTile_4b(gMainGfxPos++, tex->pixels, G_IM_FMT_CI, 18, 18, 0, 0, 18, 18, 0, 0, 0, 0, 0, 0, 0);
        }
        if (index > 0) {
            x = (3 - index) * 7 + 151;
        } else {
            x = 136.0f;
        }
        y = *(index != 0 ? &thwompPull_Progress[1] : &thwompPull_Progress[0]) * 165.0f + 35.0f;
        switch (index) {
            case 0:
                y = (s32)y;
                break;
            case 2:
                y = (s32)y - 3;
                break;
            case 1:
            case 3:
                y = (s32)y + 6;
                break;
        }
        right = x + 18.0f;
        bottom = y + 18.0f;
        step = 1024.0f;
        gSPScisTextureRectangle(gMainGfxPos++, (s32)(x * 4.0f + offset), (s32)(y * 4.0f), (s32)(right * 4.0f + offset), (s32)(bottom * 4.0f - 3.0f), 0, 0, 0, (s32)step, (s32)step);
    }
    gDPPipeSync(gMainGfxPos++);
    gDPSetBlendColor(gMainGfxPos++, 0xFF, 0xFF, 0xFF, 0);
    gDPPipeSync(gMainGfxPos++);
}

// Build the lane of the single player, then start updating both lanes.
void thwompPull_SoloSideInit(omObjData *obj) {
    thwompPull_SideCreate(obj, 0);
    obj->func = thwompPull_SideUpdate;
}

// Build the lane of the team.
void thwompPull_TeamSideInit(omObjData *obj) {
    thwompPull_SideCreate(obj, 1);
    obj->func = NULL;
}

// Create the players, Thwomps, ropes, road and snowman of one lane.
void thwompPull_SideCreate(omObjData *obj, s32 sideNo) {
    s8 side = sideNo;
    s32 modelDirs[8] = { 2, 3, 7, 4, 5, 6, 8, 9 };
    s32 bodyFiles[8] = { 0xA2, 0xA2, 0xA2, 0xA2, 0xA2, 0xA2, 0xA2, 3 };
    s32 jumpFiles[8] = { 0xA1, 0xA1, 0xA1, 0xA1, 0xA1, 0xA1, 0xA1, 1 };
    ThwompS8 motTbl = thwompPull_ChrIndexTbl;
    s32 animTbl[2][8] = {
        { 0xA4, 0xA4, 0xA4, 0xA4, 0xA4, 0xA4, 0xA4, 0x1B },
        { 0xA5, 0xA5, 0xA5, 0xA5, 0xA5, 0xA5, 0xA5, 0x1C },
    };
    s32 attr;
    u16 i;
    u16 chr;

    attr = 0x8B9;
    for (i = 0; i < ((side != 0) ? 3 : 1); i++) {
        chr = thwompPull_Players[side + i]->chr;
        obj->model[i + 1] = ModelRead3((modelDirs[chr] << 16) | bodyFiles[chr], attr);
        Hu3DModelCameraSet(obj->model[i + 1], (side != 0) ? 2 : 1);
        obj->model[i + 39] = ModelRead3((modelDirs[chr] << 16) | jumpFiles[chr], 0x8AD);
        Hu3DModelCameraSet(obj->model[i + 39], (side != 0) ? 2 : 1);
        thwompPull_Players[side + i]->eyeAnim = HuCharTexAnimLoad(obj->model[i + 39], 1, motTbl.v[chr], (modelDirs[chr] << 16) | animTbl[0][chr]);
        thwompPull_Players[side + i]->mouthAnim = ((s16(*)(s32))HuSprAnimDataLoad)((modelDirs[chr] << 16) | animTbl[1][chr]);
        HmfAnimHide(HmfModelData[obj->model[i + 39]].hmf);
        Hu3DModelDynamicFree(obj->model[i + 39]);
        thwompPull_Players[side + i]->winVoice = (rand8() & 1) ? 0x2F : 0x30;
        MotionRead(obj, i, HuCharDataIdGet(chr, 0));
        MotionRead(obj, i + 3, HuCharDataIdGet(chr, 0x84));
        MotionRead(obj, i + 6, HuCharDataIdGet(chr, 0x21));
        MotionRead(obj, i + 12, HuCharDataIdGet(chr, 4));
        MotionRead(obj, i + 15, HuCharDataIdGet(chr, 0x1F));
        MotionRead(obj, i + 9, HuCharDataIdGet(chr, thwompPull_Players[side + i]->winVoice));
        thwompPull_Players[side + i]->winVoice |= modelDirs[chr] << 16;
        thwompPull_PlayerX[side + i] = (side != 0) ? (1 - i) * 125 : 0.0f;
        thwompPull_PlayerY[side + i] = 25.0f;
        thwompPull_PlayerZ[side + i] = (side != 0) ? -((i % 2) * 20) : 0.0f;
        Hu3DModelPosSet(obj->model[i + 1], thwompPull_PlayerX[side + i], thwompPull_PlayerY[side + i], thwompPull_PlayerZ[side + i]);
        Hu3DModelRotSet(obj->model[i + 1], 0.0f, 180.0f, 0.0f);
        Hu3DMotionCopy(obj->model[i + 1], obj->motion[i + 3]);
        Hu3DMotionAttrChange(obj->model[i + 1], 3, 1);
        Hu3DMotionCopy(obj->model[i + 39], obj->motion[i + 3]);
        Hu3DModelObjAllAttrChange(obj->model[1], 0x600, 0x400);
    }
    attr = 0x8B9;
    obj->model[7] = ModelRead3((side == 0) ? 0x290009 : 0x29000A, attr);
    Hu3DModelCameraSet(obj->model[7], (side != 0) ? 2 : 1);
    Hu3DModelPosSet(obj->model[7], 0.0f, 0.0f, (side != 0) ? -25.0f : 35.0f);
    Hu3DModelRotSet(obj->model[7], 0.0f, 180.0f, 0.0f);
    attr = 0xAB9;
    for (i = 0; i < 3; i++) {
        obj->model[i + 8] = ModelRead3(0x290007, attr);
        Hu3DModelCameraSet(obj->model[i + 8], (side != 0) ? 2 : 1);
        Hu3DMotionAttrChange(obj->model[i + 8], 3, 1);
        Hu3DMotionClear(obj->model[i + 8]);
    }
    if (side == 0) {
        MotionRead(obj, 20, 0x290008);
        Hu3DMotionCopy(obj->model[8], obj->motion[20]);
        thwompPull_RopeAnim = Hu3DMotionBake(obj->model[8], 1);
        Hu3DModelKill(obj->motion[20]);
    }
    for (i = 0; i < 3; i++) {
        Hu3DMotionCopy(obj->model[i + 8], thwompPull_SideObjs[0]->motion[20]);
    }
    attr = 0x8B9;
    for (i = 0; i < 3; i++) {
        if (side == 0 && i == 0) {
            obj->model[4] = ModelRead3(0x290012, attr);
        } else {
            obj->model[i + 4] = Hu3DModelLink(thwompPull_SideObjs[0]->model[4]);
        }
        Hu3DModelPosSet(obj->model[i + 4], (1 - i) * (side * 60 + 200), 0.0f, -300.0f);
        Hu3DModelRotSet(obj->model[i + 4], 0.0f, 180.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[i + 4], side * 0.5 + 1.0, side * 0.5 + 1.0, side * 0.5 + 1.0);
        Hu3DModelCameraSet(obj->model[i + 4], (side != 0) ? 2 : 1);
        Hu3DModelObjAllAttrChange(obj->model[i + 4], 0x600, 0);
    }
    attr = 0xABD;
    for (i = 0; i < 3; i++) {
        s32 files[2][3] = { { 0x13, 0x14, 0x15 }, { 0x16, 0x17, 0x18 } };

        obj->model[i + 46] = ModelRead3(files[side][i] | 0x290000, attr);
        Hu3DModelPosSet(obj->model[i + 46], (1 - i) * (side * 60 + 200), 0.0f, -300.0f);
        Hu3DModelRotSet(obj->model[i + 46], -16.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[i + 46], side * 0.5 + 1.0, side * 0.5 + 1.0, side * 0.5 + 1.0);
        Hu3DModelCameraSet(obj->model[i + 46], (side != 0) ? 2 : 1);
        Hu3DModelObjAllAttrChange(obj->model[i + 46], 0x600, 0);
        Hu3DModelObjAllAttrChange(obj->model[i + 46], 0x70000000, 0x70000000);
        Hu3DModelLightCreate(obj->model[i + 46], 1);
        Hu3DModelLightColorSet(obj->model[i + 46], 0xFF, 0xFF, 0xFF);
        Hu3DModelLightDirSet(obj->model[i + 46], 0.0f, 0.0f, 127.0f);
    }
    attr = 0x8BD;
    for (i = 0; i < 3; i++) {
        if (side == 0) {
            obj->model[i + 30] = ModelRead3((i == 0) ? 0x29000B : (i == 1) ? 0x29000C
                                                                                   : 0x29000D,
                                                    attr);
        } else {
            obj->model[i + 30] = Hu3DModelLink(thwompPull_SideObjs[0]->model[i + 30]);
        }
        Hu3DModelPosSet(obj->model[i + 30], (1 - i) * 175 + 50 - (i == 2) * ((side == 0) ? 10 : 60), 300.0f, -300.0f);
        Hu3DModelScaleSet(obj->model[i + 30], 1.6820346f, 1.6820346f, 1.6820346f);
        Hu3DModelObjAllAttrChange(obj->model[i + 30], 0x70000000, 0x70000000);
        Hu3DModelCameraSet(obj->model[i + 30], (side != 0) ? 2 : 1);
    }
    if (side >= 0) {
        obj->model[33] = ModelRead3(0x29001C, 0x4DD);
    } else {
        obj->model[33] = Hu3DModelLink(thwompPull_SideObjs[0]->model[33]);
    }
    Hu3DModelCameraSet(obj->model[33], (side != 0) ? 2 : 1);
    Hu3DModelScaleSet(obj->model[33], 4.0f, 4.0f, 4.0f);
    Hu3DModelRotSet(obj->model[33], 0.0f, 45.0f, 0.0f);
    Hu3DMotionClear(obj->model[33]);
    if (side == 0) {
        MotionRead(obj, 18, 0x29001D);
        Hu3DMotionCopy(obj->model[33], obj->motion[18]);
        thwompPull_SnowmanAnims[0] = Hu3DMotionBake(obj->model[33], 2);
        Hu3DModelKill(obj->motion[18]);
        MotionRead(obj, 19, 0x29001E);
        Hu3DMotionCopy(obj->model[33], obj->motion[19]);
        thwompPull_SnowmanAnims[1] = Hu3DMotionBake(obj->model[33], 2);
        Hu3DModelKill(obj->motion[19]);
    }
    Hu3DMotionCopy(obj->model[33], thwompPull_SideObjs[0]->motion[18]);
    Hu3DMotionBakeSet(obj->model[33], thwompPull_SnowmanAnims[0], 0);
    obj->model[34] = ModelRead3(0x29001A, 0x8DD);
    Hu3DModelCameraSet(obj->model[34], (side != 0) ? 2 : 1);
    Hu3DModelScaleSet(obj->model[34], 1.0f, 1.0f, 1.0f);
    Hu3DMotionAttrChange(obj->model[34], 3, 1);
    Hu3DModelObjAllAttrChange(obj->model[34], 0x600, 0x400);
    obj->model[36] = ModelRead3(0x29001B, 0x8CD);
    Hu3DModelCameraSet(obj->model[36], (side != 0) ? 2 : 1);
    Hu3DModelScaleSet(obj->model[36], 2.5f, 2.5f, 2.5f);
    Hu3DModelObjAllAttrChange(obj->model[36], 0x600, 0x400);
    for (i = 0; i < 1; i++) {
        obj->model[35] = ModelRead3(0x29001A, 0x8CD);
        Hu3DModelColorChangeInit(obj->model[35]);
        Hu3DModelTPLvlSet(obj->model[35], 0xFF);
        Hu3DModelCameraSet(obj->model[i + 35], (side != 0) ? 2 : 1);
        Hu3DModelScaleSet(obj->model[i + 35], 0.25f, 0.25f, 0.25f);
        Hu3DMotionAttrChange(obj->model[i + 35], 3, 1);
        Hu3DModelObjAllAttrChange(obj->model[i + 35], 0x600, 0x400);
    }
    obj->model[38] = ModelRead3(9, 0x4CD);
    Hu3DModelScaleSet(obj->model[38], 3.5f, 3.5f, 3.0f);
    Hu3DModelCameraSet(obj->model[38], (side != 0) ? 2 : 1);
    Hu3DModelColorChangeInit(obj->model[38]);
    Hu3DModelTPLvlSet(obj->model[38], 0x80);
    for (i = 0; i < side * 2 + 1; i++) {
        if (i == 0) {
            obj->model[42] = ModelRead3(9, 0x4C9);
            Hu3DModelColorChangeInit(obj->model[42]);
            Hu3DModelTPLvlSet(obj->model[42], 0x80);
            Hu3DModelTaskModeSet(obj->model[42], 0x800);
        } else {
            obj->model[i + 42] = Hu3DModelLink(obj->model[42]);
        }
        Hu3DModelPosSet(obj->model[i + 42], thwompPull_PlayerX[side + i], 28.0f, thwompPull_PlayerZ[side + i]);
        Hu3DModelCameraSet(obj->model[i + 42], (side != 0) ? 2 : 1);
    }
    if (side == 0) {
        obj->model[22] = ModelRead3(0x290003, 0x4BD);
    } else {
        obj->model[22] = Hu3DModelLink(thwompPull_SideObjs[0]->model[22]);
    }
    Hu3DModelCameraSet(obj->model[22], (side != 0) ? 2 : 1);
    Hu3DModelLightCreate(obj->model[22], 1);
    Hu3DModelLightColorSet(obj->model[22], 0xFF, 0xFF, 0xFF);
    Hu3DModelLightDirSet(obj->model[22], 0.0f, 0.0f, 127.0f);
    for (i = 0; i < 4; i++) {
        if (side == 0 && i == 0) {
            obj->model[18] = ModelRead3(0x290004, 0x4BD);
        } else {
            obj->model[i + 18] = Hu3DModelLink(thwompPull_SideObjs[0]->model[18]);
        }
        Hu3DModelCameraSet(obj->model[i + 18], (side != 0) ? 2 : 1);
        Hu3DModelObjAllAttrChange(obj->model[i + 18], 0x600, 0);
        Hu3DModelLightCreate(obj->model[i + 18], 1);
        Hu3DModelLightColorSet(obj->model[i + 18], 0xFF, 0xFF, 0xFF);
        Hu3DModelLightDirSet(obj->model[i + 18], 0.0f, 0.0f, 127.0f);
    }
    if (side == 0) {
        obj->model[23] = ModelRead3(0x290005, 0x4DD);
    } else {
        obj->model[23] = Hu3DModelLink(thwompPull_SideObjs[0]->model[23]);
    }
    Hu3DModelCameraSet(obj->model[23], (side != 0) ? 2 : 1);
    Hu3DModelLightCreate(obj->model[23], 1);
    Hu3DModelLightColorSet(obj->model[23], 0xFF, 0xFF, 0xFF);
    Hu3DModelLightDirSet(obj->model[23], 0.0f, 0.0f, 127.0f);
    attr = 0x41D;
    for (i = 0; i < 2; i++) {
        obj->model[i + 24] = ModelRead3((side == 0) ? 0x29000E : 0x29000F, attr);
        Hu3DModelCameraSet(obj->model[i + 24], (side != 0) ? 2 : 1);
    }
    Hu3DModelAttrChange(obj->model[24], 4, 0);
    Hu3DModelPosSet(obj->model[24], 0.0f, 0.0f, -315.0f);
    obj->model[11] = ModelRead3((side == 0) ? 0x290010 : 0x290011, 0x4D9);
    Hu3DModelPosSet(obj->model[11], 0.0f, 10.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[11], 1.0f, 1.0f, 12.0f);
    Hu3DModelObjAllAttrChange(obj->model[11], 0x600, 0);
    Hu3DModelCameraSet(obj->model[11], (side != 0) ? 2 : 1);
    attr = 0x6CD;
    for (i = 0; i < 3; i++) {
        obj->model[i + 49] = ModelRead3(0x290019, attr);
        Hu3DModelCameraSet(obj->model[i + 49], (side != 0) ? 2 : 1);
        Hu3DModelScaleSet(obj->model[i + 49], side * 0.5 + 1.75, side * 0.5 + 1.75, side * 0.5 + 1.75);
    }
    if (side == 0) {
        obj->model[16] = ModelRead3(0x290000, 0x45D);
    } else {
        obj->model[16] = Hu3DModelLink(thwompPull_SideObjs[0]->model[16]);
    }
    Hu3DModelCameraSet(obj->model[16], (side != 0) ? 2 : 1);
    Hu3DModelObjAllAttrChange(obj->model[16], 0x600, 0);
    for (i = 0; i < 4; i++) {
        if (side == 0 && i == 0) {
            obj->model[12] = ModelRead3(0x290001, 0x41D);
        } else {
            obj->model[i + 12] = Hu3DModelLink(thwompPull_SideObjs[0]->model[12]);
        }
        Hu3DModelCameraSet(obj->model[i + 12], (side != 0) ? 2 : 1);
        Hu3DModelObjAllAttrChange(obj->model[i + 12], 0x600, 0);
        Hu3DModelObjAllAttrChange(obj->model[i + 12], 0x600, 0);
    }
    if (side == 0) {
        obj->model[17] = ModelRead3(0x290002, 0x45D);
    } else {
        obj->model[17] = Hu3DModelLink(thwompPull_SideObjs[0]->model[17]);
    }
    Hu3DModelCameraSet(obj->model[17], (side != 0) ? 2 : 1);
    Hu3DModelObjAllAttrChange(obj->model[17], 0x600, 0);
}

// Jump a model's animation to a frame.
void thwompPull_ModelTimeSet(s16 model, s16 frame) {
    HmfModel *m = &HmfModelData[model];
    f32 time = frame;

    Hu3DMotionTimeSet(model, time);
    ((ThwompPullUnk98 *)m->hmf->unk98)->unk08 = time;
}

#define TP_SE(side, base) HuAudFXPlay(((side) == 0) ? (base) : (base) + 1)
#define TP_DEC(x) ((x) -= ((x) != 0) ? 1 : 0)
#define TP_INC(x) ((x) += ((x) != 0) ? 1 : 0)
#define TP_CUR(side) thwompPull_ButtonOrder[side][thwompPull_OrderStep[side]]

// One frame of both lanes: button presses, movement, snowballs, Thwomps and road.
void thwompPull_SideUpdate(omObjData *unused) {
    s32 press[4][3];
    s32 buttons[3] = { 0x8000, 0x4000, 0x2000 };
    // By computer level: frames before a press and the random extra; the number that decides a
    // wrong press (rand8() % N == 1, and N is above 255, so 1 in 256 at every level); then the same
    // two delays after a wrong press.
    s16 cpuTbl[5][4] = {
        { 17, 15, 13, 14 },
        { 5, 3, 2, 1 },
        { 1006, 1012, 1030, 1024 },
        { 12, 12, 8, 2 },
        { 5, 5, 6, 1 },
    };
    u8 shown[3];
    omObjData *obj;
    ThwompHookMot *hook;
    s32 side;
    s32 k;
    s32 i;
    s32 hit;
    s32 zone;
    s32 t;
    s32 se;
    s32 w;
    s32 r;
    s32 j;
    f32 d;
    f32 f;
    f32 a;
    f32 b;
    f32 h;
    f32 q;
    f32 x;
    f32 y;
    f32 z;
    f32 len;
    f32 ax;
    f32 ay;
    f32 rem;
    f32 zz;
    f64 dx;
    f64 dy;
    f32 px;
    f32 py;
    f32 pz;
    f32 vx;
    f32 vy;
    f32 vz;

    // First frame: pick the button order and the computer players' delays.
    if (thwompPull_FrameCount == 0) {
        for (k = 0; k < 2; k++) {
            thwompPull_ButtonOrder[k][0] = rand8() % 3;
            thwompPull_ButtonOrder[k][1] = (thwompPull_ButtonOrder[k][0] + (rand8() & 1) + 1) % 3;
            thwompPull_ButtonOrder[k][2] = 3 - (thwompPull_ButtonOrder[k][0] + thwompPull_ButtonOrder[k][1]);
        }
        for (k = 0; k < 4; k++) {
            thwompPull_CpuTimer[k] = cpuTbl[0][thwompPull_Players[k]->cpuLevel] + rand8() % cpuTbl[1][thwompPull_Players[k]->cpuLevel];
        }
    }
    Hu3DBGColorF = (thwompPull_State < 2 || thwompPull_ZoomRate > 0.0f);
    // Lane 0 is the single player, lane 1 the team.
    for (side = 0; side < 2; side++) {
        obj = thwompPull_SideObjs[side];
        for (k = 0; k < 3; k++) {
            for (i = side; i < side * 3 + 1; i++) {
                press[i][k] = thwompPull_StunTimer[i] == 0 && thwompPull_State == THWOMP_PLAY &&
                              ((thwompPull_Players[i]->cpuLevel == -1)
                                   ? (HuPadBtnDown[thwompPull_Players[i]->pad] & buttons[k]) != 0
                                   : (thwompPull_CpuMissF[i] != 0 && k == TP_CUR(side) && thwompPull_PressF[side] == 1 &&
                                      thwompPull_PressTimer[side] == 18));
            }
            shown[k] = (HmfModelData[obj->model[TP_CUR(side) + 30]].attr & 4) != 0;
            Hu3DModelAttrChange(obj->model[k + 30], 4, 4);
        }
        thwompPull_PressTimer[side]++;
        if (thwompPull_PressF[side] == 1 && thwompPull_PressTimer[side] >= 20) {
            thwompPull_PressF[side] = 0;
            thwompPull_PressTimer[side] = 0;
        }
        if (thwompPull_PressF[side] == 0 &&
            thwompPull_MissTimer[side][0] + thwompPull_MissTimer[side][1] + thwompPull_MissTimer[side][2] == 0) {
            if (thwompPull_State == THWOMP_PLAY && thwompPull_StunTimer[(side == 0) ? 0 : TP_CUR(side) + 1] == 0) {
                if (shown[TP_CUR(side)] != 0) {
                    TP_SE(side, 0x33E);
                }
                Hu3DModelAttrChange(obj->model[TP_CUR(side) + 30], 4, 0);
            }
            i = side + TP_CUR(side) * side;
            if (thwompPull_Players[i]->cpuLevel == 3 && thwompPull_OrderStep[side] == 2 && thwompPull_CpuTimer[i] >= 3) {
                thwompPull_CpuTimer[i] = (rand8() & 1) + 1;
            }
            thwompPull_CpuTimer[i] -= (thwompPull_CpuTimer[i] > 0 && thwompPull_StunTimer[i] == 0 && thwompPull_State == THWOMP_PLAY);
            if ((thwompPull_Players[i]->cpuLevel == -1) ? (press[i][TP_CUR(side)] != 0) : (thwompPull_CpuTimer[i] <= 0)) {
                press[i][TP_CUR(side)] = 0;
                thwompPull_CpuTimer[i] = cpuTbl[0][thwompPull_Players[i]->cpuLevel] + rand8() % cpuTbl[1][thwompPull_Players[i]->cpuLevel];
                thwompPull_CpuMissF[i] = (rand8() % cpuTbl[2][thwompPull_Players[i]->cpuLevel]) == 1;
                thwompPull_PressF[side] = 1;
                thwompPull_PressTimer[side] = 0;
                thwompPull_StepTimer[side] = 1;
                thwompPull_CrackNo[side] = (thwompPull_CrackNo[side]++, thwompPull_CrackNo[side]) & 1;
                thwompPull_ReachTimer[i] = 20;
                TP_SE(side, 0x33A);
                thwompPull_OrderStep[side]++;
                thwompPull_OrderStep[side] %= 3;
                if (thwompPull_OrderStep[side] == 0) {
                    thwompPull_ButtonOrder[side][0] = rand8() % 3;
                    thwompPull_ButtonOrder[side][1] = (thwompPull_ButtonOrder[side][0] + (rand8() & 1) + 1) % 3;
                    thwompPull_ButtonOrder[side][2] = 3 - (thwompPull_ButtonOrder[side][0] + thwompPull_ButtonOrder[side][1]);
                }
            }
            if (thwompPull_PressF[side] == 0 && thwompPull_State == THWOMP_PLAY &&
                thwompPull_StunTimer[(side == 0) ? 0 : TP_CUR(side) + 1] == 0) {
                if (shown[TP_CUR(side)] != 0) {
                    TP_SE(side, 0x33E);
                }
                Hu3DModelAttrChange(obj->model[TP_CUR(side) + 30], 4, 0);
            }
        }
        for (i = side; i < side * 3 + 1; i++) {
            TP_DEC(thwompPull_ReachTimer[i]);
            if (thwompPull_ReachTimer[i] == 19) {
                Hu3DMotionShiftSet(obj->model[i + 1 - side], HmfModelData[obj->motion[i + 3 - side]].motionNo, 2, 1, 0);
            }
        }
        if (thwompPull_MissTimer[side][0] + thwompPull_MissTimer[side][1] + thwompPull_MissTimer[side][2] == 0) {
            for (k = 0; k < 3; k++) {
                for (i = side; i < side * 3 + 1; i++) {
                    if (press[i][k] != 0) {
                        thwompPull_MissTimer[side][(side != 0) ? i - 1 : k] = 15;
                        TP_SE(side, 0x338);
                        if (thwompPull_Players[i]->cpuLevel != -1) {
                            thwompPull_CpuMissF[i] = 0;
                            thwompPull_CpuTimer[i] = cpuTbl[3][thwompPull_Players[i]->cpuLevel] + rand8() % cpuTbl[4][thwompPull_Players[i]->cpuLevel];
                        }
                    }
                }
            }
        }
        // Choose when in each 90 frames the snowman throws. There are no throws near the start or
        // in a part of every 3000 units of road.
        d = -thwompPull_PullZ[side];
        if (d <= 1500.0f || ((s32)d - 1000) % 3000 < 500) {
            f32 g = thwompPull_PullZ[side];

            k = ((s32)-g - 1000) / 3000;
            k = (k != 0 && !(thwompPull_PullZ[1 - side] < g)) ? ((k == 1) ? 17 : 7) : 80;
            thwompPull_ThrowFrame[side] = (k + thwompPull_FrameCount + (u8)(rand8() % 10) - 5) % 90;
        }
        if (thwompPull_FrameCount % 90 == thwompPull_ThrowFrame[side] && thwompPull_BallState[side] == BALL_NONE &&
            thwompPull_State == THWOMP_PLAY && !(HmfModelData[obj->model[33]].attr & 4)) {
            d = -thwompPull_PullZ[side];
            if (d >= 1500.0f && ((s32)d - 1000) % 3000 >= 500 && ((s32)d - 1000) % 3000 <= 2900) {
                thwompPull_ThrowTimer[side] = 1;
                thwompPull_BallState[side] = BALL_HELD;
                Hu3DMotionCopy(obj->model[33], thwompPull_SideObjs[0]->motion[18]);
                Hu3DModelAttrChange(obj->model[35], 4, 0);
                Hu3DModelAttrChange(obj->model[35], 0x4000, 0);
                Hu3DModelTPLvlSet(obj->model[35], 0xFF);
            }
        }
        // The snowball: wind up, fly, then break against the Thwomps or the road. Players near the
        // place where it breaks are stunned.
        if (thwompPull_ThrowTimer[side] != 0) {
            if (thwompPull_ThrowTimer[side] < 16) {
                Hu3DMotionBakeSet(obj->model[33], thwompPull_SnowmanAnims[0], thwompPull_ThrowTimer[side] * 2 - 2);
            }
            if (thwompPull_ThrowTimer[side] >= 8 && thwompPull_ThrowTimer[side] < 16) {
                f32 c = (thwompPull_ThrowTimer[side] - 8) / 8.0;
                f32 c2;
                c = (c > 1.0f) ? 1.0f : c;
                a = 1.0f - c;
                thwompPull_BallX[side][0] = (a *= a) * -35.0f - (a = 1.0f - a) * 176.0f;
                c2 = c * c;
                thwompPull_BallY[side][0] = (1.0f - c2) * 140.0f + c2 * 190.0f;
                thwompPull_BallZ[side][0] = (1.0f - c2) * -130.0f;
                Hu3DModelScaleSet(obj->model[35], a * 0.5 + 0.5, a * 0.5 + 0.5, a * 0.5 + 0.5);
                Hu3DModelTPLvlSet(obj->model[35], (s32)(a * 191.0f) + 64);
            } else if (thwompPull_ThrowTimer[side] < 16) {
                thwompPull_BallX[side][0] = thwompPull_BallY[side][0] = thwompPull_BallZ[side][0] = 0.0f;
                Hu3DModelScaleSet(obj->model[35], 0.0f, 0.0f, 0.0f);
                Hu3DModelTPLvlSet(obj->model[35], 16);
            }
            if (thwompPull_ThrowTimer[side] == 16) {
                Hu3DMotionCopy(obj->model[33], thwompPull_SideObjs[0]->motion[19]);
                Hu3DModelAttrChange(obj->model[35], 4, 0);
                Hu3DModelHookSet(obj->model[35], obj->model[33], "srowman-item_fook");
                Hu3DModelAttrChange(obj->model[35], 0x4000, 0x4000);
                Hu3DModelTPLvlSet(obj->model[35], 0xFF);
            }
            if (thwompPull_ThrowTimer[side] >= 16 && thwompPull_ThrowTimer[side] < 46) {
                Hu3DMotionBakeSet(obj->model[33], thwompPull_SnowmanAnims[1], (thwompPull_ThrowTimer[side] - 16) * 2);
            }
            if (thwompPull_ThrowTimer[side] < 26) {
                hook = Hu3DModelObjGroupGet(obj->model[33], "srowman-item_fook");
                hook->unk24 = hook->unk20 = hook->unk1C = 0.25f;
                hook->unk4 = 300.0f;
                hook->unkC = hook->unk8 = 150.0f;
                hook->unk4C = 0;
            }
            if (thwompPull_ThrowTimer[side] == 26) {
                thwompPull_BallState[side] = BALL_FLYING;
                Hu3DModelAttrChange(obj->model[35], 0x4000, 0);
                Hu3DModelAttrChange(obj->model[35], 4, 4);
                Hu3DModelAttrChange(obj->model[34], 4, 0);
                Hu3DModelAttrChange(obj->model[38], 4, 0);
                thwompPull_BallX[side][0] = HmfModelData[obj->model[33]].pos.x + -105.0f;
                thwompPull_BallY[side][0] = HmfModelData[obj->model[33]].pos.y + 219.0f;
                thwompPull_BallZ[side][0] = HmfModelData[obj->model[33]].pos.z + -18.0f + thwompPull_PullZ[side];
                thwompPull_BallVelX[side][0] = 20.0f;
                thwompPull_BallVelY[side][0] = 50.0f;
                thwompPull_BallVelZ[side][0] = 0.0f;
            }
            if (thwompPull_ThrowTimer[side] >= 27 && thwompPull_ThrowTimer[side] < 76) {
                for (r = 0; (thwompPull_BallState[side] == BALL_BROKEN) ? (r < 3) : (r < 1); r++) {
                    if (thwompPull_BallY[side][r] > 0.0f) {
                        thwompPull_BallX[side][r] += thwompPull_BallVelX[side][r];
                        thwompPull_BallY[side][r] += thwompPull_BallVelY[side][r];
                        thwompPull_BallZ[side][r] += thwompPull_BallVelZ[side][r];
                        thwompPull_BallVelY[side][r] -= (thwompPull_BallState[side] != BALL_BROKEN) ? 4.0f : 0.0f;
                    } else {
                        thwompPull_BallY[side][r] = 0.0f;
                    }
                }
                if (thwompPull_BallState[side] == BALL_FLYING) {
                    w = thwompPull_BallZ[side][0] - thwompPull_PullZ[side];
                    if (w > -550 && w < -250) {
                        w = 1;
                        k = thwompPull_BallY[side][0] <= HmfModelData[obj->model[5]].pos.y + 90.0f + side * 55;
                    } else if (w > -250 && w < 100) {
                        w = 2;
                        k = thwompPull_BallY[side][0] <= 100.0f;
                    } else {
                        w = 0;
                        k = thwompPull_BallY[side][0] <= 0.0f;
                    }
                    if (k) {
                        thwompPull_BallState[side] = BALL_BROKEN;
                        if (w == 2) {
                            TP_SE(side, 0x33C);
                        } else {
                            se = TP_SE(side, 0x33C);
                            if (se != -1) {
                                f32 p = thwompPull_BallZ[side][0] - thwompPull_PullZ[side] - 200.0f;
                                p = (p > 0.0f) ? 0.0f : p / 2000.0 * 26.0;
                                HuAudFXVolSet(se, (s32)p + 127);
                            }
                        }
                        Hu3DModelAttrChange(obj->model[34], 4, 4);
                        Hu3DModelAttrChange(obj->model[38], 4, 4);
                        thwompPull_BallX[side][3] = thwompPull_BallX[side][0];
                        thwompPull_BallY[side][3] = thwompPull_BallY[side][0];
                        thwompPull_BallZ[side][3] = thwompPull_BallZ[side][0];
                        if (w == 2) {
                            thwompPull_BallZ[side][0] = (thwompPull_BallZ[side][0] < thwompPull_PullZ[side] + 35.0f)
                                                                  ? thwompPull_PullZ[side] + 35.0f
                                                                  : thwompPull_BallZ[side][0];
                        }
                        if (w == 2 && thwompPull_State == THWOMP_PLAY) {
                            for (k = 0; k < side * 2 + 1; k++) {
                                thwompPull_StunTimer[k + side] = 31;
                                Hu3DMotionShiftSet(obj->model[k + 1], HmfModelData[obj->motion[k + 6]].motionNo, 0, 14, 0);
                                omVibrate(thwompPull_Players[k + side]->playerNo, 20, 0, 20);
                            }
                        }
                        k = rand8() / 255.0 * 360.0;
                        for (r = 0; r < 1; r++) {
                            thwompPull_BallBreakTime[side] = 0.0f;
                            w = (u8)(rand8() / 3) - 42;
                            f = k + r * 120 + w;
                            thwompPull_BallVelX[side][r] = sindf(f) * 20.0f;
                            thwompPull_BallVelZ[side][r] = cosdf(f) * 20.0f;
                            thwompPull_BallVelY[side][r] = rand8() / 255.0 * 30.0 + 20.0;
                            thwompPull_BallVelX[side][r] = thwompPull_BallVelY[side][r] = thwompPull_BallVelZ[side][r] = 0.0f;
                            thwompPull_BallX[side][r] = 2.0f * thwompPull_BallVelX[side][r] + thwompPull_BallX[side][0];
                            thwompPull_BallY[side][r] = 2.0f * thwompPull_BallVelY[side][r] + thwompPull_BallY[side][0];
                            thwompPull_BallZ[side][r] = 2.0f * thwompPull_BallVelZ[side][r] + thwompPull_BallZ[side][0];
                            Hu3DModelAttrChange(obj->model[34], 4, 4);
                            Hu3DModelAttrChange(obj->model[35], 4, 4);
                            Hu3DModelAttrChange(obj->model[36], 4, 0);
                            Hu3DModelPosSet(obj->model[36], thwompPull_BallX[side][0], thwompPull_BallY[side][0] + 100.0f,
                                            thwompPull_BallZ[side][0] - thwompPull_PullZ[side]);
                            Hu3DModelRotSet(obj->model[36], 0.0f, rand8() / 256.0 * 360.0, 0.0f);
                            thwompPull_ModelTimeSet(obj->model[36], 4);
                            thwompPull_BreakModelTimer[side] = 20;
                        }
                    }
                }
            }
            if (thwompPull_ThrowTimer[side] == 76) {
                thwompPull_ThrowTimer[side] = 0;
                thwompPull_BallState[side] = BALL_NONE;
                Hu3DModelAttrChange(obj->model[34], 4, 4);
                Hu3DModelAttrChange(obj->model[35], 4, 4);
            }
            if (thwompPull_BallState[side] >= BALL_FLYING &&
                thwompPull_BallZ[side][0] - thwompPull_PullZ[side] + 35.0f >= 378.0f) {
                thwompPull_ThrowTimer[side] = 0;
                thwompPull_BallState[side] = BALL_NONE;
                Hu3DModelAttrChange(obj->model[34], 4, 4);
                Hu3DModelAttrChange(obj->model[35], 4, 4);
                Hu3DModelAttrChange(obj->model[38], 4, 4);
                Hu3DModelAttrChange(obj->model[36], 4, 4);
            }
            TP_INC(thwompPull_ThrowTimer[side]);
        }
        TP_INC(thwompPull_BreakModelTimer[side]);
        Hu3DModelAttrChange(obj->model[36], 4, (thwompPull_BreakModelTimer[side] == 0) * 4);
        TP_INC(thwompPull_StepTimer[side]);
        if (thwompPull_StepTimer[side] >= 21) {
            thwompPull_StepTimer[side] = 0;
            omVibrate(thwompPull_Players[side]->playerNo, 10, 0, 10);
            if (side == 1) {
                omVibrate(thwompPull_Players[2]->playerNo, 10, 0, 10);
                omVibrate(thwompPull_Players[3]->playerNo, 10, 0, 10);
            }
        }
        // Haul the sled after a correct press.
        thwompPull_PullZ[side] -= (thwompPull_StepTimer[side] != 0 &&
                                         thwompPull_MissTimer[side][0] + thwompPull_MissTimer[side][1] + thwompPull_MissTimer[side][2] == 0) *
                                        450 / 20.0;
        for (k = 0; k < 3; k++) {
            TP_DEC(thwompPull_MissTimer[side][k]);
            if (thwompPull_State == THWOMP_INTRO) {
                f32 g = (side == 0) ? thwompPull_StateTimer - (2 - k) * 20 : thwompPull_StateTimer - k * 20;
                q = (g >= 28.0f && g < 34.0f) ? (g - 28.0f) / 6.0 : 0.0f;
                if (g < 0.0f) {
                    h = 0.0f;
                } else if (g < 20.0f) {
                    h = g / 20.0 * 120.0;
                } else if (g < 28.0f) {
                    h = 120.0f;
                } else if (g < 34.0f) {
                    q = 1.0f - q * q;
                    h = q * 120.0f;
                } else {
                    h = 0.0f;
                }
                if (HmfModelData[obj->model[k + 4]].pos.y > 0.0f && h <= 0.0f) {
                    thwompPull_ShakeFrames[side] = 4;
                    TP_SE(side, 0x336);
                    Hu3DModelAttrChange(obj->model[k + 49], 4, 0);
                    thwompPull_ModelTimeSet(obj->model[k + 49], 6);
                    thwompPull_DustTimer[side][k] = 27;
                    thwompPull_DustZ[side][k] = thwompPull_PullZ[side];
                }
                HmfModelData[obj->model[k + 4]].pos.y = h;
                thwompPull_CrackZ[side][0] = thwompPull_PullZ[side] - 300.0f;
            } else {
                s32 m = thwompPull_StepTimer[side];

                if (thwompPull_HopHeights[m] == 0.0f && thwompPull_StepTimer[side] != 0 && thwompPull_StepTimer[side] < 20) {
                    thwompPull_HopHeights[thwompPull_StepTimer[side]] = sindf(m / 20.0 * 180.0);
                }
                HmfModelData[obj->model[k + 4]].pos.y =
                    (thwompPull_StepTimer[side] != 0) ? thwompPull_HopHeights[thwompPull_StepTimer[side]] * 100.0f : 0.0f;
                if (thwompPull_StepTimer[side] == 20) {
                    if (k == 0) {
                        thwompPull_ShakeFrames[side] = 2;
                        TP_SE(side, 0x336);
                    }
                    Hu3DModelAttrChange(obj->model[k + 49], 4, 0);
                    thwompPull_ModelTimeSet(obj->model[k + 49], 0);
                    thwompPull_CrackZ[side][thwompPull_CrackNo[side]] = thwompPull_PullZ[side] - 300.0f;
                    thwompPull_CrackFrame[side][thwompPull_CrackNo[side]] = 0;
                    thwompPull_CrackFrame[side][(thwompPull_CrackNo[side] + 1) % 2] = 1;
                    Hu3DModelAttrChange(obj->model[thwompPull_CrackNo[side] + 24], 4, 0);
                    thwompPull_ModelTimeSet(obj->model[thwompPull_CrackNo[side] + 24], 0);
                    thwompPull_DustTimer[side][k] = 22;
                    thwompPull_DustZ[side][k] = thwompPull_PullZ[side];
                }
            }
            if (thwompPull_MissTimer[side][k] != 0) {
                if ((thwompPull_FrameCount & 1) == side % 2) {
                    f64 v;

                    f = thwompPull_MissTimer[side][k] / 15.0;
                    f = 1.0f - (1.0f - f) * (1.0f - f);
                    f = f * 0.5 + 0.5;
                    v = rand8() / 256.0 * 10.0 * f;
                    f = ((thwompPull_FrameCount & 3) >= 2) ? -v : v;
                    HmfModelData[obj->model[k + 4]].rot.z = f;
                } else {
                    HmfModelData[obj->model[k + 4]].rot.z *= 0.5;
                }
            } else {
                HmfModelData[obj->model[k + 4]].rot.z = 0.0f;
            }
        }
        for (k = 0; k < 3; k++) {
            Hu3DModelPosSet(obj->model[k + 49], HmfModelData[obj->model[k + 4]].pos.x, 0.0f,
                            HmfModelData[obj->model[k + 4]].pos.z + thwompPull_DustZ[side][k] - thwompPull_PullZ[side]);
            if (thwompPull_DustTimer[side][k] == 1) {
                Hu3DModelAttrChange(obj->model[k + 49], 4, 4);
            }
            TP_DEC(thwompPull_DustTimer[side][k]);
        }
        for (k = 0; k < side * 2 + 1; k++) {
            if (thwompPull_StunTimer[k + side] == 11) {
                Hu3DMotionShiftSet(obj->model[k + 1], HmfModelData[obj->motion[k + 3]].motionNo, 0, 20, 1);
            }
            TP_DEC(thwompPull_StunTimer[k + side]);
            Hu3DModelAttrChange(obj->model[k + 1], 4,
                               ((thwompPull_StunTimer[k + side] & 1) || (thwompPull_WinSide == side && thwompPull_ZoomRate > 0.0f)) ? 4 : 0);
            Hu3DModelAttrChange(obj->model[k + 42], 4,
                               ((thwompPull_StunTimer[k + side] & 1) && !(thwompPull_WinSide == side && thwompPull_ZoomRate != 0.0f)) ? 4 : 0);
        }
        if (side == 1) {
            // First lane past the goal wins; a tie is settled at random.
            k = rand8() & 1;
            if (thwompPull_PullZ[k] <= -10210.0f) {
                w = k;
            } else if (thwompPull_PullZ[1 - k] <= -10210.0f) {
                w = 1 - k;
            } else {
                w = -1;
            }
            if (w != -1 && thwompPull_WinSide == SIDE_NONE) {
                thwompPull_WinSide = w;
            }
        }
        thwompPull_PullZ[side] = (thwompPull_PullZ[side] < -10950.0f) ? -10950.0f : thwompPull_PullZ[side];
        thwompPull_Progress[side] = thwompPull_PullZ[side] / 10280.0f + 1.0f;
        thwompPull_Progress[side] = (thwompPull_Progress[side] < 0.0f) ? 0.0f : thwompPull_Progress[side];
        for (k = 0; k < 1; k++) {
            for (i = 0; i < 2; i++) {
                Hu3DModelPosSet(obj->model[i + 24], 0.0f, 0.0f, thwompPull_CrackZ[side][i] - thwompPull_PullZ[side] - 0.0f);
                if (thwompPull_CrackFrame[side][i] < 60 && thwompPull_CrackFrame[side][i] + 1 >= 60) {
                    Hu3DModelAttrChange(obj->model[i + 24], 4, 4);
                    Hu3DMotionTimeSet(obj->model[i + 24], 0.0f);
                }
                thwompPull_CrackFrame[side][i] +=
                    (thwompPull_CrackFrame[side][i] != 0 && thwompPull_CrackFrame[side][i] < 60 &&
                     (thwompPull_StepTimer[side] != 0 && thwompPull_StepTimer[side] < 20)) *
                    3;
                if (thwompPull_CrackFrame[side][i] < 60) {
                    Hu3DMotionTimeSet(obj->model[i + 24], thwompPull_CrackFrame[side][i]);
                }
            }
        }
        for (k = 0; k < side * 2 + 1; k++) {
            // Place the players, shifted to suit the motion being played and the character.
            HmfModel *hm = &HmfModelData[obj->model[1]];
            f32 a2;
            f32 b2;
            f32 g;
            f32 ofsA[8] = { 23.0f, 56.0f, 0.0f, 35.0f, 7.0f, 19.0f, 23.0f, 0.0f };
            f32 ofsB[8] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -40.0f, 0.0f, 0.0f };

            if (hm->motionNo == HmfModelData[obj->motion[3]].motionNo) {
                a2 = ofsA[thwompPull_Players[side + k]->chr];
            } else if (hm->motionNo == HmfModelData[obj->motion[6]].motionNo) {
                a2 = ofsB[thwompPull_Players[side + k]->chr];
            } else {
                a2 = 0.0f;
            }
            b2 = a2;
            if (hm->nextMotionNo != 0xFF) {
                if (hm->nextMotionNo == HmfModelData[obj->motion[3]].motionNo) {
                    b2 = ofsA[thwompPull_Players[side + k]->chr];
                } else if (hm->nextMotionNo == HmfModelData[obj->motion[6]].motionNo) {
                    b2 = ofsB[thwompPull_Players[side + k]->chr];
                } else {
                    b2 = 0.0f;
                }
            }
            g = (hm->blendTime < hm->blendLength && hm->blendLength > 0) ? (f32)hm->blendTime / (f32)hm->blendLength : 1.0f;
            g = a2 * (1.0f - g) + b2 * g;
            Hu3DModelPosSet(obj->model[k + 1], thwompPull_PlayerX[side + k], thwompPull_PlayerY[side + k],
                            g + thwompPull_PlayerZ[side + k]);
        }
        for (k = 0; k < 3; k++) {
            f32 g2;

            // Stretch each rope from its player to its Thwomp.
            x = thwompPull_PlayerX[side + side * k];
            y = thwompPull_PlayerY[side + side * k] + 75.0f - ((thwompPull_WinSide == SIDE_SOLO) ? thwompPull_ZoomRate * 105.0f : 0.0f);
            z = thwompPull_PlayerZ[side + side * k] - 50.0f;
            dx = (HmfModelData[obj->model[k + 4]].rot.z != 0.0f) ? sindf(HmfModelData[obj->model[k + 4]].rot.z) * 20.6426 * 5.0 : 0.0;
            px = HmfModelData[obj->model[k + 4]].pos.x - ((side != 0) ? dx * 1.5 : dx);
            dy = (HmfModelData[obj->model[k + 4]].rot.z != 0.0f) ? cosdf(HmfModelData[obj->model[k + 4]].rot.z) * 20.6426 * 5.0 : 20.6426 * 5.0;
            py = HmfModelData[obj->model[k + 4]].pos.y + ((side != 0) ? dy * 1.5 : dy);
            pz = HmfModelData[obj->model[k + 4]].pos.z + ((side != 0) ? 79.0315 * 1.5 : 79.0315);
            vx = px - x;
            vy = py - y;
            vz = pz - z;
            len = HuSqrtf(vx * vx + vy * vy + vz * vz);
            vz = -vz;
            ay = atan2df(-vx, vz);
            g2 = atan2df(vy, vz);
            ax = g2 * (1.0f - ((ay > 0.0f) ? ay / 90.0f : -ay / 90.0f) / 2.0f);
            Hu3DModelPosSet(obj->model[k + 8], x, y, z);
            Hu3DModelRotSet(obj->model[k + 8], 360.0f - (ax + 90.0f), ay + 180.0f, 0.0f);
            {
                f32 near[2][3] = { { 282.0f, 199.0f, 282.0f }, { 268.0f, 187.0f, 268.0f } };
                f32 far[2][3] = { { 276.0f, 170.0f, 276.0f }, { 183.0f, 92.0f, 183.0f } };

                near[side][k] = near[side][k] * 0.625 + far[side][k] * 0.375;
                far[side][k] *= (k != 0) ? 0.5 : 0.625;
                if (len < far[side][k]) {
                    f = 1.0f;
                } else if (near[side][k] < len) {
                    f = 0.0f;
                } else {
                    f = 1.0f - (len - far[side][k]) / (near[side][k] - far[side][k]);
                }
            }
            Hu3DModelScaleSet(obj->model[k + 8], 1.0f, len / 500.0, 1.0f);
            Hu3DMotionBakeSet(obj->model[k + 8], thwompPull_RopeAnim, f * 60.0f);
        }
        Hu3DModelAttrChange(obj->model[16], 4, 4);
        Hu3DModelAttrChange(obj->model[22], 4, 4);
        Hu3DModelAttrChange(obj->model[17], 4, 4);
        Hu3DModelAttrChange(obj->model[23], 4, 4);
        Hu3DModelAttrChange(obj->model[33], 4, 4);
        for (k = 0; k < 4; k++) {
            // Lay out the road sections ahead and the snowman beside them.
            f32 dd = thwompPull_PullZ[side] - 3000.0f;
            f32 ff = dd / 1000.0f;

            rem = dd - (s32)ff * 1000;
            w = ff + 3.0f - k;
            if (w >= -11 && w <= 0) {
                if (w == -4 || w == -7 || w == -10) {
                    zz = (f32)(500 - k * 1000) - rem;
                    if (zz + 750.0f > -3000.0f) {
                        Hu3DModelAttrChange(obj->model[33], 4, 0);
                        Hu3DModelPosSet(obj->model[33], -515.0f, 85.0f, zz - 250.0f);
                        switch (thwompPull_BallState[side]) {
                            case 1: {
                                f32 e1;
                                f32 e2;

                                Hu3DModelPosSet(obj->model[35], (e1 = thwompPull_BallX[side][0]) + -515.0f, (e2 = thwompPull_BallY[side][0]) + 85.0f, (f32)(500 - k * 1000) - rem - 250.0f + thwompPull_BallZ[side][0]);
                            } break;
                            case 2:
                                Hu3DModelPosSet(obj->model[34], thwompPull_BallX[side][0], thwompPull_BallY[side][0],
                                                thwompPull_BallZ[side][0] - thwompPull_PullZ[side]);
                                Hu3DModelPosSet(obj->model[38], thwompPull_BallX[side][0], 0.0f,
                                                thwompPull_BallZ[side][0] - thwompPull_PullZ[side]);
                                break;
                            case 3:
                                Hu3DModelPosSet(obj->model[36], 0.0f, 0.0f, thwompPull_BallZ[side][0] - thwompPull_PullZ[side] + 35.0f);
                                thwompPull_BallBreakTime[side] += 1.0f;
                                break;
                        }
                    }
                }
                Hu3DModelAttrChange(obj->model[k + 12], 4, 4);
                Hu3DModelAttrChange(obj->model[k + 18], 4, 4);
                w = (w == 0) ? 16 : (w == -11) ? 17
                                               : k + 12;
                if (thwompPull_ZoomRate < 1.0f || thwompPull_WinSide == side) {
                    Hu3DModelAttrChange(obj->model[w], 4, 0);
                }
                Hu3DModelPosSet(obj->model[w], 0.0f, 0.0f, (f32)(500 - k * 1000) - rem);
                w = (w != 45) ? w + 6 : k + 18;
                if (thwompPull_ZoomRate < 1.0f || thwompPull_WinSide == side) {
                    Hu3DModelAttrChange(obj->model[w], 4, 0);
                }
                Hu3DModelPosSet(obj->model[w], 0.0f, 0.0f, (f32)(500 - k * 1000) - rem);
            }
        }
    }
    for (side = 0; side < 2; side++) {
        f32 ofx[2][3] = { { 3.0f, 1.0f, -6.5f }, { 11.0f, -0.5f, -11.0f } };
        f32 ofy[2][3] = { { 76.0f, 81.5f, 76.0f }, { 106.5f, 107.0f, 110.0f } };
        f32 scx[2][3] = { { 0.813f, 0.781f, 0.828f }, { 0.008f, -0.188f, -0.117f } };
        f32 scy[2][3] = { { 0.883f, 0.773f, 0.906f }, { -0.117f, -0.141f, -0.117f } };

        obj = thwompPull_SideObjs[side];
        for (k = 0; k < 3; k++) {
            Hu3DModelPosSet(obj->model[k + 46], HmfModelData[obj->model[k + 4]].pos.x + ofx[side][k],
                            HmfModelData[obj->model[k + 4]].pos.y + ofy[side][k], HmfModelData[obj->model[k + 4]].pos.z);
            Hu3DModelScaleSet(obj->model[k + 46], HmfModelData[obj->model[k + 4]].scale.x + scx[side][k],
                              HmfModelData[obj->model[k + 4]].scale.y + scy[side][k],
                              HmfModelData[obj->model[k + 4]].scale.z + scx[side][k]);
            if (thwompPull_ZoomRate == 0.0f && CRotM[side].x == -16.0f && HmfModelData[obj->model[k + 4]].rot.z == 0.0f) {
                Hu3DModelAttrChange(obj->model[k + 46], 4, 0);
                Hu3DModelAttrChange(obj->model[k + 4], 4, 4);
            } else {
                Hu3DModelAttrChange(obj->model[k + 4], 4, 0);
                Hu3DModelAttrChange(obj->model[k + 46], 4, 4);
            }
        }
    }
    thwompPull_FrameCount++;
}
