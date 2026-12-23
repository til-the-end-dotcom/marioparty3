#include "common.h"
#include "../ovl_81_name/ovl_81.h"
#include "staff.h"

void HuParticleSetup(s16, s32, s32, void (*)(s16));
void HuParticleFlagSet(s16, s32, s32);
s32 HuParticleFlagGet(s16);
void HuParticleCountSet(s16, s32);
void staff_SetBurstPicture(s16, u32);
typedef struct Particle30 {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ char unk03[5];
    /* 0x08 */ f32 life;
    /* 0x0C */ Vec pos;
    /* 0x18 */ char unk18[0xC];
    /* 0x24 */ Vec vel;
} Particle30; // sizeof 0x30
Particle30 *staff_EmitSpark(s16 model, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, u8 r, u8 g, u8 b);
typedef struct StaffBurstParticle {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 size;
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 z;
    /* 0x18 */ f32 delay;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 targetX;
    /* 0x28 */ f32 targetY;
    /* 0x2C */ f32 used;
} StaffBurstParticle; // sizeof 0x30
void staff_UpdateBurst(s16 model);
void staff_UpdateTrail(s16 modelId);
typedef struct SplinePath {
    s16 n;
    s16 flags;
    s32 unk4;
    Vec *pos;
    f32 (*time)[2];
} SplinePath;
f32 HuCurveInterp(f32 *, f32 *, f32);
typedef struct StaffCast {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    s16 model;
    s16 motionModel;
    s16 faceAnim;
    s16 shadow;
} StaffCast;
typedef struct StaffFlyer {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ Vec circle; // x angle, y radius, z angle of the hop
    /* 0x24 */ f32 hopHeight;
    /* 0x28 */ s16 model;
    /* 0x2A */ s16 step;
} StaffFlyer; // sizeof 0x2C
typedef struct StaffFirework {
    /* 0x00 */ s32 picture;
    /* 0x04 */ s16 flags;
    /* 0x06 */ s16 burstTime;
    /* 0x08 */ s16 flightTime;
    /* 0x0A */ s16 nextFlightTime;
    /* 0x0C */ Vec target;
    /* 0x18 */ Vec start;
} StaffFirework;
typedef struct StaffModelDef {
    /* 0x00 */ s32 dataNum;
    /* 0x04 */ s32 attr;
    /* 0x08 */ char unk08[2];
    /* 0x0A */ s16 motion;
    /* 0x0C */ char unk0C[0x1C];
} StaffModelDef; // sizeof 0x28
void staff_ModelListCreate(StaffModelDef *, s16 *, s32);
void staff_YoshiMove(s16 *state, f32 *angle, f32 *rotY, StaffCast *statue);
void staff_FlyerMove(StaffFlyer *flyer);
void staff_FlyerCreate(StaffFlyer *actors);
void staff_CastCreate(StaffCast *cast);
extern f32 staff_CameraFov;
extern s8 staff_CameraFixedF;
extern StaffModelDef staff_CastSceneModelList[];
extern Vec staff_CameraFixedTarget;
extern Vec staff_CameraFixedEye;
extern f32 staff_CameraFar;
extern f32 staff_CameraNear;
typedef struct StaffPathHeader {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *segs;
} StaffPathHeader;
typedef struct StaffSpiralWork {
    char unk_00[0x18];
    s32 startX;
    f32 startY;
    s32 startZ;
    char unk_24[0x28];
} StaffSpiralWork;
void staff_SpiralSparksProcess(void);
typedef struct StaffFireworkWork {
    /* 0x00 */ u32 picture;
    /* 0x04 */ s16 flags;
    /* 0x06 */ s16 burstTime;
    /* 0x08 */ s16 flightTime;
    /* 0x0A */ s16 nextFlightTime;
    /* 0x0C */ Vec target;
    /* 0x18 */ Vec start;
    /* 0x24 */ Vec flyTarget;
    /* 0x30 */ Vec flyStart;
    /* 0x3C */ f32 swayX;
    /* 0x40 */ f32 swayY;
    /* 0x44 */ f32 swayZ;
    /* 0x48 */ f32 swayPhase;
} StaffFireworkWork; // sizeof 0x4C
void staff_FireworkProcess(void);
extern Vec staff_FlyerPosList[];
s32 staff_RandUpdate(void);
u32 staff_RandMod(u32 max);
void *HuMemAllocTag(s32, s16);
typedef struct PathSeg {
    f32 start;
    f32 end;
} PathSeg;
typedef struct PathInfo {
    s16 count;
    s16 flags;
    s32 unk4;
    Vec *pts;
    PathSeg *segs;
} PathInfo;

// Build a spline path through a list of points.
PathInfo *staff_PathCreate(Vec *pts, s16 flags) {
    PathInfo *info;
    Vec *a;
    Vec *b;
    PathSeg *seg;
    f32 total;
    f32 dist;
    f32 len;
    f32 end;
    f32 dx;
    f32 dy;
    f32 dz;
    s16 count;
    s16 i;

    info = HuMemAllocTag(sizeof(PathInfo), 0x7918);
    info->flags = flags;
    info->pts = pts;
    a = pts;
    b = pts + 1;
    total = 0.0f;
    count = 0;
    while (b->x != 9999.0f || b->y != 9999.0f || b->z != 9999.0f) {
        dx = b->x - a->x;
        dy = b->y - a->y;
        dz = b->z - a->z;
        total += HuSqrtf(dx * dx + dy * dy + dz * dz);
        count++;
        b++;
        a++;
    }
    if (flags & 1) {
        dx = pts->x - a->x;
        dy = pts->y - a->y;
        dz = pts->z - a->z;
        total += HuSqrtf(dx * dx + dy * dy + dz * dz);
    }
    count = count + 1;
    info->count = count;
    seg = HuMemAllocTag(count * sizeof(PathSeg), 0x7918);
    info->segs = seg;
    a = pts;
    b = pts + 1;
    dist = 0.0f;
    i = 0;
    while (i < count) {
        dx = b->x - a->x;
        dy = b->y - a->y;
        dz = b->z - a->z;
        if ((flags & 1) && i == count - 1) {
            dx = pts->x - a->x;
            dy = pts->y - a->y;
            dz = pts->z - a->z;
        }
        len = HuSqrtf(dx * dx + dy * dy + dz * dz);
        seg->start = dist / total;
        seg->end = end = (dist + len) / total;
        if (end > 1.0f) {
            seg->end = 1.0001f;
        }
        dist += len;
        i++;
        a++;
        b++;
        seg++;
    }
    return info;
}

// Get the position at a point along a path.
void staff_PathEval(SplinePath *sp, f32 t, Vec *out) {
    f32 p[4];
    f32 k[4];
    f32(*tm)[2];
    Vec *pos;
    f32 *tp;
    s16 i;

    if (t >= 1.0f) {
        out->x = sp->pos[sp->n - 1].x;
        out->y = sp->pos[sp->n - 1].y;
        out->z = sp->pos[sp->n - 1].z;
        return;
    }
    tm = sp->time;
    for (i = 0; i < sp->n; i++, tm++) {
        if (t <= tm[0][0]) {
            break;
        }
    }
    i--;
    if (i < 0) {
        i = 0;
    }
    if (i >= sp->n - 1) {
        i--;
    }
    tm = sp->time;
    if (sp->flags & 1) {
        if (i == 0) {
            k[0] = -(1.0f - tm[sp->n - 1][0]);
        } else {
            k[0] = tm[i - 1][0];
        }
        k[1] = tm[i][0];
        if (i >= sp->n - 1) {
            k[2] = tm[sp->n - 1][1];
        } else {
            k[2] = tm[i + 1][0];
        }
        if (i + 1 >= sp->n - 1) {
            k[3] = tm[sp->n - 1][1];
        } else {
            k[3] = tm[i + 2][0];
        }
        pos = sp->pos;
        if (i == 0) {
            p[0] = pos[sp->n - 1].x;
        } else {
            p[0] = pos[i - 1].x;
        }
        p[1] = pos[i].x;
        if (i >= sp->n - 1) {
            p[2] = pos[0].x;
        } else {
            p[2] = pos[i + 1].x;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[0].x;
        } else {
            p[3] = pos[i + 2].x;
        }
        out->x = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[sp->n - 1].y;
        } else {
            p[0] = pos[i - 1].y;
        }
        p[1] = pos[i].y;
        if (i >= sp->n - 1) {
            p[2] = pos[0].y;
        } else {
            p[2] = pos[i + 1].y;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[0].y;
        } else {
            p[3] = pos[i + 2].y;
        }
        out->y = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[sp->n - 1].z;
        } else {
            p[0] = pos[i - 1].z;
        }
        p[1] = pos[i].z;
        if (i >= sp->n - 1) {
            p[2] = pos[0].z;
        } else {
            p[2] = pos[i + 1].z;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[0].z;
        } else {
            p[3] = pos[i + 2].z;
        }
    } else {
        if (i == 0) {
            k[0] = -1.0f;
        } else {
            k[0] = tm[i - 1][0];
        }
        k[1] = tm[i][0];
        if (i >= sp->n - 1) {
            k[2] = tm[sp->n - 1][1];
        } else {
            k[2] = tm[i + 1][0];
        }
        if (i + 1 >= sp->n - 1) {
            k[3] = tm[sp->n - 1][1];
        } else {
            k[3] = tm[i + 2][0];
        }
        pos = sp->pos;
        if (i == 0) {
            p[0] = pos[0].x;
        } else {
            p[0] = pos[i - 1].x;
        }
        p[1] = pos[i].x;
        if (i >= sp->n - 1) {
            p[2] = pos[sp->n - 1].x;
        } else {
            p[2] = pos[i + 1].x;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[sp->n - 1].x;
        } else {
            p[3] = pos[i + 2].x;
        }
        out->x = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[0].y;
        } else {
            p[0] = pos[i - 1].y;
        }
        p[1] = pos[i].y;
        if (i >= sp->n - 1) {
            p[2] = pos[sp->n - 1].y;
        } else {
            p[2] = pos[i + 1].y;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[sp->n - 1].y;
        } else {
            p[3] = pos[i + 2].y;
        }
        out->y = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[0].z;
        } else {
            p[0] = pos[i - 1].z;
        }
        p[1] = pos[i].z;
        if (i >= sp->n - 1) {
            p[2] = pos[sp->n - 1].z;
        } else {
            p[2] = pos[i + 1].z;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[sp->n - 1].z;
        } else {
            p[3] = pos[i + 2].z;
        }
    }
    out->z = HuCurveInterp(p, k, t);
}

// Free a path.
void staff_PathFree(StaffPathHeader *path) {
    HuMemFree(path->segs);
    HuMemFree(path);
}

// Get a point on a circle from an angle.
void staff_CirclePosGet(Vec *out, Vec *center, f32 angle) {
    f32 x = cosdf(angle) * 1235.0f;
    f32 y = sindf(angle) * 880.0f;

    x += center->x;
    y += center->y;
    out->x = x;
    out->y = y;
    out->z = center->z;
}

extern s32 staff_CircleModelList[2];
extern Vec staff_CircleCenterList[2];
extern f32 staff_CircleLimitList[2];

// Process: bring Tumble and the Millennium Star round on two arcs.
void staff_CircleModelsProc(void) {
    f32 rot = 0.0f;
    s16 *state = HuPrcCurrentGet()->user_data;
    f32 angle[2];
    f32 speed[2];
    Vec pos;
    s16 model[2];
    s16 m;
    s16 cur;
    s32 i;

    for (i = 0; i < 2; i++) {
        m = ModelRead3(staff_CircleModelList[i], 0x2A9);
        model[i] = m;
        Hu3DMotionAttrChange(m, -1, 2);
        angle[i] = 270.0f;
        staff_CirclePosGet(&pos, &staff_CircleCenterList[i], angle[i]);
        Hu3DModelPosSet(m, pos.x, pos.y, pos.z);
    }
    HuAuraCreateDefault(m);
    cur = 0;
    speed[0] = speed[1] = 0.0f;
    while (cur >= 0) {
        if (cur != *state) {
            switch (*state) {
                case 0:
                    break;
                case 1:
                    speed[1] = -3.0f;
                    break;
                case 2:
                    speed[0] = 3.0f;
                    break;
                case 3:
                    cur = -1;
                    continue;
            }
            cur = *state;
        }
        for (i = 0; i < 2; i++) {
            if (speed[i] == 0.0f) {
                continue;
            }
            angle[i] += speed[i];
            m = 0;
            if (speed[i] < 0.0f) {
                if (angle[i] <= staff_CircleLimitList[i]) {
                    m = 1;
                }
            } else if (angle[i] >= staff_CircleLimitList[i]) {
                m++;
            }
            if (m) {
                angle[i] = staff_CircleLimitList[i];
                speed[i] = 0.0f;
                (*state)++;
            }
            staff_CirclePosGet(&pos, &staff_CircleCenterList[i], angle[i]);
            Hu3DModelPosSet(model[i], pos.x, pos.y, pos.z);
            switch (i) {
                case 0:
                    rot = angle[i];
                    break;
                case 1:
                    rot = angle[i] - 180.0f;
                    break;
            }
            Hu3DModelRotSet(model[i], 0.0f, 0.0f, rot);
        }
        HuPrcVSleep();
    }
    HuAuraKill(model[1]);
    Hu3DModelKill(model[0]);
    Hu3DModelKill(model[1]);
    HuPrcVSleep();
    *state = -1;
    omDelPrcObj(NULL);
    while (1) {
        HuPrcVSleep();
    }
}

extern s32 staff_PathPointList[];
extern s32 staff_PathPointList2[];
PathInfo *staff_PathCreate(Vec *pts, s16 flags);

// Process: fly the figure of light from the Story Mode ending (model 0xA015F, a body with eyes and
// a rainbow aura) in along one path and out along another.
void staff_PathModelProc(void) {
    f32 t;
    s16 *state = HuPrcCurrentGet()->user_data;
    s16 cur;
    s16 model;
    SplinePath *path;
    SplinePath *path2;
    Vec pos;
    f32 angle;
    f32 speed;
    f32 target;
    f32 rotSpeed;
    f32 rot;
    s32 done;

    model = ModelRead3(0xA015F, 0x2A9);
    Hu3DMotionAttrChange(model, -1, 2);
    path = staff_PathCreate(staff_PathPointList, 0);
    path2 = staff_PathCreate(staff_PathPointList2, 0);
    staff_PathEval(path, 0.0f, &pos);
    Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
    cur = 0;
    angle = 0.0f;
    speed = angle;
    target = angle;
    rotSpeed = target;
    rot = target;
    while (cur >= 0) {
        if (cur != *state) {
            switch (*state) {
                case 0:
                    break;
                case -1:
                    cur = -1;
                    continue;
                case 1:
                    if (path != NULL) {
                        angle = 180.0f;
                        speed = 0.75f;
                        target = 8.0f;
                        rot = 0.0f;
                        rotSpeed = 0.033333335f;
                    }
                    break;
                case 2:
                    if (path == NULL && path2 != NULL) {
                        path = path2;
                        angle = 180.0f;
                        speed = 2.0f;
                        target = 0.0f;
                        rot = 8.0f;
                        rotSpeed = -0.08888889f;
                        path2 = NULL;
                    }
                    break;
            }
            cur = *state;
        }
        if (speed != 0.0f) {
            angle += speed;
            done = 0;
            if (angle >= 360.0f) {
                angle = 0.0f;
                speed = angle;
                done = 1;
            }
            t = cosdf(angle);
            t += 1.0f;
            staff_PathEval(path, t * 0.5f, &pos);
            Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
            if (done) {
                staff_PathFree((StaffPathHeader *)path);
                path = NULL;
                *state = 0;
            }
        }
        if (rotSpeed != 0.0f) {
            rot += rotSpeed;
            done = 0;
            if (rotSpeed < 0.0f) {
                if (rot <= target) {
                    done = 1;
                }
            } else if (rot >= target) {
                done++;
            }
            if (done) {
                rotSpeed = 0.0f;
                rot = target;
            }
            Hu3DModelRotSet(model, 0.0f, rot, 0.0f);
        }
        HuPrcVSleep();
    }
    Hu3DModelKill(model);
    *state = 0;
    omDelPrcObj(NULL);
    while (1) {
        HuPrcVSleep();
    }
}

typedef struct StaffActorSlot {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ s16 model;
    /* 0x1E */ char unk1E[0x1C];
    /* 0x3A */ s16 flags;
} StaffActorSlot; // sizeof 0x3C

// Mark the actor that owns a model for replacement, once it has been shown; the actor process
// then loads the next one from the table into its place.
void staff_ActorRetire(void *proc, s16 model) {
    StaffActorSlot *entry = **(StaffActorSlot ***)((u8 *)proc + 0x8C);
    s32 i;

    for (i = 0; i < 3; i++, entry++) {
        if (entry->flags == 3 && entry->model == model) {
            break;
        }
    }
    if (i < 3) {
        entry->flags |= 4;
    }
}

typedef struct StaffVec16 {
    s16 x;
    s16 y;
    s16 z;
} StaffVec16;
typedef struct StaffActorDef {
    /* 0x00 */ f32 scale;
    /* 0x04 */ s32 file;
    /* 0x08 */ s32 motFile;
    /* 0x0C */ StaffVec16 pos;
    /* 0x12 */ u16 kind;
    /* 0x14 */ s16 param;
    /* 0x16 */ s16 anim;
} StaffActorDef; // sizeof 0x18
typedef struct StaffActor {
    /* 0x00 */ Vec base;
    /* 0x0c */ f32 angle;
    /* 0x10 */ f32 offsetY;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 phase;
    /* 0x1c */ s16 model;
    /* 0x1e */ s16 mot;
    /* 0x20 */ s16 faceAnim;
    /* 0x22 */ StaffVec16 pos;
    /* 0x28 */ s16 parts[4];
    /* 0x30 */ s16 partAnim;
    /* 0x32 */ s16 anim;
    /* 0x34 */ u16 kind;
    /* 0x36 */ s16 step;
    /* 0x38 */ s16 timer;
    /* 0x3a */ s16 flags;
} StaffActor; // sizeof 0x3C
typedef struct StaffActorWork {
    /* 0x00 */ StaffActor *actors;
    /* 0x04 */ s16 state;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ s16 next;
    /* 0x0A */ char unk0A[2];
} StaffActorWork; // sizeof 0xC
extern s16 staff_PartOffsetList[];

// Give the next of the three actors to a page entry: show its models at pos plus the actor's own
// offset, and return its number (-1 if it is not ready).
s16 staff_ActorAttach(Process *proc, s16 *model, s16 *mot, Vec *pos) {
    StaffActorWork *work = proc->user_data;
    s16 index = work->next;
    StaffActor *actor = &work->actors[index];
    f32 x;
    f32 y;
    f32 z;
    s16 part;
    s32 i;

    if (actor->flags == 0) {
        *model = -1;
        *mot = -1;
        return -1;
    }
    actor->flags |= 2;
    *model = actor->model;
    *mot = actor->mot;
    actor->base = *pos;
    x = pos->x + actor->pos.x;
    y = pos->y + actor->pos.y;
    z = pos->z + actor->pos.z;
    switch ((s16)actor->kind) {
        case 4:
            Hu3DModelPosSet(actor->model, x - actor->step, y, z);
            Hu3DModelAttrChange(actor->model, 4, 0);
            Hu3DModelPosSet(actor->parts[0], x + actor->step, y, z);
            Hu3DModelAttrChange(actor->parts[0], 4, 0);
            break;
        case 7:
            Hu3DModelPosSet(actor->model, x, y, z);
            Hu3DModelAttrChange(actor->model, 4, 0);
            for (i = 0; i < 4; i++) {
                part = actor->parts[i];
                Hu3DModelPosSet(part, x + staff_PartOffsetList[i], y, z);
                Hu3DModelAttrChange(part, 4, 0);
            }
            break;
        case 8:
            Hu3DModelPosSet(actor->model, x - actor->step, y, z);
            Hu3DModelAttrChange(actor->model, 4, 0);
            Hu3DModelPosSet(actor->parts[0], x + actor->step, y, z);
            Hu3DModelAttrChange(actor->parts[0], 4, 0);
            break;
        case 10:
            Hu3DModelPosSet(actor->model, x - actor->step, y, z);
            Hu3DModelAttrChange(actor->model, 4, 0);
            Hu3DModelPosSet(actor->parts[0], x + actor->step, y, z);
            Hu3DModelAttrChange(actor->parts[0], 4, 0);
            break;
        case 0:
        default:
            Hu3DModelPosSet(actor->model, x, y, z);
            Hu3DModelAttrChange(actor->model, 4, 0);
            break;
    }
    if (++work->next >= 3) {
        work->next = 0;
    }
    return index;
}

// Move the base position of the actor that owns a model.
void staff_ActorFollow(void *proc, s16 model, Vec *pos) {
    StaffActorSlot *entry = **(StaffActorSlot ***)((u8 *)proc + 0x8C);
    s32 i;

    for (i = 0; i < 3; i++, entry++) {
        if (entry->flags == 3 && entry->model == model) {
            break;
        }
    }
    if (i < 3) {
        *(Vec *)entry = *pos;
    }
}

typedef struct StaffAnimDef {
    /* 0x00 */ s32 file;
    /* 0x04 */ char *name;
} StaffAnimDef;
extern StaffAnimDef staff_ActorAnimList[];
u16 MotionModelRead(s32 file);

// Create the actors listed in a table.
StaffActorDef *staff_ActorListCreate(StaffActor *actor, StaffActorDef *def) {
    void *data;
    s16 model;
    s16 mot;
    s16 hasAnim;
    s32 i;

    for (i = 0; i < 3; i++, actor++, def++) {
        hasAnim = FALSE;
        actor->flags = 1;
        actor->kind = def->kind;
        actor->pos = def->pos;
        model = ModelRead3(def->file, 0x2AD);
        Hu3DMotionAttrChange(model, -1, 2);
        Hu3DModelScaleSet(model, def->scale, def->scale, def->scale);
        actor->anim = -1;
        if (def->anim != 0) {
            i = def->anim - 1;
            hasAnim = TRUE;
            data = DataRead(staff_ActorAnimList[i].file);
            actor->anim = HmfAnimCreate(HmfModelData[model].hmf, data, 0, staff_ActorAnimList[i].name);
            HuMemMemoryFreePerm(data);
        }
        if (def->motFile != 0) {
            mot = MotionModelRead(def->motFile);
            Hu3DMotionCopy(model, mot);
            Hu3DMotionAttrChange(model, -1, 2);
        } else {
            mot = -1;
        }
        actor->model = model;
        actor->mot = mot;
        if (hasAnim) {
            Hu3DModelRemakeStatic(model);
        }
        Hu3DModelDynamicFree(model);
    }
    return def;
}

StaffActorDef *staff_ActorDefApply(StaffActor *actor, StaffActorDef *def);
// Delete what an actor was showing and load the next table entry (a scale of 0 ends the table).
// The loading is spread over several frames.
StaffActorDef *staff_ActorDefApply(StaffActor *actor, StaffActorDef *def) {
    void *data;
    s16 model;
    s16 mot;
    s32 id;
    s32 child;
    s16 part;
    s16 link;
    s16 hasAnim;
    s32 i;

    actor->flags = 0;
    switch ((s16)actor->kind) {
        case 7:
            for (i = 0; i < 4; i++) {
                Hu3DModelKill(actor->parts[i]);
            }
            HmfAnimKill(actor->faceAnim);
            HmfAnimKill(actor->partAnim);
            break;
        case 4:
        case 8:
        case 10:
            Hu3DModelKill(actor->parts[0]);
            break;
        case 12:
            HuAuraKill(actor->model);
            break;
    }
    if (actor->anim >= 0) {
        HmfAnimKill(actor->anim);
    }
    if (actor->model >= 0) {
        Hu3DModelKill(actor->model);
    }
    if (actor->mot >= 0) {
        Hu3DModelKill(actor->mot);
    }
    actor->mot = actor->model = -1;
    HuPrcVSleep();
    if (def->scale == 0.0f) {
        return def;
    }
    actor->kind = def->kind;
    hasAnim = FALSE;
    data = DataRead(def->file);
    HuPrcVSleep();
    HuPrcVSleep();
    model = ((s32(*)(void *, u32))Hu3DModelCreate)(data, 0x2AD);
    actor->model = model;
    Hu3DMotionAttrChange(model, -1, 2);
    Hu3DModelScaleSet(model, def->scale, def->scale, def->scale);
    actor->pos = def->pos;
    HuPrcVSleep();
    HuPrcVSleep();
    actor->anim = -1;
    if (def->anim != 0) {
        i = def->anim - 1;
        hasAnim = TRUE;
        data = DataRead(staff_ActorAnimList[i].file);
        HuPrcVSleep();
        HuPrcVSleep();
        actor->anim = HmfAnimCreate(HmfModelData[model].hmf, data, 0, staff_ActorAnimList[i].name);
        HuMemMemoryFreePerm(data);
        HuPrcVSleep();
    }
    if (def->motFile != 0) {
        data = DataRead(def->motFile);
        HuPrcVSleep();
        HuPrcVSleep();
        id = ((s32(*)(void *, u32))Hu3DModelCreate)(data, 0x1D);
        mot = id;
        HuPrcVSleep();
        Hu3DMotionCopy(model, id);
        Hu3DMotionAttrChange(model, -1, 2);
        actor->mot = mot;
    }
    switch ((s16)actor->kind) {
        case 1:
            actor->step = 0;
            actor->angle = actor->offsetY = actor->unk14 = 0.0f;
            actor->phase = 90.0f;
            Hu3DModelRotSet(model, 0.0f, 90.0f, 0.0f);
            break;
        case 2:
            actor->step = 0;
            actor->timer = def->param;
            actor->phase = 0.0f;
            actor->angle = actor->offsetY = actor->unk14 = actor->phase;
            break;
        case 3:
            actor->phase = 0.0f;
            actor->step = 30;
            actor->angle = 0.0f;
            Hu3DModelColorChangeInit(model);
            Hu3DModelTPLvlSet(model, 255);
            break;
        case 4:
            actor->step = def->param;
            data = DataRead(0xA00C3);
            HuPrcVSleep();
            HuPrcVSleep();
            part = ((s32(*)(void *, u32))Hu3DModelCreate)(data, 0x2AD);
            actor->parts[0] = part;
            Hu3DModelScaleSet(part, def->scale, def->scale, def->scale);
            Hu3DMotionCopy(part, mot);
            Hu3DMotionAttrChange(part, -1, 2);
            HuPrcVSleep();
            Hu3DModelDynamicFree(part);
            HuPrcVSleep();
            break;
        case 5:
        case 11:
            actor->phase = 0.0f;
            break;
        case 6:
            actor->phase = actor->angle = actor->offsetY = actor->unk14 = 0.0f;
            actor->timer = 0;
            actor->step = 0;
            break;
        case 7:
            data = DataRead(0xA008C);
            HuPrcVSleep();
            HuPrcVSleep();
            hasAnim = TRUE;
            actor->faceAnim = HmfAnimCreate(HmfModelData[model].hmf, data, 0, "c201n_00_DEF");
            HmfAnimTimeSet(actor->faceAnim, 5);
            HuMemMemoryFreePerm(data);
            HuPrcVSleep();
            for (i = 0; i < 4; i++) {
                switch (i) {
                    case 0:
                        data = DataRead(def->file);
                        HuPrcVSleep();
                        HuPrcVSleep();
                        link = child = ((s32(*)(void *, u32))Hu3DModelCreate)(data, 0x2AD);
                        HuPrcVSleep();
                        data = DataRead(0xA008D);
                        HuPrcVSleep();
                        HuPrcVSleep();
                        actor->partAnim = HmfAnimCreate(HmfModelData[(s16)child].hmf, data, 0, "c201n_00_DEF");
                        HuMemMemoryFreePerm(data);
                        HuPrcVSleep();
                        HmfAnimTimeSet(actor->partAnim, 8);
                        Hu3DModelRemakeStatic(child);
                        Hu3DModelDynamicFree(child);
                        break;
                    case 1:
                        data = DataRead(def->file);
                        HuPrcVSleep();
                        HuPrcVSleep();
                        link = child = ((s32(*)(void *, u32))Hu3DModelCreate)(data, 0x2AD);
                        HuPrcVSleep();
                        data = DataRead(0xA008D);
                        HuPrcVSleep();
                        HuPrcVSleep();
                        actor->anim = HmfAnimCreate(HmfModelData[(s16)child].hmf, data, 0, "c201n_00_DEF");
                        HuMemMemoryFreePerm(data);
                        HuPrcVSleep();
                        Hu3DModelRemakeStatic(child);
                        Hu3DModelDynamicFree(child);
                        break;
                    case 2:
                        link = actor->parts[1];
                        link = Hu3DModelLink(link);
                        break;
                    case 3:
                        link = actor->parts[0];
                        link = Hu3DModelLink(link);
                        break;
                }
                actor->parts[i] = link;
                Hu3DMotionAttrChange(link, -1, 2);
                Hu3DModelScaleSet(link, def->scale, def->scale, def->scale);
                HuPrcVSleep();
            }
            HuPrcVSleep();
            HuPrcVSleep();
            break;
        case 8:
            part = Hu3DModelLink(model);
            actor->parts[0] = part;
            actor->step = def->param;
            Hu3DMotionAttrChange(part, -1, 2);
            Hu3DMotionTimeSet(part, D_800CCF58_main[HmfModelData[part].unk02].unk02 * 0.5f);
            Hu3DModelScaleSet(part, def->scale, def->scale, def->scale);
            Hu3DModelRotSet(model, -15.0f, 80.0f, 0.0f);
            Hu3DModelRotSet(part, -15.0f, -80.0f, 0.0f);
            break;
        case 10:
            part = Hu3DModelLink(model);
            actor->parts[0] = part;
            actor->step = def->param;
            Hu3DMotionAttrChange(part, -1, 2);
            Hu3DMotionTimeSet(part, D_800CCF58_main[HmfModelData[part].unk02].unk02 * 0.5f);
            Hu3DModelScaleSet(part, def->scale, def->scale, def->scale);
            Hu3DModelRotSet(model, 0.0f, -30.0f, 0.0f);
            Hu3DModelRotSet(part, 0.0f, 30.0f, 0.0f);
            break;
        case 12:
            HuAuraCreateDefault(model);
            break;
        case 9:
            Hu3DModelRotSet(model, -30.0f, def->param, 0.0f);
            break;
        case 0:
        default:
            if (def->param != 0) {
                Hu3DModelRotSet(model, 0.0f, def->param, 0.0f);
            }
            break;
    }
    if (hasAnim) {
        Hu3DModelRemakeStatic(model);
    }
    Hu3DModelDynamicFree(model);
    actor->flags = 1;
    def++;
    HuPrcVSleep();
    return def;
}

// Process: move the actors according to their kinds.
void staff_ActorMoveProc(void) {
    StaffActor *base;
    StaffActor *a;
    s32 i;
    s32 j;
    f32 x;
    f32 y;
    f32 z;
    f32 ang;
    f32 rot;
    f32 dx;
    f32 f;
    u16 model;

    base = HuPrcCurrentGet()->user_data;
    while (TRUE) {
        for (a = base, i = 0; i < 3; i++, a++) {
            if (a->flags != 3) {
                continue;
            }
            x = a->pos.x + a->base.x;
            y = a->pos.y + a->base.y;
            z = a->pos.z + a->base.z;
            model = a->model;
            switch ((s16)a->kind) {
                case 1:
                    ang = a->offsetY;
                    ang += 2.0f;
                    if (ang >= 360.0f) {
                        ang -= 360.0f;
                        a->step = 0;
                    }
                    a->offsetY = ang;
                    dx = sindf(ang) * 120.0f;
                    rot = a->phase;
                    switch (a->step) {
                        case 0:
                            if (ang > 60.0f) {
                                a->step++;
                            }
                            break;
                        case 1:
                            rot -= 6.0f;
                            if (rot <= -90.0f) {
                                rot = -90.0f;
                                a->step++;
                            }
                            break;
                        case 2:
                            if (ang > 240.0f) {
                                a->step++;
                            }
                            break;
                        case 3:
                            rot += 6.0f;
                            if (rot >= 90.0f) {
                                rot = 90.0f;
                                a->step++;
                            }
                            break;
                        case 4:
                            break;
                    }
                    a->phase = rot;
                    if (rot >= 360.0f) {
                        rot -= 360.0f;
                    } else if (rot < 0.0f) {
                        rot += 360.0f;
                    }
                    Hu3DModelPosSet(model, dx + x, y, z);
                    Hu3DModelRotSet(model, 0.0f, rot, 0.0f);
                    break;
                case 2:
                    switch (a->step) {
                        case 0:
                            ang = a->timer / 15.0f;
                            a->offsetY += ang;
                            if (a->timer <= a->offsetY) {
                                a->phase = 8.0f;
                                a->step++;
                            }
                            break;
                        case 1:
                            a->phase += 8.0f;
                            a->offsetY -= a->phase;
                            if (a->offsetY <= 0.0f) {
                                a->offsetY = 0.0f;
                                a->phase = 0.0f;
                                a->step++;
                            }
                            break;
                        case 2:
                            a->phase += 60.0f;
                            if (a->phase >= 180.0f) {
                                a->phase = 0.0f;
                                a->step++;
                            }
                            ang = sindf(a->phase) * 10.0f;
                            a->offsetY = ang;
                            break;
                        case 3:
                            a->phase += 1.0f;
                            if (a->phase > 15.0f) {
                                a->phase = 0.0f;
                                a->step = 0;
                            }
                            break;
                    }
                    Hu3DModelPosSet(model, x, y + a->offsetY, z);
                    break;
                case 4:
                    Hu3DModelPosSet(model, x - a->step, y, z);
                    Hu3DModelPosSet(a->parts[0], x + a->step, y, z);
                    break;
                case 11:
                    dx = a->phase;
                    dx += 4.0f;
                    if (dx >= 360.0f) {
                        dx -= 360.0f;
                    }
                    a->phase = dx;
                    ang = sindf(dx) * 15.0f;
                    Hu3DModelPosSet(model, x, ang + y, z);
                    break;
                case 5:
                    ang = a->phase;
                    ang += 2.4f;
                    if (ang >= 360.0f) {
                        ang -= 360.0f;
                    }
                    a->phase = ang;
                    dx = sindf(ang) * 50.0f;
                    Hu3DModelPosSet(model, dx + x, y, z);
                    break;
                case 6:
                    switch (a->step) {
                        case 0:
                            if (a->timer == 0) {
                                j = staff_RandMod(380) - 190;
                                a->angle = j;
                                Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
                                f = 6.0f;
                                a->step++;
                            } else {
                                a->timer--;
                            }
                            break;
                        case 1:
                            a->offsetY += f;
                            f -= 0.2f;
                            if (a->offsetY <= 0.0f) {
                                a->offsetY = 0.0f;
                                Hu3DModelScaleSet(model, 1.0f, 0.75f, 1.0f);
                                a->step++;
                            }
                            break;
                        case 2:
                            a->timer = (u8)(rand8() & 0xF) + 15;
                            a->step = 0;
                            Hu3DModelScaleSet(model, 1.0f, 0.5f, 1.0f);
                            break;
                    }
                    Hu3DModelPosSet(model, x + a->angle, y + a->offsetY, z);
                    break;
                case 7:
                    Hu3DModelPosSet(model, x, y, z);
                    for (j = 0; j < 4; j++) {
                        Hu3DModelPosSet(a->parts[j], x + staff_PartOffsetList[j], y, z);
                    }
                    break;
                case 8:
                    Hu3DModelPosSet(model, x - a->step, y, z);
                    Hu3DModelPosSet(a->parts[0], x + a->step, y, z);
                    break;
                case 10:
                    Hu3DModelPosSet(model, x - a->step, y, z);
                    Hu3DModelPosSet(a->parts[0], x + a->step, y, z);
                    break;
                case 3:
                    if (a->step == 0) {
                        a->angle += 12.0f;
                        if (a->angle >= 360.0f) {
                            a->angle = 0.0f;
                            a->step = 30;
                        }
                        f = (cosdf(a->angle) + 1.0f) * 127.0f;
                        Hu3DModelTPLvlSet(model, f);
                    } else {
                        Hu3DModelTPLvlSet(model, 0xFF);
                        a->step--;
                    }
                    a->phase += 3.0f;
                    if (a->phase > 360.0f) {
                        a->phase -= 360.0f;
                    }
                    f = cosdf(a->phase) * 60.0f;
                    Hu3DModelRotSet(model, 0.0f, f, 0.0f);
                case 0:
                default:
                    Hu3DModelPosSet(model, x, y, z);
                    break;
            }
        }
        HuPrcVSleep();
    }
}

void staff_ActorMoveProc(void);
extern StaffActorDef staff_ActorDefList[];

// Process: create a page's actors and follow the page's state.
void staff_ActorProc(void) {
    StaffActor actors[3];
    StaffActorWork *work;
    Process *proc;
    StaffActorDef *def;
    StaffActor *actor;
    s16 state;
    s32 i;

    work = HuMemAllocTag(sizeof(StaffActorWork), 0x7918);
    memset(work, 0, sizeof(StaffActorWork));
    state = 0;
    HuPrcCurrentGet()->user_data = work;
    proc = omAddPrcObj(staff_ActorMoveProc, 0x4000, 0x800, 0);
    proc->user_data = actors;
    work->actors = actors;
    def = staff_ActorListCreate(actors, staff_ActorDefList);
    while (state >= 0) {
        if (state != work->state) {
            switch (work->state) {
                case 0:
                    state = work->state;
                    break;
                case 1:
                    state = -1;
                    continue;
                default:
                    state = work->state;
                    break;
            }
        }
        for (actor = actors, i = 0; i < 3; i++, actor++) {
            if (actor->flags != 0 && (actor->flags & 4)) {
                def = staff_ActorDefApply(actor, def);
            }
        }
        HuPrcVSleep();
    }
    omDelPrcObj(proc);
    for (actor = actors, i = 0; i < 3; i++, actor++) {
        if (actor->flags == 0) {
            continue;
        }
        actor->flags = 0;
        switch ((s16)actor->kind) {
            case 7:
                for (i = 0; i < 4; i++) {
                    Hu3DModelKill(actor->parts[i]);
                }
                HmfAnimKill(actor->faceAnim);
                HmfAnimKill(actor->partAnim);
                break;
            case 4:
            case 8:
            case 10:
                Hu3DModelKill(actor->parts[0]);
                break;
            case 12:
                HuAuraKill(actor->model);
                break;
        }
        if (actor->anim >= 0) {
            HmfAnimKill(actor->anim);
        }
        if (actor->model >= 0) {
            Hu3DModelKill(actor->model);
        }
        if (actor->mot >= 0) {
            Hu3DModelKill(actor->mot);
        }
        actor->model = -1;
        actor->mot = -1;
    }
    HuMemFree(work);
    omDelPrcObj(NULL);
    while (1) {
        HuPrcVSleep();
    }
}

// Move one sprite of a group by (dx, dy).
void staff_SprMemberMove(s16 group, s16 member, s16 dx, s16 dy) {
    HuSprGrp *grp = HuSprGrpData[group];
    HuSprite *sprite = grp->members[member];

    if (dx != 0 || dy != 0) {
        grp->unk_0C = 1;
        sprite->unk_48 += dx;
        sprite->unk_4C += dy;
    }
}

// Set the Y position of one sprite of a group.
void staff_SprMemberYSet(s16 group, s16 member, s16 value) {
    f32 fvalue = value;
    HuSprGrp *grp = HuSprGrpData[group];
    HuSprite *sprite = grp->members[member];

    if (sprite->unk_4C != fvalue) {
        grp->unk_0C = 1;
        sprite->unk_4C = fvalue;
    }
}

typedef struct StaffSprSlot {
    /* 0x00 */ s16 group;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 count;
} StaffSprSlot;
extern StaffSprSlot *staff_PageSprSlots;
extern StaffSprSlot *staff_PageSprSlots2;

extern s16 staff_PageSprDefList[27];
extern s16 staff_PageSprDefList2[28];
extern u16 staff_PageSprNum;
extern u16 staff_PageSprNum2;
extern s32 staff_PageSprFileList[];
extern s32 staff_PageSprFileList2[];

// Load the letter pictures of one font and create its lines of sprites.
void staff_PageSprCreate(s16 type, s16 count) {
    StaffSprSlot *slots;
    StaffSprSlot *slot;
    s16 members;
    s16 *sprites;
    s32 *files;
    s16 *p;
    s16 grp;
    s16 num;
    s32 i;
    s32 j;

    switch (type) {
        case 0:
        default:
            sprites = staff_PageSprDefList;
            members = 24;
            files = staff_PageSprFileList;
            num = 27;
            break;
        case 1:
            sprites = staff_PageSprDefList2;
            members = 28;
            files = staff_PageSprFileList2;
            num = 28;
            break;
    }
    p = sprites;
    for (i = 0; i < num; i++) {
        *p++ = espFileLoad(*files++);
    }
    slots = HuMemAllocTag(count * sizeof(StaffSprSlot), 0x7918);
    for (i = 0, slot = slots; i < count; i++, slot++) {
        slot->x = 160;
        slot->y = 120;
        slot->count = 0;
        slot->group = grp = HuSprGrpCreate(members, 2);
        for (j = 0; j < members; j++) {
            HuSprAlphaSet(grp, j, 0x100);
            HuSprAttrReset(grp, j, 0xFFFF);
            HuSprAttrSet(grp, j, 0x9000);
            HuSprScaleSet(grp, j, 1.0f, 1.0f);
            HuSprAnmModeSet(grp, j, 0);
            HuSprPriSet(grp, j, 400);
            HuSprColorSet(grp, j, 0xFF, 0xFF, 0xFF);
            if (j != 0) {
                HuSprParentSet(grp, j, 0);
            } else {
                HuSprParentSet(grp, 0, -1);
            }
        }
    }
    switch (type) {
        case 0:
        default:
            staff_PageSprSlots = slots;
            staff_PageSprNum = count;
            break;
        case 1:
            staff_PageSprSlots2 = slots;
            staff_PageSprNum2 = count;
            break;
    }
}

// Free one font and its lines of text.
void staff_PageSprKill(s16 type) {
    StaffSprSlot *slots;
    StaffSprSlot *slot;
    s16 *sprites;
    s16 count;
    s16 num;
    s32 i;

    switch (type) {
        case 0:
        default:
            slots = staff_PageSprSlots;
            sprites = staff_PageSprDefList;
            count = staff_PageSprNum;
            num = 27;
            break;
        case 1:
            slots = staff_PageSprSlots2;
            sprites = staff_PageSprDefList2;
            count = staff_PageSprNum2;
            num = 28;
            break;
    }
    if (slots == NULL) {
        return;
    }
    for (i = 0, slot = slots; i < count; i++, slot++) {
        HuSprGrpKill(slot->group);
    }
    HuMemFree(slots);
    for (i = 0; i < num; i++, sprites++) {
        HuSprKill(*sprites);
    }
    switch (type) {
        case 0:
        default:
            staff_PageSprSlots = NULL;
            break;
        case 1:
            staff_PageSprSlots2 = NULL;
            break;
    }
}

// Show or hide one line of text.
void staff_PageSprShow(s16 type, s16 index, s16 show) {
    StaffSprSlot *entry;
    s16 group;
    s16 count;
    s32 i;

    switch (type) {
        case 0:
        default:
            entry = &staff_PageSprSlots[index];
            break;
        case 1:
            entry = &staff_PageSprSlots2[index];
            break;
    }
    count = entry->count;
    if (count != 0) {
        group = entry->group;
        if (show) {
            for (i = 0; i < count; i++) {
                HuSprAttrReset(group, i, 0x8000);
            }
        } else {
            for (i = 0; i < count; i++) {
                HuSprAttrSet(group, i, 0x8000);
            }
        }
    }
}

// Move one line of text.
void staff_PageSprPosSet(s16 type, s16 index, s16 x, s16 y) {
    StaffSprSlot *entry;

    switch (type) {
        case 0:
        default:
            entry = &staff_PageSprSlots[index];
            break;
        case 1:
            entry = &staff_PageSprSlots2[index];
            break;
    }
    if (entry->count != 0) {
        HuSprPosSet(entry->group, 0, x, y);
    }
}

// Write a line of text with letter sprites, centered on (x, y). id is a message number or a
// pointer to the text; only capital letters, spaces and a few symbols are drawn.
void staff_PageSprSet(s16 type, s16 index, s32 id, s16 x, s16 y) {
    s16 pos[24];
    StaffSprSlot *entry;
    s16 *sprites;
    u8 *text;
    s16 max;
    u8 *str;
    u8 *mesBuf;
    s16 group;
    s16 iAdjust;
    s16 width;
    s16 count;
    s32 i;
    u8 c;
    s16 charWidth;
    s16 dx;
    s16 dy;
    s16 px;

    switch (type) {
        case 0:
        default:
            entry = &staff_PageSprSlots[index];
            sprites = staff_PageSprDefList;
            max = 24;
            iAdjust = -2;
            charWidth = 10;
            break;
        case 1:
            entry = &staff_PageSprSlots2[index];
            sprites = staff_PageSprDefList2;
            max = 28;
            iAdjust = 0;
            charWidth = 10;
            break;
    }
    group = entry->group;
    count = entry->count;
    if (count != 0) {
        for (i = 0; i < count; i++) {
            HuSprAttrSet(group, i, 0x8000);
        }
    }
    entry->x = x;
    entry->y = y;
    mesBuf = NULL;
    if ((u32)id > 0x80000000) {
        text = (u8 *)id;
    } else {
        mesBuf = text = HuStrRead(id);
    }
    str = text;
    width = 0;
    count = 1;
    while (count < max) {
        c = *str;
        if (c == 0) {
            break;
        }
        if (c >= 'a' && c <= 'z') {
            c -= 0x20;
        }
        if (c == 0x10 || c == 0x20 || c == 0x1A) {
            width += charWidth;
        } else if ((u8)(c - 'A') < 26) {
            c -= 'A';
            HuSprResSet(group, count, sprites[c], 0);
            if (count != 0) {
                HuSprParentSet(group, count, 0);
            }
            pos[count] = width;
            width += charWidth;
            if (c == 8) {
                width += iAdjust;
            }
            count++;
        } else if (c == 0x33) {
            HuSprResSet(group, count, sprites[26], 0);
            if (count != 0) {
                HuSprParentSet(group, count, 0);
            }
            pos[count] = width;
            width += charWidth;
            count++;
        } else if ((u8)(c - 0x5B) < 2) {
            c -= 'A';
            HuSprResSet(group, count, sprites[c], 0);
            if (count != 0) {
                HuSprParentSet(group, count, 0);
            }
            pos[count] = width;
            width += charWidth;
            count++;
        }
        str++;
    }
    if (width > charWidth) {
        width -= charWidth;
    }
    dx = -(width >> 1);
    dy = 0;
    HuSprPosSet(group, 0, entry->x, entry->y);
    for (i = 1; i < count; i++) {
        px = dx + pos[i];
        HuSprPosSet(group, i, px, dy);
        HuSprAttrReset(group, i, 0x8000);
    }
    entry->count = count;
    if (mesBuf != NULL) {
        HuStrFree(mesBuf);
    }
}

const char staff_ActorFaceNameC204n[] = "c204n_0_DEF";

const char staff_ActorFaceNameC180n[] = "c180n_0_DEF";

const char staff_ActorFaceNameC165n[] = "c165n_4_DEF";

const char staff_ActorFaceNameC160n[] = "c160n_0_DEF";

const char staff_ActorFaceNameC164m[] = "c164m_0_DEF";

const char staff_ActorFaceNameC103m[] = "c103m_0_DEF";

const char staff_ActorFaceNameC162n[] = "c162n_0_DEF";

const char staff_ActorFaceNameC161n[] = "c161n_0_DEF";

const char staff_ActorFaceNameC300l[] = "c300l_0_DEF";

const char staff_ActorFaceNameC301l[] = "c301l_0_DEF";

const char staff_ActorFaceNameC005l[] = "c005l_0_DEF";

const char staff_ActorFaceNameC004l[] = "c004l_0_DEF";

const char staff_ActorFaceNameC003l[] = "c003l_0_DEF";

const char staff_ActorFaceNameC002l[] = "c002l_0_DEF";

const char staff_ActorFaceNameC001l[] = "c001l_0_DEF";

const char staff_ActorFaceNameC000l[] = "c000l_0_DEF";
