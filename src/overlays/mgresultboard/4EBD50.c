#include "common.h"
#include "mgResultBoard.h"

extern omObjData *mgResultBoard_StarIconObj;
extern void (*mgResultBoard_StarIconFunc)(omObjData *);
extern s32 mgResultBoard_StartF;
extern Vec mgResultBoard_StarIconPos[];
s16 ModelRead2(s32, s32);
void mgResultBoard_StarIconUpdate();
void mgResultBoard_StarIconKill(void);

// Process: the star symbol of each row.
void mgResultBoard_StarIconProc(void) {
    omObjData *obj;
    s32 i;

    obj = omAddObj(20, 12, 0, -1, NULL);
    mgResultBoard_StarIconObj = obj;
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            obj->model[1] = ModelRead2(0x180002, 0x2B9);
        } else {
            obj->model[i + 1] = Hu3DModelLink(obj->model[1]);
        }
        Hu3DMotionAttrChange(obj->model[i + 1], 2, 0);
        Hu3DModelPosSet(obj->model[i + 1], mgResultBoard_StarIconPos[i].x, mgResultBoard_StarIconPos[i].y, mgResultBoard_StarIconPos[i].z);
        Hu3DMotionTimeSet(obj->model[i + 1], 0.0f);
        Hu3DModelCameraSet(obj->model[i + 1], 2);
        Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
    }
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    omPrcSetDestructor(0, mgResultBoard_StarIconKill);
    while (mgResultBoard_StartF == 0) {
        HuPrcVSleep();
    }
    mgResultBoard_StarIconFunc = mgResultBoard_StarIconUpdate;
    while (TRUE) {
        mgResultBoard_StarIconFunc(obj);
        HuPrcVSleep();
    }
}

// Nothing to do per frame.
void mgResultBoard_StarIconUpdate(void) {
}

// Nothing to free.
void mgResultBoard_StarIconKill(void) {
}
