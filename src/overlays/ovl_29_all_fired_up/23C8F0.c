#include "common.h"
#include "allFiredUp.h"

extern f32 D_800EB76C_minigame;
extern s8 allFiredUp_Phase;
extern f32 allFiredUp_RingRadius;
extern s8 allFiredUp_Formation;
extern s16 allFiredUp_PhaseTimer;
extern s8 allFiredUp_ReverseF;

typedef struct AllFiredUpData {
    /* 0x00 */ char unk00[0x3C];
    /* 0x3C */ f32 angle;
} AllFiredUpData;
u16 MgFlowTimeGet(void);
void MgPlayerMotionSet(omObjData *, u16);
void MgPlayerMotionUpdate(omObjData *);
void HuMtxRotXYZF(f32 *, f32, f32, f32);

typedef struct AllFiredUpWork {
    /* 0x00 */ s8 index;
    /* 0x01 */ char unk01[0x1F];
    /* 0x20 */ Vec pos;
} AllFiredUpWork;
extern s8 allFiredUp_FireballCount;
extern omObjData *allFiredUp_Fireballs[];

typedef struct MinigameSetupInfo {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ char unk_07;
    /* 0x08 */ s32 unk_08[4];
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ s16 unk_22;
    /* 0x24 */ s16 unk_24;
} MinigameSetupInfo;
extern s16 D_800EB932_minigame;

typedef struct AllFiredUpPlayerData {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 unk38;
    /* 0x3C */ char unk3C[0x1D];
    /* 0x59 */ s8 player;
} AllFiredUpPlayerData;
extern s16 allFiredUp_KnockOutTime[];
extern omObjData *D_800EC598_minigame[];

extern s8 allFiredUp_Formation;

typedef struct AllFiredUpFacing {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ f32 rotY;
} AllFiredUpFacing;
typedef struct AllFiredUpPlayerView {
    /* 0x000 */ char unk00[0x158];
    /* 0x158 */ AllFiredUpFacing *facing;
} AllFiredUpPlayerView;
extern s8 allFiredUp_ReverseF;

typedef struct AllFiredUpFlame {
    /* 0x00 */ s8 index;
    /* 0x04 */ f32 fallSpeed;
    /* 0x08 */ f32 shadowScale;
    /* 0x0C */ f32 angle;
    /* 0x10 */ f32 archAngle;
    /* 0x14 */ f32 radius;
    /* 0x18 */ f32 speedRate;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ char unk1E[0x1A];
    /* 0x38 */ u8 landed;
} AllFiredUpFlame; // sizeof 0x3C

void allFiredUp_FireballDrop(omObjData *);
void allFiredUp_PhaseUpdate(void);
void allFiredUp_FireballWander(omObjData *);
void allFiredUp_FireballGather(omObjData *);
void allFiredUp_FireballSpread(omObjData *);
void allFiredUp_FireballFormationMove(omObjData *);
void allFiredUp_FireballHitCheck(omObjData *);
u8 MgFlowStateGet(void);

void allFiredUp_FireballUpdate(omObjData *);
extern s32 allFiredUp_FireballNo;

void allFiredUp_FireballAdd(void);
void allFiredUp_FireballPosSave(void);
void allFiredUp_FormationSet(void);
extern s8 allFiredUp_RingFullF;
extern s8 allFiredUp_FormationOrders[][6];
extern s8 allFiredUp_FormationStep;
extern s8 allFiredUp_FormationOrderNo;

void Hu3DGridHitListInit(void *, s32);
void MgStageObjSet(u16);
void func_800E1804_minigame(void);
void MgFlowInit(void *);
void allFiredUp_FlowDataInit(MinigameSetupInfo *);
void allFiredUp_CameraSet(void);
void allFiredUp_GameUpdate(void);
void allFiredUp_FireballStartsSet(void);
void allFiredUp_FireballInit(omObjData *);
void allFiredUp_PlayerInit(omObjData *);
void allFiredUp_StageCreate(omObjData *);
extern u16 D_800EBE28_minigame;
extern u8 D_800EBEB0_minigame[];
extern s16 D_800EC1B8_minigame;
extern omObjData *D_800EC1C0_minigame[];
extern u16 D_800EC280_minigame;
extern MinigameSetupInfo allFiredUp_FlowData;
extern s16 allFiredUp_HitFxModels[];
extern u8 allFiredUp_StartOrderNo;
extern s8 allFiredUp_FormationOrderNo;

#define AFU_ABS(x) ((0.0f < (x)) ? (x) : 0.0f - (x))

// Entry point: set up the stage, four players and 21 fireballs.
void allFiredUp_OvlEntry(void) {
    omObjData *obj;
    s32 i;

    Hu3DAnimInit(32);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 0x40);
    HmfSprInit(0x40);
    omInitObjMan(32, 0);
    i = 0;
    omSysObjInit();
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    func_800E1804_minigame();
    allFiredUp_CameraSet();
    allFiredUp_FlowDataInit(&allFiredUp_FlowData);
    MgFlowInit(&allFiredUp_FlowData);
    HmfLightColorSet(1, 0x40, 0x40, 0x40);
    HmfLightDirSet(1, 0.0f, 0.0f, 100.0f);
    omSetStatBit(omAddObj(0, 0, 0, -1, (void (*)(omObjData *))allFiredUp_GameUpdate), 0xA0);
    MgStageObjSet(D_800EBE28_minigame);
    omSetStatBit(D_800EC1C0_minigame[D_800EBE28_minigame++] = omAddObj(0, 1, 0, -1, allFiredUp_StageCreate), 0xA0);
    allFiredUp_StartOrderNo = ((u8)rand8() * 24) >> 8;
    for (; i < 4; i++) {
        obj = omAddObj(1, 2, 60, -1, allFiredUp_PlayerInit);
        D_800EC598_minigame[D_800EC280_minigame++] = obj;
    }
    for (i = 0; i < 4; i++) {
        allFiredUp_HitFxModels[i] = ModelRead3(0x4A0003, 0x819);
        Hu3DModelAttrChange(allFiredUp_HitFxModels[i], 4, 4);
    }
    i = 0;
    allFiredUp_FireballStartsSet();
    allFiredUp_FormationOrderNo = ((u8)rand8() * 6) >> 8;
    for (; i < 21; i++) {
        allFiredUp_Fireballs[i] = omAddObj(1, 2, 0, -1, allFiredUp_FireballInit);
    }
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    WipeCreateIn(0xFF, 16);
}

// Fill the game flow data: type 0, a clock counting down 30 seconds.
void allFiredUp_FlowDataInit(MinigameSetupInfo *info) {
    s32 i;

    D_800EB932_minigame = 15;
    info->unk_00 = 0; // type: which start and finish messages
    info->unk_01 = 5;
    info->unk_02 = 1; // timerMode: counts down
    info->unk_03 = 2; // timeDisplay: seconds
    info->unk_04 = 0;
    info->unk_05 = 0;
    info->unk_06 = 9; // resultType
    info->unk_1C = 90; // openDelay
    info->unk_1E = 1800; // timer
    info->unk_20 = -1; // timeLimit: off
    info->unk_22 = 75; // finishDelay
    info->unk_24 = 150; // closeDelay
    for (i = 0; i < 4; i++) {
        info->unk_08[i] = 0;
        info->unk_18[i] = 0xFF;
    }
}

// Look down on the arena from above.
void allFiredUp_CameraSet(void) {
    f32 temp_f20;
    s16 temp_v0;
    u8 temp_s1;

    Center.x = 0.0f;
    Center.y = 820.0f;
    Center.z = 650.0f;
    CRot.x = -45.0f;
    temp_f20 = Center.x;
    CRot.z = temp_f20;
    CRot.y = temp_f20;
    CZoom = 2100.0f;
    omCameraInit(1U);
    temp_v0 = omCameraViewAdd();
    temp_s1 = temp_v0 & 0xFF;
    ScissorSet(temp_s1, temp_f20, temp_f20, 320.0f, 240.0f);
    ViewportSet(temp_s1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(temp_v0, 30.0f, 80.0f, 8000.0f);
}

extern s32 allFiredUp_ExitTimer;
extern s8 allFiredUp_QuitF;
extern s16 D_800EB930_minigame;
extern u8 D_800D6A90_main;
extern u16 D_800A1906_main;
void HuAudFXStopAll(void);
void func_800E1840_minigame(void);
void MgFlowStateSet(s32);
u8 MgFlowUpdate(void);

// Handle quitting from the pause menu and leave the overlay when the game flow ends.
void allFiredUp_GameUpdate(void) {
    if (omPauseChk() + D_800D6A90_main == 0) {
        if (allFiredUp_QuitF == 0 && D_800D530C_main == 1) {
            HuAudFXStopAll();
            if (!(D_800A1906_main & 4)) {
                HuAudSeqFadeOut(30);
            } else {
                HuAudSeqStop();
            }
            MgFlowStateSet(5);
            allFiredUp_QuitF = 1;
        }
        func_800E1840_minigame();
        switch (MgFlowUpdate()) {
            case 0:
                D_800EB930_minigame = 0x35;
                break;
            case 5:
                if (allFiredUp_ExitTimer == 0) {
                    WipeCreateOut(0, 20);
                } else if (WipeStatGet() == 0 && !(D_800A1906_main & 4)) {
                    omOvlReturnEx(1);
                }
                allFiredUp_ExitTimer++;
                break;
            case 1:
                break;
            case 2:
                break;
            case 3:
                break;
            case 4:
                break;
        }
    }
}

extern Vec allFiredUp_FireballStarts[21];

// Where the first 15 fireballs drop: the center and two rings, at random heights.
void allFiredUp_FireballStartsSet(void) {
    s32 i;

    for (i = 0; i < 15; i++) {
        allFiredUp_FireballStarts[i].y = (u8)(rand8() % 200) * 3 + 1200.0f;
    }
    allFiredUp_FireballStarts[0].x = allFiredUp_FireballStarts[0].z = 0.0f;
    allFiredUp_FireballStarts[1].x = sindf(0.0f) * 80.0f;
    allFiredUp_FireballStarts[1].z = cosdf(0.0f) * 80.0f;
    allFiredUp_FireballStarts[2].x = sindf(60.0f) * 80.0f;
    allFiredUp_FireballStarts[2].z = cosdf(60.0f) * 80.0f;
    allFiredUp_FireballStarts[3].x = sindf(120.0f) * 80.0f;
    allFiredUp_FireballStarts[3].z = cosdf(120.0f) * 80.0f;
    allFiredUp_FireballStarts[4].x = sindf(180.0f) * 80.0f;
    allFiredUp_FireballStarts[4].z = cosdf(180.0f) * 80.0f;
    allFiredUp_FireballStarts[5].x = sindf(240.0f) * 80.0f;
    allFiredUp_FireballStarts[5].z = cosdf(240.0f) * 80.0f;
    allFiredUp_FireballStarts[6].x = sindf(300.0f) * 80.0f;
    allFiredUp_FireballStarts[6].z = cosdf(300.0f) * 80.0f;
    allFiredUp_FireballStarts[7].x = sindf(0.0f) * 80.0f * 2.0f;
    allFiredUp_FireballStarts[7].z = cosdf(0.0f) * 80.0f * 2.0f;
    allFiredUp_FireballStarts[8].x = sindf(45.0f) * 80.0f * 2.0f;
    allFiredUp_FireballStarts[8].z = cosdf(45.0f) * 80.0f * 2.0f;
    allFiredUp_FireballStarts[9].x = sindf(90.0f) * 80.0f * 2.0f;
    allFiredUp_FireballStarts[9].z = cosdf(90.0f) * 80.0f * 2.0f;
    allFiredUp_FireballStarts[10].x = sindf(135.0f) * 80.0f * 2.0f;
    allFiredUp_FireballStarts[10].z = cosdf(135.0f) * 80.0f * 2.0f;
    allFiredUp_FireballStarts[11].x = sindf(180.0f) * 80.0f * 2.0f;
    allFiredUp_FireballStarts[11].z = cosdf(180.0f) * 80.0f * 2.0f;
    allFiredUp_FireballStarts[12].x = sindf(225.0f) * 80.0f * 2.0f;
    allFiredUp_FireballStarts[12].z = cosdf(225.0f) * 80.0f * 2.0f;
    allFiredUp_FireballStarts[13].x = sindf(270.0f) * 80.0f * 2.0f;
    allFiredUp_FireballStarts[13].z = cosdf(270.0f) * 80.0f * 2.0f;
    allFiredUp_FireballStarts[14].x = sindf(315.0f) * 80.0f * 2.0f;
    allFiredUp_FireballStarts[14].z = cosdf(315.0f) * 80.0f * 2.0f;
    for (i = 15; i < 21; i++) {
        allFiredUp_FireballStarts[i].x = allFiredUp_FireballStarts[i].y = allFiredUp_FireballStarts[i].z = 0.0f;
    }
}

// Create a fireball and its shadow. Fireballs from the 16th on start hidden.
void allFiredUp_FireballInit(omObjData *obj) {
    AllFiredUpFlame *work;
    s16 model;

    obj->func = allFiredUp_FireballUpdate;
    work = obj->data = HuMemAllocTag(sizeof(AllFiredUpFlame), 0x7918);
    memset(work, 0, sizeof(AllFiredUpFlame));
    work->index = allFiredUp_FireballNo;
    work->fallSpeed = 0.0f;
    work->shadowScale = 0.0f;
    work->unk1C = 0;
    work->angle = 0.0f;
    work->radius = 0.0f;
    work->archAngle = 0.0f;
    work->speedRate = 1.0f;
    work->landed = 0;
    obj->trans.x = allFiredUp_FireballStarts[work->index].x;
    obj->trans.y = allFiredUp_FireballStarts[work->index].y;
    obj->trans.z = allFiredUp_FireballStarts[work->index].z;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.2f;
    model = obj->model[0] = ModelRead3(0xA008A, 0xAA9);
    if (work->index == 0) {
        HmfAnimRead(HmfModelData[model].hmf, 0xA008C, "c201n_00_DEF");
    } else {
        HmfAnimLink(HmfModelData[model].hmf, 0, 0, "c201n_00_DEF");
    }
    Hu3DModelRemakeStatic(model);
    Hu3DModelDynamicFree(model);
    obj->model[1] = ModelRead3(0x4A0004, 0x2D9);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    if (work->index >= 15) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
    }
    allFiredUp_FireballNo++;
}

// Per frame: drop in, then follow the phase, and shrink away when the game ends.
void allFiredUp_FireballUpdate(omObjData *obj) {
    AllFiredUpFlame *work;

    if (omPauseChk() + D_800D6A90_main == 0) {
        work = obj->data;
        switch (MgFlowStateGet()) {
            case 0:
                allFiredUp_FireballDrop(obj);
                break;
            case 2:
                if (allFiredUp_FireballCount - 1 >= work->index) {
                    allFiredUp_FireballHitCheck(obj);
                }
                if (work->index == 0) {
                    allFiredUp_PhaseUpdate();
                }
                switch (allFiredUp_Phase) {
                    case PHASE_WANDER:
                        allFiredUp_FireballWander(obj);
                        break;
                    case PHASE_GATHER:
                        allFiredUp_FireballGather(obj);
                        break;
                    case PHASE_SPREAD:
                        allFiredUp_FireballSpread(obj);
                        break;
                    case PHASE_FORMATION:
                        allFiredUp_FireballFormationMove(obj);
                        break;
                }
                break;
            case 3:
                obj->scale.x -= 0.05f;
                if (obj->scale.x < 0.0f) {
                    obj->scale.x = 0.0f;
                }
                obj->scale.y -= 0.05f;
                if (obj->scale.y < 0.0f) {
                    obj->scale.y = 0.0f;
                }
                obj->scale.z -= 0.05f;
                if (obj->scale.z < 0.0f) {
                    obj->scale.z = 0.0f;
                }
                work->shadowScale -= 0.05f;
                if (work->shadowScale < 0.0f) {
                    work->shadowScale = 0.0f;
                }
                Hu3DModelScaleSet(obj->model[1], work->shadowScale, work->shadowScale, work->shadowScale);
                break;
        }
    }
}

// Intro: fall to the floor while the shadow grows.
void allFiredUp_FireballDrop(omObjData *obj) {
    AllFiredUpFlame *work = obj->data;

    if (work->index < 15) {
        if (MgFlowTimeGet() >= 16) {
            obj->trans.y -= work->fallSpeed + 15.0f;
            work->fallSpeed += 3.0f;
            if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
                if (work->landed == 0) {
                    if (!(work->index & 1)) {
                        HuAudFXPlay(0x441);
                    }
                    work->landed = 1;
                }
            }
            work->shadowScale += 0.05f;
            if (work->shadowScale > 1.0f) {
                work->shadowScale = 1.0f;
            }
        }
        Hu3DModelScaleSet(obj->model[1], work->shadowScale, work->shadowScale, work->shadowScale);
    }
}

// Cycle the phases: wander, gather in the middle, spread into a formation, move in it.
void allFiredUp_PhaseUpdate(void) {
    s32 i;

    switch (allFiredUp_Phase) {
        case PHASE_WANDER:
            if (allFiredUp_PhaseTimer == 0) {
                if (allFiredUp_FormationStep > 0 && allFiredUp_FireballCount < 21) {
                    allFiredUp_FireballAdd();
                    for (i = 0; i < 21; i++) {
                        ((AllFiredUpFlame *)allFiredUp_Fireballs[i]->data)->speedRate += 0.1f;
                    }
                }
                if (allFiredUp_PhaseTimer == 0) {
                    HuAudFXPlay(0x444);
                }
            }
            if (allFiredUp_PhaseTimer != 90) {
                allFiredUp_PhaseTimer++;
            } else {
                allFiredUp_Phase = PHASE_GATHER;
                allFiredUp_PhaseTimer = 0;
                allFiredUp_FireballPosSave();
            }
            break;
        case PHASE_GATHER:
            if (allFiredUp_PhaseTimer == 0) {
                HuAudFXPlay(0x443);
            }
            if (allFiredUp_PhaseTimer != 30) {
                allFiredUp_PhaseTimer++;
            } else {
                allFiredUp_Phase = PHASE_SPREAD;
                allFiredUp_PhaseTimer = 0;
                allFiredUp_FireballPosSave();
            }
            break;
        case PHASE_SPREAD:
            if (allFiredUp_PhaseTimer == 0) {
                allFiredUp_Formation = allFiredUp_FormationOrders[allFiredUp_FormationOrderNo][allFiredUp_FormationStep++];
                if (allFiredUp_FormationStep >= 7) {
                    allFiredUp_FormationStep = 0;
                }
                allFiredUp_FormationSet();
                HuAudFXPlay(0x442);
            }
            if (allFiredUp_PhaseTimer != 30) {
                allFiredUp_PhaseTimer++;
            } else {
                allFiredUp_Phase = PHASE_FORMATION;
                allFiredUp_PhaseTimer = 0;
                allFiredUp_RingRadius = 400.0f;
                allFiredUp_RingFullF = 0;
            }
            break;
        case PHASE_FORMATION:
            if (allFiredUp_PhaseTimer == 0) {
                HuAudFXPlay(0x442);
                allFiredUp_PhaseTimer++;
            } else if (allFiredUp_PhaseTimer != 150) {
                allFiredUp_PhaseTimer++;
            } else {
                allFiredUp_Phase = PHASE_WANDER;
                allFiredUp_PhaseTimer = 0;
            }
            break;
    }
}

// Bring one more fireball into play, where the first one is.
void allFiredUp_FireballAdd(void) {
    omObjData *first;
    omObjData *obj;
    AllFiredUpFlame *src;
    AllFiredUpFlame *work;

    allFiredUp_FireballCount++;
    first = allFiredUp_Fireballs[0];
    obj = allFiredUp_Fireballs[allFiredUp_FireballCount - 1];
    src = first->data;
    work = obj->data;
    obj->trans.x = first->trans.x;
    obj->trans.y = first->trans.y;
    obj->trans.z = first->trans.z;
    work->shadowScale = src->shadowScale;
    work->angle = src->angle;
    work->radius = src->radius;
    work->archAngle = src->archAngle;
    Hu3DModelAttrChange(obj->model[0], 4, 0);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], work->shadowScale, work->shadowScale, work->shadowScale);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
}

// Remember where each fireball is at the start of a phase.
void allFiredUp_FireballPosSave(void) {
    AllFiredUpWork *work;
    s32 i;

    for (i = 0; i < allFiredUp_FireballCount; i++) {
        work = allFiredUp_Fireballs[i]->data;
        work->pos.x = allFiredUp_Fireballs[i]->trans.x;
        work->pos.y = allFiredUp_Fireballs[i]->trans.y;
        work->pos.z = allFiredUp_Fireballs[i]->trans.z;
    }
}

typedef struct AllFiredUpWander {
    /* 0x00 */ s8 index;
    /* 0x01 */ char unk01[7];
    /* 0x08 */ f32 shadowScale;
    /* 0x0C */ f32 angle;
    /* 0x10 */ s32 archAngle;
    /* 0x14 */ char unk14[4];
    /* 0x18 */ f32 speedRate;
} AllFiredUpWander;

// Move in a random direction, turning back at the edge of the arena.
void allFiredUp_FireballWander(omObjData *obj) {
    AllFiredUpWander *work = obj->data;

    if (allFiredUp_FireballCount >= work->index) {
        if (obj->trans.y > 0.0f) {
            obj->trans.y -= 10.0f;
            if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
            }
            work->archAngle = 0;
            work->shadowScale += 0.1f;
            if (work->shadowScale > 1.0f) {
                work->shadowScale = 1.0f;
            }
            Hu3DModelScaleSet(obj->model[1], work->shadowScale, work->shadowScale, work->shadowScale);
        }
        if (MgFlowTimeGet() % 15 == 0) {
            work->angle = (u8)(rand8() % 180) * 2;
        }
        if (HuSqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z) >= 700.0f) {
            work->angle = atan2df(-obj->trans.x, -obj->trans.z);
        }
        obj->trans.x += sindf(work->angle) * 5.0f * work->speedRate;
        obj->trans.z += cosdf(work->angle) * 5.0f * work->speedRate;
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    }
}

// Move toward the center.
void allFiredUp_FireballGather(omObjData *obj) {
    AllFiredUpWork *work = obj->data;

    if (allFiredUp_FireballCount >= work->index) {
        obj->trans.x += (0.0f - work->pos.x) / 30.0f;
        obj->trans.y += (0.0f - work->pos.y) / 30.0f;
        obj->trans.z += (0.0f - work->pos.z) / 30.0f;
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    }
}

typedef struct AllFiredUpFormation {
    /* 0x00 */ s8 index;
    /* 0x01 */ char unk01[7];
    /* 0x08 */ f32 shadowScale;
    /* 0x0C */ f32 angle;
    /* 0x10 */ f32 archAngle;
    /* 0x14 */ f32 radius;
    /* 0x18 */ char unk18[0x14];
    /* 0x2C */ Vec target;
} AllFiredUpFormation;

// Work out each fireball's place in the ring, cross or arch.
void allFiredUp_FormationSet(void) {
    AllFiredUpFormation *work;
    f32 step;
    s32 half;
    s32 i;

    switch (allFiredUp_Formation) {
        case FORMATION_RING:
            step = 360.0f / allFiredUp_FireballCount;
            for (i = 0; i < allFiredUp_FireballCount; i++) {
                work = allFiredUp_Fireballs[i]->data;
                work->angle = step * work->index;
                work->target.x = sindf(work->angle) * 400.0f;
                work->target.y = 0.0f;
                work->target.z = cosdf(work->angle) * 400.0f;
            }
            break;
        case FORMATION_CROSS:
            half = allFiredUp_FireballCount / 2;
            if (allFiredUp_FireballCount % 2 != 0) {
                step = 1400.0f / half;
            } else {
                step = 1400.0f / (half - 1);
            }
            for (i = 0; i < half; i++) {
                work = allFiredUp_Fireballs[i]->data;
                if (allFiredUp_FireballCount & 1) {
                    work->target.x = step * work->index + -700.0f + step / 2.0f;
                } else {
                    work->target.x = step * work->index + -700.0f;
                }
                work->target.y = 0.0f;
                work->target.z = 0.0f;
                work->angle = atan2df(work->target.x, work->target.z);
                work->radius = work->target.x > 0.0f ? work->target.x : 0.0f - work->target.x;
            }
            for (i = half; i < allFiredUp_FireballCount; i++) {
                work = allFiredUp_Fireballs[i]->data;
                work->target.x = 0.0f;
                work->target.y = 0.0f;
                work->target.z = step * (work->index - half) + -700.0f;
                work->angle = atan2df(work->target.x, work->target.z);
                work->radius = work->target.z > 0.0f ? work->target.z : 0.0f - work->target.z;
            }
            break;
        case FORMATION_ARCH:
            step = 1400.0f / (allFiredUp_FireballCount - 1);
            for (i = 0; i < allFiredUp_FireballCount; i++) {
                work = allFiredUp_Fireballs[i]->data;
                work->target.x = step * work->index + -700.0f;
                work->archAngle = 360.0f / (allFiredUp_FireballCount - 1) * work->index;
                if (work->archAngle >= 180.0f) {
                    work->archAngle -= 180.0f;
                }
                work->target.y = sindf(work->archAngle) * 350.0f + 0.0f;
                work->target.z = 0.0f;
                work->angle = atan2df(work->target.x, work->target.z);
                work->radius = work->target.x > 0.0f ? work->target.x : 0.0f - work->target.x;
                work->shadowScale = 1.0f - sindf(work->archAngle) * 0.4f;
            }
            break;
    }
}

typedef struct AllFiredUpDrift {
    /* 0x00 */ s8 index;
    /* 0x01 */ char unk01[0x7];
    /* 0x08 */ f32 shadowScale;
    /* 0x0C */ char unk0C[0x20];
    /* 0x2C */ Vec target;
} AllFiredUpDrift;

// Move from the center to the place in the formation.
void allFiredUp_FireballSpread(omObjData *obj) {
    AllFiredUpDrift *work = obj->data;

    if (allFiredUp_FireballCount >= work->index) {
        switch (allFiredUp_Formation) {
            case FORMATION_RING:
            case FORMATION_CROSS:
                obj->trans.x += (work->target.x - 0.0f) / 30.0f;
                obj->trans.z += (work->target.z - 0.0f) / 30.0f;
                break;
            case FORMATION_ARCH:
                obj->trans.x += (work->target.x - 0.0f) / 30.0f;
                obj->trans.y += (work->target.y - 0.0f) / 30.0f;
                obj->trans.z += (work->target.z - 0.0f) / 30.0f;
                Hu3DModelScaleSet(obj->model[1], work->shadowScale, work->shadowScale, work->shadowScale);
                break;
        }
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    }
}

extern f32 allFiredUp_SpinSpeed;
extern s8 allFiredUp_RandomTurnF;

// Move the formation: the ring grows and shrinks, the cross turns, the arch rolls.
void allFiredUp_FireballFormationMove(omObjData *obj) {
    AllFiredUpFormation *work = obj->data;
    AllFiredUpPlayerData *player;
    s32 i;

    if (allFiredUp_FireballCount >= work->index) {
        if (work->index == 0) {
            switch (allFiredUp_Formation) {
                case FORMATION_RING:
                    for (i = 0; i < 4; i++) {
                        player = D_800EC598_minigame[i]->data;
                        if ((GwPlayer[player->player].stat & 1) && player->unk38 != 1000.0f) {
                            allFiredUp_RandomTurnF = 1;
                            break;
                        }
                    }
                    if (allFiredUp_RingRadius == 0.0f || allFiredUp_RingRadius == 700.0f) {
                        allFiredUp_ReverseF ^= 1;
                    } else if (allFiredUp_RandomTurnF != 0) {
                        if (MgFlowTimeGet() % 15 == 0 && ((u8)rand8() * 2) >> 8) {
                            allFiredUp_ReverseF ^= 1;
                        }
                    }
                    break;
                case FORMATION_ARCH:
                    allFiredUp_ReverseF = 0;
                    break;
                default:
                    if (MgFlowTimeGet() % 15 == 0 && ((u8)rand8() * 2) >> 8) {
                        allFiredUp_ReverseF ^= 1;
                    }
                    break;
            }
        }
        switch (allFiredUp_Formation) {
            case FORMATION_RING:
                if (allFiredUp_ReverseF == 0) {
                    if (allFiredUp_RingFullF == 0 && (rand8() & 1)) {
                        allFiredUp_ReverseF = 1;
                    }
                }
                if (allFiredUp_ReverseF != 0) {
                    allFiredUp_RingRadius += 0.5f;
                    if (allFiredUp_RingRadius > 700.0f) {
                        allFiredUp_RingRadius = 700.0f;
                        allFiredUp_RingFullF = 1;
                    }
                } else {
                    allFiredUp_RingRadius -= 0.5f;
                    if (allFiredUp_RingRadius < 0.0f) {
                        allFiredUp_RingRadius = 0.0f;
                    }
                }
                work->angle += 1.5f;
                if (work->angle >= 360.0f) {
                    work->angle -= 360.0f;
                }
                obj->trans.x = sindf(work->angle) * allFiredUp_RingRadius;
                obj->trans.z = cosdf(work->angle) * allFiredUp_RingRadius;
                break;
            case FORMATION_CROSS:
                if (work->index == 0 && MgFlowTimeGet() % 15 == 0) {
                    allFiredUp_SpinSpeed = (u8)(rand8() % 15) / 10.0f + 1.0f;
                }
                if (allFiredUp_ReverseF != 0) {
                    work->angle += allFiredUp_SpinSpeed;
                    if (work->angle >= 360.0f) {
                        work->angle -= 360.0f;
                    }
                } else {
                    work->angle -= allFiredUp_SpinSpeed;
                    if (work->angle < 0.0f) {
                        work->angle += 360.0f;
                    }
                }
                obj->trans.x = sindf(work->angle) * work->radius;
                obj->trans.z = cosdf(work->angle) * work->radius;
                break;
            case FORMATION_ARCH:
                if (work->index == 0 && MgFlowTimeGet() % 5 == 0) {
                    allFiredUp_SpinSpeed = (u8)(rand8() % 15) / 10.0f + 1.0f;
                }
                work->angle -= allFiredUp_SpinSpeed;
                if (work->angle < 0.0f) {
                    work->angle += 360.0f;
                }
                obj->trans.x = sindf(work->angle) * work->radius;
                obj->trans.z = cosdf(work->angle) * work->radius;
                work->archAngle += 2.0f;
                if (work->archAngle >= 180.0f) {
                    work->archAngle -= 180.0f;
                }
                obj->trans.y = sindf(work->archAngle) * 350.0f;
                work->shadowScale = 1.0f - sindf(work->archAngle) * 0.6f;
                Hu3DModelScaleSet(obj->model[1], work->shadowScale, work->shadowScale, work->shadowScale);
                break;
        }
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    }
}

// Knock out any player this fireball touches, and note the time.
void allFiredUp_FireballHitCheck(omObjData *obj) {
    s32 i;
    omObjData *other;
    AllFiredUpPlayerData *data;
    f32 dx;
    f32 dz;
    f32 range = 66.0f;

    for (i = 0; i < 4; i++) {
        other = D_800EC598_minigame[i];
        data = other->data;
        if (other->work[0] != PLAYER_IN) {
            continue;
        }
        dx = (0.0f < other->trans.x - obj->trans.x) ? other->trans.x - obj->trans.x : 0.0f - (other->trans.x - obj->trans.x);
        dz = (0.0f < other->trans.z - obj->trans.z) ? other->trans.z - obj->trans.z : 0.0f - (other->trans.z - obj->trans.z);
        if ((dx < range) & (dz < range)) {
            if (other->trans.y < obj->trans.y + 36.0f && other->trans.y + 150.0f > obj->trans.y - 36.0f) {
                other->work[0] = PLAYER_HIT;
                allFiredUp_KnockOutTime[data->player] = MgFlowTimeGet();
                HuAudFXPlayPlayerChecked(0x440, data->player);
                CharFXPlayPlayer(0x286, data->player);
                omVibrate(data->player, 2, 2, 20);
            }
        }
    }
}

typedef struct AfuSetupWork {
    /* 0x00 */ f32 shadowScale;
    /* 0x04 */ f32 flyAngle;
    /* 0x08 */ s16 unk08;
    /* 0x0C */ f32 unk0C;
} AfuSetupWork;

typedef struct AfuSetupData {
    /* 0x000 */ char unk000[0x158];
    /* 0x158 */ AfuSetupWork *work;
} AfuSetupData;

extern s32 D_800A178C_main[][6];
extern u8 allFiredUp_StartSpotOrders[][4];
extern Vec allFiredUp_StartSpots[];
extern s8 allFiredUp_PlayerNo;
extern s8 allFiredUp_StartSpot;
extern u8 allFiredUp_StartOrderNo;
void MgPlayerHitFlagSet(omObjData *, s32, s32);
void MgPlayerRadiusSet(omObjData *, f32);
void allFiredUp_PlayerUpdate(omObjData *);

// Create a player at one of the four starting spots.
void allFiredUp_PlayerInit(omObjData *obj) {
    AfuSetupData *data;
    AfuSetupWork *w;
    s32 m0;
    s32 m1;
    s8 chr;
    f32 f;

    chr = GwPlayer[allFiredUp_PlayerNo].chr;
    m0 = D_800A178C_main[chr][0];
    m1 = D_800A178C_main[chr][1];
    MgShadowTypeSet(1);
    MgPlayerCreate(obj, m0, m1, (u16)allFiredUp_PlayerNo, 0x2C9, 0x2D9);
    data = obj->data;
    data->work = HuMemAllocTag(0x10, 0x7918);
    memset(data->work, 0, 0x10);
    w = data->work;
    w->flyAngle = 0.0f;
    w->shadowScale = 1.0f;
    w->unk08 = 0;
    w->unk0C = 0.0f;
    f = w->unk0C;
    obj->rot.x = obj->rot.y = obj->rot.z = f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.2f;
    obj->work[0] = PLAYER_IN;
    allFiredUp_StartSpot = allFiredUp_StartSpotOrders[allFiredUp_StartOrderNo][allFiredUp_PlayerNo];
    obj->trans.x = allFiredUp_StartSpots[allFiredUp_StartSpot].x;
    obj->trans.y = allFiredUp_StartSpots[allFiredUp_StartSpot].y;
    obj->trans.z = allFiredUp_StartSpots[allFiredUp_StartSpot].z;
    MgPlayerHitFlagSet(obj, 0, 2);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 1, HuCharDataIdGet(chr, 1), 1, 0);
    MgPlayerMotionRegisterData(obj, 2, HuCharDataIdGet(chr, 2), 1, 0);
    MgPlayerMotionRegisterData(obj, 6, HuCharDataIdGet(chr, 4), 1, 0x13);
    MgPlayerMotionRegisterData(obj, 0x15, HuCharDataIdGet(chr, 0x1F), 0, 0);
    MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x1A), 1, 0);
    MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x2F), 1, 0x78);
    MgPlayerMotionSet(obj, 0);
    MgPlayerRadiusSet(obj, 60.0f);
    obj->func = allFiredUp_PlayerUpdate;
    allFiredUp_PlayerNo++;
}

typedef struct AllFiredUpPlayer {
    /* 0x00 */ char unk00[0x3C];
    /* 0x3C */ f32 angle;
    /* 0x40 */ char unk40[0x10];
    /* 0x50 */ u16 flags;
    /* 0x52 */ char unk52[7];
    /* 0x59 */ s8 player;
} AllFiredUpPlayer;
extern s8 allFiredUp_ResultJingle;
extern s32 allFiredUp_PlaceSetF[];
void MgPlayerMain(omObjData *);
u8 MgFlowStateGet(void);
void allFiredUp_PlayerIntroWalk(omObjData *);
void allFiredUp_PlayerFlyOut(omObjData *);
void allFiredUp_CpuPlay(omObjData *);

// Play, knock out, then give places: the longer a player lasted, the better.
void allFiredUp_PlayerUpdate(omObjData *obj) {
    AllFiredUpPlayer *player = obj->data;
    s32 i;
    s32 count;
    s32 winners;
    s32 rank;
    s32 dir;

    if (omPauseChk() + D_800D6A90_main == 0) {
        switch (MgFlowStateGet()) {
            case 0:
                allFiredUp_PlayerIntroWalk(obj);
                break;
            case 2:
                if (GwPlayer[player->player].stat & 1) {
                    allFiredUp_CpuPlay(obj);
                }
                MgPlayerMain(obj);
                if (obj->work[0] == PLAYER_HIT) {
                    MgPlayerMotionSet(obj, 14);
                    allFiredUp_PlayerFlyOut(obj);
                    obj->work[0] = PLAYER_FLYING;
                } else if (obj->work[0] == PLAYER_FLYING) {
                    allFiredUp_PlayerFlyOut(obj);
                }
                if (player->player == 3) {
                    count = 0;
                    for (i = 0; i < 4; i++) {
                        count += D_800EC598_minigame[i]->work[0] != PLAYER_IN;
                    }
                    if (count >= 3) {
                        MgFlowStateSet(3);
                    }
                }
                break;
            case 3:
                rank = 0;
                if (allFiredUp_PlaceSetF[player->player] == 0) {
                    for (i = 0; i < 4; i++) {
                        if (i != player->player) {
                            rank += (u16)allFiredUp_KnockOutTime[player->player] < (u16)allFiredUp_KnockOutTime[i];
                        }
                    }
                    GwPlayer[player->player].bonusCoin = rank;
                    allFiredUp_PlaceSetF[player->player] = 1;
                }
                if (obj->work[0] == PLAYER_IN) {
                    player->angle *= 0.9f;
                }
                MgPlayerMain(obj);
                if (obj->work[0] == PLAYER_FLYING) {
                    allFiredUp_PlayerFlyOut(obj);
                }
                break;
            case 4:
                if (MgFlowTimeGet() == 0) {
                    if (obj->work[0] == PLAYER_IN) {
                        switch (GwPlayer[player->player].chr) {
                            case 0:
                            default:
                                dir = 2;
                                break;
                            case 1:
                                dir = 3;
                                break;
                            case 2:
                                dir = 7;
                                break;
                            case 3:
                                dir = 4;
                                break;
                            case 4:
                                dir = 5;
                                break;
                            case 5:
                                dir = 6;
                                break;
                            case 6:
                                dir = 8;
                                break;
                            case 7:
                                dir = 9;
                                break;
                        }
                        CharVoicePlay((dir << 16) | 0x2F);
                        MgPlayerMotionSet(obj, 13);
                        allFiredUp_ResultJingle = 0;
                    }
                    if (player->player == 3 && allFiredUp_ResultJingle == -1) {
                        allFiredUp_ResultJingle = 1;
                    }
                    switch (allFiredUp_ResultJingle) {
                        case 0:
                            winners = 0;
                            for (i = 0; i < 4; i++) {
                                winners += GwPlayer[i].bonusCoin == 0;
                            }
                            if (winners == 1) {
                                HuAudSeqPlay(0x65);
                            } else {
                                HuAudSeqPlay(0x66);
                            }
                            break;
                        case 1:
                            for (i = 0; i < 3; i++) {
                                if ((u16)allFiredUp_KnockOutTime[i] != (u16)allFiredUp_KnockOutTime[i + 1]) {
                                    break;
                                }
                            }
                            if (i == 3) {
                                for (i = 0; i < 4; i++) {
                                    GwPlayer[i].bonusCoin = 3;
                                }
                            }
                            HuAudSeqPlay(0x6C);
                            allFiredUp_ResultJingle = 1;
                            break;
                    }
                } else if ((allFiredUp_ResultJingle == 0 && MgFlowTimeGet() >= 100) || (allFiredUp_ResultJingle == 1 && MgFlowTimeGet() >= 145)) {
                    MgFlowStateSet(5);
                }
                MgPlayerMain(obj);
                break;
            default:
                MgPlayerMain(obj);
                if (obj->work[0] == PLAYER_FLYING) {
                    allFiredUp_PlayerFlyOut(obj);
                }
                break;
        }
        obj->scale.x = obj->scale.z = 1.2f;
        if (!(player->flags & 6)) {
            obj->scale.y = 1.2f;
        }
    }
}

// Intro: walk outwards from the middle, then turn to face it.
void allFiredUp_PlayerIntroWalk(omObjData *obj) {
    AllFiredUpData *data = obj->data;

    if (MgFlowTimeGet() == 20) {
        data->angle = atan2df(obj->trans.x, obj->trans.z);
    } else if (MgFlowTimeGet() > 20) {
        if (HuSqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z) < 500.0f) {
            obj->trans.x = sindf(data->angle) * 10.0f + obj->trans.x;
            obj->trans.z = cosdf(data->angle) * 10.0f + obj->trans.z;
            MgPlayerMotionSet(obj, 2);
        } else {
            data->angle = atan2df(-obj->trans.x, -obj->trans.z);
            MgPlayerMotionSet(obj, 0);
        }
        MgPlayerMotionUpdate(obj);
    }
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, data->angle, 0.0f);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
}

// A knocked out player flies off the arena.
void allFiredUp_PlayerFlyOut(omObjData *obj) {
    AfuSetupWork *work;

    allFiredUp_HitFxUpdate(obj);
    if (obj->trans.x > 0.0f) {
        obj->trans.x += 28.0f;
    } else {
        obj->trans.x -= 28.0f;
    }
    if (obj->trans.z > 0.0f) {
        obj->trans.z -= 28.0f;
    } else {
        obj->trans.z += 28.0f;
    }
    if (AFU_ABS(obj->trans.x) > 700.0f) {
        MgPlayerHitFlagSet(obj, 0, 1);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        if (obj->trans.y < -2000.0f) {
            obj->work[0] = PLAYER_GONE;
        }
    }
    work = ((AfuSetupData *)obj->data)->work;
    if (work->flyAngle < 270.0f) {
        obj->trans.y = sindf(work->flyAngle) * 400.0f;
        work->flyAngle += 6.0f;
    } else {
        obj->trans.y -= 50.0f;
    }
    work->shadowScale = 1.0f - sindf(work->flyAngle) * 0.8f;
    Hu3DModelScaleSet(obj->model[1], work->shadowScale, work->shadowScale, work->shadowScale);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
}

typedef struct AfuObjData59 {
    /* 0x00 */ char unk00[0x59];
    /* 0x59 */ s8 unk59;
} AfuObjData59;
extern s16 allFiredUp_HitFxModels[];
extern s32 allFiredUp_HitFxTimer[][4];
extern f32 allFiredUp_HitFxScales[];

// Show the burst that follows a knocked out player for a few frames.
void allFiredUp_HitFxUpdate(omObjData *obj) {
    s32 k;
    s16 *m;
    s32 i;
    f32 sc;

    k = ((AfuObjData59 *)obj->data)->unk59;
    for (i = 0; i < 4; i++) {
        if (allFiredUp_HitFxTimer[k][i] >= 0) {
            if (allFiredUp_HitFxTimer[k][i] == 0) {
                m = &allFiredUp_HitFxModels[i];
                Hu3DModelPosSet(*m, obj->trans.x, obj->trans.y, obj->trans.z);
                Hu3DModelAttrChange(*m, 4, 0);
            }
            if (allFiredUp_HitFxTimer[k][i] < 8) {
                sc = allFiredUp_HitFxScales[allFiredUp_HitFxTimer[k][i] / 2];
                Hu3DModelScaleSet(allFiredUp_HitFxModels[i], sc, sc, 1.0f);
            }
            if (allFiredUp_HitFxTimer[k][i] >= 8) {
                allFiredUp_HitFxTimer[k][i] = -1;
            }
        }
        allFiredUp_HitFxTimer[k][i]++;
    }
}

typedef struct AllFiredUpAIWork {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ u16 timer;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ f32 angle;
} AllFiredUpAIWork;

typedef struct AllFiredUpAIData {
    /* 0x000 */ char unk00[0x3C];
    /* 0x03C */ f32 angle;
    /* 0x040 */ f32 unk40;
    /* 0x044 */ char unk44[0x13];
    /* 0x057 */ s8 pad;
    /* 0x058 */ char unk58;
    /* 0x059 */ s8 player;
    /* 0x05A */ char unk5A[0xFE];
    /* 0x158 */ AllFiredUpAIWork *ai;
} AllFiredUpAIData;

#define AFU_ABS(x) ((0.0f < (x)) ? (x) : 0.0f - (x))

void allFiredUp_CpuAimAroundRing(omObjData *, f32, s8);

// CPU: move away from the fireballs and jump over them.
void allFiredUp_CpuPlay(omObjData *arg0) {
    AllFiredUpAIData *data;
    AllFiredUpAIWork *ai;
    omObjData *other;
    f32 nearX;
    f32 nearZ;
    f32 best;
    f32 dx;
    f32 dz;
    f32 d;
    f32 len;
    f32 s;
    f32 c;
    f32 range;
    f32 px;
    f32 pz;
    s32 tries;
    u16 speed;
    s32 i;
    s16 hit;
    s8 jump;

    nearX = nearZ = 0.0f;
    hit = 0;
    jump = 0;
    if (arg0->work[0] == PLAYER_IN) {
        data = arg0->data;
        ai = data->ai;
        switch (GwPlayer[data->player].cpu_difficulty) {
            case 3:
                speed = 60;
                break;
            case 2:
                speed = 57;
                break;
            case 1:
                speed = 54;
                break;
            case 0:
                speed = 51;
                break;
            default:
                speed = 54;
                break;
        }
        if (ai->timer == 0) {
            ai->angle = (rand8() & 0xF) * 360 / 16;
            ai->timer++;
        } else {
            ai->timer++;
            if (ai->timer >= 15) {
                ai->timer = 0;
            }
        }
        best = 1960000.0f;
        for (i = 0; i < allFiredUp_FireballCount; i++) {
            other = allFiredUp_Fireballs[i];
            dx = other->trans.x - arg0->trans.x;
            dz = other->trans.z - arg0->trans.z;
            d = dx * dx + dz * dz;
            if (d < best) {
                nearX = other->trans.x;
                nearZ = other->trans.z;
                best = d;
            }
        }
        len = HuSqrtf(arg0->trans.x * arg0->trans.x + arg0->trans.z * arg0->trans.z);
        tries = 0;
        do {
            if (ai->angle >= 360.0f) {
                ai->angle -= 360.0f;
            }
            s = sindf(ai->angle);
            c = cosdf(ai->angle);
            for (i = 0; i < allFiredUp_FireballCount; i++) {
                other = allFiredUp_Fireballs[i];
                hit = 0;
                if (allFiredUp_Formation == FORMATION_RING && allFiredUp_Phase == PHASE_FORMATION) {
                    if (allFiredUp_ReverseF != 0) {
                        if (AFU_ABS(allFiredUp_RingRadius - len) < 120.0f) {
                            jump = 1;
                        }
                    } else {
                        if (AFU_ABS(allFiredUp_RingRadius - len) < 140.0f) {
                            jump = 1;
                        }
                    }
                } else {
                    if (allFiredUp_Phase == PHASE_SPREAD) {
                        range = 250.0f;
                    } else if (allFiredUp_Phase == PHASE_GATHER) {
                        range = 200.0f;
                    } else if (allFiredUp_Phase == PHASE_FORMATION) {
                        range = 150.0f;
                    } else {
                        range = 100.0f;
                    }
                    dx = other->trans.x - arg0->trans.x;
                    dz = other->trans.z - arg0->trans.z;
                    if (HuSqrtf(dx * dx + dz * dz) < range) {
                        if (jump == 1) {
                            if (other->trans.y > 0.0f) {
                                jump = 0;
                            }
                        } else if (other->trans.y == 0.0f) {
                            jump = 1;
                        }
                    }
                }
                if (allFiredUp_Phase == PHASE_FORMATION) {
                    range = 400.0f;
                } else if (allFiredUp_Phase == PHASE_SPREAD) {
                    range = 400.0f;
                } else {
                    range = 200.0f;
                }
                px = arg0->trans.x + s * range;
                pz = arg0->trans.z + c * range;
                dx = other->trans.x - px;
                dz = other->trans.z - pz;
                if (HuSqrtf(dx * dx + dz * dz) < range) {
                    hit = 1;
                    break;
                }
            }
            if (hit == 0) {
                px = arg0->trans.x + s * 50.0f;
                pz = arg0->trans.z + c * 50.0f;
                if (!(px * px + pz * pz > 490000.0f)) {
                    break;
                }
            }
            tries++;
            ai->angle += 0.022222222222222223;
        } while (tries < 8);
        d = HuSqrtf(2.0f * (arg0->trans.x * arg0->trans.x));
        if (allFiredUp_Phase == PHASE_GATHER) {
            if (allFiredUp_PhaseTimer < 21) {
                ai->angle = atan2df(arg0->trans.x, arg0->trans.z);
            } else {
                ai->angle = atan2df(arg0->trans.x - nearX, arg0->trans.z - nearZ);
            }
        } else if (allFiredUp_Formation == FORMATION_RING && allFiredUp_Phase == PHASE_FORMATION) {
            if (allFiredUp_ReverseF != 0) {
                if (allFiredUp_RingRadius > 350.0f) {
                    if (AFU_ABS(arg0->trans.x) < 150.0f && AFU_ABS(arg0->trans.z) < 150.0f) {
                        speed = 0;
                        data->angle = atan2df(arg0->trans.x, arg0->trans.z);
                    } else {
                        data->angle = ai->angle = atan2df(-arg0->trans.x, -arg0->trans.z);
                    }
                } else {
                    data->angle = ai->angle = atan2df(arg0->trans.x, arg0->trans.z);
                }
            } else if (allFiredUp_RingRadius < 350.0f) {
                data->angle = ai->angle = atan2df(arg0->trans.x, arg0->trans.z);
            } else if (AFU_ABS(arg0->trans.x) < 150.0f && AFU_ABS(arg0->trans.z) < 150.0f) {
                speed = 0;
                data->angle = atan2df(arg0->trans.x, arg0->trans.z);
            } else {
                data->angle = ai->angle = atan2df(-arg0->trans.x, -arg0->trans.z);
            }
        } else if (allFiredUp_Phase == PHASE_SPREAD) {
            if (allFiredUp_Formation == FORMATION_CROSS || allFiredUp_Formation == FORMATION_ARCH) {
                if (AFU_ABS(arg0->trans.z) < 200.0f) {
                    if (arg0->trans.z < 0.0f) {
                        ai->angle = 180.0f;
                    } else {
                        ai->angle = 0.0f;
                    }
                } else if (AFU_ABS(arg0->trans.x) < 200.0f) {
                    if (arg0->trans.x < 0.0f) {
                        ai->angle = 270.0f;
                    } else {
                        ai->angle = 90.0f;
                    }
                } else {
                    ai->angle = atan2df(arg0->trans.x - nearX, arg0->trans.z - nearZ);
                }
            }
        } else if (allFiredUp_Phase == PHASE_FORMATION) {
            if (allFiredUp_Formation == FORMATION_CROSS || allFiredUp_Formation == FORMATION_ARCH) {
                allFiredUp_CpuAimAroundRing(arg0, d, jump);
                if (D_800EB76C_minigame <= data->unk40) {
                    px = arg0->trans.x + sindf(data->angle) * 200.0f - nearX;
                    pz = arg0->trans.z + cosdf(data->angle) * 200.0f - nearZ;
                    if (px * px + pz * pz < 40000.0f) {
                        speed = 0;
                    }
                }
            }
        } else {
            if (hit == 1) {
                ai->angle = atan2df(arg0->trans.x - nearX, arg0->trans.z - nearZ);
            }
            speed = speed * 0.8f;
        }
        D_800CBB6E_main[data->pad] = sindf(ai->angle) * speed;
        D_800D20A1_main[data->pad] = -cosdf(ai->angle) * speed;
        if (jump == 1) {
            D_800D5558_main[data->pad] |= 0x8000;
        } else {
            D_800D5558_main[data->pad] &= 0x7FFF;
        }
    }
}

// CPU: pick a direction that goes around the ring of fireballs.
void allFiredUp_CpuAimAroundRing(omObjData *obj, f32 dist, s8 near) {
    AllFiredUpFacing *facing = ((AllFiredUpPlayerView *)obj->data)->facing;

    if (allFiredUp_ReverseF != 0) {
        if (near == 0) {
            if (dist > 600.0f) {
                facing->rotY = atan2df(-obj->trans.x, -obj->trans.z) - 60.0f;
            } else {
                facing->rotY = atan2df(-obj->trans.x, -obj->trans.z) - 90.0f;
            }
        } else {
            facing->rotY = atan2df(-obj->trans.x, -obj->trans.z) + 90.0f;
        }
    } else {
        if (near != 0) {
            facing->rotY = atan2df(-obj->trans.x, -obj->trans.z) - 90.0f;
        } else if (dist > 600.0f) {
            facing->rotY = atan2df(-obj->trans.x, -obj->trans.z) + 60.0f;
        } else {
            facing->rotY = atan2df(-obj->trans.x, -obj->trans.z) + 90.0f;
        }
    }
}

typedef struct AllFiredUpGauge {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ char unk05[3];
    /* 0x08 */ f32 unk08;
    /* 0x0C */ char unk0C[0xA8];
} AllFiredUpGauge; // sizeof 0xB4

// Create the background pictures and the stage model.
void allFiredUp_StageCreate(omObjData *obj) {
    AllFiredUpGauge *gauge;
    s16 file1;
    s16 group1;
    s16 file2;
    s16 group2;

    obj->func = NULL;
    file1 = espFileLoad(0x4A0001);
    group1 = HuSprGrpCreate(1, 0);
    HuSprResSet(group1, 0, file1, 0);
    HuSprAttrReset(group1, 0, 0xFFFF);
    HuSprAttrSet(group1, 0, 0x5000);
    HuSprPosSet(group1, 0, 160, 120);
    file2 = espFileLoad(0x4A0002);
    group2 = HuSprGrpCreate(1, 0);
    HuSprResSet(group2, 0, file2, 0);
    HuSprAttrReset(group2, 0, 0xFFFF);
    HuSprAttrSet(group2, 0, 0x1000);
    HuSprPosSet(group2, 0, 160, 180);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->model[0] = ModelRead(0x4A0000, 0x29D);
    obj->data = gauge = HuMemAllocTag(sizeof(AllFiredUpGauge), 31000);
    memset(gauge, 0, sizeof(AllFiredUpGauge));
    gauge->unk03 = 1;
    gauge->unk04 = 0;
    gauge->unk08 = 0.5f;
}
