#include "common.h"
#include "majinLamp.h"

// Overlay entry: sets up the cameras and the board data and starts the ride.
void majinLamp_OverlayMain(void) {
    majinLamp_PlayerNo = GwSystem.current_player_index;
    omInitObjMan(0x50, 0x50);
    majinLamp_InitCameras();
    majinLamp_InitBoard();
    HuWinInit();
    omAddPrcObj(majinLamp_MainProc, 0x300, 0x4000, 0);
    omAddObj(0x1000, 0, 0, -1, majinLamp_CheckExit);
}

// Empties the list of tween objects. Nothing calls it.
void majinLamp_ClearTweens(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        majinLamp_Tweens[i] = NULL;
    }
}

// Deletes the listed tween objects that have status bit 4 set. Nothing calls it.
void majinLamp_KillStoppedTweens(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        omObjData *obj = majinLamp_Tweens[i];

        if (obj == NULL) {
            continue;
        }
        if (obj->func == majinLamp_UpdateMoveTween || obj->func == majinLamp_UpdateArcTween || obj->func == majinLamp_UpdateTurnTween) {
            if (majinLamp_Tweens[i]->stat & 4) {
                majinLamp_Tweens[i]->data = NULL;
                omDelObj(majinLamp_Tweens[i]);
            }
        }
    }
}

// Moves a model, or a player when there is no model, one step toward the target.
// work[0] is the player, work[1] the frames left, trans the target and scale the step per frame.
void majinLamp_UpdateMoveTween(omObjData *tween) {
    Object *model = tween->data;

    tween->work[1]--;
    if (model == NULL) {
        if (tween->work[1] == 0) {
            GwPlayer[tween->work[0]].player_obj->coords.x = tween->trans.x;
            GwPlayer[tween->work[0]].player_obj->coords.y = tween->trans.y;
            GwPlayer[tween->work[0]].player_obj->coords.z = tween->trans.z;
            omDelObj(tween);
            return;
        }
        GwPlayer[tween->work[0]].player_obj->coords.x += tween->scale.x;
        GwPlayer[tween->work[0]].player_obj->coords.y += tween->scale.y;
        GwPlayer[tween->work[0]].player_obj->coords.z += tween->scale.z;
        return;
    }
    if (tween->work[1] == 0) {
        model->coords.x = tween->trans.x;
        model->coords.y = tween->trans.y;
        model->coords.z = tween->trans.z;
        tween->data = NULL;
        omDelObj(tween);
        return;
    }
    model->coords.x += tween->scale.x;
    model->coords.y += tween->scale.y;
    model->coords.z += tween->scale.z;
}

// Starts a straight move to dest that takes the given number of frames.
omObjData *majinLamp_CreateMoveTween(s32 player, Vec *dest, s32 frames, Object *model) {
    omObjData *tween = omAddObj(0x1000, 0, 0, -1, majinLamp_UpdateMoveTween);
    s32 i;

    tween->work[0] = player;
    tween->work[1] = frames;
    tween->trans.x = dest->x;
    tween->trans.y = dest->y;
    tween->trans.z = dest->z;
    if (model == NULL) {
        tween->scale.x = (dest->x - GwPlayer[player].player_obj->coords.x) / frames;
        tween->scale.y = (dest->y - GwPlayer[player].player_obj->coords.y) / frames;
        tween->scale.z = (dest->z - GwPlayer[player].player_obj->coords.z) / frames;
    } else {
        tween->scale.x = (dest->x - model->coords.x) / frames;
        tween->scale.y = (dest->y - model->coords.y) / frames;
        tween->scale.z = (dest->z - model->coords.z) / frames;
    }
    tween->data = model;
    for (i = 0; i < 32; i++) {
        if (majinLamp_Tweens[i] == NULL) {
            majinLamp_Tweens[i] = tween;
            break;
        }
    }
    return tween;
}

#define MJL_ARC(o, f) (sinf((f32)(o)->work[1] * 180.0f / (f32)(o)->work[2] * M_DTOR) * (o)->rot.f - sinf((f32)((o)->work[1] + 1) * 180.0f / (f32)(o)->work[2] * M_DTOR) * (o)->rot.f)

// Like the move tween, with a half sine wave added to the path. rot holds how far the curve
// bulges on each axis, and work[2] the total frames.
void majinLamp_UpdateArcTween(omObjData *tween) {
    Object *model = tween->data;

    tween->work[1]--;
    if (model == NULL) {
        if (tween->work[1] == 0) {
            GwPlayer[tween->work[0]].player_obj->coords.x = tween->trans.x;
            GwPlayer[tween->work[0]].player_obj->coords.y = tween->trans.y;
            GwPlayer[tween->work[0]].player_obj->coords.z = tween->trans.z;
            omDelObj(tween);
            return;
        }
        GwPlayer[tween->work[0]].player_obj->coords.x += tween->scale.x;
        GwPlayer[tween->work[0]].player_obj->coords.y += tween->scale.y;
        GwPlayer[tween->work[0]].player_obj->coords.z += tween->scale.z;
        GwPlayer[tween->work[0]].player_obj->coords.x += MJL_ARC(tween, x);
        GwPlayer[tween->work[0]].player_obj->coords.y += MJL_ARC(tween, y);
        GwPlayer[tween->work[0]].player_obj->coords.z += MJL_ARC(tween, z);
    } else {
        if (tween->work[1] == 0) {
            model->coords.x = tween->trans.x;
            model->coords.y = tween->trans.y;
            model->coords.z = tween->trans.z;
            tween->data = NULL;
            omDelObj(tween);
            return;
        }
        model->coords.x += tween->scale.x;
        model->coords.y += tween->scale.y;
        model->coords.z += tween->scale.z;
        model->coords.x += MJL_ARC(tween, x);
        model->coords.y += MJL_ARC(tween, y);
        model->coords.z += MJL_ARC(tween, z);
    }
}

// Starts a curved move. The first argument is a player number when it is 0 or more; a model
// pointer reads as a negative number and moves that model.
omObjData *majinLamp_CreateArcTween(s32 playerOrModel, Vec *dest, s32 frames, Vec *rot) {
    s32 player = -1;
    omObjData *tween = omAddObj(0x1000, 0, 0, -1, majinLamp_UpdateArcTween);
    s32 i;

    if (playerOrModel >= 0) {
        player = playerOrModel;
        playerOrModel = 0;
        tween->work[0] = player;
    }
    tween->work[1] = frames;
    tween->work[2] = frames;
    tween->trans.x = dest->x;
    tween->trans.y = dest->y;
    tween->trans.z = dest->z;
    if (playerOrModel == 0) {
        tween->scale.x = (dest->x - GwPlayer[player].player_obj->coords.x) / frames;
        tween->scale.y = (dest->y - GwPlayer[player].player_obj->coords.y) / frames;
        tween->scale.z = (dest->z - GwPlayer[player].player_obj->coords.z) / frames;
    } else {
        tween->scale.x = (dest->x - ((Object *)playerOrModel)->coords.x) / frames;
        tween->scale.y = (dest->y - ((Object *)playerOrModel)->coords.y) / frames;
        tween->scale.z = (dest->z - ((Object *)playerOrModel)->coords.z) / frames;
    }
    tween->rot.x = rot->x;
    tween->rot.y = rot->y;
    tween->rot.z = rot->z;
    tween->data = (void *)playerOrModel;
    for (i = 0; i < 32; i++) {
        if (majinLamp_Tweens[i] == NULL) {
            majinLamp_Tweens[i] = tween;
            break;
        }
    }
    return tween;
}

// Turns a model or a player one step toward the final direction. scale.y is the current angle
// in degrees and scale.x the step per frame.
void majinLamp_UpdateTurnTween(omObjData *tween) {
    Object *model = tween->data;

    tween->work[1]--;
    if (model == NULL) {
        if (tween->work[1] == 0) {
            GwPlayer[tween->work[0]].player_obj->rot.x = tween->rot.x;
            GwPlayer[tween->work[0]].player_obj->rot.y = tween->rot.y;
            GwPlayer[tween->work[0]].player_obj->rot.z = tween->rot.z;
            omDelObj(tween);
            return;
        }
        tween->scale.y += tween->scale.x;
        GwPlayer[tween->work[0]].player_obj->rot.x = sinf(tween->scale.y * (M_PI / 180.0));
        GwPlayer[tween->work[0]].player_obj->rot.y = 0.0f;
        GwPlayer[tween->work[0]].player_obj->rot.z = cosf(tween->scale.y * (M_PI / 180.0));
    } else {
        if (tween->work[1] == 0) {
            model->rot.x = tween->rot.x;
            model->rot.y = tween->rot.y;
            model->rot.z = tween->rot.z;
            tween->data = NULL;
            omDelObj(tween);
            return;
        }
        tween->scale.y += tween->scale.x;
        model->rot.x = sinf(tween->scale.y * (M_PI / 180.0));
        model->rot.y = 0.0f;
        model->rot.z = cosf(tween->scale.y * (M_PI / 180.0));
    }
}

// Starts turning toward a point, going the shorter way round.
omObjData *majinLamp_CreateTurnTween(s32 player, Vec *point, s32 frames, Object *model) {
    Vec dir;
    omObjData *tween;
    f32 start;
    f32 end;
    s32 i;

    if (model == NULL) {
        MBVecDirGet(&GwPlayer[player].player_obj->coords, point, &dir);
    } else {
        MBVecDirGet(&model->coords, point, &dir);
    }
    tween = omAddObj(0x1000, 0, 0, -1, majinLamp_UpdateTurnTween);
    tween->work[0] = player;
    tween->work[1] = frames;
    tween->rot.x = dir.x;
    tween->rot.y = dir.y;
    tween->rot.z = dir.z;
    if (model == NULL) {
        start = MBVecAngleGet(&GwPlayer[player].player_obj->rot);
        end = MBVecAngleGet(&dir);
        if (end < start) {
            if (start - end >= 180.0f) {
                end += 360.0f;
            }
        } else if (end - start >= 180.0f) {
            start += 360.0f;
        }
    } else {
        start = MBVecAngleGet(&model->rot);
        end = MBVecAngleGet(&dir);
        if (end < start) {
            if (start - end >= 180.0f) {
                end += 360.0f;
            }
        } else if (end - start >= 180.0f) {
            start += 360.0f;
        }
    }
    tween->scale.y = start;
    tween->scale.x = (end - start) / frames;
    tween->data = model;
    for (i = 0; i < 32; i++) {
        if (majinLamp_Tweens[i] == NULL) {
            majinLamp_Tweens[i] = tween;
            break;
        }
    }
    return tween;
}

// Scrolls the background texture, and the second one once BgOutF is set.
void majinLamp_ScrollBackground(omObjData *scroll) {
    Hu3DModelObjTexScrollSet(majinLamp_BgModel->omObj1->model[0], 0, scroll->trans.x, 64, 64, "bg_in", 0);
    scroll->trans.x += 1.0f;
    if (majinLamp_BgOutF != 0) {
        Hu3DModelObjTexScrollSet(majinLamp_BgModel->omObj1->model[0], 0, scroll->trans.y, 64, 64, "bg_out", 0);
        scroll->trans.y += 1.0f;
    }
    if (scroll->trans.x >= 64.0f) {
        scroll->trans.x -= 64.0f;
    }
    if (scroll->trans.y >= 64.0f) {
        scroll->trans.y -= 64.0f;
    }
    if (scroll->trans.x <= -64.0f) {
        scroll->trans.x += 64.0f;
    }
    if (scroll->trans.y <= -64.0f) {
        scroll->trans.y += 64.0f;
    }
}

// While SwayF is set, sways the genie from side to side. While FollowPosF is set, keeps the
// player on top of it, and while FollowRotF is set, turns the player the same way.
void majinLamp_UpdateRide(MajinLampBob *ride) {
    if (majinLamp_SwayF != 0) {
        majinLamp_Genie->velocity.x = sindf(ride->angle) * 30.0f;
        ride->angle += 2.0f;
        if (ride->angle >= 360.0f) {
            ride->angle -= 360.0f;
        }
    }
    if (majinLamp_FollowPosF != 0) {
        majinLamp_Player->player_obj->velocity.x = majinLamp_RideHeight * majinLamp_Genie->scale.x + majinLamp_Genie->velocity.x;
        HuVecCopy3F(&majinLamp_Player->player_obj->coords, &majinLamp_Genie->coords);
        HuVecCopy3F(&majinLamp_Player->player_obj->scale, &majinLamp_Genie->scale);
    }
    if (majinLamp_FollowRotF != 0) {
        majinLamp_Player->player_obj->rot.x = majinLamp_Genie->rot.x;
        majinLamp_Player->player_obj->rot.z = majinLamp_Genie->rot.z;
    }
}

const MajinLampMotTbl majinLamp_GenieMotFiles = { { 0x000200A4, 0x000300A4, 0x000700A4, 0x000400A4, 0x000500A4, 0x000600A4, 0x000800A4, 0x0009001B } };
const MajinLampMotTbl majinLamp_PlayerMotFiles = { { 0x000200AB, 0x000300AB, 0x000700AB, 0x000400AB, 0x000500AB, 0x000600AB, 0x000800AB, 0x00090027 } };

// First scene: the genie appears and the player jumps on.
void majinLamp_ExecArrival(void) {
    void *sprFile;
    omObjData *rideObj;
    f32 speed;
    f32 angle;
    s32 i;

    majinLamp_SprGrpId = HuSprGrpCreate(1, 5);
    sprFile = DataRead(0x1301BF);
    majinLamp_SprId = HuSprResRead(sprFile);
    DataClose(sprFile);
    HuSprResSet(majinLamp_SprGrpId, 0, majinLamp_SprId, 0);
    HuSprPriSet(majinLamp_SprGrpId, 0, 10);
    HuSprAnmModeSet(majinLamp_SprGrpId, 0, 1);
    HuSprAttrSet(majinLamp_SprGrpId, 0, 0x5000);
    HuSprPosSet(majinLamp_SprGrpId, 0, 160, 120);
    HuSprScaleSet(majinLamp_SprGrpId, 0, 50.0f, 50.0f);
    majinLamp_Player = MBPlayerGet(majinLamp_PlayerNo);
    MBPlayerModelCreate(majinLamp_PlayerNoLow, D_80101734_shared_board[GwPlayer[majinLamp_PlayerNo].chr], 2);
    ({
        MajinLampMotTbl mot[2];

        mot[0] = majinLamp_GenieMotFiles;
        mot[1] = majinLamp_PlayerMotFiles;
        majinLamp_MotionId[0] = HuCharTexAnimLoad(majinLamp_Player->player_obj->omObj1->model[0], 2, GwPlayer[majinLamp_PlayerNo].chr, mot[0].file[GwPlayer[majinLamp_PlayerNo].chr]);
        majinLamp_MotionId[1] = HuSprAnimDataLoad(mot[1].file[GwPlayer[majinLamp_PlayerNo].chr]);
        HuCharTexAnimStart(majinLamp_Player->player_obj->omObj1->model[0], 2, GwPlayer[majinLamp_PlayerNo].chr, majinLamp_MotionId[0]);
    });
    MBPlayerMotionSet(majinLamp_PlayerNo, 4, 2);
    HuVecCopyXYZ(&majinLamp_Player->player_obj->coords, 150.0f, -100.0f, 3000.0f);
    majinLamp_Player->player_obj->flags |= 1;
    majinLamp_Genie = MBModelCreate(0x25, NULL);
    HuVecCopyXYZ(&majinLamp_Genie->coords, -150.0f, -50.0f, 3000.0f);
    rideObj = omAddObj(0x1000, 0, 0, -1, (void (*)(omObjData *))majinLamp_UpdateRide);
    rideObj->rot.y = 0.0f;
    rideObj->scale.x = 0.0f;
    D_800C9930_main = HuAudSubSeqPlay(60);
    HuAudFXPlay(0x129);
    WipeColorSet(255, 255, 255);
    WipeCreateIn(11, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    MBPlayerMotionShiftSet(majinLamp_PlayerNo, -1, 0, 10, 2);
    HuPrcSleep(15);
    MBDlgResultWinExec(0x3A17);
    majinLamp_SwayF = 0;
    speed = 20.0f;
    while (majinLamp_Genie->velocity.x < 1000.0f) {
        majinLamp_Genie->velocity.x += speed;
        speed += 5.0f;
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&majinLamp_Genie->coords, -1600.0f, -100.0f, 1600.0f);
    majinLamp_SwayF = 1;
    HuMtxRotXF(HmfModelData[majinLamp_Genie->omObj1->model[0]].mtx, 60.0f);
    majinLamp_Genie->rot.x = sindf(45.0f);
    majinLamp_Genie->rot.z = cosdf(45.0f);
    speed = 50.0f;
    while (majinLamp_Genie->coords.x < 0.0f) {
        majinLamp_Genie->coords.x += speed * 2.0f;
        majinLamp_Genie->coords.z += speed * 2.0f;
        speed -= 1.6f;
        if (speed <= 5.0f) {
            speed = 5.0f;
        }
        HuPrcVSleep();
    }
    MBPlayerMotionSet(majinLamp_PlayerNo, 2, 0);
    {
        Vec land = { 0.0f, -90.0f, 3200.0f };

        MBPlayerPosMoveCreate(&majinLamp_Player->player_obj->coords, &land, &majinLamp_Player->player_obj->coords, 20);
        majinLamp_Player->player_obj->velocity.y = 30.0f;
        majinLamp_Player->player_obj->velocity.z = -2.5f;
        HuPrcSleep(20);
        majinLamp_Player->player_obj->velocity.y = majinLamp_Player->player_obj->velocity.z = 0.0f;
        majinLamp_RideHeight = majinLamp_Player->player_obj->coords.y - majinLamp_Genie->coords.y - 15.0f;
        majinLamp_FollowPosF = 1;
        majinLamp_FollowRotF = 1;
        MBPlayerMotionSet(majinLamp_PlayerNo, -1, 2);
        {
            Vec look = { 500.0f, 0.0f, 4000.0f };

            majinLamp_CreateTurnTween(majinLamp_PlayerNo, &look, 5, NULL);
            HuPrcSleep(5);
            MBDlgWinExecY(-1, 0x3A18, 40);
            HuAudFXPlay(0x12B);
            {
                Vec away = { 200.0f, 200.0f, 5000.0f };
                Vec arc = { 0.0f, 0.0f, -200.0f };

                majinLamp_CreateTurnTween(0, &away, 30, majinLamp_Genie);
                majinLamp_CreateArcTween((s32)majinLamp_Genie, &away, 30, &arc);
            }
        }
    }
    angle = 60.0f;
    for (i = 0; i < 30; i++) {
        HuMtxRotXF(HmfModelData[majinLamp_Genie->omObj1->model[0]].mtx, angle);
        HuMtxRotXF(HmfModelData[majinLamp_Player->player_obj->omObj1->model[0]].mtx, angle - 60.0f);
        angle -= 2.0f;
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    WipeColorSet(255, 255, 255);
    WipeCreateOut(11, 2);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    MBModelDispOff(majinLamp_Player->player_obj);
    MBModelDispOff(majinLamp_Genie);
    HuSprAlphaSet(majinLamp_SprGrpId, 0, 0);
}

// Second scene: the flight over the scrolling background.
void majinLamp_ExecFlight(void) {
    Vec prev[2];
    Vec move[2];
    s16 soundNo;
    s32 i;

    majinLamp_BgModel = MBModelFileCreate(0x1301F6, -1, 1.0f, 0.0f, NULL);
    HuVecCopyXYZ(&majinLamp_BgModel->scale, 2.0f, 2.0f, 2.0f);
    Hu3DModelVtxBufferCopy(majinLamp_BgModel->omObj1->model[0]);
    Hu3DMotionSpeedSet(majinLamp_BgModel->omObj1->model[0], 0.25f);
    HuVecCopyXYZ(&majinLamp_BgModel->scale, 4.0f, 4.0f, 4.0f);
    Hu3DModelCameraSet(majinLamp_BgModel->omObj1->model[0], 2);
    omAddObj(0x1000, 0, 0, -1, majinLamp_ScrollBackground);
    majinLamp_Cam0Fov = 45.0f;
    majinLamp_Cam1Fov = 100.0f;
    majinLamp_Cam1Near = 10.0f;
    majinLamp_Cam1Far = 20000.0f;
    HuMtxRotXF(HmfModelData[majinLamp_Genie->omObj1->model[0]].mtx, 60.0f);
    HuMtxRotXF(HmfModelData[majinLamp_Player->player_obj->omObj1->model[0]].mtx, 0.0f);
    HuVecCopy3F(&majinLamp_Player->player_obj->coords, &majinLamp_PathPos[0]);
    HuVecCopy3F(&majinLamp_Genie->coords, &majinLamp_PathPos[0]);
    MBMotionSet(majinLamp_Player->player_obj, -1, 2);
    MBVecForwardSet(&majinLamp_Player->player_obj->rot);
    MBVecForwardSet(&majinLamp_Genie->rot);
    majinLamp_RideHeight = 0.0f;
    majinLamp_FollowPosF = 1;
    majinLamp_FollowRotF = 1;
    WipeColorSet(255, 255, 255);
    WipeCreateIn(11, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    soundNo = HuAudFXPlay(0x12A);
    MBModelDispOn(majinLamp_Player->player_obj);
    MBModelDispOn(majinLamp_Genie);
    for (i = 0; i <= 180; i += 2) {
        HuVecCopy3F(&prev[0], &majinLamp_Player->player_obj->coords);
        HuVecCopy3F(&majinLamp_Player->player_obj->coords, &majinLamp_PathPos[0]);
        HuVecSubtract(&move[0], &majinLamp_PathPos[2], &majinLamp_PathPos[0]);
        HuVecMulScalar(&move[0], sindf(i / 2), &move[0]);
        HuVecAdd(&majinLamp_Player->player_obj->coords, &move[0], &majinLamp_Player->player_obj->coords);
        move[1].x = -sindf(i * 2) * (500 - i);
        move[1].y = -sindf(i * 2) * (300 - i);
        move[1].z = 0.0f;
        HuVecAdd(&majinLamp_Player->player_obj->coords, &move[1], &majinLamp_Player->player_obj->coords);
        MBVecDirGet(&prev[0], &majinLamp_Player->player_obj->coords, &majinLamp_Player->player_obj->rot);
        HuVecCopy3F(&majinLamp_Genie->coords, &majinLamp_Player->player_obj->coords);
        HuVecCopy3F(&majinLamp_Genie->rot, &majinLamp_Player->player_obj->rot);
        HuPrcVSleep();
    }
    majinLamp_BgOutF = 1;
    majinLamp_FollowRotF = 0;
    MBVecForwardSet(&move[1]);
    HuVecCopy3F(&move[0], &majinLamp_Player->player_obj->rot);
    HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&majinLamp_Player->player_obj->rot, &move[1], &majinLamp_Player->player_obj->rot, 10));
    HuPrcChildWait();
    HuSndSeStop(soundNo);
    CharFXPlayPlayer(0x2BD, majinLamp_PlayerNoLow);
    HuCharTexAnimStart(majinLamp_Player->player_obj->omObj1->model[0], 2, GwPlayer[majinLamp_PlayerNo].chr, majinLamp_MotionId[1]);
    MBPlayerMotionSet(majinLamp_PlayerNo, 5, 2);
    HuPrcSleep(50);
    MBVecDirGet(&majinLamp_Player->player_obj->coords, &majinLamp_PathPos[3], &move[0]);
    HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&majinLamp_Player->player_obj->rot, &move[0], &majinLamp_Player->player_obj->rot, 10));
    HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&majinLamp_Genie->rot, &move[0], &majinLamp_Genie->rot, 10));
    HuPrcChildWait();
    majinLamp_FollowRotF = 1;
    HuPrcSleep(10);
    HuAudFXPlay(0x12B);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&majinLamp_Player->player_obj->coords, &majinLamp_PathPos[3], &majinLamp_Player->player_obj->coords, 20));
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&majinLamp_Genie->coords, &majinLamp_PathPos[3], &majinLamp_Genie->coords, 20));
    HuPrcSleep(10);
    WipeColorSet(255, 255, 255);
    WipeCreateOut(11, 20);
    HuPrcChildWait();
}

// Plays both scenes, then asks to leave.
void majinLamp_MainProc(void) {
    majinLamp_ExecArrival();
    majinLamp_ExecFlight();
    D_800D530C_main = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Frees everything and returns to the board once the fade has finished.
void majinLamp_ExitAfterFade(omObjData *obj) {
    if (WipeStatGet() == 0) {
        majinLamp_ExitStub();
        majinLamp_Close();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Waits for D_800D530C_main, then switches to the exit.
void majinLamp_CheckExit(omObjData *obj) {
    if (D_800D530C_main != 0) {
        obj->func = majinLamp_ExitAfterFade;
    }
}

// Sets up the board models and dialogs.
void majinLamp_InitBoard(void) {
    MBModelInit();
    MBPlayerModelInit();
}

// Frees the flash sprite and the board data.
void majinLamp_Close(void) {
    HuSprKill(majinLamp_SprId);
    HuSprGrpKill(majinLamp_SprGrpId);
    func_800F27C4_shared_board();
    MBModelClose();
}

// Applies both camera settings every frame.
void majinLamp_UpdateCameras(void) {
    while (TRUE) {
        Hu3DCamSetPerspective(0, majinLamp_Cam0Fov, majinLamp_Cam0Near, majinLamp_Cam0Far);
        Hu3DCamSetPositionOrientation(0, &majinLamp_Cam0Pos, &majinLamp_Cam0Target, &majinLamp_Cam0Up);
        Hu3DCamUpdateMtx(0);
        Hu3DCamSetPerspective(1, majinLamp_Cam1Fov, majinLamp_Cam1Near, majinLamp_Cam1Far);
        Hu3DCamSetPositionOrientation(1, &majinLamp_Cam1Pos, &majinLamp_Cam1Target, &majinLamp_Cam1Up);
        Hu3DCamUpdateMtx(1);
        HuPrcVSleep();
    }
}

// Sets up the two cameras.
void majinLamp_InitCameras(void) {
    Hu3DCamInit(2);
    majinLamp_CameraProc = omAddPrcObj(majinLamp_UpdateCameras, 0x1001, 0, 0);
    omPrcSetStatBit(majinLamp_CameraProc, 0x80);
    HuVecCopyXYZ(&majinLamp_Cam0Pos, 0.0f, 0.0f, 5000.0f);
    HuVecCopyXYZ(&majinLamp_Cam0Target, 0.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&majinLamp_Cam0Up, 0.0f, 1.0f, 0.0f);
    Hu3DCamSetPerspective(0, majinLamp_Cam0Fov, majinLamp_Cam0Near, majinLamp_Cam0Far);
    Hu3DCamSetPositionOrientation(0, &majinLamp_Cam0Pos, &majinLamp_Cam0Target, &majinLamp_Cam0Up);
    Hu3DCamUpdateMtx(0);
    HuVecCopyXYZ(&majinLamp_Cam1Pos, 0.0f, 0.0f, 5000.0f);
    HuVecCopyXYZ(&majinLamp_Cam1Target, 0.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&majinLamp_Cam1Up, 0.0f, 1.0f, 0.0f);
    Hu3DCamSetPerspective(1, majinLamp_Cam1Fov, majinLamp_Cam1Near, majinLamp_Cam1Far);
    Hu3DCamSetPositionOrientation(1, &majinLamp_Cam1Pos, &majinLamp_Cam1Target, &majinLamp_Cam1Up);
    Hu3DCamUpdateMtx(1);
}

// Empty. Called before leaving.
void majinLamp_ExitStub(void) {
}
