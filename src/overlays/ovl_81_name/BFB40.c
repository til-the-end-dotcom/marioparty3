#include "common.h"
#include "ovl_81.h"

typedef struct NameModelWork {
    /* 0x00 */ Object *unk_00;
    /* 0x04 */ f32 unk_04;
} NameModelWork;

Object *sMBDModelAlloc(void);
void sMBDModelMain(omObjData *);
void sMBDModelShadowMain(omObjData *);
s16 MBDMotionLock(s16);

/* name_81's board objects are 0x4C bytes: the two s16 fields sit 2 bytes later than in Object */
typedef struct NameObjectTail {
    /* 0x00 */ s32 head[0x44 / 4];
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ s16 unk48;
} NameObjectTail; // sizeof 0x4C

extern f32 mbdShadowHeightMax;
extern f32 mbdModelShadowScaleBase;
extern Object *mbdModelHead;

extern s16 mbdMotionUseTbl[128];

void sMBDModelFadeKillProc(void);

void MBDVecDirGet(Vec *arg0, Vec *arg1, Vec *arg2);
f32 MBDVecAngleGet(Vec *arg0);

extern s16 mbdModelNum;
extern s16 mbdModelDispFlags;

typedef struct NamePrcData {
    /* 0x00 */ Object *obj;
} NamePrcData;

void Hu3DMotionKill(s16);

extern D_800CCF58_main_Struct *D_800CCF58_main;

typedef struct NameMovePrcData {
    /* 0x00 */ Object *obj;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
} NameMovePrcData;
void sMBDModelMtxSpinProc(void);

extern u8 D_800D6A90_main;
f32 MBDBackMdlScaleGet(void);
void MBDModelAttrSetDispOn(Object *);
void MBDModelAttrSetDispOff(Object *);

// Clear the motion use counts.
void sMBDMotionUseInit(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbdMotionUseTbl); i++) {
        mbdMotionUseTbl[i] = 0;
    }
}

// Count one more user of a motion.
s16 MBDMotionLock(s16 arg0) {
    mbdMotionUseTbl[arg0]++;
    return arg0;
}

// Load a motion file and count one use of it.
s16 MBDMotionFileCreate(s32 arg0) {
    s16 res = Hu3DMotionCreate(DataRead(arg0), 8);
    mbdMotionUseTbl[res]++;
    return res;
}

// Drop one use of a motion, freeing it at zero.
void MBDMotionKill(s16 index) {
    if (mbdMotionUseTbl[index] != 0) {
        if (--mbdMotionUseTbl[index] == 0) {
            Hu3DMotionKill(index);
        }
    }
}

// Count another use of an already loaded motion.
s16 sMBDMotionLink(s16 arg0) {
    if (mbdMotionUseTbl[arg0] != 0) {
        mbdMotionUseTbl[arg0]++;
        return arg0;
    }
    return -1;
}

// Set up the model object system.
void MBDModelInit(void) {
    mbdModelHead = NULL;
    mbdModelNum = 0;
    mbdModelDispFlags = 1;
    sMBDMotionUseInit();
    MBDModelShadowScaleBaseSet(100.0f);
    MBDModelScaleBaseSet(1.0f);
}

// Kills the model in D_801029C0 until the pointer is cleared.
void MBDWaitModelKill(void) {
    if (mbdModelHead != NULL) {
        do {
            MBDModelKill(mbdModelHead);
        } while (mbdModelHead != NULL);
    }
}

// Allocate a model entry with default values and link it into the list.
Object *sMBDModelAlloc(void) {
    Object *temp_v0;

    temp_v0 = HuMemMemoryAllocTemp(sizeof(NameObjectTail));
    if (temp_v0 != NULL) {
        mbdModelNum++;
        temp_v0->prev = mbdModelHead;
        temp_v0->next = NULL;
        if (mbdModelHead != NULL) {
            mbdModelHead->next = temp_v0;
        }
        mbdModelHead = temp_v0;
        temp_v0->flags = 8;
        HuVecCopyXYZ(&temp_v0->coords, 0.0f, 0.0f, 0.0f);
        HuVecCopyXYZ(&temp_v0->rot, 0.0f, 0.0f, 1.0f);
        HuVecCopyXYZ(&temp_v0->scale, 1.0f, 1.0f, 1.0f);
        temp_v0->velocity.x = 0.0f;
        temp_v0->velocity.y = 0.0f;
        temp_v0->velocity.z = 0.0f;
        ((NameObjectTail *)temp_v0)->unk46 = -1;
        ((NameObjectTail *)temp_v0)->unk48 = -1;
    }
    return temp_v0;
}

typedef struct NameObjModel {
    /* 0x00 */ s32 modelFile;
    /* 0x04 */ s32 shadowFile;
    /* 0x08 */ f32 scale;
    /* 0x0C */ f32 shadowScale;
} NameObjModel; // sizeof 0x10

// Among the entries: 0x3B Millennium Star, 0x3D Game Guy, 0x3E Tumble (the guide). The normal
// boards use another table (mbModelFileTbl) with different numbers.
extern const NameObjModel mbdModelFileTbl[];

// Creates an object from the model table.
Object *MBDModelCreate(u8 type, s32 *dataPtr) {
    Object *object;
    omObjData *objData;
    NameModelWork *work;
    s16 mdlIdx;
    u16 motionCnt;
    s16 i;

    motionCnt = 0;

    object = sMBDModelAlloc();
    if (object != NULL) {
        object->unk8 = type;

        if (dataPtr != NULL) {
            motionCnt = dataPtr[0];
            dataPtr++;
            ((NameObjectTail *)object)->unk44 = motionCnt;
        } else {
            ((NameObjectTail *)object)->unk44 = -1;
        }

        objData = object->omObj1 = omAddObj(0x4000, 1, motionCnt, -1, sMBDModelMain);

        mdlIdx = ModelRead3(mbdModelFileTbl[object->unk8].modelFile, 0x6A9);
        omSetStatBit(objData, 0x80);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        Hu3DMotionAttrChange(mdlIdx, 2, 2);
        Hu3DModelCameraSet(mdlIdx, 1);
        Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);
        if (HmfModelData[mdlIdx].unk02 != 0xFF) {
            ((NameObjectTail *)object)->unk46 = MBDMotionLock(HmfModelData[mdlIdx].unk02);
        }

        work = HuMemMemoryAllocTemp(sizeof(NameModelWork));
        objData->data = work;
        work->unk_00 = object;
        work->unk_04 = mbdModelFileTbl[object->unk8].scale * 0.6f;

        for (i = 0; i < (s16)motionCnt; i++) {
            objData->motion[i] = MBDMotionFileCreate(*dataPtr++);
        }

        if (mbdModelFileTbl[object->unk8].shadowScale > 0.0f) {
            objData = object->omObj2 = omAddObj(0x4000, 1, 0, -1, sMBDModelShadowMain);
            mdlIdx = ModelRead3(mbdModelFileTbl[object->unk8].shadowFile, 0x229);
            omSetStatBit(objData, 0x80);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(mdlIdx, 1);
            Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);

            work = HuMemMemoryAllocTemp(sizeof(NameModelWork));
            objData->data = work;
            work->unk_00 = object;
            work->unk_04 = mbdModelFileTbl[object->unk8].shadowScale * 0.6f;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

// Make a model and its shadow from data files, with an optional motion list
// (the first word of the list is the count).
Object *MBDModelFileCreate(s32 arg0, s32 arg1, f32 arg2, f32 arg3, u32 *arg4) {
    Object *object;
    omObjData *objData;
    NameModelWork *work;
    HmfModel *model;
    u32 *dataPtr;
    s16 mdlIdx;
    s16 motionCnt;
    s16 i;
    u8 temp;

    dataPtr = arg4;
    motionCnt = 0;

    object = sMBDModelAlloc();
    if (object != NULL) {
        object->unk8 = 0xFF;

        if (dataPtr != NULL) {
            motionCnt = dataPtr[0];
            dataPtr++;
        }

        objData = object->omObj1 = omAddObj(0x4000, 1, motionCnt, -1, sMBDModelMain);

        mdlIdx = ModelRead3(arg0, 0x6A9);
        omSetStatBit(objData, 0x80);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        Hu3DMotionAttrChange(mdlIdx, 2, 2);
        Hu3DModelCameraSet(mdlIdx, 1);
        Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);
        if (HmfModelData[mdlIdx].unk02 != 0xFF) {
            object->unk46 = MBDMotionLock(HmfModelData[mdlIdx].unk02);
        }

        work = HuMemMemoryAllocTemp(sizeof(NameModelWork));
        objData->data = work;
        work->unk_00 = object;
        work->unk_04 = arg2;

        for (i = 0; i < motionCnt; i++) {
            objData->motion[i] = MBDMotionFileCreate(*dataPtr++);
        }

        if ((arg1 >= 0) && (arg3 > 0.0f)) {
            objData = object->omObj2 = omAddObj(0x4000, 1, 0, -1, sMBDModelShadowMain);
            mdlIdx = ModelRead3(arg1, 0x229);
            omSetStatBit(objData, 0x80);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(mdlIdx, 1);
            Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);

            work = HuMemMemoryAllocTemp(sizeof(NameModelWork));
            objData->data = work;
            work->unk_00 = object;
            work->unk_04 = arg3;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

// Sets a multiplier applied to every model's scale.
void MBDModelScaleBaseSet(f32 arg0) {
    mbdShadowHeightMax = arg0;
}

// Per-frame update of a model object.
void sMBDModelMain(omObjData *omObj) {
    NameModelWork *work = omObj->data;
    Object *obj = work->unk_00;
    Vec2f pos;

    if (D_800D6A90_main == 0 || (obj->flags & 0x10)) {
        if (obj->velocity.z != 0.0f) {
            obj->velocity.y += obj->velocity.z;
            obj->velocity.x += obj->velocity.y;
            if (obj->velocity.x < 0.0f) {
                obj->velocity.x = 0.0f;
                obj->velocity.y = 0.0f;
                obj->velocity.z = 0.0f;
            }
        }
    }
    if (!(mbdModelDispFlags & 1) || !(obj->flags & 8)) {
        MBDModelAttrSetDispOff(obj);
        return;
    }
    if (obj->flags & 2) {
        MBDCamera3Dto2D(&obj->coords, &pos);
        if (pos.x > 370.0f || pos.x < -50.0f || pos.y > 290.0f || pos.y < -20.0f) {
            MBDModelAttrSetDispOff(obj);
            return;
        }
    }
    MBDModelAttrSetDispOn(obj);
    if (!(obj->flags & 4)) {
        omObj->rot.y = MBDVecAngleGet(&obj->rot);
    }
    omObj->trans.x = obj->coords.x;
    omObj->trans.y = obj->coords.y + obj->velocity.x;
    omObj->trans.z = obj->coords.z;
    omObj->scale.x = obj->scale.x * work->unk_04 * MBDBackMdlScaleGet() * mbdShadowHeightMax;
    omObj->scale.y = obj->scale.y * work->unk_04 * MBDBackMdlScaleGet() * mbdShadowHeightMax;
    omObj->scale.z = obj->scale.z * work->unk_04 * MBDBackMdlScaleGet() * mbdShadowHeightMax;
}

// Sets a second model scale multiplier.
void MBDModelShadowScaleBaseSet(f32 arg0) {
    mbdModelShadowScaleBase = arg0;
}

f32 MBDBackMdlScaleGet(void);

// Keep the shadow under its model, shrinking it as the model rises.
void sMBDModelShadowMain(omObjData *arg0) {
    f32 var_f20;
    Object *temp_s0;
    NameModelWork *temp_s2;

    temp_s2 = (NameModelWork *)arg0->data;
    temp_s0 = temp_s2->unk_00;
    var_f20 = 1.0f;
    arg0->rot.y = MBDVecAngleGet(&temp_s0->rot);
    if (temp_s0->flags & 1) {
        var_f20 = 0.0f;
    } else {
        if (temp_s0->velocity.x != 0.0f) {
            var_f20 = 1.0f - (temp_s0->velocity.x / mbdModelShadowScaleBase);
            if (var_f20 <= 0.0f) {
                var_f20 = 0.0f;
            }
            if (var_f20 >= 1.0f) {
                var_f20 = 1.0f;
            }
        }
    }
    arg0->scale.x = var_f20 * temp_s0->scale.x * temp_s2->unk_04 * MBDBackMdlScaleGet() * mbdShadowHeightMax;
    arg0->scale.y = MBDBackMdlScaleGet();
    arg0->scale.z = var_f20 * temp_s0->scale.z * temp_s2->unk_04 * MBDBackMdlScaleGet() * mbdShadowHeightMax;
    arg0->trans.x = temp_s0->coords.x;
    arg0->trans.y = temp_s0->coords.y;
    arg0->trans.z = temp_s0->coords.z;
}

// Free the temporary loading data of a model.
void MBDModelTempAllocFree(Object *arg0) {
    omObjData *temp_v0;

    Hu3DModelDynamicFree(*arg0->omObj1->model);
    temp_v0 = arg0->omObj2;
    if (temp_v0 != NULL) {
        Hu3DModelDynamicFree(*temp_v0->model);
    }
}

// Swaps the model of an existing object.
void MBDModelChange(Object *object, u8 type) {
    NameModelWork *work;
    s16 mdlIdx;

    object->unk8 = type;
    Hu3DMotionSet(object->omObj1->model[0], -1);
    Hu3DModelKill(object->omObj1->model[0]);
    if (object->unk46 != -1) {
        MBDMotionKill(object->unk46);
    }
    mdlIdx = ModelRead3(mbdModelFileTbl[object->unk8].modelFile, 0x6A9);
    object->omObj1->model[0] = mdlIdx;
    Hu3DMotionAttrChange(mdlIdx, 2, 2);
    Hu3DModelCameraSet(mdlIdx, 1);
    work = object->omObj1->data;
    work->unk_04 = mbdModelFileTbl[object->unk8].scale;
    if (HmfModelData[mdlIdx].unk02 != 0xFF) {
        object->unk46 = MBDMotionLock(HmfModelData[mdlIdx].unk02);
    } else {
        object->unk46 = -1;
    }
    if (object->omObj2 != NULL) {
        Hu3DModelKill(object->omObj2->model[0]);
        mdlIdx = ModelRead3(mbdModelFileTbl[object->unk8].shadowFile, 0x229);
        object->omObj2->model[0] = mdlIdx;
        Hu3DModelCameraSet(mdlIdx, 1);
        work = object->omObj2->data;
        work->unk_04 = mbdModelFileTbl[object->unk8].shadowScale;
    }
}


s16 sMBDMotionLink(s16 arg0);

// Make a second model that shares the data of an existing one.
Object *MBDModelLinkCreate(Object *src) {
    Object *object;
    omObjData *objData;
    NameModelWork *work;
    s16 mdlIdx;
    s16 i;

    object = sMBDModelAlloc();
    if (object != NULL) {
        object->unk8 = src->unk8;

        objData = object->omObj1 = omAddObj(0x4000, 1, src->omObj1->mtncnt, -1, sMBDModelMain);

        mdlIdx = Hu3DModelLink(src->omObj1->model[0]);
        omSetStatBit(objData, 0x80);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        Hu3DMotionAttrChange(mdlIdx, 2, 2);
        Hu3DModelCameraSet(mdlIdx, 1);
        Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);

        if (HmfModelData[mdlIdx].unk02 != 0xFF) {
            ((NameObjectTail *)object)->unk46 = sMBDMotionLink(HmfModelData[mdlIdx].unk02);
        } else {
            ((NameObjectTail *)object)->unk46 = ((NameObjectTail *)src)->unk46;
        }

        work = HuMemMemoryAllocTemp(sizeof(NameModelWork));
        objData->data = work;
        work->unk_00 = object;
        if (object->unk8 != 0xFF) {
            work->unk_04 = mbdModelFileTbl[object->unk8].scale * 0.6f;
        } else {
            work->unk_04 = 1.0f;
        }

        for (i = 0; i < src->omObj1->mtncnt; i++) {
            objData->motion[i] = sMBDMotionLink(src->omObj1->motion[i]);
        }
        ((NameObjectTail *)object)->unk44 = ((NameObjectTail *)src)->unk44;

        if ((src->omObj2 != NULL) && (object->unk8 != 0xFF) &&
            (mbdModelFileTbl[object->unk8].shadowScale > 0.0f)) {
            objData = object->omObj2 = omAddObj(0x4000, 1, 0, -1, sMBDModelShadowMain);

            mdlIdx = Hu3DModelLink(src->omObj2->model[0]);
            omSetStatBit(objData, 0x80);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(mdlIdx, 1);
            Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);

            work = HuMemMemoryAllocTemp(sizeof(NameModelWork));
            objData->data = work;
            work->unk_00 = object;
            work->unk_04 = mbdModelFileTbl[object->unk8].shadowScale * 0.6f;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

// Show the 3D model without changing the object's own display flag.
void MBDModelAttrSetDispOn(Object *arg0) {
    Hu3DModelAttrChange(arg0->omObj1->model[0], 4, 0);
    if (arg0->omObj2 != NULL) {
        Hu3DModelAttrChange(arg0->omObj2->model[0], 4, 0);
    }
}

// Show a model object.
void MBDModelDispOn(Object *arg0) {
    MBDModelAttrSetDispOn(arg0);
    arg0->flags |= 8;
}

// Hide the 3D model without changing the object's own display flag.
void MBDModelAttrSetDispOff(Object *arg0) {
    Hu3DModelAttrChange(arg0->omObj1->model[0], 4, 4);
    if (arg0->omObj2 != NULL) {
        Hu3DModelAttrChange(arg0->omObj2->model[0], 4, 4);
    }
}

// Hide a model object.
void MBDModelDispOff(Object *arg0) {
    MBDModelAttrSetDispOff(arg0);
    arg0->flags &= ~8;
}

// Remove a model object and free its models.
void MBDModelKill(Object *arg0) {
    s32 i;

    if (mbdModelHead != NULL) {
        if (arg0->prev != NULL) {
            arg0->prev->next = arg0->next;
        }
        if (arg0->next != NULL) {
            arg0->next->prev = arg0->prev;
        } else {
            mbdModelHead = arg0->prev;
        }
        Hu3DMotionSet(arg0->omObj1->model[0], -1);
        Hu3DModelKill(arg0->omObj1->model[0]);
        if (arg0->omObj2 != NULL) {
            Hu3DModelKill(arg0->omObj2->model[0]);
        }

        for (i = 0; i < arg0->omObj1->mtncnt; i++) {
            MBDMotionKill(arg0->omObj1->motion[i]);
        }

        if (arg0->unk46 != -1) {
            MBDMotionKill(arg0->unk46);
        }

        HuMemMemoryFreeTemp(arg0->omObj1->data);

        arg0->omObj1->data = NULL;
        omDelObj(arg0->omObj1);

        if (arg0->omObj2 != NULL) {
            HuMemMemoryFreeTemp(arg0->omObj2->data);
            arg0->omObj2->data = NULL;
            omDelObj(arg0->omObj2);
        }
        HuMemMemoryFreeTemp(arg0);
        mbdModelNum -= 1;
    }
}

//return 1 if object is found in linked list, 0 if we step the whole linked list and never find it
//unused
s32 MBDModelCheck(Object *arg0) {
    Object *var_v0;

    var_v0 = mbdModelHead;

    while (var_v0 != NULL) {
        if (var_v0 == arg0) {
            return 1;
        }
        var_v0 = var_v0->prev;
    }

    return 0;
}

// Switch motion at once. -1 selects the model's own motion.
void MBDMotionSet(Object *obj, s16 motion, u16 arg2) {
    u16 t;
    u16 id;

    s32 m;

    if (obj->unk44 == -1) {
        return;
    }
    if (motion == -1) {
        t = obj->unk46;
        id = t;
        (&obj->unk46)[1] = motion;
    } else {
        m = motion;
        if (obj->unk44 - 1 < m) {
            return;
        }
        id = obj->omObj1->motion[m];
        (&obj->unk46)[1] = motion;
    }
    Hu3DMotionSet(obj->omObj1->model[0], id);
    t = 0;
    Hu3DMotionAttrChange(obj->omObj1->model[t], -1, arg2);
}

// Switch motion with a blend.
void MBDMotionShiftSet(Object *obj, s16 motion, s16 arg2, s16 arg3, u16 arg4) {
    u16 t;
    u16 id;

    s32 m;

    if (obj->unk44 == -1) {
        return;
    }
    if (motion == -1) {
        t = obj->unk46;
        id = t;
        (&obj->unk46)[1] = motion;
    } else {
        m = motion;
        if (obj->unk44 - 1 < m) {
            return;
        }
        id = obj->omObj1->motion[m];
        (&obj->unk46)[1] = motion;
    }
    Hu3DMotionShiftSet(obj->omObj1->model[0], id, arg2, arg3, arg4);
}

// 1 when the current motion has reached its end.
u16 MBDMotionCheck(Object *obj) {
    s16 model = obj->omObj1->model[0];
    u16 done = 0;

    if (HmfModelData[model].unk40 == D_800CCF58_main[HmfModelData[model].unk02].unk02) {
        done = 1;
    }
    return done;
}

// Returns 1 while the motion time is 0.
u16 MBDModelMotionStartCheck(Object *arg0) {
    u16 ret;

    ret = 0;
    if (HmfModelData[arg0->omObj1->model[0]].unk40 == 0.0f) {
        ret = 1;
    }
    return ret;
}

// Per-frame update of a turning model.
void sMBDModelTurnMain(omObjData *arg0) {
    Object *temp_s1;

    temp_s1 = arg0->data;

    if (--arg0->work[1] == 0) {
        temp_s1->rot.x = arg0->rot.x;
        temp_s1->rot.y = arg0->rot.y;
        temp_s1->rot.z = arg0->rot.z;
        arg0->data = NULL;
        omDelObj(arg0);
        return;
    }

    arg0->scale.y += arg0->scale.x;
    temp_s1->rot.x = sindf(arg0->scale.y);
    temp_s1->rot.y = 0.0f;
    temp_s1->rot.z = cosdf(arg0->scale.y);
}

// Turns an object toward a point over a number of frames.
omObjData *MBDModelTurnStart(Object *arg0, Vec *arg1, s32 arg2) {
    Vec sp18;
    f32 var_f20;
    f32 var_f4;
    omObjData *temp_v0;

    MBDVecDirGet(&arg0->coords, arg1, &sp18);
    temp_v0 = omAddObj(0x1000, 0, 0, -1, sMBDModelTurnMain);
    temp_v0->work[1] = arg2;
    temp_v0->rot.x = sp18.x;
    temp_v0->rot.y = sp18.y;
    temp_v0->rot.z = sp18.z;
    var_f20 = MBDVecAngleGet(&arg0->rot);
    var_f4 = MBDVecAngleGet(&sp18);
    if ((var_f4 < var_f20)) {
        if ((var_f20 - var_f4) >= 180.0f) {
            var_f4 += 360.0f;
        }
    } else if ((var_f4 - var_f20) >= 180.0f) {
        var_f20 += 360.0f;
    }
    temp_v0->scale.y = var_f20;
    temp_v0->scale.x = (var_f4 - var_f20) / (f32)arg2;
    temp_v0->data = arg0;
    return temp_v0;
}

// Writes a rotation into the model matrix for a number of frames.
void sMBDModelMtxSpinProc(void) {
    NameMovePrcData *data = HuPrcCurrentGet()->user_data;
    Object *obj = data->obj;
    f32 angle = data->unk_04;
    f32 step = data->unk_08;
    s32 time = data->unk_0C;

    while (time != 0) {
        sincosdf(angle, &HmfModelData[obj->omObj1->model[0]].mtx[8], &HmfModelData[obj->omObj1->model[0]].mtx[10]);
        HmfModelData[obj->omObj1->model[0]].mtx[2] = -HmfModelData[obj->omObj1->model[0]].mtx[8];
        HmfModelData[obj->omObj1->model[0]].mtx[0] = HmfModelData[obj->omObj1->model[0]].mtx[10];
        HmfModelData[obj->omObj1->model[0]].mtx[1] = HmfModelData[obj->omObj1->model[0]].mtx[3] = HmfModelData[obj->omObj1->model[0]].mtx[4] = HmfModelData[obj->omObj1->model[0]].mtx[6] = HmfModelData[obj->omObj1->model[0]].mtx[7] = HmfModelData[obj->omObj1->model[0]].mtx[9] = HmfModelData[obj->omObj1->model[0]].mtx[11] = HmfModelData[obj->omObj1->model[0]].mtx[12] = HmfModelData[obj->omObj1->model[0]].mtx[13] = HmfModelData[obj->omObj1->model[0]].mtx[14] = 0.0f;
        HmfModelData[obj->omObj1->model[0]].mtx[5] = HmfModelData[obj->omObj1->model[0]].mtx[15] = 1.0f;
        angle += step;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        if (time > 0) {
            time--;
        }
        HuPrcVSleep();
    }
    omDelPrcObj(0);
}

// Start the process that spins a model through its matrix.
Process *MBDModelMtxSpinCreate(Object *obj, f32 arg1, f32 arg2, s32 arg3) {
    Process *process = omAddPrcObj(sMBDModelMtxSpinProc, 0, 0, 0x40);
    NameMovePrcData *data = HuMemMemoryAlloc(process->heap, sizeof(NameMovePrcData));

    process->user_data = data;
    data->obj = obj;
    data->unk_04 = arg1;
    data->unk_08 = arg2;
    data->unk_0C = arg3;
    return process;
}

// Fade a model out, then remove it.
void sMBDModelFadeKillProc(void) {
    Object *obj = ((NamePrcData *)HuPrcCurrentGet()->user_data)->obj;

    Hu3DMotionAttrChange(obj->omObj1->model[0], 3, 0);
    MBDModelMotionWait(obj);
    MBDModelKill(obj);
    omDelPrcObj(NULL);
}

// Start the fade-out-and-remove process.
void MBDModelFadeKillCreate(Object *arg) {
    Process *temp = omAddPrcObj(sMBDModelFadeKillProc, 0, 0, 0x40);
    s32 *data = HuMemMemoryAlloc(temp->heap, 0x10);

    temp->user_data = data;
    *data = (s32)arg;
}

const NameObjModel mbdModelFileTbl[] = {
    { 0x0200A2, 9, 1.0f, 0.9f },
    { 0x0300A2, 9, 1.0f, 0.9f },
    { 0x0700A2, 9, 1.0f, 1.2f },
    { 0x0400A2, 9, 1.0f, 1.1f },
    { 0x0500A2, 9, 1.0f, 1.1f },
    { 0x0600A2, 9, 0.9f, 1.0f },
    { 0x0800A2, 9, 1.0f, 0.9f },
    { 0x090003, 9, 1.0f, 1.2f },
    { 0x0A002E, 9, 0.7f, 1.4f },
    { 0x0A0000, 9, 0.9f, 0.9f },
    { 0x0A00C5, 9, 0.6f, 1.2f },
    { 0x0A00CE, 0x13025F, 0.4f, 0.0f },
    { 0x0A00A5, 9, 1.2f, 1.0f },
    { 0x0A00E7, 0x13025F, 0.9f, 1.8f },
    { 0x13014C, 9, 1.6666666f, 0.0f },
    { 0x0200A0, 9, 1.0f, 0.9f },
    { 0x0300A0, 9, 1.0f, 0.9f },
    { 0x0700A0, 9, 1.0f, 1.2f },
    { 0x0400A0, 9, 1.0f, 1.1f },
    { 0x0500A0, 9, 1.0f, 1.1f },
    { 0x0600A0, 9, 1.0f, 1.5f },
    { 0x0800A0, 9, 1.0f, 0.9f },
    { 0x090000, 9, 1.0f, 1.2f },
    { 0x130145, 9, 1.0f, 0.0f },
    { 0x130146, 9, 1.0f, 0.0f },
    { 0x130147, 9, 1.0f, 0.0f },
    { 0x1301CA, 9, 0.65f, 0.0f },
    { 0x0A0022, 9, 1.2f, 0.7f },
    { 0x0B0028, 9, 1.0f, 0.0f },
    { 0x1301CC, 9, 1.0f, 1.0f },
    { 0x0A0000, 9, 1.0f, 0.0f },
    { 0x0B000D, 9, 3.0f, 0.0f },
    { 0x0A00FF, 9, 1.2f, 0.7f },
    { 0x0B0026, 9, 1.0f, 0.0f },
    { 0x0B0027, 9, 1.0f, 0.0f },
    { 0x0A005B, 9, 1.0f, 1.0f },
    { 0x0A0136, 9, 1.0f, 0.8f },
    { 0x0A008E, 9, 1.0f, 1.0f },
    { 0x0A00C1, 9, 1.2f, 1.0f },
    { 0x0A00C3, 9, 1.2f, 1.0f },
    { 0x0A00C2, 9, 1.2f, 1.0f },
    { 0x0A0101, 9, 0.8f, 1.0f },
    { 0x0A00D9, 9, 0.6f, 1.0f },
    { 0x0A013F, 9, 2.0f, 1.0f },
    { 0x0A010D, 9, 0.6f, 1.0f },
    { 0x130149, 9, 1.6666666f, 0.0f },
    { 0x13014A, 9, 1.6666666f, 0.0f },
    { 0x130150, 9, 1.6666666f, 0.0f },
    { 0x130151, 9, 1.6666666f, 0.0f },
    { 0x130152, 9, 1.6666666f, 0.0f },
    { 0x130141, 9, 1.6666666f, 0.0f },
    { 0x130142, 9, 1.6666666f, 0.0f },
    { 0x0A011B, 9, 1.6666666f, 3.3333333f },
    { 0x0B0006, 9, 1.6666666f, 0.0f },
    { 0x0B0007, 9, 1.6666666f, 0.0f },
    { 0x0B0008, 9, 1.6666666f, 0.0f },
    { 0x0B0009, 9, 1.6666666f, 0.0f },
    { 0x0B000A, 9, 1.6666666f, 0.0f },
    { 0x0B000B, 9, 1.6666666f, 0.0f },
    { 0x0A0122, 9, 1.6666666f, 2.0f },
    { 0x130143, 9, 0.5f, 0.0f },
    { 0x0A0063, 9, 1.5f, 0.0f },
    { 0x0A0075, 9, 1.5f, 1.5f },
    { 0x130144, 9, 1.0f, 0.0f },
    { 0x13014C, 9, 1.6666666f, 0.0f },
    { 0x13014D, 9, 1.6666666f, 0.0f },
    { 0x13014E, 9, 1.6666666f, 0.0f },
    { 0x13014F, 9, 1.6666666f, 0.0f },
    { 0x0B001D, 9, 1.6666666f, 0.0f },
    { 0x0B001E, 9, 1.6666666f, 0.0f },
    { 0x0B001F, 9, 1.6666666f, 0.0f },
    { 0x0B0020, 9, 1.6666666f, 0.0f },
    { 0x0B0021, 9, 1.6666666f, 0.0f },
    { 0x0B0022, 9, 1.6666666f, 0.0f },
    { 0x0B0017, 9, 1.6666666f, 0.0f },
    { 0x0B0018, 9, 1.6666666f, 0.0f },
    { 0x0B0019, 9, 1.6666666f, 0.0f },
    { 0x0B001A, 9, 1.6666666f, 0.0f },
    { 0x0B001B, 9, 1.6666666f, 0.0f },
    { 0x0B0010, 9, 1.6666666f, 0.0f },
    { 0x0B0011, 9, 1.6666666f, 0.0f },
    { 0x0B0012, 9, 1.6666666f, 0.0f },
    { 0x0B0013, 9, 1.6666666f, 0.0f },
    { 0x0B001C, 9, 1.6666666f, 0.0f },
    { 0x0B000E, 9, 1.6666666f, 0.0f },
    { 0x0B000F, 9, 1.6666666f, 0.0f },
    { 0x0B0016, 9, 1.6666666f, 0.0f },
    { 0x0B0015, 9, 1.0f, 0.5f },
    { 0x0B0014, 9, 1.6666666f, 0.0f },
    { 0x0B0029, 9, 1.6666666f, 0.0f },
    { 0x330008, 9, 3.3333333f, 0.0f },
    { 0x0B002A, 9, 1.6666666f, 0.0f },
};
