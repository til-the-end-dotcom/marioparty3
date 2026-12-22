#include "common.h"

// Grid maps: a large model cut into cells so that only the cells near the view are drawn and only the
// faces near an object are tested. (The type is called Hu3DAnim, but what is read here is a grid.)
// Grid fields: unk00 columns, unk04 rows, unk08 and unk0C cell width and depth, unk14/unk18/unk1C three
// layers of part numbers per cell (-1 = none), unk20 per-cell face list (offset, count), unk10 face data.
// A face entry is one u16, whose top two bits are the corner count minus 2, followed by vertex numbers.
// The grid is centred on the model origin in x and z.

extern s16 D_800B19E0_main;
extern s16 D_800B19E2_main;

void *HuMemAllocTag(s32 size, s16 tag);
typedef struct Hu3DAnim {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ void *unk10;
    /* 0x14 */ s16 *unk14;
    /* 0x18 */ s16 *unk18;
    /* 0x1C */ s16 *unk1C;
    /* 0x20 */ void *unk20;
} Hu3DAnim; // size: 0x24

extern Hu3DAnim *D_800D1104_main;
extern s16 *D_800B19E8_main;
extern s16 D_800B19E4_main;
void func_8002038C_main(s16 *a, s16 *b, s16 *c, Vec *out);

void Hu3DAnimInit(s16 count) {
    s32 i;

    D_800B19E2_main = 0;
    D_800D1104_main = HuMemAllocTag(count * 36, 0x55F0);
    D_800B19E0_main = count;
    D_800B19E8_main = HuMemAllocTag(count * 2, 0x55F0);
    for (i = 0; i < count; i++) {
        D_800B19E8_main[i] = i + 1;
    }
    D_800B19E4_main = 0;
}

// True if the grid has as many columns as rows.
s32 func_8001FED0_main(s16 grid) {
    return D_800D1104_main[grid].unk00 == D_800D1104_main[grid].unk04;
}

typedef struct UnkAnimKey {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s16 unk04;
} UnkAnimKey; // size: 0x8

// Load the grid data stored with a model. Returns the grid number, or -1 if all slots are in use.
s16 func_8001FF04_main(s16 model) {
    s16 id;
    u8 *p;
    u32 size;
    Hu3DAnim *grid;
    UnkAnimKey *cell;
    s16 *dst;
    u16 i;
    u16 j;
    u32 k;
    union {
        s32 i;
        f32 f;
    } u;

    if (D_800B19E2_main == D_800B19E0_main) {
        return -1;
    }
    id = D_800B19E4_main;
    D_800B19E4_main = D_800B19E8_main[id];
    p = (u8 *)HmfModelData[model].hmf->unk38;
    size = ((p[4] << 24) | (p[5] << 16) | (p[6] << 8) | p[7]) - 0x10;
    grid = &D_800D1104_main[id];
    grid->unk00 = (p[8] << 8) | p[9];
    grid->unk04 = (p[10] << 8) | p[11];
    u.i = (p[16] << 24) | (p[17] << 16) | (p[18] << 8) | p[19];
    grid->unk08 = u.f;
    u.i = (p[20] << 24) | (p[21] << 16) | (p[22] << 8) | p[23];
    grid->unk0C = u.f;
    cell = grid->unk20 = HuMemAllocTag(grid->unk00 * 8 * grid->unk04, 0x55F0);
    p += 0x18;
    grid->unk14 = HuMemAllocTag(grid->unk00 * 2 * grid->unk04, 0x55F0);
    grid->unk18 = HuMemAllocTag(grid->unk00 * 2 * grid->unk04, 0x55F0);
    grid->unk1C = HuMemAllocTag(grid->unk00 * 2 * grid->unk04, 0x55F0);
    for (i = 0; i < grid->unk04; i++) {
        for (j = 0; j < grid->unk00; j++) {
            grid->unk14[i * grid->unk00 + j] = (p[0] << 8) | p[1];
            grid->unk18[i * grid->unk00 + j] = (p[2] << 8) | p[3];
            grid->unk1C[i * grid->unk00 + j] = (p[4] << 8) | p[5];
            cell->unk00 = (p[6] << 24) | (p[7] << 16) | (p[8] << 8) | p[9];
            cell->unk04 = (p[10] << 8) | p[11];
            p += 12;
            cell++;
            size -= 12;
        }
    }
    grid->unk10 = HuMemAllocTag(size, 0x55F0);
    dst = grid->unk10;
    for (k = 0; k < size; k += 2) {
        *dst++ = (p[0] << 8) | p[1];
        p += 2;
    }
    D_800B19E2_main++;
    return id;
}

// Bring an angle that is at most one turn out back into [0, 360).
f32 func_800202A8_main(f32 angle) {
    if (angle >= 360.0f) {
        angle -= 360.0f;
    } else if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Normalise a vector in place. Returns 0 and leaves it alone if its length is 0.
s32 func_800202FC_main(Vec *v) {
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
void func_8002038C_main(s16 *a, s16 *b, s16 *c, Vec *out) {
    f32 d1x = (f32)b[0] - (f32)a[0];
    f32 d1y = (f32)b[1] - (f32)a[1];
    f32 d1z = (f32)b[2] - (f32)a[2];
    f32 d2x = (f32)c[0] - (f32)a[0];
    f32 d2y = (f32)c[1] - (f32)a[1];
    f32 d2z = (f32)c[2] - (f32)a[2];

    out->x = d1y * d2z - d1z * d2y;
    out->y = d1z * d2x - d1x * d2z;
    out->z = d1x * d2y - d1y * d2x;
    func_800202FC_main(out);
}

typedef struct UnkVec3s_8002048C {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} UnkVec3s_8002048C;

// Which side of the edge a-b the point (x, z) is on, seen from above (sign of the 2D cross product).
f32 func_8002048C_main(f32 x, f32 z, UnkVec3s_8002048C *a, UnkVec3s_8002048C *b) {
    f32 dx1 = a->x - x;
    f32 dz1 = a->z - z;
    f32 dx2 = b->x - x;
    f32 dz2 = b->z - z;

    return -(dz1 * dx2 - dx1 * dz2);
}

// Height of a face's plane at (x, z). y is only the starting value; the result does not depend on it.
f32 func_800204F4_main(f32 x, f32 y, f32 z, s16 verts[][3], s16 *face) {
    Vec n;
    Vec p;
    f32 nx;
    f32 ny;
    f32 nz;
    s16 *v = verts[face[1]];

    p.x = v[0];
    p.y = v[1];
    p.z = v[2];
    func_8002038C_main(verts[face[1]], verts[face[2]], verts[face[3]], &n);
    nx = n.x;
    ny = n.y;
    nz = n.z;
    return y + (nx * (p.x - x) + ny * (p.y - y) + nz * (p.z - z)) / ny;
}

// True if (x, z) lies inside the face seen from above. False for vertical faces.
s32 func_80020604_main(f32 x, f32 z, s16 *face, UnkVec3s_8002048C *verts) {
    Vec n;
    s32 count;
    s32 i;
    s32 j;

    func_8002038C_main((s16 *)&verts[face[1]], (s16 *)&verts[face[2]], (s16 *)&verts[face[3]], &n);
    if (n.y == 0.0f) {
        return 0;
    }
    count = ((u16)face[0] >> 14) + 2;
    face++;
    if (func_8002048C_main(x, z, &verts[face[0]], &verts[face[1]]) > 0.0f) {
        for (i = 1; i < count; i++) {
            j = (i + 1) % count;
            if (func_8002048C_main(x, z, &verts[face[i]], &verts[face[j]]) < 0.0f) {
                return 0;
            }
        }
    } else {
        for (i = 1; i < count; i++) {
            j = (i + 1) % count;
            if (func_8002048C_main(x, z, &verts[face[i]], &verts[face[j]]) > 0.0f) {
                return 0;
            }
        }
    }
    return 1;
}

typedef struct UnkHmfXform20A20 {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec rot;
    /* 0x20 */ Vec scale;
} UnkHmfXform20A20;

extern s32 D_800C9940_main;
extern HuCamera *D_800D10F4_main;
extern s16 D_800D418E_main;
extern Mtx *MTXBuf;
extern s16 MTXBufNum;
void func_80017D24_main(f32 (*)[4], f32, f32, f32);
void func_80017CD0_main(f32 (*)[4], f32, f32, f32);
void func_80018044_main(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void func_8007DE20_main(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void func_80024DF0_main(HmfData *, s16, Mtx *, Mtx *);

// Build the map's matrix from the camera, the model's position, rotation and scale, and its root
// transform, and write it to the next matrix buffer slot.
void func_8002087C_main(HmfModel *model, f32 (*mf)[4]) {
    f32 tmp[4][4];
    UnkHmfXform20A20 *xf;

    D_800C9940_main = model->unk18;
    guMtxL2F(mf, &D_800D10F4_main->mtxs[D_800D418E_main].lookAtMtx);
    if (model->pos.x != 0.0f || model->pos.y != 0.0f || model->pos.z != 0.0f) {
        func_80017C10_main((Mtx *)mf, model->pos.x, model->pos.y, model->pos.z);
    }
    if (model->rot.x != 0.0f || model->rot.y != 0.0f || model->rot.z != 0.0f) {
        func_80017D24_main(mf, model->rot.x, model->rot.y, model->rot.z);
    }
    if (model->scale.x != 1.0f || model->scale.y != 1.0f || model->scale.z != 1.0f) {
        func_80017CD0_main(mf, model->scale.x, model->scale.y, model->scale.z);
    }
    func_80018044_main((f32(*)[4])model->mtx, mf, mf);
    xf = (UnkHmfXform20A20 *)model->hmf->unk68;
    guMtxIdentF(tmp);
    if (xf->pos.x == 0.0f || xf->pos.y == 0.0f || xf->pos.z == 0.0f) {
        func_80017C10_main((Mtx *)tmp, xf->pos.x, xf->pos.y, xf->pos.z);
    }
    if (xf->rot.x == 0.0f || xf->rot.y == 0.0f || xf->rot.z == 0.0f) {
        func_80017D24_main(tmp, xf->rot.x, xf->rot.y, xf->rot.z);
    }
    if (xf->scale.x != 1.0f || xf->scale.y != 1.0f || xf->scale.z != 1.0f) {
        func_80017CD0_main(tmp, xf->scale.x, xf->scale.y, xf->scale.z);
    }
    func_8007DE20_main(tmp, mf, mf);
    guMtxF2L(mf, &MTXBuf[MTXBufNum]);
}

typedef struct UnkCam20A20 {
    /* 0x00 */ f32 rot;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ s32 range[2];
} UnkCam20A20;

void func_80019668_main(HmfModel *);

// Draw the cells within range[0] columns and range[1] rows of a point offset from (x, z) by the angle.
void func_80020B48_main(UnkCam20A20 *cam, HmfModel *model) {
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
    model->hmf->unkD0 = (s32)model->unkB4;
    if (model->unkB4 != NULL) {
        func_80019668_main(model->unkB4);
    }
    id = model->unk10;
    func_8002087C_main(model, mf);
    guMtxIdentF(ident);
    x = (D_800D1104_main[id].unk00 * D_800D1104_main[id].unk08 / 2.0f + cam->x + model->pos.x - sindf(cam->rot) * 2.0f * D_800D1104_main[id].unk08) / D_800D1104_main[id].unk08;
    x = abs(x);
    z = (D_800D1104_main[id].unk04 * D_800D1104_main[id].unk0C / 2.0f + cam->z + model->pos.z - cosdf(cam->rot) * 2.0f * D_800D1104_main[id].unk0C) / D_800D1104_main[id].unk0C;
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
    if (D_800D1104_main[id].unk00 < x1) {
        x1 = D_800D1104_main[id].unk00;
    }
    if (D_800D1104_main[id].unk04 < z1) {
        z1 = D_800D1104_main[id].unk04;
    }
    for (z = z0; z < z1; z++) {
        for (x = x0; x < x1; x++) {
            idx = z * D_800D1104_main[id].unk00 + x;
            n = D_800D1104_main[id].unk14[idx];
            if (n != -1) {
                func_80024DF0_main(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
            }
            n = D_800D1104_main[id].unk18[idx];
            if (n != -1) {
                func_80024DF0_main(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
            }
            n = D_800D1104_main[id].unk1C[idx];
            if (n != -1) {
                func_80024DF0_main(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
            }
        }
    }
    MTXBufNum++;
}

typedef struct UnkCone20A20 {
    /* 0x00 */ f32 rot;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 fov;
    /* 0x10 */ f32 len;
    /* 0x14 */ f32 dist;
} UnkCone20A20; // size: 0x18

s32 func_80021550_main(f32 x, f32 z, UnkVec3s_8002048C *tri);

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

// Draw the cells that have a corner inside the triangle of the view: its tip is offset from (x, z) by
// dist along angle rot, and it spreads fov degrees over length len.
void func_80020E94_main(UnkCone20A20 *view, HmfModel *model) {
    UnkVec3s_8002048C tri[3];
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
    model->hmf->unkD0 = (s32)model->unkB4;
    if (model->unkB4 != NULL) {
        func_80019668_main(model->unkB4);
    }
    id = model->unk10;
    func_8002087C_main(model, mf);
    guMtxIdentF(ident);
    x0 = D_800D1104_main[id].unk00 * D_800D1104_main[id].unk08 / 2.0f + view->x + sindf(view->rot) * cone[2];
    z0 = D_800D1104_main[id].unk04 * D_800D1104_main[id].unk0C / 2.0f + view->z + cosdf(view->rot) * cone[2];
    tri[0].y = tri[1].y = tri[2].y = 0;
    CLAMP_S16(tri[0].x, D_800D1104_main[id].unk00 * D_800D1104_main[id].unk08 / 2.0f + view->x + sindf(view->rot) * cone[2]);
    CLAMP_S16(tri[0].z, D_800D1104_main[id].unk04 * D_800D1104_main[id].unk0C / 2.0f + view->z + cosdf(view->rot) * cone[2]);
    CLAMP_S16(tri[1].x, tri[0].x - sindf(cone[0] / 2.0f + view->rot) * cone[1]);
    CLAMP_S16(tri[1].z, tri[0].z - cosdf(cone[0] / 2.0f + view->rot) * cone[1]);
    CLAMP_S16(tri[2].x, tri[0].x - sindf(view->rot - cone[0] / 2.0f) * cone[1]);
    CLAMP_S16(tri[2].z, tri[0].z - cosdf(view->rot - cone[0] / 2.0f) * cone[1]);
    for (i = 0; i < D_800D1104_main[id].unk04; i++) {
        z0 = i * D_800D1104_main[id].unk0C + model->pos.z;
        z1 = z0 + D_800D1104_main[id].unk0C;
        for (j = 0; j < D_800D1104_main[id].unk00; j++) {
            idx = i * D_800D1104_main[id].unk00 + j;
            x0 = j * D_800D1104_main[id].unk08 + model->pos.x;
            x1 = x0 + D_800D1104_main[id].unk08;
            n = D_800D1104_main[id].unk14[idx];
            if (n != -1) {
                if (func_80021550_main(x0, z0, tri) == 1) {
                    func_80024DF0_main(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)ident);
                } else if (func_80021550_main(x1, z0, tri) == 1) {
                    func_80024DF0_main(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)ident);
                } else if (func_80021550_main(x0, z1, tri) == 1) {
                    func_80024DF0_main(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)ident);
                } else if (func_80021550_main(x1, z1, tri) == 1) {
                    func_80024DF0_main(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)ident);
                }
            }
            n = D_800D1104_main[id].unk18[idx];
            if (n != -1) {
                if (func_80021550_main(x0, z0, tri) == 1) {
                    func_80024DF0_main(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                } else if (func_80021550_main(x1, z0, tri) == 1) {
                    func_80024DF0_main(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                } else if (func_80021550_main(x0, z1, tri) == 1) {
                    func_80024DF0_main(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                } else if (func_80021550_main(x1, z1, tri) == 1) {
                    func_80024DF0_main(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                }
            }
            n = D_800D1104_main[id].unk1C[idx];
            if (n != -1) {
                if (func_80021550_main(x0, z0, tri) == 1) {
                    func_80024DF0_main(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                } else if (func_80021550_main(x1, z0, tri) == 1) {
                    func_80024DF0_main(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                } else if (func_80021550_main(x0, z1, tri) == 1) {
                    func_80024DF0_main(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                } else if (func_80021550_main(x1, z1, tri) == 1) {
                    func_80024DF0_main(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                }
            }
        }
    }
    MTXBufNum++;
}

#undef CLAMP_S16

// True if (x, z) is inside or on the triangle, seen from above.
s32 func_80021550_main(f32 x, f32 z, UnkVec3s_8002048C *tri) {
    s32 i;
    s32 j;
    f32 r;

    if (func_8002048C_main(x, z, &tri[0], &tri[1]) > 0.0f) {
        for (i = 1; i < 3; i++) {
            j = (i + 1) % 3;
            r = func_8002048C_main(x, z, &tri[i], &tri[j]);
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
            r = func_8002048C_main(x, z, &tri[i], &tri[j]);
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

typedef struct UnkSphere20A20 {
    /* 0x00 */ f32 unk00;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 r;
} UnkSphere20A20;

// Draw the cells whose centre is within radius r of (x, z).
void func_800216F8_main(UnkSphere20A20 *area, HmfModel *model) {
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
    model->hmf->unkD0 = (s32)model->unkB4;
    if (model->unkB4 != NULL) {
        func_80019668_main(model->unkB4);
    }
    id = model->unk10;
    func_8002087C_main(model, mf);
    guMtxIdentF(ident);
    x0 = (area->x - *r + D_800D1104_main[id].unk00 * D_800D1104_main[id].unk08 / 2.0f) / D_800D1104_main[id].unk08;
    x1 = (area->x + *r + D_800D1104_main[id].unk00 * D_800D1104_main[id].unk08 / 2.0f) / D_800D1104_main[id].unk08;
    z0 = (area->z - *r + D_800D1104_main[id].unk04 * D_800D1104_main[id].unk0C / 2.0f) / D_800D1104_main[id].unk0C;
    z1 = (area->z + *r + D_800D1104_main[id].unk04 * D_800D1104_main[id].unk0C / 2.0f) / D_800D1104_main[id].unk0C;
    if (x0 < 0) {
        x0 = 0;
    }
    if (z0 < 0) {
        z0 = 0;
    }
    if (D_800D1104_main[id].unk00 < x1) {
        x1 = D_800D1104_main[id].unk00;
    }
    if (D_800D1104_main[id].unk04 < z1) {
        z1 = D_800D1104_main[id].unk04;
    }
    for (z = z0; z < z1; z++) {
        dz = z * D_800D1104_main[id].unk0C + model->pos.z + D_800D1104_main[id].unk0C / 2.0f - (D_800D1104_main[id].unk04 * D_800D1104_main[id].unk0C / 2.0f + area->z);
        for (x = x0; x < x1; x++) {
            dx = x * D_800D1104_main[id].unk08 + model->pos.x + D_800D1104_main[id].unk08 / 2.0f - (D_800D1104_main[id].unk00 * D_800D1104_main[id].unk08 / 2.0f + area->x);
            if (HuSqrtf(dx * dx + dz * dz) < *r) {
                idx = z * D_800D1104_main[id].unk00 + x;
                n = D_800D1104_main[id].unk14[idx];
                if (n != -1) {
                    func_80024DF0_main(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                }
                n = D_800D1104_main[id].unk18[idx];
                if (n != -1) {
                    func_80024DF0_main(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                }
                n = D_800D1104_main[id].unk1C[idx];
                if (n != -1) {
                    func_80024DF0_main(model->hmf, n, (Mtx *)&MTXBuf[MTXBufNum], (Mtx *)mf);
                }
            }
        }
    }
    MTXBufNum++;
}

// Free all grid data.
void func_80021AF4_main(void) {
    HuMemFreeAllWithTag(0x55F0);
    D_800B19E0_main = 0;
    D_800B19E2_main = 0;
}

// Free one grid and return its slot to the free list.
void func_80021B20_main(s16 grid) {
    Hu3DAnim *data;

    if (D_800B19E2_main != 0) {
        data = &D_800D1104_main[grid];
        HuMemFree(data->unk20);
        HuMemFree(data->unk14);
        HuMemFree(data->unk18);
        HuMemFree(data->unk1C);
        HuMemFree(data->unk10);
        D_800B19E2_main--;
        D_800B19E8_main[grid] = D_800B19E4_main;
        D_800B19E4_main = grid;
    }
}

typedef struct UnkList_800221CC {
    /* 0x00 */ void **unk00;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ u16 unk06;
} UnkList_800221CC;

// Allocate room for arg1 faces in a hit list.
void func_80021BE0_main(UnkList_800221CC *list, u16 max) {
    list->unk00 = HuMemAllocTag(max * 4, 0x55F0);
}

typedef struct UnkStruct_80021E64 {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 radius;
} UnkStruct_80021E64;

typedef struct Hu3DAnimCell {
    /* 0x00 */ s32 offset;
    /* 0x04 */ s16 count;
} Hu3DAnimCell;

typedef s32 (*Hu3DAnimHitFunc)();

// Put into the list every face of the 3x3 cells around the position for which func returns true.
void func_80021C14_main(s16 model, UnkList_800221CC *list, Hu3DAnimHitFunc func, UnkStruct_80021E64 *target) {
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

    list->unk06 = 0;
    list->unk04 = 0;
    hmf = HmfModelData[model].hmf;
    grid = &D_800D1104_main[HmfModelData[model].unk10];
    x = (grid->unk00 * grid->unk08 / 2.0f + target->pos.x) / grid->unk08;
    z = (grid->unk04 * grid->unk0C / 2.0f + target->pos.z) / grid->unk0C;
    x0 = x - 1;
    x1 = x + 2;
    z0 = z - 1;
    z1 = z + 2;
    x0 = (x0 < 0) ? 0 : x0;
    z0 = (z0 < 0) ? 0 : z0;
    if (grid->unk00 < x1) {
        x1 = grid->unk00;
    }
    if (grid->unk04 < z1) {
        z1 = grid->unk04;
    }
    out = list->unk00;
    for (z = z0; z < z1; z++) {
        for (x = x0; x < x1; x++) {
            cell = &((Hu3DAnimCell *)grid->unk20)[z * grid->unk00 + x];
            if (cell->count == 0) {
                continue;
            }
            p = (u16 *)grid->unk10 + cell->offset;
            for (i = 0; i < cell->count; i++) {
                if (func((*p >> 14) + 2, (s16 *)(p + 1), hmf->unk50, target)) {
                    *out++ = p;
                    list->unk04++;
                }
                p += (*p >> 14) + 3;
            }
        }
    }
}

typedef struct UnkVtx20A20 {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} UnkVtx20A20;

f32 func_80021F98_main(UnkVtx20A20 *v, s16 a, s16 b, s16 c, f32 *outX, f32 *outZ);

// Face test for func_80021C14_main: true if the face's bounding circle overlaps the target circle.
// A quad is tested as two triangles.
s32 func_80021E64_main(u16 cornerNum, s16 *indices, void *verts, UnkStruct_80021E64 *target) {
    f32 x;
    f32 z;
    f32 r;

    if (cornerNum == 4) {
        r = func_80021F98_main(verts, indices[0], indices[2], indices[3], &x, &z) + target->radius;
        x -= target->pos.x;
        z -= target->pos.z;
        if (x * x + z * z < r * r) {
            return 1;
        }
    }
    r = func_80021F98_main(verts, indices[0], indices[1], indices[2], &x, &z) + target->radius;
    x -= target->pos.x;
    z -= target->pos.z;
    return x * x + z * z < r * r;
}

// Centre of a triangle (x, z) and the distance to its farthest corner.
f32 func_80021F98_main(UnkVtx20A20 *v, s16 a, s16 b, s16 c, f32 *outX, f32 *outZ) {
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
void *func_80022198_main(UnkList_800221CC *list) {
    if (list->unk06 == list->unk04) {
        return NULL;
    }
    return list->unk00[list->unk06++];
}

// Move the read position of a hit list. mode: 0 from the start, 1 from here, 2 from the end.
void func_800221CC_main(UnkList_800221CC *list, s32 offset, u16 mode) {
    s32 pos;

    switch (mode) {
        case 0:
            if (offset >= 0 && offset + list->unk06 < list->unk04) {
                list->unk06 = offset;
            }
            break;
        case 1:
            pos = offset + list->unk06;
            if (pos >= 0 && pos < list->unk04) {
                list->unk06 += offset;
            }
            break;
        case 2:
            if (offset <= 0 && offset + list->unk06 >= 0) {
                s32 last = offset + 0xFFFF;

                list->unk06 = list->unk04 + last;
            }
            break;
    }
}

// Free a hit list's array.
void func_80022288_main(void **list) {
    HuMemFree(*list);
}
