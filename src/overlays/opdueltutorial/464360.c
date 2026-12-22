#include "common.h"
#include "../ovl_81_name/ovl_81.h"
#include "opDuelTutorial.h"

// Overlay entry: sets up the duel board data, two players and their motions.
void opDuelTutorial_OverlayMain(void) {
    GW_PLAYER *player;
    s32 i;
    s32 j;

    opDuelTutorial_BoardNo = GwSystem.current_board_index = 6;
    omInitObjMan(0x32, 0x14);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(2, 0xC8, 0xC8, 0xC8);
    opDuelTutorial_InitView();
    opDuelTutorial_InitBoard();
    func_800D87DC_name_81(700.0f);
    func_800D85A8_name_81(1.6f);
    HuWinInit();
    omAddPrcObj(opDuelTutorial_MainProc, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, opDuelTutorial_CheckExit);

    for (j = 0; j < 2; j++) {
        player = MBDGetPlayerStruct(j);
        player->stats.prize.gamblePrize = -1;
        player->stats.prize.duelNo = -1;
    }

    for (i = 1; i < 8; i++) {
        for (j = 0; j < opDuelTutorial_MotionFiles[0]; j++) {
            opDuelTutorial_CharMotions[i][j + 1] = HuCharDataIdGet(i, opDuelTutorial_MotionFiles[j + 1]);
        }
    }
    GwPlayer[0].stat = 1;
    GwPlayer[1].stat = 1;
    GwPlayer[0].chr = 0;
    GwPlayer[1].chr = 1;
    omSysObjInit();
}

// Creates a swirling particle model.
s16 opDuelTutorial_CreateSwirl(s32 dir, s32 file) {
    s16 model = ModelRead3(dir, file);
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
    HuParticleSetup(model, -1, 0, opDuelTutorial_UpdateSwirl);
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
s32 opDuelTutorial_SpawnSwirlParticle(s16 model, f32 x, f32 y, f32 z) {
    HmfData *hmf = HmfModelData[model].hmf;
    OpSwirlWork *work = (OpSwirlWork *)HmfModelData[model].unkBC;
    OpSwirlParticle *particle = work->particles;
    f32 a;
    s16 i;

    work->center.x = x;
    work->center.y = y;
    work->center.z = z;
    for (i = 0; i < hmf->unk1A; i++, particle++) {
        if (particle->riseAngle >= 180.0f) {
            particle->angle = func_800EFE20_name_81(360.0f);
            particle->radius = work->maxRadius / 10.0f;
            a = func_800EFE20_name_81(150.0f);
            a -= 75.0f;
            if (a < 0.0f) {
                a += 360.0f;
            }
            particle->yScale = sindf(a);
            particle->xzScale = cosdf(a);
            particle->height = 0;
            particle->riseAngle = 0.0f;
            return 1;
        }
    }
    return 0;
}

// Moves the live particles outward along their circles.
void opDuelTutorial_UpdateSwirl(s16 model) {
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

// Attaches an animation from a data file to a model and returns its first motion.
s16 opDuelTutorial_InitModelAnim(s16 model, s32 dataNum, char *name) {
    void *data = DataRead(dataNum);
    s32 anim;
    s16 motion;

    anim = HmfAnimCreate(HmfModelData[model].hmf, data, 0, name);
    opDuelTutorial_HostAnim = anim;
    HmfAnimFlagSet(anim, 1, 1);
    DataClose(data);
    motion = HmfAnimTbl[(s16)anim].unk_00;
    opDuelTutorial_HostAnimSlot = HmfAnimLink(HmfModelData[model].hmf, anim, 0, name);
    Hu3DModelRemakeStatic(model);
    return motion;
}

// Switches that model to another motion. -1 turns the animation off.
void opDuelTutorial_SetModelMotion(s16 model, s16 motion) {
    MotionLinkWork *work;

    if (opDuelTutorial_HostAnimSlot != 0xFF) {
        if (motion == -1) {
            HmfAnimHide(HmfModelData[model].hmf);
        } else {
            HmfAnimShow(HmfModelData[model].hmf);
            work = &HmfAnimTbl[opDuelTutorial_HostAnimSlot];
            work->unk_00 = motion;
            work->unk_04 = 0;
            work->unk_0A = 0;
            work->unk_06 = 0;
            work->unk_02 = 0;
        }
    }
}

// Loads a motion from a data file.
s16 opDuelTutorial_LoadMotion(s32 dirAndFile) {
    void *data = DataRead(dirAndFile);
    s16 result = HuAnimDataRead(data);

    DataClose(data);
    return result;
}

// Bobs the platform and the two players on it.
void opDuelTutorial_UpdatePlatformBob(omObjData *bob) {
    s32 i;

    opDuelTutorial_SceneModel->coords.y = sindf(bob->rot.x) * 5.0f + bob->rot.z;
    for (i = 0; i < 2; i++) {
        opDuelTutorial_Players[i]->player_obj->coords.y = opDuelTutorial_SceneModel->coords.y;
    }
    bob->rot.x += bob->rot.y;
    if (bob->rot.x >= 360.0f) {
        bob->rot.x -= 360.0f;
    }
}

// The platform comes down and the two players vanish into it.
void opDuelTutorial_ExecIntro(void) {
    Object *ring;
    omObjData *bob;
    s16 sparkle;
    s32 i;
    f32 scale;
    f32 shadowScale;

    for (i = 0; i < 2; i++) {
        opDuelTutorial_Players[i] = MBDGetPlayerStruct(i);
        func_800F3C98_name_81(i, opDuelTutorial_CharMotions[GwPlayer[i].chr], 2);
        HuVecCopy3F(&opDuelTutorial_Players[i]->player_obj->coords, &opDuelTutorial_PlayerRidePos[i]);
        MBDModelTempAllocFree(opDuelTutorial_Players[i]->player_obj);
        opDuelTutorial_Players[i]->stat |= 4;
    }
    opDuelTutorial_SceneModel = MBDModelFileCreate(0x1301FF, -1, 1.0f, 0.0f, NULL);
    HuVecCopyXYZ(&opDuelTutorial_SceneModel->scale, 0.625f, 0.625f, 0.625f);
    ring = MBDModelFileCreate(0x1301FD, -1, 1.0f, 0.0f, NULL);
    HuVecCopy3F(&opDuelTutorial_SceneModel->coords, &opDuelTutorial_PlatformPos);
    HuVecCopy3F(&ring->coords, &opDuelTutorial_PlatformPos);
    ring->coords.y = 0.0f;
    HuVecCopyXYZ(&ring->scale, ring->coords.y, ring->coords.y, ring->coords.y);
    sparkle = HuParticleEmitterCreate(0xB0004, 0x6A9);
    HuParticleEmitterParamSet(sparkle, 2.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(sparkle, 40.0f);
    HuParticleFlagSet(sparkle, 1, 0);
    WipeCreateIn(2, 0x10);
    HuPrcSleep(17);
    HuAudFXPlay(0x2ED);
    while (opDuelTutorial_SceneModel->coords.y >= 10.0f) {
        opDuelTutorial_SceneModel->coords.y -= 3.0f;
        for (i = 0; i < 2; i++) {
            opDuelTutorial_Players[i]->player_obj->coords.y -= 3.0f;
        }
        shadowScale = 0.625f - opDuelTutorial_SceneModel->coords.y * 0.625f / 250.0f;
        HuVecCopyXYZ(&ring->scale, shadowScale, shadowScale, shadowScale);
        HuPrcVSleep();
    }
    bob = omAddObj(0x1000, 0, 0, -1, opDuelTutorial_UpdatePlatformBob);
    bob->rot.x = 180.0f;
    bob->rot.y = 5.0f;
    bob->rot.z = opDuelTutorial_SceneModel->coords.y;
    HuPrcSleep(30);
    HuParticleEmitterPosSet(sparkle, opDuelTutorial_SceneModel->coords.x, opDuelTutorial_SceneModel->coords.y + 40.0f, opDuelTutorial_SceneModel->coords.z);
    HuParticleFlagSet(sparkle, 0, 1);
    HuAudFXPlay(0x2E4);
    HuPrcSleep(30);
    for (scale = 1.0f; scale >= 0.0f; scale -= 0.1f) {
        for (i = 0; i < 2; i++) {
            HuVecCopyXYZ(&opDuelTutorial_Players[i]->player_obj->scale, scale, 1.0f, scale);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        MBDModelDispOff(opDuelTutorial_Players[i]->player_obj);
    }
    HuParticleFlagSet(sparkle, 1, 0);
    HuPrcSleep(20);
    for (i = 0, scale = 1.0f; scale < 10.0f; i++) {
        HuVecCopyXYZ(&opDuelTutorial_SceneModel->scale, scale, scale, scale);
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
    HuParticleEmitterKill(sparkle);
    MBDModelKill(opDuelTutorial_SceneModel);
    MBDModelKill(ring);
    omDelObj(bob);
}

// Makes the scene model float up and down.
void opDuelTutorial_UpdateHeadHeight(omObjData *bob) {
    opDuelTutorial_SceneModel->velocity.x = bob->trans.y - sindf(bob->rot.y) * 10.0f;
    bob->rot.y += 5.0f;
}

// Shows the "sitagocoro" model, steps through its animation and fades it out.
void opDuelTutorial_SitagocoroProc(void) {
    Object *obj;
    void *data[2];
    s32 anim;
    s32 alpha;

    obj = MBDModelFileCreate(0x14000A, -1, 1.0f, 0.0f, 0);
    alpha = 0xFF;
    Hu3DModelColorChangeInit(obj->omObj1->model[0]);
    Hu3DModelTPLvlSet(obj->omObj1->model[0], 0xFF);
    data[0] = DataRead(0x130135);
    HmfAnimCreate(HmfModelData[obj->omObj1->model[0]].hmf, data[0], 0, "sitagocoro_DEF");
    data[1] = DataRead(0x140034);
    anim = (s16)HmfAnimCreate(HmfModelData[obj->omObj1->model[0]].hmf, data[1], 4, "sitagocoro_DEF");
    Hu3DModelRemakeStatic(obj->omObj1->model[0]);
    HuVecCopyXYZ(&obj->coords, 0.0f, 150.0f, 500.0f);
    HuPrcSleep(15);
    HmfAnimKill2(anim);
    anim = (s16)HmfAnimCreate(HmfModelData[obj->omObj1->model[0]].hmf, data[1], 3, "sitagocoro_DEF");
    Hu3DModelRemakeStatic(obj->omObj1->model[0]);
    HuPrcSleep(15);
    HmfAnimKill2(anim);
    anim = (s16)HmfAnimCreate(HmfModelData[obj->omObj1->model[0]].hmf, data[1], 2, "sitagocoro_DEF");
    Hu3DModelRemakeStatic(obj->omObj1->model[0]);
    HuPrcSleep(15);
    HmfAnimKill2(anim);
    anim = (s16)HmfAnimCreate(HmfModelData[obj->omObj1->model[0]].hmf, data[1], 1, "sitagocoro_DEF");
    Hu3DModelRemakeStatic(obj->omObj1->model[0]);
    HuPrcSleep(15);
    HmfAnimKill2(anim);
    anim = (s16)HmfAnimCreate(HmfModelData[obj->omObj1->model[0]].hmf, data[1], 0, "sitagocoro_DEF");
    Hu3DModelRemakeStatic(obj->omObj1->model[0]);
    // The next two lines are needed to match (register allocation).
    alpha++;
    alpha--;
    HuPrcSleep(15);
    HmfAnimKill2(anim);
    anim = (s16)HmfAnimCreate(HmfModelData[obj->omObj1->model[0]].hmf, data[0], 0, "sitagocoro_DEF");
    Hu3DModelRemakeStatic(obj->omObj1->model[0]);
    HuPrcSleep(5);
    do {
        Hu3DModelTPLvlSet(obj->omObj1->model[0], alpha);
        HuPrcVSleep();
        alpha -= 10;
    } while (alpha > 0);
    HmfAnimKill2(anim);
    DataClose(data[0]);
    DataClose(data[1]);
    MBDModelKill(obj);
    omDelPrcObj(0);
}

// The host's explanation of the duel rules and of the partners.
void opDuelTutorial_ExecExplanation(void) {
    Vec rot[2];
    s16 swirl[2];
    s32 i;
    s32 frame;
    s32 flag;
    f32 angle;
    f32 speed;
    s16 sparkle;
    omObjData *bob;
    s32 win0;
    s32 win1;

    MBDBackKill();
    MBDBackLoad(0x17);
    func_800E8180_name_81(1000.0f, 10000.0f);
    opDuelTutorial_Host = func_800D8010_name_81(0x3E, NULL);
    HuVecCopy3F(&opDuelTutorial_Host->coords, &opDuelTutorial_HostPos);
    HuVecCopyXYZ(&opDuelTutorial_Host->scale, 0.6f, 0.6f, 0.6f);
    opDuelTutorial_Host->rot.x = sindf(10.0f);
    opDuelTutorial_Host->rot.z = cosdf(10.0f);
    opDuelTutorial_Host->flags |= 1;
    opDuelTutorial_HostWin = HuWinStyledCreate(0x4B, 0xC5, 0x10);
    HuWinMesPalSet(opDuelTutorial_HostWin, 4, 0, 0xE0, 0xE0);
    HuWinMesSpeedSet(opDuelTutorial_HostWin, 0);
    opDuelTutorial_HostMotions[0] = opDuelTutorial_InitModelAnim(opDuelTutorial_Host->omObj1->model[0], 0xA007E, "c204n_0_DEF");
    opDuelTutorial_HostMotions[1] = opDuelTutorial_LoadMotion(0xA007F);
    opDuelTutorial_HostMotions[2] = opDuelTutorial_LoadMotion(0xA0080);
    opDuelTutorial_HostMotions[3] = opDuelTutorial_LoadMotion(0xA0081);
    opDuelTutorial_HostMotions[4] = opDuelTutorial_LoadMotion(0xA0082);
    opDuelTutorial_HostMotions[5] = opDuelTutorial_LoadMotion(0xA0083);
    opDuelTutorial_HostMotions[6] = opDuelTutorial_LoadMotion(0xA0084);
    opDuelTutorial_SetModelMotion(opDuelTutorial_Host->omObj1->model[0], opDuelTutorial_HostMotions[0]);
    opDuelTutorial_SceneModel = func_800D8010_name_81(0x3B, &opDuelTutorial_HeadMotions);
    HuAuraCreateDefault(opDuelTutorial_SceneModel->omObj1->model[0]);
    HuVecCopy3F(&opDuelTutorial_SceneModel->coords, &opDuelTutorial_HeadPos);
    opDuelTutorial_SceneModel->velocity.x = 900.0f;
    sparkle = HuParticleEmitterCreate(0xB0004, 0x6A9);
    HuParticleEmitterParamSet(sparkle, 15.0f, 20.0f, 8.0f);
    HuParticleEmitterWidthSet(sparkle, 200.0f);
    HuParticleFlagSet(sparkle, 1, 0);
    for (i = 0; i < 2; i++) {
        HuVecCopy3F(&opDuelTutorial_Players[i]->player_obj->coords, &opDuelTutorial_PlayerStartPos[i]);
        swirl[i] = opDuelTutorial_CreateSwirl(0xB0004, 0x689);
    }
    WipeColorSet(0xFF, 0xFF, 0xFF);
    WipeCreateIn(0xB, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuAudFXPlay(0x2DB);
    for (frame = 0; frame < 20; frame++) {
        for (i = 0; i < 2; i++) {
            opDuelTutorial_SpawnSwirlParticle(swirl[i], opDuelTutorial_Players[i]->player_obj->coords.x, opDuelTutorial_Players[i]->player_obj->coords.y + 50.0f, opDuelTutorial_Players[i]->player_obj->coords.z);
        }
        HuPrcVSleep();
    }
    for (angle = 0.0f; angle <= 1.0f; angle += 0.1f) {
        for (i = 0; i < 2; i++) {
            MBDModelDispOn(opDuelTutorial_Players[i]->player_obj);
            HuVecCopyXYZ(&opDuelTutorial_Players[i]->player_obj->scale, angle, 1.0f, angle);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        HuVecCopyXYZ(&opDuelTutorial_Players[i]->player_obj->scale, 1.0f, 1.0f, 1.0f);
    }
    HuPrcSleep(20);
    HuAudSeqPlay(0xB);
    HuWinMesSet(opDuelTutorial_HostWin, 0x2500, -1, -1);
    HuWinStyledOpen(opDuelTutorial_HostWin, 1);
    frame = 0;
    func_800EF754_name_81(opDuelTutorial_HostWin);
    HuPrcChildLink(HuPrcCurrentGet(), omAddPrcObj(opDuelTutorial_SitagocoroProc, 0x300, 0, 0));
    HuWinMesSet(opDuelTutorial_HostWin, 0x2501, -1, -1);
    func_800EF754_name_81(opDuelTutorial_HostWin);
    HuWinStyledClose(opDuelTutorial_HostWin, 1);
    HuPrcChildWait();
    HuWinMesSet(opDuelTutorial_HostWin, 0x2502, -1, -1);
    HuWinStyledOpen(opDuelTutorial_HostWin, 1);
    func_800EF754_name_81(opDuelTutorial_HostWin);
    HuWinStyledClose(opDuelTutorial_HostWin, 1);
    opDuelTutorial_SetModelMotion(opDuelTutorial_Host->omObj1->model[0], opDuelTutorial_HostMotions[1]);
    HuAudFXPlay(0x2DD);
    HuParticleFlagSet(sparkle, 0, 1);
    angle = 0.0f;
    speed = 500.0f;
    while (opDuelTutorial_SceneModel->velocity.x >= 300.0f) {
        opDuelTutorial_SceneModel->coords.x = sindf(angle) * speed;
        opDuelTutorial_SceneModel->coords.z = cosdf(angle) * speed + opDuelTutorial_HeadPos.z;
        opDuelTutorial_SceneModel->velocity.x -= 5.0f;
        angle += 6.0;
        speed -= 4.1666665f;
        if (speed < 0.0f) {
            speed = 0.0f;
        }
        HuParticleEmitterPosSet(sparkle, opDuelTutorial_SceneModel->coords.x, opDuelTutorial_SceneModel->velocity.x - 50.0f, opDuelTutorial_SceneModel->coords.z);
        frame++;
        if (frame == 40) {
            for (i = 0; i < 2; i++) {
                MBDVecDirGet(&opDuelTutorial_Players[i]->player_obj->coords, &opDuelTutorial_PlayerSidePos[i], &opDuelTutorial_Players[i]->player_obj->rot);
                func_800EBF2C_name_81(&opDuelTutorial_Players[i]->player_obj->coords, &opDuelTutorial_PlayerSidePos[i], &opDuelTutorial_Players[i]->player_obj->coords, 20);
                MBDMotionSet(opDuelTutorial_Players[i]->player_obj, 2, 2);
            }
        }
        if (frame == 60) {
            for (i = 0; i < 2; i++) {
                MBDVecDirGet(&opDuelTutorial_Players[i]->player_obj->coords, &opDuelTutorial_HeadPos, &rot[i]);
                func_800EBC60_name_81(&opDuelTutorial_Players[i]->player_obj->rot, &rot[i], &opDuelTutorial_Players[i]->player_obj->rot, 10);
                MBDMotionShiftSet(opDuelTutorial_Players[i]->player_obj, -1, 0, 5, 2);
            }
        }
        HuPrcVSleep();
    }
    bob = omAddObj(0x1000, 0, 0, -1, opDuelTutorial_UpdateHeadHeight);
    bob->trans.y = opDuelTutorial_SceneModel->velocity.x;
    HuParticleFlagSet(sparkle, 1, 0);
    for (i = 0; i < 2; i++) {
        HuPrcChildLink(HuPrcCurrentGet(), func_800EBF2C_name_81(&opDuelTutorial_Players[i]->player_obj->coords, &opDuelTutorial_PlayerFrontPos[i], &opDuelTutorial_Players[i]->player_obj->coords, 20));
        MBDMotionSet(opDuelTutorial_Players[i]->player_obj, 2, 2);
    }
    HuPrcChildWait();
    for (i = 0; i < 2; i++) {
        MBDMotionShiftSet(opDuelTutorial_Players[i]->player_obj, -1, 0, 5, 2);
    }
    opDuelTutorial_SetModelMotion(opDuelTutorial_Host->omObj1->model[0], opDuelTutorial_HostMotions[0]);
    HuWinMesSet(opDuelTutorial_HostWin, 0x2503, -1, -1);
    HuWinStyledOpen(opDuelTutorial_HostWin, 1);
    func_800EF754_name_81(opDuelTutorial_HostWin);
    HuWinStyledClose(opDuelTutorial_HostWin, 1);
    HuParticleFlagSet(sparkle, 0, 1);
    for (angle = 0.0f; angle <= 360.0f; angle += 20.0f) {
        opDuelTutorial_SceneModel->rot.x = sindf(angle);
        opDuelTutorial_SceneModel->rot.z = cosdf(angle);
        HuPrcVSleep();
    }
    HuParticleFlagSet(sparkle, 1, 0);
    func_800EB7BC_name_81(&rot[0]);
    func_800EBC60_name_81(&opDuelTutorial_Players[0]->player_obj->rot, &rot[0], &opDuelTutorial_Players[0]->player_obj->rot, 10);
    HuPrcSleep(10);
    HuWinMesSet(opDuelTutorial_HostWin, 0x2504, -1, -1);
    HuWinStyledOpen(opDuelTutorial_HostWin, 1);
    func_800EF754_name_81(opDuelTutorial_HostWin);
    HuWinStyledClose(opDuelTutorial_HostWin, 1);
    MBDVecDirGet(&opDuelTutorial_Players[0]->player_obj->coords, &opDuelTutorial_SceneModel->coords, &rot[0]);
    func_800EBC60_name_81(&opDuelTutorial_Players[0]->player_obj->rot, &rot[0], &opDuelTutorial_Players[0]->player_obj->rot, 10);
    HuPrcSleep(10);
    HuParticleFlagSet(sparkle, 0, 1);
    for (angle = 0.0f; angle <= 180.0f; angle += 20.0f) {
        opDuelTutorial_SceneModel->rot.x = sindf(angle);
        opDuelTutorial_SceneModel->rot.z = cosdf(angle);
        HuPrcVSleep();
    }
    HuParticleFlagSet(sparkle, 1, 0);
    func_800EB7BC_name_81(&rot[1]);
    func_800EBC60_name_81(&opDuelTutorial_Players[1]->player_obj->rot, &rot[1], &opDuelTutorial_Players[1]->player_obj->rot, 10);
    HuPrcSleep(10);
    HuWinMesSet(opDuelTutorial_HostWin, 0x2505, -1, -1);
    HuWinStyledOpen(opDuelTutorial_HostWin, 1);
    func_800EF754_name_81(opDuelTutorial_HostWin);
    HuWinStyledClose(opDuelTutorial_HostWin, 1);
    MBDVecDirGet(&opDuelTutorial_Players[1]->player_obj->coords, &opDuelTutorial_SceneModel->coords, &rot[1]);
    func_800EBC60_name_81(&opDuelTutorial_Players[1]->player_obj->rot, &rot[1], &opDuelTutorial_Players[1]->player_obj->rot, 10);
    HuPrcSleep(10);
    HuParticleFlagSet(sparkle, 0, 1);
    for (; angle <= 360.0f; angle += 30.0f) {
        opDuelTutorial_SceneModel->rot.x = sindf(angle);
        opDuelTutorial_SceneModel->rot.z = cosdf(angle);
        HuPrcVSleep();
    }
    opDuelTutorial_SceneModel->rot.x = sindf(0.0f);
    opDuelTutorial_SceneModel->rot.z = cosdf(0.0f);
    HuParticleFlagSet(sparkle, 1, 0);
    HuWinMesSet(opDuelTutorial_HostWin, 0x2506, -1, -1);
    HuWinStyledOpen(opDuelTutorial_HostWin, 1);
    func_800EF754_name_81(opDuelTutorial_HostWin);
    HuWinStyledClose(opDuelTutorial_HostWin, 1);
    opDuelTutorial_SetModelMotion(opDuelTutorial_Host->omObj1->model[0], opDuelTutorial_HostMotions[5]);
    flag = 0;
    HuAudFXPlay(0x2DE);
    HuParticleFlagSet(sparkle, 0, 1);
    for (speed = 0.0f; speed <= 30.0f; speed += 1.0f) {
        angle += speed;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        opDuelTutorial_SceneModel->rot.x = sindf(angle);
        opDuelTutorial_SceneModel->rot.z = cosdf(angle);
        HuPrcVSleep();
    }
    for (speed = 30.0f, i = 0; i < 30; i++) {
        angle += speed;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        opDuelTutorial_SceneModel->rot.x = sindf(angle);
        opDuelTutorial_SceneModel->rot.z = cosdf(angle);
        HuPrcVSleep();
    }
    while (TRUE) {
        angle += speed;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        opDuelTutorial_SceneModel->rot.x = sindf(angle);
        opDuelTutorial_SceneModel->rot.z = cosdf(angle);
        HuPrcVSleep();
        if (flag == 0) {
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
        opDuelTutorial_SceneModel->rot.x = sindf(angle);
        opDuelTutorial_SceneModel->rot.z = cosdf(angle);
        HuPrcVSleep();
    }
    angle = 0.0f;
    opDuelTutorial_SceneModel->rot.x = sindf(angle);
    opDuelTutorial_SceneModel->rot.z = cosdf(angle);
    HuParticleFlagSet(sparkle, 1, 0);
    HuPrcSleep(20);
    HuWinMesSet(opDuelTutorial_HostWin, 0x2507, -1, -1);
    HuWinStyledOpen(opDuelTutorial_HostWin, 1);
    opDuelTutorial_SetModelMotion(opDuelTutorial_Host->omObj1->model[0], opDuelTutorial_HostMotions[6]);
    func_800EF754_name_81(opDuelTutorial_HostWin);
    opDuelTutorial_SetModelMotion(opDuelTutorial_Host->omObj1->model[0], opDuelTutorial_HostMotions[0]);
    HuWinStyledClose(opDuelTutorial_HostWin, 1);
    func_800EB7BC_name_81(&opDuelTutorial_Players[0]->player_obj->rot);
    MBDMotionSet(opDuelTutorial_Players[0]->player_obj, 3, 0);
    CharFXPlayPlayer(0x274, 0);
    func_800F6390_name_81();
    {
        s16 pos[] = { 30, 40, 194, 40 };

        func_800F6550_name_81(0, pos[0], pos[1]);
        func_800F6550_name_81(1, pos[2], pos[3]);
    }
    func_800F7458_name_81(0, 0.0f, 0.0f);
    func_800F7458_name_81(1, 0.0f, 0.0f);
    opDuelTutorial_HudCreatedF = 1;
    func_800F79E8_name_81(0);
    func_800EFABC_name_81(opDuelTutorial_Players[0]->player_obj);
    HuPrcSleep(10);
    MBDMotionSet(opDuelTutorial_Players[0]->player_obj, 0, 2);
    HuWinMesSet(opDuelTutorial_HostWin, 0x2508, -1, -1);
    HuWinStyledOpen(opDuelTutorial_HostWin, 1);
    opDuelTutorial_SetModelMotion(opDuelTutorial_Host->omObj1->model[0], opDuelTutorial_HostMotions[3]);
    func_800EF754_name_81(opDuelTutorial_HostWin);
    opDuelTutorial_SetModelMotion(opDuelTutorial_Host->omObj1->model[0], opDuelTutorial_HostMotions[0]);
    HuWinStyledClose(opDuelTutorial_HostWin, 1);
    func_800EB7BC_name_81(&opDuelTutorial_Players[1]->player_obj->rot);
    MBDMotionSet(opDuelTutorial_Players[1]->player_obj, 3, 0);
    CharFXPlayPlayer(0x274, 1);
    func_800F79E8_name_81(1);
    func_800EFABC_name_81(opDuelTutorial_Players[1]->player_obj);
    HuPrcSleep(10);
    MBDMotionSet(opDuelTutorial_Players[1]->player_obj, 0, 2);
    opDuelTutorial_SetModelMotion(opDuelTutorial_Host->omObj1->model[0], opDuelTutorial_HostMotions[6]);
    HuAudFXPlay(0x2E3);
    omDelObj(bob);
    HuParticleFlagSet(sparkle, 0, 1);
    while (opDuelTutorial_SceneModel->velocity.x < 800.0f) {
        opDuelTutorial_SceneModel->velocity.x += 10.0f;
        HuParticleEmitterPosSet(sparkle, opDuelTutorial_SceneModel->coords.x, opDuelTutorial_SceneModel->velocity.x - 50.0f, opDuelTutorial_SceneModel->coords.z);
        HuPrcVSleep();
    }
    HuParticleFlagSet(sparkle, 1, 0);
    opDuelTutorial_SetModelMotion(opDuelTutorial_Host->omObj1->model[0], opDuelTutorial_HostMotions[0]);
    HuPrcSleep(10);
    {
        s32 ids[] = { 0x25, 0x0C, 0x09, 0x0A, 0x26, 0x0B, 0x2C, 0x24 };
        s32 fx[] = { 0x25A, 0x25B, 0x298, 0x257, 0x256, 0x25D, 0x2A4, 0x2A3 };

        for (i = 0; i < 2; i++) {
            opDuelTutorial_Partners[i] = func_800D8010_name_81(ids[GwPlayer[i].chr], opDuelTutorial_PartnerMotions[GwPlayer[i].chr]);
            HuVecCopy3F(&opDuelTutorial_Partners[i]->coords, &opDuelTutorial_PartnerStartPos[i]);
            HuAudFXPlay(fx[GwPlayer[i].chr]);
        }
    }
    MBDMotionSet(opDuelTutorial_Partners[0], 0, 2);
    MBDMotionSet(opDuelTutorial_Partners[1], 0, 2);
    while (TRUE) {
        flag = func_800EFE8C_name_81(opDuelTutorial_Partners[0], &opDuelTutorial_PartnerStopPos[0], 20.0f);
        if (func_800EFE8C_name_81(opDuelTutorial_Partners[1], &opDuelTutorial_PartnerStopPos[1], 20.0f) != 0 && flag != 0) {
            break;
        }
        HuPrcVSleep();
    }
    func_800EB7BC_name_81(&rot[0]);
    func_800EB7BC_name_81(&rot[1]);
    func_800EBC60_name_81(&opDuelTutorial_Partners[0]->rot, &rot[0], &opDuelTutorial_Partners[0]->rot, 10);
    func_800EBC60_name_81(&opDuelTutorial_Partners[1]->rot, &rot[1], &opDuelTutorial_Partners[1]->rot, 10);
    HuPrcSleep(10);
    MBDMotionSet(opDuelTutorial_Partners[0], -1, 2);
    MBDMotionSet(opDuelTutorial_Partners[1], -1, 2);
    HuWinMesSet(opDuelTutorial_HostWin, 0x2509, -1, -1);
    HuWinStyledOpen(opDuelTutorial_HostWin, 1);
    func_800EF754_name_81(opDuelTutorial_HostWin);
    HuWinStyledClose(opDuelTutorial_HostWin, 1);
    MBDVecDirGet(&opDuelTutorial_Players[0]->player_obj->coords, &opDuelTutorial_Players[1]->player_obj->coords, &rot[0]);
    MBDVecDirGet(&opDuelTutorial_Players[1]->player_obj->coords, &opDuelTutorial_Players[0]->player_obj->coords, &rot[1]);
    func_800EBC60_name_81(&opDuelTutorial_Players[0]->player_obj->rot, &rot[0], &opDuelTutorial_Players[0]->player_obj->rot, 5);
    func_800EBC60_name_81(&opDuelTutorial_Players[1]->player_obj->rot, &rot[1], &opDuelTutorial_Players[1]->player_obj->rot, 5);
    HuPrcSleep(5);
    HuWinMesSet(opDuelTutorial_HostWin, 0x250A, -1, -1);
    HuWinStyledOpen(opDuelTutorial_HostWin, 1);
    func_800EF754_name_81(opDuelTutorial_HostWin);
    HuWinStyledClose(opDuelTutorial_HostWin, 1);
    {
        s32 choice[2];

        choice[0] = 0;
        choice[1] = 0;
        win0 = func_800E1824_name_81(0x14, 0xAE, 1);
        win1 = func_800E1824_name_81(0x15, 0xBC, 1);
        HuPrcSleep(20);
        choice[0] = 1;
        choice[1] = 2;
        func_800E1854_minigame(win0);
        func_800E1854_minigame(win1);
        MBDMotionSet(opDuelTutorial_Partners[0], 0, 2);
        MBDMotionSet(opDuelTutorial_Partners[1], 0, 2);
        MBDVecDirGet(&opDuelTutorial_Partners[0]->coords, &opDuelTutorial_PartnerSlotPos[(choice[0] - 1) * 2], &opDuelTutorial_Partners[0]->rot);
        MBDVecDirGet(&opDuelTutorial_Partners[1]->coords, &opDuelTutorial_PartnerSlotPos[(choice[1] - 1) * 2 + 1], &opDuelTutorial_Partners[1]->rot);
        func_800EBF2C_name_81(&opDuelTutorial_Partners[0]->coords, &opDuelTutorial_PartnerSlotPos[(choice[0] - 1) * 2], &opDuelTutorial_Partners[0]->coords, 20);
        func_800EBF2C_name_81(&opDuelTutorial_Partners[1]->coords, &opDuelTutorial_PartnerSlotPos[(choice[1] - 1) * 2 + 1], &opDuelTutorial_Partners[1]->coords, 20);
        HuPrcSleep(20);
        MBDVecDirGet(&opDuelTutorial_Partners[0]->coords, &opDuelTutorial_Players[1]->player_obj->coords, &rot[0]);
        MBDVecDirGet(&opDuelTutorial_Partners[1]->coords, &opDuelTutorial_Players[0]->player_obj->coords, &rot[1]);
        func_800EBC60_name_81(&opDuelTutorial_Partners[0]->rot, &rot[0], &opDuelTutorial_Partners[0]->rot, 10);
        func_800EBC60_name_81(&opDuelTutorial_Partners[1]->rot, &rot[1], &opDuelTutorial_Partners[1]->rot, 10);
        HuPrcSleep(10);
        MBDMotionSet(opDuelTutorial_Partners[0], -1, 2);
        MBDMotionSet(opDuelTutorial_Partners[1], -1, 2);
        func_800F8418_name_81(0, D_80101960[GwPlayer[0].chr], choice[0] - 1);
        func_800F79DC_name_81(0);
        if (choice[0] == 1) {
            func_800F5BB4_name_81(0);
            func_800F76F8_name_81(0, 0, 28, 0);
        } else {
            func_800F5EB0_name_81(0);
            func_800F76F8_name_81(0, 0, -28, 1);
        }
        func_800F8418_name_81(1, D_80101960[GwPlayer[1].chr], choice[1] - 1);
        if (choice[1] == 1) {
            func_800F5BB4_name_81(1);
            func_800F76F8_name_81(1, 0, 28, 0);
        } else {
            func_800F5EB0_name_81(1);
            func_800F76F8_name_81(1, 0, -28, 1);
        }
        for (i = 28; i >= 0; i--) {
            if (choice[0] == 1) {
                func_800F76F8_name_81(0, 0, i, 0);
            } else {
                func_800F76F8_name_81(0, 0, -i, 1);
            }
            if (choice[1] == 1) {
                func_800F76F8_name_81(1, 0, i, 0);
            } else {
                func_800F76F8_name_81(1, 0, -i, 1);
            }
            HuPrcVSleep();
        }
    }
    func_800F79DC_name_81(1);
    HuWinMesSet(opDuelTutorial_HostWin, 0x250B, -1, -1);
    HuWinStyledOpen(opDuelTutorial_HostWin, 1);
    func_800EF754_name_81(opDuelTutorial_HostWin);
    HuWinStyledClose(opDuelTutorial_HostWin, 1);
    func_800F7228_name_81(0, 10, 1);
    func_800F7228_name_81(1, 10, 0);
    func_800EB7BC_name_81(&opDuelTutorial_Players[0]->player_obj->rot);
    func_800EB7BC_name_81(&opDuelTutorial_Players[1]->player_obj->rot);
    MBDMotionSet(opDuelTutorial_Players[0]->player_obj, 4, 0);
    MBDMotionSet(opDuelTutorial_Players[1]->player_obj, 4, 0);
    HuPrcSleep(60);
    MBDMotionShiftSet(opDuelTutorial_Players[0]->player_obj, 0, 0, 5, 2);
    MBDMotionShiftSet(opDuelTutorial_Players[1]->player_obj, 0, 0, 5, 2);
    HuWinMesSet(opDuelTutorial_HostWin, 0x250C, -1, -1);
    HuWinStyledOpen(opDuelTutorial_HostWin, 1);
    func_800EF754_name_81(opDuelTutorial_HostWin);
    HuWinStyledClose(opDuelTutorial_HostWin, 1);
    HuWinStyledKill(opDuelTutorial_HostWin);
}

// Plays the intro and the explanation, then asks to leave.
void opDuelTutorial_MainProc(void) {
    opDuelTutorial_ExecIntro();
    opDuelTutorial_ExecExplanation();
    D_800D530C_main = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Frees everything and leaves once the fade has finished.
void opDuelTutorial_ExitAfterFade(void) {
    if (WipeStatGet() == 0) {
        opDuelTutorial_CloseBack();
        opDuelTutorial_CloseBoard();
        HuWinAllKill();
        if (opDuelTutorial_HudCreatedF != 0) {
            func_800F64FC_name_81();
        }
        omOvlReturnEx(1);
    }
}

// Waits for D_800D530C_main, then starts the fade.
void opDuelTutorial_CheckExit(omObjData *exitObj) {
    if (D_800D530C_main != 0) {
        WipeCreateOut(2, 20);
        exitObj->func = (void *)opDuelTutorial_ExitAfterFade;
    }
}

// Sets up the shared board systems.
void opDuelTutorial_InitBoard(void) {
    func_800D7EB8_name_81();
    func_800F3F4C_name_81();
    func_800F4300_name_81();
}

// Frees the shared board systems.
void opDuelTutorial_CloseBoard(void) {
    func_800F4030_name_81();
    func_800D7F0C_name_81();
    func_800F4314_name_81();
    if (opDuelTutorial_ExtraProc != NULL) {
        omDelPrcObj(opDuelTutorial_ExtraProc);
    }
}

// Sets up the camera, light and background.
void opDuelTutorial_InitView(void) {
    Hu3DCamInit(1);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    func_800E4F50_name_81(hvq_data_ROM_START);
    MBDBackLoad(30);
}

// Frees the background.
void opDuelTutorial_CloseBack() {
    MBDBackKill();
    MBDBackClose();
}
