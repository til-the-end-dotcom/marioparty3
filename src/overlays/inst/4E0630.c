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
extern void (*inst_sceneFunc)();
extern void *inst_previewImage;
extern void *inst_previewAlpha;
extern void *inst_previewHeader;
extern f32 inst_cameraPitch;
extern s8 inst_exitStarted;

typedef struct InstHook {
    omObjData *obj;
    void (*func)(omObjData *);
} InstHook;

extern InstHook inst_scene;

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

typedef struct InstScaleNode {
    /* 0x00 */ s16 count;
    /* 0x02 */ char unk02[0x4A];
    /* 0x4C */ f32 x;
    /* 0x50 */ s16 *materials;
    /* 0x54 */ HmfData *hmf;
    /* 0x58 */ char unk58[8];
    /* 0x60 */ f32 y;
    /* 0x64 */ char unk64[0x10];
    /* 0x74 */ f32 z;
} InstScaleNode;

typedef struct InstNameList {
    /* 0x00 */ s16 count;
    /* 0x04 */ char *names[1];
} InstNameList;

typedef struct InstSceneFiles {
    /* 0x00 */ s32 scene;
    /* 0x04 */ s32 extra;
} InstSceneFiles;

extern s32 inst_previewFile;
extern InstNameList *inst_hookLists[][2];
extern const InstSceneFiles inst_sceneFiles[];
extern const s32 inst_frameFiles[];
u16 ModelRead2(s32, s32);
InstScaleNode *Hu3DModelObjGroupGet(s16, char *);
void inst_SceneWaitStart(omObjData *);
void inst_SceneDestroy(void);
void inst_SceneSkipIntro(omObjData *);
void inst_CreatePreviewPicture(s16, void *, void *, u8 *);

// Process: build the scene and its preview picture, then run the scene function.
void inst_SceneProc(void) {
    omObjData *obj;
    InstNameList *list;
    InstScaleNode *node;
    HmfData *hmf;
    s32 i;
    s32 j;
    s32 k;
    s16 id;
    HmfModelData_Unk64_Unk60_Struct *mat;

    obj = omAddObj(20, 10, 5, -1, NULL);
    inst_scene.obj = obj;
    obj->model[0] = ModelRead2(inst_sceneFiles[inst_minigameType].scene | 0x170000, 0x16B9);
    obj->model[1] = ModelRead2(0x170029, 0x1E89);
    obj->model[2] = ModelRead2(inst_frameFiles[inst_minigameType], 0x1AB9);
    obj->model[3] = ModelRead2(0x170028, 0x2B9);
    obj->model[4] = ModelRead2(inst_sceneFiles[inst_minigameType].extra | 0x170000, 0x239);
    Hu3DMotionAttrChange(obj->model[0], 2, 0);
    Hu3DMotionAttrChange(obj->model[1], 2, 0);
    Hu3DMotionAttrChange(obj->model[2], 2, 0);
    Hu3DMotionAttrChange(obj->model[3], 2, 0);
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    Hu3DMotionAttrChange(obj->model[1], 1, 1);
    Hu3DMotionAttrChange(obj->model[2], 1, 1);
    Hu3DMotionAttrChange(obj->model[3], 1, 1);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], 56.0f, 0.0f, 61.5f);
    Hu3DModelPosSet(obj->model[2], 56.0f, 0.0f, 61.5f);
    Hu3DModelPosSet(obj->model[3], 56.0f, 0.0f, 61.5f);
    Hu3DModelPosSet(obj->model[4], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->scale.x = obj->scale.y = obj->scale.z = 0.5f;
    for (i = 0; i < 5; i++) {
        Hu3DModelScaleSet(obj->model[i], 0.5f, 0.5f, 0.5f);
    }
    for (i = 0; i < 3; i++) {
        Hu3DModelScaleSet(obj->model[i + 1], 0.45f, 0.45f, 0.45f);
    }
    for (j = 0; j < 2; j++) {
        list = inst_hookLists[inst_minigameType][j];
        for (k = 0; k < list->count; k++) {
            node = Hu3DModelObjGroupGet(obj->model[0], list->names[k]);
            hmf = node->hmf;
            for (i = 0; i < node->count; i++) {
                id = node->materials[i];
                if (id >= 0) {
                    mat = &hmf->unk60[id];
                    mat->unk24 = 1;
                }
            }
        }
    }
    inst_previewImage = DataRead(inst_previewFile | 0x170000);
    inst_previewHeader = DataRead((inst_previewFile + 1) | 0x170000);
    inst_previewAlpha = DataRead(0x170007);
    inst_CreatePreviewPicture(obj->model[1], inst_previewHeader, inst_previewImage, inst_previewAlpha);
    HmfModelData[obj->model[1]].rot.x = -90.0f;
    omPrcSetDestructor(0, inst_SceneDestroy);
    if (inst_skipIntro == 0) {
        inst_sceneFunc = inst_SceneWaitStart;
    } else {
        inst_sceneFunc = inst_SceneSkipIntro;
    }
    while (TRUE) {
        inst_sceneFunc(obj);
        HuPrcVSleep();
    }
}

// Wait for the turn to start.
void inst_SceneWaitStart(omObjData *obj) {
    if (inst_TurnStartCheck() == 1) {
        Hu3DMotionAttrChange(obj->model[1], 1, 0);
        Hu3DMotionAttrChange(obj->model[2], 1, 0);
        Hu3DModelAttrChange(obj->model[1], 4, 0);
        Hu3DModelAttrChange(obj->model[2], 4, 0);
        inst_sceneFunc = (void *)inst_SceneStartTurn;
    }
}

// Start the turning animation.
void inst_SceneStartTurn(omObjData *obj) {
    Hu3DMotionAttrChange(obj->model[3], 1, 0);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    inst_sceneFunc = (void *)inst_SceneTurn;
}

extern s32 inst_turnFrame;
extern f32 inst_turnScaleAdd;
void inst_SceneIdle(void);

// Tilt the screen and frame toward the camera while growing them.
void inst_SceneTurn(omObjData *obj) {
    f32 end;
    f32 angle;
    s32 i;

    end = D_800CCF58_main[HmfModelData[obj->model[3]].unk02].unk02 - 25.0f;
    angle = inst_turnFrame / end * inst_cameraPitch;
    HmfModelData[obj->model[1]].rot.x = angle - 90.0f;
    HmfModelData[obj->model[2]].rot.x = angle;
    inst_turnScaleAdd = 0.15f / end * inst_turnFrame;
    for (i = 0; i < 3; i++) {
        Hu3DModelScaleSet(obj->model[i + 1], inst_turnScaleAdd + 0.45f, inst_turnScaleAdd + 0.45f, inst_turnScaleAdd + 0.45f);
    }
    inst_turnFrame++;
    if (inst_turnFrame == end) {
        inst_sceneFunc = inst_SceneIdle;
        inst_turnScaleAdd = 0.0f;
        inst_turnFrame = 0;
    }
}

// Start the screen's bounce.
void inst_SceneStartPop(void) {
    inst_sceneFunc = (void *)inst_ScenePop;
}

extern const char inst_hook4p1[];
extern const char inst_hook4p2[];
extern const char inst_hook4p3[];
extern const char inst_hook4p4[];
const u32 inst_hookNames4p[] = {
    0x00040000, (u32)inst_hook4p1, (u32)inst_hook4p2, (u32)inst_hook4p3, (u32)inst_hook4p4,
};

const char inst_hook4p4[] = "4p_4";

const char inst_hook4p3[] = "4p_3";

const char inst_hook4p2[] = "4p_2";

const char inst_hook4p1[] = "4p_1";

extern const u32 inst_hookNamesNone[];
const void *const inst_hooks4p[] = { NULL, inst_hookNamesNone };

const u32 inst_hookNamesNone[] = { 0 };

extern const char inst_hook2vs2a[];
extern const char inst_hook2vs2b[];
extern const char inst_hook2vs2c[];
extern const char inst_hook2vs2d[];
const u32 inst_hookNames2vs2[] = {
    0x00040000, (u32)inst_hook2vs2a, (u32)inst_hook2vs2b, (u32)inst_hook2vs2c, (u32)inst_hook2vs2d,
};

const char inst_hook2vs2d[] = "2vs2_4";

const char inst_hook2vs2c[] = "2vs2_3";

const char inst_hook2vs2b[] = "2vs2_2";

const char inst_hook2vs2a[] = "2vs2_1";

const void *const inst_hooks2vs2[] = { NULL, inst_hookNamesNone };

extern const char inst_hook3vs1a[];
extern const char inst_hook3vs1b[];
extern const char inst_hook3vs1c[];
extern const char inst_hook3vs1d[];
const u32 inst_hookNames3vs1[] = {
    0x00040000, (u32)inst_hook3vs1a, (u32)inst_hook3vs1b, (u32)inst_hook3vs1c, (u32)inst_hook3vs1d,
};

const char inst_hook3vs1d[] = "3vs1_4";

const char inst_hook3vs1c[] = "3vs1_3";

const char inst_hook3vs1b[] = "3vs1_2";

const char inst_hook3vs1a[] = "3vs1_1";

const void *const inst_hooks3vs1[] = { NULL, inst_hookNamesNone };

extern const char inst_hookBattle1[];
extern const char inst_hookBattle2[];
extern const char inst_hookBattle3[];
extern const char inst_hookBattle4[];
const u32 inst_hookNamesBattle[] = {
    0x00040000, (u32)inst_hookBattle1, (u32)inst_hookBattle2, (u32)inst_hookBattle3, (u32)inst_hookBattle4,
};

const char inst_hookBattle4[] = "battle4";

const char inst_hookBattle3[] = "battle3";

const char inst_hookBattle2[] = "battle2";

const char inst_hookBattle1[] = "battle1";

const void *const inst_hooksBattle[] = { NULL, inst_hookNamesNone };

extern const char inst_hookDuel1[];
extern const char inst_hookDuel2[];
const u32 inst_hookNamesDuel[] = { 0x00020000, (u32)inst_hookDuel1, (u32)inst_hookDuel2 };

const char inst_hookDuel2[] = "duel2";

const char inst_hookDuel1[] = "duel1";

const void *const inst_hooksDuel[] = { NULL, inst_hookNamesNone };

extern const char inst_hookItemChara[];
const u32 inst_hookNamesItemChara[] = { 0x00010000, (u32)inst_hookItemChara };

const char inst_hookItemChara[] = "item_chara";

extern const char inst_hookItem1[];
extern const char inst_hookItem2[];
extern const char inst_hookItem3[];
extern const char inst_hookItem4[];
extern const char inst_hookItem5[];
const u32 inst_hookNamesItems[] = {
    0x00050000, (u32)inst_hookItem1, (u32)inst_hookItem2, (u32)inst_hookItem3, (u32)inst_hookItem4,
    (u32)inst_hookItem5,
};

const char inst_hookItem5[] = "item5";

const char inst_hookItem4[] = "item4";

const char inst_hookItem3[] = "item3";

const char inst_hookItem2[] = "item2";

const char inst_hookItem1[] = "item1";

extern const char inst_hookOmake1[];
const u32 inst_hookNamesOmake[] = { 0x00010000, (u32)inst_hookOmake1 };

const char inst_hookOmake1[] = "omake1";

const void *const inst_hooksOmake[] = { NULL, inst_hookNamesNone };

extern const char inst_hookLast1[];
const u32 inst_hookNamesLast[] = { 0x00010000, (u32)inst_hookLast1 };

const char inst_hookLast1[] = "last1";

const void *const inst_hooksLast[] = { NULL, inst_hookNamesNone };

const InstSceneFiles inst_sceneFiles[] = {
    { 16, 24 },
    { 17, 25 },
    { 18, 26 },
    { 19, 27 },
    { 20, 28 },
    { 21, 29 },
    { 21, 29 },
    { 23, 31 },
    { 22, 30 },
};

const s32 inst_frameFiles[] = { 0x170020, 0x170021, 0x170022, 0x170023, 0x170024, 0x170025, 0x170025, 0x170027, 0x170026 };

const char inst_screenNodeName[] = "gamen";

const char inst_frameNodeName[] = "frame";

InstScaleNode *Hu3DModelObjGroupGet(s16, char *);
extern const char inst_screenNodeName[];
extern const char inst_frameNodeName[];

// Bounce the screen and frame larger.
void inst_ScenePop(omObjData *obj) {
    InstScaleNode *nodes[2];
    f32 scale;
    s32 i;
    s32 j;

    nodes[0] = Hu3DModelObjGroupGet(obj->model[1], inst_screenNodeName);
    nodes[1] = Hu3DModelObjGroupGet(obj->model[2], inst_frameNodeName);
    if (nodes[0] == (InstScaleNode *)-1 || nodes[1] == (InstScaleNode *)-1) {
        osSyncPrintf("ERROR\n");
    }
    for (i = 0; i < 5; i++) {
        scale = sindf(i * 18.0f) * 0.5f;
        for (j = 0; j < 2; j++) {
            nodes[j]->x = scale + 1.0f;
            nodes[j]->y = scale + 1.0f;
            nodes[j]->z = scale + 1.0f;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 5; i++) {
        scale = cosdf(i * 18.0f) * 0.5f;
        if (scale < 0.3f) {
            scale = 0.3f;
        }
        for (j = 0; j < 2; j++) {
            nodes[j]->x = scale + 1.0f;
            nodes[j]->y = scale + 1.0f;
            nodes[j]->z = scale + 1.0f;
        }
        HuPrcVSleep();
    }
    for (j = 0; j < 2; j++) {
        nodes[j]->x = 1.3f;
        nodes[j]->y = 1.3f;
        nodes[j]->z = 1.3f;
    }
    inst_sceneFunc = inst_SceneIdle;
}

// Do nothing.
void inst_SceneIdle(void) {
}

void inst_IconsReturnStart(void);
void inst_SceneTurnBack(omObjData *obj);

// Returns 1 when the scene model's animation has ended.
s32 inst_SceneAnimDoneCheck(void) {
    f32 frame;
    s16 model = inst_scene.obj->model[0];

    frame = HmfModelData[model].unk40;
    if (frame >= D_800CCF58_main[HmfModelData[model].unk02].unk02) {
        return 1;
    }
    return 0;
}

// Play the scene model's animation from the start.
void inst_SceneAnimRestart(void) {
    Hu3DMotionTimeSet(inst_scene.obj->model[0], 0.0f);
    Hu3DMotionAttrChange(inst_scene.obj->model[0], 1, 0);
}

// Free the preview picture data.
void inst_SceneDestroy(void) {
    DataClose(inst_previewHeader);
    DataClose(inst_previewImage);
    DataClose(inst_previewAlpha);
}

// Start turning the screen back.
void inst_SceneReturnStart(void) {
    omObjData *obj = inst_scene.obj;

    Hu3DMotionAttrChange(obj->model[3], 1, 0);
    Hu3DMotionAttrChange(obj->model[3], 4, 4);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    inst_IconsReturnStart();
    inst_scene.func = inst_SceneTurnBack;
}

extern s32 inst_turnBackFrame;

// Tilt the screen and frame back.
void inst_SceneTurnBack(omObjData *obj) {
    f32 len = D_800CCF58_main[HmfModelData[obj->model[3]].unk02].unk02 - 25.0f;
    f32 angle = inst_cameraPitch - inst_turnBackFrame / len * inst_cameraPitch;

    HmfModelData[obj->model[1]].rot.x = angle - 90.0f;
    HmfModelData[obj->model[2]].rot.x = angle;
    inst_turnBackFrame++;
    if (inst_turnBackFrame == len) {
        inst_sceneFunc = (void *)inst_ScenePop;
        inst_turnBackFrame = 0;
    }
}

// Returns 1 when the scene model's animation is at its first frame.
s32 inst_SceneAnimAtStartCheck(void) {
    if (HmfModelData[inst_scene.obj->model[0]].unk40 == 0.0f) {
        return 1;
    }
    return 0;
}

// Run the scene model's animation again.
void inst_SceneAnimResume(void) {
    omObjData *obj = inst_scene.obj;

    Hu3DMotionAttrChange(obj->model[0], 1, 0);
    Hu3DModelAttrChange(obj->model[0], 4, 0);
    Hu3DMotionAttrChange(obj->model[0], 4, 4);
}

// Put the scene straight into its finished state.
void inst_SceneSkipIntro(omObjData *obj) {
    InstScaleNode *nodes[2];
    f32 end;
    s32 i;

    end = D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02;
    Hu3DMotionAttrChange(obj->model[0], 1, 0);
    Hu3DModelAttrChange(obj->model[0], 4, 0);
    Hu3DMotionTimeSet(obj->model[0], end);
    HmfModelData[obj->model[1]].rot.x = inst_cameraPitch - 90.0f;
    HmfModelData[obj->model[2]].rot.x = inst_cameraPitch;
    for (i = 0; i < 3; i++) {
        Hu3DModelScaleSet(obj->model[i + 1], 0.6f, 0.6f, 0.6f);
        Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
    }
    nodes[0] = Hu3DModelObjGroupGet(obj->model[1], inst_screenNodeName);
    nodes[1] = Hu3DModelObjGroupGet(obj->model[2], inst_frameNodeName);
    for (i = 0; i < 2; i++) {
        nodes[i]->x = 1.3f;
        nodes[i]->y = 1.3f;
        nodes[i]->z = 1.3f;
    }
    inst_sceneFunc = inst_SceneIdle;
}
