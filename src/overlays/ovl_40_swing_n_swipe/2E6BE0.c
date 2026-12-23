#include "common.h"
#include "swingNSwipe.h"

void swingNSwipe_Setup(void);

extern u16 omSysExitReq;

void swingNSwipe_Leave(omObjData *obj);

s32 MotionModelRead(s32);

void swingNSwipe_ExitWait(void);

void swingNSwipe_ComPlanInit(void);
s16 swingNSwipe_SpriteCreate(s32 file, u16 attr, u16 pri, s16 x, s16 y);
void swingNSwipe_PlayerCreate(omObjData *obj);
void swingNSwipe_RunnersCreate(omObjData *obj);
void swingNSwipe_BoxesCreate(omObjData *);
void swingNSwipe_EffectsCreate(omObjData *obj);
void swingNSwipe_MainStep(omObjData *);
extern omObjData *swingNSwipe_PlayerObj;

void MgPlayerMotionUpdate(omObjData *);
extern s16 swingNSwipe_PlayerNo;
extern s16 swingNSwipe_Walking;

void swingNSwipe_PlayerScriptUpdate(void);
void swingNSwipe_RunnersEnter(void);
void swingNSwipe_BoxesShow(void);
extern s16 swingNSwipe_MainStepNo;
extern s16 swingNSwipe_MainWait;
extern s16 swingNSwipe_Result;
extern u16 swingNSwipe_HitRunner;
extern u16 mgItemTbl[];
void GMesDurationSet(s16, s32);
void swingNSwipe_MainIntro(omObjData *obj);
void swingNSwipe_MainPlay(omObjData *obj);
void swingNSwipe_MainResult(omObjData *obj);
void swingNSwipe_RunnersEscape(void);
void swingNSwipe_RunnersLineUp(void);
void swingNSwipe_BoxFall(void);
void swingNSwipe_BoxOpen(void);
extern s16 swingNSwipe_IntroStep;
extern s16 swingNSwipe_IntroWait;
extern s16 swingNSwipe_PlayerScript;
extern s16 swingNSwipe_RunnerState;
extern s16 swingNSwipe_BoxState;

void swingNSwipe_EffectsUpdate(omObjData *);
s16 swingNSwipe_MotionLoad(s32 id);
extern u16 swingNSwipe_Smoke[];
extern u16 swingNSwipe_Effect[];
extern s16 swingNSwipe_EffectMotion[];

extern SwingNSwipeRunner swingNSwipe_Runner[];
extern SwingNSwipeBox swingNSwipe_Box[];
s32 MgPlayerMotionSet(omObjData *, u16);

extern SwingSpr24 *HmfSprData;
extern u16 mgItemTbl[];
extern Vec swingNSwipe_BoxPos[];
extern s32 swingNSwipe_AmountSpriteFile[];
extern SwingNSwipeRunner swingNSwipe_Sparkle;
s16 SprModelRead(s32 arg0, s32 arg1, s32 arg2);
void HuParticleFlagSet(s16, s32, s32);
void swingNSwipe_BoxShadowsUpdate(omObjData *obj);

extern s16 swingNSwipe_RunnerMotionShown[];

// Set up the overlay.
void swingNSwipe_Init(void) {
    swingNSwipe_Setup();
}

typedef struct SwingIdTbl {
    s16 v[4];
} SwingIdTbl;
extern SwingIdTbl swingNSwipe_PlayerTbl;
s32 omCameraViewAdd(void);
void swingNSwipe_Start(omObjData *obj);
void swingNSwipe_QuitCheck(omObjData *arg0);

// Set up objects, the view and the camera, and pick the player.
void swingNSwipe_Setup(void) {
    SwingIdTbl tbl = swingNSwipe_PlayerTbl;
    s32 cam;
    s16 i;

    Hu3DAnimInit(0x40);
    HmfSprInit(0x40);
    omInitObjMan(0x40, 0x40);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omCameraInit(1);
    cam = omCameraViewAdd();
    ScissorSet(cam, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cam, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(cam, 30.0f, 80.0f, 8000.0f);
    CZoom = 1800.0f;
    CRot.x = -15.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 174.5f;
    Center.z = 150.0f;
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    swingNSwipe_PlayerNo = (i < 4) ? tbl.v[i] : tbl.v[0];
    omAddObj(1000, 0, 0, -1, swingNSwipe_Start);
    omAddObj(2000, 0, 0, -1, swingNSwipe_QuitCheck);
}

// Create the background picture and the main objects.
void swingNSwipe_Start(omObjData *obj) {
    swingNSwipe_ComPlanInit();
    swingNSwipe_SpriteCreate(0x610000, 0x4000, 10, 160, 120);
    swingNSwipe_PlayerObj = omAddObj(10, 20, 20, -1, swingNSwipe_PlayerCreate);
    omAddObj(20, 20, 20, -1, swingNSwipe_RunnersCreate);
    omAddObj(30, 20, 20, -1, swingNSwipe_BoxesCreate);
    omAddObj(40, 20, 20, -1, swingNSwipe_EffectsCreate);
    obj->func = swingNSwipe_MainStep;
}

typedef struct SwingCpuInterval {
    s16 v[4];
} SwingCpuInterval;
typedef struct SwingCpuSpeed {
    f32 v[4];
} SwingCpuSpeed;
extern u16 mgItemOddsTbl[5];
extern SwingCpuInterval swingNSwipe_ComIntervalTbl;
extern SwingCpuSpeed swingNSwipe_ComSpeedTbl;
extern s16 swingNSwipe_Result;
extern s16 swingNSwipe_ComTarget;
extern s16 swingNSwipe_ComInterval;
extern s16 swingNSwipe_ComSpeed;

// Computer player: pick which runner to go for and how well to chase it.
void swingNSwipe_ComPlanInit(void) {
    s16 odds[5];
    SwingCpuInterval intervals = swingNSwipe_ComIntervalTbl;
    SwingCpuSpeed speeds = swingNSwipe_ComSpeedTbl;
    s16 i;
    s16 roll;

    swingNSwipe_Result = 1;
    GwPlayer[swingNSwipe_PlayerNo].bonusCoin = -1;
    if (!(GwPlayer[swingNSwipe_PlayerNo].stat & 1)) {
        return;
    }
    odds[0] = mgItemOddsTbl[0];
    for (i = 1; i < 5; i++) {
        odds[i] = odds[i - 1] + mgItemOddsTbl[i];
    }
    roll = (u8)(rand8() % 100);
    for (i = 0; i < 5; i++) {
        if (roll < odds[i]) {
            break;
        }
    }
    if (i <= 0) {
        i = 0;
    }
    if (i >= 4) {
        i = 4;
    }
    swingNSwipe_ComTarget = i;
    swingNSwipe_ComInterval = intervals.v[GwPlayer[swingNSwipe_PlayerNo].cpu_difficulty];
    swingNSwipe_ComSpeed = speeds.v[GwPlayer[swingNSwipe_PlayerNo].cpu_difficulty];
}

// Go through the start, play, finish and result steps.
void swingNSwipe_MainStep(omObjData *obj) {
    switch (swingNSwipe_MainStepNo) {
        case 0:
            WipeCreateIn(0xFF, 16);
            swingNSwipe_MainStepNo++;
            break;
        case 1:
            obj->func = swingNSwipe_MainIntro;
            swingNSwipe_MainStepNo++;
            break;
        case 2:
            if (++swingNSwipe_MainWait == 1) {
                GMesCreate(8);
            } else if (GMesStatGet() == 0) {
                swingNSwipe_MainWait = 0;
                swingNSwipe_MainStepNo++;
            }
            break;
        case 3:
            obj->func = swingNSwipe_MainPlay;
            swingNSwipe_MainStepNo++;
            break;
        case 4:
            if (++swingNSwipe_MainWait == 1) {
                GMesCreate(0x13);
                HuAudSeqFadeOut(120);
            } else if (GMesStatGet() == 0) {
                swingNSwipe_MainWait = 0;
                swingNSwipe_MainStepNo++;
            }
            break;
        case 5:
            obj->func = swingNSwipe_MainResult;
            swingNSwipe_MainStepNo++;
            break;
        case 6:
            if (++swingNSwipe_MainWait == 1) {
                switch (swingNSwipe_Result) {
                    case 0:
                        HuAudSeqPlay(0x68);
                        GMesDurationSet(GMesCreate(0x24), 120);
                        GwPlayer[swingNSwipe_PlayerNo].bonusCoin = mgItemTbl[(s16)swingNSwipe_HitRunner];
                        break;
                    case 1:
                        HuAudSeqPlay(0x6B);
                        GMesDurationSet(GMesCreate(0x1D), 120);
                        GwPlayer[swingNSwipe_PlayerNo].bonusCoin = -1;
                        break;
                }
            } else if (swingNSwipe_MainWait >= 135) {
                swingNSwipe_MainWait = 0;
                swingNSwipe_MainStepNo++;
            }
            break;
        case 7:
            obj->func = swingNSwipe_Leave;
            break;
    }
    swingNSwipe_RunnersEscape();
    swingNSwipe_RunnersLineUp();
    swingNSwipe_BoxFall();
    swingNSwipe_BoxOpen();
}

// Show the boxes, then bring in the runners and then the player.
void swingNSwipe_MainIntro(omObjData *obj) {
    switch (swingNSwipe_IntroStep) {
        case 0:
            if (WipeStatGet() == 1) {
                return;
            }
            HuAudSeqPlay(0x44);
            swingNSwipe_IntroStep++;
            break;
        case 1:
            swingNSwipe_BoxState = 1;
            if (swingNSwipe_IntroWait++ >= 30) {
                swingNSwipe_IntroWait = 0;
                swingNSwipe_IntroStep++;
            }
            break;
        case 2:
            swingNSwipe_RunnerState = 1;
            swingNSwipe_IntroStep++;
            break;
        case 3:
            if (swingNSwipe_IntroWait++ >= 60) {
                swingNSwipe_IntroWait = 0;
                swingNSwipe_IntroStep++;
            }
            break;
        case 4:
            swingNSwipe_PlayerScript = 1;
            swingNSwipe_IntroStep++;
            break;
        case 5:
            if (swingNSwipe_PlayerScript == 0) {
                obj->func = swingNSwipe_MainStep;
            }
            break;
    }
    swingNSwipe_PlayerScriptUpdate();
    swingNSwipe_RunnersEnter();
    swingNSwipe_BoxesShow();
}

extern s16 swingNSwipe_Timer;
extern s16 swingNSwipe_RunnerMotion[5];
extern s16 swingNSwipe_SmokeState;
extern s16 swingNSwipe_DustState;
void swingNSwipe_PlayerControl(void);
void swingNSwipe_RunnersWander(void);
void swingNSwipe_RunnersEscape(void);
void swingNSwipe_RunnersLineUp(void);
void swingNSwipe_BoxesFollow(void);

// Run the 10 second timer and the chase.
void swingNSwipe_MainPlay(omObjData *obj) {
    s16 i;

    swingNSwipe_Timer--;
    if (swingNSwipe_Timer == 300) {
        swingNSwipe_RunnerState = 2;
        GMesCreate(0x1A, 10, 160, 56);
    } else if (swingNSwipe_Timer >= 0) {
        GMesTimerValueSet((swingNSwipe_Timer + 29) / 30);
        swingNSwipe_PlayerControl();
        swingNSwipe_RunnersWander();
    } else {
        swingNSwipe_Result = 1;
        GMesTimerEnd();
        swingNSwipe_SmokeState = 1;
        swingNSwipe_DustState = 1;
        swingNSwipe_PlayerScript = 0;
        swingNSwipe_RunnerState = 0;
        HmfModelData[swingNSwipe_PlayerObj->model[0]].layerMotionNo = 0xFF;
        MgPlayerMotionSet(swingNSwipe_PlayerObj, 0);
        for (i = 0; i < 5; i++) {
            swingNSwipe_RunnerMotion[i] = 0;
        }
        obj->func = swingNSwipe_MainStep;
    }
    if (swingNSwipe_Result == 0) {
        swingNSwipe_Result = 0;
        GMesTimerEnd();
        swingNSwipe_SmokeState = 1;
        swingNSwipe_PlayerScript = 0;
        swingNSwipe_RunnerState = 4;
        for (i = 0; i < 5; i++) {
            swingNSwipe_RunnerMotion[i] = 0;
        }
        obj->func = swingNSwipe_MainStep;
    }
    swingNSwipe_RunnersEscape();
    swingNSwipe_RunnersLineUp();
    swingNSwipe_BoxesFollow();
}

extern s32 CharModelFileTbl[][6];
extern s16 swingNSwipe_ResultStep;
extern s16 swingNSwipe_ResultWait;
void swingNSwipe_BoxOpen(void);

// Show the hit runner's box, or line the runners up.
void swingNSwipe_MainResult(omObjData *obj) {
    s16 i;

    switch (swingNSwipe_ResultStep) {
        case 0:
            if (swingNSwipe_Result == 0) {
                swingNSwipe_BoxState = 4;
            } else if (swingNSwipe_Result == 1) {
                swingNSwipe_PlayerScript = 3;
                swingNSwipe_RunnerState = 3;
            }
            swingNSwipe_ResultStep++;
            break;
        case 1:
            if (swingNSwipe_ResultWait++ >= 90) {
                swingNSwipe_ResultStep++;
            }
            break;
        case 2:
            if (swingNSwipe_Result == 0) {
                MgPlayerMotionSet(swingNSwipe_PlayerObj, 6);
                CharVoicePlay(CharModelFileTbl[GwPlayer[swingNSwipe_PlayerNo].chr][0] | 0x35);
            } else if (swingNSwipe_Result == 1) {
                HuAudFXPlay(0x4F6);
                MgPlayerMotionSet(swingNSwipe_PlayerObj, 7);
                CharVoicePlay(CharModelFileTbl[GwPlayer[swingNSwipe_PlayerNo].chr][0] | 0x38);
                for (i = 0; i < 5; i++) {
                    swingNSwipe_RunnerMotion[i] = 4;
                }
            }
            obj->func = swingNSwipe_MainStep;
            break;
    }
    swingNSwipe_PlayerScriptUpdate();
    swingNSwipe_RunnersEscape();
    swingNSwipe_RunnersLineUp();
    swingNSwipe_BoxOpen();
}

// Fade out.
void swingNSwipe_Leave(omObjData *obj) {
    WipeCreateOut(0, 16);
    HuAudSeqFadeOut(30);
    HuAudFXFadeOutAll(30);
    obj->func = (void *)swingNSwipe_ExitWait;
}

// Leave once the screen has faded out.
void swingNSwipe_ExitWait(void) {
    if (WipeStatGet() != 1) {
        osViBlack(0U);
        omOvlReturnEx(1);
    }
}

// Leave early when asked to.
void swingNSwipe_QuitCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        obj->func = swingNSwipe_Leave;
    }
}

extern u16 swingNSwipe_HammerModel;
void Hu3DModelHookSet(s16, s16, char *);
void swingNSwipe_PlayerUpdate(omObjData *obj);

// Load the player's character, shadow and hammer.
void swingNSwipe_PlayerCreate(omObjData *obj) {
    s32 chr;
    u16 hammer;
    s32 charData;
    s32 modelFile;

    MgPhysicsInit();
    chr = GwPlayer[swingNSwipe_PlayerNo].chr;
    charData = CharModelFileTbl[chr][0];
    modelFile = CharModelFileTbl[chr][1];
    MgPlayerCreate(obj, charData, modelFile, (u16)swingNSwipe_PlayerNo, 0x2B9, 0x2B9);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 1, HuCharDataIdGet(chr, 1), 1, 0);
    MgPlayerMotionRegisterData(obj, 2, HuCharDataIdGet(chr, 2), 1, 0);
    MgPlayerMotionRegisterData(obj, 4, HuCharDataIdGet(chr, 0x18), 1, 0);
    MgPlayerMotionRegisterData(obj, 3, HuCharDataIdGet(chr, 4), 0, 0);
    MgPlayerMotionRegisterData(obj, 5, HuCharDataIdGet(chr, 0x91), 0, 0);
    MgPlayerMotionRegisterData(obj, 6, HuCharDataIdGet(chr, 0x35), 0, 0);
    MgPlayerMotionRegisterData(obj, 7, HuCharDataIdGet(chr, 0x38), 0, 0);
    MgPlayerMotionSet(obj, 4);
    omSetTra(obj, 0.0f, 0.0f, 1500.0f);
    obj->model[1] = ModelRead3(9, 0x2B9);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 1.5f, 1.0f, 1.5f);
    swingNSwipe_HammerModel = hammer = ModelRead3(0x610002, 0x2B9);
    Hu3DModelAttrChange(hammer, 0x4000, 0x4000);
    Hu3DModelHookSet(swingNSwipe_HammerModel, obj->model[0], "item_hook");
    obj->func = swingNSwipe_PlayerUpdate;
}

// Per-frame player update.
void swingNSwipe_PlayerUpdate(omObjData *obj) {
    f32 scale = 1.5f - obj->trans.y * 0.003f;

    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], scale, 1.0f, scale);
    if (swingNSwipe_Walking == 1 && HmfModelData[obj->model[0]].motionTime == 0.0f) {
        CharFXPlay(0x1F, GwPlayer[swingNSwipe_PlayerNo].chr);
    }
    MgPlayerMotionUpdate(obj);
}

void Hu3DMotionOverlaySet(s16, s16, s32);

s16 swingNSwipe_RunnerInFrontCheck(void);
extern s16 swingNSwipe_ScriptStep;
extern s16 swingNSwipe_ScriptWait;
extern s16 swingNSwipe_ReturnTime;
extern s16 swingNSwipe_Hopping;
extern f32 swingNSwipe_HopSpeed;
extern f32 swingNSwipe_PrevX;
extern f32 swingNSwipe_PrevZ;
extern Vec swingNSwipe_ReturnStart;
f32 atan2df(f32, f32);

// Walk the player in with two practice swings, and back to the middle at the end.
void swingNSwipe_PlayerScriptUpdate(void) {
    omObjData *obj = swingNSwipe_PlayerObj;

    if (swingNSwipe_PlayerScript == 0) {
        swingNSwipe_ReturnTime = 0;
        swingNSwipe_ScriptWait = 0;
        swingNSwipe_ScriptStep = 0;
    }
    if (swingNSwipe_PlayerScript == 1) {
        switch (swingNSwipe_ScriptStep) {
            case 0:
                obj->trans.z = 1500.0f;
                obj->rot.y = 180.0f;
                Hu3DMotionOverlaySet(obj->model[0], obj->motion[4], 0);
                MgPlayerMotionSet(obj, 1);
                swingNSwipe_ScriptStep++;
                break;
            case 1:
                swingNSwipe_Walking = 1;
                obj->trans.z -= 13.5f;
                if (obj->trans.z <= 550.0f) {
                    obj->trans.z = 550.0f;
                    swingNSwipe_ScriptStep++;
                }
                break;
            case 2:
                obj->rot.y -= 13.5f;
                if (obj->rot.y <= 0.0f) {
                    obj->rot.y = 0.0f;
                    swingNSwipe_ScriptStep++;
                }
                break;
            case 3:
                swingNSwipe_Walking = 0;
                Hu3DMotionOverlaySet(obj->model[0], obj->motion[4], 0);
                MgPlayerMotionSet(obj, 0);
                swingNSwipe_ScriptStep++;
                break;
            case 4:
                if (swingNSwipe_ScriptWait++ >= 10) {
                    swingNSwipe_ScriptWait = 0;
                    swingNSwipe_ScriptStep++;
                }
                break;
            case 5:
            case 8:
                HuAudFXPlay(0x4F8);
                Hu3DMotionOverlaySet(obj->model[0], obj->motion[5], 0);
                MgPlayerMotionSet(obj, 5);
                swingNSwipe_ScriptStep++;
                break;
            case 6:
            case 9:
                if (swingNSwipe_ScriptWait++ >= 10) {
                    swingNSwipe_ScriptWait = 0;
                    swingNSwipe_ScriptStep++;
                }
                break;
            case 7:
            case 10:
                if (Hu3DMotionData[HmfModelData[obj->model[0]].motionNo].unk02 == HmfModelData[obj->model[0]].motionTime) {
                    swingNSwipe_ScriptStep++;
                }
                break;
            case 11:
                Hu3DMotionOverlaySet(obj->model[0], obj->motion[4], 0);
                MgPlayerMotionSet(obj, 0);
                swingNSwipe_ScriptWait = 0;
                swingNSwipe_ScriptStep = 0;
                swingNSwipe_PlayerScript = 0;
                break;
        }
    }
    if (swingNSwipe_PlayerScript == 3) {
        switch (swingNSwipe_ScriptStep) {
            case 0:
                swingNSwipe_ReturnStart.x = obj->trans.x;
                swingNSwipe_ReturnStart.z = obj->trans.z;
                swingNSwipe_ReturnTime = 1;
                swingNSwipe_HopSpeed = -1.47f;
                HmfModelData[obj->model[0]].layerMotionNo = 0xFF;
                MgPlayerMotionSet(obj, 1);
                swingNSwipe_ScriptStep++;
                break;
            case 1:
                if (swingNSwipe_Hopping == 0) {
                    swingNSwipe_Walking = 1;
                    if (swingNSwipe_RunnerInFrontCheck() == 1) {
                        swingNSwipe_Hopping = 1;
                        MgPlayerMotionSet(obj, 3);
                        CharFXPlay(0x3A, GwPlayer[swingNSwipe_PlayerNo].chr);
                        swingNSwipe_Walking = 0;
                        return;
                    }
                }
                if (swingNSwipe_Hopping == 1) {
                    obj->trans.y += swingNSwipe_HopSpeed * swingNSwipe_HopSpeed * ((swingNSwipe_HopSpeed >= 0.0f) ? -17.0f : 17.0f);
                    if (swingNSwipe_HopSpeed >= 1.7f) {
                        swingNSwipe_HopSpeed = 1.7f;
                    } else {
                        swingNSwipe_HopSpeed += 0.11f;
                    }
                    if (swingNSwipe_HopSpeed >= 0.0f && obj->trans.y < 0.0f) {
                        obj->trans.y = 0.0f;
                        swingNSwipe_HopSpeed = -1.47f;
                        swingNSwipe_Walking = 1;
                        swingNSwipe_Hopping = 0;
                        CharFXPlay(0x31, GwPlayer[swingNSwipe_PlayerNo].chr);
                        MgPlayerMotionSet(obj, 1);
                    }
                }
                swingNSwipe_PrevX = obj->trans.x;
                swingNSwipe_PrevZ = obj->trans.z;
                obj->trans.x = swingNSwipe_ReturnStart.x - sindf(swingNSwipe_ReturnTime * 1.5f) * swingNSwipe_ReturnStart.x;
                obj->trans.z = swingNSwipe_ReturnStart.z - sindf(swingNSwipe_ReturnTime * 1.5f) * (swingNSwipe_ReturnStart.z - 400.0f);
                obj->rot.y = -atan2df(swingNSwipe_PrevZ - obj->trans.z, swingNSwipe_PrevX - obj->trans.x) + 270.0f;
                if (sindf(swingNSwipe_ReturnTime++ * 1.5f) == 1.0f || (obj->trans.x == 0.0f && obj->trans.z == 350.0f)) {
                    swingNSwipe_ScriptStep++;
                }
                break;
            case 2:
                if (obj->rot.y >= 360.0f) {
                    obj->rot.y -= 360.0f;
                }
                if (obj->rot.y < 0.0f) {
                    obj->rot.y += 360.0f;
                }
                if (obj->rot.y >= 180.0f) {
                    obj->rot.y += 15.0f;
                    if (obj->rot.y >= 360.0f) {
                        obj->rot.y = 0.0f;
                        swingNSwipe_ScriptStep++;
                    }
                } else if (obj->rot.y > 0.0f) {
                    obj->rot.y -= 15.0f;
                    if (obj->rot.y <= 0.0f) {
                        obj->rot.y = 0.0f;
                        swingNSwipe_ScriptStep++;
                    }
                } else if (obj->rot.y == 0.0f) {
                    swingNSwipe_ScriptStep++;
                }
                break;
            case 3:
                swingNSwipe_Walking = 0;
                MgPlayerMotionSet(obj, 0);
                swingNSwipe_ScriptStep++;
                break;
        }
    }
}

typedef struct SnsVec2 {
    f32 x;
    f32 y;
} SnsVec2;
extern f32 swingNSwipe_MinX;
extern f32 swingNSwipe_MinZ;
extern f32 swingNSwipe_MaxX;
extern f32 swingNSwipe_MaxZ;
extern u16 swingNSwipe_HitRunner;
extern s16 swingNSwipe_Swinging;
extern f32 swingNSwipe_ComAimTime;
extern s16 swingNSwipe_SwingTime;
extern SnsVec2 swingNSwipe_StickHistory[];
extern s16 swingNSwipe_StickIndex;
extern s16 swingNSwipe_SwingSounded;
extern f32 swingNSwipe_HammerX;
extern f32 swingNSwipe_HammerZ;
extern f32 swingNSwipe_DeltaX;
extern f32 swingNSwipe_DeltaZ;
extern f32 swingNSwipe_ComAimX;
extern f32 swingNSwipe_ComAimZ;
extern f32 swingNSwipe_ComAimAngle;
extern s16 swingNSwipe_StarState;
extern u16 HuPadBtnDown[];

// Move the player and swing the hammer.
void swingNSwipe_PlayerControl(void) {
    omObjData *obj;
    f32 moveX;
    f32 moveY;
    s16 i;
    s16 pad;
    s16 model;

    obj = swingNSwipe_PlayerObj;
    moveY = 0.0f;
    moveX = 0.0f;
    i = 0;
    if (!(GwPlayer[swingNSwipe_PlayerNo].stat & 1)) {
        pad = GwPlayer[swingNSwipe_PlayerNo].pad;
        if (HuPadBtnDown[pad] & 0x8000) {
            if (swingNSwipe_Swinging == 0) {
                swingNSwipe_Swinging = 1;
                for (i = 0; i < 10; i++) {
                    swingNSwipe_StickHistory[i].x = swingNSwipe_StickHistory[i].y = 0.0f;
                }
                Hu3DMotionOverlaySet(obj->model[0], obj->motion[5], 0);
                MgPlayerMotionSet(obj, 5);
            }
        }
        if (swingNSwipe_Swinging == 0) {
            swingNSwipe_StickHistory[swingNSwipe_StickIndex].x = HuPadStkX[pad];
            swingNSwipe_StickHistory[swingNSwipe_StickIndex++].y = HuPadStkY[pad];
            for (i = 0; i < 10; i++) {
                moveX += swingNSwipe_StickHistory[i].x;
                moveY += swingNSwipe_StickHistory[i].y;
            }
            moveX /= 100.0f;
            moveY /= 100.0f;
        }
    } else {
        if (swingNSwipe_Swinging == 0) {
            swingNSwipe_HammerX = cosdf(obj->rot.y - 90.0f) * 100.0f + obj->trans.x;
            swingNSwipe_HammerZ = obj->trans.z - sindf(obj->rot.y - 90.0f) * 100.0f;
            model = swingNSwipe_Runner[swingNSwipe_ComTarget].model;
            swingNSwipe_DeltaX = swingNSwipe_HammerX - HmfModelData[model].pos.x;
            swingNSwipe_DeltaZ = swingNSwipe_HammerZ - HmfModelData[model].pos.z;
            if (HuSqrtf(swingNSwipe_DeltaX * swingNSwipe_DeltaX + swingNSwipe_DeltaZ * swingNSwipe_DeltaZ) <= 100.0f) {
                swingNSwipe_Swinging = 1;
                for (i = 0; i < 10; i++) {
                    swingNSwipe_StickHistory[i].x = swingNSwipe_StickHistory[i].y = 0.0f;
                }
                Hu3DMotionOverlaySet(obj->model[0], obj->motion[5], 0);
                MgPlayerMotionSet(obj, 5);
            }
        }
        if (swingNSwipe_ComInterval <= swingNSwipe_ComAimTime++ && swingNSwipe_Swinging == 0) {
            swingNSwipe_ComAimTime = 0.0f;
            swingNSwipe_ComAimX = obj->trans.x - HmfModelData[swingNSwipe_Runner[swingNSwipe_ComTarget].model].pos.x;
            swingNSwipe_ComAimZ = obj->trans.z - HmfModelData[swingNSwipe_Runner[swingNSwipe_ComTarget].model].pos.z;
            swingNSwipe_ComAimAngle = -atan2df(swingNSwipe_ComAimX, -swingNSwipe_ComAimZ) + 270.0f;
        }
        i = 0;
        swingNSwipe_StickHistory[swingNSwipe_StickIndex].x = (s16)swingNSwipe_ComSpeed / 2 * cosdf(swingNSwipe_ComAimAngle);
        swingNSwipe_StickHistory[swingNSwipe_StickIndex++].y = (s16)swingNSwipe_ComSpeed / 2 * sindf(swingNSwipe_ComAimAngle);
        for (; i < 10; i++) {
            moveX += swingNSwipe_StickHistory[i].x;
            moveY += swingNSwipe_StickHistory[i].y;
        }
        moveX /= 10.0f;
        moveY /= 10.0f;
    }
    if (swingNSwipe_StickIndex >= 10) {
        swingNSwipe_StickIndex = 0;
    }
    if (swingNSwipe_Swinging == 1) {
        if (swingNSwipe_SwingSounded == 0) {
            HuAudFXPlay(0x4F8);
            swingNSwipe_SwingSounded = 1;
        }
        if (swingNSwipe_SwingTime >= 7 && HmfModelData[obj->model[0]].motionTime == 16.0f) {
            swingNSwipe_SwingTime = 0;
            swingNSwipe_HammerX = cosdf(obj->rot.y - 90.0f) * 100.0f + obj->trans.x;
            swingNSwipe_HammerZ = obj->trans.z - sindf(obj->rot.y - 90.0f) * 100.0f;
            for (i = 0; i < 5; i++) {
                model = swingNSwipe_Runner[i].model;
                swingNSwipe_DeltaX = swingNSwipe_HammerX - HmfModelData[model].pos.x;
                swingNSwipe_DeltaZ = swingNSwipe_HammerZ - HmfModelData[model].pos.z;
                if (HuSqrtf(swingNSwipe_DeltaX * swingNSwipe_DeltaX + swingNSwipe_DeltaZ * swingNSwipe_DeltaZ) <= 125.0f) {
                    swingNSwipe_HitRunner = i;
                    swingNSwipe_RunnerState = 5;
                    swingNSwipe_BoxState = 3;
                    swingNSwipe_StarState = 1;
                    swingNSwipe_Result = 0;
                    omVibrate(swingNSwipe_PlayerNo, 2, 2, 20);
                    HuAudFXPlay(0x4F4);
                    HuAudFXPlay(0x4F5);
                    break;
                }
            }
        } else {
            swingNSwipe_SwingTime++;
        }
        if (Hu3DMotionData[HmfModelData[obj->model[0]].motionNo].unk02 == HmfModelData[obj->model[0]].motionTime && swingNSwipe_SwingTime >= 7) {
            swingNSwipe_Swinging = 0;
            swingNSwipe_SwingTime = 0;
            swingNSwipe_SwingSounded = 0;
        }
    } else if (swingNSwipe_Swinging == 0) {
        obj->trans.x = moveX + obj->trans.x;
        obj->trans.z = obj->trans.z - moveY;
        if (swingNSwipe_RunnerInFrontCheck() == 1) {
            obj->trans.x = obj->trans.x - moveX;
            obj->trans.z = moveY + obj->trans.z;
        }
        if (obj->trans.z > swingNSwipe_MaxZ) {
            obj->trans.z = swingNSwipe_MaxZ;
        } else if (obj->trans.z < swingNSwipe_MinZ) {
            obj->trans.z = swingNSwipe_MinZ;
        }
        if (obj->trans.x > swingNSwipe_MaxX) {
            obj->trans.x = swingNSwipe_MaxX;
        } else if (obj->trans.x < swingNSwipe_MinX) {
            obj->trans.x = swingNSwipe_MinX;
        }
    }
    if ((moveX != 0.0f) | (moveY != 0.0f)) {
        if (swingNSwipe_Swinging == 0) {
            if (HmfModelData[obj->model[0]].motionTime == 0.0f) {
                CharFXPlay(0x1F, GwPlayer[swingNSwipe_PlayerNo].chr);
            }
            Hu3DMotionOverlaySet(obj->model[0], obj->motion[4], 0);
            MgPlayerMotionSet(obj, 1);
            obj->rot.y = -atan2df(-moveX, -moveY);
        }
    } else if (swingNSwipe_Swinging == 0) {
        Hu3DMotionOverlaySet(obj->model[0], obj->motion[4], 0);
        MgPlayerMotionSet(obj, 0);
    }
}

extern s16 swingNSwipe_RunnerMotionFile[5];
void swingNSwipe_RunnersUpdate(omObjData *);

// Create the five runners and their motions.
void swingNSwipe_RunnersCreate(omObjData *obj) {
    s16 i;

    swingNSwipe_Runner[0].model = ModelRead3(0xA0109, 0x2B9);
    swingNSwipe_Runner[0].shadow = ModelRead3(9, 0x2B9);
    for (i = 1; i < 5; i++) {
        swingNSwipe_Runner[i].model = Hu3DModelLink(swingNSwipe_Runner[0].model);
        swingNSwipe_Runner[i].shadow = Hu3DModelLink(swingNSwipe_Runner[0].shadow);
    }
    for (i = 0; i < 5; i++) {
        Hu3DModelCameraSet(swingNSwipe_Runner[i].model, 0);
        Hu3DModelScaleSet(swingNSwipe_Runner[i].shadow, 1.5f, 1.0f, 1.5f);
        Hu3DModelCameraSet(swingNSwipe_Runner[i].shadow, 0);
    }
    swingNSwipe_RunnerMotionFile[0] = swingNSwipe_MotionLoad(0xA0102);
    swingNSwipe_RunnerMotionFile[1] = swingNSwipe_MotionLoad(0xA0103);
    swingNSwipe_RunnerMotionFile[2] = swingNSwipe_MotionLoad(0xA010A);
    swingNSwipe_RunnerMotionFile[3] = swingNSwipe_MotionLoad(0xA010B);
    swingNSwipe_RunnerMotionFile[4] = swingNSwipe_MotionLoad(0xA010C);
    for (i = 0; i < 5; i++) {
        Hu3DMotionShiftSet(swingNSwipe_Runner[i].model, HmfModelData[swingNSwipe_RunnerMotionFile[0]].motionNo, 0, 30, 2);
    }
    swingNSwipe_RunnerState = 0;
    obj->func = swingNSwipe_RunnersUpdate;
}

// Change the runners' motions and place their shadows.
void swingNSwipe_RunnersUpdate(omObjData *obj) {
    s16 i;
    f32 scale;

    for (i = 0; i < 5; i++) {
        if (swingNSwipe_RunnerMotionShown[i] != swingNSwipe_RunnerMotion[i]) {
            switch (swingNSwipe_RunnerMotionShown[i] = swingNSwipe_RunnerMotion[i]) {
                case 0:
                case 1:
                case 3:
                case 4:
                    Hu3DMotionShiftSet(swingNSwipe_Runner[i].model, HmfModelData[swingNSwipe_RunnerMotionFile[swingNSwipe_RunnerMotionShown[i]]].motionNo, 0, 30, 2);
                    break;
                case 2:
                    Hu3DMotionCopy(swingNSwipe_Runner[i].model, swingNSwipe_RunnerMotionFile[swingNSwipe_RunnerMotionShown[i]]);
                    break;
            }
        }
    }
    for (i = 0; i < 5; i++) {
        scale = 1.5f - HmfModelData[swingNSwipe_Runner[i].model].pos.y * 0.00375f;
        if (scale <= 0.0f) {
            scale = 0.0f;
        }
        Hu3DModelPosSet(swingNSwipe_Runner[i].shadow, HmfModelData[swingNSwipe_Runner[i].model].pos.x, 0.0f, HmfModelData[swingNSwipe_Runner[i].model].pos.z);
        Hu3DModelScaleSet(swingNSwipe_Runner[i].shadow, scale, 1.0f, scale);
    }
}

typedef struct SnsVec5 {
    Vec v[5];
} SnsVec5;
extern s16 swingNSwipe_EnterStep[];
extern s16 swingNSwipe_EnterTime[];

// Walk the runners in and have them pick up the boxes.
void swingNSwipe_RunnersEnter(void) {
    SnsVec5 start = {
        {
            { -575.0f, 0.0f, 600.0f },
            { -625.0f, 0.0f, 800.0f },
            { -675.0f, 0.0f, 1000.0f },
            { 625.0f, 0.0f, 800.0f },
            { 675.0f, 0.0f, 1000.0f },
        },
    };
    SnsVec5 end = {
        {
            { 0.0f, 0.0f, -250.0f },
            { -190.0f, 0.0f, -50.0f },
            { -370.0f, 0.0f, 200.0f },
            { 190.0f, 0.0f, -50.0f },
            { 370.0f, 0.0f, 200.0f },
        },
    };
    f32 x;
    f32 z;
    s16 i;
    s16 model;
    s16 shadow;
    s16 box;

    if (swingNSwipe_RunnerState == 1) {
        for (i = 0; i < 5; i++) {
            model = (u16)swingNSwipe_Runner[i].model;
            shadow = (u16)swingNSwipe_Runner[i].shadow;
            box = (u16)swingNSwipe_Box[i].model;
            switch (swingNSwipe_EnterStep[i]) {
                case 0:
                    Hu3DModelPosSet(model, start.v[i].x, 0.0f, start.v[i].z);
                    Hu3DModelPosSet(shadow, HmfModelData[model].pos.x, 0.0f, HmfModelData[model].pos.z);
                    swingNSwipe_RunnerMotion[i] = 1;
                    Hu3DModelCameraSet(model, 1);
                    Hu3DModelCameraSet(shadow, 1);
                    swingNSwipe_EnterStep[i]++;
                    break;
                case 1:
                    x = HmfModelData[model].pos.x;
                    z = HmfModelData[model].pos.z;
                    if (i < 3) {
                        HmfModelData[model].pos.x += 2.5f;
                    } else {
                        HmfModelData[model].pos.x -= 2.5f;
                    }
                    HmfModelData[model].pos.z -= 10.0f;
                    HmfModelData[model].rot.y = -atan2df(z - HmfModelData[model].pos.z, x - HmfModelData[model].pos.x) + 270.0f;
                    if (end.v[i].z >= HmfModelData[model].pos.z) {
                        HmfModelData[model].pos.z = end.v[i].z;
                        swingNSwipe_EnterStep[i]++;
                    }
                    break;
                case 2:
                    if (i < 3) {
                        HmfModelData[model].rot.y -= 6.75f;
                        if (HmfModelData[model].rot.y <= 90.0f) {
                            HmfModelData[model].rot.y = 90.0f;
                            swingNSwipe_EnterStep[i]++;
                        }
                    } else {
                        HmfModelData[model].rot.y += 6.75f;
                        if (HmfModelData[model].rot.y >= 270.0f) {
                            HmfModelData[model].rot.y = 270.0f;
                            swingNSwipe_EnterStep[i]++;
                        }
                    }
                    break;
                case 3:
                    x = HmfModelData[model].pos.x;
                    z = HmfModelData[model].pos.z;
                    if (i < 3) {
                        HmfModelData[model].pos.x += 10.0f;
                    } else {
                        HmfModelData[model].pos.x -= 10.0f;
                    }
                    HmfModelData[model].rot.y = -atan2df(z - HmfModelData[model].pos.z, x - HmfModelData[model].pos.x) + 270.0f;
                    if (i < 3) {
                        if (end.v[i].x <= HmfModelData[model].pos.x) {
                            HmfModelData[model].pos.x = end.v[i].x;
                            swingNSwipe_EnterStep[i]++;
                        }
                    } else {
                        if (end.v[i].x >= HmfModelData[model].pos.x) {
                            HmfModelData[model].pos.x = end.v[i].x;
                            swingNSwipe_EnterStep[i]++;
                        }
                    }
                    break;
                case 4:
                    if (i < 3) {
                        HmfModelData[model].rot.y -= 6.75f;
                        if (HmfModelData[model].rot.y <= 0.0f) {
                            HmfModelData[model].rot.y = 0.0f;
                            swingNSwipe_RunnerMotion[i] = 2;
                            swingNSwipe_EnterStep[i]++;
                        }
                    } else {
                        HmfModelData[model].rot.y += 6.75f;
                        if (HmfModelData[model].rot.y >= 360.0f) {
                            HmfModelData[model].rot.y = 0.0f;
                            swingNSwipe_RunnerMotion[i] = 2;
                            swingNSwipe_EnterStep[i]++;
                        }
                    }
                    break;
                case 5:
                    HmfModelData[box].pos.y = (1.0f - cosdf(swingNSwipe_EnterTime[i] * 4.5f)) * 140.0f;
                    if (swingNSwipe_EnterTime[i] > 10.0f) {
                        HmfModelData[box].pos.z = end.v[i].z + 100.0f - sindf((swingNSwipe_EnterTime[i] - 10.0f) * 9.0f) * 50.0f;
                    }
                    if (sindf(swingNSwipe_EnterTime[i]++ * 4.5f) == 1.0f) {
                        swingNSwipe_EnterTime[i] = 0;
                        swingNSwipe_EnterStep[i]++;
                    }
                    break;
                case 6:
                    if (i == 0) {
                        swingNSwipe_RunnerState = 0;
                        swingNSwipe_BoxState = 2;
                    }
                    break;
            }
        }
    }
}

typedef struct SwingNSwipeWander {
    /* 0x0 */ u16 angle;
    /* 0x2 */ s16 dir;
    /* 0x4 */ s16 unused04[3];
} SwingNSwipeWander;
extern s16 swingNSwipe_WanderStep[];
s16 swingNSwipe_PlayerInFrontCheck(s16 index);
s16 swingNSwipe_RunnerNearCheck(s16 index);
extern SnsVec2 swingNSwipe_WanderTurn[];

// Move the runners around at random.
void swingNSwipe_RunnersWander(void) {
    SwingNSwipeWander wander[5];
    SwingNSwipeWander *turn;
    f32 x;
    f32 z;
    f32 dx;
    f32 dz;
    s16 i;
    s16 model;

    if (swingNSwipe_RunnerState == 2) {
        for (i = 0; i < 5; i++) {
            model = (u16)swingNSwipe_Runner[i].model;
            switch (swingNSwipe_WanderStep[i]) {
                case 0:
                    swingNSwipe_RunnerMotion[i] = 3;
                    wander[i].angle = (s16)((u8)(rand8() % 180) + 90.0f) % 360;
                    wander[i].dir = rand8() & 1;
                    swingNSwipe_WanderStep[i]++;
                    break;
                case 1:
                    if (wander[i].dir == 0) {
                        HmfModelData[model].rot.y += 10.0f;
                        if ((u8)(rand8() % 10) == 0) {
                            if (HmfModelData[model].rot.y <= 360.0f) {
                                HmfModelData[model].rot.y -= 360.0f;
                            }
                            swingNSwipe_WanderStep[i]++;
                        }
                    } else {
                        HmfModelData[model].rot.y -= 10.0f;
                        if ((u8)(rand8() % 10) == 0) {
                            if (HmfModelData[model].rot.y < 0.0f) {
                                do {
                                    HmfModelData[model].rot.y += 360.0f;
                                } while (0);
                            }
                            swingNSwipe_WanderStep[i]++;
                        }
                    }
                    swingNSwipe_WanderTurn[i].x = swingNSwipe_WanderTurn[i].y = 0.0f;
                    break;
                case 2:
                    x = HmfModelData[model].pos.x;
                    z = HmfModelData[model].pos.z;
                    dx = cosdf(HmfModelData[model].rot.y + 270.0f) * 10.0f;
                    dz = sindf(HmfModelData[model].rot.y + 270.0f) * 10.0f;
                    HmfModelData[model].pos.x = dx + HmfModelData[model].pos.x;
                    HmfModelData[model].pos.z -= dz;
                    HmfModelData[model].rot.y = -atan2df(z - HmfModelData[model].pos.z, x - HmfModelData[model].pos.x) + 270.0f;
                    if (swingNSwipe_PlayerInFrontCheck(i) == 1 || swingNSwipe_RunnerNearCheck(i) == 1) {
                        HmfModelData[model].pos.x -= dx;
                        HmfModelData[model].pos.z = dz + HmfModelData[model].pos.z;
                        swingNSwipe_WanderStep[i]++;
                        wander[i].angle = (s16)((u8)(rand8() % 180) + 90.0f);
                    } else if (HmfModelData[model].pos.x > swingNSwipe_MaxX) {
                        HmfModelData[model].pos.x = swingNSwipe_MaxX;
                        swingNSwipe_WanderStep[i]++;
                        wander[i].angle = 270;
                    } else if (HmfModelData[model].pos.x < swingNSwipe_MinX) {
                        HmfModelData[model].pos.x = swingNSwipe_MinX;
                        swingNSwipe_WanderStep[i]++;
                        wander[i].angle = 90;
                    } else if (HmfModelData[model].pos.z > swingNSwipe_MaxZ) {
                        HmfModelData[model].pos.z = swingNSwipe_MaxZ;
                        swingNSwipe_WanderStep[i]++;
                        wander[i].angle = 0;
                    } else if (HmfModelData[model].pos.z < swingNSwipe_MinZ) {
                        HmfModelData[model].pos.z = swingNSwipe_MinZ;
                        swingNSwipe_WanderStep[i]++;
                        wander[i].angle = 180;
                    }
                    break;
                case 3:
                    turn = &wander[i];
                    turn->angle = (s16)turn->angle % 360;
                    turn->dir = rand8() & 1;
                    swingNSwipe_WanderStep[i] = 1;
                    break;
            }
        }
    }
    for (i = 0; i < 5; i++) {
        model = (u16)swingNSwipe_Runner[i].model;
        if (swingNSwipe_WanderStep[i] == 2) {
            if (swingNSwipe_WanderTurn[i].y < 0.0f) {
                HmfModelData[model].rot.y += 3.0f;
                swingNSwipe_WanderTurn[i].y += 1.0f;
            } else if (swingNSwipe_WanderTurn[i].y > 0.0f) {
                HmfModelData[model].rot.y -= 3.0f;
                swingNSwipe_WanderTurn[i].y -= 1.0f;
            } else {
                swingNSwipe_WanderTurn[i].y = (u8)(rand8() % 80) - 40;
            }
        }
    }
}

extern s16 swingNSwipe_EscapeStep[];
extern s16 swingNSwipe_EscapeTime[];
extern f32 swingNSwipe_HitRiseSpeed;
extern f32 swingNSwipe_HitAngle;
extern Vec swingNSwipe_EscapeStart[];
void Hu3DMotionSpeedSet(s16, f32);

// The runners run away and the hit one flies off.
void swingNSwipe_RunnersEscape(void) {
    omObjData *obj = swingNSwipe_PlayerObj;
    f32 x;
    f32 z;
    s16 i;
    s16 model;
    s16 shadow;

    if (swingNSwipe_RunnerState == 4) {
        for (i = 0; i < 5; i++) {
            if (i != (s16)swingNSwipe_HitRunner) {
                model = (u16)swingNSwipe_Runner[i].model;
                shadow = (u16)swingNSwipe_Runner[i].shadow;
                switch (swingNSwipe_EscapeStep[i]) {
                    case 0:
                        swingNSwipe_EscapeStart[i].x = HmfModelData[model].pos.x;
                        swingNSwipe_EscapeStart[i].y = HmfModelData[model].pos.y;
                        swingNSwipe_RunnerMotion[i] = 1;
                        Hu3DMotionSpeedSet(model, 2.0f);
                        swingNSwipe_EscapeTime[i] = 1;
                        swingNSwipe_EscapeStep[i]++;
                        break;
                    case 1:
                        x = HmfModelData[model].pos.x;
                        z = HmfModelData[model].pos.z;
                        if (obj->trans.x <= HmfModelData[model].pos.x) {
                            HmfModelData[model].pos.x += 10.0f;
                        } else {
                            HmfModelData[model].pos.x -= 10.0f;
                        }
                        HmfModelData[model].pos.z += 27.0f;
                        HmfModelData[model].rot.y = -atan2df(z - HmfModelData[model].pos.z, x - HmfModelData[model].pos.x) + 270.0f;
                        if (HmfModelData[model].pos.x <= -1200.0f) {
                            swingNSwipe_EscapeStep[i]++;
                        }
                        break;
                    case 2:
                        Hu3DModelCameraSet(model, 0);
                        Hu3DModelCameraSet(shadow, 0);
                        swingNSwipe_EscapeStep[i]++;
                        break;
                }
            }
        }
    }
    if (swingNSwipe_RunnerState == 4 || swingNSwipe_RunnerState == 5) {
        for (i = 0; i < 5; i++) {
            if (i == (s16)swingNSwipe_HitRunner) {
                model = (u16)swingNSwipe_Runner[i].model;
                shadow = (u16)swingNSwipe_Runner[i].shadow;
                switch (swingNSwipe_EscapeStep[i]) {
                    case 0:
                        swingNSwipe_HitAngle = swingNSwipe_PlayerObj->rot.y + 270.0f;
                        swingNSwipe_HitRiseSpeed = -2.0f;
                        HmfModelData[model].rot.y = swingNSwipe_HitAngle;
                        swingNSwipe_RunnerMotion[i] = 3;
                        swingNSwipe_EscapeStep[i]++;
                        break;
                    case 1:
                        HmfModelData[model].pos.x -= cosdf(swingNSwipe_HitAngle + 270.0f) * 100.0f;
                        HmfModelData[model].pos.z += sindf(swingNSwipe_HitAngle + 270.0f) * 100.0f;
                        HmfModelData[model].pos.y += swingNSwipe_HitRiseSpeed * swingNSwipe_HitRiseSpeed * ((swingNSwipe_HitRiseSpeed <= 0.0f) ? 17.5f : -17.5f);
                        if (HmfModelData[model].pos.z <= -4000.0f && HmfModelData[model].scale.x > 0.0f) {
                            HmfModelData[model].scale.x = HmfModelData[model].scale.y = HmfModelData[model].scale.z -= 0.025f;
                        }
                        if (swingNSwipe_HitRiseSpeed <= 0.0f) {
                            swingNSwipe_HitRiseSpeed += 0.11f;
                        } else {
                            swingNSwipe_HitRiseSpeed = 0.0f;
                        }
                        if (sindf(swingNSwipe_EscapeTime[i] * 3.0f) != 1.0f) {
                            HmfModelData[model].rot.x = 0.0f - sindf(swingNSwipe_EscapeTime[i]++ * 3.0f) * 90.0f;
                        } else {
                            HmfModelData[model].rot.x = -90.0f;
                        }
                        if (HmfModelData[model].pos.x >= 5000.0f || HmfModelData[model].pos.x <= -5000.0f || HmfModelData[model].pos.z >= 5000.0f || HmfModelData[model].pos.z <= -6000.0f) {
                            swingNSwipe_EscapeStep[i]++;
                        }
                        break;
                    case 2:
                        Hu3DModelCameraSet(model, 0);
                        Hu3DModelCameraSet(shadow, 0);
                        swingNSwipe_EscapeStep[i]++;
                        break;
                }
                break;
            }
        }
    }
}

extern const SnsVec5 swingNSwipe_LinePos;
extern s16 swingNSwipe_LineStep[];
extern s16 swingNSwipe_LineTime[];
extern s16 swingNSwipe_LineRank[];
extern Vec swingNSwipe_LineStart[];

// Line the runners up in order after a miss.
void swingNSwipe_RunnersLineUp(void) {
    SnsVec5 end = swingNSwipe_LinePos;
    f32 x;
    f32 z;
    s16 i;
    s16 j;
    s16 rank;
    s16 model;

    rank = 0;
    if (swingNSwipe_LineStep[0] == 0) {
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                if (i != j) {
                    if (HmfModelData[swingNSwipe_Runner[i].model].pos.x > HmfModelData[swingNSwipe_Runner[j].model].pos.x) {
                        rank++;
                    }
                }
            }
            swingNSwipe_LineRank[i] = rank;
            rank = 0;
        }
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                if (i != j && swingNSwipe_LineRank[i] == swingNSwipe_LineRank[j]) {
                    swingNSwipe_LineRank[j]++;
                    i = 0;
                    break;
                }
            }
        }
    }
    if (swingNSwipe_RunnerState == 3) {
        for (i = 0; i < 5; i++) {
            model = (u16)swingNSwipe_Runner[i].model;
            switch (swingNSwipe_LineStep[i]) {
                case 0:
                    swingNSwipe_LineStart[i].x = HmfModelData[model].pos.x;
                    swingNSwipe_LineStart[i].z = HmfModelData[model].pos.z;
                    swingNSwipe_RunnerMotion[i] = 1;
                    swingNSwipe_LineStep[i]++;
                    break;
                case 1:
                    x = HmfModelData[model].pos.x;
                    z = HmfModelData[model].pos.z;
                    HmfModelData[model].pos.x = swingNSwipe_LineStart[i].x - sindf(swingNSwipe_LineTime[i] * 1.5f) * (swingNSwipe_LineStart[i].x - end.v[swingNSwipe_LineRank[i]].x);
                    HmfModelData[model].pos.z = swingNSwipe_LineStart[i].z - sindf(swingNSwipe_LineTime[i] * 1.5f) * (swingNSwipe_LineStart[i].z - end.v[swingNSwipe_LineRank[i]].z);
                    HmfModelData[model].rot.y = -atan2df(z - HmfModelData[model].pos.z, x - HmfModelData[model].pos.x) + 270.0f;
                    if (sindf(swingNSwipe_LineTime[i]++ * 1.5f) == 1.0f) {
                        HmfModelData[model].pos.x = end.v[swingNSwipe_LineRank[i]].x;
                        HmfModelData[model].pos.z = end.v[swingNSwipe_LineRank[i]].z;
                        swingNSwipe_LineTime[i] = 0;
                        swingNSwipe_LineStep[i]++;
                    }
                    break;
                case 2:
                    if (HmfModelData[model].rot.y >= 360.0f) {
                        HmfModelData[model].rot.y -= 360.0f;
                    }
                    if (HmfModelData[model].rot.y < 0.0f) {
                        HmfModelData[model].rot.y += 360.0f;
                    }
                    if (HmfModelData[model].rot.y >= 180.0f) {
                        HmfModelData[model].rot.y += 6.75f;
                        if (HmfModelData[model].rot.y >= 360.0f) {
                            HmfModelData[model].rot.y = 0.0f;
                            swingNSwipe_LineStep[i]++;
                        }
                    } else if (HmfModelData[model].rot.y > 0.0f) {
                        HmfModelData[model].rot.y -= 6.75f;
                        if (HmfModelData[model].rot.y <= 0.0f) {
                            HmfModelData[model].rot.y = 0.0f;
                            swingNSwipe_LineStep[i]++;
                        }
                    } else if (HmfModelData[model].rot.y == 0.0f) {
                        HmfModelData[model].pos.y = 0.0f;
                        swingNSwipe_LineStep[i]++;
                    }
                    break;
                case 3:
                    swingNSwipe_RunnerMotion[i] = 0;
                    swingNSwipe_LineStep[i]++;
                    break;
            }
        }
    }
}

// Create the five boxes and their amounts.
void swingNSwipe_BoxesCreate(omObjData *obj) {
    s16 i;

    swingNSwipe_Box[0].model = ModelRead3(0x610001, 0x2B9);
    swingNSwipe_Box[0].shadow = ModelRead3(9, 0x2B9);
    for (i = 1; i < 5; i++) {
        swingNSwipe_Box[i].model = Hu3DModelLink(swingNSwipe_Box[0].model);
        swingNSwipe_Box[i].shadow = Hu3DModelLink(swingNSwipe_Box[0].shadow);
    }
    for (i = 0; i < 5; i++) {
        Hu3DModelPosSet(swingNSwipe_Box[i].model, swingNSwipe_BoxPos[i].x, swingNSwipe_BoxPos[i].y, swingNSwipe_BoxPos[i].z);
        Hu3DModelScaleSet(swingNSwipe_Box[i].model, 1.5f, 1.5f, 1.5f);
        Hu3DMotionSpeedSet(swingNSwipe_Box[i].model, 0.0f);
        swingNSwipe_Box[i].amountModel = HmfSprData[SprModelRead(swingNSwipe_AmountSpriteFile[mgItemTbl[i]], 0xA0, 0x10)].model;
        Hu3DModelPosSet(swingNSwipe_Box[i].amountModel, HmfModelData[swingNSwipe_Box[i].model].pos.x, 1000.0f, HmfModelData[swingNSwipe_Box[i].model].pos.z);
        Hu3DModelScaleSet(swingNSwipe_Box[i].amountModel, 3.0f, 3.0f, 3.0f);
        Hu3DModelCameraSet(swingNSwipe_Box[i].amountModel, 0);
        Hu3DModelPosSet(swingNSwipe_Box[i].shadow, HmfModelData[swingNSwipe_Box[i].model].pos.x, 0.0f, HmfModelData[swingNSwipe_Box[i].model].pos.z);
        Hu3DModelScaleSet(swingNSwipe_Box[i].shadow, 1.5f, 1.0f, 1.5f);
    }
    swingNSwipe_Sparkle.model = HuParticleEmitterCreate(0xB0004, 0x2A9);
    HuParticleFlagSet(swingNSwipe_Sparkle.model, 1, 0);
    swingNSwipe_Sparkle.shadow = ModelRead3(9, 0x2B9);
    Hu3DModelScaleSet(swingNSwipe_Sparkle.shadow, 1.0f, 1.0f, 1.0f);
    Hu3DModelCameraSet(swingNSwipe_Sparkle.shadow, 0);
    swingNSwipe_BoxState = 0;
    obj->func = swingNSwipe_BoxShadowsUpdate;
}

extern s16 swingNSwipe_ShowStep;
extern s16 swingNSwipe_ShowTime;
void Hu3DMotionTimeSet(s16, f32);
void Hu3DMotionSpeedSet(s16, f32);

// Open the boxes to show the amounts, then close them.
void swingNSwipe_BoxesShow(void) {
    s16 i;

    if (swingNSwipe_BoxState == 1) {
        switch (swingNSwipe_ShowStep) {
            case 0:
                for (i = 0; i < 5; i++) {
                    Hu3DMotionSpeedSet(swingNSwipe_Box[i].model, 1.0f);
                    Hu3DModelCameraSet(swingNSwipe_Box[i].amountModel, 1);
                }
                HuAudFXPlay(0x4F1);
                swingNSwipe_ShowStep++;
                break;
            case 1:
                for (i = 0; i < 5; i++) {
                    HmfModelData[swingNSwipe_Box[i].amountModel].pos.y = 1000.0f - sindf(swingNSwipe_ShowTime * 0.75f) * 960.0f;
                    if (swingNSwipe_ShowTime >= 100) {
                        if (HmfModelData[swingNSwipe_Box[i].amountModel].scale.x > 2.0f) {
                            HmfModelData[swingNSwipe_Box[i].amountModel].scale.x = HmfModelData[swingNSwipe_Box[i].amountModel].scale.y = HmfModelData[swingNSwipe_Box[i].amountModel].scale.z -= 0.1f;
                        }
                    }
                }
                if (sindf(swingNSwipe_ShowTime++ * 0.75f) == 1.0f) {
                    swingNSwipe_ShowStep++;
                    HuAudFXPlay(0x4F0);
                }
                break;
            case 2:
                for (i = 0; i < 5; i++) {
                    Hu3DMotionSpeedSet(swingNSwipe_Box[i].model, -1.0f);
                }
                if (HmfModelData[swingNSwipe_Box[0].model].motionTime <= 0.0f) {
                    for (i = 0; i < 5; i++) {
                        Hu3DMotionSpeedSet(swingNSwipe_Box[i].model, 0.0f);
                        Hu3DMotionTimeSet(swingNSwipe_Box[i].model, 0.0f);
                        Hu3DModelCameraSet(swingNSwipe_Box[i].amountModel, 0);
                    }
                    swingNSwipe_ShowStep++;
                }
                break;
            case 3:
                swingNSwipe_ShowStep = swingNSwipe_ShowTime = 0;
                swingNSwipe_BoxState = 0;
                break;
        }
    }
}

// Keep each box with its runner.
void swingNSwipe_BoxesFollow(void) {
    s16 i;

    if (swingNSwipe_BoxState == 2) {
        for (i = 0; i < 5; i++) {
            HmfModelData[swingNSwipe_Box[i].model].pos.x = HmfModelData[swingNSwipe_Runner[i].model].pos.x + cosdf(HmfModelData[swingNSwipe_Runner[i].model].rot.y + 270.0f) * 50.0f;
            HmfModelData[swingNSwipe_Box[i].model].pos.y = HmfModelData[swingNSwipe_Runner[i].model].pos.y + 140.0f;
            HmfModelData[swingNSwipe_Box[i].model].pos.z = HmfModelData[swingNSwipe_Runner[i].model].pos.z - sindf(HmfModelData[swingNSwipe_Runner[i].model].rot.y + 270.0f) * 50.0f;
            HmfModelData[swingNSwipe_Box[i].model].rot.y = HmfModelData[swingNSwipe_Runner[i].model].rot.y;
        }
    }
}

// Drop the hit runner's box.
void swingNSwipe_BoxFall(void) {
    s16 box = swingNSwipe_HitRunner;

    if (swingNSwipe_BoxState == 3) {
        HmfModelData[swingNSwipe_Box[box].model].pos.y -= 10.0f;
        if (HmfModelData[swingNSwipe_Box[box].model].pos.y <= 0.0f) {
            HmfModelData[swingNSwipe_Box[box].model].pos.y = 0.0f;
            swingNSwipe_BoxState = 0;
        }
    }
}

const SnsVec5 swingNSwipe_LinePos = {
    {
        { -370.0f, 0.0f, 325.0f },
        { -190.0f, 0.0f, 100.0f },
        { 0.0f, 0.0f, -150.0f },
        { 190.0f, 0.0f, 100.0f },
        { 370.0f, 0.0f, 325.0f },
    },
};

extern s16 swingNSwipe_OpenStep;
extern s16 swingNSwipe_OpenTime;
extern s16 swingNSwipe_SparkleState;
void HuParticleEmitterParamSet(s16, f32, f32, f32);
void HuParticleEmitterWidthSet(s16, f32);
void HuParticleEmitterPosSet(s16, f32, f32, f32);

// Open the dropped box and show what is in it.
void swingNSwipe_BoxOpen(void) {
    s16 box;

    if (swingNSwipe_BoxState == 4) {
        box = swingNSwipe_HitRunner;
        switch (swingNSwipe_OpenStep) {
            case 0:
                Hu3DModelPosSet(swingNSwipe_Box[box].amountModel, HmfModelData[swingNSwipe_Box[box].model].pos.x, 40.0f, HmfModelData[swingNSwipe_Box[box].model].pos.z);
                Hu3DModelCameraSet(swingNSwipe_Box[box].amountModel, 1);
                Hu3DMotionSpeedSet(swingNSwipe_Box[box].model, 1.0f);
                HuAudFXPlay(0x4F7);
                swingNSwipe_OpenStep++;
                break;
            case 1:
                if (Hu3DMotionData[HmfModelData[swingNSwipe_Box[box].model].motionNo].unk02 == HmfModelData[swingNSwipe_Box[box].model].motionTime) {
                    HuAudFXPlay(0x4F3);
                    HuParticleFlagSet(swingNSwipe_Sparkle.model, 1, 1);
                    HuParticleEmitterParamSet(swingNSwipe_Sparkle.model, 5.0f, 20.0f, 10.0f);
                    HuParticleEmitterWidthSet(swingNSwipe_Sparkle.model, 100.0f);
                    HuParticleEmitterPosSet(swingNSwipe_Sparkle.model, HmfModelData[swingNSwipe_Box[box].amountModel].pos.x, HmfModelData[swingNSwipe_Box[box].amountModel].pos.y, HmfModelData[swingNSwipe_Box[box].amountModel].pos.z);
                    Hu3DModelCameraSet(swingNSwipe_Sparkle.shadow, 1);
                    Hu3DModelPosSet(swingNSwipe_Sparkle.shadow, HmfModelData[swingNSwipe_Box[box].amountModel].pos.x, 0.0f, HmfModelData[swingNSwipe_Box[box].amountModel].pos.z);
                    swingNSwipe_SparkleState = 1;
                    swingNSwipe_OpenStep++;
                }
                break;
            case 2:
                HmfModelData[swingNSwipe_Box[box].amountModel].pos.y = 40.0f - sindf(swingNSwipe_OpenTime * 3.0f) * -310.0f;
                if (swingNSwipe_OpenTime >= 10) {
                    if (HmfModelData[swingNSwipe_Box[box].amountModel].scale.x < 3.0f) {
                        HmfModelData[swingNSwipe_Box[box].amountModel].scale.x = HmfModelData[swingNSwipe_Box[box].amountModel].scale.y = HmfModelData[swingNSwipe_Box[box].amountModel].scale.z += 0.1f;
                    }
                }
                if (sindf(swingNSwipe_OpenTime++ * 3.0f) == 1.0f) {
                    swingNSwipe_OpenTime = 0;
                    swingNSwipe_OpenStep++;
                }
                break;
            case 3:
                HmfModelData[swingNSwipe_Box[box].amountModel].pos.x = HmfModelData[swingNSwipe_Box[box].model].pos.x - sindf(swingNSwipe_OpenTime * 3.0f) * HmfModelData[swingNSwipe_Box[box].model].pos.x;
                HmfModelData[swingNSwipe_Box[box].amountModel].pos.z = HmfModelData[swingNSwipe_Box[box].model].pos.z - sindf(swingNSwipe_OpenTime * 3.0f) * (HmfModelData[swingNSwipe_Box[box].model].pos.z - 400.0f);
                if (sindf(swingNSwipe_OpenTime++ * 3.0f) == 1.0f) {
                    swingNSwipe_OpenTime = 0;
                    swingNSwipe_OpenStep++;
                }
                break;
            case 4:
                HmfModelData[swingNSwipe_Box[box].amountModel].pos.y = sindf(swingNSwipe_OpenTime * 6.0f) * 10.0f + 350.0f;
                if (swingNSwipe_OpenTime++ >= 60) {
                    swingNSwipe_OpenTime = 0;
                }
                break;
        }
        HuParticleEmitterPosSet(swingNSwipe_Sparkle.model, HmfModelData[swingNSwipe_Box[box].amountModel].pos.x, HmfModelData[swingNSwipe_Box[box].amountModel].pos.y, HmfModelData[swingNSwipe_Box[box].amountModel].pos.z);
        Hu3DModelPosSet(swingNSwipe_Sparkle.shadow, HmfModelData[swingNSwipe_Box[box].amountModel].pos.x, 0.0f, HmfModelData[swingNSwipe_Box[box].amountModel].pos.z);
    }
}

// Place the box shadows.
void swingNSwipe_BoxShadowsUpdate(omObjData *obj) {
    HmfModel *model;
    f32 scale;
    f32 x;
    s16 i;

    for (i = 0; i < 5; i++) {
        x = HmfModelData[swingNSwipe_Box[i].model].pos.x;
        model = &HmfModelData[swingNSwipe_Box[i].model];
        scale = 1.5f - model->pos.y * 0.010714286f;
        Hu3DModelPosSet(swingNSwipe_Box[i].shadow, x, 0.0f, model->pos.z);
        Hu3DModelScaleSet(swingNSwipe_Box[i].shadow, scale, 1.0f, scale);
    }
}

// Create the smoke and hit effects.
void swingNSwipe_EffectsCreate(omObjData *obj) {
    s16 i;

    for (i = 0; i < 5; i++) {
        swingNSwipe_Smoke[i] = ModelRead3(0x610005, 0x2B9);
        Hu3DModelScaleSet(swingNSwipe_Smoke[i], 1.5f, 1.5f, 1.0f);
        Hu3DModelCameraSet(swingNSwipe_Smoke[i], 0);
    }
    swingNSwipe_EffectMotion[0] = swingNSwipe_MotionLoad(0x610005);
    swingNSwipe_Effect[0] = ModelRead3(0xB0006, 0x2B9);
    swingNSwipe_EffectMotion[1] = swingNSwipe_MotionLoad(0xB0006);
    Hu3DModelCameraSet(swingNSwipe_Effect[0], 0);
    swingNSwipe_Effect[1] = ModelRead3(0x610004, 0x2B9);
    swingNSwipe_EffectMotion[2] = swingNSwipe_MotionLoad(0x610004);
    Hu3DModelCameraSet(swingNSwipe_Effect[1], 0);
    obj->func = swingNSwipe_EffectsUpdate;
}

extern s16 swingNSwipe_SparkleState;
extern s16 swingNSwipe_StarState;
extern u16 swingNSwipe_HammerModel;

// Start and stop the effects.
void swingNSwipe_EffectsUpdate(omObjData *obj) {
    s16 i;
    s16 skip;
    f32 x;
    f32 y;
    f32 z;

    if (swingNSwipe_SmokeState == 1) {
        skip = -1;
        if (swingNSwipe_Result == 0) {
            skip = swingNSwipe_HitRunner;
        }
        for (i = 0; i < 5; i++) {
            if (i != skip) {
                x = HmfModelData[swingNSwipe_Runner[i].model].pos.x;
                y = HmfModelData[swingNSwipe_Runner[i].model].pos.y + 125.0f;
                z = HmfModelData[swingNSwipe_Runner[i].model].pos.z + 50.0f;
                Hu3DModelPosSet(swingNSwipe_Smoke[i], x, y, z);
                Hu3DModelCameraSet(swingNSwipe_Smoke[i], 1);
                Hu3DMotionCopy(swingNSwipe_Smoke[i], swingNSwipe_EffectMotion[0]);
                Hu3DModelCameraSet(swingNSwipe_Box[i].model, 0);
                Hu3DModelCameraSet(swingNSwipe_Box[i].amountModel, 0);
                Hu3DModelCameraSet(swingNSwipe_Box[i].shadow, 0);
            }
        }
        HuAudFXPlay(0x4F2);
        swingNSwipe_SmokeState = 2;
    }
    if (swingNSwipe_SmokeState == 2) {
        if (Hu3DMotionData[HmfModelData[(s16)swingNSwipe_Smoke[0]].motionNo].unk02 == HmfModelData[(s16)swingNSwipe_Smoke[0]].motionTime) {
            for (i = 0; i < 5; i++) {
                if (i != (s16)swingNSwipe_HitRunner) {
                    Hu3DModelCameraSet(swingNSwipe_Smoke[i], 0);
                }
            }
        }
    }
    if (swingNSwipe_SparkleState == 1) {
        i = swingNSwipe_HitRunner;
        x = HmfModelData[swingNSwipe_Box[i].model].pos.x;
        y = 10.0f;
        z = HmfModelData[swingNSwipe_Box[i].model].pos.z + 50.0f;
        Hu3DModelPosSet(swingNSwipe_Smoke[i], x, y, z);
        Hu3DModelCameraSet(swingNSwipe_Smoke[i], 1);
        Hu3DMotionCopy(swingNSwipe_Smoke[i], swingNSwipe_EffectMotion[0]);
        Hu3DModelCameraSet(swingNSwipe_Box[i].model, 0);
        Hu3DModelCameraSet(swingNSwipe_Box[i].shadow, 0);
        swingNSwipe_PlayerScript = 3;
        swingNSwipe_DustState = 1;
        swingNSwipe_SparkleState = 2;
    } else if (swingNSwipe_SparkleState == 2) {
        i = swingNSwipe_HitRunner;
        if (Hu3DMotionData[HmfModelData[(s16)swingNSwipe_Smoke[i]].motionNo].unk02 == HmfModelData[(s16)swingNSwipe_Smoke[i]].motionTime) {
            Hu3DModelCameraSet(swingNSwipe_Smoke[i], 0);
        }
    }
    if (swingNSwipe_DustState == 1) {
        Hu3DModelPosSet(swingNSwipe_Effect[0], swingNSwipe_PlayerObj->trans.x, 100.0f, swingNSwipe_PlayerObj->trans.z + 150.0f);
        Hu3DModelCameraSet(swingNSwipe_Effect[0], 1);
        Hu3DMotionCopy(swingNSwipe_Effect[0], swingNSwipe_EffectMotion[1]);
        Hu3DModelCameraSet(swingNSwipe_HammerModel, 0);
        swingNSwipe_DustState = 2;
    }
    if (swingNSwipe_DustState == 2) {
        if (Hu3DMotionData[HmfModelData[(s16)swingNSwipe_Effect[0]].motionNo].unk02 == HmfModelData[(s16)swingNSwipe_Effect[0]].motionTime) {
            Hu3DModelCameraSet(swingNSwipe_Effect[0], 0);
        }
    }
    if (swingNSwipe_StarState == 1) {
        x = swingNSwipe_PlayerObj->trans.x + cosdf(swingNSwipe_PlayerObj->rot.y - 90.0f) * 100.0f;
        Hu3DModelPosSet(swingNSwipe_Effect[1], x, 50.0f, swingNSwipe_PlayerObj->trans.z + sindf(swingNSwipe_PlayerObj->rot.y - 90.0f) * 100.0f);
        Hu3DModelCameraSet(swingNSwipe_Effect[1], 1);
        Hu3DMotionCopy(swingNSwipe_Effect[1], swingNSwipe_EffectMotion[2]);
        swingNSwipe_StarState = 2;
    }
    if (swingNSwipe_StarState == 2) {
        if (Hu3DMotionData[HmfModelData[(s16)swingNSwipe_Effect[1]].motionNo].unk02 == HmfModelData[(s16)swingNSwipe_Effect[1]].motionTime) {
            Hu3DModelCameraSet(swingNSwipe_Effect[1], 0);
        }
    }
}

// Create a sprite at a place.
s16 swingNSwipe_SpriteCreate(s32 file, u16 attr, u16 pri, s16 x, s16 y) {
    u16 slot = InitEspriteSlot(espFileLoad(file), 0, 0);

    espAttrSet(slot, attr);
    espPriSet(slot, pri);
    espPosSet(slot, x, y);
    return slot;
}

// Load a motion, -1 on failure.
s16 swingNSwipe_MotionLoad(s32 id) {
    s32 ret = MotionModelRead(id);

    if ((s16)ret < 0) {
        ret = -1;
    }
    return ret;
}

// 1 when a runner is just in front of the player.
s16 swingNSwipe_RunnerInFrontCheck(void) {
    omObjData *obj = swingNSwipe_PlayerObj;
    f32 x;
    f32 z;
    f32 runnerX;
    f32 runnerZ;
    f32 dx;
    f32 dz;
    s16 i;

    x = obj->trans.x + cosdf(obj->rot.y - 90.0f) * 50.0f;
    z = obj->trans.z - sindf(obj->rot.y - 90.0f) * 50.0f;
    for (i = 0; i < 5; i++) {
        runnerX = HmfModelData[swingNSwipe_Runner[i].model].pos.x;
        runnerZ = HmfModelData[swingNSwipe_Runner[i].model].pos.z;
        dx = x - runnerX;
        dz = z - runnerZ;
        // Both arms are the same: the target loads an unused 3 before the loop, left over from a
        // test like this one.
        if (swingNSwipe_Runner[i].model == 3) {
            if (HuSqrtf(dx * dx + dz * dz) < 100.0f) {
                return 1;
            }
        } else {
            if (HuSqrtf(dx * dx + dz * dz) < 100.0f) {
                return 1;
            }
        }
    }
    return 0;
}

// 1 when the player is just ahead of a runner.
s16 swingNSwipe_PlayerInFrontCheck(s16 index) {
    omObjData *obj = swingNSwipe_PlayerObj;
    f32 x;
    f32 z;
    f32 dx;
    f32 dz;

    x = HmfModelData[swingNSwipe_Runner[index].model].pos.x + cosdf(HmfModelData[swingNSwipe_Runner[index].model].rot.y - 90.0f) * 50.0f;
    z = HmfModelData[swingNSwipe_Runner[index].model].pos.z - sindf(HmfModelData[swingNSwipe_Runner[index].model].rot.y - 90.0f) * 50.0f;
    dx = obj->trans.x;
    dz = obj->trans.z;
    dx -= x;
    dz -= z;
    if (HuSqrtf(dx * dx + dz * dz) < 150.0f) {
        return 1;
    }
    return 0;
}

// 1 when another runner is just ahead of a runner.
s16 swingNSwipe_RunnerNearCheck(s16 index) {
    f32 x;
    f32 z;
    f32 dx;
    f32 dz;
    s16 i;

    x = HmfModelData[swingNSwipe_Runner[index].model].pos.x + cosdf(HmfModelData[swingNSwipe_Runner[index].model].rot.y - 90.0f) * 50.0f;
    z = HmfModelData[swingNSwipe_Runner[index].model].pos.z - sindf(HmfModelData[swingNSwipe_Runner[index].model].rot.y - 90.0f) * 50.0f;
    for (i = 0; i < 5; i++) {
        if (index == i) {
            continue;
        }
        dx = HmfModelData[swingNSwipe_Runner[i].model].pos.x;
        dz = HmfModelData[swingNSwipe_Runner[i].model].pos.z;
        dx -= x;
        dz -= z;
        if (HuSqrtf(dx * dx + dz * dz) < 150.0f) {
            return 1;
        }
    }
    return 0;
}
