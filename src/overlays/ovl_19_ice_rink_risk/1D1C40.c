#include "common.h"
#include "iceRinkRisk.h"

extern s32 iceRinkRisk_HazardActive[];
extern s32 iceRinkRisk_HazardCount;

extern s32 D_800A178C_main[][6];
void iceRinkRisk_PlayerCreate(omObjData *, s32, s32, s32);
extern Vec iceRinkRisk_Player0Pos;

extern s32 D_800A178C_main[][6];
void iceRinkRisk_PlayerCreate(omObjData *, s32, s32, s32);
extern Vec iceRinkRisk_Player1Pos;

extern s32 D_800A178C_main[][6];
void iceRinkRisk_PlayerCreate(omObjData *, s32, s32, s32);
extern Vec iceRinkRisk_Player2Pos;

extern s32 D_800A178C_main[][6];
void iceRinkRisk_PlayerCreate(omObjData *, s32, s32, s32);
extern Vec iceRinkRisk_Player3Pos;

extern omObjData *D_800EC1C0_minigame[];

void MgShadowConform(s16, s32);

extern omObjData *D_800EBE70_minigame[];
extern s32 iceRinkRisk_FinishAnimF;

extern s16 D_800EB736_minigame;
extern Vec D_800EC298_minigame[];
f32 HuVecDot3F(Vec *, Vec *);

s32 omCameraViewAdd(void);
void Hu3DGridHitListInit(void *, s32);
void MgStageObjSet(s32);
void func_800E1804_minigame(void);
void MgPhysicsInit(void);
void MgShadowTypeSet(s32);
void MgFlowInit(void *);
void espDispOn(u16);
void espPosSet(u16, s16, s16);
void espAttrSet(u16, s32);
void HuScrollBgCreate(s16, s16, void *, f32, Vec *, Vec *);
void iceRinkRisk_StageCreate(omObjData *obj);
void iceRinkRisk_Player0Init(omObjData *obj);
void iceRinkRisk_Player1Init(omObjData *obj);
void iceRinkRisk_Player2Init(omObjData *obj);
void iceRinkRisk_Player3Init(omObjData *obj);
void iceRinkRisk_HazardCreate(omObjData *obj);
extern s32 D_800EB77C_minigame;
extern s16 D_800EB930_minigame;
extern s16 D_800EB932_minigame;
extern u16 D_800EBE28_minigame;
extern u8 D_800EBEB0_minigame[];
extern u16 D_800EC1B8_minigame;
extern u16 D_800EC280_minigame;
extern omObjData *D_800EC598_minigame[];
extern u8 iceRinkRisk_FlowData[];
extern Vec iceRinkRisk_CameraCenter;
extern Vec iceRinkRisk_CameraRot;

extern f32 D_800EBE2C_minigame;
extern f32 D_800EC5D8_minigame;
void MgPlayerPushAdd(f32, f32, f32);
void iceRinkRisk_HazardBounce(omObjData *, f32, f32);

f32 HuAngleWrap(f32);
void HuMtxRotXYZF(f32 *, f32, f32, f32);
void MgObjTransSet(omObjData *, f32, f32, f32);
f32 iceRinkRisk_HazardMove(omObjData *, f32, f32, f32);
extern f32 D_800EB720_minigame;
extern f32 D_800EB72C_minigame;
extern f32 D_800EBE2C_minigame;
extern f32 D_800EC5D8_minigame;
extern f32 iceRinkRisk_HazardRoll[];

// Set up the screen, lights, objects and the minigame intro.
void iceRinkRisk_Init(void) {
    u8 cam;
    s16 sprite;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 64);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
    func_800E1804_minigame();
    omCameraInit(1);
    cam = omCameraViewAdd();
    ScissorSet(cam, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cam, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 41.539f, 80.0f, 13000.0f);
    HmfLightDirSet(1, -79.0f, -10.0f, 89.0f);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    MgPhysicsInit();
    MgShadowTypeSet(1);
    D_800EB77C_minigame = 0;
    MgStageObjSet(D_800EBE28_minigame);
    D_800EC1C0_minigame[D_800EBE28_minigame++] = omAddObj(1, 10, 0, -1, iceRinkRisk_StageCreate);
    D_800EC598_minigame[D_800EC280_minigame++] = omAddObj(3, 10, 60, -1, iceRinkRisk_Player0Init);
    D_800EC598_minigame[D_800EC280_minigame++] = omAddObj(3, 10, 60, -1, iceRinkRisk_Player1Init);
    D_800EC598_minigame[D_800EC280_minigame++] = omAddObj(3, 10, 60, -1, iceRinkRisk_Player2Init);
    D_800EC598_minigame[D_800EC280_minigame++] = omAddObj(3, 10, 60, -1, iceRinkRisk_Player3Init);
    D_800EBE70_minigame[D_800EC1B8_minigame++] = omAddObj(2, 4, 0, -1, iceRinkRisk_HazardCreate);
    D_800EBE70_minigame[D_800EC1B8_minigame++] = omAddObj(2, 4, 0, -1, iceRinkRisk_HazardCreate);
    D_800EBE70_minigame[D_800EC1B8_minigame++] = omAddObj(2, 4, 0, -1, iceRinkRisk_HazardCreate);
    iceRinkRisk_CameraRot.x = 0.0f;
    iceRinkRisk_CameraRot.y = 18.995f;
    iceRinkRisk_CameraRot.z = -31.245f;
    iceRinkRisk_CameraCenter.x = 0.0f;
    iceRinkRisk_CameraCenter.y = 1100.0f;
    iceRinkRisk_CameraCenter.z = 710.785f;
    sprite = InitEspriteSlot(espFileLoad(0x3A0003), 0, 1);
    espDispOn(sprite);
    espPosSet(sprite, 160, 120);
    espAttrSet(sprite, 0x4000);
    HuScrollBgCreate(100, sprite, NULL, 41.539f, &iceRinkRisk_CameraCenter, &iceRinkRisk_CameraRot);
    CZoom *= 1.25f;
    WipeCreateIn(0xFF, 16);
    MgFlowInit(iceRinkRisk_FlowData);
    D_800EB930_minigame = 53;
    D_800EB932_minigame = 20;
}

// Leave the minigame once the screen has faded out.
void iceRinkRisk_ExitMain(void) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}

// Turn on the next hazard.
void iceRinkRisk_HazardStart(void) {
    iceRinkRisk_HazardActive[iceRinkRisk_HazardCount] = 1;
    iceRinkRisk_HazardCount++;
    HuAudFXPlay(0x3D3);
}

// Freeze all hazards when the game ends.
void iceRinkRisk_HazardStopAll(void) {
    omObjData *obj;
    s32 i;

    for (i = 0; i < iceRinkRisk_HazardCount; i++) {
        obj = D_800EBE70_minigame[i];
        // swap the shell and its shadow for a white puff
        Hu3DModelAttrChange(obj->model[2], 4, 0);
        Hu3DMotionTimeSet(obj->model[2], 0.0f);
        Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(obj->model[2], 1.2f, 1.2f, 1.2f);
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        obj->func = NULL;
    }
    iceRinkRisk_FinishAnimF = 0;
}

typedef struct IceRinkHitPos {
    /* 0x00 */ s32 hitBy;
    /* 0x04 */ s32 timer;
    /* 0x08 */ Vec pos;
} IceRinkHitPos; // sizeof 0x14
extern IceRinkHitPos iceRinkRisk_HitPos[];

// Show the hit effects, one for each pair that collided.
void iceRinkRisk_HitEffectUpdate(omObjData *obj) {
    s32 i;
    s32 j;
    s32 busy;

    for (i = 0; i < 3; i++) {
        if (iceRinkRisk_HitPos[i].timer == 0) {
            busy = 0;
            for (j = 0; j < 3; j++) {
                if (j != i && iceRinkRisk_HitPos[j].hitBy == i) {
                    if (iceRinkRisk_HitPos[i].timer == iceRinkRisk_HitPos[j].timer) {
                        iceRinkRisk_HitPos[j].timer = 5;
                        iceRinkRisk_HitPos[j].hitBy = -1;
                    } else {
                        busy = 1;
                    }
                }
            }
            if (busy == 0) {
                Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
                Hu3DModelPosSet(obj->model[i + 1], iceRinkRisk_HitPos[i].pos.x, iceRinkRisk_HitPos[i].pos.y, iceRinkRisk_HitPos[i].pos.z);
                Hu3DMotionTimeSet(obj->model[i + 1], 0.0f);
            }
            iceRinkRisk_HitPos[i].timer++;
        } else {
            iceRinkRisk_HitPos[i].timer++;
            if (iceRinkRisk_HitPos[i].timer >= 16) {
                iceRinkRisk_HitPos[i].hitBy = -1;
            }
        }
    }
}

void CharVoicePlay(s32);
u16 MgFlowTimeGet(void);
void MgFlowStateSet(s32);
u8 MgFlowUpdate(void);
s32 MgPlayerMotionForce(omObjData *, u16);
extern u8 D_800D6A90_main;
extern s16 D_800EB934_minigame;
extern s32 iceRinkRisk_PlayerAlive[];
extern s8 iceRinkRisk_WinnerCount;
extern s8 iceRinkRisk_Winners[];
extern s32 iceRinkRisk_HazardTime;

typedef struct IceRinkPlayerWork {
    /* 0x00 */ char unk00[0x3C];
    /* 0x3C */ f32 angle;
    /* 0x40 */ char unk40[0x19];
    /* 0x59 */ s8 player;
    /* 0x5A */ char unk5A[6];
    /* 0x60 */ f32 rotY;
} IceRinkPlayerWork;

// Start a shell at frames 0, 300 and 600, and end the game when at most one player is left.
void iceRinkRisk_Main(omObjData *obj) {
    IceRinkPlayerWork *work;
    omObjData *player;
    s32 alive = 0;
    s32 i;
    s32 j;
    u16 time;

    if (omPauseChk() + D_800D6A90_main != 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if (iceRinkRisk_PlayerAlive[i] == 1) {
            alive += iceRinkRisk_PlayerAlive[i];
        }
    }
    time = MgFlowTimeGet();
    switch (MgFlowUpdate()) {
        case 0:
            if (time == 5) {
                HuAudFXPlay(0x3D5);
            }
            break;
        case 2:
            iceRinkRisk_HitEffectUpdate(obj);
            switch (iceRinkRisk_HazardTime) {
                case 0:
                case 300:
                case 600:
                    iceRinkRisk_HazardStart();
                    break;
            }
            if (alive < 2) {
                MgFlowStateSet(3);
            }
            iceRinkRisk_HazardTime++;
            break;
        case 3:
            if (iceRinkRisk_FinishAnimF == 1) {
                iceRinkRisk_HazardStopAll();
            }
            if (alive == 0) {
                iceRinkRisk_WinnerCount = 4;
            } else {
                iceRinkRisk_WinnerCount = alive - 1;
                j = 0;
                for (i = 0; i < 4; i++) {
                    if (iceRinkRisk_PlayerAlive[i] == 1) {
                        iceRinkRisk_Winners[j++] = i;
                    }
                }
            }
            for (i = 0; i < 4; i++) {
                if (iceRinkRisk_PlayerAlive[i] == 1) {
                    player = D_800EC598_minigame[i];
                    // probably turns the survivors to face the front
                    ((IceRinkPlayerWork *)player->data)->angle *= 0.8f;
                }
            }
            break;
        case 4:
            if (D_800EB934_minigame == 1) {
                for (i = 0; i < 4; i++) {
                    if (iceRinkRisk_PlayerAlive[i] == 1) {
                        player = D_800EC598_minigame[i];
                        work = player->data;
                        MgPlayerMotionForce(player, 13);
                        GwPlayer[work->player].bonusCoin += 10;
                        CharVoicePlay(D_800A178C_main[GwPlayer[work->player].chr][0] | 0x2F);
                    }
                }
            }
            break;
        case 5:
            WipeCreateOut(0, 20);
            obj->func = iceRinkRisk_ExitMain;
            break;
    }
    for (i = 0; i < D_800EC280_minigame; i++) {
        ((IceRinkPlayerWork *)D_800EC598_minigame[i]->data)->rotY = CRot.y;
    }
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 20);
        HuAudSeqFadeOut(30);
        HuAudFXFadeOutAll(30);
        obj->func = iceRinkRisk_ExitMain;
    }
}

typedef struct IceRinkMgWork {
    char pad0[3];
    u8 unk03;
    u8 unk04;
    char pad5[0xAF];
} IceRinkMgWork;
void *HuMemAllocTag(s32 size, s16 tag);
void MgFloorSlowdownSet(omObjData *, f32);
void MgFloorGripSet(omObjData *, f32);
void MgFloorTiltScaleSet(omObjData *, f32);
void MgObjCircleInSet(omObjData *, f32, f32);
void func_800E1468_minigame(omObjData *);
void func_800E147C_minigame(omObjData *);
extern f32 D_800EB73C_minigame;
void iceRinkRisk_Main(omObjData *);

// Load the rink.
void iceRinkRisk_StageCreate(omObjData *obj) {
    IceRinkMgWork *work;

    D_800EB73C_minigame = 20.0f;
    obj->model[0] = ModelRead(0x3A0001, 0x80019);
    obj->model[1] = ModelRead3(8, 0x88D);
    obj->model[2] = ModelRead3(8, 0x88D);
    obj->model[3] = ModelRead3(8, 0x88D);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(0xB4, 0x7918);
    obj->data = work;
    memset(work, 0, 0xB4);
    obj->func = iceRinkRisk_Main;
    work->unk03 = 1;
    func_800E147C_minigame(obj);
    MgObjCircleInSet(obj, 100.0f, 500.0f);
    MgFloorSlowdownSet(obj, 0.1f);
    MgFloorGripSet(obj, D_800EB73C_minigame);
    MgFloorTiltScaleSet(obj, 25.0f);
    func_800E1468_minigame(obj);
    work->unk04 = 0;
    obj->scale.x = obj->scale.z = 1.25f;
    Hu3DModelScaleSet(obj->model[1], 0.75f, 0.75f, 0.75f);
    Hu3DModelScaleSet(obj->model[2], 0.75f, 0.75f, 0.75f);
    Hu3DModelScaleSet(obj->model[3], 0.75f, 0.75f, 0.75f);
    omSetStatBit(obj, 0xA0);
}

typedef struct IceRinkSkaterSetup {
    /* 0x00 */ char unk00[0x59];
    /* 0x59 */ s8 player;
    /* 0x5A */ char unk5A[0x92];
    /* 0xEC */ void *hitFunc;
} IceRinkSkaterSetup;
void MgPlayerCreate(omObjData *, u32, s32, u16, s32, s32);
void MgPlayerMotionRegisterData(omObjData *, u16, s32, s32, u16);
void MgPlayerMotionRegister(omObjData *obj, u16 index, s32 dataNum, s16 attr, u16 arg4);
void MgPlayerMotionParamSet(void *, s32, void *);
void MgPlayerHitFlagSet(omObjData *, s32, s32);
s32 iceRinkRisk_PlayerHitCheck(omObjData *obj, omObjData *other);
s32 iceRinkRisk_PlayerAfterMove(omObjData *obj);
s32 iceRinkRisk_ComControl(omObjData *obj);

// Set up one player.
void iceRinkRisk_PlayerCreate(omObjData *obj, s32 modelDir, s32 modelFile, s32 playerNo) {
    IceRinkSkaterSetup *work;
    s32 chr;

    MgPlayerCreate(obj, modelDir, modelFile, playerNo, 0xA99, 0xA99);
    work = obj->data;
    chr = GwPlayer[work->player].chr;
    obj->model[3] = ModelRead3(3, 0x88D);
    obj->model[4] = ModelRead3(4, 0x88D);
    obj->model[5] = ModelRead3(6, 0x88D);
    obj->model[7] = ModelRead3(8, 0x88D);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 1, HuCharDataIdGet(chr, 1), 1, 0);
    MgPlayerMotionRegisterData(obj, 2, HuCharDataIdGet(chr, 2), 1, 0);
    MgPlayerMotionRegisterData(obj, 6, HuCharDataIdGet(chr, 4), 1, 19);
    MgPlayerMotionRegisterData(obj, 9, HuCharDataIdGet(chr, 7), 1, 39);
    MgPlayerMotionRegisterData(obj, 17, HuCharDataIdGet(chr, 14), 1, 15);
    MgPlayerMotionRegisterData(obj, 10, HuCharDataIdGet(chr, 17), 1, 39);
    MgPlayerMotionRegisterData(obj, 21, HuCharDataIdGet(chr, 31), 0, 0);
    MgPlayerMotionRegisterData(obj, 3, HuCharDataIdGet(chr, 29), 1, 0);
    MgPlayerMotionRegisterData(obj, 4, HuCharDataIdGet(chr, 30), 1, 0);
    MgPlayerMotionRegisterData(obj, 30, HuCharDataIdGet(chr, 32), 2, 0);
    MgPlayerMotionRegisterData(obj, 31, HuCharDataIdGet(chr, 33), 2, 0);
    MgPlayerMotionRegisterData(obj, 32, HuCharDataIdGet(chr, 34), 0, 0);
    MgPlayerMotionRegisterData(obj, 38, HuCharDataIdGet(chr, 26), 1, 0);
    MgPlayerMotionRegister(obj, 13, HuCharDataIdGet(chr, 47), 1, 120);
    MgPlayerMotionRegister(obj, 14, HuCharDataIdGet(chr, 54), 1, 120);
    work->hitFunc = iceRinkRisk_PlayerHitCheck;
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerMotionParamSet(work, 0, iceRinkRisk_ComControl);
    MgPlayerMotionParamSet(work, 1, iceRinkRisk_PlayerAfterMove);
}

typedef struct IceRinkSkaterWork {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk44[0xC];
    /* 0x50 */ u16 flags;
    /* 0x52 */ char unk52[5];
    /* 0x57 */ s8 pad;
    /* 0x58 */ char unk58;
    /* 0x59 */ s8 player;
} IceRinkSkaterWork;

extern s32 iceRinkRisk_PlayerAlive[];
extern s32 iceRinkRisk_HitF[];
extern f32 D_800EB744_minigame;
extern f32 D_800EB760_minigame;
u8 MgFlowStateGet(void);
s32 MgPlayerMotionForce(omObjData *, u16);
void MgPlayerEffectPlay(omObjData *, u8, f32, f32, f32, s32, s32);
void HuVecNormalizeCheck(Vec *);
void iceRinkRisk_PlayerKnockOutMain(omObjData *);

// Check whether a hazard has hit a player.
s32 iceRinkRisk_PlayerHitCheck(omObjData *obj, omObjData *other) {
    IceRinkSkaterWork *work = obj->data;
    f32 x;
    f32 y;
    f32 z;
    Vec dir;
    f32 dist;

    if (MgFlowStateGet() == 2) {
        x = obj->trans.x;
        y = obj->trans.y;
        z = obj->trans.z;
        dir.x = x - other->trans.x;
        dir.y = obj->trans.y - other->trans.y;
        dir.z = obj->trans.z - other->trans.z;
        dist = HuSqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) * 0.5f;
        HuVecNormalizeCheck(&dir);
        x += dist * dir.x;
        y += dist * dir.y;
        z += dist * dir.z;
        HuAudFXPlayPlayerChecked(0x3D4, work->player);
        CharFXPlayPlayer(0x286, work->player);
        MgPlayerMotionForce(obj, 0x26);
        work->velY = -D_800EB744_minigame;
        work->angle = atan2df(obj->trans.x, obj->trans.z);
        work->speed = D_800EB760_minigame * 0.8f;
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        MgPlayerEffectPlay(obj, 7, x, y, z, 0, 0);
        iceRinkRisk_PlayerAlive[work->player] = 0;
        obj->func = iceRinkRisk_PlayerKnockOutMain;
        work->flags |= 0x400;
        iceRinkRisk_HitF[work->player] = 1;
        omVibrate(work->player, 2, 2, 20);
    }
    return 1;
}

extern s32 iceRinkRisk_KnockedOutF[];
extern f32 D_800EB744_minigame;
extern f32 D_800EB748_minigame;
extern f32 D_800EB774_minigame;

// A player who was hit flies off the rink.
void iceRinkRisk_PlayerKnockOutMain(omObjData *obj) {
    IceRinkSkaterWork *work = obj->data;
    f32 x = obj->trans.x;
    f32 y = obj->trans.y;
    f32 z = obj->trans.z;
    f32 fall;

    if (iceRinkRisk_KnockedOutF[work->player] == 0) {
        if (work->velY != -D_800EB744_minigame) {
            work->velY = -D_800EB744_minigame;
        }
    }
    fall = work->velY;
    if (fall > D_800EB774_minigame) {
        fall = D_800EB774_minigame;
    }
    y += fall * fall * (work->velY >= 0.0f ? -35.0f : 35.0f);
    work->velY += D_800EB748_minigame * 0.5f;
    x += sindf(work->angle) * work->speed;
    z += cosdf(work->angle) * work->speed;
    if (HuSqrtf(x * x + y * y + z * z) > 2000.0f) {
        obj->func = NULL;
        Hu3DModelAttrChange(obj->model[0], 4, 4);
    }
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    iceRinkRisk_KnockedOutF[work->player]++;
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
}

extern u16 iceRinkRisk_ButtonHeldSaved;
extern u16 iceRinkRisk_ButtonDownSaved;
extern u8 iceRinkRisk_StickXSaved;
extern u8 iceRinkRisk_StickYSaved;
extern s32 iceRinkRisk_PlayerAlive[];
extern s32 iceRinkRisk_HitF[];
extern f32 D_800EB744_minigame;
extern f32 D_800EB760_minigame;
s32 MgPlayerMotionForce(omObjData *, u16);
void iceRinkRisk_PlayerKnockOutMain(omObjData *);

// Give a computer player its real pad back, and knock out a player marked as hit.
s32 iceRinkRisk_PlayerAfterMove(omObjData *obj) {
    IceRinkSkaterWork *work = obj->data;

    if (GwPlayer[work->player].stat & 1) {
        D_800D5558_main[work->pad] = iceRinkRisk_ButtonDownSaved;
        D_800CDA7C_main[work->pad] = iceRinkRisk_ButtonHeldSaved;
        D_800CBB6E_main[work->pad] = iceRinkRisk_StickXSaved;
        D_800D20A1_main[work->pad] = iceRinkRisk_StickYSaved;
    }
    if (obj->trans.y < -2000.0f) {
        obj->func = NULL;
        Hu3DModelAttrChange(obj->model[0], 4, 4);
    }
    if (iceRinkRisk_HitF[work->player] == 1) {
        MgPlayerMotionForce(obj, 0x26);
        work->velY = -D_800EB744_minigame;
        work->angle = atan2df(obj->trans.x, obj->trans.z);
        work->speed = D_800EB760_minigame * 0.8f;
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        iceRinkRisk_PlayerAlive[work->player] = 0;
        obj->func = iceRinkRisk_PlayerKnockOutMain;
        work->flags |= 0x400;
    }
    return 1;
}

typedef struct IceCpuWork {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 velY;
    /* 0x3C */ char unk3C[0x1B];
    /* 0x57 */ s8 pad;
    /* 0x58 */ char unk58[1];
    /* 0x59 */ s8 player;
} IceCpuWork;
extern s8 iceRinkRisk_ComStick[][2];
extern f32 iceRinkRisk_ComSpeed[];
extern f32 iceRinkRisk_ComDodgeDist[];
extern s32 iceRinkRisk_ButtonHeld;
extern s32 iceRinkRisk_ButtonDown;
extern s32 iceRinkRisk_StickX;
extern s32 iceRinkRisk_StickY;

// Computer control. Saves the pad, then writes the computer stick and jump into it. Also
// runs for every player outside the play phase.
s32 iceRinkRisk_ComControl(omObjData *obj) {
    Vec dir;
    IceCpuWork *work;
    omObjData *other;
    s32 player;
    s32 pad;
    u8 level;
    s32 i;
    s32 nearest;
    f32 bestDist;
    f32 dist;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 angle;
    f32 leftDist;

    work = obj->data;
    player = work->player;
    pad = work->pad;
    if ((u8)MgFlowStateGet() != 2 || (GwPlayer[player].stat & 1)) {
        iceRinkRisk_ButtonDown = D_800D5558_main[pad];
        iceRinkRisk_ButtonHeld = (u16)D_800CDA7C_main[pad];
        iceRinkRisk_StickX = D_800CBB6E_main[pad];
        iceRinkRisk_StickY = D_800D20A1_main[pad];
        D_800D20A1_main[pad] = 0;
        D_800CBB6E_main[pad] = 0;
        D_800D5558_main[pad] = 0;
        D_800CDA7C_main[pad] = 0;
        level = GwPlayer[work->player].cpu_difficulty;
        if (work->velY != 1000.0f) {
            D_800CBB6E_main[pad] = iceRinkRisk_ComStick[player][0];
            D_800D20A1_main[pad] = iceRinkRisk_ComStick[player][1];
            D_800CDA7C_main[pad] |= 0x8000;
        } else {
            bestDist = 20000.0f;
            nearest = -1;
            for (i = 0; i < iceRinkRisk_HazardCount; i++) {
                other = D_800EBE70_minigame[i];
                dx = obj->trans.x - other->trans.x;
                dy = obj->trans.y - other->trans.y;
                dz = obj->trans.z - other->trans.z;
                dist = HuSqrtf(dx * dx + dy * dy + dz * dz);
                if (dist < bestDist) {
                    bestDist = dist;
                    nearest = i;
                }
            }
            if (bestDist < iceRinkRisk_ComDodgeDist[level] + 150.0f) {
                other = D_800EBE70_minigame[nearest];
                dir.x = obj->trans.x - other->trans.x;
                dir.y = 0.0f;
                dir.z = obj->trans.z - other->trans.z;
                HuVecNormalizeCheck(&dir);
                D_800CBB6E_main[pad] = dir.x * 60.0f * iceRinkRisk_ComSpeed[level];
                D_800D20A1_main[pad] = dir.z * -60.0f * iceRinkRisk_ComSpeed[level];
                D_800D5558_main[pad] |= 0x8000;
            } else if (bestDist < 400.0f) {
                other = D_800EBE70_minigame[nearest];
                dx = obj->trans.x;
                dz = obj->trans.z;
                dist = HuSqrtf(dx * dx + dz * dz);
                angle = atan2df(dx, dz);
                dx = sindf(angle + 10.0f) * dist - other->trans.x;
                dz = cosdf(angle + 10.0f) * dist - other->trans.z;
                leftDist = HuSqrtf(dx * dx + dz * dz);
                dx = sindf(angle - 10.0f) * dist - other->trans.x;
                dz = cosdf(angle - 10.0f) * dist - other->trans.z;
                if (HuSqrtf(dx * dx + dz * dz) < leftDist) {
                    dx = sindf(angle + 10.0f) * dist;
                    dz = cosdf(angle + 10.0f) * dist;
                } else {
                    dx = sindf(angle - 10.0f) * dist;
                    dz = cosdf(angle - 10.0f) * dist;
                }
                dir.x = dx - obj->trans.x;
                dir.y = 0.0f;
                dir.z = dz - obj->trans.z;
                HuVecNormalizeCheck(&dir);
                D_800CBB6E_main[pad] = dir.x * 60.0f * iceRinkRisk_ComSpeed[level];
                D_800D20A1_main[pad] = dir.z * -60.0f * iceRinkRisk_ComSpeed[level];
            } else {
                dx = obj->trans.x;
                dz = obj->trans.z;
                if (HuSqrtf(dx * dx + dz * dz) > 350.0f) {
                    dir.x = -obj->trans.x;
                    dir.y = 0.0f;
                    dir.z = -obj->trans.z;
                    HuVecNormalizeCheck(&dir);
                    D_800CBB6E_main[pad] = dir.x * 60.0f * iceRinkRisk_ComSpeed[level];
                    D_800D20A1_main[pad] = dir.z * -60.0f * iceRinkRisk_ComSpeed[level];
                }
            }
        }
        iceRinkRisk_ComStick[player][0] = D_800CBB6E_main[pad];
        iceRinkRisk_ComStick[player][1] = D_800D20A1_main[pad];
    }
    return 1;
}

// Create player 0.
void iceRinkRisk_Player0Init(omObjData *obj) {
    iceRinkRisk_PlayerCreate(obj, D_800A178C_main[GwPlayer[0].chr][0], D_800A178C_main[GwPlayer[0].chr][2], 0);
    obj->trans.x = iceRinkRisk_Player0Pos.x;
    obj->trans.y = iceRinkRisk_Player0Pos.y;
    obj->trans.z = iceRinkRisk_Player0Pos.z;
}

// Create player 1.
void iceRinkRisk_Player1Init(omObjData *obj) {
    iceRinkRisk_PlayerCreate(obj, D_800A178C_main[GwPlayer[1].chr][0], D_800A178C_main[GwPlayer[1].chr][2], 1);
    obj->trans.x = iceRinkRisk_Player1Pos.x;
    obj->trans.y = iceRinkRisk_Player1Pos.y;
    obj->trans.z = iceRinkRisk_Player1Pos.z;
}

// Create player 2.
void iceRinkRisk_Player2Init(omObjData *obj) {
    iceRinkRisk_PlayerCreate(obj, D_800A178C_main[GwPlayer[2].chr][0], D_800A178C_main[GwPlayer[2].chr][2], 2);
    obj->trans.x = iceRinkRisk_Player2Pos.x;
    obj->trans.y = iceRinkRisk_Player2Pos.y;
    obj->trans.z = iceRinkRisk_Player2Pos.z;
}

// Create player 3.
void iceRinkRisk_Player3Init(omObjData *obj) {
    iceRinkRisk_PlayerCreate(obj, D_800A178C_main[GwPlayer[3].chr][0], D_800A178C_main[GwPlayer[3].chr][2], 3);
    obj->trans.x = iceRinkRisk_Player3Pos.x;
    obj->trans.y = iceRinkRisk_Player3Pos.y;
    obj->trans.z = iceRinkRisk_Player3Pos.z;
}

typedef struct IceRinkShellWork {
    /* 0x00 */ char unk00[0x34];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY; // 1000 while on the ice
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 radius;
    /* 0x4C */ char unk4C[4];
    /* 0x50 */ u16 flags;
    /* 0x52 */ u8 unk52;
    /* 0x53 */ char unk53;
    /* 0x54 */ u8 unk54;
    /* 0x55 */ char unk55;
    /* 0x56 */ u16 slot;
    /* 0x58 */ char unk58[0x1C];
    /* 0x74 */ f32 unk74;
    /* 0x78 */ s32 unk78;
    /* 0x7C */ s32 unk7C;
    /* 0x80 */ char unk80[4];
    /* 0x84 */ s32 unk84[9];
} IceRinkShellWork;
extern Vec iceRinkRisk_HazardStartPos[];
extern s32 iceRinkRisk_HazardCreateNum;
s16 ModelRead2(s32, s32);
void MgPlayerHitFlagSet(omObjData *, s32, s32);
void MgModelVtxBufCopy(s16);
void iceRinkRisk_HazardMain(omObjData *);

// Create one hazard at its starting position.
void iceRinkRisk_HazardCreate(omObjData *obj) {
    IceRinkShellWork *work;
    s32 i;

    obj->data = HuMemAllocTag(0xAC, 0x7918);
    memset(obj->data, 0, 0xAC);
    work = obj->data;
    obj->model[0] = ModelRead(0x3A0000, 0x899);
    obj->model[1] = ModelRead2(9, 0xADD);
    obj->model[2] = ModelRead3(0x3A0002, 0xADD);
    MgModelVtxBufCopy(obj->model[1]);
    obj->func = iceRinkRisk_HazardMain;
    work->unk44 = 0.3f;
    work->radius = 60.0f;
    work->height = 50.0f;
    work->angle = (rand8() & 0xFF) * (360.0f / 255.0f);
    work->unk78 = 0;
    work->unk52 = 7;
    work->unk7C = 0;
    work->flags = 0;
    work->speed = 11.0f;
    work->unk74 = 0.5f;
    work->slot = iceRinkRisk_HazardCreateNum;
    work->unk54 = 1;
    for (i = 0; i < 9; i++) {
        work->unk84[i] = 0;
    }
    MgPlayerHitFlagSet(obj, 0, 2);
    obj->trans.x = (rand8() & 0xFF) >> 2;
    obj->trans.y = iceRinkRisk_HazardStartPos[iceRinkRisk_HazardCreateNum].y;
    obj->trans.z = (rand8() & 0xFF) >> 2;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.2f;
    iceRinkRisk_HazardCreateNum++;
}

// Per-frame update of one hazard.
void iceRinkRisk_HazardMain(omObjData *obj) {
    IceRinkShellWork *work = obj->data;
    f32 x;
    f32 y;
    f32 z;
    f32 ground;
    f32 angle;
    s32 hit;
    s32 i;

    if (iceRinkRisk_HazardActive[work->slot] == 0) {
        return;
    }
    D_800EBE2C_minigame = D_800EC5D8_minigame = 0.0f;
    x = obj->trans.x;
    y = obj->trans.y;
    z = obj->trans.z;
    angle = work->angle;
    if (work->speed > 25.0f) {
        work->speed = 25.0f;
    }
    x += sindf(angle) * work->speed;
    z += cosdf(angle) * work->speed;
    if (work->velY != 1000.0f) {
        y += work->velY * work->velY * (work->velY >= 0.0f ? -35.0f : 35.0f);
        work->velY += D_800EB72C_minigame;
        if (work->velY > D_800EB720_minigame) {
            work->velY = D_800EB720_minigame;
        }
        ground = iceRinkRisk_HazardMove(obj, x, y, z);
        if (y < ground) {
            do {
                y = ground;
                hit = 1;
            } while (0);
            // always true here, but the original has this test too
            if (hit) {
                work->velY = -work->velY * 0.7f;
                if (work->velY >= -0.4f) {
                    work->velY = 1000.0f;
                }
                for (i = 0; i < 4; i++) {
                    if (iceRinkRisk_PlayerAlive[((IceRinkPlayerWork *)D_800EC598_minigame[i])->player] == 1) {
                        omVibrate(((IceRinkPlayerWork *)D_800EC598_minigame[i])->player, 2, 3, 10);
                    }
                }
            }
        }
    } else {
        y = iceRinkRisk_HazardMove(obj, x, y, z);
    }
    MgObjTransSet(obj, x + D_800EBE2C_minigame, y, z + D_800EC5D8_minigame);
    iceRinkRisk_HazardRoll[work->slot] += work->speed / 5.0f;
    iceRinkRisk_HazardRoll[work->slot] = HuAngleWrap(iceRinkRisk_HazardRoll[work->slot]);
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, iceRinkRisk_HazardRoll[work->slot], 0.0f);
}

typedef struct IceRinkShellMoveWork {
    /* 0x00 */ char unk00[0x48];
    /* 0x48 */ f32 radius;
} IceRinkShellMoveWork;
void iceRinkRisk_HazardCollide(omObjData *, f32, f32, f32);
void iceRinkRisk_HazardWallCheck(omObjData *, f32 *);
f32 iceRinkRisk_HazardFloorCheck(omObjData *, Vec *);

// Move one shell: bounce it off shells and walls, then keep it on the floor.
f32 iceRinkRisk_HazardMove(omObjData *obj, f32 x, f32 y, f32 z) {
    IceRinkShellMoveWork *work = obj->data;
    f32 v[4];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = work->radius;
    iceRinkRisk_HazardCollide(obj, x, y, z);
    iceRinkRisk_HazardWallCheck(obj, v);
    return iceRinkRisk_HazardFloorCheck(obj, (Vec *)v);
}

typedef struct IceRinkShellBodyWork {
    /* 0x00 */ char unk00[0x34];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY;
} IceRinkShellBodyWork;
void iceRinkRisk_HazardModelUpdate(omObjData *obj, f32 x, f32 y, f32 z, f32 ground, s32 arg5);
f32 iceRinkRisk_FloorHeightGet(omObjData *obj, s32 unused, Vec *dir);

// Stop the shell at the floor height and place its shadow.
f32 iceRinkRisk_HazardFloorCheck(omObjData *obj, Vec *pos) {
    IceRinkShellBodyWork *work = obj->data;
    f32 y = pos->y;
    Vec dir;
    f32 ground;
    f32 height;

    height = iceRinkRisk_FloorHeightGet(obj, (s32)pos, &dir);
    ground = height;
    if (height < y - work->height || y + work->height <= height) {
        if (work->velY == 1000.0f) {
            work->velY = 0.0f;
        }
        height = y;
    }
    iceRinkRisk_HazardModelUpdate(obj, pos->x, height, pos->z, ground, (s32)&dir);
    return height;
}

// Place and scale the shell's shadow.
void iceRinkRisk_HazardModelUpdate(omObjData *obj, f32 x, f32 y, f32 z, f32 ground, s32 normal) {
    IceRinkShellFloorWork *work = obj->data;
    f32 scale = 1.0f;
    f32 dy;

    if (obj->model[1] != 0) {
        dy = y - ground;
        if (dy != 0.0f) {
            if (dy > 900.0f) {
                scale = 0.1f;
            } else {
                scale = 1.0f - fabsf(dy) / 1000.0f;
            }
            *(s8 *)&work->floorBox = -1;
        }
        Hu3DModelPosSet(obj->model[1], x, ground + 5.0f, z);
        Hu3DModelScaleSet(obj->model[1], scale, 1.0f, scale);
        MgShadowConform(obj->model[1], normal);
        Hu3DModelAttrChange(obj->model[1], 4, 0);
    }
}

// Height and normal of the rink floor.
f32 iceRinkRisk_FloorHeightGet(omObjData *obj, s32 unused, Vec *dir) {
    IceRinkShellFloorWork *work = obj->data;
    IceRinkStageWork *stage;
    f32 value;

    work->floorBox = 0;
    stage = D_800EC1C0_minigame[0]->data;
    value = stage->floorY;
    dir->x = 0.0f;
    dir->y = 1.0f;
    dir->z = 0.0f;
    return value;
}

// Bounce this shell off any other shell it touches.
void iceRinkRisk_HazardCollide(omObjData *obj, f32 x, f32 y, f32 z) {
    IceRinkShellBounceWork *work = obj->data;
    IceRinkShellBounceWork *other;
    omObjData *target;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    s32 i;
    s32 still;

    for (i = 0; i < iceRinkRisk_HazardCount; i++) {
        if (i != work->slot) {
            target = D_800EBE70_minigame[i];
            other = target->data;
            dx = target->trans.x - (x + D_800EBE2C_minigame);
            dy = target->trans.y - y;
            dz = target->trans.z - (z + D_800EC5D8_minigame);
            dist = HuSqrtf(dx * dx + dy * dy + dz * dz) - 2.0f * work->radius;
            if (dist < 0.0f) {
                still = work->velY == 0.0f; // unused, but gcc only hoists the 0.0f above out of the loop with it
                if (work->velY == 1000.0f) {
                    MgPlayerPushAdd(dx, dz, dist);
                }
                iceRinkRisk_HazardBounce(obj, dx, dz);
                if (iceRinkRisk_HitPos[work->slot].timer >= 16) {
                    iceRinkRisk_HitPos[work->slot].hitBy = other->slot;
                    iceRinkRisk_HitPos[work->slot].timer = 0;
                }
            }
        }
    }
}

extern f32 D_800EBE2C_minigame;
extern f32 D_800EC5D8_minigame;
extern f32 D_800EC240_minigame[];
extern f32 D_800EBE30_minigame[];
void MgCircleInCollide(omObjData *, f32 *);
void MgObjMtxInvGet(f32 *, f32 *, f32 *, omObjData *);
void MgMtxRotVec(f32 *, Vec *);
void iceRinkRisk_WallBounce(omObjData *obj);

// Test a hazard against the walls.
void iceRinkRisk_HazardWallCheck(omObjData *obj, f32 *pos) {
    f32 center[4];
    f32 local[4];
    f32 world[3];
    IceRinkShellBodyWork *work = obj->data;
    omObjData *target;

    center[0] = pos[0];
    center[1] = work->height / 2.0f + pos[1];
    center[2] = pos[2];
    center[3] = pos[3];
    D_800EB736_minigame = 0;
    target = D_800EC1C0_minigame[0];
    local[0] = world[0] = pos[0];
    local[1] = world[1] = work->height / 2.0f + pos[1];
    local[2] = world[2] = pos[2];
    local[3] = center[3] = pos[3];
    MgObjMtxInvGet(D_800EC240_minigame, D_800EBE30_minigame, local, target);
    local[0] += D_800EBE2C_minigame;
    local[1] += D_800EC5D8_minigame;
    MgCircleInCollide(target, local);
    if (D_800EB736_minigame != 0) {
        MgMtxRotVec(D_800EC240_minigame, D_800EC298_minigame);
    }
    iceRinkRisk_WallBounce(obj);
}

// Reflect a hazard off a wall.
void iceRinkRisk_WallBounce(omObjData *obj) {
    IceRinkShellBounceWork *work;
    Vec normal;
    Vec dir;
    Vec out;
    f32 dot;

    if (D_800EB736_minigame != 0) {
        work = obj->data;
        HuAudFXPlay(0x3D2);
        normal.x = D_800EC298_minigame[0].x;
        normal.y = dir.y = 0.0f;
        normal.z = D_800EC298_minigame[0].z;
        dir.x = sindf(work->angle + 180.0f);
        dir.z = cosdf(work->angle + 180.0f);
        dot = HuVecDot3F(&normal, &dir);
        normal.x = dot * normal.x;
        normal.z = dot * normal.z;
        HuVecSubtract(&out, &normal, &dir);
        HuVecAdd(&out, &normal, &out);
        work->angle = atan2df(out.x, out.z);
        work->speed += 1.0f;
    }
}

void HuVecNormalizeCheck(Vec *);

// Reflect a shell off another one, play the sound and record the hit effect.
void iceRinkRisk_HazardBounce(omObjData *obj, f32 x, f32 z) {
    Vec normal;
    Vec dir;
    Vec out;
    f32 angle;
    f32 dot;
    IceRinkShellBounceWork *work = obj->data;

    HuAudFXPlay(0x3D2);
    normal.x = x;
    normal.y = dir.y = 0.0f;
    normal.z = z;
    HuVecNormalizeCheck(&normal);
    dir.x = sindf(work->angle + 180.0f);
    dir.z = cosdf(work->angle + 180.0f);
    dot = HuVecDot3F(&normal, &dir);
    normal.x *= dot;
    normal.z *= dot;
    HuVecSubtract(&out, &normal, &dir);
    HuVecAdd(&out, &normal, &out);
    angle = atan2df(out.x, out.z);
    work->angle = angle + ((rand8() & 0xFF) - 128.0f) / 64.0f;
    work->speed += 1.0f;
    iceRinkRisk_HitPos[work->slot].pos.x = x + obj->trans.x;
    iceRinkRisk_HitPos[work->slot].pos.y = obj->trans.y;
    iceRinkRisk_HitPos[work->slot].pos.z = z + obj->trans.z;
}
