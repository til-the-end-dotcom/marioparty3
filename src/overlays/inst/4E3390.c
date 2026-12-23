#include "common.h"
extern s8 inst_turnStart;
extern s8 inst_turnDone;
extern s8 inst_titleStart;
typedef struct {
    /* 0x00 */ s16 window;
    /* 0x02 */ s16 rulesSprites[3];
    /* 0x08 */ s16 practiceSprites[2];
    /* 0x0C */ s16 pageMark;
} InstWindowInfo;

extern InstWindowInfo inst_window;
extern s8 inst_skipIntro;
extern s32 inst_windowOpen;
extern void (*inst_iconsFunc)();
void inst_IconsStartTurn(omObjData *obj);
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

typedef struct InstModelGroup {
    /* 0x00 */ s16 *playerHooks;
    /* 0x04 */ s16 *itemHooks;
} InstModelGroup;

extern s8 inst_minigameType;
extern InstModelGroup inst_hookLists[];

extern omObjData *inst_iconsObj;
extern s16 inst_charIconModels[];
extern s8 inst_playerOrder[];
extern s8 inst_itemChoices[];
extern u8 inst_playerPanelNo[];
extern s32 inst_panelFiles[];
extern s32 inst_charNodeNames[];
extern s32 inst_panelNodeNames[];
extern const s32 inst_charIconFiles[];
extern const s32 inst_itemIconFiles[];
void inst_ChooseIconPanels(void);
u16 ModelRead2(s32, s32);
void Hu3DModelObjReplace(s16, s32, s16, s32);
void inst_IconsFollow(omObjData *);

// Process: create the character and item icons for the scene and run their function.
void inst_IconsProc(void) {
    omObjData *obj;
    s16 *count;
    s32 i;
    s32 player;

    obj = omAddObj(0x15, 0x1E, 1, -1, NULL);
    inst_iconsObj = obj;
    inst_ChooseIconPanels();
    count = inst_hookLists[inst_minigameType].playerHooks;
    for (i = 0; i < *count; i++) {
        obj->model[i + 1] = ModelRead2(inst_panelFiles[inst_playerPanelNo[i]], 0x1AB9);
    }
    obj->model[5] = ModelRead2(0x170036, 0x16B9);
    for (i = 1; i < *count; i++) {
        obj->model[i + 5] = Hu3DModelLink(obj->model[5]);
    }
    for (i = 0; i < *count; i++) {
        player = inst_playerOrder[i];
        inst_charIconModels[i] = ModelRead2(inst_charIconFiles[GwPlayer[player].chr], 0x1AB9);
        Hu3DModelObjReplace(inst_charIconModels[i], inst_charNodeNames[GwPlayer[player].chr], obj->model[i + 1], inst_panelNodeNames[inst_playerPanelNo[i]]);
        Hu3DModelAttrChange(inst_charIconModels[i], 4, 4);
        Hu3DMotionTimeSet(obj->model[i + 1], 0.0f);
        Hu3DMotionAttrChange(obj->model[i + 1], 2, 0);
    }
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    for (i = 0; i < *count; i++) {
        Hu3DModelPosSet(obj->model[i + 1], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[i + 1], 0.5f, 0.5f, 0.5f);
        Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
        Hu3DMotionAttrChange(obj->model[i + 1], 1, 1);
        Hu3DModelPosSet(obj->model[i + 5], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[i + 5], 0.5f, 0.5f, 0.5f);
        Hu3DModelAttrChange(obj->model[i + 5], 4, 4);
        Hu3DMotionAttrChange(obj->model[i + 5], 1, 1);
    }
    count = inst_hookLists[inst_minigameType].itemHooks;
    for (i = 0; i < *count; i++) {
        obj->model[i + 10] = ModelRead2(inst_itemIconFiles[inst_itemChoices[i]], 0x1AB9);
    }
    if (*count > 0) {
        obj->model[15] = ModelRead2(0x170037, 0x16B9);
        for (i = 1; i < *count; i++) {
            obj->model[i + 15] = Hu3DModelLink(obj->model[15]);
        }
    }
    for (i = 0; i < *count; i++) {
        Hu3DModelPosSet(obj->model[i + 10], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[i + 10], 0.5f, 0.5f, 0.5f);
        Hu3DModelAttrChange(obj->model[i + 10], 4, 0);
        Hu3DMotionAttrChange(obj->model[i + 10], 1, 1);
        Hu3DModelPosSet(obj->model[i + 15], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[i + 15], 0.5f, 0.5f, 0.5f);
        Hu3DModelAttrChange(obj->model[i + 15], 4, 4);
        Hu3DMotionAttrChange(obj->model[i + 15], 1, 1);
    }
    inst_iconsFunc = (void *)inst_IconsFollow;
    while (TRUE) {
        inst_iconsFunc(obj);
        HuPrcVSleep();
    }
}

typedef struct InstNameList {
    /* 0x00 */ s16 count;
    /* 0x04 */ char *names[1];
} InstNameList;

extern s32 inst_iconsReturning;
extern f32 inst_hookMtx[16];
extern omObjData *inst_scene;
void Hu3DMotionObjMtxGet(s16, s16, char *, f32 *);
s32 inst_SceneAnimDoneCheck(void);
void inst_IconsWaitTurn(void);
void inst_IconsIdle(void);
void inst_IconsSkipTurn(omObjData *);

// Keep the icons on their hooks in the scene model until its animation ends.
void inst_IconsFollow(omObjData *obj) {
    omObjData *scene = inst_scene;
    HmfModel *model;
    f32 last = Hu3DMotionData[HmfModelData[scene->model[0]].motionNo].unk02;
    f32 frame = HmfModelData[scene->model[0]].motionTime;
    InstNameList *list;
    s8 i;

    list = (InstNameList *)inst_hookLists[inst_minigameType].playerHooks;
    for (i = 0; i < list->count; i++) {
        model = &HmfModelData[obj->model[i + 1]];
        Hu3DMotionObjMtxGet(scene->model[0], frame, list->names[i], model->mtx);
    }
    list = (InstNameList *)inst_hookLists[inst_minigameType].itemHooks;
    for (i = 0; i < list->count; i++) {
        model = &HmfModelData[obj->model[i + 10]];
        Hu3DMotionObjMtxGet(scene->model[0], frame, list->names[i], model->mtx);
    }
    if (inst_SceneAnimDoneCheck() == 1) {
        list = (InstNameList *)inst_hookLists[inst_minigameType].playerHooks;
        for (i = 0; i < list->count; i++) {
            Hu3DMotionTimeSet(obj->model[i + 1], 0.0f);
            Hu3DMotionAttrChange(obj->model[i + 1], 1, 0);
            HmfModelData[obj->model[i + 1]].rot.x = 0.0f;
            Hu3DMotionObjMtxGet(scene->model[0], last, list->names[i], inst_hookMtx);
            Hu3DModelPosSet(obj->model[i + 5], inst_hookMtx[12] * 0.5f, inst_hookMtx[13] * 0.5f, inst_hookMtx[14] * 0.5f);
        }
        list = (InstNameList *)inst_hookLists[inst_minigameType].itemHooks;
        for (i = 0; i < list->count; i++) {
            Hu3DMotionTimeSet(obj->model[i + 10], 0.0f);
            Hu3DMotionAttrChange(obj->model[i + 10], 1, 0);
            HmfModelData[obj->model[i + 10]].rot.x = 0.0f;
            Hu3DMotionObjMtxGet(scene->model[0], last, list->names[i], inst_hookMtx);
            Hu3DModelPosSet(obj->model[i + 15], inst_hookMtx[12] * 0.5f, inst_hookMtx[13] * 0.5f, inst_hookMtx[14] * 0.5f);
        }
        if (inst_iconsReturning == 0) {
            if (inst_skipIntro == 0) {
                inst_iconsFunc = inst_IconsWaitTurn;
            } else {
                inst_iconsFunc = inst_IconsSkipTurn;
            }
        } else {
            inst_iconsFunc = inst_IconsIdle;
        }
    }
}

// Wait for the turn to start.
void inst_IconsWaitTurn(void) {
    if (inst_turnStart == 1) {
        inst_iconsFunc = (void *)inst_IconsStartTurn;
    }
}

void inst_IconsTurn(omObjData *obj);

// Start the icons' shadows animating.
void inst_IconsStartTurn(omObjData *obj) {
    s16 *count;
    s32 i;

    count = inst_hookLists[inst_minigameType].playerHooks;
    for (i = 0; i < *count; i++) {
        Hu3DModelAttrChange(obj->model[i + 5], 4, 0);
        Hu3DMotionTimeSet(obj->model[i + 5], 0);
        Hu3DMotionAttrChange(obj->model[i + 5], 1, 0);
    }
    count = inst_hookLists[inst_minigameType].itemHooks;
    for (i = 0; i < *count; i++) {
        Hu3DModelAttrChange(obj->model[i + 15], 4, 0);
        Hu3DMotionTimeSet(obj->model[i + 15], 0);
        Hu3DMotionAttrChange(obj->model[i + 15], 1, 0);
    }
    inst_iconsFunc = (void *)inst_IconsTurn;
}

void inst_IconsIdle(void);
extern f32 inst_cameraPitch;
extern s32 inst_iconTurnFrame;
void HuMtxRotXF(f32 *, f32);
void Hu3DMtxCopy(f32 *, f32 *);
void Hu3DMtxCat(f32 *, f32 *, f32 *);

// Tilt the icons along with the screen.
void inst_IconsTurn(omObjData *obj) {
    f32 rot[16];
    f32 tmp[16];
    f32 len;
    s16 *count;
    s8 i;

    len = Hu3DMotionData[HmfModelData[obj->model[5]].motionNo].unk02 - 20.0f;
    count = inst_hookLists[inst_minigameType].playerHooks;
    for (i = 0; i < *count; i++) {
        HuMtxRotXF(rot, 1.0f / len * inst_cameraPitch);
        Hu3DMtxCopy(tmp, HmfModelData[obj->model[i + 1]].mtx);
        Hu3DMtxCat(rot, tmp, HmfModelData[obj->model[i + 1]].mtx);
    }
    count = inst_hookLists[inst_minigameType].itemHooks;
    for (i = 0; i < *count; i++) {
        HuMtxRotXF(rot, 1.0f / len * inst_cameraPitch);
        Hu3DMtxCopy(tmp, HmfModelData[obj->model[i + 10]].mtx);
        Hu3DMtxCat(rot, tmp, HmfModelData[obj->model[i + 10]].mtx);
    }
    inst_iconTurnFrame++;
    if (len <= inst_iconTurnFrame) {
        inst_iconsFunc = (void *)inst_IconsIdle;
        inst_turnDone = 1;
        inst_iconTurnFrame = 0;
    }
}

// Do nothing.
void inst_IconsIdle(void) {
}

const s32 inst_charIconFiles[] = { 0x17002E, 0x17002F, 0x170030, 0x170031, 0x170032, 0x170033, 0x170034, 0x170035 };

const s32 inst_itemIconFiles[] = {
    0x170038, 0x170039, 0x17003A, 0x17003B, 0x17003C, 0x17003D, 0x17003E, 0x17003F, 0x170040, 0x170041,
    0x170042, 0x170045, 0x170044, 0x170043, 0x170046,
};

const char inst_nodeGrid13[] = "y002_13-grid1";

const char inst_nodeGrid12[] = "y002_12-grid1";

const char inst_nodeGrid11[] = "y002_11-grid1";

const char inst_nodeGrid10[] = "y002_10-grid1";

const char inst_nodeGrid09[] = "y002_09-grid1";

const char inst_nodeGrid08[] = "y002_08-grid1";

const char inst_nodeGrid07[] = "y002_07-grid1";

const char inst_nodeGrid06[] = "y002_06-grid1";

const char inst_nodeHookLast[] = "hook_last";

const char inst_nodeHookGreen[] = "hook_midori";

const char inst_nodeHookRed[] = "hook_aka";

const char inst_nodeHookBlue[] = "hook_ao";

extern u8 mgPlayerTeamTbl[];

// Pick the panel behind each player's icon.
void inst_ChooseIconPanels(void) {
    s32 i;

    switch (inst_minigameType) {
        case 0:
        case 1:
        case 2:
            for (i = 0; i < 4; i++) {
                if (mgPlayerTeamTbl[inst_playerOrder[i]] == 0) {
                    inst_playerPanelNo[i] = 0;
                } else {
                    inst_playerPanelNo[i] = 1;
                }
            }
            break;
        case 3:
        case 4:
        case 5:
        case 7:
            inst_playerPanelNo[0] = 2;
            inst_playerPanelNo[1] = 2;
            inst_playerPanelNo[2] = 2;
            inst_playerPanelNo[3] = 2;
            break;
        case 8:
            inst_playerPanelNo[0] = 3;
            inst_playerPanelNo[1] = 3;
            inst_playerPanelNo[2] = 3;
            inst_playerPanelNo[3] = 3;
            break;
        case 6:
            break;
    }
}

// Tell the scene to start turning.
void inst_SetTurnStart(void) {
    inst_turnStart = 1;
}

// Returns 1 once the turn may start.
s8 inst_TurnStartCheck(void) {
    return inst_turnStart;
}

// Returns 1 once the icons have finished turning.
s8 inst_TurnDoneCheck(void) {
    return inst_turnDone;
}

extern omObjData *inst_iconsObj;
extern s32 inst_iconsReturning;
void inst_IconsTurnBack(omObjData *obj);

// Start turning the icons back.
void inst_IconsReturnStart(void) {
    omObjData *obj = inst_iconsObj;
    s16 *count;
    s8 i;

    inst_iconsReturning = 1;
    count = inst_hookLists[inst_minigameType].playerHooks;
    for (i = 0; i < *count; i++) {
        Hu3DMotionAttrChange(obj->model[i + 5], 1, 0);
        Hu3DMotionAttrChange(obj->model[i + 5], 4, 4);
        Hu3DModelAttrChange(obj->model[i + 5], 4, 0);
    }
    count = inst_hookLists[inst_minigameType].itemHooks;
    for (i = 0; i < *count; i++) {
        Hu3DMotionAttrChange(obj->model[i + 15], 1, 0);
        Hu3DMotionAttrChange(obj->model[i + 15], 4, 4);
        Hu3DModelAttrChange(obj->model[i + 15], 4, 0);
    }
    inst_iconsFunc = (void *)inst_IconsTurnBack;
}

extern s32 inst_iconBackFrame;
void inst_SceneAnimResume(void);
void inst_IconsFollow(omObjData *);

// Tilt the icons back, then hide their shadows.
void inst_IconsTurnBack(omObjData *obj) {
    f32 rot[16];
    f32 tmp[16];
    f32 len;
    s16 *count;
    s8 i;

    len = Hu3DMotionData[HmfModelData[obj->model[5]].motionNo].unk02 - 20.0f;
    count = inst_hookLists[inst_minigameType].playerHooks;
    for (i = 0; i < *count; i++) {
        HuMtxRotXF(rot, 1.0f / len * inst_cameraPitch);
        Hu3DMtxCopy(tmp, HmfModelData[obj->model[i + 1]].mtx);
        Hu3DMtxCat(rot, tmp, HmfModelData[obj->model[i + 1]].mtx);
    }
    count = inst_hookLists[inst_minigameType].itemHooks;
    for (i = 0; i < *count; i++) {
        HuMtxRotXF(rot, 1.0f / len * inst_cameraPitch);
        Hu3DMtxCopy(tmp, HmfModelData[obj->model[i + 10]].mtx);
        Hu3DMtxCat(rot, tmp, HmfModelData[obj->model[i + 10]].mtx);
    }
    inst_iconBackFrame++;
    if (inst_iconBackFrame == len) {
        count = inst_hookLists[inst_minigameType].playerHooks;
        for (i = 0; i < *count; i++) {
            Hu3DModelAttrChange(obj->model[i + 5], 4, 4);
        }
        count = inst_hookLists[inst_minigameType].itemHooks;
        for (i = 0; i < *count; i++) {
            Hu3DModelAttrChange(obj->model[i + 15], 4, 4);
        }
        inst_SceneAnimResume();
        inst_iconsFunc = (void *)inst_IconsFollow;
        inst_iconBackFrame = 0;
    }
}

// Put the icons straight into their finished state.
void inst_IconsSkipTurn(omObjData *obj) {
    f32 rot[16];
    f32 tmp[16];
    f32 len;
    s16 *count;
    s32 i;

    len = Hu3DMotionData[HmfModelData[obj->model[5]].motionNo].unk02;
    count = inst_hookLists[inst_minigameType].playerHooks;
    for (i = 0; i < *count; i++) {
        Hu3DModelAttrChange(obj->model[i + 5], 4, 0);
        Hu3DMotionTimeSet(obj->model[i + 5], len);
        Hu3DMotionAttrChange(obj->model[i + 5], 1, 0);
    }
    count = inst_hookLists[inst_minigameType].itemHooks;
    len = Hu3DMotionData[HmfModelData[obj->model[15]].motionNo].unk02;
    for (i = 0; i < *count; i++) {
        Hu3DModelAttrChange(obj->model[i + 15], 4, 0);
        Hu3DMotionTimeSet(obj->model[i + 15], len);
        Hu3DMotionAttrChange(obj->model[i + 15], 1, 0);
    }
    count = inst_hookLists[inst_minigameType].playerHooks;
    for (i = 0; i < *count; i++) {
        HuMtxRotXF(rot, inst_cameraPitch);
        Hu3DMtxCopy(tmp, HmfModelData[obj->model[i + 1]].mtx);
        Hu3DMtxCat(rot, tmp, HmfModelData[obj->model[i + 1]].mtx);
    }
    count = inst_hookLists[inst_minigameType].itemHooks;
    for (i = 0; i < *count; i++) {
        HuMtxRotXF(rot, inst_cameraPitch);
        Hu3DMtxCopy(tmp, HmfModelData[obj->model[i + 10]].mtx);
        Hu3DMtxCat(rot, tmp, HmfModelData[obj->model[i + 10]].mtx);
    }
    inst_iconsFunc = (void *)inst_IconsIdle;
}
