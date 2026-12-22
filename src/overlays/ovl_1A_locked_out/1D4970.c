#include "common.h"
#include "overlays/minigame.h"
#include "lockedOut.h"

void lockedOut_FloorCreate(omObjData *);
void MgStageObjSet(s32);
void lockedOut_RoomCreate(omObjData *obj);

extern s32 lockedOut_WaitTimer;
extern u16 lockedOut_TimeLeft;
extern s32 lockedOut_WinPlayer;
extern s16 lockedOut_CameraAngle;
extern s8 lockedOut_PlayersLeft;
extern s8 lockedOut_DoorCount;
extern u8 lockedOut_FirstRoundF;
extern s32 lockedOut_JingleTimer;
extern s16 lockedOut_MusicTimer;
extern s16 lockedOut_KeyNo;
extern Vec lockedOut_DoorSpots[];
void lockedOut_KeysCreate(void);
u32 lockedOut_Rand(void);
void lockedOut_KeysDestroy(void);
void MgFlowStateSet(s8);

typedef struct LockedOutPlayer {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ Vec pos;
    /* 0x18 */ s16 flags;
    /* 0x1A */ char unk1A[2];
    /* 0x1C */ u32 winVoice;
    /* 0x20 */ u8 playerNo;
    /* 0x21 */ u8 chr;
    /* 0x22 */ u8 cpuLevel;
    /* 0x23 */ u8 passedF;
    /* 0x24 */ u8 place;
    /* 0x25 */ u8 heldKey;
    /* 0x26 */ u8 grabF;
    /* 0x27 */ u8 comF;
    /* 0x28 */ u8 cpuStep;
    /* 0x29 */ u8 eyeAnim;
    /* 0x2A */ char unk2A[2];
    /* 0x2C */ u16 cpuKey;
    /* 0x2E */ u16 cpuWrongF;
    /* 0x30 */ u16 cpuDoor;
    /* 0x32 */ s16 unk32;
    /* 0x34 */ char unk34[8];
    /* 0x3C */ s16 state;
    /* 0x3E */ s16 door;
    /* 0x40 */ s16 timer;
} LockedOutPlayer;

typedef struct LockedOutTarget {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 color;
} LockedOutTarget;

typedef struct LockedOutTbl {
    u8 v[8];
} LockedOutTbl;

extern const LockedOutTbl lockedOut_ChrIndexTbl;
extern u8 lockedOut_PlayerNo;
extern Vec lockedOut_RoundSpots[];
extern omObjData *lockedOut_KeyObjsPrev[];
extern s16 lockedOut_State;
extern s16 lockedOut_DoorColor;
s32 MgPlayerStateGet(omObjData *);
void MgPlayerMain(omObjData *);
void MgPlayerSquashUpdate(omObjData *);
void Hu3DMotionOverlaySet(s16, s16, s32);
void HuMtxRotXYZF(f32 *, f32, f32, f32);
u16 lockedOut_CpuPlay(omObjData *);
void lockedOut_KeyCollide(omObjData *, u8, u8);

extern u32 lockedOut_RandSeed;

extern f32 lockedOut_FovTan;
extern f32 lockedOut_ViewMtx[4][4];
extern f32 lockedOut_ViewInvMtx[4][4];
void lockedOut_MtxInvert(f32 (*)[4], f32 (*)[4]);

typedef struct LockedOutBlock {
    /* 0x00 */ Vec pos;
    /* 0x0C */ u8 active;
    /* 0x0D */ u8 panelModel;
    /* 0x0E */ u8 model;
    /* 0x0F */ u8 keyModel;
    /* 0x10 */ u8 freeF;
    /* 0x11 */ char unk11[3];
} LockedOutBlock; // sizeof 0x14
extern LockedOutBlock lockedOut_Doors[];
extern D_800CCF58_main_Struct *D_800CCF58_main;
f32 lockedOut_AngleGet(f32, f32);
f32 lockedOut_DistGet(Vec *, Vec *);

extern omObjData *lockedOut_KeyObjs[];
extern s16 lockedOut_KeyCount;

void MgPlayerEffectPlay(omObjData *, u8, f32, f32, f32, s32, s32);

void MgPhysicsInit(void);
extern u16 D_800EC280_minigame;
extern omObjData *D_800EC598_minigame[];
void lockedOut_PlayerInit(omObjData *);

extern u8 D_800EBEB0_minigame[];
extern MgFlowData lockedOut_FlowData;
s32 omCameraViewAdd(void);
void Hu3DGridHitListInit(void *, s32);
void func_800E1804_minigame(void);
void lockedOut_CameraSet(omObjData *obj);
void lockedOut_GameObjsCreate(void);
void lockedOut_PlayersCreate(void);

// Entry point: set up the camera, doors, players and keys.
void lockedOut_OvlEntry(void) {
    omObjData *obj;
    u8 cam;

    Hu3DAnimInit(2);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 0x40);
    omInitObjMan(0x20, 0);
    omSysObjInit();
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutView);
    omSetStatBit(obj, 0xA0);
    omCameraInit(1);
    cam = omCameraViewAdd();
    ScissorSet(cam, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cam, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 8000.0f);
    func_800E1804_minigame();
    lockedOut_CameraSet(obj);
    lockedOut_GameObjsCreate();
    memset(&lockedOut_FlowData, 0, 0x28);
    lockedOut_FlowData.type = 4; // type: which start and finish messages
    MgFlowInit(&lockedOut_FlowData);
    lockedOut_PlayersCreate();
    lockedOut_KeyCount = 9;
    lockedOut_KeyNo = 0;
    lockedOut_KeysCreate();
    Hu3DBGColorSet(0, 0, 0);
    WipeCreateIn(0xFF, 0x10);
}

// Aim the camera and keep its matrices for the screen conversions.
void lockedOut_CameraSet(omObjData *obj) {
    HuCamera *camera;

    CZoom = 1400.0f;
    CRot.x = -40.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 110.0f;
    Center.z = 0.0f;
    omOutView(obj);
    camera = gCameraList;
    lockedOut_FovTan = sindf(camera->fov[0] / 2.0) / cosdf(camera->fov[0] / 2.0);
    guMtxL2F(lockedOut_ViewMtx, &camera->mtxs[0].lookAtMtx);
    guMtxL2F(lockedOut_ViewInvMtx, &camera->mtxs[0].lookAtMtx);
    lockedOut_MtxInvert(lockedOut_ViewInvMtx, lockedOut_ViewInvMtx);
}

// Multiply a vector by the rotation part of a matrix.
void lockedOut_VecRotate(HuMtx4F mtx, f32 x, f32 y, f32 z, Vec *out) {
    out->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0];
    out->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1];
    out->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2];
}

// Invert a camera matrix.
void lockedOut_MtxInvert(HuMtx4F src, HuMtx4F dst) {
    HuMtx4F m;
    f32 a;
    f32 b;
    f32 c;
    f32 det;

    Hu3DMtxCopy(m, src);
    a = m[1][1] * m[2][2] - m[1][2] * m[2][1];
    b = m[1][2] * m[2][0] - m[1][0] * m[2][2];
    c = m[1][0] * m[2][1] - m[1][1] * m[2][0];
    det = a * m[0][0] + b * m[0][1] + c * m[0][2];
    if (det != 0.0f) {
        det = 1.0f / det;
        dst[0][0] = a * det;
        dst[1][0] = b * det;
        dst[2][0] = c * det;
        dst[0][1] = (m[0][2] * m[2][1] - m[0][1] * m[2][2]) * det;
        dst[0][2] = (m[0][1] * m[1][2] - m[0][2] * m[1][1]) * det;
        dst[1][1] = (m[0][0] * m[2][2] - m[0][2] * m[2][0]) * det;
        dst[1][2] = (m[0][2] * m[1][0] - m[0][0] * m[1][2]) * det;
        dst[2][1] = (m[0][1] * m[2][0] - m[0][0] * m[2][1]) * det;
        dst[2][2] = (m[0][0] * m[1][1] - m[0][1] * m[1][0]) * det;
        dst[0][3] = dst[1][3] = dst[2][3] = 0.0f;
        dst[3][3] = 1.0f;
        lockedOut_VecRotate(dst, -m[3][0], -m[3][1], -m[3][2], (Vec *)dst[3]);
    }
}

void func_8007DFE0_main(void *, f32, f32, f32);
void func_8007DE20_main(void *, void *, void *);

// Screen position, from the middle, of a point in the world.
void lockedOut_WorldToScreen(Vec *in, Vec2f *out) {
    f32 mtx[4][4];
    f32 s;

    func_8007DFE0_main(mtx, in->x, in->y, in->z);
    func_8007DE20_main(mtx, lockedOut_ViewMtx, mtx);
    s = __builtin_fabs(mtx[3][2] * lockedOut_FovTan);
    if (s != 0.0) {
        out->x = mtx[3][0] * 160.0f / s / 1.3333334f;
        out->y = -mtx[3][1] * 120.0f / s;
    }
}

extern f32 lockedOut_ViewZ;

// World position of a point on the screen, given from the middle.
void lockedOut_ScreenToWorld(f32 x, f32 y, f32 z, Vec *out) {
    f32 mtx[4][4];
    f32 d;
    f32 s;

    d = z + lockedOut_ViewZ;
    s = __builtin_fabsf(d * lockedOut_FovTan);
    x = 2.0f * x * s * 1.3333334f;
    func_8007DFE0_main(mtx, x / 320.0f, -(2.0f * y * s / 240.0f), d);
    func_8007DE20_main(mtx, lockedOut_ViewInvMtx, mtx);
    out->x = mtx[3][0];
    out->y = mtx[3][1];
    out->z = mtx[3][2];
}

// Pick the first door color and create the room and floor objects.
void lockedOut_GameObjsCreate(void) {
    D_800EBE28_minigame = 0;
    MgStageObjSet(0);
    lockedOut_DoorColor = (f32)(s32)lockedOut_Rand() * 1.52587890625e-05 * 3.0;
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = omAddObj(5, 8, 0, -1, lockedOut_RoomCreate);
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = omAddObj(5, 1, 0, -1, lockedOut_FloorCreate);
    lockedOut_State = LOCKED_INTRO;
}

typedef struct LockedOutWork {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ char unk05[0xAF];
} LockedOutWork; // sizeof 0xB4
void MgFloorTiltScaleSet(omObjData *, f32);
void MgFloorSlowdownSet(omObjData *, f32);
void MgFloorGripSet(omObjData *, f32);
void MgObjBoxSet(omObjData *, s32, f32, f32, f32, f32);
void lockedOut_GameUpdate(omObjData *obj);

// Load the room and set up three doors.
void lockedOut_RoomCreate(omObjData *obj) {
    LockedOutWork *work = HuMemAllocTag(sizeof(LockedOutWork), 0x7918);
    s32 i;
    s32 attr;

    obj->data = work;
    memset(work, 0, sizeof(LockedOutWork));
    work->unk03 = 1;
    work->unk04 = 0;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, 10.0f);
    MgObjBoxSet(obj, 0, -600.0f, -615.0f, 600.0f, 615.0f);
    attr = 0x2D9;
    obj->model[0] = ModelRead3(0x3B0000, attr);
    obj->model[1] = ModelRead3(0x3B0003, attr);
    obj->model[6] = ModelRead3(0x3B0010, 0x2DD);
    obj->model[7] = ModelRead3(0x3B0011, 0x2DD);
    for (i = 0; i < 3; i++) {
        lockedOut_Doors[i].pos.x = lockedOut_DoorSpots[i * 3].x;
        lockedOut_Doors[i].pos.y = lockedOut_DoorSpots[i * 3].y;
        lockedOut_Doors[i].pos.z = lockedOut_DoorSpots[i * 3].z;
        lockedOut_Doors[i].active = 0;
        lockedOut_Doors[i].freeF = 1;
        lockedOut_Doors[i].panelModel = obj->model[i + 2] = ModelRead3((lockedOut_DoorColor + 4) | 0x3B0000, attr);
        Hu3DModelPosSet(obj->model[i + 2], lockedOut_Doors[i].pos.x, lockedOut_Doors[i].pos.y, lockedOut_Doors[i].pos.z);
        Hu3DMotionSpeedSet(obj->model[i + 2], 0.0f);
        lockedOut_Doors[i].keyModel = ModelRead(7, 0x2DD);
        Hu3DMotionSpeedSet(lockedOut_Doors[i].keyModel, 0.0f);
        Hu3DModelRotSet(lockedOut_Doors[i].keyModel, 90.0f, 0.0f, 0.0f);
        lockedOut_Doors[i].model = Hu3DModelLink(obj->model[6]);
        Hu3DModelAttrChange(lockedOut_Doors[i].model, 4, 4);
        Hu3DMotionSpeedSet(lockedOut_Doors[i].model, 0.0f);
    }
    obj->model[5] = ModelRead3(0x3B000A, 0x2B9);
    obj->func = lockedOut_GameUpdate;
}

/* LockedOutWork is defined above lockedOut_RoomCreate */

// Set the limits of the floor.
void lockedOut_FloorCreate(omObjData *obj) {
    LockedOutWork *work = HuMemAllocTag(sizeof(LockedOutWork), 0x7918);

    obj->data = work;
    memset(work, 0, sizeof(LockedOutWork));
    work->unk03 = 1;
    work->unk04 = 0;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, 10.0f);
    MgObjBoxSet(obj, 0, -600.0f, -615.0f, 600.0f, 665.0f);
    obj->func = NULL;
}

#define LO_PLAYER(i) ((LockedOutPlayer *)((func_800E1BA8_minigame_ObjData *)D_800EC598_minigame[i]->data)->unk158)

// Messages, timer, the next round after each elimination, and the result.
void lockedOut_GameUpdate(omObjData *obj) {
    LockedOutPlayer *p;
    f32 s;
    f32 c;
    s32 i;
    s32 j;
    s32 found;
    u8 cnt;
    s32 n;
    s32 attr;

    cnt = 0;
    switch (lockedOut_State) {
        case LOCKED_INTRO:
            GMesCreate(7);
            lockedOut_TimeLeft = 300;
            lockedOut_State++;
            lockedOut_MusicTimer = 20;
        case LOCKED_START:
            if (--lockedOut_MusicTimer == 0) {
                HuAudSeqPlay(0x35);
            }
            if (GMesStatGet() == 0) {
                MgFlowStateSet(2);
                lockedOut_State++;
                GMesCreate(0x1A, (lockedOut_TimeLeft + 29) / 30, 0xA0, 0x20);
                HuAudFXPlay(0xE);
                HuAudSeqPlay(0x35);
            }
            break;
        case LOCKED_PLAY:
            n = 0;
            for (i = 0; i < lockedOut_DoorCount; i++) {
                n += lockedOut_Doors[i].freeF == 0;
            }
            if (n >= lockedOut_PlayersLeft - 1) {
                lockedOut_State = LOCKED_JUDGE;
            }
            lockedOut_TimeLeft--;
            GMesTimerValueSet((lockedOut_TimeLeft + 29) / 30);
            if (lockedOut_TimeLeft == 0) {
                lockedOut_State = LOCKED_JUDGE;
            }
            break;
        case LOCKED_JUDGE:
            lockedOut_PlayersLeft = 0;
            lockedOut_WinPlayer = -1;
            for (i = 0; i < 4; i++) {
                if (LO_PLAYER(i)->passedF != 0) {
                    lockedOut_PlayersLeft++;
                    cnt++;
                    lockedOut_WinPlayer = i;
                }
                if (LO_PLAYER(i)->state != 0 && LO_PLAYER(i)->state < 5) {
                    break;
                }
            }
            if (i >= 4) {
                for (i = 0; i < 4; i++) {
                    p = LO_PLAYER(i);
                    if (p->passedF == 0 && p->place == 0) {
                        p->place = cnt;
                    }
                }
                if (lockedOut_PlayersLeft >= 2) {
                    WipeCreateOut(12, 30);
                    lockedOut_State = LOCKED_ROUND_WIPE;
                    lockedOut_FirstRoundF = 0;
                } else {
                    GMesTimerEnd();
                    GMesCreate(0x12);
                    HuAudSeqFadeOut(120);
                    lockedOut_State = LOCKED_WINNER;
                }
            }
            break;
        case LOCKED_ROUND_WIPE:
            if (WipeStatGet() == 0) {
                Hu3DModelKill(obj->model[1]);
                attr = 0x2B9;
                obj->model[1] = ModelRead3(0x3B0002, 0x2B9);
                lockedOut_DoorColor = (f32)(s32)lockedOut_Rand() * 1.52587890625e-05 * 3.0;
                lockedOut_DoorCount = 2;
                for (i = 0; i < 3; i++) {
                    if (obj->model[i + 2] != 0) {
                        Hu3DModelKill(obj->model[i + 2]);
                        Hu3DModelKill(lockedOut_Doors[i].model);
                        obj->model[i + 2] = 0;
                        lockedOut_Doors[i].freeF = 0;
                    }
                    if (i < 2) {
                        lockedOut_Doors[i].pos.x = lockedOut_DoorSpots[i * 3 + 1].x;
                        lockedOut_Doors[i].pos.y = lockedOut_DoorSpots[i * 3 + 1].y;
                        lockedOut_Doors[i].pos.z = lockedOut_DoorSpots[i * 3 + 1].z;
                        lockedOut_Doors[i].active = 0;
                        lockedOut_Doors[i].freeF = 1;
                        if (lockedOut_PlayersLeft == 2) {
                            lockedOut_Doors[i].panelModel = obj->model[i + 2] = ModelRead3((lockedOut_DoorColor + 13) | 0x3B0000, (u16)attr);
                        } else {
                            lockedOut_Doors[i].panelModel = obj->model[i + 2] = ModelRead3((lockedOut_DoorColor + 4) | 0x3B0000, (u16)attr);
                        }
                        if (lockedOut_PlayersLeft == 2) {
                            lockedOut_Doors[i].model = Hu3DModelLink(obj->model[7]);
                        } else {
                            lockedOut_Doors[i].model = Hu3DModelLink(obj->model[6]);
                        }
                        Hu3DMotionSpeedSet(lockedOut_Doors[i].model, 0.0f);
                        Hu3DMotionSpeedSet(lockedOut_Doors[i].keyModel, 0.0f);
                        Hu3DMotionTimeSet(lockedOut_Doors[i].keyModel, 0.0f);
                        Hu3DModelAttrChange(lockedOut_Doors[i].keyModel, 4, 4);
                        Hu3DModelPosSet(obj->model[i + 2], lockedOut_Doors[i].pos.x, lockedOut_Doors[i].pos.y, lockedOut_Doors[i].pos.z);
                        Hu3DMotionSpeedSet(obj->model[i + 2], 0.0f);
                    }
                }
                Hu3DModelKill(obj->model[5]);
                obj->model[5] = ModelRead3((14 - lockedOut_PlayersLeft) | 0x3B0000, (u16)attr);
                lockedOut_KeysDestroy();
                lockedOut_KeyCount = (lockedOut_PlayersLeft - 1) * 3;
                lockedOut_KeyNo = 0;
                lockedOut_KeysCreate();
                GMesTimerValueSet(10);
                WipeCreateIn(12, 30);
                lockedOut_State++;
            }
            break;
        case LOCKED_ROUND_BEGIN:
            if (WipeStatGet() == 0) {
                lockedOut_TimeLeft = 300;
                lockedOut_State = LOCKED_PLAY;
            }
            break;
        case LOCKED_WINNER:
            if (lockedOut_WinPlayer != -1) {
                if (lockedOut_CameraAngle != 0) {
                    s = sindf(lockedOut_CameraAngle * 0.5);
                    c = cosdf(lockedOut_CameraAngle * 0.5);
                    CZoom = (s * 47.0 + 23.0) * 20.0;
                    CRot.x = -(s * 22.0 + 18.0);
                    Center.x = c * lockedOut_Doors[LO_PLAYER(lockedOut_WinPlayer)->door].pos.x;
                    Center.y = (s * 1.5 + 4.0) * 20.0;
                    Center.z = c * lockedOut_Doors[LO_PLAYER(lockedOut_WinPlayer)->door].pos.z;
                    lockedOut_CameraAngle -= 6;
                }
            }
            if (lockedOut_WinPlayer == -1 && lockedOut_FirstRoundF != 0) {
                for (i = 0; i < 4; i++) {
                    LO_PLAYER(i)->place = 3;
                }
            } else {
                cnt = 0;
                for (j = 0; j < 4; j++) {
                    found = 0;
                    for (i = 0; i < 4; i++) {
                        p = LO_PLAYER(i);
                        if (p->place == j) {
                            p->place = cnt;
                            found = 1;
                        }
                    }
                    cnt += found;
                }
            }
            if (GMesStatGet() == 0) {
                if (lockedOut_WinPlayer == -1) {
                    lockedOut_WaitTimer = 0x9F;
                } else {
                    lockedOut_WaitTimer = 0x71;
                }
                lockedOut_JingleTimer = 15;
                lockedOut_State++;
                MgFlowStateSet(4);
            }
            break;
        case LOCKED_RESULT:
            if (--lockedOut_WaitTimer == 0) {
                lockedOut_State++;
            }
            if (--lockedOut_JingleTimer == 0) {
                if (lockedOut_WinPlayer == -1) {
                    HuAudSeqPlay(0x6C);
                } else {
                    HuAudSeqPlay(0x65);
                }
            }
            break;
        case LOCKED_FADE:
            if (lockedOut_WaitTimer != 0) {
                if (--lockedOut_WaitTimer == 0) {
                    lockedOut_State++;
                }
            } else {
                MgFlowStateSet(5);
                lockedOut_WaitTimer = 16;
                WipeCreateOut(0, (s16)lockedOut_WaitTimer);
                HuAudSeqFadeOut((s16)lockedOut_WaitTimer);
                HuAudFXFadeOutAll((s16)lockedOut_WaitTimer);
            }
            break;
        case LOCKED_EXIT:
            HuAudSeqStop();
            omOvlReturnEx(1);
            break;
    }
    if (D_800D530C_main == 1 && WipeStatGet() == 0) {
        lockedOut_State = LOCKED_FADE;
    }
}

// Keep an object out of the way of an opening door.
void lockedOut_DoorPush(omObjData *obj) {
    Vec pos;
    LockedOutBlock *block;
    f32 radius;
    f32 angle;
    f32 size;
    s32 i;

    for (i = 0; i < 3; i++) {
        block = &lockedOut_Doors[i];
        if (!block->active) {
            continue;
        }
        size = D_800CCF58_main[HmfModelData[block->model].unk02].unk02;
        radius = HmfModelData[block->model].unk40 * 175.0 / size + 50.0;
        pos.x = block->pos.x - 86.5;
        pos.y = block->pos.y;
        pos.z = block->pos.z;
        if (radius < lockedOut_DistGet(&pos, &obj->trans)) {
            continue;
        }
        angle = lockedOut_AngleGet(pos.x - obj->trans.x, pos.z - obj->trans.z);
        obj->trans.x = pos.x - radius * sindf(angle);
        obj->trans.z = pos.z - radius * cosdf(angle);
    }
}

// Create the four player objects.
void lockedOut_PlayersCreate(void) {
    s32 i;

    MgPhysicsInit();
    MgShadowTypeSet(1);
    D_800EC280_minigame = 0;
    for (i = 0; i < 4; i++) {
        D_800EC598_minigame[D_800EC280_minigame++] = omAddObj(2, 15, 50, -1, lockedOut_PlayerInit);
    }
}

const LockedOutTbl lockedOut_ChrIndexTbl = { { 0, 1, 2, 3, 4, 5, 6, 7 } };

typedef struct LockedSetupMot {
    s32 v[3][8];
} LockedSetupMot;

typedef struct LockedSetupEnt {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ char unk0C[0x10];
    /* 0x1C */ s32 winVoice;
    /* 0x20 */ u8 playerNo;
    /* 0x21 */ s8 chr;
    /* 0x22 */ u8 cpuLevel;
    /* 0x23 */ u8 passedF;
    /* 0x24 */ u8 place;
    /* 0x25 */ u8 heldKey;
    /* 0x26 */ u8 grabF;
    /* 0x27 */ u8 comF;
    /* 0x28 */ u8 cpuStep;
    /* 0x29 */ u8 eyeAnim;
    /* 0x2A */ u8 mouthAnim;
    /* 0x2B */ u8 unk2B;
} LockedSetupEnt;

typedef struct LockedSetupWork {
    /* 0x000 */ char unk000[0x3C];
    /* 0x03C */ f32 unk3C;
    /* 0x040 */ char unk040[8];
    /* 0x048 */ f32 unk48;
    /* 0x04C */ char unk04C[4];
    /* 0x050 */ u16 unk50;
    /* 0x052 */ char unk052[0x9A];
    /* 0x0EC */ s32 unkEC;
    /* 0x0F0 */ char unk0F0[0x68];
    /* 0x158 */ LockedSetupEnt *unk158;
} LockedSetupWork;

extern s32 D_800A178C_main[][6];
extern u8 lockedOut_PlayerOrder[];
extern Vec lockedOut_StartSpots[];
extern f32 lockedOut_StartRots[];
void lockedOut_PlayerUpdate(omObjData *obj);
void MgPlayerHitFlagSet(omObjData *, s32, s32);

// Create a player at their starting spot and load their motions.
void lockedOut_PlayerInit(omObjData *obj) {
    LockedOutTbl idx = lockedOut_ChrIndexTbl;
    LockedSetupMot mot = {
        {
            { 165, 165, 165, 165, 165, 165, 165, 28 },
            { 166, 166, 166, 166, 166, 166, 166, 29 },
            { 164, 164, 164, 164, 164, 164, 164, 27 },
        },
    };
    LockedSetupWork *data;
    LockedSetupEnt *e;
    u8 player;
    s8 chr;
    u32 m0;
    u32 m2;
    u32 m1;

    player = lockedOut_PlayerOrder[lockedOut_PlayerNo * 2];
    chr = GwPlayer[player].chr;
    m0 = D_800A178C_main[chr][0];
    m1 = D_800A178C_main[chr][1];
    m2 = D_800A178C_main[chr][2];
    MgPlayerCreate(obj, m0, m1, player, 0x2D9, 0x2D9);
    obj->model[9] = ModelRead3(m0 | m2, 0x2ED);
    data = obj->data;
    data->unk50 &= ~1;
    data->unkEC = 0;
    obj->trans.x = lockedOut_StartSpots[lockedOut_PlayerNo].x;
    obj->trans.y = lockedOut_StartSpots[lockedOut_PlayerNo].y;
    obj->trans.z = lockedOut_StartSpots[lockedOut_PlayerNo].z;
    data->unk3C = lockedOut_StartRots[lockedOut_PlayerNo];
    switch (m0 >> 16) {
        case 6:
            data->unk48 *= 1.25f;
            break;
        case 4:
            data->unk48 *= 1.1f;
            break;
        case 5:
            data->unk48 *= 1.2f;
            break;
    }
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->trans.x = lockedOut_StartSpots[lockedOut_PlayerNo].x;
    obj->trans.y = lockedOut_StartSpots[lockedOut_PlayerNo].y;
    obj->trans.z = lockedOut_StartSpots[lockedOut_PlayerNo].z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    data->unk158 = HuMemAllocTag(0x4C, 0x7918);
    memset(data->unk158, 0, 0x4C);
    e = data->unk158;
    e->playerNo = player;
    e->chr = chr;
    e->comF = GwPlayer[player].stat & 1;
    e->cpuLevel = GwPlayer[player].cpu_difficulty;
    e->winVoice = m0 | 0x2F;
    e->passedF = 0;
    e->place = 0;
    e->x = obj->trans.x;
    e->y = obj->trans.y;
    e->z = obj->trans.z;
    e->heldKey = 0;
    e->cpuStep = 0;
    e->unk2B = HuCharTexAnimLoad(obj->model[9], 2, idx.v[chr], m0 | mot.v[2][chr]);
    e->eyeAnim = HuSprAnimDataLoad(m0 | mot.v[0][chr]);
    e->mouthAnim = HuSprAnimDataLoad(m0 | mot.v[1][chr]);
    Hu3DModelDynamicFree(obj->model[9]);
    MgPlayerHitFlagSet(obj, 0, 2);
    data->unk50 |= 0x8000;
    obj->func = lockedOut_PlayerUpdate;
    obj->model[3] = ModelRead3(3, 0x2DD);
    obj->model[6] = ModelRead3(5, 0x2DD);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 1, HuCharDataIdGet(chr, 1), 1, 0);
    MgPlayerMotionRegisterData(obj, 2, HuCharDataIdGet(chr, 2), 1, 0);
    MgPlayerMotionRegisterData(obj, 5, HuCharDataIdGet(chr, 3), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x11, HuCharDataIdGet(chr, 0xE), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x20, HuCharDataIdGet(chr, 0x22), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x1E, HuCharDataIdGet(chr, 0x20), 2, 0);
    MgPlayerMotionRegisterData(obj, 0x1F, HuCharDataIdGet(chr, 0x21), 2, 0);
    MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x2F), 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0xF, HuCharDataIdGet(chr, 0x38), 1, 0x64);
    switch (m0 >> 16) {
        case 2:
        case 5:
        case 7:
            MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x39), 1, 0x3C);
            break;
        case 3:
        case 4:
        case 6:
        case 8:
        case 9:
            MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x3A), 1, 0x3C);
            break;
    }
    MgPlayerMotionRegisterData(obj, 0x26, HuCharDataIdGet(chr, 0x8D), 1, 0);
    MgPlayerMotionRegisterData(obj, 0x27, HuCharDataIdGet(chr, 0x8E), 0, 0);
    MgPlayerMotionSet(obj, 0);
    lockedOut_PlayerNo++;
}

typedef struct LockedOutInitMot {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ char unk4[8];
} LockedOutInitMot;

typedef struct LockedOutInitWork {
    /* 0x000 */ char unk000[0x3C];
    /* 0x03C */ f32 unk3C;
    /* 0x040 */ char unk040[0xC];
    /* 0x04C */ f32 unk4C;
    /* 0x050 */ char unk050[2];
    /* 0x052 */ u8 unk52;
    /* 0x053 */ char unk053[4];
    /* 0x057 */ u8 unk57;
    /* 0x058 */ char unk058[1];
    /* 0x059 */ u8 unk59;
    /* 0x05A */ char unk05A[0x42];
    /* 0x09C */ f32 unk9C;
    /* 0x0A0 */ f32 unkA0;
    /* 0x0A4 */ f32 unkA4;
    /* 0x0A8 */ char unk0A8[4];
    /* 0x0AC */ f32 unkAC;
    /* 0x0B0 */ char unk0B0[4];
    /* 0x0B4 */ f32 unkB4;
    /* 0x0B8 */ char unk0B8[0x14];
    /* 0x0CC */ f32 unkCC;
    /* 0x0D0 */ u16 unkD0;
    /* 0x0D2 */ char unk0D2[0x16];
    /* 0x0E8 */ LockedOutInitMot *unkE8;
    /* 0x0EC */ char unk0EC[0x70];
} LockedOutInitWork; // size 0x15C

void MgPlayerFallSpeedSet(omObjData *, f32);
void MgPlayerRadiusSet(omObjData *, f32);
void MgPlayerHeightSet(omObjData *, f32);
void MgPlayerPunchReachSet(omObjData *, f32);

// Allocate a player's data and model.
void lockedOut_PlayerDataAlloc(omObjData *obj, u32 dataNum, u32 dataNum2, u16 player, u16 attr) {
    LockedOutInitWork *work;
    s32 i;

    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    obj->data = HuMemAllocTag(sizeof(LockedOutInitWork), 0x7918);
    memset(obj->data, 0, sizeof(LockedOutInitWork));
    work = obj->data;
    work->unkE8 = HuMemAllocTag(obj->mtncnt * sizeof(LockedOutInitMot), 0x7918);
    memset(work->unkE8, 0, obj->mtncnt * sizeof(LockedOutInitMot));
    obj->model[0] = ModelRead3(dataNum | dataNum2, attr);
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
    }
    for (i = 0; i < obj->mtncnt; i++) {
        work->unkE8[i].unk0 = work->unkE8[i].unk2 = 0;
    }
    work->unk57 = GwPlayer[player].pad;
    work->unk52 = 0;
    work->unkB4 = 1.0f;
    work->unkD0 = 0xFFFF;
    work->unk4C = 0.5f;
    work->unkCC = 1.0f;
    work->unkA0 = work->unk9C = work->unkA4 = 0.0f;
    work->unk59 = player;
    work->unk3C = atan2df(-obj->trans.x, -obj->trans.z);
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    MgPlayerFallSpeedSet(obj, 1000.0f);
    switch (dataNum >> 16) {
        case 6:
            work->unkAC = 0.8f;
            break;
        case 5:
            work->unkAC = 0.9f;
            break;
        case 4:
        default:
            work->unkAC = 1.0f;
            break;
    }
}

// Per frame: run, grab and throw keys, open a door and go through it.
void lockedOut_PlayerUpdate(omObjData *obj) {
    LockedOutTbl tbl = lockedOut_ChrIndexTbl;
    Vec pos;
    s32 flags;
    func_800E1BA8_minigame_ObjData *data;
    LockedOutPlayer *p;
    LockedOutBlock *blk;
    omObjData *other;
    LockedOutTarget *target;
    u16 *btn;
    u16 held;
    s32 pad;
    s32 hit;
    s32 i;
    f32 angle;
    f32 radius;
    f32 frame;
    s32 tmp;

    data = obj->data;
    p = (LockedOutPlayer *)data->unk158;
    pad = (u8)data->unk57;
    hit = 0;
    if (lockedOut_State != LOCKED_PLAY) {
        D_800D20A1_main[(u8)pad] = 0;
        D_800CBB6E_main[(u8)pad] = 0;
        D_800D5558_main[(u8)pad] = 0;
        D_800CDA7C_main[(u8)pad] = 0;
    }
    switch (lockedOut_State) {
        case LOCKED_INTRO:
            p->door = 0;
            p->state = PLAYER_RUN;
            p->timer = 0;
            p->cpuKey = p->cpuWrongF = p->cpuDoor = p->unk32 = 0;
            p->cpuStep = 0;
            break;
        case LOCKED_START:
            break;
        case LOCKED_PLAY:
            if (p->comF != 0 && p->state == PLAYER_RUN) {
                D_800D20A1_main[(u8)pad] = 0;
                D_800CBB6E_main[(u8)pad] = 0;
                D_800D5558_main[(u8)pad] = 0;
                D_800CDA7C_main[(u8)pad] = 0;
                lockedOut_CpuPlay(obj);
            }
            break;
        case LOCKED_JUDGE:
            if (p->heldKey != 0) {
                hit = 1;
            }
            if (p->passedF == 0) {
                MgPlayerMotionSet(obj, 15);
            }
            lockedOut_PlayerNo = 0;
            break;
        case LOCKED_ROUND_WIPE:
            if (p->passedF == 0 && p->timer == 0) {
                HuAudFXPlayPlayer(p->chr + 0x287, data->unk59);
                p->timer = 1;
            }
            if (WipeStatGet() == 0) {
                if (p->passedF == 0) {
                    Hu3DModelAttrChange(obj->model[0], 4, 4);
                    Hu3DModelAttrChange(obj->model[1], 4, 4);
                    data->unk50 |= 0x600;
                    p->state = PLAYER_ROUND_END;
                    return;
                }
                obj->trans.x = lockedOut_RoundSpots[lockedOut_PlayerNo].x;
                obj->trans.y = lockedOut_RoundSpots[lockedOut_PlayerNo].y;
                obj->trans.z = lockedOut_RoundSpots[lockedOut_PlayerNo++].z;
                data->unk3C = 180.0f;
                data->unk40 = 0;
                data->unk50 &= ~0x200;
                p->passedF = 0;
                p->door = 0;
                p->state = PLAYER_RUN;
                p->cpuKey = p->cpuWrongF = p->cpuDoor = p->unk32 = 0;
                p->cpuStep = 0;
            }
            break;
        case LOCKED_ROUND_BEGIN:
            data->unk3C = 180.0f;
            break;
        case LOCKED_WINNER:
            if (p->passedF != 0) {
                if (p->timer == 0) {
                    p->timer = 1;
                    HuAudFXPlayPlayer(0x3D7, data->unk59);
                }
                Hu3DMotionSpeedSet(lockedOut_Doors[p->door].model, 1.0f);
                lockedOut_Doors[p->door].active = 1;
                data->unk3C = 0.0f;
                Hu3DMotionSpeedSet(obj->model[0], 1.0f);
            }
            if (p->state != PLAYER_ROUND_END) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                tmp = obj->model[0];
                obj->model[0] = obj->model[9];
                obj->model[9] = tmp;
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                MgPlayerMotionSet(obj, 0);
            }
            p->state = PLAYER_ROUND_END;
            break;
        case LOCKED_RESULT:
            if (p->passedF == 1) {
                CharVoicePlay(p->winVoice);
                GwPlayer[data->unk59].bonusCoin += 10;
                GwPlayer[data->unk59].bonusCoin = p->place;
                MgPlayerMotionSet(obj, 13);
                HuCharTexAnimStart(obj->model[0], 2, tbl.v[p->chr], p->eyeAnim);
                p->passedF++;
            } else if (p->passedF == 0) {
                GwPlayer[data->unk59].bonusCoin = p->place;
                p->passedF--;
            }
            break;
        case LOCKED_FADE:
            if (data != NULL) {
                HuMemFree((void *)data->unk158);
                obj->data = NULL;
                obj->func = NULL;
            }
            return;
        case LOCKED_EXIT:
            return;
    }
    held = D_800D5558_main[pad];
    flags = MgPlayerStateGet(obj);
    p->pos.x = obj->trans.x;
    p->pos.y = obj->trans.y;
    p->pos.z = obj->trans.z;
    if (p->heldKey != 0) {
        D_800D5558_main[pad] &= 0xBFFF;
    } else {
        HmfModelData[obj->model[0]].unk06 = 0xFF;
    }
    blk = &lockedOut_Doors[p->door];
    switch (p->state) {
        case PLAYER_RUN:
            if (flags & 0x200000) {
                D_800D20A1_main[(u8)pad] = 0;
                D_800CBB6E_main[(u8)pad] = 0;
                D_800D5558_main[(u8)pad] = 0;
                D_800CDA7C_main[(u8)pad] = 0;
                data->unk40 = 0;
                frame = HmfModelData[obj->model[0]].unk40;
                if (frame >= D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02) {
                    p->grabF = 0;
                    if (p->heldKey != 0) {
                        Hu3DMotionOverlaySet(obj->model[0], obj->motion[38], 0);
                    }
                } else if (p->heldKey == 0) {
                    if (fabs(frame - 15.0) <= 1.0) {
                        hit = 1;
                    }
                }
            } else {
                p->grabF = 0;
            }
            if (held & 0x8000) {
                if (p->heldKey == 0) {
                    if (p->grabF == 0) {
                        if (MgPlayerMotionSet(obj, 0x27)) {
                            Hu3DMotionTimeSet(obj->model[0], 0.0f);
                            p->grabF = 1;
                        }
                    }
                } else {
                    hit = 1;
                }
            }
            if ((flags & 0x8000) && p->heldKey != 0) {
                hit = 1;
            }
            MgPlayerMain(obj);
            if (p->heldKey != 0) {
                for (i = 0; i < 3; i++) {
                    if (lockedOut_Doors[i].freeF != 0) {
                        other = lockedOut_KeyObjsPrev[p->heldKey];
                        target = other->data;
                        if (target->color == lockedOut_DoorColor) {
                            if (!(lockedOut_DistGet(&obj->trans, &lockedOut_Doors[i].pos) > data->unk48 + 20.0)) {
                                Hu3DModelAttrChange(lockedOut_Doors[i].model, 4, 0);
                                Hu3DModelAttrChange(lockedOut_Doors[i].panelModel, 4, 4);
                                hit = 1;
                                Hu3DModelPosSet(lockedOut_Doors[i].model, lockedOut_Doors[i].pos.x, lockedOut_Doors[i].pos.y, lockedOut_Doors[i].pos.z);
                                Hu3DMotionSpeedSet(lockedOut_Doors[i].keyModel, 1.0f);
                                Hu3DModelAttrChange(lockedOut_Doors[i].keyModel, 4, 0);
                                Hu3DModelPosSet(lockedOut_Doors[i].keyModel, lockedOut_Doors[i].pos.x, lockedOut_Doors[i].pos.y + 200.0, lockedOut_Doors[i].pos.z);
                                HuAudFXPlayPlayer(0x3D9, 4);
                                lockedOut_Doors[i].freeF = 0;
                                p->passedF = 1;
                                p->state = PLAYER_TO_DOOR;
                                p->door = i;
                                data->unk50 |= 0x200;
                                Hu3DModelAttrChange(other->model[0], 4, 4);
                                target->state = KEY_USED;
                            }
                        }
                    }
                }
            }
            lockedOut_KeyCollide(obj, 1, hit);
            lockedOut_DoorPush(obj);
            pos.x = -610.5f;
            pos.y = 0.0f;
            pos.z = -607.0f;
            if (lockedOut_DistGet(&pos, &obj->trans) <= data->unk48 + 90.0) {
                angle = lockedOut_AngleGet(pos.x - obj->trans.x, pos.z - obj->trans.z);
                obj->trans.x = pos.x - (data->unk48 + 90.0) * sindf(angle);
                obj->trans.z = pos.z - (data->unk48 + 90.0) * cosdf(angle);
            }
            pos.x = 610.5f;
            pos.y = 0.0f;
            pos.z = -607.0f;
            if (lockedOut_DistGet(&pos, &obj->trans) <= data->unk48 + 80.0) {
                angle = lockedOut_AngleGet(pos.x - obj->trans.x, pos.z - obj->trans.z);
                obj->trans.x = pos.x - (data->unk48 + 90.0) * sindf(angle);
                obj->trans.z = pos.z - (data->unk48 + 90.0) * cosdf(angle);
            }
            break;
        case PLAYER_TO_DOOR:
            MgPlayerMotionSet(obj, 1);
            data->unk3C = 180.0f;
            angle = lockedOut_AngleGet(obj->trans.x - (blk->pos.x + data->unk48 * 1.75), obj->trans.z - (blk->pos.z + data->unk48 * 1.4));
            obj->trans.x = p->pos.x - sindf(angle) * 4.0;
            obj->trans.z = p->pos.z - cosdf(angle) * 4.0;
            pos.x = blk->pos.x + data->unk48 * 1.75;
            pos.y = blk->pos.y;
            pos.z = blk->pos.z + data->unk48 * 1.4;
            if (lockedOut_DistGet(&obj->trans, &pos) < 5.0) {
                Hu3DMotionSpeedSet(blk->model, 0.5f);
                HuAudFXPlayPlayer(0x3D7, data->unk59);
                blk->active = 1;
                data->unk3C = 180.0f;
                p->state++;
            }
            break;
        case PLAYER_OPEN_DOOR:
            if (data->unk3C < 250.0) {
                data->unk3C += 6.0;
            } else {
                MgPlayerMotionSet(obj, 0);
            }
            if (HmfModelData[blk->model].unk40 >= D_800CCF58_main[HmfModelData[blk->model].unk02].unk02) {
                p->state++;
                p->timer = 30;
            }
            break;
        case PLAYER_GO_THROUGH:
            MgPlayerMotionSet(obj, 1);
            if (data->unk3C > 180.0) {
                data->unk3C += -3.0;
            }
            angle = data->unk3C;
            if (p->chr == 4 || p->chr == 5) {
                radius = 10.2f;
            } else {
                radius = 6.8f;
            }
            obj->trans.x = radius * sindf(angle) + p->pos.x;
            obj->trans.z = radius * cosdf(angle) + p->pos.z;
            if (--p->timer == 0) {
                HuAudFXPlayPlayer(0x3D8, data->unk59);
                p->state++;
            }
            break;
        case PLAYER_CLOSE_DOOR:
            Hu3DMotionSpeedSet(blk->model, 0.0f);
            Hu3DMotionTimeSet((s16)blk->model, HmfModelData[blk->model].unk40 - 1.5);
            if (HmfModelData[blk->model].unk40 < 0.0) {
                Hu3DMotionTimeSet((s16)blk->model, 0.0f);
                omVibrate(data->unk59, 2, 3, 10);
                blk->active = 0;
                p->state++;
            }
            break;
        case PLAYER_GONE:
            return;
        case PLAYER_ROUND_END:
            if (p->passedF == 0) {
                lockedOut_KeyCollide(obj, 1, hit);
                lockedOut_DoorPush(obj);
            }
            break;
    }
    p->flags = flags;
    if (p->state != PLAYER_RUN) {
        HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, data->unk3C, 0.0f);
        MgPlayerMotionUpdate(obj);
        MgPlayerSquashUpdate(obj);
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 1.0f, obj->trans.z);
}

// Start an effect on the first of models 9 to 11 that is free.
void lockedOut_EffectSpawn(omObjData *obj, f32 x, f32 y, f32 z) {
    s32 i;

    for (i = 9; i < 12; i++) {
        if (HmfModelData[obj->model[i]].unk18 & 4) {
            MgPlayerEffectPlay(obj, i, x, y, z, 0, 0);
            break;
        }
    }
}

void lockedOut_PlayerDataGet(omObjData *arg0, func_800E1BA8_minigame_ObjData **arg1, s32 *arg2);
typedef struct LockedOutBallWork2 {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 grabbableF;
    /* 0x02 */ u8 color;
    /* 0x03 */ u8 timer;
    /* 0x04 */ f32 radius;
    /* 0x08 */ f32 velX;
    /* 0x0C */ f32 velY;
    /* 0x10 */ f32 velZ;
    /* 0x14 */ omObjData *holder;
} LockedOutBallWork2;

#define LO_RAND(n) ((s32)((f32)(s32)lockedOut_Rand() * 1.52587890625e-05 * (n)))

// CPU: fetch a key, usually of the right color, and take it to a door.
u16 lockedOut_CpuPlay(omObjData *obj) {
    func_800E1BA8_minigame_ObjData *data;
    LockedOutPlayer *p;
    f32 unused[4][4];
    omObjData *holder;
    LockedOutBlock *blk;
    LockedOutBallWork2 *ball;
    omObjData *target;
    f32 angle;
    s16 pad;
    u8 idx;
    s32 i;
    u16 buttons;

    lockedOut_PlayerDataGet(obj, &data, (s32 *)&p);
    pad = data->unk57;
    MgPlayerStateGet(obj);
    switch (p->cpuStep) {
        case 0:
            if (p->heldKey != 0) {
                D_800D5558_main[pad] |= 0x8000;
            }
            p->cpuKey = 0;
            p->cpuWrongF = 0;
            idx = LO_RAND(lockedOut_KeyCount);
            target = lockedOut_KeyObjs[idx];
            ball = target->data;
            if (ball->color != lockedOut_DoorColor) {
                if (LO_RAND(100.0) < p->cpuLevel * 5 + 5) {
                    break;
                }
                p->cpuWrongF = 1;
            }
            p->cpuKey = idx;
            p->cpuStep++;
            break;
        case 1:
            target = lockedOut_KeyObjs[p->cpuKey];
            ball = target->data;
            if (p->heldKey != 0) {
                p->cpuStep = 2;
                break;
            }
            if (ball->state == KEY_HELD) {
                holder = ball->holder;
                angle = lockedOut_AngleGet(holder->trans.x - obj->trans.x, holder->trans.z - obj->trans.z);
                if (lockedOut_DistGet(&obj->trans, &holder->trans) < data->unk48 * 2.2 + data->unk64) {
                    D_800D5558_main[pad] |= 0x4000;
                }
                for (i = 0; i < lockedOut_KeyNo; i++) {
                    ball = lockedOut_KeyObjs[i]->data;
                    if (ball->color == lockedOut_DoorColor && ball->state == KEY_FREE) {
                        break;
                    }
                }
                if (i < lockedOut_KeyNo && LO_RAND(100.0) < p->cpuLevel * 5 + 5) {
                    p->cpuStep = 0;
                }
            } else if (ball->state == KEY_USED) {
                p->cpuStep = 0;
                break;
            } else {
                angle = lockedOut_AngleGet(target->trans.x - obj->trans.x, target->trans.z - obj->trans.z);
                if (lockedOut_DistGet(&obj->trans, &target->trans) <= data->unk48 + ball->radius + 2.0 && fabs(angle - data->unk3C) < 40.0) {
                    D_800D5558_main[pad] |= 0x8000;
                }
            }
            goto stick;
        case 2:
            if (p->heldKey != p->cpuKey + 1) {
                D_800D5558_main[pad] |= 0x8000;
                p->cpuStep = 1;
                break;
            }
            p->cpuDoor = LO_RAND((s16)(lockedOut_KeyCount / 3));
            if (lockedOut_Doors[p->cpuDoor].freeF == 0) {
                break;
            }
            p->cpuStep++;
        case 3:
            if (p->heldKey == 0) {
                p->cpuStep = 1;
            }
            blk = &lockedOut_Doors[p->cpuDoor];
            if (blk->freeF == 0) {
                p->cpuStep = 2;
            }
            angle = lockedOut_AngleGet(blk->pos.x - obj->trans.x, blk->pos.z - obj->trans.z);
        stick:
            D_800CBB6E_main[pad] = (p->cpuLevel * 6.0 + 46.0) * sindf(angle);
            D_800D20A1_main[pad] = (p->cpuLevel * 6.0 + 46.0) * -cosdf(angle);
            break;
        case 4:
            break;
    }
    if (p->cpuWrongF != 0 && LO_RAND(100.0) < p->cpuLevel * 5 + 5) {
        p->cpuStep = 0;
    }
    return buttons;
}

// Return a player object's data and its Locked Out data.
void lockedOut_PlayerDataGet(omObjData *arg0, func_800E1BA8_minigame_ObjData **arg1, s32 *arg2) {
    func_800E1BA8_minigame_ObjData *temp_data = arg0->data;

    *arg1 = temp_data;
    *arg2 = temp_data->unk158;
}

extern u8 lockedOut_KeySpotOrder[];
void lockedOut_KeyInit(omObjData *);

// Create the keys in shuffled spots.
void lockedOut_KeysCreate(void) {
    s32 i;
    s16 j;
    u8 tmp;

    for (i = 0; i < lockedOut_KeyCount; i++) {
        lockedOut_KeyObjs[i] = omAddObj(3, 5, 5, -1, lockedOut_KeyInit);
    }
    for (i = 0; i < lockedOut_KeyCount; i++) {
        lockedOut_KeySpotOrder[i] = i;
    }
    for (i = lockedOut_KeyCount; i > 0; i--) {
        j = (f32)(s32)lockedOut_Rand() * 1.52587890625e-05 * i;
        tmp = lockedOut_KeySpotOrder[i - 1];
        lockedOut_KeySpotOrder[i - 1] = lockedOut_KeySpotOrder[j];
        lockedOut_KeySpotOrder[j] = tmp;
    }
}

typedef struct LockedOutPos9 {
    Vec v[9];
} LockedOutPos9;
typedef struct LockedOutDoorWork {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 grabbableF;
    /* 0x02 */ u8 color;
    /* 0x03 */ char pad3;
    /* 0x04 */ f32 radius;
    /* 0x08 */ char pad8[0xC];
    /* 0x14 */ s32 holder;
} LockedOutDoorWork;
extern const LockedOutPos9 lockedOut_KeySpots;
void lockedOut_KeyUpdate(omObjData *);
s16 ModelRead2(s32, s32);

// Create one key and its shadow.
void lockedOut_KeyInit(omObjData *obj) {
    LockedOutPos9 pos = lockedOut_KeySpots;
    LockedOutDoorWork *work;

    obj->data = work = HuMemAllocTag(sizeof(LockedOutDoorWork), 0x7918);
    memset(work, 0, sizeof(LockedOutDoorWork));
    work->state = KEY_FREE;
    work->color = lockedOut_KeyNo % 3;
    work->radius = 20.0f;
    work->holder = 0;
    work->grabbableF = 0;
    obj->model[0] = ModelRead3((work->color + 7) | 0x3B0000, 0x2D9);
    obj->model[1] = ModelRead2(9, 0x2D9);
    Hu3DModelScaleSet(obj->model[1], 0.75f, 0.75f, 0.75f);
    obj->trans.x = pos.v[lockedOut_KeySpotOrder[lockedOut_KeyNo]].x;
    obj->trans.y = pos.v[lockedOut_KeySpotOrder[lockedOut_KeyNo]].y;
    obj->trans.z = pos.v[lockedOut_KeySpotOrder[lockedOut_KeyNo]].z;
    obj->rot.x = -90.0f;
    obj->func = lockedOut_KeyUpdate;
    lockedOut_KeyNo++;
}

const LockedOutPos9 lockedOut_KeySpots = {
    {
        { 50.0f, 50.0f, 60.0f },
        { -50.0f, 50.0f, -60.0f },
        { 150.0f, 50.0f, -60.0f },
        { -150.0f, 50.0f, 60.0f },
        { 250.0f, 50.0f, 60.0f },
        { -250.0f, 50.0f, -60.0f },
        { 350.0f, 50.0f, -60.0f },
        { -350.0f, 50.0f, 60.0f },
        { 450.0f, 50.0f, 60.0f },
    },
};

typedef struct LockedOutBallWork {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 grabbableF;
    /* 0x02 */ char color;
    /* 0x03 */ u8 timer;
    /* 0x04 */ f32 radius;
    /* 0x08 */ f32 velX;
    /* 0x0C */ f32 velY;
    /* 0x10 */ f32 velZ;
    /* 0x14 */ omObjData *holder;
} LockedOutBallWork;

// A thrown key flies and bounces; keys stay inside the floor.
void lockedOut_KeyUpdate(omObjData *obj) {
    LockedOutBallWork *work = obj->data;
    Vec pos;
    f32 angle;

    Hu3DModelAttrChange(obj->model[1], 4, 0);
    switch (work->state) {
        case KEY_FREE:
            work->grabbableF = 1;
            break;
        case KEY_THROWN:
            work->grabbableF = 0;
            work->timer--;
            if (work->timer == 0) {
                work->state = KEY_FALLING;
            }
        case KEY_FALLING:
            work->grabbableF = 1;
            work->velY += -2.0f;
            obj->trans.x += work->velX;
            obj->trans.y += work->velY;
            obj->trans.z += work->velZ;
            if (obj->trans.y < 50.0) {
                work->state = KEY_FREE;
                obj->trans.y = 50.0f;
                work->velY = 6.0f;
            }
            break;
        case KEY_HELD:
        case KEY_USED:
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            work->grabbableF = 0;
            break;
    }
    pos.x = -610.5f;
    pos.y = 0.0f;
    pos.z = -607.0f;
    if (lockedOut_DistGet(&pos, &obj->trans) <= work->radius + 90.0) {
        angle = lockedOut_AngleGet(pos.x - obj->trans.x, pos.z - obj->trans.z);
        obj->trans.x = pos.x - (work->radius + 90.0) * sindf(angle);
        obj->trans.z = pos.z - (work->radius + 90.0) * cosdf(angle);
    }
    pos.x = 610.5f;
    pos.y = 0.0f;
    pos.z = -607.0f;
    if (lockedOut_DistGet(&pos, &obj->trans) <= work->radius + 80.0) {
        angle = lockedOut_AngleGet(pos.x - obj->trans.x, pos.z - obj->trans.z);
        obj->trans.x = pos.x - (work->radius + 90.0) * sindf(angle);
        obj->trans.z = pos.z - (work->radius + 90.0) * cosdf(angle);
    }
    if (obj->trans.x < -600.0) {
        obj->trans.x = -600.0f;
    }
    if (obj->trans.x > 600.0) {
        obj->trans.x = 600.0f;
    }
    if (obj->trans.z < -575.0) {
        obj->trans.z = -575.0f;
    }
    if (obj->trans.z > 575.0) {
        obj->trans.z = 575.0f;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 1.0f, obj->trans.z);
    lockedOut_KeyCollide(obj, 0, 0);
    lockedOut_DoorPush(obj);
}

void lockedOut_HookPosGet(s16 model, char *name, s32 arg2, Vec *out);
void Hu3DModelHookSet(s16, s16, char *);

// Push keys out of an object, and let a player grab or throw one.
void lockedOut_KeyCollide(omObjData *obj, u8 player, u8 grab) {
    func_800E1BA8_minigame_ObjData *data;
    LockedSetupEnt *ent;
    Vec pos;
    omObjData *other;
    LockedOutBallWork *self;
    LockedOutBallWork *ow;
    f32 radius;
    f32 dist;
    f32 angle;
    f32 a;
    s32 i;

    self = NULL;
    if (lockedOut_KeyNo == 0) {
        return;
    }
    if (player) {
        lockedOut_PlayerDataGet(obj, &data, (s32 *)&ent);
        radius = data->unk48;
    } else {
        self = obj->data;
        radius = self->radius;
        grab = 0;
    }
    if (grab && ent->heldKey != 0) {
        other = lockedOut_KeyObjsPrev[ent->heldKey];
        ow = other->data;
        Hu3DModelAttrChange(other->model[0], 0x4000, 0);
        ow->velX = sindf(data->unk3C) * 4.0;
        ow->velY = 15.0f;
        ow->velZ = cosdf(data->unk3C) * 4.0;
        lockedOut_HookPosGet(obj->model[0], "item_hook", (s16)HmfModelData[obj->model[0]].unk40, &pos);
        other->trans.x = ow->velX * 20.0f + pos.x;
        other->trans.y = pos.y + 50.0;
        other->trans.z = ow->velZ * 20.0f + pos.z;
        ent->heldKey = 0;
        if (ow->state != KEY_USED) {
            ow->state = KEY_THROWN;
        }
        ow->grabbableF = 0;
        ow->timer = 5;
        grab = 0;
    }
    for (i = 0; i < lockedOut_KeyCount; i++) {
        other = lockedOut_KeyObjs[i];
        ow = other->data;
        if (ow == self) {
            continue;
        }
        dist = lockedOut_DistGet(&obj->trans, &other->trans);
        if (!(dist < radius + ow->radius + 24.0)) {
            continue;
        }
        angle = lockedOut_AngleGet(other->trans.x - obj->trans.x, other->trans.z - obj->trans.z);
        if (dist < radius + ow->radius && (ow->state != KEY_HELD || ow->state != KEY_USED)) {
            a = lockedOut_AngleGet(obj->trans.x - other->trans.x, obj->trans.z - other->trans.z);
            other->trans.x = obj->trans.x - (radius + ow->radius) * sindf(a);
            other->trans.z = obj->trans.z - (radius + ow->radius) * cosdf(a);
        }
        if (grab && ent->heldKey == 0 && ow->grabbableF != 0) {
            angle -= data->unk3C;
            while (angle < -180.0) {
                angle += 360.0;
            }
            while (angle > 180.0) {
                angle -= 360.0;
            }
            if (fabs(angle) < 45.0) {
                Hu3DModelHookSet(other->model[0], obj->model[0], "item_hook");
                Hu3DModelAttrChange(other->model[0], 0x4000, 0x4000);
                HuAudFXPlayPlayer(0x3D6, data->unk59);
                ent->heldKey = i + 1;
                ow->state = KEY_HELD;
                ow->grabbableF = 0;
                ow->holder = obj;
            }
        }
    }
}

// Delete all the keys between rounds.
void lockedOut_KeysDestroy(void) {
    s32 i;
    omObjData *obj;

    for (i = 0; i < lockedOut_KeyCount; i++) {
        obj = lockedOut_KeyObjs[i];
        Hu3DModelKill(obj->model[0]);
        Hu3DModelKill(obj->model[1]);
        HuMemFree(obj->data);
        obj->data = NULL;
        omDelObj(obj);
    }
}

// Random number from 0 to 0xFFFF.
u32 lockedOut_Rand(void) {
    u32 temp_v0;

    temp_v0 = (((rand8() & 0xFF) + lockedOut_RandSeed) * 0x41C64E6D) + 0x3039;
    lockedOut_RandSeed = temp_v0;
    return temp_v0 >> 0x10;
}

// Angle of a direction, from -180 to 180.
f32 lockedOut_AngleGet(f32 y, f32 x) {
    f32 range = 360.0f;
    f32 angle = atan2df(y, x);

    if (angle < -180.0f) {
        angle += range;
    } else if (angle >= 180.0) {
        angle -= range;
    }
    return angle;
}

// Distance between two points on the floor.
f32 lockedOut_DistGet(Vec *a, Vec *b) {
    return sqrtf((a->x - b->x) * (a->x - b->x) + (a->z - b->z) * (a->z - b->z));
}

void Hu3DMotionObjMtxGet(s16, s16, char *, f32 (*)[4]);
void HuMtxTransF(f32 (*)[4], f32, f32, f32);
void Hu3DMtxRotApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxScaleApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxCat(f32 (*)[4], f32 (*)[4], f32 (*)[4]);

// World position of a named part of a model.
void lockedOut_HookPosGet(s16 model, char *name, s32 arg2, Vec *out) {
    f32 mtx[4][4];
    f32 res[4][4];
    f32 hook[4][4];
    HmfModel *m;

    Hu3DMotionObjMtxGet(model, arg2, name, hook);
    m = &HmfModelData[model];
    HuMtxTransF(mtx, m->pos.x, m->pos.y, m->pos.z);
    Hu3DMtxRotApply(mtx, m->rot.x, m->rot.y, m->rot.z);
    Hu3DMtxScaleApply(mtx, m->scale.x, m->scale.y, m->scale.z);
    Hu3DMtxCat(hook, mtx, res);
    out->x = res[0][0] + res[1][0] + res[2][0] + res[3][0];
    out->y = res[0][1] + res[1][1] + res[2][1] + res[3][1];
    out->z = res[0][2] + res[1][2] + res[2][2] + res[3][2];
}

// Load a sprite from a file.
s16 lockedOut_SprFileRead(s32 arg0) {
    s16 temp_s0;
    void *temp_v0;

    temp_v0 = DataRead(arg0);
    temp_s0 = HuSprResRead(temp_v0);
    DataClose(temp_v0);
    return temp_s0;
}

// Make a sprite group with copies of one sprite.
s16 lockedOut_SprGrpMake(s16 sprite, s16 count) {
    s16 group;
    s32 i;

    if (sprite == -1) {
        return -1;
    }
    group = HuSprGrpCreate(count, 0);
    if (group == -1) {
        return -1;
    }
    for (i = 0; i < count; i++) {
        HuSprResSet(group, i, sprite, 0);
    }
    return group;
}

// A sprite's picture entry.
HuSprite_Unk84_Unk00_Struct *lockedOut_SprBmpGet(s16 sprite, s16 index) {
    return &HuSprResGet(sprite)->unk00[index];
}
