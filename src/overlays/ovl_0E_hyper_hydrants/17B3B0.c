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
extern omObjData *hyperHydrants_BigFlames;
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
void hyperHydrants_BigFlameInit(omObjData *);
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
        (&hyperHydrants_BigFlames)[j] = omAddObj(0, 2, 0, -1, hyperHydrants_BigFlameInit);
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
    HyperHydrantsPlayer *e;
    s8 chr;
    u32 m0;
    s32 m1;

    chr = GwPlayer[hyperHydrants_PlayerNo].chr;
    m0 = D_800A178C_main[chr][0];
    m1 = D_800A178C_main[chr][1];
    MgShadowTypeSet(1);
    MgPlayerCreate(obj, m0, m1, (u16)hyperHydrants_PlayerNo, 0xAC9, 0xAD9);
    data = obj->data;
    obj->rot.x = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    data->hydrant = HuMemAllocTag(0x20, 0x7918);
    memset(obj->data, 0, 0x20);
    e = data->hydrant;
    e->pumpCount = 0;
    e->pumpTimer = 0;
    e->stroke = PUMP_STILL;
    e->lastButton = 0x4000;
    e->unk1E = 0;
    e->blink = 0;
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
            if ((m0 >> 16) == 6) {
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
            if ((m0 >> 16) == 6) {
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
    e->nozzleSin = sindf(obj->rot.y - 40.0f);
    e->nozzleCos = cosdf(obj->rot.y - 40.0f);
    e->hoseSin = sindf(obj->rot.y - 140.0f);
    e->hoseCos = cosdf(obj->rot.y - 140.0f);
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
    HyperHydrantsPlayer *e;
    s16 side;
    s32 n;

    switch (MgFlowStateGet()) {
        case 0:
        case 1:
            Hu3DMotionTimeSet(obj->model[2], HmfModelData[obj->model[0]].unk40);
            break;
        case 2:
            data = obj->data;
            e = data->hydrant;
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
            e->nozzleSin = sindf(obj->rot.y - 40.0f);
            e->nozzleCos = cosdf(obj->rot.y - 40.0f);
            e->hoseSin = sindf(obj->rot.y - 140.0f);
            e->hoseCos = cosdf(obj->rot.y - 140.0f);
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
                            n = 2;
                            break;
                        case 1:
                            n = 3;
                            break;
                        case 2:
                            n = 7;
                            break;
                        case 3:
                            n = 4;
                            break;
                        case 4:
                            n = 5;
                            break;
                        case 5:
                            n = 6;
                            break;
                        case 6:
                            n = 8;
                            break;
                        case 7:
                            n = 9;
                            break;
                    }
                    CharVoicePlay((n << 16) | 0x2F);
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

// A pumper alternates two buttons to build up water pressure.
void hyperHydrants_PumpUpdate(omObjData *obj) {
    HyperHydrantsPlayerObj *data;
    HyperHydrantsPlayer *e;
    f32 frame;
    f32 end;
    s16 side;
    u16 a;
    u16 b;
    s16 fire;
    s8 r;

    b = 0;
    data = obj->data;
    e = data->hydrant;
    frame = HmfModelData[obj->model[0]].unk40;
    end = D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02;
    side = (GwPlayer[data->player].group < 2) ^ 1;
    a = 0;
    if (GwPlayer[data->player].stat & 1) {
        if (frame == end || frame == 0.0f) {
            r = (u32)((rand8() & 0xFF) * 25) >> 6;
            switch (GwPlayer[data->player].cpu_difficulty) {
                case 3:
                    fire = 1;
                    break;
                case 2:
                    fire = r < 90;
                    break;
                case 1:
                default:
                    fire = r < 40;
                    break;
                case 0:
                    fire = r < 30;
                    break;
            }
            if (hyperHydrants_Pressure[side] == 0) {
                hyperHydrants_Pressure[side] = 1;
                fire = 1;
            }
        } else {
            fire = 0;
        }
        if (fire) {
            if (frame == end) {
                a = 1;
            } else if (frame == 0.0f) {
                b = 1;
            }
        }
    } else {
        b = D_800D5558_main[data->pad] >> 15;
        a = (D_800D5558_main[data->pad] & 0x6000) != 0;
    }
    if (b && a) {
        if (e->lastButton == 0x8000) {
            b = 0;
        } else if (e->lastButton == 0x4000) {
            a = 0;
        }
    } else if (b) {
        if (e->lastButton == 0x8000) {
            b = 0;
        }
    } else if (a) {
        if (e->lastButton == 0x4000) {
            a = 0;
        }
    }
    if (b) {
        Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[1]].unk02, frame, 1, 2);
        e->stroke = PUMP_STROKE_A;
        hyperHydrants_SoundPlay(0x368, side, 1, data->player);
        e->lastButton = 0x8000;
    } else if (a) {
        Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[1]].unk02, frame, 1, 4);
        e->stroke = PUMP_STROKE_B;
        hyperHydrants_SoundPlay(0x367, side, 1, data->player);
        e->lastButton = 0x4000;
    }
    if ((s8)e->stroke == PUMP_STROKE_A) {
        if (e->pumpCount < 9) {
            e->pumpCount++;
        }
        if (frame >= end - 2.0f) {
            Hu3DMotionAttrChange(obj->model[0], 1, 1);
            Hu3DMotionAttrChange(obj->model[2], 1, 1);
            frame = end;
            e->stroke = PUMP_STILL;
        }
        hyperHydrants_PumpIdleFrames[side] = 0;
    } else if ((s8)e->stroke == PUMP_STROKE_B) {
        end = 0.0f;
        if (frame == end) {
            Hu3DMotionAttrChange(obj->model[0], 1, 1);
            Hu3DMotionAttrChange(obj->model[2], 1, 1);
            frame = end;
            e->stroke = PUMP_STILL;
        } else {
            e->blink = 0;
        }
        hyperHydrants_PumpIdleFrames[side] = 0;
    } else {
        if (e->pumpCount == 0) {
            hyperHydrants_Pressure[side] = 0;
        } else if (e->pumpCount < 2) {
            hyperHydrants_Pressure[side] = 1;
        } else if (e->pumpCount < 3) {
            hyperHydrants_Pressure[side] = 2;
        } else if (e->pumpCount < 4) {
            hyperHydrants_Pressure[side] = 3;
        } else if (e->pumpCount < 6) {
            hyperHydrants_Pressure[side] = 4;
        } else if (e->pumpCount < 8) {
            hyperHydrants_Pressure[side] = 5;
        } else {
            hyperHydrants_Pressure[side] = 6;
        }
        if (hyperHydrants_PumpIdleFrames[side] >= 2 && e->pumpCount > 0) {
            e->pumpCount--;
        }
        hyperHydrants_PumpIdleFrames[side]++;
    }
    Hu3DMotionTimeSet(obj->model[0], frame);
    Hu3DMotionTimeSet(obj->model[2], frame);
    if (frame == 0.0f) {
        e->blink ^= 1;
    } else {
        e->blink = 0;
    }
    if ((s8)e->blink != 0) {
        Hu3DModelPrimColorSet(obj->model[2], 0x40, 0x40, 0x40, 0);
        Hu3DModelEnvColorSet(obj->model[2], 0, 0, 0, 0);
    } else {
        Hu3DModelPrimColorSet(obj->model[2], 0, 0, 0, 0);
        Hu3DModelEnvColorSet(obj->model[2], 0x10, 0x10, 0x10, 0);
    }
    if (e->pumpTimer >= 31) {
        hyperHydrants_Pressure[side] = ((u8 *)&e->pumpCount)[1];
        e->pumpTimer = 0;
        e->pumpCount = 0;
    } else {
        e->pumpTimer++;
    }
}

typedef struct HyperHydrantsNozzle {
    /* 0x00 */ s16 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
} HyperHydrantsNozzle;
typedef struct HyperHydrantsSprayData {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ f32 unk8;
} HyperHydrantsSprayData;
extern s8 hyperHydrants_SprayNo;
void hyperHydrants_AimUpdate(omObjData *);
void hyperHydrants_SprayDraw(s16 model);
void HuParticleSetup(s16, s32, s32, void (*)(void));

// Create one team's water spray.
void hyperHydrants_SprayInit(omObjData *obj) {
    omObjData *player;
    HyperHydrantsNozzle *work;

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
    work = HuMemAllocTag(sizeof(HyperHydrantsNozzle), 0x7918);
    obj->data = work;
    memset(work, 0, sizeof(HyperHydrantsNozzle));
    work->unk0 = 5;
    work->unk4 = 180.0f;
    work->unk8 = 50.0f;
    ((HyperHydrantsSprayData *)HmfModelData[obj->model[0]].unkBC)->unk8 = hyperHydrants_SprayNo;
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
    omObjData *target;
    HyperHydrantsPlayerObj *pw;
    HyperHydrantsPlayer *e;
    HyperHydrantsAim *p;
    Vec pos;
    f32 ang;
    f32 max;
    f32 scale;
    s16 i;
    s16 best;
    s16 cnt;
    s8 side;
    u8 pl;
    u8 pad;
    s8 n;
    s16 lim;

    if (MgFlowStateGet() != 2) {
        return;
    }
    if (obj->work[0] == 0) {
        side = 0;
        if (hyperHydrants_Pressure[0] == 0) {
            return;
        }
        pl = hyperHydrants_LeftAimer;
    } else {
        side = 1;
        if (hyperHydrants_Pressure[1] == 0) {
            return;
        }
        pl = hyperHydrants_RightAimer;
    }
    player = D_800EC598_minigame[(s8)pl];
    pw = player->data;
    e = pw->hydrant;
    pad = pw->pad;
    p = obj->data;
    cnt = 0;
    if (GwPlayer[(s8)pl].stat & 1) {
        max = -1000.0f;
        best = 4;
        for (i = 0; i < 5; i++) {
            if (max < hyperHydrants_Flames[side][i]->trans.z) {
                max = hyperHydrants_Flames[side][i]->trans.z;
                best = i;
            }
            if (hyperHydrants_Flames[side][i]->trans.z >= -250.0f) {
                cnt++;
            }
        }
        target = hyperHydrants_Flames[side][best];
        ang = atan2df(target->trans.x - D_800EC598_minigame[(s8)pl]->trans.x,
                      target->trans.z - D_800EC598_minigame[(s8)pl]->trans.z);
        while (ang >= 360.0f) {
            ang -= 360.0f;
        }
        while (ang < 0.0f) {
            ang += 360.0f;
        }
        if (HYDRANTS_ABS((s32)ang - p->angle) > 5.0f) {
            Hu3DMotionAttrChange(D_800EC598_minigame[(s8)pl]->model[0], 1, 2);
            switch (GwPlayer[(s8)pl].cpu_difficulty) {
                case 3:
                    if ((s32)ang < p->angle) {
                        p->angle -= 4.0f;
                    } else {
                        p->angle += 4.0f;
                    }
                    break;
                case 2:
                    if ((rand8() & 0xFF) * 2 >> 8 == 0) {
                        if ((s32)ang < p->angle) {
                            p->angle -= 4.0f;
                        } else {
                            p->angle += 4.0f;
                        }
                    }
                    break;
                case 1:
                default:
                    if ((rand8() & 0xFF) * 3 >> 8 == 0) {
                        if ((s32)ang < p->angle) {
                            p->angle -= 2.0f;
                        } else {
                            p->angle += 2.0f;
                        }
                    }
                    break;
                case 0:
                    if ((rand8() & 0xFF) * 5 >> 8 == 0) {
                        if ((s32)ang < p->angle) {
                            p->angle -= 1.0f;
                        } else {
                            p->angle += 1.0f;
                        }
                    }
                    break;
            }
        } else {
            Hu3DMotionAttrChange(D_800EC598_minigame[(s8)pl]->model[0], 1, 1);
        }
        if (p->angle > 240.0f) {
            p->angle = 240.0f;
        }
        if (p->angle < 120.0f) {
            p->angle = 120.0f;
        }
        if (cnt >= 2) {
            D_800CDA7C_main[(s8)pad] |= 0x8000;
        } else {
            D_800CDA7C_main[(s8)pad] &= 0x7FFF;
        }
    } else if (HYDRANTS_ABS(D_800CBB6E_main[(s8)pad]) > 40) {
        if (D_800CBB6E_main[(s8)pad] < 0) {
            p->angle += 5.0f;
            if (p->angle > 240.0f) {
                p->angle = 240.0f;
            }
        } else if (D_800CBB6E_main[(s8)pad] > 0) {
            p->angle -= 5.0f;
            if (p->angle < 120.0f) {
                p->angle = 120.0f;
            }
        }
    } else if (HYDRANTS_ABS(D_800CBB6E_main[(s8)pad]) > 20) {
        if (D_800CBB6E_main[(s8)pad] < 0) {
            p->angle += 2.0f;
            if (p->angle > 240.0f) {
                p->angle = 240.0f;
            }
        } else if (D_800CBB6E_main[(s8)pad] > 0) {
            p->angle -= 2.0f;
            if (p->angle < 120.0f) {
                p->angle = 120.0f;
            }
        }
    }
    player->rot.y = p->angle;
    Hu3DModelRotSet(player->model[2], player->rot.x, player->rot.y, player->rot.z);
    if ((u16)D_800CDA7C_main[(s8)pad] & 0x8000) {
        p->spread += 3;
        lim = hyperHydrants_Pressure[side] * 15;
        if (lim < p->spread) {
            p->spread = lim;
        }
    } else {
        p->spread -= 3;
        if (p->spread < 5) {
            p->spread = 5;
        }
    }
    hyperHydrants_SprayWidth[side] = p->spread;
    if (p->spread > 50) {
        pos.x = e->nozzleSin * 110.0f + player->trans.x;
        pos.z = e->nozzleCos * 110.0f + player->trans.z;
    } else {
        pos.x = e->nozzleSin * 55.0f + player->trans.x;
        pos.z = e->nozzleCos * 55.0f + player->trans.z;
    }
    pos.y = 40.0f;
    n = 10;
    if (p->spread > 20) {
        n = 28;
    }
    hyperHydrants_SprayEmit(obj->model[0], &pos, (struct HyperHydrantsEmit *)p, n);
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
void hyperHydrants_SprayEmit(s16 model, Vec *pos, HyperHydrantsEmit *param, s8 n) {
    HmfData *hmf;
    HyperHydrantsSpray *sys;
    HyperHydrantsDrop *p;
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
    p = sys->particles;
    for (i = 0; i < count; i++, p++) {
        if (p->pos.y <= 0.0f) {
            p->vel = dir;
            r = (s32)((u32)(rand8() * 5) >> 7) * 0.1f;
            p->pos.x = r * dir.x + pos->x;
            p->pos.y = r * dir.y + pos->y;
            p->pos.z = r * dir.z + pos->z;
            if (param->spread > 20) {
                size = rand8() & 7;
            } else {
                size = rand8() % 3;
            }
            p->size = size + 2;
            if (--n == 0) {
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
    HyperHydrantsDrop *p;
    omObjData *o;
    HyperHydrantsFlame *w;
    s16 count;
    s16 i;
    s16 j;
    s32 side;
    s32 pad;
    f32 floor;
    f32 z0;
    f32 z1;
    f32 oz;
    f32 dx;
    s32 lim;
    s32 a;
    s32 b;

    hmf = HmfModelData[model].hmf;
    sys = HmfModelData[model].unkBC;
    count = hmf->unk1A;
    side = sys->side;
    if (sys->unk02 == 0) {
        sys->flags &= ~4;
        p = sys->particles;
        for (i = 0; i < count; i++, p++) {
            p->size = p->vel.x = p->vel.y = p->vel.z = p->pos.x = p->pos.y = p->pos.z = 0.0f;
            p->unk04 = 1.0f;
        }
        sys->unk02++;
    }
    p = sys->particles;
    if (side == 0) {
        pad = ((HyperHydrantsPlayerObj *)D_800EC598_minigame[hyperHydrants_LeftAimer]->data)->pad;
    } else {
        pad = ((HyperHydrantsPlayerObj *)D_800EC598_minigame[hyperHydrants_RightAimer]->data)->pad;
    }
    floor = ((u16)D_800CDA7C_main[pad] & 0x8000) ? -250.0f : -500.0f;
    for (i = 0; i < count; i++, p++) {
        if (p->pos.y > 0.0f) {
            if (p->pos.z < floor) {
                p->pos.y = p->size = 0.0f;
            } else {
                z0 = p->pos.z;
                z1 = z0 + p->vel.z;
                for (j = 0; j < 5; j++) {
                    o = hyperHydrants_Flames[side][j];
                    w = o->data;
                    if (w->radius == 0.0f) {
                        continue;
                    }
                    oz = o->trans.z;
                    dx = (o->trans.x - p->pos.x > 0.0f) ? o->trans.x - p->pos.x : 0.0f - (o->trans.x - p->pos.x);
                    if (z1 < z0) {
                        a = z1 < oz;
                        b = oz < z0;
                        if ((a & b) && dx < w->radius * o->scale.x) {
                            if ((u16)D_800CDA7C_main[pad] & 0x8000) {
                                p->pos.y = p->size = 0.0f;
                            }
                            w->hitF = 1;
                            break;
                        }
                    } else {
                        a = z0 < oz;
                        b = oz < z1;
                        if ((a & b) && dx < w->radius * o->scale.x) {
                            if ((u16)D_800CDA7C_main[pad] & 0x8000) {
                                p->pos.y = p->size = 0.0f;
                            }
                            w->hitF = 1;
                            break;
                        }
                    }
                }
            }
            p->pos.x += p->vel.x;
            p->pos.y += p->vel.y - 1.0f;
            p->pos.z += p->vel.z;
            switch (hyperHydrants_Pressure[side]) {
                case 0:
                    p->vel.x = p->vel.y = p->vel.z = p->pos.y = p->size = 0.0f;
                    break;
                case 1:
                    p->vel.x *= 0.6f;
                    p->vel.y *= 0.6f;
                    p->vel.z *= 0.6f;
                    if (hyperHydrants_SprayWidth[side] >= 6) {
                        p->vel.y -= 75.0f;
                    } else {
                        p->vel.y -= 2.5f;
                    }
                    break;
                case 2:
                    p->vel.x *= 0.7f;
                    p->vel.y *= 0.7f;
                    p->vel.z *= 0.7f;
                    if (hyperHydrants_SprayWidth[side] >= 6) {
                        p->vel.y -= 52.5f;
                    } else {
                        p->vel.y -= 1.75f;
                    }
                    break;
                case 3:
                    p->vel.x *= 0.8f;
                    p->vel.y *= 0.8f;
                    p->vel.z *= 0.8f;
                    if (hyperHydrants_SprayWidth[side] >= 6) {
                        p->vel.y -= 45.0f;
                    } else {
                        p->vel.y -= 1.5f;
                    }
                    break;
                case 4:
                    p->vel.x *= 0.8f;
                    p->vel.y *= 0.8f;
                    p->vel.z *= 0.8f;
                    if (hyperHydrants_SprayWidth[side] >= 6) {
                        p->vel.y -= 30.0f;
                    } else {
                        p->vel.y -= 1.0f;
                    }
                    break;
                case 5:
                    p->vel.x *= 0.9f;
                    p->vel.y *= 0.9f;
                    p->vel.z *= 0.9f;
                    if (hyperHydrants_SprayWidth[side] >= 6) {
                        p->vel.y -= 15.0f;
                    } else {
                        p->vel.y -= 0.5f;
                    }
                    break;
                default:
                    p->vel.x *= 0.99f;
                    p->vel.y *= 0.99f;
                    p->vel.z *= 0.99f;
                    if (hyperHydrants_SprayWidth[side] >= 6) {
                        p->vel.y -= 15.0f;
                    } else {
                        p->vel.y -= 0.5f;
                    }
                    break;
            }
        } else {
            p->size = 0.0f;
        }
    }
    for (j = 0; j < 5; j++) {
        o = hyperHydrants_Flames[side][j];
        w = o->data;
        if (w->hitF == 1) {
            if (hyperHydrants_Pressure[side] > 0) {
                MgPlayerEffectPlay(o, 2, o->trans.x, 100.0f, o->trans.z + 50.0f, 0, 0);
                if (w->hitFrames == 1) {
                    w->soundF = 1;
                }
                w->hitFrames++;
            }
            lim = 15;
            if ((u16)D_800CDA7C_main[pad] & 0x8000) {
                lim = 30;
            }
            if (w->shrinkF == 0 && w->hitFrames >= lim) {
                w->shrinkF = 1;
                w->hitFrames = 0;
            }
            w->hitF = 0;
        } else {
            w->hitFrames = 0;
        }
    }
}

typedef struct HyperHydrantsBigFlame {
    /* 0x00 */ s8 side;
    /* 0x01 */ char unk01[2];
    /* 0x03 */ s8 state;
    /* 0x04 */ char unk04[8];
    /* 0x0C */ f32 shadowScale;
    /* 0x10 */ char unk10[4];
    /* 0x14 */ s32 jumpAngle;
    /* 0x18 */ char unk18[8];
} HyperHydrantsBigFlame;
extern const char hyperHydrants_FlameTexName[];
extern s32 hyperHydrants_BigFlameNo;
extern u8 hyperHydrants_BigFlameSide;
extern s32 hyperHydrants_MaskX;
extern s32 hyperHydrants_MaskY;
void hyperHydrants_BigFlameUpdate(omObjData *);
void Hu3DCam3DToViewport(s16 camIndex, Vec *worldPos, Vec *outPos);
s16 HmfAnimRead(HmfData *, s32, char *);

// Create the big flame that drops in above one team.
void hyperHydrants_BigFlameInit(omObjData *obj) {
    Vec pos;
    f32 out[2];
    HyperHydrantsBigFlame *work;
    s16 model;

    obj->func = hyperHydrants_BigFlameUpdate;
    work = obj->data = HuMemAllocTag(sizeof(HyperHydrantsBigFlame), 0x7918);
    memset(work, 0, sizeof(HyperHydrantsBigFlame));
    work->side = hyperHydrants_BigFlameSide;
    work->state = BIG_FLAME_DROP;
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
    hyperHydrants_BigFlameNo++;
}

const char hyperHydrants_FlameTexName[] = "c201n_00_DEF";

void hyperHydrants_BigFlameBounce(omObjData *obj);

// The big flame drops, bounces and shrinks away at the end.
void hyperHydrants_BigFlameUpdate(omObjData *obj) {
    HyperHydrantsBigFlame *work = obj->data;
    HyperHydrantsBigFlame *other;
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
                if (work->state == BIG_FLAME_DROP) {
                    obj->trans.y -= 40.0f;
                    if (obj->trans.y < 0.0f) {
                        hyperHydrants_SoundPlay(0x366, 0, 1, 0);
                        work->state = BIG_FLAME_BOUNCE;
                        omVibrate(0, 10, 0, 10);
                        omVibrate(1, 10, 0, 10);
                        omVibrate(2, 10, 0, 10);
                        omVibrate(3, 10, 0, 10);
                    }
                } else if (work->state == BIG_FLAME_BOUNCE) {
                    hyperHydrants_BigFlameBounce(obj);
                }
                work->shadowScale += 0.5f;
                if (work->shadowScale > obj->scale.x / 2.0f) {
                    work->shadowScale = obj->scale.x / 2.0f;
                }
            } else {
                other = hyperHydrants_BigFlames->data;
                obj->trans.y = hyperHydrants_BigFlames->trans.y;
                work->shadowScale = other->shadowScale;
                work->state = other->state;
                if (work->state == BIG_FLAME_DROP && obj->trans.y < 0.0f) {
                    hyperHydrants_SoundPlay(0x366, 1, 1, 1);
                }
            }
            Hu3DModelScaleSet(obj->model[1], work->shadowScale, work->shadowScale, work->shadowScale);
            break;
        case 1:
            obj->trans.y = 0.0f;
            work->state = BIG_FLAME_DROP;
            break;
        case 2:
            hyperHydrants_BigFlameBounce(obj);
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

// Bounce the big flame a few times after it lands.
void hyperHydrants_BigFlameBounce(omObjData *obj) {
    HyperHydrantsBounce *work = obj->data;

    if (work->state == BIG_FLAME_BOUNCE) {
        if (work->jumpAngle < 1080.0f) {
            obj->trans.y = sindf(work->jumpAngle) * 50.0f + 0.0f;
            work->jumpAngle += 45.0f;
            if ((s32)work->jumpAngle == (s32)work->jumpAngle / 180 * 180) {
                work->jumpAngle += 180.0f;
            }
        } else {
            obj->trans.y = 0.0f;
            work->jumpAngle = 0.0f;
            work->state = BIG_FLAME_STILL;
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
    obj->trans.x = (&hyperHydrants_BigFlames)[work->side]->trans.x;
    obj->trans.z = (&hyperHydrants_BigFlames)[work->side]->trans.z;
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

// The flames hop out of the big flame before the start.
void hyperHydrants_FlameJumpOut(omObjData *obj) {
    HyperHydrantsFlame *work = obj->data;
    s32 angle = 0;

    if ((&hyperHydrants_BigFlames)[work->side]->trans.y > 0.0f) {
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
                ((HyperHydrantsBigFlame *)(&hyperHydrants_BigFlames)[work->side]->data)->state = BIG_FLAME_BOUNCE;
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
    s8 n;
    s8 kind;

    work = obj->data;
    n = hyperHydrants_FlameSpawnNo[work->side]++;
    if (n >= 16) {
        n %= 16;
    }
    kind = hyperHydrants_FlameSizeTbl[hyperHydrants_FlameLayout][n];
    work->radius = 50.0f;
    work->hitFrames = 0;
    work->soundF = 0;
    work->growF = 1;
    work->heading = FLAME_ENTERING;
    obj->trans.x = (&hyperHydrants_BigFlames)[work->side]->trans.x;
    obj->trans.z = (&hyperHydrants_BigFlames)[work->side]->trans.z;
    obj->trans.y = 0;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.1f;
    switch (kind) {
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
                obj->trans.z = (&hyperHydrants_BigFlames)[work->side]->trans.z;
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
    HyperHydrantsPlayer *ent;
    Vec **list;
    Vec *(*tbl)[6];
    Vec step;
    f32 px;
    f32 pz;
    s32 side;
    s32 i;
    s32 idx;

    obj->func = hyperHydrants_HoseUpdate;
    side = 1;
    if (hyperHydrants_HoseNo == 0) {
        obj->work[0] = 0;
        idx = hyperHydrants_LeftPumper;
        side = 0;
    } else {
        obj->work[0] = side;
        idx = hyperHydrants_RightPumper;
    }
    player = D_800EC598_minigame[idx];
    hyperHydrants_PumpOutlets[side].x = player->trans.x - 25.0f - 18.75f;
    hyperHydrants_PumpOutlets[side].y = 37.5f;
    if (*(u16 *)D_800A178C_main[GwPlayer[((HyperHydrantsPlayerObj *)player->data)->player].chr] == 6) {
        hyperHydrants_PumpOutlets[side].z = player->trans.z + 50.0f + 18.75f + 48.7f;
    } else {
        hyperHydrants_PumpOutlets[side].z = player->trans.z + 50.0f + 18.75f;
    }
    obj->scale.x = obj->scale.y = obj->scale.z = 1.6f;
    if (obj->work[0] == 0) {
        idx = hyperHydrants_LeftAimer;
    } else {
        idx = hyperHydrants_RightAimer;
    }
    player = D_800EC598_minigame[idx];
    ent = ((HyperHydrantsPlayerObj *)player->data)->hydrant;
    px = player->trans.x + ent->hoseSin * 60.0f;
    pz = player->trans.z + ent->hoseCos * 60.0f;
    step.x = ((hyperHydrants_PumpOutlets[side].x - px > 0.0f) ? hyperHydrants_PumpOutlets[side].x - px : 0.0f - (hyperHydrants_PumpOutlets[side].x - px)) / 5.0f;
    step.y = -8.5f;
    step.z = ((hyperHydrants_PumpOutlets[side].z - pz > 0.0f) ? hyperHydrants_PumpOutlets[side].z - pz : 0.0f - (hyperHydrants_PumpOutlets[side].z - pz)) / 5.0f;
    for (i = 0; i < 6; i++) {
        tbl = hyperHydrants_HosePoints;
        list = tbl[side];
        obj->model[i] = ModelRead3(0x2F0008, 0x899);
        Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
        list[i] = HuMemAllocTag(0x1C, 0x7918);
        if (side == 0) {
            Hu3DModelCameraSet(obj->model[i], 1);
        } else {
            Hu3DModelCameraSet(obj->model[i], 2);
        }
        list[i]->x = px + i * step.x;
        list[i]->y = i * step.y + 80.0f;
        list[i]->z = pz + i * step.z;
        if (i == 0) {
            obj->trans.x = list[0]->x;
            obj->trans.y = list[0]->y;
            obj->trans.z = list[0]->z;
        }
        Hu3DModelPosSet(obj->model[i], hyperHydrants_HosePoints[side][i]->x, hyperHydrants_HosePoints[side][i]->y, hyperHydrants_HosePoints[side][i]->z);
    }
    hyperHydrants_HoseNo++;
}

// Keep the hose attached while the aimer turns.
void hyperHydrants_HoseUpdate(omObjData *obj) {
    omObjData *player;
    HyperHydrantsPlayer *ent;
    Vec step;
    f32 px;
    f32 pz;
    s32 side;
    s32 i;
    s32 idx;

    switch (MgFlowStateGet()) {
        case 0:
        case 1:
            break;
        case 2:
            side = 1;
            if (obj->work[0] == 0) {
                idx = hyperHydrants_LeftAimer;
                side = 0;
            } else {
                idx = hyperHydrants_RightAimer;
            }
            player = D_800EC598_minigame[idx];
            ent = ((HyperHydrantsPlayerObj *)player->data)->hydrant;
            px = player->trans.x + ent->hoseSin * 60.0f;
            pz = player->trans.z + ent->hoseCos * 60.0f;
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

// Make the screen frame and the dark mask with a hole over the big flames.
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

// Open the hole wider once the big flames have landed.
void hyperHydrants_SpotlightUpdate(void) {
    if (MgFlowStateGet() == 0) {
        if (hyperHydrants_BigFlames->trans.y > 0.0f) {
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
    HyperHydrantsBigFlame *work = hyperHydrants_BigFlames->data;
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
    float new_var;
    if (from) {
        out->x = to->x - from->x;
        out->y = to->y - from->y;
        out->z = to->z - from->z;
        new_var = (out->x * out->x) + (out->y * out->y);
        len = HuSqrtf(new_var + (out->z * out->z));
    } else {
        out->x = to->x - from->x;
        out->y = to->y - from->y;
        out->z = to->z - from->z;
        new_var = (out->x * out->x) + (out->y * out->y);
        len = HuSqrtf(new_var + (out->z * out->z));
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
