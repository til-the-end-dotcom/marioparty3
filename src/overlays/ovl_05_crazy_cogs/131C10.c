#include "common.h"
#include "crazyCogs.h"
#include "overlays/minigame.h"

void crazyCogs_Setup(void);

extern u8 crazyCogs_RumbleFlags[4];

extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];

void crazyCogs_WaitExitWipeOut(omObjData *obj);

void crazyCogs_BackgroundCreate(omObjData *);

extern omObjData *crazyCogs_CenterGearObj;
void crazyCogs_CenterGearCreate(omObjData *);

extern omObjData *crazyCogs_RightGearObj;
void crazyCogs_RightGearCreate(omObjData *);

extern omObjData *crazyCogs_BackGearObj;
void crazyCogs_BackGearCreate(omObjData *);

extern omObjData *crazyCogs_LauncherObj;
void crazyCogs_BillLauncherCreate(omObjData *);

extern omObjData *crazyCogs_IntroBillObj;
void crazyCogs_IntroBillSetup(omObjData *);

extern s8 crazyCogs_CpuSwitchTimer;
extern s8 crazyCogs_GearDir;
extern s8 crazyCogs_CpuSwitchDelay;

extern s16 crazyCogs_LaunchTimer;
extern s16 crazyCogs_LaunchInterval;
extern s8 crazyCogs_CpuBillQueueTbl[];
extern s8 crazyCogs_CpuQueueWriteNo;
extern s8 crazyCogs_CpuQueueReadNo;
extern s16 crazyCogs_LaunchedNum;
void crazyCogs_BillLauncher(omObjData *);

void crazyCogs_FloorPartCreate(omObjData *);
typedef struct CrazyCogsObjView {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 active; // Bullet Bill: in flight. Floor part: shake timer.
    /* 0x06 */ char unk06[0x10];
    /* 0x16 */ s16 sfx;
    /* 0x18 */ char unk18[0x6C];
} CrazyCogsObjView; // sizeof 0x84
extern CrazyCogsObjView crazyCogs_FloorPartSlots[];

void crazyCogs_ExplosionCreate(omObjData *);
extern CrazyCogsObjView crazyCogs_ExplosionSlots[];

void crazyCogs_BillCreate(omObjData *);
extern CrazyCogsObjView crazyCogs_BillSlots[];

typedef struct CrazyCogsObj {
    omObjData *obj;
    s16 vars[10];  // meaning depends on the kind of object, see crazyCogs.h
    f32 fvars[10];
    s16 unk40;
    s16 unk42;
    Vec startPos;
    Vec startRot;
    Vec unk5C;
    f32 unk68;
    f32 unk6C;
    f32 unk70;
    f32 unk74;
    Vec unk78;
} CrazyCogsObj;
extern CrazyCogsObj crazyCogs_ObjSlots[];
extern CrazyCogsObj crazyCogs_PlayerSlots[];
extern CrazyCogsObj crazyCogs_RiderSlots[];

void crazyCogs_RightGearUpdate(omObjData *);

void crazyCogs_BackGearUpdate(omObjData *);

f32 crazyCogs_FloorHeightGet(omObjData *);
extern s8 crazyCogs_ExplosionNo;

void crazyCogs_SoloCreate(omObjData *);
extern CrazyCogsObj crazyCogs_SoloSlot;
extern u8 crazyCogs_SoloPlayerNo;
extern u8 crazyCogs_SoloChr;

extern s16 D_800EC1B8_minigame;
extern s16 D_800EBE28_minigame;
extern const s16 crazyCogs_PreloadChars[];
extern u8 crazyCogs_PlayerConfig[];
void crazyCogs_MainInit(omObjData *obj);
void crazyCogs_CameraCreate(void);

extern s8 crazyCogs_CpuMode;
extern s16 crazyCogs_CpuSwitchTimeTbl[];

extern s8 crazyCogs_CpuSoloLevel;

void crazyCogs_IntroBillUpdate(omObjData *);
extern f32 crazyCogs_UnusedHeight;
extern s16 crazyCogs_IntroBillTimer;
extern CrazyCogsObjView crazyCogs_IntroBillSlot;
extern CrazyCogsObj *crazyCogs_IntroBill;

void HuMtxTransF(f32 *mtx, f32 x, f32 y, f32 z);

typedef struct CrazyCogsBgWork {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ char unk05[0xAF];
} CrazyCogsBgWork; // sizeof 0xB4
extern s16 crazyCogs_BgSprFile;
extern s16 crazyCogs_BgSprSlot;
extern f32 crazyCogs_BgX;
extern f32 crazyCogs_BgY;
extern omObjData *D_800EC1C0_minigame[];
void espAttrSet(u16, s32);
void MgFloorTiltScaleSet(omObjData *, f32);
void MgFloorSlowdownSet(omObjData *, f32);
void MgFloorGripSet(omObjData *, f32);
void MgObjCircleInSet(omObjData *, f32, f32);

typedef struct MgCamDef {
    /* 0x00 */ f32 scissor[4];
    /* 0x10 */ f32 viewport[6];
    /* 0x28 */ f32 fov;
} MgCamDef; // sizeof 0x2C
extern MgCamDef crazyCogs_CameraTbl[];

extern s8 crazyCogs_FloorShakeFlags[];

extern s8 crazyCogs_FloorShakeFlags[];
extern s16 crazyCogs_FloorPartFileTbl[];

extern f32 crazyCogs_RightGearSpeed;

extern f32 crazyCogs_BackGearSpeed;

f32 crazyCogs_PosAngleGet(f32, f32);
void crazyCogs_CpuSwitchSet(s8);
extern s8 crazyCogs_CpuTargetSlot;
#define COGS_ABS(x) ((x) < 0.0f ? -(x) : (x))

#define COGS_ABS(x) ((x) < 0.0f ? -(x) : (x))

f32 crazyCogs_PosAngleGet(f32, f32);
extern s8 crazyCogs_CpuTargetSlot;
#define COGS_ABS(x) ((x) < 0.0f ? -(x) : (x))

void HuAudFXStopId(s16);
extern s16 crazyCogs_SwitchTilt;

extern s8 crazyCogs_State;
extern s8 crazyCogs_ResultPose;
extern s32 crazyCogs_VoiceBaseTbl[];
void crazyCogs_CpuTrackTarget(omObjData *);
void crazyCogs_CpuFindTarget(omObjData *);
void crazyCogs_CpuRandomSwitch(omObjData *);
void crazyCogs_SwitchUpdate(omObjData *);

extern s8 crazyCogs_CpuSoloLevel;
extern s16 crazyCogs_SoloWinMotionTbl[][2];
extern s16 crazyCogs_CpuUnusedRand;
void crazyCogs_SoloUpdate(omObjData *);
extern s32 D_800A178C_main[][6];

extern s32 D_800A178C_main[][6];
void crazyCogs_IntroRiderUpdate(void);

void MgPlayerMain(omObjData *);
extern s16 crazyCogs_BlownAwayTimers[];

void crazyCogs_BillHitCheck(omObjData *);
void crazyCogs_BillReset(omObjData *);
void crazyCogs_BillWander(omObjData *, s32);
extern f32 crazyCogs_ShadowScales[];

void crazyCogs_ExplosionStart(omObjData *);
void crazyCogs_BillReset(omObjData *);
void crazyCogs_ExplosionRumble(void);
void crazyCogs_IntroBillDone(void);
extern f32 crazyCogs_ShadowScales[];

void crazyCogs_IntroRiderCreate(omObjData *);

void crazyCogs_BillReset(omObjData *);
extern s8 crazyCogs_BlownAwayNum;

typedef struct CrazyCogsDrift {
    /* 0x00 */ s8 time;
    /* 0x01 */ s8 timeMax;
    /* 0x02 */ s8 speed;
    /* 0x03 */ s8 dir;
} CrazyCogsDrift;
extern CrazyCogsDrift crazyCogs_BillDrift[][2];
s8 crazyCogs_BillOutOfArea(omObjData *);
extern s8 crazyCogs_CpuStickWork[][6];

extern s8 crazyCogs_ResultPose;
void crazyCogs_IntroUpdate(omObjData *);
void crazyCogs_CpuStick(omObjData *);
#define COGS_IABS(x) ((x) < 0 ? -(x) : (x))

extern s16 crazyCogs_Timer;
extern s16 crazyCogs_IntroDone;
extern s16 crazyCogs_MusicTimer;
extern u8 crazyCogs_TeamChrs[];
extern u8 crazyCogs_TeamPlayerNos[];

extern s16 crazyCogs_IntroDone;
extern f32 crazyCogs_RiderRotTbl[];

extern s8 crazyCogs_FloorShakeFlags[];

extern s32 crazyCogs_BillModels[2];

// Overlay entry point.
void crazyCogs_OvlEntry(void) {
    crazyCogs_Setup();
}

// Add to an angle and keep it within 0 to 360.
f32 crazyCogs_AngleAdd(f32 angle, f32 delta) {
    angle += delta;
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Clear the table of objects.
void crazyCogs_ObjSlotsInit(void) {
    CrazyCogsObj *p;
    u32 i;

    for (i = 0, p = crazyCogs_ObjSlots; i < 70; i++, p++) {
        p->obj = NULL;
        p->vars[0] = 0;
        p->vars[1] = 0;
        p->vars[2] = 0;
        p->vars[3] = 0;
        p->vars[4] = 0;
        p->vars[5] = 0;
        p->vars[6] = 0;
        p->vars[7] = 0;
        p->vars[8] = 0;
        p->vars[9] = 0;
        p->fvars[0] = 0;
        p->fvars[1] = 0;
        p->fvars[2] = 0;
        p->fvars[3] = 0;
        p->fvars[4] = 0;
        p->fvars[5] = 0;
        p->fvars[6] = 0;
        p->fvars[7] = 0;
        p->fvars[8] = 0;
        p->fvars[9] = 0;
        p->unk40 = -1;
        p->unk42 = -1;
        p->startPos.x = p->startPos.y = p->startPos.z = 0.0f;
        p->startRot.x = p->startRot.y = p->startRot.z = 0.0f;
        p->unk5C.x = p->unk5C.y = p->unk5C.z = 0.0f;
        p->unk68 = 0.0f;
        p->unk6C = 0.0f;
        p->unk70 = 0.0f;
        p->unk74 = 0.0f;
        p->unk78.x = p->unk78.y = p->unk78.z = 0.0f;
    }
}

// Clear a player's controller input.
void crazyCogs_ComPadClear(s32 playerNo) {
    D_800CDA7C_main[GwPlayer[playerNo].pad] = 0;
    D_800D5558_main[GwPlayer[playerNo].pad] = 0;
    D_800CBB6E_main[GwPlayer[playerNo].pad] = 0;
    D_800D20A1_main[GwPlayer[playerNo].pad] = 0;
}

// Random number from 0 to n - 1.
s32 crazyCogs_RandMod(s32 n) {
    return (s32)(rand8() & 0xFF) % n;
}

// Height of the floor under an object, from which gear it is over.
f32 crazyCogs_FloorHeightGet(omObjData *obj) {
    f32 dx;
    f32 dz;
    f32 dist;
    f32 height;

    dx = (s32)COGS_ABS(obj->trans.x);
    dz = (s32)COGS_ABS(obj->trans.z);
    dist = sqrtf(dx * dx + dz * dz);
    if (dist > 480.0f) {
        height = 1.0f;
        dx = (s32)COGS_ABS(obj->trans.x - 580.0f);
        dz = (s32)COGS_ABS(obj->trans.z + 450.0f);
        if (sqrtf(dx * dx + dz * dz) <= 380.0f) {
            height = 55.0f;
        }
    } else {
        if ((dist <= 480.0f) & (dist > 350.0f)) {
            height = 55.0f;
        } else {
            height = 28.0f;
        }
    }
    return height;
}

// Approximate angle of a point around the origin, 0 to 360.
f32 crazyCogs_PosAngleGet(f32 x, f32 z) {
    s32 quadrant = 0;
    f32 angle = 0.0f;
    f32 ax;
    f32 az;

    if (x >= 0.0f) {
        quadrant |= 1;
    } else {
        quadrant |= 2;
    }
    if (z < 0.0f) {
        quadrant |= 4;
    } else {
        quadrant |= 8;
    }
    ax = x;
    if (ax < 0.0f) {
        ax = -ax;
    }
    az = z;
    if (az < 0.0f) {
        az = -az;
    }
    switch (quadrant) {
        case 5:
            if (x == 0.0f) {
                return 0.0f;
            }
            angle = 90.0f / (ax + az) * ax;
            break;
        case 9:
            if (x == 0.0f) {
                return 180.0f;
            }
            if (z == 0.0f) {
                return 90.0f;
            }
            angle = 90.0f / (ax + az) * az + 90.0f;
            break;
        case 10:
            if (x == 0.0f) {
                return 270.0f;
            }
            angle = 90.0f / (ax + az) * ax + 180.0f;
            break;
        case 6:
            angle = 90.0f / (ax + az) * az + 270.0f;
            break;
    }
    return angle;
}

// Start a motion.
void crazyCogs_MotionSet(omObjData *obj, u16 motion, s16 attr) {
    if (motion < 10) {
        Hu3DMotionCopy(obj->model[0], obj->motion[motion]);
        Hu3DMotionAttrChange(obj->model[0], attr, attr);
    }
}

// Play part of a motion.
void crazyCogs_MotionSetRange(omObjData *obj, u16 motion, s16 start, s16 end, s16 attr) {
    if (motion < 10) {
        Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[motion]].unk02, start, end, attr);
    }
}

// Turn an angle 6 degrees toward 0.
f32 crazyCogs_AngleStepToZero(f32 angle) {
    f32 delta;

    if ((angle > 5.0f) & (angle < 355.0f)) {
        if (angle < 180.0f) {
            delta = -6.0f;
        } else {
            delta = 6.0f;
        }
        angle = crazyCogs_AngleAdd(angle, delta);
    } else {
        angle = 0.0f;
    }
    return angle;
}

const char crazyCogs_GearSfxText[] = { 142, 149, 142, 212, 9, 0, 0, 0 };

const char crazyCogs_SwitchSfxText[] = { 131, 88, 131, 67, 131, 98, 131, 96, 9, 0, 0, 0 };

const char crazyCogs_FootstepSfxText[] = { 145, 171, 137, 185, 9, 0, 0, 0 };

const char crazyCogs_BillSfxText[] = { 131, 76, 131, 137, 129, 91, 151, 142, 137, 186, 9, 0 };

const char crazyCogs_ExplosionSfxText[] = { 148, 154, 148, 173, 9, 0, 0, 0 };

extern const char crazyCogs_GearSfxText[];
extern const char crazyCogs_SwitchSfxText[];
extern const char crazyCogs_FootstepSfxText[];
extern const char crazyCogs_BillSfxText[];
extern const char crazyCogs_ExplosionSfxText[];

// Print the kind (gear, switch, footstep, Bullet Bill, explosion) and channel of a sound.
void crazyCogs_DebugSfxPrint(s16 ch, s16 type) {
    switch (type) {
        case 0:
            osSyncPrintf(crazyCogs_GearSfxText);
            break;
        case 1:
            osSyncPrintf(crazyCogs_SwitchSfxText);
            break;
        case 2:
            osSyncPrintf(crazyCogs_FootstepSfxText);
            break;
        case 3:
            osSyncPrintf(crazyCogs_BillSfxText);
            break;
        case 4:
            osSyncPrintf(crazyCogs_ExplosionSfxText);
            break;
    }
    osSyncPrintf("ch=%d\n", ch);
}

// Does nothing.
void crazyCogs_BackgroundUpdate(void) {
}

// Create the background picture and the player camera settings.
void crazyCogs_BackgroundCreate(omObjData *obj) {
    CrazyCogsBgWork *work;

    crazyCogs_BgX = 160.0f;
    crazyCogs_BgY = 120.0f;
    crazyCogs_BgSprFile = espFileLoad(0x260000);
    crazyCogs_BgSprSlot = InitEspriteSlot(crazyCogs_BgSprFile, 0, 0);
    espAttrSet(crazyCogs_BgSprSlot, 0x5000);
    espPosSet(crazyCogs_BgSprSlot, crazyCogs_BgX, crazyCogs_BgY);
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = obj;
    work = HuMemAllocTag(sizeof(CrazyCogsBgWork), 31000);
    obj->data = work;
    memset(work, 0, sizeof(CrazyCogsBgWork));
    work->unk03 = 1;
    work->unk04 = 0;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, 10.0f);
    MgObjCircleInSet(D_800EC1C0_minigame[0], 0.0f, 360.0f);
    obj->model[0] = -1;
    obj->func = (void (*)(omObjData *))crazyCogs_BackgroundUpdate;
}

// Add the background object.
void crazyCogs_BackgroundAdd(void) {
    crazyCogs_ObjSlots[0].obj = omAddObj(500, 1, 0, -1, crazyCogs_BackgroundCreate);
}

// Shake a floor part for a moment after a Bullet Bill lands near it.
void crazyCogs_FloorPartUpdate(omObjData *obj) {
    s8 id = obj->work[0];
    CrazyCogsObjView *slot = &crazyCogs_FloorPartSlots[id];

    if (crazyCogs_FloorShakeFlags[id] != 0) {
        if (slot->active & 1) {
            obj->trans.y = 10.0f;
        } else {
            obj->trans.y = 0.0f;
        }
        if (++slot->active >= 20) {
            slot->active = 0;
            crazyCogs_FloorShakeFlags[id] = 0;
        }
    }
}

// Load one of the four floor parts.
void crazyCogs_FloorPartCreate(omObjData *obj) {
    s8 id = obj->work[0];

    obj->model[0] = ModelRead3(crazyCogs_FloorPartFileTbl[id] | 0x260000, 0xB9);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 1);
    crazyCogs_FloorShakeFlags[id] = 0;
    obj->func = crazyCogs_FloorPartUpdate;
}

// Add the four floor part objects.
void crazyCogs_FloorPartsAdd(void) {
    s8 i;
    CrazyCogsObjView *slot;
    omObjData *obj;

    for (i = 0; i < 4; i++) {
        slot = &crazyCogs_FloorPartSlots[i];
        obj = omAddObj(0x6A4, 1, 0, -1, crazyCogs_FloorPartCreate);
        slot->obj = obj;
        obj->work[0] = i;
    }
}

// Turn the center gear in the direction the switch asks for.
void crazyCogs_CenterGearUpdate(omObjData *obj) {
    switch (crazyCogs_GearDir) {
        case 1:
            obj->rot.y = crazyCogs_AngleAdd(obj->rot.y, -3.3f);
            break;
        case 2:
            obj->rot.y = crazyCogs_AngleAdd(obj->rot.y, 3.3f);
            break;
        case 0:
            break;
    }
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
}

// Load the center gear and set the other two gears' speeds.
void crazyCogs_CenterGearCreate(omObjData *obj) {
    obj->model[0] = ModelRead3(0x260002, 0xB9);
    obj->model[1] = ModelRead3(0x260005, 0xB9);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    obj->func = crazyCogs_CenterGearUpdate;
    crazyCogs_RightGearSpeed = 4.4f;
    crazyCogs_BackGearSpeed = 6.6000004f;
}

// Add the center gear.
void crazyCogs_CenterGearAdd(void) {
    crazyCogs_CenterGearObj = omAddObj(1000, 2, 0, -1, crazyCogs_CenterGearCreate);
}

// Turn the right gear, against the center gear.
void crazyCogs_RightGearUpdate(omObjData *obj) {
    switch (crazyCogs_GearDir) {
        case 1:
            obj->rot.y = crazyCogs_AngleAdd(obj->rot.y, crazyCogs_RightGearSpeed);
            break;
        case 2:
            obj->rot.y = crazyCogs_AngleAdd(obj->rot.y, -crazyCogs_RightGearSpeed);
            break;
        case 0:
            break;
    }
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
}

// Load the right gear.
void crazyCogs_RightGearCreate(omObjData *obj) {
    obj->model[0] = ModelRead3(0x260003, 0xB9);
    obj->model[1] = ModelRead3(0x260006, 0xB9);
    obj->trans.x = 580.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -450.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    obj->func = crazyCogs_RightGearUpdate;
}

// Add the right gear.
void crazyCogs_RightGearAdd(void) {
    crazyCogs_RightGearObj = omAddObj(1100, 2, 0, -1, crazyCogs_RightGearCreate);
}

// Turn the back gear, with the center gear.
void crazyCogs_BackGearUpdate(omObjData *obj) {
    switch (crazyCogs_GearDir) {
        case 1:
            obj->rot.y = crazyCogs_AngleAdd(obj->rot.y, -crazyCogs_BackGearSpeed);
            break;
        case 2:
            obj->rot.y = crazyCogs_AngleAdd(obj->rot.y, crazyCogs_BackGearSpeed);
            break;
        case 0:
            break;
    }
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
}

// Load the back gear.
void crazyCogs_BackGearCreate(omObjData *obj) {
    obj->model[0] = ModelRead3(0x260004, 0xB9);
    obj->model[1] = ModelRead3(0x260007, 0xB9);
    obj->trans.x = 185.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -800.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    obj->func = crazyCogs_BackGearUpdate;
}

// Add the back gear.
void crazyCogs_BackGearAdd(void) {
    crazyCogs_BackGearObj = omAddObj(1200, 2, 0, -1, crazyCogs_BackGearCreate);
}

// Computer solo player: set the switch and pick the next delay.
void crazyCogs_CpuSwitchSet(s8 dir) {
    crazyCogs_GearDir = dir;
    crazyCogs_CpuSwitchTimer = 0;
    crazyCogs_CpuSwitchDelay = crazyCogs_RandMod(5) + 10;
}

// Computer solo player: turn the gear until the chosen player is under the next Bullet Bill.
void crazyCogs_CpuTrackTarget(omObjData *obj) {
    CrazyCogsObj *cog = &crazyCogs_ObjSlots[crazyCogs_CpuBillQueueTbl[crazyCogs_CpuQueueReadNo] + 8];
    CrazyCogsObj *ai = &crazyCogs_ObjSlots[4];
    CrazyCogsObj *player;
    s16 diff;
    f32 cogAngle;
    f32 playerAngle;

    if (cog->vars[BILL_FLYING] == 0) {
        ai->vars[SOLO_COM_TIMER] = 0;
        ai->vars[SOLO_COM_LIMIT] = 0;
        ai->vars[SOLO_COM_DIR] = 0;
        ai->vars[SOLO_COM_CHOICE] = 0;
        crazyCogs_CpuMode = 0;
        crazyCogs_CpuQueueReadNo++;
        return;
    }
    player = &crazyCogs_ObjSlots[crazyCogs_CpuTargetSlot];
    if (player->vars[PLAYER_BLOWN_AWAY] != 0) {
        crazyCogs_CpuMode = 1;
        return;
    }
    cogAngle = crazyCogs_PosAngleGet(cog->obj->trans.x, cog->obj->trans.z);
    playerAngle = crazyCogs_PosAngleGet(player->obj->trans.x, player->obj->trans.z);
    diff = COGS_ABS(cogAngle - playerAngle);
    if (diff < 5 || diff > 355) {
        crazyCogs_GearDir = 0;
        return;
    }
    if (crazyCogs_CpuSwitchTimer > crazyCogs_CpuSwitchDelay) {
        if (cogAngle - playerAngle >= 0.0f) {
            if (COGS_ABS(cogAngle - playerAngle) >= 180.0f) {
                crazyCogs_CpuSwitchSet(2);
            } else {
                crazyCogs_CpuSwitchSet(1);
            }
        } else {
            if (COGS_ABS(cogAngle - playerAngle) >= 180.0f) {
                crazyCogs_CpuSwitchSet(1);
            } else {
                crazyCogs_CpuSwitchSet(2);
            }
        }
    } else {
        crazyCogs_CpuSwitchTimer++;
    }
}

// Computer solo player: look for a player who is about in line with the next noted Bullet Bill, to
// carry them into it. Until there is one, sometimes keep the gear turning.
void crazyCogs_CpuFindTarget(omObjData *obj) {
    CrazyCogsObj *cog = &crazyCogs_ObjSlots[crazyCogs_CpuBillQueueTbl[crazyCogs_CpuQueueReadNo] + 8];
    CrazyCogsObj *ai = &crazyCogs_ObjSlots[4];
    CrazyCogsObj *player;
    s16 diff;
    s16 i;
    f32 cogAngle;
    f32 angle;

    if (cog->vars[BILL_FLYING] == 0) {
        ai->vars[SOLO_COM_TIMER] = 0;
        ai->vars[SOLO_COM_LIMIT] = 0;
        ai->vars[SOLO_COM_DIR] = 0;
        ai->vars[SOLO_COM_CHOICE] = 0;
        crazyCogs_CpuMode = 0;
        crazyCogs_CpuQueueReadNo++;
        return;
    }
    cogAngle = crazyCogs_PosAngleGet(cog->obj->trans.x, cog->obj->trans.z);
    for (i = 0; i < 3; i++) {
        player = &crazyCogs_ObjSlots[i + 5];
        if (player->vars[PLAYER_BLOWN_AWAY] == 0) {
            angle = crazyCogs_PosAngleGet(player->obj->trans.x, player->obj->trans.z);
            diff = COGS_ABS(cogAngle - angle);
            if (diff < 20 || diff > 340) {
                ai->vars[SOLO_COM_CHOICE] = 0;
                crazyCogs_CpuTargetSlot = i + 5;
                crazyCogs_CpuMode = 2;
                return;
            }
        }
    }
    if (crazyCogs_CpuSwitchTimer > crazyCogs_CpuSwitchDelay) {
        switch (ai->vars[SOLO_COM_CHOICE]) {
            case 0:
                ai->vars[SOLO_COM_CHOICE] = crazyCogs_RandMod(2);
                break;
            case 1:
                crazyCogs_CpuSwitchSet(1);
                break;
            case 2:
                crazyCogs_CpuSwitchSet(2);
                break;
        }
    } else {
        crazyCogs_CpuSwitchTimer++;
    }
}

// Computer solo player: turn the gear one way or the other at random. Once a Bill from above or
// from a side launcher has been noted, start looking for a target instead.
void crazyCogs_CpuRandomSwitch(omObjData *obj) {
    CrazyCogsObj *ai = &crazyCogs_SoloSlot;
    s8 cog = crazyCogs_CpuBillQueueTbl[crazyCogs_CpuQueueReadNo];

    switch (cog) {
        case -1:
            break;
        case 4:
        case 5:
        case 6:
            crazyCogs_CpuMode = 1;
            return;
    }
    if (++ai->vars[SOLO_COM_TIMER] >= ai->vars[SOLO_COM_LIMIT]) {
        ai->vars[SOLO_COM_TIMER] = 0;
        ai->vars[SOLO_COM_LIMIT] = crazyCogs_CpuSwitchTimeTbl[crazyCogs_RandMod(5)];
        ai->vars[SOLO_COM_DIR] = crazyCogs_RandMod(2);
    }
    if (crazyCogs_CpuSwitchTimer > crazyCogs_CpuSwitchDelay) {
        switch (ai->vars[SOLO_COM_DIR]) {
            case 0:
                crazyCogs_CpuSwitchSet(1);
                break;
            case 1:
                crazyCogs_CpuSwitchSet(2);
                break;
        }
    } else {
        crazyCogs_CpuSwitchTimer++;
    }
}

// Tilt the switch toward the chosen direction.
void crazyCogs_SwitchUpdate(omObjData *obj) {
    CrazyCogsObj *ai = &crazyCogs_ObjSlots[4];
    s16 frame;

    switch (crazyCogs_GearDir) {
        case 0:
            if (crazyCogs_SwitchTilt < 0) {
                crazyCogs_SwitchTilt += 5;
            }
            if (crazyCogs_SwitchTilt > 0) {
                crazyCogs_SwitchTilt -= 5;
            }
            if (ai->vars[SOLO_SOUND_DIR1] != 0 || ai->vars[SOLO_SOUND_DIR2] != 0) {
                HuAudFXStopId(0x323);
                ai->vars[SOLO_SOUND_DIR1] = ai->vars[SOLO_SOUND_DIR2] = 0;
            }
            break;
        case 1:
            if (crazyCogs_SwitchTilt < 30) {
                crazyCogs_SwitchTilt += 5;
            }
            if (ai->vars[SOLO_SOUND_DIR1] == 0) {
                HuAudFXPlay(0x322);
                HuAudFXPlayPlayerChecked(0x323, obj->work[0]);
                ai->vars[SOLO_SOUND_DIR1] = 1;
                ai->vars[SOLO_SOUND_DIR2] = 0;
            }
            break;
        case 2:
            if (crazyCogs_SwitchTilt > -30) {
                crazyCogs_SwitchTilt -= 5;
            }
            if (ai->vars[SOLO_SOUND_DIR2] == 0) {
                HuAudFXPlay(0x322);
                HuAudFXPlayPlayerChecked(0x323, obj->work[0]);
                ai->vars[SOLO_SOUND_DIR1] = 0;
                ai->vars[SOLO_SOUND_DIR2] = 1;
            }
            break;
    }
    frame = crazyCogs_SwitchTilt + 30;
    crazyCogs_MotionSetRange(obj, 0, frame, 1, 1);
    Hu3DMotionTimeSet(obj->model[1], frame);
    Hu3DModelPosSet(obj->model[2], crazyCogs_SwitchTilt * 2.5f + obj->trans.x, obj->trans.y, obj->trans.z + 40.0f);
}

// The solo player works the switch with the stick, or the computer does.
void crazyCogs_SoloUpdate(omObjData *obj) {
    s8 chr = GwPlayer[obj->work[0]].chr;

    switch (crazyCogs_State) {
        case 6:
            Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
            if (crazyCogs_ResultPose < 0) {
                crazyCogs_MotionSet(obj, 3, 0);
                CharVoicePlay((crazyCogs_VoiceBaseTbl[chr] << 16) | 0x30);
            }
            if (crazyCogs_ResultPose > 0) {
                crazyCogs_MotionSet(obj, 4, 0);
            }
            break;
        default:
            crazyCogs_SwitchUpdate(obj);
            break;
        case 2:
            crazyCogs_SwitchUpdate(obj);
            if (GwPlayer[obj->work[0]].stat & 1) {
                switch (crazyCogs_CpuMode) {
                    case 0:
                        crazyCogs_CpuRandomSwitch(obj);
                        break;
                    case 1:
                        crazyCogs_CpuFindTarget(obj);
                        break;
                    case 2:
                        crazyCogs_CpuTrackTarget(obj);
                        break;
                }
            } else {
                if ((D_800CBB6E_main[obj->work[3]] < 0 ? -D_800CBB6E_main[obj->work[3]] : D_800CBB6E_main[obj->work[3]]) < 15) {
                    crazyCogs_GearDir = 0;
                } else if (D_800CBB6E_main[obj->work[3]] > 30) {
                    crazyCogs_GearDir = 1;
                } else if (D_800CBB6E_main[obj->work[3]] < -30) {
                    crazyCogs_GearDir = 2;
                }
            }
            break;
    }
}

// Create the solo player with the switch.
void crazyCogs_SoloCreate(omObjData *obj) {
    u16 chr = GwPlayer[obj->work[0]].chr;

    obj->model[0] = ModelRead3(D_800A178C_main[chr][0] | D_800A178C_main[chr][1], 0x2B9);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0x3F));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0x30));
    MotionRead(obj, 4, HuCharDataIdGet(chr, crazyCogs_SoloWinMotionTbl[chr][0]));
    crazyCogs_MotionSet(obj, 0, 1);
    Hu3DMotionTimeSet(obj->model[0], 30.0f);
    Hu3DMotionSpeedSet(obj->model[0], 1.0f);
    Hu3DMotionTimeSet(obj->model[1], 30.0f);
    Hu3DMotionSpeedSet(obj->model[1], 1.0f);
    obj->model[1] = ModelRead3(0x260001, 0xD9);
    obj->model[2] = ModelRead(0, 0x14C9);
    Hu3DModelObjAllAttrChange(obj->model[2], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[2]);
    Hu3DModelDynamicFree(obj->model[2]);
    HuMtxTransF(HmfModelData[obj->model[2]].mtx, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    Hu3DModelCameraSet(obj->model[2], 1);
    obj->trans.x = -600.0f;
    obj->trans.y = 50.0f;
    obj->trans.z = -600.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    crazyCogs_CpuSwitchTimer = 20;
    crazyCogs_CpuSwitchDelay = 0;
    crazyCogs_CpuSoloLevel = GwPlayer[obj->work[0]].cpu_difficulty;
    crazyCogs_CpuUnusedRand = crazyCogs_RandMod(2);
    obj->work[3] = GwPlayer[obj->work[0]].pad;
    obj->func = crazyCogs_SoloUpdate;
}

// Add the object of the player who is alone.
void crazyCogs_SoloAdd(void) {
    omObjData *obj;
    u16 type;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    switch (i) {
        case 1:
            type = 1;
            break;
        case 2:
            type = 2;
            break;
        case 3:
            type = 3;
            break;
        case 0:
        default:
            type = 0;
            break;
    }
    obj = omAddObj(0x2BC, 3, 4, -1, crazyCogs_SoloCreate);
    obj->work[0] = type;
    crazyCogs_SoloSlot.obj = obj;
    crazyCogs_SoloPlayerNo = ((u8 *)obj->work)[3];
    crazyCogs_SoloChr = GwPlayer[obj->work[0]].chr;
}

// Does nothing.
void crazyCogs_IntroRiderUpdate(void) {
}

// Create a stand-in of a player, riding the center gear in the opening.
void crazyCogs_IntroRiderCreate(omObjData *obj) {
    CrazyCogsObj *slot = &crazyCogs_RiderSlots[obj->work[1]];
    u16 chr = GwPlayer[obj->work[0]].chr;
    f32 angle;

    obj->model[0] = ModelRead3(D_800A178C_main[chr][0] | D_800A178C_main[chr][1], 0x2B9);
    MotionRead(obj, 1, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 2));
    crazyCogs_MotionSet(obj, 1, 2);
    obj->model[1] = ModelRead(0, 0x14C9);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    angle = crazyCogs_AngleAdd(0.0f, slot->vars[RIDER_PLACE] * 120);
    obj->trans.x = sindf(angle) * 90.0f;
    obj->trans.y = 28.0f;
    obj->trans.z = cosdf(angle) * 90.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->func = (void (*)(omObjData *))crazyCogs_IntroRiderUpdate;
}

// Add the three stand-ins in random places.
void crazyCogs_IntroRidersAdd(void) {
    s8 order[3];
    s8 unused[3];
    CrazyCogsObj *slot;
    omObjData *obj;
    s8 *pick;
    u16 type;
    s32 j;
    s8 count;
    s8 k;
    s8 i;

    for (i = 0; i < 3; i++) {
        order[i] = i;
        unused[i] = 1;
    }
    type = 0;
    j = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group != 0) {
            switch (i) {
                case 0:
                    type = 0;
                    break;
                case 1:
                    type = 1;
                    break;
                case 2:
                    type = 2;
                    break;
                case 3:
                    type = 3;
                    break;
            }
            slot = &crazyCogs_RiderSlots[j];
            obj = omAddObj(800, 3, 3, -1, crazyCogs_IntroRiderCreate);
            obj->work[0] = type;
            slot->obj = obj;
            obj->work[1] = j;
            pick = &order[(s8)crazyCogs_RandMod(3 - j)];
            slot->vars[RIDER_PLACE] = *pick;
            unused[*pick] = 0;
            for (k = 0, count = 0; k < 3; k++) {
                if (unused[k]) {
                    order[count] = k;
                    count++;
                }
            }
            j++;
        }
    }
}

// Turn a point around the origin.
void crazyCogs_PosRotate(f32 *x, f32 *z, f32 delta) {
    f32 dist = sqrtf(*x * *x + *z * *z);
    f32 angle = crazyCogs_AngleAdd(atan2df(*x, *z), delta);

    *x = dist * sindf(angle);
    *z = dist * cosdf(angle);
}

// Play a player's footstep every 11 frames.
void crazyCogs_FootstepSfx(omObjData *obj) {
    CrazyCogsObj *slot = &crazyCogs_RiderSlots[obj->work[1]];

    if (obj->work[2] == 0) {
        if (slot->vars[RIDER_STEP_SOUND] != 0) {
            HuAudFXStop(slot->vars[RIDER_STEP_SOUND]);
        }
        slot->vars[RIDER_STEP_SOUND] = CharFXPlayPlayer(0x28, (s16)obj->work[0]);
    }
    obj->work[2] = (obj->work[2] + 1) % 11;
}

// Opening: the stand-ins walk on the turning gear, then the real players take their places and
// jump off. Steps 2, 3 and 6 are never reached.
void crazyCogs_IntroUpdate(omObjData *obj) {
    CrazyCogsObj *slot = &crazyCogs_ObjSlots[obj->work[1] + 5];
    CrazyCogsObj *rider = &crazyCogs_ObjSlots[obj->work[1] + 25];

    switch (slot->vars[PLAYER_STEP]) {
        case 0:
            if (++slot->vars[PLAYER_STEP_TIMER] == 20) {
                slot->vars[PLAYER_STEP] = 1;
                slot->vars[PLAYER_STEP_TIMER] = 0;
                crazyCogs_GearDir = 1;
                crazyCogs_MotionSet(rider->obj, 2, 2);
            }
            break;
        case 1:
            rider->obj->rot.y = crazyCogs_RiderRotTbl[rider->vars[RIDER_PLACE]];
            crazyCogs_FootstepSfx(obj);
            if (++slot->vars[PLAYER_STEP_TIMER] == 40) {
                slot->vars[PLAYER_STEP] = 4;
                slot->vars[PLAYER_STEP_TIMER] = 0;
                crazyCogs_GearDir = 2;
            }
            break;
        case 2:
            rider->obj->rot.y = crazyCogs_AngleAdd(crazyCogs_RiderRotTbl[rider->vars[RIDER_PLACE]], -180.0f);
            crazyCogs_FootstepSfx(obj);
            if (++slot->vars[PLAYER_STEP_TIMER] == 40) {
                slot->vars[PLAYER_STEP]++;
                slot->vars[PLAYER_STEP_TIMER] = 0;
                crazyCogs_GearDir = 1;
            }
            break;
        case 3:
            rider->obj->rot.y = crazyCogs_RiderRotTbl[rider->vars[RIDER_PLACE]];
            crazyCogs_FootstepSfx(obj);
            if (++slot->vars[PLAYER_STEP_TIMER] == 30) {
                slot->vars[PLAYER_STEP]++;
                slot->vars[PLAYER_STEP_TIMER] = 0;
                crazyCogs_GearDir = 2;
            }
            break;
        case 4:
            rider->obj->rot.y = crazyCogs_AngleAdd(crazyCogs_RiderRotTbl[rider->vars[RIDER_PLACE]], -180.0f);
            crazyCogs_FootstepSfx(obj);
            if (++slot->vars[PLAYER_STEP_TIMER] == 30) {
                slot->vars[PLAYER_STEP]++;
                slot->vars[PLAYER_STEP_TIMER] = 0;
                crazyCogs_GearDir = 0;
                obj->trans.x = rider->obj->trans.x;
                obj->trans.y = rider->obj->trans.y;
                obj->trans.z = rider->obj->trans.z;
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                Hu3DModelAttrChange(obj->model[1], 4, 0);
                Hu3DModelAttrChange(rider->obj->model[0], 4, 4);
                Hu3DModelAttrChange(rider->obj->model[1], 4, 4);
            }
            break;
        case 5:
            switch (rider->vars[RIDER_PLACE]) {
                case 0:
                    D_800D20A1_main[obj->work[3]] = -67;
                    break;
                case 1:
                    D_800CBB6E_main[obj->work[3]] = 60;
                    D_800D20A1_main[obj->work[3]] = 30;
                    break;
                case 2:
                    D_800CBB6E_main[obj->work[3]] = -60;
                    D_800D20A1_main[obj->work[3]] = 30;
                    break;
            }
            if (++slot->vars[PLAYER_STEP_TIMER] == 18) {
                slot->vars[PLAYER_STEP] = 0;
                crazyCogs_IntroDone = 1;
            }
            break;
        case 6:
            if (++slot->vars[PLAYER_STEP_TIMER] == 30) {
                slot->vars[PLAYER_STEP] = 0;
                crazyCogs_IntroDone = 1;
            }
            break;
    }
}

// A player hit by a Bullet Bill spins away in an arc.
void crazyCogs_PlayerBlownAway(omObjData *obj) {
    CrazyCogsObj *slot = &crazyCogs_PlayerSlots[obj->work[1]];

    switch (slot->vars[PLAYER_STEP]) {
        case 0:
            if (slot->vars[PLAYER_BLOWN_SIDE] != 0) {
                slot->startPos.x = obj->trans.x + 650.0f;
                slot->fvars[PLAYER_ARC_SPEED] = -5.0f;
                slot->fvars[PLAYER_ARC_ANGLE] = 180.0f;
            } else {
                slot->startPos.x = obj->trans.x - 650.0f;
                slot->fvars[PLAYER_ARC_SPEED] = 5.0f;
                slot->fvars[PLAYER_ARC_ANGLE] = 0.0f;
            }
            slot->startPos.y = obj->trans.y;
            slot->vars[PLAYER_STEP]++;
            MgPlayerMotionSet(obj, 0x12);
            HmfModelData[obj->model[0]].unk40 = 0.0f;
            HmfModelData[obj->model[0]].unk44 = 0.0f;
            crazyCogs_ComPadClear(obj->work[1]);
            MgPlayerMain(obj);
            HuAudFXStop((s16)(obj->work[3] * 2 + 2));
            HuAudFXPlayPlayerChecked(0x325, obj->work[0]);
            CharFXPlayPlayer(0x286, obj->work[0]);
            crazyCogs_BlownAwayTimers[obj->work[1]] = 0;
        case 1:
            slot->fvars[PLAYER_ARC_ANGLE] = crazyCogs_AngleAdd(slot->fvars[PLAYER_ARC_ANGLE], slot->fvars[PLAYER_ARC_SPEED]);
            obj->trans.x = cosdf(slot->fvars[PLAYER_ARC_ANGLE]) * 650.0f + slot->startPos.x;
            obj->trans.y = sindf(slot->fvars[PLAYER_ARC_ANGLE]) * 590.0f + slot->startPos.y;
            obj->rot.y = crazyCogs_AngleAdd(obj->rot.y, 33.0f);
            obj->rot.x = crazyCogs_AngleAdd(obj->rot.x, 33.0f);
            crazyCogs_BlownAwayTimers[obj->work[1]]++;
            if (obj->trans.y < 0.0f) {
                slot->vars[PLAYER_STEP]++;
            }
            break;
        case 2:
            return;
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, crazyCogs_FloorHeightGet(obj), obj->trans.z);
}

// Computer player on the gears: walk in a random direction that changes now and then, and head
// for the middle when a Bullet Bill comes within the dodge distance (0 at the lowest level).
void crazyCogs_CpuStick(omObjData *obj) {
    s8 *stick = crazyCogs_CpuStickWork[obj->work[1]];
    CrazyCogsObj *slot = &crazyCogs_PlayerSlots[obj->work[1]];
    CrazyCogsObjView *cog;
    omObjData *other;
    s16 i;

    if (++stick[0] >= stick[1]) {
        stick[0] = 0;
        stick[1] = crazyCogs_RandMod(30) + 10;
        stick[2] = crazyCogs_RandMod(20) + 30;
        if (crazyCogs_RandMod(2) == 1) {
            stick[2] *= 1;
        } else {
            stick[2] = -stick[2];
        }
        slot->vars[PLAYER_DODGING] = 0;
    }
    if (++stick[3] >= stick[4]) {
        stick[3] = 0;
        stick[4] = crazyCogs_RandMod(30) + 10;
        stick[5] = crazyCogs_RandMod(20) + 30;
        if (crazyCogs_RandMod(2) == 1) {
            stick[5] *= 1;
        } else {
            stick[5] = -stick[5];
        }
        slot->vars[PLAYER_DODGING] = 0;
    }
    if (slot->vars[PLAYER_DODGING] == 0 && slot->vars[PLAYER_DODGE_DIST] != 0) {
        for (i = 0; i < 7; i++) {
            cog = &crazyCogs_BillSlots[i];
            if (cog->active != 0) {
                other = cog->obj;
                if (slot->vars[PLAYER_DODGE_DIST] + other->trans.x > obj->trans.x && other->trans.x - slot->vars[PLAYER_DODGE_DIST] < obj->trans.x && slot->vars[PLAYER_DODGE_DIST] + other->trans.z > obj->trans.z && other->trans.z - slot->vars[PLAYER_DODGE_DIST] < obj->trans.z) {
                    if (obj->trans.x >= 0.0f && obj->trans.z < 0.0f) {
                        stick[2] = -40;
                        stick[5] = -40;
                    } else if (obj->trans.x >= 0.0f && obj->trans.z >= 0.0f) {
                        stick[2] = -40;
                        stick[5] = 40;
                    } else if (obj->trans.x < 0.0f && obj->trans.z >= 0.0f) {
                        stick[2] = 40;
                        stick[5] = 40;
                    } else if (obj->trans.x < 0.0f && obj->trans.z < 0.0f) {
                        stick[2] = 40;
                        stick[5] = -40;
                    }
                    stick[0] = stick[3] = 0;
                    stick[1] = stick[4] = 17;
                    slot->vars[PLAYER_DODGING] = 1;
                }
            }
        }
    }
    D_800CBB6E_main[obj->work[3]] = stick[2];
    D_800D20A1_main[obj->work[3]] = stick[5];
}

// Carry a player around with the center gear and move them.
void crazyCogs_PlayerUpdate(omObjData *obj) {
    CrazyCogsObj *slot = &crazyCogs_PlayerSlots[obj->work[1]];
    func_800E1BA8_minigame_ObjData *data = obj->data;

    if (slot->vars[PLAYER_BLOWN_AWAY] != 0) {
        crazyCogs_PlayerBlownAway(obj);
        return;
    }
    if (((s8 *)crazyCogs_RumbleFlags)[obj->work[0]] != 0) {
        if (!(GwPlayer[obj->work[0]].stat & 1)) {
            omVibrate((s16)obj->work[0], 10, 0, 10);
        }
        crazyCogs_RumbleFlags[obj->work[0]] = 0;
    }
    if (crazyCogs_State != 2) {
        crazyCogs_ComPadClear(obj->work[0]);
        if (crazyCogs_State == 0) {
            crazyCogs_IntroUpdate(obj);
        }
        if (crazyCogs_State == 3) {
            data->unk3C = 0;
            data->unk40 = 0;
        }
        if (crazyCogs_ResultPose > 0) {
            MgPlayerMotionSet(obj, 0xD);
            CharVoicePlay((crazyCogs_VoiceBaseTbl[GwPlayer[obj->work[0]].chr] << 0x10) | 0x30);
        }
    } else {
        if (GwPlayer[obj->work[0]].stat & 1) {
            crazyCogs_CpuStick(obj);
        }
        switch (crazyCogs_GearDir) {
            case 0:
                break;
            case 1:
                crazyCogs_PosRotate(&obj->trans.x, &obj->trans.z, -3.3f);
                if (COGS_IABS(D_800CBB6E_main[obj->work[3]]) < 20 && COGS_IABS(D_800D20A1_main[obj->work[3]]) < 20) {
                    data->unk3C = crazyCogs_AngleAdd(data->unk3C, -3.3f);
                }
                break;
            case 2:
                crazyCogs_PosRotate(&obj->trans.x, &obj->trans.z, 3.3f);
                if (COGS_IABS(D_800CBB6E_main[obj->work[3]]) < 20 && COGS_IABS(D_800D20A1_main[obj->work[3]]) < 20) {
                    data->unk3C = crazyCogs_AngleAdd(data->unk3C, 3.3f);
                }
                break;
        }
    }
    MgPlayerMain(obj);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
}

typedef struct CrazyCogsObjData {
    /* 0x00 */ char unk00[0xEC];
    /* 0xEC */ s32 unkEC;
} CrazyCogsObjData;
extern s32 D_800A178C_main[][6];
extern s32 D_800EBE24_minigame;
extern s8 crazyCogs_CpuStickWork[][6];
void crazyCogs_PlayerUpdate(omObjData *);

// Create one of the three players on the gears.
void crazyCogs_PlayerCreate(omObjData *obj) {
    s8 *flags;
    CrazyCogsObj *slot;
    s32 m0;
    s32 m1;
    u16 chr;

    flags = crazyCogs_CpuStickWork[obj->work[1]];
    slot = &crazyCogs_PlayerSlots[obj->work[1]];
    chr = GwPlayer[obj->work[0]].chr;
    m0 = D_800A178C_main[chr][0];
    m1 = D_800A178C_main[chr][1];
    MgPhysicsInit();
    MgPlayerCreate(obj, m0, m1, (u16)obj->work[0], 0x299, 0x289);
    ((CrazyCogsObjData *)obj->data)->unkEC = 0;
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelAttrChange(obj->model[1], 0x60, 0x20);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    obj->model[3] = ModelRead3(3, 0x2BD);
    obj->model[4] = ModelRead3(4, 0x2BD);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 1, HuCharDataIdGet(chr, 1), 1, 0);
    MgPlayerMotionRegisterData(obj, 2, HuCharDataIdGet(chr, 2), 1, 0);
    MgPlayerMotionRegisterData(obj, 0x12, HuCharDataIdGet(chr, 0xF), 2, 0);
    MgPlayerMotionRegister(obj, 3, HuCharDataIdGet(chr, 0x1D), 1, 0);
    MgPlayerMotionRegister(obj, 4, HuCharDataIdGet(chr, 0x1E), 1, 0);
    MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x30), 1, 0x78);
    MgPlayerMotionSet(obj, 0);
    D_800EBE24_minigame = 1;
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    Hu3DModelCameraSet(obj->model[3], 1);
    Hu3DModelCameraSet(obj->model[4], 1);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->trans.x = 700.0f;
    obj->trans.y = 28.0f;
    obj->trans.z = 700.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    flags[0] = flags[1] = flags[2] = 0;
    flags[3] = flags[4] = flags[5] = 0;
    switch (GwPlayer[obj->work[0]].cpu_difficulty) {
        case 0:
            slot->vars[PLAYER_DODGE_DIST] = 0;
            break;
        case 1:
            slot->vars[PLAYER_DODGE_DIST] = 0x21;
            break;
        case 2:
            slot->vars[PLAYER_DODGE_DIST] = 0x42;
            break;
        case 3:
            slot->vars[PLAYER_DODGE_DIST] = 0x64;
            break;
    }
    obj->work[3] = GwPlayer[obj->work[0]].pad;
    obj->work[2] = 0;
    obj->func = crazyCogs_PlayerUpdate;
}

extern omObjData *D_800EC598_minigame[];
extern u8 crazyCogs_TeamChrs[];
extern u8 crazyCogs_TeamPlayerNos[];

// Add the objects of the three players.
void crazyCogs_PlayersAdd(void) {
    s16 k = 0;
    u16 type = 0;
    s32 j = 0;
    s16 i;
    CrazyCogsObj *slot;
    omObjData *obj;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group != 0) {
            switch (i) {
                case 0:
                    type = 0;
                    break;
                case 1:
                    type = 1;
                    break;
                case 2:
                    type = 2;
                    break;
                case 3:
                    type = 3;
                    break;
            }
            slot = &crazyCogs_PlayerSlots[j];
            obj = omAddObj(900, 9, 60, -1, crazyCogs_PlayerCreate);
            obj->work[0] = type;
            slot->obj = obj;
            obj->work[1] = j;
            j++;
            D_800EC598_minigame[(u16)D_800EC280_minigame] = obj;
            D_800EC280_minigame++;
            crazyCogs_TeamChrs[k] = GwPlayer[obj->work[0]].chr;
            crazyCogs_TeamPlayerNos[k] = obj->work[0];
            k++;
        }
    }
}

// Does nothing.
void crazyCogs_ExplosionUpdate(void) {
}

// Load an explosion, out of sight.
void crazyCogs_ExplosionCreate(omObjData *obj) {
    obj->model[0] = ModelRead(0x260008, 0x89);
    Hu3DModelObjAllAttrChange(obj->model[0], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    HuMtxTransF(HmfModelData[obj->model[0]].mtx, 0.0f, 0.0f, 0.0f);
    obj->trans.x = obj->trans.z = obj->trans.y = 1000.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->scale.x = obj->scale.y = obj->scale.z = 2.0f;
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    obj->rot.x = 290.0f;
    obj->rot.y = obj->rot.z = 0.0f;
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DMotionSpeedSet(obj->model[0], 2.0f);
    Hu3DModelCameraSet(obj->model[0], 1);
    obj->func = (void (*)(omObjData *))crazyCogs_ExplosionUpdate;
}

// Add the five explosion objects.
void crazyCogs_ExplosionsAdd(void) {
    s8 i;
    CrazyCogsObjView *slot;
    omObjData *obj;

    for (i = 0; i < 5; i++) {
        slot = &crazyCogs_ExplosionSlots[i];
        obj = omAddObj(0x5DC, 1, 1, -1, crazyCogs_ExplosionCreate);
        slot->obj = obj;
        obj->work[0] = i;
    }
}

// Explode at an object's position.
void crazyCogs_ExplosionStart(omObjData *src) {
    omObjData *obj = crazyCogs_ExplosionSlots[crazyCogs_ExplosionNo].obj;

    HuAudFXPlay(0x321);
    obj->trans.x = src->trans.x;
    obj->trans.y = crazyCogs_FloorHeightGet(src) + src->trans.y + 70.0f;
    obj->trans.z = src->trans.z + 70.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DMotionTimeSet(obj->model[0], 0.0f);
    crazyCogs_ExplosionNo = (crazyCogs_ExplosionNo + 1) % 5;
}

// Hide a Bullet Bill, shake the floor where it came down and give it a new random starting point.
void crazyCogs_BillReset(omObjData *obj) {
    CrazyCogsObj *slot = &crazyCogs_ObjSlots[obj->work[0] + 8];
    s32 ofs;

    if (obj->work[0] < 7) {
        if (obj->trans.x > 0.0f) {
            if (obj->trans.z > -50.0f) {
                crazyCogs_FloorShakeFlags[3] = 1;
            } else {
                crazyCogs_FloorShakeFlags[1] = 1;
            }
        } else {
            if (obj->trans.z > -50.0f) {
                crazyCogs_FloorShakeFlags[2] = 1;
            } else {
                crazyCogs_FloorShakeFlags[0] = 1;
            }
        }
    }
    obj->trans.x = slot->startPos.x;
    obj->trans.y = slot->startPos.y;
    if (obj->work[0] == 9) {
        slot->fvars[BILL_SPEED_X] = crazyCogs_RandMod(5);
        if (crazyCogs_RandMod(2)) {
            slot->fvars[BILL_SPEED_X] = 0.0f - slot->fvars[BILL_SPEED_X];
        }
        obj->trans.z = -1300.0f;
    } else {
        obj->trans.x = slot->startPos.x;
        obj->trans.z = 0.0f;
    }
    crazyCogs_ShadowScales[obj->work[0]] = 0.1f;
    slot->vars[BILL_FLYING] = 0;
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    // Only the first and last branches can run: the second test is covered by the first, and a
    // number cannot be both 7 and 8. So Bills 4 to 8 get no random offset.
    if (obj->work[0] < 4) {
        ofs = crazyCogs_RandMod(54);
        ofs = ofs * 10 + crazyCogs_RandMod(100);
        if (crazyCogs_RandMod(2)) {
            obj->trans.x += ofs;
        } else {
            obj->trans.x -= ofs;
        }
    } else if ((obj->work[0] < 3) & (obj->work[0] < 7)) {
        ofs = crazyCogs_RandMod(20);
        ofs = ofs * 10 + crazyCogs_RandMod(100);
        if (crazyCogs_RandMod(2)) {
            obj->trans.x += ofs;
        } else {
            obj->trans.x -= ofs;
        }
        ofs = crazyCogs_RandMod(20);
        ofs = ofs * 10 + crazyCogs_RandMod(100);
        if (crazyCogs_RandMod(2)) {
            obj->trans.z += ofs;
        } else {
            obj->trans.z -= ofs;
        }
    } else if ((obj->work[0] == 7) & (obj->work[0] == 8)) {
        ofs = crazyCogs_RandMod(20);
        ofs = ofs * 10 + crazyCogs_RandMod(100);
        if (obj->work[0] == 7) {
            obj->trans.x -= ofs;
        } else {
            obj->trans.x += ofs;
        }
        ofs = crazyCogs_RandMod(30) * 10;
        if (crazyCogs_RandMod(3)) {
            obj->trans.z += (f32)ofs + (f32)crazyCogs_RandMod(200);
        } else {
            obj->trans.z -= ofs;
        }
    } else if (obj->work[0] == 9) {
        ofs = crazyCogs_RandMod(150);
        if (crazyCogs_RandMod(2)) {
            obj->trans.x -= ofs;
        } else {
            obj->trans.x += ofs;
        }
        ofs = crazyCogs_RandMod(150);
        if (crazyCogs_RandMod(2)) {
            obj->trans.z += ofs;
        } else {
            obj->trans.z -= ofs;
        }
    }
}

// Hit one of the players a Bullet Bill has reached.
void crazyCogs_BillHitCheck(omObjData *obj) {
    s16 hits[4];
    CrazyCogsObj *slot;
    func_800E1BA8_minigame_ObjData *data;
    f32 dx;
    f32 dz;
    s16 count;
    s16 i;

    if (crazyCogs_State == 2) {
        count = 0;
        for (i = 0; i < 3; i++) {
            slot = &crazyCogs_PlayerSlots[i];
            data = slot->obj->data;
            if (slot->vars[PLAYER_BLOWN_AWAY] == 0 && obj->trans.y <= data->unk34) {
                dx = obj->trans.x - slot->obj->trans.x;
                dz = obj->trans.z - slot->obj->trans.z;
                if (sqrtf(dx * dx + dz * dz) < data->unk48 + 40.0f) {
                    hits[count] = slot->obj->work[1];
                    count++;
                }
            }
        }
        if (count != 0) {
            slot = &crazyCogs_PlayerSlots[hits[(s16)crazyCogs_RandMod(count)]];
            crazyCogs_ExplosionStart(obj);
            if (!(GwPlayer[slot->obj->work[0]].stat & 1)) {
                omVibrate(slot->obj->work[0], 20, 0, 20);
            }
            crazyCogs_BillReset(obj);
            slot->vars[PLAYER_BLOWN_AWAY] = 1;
            crazyCogs_BlownAwayNum++;
            switch (obj->work[0]) {
                case 0:
                case 1:
                    slot->vars[PLAYER_BLOWN_SIDE] = 1;
                    break;
                case 2:
                case 3:
                    slot->vars[PLAYER_BLOWN_SIDE] = 0;
                    break;
                default:
                    if (obj->trans.x > slot->obj->trans.x) {
                        slot->vars[PLAYER_BLOWN_SIDE] = 0;
                    } else {
                        slot->vars[PLAYER_BLOWN_SIDE] = 1;
                    }
                    break;
            }
        }
    }
}

// Whether a Bullet Bill has left the area it may wander in.
s8 crazyCogs_BillOutOfArea(omObjData *obj) {
    switch (obj->work[0]) {
        case 4:
        case 5:
        case 6:
            if (obj->trans.x > -600.0f && obj->trans.x < 600.0f && obj->trans.z > -350.0f && obj->trans.z < 600.0f) {
                return FALSE;
            }
            if (obj->trans.x > -350.0f && obj->trans.x < 600.0f && obj->trans.z > -600.0f && obj->trans.z < -350.0f) {
                return FALSE;
            }
            return TRUE;
        case 0:
        case 1:
        case 2:
        case 3:
            if (obj->trans.z > -350.0f && obj->trans.z < 500.0f) {
                return FALSE;
            }
            return TRUE;
    }
    return TRUE;
}

// Drift a falling Bullet Bill sideways at random.
void crazyCogs_BillWander(omObjData *obj, s32 unused) {
    CrazyCogsDrift *wobble;

    if (obj->work[0] >= 7) {
        return;
    }
    wobble = crazyCogs_BillDrift[obj->work[0]];
    if (crazyCogs_BillOutOfArea(obj)) {
        wobble[0].time = 0;
        wobble[0].dir *= -1;
        wobble[1].time = 0;
        wobble[1].dir *= -1;
    } else {
        if (++wobble[0].time >= wobble[0].timeMax) {
            wobble[0].time = 0;
            wobble[0].timeMax = crazyCogs_RandMod(20) + 5;
            wobble[0].speed = crazyCogs_RandMod(8);
            wobble[0].dir = crazyCogs_RandMod(2) == 1 ? 1 : -1;
        }
        if (++wobble[1].time >= wobble[1].timeMax) {
            wobble[1].time = 0;
            wobble[1].timeMax = crazyCogs_RandMod(20) + 5;
            wobble[1].speed = crazyCogs_RandMod(8);
            wobble[1].dir = crazyCogs_RandMod(2) == 1 ? 1 : -1;
        }
    }
    switch (obj->work[0]) {
        case 4:
        case 5:
        case 6:
            obj->trans.x += wobble[0].speed * wobble[0].dir;
        case 0:
        case 1:
        case 2:
        case 3:
            obj->trans.z += wobble[1].speed * wobble[1].dir;
            break;
    }
}

// Ask for every controller to rumble.
void crazyCogs_ExplosionRumble(void) {
    crazyCogs_RumbleFlags[0] = 1;
    crazyCogs_RumbleFlags[1] = 1;
    crazyCogs_RumbleFlags[2] = 1;
    crazyCogs_RumbleFlags[3] = 1;
}

// Fly a Bullet Bill until it hits a player or the floor.
void crazyCogs_BillUpdate(omObjData *obj) {
    CrazyCogsObj *slot = &crazyCogs_ObjSlots[obj->work[0] + 8];

    crazyCogs_BillHitCheck(obj);
    if (slot->vars[BILL_FLYING] != 0) {
        switch (crazyCogs_State) {
            case 0:
            case 1:
                break;
            case 2:
                if (obj->trans.y > 25.0f) {
                    obj->trans.x -= slot->fvars[BILL_SPEED_X];
                    obj->trans.y -= slot->fvars[BILL_SPEED_Y];
                    crazyCogs_ShadowScales[obj->work[0]] += slot->fvars[BILL_SHADOW_GROWTH];
                } else {
                    crazyCogs_ExplosionStart(obj);
                    crazyCogs_BillReset(obj);
                    crazyCogs_ExplosionRumble();
                }
                if (obj->work[0] == 9) {
                    if (obj->trans.z < 600.0f) {
                        obj->trans.z += 35.0f;
                    } else {
                        crazyCogs_BillReset(obj);
                        crazyCogs_ExplosionRumble();
                    }
                }
                crazyCogs_BillWander(obj, 0);
                break;
            default:
                if (slot->vars[BILL_FLYING] != 0) {
                    crazyCogs_ExplosionStart(obj);
                    Hu3DModelAttrChange(obj->model[0], 4, 4);
                    Hu3DModelAttrChange(obj->model[1], 4, 4);
                    slot->vars[BILL_FLYING] = 0;
                }
                break;
        }
        Hu3DModelPosSet(obj->model[1], obj->trans.x, crazyCogs_FloorHeightGet(obj), obj->trans.z);
        if (crazyCogs_ShadowScales[obj->work[0]] > 1.0f) {
            crazyCogs_ShadowScales[obj->work[0]] = 1.0f;
        }
        Hu3DModelScaleSet(obj->model[1], crazyCogs_ShadowScales[obj->work[0]], 1.0f, crazyCogs_ShadowScales[obj->work[0]]);
    }
}

// Create a Bullet Bill and set the path for its number.
void crazyCogs_BillCreate(omObjData *obj) {
    CrazyCogsObj *slot = &crazyCogs_ObjSlots[obj->work[0] + 8];
    f32 speed;
    f32 angle;

    if (obj->work[0] == 0) {
        obj->model[0] = ModelRead(0xA0062, 0x89);
        Hu3DModelRemakeStatic(obj->model[0]);
        Hu3DModelDynamicFree(obj->model[0]);
        obj->model[1] = ModelRead(0, 0x14C9);
        Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
        Hu3DModelRemakeStatic(obj->model[1]);
        Hu3DModelDynamicFree(obj->model[1]);
        HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 0.0f, 0.0f);
        crazyCogs_BillModels[0] = obj->model[0];
        crazyCogs_BillModels[1] = obj->model[1];
    } else {
        obj->model[0] = Hu3DModelLink(crazyCogs_BillModels[0]);
        obj->model[1] = Hu3DModelLink(crazyCogs_BillModels[1]);
    }
    if (obj->work[0] < 4) {
        angle = 60.0f;
        speed = cosdf(0.0f) * cosdf(angle) * 36.0f;
        slot->fvars[BILL_SPEED_Y] = sindf(angle) * 36.0f;
        switch (obj->work[0]) {
            case 0:
            case 1:
                slot->fvars[BILL_SPEED_X] = 0.0f - speed;
                slot->startPos.x = 0.0f - cosdf(0.0f) * cosdf(angle) * 2900.0f;
                slot->startRot.y = 90.0f;
                slot->startRot.z = 300.0f;
                break;
            case 2:
            case 3:
                slot->fvars[BILL_SPEED_X] = speed;
                slot->startPos.x = cosdf(0.0f) * cosdf(angle) * 2900.0f;
                slot->startRot.y = 270.0f;
                slot->startRot.z = angle;
                break;
        }
        slot->startPos.y = sindf(angle) * 2900.0f;
    } else if (obj->work[0] < 7) {
        slot->fvars[BILL_SPEED_X] = 0.0f;
        slot->fvars[BILL_SPEED_Y] = 36.0f;
        slot->startPos.x = 0.0f;
        slot->startPos.y = 2900.0f;
        slot->startRot.x = 90.0f;
    }
    if (obj->work[0] == 7) {
        slot->fvars[BILL_SPEED_X] = 45.0f;
        slot->fvars[BILL_SPEED_Y] = 45.0f;
        slot->startPos.x = 1400.0f;
        slot->startPos.y = 2000.0f;
        slot->startPos.z = 0.0f;
        slot->startRot.y = 270.0f;
        slot->startRot.z = 45.0f;
    }
    if (obj->work[0] == 8) {
        slot->fvars[BILL_SPEED_X] = -45.0f;
        slot->fvars[BILL_SPEED_Y] = 45.0f;
        slot->startPos.x = -1400.0f;
        slot->startPos.y = 2000.0f;
        slot->startPos.z = 0.0f;
        slot->startRot.y = 90.0f;
        slot->startRot.z = 315.0f;
    }
    if (obj->work[0] == 9) {
        slot->fvars[BILL_SPEED_X] = 5.0f;
        slot->fvars[BILL_SPEED_Y] = 30.0f;
        slot->startPos.x = 0.0f;
        slot->startPos.y = 1800.0f;
        slot->startPos.z = 0.0f;
        slot->startRot.y = 0.0f;
        slot->startRot.x = 30.0f;
    }
    obj->trans.x = slot->startPos.x;
    obj->trans.y = slot->startPos.y;
    obj->trans.z = slot->startPos.z;
    obj->rot.x = slot->startRot.x;
    obj->rot.y = slot->startRot.y;
    obj->rot.z = slot->startRot.z;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    slot->fvars[BILL_SHADOW_GROWTH] = 0.0112499995f;
    Hu3DModelScaleSet(obj->model[1], 0.1f, 1.0f, 0.1f);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    crazyCogs_BillReset(obj);
    obj->func = crazyCogs_BillUpdate;
}

// Add the ten Bullet Bills.
void crazyCogs_BillsAdd(void) {
    s16 i;
    CrazyCogsObjView *slot;
    omObjData *obj;

    for (i = 0; i < 0xA; i++) {
        slot = &crazyCogs_BillSlots[i];
        obj = omAddObj(0x578, 0x14, 0, -1, crazyCogs_BillCreate);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

// Note a launched Bullet Bill (number 4 and up) for the computer solo player. The level sets how
// many it notices: none, one in three, two in three, or all.
void crazyCogs_CpuBillQueue(CrazyCogsObj *slot) {
    if (slot->obj->work[0] >= 4) {
        crazyCogs_LaunchedNum++;
        switch (crazyCogs_CpuSoloLevel) {
            case 0:
                return;
            case 1:
                if (crazyCogs_LaunchedNum % 3 != 1) {
                    return;
                }
                break;
            case 2:
                if (crazyCogs_LaunchedNum % 3 == 1) {
                    return;
                }
                break;
        }
        crazyCogs_CpuBillQueueTbl[crazyCogs_CpuQueueWriteNo] = slot->obj->work[0];
        crazyCogs_CpuQueueWriteNo++;
    }
}

// Launch Bullet Bills at random while the game is on.
void crazyCogs_BillLauncher(omObjData *obj) {
    CrazyCogsObjView *slot;
    s16 phase;
    s16 idx;
    s16 i;

    if (crazyCogs_State != 2) {
        return;
    }
    if (crazyCogs_LaunchTimer >= crazyCogs_LaunchInterval) {
        crazyCogs_LaunchTimer = 0;
        crazyCogs_LaunchInterval = crazyCogs_RandMod(2) == 0 ? 30 : crazyCogs_RandMod(10) + 30;
        idx = crazyCogs_RandMod(7);
        slot = &crazyCogs_BillSlots[idx];
        if (slot->active == 0) {
            slot->active = 1;
            crazyCogs_CpuBillQueue(slot);
            Hu3DModelAttrChange(slot->obj->model[0], 4, 0);
            Hu3DModelAttrChange(slot->obj->model[1], 4, 0);
        } else {
            idx++;
            for (i = 0; i < 6; i++) {
                if (idx != 7) {
                    slot = &crazyCogs_BillSlots[idx];
                    if (slot->active == 0) {
                        slot->active = 1;
                        crazyCogs_CpuBillQueue(slot);
                        Hu3DModelAttrChange(slot->obj->model[0], 4, 0);
                        Hu3DModelAttrChange(slot->obj->model[1], 4, 0);
                        break;
                    }
                } else {
                    idx--;
                    i--;
                }
                idx = (idx + 1) % 7;
            }
        }
    }
    phase = crazyCogs_LaunchTimer % 27;
    if (phase == 0 && crazyCogs_RandMod(5) == 0) {
        slot = &crazyCogs_BillSlots[7];
        if (slot->active == 0) {
            slot->active = 1;
            Hu3DModelAttrChange(slot->obj->model[0], 4, 0);
            Hu3DModelAttrChange(slot->obj->model[1], 4, 0);
        }
    }
    if ((crazyCogs_LaunchTimer + 15) % 27 == 0 && crazyCogs_RandMod(5) == 0) {
        slot = &crazyCogs_BillSlots[8];
        if (slot->active == 0) {
            slot->active = 1;
            Hu3DModelAttrChange(slot->obj->model[0], 4, 0);
            Hu3DModelAttrChange(slot->obj->model[1], 4, 0);
        }
    }
    phase = crazyCogs_LaunchTimer % 15;
    if (phase == 0 && crazyCogs_RandMod(5) == 0) {
        slot = &crazyCogs_BillSlots[9];
        if (slot->active == 0) {
            slot->active = 1;
            Hu3DModelAttrChange(slot->obj->model[0], 4, 0);
            Hu3DModelAttrChange(slot->obj->model[1], 4, 0);
        }
    }
    crazyCogs_LaunchTimer++;
}

// Reset the launcher and the computer's list.
void crazyCogs_BillLauncherCreate(omObjData *obj) {
    s16 i;

    crazyCogs_LaunchTimer = 0;
    crazyCogs_LaunchInterval = 5;
    for (i = 0; i < 50; i++) {
        crazyCogs_CpuBillQueueTbl[i] = -1;
    }
    crazyCogs_CpuBillQueueTbl[i] = -1;
    crazyCogs_CpuQueueWriteNo = 0;
    crazyCogs_CpuQueueReadNo = 0;
    crazyCogs_LaunchedNum = 0;
    obj->model[0] = -1;
    obj->func = crazyCogs_BillLauncher;
}

// Add the launcher.
void crazyCogs_BillLauncherAdd(void) {
    crazyCogs_LauncherObj = omAddObj(1300, 1, 1, -1, crazyCogs_BillLauncherCreate);
}

// Does nothing.
void crazyCogs_IntroBillDone(void) {
}

// Does nothing.
void crazyCogs_IntroBillRiseDone(void) {
}

// Raise the opening's Bullet Bill out of view and reset it. Never used.
void crazyCogs_IntroBillRise(omObjData *obj) {
    if (crazyCogs_IntroBill->obj->trans.y >= 1500.0f) {
        crazyCogs_IntroBill->obj->trans.x = 0.0f;
        crazyCogs_IntroBill->obj->trans.y = 2400.0f;
        crazyCogs_IntroBill->obj->trans.z = 560.0f;
        crazyCogs_IntroBill->obj->rot.x = crazyCogs_IntroBill->startRot.x;
        crazyCogs_IntroBill->obj->rot.y = crazyCogs_IntroBill->startRot.y;
        crazyCogs_IntroBill->obj->rot.z = crazyCogs_IntroBill->startRot.z;
        crazyCogs_ShadowScales[crazyCogs_IntroBill->obj->work[0]] = 0.2f;
        obj->func = (void *)crazyCogs_IntroBillRiseDone;
    } else {
        crazyCogs_IntroBill->obj->trans.y += 42.0f;
        crazyCogs_IntroBill->obj->trans.z += 14.0f;
    }
}

// Opening: a Bullet Bill flies past, then drops on the center.
void crazyCogs_IntroBillUpdate(omObjData *obj) {
    omObjData *cog = crazyCogs_IntroBill->obj;

    if (++crazyCogs_IntroBillTimer == 15) {
        HuAudFXPlay(0x326);
    }
    if (crazyCogs_IntroBillTimer >= 25 && crazyCogs_IntroBillTimer < 100) {
        cog->trans.x -= 30.0f;
        cog->trans.y -= 8.0f;
        cog->trans.z += 30.0f;
        if (cog->trans.z >= 900.0f) {
            cog->trans.x = 0.0f;
            cog->trans.y = crazyCogs_IntroBill->startPos.y;
            cog->trans.z = 0.0f;
            cog->rot.x = 90.0f;
            cog->rot.y = 0.0f;
            cog->rot.z = 0.0f;
            crazyCogs_IntroBillTimer = 100;
        }
    }
    if (crazyCogs_IntroBillTimer >= 100) {
        if (cog->trans.y > 25.0f) {
            cog->trans.x -= crazyCogs_IntroBill->fvars[BILL_SPEED_X];
            cog->trans.y -= crazyCogs_IntroBill->fvars[BILL_SPEED_Y] + 10.0f;
            crazyCogs_ShadowScales[cog->work[0]] += crazyCogs_IntroBill->fvars[BILL_SHADOW_GROWTH];
        } else {
            crazyCogs_ExplosionStart(cog);
            crazyCogs_BillReset(cog);
            crazyCogs_ExplosionRumble();
            crazyCogs_FloorShakeFlags[0] = crazyCogs_FloorShakeFlags[1] = crazyCogs_FloorShakeFlags[2] = crazyCogs_FloorShakeFlags[3] = 1;
            obj->func = (void (*)(omObjData *))crazyCogs_IntroBillDone;
        }
        Hu3DModelPosSet(cog->model[1], cog->trans.x, crazyCogs_FloorHeightGet(cog), cog->trans.z);
        Hu3DModelScaleSet(cog->model[1], crazyCogs_ShadowScales[cog->work[0]], 1.0f, crazyCogs_ShadowScales[cog->work[0]]);
    }
}

// Place the opening's Bullet Bill.
void crazyCogs_IntroBillSetup(omObjData *obj) {
    CrazyCogsObjView *slot = &crazyCogs_IntroBillSlot;
    omObjData *cog;

    crazyCogs_IntroBill = slot;
    crazyCogs_IntroBillTimer = 0;
    crazyCogs_UnusedHeight = 820.0f;
    slot->obj->trans.x = 400.0f;
    slot->obj->trans.y = 900.0f;
    slot->obj->trans.z = 300.0f;
    slot->obj->rot.x = 15.0f;
    slot->obj->rot.y = 315.0f;
    slot->obj->rot.z = 0.0f;
    Hu3DModelPosSet(slot->obj->model[0], slot->obj->trans.x, slot->obj->trans.y, slot->obj->trans.z);
    cog = crazyCogs_IntroBill->obj;
    Hu3DModelRotSet(cog->model[0], cog->rot.x, cog->rot.y, cog->rot.z);
    Hu3DModelAttrChange(crazyCogs_IntroBill->obj->model[0], 4, 0);
    Hu3DModelAttrChange(crazyCogs_IntroBill->obj->model[1], 4, 0);
    obj->model[0] = -1;
    obj->func = crazyCogs_IntroBillUpdate;
}

// Add the opening's Bullet Bill object.
void crazyCogs_IntroBillAdd(void) {
    crazyCogs_IntroBillObj = omAddObj(1600, 1, 1, -1, crazyCogs_IntroBillSetup);
}

// Set both cameras' views.
void crazyCogs_CameraInit(void) {
    u32 i;

    for (i = 0; i < 2; i++) {
        CZoomM[i] = 1648.63f;
        CRotM[i].x = 314.034f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
        CenterM[i].x = 0.0f;
        CenterM[i].y = -20.0f;
        CenterM[i].z = -50.0f;
    }
}

// Blank the screen and leave the overlay.
void crazyCogs_ExitOverlay(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Wait for the fade out.
void crazyCogs_WaitExitWipeOut(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = crazyCogs_ExitOverlay;
    }
}

// Leave early when D_800D530C_main is 1.
void crazyCogs_CheckExitRequest(omObjData *obj) {
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 20);
        obj->func = crazyCogs_WaitExitWipeOut;
        HuAudSeqFadeOut(30);
        HuAudFXFadeOutAll(30);
    }
}

// The game's sequence: opening, 30 seconds of play, result and fade out.
void crazyCogs_MainUpdate(omObjData *obj) {
    switch (crazyCogs_State) {
        case 0:
            if (crazyCogs_IntroDone == 1) {
                GMesCreate(4);
                crazyCogs_State = 1;
                crazyCogs_MusicTimer = 0;
            }
            break;
        case 1:
            if (GMesStatGet() == 0) {
                crazyCogs_State = 2;
                GMesCreate(0x1A, 30, 160, 28);
                crazyCogs_Timer = 901;
            }
            if (++crazyCogs_MusicTimer == 57) {
                HuAudSeqPlay(0x2F);
            }
            break;
        case 2:
            if (crazyCogs_Timer <= 0) {
                crazyCogs_State = 3;
                GMesTimerEnd();
                crazyCogs_Timer = 0;
                crazyCogs_GearDir = 0;
                GMesCreate(0xF);
                HuAudSeqFadeOut(120);
            } else {
                crazyCogs_Timer--;
                GMesTimerValueSet((crazyCogs_Timer + 29) / 30);
                if (crazyCogs_BlownAwayNum == 3) {
                    GMesTimerEnd();
                    crazyCogs_State = 3;
                    crazyCogs_GearDir = 0;
                    GMesCreate(0xF);
                    HuAudSeqFadeOut(120);
                }
            }
            break;
        case 3:
            if (GMesStatGet() == 0) {
                crazyCogs_Timer = 0;
                if (crazyCogs_BlownAwayNum == 3) {
                    crazyCogs_State = 4;
                } else {
                    crazyCogs_State = 5;
                }
            }
            break;
        case 4:
            if (++crazyCogs_Timer >= 15) {
                crazyCogs_ResultPose = -1;
                HuAudSeqPlay(0x65);
                GMesCreate(0x16, (s8)crazyCogs_SoloChr);
                GwPlayer[(s8)crazyCogs_SoloPlayerNo].bonusCoin = 10;
                crazyCogs_Timer = 15;
                crazyCogs_State = 6;
            }
            break;
        case 5:
            if (++crazyCogs_Timer >= 15) {
                crazyCogs_ResultPose = 1;
                HuAudSeqPlay(0x66);
                GMesCreate(0x22, ((s8 *)crazyCogs_TeamChrs)[0], ((s8 *)crazyCogs_TeamChrs)[1], ((s8 *)crazyCogs_TeamChrs)[2]);
                GwPlayer[((s8 *)crazyCogs_TeamPlayerNos)[0]].bonusCoin = 10;
                GwPlayer[((s8 *)crazyCogs_TeamPlayerNos)[1]].bonusCoin = 10;
                GwPlayer[((s8 *)crazyCogs_TeamPlayerNos)[2]].bonusCoin = 10;
                crazyCogs_Timer = 15;
                crazyCogs_State = 6;
            }
            break;
        case 6:
            crazyCogs_ResultPose = 0;
            if (GMesStatGet() == 0) {
                crazyCogs_Timer--;
                if (crazyCogs_Timer <= 0) {
                    WipeCreateOut(0, 20);
                    obj->func = crazyCogs_WaitExitWipeOut;
                }
            }
            break;
    }
}

extern s8 crazyCogs_State;
extern s8 crazyCogs_BlownAwayNum;
extern s16 crazyCogs_Timer;
extern s16 crazyCogs_IntroDone;
extern s16 crazyCogs_SwitchTilt;
extern s8 crazyCogs_ResultPose;
void crazyCogs_MainUpdate(omObjData *);

// Reset the game state, add every object and fade in.
void crazyCogs_MainInit(omObjData *obj) {
    MgFlowStateSet(2);
    crazyCogs_State = 0;
    crazyCogs_BlownAwayNum = 0;
    crazyCogs_Timer = 0;
    crazyCogs_IntroDone = 0;
    crazyCogs_SwitchTilt = 0;
    crazyCogs_ResultPose = 0;
    crazyCogs_GearDir = 0;
    crazyCogs_RumbleFlags[0] = crazyCogs_RumbleFlags[1] = crazyCogs_RumbleFlags[2] = crazyCogs_RumbleFlags[3] = 0;
    crazyCogs_ExplosionNo = 0;
    crazyCogs_CameraInit();
    crazyCogs_BackgroundAdd();
    crazyCogs_CenterGearAdd();
    crazyCogs_RightGearAdd();
    crazyCogs_BackGearAdd();
    crazyCogs_SoloAdd();
    crazyCogs_IntroRidersAdd();
    crazyCogs_PlayersAdd();
    crazyCogs_BillLauncherAdd();
    crazyCogs_BillsAdd();
    crazyCogs_ExplosionsAdd();
    crazyCogs_IntroBillAdd();
    crazyCogs_FloorPartsAdd();
    WipeCreateIn(0xFF, 16);
    obj->func = crazyCogs_MainUpdate;
}

// Does nothing.
void crazyCogs_Nothing(void) {
}

// Add the camera object and set the viewport.
void crazyCogs_CameraCreate(void) {
    omObjData *obj;
    s32 i;

    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 2;
    omSetStatBit(obj, 0xA0);
    omCameraInit(1);
    omCameraViewAddMulti(1);
    for (i = 0; i < 1; i++) {
        ScissorSet(i, crazyCogs_CameraTbl[i].scissor[0], crazyCogs_CameraTbl[i].scissor[1], crazyCogs_CameraTbl[i].scissor[2], crazyCogs_CameraTbl[i].scissor[3]);
        ViewportSet(i, crazyCogs_CameraTbl[i].viewport[0], crazyCogs_CameraTbl[i].viewport[1], crazyCogs_CameraTbl[i].viewport[2], crazyCogs_CameraTbl[i].viewport[3], crazyCogs_CameraTbl[i].viewport[4], crazyCogs_CameraTbl[i].viewport[5]);
        Hu3DCamSetPerspective(i, crazyCogs_CameraTbl[i].fov, 80.0f, 8000.0f);
    }
}

// Set up the object manager, camera and lights and add the main objects.
void crazyCogs_Setup(void) {
    Hu3DAnimInit(0x32);
    HmfSprInit(0x20);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    crazyCogs_CameraCreate();
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x90, 0x90, 0x90);
    HmfLightDirSet(0, 0.0f, 90.0f, 560.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, 0.0f, 90.0f, 560.0f);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    GMesPreload(crazyCogs_PreloadChars, 0);
    GMesPreload(crazyCogs_PreloadChars, 1);
    omAddObj(0x7D0, 0, 0, -1, crazyCogs_MainInit);
    omAddObj(0x7D0, 0, 0, -1, crazyCogs_CheckExitRequest);
    crazyCogs_ObjSlotsInit();
    MgFlowInit((MgFlowData *)crazyCogs_PlayerConfig);
}

const s16 crazyCogs_PreloadChars[] = { -32160, -32159, -32158, 0, 0, 0, 0, 0, 0, 0 };
