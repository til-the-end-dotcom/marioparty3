#include "common.h"
#include "theBeatGoesOn.h"

extern s8 theBeatGoesOn_SequenceStep;

typedef struct BeatGoesOnWork {
    /* 0x00 */ f32 cursorSpeed;
    /* 0x04 */ s16 cursorX;
    /* 0x06 */ s16 cursorY;
    /* 0x08 */ u8 cursorOnF;
    /* 0x09 */ u8 inTimeF;
    /* 0x0A */ u16 popKind;
    /* 0x0C */ u8 popF;
    /* 0x0D */ char unk0D;
    /* 0x0E */ s16 newNoteX;
    /* 0x10 */ s16 newNoteY;
    /* 0x12 */ s16 missX;
    /* 0x14 */ s16 missY;
    /* 0x16 */ u8 rowsShownF;
    /* 0x17 */ u8 cursorShownF;
    /* 0x18 */ u8 newNoteShownF;
    /* 0x19 */ u8 missShownF;
    /* 0x1A */ u8 emptyShownF[16];
    /* 0x2A */ u8 aShownF[16];
    /* 0x3A */ u8 bShownF[16];
    /* 0x4A */ u8 zShownF[16];
} BeatGoesOnWork;
extern omObjData *theBeatGoesOn_BarObj;

typedef struct BeatGoesOnFlowData {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 unk02;
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u8 unk06;
    /* 0x07 */ char unk07;
    /* 0x08 */ s32 unk08[4];
    /* 0x18 */ u8 unk18[4];
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s16 unk24;
} BeatGoesOnFlowData;

typedef struct BeatSprFrame {
    /* 0x00 */ s16 index;
    /* 0x02 */ char unk02[6];
} BeatSprFrame; // sizeof 0x8

typedef struct BeatSprCel {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ BeatSprFrame *frames;
} BeatSprCel; // sizeof 0x8

typedef struct BeatSprBank {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ BeatSprCel *cels;
    /* 0x14 */ char unk14[4];
} BeatSprBank; // sizeof 0x18
extern BeatSprBank *HuAnimDataTbl;

typedef struct BeatSprInfo {
    /* 0x00 */ u16 model;
    /* 0x02 */ u16 bank;
    /* 0x04 */ s16 frame;
    /* 0x06 */ s16 cel;
    /* 0x08 */ char unk08[0x1C];
} BeatSprInfo; // sizeof 0x24
extern BeatSprInfo *D_800CBB60_main;

typedef struct BeatSprOffset {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} BeatSprOffset;
extern BeatSprOffset theBeatGoesOn_TorchOffsets[];

typedef struct BeatIconWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ u32 timer;
    /* 0x10 */ u8 delay;
    /* 0x14 */ f32 angle;
    /* 0x18 */ BeatSprInfo *info;
    /* 0x1C */ s8 id;
} BeatIconWork; // sizeof 0x20

void HuTexSizeGet(void *, void *);
typedef struct BeatTexSize {
    /* 0x00 */ u16 w;
    /* 0x02 */ u16 h;
} BeatTexSize;
extern BeatTexSize theBeatGoesOn_WaterTexSize;
extern f32 theBeatGoesOn_WaterScroll;
void theBeatGoesOn_WaterUpdate(omObjData *obj);

typedef struct BeatSlot {
    s16 id;
    s16 len;
} BeatSlot;
extern BeatSlot theBeatGoesOn_Sequence[];
u16 theBeatGoesOn_NoteRandom(s8 idx);

typedef struct BeatInputWork {
    char pad0[0x18];
    u8 newNoteShownF;
    char pad19;
    u8 emptyShownF[0x10];
    u8 aShownF[0x10];
    u8 bShownF[0x10];
    u8 zShownF[0x10];
} BeatInputWork;
extern s8 theBeatGoesOn_SequenceLength;

void Hu3DCam3DToViewport(s16, Vec *, Vec2f *);
void HuSprPosSet(s16 group, s16 member, s16 arg2, s16 arg3);
extern s16 theBeatGoesOn_BackGrp;

extern s16 theBeatGoesOn_HitFxModels[];
extern omObjData *D_800EC598_minigame[];
extern omObjData *theBeatGoesOn_DrummerObj;
extern u8 D_800EBEB0_minigame[];
extern s8 theBeatGoesOn_StartOrderNo;
extern s16 D_800EBE28_minigame;
extern s16 D_800EC1B8_minigame;
extern s16 D_800EC280_minigame;
extern BeatGoesOnFlowData theBeatGoesOn_FlowData;
void Hu3DGridHitListInit(void *, s32);
void func_800E1804_minigame(void);
void theBeatGoesOn_FlowDataInit(BeatGoesOnFlowData *player);
void theBeatGoesOn_CameraSet(void);
void theBeatGoesOn_GameUpdate(omObjData *);
void theBeatGoesOn_DancerInit(omObjData *);
void theBeatGoesOn_DrummerInit(omObjData *);
void theBeatGoesOn_DrummerUpdate(omObjData *);
void theBeatGoesOn_SequenceInit(void);
extern s16 theBeatGoesOn_DrumAModel;
extern s16 theBeatGoesOn_DrumBModel;
extern s16 theBeatGoesOn_DrumZModel;
typedef struct BeatGoesOnCount {
    /* 0x00 */ s16 noteTimer;
    /* 0x02 */ s8 waitTimer;
} BeatGoesOnCount;
void theBeatGoesOn_PlayerInit(omObjData *obj);
void theBeatGoesOn_WaterInit(omObjData *obj);
void theBeatGoesOn_BarCreate(omObjData *);

extern s16 theBeatGoesOn_DancerReadySpr;
extern s16 theBeatGoesOn_DancerCalmSpr;
extern s16 theBeatGoesOn_DancerThrowSpr;
extern s16 theBeatGoesOn_DancerNo;
extern s16 theBeatGoesOn_TorchAnim;
s16 SprModelRead(s32, s32, s32);
s16 HmfSprModelLink(s16, s32);
void HmfSprFrameSet(s16, s32);
void theBeatGoesOn_DancerUpdate(omObjData *);

extern s8 theBeatGoesOn_DancerPose;
extern u8 D_800D6A90_main;
void theBeatGoesOn_TorchPlace(omObjData *obj);
Vec *theBeatGoesOn_DirGet(Vec *out, Vec *a, Vec *b);
#define BG_ANIM_DONE(mdl) (HmfModelData[mdl].unk40 >= D_800CCF58_main[HmfModelData[mdl].unk02].unk02 - 2.0f)

extern s32 theBeatGoesOn_BackY;
extern u16 theBeatGoesOn_RowSprites[2];
extern u16 theBeatGoesOn_CursorSprite;
extern u16 theBeatGoesOn_NewNoteSprite;
extern u16 theBeatGoesOn_MissSprite;
extern u16 theBeatGoesOn_EmptySprites[16];
extern u16 theBeatGoesOn_ASprites[16];
extern u16 theBeatGoesOn_BSprites[16];
extern u16 theBeatGoesOn_ZSprites[16];
void theBeatGoesOn_BarUpdate(omObjData *obj);

// Entry point: set up the drummer, the dancers, the players and the note bar.
void theBeatGoesOn_OvlEntry(void) {
    omObjData *obj;
    s32 i;
    u16 model;

    Hu3DAnimInit(32);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 0x40);
    HmfSprInit(0x40);
    omInitObjMan(32, 0);
    omSysObjInit();
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    func_800E1804_minigame();
    theBeatGoesOn_CameraSet();
    theBeatGoesOn_FlowDataInit(&theBeatGoesOn_FlowData);
    MgFlowInit(&theBeatGoesOn_FlowData);
    HmfLightColorSet(1, 0x40, 0x40, 0x40);
    HmfLightDirSet(1, 0.0f, 0.0f, 100.0f);
    omSetStatBit(omAddObj(0, 0, 0, -1, theBeatGoesOn_GameUpdate), 0xA0);
    omSetStatBit(omAddObj(0, 1, 0, -1, theBeatGoesOn_WaterInit), 0xA0);
    theBeatGoesOn_DrummerObj = omAddObj(0, 4, 5, -1, theBeatGoesOn_DrummerInit);
    model = ModelRead3(0x41000A, 0x819);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            theBeatGoesOn_HitFxModels[0] = model;
        } else {
            theBeatGoesOn_HitFxModels[i] = Hu3DModelLink(model);
        }
        Hu3DModelAttrChange(theBeatGoesOn_HitFxModels[i], 4, 4);
    }
    obj = omAddObj(1, 0, 0, -1, theBeatGoesOn_BarCreate);
    theBeatGoesOn_BarObj = obj;
    omSetStatBit(obj, 0xA0);
    theBeatGoesOn_StartOrderNo = (rand8() & 0xFF) * 3U >> 5;
    for (i = 0; i < 4; i++) {
        D_800EC598_minigame[i] = omAddObj(2, 7, 10, -1, theBeatGoesOn_PlayerInit);
    }
    for (i = 0; i < 5; i++) {
        omSetStatBit(omAddObj(3, 4, 2, -1, theBeatGoesOn_DancerInit), 0xA0);
    }
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    WipeCreateIn(0xFF, 16);
}

// Fill the game flow data: a minigame with no timer.
void theBeatGoesOn_FlowDataInit(BeatGoesOnFlowData *player) {
    s32 i;

    player->unk00 = 0; // type: which start and finish messages
    player->unk01 = 0;
    player->unk02 = 2; // timerMode: stands still
    player->unk03 = 0;
    player->unk04 = 0;
    player->unk05 = 0;
    player->unk06 = 0;
    player->unk1C = 64; // openDelay
    player->unk1E = -1; // timer: off
    player->unk20 = 0; // timeLimit
    player->unk22 = -1; // finishDelay: off
    player->unk24 = 150; // closeDelay
    for (i = 0; i < 4; i++) {
        player->unk08[i] = 0;
        player->unk18[i] = 0xFF;
    }
}

// The opening camera, on the drummer.
void theBeatGoesOn_CameraSet(void) {
    f32 temp_f20;
    s16 temp_v0;
    u8 temp_s1;

    Center.x = 0.0f;
    Center.y = 110.0f;
    Center.z = 140.0f;
    CRot.x = -40.0f;
    temp_f20 = Center.x;
    CRot.z = temp_f20;
    CRot.y = temp_f20;
    CZoom = 1060.0f;
    omCameraInit(1U);
    temp_v0 = omCameraViewAdd();
    temp_s1 = temp_v0 & 0xFF;
    ScissorSet(temp_s1, temp_f20, temp_f20, 320.0f, 240.0f);
    ViewportSet(temp_s1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(temp_v0, 30.0f, 80.0f, 8000.0f);
}

// Move the camera out to the wide view.
void theBeatGoesOn_CameraPullBack(f32 frames) {
    f32 zoomStep = 1500.0f;
    f32 centerStep = -500.0f;
    f32 rotStep = -20.0f;
    Vec pos;
    Vec2f screen;

    CZoom += zoomStep / frames;
    if (CZoom > 2200.0f) {
        CZoom = 2200.0f;
    }
    Center.z += centerStep / frames;
    if (Center.z < 380.0f) {
        Center.z = 380.0f;
    }
    CRot.x += rotStep / frames;
    if (CRot.x < -30.0f) {
        CRot.x = -30.0f;
    }
    pos.x = 0.0f;
    pos.y = -100.0f;
    pos.z = -1794.6355f;
    Hu3DCam3DToViewport(0, &pos, &screen);
    HuSprPosSet(theBeatGoesOn_BackGrp, 0, 160, screen.y + -50.0f);
}

// Move the camera in on the player at the front.
void theBeatGoesOn_CameraToPlayer(f32 frames) {
    f32 zoomStep = -1500.0f;
    f32 centerStep = 500.0f;
    f32 rotStep = 20.0f;
    Vec pos;
    Vec2f screen;

    CZoom += zoomStep / frames;
    if (CZoom < 700.0f) {
        CZoom = 700.0f;
    }
    Center.z += centerStep / frames;
    if (Center.z > 880.0f) {
        Center.z = 880.0f;
    }
    CRot.x += rotStep / frames;
    if (CRot.x > -10.0f) {
        CRot.x = -10.0f;
    }
    pos.x = 0.0f;
    pos.y = -100.0f;
    pos.z = -1794.6355f;
    Hu3DCam3DToViewport(0, &pos, &screen);
    HuSprPosSet(theBeatGoesOn_BackGrp, 0, 160, screen.y + -50.0f);
}

// Intro: move from the drummer out to the wide view.
void theBeatGoesOn_CameraIntro(f32 frames) {
    f32 zoomStep = 1140.0f;
    f32 centerStep = 240.0f;
    f32 rotStep = 10.0f;
    Vec pos;
    Vec2f screen;

    CZoom += zoomStep / frames;
    if (CZoom > 2200.0f) {
        CZoom = 2200.0f;
    }
    Center.z += centerStep / frames;
    if (Center.z > 380.0f) {
        Center.z = 380.0f;
    }
    CRot.x += rotStep / frames;
    if (CRot.x > -30.0f) {
        CRot.x = -30.0f;
    }
    pos.x = 0.0f;
    pos.y = -100.0f;
    pos.z = -1794.6355f;
    Hu3DCam3DToViewport(0, &pos, &screen);
    HuSprPosSet(theBeatGoesOn_BackGrp, 0, 160, screen.y + -50.0f);
}

// Move the camera back to the drummer.
void theBeatGoesOn_CameraToDrummer(f32 frames) {
    f32 zoomStep = -1140.0f;
    f32 centerStep = -240.0f;
    f32 rotStep = -10.0f;
    Vec pos;
    Vec2f screen;

    CZoom += zoomStep / frames;
    if (CZoom < 1060.0f) {
        CZoom = 1060.0f;
    }
    Center.z += centerStep / frames;
    if (Center.z < 140.0f) {
        Center.z = 140.0f;
    }
    CRot.x += rotStep / frames;
    if (CRot.x < -40.0f) {
        CRot.x = -40.0f;
    }
    pos.x = 0.0f;
    pos.y = -100.0f;
    pos.z = -1794.6355f;
    Hu3DCam3DToViewport(0, &pos, &screen);
    HuSprPosSet(theBeatGoesOn_BackGrp, 0, 160, screen.y + -50.0f);
}

extern u8 D_800D6A90_main;
extern u16 D_800A1906_main;
extern s32 theBeatGoesOn_ExitTimer;
extern s32 theBeatGoesOn_ResultTimer;
extern s8 theBeatGoesOn_QuitF;
extern u8 theBeatGoesOn_FlowResult[];
void HuAudSeqStop(void);
void HuAudFXStopAll(void);
void func_800E1840_minigame(void);
void MgPlayerEffectPlay(omObjData *, s32, f32, f32, f32, f32, s32);
u16 MgFlowTimeGet(void);
void MgFlowStateSet(s8);
u8 MgFlowUpdate(void);

// Music, result messages, pause menu and leaving the overlay.
void theBeatGoesOn_GameUpdate(omObjData *arg0) {
    omObjData *obj;
    s32 i;

    if (omPauseChk() + D_800D6A90_main != 0) {
        return;
    }
    if (theBeatGoesOn_QuitF == 0 && D_800D530C_main == 1) {
        HuAudFXStopAll();
        if (!(D_800A1906_main & 4)) {
            HuAudSeqFadeOut(30);
        } else {
            HuAudSeqStop();
        }
        MgFlowStateSet(5);
        theBeatGoesOn_QuitF = 1;
    }
    func_800E1840_minigame();
    switch (MgFlowUpdate()) {
        case 0:
            if (MgFlowTimeGet() == 16) {
                HuAudSeqPlay(0x3F);
                HuAudFXPlay(0x40B);
            } else if (MgFlowTimeGet() >= 27) {
                theBeatGoesOn_CameraIntro(40.0f);
            }
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            if (theBeatGoesOn_ResultTimer == 0) {
                HuAudFXFadeOutAll(30);
                if (theBeatGoesOn_FlowResult[0] == 0) {
                    obj = D_800EC598_minigame[theBeatGoesOn_FlowResult[0x12]];
                    Hu3DModelAttrChange(obj->model[3], 4, 4);
                    Hu3DModelAttrChange(obj->model[4], 4, 4);
                    Hu3DModelAttrChange(obj->model[5], 4, 4);
                }
            } else if (theBeatGoesOn_ResultTimer == 30) {
                if (theBeatGoesOn_FlowResult[0] == 4) {
                    for (i = 0; i < 4; i++) {
                        obj = D_800EC598_minigame[i];
                        if (obj->work[0] == PLAYER_OUT) {
                            Hu3DModelAttrChange(obj->model[6], 4, 4);
                        } else {
                            MgPlayerEffectPlay(obj, 6, obj->trans.x, -50.0f, obj->trans.z + 50.0f, 45.0f, 0);
                            Hu3DModelAttrChange(obj->model[3], 4, 4);
                            Hu3DModelAttrChange(obj->model[4], 4, 4);
                            Hu3DModelAttrChange(obj->model[5], 4, 4);
                        }
                    }
                }
            }
            theBeatGoesOn_ResultTimer++;
            break;
        case 4:
            if (MgFlowTimeGet() == 1) {
                switch (theBeatGoesOn_FlowResult[0]) {
                    case 0:
                        GMesCreate(0x16, GwPlayer[theBeatGoesOn_FlowResult[0x12]].chr);
                        HuAudSeqPlay(0x65);
                        break;
                    case 4:
                        GMesCreate(0x20);
                        HuAudSeqPlay(0x6C);
                        break;
                }
                theBeatGoesOn_FlowResult[0] = 9;
            }
            break;
        case 5:
            if (theBeatGoesOn_ExitTimer == 0) {
                WipeCreateOut(0, 20);
            } else if (WipeStatGet() == 0 && !(D_800A1906_main & 4)) {
                omOvlReturnEx(1);
            }
            theBeatGoesOn_ExitTimer++;
            break;
    }
}

// Create one of the five bamboo dancers and the torch in their hand.
void theBeatGoesOn_DancerInit(omObjData *obj) {
    BeatIconWork *work;
    s16 model;

    obj->data = HuMemAllocTag(sizeof(BeatIconWork), 0x7918);
    memset(obj->data, 0, sizeof(BeatIconWork));
    work = obj->data;
    work->id = theBeatGoesOn_DancerNo;
    if (work->id == 4) {
        work->delay = 0;
    } else if (work->id == 0) {
        work->delay = 20;
    } else {
        work->delay = (rand8() & 0xFF) % 20;
    }
    work->angle = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 3.0f;
    if (theBeatGoesOn_DancerNo == 0) {
        model = theBeatGoesOn_DancerCalmSpr = SprModelRead(0x410001, 0, 0x10);
    } else {
        model = HmfSprModelLink(theBeatGoesOn_DancerCalmSpr, 0x10);
    }
    HmfSprFrameSet(model, theBeatGoesOn_DancerNo & 7);
    work->info = &D_800CBB60_main[model];
    obj->model[1] = work->info->model;
    obj->trans.x = sindf(theBeatGoesOn_DancerNo * 45.0f - 90.0f) * 160.0f;
    obj->trans.y = 40.0f;
    obj->trans.z = cosdf(theBeatGoesOn_DancerNo * 45.0f - 90.0f) * 160.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    if (theBeatGoesOn_DancerNo == 0) {
        model = theBeatGoesOn_DancerReadySpr = SprModelRead(0x410000, 0, 0x10);
    } else {
        model = HmfSprModelLink(theBeatGoesOn_DancerReadySpr, 0x10);
    }
    obj->model[0] = D_800CBB60_main[model].model;
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    if (theBeatGoesOn_DancerNo == 0) {
        model = theBeatGoesOn_DancerThrowSpr = SprModelRead(0x410002, 0, 0x10);
    } else {
        model = HmfSprModelLink(theBeatGoesOn_DancerThrowSpr, 0x10);
    }
    obj->model[2] = D_800CBB60_main[model].model;
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    model = obj->model[3] = ModelRead3(0x410003, 0xAA9);
    if (theBeatGoesOn_DancerNo == 0) {
        theBeatGoesOn_TorchAnim = HmfAnimRead(HmfModelData[model].hmf, 0xA008C, "c201n_00_DEF");
    } else {
        HmfAnimLink(HmfModelData[model].hmf, theBeatGoesOn_TorchAnim, 0, "c201n_00_DEF");
        HmfAnimLink(HmfModelData[obj->model[3]].hmf, theBeatGoesOn_TorchAnim, 0, "c201n_00_DEF");
    }
    Hu3DModelRemakeStatic(model);
    Hu3DModelDynamicFree(model);
    Hu3DModelScaleSet(model, 0.6f, 0.6f, 0.6f);
    Hu3DModelPosSet(model, (theBeatGoesOn_DancerNo - 4) * 25 * obj->scale.x, 0.0f, 0.0f);
    MotionRead(obj, 0, 0x410003);
    MotionRead(obj, 1, 0x410004);
    obj->func = theBeatGoesOn_DancerUpdate;
    theBeatGoesOn_DancerNo++;
}

// Put the torch where the dancer's hand is in the current picture.
void theBeatGoesOn_TorchPlace(omObjData *obj) {
    BeatIconWork *work = obj->data;
    BeatSprInfo *info = work->info;
    u16 model = info->model;
    BeatSprCel *cel;
    s16 index;
    f32 vx;
    f32 vy;
    f32 vz;
    f32 x;
    f32 y;
    f32 z;

    obj->rot.x = CRot.x;
    obj->rot.y = CRot.y;
    obj->rot.z = CRot.z;
    Hu3DModelRotSet(model, obj->rot.x, obj->rot.y, obj->rot.z);
    cel = &HuAnimDataTbl[info->bank].cels[info->cel];
    index = cel->frames[info->frame].index;
    vx = theBeatGoesOn_TorchOffsets[index].x - 16;
    vy = 16 - theBeatGoesOn_TorchOffsets[index].y;
    vz = 0.0f;
    x = vx * cosdf(CRot.y) + sindf(CRot.y) * vz;
    y = vy * cosdf(CRot.x) - sindf(CRot.x) * vz;
    z = vy * sindf(CRot.x) + sindf(CRot.x) * vz - vx * sindf(CRot.y) + cosdf(CRot.y) * vz;
    x *= obj->scale.x;
    y *= obj->scale.y;
    z *= obj->scale.z;
    x += obj->trans.x;
    y += obj->trans.y;
    z += obj->trans.z;
    Hu3DModelPosSet(obj->model[3], x, y, z);
    work->pos.x = x;
    work->pos.y = y;
    work->pos.z = z;
    Hu3DModelRotSet(obj->model[3], CRot.x, CRot.y, CRot.z);
}

// Show the dancer calm, ready or throwing; a thrown torch arcs down at the player.
void theBeatGoesOn_DancerUpdate(omObjData *obj) {
    BeatIconWork *work = obj->data;
    Vec dir;
    Vec from;
    Vec to;
    s32 i;

    switch ((u8)theBeatGoesOn_DancerPose) {
        case DANCER_CALM:
            Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
            Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
            Hu3DModelAttrChange(obj->model[1], 4, 0);
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            Hu3DModelAttrChange(obj->model[2], 4, 4);
            Hu3DModelAttrChange(obj->model[3], 4, 0);
            if (BG_ANIM_DONE(obj->model[3])) {
                Hu3DMotionShiftSet(obj->model[3], HmfModelData[obj->motion[0]].unk02, 0, 1, 2);
            }
            work->timer = 0;
            theBeatGoesOn_TorchPlace(obj);
            break;
        case DANCER_READY:
            Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
            Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            Hu3DModelAttrChange(obj->model[2], 4, 4);
            if (BG_ANIM_DONE(obj->model[3])) {
                Hu3DMotionShiftSet(obj->model[3], HmfModelData[obj->motion[0]].unk02, 0, 1, 2);
            }
            theBeatGoesOn_TorchPlace(obj);
            work->angle = 0.0f;
            break;
        case DANCER_THROW:
            if ((u16)omPauseChk() + D_800D6A90_main != 0) {
                break;
            }
            if (work->timer < work->delay) {
                work->timer++;
            } else if (work->delay == work->timer) {
                if (work->id == 4) {
                    HuAudFXPlay(0x408);
                }
                Hu3DModelScaleSet(obj->model[2], obj->scale.x, obj->scale.y, obj->scale.z);
                Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
                Hu3DModelAttrChange(obj->model[2], 4, 0);
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                Hu3DMotionShiftSet(obj->model[3], HmfModelData[obj->motion[1]].unk02, 0, 1, 2);
                work->timer++;
            } else if (work->timer < work->delay + 28) {
                if (work->pos.y > -90.0f) {
                    from.x = work->pos.x;
                    from.y = work->pos.y;
                    from.z = work->pos.z;
                    to.x = 75 - (u8)((rand8() & 0xFF) % 150);
                    to.y = -100.0f;
                    to.z = 5 - (u8)((rand8() & 0xFF) % 10) + 600.0f;
                    theBeatGoesOn_DirGet(&dir, &from, &to);
                    work->pos.x = dir.x * 25.0f + work->pos.x;
                    work->pos.y = dir.y * 25.0f + work->pos.y;
                    work->pos.z = dir.z * 25.0f + work->pos.z;
                    Hu3DModelPosSet(obj->model[3], work->pos.x, sindf(work->angle) * 300.0f + work->pos.y, work->pos.z);
                    work->angle += 8.0f;
                    if (work->angle >= 180.0f) {
                        work->angle = 180.0f;
                    }
                } else {
                    Hu3DModelAttrChange(obj->model[3], 4, 4);
                    Hu3DModelPosSet(obj->model[3], work->pos.x, work->pos.y, work->pos.z);
                }
                work->timer++;
            } else if (work->timer == 28) {
                work->timer = 29;
                if (work->id == 4) {
                    for (i = 0; i < 4; i++) {
                        if (D_800EC598_minigame[i]->work[0] == PLAYER_WAIT_TORCHES) {
                            break;
                        }
                    }
                    D_800EC598_minigame[i]->work[0] = PLAYER_KNOCKED;
                }
            } else if (work->timer > work->delay + 28) {
                work->pos.y -= 2.0f;
                Hu3DModelPosSet(obj->model[3], work->pos.x, work->pos.y, work->pos.z);
                if (work->pos.y < -90.0f && work->id == 0) {
                    theBeatGoesOn_DancerPose = DANCER_CALM;
                    work->timer = 0;
                    theBeatGoesOn_TorchPlace(obj);
                } else {
                    work->timer++;
                }
            }
            break;
    }
}

// Create the drummer and the three drums.
void theBeatGoesOn_DrummerInit(omObjData *obj) {
    BeatGoesOnCount *cnt;

    obj->func = (void *)theBeatGoesOn_DrummerUpdate;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -100.0f;
    obj->work[0] = DRUMMER_CAMERA_BACK;
    obj->data = HuMemAllocTag(sizeof(BeatGoesOnCount), 0x7918);
    memset(obj->data, 0, sizeof(BeatGoesOnCount));
    cnt = obj->data;
    cnt->noteTimer = 0;
    cnt->waitTimer = 0;
    obj->model[0] = ModelRead3(0xA014D, 0x2D9);
    theBeatGoesOn_DrumAModel = obj->model[1] = ModelRead3(0x410009, 0x2D9);
    theBeatGoesOn_DrumBModel = obj->model[2] = ModelRead3(0x410008, 0x2D9);
    theBeatGoesOn_DrumZModel = obj->model[3] = ModelRead3(0x410007, 0x2D9);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DMotionAttrChange(obj->model[1], 2, 1);
    Hu3DMotionAttrChange(obj->model[2], 2, 1);
    Hu3DMotionAttrChange(obj->model[3], 2, 1);
    MotionRead(obj, 4, 0x410009);
    MotionRead(obj, 0, 0xA014F);
    MotionRead(obj, 1, 0xA0150);
    MotionRead(obj, 2, 0xA0151);
    MotionRead(obj, 3, 0xA0152);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DMotionAttrChange(obj->model[2], 2, 2);
    Hu3DMotionAttrChange(obj->model[3], 2, 2);
    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].unk02, 0, 1, 2);
    theBeatGoesOn_SequenceInit();
}

void theBeatGoesOn_BarClear(void);
extern u8 theBeatGoesOn_DemoCameraStep;
s32 MgFlowStateGet(void);
void HuAudSeqStop(void);

// Play the first four notes of the pattern for the players to copy.
void theBeatGoesOn_DrummerUpdate(omObjData *arg0) {
    BeatGoesOnCount *cnt = arg0->data;
    BeatGoesOnWork *w;
    s16 mdl;

    mdl = arg0->model[1];
    if (BG_ANIM_DONE(mdl)) {
        Hu3DMotionAttrChange(mdl, 2, 1);
    }
    mdl = arg0->model[2];
    if (BG_ANIM_DONE(mdl)) {
        Hu3DMotionAttrChange(mdl, 2, 1);
    }
    mdl = arg0->model[3];
    if (BG_ANIM_DONE(mdl)) {
        Hu3DMotionAttrChange(mdl, 2, 1);
    }
    w = theBeatGoesOn_BarObj->data;
    if ((u8)MgFlowStateGet() == 1) {
        if (cnt->waitTimer >= 73) {
            w->rowsShownF = 1;
            w->cursorShownF = 1;
            cnt->waitTimer = 0;
        } else {
            cnt->waitTimer++;
        }
        return;
    }
    if ((u8)MgFlowStateGet() != 2) {
        return;
    }
    if (arg0->work[0] == DRUMMER_DONE) {
        return;
    }
    if (arg0->work[0] == DRUMMER_CAMERA_BACK) {
        theBeatGoesOn_CameraToDrummer(33.0f);
        if (CZoom == 1060.0f && Center.z == 140.0f && CRot.x == -40.0f) {
            arg0->work[0] = DRUMMER_IDLE;
        }
    } else if (arg0->work[0] == DRUMMER_DEMO_END) {
        if (cnt->waitTimer >= 30) {
            HuAudSeqPlay(0x40);
            cnt->waitTimer = 0;
        } else {
            cnt->waitTimer++;
        }
        switch (theBeatGoesOn_DemoCameraStep) {
            case 0:
                theBeatGoesOn_CameraIntro(63.5f);
                if (CZoom == 2200.0f && Center.z == 380.0f && CRot.x == -30.0f) {
                    theBeatGoesOn_DemoCameraStep = 1;
                }
                break;
            case 1:
                theBeatGoesOn_CameraToPlayer(63.5f);
                if (CZoom == 700.0f && Center.z == 880.0f && CRot.x == -10.0f) {
                    theBeatGoesOn_DemoCameraStep = 2;
                    arg0->work[0] = DRUMMER_DONE;
                }
                break;
        }
    } else {
        w->cursorOnF = 1;
        if (theBeatGoesOn_SequenceStep < 4 && cnt->noteTimer >= theBeatGoesOn_Sequence[theBeatGoesOn_SequenceStep].len) {
            if ((u16)theBeatGoesOn_Sequence[theBeatGoesOn_SequenceStep].id == 0x8000) {
                Hu3DMotionShiftSet(arg0->model[0], HmfModelData[arg0->motion[3]].unk02, 0, 1, 2);
                Hu3DMotionSpeedSet(arg0->model[0], 1.0f);
                arg0->work[0] = DRUMMER_PLAY_A;
                w->aShownF[theBeatGoesOn_SequenceStep] = 1;
                w->popF = 1;
                w->popKind = 0x8000;
            } else if ((u16)theBeatGoesOn_Sequence[theBeatGoesOn_SequenceStep].id == 0x4000) {
                Hu3DMotionShiftSet(arg0->model[0], HmfModelData[arg0->motion[1]].unk02, 0, 1, 2);
                Hu3DMotionSpeedSet(arg0->model[0], 1.0f);
                arg0->work[0] = DRUMMER_PLAY_B;
                w->bShownF[theBeatGoesOn_SequenceStep] = 1;
                w->popF = 1;
                w->popKind = 0x4000;
            } else if ((u16)theBeatGoesOn_Sequence[theBeatGoesOn_SequenceStep].id == 0x2000) {
                Hu3DMotionShiftSet(arg0->model[0], HmfModelData[arg0->motion[2]].unk02, 0, 1, 2);
                Hu3DMotionSpeedSet(arg0->model[0], 1.0f);
                arg0->work[0] = DRUMMER_PLAY_Z;
                w->zShownF[theBeatGoesOn_SequenceStep] = 1;
                w->popF = 1;
                w->popKind = 0x2000;
            }
            cnt->noteTimer = 0;
            theBeatGoesOn_SequenceStep++;
        } else {
            if (arg0->work[0] != DRUMMER_IDLE) {
                mdl = arg0->model[0];
                if (BG_ANIM_DONE(mdl)) {
                    Hu3DMotionShiftSet(mdl, HmfModelData[arg0->motion[0]].unk02, 10, 1, 2);
                    Hu3DMotionSpeedSet(arg0->model[0], 1.0f);
                    arg0->work[0] = DRUMMER_IDLE;
                }
            }
            if (arg0->work[0] != DRUMMER_CAMERA_BACK) {
                if (theBeatGoesOn_SequenceStep == 3) {
                    HuAudSeqStop();
                }
                if (BG_ANIM_DONE(arg0->model[0])) {
                    if (theBeatGoesOn_SequenceStep >= 4) {
                        HuAudFXPlay(0x40A);
                        arg0->work[0] = DRUMMER_DEMO_END;
                        theBeatGoesOn_SequenceLength = 4;
                        theBeatGoesOn_SequenceStep = 0;
                        theBeatGoesOn_BarClear();
                        w->cursorOnF = 0;
                    } else {
                        arg0->work[0] = DRUMMER_IDLE;
                    }
                }
            }
            cnt->noteTimer++;
        }
        if (HmfModelData[arg0->model[0]].unk40 == D_800CCF58_main[HmfModelData[arg0->model[0]].unk02].unk02 / 2.0f) {
            if (arg0->work[0] == DRUMMER_PLAY_A) {
                Hu3DMotionShiftSet(arg0->model[1], HmfModelData[arg0->motion[4]].unk02, 0, 1, 2);
                Hu3DMotionSpeedSet(arg0->model[1], 1.0f);
                HuAudFXPlay(0x405);
            } else if (arg0->work[0] == DRUMMER_PLAY_B) {
                Hu3DMotionShiftSet(arg0->model[2], HmfModelData[arg0->motion[4]].unk02, 0, 1, 2);
                Hu3DMotionSpeedSet(arg0->model[2], 1.0f);
                HuAudFXPlay(0x406);
            } else if (arg0->work[0] == DRUMMER_PLAY_Z) {
                Hu3DMotionShiftSet(arg0->model[3], HmfModelData[arg0->motion[4]].unk02, 0, 1, 2);
                Hu3DMotionSpeedSet(arg0->model[3], 1.0f);
                HuAudFXPlay(0x407);
            }
        }
    }
}

// Make the first four notes; the rest are chosen by the players.
void theBeatGoesOn_SequenceInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        theBeatGoesOn_Sequence[i].id = theBeatGoesOn_NoteRandom((s8)i);
        if (i == 0) {
            theBeatGoesOn_Sequence[0].len = 0x1A;
        } else {
            theBeatGoesOn_Sequence[i].len = 0x16;
        }
    }
    for (i = 4; i < 16; i++) {
        theBeatGoesOn_Sequence[i].id = 0;
        theBeatGoesOn_Sequence[i].len = 0x16;
    }
}

// A random button, A, B or Z, leaning away from the previous one.
u16 theBeatGoesOn_NoteRandom(s8 idx) {
    u16 prev;
    u8 r;

    if (idx == 0) {
        prev = 0;
    } else {
        prev = theBeatGoesOn_Sequence[idx - 1].id;
    }
    r = rand8() % 30;
    if (r < 10) {
        if (prev != 0x8000) {
            return 0x8000;
        }
        r = rand8() % 20;
        if (r < 10) {
            return 0x4000;
        }
        return 0x2000;
    }
    if (r < 20) {
        if (prev != 0x4000) {
            return 0x4000;
        }
        r = rand8() % 20;
        if (r < 10) {
            return 0x8000;
        }
        return 0x2000;
    }
    if (prev != 0x2000) {
        return 0x2000;
    }
    r = rand8() % 20;
    if (r < 10) {
        return 0x8000;
    }
    return 0x4000;
}

typedef struct BeatGoesOnTimer {
    /* 0x00 */ s32 timer;
    /* 0x04 */ f32 angle;
} BeatGoesOnTimer;
typedef struct BeatSetupData {
    /* 0x000 */ char unk000[0x5A];
    /* 0x05A */ u8 unk5A;
    /* 0x05B */ u8 unk5B;
    /* 0x05C */ char unk05C[0x8C];
    /* 0x0E8 */ void *unkE8;
    /* 0x0EC */ char unk0EC[0x6C];
    /* 0x158 */ BeatGoesOnTimer *turn;
} BeatSetupData;
typedef struct BeatPosTbl {
    Vec v[4];
} BeatPosTbl;
extern s32 D_800A178C_main[][6];
extern u8 theBeatGoesOn_StartSpotOrders[][4];
extern const BeatPosTbl theBeatGoesOn_RaftSpots;
extern s8 theBeatGoesOn_PlayerNo;
extern s8 theBeatGoesOn_StartSpot;
extern s16 theBeatGoesOn_RaftModel;
void theBeatGoesOn_PlayerUpdate(omObjData *obj);

// Create a player on one of the four rafts with their three drums.
void theBeatGoesOn_PlayerInit(omObjData *obj) {
    BeatPosTbl tbl = theBeatGoesOn_RaftSpots;
    BeatSetupData *data;
    BeatGoesOnTimer *t;
    s8 chr;
    s32 m0;
    s32 m3;

    chr = GwPlayer[theBeatGoesOn_PlayerNo].chr;
    m0 = D_800A178C_main[chr][0];
    m3 = D_800A178C_main[chr][3];
    MgShadowTypeSet(1);
    MgPlayerCreate(obj, m0, m3, (u16)theBeatGoesOn_PlayerNo, 0x2C9, 0x2D9);
    data = obj->data;
    data->unkE8 = HuMemAllocTag(obj->mtncnt * 0xC, 0x7918);
    data->unk5A = obj->model[0];
    data->unk5B = 1;
    data->turn = HuMemAllocTag(8, 0x7918);
    memset(data->turn, 0, 8);
    t = data->turn;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->work[0] = PLAYER_STEP_UP;
    theBeatGoesOn_StartSpot = theBeatGoesOn_StartSpotOrders[(u8)theBeatGoesOn_StartOrderNo][theBeatGoesOn_PlayerNo];
    obj->trans.x = tbl.v[theBeatGoesOn_StartSpot].x;
    obj->trans.y = tbl.v[theBeatGoesOn_StartSpot].y;
    obj->trans.z = tbl.v[theBeatGoesOn_StartSpot].z;
    t->angle = theBeatGoesOn_StartSpot * 90.0f;
    t->timer = 0;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    if (theBeatGoesOn_PlayerNo == 0) {
        theBeatGoesOn_RaftModel = obj->model[2] = ModelRead3(0x410006, 0x2D9);
    } else {
        obj->model[2] = Hu3DModelLink(theBeatGoesOn_RaftModel);
    }
    obj->model[3] = Hu3DModelLink(theBeatGoesOn_DrumAModel);
    obj->model[4] = Hu3DModelLink(theBeatGoesOn_DrumBModel);
    obj->model[5] = Hu3DModelLink(theBeatGoesOn_DrumZModel);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[4], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[5], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DMotionAttrChange(obj->model[3], 2, 1);
    Hu3DMotionAttrChange(obj->model[4], 2, 1);
    Hu3DMotionAttrChange(obj->model[5], 2, 1);
    MotionRead(obj, 8, 0x410009);
    obj->work[2] = 0;
    obj->model[6] = ModelRead3(0x41000B, 0x81D);
    Hu3DModelScaleSet(obj->model[6], 1.5f, 1.0f, 1.0f);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0x55));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 7, HuCharDataIdGet(chr, 0x33));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 0x3A));
    MotionRead(obj, 9, HuCharDataIdGet(chr, 0x36));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0x56));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x57));
    MotionRead(obj, 5, HuCharDataIdGet(chr, 0x58));
    MotionRead(obj, 6, HuCharDataIdGet(chr, 0x1A));
    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].unk02, 0, 0x1E, 2);
    obj->work[1] = 0;
    obj->func = theBeatGoesOn_PlayerUpdate;
    theBeatGoesOn_PlayerNo++;
}

const BeatPosTbl theBeatGoesOn_RaftSpots = {
    {
        { 0.0f, -90.0f, 600.0f },
        { 600.0f, -90.0f, 0.0f },
        { 0.0f, -90.0f, -600.0f },
        { -600.0f, -90.0f, 0.0f },
    },
};

typedef struct BeatGoesOnObjData {
    /* 0x000 */ char unk000[0x57];
    /* 0x057 */ s8 pad;
    /* 0x058 */ char unk058;
    /* 0x059 */ s8 playerNo;
    /* 0x05A */ char unk05A[0xFE];
    /* 0x158 */ BeatGoesOnTimer *turn;
} BeatGoesOnObjData;
extern s8 theBeatGoesOn_DancerPose;
extern f32 theBeatGoesOn_DrumSinkY;
extern f32 theBeatGoesOn_RaftDriftZ;
extern s8 theBeatGoesOn_PlayersLeft;
extern s8 theBeatGoesOn_DrumSwing;
extern s8 theBeatGoesOn_CameraStep;
extern s8 theBeatGoesOn_MovingF;
extern s8 theBeatGoesOn_KnockedF;
extern s8 theBeatGoesOn_AllCheerF;
extern s32 theBeatGoesOn_MoveTimer;
extern f32 theBeatGoesOn_KnockAngle;
extern u8 theBeatGoesOn_FlowResult[];
extern s16 D_800EB934_minigame;
omObjData *CharVoicePlay(u32);
#define BG_FABS(x) ((x) > 0.0f ? (x) : 0.0f - (x))
#define BG_ABS(x) ((x) < 0 ? -(x) : (x))
extern u16 D_800A1906_main;
void MgPlayerEffectPlay(omObjData *, s32, f32, f32, f32, f32, s32);
void MgFlowStateSet(s8);
s32 theBeatGoesOn_PlayerButtonGet(BeatGoesOnObjData *);
void theBeatGoesOn_NoteShow(u16 button);
void theBeatGoesOn_DrumHitUpdate(omObjData *, s8 *);
void theBeatGoesOn_CameraShowKnockout(s8 *state, f32 frames);
void theBeatGoesOn_HitFxUpdate(omObjData *obj);
void theBeatGoesOn_SlotPosGet(s16 *pos);

// A player's turn: copy the pattern and add a note, or miss and be knocked off.
void theBeatGoesOn_PlayerUpdate(omObjData *obj) {
    s16 pos[2];
    BeatGoesOnObjData *d;
    BeatGoesOnTimer *tm;
    BeatGoesOnWork *w;
    omObjData *o;
    s32 i;
    s32 chr;
    s32 btn;
    s32 mes;

    d = obj->data;
    tm = d->turn;
    if (theBeatGoesOn_DrummerObj->work[0] != DRUMMER_DONE) {
        return;
    }
    i = 0;
    if (D_800EC598_minigame[0]->work[0] != PLAYER_MOVE_ROUND && D_800EC598_minigame[1]->work[0] != PLAYER_MOVE_ROUND && D_800EC598_minigame[2]->work[0] != PLAYER_MOVE_ROUND && D_800EC598_minigame[3]->work[0] != PLAYER_MOVE_ROUND) {
        theBeatGoesOn_MovingF = 0;
    } else {
        for (i = 0; i < 4; i++) {
            if (D_800EC598_minigame[i]->work[0] == PLAYER_MOVE_ROUND) {
                theBeatGoesOn_MovingF = 1;
                break;
            }
        }
    }
    if (theBeatGoesOn_MovingF != 0) {
        if (theBeatGoesOn_MoveTimer > 120) {
            if (theBeatGoesOn_PlayersLeft < 5) {
                if (theBeatGoesOn_PlayersLeft >= 2) {
                    theBeatGoesOn_CameraShowKnockout(&theBeatGoesOn_CameraStep, 348.0f);
                }
            }
        } else {
            theBeatGoesOn_MoveTimer++;
        }
    } else {
        theBeatGoesOn_MoveTimer = 0;
    }
    if (!(obj->trans.z < 600.0f) || obj->work[0] == PLAYER_MOVE_ROUND || obj->work[0] == PLAYER_WINNER || obj->work[0] == PLAYER_ALL_PASSED) {
        w = theBeatGoesOn_BarObj->data;
        switch (obj->work[0]) {
            case PLAYER_STEP_UP:
                if (tm->timer >= 10) {
                    obj->work[0] = PLAYER_TURN_START;
                    tm->timer = 0;
                } else {
                    tm->timer++;
                }
                break;
            case PLAYER_TURN_START:
                if (tm->timer >= 20) {
                    obj->work[0] = PLAYER_TURN;
                    theBeatGoesOn_DancerPose = DANCER_READY;
                    tm->timer = 0;
                    w->cursorOnF = 1;
                } else {
                    if (tm->timer == 0) {
                        w->cursorX = 20;
                        w->cursorY = 30;
                        w->newNoteX = (s8)(theBeatGoesOn_SequenceLength % 8) * 30 + 55;
                        if (theBeatGoesOn_SequenceLength >= 8) {
                            w->newNoteY = 50;
                        } else {
                            w->newNoteY = 30;
                        }
                        w->newNoteShownF = 1;
                        w->cursorShownF = 1;
                        w->rowsShownF = 1;
                        for (i = 0; i < theBeatGoesOn_SequenceLength; i++) {
                            w->emptyShownF[i] = 1;
                        }
                    }
                    tm->timer++;
                }
                break;
            case PLAYER_TURN:
                theBeatGoesOn_DrumHitUpdate(obj, &theBeatGoesOn_DrumSwing);
                if (w->inTimeF == 1) {
                    btn = theBeatGoesOn_PlayerButtonGet(d);
                    if (obj->work[1] == 0 && (btn & 0xE000)) {
                        if ((u16)btn == 0x8000) {
                            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[5]].unk02, 0, 1, 2);
                            Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                            Hu3DMotionTimeSet(obj->model[0], 0.0f);
                            obj->work[1] = 5;
                            theBeatGoesOn_DrumSwing = 1;
                            if (theBeatGoesOn_SequenceStep == theBeatGoesOn_SequenceLength || (u16)theBeatGoesOn_Sequence[theBeatGoesOn_SequenceStep].id == (u16)btn) {
                                theBeatGoesOn_NoteShow(0x8000);
                                obj->work[0] = PLAYER_NOTE_DONE;
                                w->popF = 1;
                                w->popKind = 0x8000;
                            } else if ((u16)theBeatGoesOn_Sequence[theBeatGoesOn_SequenceStep].id != 0x8000) {
                                theBeatGoesOn_NoteShow(0x8000);
                                obj->work[0] = PLAYER_MISS;
                                w->missShownF = 1;
                                w->popF = 1;
                                w->popKind = 0x8000;
                            }
                        } else if ((u16)btn == 0x4000) {
                            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[3]].unk02, 0, 1, 2);
                            Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                            Hu3DMotionTimeSet(obj->model[0], 0.0f);
                            obj->work[1] = 3;
                            theBeatGoesOn_DrumSwing = 2;
                            if (theBeatGoesOn_SequenceStep == theBeatGoesOn_SequenceLength || (u16)theBeatGoesOn_Sequence[theBeatGoesOn_SequenceStep].id == (u16)btn) {
                                theBeatGoesOn_NoteShow(0x4000);
                                obj->work[0] = PLAYER_NOTE_DONE;
                                w->popF = 1;
                                w->popKind = 0x4000;
                            } else if ((u16)theBeatGoesOn_Sequence[theBeatGoesOn_SequenceStep].id != 0x4000) {
                                theBeatGoesOn_NoteShow(0x4000);
                                obj->work[0] = PLAYER_MISS;
                                w->missShownF = 1;
                                w->popF = 1;
                                w->popKind = 0x4000;
                            }
                        } else if ((u16)btn == 0x2000) {
                            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[4]].unk02, 0, 1, 2);
                            Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                            Hu3DMotionTimeSet(obj->model[0], 0.0f);
                            obj->work[1] = 4;
                            theBeatGoesOn_DrumSwing = 3;
                            if (theBeatGoesOn_SequenceStep == theBeatGoesOn_SequenceLength || (u16)theBeatGoesOn_Sequence[theBeatGoesOn_SequenceStep].id == (u16)btn) {
                                theBeatGoesOn_NoteShow(0x2000);
                                obj->work[0] = PLAYER_NOTE_DONE;
                                w->popF = 1;
                                w->popKind = 0x2000;
                            } else if ((u16)theBeatGoesOn_Sequence[theBeatGoesOn_SequenceStep].id != 0x2000) {
                                theBeatGoesOn_NoteShow(0x2000);
                                obj->work[0] = PLAYER_MISS;
                                w->missShownF = 1;
                                w->popF = 1;
                                w->popKind = 0x2000;
                            }
                        }
                    }
                }
                if (obj->work[1] == 5 || obj->work[1] == 3 || obj->work[1] == 4) {
                    if (D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2.0f <= HmfModelData[obj->model[0]].unk40) {
                        Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].unk02, 0, 1, 2);
                        Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                        obj->work[1] = 0;
                    }
                }
                theBeatGoesOn_DrumHitUpdate(obj, &theBeatGoesOn_DrumSwing);
                theBeatGoesOn_SlotPosGet(pos);
                if (pos[0] + 11 < w->cursorX && pos[1] == w->cursorY) {
                    obj->work[0] = PLAYER_MISS;
                    tm->timer = 0;
                    w->missShownF = 1;
                    w->popF = 1;
                    if (theBeatGoesOn_SequenceStep == theBeatGoesOn_SequenceLength) {
                        w->popKind = 0x400;
                    } else {
                        w->popKind = 0x800;
                    }
                }
                break;
            case PLAYER_NOTE_DONE:
                theBeatGoesOn_DrumHitUpdate(obj, &theBeatGoesOn_DrumSwing);
                if (D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2.0f <= HmfModelData[obj->model[0]].unk40) {
                    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].unk02, 0, 1, 2);
                    Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                    obj->work[1] = 0;
                }
                theBeatGoesOn_SlotPosGet(pos);
                if (pos[1] == w->cursorY && (pos[0] + 11 < w->cursorX || w->cursorX == 280)) {
                    if (theBeatGoesOn_SequenceLength == theBeatGoesOn_SequenceStep) {
                        if (theBeatGoesOn_SequenceLength + 1 == 16) {
                            for (i = 0; i < 4; i++) {
                                o = D_800EC598_minigame[i];
                                if (o->work[0] != PLAYER_OUT) {
                                    o->work[0] = PLAYER_ALL_PASSED;
                                    tm->timer = 0;
                                }
                            }
                        } else {
                            if (obj->work[1] == 0 || !(HmfModelData[obj->model[0]].unk40 < D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2.0f)) {
                                for (i = 0; i < 4; i++) {
                                    o = D_800EC598_minigame[i];
                                    if (o->work[0] != PLAYER_OUT) {
                                        o->work[0] = PLAYER_MOVE_ROUND;
                                        theBeatGoesOn_KnockedF = 0;
                                        theBeatGoesOn_CameraStep = 0;
                                        HuAudSeqStop();
                                    }
                                }
                                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[7]].unk02, 0, 1, 2);
                                Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                                tm->timer = 0;
                                theBeatGoesOn_SequenceStep = 0;
                                theBeatGoesOn_SequenceLength++;
                            }
                        }
                    } else {
                        theBeatGoesOn_SequenceStep++;
                        obj->work[0] = PLAYER_TURN;
                    }
                }
                break;
            case PLAYER_MISS:
                theBeatGoesOn_DrumHitUpdate(obj, &theBeatGoesOn_DrumSwing);
                MgPlayerEffectPlay(obj, 6, obj->trans.x, -50.0f, obj->trans.z + 50.0f, 90.0f, 0);
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[2]].unk02, 0, 1, 2);
                Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                obj->work[1] = 2;
                tm->timer = 0;
                theBeatGoesOn_SequenceStep = 0;
                theBeatGoesOn_PlayersLeft--;
                obj->work[0] = PLAYER_WAIT_TORCHES;
                break;
            case PLAYER_WAIT_TORCHES:
                if (D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2.0f <= HmfModelData[obj->model[0]].unk40) {
                    Hu3DMotionAttrChange(obj->model[0], 2, 1);
                } else if (HmfModelData[obj->model[0]].unk40 == 10.0f) {
                    Hu3DModelAttrChange(obj->model[3], 4, 4);
                    Hu3DModelAttrChange(obj->model[4], 4, 4);
                    Hu3DModelAttrChange(obj->model[5], 4, 4);
                    HuAudFXPlayPlayerChecked(0x40C, 0);
                } else if (HmfModelData[obj->model[0]].unk40 == 20.0f) {
                    w->cursorOnF = 0;
                    theBeatGoesOn_BarClear();
                } else if (HmfModelData[obj->model[0]].unk40 == 50.0f) {
                    theBeatGoesOn_DancerPose = DANCER_THROW;
                }
                theBeatGoesOn_DrumHitUpdate(obj, &theBeatGoesOn_DrumSwing);
                break;
            case PLAYER_KNOCKED:
                if (obj->trans.x < -450.0f) {
                    for (i = 0; i < 6; i++) {
                        Hu3DModelAttrChange(obj->model[i], 4, 4);
                    }
                    for (i = 0; i < 4; i++) {
                        Hu3DModelAttrChange(theBeatGoesOn_HitFxModels[i], 4, 4);
                    }
                    for (i = 0; i < 4; i++) {
                        if (obj == D_800EC598_minigame[i]) {
                            obj->work[0] = PLAYER_OUT;
                        } else {
                            o = D_800EC598_minigame[i];
                            if (o->work[0] != PLAYER_OUT) {
                                o->work[0] = PLAYER_MOVE_ROUND;
                                theBeatGoesOn_KnockedF = 1;
                                theBeatGoesOn_CameraStep = 0;
                                HuAudSeqStop();
                            }
                        }
                    }
                    theBeatGoesOn_DrumSinkY = -90.0f;
                    theBeatGoesOn_KnockAngle = 0.0f;
                    theBeatGoesOn_RaftDriftZ = 0.0f;
                    break;
                }
                theBeatGoesOn_HitFxUpdate(obj);
                if (obj->trans.x == 0.0f) {
                    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[6]].unk02, 0, 1, 2);
                    Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                    CharFXPlayPlayer(0x286, d->playerNo);
                    HuAudFXPlayPlayerChecked(0x409, 0);
                    omVibrate(d->playerNo, 2, 2, 20);
                } else if (obj->trans.x < -200.0f && theBeatGoesOn_PlayersLeft == 1) {
                    for (i = 0; i < 4; i++) {
                        if (D_800EC598_minigame[i]->work[0] == PLAYER_STEP_UP) {
                            theBeatGoesOn_FlowResult[0] = 0;
                            theBeatGoesOn_FlowResult[0x12] = i;
                            theBeatGoesOn_FlowResult[0x13] = 0xFF;
                            MgFlowStateSet(3);
                            break;
                        }
                    }
                }
                obj->trans.x -= 15.0f;
                obj->trans.y = sindf(theBeatGoesOn_KnockAngle) * 200.0f + -90.0f;
                theBeatGoesOn_KnockAngle += 5.0f;
                if (theBeatGoesOn_KnockAngle >= 180.0f) {
                    theBeatGoesOn_KnockAngle = 0.0f;
                }
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                theBeatGoesOn_DrumSinkY -= 2.0f;
                theBeatGoesOn_RaftDriftZ += 15.0f;
                Hu3DModelPosSet(obj->model[2], 0.0f, -90.0f, theBeatGoesOn_RaftDriftZ + 600.0f);
                for (i = 3; i < 6; i++) {
                    Hu3DModelPosSet(obj->model[i], 0.0f, theBeatGoesOn_DrumSinkY, 600.0f);
                }
                obj->rot.y -= 15.0f;
                if (obj->rot.y < -90.0f) {
                    obj->rot.y = -90.0f;
                }
                break;
            case PLAYER_MOVE_ROUND:
                theBeatGoesOn_DancerPose = DANCER_CALM;
                theBeatGoesOn_DrumHitUpdate(obj, &theBeatGoesOn_DrumSwing);
                if (tm->timer < 30) {
                    if (tm->timer == 20) {
                        w->cursorOnF = 0;
                        theBeatGoesOn_BarClear();
                    }
                    if (theBeatGoesOn_PlayersLeft == 1) {
                        tm->timer = 30;
                    } else {
                        tm->timer++;
                    }
                    break;
                }
                if (tm->timer == 30) {
                    if (theBeatGoesOn_PlayersLeft >= 2 && !(D_800A1906_main & 2)) {
                        HuAudSeqPlay(0x40);
                    }
                    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].unk02, 0, 1, 2);
                    Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                    obj->work[1] = 0;
                    tm->timer++;
                    break;
                }
                tm->timer++;
                switch (theBeatGoesOn_PlayersLeft) {
                    case 4:
                        tm->angle -= 0.92783505f;
                        if (tm->angle < 0.0f) {
                            tm->angle += 360.0f;
                        }
                        if (tm->timer > 20 && BG_ABS((s32)tm->angle % 90) < 2) {
                            obj->work[0] = PLAYER_STEP_UP;
                            tm->timer = 0;
                            if (obj->trans.z > 590.0f) {
                                tm->angle = 0.0f;
                            } else if (obj->trans.z < -590.0f) {
                                tm->angle = 180.0f;
                            } else if (obj->trans.x < 0.0f) {
                                tm->angle = 270.0f;
                            } else {
                                tm->angle = 90.0f;
                            }
                        }
                        break;
                    case 3:
                        if (theBeatGoesOn_KnockedF == 0) {
                            tm->angle -= 1.2371134f;
                        } else {
                            tm->angle -= 0.92783505f;
                        }
                        if (tm->angle < 0.0f) {
                            tm->angle += 360.0f;
                        }
                        if (tm->timer > 20 && BG_ABS((s32)tm->angle % 120) < 2) {
                            obj->work[0] = PLAYER_STEP_UP;
                            tm->timer = 0;
                            if (obj->trans.z > 590.0f) {
                                tm->angle = 0.0f;
                            } else if (obj->trans.x < 0.0f) {
                                tm->angle = 240.0f;
                            } else {
                                tm->angle = 120.0f;
                            }
                        }
                        break;
                    case 2:
                        if (theBeatGoesOn_KnockedF == 0) {
                            tm->angle -= 1.8556701f;
                        } else {
                            tm->angle -= 1.2371134f;
                        }
                        if (tm->angle < 0.0f) {
                            tm->angle += 360.0f;
                        }
                        if (tm->timer > 20 && BG_ABS((s32)tm->angle % 180) < 2) {
                            obj->work[0] = PLAYER_STEP_UP;
                            tm->timer = 0;
                            if (obj->trans.z > 590.0f) {
                                tm->angle = 0.0f;
                            } else {
                                tm->angle = 180.0f;
                            }
                        }
                        break;
                    default:
                        tm->angle -= 2.5f;
                        if (tm->angle < 0.0f) {
                            tm->angle = 0.0f;
                        }
                        if (BG_FABS(obj->trans.x) < 5.0f && BG_FABS(obj->trans.z - 600.0f) < 5.0f) {
                            obj->trans.x = 0.0f;
                            obj->trans.z = 600.0f;
                            obj->work[0] = PLAYER_WINNER;
                            tm->timer = 0;
                            theBeatGoesOn_CameraStep = 0;
                        }
                        break;
                }
                obj->trans.x = sindf(tm->angle) * 600.0f;
                obj->trans.z = cosdf(tm->angle) * 600.0f;
                for (i = 1; i < 6; i++) {
                    Hu3DModelPosSet(obj->model[i], obj->trans.x, obj->trans.y, obj->trans.z);
                }
                break;
            case PLAYER_WINNER:
                MgFlowStateSet(4);
                if (D_800EB934_minigame != 0) {
                    HuCharTexAnimLoad(obj->model[0], 1, GwPlayer[d->playerNo].chr, HuCharDataIdGet(GwPlayer[d->playerNo].chr, 0xA5));
                    switch (GwPlayer[d->playerNo].chr) {
                        case 0:
                        default:
                            chr = 2;
                            break;
                        case 1:
                            chr = 3;
                            break;
                        case 2:
                            chr = 7;
                            break;
                        case 3:
                            chr = 4;
                            break;
                        case 4:
                            chr = 5;
                            break;
                        case 5:
                            chr = 6;
                            break;
                        case 6:
                            chr = 8;
                            break;
                        case 7:
                            chr = 9;
                            break;
                    }
                    CharVoicePlay((chr << 16) | 0x2F);
                    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[1]].unk02, 0, 1, 2);
                    Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                    obj->work[1] = 1;
                    GwPlayer[d->playerNo].bonusCoin += 10;
                    tm->timer = 0;
                    obj->work[0] = PLAYER_CHEER;
                }
                break;
            case PLAYER_ALL_PASSED:
                theBeatGoesOn_DrumHitUpdate(obj, &theBeatGoesOn_DrumSwing);
                if (obj->work[1] == 3 || obj->work[1] == 4 || obj->work[1] == 5) {
                    if (D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2.0f <= HmfModelData[obj->model[0]].unk40) {
                        Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].unk02, 0, 1, 2);
                        Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                        Hu3DMotionTimeSet(obj->model[0], 0.0f);
                        obj->work[1] = 0;
                    }
                }
                if (obj->work[1] == 0) {
                    theBeatGoesOn_AllCheerF = 1;
                }
                if (theBeatGoesOn_AllCheerF != 0 && tm->timer == 60) {
                    for (i = 0; i < 4; i++) {
                        if (D_800EC598_minigame[i]->work[1] == 0) {
                            Hu3DMotionShiftSet(D_800EC598_minigame[i]->model[0], HmfModelData[D_800EC598_minigame[i]->motion[9]].unk02, 0, 1, 2);
                            Hu3DMotionSpeedSet(D_800EC598_minigame[i]->model[0], 1.0f);
                            D_800EC598_minigame[i]->work[1] = 2;
                        }
                    }
                    theBeatGoesOn_AllCheerF = 0;
                }
                if (tm->timer == 0) {
                    theBeatGoesOn_BarClear();
                    theBeatGoesOn_FlowResult[0] = 4;
                    MgFlowStateSet(3);
                } else {
                    if (tm->timer > 60) {
                        if (D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2.0f <= HmfModelData[obj->model[0]].unk40) {
                            Hu3DMotionAttrChange(obj->model[0], 2, 1);
                        }
                    }
                    if (tm->timer > 90 && (GMesStatGet() == 0 || (GMesStatGet() & 2))) {
                        MgFlowStateSet(4);
                    }
                }
                tm->timer++;
                tm->angle -= 1.0f;
                if (tm->angle < 0.0f) {
                    tm->angle += 360.0f;
                }
                obj->trans.x = sindf(tm->angle) * 600.0f;
                obj->trans.z = cosdf(tm->angle) * 600.0f;
                for (i = 1; i < 6; i++) {
                    Hu3DModelPosSet(obj->model[i], obj->trans.x, obj->trans.y, obj->trans.z);
                }
                theBeatGoesOn_CameraPullBack(240.0f);
                break;
            case PLAYER_CHEER:
                if (D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2.0f <= HmfModelData[obj->model[0]].unk40) {
                    Hu3DMotionAttrChange(obj->model[0], 2, 1);
                }
                break;
        }
    }
}

// The buttons pressed, or the CPU's choice, right more often at higher difficulty.
s32 theBeatGoesOn_PlayerButtonGet(BeatGoesOnObjData *data) {
    u16 button = 0;
    s32 chance;
    u8 roll;

    if (!(GwPlayer[data->playerNo].stat & 1)) {
        return D_800D5558_main[data->pad];
    }
    if (theBeatGoesOn_SequenceStep == theBeatGoesOn_SequenceLength && (u16)theBeatGoesOn_Sequence[theBeatGoesOn_SequenceStep].id == 0) {
        button = theBeatGoesOn_NoteRandom(theBeatGoesOn_SequenceStep);
    } else {
        roll = (rand8() & 0xFF) * 25U >> 6;
        switch (GwPlayer[data->playerNo].cpu_difficulty) {
            case 3:
                chance = 95;
                break;
            case 2:
                chance = 85;
                break;
            case 1:
            default:
                chance = 65;
                break;
            case 0:
                chance = 50;
                break;
        }
        if (theBeatGoesOn_SequenceStep < 5) {
            chance = 99;
        } else if (theBeatGoesOn_SequenceStep >= 13) {
            if (GwPlayer[data->playerNo].cpu_difficulty == 0) {
                chance = 45;
            } else {
                chance = 50;
            }
        } else if (theBeatGoesOn_SequenceStep >= 9) {
            chance -= 5;
        }
        if (roll < chance) {
            button = theBeatGoesOn_Sequence[theBeatGoesOn_SequenceStep].id;
        } else if ((u16)theBeatGoesOn_Sequence[theBeatGoesOn_SequenceStep].id == 0x8000) {
            button = 0x2000;
            if ((rand8() & 0xFF) >> 7) {
                button = 0x4000;
            }
        } else if ((u16)theBeatGoesOn_Sequence[theBeatGoesOn_SequenceStep].id == 0x4000) {
            button = 0x8000;
            if ((rand8() & 0xFF) >> 7) {
                button = 0x2000;
            }
        } else if ((u16)theBeatGoesOn_Sequence[theBeatGoesOn_SequenceStep].id == 0x2000) {
            button = 0x4000;
            if ((rand8() & 0xFF) >> 7) {
                button = 0x8000;
            }
        }
    }
    return button;
}

// Show a played note in the bar, and record it if it is the new one.
void theBeatGoesOn_NoteShow(u16 button) {
    BeatInputWork *work = theBeatGoesOn_BarObj->data;

    if ((u16)button == 0x8000) {
        work->aShownF[theBeatGoesOn_SequenceStep] = 1;
    } else if ((u16)button == 0x4000) {
        work->bShownF[theBeatGoesOn_SequenceStep] = 1;
    } else if ((u16)button == 0x2000) {
        work->zShownF[theBeatGoesOn_SequenceStep] = 1;
    }
    if (theBeatGoesOn_SequenceStep == theBeatGoesOn_SequenceLength) {
        work->newNoteShownF = 0;
        theBeatGoesOn_Sequence[theBeatGoesOn_SequenceStep].id = button;
        return;
    }
    work->emptyShownF[theBeatGoesOn_SequenceStep] = 0;
}

// Animate and sound the drum when the player's swing reaches it.
void theBeatGoesOn_DrumHitUpdate(omObjData *obj, s8 *button) {
    BeatGoesOnObjData *data = obj->data;

    if (HmfModelData[obj->model[0]].unk40 >= D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 / 2.0f && obj->work[2] == 0) {
        if (obj->work[0] == PLAYER_NOTE_DONE) {
            omVibrate(data->playerNo, 5, 0, 5);
        } else if (obj->work[0] == PLAYER_MISS) {
            omVibrate(data->playerNo, 10, 0, 10);
        }
        switch (*button) {
            case 1:
                if (obj->work[1] == 5) {
                    Hu3DMotionShiftSet(obj->model[3], HmfModelData[obj->motion[8]].unk02, 0, 1, 2);
                    Hu3DMotionSpeedSet(obj->model[3], 1.0f);
                    obj->work[2] = 1;
                    HuAudFXPlay(0x405);
                }
                break;
            case 2:
                if (obj->work[1] == 3) {
                    Hu3DMotionShiftSet(obj->model[4], HmfModelData[obj->motion[8]].unk02, 0, 1, 2);
                    Hu3DMotionSpeedSet(obj->model[4], 1.0f);
                    obj->work[2] = 1;
                    HuAudFXPlay(0x406);
                }
                break;
            case 3:
                if (obj->work[1] == 4) {
                    Hu3DMotionShiftSet(obj->model[5], HmfModelData[obj->motion[8]].unk02, 0, 1, 2);
                    Hu3DMotionSpeedSet(obj->model[5], 1.0f);
                    obj->work[2] = 1;
                    HuAudFXPlay(0x407);
                }
                break;
        }
    }
    if (BG_ANIM_DONE(obj->model[3])) {
        Hu3DMotionAttrChange(obj->model[3], 2, 1);
        Hu3DMotionTimeSet(obj->model[3], 0.0f);
        *button = 0;
        obj->work[2] = 0;
    } else if (BG_ANIM_DONE(obj->model[4])) {
        Hu3DMotionAttrChange(obj->model[4], 2, 1);
        Hu3DMotionTimeSet(obj->model[4], 0.0f);
        *button = 0;
        obj->work[2] = 0;
    } else if (BG_ANIM_DONE(obj->model[5])) {
        Hu3DMotionAttrChange(obj->model[5], 2, 1);
        Hu3DMotionTimeSet(obj->model[5], 0.0f);
        *button = 0;
        obj->work[2] = 0;
    }
}

extern s8 theBeatGoesOn_CameraHoldTimer;

// Pull back, wait, then close in on the next player.
void theBeatGoesOn_CameraShowKnockout(s8 *state, f32 frames) {
    switch (*state) {
        case 0:
            theBeatGoesOn_CameraPullBack(frames / 2.0f);
            if (CZoom == 2200.0f && Center.z == 380.0f && CRot.x == -30.0f) {
                *state = 1;
            }
            break;
        case 1:
            if (theBeatGoesOn_CameraHoldTimer > 40) {
                theBeatGoesOn_CameraHoldTimer = 0;
                *state = 2;
            } else {
                theBeatGoesOn_CameraHoldTimer++;
            }
            break;
        case 2:
            theBeatGoesOn_CameraToPlayer(frames / 2.0f);
            if (CZoom == 700.0f && Center.z == 880.0f && CRot.x == -10.0f) {
                *state = 3;
            }
            break;
    }
}

extern s32 theBeatGoesOn_HitFxTimer[][4];
extern f32 theBeatGoesOn_HitFxScales[];

// Show the burst at a player hit by the torches.
void theBeatGoesOn_HitFxUpdate(omObjData *obj) {
    s32 k;
    s16 *m;
    s32 i;
    f32 sc;

    k = ((BeatGoesOnObjData *)obj->data)->playerNo;
    for (i = 0; i < 4; i++) {
        if (theBeatGoesOn_HitFxTimer[k][i] >= 0) {
            if (theBeatGoesOn_HitFxTimer[k][i] == 0) {
                m = &theBeatGoesOn_HitFxModels[i];
                Hu3DModelPosSet(*m, obj->trans.x, obj->trans.y, obj->trans.z);
                Hu3DModelAttrChange(*m, 4, 0);
            }
            if (theBeatGoesOn_HitFxTimer[k][i] < 8) {
                sc = theBeatGoesOn_HitFxScales[theBeatGoesOn_HitFxTimer[k][i] / 2];
                Hu3DModelScaleSet(theBeatGoesOn_HitFxModels[i], sc, sc, 1.0f);
            }
            if (theBeatGoesOn_HitFxTimer[k][i] >= 8) {
                theBeatGoesOn_HitFxTimer[k][i] = -1;
            }
        }
        theBeatGoesOn_HitFxTimer[k][i]++;
    }
}

// Create the water.
void theBeatGoesOn_WaterInit(omObjData *obj) {
    obj->func = theBeatGoesOn_WaterUpdate;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->model[0] = ModelRead3(0x410005, 0x699);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    HuTexSizeGet("mizu_DEF", &theBeatGoesOn_WaterTexSize);
    theBeatGoesOn_WaterScroll = 0.0f;
}

void Hu3DModelObjTexScrollSet(s16, f32, f32, s32, s32, char *, s32);
extern u8 D_800D6A90_main;

// Scroll the water.
void theBeatGoesOn_WaterUpdate(omObjData *obj) {
    if ((u16)omPauseChk() + D_800D6A90_main == 0) {
        theBeatGoesOn_WaterScroll += 0.2f;
    }
    Hu3DModelObjTexScrollSet(obj->model[0], 0.0f, theBeatGoesOn_WaterScroll, theBeatGoesOn_WaterTexSize.w, theBeatGoesOn_WaterTexSize.h, "m232_001c-cube7", 0);
}

// Create the note bar: rows, cursor, note icons and marks.
void theBeatGoesOn_BarCreate(omObjData *obj) {
    BeatGoesOnWork *work;
    s16 anim;
    s16 spr;
    s16 spr1;
    s16 spr2;
    s16 spr3;
    s32 i;
    s32 j;

    anim = espFileLoad(0x41000C);
    theBeatGoesOn_BackGrp = HuSprGrpCreate(1, 0);
    HuSprResSet(theBeatGoesOn_BackGrp, 0, anim, 0);
    HuSprAttrReset(theBeatGoesOn_BackGrp, 0, 0xFFFF);
    HuSprAttrSet(theBeatGoesOn_BackGrp, 0, 0x5000);
    theBeatGoesOn_BackY = 120;
    HuSprPosSet(theBeatGoesOn_BackGrp, 0, 160, theBeatGoesOn_BackY);
    obj->data = HuMemAllocTag(sizeof(BeatGoesOnWork), 0x7918);
    memset(obj->data, 0, sizeof(BeatGoesOnWork));
    work = obj->data;
    work->cursorSpeed = 1.33333f;
    work->cursorX = 20;
    work->cursorY = 30;
    work->newNoteX = 265;
    work->newNoteY = 50;
    spr = espFileLoad(0x410011);
    for (i = 0; i < 2; i++) {
        theBeatGoesOn_RowSprites[i] = InitEspriteSlot(spr, 0, 1);
        espPriSet(theBeatGoesOn_RowSprites[i], 0x30);
        espPosSet(theBeatGoesOn_RowSprites[i], 160, i * 20 + 30);
        espTPLvlSet(theBeatGoesOn_RowSprites[i], 0x40);
        espDispOff(theBeatGoesOn_RowSprites[i]);
        work->rowsShownF = 0;
    }
    spr = espFileLoad(0x410015);
    theBeatGoesOn_MissSprite = InitEspriteSlot(spr, 0, 1);
    espPriSet(theBeatGoesOn_CursorSprite, 0x10);
    espPosSet(theBeatGoesOn_MissSprite, work->missX, work->missY);
    espDispOff(theBeatGoesOn_MissSprite);
    work->missShownF = 0;
    spr = espFileLoad(0x410014);
    theBeatGoesOn_CursorSprite = InitEspriteSlot(spr, 0, 1);
    espPriSet(theBeatGoesOn_CursorSprite, 0x10);
    espPosSet(theBeatGoesOn_CursorSprite, work->cursorX, work->cursorY);
    espDispOff(theBeatGoesOn_CursorSprite);
    work->cursorShownF = 0;
    work->cursorOnF = 0;
    work->inTimeF = 0;
    work->popF = 0;
    work->popKind = 0;
    spr = espFileLoad(0x410012);
    theBeatGoesOn_NewNoteSprite = InitEspriteSlot(spr, 0, 1);
    espPriSet(theBeatGoesOn_NewNoteSprite, 0x20);
    espPosSet(theBeatGoesOn_NewNoteSprite, work->newNoteX, work->newNoteY);
    espDispOff(theBeatGoesOn_NewNoteSprite);
    work->newNoteShownF = 0;
    spr = espFileLoad(0x410013);
    for (i = 0; i < 15; i++) {
        theBeatGoesOn_EmptySprites[i] = InitEspriteSlot(spr, 0, 1);
        espPriSet(theBeatGoesOn_EmptySprites[i], 0x20);
        if (i < 8) {
            espPosSet(theBeatGoesOn_EmptySprites[i], i * 30 + 55, 30);
        } else {
            espPosSet(theBeatGoesOn_EmptySprites[i], (i - 8) * 30 + 55, 50);
        }
        espDispOff(theBeatGoesOn_EmptySprites[i]);
        work->emptyShownF[i] = 0;
    }
    spr1 = espFileLoad(0x41000E);
    spr2 = espFileLoad(0x41000F);
    spr3 = espFileLoad(0x410010);
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 8; i++) {
            theBeatGoesOn_ASprites[j * 8 + i] = InitEspriteSlot(spr1, 0, 1);
            espPriSet(theBeatGoesOn_ASprites[j * 8 + i], 0x20);
            espPosSet(theBeatGoesOn_ASprites[j * 8 + i], i * 30 + 55, j * 20 + 30);
            espDispOff(theBeatGoesOn_ASprites[j * 8 + i]);
            work->aShownF[j * 8 + i] = 0;
            theBeatGoesOn_BSprites[j * 8 + i] = InitEspriteSlot(spr2, 0, 1);
            espPriSet(theBeatGoesOn_BSprites[j * 8 + i], 0x20);
            espPosSet(theBeatGoesOn_BSprites[j * 8 + i], i * 30 + 55, j * 20 + 30);
            espDispOff(theBeatGoesOn_BSprites[j * 8 + i]);
            work->bShownF[j * 8 + i] = 0;
            theBeatGoesOn_ZSprites[j * 8 + i] = InitEspriteSlot(spr3, 0, 1);
            espPriSet(theBeatGoesOn_ZSprites[j * 8 + i], 0x20);
            espPosSet(theBeatGoesOn_ZSprites[j * 8 + i], i * 30 + 55, j * 20 + 30);
            espDispOff(theBeatGoesOn_ZSprites[j * 8 + i]);
            work->zShownF[j * 8 + i] = 0;
        }
    }
    obj->func = theBeatGoesOn_BarUpdate;
}

void espScaleSet(u16, f32, f32);
extern u16 theBeatGoesOn_RowSprites[2];
extern u16 theBeatGoesOn_CursorSprite;
extern u16 theBeatGoesOn_NewNoteSprite;
extern u16 theBeatGoesOn_MissSprite;
extern u16 theBeatGoesOn_EmptySprites[16];
extern u16 theBeatGoesOn_ASprites[16];
extern u16 theBeatGoesOn_BSprites[16];
extern u16 theBeatGoesOn_ZSprites[16];
extern f32 theBeatGoesOn_CursorPosX;
extern f32 theBeatGoesOn_PopAngle;
extern f32 theBeatGoesOn_NewNotePulse;
extern s8 theBeatGoesOn_NewNoteFrames;
extern s8 theBeatGoesOn_PopStep;
void theBeatGoesOn_SlotPosGet(s16 *pos);

// Move the cursor, pop the icons and tell whether a press is in time.
void theBeatGoesOn_BarUpdate(omObjData *obj) {
    BeatGoesOnWork *work;
    s16 pos[2];
    s32 i;
    s32 j;
    f32 scale;
    f32 scale2;

    if (omPauseChk() + D_800D6A90_main != 0) {
        espDispOff(theBeatGoesOn_CursorSprite);
        espDispOff(theBeatGoesOn_NewNoteSprite);
        espDispOff(theBeatGoesOn_MissSprite);
        for (i = 0; i < 2; i++) {
            espDispOff(theBeatGoesOn_RowSprites[i]);
        }
        for (i = 0; i < 15; i++) {
            espDispOff(theBeatGoesOn_EmptySprites[i]);
        }
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 8; i++) {
                espDispOff(theBeatGoesOn_ASprites[j * 8 + i]);
                espDispOff(theBeatGoesOn_BSprites[j * 8 + i]);
                espDispOff(theBeatGoesOn_ZSprites[j * 8 + i]);
            }
        }
        return;
    }
    work = obj->data;
    espPosSet(theBeatGoesOn_NewNoteSprite, work->newNoteX, work->newNoteY);
    for (i = 0; i < 2; i++) {
        if (work->rowsShownF == 1) {
            espPriSet(theBeatGoesOn_RowSprites[i], 0x30);
            espDispOn(theBeatGoesOn_RowSprites[i]);
        } else {
            espDispOff(theBeatGoesOn_RowSprites[i]);
        }
    }
    if (work->cursorShownF == 1) {
        espDispOn(theBeatGoesOn_CursorSprite);
    } else {
        espDispOff(theBeatGoesOn_CursorSprite);
        theBeatGoesOn_CursorPosX = 20.0f;
    }
    if (work->newNoteShownF == 1) {
        espDispOn(theBeatGoesOn_NewNoteSprite);
    } else {
        espDispOff(theBeatGoesOn_NewNoteSprite);
    }
    if (work->missShownF == 1) {
        espDispOn(theBeatGoesOn_MissSprite);
    } else {
        espDispOff(theBeatGoesOn_MissSprite);
    }
    for (i = 0; i < 15; i++) {
        if (work->emptyShownF[i] == 1) {
            espDispOn(theBeatGoesOn_EmptySprites[i]);
        } else {
            espDispOff(theBeatGoesOn_EmptySprites[i]);
        }
    }
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 8; i++) {
            if (work->aShownF[j * 8 + i] == 1) {
                espDispOn(theBeatGoesOn_ASprites[j * 8 + i]);
            } else {
                espDispOff(theBeatGoesOn_ASprites[j * 8 + i]);
            }
            if (work->bShownF[j * 8 + i] == 1) {
                espDispOn(theBeatGoesOn_BSprites[j * 8 + i]);
            } else {
                espDispOff(theBeatGoesOn_BSprites[j * 8 + i]);
            }
            if (work->zShownF[j * 8 + i] == 1) {
                espDispOn(theBeatGoesOn_ZSprites[j * 8 + i]);
            } else {
                espDispOff(theBeatGoesOn_ZSprites[j * 8 + i]);
            }
        }
    }
    if (work->cursorOnF == 0) {
        theBeatGoesOn_NewNoteFrames = 90;
        espPosSet(theBeatGoesOn_CursorSprite, work->cursorX, work->cursorY);
        theBeatGoesOn_NewNotePulse = 0.0f;
        espScaleSet(theBeatGoesOn_NewNoteSprite, 1.0f, 1.0f);
        theBeatGoesOn_PopAngle = 0.0f;
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 8; i++) {
                espScaleSet(theBeatGoesOn_ASprites[j * 8 + i], 1.0f, 1.0f);
                espScaleSet(theBeatGoesOn_BSprites[j * 8 + i], 1.0f, 1.0f);
                espScaleSet(theBeatGoesOn_ZSprites[j * 8 + i], 1.0f, 1.0f);
            }
        }
        for (i = 0; i < 15; i++) {
            espScaleSet(theBeatGoesOn_EmptySprites[i], 1.0f, 1.0f);
        }
        return;
    }
    if (theBeatGoesOn_SequenceStep == theBeatGoesOn_SequenceLength) {
        theBeatGoesOn_SlotPosGet(pos);
        if (work->newNoteShownF == 1 && (work->cursorX - pos[0] < 0 ? pos[0] - work->cursorX : work->cursorX - pos[0]) <= 0 && pos[1] == work->cursorY && theBeatGoesOn_NewNoteFrames != 0) {
            theBeatGoesOn_NewNoteFrames--;
            theBeatGoesOn_NewNotePulse += 30.0f;
            if (theBeatGoesOn_NewNotePulse >= 180.0f) {
                theBeatGoesOn_NewNotePulse = 0.0f;
            }
            scale2 = sindf(theBeatGoesOn_NewNotePulse) * 0.5f + 1.0f;
            espScaleSet(theBeatGoesOn_NewNoteSprite, scale2, scale2);
            goto moved;
        }
    }
    theBeatGoesOn_CursorPosX += 1.33333f;
moved:
    work->cursorX = theBeatGoesOn_CursorPosX;
    if (work->cursorX >= 280) {
        if (work->cursorY == 30) {
            if (theBeatGoesOn_SequenceLength + 1 == 8) {
                work->cursorX = 280;
                theBeatGoesOn_CursorPosX = 280.0f;
            } else {
                work->cursorX = 40;
                theBeatGoesOn_CursorPosX = 40.0f;
                if (theBeatGoesOn_SequenceLength + 1 >= 9) {
                    work->cursorY += 20;
                }
            }
        } else {
            work->cursorX = 280;
        }
    }
    espPosSet(theBeatGoesOn_CursorSprite, work->cursorX, work->cursorY);
    if (work->popF != 0) {
        if (theBeatGoesOn_PopAngle == 0.0f) {
            theBeatGoesOn_PopStep = theBeatGoesOn_SequenceStep;
        }
        if (work->missShownF != 0) {
            theBeatGoesOn_PopAngle += 36.0f;
            if (theBeatGoesOn_PopAngle >= 36.0f) {
                theBeatGoesOn_PopAngle = 36.0f;
                work->popF = 0;
            }
        } else {
            theBeatGoesOn_PopAngle += 36.0f;
            if (theBeatGoesOn_PopAngle >= 180.0f) {
                theBeatGoesOn_PopAngle = 0.0f;
                work->popF = 0;
            }
        }
        scale = sindf(theBeatGoesOn_PopAngle) + 1.0f;
        switch (work->popKind) {
            case 0x8000:
                if (theBeatGoesOn_DrummerObj->work[0] != DRUMMER_DONE) {
                    espScaleSet(theBeatGoesOn_ASprites[theBeatGoesOn_PopStep - 1], scale, scale);
                } else {
                    espScaleSet(theBeatGoesOn_ASprites[theBeatGoesOn_PopStep], scale, scale);
                }
                break;
            case 0x4000:
                if (theBeatGoesOn_DrummerObj->work[0] != DRUMMER_DONE) {
                    espScaleSet(theBeatGoesOn_BSprites[theBeatGoesOn_PopStep - 1], scale, scale);
                } else {
                    espScaleSet(theBeatGoesOn_BSprites[theBeatGoesOn_PopStep], scale, scale);
                }
                break;
            case 0x2000:
                if (theBeatGoesOn_DrummerObj->work[0] != DRUMMER_DONE) {
                    espScaleSet(theBeatGoesOn_ZSprites[theBeatGoesOn_PopStep - 1], scale, scale);
                } else {
                    espScaleSet(theBeatGoesOn_ZSprites[theBeatGoesOn_PopStep], scale, scale);
                }
                break;
            case 0x800:
                espScaleSet(theBeatGoesOn_EmptySprites[theBeatGoesOn_PopStep], scale, scale);
                break;
            case 0x400:
                espScaleSet(theBeatGoesOn_NewNoteSprite, scale, scale);
                break;
        }
    }
    if (theBeatGoesOn_DrummerObj->work[0] == DRUMMER_DONE) {
        theBeatGoesOn_SlotPosGet(pos);
        if ((work->cursorX - pos[0] < 0 ? pos[0] - work->cursorX : work->cursorX - pos[0]) <= 10 && pos[1] == work->cursorY) {
            work->inTimeF = 1;
        } else {
            work->inTimeF = 0;
        }
        if (work->inTimeF == 1 && work->missShownF == 0) {
            work->missX = pos[0];
            work->missY = pos[1];
            espPosSet(theBeatGoesOn_MissSprite, work->missX, work->missY);
        }
    }
}

// Screen position of the current note's slot.
void theBeatGoesOn_SlotPosGet(s16 *pos) {
    if (theBeatGoesOn_SequenceStep < 8) {
        pos[0] = theBeatGoesOn_SequenceStep * 30 + 55;
        pos[1] = 30;
    } else {
        pos[0] = (theBeatGoesOn_SequenceStep - 8) * 30 + 55;
        pos[1] = 50;
    }
}

// Hide the cursor and all note icons.
void theBeatGoesOn_BarClear(void) {
    BeatGoesOnWork *work = theBeatGoesOn_BarObj->data;
    s32 i;

    work->rowsShownF = work->cursorShownF = work->newNoteShownF = work->missShownF = 0;
    for (i = 0; i < 16; i++) {
        if (i < 15) {
            work->emptyShownF[i] = 0;
        }
        work->aShownF[i] = 0;
        work->bShownF[i] = 0;
        work->zShownF[i] = 0;
    }
}

// Unit direction from one point to another.
Vec *theBeatGoesOn_DirGet(Vec *out, Vec *a, Vec *b) {
    Vec d;
    f32 len;

    d.x = b->x - a->x;
    d.y = b->y - a->y;
    d.z = b->z - a->z;
    len = HuSqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    if (len == 0.0f) {
        d.x = d.y = d.z = 0.0f;
    } else {
        d.x /= len;
        d.y /= len;
        d.z /= len;
    }
    *out = d;
    return out;
}
