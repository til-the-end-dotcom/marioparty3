#include "common.h"

void inst_ToadProc(void);         /* extern */
extern s8 inst_skipIntro;
extern s32 inst_toadWait;
extern void (*inst_toadFunc)(void);
void inst_ToadJumpIn(omObjData *obj);
void inst_SetTitleStart(void);
void inst_ToadDelay(omObjData *);
typedef struct InstObjProc {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(omObjData *);
} InstObjProc;

extern InstObjProc inst_toad;
extern s32 inst_toadFaceAnim;
extern s16 inst_toadFaceAnimLow; // low half of inst_toadFaceAnim
void inst_ToadIdle(void);
void inst_ToadWaitStart(omObjData *obj);

// Process: load Toad, the host for item minigames and run its function.
void inst_ToadProc(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(0x19, 5, 8, -1, NULL);
    inst_toad.obj = obj;
    obj->model[0] = ModelRead3(0xA0000, 0x16A9);
    MotionRead(obj, 0, 0xA0001);
    MotionRead(obj, 1, 0xA0002);
    MotionRead(obj, 2, 0xA0006);
    MotionRead(obj, 3, 0xA0023);
    MotionRead(obj, 4, 0xA0018);
    Hu3DMotionCopy(obj->model[0], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    data = DataRead(0xA002A);
    inst_toadFaceAnim = (s16)HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "c160n_0_DEF");
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    HmfAnimFlagSet(inst_toadFaceAnimLow, 1, 0);
    HmfAnimBankSet(inst_toadFaceAnimLow, 0);
    obj->trans.x = -91.0f;
    obj->trans.y = -171.0f;
    obj->trans.z = 210.0f;
    obj->rot.x = -20.0f;
    obj->rot.y = 15.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.5f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->scale.x = obj->scale.y = obj->scale.z = 0.4f;
    Hu3DModelScaleSet(obj->model[0], 0.4f, 0.4f, 0.4f);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    if (inst_skipIntro == 1) {
        Hu3DMotionCopy(obj->model[0], obj->motion[3]);
        Hu3DMotionAttrChange(obj->model[0], 2, 2);
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        obj->trans.x = -91.0f;
        obj->trans.y = 29.0f;
        obj->trans.z = 210.0f;
        obj->rot.x = -20.0f;
        obj->rot.y = 15.0f;
        inst_toad.func = (void (*)(omObjData *))inst_ToadIdle;
    } else {
        inst_toad.func = inst_ToadWaitStart;
    }
    while (TRUE) {
        inst_toad.func(obj);
        HuPrcVSleep();
    }
}

// Put Toad below the screen.
void inst_ToadWaitStart(omObjData *obj) {
    obj->trans.x = -91.0f;
    obj->trans.y = -171.0f;
    obj->trans.z = 210.0f;
    obj->rot.x = -20.0f;
    obj->rot.y = 15.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    inst_toadFunc = (void *)inst_ToadDelay;
}

// Wait 100 frames, then show Toad.
void inst_ToadDelay(omObjData *obj) {
    if (++inst_toadWait >= 100) {
        inst_toadFunc = (void *)inst_ToadJumpIn;
        inst_toadWait = 0;
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        HuAudFXPlay(0x298);
        inst_SetTitleStart();
    }
}

extern s32 inst_toadJumpFrame;
void inst_ToadLand(omObjData *obj);

// Jump Toad up into view.
void inst_ToadJumpIn(omObjData *obj) {
    inst_toadJumpFrame++;
    obj->trans.y = sindf(inst_toadJumpFrame * 5) * 200.0f + -171.0f;
    if (inst_toadJumpFrame == 13) {
        Hu3DMotionCopy(obj->model[0], obj->motion[4]);
        Hu3DMotionAttrChange(obj->model[0], 2, 0);
    }
    if (inst_toadJumpFrame > 16) {
        obj->trans.y = 29.0f;
        inst_toadJumpFrame = 0;
        inst_toadFunc = (void *)inst_ToadLand;
    }
}


// After the landing motion, blend into the talking motion and open the window.
void inst_ToadLand(omObjData *obj) {
    s16 model = obj->model[0];

    if (Hu3DMotionData[HmfModelData[model].motionNo].unk02 <= HmfModelData[model].motionTime) {
        Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 30, 2);
        inst_OpenWindow();
        inst_toadFunc = inst_ToadIdle;
    }
}

// Do nothing.
void inst_ToadIdle(void) {
}
