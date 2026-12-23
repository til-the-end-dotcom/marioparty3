#include "common.h"
#include "ovl_81.h"

typedef struct NameModelWork {
    /* 0x00 */ Object *object;
    /* 0x04 */ f32 scale;
} NameModelWork;

Object *sMBDModelAlloc(void);
void sMBDModelMain(omObjData *);
void sMBDModelShadowMain(omObjData *);
s16 MBDMotionLock(s16);

/* name_81's board objects are 0x4C bytes: the two s16 fields sit 2 bytes later than in Object */
typedef struct NameObjectTail {
    /* 0x00 */ s32 head[0x44 / 4];
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 motionNo;
    /* 0x48 */ s16 unk48;
} NameObjectTail; // sizeof 0x4C

extern f32 mbdModelScaleBase;
extern f32 mbdModelShadowHeight;
extern Object *mbdModelHead;

extern s16 mbdMotionUseTbl[128];

void sMBDModelFadeKillProc(void);

void MBDVecDirGet(Vec *from, Vec *to, Vec *dir);
f32 MBDVecAngleGet(Vec *vec);

extern s16 mbdModelNum;
extern s16 mbdModelDispFlags;

typedef struct NamePrcData {
    /* 0x00 */ Object *obj;
} NamePrcData;

void Hu3DMotionKill(s16);

extern Hu3DMotionInfo *Hu3DMotionData;

typedef struct NameMovePrcData {
    /* 0x00 */ Object *obj;
    /* 0x04 */ f32 angle;
    /* 0x08 */ f32 step;
    /* 0x0C */ s32 time;
} NameMovePrcData;
void sMBDModelMtxSpinProc(void);

extern u8 omAllPauseF;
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
s16 MBDMotionLock(s16 motion) {
    mbdMotionUseTbl[motion]++;
    return motion;
}

// Load a motion file and count one use of it.
s16 MBDMotionFileCreate(s32 dataNum) {
    s16 res = Hu3DMotionCreate(DataRead(dataNum), 8);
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
s16 sMBDMotionLink(s16 motion) {
    if (mbdMotionUseTbl[motion] != 0) {
        mbdMotionUseTbl[motion]++;
        return motion;
    }
    return -1;
}

// Set up the model object system.
void MBDModelInit(void) {
    mbdModelHead = NULL;
    mbdModelNum = 0;
    mbdModelDispFlags = 1;
    sMBDMotionUseInit();
    MBDModelShadowHeightSet(100.0f);
    MBDModelScaleBaseSet(1.0f);
}

// Remove every model object.
void MBDModelKillAll(void) {
    if (mbdModelHead != NULL) {
        do {
            MBDModelKill(mbdModelHead);
        } while (mbdModelHead != NULL);
    }
}

// Allocate a model entry with default values and link it into the list.
Object *sMBDModelAlloc(void) {
    Object *object;

    object = HuMemMemoryAllocTemp(sizeof(NameObjectTail));
    if (object != NULL) {
        mbdModelNum++;
        object->prev = mbdModelHead;
        object->next = NULL;
        if (mbdModelHead != NULL) {
            mbdModelHead->next = object;
        }
        mbdModelHead = object;
        object->flags = 8;
        HuVecCopyXYZ(&object->coords, 0.0f, 0.0f, 0.0f);
        HuVecCopyXYZ(&object->rot, 0.0f, 0.0f, 1.0f);
        HuVecCopyXYZ(&object->scale, 1.0f, 1.0f, 1.0f);
        object->velocity.x = 0.0f;
        object->velocity.y = 0.0f;
        object->velocity.z = 0.0f;
        ((NameObjectTail *)object)->motionNo = -1;
        ((NameObjectTail *)object)->unk48 = -1;
    }
    return object;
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
        object->modelNo = type;

        if (dataPtr != NULL) {
            motionCnt = dataPtr[0];
            dataPtr++;
            ((NameObjectTail *)object)->unk44 = motionCnt;
        } else {
            ((NameObjectTail *)object)->unk44 = -1;
        }

        objData = object->omObj1 = omAddObj(0x4000, 1, motionCnt, -1, sMBDModelMain);

        mdlIdx = ModelRead3(mbdModelFileTbl[object->modelNo].modelFile, 0x6A9);
        omSetStatBit(objData, 0x80);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        Hu3DMotionAttrChange(mdlIdx, 2, 2);
        Hu3DModelCameraSet(mdlIdx, 1);
        Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);
        if (HmfModelData[mdlIdx].motionNo != 0xFF) {
            ((NameObjectTail *)object)->motionNo = MBDMotionLock(HmfModelData[mdlIdx].motionNo);
        }

        work = HuMemMemoryAllocTemp(sizeof(NameModelWork));
        objData->data = work;
        work->object = object;
        work->scale = mbdModelFileTbl[object->modelNo].scale * 0.6f;

        for (i = 0; i < (s16)motionCnt; i++) {
            objData->motion[i] = MBDMotionFileCreate(*dataPtr++);
        }

        if (mbdModelFileTbl[object->modelNo].shadowScale > 0.0f) {
            objData = object->omObj2 = omAddObj(0x4000, 1, 0, -1, sMBDModelShadowMain);
            mdlIdx = ModelRead3(mbdModelFileTbl[object->modelNo].shadowFile, 0x229);
            omSetStatBit(objData, 0x80);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(mdlIdx, 1);
            Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);

            work = HuMemMemoryAllocTemp(sizeof(NameModelWork));
            objData->data = work;
            work->object = object;
            work->scale = mbdModelFileTbl[object->modelNo].shadowScale * 0.6f;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

// Make a model and its shadow from data files, with an optional motion list
// (the first word of the list is the count).
Object *MBDModelFileCreate(s32 dataNum, s32 shadowDataNum, f32 scale, f32 shadowScale, u32 *motionList) {
    Object *object;
    omObjData *objData;
    NameModelWork *work;
    HmfModel *model;
    u32 *dataPtr;
    s16 mdlIdx;
    s16 motionCnt;
    s16 i;
    u8 temp;

    dataPtr = motionList;
    motionCnt = 0;

    object = sMBDModelAlloc();
    if (object != NULL) {
        object->modelNo = 0xFF;

        if (dataPtr != NULL) {
            motionCnt = dataPtr[0];
            dataPtr++;
        }

        objData = object->omObj1 = omAddObj(0x4000, 1, motionCnt, -1, sMBDModelMain);

        mdlIdx = ModelRead3(dataNum, 0x6A9);
        omSetStatBit(objData, 0x80);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        Hu3DMotionAttrChange(mdlIdx, 2, 2);
        Hu3DModelCameraSet(mdlIdx, 1);
        Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);
        if (HmfModelData[mdlIdx].motionNo != 0xFF) {
            object->motionNo = MBDMotionLock(HmfModelData[mdlIdx].motionNo);
        }

        work = HuMemMemoryAllocTemp(sizeof(NameModelWork));
        objData->data = work;
        work->object = object;
        work->scale = scale;

        for (i = 0; i < motionCnt; i++) {
            objData->motion[i] = MBDMotionFileCreate(*dataPtr++);
        }

        if ((shadowDataNum >= 0) && (shadowScale > 0.0f)) {
            objData = object->omObj2 = omAddObj(0x4000, 1, 0, -1, sMBDModelShadowMain);
            mdlIdx = ModelRead3(shadowDataNum, 0x229);
            omSetStatBit(objData, 0x80);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(mdlIdx, 1);
            Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);

            work = HuMemMemoryAllocTemp(sizeof(NameModelWork));
            objData->data = work;
            work->object = object;
            work->scale = shadowScale;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

// Sets a multiplier applied to every model's scale.
void MBDModelScaleBaseSet(f32 scale) {
    mbdModelScaleBase = scale;
}

// Per-frame update of a model object.
void sMBDModelMain(omObjData *omObj) {
    NameModelWork *work = omObj->data;
    Object *obj = work->object;
    Vec2f pos;

    if (omAllPauseF == 0 || (obj->flags & 0x10)) {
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
    omObj->scale.x = obj->scale.x * work->scale * MBDBackMdlScaleGet() * mbdModelScaleBase;
    omObj->scale.y = obj->scale.y * work->scale * MBDBackMdlScaleGet() * mbdModelScaleBase;
    omObj->scale.z = obj->scale.z * work->scale * MBDBackMdlScaleGet() * mbdModelScaleBase;
}

// Sets the model height at which its shadow has shrunk to nothing.
void MBDModelShadowHeightSet(f32 height) {
    mbdModelShadowHeight = height;
}

f32 MBDBackMdlScaleGet(void);

// Keep the shadow under its model, shrinking it as the model rises.
void sMBDModelShadowMain(omObjData *obj) {
    f32 shrink;
    Object *object;
    NameModelWork *work;

    work = (NameModelWork *)obj->data;
    object = work->object;
    shrink = 1.0f;
    obj->rot.y = MBDVecAngleGet(&object->rot);
    if (object->flags & 1) {
        shrink = 0.0f;
    } else {
        if (object->velocity.x != 0.0f) {
            shrink = 1.0f - (object->velocity.x / mbdModelShadowHeight);
            if (shrink <= 0.0f) {
                shrink = 0.0f;
            }
            if (shrink >= 1.0f) {
                shrink = 1.0f;
            }
        }
    }
    obj->scale.x = shrink * object->scale.x * work->scale * MBDBackMdlScaleGet() * mbdModelScaleBase;
    obj->scale.y = MBDBackMdlScaleGet();
    obj->scale.z = shrink * object->scale.z * work->scale * MBDBackMdlScaleGet() * mbdModelScaleBase;
    obj->trans.x = object->coords.x;
    obj->trans.y = object->coords.y;
    obj->trans.z = object->coords.z;
}

// Free the temporary loading data of a model.
void MBDModelTempAllocFree(Object *object) {
    omObjData *shadow;

    Hu3DModelDynamicFree(*object->omObj1->model);
    shadow = object->omObj2;
    if (shadow != NULL) {
        Hu3DModelDynamicFree(*shadow->model);
    }
}

// Swaps the model of an existing object.
void MBDModelChange(Object *object, u8 type) {
    NameModelWork *work;
    s16 mdlIdx;

    object->modelNo = type;
    Hu3DMotionSet(object->omObj1->model[0], -1);
    Hu3DModelKill(object->omObj1->model[0]);
    if (object->motionNo != -1) {
        MBDMotionKill(object->motionNo);
    }
    mdlIdx = ModelRead3(mbdModelFileTbl[object->modelNo].modelFile, 0x6A9);
    object->omObj1->model[0] = mdlIdx;
    Hu3DMotionAttrChange(mdlIdx, 2, 2);
    Hu3DModelCameraSet(mdlIdx, 1);
    work = object->omObj1->data;
    work->scale = mbdModelFileTbl[object->modelNo].scale;
    if (HmfModelData[mdlIdx].motionNo != 0xFF) {
        object->motionNo = MBDMotionLock(HmfModelData[mdlIdx].motionNo);
    } else {
        object->motionNo = -1;
    }
    if (object->omObj2 != NULL) {
        Hu3DModelKill(object->omObj2->model[0]);
        mdlIdx = ModelRead3(mbdModelFileTbl[object->modelNo].shadowFile, 0x229);
        object->omObj2->model[0] = mdlIdx;
        Hu3DModelCameraSet(mdlIdx, 1);
        work = object->omObj2->data;
        work->scale = mbdModelFileTbl[object->modelNo].shadowScale;
    }
}


s16 sMBDMotionLink(s16 motion);

// Make a second model that shares the data of an existing one.
Object *MBDModelLinkCreate(Object *src) {
    Object *object;
    omObjData *objData;
    NameModelWork *work;
    s16 mdlIdx;
    s16 i;

    object = sMBDModelAlloc();
    if (object != NULL) {
        object->modelNo = src->modelNo;

        objData = object->omObj1 = omAddObj(0x4000, 1, src->omObj1->mtncnt, -1, sMBDModelMain);

        mdlIdx = Hu3DModelLink(src->omObj1->model[0]);
        omSetStatBit(objData, 0x80);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        Hu3DMotionAttrChange(mdlIdx, 2, 2);
        Hu3DModelCameraSet(mdlIdx, 1);
        Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);

        if (HmfModelData[mdlIdx].motionNo != 0xFF) {
            ((NameObjectTail *)object)->motionNo = sMBDMotionLink(HmfModelData[mdlIdx].motionNo);
        } else {
            ((NameObjectTail *)object)->motionNo = ((NameObjectTail *)src)->motionNo;
        }

        work = HuMemMemoryAllocTemp(sizeof(NameModelWork));
        objData->data = work;
        work->object = object;
        if (object->modelNo != 0xFF) {
            work->scale = mbdModelFileTbl[object->modelNo].scale * 0.6f;
        } else {
            work->scale = 1.0f;
        }

        for (i = 0; i < src->omObj1->mtncnt; i++) {
            objData->motion[i] = sMBDMotionLink(src->omObj1->motion[i]);
        }
        ((NameObjectTail *)object)->unk44 = ((NameObjectTail *)src)->unk44;

        if ((src->omObj2 != NULL) && (object->modelNo != 0xFF) &&
            (mbdModelFileTbl[object->modelNo].shadowScale > 0.0f)) {
            objData = object->omObj2 = omAddObj(0x4000, 1, 0, -1, sMBDModelShadowMain);

            mdlIdx = Hu3DModelLink(src->omObj2->model[0]);
            omSetStatBit(objData, 0x80);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(mdlIdx, 1);
            Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);

            work = HuMemMemoryAllocTemp(sizeof(NameModelWork));
            objData->data = work;
            work->object = object;
            work->scale = mbdModelFileTbl[object->modelNo].shadowScale * 0.6f;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

// Show the 3D model without changing the object's own display flag.
void MBDModelAttrSetDispOn(Object *object) {
    Hu3DModelAttrChange(object->omObj1->model[0], 4, 0);
    if (object->omObj2 != NULL) {
        Hu3DModelAttrChange(object->omObj2->model[0], 4, 0);
    }
}

// Show a model object.
void MBDModelDispOn(Object *object) {
    MBDModelAttrSetDispOn(object);
    object->flags |= 8;
}

// Hide the 3D model without changing the object's own display flag.
void MBDModelAttrSetDispOff(Object *object) {
    Hu3DModelAttrChange(object->omObj1->model[0], 4, 4);
    if (object->omObj2 != NULL) {
        Hu3DModelAttrChange(object->omObj2->model[0], 4, 4);
    }
}

// Hide a model object.
void MBDModelDispOff(Object *object) {
    MBDModelAttrSetDispOff(object);
    object->flags &= ~8;
}

// Remove a model object and free its models.
void MBDModelKill(Object *object) {
    s32 i;

    if (mbdModelHead != NULL) {
        if (object->prev != NULL) {
            object->prev->next = object->next;
        }
        if (object->next != NULL) {
            object->next->prev = object->prev;
        } else {
            mbdModelHead = object->prev;
        }
        Hu3DMotionSet(object->omObj1->model[0], -1);
        Hu3DModelKill(object->omObj1->model[0]);
        if (object->omObj2 != NULL) {
            Hu3DModelKill(object->omObj2->model[0]);
        }

        for (i = 0; i < object->omObj1->mtncnt; i++) {
            MBDMotionKill(object->omObj1->motion[i]);
        }

        if (object->motionNo != -1) {
            MBDMotionKill(object->motionNo);
        }

        HuMemMemoryFreeTemp(object->omObj1->data);

        object->omObj1->data = NULL;
        omDelObj(object->omObj1);

        if (object->omObj2 != NULL) {
            HuMemMemoryFreeTemp(object->omObj2->data);
            object->omObj2->data = NULL;
            omDelObj(object->omObj2);
        }
        HuMemMemoryFreeTemp(object);
        mbdModelNum -= 1;
    }
}

//return 1 if object is found in linked list, 0 if we step the whole linked list and never find it
//unused
s32 MBDModelCheck(Object *object) {
    Object *cur;

    cur = mbdModelHead;

    while (cur != NULL) {
        if (cur == object) {
            return 1;
        }
        cur = cur->prev;
    }

    return 0;
}

// Switch motion at once. -1 selects the model's own motion.
void MBDMotionSet(Object *obj, s16 motion, u16 attr) {
    u16 t;
    u16 id;

    s32 m;

    if (obj->unk44 == -1) {
        return;
    }
    if (motion == -1) {
        t = obj->motionNo;
        id = t;
        (&obj->motionNo)[1] = motion;
    } else {
        m = motion;
        if (obj->unk44 - 1 < m) {
            return;
        }
        id = obj->omObj1->motion[m];
        (&obj->motionNo)[1] = motion;
    }
    Hu3DMotionSet(obj->omObj1->model[0], id);
    t = 0;
    Hu3DMotionAttrChange(obj->omObj1->model[t], -1, attr);
}

// Switch motion with a blend.
void MBDMotionShiftSet(Object *obj, s16 motion, s16 start, s16 blendTime, u16 attr) {
    u16 t;
    u16 id;

    s32 m;

    if (obj->unk44 == -1) {
        return;
    }
    if (motion == -1) {
        t = obj->motionNo;
        id = t;
        (&obj->motionNo)[1] = motion;
    } else {
        m = motion;
        if (obj->unk44 - 1 < m) {
            return;
        }
        id = obj->omObj1->motion[m];
        (&obj->motionNo)[1] = motion;
    }
    Hu3DMotionShiftSet(obj->omObj1->model[0], id, start, blendTime, attr);
}

// 1 when the current motion has reached its end.
u16 MBDMotionCheck(Object *obj) {
    s16 model = obj->omObj1->model[0];
    u16 done = 0;

    if (HmfModelData[model].motionTime == Hu3DMotionData[HmfModelData[model].motionNo].unk02) {
        done = 1;
    }
    return done;
}

// Returns 1 while the motion time is 0.
u16 MBDModelMotionStartCheck(Object *object) {
    u16 ret;

    ret = 0;
    if (HmfModelData[object->omObj1->model[0]].motionTime == 0.0f) {
        ret = 1;
    }
    return ret;
}

// Per-frame update of a turning model.
void sMBDModelTurnMain(omObjData *obj) {
    Object *model;

    model = obj->data;

    if (--obj->work[1] == 0) {
        model->rot.x = obj->rot.x;
        model->rot.y = obj->rot.y;
        model->rot.z = obj->rot.z;
        obj->data = NULL;
        omDelObj(obj);
        return;
    }

    obj->scale.y += obj->scale.x;
    model->rot.x = sindf(obj->scale.y);
    model->rot.y = 0.0f;
    model->rot.z = cosdf(obj->scale.y);
}

// Turns an object toward a point over a number of frames.
omObjData *MBDModelTurnStart(Object *model, Vec *target, s32 frames) {
    Vec dir;
    f32 from;
    f32 to;
    omObjData *obj;

    MBDVecDirGet(&model->coords, target, &dir);
    obj = omAddObj(0x1000, 0, 0, -1, sMBDModelTurnMain);
    obj->work[1] = frames;
    obj->rot.x = dir.x;
    obj->rot.y = dir.y;
    obj->rot.z = dir.z;
    from = MBDVecAngleGet(&model->rot);
    to = MBDVecAngleGet(&dir);
    if ((to < from)) {
        if ((from - to) >= 180.0f) {
            to += 360.0f;
        }
    } else if ((to - from) >= 180.0f) {
        from += 360.0f;
    }
    obj->scale.y = from;
    obj->scale.x = (to - from) / (f32)frames;
    obj->data = model;
    return obj;
}

// Writes a rotation into the model matrix for a number of frames.
void sMBDModelMtxSpinProc(void) {
    NameMovePrcData *data = HuPrcCurrentGet()->user_data;
    Object *obj = data->obj;
    f32 angle = data->angle;
    f32 step = data->step;
    s32 time = data->time;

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
Process *MBDModelMtxSpinCreate(Object *obj, f32 angle, f32 step, s32 time) {
    Process *process = omAddPrcObj(sMBDModelMtxSpinProc, 0, 0, 0x40);
    NameMovePrcData *data = HuMemMemoryAlloc(process->heap, sizeof(NameMovePrcData));

    process->user_data = data;
    data->obj = obj;
    data->angle = angle;
    data->step = step;
    data->time = time;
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
void MBDModelFadeKillCreate(Object *obj) {
    Process *process = omAddPrcObj(sMBDModelFadeKillProc, 0, 0, 0x40);
    s32 *data = HuMemMemoryAlloc(process->heap, 0x10);

    process->user_data = data;
    *data = (s32)obj;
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
