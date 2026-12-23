// Grid maps: a large model cut into cells so that only the cells near the view are drawn and only
// the faces near an object are tested. (The type is called Hu3DAnim, but what is read here is a
// grid.)
// Grid fields: partLayer0, partLayer1 and partLayer2 are three layers of part numbers per cell (-1 = none), and
// cellFaces is the face list of each cell (offset, count).
// A face entry is one u16, whose top two bits are the corner count minus 2, followed by vertex
// numbers.
// The grid is centered on the model origin in x and z.

#include "common.h"

extern s16 Hu3DAnimGridMax;
extern s16 Hu3DGridNum;

void *HuMemAllocTag(s32 size, s16 tag);
typedef struct Hu3DAnim {
    /* 0x00 */ s32 cols;
    /* 0x04 */ s32 rows;
    /* 0x08 */ f32 cellW;
    /* 0x0C */ f32 cellD;
    /* 0x10 */ void *faceData;
    /* 0x14 */ s16 *partLayer0;
    /* 0x18 */ s16 *partLayer1;
    /* 0x1C */ s16 *partLayer2;
    /* 0x20 */ void *cellFaces;
} Hu3DAnim; // size: 0x24

extern Hu3DAnim *Hu3DGridTbl;
extern s16 *Hu3DAnimFreeTbl;
extern s16 Hu3DGridHead;
void HuVecFaceNormal(s16 *a, s16 *b, s16 *c, Vec *out);

// Allocate the animation table for count entries and its free list. Called by overlays when they
// set up their scene.
void Hu3DAnimInit(s16 count) {
    s32 i;

    Hu3DGridNum = 0;
    Hu3DGridTbl = HuMemAllocTag(count * 36, 0x55F0);
    Hu3DAnimGridMax = count;
    Hu3DAnimFreeTbl = HuMemAllocTag(count * 2, 0x55F0);
    for (i = 0; i < count; i++) {
        Hu3DAnimFreeTbl[i] = i + 1;
    }
    Hu3DGridHead = 0;
}

// True if the grid has as many columns as rows.
s32 Hu3DGridIsSquare(s16 grid) {
    return Hu3DGridTbl[grid].cols == Hu3DGridTbl[grid].rows;
}

typedef struct HmfGridCell {
    /* 0x00 */ s32 offset;
    /* 0x04 */ s16 count;
} HmfGridCell; // size: 0x8

// Load the grid data stored with a model. Returns the grid number, or -1 if all slots are in use.
s16 Hu3DGridCreate(s16 model) {
    s16 id;
    u8 *p;
    u32 size;
    Hu3DAnim *grid;
    HmfGridCell *cell;
    s16 *dst;
    u16 i;
    u16 j;
    u32 k;
    union {
        s32 i;
        f32 f;
    } u;

    if (Hu3DGridNum == Hu3DAnimGridMax) {
        return -1;
    }
    id = Hu3DGridHead;
    Hu3DGridHead = Hu3DAnimFreeTbl[id];
    p = (u8 *)HmfModelData[model].hmf->unk38;
    size = ((p[4] << 24) | (p[5] << 16) | (p[6] << 8) | p[7]) - 0x10;
    grid = &Hu3DGridTbl[id];
    grid->cols = (p[8] << 8) | p[9];
    grid->rows = (p[10] << 8) | p[11];
    u.i = (p[16] << 24) | (p[17] << 16) | (p[18] << 8) | p[19];
    grid->cellW = u.f;
    u.i = (p[20] << 24) | (p[21] << 16) | (p[22] << 8) | p[23];
    grid->cellD = u.f;
    cell = grid->cellFaces = HuMemAllocTag(grid->cols * 8 * grid->rows, 0x55F0);
    p += 0x18;
    grid->partLayer0 = HuMemAllocTag(grid->cols * 2 * grid->rows, 0x55F0);
    grid->partLayer1 = HuMemAllocTag(grid->cols * 2 * grid->rows, 0x55F0);
    grid->partLayer2 = HuMemAllocTag(grid->cols * 2 * grid->rows, 0x55F0);
    for (i = 0; i < grid->rows; i++) {
        for (j = 0; j < grid->cols; j++) {
            grid->partLayer0[i * grid->cols + j] = (p[0] << 8) | p[1];
            grid->partLayer1[i * grid->cols + j] = (p[2] << 8) | p[3];
            grid->partLayer2[i * grid->cols + j] = (p[4] << 8) | p[5];
            cell->offset = (p[6] << 24) | (p[7] << 16) | (p[8] << 8) | p[9];
            cell->count = (p[10] << 8) | p[11];
            p += 12;
            cell++;
            size -= 12;
        }
    }
    grid->faceData = HuMemAllocTag(size, 0x55F0);
    dst = grid->faceData;
    for (k = 0; k < size; k += 2) {
        *dst++ = (p[0] << 8) | p[1];
        p += 2;
    }
    Hu3DGridNum++;
    return id;
}

// Bring an angle that is at most one turn out back into [0, 360).
f32 HuAngleWrap(f32 angle) {
    if (angle >= 360.0f) {
        angle -= 360.0f;
    } else if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Normalize a vector in place. Returns 0 and leaves it alone if its length is 0.
s32 HuVecNormalizeCheck(Vec *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 len = HuSqrtf(x * x + y * y + z * z);

    if (len == 0.0f) {
        return 0;
    }
    v->x /= len;
    v->y /= len;
    v->z /= len;
    return 1;
}

// Unit normal of the face through three points.
void HuVecFaceNormal(s16 *a, s16 *b, s16 *c, Vec *out) {
    f32 d1x = (f32)b[0] - (f32)a[0];
    f32 d1y = (f32)b[1] - (f32)a[1];
    f32 d1z = (f32)b[2] - (f32)a[2];
    f32 d2x = (f32)c[0] - (f32)a[0];
    f32 d2y = (f32)c[1] - (f32)a[1];
    f32 d2z = (f32)c[2] - (f32)a[2];

    out->x = d1y * d2z - d1z * d2y;
    out->y = d1z * d2x - d1x * d2z;
    out->z = d1x * d2y - d1y * d2x;
    HuVecNormalizeCheck(out);
}

typedef struct HmfMapVtx {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} HmfMapVtx;

// Which side of the edge a-b the point (x, z) is on, seen from above (sign of the 2D cross
// product).
f32 HuTriSideXZ(f32 x, f32 z, HmfMapVtx *a, HmfMapVtx *b) {
    f32 dx1 = a->x - x;
    f32 dz1 = a->z - z;
    f32 dx2 = b->x - x;
    f32 dz2 = b->z - z;

    return -(dz1 * dx2 - dx1 * dz2);
}

// Height of a face's plane at (x, z). y is only the starting value; the result does not depend on
// it.
f32 HuFaceHeightGet(f32 x, f32 y, f32 z, s16 verts[][3], s16 *face) {
    Vec n;
    Vec p;
    f32 nx;
    f32 ny;
    f32 nz;
    s16 *v = verts[face[1]];

    p.x = v[0];
    p.y = v[1];
    p.z = v[2];
    HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], &n);
    nx = n.x;
    ny = n.y;
    nz = n.z;
    return y + (nx * (p.x - x) + ny * (p.y - y) + nz * (p.z - z)) / ny;
}

// True if (x, z) lies inside the face seen from above. False for vertical faces.
s32 HuFaceContainsXZ(f32 x, f32 z, s16 *face, HmfMapVtx *verts) {
    Vec n;
    s32 count;
    s32 i;
    s32 j;

    HuVecFaceNormal((s16 *)&verts[face[1]], (s16 *)&verts[face[2]], (s16 *)&verts[face[3]], &n);
    if (n.y == 0.0f) {
        return 0;
    }
    count = ((u16)face[0] >> 14) + 2;
    face++;
    if (HuTriSideXZ(x, z, &verts[face[0]], &verts[face[1]]) > 0.0f) {
        for (i = 1; i < count; i++) {
            j = (i + 1) % count;
            if (HuTriSideXZ(x, z, &verts[face[i]], &verts[face[j]]) < 0.0f) {
                return 0;
            }
        }
    } else {
        for (i = 1; i < count; i++) {
            j = (i + 1) % count;
            if (HuTriSideXZ(x, z, &verts[face[i]], &verts[face[j]]) > 0.0f) {
                return 0;
            }
        }
    }
    return 1;
}

typedef struct HmfMapXformView {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec rot;
    /* 0x20 */ Vec scale;
} HmfMapXformView;

extern s32 Hu3DModelAttrCur;
extern HuCamera *Hu3DCameraCur;
extern s16 Hu3DCamBufNo;
extern Mtx *MTXBuf;
extern s16 MTXBufNum;
void Hu3DMtxRotApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxScaleApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxCat(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void Hu3DObjQueue(HmfData *, s16, Mtx *, Mtx *);

// Build the map's matrix from the camera, the model's position, rotation and scale, and its root
// transform, and write it to the next matrix buffer slot.
void Hu3DGridMtxMake(HmfModel *model, f32 (*mf)[4]) {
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

typedef struct HmfGridRect {
    /* 0x00 */ f32 rot;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ s32 range[2];
} HmfGridRect;

void HmfLightLocalExec(HmfModel *);

// Draw the cells within range[0] columns and range[1] rows of a point offset from (x, z) by the
// angle.
void Hu3DGridDrawRange(HmfGridRect *cam, HmfModel *model) {
    f32 mf[4][4];
    f32 ident[4][4];
    s32 *range;
    s16 id;
    s32 x;
    s32 z;
    s32 x0;
    s32 x1;
    s32 z0;
    s32 z1;
    s32 idx;
    s32 n;

    range = cam->range;
    model->hmf->unkD0 = (s32)model->light;
    if (model->light != NULL) {
        HmfLightLocalExec(model->light);
    }
    id = model->gridNo;
    Hu3DGridMtxMake(model, mf);
    guMtxIdentF(ident);
    x = (Hu3DGridTbl[id].cols * Hu3DGridTbl[id].cellW / 2.0f + cam->x + model->pos.x - sindf(cam->rot) * 2.0f * Hu3DGridTbl[id].cellW) / Hu3DGridTbl[id].cellW;
    x = abs(x);
    z = (Hu3DGridTbl[id].rows * Hu3DGridTbl[id].cellD / 2.0f + cam->z + model->pos.z - cosdf(cam->rot) * 2.0f * Hu3DGridTbl[id].cellD) / Hu3DGridTbl[id].cellD;
    z = abs(z);
    x0 = x - range[0];
    x1 = x + range[0] + 1;
    z0 = z - range[1];
    z1 = z + range[1] + 1;
    if (x0 < 0) {
        x0 = 0;
    }
    if (z0 < 0) {
        z0 = 0;
    }
    if (Hu3DGridTbl[id].cols < x1) {
        x1 = Hu3DGridTbl[id].cols;
    }
    if (Hu3DGridTbl[id].rows < z1) {
        z1 = Hu3DGridTbl[id].rows;
    }
    for (z = z0; z < z1; z++) {
        for (x = x0; x < x1; x++) {
            idx = z * Hu3DGridTbl[id].cols + x;
            n = Hu3DGridTbl[id].partLayer0[idx];
            if (n != -1) {
                Hu3DObjQueue(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
            }
            n = Hu3DGridTbl[id].partLayer1[idx];
            if (n != -1) {
                Hu3DObjQueue(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
            }
            n = Hu3DGridTbl[id].partLayer2[idx];
            if (n != -1) {
                Hu3DObjQueue(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
            }
        }
    }
    MTXBufNum++;
}

typedef struct HmfGridCone {
    /* 0x00 */ f32 rot;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 fov;
    /* 0x10 */ f32 len;
    /* 0x14 */ f32 dist;
} HmfGridCone; // size: 0x18

s32 HuPointInTriXZ(f32 x, f32 z, HmfMapVtx *tri);

#define CLAMP_S16(dst, expr)          \
    {                                 \
        s32 _v = (expr);              \
                                      \
        if (_v > 0x7FFF) {            \
            _v = 0x7FFF;              \
        } else if (_v < -0x8000) {    \
            _v = -0x8000;             \
        }                             \
        dst = _v;                     \
    }

// Draw the cells that have a corner inside the triangle of the view: its tip is offset from (x, z)
// by dist along angle rot, and it spreads fov degrees over length len.
void Hu3DGridDrawView(HmfGridCone *view, HmfModel *model) {
    HmfMapVtx tri[3];
    f32 mf[4][4];
    f32 ident[4][4];
    f32 *cone;
    s16 id;
    s32 i;
    s32 j;
    s32 idx;
    s32 n;
    f32 x0;
    f32 x1;
    f32 z0;
    f32 z1;

    cone = &view->fov;
    model->hmf->unkD0 = (s32)model->light;
    if (model->light != NULL) {
        HmfLightLocalExec(model->light);
    }
    id = model->gridNo;
    Hu3DGridMtxMake(model, mf);
    guMtxIdentF(ident);
    x0 = Hu3DGridTbl[id].cols * Hu3DGridTbl[id].cellW / 2.0f + view->x + sindf(view->rot) * cone[2];
    z0 = Hu3DGridTbl[id].rows * Hu3DGridTbl[id].cellD / 2.0f + view->z + cosdf(view->rot) * cone[2];
    tri[0].y = tri[1].y = tri[2].y = 0;
    CLAMP_S16(tri[0].x, Hu3DGridTbl[id].cols * Hu3DGridTbl[id].cellW / 2.0f + view->x + sindf(view->rot) * cone[2]);
    CLAMP_S16(tri[0].z, Hu3DGridTbl[id].rows * Hu3DGridTbl[id].cellD / 2.0f + view->z + cosdf(view->rot) * cone[2]);
    CLAMP_S16(tri[1].x, tri[0].x - sindf(cone[0] / 2.0f + view->rot) * cone[1]);
    CLAMP_S16(tri[1].z, tri[0].z - cosdf(cone[0] / 2.0f + view->rot) * cone[1]);
    CLAMP_S16(tri[2].x, tri[0].x - sindf(view->rot - cone[0] / 2.0f) * cone[1]);
    CLAMP_S16(tri[2].z, tri[0].z - cosdf(view->rot - cone[0] / 2.0f) * cone[1]);
    for (i = 0; i < Hu3DGridTbl[id].rows; i++) {
        z0 = i * Hu3DGridTbl[id].cellD + model->pos.z;
        z1 = z0 + Hu3DGridTbl[id].cellD;
        for (j = 0; j < Hu3DGridTbl[id].cols; j++) {
            idx = i * Hu3DGridTbl[id].cols + j;
            x0 = j * Hu3DGridTbl[id].cellW + model->pos.x;
            x1 = x0 + Hu3DGridTbl[id].cellW;
            n = Hu3DGridTbl[id].partLayer0[idx];
            if (n != -1) {
                if (HuPointInTriXZ(x0, z0, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)ident);
                } else if (HuPointInTriXZ(x1, z0, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)ident);
                } else if (HuPointInTriXZ(x0, z1, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)ident);
                } else if (HuPointInTriXZ(x1, z1, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)ident);
                }
            }
            n = Hu3DGridTbl[id].partLayer1[idx];
            if (n != -1) {
                if (HuPointInTriXZ(x0, z0, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                } else if (HuPointInTriXZ(x1, z0, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                } else if (HuPointInTriXZ(x0, z1, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                } else if (HuPointInTriXZ(x1, z1, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                }
            }
            n = Hu3DGridTbl[id].partLayer2[idx];
            if (n != -1) {
                if (HuPointInTriXZ(x0, z0, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                } else if (HuPointInTriXZ(x1, z0, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                } else if (HuPointInTriXZ(x0, z1, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                } else if (HuPointInTriXZ(x1, z1, tri) == 1) {
                    Hu3DObjQueue(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                }
            }
        }
    }
    MTXBufNum++;
}

#undef CLAMP_S16

// True if (x, z) is inside or on the triangle, seen from above.
s32 HuPointInTriXZ(f32 x, f32 z, HmfMapVtx *tri) {
    s32 i;
    s32 j;
    f32 r;

    if (HuTriSideXZ(x, z, &tri[0], &tri[1]) > 0.0f) {
        for (i = 1; i < 3; i++) {
            j = (i + 1) % 3;
            r = HuTriSideXZ(x, z, &tri[i], &tri[j]);
            if (r == 0.0f) {
                return 1;
            }
            if (r < 0.0f) {
                return 0;
            }
        }
        return 1;
    } else {
        for (i = 1; i < 3; i++) {
            j = (i + 1) % 3;
            r = HuTriSideXZ(x, z, &tri[i], &tri[j]);
            if (r == 0.0f) {
                return 1;
            }
            if (r > 0.0f) {
                return 0;
            }
        }
        return 1;
    }
}

typedef struct HmfGridCircle {
    /* 0x00 */ f32 unk00;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 r;
} HmfGridCircle;

// Draw the cells whose center is within radius r of (x, z).
void Hu3DGridDrawCircle(HmfGridCircle *area, HmfModel *model) {
    f32 mf[4][4];
    f32 ident[4][4];
    f32 *r;
    s16 id;
    s32 x;
    s32 z;
    s32 x0;
    s32 x1;
    s32 z0;
    s32 z1;
    s32 idx;
    s32 n;
    f32 dz;
    f32 dx;

    r = &area->r;
    model->hmf->unkD0 = (s32)model->light;
    if (model->light != NULL) {
        HmfLightLocalExec(model->light);
    }
    id = model->gridNo;
    Hu3DGridMtxMake(model, mf);
    guMtxIdentF(ident);
    x0 = (area->x - *r + Hu3DGridTbl[id].cols * Hu3DGridTbl[id].cellW / 2.0f) / Hu3DGridTbl[id].cellW;
    x1 = (area->x + *r + Hu3DGridTbl[id].cols * Hu3DGridTbl[id].cellW / 2.0f) / Hu3DGridTbl[id].cellW;
    z0 = (area->z - *r + Hu3DGridTbl[id].rows * Hu3DGridTbl[id].cellD / 2.0f) / Hu3DGridTbl[id].cellD;
    z1 = (area->z + *r + Hu3DGridTbl[id].rows * Hu3DGridTbl[id].cellD / 2.0f) / Hu3DGridTbl[id].cellD;
    if (x0 < 0) {
        x0 = 0;
    }
    if (z0 < 0) {
        z0 = 0;
    }
    if (Hu3DGridTbl[id].cols < x1) {
        x1 = Hu3DGridTbl[id].cols;
    }
    if (Hu3DGridTbl[id].rows < z1) {
        z1 = Hu3DGridTbl[id].rows;
    }
    for (z = z0; z < z1; z++) {
        dz = z * Hu3DGridTbl[id].cellD + model->pos.z + Hu3DGridTbl[id].cellD / 2.0f - (Hu3DGridTbl[id].rows * Hu3DGridTbl[id].cellD / 2.0f + area->z);
        for (x = x0; x < x1; x++) {
            dx = x * Hu3DGridTbl[id].cellW + model->pos.x + Hu3DGridTbl[id].cellW / 2.0f - (Hu3DGridTbl[id].cols * Hu3DGridTbl[id].cellW / 2.0f + area->x);
            if (HuSqrtf(dx * dx + dz * dz) < *r) {
                idx = z * Hu3DGridTbl[id].cols + x;
                n = Hu3DGridTbl[id].partLayer0[idx];
                if (n != -1) {
                    Hu3DObjQueue(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                }
                n = Hu3DGridTbl[id].partLayer1[idx];
                if (n != -1) {
                    Hu3DObjQueue(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                }
                n = Hu3DGridTbl[id].partLayer2[idx];
                if (n != -1) {
                    Hu3DObjQueue(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                }
            }
        }
    }
    MTXBufNum++;
}

// Free all grid data.
void Hu3DGridKillAll(void) {
    HuMemFreeAllWithTag(0x55F0);
    Hu3DAnimGridMax = 0;
    Hu3DGridNum = 0;
}

// Free one grid and return its slot to the free list.
void Hu3DGridKill(s16 grid) {
    Hu3DAnim *data;

    if (Hu3DGridNum != 0) {
        data = &Hu3DGridTbl[grid];
        HuMemFree(data->cellFaces);
        HuMemFree(data->partLayer0);
        HuMemFree(data->partLayer1);
        HuMemFree(data->partLayer2);
        HuMemFree(data->faceData);
        Hu3DGridNum--;
        Hu3DAnimFreeTbl[grid] = Hu3DGridHead;
        Hu3DGridHead = grid;
    }
}

typedef struct HmfHitList {
    /* 0x00 */ void **faces;
    /* 0x04 */ u16 faceNum;
    /* 0x06 */ u16 faceNo;
} HmfHitList;

// Allocate room for max faces in a hit list.
void Hu3DGridHitListInit(HmfHitList *list, u16 max) {
    list->faces = HuMemAllocTag(max * 4, 0x55F0);
}

typedef struct HmfHitCircle {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 radius;
} HmfHitCircle;

typedef struct Hu3DAnimCell {
    /* 0x00 */ s32 offset;
    /* 0x04 */ s16 count;
} Hu3DAnimCell;

typedef s32 (*Hu3DAnimHitFunc)();

// Put into the list every face of the 3x3 cells around the position for which func returns true.
void Hu3DGridHitCheck(s16 model, HmfHitList *list, Hu3DAnimHitFunc func, HmfHitCircle *target) {
    s32 x0;
    s32 x1;
    s32 z0;
    s32 z1;
    s32 x;
    s32 z;
    s32 i;
    HmfData *hmf;
    Hu3DAnim *grid;
    Hu3DAnimCell *cell;
    u16 *p;
    void **out;

    list->faceNo = 0;
    list->faceNum = 0;
    hmf = HmfModelData[model].hmf;
    grid = &Hu3DGridTbl[HmfModelData[model].gridNo];
    x = (grid->cols * grid->cellW / 2.0f + target->pos.x) / grid->cellW;
    z = (grid->rows * grid->cellD / 2.0f + target->pos.z) / grid->cellD;
    x0 = x - 1;
    x1 = x + 2;
    z0 = z - 1;
    z1 = z + 2;
    x0 = (x0 < 0) ? 0 : x0;
    z0 = (z0 < 0) ? 0 : z0;
    if (grid->cols < x1) {
        x1 = grid->cols;
    }
    if (grid->rows < z1) {
        z1 = grid->rows;
    }
    out = list->faces;
    for (z = z0; z < z1; z++) {
        for (x = x0; x < x1; x++) {
            cell = &((Hu3DAnimCell *)grid->cellFaces)[z * grid->cols + x];
            if (cell->count == 0) {
                continue;
            }
            p = (u16 *)grid->faceData + cell->offset;
            for (i = 0; i < cell->count; i++) {
                if (func((*p >> 14) + 2, (s16 *)(p + 1), hmf->unk50, target)) {
                    *out++ = p;
                    list->faceNum++;
                }
                p += (*p >> 14) + 3;
            }
        }
    }
}

typedef struct HmfMapTriVtx {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} HmfMapTriVtx;

f32 HuTriBoundCircle(HmfMapTriVtx *v, s16 a, s16 b, s16 c, f32 *outX, f32 *outZ);

// Face test for Hu3DGridHitCheck: true if the face's bounding circle overlaps the target circle.
// A quad is tested as two triangles.
s32 Hu3DGridHitCircle(u16 cornerNum, s16 *indices, void *verts, HmfHitCircle *target) {
    f32 x;
    f32 z;
    f32 r;

    if (cornerNum == 4) {
        r = HuTriBoundCircle(verts, indices[0], indices[2], indices[3], &x, &z) + target->radius;
        x -= target->pos.x;
        z -= target->pos.z;
        if (x * x + z * z < r * r) {
            return 1;
        }
    }
    r = HuTriBoundCircle(verts, indices[0], indices[1], indices[2], &x, &z) + target->radius;
    x -= target->pos.x;
    z -= target->pos.z;
    return x * x + z * z < r * r;
}

// Center of a triangle (x, z) and the distance to its farthest corner.
f32 HuTriBoundCircle(HmfMapTriVtx *v, s16 a, s16 b, s16 c, f32 *outX, f32 *outZ) {
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;

    *outX = (v[a].x + v[b].x + v[c].x) / 3;
    *outZ = (v[a].z + v[b].z + v[c].z) / 3;
    dx = v[a].x - *outX;
    dz = v[a].z - *outZ;
    dx2 = v[b].x - *outX;
    dz2 = v[b].z - *outZ;
    if (dx * dx + dz * dz < dx2 * dx2 + dz2 * dz2) {
        dx = dx2;
        dz = dz2;
    }
    dx2 = v[c].x - *outX;
    dz2 = v[c].z - *outZ;
    if (dx * dx + dz * dz < dx2 * dx2 + dz2 * dz2) {
        dx = dx2;
        dz = dz2;
    }
    return HuSqrtf(dx * dx + dz * dz);
}

// Return the next face of a hit list, or NULL at the end.
void *Hu3DGridHitListNext(HmfHitList *list) {
    if (list->faceNo == list->faceNum) {
        return NULL;
    }
    return list->faces[list->faceNo++];
}

// Move the read position of a hit list. mode: 0 from the start, 1 from here, 2 from the end.
void Hu3DGridHitListSeek(HmfHitList *list, s32 offset, u16 mode) {
    s32 pos;

    switch (mode) {
        case 0:
            if (offset >= 0 && offset + list->faceNo < list->faceNum) {
                list->faceNo = offset;
            }
            break;
        case 1:
            pos = offset + list->faceNo;
            if (pos >= 0 && pos < list->faceNum) {
                list->faceNo += offset;
            }
            break;
        case 2:
            if (offset <= 0 && offset + list->faceNo >= 0) {
                s32 last = offset + 0xFFFF;

                list->faceNo = list->faceNum + last;
            }
            break;
    }
}

// Free a hit list's array.
void Hu3DGridHitListKill(void **list) {
    HuMemFree(*list);
}
