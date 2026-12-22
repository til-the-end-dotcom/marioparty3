#include "common.h"
#include "ovl_81.h"

typedef struct ObjBobArgs {
    /* 0x00 */ Object *obj;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 amplitude;
    /* 0x0C */ f32 base;
} ObjBobArgs;

typedef struct NameScaleArgs {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ f32 target;
    /* 0x08 */ f32 speed;
    /* 0x0C */ f32 start;
} NameScaleArgs;

extern Object *mbdWarpPipeObj;
extern Process *mbdWarpPipeBobProc;
extern s32 mbdWarpPipeSeF;
extern s16 mbdWarpPipeLightModel;

void sMBDWarpPipeLower(s32);
Process *MBDObjBobCreate(omObjData *, f32, f32);
void sMBDWarpPipeRaiseProc(void);
f32 MBDVecAngleGet(Vec *arg0);
f32 MBDVecAngleGet(Vec *);

// Creates the object of model 0x3B at a position.
s32 MBDWarpPipeCreate(Vec *pos) {
    Object *obj = MBDModelCreate(0x3B, NULL);

    mbdWarpPipeObj = obj;
    HuVecCopy3F(&obj->coords, pos);
    mbdWarpPipeObj->flags |= 1;
    HuAuraCreateDefault(mbdWarpPipeObj->omObj1->model[0]);
    return (s32)mbdWarpPipeObj;
}

// Remove the warp pipe.
void MBDWarpPipeKill(void) {
    HuAuraKill(mbdWarpPipeObj->omObj1->model[0]);
    MBDModelKill(mbdWarpPipeObj);
    if (mbdWarpPipeLightModel != -1) {
        HuParticleEmitterKill(mbdWarpPipeLightModel);
        mbdWarpPipeLightModel = -1;
    }
}

// Bob an object up and down.
void sMBDObjBobProc(void) {
    ObjBobArgs *args = HuPrcCurrentGet()->user_data;
    Object *obj = args->obj;
    f32 speed = args->speed;
    f32 amplitude = args->amplitude;
    f32 base = args->base;
    f32 angle = 0.0f;

    while (TRUE) {
        obj->velocity.x = base - sindf(angle) * amplitude;
        angle += speed;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        HuPrcVSleep();
    }
}

// Start bobbing an object.
Process *MBDObjBobCreate(omObjData *obj, f32 target, f32 speed) {
    Process *process = omAddPrcObj(sMBDObjBobProc, 10, 0, 0x40);
    NameScaleArgs *args = HuMemMemoryAlloc(process->heap, sizeof(NameScaleArgs));

    process->user_data = args;
    args->obj = obj;
    args->target = target;
    args->speed = speed;
    args->start = obj->scale.x;
    return process;
}

// Start the pipe bobbing.
void MBDWarpPipeBobStart(void) {
    mbdWarpPipeBobProc = MBDObjBobCreate((omObjData *)mbdWarpPipeObj, 5.0f, 2.0f);
}

// Stop the pipe bobbing.
void MBDWarpPipeBobStop(void) {
    if (mbdWarpPipeBobProc != NULL) {
        omDelPrcObj(mbdWarpPipeBobProc);
        mbdWarpPipeBobProc = NULL;
    }
}

// Lower the pipe into view.
void sMBDWarpPipeLower(s32 arg0) {
    if (mbdWarpPipeSeF != 0) {
        HuAudFXPlay(0x1EA);
    }
    switch (arg0) {
        case 0:
            mbdWarpPipeObj->velocity.x = 70.0f;
            do {
                mbdWarpPipeObj->velocity.x -= 2.0f;
                HuPrcVSleep();
            } while (mbdWarpPipeObj->velocity.x >= 30.0f);
            break;
        case 1:
            mbdWarpPipeObj->velocity.x = 120.0f;
            do {
                mbdWarpPipeObj->velocity.x -= 2.5f;
                HuPrcVSleep();
            } while (mbdWarpPipeObj->velocity.x >= 30.0f);
            break;
    }
}

// Lower the pipe with its sound.
void MBDWarpPipeLowerSe(s32 arg0) {
    mbdWarpPipeSeF = 1;
    sMBDWarpPipeLower(arg0);
}

// Lower the pipe without sound.
void MBDWarpPipeLowerQuiet(s32 arg0) {
    mbdWarpPipeSeF = 0;
    sMBDWarpPipeLower(arg0);
}

// Raise the pipe out of view.
void sMBDWarpPipeRaiseProc(void) {
    s32 mode = *(s32 *)HuPrcCurrentGet()->user_data;
    f32 speed;
    f32 angle;
    s32 i;

    switch (mode) {
        case 0:
            while (mbdWarpPipeObj->velocity.x <= 70.0f) {
                mbdWarpPipeObj->velocity.x += 2.0f;
                HuPrcVSleep();
            }
            break;
        case 1:
            while (mbdWarpPipeObj->velocity.x <= 120.0f) {
                mbdWarpPipeObj->velocity.x += 2.5f;
                mbdWarpPipeObj->coords.x += 2.5f;
                HuPrcVSleep();
            }
            break;
        case 2:
            speed = 3.0f;
            angle = 0.0f;
            for (i = 0; i < 35; i++) {
                mbdWarpPipeObj->velocity.x += speed;
                speed -= 0.2f;
                mbdWarpPipeObj->coords.x += 2.0f;
                if (i > 10) {
                    sincosdf(angle, &HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[1], &HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[0]);
                    HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[4] = -HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[1];
                    HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[5] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[0];
                    HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[2] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[3] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[7] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[6] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[8] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[9] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[11] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[12] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[13] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[14] = 0.0f;
                    HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[10] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[15] = 1.0f;
                    angle -= 3.0f;
                }
                HuPrcVSleep();
            }
            break;
    }
    omDelPrcObj(NULL);
}

// Start raising the pipe.
Process *MBDWarpPipeRaiseCreate(s32 arg0) {
    Process *process;
    s32 *work;

    process = omAddPrcObj(sMBDWarpPipeRaiseProc, 0xA, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = work;
    *work = arg0;
    return process;
}

// Raise the pipe and wait.
void MBDWarpPipeRaiseExec(s32 mode) {
    f32 speed;
    f32 angle;
    s32 i;

    switch (mode) {
        case 0:
            while (mbdWarpPipeObj->velocity.x <= 70.0f) {
                mbdWarpPipeObj->velocity.x += 4.0f;
                HuPrcVSleep();
            }
            break;
        case 1:
            while (mbdWarpPipeObj->velocity.x <= 120.0f) {
                mbdWarpPipeObj->velocity.x += 2.5f;
                mbdWarpPipeObj->coords.x += 2.5f;
                HuPrcVSleep();
            }
            break;
        case 2:
            speed = 3.0f;
            angle = 0.0f;
            for (i = 0; i < 35; i++) {
                mbdWarpPipeObj->velocity.x += speed;
                speed -= 0.2f;
                mbdWarpPipeObj->coords.x += 2.0f;
                if (i > 10) {
                    sincosdf(angle, &HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[1], &HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[0]);
                    HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[4] = -HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[1];
                    HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[5] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[0];
                    HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[2] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[3] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[7] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[6] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[8] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[9] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[11] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[12] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[13] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[14] = 0.0f;
                    HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[10] = HmfModelData[mbdWarpPipeObj->omObj1->model[0]].mtx[15] = 1.0f;
                    angle -= 3.0f;
                }
                HuPrcVSleep();
            }
            break;
    }
}

// Play the light effect around the pipe.
void MBDWarpPipeLightAnim(s32 arg0) {
    Vec pos;
    f32 base;
    f32 angle;
    s32 i;

    switch (arg0) {
        case 0:
            mbdWarpPipeLightModel = HuParticleEmitterCreate(0xB0004, 0xAA9);
            Hu3DModelCameraSet(mbdWarpPipeLightModel, 1);
            HuParticleEmitterParamSet(mbdWarpPipeLightModel, 1.0f, 30.0f, 1.0f);
            HuParticleEmitterWidthSet(mbdWarpPipeLightModel, 10.0f);
            HuVecCopy3F(&pos, &mbdWarpPipeObj->coords);
            base = MBDVecAngleGet(&mbdWarpPipeObj->rot);
            for (i = 0; i <= 720; i += 15) {
                HuParticleEmitterPosSet(mbdWarpPipeLightModel, mbdWarpPipeObj->coords.x, mbdWarpPipeObj->velocity.x, mbdWarpPipeObj->coords.z);
                HuVecCopyXYZ(&mbdWarpPipeObj->coords, sindf(i) * 12.0f + pos.x, pos.y, cosdf(i) * 2.0f + pos.z);
                angle = i * 3;
                angle += base;
                mbdWarpPipeObj->rot.z = cosdf(angle);
                mbdWarpPipeObj->rot.x = sindf(angle);
                HuPrcVSleep();
            }
            break;
        case 1:
            mbdWarpPipeLightModel = HuParticleEmitterCreate(0xB0004, 0xAA9);
            Hu3DModelCameraSet(mbdWarpPipeLightModel, 1);
            HuParticleEmitterParamSet(mbdWarpPipeLightModel, 1.0f, 30.0f, 1.0f);
            HuParticleEmitterWidthSet(mbdWarpPipeLightModel, 10.0f);
            base = MBDVecAngleGet(&mbdWarpPipeObj->rot);
            for (i = 0; i <= 720; i += 15) {
                HuParticleEmitterPosSet(mbdWarpPipeLightModel, mbdWarpPipeObj->coords.x, mbdWarpPipeObj->velocity.x, mbdWarpPipeObj->coords.z);
                angle = i * 3;
                angle += base;
                mbdWarpPipeObj->rot.z = cosdf(angle);
                mbdWarpPipeObj->rot.x = sindf(angle);
                HuPrcVSleep();
            }
            break;
        case 2:
            base = MBDVecAngleGet(&mbdWarpPipeObj->rot);
            for (i = 0; i <= 720; i += 15) {
                angle = i * 3;
                angle += base;
                mbdWarpPipeObj->rot.z = cosdf(angle);
                mbdWarpPipeObj->rot.x = sindf(angle);
                HuPrcVSleep();
            }
            break;
        case 3:
            mbdWarpPipeLightModel = HuParticleEmitterCreate(0xB000C, 0xAA9);
            Hu3DModelCameraSet(mbdWarpPipeLightModel, 1);
            HuParticleEmitterParamSet(mbdWarpPipeLightModel, 0.3f, 30.0f, 1.0f);
            HuParticleEmitterWidthSet(mbdWarpPipeLightModel, 10.0f);
            base = MBDVecAngleGet(&mbdWarpPipeObj->rot);
            for (i = 0; i <= 720; i += 15) {
                HuParticleEmitterPosSet(mbdWarpPipeLightModel, mbdWarpPipeObj->coords.x, mbdWarpPipeObj->velocity.x, mbdWarpPipeObj->coords.z);
                angle = i * 3;
                angle += base;
                mbdWarpPipeObj->rot.z = cosdf(angle);
                mbdWarpPipeObj->rot.x = sindf(angle);
                HuPrcVSleep();
            }
            break;
        case 4:
            mbdWarpPipeLightModel = HuParticleEmitterCreate(0xB0005, 0xAA9);
            Hu3DModelCameraSet(mbdWarpPipeLightModel, 1);
            HuParticleEmitterParamSet(mbdWarpPipeLightModel, 1.0f, 30.0f, 1.0f);
            HuParticleEmitterWidthSet(mbdWarpPipeLightModel, 10.0f);
            base = MBDVecAngleGet(&mbdWarpPipeObj->rot);
            for (i = 0; i <= 720; i += 15) {
                HuParticleEmitterPosSet(mbdWarpPipeLightModel, mbdWarpPipeObj->coords.x, mbdWarpPipeObj->velocity.x, mbdWarpPipeObj->coords.z);
                angle = i * 3;
                angle += base;
                mbdWarpPipeObj->rot.z = cosdf(angle);
                mbdWarpPipeObj->rot.x = sindf(angle);
                HuPrcVSleep();
            }
            break;
    }
    if (mbdWarpPipeLightModel != -1) {
        HuParticleEmitterKill(mbdWarpPipeLightModel);
        mbdWarpPipeLightModel = -1;
    }
}

// Create the pipe and bring it down.
s32 MBDWarpPipeAppear(Vec *pos) {
    mbdWarpPipeObj = (s32)MBDModelCreate(0x3E, NULL);
    MBDModelTempAllocFree((Object *)mbdWarpPipeObj);
    HuVecCopy3F(&((Object *)mbdWarpPipeObj)->coords, pos);
    ((Object *)mbdWarpPipeObj)->velocity.x = 120.0f;
    do {
        ((Object *)mbdWarpPipeObj)->velocity.x -= 2.5f;
        HuPrcVSleep();
    } while (((Object *)mbdWarpPipeObj)->velocity.x >= 30.0f);
    mbdWarpPipeBobProc = MBDObjBobCreate((omObjData *)mbdWarpPipeObj, 5.0f, 2.0f);
    return mbdWarpPipeObj;
}

// Get the pipe object.
s32 MBDWarpPipeObjGet(void) {
    return (s32)mbdWarpPipeObj;
}
