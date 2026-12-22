// Hand, Line and Sinker: camera movement and drawing of the fishing line.
#include "m201.h"
#include "game/camera.h"

// Shared code that has no names yet.
extern u8 D_800D1FF0_main;
extern u8 D_800D2008_main;
extern Gfx *gMainGfxPos;
void func_8000B5F0_main(u8 arg0);
s32 func_8000B638_main(void);
void func_80019C00_main(void *);
void func_8001ACDC_main(s16);

// Variables used only by m201_DrawLine.
extern M201LineModel *m201_drawLineModel;
extern Gfx *m201_drawLineGfx;
extern HmfData **m201_drawLineHmf;
extern HmfModel *m201_drawLineHmfModel;

// Sets up a single camera with a 40 degree field of view.
void m201_InitCamera(void) {
    func_8000B5F0_main(1);
    func_8000B638_main();
    gCameraList->fov[0] = 40.0f;
}

// Prepares a camera move between two poses. It starts when work[1] is set to 1.
// frames is the length in frames. If it is negative, m201_SetCameraMoveProgress sets the position instead.
// work[0] = still moving, work[2] = delete the object when done, work[3] = uses a frame count.
void m201_CreateCameraMove(M201CameraPose *from, M201CameraPose *to, s16 frames) {
    M201CameraMove *work;

    Center = from->center;
    CRot = from->rot;
    CZoom = from->zoom;
    m201_cameraObj = omAddObj(40, 0, 0, -1, m201_UpdateCameraMove);
    m201_cameraObj->data = work = HuMemAllocTag(sizeof(M201CameraMove), 31000);
    work->from = from;
    work->to = to;
    work->framesLeft = frames;
    work->frames = frames;
    work->progress = 0.0f;
    Center = from->center;
    CRot = from->rot;
    CZoom = from->zoom;
    m201_cameraObj->work[0] = 1;
    m201_cameraObj->work[1] = 0;
    m201_cameraObj->work[2] = 0;
    if (frames >= 0) {
        m201_cameraObj->work[3] = 1;
    } else {
        m201_cameraObj->work[3] = 0;
    }
}

// Camera move update.
void m201_UpdateCameraMove(omObjData *obj) {
    M201CameraMove *work = obj->data;
    M201CameraPose *from;
    M201CameraPose *to;

    if (m201_cameraObj->work[1] != 0) {
        from = work->from;
        to = work->to;
        if (m201_cameraObj->work[3] == 1) {
            Center.x += (to->center.x - from->center.x) / work->frames;
            Center.y += (to->center.y - from->center.y) / work->frames;
            Center.z += (to->center.z - from->center.z) / work->frames;
            CRot.x += (to->rot.x - from->rot.x) / work->frames;
            CRot.y += (to->rot.y - from->rot.y) / work->frames;
            CRot.z += (to->rot.z - from->rot.z) / work->frames;
            CZoom += (to->zoom - from->zoom) / work->frames;
            // Last frame: set the exact target, so rounding errors do not remain.
            if (--work->framesLeft == 0) {
                Center.x = to->center.x;
                Center.y = to->center.y;
                Center.z = to->center.z;
                CRot.x = to->rot.x;
                CRot.y = to->rot.y;
                CRot.z = to->rot.z;
                CZoom = to->zoom;
                obj->work[0] = 0;
                if (obj->work[2] == 1) {
                    omDelObj(obj);
                    m201_cameraObj = NULL;
                } else {
                    obj->func = NULL;
                }
            }
        } else {
            Center.x = (to->center.x - from->center.x) * work->progress + from->center.x;
            Center.y = (to->center.y - from->center.y) * work->progress + from->center.y;
            Center.z = (to->center.z - from->center.z) * work->progress + from->center.z;
            CRot.x = (to->rot.x - from->rot.x) * work->progress + from->rot.x;
            CRot.y = (to->rot.y - from->rot.y) * work->progress + from->rot.y;
            CRot.z = (to->rot.z - from->rot.z) * work->progress + from->rot.z;
            CZoom = (to->zoom - from->zoom) * work->progress + from->zoom;
            if (obj->work[0] == 0) {
                if (obj->work[2] == 1) {
                    m201_cameraObj = NULL;
                    omDelObj(obj);
                } else {
                    obj->func = NULL;
                }
            }
        }
    }
}

// Sets the position of a camera move that has no frame count.
void m201_SetCameraMoveProgress(f32 progress) {
    M201CameraMove *work = m201_cameraObj->data;

    work->progress = progress;
}

// Leaves the minigame.
void m201_ExitOverlay(void) {
    omOvlReturnEx(1);
}

// Allocates the line buffers. The arguments are the line color (red, green, blue).
M201LineModel *m201_CreateLineModel(s32 r, s32 g, s32 b) {
    M201LineModel *line;
    s16 i;

    line = HuMemAlloc(sizeof(M201LineModel));
    line->model = func_8001A894_main(0x1080, NULL, 4);
    for (i = 0; i < D_800D1FF0_main; i++) {
        line->vtxBuf[i] = HuMemAlloc(0x200);
        line->gfxBuf[i] = HuMemAlloc(0x400);
    }
    line->r = r;
    line->g = g;
    line->b = b;
    return line;
}

// Builds the display list that draws the line through the given points.
void m201_DrawLine(M201LineModel *line, Vec *point, u16 count) {
    Vtx *vtx;
    Gfx *gfx;
    s16 i;

    if (line != NULL) {
        vtx = line->vtxBuf[D_800D2008_main];
        gfx = line->gfxBuf[D_800D2008_main];
        if (count < 2) {
            osSyncPrintf("Line Count err %d\n", count);
        }
        m201_drawLineModel = line;
        m201_drawLineHmfModel = &HmfModelData[line->model];
        m201_drawLineHmf = &HmfModelData[line->model].hmf;
        m201_drawLineGfx = gfx;
        HmfModelData[line->model].hmf->unk3C->unk00[0] = gfx;
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
        gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFE793C);
        gDPSetRenderMode(gfx++, 0x552078, 0);
        gSPVertex(gfx++, osVirtualToPhysical(vtx), count + 1, 0);
        vtx->v.ob[0] = point->x;
        vtx->v.ob[1] = point->y;
        vtx->v.ob[2] = point->z;
        vtx->v.cn[0] = line->r;
        vtx->v.cn[1] = line->g;
        vtx->v.cn[2] = line->b;
        vtx->v.tc[0] = vtx->v.tc[1] = 0;
        vtx->v.cn[3] = 255;
        vtx++;
        point++;
        for (i = 1; i < count; i++) {
            gSPLine3D(gfx++, i - 1, i, 0);
            vtx->v.ob[0] = point->x;
            vtx->v.ob[1] = point->y;
            vtx->v.ob[2] = point->z;
            vtx->v.cn[0] = line->r;
            vtx->v.cn[1] = line->g;
            vtx->v.cn[2] = line->b;
            vtx->v.tc[0] = vtx->v.tc[1] = 0;
            vtx->v.cn[3] = 255;
            vtx++;
            point++;
        }
        gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
        gSPEndDisplayList(gfx++);
    }
}

// Frees everything m201_CreateLineModel allocated.
void m201_KillLineModel(M201LineModel *line) {
    s16 i;

    func_8001ACDC_main(line->model);
    for (i = 0; i < D_800D1FF0_main; i++) {
        func_80019C00_main(line->vtxBuf[i]);
        func_80019C00_main(line->gfxBuf[i]);
    }
    func_80019C00_main(line);
}
