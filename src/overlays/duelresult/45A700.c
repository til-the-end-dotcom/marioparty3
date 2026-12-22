#include "common.h"
#include "duelResult.h"

// Creates a firework process with the given picture.
void duelResult_CreateFirework(s32 pictureFile) {
    Process *process = omAddPrcObj(duelResult_FireworkProc, 0x3F00, 0x2000, 0);
    DuelResultWork *work = HuMemAllocTag(sizeof(DuelResultWork), 0x7918);

    process->user_data = work;
    work->burstTime = 60;
    work->riseTime = 60;
    work->target.x = 0.0f;
    work->target.y = 500.0f;
    work->target.z = 0.0f;
    work->start.x = 0.0f;
    work->start.y = 0.0f;
    work->start.z = 0.0f;
    work->pictureFile = pictureFile;
    work->flags = 0;
}

// Sets the picture a firework bursts into.
void duelResult_SetFireworkPicture(DuelResultWork *work, u32 pictureFile) {
    work->pictureFile = pictureFile;
}

// Sets where a firework bursts.
void duelResult_SetFireworkTarget(DuelResultWork *work, f32 x, f32 y, f32 z) {
    work->target.x = x;
    work->target.y = y;
    work->target.z = z;
}

// Sets where a firework starts.
void duelResult_SetFireworkStart(DuelResultWork *work, f32 x, f32 y, f32 z) {
    work->start.x = x;
    work->start.y = y;
    work->start.z = z;
}

// Sets the frames a firework takes to rise.
void duelResult_SetFireworkRiseTime(DuelResultWork *work, s16 frames) {
    work->riseTime = frames;
}

// Writes the flag bits selected by mask.
void duelResult_SetFireworkFlags(DuelResultWork *work, s32 mask, s32 value) {
    work->flags = value | (work->flags & ~mask);
}

// Returns a firework's flags.
s16 duelResult_GetFireworkFlags(DuelResultWork *work) {
    return work->flags;
}

// Sets how long a burst holds its shape.
void duelResult_SetFireworkBurstTime(DuelResultWork *work, s16 frames) {
    work->burstTime = frames;
}

#define DR_ROT_X(x, y, z, a, vx, vy, vz) \
    (((x) * (x) + (1.0f - (x) * (x)) * cosdf(a)) * (vx) + ((x) * (y) * (1.0f - cosdf(a)) - (z) * sindf(a)) * (vy) + ((x) * (z) * (1.0f - cosdf(a)) + (y) * sindf(a)) * (vz))
#define DR_ROT_Y(x, y, z, a, vx, vy, vz) \
    (((x) * (y) * (1.0f - cosdf(a)) + (z) * sindf(a)) * (vx) + ((y) * (y) + (1.0f - (y) * (y)) * cosdf(a)) * (vy) + ((y) * (z) * (1.0f - cosdf(a)) - (x) * sindf(a)) * (vz))
#define DR_ROT_Z(x, y, z, a, vx, vy, vz) \
    (((x) * (z) * (1.0f - cosdf(a)) - (y) * sindf(a)) * (vx) + ((y) * (z) * (1.0f - cosdf(a)) + (x) * sindf(a)) * (vy) + ((z) * (z) + (1.0f - (z) * (z)) * cosdf(a)) * (vz))

// Rises with a trail, bursts, waits, and repeats.
void duelResult_FireworkProc(void) {
    Vec pos;
    Vec prev;
    s16 model2;
    s16 frame;
    s16 rot;
    DuelResultBC *bc;
    DuelResultWork *work;
    HmfData *hmf;
    HmfModelData_Unk64_Unk60_Unk54_Struct *p;
    s16 model;
    s16 i;
    s16 j;
    s16 n;
    f32 angle;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;
    f32 m;
    f32 s;
    f32 t;
    s32 ri;
    f32 ox;
    f32 oy;
    f32 oz;

    angle = 0.0f;
    work = HuPrcCurrentGet()->user_data;
    rot = 0;
    model = ModelRead3(0xB0034, 0x2A8);
    Hu3DModelObjAllAttrChange(model, 0x20000, 0x20000);
    hmf = HmfModelData[model].hmf;
    for (i = 0; i < hmf->unk10; i++) {
        n = hmf->unk60[i].unk22;
        p = hmf->unk60[i].unk54;
        for (j = 0; j < n; j++, p++) {
            p->unk00 |= 0x80;
        }
    }
    Hu3DModelRemakeStatic(model);
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelDynamicFree(model);
    HuParticleSetup(model, -1, 0, duelResult_UpdateBurst);
    HuParticleFlagSet(model, 8, 8);
    bc = (DuelResultBC *)HmfModelData[model].unkBC;
    Hu3DModelAttrChange(model, 4, 4);
    model2 = ModelRead3(0xB0035, 0x2B9);
    Hu3DModelAttrChange(model2, 4, 4);
    Hu3DModelScaleSet(model2, 2.0f, 2.0f, 2.0f);
    Hu3DMotionSpeedSet(model2, 2.0f);
    while (TRUE) {
        work->flags &= ~1;
        work->curStart = work->start;
        work->curTarget = work->target;
        work->riseFrames = work->riseTime;
        ri = (rand8() * 2) + 400;
        work->swayX = ri - ri / 2.0f;
        ri = (rand8() * 2) + 200;
        work->swayY = ri - ri / 2.0f;
        ri = (rand8() * 2) + 200;
        work->swayZ = ri - ri / 2.0f;
        work->swayPhase = (rand8() & 1) ? 180.0f : 0.0f;
        bc->burstTime = work->burstTime;
        pos = work->curStart;
        prev = pos;
        HuAudFXPlay(0x16F);
        Hu3DModelAttrChange(model, 4, 0);
        HuParticleCountSet(model, 0);
        bc->update = duelResult_UpdateSparks;
        HuParticleFlagSet(model, 2, 0);
        for (frame = 0; frame <= work->riseFrames; frame++) {
            HuPrcVSleep();
            prev = pos;
            dx = work->curTarget.x - work->curStart.x;
            dy = work->curTarget.y - work->curStart.y;
            dz = work->curTarget.z - work->curStart.z;
            s = sindf(90.0f / work->riseFrames * frame);
            t = sindf(180.0f / work->riseFrames * frame + work->swayPhase);
            pos.x = s * dx + work->curStart.x + t * work->swayX;
            pos.y = s * dy + work->curStart.y + t * work->swayY;
            pos.z = s * dz + work->curStart.z + t * work->swayZ;
            rot += 5;
            if (rot > 360) {
                rot -= 360;
            }
            angle += 20.0f;
            if (angle > 360.0f) {
                angle -= 360.0f;
            }
            dx = prev.x - pos.x;
            dy = prev.y - pos.y;
            dz = prev.z - pos.z;
            len = HuSqrtf(dx * dx + dy * dy + dz * dz);
            if (len != 0.0f) {
                dx /= len;
                dy /= len;
                dz /= len;
                for (j = 0; j < 2; j++) {
                    ox = dx * (((rand8() * 15) >> 7) * 0.01f + 1.0f);
                    oy = dy * (((rand8() * 15) >> 7) * 0.01f + 1.0f);
                    oz = dz * (((rand8() * 15) >> 7) * 0.01f + 1.0f);
                    m = len * ((s32)((u32)(rand8() * 25) >> 7) * 0.01f);
                    ox *= m;
                    oy *= m;
                    oz *= m;
                    duelResult_SpawnSpark(model, ox + pos.x, oy + pos.y, oz + pos.z, ox, oy, oz, 0xFF, 0xFF, 0xC0);
                }
                ox = DR_ROT_X(dx, dy, dz, angle, 0.0f, 1.0f, 0.0f);
                oy = DR_ROT_Y(dx, dy, dz, angle, 0.0f, 1.0f, 0.0f);
                oz = DR_ROT_Z(dx, dy, dz, angle, 0.0f, 1.0f, 0.0f);
                ox = (dx * 0.5f + ox * 0.5f) * len / 2.0f;
                oy = (dy * 0.5f + oy * 0.5f) * len / 2.0f;
                oz = (dz * 0.5f + oz * 0.5f) * len / 2.0f;
                duelResult_SpawnSpark(model, pos.x, pos.y, pos.z, ox, oy, oz, 0xFF, 0x20, 0x20);
                ox = DR_ROT_X(dx, dy, dz, angle, 0.0f, -1.0f, 0.0f);
                oy = DR_ROT_Y(dx, dy, dz, angle, 0.0f, -1.0f, 0.0f);
                oz = DR_ROT_Z(dx, dy, dz, angle, 0.0f, -1.0f, 0.0f);
                ox = (dx * 0.5f + ox * 0.5f) * len / 2.0f;
                oy = (dy * 0.5f + oy * 0.5f) * len / 2.0f;
                oz = (dz * 0.5f + oz * 0.5f) * len / 2.0f;
                duelResult_SpawnSpark(model, pos.x, pos.y, pos.z, ox, oy, oz, 0xFF, 0x40, 0);
            }
        }
        HuPrcSleep(15);
        Hu3DModelAttrChange(model, 4, 4);
        Hu3DMotionTimeSet(model2, 0.0f);
        Hu3DModelAttrChange(model2, 4, 0);
        Hu3DModelPosSet(model2, pos.x, pos.y, pos.z);
        HuPrcVSleep();
        HuAudFXPlay(0x170);
        duelResult_BuildPictureBurst(model, work->pictureFile);
        bc->update = duelResult_UpdateBurst;
        HuParticleCountSet(model, 0);
        Hu3DModelAttrChange(model, 4, 0);
        Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
        HuParticleFlagSet(model, 2, 0);
        while (!(HuParticleFlagGet(model) & 2)) {
            HuPrcVSleep();
        }
        Hu3DModelAttrChange(model2, 4, 4);
        Hu3DModelAttrChange(model, 4, 4);
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        work->flags |= 1;
        if (!(work->flags & 2)) {
            while (work->flags & 1) {
                HuPrcVSleep();
            }
        } else {
            HuPrcVSleep();
        }
    }
}

// Gives one particle a destination for each white pixel of a picture.
void duelResult_BuildPictureBurst(s16 model, u32 file) {
    HuSprite *sp;
    u16 *pix;
    DuelResultParticle *p;
    s16 spr;
    s16 grp;
    s16 w;
    s16 h;
    s16 i;
    s16 x;
    s16 y;
    s16 n;
    s16 cnt;
    f32 spd;
    DuelResultBC *bc;

    spr = espFileLoad(file);
    grp = HuSprGrpCreate(1, 0);
    HuSprResSet(grp, 0, spr, 0);
    sp = HuSprGet(grp, 0);
    pix = ((DuelResultTex *)sp->unk_84->unk00)->data;
    w = ((DuelResultTex *)sp->unk_84->unk00)->w;
    h = ((DuelResultTex *)sp->unk_84->unk00)->h;
    for (i = 0, n = 0; i < w * h; i++) {
        if (*pix++ == 0xFFFF) {
            n++;
        }
    }
    pix = ((DuelResultTex *)sp->unk_84->unk00)->data;
    bc = (DuelResultBC *)HmfModelData[model].unkBC;
    cnt = HmfModelData[model].hmf->unk1A;
    p = bc->particles;
    for (y = 0, n = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            if (*pix++ == 0xFFFF && n < cnt) {
                p = &bc->particles[n];
                p->hangTime = rand8() & 0xF;
                p->velX = (x - w / 2) * 12;
                p->velY = (h / 2 - y) * 12;
                spd = 3.0f;
                p->velZ = 1.0f;
                p->size = spd;
                p->fallSpeed = (s32)((u32)(rand8() * 5) >> 7) * 0.1f + spd;
                n++;
                p++;
            }
        }
    }
    for (i = 0; i < cnt - n; i++) {
        p->size = p->velZ = p->posX = p->posY = p->posZ = 0.0f;
        p++;
    }
    HuSprGrpKill(grp);
    HuSprKill(spr);
}

// Starts one particle in the first free slot.
DuelResultParticle *duelResult_SpawnSpark(s16 model, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, u8 r, u8 g, u8 b) {
    HmfData *h;
    DuelResultParticle *p;
    s16 i;
    s16 cnt;

    h = HmfModelData[model].hmf;
    p = ((DuelResultBC *)HmfModelData[model].unkBC)->particles;
    cnt = h->unk1A;
    for (i = 0; i < cnt; i++, p++) {
        if (p->size <= 0.0f) {
            p->posX = x;
            p->posY = y;
            p->posZ = z;
            p->velX = vx;
            p->velY = vy;
            p->velZ = vz;
            p->r = r;
            p->g = g;
            p->b = b;
            p->size = 2.0f;
            break;
        }
    }
    return p;
}

// Particle callback: spreads into the picture, holds, then falls.
void duelResult_UpdateBurst(s16 model) {
    HmfData *h;
    DuelResultBC *bc;
    DuelResultParticle *p;
    DuelResultParticle *src;
    DuelResultParticle *dst;
    f32 a;
    s16 cnt;
    s16 i;
    s16 k;
    s16 n;
    u8 r;
    u8 g;
    u8 b;

    h = HmfModelData[model].hmf;
    bc = (DuelResultBC *)HmfModelData[model].unkBC;
    cnt = h->unk1A;
    if (bc->time == 0) {
        bc->flags &= ~4;
        p = bc->particles;
        for (i = 0; i < cnt; i++, p++) {
            if (p->velZ > 0.0f) {
                p->size = 1.0f;
            }
        }
    }
    p = bc->particles;
    r = rand8() | 0x80;
    g = rand8() | 0x80;
    b = rand8() | 0x80;
    if (bc->time <= bc->burstTime) {
        if (bc->time > 20) {
            for (k = 0; k < 2; k++) {
                src = &bc->particles[(rand8() * cnt) >> 8];
                if (src->velZ > 0.0f) {
                    dst = &bc->particles[(rand8() * cnt) >> 8];
                    if (dst->velZ <= 0.0f) {
                        dst->posX = src->posX;
                        dst->posY = src->posY;
                        dst->posZ = src->posZ;
                        dst->size = 1.0f;
                    }
                }
            }
        }
        for (i = 0; i < cnt; i++, p++) {
            if (p->size > 0.0f) {
                p->r = r;
                p->g = g;
                p->b = b;
                if (p->velZ > 0.0f) {
                    a = bc->time * p->fallSpeed;
                    if (a > 90.0f) {
                        a = 90.0f;
                    }
                    p->posX = sindf(a) * p->velX;
                    p->posY = sindf(a) * p->velY;
                    p->posZ = 0.0f;
                    p->size = ((bc->time + i) & 1) * 0.5f + 1.0f;
                } else {
                    p->posY -= 10.0f;
                    p->size -= 0.04f;
                }
            } else {
                p->size = 0.0f;
            }
        }
    } else {
        i = 0;
        n = 0;
        for (; i < cnt; i++, p++) {
            if (p->size > 0.0f) {
                p->r = r;
                p->g = g;
                p->b = b;
                if (p->velZ > 0.0f) {
                    if (p->hangTime <= 0.0f) {
                        p->posY -= p->fallSpeed * 5.0f;
                        p->size -= 0.02f;
                        if (p->size < 0.0f) {
                            p->size = 0.0f;
                        }
                    } else {
                        p->hangTime -= 1.0f;
                        p->size = ((bc->time + i) & 1) * 0.5f + 1.0f;
                    }
                } else {
                    p->posY -= 10.0f;
                    p->size -= 0.04f;
                }
            } else {
                p->size = 0.0f;
                n++;
            }
        }
        if (n >= i) {
            bc->flags |= 2;
            return;
        }
    }
    bc->time++;
}

// Particle callback: sparks fly, fall and shrink.
void duelResult_UpdateSparks(s16 modelId) {
    DuelResultSparkState *st;
    u16 n;
    HmfData *hmf;
    DuelResultSpark *p;
    s16 i;

    hmf = HmfModelData[modelId].hmf;
    st = (DuelResultSparkState *)HmfModelData[modelId].unkBC;
    n = hmf->unk1A;
    if (st->time == 0) {
        st->flags &= ~4;
        p = st->particles;
        for (i = 0; i < (s16)n; i++, p++) {
            p->size = p->pos.x = p->pos.y = p->pos.z = 0.0f;
        }
        st->time++;
    }
    p = st->particles;
    for (i = 0; i < (s16)n; i++, p++) {
        if (p->size > 0.0f) {
            p->pos.x += p->vel.x;
            p->pos.y += p->vel.y;
            p->pos.z += p->vel.z;
            p->pos.y -= 5.0f;
            p->size -= 0.05f;
        } else {
            p->size = 0.0f;
        }
    }
}

// Creates the spiral spark process. Nothing in this overlay calls it.
void duelResult_CreateSpiralFirework(void) {
    Process *process = omAddPrcObj(duelResult_SpiralFireworkProc, 0x3F00, 0x2000, 0);
    DuelResultSpiralInit *work = HuMemAllocTag(sizeof(DuelResultSpiralInit), 0x7918);

    process->user_data = work;
    work->startX = 0;
    work->startY = 100.0f;
    work->startZ = 0;
}

// Two circling points that shed coloured sparks.
void duelResult_SpiralFireworkProc(void) {
    s16 rot[2];
    Vec pos[2];
    Vec prev[2];
    f32 angle[2];
    f32 tilt[2];
    DuelResultSpiralWork *work;
    DuelResultSpiralBC *bc;
    HmfData *hmf;
    HmfModelData_Unk64_Unk60_Unk54_Struct *p;
    DuelResultSpiralSpark *part;
    s16 model;
    s16 i;
    s16 j;
    s16 n;
    s16 c;
    f32 s;
    f32 t;
    f32 a;
    f32 tc;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;
    f32 ox;
    f32 oy;
    f32 oz;

    work = HuPrcCurrentGet()->user_data;
    model = ModelRead3(0xB0034, 0x6A8);
    Hu3DModelObjAllAttrChange(model, 0x20000, 0x20000);
    hmf = HmfModelData[model].hmf;
    for (i = 0; i < hmf->unk10; i++) {
        n = hmf->unk60[i].unk22;
        p = hmf->unk60[i].unk54;
        for (j = 0; j < n; j++, p++) {
            p->unk00 |= 0x80;
        }
    }
    Hu3DModelRemakeStatic(model);
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelDynamicFree(model);
    HuParticleSetup(model, -1, 0, duelResult_UpdateBurst);
    HuParticleFlagSet(model, 8, 8);
    bc = (DuelResultSpiralBC *)HmfModelData[model].unkBC;
    Hu3DModelAttrChange(model, 4, 4);
    Hu3DModelAttrChange(model, 4, 0);
    HuParticleCountSet(model, 0);
    bc->update = duelResult_UpdateSparks;
    HuParticleFlagSet(model, 2, 0);
    work->curStart = work->start;
    pos[0].x = sindf(0.0f) * 150.0f + work->curStart.x;
    pos[0].y = work->curStart.y;
    pos[0].z = cosdf(0.0f) * 150.0f + work->curStart.z;
    prev[0] = pos[0];
    tilt[0] = angle[0] = 0.0f;
    rot[0] = 0;
    pos[1].x = sindf(180.0f) * 150.0f + work->curStart.x;
    pos[1].y = work->curStart.y;
    pos[1].z = cosdf(180.0f) * 150.0f + work->curStart.z;
    prev[1] = pos[1];
    tilt[1] = angle[1] = 180.0f;
    rot[1] = 180;
    while (TRUE) {
        HuPrcVSleep();
        for (j = 0; j < 2; j++) {
            prev[j] = pos[j];
            dx = sindf(rot[j]) * 150.0f;
            dz = cosdf(rot[j]) * 150.0f;
            t = sindf(tilt[j]) * 10.0f;
            pos[j].x = dx * cosdf(t) + work->curStart.x;
            pos[j].y = dx * -sindf(t) + work->curStart.y;
            pos[j].z = dz + work->curStart.z;
            rot[j] += 5;
            if (rot[j] > 360) {
                rot[j] -= 360;
            }
            angle[j] += 20.0f;
            if (angle[j] > 360.0f) {
                angle[j] -= 360.0f;
            }
            tilt[j] += 1.0f;
            if (tilt[j] > 360.0f) {
                tilt[j] -= 360.0f;
            }
            dx = prev[j].x - pos[j].x;
            dy = prev[j].y - pos[j].y;
            dz = prev[j].z - pos[j].z;
            len = HuSqrtf(dx * dx + dy * dy + dz * dz);
            if (len == 0.0f) {
                continue;
            }
            dx /= len;
            dy /= len;
            dz /= len;
            t = angle[j];
            ox = dx * dy * (1.0f - cosdf(t)) - dz * sindf(t);
            oy = dy * dy + (1.0f - dy * dy) * cosdf(t);
            oz = dy * dz * (1.0f - cosdf(t)) + dx * sindf(t);
            ox = (dx * 0.7f + ox * 0.3f) * len * 0.7f;
            oy = (dy * 0.7f + oy * 0.3f) * len * 0.7f;
            oz = (dz * 0.7f + oz * 0.3f) * len * 0.7f;
            c = rand8() & 3;
            part = duelResult_SpawnSpark(model, pos[j].x, pos[j].y, pos[j].z, ox, oy, oz, duelResult_SpiralColors[c].r, duelResult_SpiralColors[c].g, duelResult_SpiralColors[c].b);
            part->size = 1.0f;
            ox = -(dx * dy * (1.0f - cosdf(t)) - dz * sindf(t));
            oy = -(dy * dy + (1.0f - dy * dy) * cosdf(t));
            oz = -(dy * dz * (1.0f - cosdf(t)) + dx * sindf(t));
            ox = (dx * 0.7f + ox * 0.3f) * len * 0.7f;
            oy = (dy * 0.7f + oy * 0.3f) * len * 0.7f;
            oz = (dz * 0.7f + oz * 0.3f) * len * 0.7f;
            c = rand8() & 3;
            part = duelResult_SpawnSpark(model, pos[j].x, pos[j].y, pos[j].z, ox, oy, oz, duelResult_SpiralColors[c].r, duelResult_SpiralColors[c].g, duelResult_SpiralColors[c].b);
            part->size = 1.0f;
        }
    }
}
