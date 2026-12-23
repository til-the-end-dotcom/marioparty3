#include "common.h"

#include "malloc.h"
#include "mallocblock.h"
#include "PR/ultratypes.h"
#include "mgEnter.h"

extern s16 mgEnter_PictureSprite;
extern s16 mgEnter_PictureSlot;
extern u16 *mgEnter_PictureBuffer[3];
extern void *mgEnter_PictureDataOrig;
extern s16 mgEnter_PictureBufferNo;
extern D_800CD1DC_main_Struct *D_800CD1DC_main;

extern f32 mgEnter_Fov;
extern f32 mgEnter_Near;
extern f32 mgEnter_Far;

// Developer aid: move the camera with the second controller.
void mgEnter_DebugCameraControl(void) {
    f32 rx;
    f32 ry;
    f32 spd;
    f32 len;
    f32 s;

    if (D_800D5558_main[1] & 0x10) {
        osSyncPrintf("\t{\n\t{%4.1f,%4.1f,%4.1f},\n", CRot.x, CRot.y, CRot.z);
        osSyncPrintf("\t{%4.1f,%4.1f,%4.1f},\n", Center.x, Center.y, Center.z);
        osSyncPrintf("\t%4.1f,%4.1f\n\t},\n", CZoom, mgEnter_Fov);
    }
    if (D_800CDA7C_main[1] & 8) {
        CZoom = (D_800CDA7C_main[1] & 0x2000) ? CZoom + 30.0f : CZoom + 10.0f;
    }
    if ((D_800CDA7C_main[1] & 4) && CZoom - 10.0f != 0.0f) {
        CZoom = (D_800CDA7C_main[1] & 0x2000) ? CZoom - 30.0f : CZoom - 10.0f;
    }
    if (D_800CDA7C_main[1] & 2) {
        mgEnter_Fov += 1.0f;
    }
    if (D_800CDA7C_main[1] & 1) {
        mgEnter_Fov -= 1.0f;
    }
    Hu3DCamSetPerspective(0, mgEnter_Fov, mgEnter_Near, mgEnter_Far);
    rx = CRot.x;
    ry = CRot.y;
    spd = (D_800CDA7C_main[1] & 0x2000) ? 5.0f : 2.0f;
    ry += (-D_800CBB6E_main[1] / 30) * spd;
    if (ry >= 360.0f) {
        ry -= 360.0f;
    } else if (ry < 0.0f) {
        ry += 360.0f;
    }
    CRot.y = ry;
    rx += (s8)(D_800D20A1_main[1] / 30) * spd;
    if (rx >= 360.0f) {
        rx -= 360.0f;
    } else if (rx < 0.0f) {
        rx += 360.0f;
    }
    CRot.x = rx;
    spd = (D_800CDA7C_main[1] & 0x2000) ? 10.0f : 2.0f;
    if (D_800CDA7C_main[1] & 0x800) {
        Center.x += sindf(ry) * sindf(rx) * -spd;
        Center.y += cosdf(rx) * -spd;
        Center.z += cosdf(ry) * sindf(rx) * -spd;
    } else if (D_800CDA7C_main[1] & 0x400) {
        Center.x += sindf(ry) * sindf(rx) * spd;
        Center.y += cosdf(rx) * spd;
        Center.z += cosdf(ry) * sindf(rx) * spd;
    } else if (D_800CDA7C_main[1] & 0x200) {
        rx = gCameraList->pos.z - Center.z;
        s = -(gCameraList->pos.x - Center.x);
        len = 1.0f / HuSqrtf(rx * rx + s * s);
        Center.x += rx * len * spd;
        Center.y += 0.0f;
        Center.z += s * len * spd;
    } else if (D_800CDA7C_main[1] & 0x100) {
        rx = -(gCameraList->pos.z - Center.z);
        s = gCameraList->pos.x - Center.x;
        len = 1.0f / HuSqrtf(rx * rx + s * s);
        Center.x += rx * len * spd;
        Center.y += 0.0f;
        Center.z += s * len * spd;
    }
}

extern s8 mgEnter_CameraMode;
extern Vec mgEnter_FixedAt;
extern Vec mgEnter_FixedPos;
extern f32 D_800CE17C_main[];
extern f32 D_800D5210_main;
extern f32 D_800CB890_main;
#define MG_ROT_X(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (x) + (1.0f - (x) * (x)) * cosdf(a)) + (vy) * ((x) * (y) * (1.0f - cosdf(a)) - (z) * sindf(a)) + (vz) * ((x) * (z) * (1.0f - cosdf(a)) + (y) * sindf(a)))
#define MG_ROT_Y(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (y) * (1.0f - cosdf(a)) + (z) * sindf(a)) + (vy) * ((y) * (y) + (1.0f - (y) * (y)) * cosdf(a)) + (vz) * ((y) * (z) * (1.0f - cosdf(a)) - (x) * sindf(a)))
#define MG_ROT_Z(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (z) * (1.0f - cosdf(a)) - (y) * sindf(a)) + (vy) * ((y) * (z) * (1.0f - cosdf(a)) + (x) * sindf(a)) + (vz) * ((z) * (z) + (1.0f - (z) * (z)) * cosdf(a)))

// Process: set the view from the camera values.
void mgEnter_CameraUpdate(void) {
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

    while (TRUE) {
        if (mgEnter_CameraMode == 0) {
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
            len = HuSqrtf(dx * dx + dy * dy + dz * dz);
            dx /= len;
            dy /= len;
            dz /= len;
            up.x = MG_ROT_X(dx, dy, dz, rz, ux, uy, uz);
            up.y = MG_ROT_Y(dx, dy, dz, rz, ux, uy, uz);
            up.z = MG_ROT_Z(dx, dy, dz, rz, ux, uy, uz);
        } else {
            pos = mgEnter_FixedPos;
            at = mgEnter_FixedAt;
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
        HuPrcVSleep();
    }
}

// Create the sprite that shows a mini-game picture.
s16 mgEnter_PictureCreate(void) {
    s16 sprGrp;
    s16 i;

    mgEnter_PictureSprite = espFileLoad(0x12000E);
    sprGrp = InitEspriteSlot(mgEnter_PictureSprite, 0, 1);
    mgEnter_PictureSlot = sprGrp;
    for (i = 0; i < ARRAY_COUNT(mgEnter_PictureBuffer); i++) {
        mgEnter_PictureBuffer[i] = HuMemAllocTag(0x6000, 0x7918);
    }
    mgEnter_PictureDataOrig = HuSprGet(D_800CD1DC_main[sprGrp].unk04, 0)->unk_84->unk00->unk00;
    mgEnter_PictureBufferNo = 0;
    espDispOff(sprGrp);
    return sprGrp;
}

// Load and decode a mini-game picture.
void mgEnter_PictureLoad(s16 arg0) {
    HvqImageHeader *imageData;
    HvqFileHeader *decodeData;
    u8 *workBuffer;

    imageData = DataRead(arg0 | 0x170000);
    decodeData = DataRead((arg0 + 1) | 0x170000);
    hvqMpsInit1(0xFF);
    hvqMpsDecodeStart1(decodeData);
    workBuffer = HuMemMemoryAllocPerm(0xC00);
    hvqMpsDecode1(imageData, mgEnter_PictureBuffer[mgEnter_PictureBufferNo], 0x80, workBuffer);
    HuMemMemoryFreePerm(workBuffer);
    DataClose(imageData);
    DataClose(decodeData);
    HuSprGet(D_800CD1DC_main[mgEnter_PictureSlot].unk04, 0)->unk_84->unk00->unk00 =
        mgEnter_PictureBuffer[mgEnter_PictureBufferNo];
    mgEnter_PictureBufferNo++;
    if (mgEnter_PictureBufferNo >= ARRAY_COUNT(mgEnter_PictureBuffer)) {
        mgEnter_PictureBufferNo = 0;
    }
    espDispOn(mgEnter_PictureSlot);
}

// Free the picture.
void mgEnter_PictureKill(void) {
    s16 i;

    HuSprGet(D_800CD1DC_main[mgEnter_PictureSlot].unk04, 0)->unk_84->unk00->unk00 = mgEnter_PictureDataOrig;
    espKill(mgEnter_PictureSlot);
    HuSprKill(mgEnter_PictureSprite);
    for (i = 0; i < ARRAY_COUNT(mgEnter_PictureBuffer); i++) {
        HuMemFree(mgEnter_PictureBuffer[i]);
    }
}

extern s16 mgEnter_PadNo;

// Make the D-pad act as the stick.
void mgEnter_DpadToStick(void) {
    f32 y = 0.0f;
    f32 x = 0.0f;
    f32 len;

    if (D_800CDA7C_main[mgEnter_PadNo] & 0x200) {
        x -= 1.0f;
    }
    if (D_800CDA7C_main[mgEnter_PadNo] & 0x100) {
        x += 1.0f;
    }
    if (D_800CDA7C_main[mgEnter_PadNo] & 0x800) {
        y += 1.0f;
    }
    if (D_800CDA7C_main[mgEnter_PadNo] & 0x400) {
        y += -1.0f;
    }
    if (x == 0.0f && y == 0.0f) {
        return;
    }
    len = HuSqrtf(x * x + y * y);
    D_800CBB6E_main[mgEnter_PadNo] = x / len * 50.0f;
    D_800D20A1_main[mgEnter_PadNo] = y / len * 50.0f;
}
