#include "common.h"
#include "ovl_81.h"

extern s32 mbdPtclRiseOnF;
extern s16 mbdPtclRiseModel;
extern omObjData *mbdPtclRiseObj;

void sMBDPtclRiseAdd(s16);

Process *MBDModelAnimCreateSpeed(s32, Vec *, Vec *, f32, s32, f32);

extern D_800CCF58_main_Struct *D_800CCF58_main;
void HuParticleFlagSet(s16, s32, s32);
void HuParticleCountSet(s16, s32);

typedef struct NameModelWork {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
} NameModelWork;

extern Vec mbdPtclRisePos;

typedef struct NameEffectArgs {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ Vec *pos;
    /* 0x0C */ f32 scale;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ char unk18[8];
} NameEffectArgs; // sizeof 0x20

extern Object *mbdBurstModels[];

// Creates several copies of a model around a point.
void sMBDModelBurstProc(void) {
    NameEffectArgs *work = HuPrcCurrentGet()->user_data;
    s32 modelNo = work->unk00;
    s32 count = work->unk04;
    Vec *src = work->pos;
    f32 scale = work->scale;
    s32 delay = work->unk10;
    s32 mode = work->unk14;
    Vec pos;
    Vec ofs[6] = {
        { 0.0f, 2.0f, 0.0f },
        { 8.0f, 4.0f, 8.0f },
        { -8.0f, -2.0f, -8.0f },
        { 8.0f, 6.0f, -8.0f },
        { -8.0f, 0.0f, 8.0f },
        { 0.0f, 10.0f, 0.0f },
    };
    s32 i;

    HuVecCopy3F(&pos, src);
    for (i = 0; i < count; i++) {
        mbdBurstModels[i] = MBDModelCreate(modelNo, NULL);
        if (mode == 0) {
            Hu3DModelTaskModeSet(mbdBurstModels[i]->omObj1->model[0], 0x800);
            Hu3DModelAttrChange(mbdBurstModels[i]->omObj1->model[0], 0x180, 0);
            Hu3DModelRemakeStatic(mbdBurstModels[i]->omObj1->model[0]);
        }
        MBDModelTempAllocFree(mbdBurstModels[i]);
        Hu3DMotionAttrChange(mbdBurstModels[i]->omObj1->model[0], 2, 0);
        HuVecCopy3F(&mbdBurstModels[i]->coords, &pos);
        mbdBurstModels[i]->coords.x += scale * ofs[i % 6].x;
        mbdBurstModels[i]->coords.y += scale * ofs[i % 6].y;
        mbdBurstModels[i]->coords.z += scale * ofs[i % 6].z;
        HuPrcSleep(delay);
    }
    MBDModelMotionWait(mbdBurstModels[i - 1]);
    for (i = 0; i < count; i++) {
        MBDModelKill(mbdBurstModels[i]);
    }
    omDelPrcObj(NULL);
}

void sMBDModelBurstProc(void);

// Start a burst of copies of a model around a point.
Process *MBDModelBurstCreate(s32 arg0, s32 arg1, Vec *pos, f32 scale, s32 arg4) {
    Process *process = omAddPrcObj(sMBDModelBurstProc, 0, 0, 0x40);
    NameEffectArgs *work = HuMemMemoryAlloc(process->heap, sizeof(NameEffectArgs));

    process->user_data = work;
    work->unk00 = arg0;
    work->unk04 = arg1;
    work->pos = pos;
    work->scale = scale;
    work->unk10 = arg4;
    work->unk14 = 0;
    return process;
}

// Same burst without the see-through render settings.
Process *MBDModelBurstPlainCreate(s32 arg0, s32 arg1, Vec *pos, f32 scale, s32 arg4) {
    Process *process = omAddPrcObj(sMBDModelBurstProc, 0, 0, 0x40);
    NameEffectArgs *work = HuMemMemoryAlloc(process->heap, sizeof(NameEffectArgs));

    process->user_data = work;
    work->unk00 = arg0;
    work->unk04 = arg1;
    work->pos = pos;
    work->scale = scale;
    work->unk10 = arg4;
    work->unk14 = 1;
    return process;
}

typedef struct NameMoveArgs {
    /* 0x00 */ s32 type;
    /* 0x04 */ Vec *start;
    /* 0x08 */ Vec *end;
    /* 0x0C */ f32 scale;
    /* 0x10 */ Object *object;
    /* 0x14 */ s32 flag;
    /* 0x18 */ char unk18[8];
} NameMoveArgs; // sizeof 0x20

// Move an animated model until its motion ends, then remove it.
void sMBDModelAnimMoveProc(void) {
    NameMoveArgs *args = HuPrcCurrentGet()->user_data;
    Vec *src = args->end;
    Vec vel = { 0.0f, 0.0f, 0.0f };
    Object *obj = args->object;
    s32 delay = args->flag;

    if (src != NULL) {
        HuVecCopy3F(&vel, src);
    }
    if (delay != 0) {
        HuPrcSleep(delay - 1);
        Hu3DMotionAttrChange(obj->omObj1->model[0], 1, 0);
        MBDModelDispOn(obj);
    }
    while (!(MBDMotionCheck(obj) & 1)) {
        HuPrcVSleep();
        HuVecAdd(&obj->coords, &obj->coords, &vel);
    }
    MBDModelKill(obj);
    omDelPrcObj(NULL);
}

// Create a one-shot animated model with a motion speed.
Process *MBDModelAnimCreateSpeed(s32 type, Vec *start, Vec *end, f32 scale, s32 flag, f32 speed) {
    Object *object = MBDModelCreate(type, NULL);
    Process *process;
    NameMoveArgs *work;

    Hu3DModelTaskModeSet(object->omObj1->model[0], 0x800);
    Hu3DModelAttrChange(object->omObj1->model[0], 0x180, 0);
    Hu3DModelRemakeStatic(object->omObj1->model[0]);
    Hu3DMotionSpeedSet(object->omObj1->model[0], speed);
    MBDModelTempAllocFree(object);
    if (flag) {
        Hu3DMotionAttrChange(object->omObj1->model[0], 2, 1);
        MBDModelDispOff(object);
    } else {
        Hu3DMotionAttrChange(object->omObj1->model[0], 2, 0);
    }
    HuVecCopy3F(&object->coords, start);
    HuVecCopyXYZ(&object->scale, scale, scale, scale);
    process = omAddPrcObj(sMBDModelAnimMoveProc, 0, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, sizeof(NameMoveArgs));
    process->user_data = work;
    work->type = type;
    work->start = start;
    work->end = end;
    work->scale = scale;
    work->object = object;
    work->flag = flag;
    return process;
}

// Create a one-shot animated model that can wait before starting.
void MBDModelAnimCreateDelay(s32 arg0, Vec *arg1, Vec *arg2, f32 arg3, s32 arg4) {
    MBDModelAnimCreateSpeed(arg0, arg1, arg2, arg3, arg4, 1.0f);
}

// Create a one-shot animated model.
void MBDModelAnimCreate(s32 arg0, Vec *arg1, Vec *arg2, f32 arg3) {
    MBDModelAnimCreateSpeed(arg0, arg1, arg2, arg3, 0, 1.0f);
}

// Particle hook: pieces fly out from a ball shape and slow down.
void sMBDPtclBurstHook(s16 modelId) {
    HmfModelData_UnkBC_Struct *st;
    HmfData *hmf;
    HmfModelData_UnkBC_Unk58_Struct *p;
    u16 n;
    s16 i;
    s16 side;

    hmf = HmfModelData[modelId].hmf;
    st = HmfModelData[modelId].unkBC;
    if (st->unk00 == -1) {
        n = hmf->unk1A;
    } else {
        n = hmf->unk60[st->unk00].unk2E;
    }
    if (st->unk02 == 0) {
        st->unk04 &= ~4;
        side = HuSqrtf(hmf->unk1A);
        for (i = 0, p = st->unk58; i < (s16)n; i++, p++) {
            p->unk0C = p->unk10 = p->unk14 = 0.0f;
            p->unk24 = sindf(360.0f / side * (i % side)) * sindf(180.0f / side * (i / side));
            p->unk28 = cosdf(180.0f / side * (i / side));
            p->unk2C = cosdf(360.0f / side * (i % side)) * sindf(180.0f / side * (i / side));
            p->unk0C = p->unk24 * 50.0f;
            p->unk10 = p->unk28 * 50.0f;
            p->unk14 = p->unk2C * 50.0f;
            p->unk04 = (rand8() & 0xF) + 5;
            p->unk08 = 3.0f;
        }
    }
    p = st->unk58;
    for (i = 0; i < (s16)n; i++, p++) {
        p->unk0C += p->unk24 * p->unk04;
        p->unk10 += p->unk28 * p->unk04;
        p->unk14 += p->unk2C * p->unk04;
        p->unk04 *= 0.98f;
        p->unk08 *= 0.9f;
    }
    if (++st->unk02 > 100) {
        st->unk04 |= 4;
    }
}

// Create a particle model with a hook.
s32 MBDPtclModelCreate(s32 file, s32 arg1) {
    s32 model = (u16)(s16)ModelRead3(file, 0xAA9);

    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelObjAllAttrChange(model, 0x20000, 0x20000);
    Hu3DModelAttrChange(model, 0x180, 0);
    Hu3DModelRemakeStatic(model);
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelDynamicFree(model);
    Hu3DModelCameraSet(model, 1);
    Hu3DMotionSpeedSet(model, 0.5f);
    Hu3DModelScaleSet(model, 0.1f, 0.1f, 0.1f);
    HuParticleSetup((s16)model, -1, arg1, sMBDPtclBurstHook);
    return model;
}

// Remove a particle model.
void MBDPtclModelKill(s16 arg0) {
    Hu3DModelKill(arg0);
}

// Set the position of a particle model.
void MBDPtclModelPosSet(s16 model, Vec *pos) {
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
}

// Restart a motion once it reaches its end.
void MBDModelMotionLoopReset(s32 mdl) {
    if (HmfModelData[mdl].unk40 >= D_800CCF58_main[HmfModelData[mdl].unk02].unk02) {
        Hu3DMotionTimeSet((s16)mdl, 0.0f);
        HuParticleFlagSet((s16)mdl, 4, 0);
        HuParticleCountSet((s16)mdl, 0);
    }
}

// Return 1 when the motion has reached its end.
s32 MBDModelMotionDoneCheck(s32 model) {
    if (D_800CCF58_main[HmfModelData[model].unk02].unk02 <= HmfModelData[model].unk40) {
        return 1;
    }
    return 0;
}

void HuParticleSetup(s16, s32, s32, void *);
void sMBDPtclRiseMain(void);
void MBDPtclRiseParamSet(s16 model, f32 a, f32 b);
void sMBDPtclRiseHook(s16 modelId);

// Create the rising particle effect.
void MBDPtclRiseCreate(Vec *pos) {
    s16 model;

    model = ModelRead3(0xB0032, 0xAA9);
    mbdPtclRiseModel = model;
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelObjAllAttrChange(model, 0x20000, 0x20000);
    Hu3DModelCameraSet(model, 1);
    Hu3DModelRemakeStatic(model);
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelDynamicFree(model);
    HuParticleSetup(model, -1, 0, sMBDPtclRiseHook);
    MBDPtclRiseParamSet(model, 5.0f, 1.0f);
    mbdPtclRiseOnF = 0;
    mbdPtclRiseObj = omAddObj(2000, 10, 10, -1, (omObjFunc)sMBDPtclRiseMain);
    HuVecCopy3F(&mbdPtclRisePos, pos);
}

// Add new rising particles while the effect is on.
void sMBDPtclRiseMain(void) {
    if (mbdPtclRiseOnF != 0) {
        sMBDPtclRiseAdd(mbdPtclRiseModel);
        sMBDPtclRiseAdd(mbdPtclRiseModel);
    }
}

// Turn the rising effect on.
void MBDPtclRiseStart(void) {
    mbdPtclRiseOnF = 1;
}

// Turn the rising effect off.
void MBDPtclRiseStop(void) {
    mbdPtclRiseOnF = 0;
}

// Remove the rising effect.
void MBDPtclRiseKill(void) {
    Hu3DModelKill(mbdPtclRiseModel);
    omDelObj(mbdPtclRiseObj);
}

// Set the rise and turn speeds.
void MBDPtclRiseParamSet(s16 model, f32 a, f32 b) {
    NameModelWork *work = (NameModelWork *)HmfModelData[model].unkBC;

    work->unk08 = a;
    work->unk0C = b;
}

// Start one unused particle at a random place on the ring.
void sMBDPtclRiseAdd(s16 modelId) {
    HmfModelData_UnkBC_Struct *st;
    u16 n;
    HmfData *hmf;
    HmfModelData_UnkBC_Unk58_Struct *p;
    s16 i;

    hmf = HmfModelData[modelId].hmf;
    st = HmfModelData[modelId].unkBC;
    p = st->unk58;
    n = hmf->unk1A;
    for (i = 0; i < (s16)n; i++, p++) {
        if (p->unk08 <= 0.0f) {
            p->unk18 = (rand8() * 75 >> 6) + 100;
            p->unk1C = st->unk08;
            p->unk20 = rand8() * 45 >> 5;
            p->unk0C = sindf(p->unk20) * p->unk18 / 20.0f + mbdPtclRisePos.x + 142.0f;
            p->unk10 = mbdPtclRisePos.y;
            p->unk14 = cosdf(p->unk20) * p->unk18 / 20.0f + mbdPtclRisePos.z;
            p->unk08 = 0.3f;
            break;
        }
    }
}

// Particle hook: particles circle upward and fade.
void sMBDPtclRiseHook(s16 modelId) {
    HmfModelData_UnkBC_Struct *st;
    u16 n;
    HmfData *hmf;
    HmfModelData_UnkBC_Unk58_Struct *p;
    s16 i;

    hmf = HmfModelData[modelId].hmf;
    st = HmfModelData[modelId].unkBC;
    n = hmf->unk1A;
    if (st->unk02 == 0) {
        st->unk04 &= ~4;
        p = st->unk58;
        for (i = 0; i < (s16)n; i++, p++) {
            p->unk08 = p->unk24 = p->unk28 = p->unk2C = p->unk0C = p->unk10 = p->unk14 = 0.0f;
            p->unk04 = 1.0f;
        }
        st->unk02++;
    }
    p = st->unk58;
    for (i = 0; i < (s16)n; i++, p++) {
        if (p->unk08 > 0.0f) {
            p->unk0C = sindf(p->unk20) * p->unk18 / 20.0f + mbdPtclRisePos.x + 142.0f;
            p->unk10 += p->unk1C;
            p->unk14 = cosdf(p->unk20) * p->unk18 / 20.0f + mbdPtclRisePos.z;
            p->unk20 = (400.0f - p->unk18) / 20.0f * st->unk0C + p->unk20;
            if (p->unk20 > 360.0f) {
                p->unk20 -= 360.0f;
            }
            p->unk08 -= 0.015f;
        } else {
            p->unk08 = 0.0f;
        }
    }
}
