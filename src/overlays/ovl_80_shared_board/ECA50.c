#include "common.h"
#include "malloc.h"
#include "F9DE0.h"
#include "105D50.h"
#include "FA250.h"
#include "ECA50.h"
#include "EC3B0.h"
#include "1006F0.h"

// Board models: creation, per-frame placement, drop shadows and motion (animation) data.
// Motion data is shared between models and freed when its use count drops to zero.

typedef struct UnkObj {
    Object *unk_00;
    f32 unk_04;
} UnkObj;

typedef struct UnkTemp {
    s32 unk_00;
    s32 unk_04;
    f32 unk_08;
    f32 unk_0C;
} UnkTemp; //sizeof 0x10

// Among the entries: 0x3A Millennium Star, 0x3B Tumble (the guide), 0x3E Game Guy, 0x43 Lucky
// Charm. The duel boards use another table (mbdModelFileTbl) with different numbers.
extern UnkTemp mbModelFileTbl[];
extern Object* mbModelHead;
extern u16 mbModelNum;
extern u8 D_800D6A90_main;
extern s16 mbMotionUseTbl[128];

static void sMBModelMain(omObjData *playerObj);
static void sMBModelShadowMain(omObjData* arg0);

static void sMBMotionUseInit(void) {
    s32 i;
    
    for (i = 0; i < ARRAY_COUNT(mbMotionUseTbl); i++) {
        mbMotionUseTbl[i] = 0;
    }
}

static s16 MBMotionLock(s16 arg0) {
    mbMotionUseTbl[arg0]++;
    return arg0;
}

// Load a motion file and count one use of it.
s16 MBMotionFileCreate(s32 arg0) {
    s16 res = Hu3DMotionCreate(DataRead(arg0), 8);
    mbMotionUseTbl[res]++;
    return res;
}

// Drop one use of a motion, freeing it at zero.
void MBMotionKill(s16 arg0) {
    if (arg0 != -1) {
        if (mbMotionUseTbl[arg0] != 0) {
            mbMotionUseTbl[arg0]--;
            if (mbMotionUseTbl[arg0] == 0) {
                Hu3DMotionKill(arg0);
            }
        }
    }
}

// Count another use of an already loaded motion.
static s16 sMBMotionLink(s16 arg0) {
    if (mbMotionUseTbl[arg0] != 0){
        mbMotionUseTbl[arg0]++;
        return arg0;
    }
    return -1;
}

void MBModelInit(void) {
    mbModelHead = NULL;
    mbModelNum = 0;
    D_80105706_shared_board = 1;
    sMBMotionUseInit();
    MBModelShadowHeightSet(100.0f);
}

void MBModelClose(void) {
    while (mbModelHead != NULL) {
        MBModelKill(mbModelHead);
    }
}

// Allocate a model entry with default values and link it into the list.
static Object *sMBModelAlloc(void) {
    Object *temp_v0;

    temp_v0 = HuMemMemoryAllocTemp(sizeof(Object));
    if (temp_v0 != NULL) {
        mbModelNum++;
        temp_v0->prev = mbModelHead;
        temp_v0->next = NULL;
        if (mbModelHead != NULL) {
            mbModelHead->next = temp_v0;
        }
        mbModelHead = temp_v0;
        temp_v0->flags = 8;
        HuVecCopyXYZ(&temp_v0->coords, 0.0f, 0.0f, 0.0f);
        HuVecCopyXYZ(&temp_v0->rot, 0.0f, 0.0f, 1.0f);
        HuVecCopyXYZ(&temp_v0->scale, 1.0f, 1.0f, 1.0f);
        temp_v0->velocity.x = 0.0f;
        temp_v0->velocity.y = 0.0f;
        temp_v0->velocity.z = 0.0f;
        temp_v0->unk44 = -1;
        temp_v0->unk46 = -1;
    }
    return temp_v0;
}

// Make a model from the model table.
Object* MBModelCreate(u8 arg0, u32* arg1) {
    Object* temp_v0;

    temp_v0 = MBModelFileCreate(
        mbModelFileTbl[arg0].unk_00,
        mbModelFileTbl[arg0].unk_04,
        mbModelFileTbl[arg0].unk_08,
        mbModelFileTbl[arg0].unk_0C, arg1);
    temp_v0->unk8 = arg0;
    return temp_v0;
}

// Make a model and its shadow from data files, with an optional motion list
// (the first word of the list is the count).
Object *MBModelFileCreate(s32 arg0, s32 arg1, f32 arg2, f32 arg3, u32 *arg4) {
    Object *object;
    omObjData *objData;
    UnkObj *work;
    HmfModel *model;
    u32 *dataPtr;
    s16 mdlIdx;
    s16 motionCnt;
    s16 i;
    u8 temp;

    dataPtr = arg4;
    motionCnt = 0;

    object = sMBModelAlloc();
    if (object != NULL) {
        object->unk8 = 0xFF;

        if (dataPtr != NULL) {
            motionCnt = dataPtr[0];
            dataPtr++;
        }

        objData = object->omObj1 = omAddObj(0x4000, 1, motionCnt, -1, sMBModelMain);

        mdlIdx = ModelRead3(arg0, 0x6A9);
        omSetStatBit(objData, 0x80);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        Hu3DMotionAttrChange(mdlIdx, 2, 2);
        Hu3DModelCameraSet(mdlIdx, 1);
        Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);
        if (HmfModelData[mdlIdx].unk02 != 0xFF) {
            object->unk44 = MBMotionLock(HmfModelData[mdlIdx].unk02);
        }

        work = HuMemMemoryAllocTemp(sizeof(UnkObj));
        objData->data = work;
        work->unk_00 = object;
        work->unk_04 = arg2;

        for (i = 0; i < motionCnt; i++) {
            objData->motion[i] = MBMotionFileCreate(*dataPtr++);
        }

        if ((arg1 >= 0) && (arg3 > 0.0f)) {
            objData = object->omObj2 = omAddObj(0x4000, 1, 0, -1, sMBModelShadowMain);
            mdlIdx = ModelRead3(arg1, 0x229);
            omSetStatBit(objData, 0x80);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(mdlIdx, 1);
            Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);

            work = HuMemMemoryAllocTemp(sizeof(UnkObj));
            objData->data = work;
            work->unk_00 = object;
            work->unk_04 = arg3;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

// Per-frame update: apply the jump height (velocity.x/y/z are height, speed and
// gravity), copy position and scale to the object and hide it when off screen.
static void sMBModelMain(omObjData *playerObj) {
    f32 sp10[2];
    Object *temp_s0;
    UnkObj *temp_s2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;

    temp_s2 = playerObj->data;
    temp_s0 = temp_s2->unk_00;

    if ((D_800D6A90_main == 0) || (temp_s0->flags & 0x10)) {
        if (temp_s0->velocity.z != 0.0f) {
            temp_s0->velocity.y += temp_s0->velocity.z;
            temp_s0->velocity.x = temp_s0->velocity.x + temp_s0->velocity.y;
            if (temp_s0->velocity.x < 0.0f) {
                temp_s0->velocity.x = 0.0f;
                temp_s0->velocity.y = 0.0f;
                temp_s0->velocity.z = 0.0f;
            }
        }
    }

    if (!(temp_s0->flags & 4)) {
        playerObj->rot.y = MBVecAngleGet(&temp_s0->rot);
    }

    playerObj->trans.x = temp_s0->coords.x;
    playerObj->trans.y = temp_s0->coords.y + temp_s0->velocity.x;
    playerObj->trans.z = temp_s0->coords.z;
    playerObj->scale.x = temp_s0->scale.x * temp_s2->unk_04 * MBBackMdlScaleGet();
    playerObj->scale.y = temp_s0->scale.y * temp_s2->unk_04 * MBBackMdlScaleGet();
    playerObj->scale.z = temp_s0->scale.z * temp_s2->unk_04 * MBBackMdlScaleGet();

    if (!(D_80105706_shared_board & 1)) {
        MBModelAttrSetDispOff(temp_s0);
        return;
    }

    if (!(temp_s0->flags & 8)) {
        MBModelAttrSetDispOff(temp_s0);
        return;
    }

    if (temp_s0->flags & 2) {
        MBCamera3Dto2D(&temp_s0->coords, sp10);
        if ((sp10[0] > 370.0f) ||
            (sp10[0] < -50.0f) ||
            (sp10[1] > 290.0f) ||
            (sp10[1] < -20.0f)) {
            MBModelAttrSetDispOff(temp_s0);
            return;
        }
    }
    MBModelAttrSetDispOn(temp_s0);
}

extern f32 mbShadowHeightMax;

// Set the height at which the shadow disappears.
void MBModelShadowHeightSet(f32 arg0) {
    mbShadowHeightMax = arg0;
}

// Keep the shadow under its model, shrinking it as the model rises.
static void sMBModelShadowMain(omObjData* arg0) {
    f32 var_f20;
    Object* temp_s0;
    UnkObj* temp_s2;

    temp_s2 = (UnkObj*)arg0->data;
    temp_s0 = temp_s2->unk_00;
    var_f20 = 1.0f;
    arg0->rot.y = MBVecAngleGet(&temp_s0->rot);
    if (temp_s0->flags & 1) {
        var_f20 = 0.0f;
    } else {
        if (temp_s0->velocity.x != 0.0f) {
            var_f20 = 1.0f - (temp_s0->velocity.x / mbShadowHeightMax);
            if (var_f20 <= 0.0f) {
                var_f20 = 0.0f;
            }
            if (var_f20 >= 1.0f) {
                var_f20 = 1.0f;
            }
        }
    }
    arg0->scale.x = var_f20 * temp_s0->scale.x * temp_s2->unk_04 * MBBackMdlScaleGet();
    arg0->scale.y = MBBackMdlScaleGet();
    arg0->scale.z = var_f20 * temp_s0->scale.z * temp_s2->unk_04 * MBBackMdlScaleGet();
    arg0->trans.x = temp_s0->coords.x;
    arg0->trans.y = temp_s0->coords.y;
    arg0->trans.z = temp_s0->coords.z;
}

void MBModelTempAllocFree(Object* arg0) {
    Hu3DModelDynamicFree(arg0->omObj1->model[0]);
    
    if (arg0->omObj2 != NULL) {
        Hu3DModelDynamicFree(arg0->omObj2->model[0]);
    }
}

// Make a second model that shares the data of an existing one.
Object *MBModelLinkCreate(Object *src) {
    Object *object;
    omObjData *objData;
    UnkObj *work;
    HmfModel *model;
    s16 mdlIdx;
    s16 i;

    object = sMBModelAlloc();
    if (object != NULL) {
        object->unk8 = src->unk8;

        objData = object->omObj1 = omAddObj(0x4000, 1, src->omObj1->mtncnt, -1, sMBModelMain);

        mdlIdx = Hu3DModelLink(src->omObj1->model[0]);
        omSetStatBit(objData, 0x80);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        Hu3DMotionAttrChange(mdlIdx, 2, 2);
        Hu3DModelCameraSet(mdlIdx, 1);
        Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);

        if (HmfModelData[mdlIdx].unk02 != 0xFF) {
            object->unk44 = sMBMotionLink(HmfModelData[mdlIdx].unk02);
        }

        work = HuMemMemoryAllocTemp(sizeof(UnkObj));
        objData->data = work;
        work->unk_00 = object;
        if (object->unk8 != 0xFF) {
            work->unk_04 = mbModelFileTbl[object->unk8].unk_08;
        } else {
            work->unk_04 = 1.0f;
        }

        for (i = 0; i < src->omObj1->mtncnt; i++) {
            objData->motion[i] = sMBMotionLink(src->omObj1->motion[i]);
        }

        if ((src->omObj2 != NULL) && (object->unk8 != 0xFF) &&
            (mbModelFileTbl[object->unk8].unk_0C > 0.0f)) {
            objData = object->omObj2= omAddObj(0x4000, 1, 0, -1, sMBModelShadowMain);

            mdlIdx = Hu3DModelLink(src->omObj2->model[0]);
            omSetStatBit(objData, 0x80);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(mdlIdx, 1);
            Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);

            work = HuMemMemoryAllocTemp(sizeof(UnkObj));
            objData->data = work;
            work->unk_00 = object;
            work->unk_04 = mbModelFileTbl[object->unk8].unk_0C;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

void MBModelDispFlagOn(Object* arg0) {
    arg0->flags |= 8;
}

void MBModelAttrSetDispOn(Object* arg0) {
    Hu3DModelAttrChange(arg0->omObj1->model[0], 4, 0);
    if (arg0->omObj2 != NULL) {
        Hu3DModelAttrChange(arg0->omObj2->model[0], 4, 0);
    }
}

void MBModelDispOn(Object* arg0) {
    MBModelAttrSetDispOn(arg0);
    MBModelDispFlagOn(arg0);
}

void MBModelAttrSetDispOff(Object* arg0) {
    Hu3DModelAttrChange(arg0->omObj1->model[0], 4, 4);
    if (arg0->omObj2 != NULL) {
        Hu3DModelAttrChange(arg0->omObj2->model[0], 4, 4);
    }
}

void MBModelDispOff(Object* arg0) {
    MBModelAttrSetDispOff(arg0);
    arg0->flags &= ~8;
}

void MBModelKill(Object* arg0) {
    s32 i;

    if (mbModelHead != NULL) {
        if (arg0->prev != NULL) {
            arg0->prev->next = arg0->next;
        }
        if (arg0->next != NULL) {
            arg0->next->prev = arg0->prev;
        } else {
            mbModelHead = arg0->prev;
        }
        Hu3DMotionSet(arg0->omObj1->model[0], -1);
        Hu3DModelKill(arg0->omObj1->model[0]);
        if (arg0->omObj2 != NULL) {
            Hu3DModelKill(arg0->omObj2->model[0]);
        }

        for (i = 0; i < arg0->omObj1->mtncnt; i++) {
            MBMotionKill(arg0->omObj1->motion[i]);
        }
        
        if (arg0->unk44 != -1) {
            MBMotionKill(arg0->unk44);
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
        mbModelNum -= 1;
    }
}

//return 1 if object is found in linked list, 0 if we step the whole linked list and never find it
//unused
s32 MBModelCheck(Object* arg0) {
    Object* var_v0;

    var_v0 = mbModelHead;
    
    while (var_v0 != NULL) {
        if (var_v0 == arg0) {
            return 1;
        }
        var_v0 = var_v0->prev;       
    }
    
    return 0;
}


// Switch motion at once. -1 selects the model's own motion.
void MBMotionSet(Object *arg0, s16 arg1, u16 arg2) {
    u16 var_v1;

    if (arg1 == -1) {
        var_v1 = arg0->unk44;
        arg0->unk46 = arg1;
    } else {
        var_v1 = arg0->omObj1->motion[arg1];
        arg0->unk46 = arg1;
    }
    Hu3DMotionSet(arg0->omObj1->model[0], var_v1);
    Hu3DMotionAttrChange(arg0->omObj1->model[0], -1, arg2);
}

// Switch motion with a blend.
void MBMotionShiftSet(Object* arg0, s16 arg1, s32 arg2, s32 arg3, u16 arg4) {
    s16 var;
    
    if (arg1 == -1) {
        var = arg0->unk44;
        arg0->unk46 = arg1;
    } else {
        var = arg0->omObj1->motion[arg1];
        arg0->unk46 = arg1;
    }
    Hu3DMotionShiftSet(arg0->omObj1->model[0], var, arg2, arg3, arg4);
}

// 1 when the current motion has reached its end.
u16 MBMotionCheck(Object* arg0) {
    u16 ret = 0;
    
    if (HmfModelData[arg0->omObj1->model[0]].unk40 == D_800CCF58_main[HmfModelData[arg0->omObj1->model[0]].unk02].unk02) {
        ret = 1;
    }
    return ret;
}

// 1 when the current motion is at its first frame.
u16 MBMotionStartCheck(Object* arg0) {
    u16 ret;

    ret = 0;
    if (HmfModelData[arg0->omObj1->model[0]].unk40 == 0.0f) {
        ret = 1;
    }
    return ret;
}

static void sMBModelTurnMain(omObjData* arg0) {
    Object* temp_s1;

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

//unused
// Turn a model to face a point over a number of frames. Nothing calls this.
omObjData* MBModelTurnCreate(Object* model, Vec* target, s32 frames) {
    Vec sp18;
    f32 var_f20;
    f32 var_f4;
    omObjData* temp_v0;

    MBVecDirGet(&model->coords, target, &sp18);
    temp_v0 = omAddObj(0x1000, 0, 0, -1, sMBModelTurnMain);
    temp_v0->work[1] = frames;
    temp_v0->rot.x = sp18.x;
    temp_v0->rot.y = sp18.y;
    temp_v0->rot.z = sp18.z;
    var_f20 = MBVecAngleGet(&model->rot);
    var_f4 = MBVecAngleGet(&sp18);
    if ((var_f4 < var_f20)) {
        if ((var_f20 - var_f4) >= 180.0f) {
            var_f4 += 360.0f;
        }
    } else if ((var_f4 - var_f20 ) >= 180.0f) {
        var_f20 += 360.0f;
    }
    temp_v0->scale.y = var_f20;
    temp_v0->scale.x = (var_f4 - var_f20) / (f32) frames;
    temp_v0->data = model;
    return temp_v0;
}

void MBPlayerMotionLoad(s32 arg0, s32 arg1, s32 arg2) {
    Object* player;
    omObjData* playerOmObjData;
    s32 temp_s0;

    player = MBPlayerGet(arg0)->player_obj;
    playerOmObjData = player->omObj1;

    if (GwPlayer[arg0].itemTurn != 0) {
        MBKSuitMotionLoad(arg1, arg2);
        return;
    }

    temp_s0 = HuCharDataIdGet(GwPlayer[arg0].chr, arg2);

    if ((playerOmObjData->motion[arg1] != -1) && (player->unk46 != arg1)) {
        MBMotionKill(playerOmObjData->motion[arg1]);
    }

    playerOmObjData->motion[arg1] = MBMotionFileCreate(temp_s0);
}
