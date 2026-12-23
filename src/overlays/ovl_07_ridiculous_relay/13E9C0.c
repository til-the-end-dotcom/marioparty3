#include "common.h"
#include "overlays/minigame.h"

// Ridiculous Relay: a 1 vs 3 relay race on a split screen (one camera and half screen per side).
// RelayTeamEntry holds each runner's player, controller, character and computer level,
// indexed by the player's group number; ridiculousRelay_Main runs the race state by state.

void ridiculousRelay_BackDraw(void);

void ridiculousRelay_RunnerCreate(omObjData *, s8);

void ridiculousRelay_RaceMain(omObjData *);

void Hu3DCam3DToViewport(s32, Vec *, f32 *);

extern u16 D_800A1902_main;

void ridiculousRelay_Setup(omObjData *);
void ridiculousRelay_ModelCreate(omObjData *);
void ridiculousRelay_Runner0Init(omObjData *);
void ridiculousRelay_Runner1Init(omObjData *);
void ridiculousRelay_Runner2Init(omObjData *);
void ridiculousRelay_Runner3Init(omObjData *);
extern omObjData *ridiculousRelay_StageObj;
extern omObjData *ridiculousRelay_RunnerObj[4];
extern const s16 ridiculousRelay_PreloadChars[];
extern MgFlowData ridiculousRelay_FlowData;

// Set up the two half-screen views, lights, objects and the minigame intro.
void ridiculousRelay_Init(void) {
    omObjData *stageObj;
    omObjData *camObj;
    s16 noLimit;

    HmfSprInit(0x30);
    omInitObjMan(50, 0);
    omSysObjInit();
    D_800CD280_main = 1;
    omCameraInit(2);
    omCameraViewAddMulti(2);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 120.0f);
    ScissorSet(1, 0.0f, 120.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 240.0f, 511.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 720.0f, 511.0f);
    Hu3DCamSetPerspective(0, 22.619865f, 375.0f, 1250.0f);
    Hu3DCamSetPerspective(1, 22.619865f, 375.0f, 1250.0f);
    HmfLightMaxSet(1);
    HmfLightDirSet(0, 0.0f, 0.0f, 90.0f);
    HmfLightColorSet(0, 0x90, 0x90, 0x90);
    HmfLightDirSet(1, 0.0f, 40.0f, 110.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    CenterM[0].x = 0.0f;
    CenterM[0].y = 0.0f;
    CenterM[0].z = 0.0f;
    CRotM[0].x = 0.0f;
    CRotM[0].y = 0.0f;
    CRotM[0].z = 0.0f;
    CZoomM[0] = 468.75f;
    CenterM[1].x = 0.0f;
    CenterM[1].y = 0.0f;
    CenterM[1].z = 0.0f;
    CRotM[1].x = 0.0f;
    CRotM[1].y = 0.0f;
    CRotM[1].z = 0.0f;
    CZoomM[1] = 468.75f;
    omAddObj(0, 0, 0, -1, ridiculousRelay_Setup);
    stageObj = omAddObj(8, 35, 35, -1, ridiculousRelay_ModelCreate);
    ridiculousRelay_StageObj = stageObj;
    omSetStatBit(stageObj, 0xA0);
    ridiculousRelay_RunnerObj[0] = omAddObj(3, 3, 12, -1, ridiculousRelay_Runner0Init);
    ridiculousRelay_RunnerObj[1] = omAddObj(3, 3, 12, -1, ridiculousRelay_Runner1Init);
    ridiculousRelay_RunnerObj[2] = omAddObj(3, 3, 12, -1, ridiculousRelay_Runner2Init);
    ridiculousRelay_RunnerObj[3] = omAddObj(3, 3, 12, -1, ridiculousRelay_Runner3Init);
    camObj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    camObj->work[0] = 2;
    omSetStatBit(camObj, 0xA0);
    GMesPreload(ridiculousRelay_PreloadChars, 1);
    WipeCreateIn(0xFF, 0x10);
    // Messages and timing of the shared minigame flow: type, open delay, time limit (30 per
    // second), time display, timer mode, finish and close delays, gauges, winner.
    ridiculousRelay_FlowData.type = 2;
    noLimit = -1;
    ridiculousRelay_FlowData.openDelay = 45;
    ridiculousRelay_FlowData.timer = 9000;
    ridiculousRelay_FlowData.timeDisplay = 0;
    ridiculousRelay_FlowData.timerMode = 1;
    ridiculousRelay_FlowData.finishDelay = 45;
    ridiculousRelay_FlowData.closeDelay = 165;
    ridiculousRelay_FlowData.unk04 = 0;
    ridiculousRelay_FlowData.unk05 = 0;
    ridiculousRelay_FlowData.timeLimit = noLimit;
    MgFlowInit(&ridiculousRelay_FlowData);
}

typedef struct RelayTeamEntry {
    /* 0x00 */ s8 player;
    /* 0x01 */ char group;    // 0 is the solo racer, 1 to 3 are the team's three legs
    /* 0x02 */ s8 pad;
    /* 0x03 */ char chr;
    /* 0x04 */ s8 cpuLevel;   // -1 for a human player
    /* 0x05 */ char unk05[3];
    /* 0x08 */ s32 winMotion; // motion played if this runner wins
} RelayTeamEntry;
extern RelayTeamEntry *ridiculousRelay_Runner[4];
extern s8 ridiculousRelay_WinTeam;
extern s32 ridiculousRelay_FrameCount;
extern u16 ridiculousRelay_ExitF;
extern s32 ridiculousRelay_StateTime;
extern s16 ridiculousRelay_State;
extern u8 ridiculousRelay_ExitTime;
extern s32 ridiculousRelay_SeId[3];
extern RelayTeamEntry ridiculousRelay_RunnerData[4];
extern u8 ridiculousRelay_PlayerGroup[];
extern f32 ridiculousRelay_BackScroll[2];
extern f32 ridiculousRelay_Progress[4];
extern f32 ridiculousRelay_MarkerX[7];
extern f32 ridiculousRelay_FarScrollSpeed;
extern f32 ridiculousRelay_CloudPhase;
extern f32 ridiculousRelay_WaveBob;
extern f32 ridiculousRelay_SkyScroll;
void ridiculousRelay_BackGfxDraw(Gfx **, s32, s32);
void ridiculousRelay_Main(void);

// Reset the race and read each player's group into a runner slot.
void ridiculousRelay_Setup(omObjData *obj) {
    s32 i;
    u8 group;

    ridiculousRelay_ExitF = 0;
    ridiculousRelay_State = 0;
    ridiculousRelay_StateTime = 0;
    ridiculousRelay_FrameCount = 0;
    ridiculousRelay_WinTeam = 5;
    ridiculousRelay_ExitTime = 0;
    ridiculousRelay_CloudPhase = ridiculousRelay_WaveBob = ridiculousRelay_SkyScroll = ridiculousRelay_FarScrollSpeed =
        ridiculousRelay_BackScroll[0] = ridiculousRelay_BackScroll[1] = 0.0f;
    ridiculousRelay_Progress[0] = ridiculousRelay_Progress[1] = ridiculousRelay_Progress[2] =
        ridiculousRelay_Progress[3] = 0.0f;
    ridiculousRelay_MarkerX[0] = ridiculousRelay_MarkerX[1] = ridiculousRelay_MarkerX[2] =
        ridiculousRelay_MarkerX[3] = ridiculousRelay_MarkerX[4] = ridiculousRelay_MarkerX[5] =
            ridiculousRelay_MarkerX[6] = 0.0f;
    ridiculousRelay_SeId[0] = ridiculousRelay_SeId[1] = ridiculousRelay_SeId[2] = -1;
    for (i = 0; i < 4; i++) {
        ridiculousRelay_Runner[i] = &ridiculousRelay_RunnerData[i];
        bzero(ridiculousRelay_Runner[i], sizeof(RelayTeamEntry));
    }
    for (i = 0; i < 4; i++) {
        ridiculousRelay_PlayerGroup[i] = group = GwPlayer[i].group;
        ridiculousRelay_Runner[group]->player = i;
        ridiculousRelay_Runner[group]->pad = GwPlayer[i].pad;
        ridiculousRelay_Runner[group]->chr = GwPlayer[i].chr;
        ridiculousRelay_Runner[group]->group = group;
        ridiculousRelay_Runner[group]->cpuLevel = (GwPlayer[i].stat & 1) ? GwPlayer[i].cpu_difficulty : -1;
    }
    Hu3DHookFuncCreate(0, ridiculousRelay_BackGfxDraw, 2);
    obj->func = (void (*)(omObjData *))ridiculousRelay_Main;
}

// The letters A to Z in Japanese encoding, loaded early for the on-screen messages.
const s16 ridiculousRelay_PreloadChars[] = {
    -32160, -32159, -32158, -32157, -32156, -32155, -32154, -32153, -32152, -32151, -32150, -32149,
    -32148, -32147, -32146, -32145, -32144, -32143, -32142, -32141, -32140, -32139, -32138, -32137,
    -32136, -32135, 0, 0,
};

// States of ridiculousRelay_Main.
enum {
    RR_STATE_INTRO,
    RR_STATE_START,
    RR_STATE_RACE,
    RR_STATE_FINISH,
    RR_STATE_CELEBRATE,
    RR_STATE_TIME_UP,
    RR_STATE_TIME_UP_WAIT,
    RR_STATE_EXIT,
};

// The part of ridiculousRelay_FlowData from offset 6 on, which holds the result. The race code
// uses it through its own symbol.
typedef struct RelayResult {
    /* 0x00 */ u8 resultType;
    /* 0x01 */ char unk01[0x11];
    /* 0x12 */ u8 winner;
    /* 0x13 */ u8 winner2;
    /* 0x14 */ u8 winner3;
    /* 0x15 */ char unk15[7];
    /* 0x1C */ s16 finishDelay;
    /* 0x1E */ s16 closeDelay;
} RelayResult;

extern RelayTeamEntry *ridiculousRelay_Runner[4];
extern s8 ridiculousRelay_WinTeam;
extern s32 ridiculousRelay_FrameCount;
extern u16 ridiculousRelay_ExitF;
extern s32 ridiculousRelay_StateTime;
extern s16 ridiculousRelay_State;
extern u8 ridiculousRelay_ExitTime;
extern s32 ridiculousRelay_SeId[3];
extern RelayResult ridiculousRelay_Result;
void CharVoicePlay(s32);

// Per-frame state machine: intro, race, finish, results. Also handles pause and quitting.
void ridiculousRelay_Main(void) {
    s32 i;
    u8 j;
    RelayTeamEntry *p;

    ridiculousRelay_StateTime++;
    ridiculousRelay_FrameCount++;
    if (ridiculousRelay_State == RR_STATE_START && ridiculousRelay_StateTime == 0x1F && ridiculousRelay_ExitF == 0 && D_800D530C_main == 0) {
        HuAudSeqPlay(0x32);
    }
    MgFlowUpdate();
    switch (ridiculousRelay_State) {
        case RR_STATE_INTRO:
            if (ridiculousRelay_StateTime == 1 && ridiculousRelay_ExitF == 0 && D_800D530C_main == 0) {
                ridiculousRelay_SeId[0] = HuAudFXPlay(0x32D);
                ridiculousRelay_SeId[1] = HuAudFXPlay(0x32E);
            }
            if (MgFlowStateGet() == 1) {
                ridiculousRelay_State = RR_STATE_START;
                ridiculousRelay_StateTime = 0;
            }
            break;
        case RR_STATE_START:
            if (MgFlowStateGet() == 2) {
                ridiculousRelay_State = RR_STATE_RACE;
                ridiculousRelay_StateTime = 0;
            }
            break;
        case RR_STATE_RACE:
            if (ridiculousRelay_WinTeam == 5) {
                if (MgFlowStateGet() == 3) {
                    if (ridiculousRelay_WinTeam == 5) {
                        ridiculousRelay_State = RR_STATE_TIME_UP;
                        ridiculousRelay_WinTeam = 4;
                    } else {
                        ridiculousRelay_State = RR_STATE_FINISH;
                    }
                    ridiculousRelay_StateTime = 0;
                }
            } else {
                ridiculousRelay_State = RR_STATE_FINISH;
                ridiculousRelay_StateTime = 0;
            }
            if (ridiculousRelay_State != RR_STATE_FINISH) {
                break;
            }
        case RR_STATE_FINISH:
            if (ridiculousRelay_StateTime == 0) {
                if (MgFlowStateGet() != 3) {
                    MgFlowStateNext();
                }
                if (ridiculousRelay_SeId[2] != -1) {
                    HuAudFXStop((s16)ridiculousRelay_SeId[2]);
                    ridiculousRelay_SeId[2] = -1;
                }
                if (ridiculousRelay_WinTeam == 0) {
                    ridiculousRelay_Result.resultType = 0;
                    ridiculousRelay_Result.winner = ridiculousRelay_Runner[0]->player;
                    GwPlayer[ridiculousRelay_Runner[0]->player].bonusCoin = 10;
                } else {
                    ridiculousRelay_Result.resultType = 2;
                    ridiculousRelay_Result.winner = ridiculousRelay_Runner[3]->player;
                    ridiculousRelay_Result.winner2 = ridiculousRelay_Runner[1]->player;
                    ridiculousRelay_Result.winner3 = ridiculousRelay_Runner[2]->player;
                    GwPlayer[ridiculousRelay_Runner[1]->player].bonusCoin = 10;
                    GwPlayer[ridiculousRelay_Runner[2]->player].bonusCoin = 10;
                    GwPlayer[ridiculousRelay_Runner[3]->player].bonusCoin = 10;
                }
            }
            if (ridiculousRelay_StateTime == 2) {
                MgFlowResultDelaySet(0x1E);
            }
            if (ridiculousRelay_StateTime == 0xF) {
                for (i = 0; i < 3; i++) {
                    if (ridiculousRelay_SeId[i] != -1) {
                        HuAudFXFadeOut(ridiculousRelay_SeId[i], 0xF);
                        ridiculousRelay_SeId[i] = -1;
                    }
                }
            }
            if (MgFlowStateGet() == 4) {
                ridiculousRelay_State = RR_STATE_CELEBRATE;
                ridiculousRelay_StateTime = 0;
            }
            break;
        case RR_STATE_TIME_UP:
            if (ridiculousRelay_StateTime == 1) {
                ridiculousRelay_Result.resultType = 4;
                ridiculousRelay_Result.finishDelay = 0x4B;
                ridiculousRelay_Result.closeDelay = 0x90;
            }
            if (MgFlowStateGet() == 4) {
                ridiculousRelay_State = RR_STATE_TIME_UP_WAIT;
                ridiculousRelay_StateTime = 0;
            }
            break;
        case RR_STATE_CELEBRATE:
            if (ridiculousRelay_StateTime == 0x1E) {
                if (ridiculousRelay_WinTeam == 0) {
                    Hu3DMotionCopy(ridiculousRelay_RunnerObj[0]->model[0], ridiculousRelay_RunnerObj[0]->motion[3]);
                    Hu3DMotionAttrChange(ridiculousRelay_RunnerObj[0]->model[0], 3, 0);
                    CharVoicePlay(ridiculousRelay_Runner[0]->winMotion);
                } else if (ridiculousRelay_WinTeam == 1) {
                    Hu3DMotionCopy(ridiculousRelay_RunnerObj[3]->model[0], ridiculousRelay_RunnerObj[3]->motion[3]);
                    Hu3DMotionAttrChange(ridiculousRelay_RunnerObj[3]->model[0], 3, 0);
                    CharVoicePlay(ridiculousRelay_Runner[3]->winMotion);
                }
            }
        case RR_STATE_TIME_UP_WAIT:
            if (MgFlowStateGet() == 5) {
                ridiculousRelay_State = RR_STATE_EXIT;
                ridiculousRelay_StateTime = 0;
            }
            break;
        case RR_STATE_EXIT:
            if (ridiculousRelay_StateTime == 1) {
                WipeCreateOut(0, 0x14);
            } else if (ridiculousRelay_StateTime >= 0x20) {
                ridiculousRelay_ExitF = 1;
            }
            break;
    }
    if (_CheckFlag(0xF) != 0 && D_800D530C_main == 0 && ridiculousRelay_ExitTime == 0 && (u16)ridiculousRelay_State == RR_STATE_RACE) {
        for (j = 0; j < 2; j++) {
            p = ridiculousRelay_Runner[j];
            if (p->cpuLevel == -1 && (D_800D5558_main[p->pad] & 0x10)) {
                ridiculousRelay_ExitTime = 1;
            }
        }
    }
    if (ridiculousRelay_ExitF != 0 || D_800D530C_main != 0 || ridiculousRelay_ExitTime != 0) {
        if (D_800D530C_main != 0 && ridiculousRelay_ExitTime == 0) {
            ridiculousRelay_ExitTime = 1;
        }
        if (ridiculousRelay_ExitTime != 0) {
            if (ridiculousRelay_ExitTime == 1) {
                WipeCreateOut(0, 0x14);
                HuAudSeqFadeOut(0x14);
                HuAudFXFadeOutAll(0x14);
            }
            ridiculousRelay_ExitTime++;
            if (ridiculousRelay_ExitTime >= 0x19) {
                HuAudSeqFadeOut(0x1E);
                omOvlReturnEx(1);
            }
        } else {
            HuAudSeqFadeOut(0x1E);
            omOvlReturnEx(1);
        }
    }
}

typedef struct RrSprModelEntry {
    /* 0x00 */ u16 model;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ u8 pad[0x20];
} RrSprModelEntry;
extern RrSprModelEntry *D_800CBB60_main;
s16 HuAnimDataRead(void *);

// Load a sprite file and make a 3D sprite model from it.
s16 ridiculousRelay_SprModelCreate(s32 file, s16 *out, s32 attr) {
    void *data = DataRead(file);
    s16 n = HuAnimDataRead(data);
    s16 spr;

    HuMemMemoryFreePerm(data);
    spr = HmfSprModelCreate((void *)-1, (u16)attr, 0);
    *out = spr;
    D_800CBB60_main[(u16)spr].unk02 = n;
    return D_800CBB60_main[(u16)spr].model;
}

extern s16 ridiculousRelay_AnimIds[];
extern s16 ridiculousRelay_SprFileIds[];
extern s16 ridiculousRelay_SprIds[];
void ridiculousRelay_DrawMain(void);

// Load the backgrounds, sprites and props of both lanes.
void ridiculousRelay_ModelCreate(omObjData *obj) {
    s32 files[31] = {
        0x0028001B,
        0x0028001C,
        0x0028001E,
        0x0028001F,
        0x00280020,
        0x0028001D,
        0x00280021,
        0x00280022,
        0x00280023,
        0x00210008,
        0x00210009,
        0x0021000A,
        0x0021000B,
        0x0021000C,
        0x0021000D,
        0x0021000E,
        0x0021000F,
        0x00280029,
        0x00280024,
        0x00280025,
        0x00280026,
        0x00280027,
        0x00280028,
        0x00280013,
        0x00280014,
        0x00280015,
        0x00280016,
        0x00280017,
        0x00280018,
        0x00280019,
        0x0028001A,
    };
    s16 i;

    for (i = 0; i < 31; i++) {
        ridiculousRelay_AnimIds[i] = espFileLoad(files[i]);
        ridiculousRelay_SprIds[i] = InitEspriteSlot(ridiculousRelay_AnimIds[i], 0, 0);
        espDispOff(ridiculousRelay_SprIds[i]);
    }
    obj->model[0] = ModelRead3(0xA00E7, 0x4B9);
    omSetSca(obj, 0.3125f, 0.3125f, 0.3125f);
    Hu3DModelCameraSet(obj->model[0], 2);
    obj->model[2] = ModelRead3(0x28000E, 0x39);
    Hu3DModelPosSet(obj->model[2], 3787.5f, -26.25f, 0.0f);
    Hu3DModelScaleSet(obj->model[2], 0.125f, 0.125f, 0.125f);
    Hu3DModelCameraSet(obj->model[2], 1);
    obj->model[3] = ModelRead3(0x28000F, 0x4B9);
    Hu3DModelPosSet(obj->model[3], 3787.5f, -31.25f, 0.0f);
    Hu3DModelScaleSet(obj->model[3], 0.125f, 0.125f, 0.125f);
    Hu3DModelCameraSet(obj->model[3], 2);
    obj->model[1] = ModelRead3(0x280010, 0x4B9);
    Hu3DModelScaleSet(obj->model[1], 0.125f, 0.125f, 0.125f);
    Hu3DModelCameraSet(obj->model[1], 2);
    for (i = 0; i < 5; i++) {
        obj->model[i + 12] = ridiculousRelay_SprModelCreate(0x280011, &ridiculousRelay_SprFileIds[i], 0x639);
        Hu3DModelCameraSet(obj->model[i + 12], 1);
        Hu3DModelScaleSet(obj->model[i + 12], 0.7565625f, 0.7565625f, 0.7565625f);
    }
    for (i = 0; i < 2; i++) {
        obj->model[i + 10] = ridiculousRelay_SprModelCreate(0x280012, &ridiculousRelay_SprFileIds[5], 0x639);
        Hu3DModelCameraSet(obj->model[i + 10], 1);
        Hu3DModelScaleSet(obj->model[i + 10], 0.7565625f, 0.7565625f, 0.7565625f);
    }
    obj->model[4] = ridiculousRelay_SprModelCreate(0xB, &ridiculousRelay_SprFileIds[7], 0x639);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    Hu3DModelScaleSet(obj->model[4], 1.6549804f, 0.9457031f, 0.9457031f);
    Hu3DModelCameraSet(obj->model[4], 1);
    for (i = 0; i < 18; i++) {
        if (i == 0) {
            obj->model[17] = ModelRead3(0x280006, 0x4B9);
        } else {
            obj->model[i + 17] = Hu3DModelLink(obj->model[17]);
        }
        Hu3DModelAttrChange(obj->model[i + 17], 4, 4);
        Hu3DModelObjAllAttrChange(obj->model[i + 17], 0x70000000, 0x70000000);
        Hu3DModelScaleSet(obj->model[i + 17], 0.15625f, 0.15625f, 0.15625f);
        Hu3DModelCameraSet(obj->model[i + 17], 2);
    }
    obj->model[6] = ModelRead3(0x28000C, 0x4B9);
    Hu3DModelAttrChange(obj->model[6], 4, 4);
    Hu3DMotionAttrChange(obj->model[6], 2, 2);
    Hu3DModelScaleSet(obj->model[6], 0.15625f, 0.15625f, 0.15625f);
    Hu3DModelCameraSet(obj->model[6], 2);
    obj->model[7] = ModelRead3(0x28000D, 0x4B9);
    Hu3DModelAttrChange(obj->model[7], 4, 4);
    Hu3DModelScaleSet(obj->model[7], 0.15625f, 0.15625f, 0.15625f);
    Hu3DModelCameraSet(obj->model[7], 2);
    obj->model[8] = Hu3DModelLink(obj->model[7]);
    Hu3DModelAttrChange(obj->model[8], 4, 4);
    Hu3DModelScaleSet(obj->model[8], 0.15625f, 0.15625f, 0.15625f);
    Hu3DModelCameraSet(obj->model[8], 2);
    Hu3DMotionAttrChange(obj->model[8], 2, 2);
    obj->model[9] = ModelRead3(0x28000D, 0x839);
    Hu3DModelAttrChange(obj->model[9], 4, 4);
    Hu3DModelScaleSet(obj->model[9], 0.15625f, 0.15625f, 0.15625f);
    Hu3DModelCameraSet(obj->model[9], 2);
    Hu3DMotionAttrChange(obj->model[9], 2, 2);
    obj->model[5] = ModelRead3(0x370003, 0x82D);
    Hu3DModelColorChangeInit(obj->model[5]);
    Hu3DModelCameraSet(obj->model[5], 1);
    Hu3DModelScaleSet(obj->model[5], 0.125f, 0.125f, 0.125f);
    obj->func = (void (*)(omObjData *))ridiculousRelay_DrawMain;
}

// Per-frame step of the stage object: draws the background and checks for a pause.
void ridiculousRelay_DrawMain(void) {
    ridiculousRelay_BackDraw();
    omPauseChk();
}

typedef struct {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s16 unk04;
    /* 0x06 */ char unk06[0x1E];
} RRSprSlot; // Size 0x24

extern Gfx *gMainGfxPos;
extern RRSprSlot *D_800CD1DC_main;
extern Gfx ridiculousRelay_BackInitDl[];
extern u8 ridiculousRelay_BackFrameToggle;

#define RR_RAW(pkt, a, b)       \
    {                           \
        Gfx *_g = (Gfx *)(pkt); \
        _g->words.w0 = (a);     \
        _g->words.w1 = (b);     \
    }

// Draws the scrolling background of both halves (j) in three layers (k), 40 pixels at a time.
// Each layer moves at its own speed. The front layer also draws the distance numbers.
void ridiculousRelay_BackDraw(void) {
    f32 scales[3] = { 0.25f, 0.5f, 0.8f };
    s32 frontPics[15] = { 3, 2, 3, 4, 3, 4, 3, 4, 3, 4, 3, 4, 3, 2, 3 };
    u8 pal256[6] = { 1, 1, 1, 1, 1, 1 };
    HuSprite *spr;
    HuSprite_Unk84_Unk00_Struct *tex;
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
    f32 scroll;
    s32 xl;
    s32 yl;
    s32 xh;
    s32 yh;
    s32 k;
    s32 j;
    s32 i;
    s32 m;
    s32 n;
    s32 pic;
    s16 *slots = ridiculousRelay_SprIds;
    s32 num;
    s32 screenOfs;

    gSPDisplayList(gMainGfxPos++, ridiculousRelay_BackInitDl);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    gDPSetRenderMode(gMainGfxPos++, 0x553048, 0);
    gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
    gDPSetBlendColor(gMainGfxPos++, 0x00, 0x00, 0x00, 0xE0);
    pic = 0;
    spr = HuSprGet(D_800CD1DC_main[slots[0]].unk04, 0);
    tex = &spr->unk_84->unk00[spr->unk_90];
    for (k = 0; k < 3; k++) {
        if (k == 0) {
            pic = 0;
            spr = HuSprGet(D_800CD1DC_main[slots[0]].unk04, 0);
            tex = &spr->unk_84->unk00[spr->unk_90];
            if (pal256[0] != 0) {
                gDPLoadTLUT_pal256(gMainGfxPos++, spr->unk_84->unk0C);
            } else {
                gDPLoadTLUT_pal16(gMainGfxPos++, 0, spr->unk_84->unk0C);
            }
        }
        if (k == 1) {
            for (j = 0; j < 2; j++) {
                for (i = 0; i < 15; i++) {
                    screenOfs = -ridiculousRelay_BackScroll[j] * scales[k] + (i - 1) * 320;
                    if (screenOfs <= -320 || screenOfs > 320) {
                        continue;
                    }
                    for (m = 0; m < 6; m++) {
                        y0 = (m % 3) * 40;
                        if ((m % 3) < 2) {
                            y1 = y0 + 41.0f;
                        } else {
                            y1 = y0 + 32.0f;
                        }
                        for (n = 0; n < 3; n++) {
                            if (j == 0) {
                                x0 = n * 40 + 31;
                            } else {
                                x0 = n * 40 + 120;
                            }
                            if (n == 2) {
                                x1 = x0 + (j == 0 ? 9.0f : 27.0f);
                            } else {
                                x1 = x0 + 41.0f;
                            }
                            xl = ((m < 3 ? y0 + 13.0f : y0 + 197.0f) + screenOfs) * 4.0f;
                            yl = x0 * 4.0f;
                            xh = ((m < 3 ? y1 + 13.0f : y1 + 197.0f) + screenOfs) * 4.0f;
                            yh = (s32)(x1 * 4.0f) - (j == 1 && n == 2) * 3;
                            if (xl >= 0x500 || yl >= 0x3C0 || xh < 0 || yh < 0) {
                                continue;
                            }
                            pic = (m < 3) ? 1 : 5;
                            spr = HuSprGet(D_800CD1DC_main[slots[pic]].unk04, 0);
                            tex = &spr->unk_84->unk00[spr->unk_90];
                            gDPLoadTLUT_pal256(gMainGfxPos++, spr->unk_84->unk0C);
                            gDPLoadTextureTile(gMainGfxPos++, tex->unk00, G_IM_FMT_CI, G_IM_SIZ_8b, 112, 0, (s32)y0, (s32)(x0 - 31.0f), (s32)y1, (s32)(x1 - 31.0f), 0,
                                               G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                            gSPScisTextureRectangle(gMainGfxPos++, xl, yl, xh, yh, 0, y0 * 32.0f, (x0 - 31.0f) * 32.0f, 1024, 1024);
                        }
                    }
                }
            }
        } else {
            for (j = 0; j < 2; j++) {
                for (i = 0; i < 15; i++) {
                    screenOfs = -ridiculousRelay_BackScroll[j] * scales[k] + (i - 1) * 320;
                    if (screenOfs <= -320 || screenOfs > 320) {
                        continue;
                    }
                    if (k != 0 && k != 1) {
                        if (k == 2) {
                            pic = frontPics[i];
                        } else {
                            pic = 0;
                        }
                        spr = HuSprGet(D_800CD1DC_main[slots[pic]].unk04, 0);
                        tex = &spr->unk_84->unk00[spr->unk_90];
                        if (pal256[pic] != 0) {
                            gDPLoadTLUT_pal256(gMainGfxPos++, spr->unk_84->unk0C);
                        } else {
                            gDPLoadTLUT_pal16(gMainGfxPos++, 0, spr->unk_84->unk0C);
                        }
                    }
                    for (m = 0; m < 8; m++) {
                        y0 = m * 40;
                        y1 = y0 + 40.0f + (f32)(m < 7 ? 1 : 0);
                        for (n = 0; n < 3; n++) {
                            x0 = (n + j * 3) * 40 + (k == 2 && n == 0 && j == 0) * 34;
                            x1 = x0 + 40.0f + (n == 2 ? (j == 0 ? 0.0 : -0.75) : 1.0);
                            xl = (y0 + screenOfs) * 4.0f;
                            yl = x0 * 4.0f;
                            xh = (y1 + screenOfs) * 4.0f;
                            yh = x1 * 4.0f;
                            if (xl >= 0x500 || yl >= 0x3C0 || xh < 0 || yh < 0) {
                                continue;
                            }
                            if (k == 2) {
                                x0 -= 34.0f;
                                x1 -= 34.0f;
                                gDPLoadTextureTile(gMainGfxPos++, tex->unk00, G_IM_FMT_CI, G_IM_SIZ_8b, 320, 0, (s32)y0, (s32)x0, (s32)y1, (s32)x1, 0,
                                                   G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                            } else if (pal256[pic] != 0) {
                                gDPLoadTextureTile(gMainGfxPos++, tex->unk00, G_IM_FMT_CI, G_IM_SIZ_8b, 320, 0, (s32)y0, (s32)x0, (s32)y1, (s32)x1, 0,
                                                   G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                            } else {
                                gDPLoadTextureTile_4b(gMainGfxPos++, tex->unk00, G_IM_FMT_CI, 320, 0, (s32)y0, (s32)x0, (s32)y1, (s32)x1, 0,
                                                      G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                            }
                            gSPScisTextureRectangle(gMainGfxPos++, xl, yl, xh, yh, 0, y0 * 32.0f, x0 * 32.0f, 1024, 1024);
                        }
                    }
                    if (k == 2) {
                        num = (i - 1) * 50;
                        if (num >= 50 && num <= 550) {
                            for (m = 0; m < 3; m++) {
                                s16 xs[4] = { 0x9F, 0x9F, 0x87, 0x87 };
                                s16 ys[4] = { 0x2F, 0x93, 0x2F, 0x93 };
                                s16 x;
                                s16 y;

                                if (num == 50 && m == 0) {
                                    continue;
                                }
                                spr = HuSprGet(D_800CD1DC_main[ridiculousRelay_SprIds[(m == 0) ? num / 100 + 17 : (m == 1) ? num / 10 % 10 + 17
                                                                                                                                : 17]]
                                                   .unk04,
                                               0);
                                tex = &spr->unk_84->unk00[spr->unk_90];
                                gDPLoadTLUT_pal16(gMainGfxPos++, 0, spr->unk_84->unk0C);
                                gDPLoadTextureTile_4b(gMainGfxPos++, tex->unk00, G_IM_FMT_CI, 10, 0, 0, 0, 10, 14, 0,
                                                      G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                                x = xs[(num / 100 * 100 == num - 50) ? j + 2 : j];
                                y = ys[(num / 100 * 100 == num - 50) ? j + 2 : j];
                                xl = (x + screenOfs + m * 8 - ((num == 50) ? 4 : 0)) * 4;
                                yl = y * 4;
                                xh = (x + 10 + screenOfs + m * 8 - ((num == 50) ? 4 : 0)) * 4;
                                yh = (y + 14) * 4;
                                gSPScisTextureRectangle(gMainGfxPos++, xl, yl, xh, yh, 0, 0, 0, 1024, 1024);
                            }
                        }
                    }
                }
            }
        }
    }
    for (j = 0; j < 1; j++) {
        gDPPipeSync(gMainGfxPos++);
        if (j == 0) {
            gDPSetRenderMode(gMainGfxPos++, 0x553048, 0);
            gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
            gDPSetBlendColor(gMainGfxPos++, 0x00, 0x00, 0x00, 0x80);
        } else {
            gDPSetRenderMode(gMainGfxPos++, 0x5041C8, 0);
            gDPSetAlphaCompare(gMainGfxPos++, G_AC_NONE);
            gDPSetBlendColor(gMainGfxPos++, 0x00, 0x00, 0x00, 0xE0);
            gDPSetPrimColor(gMainGfxPos++, 0, 0, 0x00, 0x00, 0x00, 0xA0);
            RR_RAW(gMainGfxPos++, 0xFCFF97FF, 0xFF2CFE7F);
        }
        spr = HuSprGet(D_800CD1DC_main[ridiculousRelay_SprIds[(j == 0) ? 6 : 7]].unk04, 0);
        tex = &spr->unk_84->unk00[spr->unk_90];
        gDPLoadTLUT_pal16(gMainGfxPos++, 0, spr->unk_84->unk0C);
        for (i = 0; i < 2; i++) {
            scroll = ridiculousRelay_BackScroll[j] + ridiculousRelay_SkyScroll + 640.0f;
            screenOfs = -(scroll - (s32)(scroll / 320.0f) * 320) + i * 320;
            for (m = 0; m < 8; m++) {
                f32 v;

                y0 = m * 40;
                y1 = y0 + 40.0f + (m < 7 ? 1.0f : 0.0f);
                x1 = j * 10 + 26;
                v = 0.0f;
                xl = (y0 + screenOfs) * 4.0f;
                yl = (j * 125 + 115 - (j * 10 + 26)) * 4;
                xh = (y1 + screenOfs) * 4.0f - 1.0f;
                yh = (j * 125 + 115) * 4;
                if (xl >= 0x500 || xh < 0) {
                    continue;
                }
                gDPLoadTextureTile_4b(gMainGfxPos++, tex->unk00, G_IM_FMT_CI, 320, 0, (s32)y0, 0, (s32)y1, (s32)x1, 0,
                                      G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gSPScisTextureRectangle(gMainGfxPos++, xl, yl, xh, yh, 0, y0 * 32.0f, v * 32.0f, 1024, 1024);
            }
        }
    }
}

// Draws what lies on top of the models, once per frame: a see-through strip of ground, the
// markers of the lower half, the strip between the two halves, and the progress bar, where
// each runner's face moves along by ridiculousRelay_Progress.
void ridiculousRelay_BackGfxDraw(Gfx **unusedGfxp, s32 unused1, s32 unused2) {
    HuSprite *spr;
    HuSprite_Unk84_Unk00_Struct *tex;
    f32 x1;
    f32 x0;
    f32 scroll;
    f32 y;
    f32 h;
    s32 ofs;
    s32 w;
    s32 hh;
    s32 sw;
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    ridiculousRelay_BackFrameToggle = (ridiculousRelay_BackFrameToggle == 0);
    if (ridiculousRelay_BackFrameToggle != 0) {
        return;
    }
    gSPDisplayList(gMainGfxPos++, ridiculousRelay_BackInitDl);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    for (i = 1; i < 2; i++) {
        gDPPipeSync(gMainGfxPos++);
        if (i == 0) {
            gDPSetRenderMode(gMainGfxPos++, 0x553048, 0);
            gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
            gDPSetBlendColor(gMainGfxPos++, 0x00, 0x00, 0x00, 0x80);
        } else {
            gDPSetRenderMode(gMainGfxPos++, 0x5041C8, 0);
            gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
            gDPSetBlendColor(gMainGfxPos++, 0x00, 0x00, 0x00, 0x80);
            gDPSetPrimColor(gMainGfxPos++, 0, 0, 0x00, 0x00, 0x00, 0xA0);
            RR_RAW(gMainGfxPos++, 0xFCFF97FF, 0xFF2CFE7F);
        }
        spr = HuSprGet(D_800CD1DC_main[ridiculousRelay_SprIds[i == 0 ? 6 : 7]].unk04, 0);
        tex = &spr->unk_84->unk00[spr->unk_90];
        gDPLoadTLUT_pal16(gMainGfxPos++, 0, spr->unk_84->unk0C);
        for (k = 0; k < 2; k++) {
            scroll = ridiculousRelay_CloudPhase * 16.0f + ridiculousRelay_BackScroll[i] + 640.0f;
            ofs = -(scroll - (s32)(scroll / 320.0f) * 320) + k * 320;
            for (j = 0; j < 8; j++) {
                s32 xl, yl, xh, yh;
                f32 v;

                x0 = j * 40;
                x1 = x0 + 40.0f + (j < 7 ? 1 : 0);
                h = i * 10 + 26;
                v = 0.0f;
                xl = (x0 + ofs) * 4.0f;
                yl = (((ridiculousRelay_WaveBob * -16.0f + 120.0f) * i + 120.0f) - h) * 4.0f;
                xh = (x1 + ofs) * 4.0f - 1.0f;
                yh = ((ridiculousRelay_WaveBob * -16.0f + 240.0f) * i + 120.0f) * 4.0f;
                if (xl >= 0x500 || xh < 0) {
                    continue;
                }
                {
                    gDPLoadTextureTile_4b(gMainGfxPos++, tex->unk00, G_IM_FMT_CI, 320, 32, (s32)x0, 0, (s32)x1, (s32)h, 0,
                                          G_TX_NOMIRROR | G_TX_WRAP, G_TX_MIRROR, G_TX_NOMASK, 5, G_TX_NOLOD, G_TX_NOLOD);
                    gSPScisTextureRectangle(gMainGfxPos++, xl, yl, xh, yh, 0, x0 * 32.0f, v * 32.0f, 1024, 1024);
                }
            }
        }
    }
    RR_RAW(gMainGfxPos++, 0xFCFFFFFF, 0xFFFCF279);
    gDPSetRenderMode(gMainGfxPos++, 0x553048, 0);
    gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
    gDPSetBlendColor(gMainGfxPos++, 0x00, 0x00, 0x00, 0xE0);
    for (i = 0; i < 8; i++) {
        f32 xoff[8] = { 40.0f, -40.0f, 40.0f, -40.0f, 40.0f, -40.0f, 0.0f, 0.0f };
        f32 scale[8] = { 0.75f, 0.75f, 0.75f, 0.75f, 0.75f, 0.75f, 0.75f, 0.75f };
        s32 xl, yl, xh, yh, dsdx, dtdy;

        if (ridiculousRelay_MarkerX[i < 7 ? i : 6] == 0.0f) {
            continue;
        }
        w = (i == 7) ? 20 : 50;
        hh = (i == 7) ? 22 : 50;
        sw = (i >= 2 && i < 6) ? 80 : w;
        if (i == 7) {
            scale[7] = sindf((ridiculousRelay_FrameCount % 12) / 12.0 * 360.0) * 0.125 + 0.8125;
        }
        x0 = ridiculousRelay_MarkerX[i < 7 ? i : 6] + xoff[i] - (f32)(sw / 2) * scale[i];
        x1 = ridiculousRelay_MarkerX[i < 7 ? i : 6] + xoff[i] + (f32)(sw / 2) * scale[i];
        if (x0 > 320.0f || x1 < 0.0f) {
            continue;
        }
        spr = HuSprGet(D_800CD1DC_main[ridiculousRelay_SprIds[i + 23]].unk04, 0);
        tex = &spr->unk_84->unk00[spr->unk_90];
        if (i < 2 || i >= 6) {
            gDPLoadTextureTile_4b(gMainGfxPos++, tex->unk00, G_IM_FMT_CI, w, hh, 0, 0, w, hh, 0,
                                  G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gDPLoadTLUT_pal16(gMainGfxPos++, 0, spr->unk_84->unk0C);
            if (i >= 6) {
                y = sindf((ridiculousRelay_FrameCount % 30) / 30.0 * 360.0) * 4.0f + 159.0f;
            } else {
                y = 159.0f;
            }
            xl = x0 * 4.0f;
            yl = (y - (f32)(hh / 2) * scale[i] - (i == 7 ? 3 : 0)) * 4.0f;
            xh = x1 * 4.0f;
            yh = (y + (f32)(hh / 2) * scale[i] - (i == 7 ? 3 : 0)) * 4.0f - 3.0f;
            dsdx = w * 4.0 / (xh - xl) * 1024.0;
            dtdy = hh * 4.0 / (yh - yl) * 1024.0;
            gSPScisTextureRectangle(gMainGfxPos++, xl, yl, xh, yh, 0, 0, 0, dsdx, dtdy);
        } else {
            for (m = 0; m < 3; m++) {
                y = (m == 0) ? 0.0f : (m == 1) ? 17.0f
                                               : 34.0f;
                h = (m == 0) ? 19.0f : (m == 1) ? 36.0f
                                                : 49.0f;
                gDPLoadTextureTile(gMainGfxPos++, tex->unk00, G_IM_FMT_CI, G_IM_SIZ_8b, 80, 50, 0, (s32)y, 80, (s32)h, 0,
                                   G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gDPLoadTLUT_pal256(gMainGfxPos++, spr->unk_84->unk0C);
                xl = x0 * 4.0f;
                yl = (y * scale[i] + 134.0f + (1.0f - scale[i]) * 25.0f) * 4.0f;
                xh = x1 * 4.0f;
                yh = (h * scale[i] + 134.0f + (1.0f - scale[i]) * 25.0f) * 4.0f;
                dsdx = 320.0 / (xh - xl) * 1024.0;
                dtdy = (h - y) * 4.0 / (yh - yl) * 1024.0;
                yh -= 3;
                gSPScisTextureRectangle(gMainGfxPos++, xl, yl, xh, yh, 0, 0, (s32)(y * 32.0f), dsdx, dtdy);
            }
        }
    }
    spr = HuSprGet(D_800CD1DC_main[ridiculousRelay_SprIds[8]].unk04, 0);
    tex = &spr->unk_84->unk00[spr->unk_90];
    gDPLoadTLUT_pal256(gMainGfxPos++, spr->unk_84->unk0C);
    gDPSetRenderMode(gMainGfxPos++, 0x552048, 0);
    gDPSetAlphaCompare(gMainGfxPos++, G_AC_NONE);
    gDPSetBlendColor(gMainGfxPos++, 0x00, 0x00, 0x00, 0x00);
    for (j = 0; j < 6; j++) {
        gDPLoadTextureTile(gMainGfxPos++, tex->unk00, G_IM_FMT_CI, G_IM_SIZ_8b, 320, 28, j * 59, 0, j * 59 + 60, 28, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        x0 = j * 59;
        x1 = j * 59 + 60;
        x1 = (x1 > 320.0f) ? 320.0f : x1;
        gDPLoadTLUT_pal16(gMainGfxPos++, 0, spr->unk_84->unk0C);
        gSPScisTextureRectangle(gMainGfxPos++, (s32)(x0 * 4.0f), 106 * 4, (s32)(x1 * 4.0f), 134 * 4, 0, (s32)(x0 * 32.0f), 0, 1024, 1024);
    }
    RR_RAW(gMainGfxPos++, 0xFCFFFFFF, 0xFFFCF279);
    gDPSetRenderMode(gMainGfxPos++, 0x5041C8, 0);
    gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
    gDPSetBlendColor(gMainGfxPos++, 0x00, 0x00, 0x00, 0xE0);
    for (i = 0; i < 4; i++) {
        spr = HuSprGet(D_800CD1DC_main[ridiculousRelay_SprIds[9 + ridiculousRelay_Runner[i]->chr]].unk04, 0);
        tex = &spr->unk_84->unk00[spr->unk_90];
        if (ridiculousRelay_Runner[i]->chr == 7) {
            gDPLoadTLUT_pal256(gMainGfxPos++, spr->unk_84->unk0C);
        } else {
            gDPLoadTLUT_pal16(gMainGfxPos++, 0, spr->unk_84->unk0C);
        }
        if (ridiculousRelay_Runner[i]->chr == 7) {
            gDPLoadTextureTile(gMainGfxPos++, tex->unk00, G_IM_FMT_CI, G_IM_SIZ_8b, 18, 18, 0, 0, 18, 18, 0,
                               G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        } else {
            gDPLoadTextureTile_4b(gMainGfxPos++, tex->unk00, G_IM_FMT_CI, 18, 18, 0, 0, 18, 18, 0,
                                  G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        }
        switch (i) {
            case 0:
                x0 = ridiculousRelay_Progress[0] * 255.0f + 24.0f;
                break;
            case 1:
                x0 = ridiculousRelay_Progress[1] * 79.0f + 24.0f;
                break;
            case 2:
                x0 = ridiculousRelay_Progress[2] * 61.0f + 120.0f;
                break;
            case 3:
                x0 = ridiculousRelay_Progress[3] * 79.0f + 200.0f;
                break;
        }
        y = (i > 0) ? 120.0f : 102.0f;
        gSPScisTextureRectangle(gMainGfxPos++, (s32)x0 * 4, (s32)(y * 4.0f), ((s32)x0 + 18) * 4, (s32)((y + 18.0f) * 4.0f), 0, 0, 0, 1024, 1024);
    }
    gDPPipeSync(gMainGfxPos++);
    gDPSetBlendColor(gMainGfxPos++, 0xFF, 0xFF, 0xFF, 0x00);
    gDPPipeSync(gMainGfxPos++);
}

// Create the solo racer; its object also runs the race.
void ridiculousRelay_Runner0Init(omObjData *obj) {
    ridiculousRelay_RunnerCreate(obj, 0);
    obj->func = ridiculousRelay_RaceMain;
}

// Create the team's first runner.
void ridiculousRelay_Runner1Init(omObjData *obj) {
    ridiculousRelay_RunnerCreate(obj, 1);
    obj->func = NULL;
}

// Create the team's second runner.
void ridiculousRelay_Runner2Init(omObjData *obj) {
    ridiculousRelay_RunnerCreate(obj, 2);
    obj->func = NULL;
}

// Create the team's third runner.
void ridiculousRelay_Runner3Init(omObjData *obj) {
    ridiculousRelay_RunnerCreate(obj, 3);
    obj->func = NULL;
}

void Hu3DModelHookSet(s16, s16, char *);

// Load a runner's character model and motions.
void ridiculousRelay_RunnerCreate(omObjData *obj, s8 runnerNo) {
    s32 modelDirs[8] = { 2, 3, 7, 4, 5, 6, 8, 9 };
    s32 modelFiles[8] = { 0xA2, 0xA2, 0xA2, 0xA2, 0xA2, 0xA2, 0xA2, 3 };
    s32 itemFiles[4] = { 0, 1, 3, 5 };
    u16 chr = (s8)ridiculousRelay_Runner[runnerNo]->chr;

    ridiculousRelay_Runner[runnerNo]->winMotion = (rand8() & 1) ? 0x2F : 0x30;
    obj->model[0] = ModelRead3((modelDirs[chr] << 16) | modelFiles[chr], 0x4B9);
    switch (runnerNo) {
        case 0:
        case 3:
            MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
            MotionRead(obj, 1, HuCharDataIdGet(chr, (runnerNo != 0) ? 0x7D : 0x7C));
            MotionRead(obj, 3, HuCharDataIdGet(chr, ridiculousRelay_Runner[runnerNo]->winMotion));
            MotionRead(obj, 4, HuCharDataIdGet(chr, 0x3A));
            MotionRead(obj, 5, HuCharDataIdGet(chr, 4));
            MotionRead(obj, 6, HuCharDataIdGet(chr, 0x1F));
            if (runnerNo == 3) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
            }
            Hu3DMotionAttrChange(obj->model[0], 1, 1);
            break;
        case 1:
            MotionRead(obj, 1, HuCharDataIdGet(chr, 0x7E));
            obj->model[2] = ModelRead3(0x280002, 0x4B9);
            Hu3DModelScaleSet(obj->model[2], 0.15625f, 0.15625f, 0.15625f);
            Hu3DModelCameraSet(obj->model[2], (runnerNo == 0) ? 1 : 2);
            Hu3DModelHookSet(obj->model[2], obj->model[0], "item_hook");
            Hu3DModelAttrChange(obj->model[2], 0x4000, 0x4000);
            break;
        case 2:
            MotionRead(obj, 1, HuCharDataIdGet(chr, 0x7F));
            MotionRead(obj, 2, HuCharDataIdGet(chr, 0x80));
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            obj->model[2] = ModelRead3(0x280004, 0x4B9);
            Hu3DModelScaleSet(obj->model[2], 0.15625f, 0.15625f, 0.15625f);
            Hu3DMotionAttrChange(obj->model[2], 1, 1);
            Hu3DModelCameraSet(obj->model[2], (runnerNo == 0) ? 1 : 2);
            break;
    }
    ridiculousRelay_Runner[runnerNo]->winMotion |= modelDirs[chr] << 16;
    omSetSca(obj, 0.15625f, 0.15625f, 0.15625f);
    Hu3DMotionCopy(obj->model[0], obj->motion[1]);
    Hu3DModelObjAllAttrChange(obj->model[0], 0x600, 0x400);
    Hu3DModelCameraSet(obj->model[0], (runnerNo != 0) ? 2 : 1);
    obj->model[1] = ModelRead3(itemFiles[runnerNo] | 0x280000, 0x4B9);
    Hu3DModelScaleSet(obj->model[1], 0.15625f, 0.15625f, 0.15625f);
    Hu3DModelCameraSet(obj->model[1], (runnerNo == 0) ? 1 : 2);
    if (runnerNo == 2) {
        MotionRead(obj, 7, 0x280007);
        MotionRead(obj, 8, 0x280008);
        MotionRead(obj, 9, 0x280009);
        MotionRead(obj, 10, 0x28000A);
        MotionRead(obj, 11, 0x28000B);
    }
}

// Screen X of a world X position in the lower view.
f32 ridiculousRelay_ScreenXGet(f32 x) {
    Vec in;
    f32 out[2];

    in.x = x;
    in.y = 0.0f;
    in.z = 0.0f;
    Hu3DCam3DToViewport(1, &in, out);
    return out[0];
}

extern u32 ridiculousRelay_RaceTime;
extern u32 ridiculousRelay_FinishStep[];
extern u8 ridiculousRelay_Leg;
extern u16 ridiculousRelay_ObstacleHitTime[18];
extern f32 ridiculousRelay_PrevCamX[2];
extern u16 ridiculousRelay_CamCatchUpTime;
extern f32 ridiculousRelay_Distance[4];
extern f32 ridiculousRelay_SoloHeight[4];
extern f32 ridiculousRelay_Speed[4];
extern f32 ridiculousRelay_SoloClimbSpeed[4];
extern s16 ridiculousRelay_PedalSide[];
extern s16 ridiculousRelay_ThrowStep[];
extern s16 ridiculousRelay_BoostTilt[];
// HitTime: [0] the solo racer's hit animation, [1] the first leg's pedaling animation.
// AnimTime: [0] the second leg's push animation, [1] the last leg's animation frame (x100).
extern s16 ridiculousRelay_HitTime[2];
extern s16 ridiculousRelay_AnimTime[2];
extern u32 ridiculousRelay_HandOffTime[2];
extern u8 ridiculousRelay_CpuLane;
extern f32 ridiculousRelay_CpuLaneRoom;
extern u8 ridiculousRelay_CpuPressDelay[3];
extern u8 ridiculousRelay_PrevPose;
extern u8 ridiculousRelay_Pose;
extern u8 ridiculousRelay_PoseTime;
extern u8 ridiculousRelay_PoseLength;
extern f32 ridiculousRelay_FlameSize;
extern u8 ridiculousRelay_StunTime;
extern f32 ridiculousRelay_SpeedAtHit;
extern f32 ridiculousRelay_EnemyX[2];
extern f32 ridiculousRelay_EnemyY[2];
extern f32 ridiculousRelay_EnemySpeed[2];
extern u16 ridiculousRelay_EnemyDelay[2];
extern u8 ridiculousRelay_EffectTime[2];
extern u32 ridiculousRelay_FinishTime[4];
extern u8 ridiculousRelay_HitByEnemy;
extern f32 ridiculousRelay_CamLead;
extern f32 ridiculousRelay_CamSpeed;
extern f32 ridiculousRelay_DropX[18];
extern f32 ridiculousRelay_DropY[18];
extern f32 ridiculousRelay_DropVelX[18];
extern f32 ridiculousRelay_DropVelY[18];
extern f32 ridiculousRelay_SoloEndX;
extern f32 ridiculousRelay_SoloEndY;
extern f32 ridiculousRelay_SoloEndVelX;
extern f32 ridiculousRelay_SoloEndVelY;
extern f32 ridiculousRelay_SoloEndRot;
extern f32 ridiculousRelay_TeamEndX;
extern f32 ridiculousRelay_TeamEndY;
extern f32 ridiculousRelay_TeamEndVelX;
extern f32 ridiculousRelay_TeamEndVelY;
extern f32 ridiculousRelay_TeamEndRot;
extern s32 ridiculousRelay_EngineSeId;
void HuAudFXPanSet(s16, s16);
s16 ridiculousRelay_SePlay(s16 seNo);
s16 ridiculousRelay_CharSePlay(s16 seNo, s16 player);
#define RR_DAMP(r) ((r) < -10.0f ? (r) + 9.0f - (r) * 0.1 : ((r) > 10.0f ? (r) - 9.0f - (r) * 0.1 : 0.0f))
#define RR_SC 0.0289351851851851853 // speed to distance per frame
// The race itself; attached to the first runner's object.
void ridiculousRelay_RaceMain(omObjData *obj) {
    f32 obstacleX[18] = { 0.0f, 32.0f, 64.0f, 96.0f, 128.0f, 128.0f, 160.0f, 192.0f, 224.0f, 256.0f, 288.0f, 320.0f, 352.0f, 384.0f, 384.0f, 416.0f, 448.0f, 480.0f };
    f32 obstacleLane[18] = { 0.0f, 1.0f, -1.0f, 0.0f, 1.0f, -1.0f, 1.0f, 0.0f, -1.0f, 1.0f, -1.0f, 1.0f, 0.0f, 1.0f, -1.0f, -1.0f, 0.0f, 1.0f };
    f32 shownX[5];
    f32 shownY[5];
    u8 shownNo[5];
    f32 prevCam[2] = { CenterM[0].x, CenterM[1].x };
    int shownNum = 0;
    s16 cpuDelays[9][4] = {
        { 4, 3, 3, 2 },
        { 12, 10, 9, 8 },
        { 3, 2, 2, 2 },
        { 2, 3, 2, 2 },
        { 6, 7, 6, 6 },
        { 3, 5, 4, 3 },
        { 0, 0, 0, 0 },
        { 10, 15, 30, 40 },
        { 0, 0, 0, 0 },
    };
    f32 poseOfs[5] = { 0.0f, 27.0f, 54.0f, 81.0f, 54.0f };
    f32 bob[3];
    u8 mode;

    int i;
    int j;
    int k;
    omObjData *o;
    RelayTeamEntry *runner;
    f32 stickX;
    f32 stickY;

    // mode: 1 racing, 2 before the start (the runners idle), 0 otherwise.
    mode = ((ridiculousRelay_State == RR_STATE_START && ridiculousRelay_StateTime >= 63) || ridiculousRelay_State == RR_STATE_RACE) ? 1 : ((ridiculousRelay_State == RR_STATE_START && ridiculousRelay_StateTime < 63) || ridiculousRelay_State == RR_STATE_INTRO) ? 2
                                                                                                                                                                                                                                            : 0;
    for (i = 0; i < 7; i++) {
        ridiculousRelay_MarkerX[i] = 0.0f;
    }
    ridiculousRelay_CloudPhase = ridiculousRelay_RaceTime % 1200 / 1200.0 * 20.0;
    ridiculousRelay_WaveBob = sindf(ridiculousRelay_RaceTime * 4) * 0.2;
    bob[0] = sindf(ridiculousRelay_RaceTime % 60 * 6) * 20.0f;
    bob[1] = sindf(ridiculousRelay_RaceTime % 60 * 6 + 120) * 20.0f;
    bob[2] = sindf(ridiculousRelay_RaceTime % 60 * 6 + 240) * 20.0f;

    // Show the obstacles that are on screen in the upper view, with up to five sprites.
    for (i = 0; i < 18; i++) {
        f32 x = 2.0 * (obstacleX[i] + 60.0f) * 100.0 / 4.0 * 0.125;

        if (CenterM[0].x - 137.5 < x && x < CenterM[0].x + 137.5) {
            if (shownNum >= 5) {
                break;
            }
            shownNo[shownNum] = i;
            shownX[shownNum] = x;
            shownY[shownNum] = (obstacleLane[i] * 200.0 + bob[i % 3] + ridiculousRelay_ObstacleHitTime[i] * 10.5) * 0.125;
            Hu3DModelPosSet(ridiculousRelay_StageObj->model[shownNum + 12], shownX[shownNum], shownY[shownNum], -250.0f);
            Hu3DModelPosSet(ridiculousRelay_StageObj->model[shownNum + 12], shownX[shownNum], shownY[shownNum], 0.0f);
            Hu3DModelAttrChange(ridiculousRelay_StageObj->model[shownNum + 12], 4, 0);
            shownNum++;
        }
    }
    for (i = shownNum; i < 5; i++) {
        Hu3DModelAttrChange(ridiculousRelay_StageObj->model[i + 12], 4, 4);
    }

    // The two flying enemies. Each comes back after a delay, at a random height. While the solo
    // racer is ahead of the team, it is aimed instead at the lane with the most room before an
    // obstacle, favoring the racer's own lane.
    for (j = 0; j < 2; j++) {
        int y;
        if (ridiculousRelay_EnemyX[j] <= -1000.0f) {
            y = ridiculousRelay_EnemyDelay[j];

            if (y != 0 && ridiculousRelay_State == RR_STATE_RACE && ridiculousRelay_Distance[0] >= 50.0 && ridiculousRelay_Distance[0] < 1775.0) {
                ridiculousRelay_EnemyDelay[j] = y - 1;
            }
        }
        if (ridiculousRelay_EnemyX[j] <= -1000.0f && ridiculousRelay_EnemyDelay[j] == 0 && ridiculousRelay_State == RR_STATE_RACE && ridiculousRelay_Distance[0] >= 50.0 && ridiculousRelay_Distance[0] < 1775.0) {

            ridiculousRelay_EnemyX[j] = CenterM[0].x + 125.0;
            HuAudFXPlay(0x332);
            i = (u8)(rand8() % 9);
            if (ridiculousRelay_State == RR_STATE_RACE && ridiculousRelay_Distance[0] > ridiculousRelay_Distance[ridiculousRelay_Leg + 1]) {
                f32 near[3] = { 16382.0f, 16382.0f, 16382.0f };
                float best = 0.0f;
                int start = (u8)(rand8() % 3);
                y = (*ridiculousRelay_RunnerObj)->trans.y / 0.125 + 125.0;

                y = (y >= 100) ? 2 : (y > -100);
                for (i = 0; i < shownNum; i++) {
                    k = (s32)obstacleLane[shownNo[i]] + 1;

                    if (ridiculousRelay_ObstacleHitTime[shownNo[i]] == 0 && ridiculousRelay_RunnerObj[0]->trans.x < shownX[i] + 12.5) {
                        near[k] = (near[k] > shownX[i] + 100.0f - ridiculousRelay_RunnerObj[0]->trans.x) ? shownX[i] + 100.0f - ridiculousRelay_RunnerObj[0]->trans.x : near[k];
                    }
                }
                for (i = 0, k = 0; i < 3; i++) {
                    if (near[(i + start) % 3] + ((y == (i + start) % 3) ? 1.0f : 0.0f) > best) {
                        k = (i + start) % 3;
                        best = near[(i + start) % 3] + ((y == (i + start) % 3) ? 1.0f : 0.0f);
                    }
                }
                if (near[0] != 16382.0f || near[1] != 16382.0f || near[2] != 16382.0f) {
                    i = k * 3 + (u8)(rand8() % 3);
                } else {
                    i = (u8)(rand8() % 9);
                }
            }
            ridiculousRelay_EnemyY[j] = ((i / 3 - 1) * 200 + (i % 3 - 1) * 40) * 0.125;
        }
        ridiculousRelay_EnemyX[j] -= ridiculousRelay_EnemySpeed[j] * RR_SC;
        if (ridiculousRelay_EnemyX[j] <= CenterM[0].x - 137.5 && ridiculousRelay_EnemyX[j] > -1000.0f) {
            ridiculousRelay_EnemyX[j] = -1000.0f;
            ridiculousRelay_EnemyDelay[j] = (ridiculousRelay_Distance[0] < 250.0) ? 20 : (ridiculousRelay_Distance[0] > 1250.0) ? 0
                                                                                                                                       : (s32)((1250.0 - ridiculousRelay_Distance[0]) / 1000.0 * 20.0);
        }
        if (ridiculousRelay_EnemyX[j] <= -1000.0f) {
            Hu3DModelAttrChange(ridiculousRelay_StageObj->model[j + 10], 4, 4);
        } else {
            Hu3DModelPosSet(ridiculousRelay_StageObj->model[j + 10], ridiculousRelay_EnemyX[j], ridiculousRelay_EnemyY[j], 0.0f);
            Hu3DModelAttrChange(ridiculousRelay_StageObj->model[j + 10], 4, 0);
        }
    }

    // The solo racer: the stick sets speed (X) and height (Y).
    o = ridiculousRelay_RunnerObj[0];
    runner = ridiculousRelay_Runner[0];
    ridiculousRelay_FinishStep[0] += (ridiculousRelay_FinishStep[0] != 0 && ridiculousRelay_FinishStep[0] != 99 && ridiculousRelay_FinishStep[0] != 199 && ridiculousRelay_FinishStep[0] != 299);
    if (ridiculousRelay_FinishStep[0] != 0 && ridiculousRelay_FinishStep[0] < 100 && ridiculousRelay_Distance[0] > 1900.0) {
        ridiculousRelay_FinishStep[0] = 100;
        Hu3DModelPosSet(ridiculousRelay_StageObj->model[4], o->trans.x + 12.5, o->trans.y - 3.125, o->trans.z);
        Hu3DModelAttrChange(ridiculousRelay_StageObj->model[4], 4, 0);
        Hu3DModelAttrChange(o->model[1], 4, 4);
    }
    if (ridiculousRelay_FinishStep[0] >= 100) {
        Hu3DModelAttrChange(o->model[0], 4, 0);
        if (ridiculousRelay_FinishStep[0] == 100) {
            ridiculousRelay_SoloEndX = o->trans.x;
            ridiculousRelay_SoloEndY = o->trans.y;
            ridiculousRelay_SoloEndVelY = 0.0f;
            ridiculousRelay_SoloEndRot = 90.0f;
            ridiculousRelay_SoloEndVelX = 2.0 * (ridiculousRelay_Speed[0] * RR_SC);
            Hu3DMotionCopy(o->model[0], o->motion[5]);
            Hu3DMotionAttrChange(o->model[0], 2, 0);
            Hu3DMotionTimeSet(o->model[0], 14.0f);
        }
        if (ridiculousRelay_FinishStep[0] == 203) {
            Hu3DMotionShiftSet(o->model[0], HmfModelData[o->motion[0]].unk02, 0, 30, 2);
        }
        if (ridiculousRelay_FinishStep[0] < 200) {
            ridiculousRelay_SoloEndX += ridiculousRelay_SoloEndVelX;
            ridiculousRelay_SoloEndY += ridiculousRelay_SoloEndVelY;
            ridiculousRelay_SoloEndVelY -= 0.8125;
            if (ridiculousRelay_SoloEndY <= -20.0) {
                ridiculousRelay_SoloEndY = -20.0f;
                ridiculousRelay_FinishStep[0] = 200;
                Hu3DMotionShiftSet(o->model[0], HmfModelData[o->motion[6]].unk02, 10, 4, 0);
            }
        } else if (ridiculousRelay_FinishStep[0] >= 215 && ridiculousRelay_WinTeam == 0) {
            ridiculousRelay_SoloEndRot = RR_DAMP(ridiculousRelay_SoloEndRot);
        } else if (ridiculousRelay_FinishStep[0] >= 215) {
            if (ridiculousRelay_State == RR_STATE_CELEBRATE && ((ridiculousRelay_StateTime > 30 && ridiculousRelay_StateTime < 120 && ridiculousRelay_FinishStep[0] == 215) || (ridiculousRelay_StateTime == 30 && ridiculousRelay_StateTime < 120 && ridiculousRelay_FinishStep[0] >= 215))) {
                ridiculousRelay_FinishStep[0] = 300;
                Hu3DMotionCopy(o->model[0], o->motion[4]);
                Hu3DMotionAttrChange(o->model[0], 3, 0);
            }
            if (ridiculousRelay_FinishStep[0] >= 300) {
                ridiculousRelay_SoloEndRot = RR_DAMP(ridiculousRelay_SoloEndRot);
            }
        }
        omSetTra(o, ridiculousRelay_SoloEndX, ridiculousRelay_SoloEndY, 0.0f);
        omSetRot(o, 0.0f, ridiculousRelay_SoloEndRot, 0.0f);
    } else {
        stickX = (mode == 1 && runner->cpuLevel == -1) ? D_800CBB6E_main[runner->pad] : 0.0f;
        stickY = (mode == 1 && runner->cpuLevel == -1) ? D_800D20A1_main[runner->pad] : 0.0f;
        if (ridiculousRelay_FinishStep[0] != 0) {
            stickX = 0.0f;
            stickY = (ridiculousRelay_SoloHeight[0] < -135.0f) ? 60.0f : 0.0f;
        } else {
            if (mode == 1 && runner->cpuLevel != -1) {
                f32 spd[4] = { 35.0f, 39.0f, 42.0f, 46.0f };
                f32 near[3] = { ridiculousRelay_CpuLaneRoom, ridiculousRelay_CpuLaneRoom, ridiculousRelay_CpuLaneRoom };
                float best = 0.0f;

                i = spd[runner->cpuLevel];
                if (ridiculousRelay_Speed[0] < i - 1) {
                    stickX = 50.0f;
                } else if (i + 1 < ridiculousRelay_Speed[0]) {
                    stickX = -50.0f;
                } else {
                    stickX = (ridiculousRelay_Speed[0] - i) * -50.0f;
                }
                stickX = (stickX < 0.0f) ? 0.0f : stickX;
                for (i = 0; i < shownNum; i++) {
                    k = (s32)obstacleLane[shownNo[i]] + 1;

                    if (ridiculousRelay_ObstacleHitTime[shownNo[i]] == 0 && o->trans.x < shownX[i] + 12.5) {
                        near[k] = (near[k] > shownX[i] + 100.0f - o->trans.x) ? shownX[i] + 100.0f - o->trans.x : near[k];
                    }
                }
                for (j = 0; j < 2; j++) {
                    f32 rng[4] = { 100.0f, 115.0f, 130.0f, 150.0f };
                    f32 ex;
                    f32 px;
                    f32 dx;
                    f32 tt;

                    if (ridiculousRelay_EnemyY[j] < -12.5) {
                        k = 0;
                    } else if (ridiculousRelay_EnemyY[j] < 12.5) {
                        k = 1;
                    } else {
                        k = 2;
                    }
                    ex = ridiculousRelay_EnemyX[j];
                    px = o->trans.x;
                    dx = ex - px;
                    tt = dx / ((ridiculousRelay_Speed[0] + ridiculousRelay_EnemySpeed[j]) * RR_SC);
                    tt = tt * -ridiculousRelay_EnemySpeed[j] * RR_SC;
                    if (!(tt < 0.0f && px < tt + ex + 12.5 && dx < rng[runner->cpuLevel])) {
                        continue;
                    }
                    near[k] = (tt + ex + 100.0f - px < near[k]) ? tt + ex + 100.0f - px : near[k];
                }
                k = 0;
                for (i = 0; i < 3; i++) {
                    if (near[i] - ((ridiculousRelay_CpuLane - i > 0) ? ridiculousRelay_CpuLane - i : i - ridiculousRelay_CpuLane) > best) {
                        best = near[i] - ((ridiculousRelay_CpuLane - i > 0) ? ridiculousRelay_CpuLane - i : i - ridiculousRelay_CpuLane);
                        k = i;
                    }
                }
                if (near[0] != ridiculousRelay_CpuLaneRoom || near[1] != ridiculousRelay_CpuLaneRoom || near[2] != ridiculousRelay_CpuLaneRoom) {
                    f32 far[4] = { 185.0f, 200.0f, 215.0f, 230.0f };
                    f32 dy[4] = { 30.0f, 37.0f, 44.0f, 50.0f };

                    if (ridiculousRelay_CpuLane != k) {
                        ridiculousRelay_CpuLaneRoom = far[runner->cpuLevel];
                    }
                    ridiculousRelay_CpuLane = k;
                    i = dy[runner->cpuLevel];
                    if (((ridiculousRelay_CpuLane - 1) * 200.0 - i) * 0.125 > o->trans.y + 15.625) {
                        stickY = i;
                    } else if (((ridiculousRelay_CpuLane - 1) * 200.0 + i) * 0.125 < o->trans.y + 15.625) {
                        stickY = -i;
                    }
                }
            }
            stickX = (ridiculousRelay_HitTime[0] != 0) ? -50.0f : (stickX < -50.0f) ? -50.0f
                                                              : (stickX > 50.0f)    ? 50.0f
                                                                                : stickX;
            stickY = (ridiculousRelay_HitTime[0] != 0) ? 0.0f : (stickY < -50.0f) ? -50.0f
                                                            : (stickY > 50.0f)    ? 50.0f
                                                                              : stickY;
            stickY = (ridiculousRelay_SoloHeight[0] >= 46.0f && stickY > 0.0f) ? 0.0f : (ridiculousRelay_SoloHeight[0] <= -330.0f && stickY < 0.0f) ? 0.0f
                                                                                                                                          : stickY;
        }
        if (ridiculousRelay_StunTime < 31) {
            ridiculousRelay_Speed[0] += stickX / 50.0 * 5.0 / 30.0;
            ridiculousRelay_Speed[0] = (mode != 2) ? ((ridiculousRelay_Speed[0] < 34.8333333333333357) ? ridiculousRelay_Speed[0] + 0.166666666666666657 : (ridiculousRelay_Speed[0] < 35.0f) ? 35.0f
                                                                                                                                                                         : (ridiculousRelay_Speed[0] > 46.0f)   ? 46.0f
                                                                                                                                                                                                                      : ridiculousRelay_Speed[0])
                                                         : 40.0f;
        }
        ridiculousRelay_Distance[0] += ridiculousRelay_Speed[0] * RR_SC;
        if (ridiculousRelay_Distance[0] > 1871.875 && ridiculousRelay_FinishStep[0] == 0) {
            ridiculousRelay_FinishStep[0] = 1;
            if (ridiculousRelay_WinTeam == 5) {
                ridiculousRelay_WinTeam = 0;
            }
            ridiculousRelay_FinishTime[0] = ridiculousRelay_RaceTime;
        }
        ridiculousRelay_Distance[0] -= ridiculousRelay_CamLead;
        CenterM[0].x = 2.0 * ridiculousRelay_Distance[0] + 56.25;
        ridiculousRelay_CamLead = (ridiculousRelay_Speed[0] + -40.0f) * 3.0f;
        ridiculousRelay_Distance[0] += ridiculousRelay_CamLead;
        i = (ridiculousRelay_FinishStep[0] != 0) ? 6 : 3;
        ridiculousRelay_SoloClimbSpeed[0] = (ridiculousRelay_SoloClimbSpeed[0] < stickY - i) ? i + ridiculousRelay_SoloClimbSpeed[0] : (stickY + i < ridiculousRelay_SoloClimbSpeed[0]) ? ridiculousRelay_SoloClimbSpeed[0] - i
                                                                                                                                                                    : stickY;
        ridiculousRelay_SoloHeight[0] += ridiculousRelay_SoloClimbSpeed[0] / 5.0;
        ridiculousRelay_SoloHeight[0] = (ridiculousRelay_SoloHeight[0] > 30.0f) ? 30.0f : (ridiculousRelay_SoloHeight[0] < -330.0f) ? -330.0f
                                                                                                                                       : ridiculousRelay_SoloHeight[0];
        omSetTra(o, 2.0 * ridiculousRelay_Distance[0], ridiculousRelay_SoloHeight[0] * 0.125, 0.0f);
        omSetRot(o, -90.0f, 90.0 - ridiculousRelay_SoloClimbSpeed[0] / 8.0, ridiculousRelay_SoloClimbSpeed[0] / 4.0 + -90.0);
        Hu3DModelPosSet(o->model[1], o->trans.x, o->trans.y, o->trans.z);
        Hu3DModelRotSet(o->model[1], o->rot.x, o->rot.y, o->rot.z);
    }
    if (ridiculousRelay_FinishStep[0] < 100) {
        for (i = 0; i < shownNum + 2; i++) {
            f32 ox = (i < shownNum) ? shownX[i] : ridiculousRelay_EnemyX[i - shownNum];
            f32 oy = (i < shownNum) ? shownY[i] : ridiculousRelay_EnemyY[i - shownNum];

            if ((i < shownNum || !(ridiculousRelay_EnemyX[j = i - shownNum] <= -1000.0f)) && mode == 1 && ridiculousRelay_HitTime[0] == 0 && (i >= shownNum || ridiculousRelay_ObstacleHitTime[shownNo[i]] == 0) && ridiculousRelay_StunTime == 0) {
                f32 dx = ox - o->trans.x;

                if (dx < 15.625 && dx > -15.625) {
                    f32 ax = ((dx > 0.0f) ? dx : -dx) * 0.75;
                    f64 ay = oy - (o->trans.y + 15.625);
                    f32 ay2;

                    if (!(ay > 0.0)) {
                        ay = -ay;
                    }
                    if (i >= shownNum) {
                        ay *= 0.875;
                    }
                    ay2 = ay;
                    if (HuSqrtf(ax * ax + ay2 * ay2) < 11.25) {
                        if (i < shownNum) {
                            ridiculousRelay_ObstacleHitTime[shownNo[i]] = 1;
                        }
                        ridiculousRelay_SpeedAtHit = ridiculousRelay_Speed[0];
                        ridiculousRelay_HitTime[0] = 60;
                        ridiculousRelay_StunTime = 60;
                        ridiculousRelay_HitByEnemy = !(i < shownNum);
                        Hu3DModelPosSet(ridiculousRelay_StageObj->model[5], ox * 0.5 + o->trans.x * 0.5, oy * 0.5 + o->trans.y * 0.5 + 5.0, 0.0f);
                        Hu3DModelRotSet(ridiculousRelay_StageObj->model[5], 0.0f, 0.0f, rand8() / 256.0 * 360.0);
                        Hu3DModelScaleSet(ridiculousRelay_StageObj->model[5], 0.1875f, 0.1875f, 0.1875f);
                        Hu3DModelAttrChange(ridiculousRelay_StageObj->model[5], 4, 0);
                        Hu3DModelTPLvlSet(ridiculousRelay_StageObj->model[5], 0xFF);
                        o->trans.y += -0.75;
                        omVibrate(ridiculousRelay_Runner[0]->player, 20, 0, 20);
                        ridiculousRelay_CharSePlay(0x286, ridiculousRelay_Runner[0]->player);
                        ((s16(*)(s16, s8))ridiculousRelay_SePlay)((s8)ridiculousRelay_Runner[0]->chr + 0x95, ridiculousRelay_Runner[0]->player);
                        if (ridiculousRelay_HitByEnemy == 0) {
                            s16 se = HuAudFXPlay(0x333);

                            if (se != -1) {
                                HuAudFXPanSet(se, (o->trans.x - CenterM[0].x) / 90.0 * 32.0 + 64.0);
                            }
                        }
                    }
                }
            }
        }
        if (ridiculousRelay_HitTime[0] == 58 || ridiculousRelay_HitTime[0] == 56) {
            i = (ridiculousRelay_HitTime[0] == 58);

            {
                Hu3DModelTPLvlSet(ridiculousRelay_StageObj->model[5], i ? 0x80 : 0x30);
                Hu3DModelScaleSet(ridiculousRelay_StageObj->model[5], i ? 0.28125f : 0.34375f, i ? 0.28125f : 0.34375f, i ? 0.28125f : 0.34375f);
                o->trans.x = (i ? 0.5 : -0.75) + o->trans.x;
            }
        } else if (ridiculousRelay_HitTime[0] == 54) {
            Hu3DModelAttrChange(ridiculousRelay_StageObj->model[5], 4, 4);
            o->trans.x = o->trans.x + 0.25;
        }
        if (ridiculousRelay_HitTime[0] != 0) {
            Hu3DModelPosSet(o->model[1], o->trans.x, o->trans.y, o->trans.z);
        }
        {
            s16 t = ridiculousRelay_HitTime[0] - 2;

            ridiculousRelay_HitTime[0] = (t < 0) ? 0 : t;
        }
        Hu3DMotionTimeSet(o->model[0], (ridiculousRelay_HitTime[0] != 0) ? (f32)(60 - ridiculousRelay_HitTime[0]) : 0.0f);
        {
            u8 t = ridiculousRelay_StunTime;

            if (t != 0) {
                ridiculousRelay_StunTime = t - 1;
                if (ridiculousRelay_StunTime >= 30) {
                    f32 s = sindf((60 - ridiculousRelay_StunTime) / 30.0 * 90.0);

                    ridiculousRelay_Speed[0] = (1.0f - s) * ridiculousRelay_SpeedAtHit + s * 35.0f;
                    ridiculousRelay_Distance[0] -= (1.0f - sindf((60 - ridiculousRelay_StunTime) / 30.0 * 90.0)) / 2.0f * ((ridiculousRelay_HitByEnemy != 0) ? 4.0 : 2.5);
                }
                if (ridiculousRelay_StunTime < 31) {
                    Hu3DModelAttrChange(o->model[0], 4, (ridiculousRelay_StunTime % 2) * 4);
                }
            } else {
                Hu3DModelAttrChange(o->model[0], 4, 0);
            }
        }
        for (i = 0; i < 18; i++) {
            ridiculousRelay_ObstacleHitTime[i] += (ridiculousRelay_ObstacleHitTime[i] != 0 || ridiculousRelay_State >= RR_STATE_FINISH) && ridiculousRelay_ObstacleHitTime[i] < 0xFFFF;
        }
    }
    ridiculousRelay_Progress[0] = (ridiculousRelay_Distance[0] < 0.0f) ? 0.0f : ridiculousRelay_Distance[0] / 1868.75f;
    ridiculousRelay_Progress[0] = (ridiculousRelay_Progress[0] >= 1.0f) ? 1.0f : ridiculousRelay_Progress[0];

    // The team's first leg: press A, then B or Z, in turn.
    o = ridiculousRelay_RunnerObj[1];
    runner = ridiculousRelay_Runner[1];
    if (ridiculousRelay_Leg == 0 || (ridiculousRelay_Leg == 1 && ridiculousRelay_Distance[2] < 875.0)) {
        ridiculousRelay_CpuPressDelay[0] -= (ridiculousRelay_Leg == 0 && ridiculousRelay_CpuPressDelay[0] != 0);
        if (ridiculousRelay_Leg == 0 && mode == 1) {
            u16 btn = D_800D5558_main[runner->pad];

            if (((ridiculousRelay_PedalSide[0] != 0) ? (btn & 0x6000) : (btn & 0x8000)) || (runner->cpuLevel != -1 && ridiculousRelay_CpuPressDelay[0] == 0)) {
                ridiculousRelay_PedalSide[0] = 1 - ridiculousRelay_PedalSide[0];
                ridiculousRelay_HitTime[1] = (ridiculousRelay_HitTime[1] != 0) ? ridiculousRelay_HitTime[1] : 60;
                ridiculousRelay_Speed[1] += 4.44444444444444464;
                if (runner->cpuLevel != -1) {
                    ridiculousRelay_CpuPressDelay[0] = cpuDelays[0][runner->cpuLevel] + rand8() % cpuDelays[3][runner->cpuLevel];
                }
            }
        }
        if (mode == 2 && ridiculousRelay_RaceTime % 24 == 15) {
            ridiculousRelay_HitTime[1] = (ridiculousRelay_HitTime[1] != 0) ? ridiculousRelay_HitTime[1] : 60;
        }
        ridiculousRelay_Distance[1] += ridiculousRelay_Speed[1] * RR_SC;
        ridiculousRelay_Speed[1] -= ridiculousRelay_Speed[1] / 6.0 / 5.0 * 0.966666666666666674;
        ridiculousRelay_Speed[1] = (mode != 2) ? ((ridiculousRelay_Speed[1] > 43.5) ? 43.5f : (ridiculousRelay_Speed[1] < -43.5) ? -43.5f
                                                                                                                                                   : ridiculousRelay_Speed[1])
                                                     : 40.0f;
        if (ridiculousRelay_Distance[1] > 626.25) {
            ridiculousRelay_Distance[1] = 626.25f;
            ridiculousRelay_Speed[1] *= (ridiculousRelay_Speed[1] > 0.0f) ? -0.25 : 1.0;
            if (ridiculousRelay_Leg == 0) {
                ridiculousRelay_Leg = 1;
                ridiculousRelay_HandOffTime[0] = 1;
                ridiculousRelay_CamCatchUpTime = 1;
                ridiculousRelay_CamSpeed = (ridiculousRelay_CamSpeed < 0.5) ? 0.5f : ridiculousRelay_CamSpeed;
                ridiculousRelay_FinishTime[1] = ridiculousRelay_RaceTime;
                omVibrate(ridiculousRelay_Runner[2]->player, 2, 3, 10);
            }
        }
        if (ridiculousRelay_Leg == 0) {
            f32 cx = 2.0 * ridiculousRelay_Distance[1] + 56.25;

            ridiculousRelay_CamSpeed = prevCam[1] - ridiculousRelay_PrevCamX[1];
            CenterM[1].x = cx;
        }
        Hu3DModelAttrChange(o->model[0], 4, 0);
        omSetTra(o, 2.0 * ridiculousRelay_Distance[1], ridiculousRelay_WaveBob * 100.0f * 0.125 + -25.0, 0.0f);
        omSetRot(o, 0.0f, 90.0f, 0.0f);
        Hu3DModelAttrChange(o->model[1], 4, 0);
        Hu3DModelPosSet(o->model[1], o->trans.x, o->trans.y, o->trans.z);
        Hu3DModelRotSet(o->model[1], o->rot.x, o->rot.y, o->rot.z);
        {
            i = ridiculousRelay_HitTime[1] >= 58;
            ridiculousRelay_HitTime[1] -= (ridiculousRelay_Speed[1] < 0.0f) ? 1.0 : ridiculousRelay_Speed[1] / 15.0;
            ridiculousRelay_HitTime[1] = (ridiculousRelay_HitTime[1] < 0) ? 0 : ridiculousRelay_HitTime[1];
            if (ridiculousRelay_HitTime[1] < 58 && i) {
                HuAudFXPlay(0x32F);
            }
        }
        Hu3DMotionTimeSet(o->model[0], (ridiculousRelay_HitTime[1] != 0) ? (f32)(60 - ridiculousRelay_HitTime[1]) : 0.0f);
        if (ridiculousRelay_Leg == 0 && mode == 1) {
            ridiculousRelay_MarkerX[ridiculousRelay_PedalSide[0]] = o->trans.x;
        }
    } else {
        Hu3DModelAttrChange(o->model[0], 4, 4);
        Hu3DModelAttrChange(o->model[1], 4, 4);
        Hu3DModelAttrChange(o->model[2], 4, 4);
    }
    if (ridiculousRelay_EffectTime[0] == 1) {
        Hu3DModelAttrChange(ridiculousRelay_StageObj->model[7], 4, 4);
    }
    ridiculousRelay_EffectTime[0] -= (ridiculousRelay_EffectTime[0] != 0) ? 1 : 0;
    ridiculousRelay_Progress[1] = (ridiculousRelay_Leg != 0) ? 1.0f : (ridiculousRelay_Distance[1] < 0.0f) ? 0.0f
                                                                                                                         : ridiculousRelay_Distance[1] / 626.5625f;
    ridiculousRelay_Progress[1] = (ridiculousRelay_Progress[1] >= 1.0f) ? 1.0f : ridiculousRelay_Progress[1];

    // The team's second leg: A with the stick up, A with it down, B with it up, B with it down. Each
    // full set of four pushes the runner forward.
    o = ridiculousRelay_RunnerObj[2];
    runner = ridiculousRelay_Runner[2];
    if (ridiculousRelay_Leg == 1 || (ridiculousRelay_Leg == 0 && ridiculousRelay_Distance[1] > 375.0) || (ridiculousRelay_Leg == 2 && ridiculousRelay_Distance[3] < 1500.0)) {
        f32 v;

        ridiculousRelay_CpuPressDelay[1] -= (ridiculousRelay_Leg == 1 && ridiculousRelay_CpuPressDelay[1] != 0);
        if (ridiculousRelay_Leg == 1 && mode == 1) {
            u16 btn = D_800D5558_main[runner->pad];

            if ((((ridiculousRelay_ThrowStep[0] / 2 != 0) ? (btn & 0x4000) : (btn & 0x8000)) && D_800D20A1_main[runner->pad] * ((ridiculousRelay_ThrowStep[0] & 1) ? -1 : 1) > 32) || (runner->cpuLevel != -1 && ridiculousRelay_CpuPressDelay[1] == 0)) {
                ridiculousRelay_PrevPose = ridiculousRelay_Pose;
                ridiculousRelay_Pose = ridiculousRelay_ThrowStep[0];
                ridiculousRelay_PoseTime = 0;
                ridiculousRelay_PoseLength = 2;
                Hu3DMotionShiftSet(o->model[1], HmfModelData[o->motion[ridiculousRelay_ThrowStep[0] + 7]].unk02, (ridiculousRelay_ThrowStep[0] == 3) ? 7 : 5, 4, 0);
                ridiculousRelay_ThrowStep[0]++;
                ridiculousRelay_ThrowStep[0] %= 4;
                if (ridiculousRelay_ThrowStep[0] == 0) {
                    ridiculousRelay_AnimTime[0] = 50;
                    ridiculousRelay_Speed[2] = 53.0f;
                    if (ridiculousRelay_Leg == 1) {
                        Hu3DModelAttrChange(ridiculousRelay_StageObj->model[8], 4, 0);
                        Hu3DModelScaleSet(ridiculousRelay_StageObj->model[8], 0.234375f, 0.234375f, 0.234375f);
                        Hu3DMotionTimeSet(ridiculousRelay_StageObj->model[8], 0.0f);
                        Hu3DMotionSpeedSet(ridiculousRelay_StageObj->model[8], 1.5f);
                        Hu3DModelAttrChange(ridiculousRelay_StageObj->model[9], 4, 0);
                        Hu3DModelScaleSet(ridiculousRelay_StageObj->model[9], 0.234375f, 0.234375f, 0.234375f);
                        Hu3DMotionTimeSet(ridiculousRelay_StageObj->model[9], 0.0f);
                        Hu3DMotionSpeedSet(ridiculousRelay_StageObj->model[9], 1.5f);
                        ridiculousRelay_EffectTime[1] = 10;
                        HuAudFXPlay(0x330);
                    }
                }
                Hu3DModelPosSet(ridiculousRelay_StageObj->model[8], o->trans.x - 31.25, o->trans.y - 3.90625, o->trans.z);
                Hu3DModelPosSet(ridiculousRelay_StageObj->model[9], o->trans.x + 23.4375, o->trans.y - 1.953125, o->trans.z);
                if (runner->cpuLevel != -1) {
                    ridiculousRelay_CpuPressDelay[1] = cpuDelays[1][runner->cpuLevel] + rand8() % cpuDelays[4][runner->cpuLevel];
                }
            } else if (ridiculousRelay_Leg == 1 && mode == 1 && ridiculousRelay_Pose != 4 && runner->cpuLevel == -1 && (D_800D5558_main[runner->pad] & 0xC000)) {
                ridiculousRelay_PrevPose = ridiculousRelay_Pose;
                ridiculousRelay_Pose = 4;
                ridiculousRelay_PoseTime = 0;
                ridiculousRelay_PoseLength = 3;
                Hu3DMotionShiftSet(o->model[1], HmfModelData[o->motion[11]].unk02, 0, 6, 0);
                omVibrate(ridiculousRelay_Runner[2]->player, 10, 0, 10);
            }
        }
        v = ridiculousRelay_Speed[2] / 60.0 * 2.08333333333333304;
        ridiculousRelay_Distance[2] += v;
        ridiculousRelay_Speed[2] = (ridiculousRelay_Speed[2] > 1.0f) ? ridiculousRelay_Speed[2] - 1.0f : (ridiculousRelay_Speed[2] < -1.0f) ? ridiculousRelay_Speed[2] + 1.0f
                                                                                                                                                                    : 0.0f;
        if (ridiculousRelay_Distance[2] > 1245.3125) {
            ridiculousRelay_Distance[2] = 1245.3125f;
            ridiculousRelay_Speed[2] *= (ridiculousRelay_Speed[2] > 0.0f) ? -0.2 : 1.0;
            if (ridiculousRelay_Leg < 2) {
                ridiculousRelay_Leg = 2;
                ridiculousRelay_HandOffTime[1] = 1;
                ridiculousRelay_CamCatchUpTime = 1;
                ridiculousRelay_CamSpeed = (ridiculousRelay_CamSpeed < 0.5) ? 0.5f : ridiculousRelay_CamSpeed;
                if (ridiculousRelay_State == RR_STATE_RACE) {
                    ridiculousRelay_EngineSeId = HuAudFXPlay(0x331);
                    HuAudFXVolSet(ridiculousRelay_EngineSeId, 0x7F);
                }
                ridiculousRelay_FinishTime[2] = ridiculousRelay_RaceTime;
                omVibrate(ridiculousRelay_Runner[3]->player, 2, 3, 10);
            }
        }
        if (ridiculousRelay_Leg == 1) {
            f32 cx = 2.0 * ridiculousRelay_Distance[2] + 56.25;

            ridiculousRelay_CamCatchUpTime = (ridiculousRelay_CamCatchUpTime != 0 && CenterM[1].x + ridiculousRelay_CamSpeed <= cx) ? ridiculousRelay_CamCatchUpTime + 1 : 0;
            if (ridiculousRelay_CamCatchUpTime != 0) {
                ridiculousRelay_CamSpeed = (ridiculousRelay_CamSpeed < 2.0 * v) ? 2.0 * v : ridiculousRelay_CamSpeed;
                CenterM[1].x += ridiculousRelay_CamSpeed;
            } else {
                ridiculousRelay_CamSpeed = prevCam[1] - ridiculousRelay_PrevCamX[1];
                CenterM[1].x = cx;
            }
        }
        Hu3DModelAttrChange(o->model[0], 4, 0);
        Hu3DModelAttrChange(o->model[2], 4, 0);
        ridiculousRelay_PoseTime = (ridiculousRelay_PrevPose == ridiculousRelay_Pose) ? 0 : ridiculousRelay_PoseTime + 1;
        if (ridiculousRelay_PoseTime > ridiculousRelay_PoseLength) {
            u8 prev = ridiculousRelay_PrevPose;

            ridiculousRelay_PrevPose = ridiculousRelay_Pose;
            ridiculousRelay_PoseTime = 0;
            if (ridiculousRelay_Pose == 4) {
                ridiculousRelay_Pose = prev;
                ridiculousRelay_PoseLength = 10;
                Hu3DMotionShiftSet(o->model[1], HmfModelData[o->motion[ridiculousRelay_Pose + 7]].unk02, 60, 20, 0);
            } else {
                ridiculousRelay_PoseLength = 0;
            }
        }
        omSetTra(o, 2.0 * ridiculousRelay_Distance[2], ridiculousRelay_WaveBob * 100.0f * 0.125 + -25.0 + 25.0, 0.0f);
        omSetRot(o, 0.0f, 90.0f, 0.0f);
        Hu3DModelAttrChange(o->model[1], 4, 0);
        Hu3DModelPosSet(o->model[1], o->trans.x, o->trans.y, o->trans.z);
        Hu3DModelRotSet(o->model[1], o->rot.x, o->rot.y, o->rot.z);
        o->trans.x -= ((ridiculousRelay_PoseLength == 0) ? poseOfs[ridiculousRelay_Pose] : poseOfs[ridiculousRelay_PrevPose] * (1.0f - (f32)ridiculousRelay_PoseTime / (f32)ridiculousRelay_PoseLength) + (f32)ridiculousRelay_PoseTime / (f32)ridiculousRelay_PoseLength * poseOfs[ridiculousRelay_Pose]) * 0.125 * 1.25;
        o->trans.y -= ((ridiculousRelay_PoseLength == 0) ? poseOfs[ridiculousRelay_Pose] : poseOfs[ridiculousRelay_PrevPose] * (1.0f - (f32)ridiculousRelay_PoseTime / (f32)ridiculousRelay_PoseLength) + (f32)ridiculousRelay_PoseTime / (f32)ridiculousRelay_PoseLength * poseOfs[ridiculousRelay_Pose]) * 0.125 * 1.25;
        o->trans.y += 1.875;
        Hu3DModelPosSet(o->model[2], o->trans.x, o->trans.y, o->trans.z);
        Hu3DModelRotSet(o->model[2], o->rot.x, o->rot.y, o->rot.z);
        if (ridiculousRelay_AnimTime[0] > 0) {
            if (ridiculousRelay_AnimTime[0] == 2) {
                ridiculousRelay_AnimTime[0] = 0;
                Hu3DMotionCopy(o->model[0], o->motion[1]);
                Hu3DMotionTimeSet(o->model[2], 0.0f);
            } else {
                if (ridiculousRelay_AnimTime[0] == 50) {
                    Hu3DMotionShiftSet(o->model[0], HmfModelData[o->motion[2]].unk02, 0, 6, 2);
                }
                {
                    s16 t = ridiculousRelay_AnimTime[0] - 2;

                    ridiculousRelay_AnimTime[0] = (t < 0) ? 0 : t;
                }
                Hu3DMotionTimeSet(o->model[0], (ridiculousRelay_AnimTime[0] != 0) ? (f32)(50 - ridiculousRelay_AnimTime[0]) : 0.0f);
                Hu3DMotionTimeSet(o->model[2], (ridiculousRelay_AnimTime[0] != 0) ? ((ridiculousRelay_AnimTime[0] < 25) ? (f32)ridiculousRelay_AnimTime[0] : (f32)(50 - ridiculousRelay_AnimTime[0])) : 0.0f);
            }
        }
        Hu3DMotionAttrChange(o->model[0], 3, 2);
        Hu3DMotionAttrChange(o->model[2], 3, 1);
        if (ridiculousRelay_Leg == 1 && mode == 1) {
            ridiculousRelay_MarkerX[ridiculousRelay_ThrowStep[0] + 2] = HmfModelData[o->model[1]].pos.x;
        }
        if (ridiculousRelay_PrevPose == 4 && (ridiculousRelay_PoseTime == 0 || ridiculousRelay_PoseTime == 4)) {
            for (i = (ridiculousRelay_PoseTime != 0) ? 9 : 0; i < ((ridiculousRelay_PoseTime == 0) ? 9 : 18); i++) {
                Hu3DModelAttrChange(ridiculousRelay_StageObj->model[i + 17], 4, 0);
                ridiculousRelay_DropX[i] = HmfModelData[o->model[1]].pos.x + ((ridiculousRelay_PoseTime == 0) ? -31.25 : 27.5);
                ridiculousRelay_DropY[i] = ridiculousRelay_WaveBob * 100.0f * 0.125 + -25.0;
                ridiculousRelay_DropVelX[i] = (rand8() / 256.0 * 30.0 - 10.0) * 0.125 * ((ridiculousRelay_PoseTime != 0) ? 1 : -1);
                ridiculousRelay_DropVelY[i] = (rand8() / 256.0 * 30.0 + 20.0) * 0.125;
                Hu3DModelPosSet(ridiculousRelay_StageObj->model[i + 17], ridiculousRelay_DropX[i], ridiculousRelay_DropY[i], 0.0f);
            }
        }
    } else {
        Hu3DModelAttrChange(o->model[0], 4, 4);
        Hu3DModelAttrChange(o->model[1], 4, 4);
        Hu3DModelAttrChange(o->model[2], 4, 4);
    }
    if (ridiculousRelay_EffectTime[1] == 1) {
        Hu3DModelAttrChange(ridiculousRelay_StageObj->model[8], 4, 4);
        Hu3DModelAttrChange(ridiculousRelay_StageObj->model[9], 4, 4);
    }
    ridiculousRelay_EffectTime[1] -= (ridiculousRelay_EffectTime[1] != 0) ? 1 : 0;
    ridiculousRelay_Progress[2] = (ridiculousRelay_Leg >= 2) ? 1.0f : (ridiculousRelay_Distance[2] < 0.0f) ? 0.0f
                                                                                                                         : (ridiculousRelay_Distance[2] - 650.0) / 601.5625;
    ridiculousRelay_Progress[2] = (ridiculousRelay_Progress[2] >= 1.0f) ? 1.0f : (ridiculousRelay_Progress[2] < 0.0f) ? 0.0f
                                                                                                                               : ridiculousRelay_Progress[2];
    for (i = 0; i < 18; i++) {
        if (ridiculousRelay_DropY[i] == -1000.0f) {
            continue;
        }
        {
            ridiculousRelay_DropX[i] += ridiculousRelay_DropVelX[i];
            ridiculousRelay_DropY[i] += ridiculousRelay_DropVelY[i];
            ridiculousRelay_DropVelY[i] -= 0.625;
            if (ridiculousRelay_DropVelY[i] < 0.0f && ridiculousRelay_DropY[i] < ridiculousRelay_WaveBob * 100.0f * 0.125 + -25.0) {
                Hu3DModelAttrChange(ridiculousRelay_StageObj->model[i + 17], 4, 4);
                ridiculousRelay_DropY[i] = -1000.0f;
            } else {
                Hu3DModelPosSet(ridiculousRelay_StageObj->model[i + 17], ridiculousRelay_DropX[i], ridiculousRelay_DropY[i], 0.0f);
            }
        }
    }

    // The team's last leg: tap A.
    o = ridiculousRelay_RunnerObj[3];
    runner = ridiculousRelay_Runner[3];
    if ((ridiculousRelay_Leg >= 2 && ridiculousRelay_Leg < 4) || (ridiculousRelay_Leg == 1 && ridiculousRelay_Distance[2] > 1000.0)) {
        f32 v;

        ridiculousRelay_CpuPressDelay[2] -= (ridiculousRelay_Leg == 2 && ridiculousRelay_CpuPressDelay[2] != 0);
        if (ridiculousRelay_Leg >= 2 && mode == 1) {
            if ((D_800D5558_main[runner->pad] & 0x8000) || (runner->cpuLevel != -1 && ridiculousRelay_CpuPressDelay[2] == 0)) {
                ridiculousRelay_Speed[3] += 5.0f;
                if (runner->cpuLevel != -1) {
                    ridiculousRelay_CpuPressDelay[2] = cpuDelays[2][runner->cpuLevel] + rand8() % cpuDelays[5][runner->cpuLevel];
                }
            }
        }
        v = ridiculousRelay_Speed[3] * RR_SC;
        ridiculousRelay_Distance[3] = v + ridiculousRelay_Distance[3];
        ridiculousRelay_Speed[3] -= ridiculousRelay_Speed[3] / 6.0 / 5.0;
        ridiculousRelay_Speed[3] = (ridiculousRelay_Speed[3] > 50.0f) ? 50.0f : (ridiculousRelay_Speed[3] < -50.0f) ? -50.0f
                                                                                                                                      : ridiculousRelay_Speed[3];
        if (ridiculousRelay_EngineSeId != -1) {
            HuAudFXPitchSet((s16)ridiculousRelay_EngineSeId, (s16)(ridiculousRelay_Speed[3] / 50.0 * 400.0 - 400.0));
        }
        if (ridiculousRelay_Distance[3] > 1865.625 && ridiculousRelay_FinishStep[1] == 0) {
            if (ridiculousRelay_WinTeam == 5 || (ridiculousRelay_WinTeam == 0 && ridiculousRelay_FinishStep[0] == 1 && ridiculousRelay_Distance[0] < ridiculousRelay_Distance[3])) {
                ridiculousRelay_WinTeam = 1;
                ridiculousRelay_FinishStep[1] = 1;
            }
            if (ridiculousRelay_FinishTime[3] == 0) {
                ridiculousRelay_FinishTime[3] = ridiculousRelay_RaceTime;
            }
            ridiculousRelay_Distance[3] = 1865.625f;
            ridiculousRelay_Speed[3] *= (ridiculousRelay_Speed[3] > 0.0f) ? -0.125 : 1.0;
        }
        if (ridiculousRelay_Leg == 2) {
            f32 cx = 2.0 * ridiculousRelay_Distance[3] + 56.25;

            ridiculousRelay_CamCatchUpTime = (ridiculousRelay_CamCatchUpTime != 0 && CenterM[1].x + ridiculousRelay_CamSpeed <= cx) ? ridiculousRelay_CamCatchUpTime + 1 : 0;
            if (ridiculousRelay_CamCatchUpTime != 0) {
                ridiculousRelay_CamSpeed = (ridiculousRelay_CamSpeed < 2.0 * v) ? 2.0 * v : ridiculousRelay_CamSpeed;
                CenterM[1].x += ridiculousRelay_CamSpeed;
            } else {
                ridiculousRelay_CamSpeed = prevCam[1] - ridiculousRelay_PrevCamX[1];
                CenterM[1].x = cx;
            }
        }
        ridiculousRelay_BoostTilt[0] = ridiculousRelay_BoostTilt[0] * 0.875 + ridiculousRelay_Speed[3] / 50.0 * 10.0 * 1000.0 * 0.125;
        Hu3DModelAttrChange(o->model[0], 4, 0);
        omSetTra(o, 2.0 * ridiculousRelay_Distance[3], ridiculousRelay_WaveBob * 100.0f * 0.125 + -25.0, 0.0f);
        omSetRot(o, 0.0f, 90.0f, ridiculousRelay_BoostTilt[0] / 1000.0);
        Hu3DModelAttrChange(o->model[1], 4, 0);
        Hu3DModelPosSet(o->model[1], o->trans.x, o->trans.y, o->trans.z);
        Hu3DModelRotSet(o->model[1], o->rot.x, o->rot.y, o->rot.z);
        ridiculousRelay_AnimTime[1] = ridiculousRelay_AnimTime[1] + ((ridiculousRelay_Speed[3] > 0.0f) ? ridiculousRelay_Speed[3] : -ridiculousRelay_Speed[3]) / 50.0 * 350.0;
        ridiculousRelay_AnimTime[1] %= 3000;
        ridiculousRelay_FlameSize = (ridiculousRelay_FlameSize - 0.0842105263157894718 < ((ridiculousRelay_Speed[3] < 20.0f) ? 2.0f * ridiculousRelay_Speed[3] - 20.0f : ridiculousRelay_Speed[3]) / 47.5) ? ((ridiculousRelay_Speed[3] < 20.0f) ? 2.0f * ridiculousRelay_Speed[3] - 20.0f : ridiculousRelay_Speed[3]) / 47.5 : ridiculousRelay_FlameSize - 0.0842105263157894718;
        ridiculousRelay_FlameSize = (ridiculousRelay_FlameSize < 0.0f) ? 0.0f : ridiculousRelay_FlameSize;
        Hu3DMotionTimeSet(o->model[1], ridiculousRelay_AnimTime[1] / 100.0);
        Hu3DModelAttrChange(ridiculousRelay_StageObj->model[6], 4, 0);
        Hu3DModelPosSet(ridiculousRelay_StageObj->model[6], o->trans.x - (ridiculousRelay_FlameSize * 40.0f + 200.0f) * 1.25 * 0.125, o->trans.y + ridiculousRelay_FlameSize * 100.0f * 1.25 * 0.125, o->trans.z);
        Hu3DModelScaleSet(ridiculousRelay_StageObj->model[6], ridiculousRelay_FlameSize * 1.25 * 0.125 * 1.3, ridiculousRelay_FlameSize * 1.25 * 0.125, ridiculousRelay_FlameSize * 1.25 * 0.125);
        if (ridiculousRelay_FinishStep[1] != 0) {
            if (ridiculousRelay_FinishStep[1] == 15) {
                ridiculousRelay_TeamEndY = o->trans.y + 4.375;
                ridiculousRelay_TeamEndVelY = 7.5f;
                for (i = 0; i < 85; i++) {
                    ridiculousRelay_TeamEndY += ridiculousRelay_TeamEndVelY;
                    ridiculousRelay_TeamEndVelY -= 0.8125;
                    if (ridiculousRelay_TeamEndVelY < 0.0f && ridiculousRelay_TeamEndY <= -13.75) {
                        break;
                    }
                }
                ridiculousRelay_TeamEndX = o->trans.x + 4.375;
                ridiculousRelay_TeamEndY = o->trans.y + 4.375;
                ridiculousRelay_TeamEndRot = 90.0f;
                ridiculousRelay_TeamEndVelX = (3768.75 - o->trans.x) / (f32)i;
                ridiculousRelay_TeamEndVelY = 7.5f;
                Hu3DMotionCopy(o->model[0], o->motion[5]);
                Hu3DMotionAttrChange(o->model[0], 3, 0);
                ridiculousRelay_Speed[3] -= 2.0;
            }
            if (ridiculousRelay_FinishStep[1] >= 16 && ridiculousRelay_FinishStep[1] < 100) {
                ridiculousRelay_TeamEndX += ridiculousRelay_TeamEndVelX;
                ridiculousRelay_TeamEndY += ridiculousRelay_TeamEndVelY;
                ridiculousRelay_TeamEndVelY -= 0.8125;
                if ((ridiculousRelay_TeamEndVelY < 0.0f && ridiculousRelay_TeamEndY <= -13.75) || ridiculousRelay_TeamEndY < -1875.0) {
                    ridiculousRelay_TeamEndY = -13.75f;
                    ridiculousRelay_FinishStep[1] = 100;
                } else if (ridiculousRelay_TeamEndVelY < 0.0f && ridiculousRelay_TeamEndY + ridiculousRelay_TeamEndVelY <= -13.75) {
                    Hu3DMotionShiftSet(o->model[0], HmfModelData[o->motion[6]].unk02, 10, 4, 0);
                }
            }
            if (ridiculousRelay_FinishStep[1] == 102) {
                Hu3DMotionShiftSet(o->model[0], HmfModelData[o->motion[0]].unk02, 0, 30, 2);
            }
            if (ridiculousRelay_FinishStep[1] >= 115 && ridiculousRelay_WinTeam == 1) {
                ridiculousRelay_TeamEndRot = RR_DAMP(ridiculousRelay_TeamEndRot);
            }
            if (ridiculousRelay_FinishStep[1] >= 16) {
                omSetTra(o, ridiculousRelay_TeamEndX, ridiculousRelay_TeamEndY, 0.0f);
                omSetRot(o, 0.0f, ridiculousRelay_TeamEndRot, 0.0f);
            }
            ridiculousRelay_FinishStep[1]++;
        } else {
            Hu3DMotionAttrChange(o->model[0], 3, 2);
        }
        if (ridiculousRelay_Leg >= 2 && mode == 1) {
            ridiculousRelay_MarkerX[6] = o->trans.x;
        }
    } else {
        Hu3DModelAttrChange(o->model[0], 4, 4);
        Hu3DModelAttrChange(o->model[1], 4, 4);
    }
    ridiculousRelay_Progress[3] = (ridiculousRelay_Leg >= 3) ? 1.0f : (ridiculousRelay_Distance[3] < 0.0f) ? 0.0f
                                                                                                                         : (ridiculousRelay_Distance[3] - 1275.0) / 593.75;
    ridiculousRelay_Progress[3] = (ridiculousRelay_Progress[3] >= 1.0f || ridiculousRelay_FinishStep[1] != 0) ? 1.0f : (ridiculousRelay_Progress[3] < 0.0f) ? 0.0f
                                                                                                                                                                      : ridiculousRelay_Progress[3];
    CenterM[0].x = (CenterM[0].x > 3750.0) ? 3750.0f : CenterM[0].x;
    CenterM[1].x = (CenterM[1].x > 3750.0) ? 3750.0f : CenterM[1].x;
    {
        f32 x;
        f32 y;

        i = (CenterM[1].x < 1875.0) ? 0 : 1;
        x = (2.0 * ((i + 1) * 5000) + 950.0) * 0.125;
        if (ridiculousRelay_HandOffTime[i] < 10) {
            y = 0.125 * (ridiculousRelay_HandOffTime[i] * ridiculousRelay_HandOffTime[i] / 100.0 * 100.0) + -46.875;
        } else if (ridiculousRelay_HandOffTime[i] < 30) {
            y = ((ridiculousRelay_HandOffTime[i] - 10) * 36 + 100) * 0.125 + -46.875;
        } else if ((ridiculousRelay_HandOffTime[i] - 30) * (ridiculousRelay_HandOffTime[i] - 30) * 2 < 460) {
            y = (460 - (ridiculousRelay_HandOffTime[i] - 30) * (ridiculousRelay_HandOffTime[i] - 30) * 2) * 0.125 + -46.875;
        } else {
            y = -46.875f;
        }
        omSetTra(ridiculousRelay_StageObj, x, y, 0.0f);
        Hu3DModelPosSet(ridiculousRelay_StageObj->model[1], (2.0 * ((i + 1) * 5000) + 150.0) * 0.125, -25.0f, 0.0f);
    }
    ridiculousRelay_HandOffTime[0] += (ridiculousRelay_HandOffTime[0] != 0 && ridiculousRelay_HandOffTime[0] < 24) || (ridiculousRelay_HandOffTime[0] >= 30 && ridiculousRelay_HandOffTime[0] < 45);
    if (ridiculousRelay_HandOffTime[1] == 44) {
        HuAudFXPlay(0x334);
    }
    ridiculousRelay_HandOffTime[1] += (ridiculousRelay_HandOffTime[1] != 0 && ridiculousRelay_HandOffTime[1] < 20) || (ridiculousRelay_HandOffTime[1] >= 30 && ridiculousRelay_HandOffTime[1] < 45);
    if (ridiculousRelay_HandOffTime[1] == 20 && CenterM[1].x > 2721.875) {
        ridiculousRelay_HandOffTime[1] = 30;
    }
    if (ridiculousRelay_RaceTime < 123) {
        CenterM[0].x = CenterM[0].x * 0.75 + 14.5718165000000006;
        CenterM[1].x = CenterM[1].x * 0.75 + 14.5718165000000006;
    }
    ridiculousRelay_Distance[0] = (ridiculousRelay_Distance[0] < -2000.0f) ? -2000.0f : ridiculousRelay_Distance[0];
    ridiculousRelay_BackScroll[0] = CenterM[0].x / 0.125 / 100.0 * 16.0;
    if (CenterM[0].x < 3750.0) {
        ridiculousRelay_FarScrollSpeed = (ridiculousRelay_Speed[0] - 35.0f) / 10.0 * 0.25 - 0.5;
    }
    ridiculousRelay_FarScrollSpeed = 0.0f;
    ridiculousRelay_SkyScroll += 0.0f;
    ridiculousRelay_SkyScroll -= (ridiculousRelay_SkyScroll >= 320.0f) ? 320.0f : 0.0f;
    ridiculousRelay_SkyScroll += (ridiculousRelay_SkyScroll < 0.0f) ? 320.0f : 0.0f;
    ridiculousRelay_BackScroll[1] = CenterM[1].x / 0.125 / 100.0 * 16.0;
    for (i = 0; i < 7; i++) {
        if (ridiculousRelay_MarkerX[i] != 0.0f) {
            ridiculousRelay_MarkerX[i] = ridiculousRelay_ScreenXGet(ridiculousRelay_MarkerX[i]);
        }
    }
    ridiculousRelay_RaceTime++;
    ridiculousRelay_PrevCamX[0] = prevCam[0];
    ridiculousRelay_PrevCamX[1] = prevCam[1];
}

// Play a sound if sound effects are on.
s16 ridiculousRelay_SePlay(s16 seNo) {
    if (D_800A1902_main == 0) {
        return 0;
    }
    if (seNo == 0) {
        return 0;
    }
    return HuAudFXPlayPlayer(seNo, 0);
}

// Play a sound in the voice of a player's character.
s16 ridiculousRelay_CharSePlay(s16 seNo, s16 player) {
    if (D_800A1902_main == 0) {
        return 0;
    }
    if (seNo == 0) {
        return 0;
    }
    return HuAudFXPlayPlayer(seNo + GwPlayer[player].chr + 1, 0);
}
