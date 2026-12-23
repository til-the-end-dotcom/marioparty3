#include "common.h"
#include "../ovl_80_shared_board/FA250.h"
#include "../ovl_80_shared_board/EE660.h"
#include "../ovl_80_shared_board/101840.h"
#include "../ovl_80_shared_board/106A50.h"
#include "../ovl_80_shared_board/113520.h"
#include "../ovl_80_shared_board/ECA50.h"
#include "../ovl_80_shared_board/F5B90.h"
#include "../ovl_80_shared_board/FFB10.h"
#include "opBoard.h"

// Overlay entry: sets up the board data and the players' motions.
void opBoard_OverlayMain(void) {
    s32 i;
    s32 j;

    opBoard_BoardNo = GwSystem.current_board_index;
    omInitObjMan(0x32, 0x32);
    opBoard_InitView();
    opBoard_InitBoard();
    MBModelShadowHeightSet(1000.0f);
    HuWinInit();
    omAddPrcObj(opBoard_MainProc, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, opBoard_CheckExit);

    for (i = 1; i < 8; i++) {
        for (j = 0; j < opBoard_MotionFiles[0]; j++) {
            opBoard_CharMotions[i][j + 1] = HuCharDataIdGet(i, opBoard_MotionFiles[j + 1]);
        }
    }
    omSysObjInit();
}

// Creates a swirling particle model.
s16 opBoard_CreateSwirl(s32 file, s32 flags) {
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
    HuParticleSetup(model, -1, 0, opBoard_UpdateSwirl);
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
s32 opBoard_SpawnSwirlParticle(s16 model, f32 x, f32 y, f32 z) {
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
void opBoard_UpdateSwirl(s16 model) {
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
void opBoard_SwapPlayers(s32 playerA, s32 playerB) {
    GW_PLAYER *a;
    GW_PLAYER *b;
    void *tmp;

    a = MBPlayerGet(playerA);
    b = MBPlayerGet(playerB);
    tmp = HuMemMemoryAllocPerm(0x38U);
    bcopy(a, tmp, 0x38);
    bcopy(b, a, 0x38);
    bcopy(tmp, b, 0x38);
    HuMemMemoryFreePerm(tmp);
}

// Reorders the players so that their index matches their turn.
void opBoard_SortPlayersByTurn(void) {
    s32 i;
    s32 j;

    for (i = 3; i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (GwPlayer[j].turn > GwPlayer[j + 1].turn) {
                opBoard_SwapPlayers(j, j + 1);
            }
        }
    }
}

// After a skip: frees the intro's objects once the fade has finished.
void opBoard_SkipCleanup(omObjData *obj) {
    s32 i;

    if (WipeStatGet() == 0) {
        if (opBoard_Sparkle != -1) {
            HuParticleEmitterKill(opBoard_Sparkle);
            opBoard_Sparkle = -1;
        }
        if (opBoard_SceneModel != NULL) {
            MBModelKill(opBoard_SceneModel);
            opBoard_SceneModel = NULL;
        }
        if (opBoard_ShadowModel != NULL) {
            MBModelKill(opBoard_ShadowModel);
            opBoard_ShadowModel = NULL;
        }
        if (opBoard_BobObj != NULL) {
            omDelObj(opBoard_BobObj);
            opBoard_BobObj = NULL;
        }
        if (opBoard_IntroProc != NULL) {
            omDelPrcObj(opBoard_IntroProc);
            opBoard_IntroProc = NULL;
        }
        if (opBoard_LogoSpr != 0) {
            MBSprSetKill(opBoard_LogoSpr);
            opBoard_LogoSpr = 0;
        }
        if (opBoard_NameSpr != 0) {
            MBSprSetKill(opBoard_NameSpr);
            opBoard_NameSpr = 0;
        }
        for (i = 0; i < 4; i++) {
            MBModelDispOff(opBoard_Players[i]->player_obj);
        }
        omDelObj(obj);
    }
}

// Skips the intro when a human player presses Start.
void opBoard_CheckSkip(omObjData *obj) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (!(GwPlayer[i].stat & 1) && (D_800C9520_main[GwPlayer[i].pad] & 0x1000)) {
            break;
        }
    }
    if (i != 4) {
        opBoard_SkipF = 1;
        WipeColorSet(0xFF, 0xFF, 0xFF);
        WipeCreateOut(0xB, 0x10);
        HuAudSeqFadeOut(0x20);
        HuSndSeFadeOutAll(0x20);
        obj->func = opBoard_SkipCleanup;
    }
}

// Bobs the platform and the players on it.
void opBoard_UpdatePlatformBob(omObjData *bob) {
    s32 i;

    opBoard_SceneModel->coords.y = sindf(bob->rot.x) * 5.0f + bob->rot.z;
    for (i = 0; i < 4; i++) {
        opBoard_Players[i]->player_obj->coords.y = opBoard_SceneModel->coords.y;
    }
    bob->rot.x += bob->rot.y;
    if (bob->rot.x >= 360.0f) {
        bob->rot.x -= 360.0f;
    }
}

// Bounces in the board's logo, then shows its name under it.
void opBoard_ShowBoardLogo(void) {
    s32 logoFiles[6] = { 0x130016, 0x130017, 0x130018, 0x130019, 0x13001A, 0x13001B };
    s32 nameFiles[6] = { 0x13001C, 0x13001D, 0x13001E, 0x13001F, 0x130020, 0x130021 };
    void *data;
    f32 scale;
    f32 angle;

    HuPrcSleep(10);
    opBoard_LogoSpr = MBSprSetCreate(1, 0);
    data = DataRead(logoFiles[GwSystem.current_board_index]);
    opBoard_LogoSpr->model[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(opBoard_LogoSpr->spriteGroup, 0, opBoard_LogoSpr->model[0], 0);
    HuSprPriSet(opBoard_LogoSpr->spriteGroup, 0, 10);
    HuSprAttrSet(opBoard_LogoSpr->spriteGroup, 0, 0);
    HuSprPosSet(opBoard_LogoSpr->spriteGroup, 0, 160, 100);
    HuSprScaleSet(opBoard_LogoSpr->spriteGroup, 0, 0.0f, 0.0f);
    scale = 0.5f;
    for (angle = 0.0f; angle <= 720.0f; angle += 45.0f) {
        HuSprScaleSet(opBoard_LogoSpr->spriteGroup, 0, sindf(angle) * scale + 1.0f, sindf(angle) * scale + 1.0f);
        scale -= 0.03125f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    HuSprScaleSet(opBoard_LogoSpr->spriteGroup, 0, 1.0f, 1.0f);
    opBoard_NameSpr = MBSprSetCreate(1, 0);
    data = DataRead(nameFiles[GwSystem.current_board_index]);
    opBoard_NameSpr->model[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(opBoard_NameSpr->spriteGroup, 0, opBoard_NameSpr->model[0], 0);
    HuSprPriSet(opBoard_NameSpr->spriteGroup, 0, 9);
    HuSprAttrSet(opBoard_NameSpr->spriteGroup, 0, 0);
    HuSprPosSet(opBoard_NameSpr->spriteGroup, 0, 160, 70);
    HuPrcSleep(75);
    MBSprSetKill(opBoard_NameSpr);
    MBSprSetKill(opBoard_LogoSpr);
    opBoard_NameSpr = NULL;
    opBoard_LogoSpr = NULL;
}

// The platform comes down with the players, who then vanish into it.
void opBoard_ExecIntro(void) {
    s32 i;
    f32 shadowScale;
    f32 scale;

    for (i = 0; i < 4; i++) {
        opBoard_Players[i] = MBPlayerGet(i);
        MBPlayerModelCreate(i, opBoard_CharMotions[GwPlayer[i].chr], 2);
        HuVecCopy3F(&opBoard_Players[i]->player_obj->coords, &opBoard_PlayerRidePos[i]);
        MBModelTempAllocFree(opBoard_Players[i]->player_obj);
        opBoard_Players[i]->stat |= 4;
    }
    opBoard_SceneModel = MBModelFileCreate(0x1301FE, -1, 1.0f, 0.0f, NULL);
    opBoard_ShadowModel = MBModelFileCreate(0x1301FD, -1, 1.0f, 0.0f, NULL);
    HuVecCopy3F(&opBoard_SceneModel->coords, &opBoard_PlatformPos);
    HuVecCopy3F(&opBoard_ShadowModel->coords, &opBoard_PlatformPos);
    opBoard_ShadowModel->coords.y = 0.0f;
    HuVecCopyXYZ(&opBoard_ShadowModel->scale, opBoard_ShadowModel->coords.y, opBoard_ShadowModel->coords.y, opBoard_ShadowModel->coords.y);
    opBoard_Sparkle = HuParticleEmitterCreate(0xB0004, 0x6A9);
    HuParticleEmitterParamSet(opBoard_Sparkle, 2.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(opBoard_Sparkle, 40.0f);
    HuParticleFlagSet(opBoard_Sparkle, 1, 0);
    MBBackTPLvlSet(0x80);
    WipeCreateIn(2, 0x10);
    HuPrcSleep(17);
    opBoard_SkipObj = omAddObj(0x1000, 0, 0, -1, opBoard_CheckSkip);
    HuAudSeqPlay(0x6E);
    opBoard_ShowBoardLogo();
    for (i = 0x80; i < 0x100; i += 8) {
        MBBackTPLvlSet(i);
        HuPrcVSleep();
    }
    MBBackTPLvlSet(0xFF);
    HuAudFXPlay(0x2ED);
    while (opBoard_SceneModel->coords.y >= 10.0f) {
        opBoard_SceneModel->coords.y -= 3.0f;
        for (i = 0; i < 4; i++) {
            opBoard_Players[i]->player_obj->coords.y -= 3.0f;
        }
        {
            Vec *sc = &opBoard_ShadowModel->scale;
            shadowScale = 1.0f - opBoard_SceneModel->coords.y / 250.0f;
            HuVecCopyXYZ(sc, shadowScale, shadowScale, shadowScale);
        }
        HuPrcVSleep();
    }
    opBoard_BobObj = omAddObj(0x1000, 0, 0, -1, opBoard_UpdatePlatformBob);
    opBoard_BobObj->rot.x = 180.0f;
    opBoard_BobObj->rot.y = 5.0f;
    opBoard_BobObj->rot.z = opBoard_SceneModel->coords.y;
    HuPrcSleep(30);
    HuParticleEmitterPosSet(opBoard_Sparkle, opBoard_SceneModel->coords.x, opBoard_SceneModel->coords.y + 40.0f, opBoard_SceneModel->coords.z);
    HuParticleFlagSet(opBoard_Sparkle, 0, 1);
    HuAudFXPlay(0x2E4);
    HuPrcSleep(30);
    for (scale = 1.0f; scale >= 0.0f; scale -= 0.1f) {
        for (i = 0; i < 4; i++) {
            HuVecCopyXYZ(&opBoard_Players[i]->player_obj->scale, scale, 1.0f, scale);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        MBModelDispOff(opBoard_Players[i]->player_obj);
    }
    HuParticleFlagSet(opBoard_Sparkle, 1, 0);
    HuPrcSleep(20);
    if (opBoard_SkipF) {
        HuPrcSleep(-1);
    } else {
        omDelObj(opBoard_SkipObj);
        opBoard_SkipObj = NULL;
    }
    for (i = 0, scale = 1.0f; scale < 10.0f; i++) {
        HuVecCopyXYZ(&opBoard_SceneModel->scale, scale, scale, scale);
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
    HuParticleEmitterKill(opBoard_Sparkle);
    opBoard_Sparkle = -1;
    MBModelKill(opBoard_SceneModel);
    opBoard_SceneModel = NULL;
    MBModelKill(opBoard_ShadowModel);
    opBoard_ShadowModel = NULL;
    omDelObj(opBoard_BobObj);
    opBoard_BobObj = NULL;
    omDelPrcObj(NULL);
}

// Dice blocks for the turn order, then tells each player their place. While the blocks are up,
// diceValue is 1 for a player yet to jump, 2 while jumping and 0 once done. Then it holds the
// numbers rolled.
void opBoard_ExecTurnOrder(void) {
    s32 diceValue[4];
    s32 hitTimer[4];
    s32 comWait[4];
    s32 order[4];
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
    helpWin = MgPlayerMotionLoad(2, 0xBE, 1);
    for (i = 0; i < 4; i++) {
        diceValue[i] = 1;
        hitTimer[i] = 0;
        comWait[i] = rand8() % 30 + 5;
    }
    while (1) {
        for (i = 0; i < 4; i++) {
            comWait[i]--;
            if (diceValue[i] == 1) {
                if ((GwPlayer[i].stat & 1) ? comWait[i] <= 0 : (D_800C9520_main[GwPlayer[i].pad] & 0x8000)) {
                    diceValue[i] = 2;
                    MBMotionSet(opBoard_Players[i]->player_obj, 2, 0);
                    MBMotionEndShiftSet(opBoard_Players[i]->player_obj, -1, 2);
                }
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
    opBoard_SortPlayersByTurn();
    MBStatusInit();
    opBoard_HudCreatedF = 1;
    for (i = 0; i < 4; i++) {
        MBStatusDispSideSet(i, 1);
    }
    HuPrcSleep(5);
    for (i = 0; i < 4; i++) {
        s32 mes[4] = { 0x1812, 0x1813, 0x1814, 0x1815 };

        MBMotionShiftSet(opBoard_SceneModel, 0, 0, 5, 2);
        MBDlgWinInsertCreateAny(-1, mes[i], mbCharNameMesTbl[GwPlayer[i].chr], 0, 0, 0, 0);
        MBDlgWinClose();
        MBDlgWinKill();
        MBMotionShiftSet(opBoard_SceneModel, -1, 0, 5, 2);
        CharFXPlayPlayer(0x274, i);
        MBMotionShiftSetQuick(opBoard_Players[i]->player_obj, 3, 0);
        MBMotionEndShiftSet(opBoard_Players[i]->player_obj, -1, 2);
        MBDiceNumberKill(order[i]);
        MBStatusDispMoveSet(i + 10);
        while (MBStatusMoveCheck()) {
            HuPrcVSleep();
        }
        MBPlayerVibrate(i, 3);
        HuPrcSleep(20);
    }
}

// Makes the Millennium Star float up and down around the height in rot.y.
void opBoard_UpdateStarFloat(omObjData *bob) {
    opBoard_SceneModel->velocity.x = sindf(bob->rot.x) * 20.0f + bob->rot.y;
    bob->rot.x += 5.0f;
    if (bob->rot.x >= 360.0f) {
        bob->rot.x -= 360.0f;
    }
}

// Builds a path through points ending in (9999, 9999, 9999), with the time of each segment.
SplinePath *opBoard_CreateSplinePath(Vec *pts, s16 flags) {
    PathInfo *info;
    Vec *a;
    Vec *b;
    PathSeg *seg;
    f32 total;
    f32 dist;
    f32 len;
    f32 end;
    f32 dx;
    f32 dy;
    f32 dz;
    s16 count;
    s16 i;

    info = HuMemAllocTag(sizeof(PathInfo), 0x7918);
    info->flags = flags;
    info->pts = pts;
    a = pts;
    b = pts + 1;
    total = 0.0f;
    count = 0;
    while (b->x != 9999.0f || b->y != 9999.0f || b->z != 9999.0f) {
        dx = b->x - a->x;
        dy = b->y - a->y;
        dz = b->z - a->z;
        total += HuSqrtf(dx * dx + dy * dy + dz * dz);
        count++;
        b++;
        a++;
    }
    if (flags & 1) {
        dx = pts->x - a->x;
        dy = pts->y - a->y;
        dz = pts->z - a->z;
        total += HuSqrtf(dx * dx + dy * dy + dz * dz);
    }
    count = count + 1;
    info->count = count;
    seg = HuMemAllocTag(count * sizeof(PathSeg), 0x7918);
    info->segs = seg;
    a = pts;
    b = pts + 1;
    dist = 0.0f;
    i = 0;
    while (i < count) {
        dx = b->x - a->x;
        dy = b->y - a->y;
        dz = b->z - a->z;
        if ((flags & 1) && i == count - 1) {
            dx = pts->x - a->x;
            dy = pts->y - a->y;
            dz = pts->z - a->z;
        }
        len = HuSqrtf(dx * dx + dy * dy + dz * dz);
        seg->start = dist / total;
        seg->end = end = (dist + len) / total;
        if (end > 1.0f) {
            seg->end = 1.0001f;
        }
        dist += len;
        i++;
        a++;
        b++;
        seg++;
    }
    return (SplinePath *)info;
}

// Gets the point at time t (0 to 1) on a path.
void opBoard_GetSplinePoint(SplinePath *sp, f32 t, Vec *out) {
    f32 p[4];
    f32 k[4];
    f32(*tm)[2];
    Vec *pos;
    f32 *tp;
    s16 i;

    if (t >= 1.0f) {
        out->x = sp->pos[sp->n - 1].x;
        out->y = sp->pos[sp->n - 1].y;
        out->z = sp->pos[sp->n - 1].z;
        return;
    }
    tm = sp->time;
    for (i = 0; i < sp->n; i++, tm++) {
        if (t <= tm[0][0]) {
            break;
        }
    }
    i--;
    if (i < 0) {
        i = 0;
    }
    if (i >= sp->n - 1) {
        i--;
    }
    tm = sp->time;
    if (sp->flags & 1) {
        if (i == 0) {
            k[0] = -(1.0f - tm[sp->n - 1][0]);
        } else {
            k[0] = tm[i - 1][0];
        }
        k[1] = tm[i][0];
        if (i >= sp->n - 1) {
            k[2] = tm[sp->n - 1][1];
        } else {
            k[2] = tm[i + 1][0];
        }
        if (i + 1 >= sp->n - 1) {
            k[3] = tm[sp->n - 1][1];
        } else {
            k[3] = tm[i + 2][0];
        }
        pos = sp->pos;
        if (i == 0) {
            p[0] = pos[sp->n - 1].x;
        } else {
            p[0] = pos[i - 1].x;
        }
        p[1] = pos[i].x;
        if (i >= sp->n - 1) {
            p[2] = pos[0].x;
        } else {
            p[2] = pos[i + 1].x;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[0].x;
        } else {
            p[3] = pos[i + 2].x;
        }
        out->x = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[sp->n - 1].y;
        } else {
            p[0] = pos[i - 1].y;
        }
        p[1] = pos[i].y;
        if (i >= sp->n - 1) {
            p[2] = pos[0].y;
        } else {
            p[2] = pos[i + 1].y;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[0].y;
        } else {
            p[3] = pos[i + 2].y;
        }
        out->y = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[sp->n - 1].z;
        } else {
            p[0] = pos[i - 1].z;
        }
        p[1] = pos[i].z;
        if (i >= sp->n - 1) {
            p[2] = pos[0].z;
        } else {
            p[2] = pos[i + 1].z;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[0].z;
        } else {
            p[3] = pos[i + 2].z;
        }
    } else {
        if (i == 0) {
            k[0] = -1.0f;
        } else {
            k[0] = tm[i - 1][0];
        }
        k[1] = tm[i][0];
        if (i >= sp->n - 1) {
            k[2] = tm[sp->n - 1][1];
        } else {
            k[2] = tm[i + 1][0];
        }
        if (i + 1 >= sp->n - 1) {
            k[3] = tm[sp->n - 1][1];
        } else {
            k[3] = tm[i + 2][0];
        }
        pos = sp->pos;
        if (i == 0) {
            p[0] = pos[0].x;
        } else {
            p[0] = pos[i - 1].x;
        }
        p[1] = pos[i].x;
        if (i >= sp->n - 1) {
            p[2] = pos[sp->n - 1].x;
        } else {
            p[2] = pos[i + 1].x;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[sp->n - 1].x;
        } else {
            p[3] = pos[i + 2].x;
        }
        out->x = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[0].y;
        } else {
            p[0] = pos[i - 1].y;
        }
        p[1] = pos[i].y;
        if (i >= sp->n - 1) {
            p[2] = pos[sp->n - 1].y;
        } else {
            p[2] = pos[i + 1].y;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[sp->n - 1].y;
        } else {
            p[3] = pos[i + 2].y;
        }
        out->y = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[0].z;
        } else {
            p[0] = pos[i - 1].z;
        }
        p[1] = pos[i].z;
        if (i >= sp->n - 1) {
            p[2] = pos[sp->n - 1].z;
        } else {
            p[2] = pos[i + 1].z;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[sp->n - 1].z;
        } else {
            p[3] = pos[i + 2].z;
        }
    }
    out->z = HuCurveInterp(p, k, t);
}

// Frees a path.
void opBoard_FreeSplinePath(SplinePath *path) {
    HuMemFree(path->time);
    HuMemFree(path);
}

// The players arrive on the board, the Millennium Star explains it, the turn order is decided
// and everyone gets 10 coins. In story mode the explanation differs, and on every board but the
// last a model also flies in along opBoard_StampPath.
void opBoard_ExecExplanation(void) {
    s32 bg[6] = { 4, 7, 10, 13, 16, 19 };
    Vec dir[4];
    s16 swirls[4];
    omObjData *starObj;
    s32 i;
    s32 j;
    f32 f;
    f32 t;

    MBBackKill();
    MBBackLoad(bg[GwSystem.current_board_index]);
    MBCameraNearFarSet(1000.0f, 10000.0f);
    opBoard_SceneModel = MBModelCreate(0x3A, &opBoard_MillenniumStarMotions);
    HuAuraCreateDefault(opBoard_SceneModel->omObj1->model[0]);
    HuVecCopy3F(&opBoard_SceneModel->coords, &opBoard_MillenniumStarPos);
    opBoard_SceneModel->velocity.x = 1000.0f;
    opBoard_Sparkle = HuParticleEmitterCreate(0xB0004, 0x6A9);
    HuParticleEmitterParamSet(opBoard_Sparkle, 10.0f, 20.0f, 10.0f);
    HuParticleEmitterWidthSet(opBoard_Sparkle, 300.0f);
    HuParticleFlagSet(opBoard_Sparkle, 1, 0);
    for (i = 0; i < 4; i++) {
        HuVecCopy3F(&opBoard_Players[i]->player_obj->coords, &opBoard_PlayerFrontPos[i]);
        swirls[i] = opBoard_CreateSwirl(0xB0004, 0x689);
    }
    WipeColorSet(0xFF, 0xFF, 0xFF);
    WipeCreateIn(0xB, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuAudFXPlay(0x2DB);
    for (j = 0; j < 20; j++) {
        for (i = 0; i < 4; i++) {
            opBoard_SpawnSwirlParticle(swirls[i], opBoard_Players[i]->player_obj->coords.x, opBoard_Players[i]->player_obj->coords.y + 50.0f, opBoard_Players[i]->player_obj->coords.z);
            if (j == 0) {
                MBPlayerVibrate((s16)i, 1);
            }
        }
        HuPrcVSleep();
    }
    for (f = 0.0f; f <= 1.0f; f += 0.1f) {
        for (i = 0; i < 4; i++) {
            MBModelDispOn(opBoard_Players[i]->player_obj);
            HuVecCopyXYZ(&opBoard_Players[i]->player_obj->scale, f, 1.0f, f);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        HuVecCopyXYZ(&opBoard_Players[i]->player_obj->scale, 1.0f, 1.0f, 1.0f);
    }
    HuParticleFlagSet(opBoard_Sparkle, 1, 0);
    HuPrcSleep(20);
    j = 0;
    HuParticleEmitterParamSet(opBoard_Sparkle, 10.0f, 20.0f, 15.0f);
    HuParticleEmitterWidthSet(opBoard_Sparkle, 300.0f);
    HuParticleFlagSet(opBoard_Sparkle, 0, 1);
    HuAudFXPlay(0x157);
    while (opBoard_SceneModel->velocity.x >= 400.0f) {
        opBoard_SceneModel->velocity.x -= 10.0f;
        HuParticleEmitterPosSet(opBoard_Sparkle, opBoard_SceneModel->coords.x, opBoard_SceneModel->velocity.x - 100.0f, opBoard_SceneModel->coords.z);
        j++;
        if (j == 20) {
            for (i = 0; i < 4; i++) {
                MBVecDirGet(&opBoard_Players[i]->player_obj->coords, &opBoard_PlayerSidePos[i], &opBoard_Players[i]->player_obj->rot);
                MBPlayerPosMoveCreate(&opBoard_Players[i]->player_obj->coords, &opBoard_PlayerSidePos[i], &opBoard_Players[i]->player_obj->coords, 20);
                MBMotionSet(opBoard_Players[i]->player_obj, 1, 2);
            }
        }
        if (j == 40) {
            for (i = 0; i < 4; i++) {
                MBVecDirGet(&opBoard_Players[i]->player_obj->coords, &opBoard_SceneModel->coords, &dir[i]);
                MBVecTurnCreate(&opBoard_Players[i]->player_obj->rot, &dir[i], &opBoard_Players[i]->player_obj->rot, 10);
                MBMotionShiftSet(opBoard_Players[i]->player_obj, -1, 0, 5, 2);
            }
        }
        HuPrcVSleep();
    }
    starObj = omAddObj(0x1000, 0, 0, -1, opBoard_UpdateStarFloat);
    starObj->rot.y = opBoard_SceneModel->velocity.x;
    starObj->rot.x = 180.0f;
    HuAudSeqPlay(0xD);
    HuAudFXPlay(0x159);
    if (GwSystem.playMode & 4) {
        s32 msg[6] = { 0x1800, 0x1802, 0x1804, 0x1806, 0x1808, 0x180A };

        MBMotionShiftSet(opBoard_SceneModel, 0, 0, 5, 2);
        MBDlgWinInsertCreateAny(-1, msg[GwSystem.current_board_index], mbCharNameMesTbl[GwStory.unk1], 0, 0, 0, 0);
        MBDlgWinNextWaitAny();
        MBDlgWinNextWaitAny();
        if (GwSystem.current_board_index == 5) {
            MBDlgWinNextWaitAny();
        }
        MBDlgWinClose();
        MBDlgWinKill();
        MBMotionShiftSet(opBoard_SceneModel, -1, 0, 5, 2);
        {
            s32 mdl[6] = { 0x1D0003, 0x1D0004, 0x1D0005, 0x1D0006, 0x1D0007, 0x1D0008 };

            if (GwSystem.current_board_index != 5) {
                SplinePath *path;
                s16 trail;
                Vec pos;
                s32 k;

                opBoard_StampModel = MBModelFileCreate(mdl[GwSystem.current_board_index], -1, 1.0f, 0, 0);
                path = opBoard_CreateSplinePath(opBoard_StampPath, 0);
                trail = HuParticleEmitterCreate(0xB0004, 0x6A9);
                HuParticleEmitterParamSet(trail, 4.0f, 20.0f, 4.0f);
                HuParticleEmitterWidthSet(trail, 60.0f);
                HuParticleFlagSet(trail, 1, 1);
                Hu3DModelAttrChange(trail, 4, 0);
                HuAudFXPlay(0x215);
                for (k = 0; k < 50; k++) {
                    t = k * 0.02f;
                    opBoard_GetSplinePoint(path, t * t, &pos);
                    HuVecCopy3F(&opBoard_StampModel->coords, &pos);
                    HuParticleEmitterPosSet(trail, pos.x, pos.y - 50.0f, pos.z);
                    HuPrcVSleep();
                }
                opBoard_FreeSplinePath(path);
            }
            {
                s32 msg2[6] = { 0x1801, 0x1803, 0x1805, 0x1807, 0x1809, 0x180B };

                if (GwSystem.current_board_index != 5) {
                    MBMotionShiftSet(opBoard_SceneModel, 0, 0, 5, 2);
                    MBDlgWinInsertCreateAny(-1, msg2[GwSystem.current_board_index], 0, 0, 0, 0, 0);
                    MBDlgWinNextWaitAny();
                    MBDlgWinClose();
                    MBDlgWinKill();
                    MBMotionShiftSet(opBoard_SceneModel, -1, 0, 5, 2);
                }
            }
        }
    } else {
        {
            s32 msg3[6] = { 0x180C, 0x180D, 0x180E, 0x180F, 0x1810, 0x1811 };

            MBMotionShiftSet(opBoard_SceneModel, 0, 0, 5, 2);
            MBDlgWinInsertCreateAny(-1, msg3[GwSystem.current_board_index], 0, 0, 0, 0, 0);
            MBDlgWinNextWaitAny();
            MBDlgWinNextWaitAny();
            MBDlgWinClose();
            MBDlgWinKill();
            MBMotionShiftSet(opBoard_SceneModel, -1, 0, 5, 2);
        }
    }
    for (i = 0; i < 4; i++) {
        MBVecDirGet(&opBoard_Players[i]->player_obj->coords, &opBoard_PlayerFrontPos[i], &opBoard_Players[i]->player_obj->rot);
        HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&opBoard_Players[i]->player_obj->coords, &opBoard_PlayerFrontPos[i], &opBoard_Players[i]->player_obj->coords, 20));
        MBMotionSet(opBoard_Players[i]->player_obj, 1, 2);
    }
    HuPrcChildWait();
    for (i = 0; i < 4; i++) {
        f32 ang[4] = { 5.0f, 0.0f, 0.0f, -5.0f };

        dir[i].x = sindf(ang[i]);
        dir[i].z = cosdf(ang[i]);
        dir[i].y = 0.0f;
        HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&opBoard_Players[i]->player_obj->rot, &dir[i], &opBoard_Players[i]->player_obj->rot, 10));
        MBMotionShiftSet(opBoard_Players[i]->player_obj, -1, 0, 5, 2);
    }
    HuPrcChildWait();
    opBoard_ExecTurnOrder();
    MBMotionShiftSet(opBoard_SceneModel, 0, 0, 5, 2);
    MBDlgWinInsertCreateAny(-1, 0x1816, 0, 0, 0, 0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    MBMotionShiftSet(opBoard_SceneModel, -1, 0, 5, 2);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            MBCoinTakeCreate(i, 10);
        } else {
            MBCoinTakeCreateSound(i, 10, 0);
        }
        MBMotionShiftSetQuick(opBoard_Players[i]->player_obj, 4, 0);
    }
    HuPrcSleep(60);
    for (i = 0; i < 4; i++) {
        MBMotionShiftSetQuick(opBoard_Players[i]->player_obj, -1, 2);
    }
    MBMotionShiftSet(opBoard_SceneModel, 0, 0, 5, 2);
    MBDlgWinInsertCreateAny(-1, 0x1817, 0, 0, 0, 0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    MBMotionShiftSet(opBoard_SceneModel, -1, 0, 5, 2);
    HuParticleEmitterKill(opBoard_Sparkle);
}

// Plays the intro and the explanation, then asks to leave.
void opBoard_MainProc(void) {
    opBoard_IntroProc = omAddPrcObj(opBoard_ExecIntro, 0x300, 0x2000, 0);
    HuPrcChildLink(HuPrcCurrentGet(), opBoard_IntroProc);
    HuPrcChildWait();
    opBoard_ExecExplanation();
    D_800D530C_main = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Frees everything and leaves once the fade has finished.
void opBoard_ExitAfterFade(void) {
    if (WipeStatGet() == 0) {
        opBoard_CloseBack();
        opBoard_CloseBoard();
        HuWinAllKill();
        if (opBoard_HudCreatedF != 0) {
            MBStatusClose();
        }
        omOvlReturnEx(1);
    }
}

// Waits for D_800D530C_main, then starts the fade.
void opBoard_CheckExit(omObjData *exitObj) {
    if (D_800D530C_main != 0) {
        WipeCreateOut(2, 20);
        HuAudSeqFadeOut(60);
        exitObj->func = (void *)opBoard_ExitAfterFade;
    }
}

// Sets up the shared board systems.
void opBoard_InitBoard(void) {
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBSprSetInit();
}

// Frees the shared board systems.
void opBoard_CloseBoard(void) {
    MBSprSetCloseAll();
    MBMotionEndShiftClose();
    func_800F27C4_shared_board();
    MBModelClose();
}

// Sets up the camera and background.
void opBoard_InitView(void) {
    s32 bgFiles[] = { 3, 6, 9, 0xC, 0xF, 0x12 };

    Hu3DCamInit(1);
    MBBackDataInit((u32)hvq_data_ROM_START);
    MBBackLoad(bgFiles[GwSystem.current_board_index]);
}

// Frees the background.
void opBoard_CloseBack() {
    MBBackKill();
    MBBackClose();
}
