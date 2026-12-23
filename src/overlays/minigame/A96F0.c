#include "common.h"

// Shared minigame code: loose objects (items) that fall, slide, collide and get picked up.
// Item kinds 3 to 6 are coins worth 1, 3, 2 and 5.

typedef struct {
    /* 0x00 */ char unk00[0x84];
    /* 0x84 */ s32 params[9];
} MinigameItemParams;

typedef struct MinigameItemPhysWork {
    /* 0x00 */ u8 hitFlags[0x34];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk44[4];
    /* 0x48 */ f32 radius;
    /* 0x4C */ char unk4C[4];
    /* 0x50 */ u16 flags;
    /* 0x52 */ u8 unk52;
    /* 0x53 */ s8 floorBox;
    /* 0x54 */ u8 aliveF;
    /* 0x55 */ char unk55[3];
    /* 0x58 */ f32 rideScale;
    /* 0x5C */ f32 rideX;
    /* 0x60 */ f32 rideY;
    /* 0x64 */ f32 rideZ;
    /* 0x68 */ char unk68[0x10];
    /* 0x78 */ s32 timer;
    /* 0x7C */ s32 limit;
    /* 0x80 */ s32 unk80;
    /* 0x84 */ s32 (*updateFunc)(omObjData *);
    /* 0x88 */ void (*endFunc)(omObjData *);
    /* 0x8C */ s32 (*speedFunc)(omObjData *);
    /* 0x90 */ s32 (*angleFunc)(omObjData *);
    /* 0x94 */ s32 (*landFunc)(omObjData *);
    /* 0x98 */ s32 (*hitFunc)(omObjData *);
    /* 0x9C */ s32 (*followFunc)(omObjData *);
    /* 0xA0 */ s32 (*timerFunc)(omObjData *);
} MinigameItemPhysWork;

typedef struct MinigameItemFloorWork {
    /* 0x00 */ char unk00[6];
    /* 0x06 */ u16 flags;
    /* 0x08 */ f32 speed;
    /* 0x0C */ char unk0C[4];
    /* 0x10 */ f32 scale;
    /* 0x14 */ f32 floorY;
} MinigameItemFloorWork;

extern f32 D_800EBE2C_minigame;
extern f32 D_800EC5D8_minigame;
extern omObjData *D_800EC1C0_minigame[];
typedef struct MinigameItemWork {
    /* 0x00 */ char unk00[0x24];
    /* 0x24 */ u8 sprite;
    /* 0x25 */ char unk25[0x2D];
    /* 0x52 */ u8 kind;
    /* 0x53 */ char unk53;
    /* 0x54 */ s8 aliveF;
    /* 0x55 */ char unk55[0x23];
    /* 0x78 */ s32 timer;
    /* 0x7C */ char unk7C[0x28];
    /* 0xA4 */ s32 (*getFunc)(omObjData *, omObjData *);
} MinigameItemWork;

typedef struct MinigamePlayerWork {
    /* 0x00 */ char unk00[0x59];
    /* 0x59 */ s8 player;
} MinigamePlayerWork;

extern f32 D_800EB720_minigame;
extern f32 D_800EB724_minigame;
extern f32 D_800EB72C_minigame;
extern Vec D_800EBDC0_minigame;
void HmfSprAttrChange(s16, s32, s32);
void MgObjTransSet(omObjData *, f32, f32, f32);
void MgItemPushAdd(MinigameItemPhysWork *);
void MgItemSpeedUpdate(omObjData *);
void MgItemAngleUpdate(omObjData *);
void MgItemTimerUpdate(omObjData *);
f32 MgItemCollide(omObjData *, f32, f32, f32);
extern f32 D_800EB740_minigame;
extern f32 D_800EB744_minigame;
extern f32 D_800EB760_minigame;
extern f32 D_800EB770_minigame;
void HuVecNormalizeCheck(Vec *);
double fabs(double);

extern u16 D_800EC280_minigame;
extern omObjData *D_800EC598_minigame[];
void MgPlayerPushAdd(f32, f32, f32);

// Per-frame update of one loose object: push, move, land, end.
void MgItemMain(omObjData *obj) {
    MinigameItemPhysWork *work = obj->data;
    s32 result = 0;
    f32 x;
    f32 y;
    f32 z;
    f32 angle;
    f32 floorY;

    if (work->flags & 0x20) {
        if (work->flags & 0x10) {
            return;
        }
    }
    D_800EBE2C_minigame = D_800EC5D8_minigame = 0.0f;
    D_800EBDC0_minigame.x = x = obj->trans.x;
    D_800EBDC0_minigame.y = y = obj->trans.y;
    D_800EBDC0_minigame.z = z = obj->trans.z;
    angle = work->angle;
    if (work->updateFunc == NULL || work->updateFunc(obj) != 1) {
        x += sindf(angle) * work->speed;
        z += cosdf(angle) * work->speed;
        MgItemPushAdd(work);
        if (work->velY != 1000.0f) {
            y += work->velY * work->velY * (work->velY >= 0.0f ? -35.0f : 35.0f);
            work->velY += D_800EB72C_minigame;
            if (work->velY > D_800EB720_minigame) {
                work->velY = D_800EB720_minigame;
            }
            floorY = MgItemCollide(obj, x, y, z);
            if (y < floorY) {
                if (work->landFunc != NULL) {
                    result = work->landFunc(obj);
                }
                y = floorY;
                if (result != 1) {
                    work->velY = -work->velY * 0.7f;
                    if (work->velY >= -0.4f) {
                        work->velY = 1000.0f;
                    }
                    MgItemSpeedUpdate(obj);
                }
            }
        } else {
            y = MgItemCollide(obj, x, y, z);
            MgItemSpeedUpdate(obj);
            MgItemAngleUpdate(obj);
        }
        MgObjTransSet(obj, x + D_800EBE2C_minigame, y, z + D_800EC5D8_minigame);
        MgItemTimerUpdate(obj);
        if (work->endFunc != NULL) {
            work->endFunc(obj);
        }
    }
}

f32 MgItemFloorCheck(omObjData *, Vec *);
void MgItemObjPush(omObjData *, f32, f32, f32);
void MgItemWallCheck(omObjData *, f32 *);

// Collides with other objects and walls, then returns the floor height.
f32 MgItemCollide(omObjData *obj, f32 x, f32 y, f32 z) {
    MinigameItemPhysWork *work = obj->data;
    f32 v[4];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = work->radius;
    MgItemObjPush(obj, x, y, z);
    MgItemWallCheck(obj, v);
    return MgItemFloorCheck(obj, (Vec *)v);
}

void MgItemTiltUpdate(omObjData *obj, Vec *vel);

// An item on a floor object moves along with that floor's slope, and tilts if the floor has
// flag 0x400.
void MgItemRideUpdate(omObjData *obj, Vec *vel) {
    MinigameItemPhysWork *work = obj->data;
    MinigameItemFloorWork *target;

    if (work->floorBox >= 0 && work->velY == 1000.0f) {
        target = D_800EC1C0_minigame[work->floorBox]->data;
        work->rideX = vel->x * target->scale;
        work->rideY = vel->y;
        work->rideZ = vel->z * target->scale;
        if (target->flags & 0x400) {
            MgItemTiltUpdate(obj, vel);
        }
    } else {
        work->rideX = 0.0f;
        work->rideY = 0.0f;
        work->rideZ = 0.0f;
    }
}

typedef struct MinigameTiltWork {
    /* 0x00 */ char unk00[0x68];
    /* 0x68 */ Vec tilt;
} MinigameTiltWork;
extern f32 D_800EB728_minigame;
f32 atan2df(f32, f32);

// Eases the object's tilt toward the floor normal.
void MgItemTiltUpdate(omObjData *obj, Vec *vel) {
    MinigameTiltWork *work = obj->data;
    f32 rotX = -(atan2df(vel->y, vel->z) - 90.0f);
    f32 rotZ = atan2df(vel->y, vel->x) - 90.0f;
    f32 curX = work->tilt.x;
    f32 curZ = work->tilt.z;

    if (curX < rotX) {
        work->tilt.x += D_800EB728_minigame;
        if (work->tilt.x > rotX) {
            work->tilt.x = rotX;
        }
    } else if (curX > rotX) {
        work->tilt.x -= D_800EB728_minigame;
        if (work->tilt.x < rotX) {
            work->tilt.x = rotX;
        }
    }
    if (curZ < rotZ) {
        work->tilt.z += D_800EB728_minigame;
        if (work->tilt.z > rotZ) {
            work->tilt.z = rotZ;
        }
    } else if (curZ > rotZ) {
        work->tilt.z -= D_800EB728_minigame;
        if (work->tilt.z < rotZ) {
            work->tilt.z = rotZ;
        }
    }
    obj->rot.x = work->tilt.x;
    obj->rot.z = work->tilt.z;
}

// Adds the floor's movement to this frame's movement.
void MgItemPushAdd(MinigameItemPhysWork *work) {
    if (fabs(work->rideX) > 1.0) {
        D_800EBE2C_minigame += work->rideX * work->rideScale;
    }
    if (fabs(work->rideZ) > 1.0) {
        D_800EC5D8_minigame += work->rideZ * work->rideScale;
    }
}

// Slows the item by the friction of the floor it is on, unless speedFunc takes over.
void MgItemSpeedUpdate(omObjData *obj) {
    MinigameItemPhysWork *work = obj->data;
    MinigameItemFloorWork *target;

    if (work->floorBox == -1) {
        return;
    }
    if (work->speedFunc != NULL && work->speedFunc(obj) == 1) {
        return;
    }
    target = D_800EC1C0_minigame[work->floorBox]->data;
    if (target->speed != 0.0f) {
        work->speed = work->speed - target->speed;
    } else {
        work->speed = work->speed - D_800EB740_minigame;
    }
    if (work->speed < D_800EB770_minigame) {
        work->speed = D_800EB770_minigame;
    }
    if (work->speed > D_800EB724_minigame) {
        work->speed = D_800EB724_minigame;
    }
}

// Turns the object to face its movement.
void MgItemAngleUpdate(omObjData *obj) {
    MinigameItemPhysWork *work = obj->data;
    Vec dir;

    if (work->angleFunc != NULL && work->angleFunc(obj) == 1) {
        return;
    }
    dir.x = -D_800EBE2C_minigame;
    dir.y = 0.0f;
    dir.z = -D_800EC5D8_minigame;
    HuVecNormalizeCheck(&dir);
    dir.x = sindf(work->angle) - dir.x / 20.0f;
    dir.z = cosdf(work->angle) - dir.z / 20.0f;
    work->angle = atan2df(dir.x, dir.z);
}

f32 MgItemFloorHeightGet(omObjData *obj, Vec *pos, Vec *normal);
void MgItemShadowUpdate(omObjData *obj, f32 x, f32 y, f32 z, f32 floorY, Vec *normal);

// Finds the floor under the object and updates its shadow.
f32 MgItemFloorCheck(omObjData *obj, Vec *pos) {
    MinigameItemPhysWork *work = obj->data;
    f32 y = pos->y;
    Vec normal;
    f32 floorY = MgItemFloorHeightGet(obj, pos, &normal);
    f32 result = floorY;

    if (result < y - work->height || y + work->height <= result) {
        if (work->velY == 1000.0f) {
            work->velY = 0.0f;
        }
        result = y;
    }
    MgItemShadowUpdate(obj, pos->x, result, pos->z, floorY, &normal);
    return result;
}

void MgShadowConform(s16, Vec *);

// Draws the shadow, smaller the higher the object is.
void MgItemShadowUpdate(omObjData *obj, f32 x, f32 y, f32 z, f32 ground, Vec *normal) {
    MinigameItemPhysWork *work = obj->data;
    f32 scale = 1.0f;
    f32 dy;

    if (obj->model[1] != 0) {
        dy = y - ground;
        if (dy != 0.0f) {
            if (dy > 400.0f) {
                scale = 0.6f;
            } else {
                scale = 1.0 - fabs(dy) / 1000.0;
            }
            work->floorBox = -1;
        }
        Hu3DModelPosSet(obj->model[1], x, ground + 5.0f, z);
        Hu3DModelScaleSet(obj->model[1], scale, 1.0f, scale);
        MgShadowConform(obj->model[1], normal);
    }
}

extern u16 D_800EBE28_minigame;
extern f32 D_800EC240_minigame[];
extern f32 D_800EBE30_minigame[];
extern s32 D_800EBEB0_minigame[];
void HuVecFaceNormal(s16 *, s16 *, s16 *, Vec *);
f32 HuFaceHeightGet(f32, f32, f32, s16 (*)[3], s16 *);
void Hu3DGridHitCheck(s16, void *, void *, f32 *);
s16 *Hu3DGridHitListNext(s32 *);
void MgTriHeightGet(f32, f32, f32, s16 (*)[3], s16 *, Vec *, Vec *);
void MgFaceCallInsideCheck(void);
void MgObjMtxInvGet(f32 *, f32 *, f32 *, omObjData *);
void MgMtxRotVec(f32 *, Vec *);
void MgMtxMultVec(f32 *, Vec *);
void MgMtxMultVecY(f32 *, Vec *);
s32 MgAreaCheck(HmfModelData_Unk64_Unk60_Struct *, Vec *);
s32 MgPlayerAreaCheck(Vec *, MinigameItemFloorWork *);

// Height and normal of the floor under a point.
f32 MgItemFloorHeightGet(omObjData *obj, Vec *pos, Vec *normal) {
    Vec local;
    f32 unused[8];
    Vec v;
    Vec dir;
    MinigameItemPhysWork *work;
    MinigameItemFloorWork *floor;
    omObjData *target;
    s16(*verts)[3];
    s16 *face;
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;
    f32 top;
    f32 height;
    s16 model;
    s16 i;
    u8 rotated;

    work = obj->data;
    top = -65536.0f;
    work->floorBox = -1;
    for (i = 0; i < D_800EBE28_minigame; i++) {
        target = D_800EC1C0_minigame[i];
        floor = target->data;
        if (work->hitFlags[i] & 1) {
            continue;
        }
        local.x = x;
        local.y = y;
        local.z = z;
        MgObjMtxInvGet(D_800EC240_minigame, D_800EBE30_minigame, &local.x, target);
        if ((floor->flags & 4) && !MgAreaCheck(HmfModelData[target->model[0]].hmf->unk60, &local)) {
            continue;
        }
        if (floor->flags & 0x7A) {
            if ((floor->flags & 0x50) && !MgPlayerAreaCheck(&local, floor)) {
                continue;
            }
            height = floor->floorY;
            if (target->trans.x != 0.0f || target->trans.y != 0.0f || target->trans.z != 0.0f || target->rot.x != 0.0f || target->rot.y != 0.0f || target->rot.z != 0.0f) {
                local.y = height;
                MgMtxMultVecY(D_800EC240_minigame, &local);
                height = local.y;
                if (height >= top && height < y + 150.0f) {
                    top = height;
                    work->floorBox = i;
                    if (normal != NULL) {
                        v.x = 0.0f;
                        v.y = 1.0f;
                        v.z = 0.0f;
                        MgMtxRotVec(D_800EC240_minigame, &v);
                        normal->x = v.x;
                        normal->y = v.y;
                        normal->z = v.z;
                        HuVecNormalizeCheck(normal);
                    }
                }
            } else {
                if (height >= top && height < y + 150.0f) {
                    top = height;
                    work->floorBox = i;
                    if (normal != NULL) {
                        normal->x = 0.0f;
                        normal->y = 1.0f;
                        normal->z = 0.0f;
                    }
                }
            }
        } else {
            model = target->model[0];
            verts = (s16(*)[3])HmfModelData[model].hmf->unk50;
            Hu3DGridHitCheck(model, D_800EBEB0_minigame, MgFaceCallInsideCheck, &local.x);
            face = Hu3DGridHitListNext(D_800EBEB0_minigame);
            while (face != NULL) {
                rotated = 0;
                if (HmfModelData[model].pos.x != 0.0f || HmfModelData[model].pos.y != 0.0f || HmfModelData[model].pos.z != 0.0f || HmfModelData[model].rot.x != 0.0f || HmfModelData[model].rot.y != 0.0f || HmfModelData[model].rot.z != 0.0f) {
                    v.x = x;
                    v.y = y + 10.0f;
                    v.z = z;
                    MgMtxMultVec(D_800EBE30_minigame, &v);
                    dir.x = v.x - local.x;
                    dir.y = v.y - local.y;
                    dir.z = v.z - local.z;
                    HuVecNormalizeCheck(&dir);
                    MgTriHeightGet(local.x, local.y, local.z, verts, face, &dir, &local);
                    MgMtxMultVecY(D_800EC240_minigame, &local);
                    height = local.y;
                    rotated = 1;
                } else {
                    height = HuFaceHeightGet(local.x, local.y, local.z, verts, face);
                }
                if (height >= top && height < y + 150.0f) {
                    top = height;
                    work->floorBox = i;
                    if (normal != NULL) {
                        HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], normal);
                        if (rotated == 1) {
                            v.x = normal->x;
                            v.y = normal->y;
                            v.z = normal->z;
                            MgMtxRotVec(D_800EC240_minigame, &v);
                            normal->x = v.x;
                            normal->y = v.y;
                            normal->z = v.z;
                            HuVecNormalizeCheck(normal);
                        }
                    }
                }
                face = Hu3DGridHitListNext(D_800EBEB0_minigame);
            }
        }
    }
    MgItemRideUpdate(obj, normal);
    return top;
}

// Pushes apart from other objects.
void MgItemObjPush(omObjData *obj, f32 x, f32 y, f32 z) {
    MinigameItemPhysWork *work = obj->data;
    MinigameItemPhysWork *other;
    omObjData *target;
    f32 dx;
    f32 dz;
    f32 dist;
    s32 i;

    if ((work->unk52 & 7) == 0) {
        for (i = 0; i < D_800EC280_minigame; i++) {
            target = D_800EC598_minigame[i];
            other = target->data;
            dx = target->trans.x - (x + D_800EBE2C_minigame);
            dz = target->trans.z - (z + D_800EC5D8_minigame);
            dist = HuSqrtf(dx * dx + dz * dz) - (work->radius + other->radius);
            /* This single-pass loop has no effect of its own; it is needed to match. */
            do {
                if (dist < 0.0f && work->velY == 1000.0f && other->velY == 1000.0f) {
                    MgPlayerPushAdd(dx, dz, dist);
                }
            } while (0);
        }
    }
}

typedef struct MinigameHitWork {
    /* 0x00 */ u8 flags[0x34];
    /* 0x34 */ f32 height;
    /* 0x38 */ char unk38[0x10];
    /* 0x48 */ f32 radius;
} MinigameHitWork;

typedef struct MinigameWallWork {
    /* 0x00 */ char unk00[6];
    /* 0x06 */ u16 flags;
} MinigameWallWork;

extern s16 D_800EB736_minigame;
extern u16 D_800EBE28_minigame;
extern omObjData *D_800EC1C0_minigame[];
extern Vec D_800EC298_minigame[];
extern f32 D_800EC240_minigame[];
extern f32 D_800EBE30_minigame[];
extern s32 D_800EBEB0_minigame[];
void Hu3DGridHitCheck(s16, void *, void *, f32 *);
void MgMeshWallCollideMtx(void);
void MgBoxCollide(omObjData *, f32 *, f32 *);
void MgCircleInCollide(omObjData *, f32 *);
void MgCylinderCollide(omObjData *, f32 *, f32);
void MgBoxWallCollide(omObjData *, f32 *, f32 *, f32);
void MgObjMtxInvGet(f32 *, f32 *, f32 *, omObjData *);
void MgMtxRotVec(f32 *, Vec *);
s32 MgAreaCheckMargin(HmfModelData_Unk64_Unk60_Struct *, f32 *, f32);
void MgItemWallBounce(omObjData *);

// Collides with walls, boxes and cylinders.
void MgItemWallCheck(omObjData *obj, f32 *pos) {
    f32 center[4];
    f32 local[4];
    f32 world[3];
    MinigameHitWork *work = obj->data;
    MinigameWallWork *wall;
    omObjData *target;
    s16 count;
    s16 i;

    center[0] = pos[0];
    center[1] = work->height / 2.0f + pos[1];
    center[2] = pos[2];
    center[3] = pos[3];
    D_800EB736_minigame = 0;
    for (i = 0; i < D_800EBE28_minigame; i++) {
        target = D_800EC1C0_minigame[i];
        wall = target->data;
        if ((wall->flags & 2) || (work->flags[i] & 1)) {
            continue;
        }
        count = D_800EB736_minigame;
        local[0] = world[0] = pos[0];
        local[1] = world[1] = work->height / 2.0f + pos[1];
        local[2] = world[2] = pos[2];
        local[3] = center[3] = pos[3];
        MgObjMtxInvGet(D_800EC240_minigame, D_800EBE30_minigame, local, target);
        if ((wall->flags & 4) && !MgAreaCheckMargin(HmfModelData[target->model[0]].hmf->unk60, local, work->radius)) {
            continue;
        }
        if (wall->flags & 8) {
            local[0] += D_800EBE2C_minigame;
            local[1] += D_800EC5D8_minigame;
            MgBoxCollide(target, local, world);
        } else if (wall->flags & 0x10) {
            local[0] += D_800EBE2C_minigame;
            local[1] += D_800EC5D8_minigame;
            MgBoxWallCollide(target, local, world, work->height / 2.0f);
        } else if (wall->flags & 0x20) {
            local[0] += D_800EBE2C_minigame;
            local[1] += D_800EC5D8_minigame;
            MgCircleInCollide(target, local);
        } else if (wall->flags & 0x40) {
            local[0] += D_800EBE2C_minigame;
            local[1] += D_800EC5D8_minigame;
            MgCylinderCollide(target, local, work->height / 2.0f);
        } else {
            Hu3DGridHitCheck(D_800EC1C0_minigame[i]->model[0], D_800EBEB0_minigame, MgMeshWallCollideMtx, local);
        }
        if (count != D_800EB736_minigame) {
            MgMtxRotVec(D_800EC240_minigame, &D_800EC298_minigame[count]);
        }
    }
    MgItemWallBounce(obj);
}

extern s16 D_800EB736_minigame;
extern Vec D_800EC298_minigame[];
f32 HuVecDot3F(Vec *, Vec *);

// Reflects the movement off the last wall hit.
void MgItemWallBounce(omObjData *obj) {
    MinigameItemPhysWork *work;
    Vec normal;
    Vec dir;
    Vec out;
    f32 dot;

    if (D_800EB736_minigame != 0) {
        work = obj->data;
        if (work->hitFunc != NULL && work->hitFunc(obj) == 1) {
            return;
        }
        normal.x = D_800EC298_minigame[0].x;
        normal.y = dir.y = 0.0f;
        normal.z = D_800EC298_minigame[0].z;
        dir.x = sindf(work->angle + 180.0f);
        dir.z = cosdf(work->angle + 180.0f);
        dot = HuVecDot3F(&normal, &dir);
        normal.x = dot * normal.x;
        normal.z = dot * normal.z;
        HuVecSubtract(&out, &normal, &dir);
        HuVecAdd(&out, &normal, &out);
        work->angle = atan2df(out.x, out.z);
        work->speed *= 0.8f;
    }
}

// Counts the object's lifetime.
void MgItemTimerUpdate(omObjData *obj) {
    MinigameItemPhysWork *work = obj->data;
    s32 left;

    work->timer++;
    if (work->timerFunc != NULL && work->timerFunc(obj) == 1) {
        return;
    }
    if (work->limit > 0) {
        left = work->limit - work->timer;
        if (left < 45) {
            switch (left & 2) {
                case 0:
                    Hu3DModelAttrChange(obj->model[0], 4, 4);
                    break;
                case 2:
                    Hu3DModelAttrChange(obj->model[0], 4, 0);
                    break;
            }
            if (work->limit <= work->timer) {
                work->aliveF = 0;
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
            }
        }
    }
}

// A player picks the object up.
void MgItemGet(omObjData *playerObj, omObjData *obj) {
    MinigameItemWork *work = obj->data;
    MinigamePlayerWork *player = playerObj->data;
    u8 sprite;
    u8 model;
    s16 spriteNo;

    if (work->getFunc == NULL || work->getFunc(playerObj, obj) != 1) {
        sprite = work->sprite;
        model = obj->model[3];
        Hu3DModelAttrChange(model, 4, 0);
        spriteNo = sprite;
        HmfSprFrameSet(spriteNo, 0);
        HmfSprAttrChange(spriteNo, 4, 4);
        Hu3DModelPosSet(model, obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(model, 5.0f, 5.0f, 5.0f);
        switch (work->kind) {
            case 3:
                GwPlayer[player->player].gameCoin += 1;
                HuAudFXPlay(0);
                break;
            case 4:
                GwPlayer[player->player].gameCoin += 3;
                HuAudFXPlay(0);
                break;
            case 5:
                GwPlayer[player->player].gameCoin += 2;
                HuAudFXPlay(0);
                break;
            case 6:
                GwPlayer[player->player].gameCoin += 5;
                HuAudFXPlay(0);
                omVibrate(player->player, 2, 3, 10);
                break;
        }
        work->aliveF = 0;
        work->timer = 0;
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
    }
}

typedef struct MinigameItemInitWork {
    /* 0x00 */ char unk00[0x24];
    /* 0x24 */ u8 sprite;
    /* 0x25 */ char unk25[0xF];
    /* 0x34 */ f32 height;
    /* 0x38 */ char unk38[4];
    /* 0x3C */ s32 angle;
    /* 0x40 */ s32 speed;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ f32 radius;
    /* 0x4C */ char unk4C[4];
    /* 0x50 */ s16 flags;
    /* 0x52 */ s8 kind;
    /* 0x53 */ char unk53[0x25];
    /* 0x78 */ s32 timer;
    /* 0x7C */ s32 limit;
    /* 0x80 */ char unk80[4];
    /* 0x84 */ s32 params[9];
    /* 0xA8 */ void *unkA8;
} MinigameItemInitWork; // sizeof 0xAC
extern u8 D_800EB739_minigame;
s16 ModelRead2(s32, s32);

void MgObjSpriteModelSet(omObjData *, s32, s32, s32);
void MgObjSpriteModelAdd(omObjData *, s32, s32, s32, s32);
void MgObjScaleSet(omObjData *, f32, f32, f32);
#define ALLOC_WORK(dst, size)             \
    do {                                  \
        dst = HuMemAllocTag(size, 31000); \
        memset(dst, 0, size);             \
    } while (0)

// Allocates the work and loads the sprite or model for one kind of object.
void MgItemCreate(omObjData *obj, s32 kind) {
    MinigameItemInitWork *work;
    s32 i;
    s32 anim = 0x299;

    ALLOC_WORK(obj->data, sizeof(MinigameItemInitWork));
    work = obj->data;
    work->unkA8 = HuMemAllocTag(4, 31000);
    if (kind == 3) {
        MgObjSpriteModelSet(obj, 10, 0x689, 8);
        MgObjSpriteModelAdd(obj, 3, 12, anim | 0x400, 8);
        HmfSprAlphaSet(work->sprite, 240);
        HmfSprColorSet(work->sprite, 255, 255, 134);
    }
    if (D_800EB739_minigame == 0) {
        obj->model[1] = ModelRead2(0, anim);
    } else {
        obj->model[1] = ModelRead2(9, anim);
    }
    work->unk44 = 0;
    work->radius = 20.0f;
    work->height = 50.0f;
    work->angle = 0;
    work->timer = 0;
    work->kind = kind;
    work->limit = 300;
    work->flags = 0;
    work->speed = 0;
    MgObjScaleSet(obj, 2.0f, 2.0f, 2.0f);
    for (i = 0; i < 9; i++) {
        work->params[i] = 0;
    }
}

// Sets an object flying when its holder lets it go (best guess).
void MgItemThrow(omObjData *src, omObjData *dst) {
    MinigameItemPhysWork *dstWork = dst->data;
    MinigameItemPhysWork *srcWork = src->data;

    if (dstWork->followFunc != NULL && dstWork->followFunc(src) == 1) {
        return;
    }
    dstWork->velY = -D_800EB744_minigame * 0.6f;
    dstWork->angle = srcWork->angle;
    dstWork->speed = srcWork->speed;
    if (dstWork->speed < D_800EB760_minigame) {
        dstWork->speed = D_800EB760_minigame;
    }
    dstWork->unk80 = 0;
    dst->trans.x = src->trans.x;
    dst->trans.y = srcWork->height + dstWork->radius + src->trans.y;
    dst->trans.z = src->trans.z;
}

// Stores one value in the object's table (best guess).
void MgItemParamSet(MinigameItemParams *item, s32 index, s32 value) {
    if (index < ARRAY_COUNT(item->params)) {
        item->params[index] = value;
    }
}
