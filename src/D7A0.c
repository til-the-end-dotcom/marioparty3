// Small particle effects drawn with a model whose quads are the particles (set up by
// HuParticleSetup).
// Two kinds are built here:
// - an emitter, which drops flickering particles from a square area until it is told to stop,
// - a pool of up to 8 sets of one-shot bursts, where each burst is a ring that flies outwards.
// Per particle (0x30 bytes): 0x04 life, 0x08 size, 0x0C position, 0x18 velocity.
// Effect settings: 0x02 frame counter, 0x04 flags (1 = emitting, 2 = update function not
// called, 4 = finishing/idle), 0x08 start size,
// 0x0C lifetime in frames, 0x10 width of the emit area, 0x14 emit timer (negative = no limit), 0x1C
//      emitter position.

#include "common.h"
#include "game/hmfman.h"

extern void HuParticleEmitterUpdate(omObjData *);

extern s16 HuParticleModelLoad(s32 dataId, s32 attr);
extern void HuParticleSetup(
    s16 model, s32 mode, s32 name, void (*func)(void));
extern void HuParticleFallUpdate(s16);

// Load a particle model for an emitter: start size 5, lifetime 20 frames, all particles at rest
// with a downward speed of 10.
s16 HuParticleModelCreate(s32 dataId, s32 attr) {
    s16 modelId;
    s16 i;
    f32 zero;
    f32 fallSpeed;
    u8 *fx;
    u8 *hmf;
    u8 *particle;

    modelId = HuParticleModelLoad(dataId, attr & ~0x60);
    HuParticleSetup(modelId, -1, 0, HuParticleFallUpdate);

    hmf = (u8 *)HmfModelData[modelId].hmf;
    fx = (u8 *)HmfModelData[modelId].unkBC;
    particle = *(u8 **)(fx + 0x58);

    *(f32 *)(fx + 0x08) = 5.0f;
    *(f32 *)(fx + 0x0C) = 20.0f;
    i = 0;
    if (*(s16 *)(hmf + 0x1A) > 0) {
        zero = 0.0f;
        fallSpeed = -10.0f;
        do {
            *(f32 *)(particle + 0x14) = zero;
            *(f32 *)(particle + 0x10) = zero;
            *(f32 *)(particle + 0x0C) = zero;
            *(f32 *)(particle + 0x20) = zero;
            *(f32 *)(particle + 0x18) = zero;
            *(f32 *)(particle + 0x1C) = fallSpeed;
            *(f32 *)(particle + 0x08) = zero;
            *(f32 *)(particle + 0x04) = zero;
            i++;
            particle += 0x30;
        } while (i < *(s16 *)(hmf + 0x1A));
    }

    return modelId;
}

// Load a model to be used for particles: put it at the origin, set object flag 0x20000, rebuild it
// with that flag, give it its own vertex buffers to animate, then free the data a rebuild would
// need.
s16 HuParticleModelLoad(s32 dataId, s32 attr) {
    s16 modelId;

    modelId = ModelRead3(dataId, attr);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelObjAllAttrChange(modelId, 0x20000, 0x20000);
    Hu3DModelRemakeStatic(modelId);
    Hu3DModelVtxBufferCopy(modelId);
    Hu3DModelDynamicFree(modelId);

    return modelId;
}

// Change the particle start size, lifetime in frames and fall speed. Fall speed applies to all
// particles.
void HuParticleEmitterParamSet(s16 modelId, f32 size, f32 frames, f32 fallSpeed) {
    s16 i;
    u8 *hmf;
    u8 *fx;
    u8 *particle;

    hmf = (u8 *)HmfModelData[modelId].hmf;
    fx = (u8 *)HmfModelData[modelId].unkBC;
    particle = *(u8 **)(fx + 0x58);

    *(f32 *)(fx + 0x08) = size;
    *(f32 *)(fx + 0x0C) = frames;

    i = 0;
    if (*(s16 *)(hmf + 0x1A) > 0) {
        do {
            *(f32 *)(particle + 0x1C) = -fallSpeed;
            i++;
            particle += 0x30;
        } while (i < *(s16 *)(hmf + 0x1A));
    }
}

// Start one free particle at (x, y, z) with a random size between 73% and 100% of the start size.
// Returns 0 if every particle is still alive.
s32 HuParticleEmit(s16 modelId, f32 x, f32 y, f32 z) {
    s16 i;
    u8 *hmf;
    u8 *fx;
    u8 *particle;
    f32 startSize;
    f32 life;
    u8 random;

    hmf = (u8 *)HmfModelData[modelId].hmf;
    fx = (u8 *)HmfModelData[modelId].unkBC;
    particle = *(u8 **)(fx + 0x58);

    i = 0;
    if (*(s16 *)(hmf + 0x1A) > 0) {
        do {
            if (*(f32 *)(particle + 0x04) <= 0.0f) {
                *(f32 *)(particle + 0x0C) = x;
                *(f32 *)(particle + 0x10) = y;
                *(f32 *)(particle + 0x14) = z;

                random = rand8();
                startSize = *(f32 *)(fx + 0x08);

                life = (startSize * 0.7f) +
                        ((startSize * 0.3f) *
                         ((f32)((random % 10) + 1) * 0.1f));

                *(f32 *)(particle + 0x08) = life;
                *(f32 *)(particle + 0x04) = life;
                return 1;
            }

            i++;
            particle += 0x30;
        } while (i < *(s16 *)(hmf + 0x1A));
    }

    return 0;
}

// Create a particle emitter at the origin with a 100 wide emit area and no time limit.
// Returns the model id, which the other emitter functions take.
s16 HuParticleEmitterCreate(s32 dataId, s32 attr) {
    omObjData *obj;
    s16 modelId;
    HmfModelData_UnkBC_Struct *fx;
    f32 zero;

    obj = omAddObj(1000, 0, 0, -1, HuParticleEmitterUpdate);

    modelId = HuParticleModelCreate(dataId, attr);
    obj->work[0] = modelId;

    fx = HmfModelData[modelId].unkBC;

    zero = 0.0f;
    *(f32 *)((u8 *)fx + 0x24) = zero;
    *(f32 *)((u8 *)fx + 0x20) = zero;
    *(f32 *)((u8 *)fx + 0x1C) = zero;

    fx->unk04 |= 1;

    *(f32 *)((u8 *)fx + 0x10) = 100.0f;
    *(f32 *)((u8 *)fx + 0x14) = -1.0f;

    return modelId;
}

// Move the emitter.
void HuParticleEmitterPosSet(s16 modelId, f32 x, f32 y, f32 z) {
    HmfModelData_UnkBC_Struct *fx;

    fx = HmfModelData[modelId].unkBC;

    *(f32 *)((u8 *)fx + 0x1C) = x;
    *(f32 *)((u8 *)fx + 0x20) = y;
    *(f32 *)((u8 *)fx + 0x24) = z;
}

// Stop emitting after the given number of frames.
void HuParticleEmitterTimerSet(s16 modelId, s16 timer) {
    HmfModelData_UnkBC_Struct *fx;

    fx = HmfModelData[modelId].unkBC;
    *(f32 *)((u8 *)fx + 0x14) = (f32)timer;
}

// Set the width of the square area that particles start in.
void HuParticleEmitterWidthSet(s16 modelId, f32 width) {
    HmfModelData_UnkBC_Struct *fx;

    fx = HmfModelData[modelId].unkBC;
    *(f32 *)((u8 *)fx + 0x10) = width;
}

extern void HuParticleFlagSet(s16 model, s32 clearBits, s32 setBits);

// End the emitter: no new particles, and the model and object are removed once the last one is
// gone.
void HuParticleEmitterKill(s16 modelId) {
    HuParticleFlagSet(modelId, 5, 4);
}

// Emitter object: handles the finishing flag and the timer, and starts one particle per frame.
void HuParticleEmitterUpdate(omObjData *obj) {
    s16 modelId;
    s16 i;
    HmfData *hmf;
    HmfModelData_UnkBC_Struct *fx;
    HmfModelData_UnkBC_Unk58_Struct *particle;
    f32 x;
    f32 z;

    modelId = obj->work[0];
    hmf = HmfModelData[modelId].hmf;
    fx = HmfModelData[modelId].unkBC;

    if (fx->unk04 & 4) {
        particle = fx->unk58;
        for (i = 0; i < hmf->unk1A; i++, particle++) {
            if (particle->unk04 > 0.0f) {
                break;
            }
        }
        if (i == hmf->unk1A) {
            Hu3DModelKill(modelId);
            omDelObj(obj);
            return;
        }
        fx->unk04 &= ~1;
    }

    if (fx->unk14 >= 0.0f) {
        fx->unk14 -= 1.0f;
        if (fx->unk14 <= 0.0f) {
            fx->unk04 &= ~1;
        }
    }

    if (fx->unk04 & 1) {
        x = rand8() * fx->unk10 / 256.0f - fx->unk10 / 2.0f;
        z = rand8() * fx->unk10 / 256.0f - fx->unk10 / 2.0f;
        HuParticleEmit(modelId, x + fx->unk1C.x, fx->unk1C.y, z + fx->unk1C.z);
    }
}

extern u8 HuParticleFlickerTbl[];

// Per-frame update of an emitter's particles: move, age, and set the size from the remaining life,
// made to flicker with a 4 step table (HuParticleFlickerTbl).
void HuParticleFallUpdate(s16 modelId) {
    s16 i;
    s16 count;
    u8 *hmf;
    u8 *fx;
    u8 *particle;
    f32 zero;
    f32 flickerScale;
    f32 one;
    f32 life;

    hmf = (u8 *)HmfModelData[modelId].hmf;
    fx = (u8 *)HmfModelData[modelId].unkBC;
    particle = *(u8 **)(fx + 0x58);

    i = 0;
    count = *(s16 *)(hmf + 0x1A);

    if (count > 0) {
        zero = 0.0f;
        flickerScale = 0.15f;
        one = 1.0f;

        do {
            if (zero < *(f32 *)(particle + 0x04)) {
                *(f32 *)(particle + 0x0C) +=
                    *(f32 *)(particle + 0x18);

                *(f32 *)(particle + 0x10) +=
                    *(f32 *)(particle + 0x1C);

                *(f32 *)(particle + 0x14) +=
                    *(f32 *)(particle + 0x20);

                life = *(f32 *)(particle + 0x04) -
                       (*(f32 *)(fx + 0x08) /
                        *(f32 *)(fx + 0x0C));

                *(f32 *)(particle + 0x04) = life;

                if (life <= zero) {
                    *(f32 *)(particle + 0x04) = zero;
                }

                *(f32 *)(particle + 0x08) =
                    ((f32)HuParticleFlickerTbl[(*(s16 *)(fx + 0x02) + i) & 3] * flickerScale + one) *
                    *(f32 *)(particle + 0x04);
            }

            i++;
            particle += 0x30;
        } while (i < count);
    }

    (*(u16 *)(fx + 0x02))++;
}

extern void *HuParticleBurstPool[8];

// Forget all burst pools.
void HuParticleBurstInit(void) {
    s16 i;
    void **slot;

    slot = HuParticleBurstPool;
    i = 0;

    do {
        *slot = 0;
        i++;
        slot++;
    } while (i < 8);
}

extern void *HuMemAllocTag(s32 size, s16 tag);

// Create a pool of count burst models with the given update function. Returns the pool slot, or -1
// if all 8 are taken. Each pool entry is 0x10 bytes with the model id at 0x02.
s16 HuParticleBurstPoolCreate(
    s32 dataNum,
    s32 modelAttr,
    s16 count,
    void (*callback)(void)) {
    s16 slot;
    s16 i;
    s16 modelId;
    void **poolSlot;
    u8 *pool;
    u8 *entry;
    f32 zero;

    poolSlot = HuParticleBurstPool;

    for (slot = 0; slot < 8; slot++, poolSlot++) {
        if (*poolSlot == 0) {
            break;
        }
    }

    if (slot == 8) {
        return -1;
    }

    pool = HuMemAllocTag(8, 0x7918);
    *poolSlot = pool;

    *(s16 *)(pool + 0x00) = count;

    entry = HuMemAllocTag((s16)count << 4, 0x7918);
    *(u8 **)(pool + 0x04) = entry;

    i = 0;

    if (count > 0) {
        zero = 0.0f;

        do {
            modelId = HuParticleModelLoad(
                dataNum, modelAttr | 4);

            *(s16 *)(entry + 0x02) = modelId;

            HuParticleSetup(
                modelId, -1, 0, callback);

            HuParticleFlagSet(modelId, 6, 6);

            *(f32 *)(entry + 0x0C) = zero;
            *(f32 *)(entry + 0x08) = zero;
            *(f32 *)(entry + 0x04) = zero;
            *(s16 *)(entry + 0x00) = 0;

            i++;
            entry += 0x10;
        } while (i < count);
    }

    return slot;
}

extern s32 HuParticleFlagGet(s16 modelId);
extern void HuParticleCountSet(s16 modelId, s32 value);

// Fire one burst at (x, y, z) using an idle model of the pool. Returns its model id, or -1 if all
// are busy.
s16 HuParticleBurstStart(s16 poolIndex, f32 x, f32 y, f32 z) {
    u8 *pool;
    u8 *entry;
    s16 i;
    s16 modelId;

    pool = (u8 *)HuParticleBurstPool[poolIndex];
    entry = *(u8 **)(pool + 0x04);

    i = 0;
    if (*(s16 *)pool > 0) {
        do {
            modelId = *(s16 *)(entry + 0x02);

            if (HuParticleFlagGet(modelId) & 4) {
                break;
            }

            i++;
            entry += 0x10;
        } while (i < *(s16 *)pool);
    }

    if (i == *(s16 *)pool) {
        return -1;
    }

    modelId = *(s16 *)(entry + 0x02);

    Hu3DModelPosSet(modelId, x, y, z);
    HuParticleCountSet(modelId, 0);
    HuParticleFlagSet(modelId, 6, 0);
    Hu3DModelAttrChange(modelId, 4, 0);

    return modelId;
}

extern s16 HuParticleBurstPoolCreate(
    s32 dataId, s32 attr, s16 count, void (*func)(void));
extern void HuParticleBurstUpdate(s16);

// Create a pool of ring bursts using model data 0x85.
s16 HuParticleBurstCreate(s32 modelAttr, s16 count) {
    return HuParticleBurstPoolCreate(
        0x85, modelAttr, count, HuParticleBurstUpdate);
}

// Ring burst: on frame 0 the particles start at the center, spread evenly around a circle. They
// then fly out while slowing and dropping, shrink, and after 8 frames the model is marked idle and
// hidden.
void HuParticleBurstUpdate(s16 modelId) {
    u8 *hmf;
    u8 *fx;
    u8 *particle;
    s32 upSpeed;
    s32 circle;
    s16 frame;
    s16 idle;
    s16 i;
    u16 count;
    f32 zero;
    f32 angle;
    f32 size;

    hmf = (u8 *)HmfModelData[modelId].hmf;
    fx = (u8 *)HmfModelData[modelId].unkBC;
    count = *(u16 *)(hmf + 0x1A);
    frame = *(s16 *)(fx + 0x02);

    if (frame == 0) {
        *(u16 *)(fx + 0x04) &= ~4;
        particle = *(u8 **)(fx + 0x58);
        i = 0;

        if (frame < (s16)count) {
            zero = 0.0f;
            circle = 360;
            upSpeed = 5;

            for (; i < (s16)count; i++, particle += 0x30) {
                *(f32 *)(particle + 0x14) = zero;
                *(f32 *)(particle + 0x10) = zero;
                *(f32 *)(particle + 0x0C) = zero;

                angle = (f32)((circle / (s16)count) * i);

                *(f32 *)(particle + 0x18) = sindf(angle);

                *(f32 *)(particle + 0x1C) =
                    (f32)(upSpeed - (rand8() & 0xF));

                *(f32 *)(particle + 0x20) = cosdf(angle);
                *(f32 *)(particle + 0x04) = 15.0f;
            }
        }
    }

    idle = *(u16 *)(fx + 0x04) & 4;

    if (idle == 0) {
        particle = *(u8 **)(fx + 0x58);

        frame = *(s16 *)(fx + 0x02);
        size = cosdf((f32)frame * 11.25f) * 5.0f;

        i = 0;

        if (idle < (s16)count) {
            for (; i < (s16)count; i++, particle += 0x30) {
                *(f32 *)(particle + 0x0C) +=
                    *(f32 *)(particle + 0x18) *
                    *(f32 *)(particle + 0x04);

                *(f32 *)(particle + 0x10) +=
                    *(f32 *)(particle + 0x1C);

                *(f32 *)(particle + 0x14) +=
                    *(f32 *)(particle + 0x20) *
                    *(f32 *)(particle + 0x04);

                *(f32 *)(particle + 0x08) = size;

                *(f32 *)(particle + 0x1C) -= 2.0f;
                *(f32 *)(particle + 0x04) *= 0.7f;
            }
        }

        frame = *(u16 *)(fx + 0x02) + 1;
        *(u16 *)(fx + 0x02) = frame;

        if (frame >= 8) {
            *(u16 *)(fx + 0x04) |= 4;
            Hu3DModelAttrChange(modelId, 4, 4);
        }
    }
}
