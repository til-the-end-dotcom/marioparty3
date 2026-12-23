// Shared minigame code: player physics. Floor and wall collision against level meshes, boxes and
// cylinders, player-to-player collision, and the per-frame player update (MgPlayerMain).

#include "common.h"
typedef struct MinigamePhysDebugWork {
    /* 0x00 */ char pad00[0x23];
    /* 0x23 */ u8 splashSprite;
    /* 0x24 */ char pad24[0x18];
    /* 0x3C */ f32 rot;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char pad44[4];
    /* 0x48 */ f32 radius;
    /* 0x4C */ char pad4C[0x14];
    /* 0x60 */ f32 cameraYaw;
    /* 0x64 */ f32 reach;
    /* 0x68 */ char pad68[0x34];
    /* 0x9C */ f32 tiltX;
    /* 0xA0 */ char padA0[4];
    /* 0xA4 */ f32 tiltZ;
    /* 0xA8 */ char padA8[0x24];
    /* 0xCC */ f32 throwScale;
} MinigamePhysDebugWork;

extern u8 MgCameraHomingF;
extern f32 MgAccelDiv;
extern f32 MgFriction;
extern f32 MgJumpSpeed;
extern f32 MgGravity;
extern f32 MgAirStickDiv;
extern f32 MgTurnDiv;
extern f32 MgPlayerRadiusDebug;
extern f32 MgPlayerReachDebug;
extern f32 MgStickSpeedDiv;
extern f32 MgSpeedMax;
extern f32 MgSpeedRun;
extern f32 MgSpeedWalk;
extern f32 MgSpeedSlow;
extern s8 MgDebugCursor;
extern u16 MgPlayerNum;
extern omObjData *MgPlayerObjs[];
extern s16 HuPadBtn[];
extern u16 HuPadBtnDown[];
extern s32 fontcolor;

extern Vec MgPlayerPrevPos;

extern s16 MgWallHitNum;
extern Vec MgWallNormals[];
void HuVecNormalizeCheck(Vec *);

typedef struct MinigameFloorSelectWork {
    /* 0x00 */ u8 hitFlags[0x53];
    /* 0x53 */ u8 floorBox;
} MinigameFloorSelectWork;

typedef Vec MinigameE048CEntry;
extern MinigameE048CEntry MgWallHitPos[];

extern f32 MgPushX;
extern f32 MgPushZ;

typedef struct MinigameVtx16 {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} MinigameVtx16; // sizeof 0x6

typedef struct MinigameSphere {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 radius;
} MinigameSphere;

f32 MgEdgeSideGet(f32, f32, f32, MinigameVtx16 *, MinigameVtx16 *, Vec *);

extern f32 MgSpeedSlow;
extern f32 MgSpeedWalk;
extern f32 MgSpeedRun;

typedef struct MinigamePhysWork {
    /* 0x00 */ u8 hitFlags[0x34];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk44[4];
    /* 0x48 */ f32 radius;
    /* 0x4C */ f32 airSpeedScale;
    /* 0x50 */ u16 flags;
    /* 0x52 */ u8 unk52;
    /* 0x53 */ s8 floorBox;
    /* 0x54 */ u8 unk54;
    /* 0x55 */ s8 wallAttr;
    /* 0x56 */ u8 headBox;
    /* 0x57 */ s8 padNo;
    /* 0x58 */ char unk58;
    /* 0x59 */ s8 player;
    /* 0x5A */ char unk5A[2];
    /* 0x5C */ s32 stateBits;
    /* 0x60 */ f32 cameraYaw;
    /* 0x64 */ f32 reach;
    /* 0x68 */ char unk68[0x24];
    /* 0x8C */ f32 ceilingY;
    /* 0x90 */ Vec push;
    /* 0x9C */ f32 tiltX;
    /* 0xA0 */ char unkA0[4];
    /* 0xA4 */ f32 tiltZ;
    /* 0xA8 */ char unkA8[0xC];
    /* 0xB4 */ f32 speedScale;
    /* 0xB8 */ char unkB8[4];
    /* 0xBC */ u16 runFrames;
    /* 0xBE */ u16 noHitTimer;
    /* 0xC0 */ u16 dizzyTimer;
    /* 0xC2 */ char unkC2[2];
    /* 0xC4 */ s8 soundState;
    /* 0xC5 */ s8 soundNo;
    /* 0xC6 */ s16 spinCount;
    /* 0xC8 */ char unkC8[0x24];
    /* 0xEC */ s32 (*hitFunc)(omObjData *, omObjData *);
    /* 0xF0 */ u16 punchF;
    /* 0xF2 */ char unkF2[0x12];
    /* 0x104 */ void (*startFunc)(omObjData *);
    /* 0x108 */ void (*endFunc)(omObjData *);
    /* 0x10C */ char unk10C[0x48];
    /* 0x154 */ void (*moveFunc)(omObjData *, f32 *, f32 *, f32 *);
} MinigamePhysWork;

typedef struct MinigameTopWork {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ u8 attr;
    /* 0x06 */ u16 flags;
    /* 0x08 */ char unk08[0xC];
    /* 0x14 */ f32 top;
    /* 0x18 */ char unk18[0x80];
    /* 0x98 */ f32 height;
} MinigameTopWork;

extern f32 MgObjMtx[];
void MgMtxMultVecY(f32 *, Vec *);

extern omObjData *MgItemObjs[];
extern u16 MgItemNum;
extern u16 mgBlinkHoldCnt;
f32 Hu3DMotionShiftTimeGet(s16);
void MgPlayerGrab(omObjData *, omObjData *);
s32 MgPlayerCanHitCheck(omObjData *, omObjData *);
void MgPlayerHit(omObjData *, omObjData *, f32, f32, u16);

// Stops a player moving up into an object's underside (best guess).
f32 MgTopCollide(omObjData *obj, MinigamePhysWork *work, f32 y) {
    MinigameTopWork *data = obj->data;
    Vec v;
    f32 bottom;

    if (data->flags & 0x50) {
        bottom = data->top - data->height;
        if (bottom < y + work->height && y < bottom) {
            v.x = 0.0f;
            v.y = bottom;
            v.z = 0.0f;
            if (obj->trans.x != 0.0f || obj->trans.y != 0.0f || obj->trans.z != 0.0f || obj->rot.x != 0.0f || obj->rot.y != 0.0f || obj->rot.z != 0.0f) {
                MgMtxMultVecY(MgObjMtx, &v);
            }
            work->ceilingY = v.y;
            work->headBox = data->attr;
        }
    }
    return data->top;
}

typedef struct MinigameD8778Obj {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ u8 attr;
} MinigameD8778Obj;

typedef struct MinigameFloorWork {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ u8 attr;
    /* 0x05 */ char unk05;
    /* 0x06 */ u16 flags;
    /* 0x08 */ char unk08[8];
    /* 0x10 */ f32 scale;
    /* 0x14 */ f32 floorY;
} MinigameFloorWork;

typedef struct MinigameSurfaceWork {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ u8 type;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ f32 slowdown;
    /* 0x0C */ f32 grip;
} MinigameSurfaceWork;

extern u8 MgStageObjNo;
extern s8 MgFloorHitNo;
extern u16 MgFloorObjNum;
extern f32 MgObjMtxInv[];
extern s32 MgFaceList[];
extern omObjData *MgFloorObjs[];
extern f32 MgObjMtx[];
void HuVecFaceNormal(MinigameVtx16 *, MinigameVtx16 *, MinigameVtx16 *, Vec *);
f32 HuFaceHeightGet(f32, f32, f32, MinigameVtx16 *, s16 *);
void Hu3DGridHitCheck(s16, void *, void *, f32 *);
s16 *Hu3DGridHitListNext(s32 *);
s32 MgPlayerPlayerCollide(omObjData *, f32, f32, f32);
void MgPlayerPushFace(omObjData *);
void MgFaceCallInsideCheck(s32, s32, s32, s32);
s8 MgPlayerWallCheck(omObjData *, f32 *, f32);
void func_800E1810_minigame(void);
void MgObjMtxInvGet(f32 *, f32 *, f32 *, omObjData *);
void MgMtxRotVec(f32 *, Vec *);
void MgMtxMultVec(f32 *, Vec *);
void MgMtxMultVecY(f32 *, Vec *);
s32 MgAreaCheck(HmfObjData *, f32 *);
s32 MgPlayerAreaCheck(f32 *, MinigameFloorWork *);
void MgPlayerFallStart(omObjData *, f32);
void MgPlayerShadowUpdate(omObjData *, f32, f32, f32, f32, Vec *);

// Handles hitting the underside of an object from below: records it as the ceiling and returns no
// floor. Otherwise returns y.
f32 MgUndersideCheck(omObjData *obj, MinigamePhysWork *work, f32 y, f32 floor, Vec *vel) {
    MinigameD8778Obj *data = obj->data;
    Vec pos; // set but never read; needed to match

    if ((y < floor + work->height) & (floor < y)) {
        if (vel->y < 0.0f) {
            pos.x = 0.0f;
            pos.y = y;
            pos.z = 0.0f;
            work->ceilingY = y;
            work->headBox = data->attr;
            return -65536.0f;
        }
    }
    return y;
}

// Height on a mesh triangle along a direction.
f32 MgTriHeightGet(f32 x, f32 y, f32 z, MinigameVtx16 *verts, s16 *indices, Vec *dir, f32 *out) {
    Vec normal;
    MinigameVtx16 *vtx = &verts[indices[1]];
    f32 px = vtx->x;
    f32 py = vtx->y;
    f32 pz = vtx->z;
    f32 dx = dir->x;
    f32 dy = dir->y;
    f32 dz = dir->z;
    f32 t;
    f32 denom;
    f32 nx;
    f32 ny;
    f32 nz;

    HuVecFaceNormal(vtx, &verts[indices[2]], &verts[indices[3]], &normal);
    nx = normal.x;
    ny = normal.y;
    nz = normal.z;
    denom = nx * dx + ny * dy + nz * dz;
    t = (nx * (px - x) + ny * (py - y) + nz * (pz - z)) / denom;
    x += dx * t;
    out[0] = x;
    y += dy * t;
    out[1] = y;
    z += dz * t;
    out[2] = z;
    return y;
}

f32 MgTopCollide(omObjData *, MinigamePhysWork *, f32);
f32 MgTriHeightGet(f32, f32, f32, MinigameVtx16 *, s16 *, Vec *, f32 *);

// Highest floor under a point, over all floor objects but the stage. Floors 150 or more above the
// point do not count.
f32 MgFloorHeightGet(omObjData *obj, f32 x, f32 y, f32 z, Vec *normal) {
    f32 local[4];
    Vec v;
    Vec dir;
    MinigamePhysWork *work = obj->data;
    MinigameFloorWork *floor;
    omObjData *target;
    MinigameVtx16 *verts;
    s16 *face;
    f32 top = -65536.0f;
    f32 height;
    s16 i;
    u8 rotated;

    local[3] = 10.0f;
    work->floorBox = -1;
    for (i = 0; i < MgFloorObjNum; i++) {
        target = MgFloorObjs[i];
        floor = target->data;
        if (i == MgStageObjNo) {
            continue;
        }
        if (work->hitFlags[i] & 1) {
            continue;
        }
        local[0] = x;
        local[1] = y;
        local[2] = z;
        MgObjMtxInvGet(MgObjMtx, MgObjMtxInv, local, target);
        if ((floor->flags & 4) && !MgAreaCheck(HmfModelData[target->model[0]].hmf->unk60, local)) {
            continue;
        }
        if (floor->flags & 0x7A) {
            if ((floor->flags & 0x50) && !MgPlayerAreaCheck(local, floor)) {
                continue;
            }
            height = MgTopCollide(target, work, local[1]);
            if (target->trans.x != 0.0f || target->trans.y != 0.0f || target->trans.z != 0.0f || target->rot.x != 0.0f || target->rot.y != 0.0f || target->rot.z != 0.0f) {
                local[1] = height;
                MgMtxMultVecY(MgObjMtx, (Vec *)local);
                height = local[1];
                if (height >= top && height < y + 150.0f) {
                    top = height;
                    work->floorBox = MgFloorHitNo = i;
                    if (normal != NULL) {
                        normal->z = normal->x = 0.0f;
                        normal->y = 1.0f;
                        MgMtxRotVec(MgObjMtx, normal);
                        HuVecNormalizeCheck(normal);
                    }
                }
            } else {
                if (height >= top && height < y + 150.0f) {
                    top = height;
                    MgFloorHitNo = i;
                    work->floorBox = i;
                    if (normal != NULL) {
                        normal->x = 0.0f;
                        normal->y = 1.0f;
                        normal->z = 0.0f;
                    }
                }
            }
        } else {
            verts = HmfModelData[target->model[0]].hmf->unk50;
            Hu3DGridHitCheck(target->model[0], MgFaceList, MgFaceCallInsideCheck, local);
            for (face = Hu3DGridHitListNext(MgFaceList); face != NULL; face = Hu3DGridHitListNext(MgFaceList)) {
                rotated = 0;
                if (target->trans.x != 0.0f || target->trans.y != 0.0f || target->trans.z != 0.0f || target->rot.x != 0.0f || target->rot.y != 0.0f || target->rot.z != 0.0f) {
                    v.x = x;
                    v.y = y + 101.23f;
                    v.z = z;
                    MgMtxMultVec(MgObjMtxInv, &v);
                    dir.x = v.x - local[0];
                    dir.y = v.y - local[1];
                    dir.z = v.z - local[2];
                    HuVecNormalizeCheck(&dir);
                    MgTriHeightGet(local[0], local[1], local[2], verts, face, &dir, local);
                    MgMtxMultVecY(MgObjMtx, (Vec *)local);
                    HuVecFaceNormal(&verts[face[1]], &verts[face[2]], &verts[face[3]], &dir);
                    MgMtxRotVec(MgObjMtx, &dir);
                    height = MgUndersideCheck(target, work, local[1], y, &dir);
                    rotated = 1;
                } else {
                    height = HuFaceHeightGet(local[0], local[1], local[2], verts, face);
                }
                if (height >= top && height < y + 150.0f) {
                    top = height;
                    MgFloorHitNo = i;
                    work->floorBox = i;
                    if (normal != NULL) {
                        HuVecFaceNormal(&verts[face[1]], &verts[face[2]], &verts[face[3]], normal);
                        if (rotated == 1) {
                            v.x = normal->x;
                            v.y = normal->y;
                            v.z = normal->z;
                            MgMtxRotVec(MgObjMtx, &v);
                            normal->x = v.x;
                            normal->y = v.y;
                            normal->z = v.z;
                            HuVecNormalizeCheck(normal);
                        }
                    }
                }
            }
        }
    }
    return top;
}

extern f32 mgAirSpeedScaleDef;
f32 MgFloorHeightGet(omObjData *, f32, f32, f32, Vec *);
f32 MgFloorHeightSelect(omObjData *, f32);

// Floor test for a falling player (best guess). oldY is not used.
f32 MgFloorFallCheck(omObjData *obj, f32 x, f32 y, f32 z, f32 oldY) {
    f32 pos[4];
    Vec faceNormal;
    Vec wallNormal;
    MinigamePhysWork *work = obj->data;
    MinigameFloorWork *floor;
    MinigameVtx16 *verts;
    s16 *face;
    Vec *normal;
    f32 nx;
    f32 nz;
    f32 ceiling;
    f32 top;
    f32 height;
    f32 speed;
    f32 rate;
    f32 power;
    s16 model;
    f32 scale;
    s8 index = -1;

    work->floorBox = work->unk54 = index;
    work->ceilingY = 65536.0f;
    speed = work->speed;
    scale = work->airSpeedScale;
    rate = work->speedScale;
    if (work->flags & 6) {
        power = speed * 0.6f * scale;
    } else {
        power = speed * scale;
    }
    power *= rate;
    nx = x + sindf(work->angle) * power + MgPushX;
    nz = z + cosdf(work->angle) * power + MgPushZ;
    ceiling = -65536.0f;
    top = -65536.0f;
    if (MgPlayerPlayerCollide(obj, nx, y, nz) != 2) {
        MgPlayerPushFace(obj);
        speed = work->speed;
        scale = work->airSpeedScale;
        rate = work->speedScale;
        if (work->flags & 6) {
            power = speed * 0.6f * scale;
        } else {
            power = speed * scale;
        }
        power *= rate;
        nx = x + sindf(work->angle) * power;
        nz = z + cosdf(work->angle) * power;
        pos[0] = nx;
        pos[1] = y;
        pos[2] = nz;
        pos[3] = work->radius;
        MgPlayerWallCheck(obj, pos, 0.0f);
        MgPlayerPushFace(obj);
        pos[0] = nx + MgPushX;
        pos[1] = y;
        pos[2] = nz + MgPushZ;
        if (!(work->hitFlags[MgStageObjNo] & 1)) {
            floor = MgFloorObjs[MgStageObjNo]->data;
            if (floor->flags & 0x7A) {
                if (MgPlayerAreaCheck(pos, floor) == 1) {
                    height = floor->floorY;
                    if (height > top && height < y + 150.0f) {
                        top = height;
                        MgFloorHitNo = MgStageObjNo;
                        if (top > ceiling && ceiling < y + 35.0f) {
                            ceiling = top;
                            faceNormal.x = 0.0f;
                            faceNormal.y = 1.0f;
                            faceNormal.z = 0.0f;
                            normal = &faceNormal;
                        }
                    }
                }
            } else {
                model = MgFloorObjs[MgStageObjNo]->model[0];
                verts = HmfModelData[model].hmf->unk50;
                Hu3DGridHitCheck(model, MgFaceList, MgFaceCallInsideCheck, pos);
                face = Hu3DGridHitListNext(MgFaceList);
                while (face != NULL) {
                    height = HuFaceHeightGet(nx + MgPushX, y, nz + MgPushZ, verts, face);
                    if (height > top && height < y + 150.0f) {
                        top = height;
                        MgFloorHitNo = MgStageObjNo;
                    }
                    if (height > ceiling && ceiling < y + 35.0f) {
                        ceiling = height;
                        HuVecFaceNormal(&verts[face[1]], &verts[face[2]], &verts[face[3]], &faceNormal);
                        normal = &faceNormal;
                    }
                    face = Hu3DGridHitListNext(MgFaceList);
                }
                if (top == -65536.0f) {
                    top = -65536.0f;
                }
            }
        }
        height = MgFloorHeightGet(obj, nx + MgPushX, y, nz + MgPushZ, &wallNormal);
        if (height > top && height < y + 150.0f) {
            top = height;
        } else {
            work->floorBox = -1;
        }
        if (height > ceiling && height < y + 150.0f) {
            ceiling = height;
            normal = &wallNormal;
        }
        if (top == -65536.0f) {
            ceiling = -65536.0f;
            work->airSpeedScale = mgAirSpeedScaleDef;
            if (work->velY < 0.0f) {
                work->velY = 0.0f;
            }
            work->floorBox = -1;
            if (work->ceilingY != 65536.0f) {
                y = work->ceilingY - work->height;
                MgPlayerFallStart(obj, y);
            }
        } else if (top > y) {
            work->floorBox = MgFloorHitNo;
            y = MgFloorHeightSelect(obj, top);
            work->velY = 1000.0f;
            work->flags &= ~8;
            if (work->hitFlags[MgFloorHitNo] & 8) {
                func_800E1810_minigame();
            }
        } else {
            work->floorBox = -1;
            if (work->ceilingY != 65536.0f) {
                y = work->ceilingY - work->height;
                MgPlayerFallStart(obj, y);
            }
        }
    } else {
        pos[0] = nx + MgPushX;
        pos[1] = y;
        pos[2] = nz + MgPushZ;
        pos[3] = work->radius;
        MgPlayerWallCheck(obj, pos, 0.0f);
    }
    if (obj->model[1] != 0) {
        MgPlayerShadowUpdate(obj, nx, y, nz, ceiling, normal);
    }
    work->push.x = work->push.y = work->push.z = 0.0f;
    work->tiltX = work->tiltZ = 0.0f;
    obj->rot.x = obj->rot.z = 0.0f;
    return y;
}

extern f32 MgFallSpeedStart;
double fabs(double);
f32 MgFloorHeightGet(omObjData *, f32, f32, f32, Vec *);
f32 MgFloorHeightSelect(omObjData *, f32);
void MgPlayerTiltUpdate(omObjData *, Vec *);
void MgPlayerSePlay(MinigamePhysWork *, s32);
s32 MgPlayerMotionSet(omObjData *, u16);

// Floor test for a player on the ground, moving at a given angle (best guess).
f32 MgFloorStandCheck(omObjData *obj, f32 angle, f32 x, f32 y, f32 z) {
    s8 index = -1;
    f32 pos[4];
    Vec faceNormal;
    Vec wallNormal;
    MinigamePhysWork *work = obj->data;
    MinigameFloorWork *floor;
    MinigameVtx16 *verts;
    s16 *face;
    MinigameFloorWork *standing;
    Vec *normal = NULL;
    f32 nx;
    f32 nz;
    f32 ceiling;
    f32 top;
    f32 height;
    f32 speed;
    f32 rate;
    f32 power;
    s16 model;

    work->floorBox = work->unk54 = index;
    work->ceilingY = 65536.0f;
    speed = work->speed;
    rate = work->speedScale;
    if (work->flags & 6) {
        power = speed * 0.6f * rate;
    } else {
        power = speed * rate;
    }
    if (fabs(work->push.x) > 1.0) {
        MgPushX += work->push.x;
    }
    if (fabs(work->push.z) > 1.0) {
        MgPushZ += work->push.z;
    }
    nx = x + sindf(angle) * power + MgPushX;
    nz = z + cosdf(angle) * power + MgPushZ;
    ceiling = -65536.0f;
    top = -65536.0f;
    if (MgPlayerPlayerCollide(obj, nx, y, nz) != 2) {
        MgPlayerPushFace(obj);
        speed = work->speed;
        rate = work->speedScale;
        if (work->flags & 6) {
            power = speed * 0.6f * rate;
        } else {
            power = speed * rate;
        }
        nx = x + sindf(angle) * power;
        nz = z + cosdf(angle) * power;
        pos[0] = nx + MgPushX;
        pos[1] = y;
        pos[2] = nz + MgPushZ;
        pos[3] = work->radius;
        MgPlayerWallCheck(obj, pos, 0.0f);
        MgPlayerPushFace(obj);
        pos[0] = nx + MgPushX;
        pos[1] = y;
        pos[2] = nz + MgPushZ;
        if (!(work->hitFlags[MgStageObjNo] & 1)) {
            floor = MgFloorObjs[MgStageObjNo]->data;
            if (floor->flags & 0x7A) {
                if (MgPlayerAreaCheck(pos, floor) == 1) {
                    height = floor->floorY;
                    if (height > top && height < y + 150.0f) {
                        top = height;
                        index = MgStageObjNo;
                        if (top > ceiling && ceiling < y + 35.0f) {
                            ceiling = top;
                            faceNormal.x = 0.0f;
                            faceNormal.y = 1.0f;
                            faceNormal.z = 0.0f;
                            normal = &faceNormal;
                        }
                    }
                }
            } else {
                model = MgFloorObjs[MgStageObjNo]->model[0];
                verts = HmfModelData[model].hmf->unk50;
                Hu3DGridHitCheck(model, MgFaceList, MgFaceCallInsideCheck, pos);
                face = Hu3DGridHitListNext(MgFaceList);
                while (face != NULL) {
                    height = HuFaceHeightGet(nx, y, nz, verts, face);
                    if (height > top) {
                        top = height;
                        index = MgStageObjNo;
                    }
                    if (height > ceiling && ceiling < y + 35.0f) {
                        ceiling = height;
                        HuVecFaceNormal(&verts[face[1]], &verts[face[2]], &verts[face[3]], &faceNormal);
                        normal = &faceNormal;
                    }
                    face = Hu3DGridHitListNext(MgFaceList);
                }
                if (top == -65536.0f) {
                    top = -65536.0f;
                }
            }
        }
        height = MgFloorHeightGet(obj, nx + MgPushX, y, nz + MgPushZ, &wallNormal);
        if (height > top && height < y + 35.0f) {
            index = MgFloorHitNo;
            top = height;
        } else {
            if (height < y + 150.0f && height > y + 35.0f) {
                top = 65536.0f;
            }
            work->floorBox = -1;
        }
        if (height > ceiling && height < y + 35.0f) {
            ceiling = height;
            normal = &wallNormal;
        }
        if (top > y - 35.0f && top < y + 35.0f) {
            if (index != -1) {
                work->floorBox = index;
            }
            y = MgFloorHeightSelect(obj, top);
            if (work->hitFlags[index] & 8) {
                func_800E1810_minigame();
            }
            work->velY = 1000.0f;
            if (work->ceilingY != 65536.0f) {
                MgPlayerFallStart(obj, y);
            }
        } else {
            MgPlayerMotionSet(obj, 6);
            work->velY = MgFallSpeedStart;
            work->floorBox = -1;
            MgPlayerSePlay(work, 13);
            return 65536.0f;
        }
    } else {
        pos[0] = nx + MgPushX;
        pos[1] = y;
        pos[2] = nz + MgPushZ;
        pos[3] = work->radius;
        MgPlayerWallCheck(obj, pos, 0.0f);
    }
    if (obj->model[1] != 0) {
        MgPlayerShadowUpdate(obj, nx, y, nz, ceiling, normal);
    }
    if (work->floorBox >= 0) {
        standing = MgFloorObjs[work->floorBox]->data;
        work->push.x = normal->x * standing->scale;
        work->push.y = normal->y;
        work->push.z = normal->z * standing->scale;
        if (standing->flags & 0x400) {
            MgPlayerTiltUpdate(obj, normal);
        }
    } else {
        work->push.x = work->push.y = work->push.z = 0.0f;
        work->tiltX = work->tiltZ = 0.0f;
        obj->rot.x = obj->rot.z = 0.0f;
    }
    return y;
}

// Returns the floor's height if the player's hit flag 0x2 is set for the floor object stood on,
// else the player's own height.
f32 MgFloorHeightSelect(omObjData *obj, f32 value) {
    MinigameFloorSelectWork *work = obj->data;
    f32 result = obj->trans.y;

    if (work->hitFlags[work->floorBox] & 2) {
        result = value;
    }
    return result;
}

// Tests which side of a triangle's plane a point is on: -1 or 1.
s32 MgTriSideCheck(Vec *pos, s16 *indices, MinigameVtx16 *verts) {
    Vec normal;
    f32 x, y, z;
    MinigameVtx16 *v;

    HuVecFaceNormal(&verts[indices[1]], &verts[indices[2]], &verts[indices[3]], &normal);
    v = &verts[indices[1]];
    x = v->x;
    y = v->y;
    z = v->z;
    x -= pos->x;
    y -= pos->y;
    z -= pos->z;
    return (x * normal.x + y * normal.y + z * normal.z < 0.0f) ? -1 : 1;
}

s32 MgSphereFaceHitSide(ball, indices, verts)
MinigameSphere *ball;
s16 *indices;
MinigameVtx16 *verts;
{
    Vec normal;
    MinigameVtx16 *vtx;
    s32 side = -1;
    f32 px;
    f32 py;
    f32 pz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 push;
    s32 type;

    type = (u16)indices[0] & 0x3F00;
    if (type > 0x200) {
        HuVecFaceNormal(&verts[indices[1]], &verts[indices[2]], &verts[indices[3]], &normal);
        vtx = &verts[indices[1]];
        px = vtx->x;
        py = vtx->y;
        pz = vtx->z;
        dx = px - ball->pos.x;
        dy = py - ball->pos.y;
        dz = pz - ball->pos.z;
        dist = dx * normal.x + dy * normal.y + dz * normal.z;
        if (dist >= 0.0f) {
            side = 1;
        }
        dist = fabsf(dist);
        if (ball->radius < dist) {
            return 0;
        }
        push = dx * normal.x + dy * normal.y + dz * normal.z;
        ball->pos.x += push * normal.x;
        ball->pos.y += push * normal.y;
        ball->pos.z += push * normal.z;
        return side;
    }
    return 0;
}

// Which side of a mesh edge a point is on.
f32 MgEdgeSideGet(f32 x, f32 y, f32 z, MinigameVtx16 *a, MinigameVtx16 *b, Vec *normal) {
    f32 ax = a->x - x;
    f32 ay = a->y - y;
    f32 az = a->z - z;
    f32 bx = b->x - x;
    f32 by = b->y - y;
    f32 bz = b->z - z;

    return (ay * bz - az * by) * normal->x + (az * bx - ax * bz) * normal->y + (ax * by - ay * bx) * normal->z;
}

// Tests whether a point is inside a mesh face.
s32 MgFaceInsideCheck(Vec *pos, s16 *indices, MinigameVtx16 *verts, Vec *normal) {
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;
    s32 count = ((u16)*indices >> 14) + 2;
    MinigameVtx16 *a;
    MinigameVtx16 *b;
    s32 next;
    s32 i;

    indices++;

    if (MgEdgeSideGet(x, y, z, &verts[indices[0]], &verts[indices[1]], normal) > 0.0f) {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            a = &verts[indices[i]];
            b = &verts[indices[next]];
            if (MgEdgeSideGet(x, y, z, a, b, normal) < 0.0f) {
                return 0;
            }
        }
    } else {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            a = &verts[indices[i]];
            b = &verts[indices[next]];
            if (MgEdgeSideGet(x, y, z, a, b, normal) > 0.0f) {
                return 0;
            }
        }
    }
    return 1;
}

f32 HuTriSideXZ(f32, f32, MinigameVtx16 *, MinigameVtx16 *);

// Flat (X/Z) inside test for a mesh face.
s32 MgFaceInsideCheckXZ(Vec *pos, s16 *indices, MinigameVtx16 *verts) {
    f32 x;
    f32 z;
    s32 count;
    MinigameVtx16 *a;
    MinigameVtx16 *b;
    s32 next;
    s32 i;

    if (((u16)*indices & 0x3F00) > 0x200) {
        return 0;
    }
    x = pos->x;
    z = pos->z;
    count = ((u16)*indices >> 14) + 2;
    indices++;

    if (HuTriSideXZ(x, z, &verts[indices[0]], &verts[indices[1]]) > 0.0f) {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            a = &verts[indices[i]];
            b = &verts[indices[next]];
            if (HuTriSideXZ(x, z, a, b) < 0.0f) {
                return 0;
            }
        }
    } else {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            a = &verts[indices[i]];
            b = &verts[indices[next]];
            if (HuTriSideXZ(x, z, a, b) > 0.0f) {
                return 0;
            }
        }
    }
    return 1;
}

void MgPlayerSePlay(MinigamePhysWork *, s32);
f32 MgDirDot(f32, f32, f32, f32);
s32 MgPlayerMotionSet(omObjData *, u16);
extern f32 MgSpeedStop;
extern u8 MgKnockbackF;
extern u16 MgItemNum;
extern u16 mgBlinkHoldCnt;
extern omObjData *MgItemObjs[];
void MgItemGet(omObjData *, omObjData *);
void MgPlayerPushAdd(f32 x, f32 z, f32 speed);
void MgPlayerSePlay2(MinigamePhysWork *, s32);
void MgPlayerThrow(omObjData *, f32);
void MgPlayerStumble(omObjData *, f32, f32);
void MgPlayerKnockbackPair(omObjData *, omObjData *);
void MgPlayerEffectPlay(omObjData *, u8, f32, f32, f32, f32, f32);
void MgPlayerSquashStart(omObjData *, u8);

// Player-to-player collision: stomping, pushing and grabbing.
s32 MgPlayerPlayerCollide(omObjData *obj, f32 x, f32 y, f32 z) {
    MinigamePhysWork *work = obj->data;
    f32 radius = work->radius;
    f32 power = work->speed;
    omObjData *other;
    MinigamePhysWork *w;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 flat;
    u16 i;

    if (work->flags & 6) {
        power *= 0.6f;
    }
    if (work->velY != 1000.0f) {
        power *= work->airSpeedScale * work->speedScale;
    } else {
        power *= work->speedScale;
    }
    x += sindf(work->angle) * power;
    z += cosdf(work->angle) * power;
    work->punchF = 0;
    for (i = 0; i < MgItemNum; i++) {
        other = MgItemObjs[i];
        w = other->data;
        if (w->unk54 == 0) {
            continue;
        }
        dx = other->trans.x - (x + MgPushX);
        dy = other->trans.y - y;
        dz = other->trans.z - (z + MgPushZ);
        flat = 100.0f;
        if (w->height != 0.0f && other->trans.y <= y && y <= other->trans.y + w->height) {
            flat = HuSqrtf(dx * dx + dz * dz) - (radius + w->radius);
        }
        dist = HuSqrtf(dx * dx + dy * dy + dz * dz) - (radius + w->radius);
        if ((dist < 0.0f) | (flat < 0.0f)) {
            if (work->hitFunc != NULL && work->hitFunc(obj, other) == 1) {
                continue;
            }
            if (w->unk52 == 7) {
                if (work->noHitTimer == 0) {
                    if (!(work->flags & 0x200)) {
                        flat = MgDirDot(sindf(work->angle), cosdf(work->angle), dx, dz);
                        if (work->flags & 0x10) {
                            MgPlayerThrow(obj, MgSpeedWalk);
                        }
                        if (flat > 0.0f) {
                            MgPlayerMotionSet(obj, 9);
                            work->speed = -MgSpeedMax;
                        } else {
                            MgPlayerMotionSet(obj, 0xA);
                            work->speed = MgSpeedMax;
                        }
                        work->velY = -MgJumpSpeed * 0.7f;
                        work->noHitTimer = 0x69;
                        MgPlayerEffectPlay(obj, 5, other->trans.x, y, other->trans.z, 0.0f, atan2df(dx, dz) + 180.0f);
                        MgPlayerSePlay(work, 8);
                        omVibrate(work->player, 0x14, 0, 0x14);
                    }
                } else {
                    mgBlinkHoldCnt++;
                }
            } else if (w->flags & 0x20) {
                if (!(w->flags & 0x10)) {
                    dist = HuSqrtf(dx * dx + dy * dy + dz * dz) - (w->radius + work->radius);
                    if (dist < 0.0f) {
                        if (w->velY < 1000.0f) {
                            w->velY = -MgJumpSpeed * 0.6f;
                            if (MgDirDot(sindf(w->angle), cosdf(w->angle), dx, dz) < 0.0f) {
                                w->speed = -MgSpeedSlow;
                            } else {
                                w->speed = MgSpeedSlow;
                            }
                        } else if (w->speed == MgSpeedStop) {
                            if (work->velY != 1000.0f) {
                                MgPlayerStumble(obj, dx, dz);
                                MgPlayerSePlay2(work, 9);
                            } else {
                                if ((dx == 0.0f) & (dz == 0.0f)) {
                                    dx = sindf(work->angle);
                                    dz = cosdf(work->angle);
                                }
                                MgPlayerPushAdd(dx, dz, dist);
                            }
                        } else {
                            w->speed = -w->speed;
                        }
                    }
                }
            } else if (work->noHitTimer != 0) {
                mgBlinkHoldCnt++;
            } else {
                MgItemGet(obj, other);
            }
        }
    }
    y += work->radius;
    if (work->flags & 0x400) {
        return 0;
    }
    for (i = 0; i < MgPlayerNum; i++) {
        other = MgPlayerObjs[i];
        w = other->data;
        if (work == w) {
            continue;
        }
        dx = other->trans.x - (x + MgPushX);
        dy = other->trans.y + w->radius - y;
        dz = other->trans.z - (z + MgPushZ);
        if (w->flags & 0x400) {
            continue;
        }
        dist = HuSqrtf(dx * dx + dz * dz) - (work->radius + w->radius) * 0.6f;
        flat = HuSqrtf(dx * dx + dy * dy + dz * dz) - (w->radius + work->radius);
        if (((dist < 0.0f) | (flat < 0.0f)) && work->velY != 1000.0f && !(work->flags & 0x8000)) {
            if (y - (w->height + w->radius) <= other->trans.y && other->trans.y <= y - work->radius + work->height) {
                if (!(w->flags & 7) && work->noHitTimer == 0 && w->noHitTimer == 0) {
                    if (w->velY != 1000.0f) {
                        if (work->stateBits & 0x200) {
                            if (dist < 0.0f && dy < -work->height * 0.5f) {
                                MgPlayerEffectPlay(obj, 7, x, y, z, 0.0f, 0.0f);
                                if (!(w->flags & 0x200)) {
                                    MgPlayerSquashStart(other, 1);
                                    MgPlayerMotionSet(other, 0x1E);
                                    if (w->flags & 0x10) {
                                        MgPlayerThrow(other, MgSpeedSlow);
                                    }
                                }
                                w->velY = work->velY;
                                w->speed = MgSpeedStop;
                                MgPlayerStumble(obj, dx, dz);
                                MgPlayerSePlay2(work, 9);
                            } else {
                                if (MgKnockbackF == 1) {
                                    MgPlayerKnockbackPair(obj, other);
                                } else {
                                    MgPlayerPushAdd(dx, dz, HuSqrtf(dx * dx + dz * dz) - (w->radius + work->radius));
                                }
                                return 0;
                            }
                        } else {
                            if (dist < 0.0f && dy < -work->height * 0.2) {
                                if (!(w->flags & 0x200)) {
                                    MgPlayerEffectPlay(obj, 6, x, y, z, -90.0f, 0.0f);
                                    if (w->flags & 0x10) {
                                        MgPlayerThrow(other, MgSpeedSlow);
                                    }
                                }
                                if (w->velY < 0.0f) {
                                    w->velY = 0.0f;
                                }
                                w->speed = MgSpeedStop;
                                MgPlayerStumble(obj, dx, dz);
                                MgPlayerSePlay2(work, 9);
                            } else {
                                if (MgKnockbackF == 1) {
                                    MgPlayerKnockbackPair(obj, other);
                                } else {
                                    MgPlayerPushAdd(dx, dz, HuSqrtf(dx * dx + dz * dz) - (w->radius + work->radius));
                                }
                                return 0;
                            }
                        }
                        omVibrate(work->player, 2, 3, 10);
                        omVibrate(w->player, 2, 3, 10);
                        return 2;
                    } else {
                        if ((dist < 0.0f) & (dy < 0.0f)) {
                            if (!(w->flags & 0x200)) {
                                if (work->stateBits & 0x200) {
                                    MgPlayerSquashStart(other, 1);
                                    MgPlayerMotionSet(other, 0);
                                    MgPlayerEffectPlay(obj, 7, x, y, z, 0.0f, 0.0f);
                                } else {
                                    MgPlayerEffectPlay(obj, 6, x, y, z, -90.0f, 0.0f);
                                    MgPlayerSquashStart(other, 2);
                                }
                                if (w->flags & 0x10) {
                                    MgPlayerThrow(other, MgSpeedSlow);
                                }
                            }
                            MgPlayerStumble(obj, dx, dz);
                            MgPlayerSePlay2(work, 9);
                            omVibrate(work->player, 2, 3, 10);
                            omVibrate(w->player, 0x14, 0, 0x14);
                            return 2;
                        }
                        MgPlayerStumble(obj, dx, dz);
                        work->velY = -MgJumpSpeed * 0.6f;
                        work->speed = work->speed * 0.5;
                        MgPlayerSePlay2(work, 9);
                        omVibrate(work->player, 2, 3, 10);
                        omVibrate(w->player, 0x14, 0, 0x14);
                    }
                } else if (work->velY != 1000.0f && w->velY != 1000.0f) {
                    if (work->noHitTimer != 0 || w->noHitTimer != 0) {
                        if (MgKnockbackF == 1) {
                            MgPlayerKnockbackPair(obj, other);
                            omVibrate(work->player, 2, 3, 10);
                            return 0;
                        }
                        MgPlayerPushAdd(dx, dz, flat);
                        return 0;
                    }
                } else {
                    if (work->stateBits & 0x200) {
                        MgPlayerEffectPlay(obj, 7, x, y, z, 0.0f, 0.0f);
                    } else {
                        MgPlayerEffectPlay(obj, 6, x, y, z, -90.0f, 0.0f);
                    }
                    omVibrate(work->player, 2, 3, 10);
                    MgPlayerStumble(obj, dx, dz);
                    MgPlayerSePlay2(work, 9);
                }
            } else if (flat < 0.0f) {
                if (MgKnockbackF == 1) {
                    MgPlayerKnockbackPair(obj, other);
                } else {
                    MgPlayerPushAdd(dx, dz, flat);
                }
            }
        } else {
            dist = HuSqrtf(dx * dx + dy * dy + dz * dz) - (w->radius + work->radius);
            if (dist < 0.0f) {
                if (w->velY != 1000.0f) {
                    if (work->velY == 1000.0f) {
                        continue;
                    }
                    MgPlayerPushAdd(dx, dz, dist);
                    work->unk54 = i;
                } else {
                    MgPlayerPushAdd(dx, dz, dist);
                    work->unk54 = i;
                }
            }
        }
    }
    return 0;
}

double fabs(double);

// If this frame's push is longer than the player's radius, replaces it with a step backward at the
// player's speed, probably so that no one is pushed through a wall.
void MgPlayerPushFace(omObjData *obj) {
    MinigamePhysDebugWork *work = obj->data;
    f32 max = work->radius;
    f32 rot;

    if (HuSqrtf(MgPushX * MgPushX + MgPushZ * MgPushZ) > max || fabs(MgPushX) > max || fabs(MgPushZ) > max) {
        rot = work->rot;
        MgPushX = -sindf(rot) * work->speed;
        MgPushZ = -cosdf(rot) * work->speed;
    }
}

// Adapter that calls MgFaceInsideCheckXZ with reordered arguments (best guess).
void MgFaceCallInsideCheck(s32 unused, s32 indices, s32 verts, s32 pos) {
    MgFaceInsideCheckXZ((Vec *)pos, (s16 *)(indices - 2), (MinigameVtx16 *)verts);
}

s32 ColTriangleNearest(Vec *, Vec *, f32, Vec *);
s32 ColQuadNearest(Vec *, Vec *, f32, Vec *);
void HuVecFaceNormal(MinigameVtx16 *, MinigameVtx16 *, MinigameVtx16 *, Vec *);
s32 MgTriSideCheck(Vec *, s16 *, MinigameVtx16 *);
void MgPlayerPushAdd(f32 x, f32 z, f32 speed);
void MgWallPosSet(f32 x, f32 y, f32 z);

// Sphere against the walls of a mesh.
s32 MgMeshWallCollide(omObjData *obj, s16 *indices, MinigameVtx16 *verts, MinigameSphere *ball) {
    MinigameSphere start;
    MinigameSphere center;
    Vec hit;
    Vec quad[4];
    Vec tri[3];
    Vec dir;
    s16 *face;
    f32 dx;
    f32 dz;
    f32 speed;
    s32 side;
    s32 result;

    center.pos.x = start.pos.x = ball->pos.x + MgPushX;
    center.pos.y = start.pos.y = ball->pos.y;
    center.pos.z = start.pos.z = ball->pos.z + MgPushZ;
    start.radius = ball->radius;
    face = indices - 1;
    side = MgSphereFaceHitSide(&start, face);
    if (side == 0) {
        return 0;
    }
    if (((u16)*face >> 14) + 2 == 4) {
        quad[0].x = verts[indices[0]].x;
        quad[0].y = verts[indices[0]].y;
        quad[0].z = verts[indices[0]].z;
        quad[1].x = verts[indices[1]].x;
        quad[1].y = verts[indices[1]].y;
        quad[1].z = verts[indices[1]].z;
        quad[2].x = verts[indices[2]].x;
        quad[2].y = verts[indices[2]].y;
        quad[2].z = verts[indices[2]].z;
        quad[3].x = verts[indices[3]].x;
        quad[3].y = verts[indices[3]].y;
        quad[3].z = verts[indices[3]].z;
        result = ColQuadNearest(quad, &center.pos, start.radius, &hit);
    } else {
        tri[0].x = verts[indices[0]].x;
        tri[0].y = verts[indices[0]].y;
        tri[0].z = verts[indices[0]].z;
        tri[1].x = verts[indices[1]].x;
        tri[1].y = verts[indices[1]].y;
        tri[1].z = verts[indices[1]].z;
        tri[2].x = verts[indices[2]].x;
        tri[2].y = verts[indices[2]].y;
        tri[2].z = verts[indices[2]].z;
        result = ColTriangleNearest(tri, &center.pos, start.radius, &hit);
    }
    if (result == 1) {
        MgWallPosSet(hit.x, hit.y, hit.z);
        HuVecFaceNormal(&verts[indices[0]], &verts[indices[1]], &verts[indices[2]], &MgWallNormals[MgWallHitNum]);
        MgWallHitNum++;
        dx = hit.x - center.pos.x;
        dz = hit.z - center.pos.z;
        speed = start.radius - HuSqrtf(dx * dx + dz * dz);
        if (side > 0) {
            if (MgTriSideCheck(&MgPlayerPrevPos, indices - 1, verts) < 0) {
                dir.x = MgPlayerPrevPos.x - center.pos.x;
                dir.y = MgPlayerPrevPos.y - center.pos.y;
                dir.z = MgPlayerPrevPos.z - center.pos.z;
                HuVecNormalizeCheck(&dir);
                if (MgFaceInsideCheck(&center.pos, indices - 1, verts, &dir) == result) {
                    speed = HuSqrtf(dx * dx + dz * dz) + start.radius;
                }
            } else {
                speed = 0.0f;
            }
        }
        MgPlayerPushAdd(-dx, -dz, speed);
    }
    return result;
}

s32 ColTriangleNearest(Vec *, Vec *, f32, Vec *);
s32 ColQuadNearest(Vec *, Vec *, f32, Vec *);
void HuVecFaceNormal(MinigameVtx16 *, MinigameVtx16 *, MinigameVtx16 *, Vec *);
s32 MgTriSideCheck(Vec *, s16 *, MinigameVtx16 *);
void MgPlayerPushAdd(f32 x, f32 z, f32 speed);
void MgWallPosSet(f32 x, f32 y, f32 z);

extern f32 MgObjMtx[];
extern f32 MgObjMtxInv[];
void MgMtxMultVec(f32 *, MinigameE048CEntry *);

// Same, for a mesh with a transform.
s32 MgMeshWallCollideMtx(omObjData *obj, s16 *indices, MinigameVtx16 *verts, MinigameSphere *path) {
    MinigameSphere start;
    MinigameSphere center;
    Vec hit;
    Vec quad[4];
    Vec tri[3];
    Vec dir;
    s16 *face;
    f32 dx;
    f32 dz;
    f32 speed;
    s32 side;
    s32 result;

    center.pos.x = start.pos.x = path->pos.x + MgPushX;
    center.pos.y = start.pos.y = path->pos.y;
    center.pos.z = start.pos.z = path->pos.z + MgPushZ;
    start.radius = center.radius = path->radius;
    face = indices - 1;
    side = MgSphereFaceHitSide(&start, face);
    if (side == 0) {
        return 0;
    }
    if (((u16)*face >> 14) + 2 == 4) {
        quad[0].x = verts[indices[0]].x;
        quad[0].y = verts[indices[0]].y;
        quad[0].z = verts[indices[0]].z;
        quad[1].x = verts[indices[1]].x;
        quad[1].y = verts[indices[1]].y;
        quad[1].z = verts[indices[1]].z;
        quad[2].x = verts[indices[2]].x;
        quad[2].y = verts[indices[2]].y;
        quad[2].z = verts[indices[2]].z;
        quad[3].x = verts[indices[3]].x;
        quad[3].y = verts[indices[3]].y;
        quad[3].z = verts[indices[3]].z;
        result = ColQuadNearest(quad, &center.pos, start.radius, &hit);
    } else {
        tri[0].x = verts[indices[0]].x;
        tri[0].y = verts[indices[0]].y;
        tri[0].z = verts[indices[0]].z;
        tri[1].x = verts[indices[1]].x;
        tri[1].y = verts[indices[1]].y;
        tri[1].z = verts[indices[1]].z;
        tri[2].x = verts[indices[2]].x;
        tri[2].y = verts[indices[2]].y;
        tri[2].z = verts[indices[2]].z;
        result = ColTriangleNearest(tri, &center.pos, start.radius, &hit);
    }
    if (result == 1) {
        center.pos.x = path[1].pos.x + MgPushX;
        center.pos.y = path[1].pos.y;
        center.pos.z = path[1].pos.z + MgPushZ;
        MgMtxMultVec(MgObjMtx, &hit);
        MgWallPosSet(hit.x, hit.y, hit.z);
        HuVecFaceNormal(&verts[indices[0]], &verts[indices[1]], &verts[indices[2]], &MgWallNormals[MgWallHitNum]);
        MgWallHitNum++;
        dx = hit.x - center.pos.x;
        dz = hit.z - center.pos.z;
        speed = start.radius - HuSqrtf(dx * dx + dz * dz);
        if (side > 0) {
            start.pos.x = MgPlayerPrevPos.x;
            start.pos.y = MgPlayerPrevPos.y;
            start.pos.z = MgPlayerPrevPos.z;
            MgMtxMultVec(MgObjMtxInv, &start.pos);
            if (MgTriSideCheck(&start.pos, indices - 1, verts) < 0) {
                dir.x = start.pos.x - center.pos.x;
                dir.y = start.pos.y - center.pos.y;
                dir.z = start.pos.z - center.pos.z;
                HuVecNormalizeCheck(&dir);
                if (MgFaceInsideCheck(&center.pos, indices - 1, verts, &dir) == result) {
                    speed = HuSqrtf(dx * dx + dz * dz) + start.radius;
                }
            } else {
                speed = 0.0f;
            }
        }
        if (speed >= 0.0f) {
            MgPlayerPushAdd(-dx, -dz, speed);
        }
    }
    return result;
}

typedef struct MinigameBoxWork {
    /* 0x00 */ char unk00[0x14];
    /* 0x14 */ f32 top;
    /* 0x18 */ char unk18[0x80];
    /* 0x98 */ f32 height;
    /* 0x9C */ f32 radius;
    /* 0xA0 */ f32 x0;
    /* 0xA4 */ f32 z0;
    /* 0xA8 */ f32 x1;
    /* 0xAC */ f32 z1;
} MinigameBoxWork;

extern f32 MgObjMtx[];
void MgWallPosSet(f32 x, f32 y, f32 z);
void MgWallNormalSet(f32 x, f32 y, f32 z);
void MgPlayerPushAdd(f32 x, f32 z, f32 speed);
void MgMtxMultVec(f32 *, MinigameE048CEntry *);

// Collides with a box-shaped object.
void MgBoxCollide(omObjData *obj, f32 *pos, f32 *world) {
    s32 i = MgWallHitNum;
    MinigameBoxWork *work = obj->data;
    f32 x = work->x0 + pos[3];
    f32 z = work->z0 + pos[3];
    f32 minX = work->x1 - pos[3];
    f32 minZ = work->z1 - pos[3];
    f32 half;

    if (pos[0] <= x) {
        MgWallPosSet(work->x0, pos[1], pos[2]);
        MgWallNormalSet(1.0f, 0.0f, 0.0f);
        MgWallHitNum++;
    }
    if (pos[0] >= minX) {
        MgWallPosSet(work->x1, pos[1], pos[2]);
        MgWallNormalSet(-1.0f, 0.0f, 0.0f);
        MgWallHitNum++;
    }
    if (pos[2] <= z) {
        MgWallPosSet(pos[0], pos[1], work->z0);
        MgWallNormalSet(0.0f, 0.0f, 1.0f);
        MgWallHitNum++;
    }
    if (pos[2] >= minZ) {
        MgWallPosSet(pos[0], pos[1], work->z1);
        MgWallNormalSet(0.0f, 0.0f, -1.0f);
        MgWallHitNum++;
    }
    if (i == MgWallHitNum) {
        half = pos[3] * 0.5f;
        if (pos[0] <= x - half) {
            MgWallPosSet(work->x0, pos[1], pos[2]);
            MgWallNormalSet(1.0f, 0.0f, 0.0f);
            MgWallHitNum++;
        }
        if (pos[0] >= minX + half) {
            MgWallPosSet(work->x1, pos[1], pos[2]);
            MgWallNormalSet(-1.0f, 0.0f, 0.0f);
            MgWallHitNum++;
        }
        if (pos[2] <= z - half) {
            MgWallPosSet(pos[0], pos[1], work->z0);
            MgWallNormalSet(0.0f, 0.0f, 1.0f);
            MgWallHitNum++;
        }
        if (pos[2] >= minZ + half) {
            MgWallPosSet(pos[0], pos[1], work->z1);
            MgWallNormalSet(0.0f, 0.0f, -1.0f);
            MgWallHitNum++;
        }
    }
    for (; i < MgWallHitNum; i++) {
        x = MgWallHitPos[i].x - pos[0];
        z = MgWallHitPos[i].z - pos[2];
        MgPlayerPushAdd(-x, -z, pos[3] - HuSqrtf(x * x + z * z));
        if (obj->trans.x != 0.0f || obj->trans.y != 0.0f || obj->trans.z != 0.0f || obj->rot.x != 0.0f || obj->rot.y != 0.0f || obj->rot.z != 0.0f) {
            MgMtxMultVec(MgObjMtx, &MgWallHitPos[i]);
        }
    }
}

// Keeps a player inside a round area.
void MgCircleInCollide(omObjData *obj, f32 *pos) {
    MinigameBoxWork *work = obj->data;
    f32 x = pos[0];
    f32 z = pos[2];
    f32 depth = work->radius - (HuSqrtf(x * x + z * z) + pos[3]);
    Vec dir;

    if (depth <= 0.0f) {
        MgPlayerPushAdd(x, z, depth);
        dir.x = x;
        dir.y = 0.0f;
        dir.z = z;
        HuVecNormalizeCheck(&dir);
        MgWallPosSet(pos[0] * dir.x, pos[1], pos[2] * dir.z);
        MgWallNormalSet(-pos[0], 0.0f, -pos[2]);
        MgWallHitNum++;
    }
}

// Collides with a cylinder from outside.
void MgCylinderCollide(omObjData *obj, f32 *pos, f32 half) {
    MinigameBoxWork *work = obj->data;
    f32 x = pos[0];
    f32 z = pos[2];
    f32 depth;
    Vec dir;

    if (pos[1] < half + work->top && work->top - work->height - half < pos[1]) {
        depth = HuSqrtf(x * x + z * z) - work->radius;
        if (depth >= 0.0f && depth <= pos[3]) {
            MgPlayerPushAdd(x, z, pos[3] - depth);
            dir.x = x;
            dir.y = 0.0f;
            dir.z = z;
            HuVecNormalizeCheck(&dir);
            MgWallPosSet(-pos[0] * dir.x, pos[1], -pos[2] * dir.z);
            MgWallNormalSet(pos[0], 0.0f, pos[2]);
            MgWallHitNum++;
        }
    }
}

// Tests a sphere against the four corners of a box, seen from above. Returns 0 and records a wall
// hit if it touches one, 1 if not. The sides are not tested.
s32 MgBoxCornerCheck(f32 *pos, MinigameBoxWork *work) {
    f32 x = pos[0];
    f32 y = pos[1];
    f32 z = pos[2];
    f32 dx;
    f32 dz;

    if (x <= work->x0) {
        dx = work->x0 - x;
        if (z <= work->z0) {
            dz = work->z0 - z;
            if (HuSqrtf(dx * dx + dz * dz) - pos[3] < 0.0f) {
                MgWallPosSet(work->x0, y, work->z0);
                MgWallNormalSet(x - work->x0, 0.0f, z - work->z0);
                MgWallHitNum++;
                return 0;
            }
        } else if (z >= work->z1) {
            dz = work->z1 - z;
            if (HuSqrtf(dx * dx + dz * dz) - pos[3] < 0.0f) {
                MgWallPosSet(work->x0, y, work->z1);
                MgWallNormalSet(x - work->x0, 0.0f, z - work->z1);
                MgWallHitNum++;
                return 0;
            }
        }
    } else if (pos[0] >= work->x1) {
        dx = work->x1 - x;
        if (z <= work->z0) {
            dz = work->z0 - z;
            if (HuSqrtf(dx * dx + dz * dz) - pos[3] < 0.0f) {
                MgWallPosSet(work->x1, y, work->z0);
                MgWallNormalSet(x - work->x1, 0.0f, z - work->z0);
                MgWallHitNum++;
                return 0;
            }
        } else if (z >= work->z1) {
            dz = work->z1 - z;
            if (HuSqrtf(dx * dx + dz * dz) - pos[3] < 0.0f) {
                MgWallPosSet(work->x1, y, work->z1);
                MgWallNormalSet(x - work->x1, 0.0f, z - work->z1);
                MgWallHitNum++;
                return 0;
            }
        }
    }
    return 1;
}

extern f32 MgObjMtx[];
void MgWallPosSet(f32 x, f32 y, f32 z);
void MgWallNormalSet(f32 x, f32 y, f32 z);
void MgPlayerPushAdd(f32 x, f32 z, f32 speed);
void MgMtxMultVec(f32 *, MinigameE048CEntry *);
s32 MgBoxCornerCheck(f32 *, MinigameBoxWork *);

// Pushes a player out of a box's sides.
void MgBoxWallCollide(omObjData *obj, f32 *pos, f32 *world, f32 height) {
    s32 i = MgWallHitNum;
    MinigameBoxWork *work = obj->data;
    f32 x = pos[0];
    f32 z = pos[2];
    f32 minX;
    f32 minZ;
    f32 maxX;
    f32 maxZ;
    f32 edgeX;
    f32 edgeZ;

    if (pos[1] < height + work->top && work->top - work->height - height < pos[1]) {
        minX = work->x0 - pos[3];
        minZ = work->z0 - pos[3];
        maxX = work->x1 + pos[3];
        maxZ = work->z1 + pos[3];
        if ((minX <= x && x < maxX) && (minZ < z && z < maxZ)) {
            if (MgBoxCornerCheck(pos, work) == 1) {
                if (minX <= x && x <= work->x0) {
                    if (work->z0 <= pos[2] && pos[2] <= work->z1) {
                        edgeX = work->x0;
                        if (edgeX == pos[0]) {
                            edgeX += 1.0f;
                        }
                        MgWallPosSet(edgeX, pos[1], pos[2]);
                        MgWallNormalSet(-1.0f, 0.0f, 0.0f);
                        MgWallHitNum++;
                    }
                } else if (x <= maxX && x >= work->x1) {
                    if (work->z0 <= pos[2] && pos[2] <= work->z1) {
                        edgeX = work->x1;
                        if (edgeX == pos[0]) {
                            edgeX -= 1.0f;
                        }
                        MgWallPosSet(edgeX, pos[1], pos[2]);
                        MgWallNormalSet(1.0f, 0.0f, 0.0f);
                        MgWallHitNum++;
                    }
                } else if (minZ <= z && z <= work->z0) {
                    if (work->x0 <= pos[0] && pos[0] <= work->x1) {
                        edgeZ = work->z0;
                        if (edgeZ == pos[2]) {
                            edgeZ += 1.0f;
                        }
                        MgWallPosSet(pos[0], pos[1], edgeZ);
                        MgWallNormalSet(0.0f, 0.0f, -1.0f);
                        MgWallHitNum++;
                    }
                } else if (z <= maxZ && z >= work->z1) {
                    if (work->x0 <= pos[0] && pos[0] <= work->x1) {
                        edgeZ = work->z1;
                        if (edgeZ == pos[2]) {
                            edgeZ -= 1.0f;
                        }
                        MgWallPosSet(pos[0], pos[1], edgeZ);
                        MgWallNormalSet(0.0f, 0.0f, 1.0f);
                        MgWallHitNum++;
                    }
                }
            }
            for (; i < MgWallHitNum; i++) {
                if (obj->trans.x != 0.0f || obj->trans.y != 0.0f || obj->trans.z != 0.0f || obj->rot.x != 0.0f || obj->rot.y != 0.0f || obj->rot.z != 0.0f) {
                    MgMtxMultVec(MgObjMtx, &MgWallHitPos[i]);
                }
                minX = MgWallHitPos[i].x - world[0];
                minZ = MgWallHitPos[i].z - world[2];
                MgPlayerPushAdd(minX, minZ, HuSqrtf(minX * minX + minZ * minZ) - pos[3]);
            }
        }
    }
}

// Bounces a player off a wall hit at speed (best guess).
void MgPlayerBump(omObjData *obj, Vec *pos, f32 speed) {
    MinigamePhysWork *work;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 vx;
    f32 vz;
    f32 power;
    f32 cur;
    f32 limit;
    f32 rate;
    s32 i;

    if (MgWallHitNum != 0) {
        work = obj->data;
        if (work->unk52 == 0) {
            cur = work->speed;
            rate = work->speedScale;
            if (work->flags & 6) {
                power = cur * 0.6f * rate;
            } else {
                power = cur * rate;
            }
        } else {
            power = work->speed;
        }
        if (work->velY != 1000.0f) {
            power *= work->airSpeedScale;
        }
        for (i = 0; i < MgWallHitNum; i++) {
            dx = MgWallHitPos[i].x - pos->x;
            dy = MgWallHitPos[i].y - pos->y;
            dz = MgWallHitPos[i].z - pos->z;
            HuSqrtf(dx * dx + dy * dy + dz * dz);
            vx = sindf(work->angle) * power + MgPushX;
            vz = cosdf(work->angle) * power + MgPushZ;
            if (MgDirDot(vx, vz, dx, dz) > 0.9f && work->velY != 1000.0f && work->speed > MgSpeedRun) {
                limit = work->speed;
                if (work->flags & 6) {
                    limit *= 0.6f;
                }
                limit *= work->airSpeedScale * work->speedScale * 0.98f;
                if (HuSqrtf(MgPushX * MgPushX + MgPushZ * MgPushZ) < limit) {
                    if (work->flags & 8) {
                        work->speed = -MgSpeedMax;
                    } else {
                        work->speed = -MgSpeedSlow;
                    }
                    MgPlayerMotionSet(obj, 0x1E);
                    MgPlayerSePlay(work, 7);
                    omVibrate(work->player, 5, 0, 5);
                    return;
                }
            }
            if (speed != 0.0f) {
                work->speed = speed;
                MgPlayerSePlay(work, 7);
                omVibrate(work->player, 2, 3, 10);
                return;
            }
        }
    }
}

extern s8 MgWallHitAttr;
void MgCircleInCollide(omObjData *, f32 *);
void MgCylinderCollide(omObjData *, f32 *, f32);
s32 MgMeshWallCollide(omObjData *, s16 *, MinigameVtx16 *, MinigameSphere *);
s32 MgMeshWallCollideMtx(omObjData *, s16 *, MinigameVtx16 *, MinigameSphere *);
s32 MgWallBumpCheck(s32);
s32 MgAreaCheckMargin(HmfObjData *, f32 *, f32);

// Runs all wall, box and cylinder collision for a player.
s8 MgPlayerWallCheck(omObjData *obj, f32 *pos, f32 speed) {
    f32 center[4];
    f32 local[4];
    f32 world[3];
    MinigamePhysWork *work = obj->data;
    MinigameFloorWork *wall;
    omObjData *target;
    s16 count;
    s16 i;

    center[0] = pos[0];
    center[1] = work->height / 2.0f + pos[1];
    center[2] = pos[2];
    center[3] = pos[3];
    MgWallHitAttr = -1;
    MgWallHitNum = 0;
    count = 0;
    if (!(work->hitFlags[MgStageObjNo] & 1)) {
        target = MgFloorObjs[MgStageObjNo];
        wall = target->data;
        if (wall->flags & 8) {
            center[0] += MgPushX;
            center[1] += MgPushZ;
            MgBoxCollide(target, center, center);
        } else if (wall->flags & 0x10) {
            center[0] += MgPushX;
            center[1] += MgPushZ;
            MgBoxWallCollide(target, center, center, work->height / 2.0f);
        } else if (wall->flags & 0x20) {
            center[0] += MgPushX;
            center[1] += MgPushZ;
            MgCircleInCollide(target, center);
        } else if (wall->flags & 0x40) {
            center[0] += MgPushX;
            center[1] += MgPushZ;
            MgCylinderCollide(target, center, work->height / 2.0f);
        } else if (!(wall->flags & 2)) {
            Hu3DGridHitCheck(MgFloorObjs[MgStageObjNo]->model[0], MgFaceList, MgMeshWallCollide, center);
        }
        if (count != MgWallHitNum) {
            MgWallHitAttr = wall->attr;
        }
    }
    for (i = 0; i < MgFloorObjNum; i++) {
        target = MgFloorObjs[i];
        wall = target->data;
        if (i == MgStageObjNo || (wall->flags & 2) || (work->hitFlags[i] & 1)) {
            continue;
        }
        count = MgWallHitNum;
        local[0] = world[0] = pos[0];
        local[1] = world[1] = work->height / 2.0f + pos[1];
        local[2] = world[2] = pos[2];
        local[3] = center[3] = pos[3];
        MgObjMtxInvGet(MgObjMtx, MgObjMtxInv, local, target);
        if ((wall->flags & 4) && !MgAreaCheckMargin(HmfModelData[target->model[0]].hmf->unk60, local, work->radius)) {
            continue;
        }
        if (wall->flags & 8) {
            local[0] += MgPushX;
            local[1] += MgPushZ;
            MgBoxCollide(target, local, world);
        } else if (wall->flags & 0x10) {
            local[0] += MgPushX;
            local[1] += MgPushZ;
            MgBoxWallCollide(target, local, world, work->height / 2.0f);
        } else if (wall->flags & 0x20) {
            local[0] += MgPushX;
            local[1] += MgPushZ;
            MgCircleInCollide(target, local);
        } else if (wall->flags & 0x40) {
            local[0] += MgPushX;
            local[1] += MgPushZ;
            MgCylinderCollide(target, local, work->height / 2.0f);
        } else {
            Hu3DGridHitCheck(MgFloorObjs[i]->model[0], MgFaceList, MgMeshWallCollideMtx, local);
        }
        if (count != MgWallHitNum) {
            MgWallHitAttr = wall->attr;
            MgMtxRotVec(MgObjMtx, &MgWallNormals[MgWallHitNum - 1]);
        }
    }
    center[0] = pos[0] + MgPushX;
    center[1] = work->height / 2.0f + pos[1];
    center[2] = pos[2] + MgPushZ;
    center[3] = pos[3];
    if (MgWallBumpCheck(MgWallHitAttr) == 1) {
        MgPlayerBump(obj, (Vec *)center, speed);
    }
    return MgWallHitAttr;
}

// Tilts a fast-moving player to the floor normal.
void MgPlayerTiltUpdate(omObjData *obj, Vec *normal) {
    MinigamePhysDebugWork *work = obj->data;
    f32 angleX;
    f32 angleZ;
    f32 tiltX;
    f32 tiltZ;

    if (work->speed > MgSpeedRun) {
        angleX = -(atan2df(normal->y, normal->z) - 90.0f);
        angleZ = atan2df(normal->y, normal->x) - 90.0f;
        tiltX = work->tiltX;
        tiltZ = work->tiltZ;
        if (tiltX < angleX) {
            work->tiltX += 4.0f;
            if (work->tiltX > angleX) {
                work->tiltX = angleX;
            }
        } else if (tiltX > angleX) {
            work->tiltX -= 4.0f;
            if (work->tiltX < angleX) {
                work->tiltX = angleX;
            }
        }
        if (tiltZ < angleZ) {
            work->tiltZ += 4.0f;
            if (work->tiltZ > angleZ) {
                work->tiltZ = angleZ;
            }
        } else if (tiltZ > angleZ) {
            work->tiltZ -= 4.0f;
            if (work->tiltZ < angleZ) {
                work->tiltZ = angleZ;
            }
        }
    } else {
        if (fabs(work->tiltX) > 2.0) {
            obj->rot.x = work->tiltX = work->tiltX * 0.3;
        }
        if (fabs(work->tiltZ) > 2.0) {
            obj->rot.z = work->tiltZ = work->tiltZ * 0.3;
        }
    }
    obj->rot.x = work->tiltX;
    obj->rot.z = work->tiltZ;
}

// Remembers the position at the start of the frame.
void MgPlayerPosSave(omObjData *obj) {
    MgPlayerPrevPos.x = obj->trans.x;
    MgPlayerPrevPos.y = obj->trans.y;
    MgPlayerPrevPos.z = obj->trans.z;
}

extern u16 mgBlinkHoldCnt;
extern s8 HuPadStkX[];
extern s8 HuPadStkY[];
extern f32 MgSpeedStop;
extern f32 MgFallTimeMax;
f32 HuAngleWrap(f32);
void HuMtxRotXYZF(f32 *, f32, f32, f32);
f32 MgPlayerSpeedStepGet(f32);
void MgPlayerSink(omObjData *, f32, f32, f32);
void MgObjTransSet(omObjData *, f32, f32, f32);
void MgPlayerSePlay2(MinigamePhysWork *, s32);
s32 MgStickSmooth(omObjData *, s16, s16);
void MgStickClamp(s16 *, s16 *);
void MgStickSmoothReset(omObjData *);
s16 MgStickRotateGet(s16, s16, s8, s8);
f32 MgDirDot(f32, f32, f32, f32);
void MgPlayerButtonA(omObjData *, MinigamePhysWork *);
void MgPlayerButtonB(omObjData *, MinigamePhysWork *);
void MgPlayerStickAction(omObjData *, MinigamePhysWork *, MinigameSurfaceWork *, s16, s16);
void MgPlayerHipDrop(omObjData *, MinigamePhysWork *);
void MgPlayerStomped(omObjData *, MinigamePhysWork *, MinigameSurfaceWork *, f32, f32, f32);
void MgPlayerLand(omObjData *, MinigamePhysWork *, MinigameSurfaceWork *, f32, f32, f32);
void MgPlayerAirAttack(omObjData *, MinigamePhysWork *);
void MgPlayerPunchHitCall(omObjData *, f32, f32, f32);
void MgPlayerActionUpdateCall(omObjData *, s32, f32, f32, f32);
void MgPlayerSwingDownUpdate(omObjData *, f32, f32, f32);
void MgPlayerSwingRoundUpdate(omObjData *, f32, f32, f32);
s32 MgPlayerStateGet(omObjData *);
void MgPlayerEffectPlay(omObjData *, u8, f32, f32, f32, f32, f32);
void MgPlayerMotionUpdate(omObjData *);
void MgPlayerSquashUpdate(omObjData *);
u8 MgFlowStateGet(void);

// Distance fallen this frame, for a fall time clamped to D_800EB774
#define FALL_STEP(t) ((t) * (t) * (work->velY >= 0.0f ? -35.0f : 35.0f))
#define STICK_MOVED (abs(stickX) >= 9 || abs(stickY) >= 9)

// The per-frame player update: read pad or CPU input, move, act and collide.
void MgPlayerMain(omObjData *obj) {
    s16 stickX;
    s16 stickY;
    f32 x;
    f32 y;
    f32 z;
    MinigamePhysWork *work = obj->data;
    s8 pad = work->padNo;
    f32 speed = 0.0f;
    f32 startFall;
    f32 newY;
    f32 fxX;
    f32 fxZ;
    f32 angle;
    s16 model;
    u16 buttons;
    u16 held;
    s32 flags;
    s32 state;
    omObjData *other;
    MinigameSurfaceWork *floor;

    x = obj->trans.x;
    y = obj->trans.y;
    z = obj->trans.z;
    MgPlayerPosSave(obj);
    model = obj->model[0];
    startFall = work->velY;
    MgPushZ = 0.0f;
    MgPushX = 0.0f;
    mgBlinkHoldCnt = 0;
    MgWallHitAttr = work->wallAttr = -1;
    if (work->startFunc != NULL) {
        work->startFunc(obj);
    }
    if (MgFlowStateGet() == 2 && pad >= 0 && !(work->flags & 1)) {
        stickX = HuPadStkX[pad];
        stickY = HuPadStkY[pad];
        if (stickX > 60) {
            stickX = 60;
        }
        if (stickY > 60) {
            stickY = 60;
        }
        if (stickX < -60) {
            stickX = -60;
        }
        if (stickY < -60) {
            stickY = -60;
        }
        MgStickClamp(&stickX, &stickY);
        if (!(work->flags & 6)) {
            buttons = HuPadBtnDown[pad];
            held = HuPadBtn[pad];
        } else {
            held = 0;
            buttons = 0;
        }
    } else {
        stickX = stickY = 0;
        held = 0;
        buttons = 0;
    }

    flags = MgPlayerStateGet(obj);
    if (flags & 1) {
        state = 1;
        if (work->velY == 1000.0f) {
            if (MgFloorStandCheck(obj, work->angle, x, y, z) != 65536.0f && (buttons & 0x8000)) {
                MgPlayerButtonA(obj, work);
                state = 0;
            }
        } else {
            f32 fall = work->velY;

            if (fall > MgFallTimeMax) {
                fall = MgFallTimeMax;
            }
            newY = y + FALL_STEP(fall);
            work->velY += MgGravity;
            if (MgPlayerMotionSet(obj, 6) == 1) {
                MgPlayerSePlay(work, 3);
                state = 0;
            }
            y = MgFloorFallCheck(obj, x, newY, z, y);
            if (work->velY == 1000.0f) {
                other = MgFloorObjs[work->floorBox];
                if (((MinigameSurfaceWork *)other->data)->type == 2) {
                    MgPlayerSink(obj, x, other->trans.y, z);
                }
            }
        }
        if (state == 1) {
            MgPlayerMotionSet(obj, 0);
        }
        work->spinCount = 0;
    } else if (flags & 0x100000) {
        s32 left;

        work->dizzyTimer--;
        if (work->dizzyTimer == 0) {
            MgPlayerMotionSet(obj, 0x13);
        }
        left = work->dizzyTimer - 0x34;
        if (left < 0) {
            work->speed = MgSpeedStop;
            obj->rot.y = 0.0f;
        } else {
            obj->rot.y = HuAngleWrap(work->dizzyTimer * 45.0f);
            if (work->speed < MgSpeedStop) {
                work->speed += MgFriction * 0.2f;
                if (work->speed >= MgSpeedStop) {
                    work->speed = MgSpeedStop;
                }
            } else if (work->speed >= MgSpeedStop) {
                work->speed += -MgFriction * 0.2f;
                if (work->speed <= MgSpeedStop) {
                    work->speed = MgSpeedStop;
                }
            }
        }
        newY = MgFloorStandCheck(obj, work->angle, x, y, z);
        if (newY != 65536.0f) {
            y = newY;
        }
    } else if (flags & 0x18C18) {
        f32 fall;

        if (flags & 0x10000) {
            if (buttons & 0x8000) {
                MgPlayerButtonA(obj, work);
            }
        } else if (work->speed == MgSpeedStop) {
            if (flags & 0x400) {
                MgPlayerMotionSet(obj, 0x21);
            } else if (flags & 0x10) {
                MgPlayerMotionSet(obj, 0x12);
            } else if (flags & 0x800) {
                MgPlayerMotionSet(obj, 0x22);
            } else if (flags & 8) {
                MgPlayerMotionSet(obj, 0x13);
            } else {
                MgPlayerMotionSet(obj, 0);
            }
        } else if (work->speed < MgSpeedStop) {
            work->speed += MgFriction * 2.0f;
            if (work->speed >= MgSpeedStop) {
                work->speed = MgSpeedStop;
            }
        } else if (work->speed >= MgSpeedStop) {
            work->speed += -MgFriction * 2.0f;
            if (work->speed <= MgSpeedStop) {
                work->speed = MgSpeedStop;
            }
        }
        fall = work->velY;
        if (fall == 1000.0f) {
            if (flags & 0x10) {
                if (work->speed > MgSpeedMax) {
                    work->angle += -(f32)stickX / MgTurnDiv;
                } else {
                    f32 step = work->speed <= MgSpeedSlow ? MgSpeedSlow : work->speed;

                    work->angle += -(stickX / MgTurnDiv) * (step / MgSpeedMax);
                }
            }
            newY = MgFloorStandCheck(obj, work->angle, x, y, z);
            if (newY != 65536.0f) {
                y = newY;
            }
        } else {
            if (fall > MgFallTimeMax) {
                fall = MgFallTimeMax;
            }
            newY = y + FALL_STEP(fall);
            work->velY += MgGravity;
            y = MgFloorFallCheck(obj, x, newY, z, y);
            if (work->velY == 1000.0f) {
                other = MgFloorObjs[work->floorBox];
                if (((MinigameSurfaceWork *)other->data)->type == 2) {
                    MgPlayerSink(obj, x, other->trans.y, z);
                } else if (flags & 0x10) {
                    MgPlayerMotionSet(obj, 0x12);
                } else if (flags & 8) {
                    MgPlayerMotionSet(obj, 0x13);
                } else if (!(flags & 0xC00)) {
                    MgPlayerMotionSet(obj, 0);
                }
            }
        }
        work->spinCount = 0;
    } else if (flags & 0x6000) {
        f32 frame;
        f32 step;

        MgStickSmooth(obj, stickX, stickY);
        frame = Hu3DMotionShiftTimeGet(model);
        if (frame == -1.0f) {
            frame = HmfModelData[model].motionTime;
        }
        if (flags & 0x4000) {
            work->angle += 25.0f;
            if (frame >= 14.0f) {
                MgPlayerMotionSet(obj, 1);
                work->speed = MgSpeedSlow;
                MgPlayerSePlay(work, 1);
            }
        } else if (frame >= 10.0f) {
            if (STICK_MOVED && work->speed < MgSpeedSlow) {
                if (MgDirDot(stickX, -stickY, sindf(work->angle), cosdf(work->angle)) < 0.0f) {
                    MgPlayerMotionSet(obj, 0x20);
                }
            }
            if (frame >= 15.0f && work->speed < MgSpeedSlow) {
                if (STICK_MOVED) {
                    if (work->speed < MgSpeedSlow) {
                        if (MgDirDot(stickX, -stickY, sindf(work->angle), cosdf(work->angle)) < 0.0f) {
                            MgPlayerMotionSet(obj, 0x20);
                        } else {
                            MgPlayerMotionSet(obj, 2);
                            work->speed = MgSpeedRun;
                            MgPlayerSePlay(work, 1);
                        }
                    }
                } else {
                    MgPlayerMotionSet(obj, 0);
                }
            }
        }
        if (work->floorBox >= 0) {
            step = ((MinigameSurfaceWork *)MgFloorObjs[work->floorBox]->data)->slowdown;
        } else {
            step = MgFriction;
        }
        step *= 2.0f;
        if (work->speed < MgSpeedStop) {
            work->speed += step;
            if (work->speed >= MgSpeedStop) {
                work->speed = MgSpeedStop;
            }
        } else if (work->speed >= MgSpeedStop) {
            work->speed -= step;
            if (work->speed <= MgSpeedStop) {
                work->speed = MgSpeedStop;
            }
        }
        newY = MgFloorStandCheck(obj, work->angle, x, y, z);
        if (newY != 65536.0f) {
            y = newY;
            if (buttons & 0x8000) {
                MgPlayerButtonA(obj, work);
            } else if (buttons & 0x4000) {
                MgPlayerButtonB(obj, work);
                MgStickSmoothReset(obj);
            }
        }
        work->spinCount = 0;
    } else if (flags & 0x320) {
        f32 frame;
        f32 fall;

        frame = Hu3DMotionShiftTimeGet(model);
        if (frame == -1.0f) {
            frame = HmfModelData[model].motionTime;
        }
        fall = work->velY;
        if (!(flags & 0x300)) {
            if (((frame > 5.0f) & (frame < 7.0f)) && !(held & 0x8000) && (!(work->flags & 8) & (fall < 0.0f))) {
                work->velY = -MgJumpSpeed * 0.2f;
            }
            if (STICK_MOVED) {
                f32 len;

                MgPushX = stickX / MgAirStickDiv * work->speedScale;
                MgPushZ = -(f32)stickY / MgAirStickDiv * work->speedScale;
                len = HuSqrtf(MgPushX * MgPushX + MgPushZ * MgPushZ);
                angle = atan2df(MgPushX, MgPushZ) + work->cameraYaw;
                MgPushX = sindf(angle) * len;
                MgPushZ = cosdf(angle) * len;
                if (work->flags & 8) {
                    MgPushX *= 0.2f;
                    MgPushZ *= 0.2f;
                }
            }
            if (buttons & 0x4000) {
                MgPlayerAirAttack(obj, work);
            }
            if ((buttons & 0x2000) && !(work->flags & 8)) {
                MgPlayerHipDrop(obj, work);
            }
            if (fall > MgFallTimeMax) {
                fall = MgFallTimeMax;
            }
            newY = y + FALL_STEP(fall);
            work->velY += MgGravity;
        } else {
            if (fall > MgFallTimeMax) {
                fall = MgFallTimeMax;
            }
            if (frame > 26.0f) {
                newY = y + FALL_STEP(fall);
                work->velY += MgGravity * 2.0f;
            } else if (flags & 0x100) {
                newY = y + FALL_STEP(fall);
                work->velY += MgGravity / 2.0f;
            } else {
                newY = y;
            }
            if (flags & 0x100) {
                MgPlayerPunchHitCall(obj, x, newY, z);
            }
        }
        y = MgFloorFallCheck(obj, x, newY, z, y);
        if (work->velY == 1000.0f) {
            other = MgFloorObjs[work->floorBox];
            floor = other->data;
            if (floor->type == 2) {
                MgPlayerSink(obj, x, other->trans.y, z);
            } else if (flags & 0x200) {
                if (!(work->flags & 0x80) && work->noHitTimer == 0) {
                    MgPlayerStomped(obj, work, floor, x, y, z);
                } else {
                    MgPlayerLand(obj, work, floor, x, y, z);
                }
            } else {
                MgPlayerStickAction(obj, work, floor, stickX, stickY);
            }
        }
        work->spinCount = 0;
    } else if (flags & 0xC0) {
        MgPlayerActionUpdateCall(obj, flags, x, y, z);
        if (work->velY == 1000.0f) {
            if (work->speed < MgSpeedStop) {
                work->speed += MgFriction * 2.0f;
                if (work->speed > MgSpeedStop) {
                    work->speed = MgSpeedStop;
                }
            } else if (work->speed > MgSpeedStop) {
                work->speed += -MgFriction * 2.0f;
                if (work->speed < MgSpeedStop) {
                    work->speed = MgSpeedStop;
                }
            }
            newY = MgFloorStandCheck(obj, work->angle, x, y, z);
            if (newY != 65536.0f) {
                y = newY;
            }
        } else {
            f32 frame;
            f32 fall = work->velY;

            if (fall > MgFallTimeMax) {
                fall = MgFallTimeMax;
            }
            frame = Hu3DMotionShiftTimeGet(model);
            if (frame == -1.0f) {
                frame = HmfModelData[model].motionTime;
            }
            newY = y + FALL_STEP(fall);
            if (frame > 30.0f) {
                work->velY += MgGravity * 2.0f;
            } else {
                work->velY += MgGravity / 2.0f;
            }
            y = MgFloorFallCheck(obj, x, newY, z, y);
            if (work->velY == 1000.0f) {
                other = MgFloorObjs[work->floorBox];
                if (((MinigameSurfaceWork *)other->data)->type == 2) {
                    MgPlayerSink(obj, x, other->trans.y, z);
                } else if (abs(stickX) < 8 && abs(stickY) < 8) {
                    work->speed = MgSpeedStop;
                    MgPlayerMotionSet(obj, 0x15);
                    MgPlayerSePlay(work, 4);
                } else {
                    MgPlayerMotionSet(obj, 1);
                    work->speed = MgSpeedWalk;
                    MgPlayerSePlay(work, 1);
                }
            }
        }
        work->spinCount = 0;
    } else if (flags & 6) {
        s32 packed = MgStickSmooth(obj, stickX, stickY);
        s16 dirX = packed >> 16;
        s16 dirY = packed;

        speed = HuSqrtf(dirX * dirX + dirY * dirY) / MgStickSpeedDiv;
        if (work->floorBox >= 0) {
            MinigameSurfaceWork *surface = MgFloorObjs[work->floorBox]->data;

            if (surface->grip != 0.0f) {
                work->speed += speed / surface->grip;
            } else {
                work->speed += speed / MgAccelDiv;
            }
            if (stickX | stickY) {
                work->speed -= surface->slowdown;
            } else {
                work->speed += -surface->slowdown * 3.0f;
            }
        } else {
            work->speed += speed / MgAccelDiv;
            if (stickX | stickY) {
                work->speed -= MgFriction;
            } else {
                work->speed += -MgFriction * 3.0f;
            }
        }
        speed = MgPlayerSpeedStepGet(speed);
        if (work->speed > speed) {
            work->speed = speed;
        }
        if (work->speed < MgSpeedStop) {
            work->speed = MgSpeedStop;
        }
        if (abs(dirX) >= 9 || abs(dirY) >= 9) {
            work->angle = atan2df(dirX, -dirY) + work->cameraYaw;
        }
        newY = MgFloorStandCheck(obj, work->angle, x, y, z);
        if (newY != 65536.0f) {
            y = newY;
            if (!(MgPlayerStateGet(obj) & 0xC00)) {
                if (buttons & 0x8000) {
                    MgPlayerButtonA(obj, work);
                } else if (buttons & 0x4000) {
                    MgPlayerButtonB(obj, work);
                } else {
                    f32 dx = stickX - dirX;
                    f32 dy = stickY - dirY;

                    if (HuSqrtf(dx * dx + dy * dy) > 65.0f) {
                        if (fabs(work->speed) >= MgSpeedRun) {
                            MgPlayerMotionSet(obj, 0x11);
                            work->speed = MgSpeedWalk;
                            MgPlayerSePlay(work, 2);
                            fxX = x + sindf(work->angle) * 70.0f;
                            fxZ = z + cosdf(work->angle) * 70.0f;
                            MgPlayerEffectPlay(obj, 4, fxX, y, fxZ, 0.0f,
                                                   work->angle + 180.0f);
                        }
                    } else if (HuSqrtf(dirX * dirX + dirY * dirY) > 43.0f && abs(stickX) < 8 && abs(stickY) < 8) {
                        if (fabs(work->speed) >= MgSpeedRun) {
                            MgPlayerMotionSet(obj, 0x11);
                            work->speed = MgSpeedWalk;
                            MgPlayerSePlay(work, 2);
                            fxX = x + sindf(work->angle) * 70.0f;
                            fxZ = z + cosdf(work->angle) * 70.0f;
                            MgPlayerEffectPlay(obj, 4, fxX, y, fxZ, 0.0f,
                                                   work->angle + 180.0f);
                        }
                    } else if (work->speed == MgSpeedStop) {
                        work->spinCount = 0;
                        MgPlayerMotionSet(obj, 0);
                        if (work->soundState > 0) {
                            if (work->soundNo > 0) {
                                HuAudFXStop(work->soundNo);
                            }
                            work->soundState = -1;
                        }
                    } else if (speed > MgSpeedRun) {
                        s16 turn;

                        state = 2;
                        turn = MgStickRotateGet(work->player, 12, stickX, stickY);
                        if (turn > 0) {
                            work->spinCount++;
                            if (work->spinCount >= 0) {
                                if (work->spinCount > 12) {
                                    work->spinCount = 12;
                                    state = 4;
                                }
                            }
                        } else if (turn < 0) {
                            work->spinCount--;
                            if (work->spinCount < 0) {
                                if (work->spinCount < -12) {
                                    work->spinCount = -12;
                                    state = 3;
                                }
                            }
                        } else {
                            work->spinCount = 0;
                        }
                        if (MgPlayerMotionSet(obj, state) == 1) {
                            MgPlayerSePlay2(work, 1);
                        } else {
                            f32 frame = Hu3DMotionShiftTimeGet(model);
                            if (frame == -1.0f) {
                                frame = HmfModelData[model].motionTime;
                            }
                            if (frame == 0.0f) {
                                MgPlayerSePlay2(work, 1);
                            }
                        }
                        if (work->runFrames < 60) {
                            fxX = x - sindf(work->angle) * 20.0f;
                            fxZ = z - cosdf(work->angle) * 20.0f;
                            MgPlayerEffectPlay(obj, 3, fxX, y, fxZ, 0.0f, work->angle);
                        }
                        work->runFrames++;
                        if (work->runFrames > 200) {
                            work->runFrames = 200;
                        }
                        if (work->push.x > MgSpeedWalk || work->push.z > MgSpeedWalk) {
                            fxX = x - sindf(work->angle) * 20.0f;
                            fxZ = z - cosdf(work->angle) * 20.0f;
                            MgPlayerEffectPlay(obj, 3, fxX, y, fxZ, 0.0f, work->angle);
                        }
                    } else {
                        work->spinCount = 0;
                        if (MgPlayerMotionSet(obj, 1) == 1) {
                            MgPlayerSePlay2(work, 0);
                        } else {
                            f32 frame = Hu3DMotionShiftTimeGet(model);
                            if (frame == -1.0f) {
                                frame = HmfModelData[model].motionTime;
                            }
                            if (frame == 0.0f) {
                                MgPlayerSePlay2(work, 0);
                            }
                        }
                        work->runFrames = 0;
                    }
                }
            }
        }
    } else if (flags & 0x20000) {
        omObjData *ground = MgFloorObjs[work->floorBox];

        y -= 20.0f;
        if (y < ground->trans.y - 75.0f) {
            y = ground->trans.y - 75.0f;
        }
        if (work->speed > MgSpeedStop) {
            work->speed -= MgFriction;
            if (work->speed <= MgSpeedStop) {
                work->speed = MgSpeedStop;
            }
        } else if (work->speed < MgSpeedStop) {
            work->speed += MgFriction;
            if (work->speed >= MgSpeedStop) {
                work->speed = MgSpeedStop;
            }
        }
        if (obj->model[2] != 0) {
            Hu3DModelPosSet(obj->model[2], x, ground->trans.y - 64.0f, z);
            Hu3DModelScaleSet(obj->model[2], 6.0f, 6.0f, 6.0f);
        }
    } else if (flags & 0xC0000) {
        if (flags & 0x40000) {
            MgPlayerSwingDownUpdate(obj, x, y, z);
        } else {
            MgPlayerSwingRoundUpdate(obj, x, y, z);
        }
        if (work->speed < MgSpeedStop) {
            work->speed += MgFriction * 2.0f;
            if (work->speed > MgSpeedStop) {
                work->speed = MgSpeedStop;
            }
        } else if (work->speed > MgSpeedStop) {
            work->speed += -MgFriction * 2.0f;
            if (work->speed < MgSpeedStop) {
                work->speed = MgSpeedStop;
            }
        }
        newY = MgFloorStandCheck(obj, work->angle, x, y, z);
        if (newY != 65536.0f) {
            y = newY;
        }
    } else if (flags & 0x1000) {
        work->speed = MgSpeedStop;
    } else if (flags & 0x200000) {
        if (work->moveFunc != NULL) {
            work->moveFunc(obj, &x, &y, &z);
        }
    }

    speed = work->speed;
    if (work->flags & 6) {
        speed *= 0.6f;
    }
    if (startFall != 1000.0f) {
        speed *= work->airSpeedScale * work->speedScale;
    } else {
        speed *= work->speedScale;
    }
    x += sindf(work->angle) * speed + MgPushX;
    z += cosdf(work->angle) * speed + MgPushZ;
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, work->angle, 0.0f);
    MgObjTransSet(obj, x, y, z);
    if (work->endFunc != NULL) {
        work->endFunc(obj);
    }
    MgPlayerMotionUpdate(obj);
    MgPlayerSquashUpdate(obj);
}

// Adds a push along (x, z) to this frame's movement.
void MgPlayerPushAdd(f32 x, f32 z, f32 speed) {
    Vec dir;

    dir.x = x;
    dir.y = 0.0f;
    dir.z = z;
    HuVecNormalizeCheck(&dir);
    MgPushX += speed * dir.x;
    MgPushZ += speed * dir.z;
}

// Rounds a speed up to one of the fixed walk speeds.
f32 MgPlayerSpeedStepGet(f32 speed) {
    if (speed < MgSpeedSlow) {
        return MgSpeedSlow;
    }
    if (speed < MgSpeedWalk) {
        return MgSpeedWalk;
    }
    if (speed < MgSpeedRun) {
        return MgSpeedRun;
    }
    return speed;
}

extern f32 MgSpeedStop;
s32 MgPlayerMotionSet(omObjData *, u16);
void HmfSprRestart(s16);
void HmfSprAttrChange(s16, s32, s32);
void func_800E1810_minigame(void);

// The player landed on a floor of type 2: starts the sinking motion, shows the splash sprite and
// stops the movement. It is probably water.
void MgPlayerSink(omObjData *obj, f32 x, f32 y, f32 z) {
    MinigamePhysDebugWork *work = obj->data;
    u8 spr;

    MgPlayerMotionSet(obj, 0x10);
    spr = work->splashSprite;
    HmfSprRestart(spr);
    HmfSprAttrChange(spr, 4, 4);
    Hu3DModelPosSet(obj->model[2], x, y, z);
    work->speed = MgSpeedStop;
    func_800E1810_minigame();
}

void MgPlayerThrow(omObjData *, f32);

// Lets go of what the player holds at frames 28 to 29 of the throwing motion (best guess).
void MgPlayerHitDownUpdate(omObjData *obj) {
    MinigamePhysDebugWork *work = obj->data;
    f32 frame = Hu3DMotionShiftTimeGet(obj->model[0]);

    if (frame == -1.0f) {
        frame = HmfModelData[obj->model[0]].motionTime;
    }
    if ((frame >= 28.0f) & (frame <= 29.0f)) {
        MgPlayerThrow(obj, (work->speed + MgSpeedWalk) * work->throwScale);
    }
}

// Punch hit check, frames 16 to 20 of the motion: a point ahead of the player hits other players,
// takes items and bounces off walls.
void MgPlayerPunchHitCheck(omObjData *obj, f32 x, f32 y, f32 z) {
    f32 pos[4];
    MinigamePhysWork *work = obj->data;
    MinigamePhysWork *otherWork;
    omObjData *other;
    f32 frame;
    f32 angle;
    f32 dist;
    f32 px;
    f32 pz;
    f32 dx;
    f32 dy;
    f32 py;
    f32 dz;
    u16 i;

    frame = Hu3DMotionShiftTimeGet(obj->model[0]);
    if (frame == -1.0f) {
        frame = HmfModelData[obj->model[0]].motionTime;
    }
    if ((frame < 16.0f) | (frame > 20.0f)) {
        return;
    }
    if (work->noHitTimer != 0) {
        mgBlinkHoldCnt++;
        return;
    }
    if (work->flags & 0x400) {
        return;
    }
    dist = work->reach + work->radius;
    angle = work->angle;
    px = x + sindf(angle) * dist;
    py = y;
    pz = z + cosdf(angle) * dist;
    work->punchF = 1;
    for (i = 0; i < MgPlayerNum; i++) {
        other = MgPlayerObjs[i];
        otherWork = other->data;
        if (otherWork->stateBits & 0x8C00) {
            continue;
        }
        if (otherWork->flags & 7) {
            continue;
        }
        if (otherWork->noHitTimer != 0) {
            continue;
        }
        if (otherWork->flags & 0x400) {
            continue;
        }
        if (work == otherWork) {
            continue;
        }
        if (MgPlayerCanHitCheck(obj, other) != 1) {
            continue;
        }
        dx = other->trans.x - px;
        dy = other->trans.y - py;
        dz = other->trans.z - pz;
        if (HuSqrtf(dx * dx + dy * dy + dz * dz) < otherWork->radius + 30.0f) {
            MgPlayerHit(obj, other, dx, dz, i);
        }
    }
    if (!(work->flags & 0x17)) {
        for (i = 0; i < MgItemNum; i++) {
            other = MgItemObjs[i];
            otherWork = other->data;
            if (!(otherWork->flags & 0x20)) {
                continue;
            }
            if (otherWork->flags & 0x10) {
                continue;
            }
            if (work->noHitTimer != 0) {
                mgBlinkHoldCnt++;
                continue;
            }
            dx = other->trans.x - px;
            dy = other->trans.y - py;
            dz = other->trans.z - pz;
            dist = HuSqrtf(dx * dx + dy * dy + dz * dz) - (otherWork->radius + work->radius);
            if (dist < 0.0f) {
                if (work->hitFunc != NULL && work->hitFunc(obj, other) == 1) {
                    continue;
                }
                MgPlayerGrab(obj, other);
            }
        }
    }
    pos[0] = sindf(angle) * work->radius + obj->trans.x;
    pos[1] = py;
    pos[2] = cosdf(angle) * work->radius + obj->trans.z;
    pos[3] = work->reach;
    work->wallAttr = MgPlayerWallCheck(obj, pos, -MgSpeedMax);
    if (MgWallHitNum != 0 && MgWallBumpCheck(MgWallHitAttr) == 1) {
        frame = atan2df(MgWallHitPos[0].x - obj->trans.x, MgWallHitPos[0].z - obj->trans.z);
        MgPlayerEffectPlay(obj, 6, px, py, pz, 0.0f, frame + 180.0f);
    }
    MgWallHitNum = 0;
    MgPushX = MgPushZ = 0.0f;
}

// Stores the current wall's normal.
void MgWallNormalSet(f32 x, f32 y, f32 z) {
    MgWallNormals[MgWallHitNum].x = x;
    MgWallNormals[MgWallHitNum].y = y;
    MgWallNormals[MgWallHitNum].z = z;
    HuVecNormalizeCheck(&MgWallNormals[MgWallHitNum]);
}

// Stores the current wall's contact point.
void MgWallPosSet(f32 x, f32 y, f32 z) {
    MgWallHitPos[MgWallHitNum].x = x;
    MgWallHitPos[MgWallHitNum].y = y;
    MgWallHitPos[MgWallHitNum].z = z;
}

// Debug camera and physics value controls.
void MgDebugCamera(omObjData *obj, s32 player) {
    MinigamePhysDebugWork *work;
    s32 i;
    f32 y;

    if (player != 0) {
        return;
    }
    if (HuPadBtn[player] & 0x10) {
        CZoom -= 20.0f;
    }
    if (HuPadBtn[player] & 0x20) {
        CZoom += 20.0f;
    }
    if (HuPadBtn[player] & 8) {
        CRot.x += 0.3f;
    }
    if (HuPadBtn[player] & 4) {
        CRot.x -= 0.3f;
    }
    if (HuPadBtn[player] & 1) {
        CRot.y += 1.0f;
    }
    if (HuPadBtn[player] & 2) {
        CRot.y -= 1.0f;
    }
    if (HuPadBtnDown[player] & 0x800) {
        MgDebugCursor--;
    } else if (HuPadBtnDown[player] & 0x400) {
        MgDebugCursor++;
    }
    if (MgDebugCursor < 0) {
        MgDebugCursor = 0;
    }
    if (MgDebugCursor > 0) {
        MgDebugCursor = 0;
    }
    switch (MgDebugCursor) {
        case 0:
            if (HuPadBtnDown[player] & 0x300) {
                if (MgCameraHomingF != 0) {
                    MgCameraHomingF = 0;
                } else {
                    MgCameraHomingF = 1;
                }
            }
            break;
        case 2:
            if (HuPadBtn[player] & 0x100) {
                MgAccelDiv += 0.1f;
            }
            if (HuPadBtn[player] & 0x200) {
                MgAccelDiv -= 0.1f;
            }
            if (MgAccelDiv > 50.0f) {
                MgAccelDiv = 50.0f;
            }
            if (MgAccelDiv < 1.0f) {
                MgAccelDiv = 1.0f;
            }
            break;
        case 3:
            if (HuPadBtn[player] & 0x100) {
                MgFriction += 0.001f;
            }
            if (HuPadBtn[player] & 0x200) {
                MgFriction -= 0.001f;
            }
            if (MgFriction > 0.999f) {
                MgFriction = 0.999f;
            }
            if (MgFriction < 0.001f) {
                MgFriction = 0.001f;
            }
            break;
        case 4:
            if (HuPadBtn[player] & 0x100) {
                MgJumpSpeed += 0.01f;
            }
            if (HuPadBtn[player] & 0x200) {
                MgJumpSpeed -= 0.01f;
            }
            if (MgJumpSpeed > 2.0f) {
                MgJumpSpeed = 2.0f;
            }
            if (MgJumpSpeed < 0.7f) {
                MgJumpSpeed = 0.7f;
            }
            break;
        case 5:
            if (HuPadBtn[player] & 0x100) {
                MgGravity += 0.001f;
            }
            if (HuPadBtn[player] & 0x200) {
                MgGravity -= 0.001f;
            }
            if (MgGravity > 0.2f) {
                MgGravity = 0.2f;
            }
            if (MgGravity < 0.01f) {
                MgGravity = 0.01f;
            }
            break;
        case 6:
            if (HuPadBtn[player] & 0x100) {
                MgAirStickDiv += 0.1f;
            }
            if (HuPadBtn[player] & 0x200) {
                MgAirStickDiv -= 0.1f;
            }
            if (MgAirStickDiv > 30.0f) {
                MgAirStickDiv = 30.0f;
            }
            if (MgAirStickDiv < 0.0f) {
                MgAirStickDiv = 0.0f;
            }
            break;
        case 7:
            if (HuPadBtn[player] & 0x100) {
                MgTurnDiv += 0.1f;
            }
            if (HuPadBtn[player] & 0x200) {
                MgTurnDiv -= 0.1f;
            }
            if (MgTurnDiv > 100.0f) {
                MgTurnDiv = 100.0f;
            }
            if (MgTurnDiv < 20.0f) {
                MgTurnDiv = 20.0f;
            }
            break;
        case 8:
            if (HuPadBtn[player] & 0x100) {
                MgSpeedMax += 0.1f;
            }
            if (HuPadBtn[player] & 0x200) {
                MgSpeedMax -= 0.1f;
            }
            if (MgSpeedMax > 30.0f) {
                MgSpeedMax = 30.0f;
            }
            if (MgSpeedMax < 10.0f) {
                MgSpeedMax = 10.0f;
            }
            MgSpeedSlow = MgSpeedMax / 4.0f;
            MgSpeedWalk = MgSpeedMax / 2.0f;
            MgSpeedRun = MgSpeedSlow * 3.0f;
            MgStickSpeedDiv = 60.0f / MgSpeedMax;
            break;
        case 9:
            if (HuPadBtn[player] & 0x100) {
                MgPlayerRadiusDebug += 0.1f;
            }
            if (HuPadBtn[player] & 0x200) {
                MgPlayerRadiusDebug -= 0.1f;
            }
            if (MgPlayerRadiusDebug > 100.0f) {
                MgPlayerRadiusDebug = 100.0f;
            }
            if (MgPlayerRadiusDebug < 40.0f) {
                MgPlayerRadiusDebug = 40.0f;
            }
            for (i = 0; i < MgPlayerNum; i++) {
                work = MgPlayerObjs[i]->data;
                work->radius = MgPlayerRadiusDebug;
            }
            break;
        case 10:
            if (HuPadBtn[player] & 0x100) {
                MgPlayerReachDebug += 0.1f;
            }
            if (HuPadBtn[player] & 0x200) {
                MgPlayerReachDebug -= 0.1f;
            }
            if (MgPlayerReachDebug > 100.0f) {
                MgPlayerReachDebug = 100.0f;
            }
            if (MgPlayerReachDebug < 10.0f) {
                MgPlayerReachDebug = 40.0f;
            }
            for (i = 0; i < MgPlayerNum; i++) {
                work = MgPlayerObjs[i]->data;
                work->reach = MgPlayerReachDebug;
            }
            break;
    }
    fontcolor = 15;
    sprintf(omDbgStrBuf, "*");
    print8(16, (MgDebugCursor + 2) * 8, omDbgStrBuf);
    sprintf(omDbgStrBuf, "CAMERA :[%s]", MgCameraHomingF ? "HOMING" : "LOCK");
    print8(24, 16, omDbgStrBuf);
    if (MgCameraHomingF) {
        y = HmfModelData[obj->model[1]].pos.y;
        if (y != Center.y) {
            y = Center.y + (y - Center.y) / 20.0f;
        }
        Center.x = HmfModelData[obj->model[1]].pos.x;
        Center.y = y;
        Center.z = HmfModelData[obj->model[1]].pos.z;
        work->cameraYaw = CRot.y;
    }
}
