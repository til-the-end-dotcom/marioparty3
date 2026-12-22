#include "common.h"
#include "game/hmfman.h"

// Small particle effects drawn with a model whose quads are the particles (set up by func_80013390_main).
// Two kinds are built here:
// - an emitter, which drops flickering particles from a square area until it is told to stop,
// - a pool of up to 8 sets of one-shot bursts, where each burst is a ring that flies outwards.
// Per particle (0x30 bytes): 0x04 life, 0x08 size, 0x0C position, 0x18 velocity.
// Effect settings: 0x02 frame counter, 0x04 flags (1 = emitting, 4 = finishing/idle), 0x08 start size,
// 0x0C lifetime in frames, 0x10 width of the emit area, 0x14 emit timer (negative = no limit), 0x1C emitter position.

extern void func_8000D06C_main(omObjData *);

extern s16 func_8000CC98_main(s32 arg0, s32 arg1);
extern void func_80013390_main(
    s16 arg0, s32 arg1, s32 arg2, void (*arg3)(void));
extern void func_8000D268_main(s16);

// Load a particle model for an emitter: start size 5, lifetime 20 frames, all particles at rest
// with a downward speed of 10.
s16 func_8000CBA0_main(s32 arg0, s32 arg1) {
    s16 modelId;
    s16 i;
    f32 zeroValue;
    f32 fallSpeed;
    u8 *fx;
    u8 *hmf;
    u8 *particle;

    modelId = func_8000CC98_main(arg0, arg1 & ~0x60);
    func_80013390_main(modelId, -1, 0, func_8000D268_main);

    hmf = (u8 *)HmfModelData[modelId].hmf;
    fx = (u8 *)HmfModelData[modelId].unkBC;
    particle = *(u8 **)(fx + 0x58);

    *(f32 *)(fx + 0x08) = 5.0f;
    *(f32 *)(fx + 0x0C) = 20.0f;
    i = 0;
    if (*(s16 *)(hmf + 0x1A) > 0) {
        zeroValue = 0.0f;
        fallSpeed = -10.0f;
        do {
            *(f32 *)(particle + 0x14) = zeroValue;
            *(f32 *)(particle + 0x10) = zeroValue;
            *(f32 *)(particle + 0x0C) = zeroValue;
            *(f32 *)(particle + 0x20) = zeroValue;
            *(f32 *)(particle + 0x18) = zeroValue;
            *(f32 *)(particle + 0x1C) = fallSpeed;
            *(f32 *)(particle + 0x08) = zeroValue;
            *(f32 *)(particle + 0x04) = zeroValue;
            i++;
            particle += 0x30;
        } while (i < *(s16 *)(hmf + 0x1A));
    }

    return modelId;
}

// Load a model to be used for particles: put it at the origin, set object flag 0x20000 and make it
// static (func_8001C448_main, func_8001C954_main, func_8001C514_main).
s16 func_8000CC98_main(s32 arg0, s32 arg1) {
    s16 modelId;

    modelId = func_8000B108_main(arg0, arg1);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    func_8001C2FC_main(modelId, 0x20000, 0x20000);
    func_8001C448_main(modelId);
    func_8001C954_main(modelId);
    func_8001C514_main(modelId);

    return modelId;
}

// Change the particle start size, lifetime in frames and fall speed. Fall speed applies to all particles.
void func_8000CD00_main(s16 modelId, f32 size, f32 frames, f32 fallSpeed) {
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
s32 func_8000CD74_main(s16 modelId, f32 x, f32 y, f32 z) {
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
s16 func_8000CED8_main(s32 arg0, s32 arg1) {
    omObjData *obj;
    s16 modelId;
    HmfModelData_UnkBC_Struct *fx;
    f32 zeroValue;

    obj = omAddObj(1000, 0, 0, -1, func_8000D06C_main);

    modelId = func_8000CBA0_main(arg0, arg1);
    obj->work[0] = modelId;

    fx = HmfModelData[modelId].unkBC;

    zeroValue = 0.0f;
    *(f32 *)((u8 *)fx + 0x24) = zeroValue;
    *(f32 *)((u8 *)fx + 0x20) = zeroValue;
    *(f32 *)((u8 *)fx + 0x1C) = zeroValue;

    fx->unk04 |= 1;

    *(f32 *)((u8 *)fx + 0x10) = 100.0f;
    *(f32 *)((u8 *)fx + 0x14) = -1.0f;

    return modelId;
}

// Move the emitter.
void func_8000CFA4_main(s16 modelId, f32 x, f32 y, f32 z) {
    HmfModelData_UnkBC_Struct *fx;

    fx = HmfModelData[modelId].unkBC;

    *(f32 *)((u8 *)fx + 0x1C) = x;
    *(f32 *)((u8 *)fx + 0x20) = y;
    *(f32 *)((u8 *)fx + 0x24) = z;
}

// Stop emitting after the given number of frames.
void func_8000CFD8_main(s16 modelId, s16 timer) {
    HmfModelData_UnkBC_Struct *fx;

    fx = HmfModelData[modelId].unkBC;
    *(f32 *)((u8 *)fx + 0x14) = (f32)timer;
}

// Set the width of the square area that particles start in.
void func_8000D018_main(s16 modelId, f32 width) {
    HmfModelData_UnkBC_Struct *fx;

    fx = HmfModelData[modelId].unkBC;
    *(f32 *)((u8 *)fx + 0x10) = width;
}

extern void func_800138EC_main(s16 arg0, s32 arg1, s32 arg2);

// End the emitter: no new particles, and the model and object are removed once the last one is gone.
void func_8000D044_main(s16 modelId) {
    func_800138EC_main(modelId, 5, 4);
}

// Emitter object: handles the finishing flag and the timer, and starts one particle per frame.
void func_8000D06C_main(omObjData *obj) {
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
            func_8001ACDC_main(modelId);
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
        func_8000CD74_main(modelId, x + fx->unk1C.x, fx->unk1C.y, z + fx->unk1C.z);
    }
}

extern u8 D_80097720_main[];

// Per-frame update of an emitter's particles: move, age, and set the size from the remaining life,
// made to flicker with a 4 step table (D_80097720_main).
void func_8000D268_main(s16 modelId) {
    s16 i;
    s16 count;
    u8 *hmf;
    u8 *fx;
    u8 *particle;
    f32 zeroValue;
    f32 flickerScale;
    f32 oneValue;
    f32 life;

    hmf = (u8 *)HmfModelData[modelId].hmf;
    fx = (u8 *)HmfModelData[modelId].unkBC;
    particle = *(u8 **)(fx + 0x58);

    i = 0;
    count = *(s16 *)(hmf + 0x1A);

    if (count > 0) {
        zeroValue = 0.0f;
        flickerScale = 0.15f;
        oneValue = 1.0f;

        do {
            if (zeroValue < *(f32 *)(particle + 0x04)) {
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

                if (life <= zeroValue) {
                    *(f32 *)(particle + 0x04) = zeroValue;
                }

                *(f32 *)(particle + 0x08) =
                    ((f32)D_80097720_main[(*(s16 *)(fx + 0x02) + i) & 3] * flickerScale + oneValue) *
                    *(f32 *)(particle + 0x04);
            }

            i++;
            particle += 0x30;
        } while (i < count);
    }

    (*(u16 *)(fx + 0x02))++;
}

extern void *D_800D6A00_main[8];

// Forget all burst pools.
void func_8000D3AC_main(void) {
    s16 i;
    void **slot;

    slot = D_800D6A00_main;
    i = 0;

    do {
        *slot = 0;
        i++;
        slot++;
    } while (i < 8);
}

extern void *HuMemAllocTag(s32 size, s16 tag);

// Create a pool of count burst models with the given update function. Returns the pool slot, or -1 if all
// 8 are taken. Each pool entry is 0x10 bytes with the model id at 0x02.
s16 func_8000D3E0_main(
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
    f32 zeroValue;

    poolSlot = D_800D6A00_main;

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
        zeroValue = 0.0f;

        do {
            modelId = func_8000CC98_main(
                dataNum, modelAttr | 4);

            *(s16 *)(entry + 0x02) = modelId;

            func_80013390_main(
                modelId, -1, 0, callback);

            func_800138EC_main(modelId, 6, 6);

            *(f32 *)(entry + 0x0C) = zeroValue;
            *(f32 *)(entry + 0x08) = zeroValue;
            *(f32 *)(entry + 0x04) = zeroValue;
            *(s16 *)(entry + 0x00) = 0;

            i++;
            entry += 0x10;
        } while (i < count);
    }

    return slot;
}

extern s32 func_80013928_main(s16 modelId);
extern void func_80013954_main(s16 modelId, s32 value);

// Fire one burst at (x, y, z) using an idle model of the pool. Returns its model id, or -1 if all are busy.
s16 func_8000D550_main(s16 poolIndex, f32 x, f32 y, f32 z) {
    u8 *pool;
    u8 *entry;
    s16 i;
    s16 modelId;

    pool = (u8 *)D_800D6A00_main[poolIndex];
    entry = *(u8 **)(pool + 0x04);

    i = 0;
    if (*(s16 *)pool > 0) {
        do {
            modelId = *(s16 *)(entry + 0x02);

            if (func_80013928_main(modelId) & 4) {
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
    func_80013954_main(modelId, 0);
    func_800138EC_main(modelId, 6, 0);
    func_8001C258_main(modelId, 4, 0);

    return modelId;
}

extern s16 func_8000D3E0_main(
    s32 arg0, s32 arg1, s16 arg2, void (*arg3)(void));
extern void func_8000D694_main(s16);

// Create a pool of ring bursts using model data 0x85.
s16 func_8000D658_main(s32 modelAttr, s16 count) {
    return func_8000D3E0_main(
        0x85, modelAttr, count, func_8000D694_main);
}

// Ring burst: on frame 0 the particles start at the centre, spread evenly around a circle. They then fly
// out while slowing and dropping, shrink, and after 8 frames the model is marked idle and hidden.
void func_8000D694_main(s16 modelId) {
    u8 *hmf;
    u8 *fx;
    u8 *particle;
    s32 upSpeed;
    s32 circle;
    s16 frame;
    s16 idle;
    s16 i;
    u16 count;
    f32 zeroValue;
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
            zeroValue = 0.0f;
            circle = 360;
            upSpeed = 5;

            for (; i < (s16)count; i++, particle += 0x30) {
                *(f32 *)(particle + 0x14) = zeroValue;
                *(f32 *)(particle + 0x10) = zeroValue;
                *(f32 *)(particle + 0x0C) = zeroValue;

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
            func_8001C258_main(modelId, 4, 4);
        }
    }
}
