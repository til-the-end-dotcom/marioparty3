#include "common.h"

// Ice Rink Risk: four players on a slippery rink with hazards that slide and bounce around it.
// iceRinkRisk_Main runs the game; iceRinkRisk_HazardMove and the functions after it move a hazard.

extern s32 iceRinkRisk_HazardActive[];
extern s32 iceRinkRisk_HazardCount;

extern s32 D_800A178C_main[][6];
void iceRinkRisk_PlayerCreate(omObjData *, s32, s32, s32);
extern Vec D_80108550_ice_rink_risk;

extern s32 D_800A178C_main[][6];
void iceRinkRisk_PlayerCreate(omObjData *, s32, s32, s32);
extern Vec D_8010855C_ice_rink_risk;

extern s32 D_800A178C_main[][6];
void iceRinkRisk_PlayerCreate(omObjData *, s32, s32, s32);
extern Vec D_80108568_ice_rink_risk;

extern s32 D_800A178C_main[][6];
void iceRinkRisk_PlayerCreate(omObjData *, s32, s32, s32);
extern Vec D_80108574_ice_rink_risk;

typedef struct IceRinkF24Work {
    /* 0x00 */ char unk00[0x53];
    /* 0x53 */ u8 unk53;
} IceRinkF24Work;
typedef struct IceRinkF24Player {
    /* 0x00 */ char unk00[0x14];
    /* 0x14 */ f32 unk14;
} IceRinkF24Player;
extern omObjData *D_800EC1C0_minigame[];

void MgShadowConform(s16, s32);

extern omObjData *D_800EBE70_minigame[];
extern s32 iceRinkRisk_FinishAnimF;

typedef struct IceRinkBounceWork {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 speed;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 bounces;
    /* 0x44 */ char unk44[4];
    /* 0x48 */ f32 size;
    /* 0x4C */ char unk4C[0xA];
    /* 0x56 */ u16 slot;
} IceRinkBounceWork;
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
extern Vec D_801086D0_ice_rink_risk;
extern Vec D_801086DC_ice_rink_risk;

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
    s16 slot;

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
    D_801086DC_ice_rink_risk.x = 0.0f;
    D_801086DC_ice_rink_risk.y = 18.995f;
    D_801086DC_ice_rink_risk.z = -31.245f;
    D_801086D0_ice_rink_risk.x = 0.0f;
    D_801086D0_ice_rink_risk.y = 1100.0f;
    D_801086D0_ice_rink_risk.z = 710.785f;
    slot = InitEspriteSlot(espFileLoad(0x3A0003), 0, 1);
    espDispOn(slot);
    espPosSet(slot, 160, 120);
    espAttrSet(slot, 0x4000);
    HuScrollBgCreate(100, slot, NULL, 41.539f, &D_801086D0_ice_rink_risk, &D_801086DC_ice_rink_risk);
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
extern IceRinkHitPos D_801085B0_ice_rink_risk[];

// Show the hit effects, one for each pair that collided.
void iceRinkRisk_HitEffectUpdate(omObjData *obj) {
    s32 i;
    s32 j;
    s32 busy;

    for (i = 0; i < 3; i++) {
        if (D_801085B0_ice_rink_risk[i].timer == 0) {
            busy = 0;
            for (j = 0; j < 3; j++) {
                if (j != i && D_801085B0_ice_rink_risk[j].hitBy == i) {
                    if (D_801085B0_ice_rink_risk[i].timer == D_801085B0_ice_rink_risk[j].timer) {
                        D_801085B0_ice_rink_risk[j].timer = 5;
                        D_801085B0_ice_rink_risk[j].hitBy = -1;
                    } else {
                        busy = 1;
                    }
                }
            }
            if (busy == 0) {
                Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
                Hu3DModelPosSet(obj->model[i + 1], D_801085B0_ice_rink_risk[i].pos.x, D_801085B0_ice_rink_risk[i].pos.y, D_801085B0_ice_rink_risk[i].pos.z);
                Hu3DMotionTimeSet(obj->model[i + 1], 0.0f);
            }
            D_801085B0_ice_rink_risk[i].timer++;
        } else {
            D_801085B0_ice_rink_risk[i].timer++;
            if (D_801085B0_ice_rink_risk[i].timer >= 16) {
                D_801085B0_ice_rink_risk[i].hitBy = -1;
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
    /* 0x3C */ f32 speed;
    /* 0x40 */ char unk40[0x19];
    /* 0x59 */ s8 player;
    /* 0x5A */ char unk5A[6];
    /* 0x60 */ f32 rotY;
} IceRinkPlayerWork;

// Start a new hazard every 300 frames until at most one player is left.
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
                    ((IceRinkPlayerWork *)player->data)->speed *= 0.8f;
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
s32 iceRinkRisk_PlayerMotionUpdate(omObjData *obj);
s32 iceRinkRisk_PlayerMove(omObjData *obj);

// Set up one player.
void iceRinkRisk_PlayerCreate(omObjData *obj, s32 arg1, s32 arg2, s32 arg3) {
    IceRinkSkaterSetup *work;
    s32 chr;

    MgPlayerCreate(obj, arg1, arg2, arg3, 0xA99, 0xA99);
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
    MgPlayerMotionParamSet(work, 0, iceRinkRisk_PlayerMove);
    MgPlayerMotionParamSet(work, 1, iceRinkRisk_PlayerMotionUpdate);
}

typedef struct IceRinkSkaterWork {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 speed;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ char unk44[0xC];
    /* 0x50 */ u16 flags;
    /* 0x52 */ char unk52[5];
    /* 0x57 */ s8 pad;
    /* 0x58 */ char unk58;
    /* 0x59 */ s8 player;
} IceRinkSkaterWork;

extern s32 iceRinkRisk_PlayerAlive[];
extern s32 D_8010864C_ice_rink_risk[];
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
        work->speed = -D_800EB744_minigame;
        work->angle = atan2df(obj->trans.x, obj->trans.z);
        work->unk40 = D_800EB760_minigame * 0.8f;
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        MgPlayerEffectPlay(obj, 7, x, y, z, 0, 0);
        iceRinkRisk_PlayerAlive[work->player] = 0;
        obj->func = iceRinkRisk_PlayerKnockOutMain;
        work->flags |= 0x400;
        D_8010864C_ice_rink_risk[work->player] = 1;
        omVibrate(work->player, 2, 2, 20);
    }
    return 1;
}

extern s32 D_8010863C_ice_rink_risk[];
extern f32 D_800EB744_minigame;
extern f32 D_800EB748_minigame;
extern f32 D_800EB774_minigame;

// A player who was hit flies off the rink.
void iceRinkRisk_PlayerKnockOutMain(omObjData *obj) {
    IceRinkSkaterWork *work = obj->data;
    f32 x = obj->trans.x;
    f32 y = obj->trans.y;
    f32 z = obj->trans.z;
    f32 speed;

    if (D_8010863C_ice_rink_risk[work->player] == 0) {
        if (work->speed != -D_800EB744_minigame) {
            work->speed = -D_800EB744_minigame;
        }
    }
    speed = work->speed;
    if (speed > D_800EB774_minigame) {
        speed = D_800EB774_minigame;
    }
    y += speed * speed * (work->speed >= 0.0f ? -35.0f : 35.0f);
    work->speed += D_800EB748_minigame * 0.5f;
    x += sindf(work->angle) * work->unk40;
    z += cosdf(work->angle) * work->unk40;
    if (HuSqrtf(x * x + y * y + z * z) > 2000.0f) {
        obj->func = NULL;
        Hu3DModelAttrChange(obj->model[0], 4, 4);
    }
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    D_8010863C_ice_rink_risk[work->player]++;
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
}

extern u16 D_801086EA_ice_rink_risk;
extern u16 D_801086EE_ice_rink_risk;
extern u8 D_801086F3_ice_rink_risk;
extern u8 D_801086F7_ice_rink_risk;
extern s32 iceRinkRisk_PlayerAlive[];
extern s32 D_8010864C_ice_rink_risk[];
extern f32 D_800EB744_minigame;
extern f32 D_800EB760_minigame;
s32 MgPlayerMotionForce(omObjData *, u16);
void iceRinkRisk_PlayerKnockOutMain(omObjData *);

// Choose the player's motion from the stick.
s32 iceRinkRisk_PlayerMotionUpdate(omObjData *obj) {
    IceRinkSkaterWork *work = obj->data;

    if (GwPlayer[work->player].stat & 1) {
        D_800D5558_main[work->pad] = D_801086EE_ice_rink_risk;
        D_800CDA7C_main[work->pad] = D_801086EA_ice_rink_risk;
        D_800CBB6E_main[work->pad] = D_801086F3_ice_rink_risk;
        D_800D20A1_main[work->pad] = D_801086F7_ice_rink_risk;
    }
    if (obj->trans.y < -2000.0f) {
        obj->func = NULL;
        Hu3DModelAttrChange(obj->model[0], 4, 4);
    }
    if (D_8010864C_ice_rink_risk[work->player] == 1) {
        MgPlayerMotionForce(obj, 0x26);
        work->speed = -D_800EB744_minigame;
        work->angle = atan2df(obj->trans.x, obj->trans.z);
        work->unk40 = D_800EB760_minigame * 0.8f;
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        iceRinkRisk_PlayerAlive[work->player] = 0;
        obj->func = iceRinkRisk_PlayerKnockOutMain;
        work->flags |= 0x400;
    }
    return 1;
}

typedef struct IceCpuWork {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 unk38;
    /* 0x3C */ char unk3C[0x1B];
    /* 0x57 */ s8 pad;
    /* 0x58 */ char unk58[1];
    /* 0x59 */ s8 player;
} IceCpuWork;
extern s8 D_8010865C_ice_rink_risk[][2];
extern f32 D_80108664_ice_rink_risk[];
extern f32 D_80108674_ice_rink_risk[];
extern s32 D_801086E8_ice_rink_risk;
extern s32 D_801086EC_ice_rink_risk;
extern s32 D_801086F0_ice_rink_risk;
extern s32 D_801086F4_ice_rink_risk;

// Skate with momentum on the ice.
s32 iceRinkRisk_PlayerMove(omObjData *obj) {
    Vec dir;
    IceCpuWork *work;
    omObjData *other;
    s32 player;
    s32 pad;
    u8 level;
    s32 i;
    s32 near;
    f32 best;
    f32 dist;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 angle;
    f32 d1;

    work = obj->data;
    player = work->player;
    pad = work->pad;
    if ((u8)MgFlowStateGet() != 2 || (GwPlayer[player].stat & 1)) {
        D_801086EC_ice_rink_risk = D_800D5558_main[pad];
        D_801086E8_ice_rink_risk = (u16)D_800CDA7C_main[pad];
        D_801086F0_ice_rink_risk = D_800CBB6E_main[pad];
        D_801086F4_ice_rink_risk = D_800D20A1_main[pad];
        D_800D20A1_main[pad] = 0;
        D_800CBB6E_main[pad] = 0;
        D_800D5558_main[pad] = 0;
        D_800CDA7C_main[pad] = 0;
        level = GwPlayer[work->player].cpu_difficulty;
        if (work->unk38 != 1000.0f) {
            D_800CBB6E_main[pad] = D_8010865C_ice_rink_risk[player][0];
            D_800D20A1_main[pad] = D_8010865C_ice_rink_risk[player][1];
            D_800CDA7C_main[pad] |= 0x8000;
        } else {
            best = 20000.0f;
            near = -1;
            for (i = 0; i < iceRinkRisk_HazardCount; i++) {
                other = D_800EBE70_minigame[i];
                dx = obj->trans.x - other->trans.x;
                dy = obj->trans.y - other->trans.y;
                dz = obj->trans.z - other->trans.z;
                dist = HuSqrtf(dx * dx + dy * dy + dz * dz);
                if (dist < best) {
                    best = dist;
                    near = i;
                }
            }
            if (best < D_80108674_ice_rink_risk[level] + 150.0f) {
                other = D_800EBE70_minigame[near];
                dir.x = obj->trans.x - other->trans.x;
                dir.y = 0.0f;
                dir.z = obj->trans.z - other->trans.z;
                HuVecNormalizeCheck(&dir);
                D_800CBB6E_main[pad] = dir.x * 60.0f * D_80108664_ice_rink_risk[level];
                D_800D20A1_main[pad] = dir.z * -60.0f * D_80108664_ice_rink_risk[level];
                D_800D5558_main[pad] |= 0x8000;
            } else if (best < 400.0f) {
                other = D_800EBE70_minigame[near];
                dx = obj->trans.x;
                dz = obj->trans.z;
                dist = HuSqrtf(dx * dx + dz * dz);
                angle = atan2df(dx, dz);
                dx = sindf(angle + 10.0f) * dist - other->trans.x;
                dz = cosdf(angle + 10.0f) * dist - other->trans.z;
                d1 = HuSqrtf(dx * dx + dz * dz);
                dx = sindf(angle - 10.0f) * dist - other->trans.x;
                dz = cosdf(angle - 10.0f) * dist - other->trans.z;
                if (HuSqrtf(dx * dx + dz * dz) < d1) {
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
                D_800CBB6E_main[pad] = dir.x * 60.0f * D_80108664_ice_rink_risk[level];
                D_800D20A1_main[pad] = dir.z * -60.0f * D_80108664_ice_rink_risk[level];
            } else {
                dx = obj->trans.x;
                dz = obj->trans.z;
                if (HuSqrtf(dx * dx + dz * dz) > 350.0f) {
                    dir.x = -obj->trans.x;
                    dir.y = 0.0f;
                    dir.z = -obj->trans.z;
                    HuVecNormalizeCheck(&dir);
                    D_800CBB6E_main[pad] = dir.x * 60.0f * D_80108664_ice_rink_risk[level];
                    D_800D20A1_main[pad] = dir.z * -60.0f * D_80108664_ice_rink_risk[level];
                }
            }
        }
        D_8010865C_ice_rink_risk[player][0] = D_800CBB6E_main[pad];
        D_8010865C_ice_rink_risk[player][1] = D_800D20A1_main[pad];
    }
    return 1;
}

// Create player 0.
void iceRinkRisk_Player0Init(omObjData *obj) {
    iceRinkRisk_PlayerCreate(obj, D_800A178C_main[GwPlayer[0].chr][0], D_800A178C_main[GwPlayer[0].chr][2], 0);
    obj->trans.x = D_80108550_ice_rink_risk.x;
    obj->trans.y = D_80108550_ice_rink_risk.y;
    obj->trans.z = D_80108550_ice_rink_risk.z;
}

// Create player 1.
void iceRinkRisk_Player1Init(omObjData *obj) {
    iceRinkRisk_PlayerCreate(obj, D_800A178C_main[GwPlayer[1].chr][0], D_800A178C_main[GwPlayer[1].chr][2], 1);
    obj->trans.x = D_8010855C_ice_rink_risk.x;
    obj->trans.y = D_8010855C_ice_rink_risk.y;
    obj->trans.z = D_8010855C_ice_rink_risk.z;
}

// Create player 2.
void iceRinkRisk_Player2Init(omObjData *obj) {
    iceRinkRisk_PlayerCreate(obj, D_800A178C_main[GwPlayer[2].chr][0], D_800A178C_main[GwPlayer[2].chr][2], 2);
    obj->trans.x = D_80108568_ice_rink_risk.x;
    obj->trans.y = D_80108568_ice_rink_risk.y;
    obj->trans.z = D_80108568_ice_rink_risk.z;
}

// Create player 3.
void iceRinkRisk_Player3Init(omObjData *obj) {
    iceRinkRisk_PlayerCreate(obj, D_800A178C_main[GwPlayer[3].chr][0], D_800A178C_main[GwPlayer[3].chr][2], 3);
    obj->trans.x = D_80108574_ice_rink_risk.x;
    obj->trans.y = D_80108574_ice_rink_risk.y;
    obj->trans.z = D_80108574_ice_rink_risk.z;
}

typedef struct IceRinkCoinWork {
    /* 0x00 */ char unk00[0x34];
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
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
} IceRinkCoinWork;
extern Vec iceRinkRisk_HazardStartPos[];
extern s32 iceRinkRisk_HazardCreateNum;
s16 ModelRead2(s32, s32);
void MgPlayerHitFlagSet(omObjData *, s32, s32);
void MgModelVtxBufCopy(s16);
void iceRinkRisk_HazardMain(omObjData *);

// Create one hazard at its starting position.
void iceRinkRisk_HazardCreate(omObjData *obj) {
    IceRinkCoinWork *work;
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
    work->unk48 = 60.0f;
    work->unk34 = 50.0f;
    work->angle = (rand8() & 0xFF) * (360.0f / 255.0f);
    work->unk78 = 0;
    work->unk52 = 7;
    work->unk7C = 0;
    work->flags = 0;
    work->unk40 = 11.0f;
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
    IceRinkCoinWork *work = obj->data;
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
    if (work->unk40 > 25.0f) {
        work->unk40 = 25.0f;
    }
    x += sindf(angle) * work->unk40;
    z += cosdf(angle) * work->unk40;
    if (work->unk38 != 1000.0f) {
        y += work->unk38 * work->unk38 * (work->unk38 >= 0.0f ? -35.0f : 35.0f);
        work->unk38 += D_800EB72C_minigame;
        if (work->unk38 > D_800EB720_minigame) {
            work->unk38 = D_800EB720_minigame;
        }
        ground = iceRinkRisk_HazardMove(obj, x, y, z);
        if (y < ground) {
            do {
                y = ground;
                hit = 1;
            } while (0);
            // always true here, but the original has this test too
            if (hit) {
                work->unk38 = -work->unk38 * 0.7f;
                if (work->unk38 >= -0.4f) {
                    work->unk38 = 1000.0f;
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
    iceRinkRisk_HazardRoll[work->slot] += work->unk40 / 5.0f;
    iceRinkRisk_HazardRoll[work->slot] = HuAngleWrap(iceRinkRisk_HazardRoll[work->slot]);
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, iceRinkRisk_HazardRoll[work->slot], 0.0f);
}

typedef struct IceRinkPuckWork {
    /* 0x00 */ char unk00[0x48];
    /* 0x48 */ f32 unk48;
} IceRinkPuckWork;
void iceRinkRisk_HazardEdgeCheck(omObjData *, f32, f32, f32);
void iceRinkRisk_HazardWallCheck(omObjData *, f32 *);
f32 iceRinkRisk_HazardMoveApply(omObjData *, Vec *);

// Move one hazard: clamp to the floor, bounce it off the walls and draw it.
f32 iceRinkRisk_HazardMove(omObjData *obj, f32 x, f32 y, f32 z) {
    IceRinkPuckWork *work = obj->data;
    f32 v[4];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = work->unk48;
    iceRinkRisk_HazardEdgeCheck(obj, x, y, z);
    iceRinkRisk_HazardWallCheck(obj, v);
    return iceRinkRisk_HazardMoveApply(obj, (Vec *)v);
}

typedef struct IceRinkD14Work {
    /* 0x00 */ char unk00[0x34];
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
} IceRinkD14Work;
void iceRinkRisk_HazardModelUpdate(omObjData *obj, f32 x, f32 y, f32 z, f32 ground, s32 arg5);
f32 iceRinkRisk_FloorHeightGet(omObjData *obj, s32 unused, Vec *dir);

// Apply wall collision to a hazard.
f32 iceRinkRisk_HazardMoveApply(omObjData *obj, Vec *pos) {
    IceRinkD14Work *work = obj->data;
    f32 y = pos->y;
    Vec dir;
    f32 ground;
    f32 height;

    height = iceRinkRisk_FloorHeightGet(obj, (s32)pos, &dir);
    ground = height;
    if (height < y - work->unk34 || y + work->unk34 <= height) {
        if (work->unk38 == 1000.0f) {
            work->unk38 = 0.0f;
        }
        height = y;
    }
    iceRinkRisk_HazardModelUpdate(obj, pos->x, height, pos->z, ground, (s32)&dir);
    return height;
}

// Place the hazard's model and shadow.
void iceRinkRisk_HazardModelUpdate(omObjData *obj, f32 x, f32 y, f32 z, f32 ground, s32 arg5) {
    IceRinkF24Work *work = obj->data;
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
            *(s8 *)&work->unk53 = -1;
        }
        Hu3DModelPosSet(obj->model[1], x, ground + 5.0f, z);
        Hu3DModelScaleSet(obj->model[1], scale, 1.0f, scale);
        MgShadowConform(obj->model[1], arg5);
        Hu3DModelAttrChange(obj->model[1], 4, 0);
    }
}

// Height and normal of the rink floor.
f32 iceRinkRisk_FloorHeightGet(omObjData *obj, s32 unused, Vec *dir) {
    IceRinkF24Work *work = obj->data;
    IceRinkF24Player *player;
    f32 value;

    work->unk53 = 0;
    player = D_800EC1C0_minigame[0]->data;
    value = player->unk14;
    dir->x = 0.0f;
    dir->y = 1.0f;
    dir->z = 0.0f;
    return value;
}

// Handle a hazard reaching the edge.
void iceRinkRisk_HazardEdgeCheck(omObjData *obj, f32 x, f32 y, f32 z) {
    IceRinkBounceWork *work = obj->data;
    IceRinkBounceWork *other;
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
            dist = HuSqrtf(dx * dx + dy * dy + dz * dz) - 2.0f * work->size;
            if (dist < 0.0f) {
                still = work->speed == 0.0f; // unused, but gcc only hoists the 0.0f above out of the loop with it
                if (work->speed == 1000.0f) {
                    MgPlayerPushAdd(dx, dz, dist);
                }
                iceRinkRisk_HazardBounce(obj, dx, dz);
                if (D_801085B0_ice_rink_risk[work->slot].timer >= 16) {
                    D_801085B0_ice_rink_risk[work->slot].hitBy = other->slot;
                    D_801085B0_ice_rink_risk[work->slot].timer = 0;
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
    IceRinkD14Work *work = obj->data;
    omObjData *target;

    center[0] = pos[0];
    center[1] = work->unk34 / 2.0f + pos[1];
    center[2] = pos[2];
    center[3] = pos[3];
    D_800EB736_minigame = 0;
    target = D_800EC1C0_minigame[0];
    local[0] = world[0] = pos[0];
    local[1] = world[1] = work->unk34 / 2.0f + pos[1];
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
    IceRinkBounceWork *work;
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
        work->bounces += 1.0f;
    }
}

void HuVecNormalizeCheck(Vec *);

// Bounce a hazard and play its sound.
void iceRinkRisk_HazardBounce(omObjData *obj, f32 x, f32 z) {
    Vec normal;
    Vec dir;
    Vec out;
    f32 angle;
    f32 dot;
    IceRinkBounceWork *work = obj->data;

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
    work->bounces += 1.0f;
    D_801085B0_ice_rink_risk[work->slot].pos.x = x + obj->trans.x;
    D_801085B0_ice_rink_risk[work->slot].pos.y = obj->trans.y;
    D_801085B0_ice_rink_risk[work->slot].pos.z = z + obj->trans.z;
}
