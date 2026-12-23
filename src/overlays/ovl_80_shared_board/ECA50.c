// Board models: creation, per-frame placement, drop shadows and motion (animation) data.
// Motion data is shared between models and freed when its use count drops to zero.

#include "common.h"
#include "malloc.h"
#include "F9DE0.h"
#include "105D50.h"
#include "FA250.h"
#include "ECA50.h"
#include "EC3B0.h"
#include "1006F0.h"

typedef struct MBModelShadowWork {
    Object *object;
    f32 scale;
} MBModelShadowWork;

typedef struct MBModelTblEntry {
    s32 dataNum;
    s32 shadowDataNum;
    f32 scale;
    f32 shadowScale;
} MBModelTblEntry; //sizeof 0x10

// Among the entries: 0x3A Millennium Star, 0x3B Tumble (the guide), 0x3E Game Guy, 0x43 Lucky
// Charm. The duel boards use another table (mbdModelFileTbl) with different numbers.
extern MBModelTblEntry mbModelFileTbl[];
extern Object* mbModelHead;
extern u16 mbModelNum;
extern u8 omAllPauseF;
extern s16 mbMotionUseTbl[128];

static void sMBModelMain(omObjData *playerObj);
static void sMBModelShadowMain(omObjData* arg0);

// Mark every entry of mbMotionUseTbl as free. Called by MBModelInit.
static void sMBMotionUseInit(void) {
    s32 i;
    
    for (i = 0; i < ARRAY_COUNT(mbMotionUseTbl); i++) {
        mbMotionUseTbl[i] = 0;
    }
}

// Count one use of a motion.
static s16 MBMotionLock(s16 motion) {
    mbMotionUseTbl[motion]++;
    return motion;
}

// Load a motion file and count one use of it.
s16 MBMotionFileCreate(s32 dataNum) {
    s16 motion = Hu3DMotionCreate(DataRead(dataNum), 8);
    mbMotionUseTbl[motion]++;
    return motion;
}

// Drop one use of a motion, freeing it at zero.
void MBMotionKill(s16 motion) {
    if (motion != -1) {
        if (mbMotionUseTbl[motion] != 0) {
            mbMotionUseTbl[motion]--;
            if (mbMotionUseTbl[motion] == 0) {
                Hu3DMotionKill(motion);
            }
        }
    }
}

// Count another use of an already loaded motion.
static s16 sMBMotionLink(s16 motion) {
    if (mbMotionUseTbl[motion] != 0){
        mbMotionUseTbl[motion]++;
        return motion;
    }
    return -1;
}

// Empty the board model list and reset the motion table. Called when a board or board scene sets
// up.
void MBModelInit(void) {
    mbModelHead = NULL;
    mbModelNum = 0;
    mbMapFullStat = 1;
    sMBMotionUseInit();
    MBModelShadowHeightSet(100.0f);
}

// Delete every board model still in the list. Called when a board or board scene closes.
void MBModelClose(void) {
    while (mbModelHead != NULL) {
        MBModelKill(mbModelHead);
    }
}

// Allocate a model entry with default values and link it into the list.
static Object *sMBModelAlloc(void) {
    Object *object;

    object = HuMemMemoryAllocTemp(sizeof(Object));
    if (object != NULL) {
        mbModelNum++;
        object->prev = mbModelHead;
        object->next = NULL;
        if (mbModelHead != NULL) {
            mbModelHead->next = object;
        }
        mbModelHead = object;
        object->flags = 8;
        HuVecCopyXYZ(&object->coords, 0.0f, 0.0f, 0.0f);
        HuVecCopyXYZ(&object->rot, 0.0f, 0.0f, 1.0f);
        HuVecCopyXYZ(&object->scale, 1.0f, 1.0f, 1.0f);
        object->velocity.x = 0.0f;
        object->velocity.y = 0.0f;
        object->velocity.z = 0.0f;
        object->unk44 = -1;
        object->motionNo = -1;
    }
    return object;
}

// Make a model from the model table.
Object* MBModelCreate(u8 modelNo, u32* motionList) {
    Object* object;

    object = MBModelFileCreate(
        mbModelFileTbl[modelNo].dataNum,
        mbModelFileTbl[modelNo].shadowDataNum,
        mbModelFileTbl[modelNo].scale,
        mbModelFileTbl[modelNo].shadowScale, motionList);
    object->modelNo = modelNo;
    return object;
}

// Make a model and its shadow from data files, with an optional motion list
// (the first word of the list is the count).
Object *MBModelFileCreate(s32 dataNum, s32 shadowDataNum, f32 scale, f32 shadowScale, u32 *motionList) {
    Object *object;
    omObjData *objData;
    MBModelShadowWork *work;
    HmfModel *model;
    u32 *dataPtr;
    s16 mdlIdx;
    s16 motionCnt;
    s16 i;

    dataPtr = motionList;
    motionCnt = 0;

    object = sMBModelAlloc();
    if (object != NULL) {
        object->modelNo = 0xFF;

        if (dataPtr != NULL) {
            motionCnt = dataPtr[0];
            dataPtr++;
        }

        objData = object->omObj1 = omAddObj(0x4000, 1, motionCnt, -1, sMBModelMain);

        mdlIdx = ModelRead3(dataNum, 0x6A9);
        omSetStatBit(objData, 0x80);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        Hu3DMotionAttrChange(mdlIdx, 2, 2);
        Hu3DModelCameraSet(mdlIdx, 1);
        Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);
        if (HmfModelData[mdlIdx].motionNo != 0xFF) {
            object->unk44 = MBMotionLock(HmfModelData[mdlIdx].motionNo);
        }

        work = HuMemMemoryAllocTemp(sizeof(MBModelShadowWork));
        objData->data = work;
        work->object = object;
        work->scale = scale;

        for (i = 0; i < motionCnt; i++) {
            objData->motion[i] = MBMotionFileCreate(*dataPtr++);
        }

        if ((shadowDataNum >= 0) && (shadowScale > 0.0f)) {
            objData = object->omObj2 = omAddObj(0x4000, 1, 0, -1, sMBModelShadowMain);
            mdlIdx = ModelRead3(shadowDataNum, 0x229);
            omSetStatBit(objData, 0x80);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(mdlIdx, 1);
            Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);

            work = HuMemMemoryAllocTemp(sizeof(MBModelShadowWork));
            objData->data = work;
            work->object = object;
            work->scale = shadowScale;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

// Per-frame update: apply the jump height (velocity.x/y/z are height, speed and
// gravity), copy position and scale to the object and hide it when off screen.
static void sMBModelMain(omObjData *playerObj) {
    f32 screenPos[2];
    Object *object;
    MBModelShadowWork *work;

    work = playerObj->data;
    object = work->object;

    if ((omAllPauseF == 0) || (object->flags & 0x10)) {
        if (object->velocity.z != 0.0f) {
            object->velocity.y += object->velocity.z;
            object->velocity.x = object->velocity.x + object->velocity.y;
            if (object->velocity.x < 0.0f) {
                object->velocity.x = 0.0f;
                object->velocity.y = 0.0f;
                object->velocity.z = 0.0f;
            }
        }
    }

    if (!(object->flags & 4)) {
        playerObj->rot.y = MBVecAngleGet(&object->rot);
    }

    playerObj->trans.x = object->coords.x;
    playerObj->trans.y = object->coords.y + object->velocity.x;
    playerObj->trans.z = object->coords.z;
    playerObj->scale.x = object->scale.x * work->scale * MBBackMdlScaleGet();
    playerObj->scale.y = object->scale.y * work->scale * MBBackMdlScaleGet();
    playerObj->scale.z = object->scale.z * work->scale * MBBackMdlScaleGet();

    if (!(mbMapFullStat & 1)) {
        MBModelAttrSetDispOff(object);
        return;
    }

    if (!(object->flags & 8)) {
        MBModelAttrSetDispOff(object);
        return;
    }

    if (object->flags & 2) {
        MBCamera3Dto2D(&object->coords, screenPos);
        if ((screenPos[0] > 370.0f) ||
            (screenPos[0] < -50.0f) ||
            (screenPos[1] > 290.0f) ||
            (screenPos[1] < -20.0f)) {
            MBModelAttrSetDispOff(object);
            return;
        }
    }
    MBModelAttrSetDispOn(object);
}

extern f32 mbShadowHeightMax;

// Set the height at which the shadow disappears.
void MBModelShadowHeightSet(f32 height) {
    mbShadowHeightMax = height;
}

// Keep the shadow under its model, shrinking it as the model rises.
static void sMBModelShadowMain(omObjData* obj) {
    f32 shrink;
    Object* object;
    MBModelShadowWork* work;

    work = (MBModelShadowWork*)obj->data;
    object = work->object;
    shrink = 1.0f;
    obj->rot.y = MBVecAngleGet(&object->rot);
    if (object->flags & 1) {
        shrink = 0.0f;
    } else {
        if (object->velocity.x != 0.0f) {
            shrink = 1.0f - (object->velocity.x / mbShadowHeightMax);
            if (shrink <= 0.0f) {
                shrink = 0.0f;
            }
            if (shrink >= 1.0f) {
                shrink = 1.0f;
            }
        }
    }
    obj->scale.x = shrink * object->scale.x * work->scale * MBBackMdlScaleGet();
    obj->scale.y = MBBackMdlScaleGet();
    obj->scale.z = shrink * object->scale.z * work->scale * MBBackMdlScaleGet();
    obj->trans.x = object->coords.x;
    obj->trans.y = object->coords.y;
    obj->trans.z = object->coords.z;
}

// Free the data only needed to rebuild the model and its shadow.
void MBModelTempAllocFree(Object* object) {
    Hu3DModelDynamicFree(object->omObj1->model[0]);
    
    if (object->omObj2 != NULL) {
        Hu3DModelDynamicFree(object->omObj2->model[0]);
    }
}

// Make a second model that shares the data of an existing one.
Object *MBModelLinkCreate(Object *src) {
    Object *object;
    omObjData *objData;
    MBModelShadowWork *work;
    HmfModel *model;
    s16 mdlIdx;
    s16 i;

    object = sMBModelAlloc();
    if (object != NULL) {
        object->modelNo = src->modelNo;

        objData = object->omObj1 = omAddObj(0x4000, 1, src->omObj1->mtncnt, -1, sMBModelMain);

        mdlIdx = Hu3DModelLink(src->omObj1->model[0]);
        omSetStatBit(objData, 0x80);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        Hu3DMotionAttrChange(mdlIdx, 2, 2);
        Hu3DModelCameraSet(mdlIdx, 1);
        Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);

        if (HmfModelData[mdlIdx].motionNo != 0xFF) {
            object->unk44 = sMBMotionLink(HmfModelData[mdlIdx].motionNo);
        }

        work = HuMemMemoryAllocTemp(sizeof(MBModelShadowWork));
        objData->data = work;
        work->object = object;
        if (object->modelNo != 0xFF) {
            work->scale = mbModelFileTbl[object->modelNo].scale;
        } else {
            work->scale = 1.0f;
        }

        for (i = 0; i < src->omObj1->mtncnt; i++) {
            objData->motion[i] = sMBMotionLink(src->omObj1->motion[i]);
        }

        if ((src->omObj2 != NULL) && (object->modelNo != 0xFF) &&
            (mbModelFileTbl[object->modelNo].shadowScale > 0.0f)) {
            objData = object->omObj2= omAddObj(0x4000, 1, 0, -1, sMBModelShadowMain);

            mdlIdx = Hu3DModelLink(src->omObj2->model[0]);
            omSetStatBit(objData, 0x80);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(mdlIdx, 1);
            Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);

            work = HuMemMemoryAllocTemp(sizeof(MBModelShadowWork));
            objData->data = work;
            work->object = object;
            work->scale = mbModelFileTbl[object->modelNo].shadowScale;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

// Mark a model as shown (flag 8).
void MBModelDispFlagOn(Object* object) {
    object->flags |= 8;
}

// Show the drawn model and shadow without changing the shown flag.
void MBModelAttrSetDispOn(Object* object) {
    Hu3DModelAttrChange(object->omObj1->model[0], 4, 0);
    if (object->omObj2 != NULL) {
        Hu3DModelAttrChange(object->omObj2->model[0], 4, 0);
    }
}

// Show a board model and its shadow and set its shown flag.
void MBModelDispOn(Object* object) {
    MBModelAttrSetDispOn(object);
    MBModelDispFlagOn(object);
}

// Hide the drawn model and shadow without changing the shown flag.
void MBModelAttrSetDispOff(Object* object) {
    Hu3DModelAttrChange(object->omObj1->model[0], 4, 4);
    if (object->omObj2 != NULL) {
        Hu3DModelAttrChange(object->omObj2->model[0], 4, 4);
    }
}

// Hide a board model and its shadow and clear its shown flag.
void MBModelDispOff(Object* object) {
    MBModelAttrSetDispOff(object);
    object->flags &= ~8;
}

// Take a board model out of the list and free its models, motions, shadow and objects.
void MBModelKill(Object* object) {
    s32 i;

    if (mbModelHead != NULL) {
        if (object->prev != NULL) {
            object->prev->next = object->next;
        }
        if (object->next != NULL) {
            object->next->prev = object->prev;
        } else {
            mbModelHead = object->prev;
        }
        Hu3DMotionSet(object->omObj1->model[0], -1);
        Hu3DModelKill(object->omObj1->model[0]);
        if (object->omObj2 != NULL) {
            Hu3DModelKill(object->omObj2->model[0]);
        }

        for (i = 0; i < object->omObj1->mtncnt; i++) {
            MBMotionKill(object->omObj1->motion[i]);
        }
        
        if (object->unk44 != -1) {
            MBMotionKill(object->unk44);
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
        mbModelNum -= 1;
    }
}

//return 1 if object is found in linked list, 0 if we step the whole linked list and never find it
//unused
s32 MBModelCheck(Object* object) {
    Object* cur;

    cur = mbModelHead;
    
    while (cur != NULL) {
        if (cur == object) {
            return 1;
        }
        cur = cur->prev;       
    }
    
    return 0;
}


// Switch motion at once. -1 selects the model's own motion.
void MBMotionSet(Object *object, s16 motionNo, u16 attr) {
    u16 motion;

    if (motionNo == -1) {
        motion = object->unk44;
        object->motionNo = motionNo;
    } else {
        motion = object->omObj1->motion[motionNo];
        object->motionNo = motionNo;
    }
    Hu3DMotionSet(object->omObj1->model[0], motion);
    Hu3DMotionAttrChange(object->omObj1->model[0], -1, attr);
}

// Switch motion with a blend.
void MBMotionShiftSet(Object* object, s16 motionNo, s32 start, s32 blendTime, u16 attr) {
    s16 motion;
    
    if (motionNo == -1) {
        motion = object->unk44;
        object->motionNo = motionNo;
    } else {
        motion = object->omObj1->motion[motionNo];
        object->motionNo = motionNo;
    }
    Hu3DMotionShiftSet(object->omObj1->model[0], motion, start, blendTime, attr);
}

// 1 when the current motion has reached its end.
u16 MBMotionCheck(Object* object) {
    u16 ret = 0;
    
    if (HmfModelData[object->omObj1->model[0]].motionTime == Hu3DMotionData[HmfModelData[object->omObj1->model[0]].motionNo].unk02) {
        ret = 1;
    }
    return ret;
}

// 1 when the current motion is at its first frame.
u16 MBMotionStartCheck(Object* object) {
    u16 ret;

    ret = 0;
    if (HmfModelData[object->omObj1->model[0]].motionTime == 0.0f) {
        ret = 1;
    }
    return ret;
}

// Turn a model by a step each frame, then set the final direction.
static void sMBModelTurnMain(omObjData* obj) {
    Object* model;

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

//unused
// Turn a model to face a point over a number of frames. Nothing calls this.
omObjData* MBModelTurnCreate(Object* model, Vec* target, s32 frames) {
    Vec dir;
    f32 from;
    f32 to;
    omObjData* obj;

    MBVecDirGet(&model->coords, target, &dir);
    obj = omAddObj(0x1000, 0, 0, -1, sMBModelTurnMain);
    obj->work[1] = frames;
    obj->rot.x = dir.x;
    obj->rot.y = dir.y;
    obj->rot.z = dir.z;
    from = MBVecAngleGet(&model->rot);
    to = MBVecAngleGet(&dir);
    if ((to < from)) {
        if ((from - to) >= 180.0f) {
            to += 360.0f;
        }
    } else if ((to - from ) >= 180.0f) {
        from += 360.0f;
    }
    obj->scale.y = from;
    obj->scale.x = (to - from) / (f32) frames;
    obj->data = model;
    return obj;
}

// Load a character's motion file into one of the player's motion slots.
void MBPlayerMotionLoad(s32 playerNo, s32 motionNo, s32 fileNum) {
    Object* model;
    omObjData* obj;
    s32 dataNum;

    model = MBPlayerGet(playerNo)->player_obj;
    obj = model->omObj1;

    if (GwPlayer[playerNo].itemTurn != 0) {
        MBKSuitMotionLoad(motionNo, fileNum);
        return;
    }

    dataNum = HuCharDataIdGet(GwPlayer[playerNo].chr, fileNum);

    if ((obj->motion[motionNo] != -1) && (model->motionNo != motionNo)) {
        MBMotionKill(obj->motion[motionNo]);
    }

    obj->motion[motionNo] = MBMotionFileCreate(dataNum);
}
