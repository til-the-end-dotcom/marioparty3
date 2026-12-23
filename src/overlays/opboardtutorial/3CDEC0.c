#include "common.h"
#include "../ovl_80_shared_board/FA250.h"
#include "opBoardTutorial.h"

extern s16 opBoardTutorial_TumbleFaceAnim;

s32 HuAnimDataRead(void *);

void MBModelInit(void);
void MBPlayerModelInit(void);
void MBMotionEndShiftInit(void);
void MBSprSetInit(void);

void MBSprSetCloseAll(void);
void MBMotionEndShiftClose(void);
void func_800F27C4_shared_board(void);
void MBModelClose(void);

GW_PLAYER *MBPlayerGet(s32 playerIndex);

void opBoardTutorial_CloseBoard(void);
extern s32 opBoardTutorial_HudCreatedF;
void MBStatusClose(void);

void HuParticleSetup(s16, s32, s32, void (*)(s16));
void opBoardTutorial_UpdateSwirl(s16);

extern s16 opBoardTutorial_TumbleFaceLink;
extern MotionLinkWork *HmfAnimTbl;
extern HmfModel *HmfModelData;

void opBoardTutorial_PlayArrival(void);
void opBoardTutorial_PlayOpening(void);
extern u16 D_800D530C_main;

extern u32 opBoardTutorial_MotionList[];
extern s32 *opBoardTutorial_PlayerMotions[];
extern u8 opBoardTutorial_BoardNo;
void MBModelShadowHeightSet(f32);
void opBoardTutorial_Main(void);
void opBoardTutorial_WatchEnd(omObjData *obj);
void opBoardTutorial_InitBoard(void);
void opBoardTutorial_InitView(void);

// Set up the objects, load the players' motions and start the script.
void opBoardTutorial_OverlayMain(void) {
    s32 i;
    s32 j;

    opBoardTutorial_BoardNo = GwSystem.current_board_index;
    omInitObjMan(0x32, 0x32);
    opBoardTutorial_InitView();
    opBoardTutorial_InitBoard();
    MBModelShadowHeightSet(1000.0f);
    HuWinInit();
    omAddPrcObj(opBoardTutorial_Main, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, opBoardTutorial_WatchEnd);

    for (i = 1; i < 8; i++) {
        for (j = 0; j < opBoardTutorial_MotionList[0]; j++) {
            opBoardTutorial_PlayerMotions[i][j + 1] = HuCharDataIdGet(i, opBoardTutorial_MotionList[j + 1]);
        }
    }
    GwPlayer[0].chr = 3;
    GwPlayer[1].chr = 2;
    GwPlayer[2].chr = 0;
    GwPlayer[3].chr = 4;
    omSysObjInit();
}

// Creates a swirling particle model.
s16 opBoardTutorial_CreateSwirl(s32 file, s32 flags) {
    s16 model = ModelRead3(file, flags);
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
    HuParticleSetup(model, -1, 0, opBoardTutorial_UpdateSwirl);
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

s32 MBRand(f32);
// Restarts one finished particle around a point. Returns 0 if all are in use.
// A particle is alive while riseAngle, which runs from 0 to 180, is below 180.
s32 opBoardTutorial_SpawnSwirlParticle(s16 model, f32 x, f32 y, f32 z) {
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
            particle->angle = MBRand(360.0f);
            particle->radius = work->maxRadius / 10.0f;
            pitch = MBRand(150.0f);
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
void opBoardTutorial_UpdateSwirl(s16 model) {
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

// Creates Tumble's face animation and returns its motion.
s16 opBoardTutorial_CreateTumbleFaceAnim(s16 model, s32 dataNum, char *name) {
    void *data = DataRead(dataNum);
    s32 anim;
    s16 motion;

    anim = HmfAnimCreate(HmfModelData[model].hmf, data, 0, name);
    opBoardTutorial_TumbleFaceAnim = anim;
    HmfAnimFlagSet((s16)anim, 1, 1);
    DataClose(data);
    motion = HmfAnimTbl[(s16)anim].unk_00;
    opBoardTutorial_TumbleFaceLink = HmfAnimLink(HmfModelData[model].hmf, (u16)anim, 0, name);
    Hu3DModelRemakeStatic(model);
    return motion;
}

// Changes Tumble's face motion, or stops it with -1.
void opBoardTutorial_SetTumbleFace(s16 model, s16 motion) {
    MotionLinkWork *work;

    if (opBoardTutorial_TumbleFaceLink != 0xFF) {
        if (motion == -1) {
            HmfAnimHide(HmfModelData[model].hmf);
        } else {
            HmfAnimShow(HmfModelData[model].hmf);
            work = &HmfAnimTbl[opBoardTutorial_TumbleFaceLink];
            work->unk_00 = motion;
            work->unk_04 = 0;
            work->unk_0A = 0;
            work->unk_06 = 0;
            work->unk_02 = 0;
        }
    }
}

// Loads a face motion file.
s16 opBoardTutorial_LoadFaceMotion(s32 dirAndFile) {
    void *data = DataRead(dirAndFile);
    s16 result = HuAnimDataRead(data);

    DataClose(data);
    return result;
}

// Exchange the data of two players.
void opBoardTutorial_SwapPlayers(s32 noA, s32 noB) {
    GW_PLAYER *playerA;
    GW_PLAYER *playerB;
    void *buffer;

    playerA = MBPlayerGet(noA);
    playerB = MBPlayerGet(noB);
    buffer = HuMemMemoryAllocPerm(0x38U);
    bcopy(playerA, buffer, 0x38);
    bcopy(playerB, playerA, 0x38);
    bcopy(buffer, playerB, 0x38);
    HuMemMemoryFreePerm(buffer);
}

// Reorders the players so that their index matches their turn.
void opBoardTutorial_SortPlayersByTurn(void) {
    s32 i;
    s32 j;

    for (i = 3; i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (GwPlayer[j].turn > GwPlayer[j + 1].turn) {
                opBoardTutorial_SwapPlayers(j, j + 1);
            }
        }
    }
}

extern GW_PLAYER *opBoardTutorial_Player[4];
// The platform (0x1301FE) during the arrival, then the Millennium Star.
extern Object *opBoardTutorial_Prop;
// Bob the platform with the players on it.
void opBoardTutorial_UpdatePlatformBob(omObjData *bob) {
    s32 i;

    opBoardTutorial_Prop->coords.y = sindf(bob->rot.x) * 5.0f + bob->rot.z;
    for (i = 0; i < 4; i++) {
        opBoardTutorial_Player[i]->player_obj->coords.y = opBoardTutorial_Prop->coords.y;
    }
    bob->rot.x += bob->rot.y;
    if (bob->rot.x >= 360.0f) {
        bob->rot.x -= 360.0f;
    }
}

extern Vec opBoardTutorial_ArrivalPos[4];
extern Vec opBoardTutorial_PlatformPos;
void MBPlayerModelCreate(s16 playerNo, u32 *motionList, s32 tableNo);
Object *MBModelFileCreate(s32 dataNum, s32 shadowDataNum, f32 scale, f32 shadowScale, u32 *motionList);
void MBModelTempAllocFree(Object* object);
void MBModelDispOff(Object* object);
void MBModelKill(Object* object);
void MBBackTPLvlSet(u8 tpLvl);
void HuParticleFlagSet(s16, s32, s32);
void opBoardTutorial_UpdatePlatformBob(omObjData *bob);

// The players come down on the platform and are pulled into it.
void opBoardTutorial_PlayArrival(void) {
    Object *shadow;
    omObjData *bob;
    s16 sparkle;
    s32 i;
    f32 shadowScale;
    f32 scale;

    for (i = 0; i < 4; i++) {
        opBoardTutorial_Player[i] = MBPlayerGet(i);
        MBPlayerModelCreate(i, opBoardTutorial_PlayerMotions[GwPlayer[i].chr], 2);
        HuVecCopy3F(&opBoardTutorial_Player[i]->player_obj->coords, &opBoardTutorial_ArrivalPos[i]);
        MBModelTempAllocFree(opBoardTutorial_Player[i]->player_obj);
        opBoardTutorial_Player[i]->stat |= 4;
    }
    opBoardTutorial_Prop = MBModelFileCreate(0x1301FE, -1, 1.0f, 0.0f, NULL);
    shadow = MBModelFileCreate(0x1301FD, -1, 1.0f, 0.0f, NULL);
    HuVecCopy3F(&opBoardTutorial_Prop->coords, &opBoardTutorial_PlatformPos);
    HuVecCopy3F(&shadow->coords, &opBoardTutorial_PlatformPos);
    shadow->coords.y = 0.0f;
    HuVecCopyXYZ(&shadow->scale, shadow->coords.y, shadow->coords.y, shadow->coords.y);
    sparkle = HuParticleEmitterCreate(0xB0004, 0x6A9);
    HuParticleEmitterParamSet(sparkle, 2.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(sparkle, 40.0f);
    HuParticleFlagSet(sparkle, 1, 0);
    MBBackTPLvlSet(0x80);
    WipeCreateIn(2, 0x10);
    HuPrcSleep(17);
    for (i = 0x80; i < 0x100; i += 8) {
        MBBackTPLvlSet(i);
        HuPrcVSleep();
    }
    MBBackTPLvlSet(0xFF);
    HuAudFXPlay(0x2ED);
    while (opBoardTutorial_Prop->coords.y >= 10.0f) {
        opBoardTutorial_Prop->coords.y -= 3.0f;
        for (i = 0; i < 4; i++) {
            opBoardTutorial_Player[i]->player_obj->coords.y -= 3.0f;
        }
        shadowScale = 1.0f - opBoardTutorial_Prop->coords.y / 250.0f;
        HuVecCopyXYZ(&shadow->scale, shadowScale, shadowScale, shadowScale);
        HuPrcVSleep();
    }
    bob = omAddObj(0x1000, 0, 0, -1, opBoardTutorial_UpdatePlatformBob);
    bob->rot.x = 180.0f;
    bob->rot.y = 5.0f;
    bob->rot.z = opBoardTutorial_Prop->coords.y;
    HuPrcSleep(30);
    HuParticleEmitterPosSet(sparkle, opBoardTutorial_Prop->coords.x, opBoardTutorial_Prop->coords.y + 40.0f, opBoardTutorial_Prop->coords.z);
    HuParticleFlagSet(sparkle, 0, 1);
    HuAudFXPlay(0x2E4);
    HuPrcSleep(30);
    for (scale = 1.0f; scale >= 0.0f; scale -= 0.1f) {
        for (i = 0; i < 4; i++) {
            HuVecCopyXYZ(&opBoardTutorial_Player[i]->player_obj->scale, scale, 1.0f, scale);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        MBModelDispOff(opBoardTutorial_Player[i]->player_obj);
    }
    HuParticleFlagSet(sparkle, 1, 0);
    HuPrcSleep(20);
    for (i = 0, scale = 1.0f; scale < 10.0f; i++) {
        HuVecCopyXYZ(&opBoardTutorial_Prop->scale, scale, scale, scale);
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
    MBModelKill(opBoardTutorial_Prop);
    MBModelKill(shadow);
    omDelObj(bob);
}

extern s16 opBoardTutorial_MessageWindow;

// Makes Tumble hop, then reopens the message window at another height.
void opBoardTutorial_TumbleHop(Object *tumble) {
    HuPrcSleep(5);
    tumble->velocity.y = 20.0f;
    tumble->velocity.z = -2.5f;
    HuPrcSleep(10);
    tumble->velocity.y = 0.0f;
    tumble->velocity.z = 0.0f;
    HuWinStyledKill(opBoardTutorial_MessageWindow);
    opBoardTutorial_MessageWindow = HuWinStyledCreate(0x4B, 0x9F, 0x10);
    HuWinMesPalSet(opBoardTutorial_MessageWindow, 4, 0, 0xE0, 0xE0);
    HuWinMesSpeedSet(opBoardTutorial_MessageWindow, 0);
}

#include "../ovl_80_shared_board/EE660.h"
#include "../ovl_80_shared_board/101840.h"
#include "../ovl_80_shared_board/106A50.h"
#include "../ovl_80_shared_board/ECA50.h"
#include "../ovl_80_shared_board/F5B90.h"
extern s32 D_80100D90_shared_board;
extern Object *opBoardTutorial_Tumble;
extern s16 opBoardTutorial_TumbleMotion[7];
void *MgPlayerMotionLoad(s32, s32, s32);
void MBDiceValForceSet(s32, s32);
void opBoardTutorial_SortPlayersByTurn(void);

// Everyone hits a dice block with a preset number and Tumble announces the order. diceValue is
// 1 for a player yet to jump, 2 while jumping and 0 once done, then the numbers rolled.
void opBoardTutorial_PlayTurnOrder(void) {
    s32 diceValue[4];
    s32 hitTimer[4];
    s32 order[4];
    u8 faceNo[4] = { 3, 6, 5, 0 };
    void *helpWin;
    s32 i;
    s32 j;

    MBDiceInit();
    MBDiceValInit();
    for (i = 0; i < 4; i++) {
        if (i != 0) {
            D_80100D90_shared_board = 0;
        }
        MBDiceBlockCreate(i);
        MBDiceNumberSprCreate(i);
    }
    MBDiceTurnOrderSet();
    HuPrcSleep(20);
    HuWinMesSet(opBoardTutorial_MessageWindow, 0x1601, -1, -1);
    HuWinStyledOpen(opBoardTutorial_MessageWindow, 1);
    MBWinAllPadInputWait(opBoardTutorial_MessageWindow);
    HuWinStyledClose(opBoardTutorial_MessageWindow, 1);
    helpWin = MgPlayerMotionLoad(2, 0xBE, 1);
    for (i = 0; i < 4; i++) {
        switch (i) {
            case 0:
                j = (rand8() & 3) + 2;
                break;
            case 1:
                j = (rand8() & 3) + 6;
                break;
            case 2:
                j = 10;
                break;
            case 3:
                j = 1;
                break;
            default:
                j = 5;
                break;
        }
        MBDiceValForceSet(i, j);
    }
    for (i = 0; i < 4; i++) {
        diceValue[i] = 1;
        hitTimer[i] = 0;
    }
    HuPrcSleep(20);
    while (1) {
        for (i = 0; i < 4; i++) {
            if (diceValue[i] == 1) {
                diceValue[i] = 2;
                MBMotionSet(opBoardTutorial_Player[i]->player_obj, 2, 0);
                MBMotionEndShiftSet(opBoardTutorial_Player[i]->player_obj, -1, 2);
            } else if (diceValue[i] == 2) {
                if (++hitTimer[i] == 5) {
                    MBDiceBlockHit(i);
                    diceValue[i] = 0;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (diceValue[i] != 0) {
                break;
            }
        }
        if (i == 4) {
            break;
        }
        HuPrcVSleep();
    }
    MBHelpWinKill(helpWin);
    HuPrcSleep(20);
    for (i = 0; i < 4; i++) {
        diceValue[i] = MBDiceValGet(i);
        order[i] = i;
    }
    for (i = 0; i < 4; i++) {
        for (j = i; j < 4; j++) {
            if (diceValue[i] < diceValue[j]) {
                s32 tmp = diceValue[i];
                diceValue[i] = diceValue[j];
                diceValue[j] = tmp;
                tmp = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        GwPlayer[order[i]].turn = i;
        MBDiceNumberObjKill(i);
    }
    opBoardTutorial_SortPlayersByTurn();
    MBStatusInit();
    opBoardTutorial_HudCreatedF = 1;
    for (i = 0; i < 4; i++) {
        MBStatusDispSideSet(i, 1);
    }
    HuPrcSleep(5);
    HuWinMesPalSet(opBoardTutorial_MessageWindow, 4, 0, 0xFF, 0xFF);
    HuWinMesSet(opBoardTutorial_MessageWindow, 0x1602, -1, -1);
    HuWinStyledOpen(opBoardTutorial_MessageWindow, 1);
    MBWinAllPadInputWait(opBoardTutorial_MessageWindow);
    for (i = 0; i < 4; i++) {
        s32 mes[4] = { 0x1603, 0x1604, 0x1605, 0x1606 };

        opBoardTutorial_SetTumbleFace(opBoardTutorial_Tumble->omObj1->model[0], opBoardTutorial_TumbleMotion[faceNo[i]]);
        HuWinMesSet(opBoardTutorial_MessageWindow, mes[i], -1, -1);
        if (i != 0) {
            HuWinStyledOpen(opBoardTutorial_MessageWindow, 1);
        }
        MBWinAllPadInputWait(opBoardTutorial_MessageWindow);
        HuWinStyledClose(opBoardTutorial_MessageWindow, 1);
        CharFXPlayPlayer(0x274, i);
        MBMotionShiftSetQuick(opBoardTutorial_Player[i]->player_obj, 3, 0);
        MBMotionEndShiftSet(opBoardTutorial_Player[i]->player_obj, -1, 2);
        MBDiceNumberKill(order[i]);
        if (i == 2) {
            opBoardTutorial_TumbleHop(opBoardTutorial_Tumble);
        }
        MBStatusDispMoveSet(i + 10);
        while (MBStatusMoveCheck()) {
            HuPrcVSleep();
        }
        HuPrcSleep(20);
    }
    opBoardTutorial_SetTumbleFace(opBoardTutorial_Tumble->omObj1->model[0], opBoardTutorial_TumbleMotion[0]);
}

void MBBackLoad(s32);
extern Vec opBoardTutorial_TumblePos;
extern Vec opBoardTutorial_StarPos;
extern Vec opBoardTutorial_StandPos[4];
void opBoardTutorial_PlayTurnOrder(void);

// Shows the players appearing next to Tumble and the Millennium Star, then the speech and the
// turn order.
void opBoardTutorial_PlayOpening(void) {
    s16 swirl[4];
    s32 i;
    s32 j;
    f32 scale;

    MBBackKill();
    MBBackLoad(0x16);
    MBCameraNearFarSet(1000.0f, 10000.0f);
    opBoardTutorial_Tumble = MBModelCreate(0x3B, NULL);
    HuVecCopy3F(&opBoardTutorial_Tumble->coords, &opBoardTutorial_TumblePos);
    HuVecCopyXYZ(&opBoardTutorial_Tumble->scale, 0.9f, 0.9f, 0.9f);
    opBoardTutorial_Tumble->rot.x = sindf(10.0f);
    opBoardTutorial_Tumble->rot.z = cosdf(10.0f);
    opBoardTutorial_Tumble->flags |= 1;
    opBoardTutorial_MessageWindow = HuWinStyledCreate(0x4B, 0xC5, 0x10);
    HuWinMesSpeedSet(opBoardTutorial_MessageWindow, 0);
    opBoardTutorial_TumbleMotion[0] = opBoardTutorial_CreateTumbleFaceAnim(opBoardTutorial_Tumble->omObj1->model[0], 0xA007E, "c204n_0_DEF");
    opBoardTutorial_TumbleMotion[1] = opBoardTutorial_LoadFaceMotion(0xA007F);
    opBoardTutorial_TumbleMotion[2] = opBoardTutorial_LoadFaceMotion(0xA0080);
    opBoardTutorial_TumbleMotion[3] = opBoardTutorial_LoadFaceMotion(0xA0081);
    opBoardTutorial_TumbleMotion[4] = opBoardTutorial_LoadFaceMotion(0xA0082);
    opBoardTutorial_TumbleMotion[5] = opBoardTutorial_LoadFaceMotion(0xA0083);
    opBoardTutorial_TumbleMotion[6] = opBoardTutorial_LoadFaceMotion(0xA0084);
    opBoardTutorial_SetTumbleFace(opBoardTutorial_Tumble->omObj1->model[0], opBoardTutorial_TumbleMotion[0]);
    opBoardTutorial_Prop = MBModelCreate(0x3A, NULL);
    HuAuraCreateDefault(opBoardTutorial_Prop->omObj1->model[0]);
    HuVecCopy3F(&opBoardTutorial_Prop->coords, &opBoardTutorial_StarPos);
    opBoardTutorial_Prop->velocity.x = 1000.0f;
    for (j = 0; j < 4; j++) {
        HuVecCopy3F(&opBoardTutorial_Player[j]->player_obj->coords, &opBoardTutorial_StandPos[j]);
        swirl[j] = opBoardTutorial_CreateSwirl(0xB0004, 0x689);
    }
    WipeColorSet(0xFF, 0xFF, 0xFF);
    WipeCreateIn(0xB, 0x10);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    HuAudFXPlay(0x2DB);
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 4; j++) {
            opBoardTutorial_SpawnSwirlParticle(swirl[j], opBoardTutorial_Player[j]->player_obj->coords.x,
                                          opBoardTutorial_Player[j]->player_obj->coords.y + 50.0f,
                                          opBoardTutorial_Player[j]->player_obj->coords.z);
        }
        HuPrcVSleep();
    }
    for (scale = 0.0f; scale <= 1.0f; scale += 0.1f) {
        for (j = 0; j < 4; j++) {
            MBModelDispOn(opBoardTutorial_Player[j]->player_obj);
            HuVecCopyXYZ(&opBoardTutorial_Player[j]->player_obj->scale, scale, 1.0f, scale);
        }
        HuPrcVSleep();
    }
    for (j = 0; j < 4; j++) {
        HuVecCopyXYZ(&opBoardTutorial_Player[j]->player_obj->scale, 1.0f, 1.0f, 1.0f);
    }
    HuPrcSleep(20);
    HuAudSeqPlay(0xB);
    HuWinMesSet(opBoardTutorial_MessageWindow, 0x1600, -1, -1);
    HuWinStyledOpen(opBoardTutorial_MessageWindow, 1);
    MBWinAllPadInputWait(opBoardTutorial_MessageWindow);
    HuWinStyledClose(opBoardTutorial_MessageWindow, 1);
    opBoardTutorial_PlayTurnOrder();
    HuWinMesSet(opBoardTutorial_MessageWindow, 0x1607, -1, -1);
    HuWinStyledOpen(opBoardTutorial_MessageWindow, 1);
    MBWinAllPadInputWait(opBoardTutorial_MessageWindow);
    HuWinStyledClose(opBoardTutorial_MessageWindow, 1);
    HuWinStyledKill(opBoardTutorial_MessageWindow);
}

// Process: runs the arrival and the opening, then asks to leave.
void opBoardTutorial_Main(void) {
    opBoardTutorial_PlayArrival();
    opBoardTutorial_PlayOpening();
    D_800D530C_main = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Frees everything and leaves once the fade has finished.
void opBoardTutorial_ExitAfterFade(void) {
    if (WipeStatGet() == 0) {
        opBoardTutorial_CloseBack();
        opBoardTutorial_CloseBoard();
        HuWinAllKill();
        if (opBoardTutorial_HudCreatedF != 0) {
            MBStatusClose();
        }
        omOvlReturnEx(1);
    }
}

// Start the fade out when the script asks for it.
void opBoardTutorial_WatchEnd(omObjData *obj) {
    if (D_800D530C_main != 0) {
        WipeCreateOut(2, 20);
        obj->func = (void *)opBoardTutorial_ExitAfterFade;
    }
}

// Sets up the shared board systems.
void opBoardTutorial_InitBoard(void) {
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBSprSetInit();
}

// Frees the shared board systems.
void opBoardTutorial_CloseBoard(void) {
    MBSprSetCloseAll();
    MBMotionEndShiftClose();
    func_800F27C4_shared_board();
    MBModelClose();
}

// Set up the camera, light and background.
void opBoardTutorial_InitView(void) {
    Hu3DCamInit(1);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    MBBackDataInit((u32)hvq_data_ROM_START);
    MBBackLoad(0x15);
}

// Free the background.
void opBoardTutorial_CloseBack() {
    MBBackKill();
    MBBackClose();
}
