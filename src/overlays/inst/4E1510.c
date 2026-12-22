#include "common.h"

void inst_UpdateScene(omObjData *);  /* extern */
void inst_StartMinigame(void);         /* extern */
void inst_CheckExitRequest(omObjData *);  /* extern */
void inst_CreateBackground(void);         /* extern */
void inst_CameraApply(omObjData *);  /* extern */
void inst_CameraReset(void);         /* extern */
void inst_CalcCameraPitch(Vec *, Vec *); /* extern */
void inst_ChooseItems(void);         /* extern */
void inst_ShuffleTeams(void);         /* extern */
void inst_ChoosePreviewFile(void);         /* extern */
void inst_SceneProc(void);         /* extern */
void inst_GuideProc(void);         /* extern */
void inst_ItemHostProc(void);         /* extern */
void inst_GoombaProc(void);         /* extern */
void inst_IconsProc(void);         /* extern */
void inst_WindowProc(void);         /* extern */

extern s8 inst_playerOrder[7];
extern s8 inst_fromPractice;
extern s8 inst_skipIntro;
extern s8 inst_minigameType;
extern s8 inst_minigameNo;
extern s8 inst_hostType;
extern Vec inst_eyeView2;
extern Vec inst_atView2;
void inst_ScenePop(omObjData *obj);
extern void (*inst_sceneFunc)(void);
extern void *inst_previewImage;
extern void *inst_previewAlpha;
extern void *inst_previewHeader;
extern f32 inst_cameraPitch;
extern s8 inst_exitStarted;

extern omObjData *inst_scene;

void inst_SceneTurn(omObjData *obj);

extern f32 D_800CE17C_main[];
extern f32 D_800D5210_main;
extern f32 D_800CB890_main;
extern Vec inst_eye;
extern Vec inst_at;
extern Vec inst_up;

extern s32 inst_guideWait;
void inst_GuideJumpIn(omObjData *);
extern void (*inst_guideFunc)(omObjData *);

extern s32 inst_backgroundFiles[];
void espAttrSet(u16, u16);

extern s32 inst_itemHostWait;
extern void (*inst_itemHostFunc)(void);
void inst_ItemHostJumpIn(omObjData *obj);
void inst_SetTitleStart(void);

extern Vec inst_eyeView1;
extern Vec inst_atView1;

void inst_ItemHostDelay(omObjData *);

s8 inst_TurnStartCheck(void);
void inst_SceneStartTurn(omObjData *);

typedef struct InstObjProc {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(omObjData *);
} InstObjProc;

typedef struct InstMotionLink {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ char unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ char unk_0B;
} InstMotionLink; // sizeof 0xC

extern InstMotionLink *HmfAnimTbl;
extern s32 inst_guideFaceAnim[2];
extern s16 inst_guideFaceAnimLow; // low half of inst_guideFaceAnim[0]
extern s16 inst_guideFaceLink;
extern InstObjProc inst_guide;
s32 HuAnimDataRead(void *);
void inst_FaceAnimSet(s16 model, s16 link, s16 anim);
void inst_GuideWaitStart(omObjData *obj);
void inst_GuideIdle(void);

// Process: load Tumble, the guide, and run its function.
void inst_GuideProc(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(0x19, 5, 5, -1, NULL);
    inst_guide.obj = obj;
    obj->model[0] = ModelRead3(0xA0075, 0x16A9);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0xA0077);
    MotionRead(obj, 2, 0xA0078);
    MotionRead(obj, 3, 0xA0079);
    Hu3DMotionCopy(obj->model[0], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    data = DataRead(0xA007E);
    inst_guideFaceAnim[0] = (s16)HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "c204n_0_DEF");
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    HmfAnimFlagSet(inst_guideFaceAnimLow, 1, 0);
    HmfAnimBankSet(inst_guideFaceAnimLow, 0);
    inst_guideFaceLink = HmfAnimLink(HmfModelData[obj->model[0]].hmf, inst_guideFaceAnimLow, 0, "c204n_0_DEF");
    inst_guideFaceAnim[0] = HmfAnimTbl[inst_guideFaceAnim[0]].unk_00;
    data = DataRead(0xA007F);
    inst_guideFaceAnim[1] = (s16)HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    inst_FaceAnimSet(obj->model[0], inst_guideFaceLink, inst_guideFaceAnimLow);
    obj->trans.x = -86.0f;
    obj->trans.y = -148.0f;
    obj->trans.z = 253.0f;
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
        obj->trans.x = -86.0f;
        obj->trans.y = 52.0f;
        obj->trans.z = 253.0f;
        obj->rot.x = -20.0f;
        obj->rot.y = 15.0f;
        inst_guide.func = (void (*)(omObjData *))inst_GuideIdle;
    } else {
        inst_guide.func = inst_GuideWaitStart;
    }
    while (TRUE) {
        inst_guide.func(obj);
        HuPrcVSleep();
    }
}

void inst_GuideDelay(omObjData *obj);

// Put the guide below the screen.
void inst_GuideWaitStart(omObjData *obj) {
    obj->trans.x = -86.0f;
    obj->trans.y = -148.0f;
    obj->trans.z = 253.0f;
    obj->rot.x = -20.0f;
    obj->rot.y = 15.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DMotionCopy(obj->model[0], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    inst_FaceAnimSet(obj->model[0], inst_guideFaceLink, inst_guideFaceAnimLow);
    inst_guideFunc = inst_GuideDelay;
}

// Wait 100 frames, then show the guide.
void inst_GuideDelay(omObjData *obj) {
    if (++inst_guideWait >= 100) {
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        HuAudFXPlay(0x135);
        inst_guideFunc = inst_GuideJumpIn;
        inst_guideWait = 0;
        inst_SetTitleStart();
    }
}

extern s32 inst_guideJumpFrame;
void inst_GuideLand(omObjData *obj);

// Jump the guide up into view.
void inst_GuideJumpIn(omObjData *obj) {
    inst_guideJumpFrame++;
    obj->trans.y = sindf(inst_guideJumpFrame * 5) * 200.0f + -148.0f;
    if (inst_guideJumpFrame > 16) {
        obj->trans.y = 52.0f;
        inst_guideJumpFrame = 0;
        Hu3DMotionCopy(obj->model[0], obj->motion[2]);
        Hu3DMotionAttrChange(obj->model[0], 2, 0);
        HuPrcSleep(10);
        HuAudFXPlay(0x2A7);
        inst_guideFunc = inst_GuideLand;
    }
}

void inst_OpenWindow(void);

// After the landing motion, go to the talking motion and open the window.
void inst_GuideLand(omObjData *obj) {
    s16 model = obj->model[0];
    f32 frame = HmfModelData[model].unk40;

    if (frame >= D_800CCF58_main[HmfModelData[model].unk02].unk02) {
        Hu3DMotionCopy(model, obj->motion[3]);
        Hu3DMotionAttrChange(obj->model[0], 2, 2);
        inst_OpenWindow();
        inst_guideFunc = (void (*)(omObjData *))inst_GuideIdle;
    }
}

// Do nothing.
void inst_GuideIdle(void) {
}

// Restart a face animation on a model, or remove it.
void inst_FaceAnimSet(s16 model, s16 index, s16 motion) {
    InstMotionLink *work;

    if (index >= 0) {
        if (motion == -1) {
            HmfAnimHide(HmfModelData[model].hmf);
        } else {
            HmfAnimShow(HmfModelData[model].hmf);
            work = &HmfAnimTbl[index];
            work->unk_00 = motion;
            work->unk_04 = 0;
            work->unk_0A = 0;
            work->unk_06 = 0;
            work->unk_02 = 0;
        }
    }
}
