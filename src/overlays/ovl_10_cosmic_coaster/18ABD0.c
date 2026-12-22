#include "common.h"
#include "cosmicCoaster.h"
void cosmicCoaster_CartCreate(omObjData *obj, s16 side);

extern s32 cosmicCoaster_IntroObj;
extern s32 cosmicCoaster_MainUnused;
extern s16 cosmicCoaster_Winner;
void cosmicCoaster_Main(omObjData *obj);

typedef struct CosmicCoasterSlots {
    /* 0x00 */ u16 spr[6];
    /* 0x0C */ u16 shadow[6];
    /* 0x18 */ u16 timer[2];
    /* 0x1C */ u16 used[6];
} CosmicCoasterSlots;

typedef struct CosmicCoasterWork {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ f32 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
} CosmicCoasterWork;

extern s32 cosmicCoaster_ZoomTime;

typedef struct CosmicCoasterLapWork {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ char unk14[0x28];
    /* 0x3C */ f32 unk3C[2];
    /* 0x44 */ s32 unk44[2];
    /* 0x4C */ s16 unk4C[2];
} CosmicCoasterLapWork;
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
void cosmicCoaster_CourseSpawn(omObjData *);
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
    /* 0x14 */ char unk14[2];
    /* 0x16 */ s16 seg[2];
    /* 0x1A */ char unk1A[2];
    /* 0x1C */ f32 angle[2];
    /* 0x24 */ u16 count[2];
} CcSpeedMeter;
extern omObjData *cosmicCoaster_TrackObj;
extern f32 cosmicCoaster_Speed[];
void cosmicCoaster_TrackSet(s16);

void omCameraViewAddMulti(s32);
s16 HuParticleBurstCreate(s32, s32);
void HuCharTexAnimInit(void);
void CharVoiceInit(void);
void HmfLightStatSet(s32, s32, s32);
void MgFlowInit(void *);
void MgGaugeRangeSet(s32, s32, f32);
void cosmicCoaster_MainStart(omObjData *obj);
void cosmicCoaster_TrackCreate(omObjData *obj);
void cosmicCoaster_CourseCreate(omObjData *obj);
void cosmicCoaster_Cart1Create(s32 arg0);
void cosmicCoaster_Cart2Create(s32 arg0);
void cosmicCoaster_ShootingStarCreate(omObjData *obj);
extern s16 cosmicCoaster_CoinEffect;
extern u8 cosmicCoaster_FlowData[];

typedef struct CcAiNode {
    /* 0x00 */ char unk00[0x20];
    /* 0x20 */ f32 unk20;
} CcAiNode;
extern CcAiNode *cosmicCoaster_ComNode;
u32 cosmicCoaster_LaneMaskGet(omObjData *, s32, s32);

// Set up the two cameras, lights, objects and flow data.
void cosmicCoaster_Init(void) {
    omObjData *obj;
    s32 i;

    omInitObjMan(120, 0);
    omSysObjInit();
    CharVoiceInit();
    Hu3DFogSet(940, 1000, 0, 12, 55);
    cosmicCoaster_CoinEffect = HuParticleBurstCreate(0x2A9, 4);
    omCameraInitMulti(2);
    omCameraViewAddMulti(2);
    for (i = 0; i < 2; i++) {
        CZoomM[i] = 1400.0f;
        CRotM[i].x = -8.0f;
        CRotM[i].y = 180.0f;
        CRotM[i].z = 0.0f;
        CenterM[i].x = 0.0f;
        CenterM[i].y = 200.0f;
        CenterM[i].z = 0.0f;
        Hu3DCamSetPerspective(i, 60.0f, 80.0f, 20000.0f);
    }
    ScissorSet(0, 0.0f, 0.0f, 144.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 320.0f, 480.0f, 511.0f);
    ScissorSet(1, 176.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 960.0f, 480.0f, 511.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 2;
    omSetStatBit(obj, 0xA0);
    HmfLightMaxSet(3);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, 3.0f, 89.0f, 80.0f);
    HmfLightStatSet(1, 1, 1);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(3, -115.0f, 6.0f, -33.0f);
    HmfLightStatSet(2, 1, 1);
    omAddObj(0, 0, 0, -1, cosmicCoaster_MainStart);
    cosmicCoaster_TrackObj = omAddObj(20, 8, 0, -1, cosmicCoaster_TrackCreate);
    cosmicCoaster_CourseObj = omAddObj(20, 55, 0, -1, cosmicCoaster_CourseCreate);
    cosmicCoaster_CartObj[0] = omAddObj(10, 9, 14, -1, (void *)cosmicCoaster_Cart1Create);
    cosmicCoaster_CartObj[1] = omAddObj(10, 9, 14, -1, (void *)cosmicCoaster_Cart2Create);
    omSetStat(cosmicCoaster_CourseObj, 0x100);
    omAddObj(40, 0, 0, -1, cosmicCoaster_ShootingStarCreate);
    MgFlowInit(cosmicCoaster_FlowData);
    MgGaugeRangeSet(0, 0, 130.0f);
    MgGaugeRangeSet(1, 0, 130.0f);
    HuCharTexAnimInit();
}

// Reset the main object's values.
void cosmicCoaster_MainStart(omObjData *obj) {
    cosmicCoaster_MainUnused = 0;
    cosmicCoaster_IntroObj = 0;
    cosmicCoaster_Winner = -1;
    obj->func = cosmicCoaster_Main;
}

typedef struct CcCartWork {
    /* 0x00 */ s16 group;
    /* 0x02 */ s16 player1;
    /* 0x04 */ s16 player2;
    /* 0x06 */ u16 state;
    /* 0x08 */ f32 z;
} CcCartWork;
extern u8 cosmicCoaster_WinnerPlayers[2];
extern u16 cosmicCoaster_ExitFlag;
extern u16 cosmicCoaster_CoinsGiven;
typedef struct CoasterCamStep {
    /* 0x00 */ u16 time;
    /* 0x04 */ f32 zoom;
    /* 0x08 */ Vec rot;
    /* 0x14 */ Vec center;
} CoasterCamStep;
extern u16 cosmicCoaster_IntroState;
u8 MgFlowUpdate(void);
void MgFlowStateSet(s32);
void cosmicCoaster_Exit(void);
void cosmicCoaster_IntroCamera(omObjData *obj);

// Follow the flow state: camera intro, deciding the winner, coins and leaving.
void cosmicCoaster_Main(omObjData *obj) {
    CcCartWork *work;
    CcCartWork *other;
    s32 mask;
    s32 i;

    if (cosmicCoaster_ExitFlag == 0) {
        switch (MgFlowUpdate()) {
            case 0:
                if (cosmicCoaster_IntroObj == 0) {
                    cosmicCoaster_IntroState = 0;
                    cosmicCoaster_IntroObj = (s32)omAddObj(4, 0, 0, -1, cosmicCoaster_IntroCamera);
                }
                break;
            case 2:
                mask = 0;
                for (i = 0; i < 2; i++) {
                    work = cosmicCoaster_CartObj[i]->data;
                    if (work->state == 1) {
                        mask |= work->state << i;
                    }
                }
                if (mask == 1 || mask == 2) {
                    cosmicCoaster_Winner = mask - 1;
                } else if (mask == 3) {
                    work = cosmicCoaster_CartObj[0]->data;
                    other = cosmicCoaster_CartObj[1]->data;
                    if (work->z > other->z) {
                        cosmicCoaster_Winner = 0;
                    } else if (work->z < other->z) {
                        cosmicCoaster_Winner = 1;
                    } else {
                        cosmicCoaster_Winner = rand8() & 1;
                    }
                } else {
                    break;
                }
                MgFlowStateSet(3);
                break;
            case 1:
            case 4:
                break;
            case 3:
                work = cosmicCoaster_CartObj[cosmicCoaster_Winner]->data;
                cosmicCoaster_WinnerPlayers[0] = work->player1;
                cosmicCoaster_WinnerPlayers[1] = work->player2;
                if (cosmicCoaster_CoinsGiven == 0) {
                    GwPlayer[work->player1].bonusCoin = 10;
                    GwPlayer[work->player2].bonusCoin = 10;
                    cosmicCoaster_CoinsGiven = 1;
                }
                break;
            case 5:
                WipeCreateOut(0, 20);
                cosmicCoaster_ExitFlag = 1;
                break;
        }
    } else if (WipeStatGet() == 0) {
        cosmicCoaster_Exit();
        HuAudSeqFadeOut(30);
        HuAudFXFadeOutAll(30);
    }
}

typedef struct CcHudWork {
    /* 0x00 */ s16 frame[2];
    /* 0x04 */ s16 label[2];
    /* 0x08 */ s16 bar[2];
    /* 0x0C */ s16 face[4];
    /* 0x14 */ s16 title;
    /* 0x16 */ s16 unk16[2];
    /* 0x1A */ char unk1A[2];
    /* 0x1C */ f32 unk1C[2];
    /* 0x24 */ s16 unk24[2];
} CcHudWork; // sizeof 0x28
typedef struct CcCartPlayers {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ s16 player[2];
} CcCartPlayers;
extern s32 cosmicCoaster_FaceFile[];
void espAttrSet(u16, u16);
void cosmicCoaster_TrackUpdate(void);

// Create the track pieces of both teams and the progress display.
void cosmicCoaster_TrackCreate(omObjData *obj) {
    CcHudWork *work;
    s16 faces[4];
    s16 frameFile;
    s16 labelFile;
    s16 barFile;
    s16 titleFile;
    s16 color;
    s32 i;
    s32 j;
    s16 x;

    omSetStat(obj, 0x100);
    work = obj->data = HuMemAllocTag(sizeof(CcHudWork), 0x7918);
    frameFile = espFileLoad(0x31000E);
    labelFile = espFileLoad(0x31000F);
    barFile = espFileLoad(0x310011);
    titleFile = espFileLoad(0x310010);
    for (i = 0; i < 4; i++) {
        faces[i] = espFileLoad(cosmicCoaster_FaceFile[GwPlayer[((CcCartPlayers *)cosmicCoaster_CartObj[i / 2]->data)->player[i % 2]].chr]);
    }
    work->title = InitEspriteSlot(titleFile, 0, 0);
    espPosSet(work->title, 160, 40);
    espPriSet(work->title, 0x80C8);
    for (i = 0; i < 2; i++) {
        color = 2;
        if (i == 0) {
            color = 1;
        }
        work->frame[i] = InitEspriteSlot(frameFile, 0, 0);
        espPosSet(work->frame[i], i * 160 + 80, 120);
        espAttrSet(work->frame[i], 0x4000);
        espPriSet(work->frame[i], 0x8190);
        work->label[i] = InitEspriteSlot(labelFile, 0, 0);
        espPosSet(work->label[i], i * 15 + 153, 120);
        espPriSet(work->label[i], 0x812C);
        work->bar[i] = InitEspriteSlot(barFile, 0, 0);
        espPosSet(work->bar[i], i * 18 + 151, 204);
        espPriSet(work->bar[i], 0x8064);
        for (j = 0; j < 2; j++) {
            work->face[i * 2 + j] = InitEspriteSlot(faces[i * 2 + j], 0, 0);
            espPriSet(work->face[i * 2 + j], 0x8032);
        }
        x = i * 18 + 151;
        espPosSet(work->face[0], x, 196);
        espPosSet(work->face[1], x, 196);
        for (j = 0; j < 4; j++) {
            if (i == 0 && j == 0) {
                obj->model[0] = ModelRead3(0x310000, 0x20699);
            } else {
                obj->model[i * 4 + j] = Hu3DModelLink(obj->model[0]);
            }
            Hu3DModelCameraSet(obj->model[i * 4 + j], color);
        }
        work->unk1C[i] = 3300.0f;
        work->unk16[i] = 0;
        work->unk24[i] = 0;
    }
    cosmicCoaster_TrackSet(0);
    cosmicCoaster_TrackSet(1);
    obj->func = (void *)cosmicCoaster_TrackUpdate;
}

// Move the track under both carts and the progress markers.
void cosmicCoaster_TrackUpdate(void) {
    CcSpeedMeter *meter = cosmicCoaster_TrackObj->data;
    CosmicCoasterWork *work;
    s16 x;
    s32 y;
    s32 i;

    for (i = 0; i < 2; i++) {
        work = cosmicCoaster_CartObj[i]->data;
        meter->angle[i] += cosmicCoaster_Speed[i] / 1.08f;
        cosmicCoaster_TrackSet(i);
        x = i * 18 + 151;
        y = 204.0f - work->unk08 / 63000.0f * 164.0f;
        espPosSet(meter->needle[i], x, y);
        espPosSet(meter->marks[i][0], x, y - 8);
        espPosSet(meter->marks[i][1], x, y + 8);
    }
}

// Place the four track pieces of one team.
void cosmicCoaster_TrackSet(s16 lane) {
    /* the first two reads go through an s32 copy of lane to match */
    s32 l = lane;
    CcSpeedMeter *meter = cosmicCoaster_TrackObj->data;
    s32 seg = meter->seg[l];
    s32 count = meter->count[l];
    s32 i;

    for (i = 0; i < 4; i++) {
        Hu3DModelPosSet(cosmicCoaster_TrackObj->model[lane * 4 + seg], 0.0f, 0.0f, meter->angle[lane] - i * 3000.0f);
        if (++count >= 23) {
            Hu3DModelAttrChange(cosmicCoaster_TrackObj->model[lane * 4 + seg], 4, 4);
        } else {
            Hu3DModelAttrChange(cosmicCoaster_TrackObj->model[lane * 4 + seg], 4, 0);
        }
        if (++seg >= 4) {
            seg -= 4;
        }
    }
    if (meter->angle[lane] >= 6300.0f) {
        meter->angle[lane] -= 3000.0f;
        if (++meter->seg[lane] >= 4) {
            meter->seg[lane] -= 4;
        }
        meter->count[lane]++;
    }
}

// Create the cart of the first team.
void cosmicCoaster_Cart1Create(s32 arg0) {
    cosmicCoaster_CartCreate(arg0, 0);
}

// Create the cart of the second team.
void cosmicCoaster_Cart2Create(s32 arg0) {
    cosmicCoaster_CartCreate(arg0, 1);
}

extern f32 cosmicCoaster_CartZ[];
typedef struct CosmicCoasterRaceData {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 player[2];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 pos[2];
    /* 0x18 */ f32 tilt[2];
    /* 0x20 */ u16 timer[2];
    /* 0x24 */ u16 flag[2];
    /* 0x28 */ u16 unk28;
    /* 0x2A */ char unk2A[2];
    /* 0x2C */ f32 unk2C[2];
    /* 0x34 */ f32 unk34[2];
    /* 0x3C */ f32 unk3C[2];
    /* 0x44 */ s32 unk44[2];
    /* 0x4C */ u16 unk4C[2];
    /* 0x50 */ s16 unk50;
    /* 0x52 */ s16 unk52;
} CosmicCoasterRaceData;
extern s32 D_800A178C_main[][6];
s16 ModelRead2(s32, s32);
s32 HuCharDataIdTableGet(s32, s32, s32);
void Hu3DModelLightCreate(s16, s32);

void Hu3DModelLightDirSet(s16, f32, f32, f32);
void cosmicCoaster_CartUpdate(omObjData *obj);

// Load a team's cart, riders and poses.
void cosmicCoaster_CartCreate(omObjData *obj, s16 side) {
    CosmicCoasterRaceData *data;
    s16 col;
    s8 chr;
    s32 i;
    s32 n;
    s32 base;

    col = 2;
    if (side == 0) {
        col = 1;
    }
    data = obj->data = HuMemAllocTag(0x54, 0x7918);
    data->unk0 = side;
    data->unk8 = data->unkC = 0.0f;
    data->unk6 = 0;
    data->unk52 = -1;
    for (n = 0, i = 0; i < 4; i++) {
        if (GwPlayer[i].group == side) {
            data->player[n++] = i;
        }
    }
    obj->model[0] = ModelRead3(0x310001, 0x206D9);
    Hu3DModelCameraSet(obj->model[0], col);
    obj->model[1] = ModelRead3(0x310002, 0x206D9);
    obj->model[2] = ModelRead3(0x310003, 0x206D9);
    Hu3DModelCameraSet(obj->model[1], col);
    Hu3DModelCameraSet(obj->model[2], col);
    Hu3DModelLightCreate(obj->model[0], 1);
    Hu3DModelLightColorSet(obj->model[0], 0, 0, 0);
    Hu3DModelLightDirSet(obj->model[0], 0.0f, -127.0f, 0.0f);
    data->unk50 = 0;
    for (i = 0; i < 2; i++) {
        if (!(GwPlayer[i].stat & 1)) {
            data->unk50 = 1;
        }
        chr = GwPlayer[data->player[i]].chr;
        base = D_800A178C_main[chr][0];
        obj->model[i + 3] = ModelRead3(base | D_800A178C_main[chr][1], 0x206D9);
        obj->model[i + 7] = ModelRead3(base | D_800A178C_main[chr][2], 0x206CD);
        HuCharTexAnimLoad(obj->model[i + 7], 2, chr, HuCharDataIdTableGet(chr, 2, 1));
        Hu3DModelDynamicFree(obj->model[i + 7]);
        Hu3DModelCameraSet(obj->model[i + 3], col);
        Hu3DModelCameraSet(obj->model[i + 7], col);
        data->unk2C[i] = 180.0f;
        Hu3DModelRotSet(obj->model[i + 3], 0.0f, 180.0f, 0.0f);
        data->unk34[i] = 125.0f;
        obj->model[i + 5] = ModelRead2(9, 0x68D);
        Hu3DModelCameraSet(obj->model[i + 5], col);
        MotionRead(obj, i, HuCharDataIdGet(chr, 0));
        MotionRead(obj, i + 2, HuCharDataIdGet(chr, 0x53));
        MotionRead(obj, i + 4, HuCharDataIdGet(chr, 0x54));
        MotionRead(obj, i + 6, HuCharDataIdGet(chr, 4));
        MotionRead(obj, i + 8, HuCharDataIdGet(chr, 1));
        MotionRead(obj, i + 10, HuCharDataIdGet(chr, 0x2F));
        MotionRead(obj, i + 12, HuCharDataIdGet(chr, 0x36));
        Hu3DMotionCopy(obj->model[i + 3], obj->motion[i + 2]);
        Hu3DMotionAttrChange(obj->model[i + 3], 2, 2);
        data->pos[i] = 0.0f;
        data->tilt[i] = 0.0f;
        data->timer[i] = 0;
        data->flag[i] = 1;
        data->unk3C[i] = 100000.0f;
        data->unk44[i] = 0;
        data->unk4C[i] = 0;
        Hu3DModelLightCreate(obj->model[i + 1], 1);
        Hu3DModelLightColorSet(obj->model[i + 1], 0, 0, 0);
        Hu3DModelLightDirSet(obj->model[i + 1], 0.0f, -127.0f, 0.0f);
        Hu3DModelLightCreate(obj->model[i + 3], 1);
        Hu3DModelLightColorSet(obj->model[i + 3], 0, 0, 0);
        Hu3DModelLightDirSet(obj->model[i + 3], 0.0f, -127.0f, 0.0f);
        obj->work[0] = 0;
    }
    Hu3DModelPosSet(obj->model[1], data->pos[0], 125.0f, cosmicCoaster_CartZ[0]);
    Hu3DModelPosSet(obj->model[2], data->pos[1], 125.0f, cosmicCoaster_CartZ[1]);
    Hu3DModelPosSet(obj->model[3], data->pos[0], data->unk34[0], cosmicCoaster_CartZ[0]);
    Hu3DModelPosSet(obj->model[4], data->pos[1], data->unk34[1], cosmicCoaster_CartZ[1]);
    obj->func = cosmicCoaster_CartUpdate;
}

extern s16 cosmicCoaster_SfxPan[];
void Hu3DModelLightColorSet(s16, u8, u8, u8);
s16 HuParticleBurstStart(s16, f32, f32, f32);
void HuAudFXPanSet(s16, s16);
s32 MgFlowStateGet(void);
void cosmicCoaster_CartGoalUpdate(omObjData *obj);
void cosmicCoaster_CartLoseUpdate(void);
void cosmicCoaster_ComLaneSelect(omObjData *);
void cosmicCoaster_ComStickGet(omObjData *obj, s16 idx, s8 *out);
void cosmicCoaster_CartLightUpdate(omObjData *obj);
u32 cosmicCoaster_CartHitCheck(s32 *, CosmicCoasterRaceData *, f32, f32, s32);

// Steering, speed, hits and coins of one cart.
void cosmicCoaster_CartUpdate(omObjData *obj) {
    s32 buf[2];
    s8 sx;
    CosmicCoasterRaceData *data;
    s32 i;
    f32 max;
    s16 pad;
    s16 col;
    u32 ret;
    s16 mdl;

    data = obj->data;
    col = 2;
    if (data->unk0 == 0) {
        col = 1;
    }
    max = 130.0f;
    cosmicCoaster_ComLaneSelect(obj);
    for (i = 0; i < 2; i++) {
        pad = GwPlayer[data->player[i]].pad;
        if (GwPlayer[data->player[i]].stat & 1) {
            cosmicCoaster_ComStickGet(obj, i, &sx);
        } else {
            sx = D_800CBB6E_main[pad];
        }
        if ((MgFlowStateGet() & 0xFF) != 2) {
            sx = 0;
        }
        data->pos[i] += sx * 0.4f;
        if (data->pos[i] < -160.0f) {
            data->pos[i] = -160.0f;
        }
        if (data->pos[i] > 160.0f) {
            data->pos[i] = 160.0f;
        }
        Hu3DModelPosSet(obj->model[i + 1], data->pos[i], 125.0f, cosmicCoaster_CartZ[i]);
        Hu3DModelPosSet(obj->model[i + 3], data->pos[i], 125.0f, cosmicCoaster_CartZ[i]);
    }
    if (cosmicCoaster_Winner == -1) {
        if ((MgFlowStateGet() & 0xFF) == 2) {
            cosmicCoaster_Speed[data->unk0] += 4.0f;
            if (cosmicCoaster_Speed[data->unk0] > max) {
                cosmicCoaster_Speed[data->unk0] = max;
            }
        }
    } else if (data->unk0 == cosmicCoaster_Winner) {
        if (data->unk8 < 63200.0f) {
            cosmicCoaster_Speed[data->unk0] += 4.0f;
            if (cosmicCoaster_Speed[data->unk0] > max) {
                cosmicCoaster_Speed[data->unk0] = max;
            }
        } else {
            cosmicCoaster_Speed[data->unk0] -= 12.0f;
            if (cosmicCoaster_Speed[data->unk0] < 0.0f) {
                cosmicCoaster_Speed[data->unk0] = 0.0f;
            }
            if (cosmicCoaster_Speed[data->unk0] == 0.0f && data->tilt[0] >= 0.0f && data->tilt[1] >= 0.0f) {
                HuAudFXStop(data->unk52);
                cosmicCoaster_CartObj[cosmicCoaster_Winner]->func = cosmicCoaster_CartGoalUpdate;
                data->unk28 = 0;
            }
        }
        Hu3DModelLightColorSet(obj->model[0], 0xFF, 0xFF, 0xFF);
        Hu3DModelLightDirSet(obj->model[0], 69.0f, 69.0f, 69.0f);
        Hu3DModelLightColorSet(obj->model[1], 0xFF, 0xFF, 0xFF);
        Hu3DModelLightDirSet(obj->model[1], 69.0f, 69.0f, 69.0f);
        Hu3DModelLightColorSet(obj->model[2], 0xFF, 0xFF, 0xFF);
        Hu3DModelLightDirSet(obj->model[2], 69.0f, 69.0f, 69.0f);
        Hu3DModelLightColorSet(obj->model[3], 0xFF, 0xFF, 0xFF);
        Hu3DModelLightDirSet(obj->model[3], 69.0f, 69.0f, 69.0f);
        Hu3DModelLightColorSet(obj->model[4], 0xFF, 0xFF, 0xFF);
        Hu3DModelLightDirSet(obj->model[4], 69.0f, 69.0f, 69.0f);
    } else {
        cosmicCoaster_Speed[data->unk0] -= 9.6f;
        if (cosmicCoaster_Speed[data->unk0] < 0.0f) {
            cosmicCoaster_Speed[data->unk0] = 0.0f;
        }
        if (cosmicCoaster_Speed[data->unk0] == 0.0f && data->tilt[0] >= 0.0f && data->tilt[1] >= 0.0f) {
            HuAudFXStop(data->unk52);
            cosmicCoaster_CartObj[cosmicCoaster_Winner ^ 1]->func = (omObjFunc)cosmicCoaster_CartLoseUpdate;
        }
    }
    data->unkC = data->unk8;
    data->unk8 += cosmicCoaster_Speed[data->unk0] / 1.08f;
    if (data->unk8 >= 63000.0f) {
        data->unk6 = 1;
    }
    for (i = 0; i < 2; i++) {
        if (data->tilt[i] < 0.0f) {
            data->flag[i] ^= 1;
            if (data->timer[i] == 0) {
                data->tilt[i] += 10.0f;
            } else {
                data->timer[i]--;
            }
        } else {
            data->flag[i] = 1;
            Hu3DMotionShiftSet(obj->model[i + 3], HmfModelData[obj->motion[i + 2]].unk02, 0, 6, 0);
        }
        if (data->flag[i] != 0) {
            Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
            Hu3DModelAttrChange(obj->model[i + 3], 4, 0);
        } else {
            Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
            Hu3DModelAttrChange(obj->model[i + 3], 4, 4);
        }
    }
    ret = cosmicCoaster_CartHitCheck(buf, data, data->unk8, data->unkC, 1);
    if ((ret & 0xFFFF) != 0xFFFF) {
        if ((ret & 0xFFFF) == 4) {
            HuAudFXPanSet(HuAudFXPlay(9), cosmicCoaster_SfxPan[data->unk0]);
            GwPlayer[data->player[0]].gameCoin += 1;
            GwPlayer[data->player[1]].gameCoin += 1;
            mdl = HuParticleBurstStart(cosmicCoaster_CoinEffect, 0.0f, 0.0f, 0.0f);
            if (mdl >= 0) {
                Hu3DModelCameraSet(mdl, col);
                Hu3DModelPosSet(mdl, data->pos[0], 270.0f, -100.0f);
                Hu3DModelScaleSet(mdl, 2.0f, 2.0f, 2.0f);
            }
        } else {
            HuAudFXPanSet(HuAudFXPlayPlayerChecked(0x373, data->player[0]), cosmicCoaster_SfxPan[data->unk0]);
            cosmicCoaster_Speed[data->unk0] *= 0.3f;
            data->tilt[0] = -50.0f;
            data->timer[0] = 10;
            Hu3DMotionCopy(obj->model[3], obj->motion[4]);
            omVibrate(data->player[0], 0x14, 0, 0x14);
        }
    }
    if ((ret >> 16) != 0xFFFF) {
        if ((ret >> 16) == 4) {
            HuAudFXPanSet(HuAudFXPlay(9), cosmicCoaster_SfxPan[data->unk0]);
            GwPlayer[data->player[0]].gameCoin += 1;
            GwPlayer[data->player[1]].gameCoin += 1;
            mdl = HuParticleBurstStart(cosmicCoaster_CoinEffect, 0.0f, 0.0f, 0.0f);
            if (mdl >= 0) {
                Hu3DModelCameraSet(mdl, col);
                Hu3DModelPosSet(mdl, data->pos[1], 270.0f, 100.0f);
                Hu3DModelScaleSet(mdl, 2.0f, 2.0f, 2.0f);
            }
        } else {
            HuAudFXPanSet(HuAudFXPlayPlayerChecked(0x373, data->player[1]), cosmicCoaster_SfxPan[data->unk0]);
            cosmicCoaster_Speed[data->unk0] *= 0.3f;
            data->tilt[1] = -50.0f;
            data->timer[1] = 10;
            Hu3DMotionCopy(obj->model[4], obj->motion[5]);
            omVibrate(data->player[1], 0x14, 0, 0x14);
        }
    }
    Hu3DModelRotSet(obj->model[1], data->tilt[0], 180.0f, 0.0f);
    Hu3DModelRotSet(obj->model[3], data->tilt[0], 180.0f, 0.0f);
    Hu3DModelRotSet(obj->model[2], data->tilt[1], 180.0f, 0.0f);
    Hu3DModelRotSet(obj->model[4], data->tilt[1], 180.0f, 0.0f);
    if (cosmicCoaster_Speed[data->unk0] > 0.0f && data->unk52 == -1) {
        data->unk52 = HuAudFXPlay(0x372);
        HuAudFXPanSet(data->unk52, cosmicCoaster_SfxPan[data->unk0]);
    }
    cosmicCoaster_CartLightUpdate(obj);
}

extern s32 D_800A178C_main[][6];
extern f32 cosmicCoaster_JumpVelX[2];
extern f32 cosmicCoaster_JumpVelY[2];
extern s32 cosmicCoaster_GoalWait;
extern omObjData *cosmicCoaster_CameraObj;
extern omObjData *cosmicCoaster_OtherCart;
void cosmicCoaster_CameraFollow(void);
void cosmicCoaster_CameraZoomIn(omObjData *obj);

// The winners' cart stops and the two riders jump out and pose.
void cosmicCoaster_CartGoalUpdate(omObjData *obj) {
    f32 z[2];
    CosmicCoasterRaceData *data;
    s32 i;
    s16 tmp;

    z[0] = -100.0f;
    z[1] = 100.0f;
    data = obj->data;
    switch (data->unk28) {
        case 0:
            data->unk28 = 1;
            cosmicCoaster_GoalWait = 30;
            break;
        case 1:
            if (cosmicCoaster_GoalWait != 0) {
                if (--cosmicCoaster_GoalWait == 0) {
                    Hu3DMotionCopy(obj->model[3], obj->motion[8]);
                    Hu3DMotionCopy(obj->model[4], obj->motion[9]);
                    Hu3DMotionAttrChange(obj->model[3], 3, 2);
                    Hu3DMotionAttrChange(obj->model[4], 3, 2);
                }
            } else {
                for (i = 0; i < 2; i++) {
                    if (data->unk2C[i] < 270.0f) {
                        data->unk2C[i] += 8.0f;
                        if (data->unk2C[i] > 270.0f) {
                            data->unk2C[i] = 270.0f;
                        }
                    } else {
                        cosmicCoaster_CameraObj = omAddObj(40, 0, 0, -1, (void (*)(omObjData *))cosmicCoaster_CameraFollow);
                        data->unk28 = 2;
                        Hu3DModelAttrChange(obj->model[i + 3], 4, 4);
                        Hu3DModelAttrChange(obj->model[i + 7], 4, 0);
                        tmp = obj->model[i + 3];
                        obj->model[i + 3] = obj->model[i + 7];
                        obj->model[i + 7] = tmp;
                        Hu3DModelPosSet(obj->model[i + 3], data->pos[i], data->unk34[i], z[i]);
                        Hu3DModelRotSet(obj->model[i + 3], 0.0f, data->unk2C[i], 0.0f);
                        Hu3DMotionCopy(obj->model[3], obj->motion[0]);
                        Hu3DMotionCopy(obj->model[4], obj->motion[1]);
                    }
                    Hu3DModelRotSet(obj->model[i + 3], 0.0f, data->unk2C[i], 0.0f);
                }
            }
            break;
        case 2:
            for (i = 0; i < 2; i++) {
                data->pos[i] -= 20.0f;
                if (data->pos[i] < -160.0f) {
                    data->pos[i] = -160.0f;
                }
                Hu3DModelPosSet(obj->model[i + 1], data->pos[i], data->unk34[i], z[i]);
                Hu3DModelPosSet(obj->model[i + 3], data->pos[i], data->unk34[i], z[i]);
            }
            if (data->pos[0] == -160.0f && data->pos[1] == -160.0f) {
                data->unk28 = 3;
                Hu3DMotionCopy(obj->model[3], obj->motion[6]);
                Hu3DMotionCopy(obj->model[4], obj->motion[7]);
                Hu3DMotionAttrChange(obj->model[3], 2, 0);
                Hu3DMotionAttrChange(obj->model[4], 2, 0);
                for (i = 0; i < 2; i++) {
                    cosmicCoaster_JumpVelY[i] = 70.0f;
                }
                cosmicCoaster_JumpVelX[0] = -17.0f;
                cosmicCoaster_JumpVelX[1] = -12.0f;
            }
            break;
        case 3:
            for (i = 0; i < 2; i++) {
                data->pos[i] += cosmicCoaster_JumpVelX[i];
                data->unk34[i] += cosmicCoaster_JumpVelY[i];
                cosmicCoaster_JumpVelY[i] -= 10.0f;
                if (data->unk34[i] < 125.0f) {
                    data->unk34[i] = 125.0f;
                    data->unk28 = 4;
                    omDelObj(cosmicCoaster_CameraObj);
                    cosmicCoaster_CameraObj = omAddObj(40, 0, 0, -1, cosmicCoaster_CameraZoomIn);
                    Hu3DMotionCopy(obj->model[3], obj->motion[8]);
                    Hu3DMotionCopy(obj->model[4], obj->motion[9]);
                }
                Hu3DModelPosSet(obj->model[i + 3], data->pos[i], data->unk34[i], z[i]);
                Hu3DModelAttrChange(obj->model[i + 5], 4, 0);
                Hu3DModelPosSet(obj->model[i + 5], data->pos[i], 125.0f, z[i]);
            }
            break;
        case 4:
            for (i = 0; i < 2; i++) {
                data->unk2C[i] += 8.0f;
                if (data->unk2C[i] >= 360.0f) {
                    data->unk2C[0] = 0.0f;
                    data->unk28 = 5;
                }
                Hu3DModelRotSet(obj->model[i + 3], 0.0f, data->unk2C[i], 0.0f);
            }
            break;
        case 5:
            if (cosmicCoaster_CameraObj->work[0] == 1) {
                data->unk28 = 6;
                omDelObj(cosmicCoaster_CameraObj);
            }
            break;
        case 6:
            cosmicCoaster_OtherCart = cosmicCoaster_CartObj[cosmicCoaster_Winner ^ 1];
            for (i = 0; i < 2; i++) {
                Hu3DMotionShiftSet(obj->model[i + 3], HmfModelData[obj->motion[i + 10]].unk02, 0, 6, 0);
                Hu3DMotionShiftSet(cosmicCoaster_OtherCart->model[i + 3], HmfModelData[cosmicCoaster_OtherCart->motion[i + 12]].unk02, 0, 6, 0);
                CharVoicePlay(D_800A178C_main[GwPlayer[data->player[0]].chr][0] | 0x2F);
                CharVoicePlay(D_800A178C_main[GwPlayer[data->player[1]].chr][0] | 0x2F);
            }
            cosmicCoaster_OtherCart->work[0] = 1;
            cosmicCoaster_OtherCart->work[1] = 45;
            MgFlowStateSet(4);
            data->unk28 = 7;
            break;
    }
}

// Slide the winners' camera sideways toward their pose.
void cosmicCoaster_CameraFollow(void) {
    CosmicCoasterLapWork *work = cosmicCoaster_CartObj[cosmicCoaster_Winner]->data;

    if (CenterM[cosmicCoaster_Winner].x > work->unk10) {
        CenterM[cosmicCoaster_Winner].x -= 20.0f;
        if (CenterM[cosmicCoaster_Winner].x < work->unk10) {
            CenterM[cosmicCoaster_Winner].x = work->unk10;
        }
    }
}

// Zoom the winners' camera in for a number of frames.
void cosmicCoaster_CameraZoomIn(omObjData *obj) {
    if (cosmicCoaster_ZoomTime != 0) {
        CZoomM[cosmicCoaster_Winner] -= 30.0f;
        cosmicCoaster_ZoomTime--;
    } else {
        obj->work[0] = 1;
    }
}

// Do nothing: the losing cart is no longer updated.
void cosmicCoaster_CartLoseUpdate(void) {
}

// Computer players: look for the next obstacles and choose a free lane.
void cosmicCoaster_ComLaneSelect(omObjData *obj) {
    u8 lanes[3];
    u8 open[3];
    f32 lanePos[3] = { -160.0f, 0.0f, 160.0f };
    f32 offset[2] = { -100.0f, 100.0f };
    s32 nodes[2];
    CosmicCoasterRaceData *data = obj->data;
    f32 ahead;
    s32 node;
    u32 bits;
    s32 i;
    s32 j;
    u8 count;

    ahead = cosmicCoaster_Speed[data->unk0] / 1.08f * 15.0f;
    nodes[0] = nodes[1] = 0;
    cosmicCoaster_CartHitCheck(nodes, data, ahead + data->unk8, data->unk8, 0);
    for (i = 0; i < 2; i++) {
        if (data->unk4C[i] == 0) {
            node = nodes[i];
            if (node != 0) {
                data->unk44[i] = node;
                bits = cosmicCoaster_LaneMaskGet(obj, i, node);
                data->unk4C[i] = 1;
                lanes[0] = (bits & 0x30) >> 4;
                lanes[1] = (bits & 0xC) >> 2;
                lanes[2] = bits & 3;
                count = 0;
                for (j = 0; j < 3; j++) {
                    if (lanes[j] < 2) {
                        open[count++] = j;
                    }
                }
                if (data->unk3C[i] == 100000.0f) {
                    if (count == 1) {
                        data->unk3C[i] = lanePos[open[0]];
                    } else {
                        data->unk3C[i] = lanePos[open[(u8)(rand8() % count)]];
                    }
                }
            }
        } else {
            cosmicCoaster_ComNode = (CcAiNode *)data->unk44[i];
            if (data->unk8 - offset[i] - 30.0f > ((CcAiNode *)data->unk44[i])->unk20) {
                data->unk44[i] = 0;
                data->unk3C[i] = 100000.0f;
                data->unk4C[i] = 0;
            }
        }
    }
}

typedef struct CcAiWork {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 player[2];
    /* 0x06 */ char unk06[0xA];
    /* 0x10 */ f32 pos[2];
    /* 0x18 */ char unk18[0x24];
    /* 0x3C */ f32 target[2];
    /* 0x44 */ char unk44[0xC];
    /* 0x50 */ u16 unk50;
} CcAiWork;

// Computer player: stick value that steers toward the chosen lane.
void cosmicCoaster_ComStickGet(omObjData *obj, s16 idx, s8 *out) {
    CcAiWork *work = obj->data;
    s8 speed;
    f32 margin;
    f32 diff;

    *out = 0;
    if (work->target[idx] == 100000.0f) {
        return;
    }
    if (work->unk50 == 1) {
        speed = 70;
        margin = 4.0f;
    } else {
        switch (GwPlayer[work->player[idx]].cpu_difficulty) {
            case 0:
                speed = rand8() % 13 + 58;
                margin = 2.0f;
                break;
            case 1:
                speed = rand8() % 10 + 62;
                margin = 2.0f;
                break;
            case 2:
                speed = (rand8() & 7) + 66;
                margin = 3.0f;
                break;
            case 3:
                speed = 70;
                margin = 4.0f;
                break;
        }
    }
    if (speed > 70) {
        speed = 70;
    }
    if (work->pos[idx] > work->target[idx]) {
        diff = work->pos[idx] - work->target[idx];
        if (diff > 10.0f) {
            *out = -speed;
        } else if (!(diff < margin)) {
            *out = -speed / 2;
        } else {
            work->target[idx] = 100000.0f;
        }
    } else if (work->pos[idx] < work->target[idx]) {
        diff = work->pos[idx] - work->target[idx];
        if (diff < -10.0f) {
            *out = speed;
        } else if (!(diff < -margin)) {
            *out = speed / 2;
        } else {
            work->target[idx] = 100000.0f;
        }
    } else {
        work->target[idx] = 100000.0f;
    }
}

extern CoasterCamStep cosmicCoaster_IntroStepTbl[];
extern f32 cosmicCoaster_IntroZoom;
extern f32 cosmicCoaster_IntroRotStepX;
extern f32 cosmicCoaster_IntroRotStepY;
extern f32 cosmicCoaster_IntroRotStepZ;
extern f32 cosmicCoaster_IntroCenterStepX;
extern f32 cosmicCoaster_IntroCenterStepY;
extern f32 cosmicCoaster_IntroCenterStepZ;
extern s32 cosmicCoaster_IntroTime;
extern s32 cosmicCoaster_IntroStep;

// Move both cameras through the opening views, then start the game.
void cosmicCoaster_IntroCamera(omObjData *obj) {
    s32 i;

    switch (cosmicCoaster_IntroState) {
        case 0:
            WipeCreateIn(0xFF, 16);
            cosmicCoaster_IntroState = 1;
            break;
        case 1:
            if (WipeStatGet() == 0) {
                cosmicCoaster_IntroState = 2;
                cosmicCoaster_IntroStep = 0;
                cosmicCoaster_IntroZoom = CZoomM[0];
                cosmicCoaster_IntroRotStepX = (cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].rot.x - -8.0f) / 30.0f;
                cosmicCoaster_IntroRotStepY = (cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].rot.y - 180.0f) / 30.0f;
                cosmicCoaster_IntroRotStepZ = (cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].rot.z - 0.0f) / 30.0f;
                cosmicCoaster_IntroCenterStepX = (cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].center.x - 0.0f) / 30.0f;
                cosmicCoaster_IntroCenterStepY = (cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].center.y - 200.0f) / 30.0f;
                cosmicCoaster_IntroCenterStepZ = (cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].center.z - 0.0f) / 30.0f;
                cosmicCoaster_IntroTime = cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].time;
            }
            break;
        case 2:
            if (--cosmicCoaster_IntroTime != 0) {
                for (i = 0; i < 2; i++) {
                    CRotM[i].x += cosmicCoaster_IntroRotStepX;
                    CRotM[i].y += cosmicCoaster_IntroRotStepY;
                    CRotM[i].z += cosmicCoaster_IntroRotStepZ;
                    CenterM[i].x += cosmicCoaster_IntroCenterStepX;
                    CenterM[i].y += cosmicCoaster_IntroCenterStepY;
                    CenterM[i].z += cosmicCoaster_IntroCenterStepZ;
                    if (CRotM[i].y > 90.0f) {
                        CZoomM[i] = cosmicCoaster_IntroZoom + fabs(sindf(CRotM[i].y)) * cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].zoom;
                    } else {
                        CZoomM[i] = cosmicCoaster_IntroZoom + fabs(cosdf(CRotM[i].y)) * cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].zoom;
                    }
                }
            } else {
                for (i = 0; i < 2; i++) {
                    CRotM[i].x = cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].rot.x;
                    CRotM[i].y = cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].rot.y;
                    CRotM[i].z = cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].rot.z;
                    CenterM[i].x = cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].center.x;
                    CenterM[i].y = cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].center.y;
                    CenterM[i].z = cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].center.z;
                    if (CRotM[i].y >= 90.0f) {
                        CZoomM[i] = cosmicCoaster_IntroZoom + fabs(sindf(CRotM[i].y)) * cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].zoom;
                    } else {
                        CZoomM[i] = cosmicCoaster_IntroZoom + fabs(cosdf(CRotM[i].y)) * cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].zoom;
                    }
                }
                if (++cosmicCoaster_IntroStep == 2) {
                    cosmicCoaster_IntroState = 3;
                    HuAudSeqPlay(0x37);
                } else {
                    cosmicCoaster_IntroRotStepX = (cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].rot.x - CRotM[0].x) / 30.0f;
                    cosmicCoaster_IntroRotStepY = (cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].rot.y - CRotM[0].y) / 30.0f;
                    cosmicCoaster_IntroRotStepZ = (cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].rot.z - CRotM[0].z) / 30.0f;
                    cosmicCoaster_IntroCenterStepX = (cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].center.x - CenterM[0].x) / 30.0f;
                    cosmicCoaster_IntroCenterStepY = (cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].center.y - CenterM[0].y) / 30.0f;
                    cosmicCoaster_IntroCenterStepZ = (cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].center.z - CenterM[0].z) / 30.0f;
                    cosmicCoaster_IntroZoom = CZoomM[0];
                    cosmicCoaster_IntroTime = cosmicCoaster_IntroStepTbl[cosmicCoaster_IntroStep].time;
                }
            }
            break;
        case 3:
            omDelObj(obj);
            cosmicCoaster_IntroObj = 0;
            MgFlowStateSet(1);
            break;
    }
}

typedef struct CcLitObj {
    /* 0x00 */ char unk00[0x18];
    /* 0x18 */ Vec trans;
    /* 0x24 */ char unk24[0x1C];
    /* 0x40 */ s16 *model;
    /* 0x44 */ char unk44[0xC];
    /* 0x50 */ u32 state;
} CcLitObj;
CcLitObj **omGetGroupMemberList(s16);
f32 HuSqrtf(f32);
void Hu3DModelLightColorSet(s16, u8, u8, u8);
void Hu3DModelLightDirSet(s16, f32, f32, f32);

// Light a cart from the nearest coin.
void cosmicCoaster_CartLightUpdate(omObjData *obj) {
    CcCartWork *work = obj->data;
    CcLitObj *best = NULL;
    CcLitObj **list = omGetGroupMemberList(work->group);
    CcLitObj *lit;
    f32 minDist = 500000.0f;
    f32 dist;
    f32 nx;
    f32 ny;
    f32 nz;
    s32 i;
    u8 r;
    u8 g;
    u8 b;

    for (i = 0; i < 55; i++) {
        if (list[i] == NULL) {
            continue;
        }
        lit = list[i];
        if (lit->state != 4) {
            continue;
        }
        dist = HuSqrtf((lit->trans.x - obj->trans.x) * (lit->trans.x - obj->trans.x) + (lit->trans.y - obj->trans.y) * (lit->trans.y - obj->trans.y) + (work->z - lit->trans.z - obj->trans.z) * (work->z - lit->trans.z - obj->trans.z));
        if (dist < minDist) {
            minDist = dist;
            best = lit;
        }
    }
    if (best != NULL && minDist <= 1600.0f) {
        nx = (best->trans.x - obj->trans.x) / minDist * 127.0f;
        ny = (best->trans.y - obj->trans.y) / minDist * 127.0f;
        nz = (work->z - best->trans.z - obj->trans.z) / minDist * 127.0f;
        r = (1600.0f - minDist) * 0.159375f;
        g = (1600.0f - minDist) * 0.159375f;
        b = (1600.0f - minDist) * 0.159375f;
        Hu3DModelLightColorSet(obj->model[0], r, g, b);
        Hu3DModelLightDirSet(obj->model[0], nx, ny, nz);
        for (i = 0; i < 2; i++) {
            Hu3DModelLightColorSet(obj->model[i + 1], r, g, b);
            Hu3DModelLightDirSet(obj->model[i + 1], nx, ny, nz);
            Hu3DModelLightColorSet(obj->model[i + 3], r, g, b);
            Hu3DModelLightDirSet(obj->model[i + 3], nx, ny, nz);
        }
    } else {
        Hu3DModelLightColorSet(obj->model[0], 0, 0, 0);
        for (i = 0; i < 2; i++) {
            Hu3DModelLightColorSet(obj->model[i + 1], 0, 0, 0);
            Hu3DModelLightColorSet(obj->model[i + 3], 0, 0, 0);
        }
    }
}

typedef struct CosmicCoasterStars {
    /* 0x00 */ u16 sprA[6];
    /* 0x0C */ u16 sprB[6];
    /* 0x18 */ s16 timer[2];
    /* 0x1C */ u16 used[6];
} CosmicCoasterStars; // sizeof 0x28
void espAttrSet(u16, u16);
void espScaleSet(u16, f32, f32);
void cosmicCoaster_ShootingStarSpawn(omObjData *);

// Create the sprites of the shooting stars.
void cosmicCoaster_ShootingStarCreate(omObjData *obj) {
    CosmicCoasterStars *stars;
    s16 fileA;
    s16 fileB;
    s32 i;

    stars = obj->data = HuMemAllocTag(sizeof(CosmicCoasterStars), 31000);
    fileA = espFileLoad(0x310012);
    fileB = espFileLoad(0x310013);
    for (i = 0; i < 6; i++) {
        stars->sprA[i] = InitEspriteSlot(fileA, 0, 0);
        espPriSet(stars->sprA[i], 0x815E);
        espAttrSet(stars->sprA[i], 0x4000);
        espScaleSet(stars->sprA[i], 0.5f, 0.5f);
        espDispOff(stars->sprA[i]);
        stars->sprB[i] = InitEspriteSlot(fileB, 0, 0);
        espPriSet(stars->sprB[i], 0x815E);
        espAttrSet(stars->sprB[i], 0x4000);
        espScaleSet(stars->sprB[i], 0.5f, 0.5f);
        espDispOff(stars->sprB[i]);
        stars->used[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        stars->timer[i] = (rand8() & 0xFF) + 120;
    }
    obj->func = cosmicCoaster_ShootingStarSpawn;
}

// Take a free shooting star, or -1.
s16 cosmicCoaster_ShootingStarSlotGet(CosmicCoasterSlots *slots) {
    s16 i;

    for (i = 0; i < 6; i++) {
        if (slots->used[i] == 0) {
            slots->used[i] = 1;
            return i;
        }
    }
    return -1;
}

typedef struct CcFlyWork {
    /* 0x00 */ u16 type;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ s16 *active;
    /* 0x08 */ u16 spr;
    /* 0x0A */ u16 shadow;
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 vx;
    /* 0x18 */ f32 vy;
} CcFlyWork;

void cosmicCoaster_ShootingStarMove(omObjData *);

// Start a shooting star on each screen now and then.
void cosmicCoaster_ShootingStarSpawn(omObjData *obj) {
    CosmicCoasterSlots *slots = obj->data;
    CcFlyWork *work;
    omObjData *fly;
    f32 angle;
    f32 x;
    f32 y;
    s32 i;
    s16 slot;
    u8 r;

    for (i = 0; i < 2; i++) {
        if (--slots->timer[i] == 0) {
            slots->timer[i] = rand8() % 121 + 120;
            slot = cosmicCoaster_ShootingStarSlotGet(slots);
            if (slot != -1) {
                fly = omAddObj(0x28, 0, 0, -1, cosmicCoaster_ShootingStarMove);
                work = fly->data = HuMemAllocTag(sizeof(CcFlyWork), 0x7918);
                work->type = i;
                r = rand8();
                angle = r * rand8() % 1801;
                angle /= 10.0f;
                if (angle >= 60.0f && angle <= 120.0f) {
                    if (angle > 90.0f) {
                        angle = 120.0f;
                    } else {
                        angle = 60.0f;
                    }
                }
                x = cosdf(angle) * 160.0f;
                y = -(sindf(angle) * 160.0f + 80.0f);
                if (i == 0) {
                    if (x < -20.0f) {
                        x = -20.0f;
                    }
                    if (x > 164.0f)
                        x = 164.0f;
                } else {
                    x += 160.0f;
                    if (x < 156.0f)
                        x = 156.0f;
                    if (x > 340.0f) {
                        x = 180.0f;
                    }
                }
                if (y < -20.0f) {
                    y = -20.0f;
                }
                if (y > 80.0f) {
                    y = 80.0f;
                }
                work->x = x;
                work->y = y;
                work->vx = cosdf(angle - 180.0f) * 4.5f;
                work->vy = -sindf(angle - 180.0f) * 4.5f;
                work->active = (s16 *)&slots->used[slot];
                work->spr = slots->spr[slot];
                work->shadow = slots->shadow[slot];
                espPosSet(work->spr, work->x, work->y);
                espDispOn(work->spr);
                espPosSet(work->shadow, work->x, work->y);
                espDispOn(work->shadow);
            }
        }
    }
}

void espZRotSet(u16, f32);

// Move a shooting star until it leaves its screen.
void cosmicCoaster_ShootingStarMove(omObjData *obj) {
    CcFlyWork *work = obj->data;

    work->x += work->vx;
    work->y += work->vy;
    work->vy *= 1.0f;
    espPosSet(work->spr, work->x, work->y);
    espPosSet(work->shadow, work->x, work->y);
    espZRotSet(work->shadow, atan2df(-work->vy, work->vx) - 180.0f);
    switch (work->type) {
        case 0:
            if (work->y >= 260.0f || (work->vx < 0.0f && work->x < -20.0f) || (work->vy >= 0.0f && work->x > 164.0f)) {
                espDispOff(work->spr);
                espDispOff(work->shadow);
                *work->active = 0;
                omDelObj(obj);
            }
            break;
        case 1:
            if (work->y >= 260.0f || (work->vx < 0.0f && work->x < 156.0f) || (work->vy >= 0.0f && work->x > 324.0f)) {
                espDispOff(work->spr);
                espDispOff(work->shadow);
                *work->active = 0;
                omDelObj(obj);
            }
            break;
    }
}
