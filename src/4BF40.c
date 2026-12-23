// Camera objects that build the view from the orbit values (CZoom, CRot, Center), the background
// images that scroll with the camera, and the object that runs sound and music fades. Start with
// omOutView, HuScrollBgCreate (background) and HuAudFadeCreate (fades).

#include "common.h"
#include "game/camera.h"

extern f32 D_800CB890_main;
extern f32 D_800CCF98_main[];
extern f32 D_800CE17C_main[];
extern f32 D_800D04B8_main[][6];
extern f32 D_800D4198_main[];
extern f32 D_800D5210_main;
extern omObjData *D_800CE194_main;
extern s32 D_800D6AB8_main;
extern Gfx *gMainGfxPos;

void omPracticeQuitUpdate(omObjData *);

// Object function: builds camera 0 from the orbit values CZoom, CRot and Center.
void omOutView(omObjData *object) {
    Vec pos, at, up;
    f32 rot_x = CRot.x;
    f32 rot_y = CRot.y;

    pos.x = Center.x + sindf(rot_y) * cosdf(rot_x) * CZoom;
    pos.y = Center.y + -sindf(rot_x) * CZoom;
    pos.z = Center.z + cosdf(rot_y) * cosdf(rot_x) * CZoom;
    at.x = Center.x;
    at.y = Center.y;
    at.z = Center.z;
    up.x = sindf(rot_y) * sindf(rot_x);
    up.y = cosdf(rot_x);
    up.z = cosdf(rot_y) * sindf(rot_x);
    D_800CE17C_main[0] = pos.x;
    D_800CE17C_main[1] = pos.z;
    D_800CE17C_main[-1] = CRot.y; // actually D_800CE178_main?
    D_800CE17C_main[2] = gCameraList->fov[0];
    D_800CE17C_main[3] = D_800D5210_main;
    D_800CE17C_main[4] = D_800CB890_main;
    Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
    Hu3DCamUpdateMtx(0);
}

// Object function: the same for each camera in split screen, work[0] cameras.
void omOutViewMulti(omObjData *object) {
    u8 i;

    for (i = 0; i < object->work[0]; i++) {
        Vec pos, at, up;
        f32 rot_x = CRotM[i].x;
        f32 rot_y = CRotM[i].y;

        pos.x = CenterM[i].x + sindf(rot_y) * cosdf(rot_x) * CZoomM[i];
        pos.y = CenterM[i].y + -sindf(rot_x) * CZoomM[i];
        pos.z = CenterM[i].z + cosdf(rot_y) * cosdf(rot_x) * CZoomM[i];
        at.x = CenterM[i].x;
        at.y = CenterM[i].y;
        at.z = CenterM[i].z;
        up.x = sindf(rot_y) * sindf(rot_x);
        up.y = cosdf(rot_x);
        up.z = cosdf(rot_y) * sindf(rot_x);
        D_800D04B8_main[i][1] = pos.x;
        D_800D04B8_main[i][2] = pos.z;
        D_800D04B8_main[i][0] = CRotM[i].y;
        D_800D04B8_main[i][3] = gCameraList[i].fov[0];
        D_800D04B8_main[i][4] = D_800CCF98_main[i];
        D_800D04B8_main[i][5] = D_800D4198_main[i];
        Hu3DCamSetPositionOrientation(i, &pos, &at, &up);
        Hu3DCamUpdateMtx(i);
    }
}

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} UnkStruct_800D6A78;

extern UnkStruct_800D6A78 D_800D6A78_main;
void HuScrollBgCreateOnPlane(s32, s16, s32, f32, Vec *, Vec *);

// HuScrollBgCreateOnPlane with the reference plane set to the ground (normal pointing up).
void HuScrollBgCreate(s32 priority, s16 sprite, s32 drawFunc, f32 fov, Vec *eye, Vec *target) {
    D_800D6A78_main.x = 0;
    D_800D6A78_main.y = 1.0f;
    D_800D6A78_main.z = 0;
    HuScrollBgCreateOnPlane(priority, sprite, drawFunc, fov, eye, target);
}

typedef struct UnkStruct_8004B7B0 {
    /* 0x00 */ s16 sprite;
    /* 0x04 */ f32 scaleX;
    /* 0x08 */ f32 scaleY;
    /* 0x0C */ f32 baseScaleX;
    /* 0x10 */ f32 baseScaleY;
    /* 0x14 */ f32 baseZoom;
    /* 0x18 */ f32 offsetX;
    /* 0x1C */ f32 offsetY;
    /* 0x20 */ UnkStruct_800D6A78 anchor;
    /* 0x2C */ s32 drawFunc;
    /* 0x30 */ HuCamera *cam;
} UnkStruct_8004B7B0; // size: 0x34

void HuScrollBgUpdate(omObjData *);
void HuCamOrbitFromEye(Vec *, Vec *, f32 *, Vec *, Vec *);
void HuViewPlaneHit(UnkStruct_800D6A78 *, UnkStruct_800D6A78 *);

// Creates a background object for one camera, showing the given sprite group. drawFunc draws it;
// fov, eye and target set up the camera.
void HuScrollBgCreateOnPlane(s32 priority, s16 sprite, s32 drawFunc, f32 fov, Vec *eye, Vec *target) {
    omObjData *obj;
    UnkStruct_8004B7B0 *w;
    HuCamera *cam;
    Mtx unused;

    obj = omAddObj(priority, 0, 0, -1, HuScrollBgUpdate);
    omSetStatBit(obj, 0xA0);
    w = HuMemAllocTag(sizeof(UnkStruct_8004B7B0), 0x7918);
    obj->data = w;
    w->drawFunc = drawFunc;
    w->sprite = sprite;
    HuCamOrbitFromEye(eye, target, &CZoom, &CRot, &Center);
    Hu3DCamSetPerspective(0, fov, 80.0f, 8000.0f);
    cam = gCameraList;
    HuViewPlaneHit(&w->anchor, &D_800D6A78_main);
    w->baseZoom = CZoom;
    w->baseScaleX = cam->screenScale.x / 640.0f;
    w->baseScaleY = cam->screenScale.y / 480.0f;
    w->scaleX = w->baseScaleX;
    w->scaleY = w->baseScaleY;
    w->cam = cam;
}

extern UnkStruct_800D6A78 D_800CD2A8_main[4];
void HuScrollBgCreateMultiOnPlane(u8, s32, s32, s32, f32, s32, s32);

// HuScrollBgCreateMultiOnPlane with every camera's reference plane set to the ground.
void HuScrollBgCreateMulti(u8 count, s32 priority, s32 sprites, s32 drawFunc, f32 fov, s32 eye, s32 target) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800CD2A8_main[i].x = 0;
        D_800CD2A8_main[i].y = 1.0f;
        D_800CD2A8_main[i].z = 0;
    }
    HuScrollBgCreateMultiOnPlane(count, priority, sprites, drawFunc, fov, eye, target);
}

void HuScrollBgUpdateMulti(omObjData *);

// Same as HuScrollBgCreateOnPlane for several cameras.
void HuScrollBgCreateMultiOnPlane(u8 count, s32 priority, s32 sprites, s32 drawFunc, f32 fov, s32 eye, s32 target) {
    omObjData *obj;
    UnkStruct_8004B7B0 *w;
    HuCamera *cam;
    s32 i;
    Mtx unused;
    f32 near;
    f32 far;

    obj = omAddObj((s16)priority, 0, 0, -1, HuScrollBgUpdateMulti);
    omSetStatBit(obj, 0xA0);
    w = obj->data = HuMemAllocTag(count * sizeof(UnkStruct_8004B7B0), 0x7918);
    HuCamOrbitFromEye((Vec *)eye, (Vec *)target, &CZoom, &CRot, &Center);
    near = 80.0f;
    far = 8000.0f;
    obj->work[0] = count;
    for (i = 0; i < count; i++, w++) {
        Hu3DCamSetPerspective(i, fov, near, far);
        w->drawFunc = drawFunc;
        w->sprite = ((s16 *)sprites)[i];
        CZoomM[i] = CZoom;
        CRotM[i] = CRot;
        CenterM[i] = Center;
        cam = &gCameraList[i];
        HuViewPlaneHit(&w->anchor, &D_800CD2A8_main[i]);
        w->baseZoom = CZoom;
        w->baseScaleX = cam->screenScale.x / 640.0f;
        w->baseScaleY = cam->screenScale.y / 480.0f;
        w->scaleX = w->baseScaleX;
        w->scaleY = w->baseScaleY;
        w->cam = cam;
    }
}

// Sets the RDP state used to draw the background.
void HuScrollBgSetupGfx(void) {
    gDPPipeSync(gMainGfxPos++);
    gDPSetCycleType(gMainGfxPos++, G_CYC_1CYCLE);
    gDPSetCombineLERP(gMainGfxPos++, TEXEL0, 0, TEXEL0_ALPHA, 0, TEXEL0, 0, PRIM_LOD_FRAC, 0, TEXEL0, 0, TEXEL0_ALPHA, 0, TEXEL0, 0, PRIM_LOD_FRAC, 0);
    gDPSetRenderMode(gMainGfxPos++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
    gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
    gDPSetTextureFilter(gMainGfxPos++, G_TF_BILERP);
    gDPSetTexturePersp(gMainGfxPos++, G_TP_NONE);
}

typedef struct UnkStripDraw {
    /* 0x00 */ s16 sprite;
    /* 0x04 */ f32 scaleX;
    /* 0x08 */ f32 scaleY;
    /* 0x0C */ char unk0C[0xC];
    /* 0x18 */ f32 x;
    /* 0x1C */ f32 y;
    /* 0x20 */ char unk20[0x10];
    /* 0x30 */ HuCamera *cam;
} UnkStripDraw;

// Draws the background image in strips, scaled and offset to follow the camera.
void HuScrollBgDraw(UnkStripDraw *bg) {
    HuSprite *spr;
    u16 width;
    u16 height;
    u16 rows;
    s16 ulx;
    s16 uly;
    s16 lrx;
    s16 lry;
    s32 t;
    f32 hw;
    f32 hh;
    f32 x0;
    f32 y;
    f32 x1;
    f32 y1;
    f32 step;
    f32 yEnd;

    spr = HuSprGet(bg->sprite, 0);
    width = spr->unk_84->unk14;
    height = spr->unk_84->unk16;
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gMainGfxPos++, spr->unk_84->unk0C);
    ulx = bg->cam->screenLeft;
    uly = bg->cam->screenTop;
    lrx = bg->cam->screenRight;
    lry = bg->cam->screenBottom;
    gDPSetScissorFrac(gMainGfxPos++, G_SC_NON_INTERLACE, ulx * 4.0f, uly * 4.0f, lrx * 4.0f, lry * 4.0f);
    hw = width / 2.0f * bg->scaleX;
    hh = height / 2.0f * bg->scaleY;
    x0 = (lrx - ulx) / 2.0f - hw - bg->x + ulx;
    y = (lry - uly) / 2.0f - hh - bg->y + uly;
    x1 = (lrx - ulx) / 2.0f + hw - bg->x + ulx;
    y1 = (lry - uly) / 2.0f + hh - bg->y + uly;
    rows = 0x800 / width - 1;
    x1 -= 1.0f;
    y1 -= 1.0f;
    step = (f32)fabs((f64)y1 - y) / (u16)(height / rows);
    for (t = 0; t < height - 1; t += rows) {
        if (t + rows >= height - 1) {
            rows = height - t - 1;
        }
        yEnd = y + step;
        if (uly <= yEnd) {
            if (y1 < yEnd) {
                step = y1 - y;
            }
            gDPLoadTextureTile(gMainGfxPos++, spr->unk_84->unk08, G_IM_FMT_CI, G_IM_SIZ_8b, width, height, 0, t, width,
                               t + rows, 0, G_TX_WRAP, G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gSPScisTextureRectangle(gMainGfxPos++, (s32)(x0 * 4.0f), (s32)(y * 4.0f), (s32)(x1 * 4.0f),
                                    (s32)((y + step) * 4.0f), G_TX_RENDERTILE, 0, t << 5,
                                    (s32)(1024.0f / bg->scaleX), (s32)(1024.0f / bg->scaleY));
        }
        y += step;
        if (lry <= y) {
            break;
        }
    }
}


void Hu3DCam3DToViewport(s16, UnkStruct_800D6A78 *, f32 *);

// Updates the camera, works out the image scale and offset from how far the view has moved,
// and calls the draw function.
void HuScrollBgUpdate(omObjData *object) {
    UnkStruct_8004B7B0 *w = object->data;
    Vec pos, at, up;
    UnkStruct_800D6A78 hit;
    f32 a[2];
    f32 b[2];
    f32 dist;
    f32 rot_x = CRot.x;
    f32 rot_y = CRot.y;

    pos.x = Center.x + CZoom * (sindf(rot_y) * cosdf(rot_x));
    pos.y = Center.y + -sindf(rot_x) * CZoom;
    pos.z = Center.z + cosdf(rot_y) * cosdf(rot_x) * CZoom;
    at.x = Center.x;
    at.y = Center.y;
    at.z = Center.z;
    up.x = sindf(rot_y) * sindf(rot_x);
    up.y = cosdf(rot_x);
    up.z = cosdf(rot_y) * sindf(rot_x);
    D_800CE17C_main[0] = pos.x;
    D_800CE17C_main[1] = pos.z;
    D_800CE17C_main[-1] = CRot.y;
    D_800CE17C_main[2] = gCameraList->fov[0];
    D_800CE17C_main[3] = D_800D5210_main;
    D_800CE17C_main[4] = D_800CB890_main;
    Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
    Hu3DCamUpdateMtx(0);
    dist = HuSqrtf((Center.x - pos.x) * (Center.x - pos.x) + (Center.y - pos.y) * (Center.y - pos.y) + (Center.z - pos.z) * (Center.z - pos.z));
    w->scaleX = w->baseZoom / dist * w->baseScaleX;
    w->scaleY = w->baseZoom / dist * w->baseScaleY;
    HuViewPlaneHit(&hit, &D_800D6A78_main);
    Hu3DCam3DToViewport(0, &hit, a);
    Hu3DCam3DToViewport(0, &w->anchor, b);
    w->offsetX = (a[0] - b[0]) * w->baseScaleX;
    w->offsetY = (a[1] - b[1]) * w->baseScaleY;
    if (w->drawFunc != 0) {
        HuScrollBgSetupGfx();
        ((void (*)(UnkStruct_8004B7B0 *))w->drawFunc)(w);
        gSPEndDisplayList(gMainGfxPos++);
    }
}

// HuScrollBgUpdate for each camera.
void HuScrollBgUpdateMulti(omObjData *object) {
    UnkStruct_8004B7B0 *w = object->data;
    u32 i;

    HuScrollBgSetupGfx();
    for (i = 0; i < object->work[0]; i++, w++) {
        Vec pos, at, up;
        UnkStruct_800D6A78 hit;
        f32 a[2];
        f32 b[2];
        f32 dist;
        f32 rot_x = CRotM[i].x;
        f32 rot_y = CRotM[i].y;

        pos.x = CenterM[i].x + sindf(rot_y) * cosdf(rot_x) * CZoomM[i];
        pos.y = CenterM[i].y + -sindf(rot_x) * CZoomM[i];
        pos.z = CenterM[i].z + CZoomM[i] * (cosdf(rot_y) * cosdf(rot_x));
        at.x = CenterM[i].x;
        at.y = CenterM[i].y;
        at.z = CenterM[i].z;
        up.x = sindf(rot_y) * sindf(rot_x);
        up.y = cosdf(rot_x);
        up.z = cosdf(rot_y) * sindf(rot_x);
        D_800D04B8_main[i][1] = pos.x;
        D_800D04B8_main[i][2] = pos.z;
        D_800D04B8_main[i][0] = CRotM[i].y;
        D_800D04B8_main[i][3] = gCameraList[i].fov[0];
        D_800D04B8_main[i][4] = D_800CCF98_main[i];
        D_800D04B8_main[i][5] = D_800D4198_main[i];
        Hu3DCamSetPositionOrientation(i, &pos, &at, &up);
        Hu3DCamUpdateMtx(i);
        dist = HuSqrtf((CenterM[i].x - pos.x) * (CenterM[i].x - pos.x) + (CenterM[i].y - pos.y) * (CenterM[i].y - pos.y) + (CenterM[i].z - pos.z) * (CenterM[i].z - pos.z));
        w->scaleX = w->baseZoom / dist * w->baseScaleX;
        w->scaleY = w->baseZoom / dist * w->baseScaleY;
        HuViewPlaneHit(&hit, &D_800CD2A8_main[i]);
        Hu3DCam3DToViewport(0, &hit, a);
        Hu3DCam3DToViewport(0, &w->anchor, b);
        w->offsetX = (a[0] - b[0]) * w->baseScaleX;
        w->offsetY = (a[1] - b[1]) * w->baseScaleY;
        if (w->drawFunc != 0) {
            ((void (*)(UnkStruct_8004B7B0 *))w->drawFunc)(w);
            if (i != object->work[0] - 1) {
                gDPPipeSync(gMainGfxPos++);
            }
        }
    }
    gSPEndDisplayList(gMainGfxPos++);
}

// Finds where the camera's view line meets the plane through the origin with the given normal.
void HuViewPlaneHit(UnkStruct_800D6A78 *out, UnkStruct_800D6A78 *normal) {
    Vec eye;
    f32 rotX;
    f32 rotY;
    f32 dx, dy, dz;
    f32 dist;
    f32 t;

    rotX = CRot.x;
    rotY = CRot.y;
    eye.x = Center.x + sindf(rotY) * cosdf(rotX) * CZoom;
    eye.y = -sindf(rotX) * CZoom + Center.y;
    eye.z = cosdf(rotY) * cosdf(rotX) * CZoom + Center.z;
    dist = HuSqrtf((Center.x - eye.x) * (Center.x - eye.x) + (Center.y - eye.y) * (Center.y - eye.y) + (Center.z - eye.z) * (Center.z - eye.z));
    dx = (eye.x - Center.x) / dist;
    dy = (eye.y - Center.y) / dist;
    dz = (eye.z - Center.z) / dist;
    dist = dx * normal->x + dy * normal->y + dz * normal->z;
    t = (-eye.x * normal->x + -eye.y * normal->y + -eye.z * normal->z) / dist;
    out->x = dx * t + eye.x;
    out->y = dy * t + eye.y;
    out->z = dz * t + eye.z;
}

// Converts a camera position and target into zoom, rotation and center.
void HuCamOrbitFromEye(Vec *eye, Vec *target, f32 *zoom, Vec *rot, Vec *center) {
    f32 m[4][4];
    f32 dx;
    f32 dy;
    f32 dz;
    f32 angle;
    f32 x;
    f32 y;

    dx = eye->x - target->x;
    dy = eye->y - target->y;
    dz = eye->z - target->z;
    *zoom = HuSqrtf(dx * dx + dy * dy + dz * dz);
    angle = atan2df(dz, dx);
    rot->y = -(angle - 90.0f);
    angle = -angle;
    m[0][0] = m[2][2] = cosdf(angle);
    m[2][0] = -sindf(angle);
    m[0][2] = sindf(angle);
    m[1][1] = m[3][3] = 1.0f;
    m[1][0] = m[3][0] = m[0][1] = m[2][1] = m[3][1] = m[1][2] = m[3][2] = m[0][3] = m[1][3] = m[2][3] = 0.0f;
    x = dx * m[0][0] + dy * m[1][0] + dz * m[2][0];
    y = dx * m[0][1] + dy * m[1][1] + dz * m[2][1];
    rot->x = -atan2df(y, x);
    rot->z = 0.0f;
    center->x = target->x;
    center->y = target->y;
    center->z = target->z;
}

// Creates an object that sets D_800D530C_main after D_800D6AB8_main updates. The same flag is
// set when a practice game is quit from the controller (see omSysPauseProc).
void omPracticeQuitCreate() {
    D_800CE194_main = omAddObj(0x7FD8, 0, 0, -1, omPracticeQuitUpdate);
    omSetStatBit(D_800CE194_main, 0xA0);
    D_800CE194_main->work[0] = D_800D6AB8_main;
}

// Counts down, then sets D_800D530C_main every update.
void omPracticeQuitUpdate(omObjData *object) {
    u32 *count;

    count = object->work;
    if (object->work[0] == 0) {
        D_800D530C_main = 1;
        return;
    }
    *count -= 1;
}

typedef struct UnkStruct_8004CF30 {
    /* 0x00 */ void *fadeVol;
    /* 0x04 */ void *fadeStep;
    /* 0x08 */ void *holdVol;
    /* 0x0C */ void *holdStep;
    /* 0x10 */ u8 *flags;
    /* 0x14 */ s16 musFadeF0;
    /* 0x16 */ s16 musFadeF1;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ f32 musStep0;
    /* 0x20 */ f32 musStep1;
    /* 0x24 */ f32 musLimit0;
    /* 0x28 */ f32 musLimit1;
    /* 0x2C */ f32 musVol0;
    /* 0x30 */ f32 musVol1;
    /* 0x34 */ s16 resumeMusic;
} UnkStruct_8004CF30; // size: 0x38

extern omObjData *D_800D6A40_main;
extern str800D5298 D_800D1398_main;
extern s16 D_800A1910_main;
void HuAudFadeProc(omObjData *);

// Creates the object that runs sound and music fades, with per-channel work arrays.
void HuAudFadeCreate(void) {
    UnkStruct_8004CF30 *w;
    s32 i;

    D_800D6A40_main = omAddObj(0x7FD8, 0, 0, -1, HuAudFadeProc);
    D_800D6A40_main->data = HuMemAllocTag(sizeof(UnkStruct_8004CF30), 0x7918);
    w = D_800D6A40_main->data;
    HuSndConfigCopy(&D_800D1398_main);
    D_800A1910_main = D_800D1398_main.unk56;
    w->fadeVol = HuMemAllocTag(D_800A1910_main * 4, 0x7918);
    w->fadeStep = HuMemAllocTag(D_800A1910_main * 4, 0x7918);
    w->holdVol = HuMemAllocTag(D_800A1910_main * 4, 0x7918);
    w->holdStep = HuMemAllocTag(D_800A1910_main * 4, 0x7918);
    w->flags = HuMemAllocTag(D_800A1910_main, 0x7918);
    omSetStatBit(D_800D6A40_main, 0xA0);
    for (i = 0; i < D_800A1910_main; i++) {
        w->flags[i] = 0;
    }
    w->musFadeF0 = 0;
    w->musLimit0 = -1.0f;
    w->musStep0 = 0;
    w->unk18 = 0;
    w->musFadeF1 = 0;
    w->musLimit1 = -1.0f;
    w->musStep1 = 0;
    w->unk1A = 0;
    w->resumeMusic = -1;
}

extern u16 D_800A1906_main;
extern s16 D_800D037E_main;
s32 HuSndSeStateGet(s16);
void HuSndSeVolSet(s16, s16);
void HuSndSeStop(s16);

// Each update: steps channel fades and music volume fades, and fades the main music back in
// when the second sequence has ended.
void HuAudFadeProc(omObjData *obj) {
    UnkStruct_8004CF30 *w;
    s16 i;
    u8 flags;
    s32 playing;
    f32 v;

    w = D_800D6A40_main->data;
    for (i = 0; i < D_800A1910_main; i++) {
        flags = w->flags[i];
        playing = HuSndSeStateGet(i);
        if (flags & 2) {
            if (playing == 0) {
                w->flags[i] &= ~1;
                w->flags[i] &= ~4;
            } else if (flags & 4) {
                ((f32 *)w->holdVol)[i] -= ((f32 *)w->holdStep)[i];
                if (((f32 *)w->holdVol)[i] <= 0.0f) {
                    ((f32 *)w->holdVol)[i] = 0.0f;
                    HuSndSeVolSet(i, 0);
                    w->flags[i] &= ~4;
                } else {
                    HuSndSeVolSet(i, ((f32 *)w->holdVol)[i]);
                }
            }
        } else if (w->flags[i] & 1) {
            if (playing == 0) {
                w->flags[i] &= ~1;
            } else {
                ((f32 *)w->fadeVol)[i] -= ((f32 *)w->fadeStep)[i];
                if (((f32 *)w->fadeVol)[i] <= 0.0f) {
                    ((f32 *)w->fadeVol)[i] = 0.0f;
                    HuSndSeVolSet(i, 0);
                    HuSndSeStop(i);
                    w->flags[i] &= ~1;
                } else {
                    HuSndSeVolSet(i, ((f32 *)w->fadeVol)[i]);
                }
            }
        }
    }
    if ((D_800A1906_main & 0x10) && w->resumeMusic >= 0) {
        HuAudSeqVolFadeIn(w->resumeMusic);
        w->resumeMusic = -1;
    }
    if (w->musFadeF0 == 1) {
        v = w->musVol0 += w->musStep0;
        if (w->musStep0 < 0.0f) {
            if (v < 0.0f) {
                v = w->musVol0 = 0.0f;
                w->musFadeF0 = 0;
            }
        } else if (w->musLimit0 < v) {
            v = w->musVol0 = w->musLimit0;
            w->musFadeF0 = 0;
        }
        HuSndMusVolSet(D_800CDBC8_main, v);
    }
    if (w->musFadeF1 == 1) {
        v = w->musVol1 += w->musStep1;
        if (w->musStep1 < 0.0f) {
            if (v < 0.0f) {
                v = w->musVol1 = 0.0f;
                w->musFadeF1 = 0;
            }
        } else if (w->musLimit1 < v) {
            v = w->musVol1 = w->musLimit1;
            w->musFadeF1 = 0;
        }
        HuSndMusVolSet(D_800D037E_main, v);
    }
}
