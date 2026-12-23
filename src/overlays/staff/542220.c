#include "common.h"
#include "../ovl_81_name/ovl_81.h"
#include "staff.h"
void HuParticleSetup(s16, s32, s32, void (*)(s16));
void HuParticleFlagSet(s16, s32, s32);
s32 HuParticleFlagGet(s16);
void HuParticleCountSet(s16, s32);
void staff_SetBurstPicture(s16, u32);
void staff_EmitSpark(s16, f32, f32, f32, f32, f32, f32, s32, s32, s32);
void staff_UpdateBurst(s16);
void staff_UpdateTrail(s16);

typedef struct SplinePath {
    s16 n;
    s16 flags;
    s32 unk4;
    Vec *pos;
    f32 (*time)[2];
} SplinePath;
f32 HuCurveInterp(f32 *, f32 *, f32);

typedef struct StaffCast {
    char unk_00[0x18];
    s16 model;
    s16 motionModel;
    s16 faceAnim;
    s16 shadow;
} StaffCast;

typedef struct StaffFlyer {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ Vec circle; // x angle, y radius, z angle of the hop
    /* 0x24 */ f32 hopHeight;
    /* 0x28 */ s16 model;
    /* 0x2A */ s16 step;
} StaffFlyer; // sizeof 0x2C

typedef struct StaffFirework {
    /* 0x00 */ s32 picture;
    /* 0x04 */ s16 flags;
    /* 0x06 */ s16 burstTime;
    /* 0x08 */ s16 flightTime;
    /* 0x0A */ s16 nextFlightTime;
    /* 0x0C */ Vec target;
    /* 0x18 */ Vec start;
} StaffFirework;

typedef struct StaffModelDef {
    /* 0x00 */ s32 dataNum;
    /* 0x04 */ s32 attr;
    /* 0x08 */ char unk08[2];
    /* 0x0A */ s16 motion;
    /* 0x0C */ char unk0C[0x1C];
} StaffModelDef; // sizeof 0x28

void staff_ModelListCreate(StaffModelDef *, s16 *, s32);
void staff_YoshiMove(s16 *, s32 *, f32 *, void *);
void staff_FlyerMove(StaffFlyer *);
void staff_FlyerCreate(StaffFlyer *);
void staff_CastCreate(StaffCast *);
extern f32 staff_CameraFov;
extern s8 staff_CameraFixedF;
extern StaffModelDef staff_CastSceneModelList[];
extern Vec staff_CameraFixedTarget;
extern Vec staff_CameraFixedEye;
extern f32 staff_CameraFar;
extern f32 staff_CameraNear;
extern s32 staff_RandSeed;

typedef struct StaffPathHeader {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *segs;
} StaffPathHeader;

static void staff_CameraApply(void);

typedef struct StaffSpiralWork {
    char unk_00[0x18];
    s32 startX;
    f32 startY;
    s32 startZ;
    char unk_24[0x28];
} StaffSpiralWork;
void staff_SpiralSparksProcess(void);

typedef struct StaffSprEntry {
    /* 0x00 */ void *pos;
    /* 0x04 */ void *speed;
    /* 0x08 */ void *baseSpeed;
    /* 0x0C */ s16 group;
    /* 0x0E */ s16 sprite;
    /* 0x10 */ char unk10[4];
} StaffSprEntry; // sizeof 0x14

typedef struct StaffFireworkWork {
    /* 0x00 */ u32 picture;
    /* 0x04 */ s16 flags;
    /* 0x06 */ s16 burstTime;
    /* 0x08 */ s16 flightTime;
    /* 0x0A */ s16 nextFlightTime;
    /* 0x0C */ Vec target;
    /* 0x18 */ Vec start;
    /* 0x24 */ Vec flyTarget;
    /* 0x30 */ Vec flyStart;
    /* 0x3C */ f32 swayX;
    /* 0x40 */ f32 swayY;
    /* 0x44 */ f32 swayZ;
    /* 0x48 */ f32 swayPhase;
} StaffFireworkWork; // sizeof 0x4C
void staff_FireworkProcess(void);

extern Vec staff_FlyerPosList[];

extern s16 staff_AfterStoryF;
extern u16 staff_FireworkSetNo;
extern s16 staff_ExitWipeType;
extern s16 staff_ExitWipeTime;
extern s16 staff_ExitMode;
extern Vec staff_CameraRot;
void staff_ExitWatch(omObjData *);
void staff_CameraProc(void);
void staff_PadSetupInit(void);
void staff_CreditsProc(void);

// Set up the camera and lights, then start the credits. Events 0 to 5 choose the firework
// picture; 6 and up use the picture for GwStory.unk1 and are the credits after Story Mode, which
// cannot be skipped.
void staff_OvlEntry(void) {
    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(25);
    omInitObjMan(51, 25);
    HuWinInit();
    omSysObjInit();
    D_800CD280_main = 0;
    staff_CameraNear = 80.0f;
    staff_CameraFar = 6000.0f;
    staff_CameraFov = 58.0f;
    Hu3DCamSetPerspective(0, 58.0f, 80.0f, 6000.0f);
    staff_CameraRot.x = 0.0f;
    staff_CameraRot.y = 0.0f;
    staff_CameraRot.z = 0.0f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    staff_CameraApply();
    omAddObj(10000, 0, 0, -1, staff_ExitWatch);
    HmfLightMaxSet(3);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightDirSet(2, 0.0f, 0.0f, 100.0f);
    HmfLightColorSet(3, 0xF0, 0xF0, 0xF0);
    HmfLightDirSet(3, 0.0f, 100.0f, 0.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    Hu3DBGColorSet(0, 0, 0);
    omPrcSetStatBit(omAddPrcObj(staff_CameraProc, 0x1100, 0x400, 0), 0xA0);
    staff_ExitMode = 0;
    staff_PadSetupInit();
    staff_FireworkSetNo = 0;
    staff_AfterStoryF = 0;
    if (omovlevtno >= 0 && omovlevtno < 6) {
        staff_FireworkSetNo = omovlevtno;
    } else if (omovlevtno >= 6) {
        staff_FireworkSetNo = GwStory.unk1;
        staff_AfterStoryF = 1;
    }
    omAddPrcObj(staff_CreditsProc, 0x3F00, 0x1000, 0);
    WipeColorSet(0, 0, 0);
    staff_ExitWipeType = 11;
    staff_ExitWipeTime = 20;
}

extern s16 staff_PadNo;
extern u16 staff_ExitRequestF;
void staff_ExitUpdate(omObjData *);

// Wait for an exit request (Start, unless the credits follow Story Mode), then fade out.
void staff_ExitWatch(omObjData *obj) {
    if (staff_AfterStoryF == 0 && (D_800D5558_main[staff_PadNo] & 0x1000)) {
        staff_ExitMode = 0;
        staff_ExitRequestF = 1;
    }
    if (staff_ExitRequestF == 0) {
        if (D_800D530C_main != 0) {
            goto end;
        }
        return;
    }
    if (staff_ExitRequestF != 1) {
        staff_ExitRequestF--;
        return;
    }
end:
    if (staff_ExitWipeType >= 0) {
        WipeCreateOut(staff_ExitWipeType, staff_ExitWipeTime);
    }
    HuAudSeqFadeOut(15);
    obj->func = staff_ExitUpdate;
}

extern s16 staff_NextOvl;
extern s16 staff_NextEvent;

// When the fade is over, clean up: restart at the boot overlay after Story Mode, otherwise return
// to the caller. The other exit modes are never set here.
void staff_ExitUpdate(omObjData *obj) {
    s32 stat;

    if (WipeStatGet() != 0) {
        return;
    }
    HuWinAllKill();
    stat = 0x14;
    switch (staff_ExitMode) {
        case 0:
        default:
            if (staff_AfterStoryF != 0) {
                omovlhisidx = -1;
                omOvlCallEx(0x58, 0, 0x84);
            } else {
                omOvlReturnEx(1);
            }
            break;
        case 2:
            omOvlCallEx(staff_NextOvl, staff_NextEvent, stat);
            break;
        case 1:
            omOvlGotoEx(staff_NextOvl, staff_NextEvent, stat);
            break;
        case 3:
            omOvlGotoEx(staff_NextOvl, staff_NextEvent, 0x4090);
            break;
        case 4:
            omOvlGotoEx(staff_NextOvl, staff_NextEvent, 0x92);
            break;
    }
}

typedef struct StaffPoseWork {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ u32 mode;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec rot;
} StaffPoseWork;

// Set the position and angles of a model from a model table entry (mode 2 scales the position
// by 5).
void staff_ModelPlace(StaffPoseWork *work, s16 model) {
    switch (work->mode) {
        case 1:
            Hu3DModelPosSet(model, work->pos.x, work->pos.y, work->pos.z);
            Hu3DModelRotSet(model, work->rot.x, work->rot.y, work->rot.z);
            break;
        case 0:
            break;
        case 2:
            Hu3DModelPosSet(model, work->pos.x * 5.0f, work->pos.y * 5.0f, work->pos.z * 5.0f);
            Hu3DModelRotSet(model, work->rot.x, work->rot.y, work->rot.z);
            break;
    }
}void staff_ModelPlace(StaffPoseWork *work, s16 model);

// Create the models listed in a table.
void staff_ModelListCreate(StaffModelDef *def, s16 *slot, s32 count) {
    s16 model;
    s16 i;

    if (def == NULL || slot == NULL) {
        return;
    }
    for (i = 0; i < count; def++, i++, slot += 2) {
        model = slot[0] = ModelRead3(def->dataNum, def->attr);
        staff_ModelPlace(def, model);
        slot[1] = HmfModelData[model].unk02;
        if (slot[1] >= 0) {
            Hu3DMotionAttrChange(model, -1, def->motion);
        }
    }
}

// Step the overlay's own random number generator. A seed of 0 is replaced with a new one.
s32 staff_RandStep(u32 seed) {
    u32 hi;
    u32 lo;

    if (seed == 0) {
        seed = rand8();
        seed ^= osGetCount();
        seed ^= 0xD826BC89;
    }
    hi = seed / 127773;
    lo = seed % 127773;
    seed = hi * 2836;
    return seed - lo * 16807;
}

// Step the random number generator once.
s32 staff_RandUpdate(void) {
    return staff_RandSeed = staff_RandStep(staff_RandSeed);
}

// Random number from 0 to max - 1.
u32 staff_RandMod(u32 max) {
    s32 next;

    next = staff_RandStep(staff_RandSeed);
    staff_RandSeed = next;
    return (u32)(next & 0x7FFFFFFF) % max;
}

typedef struct StaffCamKey {
    /* 0x00 */ Vec rot;
    /* 0x0C */ Vec center;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ f32 fov;
    /* 0x20 */ f32 t;
} StaffCamKey; // sizeof 0x24

// Set the camera from a table entry.
void staff_CameraSet(StaffCamKey *key) {
    f32 fov;

    CRot = key->rot;
    staff_CameraRot = CRot;
    Center = key->center;
    CZoom = key->zoom;
    fov = key->fov;
    if (fov != staff_CameraFov) {
        staff_CameraFov = fov;
        Hu3DCamSetPerspective(0, fov, staff_CameraNear, staff_CameraFar);
    }
}

extern f32 D_800CE17C_main[];
extern f32 D_800D5210_main;
extern f32 D_800CB890_main;

#define ST2_ROT_X(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (x) + (1.0f - (x) * (x)) * cosdf(a)) + (vy) * ((x) * (y) * (1.0f - cosdf(a)) - (z) * sindf(a)) + (vz) * ((x) * (z) * (1.0f - cosdf(a)) + (y) * sindf(a)))
#define ST2_ROT_Y(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (y) * (1.0f - cosdf(a)) + (z) * sindf(a)) + (vy) * ((y) * (y) + (1.0f - (y) * (y)) * cosdf(a)) + (vz) * ((y) * (z) * (1.0f - cosdf(a)) - (x) * sindf(a)))
#define ST2_ROT_Z(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (z) * (1.0f - cosdf(a)) - (y) * sindf(a)) + (vy) * ((y) * (z) * (1.0f - cosdf(a)) + (x) * sindf(a)) + (vz) * ((z) * (z) + (1.0f - (z) * (z)) * cosdf(a)))

// Point the game camera using the current angles, center and zoom.
void staff_CameraApply(void) {
    Vec pos;
    Vec at;
    Vec up;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 ux;
    f32 uy;
    f32 uz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;

    if (staff_CameraFixedF == 0) {
        rx = CRot.x;
        ry = CRot.y;
        rz = CRot.z;
        pos.x = Center.x + sindf(ry) * cosdf(rx) * CZoom;
        pos.y = -sindf(rx) * CZoom + Center.y;
        pos.z = cosdf(ry) * cosdf(rx) * CZoom + Center.z;
        at.x = Center.x;
        at.y = Center.y;
        at.z = Center.z;
        ux = sindf(ry) * sindf(rx);
        uy = cosdf(rx);
        uz = cosdf(ry) * sindf(rx);
        dx = at.x - pos.x;
        dy = at.y - pos.y;
        dz = at.z - pos.z;
        len = dx * dx + dy * dy;
        len = HuSqrtf(len + dz * dz);
        dx /= len;
        dy /= len;
        dz /= len;
        up.x = ST2_ROT_X(dx, dy, dz, rz, ux, uy, uz);
        up.y = ST2_ROT_Y(dx, dy, dz, rz, ux, uy, uz);
        up.z = ST2_ROT_Z(dx, dy, dz, rz, ux, uy, uz);
    } else {
        pos = staff_CameraFixedEye;
        at = staff_CameraFixedTarget;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
    }
    D_800CE17C_main[0] = pos.x;
    D_800CE17C_main[1] = pos.z;
    D_800CE17C_main[-1] = CRot.y;
    D_800CE17C_main[2] = gCameraList->fov[0];
    D_800CE17C_main[3] = D_800D5210_main;
    D_800CE17C_main[4] = D_800CB890_main;
    Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
    Hu3DCamUpdateMtx(0);
}

// Process: apply the camera every frame.
void staff_CameraProc(void) {
    while (1) {
        staff_CameraApply();
        HuPrcVSleep();
    }
}

// Move the camera smoothly through a list of camera positions.
void staff_CameraPathRun(StaffCamKey *keys, f32 speed, void (*cb)(s16, s16, s16)) {
    f32 out[10];
    f32 p[4];
    f32 k[4];
    f32 *a;
    f32 *b;
    f32 *c;
    f32 *d;
    f32 *o;
    StaffCamKey *key;
    f32 total;
    f32 px;
    f32 py;
    f32 pz;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;
    s16 i;
    s16 seg;
    s16 j;
    void (*f)(s16, s16, s16);

    f = cb;
    total = px = py = pz = 0.0f;
    for (i = 0, key = keys; key->zoom != 0.0f; i++, key = &keys[i]) {
        if (speed != 0.0f) {
            x = sindf(key->rot.y) * cosdf(key->rot.x) * key->zoom + key->center.x;
            y = -sindf(key->rot.x) * key->zoom + key->center.y;
            z = cosdf(key->rot.y) * cosdf(key->rot.x) * key->zoom + key->center.z;
            if (i > 0) {
                dx = px - x;
                dy = py - y;
                dz = pz - z;
                dx = dx * dx + dy * dy;
                len = HuSqrtf(dx + dz * dz);
                if (len == 0.0f) {
                    len = speed * 10.0f;
                }
                total += len / speed;
                key->t = total;
            }
            px = x;
            py = y;
            pz = z;
        } else {
            total = key->t;
        }
    }
    total -= 10.0f;
    for (i = 10, seg = 1; i < total; i++) {
        if (i > keys[seg + 1].t) {
            seg++;
        }
        k[0] = keys[seg - 1].t;
        k[1] = keys[seg].t;
        k[2] = keys[seg + 1].t;
        k[3] = keys[seg + 2].t;
        a = (f32 *)&keys[seg - 1];
        b = (f32 *)&keys[seg];
        c = (f32 *)&keys[seg + 1];
        d = (f32 *)&keys[seg + 2];
        o = out;
        for (j = 0; j < 8; j++) {
            p[0] = *a++;
            p[1] = *b++;
            p[2] = *c++;
            p[3] = *d++;
            *o++ = HuCurveInterp(p, k, i);
        }
        Center.x = out[3];
        Center.y = out[4];
        Center.z = out[5];
        staff_CameraRot.x = CRot.x = out[0];
        staff_CameraRot.y = CRot.y = out[1];
        staff_CameraRot.z = CRot.z = out[2];
        CZoom = out[6];
        gCameraList->fov[0] = staff_CameraFov = out[7];
        if (cb != NULL) {
            f((s32)total, seg, i);
        }
        HuPrcVSleep();
    }
    seg++;
    staff_CameraRot.x = CRot.x = keys[seg].rot.x;
    staff_CameraRot.y = CRot.y = keys[seg].rot.y;
    staff_CameraRot.z = CRot.z = keys[seg].rot.z;
    CZoom = keys[seg].zoom;
    Center.x = keys[seg].center.x;
    Center.y = keys[seg].center.y;
    Center.z = keys[seg].center.z;
    gCameraList->fov[0] = staff_CameraFov = keys[seg].fov;
    D_800CB99C_main = 0;
}

typedef struct StaffPadSetup {
    /* 0x00 */ u8 pad[4];
    /* 0x04 */ u8 player[4];
    /* 0x08 */ u8 unk08[4];
    /* 0x0C */ u8 unk0C[4];
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 padCount;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16;
} StaffPadSetup;
extern StaffPadSetup staff_PadSetup;

// List the connected controller ports first and fill in the rest; staff_PadNo is the first one.
void staff_PadSetupInit(void) {
    s16 i;
    s16 j;
    s16 k;
    s16 n;

    for (i = 0; i < 4; i++) {
        staff_PadSetup.pad[i] = 0xFF;
        staff_PadSetup.player[i] = i;
        staff_PadSetup.unk08[i] = 0xFF;
        staff_PadSetup.unk0C[i] = 0;
    }
    for (i = 0, n = 0; i < 4; i++) {
        if (CheckControllerRead(i)) {
            staff_PadSetup.pad[n] = i;
            n++;
        }
    }
    for (i = 0; i < 4; i++) {
        if (staff_PadSetup.pad[i] == 0xFF) {
            for (j = 0; j < 4; j++) {
                for (k = 0; k < 4; k++) {
                    if (staff_PadSetup.pad[k] == j) {
                        break;
                    }
                }
                if (k == 4) {
                    break;
                }
            }
            staff_PadSetup.pad[i] = j;
        }
    }
    staff_PadSetup.unk12 = 0;
    staff_PadSetup.unk16 = 0;
    staff_PadSetup.unk13 = 0;
    staff_PadSetup.padCount = n;
    staff_PadSetup.unk10 = 0;
    staff_PadSetup.unk11 = 4;
    staff_PadSetup.unk15 = 0;
    staff_PadNo = staff_PadSetup.pad[0];
}
