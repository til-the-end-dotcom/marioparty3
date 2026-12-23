#include "common.h"
#include "mgresultdealer.h"
extern u8 mgresultdealer_FadeDispF;

extern u16 mgresultdealer_GameCoins;
extern u16 mgresultdealer_Multiplier;
extern s8 mgresultdealer_PlayerNo;
extern omObjData *mgresultdealer_ActorProc;

extern void (*mgresultdealer_ActorFunc)(void);

void espAttrSet(u16, u16);

void HmfModelLightSet(s16, s32);
void Hu3DCamAttach(s16, s32);

// Set up the results scene for the player of a Game Guy minigame
void mgresultdealer_OvlMain(void) {
    omObjData *obj;
    s16 count;
    s16 i;
    s16 j;

    count = 0;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < MB_MAX_PLAYERS; j++) {
            if (i != GwPlayer[j].group) {
                continue;
            }
            (&mgresultdealer_PlayerNo)[count] = j;
            count++;

            if (count >= 4) {
                break;
            }
        }
        if (count >= 4) {
            break;
        }
    }
    HmfSprInit(0x64);
    omInitObjMan(0x1E, 0x28);
    omCameraInitMulti(2);
    for (i = 0; i < 2; i++) {
        ScissorSet(i, 0.0f, 0.0f, 320.0f, 240.0f);
        ViewportSet(i, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
        Hu3DCamSetPerspective(i, 30.0f, 80.0f, 8000.0f);
    }
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    omSetStatBit(obj, 0xA0);
    obj->work[0] = 2;
    mgresultdealer_GameCoins = GwPlayer[mgresultdealer_PlayerNo].gameCoin;
    mgresultdealer_Multiplier = GwPlayer[mgresultdealer_PlayerNo].bonusCoin;
    omAddPrcObj(mgresultdealer_ActorsCreate, 0x1001, 0x2000, 0);
    omAddPrcObj(mgresultdealer_CoinsCreate, 0x1001, 0x2000, 0);
    omAddPrcObj(mgresultdealer_FadeCreate, 0x1001, 0x2000, 0);
    omAddPrcObj(mgresultdealer_ScoreCreate, 0x1001, 0x2000, 0);
    omAddObj(0, 0, 0, -1, mgresultdealer_MainUpdate);
    omAddObj(0, 0, 0, -1, (void (*)(omObjData *))mgresultdealer_ExitCheck);
    mgresultdealer_BackSprCreate();
    mgresultdealer_BackCreate();
    WipeCreateIn(0xFF, 0x10);
}

// Run the steps of the results scene
void mgresultdealer_MainUpdate(omObjData *object) {
    omObjData *obj;

    s32 step;
    f32 time;

    obj = mgresultdealer_ActorProc;
    step = mgresultdealer_MainStep;
    switch (step) {
        case 0:
            if ((s16)mgresultdealer_GameCoins * (s16)mgresultdealer_Multiplier > 0) {
                HuAudSeqPlay(0x46);
            } else {
                HuAudSeqPlay(0x47);
            }
            mgresultdealer_StepTimer = 0;
            step++;
            break;
        case 1:
            step += ++mgresultdealer_StepTimer >= 21;
            break;
        case 2:
            step++;
            mgresultdealer_ScoreStart();
            break;
        case 3:
            step += mgresultdealer_ScoreShownCheck() != 0;
            break;
        case 4:
            if (mgresultdealer_ScoreDoneCheck() == 1) {
                mgresultdealer_StepTimer = 0;
                step++;
            }
            break;
        case 5:
            step += mgresultdealer_ScoreCountedCheck() != 0;
            break;
        case 6:
            if (++mgresultdealer_StepTimer > 0) {
                step++;
                if ((s16)mgresultdealer_GameCoins * (s16)mgresultdealer_Multiplier <= 0) {
                    step = 11;
                }
            }
            break;
        case 7:
            step++;
            mgresultdealer_CoinsStart((s16)mgresultdealer_GameCoins * (s16)mgresultdealer_Multiplier);
            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[3]].motionNo, 0, 30, 2);
            break;
        case 8:
            step += mgresultdealer_CoinsDoneCheck() == 1;
            break;
        case 9:
            mgresultdealer_WinMotionSet();
            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[1]].motionNo, 0, 30, 0);
            CharFXPlayPlayer(0x274, mgresultdealer_PlayerNo);
            HuAudFXPlay(0x516);
            if ((s16)mgresultdealer_GameCoins * (s16)mgresultdealer_Multiplier >= 100) {
                Hu3DModelAttrChange(obj->model[4], 4, 0);
                Hu3DModelAttrChange(obj->model[5], 4, 0);
                Hu3DModelAttrChange(obj->model[6], 4, 0);
            } else if ((s16)mgresultdealer_GameCoins * (s16)mgresultdealer_Multiplier >= 50) {
                Hu3DModelAttrChange(obj->model[4], 4, 0);
                Hu3DModelAttrChange(obj->model[6], 4, 0);
            } else {
                Hu3DModelAttrChange(obj->model[5], 4, 0);
            }
            step++;
            mgresultdealer_SparkStart();
            break;
        case 10:
            time = HmfModelData[obj->model[0]].motionTime;
            if (Hu3DMotionData[HmfModelData[obj->model[0]].motionNo].unk02 <= time) {
                mgresultdealer_StepTimer = 0;
                step = 15;
            }
            break;
        case 11:
            step++;
            mgresultdealer_FadeStart();
            break;
        case 12:
            if (mgresultdealer_FadeDoneCheck() == 1) {
                step++;
                mgresultdealer_DropStart();
            }
            break;
        case 13:
            if (mgresultdealer_DropLandedCheck() == 1) {
                if (!(GwPlayer[mgresultdealer_PlayerNo].stat & 1)) {
                    omVibrate(mgresultdealer_PlayerNo, 20, 0, 20);
                }
                step++;
                mgresultdealer_LoseMotionSet();
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[2]].motionNo, 0, 30, 0);
                CharFXPlayPlayer(0x26B, mgresultdealer_PlayerNo);
            }
            break;
        case 14:
            time = HmfModelData[obj->model[0]].motionTime;
            if (Hu3DMotionData[HmfModelData[obj->model[0]].motionNo].unk02 <= time) {
                mgresultdealer_StepTimer = 0;
                step++;
            }
            break;
        case 15:
            step += ++mgresultdealer_StepTimer >= 15;
            break;
        case 16:
            mgresultdealer_GameCoins = 0;
            mgresultdealer_Multiplier = 0;
            WipeCreateOut(0, 20);
            HuAudSeqFadeOut(30);
            HuAudFXFadeOutAll(30);
            step++;
            break;
        case 17:
            if (WipeStatGet() == 0) {
                GMesGlyphKill();
                omOvlReturnEx(1);
            }
            break;
    }
    mgresultdealer_MainStep = step;
}

// Create the background model and take the camera from it
void mgresultdealer_BackCreate(void) {
    s16 model = ModelRead3(0x190002, 0x2002B9);

    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    HmfModelLightSet(model, 2);
    Hu3DCamAttach(model, 0);
    mgresultdealer_CameraSetFromModel(model);
}

// Fade out and return when the scene is done
void mgresultdealer_ExitCheck(void) {
    if (omSysExitReq == 1) {
        if (mgresultdealer_ExitState == 0) {
            WipeCreateOut(0, 0x14);
            mgresultdealer_ExitState = 1;
            return;
        }
        if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(0x1E);
            HuAudFXFadeOutAll(0x1E);
            GMesGlyphKill();
            omOvlReturnEx(1);
        }
    }
}

// Show the background picture
void mgresultdealer_BackSprCreate(void) {
    u16 sprite = InitEspriteSlot(espFileLoad(0x190000), 0, 0);

    espPosSet(sprite, 0xA0, 0x78);
    espAttrSet(sprite, 0x4000);
}

typedef struct MrdlCam {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ Vec eye;
    /* 0x14 */ Vec at;
    /* 0x20 */ char unk20[0xC];
    /* 0x2C */ f32 fov;
} MrdlCam;

// Copy the camera stored in a model to the game camera
void mgresultdealer_CameraSetFromModel(s16 model) {
    MrdlCam *cam;
    f32 m[4][4];
    f32 dx;
    f32 dy;
    f32 dz;
    f32 ang;
    f32 x;
    f32 y;
    s8 i;

    cam = (MrdlCam *)HmfModelData[model].hmf->unkBC;
    dx = cam->eye.x - cam->at.x;
    dy = cam->eye.y - cam->at.y;
    dz = cam->eye.z - cam->at.z;
    CZoom = HuSqrtf(dx * dx + dy * dy + dz * dz);
    ang = atan2df(dz, dx);
    CRot.y = -(ang - 90.0f);
    ang = -ang;
    m[0][0] = m[2][2] = cosdf(ang);
    m[2][0] = -sindf(ang);
    m[0][2] = sindf(ang);
    m[1][1] = m[3][3] = 1.0f;
    m[1][0] = m[3][0] = m[0][1] = m[2][1] = m[3][1] = m[1][2] = m[3][2] = m[0][3] = m[1][3] = m[2][3] = 0.0f;
    x = dx * m[0][0] + dy * m[1][0] + dz * m[2][0];
    y = dx * m[0][1] + dy * m[1][1] + dz * m[2][1];
    CRot.x = -atan2df(y, x);
    CRot.z = 0.0f;
    if (CZoom > 32000.0f) {
        CZoom = 32000.0f;
    }
    Center.x = cam->at.x;
    Center.y = cam->at.y;
    Center.z = cam->at.z;
    for (i = 0; i < 4; i++) {
        CRotM[i] = CRot;
        CenterM[i] = Center;
        CZoomM[i] = CZoom;
        Hu3DCamSetPerspective(i, cam->fov, 80.0f, 8000.0f);
    }
}

const u32 mgresultdealer_PlayerMotionIds[] = { 54, 55, 58, 55, 54, 55, 54, 55 };
