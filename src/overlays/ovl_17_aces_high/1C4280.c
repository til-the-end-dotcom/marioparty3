#include "common.h"
#include "acesHigh.h"
double fabs(double);

extern omObjData *acesHigh_StartObj;
extern u16 acesHigh_StartStep;
extern s16 acesHigh_EngineSound;

typedef struct AcesHighPlaneView {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ u16 player;
    /* 0x04 */ char unk04[0x20];
    /* 0x24 */ u16 shotsLeft;
    /* 0x26 */ char unk26[0x12];
    /* 0x38 */ f32 pitch;
    /* 0x3C */ f32 roll;
    /* 0x40 */ char unk40[4];
    /* 0x44 */ f32 shakeRoll;
    /* 0x48 */ char unk48[4];
    /* 0x4C */ u16 throttle;
    /* 0x4E */ char unk4E[0x42];
    /* 0x90 */ u16 visibleF;
} AcesHighPlaneView;
extern u8 acesHigh_FlowWinner;
extern u16 acesHigh_FinishedF;
extern u16 acesHigh_FinishWait;
void acesHigh_CameraWinnerStart(omObjData *);
void acesHigh_WinnerJudge(void);
u16 acesHigh_WinnerScreenGrow(u16);
extern Vec acesHigh_FixedCamPos;
extern Vec acesHigh_FixedCamAt;
extern Vec acesHigh_FixedCamUp;

extern omObjData *acesHigh_FinishObj;
extern s16 acesHigh_PlanesLeft;
extern s16 acesHigh_WinnerNo;
extern s16 acesHigh_JudgedF;
void acesHigh_GameUpdate(omObjData *);

typedef struct AcesHighSprWork {
    /* 0x00 */ char unk00[0x28];
    /* 0x28 */ u16 hitMarks[2];
} AcesHighSprWork;
extern omObjData **acesHigh_PlaneObjs;

extern omObjData *acesHigh_MapObj;
extern u16 acesHigh_MapSprite;
void acesHigh_MapUpdate(omObjData *);

typedef struct AcesHighAlarm {
    char pad[0x54];
    s32 on;
} AcesHighAlarm;
typedef struct AcesHighAlarmOwner {
    char pad[0x74];
    AcesHighAlarm *alarmObj;
} AcesHighAlarmOwner;
extern omObjData **acesHigh_ShotObjs[];
void omSetObjFlagBit(omObjData *, s32);

typedef struct AcesHighCamPlane {
    char pad0[2];
    u16 player;
    char pad4[0x88];
    f32 startYaw;
} AcesHighCamPlane;

typedef struct AcesHighWeaponHead {
    u16 missileF;
    u16 player;
} AcesHighWeaponHead;

void omMakeGroup(u16, s32);
omObjData **omGetGroupMemberList(s16);
void acesHigh_WeaponCollide(omObjData *obj);
extern omObjData *acesHigh_ShotModelObj;
extern s32 acesHigh_ShotModelTbl[];
extern u16 acesHigh_BlastUsedF[];
extern s16 acesHigh_BlastModels[];

typedef struct AcesHighCamTarget {
    /* 0x00 */ char pad0[2];
    /* 0x02 */ u16 player;
    /* 0x04 */ omObjData *target;
} AcesHighCamTarget;

void acesHigh_GameStateInit(omObjData *);
typedef struct AcesHighRect {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
} AcesHighRect;
extern s16 D_800EB930_minigame;
extern s16 D_800EB932_minigame;
extern u8 acesHigh_FlowData[];
extern AcesHighRect acesHigh_Scissors[4];
extern AcesHighRect acesHigh_Viewports[4];
extern Vec acesHigh_BgColorInit;
extern omObjData *acesHigh_SkyObj;
extern omObjData *acesHigh_CameraObj;
extern Vec acesHigh_BgColor;
extern s16 acesHigh_AlarmSpr;
extern s16 acesHigh_LockMarkSpr;
void HmfLightStatSet(s32, s32, s32);
void omCameraViewAddMulti(s32);
void MgFlowInit(void *);
void acesHigh_SkyCreate(omObjData *);
void acesHigh_PlaneInit(omObjData *);
void acesHigh_WeaponsCreate(void);
void acesHigh_MapCreate(void);

typedef struct AcesHighPlane {
    /* 0x00 */ u16 status;
    /* 0x02 */ u16 player;
    /* 0x04 */ omObjData *cameraObj;
    /* 0x08 */ f32 speed;
    /* 0x0C */ s16 victoryBoostF;
    /* 0x0E */ char unk0E[2];
    /* 0x10 */ Vec dir;
    /* 0x1C */ u16 mapIcon;
    /* 0x1E */ u16 mapMissileIcon;
    /* 0x20 */ u16 shotWait;
    /* 0x22 */ char unk22[2];
    /* 0x24 */ u16 shotsLeft;
    /* 0x26 */ s16 hitsLeft;
    /* 0x28 */ u16 hitMarks[2];
    /* 0x2C */ s16 alarmSound;
    /* 0x2E */ u16 alarmSprite;
    /* 0x30 */ u16 lockSprite;
    /* 0x32 */ s16 steerDir;
    /* 0x34 */ s16 steerFlipF;
    /* 0x36 */ s16 splashF;
    /* 0x38 */ f32 pitch;
    /* 0x3C */ f32 roll;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 shakeRoll;
    /* 0x48 */ f32 climbSpeed;
    /* 0x4C */ u16 throttle;
    /* 0x4E */ u16 timer;
    /* 0x50 */ u16 blinkTimer;
    /* 0x52 */ u16 holdTime;
    /* 0x54 */ u16 missileReadyF;
    /* 0x56 */ u16 missileShownF;
    /* 0x58 */ u16 aimShownF;
    /* 0x5A */ char unk5A[2];
    /* 0x5C */ f32 slideDist;
    /* 0x60 */ f32 slideX;
    /* 0x64 */ f32 slideZ;
    /* 0x68 */ f32 slideY;
    /* 0x6C */ omObjData *missileObj;
    /* 0x70 */ s16 incoming;
    /* 0x72 */ char unk72[2];
    /* 0x74 */ omObjData *alarmObj;
    /* 0x78 */ omObjData *lockObj;
    /* 0x7C */ f32 pitchInput;
    /* 0x80 */ f32 rollInput;
    /* 0x84 */ f32 rollRate;
    /* 0x88 */ u16 introStep;
    /* 0x8A */ char unk8A[2];
    /* 0x8C */ f32 startYaw;
    /* 0x90 */ u16 visibleF;
    /* 0x92 */ u16 cpuState;
    /* 0x94 */ u16 cpuPrevState;
    /* 0x96 */ char unk96[2];
    /* 0x98 */ omObjData *target;
    /* 0x9C */ Vec goal;
    /* 0xA8 */ f32 turnBackAngle;
    /* 0xAC */ u16 aimTime;
    /* 0xAE */ u16 aimingF;
    /* 0xB0 */ u16 planTimer;
    /* 0xB2 */ char unkB2[0xE];
} AcesHighPlane; // sizeof 0xC0

s32 acesHigh_CpuSteer(omObjData *, Vec *, f32, f32, s8 *, s8 *);
void acesHigh_CpuPlan(omObjData *);
s16 acesHigh_TargetsFind(omObjData *, f32, omObjData **, omObjData **, f32 *);
f32 acesHigh_MissileDistGet(omObjData *);
void acesHigh_CpuEvade(omObjData *);
void acesHigh_CameraFixedCreate(omObjData *);
void acesHigh_PlaneVictoryFly(omObjData *);
void acesHigh_CameraFixedLook(omObjData *);
void acesHigh_SkyUpdate(omObjData *);
void acesHigh_PlaneDraw(omObjData *);
void acesHigh_PropellerDraw(omObjData *);
void acesHigh_MissileSlideIn(omObjData *);
void acesHigh_PlaneUpdate(omObjData *);
void acesHigh_CameraTopView(omObjData *);
void acesHigh_CameraWinnerHold(omObjData *);
void HuMtxRotXYZF(f32 *, f32, f32, f32);

extern u16 acesHigh_PlaneBits[];

void HuTexSizeGet(char *, u16 *);
extern u16 acesHigh_WindTexSize[2];
extern f32 acesHigh_WindScroll[2];
extern s16 acesHigh_SplitLineH;
extern s16 acesHigh_SplitLineV;

typedef struct AcesHighShot {
    /* 0x00 */ u16 missileF;
    /* 0x02 */ u16 state;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 range;
    /* 0x0C */ f32 radius;
    /* 0x10 */ Vec dir;
    /* 0x1C */ omObjData *owner;
    /* 0x20 */ s16 slot;
    /* 0x22 */ u16 blastModel;
    /* 0x24 */ u16 timer;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ char unk28[0x10];
} AcesHighShot;

void Hu3DCam3DToViewport(s16, Vec *, f32 *);
void espScaleSet(u16, f32, f32);
void espDispOn(u16);
s16 HuAudFXPlayPlayerChecked(s16, s16);

void MgFlowStateSet(s32);
void acesHigh_CameraFollow(omObjData *);
void acesHigh_CameraZoomIn(omObjData *);

void acesHigh_ShotUpdate(omObjData *);

void espZRotSet(u16, f32);
void espTPLvlSet(u16, s16);

typedef struct AcesHighPoint {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} AcesHighPoint;
extern AcesHighPoint acesHigh_SplitPos;
extern AcesHighPoint acesHigh_SplitGoalTbl[];

// Entry point: four way split screen, lights, the sky, the planes and the weapons.
void acesHigh_OvlEntry(void) {
    omObjData *obj;
    s32 i;

    omInitObjMan(80, 0);
    omSysObjInit();
    omCameraInitMulti(4);
    omCameraViewAddMulti(4);
    for (i = 0; i < 4; i++) {
        CZoomM[i] = 1500.0f;
        CRotM[i].x = -5.0f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
        CenterM[i].x = 0.0f;
        CenterM[i].y = 0.0f;
        CenterM[i].z = 0.0f;
        Hu3DCamSetPerspective(i, 90.0f, 80.0f, 14000.0f);
        ScissorSet(i, acesHigh_Scissors[i].x0, acesHigh_Scissors[i].y0, acesHigh_Scissors[i].x1, acesHigh_Scissors[i].y1);
        ViewportSet(i, acesHigh_Viewports[i].x0, acesHigh_Viewports[i].y0, 511.0f, acesHigh_Viewports[i].x1, acesHigh_Viewports[i].y1, 511.0f);
    }
    {
        omObjData *cam = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);

        acesHigh_CameraObj = cam;
        cam->work[0] = 4;
        omSetStatBit(cam, 0xA0);
    }
    acesHigh_BgColor.x = acesHigh_BgColorInit.x;
    acesHigh_BgColor.y = acesHigh_BgColorInit.y;
    acesHigh_BgColor.z = acesHigh_BgColorInit.z;
    Hu3DBGColorSet((u8)acesHigh_BgColor.x, (u8)acesHigh_BgColor.y, (u8)acesHigh_BgColor.z);
    HmfLightMaxSet(3);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, 3.0f, 89.0f, 80.0f);
    HmfLightStatSet(1, 1, 1);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(3, -115.0f, 6.0f, -33.0f);
    HmfLightStatSet(2, 1, 1);
    omAddObj(0, 0, 0, -1, acesHigh_GameStateInit);
    obj = acesHigh_SkyObj = omAddObj(10, 4, 0, -1, acesHigh_SkyCreate);
    omSetStatBit(obj, 0xA0);
    omSetStatBit(acesHigh_SkyObj, 0x100);
    MgFlowInit(acesHigh_FlowData);
    D_800EB930_minigame = 50;
    D_800EB932_minigame = 10;
    omMakeGroup(0, 4);
    acesHigh_PlaneObjs = omGetGroupMemberList(0);
    for (i = 0; i < 4; i++) {
        omAddObj(20, 7, 0, 0, acesHigh_PlaneInit)->work[0] = i;
    }
    acesHigh_MapCreate();
    acesHigh_WeaponsCreate();
    acesHigh_AlarmSpr = espFileLoad(0x380027);
    acesHigh_LockMarkSpr = espFileLoad(0x380028);
}

// Reset the start, finish and winner variables.
void acesHigh_GameStateInit(omObjData *obj) {
    acesHigh_FinishObj = 0;
    acesHigh_StartObj = 0;
    acesHigh_PlanesLeft = 4;
    acesHigh_WinnerNo = -1;
    acesHigh_JudgedF = 0;
    obj->func = acesHigh_GameUpdate;
}

extern u16 acesHigh_ExitF;
extern s16 acesHigh_FinishStep;
extern s16 acesHigh_PlanesLeft;
extern s16 acesHigh_EngineSound;
u8 MgFlowUpdate(void);
void MgFlowStateSet(s32);
void acesHigh_StartUpdate(omObjData *);
void acesHigh_FinishUpdate(omObjData *);
void acesHigh_OvlExit(void);

// Start the intro, end when one plane is left, then run the finish and leave.
void acesHigh_GameUpdate(omObjData *obj) {
    if (acesHigh_ExitF == 0) {
        switch (MgFlowUpdate()) {
            case 0:
                if (acesHigh_StartObj == NULL) {
                    acesHigh_StartStep = 0;
                    acesHigh_StartObj = omAddObj(4, 0, 0, -1, acesHigh_StartUpdate);
                }
                break;
            case 1:
                break;
            case 2:
                if (acesHigh_PlanesLeft < 2) {
                    MgFlowStateSet(3);
                }
                break;
            case 3:
                if (acesHigh_FinishObj == NULL) {
                    acesHigh_FinishStep = 0;
                    acesHigh_FinishObj = omAddObj(4, 0, 0, -1, acesHigh_FinishUpdate);
                }
                break;
            case 4:
                break;
            case 5:
                WipeCreateOut(0, 20);
                HuAudFXStop(acesHigh_EngineSound);
                HuAudSeqFadeOut(30);
                HuAudFXFadeOutAll(30);
                acesHigh_ExitF = 1;
                break;
        }
    } else if (WipeStatGet() == 0) {
        acesHigh_OvlExit();
    }
}

// Load the sea of clouds, the sky and the wind, and the split screen lines.
void acesHigh_SkyCreate(omObjData *obj) {
    u16 sprite;

    obj->model[0] = ModelRead3(0x38000A, 0x6D9);
    Hu3DModelPosSet(obj->model[0], 0.0f, -1000.0f, 0.0f);
    obj->model[1] = ModelRead3(0x380025, 0x699);
    Hu3DModelPosSet(obj->model[1], 0.0f, 900.0f, -8000.0f);
    obj->model[2] = ModelRead3(0x380026, 0x699);
    Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, 8000.0f);
    Hu3DModelRotSet(obj->model[2], 0.0f, 180.0f, 0.0f);
    obj->model[3] = ModelRead3(0x38000B, 0x6C9);
    Hu3DModelPosSet(obj->model[3], 0.0f, -1000.0f, 0.0f);
    HmfModelData[obj->model[3]].hmf->unk84->unk0[2] = 0;
    Hu3DModelRemakeStatic(obj->model[3]);
    Hu3DModelDynamicFree(obj->model[3]);
    acesHigh_SplitLineH = sprite = InitEspriteSlot(espFileLoad(0x38001E), 0, 0);
    espPosSet(sprite, 160, 120);
    espPriSet(sprite, 0x8096);
    acesHigh_SplitLineV = sprite = InitEspriteSlot(espFileLoad(0x38001F), 0, 0);
    espPosSet(sprite, 160, 120);
    espPriSet(sprite, 0x8096);
    acesHigh_WindScroll[0] = acesHigh_WindScroll[1] = 0.0f;
    HuTexSizeGet("m223_03kaze_IA88", acesHigh_WindTexSize);
    Hu3DModelVtxBufferCopy(obj->model[3]);
    obj->func = acesHigh_SkyUpdate;
}

extern u8 D_800D6A90_main;
extern f32 acesHigh_WindTimer[];
extern f32 acesHigh_WindYaw;
void Hu3DModelObjTexScrollSet(s16, f32, f32, s32, s32, char *, s32);

// Scroll the wind texture.
void acesHigh_SkyUpdate(omObjData *obj) {
    if (omPauseChk() + D_800D6A90_main == 0) {
        acesHigh_WindTimer[0] += 2.0f;
        acesHigh_WindYaw -= 0.0f;
        if (acesHigh_WindYaw < 0.0f) {
            acesHigh_WindYaw += 360.0f;
        }
    }
    Hu3DModelObjTexScrollSet(obj->model[3], acesHigh_WindScroll[0], acesHigh_WindScroll[1], acesHigh_WindTexSize[0],
                       acesHigh_WindTexSize[1], "m223_4-cyl11", 0);
    Hu3DModelRotSet(obj->model[3], 0.0f, acesHigh_WindYaw, 0.0f);
}

typedef struct AcesHighSpritePos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} AcesHighSpritePos;

extern s32 acesHigh_PlaneModelTbl[];
extern s32 acesHigh_MapIconTbl[];
extern AcesHighSpritePos acesHigh_HitMarkPos[][2];
extern AcesHighSpritePos acesHigh_LockMarkPos[];
extern f32 acesHigh_StartAngles[];
void acesHigh_PlaneIntro(omObjData *);
void acesHigh_CameraIntro(omObjData *);
void acesHigh_AlarmUpdate(omObjData *);
void acesHigh_LockMarkUpdate(omObjData *);

// Create one player's plane, its icons and its camera.
void acesHigh_PlaneInit(omObjData *obj) {
    AcesHighPlane *work;
    u16 player = obj->work[0];
    s8 chr;
    s16 file;
    s16 sprite;
    s16 i;

    work = obj->data = HuMemAllocTag(sizeof(AcesHighPlane), 0x7918);
    work->player = player;
    chr = GwPlayer[player].chr;
    obj->model[0] = ModelRead3(acesHigh_PlaneModelTbl[chr], 0x6B9);
    if (player == 0) {
        obj->model[1] = ModelRead3(0x380008, 0x6D9);
        obj->model[2] = ModelRead3(0x380009, 0x6D9);
        obj->model[3] = ModelRead3(0x380021, 0x6D9);
        obj->model[4] = ModelRead3(0x380022, 0x6D9);
        obj->model[5] = ModelRead3(0x380023, 0x6D9);
        obj->model[6] = ModelRead3(0x380024, 0x6D9);
    } else {
        obj->model[1] = Hu3DModelLink(acesHigh_PlaneObjs[0]->model[1]);
        obj->model[2] = Hu3DModelLink(acesHigh_PlaneObjs[0]->model[2]);
        obj->model[3] = Hu3DModelLink(acesHigh_PlaneObjs[0]->model[3]);
        obj->model[4] = Hu3DModelLink(acesHigh_PlaneObjs[0]->model[4]);
        obj->model[5] = Hu3DModelLink(acesHigh_PlaneObjs[0]->model[5]);
        obj->model[6] = Hu3DModelLink(acesHigh_PlaneObjs[0]->model[6]);
    }
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelObjAllAttrChange(obj->model[3], 0x70000000, 0x70000000);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DMotionAttrChange(obj->model[4], 3, 2);
    Hu3DMotionAttrChange(obj->model[5], 3, 2);
    Hu3DMotionAttrChange(obj->model[6], 3, 2);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    Hu3DModelAttrChange(obj->model[6], 4, 4);
    omSetTra(obj, sindf(acesHigh_StartAngles[player]) * 1150.0f, -250.0f, cosdf(acesHigh_StartAngles[player]) * 1150.0f);
    omSetRot(obj, 0.0f, atan2df(-obj->trans.x, -obj->trans.z), 0.0f);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    file = espFileLoad(acesHigh_MapIconTbl[chr]);
    work->mapIcon = InitEspriteSlot(file, 0, 0);
    work->mapMissileIcon = InitEspriteSlot(file, 0, 0);
    espDispOff(work->mapMissileIcon);
    file = espFileLoad(0x38001D);
    for (i = 0; i < 2; i++) {
        work->hitMarks[i] = InitEspriteSlot(file, 0, 0);
        espPosSet(work->hitMarks[i], acesHigh_HitMarkPos[player][i].x, acesHigh_HitMarkPos[player][i].y);
    }
    work->alarmSprite = sprite = InitEspriteSlot(acesHigh_AlarmSpr, 0, 0);
    espPriSet(sprite, 0x80C8);
    espDispOff(sprite);
    sprite = InitEspriteSlot(acesHigh_LockMarkSpr, 0, 0);
    work->lockSprite = sprite;
    espPriSet(sprite, 0x80C8);
    espPosSet(sprite, acesHigh_LockMarkPos[player].x, acesHigh_LockMarkPos[player].y);
    espDispOff(sprite);
    work->victoryBoostF = 0;
    work->roll = 0.0f;
    work->pitch = 0.0f;
    work->unk40 = 0.0f;
    work->steerDir = 0;
    work->steerFlipF = 0;
    work->shotWait = 0;
    work->shotsLeft = 4;
    work->status = PLANE_FLYING;
    work->hitsLeft = 2;
    work->alarmSound = -1;
    work->splashF = 0;
    work->holdTime = 0;
    work->missileReadyF = 1;
    work->missileShownF = 1;
    work->aimShownF = 0;
    work->throttle = 1;
    work->missileObj = NULL;
    work->slideDist = 0.0f;
    work->slideX = 0.0f;
    work->slideY = 0.0f;
    work->slideZ = 0.0f;
    work->speed = 27.777777f;
    work->dir.x = sindf(obj->rot.y);
    work->dir.y = 0.0f;
    work->dir.z = cosdf(obj->rot.y);
    work->introStep = 0;
    work->shakeRoll = 0.0f;
    work->visibleF = 1;
    work->startYaw = obj->rot.y;
    work->cpuPrevState = PILOT_PLAN;
    work->cpuState = PILOT_PLAN;
    work->aimingF = 0;
    work->incoming = 0;
    work->alarmObj = omAddObj(60, 0, 0, -1, acesHigh_AlarmUpdate);
    work->alarmObj->work[2] = 0;
    work->alarmObj->work[3] = (u32)obj;
    work->lockObj = omAddObj(60, 0, 0, -1, acesHigh_LockMarkUpdate);
    work->lockObj->work[0] = (u32)obj;
    work->lockObj->work[1] = 0;
    work->lockObj->scale.x = 0.0f;
    obj->work[0] = 30;
    work->cameraObj = omAddObj(50, 0, 0, -1, acesHigh_CameraIntro);
    work->cameraObj->work[0] = 1;
    work->cameraObj->work[1] = (u32)obj;
    obj->func = acesHigh_PlaneIntro;
}

// Set the angles of the plane and its missile.
void acesHigh_PlaneDraw(omObjData *obj) {
    AcesHighPlane *work = obj->data;

    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, work->pitch, 0.0f, work->roll + work->shakeRoll);
    omSetRot(obj, 0.0f, obj->rot.y, 0.0f);
    if (work->visibleF == 0) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
    } else {
        Hu3DModelAttrChange(obj->model[0], 4, 0);
    }
    if (work->missileShownF == 1) {
        Hu3DModelPosSet(obj->model[1], obj->trans.x + work->slideX, obj->trans.y + work->slideY, obj->trans.z + work->slideZ);
        HuMtxRotXYZF(HmfModelData[obj->model[1]].mtx, work->pitch, 0.0f, work->roll + work->shakeRoll);
        Hu3DModelRotSet(obj->model[1], 0.0f, obj->rot.y, 0.0f);
        Hu3DModelPosSet(obj->model[2], obj->trans.x + work->slideX, obj->trans.y + work->slideY, obj->trans.z + work->slideZ);
        HuMtxRotXYZF(HmfModelData[obj->model[2]].mtx, work->pitch, 0.0f, work->roll + work->shakeRoll);
        Hu3DModelRotSet(obj->model[2], 0.0f, obj->rot.y, 0.0f);
        if (work->aimShownF == 0) {
            Hu3DModelAttrChange(obj->model[2], 4, 4);
            Hu3DModelAttrChange(obj->model[1], 4, 0);
        } else {
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            Hu3DModelAttrChange(obj->model[2], 4, 0);
        }
        if (work->visibleF == 0) {
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            Hu3DModelAttrChange(obj->model[2], 4, 4);
        }
    }
}

// Show the propeller model for the current speed.
void acesHigh_PropellerDraw(omObjData *obj) {
    AcesHighPlaneView *data = obj->data;
    s16 model;

    switch (data->throttle) {
        case 0:
            model = obj->model[4];
            Hu3DModelAttrChange(obj->model[5], 4, 4);
            Hu3DModelAttrChange(obj->model[6], 4, 4);
            break;
        case 1:
            model = obj->model[5];
            Hu3DModelAttrChange(obj->model[4], 4, 4);
            Hu3DModelAttrChange(obj->model[6], 4, 4);
            break;
        case 2:
            model = obj->model[6];
            Hu3DModelAttrChange(obj->model[4], 4, 4);
            Hu3DModelAttrChange(obj->model[5], 4, 4);
            break;
        case 3:
            model = -1;
            Hu3DModelAttrChange(obj->model[4], 4, 4);
            Hu3DModelAttrChange(obj->model[5], 4, 4);
            Hu3DModelAttrChange(obj->model[6], 4, 4);
            break;
    }
    if (model >= 0) {
        Hu3DModelAttrChange(model, 4, 0);
        Hu3DModelPosSet(model, obj->trans.x, obj->trans.y, obj->trans.z);
        HuMtxRotXYZF(HmfModelData[model].mtx, data->pitch, 0.0f, data->roll + data->shakeRoll);
        Hu3DModelRotSet(model, 0.0f, obj->rot.y, 0.0f);
    }
    if (data->visibleF == 0) {
        Hu3DModelAttrChange(obj->model[4], 4, 4);
        Hu3DModelAttrChange(obj->model[5], 4, 4);
        Hu3DModelAttrChange(obj->model[6], 4, 4);
    }
}

// Unused test controls that turn a plane in place.
void acesHigh_PlaneDebugMove(omObjData *obj) {
    AcesHighPlane *work = obj->data;

    if (D_800CDA7C_main[0] & 0x200) {
        obj->rot.y -= 2.0f;
    }
    if (D_800CDA7C_main[0] & 0x100) {
        obj->rot.y += 2.0f;
    }
    if (obj->rot.y < 0.0f) {
        obj->rot.y += 360.0f;
    }
    if (obj->rot.y >= 360.0f) {
        obj->rot.y -= 360.0f;
    }
    if (D_800CDA7C_main[0] & 0x800) {
        work->pitch += 2.0f;
    }
    if (D_800CDA7C_main[0] & 0x400) {
        work->pitch -= 2.0f;
    }
    if (D_800CDA7C_main[0] & 2) {
        work->roll -= 2.0f;
    }
    if (D_800CDA7C_main[0] & 1) {
        work->roll += 2.0f;
    }
    acesHigh_PlaneDraw(obj);
    acesHigh_PropellerDraw(obj);
}

// Opening flip before the player takes control.
void acesHigh_PlaneIntro(omObjData *obj) {
    AcesHighPlane *work = obj->data;

    if (obj->work[0] != 0) {
        obj->work[0]--;
    } else {
        switch (work->introStep) {
            case 0:
                work->pitch -= 4.0f;
                if (work->pitch <= -90.0f) {
                    work->pitch += 180.0f;
                    work->roll += 180.0f;
                    obj->rot.y += 180.0f;
                    work->introStep = 1;
                }
                break;
            case 1:
                work->pitch -= 4.0f;
                if (work->pitch <= 0.0f) {
                    work->introStep = 2;
                }
                break;
            case 2:
                work->pitch += 4.0f;
                work->roll -= 8.0f;
                if (work->pitch >= 90.0f) {
                    work->pitch = 90.0f;
                    work->roll = 0.0f;
                    work->introStep = 3;
                }
                break;
            case 3:
                work->pitch -= 4.0f;
                if (work->pitch <= 0.0f) {
                    work->pitch = 0.0f;
                    obj->work[1] = 30;
                    work->cameraObj->func = acesHigh_CameraZoomIn;
                    work->cameraObj->work[2] = 0;
                    work->cameraObj->scale.x = CRotM[work->player].x;
                    work->introStep = 4;
                    if (work->player == 3) {
                        MgFlowStateSet(1);
                    }
                }
                break;
            case 4:
                if (--obj->work[1] == 0) {
                    work->cameraObj->func = acesHigh_CameraFollow;
                    obj->func = acesHigh_PlaneUpdate;
                }
                break;
        }
    }
    work->dir.y = -sindf(work->pitch) * cosdf(work->roll);
    work->dir.x = sindf(obj->rot.y) * (1.0 - fabs(work->dir.y));
    work->dir.z = cosdf(obj->rot.y) * (1.0 - fabs(work->dir.y));
    obj->trans.x += work->dir.x * work->speed;
    obj->trans.y += work->dir.y * work->speed;
    obj->trans.z += work->dir.z * work->speed;
    acesHigh_PlaneDraw(obj);
    acesHigh_PropellerDraw(obj);
}

void acesHigh_PlaneBump(omObjData *);
void acesHigh_CpuControl(omObjData *, s8 *, s8 *, u16 *, u16 *);

// The winner flies with the CPU stick after the finish.
void acesHigh_PlaneVictoryFly(omObjData *obj) {
    s8 stickX;
    s8 stickY;
    u16 press;
    u16 hold;
    AcesHighPlane *work = obj->data;
    f32 value;

    acesHigh_CpuControl(obj, &stickX, &stickY, &press, &hold);
    hold = 0;
    press = 0;
    if (stickX > 70) {
        stickX = 70;
    }
    if (stickX < -70) {
        stickX = -70;
    }
    if (stickY > 70) {
        stickY = 70;
    }
    if (stickY < -70) {
        stickY = -70;
    }
    value = stickY / 70.0f * 30.0f;
    if (value < work->pitch) {
        if (value - work->pitch < -10.0f) {
            work->pitch -= 10.0f;
            work->pitchInput = -10.0f;
        } else {
            work->pitch = value;
            work->pitchInput = value;
        }
    } else {
        if (value - work->pitch > 10.0f) {
            work->pitch += 10.0f;
            work->pitchInput = 10.0f;
        } else {
            work->pitch = value;
            work->pitchInput = value;
        }
    }
    value = stickX / 70.0f * 60.0f;
    if (value < work->roll) {
        if (value - work->roll < -10.0f) {
            work->roll -= 10.0f;
            work->rollInput = -10.0f;
        } else {
            work->roll = value;
            work->rollInput = value;
        }
    } else {
        if (value - work->roll > 10.0f) {
            work->roll += 10.0f;
            work->rollInput = 10.0f;
        } else {
            work->roll = value;
            work->rollInput = value;
        }
    }
    work->rollRate = work->rollInput / 30.0f;
    if (hold & 0x4000) {
        value = 16.666666f;
        work->throttle = 0;
    } else if (hold & 0x8000) {
        value = 41.666664f;
        work->throttle = 2;
    } else {
        value = 27.777777f;
        work->throttle = 1;
    }
    if (work->victoryBoostF == 1) {
        value *= 2.0f;
    }
    if (work->speed > value) {
        work->speed -= 2.0f;
        if (work->speed < value) {
            work->speed = value;
        }
    } else if (work->speed < value) {
        work->speed += 2.0f;
        if (work->speed > value) {
            work->speed = value;
        }
    }
    if (stickX == 0) {
        work->steerDir = 0;
    } else if (stickX < 0) {
        work->steerDir = 1;
    } else {
        work->steerDir = 2;
    }
    obj->rot.y -= work->roll / 30.0f;
    if (obj->rot.y >= 360.0f) {
        obj->rot.y -= 360.0f;
    }
    if (obj->rot.y < 0.0f) {
        obj->rot.y += 360.0f;
    }
    work->dir.y = -sindf(work->pitch);
    work->dir.x = sindf(obj->rot.y) * (1.0 - fabs(work->dir.y));
    work->dir.z = cosdf(obj->rot.y) * (1.0 - fabs(work->dir.y));
    obj->trans.x += work->dir.x * work->speed;
    obj->trans.y += work->dir.y * work->speed;
    obj->trans.z += work->dir.z * work->speed;
    acesHigh_PlaneBump(obj);
    acesHigh_PlaneDraw(obj);
    acesHigh_PropellerDraw(obj);
}

void acesHigh_PlaneTurnBack(omObjData *);
void acesHigh_PlaneFall(omObjData *);
void acesHigh_PlaneBump(omObjData *);
void acesHigh_CpuControl(omObjData *, s8 *, s8 *, u16 *, u16 *);
void acesHigh_CameraPosGet(omObjData *);
void acesHigh_ShotFire(omObjData *);
void acesHigh_MissileFire(omObjData *);

// Per frame: steer, change speed, fire, take hits and turn back at the edge.
void acesHigh_PlaneUpdate(omObjData *obj) {
    f32 shake[4] = { 10.0f, 0.0f, -10.0f, 0.0f };
    s8 stickX;
    s8 stickY;
    u16 press;
    u16 hold;
    AcesHighPlane *work = obj->data;
    s32 flags = obj->unk10;
    s32 mode;
    s8 pad;
    s32 com;
    f32 value;

    obj->unk10 = 0;
    if (flags & 1) {
        HuAudFXPlayPlayer(0x3AF, work->player);
        work->hitsLeft--;
        espDispOff(work->hitMarks[work->hitsLeft]);
        if (work->hitsLeft == 0) {
            work->status = PLANE_SHOT_DOWN;
            work->timer = 45;
            work->throttle = 3;
            work->aimShownF = 0;
            acesHigh_CameraPosGet(obj);
            Hu3DModelAttrChange(obj->model[3], 4, 0);
            Hu3DMotionAttrChange(obj->model[3], 3, 2);
            Hu3DMotionTimeSet(obj->model[3], 0.0f);
            Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
            acesHigh_PlanesLeft--;
            work->target = NULL;
            HuAudFXPlay(0x3B0);
            obj->func = acesHigh_PlaneFall;
            omVibrate(work->player, 30, 0, 30);
            CharFXPlayPlayer(0x286, work->player);
            return;
        }
        work->status = PLANE_HIT;
        work->blinkTimer = 30;
        omVibrate(work->player, 20, 0, 20);
        CharFXPlayPlayer(0x2AB, work->player);
    }
    if (flags & 2) {
        work->missileShownF = 1;
        work->slideDist = 50.0f;
        Hu3DModelAttrChange(obj->model[1], 4, 0);
    }
    if (flags & 4) {
        work->alarmObj->work[0] = 45;
        work->alarmObj->work[1] = 6;
        work->alarmObj->work[2] = 1;
    }
    acesHigh_MissileSlideIn(obj);
    mode = MgFlowStateGet() & 0xFF;
    if (mode == 2 || mode == 3 || (MgFlowStateGet() & 0xFF) == 4) {
        com = GwPlayer[work->player].stat & 1;
        com |= (s16)mode == 3;
        if (com || (s16)mode == 4) {
            acesHigh_CpuControl(obj, &stickX, &stickY, &press, &hold);
            if (mode == 3 || mode == 4) {
                hold = 0;
                press = 0;
            }
        } else {
            pad = GwPlayer[work->player].pad;
            stickX = D_800CBB6E_main[pad];
            stickY = D_800D20A1_main[pad];
            press = D_800D5558_main[pad];
            hold = D_800CDA7C_main[pad];
        }
    } else {
        hold = 0;
        press = 0;
        stickY = 0;
        stickX = 0;
    }
    if (stickX > 70) {
        stickX = 70;
    }
    if (stickX < -70) {
        stickX = -70;
    }
    if (stickY > 70) {
        stickY = 70;
    }
    if (stickY < -70) {
        stickY = -70;
    }
    value = stickY / 70.0f * 30.0f;
    if (value < work->pitch) {
        if (value - work->pitch < -10.0f) {
            work->pitch -= 10.0f;
            work->pitchInput = -10.0f;
        } else {
            work->pitch = value;
            work->pitchInput = value;
        }
    } else {
        if (value - work->pitch > 10.0f) {
            work->pitch += 10.0f;
            work->pitchInput = 10.0f;
        } else {
            work->pitch = value;
            work->pitchInput = value;
        }
    }
    value = stickX / 70.0f * 60.0f;
    if (value < work->roll) {
        if (value - work->roll < -10.0f) {
            work->roll -= 10.0f;
            work->rollInput = -10.0f;
        } else {
            work->roll = value;
            work->rollInput = value;
        }
    } else {
        if (value - work->roll > 10.0f) {
            work->roll += 10.0f;
            work->rollInput = 10.0f;
        } else {
            work->roll = value;
            work->rollInput = value;
        }
    }
    work->rollRate = work->rollInput / 30.0f;
    if (hold & 0x4000) {
        value = 16.666666f;
        work->throttle = 0;
    } else if (hold & 0x8000) {
        value = 41.666664f;
        work->throttle = 2;
    } else {
        value = 27.777777f;
        work->throttle = 1;
    }
    if (work->speed > value) {
        work->speed -= 2.0f;
        if (work->speed < value) {
            work->speed = value;
        }
    } else if (work->speed < value) {
        work->speed += 2.0f;
        if (work->speed > value) {
            work->speed = value;
        }
    }
    if (stickX == 0) {
        work->steerDir = 0;
    } else if (stickX < 0) {
        work->steerDir = 1;
    } else {
        work->steerDir = 2;
    }
    obj->rot.y -= work->roll / 30.0f;
    if (obj->rot.y >= 360.0f) {
        obj->rot.y -= 360.0f;
    }
    if (obj->rot.y < 0.0f) {
        obj->rot.y += 360.0f;
    }
    work->dir.y = -sindf(work->pitch);
    work->dir.x = sindf(obj->rot.y) * (1.0 - fabs(work->dir.y));
    work->dir.z = cosdf(obj->rot.y) * (1.0 - fabs(work->dir.y));
    obj->trans.x += work->dir.x * work->speed;
    obj->trans.y += work->dir.y * work->speed;
    obj->trans.z += work->dir.z * work->speed;
    if (obj->trans.y < -500.0f) {
        obj->trans.y = -500.0f;
    }
    if (obj->trans.y > 500.0f) {
        obj->trans.y = 500.0f;
    }
    work->shakeRoll = 0.0f;
    if (work->status == PLANE_HIT) {
        if (work->blinkTimer == 0) {
            work->visibleF = 1;
            work->status = PLANE_FLYING;
        } else {
            work->blinkTimer--;
            if (work->blinkTimer & 1) {
                work->visibleF = 0;
            } else {
                work->visibleF = 1;
            }
            work->shakeRoll = shake[work->blinkTimer & 3];
        }
    }
    acesHigh_PlaneBump(obj);
    acesHigh_PlaneDraw(obj);
    acesHigh_PropellerDraw(obj);
    if (hold & 0x2000) {
        if (work->missileReadyF == 1) {
            work->holdTime++;
            if (work->holdTime >= 30) {
                work->aimShownF ^= 1;
            }
        }
    } else {
        if (work->holdTime >= 30 && work->missileReadyF == 1) {
            acesHigh_MissileFire(obj);
            HuAudFXPlayPlayer(0x3B2, work->player);
        }
        work->holdTime = 0;
        work->aimShownF = 0;
    }
    if (work->shotWait == 0) {
        if ((press & 0x2000) && work->shotsLeft != 0) {
            acesHigh_ShotFire(obj);
            HuAudFXPlayPlayer(0x3AD, work->player);
        }
    } else {
        work->shotWait--;
    }
    if (HuSqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z) >= 3950.0f) {
        work->status = PLANE_OUT_OF_BOUNDS;
        work->climbSpeed = (500.0f - obj->trans.y) / 45.0f;
        work->timer = 45;
        work->holdTime = 0;
        work->cpuState = PILOT_PLAN;
        obj->func = acesHigh_PlaneTurnBack;
    }
}

// Spin around and come back after flying out of bounds.
void acesHigh_PlaneTurnBack(omObjData *obj) {
    s32 flags = obj->unk10;
    AcesHighPlane *work;
    f32 angle;

    obj->unk10 = 0;
    work = obj->data;
    if (flags & 2) {
        work->missileShownF = 1;
        work->slideDist = 50.0f;
        Hu3DModelAttrChange(obj->model[1], 4, 0);
    }
    if (flags & 4) {
        work->alarmObj->work[0] = 45;
        work->alarmObj->work[1] = 6;
        work->alarmObj->work[2] = 1;
    }
    angle = atan2df(-obj->trans.x, -obj->trans.z);
    work->aimShownF = 0;
    switch (work->status) {
        case PLANE_OUT_OF_BOUNDS:
            work->pitch -= 15.0f;
            if (work->pitch < -90.0f) {
                work->pitch = -90.0f;
            }
            obj->rot.y += 20.0f;
            if (obj->rot.y >= 360.0f) {
                obj->rot.y -= 360.0f;
            }
            obj->trans.y += work->climbSpeed;
            if (--work->timer == 0) {
                obj->trans.y = 500.0f;
                obj->rot.y = angle;
                work->roll = 0.0f;
                work->status = PLANE_RETURNING;
                work->visibleF = 1;
            } else if (work->timer & 1) {
                work->visibleF = 0;
            } else {
                work->visibleF = 1;
            }
            break;
        case PLANE_RETURNING:
            work->pitch += 15.0f;
            if (work->pitch >= 0.0f) {
                work->pitch = 0.0f;
                work->status = PLANE_FLYING;
                obj->func = acesHigh_PlaneUpdate;
            }
            work->visibleF = 1;
            break;
    }
    acesHigh_MissileSlideIn(obj);
    acesHigh_PlaneDraw(obj);
    acesHigh_PropellerDraw(obj);
}

// A shot down plane dives into the clouds.
void acesHigh_PlaneFall(omObjData *obj) {
    AcesHighPlane *work = obj->data;
    s16 model;

    switch (work->status) {
        case PLANE_SHOT_DOWN:
            work->pitch += 10.0f;
            if (work->pitch >= 90.0f) {
                work->pitch = 90.0f;
                work->status = PLANE_FALLING;
            }
            break;
        case PLANE_FALLING:
            if (work->splashF == 0 && obj->trans.y < -1000.0f) {
                work->splashF = 1;
            }
            if (obj->trans.y < -3000.0f) {
                work->status = PLANE_GONE;
                obj->func = NULL;
                work->visibleF = 0;
                Hu3DModelAttrChange(obj->model[3], 4, 4);
                work->cameraObj->func = acesHigh_CameraTopView;
                model = acesHigh_SkyObj->model[3];
                Hu3DModelCameraSet(model, HmfModelData[model].unk01 & ~acesHigh_PlaneBits[work->player]);
            }
            break;
    }
    work->dir.y = -sindf(work->pitch);
    work->dir.x = sindf(obj->rot.y) * (1.0 - fabs(work->dir.y));
    work->dir.z = cosdf(obj->rot.y) * (1.0 - fabs(work->dir.y));
    obj->trans.x += work->dir.x * work->speed;
    obj->trans.y += work->dir.y * work->speed;
    obj->trans.z += work->dir.z * work->speed;
    acesHigh_MissileSlideIn(obj);
    acesHigh_PlaneDraw(obj);
    acesHigh_PropellerDraw(obj);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
    work->alarmObj->work[2] = 0;
    work->lockObj->work[1] = 0;
    espDispOff(work->alarmSprite);
    espDispOff(work->lockSprite);
    if (work->alarmSound != -1) {
        HuAudFXStop(work->alarmSound);
        work->alarmSound = -1;
    }
}

// Slide a new missile into place under the plane.
void acesHigh_MissileSlideIn(omObjData *obj) {
    AcesHighPlane *work = obj->data;
    f32 side;
    f32 up;

    if (work->slideDist > 0.0f) {
        work->slideDist -= 10.0f;
        side = -sindf(work->roll);
        up = sindf(work->pitch);
        work->slideX = side * cosdf(-obj->rot.y) - up * sindf(-obj->rot.y);
        work->slideZ = side * sindf(-obj->rot.y) + up * cosdf(-obj->rot.y);
        work->slideY = 1.0f - HuSqrtf(work->slideX * work->slideX + work->slideZ * work->slideZ);
        work->slideX *= work->slideDist;
        work->slideY *= work->slideDist;
        work->slideZ *= work->slideDist;
        if (work->slideDist <= 0.0f) {
            work->slideDist = 0.0f;
            work->missileReadyF = 1;
            work->holdTime = 0;
        }
    }
}

// Hide every player's two hit marks.
void acesHigh_HitMarksHide(void) {
    AcesHighSprWork *work;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        work = acesHigh_PlaneObjs[i]->data;
        for (j = 0; j < 2; j++) {
            espDispOff(work->hitMarks[j]);
        }
    }
}

// Move a plane away if it overlaps another.
void acesHigh_PlaneBump(omObjData *obj) {
    AcesHighPlane *work = obj->data;
    AcesHighPlane *otherWork;
    omObjData *other;
    u16 step = 0;
    s32 i;
    f32 y;
    f32 dist;
    f32 push;

    do {
        for (i = 0; i < 4; i++) {
            if (i == work->player) {
                continue;
            }
            other = acesHigh_PlaneObjs[i];
            otherWork = other->data;
            if ((otherWork->status == PLANE_GONE) | (otherWork->status == PLANE_OUT_OF_BOUNDS)) {
                continue;
            }
            if (otherWork->status == PLANE_HIT) {
                continue;
            }
            dist = HuSqrtf((obj->trans.x - other->trans.x) * (obj->trans.x - other->trans.x) +
                           (obj->trans.y - other->trans.y) * (obj->trans.y - other->trans.y) +
                           (obj->trans.z - other->trans.z) * (obj->trans.z - other->trans.z));
            if (dist <= HuSqrtf(32400.0f)) {
                break;
            }
        }
        if (i == 4) {
            break;
        }
        omVibrate(work->player, 2, 3, 10);
        omVibrate(otherWork->player, 2, 3, 10);
        switch (step) {
            case 0:
                push = -90.0f;
                y = obj->trans.y + push;
                if (y >= -500.0f) {
                    obj->trans.y = y;
                }
                break;
            case 1:
                push = 90.0f;
                y = obj->trans.y + push;
                if (y <= 500.0f) {
                    obj->trans.y = y;
                }
                break;
            case 2:
                push = 90.0f;
                obj->trans.x += sindf(obj->rot.y + 90.0f) * push;
                obj->trans.z += cosdf(obj->rot.y + 90.0f) * push;
                break;
            case 3:
                push = 90.0f;
                obj->trans.x += sindf(obj->rot.y - 90.0f) * push;
                obj->trans.z += cosdf(obj->rot.y - 90.0f) * push;
                break;
        }
        step++;
    } while (step < 4);
}

// Make the CPU's stick and buttons for its current plan.
void acesHigh_CpuControl(omObjData *obj, s8 *stickX, s8 *stickY, u16 *press, u16 *hold) {
    AcesHighPlane *work;
    omObjData *target;
    u16 state;
    f32 farDist;
    f32 nearDist;
    f32 lookDist;
    f32 turnRate;
    f32 brakeDist;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 angle;
    f32 rot;
    f32 diff;
    f32 turn;
    s32 flags;
    s32 outside;
    omObjData *targets[3];
    Vec pos;
    omObjData *found;
    f32 foundDist;

    *stickY = 0;
    *stickX = 0;
    *hold = 0;
    *press = 0;
    work = obj->data;
    switch (GwPlayer[work->player].cpu_difficulty) {
        case 0:
            farDist = 1000.0f;
            nearDist = 500.0f;
            lookDist = 30.0f;
            turnRate = 5.0f;
            brakeDist = 500.0f;
            break;
        case 1:
            farDist = 900.0f;
            nearDist = 500.0f;
            lookDist = 30.0f;
            turnRate = 4.0f;
            brakeDist = 700.0f;
            break;
        case 2:
            farDist = 800.0f;
            nearDist = 400.0f;
            lookDist = 40.0f;
            turnRate = 3.0f;
            brakeDist = 900.0f;
            break;
        case 3:
            farDist = 700.0f;
            nearDist = 400.0f;
            lookDist = 40.0f;
            turnRate = 3.0f;
            brakeDist = 1200.0f;
            break;
    }
    state = work->cpuState;
    if ((HuSqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z) > 3150.0f) & (state != PILOT_TURN_BACK) && state != PILOT_TO_CENTER && state != PILOT_VICTORY) {
        angle = atan2df(obj->trans.x, obj->trans.z);
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        rot = obj->rot.y;
        if (rot < 0.0f) {
            rot += 360.0f;
        }
        diff = rot - angle;
        if (fabs(diff) < 75.0) {
            work->cpuPrevState = work->cpuState;
            work->cpuState = PILOT_TURN_BACK;
            work->turnBackAngle = angle - 180.0f;
            if (work->turnBackAngle < 0.0f) {
                work->turnBackAngle += 360.0f;
            }
        }
    }
    if (state == PILOT_PLAN) {
        acesHigh_CpuPlan(obj);
    }
    switch (state) {
        case PILOT_CHASE:
            target = work->target;
            if (*(u16 *)target->data != PLANE_SHOT_DOWN && *(u16 *)target->data != PLANE_FALLING && *(u16 *)target->data != PLANE_GONE) {
                dist = HuSqrtf((target->trans.x - obj->trans.x) * (target->trans.x - obj->trans.x) + (target->trans.z - obj->trans.z) * (target->trans.z - obj->trans.z)) * 0.8f;
                if (dist > 1500.0f) {
                    dist = 1500.0f;
                }
                if (dist < 100.0f) {
                    dist = 100.0f;
                }
                pos.x = sindf(target->rot.y - 180.0f) * dist + target->trans.x;
                pos.z = cosdf(target->rot.y - 180.0f) * dist + target->trans.z;
                pos.y = target->trans.y;
                dist = HuSqrtf((obj->trans.x - target->trans.x) * (obj->trans.x - target->trans.x) + (obj->trans.y - target->trans.y) * (obj->trans.y - target->trans.y) + (obj->trans.z - target->trans.z) * (obj->trans.z - target->trans.z));
                flags = acesHigh_CpuSteer(obj, &pos, turnRate, 60.0f, stickX, stickY);
                if (dist < 2400.0f) {
                    *press |= 0x2000;
                }
                if ((farDist < dist && !(flags & 0x4000)) || (flags & 0x8000)) {
                    *hold |= 0x8000;
                }
                if ((dist < nearDist && !(flags & 0x8000)) || (flags & 0x4000)) {
                    *hold |= 0x4000;
                }
                if (--work->planTimer == 0) {
                    work->cpuState = PILOT_PLAN;
                    work->steerFlipF = 0;
                }
            } else {
                work->cpuState = PILOT_PLAN;
                work->steerFlipF = 0;
            }
            break;
        case PILOT_MISSILE:
            target = work->target;
            if (*(u16 *)target->data == PLANE_SHOT_DOWN || *(u16 *)target->data == PLANE_FALLING || *(u16 *)target->data == PLANE_GONE || work->aimingF == 0) {
                work->cpuState = PILOT_PLAN;
                work->steerFlipF = 0;
                break;
            }
            dist = HuSqrtf((target->trans.x - obj->trans.x) * (target->trans.x - obj->trans.x) + (target->trans.z - obj->trans.z) * (target->trans.z - obj->trans.z)) * 0.8f;
            if (dist > 1500.0f) {
                dist = 1500.0f;
            }
            if (dist < 100.0f) {
                dist = 100.0f;
            }
            pos.x = sindf(target->rot.y - 180.0f) * dist + target->trans.x;
            pos.z = cosdf(target->rot.y - 180.0f) * dist + target->trans.z;
            pos.y = target->trans.y;
            dist = HuSqrtf((obj->trans.x - target->trans.x) * (obj->trans.x - target->trans.x) + (obj->trans.y - target->trans.y) * (obj->trans.y - target->trans.y) + (obj->trans.z - target->trans.z) * (obj->trans.z - target->trans.z));
            flags = acesHigh_CpuSteer(obj, &pos, turnRate, 60.0f, stickX, stickY);
            if ((farDist < dist && !(flags & 0x4000)) || (flags & 0x8000)) {
                *hold |= 0x8000;
            }
            if ((dist < nearDist && !(flags & 0x8000)) || (flags & 0x4000)) {
                *hold |= 0x4000;
            }
            break;
        case PILOT_WANDER:
            pos = work->goal;
            dist = HuSqrtf((obj->trans.x - work->goal.x) * (obj->trans.x - work->goal.x) + (obj->trans.y - work->goal.y) * (obj->trans.y - work->goal.y) + (obj->trans.z - work->goal.z) * (obj->trans.z - work->goal.z));
            flags = acesHigh_CpuSteer(obj, &pos, turnRate, 20.0f, stickX, stickY);
            if ((farDist < dist && !(flags & 0x4000)) || (flags & 0x8000)) {
                *hold |= 0x8000;
            }
            if ((dist < nearDist && !(flags & 0x8000)) || (flags & 0x4000)) {
                *hold |= 0x4000;
            }
            if (dist < 100.0f) {
                work->cpuState = PILOT_PLAN;
            }
            if (--work->planTimer == 0) {
                work->cpuState = PILOT_PLAN;
            }
            break;
        case PILOT_TURN_BACK:
            angle = work->turnBackAngle;
            rot = obj->rot.y;
            if (rot < 0.0f) {
                rot += 360.0f;
            }
            diff = rot - angle;
            if (fabs(diff) < 5.0) {
                work->cpuState = work->cpuPrevState;
            } else {
                if (fabs(diff) > 35.0) {
                    turn = 70.0f;
                } else {
                    turn = (f32)fabs(diff / 2.0f);
                }
                if (turn < 10.0f) {
                    turn = 10.0f;
                }
                if (diff < 0.0f) {
                    diff += 360.0f;
                }
                if (diff < 180.0f) {
                    *stickX = turn;
                } else {
                    *stickX = -turn;
                }
                if (HuSqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z) > 3600.0f) {
                    *hold |= 0x4000;
                }
            }
            break;
        case PILOT_TO_CENTER:
            pos = work->goal;
            dist = HuSqrtf((obj->trans.x - work->goal.x) * (obj->trans.x - work->goal.x) + (obj->trans.y - work->goal.y) * (obj->trans.y - work->goal.y) + (obj->trans.z - work->goal.z) * (obj->trans.z - work->goal.z));
            flags = acesHigh_CpuSteer(obj, &pos, 3.0f, 20.0f, stickX, stickY);
            if ((farDist < dist && !(flags & 0x4000)) || (flags & 0x8000)) {
                *hold |= 0x8000;
            }
            if ((dist < nearDist && !(flags & 0x8000)) || (flags & 0x4000)) {
                *hold |= 0x4000;
            }
            if ((MgFlowStateGet() & 0xFF) == 4) {
                work->cpuState = PILOT_VICTORY;
                acesHigh_CameraFixedCreate(obj);
                work->cameraObj->func = acesHigh_CameraFixedLook;
                obj->func = acesHigh_PlaneVictoryFly;
                work->timer = 25;
            }
            break;
        case PILOT_VICTORY:
            if (work->timer != 0) {
                *stickY = -45;
                *stickX = -65;
                work->timer--;
            } else {
                *stickY = -70;
                work->victoryBoostF = 1;
            }
            *hold |= 0x8000;
            break;
    }
    if (state != PILOT_TO_CENTER && state != PILOT_VICTORY) {
        if (acesHigh_TargetsFind(obj, lookDist, targets, &found, &foundDist) != 0) {
            if (foundDist <= 2750.0f) {
                *press |= 0x2000;
            }
            if (work->cpuState == PILOT_CHASE && foundDist < 1000.0f) {
                work->planTimer = (u8)(rand8() % 181) + 60;
                work->cpuState = PILOT_CHASE;
                work->target = found;
            }
        }
        if (work->incoming != 0 && acesHigh_MissileDistGet(obj) < brakeDist) {
            *hold = (*hold & ~0x4000) | 0x8000;
        }
        if (work->aimingF != 0) {
            if (work->holdTime < work->aimTime) {
                *hold |= 0x2000;
            } else {
                work->aimingF = 0;
            }
        }
        acesHigh_CpuEvade(obj);
    }
}

// Stick toward a point. Returns B (brake) when the turn needs the full stick, else 0.
s32 acesHigh_CpuSteer(omObjData *obj, Vec *target, f32 yawLimit, f32 pitchLimit, s8 *stickX, s8 *stickY) {
    AcesHighPlane *work = obj->data;
    AcesHighPlane *other;
    f32 scale;
    f32 angle;
    f32 rot;
    f32 diff;
    f32 value;
    u16 buttons;

    scale = HuSqrtf((target->x - obj->trans.x) * (target->x - obj->trans.x) + (target->z - obj->trans.z) * (target->z - obj->trans.z)) / 600.0f;
    if (scale > 2.0f) {
        scale = 2.0f;
    }
    if (scale < 0.3f) {
        scale = 0.3f;
    }
    buttons = 0;
    angle = atan2df(target->x - obj->trans.x, target->z - obj->trans.z);
    rot = obj->rot.y;
    if (rot > 180.0f) {
        rot -= 360.0f;
    }
    diff = rot - angle;
    if (fabs(diff) < yawLimit) {
        *stickX = 0;
    } else {
        if (fabs(diff * scale) > 70.0) {
            value = 70.0f;
            buttons = 0x4000;
        } else {
            value = (f32)fabs(diff * scale);
        }
        if (value < 10.0f) {
            value = 0.0f;
        }
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        if (rot < 0.0f) {
            rot += 360.0f;
        }
        diff = angle - rot;
        if (diff < 0.0f) {
            diff += 360.0f;
        }
        if (diff > 180.0f) {
            *stickX = value;
        } else {
            *stickX = -value;
        }
        if ((work->cpuState == PILOT_CHASE) | (work->cpuState == PILOT_MISSILE)) {
            other = work->target->data;
            if (other->steerDir == work->steerDir && other->steerFlipF == 0 && (u8)(rand8() % 10) < 5) {
                work->steerFlipF ^= 1;
            }
            if (work->steerFlipF != 0) {
                *stickX = -*stickX;
            }
        }
    }
    diff = target->y - obj->trans.y;
    if (fabs(diff) > pitchLimit) {
        if (fabs(diff * scale) > 70.0) {
            value = 70.0f;
        } else {
            value = (f32)fabs(diff * scale);
        }
        if (value < 10.0f) {
            value = 0.0f;
        }
        if (target->y > obj->trans.y) {
            *stickY = -value;
        } else {
            *stickY = value;
        }
    }
    return buttons;
}

// Choose to chase a plane or to wander to a random point.
void acesHigh_CpuPlan(omObjData *obj) {
    u16 choices[4][8] = {
        { 4, 1, 4, 1, 1, 4, 1, 1 },
        { 4, 1, 1, 1, 1, 4, 1, 1 },
        { 4, 1, 1, 1, 1, 1, 1, 1 },
        { 4, 1, 1, 1, 1, 1, 1, 1 }
    };
    AcesHighPlane *work = obj->data;
    AcesHighPlane *otherWork;
    omObjData *other;
    f32 angle;
    f32 dist;
    s16 chance;
    u16 choice;
    u16 done;
    s32 i;

    switch (GwPlayer[work->player].cpu_difficulty) {
        case 0:
            chance = 2;
            break;
        case 1:
            chance = 3;
            break;
        case 2:
            chance = 4;
            break;
        case 3:
            chance = 4;
            break;
    }
    if (acesHigh_PlanesLeft == 2) {
        chance *= 2;
    }
    done = 0;
    choice = choices[GwPlayer[work->player].cpu_difficulty][rand8() & 7];
    while (done == 0) {
        switch (choice) {
            case PILOT_CHASE:
                for (i = 0; i < 4; i++) {
                    if (i != work->player) {
                        other = acesHigh_PlaneObjs[i];
                        otherWork = other->data;
                        if ((otherWork->status == PLANE_GONE) | (otherWork->status == PLANE_SHOT_DOWN)) {
                            continue;
                        }
                        if ((otherWork->status == PLANE_FALLING) | (otherWork->status == PLANE_OUT_OF_BOUNDS)) {
                            continue;
                        }
                        break;
                    }
                }
                if (i == 4) {
                    choice = PILOT_WANDER;
                } else {
                    work->target = other;
                    if (work->missileReadyF == 1 && (u8)(rand8() % 10) < chance) {
                        work->aimTime = (u8)(rand8() & 0xF) + 30;
                        work->aimingF = 1;
                        work->cpuState = PILOT_MISSILE;
                        done = 1;
                    } else {
                        work->planTimer = (u8)(rand8() % 181) + 60;
                        work->cpuState = PILOT_CHASE;
                        done = 1;
                    }
                }
                break;
            case PILOT_WANDER:
                if (acesHigh_PlanesLeft == 2 && (u8)(rand8() % 10) < 2) {
                    choice = PILOT_CHASE;
                } else {
                    angle = atan2df(obj->trans.x, obj->trans.z) - 180.0f;
                    if (angle < 0.0f) {
                        angle += 360.0f;
                    }
                    angle *= 10.0f;
                    angle += rand8() * rand8() % 900 - 450.0f;
                    angle /= 10.0f;
                    dist = rand8() * rand8() % 2750 + 200.0f;
                    work->goal.x = sindf(angle) * dist;
                    work->goal.z = cosdf(angle) * dist;
                    work->goal.y = rand8() * rand8() % 1000 + -500.0f;
                    work->cpuState = PILOT_WANDER;
                    work->planTimer = (u8)(rand8() % 121) + 60;
                    done = 1;
                }
                break;
        }
    }
}

// List the enemy planes ahead and find the nearest.
s16 acesHigh_TargetsFind(omObjData *obj, f32 fov, omObjData **list, omObjData **nearest, f32 *nearestDist) {
    s16 count = 0;
    AcesHighPlane *work = obj->data;
    omObjData *other;
    u16 state;
    f32 angle;
    f32 rot;
    f32 dist;
    s32 i;

    list[0] = NULL;
    *nearestDist = 1000000.0f;
    *nearest = NULL;
    for (i = 0; i < 4; i++) {
        if (work->player != i) {
            other = acesHigh_PlaneObjs[i];
            state = ((AcesHighPlane *)other->data)->status;
            if ((state == PLANE_GONE) | (state == PLANE_SHOT_DOWN)) {
                continue;
            }
            if ((state == PLANE_FALLING) | (state == PLANE_OUT_OF_BOUNDS)) {
                continue;
            }
            angle = atan2df(other->trans.x - obj->trans.x, other->trans.z - obj->trans.z);
            rot = obj->rot.y;
            if (rot > 180.0f) {
                rot -= 360.0f;
            }
            if (fabs(rot - angle) <= fov / 2.0f) {
                list[count++] = other;
                dist = HuSqrtf((obj->trans.x - other->trans.x) * (obj->trans.x - other->trans.x) +
                               (obj->trans.y - other->trans.y) * (obj->trans.y - other->trans.y) +
                               (obj->trans.z - other->trans.z) * (obj->trans.z - other->trans.z));
                if (dist < *nearestDist) {
                    *nearestDist = dist;
                    *nearest = other;
                }
            }
        }
    }
    return count;
}

// Distance to the nearest enemy missile.
f32 acesHigh_MissileDistGet(omObjData *obj) {
    AcesHighWeaponHead *plane = obj->data;
    f32 best = 1e7f;
    f32 dist;
    omObjData **list;
    omObjData *other;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        if (i != plane->player) {
            list = acesHigh_ShotObjs[i];
            for (j = 0; j < 5; j++) {
                other = list[j];
                if (other != NULL && ((AcesHighWeaponHead *)other->data)->missileF == 1) {
                    dist = HuSqrtf((other->trans.x - obj->trans.x) * (other->trans.x - obj->trans.x) +
                                   (other->trans.y - obj->trans.y) * (other->trans.y - obj->trans.y) +
                                   (other->trans.z - obj->trans.z) * (other->trans.z - obj->trans.z));
                    if (dist < best) {
                        best = dist;
                    }
                }
            }
        }
    }
    return best;
}

// A chased CPU may break off to a random point.
void acesHigh_CpuEvade(omObjData *obj) {
    AcesHighPlane *work = obj->data;
    s32 i;
    f32 angle;
    f32 dist;

    for (i = 0; i < 4; i++) {
        if (((AcesHighPlane *)acesHigh_PlaneObjs[i]->data)->target == obj && work->cpuState != PILOT_WANDER && (u8)(rand8() % 10) < 5) {
            work->target = NULL;
            angle = atan2df(obj->trans.x, obj->trans.z) - 180.0f;
            if (angle < 0.0f) {
                angle += 360.0f;
            }
            angle *= 10.0f;
            angle += rand8() * rand8() % 900 - 450.0f;
            angle /= 10.0f;
            dist = rand8() * rand8() % 2750 + 200.0f;
            work->goal.x = sindf(angle) * dist;
            work->goal.z = cosdf(angle) * dist;
            work->goal.y = rand8() * rand8() % 1000 + -500.0f;
            work->cpuState = PILOT_WANDER;
            work->planTimer = (u8)(rand8() % 121) + 60;
        }
    }
}

// Chase camera behind a plane, pulling back as it speeds up.
void acesHigh_CameraFollow(omObjData *obj) {
    omObjData *plane = (omObjData *)obj->work[1];
    AcesHighPlane *work = plane->data;
    f32 x;
    f32 y;
    f32 z;
    f32 value;

    if (work->status != PLANE_SHOT_DOWN && work->status != PLANE_FALLING) {
        value = plane->rot.y - 180.0f;
        CRotM[work->player].y = value;
        value = plane->trans.y * 0.06f;
        CRotM[work->player].x = value;
        x = plane->trans.x + sindf(plane->rot.y) * 300.0f;
        z = plane->trans.z + cosdf(plane->rot.y) * 300.0f;
        y = plane->trans.y + 100.0f;
        CenterM[work->player].x = x;
        CenterM[work->player].y = y;
        CenterM[work->player].z = z;
        if (work->speed > 27.777777f) {
            value = (work->speed - 27.777777f) / 13.888887f * 150.0f + 1000.0f;
        } else if (work->speed < 27.777777f) {
            value = 1000.0f - (27.777777f - work->speed) / 11.111111f * 150.0f;
        } else {
            value = 1000.0f;
        }
        CZoomM[work->player] = value;
    } else {
        value = plane->trans.y * 0.06f;
        if (value < -90.0f) {
            value = -90.0f;
        }
        CRotM[work->player].x = value;
        x = plane->trans.x + sindf(plane->rot.y) * 300.0f;
        z = plane->trans.z + cosdf(plane->rot.y) * 300.0f;
        y = plane->trans.y + 100.0f;
        CenterM[work->player].x = x;
        CenterM[work->player].y = y;
        CenterM[work->player].z = z;
        CZoomM[work->player] = HuSqrtf((obj->trans.x - plane->trans.x) * (obj->trans.x - plane->trans.x) +
                                       (obj->trans.y - plane->trans.y) * (obj->trans.y - plane->trans.y) +
                                       (obj->trans.z - plane->trans.z) * (obj->trans.z - plane->trans.z));
    }
}

// World position of a player's camera.
void acesHigh_CameraPosGet(omObjData *obj) {
    AcesHighCamTarget *work = obj->data;
    f32 rx = CRotM[work->player].x;
    f32 ry = CRotM[work->player].y;

    work->target->trans.x = CenterM[work->player].x + sindf(ry) * cosdf(rx) * CZoomM[work->player];
    work->target->trans.y = CenterM[work->player].y + -sindf(rx) * CZoomM[work->player];
    work->target->trans.z = CenterM[work->player].z + cosdf(ry) * cosdf(rx) * CZoomM[work->player];
}

// Camera beside the plane during the opening.
void acesHigh_CameraIntro(omObjData *obj) {
    omObjData *plane = (omObjData *)obj->work[1];
    AcesHighCamPlane *work = plane->data;

    f32 pitch = (plane->trans.y - -250.0f) * 0.08f;

    CRotM[work->player].x = pitch;
    CRotM[work->player].z = 0.0f;
    CRotM[work->player].y = work->startYaw;
    CenterM[work->player].x = plane->trans.x;
    CenterM[work->player].y = 0.0f;
    CenterM[work->player].z = plane->trans.z;
    CZoomM[work->player] = 650.0f;
}

// Move from the opening view to the chase view.
void acesHigh_CameraZoomIn(omObjData *obj) {
    omObjData *plane = (omObjData *)obj->work[1];
    AcesHighPlane *work = plane->data;

    obj->work[2]++;
    CRotM[work->player].x += (plane->trans.y * 0.06f - obj->scale.x) / 30.0f;
    CenterM[work->player].x = sindf(plane->rot.y) * 300.0f / 30.0f * obj->work[2] + plane->trans.x;
    CenterM[work->player].z = cosdf(plane->rot.y) * 300.0f / 30.0f * obj->work[2] + plane->trans.z;
    CenterM[work->player].y += (plane->trans.y + 100.0f) / 30.0f;
    CZoomM[work->player] += 11.666667f;
}

// Look down from above after being shot down.
void acesHigh_CameraTopView(omObjData *obj) {
    omObjData *plane = (omObjData *)obj->work[1];
    AcesHighCamPlane *work = plane->data;

    CenterM[work->player].y = 0.0f;
    CZoomM[work->player] = 2700.0f;
    CRotM[work->player].x = 90.0f;
}

void acesHigh_CameraWinnerSwing(omObjData *obj);

// Set up the swing around the winner.
void acesHigh_CameraWinnerStart(omObjData *obj) {
    AcesHighCamTarget *work = obj->data;
    omObjData *target = work->target;

    target->scale.x = -180.0f;
    target->trans.x = (-10.0f - CRotM[work->player].x) / 60.0f;
    target->trans.y = CRotM[work->player].x;
    target->scale.y = -4.5f;
    target->scale.z = (750.0f - CZoomM[work->player]) / 60.0f;
    target->trans.z = CZoomM[work->player];
    target->work[2] = 0;
    target->func = acesHigh_CameraWinnerSwing;
}

// Swing around the winner to look from behind.
void acesHigh_CameraWinnerSwing(omObjData *obj) {
    omObjData *plane = (omObjData *)obj->work[1];
    AcesHighPlane *work = plane->data;
    f32 rotX;
    f32 rotY;
    f32 x;
    f32 y;
    f32 z;
    f32 zoom;

    rotY = plane->rot.y + obj->scale.x;
    obj->scale.x += 3.0f;
    rotX = obj->trans.y + obj->work[2] * obj->trans.x;
    x = plane->trans.x + sindf(plane->rot.y) * (300.0f + obj->work[2] * obj->scale.y);
    z = plane->trans.z + cosdf(plane->rot.y) * (300.0f + obj->work[2] * obj->scale.y);
    y = plane->trans.y + 100.0f;
    zoom = obj->trans.z + obj->work[2] * obj->scale.z;
    if (obj->work[2]++ >= 60) {
        rotY = plane->rot.y;
        rotX = -10.0f;
        x = plane->trans.x + sindf(rotY) * 30.0f;
        z = plane->trans.z + cosdf(plane->rot.y) * 30.0f;
        y = plane->trans.y + 100.0f;
        zoom = 750.0f;
        obj->func = acesHigh_CameraWinnerHold;
    }

    CRotM[work->player].y = rotY;
    CRotM[work->player].x = rotX;
    CenterM[work->player].x = x;
    CenterM[work->player].y = y;
    CenterM[work->player].z = z;
    CZoomM[work->player] = zoom;
}

// Stay close behind the winner.
void acesHigh_CameraWinnerHold(omObjData *obj) {
    omObjData *plane = (omObjData *)obj->work[1];
    AcesHighCamPlane *work = plane->data;
    f32 ry = plane->rot.y;
    f32 x;
    f32 y;
    f32 z;
    f32 zoom;

    CRotM[work->player].y = ry;
    CRotM[work->player].x = -10.0f;
    x = plane->trans.x + sindf(plane->rot.y) * 30.0f;
    z = plane->trans.z + cosdf(plane->rot.y) * 30.0f;
    y = plane->trans.y + 100.0f;
    CenterM[work->player].x = x;
    CenterM[work->player].y = y;
    CenterM[work->player].z = z;
    zoom = 750.0f;
    CZoomM[work->player] = zoom;
}

// Apply the fixed camera.
void acesHigh_CameraFixedSet(omObjData *obj) {
    Hu3DCamSetPositionOrientation((s16)obj->work[0], &acesHigh_FixedCamPos, &acesHigh_FixedCamAt, &acesHigh_FixedCamUp);
    Hu3DCamUpdateMtx((s16)obj->work[0]);
}

// Freeze the camera where it is.
void acesHigh_CameraFixedCreate(omObjData *obj) {
    AcesHighPlaneView *data = obj->data;
    f32 rx = CRotM[data->player].x;
    f32 ry = CRotM[data->player].y;
    omObjData *cam;

    acesHigh_FixedCamPos.x = CenterM[data->player].x + sindf(ry) * cosdf(rx) * CZoomM[data->player];
    acesHigh_FixedCamPos.y = CenterM[data->player].y + -sindf(rx) * CZoomM[data->player];
    acesHigh_FixedCamPos.z = CenterM[data->player].z + cosdf(ry) * cosdf(rx) * CZoomM[data->player];
    acesHigh_FixedCamAt.x = CenterM[data->player].x;
    acesHigh_FixedCamAt.y = CenterM[data->player].y;
    acesHigh_FixedCamAt.z = CenterM[data->player].z;
    acesHigh_FixedCamUp.x = sindf(ry) * sindf(rx);
    acesHigh_FixedCamUp.y = cosdf(rx);
    acesHigh_FixedCamUp.z = cosdf(ry) * sindf(rx);
    omDelObj(acesHigh_CameraObj);
    cam = omAddObj(0x7FDA, 0, 0, -1, acesHigh_CameraFixedSet);
    acesHigh_CameraObj = cam;
    cam->work[0] = data->player;
    omSetStatBit(cam, 0xA0);
}

// The frozen camera turns to watch the plane fly off.
void acesHigh_CameraFixedLook(omObjData *obj) {
    omObjData *plane = (omObjData *)obj->work[1];
    AcesHighPlaneView *data = plane->data;
    f32 rx;
    f32 ry;

    acesHigh_FixedCamAt.x = sindf(plane->rot.y) * 30.0f + plane->trans.x;
    acesHigh_FixedCamAt.z = cosdf(plane->rot.y) * 30.0f + plane->trans.z;
    acesHigh_FixedCamAt.y = plane->trans.y + 100.0f;
    CRotM[data->player].y = atan2df(plane->trans.x - acesHigh_FixedCamPos.x, plane->trans.z - acesHigh_FixedCamPos.z);
    rx = CRotM[data->player].x;
    ry = CRotM[data->player].y;
    acesHigh_FixedCamUp.x = sindf(ry) * sindf(rx);
    acesHigh_FixedCamUp.y = cosdf(rx);
    acesHigh_FixedCamUp.z = cosdf(ry) * sindf(rx);
}

// Load the shot and blast models.
void acesHigh_WeaponsCreate(void) {
    s32 i;

    acesHigh_ShotModelObj = omAddObj(28, 4, 0, -1, acesHigh_WeaponCollide);
    for (i = 0; i < 4; i++) {
        acesHigh_ShotModelObj->model[i] = ModelRead3(acesHigh_ShotModelTbl[GwPlayer[i].chr], 0xADD);
    }
    for (i = 0; i < 20; i++) {
        acesHigh_BlastUsedF[i] = 0;
        acesHigh_BlastModels[i] = ModelRead3(0x380020, 0xADD);
    }
    for (i = 0; i < 4; i++) {
        omMakeGroup(i + 1, 5);
        acesHigh_ShotObjs[i] = omGetGroupMemberList(i + 1);
    }
}

// Hit planes with shots and missiles, and blow up weapons that touch.
void acesHigh_WeaponCollide(omObjData *obj) {
    omObjData **shots;
    omObjData **others;
    omObjData *shot;
    omObjData *other;
    AcesHighShot *work;
    AcesHighShot *otherWork;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    f32 dist;

    if ((MgFlowStateGet() & 0xFF) == 2) {
        for (i = 0; i < 4; i++) {
            shots = acesHigh_ShotObjs[i];
            for (j = 0; j < 5; j++) {
                if (shots[j] == NULL) {
                    continue;
                }
                shot = shots[j];
                work = shot->data;
                if (work->state == 1) {
                    continue;
                }
                for (k = 0; k < 4; k++) {
                    if (k != i) {
                        other = acesHigh_PlaneObjs[k];
                        if (((AcesHighPlane *)other->data)->status == PLANE_FLYING) {
                            dist = HuSqrtf((other->trans.x - shot->trans.x) * (other->trans.x - shot->trans.x) +
                                           (other->trans.y - shot->trans.y) * (other->trans.y - shot->trans.y) +
                                           (other->trans.z - shot->trans.z) * (other->trans.z - shot->trans.z));
                            if (!(HuSqrtf((work->radius + 90.0f) * (work->radius + 90.0f)) < dist)) {
                                omSetObjFlagBit(other, 1);
                                omSetObjFlagBit(shot, 1);
                            }
                        }
                    }
                }
                for (k = 0; k < 4; k++) {
                    if (k != i) {
                        others = acesHigh_ShotObjs[k];
                        for (l = 0; l < 5; l++) {
                            other = others[l];
                            if (other == NULL) {
                                continue;
                            }
                            if (other != shot) {
                                otherWork = other->data;
                                if (otherWork->state != 1) {
                                    dist = HuSqrtf((shot->trans.x - other->trans.x) * (shot->trans.x - other->trans.x) +
                                                   (shot->trans.y - other->trans.y) * (shot->trans.y - other->trans.y) +
                                                   (shot->trans.z - other->trans.z) * (shot->trans.z - other->trans.z));
                                    if (!(HuSqrtf((work->radius + otherWork->radius) * (work->radius + otherWork->radius)) < dist)) {
                                        omSetObjFlagBit(shot, 1);
                                        omSetObjFlagBit(other, 1);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

// Fire a shot forward.
void acesHigh_ShotFire(omObjData *obj) {
    AcesHighPlane *work;
    AcesHighShot *shot;
    omObjData *shotObj;
    Vec dir;
    f32 rot;
    f32 len;
    u16 player;
    s32 i;

    if ((MgFlowStateGet() & 0xFF) == 2) {
        work = obj->data;
        work->shotWait = 10;
        work->shotsLeft--;
        player = work->player;
        shotObj = omAddObj(28, 1, 0, player + 1, acesHigh_ShotUpdate);
        shot = shotObj->data = HuMemAllocTag(sizeof(AcesHighShot), 0x7918);
        shotObj->model[0] = Hu3DModelLink(acesHigh_ShotModelObj->model[player]);
        Hu3DModelAttrChange(shotObj->model[0], 4, 0);
        shot->missileF = 0;
        shot->speed = work->speed + 27.777777f;
        dir = work->dir;
        rot = obj->rot.y - work->rollInput;
        shot->dir.y = -sindf(work->pitch) * 0.5f;
        shot->dir.x = sindf(rot) * (1.0 - fabs(shot->dir.y));
        shot->dir.z = cosdf(rot) * (1.0 - fabs(shot->dir.y));
        shot->dir.x += dir.x;
        shot->dir.y += dir.y;
        shot->dir.z += dir.z;
        len = HuSqrtf(shot->dir.x * shot->dir.x + shot->dir.y * shot->dir.y + shot->dir.z * shot->dir.z);
        shot->dir.x /= len;
        shot->dir.y /= len;
        shot->dir.z /= len;
        shot->owner = obj;
        shot->state = 0;
        shot->range = 2400.0f;
        shot->radius = 30.0f;
        shot->unk26 = 0;
        for (i = 0; i < 20; i++) {
            if (acesHigh_BlastUsedF[i] == 0) {
                break;
            }
        }
        if (i == 20) {
            shot->slot = -1;
        } else {
            shot->slot = i;
            shot->blastModel = acesHigh_BlastModels[i];
            acesHigh_BlastUsedF[i] = 1;
        }
        omSetTra(shotObj, obj->trans.x, obj->trans.y, obj->trans.z);
    }
}

// Blow up every weapon and turn the alarms off.
void acesHigh_WeaponsClear(void) {
    omObjData **list;
    AcesHighAlarmOwner *owner;
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        list = acesHigh_ShotObjs[i];
        for (j = 0; j < 5; j++) {
            if (list[j] != NULL) {
                omSetObjFlagBit(list[j], 1);
            }
        }

        owner = (AcesHighAlarmOwner *)acesHigh_PlaneObjs[i]->data;
        for (j = 0; j < 4; j++) {
            owner->alarmObj->on = 0;
        }
    }
}

// Fly a shot until it runs out of range or explodes.
void acesHigh_ShotUpdate(omObjData *obj) {
    AcesHighShot *shot = obj->data;
    AcesHighPlaneView *owner;
    u32 flags = obj->unk10;

    obj->unk10 = 0;
    if (flags & 1) {
        shot->state = 1;
        Hu3DModelAttrChange(shot->blastModel, 4, 0);
        Hu3DMotionAttrChange(shot->blastModel, 3, 0);
        Hu3DMotionTimeSet(shot->blastModel, 0.0f);
        Hu3DModelPosSet(shot->blastModel, obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelKill(obj->model[0]);
        shot->timer = 30;
        shot->radius = 50.0f;
    }
    switch (shot->state) {
        case 0:
            obj->trans.x += shot->dir.x * shot->speed;
            obj->trans.y += shot->dir.y * shot->speed;
            obj->trans.z += shot->dir.z * shot->speed;
            shot->range -= shot->speed;
            if (shot->range < 0.0f) {
                owner = shot->owner->data;
                HuAudFXPlayPlayer(0x3AE, owner->player);
                omSetObjFlagBit(obj, 1);
            }
            break;
        case 1:
            if (shot->timer == 0) {
                Hu3DModelAttrChange(shot->blastModel, 4, 4);
                acesHigh_BlastUsedF[shot->slot] = 0;
                owner = shot->owner->data;
                owner->shotsLeft++;
                omDelObj(obj);
            } else {
                shot->timer--;
            }
            break;
    }
}

typedef struct AcesHighLockMark {
    /* 0x00 */ char unk00[0x50];
    /* 0x50 */ s32 popStep;
} AcesHighLockMark;

typedef struct AcesHighLauncher {
    /* 0x00 */ u16 status;
    /* 0x02 */ u16 player;
    /* 0x04 */ char cameraObj[0xC];
    /* 0x10 */ Vec dir;
    /* 0x1C */ char mapIcon[0x1C];
    /* 0x38 */ f32 pitch;
    /* 0x3C */ char unk3C[0x18];
    /* 0x54 */ s16 missileReadyF;
    /* 0x56 */ s16 missileShownF;
    /* 0x58 */ s16 aimShownF;
    /* 0x5A */ char unk5A[0x12];
    /* 0x6C */ omObjData *missileObj;
    /* 0x70 */ u16 incoming;
    /* 0x74 */ char alarmObj[4];
    /* 0x78 */ AcesHighLockMark *lockObj;
} AcesHighLauncher;

typedef struct AcesHighMissile {
    /* 0x00 */ s16 missileF;
    /* 0x02 */ u16 state;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 range;
    /* 0x0C */ f32 radius;
    /* 0x10 */ Vec dir;
    /* 0x1C */ omObjData *owner;
    /* 0x20 */ s16 slot;
    /* 0x22 */ s16 blastModel;
    /* 0x24 */ u16 timer;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ omObjData *target;
    /* 0x2C */ f32 pitch;
    /* 0x30 */ f32 yaw;
    /* 0x34 */ u16 lockDelay;
    /* 0x36 */ u16 steerWait;
} AcesHighMissile;

void acesHigh_MissileUpdate(omObjData *);

// Launch a homing missile at the nearest enemy.
void acesHigh_MissileFire(omObjData *obj) {
    AcesHighLauncher *work = obj->data;
    AcesHighLauncher *other;
    AcesHighMissile *data;
    omObjData *missile;
    omObjData *target;
    f32 best;
    f32 dist;

    s32 i;

    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    work->aimShownF = 0;
    if ((MgFlowStateGet() & 0xFF) == 2) {
        work->missileShownF = 0;
        work->missileReadyF = 0;
        missile = omAddObj(0x1C, 1, 0, work->player + 1, acesHigh_MissileUpdate);
        work->missileObj = missile;
        missile->data = HuMemAllocTag(sizeof(AcesHighMissile), 0x7918);
        missile->model[0] = obj->model[1];
        missile->trans.x = obj->trans.x;
        missile->trans.y = obj->trans.y;
        missile->trans.z = obj->trans.z;
        missile->rot.x = obj->rot.x;
        missile->rot.y = obj->rot.y;
        missile->rot.z = obj->rot.z;
        data = missile->data;
        data->missileF = 1;
        data->speed = 52.777775f;
        data->dir = work->dir;
        data->owner = obj;
        data->state = 0;
        data->range = 7900.0f;
        data->radius = 35.0f;
        data->unk26 = 0;
        data->pitch = work->pitch;
        data->yaw = obj->rot.y;
        if (data->pitch < 0.0f) {
            data->pitch += 360.0f;
        }
        data->lockDelay = 20;
        data->steerWait = 0;
        for (i = 0; i < 20; i++) {
            if (acesHigh_BlastUsedF[i] == 0) {
                break;
            }
        }
        if (i == 20) {
            data->slot = -1;
        } else {
            data->slot = i;
            data->blastModel = acesHigh_BlastModels[i];
            acesHigh_BlastUsedF[i] = 1;
        }
        best = 1000000.0f;
        data->target = NULL;
        for (i = 0; i < 4; i++) {
            if (i == work->player) {
                continue;
            }
            target = acesHigh_PlaneObjs[i];
            other = target->data;
            if (other->status == PLANE_SHOT_DOWN || other->status == PLANE_FALLING) {
                continue;
            }
            if (other->status == PLANE_GONE) {
                continue;
            }
            dist = HuSqrtf((obj->trans.x - target->trans.x) * (obj->trans.x - target->trans.x) + (obj->trans.y - target->trans.y) * (obj->trans.y - target->trans.y) + (obj->trans.z - target->trans.z) * (obj->trans.z - target->trans.z));
            if (dist < best) {
                best = dist;
                data->target = target;
            }
        }
        if (data->target != NULL) {
            other = data->target->data;
            other->incoming++;
            omSetObjFlagBit(data->target, 4);
            other->lockObj->popStep = 1;
        }
        omVibrate(work->player, 10, 0, 10);
    }
}

// Turn a missile toward its target until it hits or runs out.
void acesHigh_MissileUpdate(omObjData *obj) {
    AcesHighMissile *work = obj->data;
    AcesHighLauncher *other;
    s32 flags = obj->unk10;
    f32 angle;
    f32 pitchStep;
    f32 yawStep;
    f32 stepX;
    f32 stepY;
    f32 len;
    f32 diff;

    obj->unk10 = 0;
    if (flags & 1) {
        work->state = 1;
        Hu3DModelAttrChange(work->blastModel, 4, 0);
        Hu3DMotionAttrChange(work->blastModel, 3, 0);
        Hu3DMotionTimeSet(work->blastModel, 0.0f);
        Hu3DModelPosSet(work->blastModel, obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        work->timer = 30;
        work->radius = 50.0f;
        other = work->owner->data;
        other->missileObj = NULL;
        if (work->target != NULL) {
            other = work->target->data;
            other->incoming--;
            if ((s16)other->incoming < 0) {
                other->incoming = 0;
            }
        }
    }
    switch (work->state) {
        case 0:
            if (work->target != NULL) {
                other = work->target->data;
                if (other->status == PLANE_SHOT_DOWN || other->status == PLANE_FALLING) {
                    work->target = NULL;
                } else if (other->status == PLANE_GONE) {
                    work->target = NULL;
                } else {
                    angle = atan2df(work->target->trans.x - obj->trans.x, work->target->trans.z - obj->trans.z);
                    if (angle < 0.0f) {
                        angle += 360.0f;
                    }
                    if (work->target->trans.y == obj->trans.y) {
                        pitchStep = 0.0f;
                    } else {
                        pitchStep = atan2df(work->target->trans.y - obj->trans.y, work->target->trans.z - obj->trans.z);
                    }
                    if (pitchStep > 90.0f) {
                        pitchStep = 180.0f - pitchStep;
                    }
                    if (pitchStep < -90.0f) {
                        pitchStep = -180.0f - pitchStep;
                    }
                    yawStep = angle - work->yaw;
                    len = HuSqrtf(pitchStep * pitchStep + yawStep * yawStep);
                    if (len != 0.0f) {
                        len = 1.0f / len;
                        pitchStep = (f32)fabs(pitchStep * len * 3.5f);
                        yawStep = (f32)fabs(yawStep * len * 3.5f);
                    } else {
                        yawStep = pitchStep = 3.5f;
                    }
                    diff = angle - work->yaw;
                    if (diff < 0.0f) {
                        diff += 360.0f;
                    }
                    if (diff < 180.0f) {
                        if (yawStep < diff) {
                            work->yaw += yawStep;
                        } else {
                            work->yaw = angle;
                        }
                    } else {
                        if (yawStep < 360.0f - diff) {
                            work->yaw -= yawStep;
                        } else {
                            work->yaw = angle;
                        }
                    }
                    if (work->yaw < 0.0f) {
                        work->yaw += 360.0f;
                    }
                    if (work->yaw >= 360.0f) {
                        work->yaw -= 360.0f;
                    }
                    if (work->target->trans.y == obj->trans.y) {
                        angle = 0.0f;
                    } else {
                        angle = atan2df(work->target->trans.y - obj->trans.y, work->target->trans.z - obj->trans.z);
                    }
                    if (angle > 90.0f) {
                        angle = 180.0f - angle;
                    }
                    if (angle < -90.0f) {
                        angle = -180.0f - angle;
                    }
                    if (angle < 0.0f) {
                        angle += 360.0f;
                    }
                    if (angle >= 360.0f) {
                        angle -= 360.0f;
                    }
                    diff = angle - work->pitch;
                    if (diff < 0.0f) {
                        diff += 360.0f;
                    }
                    if (diff < 180.0f) {
                        if (pitchStep < diff) {
                            work->pitch += pitchStep;
                        } else {
                            work->pitch = angle;
                        }
                    } else {
                        if (pitchStep < 360.0f - diff) {
                            work->pitch -= pitchStep;
                        } else {
                            work->pitch = angle;
                        }
                    }
                    if (work->pitch < 0.0f) {
                        work->pitch += 360.0f;
                    }
                    if (work->pitch >= 360.0f) {
                        work->pitch -= 360.0f;
                    }
                    if (work->lockDelay == 0) {
                        if (work->steerWait == 0) {
                            work->dir.y = sindf(work->pitch);
                            work->dir.x = sindf(work->yaw) * (1.0 - fabs(work->dir.y));
                            work->dir.z = cosdf(work->yaw) * (1.0 - fabs(work->dir.y));
                            work->steerWait = 2;
                        } else {
                            work->steerWait--;
                        }
                    } else {
                        work->lockDelay--;
                    }
                }
            }
            obj->trans.x += work->dir.x * work->speed;
            obj->trans.y += work->dir.y * work->speed;
            obj->trans.z += work->dir.z * work->speed;
            HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, -work->pitch, 0.0f, 0.0f);
            obj->rot.y = work->yaw;
            work->range -= work->speed;
            if (work->range < 0.0f) {
                omSetObjFlagBit(obj, 1);
            }
            break;
        case 1:
            if (work->timer == 0) {
                Hu3DModelAttrChange(work->blastModel, 4, 4);
                acesHigh_BlastUsedF[work->slot] = 0;
                omSetObjFlagBit(work->owner, 2);
                omDelObj(obj);
            } else {
                work->timer--;
            }
            break;
    }
}

// Create the map in the middle of the screen.
void acesHigh_MapCreate(void) {
    omObjData *obj = omAddObj(30, 0, 0, -1, acesHigh_MapUpdate);

    acesHigh_MapObj = obj;
    obj->work[0] = 1;
    acesHigh_MapSprite = InitEspriteSlot(espFileLoad(0x38001C), 0, 0);
    espPosSet(acesHigh_MapSprite, 160, 120);
    espPriSet(acesHigh_MapSprite, 0x8064);
}

// Draw each plane and missile on the map.
void acesHigh_MapUpdate(omObjData *obj) {
    u16 order[4] = { 0, 1, 2, 3 };
    omObjData *plane;
    AcesHighPlane *work;
    f32 scale;
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    u16 swap;

    if (obj->work[0] == 0) {
        for (i = 0; i < 4; i++) {
            work = acesHigh_PlaneObjs[i]->data;
            espDispOff(work->mapIcon);
            espDispOff(work->mapMissileIcon);
        }
        espDispOff(acesHigh_MapSprite);
        obj->func = NULL;
        return;
    }
    for (i = 0; i < 3; i++) {
        for (j = i + 1; j < 4; j++) {
            if (acesHigh_PlaneObjs[order[i]]->trans.y < acesHigh_PlaneObjs[order[j]]->trans.y) {
                swap = order[i];
                order[i] = order[j];
                order[j] = swap;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        plane = acesHigh_PlaneObjs[order[i]];
        work = plane->data;
        x = plane->trans.x * 0.005063291f + 160.0f;
        y = plane->trans.z * 0.005063291f + 120.0f;
        espPosSet(work->mapIcon, x, y);
        scale = 1.0f + plane->trans.y / 500.0f * 0.25f;
        espScaleSet(work->mapIcon, scale, scale);
        espPriSet(work->mapIcon, (u16)(i + 0x8005));
        espZRotSet(work->mapIcon, plane->rot.y);
        espTPLvlSet(work->mapIcon, 0xC0);
        if (work->missileObj != NULL) {
            x = work->missileObj->trans.x * 0.005063291f + 160.0f;
            y = work->missileObj->trans.z * 0.005063291f + 120.0f;
            espPosSet(work->mapMissileIcon, x, y);
            scale = 1.0f + work->missileObj->trans.y / 500.0f * 0.25f;
            scale *= 0.5f;
            espScaleSet(work->mapMissileIcon, scale, scale);
            espZRotSet(work->mapMissileIcon, work->missileObj->rot.y);
            espDispOn(work->mapMissileIcon);
        } else {
            espDispOff(work->mapMissileIcon);
        }
    }
}

// Fade in and start the engine sound.
void acesHigh_StartUpdate(omObjData *obj) {
    switch (acesHigh_StartStep) { /* irregular */
        case 0:
            WipeCreateIn(0xFF, 0x10);
            acesHigh_StartStep = 1;
            return;
        case 1:
            if (WipeStatGet() == 0) {
                acesHigh_StartStep = 2;
                acesHigh_EngineSound = HuAudFXPlay(0x3AC);
                HuAudFXPlay(0x3B3);
                return;
            }
            return;
        case 2:
            if ((MgFlowStateGet() & 0xFF) == 1) {
                omDelObj(obj);
                acesHigh_StartObj = 0;
            }
            break;
    }
}

// Clear the weapons, judge, then open the winner's view or call a draw.
void acesHigh_FinishUpdate(omObjData *obj) {
    switch ((u16)acesHigh_FinishStep) {
        case 0:
            if (acesHigh_FinishedF == 0) {
                acesHigh_FinishedF = 1;
                acesHigh_MapObj->work[0] = 0;
                acesHigh_WeaponsClear();
                acesHigh_HitMarksHide();
                HuAudFXStop(acesHigh_EngineSound);
            }
            acesHigh_WinnerJudge();
            if (acesHigh_JudgedF != 0) {
                if (acesHigh_FinishWait != 0) {
                    acesHigh_FinishWait--;
                } else if (acesHigh_WinnerNo != -1) {
                    acesHigh_FinishStep = 2;
                    acesHigh_CameraWinnerStart(acesHigh_PlaneObjs[acesHigh_WinnerNo]);
                    HuAudFXPlay(0x3B4);
                } else {
                    MgFlowStateSet(4);
                    acesHigh_FlowData[6] = 4; // resultType: draw
                    acesHigh_FinishStep = 1;
                }
            }
            break;
        case 1:
            break;
        case 2:
            if (acesHigh_WinnerScreenGrow(acesHigh_WinnerNo) == 1) {
                MgFlowStateSet(4);
                acesHigh_FinishStep = 3;
                acesHigh_FlowWinner = acesHigh_WinnerNo;
                GwPlayer[acesHigh_WinnerNo].bonusCoin = 10;
                CharFXPlayPlayer(0x28F, acesHigh_WinnerNo);
            }
            break;
    }
}

// The one flying plane with the most hit points wins.
void acesHigh_WinnerJudge(void) {
    u16 alive[4];
    s32 i;
    s32 total = 0;
    u16 count = 0;
    s16 best = 0;
    AcesHighPlane *work;
    omObjData *plane;
    s16 score;

    if (acesHigh_JudgedF != 1) {
        acesHigh_JudgedF = 0;
        for (i = 0; i < 4; i++) {
            plane = acesHigh_PlaneObjs[i];
            work = plane->data;
            total++;
            if (work->status != PLANE_SHOT_DOWN && work->status != PLANE_FALLING && work->status != PLANE_GONE) {
                alive[count++] = i;
            }
        }
        if (total == 4) {
            acesHigh_JudgedF = 1;
            acesHigh_WinnerNo = -1;
            for (i = 0; i < count; i++) {
                plane = acesHigh_PlaneObjs[alive[i]];
                work = plane->data;
                score = work->hitsLeft;
                if (score > best) {
                    best = score;
                }
            }
            for (i = 0; i < count; i++) {
                plane = acesHigh_PlaneObjs[alive[i]];
                work = plane->data;
                if (work->hitsLeft == best) {
                    if (acesHigh_WinnerNo != -1) {
                        acesHigh_WinnerNo = -1;
                        return;
                    }
                    acesHigh_WinnerNo = alive[i];
                }
            }
            if (count != 0 && acesHigh_WinnerNo != -1) {
                plane = acesHigh_PlaneObjs[acesHigh_WinnerNo];
                work = plane->data;
                work->cpuState = PILOT_TO_CENTER;
                work->goal.x = 0.0f;
                work->goal.y = 0.0f;
                work->goal.z = 0.0f;
            }
        }
    }
}

// Grow the winner's quarter to fill the screen; TRUE when done.
u16 acesHigh_WinnerScreenGrow(u16 index) {
    AcesHighRect *rect;
    AcesHighRect *view;

    f32 angle;
    f32 dx;
    f32 dy;
    s16 x;
    s16 y;
    s16 centerX;
    s16 centerY;

    angle = atan2df(acesHigh_SplitGoalTbl[index].x - acesHigh_SplitPos.x, acesHigh_SplitGoalTbl[index].y - acesHigh_SplitPos.y);
    dx = sindf(angle) * 2.5f;
    dy = cosdf(angle) * 2.5f;
    acesHigh_SplitPos.x += dx;
    acesHigh_SplitPos.y += dy;
    if (dx < 0.0f) {
        if (acesHigh_SplitPos.x < acesHigh_SplitGoalTbl[index].x) {
            acesHigh_SplitPos.x = acesHigh_SplitGoalTbl[index].x;
        }
    } else {
        if (acesHigh_SplitPos.x > acesHigh_SplitGoalTbl[index].x) {
            acesHigh_SplitPos.x = acesHigh_SplitGoalTbl[index].x;
        }
    }
    if (dy < 0.0f) {
        if (acesHigh_SplitPos.y < acesHigh_SplitGoalTbl[index].y) {
            acesHigh_SplitPos.y = acesHigh_SplitGoalTbl[index].y;
        }
    } else {
        if (acesHigh_SplitPos.y > acesHigh_SplitGoalTbl[index].y) {
            acesHigh_SplitPos.y = acesHigh_SplitGoalTbl[index].y;
        }
    }
    rect = acesHigh_Scissors;
    rect->x1 = acesHigh_SplitPos.x - 1.0f;
    rect->y1 = acesHigh_SplitPos.y - 1.0f;
    ScissorSet(0, rect->x0, rect->y0, rect->x1, rect->y1);
    rect++;
    rect->x0 = acesHigh_SplitPos.x + 1.0f;
    rect->y1 = acesHigh_SplitPos.y - 1.0f;
    ScissorSet(1, rect->x0, rect->y0, rect->x1, rect->y1);
    rect++;
    rect->x1 = acesHigh_SplitPos.x - 1.0f;
    rect->y0 = acesHigh_SplitPos.y + 1.0f;
    ScissorSet(2, rect->x0, rect->y0, rect->x1, rect->y1);
    rect++;
    rect->x0 = acesHigh_SplitPos.x + 1.0f;
    rect->y0 = acesHigh_SplitPos.y + 1.0f;
    ScissorSet(3, rect->x0, rect->y0, rect->x1, rect->y1);
    view = &acesHigh_Viewports[index];
    x = view->x0 + fabs(acesHigh_SplitPos.x - 160.0f) * 320.0 / 158.0;
    y = view->y0 + fabs(acesHigh_SplitPos.y - 120.0f) * 240.0 / 118.0;
    centerX = (acesHigh_SplitPos.x - 160.0f) * 320.0f / 158.0f + view->x1;
    centerY = (acesHigh_SplitPos.y - 120.0f) * 240.0f / 158.0f + view->y1;
    ViewportSet(index, x, y, 511.0f, centerX, centerY, 511.0f);
    espPosSet(acesHigh_SplitLineH, 160, acesHigh_SplitPos.y);
    espPosSet(acesHigh_SplitLineV, acesHigh_SplitPos.x, 120);
    if (acesHigh_SplitPos.x == acesHigh_SplitGoalTbl[index].x && acesHigh_SplitPos.y == acesHigh_SplitGoalTbl[index].y) {
        return TRUE;
    }
    // No visible effect: both outcomes return FALSE. Keeps the viewport pointer in use, needed to match.
    if (view->x0 == view->x1 && view->y0 == view->y1) {
        return FALSE;
    }
    return FALSE;
}

// Warning icon and sound while a missile is after the player.
void acesHigh_AlarmUpdate(omObjData *obj) {
    omObjData *plane = (omObjData *)obj->work[3];
    AcesHighPlane *work = plane->data;
    Vec pos;
    f32 screen[2];
    f32 scale;
    f32 minX;
    f32 minY;
    f32 maxX;
    f32 maxY;

    if (obj->work[2] == 0) {
        espDispOff(work->alarmSprite);
        if (work->alarmSound != -1) {
            HuAudFXStop(work->alarmSound);
            work->alarmSound = -1;
        }
        return;
    }
    if (obj->work[0] != 0 && work->incoming != 0) {
        obj->work[0]--;
        if (obj->work[1] != 0) {
            scale = 1.2f;
            obj->scale.y = 0.0f;
            obj->work[1]--;
        } else {
            scale = 1.0f - sindf(obj->scale.y) * 0.25f;
            obj->scale.y += 30.0f;
            if (obj->scale.y >= 360.0f) {
                obj->scale.y -= 360.0f;
            }
        }
        pos.x = plane->trans.x;
        pos.y = plane->trans.y + 160.0f + plane->trans.y / 25.0f;
        pos.z = plane->trans.z;
        Hu3DCam3DToViewport(work->player, &pos, screen);
        minY = 15.400001f;
        maxX = 144.6f;
        maxY = 104.6f;
        minX = 15.400001f;
        if (work->player & 1) {
            minX = 175.4f;
            maxX = 304.6f;
        }
        if (work->player >= 2) {
            minY += 120.0f;
            maxY += 120.0f;
        }
        if (screen[0] < minX) {
            screen[0] = minX;
        }
        if (screen[0] > maxX) {
            screen[0] = maxX;
        }
        if (screen[1] < minY) {
            screen[1] = minY;
        }
        if (screen[1] > maxY) {
            screen[1] = maxY;
        }
        espPosSet(work->alarmSprite, screen[0], screen[1]);
        espScaleSet(work->alarmSprite, scale, scale);
        espDispOn(work->alarmSprite);
        if (work->alarmSound == -1) {
            work->alarmSound = HuAudFXPlayPlayerChecked(0x3B1, work->player);
        }
    } else {
        obj->work[2] = 0;
    }
}

// Pop up the locked on mark, and shrink it when no missile is left.
void acesHigh_LockMarkUpdate(omObjData *obj) {
    AcesHighPlane *work = ((omObjData *)obj->work[0])->data;

    if (obj->work[1] == 0) {
        espDispOff(work->lockSprite);
        return;
    }
    switch (obj->work[1]) {
        case 1:
            if (obj->scale.x < 1.0f) {
                obj->scale.x += 0.2f;
                espScaleSet(work->lockSprite, obj->scale.x, obj->scale.x);
            } else {
                obj->scale.x = 1.0f;
                espScaleSet(work->lockSprite, 1.0f, 1.0f);
                obj->work[1] = 2;
            }
            /* fallthrough */
        case 2:
            if (work->incoming == 0) {
                obj->work[1] = 3;
            }
            break;
        case 3:
            if (obj->scale.x > 0.0f) {
                obj->scale.x -= 0.200001f;
                espScaleSet(work->lockSprite, obj->scale.x, obj->scale.x);
            } else {
                obj->scale.x = 0.0f;
                espScaleSet(work->lockSprite, obj->scale.x, obj->scale.x);
                obj->work[1] = 0;
            }
            break;
    }
    espDispOn(work->lockSprite);
}
