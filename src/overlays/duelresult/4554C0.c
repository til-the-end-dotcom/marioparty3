#include "common.h"
#include "../ovl_81_name/ovl_81.h"
#include "duelResult.h"
// Declared here because this file uses the return value and passes plain pointers.
void *duelResult_CreateFirework(s32);
void duelResult_SetFireworkPicture(void *, u32);
void duelResult_SetFireworkTarget(void *, f32, f32, f32);
void duelResult_SetFireworkStart(void *, f32, f32, f32);
void duelResult_SetFireworkRiseTime(void *, s16);
void duelResult_SetFireworkFlags(void *, s32, s32);
s16 duelResult_GetFireworkFlags(void *);
void duelResult_SetFireworkBurstTime(void *, s16);

extern s16 kakusiMasuItemHis[10];

// Overlay entry: sets up the processes and loads the player motions.
void duelResult_OverlayMain(void) {
    s32 i;
    u32 j;

    duelResult_BoardIndex = GwSystem.current_board_index;
    omInitObjMan(0x32, 0x32);
    duelResult_InitScene();
    duelResult_InitBoardSystems();
    MBDModelShadowScaleBaseSet(700.0f);
    MBDModelScaleBaseSet(1.6f);
    HuWinInit();
    omAddPrcObj(duelResult_MainProc, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, duelResult_UpdateWatchEnd);

    for (i = 1; i < 8; i++) {
        for (j = 0; j < duelResult_OpeningMotionFiles[0]; j++) {
            duelResult_OpeningMotionTables[i][j + 1] = HuCharDataIdGet(i, duelResult_OpeningMotionFiles[j + 1]);
        }
    }

    for (i = 1; i < 8; i++) {
        for (j = 0; j < duelResult_ResultMotionFiles[0]; j++) {
            duelResult_ResultMotionTables[i][j + 1] = HuCharDataIdGet(i, duelResult_ResultMotionFiles[j + 1]);
        }
    }
}

// Swings a value of the host in a sine wave, likely a bob.
void duelResult_UpdateHostBob(omObjData *obj) {
    duelResult_Host->velocity.x = sindf(obj->rot.x) * obj->rot.z;
    obj->rot.x += obj->rot.y;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
}

// Opening: panels slide in and the host takes in both players.
void duelResult_PlayOpening(void) {
    s16 hostMotions[5];
    Vec dst[4];
    UnkBoard4 *spr[2];
    DuelResultFiles4 files;
    DuelResultPos4 posA;
    DuelResultPos4 posB;
    DuelResultHeights ofs;
    s32 i;
    s32 j;
    void *data;
    omObjData *bob;
    s16 model;
    s16 m;
    DuelResultPart *part;
    f32 base;
    f32 s;

    files = duelResult_PanelFiles;
    posA = duelResult_PanelPosLeft;
    posB = duelResult_PanelPosRight;
    ofs = duelResult_CharHeights;
    spr[0] = MBDSprSetCreate(4, 2);
    for (i = 0; i < 4; i++) {
        data = DataRead(files.file[i]);
        spr[0]->unk_0C[i] = HuSprResRead(data);
        HuSprResSet(spr[0]->unk_0A, i, spr[0]->unk_0C[i], 0);
        HuSprPriSet(spr[0]->unk_0A, i, 1);
        HuSprAttrSet(spr[0]->unk_0A, i, 0);
        HuSprPosSet(spr[0]->unk_0A, i, posA.pos[i][0], posA.pos[i][1]);
        DataClose(data);
    }
    spr[1] = MBDSprSetCreate(4, 2);
    for (i = 0; i < 4; i++) {
        data = DataRead(files.file[i]);
        spr[1]->unk_0C[i] = HuSprResRead(data);
        HuSprResSet(spr[1]->unk_0A, i, spr[0]->unk_0C[i], 0);
        HuSprPriSet(spr[1]->unk_0A, i, 1);
        HuSprAttrSet(spr[1]->unk_0A, i, 1);
        HuSprPosSet(spr[1]->unk_0A, i, posB.pos[i][0], posB.pos[i][1]);
        DataClose(data);
    }
    for (i = 0; i < 2; i++) {
        duelResult_Players[i] = MBDGetPlayerStruct(i);
        MBDPlayerModelCreate(i, (u32 *)duelResult_OpeningMotionTables[GwPlayer[i].chr], 2);
        HuVecCopy3F(&duelResult_Players[i]->player_obj->coords, &duelResult_OpeningPlayerPos);
        duelResult_Players[i]->player_obj->flags |= 1;
        duelResult_Players[i]->stat |= 4;
        MBDModelTempAllocFree(duelResult_Players[i]->player_obj);
    }
    WipeCreateIn(2, 16);
    HuPrcSleep(17);
    MBDBackTPLvlSet(0);
    HuAudFXPlay(0x173);
    for (i = 0; i < 160; i += 3) {
        HuSprPosSet(spr[0]->unk_0A, 0, i + posA.pos[0][0], posA.pos[0][1]);
        HuSprPosSet(spr[1]->unk_0A, 0, posB.pos[0][0] - i, posB.pos[0][1]);
        HuPrcVSleep();
    }
    MBDSprSetKill(spr[0]);
    MBDSprSetKill(spr[1]);
    HuPrcSleep(10);
    MBDBackTPLvlSet(0xFF);
    duelResult_Host = MBDModelCreate(0x3B, NULL);
    HuAuraCreateDefault(duelResult_Host->omObj1->model[0]);
    MBDModelTempAllocFree(duelResult_Host);
    HuVecCopy3F(&duelResult_Host->coords, &duelResult_HostOpeningPos);
    bob = omAddObj(0x1000, 0, 0, -1, duelResult_UpdateHostBob);
    bob->rot.y = 10.0f;
    bob->rot.z = 20.0f;
    model = ModelRead3(0x13015B, 0x4026A9);
    for (i = 0; i < 5; i++) {
        hostMotions[i] = ModelReadTemp(duelResult_HostMotionFiles[i]);
    }
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelRotSet(model, 0.0f, -45.0f, 0.0f);
    Hu3DModelScaleSet(model, 1.6f, 1.6f, 1.6f);
    Hu3DMotionCopyAll(model, hostMotions[1]);
    Hu3DMotionAttrChange(model, 2, 1);
    HuPrcSleep(10);
    for (i = 0; i < 2; i++) {
        MBDMotionSet(duelResult_Players[i]->player_obj, 0, 2);
        HuVecCopyXYZ(&dst[i], 0.0f, 0.0f, 0.0f);
        MBDVecDirGet(&dst[i], &duelResult_Players[i]->player_obj->coords, &duelResult_Players[i]->player_obj->rot);
        dst[i].y += ofs.height[GwPlayer[i].chr];
        duelResult_Players[i]->player_obj->coords.y += ofs.height[GwPlayer[i].chr] - 80.0f;
        MBDPlayerPosMoveCreate(&duelResult_Players[i]->player_obj->coords, &dst[i], &duelResult_Players[i]->player_obj->coords, 20);
        for (j = 0; j < 20; j++) {
            HuVecCopyXYZ(&duelResult_Players[i]->player_obj->scale, (20.0f - j) / 40.0f + 0.5f, (20.0f - j) / 40.0f + 0.5f, (20.0f - j) / 40.0f + 0.5f);
            HuPrcVSleep();
            if (j == 18) {
                Hu3DMotionAttrChange(model, 1, 0);
                switch (i) {
                    case 0:
                        HuAudFXPlay(0x164);
                        break;
                    case 1:
                        HuAudFXPlay(0x165);
                        break;
                }
            }
        }
        MBDModelDispOff(duelResult_Players[i]->player_obj);
        HuPrcSleep(9);
    }
    HuAudFXPlay(0x168);
    Hu3DMotionAttrChange(model, 3, 0);
    HuPrcSleep(52);
    Hu3DMotionAttrChange(model, 0, 1);
    m = duelResult_Host->omObj1->model[0];
    Hu3DMotionTrackOff(m, HmfModelData[m].unk02, "l_mayu", 0x4C, 0x47);
    part = Hu3DModelObjGroupGet(duelResult_Host->omObj1->model[0], "l_mayu");
    for (i = 0; i < 30; i += 2) {
        part->unk18 = i;
        HuPrcVSleep();
    }
    HuAudFXPlay(0x174);
    m = duelResult_Host->omObj1->model[0];
    Hu3DMotionTrackOff(m, HmfModelData[m].unk02, "hige", 0x17, 0x46);
    part = Hu3DModelObjGroupGet(duelResult_Host->omObj1->model[0], "hige");
    base = part->unk08;
    for (i = 0; i < 30; i += 2) {
        part->unk08 = sindf(i * 45) * 10.0f + base;
        HuPrcVSleep();
    }
    part->unk08 = base;
    Hu3DMotionAttrChange(model, 3, 0);
    HuPrcSleep(3);
    HuAudFXPlay(0x169);
    for (i = 0; i < 2; i++) {
        CharFXPlayPlayer(0x286, i);
        MBDMotionSet(duelResult_Players[i]->player_obj, 1, 2);
        Hu3DMotionAttrChange(duelResult_Players[i]->player_obj->omObj1->model[0], 2, 1);
        HuVecCopyXYZ(&duelResult_Players[i]->player_obj->coords, 0.0f, 150.0f, 0.0f);
        HuVecCopy3F(&dst[i], &duelResult_OpeningPlayerPos);
        dst[i].y += 400.0f;
        HuMtxRotXF(HmfModelData[duelResult_Players[i]->player_obj->omObj1->model[0]].mtx, -30.0f);
        MBDModelDispOn(duelResult_Players[i]->player_obj);
        MBDPlayerPosMoveCreate(&duelResult_Players[i]->player_obj->coords, &dst[i], &duelResult_Players[i]->player_obj->coords, 5);
        HuAudFXPlay(0x16A);
        for (j = 5; j > 0; j--) {
            HuVecCopyXYZ(&duelResult_Players[i]->player_obj->scale, (5.0f - j) / 10.0f + 0.5f, (5.0f - j) / 10.0f + 0.5f, (5.0f - j) / 10.0f + 0.5f);
            HuPrcVSleep();
        }
    }
    WipeCreateOut(2, 8);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    Hu3DModelKill(model);
    for (i = 0; i < 5; i++) {
        Hu3DModelKill(hostMotions[i]);
    }
    omDelObj(bob);
    HuAuraKill(duelResult_Host->omObj1->model[0]);
    MBDModelKill(duelResult_Host);
    for (i = 0; i < 2; i++) {
        MBDPlayerModelKill(i);
    }
}

// Attaches a texture animation to a model and returns its animation data number.
s16 duelResult_CreateFaceAnim(s16 model, s32 dataNum, char *name) {
    void *data = DataRead(dataNum);
    s32 anim;
    s16 motion;

    anim = HmfAnimCreate(HmfModelData[model].hmf, data, 0, name);
    duelResult_FaceAnimId = anim;
    HmfAnimFlagSet(anim, 1, 1);
    DataClose(data);
    motion = HmfAnimTbl[(s16)anim].unk_00;
    duelResult_FaceAnimSlot = HmfAnimLink(HmfModelData[model].hmf, anim, 0, name);
    Hu3DModelRemakeStatic(model);
    return motion;
}

// Switches the attached texture animation, or stops it with -1.
void duelResult_SetFaceAnim(s16 model, s16 motion) {
    MotionLinkWork *work;

    if (duelResult_FaceAnimSlot != 0xFF) {
        if (motion == -1) {
            HmfAnimHide(HmfModelData[model].hmf);
        } else {
            HmfAnimShow(HmfModelData[model].hmf);
            work = &HmfAnimTbl[duelResult_FaceAnimSlot];
            work->unk_00 = motion;
            work->unk_04 = 0;
            work->unk_0A = 0;
            work->unk_06 = 0;
            work->unk_02 = 0;
        }
    }
}

// Loads another set of texture animation data.
s16 duelResult_LoadFaceAnim(s32 dirAndFile) {
    void *data = DataRead(dirAndFile);
    s16 result = HuAnimDataRead(data);

    DataClose(data);
    return result;
}

// Scrolls the cloud textures of the three background layers.
void duelResult_UpdateSkyScroll(omObjData *obj) {
    Hu3DModelObjTexScrollSet(duelResult_Clouds[0]->omObj1->model[0], obj->trans.x, 0, 0x40, 0x2B, "kumo-endkumo", 0);
    Hu3DModelObjTexScrollSet(duelResult_Clouds[1]->omObj1->model[0], obj->trans.y, 0, 0x40, 0x2B, "kumo-endkumo", 0);
    Hu3DModelObjTexScrollSet(duelResult_Clouds[2]->omObj1->model[0], obj->trans.z, 0, 0x40, 0x2B, "kumo-endkumo", 0);
    obj->trans.x -= 4.0f;
    obj->trans.y -= 2.0f;
    obj->trans.z -= 1.0f;
    if (obj->trans.x >= 64.0f) {
        obj->trans.x -= 64.0f;
    }
    if (obj->trans.y >= 64.0f) {
        obj->trans.y -= 64.0f;
    }
    if (obj->trans.z >= 64.0f) {
        obj->trans.z -= 64.0f;
    }
    if (obj->trans.x <= -64.0f) {
        obj->trans.x += 64.0f;
    }
    if (obj->trans.y <= -64.0f) {
        obj->trans.y += 64.0f;
    }
    if (obj->trans.z <= -64.0f) {
        obj->trans.z += 64.0f;
    }
}

// Spins the two rides until told to stop facing forward.
void duelResult_UpdateRideSpin(omObjData *obj) {
    s32 i;

    for (i = 0; i < 2; i++) {
        duelResult_Rides[i]->rot.x = sindf(obj->rot.x);
        duelResult_Rides[i]->rot.z = cosdf(obj->rot.x);
    }
    if (obj->work[0] == 0) {
        obj->rot.x += 20.0f;
        if (obj->rot.x >= 360.0f) {
            obj->rot.x -= 360.0f;
        }
    } else if (obj->rot.x < 360.0f) {
        obj->rot.x += 20.0f;
    } else {
        obj->rot.x = 360.0f;
    }
}

// Swings one ride out to the side and back.
void duelResult_UpdateRideSwoop(omObjData *obj) {
    Object *o;

    o = duelResult_Rides[obj->work[1]];
    obj->work[0]++;
    o->coords.x += sindf(obj->work[0] * 180.0f / obj->work[2]) * -700.0f;
    o->coords.y += sindf(obj->work[0] * 180.0f / obj->work[2]) * 0.0f;
    o->coords.z += sindf(obj->work[0] * 180.0f / obj->work[2]) * 0.0f;
    if (obj->work[0] == obj->work[2]) {
        omDelObj(obj);
    }
}

// Swings the guide out to the side and back.
void duelResult_UpdateGuideSwoop(omObjData *obj) {
    Object *o;

    o = duelResult_Guide;
    obj->work[0]++;
    o->coords.x += sindf(obj->work[0] * 180.0f / obj->work[2]) * 700.0f;
    o->coords.y += sindf(obj->work[0] * 180.0f / obj->work[2]) * 0.0f;
    o->coords.z += sindf(obj->work[0] * 180.0f / obj->work[2]) * 0.0f;
    if (obj->work[0] == obj->work[2]) {
        omDelObj(obj);
    }
}

// Brings one player onto a ride and bounces them.
void duelResult_PlayerRideProc(void) {
    s32 i;
    s32 j;
    f32 angle;

    i = *(s32 *)HuPrcCurrentGet()->user_data;
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&duelResult_Players[i]->player_obj->coords, &duelResult_PathPoints[i + 2], &duelResult_Players[i]->player_obj->coords, 10));
    MBDMotionSet(duelResult_Players[i]->player_obj, 0, 0);
    angle = 90.0f;
    do {
        sincosdf(angle, &HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[6], &HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[5]);
        HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[9] = -HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[6];
        HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[10] = HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[5];
        HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[1] =
            HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[2] =
                HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[3] =
                    HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[4] =
                        HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[7] =
                            HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[8] =
                                HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[11] =
                                    HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[12] =
                                        HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[13] =
                                            HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[14] = 0.0f;
        HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[0] =
            HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[15] = 1.0f;
        HuPrcVSleep();
        angle -= 9.0f;
    } while (angle > 0.0f);
    sincosdf(0.0f, &HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[6], &HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[5]);
    HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[9] = -HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[6];
    HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[10] = HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[5];
    HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[1] =
        HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[2] =
            HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[3] =
                HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[4] =
                    HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[7] =
                        HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[8] =
                            HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[11] =
                                HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[12] =
                                    HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[13] =
                                        HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[14] = 0.0f;
    HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[0] =
        HmfModelData[duelResult_Rides[1 - i]->omObj1->model[0]].mtx[15] = 1.0f;
    HuAudFXPlay(0x175);
    j = 0;
    angle = 30.0f;
    do {
        HuVecCopyXYZ(&duelResult_Players[i]->player_obj->coords, duelResult_PathPoints[i + 2].x, duelResult_PathPoints[i + 2].y - sindf(angle) * 100.0f + j, duelResult_PathPoints[i + 2].z);
        HuVecCopyXYZ(&duelResult_Rides[1 - i]->coords, duelResult_PathPoints[i + 2].x, duelResult_PathPoints[i + 2].y - sindf(angle) * 100.0f + j, duelResult_PathPoints[i + 2].z);
        j -= 10;
        HuPrcVSleep();
        angle += 10.0f;
    } while (angle <= 180.0f);
    MBDMotionSet(duelResult_Players[i]->player_obj, -1, 2);
    omDelPrcObj(NULL);
}

// Makes a coin number grow and shrink.
void duelResult_PulseCoinCount(omObjData *obj) {
    f32 s;
    s32 i;
    DuelResultSprSlot *slot;

    s = sinf(obj->rot.x * 0.017453292519943295) * 0.3f + 1.0;
    for (i = 0; i < obj->work[1]; i++) {
        slot = duelResult_CoinCountGroups;
        HuSprScaleSet(slot[obj->work[0]].group, i, s, s);
    }
    obj->rot.x += 30.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
}

// Shows both coin numbers and pulses the leader's.
void duelResult_ShowCoinCounts(void) {
    s32 d[3];
    Vec pos;
    Vec2f scr;
    void *data;
    s32 i;
    s32 j;
    s32 n;
    s32 c;

    data = DataRead(0x1301C5);
    duelResult_DigitSpriteFile = HuSprResRead(data);
    DataClose(data);
    for (i = 0; i < 2; i++) {
        *(s32 *)&(duelResult_CoinCountGroups + i)[0] = HuSprGrpCreate(3, 5);
        c = GwPlayer[i].coin;
        if (c >= 100) {
            n = 3;
            d[0] = c / 100;
            c -= d[0] * 100;
            d[1] = c / 10;
            c -= d[1] * 10;
            d[2] = c;
        } else if (c >= 10) {
            n = 2;
            c %= 100;
            d[0] = c / 10;
            c -= d[0] * 10;
            d[1] = c;
        } else {
            n = 1;
            d[0] = c;
        }
        for (j = 0; j < n; j++) {
            HuSprResSet((duelResult_CoinCountGroups + i)[0].group, j, duelResult_DigitSpriteId, 0);
            HuSprAnmModeSet((duelResult_CoinCountGroups + i)[0].group, j, 1);
            HuSprAnmSet((duelResult_CoinCountGroups + i)[0].group, j, d[j], 0);
            HuSprPriSet((duelResult_CoinCountGroups + i)[0].group, j, 0x4790);
            HuSprAttrSet((duelResult_CoinCountGroups + i)[0].group, j, 0x1000);
            HuSprColorSet((duelResult_CoinCountGroups + i)[0].group, j, 0xFF, 0xFF, 0);
            if (j == 0) {
                pos.x = GwPlayer[i].player_obj->coords.x;
                pos.y = GwPlayer[i].player_obj->coords.y + 280.0f;
                pos.z = GwPlayer[i].player_obj->coords.z;
                MBDCamera3Dto2D(&pos, &scr);
                HuSprPosSet((duelResult_CoinCountGroups + i)[0].group, 0, scr.x - (n - 1) * 7, scr.y);
            } else {
                HuSprPosSet((duelResult_CoinCountGroups + i)[0].group, j, j * 14, 0);
            }
        }
        c = GwPlayer[i].coin;
        for (j = 0; j < 4; j++) {
            if (j != i && c < GwPlayer[j].coin) {
                c = GwPlayer[j].coin;
            }
        }
        if (c == GwPlayer[i].coin) {
            duelResult_PulseObjs[i] = omAddObj(0x1000, 0, 0, -1, duelResult_PulseCoinCount);
            duelResult_PulseObjs[i]->work[0] = i;
            duelResult_PulseObjs[i]->work[1] = n;
            duelResult_PulseObjs[i]->rot.x = 0.0f;
        }
    }
}

// Removes the coin numbers.
void duelResult_HideCoinCounts(void) {
    s32 i = 0;
    omObjData **objs = duelResult_PulseObjs;
    DuelResultSprSlot *slots = duelResult_CoinCountGroups;

    for (; i < 2; i++) {
        if (objs[i] != NULL) {
            omDelObj(objs[i]);
            objs[i] = NULL;
        }
        HuSprGrpKill(slots[i].group);
    }
    HuSprKill(duelResult_DigitSpriteId);
    HuPrcVSleep();
}

// Makes a star number model grow and shrink.
void duelResult_PulseStarCount(omObjData *obj) {
    f32 s;

    s = sinf(obj->rot.x * 0.017453292519943295) * 0.2f + 0.5;
    HuVecCopyXYZ(&duelResult_StarCountModels[obj->work[0]]->scale, s, s, s);
    obj->rot.x += 30.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
}

const char duelResult_NumberTextureName[] = "sitagocoro_DEF";

// Shows both star numbers and pulses the leader's.
void duelResult_ShowStarCounts(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        duelResult_StarCountModels[i] = MBDModelFileCreate(0x14000A, -1, 1.0f, 0.0f, NULL);
        if (GwPlayer[i].star == 0) {
            duelResult_StarCountTextures[i] = DataRead(0x130135);
            duelResult_StarCountAnims[i] = (s16)HmfAnimCreate(HmfModelData[duelResult_StarCountModels[i]->omObj1->model[0]].hmf, duelResult_StarCountTextures[i], 0, duelResult_NumberTextureName);
        } else {
            duelResult_StarCountTextures[i] = DataRead(0x140034);
            duelResult_StarCountAnims[i] = (s16)HmfAnimCreate(HmfModelData[duelResult_StarCountModels[i]->omObj1->model[0]].hmf, duelResult_StarCountTextures[i], (s16)(GwPlayer[i].star - 1), duelResult_NumberTextureName);
        }
        Hu3DModelRemakeStatic(duelResult_StarCountModels[i]->omObj1->model[0]);
        HuVecCopy3F(&duelResult_StarCountModels[i]->coords, &GwPlayer[i].player_obj->coords);
        duelResult_StarCountModels[i]->velocity.x = 280.0f;
        HuVecCopyXYZ(&duelResult_StarCountModels[i]->scale, 0.5f, 0.5f, 0.5f);
    }
    if (GwPlayer[0].star > GwPlayer[1].star) {
        duelResult_PulseObjs[0] = omAddObj(0x1000, 0, 0, -1, duelResult_PulseStarCount);
        duelResult_PulseObjs[0]->work[0] = 0;
    } else if (GwPlayer[1].star > GwPlayer[0].star) {
        duelResult_PulseObjs[0] = omAddObj(0x1000, 0, 0, -1, duelResult_PulseStarCount);
        duelResult_PulseObjs[0]->work[0] = 1;
    }
}

// Removes the star numbers.
void duelResult_HideStarCounts(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        HmfAnimKill2(duelResult_StarCountAnims[i]);
        DataClose(duelResult_StarCountTextures[i]);
        MBDModelKill(duelResult_StarCountModels[i]);
        if (duelResult_PulseObjs[i] != NULL) {
            omDelObj(duelResult_PulseObjs[i]);
            duelResult_PulseObjs[i] = NULL;
        }
    }
    HuPrcVSleep();
}

// Moves six clouds upward and wraps them, or removes them when told.
void duelResult_CloudProc(void) {
    Object *o;
    s32 i;

    while (1) {
        for (i = 0; i < 6; i++) {
            o = duelResult_Clouds[i];
            HuVecCopyXYZ(&o->coords, o->coords.x, o->coords.y + (duelResult_CloudSpeed + duelResult_CloudSpeedOffsets[i]), o->coords.z);
            if (duelResult_Clouds[i]->coords.y >= 1000.0f) {
                HuVecCopyXYZ(&duelResult_Clouds[i]->coords, (MBDRand(300.0f) - 150) * 5.0f, -(MBDRand(200.0f) + 250) * 5.0f, (300 - i * 50) * 5.0f);
                duelResult_CloudSpeedOffsets[i] = MBDRand(duelResult_CloudSpeed / 2.0f) - duelResult_CloudSpeed / 4.0f;
                if (duelResult_CloudsLeavingF != 0) {
                    MBDModelDispOff(duelResult_Clouds[i]);
                    duelResult_CloudGoneF[i] = 1;
                }
            }
        }
        HuPrcVSleep();
    }
}

// Returns 1 when all six clouds have been removed.
s32 duelResult_AreCloudsGone(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (duelResult_CloudGoneF[i] == 0) {
            break;
        }
    }
    return i == 6;
}

// Gives a firework a random start, target and rise time.
void duelResult_PlaceFirework(void *firework, s32 slot) {
    s32 x;
    s32 y;

    x = MBDRand(256.0f) - 128;
    y = -MBDRand(256.0f) - 500;
    duelResult_SetFireworkStart(firework, x, y, 0.0f);
    x = MBDRand(100.0f) + slot * 500 - 550;
    y = MBDRand(64.0f) + 218;
    duelResult_SetFireworkTarget(firework, x, y, MBDRand(500.0f) - 500);
    duelResult_SetFireworkRiseTime(firework, MBDRand(60.0f) + 30);
}

// Keeps three fireworks going and now and then fires a large one.
void duelResult_FireworkShowProc(void) {
    void *w[3];
    s32 i;
    s32 n;

    for (i = 0; i < 3; i++) {
        w[i] = duelResult_CreateFirework(duelResult_FireworkPictures[GwPlayer[kakusiMasuItemHis[0]].chr]);
        duelResult_PlaceFirework(w[i], i);
        duelResult_SetFireworkFlags(w[i], 2, 2);
    }
    while (TRUE) {
        for (i = 0; i < 3; i++) {
            if ((duelResult_GetFireworkFlags(w[i]) & 1) && rand8() < 32) {
                while (TRUE) {
                    for (i = 0, n = 0; i < 3; i++) {
                        duelResult_SetFireworkFlags(w[i], 2, 0);
                        n += duelResult_GetFireworkFlags(w[i]) & 1;
                    }
                    if (n >= 3) {
                        break;
                    }
                    HuPrcVSleep();
                }
                duelResult_PlaceFirework(w[0], 0);
                duelResult_SetFireworkTarget(w[0], 0.0f, 250.0f, 1500.0f);
                duelResult_SetFireworkFlags(w[0], 1, 0);
                duelResult_SetFireworkPicture(w[0], 0xB0046);
                duelResult_SetFireworkBurstTime(w[0], 120);
                while (TRUE) {
                    for (i = 0, n = 0; i < 3; i++) {
                        duelResult_SetFireworkFlags(w[i], 2, 0);
                        n += duelResult_GetFireworkFlags(w[i]) & 1;
                    }
                    if (n >= 3) {
                        break;
                    }
                    HuPrcVSleep();
                }
                for (i = 0; i < 3; i++) {
                    duelResult_SetFireworkFlags(w[i], 3, 2);
                    duelResult_SetFireworkPicture(w[i], duelResult_FireworkPictures[GwPlayer[kakusiMasuItemHis[0]].chr]);
                }
                duelResult_SetFireworkBurstTime(w[0], 60);
                duelResult_PlaceFirework(w[0], 0);
                break;
            }
            duelResult_PlaceFirework(w[i], i);
        }
        HuPrcVSleep();
    }
}

const DuelResultFiles8 duelResult_StandMotionFiles = { { 0x200A4, 0x300A4, 0x700A4, 0x400A4, 0x500A4, 0x600A4, 0x800A4, 0x9001B } };

const DuelResultFiles8 duelResult_WinMotionFiles = { { 0x200AB, 0x300AB, 0x700AB, 0x400AB, 0x500AB, 0x600AB, 0x800AB, 0x90027 } };

// The comparison and the winner's ending, then waits for a button.
void duelResult_PlayResults(void) {
    s32 score[4];
    s32 rank[4];
    u8 col[4];
    s32 alpha[4];
    DuelResultHeights charHeight;
    DuelResultFiles8 motA;
    DuelResultFiles8 motB;
    DuelResultFiles8 ids;
    s32 i;
    s32 j;
    s32 n;
    s32 flip;
    s16 cam;
    f32 s;
    omObjData *skyScroll;
    omObjData *rideSpin;
    omObjData *bob;
    omObjData *o;
    omObjData *swoop;
    Object *obj;
    Object *prize;
    Process *prc;
    Process *cloudProc;
    UnkBoard4 *spr;
    void *data;
    s32 *p;

    charHeight = duelResult_CharHeights;
    MBDBackKill();
    MBDBackLoad(1);
    MBDCameraRangeSet(1000.0f, 10000.0f);
    for (i = 0; i < 2; i++) {
        duelResult_Players[i] = MBDGetPlayerStruct(i);
        MBDPlayerModelCreate(i, (u32 *)duelResult_ResultMotionTables[GwPlayer[i].chr], 2);
        duelResult_Players[i]->player_obj->flags |= 1;
        duelResult_Players[i]->stat |= 4;
        motA = duelResult_StandMotionFiles;
        motB = duelResult_WinMotionFiles;
        {
            duelResult_PlayerMotions[i].standMotion = HuCharTexAnimLoad(duelResult_Players[i]->player_obj->omObj1->model[0], 2, GwPlayer[i].chr, motA.file[GwPlayer[i].chr]);
            // functions.us.h declares this as returning u8; here the result is used unmasked, as in vine_with_me
            duelResult_PlayerMotions[i].winMotion = ((s16(*)(s32))HuSprAnimDataLoad)(motB.file[GwPlayer[i].chr]);
            HuCharTexAnimStart(duelResult_Players[i]->player_obj->omObj1->model[0], 2, GwPlayer[i].chr, duelResult_PlayerMotions[i].standMotion);
            MBDModelTempAllocFree(duelResult_Players[i]->player_obj);
        }
    }
    for (i = 0; i < 2; i++) {
        HuVecCopyXYZ(&duelResult_Players[i]->player_obj->scale, 1.0f, 1.0f, 1.0f);
        HuVecCopy3F(&duelResult_Players[i]->player_obj->coords, &duelResult_PathPoints[i]);
        MBDVecForwardSet(&duelResult_Players[i]->player_obj->rot);
        HuMtxRotXF(HmfModelData[duelResult_Players[i]->player_obj->omObj1->model[0]].mtx, 0);
    }
    for (i = 0; i < 3; i++) {
        duelResult_Clouds[i] = MBDModelFileCreate(0x1301C7, -1, 1.0f, 0.0f, NULL);
        Hu3DModelColorChangeInit(duelResult_Clouds[i]->omObj1->model[0]);
        Hu3DModelTPLvlSet(duelResult_Clouds[i]->omObj1->model[0], ~(i << 6));
        HuVecCopy3F(&duelResult_Clouds[i]->coords, &duelResult_SkyLayerPos[i]);
        Hu3DModelVtxBufferCopy(duelResult_Clouds[i]->omObj1->model[0]);
        HuVecCopyXYZ(&duelResult_Clouds[i]->scale, 1.0f - i * 0.2f, 1.0f - i * 0.2f, 1.0f - i * 0.2f);
        MBDModelTempAllocFree(duelResult_Clouds[i]);
    }
    skyScroll = omAddObj(0x1000, 0, 0, -1, duelResult_UpdateSkyScroll);
    for (i = 0; i < 2; i++) {
        duelResult_Rides[i] = MBDModelFileCreate(0x1301C8, -1, 1.0f, 0.0f, NULL);
        HuVecCopy3F(&duelResult_Rides[i]->coords, &duelResult_RidePos[0]);
        HuVecCopyXYZ(&duelResult_Rides[i]->scale, 0.625f, 0.625f, 0.625f);
        sincosdf(90.0f, &HmfModelData[duelResult_Rides[i]->omObj1->model[0]].mtx[6], &HmfModelData[duelResult_Rides[i]->omObj1->model[0]].mtx[5]);
        HmfModelData[duelResult_Rides[i]->omObj1->model[0]].mtx[9] = -HmfModelData[duelResult_Rides[i]->omObj1->model[0]].mtx[6];
        HmfModelData[duelResult_Rides[i]->omObj1->model[0]].mtx[10] = HmfModelData[duelResult_Rides[i]->omObj1->model[0]].mtx[5];
        HmfModelData[duelResult_Rides[i]->omObj1->model[0]].mtx[1] =
            HmfModelData[duelResult_Rides[i]->omObj1->model[0]].mtx[2] =
                HmfModelData[duelResult_Rides[i]->omObj1->model[0]].mtx[3] =
                    HmfModelData[duelResult_Rides[i]->omObj1->model[0]].mtx[4] =
                        HmfModelData[duelResult_Rides[i]->omObj1->model[0]].mtx[7] =
                            HmfModelData[duelResult_Rides[i]->omObj1->model[0]].mtx[8] =
                                HmfModelData[duelResult_Rides[i]->omObj1->model[0]].mtx[11] =
                                    HmfModelData[duelResult_Rides[i]->omObj1->model[0]].mtx[12] =
                                        HmfModelData[duelResult_Rides[i]->omObj1->model[0]].mtx[13] =
                                            HmfModelData[duelResult_Rides[i]->omObj1->model[0]].mtx[14] = 0.0f;
        HmfModelData[duelResult_Rides[i]->omObj1->model[0]].mtx[0] =
            HmfModelData[duelResult_Rides[i]->omObj1->model[0]].mtx[15] = 1.0f;
        MBDModelTempAllocFree(duelResult_Rides[i]);
    }
    rideSpin = omAddObj(0x1000, 0, 0, -1, duelResult_UpdateRideSpin);
    duelResult_Guide = MBDModelCreate(0x3E, &duelResult_GuideCreateArg);
    duelResult_Guide->flags |= 1;
    HuVecCopy3F(&duelResult_Guide->coords, &duelResult_GuideStartPos);
    duelResult_Guide->rot.x = sindf(10.0f);
    duelResult_Guide->rot.z = cosdf(10.0f);
    duelResult_GuideFaces[0] = duelResult_CreateFaceAnim(duelResult_Guide->omObj1->model[0], 0xA007E, "c204n_0_DEF");
    duelResult_GuideFaces[1] = duelResult_LoadFaceAnim(0xA0081);
    duelResult_GuideFaces[2] = duelResult_LoadFaceAnim(0xA0080);
    duelResult_GuideFaces[3] = duelResult_LoadFaceAnim(0xA0084);
    duelResult_GuideFaces[4] = duelResult_LoadFaceAnim(0xA0082);
    duelResult_SetFaceAnim(duelResult_Guide->omObj1->model[0], duelResult_GuideFaces[0]);
    cam = HuParticleEmitterCreate(0xB0004, 0x6A9);
    HuParticleEmitterParamSet(cam, 10.0f, 30.0f, 8.0f);
    HuParticleFlagSet(cam, 1, 0);
    HuAudSeqPlay(0xF);
    WipeCreateIn(2, 8);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&duelResult_Rides[i]->coords, &duelResult_RidePos[2 - i], &duelResult_Rides[i]->coords, 60));
        swoop = omAddObj(0x3FFF, 0, 0, -1, duelResult_UpdateRideSwoop);
        swoop->work[1] = i;
        swoop->work[2] = 60;
        HuPrcSleep(10);
    }
    HuPrcSleep(40);
    i = 0;
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&duelResult_Guide->coords, &duelResult_GuideCenterPos, &duelResult_Guide->coords, 60));
    omAddObj(0x3FFF, 0, 0, -1, duelResult_UpdateGuideSwoop)->work[2] = 60;
    MBDMotionSet(duelResult_Guide, 0, 2);
    HuParticleFlagSet(cam, 0, 1);
    while (TRUE) {
        HuParticleEmitterPosSet(cam, duelResult_Guide->coords.x, duelResult_Guide->coords.y + 100.0f, duelResult_Guide->coords.z);
        if (HuPrcChildGet(HuPrcCurrentGet()) == 0) {
            break;
        }
        i++;
        HuPrcVSleep();
        if (i == 8) {
            HuAudFXPlay(0x172);
        }
    }
    HuParticleFlagSet(cam, 1, 0);
    rideSpin->work[0] = 1;
    MBDMotionSet(duelResult_Guide, 1, 0);
    HuPrcSleep(22);
    duelResult_SetFaceAnim(duelResult_Guide->omObj1->model[0], duelResult_GuideFaces[0]);
    MBDFollowObjCreate(duelResult_Guide, -1, 2);
    HuAudFXPlay(0x2A8);
    HuPrcSleep(10);
    for (i = 0; i < 2; i++) {
        prc = omAddPrcObj(duelResult_PlayerRideProc, 0x1000, 0, 0x40);
        p = HuMemMemoryAlloc(prc->heap, 0x20);
        prc->user_data = p;
        *p = i;
        HuPrcChildLink(HuPrcCurrentGet(), prc);
        HuPrcSleep(10);
    }
    HuPrcChildWait();
    MBDDlgWinExecQuiet(-1, 0x2001);
    HuAudFXPlay(0x16B);
    obj = MBDModelCreate(0x1D, NULL);
    HuVecCopy3F(&obj->coords, &duelResult_IconStartPos);
    HuPrcChildLink(HuPrcCurrentGet(), MBDModelMtxSpinCreate(obj, 0.0f, 20.0f, 20));
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&obj->coords, &duelResult_IconShowPos, &obj->coords, 20));
    HuParticleEmitterParamSet(cam, 15.0f, 30.0f, 10.0f);
    HuParticleFlagSet(cam, 0, 1);
    while (TRUE) {
        HuParticleEmitterPosSet(cam, obj->coords.x, obj->coords.y, obj->coords.z);
        if (HuPrcChildGet(HuPrcCurrentGet()) == 0) {
            break;
        }
        HuPrcVSleep();
    }
    HuParticleFlagSet(cam, 1, 0);
    MBDModelKill(obj);
    duelResult_ShowStarCounts();
    MBDPlayerAcceptWait();
    duelResult_HideStarCounts();
    if (GwPlayer[0].star == GwPlayer[1].star) {
        MBDDlgWinExecQuiet(-1, 0x2003);
        HuAudFXPlay(0x16C);
        obj = MBDModelCreate(0x1A, NULL);
        HuVecCopy3F(&obj->coords, &duelResult_IconStartPos);
        HuPrcChildLink(HuPrcCurrentGet(), MBDModelMtxSpinCreate(obj, 0.0f, 20.0f, 20));
        HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&obj->coords, &duelResult_IconShowPos, &obj->coords, 20));
        HuParticleEmitterParamSet(cam, 15.0f, 30.0f, 10.0f);
        HuParticleFlagSet(cam, 0, 1);
        while (TRUE) {
            HuParticleEmitterPosSet(cam, obj->coords.x, obj->coords.y, obj->coords.z);
            if (HuPrcChildGet(HuPrcCurrentGet()) == 0) {
                break;
            }
            HuPrcVSleep();
        }
        HuParticleFlagSet(cam, 1, 0);
        MBDModelKill(obj);
        duelResult_ShowCoinCounts();
        MBDPlayerAcceptWait();
        duelResult_HideCoinCounts();
        if (GwPlayer[0].coin == GwPlayer[1].coin) {
            MBDDlgWinExecQuiet(-1, 0x2004);
            HuPrcVSleep();
            for (i = 0; i < 2; i++) {
                MBDMotionSet(duelResult_Players[i]->player_obj, 3, 0);
            }
            HuAudFXPlay(0x2A9);
            duelResult_SetFaceAnim(duelResult_Guide->omObj1->model[0], duelResult_GuideFaces[4]);
            spr = MBDSprSetCreate(1, 0);
            data = DataRead(0x130134);
            *spr->unk_0C = HuSprResRead(data);
            DataClose(data);
            HuSprResSet(spr->unk_0A, 0, *spr->unk_0C, 0);
            HuSprPriSet(spr->unk_0A, 0, 1);
            HuSprAttrSet(spr->unk_0A, 0, 0);
            HuSprPosSet(spr->unk_0A, 0, 160, 60);
            for (i = 0; i < 2; i++) {
                if (!(GwPlayer[i].stat & 1)) {
                    break;
                }
            }
            if (i != 2) {
                j = 0;
                n = 0;
                while (TRUE) {
                    for (i = 0; i < 2; i++) {
                        if (!(GwPlayer[i].stat & 1) && (D_800C9520_main[GwPlayer[i].pad] & 0xC000)) {
                            break;
                        }
                    }
                    j++;
                    if (i != 2) {
                        break;
                    }
                    if (!(j & 0xFF)) {
                        n ^= 1;
                        if (n == 0) {
                            duelResult_SetFaceAnim(duelResult_Guide->omObj1->model[0], duelResult_GuideFaces[4]);
                        } else {
                            duelResult_SetFaceAnim(duelResult_Guide->omObj1->model[0], duelResult_GuideFaces[2]);
                        }
                    }
                    HuPrcVSleep();
                }
            } else {
                HuPrcSleep(30);
            }
            kakusiMasuItemHis[0] = 0;
            kakusiMasuItemHis[1] = 1;
            kakusiMasuItemHis[2] = -1;
            return;
        }
    }
    duelResult_SetFaceAnim(duelResult_Guide->omObj1->model[0], duelResult_GuideFaces[1]);
    MBDDlgWinExecQuiet(-1, 0x2002);
    for (j = 0; j < 2; j++) {
        score[j] = GwPlayer[j].star * 1000 + GwPlayer[j].coin;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0, n = 0; j < 2; j++) {
            if (i != j) {
                n += score[i] < score[j];
            }
        }
        rank[i] = n;
    }
    for (i = 0; i < 2; i++) {
        kakusiMasuItemHis[rank[i]] = i;
    }
    kakusiMasuItemHis[2] = 0;
    duelResult_Host = MBDModelCreate(0x3B, NULL);
    HuAuraCreateDefault(duelResult_Host->omObj1->model[0]);
    HuVecCopy3F(&duelResult_Host->coords, &duelResult_HostStartPos);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&duelResult_Guide->coords, &duelResult_GuideSidePos, &duelResult_Guide->coords, 20));
    HuAudFXPlay(0x16D);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&duelResult_Host->coords, &duelResult_HostShowPos, &duelResult_Host->coords, 40));
    HuParticleEmitterParamSet(cam, 15.0f, 30.0f, 20.0f);
    HuParticleFlagSet(cam, 0, 1);
    HuParticleEmitterWidthSet(cam, 300.0f);
    while (TRUE) {
        HuParticleEmitterPosSet(cam, duelResult_Host->coords.x, duelResult_Host->coords.y, duelResult_Host->coords.z);
        if (HuPrcChildGet(HuPrcCurrentGet()) == 0) {
            break;
        }
        HuPrcVSleep();
    }
    bob = omAddObj(0x1000, 0, 0, -1, duelResult_UpdateHostBob);
    bob->rot.y = 30.0f;
    bob->rot.z = 10.0f;
    HuAudFXPlay(0x159);
    MBDDlgWinExecQuiet(-1, 0x2005);
    col[0] = 0xFF;
    col[1] = 0xBF;
    col[2] = 0x7F;
    for (i = 0; i < 255; i += 10) {
        for (j = 0; j < 3; j++) {
            alpha[j] = col[j] - i;
            if (alpha[j] < 0) {
                alpha[j] = 0;
            }
            Hu3DModelTPLvlSet(duelResult_Clouds[j]->omObj1->model[0], alpha[j]);
        }
        HuPrcVSleep();
    }
    omDelObj(skyScroll);
    for (i = 0; i < 3; i++) {
        MBDModelKill(duelResult_Clouds[i]);
    }
    HuPrcVSleep();
    for (i = 0; i < 6; i++) {
        duelResult_Clouds[i] = MBDModelFileCreate(0x1301C9, -1, 1.0f, 0.0f, NULL);
        Hu3DModelColorChangeInit(duelResult_Clouds[i]->omObj1->model[0]);
        Hu3DModelTPLvlSet(duelResult_Clouds[i]->omObj1->model[0], ~(i << 5));
        HuVecCopyXYZ(&duelResult_Clouds[i]->coords, 0.0f, 5000.0f, 0.0f);
        HuVecCopyXYZ(&duelResult_Clouds[i]->scale, 1.0f - i * 0.1f, 1.0f - i * 0.1f, 1.0f - i * 0.1f);
        MBDModelTempAllocFree(duelResult_Clouds[i]);
    }
    cloudProc = omAddPrcObj(duelResult_CloudProc, 0x1000, 0, 0);
    prize = MBDModelFileCreate(0x130148, -1, 1.0f, 0.0f, NULL);
    HuVecCopyXYZ(&prize->scale, 0.8f, 1.0f, 0.8f);
    MBDModelDispOff(prize);
    HuAudFXPlay(0x16E);
    omDelObj(bob);
    for (i = 0; i < 2; i++) {
        MBDPlayerPosMoveCreate(&duelResult_Players[i]->player_obj->coords, &duelResult_PathPoints[14 + i], &duelResult_Players[i]->player_obj->coords, 20);
        MBDPlayerPosMoveCreate(&duelResult_Rides[1 - i]->coords, &duelResult_PathPoints[14 + i], &duelResult_Rides[1 - i]->coords, 20);
    }
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&duelResult_Host->coords, &duelResult_HostHighPos, &duelResult_Host->coords, 2));
    while (TRUE) {
        HuParticleEmitterPosSet(cam, duelResult_Host->coords.x, duelResult_Host->coords.y, duelResult_Host->coords.z);
        if (HuPrcChildGet(HuPrcCurrentGet()) == 0) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&duelResult_Host->coords, &duelResult_HostShowPos, &duelResult_Host->coords, 18));
    HuPrcSleep(18);
    for (i = 0; i < 2; i++) {
        HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&duelResult_Rides[1 - i]->coords, &duelResult_PathPoints[8 + i], &duelResult_Rides[1 - i]->coords, 20));
    }
    HuPrcSleep(5);
    for (i = 0; i < 2; i++) {
        duelResult_Players[i]->player_obj->coords.y += charHeight.height[GwPlayer[i].chr] - 80.0f;
        MBDMotionSet(duelResult_Players[i]->player_obj, 4, 2);
        CharFXPlayPlayer(0x286, i);
    }
    for (j = 0; j < 100; j++) {
        duelResult_CloudSpeed += 1.0f;
        if (j == 20) {
            for (i = 0; i < 2; i++) {
                MBDPlayerPosMoveCreate(&duelResult_Players[i]->player_obj->coords, &duelResult_PathPoints[6 + i], &duelResult_Players[i]->player_obj->coords, 10);
            }
            HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&duelResult_Host->coords, &duelResult_HostLowPos, &duelResult_Host->coords, 15));
        }
        HuParticleEmitterPosSet(cam, duelResult_Host->coords.x, duelResult_Host->coords.y, duelResult_Host->coords.z);
        if (j == 40) {
            bob = omAddObj(0x1000, 0, 0, -1, duelResult_UpdateHostBob);
            bob->rot.y = 30.0f;
            bob->rot.z = 10.0f;
        }
        if (j >= 40) {
            bob->rot.y += 2.0f;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    HuVecCopy3F(&prize->coords, &duelResult_Rides[1 - kakusiMasuItemHis[0]]->coords);
    MBDModelDispOn(prize);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&prize->coords, &duelResult_PathPoints[10 + kakusiMasuItemHis[0]], &prize->coords, 30));
    HuPrcSleep(2);
    MBDPlayerPosMoveCreate(&duelResult_Players[kakusiMasuItemHis[0]]->player_obj->coords, &duelResult_PathPoints[10 + kakusiMasuItemHis[0]], &duelResult_Players[kakusiMasuItemHis[0]]->player_obj->coords, 28);
    omDelObj(bob);
    MBDPlayerPosMoveCreate(&duelResult_Host->coords, &duelResult_HostHighPos, &duelResult_Host->coords, 15);
    MBDPlayerPosMoveCreate(&duelResult_Players[1 - kakusiMasuItemHis[0]]->player_obj->coords, &duelResult_PathPoints[15 - kakusiMasuItemHis[0]], &duelResult_Players[1 - kakusiMasuItemHis[0]]->player_obj->coords, 15);
    for (i = 0; i < 15; i++) {
        HuParticleEmitterPosSet(cam, duelResult_Host->coords.x, duelResult_Host->coords.y, duelResult_Host->coords.z);
        HuPrcVSleep();
    }
    bob = omAddObj(0x1000, 0, 0, -1, duelResult_UpdateHostBob);
    bob->rot.y = 80.0f;
    bob->rot.z = 10.0f;
    for (i = 0; i < 5; i++) {
        duelResult_CloudSpeed -= 3.0f;
        HuPrcVSleep();
    }
    MBDMotionSet(duelResult_Players[kakusiMasuItemHis[0]]->player_obj, 0, 0);
    MBDFollowObjCreate(duelResult_Players[kakusiMasuItemHis[0]]->player_obj, -1, 2);
    for (i = 0; i < 5; i++) {
        duelResult_CloudSpeed -= 3.0f;
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&duelResult_Players[1 - kakusiMasuItemHis[0]]->player_obj->coords, &duelResult_PathPoints[9 - kakusiMasuItemHis[0]], &duelResult_Players[1 - kakusiMasuItemHis[0]]->player_obj->coords, 20));
    CharFXPlayPlayer(0x286, 1 - kakusiMasuItemHis[0]);
    omDelObj(bob);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&duelResult_Host->coords, &duelResult_HostLowPos, &duelResult_Host->coords, 45));
    duelResult_CloudsLeavingF = 1;
    while (duelResult_CloudSpeed > 60.0f) {
        duelResult_CloudSpeed -= 3.0f;
        HuParticleEmitterPosSet(cam, duelResult_Host->coords.x, duelResult_Host->coords.y, duelResult_Host->coords.z);
        HuPrcVSleep();
    }
    HuSndSeFadeOutAll(60);
    while (TRUE) {
        HuParticleEmitterPosSet(cam, duelResult_Host->coords.x, duelResult_Host->coords.y, duelResult_Host->coords.z);
        if (HuPrcChildGet(HuPrcCurrentGet()) == 0) {
            break;
        }
        HuPrcVSleep();
    }
    bob = omAddObj(0x1000, 0, 0, -1, duelResult_UpdateHostBob);
    bob->rot.y = 10.0f;
    bob->rot.z = 10.0f;
    HuPrcSleep(20);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&prize->coords, &duelResult_PathPoints[6 + kakusiMasuItemHis[0]], &prize->coords, 60));
    MBDPlayerPosMoveCreate(&duelResult_Players[kakusiMasuItemHis[0]]->player_obj->coords, &duelResult_PathPoints[6 + kakusiMasuItemHis[0]], &duelResult_Players[kakusiMasuItemHis[0]]->player_obj->coords, 60);
    HuPrcChildWait();
    MBDDlgWinInsertCreateQuiet(-1, 0x2006, D_80101200_shared_board[GwPlayer[kakusiMasuItemHis[0]].chr], 0, 0, 0, 0);
    MBDDlgWinClose();
    MBDDlgWinKill();
    for (i = 0; i < 2; i++) {
        ids = duelResult_CharObjectIds;
        duelResult_WinnerRides[i] = MBDModelFileCreate(0x1301C8, -1, 1.0f, 0.0f, NULL);
        HuVecCopy3F(&duelResult_WinnerRides[i]->coords, &duelResult_PathPoints[24 + i]);
        HuVecCopyXYZ(&duelResult_WinnerRides[i]->scale, 0.625f, 0.625f, 0.625f);
        MBDModelTempAllocFree(duelResult_WinnerRides[i]);
        HuPrcVSleep();
        duelResult_WinnerCopies[i] = MBDModelCreate(ids.file[GwPlayer[kakusiMasuItemHis[0]].chr], NULL);
        HuVecCopy3F(&duelResult_WinnerCopies[i]->coords, &duelResult_PathPoints[24 + i]);
        MBDModelTempAllocFree(duelResult_WinnerCopies[i]);
        HuPrcVSleep();
        duelResult_WinnerCopies[i]->velocity.x = 2.0f;
    }
    duelResult_CloudsLeavingF = 1;
    i = 0;
    while (duelResult_AreCloudsGone() == 0) {
        duelResult_Players[kakusiMasuItemHis[0]]->player_obj->coords.y += 2.0f;
        prize->coords.y += 2.0f;
        if (i == 40) {
            HuParticleFlagSet(cam, 1, 0);
            MBDPlayerPosMoveCreate(&duelResult_Host->coords, &duelResult_HostExitPos, &duelResult_Host->coords, 30);
        }
        i++;
        HuPrcVSleep();
    }
    while (i < 60) {
        duelResult_Players[kakusiMasuItemHis[0]]->player_obj->coords.y += 2.0f;
        prize->coords.y += 2.0f;
        if (i == 40) {
            HuParticleFlagSet(cam, 1, 0);
            MBDPlayerPosMoveCreate(&duelResult_Host->coords, &duelResult_HostExitPos, &duelResult_Host->coords, 30);
        }
        i++;
        HuPrcVSleep();
    }
    MBDCameraRangeSet(100.0f, 20000.0f);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&duelResult_Players[kakusiMasuItemHis[0]]->player_obj->coords, &duelResult_PathPoints[16 + GwPlayer[kakusiMasuItemHis[0]].chr], &duelResult_Players[kakusiMasuItemHis[0]]->player_obj->coords, 30));
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&prize->coords, &duelResult_PathPoints[16 + GwPlayer[kakusiMasuItemHis[0]].chr], &prize->coords, 30));
    HuPrcChildWait();
    for (i = 0; i < 2; i++) {
        MBDPlayerPosMoveCreate(&duelResult_WinnerCopies[i]->coords, &duelResult_PathPoints[26 + i], &duelResult_WinnerCopies[i]->coords, 60);
        MBDPlayerPosMoveCreate(&duelResult_WinnerRides[i]->coords, &duelResult_PathPoints[26 + i], &duelResult_WinnerRides[i]->coords, 60);
    }
    for (i = 0; i < 2; i++) {
        if (i != kakusiMasuItemHis[0]) {
            MBDPlayerModelKill(i);
            MBDModelKill(duelResult_Rides[1 - i]);
        }
    }
    HuAuraKill(duelResult_Host->omObj1->model[0]);
    MBDModelKill(duelResult_Host);
    MBDModelKill(duelResult_Guide);
    HuWinAllKill();
    duelResult_CleanupDoneF = 1;
    HuParticleEmitterKill(cam);
    omDelPrcObj(cloudProc);
    for (i = 0; i < 6; i++) {
        MBDModelKill(duelResult_Clouds[i]);
    }
    HuPrcSleep(5);
    omAddPrcObj(duelResult_FireworkShowProc, 0x1000, 0, 0);
    HuPrcSleep(1);
    CharFXPlayPlayer(0x27D, kakusiMasuItemHis[0]);
    HuCharTexAnimStart(duelResult_Players[kakusiMasuItemHis[0]]->player_obj->omObj1->model[0], 2, GwPlayer[kakusiMasuItemHis[0]].chr, duelResult_PlayerMotions[kakusiMasuItemHis[0]].winMotion);
    MBDMotionSet(duelResult_Players[kakusiMasuItemHis[0]]->player_obj, 2, 0);
    MBDModelMotionWait(duelResult_Players[kakusiMasuItemHis[0]]->player_obj);
    HuAudFXPlay(0x177);
    MBDMotionSet(duelResult_Players[kakusiMasuItemHis[0]]->player_obj, 5, 2);
    spr = MBDSprSetCreate(1, 0);
    data = DataRead(0x1301C6);
    *spr->unk_0C = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(spr->unk_0A, 0, *spr->unk_0C, 0);
    HuSprPriSet(spr->unk_0A, 0, 1);
    HuSprAttrSet(spr->unk_0A, 0, 0);
    HuSprPosSet(spr->unk_0A, 0, 160, 184);
    HuPrcSleep(30);
    for (i = 0; i < 2; i++) {
        if (!(GwPlayer[i].stat & 1)) {
            break;
        }
    }
    if (i != 2) {
        while (TRUE) {
            for (i = 0; i < 2; i++) {
                if (!(GwPlayer[i].stat & 1) && (D_800C9520_main[GwPlayer[i].pad] & 0xD000)) {
                    break;
                }
            }
            if (i != 2) {
                break;
            }
            HuPrcVSleep();
        }
    } else {
        HuPrcSleep(30);
    }
}

// Runs the opening and the results.
void duelResult_MainProc(void) {
    duelResult_PlayOpening();
    duelResult_PlayResults();
    D_800D530C_main = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

extern s16 kakusiMasuItemHis[];

// Records the play, clears board flags and leaves.
void duelResult_UpdateExit(void) {
    if (WipeStatGet() != 0) {
        return;
    }
    duelResult_CloseScene();
    duelResult_CloseBoardSystems();
    if (duelResult_CleanupDoneF == 0) {
        HuWinAllKill();
    }
    if (!(GwSystem.playMode & 4)) {
        GWPlayNumInc(-1);
        if (kakusiMasuItemHis[2] == 0) {
            GWCharPlayNumInc(-1, GwPlayer[kakusiMasuItemHis[0]].chr);
        }
    }
    if (GwSystem.playMode & 4) {
        if (_CheckFlag(0) != 0) {
            _ClearFlag(0);
            _ClearFlag(0x28);
        }
    } else if (_CheckFlag(0) != 0) {
        _ClearFlag(0);
        _ClearFlag(0x17);
        SLSaveDuel(1);
    } else {
        SLSaveCommon(1);
    }
    omOvlGotoEx(0x63, 0, 0x4190);
}

// Waits for the results to finish, then fades out.
void duelResult_UpdateWatchEnd(omObjData *obj) {
    if (D_800D530C_main != 0) {
        WipeCreateOut(2, 20);
        HuSndSeFadeOutAll(40);
        obj->func = duelResult_UpdateExit;
    }
}

// Starts the shared board systems.
void duelResult_InitBoardSystems() {
    MBDModelInit();
    MBDPlayerModelInit();
    MBDLandSlotClear();
    MBDSprSetInit();
}

// Shuts the shared board systems down.
void duelResult_CloseBoardSystems() {
    MBDSprSetKillAll();
    MBDFollowObjKillAll();
    MBDPlayerModelKillAll();
    MBDWaitModelKill();
}

// Sets up the camera, light and background.
void duelResult_InitScene(void) {
    Hu3DCamInit(1);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    MBDBackArchiveInit(hvq_data_ROM_START);
    MBDBackLoad(0);
    MBDCameraRangeSet(1000.0f, 10000.0f);
}

// Frees the background.
void duelResult_CloseScene() {
    MBDBackKill();
    MBDBackClose();
}

const DuelResultFiles8 duelResult_CharObjectIds = { { 37, 12, 9, 10, 38, 11, 44, 36 } };
