// Particle effects drawn on the quads of a model. Start with HuParticleSetup.

#include "common.h"

typedef struct UnkEnvGroup {
    /* 0x00 */ u8 count;
    /* 0x01 */ char unk01[3];
    /* 0x04 */ s16 idx[4];
    /* 0x0C */ Vec center;
} UnkEnvGroup; // size: 0x18

s16 Hu3DObjIndexGet(HmfData *, const char *);
void HuParticleUpdateNone(s16 model);
void HuParticleUpdateBurst(s16 model);
void HuParticleUpdateFountain(s16 model);

// Set up a particle effect on a model's quads (or only on those of the named object). mode picks the
// built-in update function, or -1 to use the caller's own.
void HuParticleSetup(s16 model, s16 mode, const char *name, void (*func)(s16)) {
    HmfData *hmf;
    HmfModel *m;
    HmfModelData_UnkBC_Struct *fx;
    HmfModelData_UnkBC_Unk58_Struct *e;
    UnkEnvGroup *grp;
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
    fx = HuMemAllocTag(sizeof(HmfModelData_UnkBC_Struct), (s16)(hmf->unk0E + 1));
    m->unkBC = fx;
    e = HuMemAllocTag(hmf->unk1A * sizeof(HmfModelData_UnkBC_Unk58_Struct), (s16)(hmf->unk0E + 1));
    fx->unk58 = e;
    if (mode == -1) {
        fx->unk18 = func;
    }
    fx->unk02 = 0;
    fx->unk04 = 0;
    fx->unk08 = fx->unk0C = 0.0f;
    if (name != NULL) {
        fx->unk00 = Hu3DObjIndexGet(HmfModelData[model].hmf, name);
        start = (s16)hmf->unk60[fx->unk00].unk2C;
        count = (s16)hmf->unk60[fx->unk00].unk2E;
    } else {
        fx->unk00 = -1;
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

    grp = &((UnkEnvGroup *)hmf->unkB0)[start];
    for (temp = 0; temp < grp->count; temp++) {
        vtx = &((Vtx *)hmf->unk40)[grp->idx[temp]];
        fx->unk28[temp].x = vtx->v.ob[0] - grp->center.x;
        fx->unk28[temp].y = vtx->v.ob[1] - grp->center.y;
        fx->unk28[temp].z = vtx->v.ob[2] - grp->center.z;
    }

    if (mode != -1) {
        switch (mode) {
            case 0:
                fx->unk18 = HuParticleUpdateNone;
                break;
            case 1:
                fx->unk18 = HuParticleUpdateBurst;
                break;
            case 2:
                fx->unk18 = HuParticleUpdateFountain;
                break;
        }
        side = HuSqrtf(count);
        for (i = 0; i < count; i++) {
            e->unk04 = 1.0f;
            e->unk0C = e->unk10 = e->unk14 = 0.0f;
            temp = order[i];
            yaw = 360.0f / side * (temp % side);
            s = sindf(yaw);
            pitch = 180.0f / side * (temp / side);
            e->unk18 = e->unk24 = s * sindf(pitch);
            e->unk1C = e->unk28 = cosdf(pitch);
            c = cosdf(yaw);
            e->unk20 = e->unk2C = c * sindf(pitch);
            e->unk08 = 1.0f;
            e++;
        }
    } else {
        for (i = 0; i < count; i++) {
            e->unk0C = e->unk10 = e->unk14 = e->unk08 = e->unk18 = e->unk1C = e->unk20 = 0.0f;
            e++;
        }
    }
    HuMemFree(hmf->unk40);
    HuMemFree(order);
}

// Clear the effect flag bits in clearBits, then set those in setBits.
void HuParticleFlagSet(s16 model, s32 clearBits, s32 setBits) {
    HmfModelData[model].unkBC->unk04 = setBits | (HmfModelData[model].unkBC->unk04 & ~clearBits);
}

// Read the effect flags.
s16 HuParticleFlagGet(s16 model) {
    return HmfModelData[model].unkBC->unk04;
}

// Set the effect's frame counter (0 restarts it).
void HuParticleCountSet(s16 model, s16 frame) {
    HmfModelData[model].unkBC->unk02 = frame;
}

// Read the effect's frame counter.
s16 HuParticleCountGet(s16 model) {
    return HmfModelData[model].unkBC->unk02;
}

typedef struct UnkEnvBC {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[0x22];
    /* 0x28 */ Vec dirs[4];
    /* 0x58 */ HmfModelData_UnkBC_Unk58_Struct *lights;
} UnkEnvBC;

extern u8 D_800CD6A6_main;
extern u8 D_800D2008_main;
s32 Hu3DMtxInverse(f32 (*src)[4], f32 (*dst)[4]);

// Rebuild the particle quads so that they face the current camera: each corner offset is rotated by
// the inverse of the view matrix, scaled by the particle size and added to its position.
// With effect flag 8 the particle colour is written to the vertices too.
void HuParticleDraw(s16 model, s16 obj) {
    f32 look[4][4];
    f32 rot[4][4];
    Vec out[4];
    HmfData *hmf;
    HmfModel *m;
    UnkEnvBC *fx;
    HuCamera *cam;
    UnkEnvGroup *grp;
    HmfModelData_UnkBC_Unk58_Struct *light;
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
    fx = (UnkEnvBC *)m->unkBC;
    cam = &gCameraList[D_800CD6A6_main];
    HuMtxLookAtF(look, cam->pos.x, cam->pos.y, cam->pos.z, cam->at.x, cam->at.y, cam->at.z, cam->up.x, cam->up.y, cam->up.z);
    Hu3DMtxInverse(look, rot);
    if (obj != -1) {
        start = (s16)hmf->unk60[obj].unk2C;
        count = (s16)hmf->unk60[obj].unk2E;
    } else {
        start = 0;
        count = (s16)hmf->unk1A;
    }
    grp = &((UnkEnvGroup *)hmf->unkB0)[start];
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
    vtx = hmf->unk44[D_800D2008_main];
    if (fx->flags & 8) {
        for (j = 0; j < count; j++) {
            n = grp->count & 0x7F;
            idx = grp->idx;
            o = out;
            scale = light->unk08;
            for (i = 0; i < n; i++) {
                v = &vtx[*idx];
                v->v.ob[0] = o->x * scale + light->unk0C;
                v->v.ob[1] = o->y * scale + light->unk10;
                v->v.ob[2] = o->z * scale + light->unk14;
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
            scale = light->unk08;
            for (i = 0; i < n; i++) {
                v = &vtx[*idx++];
                v->v.ob[0] = o->x * scale + light->unk0C;
                v->v.ob[1] = o->y * scale + light->unk10;
                v->v.ob[2] = o->z * scale + light->unk14;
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

// Built-in mode 1: particles fly out from the centre along fixed directions, slowing down and shrinking
// over 50 frames. Repeats while effect flag 1 is set.
void HuParticleUpdateBurst(s16 model) {
    HmfData *hmf;
    HmfModelData_UnkBC_Struct *fx;
    HmfModelData_UnkBC_Unk58_Struct *e;
    u16 count;
    s16 i;
    f32 scale;
    f32 dist;
    f32 speed;

    hmf = HmfModelData[model].hmf;
    fx = HmfModelData[model].unkBC;
    if (fx->unk00 == -1) {
        count = hmf->unk1A;
    } else {
        count = hmf->unk60[fx->unk00].unk2E;
    }
    e = fx->unk58;
    if (fx->unk02 >= 50) {
        if (!(fx->unk04 & 1)) {
            return;
        }
        fx->unk02 = 0;
    }
    scale = 2.0f * cosdf(fx->unk02 * 1.8f);
    if (fx->unk02 <= 0) {
        fx->unk04 &= ~4;
        fx->unk08 = 0.0f;
        fx->unk0C = 10.0f;
        for (i = 0; i < (s16)count; i++) {
            e[i].unk04 = (rand8() & 0xF) * 0.1f;
        }
        scale = 0.0f;
    }
    dist = fx->unk08;
    for (i = 0; i < (s16)count; i++, e++) {
        speed = e->unk04;
        e->unk0C = dist * e->unk18 * speed;
        e->unk10 = dist * e->unk1C * speed;
        e->unk14 = dist * e->unk20 * speed;
        e->unk08 = scale;
    }
    fx->unk08 += fx->unk0C;
    fx->unk0C *= 0.98;
    if (++fx->unk02 >= 50) {
        fx->unk04 |= 4;
    }
}

// Built-in mode 2: particles are thrown outwards, fall under gravity and bounce on the ground (y = 0),
// shrinking over 100 frames. Repeats while effect flag 1 is set.
void HuParticleUpdateFountain(s16 model) {
    HmfData *hmf;
    HmfModelData_UnkBC_Struct *fx;
    HmfModelData_UnkBC_Unk58_Struct *e;
    u16 count;
    s16 i;
    f32 scale;
    f32 modelY;

    hmf = HmfModelData[model].hmf;
    fx = HmfModelData[model].unkBC;
    if (fx->unk00 == -1) {
        count = hmf->unk1A;
    } else {
        count = hmf->unk60[fx->unk00].unk2E;
    }
    if (fx->unk02 >= 100) {
        if (!(fx->unk04 & 1)) {
            return;
        }
        fx->unk02 = 0;
    }
    scale = 2.0f * cosdf(fx->unk02 * 0.9f);
    if (fx->unk02 <= 0) {
        fx->unk04 &= ~4;
        scale = 0.0f;
        e = fx->unk58;
        for (i = 0; i < (s16)count; i++, e++) {
            e->unk0C = e->unk10 = e->unk14 = 0.0f;
            e->unk24 = e->unk18 * 10.0f;
            e->unk28 = e->unk1C * 10.0f;
            e->unk2C = e->unk20 * 10.0f;
        }
    }
    e = fx->unk58;
    modelY = HmfModelData[model].pos.y;
    for (i = 0; i < (s16)count; i++, e++) {
        e->unk0C = e->unk24 * e->unk04 + e->unk0C;
        e->unk10 = e->unk28 * e->unk04 + e->unk10;
        e->unk14 = e->unk2C * e->unk04 + e->unk14;
        e->unk28 -= 0.1f;
        if (modelY + e->unk10 < 0.0f) {
            e->unk10 = -modelY;
            e->unk24 *= 0.9f;
            e->unk28 = -(e->unk28 * 0.3f);
            e->unk2C *= 0.9f;
        }
        e->unk24 *= 0.999f;
        e->unk28 *= 0.999f;
        e->unk2C *= 0.999f;
        e->unk08 = scale;
    }
    if (++fx->unk02 >= 100) {
        fx->unk04 |= 4;
    }
}
