#include "common.h"

void inst_ItemHostProc(void);         /* extern */
extern s8 inst_skipIntro;
extern s32 inst_itemHostWait;
extern void (*inst_itemHostFunc)(void);
void inst_ItemHostJumpIn(omObjData *obj);
void inst_SetTitleStart(void);
void inst_ItemHostDelay(omObjData *);
typedef struct InstObjProc {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(omObjData *);
} InstObjProc;

extern InstObjProc inst_itemHost;
extern s32 inst_itemHostFaceAnim;
extern s16 inst_itemHostFaceAnimLow; // low half of inst_itemHostFaceAnim
void inst_ItemHostIdle(void);
void inst_ItemHostWaitStart(omObjData *obj);

// Process: load the host for item minigames and run its function.
void inst_ItemHostProc(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(0x19, 5, 8, -1, NULL);
    inst_itemHost.obj = obj;
    obj->model[0] = ModelRead3(0xA0000, 0x16A9);
    MotionRead(obj, 0, 0xA0001);
    MotionRead(obj, 1, 0xA0002);
    MotionRead(obj, 2, 0xA0006);
    MotionRead(obj, 3, 0xA0023);
    MotionRead(obj, 4, 0xA0018);
    Hu3DMotionCopy(obj->model[0], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    data = DataRead(0xA002A);
    inst_itemHostFaceAnim = (s16)HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "c160n_0_DEF");
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    HmfAnimFlagSet(inst_itemHostFaceAnimLow, 1, 0);
    HmfAnimBankSet(inst_itemHostFaceAnimLow, 0);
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
        inst_itemHost.func = (void (*)(omObjData *))inst_ItemHostIdle;
    } else {
        inst_itemHost.func = inst_ItemHostWaitStart;
    }
    while (TRUE) {
        inst_itemHost.func(obj);
        HuPrcVSleep();
    }
}

// Put the host below the screen.
void inst_ItemHostWaitStart(omObjData *obj) {
    obj->trans.x = -91.0f;
    obj->trans.y = -171.0f;
    obj->trans.z = 210.0f;
    obj->rot.x = -20.0f;
    obj->rot.y = 15.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    inst_itemHostFunc = (void *)inst_ItemHostDelay;
}

// Wait 100 frames, then show the host.
void inst_ItemHostDelay(omObjData *obj) {
    if (++inst_itemHostWait >= 100) {
        inst_itemHostFunc = (void *)inst_ItemHostJumpIn;
        inst_itemHostWait = 0;
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        HuAudFXPlay(0x298);
        inst_SetTitleStart();
    }
}

extern s32 inst_itemHostJumpFrame;
void inst_ItemHostLand(omObjData *obj);

// Jump the host up into view.
void inst_ItemHostJumpIn(omObjData *obj) {
    inst_itemHostJumpFrame++;
    obj->trans.y = sindf(inst_itemHostJumpFrame * 5) * 200.0f + -171.0f;
    if (inst_itemHostJumpFrame == 13) {
        Hu3DMotionCopy(obj->model[0], obj->motion[4]);
        Hu3DMotionAttrChange(obj->model[0], 2, 0);
    }
    if (inst_itemHostJumpFrame > 16) {
        obj->trans.y = 29.0f;
        inst_itemHostJumpFrame = 0;
        inst_itemHostFunc = (void *)inst_ItemHostLand;
    }
}


// After the landing motion, blend into the talking motion and open the window.
void inst_ItemHostLand(omObjData *obj) {
    s16 model = obj->model[0];

    if (D_800CCF58_main[HmfModelData[model].unk02].unk02 <= HmfModelData[model].unk40) {
        Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 30, 2);
        inst_OpenWindow();
        inst_itemHostFunc = inst_ItemHostIdle;
    }
}

// Do nothing.
void inst_ItemHostIdle(void) {
}
