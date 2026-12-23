#include "common.h"
#include "bowserToss.h"

extern s32 bowserToss_Bowser;

extern u8 D_800D2008_main;

extern BowserTossMeter *bowserToss_Meter;

f32 bowserToss_AngleApproach(f32, f32, f32);

extern BowserTossEntry *bowserToss_Thrower;

typedef union BowserTossColor {
    struct {
        u32 r : 8;
        u32 g : 8;
        u32 b : 8;
        u32 a : 8;
    } c;
    u32 rgba;
} BowserTossColor;

void bowserToss_SceneryInit(omObjData *);
extern u16 D_800EBE28_minigame;
extern omObjData *D_800EC1C0_minigame[];

void bowserToss_MainUpdate(omObjData *);
void bowserToss_SkySpritesCreate(void);
void bowserToss_MetersCreate(void);
void bowserToss_DustCreate(void);
void bowserToss_SceneryCreate(void);
void bowserToss_BowsersCreate(void);
void bowserToss_ThrowersCreate(void);
void bowserToss_CameraInit(void);
extern s32 bowserToss_Practice;

double fmod(double, double);
void HuMtxIdentF(Mtx *);
void Hu3DMtxRotApply(Mtx *, f32, f32, f32);
void Hu3DMtxScaleApply(Mtx *, f32, f32, f32);

extern s16 bowserToss_CountSound;

extern BowserTossCamTrack *bowserToss_CameraTrack;

extern u8 D_800D1FF0_main;
extern void *HuMemAllocTag(s32 size, s16 tag);

s32 bowserToss_BillboardVtxCreate(HuSprite_Unk84_Struct *billboard, HmfData *hmf, f32 scale, u16 offsetX, u16 offsetY);
extern Gfx bowserToss_BillboardDL[];
extern s16 D_800CDD6A_main;
extern HmfModel *HmfModelData;

void bowserToss_BowserUpdate(omObjData *);
extern omObjData *bowserToss_BowserObj;

void bowserToss_BillboardFrameSet(u16 modelId, HuSprite_Unk84_Struct *billboard, u16 frame, RGBA *color);
extern BowserTossDust *bowserToss_Dust;
extern BowserTossSprites *bowserToss_Sprites;
extern omObjData *bowserToss_DustObj;
extern RGBA bowserToss_DustColor;

s32 bowserToss_SpriteDataLoad(s32 dataNum);
s32 bowserToss_BillboardCreate(HuSprite_Unk84_Struct *billboard, RGBA *color, u8 animate);
void bowserToss_DustUpdate(omObjData *);
s32 bowserToss_BillboardLink(HuSprite_Unk84_Struct *, u16, RGBA *);

extern s16 D_800EC1B8_minigame;
extern const s16 bowserToss_SoundList[];
extern const s16 bowserToss_SoundList2[];
extern omObjData *bowserToss_MainObj;
extern s32 bowserToss_Frames;
extern s32 bowserToss_StepTime;
extern s32 bowserToss_Timer;
extern s32 bowserToss_Step;
extern s32 bowserToss_Signal;
extern s32 bowserToss_Unused;
extern s16 bowserToss_NewRecord;
extern s16 bowserToss_Winner;
extern s32 bowserToss_BestDistance;
extern s32 bowserToss_Record;
extern s32 bowserToss_CrashSound;
extern u8 bowserToss_FlowData[];
extern u16 D_800EC280_minigame;
void MgFlowInit(void *);
u16 GWMgRecordGet(s32);
void omCameraViewAddMulti(s32);
void bowserToss_Start(omObjData *obj);

extern Vec bowserToss_SceneryPos[];
extern RGBA bowserToss_SignColor;
void bowserToss_SceneryUpdate(omObjData *);

extern BowserTossSkyTile bowserToss_SkyTileTbl[8];
extern f32 bowserToss_SkyScrollScale;
extern s16 bowserToss_SkyGroup[2];
double fmod(double, double);

extern omObjData *D_800EC598_minigame[];
void MgFlowStateSet(s32);
s16 bowserToss_BowsersLanded(void);
s16 bowserToss_ThrowersStopped(void);
s16 bowserToss_ThrowersDone(void);
s16 bowserToss_MetersCounted(void);
s16 bowserToss_MetersSlid(void);
void bowserToss_MetersSlide(void);
void bowserToss_ModelHmfSwap(omObjData *obj, s16 a, s16 b);
void bowserToss_MeterSet(s16 id, s32 value);
void bowserToss_CameraMoveSet(s32 cam, f32 cx, f32 cy, f32 cz, f32 rx, f32 ry, f32 rz, f32 zoom, s32 duration);
u32 bowserToss_WorkPtrGet(omObjData *obj);
void bowserToss_Leave(void);
void bowserToss_QuitCheck(omObjData *);

void bowserToss_CameraMoveSet(s32 cam, f32 cx, f32 cy, f32 cz, f32 rx, f32 ry, f32 rz, f32 zoom, s32 duration);
extern s32 bowserToss_DebugMode;
extern s32 bowserToss_DebugCamera;
extern s32 bowserToss_DebugX;
extern s32 bowserToss_DebugY;
extern s32 fontcolor;

extern s16 bowserToss_GroundModelTbl[][5];
extern RGBA bowserToss_SignNumberColor;
void Hu3DModelAttrChange(s16, s32, s32);
void bowserToss_SkyUpdate(s16, Vec *, Vec *);

// Set up objects, the two views and the game.
void bowserToss_Init(void) {
    omObjData *obj;
    s32 i;

    Hu3DAnimInit(50);
    omInitObjMan(50, 0);
    omSysObjInit();
    HmfSprInit(16);
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    omSetStatBit(obj, 0xA0);
    obj->work[0] = 2;
    HmfLightColorSet(0, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, -56.0f, 50.0f, 56.0f);
    omCameraInit(2);
    omCameraViewAddMulti(2);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 120.0f);
    ScissorSet(1, 0.0f, 121.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 240.0f, 511.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 720.0f, 511.0f);
    for (i = 0; i < 2; i++) {
        Hu3DCamSetPerspective(i, 45.0f, 80.0f, 4000.0f);
    }
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    D_800EC1B8_minigame = 0;
    bowserToss_Timer = 300;
    bowserToss_StepTime = 0;
    bowserToss_Frames = 0;
    bowserToss_Step = 0;
    bowserToss_Signal = 0;
    bowserToss_Unused = 0;
    bowserToss_Winner = -1;
    bowserToss_BestDistance = 0;
    bowserToss_CountSound = -1;
    bowserToss_CrashSound = -1;
    bowserToss_Record = GWMgRecordGet(4);
    bowserToss_NewRecord = 0;
    bowserToss_MainObj = omAddObj(0x40, 0, 0, -1, bowserToss_Start);
    memset(bowserToss_FlowData, 0, 0x28);
    bowserToss_FlowData[1] = 4;
    MgFlowInit(bowserToss_FlowData);
    bowserToss_Sprites = HuMemAllocTag(0x20, 0x7918);
    memset(bowserToss_Sprites, 0, 0x20);
    GMesPreload(bowserToss_SoundList, 1);
    GMesPreload(bowserToss_SoundList2, 1);
}

// Create the throwers, Bowsers, scenery, meters and cameras.
void bowserToss_Start(omObjData *obj) {
    obj->func = bowserToss_MainUpdate;
    bowserToss_SkySpritesCreate();
    bowserToss_MetersCreate();
    bowserToss_DustCreate();
    bowserToss_SceneryCreate();
    bowserToss_BowsersCreate();
    bowserToss_ThrowersCreate();
    bowserToss_CameraInit();
    if (_CheckFlag(10)) {
        bowserToss_Practice = 1;
    }
}

const s16 bowserToss_SoundList[] = { -32142, -32141, -32160, -32143, -32141, 0 };

const s16 bowserToss_SoundList2[] = { -32155, -32152, -32147, -32152, -32142, -32153, 0, 0, 0, 0 };

// Run the start, the 10 seconds, the distances and the result.
void bowserToss_MainUpdate(omObjData *obj) {
    switch (bowserToss_Step) {
        case 0:
            if (bowserToss_StepTime == 2) {
                WipeCreateIn(0xFF, 16);
            }
            if (bowserToss_Signal > 0) {
                bowserToss_Signal = 0;
                bowserToss_Step++;
            }
            break;
        case 1:
            GMesCreate(6);
            HuAudFXPlay(0xE);
            HuAudSeqPlay(0x30);
            bowserToss_Signal = 0;
            bowserToss_Step++;
            break;
        case 2:
            if (GMesStatGet() == 0) {
                GMesCreate(0x1A, (bowserToss_Timer + 29) / 30, 156, 32);
                MgFlowStateSet(2);
                bowserToss_Step++;
            }
            break;
        case 3:
            GMesTimerValueSet((bowserToss_Timer-- + 28) / 30);
            if (bowserToss_Timer <= 0) {
                BowserTossThrower *first = (BowserTossThrower *)bowserToss_WorkPtrGet(D_800EC598_minigame[0]);
                BowserTossThrower *second = (BowserTossThrower *)bowserToss_WorkPtrGet(D_800EC598_minigame[1]);

                first->state = 3;
                second->state = 3;
                GMesTimerEnd();
                bowserToss_StepTime = 0;
                bowserToss_Step++;
            }
            break;
        case 4:
            if (bowserToss_BowsersLanded() && bowserToss_ThrowersStopped()) {
                GMesCreate(0x11);
                MgFlowStateSet(3);
                HuAudSeqFadeOut(120);
                bowserToss_ModelHmfSwap(D_800EC598_minigame[0], 0, 10);
                bowserToss_ModelHmfSwap(D_800EC598_minigame[1], 0, 10);
                bowserToss_StepTime = 0;
                bowserToss_Step++;
            }
            break;
        case 5:
            if (GMesStatGet() == 0) {
                bowserToss_StepTime = 0;
                bowserToss_Step++;
            }
            break;
        case 6:
            if (bowserToss_StepTime >= 15) {
                BowserTossThrower *first = (BowserTossThrower *)bowserToss_WorkPtrGet(D_800EC598_minigame[0]);
                BowserTossThrower *second = (BowserTossThrower *)bowserToss_WorkPtrGet(D_800EC598_minigame[1]);
                s32 score1 = first->score;
                s32 score2 = second->score;

                if (first->score == 0.0f && second->score == 0.0f) {
                    bowserToss_Winner = -1;
                    bowserToss_BestDistance = -1;
                    first->lost = second->lost = 1;
                } else if (score1 == score2) {
                    if (rand8() & 1) {
                        score1 = score2 + 1;
                        first->score += 1.0f;
                    } else {
                        score2++;
                        second->score += 1.0f;
                    }
                }
                if (score1 > score2) {
                    bowserToss_Winner = first->id;
                    GwPlayer[first->player].bonusCoin += 10;
                    first->lost = 0;
                    second->lost = 1;
                    bowserToss_BestDistance = score1;
                } else if (score1 < score2) {
                    bowserToss_Winner = second->id;
                    GwPlayer[second->player].bonusCoin += 10;
                    first->lost = 1;
                    second->lost = 0;
                    bowserToss_BestDistance = score2;
                }
                bowserToss_MeterSet(first->id, score1);
                bowserToss_MeterSet(second->id, score2);
                bowserToss_StepTime = 0;
                bowserToss_Step++;
            }
            break;
        case 7:
            if (bowserToss_MetersCounted()) {
                if (bowserToss_CountSound != -1) {
                    HuAudFXPlay(0x4AC);
                    bowserToss_CountSound = -1;
                }
                bowserToss_MetersSlide();
                bowserToss_StepTime = 0;
                bowserToss_Step++;
            }
            break;
        case 8:
            if (bowserToss_ThrowersDone() && bowserToss_MetersSlid()) {
                if (bowserToss_Winner == -1) {
                    GMesCreate(0x20);
                    HuAudSeqPlay(0x6C);
                    bowserToss_Signal = 144;
                    MgFlowStateSet(4);
                    bowserToss_Step = 11;
                } else {
                    omObjData *winner;
                    BowserTossBowser *bowser;
                    f32 x;
                    f32 y;
                    f32 zoom;

                    if (bowserToss_Winner != 0) {
                        bowserToss_Winner = 1;
                    }
                    if (bowserToss_Record < bowserToss_BestDistance) {
                        bowserToss_Record = bowserToss_BestDistance;
                        bowserToss_MeterSet(2, bowserToss_BestDistance);
                        GWMgRecordSet(4, bowserToss_Record);
                        GMesCreate(0x1B);
                        bowserToss_NewRecord = 1;
                        bowserToss_Signal = 99;
                        bowserToss_Step = 9;
                    } else {
                        HuAudSeqPlay(0x67);
                        bowserToss_Signal = 140;
                        bowserToss_Step = 10;
                    }
                    winner = D_800EC598_minigame[bowserToss_Winner];
                    bowser = (BowserTossBowser *)bowserToss_Bowser + bowserToss_Winner;
                    bowserToss_WorkPtrGet(winner);
                    x = winner->trans.x * 0.5f + bowser->pos.x * 0.5f;
                    if (winner->trans.x != 0.0f) {
                        y = winner->trans.y * 0.5f + 100.0;
                    } else {
                        y = winner->trans.y * 0.5f + 150.0;
                    }
                    zoom = CZoom * 0.5f;
                    if (bowserToss_Winner == 1) {
                        y -= 50.0 * 0.3f;
                    }
                    bowserToss_CameraMoveSet(bowserToss_Winner, x, y, 65535.0f, 65535.0f, 65535.0f, 65535.0f, zoom, 30);
                    MgFlowStateSet(4);
                }
                bowserToss_StepTime = 0;
            }
            break;
        case 9:
            if (bowserToss_StepTime >= 75.0f) {
                bowserToss_Step = 10;
                bowserToss_StepTime = 0;
            }
            break;
        case 10:
            GMesCreate(0x16, ((BowserTossThrower *)bowserToss_WorkPtrGet(D_800EC598_minigame[bowserToss_Winner]))->chr);
            if (bowserToss_NewRecord != 0) {
                HuAudSeqPlay(0x6A);
            }
            bowserToss_StepTime = 0;
            bowserToss_Step++;
            break;
        case 11:
            if (GMesStatGet() == 0) {
                bowserToss_StepTime = 0;
                bowserToss_Step++;
            }
            break;
        case 12:
            if (bowserToss_StepTime >= 15) {
                WipeCreateOut(0, 16);
                HuAudSeqFadeOut(16);
                HuAudFXFadeOutAll(16);
                bowserToss_StepTime = 0;
                bowserToss_Step++;
            }
            break;
        default:
            if (WipeStatGet() == 0) {
                obj->func = bowserToss_Leave;
            }
            break;
    }
    bowserToss_QuitCheck(obj);
    bowserToss_Frames++;
    bowserToss_StepTime++;
}

// Leave the overlay.
void bowserToss_Leave(void) {
    HuAudSeqStop();
    omOvlReturnEx(1);
}

extern s32 bowserToss_QuitWait;
extern s16 bowserToss_QuitFadeTime[];

// Leave early when asked to.
void bowserToss_QuitCheck(omObjData *obj) {
    if (bowserToss_QuitWait != 0) {
        if (bowserToss_QuitWait == 1) {
            obj->func = (void (*)(omObjData *))bowserToss_Leave;
        }
        bowserToss_QuitWait--;
        return;
    }
    if (D_800D530C_main == 1 && WipeStatGet() == 0) {
        bowserToss_QuitWait = 16;
        WipeCreateOut(0, bowserToss_QuitFadeTime[0]);
        HuAudSeqFadeOut(bowserToss_QuitFadeTime[0]);
        HuAudFXFadeOutAll(bowserToss_QuitFadeTime[0]);
    }
}

extern s32 bowserToss_PortOrder[4];
extern Vec bowserToss_ThrowerPos[];
extern u16 D_800EC280_minigame;
extern omObjData *D_800EC598_minigame[];
void MgPhysicsInit(void);
void MgShadowTypeSet(s8);
void bowserToss_ThrowerInit(omObjData *);
void bowserToss_WorkPtrSet(omObjData *obj, u32 color);

// Choose the two players and create their objects.
void bowserToss_ThrowersCreate(void) {
    s32 chosen[2];
    BowserTossEntry *entry;
    s32 i;
    s32 j;
    s32 k;
    s32 used;
    s32 min;

    chosen[0] = -1;
    chosen[1] = -1;
    entry = bowserToss_Thrower = HuMemAllocTag(0xB8, 0x7918);
    memset(entry, 0, 0xB8);
    for (i = 0; i < 2; i++) {
        for (j = 0, min = 99; j < 4; j++) {
            used = 0;
            for (k = 0; k < i; k++) {
                if (chosen[k] == bowserToss_PortOrder[j]) {
                    used = 1;
                }
            }
            if (used == 0 && GwPlayer[bowserToss_PortOrder[j]].group < min) {
                min = GwPlayer[bowserToss_PortOrder[j]].group;
                bowserToss_Thrower[i].player = bowserToss_PortOrder[j];
            }
        }
        chosen[i] = bowserToss_Thrower[i].player;
    }
    MgShadowTypeSet(1);
    MgPhysicsInit();
    for (i = 0; i < 2; i++, entry++) {
        entry->index = i;
        D_800EC598_minigame[D_800EC280_minigame] = omAddObj(i + 16, 11, 60, -1, bowserToss_ThrowerInit);
        D_800EC598_minigame[D_800EC280_minigame]->trans.x = bowserToss_ThrowerPos[i].x;
        D_800EC598_minigame[D_800EC280_minigame]->trans.y = bowserToss_ThrowerPos[i].y;
        D_800EC598_minigame[D_800EC280_minigame]->trans.z = bowserToss_ThrowerPos[i].z;
        D_800EC598_minigame[D_800EC280_minigame]->rot.y = 90.0f;
        bowserToss_WorkPtrSet(D_800EC598_minigame[D_800EC280_minigame], (u32)entry);
        D_800EC280_minigame++;
    }
}

typedef struct BowserTossCharData {
    /* 0x00 */ char unk00[0x50];
    /* 0x50 */ u16 unk50;
    /* 0x52 */ char unk52[0x84];
    /* 0xD6 */ u16 unkD6;
    /* 0xD8 */ char unkD8[0x14];
    /* 0xEC */ s32 unkEC;
} BowserTossCharData;
extern s32 D_800A178C_main[][6];
extern s32 bowserToss_VoiceBase[];
extern f32 bowserToss_AimMin[];
extern f32 bowserToss_AimMax[];
extern s32 bowserToss_VoiceMotion[];
extern s32 bowserToss_LoseMotion[];
void MgPlayerCreate(omObjData *, s32, s32, u16, s32, s32);
void MgPlayerMotionRegisterData(omObjData *, s32, s32, s32, s32);
s32 MgPlayerMotionSet(omObjData *, s32);
void Hu3DMotionOverlaySet(s16, s16, s32);
void bowserToss_BowserInit(s16 index);
s32 bowserToss_BowserGet(s16 index);
u32 bowserToss_WorkPtrGet(omObjData *obj);
void bowserToss_ThrowerUpdate(omObjData *obj);

// Load one thrower's character and motions.
void bowserToss_ThrowerInit(omObjData *obj) {
    BowserTossThrower *thrower = (BowserTossThrower *)bowserToss_WorkPtrGet(obj);
    BowserTossCharData *data;
    s32 voice;
    s16 chr;
    s32 charDir;
    s32 extraModelFile;
    s32 modelFile;
    f32 f;
    s16 player = thrower->player;

    thrower->chr = (chr = GwPlayer[player].chr);
    thrower->pad = GwPlayer[player].pad;
    thrower->isCpu = GwPlayer[player].stat & 1;
    thrower->level = GwPlayer[player].cpu_difficulty;
    charDir = D_800A178C_main[chr][0];
    modelFile = D_800A178C_main[chr][1];
    extraModelFile = D_800A178C_main[chr][2];
    MgPlayerCreate(obj, charDir, modelFile, player, 0x289, 0x299);
    data = obj->data;
    data->unk50 &= ~1;
    data->unkEC = 0;
    obj->model[3] = ModelRead3(3, 0x68D);
    obj->model[4] = ModelRead3(4, 0x68D);
    obj->model[10] = ModelRead3(charDir | extraModelFile, 0x2AD);
    Hu3DModelCameraSet(obj->model[0], 1 << thrower->id);
    Hu3DModelCameraSet(obj->model[1], 1 << thrower->id);
    Hu3DModelCameraSet(obj->model[10], 1 << thrower->id);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 3, HuCharDataIdGet(chr, 4), 1, 19);
    MgPlayerMotionRegisterData(obj, 4, HuCharDataIdGet(chr, 0x6D), 1, 0);
    MgPlayerMotionRegisterData(obj, 5, HuCharDataIdGet(chr, 0x64), 1, 0);
    MgPlayerMotionRegisterData(obj, 6, HuCharDataIdGet(chr, 0x65), 1, 30);
    voice = rand8() & 1;
    MgPlayerMotionRegisterData(obj, 7, HuCharDataIdGet(chr, bowserToss_VoiceMotion[voice]), 1, 120);
    thrower->voice = bowserToss_VoiceBase[chr] | bowserToss_VoiceMotion[voice];
    MgPlayerMotionRegisterData(obj, 8, HuCharDataIdGet(chr, bowserToss_LoseMotion[rand8() & 1]), 1, 120);
    MgPlayerMotionSet(obj, 5);
    HmfModelData[obj->model[0]].unk02 = obj->motion[5];
    Hu3DMotionOverlaySet(obj->model[0], obj->motion[6], 1);
    HmfModelData[obj->model[0]].unk5C = 0.0f;
    HmfModelData[obj->model[0]].unk58 = 0.0f;
    thrower->aimMin = bowserToss_AimMin[chr];
    thrower->aimMax = bowserToss_AimMax[chr];
    thrower->aimRange = thrower->aimMax - thrower->aimMin;
    thrower->motionReset = 0;
    thrower->blendTime = 0;
    thrower->holding = 1;
    thrower->unused40 = 0;
    thrower->spinSpeed = 0.0f;
    thrower->score = 0.0f;
    f = thrower->jumpSpeedY = thrower->jumpSpeedX = thrower->score;
    thrower->pressCount = 0;
    thrower->lost = -1;
    thrower->time = 0;
    thrower->unused50 = 0;
    thrower->aimFrame = f;
    thrower->state = 0;
    thrower->spinSound = -1;
    thrower->spinning = 0;
    bowserToss_BowserInit(thrower->id);
    bowserToss_BowserGet(thrower->id);
    obj->func = bowserToss_ThrowerUpdate;
}

extern s32 bowserToss_WinFace[];
extern s32 bowserToss_LoseFace[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];
s32 MgStickSmooth(omObjData *, s16, s16);
u8 MgFlowStateGet(void);
void MgPlayerMotionUpdate(omObjData *);
void bowserToss_ComInput(omObjData *obj);
s32 bowserToss_DustSpawn(Vec *pos, Vec *vel, Vec *scale, f32 speed, s16 layer);

// Run one thrower: spin, let go and react.
void bowserToss_ThrowerUpdate(omObjData *obj) {
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec vel = { 0.0f, 0.0f, 0.0f };
    Vec scale = { 0.0f, 0.0f, 0.0f };
    BowserTossThrower *thrower = (BowserTossThrower *)bowserToss_WorkPtrGet(obj);
    BowserTossBowser *bowser = (BowserTossBowser *)bowserToss_BowserGet(thrower->id);
    BowserTossCharData *data = obj->data;
    HmfModel *model = &HmfModelData[obj->model[0]];
    f32 x;
    f32 y;
    f32 r;
    f32 d;
    f32 pitch;
    s32 stick;

    switch (MgFlowStateGet()) {
        case 0:
            if (thrower->state == 0) {
                if ((f32)thrower->time >= 30.0f) {
                    thrower->time = 0;
                    thrower->state = 1;
                }
            } else if (bowserToss_Thrower[0].state > 0 && bowserToss_Thrower[1].state > 0 && bowserToss_Signal <= 0) {
                bowserToss_Signal++;
            }
            break;
        case 2:
            if (thrower->isCpu != 0) {
                bowserToss_ComInput(obj);
            }
            switch (thrower->state) {
                case 1:
                    if (D_800D5558_main[thrower->pad] & 0x8000) {
                        if (MgPlayerMotionSet(obj, 4)) {
                            thrower->blendTime = 10;
                            thrower->motionReset = 1;
                            thrower->spinSpeed += 0.5f;
                            if (thrower->spinSpeed >= 45.0f) {
                                thrower->spinSpeed = 45.0f;
                            } else if (thrower->spinSpeed < 3.0f) {
                                thrower->spinSpeed = 3.0f;
                            }
                            thrower->spinning = 1;
                            model->unk5C = 0.0f;
                            thrower->state = 2;
                            thrower->spinSound = HuAudFXPlayPlayer(0x4A6, thrower->id);
                        } else {
                            thrower->spinSpeed = 0.0f;
                        }
                    }
                    break;
                case 2:
                    x = fabs(D_800CBB6E_main[thrower->pad]);
                    if (fabs(x) < 8.0) {
                        x = 0.0f;
                    } else if (x > 60.0f) {
                        x = 60.0f;
                    } else if (x < -60.0f) {
                        x = -60.0f;
                    }
                    if (x >= 8.0f) {
                        x -= 8.0f;
                    }
                    y = fabs(D_800D20A1_main[thrower->pad]);
                    if (fabs(y) < 8.0) {
                        y = 0.0f;
                    } else if (y > 60.0f) {
                        y = 60.0f;
                    } else if (y < -60.0f) {
                        y = -60.0f;
                    }
                    if (y >= 8.0f) {
                        y -= 8.0f;
                    }
                    stick = MgStickSmooth(obj, x, y);
                    x = stick >> 16;
                    y = stick & 0xFFFF;
                    r = sqrtf(x * x + y * y) / 52.0f;
                    if (r < 0.0f) {
                        r = 0.0f;
                    } else if (r > 1.0f) {
                        r = 1.0f;
                    }
                    thrower->aimFrame = r * thrower->aimRange + thrower->aimMin;
                    if (model->unk04 == 0xFF) {
                        d = model->unk58 - thrower->aimFrame;
                        if (fabs(d) < 1.75) {
                            model->unk58 = thrower->aimFrame;
                        } else if (d < 0.0f) {
                            model->unk58 += 1.75f;
                        } else {
                            model->unk58 -= 1.75f;
                        }
                    } else {
                        model->unk58 = 0.0f;
                    }
                    thrower->spinSpeed -= 0.075f;
                    r = (1.0 - bowser->power) * 2.0;
                    if (r < 1.0f) {
                        r = 1.0f;
                    } else if (r > 2.0f) {
                        r = 2.0f;
                    }
                    r *= 0.5f;
                    if (D_800D5558_main[thrower->pad] & 0x8000) {
                        thrower->spinSpeed = r + thrower->spinSpeed;
                        thrower->pressCount++;
                        if (!(thrower->pressCount & 1)) {
                            pos.x = obj->trans.x;
                            pos.y = obj->trans.y + 20.0;
                            pos.z = obj->trans.z;
                            vel.x = sindf(obj->rot.y) * 20.0 * 0.2f;
                            vel.z = cosdf(obj->rot.y) * 20.0 * 0.2f;
                            vel.y = 0.0f;
                            scale.x = scale.y = scale.z = 0.5f;
                            bowserToss_DustSpawn(&pos, &vel, &scale, 1.0f, thrower->id);
                        }
                    }
                    if (thrower->spinSpeed >= 45.0f) {
                        thrower->spinSpeed = 45.0f;
                    } else if (thrower->spinSpeed < 3.0f) {
                        thrower->spinSpeed = 3.0f;
                    }
                    model->unk44 = thrower->spinSpeed * 10.0f / 45.0f;
                    if (thrower->spinSpeed >= 0.5f && model->unk44 < 0.3f) {
                        model->unk44 = 0.3f;
                    }
                    if (model->unk44 >= 1.0f) {
                        model->unk44 = 1.0f;
                    }
                    obj->rot.y += thrower->spinSpeed;
                    if (obj->rot.y >= 360.0f) {
                        obj->rot.y -= 360.0f;
                    }
                    bowser->power = thrower->spinSpeed / 45.0f;
                    if (bowser->power >= 1.0f) {
                        bowser->power = 1.0f;
                    } else if (bowser->power < 0.0f) {
                        bowser->power = 0.0f;
                    }
                    if (thrower->spinSound != -1) {
                        pitch = (1.0 - bowser->power) * -3600.0;
                        if (obj->rot.y <= 180.0f) {
                            r = obj->rot.y - 90.0f;
                        } else {
                            r = -(obj->rot.y - 270.0f);
                        }
                        pitch += r * (1.0f / 90.0f) * 400.0f;
                        HuAudFXPitchSet(thrower->spinSound, (s16)pitch);
                    }
                    bowser->aim = (model->unk58 - thrower->aimMin) / thrower->aimRange;
                    if (bowser->aim >= 1.0f) {
                        bowser->aim = 1.0f;
                    } else if (bowser->aim < 0.0f) {
                        bowser->aim = 0.0f;
                    }
                    break;
                case 3:
                    if (thrower->spinning != 0) {
                        if (thrower->aimFrame < thrower->aimMin) {
                            thrower->aimFrame = thrower->aimMin;
                        }
                        if (model->unk04 == 0xFF) {
                            d = model->unk58 - thrower->aimFrame;
                            if (fabs(d) < 1.75) {
                                model->unk58 = thrower->aimFrame;
                            } else if (d < 0.0f) {
                                model->unk58 += 1.75f;
                            } else {
                                model->unk58 -= 1.75f;
                            }
                        } else {
                            model->unk58 = 0.0f;
                        }
                        model->unk44 = thrower->spinSpeed * 10.0f / 45.0f;
                        if (thrower->spinSpeed >= 0.5f && model->unk44 < 0.3f) {
                            model->unk44 = 0.3f;
                        }
                        if (model->unk44 >= 1.0f) {
                            model->unk44 = 1.0f;
                        }
                        bowser->power = thrower->spinSpeed / 45.0f;
                        if (bowser->power >= 1.0f) {
                            bowser->power = 1.0f;
                        } else if (bowser->power < 0.0f) {
                            bowser->power = 0.0f;
                        }
                        bowser->aim = (model->unk58 - thrower->aimMin) / thrower->aimRange;
                        if (bowser->aim >= 1.0f) {
                            bowser->aim = 1.0f;
                        } else if (bowser->aim < 0.0f) {
                            bowser->aim = 0.0f;
                        }
                        if (thrower->spinSpeed >= 45.0f) {
                            thrower->spinSpeed = 45.0f;
                        } else if (thrower->spinSpeed < 3.0f) {
                            thrower->spinSpeed = 3.0f;
                        }
                        if (thrower->spinSound != -1) {
                            pitch = (1.0 - bowser->power) * -3600.0;
                            if (obj->rot.y <= 180.0f) {
                                r = obj->rot.y - 90.0f;
                            } else {
                                r = -(obj->rot.y - 270.0f);
                            }
                            pitch += r * (1.0f / 90.0f) * 400.0f;
                            HuAudFXPitchSet(thrower->spinSound, (s16)pitch);
                        }
                        obj->rot.y += thrower->spinSpeed;
                        if (obj->rot.y >= 720.0f) {
                            obj->rot.y -= 720.0f;
                        }
                        if (obj->rot.y >= 450.0f) {
                            bowser->state = 1;
                            bowser->time = model->unk58;
                            if (thrower->spinSound != -1) {
                                HuAudFXStop(thrower->spinSound);
                            }
                            thrower->spinSound = -1;
                            HuAudFXPlayPlayerChecked(thrower->chr + 0xB0, thrower->id);
                            MgPlayerMotionSet(obj, 0);
                            HmfModelData[obj->model[0]].unk06 = 0xFF;
                            thrower->holding = 0;
                            thrower->state = 4;
                        }
                    } else {
                        thrower->state = 4;
                    }
                    break;
                case 4:
                    if (thrower->holding == 0) {
                        obj->rot.y += thrower->spinSpeed;
                        if (obj->rot.y >= 360.0f) {
                            obj->rot.y -= 360.0f;
                        }
                        if (thrower->spinSpeed != 0.0f) {
                            thrower->spinSpeed *= 0.9f;
                        }
                        if (thrower->spinSpeed <= 0.1f) {
                            thrower->spinSpeed = 0.0f;
                            thrower->state = 5;
                            thrower->time = 0;
                        }
                    } else {
                        thrower->state = 5;
                        thrower->time = 0;
                    }
                    break;
                case 5:
                    break;
            }
            break;
        case 3:
            switch (thrower->state) {
                case 5:
                    if (bowserToss_Winner == thrower->id) {
                        thrower->state = 6;
                    } else {
                        thrower->state = 9;
                    }
                case 6:
                    if (thrower->score < 400.0) {
                        thrower->state = 9;
                    } else if (thrower->score < 800.0) {
                        MgPlayerMotionSet(obj, 3);
                        thrower->jumpSpeedY = 19.0f;
                        thrower->state = 7;
                        HuAudFXPlayPlayerChecked(thrower->chr + 0x3B, thrower->id);
                        d = (thrower->score - 400.0) / 400.0;
                        thrower->jumpSpeedX = (d + 1.0) * (0.3f * 30.0);
                    } else {
                        obj->trans.x = bowser->pos.x - 500.0;
                        obj->trans.y = 700.0f;
                        MgPlayerMotionSet(obj, 3);
                        thrower->jumpSpeedY = 0.0f;
                        thrower->state = 8;
                        HuAudFXPlayPlayerChecked(thrower->chr + 0xB9, thrower->id);
                    }
                    break;
                case 7:
                    obj->trans.x += thrower->jumpSpeedX;
                    obj->trans.y += thrower->jumpSpeedY;
                    thrower->jumpSpeedY -= 1.79663f;
                    obj->rot.y = bowserToss_AngleApproach(90.0f, obj->rot.y, 10.0f);
                    if (obj->trans.y <= 0.0f) {
                        MgPlayerMotionSet(obj, 0);
                        HuAudFXPlayPlayerChecked(thrower->chr + 0x32, thrower->id);
                        obj->trans.y = 0.0f;
                        thrower->state = 9;
                    }
                    break;
                case 8:
                    obj->trans.x += 0.3f * 30.0;
                    obj->trans.y += thrower->jumpSpeedY;
                    thrower->jumpSpeedY -= 1.79663f;
                    obj->rot.y = bowserToss_AngleApproach(90.0f, obj->rot.y, 10.0f);
                    if (obj->trans.y <= 0.0f) {
                        MgPlayerMotionSet(obj, 0);
                        HuAudFXPlayPlayerChecked(thrower->chr + 0x32, thrower->id);
                        if (bowserToss_CrashSound == -1) {
                            bowserToss_CrashSound = HuAudFXPlay(0x4AA);
                        }
                        obj->trans.y = 0.0f;
                        thrower->state = 9;
                    }
                    break;
                case 9:
                    if (thrower->holding != 0) {
                        MgPlayerMotionSet(obj, 0);
                        HmfModelData[obj->model[0]].unk06 = 0xFF;
                        bowser->state = 3;
                        thrower->holding = 0;
                    }
                    obj->rot.y = bowserToss_AngleApproach(0.0f, obj->rot.y, 10.0f);
                    if (obj->rot.y < 1.0f || obj->rot.y >= 359.0f) {
                        thrower->state = 10;
                    }
                    break;
                case 10:
                    break;
            }
            break;
        case 4:
            switch (thrower->lost) {
                case 0:
                    if (MgPlayerMotionSet(obj, 7)) {
                        HuCharTexAnimLoad(obj->model[0], 2, thrower->chr, bowserToss_WinFace[thrower->chr]);
                        CharVoicePlayPanPlayer(thrower->voice, -1, thrower->id);
                        thrower->lost = -1;
                    }
                    break;
                case 1:
                    if (MgPlayerMotionSet(obj, 8)) {
                        HuCharTexAnimLoad(obj->model[0], 2, thrower->chr, bowserToss_LoseFace[thrower->chr]);
                        thrower->lost = -1;
                    }
                    break;
            }
            break;
    }
    MgPlayerMotionUpdate(obj);
    if ((thrower->blendTime != 0 || thrower->motionReset != 0) && data->unkD6 == 0) {
        model = &HmfModelData[obj->model[0]];
        if (thrower->blendTime != 0) {
            model->unk0C = thrower->blendTime;
        }
        if (thrower->blendTime == 1) {
            model->unk0E = thrower->blendTime;
        }
        if (thrower->motionReset != 0) {
            model->unk44 = 0.0f;
            model->unk50 = 0.0f;
        }
        thrower->motionReset = 0;
        thrower->blendTime = 0;
    }
    thrower->time++;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
}

extern f32 bowserToss_ComPower[];
extern f32 bowserToss_ComPowerRange[];
extern f32 bowserToss_ComFallbackSpeed[];
extern f32 bowserToss_ComDistance[];
extern s8 D_800D20A1_main[];
extern u16 D_800D5558_main[4];
extern s16 D_800CDA7C_main[];
f32 bowserToss_ComSpeedFind(f32, f32, f32);
s32 bowserToss_BowserGet(s16 index);
u32 bowserToss_WorkPtrGet(omObjData *obj);

// Computer player: make its controller input.
void bowserToss_ComInput(omObjData *obj) {
    BowserTossThrower *thrower = (BowserTossThrower *)bowserToss_WorkPtrGet(obj);
    s16 pad;
    f32 ratio;

    bowserToss_BowserGet(thrower->id);
    pad = thrower->pad;
    D_800CDA7C_main[pad] = D_800D5558_main[pad] = D_800D20A1_main[pad] = 0;
    switch (thrower->state) {
        case 1:
            thrower->comStickTilt = bowserToss_ComPower[thrower->level] + bowserToss_ComPowerRange[thrower->level] * (2.0 * (0.5 - (f32)(u8)(rand8() % 100) * 0.01));
            thrower->comSpinRatio = bowserToss_ComSpeedFind(thrower->comStickTilt, bowserToss_ComDistance[thrower->level] + (f32)(u8)(rand8() % 100) * 0.01 * 1500.0, bowserToss_ComFallbackSpeed[thrower->level]);
            D_800D5558_main[thrower->pad] |= 0x8000;
            break;
        case 2:
            D_800D20A1_main[thrower->pad] = thrower->comStickTilt * 60.0f;
            ratio = thrower->spinSpeed / 45.0f;
            if ((thrower->time & 1) && ratio < thrower->comSpinRatio) {
                D_800D5558_main[thrower->pad] |= 0x8000;
            }
            break;
    }
}

extern f32 bowserToss_LaunchPos[];

// Find the spin speed that throws about a wanted distance.
f32 bowserToss_ComSpeedFind(f32 power, f32 target, f32 fallback) {
    f32 pos[2];
    f32 vel[2];
    f32 angle;
    f32 speed;

    angle = 360.0f - power * 85.0f;
    for (speed = 0.5f; speed < 1.0f; speed += 0.01f) {
        pos[0] = bowserToss_LaunchPos[0];
        pos[1] = bowserToss_LaunchPos[1];
        vel[0] = fabs(cosdf(angle)) * speed * (0.95f * 80.0);
        vel[1] = fabs(sindf(angle)) * speed * (0.95f * 80.0);
        while (pos[1] > 0.0f) {
            pos[0] += vel[0];
            pos[1] += vel[1];
            vel[1] -= 0.65332f;
            if (vel[1] < -250.0) {
                vel[1] = -250.0f;
            }
        }
        if (target <= pos[0]) {
            return speed;
        }
    }
    for (speed = 0.5f; speed > 0.1f; speed -= 0.01f) {
        pos[0] = bowserToss_LaunchPos[0];
        pos[1] = bowserToss_LaunchPos[1];
        vel[0] = fabs(cosdf(angle)) * speed * (0.95f * 80.0);
        vel[1] = fabs(sindf(angle)) * speed * (0.95f * 80.0);
        while (pos[1] > 0.0f) {
            pos[0] += vel[0];
            pos[1] += vel[1];
            vel[1] -= 0.65332f;
            if (vel[1] < -250.0) {
                vel[1] = -250.0f;
            }
        }
        if (target <= pos[0]) {
            return speed;
        }
    }
    return fallback;
}

// 1 when both throwers have let go and stopped.
s16 bowserToss_ThrowersStopped(void) {
    s32 i;
    BowserTossEntry *entry;

    for (i = 0, entry = bowserToss_Thrower; i < 2; i++, entry++) {
        if (entry->state != 5) {
            return 0;
        }
    }
    return 1;
}

// 1 when both throwers have finished turning back.
s16 bowserToss_ThrowersDone(void) {
    s32 i;
    BowserTossEntry *entry;

    for (i = 0, entry = bowserToss_Thrower; i < 2; i++, entry++) {
        if (entry->state != 10) {
            return 0;
        }
    }
    return 1;
}

// Swap the model data of two of an object's models.
void bowserToss_ModelHmfSwap(omObjData *obj, s16 a, s16 b) {
    HmfModel *first = &HmfModelData[obj->model[a]];
    HmfModel *second = &HmfModelData[obj->model[b]];
    HmfData *hmf = first->hmf;

    first->hmf = second->hmf;
    second->hmf = hmf;
}

// Create the two Bowsers.
void bowserToss_BowsersCreate(void) {
    BowserTossInit *p;
    s32 i;

    p = (BowserTossInit *)(bowserToss_Bowser = (s32)HuMemAllocTag(0xC8, 0x7918));
    memset(p, 0, 0xC8);
    for (i = 0; i < 2; i++, p++) {
        p->obj = 0;
        p->anim = 0;
        p->bobAngle = 0;
        p->bobSpeed = 120.0f;
        p->bobHeight = 0;
        p->bobBaseY = 0;
        p->flySound = -1;
        p->flyPitch = 0;
        p->fallTime = 0;
    }
    bowserToss_BowserObj = omAddObj(0x14, 0, 0, -1, bowserToss_BowserUpdate);
}

BowserTossAnimBuf *bowserToss_HookAnimCreate(s16 model, s16 step, void *motion, s16 alt, s16 keepModel);
void bowserToss_HookAnimFree(BowserTossBuffers *buffers);
void Hu3DModelHookSet(s16, s16, char *);

// Load one Bowser and record the path of the thrower's hand.
void bowserToss_BowserInit(s16 index) {
    BowserTossBowser *bowser = ((BowserTossBowser *)bowserToss_Bowser) + index;
    HmfModel *model;
    u8 saved02;
    u8 saved06;
    s32 size;
    D_800CCF58_main_Struct *motion;
    s16 bit;

    bowser->obj = D_800EC598_minigame[index];
    bowser->state = 0;
    bowserToss_WorkPtrGet(bowser->obj);
    model = &HmfModelData[bowser->obj->model[0]];
    saved02 = model->unk02;
    saved06 = model->unk06;
    model->unk02 = bowser->obj->motion[4];
    model->unk06 = bowser->obj->motion[6];
    bowser->anim = bowserToss_HookAnimCreate(bowser->obj->model[0], 1, "item_hook", 1, 0);
    model->unk02 = saved02;
    model->unk06 = saved06;
    motion = &D_800CCF58_main[bowser->obj->motion[6]];
    size = ((s16)(1 + motion->unk02)) * 64;
    bowser->frames = HuMemAllocTag(size, 0x7918);
    memset(bowser->frames, 0, size);
    memcpy(bowser->frames, bowser->anim->frameData, size);
    bowserToss_HookAnimFree((BowserTossBuffers *)bowser->anim);
    bowser->anim = 0;
    if (index == 0) {
        bowser->model = ModelRead3(0x550000, 0x299);
        bowser->flyModel = ModelRead3(0x550005, 0x29D);
        bowser->shadow = ModelRead3(0, 0x299);
        Hu3DModelScaleSet(bowser->shadow, 1.3f, 1.3f, 1.3f);
    } else {
        bowser->model = Hu3DModelLink(((BowserTossBowser *)bowserToss_Bowser)->model);
        bowser->flyModel = Hu3DModelLink(((BowserTossBowser *)bowserToss_Bowser)->flyModel);
        bowser->shadow = Hu3DModelLink(((BowserTossBowser *)bowserToss_Bowser)->shadow);
        Hu3DModelScaleSet(bowser->shadow, 1.3f, 1.3f, 1.3f);
    }
    Hu3DModelAttrChange(bowser->model, 0x4000, 0x4000);
    Hu3DModelHookSet(bowser->model, bowser->obj->model[0], "item_hook");
    bit = 1 << index;
    Hu3DModelCameraSet(bowser->model, bit);
    Hu3DModelCameraSet(bowser->flyModel, bit);
    Hu3DModelCameraSet(bowser->shadow, bit);
}

// Get the work of one Bowser.
s32 bowserToss_BowserGet(s16 index) {
    return (index * 0x64) + bowserToss_Bowser;
}

void Hu3DMtxCat(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void Hu3DMtxCopy(f32 (*)[4], f32 (*)[4]);
void bowserToss_ThrowerMtxGet(omObjData *obj, f32 rotY, Mtx *mtx);
void bowserToss_HandMtxGet(BowserTossBowser *anim, f32 *out, f32 time);
s16 bowserToss_FallTimeGet(f32 x, f32 y, f32 z, f32 vy);
f32 bowserToss_Lerp(f32, f32, f32);
extern Vec bowserToss_LowerCenterMin;

#define DUST_RAND() ((f32)(u8)(rand8() % 100) * 0.01)

#define DUST_POS()                                            \
    do {                                                        \
        pos.x = bowser->pos.x + 100.0f - DUST_RAND() * 200.0; \
        pos.z = bowser->pos.z + DUST_RAND() * 200.0 * 0.5;    \
        pos.y = 0.0f;                                           \
    } while (0)

#define DUST_VEL(pitch, power)                   \
    {                                              \
        rotX = pitch;                              \
        rotY = DUST_RAND() * 360.0;              \
        speed = DUST_RAND() * (power) + (power); \
        vel.x = sindf(rotY) * cosdf(rotX) * speed; \
        vel.y = -sindf(rotX) * speed;              \
        vel.z = cosdf(rotY) * cosdf(rotX) * speed; \
    }

// Hold, fly and land both Bowsers and follow them with the cameras.
void bowserToss_BowserUpdate(omObjData *obj) {
    f32 world[4][4];
    f32 mtx[4][4];
    f32 hook[4][4];
    Vec pos;
    Vec vel;
    Vec scale;
    BowserTossBowser *bowser;
    BowserTossThrower *thrower;
    HmfModel *model;
    s32 i;
    s32 j;
    s32 n;
    f32 t;
    f32 rotX;
    f32 rotY;
    f32 speed;
    f32 limit;

    for (i = 0, bowser = (BowserTossBowser *)bowserToss_Bowser; i < 2; i++, bowser++) {
        thrower = (BowserTossThrower *)bowserToss_WorkPtrGet(bowser->obj);
        model = &HmfModelData[bowser->obj->model[0]];
        obj->trans.x = bowser->obj->trans.x;
        obj->trans.y = bowser->obj->trans.y;
        obj->trans.z = bowser->obj->trans.z;
        obj->rot.x = bowser->obj->rot.x;
        obj->rot.y = bowser->obj->rot.y;
        obj->rot.z = bowser->obj->rot.z;
        obj->scale.x = bowser->obj->scale.x;
        obj->scale.y = bowser->obj->scale.y;
        obj->scale.z = bowser->obj->scale.z;
        switch (bowser->state) {
            case 0:
                if (bowser->frames != NULL) {
                    bowserToss_ThrowerMtxGet(obj, obj->rot.y, (Mtx *)world);
                    bowserToss_HandMtxGet(bowser, hook[0], model->unk58);
                    if (model->unk06 != 0xFF) {
                        Hu3DMtxCat(hook, world, mtx);
                    } else {
                        Hu3DMtxCopy(mtx, world);
                    }
                    Hu3DMtxTransApply((Mtx *)mtx, 0.0f, 0.0f, 150.0f);
                    bowser->pos.x = mtx[3][0];
                    bowser->pos.z = mtx[3][2];
                }
                break;
            case 1:
                Hu3DModelAttrChange(bowser->model, 0x4000, 0);
                bowserToss_ThrowerMtxGet(obj, 90.0f, (Mtx *)world);
                bowserToss_HandMtxGet(bowser, hook[0], model->unk58);
                Hu3DMtxCat(hook, world, mtx);
                Hu3DMtxTransApply((Mtx *)mtx, 0.0f, 0.0f, 150.0f);
                bowser->pos.x = mtx[3][0];
                bowser->pos.y = mtx[3][1];
                bowser->pos.z = mtx[3][2];
                bowser->rot.x = 360.0f - bowser->aim * 85.0f;
                bowser->rot.y = 90.0f;
                bowser->rot.z = 0.0f;
                Hu3DModelAttrChange(bowser->model, 4, 4);
                Hu3DModelAttrChange(bowser->flyModel, 4, 0);
                bowser->vel.x = fabs(cosdf(bowser->rot.x)) * bowser->power * (0.95f * 80.0);
                bowser->vel.y = fabs(sindf(bowser->rot.x)) * bowser->power * (0.95f * 80.0);
                bowser->vel.z = 0.0f;
                bowser->pos.x += bowser->vel.x;
                bowser->pos.y += bowser->vel.y;
                bowser->flyPitch = 0;
                bowser->fallTime = bowserToss_FallTimeGet(bowser->pos.x, bowser->pos.y, bowser->vel.x, bowser->vel.y);
                bowser->flySound = HuAudFXPlayPlayer(0x4A7, thrower->id);
                if (bowser->flySound != -1) {
                    HuAudFXPitchSet(bowser->flySound, bowser->flyPitch);
                }
                bowser->state = 2;
                bowser->time = 0;
                break;
            case 2:
                bowser->pos.x += bowser->vel.x;
                bowser->pos.y += bowser->vel.y;
                bowser->vel.y -= 0.65332f;
                if (bowser->vel.y < -250.0) {
                    bowser->vel.y = -250.0f;
                }
                if (bowser->time < 20) {
                    t = bowser->time / 20.0f;
                    CenterM[i].x = bowserToss_Lerp(t, Center.x, bowser->pos.x);
                    CenterM[i].y = bowserToss_Lerp(t, Center.y, bowser->pos.y);
                } else {
                    CenterM[i].x = bowser->pos.x;
                    CenterM[i].y = bowser->pos.y;
                }
                if (CenterM[i].x < Center.x) {
                    CenterM[i].x = Center.x;
                }
                if (thrower->id == 0) {
                    if (CenterM[i].y < Center.y) {
                        CenterM[i].y = Center.y;
                    }
                } else {
                    if (CenterM[i].y < bowserToss_LowerCenterMin.y) {
                        CenterM[i].y = bowserToss_LowerCenterMin.y;
                    }
                }
                bowser->rot.x = atan2df(-bowser->vel.y, bowser->vel.x);
                bowser->rot.z += bowser->power * 10.0f;
                if (bowser->rot.z >= 360.0f) {
                    bowser->rot.z -= 360.0f;
                }
                limit = -(fabs(bowser->vel.y) / 250.0 * 100.0);
                if (bowser->pos.y <= limit + 10.0) {
                    bowser->pos.y = limit + 10.0;
                    bowser->unused0E = 0;
                    bowser->time = 0;
                    thrower->score = bowser->pos.x;
                    scale.x = scale.y = scale.z = 1.0f;
                    n = fabs(bowser->vel.y) / 250.0 * 8.0 + 8.0;
                    for (j = 0; j < n; j++) {
                        DUST_POS();
                        DUST_VEL(-(DUST_RAND() * 90.0), 0.1f * 50.0);
                        bowserToss_DustSpawn(&pos, &vel, &scale, 1.0f, thrower->id);
                    }
                    if (bowser->flySound != -1) {
                        HuAudFXStop(bowser->flySound);
                    }
                    bowser->flySound = -1;
                    HuAudFXPlayPlayer(0x4A8, thrower->id);
                    omVibrate(thrower->player, 20, 0, 20);
                    if (bowser->power < 0.4f) {
                        bowser->state = 7;
                    } else {
                        if (fabs(bowser->vel.x) < fabs(bowser->vel.y) * 2.0) {
                            bowser->bobHeight = 50.0f;
                        } else {
                            bowser->bobHeight = bowser->power / 0.4f * 50.0;
                        }
                        bowser->bobBaseY = CenterM[i].y;
                        bowser->state = 6;
                    }
                } else {
                    if (bowser->vel.y > 0.0f) {
                        bowser->flyPitch += 10;
                    } else {
                        bowser->flyPitch -= 10;
                    }
                    if (bowser->flyPitch > 1200) {
                        bowser->flyPitch = 1200;
                    } else if (bowser->flyPitch < 0) {
                        bowser->flyPitch = 0;
                    }
                    if (bowser->flySound != -1) {
                        HuAudFXPitchSet(bowser->flySound, bowser->flyPitch);
                    }
                }
                break;
            case 3:
                Hu3DModelAttrChange(bowser->model, 0x4000, 0);
                bowserToss_ThrowerMtxGet(obj, 90.0f, (Mtx *)world);
                bowserToss_HandMtxGet(bowser, hook[0], 0.0f);
                Hu3DMtxCat(hook, world, mtx);
                Hu3DMtxTransApply((Mtx *)mtx, 0.0f, 0.0f, 150.0f);
                bowser->pos.x = mtx[3][0];
                bowser->pos.y = mtx[3][1];
                bowser->pos.z = mtx[3][2];
                bowser->rot.x = 45.0f;
                bowser->rot.y = 90.0f;
                bowser->rot.z = 0.0f;
                Hu3DModelAttrChange(bowser->model, 4, 4);
                Hu3DModelAttrChange(bowser->flyModel, 4, 0);
                bowser->vel.y = 0.0f;
                bowser->state = 4;
            case 4:
                bowser->vel.y -= 1.95996f;
                if (bowser->vel.y < -250.0) {
                    bowser->vel.y = -250.0f;
                }
                bowser->pos.y += bowser->vel.y;
                limit = -(fabs(bowser->vel.y) / 250.0 * 100.0);
                if (bowser->pos.y <= limit + 10.0) {
                    bowser->pos.y = limit + 10.0;
                    scale.x = scale.y = scale.z = 1.0f;
                    for (j = 0; j < 5; j++) {
                        DUST_POS();
                        DUST_VEL(-(DUST_RAND() * 90.0), 0.1f * 50.0);
                        bowserToss_DustSpawn(&pos, &vel, &scale, 1.0f, thrower->id);
                    }
                    HuAudFXPlayPlayer(0x4A8, thrower->id);
                    bowser->state = 9;
                }
                break;
            case 5:
                bowser->rot.x = bowserToss_AngleApproach(0.0f, bowser->rot.x, 5.0f);
                if (bowser->rot.x <= 0.0f) {
                    bowser->state = 9;
                    bowser->time = 0;
                }
                break;
            case 6:
                bowser->state = 8;
                bowser->time = 0;
                break;
            case 7:
                bowser->vel.x *= 0.8f;
                bowser->pos.x += bowser->vel.x;
                CenterM[i].x = bowser->pos.x;
                CenterM[i].y = bowser->pos.y;
                if (CenterM[i].x < Center.x) {
                    CenterM[i].x = Center.x;
                }
                if (thrower->id == 0) {
                    if (CenterM[i].y < Center.y) {
                        CenterM[i].y = Center.y;
                    }
                } else {
                    if (CenterM[i].y < bowserToss_LowerCenterMin.y) {
                        CenterM[i].y = bowserToss_LowerCenterMin.y;
                    }
                }
                pos.x = bowser->pos.x;
                pos.y = 0.0f;
                pos.z = bowser->pos.z;
                DUST_VEL(DUST_RAND() * 180.0, 0.14f * 50.0);
                scale.x = scale.y = scale.z = 1.0f;
                bowserToss_DustSpawn(&pos, &vel, &scale, 1.0f, thrower->id);
                if (bowser->vel.x <= 10.0) {
                    bowser->state = 9;
                    bowser->time = 0;
                }
                break;
            case 8:
                DUST_POS();
                DUST_VEL(-(DUST_RAND() * 90.0), 0.1f * 50.0);
                scale.x = scale.y = scale.z = 1.0f;
                bowserToss_DustSpawn(&pos, &vel, &scale, 1.0f, thrower->id);
                if (bowser->time >= 6.0f) {
                    bowser->state = 9;
                    bowser->time = 0;
                }
                break;
            case 9:
                break;
        }
        if (bowser->bobHeight >= 0.1f) {
            CenterM[i].y = bowser->bobHeight * 0.5f + bowser->bobBaseY + sindf(bowser->bobAngle) * bowser->bobHeight;
            bowser->bobAngle += bowser->bobSpeed;
            if (bowser->bobAngle >= 360.0f) {
                bowser->bobAngle -= 360.0f;
            }
            bowser->bobHeight -= 0.15f * 50.0;
        }
        Hu3DModelPosSet(bowser->model, bowser->pos.x, bowser->pos.y, bowser->pos.z);
        Hu3DModelRotSet(bowser->model, bowser->rot.x, bowser->rot.y, 0.0f);
        HuMtxIdentF((Mtx *)HmfModelData[bowser->model].mtx);
        Hu3DMtxRotApply((Mtx *)HmfModelData[bowser->model].mtx, 0.0f, 0.0f, bowser->rot.z);
        Hu3DModelPosSet(bowser->flyModel, bowser->pos.x, bowser->pos.y, bowser->pos.z);
        Hu3DModelRotSet(bowser->flyModel, bowser->rot.x, bowser->rot.y, 0.0f);
        HuMtxIdentF((Mtx *)HmfModelData[bowser->flyModel].mtx);
        Hu3DMtxRotApply((Mtx *)HmfModelData[bowser->flyModel].mtx, 0.0f, 0.0f, bowser->rot.z);
        Hu3DModelPosSet(bowser->shadow, bowser->pos.x, 0.0f, bowser->pos.z);
        bowser->time++;
    }
}

// Make the matrix of a thrower's position.
void bowserToss_ThrowerMtxGet(omObjData *obj, f32 rotY, Mtx *mtx) {
    fmod(rotY + obj->rot.y, 360.0);
    HuMtxIdentF(mtx);
    Hu3DMtxTransApply(mtx, obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DMtxRotApply(mtx, obj->rot.x, rotY, obj->rot.z);
    Hu3DMtxScaleApply(mtx, obj->scale.x, obj->scale.y, obj->scale.z);
}

void bowserToss_MtxLerp(f32 *from, f32 *to, f32 *out, f32 t);

// Get the recorded hand matrix at a time.
void bowserToss_HandMtxGet(BowserTossBowser *anim, f32 *out, f32 time) {
    s16 from;
    s16 to;
    f32 t;

    if ((s16)time >= 29) {
        to = 29;
        t = 0.0f;
        from = 29;
    } else if ((s16)time <= 0) {
        to = 0;
        t = 0.0f;
        from = 0;
    } else {
        to = (s16)time;
        t = time - to;
        from = to;
        to++;
    }
    bowserToss_MtxLerp(anim->frames[from], anim->frames[to], out, t);
}

// 1 when neither Bowser is moving.
s16 bowserToss_BowsersLanded(void) {
    BowserTossBowser *bowser;
    s32 i;

    for (i = 0, bowser = (BowserTossBowser *)bowserToss_Bowser; i < 2; i++, bowser++) {
        if (bowser->state == 0 || bowser->state == 9) {
            continue;
        }
        return 0;
    }
    return 1;
}

// Number of frames until a Bowser hits the ground.
s16 bowserToss_FallTimeGet(f32 x, f32 y, f32 z, f32 vy) {
    s16 n = 0;
    f32 limit;

    if (y > 10.0) {
        do {
            y += vy;
            vy -= 1.95996f;
            if (vy < -250.0) {
                vy = -250.0f;
            }
            n++;
            limit = -(fabs(vy) / 250.0 * 100.0);
        } while (y > limit + 10.0);
    }
    return n;
}

// Create the dust puffs.
void bowserToss_DustCreate(void) {
    HuSprite_Unk84_Struct *spr;
    HmfModel *hmf;
    BowserTossDust *dust;
    s16 sprite;
    s32 i;

    sprite = bowserToss_SpriteDataLoad(11);
    bowserToss_Sprites->dustSprite = sprite;
    spr = HuSprResGet(sprite);
    bowserToss_DustObj = omAddObj(30, 0, 0, -1, bowserToss_DustUpdate);
    bowserToss_Dust = dust = HuMemAllocTag(0x600, 31000);
    for (i = 0; i < 32; i++, dust++) {
        if (i == 0) {
            dust->model = bowserToss_BillboardCreate(spr, &bowserToss_DustColor, 0);
        } else {
            dust->model = bowserToss_BillboardLink(spr, bowserToss_Dust->model, &bowserToss_DustColor);
        }
        dust->active = 0;
        dust->frame = dust->speed = 0.0f;
        dust->pos.x = dust->pos.y = dust->pos.z = 0.0f;
        dust->vel.x = dust->vel.y = dust->vel.z = 0.0f;
        dust->scale.x = dust->scale.y = dust->scale.z = 0.0f;
        Hu3DModelAttrChange(dust->model, 4, 4);
        hmf = &HmfModelData[dust->model];
        hmf->unk40 = 0.0f;
    }
}

// Move and animate the dust puffs.
void bowserToss_DustUpdate(omObjData *obj) {
    HuSprite_Unk84_Struct *spr;
    BowserTossDust *dust;
    HmfModel *hmf;
    s32 i;

    spr = HuSprResGet(bowserToss_Sprites->dustSprite);
    dust = bowserToss_Dust;
    for (i = 0; i < 32; i++, dust++) {
        if (dust->active == 0) {
            continue;
        }
        hmf = &HmfModelData[dust->model];
        if (hmf->unk18 & 4) {
            continue;
        }
        dust->pos.x += dust->vel.x;
        dust->pos.y += dust->vel.y;
        dust->pos.z += dust->vel.z;
        hmf->pos.x = dust->pos.x;
        hmf->pos.y = dust->pos.y;
        hmf->pos.z = dust->pos.z;
        hmf->scale.x = dust->scale.x;
        hmf->scale.y = dust->scale.y;
        hmf->scale.z = dust->scale.z;
        bowserToss_BillboardFrameSet(dust->model, spr, (s32)dust->frame, &bowserToss_DustColor);
        dust->frame += dust->speed;
        if ((s32)dust->frame >= spr->unk10) {
            dust->active = 0;
            dust->frame = 0.0f;
            hmf->unk18 |= 4;
        }
    }
}

// Start one dust puff.
s32 bowserToss_DustSpawn(Vec *pos, Vec *vel, Vec *scale, f32 speed, s16 layer) {
    HuSprite_Unk84_Struct *spr = HuSprResGet(bowserToss_Sprites->dustSprite);
    BowserTossDust *dust;
    HmfModel *model;
    s32 i;

    for (i = 0, dust = bowserToss_Dust; i < 32; i++, dust++) {
        if (dust->active != 0) {
            continue;
        }
        dust->active = 1;
        model = &HmfModelData[dust->model];
        if (pos != NULL) {
            dust->pos.x = pos->x;
            dust->pos.y = pos->y;
            dust->pos.z = pos->z;
        } else {
            dust->pos.x = dust->pos.y = dust->pos.z = 0.0f;
        }
        if (vel != NULL) {
            dust->vel.x = vel->x;
            dust->vel.y = vel->y;
            dust->vel.z = vel->z;
        } else {
            dust->vel.x = dust->vel.y = dust->vel.z = 0.0f;
        }
        if (scale != NULL) {
            dust->scale.x = scale->x;
            dust->scale.y = scale->y;
            dust->scale.z = scale->z;
        } else {
            dust->scale.x = dust->scale.y = dust->scale.z = 1.0f;
        }
        dust->speed = speed;
        dust->frame = 0.0f;
        bowserToss_BillboardFrameSet(dust->model, spr, 0, &bowserToss_DustColor);
        Hu3DModelAttrChange(dust->model, 4, 0);
        Hu3DModelCameraSet(dust->model, 1 << layer);
        model->unk40 = 0.0f;
        model->pos.x = dust->pos.x;
        model->pos.y = dust->pos.y;
        model->pos.z = dust->pos.z;
        model->scale.x = dust->scale.x;
        model->scale.y = dust->scale.y;
        model->scale.z = dust->scale.z;
        return i;
    }
    return -1;
}

// Create the scenery object.
void bowserToss_SceneryCreate(void) {
    omObjData *obj = omAddObj(32, 28, 0, -1, bowserToss_SceneryInit);

    D_800EC1C0_minigame[D_800EBE28_minigame++] = obj;
}

// Load the models and distance signs for both views.
void bowserToss_SceneryInit(omObjData *obj) {
    HuSprite_Unk84_Struct *spr;
    s16 group;
    s32 base;
    s32 n;
    s32 i;
    s32 j;

    *bowserToss_Sprites->signSprite = bowserToss_SpriteDataLoad(0x550006);
    spr = HuSprResGet(*bowserToss_Sprites->signSprite);
    for (i = 0; i < 2; i++) {
        base = i * 14;
        n = 0;
        if (i == 0) {
            obj->model[base + n] = ModelRead3(0x550001, 0xB9);
        } else {
            obj->model[base + n] = Hu3DModelLink(obj->model[0]);
        }
        n++;
        if (i == 0) {
            obj->model[base + n] = ModelRead3(0x550003, 0xB9);
            obj->model[base + n + 1] = ModelRead3(0x550004, 0xB9);
        } else {
            obj->model[base + n] = Hu3DModelLink(obj->model[n]);
            obj->model[base + n + 1] = Hu3DModelLink(obj->model[n + 1]);
        }
        for (j = 2; j < 5; j++) {
            obj->model[base + n + j] = Hu3DModelLink(obj->model[n + (j & 1)]);
        }
        n += 5;
        if (i == 0) {
            obj->model[base + n] = ModelRead3(0x550002, 0x99);
        } else {
            obj->model[base + n] = Hu3DModelLink(obj->model[n]);
        }
        for (j = 1; j < 4; j++) {
            obj->model[base + n + j] = Hu3DModelLink(obj->model[base + n]);
        }
        n += 4;
        if (i == 0) {
            obj->model[base + n] = bowserToss_BillboardCreate(spr, &bowserToss_SignColor, 0);
        } else {
            obj->model[base + n] = bowserToss_BillboardLink(spr, obj->model[n], &bowserToss_SignColor);
        }
        for (j = 1; j < 4; j++) {
            obj->model[base + n + j] = bowserToss_BillboardLink(spr, obj->model[n], &bowserToss_SignColor);
        }
        for (j = base; j < base + 14; j++) {
            Hu3DModelPosSet(obj->model[j], bowserToss_SceneryPos[j - base].x, bowserToss_SceneryPos[j - base].y, bowserToss_SceneryPos[j - base].z);
            Hu3DModelCameraSet(obj->model[j], 1 << i);
        }
    }
    bowserToss_Sprites->borderSprite = bowserToss_SpriteDataLoad(0x55000A);
    group = HuSprGrpCreate(1, 0);
    HuSprResSet(group, 0, bowserToss_Sprites->borderSprite, 0);
    HuSprPosSet(group, 0, 0xA0, 0x78);
    HuSprAnmModeSet(group, 0, 0);
    HuSprImageSet(group, 0, 0);
    HuSprAttrSet(group, 0, 0x1000);
    obj->func = bowserToss_SceneryUpdate;
}

// Which ground tile a view is over.
static inline s32 BowserTossCellGet(f32 x) {
    return (x - 955.695037841796875) / 704.502487182617188 - 2.0;
}

// Show one ground tile and place it.
static inline void BowserTossTileShow(omObjData *obj, s32 idx, s32 odd, s32 j, s16 cell) {
    Hu3DModelAttrChange(obj->model[idx + bowserToss_GroundModelTbl[odd][j]], 4, 0);
    Hu3DModelPosSet(obj->model[idx + bowserToss_GroundModelTbl[odd][j]], cell * 704.502487182617188 + 955.695037841796875, 0.0f, 0.0f);
}
// Place the scenery around each camera.
void bowserToss_SceneryUpdate(omObjData *obj) {
    HuSprite_Unk84_Struct *spr = HuSprResGet(*bowserToss_Sprites->signSprite);
    s16 cell;
    s32 base;
    s32 k;
    s32 n;
    s32 start;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        base = i * 14;
        k = 0;
        n = BowserTossCellGet(CenterM[i].x);
        if (n < 0) {
            n = 0;
        }
        if (n >= 2) {
            Hu3DModelAttrChange(obj->model[base + k], 4, 4);
        } else {
            Hu3DModelAttrChange(obj->model[base + k], 4, 0);
        }
        k++;
        for (j = 0; j < 5; j++) {
            s16 odd = (n & 1) ? 1 : 0;
            cell = n + j;

            if (CenterM[i].x == Center.x) {
                Hu3DModelAttrChange(obj->model[base + k + bowserToss_GroundModelTbl[odd][j]], 4, 4);
            } else {
                BowserTossTileShow(obj, base + k, odd, j, cell);
            }
        }
        k += 5;
        start = CenterM[i].x / 500.0 - 1.0;
        if (start <= 0) {
            start = 1;
        }
        for (j = 0; j < 4; j++) {
            Hu3DModelPosSet(obj->model[base + k + j], (f32)(start + j) * 500.0, 0.0f, 0.0f);
        }
        k += 4;
        for (j = 0; j < 4; j++) {
            s32 sign;

            Hu3DModelPosSet(obj->model[base + k + j], (f32)(start + j) * 500.0, 75.0f, -300.0f);
            sign = start + j - 1;
            if (sign >= 20) {
                sign = 19;
                Hu3DModelAttrChange(obj->model[base + k + j], 4, 4);
            } else if (sign < 0) {
                sign = 0;
                Hu3DModelAttrChange(obj->model[base + k + j], 4, 0);
            } else {
                Hu3DModelAttrChange(obj->model[base + k + j], 4, 0);
            }
            bowserToss_BillboardFrameSet(obj->model[base + k + j], spr, sign, &bowserToss_SignNumberColor);
        }
        bowserToss_SkyUpdate(i, &CenterM[i], &CRotM[i]);
    }
}

// Load sprite data.
s32 bowserToss_SpriteDataLoad(s32 dataNum) {
    s16 sprData;
    void *data;

    data = DataRead(dataNum);
    sprData = HuSprResRead(data);
    DataClose(data);
    return sprData & 0xFFFF;
}

typedef struct BowserTossSkyRect {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ u16 w;
    /* 0x06 */ u16 h;
} BowserTossSkyRect;
extern BowserTossSkyRect bowserToss_SkyRect[2];
extern s16 bowserToss_SkyGroup[2];
void HuSprScissorSet(s16, s16, u16, u16, u16, u16);

// Create the background sprites of both views.
void bowserToss_SkySpritesCreate(void) {
    s32 i;
    s32 j;
    s32 group;

    bowserToss_Sprites->sky[0] = bowserToss_SpriteDataLoad(0x550007);
    bowserToss_Sprites->sky[1] = bowserToss_SpriteDataLoad(0x550008);
    bowserToss_Sprites->sky[2] = bowserToss_SpriteDataLoad(0x550009);
    for (i = 0; i < 2; i++) {
        bowserToss_SkyGroup[i] = group = HuSprGrpCreate(4, 0);
        for (j = 0; j < 4; j++) {
            HuSprResSet(group, j, bowserToss_Sprites->sky[0], 0);
            HuSprPosSet(group, j, bowserToss_SkyRect[i].x, bowserToss_SkyRect[i].y);
            HuSprAnmModeSet(group, j, 0);
            HuSprImageSet(group, j, 0);
            HuSprAttrSet(group, j, 0x483C);
            HuSprScissorSet(group, j, bowserToss_SkyRect[i].x, bowserToss_SkyRect[i].y,
                               bowserToss_SkyRect[i].w, bowserToss_SkyRect[i].h);
        }
    }
}

// Scroll a view's background with its camera.
void bowserToss_SkyUpdate(s16 no, Vec *center, Vec *rot) {
    BowserTossSkyTile *tile;
    s16 group = bowserToss_SkyGroup[no];
    f32 dx = (center->x - Center.x) / bowserToss_SkyScrollScale;
    f32 dy = (center->y - Center.y) / bowserToss_SkyScrollScale;
    f32 x;
    f32 y;
    f32 signX;
    f32 signY;
    s16 row;

    if (dx == 0.0f) {
        HuSprAttrSet(group, 1, 0x8000);
        HuSprAttrSet(group, 3, 0x8000);
    } else {
        HuSprAttrReset(group, 1, 0x8000);
        HuSprAttrReset(group, 3, 0x8000);
    }
    if (dy == 0.0f) {
        HuSprAttrSet(group, 2, 0x8000);
        HuSprAttrSet(group, 3, 0x8000);
    } else {
        HuSprAttrReset(group, 2, 0x8000);
        HuSprAttrReset(group, 3, 0x8000);
    }
    row = dy / 120.0f;
    if (no == 0) {
        x = -fmod(dx, 320.0);
        y = fmod(dy, 120.0);
    } else {
        x = -fmod(dx, 320.0);
        y = fmod(dy, 120.0) + 120.0;
    }
    signX = (center->x >= 0.0f) ? 1.0f : -1.0f;
    signY = (center->y >= 0.0f) ? 1.0f : -1.0f;
    if (row >= 8) {
        row = 7;
    } else if (row < 0) {
        row = 0;
    }
    tile = &bowserToss_SkyTileTbl[row];
    HuSprPosSet(group, 0, x, y);
    HuSprResSet(group, 0, *(tile->sprite + bowserToss_Sprites->signSprite), tile->frame);
    HuSprImageSet(group, 0, tile->frame);
    HuSprPosSet(group, 1, x + signX * 320.0f, y);
    HuSprResSet(group, 1, *(tile->sprite + bowserToss_Sprites->signSprite), tile->frame);
    HuSprImageSet(group, 1, tile->frame);
    if (signY >= 0.0f) {
        row++;
    } else {
        row--;
    }
    if (row >= 8) {
        row = 7;
    } else if (row < 0) {
        row = 0;
    }
    tile = &bowserToss_SkyTileTbl[row];
    HuSprPosSet(group, 2, x, y - signY * 120.0f);
    HuSprResSet(group, 2, *(tile->sprite + bowserToss_Sprites->signSprite), tile->frame);
    HuSprImageSet(group, 2, tile->frame);
    HuSprPosSet(group, 3, x + signX * 320.0f, y - signY * 120.0f);
    HuSprResSet(group, 3, *(tile->sprite + bowserToss_Sprites->signSprite), tile->frame);
    HuSprImageSet(group, 3, tile->frame);
}
void bowserToss_MetersUpdate(void);

// Create the distance displays and the record display.
void bowserToss_MetersCreate(void) {
    HuSprite_Unk84_Struct *spr;
    BowserTossMeter *entry;
    s32 i;
    s32 j;

    bowserToss_Sprites->digitSprite = bowserToss_SpriteDataLoad(0x31);
    bowserToss_Sprites->missSprite = bowserToss_SpriteDataLoad(0x55000B);
    bowserToss_Sprites->unitSprite = bowserToss_SpriteDataLoad(0x55000C);
    spr = HuSprResGet(bowserToss_Sprites->unitSprite);
    for (i = 0; i < spr->unk10; i++) {
        spr->unk00[i].unk08 = 8;
        spr->unk00[i].unk0A = 8;
    }
    bowserToss_Sprites->recordDigitSprite = bowserToss_SpriteDataLoad(0x32);
    bowserToss_Sprites->recordUnitSprite = bowserToss_SpriteDataLoad(0x55000D);
    spr = HuSprResGet(bowserToss_Sprites->recordUnitSprite);
    for (i = 0; i < spr->unk10; i++) {
        spr->unk00[i].unk08 = 8;
        spr->unk00[i].unk0A = 8;
    }
    bowserToss_Meter = HuMemAllocTag(sizeof(BowserTossMeter) * 3, 0x7918);
    for (i = 0, entry = bowserToss_Meter; i < 3; i++, entry++) {
        entry->time = 0;
        if (i != 2) {
            entry->state = 0;
            entry->target = entry->shown = 0;
        } else {
            entry->state = 16;
            entry->target = entry->shown = bowserToss_Record;
        }
        entry->group = HuSprGrpCreate(8, 0);
        for (j = 0; j < 8; j++) {
            switch (j) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 7:
                    if (i != 2) {
                        HuSprResSet(entry->group, j, bowserToss_Sprites->digitSprite, 0);
                    } else {
                        HuSprResSet(entry->group, j, bowserToss_Sprites->recordDigitSprite, 0);
                    }
                    HuSprScaleSet(entry->group, j, 1.2f, 1.2f);
                    break;
                case 4:
                case 5:
                    if (i != 2) {
                        HuSprResSet(entry->group, j, bowserToss_Sprites->unitSprite, 0);
                    } else {
                        HuSprResSet(entry->group, j, bowserToss_Sprites->recordUnitSprite, 0);
                    }
                    if (i != 2 && j == 5) {
                        HuSprScaleSet(entry->group, j, 0.88f, 0.88f);
                    }
                    break;
                default:
                    HuSprResSet(entry->group, j, bowserToss_Sprites->missSprite, 0);
                    HuSprScaleSet(entry->group, j, 0.75f, 0.75f);
                    break;
            }
            HuSprAnmModeSet(entry->group, j, 0);
            HuSprImageSet(entry->group, j, 0);
            HuSprAttrSet(entry->group, j, 0x903C);
        }
    }
    omAddObj(63, 0, 0, -1, bowserToss_MetersUpdate);
}

extern s16 bowserToss_MeterPos[][8][2];
extern s32 bowserToss_DigitValue[];
f32 bowserToss_Lerp(f32, f32, f32);

// Count up and animate the distance displays.
void bowserToss_MetersUpdate(void) {
    s32 digits[5];
    BowserTossMeter *p;
    BowserTossMeter *other;
    s32 n;
    s32 i;
    s32 done;
    s32 val;
    f32 t;
    f32 s;
    f32 c;
    f32 sc;
    f32 d;

    for (n = 0, p = bowserToss_Meter; n < 3; n++, p++) {
        done = 0;
        switch (p->state) {
            case 1:
                HuSprPosSet(p->group, 6, bowserToss_MeterPos[n][6][0], bowserToss_MeterPos[n][6][1]);
                HuSprAlphaSet(p->group, 6, 0);
                HuSprAttrReset(p->group, 6, 0x8000);
                p->state = 2;
                p->time = 0;
                break;
            case 2:
                t = p->time / 15.0f;
                HuSprAlphaSet(p->group, 6, t * 256.0f);
                if (p->time >= 15.0f) {
                    HuSprAlphaSet(p->group, 6, 0x100);
                    p->state = 31;
                    p->time = 0;
                }
                break;
            case 3:
                for (i = 0; i < 6; i++) {
                    HuSprPosSet(p->group, i, bowserToss_MeterPos[n][i][0], bowserToss_MeterPos[n][i][1]);
                    HuSprAttrReset(p->group, i, 0x8000);
                }
                HuSprPosSet(p->group, 7, bowserToss_MeterPos[n][7][0], bowserToss_MeterPos[n][7][1]);
                HuSprImageSet(p->group, 4, 1);
                HuSprImageSet(p->group, 5, 0);
                p->state = 4;
                p->time = 0;
                break;
            case 4:
                p->shown += 333;
                if (p->target < p->shown) {
                    p->shown = p->target;
                    done = 1;
                }
                val = p->shown;
                for (i = 0; i < 5; i++) {
                    digits[i] = val / bowserToss_DigitValue[i];
                    val -= digits[i] * bowserToss_DigitValue[i];
                    if (digits[i] >= 10) {
                        digits[i] = 9;
                    } else if (digits[i] < 0) {
                        digits[i] = 0;
                    }
                    if (i == 0) {
                        if (digits[0] > 0) {
                            HuSprAttrReset(p->group, 7, 0x8000);
                        }
                        HuSprImageSet(p->group, 7, (s16)digits[i]);
                    } else {
                        HuSprImageSet(p->group, i - 1, (s16)digits[i]);
                    }
                }
                if (done) {
                    if (bowserToss_CountSound != -1) {
                        if (n == 0) {
                            other = &bowserToss_Meter[1];
                        } else {
                            other = &bowserToss_Meter[0];
                        }
                        if (other->state != 3 && other->state != 4) {
                            HuAudFXPlay(0x4AC);
                            bowserToss_CountSound = -1;
                        }
                    }
                    p->state = 5;
                    p->time = 0;
                }
                break;
            case 5:
                if (p->time >= 15.0f) {
                    p->state = 31;
                    p->time = 0;
                }
                break;
            case 16:
                for (i = 0; i < 6; i++) {
                    HuSprPosSet(p->group, i, bowserToss_MeterPos[n][i][0], bowserToss_MeterPos[n][i][1]);
                    HuSprAttrReset(p->group, i, 0x8000);
                }
                HuSprPosSet(p->group, 7, bowserToss_MeterPos[n][7][0], bowserToss_MeterPos[n][7][1]);
                HuSprImageSet(p->group, 4, 1);
                HuSprImageSet(p->group, 5, 0);
                val = p->shown;
                for (i = 0; i < 5; i++) {
                    digits[i] = val / bowserToss_DigitValue[i];
                    val -= digits[i] * bowserToss_DigitValue[i];
                    if (digits[i] >= 10) {
                        digits[i] = 9;
                    } else if (digits[i] < 0) {
                        digits[i] = 0;
                    }
                    if (i == 0) {
                        if (digits[0] > 0) {
                            HuSprAttrReset(p->group, 7, 0x8000);
                        }
                        HuSprImageSet(p->group, 7, (s16)digits[i]);
                    } else {
                        HuSprImageSet(p->group, i - 1, (s16)digits[i]);
                    }
                }
                p->state = 64;
                p->time = 0;
                break;
            case 18:
                val = p->shown;
                for (i = 0; i < 5; i++) {
                    digits[i] = val / bowserToss_DigitValue[i];
                    val -= digits[i] * bowserToss_DigitValue[i];
                    if (digits[i] >= 10) {
                        digits[i] = 9;
                    } else if (digits[i] < 0) {
                        digits[i] = 0;
                    }
                    if (i == 0) {
                        if (digits[0] > 0) {
                            HuSprAttrReset(p->group, 7, 0x8000);
                        }
                        HuSprImageSet(p->group, 7, (s16)digits[i]);
                    } else {
                        HuSprImageSet(p->group, i - 1, (s16)digits[i]);
                    }
                }
                p->state = 19;
                p->time = 0;
            case 19:
                c = 0.0f;
                for (i = 0; i < 6; i++) {
                    c += bowserToss_MeterPos[n][i][0];
                }
                c = (c + bowserToss_MeterPos[n][7][0]) / 7.0f;
                t = p->time / 15.0f;
                if (t < 0.0f) {
                    t = 0.0f;
                } else if (t > 1.0f) {
                    t = 1.0f;
                }
                s = sindf(t * 180.0f);
                d = bowserToss_MeterPos[n][7][0] - c;
                HuSprPosSet(p->group, 7, c + d * (s + 1.0f), bowserToss_MeterPos[n][7][1]);
                HuSprScaleSet(p->group, i, s * 1.2f + 1.2, s * 1.2f + 1.2);
                for (i = 0; i < 6; i++) {
                    d = bowserToss_MeterPos[n][i][0] - c;
                    HuSprPosSet(p->group, i, c + d * (s + 1.0f), bowserToss_MeterPos[n][i][1]);
                    if (i < 4) {
                        HuSprScaleSet(p->group, i, s * 1.2f + 1.2, s * 1.2f + 1.2);
                    } else {
                        HuSprScaleSet(p->group, i, s + 1.0, s + 1.0);
                    }
                }
                if (p->time >= 15.0f) {
                    p->state = 64;
                    p->time = 0;
                }
                break;
            case 32:
                t = p->time / 15.0f;
                c = bowserToss_Lerp(t, 0.0f, 81.0f);
                s = bowserToss_Lerp(t, 0.0f, -35.0f);
                for (i = 0; i < 8; i++) {
                    HuSprPosSet(p->group, i, bowserToss_MeterPos[n][i][0] + (s16)c, bowserToss_MeterPos[n][i][1] + (s16)s);
                }
                if (p->time >= 15.0f) {
                    p->state = 64;
                    p->time = 0;
                }
                break;
            case 64:
                break;
        }
        p->time++;
    }
}

// Start a distance display with a value.
void bowserToss_MeterSet(s16 id, s32 value) {
    BowserTossMeter *entry = &bowserToss_Meter[id];

    if (value == 0) {
        entry->state = 1;
    } else if (id < 2) {
        entry->state = 3;
        entry->time = 0;
        entry->target = value;
        entry->shown = 0;
        if (bowserToss_CountSound == -1) {
            bowserToss_CountSound = HuAudFXPlay(0x4AB);
        }
    } else {
        entry->state = 18;
        entry->time = 0;
        entry->target = entry->shown = value;
    }
}

// 1 when both displays have finished counting.
s16 bowserToss_MetersCounted(void) {
    s32 i;
    BowserTossMeter *p;

    for (i = 0, p = bowserToss_Meter; i < 2; i++, p++) {
        if (p->state < 31) {
            return 0;
        }
    }
    return 1;
}

// Slide both displays to their result place.
void bowserToss_MetersSlide(void) {
    BowserTossMeter *entry;
    s32 i;

    for (i = 0, entry = bowserToss_Meter; i < 2; i++, entry++) {
        entry->state = 32;
        entry->time = 0;
    }
}

// 1 when both displays are in place.
s16 bowserToss_MetersSlid(void) {
    s32 i;
    BowserTossMeter *p;

    for (i = 0, p = bowserToss_Meter; i < 2; i++, p++) {
        if (p->state < 64) {
            return 0;
        }
    }
    return 1;
}

extern Vec bowserToss_LowerCenterMin;
void bowserToss_CameraUpdate(omObjData *);
void bowserToss_CameraKeyStore(s32 cam, s32 index);

// Set up the two cameras.
void bowserToss_CameraInit(void) {
    BowserTossCamTrack *track;
    HuCamera *camera;
    s32 i;
    s32 j;

    bowserToss_CameraTrack = HuMemAllocTag(0xA8, 0x7918);
    memset(bowserToss_CameraTrack, 0, 0xA8);
    Center.x = 0.0f;
    Center.y = 212.0f;
    Center.z = 0.0f;
    CRot.x = 1.01f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 1222.0f;
    bowserToss_LowerCenterMin.x = 0.0f;
    bowserToss_LowerCenterMin.y = 162.0f;
    bowserToss_LowerCenterMin.z = 0.0f;
    for (i = 0, track = bowserToss_CameraTrack; i < 2; i++, track++) {
        CenterM[i].x = Center.x;
        CenterM[i].y = Center.y;
        CenterM[i].z = Center.z;
        CRotM[i].x = CRot.x;
        CRotM[i].y = CRot.y;
        CRotM[i].z = CRot.z;
        CZoomM[i] = CZoom;
        bowserToss_CameraKeyStore(i, 0);
        bowserToss_CameraKeyStore(i, 1);
        track->time = track->duration = track->moving = 0;
        camera = &gCameraList[i];
        for (j = 0; j < D_800D1FF0_main; j++) {
            camera->viewports[j].vp.vscale[0] = camera->screenScale.x;
            camera->viewports[j].vp.vscale[1] = camera->screenScale.y;
            camera->viewports[j].vp.vscale[2] = camera->screenScale.z;
            camera->viewports[j].vp.vtrans[0] = camera->screenPos.x;
            camera->viewports[j].vp.vtrans[1] = camera->screenPos.y;
            camera->viewports[j].vp.vtrans[2] = camera->screenPos.z;
        }
    }
    omAddObj(0x1F, 0, 0, -1, bowserToss_CameraUpdate);
}

// Debug control of the cameras.
void bowserToss_CameraDebug(void) {
    f32 v[9] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    f32 spd = 1.0f;
    s32 no;
    s32 cam = -1;
    Vec *center;
    Vec *rot;
    s32 i;

    switch (bowserToss_DebugMode) {
        case 1:
            if ((u16)D_800CDA7C_main[0] & 0x8000) {
                spd = 8.0f;
            }
            if (D_800CDA7C_main[0] & 0x4000) {
                spd = 0.5f;
            }
            if (D_800D5558_main[0] & 0x1000) {
                CenterM[bowserToss_DebugCamera].x = Center.x;
                CenterM[bowserToss_DebugCamera].y = Center.y;
                CenterM[bowserToss_DebugCamera].z = Center.z;
                CRotM[bowserToss_DebugCamera].x = CRot.x;
                CRotM[bowserToss_DebugCamera].y = CRot.y;
                CRotM[bowserToss_DebugCamera].z = CRot.z;
                CZoomM[bowserToss_DebugCamera] = CZoom;
            } else {
                v[3] = (f32)D_800D20A1_main[0] * 0.125 * spd;
                v[4] = (f32)D_800CBB6E_main[0] * 0.125 * spd;
                if (D_800CDA7C_main[0] & 0x200) {
                    v[0] = 2.0 * spd;
                }
                if (D_800CDA7C_main[0] & 0x100) {
                    v[0] = -(2.0 * spd);
                }
                if (D_800CDA7C_main[0] & 0x800) {
                    v[2] = -(2.0 * spd);
                }
                if (D_800CDA7C_main[0] & 0x400) {
                    v[2] = 2.0 * spd;
                }
                if (D_800CDA7C_main[0] & 8) {
                    v[1] = 2.0 * spd;
                }
                if (D_800CDA7C_main[0] & 4) {
                    v[1] = -(2.0 * spd);
                }
                if (D_800CDA7C_main[0] & 1) {
                    v[6] = 2.0 * spd;
                }
                if (D_800CDA7C_main[0] & 2) {
                    v[6] = -(2.0 * spd);
                }
                v[0] += CenterM[bowserToss_DebugCamera].x;
                v[1] += CenterM[bowserToss_DebugCamera].y;
                v[2] += CenterM[bowserToss_DebugCamera].z;
                v[3] += CRotM[bowserToss_DebugCamera].x;
                v[4] += CRotM[bowserToss_DebugCamera].y;
                v[5] += CRotM[bowserToss_DebugCamera].z;
                v[6] += CZoomM[bowserToss_DebugCamera];
                bowserToss_CameraMoveSet(bowserToss_DebugCamera, v[0], v[1], v[2], v[3], v[4], v[5], v[6], 1);
            }
            no = bowserToss_DebugCamera;
            fontcolor = 15;
            cam = no;
            if (D_800D5558_main[0] & 0x10) {
                if (++bowserToss_DebugCamera >= 2) {
                    bowserToss_DebugCamera = 0;
                    bowserToss_DebugMode++;
                }
                D_800D5558_main[0] &= ~0x10;
            }
            break;
        case 2:
            if ((D_800CDA7C_main[0] & 0x100) || (D_800CDA7C_main[0] & 1)) {
                bowserToss_DebugX++;
            }
            if (D_800CDA7C_main[0] & 0x202) {
                bowserToss_DebugX--;
            }
            if (D_800CDA7C_main[0] & 0x404) {
                bowserToss_DebugY++;
            }
            if (D_800CDA7C_main[0] & 0x808) {
                bowserToss_DebugY--;
            }
            fontcolor = 8;
            cam = 1;
            break;
        case 3:
            bowserToss_DebugMode = 0;
            break;
    }
    if (cam != -1) {
        center = &CenterM[cam];
        rot = &CRotM[cam];
        sprintf(D_800D5218_main, "CAMERA TEST_MODE CAM_%d ", cam);
        print8(bowserToss_DebugX + 20, bowserToss_DebugY + 80, D_800D5218_main);
        sprintf(D_800D5218_main, " CENTER X>%3.2f Y>%3.2f Z>%3.2f ", center->x, center->y, center->z);
        print8(bowserToss_DebugX + 20, bowserToss_DebugY + 88, D_800D5218_main);
        sprintf(D_800D5218_main, " ROT    X>%3.2f Y>%3.2f Z>%3.2f ", rot->x, rot->y, rot->z);
        print8(bowserToss_DebugX + 20, bowserToss_DebugY + 96, D_800D5218_main);
        sprintf(D_800D5218_main, " ZOOM   %3.2f ", CZoomM[cam]);
        print8(bowserToss_DebugX + 20, bowserToss_DebugY + 104, D_800D5218_main);
    }
    if (D_800D5558_main[0] & 0x10) {
        if (bowserToss_DebugMode == 1) {
            osSyncPrintf("CAMERA TEST_MODE \n");
            for (i = 0; i < 2; i++) {
                center = &CenterM[i];
                rot = &CRotM[i];
                osSyncPrintf("CAMERA_NO %d \n", i);
                osSyncPrintf(" CENTER X>%3.3f Y>%3.3f Z>%3.3f \n", center->x, center->y, center->z);
                osSyncPrintf(" ROT    X>%3.3f Y>%3.3f Z>%3.3f \n", rot->x, rot->y, rot->z);
                osSyncPrintf(" ZOOM   %3.3f \n", CZoom);
            }
            osSyncPrintf(" \n");
        }
        if (bowserToss_DebugMode++ >= 4) {
            bowserToss_DebugMode = 0;
        }
    }
}

void bowserToss_CameraApply(s32 camIndex);
f32 bowserToss_Lerp(f32 t, f32 from, f32 to);
f32 bowserToss_AngleLerp(f32 a, f32 b, f32 c);

// Move both cameras towards their targets.
void bowserToss_CameraUpdate(omObjData *obj) {
    BowserTossCamTrack *track;
    Vec *center;
    Vec *rot;
    f32 t;
    s32 i;

    for (i = 0, track = bowserToss_CameraTrack; i < 2; i++, track++) {
        center = &CenterM[i];
        rot = &CRotM[i];
        if (track->duration <= 0) {
            bowserToss_CameraApply(i);
            track->moving = 0;
            continue;
        }
        if (track->time == 0) {
            center->x = track->keys[0].center.x;
            center->y = track->keys[0].center.y;
            center->z = track->keys[0].center.z;
            rot->x = track->keys[0].rot.x;
            rot->y = track->keys[0].rot.y;
            rot->z = track->keys[0].rot.z;
            CZoomM[i] = track->keys[0].zoom;
            track->duration = 0;
        } else {
            t = 1.0f - (f32)track->time / (f32)track->duration;
            center->x = bowserToss_Lerp(t, track->keys[1].center.x, track->keys[0].center.x);
            center->y = bowserToss_Lerp(t, track->keys[1].center.y, track->keys[0].center.y);
            center->z = bowserToss_Lerp(t, track->keys[1].center.z, track->keys[0].center.z);
            rot->x = bowserToss_AngleLerp(t, track->keys[1].rot.x, track->keys[0].rot.x);
            rot->y = bowserToss_AngleLerp(t, track->keys[1].rot.y, track->keys[0].rot.y);
            rot->z = bowserToss_AngleLerp(t, track->keys[1].rot.z, track->keys[0].rot.z);
            CZoomM[i] = bowserToss_Lerp(t, track->keys[1].zoom, track->keys[0].zoom);
            if (track->time > 0) {
                track->time--;
            } else {
                track->time++;
            }
        }
        if (rot->x >= 360.0) {
            rot->x -= 360.0;
        } else if (rot->x < 0.0) {
            rot->x += 360.0;
        }
        if (rot->y >= 360.0) {
            rot->y -= 360.0;
        } else if (rot->y < 0.0) {
            rot->y += 360.0;
        }
        if (rot->z >= 360.0) {
            rot->z -= 360.0;
        } else if (rot->z < 0.0) {
            rot->z += 360.0;
        }
        track->moving = 1;
        bowserToss_CameraApply(i);
    }
}

// Store a camera as the start or end of a move.
void bowserToss_CameraKeyStore(s32 cam, s32 index) {
    BowserTossCamTrack *track = &bowserToss_CameraTrack[cam];
    Vec *center = &CenterM[cam];
    Vec *rot = &CRotM[cam];
    BowserTossCamKey *key;

    if (rot->x >= 360.0) {
        rot->x -= 360.0;
    } else if (rot->x < 0.0) {
        rot->x += 360.0;
    }
    if (rot->y >= 360.0) {
        rot->y -= 360.0;
    } else if (rot->y < 0.0) {
        rot->y += 360.0;
    }
    if (rot->z >= 360.0) {
        rot->z -= 360.0;
    } else if (rot->z < 0.0) {
        rot->z += 360.0;
    }
    key = &track->keys[index];
    key->center.x = center->x;
    key->center.y = center->y;
    key->center.z = center->z;
    key->rot.x = rot->x;
    key->rot.y = rot->y;
    key->rot.z = rot->z;
    key->zoom = CZoomM[cam];
    key->unk_1C = key->unk_20 = 0.0f;
}

// Start a camera move.
void bowserToss_CameraMoveSet(s32 cam, f32 cx, f32 cy, f32 cz, f32 rx, f32 ry, f32 rz, f32 zoom, s32 duration) {
    BowserTossCamTrack *track = &bowserToss_CameraTrack[cam];
    Vec *center = &CenterM[cam];
    Vec *rot = &CRotM[cam];

    if (duration > 0) {
        track->time = duration - 1;
        track->duration = duration;
        if (cx != 65535.0f) {
            track->keys[0].center.x = cx;
        } else {
            track->keys[0].center.x = center->x;
        }
        if (cy != 65535.0f) {
            track->keys[0].center.y = cy;
        } else {
            track->keys[0].center.y = center->y;
        }
        if (cz != 65535.0f) {
            track->keys[0].center.z = cz;
        } else {
            track->keys[0].center.z = center->z;
        }
        if (rx != 65535.0f) {
            track->keys[0].rot.x = rx;
        } else {
            track->keys[0].rot.x = rot->x;
        }
        if (ry != 65535.0f) {
            track->keys[0].rot.y = ry;
        } else {
            track->keys[0].rot.y = rot->y;
        }
        if (rz != 65535.0f) {
            track->keys[0].rot.z = rz;
        } else {
            track->keys[0].rot.z = rot->z;
        }
        if (zoom != 65535.0f) {
            track->keys[0].zoom = zoom;
        } else {
            track->keys[0].zoom = CZoomM[cam];
        }
        bowserToss_CameraKeyStore(cam, 1);
    }
}

// Set a camera's position from its centre, angle and zoom.
void bowserToss_CameraApply(s32 camIndex) {
    HuCamera *camera = &gCameraList[camIndex];
    f32 rx = CRotM[camIndex].x;
    f32 ry = CRotM[camIndex].y;

    camera->pos.x = sindf(ry) * cosdf(rx) * CZoomM[camIndex] + CenterM[camIndex].x;
    camera->pos.y = -sindf(rx) * CZoomM[camIndex] + CenterM[camIndex].y;
    camera->pos.z = cosdf(ry) * cosdf(rx) * CZoomM[camIndex] + CenterM[camIndex].z;
    camera->at.x = CenterM[camIndex].x;
    camera->at.y = CenterM[camIndex].y;
    camera->at.z = CenterM[camIndex].z;
    camera->up.x = sindf(ry) * sindf(rx);
    camera->up.y = cosdf(rx);
    camera->up.z = cosdf(ry) * sindf(rx);
}

// Shortest difference between two angles.
f32 bowserToss_AngleDiff(f32 a, f32 b) {
    f32 diff;

    if (a >= 360.0f) {
        a -= 360.0f;
    } else if (a < 0.0f) {
        a += 360.0f;
    }
    if (b >= 360.0f) {
        b -= 360.0f;
    } else if (b < 0.0f) {
        b += 360.0f;
    }
    diff = a - b;
    if (diff <= -180.0f) {
        diff += 360.0f;
    } else if (diff >= 180.0f) {
        diff -= 360.0f;
    }
    return diff;
}

// Turn an angle towards a target.
f32 bowserToss_AngleApproach(f32 target, f32 current, f32 speed) {
    f32 diff;
    f32 delta;

    if (target >= 360.0) {
        target -= 360.0;
    } else if (target < 0.0) {
        target += 360.0;
    }
    if (current >= 360.0) {
        current -= 360.0;
    } else if (current < 0.0) {
        current += 360.0;
    }
    diff = fmod(target - current + 360.0, 360.0);
    if (diff < 180.0) {
        if (diff <= speed) {
            delta = diff;
        } else {
            delta = speed;
        }
    } else if (360.0 - diff <= speed) {
        delta = -(360.0 - diff);
    } else {
        delta = -speed;
    }
    delta += current;
    if (delta >= 360.0) {
        delta -= 360.0;
    } else if (delta < 0.0) {
        delta += 360.0;
    }
    return delta;
}

// Blend between two values.
f32 bowserToss_Lerp(f32 t, f32 from, f32 to) {
    return from + (t * (to - from));
}

// Blend between two angles.
f32 bowserToss_AngleLerp(f32 a, f32 b, f32 c) {
    return bowserToss_AngleApproach(c, b, __builtin_fabsf(bowserToss_AngleDiff(c, b) * a));
}

// Blend between two matrices.
void bowserToss_MtxLerp(f32 *from, f32 *to, f32 *out, f32 t) {
    s32 i;

    for (i = 0; i < 16; i++) {
        out[i] = from[i] + t * (to[i] - from[i]);
    }
}

// Store a work pointer in an object.
void bowserToss_WorkPtrSet(omObjData *obj, u32 color) {
    obj->work[0] = color >> 24;
    obj->work[1] = (color >> 16) & 0xFF;
    obj->work[2] = (color >> 8) & 0xFF;
    obj->work[3] = color & 0xFF;
}

// Get the work pointer of an object.
u32 bowserToss_WorkPtrGet(omObjData *obj) {
    BowserTossColor color;

    color.c.r = obj->work[0];
    color.c.g = obj->work[1];
    color.c.b = obj->work[2];
    color.c.a = obj->work[3];
    return color.rgba;
}

s16 Hu3DObjIndexGet(HmfData *, void *);
void bowserToss_HookAnimBake(s16, s16, BowserTossAnimBuf *, s16, s16, s16);

// Record the path of a model's hook through a motion.
BowserTossAnimBuf *bowserToss_HookAnimCreate(s16 model, s16 step, void *motion, s16 alt, s16 keepModel) {
    D_800CCF58_main_Struct *sprite;
    HmfData *hmf;
    s16 count;
    BowserTossAnimBuf *buf;

    if (alt != 0) {
        sprite = &D_800CCF58_main[HmfModelData[model].unk06];
    } else {
        sprite = &D_800CCF58_main[HmfModelData[model].unk02];
    }
    hmf = HmfModelData[model].hmf;
    count = Hu3DObjIndexGet(hmf, motion);
    buf = HuMemAlloc(sizeof(BowserTossAnimBuf));
    buf->frameData = HuMemAlloc(((sprite->unk02 + step) / step) * 64);
    buf->keys = HuMemAlloc(hmf->unk16 * 2);
    buf->frames = sprite->unk02;
    buf->step = step;
    bowserToss_HookAnimBake(model, step, buf, count, alt, keepModel);
    return buf;
}

extern void *D_800D1358_main;
extern void *D_800D04B4_main;
extern s16 D_800CD1B0_main;
extern s16 D_800D138A_main;
extern f32 D_800D5A00_main[4][4];
void Hu3DMotionExec(HmfData *, f32, D_800CCF58_main_Struct *, s32);
void Hu3DNodeMtxWalk(HmfData *, s32, s16);

// Fill in the matrices of a hook path.
void bowserToss_HookAnimBake(s16 model, s16 step, BowserTossAnimBuf *buf, s16 count, s16 alt, s16 frame) {
    HmfData *hmf = HmfModelData[model].hmf;
    D_800CCF58_main_Struct *main = &D_800CCF58_main[HmfModelData[model].unk02];
    D_800CCF58_main_Struct *sub = &D_800CCF58_main[HmfModelData[model].unk06];
    s16 i;

    D_800D1358_main = buf->frameData;
    D_800D04B4_main = buf->keys;
    D_800CD1B0_main = 0;
    guMtxIdentF(D_800D5A00_main);
    if (alt != 0) {
        for (i = 0; i < sub->unk02; i += step) {
            Hu3DMotionExec(hmf, frame, main, 1);
            Hu3DMotionExec(hmf, i, sub, 0);
            D_800D138A_main = 0;
            Hu3DNodeMtxWalk(hmf, 0, count);
        }
    } else {
        for (i = 0; i < main->unk02; i += step) {
            Hu3DMotionExec(hmf, i, main, 1);
            Hu3DMotionExec(hmf, frame, sub, 0);
            D_800D138A_main = 0;
            Hu3DNodeMtxWalk(hmf, 0, count);
        }
    }
}

// Free a hook path.
void bowserToss_HookAnimFree(BowserTossBuffers *buffers) {
    HuMemFree(buffers->unk08);
    HuMemFree(buffers->unk04);
    HuMemFree(buffers);
}

// Create a model that shows a sprite.
s32 bowserToss_BillboardCreate(HuSprite_Unk84_Struct *billboard, RGBA *color, u8 animate) {
    HmfData *hmf;
    Gfx *dlStart;
    Gfx *gfx;
    s32 size;
    s32 model;
    s32 fmt;
    s32 i;

    dlStart = gfx = HuMemAlloc(0x10000);
    model = Hu3DDisplayListModelCreate(0x8C1, dlStart, 4);
    hmf = HmfModelData[model].hmf;
    hmf->unk60->unk50 |= 0x01010000;
    HuMemFree(hmf->unk3C);
    hmf->unk3C = HuMemAllocTag(0x18, D_800CDD6A_main);
    bowserToss_BillboardVtxCreate(billboard, hmf, 1.0f, 0, 0);
    gSPDisplayList(gfx++, osVirtualToPhysical(bowserToss_BillboardDL));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    if (animate) {
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);
    } else {
        gDPSetRenderMode(gfx++, G_RM_ZB_CLD_SURF, G_RM_NOOP2);
    }
    if (billboard->unk18 & 0x8000) {
        gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
    } else {
        gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    }
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)dlStart;
    hmf->unk3C->unk10 = HuMemAllocTag(size, hmf->unk0E);
    bcopy(dlStart, hmf->unk3C->unk10, size);
    HuMemFree(dlStart);
    dlStart = gfx = HuMemAlloc(0x10000);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    if (billboard->unk1A >= 2) {
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        if (billboard->unk18 == 4) {
            gDPLoadTLUT_pal16(gfx++, 0, billboard->unk0C);
        } else {
            gDPLoadTLUT_pal256(gfx++, billboard->unk0C);
        }
        gDPPipeSync(gfx++);
        fmt = 2;
    } else {
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        gDPPipeSync(gfx++);
        fmt = (billboard->unk18 & 0x8000) ? 4 : 0;
    }
    switch (billboard->unk18 & 0xFFF) {
        case 4:
            gDPLoadTextureBlock_4b(gfx++, 0x02000000, fmt,
                                   billboard->unk00->unk04, billboard->unk00->unk06, 0,
                                   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 8:
            gDPLoadTextureBlock(gfx++, 0x02000000, fmt, G_IM_SIZ_8b,
                                billboard->unk00->unk04, billboard->unk00->unk06, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 16:
            gDPLoadTextureBlock(gfx++, 0x02000000, fmt, G_IM_SIZ_16b,
                                billboard->unk00->unk04, billboard->unk00->unk06, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
    }
    gDPPipeSync(gfx++);
    gSPSegment(gfx++, 0x01, osVirtualToPhysical(hmf->unk44[0]));
    gSPVertex(gfx++, 0x01000000, 4, 0);
    gSP2Triangles(gfx++, 0, 1, 2, 0, 1, 3, 2, 0);
    gSPClearGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)dlStart;
    hmf->unk3C->unk14 = HuMemAllocTag(size, hmf->unk0E);
    bcopy(dlStart, hmf->unk3C->unk14, size);
    HuMemFree(dlStart);
    for (i = 0; i < D_800D1FF0_main; i++) {
        gfx = hmf->unk3C->unk00[i + 1] = HuMemAllocTag(0x100, hmf->unk0E);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x02, osVirtualToPhysical(billboard->unk00->unk00));
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk10));
        gDPSetPrimColor(gfx++, 0, 0, color->r, color->g, color->b, color->a);
        gDPPipeSync(gfx++);
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk14));
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
    hmf->unk3C->unk00[0] = hmf->unk3C->unk00[D_800D2008_main + 1];
    return model;
}

// Create another model sharing a sprite model.
s32 bowserToss_BillboardLink(HuSprite_Unk84_Struct *billboard, u16 modelId, RGBA *color) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *src = model->hmf;
    s32 id = Hu3DDisplayListModelCreate(model->unk18, NULL, 4);
    HmfData *dst = HmfModelData[id].hmf;
    Gfx *gfx;
    s32 i;

    dst->unk60->unk50 = src->unk60->unk50;
    HuMemFree(dst->unk3C);
    dst->unk3C = HuMemAllocTag(0x18, D_800CDD6A_main);
    dst->unk3C->unk10 = src->unk3C->unk10;
    dst->unk3C->unk14 = src->unk3C->unk14;
    for (i = 0; i < D_800D1FF0_main; i++) {
        gfx = dst->unk3C->unk00[i + 1] = HuMemAllocTag(0x100, dst->unk0E);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x02, osVirtualToPhysical(billboard->unk00->unk00));
        gSPDisplayList(gfx++, osVirtualToPhysical(dst->unk3C->unk10));
        gDPSetPrimColor(gfx++, 0, 0, color->r, color->g, color->b, color->a);
        gDPPipeSync(gfx++);
        gSPDisplayList(gfx++, osVirtualToPhysical(dst->unk3C->unk14));
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
    dst->unk3C->unk00[0] = dst->unk3C->unk00[D_800D2008_main + 1];
    return id;
}

// Show one frame on a sprite model.
void bowserToss_BillboardFrameSet(u16 modelId, HuSprite_Unk84_Struct *billboard, u16 frame, RGBA *color) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *hmf = model->hmf;
    HmfModelData_Unk64_Unk3C_Struct *lists = hmf->unk3C;
    Gfx *gfx = lists->unk00[D_800D2008_main + 1];

    lists->unk00[0] = gfx;
    gDPPipeSync(&gfx[0]);
    gSPSegment(&gfx[1], 0x02, osVirtualToPhysical(billboard->unk00[frame].unk00));
    gSPDisplayList(&gfx[2], osVirtualToPhysical(hmf->unk3C->unk10));
    gDPSetPrimColor(&gfx[3], 0, 0, color->r, color->g, color->b, color->a);
    gDPPipeSync(&gfx[4]);
    gSPDisplayList(&gfx[5], osVirtualToPhysical(hmf->unk3C->unk14));
    gDPPipeSync(&gfx[6]);
    gSPEndDisplayList(&gfx[7]);
}

// Make the vertices of a sprite model.
s32 bowserToss_BillboardVtxCreate(HuSprite_Unk84_Struct *billboard, HmfData *hmf, f32 scale, u16 offsetX, u16 offsetY) {
    Vtx *vtxStart;
    Vtx *vtx;
    Vtx_t *dst;
    Vtx_t *src;
    s32 tmemSize;
    s32 width;
    s32 height;
    s32 quadW;
    s32 quadH;
    s32 bytes;
    s32 strips;
    s32 stripTexH;
    s32 stripH;
    s32 vtxCount;
    s32 i;
    s32 j;

    if (billboard->unk1A >= 2) {
        tmemSize = 0x800;
    } else {
        tmemSize = 0x1000;
    }
    width = billboard->unk00->unk04;
    height = billboard->unk00->unk06;
    quadW = width * 100.0 * scale / 32.0;
    quadH = height * 100.0 * scale / 32.0;
    if ((billboard->unk18 & 0xFFF) == 4) {
        bytes = ((width + 1) & 0xFFFE) * height * 4;
    } else {
        bytes = width * height * billboard->unk18;
    }
    bytes = (bytes < 0) ? (bytes + 7) : bytes;
    bytes >>= 3;
    strips = bytes / tmemSize;
    if (strips <= 0) {
        strips = 1;
    }
    stripTexH = height / strips;
    stripH = quadH / strips;
    vtxCount = strips * 4;
    vtxStart = vtx = HuMemAllocTag(vtxCount * sizeof(Vtx), hmf->unk0E);
    memset(vtxStart, 0, vtxCount * sizeof(Vtx));
    for (i = 0; i < strips; i++, vtx += 4) {
        vtx[0].v.ob[0] = (s32)(quadW * 0.5);
        vtx[0].v.ob[1] = (s32)(quadH * 0.5 - stripH * i);
        vtx[0].v.tc[0] = (width - 1) * 64;
        vtx[0].v.tc[1] = 0;
        vtx[1].v.ob[0] = (s32)(quadW * 0.5);
        vtx[1].v.ob[1] = (s32)(quadH * 0.5 - stripH * (i + 1));
        vtx[1].v.tc[0] = (width - 1) * 64;
        vtx[1].v.tc[1] = (stripTexH - 1) * 64;
        vtx[2].v.ob[0] = (s32) - (quadW * 0.5);
        vtx[2].v.ob[1] = (s32)(quadH * 0.5 - stripH * i);
        vtx[2].v.tc[0] = 0;
        vtx[2].v.tc[1] = 0;
        vtx[3].v.ob[0] = (s32) - (quadW * 0.5);
        vtx[3].v.ob[1] = (s32)(quadH * 0.5 - stripH * (i + 1));
        vtx[3].v.tc[0] = 0;
        vtx[3].v.tc[1] = (stripTexH - 1) * 64;
        for (j = 0; j < 4; j++) {
            vtx[j].v.ob[0] += offsetX;
            vtx[j].v.ob[1] += offsetY;
            vtx[j].v.ob[2] = 0;
            vtx[j].v.flag = 0;
            vtx[j].v.cn[3] = 0xFF;
            vtx[j].v.cn[0] = vtx[j].v.cn[1] = vtx[j].v.cn[2] = 0;
        }
    }
    vtx = vtxStart;
    for (i = 0; i < D_800D1FF0_main; i++) {
        hmf->unk44[i] = HuMemAllocTag(vtxCount * sizeof(Vtx), hmf->unk0E);
        dst = &hmf->unk44[i]->v;
        src = &vtx->v;
        for (j = 0; j < vtxCount; j++) {
            *(dst++) = *(src++);
        }
    }
    HuMemFree(vtxStart);
    return strips;
}
