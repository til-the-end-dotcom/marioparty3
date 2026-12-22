#include "common.h"
#include "malloc.h"
#include "mallocblock.h"

#define WRAP180(out, d, a, b)         \
    if ((d < 0.0 ? -d : d) > 180.0) { \
        if (a < b) {                  \
            out = d + 360.0;          \
        } else {                      \
            out = d - 360.0;          \
        }                             \
    } else {                          \
        out = d;                      \
    }

extern u8 mbdStatusData;
extern s32 mbdStatusMoveObj[];

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04; // gid?
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA; // x center
    /* 0x0C */ s16 unkC; // y center
    /* 0x0E */ s16 unkE;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ char unk22[2];
} D_800CD1DC_main_Struct; // Size 0x24

extern D_800CD1DC_main_Struct *D_800CD1DC_main;
extern s16 mgmode_PictureCreateData2;
extern s16 mgmode_PictureCreateData3;
extern u16 *mgmode_PictureCreateData4[3];
extern void *mgmode_PictureCreateData5;
extern s16 mgmode_PictureCreateData1;
extern s16 mgmode_CursorProcData3;
extern s16 mgmode_CursorProcData4;
extern s16 mgmode_CursorProcData6;
extern s16 mgmode_SparklesOnData1[];
extern u8 mgmode_CursorPlacesSetData1[];

void SLSaveCommon(s32);

typedef struct MgmodePair {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
} MgmodePair;
extern MgmodePair *mgmode_CursorProcData7;
extern u16 mgmode_CursorProcData1;
extern u16 mgmode_CursorProcData2;

// Create the sprite that shows a mini-game picture.
s16 mgmode_PictureCreate(void) {
    s16 sprGrp;
    s16 i;

    mgmode_PictureCreateData1 = espFileLoad(0x12000E);
    sprGrp = InitEspriteSlot(mgmode_PictureCreateData1, 0, 1);
    mgmode_PictureCreateData2 = sprGrp;
    for (i = 0; i < ARRAY_COUNT(mgmode_PictureCreateData4); i++) {
        mgmode_PictureCreateData4[i] = HuMemAllocTag(0x6000, 0x7918);
    }
    mgmode_PictureCreateData5 = HuSprGet(D_800CD1DC_main[sprGrp].unk04, 0)->unk_84->unk00->unk00;
    mgmode_PictureCreateData3 = 0;
    espDispOff(sprGrp);
    return sprGrp;
}

// Load and decode a mini-game picture.
void mgmode_PictureLoad(s16 arg0) {
    HvqImageHeader *imageData;
    HvqFileHeader *decodeData;
    u8 *workBuffer;

    imageData = DataRead(arg0 | 0x170000);
    decodeData = DataRead((arg0 + 1) | 0x170000);
    hvqMpsInit1(0xFF);
    hvqMpsDecodeStart1(decodeData);
    workBuffer = HuMemMemoryAllocPerm(0xC00);
    hvqMpsDecode1(imageData, mgmode_PictureCreateData4[mgmode_PictureCreateData3], 0x80, workBuffer);
    HuMemMemoryFreePerm(workBuffer);
    DataClose(imageData);
    DataClose(decodeData);
    HuSprGet(D_800CD1DC_main[mgmode_PictureCreateData2].unk04, 0)->unk_84->unk00->unk00 =
        mgmode_PictureCreateData4[mgmode_PictureCreateData3];
    mgmode_PictureCreateData3++;
    if (mgmode_PictureCreateData3 >= ARRAY_COUNT(mgmode_PictureCreateData4)) {
        mgmode_PictureCreateData3 = 0;
    }
    espDispOn(mgmode_PictureCreateData2);
}

// Delete the picture sprite.
void mgmode_PictureKill(void) {
    s16 i;

    if (mgmode_PictureCreateData1 != -1) {
        HuSprGet(D_800CD1DC_main[mgmode_PictureCreateData2].unk04, 0)->unk_84->unk00->unk00 =
            mgmode_PictureCreateData5;
        espKill(mgmode_PictureCreateData2);
        HuSprKill(mgmode_PictureCreateData1);
        for (i = 0; i < ARRAY_COUNT(mgmode_PictureCreateData4); i++) {
            HuMemFree(mgmode_PictureCreateData4[i]);
        }
        mgmode_PictureCreateData1 = -1;
    }
}

typedef struct CamData {
    Vec rot;
    Vec center;
    f32 zoom;
    f32 unk_1C;
} CamData;

extern f32 mgmode_SceneSetupData1;
extern Vec mgmode_PrevRot;
extern CamData *mgmode_Views;
extern s8 mgmode_ViewNo;

// Jump the camera to a stored view.
void mgmode_ViewSet(s16 arg0) {
    CRot = mgmode_Views[arg0].rot;
    mgmode_PrevRot = CRot;

    Center = mgmode_Views[arg0].center;
    CZoom = mgmode_Views[arg0].zoom;

    mgmode_SceneSetupData1 = mgmode_Views[arg0].unk_1C;
    mgmode_ViewNo = arg0;
}

// Move the camera to a stored view.
void mgmode_ViewMove(s16 presetIdx, s16 duration, s16 easeType, void (*callback)(s16 *)) {
    Vec rotDelta;      /* sp10 */
    Vec centerDelta;   /* sp20 */
    Vec rotStart;      /* sp30 */
    Vec centerStart;   /* sp40 */
    Vec rot;           /* sp50 */
    Vec center;        /* sp60 */
    s16 cbArg[24];     /* sp70..sp9F (0x30 bytes) */
    Vec eye;           /* spA0 */
    void (*cb)(s16 *); /* s8 */
    f32 zoom;          /* f22 */
    f32 zoomDelta;     /* f24 */
    f32 zoomStart;     /* f22_2 */
    f32 unkDelta;      /* f28 */
    f32 unkStart;      /* f26 */
    f64 d;
    s16 i;

    cb = callback;
    rot = mgmode_Views[presetIdx].rot;
    center = mgmode_Views[presetIdx].center;
    zoom = mgmode_Views[presetIdx].zoom;

    eye.x = sindf(rot.y) * cosdf(rot.x) * zoom + center.x;
    eye.y = -sindf(rot.x) * zoom + center.y;
    eye.z = cosdf(rot.y) * cosdf(rot.x) * zoom + center.z;
    d = 100.0f / zoom;
    center.x = eye.x + (center.x - eye.x) * d;
    center.y = eye.y + (center.y - eye.y) * d;
    center.z = eye.z + (center.z - eye.z) * d;
    zoom = 100.0f;

    d = rot.x - CRot.x;
    WRAP180(rotDelta.x, d, rot.x, CRot.x);
    d = rot.y - CRot.y;
    WRAP180(rotDelta.y, d, rot.y, CRot.y);
    d = rot.z - CRot.z;
    WRAP180(rotDelta.z, d, rot.z, CRot.z);

    centerDelta.x = center.x - Center.x;
    centerDelta.y = center.y - Center.y;
    centerDelta.z = center.z - Center.z;
    zoomDelta = zoom - CZoom;
    unkDelta = mgmode_Views[presetIdx].unk_1C - mgmode_SceneSetupData1;
    cbArg[1] = duration;
    unkStart = mgmode_SceneSetupData1;
    centerStart = Center;
    rotStart = CRot;
    zoomStart = CZoom;

    if (easeType == 1 || easeType == 2) {
        for (i = 0; i < duration; i++) {
            if (easeType != 2) {
                d = sindf(i * 90.0f / duration);
            } else if (i <= duration / 2) {
                d = (1.0f - cosdf(i * 180.0f / duration)) * 0.5f;
            } else {
                d = -cosdf(i * 180.0f / duration) * 0.5f + 0.5f;
            }
            mgmode_PrevRot.x = CRot.x = d * rotDelta.x + rotStart.x;
            mgmode_PrevRot.y = CRot.y = d * rotDelta.y + rotStart.y;
            mgmode_PrevRot.z = CRot.z = d * rotDelta.z + rotStart.z;
            Center.x = d * centerDelta.x + centerStart.x;
            Center.y = d * centerDelta.y + centerStart.y;
            Center.z = d * centerDelta.z + centerStart.z;
            CZoom = d * zoomDelta + zoomStart;
            mgmode_SceneSetupData1 = d * unkDelta + unkStart;
            if (callback != (void (*)(s16 *))-1) {
                cbArg[0] = i;
                cb(cbArg);
            }
            HuPrcVSleep();
        }
    } else {
        for (i = 0; i <= duration; i++) {
            d = (1.0f / duration) * i;
            mgmode_PrevRot.x = CRot.x = d * rotDelta.x + rotStart.x;
            mgmode_PrevRot.y = CRot.y = d * rotDelta.y + rotStart.y;
            mgmode_PrevRot.z = CRot.z = d * rotDelta.z + rotStart.z;
            Center.x = d * centerDelta.x + centerStart.x;
            Center.y = d * centerDelta.y + centerStart.y;
            Center.z = d * centerDelta.z + centerStart.z;
            CZoom = d * zoomDelta + zoomStart;
            if (callback != (void (*)(s16 *))-1) {
                cbArg[0] = i;
                cb(cbArg);
            }
            HuPrcVSleep();
        }
    }
    mgmode_ViewSet(presetIdx);
}

#ifdef NON_MATCHING
f32 atan2df(f32, f32);
// Work out the view values from an eye and a target point.
void mgmode_CameraFromPoints(Vec *arg0, Vec *arg1) {
    f32 temp_f0;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f26;
    f32 temp_f28;

    temp_f22 = arg0->x - arg1->x;
    temp_f28 = arg0->y - arg1->y;
    temp_f24 = arg0->z - arg1->z;
    CZoom = HuSqrtf((temp_f22 * temp_f22) + (temp_f28 * temp_f28) + (temp_f24 * temp_f24));
    temp_f0 = atan2df(temp_f24, temp_f22);
    CRot.y = -(temp_f0 - 90.0f);
    temp_f26 = cosdf(-temp_f0);
    CRot.x = -atan2df(temp_f28, (temp_f22 * temp_f26) + (temp_f24 * -sindf(-temp_f0)));
    CRot.z = 0.0f;
    Center = *arg1;
}
#else
// Work out the view values from an eye and a target point.
void mgmode_CameraFromPoints(Vec *eye, Vec *at) {
    f32 dx;
    f32 dz;
    f32 dy;
    f32 yaw;
    f32 len;

    dx = eye->x - at->x;
    dy = eye->y - at->y;
    dz = eye->z - at->z;
    CZoom = HuSqrtf(dx * dx + dy * dy + dz * dz);
    yaw = atan2df(dz, dx);
    CRot.y = -(yaw - 90.0f);
    yaw = -yaw;
    len = dx * cosdf(yaw) + dz * -sindf(yaw);
    CRot.x = -atan2df(dy, len);
    CRot.z = 0.0f;
    Center = *at;
}
#endif

#define MM_ROT_X(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (x) + (1.0f - (x) * (x)) * cosdf(a)) + (vy) * ((x) * (y) * (1.0f - cosdf(a)) - (z) * sindf(a)) + (vz) * ((x) * (z) * (1.0f - cosdf(a)) + (y) * sindf(a)))
#define MM_ROT_Y(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (y) * (1.0f - cosdf(a)) + (z) * sindf(a)) + (vy) * ((y) * (y) + (1.0f - (y) * (y)) * cosdf(a)) + (vz) * ((y) * (z) * (1.0f - cosdf(a)) - (x) * sindf(a)))
#define MM_ROT_Z(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (z) * (1.0f - cosdf(a)) - (y) * sindf(a)) + (vy) * ((y) * (z) * (1.0f - cosdf(a)) + (x) * sindf(a)) + (vz) * ((z) * (z) + (1.0f - (z) * (z)) * cosdf(a)))

// Work out eye, target and up from view values.
void mgmode_CameraToPoints(Vec *center, Vec *rot, f32 zoom, Vec *pos, Vec *at, Vec *up) {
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

    rx = rot->x;
    ry = rot->y;
    rz = rot->z;
    pos->x = sindf(ry) * cosdf(rx) * zoom + center->x;
    pos->y = -sindf(rx) * zoom + center->y;
    pos->z = cosdf(ry) * cosdf(rx) * zoom + center->z;
    *at = *center;
    ux = sindf(ry) * sindf(rx);
    uy = cosdf(rx);
    uz = cosdf(ry) * sindf(rx);
    dx = at->x - pos->x;
    dy = at->y - pos->y;
    dz = at->z - pos->z;
    len = dx * dx + dy * dy;
    len = HuSqrtf(len + dz * dz);
    dx /= len;
    dy /= len;
    dz /= len;
    up->x = MM_ROT_X(dx, dy, dz, rz, ux, uy, uz);
    up->y = MM_ROT_Y(dx, dy, dz, rz, ux, uy, uz);
    up->z = MM_ROT_Z(dx, dy, dz, rz, ux, uy, uz);
}

extern s16 mgmode_CursorProcData5;
void mgmode_CursorFadeProc(void);

// Move the hand cursor between the places.
void mgmode_CursorProc(void) {
    s16 prev;
    s16 i;
    s16 x0;
    s16 dx;
    s16 y0;
    s16 dy;
    f32 s;

    prev = -1;
    mgmode_CursorProcData6 = 0;
    mgmode_CursorProcData5 = InitEspriteSlot(espFileLoad(0x11000E), 0, 1);
    espPriSet(mgmode_CursorProcData5, 1);
    espPosSet(mgmode_CursorProcData5, 0xA0, 0x78);
    espDispOff(mgmode_CursorProcData5);
    mgmode_CursorProcData1 = 0xA0;
    mgmode_CursorProcData2 = 0x78;
    mgmode_CursorProcData3 = 10;
    omAddPrcObj(mgmode_CursorFadeProc, 0x3F00, 0x800, 0);
    while (TRUE) {
        HuPrcVSleep();
        if (mgmode_CursorProcData6 != 0) {
            if (prev != mgmode_CursorProcData4 && mgmode_CursorProcData4 != -1) {
                if ((s16)mgmode_CursorProcData7[mgmode_CursorProcData4].unk00 != (s16)mgmode_CursorProcData1 || (s16)mgmode_CursorProcData7[mgmode_CursorProcData4].unk02 != (s16)mgmode_CursorProcData2) {
                    x0 = mgmode_CursorProcData1;
                    y0 = mgmode_CursorProcData2;
                    dx = mgmode_CursorProcData7[mgmode_CursorProcData4].unk00 - mgmode_CursorProcData1;
                    dy = mgmode_CursorProcData7[mgmode_CursorProcData4].unk02 - mgmode_CursorProcData2;
                    for (i = 1; i <= mgmode_CursorProcData3; i++) {
                        s = sindf(90.0f / mgmode_CursorProcData3 * i);
                        mgmode_CursorProcData1 = (s16)(x0 + dx * s);
                        mgmode_CursorProcData2 = (s16)(y0 + dy * s);
                        espPosSet(mgmode_CursorProcData5, mgmode_CursorProcData1, mgmode_CursorProcData2);
                        HuPrcVSleep();
                    }
                }
                prev = mgmode_CursorProcData4;
            }
        } else {
            prev = mgmode_CursorProcData4;
        }
        espPosSet(mgmode_CursorProcData5, mgmode_CursorProcData1, mgmode_CursorProcData2);
    }
}

void espTPLvlSet(u16, s16);

// Fade the cursor in and out.
void mgmode_CursorFadeProc(void) {
    s16 prev;
    s16 i;

    prev = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (prev == mgmode_CursorProcData6) {
            continue;
        }
        if (mgmode_CursorProcData6 != 0) {
            espDispOn(mgmode_CursorProcData5);
            for (i = 0; i < 5; i++) {
                espTPLvlSet(mgmode_CursorProcData5, i * 63.75f);
                HuPrcVSleep();
            }
        } else {
            for (i = 0; i < 5; i++) {
                espTPLvlSet(mgmode_CursorProcData5, 255.0f - i * 63.75f);
                HuPrcVSleep();
            }
            espDispOff(mgmode_CursorProcData5);
        }
        prev = mgmode_CursorProcData6;
    }
}

// Put the cursor on a place.
void mgmode_CursorJump(s16 index) {
    mgmode_CursorProcData1 = mgmode_CursorProcData7[index].unk00;
    mgmode_CursorProcData2 = mgmode_CursorProcData7[index].unk02;
    mgmode_CursorProcData4 = index;
}

// Set the list of places for the cursor.
void mgmode_CursorPlacesSet(MgmodePair *pairs) {
    s16 i;

    mgmode_CursorProcData7 = pairs;
    for (i = 0; (s16)pairs[i].unk00 != -1 || (s16)pairs[i].unk02 != -1; i++) {
        mgmode_CursorPlacesSetData1[i] = 0;
    }
}

// Set the cursor speed.
void mgmode_CursorSpeedSet(s16 arg0) {
    mgmode_CursorProcData3 = arg0;
}

// Choose the place the cursor goes to.
void mgmode_CursorPlaceSet(s16 arg0) {
    mgmode_CursorProcData4 = arg0;
}

// Show or hide the cursor.
void mgmode_CursorDispSet(s16 arg0) {
    mgmode_CursorProcData6 = arg0;
}

// Stop the cursor from using a place.
void mgmode_CursorPlaceBlock(s16 arg0) {
    mgmode_CursorPlacesSetData1[arg0] = 1;
}

// Find the nearest place in the pushed direction.
s16 mgmode_CursorNeighborFind(s16 dx, s16 dy) {
    f32 dir[32][2];
    f32 dist[32];
    s16 i;
    s16 best;
    f32 x;
    f32 y;
    f32 d;
    f32 nx;
    f32 ny;
    f32 min;

    for (i = 0; (s16)mgmode_CursorProcData7[i].unk00 != -1 || (s16)mgmode_CursorProcData7[i].unk02 != -1; i++) {
        if (i == mgmode_CursorProcData4 || mgmode_CursorPlacesSetData1[i] != 0) {
            dist[i] = -1.0f;
        } else {
            x = (s16)mgmode_CursorProcData7[mgmode_CursorProcData4].unk00 - (s16)mgmode_CursorProcData7[i].unk00;
            y = (s16)mgmode_CursorProcData7[mgmode_CursorProcData4].unk02 - (s16)mgmode_CursorProcData7[i].unk02;
            dist[i] = HuSqrtf(x * x + y * y);
            d = dist[i];
            dir[i][0] = x / d;
            dir[i][1] = y / d;
        }
    }
    d = HuSqrtf(dx * dx + dy * dy);
    nx = dx / d;
    ny = dy / d;
    for (i = 0; (s16)mgmode_CursorProcData7[i].unk00 != -1 || (s16)mgmode_CursorProcData7[i].unk02 != -1; i++) {
        if (!(dist[i] < 0.0f)) {
            x = nx - dir[i][0];
            y = ny - dir[i][1];
            if (HuSqrtf(x * x + y * y) > 0.5f) {
                dist[i] = -1.0f;
            }
        }
    }
    min = 100000.0f;
    best = -1;
    for (i = 0; (s16)mgmode_CursorProcData7[i].unk00 != -1 || (s16)mgmode_CursorProcData7[i].unk02 != -1; i++) {
        if (!(dist[i] < 0.0f) && dist[i] < min) {
            min = dist[i];
            best = i;
        }
    }
    return best;
}

// Copy the position of one model to another.
void mgmode_ModelPosCopy(s16 dst, s16 src) {
    HmfModelData[dst].pos.x = HmfModelData[src].pos.x;
    HmfModelData[dst].pos.y = HmfModelData[src].pos.y;
    HmfModelData[dst].pos.z = HmfModelData[src].pos.z;
}

typedef struct MgModeFxWork {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ f32 unk08;
    /* 0x0C */ char unk0C[0x10];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
} MgModeFxWork;
extern s32 mgmode_SparklesCreateData1[];
extern s16 mgmode_SparklesCreateData2;
extern s16 mgmode_SparklesCreateData3[][4];
s16 HmfAnimRead(HmfData *, s32, char *);
void HuParticleSetup(s16, s32, s32, void (*)(s16));
void mgmode_SparklesUpdate(omObjData *);
void mgmode_SparklesMove(s16);

// Create the sparkle models of the four players.
s16 mgmode_SparklesCreate(f32 x, f32 y, f32 z, f32 w) {
    s16 i;
    s16 model;
    s16 anim;
    MgModeFxWork *work;
    omObjData *obj;

    for (i = 0; i < 4; i++) {
        model = ModelRead3(mgmode_SparklesCreateData1[i], 0x2A9);
        mgmode_SparklesCreateData3[mgmode_SparklesCreateData2][i] = model;
        anim = HmfAnimRead(HmfModelData[model].hmf, 0xB0048, "e268p01_I8");
        Hu3DModelCameraSet(model, 2);
        HmfAnimFrameSet(anim, i * 2);
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelObjAllAttrChange(model, 0x20000, 0x20000);
        Hu3DModelRemakeStatic(model);
        Hu3DModelVtxBufferCopy(model);
        Hu3DModelDynamicFree(model);
        HuParticleSetup(model, -1, 0, mgmode_SparklesMove);
        work = (MgModeFxWork *)HmfModelData[model].unkBC;
        work->unk1C = x;
        work->unk20 = y;
        work->unk24 = z;
        work->unk08 = w;
        Hu3DModelAttrChange(model, 4, 4);
    }
    obj = omAddObj(10, 10, 10, -1, mgmode_SparklesUpdate);
    obj->work[0] = mgmode_SparklesCreateData2;
    mgmode_SparklesCreateData2++;
    return obj->work[0];
}

// Turn on one player's sparkles.
void mgmode_SparklesOn(s16 arg0) {
    mgmode_SparklesOnData1[arg0] = 1;
}

// Turn off one player's sparkles.
void mgmode_SparklesOff(s16 arg0) {
    mgmode_SparklesOnData1[arg0] = 0;
}

extern s16 mgmode_SparklesUpdateData1[];
void mgmode_SparklesSpawn(s16);

// Keep a player's sparkles going.
void mgmode_SparklesUpdate(omObjData *obj) {
    s16 id;
    s16 i;

    id = obj->work[0];
    if (mgmode_SparklesOnData1[id] != 0) {
        for (i = 0; i < 4; i++) {
            Hu3DModelAttrChange(mgmode_SparklesCreateData3[id][i], 4, 0);
            if (((mgmode_SparklesUpdateData1[id] + i) & 3) == 0) {
                mgmode_SparklesSpawn(mgmode_SparklesCreateData3[id][i]);
            }
        }
        mgmode_SparklesUpdateData1[id]++;
    }
}

typedef struct MgModeSpark {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 scale;
    /* 0x08 */ f32 alpha;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec vel;
    /* 0x24 */ Vec rot;
} MgModeSpark; // sizeof 0x30

typedef struct MgModeSparkState {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 time;
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[0x52];
    /* 0x58 */ MgModeSpark *sparks;
} MgModeSparkState;

// Start new sparkle particles.
void mgmode_SparklesSpawn(s16 model) {
    HmfData *hmf;
    MgModeFxWork *w;
    MgModeSpark *p;
    s16 i;
    s16 r;
    s16 n;

    hmf = HmfModelData[model].hmf;
    w = (MgModeFxWork *)HmfModelData[model].unkBC;
    p = ((MgModeSparkState *)w)->sparks;
    r = w->unk08;
    n = hmf->unk1A;
    for (i = 0; i < n; i++, p++) {
        if (p->pos.y <= 0.0f) {
            p->pos.x = (((rand8() << 1) * r) >> 8) + w->unk1C - r;
            p->pos.y = w->unk20;
            p->pos.z = (((rand8() << 1) * r) >> 8) + w->unk24 - r;
            p->vel.x = (s32)((rand8() * 5u >> 7) - 5) / 2;
            p->vel.y = 0.0f;
            p->vel.z = (s32)((rand8() * 5u >> 7) - 5) / 2;
            p->alpha = 2.0f;
            return;
        }
    }
}

// Draw callback: move the sparkle particles.
void mgmode_SparklesMove(s16 modelId) {
    MgModeSparkState *st;
    u16 n;
    HmfData *hmf;
    MgModeSpark *p;
    s16 i;

    hmf = HmfModelData[modelId].hmf;
    st = (MgModeSparkState *)HmfModelData[modelId].unkBC;
    n = hmf->unk1A;
    if (st->time == 0) {
        st->flags &= ~4;
        p = st->sparks;
        for (i = 0; i < (s16)n; i++, p++) {
            p->alpha = p->rot.x = p->rot.y = p->rot.z = p->pos.x = p->pos.y = p->pos.z = 0.0f;
            p->scale = 1.0f;
        }
        st->time++;
    }
    p = st->sparks;
    for (i = 0; i < (s16)n; i++, p++) {
        if (p->pos.y > 0.0f) {
            p->pos.x += p->vel.x;
            p->pos.y += p->vel.y - 8.0f;
            p->pos.z += p->vel.z;
        } else {
            p->alpha = 0.0f;
        }
    }
}

// Reset the game flags when leaving.
void mgmode_FlagsRestore(void) {
    _ClearFlag(0x1C);
    SLSaveCommon(1);
    _ClearFlag(0xD);
    _SetFlag(0x1C);
}

extern s16 mgmode_ControllerNo;

// Treat the control pad as the stick.
void mgmode_DpadToStick(void) {
    f32 x;
    f32 y;
    f32 len;

    y = 0.0f;
    x = 0.0f;
    if (D_800CDA7C_main[mgmode_ControllerNo] & 0x200) {
        x = -1.0f;
    }
    if (D_800CDA7C_main[mgmode_ControllerNo] & 0x100) {
        x += 1.0f;
    }
    if (D_800CDA7C_main[mgmode_ControllerNo] & 0x800) {
        y += 1.0f;
    }
    if (D_800CDA7C_main[mgmode_ControllerNo] & 0x400) {
        y += -1.0f;
    }
    if ((x == 0.0f) & (y == 0.0f)) {
        return;
    }
    {
        len = HuSqrtf(x * x + y * y);
        D_800CBB6E_main[mgmode_ControllerNo] = x / len * 50.0f;
        D_800D20A1_main[mgmode_ControllerNo] = y / len * 50.0f;
    }
}
