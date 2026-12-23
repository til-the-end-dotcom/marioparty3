#include "common.h"
typedef struct OptDigitSpr {
    /* 0x00 */ s16 tens;
    /* 0x02 */ s16 ones;
} OptDigitSpr; // sizeof 0x4
typedef struct OptWinRect {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 w;
    /* 0x0C */ f32 h;
} OptWinRect; // sizeof 0x10
typedef struct OptRecPageMsgs {
    s32 v[6];
} OptRecPageMsgs;
extern s32 option_DuelWinsChrs[8];
extern OptWinRect option_DuelWinsWinRects[6];
extern const OptRecPageMsgs option_DuelWinsMesIds;
s32 option_StickButtonsGet(s32 pad);

extern u8 SLCommonBuf;

extern Vec option_Screen1ViewPos1;
extern Vec option_Screen1ViewTarget1;
extern Vec option_Screen1ViewPos2;
extern Vec option_Screen1ViewTarget2;
extern Vec option_Screen1ViewPos3;
extern Vec option_Screen1ViewTarget3;
extern Vec option_Screen1ViewPos4;
extern Vec option_Screen1ViewTarget4;
extern Vec option_Screen1StartPos;
extern Vec option_Screen1StartTarget;
extern Vec option_Screen1Up;
extern Vec option_Screen1Point1;
extern Vec option_Screen1Point2;
extern Vec option_Screen1Point3;
extern Vec option_Screen1Point4;
extern Vec option_Screen1Point5;
extern Vec option_Screen1Point6;
extern Vec option_Screen1Point7;
extern Vec option_Screen1Point8;
extern Vec option_Screen1Point9;
extern Vec option_Screen1Point10;
extern Vec option_Screen1Point11;
void option_CameraRotate(Vec *, Vec *, Vec *);
omObjData *option_CameraEaseStart(Vec *, Vec *, s32);
u32 option_HallMenuRun(void);
void option_FollowStart(s32, s32);
void option_HallSceneCreate(void);
void option_SceneModelMotionShift(s32, s32, s32, s32, u16);

typedef struct OptRecKinds {
    u8 v[10];
} OptRecKinds;
typedef struct OptRecGames {
    s8 v[10];
} OptRecGames;
typedef struct OptRecMsgs {
    s32 v[10];
} OptRecMsgs;
extern OptRecKinds option_RecordKinds;
extern OptRecGames option_RecordGames;
extern OptRecMsgs option_RecordMesIds;
u16 GWMgRecordGet(s16);
void espScaleSet(u16, f32, f32);

extern Vec option_CameraPoint;

typedef struct OptionObjCtl {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s32 arg;
} OptionObjCtl;

extern OptionObjCtl option_Voice;
extern s16 option_SprResTbl[];
extern s16 option_BackSprRes;
extern u16 option_BackSpr;
typedef struct OptionCamMove {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec target;
    /* 0x1C */ Vec pos2;
    /* 0x28 */ Vec target2;
    /* 0x34 */ s32 time;
    /* 0x38 */ s32 duration;
} OptionCamMove;

extern OptionCamMove option_CameraMove;

typedef struct OptionWin {
    /* 0x00 */ s16 win;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 mesCopy;
    /* 0x08 */ char type[4];
} OptionWin; // sizeof 0xC

typedef struct OptionSprState {
    /* 0x00 */ s16 sprId;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 x;
    /* 0x08 */ s32 y;
    /* 0x0C */ f32 scaleX;
    /* 0x10 */ f32 scaleY;
    /* 0x14 */ char unk_14[8];
} OptionSprState; // sizeof 0x1C

extern OptionWin option_WinTbl[];
extern OptionSprState option_SprTbl[];

typedef struct OptionModel {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 motion;
    /* 0x04 */ s32 pos[3];
    /* 0x10 */ Vec scale;
    /* 0x1C */ Vec rot;
    /* 0x28 */ char unk_28[4];
} OptionModel; // sizeof 0x2C

extern OptionModel option_ModelTbl[];

s16 option_ModelIdGet(s32);
s16 option_MotionIdGet(s32);

void option_SprDispOnExec(s32);

void option_SprDispOffExec(s32);

void option_SprPosSet(s32, s32, s32);

void option_SprTPLvlSetB(s32, u16);

void option_MotionCreate(s32, s32, s32);

void option_SprFree(s32);

void option_ModelDispOn(s32);

void option_ModelDispOff(s32);

void option_ModelPosGet(s32, f32 *, f32 *, f32 *);

void option_ModelRotSet(s32, f32, f32, f32);

void option_ModelAttrSet(s32, s32);

void option_ModelMotionAttrReset(s32, s32);

void option_ModelMotionTimeSet(s32, s32);

void option_ModelMotionWait(s32);

void option_ModelMotionChange(s32, s32, u16);

void option_SprPosGet(s32, s32 *, s32 *);

void option_WinKill(s32);

void option_WinMesSet(s32, u32);

void option_WinDispOn(s32);

void option_WinDispOff(s32);

void option_WinMesWait(s32);

void option_SceneSetup(void);
void option_HallStart(void);

void option_SceneSetup(void);
void option_SoundRoomStart(void);

void option_SceneSetup(void);
void option_RecordRoomStart(void);

void option_FollowInit(void);

void option_CameraStateInit(void);
void option_LibInit(void);

void option_SprTblInit(void);
void option_ModelTblInit(void);
void option_WinTblInit(void);

void option_SprCreate(s32, s32);

void option_WinChoiceGet(s32, s32, s32);

void option_CameraModelStop(void);
void option_SprFreeAll(void);
void option_ModelKillAll(void);
void option_WinKillAll(void);

void option_SprPriSet(s32, u16);

void option_SprKill(s32);
void option_SprResKill(s32);

void espDispOn(u16);

void espDispOff(u16);

void espAttrSet(u16, u16);

void espAttrReset(u16, u16);

void HuWinDispOn(s16);

void HuWinDispOff(s16);

void espPriSet(u16, s32);

void espTPLvlSet(u16, s16);

void espPosSet(u16, s16, s16);

void espScaleSet(u16, f32, f32);

u16 ModelRead3(s32, s32);
void Hu3DModelPosSet(s16, f32, f32, f32);
void Hu3DModelRotSet(s16, f32, f32, f32);
void Hu3DModelScaleSet(s16, f32, f32, f32);

void Hu3DModelAttrChange(s16, s32, s32);

void Hu3DMotionShiftSet(s16, s16, s16, s16, s16);

void Hu3DMotionSpeedSet(s16, f32);

void espAnimTypeSet(u16, s32);
void espAnimFrameSet(u16, s32, s32);

void option_ModelKill(s32);

omObjData *option_CameraPanStart(Vec *pos, Vec *target, s32 time);
void option_CameraArcUpdate(omObjData *);
extern s32 option_CameraArcDir;

void option_CameraSwingUpdate(omObjData *);

void option_WinCreate(s32, u32, s16, s16, s16, s16, s16);

extern s32 option_RumbleTimer;
void option_RumbleUpdate(omObjData *);

extern Process *option_MainProcess;
void option_HallProc(void);

extern Process *option_MainProcess;
void option_SoundRoomProc(void);

extern Process *option_MainProcess;
void option_RecordRoomProc(void);

extern Vec option_CameraVecs[3];

typedef struct OptionObjSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk_04[0x28];
} OptionObjSlot; // sizeof 0x2C

extern OptionObjSlot option_FollowObjs[2];

typedef struct OptionFollow {
    /* 0x00 */ Vec unk00;
    /* 0x0C */ Vec unk0C;
    /* 0x18 */ Vec unk18;
    /* 0x24 */ s32 model;
    /* 0x28 */ omObjData *obj; // same as option_FollowObjs[].obj
} OptionFollow;             // sizeof 0x2C
extern OptionFollow option_Follow[2];

void Hu3DCamMotionApply(s32);

typedef struct OptionCursorHome {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ s32 unused;
    /* 0x0C */ s32 counter;
} OptionCursorHome;
extern OptionCursorHome option_CursorBobState;

void option_SoundRoomCursorPosGet(s32, s32 *, s32 *);
void option_CursorBob(s32);

typedef struct OptionCameraState {
    /* 0x00 */ s32 proc;
    /* 0x04 */ char savedView[0x24];
    /* 0x28 */ f32 fov;
    /* 0x2C */ f32 near;
    /* 0x30 */ f32 far;
    /* 0x34 */ s16 model;
    /* 0x36 */ char unk36[2];
    /* 0x38 */ s32 unk38;
} OptionCameraState;
extern OptionCameraState option_CameraState;

s32 GMesStrConvertCall(void *, void *);

s32 HuSndSeStateGet(s32);
void option_VoiceWait(omObjData *);

extern Vec option_StartCameraPos;
extern Vec option_StartCameraTarget;
extern Vec option_StartCameraUp;
extern s8 pauseInfoDispF;
void Hu3DFrameStepSet(f32);

s32 option_HelpWinChoiceWait(s32 slot);

// Set up the camera, lights and object manager.
void option_SceneSetup(void) {
    Vec pos;
    Vec target;
    Vec up;

    omInitObjMan(0x40, 0x20);
    HmfSprInit(0x20);
    omSysObjInit();
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    pos = option_StartCameraPos;
    target = option_StartCameraTarget;
    up = option_StartCameraUp;
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 41.0f, 80.0f, 8000.0f);
    Hu3DCamSetPositionOrientation(0, &pos, &target, &up);
    Hu3DFrameStepSet(1.0f);
    pfInit();
    HuWinInit();
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0x80, 0x80, 0x80);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(1, 0.0f, 64.0f, 192.0f);
    pauseInfoDispF = 0;
}

// Start the first screen (entry point).
void option_OvlEntry0(void) {
    option_SceneSetup();
    option_HallStart();
}

// Start the first screen (another entry point).
void option_OvlEntry1(void) {
    option_SceneSetup();
    option_HallStart();
}

// Start the first screen (another entry point).
void option_OvlEntry2(void) {
    option_SceneSetup();
    option_HallStart();
}

// Start the first screen (another entry point).
void option_OvlEntry3(void) {
    option_SceneSetup();
    option_HallStart();
}

// Start the second screen (entry point).
void option_OvlEntry4(void) {
    option_SceneSetup();
    option_SoundRoomStart();
}

// Start the second screen (another entry point).
void option_OvlEntry5(void) {
    option_SceneSetup();
    option_SoundRoomStart();
}

// Start the third screen (entry point).
void option_OvlEntry6(void) {
    option_SceneSetup();
    option_RecordRoomStart();
}

// Clear the camera state.
void option_CameraStateInit(void) {
    option_CameraState.proc = 0;
    option_CameraState.unk38 = 0;
    option_CameraState.model = -1;
    option_CameraState.fov = 50.0f;
    option_CameraState.near = 80.0f;
    option_CameraState.far = 4000.0f;
}

// Store a camera point.
void option_CameraPointSet(f32 x, f32 y, f32 z) {
    option_CameraPoint.x = x;
    option_CameraPoint.y = y;
    option_CameraPoint.z = z;
}

// Keep updating the camera model.
void option_CameraModelProc(void) {
    while (TRUE) {
        Hu3DCamMotionApply(0);
        HuPrcVSleep();
    }
}

void option_CameraModelProc(void);

// Start following the camera animation of a model.
void option_CameraModelStart(s16 model, f32 fov) {
    if (option_CameraState.proc != 0) {
        option_CameraModelStop();
    }
    Hu3DCamAttach(model, 0);
    option_CameraState.model = model;
    option_CameraState.fov = fov;
    Hu3DCamSetPerspective(0, fov, option_CameraState.near, option_CameraState.far);
    Hu3DCamMotionApply(0);
    option_CameraState.proc = (s32)omAddPrcObj(option_CameraModelProc, 0x5000, 0x2000, 0);
}

// Stop following the camera animation.
void option_CameraModelStop(void) {
    if (option_CameraState.proc != 0) {
        omDelPrcObj((Process *)option_CameraState.proc);
    } else {
        while (TRUE) {
            HuPrcVSleep();
        }
    }
    if (option_CameraState.model != -1) {
        Hu3DCamDetach(0);
        option_CameraState.model = -1;
    }
    option_CameraState.proc = 0;
}

// Keep the camera at the stored position.
void option_CameraHoldProc(void) {
    while (TRUE) {
        Hu3DCamSetPositionOrientation(0, &option_CameraVecs[0], &option_CameraVecs[1], &option_CameraVecs[2]);
        Hu3DCamUpdateMtx(0);
        HuPrcVSleep();
    }
}

s32 option_CameraGet(Vec *, Vec *, Vec *);
// Change the field of view and store the camera.
void option_CameraFovSet(f32 fov) {
    Vec pos;
    Vec at;
    Vec up;

    option_CameraState.fov = fov;
    if (option_CameraState.model != -1) {
        option_CameraGet(&pos, &at, &up);
        HuVecCopy3F(&((Vec *)option_CameraState.savedView)[0], &pos);
        HuVecCopy3F(&((Vec *)option_CameraState.savedView)[1], &at);
        HuVecCopy3F(&((Vec *)option_CameraState.savedView)[2], &up);
    }
    if (option_CameraState.proc != 0) {
        option_CameraModelStop();
    }
    Hu3DCamSetPositionOrientation(0, &((Vec *)option_CameraState.savedView)[0], &((Vec *)option_CameraState.savedView)[1], &((Vec *)option_CameraState.savedView)[2]);
    Hu3DCamUpdateMtx(0);
    Hu3DCamSetPerspective(0, option_CameraState.fov, option_CameraState.near, option_CameraState.far);
    option_CameraState.proc = (s32)omAddPrcObj(option_CameraHoldProc, 0x5000, 0x2000, 0);
}

typedef struct OptionUpCam {
    char unk00[8];
    Vec pos;
    Vec at;
} OptionUpCam;

extern s16 option_CameraStored;
#define OQ_ROT_X(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (x) + (1.0f - (x) * (x)) * cosdf(a)) + (vy) * ((x) * (y) * (1.0f - cosdf(a)) - (z) * sindf(a)) + (vz) * ((x) * (z) * (1.0f - cosdf(a)) + (y) * sindf(a)))
#define OQ_ROT_Y(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (y) * (1.0f - cosdf(a)) + (z) * sindf(a)) + (vy) * ((y) * (y) + (1.0f - (y) * (y)) * cosdf(a)) + (vz) * ((y) * (z) * (1.0f - cosdf(a)) - (x) * sindf(a)))
#define OQ_ROT_Z(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (z) * (1.0f - cosdf(a)) - (y) * sindf(a)) + (vy) * ((y) * (z) * (1.0f - cosdf(a)) + (x) * sindf(a)) + (vz) * ((z) * (z) + (1.0f - (z) * (z)) * cosdf(a)))

// Get the camera position, target and up direction.
s32 option_CameraGet(Vec *pos, Vec *at, Vec *up) {
    HmfData *hmf;
    OptionUpCam *cam;
    s16 *flag;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;
    f32 cx;
    f32 cy;
    f32 cz;
    f32 a;

    flag = &option_CameraStored;
    if (*flag == -1) {
        HuVecCopy3F(pos, (Vec *)((u8 *)flag - 0x30));
        HuVecCopy3F(at, (Vec *)((u8 *)flag - 0x24));
        HuVecCopy3F(up, (Vec *)((u8 *)flag - 0x18));
        return 0;
    }
    hmf = HmfModelData[gCameraList->modelNo].hmf;
    if (hmf == NULL || *(OptionUpCam **)((u8 *)hmf + 0xBC) == NULL) {
        while (TRUE) {
            HuPrcVSleep();
        }
    }
    cam = *(OptionUpCam **)((u8 *)hmf + 0xBC);
    pos->x = cam->pos.x;
    pos->y = cam->pos.y;
    pos->z = cam->pos.z;
    at->x = cam->at.x;
    at->y = cam->at.y;
    at->z = cam->at.z;
    a = -90.0f;
    dx = at->x - pos->x;
    dy = at->y - pos->y;
    dz = at->z - pos->z;
    len = dx * dx + dy * dy;
    len = HuSqrtf(len + dz * dz);
    dx /= len;
    dy /= len;
    dz /= len;
    cx = dy * dz - dz * (dy + 1.0f);
    cy = dz * dx - dx * dz;
    cz = dx * (dy + 1.0f) - dy * dx;
    up->x = OQ_ROT_X(dx, dy, dz, a, cx, cy, cz);
    up->y = OQ_ROT_Y(dx, dy, dz, a, cx, cy, cz);
    up->z = OQ_ROT_Z(dx, dy, dz, a, cx, cy, cz);
    return 1;
}

#define OP_ROT_X(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (x) + (1.0f - (x) * (x)) * cosdf(a)) + (vy) * ((x) * (y) * (1.0f - cosdf(a)) - (z) * sindf(a)) + (vz) * ((x) * (z) * (1.0f - cosdf(a)) + (y) * sindf(a)))
#define OP_ROT_Y(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (y) * (1.0f - cosdf(a)) + (z) * sindf(a)) + (vy) * ((y) * (y) + (1.0f - (y) * (y)) * cosdf(a)) + (vz) * ((y) * (z) * (1.0f - cosdf(a)) - (x) * sindf(a)))
#define OP_ROT_Z(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (z) * (1.0f - cosdf(a)) - (y) * sindf(a)) + (vy) * ((y) * (z) * (1.0f - cosdf(a)) + (x) * sindf(a)) + (vz) * ((z) * (z) + (1.0f - (z) * (z)) * cosdf(a)))

// Store a camera view for the hold process, working out its up direction (returned in up) from
// where it looks.
void option_CameraRotate(Vec *pos, Vec *at, Vec *up) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;
    f32 cx;
    f32 cy;
    f32 cz;
    f32 a;

    a = -90.0f;
    dx = at->x - pos->x;
    dy = at->y - pos->y;
    dz = at->z - pos->z;
    len = dx * dx + dy * dy;
    len = HuSqrtf(len + dz * dz);
    dx /= len;
    dy /= len;
    dz /= len;
    cx = dy * dz - dz * (dy + 1.0f);
    cy = dz * dx - dx * dz;
    cz = dx * (dy + 1.0f) - dy * dx;
    up->x = OP_ROT_X(dx, dy, dz, a, cx, cy, cz);
    up->y = OP_ROT_Y(dx, dy, dz, a, cx, cy, cz);
    up->z = OP_ROT_Z(dx, dy, dz, a, cx, cy, cz);
    HuVecCopy3F(&option_CameraVecs[0], pos);
    HuVecCopy3F(&option_CameraVecs[1], at);
    HuVecCopy3F(&option_CameraVecs[2], up);
}

// Move the camera toward a new point.
void option_CameraMoveUpdate(omObjData *obj) {
    Vec eye;
    Vec at;
    Vec up;
    Vec p0;
    Vec p1;
    f32 t;
    f32 len;

    len = (f32)option_CameraMove.time / (f32)option_CameraMove.duration;
    if (len < 0.0f) {
        len = 0.0f;
    }
    if (len > 1.0f) {
        t = 1.0f;
    } else {
        t = len;
    }
    HuVecCopy3F(&p0, &option_CameraMove.pos);
    HuVecCopy3F(&p1, &option_CameraMove.pos2);
    HuVecCopyXYZ(&eye, (p1.x - p0.x) * t + p0.x, (p1.y - p0.y) * t + p0.y, (p1.z - p0.z) * t + p0.z);
    HuVecCopy3F(&p0, &option_CameraMove.target);
    HuVecCopy3F(&p1, &option_CameraMove.target2);
    HuVecCopyXYZ(&at, (p1.x - p0.x) * t + p0.x, (p1.y - p0.y) * t + p0.y, (p1.z - p0.z) * t + p0.z);
    if (option_CameraMove.time > option_CameraMove.duration) {
        omDelObj(obj);
        option_CameraRotate(&option_CameraMove.pos2, &option_CameraMove.target2, &up);
        option_CameraMove.obj = NULL;
    } else {
        option_CameraMove.time++;
        option_CameraRotate(&eye, &at, &up);
    }
}

// Stop the camera movement.
void option_CameraMoveStop(void) {
    if (option_CameraMove.obj != NULL) {
        omDelObj(option_CameraMove.obj);
    }
    option_CameraMove.obj = NULL;
}

void option_CameraMoveUpdate(omObjData *);

#define OPT_MOVE (&option_CameraMove)

// Start moving the camera to a point.
omObjData *option_CameraMoveStart(Vec *pos, Vec *target, s32 time) {
    omObjData *obj;
    OptionCamMove *m;

    option_CameraMoveStop();
    obj = omAddObj(6, 0, 0, -1, option_CameraMoveUpdate);
    obj->work[0] = 0;
    obj->work[1] = 0;
    option_CameraMove.obj = obj;
    option_CameraMove.time = 0;
    option_CameraMove.duration = time;
    m = OPT_MOVE;
    HuVecCopy3F(&m->target, (Vec *)((u8 *)m - 0x28));
    HuVecCopy3F(&m->pos, (Vec *)((u8 *)m - 0x34));
    HuVecCopyXYZ(&m->target2, target->x, target->y, target->z);
    HuVecCopyXYZ(&m->pos2, pos->x, pos->y, pos->z);
    return obj;
}

// Move the camera position and target together.
void option_CameraPanUpdate(omObjData *obj) {
    Vec eye;
    Vec at;
    Vec up;
    Vec p0;
    Vec p1;
    Vec dir;
    Vec t0;
    Vec t1;
    Vec d0;
    Vec d1;
    f32 t;
    f32 l0;
    f32 len;

    len = (f32)option_CameraMove.time / (f32)option_CameraMove.duration;
    if (len < 0.0f) {
        len = 0.0f;
    }
    t = len;
    if (len > 1.0f) {
        t = 1.0f;
    }
    HuVecCopy3F(&p0, &option_CameraMove.pos);
    HuVecCopy3F(&p1, &option_CameraMove.pos2);
    HuVecCopyXYZ(&eye, (p1.x - p0.x) * t + p0.x, (p1.y - p0.y) * t + p0.y, (p1.z - p0.z) * t + p0.z);
    HuVecCopy3F(&t0, &option_CameraMove.target);
    HuVecCopy3F(&t1, &option_CameraMove.target2);
    HuVecCopyXYZ(&at, (t1.x - t0.x) * t + t0.x, (t1.y - t0.y) * t + t0.y, (t1.z - t0.z) * t + t0.z);
    HuVecCopyXYZ(&d0, t0.x - p0.x, 0.0f, t0.z - p0.z);
    HuVecCopyXYZ(&d1, t1.x - p1.x, 0.0f, t1.z - p1.z);
    l0 = HuVecGetLength3F(&d0);
    len = HuVecGetLength3F(&d1);
    HuVecCopyXYZ(&dir, at.x - eye.x, 0.0f, at.z - eye.z);
    len = ((len - l0) * t + l0) / HuVecGetLength3F(&dir);
    HuVecCopyXYZ(&at, len * dir.x + eye.x, (t1.y - t0.y) * t + t0.y, len * dir.z + eye.z);
    if (option_CameraMove.time > option_CameraMove.duration) {
        omDelObj(obj);
        option_CameraRotate(&option_CameraMove.pos2, &option_CameraMove.target2, &up);
        option_CameraMove.obj = NULL;
    } else {
        option_CameraMove.time++;
        option_CameraRotate(&eye, &at, &up);
    }
}

void option_CameraPanUpdate(omObjData *);

// Start moving the camera position and target.
omObjData *option_CameraPanStart(Vec *pos, Vec *target, s32 time) {
    omObjData *obj;
    OptionCamMove *m;

    option_CameraMoveStop();
    obj = omAddObj(6, 0, 0, -1, option_CameraPanUpdate);
    obj->work[0] = 0;
    obj->work[1] = 0;
    option_CameraMove.obj = obj;
    option_CameraMove.time = 0;
    option_CameraMove.duration = time;
    m = (&option_CameraMove);
    HuVecCopy3F(&m->target, (Vec *)((u8 *)m - 0x28));
    HuVecCopy3F(&m->pos, (Vec *)((u8 *)m - 0x34));
    HuVecCopyXYZ(&m->target2, target->x, target->y, target->z);
    HuVecCopyXYZ(&m->pos2, pos->x, pos->y, pos->z);
    return obj;
}

// Move the camera and slow down at the end.
void option_CameraEaseUpdate(omObjData *obj) {
    Vec eye;
    Vec at;
    Vec up;
    Vec p0;
    Vec p1;
    Vec dir;
    Vec t0;
    Vec t1;
    Vec d0;
    Vec d1;
    f32 t;
    f32 l0;
    f32 len;

    len = (f32)option_CameraMove.time / (f32)option_CameraMove.duration;
    if (len < 0.0f) {
        len = 0.0f;
    }
    t = len;
    if (len > 1.0f) {
        t = 1.0f;
    }
    t = sindf(t * 90.0f);
    HuVecCopy3F(&p0, &option_CameraMove.pos);
    HuVecCopy3F(&p1, &option_CameraMove.pos2);
    HuVecCopyXYZ(&eye, (p1.x - p0.x) * t + p0.x, (p1.y - p0.y) * t + p0.y, (p1.z - p0.z) * t + p0.z);
    HuVecCopy3F(&t0, &option_CameraMove.target);
    HuVecCopy3F(&t1, &option_CameraMove.target2);
    HuVecCopyXYZ(&at, (t1.x - t0.x) * t + t0.x, (t1.y - t0.y) * t + t0.y, (t1.z - t0.z) * t + t0.z);
    HuVecCopyXYZ(&d0, t0.x - p0.x, 0.0f, t0.z - p0.z);
    HuVecCopyXYZ(&d1, t1.x - p1.x, 0.0f, t1.z - p1.z);
    l0 = HuVecGetLength3F(&d0);
    len = HuVecGetLength3F(&d1);
    HuVecCopyXYZ(&dir, at.x - eye.x, 0.0f, at.z - eye.z);
    len = ((len - l0) * t + l0) / HuVecGetLength3F(&dir);
    HuVecCopyXYZ(&at, len * dir.x + eye.x, (t1.y - t0.y) * t + t0.y, len * dir.z + eye.z);
    if (option_CameraMove.time > option_CameraMove.duration) {
        omDelObj(obj);
        option_CameraRotate(&option_CameraMove.pos2, &option_CameraMove.target2, &up);
        option_CameraMove.obj = NULL;
    } else {
        option_CameraMove.time++;
        option_CameraRotate(&eye, &at, &up);
    }
}

void option_CameraEaseUpdate(omObjData *);

// Start the slowing camera movement.
omObjData *option_CameraEaseStart(Vec *pos, Vec *target, s32 time) {
    omObjData *obj;
    OptionCamMove *m;

    option_CameraMoveStop();
    obj = omAddObj(6, 0, 0, -1, option_CameraEaseUpdate);
    obj->work[0] = 0;
    obj->work[1] = 0;
    option_CameraMove.obj = obj;
    option_CameraMove.time = 0;
    option_CameraMove.duration = time;
    m = (&option_CameraMove);
    HuVecCopy3F(&m->target, (Vec *)((u8 *)m - 0x28));
    HuVecCopy3F(&m->pos, (Vec *)((u8 *)m - 0x34));
    HuVecCopyXYZ(&m->target2, target->x, target->y, target->z);
    HuVecCopyXYZ(&m->pos2, pos->x, pos->y, pos->z);
    return obj;
}

void option_AngleBlendA(Vec *, Vec *, f32, Vec *);
void option_AngleBlendB(Vec *, Vec *, f32, Vec *);

// Move the camera in an arc to a new view.
void option_CameraArcUpdate(omObjData *obj) {
    Vec eye;
    Vec at;
    Vec up;
    Vec p0;
    Vec p1;
    Vec dir;
    Vec t0;
    Vec t1;
    Vec d0;
    Vec d1;
    f32 t;
    f32 s;
    f32 l0;
    f32 len;

    len = (f32)option_CameraMove.time / (f32)option_CameraMove.duration;
    if (len < 0.0f) {
        len = 0.0f;
    }
    t = len;
    if (len > 1.0f) {
        t = 1.0f;
    }
    HuVecCopy3F(&p0, &option_CameraMove.pos);
    HuVecCopy3F(&p1, &option_CameraMove.pos2);
    HuVecCopyXYZ(&eye, (p1.x - p0.x) * t + p0.x, (p1.y - p0.y) * t + p0.y, (p1.z - p0.z) * t + p0.z);
    HuVecCopy3F(&t0, &option_CameraMove.target);
    HuVecCopy3F(&t1, &option_CameraMove.target2);
    HuVecCopyXYZ(&at, (t1.x - t0.x) * t + t0.x, (t1.y - t0.y) * t + t0.y, (t1.z - t0.z) * t + t0.z);
    HuVecCopyXYZ(&d0, t0.x - p0.x, 0.0f, t0.z - p0.z);
    HuVecCopyXYZ(&d1, t1.x - p1.x, 0.0f, t1.z - p1.z);
    s = sindf(t * 90.0f);
    if (option_CameraArcDir != 0) {
        option_AngleBlendA(&d0, &d1, s, &dir);
    } else {
        option_AngleBlendB(&d0, &d1, s, &dir);
    }
    l0 = HuVecGetLength3F(&d0);
    len = (HuVecGetLength3F(&d1) - l0) * t + l0;
    HuVecCopyXYZ(&at, len * dir.x + eye.x, (t1.y - t0.y) * t + t0.y, len * dir.z + eye.z);
    if (option_CameraMove.time > option_CameraMove.duration) {
        omDelObj(obj);
        option_CameraRotate(&option_CameraMove.pos2, &option_CameraMove.target2, &up);
        option_CameraMove.obj = NULL;
    } else {
        option_CameraMove.time++;
        option_CameraRotate(&eye, &at, &up);
    }
}

// Start an arcing camera move.
omObjData *option_CameraArcStartA(Vec *pos, Vec *target, s32 time) {
    omObjData *obj = option_CameraPanStart(pos, target, time);

    obj->func = option_CameraArcUpdate;
    option_CameraArcDir = 1;
    return obj;
}

// Start an arcing camera move the other way.
void option_CameraArcStartB(Vec *pos, Vec *target, s32 time) {
    option_CameraPanStart(pos, target, time)->func = option_CameraArcUpdate;
    option_CameraArcDir = 0;
}

// Swing the camera to a new view.
void option_CameraSwingUpdate(omObjData *obj) {
    Vec eye;
    Vec at;
    Vec up;
    Vec p0;
    Vec p1;
    Vec dir;
    Vec t0;
    Vec t1;
    Vec d0;
    Vec d1;
    f32 t;
    f32 s;
    f32 l0;
    f32 len;

    len = (f32)option_CameraMove.time / (f32)option_CameraMove.duration;
    if (len < 0.0f) {
        len = 0.0f;
    }
    t = len;
    if (len > 1.0f) {
        t = 1.0f;
    }
    HuVecCopy3F(&p0, &option_CameraMove.pos);
    HuVecCopy3F(&p1, &option_CameraMove.pos2);
    HuVecCopyXYZ(&eye, (p1.x - p0.x) * t + p0.x, (p1.y - p0.y) * t + p0.y, (p1.z - p0.z) * t + p0.z);
    HuVecCopy3F(&t0, &option_CameraMove.target);
    HuVecCopy3F(&t1, &option_CameraMove.target2);
    HuVecCopyXYZ(&at, (t1.x - t0.x) * t + t0.x, (t1.y - t0.y) * t + t0.y, (t1.z - t0.z) * t + t0.z);
    HuVecCopyXYZ(&d0, t0.x - p0.x, 0.0f, t0.z - p0.z);
    HuVecCopyXYZ(&d1, t1.x - p1.x, 0.0f, t1.z - p1.z);
    s = sindf(t * 90.0f);
    if (option_CameraArcDir != 0) {
        option_AngleBlendA(&d0, &d1, s, &dir);
    } else {
        option_AngleBlendB(&d0, &d1, s, &dir);
    }
    l0 = HuVecGetLength3F(&d0);
    len = (HuVecGetLength3F(&d1) - l0) * s + l0;
    HuVecCopyXYZ(&at, len * dir.x + eye.x, (t1.y - t0.y) * t + t0.y, len * dir.z + eye.z);
    if (option_CameraMove.time > option_CameraMove.duration) {
        omDelObj(obj);
        option_CameraRotate(&option_CameraMove.pos2, &option_CameraMove.target2, &up);
        option_CameraMove.obj = NULL;
    } else {
        option_CameraMove.time++;
        option_CameraRotate(&eye, &at, &up);
    }
}

// Start a swinging camera move.
omObjData *option_CameraSwingStartA(Vec *pos, Vec *target, s32 time) {
    omObjData *obj = option_CameraPanStart(pos, target, time);

    obj->func = option_CameraSwingUpdate;
    option_CameraArcDir = 1;
    return obj;
}

// Start a swinging camera move the other way.
void option_CameraSwingStartB(Vec *pos, Vec *target, s32 time) {
    option_CameraPanStart(pos, target, time)->func = option_CameraSwingUpdate;
    option_CameraArcDir = 0;
}

// Get the angle of the line between two points.
f32 option_AngleGet(f32 fromX, f32 fromZ, f32 toX, f32 toZ) {
    return -(atan2df(toZ - fromZ, toX - fromX) - 90.0f);
}

// Blend between the angles of two directions.
void option_AngleBlendA(Vec *from, Vec *to, f32 t, Vec *out) {
    f32 a0;
    f32 a1;
    f32 b;
    f32 a;

    a0 = option_AngleGet(0.0f, 0.0f, from->x, from->z);
    if (a0 < 0.0f) {
        a0 += 360.0f;
    }
    a1 = option_AngleGet(0.0f, 0.0f, to->x, to->z);
    if (a1 < 0.0f) {
        a1 += 360.0f;
    }
    if (-from->z * to->x + from->x * to->z > 0.0f) {
        if (a1 - a0 < 0.0f) {
            b = a1;
        } else {
            b = a1 - 360.0f;
        }
        a = (b - a0) * t + a0;
        if (a < 0.0f) {
            a += 360.0f;
        }
    } else {
        if (a1 - a0 > 0.0f) {
            b = a1;
        } else {
            b = a1 + 360.0f;
        }
        a = (b - a0) * t + a0;
        if (a > 360.0f) {
            a -= 360.0f;
        }
        // a1 is not used after this, but gcc needs the check to pick the right float registers
        if (a1 > 360.0f) {
            a1 -= 360.0f;
        }
    }
    out->x = sindf(a);
    out->y = 0.0f;
    out->z = cosdf(a);
}

// Blend between the angles of two directions the other way round.
void option_AngleBlendB(Vec *from, Vec *to, f32 t, Vec *out) {
    f32 a0;
    f32 a1;
    f32 b;
    f32 a;

    a0 = option_AngleGet(0.0f, 0.0f, from->x, from->z);
    if (a0 < 0.0f) {
        a0 += 360.0f;
    }
    a1 = option_AngleGet(0.0f, 0.0f, to->x, to->z);
    if (a1 < 0.0f) {
        a1 += 360.0f;
    }
    if (-from->z * to->x + from->x * to->z > 0.0f) {
        if (a1 - a0 > 0.0f) {
            b = a1;
        } else {
            b = a1 + 360.0f;
        }
        a = (b - a0) * t + a0;
        if (a > 360.0f) {
            a -= 360.0f;
        }
        // a1 is not used after this, but gcc needs the check to pick the right float registers
        if (a1 > 360.0f) {
            a1 -= 360.0f;
        }
    } else {
        if (a1 - a0 < 0.0f) {
            b = a1;
        } else {
            b = a1 - 360.0f;
        }
        a = (b - a0) * t + a0;
        if (a < 0.0f) {
            a += 360.0f;
        }
    }
    out->x = sindf(a);
    out->y = 0.0f;
    out->z = cosdf(a);
}
