#include "common.h"

extern s8 inst_turnStart;
extern s8 inst_turnDone;
extern s8 inst_titleStart;
extern s16 inst_window;
extern s8 inst_skipIntro;
extern s32 inst_windowOpen;

extern void (*inst_iconsFunc)(void);

void inst_IconsStartTurn(void);

typedef struct InstSpriteTable {
    /* 0x00 */ s16 index;
    /* 0x02 */ char unk02[0x16];
    /* 0x18 */ s16 groups[0x20];
    /* 0x58 */ f32 x;
    /* 0x5C */ f32 y;
} InstSpriteTable;
extern InstSpriteTable inst_titleText;

extern void (*inst_windowFunc)(void);
void inst_TitleSlideIn(void);

extern InstSpriteTable inst_practiceText;

u16 inst_ButtonsPressedGet(s32);
void inst_RulesShow(void);
void inst_UpdatePages(void);
extern s8 inst_starting;

extern s8 inst_minigameType;
extern void (*inst_goombaFunc)(omObjData *);
extern omObjData *inst_goombaObj;
extern s32 inst_goombaFaceAnim;
extern s16 inst_goombaFaceAnimLow; // low half of inst_goombaFaceAnim
void Hu3DModelHookSet(s16, s16, char *);
void inst_GoombaWaitStart(omObjData *obj);
void inst_GoombaLand(omObjData *obj);

// Process: load the Goomba host and run its function.
void inst_GoombaProc(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(0x19, 5, 8, -1, NULL);
    inst_goombaObj = obj;
    obj->model[0] = ModelRead3(0xA00A5, 0x16A9);
    MotionRead(obj, 0, 0xA00B4);
    MotionRead(obj, 1, 0xA00B5);
    if (inst_minigameType == 3) {
        obj->model[1] = ModelRead3(0x170047, 0x16B9);
        Hu3DModelAttrChange(obj->model[1], 0x4000, 0x4000);
        Hu3DMotionAttrChange(obj->model[1], 2, 2);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        Hu3DModelHookSet(obj->model[1], obj->model[0], "item_hook");
    }
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    data = DataRead(0xA00B8);
    inst_goombaFaceAnim = (s16)HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "c164m_0_DEF");
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    HmfAnimFlagSet(inst_goombaFaceAnimLow, 1, 0);
    HmfAnimBankSet(inst_goombaFaceAnimLow, 0);
    obj->trans.x = (inst_minigameType == 3) ? -86.0f : -91.0f;
    obj->trans.y = (inst_minigameType == 3) ? -150.0f : -164.0f;
    obj->trans.z = 210.0f;
    obj->rot.x = -20.0f;
    obj->rot.y = 15.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.5f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->scale.x = obj->scale.y = obj->scale.z = 0.4f;
    Hu3DModelScaleSet(obj->model[0], 0.4f, 0.4f, 0.4f);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    if (inst_skipIntro == 1) {
        Hu3DMotionCopy(obj->model[0], obj->motion[0]);
        Hu3DMotionAttrChange(obj->model[0], 2, 2);
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        Hu3DModelAttrChange(obj->model[1], 4, 0);
        obj->trans.x = (inst_minigameType == 3) ? -86.0f : -91.0f;
        obj->trans.y = (inst_minigameType == 3) ? 50.0f : 36.0f;
        obj->trans.z = 210.0f;
        obj->rot.x = -20.0f;
        obj->rot.y = 15.0f;
        inst_goombaFunc = inst_GoombaLand;
    } else {
        inst_goombaFunc = inst_GoombaWaitStart;
    }
    while (TRUE) {
        inst_goombaFunc(obj);
        HuPrcVSleep();
    }
}

extern void (*inst_goombaFunc)(omObjData *);
void inst_GoombaDelay(omObjData *obj);

// Put the Goomba below the screen.
void inst_GoombaWaitStart(omObjData *obj) {
    obj->trans.x = (inst_minigameType == 3) ? -86.0f : -91.0f;
    obj->trans.y = (inst_minigameType == 3) ? -150.0f : -164.0f;
    obj->trans.z = 210.0f;
    obj->rot.x = -20.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    inst_goombaFunc = inst_GoombaDelay;
}

extern s32 inst_goombaWait;
extern void (*inst_goombaFunc)(omObjData *);
void inst_GoombaJumpIn(omObjData *obj);
void inst_SetTitleStart(void);

// Wait 110 frames, then show the Goomba.
void inst_GoombaDelay(omObjData *obj) {
    if (++inst_goombaWait >= 110) {
        Hu3DMotionCopy(obj->model[0], obj->motion[1]);
        Hu3DMotionAttrChange(obj->model[0], 2, 0);
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        Hu3DModelAttrChange(obj->model[1], 4, 0);
        HuAudFXPlay(0x25B);
        inst_goombaFunc = inst_GoombaJumpIn;
        inst_goombaWait = 0;
        inst_SetTitleStart();
    }
}

extern s32 inst_goombaJumpFrame;

// Jump the Goomba up into view.
void inst_GoombaJumpIn(omObjData *obj) {
    inst_goombaJumpFrame++;
    obj->trans.y = sindf(inst_goombaJumpFrame * 5) * 200.0f + ((inst_minigameType == 3) ? -150.0f : -164.0f);
    if (inst_goombaJumpFrame > 16) {
        obj->trans.y = (inst_minigameType == 3) ? 50.0f : 36.0f;
        inst_goombaJumpFrame = 0;
        inst_goombaFunc = inst_GoombaLand;
    }
}

void inst_OpenWindow(void);
void inst_GoombaIdle(void);

// Near the end of the motion, blend into the talking motion and open the window.
void inst_GoombaLand(omObjData *obj) {
    s16 model = obj->model[0];

    if (Hu3DMotionData[HmfModelData[model].motionNo].unk02 <= HmfModelData[model].motionTime + 15.0f) {
        Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 30, 2);
        inst_OpenWindow();
        inst_goombaFunc = (void (*)(omObjData *))inst_GoombaIdle;
    }
}

// Do nothing.
void inst_GoombaIdle(void) {
}
