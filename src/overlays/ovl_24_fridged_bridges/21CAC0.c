#include "common.h"
#include "fridged_bridges.h"

extern FridgedCamState fridgedBridges_CameraState[];

#define CLAMP_S16(dst, expr)       \
    {                              \
        s32 _v = (expr);           \
                                   \
        if (_v > 0x7FFF) {         \
            _v = 0x7FFF;           \
        } else if (_v < -0x8000) { \
            _v = -0x8000;          \
        }                          \
        dst = _v;                  \
    }

// Leave the minigame.
void fridgedBridges_Exit(void) {
    omOvlReturnEx(1);
}

// Create the object that keeps a player's camera on them.
void fridgedBridges_CameraFollowCreate(omObjData *obj) {
    FridgedPlayerData *data = obj->data;
    omObjData *center = omAddObj(0x32, 0, 0, -1, fridgedBridges_CameraFollow);
    FridgedCenterWork *work;

    data->cameraObj = center;
    work = HuMemAllocTag(sizeof(FridgedCenterWork), 31000);
    center->data = work;
    work->index = data->player;
    work->target = obj;
    center->work[0] = 0;
}

// Center the camera on the player while following is on.
void fridgedBridges_CameraFollow(omObjData *obj) {
    FridgedCenterWork *work = obj->data;

    if (obj->work[0] != 0) {
        CenterM[work->index].x = work->target->trans.x;
        CenterM[work->index].z = work->target->trans.z;
    }
}

// Load twelve splash models.
void fridgedBridges_SplashPoolCreate(void) {
    s32 i;
    s32 j;

    fridgedBridges_SplashRootObj = omAddObj(0x3C, 0, 0, -1, NULL);
    for (i = 0; i < 1; i++) {
        for (j = 0; j < 12; j++) {
            fridgedBridges_SplashModels[i][j] = ModelRead3(fridgedBridges_SplashModelFiles[i], 0x68D);
            fridgedBridges_SplashUsed[i][j] = 0;
        }
    }
}

// Start a splash from a free model. Returns NULL if all are in use.
omObjData *fridgedBridges_SplashCreate(u16 kind, u16 player, f32 x, f32 y, f32 z) {
    omObjData *obj;
    u16 model;
    s32 i;

    for (i = 0; i < 12; i++) {
        if (fridgedBridges_SplashUsed[kind][i] == 0) {
            break;
        }
    }
    if (i == 12) {
        return NULL;
    }
    model = fridgedBridges_SplashModels[kind][i];
    fridgedBridges_SplashUsed[kind][i] = 1;
    obj = omAddObj(60, 1, 0, -1, fridgedBridges_SplashFuncs[kind]);
    obj->model[0] = model;
    Hu3DModelAttrChange(obj->model[0], 4, 0);
    Hu3DModelCameraSet(obj->model[0], fridgedBridges_CameraMasks[player]);
    Hu3DMotionTimeSet(obj->model[0], 0.0f);
    omSetTra(obj, x, y, z);
    omSetSca(obj, 2.0f, 1.0f, 2.0f);
    obj->work[0] = fridgedBridges_SplashTimes[kind];
    obj->work[1] = i;
    return obj;
}

// Count down, then hide the splash and free its model.
void fridgedBridges_SplashUpdate(omObjData *obj) {
    if (--obj->work[0] == 0) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        fridgedBridges_SplashUsed[0][obj->work[1]] = 0;
        omDelObj(obj);
    }
}

// Place the four cameras from their angles, zooms and centers.
void fridgedBridges_CameraUpdate(omObjData *obj) {
    Vec pos;
    Vec at;
    Vec up;
    f32 rx;
    f32 ry;
    u8 i;

    for (i = 0; i < obj->work[0]; i++) {
        rx = CRotM[i].x;
        ry = CRotM[i].y;
        pos.x = sindf(ry) * cosdf(rx) * CZoomM[i] + CenterM[i].x;
        pos.y = -sindf(rx) * CZoomM[i] + CenterM[i].y;
        pos.z = cosdf(ry) * cosdf(rx) * CZoomM[i] + CenterM[i].z;
        at.x = CenterM[i].x;
        at.y = CenterM[i].y;
        at.z = CenterM[i].z;
        up.x = sindf(ry) * sindf(rx);
        up.y = cosdf(rx);
        up.z = cosdf(ry) * sindf(rx);
        fridgedBridges_CameraState[i].x = pos.x;
        fridgedBridges_CameraState[i].z = pos.z;
        fridgedBridges_CameraState[i].rotY = CRotM[i].y;
        fridgedBridges_CameraState[i].fov = gCameraList[i].fov[0];
        fridgedBridges_CameraState[i].farValue = omOutViewDistM[i];
        fridgedBridges_CameraState[i].nearValue = omOutViewBackM[i];
        Hu3DCamSetPositionOrientation(i, &pos, &at, &up);
        Hu3DCamUpdateMtx(i);
    }
}

// Build a model's matrix for drawing.
void fridgedBridges_ModelMtxSet(HmfModel *model, f32 (*mf)[4]) {
    f32 tmp[4][4];
    HmfMapXformView *xf;

    Hu3DModelAttrCur = model->attr;
    guMtxL2F(mf, &Hu3DCameraCur->mtxs[Hu3DCamBufNo].lookAtMtx);
    if (model->pos.x != 0.0f || model->pos.y != 0.0f || model->pos.z != 0.0f) {
        Hu3DMtxTransApply((Mtx *)mf, model->pos.x, model->pos.y, model->pos.z);
    }
    if (model->rot.x != 0.0f || model->rot.y != 0.0f || model->rot.z != 0.0f) {
        Hu3DMtxRotApply(mf, model->rot.x, model->rot.y, model->rot.z);
    }
    if (model->scale.x != 1.0f || model->scale.y != 1.0f || model->scale.z != 1.0f) {
        Hu3DMtxScaleApply(mf, model->scale.x, model->scale.y, model->scale.z);
    }
    Hu3DMtxCat((f32(*)[4])model->mtx, mf, mf);
    xf = (HmfMapXformView *)model->hmf->unk68;
    guMtxIdentF(tmp);
    if (xf->pos.x == 0.0f || xf->pos.y == 0.0f || xf->pos.z == 0.0f) {
        Hu3DMtxTransApply((Mtx *)tmp, xf->pos.x, xf->pos.y, xf->pos.z);
    }
    if (xf->rot.x == 0.0f || xf->rot.y == 0.0f || xf->rot.z == 0.0f) {
        Hu3DMtxRotApply(tmp, xf->rot.x, xf->rot.y, xf->rot.z);
    }
    if (xf->scale.x != 1.0f || xf->scale.y != 1.0f || xf->scale.z != 1.0f) {
        Hu3DMtxScaleApply(tmp, xf->scale.x, xf->scale.y, xf->scale.z);
    }
    guMtxCatF(tmp, mf, mf);
    guMtxF2L(mf, &MTXBuf[MTXBufNum]);
}

// Draw the model's grid cells that fall inside the camera's view triangle. Nothing in this overlay
// calls it.
void fridgedBridges_GridDraw(FridgedDrawSet *set, HmfModel *model) {
    FridgedVec3s tri[3];
    f32 mf[4][4];
    f32 ident[4][4];
    f32 *cone;
    s16 id;
    FridgedGrid *anim;
    FridgedGfxCmd *gfx;
    s32 i;
    s32 j;
    s32 idx;
    s32 n;
    f32 x0;
    f32 x1;
    f32 z0;
    f32 z1;
    f32 sizeX;
    f32 sizeZ;

    cone = &set->cone.fov;
    model->hmf->unkD0 = (s32)model->light;
    if (model->light != 0) {
        HmfLightLocalExec(model->light);
    }
    id = model->gridNo;
    fridgedBridges_ModelMtxSet(model, mf);
    guMtxIdentF(ident);
    x0 = Hu3DGridTbl[id].numX * Hu3DGridTbl[id].sizeX / 2.0f + set->cone.x + sindf(set->cone.rot) * cone[2];
    z0 = Hu3DGridTbl[id].numZ * Hu3DGridTbl[id].sizeZ / 2.0f + set->cone.z + cosdf(set->cone.rot) * cone[2];
    tri[0].y = tri[1].y = tri[2].y = 0;
    CLAMP_S16(tri[0].x, Hu3DGridTbl[id].numX * Hu3DGridTbl[id].sizeX / 2.0f + set->cone.x + sindf(set->cone.rot) * cone[2]);
    CLAMP_S16(tri[0].z, Hu3DGridTbl[id].numZ * Hu3DGridTbl[id].sizeZ / 2.0f + set->cone.z + cosdf(set->cone.rot) * cone[2]);
    CLAMP_S16(tri[1].x, tri[0].x - sindf(cone[0] / 2.0f + set->cone.rot) * cone[1]);
    CLAMP_S16(tri[1].z, tri[0].z - cosdf(cone[0] / 2.0f + set->cone.rot) * cone[1]);
    CLAMP_S16(tri[2].x, tri[0].x - sindf(set->cone.rot - cone[0] / 2.0f) * cone[1]);
    CLAMP_S16(tri[2].z, tri[0].z - cosdf(set->cone.rot - cone[0] / 2.0f) * cone[1]);
    anim = &Hu3DGridTbl[id];
    sizeX = anim->sizeX;
    sizeZ = anim->sizeZ;
    set->count[0] = set->count[1] = set->count[2] = 0;
    for (i = 0; i < Hu3DGridTbl[id].numZ; i++) {
        z0 = i * sizeZ + model->pos.z;
        z1 = z0 + sizeZ;
        for (j = 0; j < anim->numX; j++) {
            idx = i * anim->numX + j;
            x0 = j * sizeX + model->pos.x;
            x1 = x0 + sizeX;
            n = anim->partLayer0[idx];
            if (n != -1) {
                if (HuPointInTriXZ(x0, z0, tri) == 1) {
                    fridgedBridges_GridPartAdd(0, set, (FridgedDrawModel *)model->hmf, n);
                } else if (HuPointInTriXZ(x1, z0, tri) == 1) {
                    fridgedBridges_GridPartAdd(0, set, (FridgedDrawModel *)model->hmf, n);
                } else if (HuPointInTriXZ(x0, z1, tri) == 1) {
                    fridgedBridges_GridPartAdd(0, set, (FridgedDrawModel *)model->hmf, n);
                } else if (HuPointInTriXZ(x1, z1, tri) == 1) {
                    fridgedBridges_GridPartAdd(0, set, (FridgedDrawModel *)model->hmf, n);
                }
            }
            n = anim->partLayer1[idx];
            if (n != -1) {
                if (HuPointInTriXZ(x0, z0, tri) == 1) {
                    fridgedBridges_GridPartAdd(1, set, (FridgedDrawModel *)model->hmf, n);
                } else if (HuPointInTriXZ(x1, z0, tri) == 1) {
                    fridgedBridges_GridPartAdd(1, set, (FridgedDrawModel *)model->hmf, n);
                } else if (HuPointInTriXZ(x0, z1, tri) == 1) {
                    fridgedBridges_GridPartAdd(1, set, (FridgedDrawModel *)model->hmf, n);
                } else if (HuPointInTriXZ(x1, z1, tri) == 1) {
                    fridgedBridges_GridPartAdd(1, set, (FridgedDrawModel *)model->hmf, n);
                }
            }
            n = anim->partLayer2[idx];
            if (n != -1) {
                if (HuPointInTriXZ(x0, z0, tri) == 1) {
                    fridgedBridges_GridPartAdd(2, set, (FridgedDrawModel *)model->hmf, n);
                } else if (HuPointInTriXZ(x1, z0, tri) == 1) {
                    fridgedBridges_GridPartAdd(2, set, (FridgedDrawModel *)model->hmf, n);
                } else if (HuPointInTriXZ(x0, z1, tri) == 1) {
                    fridgedBridges_GridPartAdd(2, set, (FridgedDrawModel *)model->hmf, n);
                } else if (HuPointInTriXZ(x1, z1, tri) == 1) {
                    fridgedBridges_GridPartAdd(2, set, (FridgedDrawModel *)model->hmf, n);
                }
            }
        }
    }
    for (j = 0; j < 3; j++) {
        if (set->count[j] != 0) {
            gfx = &set->gfx[j][set->count[j]];
            gfx->w0 = 0xDF000000;
            gfx->w1 = NULL;
            Hu3DObjQueue(&set->model[j], 0, &MTXBuf[MTXBufNum], ident);
        }
    }
    MTXBufNum++;
}

// Add one part's display list to the drawing set.
void fridgedBridges_GridPartAdd(u16 index, FridgedDrawSet *set, FridgedDrawModel *src, u16 part) {
    FridgedGfxCmd *gfx;
    u16 i;

    if (set->count[index] == 0) {
        set->model[index] = *src;
        *set->model[index].dlist = set->gfx[index];
        set->model[index].active = 1;
    }
    i = index; // the copy is required to match
    if (set->count[i] == 0) {
        gfx = set->gfx[i];
        gfx->w0 = 0xDE000000;
        gfx->w1 = src->dlist[part];
        set->count[i]++;
    }
}
