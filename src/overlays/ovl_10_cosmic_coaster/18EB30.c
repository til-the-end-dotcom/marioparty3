#include "common.h"
#include "cosmicCoaster.h"
void cosmicCoaster_CartCreate(s32, s32);
extern s32 cosmicCoaster_IntroObj;
extern s32 cosmicCoaster_MainUnused;
extern s16 cosmicCoaster_Winner;
void cosmicCoaster_Main(omObjData *);
typedef struct CosmicCoasterSlots {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ u16 used[6];
} CosmicCoasterSlots;
typedef struct CosmicCoasterGoalInitWork {
    /* 0x00 */ s32 angle;
    /* 0x04 */ f32 unk04;   // set, never read
    /* 0x08 */ f32 height;
    /* 0x0C */ f32 speed;
} CosmicCoasterGoalInitWork;
extern s32 cosmicCoaster_ZoomTime;
typedef struct CosmicCoasterTargetWork {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ f32 x;
    /* 0x14 */ char unk14[0x28];
    /* 0x3C */ f32 targetX[2];
    /* 0x44 */ s32 targetObj[2];
    /* 0x4C */ s16 hasTarget[2];
} CosmicCoasterTargetWork;
extern omObjData *cosmicCoaster_CartObj[];
typedef struct CcDepth {
    char pad0[8];
    f32 z;
} CcDepth;
extern omObjData *cosmicCoaster_CourseObj;
void omMakeGroup(s32, s32);
extern s32 cosmicCoaster_ModelFile[];
extern s32 cosmicCoaster_ModelFlag[];
extern s16 cosmicCoaster_CourseNo[2];
extern s16 cosmicCoaster_FieldNo[2];
extern s16 cosmicCoaster_Model[];
void cosmicCoaster_CourseSpawn(omObjData *obj);
void cosmicCoaster_FieldInit(void);
typedef struct CosmicCoasterSpin {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} CosmicCoasterSpin;
typedef struct CcSpeedMeter {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ u16 needle[2];
    /* 0x0C */ u16 marks[2][2];
    /* 0x14 */ char unk14[8];
    /* 0x1C */ f32 scroll[2];
} CcSpeedMeter;
extern omObjData *cosmicCoaster_TrackObj;
extern f32 cosmicCoaster_Speed[];
void cosmicCoaster_TrackSet(s16);
typedef struct CcCartWork {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ s16 player1;
    /* 0x04 */ s16 player2;
    /* 0x06 */ u16 finished;
    /* 0x08 */ f32 dist;
} CcCartWork;
extern u8 cosmicCoaster_WinnerPlayers[2];
extern u16 cosmicCoaster_ExitFlag;
extern u16 cosmicCoaster_CoinsGiven;
extern s16 cosmicCoaster_IntroState;
u8 MgFlowUpdate(void);
void MgFlowStateSet(s32);
void cosmicCoaster_Exit(void);
void cosmicCoaster_IntroCamera(omObjData *);
typedef struct CosmicCoasterStars {
    /* 0x00 */ u16 headSpr[6];
    /* 0x0C */ u16 tailSpr[6];
    /* 0x18 */ s16 timer[2];
    /* 0x1C */ u16 used[6];
} CosmicCoasterStars; // sizeof 0x28
void espAttrSet(u16, u16);
void espScaleSet(u16, f32, f32);
void cosmicCoaster_ShootingStarSpawn(omObjData *);
typedef struct CcFlyWork {
    /* 0x00 */ u16 screen;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ s16 *used;
    /* 0x08 */ u16 headSpr;
    /* 0x0A */ u16 tailSpr;
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 vx;
    /* 0x18 */ f32 vy;
} CcFlyWork;
void espZRotSet(u16, f32);

// Return to the previous overlay.
void cosmicCoaster_Exit(void) {
    omOvlReturnEx(1);
}

// Load the course models.
void cosmicCoaster_CourseCreate(omObjData *obj) {
    s32 i;

    omMakeGroup(0, 55);
    omMakeGroup(1, 55);
    for (i = 0; i < 55; i++) {
        obj->model[i] = -1;
    }
    for (i = 0; i < 2; i++) {
        cosmicCoaster_CourseNo[i] = 0;
        cosmicCoaster_FieldNo[i] = 0;
    }
    for (i = 0; i < 11; i++) {
        cosmicCoaster_Model[i] = ModelRead3(cosmicCoaster_ModelFile[i], cosmicCoaster_ModelFlag[i] | 4);
    }
    cosmicCoaster_FieldInit();
    obj->func = cosmicCoaster_CourseSpawn;
}

typedef struct CcSpawnEntry {
    /* 0x00 */ u16 id;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 dist;
} CcSpawnEntry; // sizeof 0x10
extern CcSpawnEntry cosmicCoaster_CourseTbl[];
extern CcSpawnEntry cosmicCoaster_FieldTbl[];
void cosmicCoaster_CourseObjCreate(omObjData *obj, s16 side, CcSpawnEntry *spawn);

// Create the course objects that are coming into range of each cart.
void cosmicCoaster_CourseSpawn(omObjData *obj) {
    CcSpawnEntry *entry;
    f32 spawnDist;
    s32 i;

    for (i = 0; i < 2; i++) {
        spawnDist = ((CcDepth *)cosmicCoaster_CartObj[i]->data)->z + 9000.0f;
        entry = &cosmicCoaster_CourseTbl[(u16)cosmicCoaster_CourseNo[i]];
        while (entry->id != 0xFFFF) {
            if (entry->dist * 100.0f <= spawnDist) {
                cosmicCoaster_CourseObjCreate(obj, i, entry);
                cosmicCoaster_CourseNo[i]++;
            }
            entry++;
        }
        entry = &cosmicCoaster_FieldTbl[(u16)cosmicCoaster_FieldNo[i]];
        while (entry->id != 0xFFFF) {
            if (entry->dist * 100.0f <= spawnDist) {
                cosmicCoaster_CourseObjCreate(obj, i, entry);
                cosmicCoaster_FieldNo[i]++;
            }
            entry++;
        }
    }
}

void omSetStat(omObjData *, s32);
void Hu3DModelLightCreate(s16, s32);
void Hu3DModelLightColorSet(s16, s32, s32, s32);
void Hu3DModelLightDirSet(s16, f32, f32, f32);
extern void (*cosmicCoaster_ObjUpdateTbl[])(omObjData *);
extern void (*cosmicCoaster_ObjInitTbl[])(omObjData *);
extern s16 cosmicCoaster_ObjPriority[];

// Create one course object for one team.
void cosmicCoaster_CourseObjCreate(omObjData *obj, s16 side, CcSpawnEntry *spawn) {
    omObjData *child;
    f32 *cartData;
    s32 i;
    s32 j;
    s32 k;
    s16 camMask;

    for (i = 0; i < 55; i++) {
        if (obj->model[i] == -1) {
            break;
        }
    }
    if (i == 55) {
        osSyncPrintf("obj over\n");
        return;
    }
    cartData = cosmicCoaster_CartObj[side]->data;
    if (spawn->id != 1) {
        obj->model[i] = Hu3DModelLink(cosmicCoaster_Model[spawn->id]);
    } else if (spawn->x < 0.0f) {
        obj->model[i] = Hu3DModelLink(cosmicCoaster_Model[9]);
    } else {
        obj->model[i] = Hu3DModelLink(cosmicCoaster_Model[1]);
    }
    camMask = 2;
    if (side == 0) {
        camMask = 1;
    }
    if (spawn->id != 6) {
        child = omAddObj(cosmicCoaster_ObjPriority[spawn->id * 2], 1, 0, side, cosmicCoaster_ObjUpdateTbl[spawn->id]);
        omSetStat(child, 0x100);
        child->model[0] = obj->model[i];
        child->work[0] = i;
        child->work[1] = spawn->id;
        child->work[2] = side;
    } else {
        child = omAddObj(cosmicCoaster_ObjPriority[spawn->id * 2], 3, 0, side, cosmicCoaster_ObjUpdateTbl[spawn->id]);
        omSetStat(child, 0x100);
        child->model[0] = obj->model[i];
        child->work[1] = spawn->id;
        child->work[2] = side;
        child->work[3] = -1;
        for (j = 0; j < 55; j++) {
            if (obj->model[j] == -1) {
                break;
            }
        }
        k = 0;
        if (j != 55) {
            obj->model[j] = Hu3DModelLink(cosmicCoaster_Model[7]);
            child->work[3] &= 0xFFFF;
            child->model[1] = obj->model[j];
            child->work[3] |= j << 16;
        } else {
            osSyncPrintf("obj over\n");
        }
        for (k = 0; k < 55; k++) {
            if (obj->model[k] == -1) {
                break;
            }
        }
        if (k != 55) {
            obj->model[k] = Hu3DModelLink(cosmicCoaster_Model[8]);
            child->work[3] &= 0xFFFF0000;
            child->model[2] = obj->model[k];
            child->work[3] |= k & 0xFFFF;
        } else {
            osSyncPrintf("obj over\n");
        }
        Hu3DModelAttrChange(obj->model[j], 4, 0);
        Hu3DModelPosSet(obj->model[j], spawn->x, spawn->y + 400.0f, cartData[2] - spawn->dist * 100.0 - 1185.0);
        Hu3DModelPosSet(obj->model[k], spawn->x, spawn->y + 400.0f, cartData[2] - spawn->dist * 100.0 - 1185.0);
        Hu3DModelCameraSet(obj->model[j], camMask);
        Hu3DModelCameraSet(obj->model[k], camMask);
        Hu3DModelLightCreate(obj->model[j], 1);
        Hu3DModelLightColorSet(obj->model[j], 0, 0, 0);
        Hu3DModelLightDirSet(obj->model[j], 0.0f, -127.0f, 0.0f);
        Hu3DModelLightCreate(obj->model[k], 1);
        Hu3DModelLightColorSet(obj->model[k], 0, 0, 0);
        Hu3DModelLightDirSet(obj->model[k], 0.0f, -127.0f, 0.0f);
    }
    Hu3DModelLightCreate(obj->model[i], 1);
    Hu3DModelLightColorSet(obj->model[i], 0, 0, 0);
    Hu3DModelLightDirSet(obj->model[i], 0.0f, -127.0f, 0.0f);
    Hu3DModelAttrChange(obj->model[i], 4, 0);
    Hu3DMotionAttrChange(obj->model[i], 2, 2);
    Hu3DModelCameraSet(obj->model[i], camMask);
    omSetTra(child, spawn->x, spawn->y, spawn->dist * 100.0f);
    Hu3DModelPosSet(child->model[0], obj->trans.x, obj->trans.y, cartData[2] - obj->trans.z);
    Hu3DModelRotSet(child->model[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(child->model[0], 1.0f, 1.0f, 1.0f);
    if (cosmicCoaster_ObjInitTbl[spawn->id] != NULL) {
        cosmicCoaster_ObjInitTbl[spawn->id](child);
    }
}

extern s16 cosmicCoaster_ModelRockBreak;
void cosmicCoaster_ComTargetClear(s32 value);
void cosmicCoaster_RockBreakUpdate(omObjData *obj);
void Hu3DModelLightCreate(s16, s32);
void Hu3DModelLightColorSet(s16, s32, s32, s32);
void Hu3DModelLightDirSet(s16, f32, f32, f32);

// Move a rock obstacle, swapping in a breaking model when it is hit.
void cosmicCoaster_RockUpdate(omObjData *obj) {
    CcDepth *depth = cosmicCoaster_CartObj[obj->work[2]]->data;
    s16 slot;

    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, depth->z - obj->trans.z);
    obj->motion = NULL;
    if (obj->signals == 1) {
        cosmicCoaster_ComTargetClear((s32)obj);
        Hu3DModelKill(obj->model[0]);
        slot = obj->work[0];
        obj->model[0] = cosmicCoaster_CourseObj->model[slot] = Hu3DModelLink(cosmicCoaster_ModelRockBreak);
        if (obj->work[2] == 0) {
            Hu3DModelCameraSet(obj->model[0], 1);
        } else {
            Hu3DModelCameraSet(obj->model[0], 2);
        }
        obj->work[1] = 2;
        obj->func = cosmicCoaster_RockBreakUpdate;
        Hu3DModelLightCreate(obj->model[0], 1);
        Hu3DModelLightColorSet(obj->model[0], 0, 0, 0);
        Hu3DModelLightDirSet(obj->model[0], 0.0f, -127.0f, 0.0f);
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, depth->z - obj->trans.z);
        return;
    }
    if (depth->z - obj->trans.z >= 3300.0f) {
        Hu3DModelKill(obj->model[0]);
        cosmicCoaster_CourseObj->model[obj->work[0]] = -1;
        omDelObj(obj);
    }
}

// Play the breaking motion, then delete the object.
void cosmicCoaster_RockBreakUpdate(omObjData *obj) {
    u32 *work = obj->work;
    CcDepth *depth = cosmicCoaster_CartObj[work[2]]->data;

    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, depth->z - obj->trans.z);
    obj->motion = NULL;
    if (HmfModelData[obj->model[0]].motionTime >= Hu3DMotionData[HmfModelData[obj->model[0]].motionNo].unk02) {
        Hu3DModelKill(obj->model[0]);
        cosmicCoaster_CourseObj->model[obj->work[0]] = -1;
        omDelObj(obj);
    }
}

extern s16 cosmicCoaster_ModelRock3;
extern s16 cosmicCoaster_ModelRock10;
void cosmicCoaster_WideRockBreakUpdate(omObjData *obj);

// Like cosmicCoaster_RockUpdate, for the other obstacle kind.
void cosmicCoaster_WideRockUpdate(omObjData *obj) {
    CcDepth *depth = cosmicCoaster_CartObj[obj->work[2]]->data;
    s16 slot;

    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, depth->z - obj->trans.z);
    obj->motion = NULL;
    if (obj->signals == 1) {
        cosmicCoaster_ComTargetClear((s32)obj);
        Hu3DModelKill(obj->model[0]);
        slot = obj->work[0];
        obj->model[0] = cosmicCoaster_CourseObj->model[slot] = Hu3DModelLink(obj->trans.x > 0.0f ? cosmicCoaster_ModelRock3 : cosmicCoaster_ModelRock10);
        if (obj->work[2] == 0) {
            Hu3DModelCameraSet(obj->model[0], 1);
        } else {
            Hu3DModelCameraSet(obj->model[0], 2);
        }
        obj->work[1] = 2;
        obj->func = cosmicCoaster_WideRockBreakUpdate;
        Hu3DModelLightCreate(obj->model[0], 1);
        Hu3DModelLightColorSet(obj->model[0], 0, 0, 0);
        Hu3DModelLightDirSet(obj->model[0], 0.0f, -127.0f, 0.0f);
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, depth->z - obj->trans.z);
        return;
    }
    if (depth->z - obj->trans.z >= 3300.0f) {
        Hu3DModelKill(obj->model[0]);
        cosmicCoaster_CourseObj->model[obj->work[0]] = -1;
        omDelObj(obj);
    }
}

// Play the breaking motion, then delete the object.
void cosmicCoaster_WideRockBreakUpdate(omObjData *obj) {
    u32 *work = obj->work;
    CcDepth *depth = cosmicCoaster_CartObj[work[2]]->data;

    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, depth->z - obj->trans.z);
    obj->motion = NULL;
    if (HmfModelData[obj->model[0]].motionTime >= Hu3DMotionData[HmfModelData[obj->model[0]].motionNo].unk02) {
        Hu3DModelKill(obj->model[0]);
        cosmicCoaster_CourseObj->model[obj->work[0]] = -1;
        omDelObj(obj);
    }
}

typedef struct CcLitObj {
    /* 0x00 */ char unk00[0x18];
    /* 0x18 */ Vec trans;
    /* 0x24 */ char unk24[0x1C];
    /* 0x40 */ s16 *model;
    /* 0x44 */ char unk44[4];
    /* 0x48 */ f32 nearest;
    /* 0x4C */ u32 unk4C;
    /* 0x50 */ u32 kind;   // as in the spawn table
} CcLitObj;
CcLitObj **omGetGroupMemberList(s16);
void cosmicCoaster_ComTargetClear(s32 value);
f32 HuSqrtf(f32);

// Move a coin and let its light shine on the obstacles near it.
void cosmicCoaster_CoinUpdate(omObjData *obj) {
    CcDepth *depth = cosmicCoaster_CartObj[obj->work[2]]->data;
    CcLitObj **list;
    CcLitObj *lit;
    f32 dist;
    f32 nx;
    f32 ny;
    f32 nz;
    s32 i;
    u32 r;
    u32 g;
    u32 b;

    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, depth->z - obj->trans.z);
    omSetSca(obj, 2.5f, 2.5f, 2.5f);
    Hu3DModelScaleSet(obj->model[0], 2.5f, 2.5f, 2.5f);
    Hu3DModelLightDirSet(obj->model[0], 69.0f, 69.0f, 69.0f);
    Hu3DModelLightColorSet(obj->model[0], 255, 255, 255);
    list = omGetGroupMemberList(obj->work[2]);
    for (i = 0; i < 55; i++) {
        if (list[i] == NULL) {
            continue;
        }
        lit = list[i];
        if (lit->kind != 4) {
            dist = HuSqrtf((lit->trans.x - obj->trans.x) * (lit->trans.x - obj->trans.x) + (lit->trans.y - obj->trans.y) * (lit->trans.y - obj->trans.y) + (lit->trans.z - obj->trans.z) * (lit->trans.z - obj->trans.z));
            if (!(dist > 1600.0f) && !(lit->nearest < dist)) {
                lit->nearest = dist;
                nx = (obj->trans.x - lit->trans.x) / dist * 127.0f;
                ny = (obj->trans.y - lit->trans.y) / dist * 127.0f;
                nz = (obj->trans.z - lit->trans.z) / dist * 127.0f;
                r = (1600.0f - dist) * 0.159375f;
                g = (1600.0f - dist) * 0.159375f;
                b = (1600.0f - dist) * 0.159375f;
                HmfLightColorSet(lit->model[0], r, g, b);
                HmfLightDirSet(lit->model[0], nx, ny, nz);
            }
        }
    }
    if (depth->z - obj->trans.z >= 5900.0f || obj->signals == 1) {
        cosmicCoaster_ComTargetClear((s32)obj);
        Hu3DModelKill(obj->model[0]);
        cosmicCoaster_CourseObj->model[obj->work[0]] = -1;
        omDelObj(obj);
    }
}

// Fill the list of decoration objects with random positions around the track.
void cosmicCoaster_FieldInit(void) {
    CcSpawnEntry *entry;
    f32 angle;
    f32 radius;
    f32 x;
    f32 y;
    f32 dist;
    s32 i;

    entry = cosmicCoaster_FieldTbl;
    dist = (u8)(rand8() % 15) + 17;
    for (i = 0; i != 50; i++, entry++) {
        entry->id = 5;
        entry->dist = dist;
        angle = (f32)((rand8() * rand8()) % 3600) / 10.0f;
        radius = (f32)((rand8() * rand8()) % 4500) / 10.0f + 500.0f;
        x = cosdf(angle) * radius;
        y = sindf(angle) * radius;
        entry->x = x;
        if ((y > 0.0f && y < 800.0f && x > -300.0f && x < 300.0f) || (entry->dist > 625.0f && entry->dist < 685.0f)) {
            y = 650.0f;
        }
        entry->y = y + 150.0f;
        dist += (u8)(rand8() % 7) + 11.0f;
    }
    entry->id = 0xFFFF;
}

// Give a decoration object random spin speeds.
void cosmicCoaster_DecorationInit(omObjData *obj) {
    CosmicCoasterSpin *spin = HuMemAllocTag(sizeof(CosmicCoasterSpin), 31000);

    obj->data = spin;
    spin->x = ((u8)(rand8() % 35) + 5) / 10.0f;
    spin->y = ((u8)(rand8() % 35) + 5) / 10.0f;
    spin->z = ((u8)(rand8() % 35) + 5) / 10.0f;
}

// Spin a decoration object.
void cosmicCoaster_DecorationUpdate(omObjData *obj) {
    CcDepth *depth = cosmicCoaster_CartObj[obj->work[2]]->data;
    CosmicCoasterSpin *spin;

    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, depth->z - obj->trans.z);
    obj->motion = NULL;
    spin = obj->data;
    obj->rot.x += spin->x;
    obj->rot.y += spin->y;
    obj->rot.z += spin->z;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
    if (obj->rot.y >= 360.0f) {
        obj->rot.y -= 360.0f;
    }
    if (obj->rot.z >= 360.0f) {
        obj->rot.z -= 360.0f;
    }
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->trans.z);
    if (depth->z - obj->trans.z >= 3300.0f) {
        Hu3DModelKill(obj->model[0]);
        cosmicCoaster_CourseObj->model[obj->work[0]] = -1;
        omDelObj(obj);
    }
}

// Set up the goal object's values.
void cosmicCoaster_GoalInit(omObjData *obj) {
    CosmicCoasterGoalInitWork *work = HuMemAllocTag(sizeof(CosmicCoasterGoalInitWork), 31000);

    obj->data = work;
    work->angle = 0;
    work->unk04 = -5.0f;
    work->height = 400.0f;
    work->speed = -5.0f;
}

typedef struct CosmicCoasterGoalWork {
    /* 0x00 */ f32 angle;
    /* 0x04 */ char pad4[4];
    /* 0x08 */ f32 height;
    /* 0x0C */ f32 speed;
} CosmicCoasterGoalWork;

// Swing the goal parts once the team has won.
void cosmicCoaster_GoalUpdate(omObjData *obj) {
    CcDepth *depth = cosmicCoaster_CartObj[obj->work[2]]->data;
    CosmicCoasterGoalWork *work;
    omObjData *other;

    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, depth->z - obj->trans.z);
    obj->motion = NULL;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 400.0f, depth->z - obj->trans.z - 1185.0f);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y + 400.0f, depth->z - obj->trans.z - 1185.0f);
    work = obj->data;
    if (cosmicCoaster_Winner != -1 && cosmicCoaster_Winner == obj->work[2]) {
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        Hu3DModelAttrChange(obj->model[2], 4, 0);
        work->angle += 8.0f;
        if (work->angle >= 360.0f) {
            work->angle -= 360.0f;
        }
        Hu3DModelRotSet(obj->model[2], 0.0f, 0.0f, sindf(work->angle) * 45.0f);
        Hu3DModelLightColorSet(obj->model[0], 255, 255, 255);
        Hu3DModelLightDirSet(obj->model[0], 69.0f, 69.0f, 69.0f);
        Hu3DModelLightColorSet(obj->model[1], 255, 255, 255);
        Hu3DModelLightDirSet(obj->model[1], 69.0f, 69.0f, 69.0f);
        Hu3DModelLightColorSet(obj->model[2], 255, 255, 255);
        Hu3DModelLightDirSet(obj->model[2], 69.0f, 69.0f, 69.0f);
    }
    other = cosmicCoaster_CartObj[cosmicCoaster_Winner ^ 1];
    if (cosmicCoaster_Winner != -1 && other->work[0] != 0 && (cosmicCoaster_Winner ^ 1) == obj->work[2]) {
        if (other->work[1] != 0) {
            other->work[1]--;
            return;
        }
        work->height += work->speed;
        work->speed *= 1.45f;
        work->angle += 8.0f;
        if (work->height <= 270.0f) {
            work->height = 270.0f;
        }
        if (work->angle > 40.0f) {
            work->angle = 40.0f;
        }
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + work->height, depth->z - obj->trans.z - 1185.0f);
        Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, work->angle);
    }
}

// Make the computer players forget a course object.
void cosmicCoaster_ComTargetClear(s32 value) {
    CosmicCoasterTargetWork *work;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        work = cosmicCoaster_CartObj[i]->data;
        for (j = 0; j < 2; j++) {
            if (work->targetObj[j] == value) {
                work->targetObj[j] = 0;
            }
            work->targetX[j] = 100000.0f;
            work->hasTarget[j] = 0;
        }
    }
}

typedef struct CcLaneWork {
    /* 0x00 */ s16 team;
    /* 0x02 */ char unk02[0xE];
    /* 0x10 */ f32 x[2];
} CcLaneWork; // sizeof 0x18

void omSetObjFlagBit(omObjData *, s32);

// What each of the two riders touches, as two 16 bit object kinds.
s32 cosmicCoaster_CartHitCheck(omObjData **out, CcLaneWork *work, f32 near, f32 far, u16 notify) {
    u16 found[2];
    Vec objMin;
    Vec objMax;
    Vec boxMin[2];
    Vec boxMax[2];
    omObjData **list;
    omObjData *obj;
    s32 i;
    s32 j;
    list = (omObjData **)omGetGroupMemberList(work->team);
    boxMin[0].x = work->x[0] - 30.0f;
    boxMin[0].y = 225.0f;
    boxMin[0].z = near + 130.0f;
    boxMax[0].x = work->x[0] + 30.0f;
    boxMax[0].y = 125.0f;
    boxMax[0].z = (far - (-100.0f)) + 30.0f;
    boxMin[1].x = work->x[1] - 30.0f;
    boxMin[1].y = 225.0f;
    boxMin[1].z = near + (-130.0f);
    boxMax[1].x = work->x[1] + 30.0f;
    boxMax[1].y = 125.0f;
    boxMax[1].z = (far - 100.0f) - 30.0f;
    found[1] = 0xFFFF;
    found[0] = 0xFFFF;
    for (i = 0; i < 55; i++) {
        if (list[i] == 0) {
            continue;
        }
        obj = list[i];
        if (((obj->work[1] == 0) || (obj->work[1] == 1)) || (obj->work[1] == 4)) {
            switch (obj->work[1]) {
                case 0:
                    objMin.x = obj->trans.x - 70.0f;
                    objMin.y = obj->trans.y - 100.0f;
                    objMin.z = obj->trans.z;
                    objMax.x = obj->trans.x + 70.0f;
                    objMax.y = obj->trans.y + 100.0f;
                    objMax.z = obj->trans.z;
                    break;
                case 1:
                    objMin.x = obj->trans.x - 150.0f;
                    objMin.y = obj->trans.y - 100.0f;
                    objMin.z = obj->trans.z;
                    objMax.x = obj->trans.x + 150.0f;
                    objMax.y = obj->trans.y + 100.0f;
                    objMax.z = obj->trans.z;
                    break;

                case 4:
                    objMin.x = obj->trans.x - 70.0f;
                    objMin.y = obj->trans.y - 100.0f;
                    objMin.z = obj->trans.z;
                    objMax.x = obj->trans.x + 70.0f;
                    objMax.y = obj->trans.y + 100.0f;
                    objMax.z = obj->trans.z;
                    break;
            }

            for (j = 0; j < 2; j++) {
                if (found[j] != 0xFFFF) {
                    continue;
                }
                if ((((objMin.z <= boxMin[j].z) && (boxMax[j].z <= objMin.z)) && (boxMin[j].x < objMax.x)) && (boxMax[j].x > objMin.x)) {
                    out[j] = obj;
                    found[j] = obj->work[1];
                    if (notify == 1) {
                        omSetObjFlagBit(obj, 1);
                    }
                }
            }
        }
    }

    return (found[1] << 16) | found[0];
}

// Which of the three lanes are taken at an object's distance.
s32 cosmicCoaster_LaneMaskGet(omObjData *obj, s32 arg1, omObjData *target) {
    s32 mask = 0;
    CcLitObj **list;
    CcLitObj *lit;
    s32 i;

    if (target == NULL) {
        return 0;
    }
    list = omGetGroupMemberList(((s16 *)obj->data)[0]);
    for (i = 0; i < 55; i++) {
        if (list[i] == NULL) {
            continue;
        }
        lit = list[i];
        if (lit->kind != 0 && lit->kind != 1 && lit->kind != 4) {
            continue;
        }
        if (lit->trans.z != target->trans.z) {
            continue;
        }
        switch (lit->kind) {
            case 0:
                if (lit->trans.x < 0.0f) {
                    mask |= 0x20;
                }
                if (lit->trans.x == 0.0f) {
                    mask |= 8;
                }
                if (lit->trans.x > 0.0f) {
                    mask |= 2;
                }
                break;
            case 1:
                if (lit->trans.x < 0.0f) {
                    mask |= 0x28;
                }
                if (lit->trans.x > 0.0f) {
                    mask |= 0xA;
                }
                break;
            case 4:
                if (lit->trans.x < 0.0f) {
                    mask |= 0x10;
                }
                if (lit->trans.x == 0.0f) {
                    mask |= 4;
                }
                if (lit->trans.x > 0.0f) {
                    mask |= 1;
                }
                break;
        }
    }
    return mask;
}
