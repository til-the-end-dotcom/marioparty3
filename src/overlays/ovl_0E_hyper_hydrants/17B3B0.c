#include "common.h"
#include "hyperHydrants.h"

void hyperHydrants_CameraSet(s32);

typedef struct MinigameSetupInfo {
    /* 0x00 */ u8 unk_00; // state
    /* 0x01 */ u8 unk_01; // type: which start and finish messages
    /* 0x02 */ u8 unk_02; // timerMode: 1 counts down
    /* 0x03 */ u8 unk_03; // timeDisplay: 2 shows seconds
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06; // resultType: 1 a team wins, 4 draw
    /* 0x07 */ char unk_07;
    /* 0x08 */ s32 unk_08[4];
    /* 0x18 */ u8 unk_18[4]; // winners
    /* 0x1C */ s16 unk_1C; // openDelay
    /* 0x1E */ s16 unk_1E; // timer, in frames
    /* 0x20 */ s16 unk_20; // timeLimit
    /* 0x22 */ s16 unk_22; // finishDelay
    /* 0x24 */ s16 unk_24; // closeDelay
} MinigameSetupInfo;
extern s16 D_800EB932_minigame;

u8 MgFlowStateGet(void);
extern omObjData *hyperHydrants_BigFireballs;
extern s32 hyperHydrants_MaskRadius;
void hyperHydrants_SpotlightDraw(void);

void HuAudFXPanSet(s16, s16);

typedef struct HyperHydrantsBounce {
    char pad0[3];
    s8 state;
    char pad4[0x10];
    f32 jumpAngle;
} HyperHydrantsBounce;

extern f32 hyperHydrants_CameraZ;
extern f32 hyperHydrants_CameraLookZ;

extern s16 D_800EBE28_minigame;
extern u8 D_800EBEB0_minigame[];
extern s16 D_800EC1B8_minigame;
extern s16 D_800EC280_minigame;
extern omObjData *D_800EC598_minigame[];
extern MinigameSetupInfo hyperHydrants_FlowData;
extern omObjData *hyperHydrants_Flames[2][5];
extern s8 hyperHydrants_FlameLayout;
void Hu3DGridHitListInit(void *, s32);
void func_800E1804_minigame(void);
void MgFlowInit(void *);
void hyperHydrants_ScreenSplitSet(void);
void hyperHydrants_FlowDataSet(MinigameSetupInfo *);
void hyperHydrants_CamerasUpdate(void);
void hyperHydrants_FlowUpdate(void);
void hyperHydrants_PlayerInit(omObjData *);
void hyperHydrants_SprayInit(omObjData *);
void hyperHydrants_BigFireballInit(omObjData *);
void hyperHydrants_FlameInit(omObjData *);
void hyperHydrants_HoseInit(omObjData *);
void hyperHydrants_SpotlightCreate(omObjData *);
void hyperHydrants_ScoreCreate(omObjData *);

// Entry point: split the screen and create the flames, sprays, players and hoses.
void hyperHydrants_OvlEntry(void) {
    omObjData *obj;
    s32 i;
    s32 j;

    Hu3DAnimInit(32);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 0x40);
    HmfSprInit(0x40);
    omInitObjMan(32, 0);
    omSysObjInit();
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    func_800E1804_minigame();
    hyperHydrants_ScreenSplitSet();
    hyperHydrants_FlowDataSet(&hyperHydrants_FlowData);
    MgFlowInit(&hyperHydrants_FlowData);
    HmfLightColorSet(1, 0x40, 0x40, 0x40);
    HmfLightDirSet(1, 0.0f, 0.0f, 100.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, (void (*)(omObjData *))hyperHydrants_CamerasUpdate);
    omSetStatBit(obj, 0xA0);
    ((void (*)(omObjData *))hyperHydrants_CamerasUpdate)(obj);
    omSetStatBit(omAddObj(0, 0, 0, -1, (void (*)(omObjData *))hyperHydrants_FlowUpdate), 0xA0);
    for (j = 0; j < 2; j++) {
        (&hyperHydrants_BigFireballs)[j] = omAddObj(0, 2, 0, -1, hyperHydrants_BigFireballInit);
    }
    i = 0;
    hyperHydrants_FlameLayout = (rand8() & 0xFF) * 3 >> 8;
    for (; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            hyperHydrants_Flames[i][j] = omAddObj(0, 3, 0, -1, hyperHydrants_FlameInit);
        }
    }
    for (j = 0; j < 2; j++) {
        omAddObj(1, 10, 0, -1, hyperHydrants_SprayInit);
    }
    omAddObj(1, 0, 0, -1, hyperHydrants_SpotlightCreate);
    for (j = 0; j < 4; j++) {
        D_800EC598_minigame[(u16)D_800EC280_minigame++] = omAddObj(2, 3, 5, -1, hyperHydrants_PlayerInit);
    }
    for (j = 0; j < 2; j++) {
        omAddObj(3, 6, 0, -1, hyperHydrants_HoseInit);
    }
    omAddObj(3, 0, 0, -1, hyperHydrants_ScoreCreate);
    WipeCreateIn(0xFF, 16);
}

// Settings for the shared minigame flow: a 30 second countdown.
void hyperHydrants_FlowDataSet(MinigameSetupInfo *info) {
    s32 i;

    D_800EB932_minigame = 10;
    info->unk_00 = 0;
    info->unk_01 = 1;
    info->unk_02 = 1;
    info->unk_03 = 2;
    info->unk_04 = 0;
    info->unk_05 = 0;
    info->unk_06 = 9;
    info->unk_1C = 80;
    info->unk_1E = 900;
    info->unk_20 = -1;
    info->unk_22 = 75;
    info->unk_24 = 150;
    for (i = 0; i < 4; i++) {
        info->unk_08[i] = 0;
        info->unk_18[i] = 0xFF;
    }
}

// Set both halves' cameras.
void hyperHydrants_CamerasUpdate(void) {
    hyperHydrants_CameraSet(0);
    hyperHydrants_CameraSet(1);
}

// Set one camera while easing where it looks.
void hyperHydrants_CameraMoveSet(s32 arg0) {
    s8 cam = arg0;
    Vec pos;
    Vec target;
    Vec up;

    if (cam == 0) {
        pos.x = -850.0f;
    } else {
        pos.x = 850.0f;
    }
    pos.y = 1046.895f;
    pos.z = hyperHydrants_CameraZ;
    if (cam == 0) {
        target.x = -850.0f;
    } else {
        target.x = 850.0f;
    }
    target.y = 0.0f;
    hyperHydrants_CameraLookZ += 2.0f;
    if (hyperHydrants_CameraLookZ > 0.0f) {
        hyperHydrants_CameraLookZ = 0.0f;
    }
    target.z = hyperHydrants_CameraLookZ;
    up.x = 0.0f;
    up.y = 1050.25f;
    up.z = 566.575f;
    Hu3DCamSetPositionOrientation(cam, &pos, &target, &up);
    Hu3DCamUpdateMtx(cam);
}

// Point one half's camera at its team.
void hyperHydrants_CameraSet(s32 arg0) {
    s8 cam = arg0;
    Vec pos;
    Vec target;
    Vec up;

    if (cam == 0) {
        pos.x = -850.0f;
    } else {
        pos.x = 850.0f;
    }
    pos.y = 1046.895f;
    pos.z = 570.285f;
    if (cam == 0) {
        target.x = -850.0f;
    } else {
        target.x = 850.0f;
    }
    target.y = 0.0f;
    target.z = -375.0f;
    up.x = 0.0f;
    up.y = 1050.25f;
    up.z = 566.575f;
    Hu3DCamSetPositionOrientation(cam, &pos, &target, &up);
    Hu3DCamUpdateMtx(cam);
}

// Left and right halves of the screen, one camera each.
void hyperHydrants_ScreenSplitSet(void) {
    omCameraInit(2);
    omCameraViewAddMulti(2);
    ScissorSet(0, 0.0f, 0.0f, 160.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 320.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 35.883f, 80.0f, 8000.0f);
    ScissorSet(1, 160.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 960.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(1, 35.883f, 80.0f, 8000.0f);
}

extern s32 hyperHydrants_ExitFrames;
extern s8 hyperHydrants_QuitF;
extern s16 D_800EB930_minigame;
extern u8 D_800D6A90_main;
extern u16 D_800A1906_main;
void HuAudFXStopAll(void);
void func_800E1840_minigame(void);
void MgFlowStateSet(s32);
u8 MgFlowUpdate(void);

// Handle quitting, run the minigame flow and leave when it ends.
void hyperHydrants_FlowUpdate(void) {
    if (omPauseChk() + D_800D6A90_main == 0) {
        if (hyperHydrants_QuitF == 0 && D_800D530C_main == 1) {
            HuAudFXStopAll();
            if (!(D_800A1906_main & 4)) {
                HuAudSeqFadeOut(30);
            } else {
                HuAudSeqStop();
            }
            MgFlowStateSet(5);
            hyperHydrants_QuitF = 1;
        }
        func_800E1840_minigame();
        switch (MgFlowUpdate()) {
            case 0:
                D_800EB930_minigame = 0x34;
                break;
            case 5:
                if (hyperHydrants_ExitFrames == 0) {
                    WipeCreateOut(0, 20);
                } else if (WipeStatGet() == 0 && !(D_800A1906_main & 4)) {
                    omOvlReturnEx(1);
                }
                hyperHydrants_ExitFrames++;
                break;
            case 1:
                break;
            case 2:
                break;
            case 3:
                break;
            case 4:
                break;
        }
    }
}

typedef struct HyperHydrantsPlayer {
    /* 0x00 */ f32 nozzleSin;
    /* 0x04 */ f32 nozzleCos;
    /* 0x08 */ f32 hoseSin;
    /* 0x0C */ f32 hoseCos;
    /* 0x10 */ u8 stroke;
    /* 0x11 */ char unk11;
    /* 0x12 */ u16 lastButton;
    /* 0x14 */ char unk14[4];
    /* 0x18 */ s16 pumpCount;
    /* 0x1A */ s16 pumpTimer;
    /* 0x1C */ u8 blink;
    /* 0x1D */ char unk1D;
    /* 0x1E */ s16 unk1E;
} HyperHydrantsPlayer;

typedef struct HyperHydrantsPlayerObj {
    /* 0x000 */ char unk000[0x57];
    /* 0x057 */ s8 pad;
    /* 0x058 */ char unk058;
    /* 0x059 */ s8 player;
    /* 0x05A */ char unk05A[0xFE];
    /* 0x158 */ HyperHydrantsPlayer *hydrant;
} HyperHydrantsPlayerObj;

extern s32 D_800A178C_main[][6];
extern Vec hyperHydrants_LeftAimerPos;
extern Vec hyperHydrants_LeftPumperPos;
extern Vec hyperHydrants_RightAimerPos;
extern Vec hyperHydrants_RightPumperPos;
extern s8 hyperHydrants_PlayerNo;
extern u8 hyperHydrants_UnusedRandom;
extern s8 hyperHydrants_LeftPumper;
extern s8 hyperHydrants_RightPumper;
extern s8 hyperHydrants_LeftAimer;
extern s8 hyperHydrants_RightAimer;
extern s16 hyperHydrants_LeftHoseSound;
extern s16 hyperHydrants_RightHoseSound;
void hyperHydrants_PlayerUpdate(omObjData *);
s16 hyperHydrants_SoundPlay(s16 fx, s16 right, s8 positional, s16 player);
void Hu3DModelPrimColorSet(s16, s32, s32, s32, s32);
void Hu3DModelEnvColorSet(s16, s32, s32, s32, s32);

// Create a player as a hose aimer or a pumper, by their place in the team.
void hyperHydrants_PlayerInit(omObjData *obj) {
    HyperHydrantsPlayerObj *data;
    HyperHydrantsPlayer *work;
    s8 chr;
    u32 modelDir;
    s32 modelFile;

    chr = GwPlayer[hyperHydrants_PlayerNo].chr;
    modelDir = D_800A178C_main[chr][0];
    modelFile = D_800A178C_main[chr][1];
    MgShadowTypeSet(1);
    MgPlayerCreate(obj, modelDir, modelFile, (u16)hyperHydrants_PlayerNo, 0xAC9, 0xAD9);
    data = obj->data;
    obj->rot.x = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    data->hydrant = HuMemAllocTag(0x20, 0x7918);
    memset(obj->data, 0, 0x20);
    work = data->hydrant;
    work->pumpCount = 0;
    work->pumpTimer = 0;
    work->stroke = PUMP_STILL;
    work->lastButton = 0x4000;
    work->unk1E = 0;
    work->blink = 0;
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 0x14));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 0x7B));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x36));
    if (hyperHydrants_PlayerNo == 0) {
        hyperHydrants_UnusedRandom = (rand8() & 0xFF) * 5U >> 7;
    }
    switch (GwPlayer[data->player].group) {
        case 0:
            obj->trans.x = hyperHydrants_LeftAimerPos.x;
            obj->trans.y = hyperHydrants_LeftAimerPos.y;
            obj->trans.z = hyperHydrants_LeftAimerPos.z;
            hyperHydrants_LeftAimer = data->player;
            obj->rot.y = 180.0f;
            obj->model[2] = ModelRead3(0x2F0004, 0xA99);
            Hu3DModelRotSet(obj->model[2], obj->rot.x, obj->rot.y, obj->rot.z);
            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[2]].unk02, 0, 1, 2);
            Hu3DModelPosSet(obj->model[2], obj->trans.x, 0.0f, obj->trans.z);
            Hu3DModelCameraSet(obj->model[0], 1);
            Hu3DModelCameraSet(obj->model[1], 1);
            Hu3DModelCameraSet(obj->model[2], 1);
            HuAudFXVolSet(hyperHydrants_LeftHoseSound = hyperHydrants_SoundPlay(0x369, 0, 1, data->player), 0);
            break;
        case 1:
            obj->trans.x = hyperHydrants_LeftPumperPos.x;
            obj->trans.y = hyperHydrants_LeftPumperPos.y;
            obj->trans.z = hyperHydrants_LeftPumperPos.z;
            hyperHydrants_LeftPumper = data->player;
            obj->rot.y = 0.0f;
            obj->model[2] = ModelRead3(0x2F0005, 0xA89);
            Hu3DModelAttrChange(obj->model[2], 0x10000, 0x10000);
            Hu3DModelPrimColorSet(obj->model[2], 0, 0, 0, 0);
            Hu3DModelEnvColorSet(obj->model[2], 0x10, 0x10, 0x10, 0);
            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[1]].unk02, 0, 1, 2);
            if ((modelDir >> 16) == 6) { // Donkey Kong stands further back
                obj->trans.z -= 48.7f;
                Hu3DModelPosSet(obj->model[2], obj->trans.x, 0.0f, obj->trans.z + 48.7f);
            } else {
                Hu3DModelPosSet(obj->model[2], obj->trans.x, 0.0f, obj->trans.z);
            }
            Hu3DModelCameraSet(obj->model[0], 1);
            Hu3DModelCameraSet(obj->model[1], 1);
            Hu3DModelCameraSet(obj->model[2], 1);
            break;
        case 2:
            obj->trans.x = hyperHydrants_RightAimerPos.x;
            obj->trans.y = hyperHydrants_RightAimerPos.y;
            obj->trans.z = hyperHydrants_RightAimerPos.z;
            hyperHydrants_RightAimer = data->player;
            obj->rot.y = 180.0f;
            obj->model[2] = ModelRead3(0x2F0006, 0xA99);
            Hu3DModelRotSet(obj->model[2], obj->rot.x, obj->rot.y, obj->rot.z);
            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[2]].unk02, 0, 1, 2);
            Hu3DModelPosSet(obj->model[2], obj->trans.x, 0.0f, obj->trans.z);
            Hu3DModelCameraSet(obj->model[0], 2);
            Hu3DModelCameraSet(obj->model[1], 2);
            Hu3DModelCameraSet(obj->model[2], 2);
            HuAudFXVolSet(hyperHydrants_RightHoseSound = hyperHydrants_SoundPlay(0x369, 1, 1, data->player), 0);
            break;
        case 3:
            obj->trans.x = hyperHydrants_RightPumperPos.x;
            obj->trans.y = hyperHydrants_RightPumperPos.y;
            obj->trans.z = hyperHydrants_RightPumperPos.z;
            hyperHydrants_RightPumper = data->player;
            obj->rot.y = 0.0f;
            obj->model[2] = ModelRead3(0x2F0007, 0xA89);
            Hu3DModelAttrChange(obj->model[2], 0x10000, 0x10000);
            Hu3DModelPrimColorSet(obj->model[2], 0, 0, 0, 0);
            Hu3DModelEnvColorSet(obj->model[2], 0x10, 0x10, 0x10, 0);
            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[1]].unk02, 0, 1, 2);
            if ((modelDir >> 16) == 6) { // Donkey Kong stands further back
                obj->trans.z -= 48.7f;
                Hu3DModelPosSet(obj->model[2], obj->trans.x, 0.0f, obj->trans.z + 48.7f);
            } else {
                Hu3DModelPosSet(obj->model[2], obj->trans.x, 0.0f, obj->trans.z);
            }
            Hu3DModelCameraSet(obj->model[0], 2);
            Hu3DModelCameraSet(obj->model[1], 2);
            Hu3DModelCameraSet(obj->model[2], 2);
            break;
    }
    work->nozzleSin = sindf(obj->rot.y - 40.0f);
    work->nozzleCos = cosdf(obj->rot.y - 40.0f);
    work->hoseSin = sindf(obj->rot.y - 140.0f);
    work->hoseCos = cosdf(obj->rot.y - 140.0f);
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    Hu3DMotionTimeSet(obj->model[2], 0);
    obj->func = hyperHydrants_PlayerUpdate;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    hyperHydrants_PlayerNo++;
}

extern s8 hyperHydrants_Pressure[];
extern u8 hyperHydrants_LeftScore;
extern u8 hyperHydrants_RightScore;
extern s16 D_800EB934_minigame;
s32 MgFlowTimeGet();
void hyperHydrants_PumpUpdate(omObjData *obj);

// Per frame: pump or aim, choose the winners and play the reactions.
void hyperHydrants_PlayerUpdate(omObjData *obj) {
    HyperHydrantsPlayerObj *data;
    HyperHydrantsPlayer *work;
    s16 side;
    s32 voiceChr;

    switch (MgFlowStateGet()) {
        case 0:
        case 1:
            Hu3DMotionTimeSet(obj->model[2], HmfModelData[obj->model[0]].unk40);
            break;
        case 2:
            data = obj->data;
            work = data->hydrant;
            if (data->player == hyperHydrants_LeftPumper || data->player == hyperHydrants_RightPumper) {
                hyperHydrants_PumpUpdate(obj);
                break;
            }
            if (!(GwPlayer[data->player].stat & 1)) {
                if (((D_800CBB6E_main[data->pad] < 0) ? -D_800CBB6E_main[data->pad] : D_800CBB6E_main[data->pad]) > 0 && obj->rot.y > 120.0f && obj->rot.y < 240.0f) {
                    Hu3DMotionAttrChange(obj->model[0], 1, 2);
                } else {
                    Hu3DMotionAttrChange(obj->model[0], 1, 1);
                }
            }
            work->nozzleSin = sindf(obj->rot.y - 40.0f);
            work->nozzleCos = cosdf(obj->rot.y - 40.0f);
            work->hoseSin = sindf(obj->rot.y - 140.0f);
            work->hoseCos = cosdf(obj->rot.y - 140.0f);
            side = data->player != hyperHydrants_LeftAimer;
            switch (hyperHydrants_Pressure[side]) {
                case 0:
                    HuAudFXVolSet((&hyperHydrants_LeftHoseSound)[side], 0);
                    break;
                case 1:
                    HuAudFXVolSet((&hyperHydrants_LeftHoseSound)[side], 0x54);
                    HuAudFXPitchSet((&hyperHydrants_LeftHoseSound)[side], -300);
                    break;
                case 2:
                    HuAudFXVolSet((&hyperHydrants_LeftHoseSound)[side], 0x5B);
                    HuAudFXPitchSet((&hyperHydrants_LeftHoseSound)[side], -200);
                    break;
                case 3:
                    HuAudFXVolSet((&hyperHydrants_LeftHoseSound)[side], 0x62);
                    HuAudFXPitchSet((&hyperHydrants_LeftHoseSound)[side], -100);
                    break;
                case 4:
                    HuAudFXVolSet((&hyperHydrants_LeftHoseSound)[side], 0x70);
                    HuAudFXPitchSet((&hyperHydrants_LeftHoseSound)[side], 100);
                    break;
                case 5:
                    HuAudFXVolSet((&hyperHydrants_LeftHoseSound)[side], 0x77);
                    HuAudFXPitchSet((&hyperHydrants_LeftHoseSound)[side], 200);
                    break;
                default:
                    HuAudFXVolSet((&hyperHydrants_LeftHoseSound)[side], 0x7F);
                    HuAudFXPitchSet((&hyperHydrants_LeftHoseSound)[side], 300);
                    break;
            }
            break;
        case 3:
            data = obj->data;
            if ((u16)MgFlowTimeGet() == 0) {
                side = 0;
                HuAudFXStop((&hyperHydrants_LeftHoseSound)[side]);
                HuAudFXStop((&hyperHydrants_LeftHoseSound)[side + 1]);
                HuAudFXPlay(0x36B);
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].unk02, 0, 0x1E, 2);
                Hu3DModelAttrChange(obj->model[2], 4, 4);
                switch (GwPlayer[data->player].group) {
                    case 0:
                    case 1:
                        if ((s8)hyperHydrants_LeftScore > (s8)hyperHydrants_RightScore) {
                            hyperHydrants_FlowData.unk_06 = 1;
                            if (hyperHydrants_FlowData.unk_18[0] == 0xFF) {
                                hyperHydrants_FlowData.unk_18[0] = data->player;
                            } else {
                                hyperHydrants_FlowData.unk_18[1] = data->player;
                            }
                        } else if ((s8)hyperHydrants_LeftScore == (s8)hyperHydrants_RightScore) {
                            hyperHydrants_FlowData.unk_06 = 4;
                        }
                        break;
                    case 2:
                    case 3:
                        if ((s8)hyperHydrants_LeftScore < (s8)hyperHydrants_RightScore) {
                            hyperHydrants_FlowData.unk_06 = 1;
                            if (hyperHydrants_FlowData.unk_18[0] == 0xFF) {
                                hyperHydrants_FlowData.unk_18[0] = data->player;
                            } else {
                                hyperHydrants_FlowData.unk_18[1] = data->player;
                            }
                        } else if ((s8)hyperHydrants_LeftScore == (s8)hyperHydrants_RightScore) {
                            hyperHydrants_FlowData.unk_06 = 4;
                        }
                        break;
                }
            }
            if (((obj->rot.y > 0.0f) ? obj->rot.y : 0.0f - obj->rot.y) > 20.0f) {
                obj->rot.y -= 20.0f;
            } else {
                obj->rot.y = 0.0f;
            }
            if (((u32)D_800A178C_main[GwPlayer[data->player].chr][0] >> 16) == 6 && (hyperHydrants_LeftPumper == data->player || hyperHydrants_RightPumper == data->player)) {
                obj->trans.z += 5.0f;
                if (obj->trans.z > 18.7f) {
                    obj->trans.z = 18.7f;
                }
                Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
            }
            break;
        case 4:
            if (D_800EB934_minigame != 0) {
                data = obj->data;
                if (data->player == hyperHydrants_FlowData.unk_18[0] || data->player == hyperHydrants_FlowData.unk_18[1]) {
                    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[3]].unk02, 0, 0x1E, 2);
                    switch (GwPlayer[data->player].chr) {
                        case 0:
                        default:
                            voiceChr = 2;
                            break;
                        case 1:
                            voiceChr = 3;
                            break;
                        case 2:
                            voiceChr = 7;
                            break;
                        case 3:
                            voiceChr = 4;
                            break;
                        case 4:
                            voiceChr = 5;
                            break;
                        case 5:
                            voiceChr = 6;
                            break;
                        case 6:
                            voiceChr = 8;
                            break;
                        case 7:
                            voiceChr = 9;
                            break;
                    }
                    CharVoicePlay((voiceChr << 16) | 0x2F);
                    GwPlayer[data->player].bonusCoin += 10;
                } else {
                    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[4]].unk02, 0, 0x1E, 2);
                }
            } else if (HmfModelData[obj->model[0]].unk40 >= 118.0f) {
                Hu3DMotionAttrChange(obj->model[0], 1, 1);
            }
            break;
        case 5:
            break;
    }
}

extern s16 hyperHydrants_PumpIdleFrames[];

// A pumper alternates A and B (or Z) to build up water pressure.
void hyperHydrants_PumpUpdate(omObjData *obj) {
    HyperHydrantsPlayerObj *data;
    HyperHydrantsPlayer *work;
    f32 frame;
    f32 lastFrame;
    s16 side;
    u16 pressedBZ;
    u16 pressedA;
    s16 press;
    s8 roll;

    pressedA = 0;
    data = obj->data;
    work = data->hydrant;
    frame = HmfModelData[obj->model[0]].unk40;
    lastFrame = D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02;
    side = (GwPlayer[data->player].group < 2) ^ 1;
    pressedBZ = 0;
    if (GwPlayer[data->player].stat & 1) {
        if (frame == lastFrame || frame == 0.0f) {
            roll = (u32)((rand8() & 0xFF) * 25) >> 6;
            switch (GwPlayer[data->player].cpu_difficulty) {
                case 3:
                    press = 1;
                    break;
                case 2:
                    press = roll < 90;
                    break;
                case 1:
                default:
                    press = roll < 40;
                    break;
                case 0:
                    press = roll < 30;
                    break;
            }
            if (hyperHydrants_Pressure[side] == 0) {
                hyperHydrants_Pressure[side] = 1;
                press = 1;
            }
        } else {
            press = 0;
        }
        if (press) {
            if (frame == lastFrame) {
                pressedBZ = 1;
            } else if (frame == 0.0f) {
                pressedA = 1;
            }
        }
    } else {
        pressedA = D_800D5558_main[data->pad] >> 15;
        pressedBZ = (D_800D5558_main[data->pad] & 0x6000) != 0;
    }
    if (pressedA && pressedBZ) {
        if (work->lastButton == 0x8000) {
            pressedA = 0;
        } else if (work->lastButton == 0x4000) {
            pressedBZ = 0;
        }
    } else if (pressedA) {
        if (work->lastButton == 0x8000) {
            pressedA = 0;
        }
    } else if (pressedBZ) {
        if (work->lastButton == 0x4000) {
            pressedBZ = 0;
        }
    }
    if (pressedA) {
        Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[1]].unk02, frame, 1, 2);
        work->stroke = PUMP_STROKE_A;
        hyperHydrants_SoundPlay(0x368, side, 1, data->player);
        work->lastButton = 0x8000;
    } else if (pressedBZ) {
        Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[1]].unk02, frame, 1, 4);
        work->stroke = PUMP_STROKE_B;
        hyperHydrants_SoundPlay(0x367, side, 1, data->player);
        work->lastButton = 0x4000;
    }
    if ((s8)work->stroke == PUMP_STROKE_A) {
        if (work->pumpCount < 9) {
            work->pumpCount++;
        }
        if (frame >= lastFrame - 2.0f) {
            Hu3DMotionAttrChange(obj->model[0], 1, 1);
            Hu3DMotionAttrChange(obj->model[2], 1, 1);
            frame = lastFrame;
            work->stroke = PUMP_STILL;
        }
        hyperHydrants_PumpIdleFrames[side] = 0;
    } else if ((s8)work->stroke == PUMP_STROKE_B) {
        lastFrame = 0.0f;
        if (frame == lastFrame) {
            Hu3DMotionAttrChange(obj->model[0], 1, 1);
            Hu3DMotionAttrChange(obj->model[2], 1, 1);
            frame = lastFrame;
            work->stroke = PUMP_STILL;
        } else {
            work->blink = 0;
        }
        hyperHydrants_PumpIdleFrames[side] = 0;
    } else {
        if (work->pumpCount == 0) {
            hyperHydrants_Pressure[side] = 0;
        } else if (work->pumpCount < 2) {
            hyperHydrants_Pressure[side] = 1;
        } else if (work->pumpCount < 3) {
            hyperHydrants_Pressure[side] = 2;
        } else if (work->pumpCount < 4) {
            hyperHydrants_Pressure[side] = 3;
        } else if (work->pumpCount < 6) {
            hyperHydrants_Pressure[side] = 4;
        } else if (work->pumpCount < 8) {
            hyperHydrants_Pressure[side] = 5;
        } else {
            hyperHydrants_Pressure[side] = 6;
        }
        if (hyperHydrants_PumpIdleFrames[side] >= 2 && work->pumpCount > 0) {
            work->pumpCount--;
        }
        hyperHydrants_PumpIdleFrames[side]++;
    }
    Hu3DMotionTimeSet(obj->model[0], frame);
    Hu3DMotionTimeSet(obj->model[2], frame);
    if (frame == 0.0f) {
        work->blink ^= 1;
    } else {
        work->blink = 0;
    }
    if ((s8)work->blink != 0) {
        Hu3DModelPrimColorSet(obj->model[2], 0x40, 0x40, 0x40, 0);
        Hu3DModelEnvColorSet(obj->model[2], 0, 0, 0, 0);
    } else {
        Hu3DModelPrimColorSet(obj->model[2], 0, 0, 0, 0);
        Hu3DModelEnvColorSet(obj->model[2], 0x10, 0x10, 0x10, 0);
    }
    if (work->pumpTimer >= 31) {
        hyperHydrants_Pressure[side] = ((u8 *)&work->pumpCount)[1];
        work->pumpTimer = 0;
        work->pumpCount = 0;
    } else {
        work->pumpTimer++;
    }
}

typedef struct HyperHydrantsNozzle {
    /* 0x00 */ s16 spread;
    /* 0x04 */ f32 angle;
    /* 0x08 */ f32 speed;
} HyperHydrantsNozzle;
typedef struct HyperHydrantsSprayData {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ f32 side;
} HyperHydrantsSprayData;
extern s8 hyperHydrants_SprayNo;
void hyperHydrants_AimUpdate(omObjData *);
void hyperHydrants_SprayDraw(s16 model);
void HuParticleSetup(s16, s32, s32, void (*)(void));

// Create one team's water spray.
void hyperHydrants_SprayInit(omObjData *obj) {
    omObjData *player;
    HyperHydrantsNozzle *aim;

    obj->work[0] = hyperHydrants_SprayNo;
    obj->func = hyperHydrants_AimUpdate;
    obj->model[0] = ModelRead3(0x2F000B, 0x689);
    if (hyperHydrants_SprayNo == 0) {
        player = D_800EC598_minigame[(s8)hyperHydrants_LeftAimer];
        Hu3DModelCameraSet(obj->model[0], 1);
    } else {
        player = D_800EC598_minigame[(s8)hyperHydrants_RightAimer];
        Hu3DModelCameraSet(obj->model[0], 2);
    }
    obj->trans.x = player->trans.x;
    obj->trans.z = player->trans.z;
    obj->trans.y = 40.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelObjAllAttrChange(obj->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    HuParticleSetup(obj->model[0], -1, 0, hyperHydrants_SprayDraw);
    aim = HuMemAllocTag(sizeof(HyperHydrantsNozzle), 0x7918);
    obj->data = aim;
    memset(aim, 0, sizeof(HyperHydrantsNozzle));
    aim->spread = 5;
    aim->angle = 180.0f;
    aim->speed = 50.0f;
    ((HyperHydrantsSprayData *)HmfModelData[obj->model[0]].unkBC)->side = hyperHydrants_SprayNo;
    hyperHydrants_SprayNo++;
}

extern s8 hyperHydrants_SprayWidth[];
f32 atan2df(f32, f32);
typedef struct HyperHydrantsAim {
    /* 0x00 */ s16 spread;
    /* 0x04 */ f32 angle;
    /* 0x08 */ f32 speed;
} HyperHydrantsAim;
struct HyperHydrantsEmit;
void hyperHydrants_SprayEmit(s16 model, Vec *pos, struct HyperHydrantsEmit *param, s8 n);

#define HYDRANTS_ABS(x) (((x) < 0) ? -(x) : (x))

// An aimer turns the hose and sprays; holding A widens the spray.
void hyperHydrants_AimUpdate(omObjData *obj) {
    omObjData *player;
    omObjData *flame;
    HyperHydrantsPlayerObj *pdata;
    HyperHydrantsPlayer *work;
    HyperHydrantsAim *aim;
    Vec pos;
    f32 angle;
    f32 maxZ;
    f32 scale;
    s16 i;
    s16 nearest;
    s16 nearCount;
    s8 side;
    u8 aimerNo;
    u8 pad;
    s8 dropCount;
    s16 maxSpread;

    if (MgFlowStateGet() != 2) {
        return;
    }
    if (obj->work[0] == 0) {
        side = 0;
        if (hyperHydrants_Pressure[0] == 0) {
            return;
        }
        aimerNo = hyperHydrants_LeftAimer;
    } else {
        side = 1;
        if (hyperHydrants_Pressure[1] == 0) {
            return;
        }
        aimerNo = hyperHydrants_RightAimer;
    }
    player = D_800EC598_minigame[(s8)aimerNo];
    pdata = player->data;
    work = pdata->hydrant;
    pad = pdata->pad;
    aim = obj->data;
    nearCount = 0;
    if (GwPlayer[(s8)aimerNo].stat & 1) {
        maxZ = -1000.0f;
        nearest = 4;
        for (i = 0; i < 5; i++) {
            if (maxZ < hyperHydrants_Flames[side][i]->trans.z) {
                maxZ = hyperHydrants_Flames[side][i]->trans.z;
                nearest = i;
            }
            if (hyperHydrants_Flames[side][i]->trans.z >= -250.0f) {
                nearCount++;
            }
        }
        flame = hyperHydrants_Flames[side][nearest];
        angle = atan2df(flame->trans.x - D_800EC598_minigame[(s8)aimerNo]->trans.x,
                      flame->trans.z - D_800EC598_minigame[(s8)aimerNo]->trans.z);
        while (angle >= 360.0f) {
            angle -= 360.0f;
        }
        while (angle < 0.0f) {
            angle += 360.0f;
        }
        if (HYDRANTS_ABS((s32)angle - aim->angle) > 5.0f) {
            Hu3DMotionAttrChange(D_800EC598_minigame[(s8)aimerNo]->model[0], 1, 2);
            switch (GwPlayer[(s8)aimerNo].cpu_difficulty) {
                case 3:
                    if ((s32)angle < aim->angle) {
                        aim->angle -= 4.0f;
                    } else {
                        aim->angle += 4.0f;
                    }
                    break;
                case 2:
                    if ((rand8() & 0xFF) * 2 >> 8 == 0) {
                        if ((s32)angle < aim->angle) {
                            aim->angle -= 4.0f;
                        } else {
                            aim->angle += 4.0f;
                        }
                    }
                    break;
                case 1:
                default:
                    if ((rand8() & 0xFF) * 3 >> 8 == 0) {
                        if ((s32)angle < aim->angle) {
                            aim->angle -= 2.0f;
                        } else {
                            aim->angle += 2.0f;
                        }
                    }
                    break;
                case 0:
                    if ((rand8() & 0xFF) * 5 >> 8 == 0) {
                        if ((s32)angle < aim->angle) {
                            aim->angle -= 1.0f;
                        } else {
                            aim->angle += 1.0f;
                        }
                    }
                    break;
            }
        } else {
            Hu3DMotionAttrChange(D_800EC598_minigame[(s8)aimerNo]->model[0], 1, 1);
        }
        if (aim->angle > 240.0f) {
            aim->angle = 240.0f;
        }
        if (aim->angle < 120.0f) {
            aim->angle = 120.0f;
        }
        if (nearCount >= 2) {
            D_800CDA7C_main[(s8)pad] |= 0x8000;
        } else {
            D_800CDA7C_main[(s8)pad] &= 0x7FFF;
        }
    } else if (HYDRANTS_ABS(D_800CBB6E_main[(s8)pad]) > 40) {
        if (D_800CBB6E_main[(s8)pad] < 0) {
            aim->angle += 5.0f;
            if (aim->angle > 240.0f) {
                aim->angle = 240.0f;
            }
        } else if (D_800CBB6E_main[(s8)pad] > 0) {
            aim->angle -= 5.0f;
            if (aim->angle < 120.0f) {
                aim->angle = 120.0f;
            }
        }
    } else if (HYDRANTS_ABS(D_800CBB6E_main[(s8)pad]) > 20) {
        if (D_800CBB6E_main[(s8)pad] < 0) {
            aim->angle += 2.0f;
            if (aim->angle > 240.0f) {
                aim->angle = 240.0f;
            }
        } else if (D_800CBB6E_main[(s8)pad] > 0) {
            aim->angle -= 2.0f;
            if (aim->angle < 120.0f) {
                aim->angle = 120.0f;
            }
        }
    }
    player->rot.y = aim->angle;
    Hu3DModelRotSet(player->model[2], player->rot.x, player->rot.y, player->rot.z);
    if ((u16)D_800CDA7C_main[(s8)pad] & 0x8000) {
        aim->spread += 3;
        maxSpread = hyperHydrants_Pressure[side] * 15;
        if (maxSpread < aim->spread) {
            aim->spread = maxSpread;
        }
    } else {
        aim->spread -= 3;
        if (aim->spread < 5) {
            aim->spread = 5;
        }
    }
    hyperHydrants_SprayWidth[side] = aim->spread;
    if (aim->spread > 50) {
        pos.x = work->nozzleSin * 110.0f + player->trans.x;
        pos.z = work->nozzleCos * 110.0f + player->trans.z;
    } else {
        pos.x = work->nozzleSin * 55.0f + player->trans.x;
        pos.z = work->nozzleCos * 55.0f + player->trans.z;
    }
    pos.y = 40.0f;
    dropCount = 10;
    if (aim->spread > 20) {
        dropCount = 28;
    }
    hyperHydrants_SprayEmit(obj->model[0], &pos, (struct HyperHydrantsEmit *)aim, dropCount);
}

#define RANDF(n) (rf = (rand8() * (n)) >> 8)
typedef struct HyperHydrantsEmit {
    /* 0x00 */ s16 spread;
    /* 0x04 */ f32 angle;
    /* 0x08 */ f32 speed;
} HyperHydrantsEmit;
typedef struct HyperHydrantsDrop {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 unk04;
    /* 0x08 */ f32 size;
    /* 0x0C */ Vec pos;
    /* 0x18 */ char unk18[0xC];
    /* 0x24 */ Vec vel;
} HyperHydrantsDrop;
typedef struct HyperHydrantsSpray {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ s16 unk02;
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 side;
    /* 0x0C */ char unk0C[0x4C];
    /* 0x58 */ HyperHydrantsDrop *particles;
} HyperHydrantsSpray;

// Launch some water drops from the nozzle.
void hyperHydrants_SprayEmit(s16 model, Vec *pos, HyperHydrantsEmit *param, s8 dropCount) {
    HmfData *hmf;
    HyperHydrantsSpray *sys;
    HyperHydrantsDrop *drop;
    Vec dir;
    s16 count;
    s16 half;
    s16 i;
    f32 angle;
    f32 speed;
    f32 r;
    f32 rf;
    s32 size;

    hmf = HmfModelData[model].hmf;
    sys = HmfModelData[model].unkBC;
    count = hmf->unk1A;
    half = param->spread / 2;
    angle = param->angle - half;
    speed = param->speed + (s32)((u32)(rand8() * 5) >> 7) * 0.1f;
    dir.x = sindf(angle + RANDF(param->spread)) * speed;
    RANDF(param->spread);
    dir.y = sindf(-half + rf) * speed;
    dir.z = cosdf(angle + RANDF(param->spread)) * speed;
    drop = sys->particles;
    for (i = 0; i < count; i++, drop++) {
        if (drop->pos.y <= 0.0f) {
            drop->vel = dir;
            r = (s32)((u32)(rand8() * 5) >> 7) * 0.1f;
            drop->pos.x = r * dir.x + pos->x;
            drop->pos.y = r * dir.y + pos->y;
            drop->pos.z = r * dir.z + pos->z;
            if (param->spread > 20) {
                size = rand8() & 7;
            } else {
                size = rand8() % 3;
            }
            drop->size = size + 2;
            if (--dropCount == 0) {
                break;
            }
            speed = param->speed + (s32)((u32)(rand8() * 5) >> 7) * 0.1f;
            dir.x = sindf(angle + RANDF(param->spread)) * speed;
            RANDF(param->spread);
            dir.y = sindf(-half + rf) * speed;
            dir.z = cosdf(angle + RANDF(param->spread)) * speed;
        }
    }
}

typedef struct HyperHydrantsFlame {
    /* 0x00 */ s8 slot;
    /* 0x01 */ s8 size;
    /* 0x02 */ s8 side;
    /* 0x03 */ s8 leftward;
    /* 0x04 */ s8 shrinkF;
    /* 0x05 */ s8 growF;
    /* 0x06 */ s8 heading;
    /* 0x07 */ char pad7;
    /* 0x08 */ s16 sideTimer;
    /* 0x0A */ s16 depthTimer;
    /* 0x0C */ f32 shadowScale;
    /* 0x10 */ f32 radius;
    /* 0x14 */ f32 jumpAngle;
    /* 0x18 */ s8 hitFrames;
    /* 0x19 */ s8 hitF;
    /* 0x1A */ s8 soundF;
    /* 0x1B */ char pad1B;
    /* 0x1C */ s16 soundId;
    /* 0x1E */ s16 soundTimer;
} HyperHydrantsFlame;

void MgPlayerEffectPlay(omObjData *, s32, f32, f32, f32, f32, s32);

// Move the drops, count hits on the flames and shrink the pressure's reach.
void hyperHydrants_SprayDraw(s16 model) {
    HmfData *hmf;
    HyperHydrantsSpray *sys;
    HyperHydrantsDrop *drop;
    omObjData *flame;
    HyperHydrantsFlame *work;
    s16 count;
    s16 i;
    s16 j;
    s32 side;
    s32 pad;
    f32 floor;
    f32 z0;
    f32 z1;
    f32 flameZ;
    f32 distX;
    s32 hitsNeeded;
    s32 a;
    s32 b;

    hmf = HmfModelData[model].hmf;
    sys = HmfModelData[model].unkBC;
    count = hmf->unk1A;
    side = sys->side;
    if (sys->unk02 == 0) {
        sys->flags &= ~4;
        drop = sys->particles;
        for (i = 0; i < count; i++, drop++) {
            drop->size = drop->vel.x = drop->vel.y = drop->vel.z = drop->pos.x = drop->pos.y = drop->pos.z = 0.0f;
            drop->unk04 = 1.0f;
        }
        sys->unk02++;
    }
    drop = sys->particles;
    if (side == 0) {
        pad = ((HyperHydrantsPlayerObj *)D_800EC598_minigame[hyperHydrants_LeftAimer]->data)->pad;
    } else {
        pad = ((HyperHydrantsPlayerObj *)D_800EC598_minigame[hyperHydrants_RightAimer]->data)->pad;
    }
    floor = ((u16)D_800CDA7C_main[pad] & 0x8000) ? -250.0f : -500.0f;
    for (i = 0; i < count; i++, drop++) {
        if (drop->pos.y > 0.0f) {
            if (drop->pos.z < floor) {
                drop->pos.y = drop->size = 0.0f;
            } else {
                z0 = drop->pos.z;
                z1 = z0 + drop->vel.z;
                for (j = 0; j < 5; j++) {
                    flame = hyperHydrants_Flames[side][j];
                    work = flame->data;
                    if (work->radius == 0.0f) {
                        continue;
                    }
                    flameZ = flame->trans.z;
                    distX = (flame->trans.x - drop->pos.x > 0.0f) ? flame->trans.x - drop->pos.x : 0.0f - (flame->trans.x - drop->pos.x);
                    if (z1 < z0) {
                        a = z1 < flameZ;
                        b = flameZ < z0;
                        if ((a & b) && distX < work->radius * flame->scale.x) {
                            if ((u16)D_800CDA7C_main[pad] & 0x8000) {
                                drop->pos.y = drop->size = 0.0f;
                            }
                            work->hitF = 1;
                            break;
                        }
                    } else {
                        a = z0 < flameZ;
                        b = flameZ < z1;
                        if ((a & b) && distX < work->radius * flame->scale.x) {
                            if ((u16)D_800CDA7C_main[pad] & 0x8000) {
                                drop->pos.y = drop->size = 0.0f;
                            }
                            work->hitF = 1;
                            break;
                        }
                    }
                }
            }
            drop->pos.x += drop->vel.x;
            drop->pos.y += drop->vel.y - 1.0f;
            drop->pos.z += drop->vel.z;
            switch (hyperHydrants_Pressure[side]) {
                case 0:
                    drop->vel.x = drop->vel.y = drop->vel.z = drop->pos.y = drop->size = 0.0f;
                    break;
                case 1:
                    drop->vel.x *= 0.6f;
                    drop->vel.y *= 0.6f;
                    drop->vel.z *= 0.6f;
                    if (hyperHydrants_SprayWidth[side] >= 6) {
                        drop->vel.y -= 75.0f;
                    } else {
                        drop->vel.y -= 2.5f;
                    }
                    break;
                case 2:
                    drop->vel.x *= 0.7f;
                    drop->vel.y *= 0.7f;
                    drop->vel.z *= 0.7f;
                    if (hyperHydrants_SprayWidth[side] >= 6) {
                        drop->vel.y -= 52.5f;
                    } else {
                        drop->vel.y -= 1.75f;
                    }
                    break;
                case 3:
                    drop->vel.x *= 0.8f;
                    drop->vel.y *= 0.8f;
                    drop->vel.z *= 0.8f;
                    if (hyperHydrants_SprayWidth[side] >= 6) {
                        drop->vel.y -= 45.0f;
                    } else {
                        drop->vel.y -= 1.5f;
                    }
                    break;
                case 4:
                    drop->vel.x *= 0.8f;
                    drop->vel.y *= 0.8f;
                    drop->vel.z *= 0.8f;
                    if (hyperHydrants_SprayWidth[side] >= 6) {
                        drop->vel.y -= 30.0f;
                    } else {
                        drop->vel.y -= 1.0f;
                    }
                    break;
                case 5:
                    drop->vel.x *= 0.9f;
                    drop->vel.y *= 0.9f;
                    drop->vel.z *= 0.9f;
                    if (hyperHydrants_SprayWidth[side] >= 6) {
                        drop->vel.y -= 15.0f;
                    } else {
                        drop->vel.y -= 0.5f;
                    }
                    break;
                default:
                    drop->vel.x *= 0.99f;
                    drop->vel.y *= 0.99f;
                    drop->vel.z *= 0.99f;
                    if (hyperHydrants_SprayWidth[side] >= 6) {
                        drop->vel.y -= 15.0f;
                    } else {
                        drop->vel.y -= 0.5f;
                    }
                    break;
            }
        } else {
            drop->size = 0.0f;
        }
    }
    for (j = 0; j < 5; j++) {
        flame = hyperHydrants_Flames[side][j];
        work = flame->data;
        if (work->hitF == 1) {
            if (hyperHydrants_Pressure[side] > 0) {
                MgPlayerEffectPlay(flame, 2, flame->trans.x, 100.0f, flame->trans.z + 50.0f, 0, 0);
                if (work->hitFrames == 1) {
                    work->soundF = 1;
                }
                work->hitFrames++;
            }
            hitsNeeded = 15;
            if ((u16)D_800CDA7C_main[pad] & 0x8000) {
                hitsNeeded = 30;
            }
            if (work->shrinkF == 0 && work->hitFrames >= hitsNeeded) {
                work->shrinkF = 1;
                work->hitFrames = 0;
            }
            work->hitF = 0;
        } else {
            work->hitFrames = 0;
        }
    }
}

typedef struct HyperHydrantsBigFireball {
    /* 0x00 */ s8 side;
    /* 0x01 */ char unk01[2];
    /* 0x03 */ s8 state;
    /* 0x04 */ char unk04[8];
    /* 0x0C */ f32 shadowScale;
    /* 0x10 */ char unk10[4];
    /* 0x14 */ s32 jumpAngle;
    /* 0x18 */ char unk18[8];
} HyperHydrantsBigFireball;
extern const char hyperHydrants_FlameTexName[];
extern s32 hyperHydrants_BigFireballNo;
extern u8 hyperHydrants_BigFireballSide;
extern s32 hyperHydrants_MaskX;
extern s32 hyperHydrants_MaskY;
void hyperHydrants_BigFireballUpdate(omObjData *);
void Hu3DCam3DToViewport(s16 camIndex, Vec *worldPos, Vec *outPos);
s16 HmfAnimRead(HmfData *, s32, char *);

// Create the big fireball that drops in above one team.
void hyperHydrants_BigFireballInit(omObjData *obj) {
    Vec pos;
    f32 out[2];
    HyperHydrantsBigFireball *work;
    s16 model;

    obj->func = hyperHydrants_BigFireballUpdate;
    work = obj->data = HuMemAllocTag(sizeof(HyperHydrantsBigFireball), 0x7918);
    memset(work, 0, sizeof(HyperHydrantsBigFireball));
    work->side = hyperHydrants_BigFireballSide;
    work->state = BIG_FIREBALL_DROP;
    work->jumpAngle = 0;
    if (work->side == 0) {
        obj->trans.x = -800.0f;
    } else {
        obj->trans.x = 800.0f;
    }
    obj->trans.y = 800.0f;
    obj->trans.z = -700.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 3.0f;
    pos.x = obj->trans.x;
    pos.y = obj->trans.y + 200.0f;
    pos.z = obj->trans.z;
    if (work->side == 0) {
        Hu3DCam3DToViewport(0, &pos, (Vec *)out);
    } else {
        Hu3DCam3DToViewport(1, &pos, (Vec *)out);
    }
    hyperHydrants_MaskX = out[0];
    hyperHydrants_MaskY = out[1];
    model = obj->model[0] = ModelRead3(0xA008A, 0x289);
    if (work->side == 0) {
        HmfAnimRead(HmfModelData[model].hmf, 0xA008C, hyperHydrants_FlameTexName);
        Hu3DModelCameraSet(obj->model[0], 1);
    } else {
        HmfAnimLink(HmfModelData[model].hmf, 0, 0, hyperHydrants_FlameTexName);
        Hu3DModelCameraSet(obj->model[0], 2);
    }
    Hu3DModelRemakeStatic(model);
    Hu3DModelDynamicFree(model);
    obj->model[1] = ModelRead3(0x2F0003, 0x99);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    work->shadowScale = 0.1f;
    Hu3DModelScaleSet(obj->model[1], work->shadowScale, work->shadowScale, work->shadowScale);
    hyperHydrants_BigFireballNo++;
}

const char hyperHydrants_FlameTexName[] = "c201n_00_DEF";

void hyperHydrants_BigFireballBounce(omObjData *obj);

// The big fireball drops, bounces and shrinks away at the end.
void hyperHydrants_BigFireballUpdate(omObjData *obj) {
    HyperHydrantsBigFireball *work = obj->data;
    HyperHydrantsBigFireball *other;
    Vec pos;
    f32 out[2];

    switch (MgFlowStateGet()) {
        case 0:
            if (work->side == 0) {
                pos.x = obj->trans.x + 50.0f;
                pos.y = obj->trans.y + 120.0f;
                pos.z = obj->trans.z;
                Hu3DCam3DToViewport(0, &pos, (Vec *)out);
                hyperHydrants_MaskX = out[0];
                hyperHydrants_MaskY = out[1];
                if (work->state == BIG_FIREBALL_DROP) {
                    obj->trans.y -= 40.0f;
                    if (obj->trans.y < 0.0f) {
                        hyperHydrants_SoundPlay(0x366, 0, 1, 0);
                        work->state = BIG_FIREBALL_BOUNCE;
                        omVibrate(0, 10, 0, 10);
                        omVibrate(1, 10, 0, 10);
                        omVibrate(2, 10, 0, 10);
                        omVibrate(3, 10, 0, 10);
                    }
                } else if (work->state == BIG_FIREBALL_BOUNCE) {
                    hyperHydrants_BigFireballBounce(obj);
                }
                work->shadowScale += 0.5f;
                if (work->shadowScale > obj->scale.x / 2.0f) {
                    work->shadowScale = obj->scale.x / 2.0f;
                }
            } else {
                other = hyperHydrants_BigFireballs->data;
                obj->trans.y = hyperHydrants_BigFireballs->trans.y;
                work->shadowScale = other->shadowScale;
                work->state = other->state;
                if (work->state == BIG_FIREBALL_DROP && obj->trans.y < 0.0f) {
                    hyperHydrants_SoundPlay(0x366, 1, 1, 1);
                }
            }
            Hu3DModelScaleSet(obj->model[1], work->shadowScale, work->shadowScale, work->shadowScale);
            break;
        case 1:
            obj->trans.y = 0.0f;
            work->state = BIG_FIREBALL_DROP;
            break;
        case 2:
            hyperHydrants_BigFireballBounce(obj);
            break;
        case 3:
        case 4:
        case 5:
            obj->scale.x -= 0.4f;
            if (obj->scale.x < 0.0f) {
                obj->scale.x = 0.0f;
            }
            obj->scale.y = obj->scale.z = obj->scale.x;
            work->shadowScale = obj->scale.x / 2.0f;
            Hu3DModelScaleSet(obj->model[1], work->shadowScale, work->shadowScale, work->shadowScale);
            break;
    }
}

// Bounce the big fireball a few times after it lands.
void hyperHydrants_BigFireballBounce(omObjData *obj) {
    HyperHydrantsBounce *work = obj->data;

    if (work->state == BIG_FIREBALL_BOUNCE) {
        if (work->jumpAngle < 1080.0f) {
            obj->trans.y = sindf(work->jumpAngle) * 50.0f + 0.0f;
            work->jumpAngle += 45.0f;
            if ((s32)work->jumpAngle == (s32)work->jumpAngle / 180 * 180) {
                work->jumpAngle += 180.0f;
            }
        } else {
            obj->trans.y = 0.0f;
            work->jumpAngle = 0.0f;
            work->state = BIG_FIREBALL_STILL;
        }
    }
}

extern s32 hyperHydrants_FlameNo;
extern s8 hyperHydrants_FlameSizeTbl[][16];
void hyperHydrants_FlameUpdate(omObjData *);

// Create one small flame.
void hyperHydrants_FlameInit(omObjData *obj) {
    HyperHydrantsFlame *work;
    s16 model;

    obj->func = hyperHydrants_FlameUpdate;
    work = obj->data = HuMemAllocTag(sizeof(HyperHydrantsFlame), 0x7918);
    memset(work, 0, sizeof(HyperHydrantsFlame));
    if (hyperHydrants_FlameNo < 5) {
        work->side = 0;
    } else {
        work->side = 1;
    }
    work->slot = hyperHydrants_FlameNo % 5;
    work->radius = 50.0f;
    work->leftward = rand8() >> 7;
    work->shrinkF = 0;
    work->sideTimer = (rand8() >> 5) * 15;
    work->hitFrames = 0;
    work->hitF = 0;
    work->jumpAngle = 0.0f;
    work->growF = 0;
    work->heading = FLAME_ENTERING;
    work->depthTimer = (rand8() >> 5) * 15;
    work->soundF = 0;
    work->soundTimer = 0;
    obj->trans.x = (&hyperHydrants_BigFireballs)[work->side]->trans.x;
    obj->trans.z = (&hyperHydrants_BigFireballs)[work->side]->trans.z;
    obj->trans.y = 0.0f;
    obj->rot.x = obj->rot.y = obj->rot.z = obj->trans.y;
    switch (hyperHydrants_FlameSizeTbl[hyperHydrants_FlameLayout][work->slot]) {
        case 0:
            obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
            work->shadowScale = 0.5f;
            work->size = 1;
            break;
        case 1:
            obj->scale.x = obj->scale.y = obj->scale.z = 1.25f;
            work->shadowScale = 0.625f;
            work->size = 2;
            break;
        case 2:
        default:
            obj->scale.x = obj->scale.y = obj->scale.z = 1.5f;
            work->shadowScale = 0.75f;
            work->size = 3;
            break;
    }
    model = obj->model[0] = ModelRead3(0x2F0002, 9);
    if (hyperHydrants_FlameNo == 0) {
        HmfAnimRead(HmfModelData[model].hmf, 0xA008C, hyperHydrants_FlameTexName);
    } else {
        HmfAnimLink(HmfModelData[model].hmf, 0, 0, hyperHydrants_FlameTexName);
    }
    Hu3DModelRemakeStatic(model);
    Hu3DModelDynamicFree(model);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->model[1] = ModelRead3(0x2F0003, 0x99);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], work->shadowScale, work->shadowScale, work->shadowScale);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->model[2] = ModelRead3(0x2F000C, 0xA59);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 2.0f, 2.0f);
    if (work->side == 0) {
        Hu3DModelCameraSet(obj->model[0], 1);
        Hu3DModelCameraSet(obj->model[1], 1);
        Hu3DModelCameraSet(obj->model[2], 1);
    } else {
        Hu3DModelCameraSet(obj->model[0], 2);
        Hu3DModelCameraSet(obj->model[1], 2);
        Hu3DModelCameraSet(obj->model[2], 2);
    }
    hyperHydrants_FlameNo++;
}

void hyperHydrants_FlameJumpOut(omObjData *);
void hyperHydrants_FlameRoam(omObjData *);
void hyperHydrants_FlameShrink(omObjData *);

// Per frame: a small flame jumps out, roams or is put out.
void hyperHydrants_FlameUpdate(omObjData *obj) {
    HyperHydrantsFlame *work = obj->data;

    switch (MgFlowStateGet()) {
        case 0:
            hyperHydrants_FlameJumpOut(obj);
            break;
        case 1:
            obj->trans.y = 0;
            break;
        case 2:
            hyperHydrants_FlameRoam(obj);
            if (work->shrinkF == 1) {
                hyperHydrants_FlameShrink(obj);
            }
            if (work->soundF == 1) {
                if (work->soundTimer >= 2) {
                    work->soundTimer = 0;
                    work->soundF = 0;
                } else {
                    if (work->soundTimer == 0) {
                        work->soundId = hyperHydrants_SoundPlay(0x365, work->side, 0, 0);
                    }
                    work->soundTimer++;
                }
            }
            break;
        case 3:
            obj->scale.x -= 0.1f;
            if (obj->scale.x < 0.0f) {
                obj->scale.x = 0.0f;
            }
            obj->scale.y = obj->scale.z = obj->scale.x;
            work->shadowScale = obj->scale.x / 2.0f;
            break;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], work->shadowScale, work->shadowScale, work->shadowScale);
}

// The flames hop out of the big fireball before the start.
void hyperHydrants_FlameJumpOut(omObjData *obj) {
    HyperHydrantsFlame *work = obj->data;
    s32 angle = 0;

    if ((&hyperHydrants_BigFireballs)[work->side]->trans.y > 0.0f) {
        return;
    }
    if (work->jumpAngle == 0.0f) {
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        Hu3DModelAttrChange(obj->model[1], 4, 0);
    } else if (work->jumpAngle < 720.0f) {
        angle = (s32)work->jumpAngle % 360;
        obj->trans.y = sindf(work->jumpAngle) * 200.0f;
    } else {
        obj->trans.y = 0.0f;
    }
    switch (work->slot) {
        case 0:
            obj->trans.z += 6.0f;
            if (work->jumpAngle < 720.0f) {
                work->jumpAngle += 8.0f;
                if (angle >= 180) {
                    work->jumpAngle += 180.0f;
                }
            }
            break;
        case 1:
            obj->trans.x -= 1.5f;
            obj->trans.z += 8.0f;
            if (work->jumpAngle < 720.0f) {
                work->jumpAngle += 10.0f;
                if (angle >= 180) {
                    work->jumpAngle += 180.0f;
                }
            }
            break;
        case 2:
            obj->trans.x += 1.5f;
            obj->trans.z += 8.0f;
            if (work->jumpAngle < 720.0f) {
                work->jumpAngle += 10.0f;
                if (angle >= 180) {
                    work->jumpAngle += 180.0f;
                }
            }
            break;
        case 3:
            obj->trans.x -= 1.5f;
            obj->trans.z += 5.0f;
            if (work->jumpAngle < 720.0f) {
                work->jumpAngle += 6.0f;
                if (angle >= 180) {
                    work->jumpAngle += 180.0f;
                }
            }
            break;
        default:
            obj->trans.x += 1.5f;
            obj->trans.z += 5.0f;
            if (work->jumpAngle < 720.0f) {
                work->jumpAngle += 6.0f;
                if (angle >= 180) {
                    work->jumpAngle += 180.0f;
                }
            }
            break;
    }
}

extern s8 hyperHydrants_FlameSpawnedF[];
void hyperHydrants_FlameRespawn(omObjData *);

// A flame drifts around its half; an empty slot gets a new flame once a second.
void hyperHydrants_FlameRoam(omObjData *obj) {
    HyperHydrantsFlame *work = obj->data;
    Vec pos;
    Vec2f scr;

    if (work->size == 0) {
        if ((u16)MgFlowTimeGet() % 60 == 0) {
            if (hyperHydrants_FlameSpawnedF[work->side] == 0) {
                hyperHydrants_FlameRespawn(obj);
                hyperHydrants_SoundPlay(0x365, work->side, 0, 0);
                hyperHydrants_FlameSpawnedF[work->side] = 1;
                ((HyperHydrantsBigFireball *)(&hyperHydrants_BigFireballs)[work->side]->data)->state = BIG_FIREBALL_BOUNCE;
            } else {
                return;
            }
        } else {
            hyperHydrants_FlameSpawnedF[work->side] = 0;
            return;
        }
    } else if (work->growF == 1) {
        obj->scale.x += 0.05f;
        switch (work->size) {
            case 1:
                if (obj->scale.x > 1.0f) {
                    obj->scale.x = 1.0f;
                    work->growF = 0;
                }
                break;
            case 2:
                if (obj->scale.x > 1.25f) {
                    obj->scale.x = 1.25f;
                    work->growF = 0;
                }
                break;
            case 3:
                if (obj->scale.x > 1.5f) {
                    obj->scale.x = 1.5f;
                    work->growF = 0;
                }
                break;
        }
        obj->scale.y = obj->scale.z = obj->scale.x;
        work->shadowScale = obj->scale.x / 2.0f;
    }
    if (work->heading == FLAME_ENTERING) {
        obj->trans.z += 2.0f;
        if (obj->trans.z > -500.0f) {
            work->heading = FLAME_NEARER;
        }
    } else if (work->depthTimer == 0) {
        work->depthTimer = (rand8() >> 5) * 15;
        if ((rand8() >> 7) == 0) {
            work->heading ^= FLAME_AWAY;
        }
    } else {
        work->depthTimer--;
        if (work->heading == FLAME_NEARER) {
            if (obj->trans.z > -200.0f) {
                work->heading ^= FLAME_AWAY;
            }
        } else if (work->heading == FLAME_AWAY) {
            if (obj->trans.z < -500.0f) {
                work->heading ^= FLAME_AWAY;
            }
        }
    }
    if (work->heading == FLAME_NEARER) {
        obj->trans.z += 3.0f;
    } else if (work->heading == FLAME_AWAY) {
        obj->trans.z -= 3.0f;
    }
    if (work->sideTimer == 0) {
        work->leftward ^= 1;
        work->sideTimer = (rand8() >> 5) * 15;
    } else {
        work->sideTimer--;
        pos.x = obj->trans.x;
        pos.y = obj->trans.y;
        pos.z = obj->trans.z;
        if (work->side == 0) {
            Hu3DCam3DToScreen(0, &pos, &scr);
            if (work->leftward == 0 && scr.x < 119.0f) {
                work->leftward ^= 1;
            } else if (work->leftward == 1 && scr.x > 225.0f) {
                work->leftward ^= 1;
            }
        } else {
            Hu3DCam3DToScreen(1, &pos, &scr);
            if (work->leftward == 0 && scr.x < 95.0f) {
                work->leftward ^= 1;
            } else if (work->leftward == 1 && scr.x > 201.0f) {
                work->leftward ^= 1;
            }
        }
    }
    if (work->leftward != 0) {
        obj->trans.x += 4.0f;
    } else {
        obj->trans.x -= 4.0f;
    }
}

extern s8 hyperHydrants_FlameSpawnNo[];

// Bring a flame back with the next size in the list.
void hyperHydrants_FlameRespawn(omObjData *obj) {
    HyperHydrantsFlame *work;
    s8 sizeIdx;
    s8 sizeType;

    work = obj->data;
    sizeIdx = hyperHydrants_FlameSpawnNo[work->side]++;
    if (sizeIdx >= 16) {
        sizeIdx %= 16;
    }
    sizeType = hyperHydrants_FlameSizeTbl[hyperHydrants_FlameLayout][sizeIdx];
    work->radius = 50.0f;
    work->hitFrames = 0;
    work->soundF = 0;
    work->growF = 1;
    work->heading = FLAME_ENTERING;
    obj->trans.x = (&hyperHydrants_BigFireballs)[work->side]->trans.x;
    obj->trans.z = (&hyperHydrants_BigFireballs)[work->side]->trans.z;
    obj->trans.y = 0;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.1f;
    switch (sizeType) {
        case 0:
            work->shadowScale = obj->scale.x / 2.0f;
            work->size = 1;
            break;
        case 1:
            work->shadowScale = obj->scale.x / 2.0f;
            work->size = 2;
            break;
        default:
        case 2:
            work->shadowScale = obj->scale.x / 2.0f;
            work->size = 3;
            break;
    }
}


// A flame that took enough water shrinks a size; at zero it scores.
void hyperHydrants_FlameShrink(omObjData *obj) {
    HyperHydrantsFlame *work = obj->data;

    switch (work->size) {
        case 3:
            if (obj->scale.x <= 1.25f) {
                obj->scale.x = obj->scale.y = obj->scale.z = work->shadowScale = 1.25f;
                work->shrinkF = 0;
                work->size--;
            } else {
                obj->scale.x -= 0.05f;
                obj->scale.y = obj->scale.z = work->shadowScale = obj->scale.x;
            }
            break;
        case 2:
            if (obj->scale.x <= 1.0f) {
                obj->scale.x = obj->scale.y = obj->scale.z = work->shadowScale = 1.0f;
                work->shrinkF = 0;
                work->size--;
            } else {
                obj->scale.x -= 0.05f;
                obj->scale.y = obj->scale.z = work->shadowScale = obj->scale.x;
            }
            break;
        case 1:
            if (obj->scale.x <= 0.0f) {
                obj->trans.z = (&hyperHydrants_BigFireballs)[work->side]->trans.z;
                obj->scale.x = obj->scale.y = obj->scale.z = work->shadowScale = work->radius = 0.0f;
                work->shrinkF = 0;
                work->size--;
                if (work->side == 0) {
                    hyperHydrants_LeftScore++;
                    hyperHydrants_SoundPlay(0x364, work->side, 1, hyperHydrants_LeftAimer);
                } else {
                    hyperHydrants_RightScore++;
                    hyperHydrants_SoundPlay(0x364, work->side, 1, hyperHydrants_RightAimer);
                }
                if (work->side == 0) {
                    omVibrate(hyperHydrants_LeftPumper, 2, 3, 10);
                    omVibrate(hyperHydrants_LeftAimer, 2, 3, 10);
                } else {
                    omVibrate(hyperHydrants_RightPumper, 2, 3, 10);
                    omVibrate(hyperHydrants_RightAimer, 2, 3, 10);
                }
            } else {
                obj->scale.x -= 0.1f;
                obj->scale.y = obj->scale.z = work->shadowScale = obj->scale.x;
            }
            break;
    }
}

extern Vec *hyperHydrants_HosePoints[2][6];
extern Vec hyperHydrants_PumpOutlets[2];
extern s8 hyperHydrants_HoseNo;
void hyperHydrants_HoseUpdate(omObjData *obj);

// Create the hose between one team's pumper and aimer.
void hyperHydrants_HoseInit(omObjData *obj) {
    omObjData *player;
    HyperHydrantsPlayer *work;
    Vec **points;
    Vec *(*allPoints)[6];
    Vec step;
    f32 px;
    f32 pz;
    s32 side;
    s32 i;
    s32 playerNo;

    obj->func = hyperHydrants_HoseUpdate;
    side = 1;
    if (hyperHydrants_HoseNo == 0) {
        obj->work[0] = 0;
        playerNo = hyperHydrants_LeftPumper;
        side = 0;
    } else {
        obj->work[0] = side;
        playerNo = hyperHydrants_RightPumper;
    }
    player = D_800EC598_minigame[playerNo];
    hyperHydrants_PumpOutlets[side].x = player->trans.x - 25.0f - 18.75f;
    hyperHydrants_PumpOutlets[side].y = 37.5f;
    if (*(u16 *)D_800A178C_main[GwPlayer[((HyperHydrantsPlayerObj *)player->data)->player].chr] == 6) {
        hyperHydrants_PumpOutlets[side].z = player->trans.z + 50.0f + 18.75f + 48.7f;
    } else {
        hyperHydrants_PumpOutlets[side].z = player->trans.z + 50.0f + 18.75f;
    }
    obj->scale.x = obj->scale.y = obj->scale.z = 1.6f;
    if (obj->work[0] == 0) {
        playerNo = hyperHydrants_LeftAimer;
    } else {
        playerNo = hyperHydrants_RightAimer;
    }
    player = D_800EC598_minigame[playerNo];
    work = ((HyperHydrantsPlayerObj *)player->data)->hydrant;
    px = player->trans.x + work->hoseSin * 60.0f;
    pz = player->trans.z + work->hoseCos * 60.0f;
    step.x = ((hyperHydrants_PumpOutlets[side].x - px > 0.0f) ? hyperHydrants_PumpOutlets[side].x - px : 0.0f - (hyperHydrants_PumpOutlets[side].x - px)) / 5.0f;
    step.y = -8.5f;
    step.z = ((hyperHydrants_PumpOutlets[side].z - pz > 0.0f) ? hyperHydrants_PumpOutlets[side].z - pz : 0.0f - (hyperHydrants_PumpOutlets[side].z - pz)) / 5.0f;
    for (i = 0; i < 6; i++) {
        allPoints = hyperHydrants_HosePoints;
        points = allPoints[side];
        obj->model[i] = ModelRead3(0x2F0008, 0x899);
        Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
        points[i] = HuMemAllocTag(0x1C, 0x7918);
        if (side == 0) {
            Hu3DModelCameraSet(obj->model[i], 1);
        } else {
            Hu3DModelCameraSet(obj->model[i], 2);
        }
        points[i]->x = px + i * step.x;
        points[i]->y = i * step.y + 80.0f;
        points[i]->z = pz + i * step.z;
        if (i == 0) {
            obj->trans.x = points[0]->x;
            obj->trans.y = points[0]->y;
            obj->trans.z = points[0]->z;
        }
        Hu3DModelPosSet(obj->model[i], hyperHydrants_HosePoints[side][i]->x, hyperHydrants_HosePoints[side][i]->y, hyperHydrants_HosePoints[side][i]->z);
    }
    hyperHydrants_HoseNo++;
}

// Keep the hose attached while the aimer turns.
void hyperHydrants_HoseUpdate(omObjData *obj) {
    omObjData *player;
    HyperHydrantsPlayer *work;
    Vec step;
    f32 px;
    f32 pz;
    s32 side;
    s32 i;
    s32 playerNo;

    switch (MgFlowStateGet()) {
        case 0:
        case 1:
            break;
        case 2:
            side = 1;
            if (obj->work[0] == 0) {
                playerNo = hyperHydrants_LeftAimer;
                side = 0;
            } else {
                playerNo = hyperHydrants_RightAimer;
            }
            player = D_800EC598_minigame[playerNo];
            work = ((HyperHydrantsPlayerObj *)player->data)->hydrant;
            px = player->trans.x + work->hoseSin * 60.0f;
            pz = player->trans.z + work->hoseCos * 60.0f;
            step.x = ((hyperHydrants_PumpOutlets[side].x - px > 0.0f) ? hyperHydrants_PumpOutlets[side].x - px : 0.0f - (hyperHydrants_PumpOutlets[side].x - px)) / 5.0f;
            step.y = -8.5f;
            step.z = ((hyperHydrants_PumpOutlets[side].z - pz > 0.0f) ? hyperHydrants_PumpOutlets[side].z - pz : 0.0f - (hyperHydrants_PumpOutlets[side].z - pz)) / 5.0f;
            for (i = 0; i < 6; i++) {
                hyperHydrants_HosePoints[side][i]->x = px + i * step.x;
                hyperHydrants_HosePoints[side][i]->y = i * step.y + 80.0f;
                hyperHydrants_HosePoints[side][i]->z = pz + i * step.z;
                if (i == 0) {
                    obj->trans.x = hyperHydrants_HosePoints[side][i]->x;
                    obj->trans.y = hyperHydrants_HosePoints[side][i]->y;
                    obj->trans.z = hyperHydrants_HosePoints[side][i]->z;
                }
                Hu3DModelPosSet(obj->model[i], hyperHydrants_HosePoints[side][i]->x, hyperHydrants_HosePoints[side][i]->y, hyperHydrants_HosePoints[side][i]->z);
            }
            break;
        case 3:
        case 4:
        case 5:
            for (i = 0; i < 6; i++) {
                Hu3DModelAttrChange(obj->model[i], 4, 4);
            }
            break;
    }
}

typedef struct HyperHydrantsSpotlight {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ s8 unk3;
    /* 0x04 */ s8 unk4;
    /* 0x05 */ char unk05[3];
    /* 0x08 */ f32 unk8;
    /* 0x0C */ char unk0C[0xA8];
} HyperHydrantsSpotlight;
extern s16 hyperHydrants_HalfFrameSpr;
extern s16 hyperHydrants_MaskSpr;
extern s16 hyperHydrants_ScreenFrameSpr;
extern s16 hyperHydrants_ScreenFrameGrp;
extern s16 hyperHydrants_HalfFrameGrp;
extern s16 hyperHydrants_MaskGrps[2];
extern s16 hyperHydrants_MaskWidth;
extern s16 hyperHydrants_MaskHeight;
extern u8 *hyperHydrants_MaskPixels[2];
void hyperHydrants_SpotlightUpdate(void);
void MgObjFlagSet(omObjData *, s32, f32);

// Make the screen frame and the dark mask with a hole over the big fireballs.
void hyperHydrants_SpotlightCreate(omObjData *obj) {
    HuSprite *spr[2];
    HyperHydrantsSpotlight *work;
    u8 *src;
    u8 *dst;
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
    f32 dist;
    f32 scale;
    s32 i;

    obj->func = (void (*)(omObjData *))hyperHydrants_SpotlightUpdate;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    hyperHydrants_ScreenFrameSpr = espFileLoad(0x2F0009);
    HuSprResSet(hyperHydrants_ScreenFrameGrp = HuSprGrpCreate(1, 0), 0, hyperHydrants_ScreenFrameSpr, 0);
    HuSprPriSet(hyperHydrants_ScreenFrameGrp, 0, 0x10);
    HuSprAttrReset(hyperHydrants_ScreenFrameGrp, 0, 0xFFFF);
    HuSprAttrSet(hyperHydrants_ScreenFrameGrp, 0, 0x1000);
    HuSprPosSet(hyperHydrants_ScreenFrameGrp, 0, 160, 120);
    for (i = 0; i < 2; i++) {
        hyperHydrants_HalfFrameSpr = espFileLoad(0x2F0000);
        HuSprResSet(hyperHydrants_HalfFrameGrp = HuSprGrpCreate(1, 0), 0, hyperHydrants_HalfFrameSpr, 0);
        HuSprAttrReset(hyperHydrants_HalfFrameGrp, 0, 0xFFFF);
        if (i == 0) {
            HuSprAttrSet(hyperHydrants_HalfFrameGrp, 0, 0x5000);
            HuSprPosSet(hyperHydrants_HalfFrameGrp, 0, 80, 120);
        } else {
            HuSprAttrSet(hyperHydrants_HalfFrameGrp, 0, 0x5001);
            HuSprPosSet(hyperHydrants_HalfFrameGrp, 0, 240, 120);
        }
    }
    obj->data = work = HuMemAllocTag(sizeof(HyperHydrantsSpotlight), 0x7918);
    memset(work, 0, sizeof(HyperHydrantsSpotlight));
    work->unk3 = 1;
    work->unk4 = 0;
    work->unk8 = 0.5f;
    MgObjFlagSet(obj, 2, 0.0f);
    for (i = 0; i < 2; i++) {
        hyperHydrants_MaskSpr = espFileLoad(0x2F0001);
        HuSprResSet(hyperHydrants_MaskGrps[i] = HuSprGrpCreate(1, 0), 0, hyperHydrants_MaskSpr, 0);
        HuSprPriSet(hyperHydrants_ScreenFrameGrp, 0, 0x20);
        HuSprAttrReset(hyperHydrants_MaskGrps[i], 0, 0xFFFF);
        if (i == 0) {
            HuSprAttrSet(hyperHydrants_MaskGrps[0], 0, 0x1000);
            HuSprPosSet(hyperHydrants_MaskGrps[0], 0, 80, 120);
        } else {
            HuSprAttrSet(hyperHydrants_MaskGrps[i], 0, 0x1001);
            HuSprPosSet(hyperHydrants_MaskGrps[i], 0, 240, 120);
        }
        spr[i] = HuSprGet(hyperHydrants_MaskGrps[i], 0);
        hyperHydrants_MaskPixels[i] = spr[i]->unk_84->unk00->unk00;
    }
    hyperHydrants_MaskWidth = spr[0]->unk_84->unk14;
    hyperHydrants_MaskHeight = spr[0]->unk_84->unk16;
    hyperHydrants_MaskRadius = 35;
    scale = 35.0f / 255.0f;
    src = hyperHydrants_MaskPixels[0];
    dst = hyperHydrants_MaskPixels[1];
    for (y = 0.0f; y < hyperHydrants_MaskHeight; y += 1.0f) {
        for (x = 0.0f; x < hyperHydrants_MaskWidth; x += 1.0f, src++, dst++) {
            dx = x - hyperHydrants_MaskX;
            dy = y - hyperHydrants_MaskY;
            dist = HuSqrtf(dx * dx + dy * dy);
            if (dist > hyperHydrants_MaskRadius) {
                *src = *dst = 0xFF;
            } else {
                *src = *dst = dist / scale;
            }
        }
    }
    HuSprAlphaSet(hyperHydrants_MaskGrps[0], 0, 0xF0);
    HuSprAlphaSet(hyperHydrants_MaskGrps[1], 0, 0xF0);
}

// Open the hole wider once the big fireballs have landed.
void hyperHydrants_SpotlightUpdate(void) {
    if (MgFlowStateGet() == 0) {
        if (hyperHydrants_BigFireballs->trans.y > 0.0f) {
            hyperHydrants_SpotlightDraw();
        } else if (hyperHydrants_MaskRadius < 240) {
            hyperHydrants_MaskRadius += 3;
            hyperHydrants_SpotlightDraw();
        } else {
            hyperHydrants_MaskRadius = 240;
        }
    }
}

extern s8 hyperHydrants_MaskDrawnF;

// Redraw the mask's pixels for the current radius.
void hyperHydrants_SpotlightDraw(void) {
    HyperHydrantsBigFireball *work = hyperHydrants_BigFireballs->data;
    f32 inner;
    f32 scale;
    s32 limit;
    u8 *src;
    u8 *dst;
    s32 x;
    s32 y;
    f32 dist;
    f32 dx;
    f32 dy;
    u8 v;

    if (work->state == 2) {
        hyperHydrants_MaskDrawnF = 1;
    }
    inner = hyperHydrants_MaskRadius * 0.8f;
    scale = (hyperHydrants_MaskRadius * 0.2f) / 255.0f;
    limit = hyperHydrants_MaskY + hyperHydrants_MaskRadius;
    src = hyperHydrants_MaskPixels[0];
    dst = hyperHydrants_MaskPixels[1];
    for (y = 0; y < hyperHydrants_MaskHeight; y++) {
        if (work->state == 1) {
            if (y > hyperHydrants_MaskHeight / 2) {
                break;
            }
        } else if (y > limit) {
            break;
        }
        for (x = 0; x < hyperHydrants_MaskWidth; x++, src++, dst++) {
            if (hyperHydrants_MaskDrawnF == 0 || *src != 0) {
                dx = x - hyperHydrants_MaskX;
                dy = y - hyperHydrants_MaskY;
                dist = HuSqrtf(dx * dx + dy * dy);
                if (dist <= inner) {
                    if (*src != 0) {
                        *src = *dst = 0;
                    }
                } else if (dist > hyperHydrants_MaskRadius) {
                    if (~*src & 0xFF) {
                        *src = *dst = 0xFF;
                    }
                } else {
                    v = (dist - inner) / scale;
                    if (v != *src) {
                        *src = *dst = v;
                    }
                }
            }
        }
    }
}

typedef struct HyperHydrantsSprPos {
    s16 x;
    s16 y;
} HyperHydrantsSprPos;
extern s16 hyperHydrants_CounterSprites[2];
extern s16 hyperHydrants_CounterMarkSprites[2];
extern s16 hyperHydrants_DigitSprites[2][2];
extern HyperHydrantsSprPos hyperHydrants_DigitPos[2][2];
void hyperHydrants_ScoreUpdate(omObjData *);

// Create each team's counter of flames put out.
void hyperHydrants_ScoreCreate(omObjData *obj) {
    HyperHydrantsSprPos pos[2] = { { 0x23, 0x20 }, { 0xFC, 0x20 } };
    s16 sprite;
    s16 i;
    s16 j;

    sprite = espFileLoad(0x2F000A);
    for (i = 0; i < 2; i++) {
        hyperHydrants_CounterSprites[i] = InitEspriteSlot(sprite, 0, 1);
        espPosSet(hyperHydrants_CounterSprites[i], pos[i].x, pos[i].y);
        espDispOff(hyperHydrants_CounterSprites[i]);
    }
    sprite = espFileLoad(0x21001B);
    for (i = 0; i < 2; i++) {
        hyperHydrants_CounterMarkSprites[i] = InitEspriteSlot(sprite, 0, 1);
        espPosSet(hyperHydrants_CounterMarkSprites[i], pos[i].x + 12, pos[i].y);
        espDispOff(hyperHydrants_CounterMarkSprites[i]);
    }
    sprite = espFileLoad(0x31);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            hyperHydrants_DigitSprites[i][j] = InitEspriteSlot(sprite, 0, 1);
            espPosSet(hyperHydrants_DigitSprites[i][j], hyperHydrants_DigitPos[i][j].x, hyperHydrants_DigitPos[i][j].y);
            espDispOff(hyperHydrants_DigitSprites[i][j]);
        }
    }
    obj->func = hyperHydrants_ScoreUpdate;
}

void espImageSet(u16, s16);

// Show the two counters during play.
void hyperHydrants_ScoreUpdate(omObjData *obj) {
    s32 state = MgFlowStateGet();
    s32 i;
    s32 j;

    switch (state) {
        case 2:
        case 3:
            if ((s8)hyperHydrants_LeftScore < 10) {
                espDispOn(hyperHydrants_DigitSprites[0][0]);
                espImageSet(hyperHydrants_DigitSprites[0][0], (s8)((s8)hyperHydrants_LeftScore % 10));
                espPosSet(hyperHydrants_DigitSprites[0][0], hyperHydrants_DigitPos[0][0].x, hyperHydrants_DigitPos[0][0].y);
                espDispOff(hyperHydrants_DigitSprites[0][1]);
            } else {
                espDispOn(hyperHydrants_DigitSprites[0][0]);
                espImageSet(hyperHydrants_DigitSprites[0][0], (s8)((s8)hyperHydrants_LeftScore / 10));
                espPosSet(hyperHydrants_DigitSprites[0][0], hyperHydrants_DigitPos[0][0].x, hyperHydrants_DigitPos[0][0].y);
                espDispOn(hyperHydrants_DigitSprites[0][1]);
                espImageSet(hyperHydrants_DigitSprites[0][1], (s8)((s8)hyperHydrants_LeftScore % 10));
                espPosSet(hyperHydrants_DigitSprites[0][1], hyperHydrants_DigitPos[0][1].x, hyperHydrants_DigitPos[0][1].y);
            }
            if ((s8)hyperHydrants_RightScore < 10) {
                espDispOn(hyperHydrants_DigitSprites[1][0]);
                espImageSet(hyperHydrants_DigitSprites[1][0], (s8)((s8)hyperHydrants_RightScore % 10));
                espPosSet(hyperHydrants_DigitSprites[1][0], hyperHydrants_DigitPos[1][0].x, hyperHydrants_DigitPos[1][0].y);
                espDispOff(hyperHydrants_DigitSprites[1][1]);
            } else {
                espDispOn(hyperHydrants_DigitSprites[1][0]);
                espImageSet(hyperHydrants_DigitSprites[1][0], (s8)((s8)hyperHydrants_RightScore / 10));
                espPosSet(hyperHydrants_DigitSprites[1][0], hyperHydrants_DigitPos[1][0].x, hyperHydrants_DigitPos[1][0].y);
                espDispOn(hyperHydrants_DigitSprites[1][1]);
                espImageSet(hyperHydrants_DigitSprites[1][1], (s8)((s8)hyperHydrants_RightScore % 10));
                espPosSet(hyperHydrants_DigitSprites[1][1], hyperHydrants_DigitPos[1][1].x, hyperHydrants_DigitPos[1][1].y);
            }
            for (i = 0; i < 2; i++) {
                espDispOn(hyperHydrants_CounterSprites[i]);
                espDispOn(hyperHydrants_CounterMarkSprites[i]);
            }
            break;
        default:
            for (i = 0; i < 2; i++) {
                espDispOff(hyperHydrants_CounterSprites[i]);
                espDispOff(hyperHydrants_CounterMarkSprites[i]);
                for (j = 0; j < 2; j++) {
                    espDispOff(hyperHydrants_DigitSprites[i][j]);
                }
            }
            break;
    }
}

// Play a sound on the left or right side.
s16 hyperHydrants_SoundPlay(s16 fx, s16 right, s8 positional, s16 player) {
    s16 id;

    if (positional) {
        id = HuAudFXPlayPlayerChecked(fx, player);
    } else {
        id = HuAudFXPlay(fx);
    }
    if (right == 0) {
        HuAudFXPanSet(id, 0x20);
    } else {
        HuAudFXPanSet(id, 0x60);
    }
    return id;
}

// Unit vector from one point to another.
void hyperHydrants_VecDirGet(Vec *out, Vec *from, Vec *to) {
    f32 len;
    float sumXY;
    if (from) {
        out->x = to->x - from->x;
        out->y = to->y - from->y;
        out->z = to->z - from->z;
        sumXY = (out->x * out->x) + (out->y * out->y);
        len = HuSqrtf(sumXY + (out->z * out->z));
    } else {
        out->x = to->x - from->x;
        out->y = to->y - from->y;
        out->z = to->z - from->z;
        sumXY = (out->x * out->x) + (out->y * out->y);
        len = HuSqrtf(sumXY + (out->z * out->z));
    }
    if (len != 0.0f) {
        out->x /= len;
        if (1) {
        }
        out->y /= len;
        out->z /= len;
        return;
    }
    out->x = (out->y = (out->z = 0.0f));
}
