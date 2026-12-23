#include "common.h"
#include "../ovl_81_name/ovl_81.h"
#include "opduel.h"

typedef struct OpDuelPart {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ f32 unk08;
    /* 0x0C */ char unk0C[0xC];
    /* 0x18 */ f32 unk18;
} OpDuelPart;
extern u32 D_80101200_shared_board[];
extern u8 D_80101960[];
void HuParticleFlagSet(s16, s32, s32);
OpDuelPart *Hu3DModelObjGroupGet(s16, char *);
void Hu3DMotionTrackOff(s16, s32, char *, s32, s32);
void MBDDlgWinExecQuiet(s16 arg0, s32 arg1);
void MBDDlgWinInsertCreateQuiet(s16 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6);
void MBDDlgWinPromptWaitQuiet(void);
void MBDVecDirGet(Vec *, Vec *, Vec *);
void MBDVecForwardSet(Vec *out);
Process *MBDVecTurnCreate(Vec *, Vec *, Vec *, s32);
Process *MBDPlayerPosMoveCreate(Vec *, Vec *, Vec *, s32);
s32 MBDObjMoveStepKeep(Object *, Vec *, f32);
void MBDStatusPosSet(s32, s16, s16);
void MBDCoinTakeCreateSound(s32, s32, s32);
void MBDStatusScaleSet(s32, f32, f32);
void MBDStatusPartnerPosSet(s32, s32, s16, s32);
void MBDStatusFlagSet(s32);
void MBDStatusBounceIn(s32);
void MBDPartnerSet(s32, s32, s32);

typedef struct OpSwirlParticle {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 riseAngle;
    /* 0x08 */ f32 height;
    /* 0x0C */ Vec pos;
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 radiusSpeed;
    /* 0x20 */ f32 radius;
    /* 0x24 */ f32 angleSpeed;
    /* 0x28 */ f32 yScale;
    /* 0x2C */ f32 xzScale;
} OpSwirlParticle; // size 0x30

typedef struct OpSwirlWork {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ u16 frame;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ f32 duration;
    /* 0x0C */ f32 totalAngle;
    /* 0x10 */ f32 maxRadius;
    /* 0x14 */ f32 riseSpeed;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ Vec center;
    /* 0x28 */ char unk28[0x30];
    /* 0x58 */ OpSwirlParticle *particles;
} OpSwirlWork;

void HuParticleSetup(s16, s32, s32, void (*)(s16));

// Set up the duel opening
void opduel_OvlMain(void) {
    GW_PLAYER *player;
    s32 i;
    s32 j;

    opduel_BoardNo = GwSystem.current_board_index;
    omInitObjMan(0x32, 0x14);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(2, 0xC8, 0xC8, 0xC8);
    opduel_BackInit();
    opduel_ModelInit();
    MBDModelShadowScaleBaseSet(700.0f);
    MBDModelScaleBaseSet(1.6f);
    HuWinInit();
    omAddPrcObj(opduel_SceneProc, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, opduel_ExitCheck);

    for (j = 0; j < 2; j++) {
        player = MBDGetPlayerStruct(j);
        player->stats.prize.gamblePrize = -1;
        player->stats.prize.duelNo = -1;
    }

    for (i = 1; i < 8; i++) {
        for (j = 0; j < opduel_MotionFileTbl[0]; j++) {
            opduel_MotionTbl[i][j + 1] = HuCharDataIdGet(i, opduel_MotionFileTbl[j + 1]);
        }
    }
    omSysObjInit();
}

// Create one swirl of particles
s16 opduel_CreateSwirl(s32 arg0, s32 arg1) {
    s16 model = ModelRead3(arg0, arg1);
    HmfData *hmf;
    OpSwirlWork *work;
    OpSwirlParticle *particle;
    f32 radius;
    f32 radiusSpeed;
    f32 angleSpeed;
    s16 i;

    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelObjAllAttrChange(model, 0x20000, 0x20000);
    Hu3DModelRemakeStatic(model);
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelDynamicFree(model);
    HuParticleSetup(model, -1, 0, opduel_UpdateSwirl);
    hmf = HmfModelData[model].hmf;
    work = (OpSwirlWork *)HmfModelData[model].unkBC;
    particle = work->particles;
    work->duration = 30.0f;
    work->totalAngle = 720.0f;
    work->maxRadius = 80.0f;
    work->riseSpeed = 5.0f;
    radius = work->maxRadius / 10.0f;
    radiusSpeed = (work->maxRadius - radius) / work->duration;
    angleSpeed = work->totalAngle / work->duration;
    for (i = 0; i < hmf->unk1A; i++, particle++) {
        particle->angle = particle->pos.x = particle->pos.y = particle->pos.z = 0.0f;
        particle->radius = radius;
        particle->radiusSpeed = radiusSpeed;
        particle->angleSpeed = angleSpeed;
        particle->height = particle->xzScale = particle->yScale = 0.0f;
        particle->riseAngle = 180.0f;
    }
    return model;
}

// Restarts one finished particle around a point. Returns 0 if all are in use.
// A particle is alive while riseAngle, which runs from 0 to 180, is below 180.
s32 opduel_SpawnSwirlParticle(s16 model, f32 x, f32 y, f32 z) {
    HmfData *hmf = HmfModelData[model].hmf;
    OpSwirlWork *work = (OpSwirlWork *)HmfModelData[model].unkBC;
    OpSwirlParticle *particle = work->particles;
    f32 pitch;
    s16 i;

    work->center.x = x;
    work->center.y = y;
    work->center.z = z;
    for (i = 0; i < hmf->unk1A; i++, particle++) {
        if (particle->riseAngle >= 180.0f) {
            particle->angle = MBDRand(360.0f);
            particle->radius = work->maxRadius / 10.0f;
            pitch = MBDRand(150.0f);
            pitch -= 75.0f;
            if (pitch < 0.0f) {
                pitch += 360.0f;
            }
            particle->yScale = sindf(pitch);
            particle->xzScale = cosdf(pitch);
            particle->height = 0;
            particle->riseAngle = 0.0f;
            return 1;
        }
    }
    return 0;
}

// Moves the live particles outward along their circles.
void opduel_UpdateSwirl(s16 model) {
    HmfData *hmf = HmfModelData[model].hmf;
    OpSwirlWork *work = (OpSwirlWork *)HmfModelData[model].unkBC;
    OpSwirlParticle *particle = work->particles;
    s16 i = 0;
    s16 count = hmf->unk1A;
    f32 r;

    for (; i < count; i++, particle++) {
        if (particle->riseAngle < 180.0f) {
            particle->angle += particle->angleSpeed;
            if (particle->angle < 0.0f) {
                particle->angle += 360.0f;
            } else if (particle->angle >= 360.0f) {
                particle->angle -= 360.0f;
            }
            particle->radius += particle->radiusSpeed;
            r = particle->radius * particle->xzScale;
            particle->pos.x = r * sindf(particle->angle) + work->center.x;
            particle->pos.z = r * cosdf(particle->angle) + work->center.z;
            particle->pos.y = particle->radius * particle->yScale + work->center.y;
            particle->riseAngle += work->riseSpeed;
            if (particle->riseAngle > 180.0f) {
                particle->riseAngle = 180.0f;
            }
            particle->height = sindf(particle->riseAngle) * work->riseSpeed;
        }
    }
    work->frame++;
}

// Swaps two players' GW_PLAYER structs.
void opduel_SwapPlayers(s32 noA, s32 noB) {
    GW_PLAYER *playerA;
    GW_PLAYER *playerB;
    void *buffer;

    playerA = MBDGetPlayerStruct(noA);
    playerB = MBDGetPlayerStruct(noB);
    buffer = HuMemMemoryAllocPerm(0x38U);
    bcopy(playerA, buffer, 0x38);
    bcopy(playerB, playerA, 0x38);
    bcopy(buffer, playerB, 0x38);
    HuMemMemoryFreePerm(buffer);
}

// Once the wipe is done, free everything and go on
void opduel_ExitWait(omObjData *obj) {
    s32 i;

    if (WipeStatGet() == 0) {
        if (opduel_Sparkle != -1) {
            HuParticleEmitterKill(opduel_Sparkle);
            opduel_Sparkle = -1;
        }
        if (opduel_HostModel != NULL) {
            MBDModelKill(opduel_HostModel);
            opduel_HostModel = NULL;
        }
        if (opduel_ShadowModel != NULL) {
            MBDModelKill(opduel_ShadowModel);
            opduel_ShadowModel = NULL;
        }
        if (opduel_FloatObj != NULL) {
            omDelObj(opduel_FloatObj);
            opduel_FloatObj = NULL;
        }
        if (opduel_MainProcess != NULL) {
            omDelPrcObj(opduel_MainProcess);
            opduel_MainProcess = NULL;
        }
        if (opduel_LogoSprSet != NULL) {
            MBDSprSetKill(opduel_LogoSprSet);
            opduel_LogoSprSet = NULL;
        }
        if (opduel_NameSprSet != NULL) {
            MBDSprSetKill(opduel_NameSprSet);
            opduel_NameSprSet = NULL;
        }
        for (i = 0; i < 2; i++) {
            MBDModelDispOff(opduel_Players[i]->player_obj);
        }
        omDelObj(obj);
    }
}

void HuSndSeFadeOutAll(s32);

// Skip the opening when a human player presses Start
void opduel_SkipCheck(omObjData *obj) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (!(GwPlayer[i].stat & 1) && (D_800C9520_main[GwPlayer[i].pad] & 0x1000)) {
            break;
        }
    }
    if (i != 2) {
        opduel_SkipF = 1;
        WipeColorSet(0xFF, 0xFF, 0xFF);
        WipeCreateOut(0xB, 0x10);
        HuAudSeqFadeOut(0x20);
        HuSndSeFadeOutAll(0x20);
        obj->func = opduel_ExitWait;
    }
}

// Bob the floating model and the players on it
void opduel_FloatUpdate(omObjData *obj) {
    s32 i;

    opduel_HostModel->coords.y = sindf(obj->rot.x) * 5.0f + obj->rot.z;
    for (i = 0; i < 2; i++) {
        opduel_Players[i]->player_obj->coords.y = opduel_HostModel->coords.y;
    }
    obj->rot.x += obj->rot.y;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
}

// Show the board logo and name
void opduel_TitleShow(void) {
    OpDuelFiles logos = opduel_LogoFiles;
    OpDuelFiles names = opduel_NameFiles;
    void *data;
    f32 scale;
    f32 angle;

    HuPrcSleep(10);
    opduel_LogoSprSet = MBDSprSetCreate(1, 0);
    data = DataRead(logos.file[opduel_BoardNo]);
    opduel_LogoSprSet->unk_0C[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(opduel_LogoSprSet->unk_0A, 0, opduel_LogoSprSet->unk_0C[0], 0);
    HuSprPriSet(opduel_LogoSprSet->unk_0A, 0, 10);
    HuSprAttrSet(opduel_LogoSprSet->unk_0A, 0, 0);
    HuSprPosSet(opduel_LogoSprSet->unk_0A, 0, 160, 100);
    HuSprScaleSet(opduel_LogoSprSet->unk_0A, 0, 0.0f, 0.0f);
    scale = 0.5f;
    for (angle = 0.0f; angle <= 720.0f; angle += 45.0f) {
        HuSprScaleSet(opduel_LogoSprSet->unk_0A, 0, sindf(angle) * scale + 1.0f, sindf(angle) * scale + 1.0f);
        scale -= 0.03125f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    HuSprScaleSet(opduel_LogoSprSet->unk_0A, 0, 1.0f, 1.0f);
    opduel_NameSprSet = MBDSprSetCreate(1, 0);
    data = DataRead(names.file[opduel_BoardNo]);
    opduel_NameSprSet->unk_0C[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(opduel_NameSprSet->unk_0A, 0, opduel_NameSprSet->unk_0C[0], 0);
    HuSprPriSet(opduel_NameSprSet->unk_0A, 0, 9);
    HuSprAttrSet(opduel_NameSprSet->unk_0A, 0, 0);
    HuSprPosSet(opduel_NameSprSet->unk_0A, 0, 160, 130);
    HuPrcSleep(75);
    MBDSprSetKill(opduel_NameSprSet);
    MBDSprSetKill(opduel_LogoSprSet);
    opduel_NameSprSet = NULL;
    opduel_LogoSprSet = NULL;
}

void MBDPlayerModelCreate(s16 playerNo, u32 *arg1, s32 arg2);

// Play the opening scene
void opduel_MainProc(void) {
    s32 i;
    f32 shadowScale;
    f32 scale;

    for (i = 0; i < 2; i++) {
        opduel_Players[i] = MBDGetPlayerStruct(i);
        MBDPlayerModelCreate(i, opduel_MotionTbl[GwPlayer[i].chr], 2);
        HuVecCopy3F(&opduel_Players[i]->player_obj->coords, &opduel_PlayerPos[i]);
        MBDModelTempAllocFree(opduel_Players[i]->player_obj);
        opduel_Players[i]->stat |= 4;
    }
    opduel_HostModel = MBDModelFileCreate(0x1301FF, -1, 1.0f, 0.0f, NULL);
    HuVecCopyXYZ(&opduel_HostModel->scale, 0.625f, 0.625f, 0.625f);
    opduel_ShadowModel = MBDModelFileCreate(0x1301FD, -1, 1.0f, 0.0f, NULL);
    HuVecCopy3F(&opduel_HostModel->coords, &opduel_StagePos);
    HuVecCopy3F(&opduel_ShadowModel->coords, &opduel_StagePos);
    opduel_ShadowModel->coords.y = 0.0f;
    HuVecCopyXYZ(&opduel_ShadowModel->scale, opduel_ShadowModel->coords.y, opduel_ShadowModel->coords.y, opduel_ShadowModel->coords.y);
    opduel_Sparkle = HuParticleEmitterCreate(0xB0004, 0x6A9);
    HuParticleEmitterParamSet(opduel_Sparkle, 2.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(opduel_Sparkle, 40.0f);
    HuParticleFlagSet(opduel_Sparkle, 1, 0);
    WipeCreateIn(2, 0x10);
    HuPrcSleep(17);
    opduel_SkipObj = omAddObj(0x1000, 0, 0, -1, opduel_SkipCheck);
    HuAudSeqPlay(0x6E);
    opduel_TitleShow();
    HuPrcSleep(15);
    HuAudFXPlay(0x2ED);
    while (opduel_HostModel->coords.y >= 10.0f) {
        opduel_HostModel->coords.y -= 3.0f;
        for (i = 0; i < 2; i++) {
            opduel_Players[i]->player_obj->coords.y -= 3.0f;
        }
        {
            Vec *sc = &opduel_ShadowModel->scale;
            shadowScale = 0.625f - opduel_HostModel->coords.y * 0.625f / 250.0f;
            HuVecCopyXYZ(sc, shadowScale, shadowScale, shadowScale);
        }
        HuPrcVSleep();
    }
    opduel_FloatObj = omAddObj(0x1000, 0, 0, -1, opduel_FloatUpdate);
    opduel_FloatObj->rot.x = 180.0f;
    opduel_FloatObj->rot.y = 5.0f;
    opduel_FloatObj->rot.z = opduel_HostModel->coords.y;
    HuPrcSleep(30);
    HuParticleEmitterPosSet(opduel_Sparkle, opduel_HostModel->coords.x, opduel_HostModel->coords.y + 40.0f, opduel_HostModel->coords.z);
    HuParticleFlagSet(opduel_Sparkle, 0, 1);
    HuAudFXPlay(0x2E4);
    HuPrcSleep(30);
    for (scale = 1.0f; scale >= 0.0f; scale -= 0.1f) {
        for (i = 0; i < 2; i++) {
            HuVecCopyXYZ(&opduel_Players[i]->player_obj->scale, scale, 1.0f, scale);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        MBDModelDispOff(opduel_Players[i]->player_obj);
    }
    HuParticleFlagSet(opduel_Sparkle, 1, 0);
    HuPrcSleep(20);
    if (opduel_SkipF) {
        HuPrcSleep(-1);
    } else {
        omDelObj(opduel_SkipObj);
        opduel_SkipObj = NULL;
    }
    for (i = 0, scale = 1.0f; scale < 10.0f; i++) {
        HuVecCopyXYZ(&opduel_HostModel->scale, scale, scale, scale);
        HuPrcVSleep();
        if (i == 5) {
            WipeColorSet(0xFF, 0xFF, 0xFF);
            WipeCreateOut(0xB, 0x10);
        }
        scale += 0.5f;
    }
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    HuParticleEmitterKill(opduel_Sparkle);
    opduel_Sparkle = -1;
    MBDModelKill(opduel_HostModel);
    opduel_HostModel = NULL;
    MBDModelKill(opduel_ShadowModel);
    opduel_ShadowModel = NULL;
    omDelObj(opduel_FloatObj);
    opduel_FloatObj = NULL;
    omDelPrcObj(NULL);
}

// Bob the Millennium Star up and down
void opduel_HostMove(omObjData *obj) {
    opduel_HostModel->velocity.x = obj->trans.y - sindf(obj->rot.y) * 10.0f;
    obj->rot.y += 5.0f;
}

// The players arrive on the board and the Millennium Star decides the order. It picks player 0
// or 1 at random before spinning; the spin only differs in how it gets there: a straight stop, a
// stop facing the other player that then flips over, or (once at most) stopping in between and
// spinning again. If player 1 is picked, the two walk into each other's places and swap, so the
// first player is always index 0. Then each player chooses where their partner stands (CPU
// Donkey Kong takes the back, Peach half the time, Mario 1 in 5, the others the front).
void opduel_BoardScene(void) {
    Vec dirs[2];
    OpDuelFiles bgFiles;
    s16 swirl[2];
    OpDuelFiles boardMes;
    s32 i;
    s32 j;
    s32 picked;
    s32 respunF;
    f32 angle;
    f32 speed;
    f32 baseVal;
    s16 model;
    OpDuelPart *facePart;
    s32 helpWinA;
    s32 helpWinB;

    bgFiles = opduel_BackFiles;
    MBDBackKill();
    MBDBackLoad(bgFiles.file[GwSystem.current_board_index]);
    MBDCameraRangeSet(1000.0f, 10000.0f);
    opduel_HostModel = MBDModelCreate(0x3B, &opduel_HostMotionFiles);
    HuAuraCreateDefault(opduel_HostModel->omObj1->model[0]);
    HuVecCopy3F(&opduel_HostModel->coords, &opduel_HostPos);
    opduel_HostModel->velocity.x = 900.0f;
    opduel_Sparkle = HuParticleEmitterCreate(0xB0004, 0x6A9);
    HuParticleEmitterParamSet(opduel_Sparkle, 15.0f, 20.0f, 8.0f);
    HuParticleEmitterWidthSet(opduel_Sparkle, 200.0f);
    HuParticleFlagSet(opduel_Sparkle, 1, 0);
    for (i = 0; i < 2; i++) {
        HuVecCopy3F(&opduel_Players[i]->player_obj->coords, &opduel_BoardPos[i]);
        swirl[i] = opduel_CreateSwirl(0xB0004, 0x689);
    }
    WipeColorSet(0xFF, 0xFF, 0xFF);
    WipeCreateIn(0xB, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuAudFXPlay(0x2DB);
    for (j = 0; j < 20; j++) {
        for (i = 0; i < 2; i++) {
            opduel_SpawnSwirlParticle(swirl[i], opduel_Players[i]->player_obj->coords.x, opduel_Players[i]->player_obj->coords.y + 50.0f, opduel_Players[i]->player_obj->coords.z);
            if (j == 0) {
                MBDPlayerVibrate(i, 1);
            }
        }
        HuPrcVSleep();
    }
    for (angle = 0.0f; angle <= 1.0f; angle += 0.1f) {
        for (i = 0; i < 2; i++) {
            MBDModelDispOn(opduel_Players[i]->player_obj);
            HuVecCopyXYZ(&opduel_Players[i]->player_obj->scale, angle, 1.0f, angle);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        HuVecCopyXYZ(&opduel_Players[i]->player_obj->scale, 1.0f, 1.0f, 1.0f);
    }
    HuAudFXPlay(0x2DD);
    HuParticleFlagSet(opduel_Sparkle, 0, 1);
    angle = 0.0f;
    speed = 500.0f;
    j = 0;
    while (opduel_HostModel->velocity.x >= 300.0f) {
        opduel_HostModel->coords.x = sindf(angle) * speed;
        opduel_HostModel->coords.z = cosdf(angle) * speed + opduel_HostPos.z;
        opduel_HostModel->velocity.x -= 5.0f;
        angle += 6.0;
        speed -= 4.1666665f;
        if (speed < 0.0f) {
            speed = 0.0f;
        }
        j++;
        HuParticleEmitterPosSet(opduel_Sparkle, opduel_HostModel->coords.x, opduel_HostModel->velocity.x - 50.0f, opduel_HostModel->coords.z);
        if (j == 40) {
            for (i = 0; i < 2; i++) {
                MBDVecDirGet(&opduel_Players[i]->player_obj->coords, &opduel_PlayerDirTarget[i], &opduel_Players[i]->player_obj->rot);
                MBDPlayerPosMoveCreate(&opduel_Players[i]->player_obj->coords, &opduel_PlayerDirTarget[i], &opduel_Players[i]->player_obj->coords, 20);
                MBDMotionSet(opduel_Players[i]->player_obj, 2, 2);
            }
        }
        if (j == 60) {
            for (i = 0; i < 2; i++) {
                MBDVecDirGet(&opduel_Players[i]->player_obj->coords, &opduel_HostPos, &dirs[i]);
                MBDVecTurnCreate(&opduel_Players[i]->player_obj->rot, &dirs[i], &opduel_Players[i]->player_obj->rot, 10);
                MBDMotionShiftSet(opduel_Players[i]->player_obj, -1, 0, 5, 2);
            }
        }
        HuPrcVSleep();
    }
    omAddObj(0x1000, 0, 0, -1, opduel_HostMove)->trans.y = opduel_HostModel->velocity.x;
    HuParticleFlagSet(opduel_Sparkle, 1, 0);
    for (i = 0; i < 2; i++) {
        HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&opduel_Players[i]->player_obj->coords, &opduel_PlayerTurnDir[i], &opduel_Players[i]->player_obj->coords, 20));
        MBDMotionSet(opduel_Players[i]->player_obj, 2, 2);
    }
    HuPrcChildWait();
    for (i = 0; i < 2; i++) {
        MBDMotionShiftSet(opduel_Players[i]->player_obj, -1, 0, 5, 2);
    }
    HuAudSeqPlay(0xD);
    HuAudFXPlay(0x159);
    boardMes = opduel_NameFilesB;
    MBDMotionSet(opduel_HostModel, 0, 2);
    MBDDlgWinInsertCreateQuiet(-1, 0x2700, boardMes.file[opduel_BoardNo], 0, 0, 0, 0);
    MBDDlgWinPromptWaitQuiet();
    MBDDlgWinPromptWaitQuiet();
    MBDDlgWinClose();
    MBDDlgWinKill();
    MBDMotionSet(opduel_HostModel, -1, 2);
    HuParticleFlagSet(opduel_Sparkle, 0, 1);
    for (angle = 0.0f; angle <= 360.0f; angle += 20.0f) {
        opduel_HostModel->rot.x = sindf(angle);
        opduel_HostModel->rot.z = cosdf(angle);
        HuPrcVSleep();
    }
    HuParticleFlagSet(opduel_Sparkle, 1, 0);
    MBDVecForwardSet(&dirs[0]);
    MBDVecTurnCreate(&opduel_Players[0]->player_obj->rot, &dirs[0], &opduel_Players[0]->player_obj->rot, 10);
    MBDMotionSet(opduel_HostModel, 0, 2);
    MBDDlgWinInsertCreateQuiet(-1, 0x2707, D_80101200_shared_board[GwPlayer[0].chr], 0, 0, 0, 0);
    MBDDlgWinClose();
    MBDDlgWinKill();
    MBDMotionSet(opduel_HostModel, -1, 2);
    MBDVecDirGet(&opduel_Players[0]->player_obj->coords, &opduel_HostModel->coords, &dirs[0]);
    MBDVecTurnCreate(&opduel_Players[0]->player_obj->rot, &dirs[0], &opduel_Players[0]->player_obj->rot, 10);
    HuPrcSleep(10);
    HuParticleFlagSet(opduel_Sparkle, 0, 1);
    for (angle = 0.0f; angle <= 180.0f; angle += 20.0f) {
        opduel_HostModel->rot.x = sindf(angle);
        opduel_HostModel->rot.z = cosdf(angle);
        HuPrcVSleep();
    }
    HuParticleFlagSet(opduel_Sparkle, 1, 0);
    MBDVecForwardSet(&dirs[1]);
    MBDVecTurnCreate(&opduel_Players[1]->player_obj->rot, &dirs[1], &opduel_Players[1]->player_obj->rot, 10);
    MBDMotionSet(opduel_HostModel, 0, 2);
    MBDDlgWinInsertCreateQuiet(-1, 0x2708, D_80101200_shared_board[GwPlayer[1].chr], 0, 0, 0, 0);
    MBDDlgWinClose();
    MBDDlgWinKill();
    MBDMotionSet(opduel_HostModel, -1, 2);
    MBDVecDirGet(&opduel_Players[1]->player_obj->coords, &opduel_HostModel->coords, &dirs[1]);
    MBDVecTurnCreate(&opduel_Players[1]->player_obj->rot, &dirs[1], &opduel_Players[1]->player_obj->rot, 10);
    HuPrcSleep(10);
    HuParticleFlagSet(opduel_Sparkle, 0, 1);
    for (; angle <= 360.0f; angle += 30.0f) {
        opduel_HostModel->rot.x = sindf(angle);
        opduel_HostModel->rot.z = cosdf(angle);
        HuPrcVSleep();
    }
    respunF = 0;
    opduel_HostModel->rot.x = sindf(0.0f);
    opduel_HostModel->rot.z = cosdf(0.0f);
    HuParticleFlagSet(opduel_Sparkle, 1, 0);
    MBDMotionSet(opduel_HostModel, 0, 2);
    MBDDlgWinExecQuiet(-1, 0x2709);
    MBDMotionSet(opduel_HostModel, -1, 2);
    picked = MBDRand(2.0f);
spin:
    HuAudFXPlay(0x2DE);
    HuParticleFlagSet(opduel_Sparkle, 0, 1);
    for (speed = 0.0f; speed <= 30.0f; speed += 1.0f) {
        angle += speed;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        opduel_HostModel->rot.x = sindf(angle);
        opduel_HostModel->rot.z = cosdf(angle);
        HuPrcVSleep();
    }
    for (speed = 30.0f, i = 0; i < 30; i++) {
        angle += speed;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        opduel_HostModel->rot.x = sindf(angle);
        opduel_HostModel->rot.z = cosdf(angle);
        HuPrcVSleep();
    }
    switch (MBDRand(20.0f)) {
        case 0:
            if (respunF == 0) {
                respunF = 1;
                while (!(angle >= 160.0f && angle <= 200.0f)) {
                    angle += speed;
                    if (angle > 360.0f) {
                        angle -= 360.0f;
                    }
                    opduel_HostModel->rot.x = sindf(angle);
                    opduel_HostModel->rot.z = cosdf(angle);
                    HuPrcVSleep();
                }
                for (speed = 30.0f; speed >= 0.0f; speed -= 1.0f) {
                    angle += speed;
                    if (angle > 360.0f) {
                        angle -= 360.0f;
                    }
                    opduel_HostModel->rot.x = sindf(angle);
                    opduel_HostModel->rot.z = cosdf(angle);
                    HuPrcVSleep();
                }
                HuParticleFlagSet(opduel_Sparkle, 1, 0);
                HuPrcSleep(30);
                MBDMotionSet(opduel_HostModel, 0, 2);
                MBDDlgWinExecQuiet(-1, 0x270A);
                MBDMotionSet(opduel_HostModel, -1, 2);
                goto spin;
            }
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            while (TRUE) {
                angle += speed;
                if (angle > 360.0f) {
                    angle -= 360.0f;
                }
                opduel_HostModel->rot.x = sindf(angle);
                opduel_HostModel->rot.z = cosdf(angle);
                HuPrcVSleep();
                if (picked != 0) {
                    if (angle >= 250.0f && angle <= 290.0f) {
                        break;
                    }
                } else {
                    if (angle >= 70.0f && angle <= 110.0f) {
                        break;
                    }
                }
            }
            for (speed = 30.0f; speed > 3.0f; speed -= 1.0f) {
                angle += speed;
                if (angle > 360.0f) {
                    angle -= 360.0f;
                }
                opduel_HostModel->rot.x = sindf(angle);
                opduel_HostModel->rot.z = cosdf(angle);
                HuPrcVSleep();
            }
            HuParticleFlagSet(opduel_Sparkle, 1, 0);
            HuPrcSleep(20);
            HuParticleFlagSet(opduel_Sparkle, 0, 1);
            for (speed = -25.0f, i = 0; i < 6; i++) {
                angle += speed;
                if (angle > 360.0f) {
                    angle -= 360.0f;
                }
                opduel_HostModel->rot.x = sindf(angle);
                opduel_HostModel->rot.z = cosdf(angle);
                HuPrcVSleep();
            }
            if (picked == 0) {
                angle = 0.0f;
            } else {
                angle = 180.0f;
            }
            opduel_HostModel->rot.x = sindf(angle);
            opduel_HostModel->rot.z = cosdf(angle);
            for (i = 0; i < 30; i++) {
                angle += 90.0f;
                if (angle > 360.0f) {
                    angle -= 360.0f;
                }
                opduel_HostModel->rot.x = sindf(angle) / (i + 10.0f);
                HuPrcVSleep();
            }
            break;
        default:
            while (TRUE) {
                angle += speed;
                if (angle > 360.0f) {
                    angle -= 360.0f;
                }
                opduel_HostModel->rot.x = sindf(angle);
                opduel_HostModel->rot.z = cosdf(angle);
                HuPrcVSleep();
                if (picked == 0) {
                    if (angle >= 250.0f && angle <= 290.0f) {
                        break;
                    }
                } else {
                    if (angle >= 70.0f && angle <= 110.0f) {
                        break;
                    }
                }
            }
            for (speed = 30.0f; speed > 3.0f; speed -= 1.04f) {
                angle += speed;
                if (angle > 360.0f) {
                    angle -= 360.0f;
                }
                opduel_HostModel->rot.x = sindf(angle);
                opduel_HostModel->rot.z = cosdf(angle);
                HuPrcVSleep();
            }
            if (picked == 0) {
                angle = 0.0f;
            } else {
                angle = 180.0f;
            }
            opduel_HostModel->rot.x = sindf(angle);
            opduel_HostModel->rot.z = cosdf(angle);
            break;
    }
    HuParticleFlagSet(opduel_Sparkle, 1, 0);
    MBDPlayerVibrate(picked, 2);
    HuPrcSleep(20);
    MBDMotionSet(opduel_HostModel, 0, 2);
    MBDDlgWinExecQuiet(-1, 0x270B);
    MBDMotionSet(opduel_HostModel, -1, 2);
    if (picked == 0) {
        MBDMotionSet(opduel_HostModel, 0, 2);
        MBDDlgWinInsertCreateQuiet(-1, 0x270C, D_80101200_shared_board[GwPlayer[0].chr], 0, 0, 0, 0);
        MBDDlgWinClose();
        MBDDlgWinKill();
        MBDMotionSet(opduel_HostModel, -1, 2);
    } else {
        MBDMotionSet(opduel_HostModel, 0, 2);
        MBDDlgWinInsertCreateQuiet(-1, 0x270C, D_80101200_shared_board[GwPlayer[1].chr], 0, 0, 0, 0);
        MBDDlgWinClose();
        MBDDlgWinKill();
        MBDMotionSet(opduel_HostModel, -1, 2);
        MBDVecDirGet(&opduel_Players[0]->player_obj->coords, &opduel_Players[1]->player_obj->coords, &opduel_Players[0]->player_obj->rot);
        MBDVecDirGet(&opduel_Players[1]->player_obj->coords, &opduel_Players[0]->player_obj->coords, &opduel_Players[1]->player_obj->rot);
        MBDMotionSet(opduel_Players[0]->player_obj, 2, 2);
        MBDMotionSet(opduel_Players[1]->player_obj, 2, 2);
        while (TRUE) {
            picked = MBDObjMoveStepKeep(opduel_Players[0]->player_obj, &opduel_PlayerMoveTarget[0], 10.0f);
            if (MBDObjMoveStepKeep(opduel_Players[1]->player_obj, &opduel_PlayerMoveTarget[1], 10.0f) != 0 && picked != 0) {
                break;
            }
            HuPrcVSleep();
        }
        while (TRUE) {
            picked = MBDObjMoveStepKeep(opduel_Players[0]->player_obj, &opduel_PlayerTurnDir[1], 10.0f);
            if (MBDObjMoveStepKeep(opduel_Players[1]->player_obj, &opduel_PlayerTurnDir[0], 10.0f) != 0 && picked != 0) {
                break;
            }
            HuPrcVSleep();
        }
        opduel_SwapPlayers(0, 1);
        MBDVecDirGet(&opduel_Players[1]->player_obj->coords, &opduel_HostModel->coords, &dirs[1]);
        MBDVecTurnCreate(&opduel_Players[1]->player_obj->rot, &dirs[1], &opduel_Players[1]->player_obj->rot, 5);
        MBDMotionSet(opduel_Players[0]->player_obj, 0, 2);
        MBDMotionSet(opduel_Players[1]->player_obj, 0, 2);
    }
    MBDVecForwardSet(&opduel_Players[0]->player_obj->rot);
    MBDMotionSet(opduel_Players[0]->player_obj, 3, 0);
    CharFXPlayPlayer(0x274, 0);
    MBDStatusInit();
    {
        s16 pos[] = { 30, 40, 194, 40 };

        MBDStatusPosSet(0, pos[0], pos[1]);
        MBDStatusPosSet(1, pos[2], pos[3]);
    }
    MBDStatusScaleSet(0, 0.0f, 0.0f);
    MBDStatusScaleSet(1, 0.0f, 0.0f);
    opduel_StatusShownF = 1;
    MBDStatusBounceIn(0);
    MBDPlayerVibrate(0, 3);
    MBDModelMotionWait(opduel_Players[0]->player_obj);
    HuPrcSleep(10);
    MBDMotionSet(opduel_Players[0]->player_obj, 0, 2);
    MBDMotionSet(opduel_HostModel, 0, 2);
    MBDDlgWinInsertCreateQuiet(-1, 0x270D, D_80101200_shared_board[GwPlayer[1].chr], 0, 0, 0, 0);
    MBDDlgWinClose();
    MBDDlgWinKill();
    MBDMotionSet(opduel_HostModel, -1, 2);
    MBDVecForwardSet(&opduel_Players[1]->player_obj->rot);
    MBDMotionSet(opduel_Players[1]->player_obj, 3, 0);
    CharFXPlayPlayer(0x274, 1);
    MBDStatusBounceIn(1);
    MBDPlayerVibrate(1, 3);
    MBDModelMotionWait(opduel_Players[1]->player_obj);
    HuPrcSleep(10);
    MBDMotionSet(opduel_Players[1]->player_obj, 0, 2);
    if (picked != 0) {
        HuParticleFlagSet(opduel_Sparkle, 0, 1);
        MBDVecForwardSet(&dirs[0]);
        MBDVecTurnCreate(&opduel_HostModel->rot, &dirs[0], &opduel_HostModel->rot, 5);
        HuPrcSleep(6);
        HuParticleFlagSet(opduel_Sparkle, 1, 0);
    }
    MBDMotionSet(opduel_HostModel, 0, 2);
    MBDDlgWinExecQuiet(-1, 0x270E);
    MBDMotionSet(opduel_HostModel, -1, 2);
    model = opduel_HostModel->omObj1->model[0];
    // Move the Millennium Star's left eyebrow, then shake its mustache.
    Hu3DMotionTrackOff(model, HmfModelData[model].unk02, "l_mayu", 0x4C, 0x47);
    facePart = Hu3DModelObjGroupGet(opduel_HostModel->omObj1->model[0], "l_mayu");
    for (i = 0; i < 30; i += 2) {
        facePart->unk18 = i;
        HuPrcVSleep();
    }
    HuParticleFlagSet(opduel_Sparkle, 0, 1);
    HuAudFXPlay(0x174);
    model = opduel_HostModel->omObj1->model[0];
    Hu3DMotionTrackOff(model, HmfModelData[model].unk02, "hige", 0x17, 0x46);
    facePart = Hu3DModelObjGroupGet(opduel_HostModel->omObj1->model[0], "hige");
    baseVal = facePart->unk08;
    for (i = 0; i < 30; i += 2) {
        facePart->unk08 = sindf(i * 45) * 10.0f + baseVal;
        HuPrcVSleep();
    }
    facePart->unk08 = baseVal;
    HuParticleFlagSet(opduel_Sparkle, 1, 0);
    {
        s32 ids[] = { 0x25, 0x0C, 0x09, 0x0A, 0x26, 0x0B, 0x2C, 0x24 };
        s32 fx[] = { 0x25A, 0x25B, 0x298, 0x257, 0x256, 0x25D, 0x2A4, 0x2A3 };

        for (i = 0; i < 2; i++) {
            opduel_PartnerModels[i] = MBDModelCreate(ids[GwPlayer[i].chr], opduel_PartnerMotionTbl[GwPlayer[i].chr]);
            HuVecCopy3F(&opduel_PartnerModels[i]->coords, &opduel_PartnerPos[i]);
            HuAudFXPlay(fx[GwPlayer[i].chr]);
        }
    }
    MBDMotionSet(opduel_PartnerModels[0], 0, 2);
    MBDMotionSet(opduel_PartnerModels[1], 0, 2);
    while (TRUE) {
        picked = MBDObjMoveStepKeep(opduel_PartnerModels[0], &opduel_PartnerTarget[0], 20.0f);
        if (MBDObjMoveStepKeep(opduel_PartnerModels[1], &opduel_PartnerTarget[1], 20.0f) != 0 && picked != 0) {
            break;
        }
        HuPrcVSleep();
    }
    MBDVecForwardSet(&dirs[0]);
    MBDVecForwardSet(&dirs[1]);
    MBDVecTurnCreate(&opduel_PartnerModels[0]->rot, &dirs[0], &opduel_PartnerModels[0]->rot, 10);
    MBDVecTurnCreate(&opduel_PartnerModels[1]->rot, &dirs[1], &opduel_PartnerModels[1]->rot, 10);
    HuPrcSleep(10);
    MBDMotionSet(opduel_PartnerModels[0], -1, 2);
    MBDMotionSet(opduel_PartnerModels[1], -1, 2);
    MBDVecDirGet(&opduel_Players[0]->player_obj->coords, &opduel_Players[1]->player_obj->coords, &dirs[0]);
    MBDVecDirGet(&opduel_Players[1]->player_obj->coords, &opduel_Players[0]->player_obj->coords, &dirs[1]);
    MBDVecTurnCreate(&opduel_Players[0]->player_obj->rot, &dirs[0], &opduel_Players[0]->player_obj->rot, 5);
    MBDVecTurnCreate(&opduel_Players[1]->player_obj->rot, &dirs[1], &opduel_Players[1]->player_obj->rot, 5);
    MBDMotionShiftSet(opduel_HostModel, 0, 0, 5, 2);
    MBDDlgWinExecQuiet(-1, 0x270F);
    MBDMotionShiftSet(opduel_HostModel, -1, 0, 5, 2);
    {
        s32 choice[2];

        choice[0] = 0;
        choice[1] = 0;
        helpWinA = MBDHelpWinPosCreate(0x14, 0xAE, 1);
        helpWinB = MBDHelpWinPosCreate(0x15, 0xBC, 1);
        while (choice[0] == 0 || choice[1] == 0) {
            for (i = 0; i < 2; i++) {
                if (choice[i] != 0) {
                    continue;
                }
                if (MBDPlayerComCheck(i) == 0) {
                    if (D_800C9520_main[GwPlayer[i].pad] & 0x8000) {
                        choice[i] = 1;
                    } else if (D_800C9520_main[GwPlayer[i].pad] & 0x4000) {
                        choice[i] = 2;
                    }
                } else {
                    choice[i] = 1;
                    switch (GwPlayer[i].chr) {
                        case 5:
                            choice[i] = 2;
                            break;
                        case 2:
                            if (MBDRand(100.0f) < 50) {
                                choice[i] = 2;
                            }
                            break;
                        case 0:
                            if (MBDRand(100.0f) < 20) {
                                choice[i] = 2;
                            }
                            break;
                    }
                }
            }
            HuPrcVSleep();
        }
        MgPlayerIndexGet(helpWinA);
        MgPlayerIndexGet(helpWinB);
        MBDMotionSet(opduel_PartnerModels[0], 0, 2);
        MBDMotionSet(opduel_PartnerModels[1], 0, 2);
        MBDVecDirGet(&opduel_PartnerModels[0]->coords, &opduel_ChoiceTarget[(choice[0] - 1) * 2], &opduel_PartnerModels[0]->rot);
        MBDVecDirGet(&opduel_PartnerModels[1]->coords, &opduel_ChoiceTarget[(choice[1] - 1) * 2 + 1], &opduel_PartnerModels[1]->rot);
        MBDPlayerPosMoveCreate(&opduel_PartnerModels[0]->coords, &opduel_ChoiceTarget[(choice[0] - 1) * 2], &opduel_PartnerModels[0]->coords, 20);
        MBDPlayerPosMoveCreate(&opduel_PartnerModels[1]->coords, &opduel_ChoiceTarget[(choice[1] - 1) * 2 + 1], &opduel_PartnerModels[1]->coords, 20);
        HuPrcSleep(20);
        MBDVecDirGet(&opduel_PartnerModels[0]->coords, &opduel_Players[1]->player_obj->coords, &dirs[0]);
        MBDVecDirGet(&opduel_PartnerModels[1]->coords, &opduel_Players[0]->player_obj->coords, &dirs[1]);
        MBDVecTurnCreate(&opduel_PartnerModels[0]->rot, &dirs[0], &opduel_PartnerModels[0]->rot, 10);
        MBDVecTurnCreate(&opduel_PartnerModels[1]->rot, &dirs[1], &opduel_PartnerModels[1]->rot, 10);
        HuPrcSleep(10);
        MBDMotionSet(opduel_PartnerModels[0], -1, 2);
        MBDMotionSet(opduel_PartnerModels[1], -1, 2);
        MBDPartnerSet(0, D_80101960[GwPlayer[0].chr], choice[0] - 1);
        MBDStatusFlagSet(0);
        if (choice[0] == 1) {
            MBDStatusPartnerFrontSet(0);
            MBDStatusPartnerPosSet(0, 0, 28, 0);
        } else {
            MBDStatusPartnerBackSet(0);
            MBDStatusPartnerPosSet(0, 0, -28, 1);
        }
        MBDPartnerSet(1, D_80101960[GwPlayer[1].chr], choice[1] - 1);
        if (choice[1] == 1) {
            MBDStatusPartnerFrontSet(1);
            MBDStatusPartnerPosSet(1, 0, 28, 0);
        } else {
            MBDStatusPartnerBackSet(1);
            MBDStatusPartnerPosSet(1, 0, -28, 1);
        }
        for (i = 28; i >= 0; i--) {
            if (choice[0] == 1) {
                MBDStatusPartnerPosSet(0, 0, i, 0);
            } else {
                MBDStatusPartnerPosSet(0, 0, -i, 1);
            }
            if (choice[1] == 1) {
                MBDStatusPartnerPosSet(1, 0, i, 0);
            } else {
                MBDStatusPartnerPosSet(1, 0, -i, 1);
            }
            HuPrcVSleep();
        }
    }
    MBDStatusFlagSet(1);
    MBDMotionShiftSet(opduel_HostModel, 0, 0, 5, 2);
    MBDDlgWinExecQuiet(-1, 0x2710);
    MBDMotionShiftSet(opduel_HostModel, -1, 0, 5, 2);
    MBDCoinTakeCreateSound(0, 10, 1);
    MBDCoinTakeCreateSound(1, 10, 0);
    MBDVecForwardSet(&opduel_Players[0]->player_obj->rot);
    MBDVecForwardSet(&opduel_Players[1]->player_obj->rot);
    MBDMotionSet(opduel_Players[0]->player_obj, 4, 0);
    MBDMotionSet(opduel_Players[1]->player_obj, 4, 0);
    HuPrcSleep(60);
    MBDMotionShiftSet(opduel_Players[0]->player_obj, 0, 0, 5, 2);
    MBDMotionShiftSet(opduel_Players[1]->player_obj, 0, 0, 5, 2);
    MBDMotionShiftSet(opduel_HostModel, 0, 0, 5, 2);
    MBDDlgWinExecQuiet(-1, 0x2711);
    MBDMotionShiftSet(opduel_HostModel, -1, 0, 5, 2);
}

// Run the two parts of the opening in order
void opduel_SceneProc(void) {
    opduel_MainProcess = omAddPrcObj(opduel_MainProc, 0x300, 0x2000, 0);
    HuPrcChildLink(HuPrcCurrentGet(), opduel_MainProcess);
    HuPrcChildWait();
    opduel_BoardScene();
    D_800D530C_main = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Once the wipe is done, shut the board systems down and return
void opduel_EndWait(void) {
    if (WipeStatGet() == 0) {
        opduel_BackClose();
        opduel_ModelClose();
        HuWinAllKill();
        if (opduel_StatusShownF != 0) {
            MBDStatusKillAll();
        }
        omOvlReturnEx(1);
    }
}

// Once the scene is over, starts the fade and then the exit.
void opduel_ExitCheck(omObjData *obj) {
    if (D_800D530C_main != 0) {
        WipeCreateOut(2, 20);
        HuAudSeqFadeOut(60);
        obj->func = (void *)opduel_EndWait;
    }
}

// Set up the model and player systems
void opduel_ModelInit(void) {
    MBDModelInit();
    MBDPlayerModelInit();
}

// Shut the model and player systems down
void opduel_ModelClose(void) {
    MBDPlayerModelKillAll();
    MBDWaitModelKill();
    if (opduel_SubProc != NULL) {
        omDelPrcObj(opduel_SubProc);
    }
}

// Set up the camera and background
void opduel_BackInit(void) {
    s32 bgFiles[] = { 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D };

    Hu3DCamInit(1);
    MBDBackArchiveInit(hvq_data_ROM_START);
    MBDBackLoad(bgFiles[GwSystem.current_board_index]);
}

// Free the background
void opduel_BackClose(void) {
    MBDBackKill();
    MBDBackClose();
}
