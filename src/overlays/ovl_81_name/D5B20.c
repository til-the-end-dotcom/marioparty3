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
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 amplitude;
    /* 0x0C */ f32 base;
} NameScaleArgs;

extern Object *mbdHostObj;
extern Process *mbdHostBobProc;
extern s32 mbdHostSeF;
extern s16 mbdHostLightModel;

void sMBDHostLower(s32);
Process *MBDObjBobCreate(omObjData *, f32, f32);
void sMBDHostRaiseProc(void);
f32 MBDVecAngleGet(Vec *vec);
f32 MBDVecAngleGet(Vec *);

// The host is the character who comes down to present an event: the Millennium Star (its model
// has eyebrow and mustache parts) or the guide.

// Creates the Millennium Star (object 0x3B) at a position. It hosts the event that follows.
s32 MBDHostCreate(Vec *pos) {
    Object *obj = MBDModelCreate(0x3B, NULL);

    mbdHostObj = obj;
    HuVecCopy3F(&obj->coords, pos);
    mbdHostObj->flags |= 1;
    HuAuraCreateDefault(mbdHostObj->omObj1->model[0]);
    return (s32)mbdHostObj;
}

// Remove the host.
void MBDHostKill(void) {
    HuAuraKill(mbdHostObj->omObj1->model[0]);
    MBDModelKill(mbdHostObj);
    if (mbdHostLightModel != -1) {
        HuParticleEmitterKill(mbdHostLightModel);
        mbdHostLightModel = -1;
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

// Start bobbing an object (callers pass an Object despite the type).
Process *MBDObjBobCreate(omObjData *obj, f32 speed, f32 amplitude) {
    Process *process = omAddPrcObj(sMBDObjBobProc, 10, 0, 0x40);
    NameScaleArgs *args = HuMemMemoryAlloc(process->heap, sizeof(NameScaleArgs));

    process->user_data = args;
    args->obj = obj;
    args->speed = speed;
    args->amplitude = amplitude;
    args->base = obj->scale.x;
    return process;
}

// Start the host bobbing.
void MBDHostBobStart(void) {
    mbdHostBobProc = MBDObjBobCreate((omObjData *)mbdHostObj, 5.0f, 2.0f);
}

// Stop the host bobbing.
void MBDHostBobStop(void) {
    if (mbdHostBobProc != NULL) {
        omDelPrcObj(mbdHostBobProc);
        mbdHostBobProc = NULL;
    }
}

// Lower the host into view.
void sMBDHostLower(s32 mode) {
    if (mbdHostSeF != 0) {
        HuAudFXPlay(0x1EA);
    }
    switch (mode) {
        case 0:
            mbdHostObj->velocity.x = 70.0f;
            do {
                mbdHostObj->velocity.x -= 2.0f;
                HuPrcVSleep();
            } while (mbdHostObj->velocity.x >= 30.0f);
            break;
        case 1:
            mbdHostObj->velocity.x = 120.0f;
            do {
                mbdHostObj->velocity.x -= 2.5f;
                HuPrcVSleep();
            } while (mbdHostObj->velocity.x >= 30.0f);
            break;
    }
}

// Lower the host with its sound.
void MBDHostLowerSe(s32 mode) {
    mbdHostSeF = 1;
    sMBDHostLower(mode);
}

// Lower the host without sound.
void MBDHostLowerQuiet(s32 mode) {
    mbdHostSeF = 0;
    sMBDHostLower(mode);
}

// Raise the host out of view.
void sMBDHostRaiseProc(void) {
    s32 mode = *(s32 *)HuPrcCurrentGet()->user_data;
    f32 speed;
    f32 angle;
    s32 i;

    switch (mode) {
        case 0:
            while (mbdHostObj->velocity.x <= 70.0f) {
                mbdHostObj->velocity.x += 2.0f;
                HuPrcVSleep();
            }
            break;
        case 1:
            while (mbdHostObj->velocity.x <= 120.0f) {
                mbdHostObj->velocity.x += 2.5f;
                mbdHostObj->coords.x += 2.5f;
                HuPrcVSleep();
            }
            break;
        case 2:
            speed = 3.0f;
            angle = 0.0f;
            for (i = 0; i < 35; i++) {
                mbdHostObj->velocity.x += speed;
                speed -= 0.2f;
                mbdHostObj->coords.x += 2.0f;
                if (i > 10) {
                    sincosdf(angle, &HmfModelData[mbdHostObj->omObj1->model[0]].mtx[1], &HmfModelData[mbdHostObj->omObj1->model[0]].mtx[0]);
                    HmfModelData[mbdHostObj->omObj1->model[0]].mtx[4] = -HmfModelData[mbdHostObj->omObj1->model[0]].mtx[1];
                    HmfModelData[mbdHostObj->omObj1->model[0]].mtx[5] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[0];
                    HmfModelData[mbdHostObj->omObj1->model[0]].mtx[2] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[3] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[7] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[6] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[8] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[9] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[11] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[12] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[13] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[14] = 0.0f;
                    HmfModelData[mbdHostObj->omObj1->model[0]].mtx[10] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[15] = 1.0f;
                    angle -= 3.0f;
                }
                HuPrcVSleep();
            }
            break;
    }
    omDelPrcObj(NULL);
}

// Start raising the host.
Process *MBDHostRaiseCreate(s32 mode) {
    Process *process;
    s32 *work;

    process = omAddPrcObj(sMBDHostRaiseProc, 0xA, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = work;
    *work = mode;
    return process;
}

// Raise the host and wait.
void MBDHostRaiseExec(s32 mode) {
    f32 speed;
    f32 angle;
    s32 i;

    switch (mode) {
        case 0:
            while (mbdHostObj->velocity.x <= 70.0f) {
                mbdHostObj->velocity.x += 4.0f;
                HuPrcVSleep();
            }
            break;
        case 1:
            while (mbdHostObj->velocity.x <= 120.0f) {
                mbdHostObj->velocity.x += 2.5f;
                mbdHostObj->coords.x += 2.5f;
                HuPrcVSleep();
            }
            break;
        case 2:
            speed = 3.0f;
            angle = 0.0f;
            for (i = 0; i < 35; i++) {
                mbdHostObj->velocity.x += speed;
                speed -= 0.2f;
                mbdHostObj->coords.x += 2.0f;
                if (i > 10) {
                    sincosdf(angle, &HmfModelData[mbdHostObj->omObj1->model[0]].mtx[1], &HmfModelData[mbdHostObj->omObj1->model[0]].mtx[0]);
                    HmfModelData[mbdHostObj->omObj1->model[0]].mtx[4] = -HmfModelData[mbdHostObj->omObj1->model[0]].mtx[1];
                    HmfModelData[mbdHostObj->omObj1->model[0]].mtx[5] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[0];
                    HmfModelData[mbdHostObj->omObj1->model[0]].mtx[2] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[3] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[7] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[6] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[8] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[9] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[11] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[12] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[13] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[14] = 0.0f;
                    HmfModelData[mbdHostObj->omObj1->model[0]].mtx[10] = HmfModelData[mbdHostObj->omObj1->model[0]].mtx[15] = 1.0f;
                    angle -= 3.0f;
                }
                HuPrcVSleep();
            }
            break;
    }
}

// Play the light effect around the host.
void MBDHostLightAnim(s32 effect) {
    Vec pos;
    f32 base;
    f32 angle;
    s32 i;

    switch (effect) {
        case 0:
            mbdHostLightModel = HuParticleEmitterCreate(0xB0004, 0xAA9);
            Hu3DModelCameraSet(mbdHostLightModel, 1);
            HuParticleEmitterParamSet(mbdHostLightModel, 1.0f, 30.0f, 1.0f);
            HuParticleEmitterWidthSet(mbdHostLightModel, 10.0f);
            HuVecCopy3F(&pos, &mbdHostObj->coords);
            base = MBDVecAngleGet(&mbdHostObj->rot);
            for (i = 0; i <= 720; i += 15) {
                HuParticleEmitterPosSet(mbdHostLightModel, mbdHostObj->coords.x, mbdHostObj->velocity.x, mbdHostObj->coords.z);
                HuVecCopyXYZ(&mbdHostObj->coords, sindf(i) * 12.0f + pos.x, pos.y, cosdf(i) * 2.0f + pos.z);
                angle = i * 3;
                angle += base;
                mbdHostObj->rot.z = cosdf(angle);
                mbdHostObj->rot.x = sindf(angle);
                HuPrcVSleep();
            }
            break;
        case 1:
            mbdHostLightModel = HuParticleEmitterCreate(0xB0004, 0xAA9);
            Hu3DModelCameraSet(mbdHostLightModel, 1);
            HuParticleEmitterParamSet(mbdHostLightModel, 1.0f, 30.0f, 1.0f);
            HuParticleEmitterWidthSet(mbdHostLightModel, 10.0f);
            base = MBDVecAngleGet(&mbdHostObj->rot);
            for (i = 0; i <= 720; i += 15) {
                HuParticleEmitterPosSet(mbdHostLightModel, mbdHostObj->coords.x, mbdHostObj->velocity.x, mbdHostObj->coords.z);
                angle = i * 3;
                angle += base;
                mbdHostObj->rot.z = cosdf(angle);
                mbdHostObj->rot.x = sindf(angle);
                HuPrcVSleep();
            }
            break;
        case 2:
            base = MBDVecAngleGet(&mbdHostObj->rot);
            for (i = 0; i <= 720; i += 15) {
                angle = i * 3;
                angle += base;
                mbdHostObj->rot.z = cosdf(angle);
                mbdHostObj->rot.x = sindf(angle);
                HuPrcVSleep();
            }
            break;
        case 3:
            mbdHostLightModel = HuParticleEmitterCreate(0xB000C, 0xAA9);
            Hu3DModelCameraSet(mbdHostLightModel, 1);
            HuParticleEmitterParamSet(mbdHostLightModel, 0.3f, 30.0f, 1.0f);
            HuParticleEmitterWidthSet(mbdHostLightModel, 10.0f);
            base = MBDVecAngleGet(&mbdHostObj->rot);
            for (i = 0; i <= 720; i += 15) {
                HuParticleEmitterPosSet(mbdHostLightModel, mbdHostObj->coords.x, mbdHostObj->velocity.x, mbdHostObj->coords.z);
                angle = i * 3;
                angle += base;
                mbdHostObj->rot.z = cosdf(angle);
                mbdHostObj->rot.x = sindf(angle);
                HuPrcVSleep();
            }
            break;
        case 4:
            mbdHostLightModel = HuParticleEmitterCreate(0xB0005, 0xAA9);
            Hu3DModelCameraSet(mbdHostLightModel, 1);
            HuParticleEmitterParamSet(mbdHostLightModel, 1.0f, 30.0f, 1.0f);
            HuParticleEmitterWidthSet(mbdHostLightModel, 10.0f);
            base = MBDVecAngleGet(&mbdHostObj->rot);
            for (i = 0; i <= 720; i += 15) {
                HuParticleEmitterPosSet(mbdHostLightModel, mbdHostObj->coords.x, mbdHostObj->velocity.x, mbdHostObj->coords.z);
                angle = i * 3;
                angle += base;
                mbdHostObj->rot.z = cosdf(angle);
                mbdHostObj->rot.x = sindf(angle);
                HuPrcVSleep();
            }
            break;
    }
    if (mbdHostLightModel != -1) {
        HuParticleEmitterKill(mbdHostLightModel);
        mbdHostLightModel = -1;
    }
}

// Creates the guide, Tumble (object 0x3E), as the host instead, and brings it down.
s32 MBDHostGuideAppear(Vec *pos) {
    mbdHostObj = (s32)MBDModelCreate(0x3E, NULL);
    MBDModelTempAllocFree((Object *)mbdHostObj);
    HuVecCopy3F(&((Object *)mbdHostObj)->coords, pos);
    ((Object *)mbdHostObj)->velocity.x = 120.0f;
    do {
        ((Object *)mbdHostObj)->velocity.x -= 2.5f;
        HuPrcVSleep();
    } while (((Object *)mbdHostObj)->velocity.x >= 30.0f);
    mbdHostBobProc = MBDObjBobCreate((omObjData *)mbdHostObj, 5.0f, 2.0f);
    return mbdHostObj;
}

// Get the host object.
s32 MBDHostObjGet(void) {
    return (s32)mbdHostObj;
}
