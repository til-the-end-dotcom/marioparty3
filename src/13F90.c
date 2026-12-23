// Particle effects drawn on the quads of a model. Start with HuParticleSetup.

#include "common.h"

typedef struct HmfParticleQuad {
    /* 0x00 */ u8 count;
    /* 0x01 */ char unk01[3];
    /* 0x04 */ s16 idx[4];
    /* 0x0C */ Vec center;
} HmfParticleQuad; // size: 0x18

s16 Hu3DObjIndexGet(HmfData *, const char *);
void HuParticleUpdateNone(s16 model);
void HuParticleUpdateBurst(s16 model);
void HuParticleUpdateFountain(s16 model);

// Set up a particle effect on a model's quads (or only on those of the named object). mode picks
// the built-in update function, or -1 to use the caller's own.
void HuParticleSetup(s16 model, s16 mode, const char *name, void (*func)(s16)) {
    HmfData *hmf;
    HmfModel *m;
    HmfParticle *fx;
    HmfParticleData *e;
    HmfParticleQuad *grp;
    Vtx *vtx;
    s16 *order;
    s32 start;
    s32 count;
    s16 temp; // swap temporary, vertex index, then shuffled particle number
    s16 i;
    s16 a;
    s16 b;
    s16 side;
    f32 yaw;
    f32 pitch;
    f32 s;
    f32 c;

    m = &HmfModelData[model];
    hmf = m->hmf;
    Hu3DModelAttrChange(model, 0x1000000, 0x1000000);
    fx = HuMemAllocTag(sizeof(HmfParticle), (s16)(hmf->unk0E + 1));
    m->unkBC = fx;
    e = HuMemAllocTag(hmf->unk1A * sizeof(HmfParticleData), (s16)(hmf->unk0E + 1));
    fx->parts = e;
    if (mode == -1) {
        fx->updateFunc = func;
    }
    fx->unk02 = 0;
    fx->flags = 0;
    fx->dist = fx->distSpeed = 0.0f;
    if (name != NULL) {
        fx->objNo = Hu3DObjIndexGet(HmfModelData[model].hmf, name);
        start = (s16)hmf->unk60[fx->objNo].unk2C;
        count = (s16)hmf->unk60[fx->objNo].unk2E;
    } else {
        fx->objNo = -1;
        start = 0;
        count = hmf->unk1A;
    }

    order = HuMemAlloc(hmf->unk1A * sizeof(s16));
    for (i = 0; i < count; i++) {
        order[i] = i;
    }
    for (i = 0; i < 200; i++) {
        // rand8 returns an int here: the target does not mask the result to 8 bits
        a = (((s32 (*)(void))rand8)() * hmf->unk1A) >> 8;
        b = (((s32 (*)(void))rand8)() * hmf->unk1A) >> 8;
        temp = order[a];
        order[a] = order[b];
        order[b] = temp;
    }

    grp = &((HmfParticleQuad *)hmf->unkB0)[start];
    for (temp = 0; temp < grp->count; temp++) {
        vtx = &((Vtx *)hmf->unk40)[grp->idx[temp]];
        fx->verts[temp].x = vtx->v.ob[0] - grp->center.x;
        fx->verts[temp].y = vtx->v.ob[1] - grp->center.y;
        fx->verts[temp].z = vtx->v.ob[2] - grp->center.z;
    }

    if (mode != -1) {
        switch (mode) {
            case 0:
                fx->updateFunc = HuParticleUpdateNone;
                break;
            case 1:
                fx->updateFunc = HuParticleUpdateBurst;
                break;
            case 2:
                fx->updateFunc = HuParticleUpdateFountain;
                break;
        }
        side = HuSqrtf(count);
        for (i = 0; i < count; i++) {
            e->speed = 1.0f;
            e->x = e->y = e->z = 0.0f;
            temp = order[i];
            yaw = 360.0f / side * (temp % side);
            s = sindf(yaw);
            pitch = 180.0f / side * (temp / side);
            e->dirX = e->velX = s * sindf(pitch);
            e->dirY = e->velY = cosdf(pitch);
            c = cosdf(yaw);
            e->dirZ = e->velZ = c * sindf(pitch);
            e->scale = 1.0f;
            e++;
        }
    } else {
        for (i = 0; i < count; i++) {
            e->x = e->y = e->z = e->scale = e->dirX = e->dirY = e->dirZ = 0.0f;
            e++;
        }
    }
    HuMemFree(hmf->unk40);
    HuMemFree(order);
}

// Clear the effect flag bits in clearBits, then set those in setBits.
void HuParticleFlagSet(s16 model, s32 clearBits, s32 setBits) {
    HmfModelData[model].unkBC->flags = setBits | (HmfModelData[model].unkBC->flags & ~clearBits);
}

// Read the effect flags.
s16 HuParticleFlagGet(s16 model) {
    return HmfModelData[model].unkBC->flags;
}

// Set the effect's frame counter (0 restarts it).
void HuParticleCountSet(s16 model, s16 frame) {
    HmfModelData[model].unkBC->unk02 = frame;
}

// Read the effect's frame counter.
s16 HuParticleCountGet(s16 model) {
    return HmfModelData[model].unkBC->unk02;
}

typedef struct HmfParticleView {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[0x22];
    /* 0x28 */ Vec dirs[4];
    /* 0x58 */ HmfParticleData *lights;
} HmfParticleView;

extern u8 Hu3DCameraNo;
extern u8 Hu3DBufNo;
s32 Hu3DMtxInverse(f32 (*src)[4], f32 (*dst)[4]);

// Rebuild the particle quads so that they face the current camera: each corner offset is rotated by
// the inverse of the view matrix, scaled by the particle size and added to its position.
// With effect flag 8 the particle color is written to the vertices too.
void HuParticleDraw(s16 model, s16 obj) {
    f32 look[4][4];
    f32 rot[4][4];
    Vec out[4];
    HmfData *hmf;
    HmfModel *m;
    HmfParticleView *fx;
    HuCamera *cam;
    HmfParticleQuad *grp;
    HmfParticleData *light;
    Vtx *vtx;
    Vtx *v;
    Vtx *w;
    Vec *o;
    s16 *idx;
    s32 start;
    s32 count;
    s32 n;
    s32 i;
    s32 j;
    f32 scale;
    f32 x;
    f32 y;
    f32 z;

    m = &HmfModelData[model];
    hmf = m->hmf;
    fx = (HmfParticleView *)m->unkBC;
    cam = &gCameraList[Hu3DCameraNo];
    HuMtxLookAtF(look, cam->pos.x, cam->pos.y, cam->pos.z, cam->at.x, cam->at.y, cam->at.z, cam->up.x, cam->up.y, cam->up.z);
    Hu3DMtxInverse(look, rot);
    if (obj != -1) {
        start = (s16)hmf->unk60[obj].unk2C;
        count = (s16)hmf->unk60[obj].unk2E;
    } else {
        start = 0;
        count = (s16)hmf->unk1A;
    }
    grp = &((HmfParticleQuad *)hmf->unkB0)[start];
    o = out;
    for (i = 0; i < grp->count; i++) {
        x = fx->dirs[i].x;
        y = fx->dirs[i].y;
        z = fx->dirs[i].z;
        o->x = x * rot[0][0] + y * rot[1][0] + z * rot[2][0];
        o->y = x * rot[0][1] + y * rot[1][1] + z * rot[2][1];
        o->z = x * rot[0][2] + y * rot[1][2] + z * rot[2][2];
        o++;
    }
    light = fx->lights;
    vtx = hmf->unk44[Hu3DBufNo];
    if (fx->flags & 8) {
        for (j = 0; j < count; j++) {
            n = grp->count & 0x7F;
            idx = grp->idx;
            o = out;
            scale = light->scale;
            for (i = 0; i < n; i++) {
                v = &vtx[*idx];
                v->v.ob[0] = o->x * scale + light->x;
                v->v.ob[1] = o->y * scale + light->y;
                v->v.ob[2] = o->z * scale + light->z;
                w = &vtx[*idx++];
                w->v.cn[0] = light->unk00[0];
                w->v.cn[1] = light->unk00[1];
                w->v.cn[2] = light->unk00[2];
                o++;
            }
            grp++;
            light++;
        }
    } else {
        for (j = 0; j < count; j++) {
            n = grp->count & 0x7F;
            idx = grp->idx;
            o = out;
            scale = light->scale;
            for (i = 0; i < n; i++) {
                v = &vtx[*idx++];
                v->v.ob[0] = o->x * scale + light->x;
                v->v.ob[1] = o->y * scale + light->y;
                v->v.ob[2] = o->z * scale + light->z;
                o++;
            }
            grp++;
            light++;
        }
    }
}

// Built-in mode 0: no movement.
void HuParticleUpdateNone(s16 model) {
}

// Built-in mode 1: particles fly out from the center along fixed directions, slowing down and
// shrinking over 50 frames. Repeats while effect flag 1 is set.
void HuParticleUpdateBurst(s16 model) {
    HmfData *hmf;
    HmfParticle *fx;
    HmfParticleData *e;
    u16 count;
    s16 i;
    f32 scale;
    f32 dist;
    f32 speed;

    hmf = HmfModelData[model].hmf;
    fx = HmfModelData[model].unkBC;
    if (fx->objNo == -1) {
        count = hmf->unk1A;
    } else {
        count = hmf->unk60[fx->objNo].unk2E;
    }
    e = fx->parts;
    if (fx->unk02 >= 50) {
        if (!(fx->flags & 1)) {
            return;
        }
        fx->unk02 = 0;
    }
    scale = 2.0f * cosdf(fx->unk02 * 1.8f);
    if (fx->unk02 <= 0) {
        fx->flags &= ~4;
        fx->dist = 0.0f;
        fx->distSpeed = 10.0f;
        for (i = 0; i < (s16)count; i++) {
            e[i].speed = (rand8() & 0xF) * 0.1f;
        }
        scale = 0.0f;
    }
    dist = fx->dist;
    for (i = 0; i < (s16)count; i++, e++) {
        speed = e->speed;
        e->x = dist * e->dirX * speed;
        e->y = dist * e->dirY * speed;
        e->z = dist * e->dirZ * speed;
        e->scale = scale;
    }
    fx->dist += fx->distSpeed;
    fx->distSpeed *= 0.98;
    if (++fx->unk02 >= 50) {
        fx->flags |= 4;
    }
}

// Built-in mode 2: particles are thrown outwards, fall under gravity and bounce on the ground
// (y = 0), shrinking over 100 frames. Repeats while effect flag 1 is set.
void HuParticleUpdateFountain(s16 model) {
    HmfData *hmf;
    HmfParticle *fx;
    HmfParticleData *e;
    u16 count;
    s16 i;
    f32 scale;
    f32 modelY;

    hmf = HmfModelData[model].hmf;
    fx = HmfModelData[model].unkBC;
    if (fx->objNo == -1) {
        count = hmf->unk1A;
    } else {
        count = hmf->unk60[fx->objNo].unk2E;
    }
    if (fx->unk02 >= 100) {
        if (!(fx->flags & 1)) {
            return;
        }
        fx->unk02 = 0;
    }
    scale = 2.0f * cosdf(fx->unk02 * 0.9f);
    if (fx->unk02 <= 0) {
        fx->flags &= ~4;
        scale = 0.0f;
        e = fx->parts;
        for (i = 0; i < (s16)count; i++, e++) {
            e->x = e->y = e->z = 0.0f;
            e->velX = e->dirX * 10.0f;
            e->velY = e->dirY * 10.0f;
            e->velZ = e->dirZ * 10.0f;
        }
    }
    e = fx->parts;
    modelY = HmfModelData[model].pos.y;
    for (i = 0; i < (s16)count; i++, e++) {
        e->x = e->velX * e->speed + e->x;
        e->y = e->velY * e->speed + e->y;
        e->z = e->velZ * e->speed + e->z;
        e->velY -= 0.1f;
        if (modelY + e->y < 0.0f) {
            e->y = -modelY;
            e->velX *= 0.9f;
            e->velY = -(e->velY * 0.3f);
            e->velZ *= 0.9f;
        }
        e->velX *= 0.999f;
        e->velY *= 0.999f;
        e->velZ *= 0.999f;
        e->scale = scale;
    }
    if (++fx->unk02 >= 100) {
        fx->flags |= 4;
    }
}
