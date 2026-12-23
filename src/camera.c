// The 3D cameras. There are 6 slots; each keeps a matrix set per frame buffer, a viewport and a
// scissor box.
// A camera can follow a camera that is animated inside a loaded model (modelNo is that model's id).

#include "game/camera.h"
#include "mallocblock.h"
#include "include_asm.h"
#include "macros.h"
#include "types.h"

typedef struct Vec2f {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} Vec2f;

// EXTERN
f32 cosdf(f32);
f32 sindf(f32);
void HuMtxIdent(Mtx *);

extern HuCamera *gCameraList;
extern Vec cameraViewportScaleDef;
extern Vec cameraViewportTransDef;
extern RectF cameraScissorDef;
extern s16 Hu3DCamNum;
extern HuCamMtxs *Hu3DCamMtxP;
extern HuCamera *Hu3DCameraCur;
extern u8 Hu3DBufNum;
extern u8 Hu3DBufNo;
extern s16 Hu3DCamBufNo;

// Allocate the 6 cameras and give each a default field of view, viewport and scissor box.
void Hu3DCamInit(u32 mode) {
    s16 cam;
    s16 buf;

    Hu3DCamNum = mode;
    Hu3DCamBufNo = 0;
    if (gCameraList != NULL) {
        HuMemFree(gCameraList);
    }
    gCameraList = HuMemAlloc(0xD20);
    for (cam = 0; cam < 6; cam++) {
        gCameraList[cam].fov[0] = 45.0f;
        gCameraList[cam].fov[1] = 80.0f;
        gCameraList[cam].fov[2] = 8000.0f;
        gCameraList[cam].unk2 = 0;
        gCameraList[cam].modelNo = -1;
        CameraViewportSet(cam, &cameraViewportScaleDef, &cameraViewportTransDef);
        CameraScissorSet(cam, &cameraScissorDef);
        gCameraList[cam].modelHook = NULL;
        gCameraList[cam].preDrawHook = NULL;
        gCameraList[cam].postDrawHook = NULL;
        for (buf = 0; buf < Hu3DBufNum; buf++) {
            HuMtxIdent(&gCameraList[cam].mtxs[buf].perspMtx);
            HuMtxIdent(&gCameraList[cam].mtxs[buf].lookAtMtx);
        }
    }
    Hu3DCameraCur = gCameraList;
    Hu3DCamMtxP = gCameraList->mtxs;
}

// Use the matrix set of the current frame buffer.
void Hu3DCamBufSync(void) {
    Hu3DCamBufNo = Hu3DBufNo;
}

// Set a camera's position, target and up vector.
void Hu3DCamSetPositionOrientation(s16 camIndex, Vec *pos, Vec *at, Vec *up) {
    HuCamera *camera = &gCameraList[camIndex];
    camera->pos = *pos;
    camera->at = *at;
    camera->up = *up;
}

// Set a camera's field of view and near and far planes.
void Hu3DCamSetPerspective(s16 camIndex, f32 fov, f32 near, f32 far) {
    HuCamera *camera = &gCameraList[camIndex];
    camera->fov[0] = fov;
    camera->fov[1] = near;
    camera->fov[2] = far;
    camera->perspNorm = 1;
}

// Set a camera's scissor box.
void CameraScissorSet(s16 camIndex, RectF *rect) {
    HuCamera *camera = &gCameraList[camIndex];
    camera->screenLeft = rect->x1;
    camera->screenTop = rect->y1;
    camera->screenRight = rect->x2;
    camera->screenBottom = rect->y2;
}

// Set a camera's viewport scale and position.
void CameraViewportSet(s16 camIndex, Vec *scale, Vec *pos) {
    HuCamera *camera = &gCameraList[camIndex];
    camera->screenScale = *scale;
    camera->screenPos = *pos;
}

// Rebuild a camera's projection and view matrices.
void Hu3DCamUpdateMtx(s16 camIndex) {
    HuCamera *camera;
    HuCamMtxs *mtxs;

    camera = &gCameraList[camIndex];
    mtxs = &camera->mtxs[Hu3DCamBufNo];

    guPerspective(&mtxs->perspMtx, &camera->perspNorm, camera->fov[0], (SCREEN_WIDTH / SCREEN_HEIGHT), camera->fov[1], camera->fov[2], 1.0f);
    guLookAt(&mtxs->lookAtMtx, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x, camera->up.y, camera->up.z);
}

// Load a camera's viewport and matrices into the display list.
void Hu3DCamDisplayListSet(s16 camIndex, Gfx **dispList) {
    HuCamMtxs *camMtx;
    HuCamera *camera;

    camera = &gCameraList[camIndex];
    camMtx = &camera->mtxs[Hu3DCamBufNo];
    camera->viewports[Hu3DCamBufNo].vp.vscale[0] = (s16)camera->screenScale.x;
    camera->viewports[Hu3DCamBufNo].vp.vscale[1] = (s16)camera->screenScale.y;
    camera->viewports[Hu3DCamBufNo].vp.vscale[2] = (s16)camera->screenScale.z;
    camera->viewports[Hu3DCamBufNo].vp.vtrans[0] = (s16)camera->screenPos.x;
    camera->viewports[Hu3DCamBufNo].vp.vtrans[1] = (s16)camera->screenPos.y;
    camera->viewports[Hu3DCamBufNo].vp.vtrans[2] = (s16)camera->screenPos.z;

    gSPViewport((*dispList)++, &camera->viewports[Hu3DCamBufNo].vp);
    gSPPerspNormalize((*dispList)++, camera->perspNorm);
    gSPMatrix((*dispList)++, osVirtualToPhysical(&camMtx->perspMtx), G_MTX_PROJECTION | G_MTX_LOAD);
    gSPMatrix((*dispList)++, OS_PHYSICAL_TO_K0(&camMtx->lookAtMtx), G_MTX_LOAD);
}

// Load a camera's scissor box into the display list.
void Hu3DCamScissorApply(s16 camIndex, Gfx **dispList) {
    HuCamera *camera = &gCameraList[camIndex];
    gDPSetScissor((*dispList)++, G_SC_NON_INTERLACE, camera->screenLeft, camera->screenTop, camera->screenRight, camera->screenBottom);
}

// Store a callback, taking a model, and its argument in the camera.
void Hu3DCamModelHookSet(s16 camIndex, void (*func)(void *, struct HmfModel *), void *data) {
    HuCamera *camera = &gCameraList[camIndex];
    camera->modelHook = func;
    camera->modelHookData = data;
}

// Set a function to call before the camera's view is drawn.
void Hu3DCamPreDrawHookSet(s16 camIndex, void (*func)(s32)) {
    gCameraList[camIndex].preDrawHook = func;
}

// Set a function to call after the camera's view is drawn.
void Hu3DCamPostDrawHookSet(s16 camIndex, void (*func)(s32)) {
    gCameraList[camIndex].postDrawHook = func;
}

// World position to screen coordinates, for a full screen 320x240 view.
void Hu3DCam3DToScreen(s16 camIndex, Vec *worldPos, Vec2f *outPos) {
    f32 x;
    f32 y;
    f32 z;
    f32 projectedX;
    f32 projectedY;
    f32 projectedZ;
    HuCamera *camera;
    HuMtx4F viewMtx;

    camera = &gCameraList[camIndex];
    HuMtxLookAtF(
        viewMtx,
        camera->pos.x,
        camera->pos.y,
        camera->pos.z,
        camera->at.x,
        camera->at.y,
        camera->at.z,
        camera->up.x,
        camera->up.y,
        camera->up.z);

    x = worldPos->x;
    y = worldPos->y;
    z = worldPos->z;
    x -= camera->pos.x;
    y -= camera->pos.y;
    z -= camera->pos.z;
    projectedX = ((x * viewMtx[0][0]) + (y * viewMtx[1][0])) + (z * viewMtx[2][0]);
    projectedY = ((x * viewMtx[0][1]) + (y * viewMtx[1][1])) + (z * viewMtx[2][1]);
    projectedZ = ((x * viewMtx[0][2]) + (y * viewMtx[1][2])) + (z * viewMtx[2][2]);
    x = sindf(camera->fov[0] / 2.0f) / cosdf(camera->fov[0] / 2.0f) * projectedZ * ASPECT_RATIO;
    y = (sindf(camera->fov[0] / 2.0f) / cosdf(camera->fov[0] / 2.0f)) * projectedZ;
    outPos->x = (projectedX * (SCREEN_WIDTH_CENTER / (-x))) + SCREEN_WIDTH_CENTER;
    outPos->y = ((projectedY * (SCREEN_HEIGHT_CENTER / y)) + SCREEN_HEIGHT_CENTER);
}

// Like Hu3DCam3DToScreen, but for the camera's own viewport size and position.
void Hu3DCam3DToViewport(s16 camIndex, Vec *worldPos, Vec *outPos) {
    f32 x;
    f32 y;
    f32 z;
    f32 projectedX;
    f32 projectedY;
    f32 projectedZ;
    HuCamera *camera;
    HuMtx4F viewMtx;
    f32 halfW;
    f32 halfH;

    camera = &gCameraList[camIndex];
    HuMtxLookAtF(
        viewMtx,
        camera->pos.x,
        camera->pos.y,
        camera->pos.z,
        camera->at.x,
        camera->at.y,
        camera->at.z,
        camera->up.x,
        camera->up.y,
        camera->up.z);

    x = worldPos->x;
    y = worldPos->y;
    z = worldPos->z;
    x -= camera->pos.x;
    y -= camera->pos.y;
    z -= camera->pos.z;
    projectedX = ((x * viewMtx[0][0]) + (y * viewMtx[1][0])) + (z * viewMtx[2][0]);
    projectedY = ((x * viewMtx[0][1]) + (y * viewMtx[1][1])) + (z * viewMtx[2][1]);
    projectedZ = ((x * viewMtx[0][2]) + (y * viewMtx[1][2])) + (z * viewMtx[2][2]);
    x = sindf(camera->fov[0] / 2.0f) / cosdf(camera->fov[0] / 2.0f) * projectedZ * (camera->screenScale.x / camera->screenScale.y);
    y = (sindf(camera->fov[0] / 2.0f) / cosdf(camera->fov[0] / 2.0f)) * projectedZ;
    halfW = camera->screenPos.x / 4.0f;
    outPos->x = (projectedX * (halfW / (-x))) + halfW;
    halfH = camera->screenPos.y / 4.0f;
    outPos->y = ((projectedY * (halfH / y)) + halfH);
}

// Screen point to x and y in camera space at distance dist in front of the camera.
void Hu3DCamScreenTo3D(s16 camIndex, f32 dist, Vec2f *screen, Vec2f *out) {
    HuCamera *camera;
    HuMtx4F viewMtx;
    f32 x;
    f32 y;
    f32 sx;
    f32 sy;

    camera = &gCameraList[camIndex];
    HuMtxLookAtF(
        viewMtx,
        camera->pos.x,
        camera->pos.y,
        camera->pos.z,
        camera->at.x,
        camera->at.y,
        camera->at.z,
        camera->up.x,
        camera->up.y,
        camera->up.z);
    y = sindf(camera->fov[0] / 2.0f) / cosdf(camera->fov[0] / 2.0f) * dist;
    x = y * ASPECT_RATIO;
    sx = screen->x / 320.0f;
    sy = (240.0f - screen->y) / 240.0f;
    out->x = (x + x) * sx - x;
    out->y = (y + y) * sy - y;
}

typedef struct HmfCameraView {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec at;
    /* 0x20 */ Vec up;
} HmfCameraView;

// If the camera follows a model, take position and target from that model's camera data, work out
// the up vector and rebuild the matrices.
void Hu3DCamMotionApply(s16 cam) {
    HuCamera *camera;
    HmfData *hmf;
    HmfCameraView *obj;
    f32 x, y, z;
    f32 ux, uy, uz;
    f32 len;
    f32 angle;

    camera = &gCameraList[cam];
    hmf = HmfModelData[camera->modelNo].hmf;
    if (hmf == NULL) {
        return;
    }
    obj = hmf->unkBC;
    if (obj == NULL) {
        return;
    }
    angle = -90.0f;
    x = obj->at.x - obj->pos.x;
    y = obj->at.y - obj->pos.y;
    z = obj->at.z - obj->pos.z;
    len = x * x + y * y + z * z;
    len = HuSqrtf(len);
    x /= len;
    y /= len;
    z /= len;
    ux = y * z - z * (y + 1.0f);
    uy = z * x - x * z;
    uz = x * (y + 1.0f) - y * x;
    obj->up.x = ux * (x * x + (1.0f - x * x) * cosdf(angle))
              + uy * (y * x * (1.0f - cosdf(angle)) - z * sindf(angle))
              + uz * (z * x * (1.0f - cosdf(angle)) + y * sindf(angle));
    obj->up.y = ux * (y * x * (1.0f - cosdf(angle)) + z * sindf(angle))
              + uy * (y * y + (1.0f - y * y) * cosdf(angle))
              + uz * (y * z * (1.0f - cosdf(angle)) - x * sindf(angle));
    obj->up.z = ux * (z * x * (1.0f - cosdf(angle)) - y * sindf(angle))
              + uy * (y * z * (1.0f - cosdf(angle)) + x * sindf(angle))
              + uz * (z * z + (1.0f - z * z) * cosdf(angle));
    Hu3DCamSetPositionOrientation(cam, &obj->pos, &obj->at, &obj->up);
    Hu3DCamUpdateMtx(cam);
}


// Make a camera follow the camera inside a model.
void Hu3DCamAttach(s16 model, s16 cam) {
    gCameraList[cam].modelNo = model;
}

// Stop a camera following a model.
void Hu3DCamDetach(s16 cam) {
    gCameraList[cam].modelNo = -1;
}
