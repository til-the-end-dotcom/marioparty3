#include "common.h"
#include "../ovl_81_name/ovl_81.h"
#include "boardResult.h"

// The firework functions are declared here as this file calls them. Their definitions in
// 3BFA00.c use the work struct, and CreateFirework is defined void although its result
// is used here as the work area.
void boardResult_SetFireworkPicture(void *, u32);
void boardResult_SetFireworkTarget(void *, f32, f32, f32);
void boardResult_SetFireworkStart(void *, f32, f32, f32);
void boardResult_SetFireworkFlightTime(void *, s16);
void boardResult_SetFireworkFlags(void *, s32, s32);
s16 boardResult_GetFireworkFlags(void *);
void boardResult_SetFireworkBurstTime(void *, s16);
void *boardResult_CreateFirework(s32 file);

extern s16 kakusiMasuItemHis[10];

// Overlay entry. Sets up the view, processes and character motions.
void boardResult_OverlayMain(void) {
    s32 i;
    u32 j;

    boardResult_BoardNo = GwSystem.current_board_index;
    omInitObjMan(0x32, 0x32);
    boardResult_InitView();
    boardResult_InitBoardSystems();
    MBDModelShadowScaleBaseSet(700.0f);
    MBDModelScaleBaseSet(1.6f);
    HuWinInit();
    omAddPrcObj(boardResult_Main, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, boardResult_WatchEnd);

    for (i = 1; i < 8; i++) {
        for (j = 0; j < boardResult_OpeningMotionList[0]; j++) {
            boardResult_OpeningMotions[i][j + 1] = HuCharDataIdGet(i, boardResult_OpeningMotionList[j + 1]);
        }
    }

    for (i = 1; i < 8; i++) {
        for (j = 0; j < boardResult_CeremonyMotionList[0]; j++) {
            boardResult_CeremonyMotions[i][j + 1] = HuCharDataIdGet(i, boardResult_CeremonyMotionList[j + 1]);
        }
    }

    MBDChoiceDefaultSet(4);
}

// Sways the Millennium Star from side to side.
void boardResult_UpdateStarSway(omObjData *obj) {
    boardResult_MillenniumStar->velocity.x = sindf(obj->rot.x) * obj->rot.z;
    obj->rot.x += obj->rot.y;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
}

// Title, then the Millennium Star gathers the players.
void boardResult_PlayOpening(void) {
    s16 motions[5];
    Vec dst[4];
    UnkBoard4 *title[2];
    BoardResultSpriteFiles files;
    BoardResultSpritePos posA;
    BoardResultSpritePos posB;
    BoardResultCharHeights heights;
    s32 i;
    s32 j;
    void *data;
    omObjData *o;
    s16 model;
    s16 m;
    BoardResultFacePart *part;
    f32 base;
    f32 s;

    files = boardResult_TitleFiles;
    posA = boardResult_TitlePosA;
    posB = boardResult_TitlePosB;
    heights = boardResult_CharHeights;
    title[0] = MBDSprSetCreate(4, 2);
    for (i = 0; i < 4; i++) {
        data = DataRead(files.v[i]);
        title[0]->unk_0C[i] = HuSprResRead(data);
        HuSprResSet(title[0]->unk_0A, i, title[0]->unk_0C[i], 0);
        HuSprPriSet(title[0]->unk_0A, i, 1);
        HuSprAttrSet(title[0]->unk_0A, i, 0);
        HuSprPosSet(title[0]->unk_0A, i, posA.v[i][0], posA.v[i][1]);
        DataClose(data);
    }
    title[1] = MBDSprSetCreate(4, 2);
    for (i = 0; i < 4; i++) {
        data = DataRead(files.v[i]);
        title[1]->unk_0C[i] = HuSprResRead(data);
        HuSprResSet(title[1]->unk_0A, i, title[0]->unk_0C[i], 0);
        HuSprPriSet(title[1]->unk_0A, i, 1);
        HuSprAttrSet(title[1]->unk_0A, i, 1);
        HuSprPosSet(title[1]->unk_0A, i, posB.v[i][0], posB.v[i][1]);
        DataClose(data);
    }
    for (i = 0; i < 4; i++) {
        boardResult_Players[i] = MBDGetPlayerStruct(i);
        MBDPlayerModelCreate(i, (u32 *)boardResult_OpeningMotions[GwPlayer[i].chr], 2);
        HuVecCopy3F(&boardResult_Players[i]->player_obj->coords, &boardResult_OpeningCenterPos);
        MBDModelTempAllocFree(boardResult_Players[i]->player_obj);
        boardResult_Players[i]->player_obj->flags |= 1;
        boardResult_Players[i]->stat |= 4;
    }
    WipeCreateIn(2, 16);
    HuPrcSleep(17);
    MBDBackTPLvlSet(0);
    HuAudFXPlay(0x173);
    for (i = 0; i < 160; i += 3) {
        HuSprPosSet(title[0]->unk_0A, 0, i + posA.v[0][0], posA.v[0][1]);
        HuSprPosSet(title[1]->unk_0A, 0, posB.v[0][0] - i, posB.v[0][1]);
        HuPrcVSleep();
    }
    MBDSprSetKill(title[0]);
    MBDSprSetKill(title[1]);
    HuPrcSleep(10);
    MBDBackTPLvlSet(0xFF);
    boardResult_MillenniumStar = MBDModelCreate(0x3B, NULL);
    HuAuraCreateDefault(boardResult_MillenniumStar->omObj1->model[0]);
    MBDModelTempAllocFree(boardResult_MillenniumStar);
    HuVecCopy3F(&boardResult_MillenniumStar->coords, &boardResult_StarOpeningPos);
    o = omAddObj(0x1000, 0, 0, -1, boardResult_UpdateStarSway);
    o->rot.y = 10.0f;
    o->rot.z = 20.0f;
    model = ModelRead3(0x13015B, 0x4026A9);
    for (i = 0; i < 5; i++) {
        motions[i] = ModelReadTemp(boardResult_GatherMotionFiles[i]);
    }
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelRotSet(model, 0.0f, -45.0f, 0.0f);
    Hu3DModelScaleSet(model, 1.6f, 1.6f, 1.6f);
    Hu3DMotionCopyAll(model, motions[0]);
    Hu3DMotionAttrChange(model, 2, 1);
    HuPrcSleep(10);
    for (i = 0; i < 4; i++) {
        MBDMotionSet(boardResult_Players[i]->player_obj, 0, 2);
        HuVecCopyXYZ(&dst[i], 0.0f, 0.0f, 0.0f);
        MBDVecDirGet(&dst[i], &boardResult_Players[i]->player_obj->coords, &boardResult_Players[i]->player_obj->rot);
        dst[i].y += heights.v[GwPlayer[i].chr];
        boardResult_Players[i]->player_obj->coords.y += heights.v[GwPlayer[i].chr] - 80.0f;
        MBDPlayerPosMoveCreate(&boardResult_Players[i]->player_obj->coords, &dst[i], &boardResult_Players[i]->player_obj->coords, 20);
        for (j = 0; j < 20; j++) {
            HuVecCopyXYZ(&boardResult_Players[i]->player_obj->scale, (20.0f - j) / 40.0f + 0.5f, (20.0f - j) / 40.0f + 0.5f, (20.0f - j) / 40.0f + 0.5f);
            HuPrcVSleep();
            if (j == 8) {
                Hu3DMotionAttrChange(model, 0, 1);
            }
            if (j == 18) {
                Hu3DMotionAttrChange(model, 1, 0);
                switch (i) {
                    case 0:
                        HuAudFXPlay(0x164);
                        break;
                    case 1:
                        HuAudFXPlay(0x165);
                        break;
                    case 2:
                        HuAudFXPlay(0x166);
                        break;
                    case 3:
                        HuAudFXPlay(0x167);
                        break;
                }
            }
        }
        MBDModelDispOff(boardResult_Players[i]->player_obj);
    }
    HuPrcSleep(10);
    HuAudFXPlay(0x168);
    Hu3DMotionAttrChange(model, 3, 0);
    HuPrcSleep(47);
    Hu3DMotionAttrChange(model, 0, 1);
    m = boardResult_MillenniumStar->omObj1->model[0];
    Hu3DMotionTrackOff(m, HmfModelData[m].unk02, "l_mayu", 0x4C, 0x47);
    part = Hu3DModelObjGroupGet(boardResult_MillenniumStar->omObj1->model[0], "l_mayu");
    for (i = 0; i < 30; i += 2) {
        part->unk18 = i;
        HuPrcVSleep();
    }
    HuAudFXPlay(0x174);
    m = boardResult_MillenniumStar->omObj1->model[0];
    Hu3DMotionTrackOff(m, HmfModelData[m].unk02, "hige", 0x17, 0x46);
    part = Hu3DModelObjGroupGet(boardResult_MillenniumStar->omObj1->model[0], "hige");
    base = part->unk08;
    for (i = 0; i < 30; i += 2) {
        part->unk08 = sindf(i * 45) * 10.0f + base;
        HuPrcVSleep();
    }
    part->unk08 = base;
    Hu3DMotionAttrChange(model, 3, 0);
    HuPrcSleep(8);
    HuAudFXPlay(0x169);
    for (i = 0; i < 4; i++) {
        CharFXPlayPlayer(0x286, i);
        MBDMotionSet(boardResult_Players[i]->player_obj, 1, 2);
        Hu3DMotionAttrChange(boardResult_Players[i]->player_obj->omObj1->model[0], 2, 1);
        HuVecCopyXYZ(&boardResult_Players[i]->player_obj->coords, 0.0f, 150.0f, 0.0f);
        HuVecCopy3F(&dst[i], &boardResult_OpeningCenterPos);
        dst[i].y += 400.0f;
        HuMtxRotXF(HmfModelData[boardResult_Players[i]->player_obj->omObj1->model[0]].mtx, -30.0f);
        MBDModelDispOn(boardResult_Players[i]->player_obj);
        MBDPlayerPosMoveCreate(&boardResult_Players[i]->player_obj->coords, &dst[i], &boardResult_Players[i]->player_obj->coords, 5);
        HuAudFXPlay(0x16A);
        for (j = 5; j > 0; j--) {
            HuVecCopyXYZ(&boardResult_Players[i]->player_obj->scale, (5.0f - j) / 10.0f + 0.5f, (5.0f - j) / 10.0f + 0.5f, (5.0f - j) / 10.0f + 0.5f);
            HuPrcVSleep();
        }
    }
    WipeCreateOut(2, 8);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    Hu3DModelKill(model);
    for (i = 0; i < 5; i++) {
        Hu3DModelKill(motions[i]);
    }
    omDelObj(o);
    HuAuraKill(boardResult_MillenniumStar->omObj1->model[0]);
    MBDModelKill(boardResult_MillenniumStar);
    for (i = 0; i < 4; i++) {
        MBDPlayerModelKill(i);
    }
}

// Creates the guide's face animation and returns its motion.
s16 boardResult_CreateGuideFaceAnim(s16 model, s32 dataNum, char *name) {
    void *data = DataRead(dataNum);
    s32 anim;
    s16 motion;

    anim = HmfAnimCreate(HmfModelData[model].hmf, data, 0, name);
    boardResult_GuideFaceAnim = anim;
    HmfAnimFlagSet(anim, 1, 1);
    DataClose(data);
    motion = HmfAnimTbl[(s16)anim].unk_00;
    boardResult_GuideFaceLink = HmfAnimLink(HmfModelData[model].hmf, anim, 0, name);
    Hu3DModelRemakeStatic(model);
    return motion;
}

// Changes the guide's face motion, or stops it with -1.
void boardResult_SetGuideFace(s16 model, s16 motion) {
    MotionLinkWork *work;

    if (boardResult_GuideFaceLink != 0xFF) {
        if (motion == -1) {
            HmfAnimHide(HmfModelData[model].hmf);
        } else {
            HmfAnimShow(HmfModelData[model].hmf);
            work = &HmfAnimTbl[boardResult_GuideFaceLink];
            work->unk_00 = motion;
            work->unk_04 = 0;
            work->unk_0A = 0;
            work->unk_06 = 0;
            work->unk_02 = 0;
        }
    }
}

// Loads a face motion file.
s16 boardResult_LoadFaceMotion(s32 dirAndFile) {
    void *data = DataRead(dirAndFile);
    s16 result = HuAnimDataRead(data);

    DataClose(data);
    return result;
}

// Scrolls the textures of the three cloud layers.
void boardResult_UpdateCloudScroll(omObjData *obj) {
    Hu3DModelObjTexScrollSet(boardResult_Clouds[0]->omObj1->model[0], obj->trans.x, 0, 0x40, 0x2B, "kumo-endkumo", 0);
    Hu3DModelObjTexScrollSet(boardResult_Clouds[1]->omObj1->model[0], obj->trans.y, 0, 0x40, 0x2B, "kumo-endkumo", 0);
    Hu3DModelObjTexScrollSet(boardResult_Clouds[2]->omObj1->model[0], obj->trans.z, 0, 0x40, 0x2B, "kumo-endkumo", 0);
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

// Sways the players' platforms until told to stop.
void boardResult_UpdatePlatformSway(omObjData *obj) {
    s32 i;

    for (i = 0; i < 4; i++) {
        boardResult_Platforms[i]->rot.x = sindf(obj->rot.x);
        boardResult_Platforms[i]->rot.z = cosdf(obj->rot.x);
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

// Curves one platform sideways while it flies in.
void boardResult_UpdatePlatformArc(omObjData *obj) {
    Object *o;

    o = boardResult_Platforms[obj->work[1]];
    obj->work[0]++;
    o->coords.x += sindf(obj->work[0] * 180.0f / obj->work[2]) * -700.0f;
    o->coords.y += sindf(obj->work[0] * 180.0f / obj->work[2]) * 0.0f;
    o->coords.z += sindf(obj->work[0] * 180.0f / obj->work[2]) * 0.0f;
    if (obj->work[0] == obj->work[2]) {
        omDelObj(obj);
    }
}

// Curves the guide sideways while flying in.
void boardResult_UpdateGuideArc(omObjData *obj) {
    Object *o;

    o = boardResult_Guide;
    obj->work[0]++;
    o->coords.x += sindf(obj->work[0] * 180.0f / obj->work[2]) * 700.0f;
    o->coords.y += sindf(obj->work[0] * 180.0f / obj->work[2]) * 0.0f;
    o->coords.z += sindf(obj->work[0] * 180.0f / obj->work[2]) * 0.0f;
    if (obj->work[0] == obj->work[2]) {
        omDelObj(obj);
    }
}

// Process: moves one player in and lays the platform flat.
void boardResult_DropPlayerIn(void) {
    s32 i;
    s32 j;
    f32 a;

    i = *(s32 *)HuPrcCurrentGet()->user_data;
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Players[i]->player_obj->coords, &boardResult_PlayerPos[i + 4], &boardResult_Players[i]->player_obj->coords, 10));
    MBDMotionSet(boardResult_Players[i]->player_obj, 0, 0);
    a = 90.0f;
    do {
        sincosdf(a, &HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[6], &HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[5]);
        HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[9] = -HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[6];
        HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[10] = HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[5];
        HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[1] =
            HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[2] =
                HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[3] =
                    HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[4] =
                        HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[7] =
                            HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[8] =
                                HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[11] =
                                    HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[12] =
                                        HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[13] =
                                            HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[14] = 0.0f;
        HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[0] =
            HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[15] = 1.0f;
        HuPrcVSleep();
        a -= 9.0f;
    } while (a > 0.0f);
    sincosdf(0.0f, &HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[6], &HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[5]);
    HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[9] = -HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[6];
    HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[10] = HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[5];
    HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[1] =
        HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[2] =
            HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[3] =
                HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[4] =
                    HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[7] =
                        HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[8] =
                            HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[11] =
                                HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[12] =
                                    HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[13] =
                                        HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[14] = 0.0f;
    HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[0] =
        HmfModelData[boardResult_Platforms[3 - i]->omObj1->model[0]].mtx[15] = 1.0f;
    HuAudFXPlay(0x175);
    j = 0;
    a = 30.0f;
    do {
        HuVecCopyXYZ(&boardResult_Players[i]->player_obj->coords, boardResult_PlayerPos[i + 4].x, boardResult_PlayerPos[i + 4].y - sindf(a) * 100.0f + j, boardResult_PlayerPos[i + 4].z);
        HuVecCopyXYZ(&boardResult_Platforms[3 - i]->coords, boardResult_PlayerPos[i + 4].x, boardResult_PlayerPos[i + 4].y - sindf(a) * 100.0f + j, boardResult_PlayerPos[i + 4].z);
        j -= 10;
        HuPrcVSleep();
        a += 10.0f;
    } while (a <= 180.0f);
    MBDMotionSet(boardResult_Players[i]->player_obj, -1, 2);
    omDelPrcObj(NULL);
}

// Makes the leader's number pulse.
void boardResult_UpdateCountPulse(omObjData *obj) {
    f32 s;
    s32 i;
    BoardResultCountSprite *slot;

    s = sinf(obj->rot.x * 0.017453292519943295) * 0.3f + 1.0;
    for (i = 0; i < obj->work[1]; i++) {
        slot = boardResult_CountSprites;
        HuSprScaleSet(slot[obj->work[0]].group, i, s, s);
    }
    obj->rot.x += 30.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
}

// Shows each player's coins above them.
void boardResult_ShowCoinCounts(void) {
    s32 d[3];
    Vec pos;
    Vec2f scr;
    void *data;
    s32 i;
    s32 j;
    s32 n;
    s32 c;

    data = DataRead(0x1301C5);
    boardResult_DigitAnim = HuSprResRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        *(s32 *)&(boardResult_CountSprites + i)[0] = HuSprGrpCreate(3, 5);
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
            HuSprResSet((boardResult_CountSprites + i)[0].group, j, boardResult_DigitAnimLow, 0);
            HuSprAnmModeSet((boardResult_CountSprites + i)[0].group, j, 1);
            HuSprAnmSet((boardResult_CountSprites + i)[0].group, j, d[j], 0);
            HuSprPriSet((boardResult_CountSprites + i)[0].group, j, 0x4790);
            HuSprAttrSet((boardResult_CountSprites + i)[0].group, j, 0x1000);
            HuSprColorSet((boardResult_CountSprites + i)[0].group, j, 0xFF, 0xFF, 0);
            if (j == 0) {
                pos.x = GwPlayer[i].player_obj->coords.x;
                pos.y = GwPlayer[i].player_obj->coords.y + 280.0f;
                pos.z = GwPlayer[i].player_obj->coords.z;
                MBDCamera3Dto2D(&pos, &scr);
                HuSprPosSet((boardResult_CountSprites + i)[0].group, 0, scr.x - (n - 1) * 7, scr.y);
            } else {
                HuSprPosSet((boardResult_CountSprites + i)[0].group, j, j * 14, 0);
            }
        }
        c = GwPlayer[i].coin;
        for (j = 0; j < 4; j++) {
            if (j != i && c < GwPlayer[j].coin) {
                c = GwPlayer[j].coin;
            }
        }
        if (c == GwPlayer[i].coin) {
            boardResult_PulseObjs[i] = omAddObj(0x1000, 0, 0, -1, boardResult_UpdateCountPulse);
            boardResult_PulseObjs[i]->work[0] = i;
            boardResult_PulseObjs[i]->work[1] = n;
            boardResult_PulseObjs[i]->rot.x = 0.0f;
        }
    }
}

// Removes the coin numbers.
void boardResult_HideCoinCounts(void) {
    s32 i = 0;
    omObjData **objs = boardResult_PulseObjs;
    BoardResultCountSprite *slots = boardResult_CountSprites;

    for (; i < 4; i++) {
        if (objs[i] != NULL) {
            omDelObj(objs[i]);
            objs[i] = NULL;
        }
        HuSprGrpKill(slots[i].group);
    }
    HuSprKill(boardResult_DigitAnimLow);
    HuPrcVSleep();
}

// Shows each player's stars above them.
void boardResult_ShowStarCounts(void) {
    s32 d[2];
    Vec pos;
    Vec2f scr;
    void *data;
    s32 i;
    s32 j;
    s32 n;
    s32 c;

    data = DataRead(0x1301C5);
    boardResult_DigitAnim = HuSprResRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        *(s32 *)&(boardResult_CountSprites + i)[0] = HuSprGrpCreate(2, 5);
        c = GwPlayer[i].star;
        if (c >= 10) {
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
            HuSprResSet((boardResult_CountSprites + i)[0].group, j, boardResult_DigitAnimLow, 0);
            HuSprAnmModeSet((boardResult_CountSprites + i)[0].group, j, 1);
            HuSprAnmSet((boardResult_CountSprites + i)[0].group, j, d[j], 0);
            HuSprPriSet((boardResult_CountSprites + i)[0].group, j, 0x4790);
            HuSprAttrSet((boardResult_CountSprites + i)[0].group, j, 0x1000);
            HuSprColorSet((boardResult_CountSprites + i)[0].group, j, 0xFF, 0xFF, 0);
            if (j == 0) {
                pos.x = GwPlayer[i].player_obj->coords.x;
                pos.y = GwPlayer[i].player_obj->coords.y + 280.0f;
                pos.z = GwPlayer[i].player_obj->coords.z;
                MBDCamera3Dto2D(&pos, &scr);
                HuSprPosSet((boardResult_CountSprites + i)[0].group, 0, scr.x - (n - 1) * 7, scr.y);
            } else {
                HuSprPosSet((boardResult_CountSprites + i)[0].group, j, j * 14, 0);
            }
        }
        c = GwPlayer[i].star;
        for (j = 0; j < 4; j++) {
            if (j != i && c < GwPlayer[j].star) {
                c = GwPlayer[j].star;
            }
        }
        if (c == GwPlayer[i].star) {
            boardResult_PulseObjs[i] = omAddObj(0x1000, 0, 0, -1, boardResult_UpdateCountPulse);
            boardResult_PulseObjs[i]->work[0] = i;
            boardResult_PulseObjs[i]->work[1] = n;
            boardResult_PulseObjs[i]->rot.x = 0.0f;
        }
    }
}

// Removes the star numbers.
void boardResult_HideStarCounts(void) {
    s32 i = 0;
    omObjData **objs = boardResult_PulseObjs;
    BoardResultCountSprite *slots = boardResult_CountSprites;

    for (; i < 4; i++) {
        if (objs[i] != NULL) {
            omDelObj(objs[i]);
            objs[i] = NULL;
        }
        HuSprGrpKill(slots[i].group);
    }
    HuSprKill(boardResult_DigitAnimLow);
    HuPrcVSleep();
}

// Drops a star on each flagged player and adds it (99 at most).
void boardResult_GiveBonusStar(u8 *flags) {
    s32 y;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (flags[i] != 0) {
            GwPlayer[i].star++;
            if (GwPlayer[i].star >= 100) {
                GwPlayer[i].star = 99;
            }
            MBDMotionShiftStart(GwPlayer[i].player_obj, 1, 0);
            CharFXPlayPlayer(0x274, i);
            HuParticleFlagSet(boardResult_BonusSparkles[i], 0, 1);
            y = 800;
            do {
                MBDModelDispOn(boardResult_BonusStars[i]);
                HuVecCopyXYZ(&boardResult_BonusStars[i]->scale, 0.75f, 0.75f, 0.75f);
                HuVecCopyXYZ(&boardResult_BonusStars[i]->coords, GwPlayer[i].player_obj->coords.x, y + GwPlayer[i].player_obj->coords.y, GwPlayer[i].player_obj->coords.z - 50.0f);
                boardResult_BonusStars[i]->rot.x = sindf(y * 2 - 160);
                boardResult_BonusStars[i]->rot.z = cosdf(y * 2 - 160);
                HuParticleEmitterPosSet(boardResult_BonusSparkles[i], boardResult_BonusStars[i]->coords.x, boardResult_BonusStars[i]->coords.y - 20.0f, boardResult_BonusStars[i]->coords.z);
                if (y == 650) {
                    HuAudFXPlay(0x176);
                }
                y -= 15;
                HuPrcVSleep();
            } while (y >= 250);
            HuParticleFlagSet(boardResult_BonusSparkles[i], 1, 0);
        }
    }
    for (y = 0; y < 4; y++) {
        if (flags[y] != 0) {
            MBDModelMotionWait(GwPlayer[y].player_obj);
        }
    }
    HuPrcSleep(10);
    HuAudFXPlay(0x171);
    do {
        for (i = 0; i < 4; i++) {
            boardResult_BonusStars[i]->scale.x -= 0.1f;
            boardResult_BonusStars[i]->scale.y -= 0.1f;
            boardResult_BonusStars[i]->scale.z -= 0.1f;
            boardResult_BonusStars[i]->coords.y -= 20.0f;
        }
        HuPrcVSleep();
    } while (!(boardResult_BonusStars[0]->scale.x <= 0.05f));
    for (i = 0; i < 4; i++) {
        MBDModelDispOff(boardResult_BonusStars[i]);
        HuVecCopyXYZ(&boardResult_BonusStars[i]->scale, 0.75f, 0.75f, 0.75f);
    }
    for (y = 0; y < 4; y++) {
        if (flags[y] != 0) {
            MBDMotionShiftStart(GwPlayer[y].player_obj, -1, 2);
        }
    }
}

// Announces and gives the three bonus stars.
void boardResult_AwardBonusStars(s16 sparkle) {
    u8 flags[4];
    u32 nameMes[4];
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    s32 best;
    Vec *destPos;

    for (i = 0; i < 4; i++) {
        boardResult_BonusStars[i] = MBDModelCreate(0x1D, NULL);
        MBDModelDispOff(boardResult_BonusStars[i]);
        HuPrcVSleep();
        boardResult_BonusSparkles[i] = HuParticleEmitterCreate(0xB0004, 0x6A9);
        HuParticleEmitterParamSet(boardResult_BonusSparkles[i], 10.0f, 20.0f, 8.0f);
        HuParticleFlagSet(boardResult_BonusSparkles[i], 1, 0);
        HuPrcVSleep();
    }

    MBDDlgWinExecQuiet(-1, 0x1402);
    MBDDlgWinExecQuiet(-1, 0x1403);
    for (i = 0, best = -100000; i < 4; i++) {
        if (best < GwPlayer[i].gamePrize) {
            best = GwPlayer[i].gamePrize;
        }
    }
    for (i = 0, n = 0; i < 4; i++) {
        if (GwPlayer[i].gamePrize == best) {
            flags[i] = 1;
            n++;
        } else {
            flags[i] = 0;
        }
    }
    for (i = 0, j = 0; i < 4; i++) {
        if (flags[i]) {
            nameMes[j++] = D_80101200_shared_board[GwPlayer[i].chr];
        }
    }
    for (; j < 4; j++) {
        nameMes[j] = 0;
    }
    {
        s32 msg[4] = { 0x1404, 0x1405, 0x1406, 0x1407 };
        if (n == 4) {
            boardResult_SetGuideFace(boardResult_Guide->omObj1->model[0], boardResult_GuideFaces[2]);
        } else {
            boardResult_SetGuideFace(boardResult_Guide->omObj1->model[0], boardResult_GuideFaces[3]);
        }
        MBDDlgWinInsertCreateQuiet(-1, msg[n - 1], nameMes[0], nameMes[1], nameMes[2], nameMes[3], 0);
    }
    MBDDlgWinClose();
    MBDDlgWinKill();
    boardResult_SetGuideFace(boardResult_Guide->omObj1->model[0], boardResult_GuideFaces[0]);
    if (n == 3) {
        MBDPlayerPosMoveCreate(&boardResult_Guide->coords, &boardResult_GuideAsidePos, &boardResult_Guide->coords, 10);
    }
    if (n != 4) {
        destPos = boardResult_TiedPos[n];
        for (k = 0, i = 0; i < 4; i++) {
            if (flags[i]) {
                HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Players[i]->player_obj->coords, &destPos[k], &boardResult_Players[i]->player_obj->coords, 20));
                HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Platforms[3 - i]->coords, &destPos[k++], &boardResult_Platforms[3 - i]->coords, 20));
            }
        }
        HuPrcChildWait();
        boardResult_GiveBonusStar(flags);
        destPos = boardResult_ReturnPos;
        for (i = 0; i < 4; i++) {
            if (flags[i]) {
                HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Players[i]->player_obj->coords, &destPos[i], &boardResult_Players[i]->player_obj->coords, 10));
                HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Platforms[3 - i]->coords, &destPos[i], &boardResult_Platforms[3 - i]->coords, 10));
            }
        }
        HuPrcChildWait();
    }
    if (n == 3) {
        HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Guide->coords, &boardResult_GuideCenterPos, &boardResult_Guide->coords, 10));
    }
    MBDDlgWinExecQuiet(-1, 0x1408);
    for (i = 0, best = -100000; i < 4; i++) {
        if (best < GwPlayer[i].coinPrize) {
            best = GwPlayer[i].coinPrize;
        }
    }
    for (i = 0, n = 0; i < 4; i++) {
        if (GwPlayer[i].coinPrize == best) {
            flags[i] = 1;
            n++;
        } else {
            flags[i] = 0;
        }
    }
    for (i = 0, j = 0; i < 4; i++) {
        if (flags[i]) {
            nameMes[j++] = D_80101200_shared_board[GwPlayer[i].chr];
        }
    }
    for (; j < 4; j++) {
        nameMes[j] = 0;
    }
    {
        s32 msg[4] = { 0x1409, 0x140A, 0x140B, 0x140C };
        if (n == 4) {
            boardResult_SetGuideFace(boardResult_Guide->omObj1->model[0], boardResult_GuideFaces[2]);
        } else {
            boardResult_SetGuideFace(boardResult_Guide->omObj1->model[0], boardResult_GuideFaces[3]);
        }
        MBDDlgWinInsertCreateQuiet(-1, msg[n - 1], nameMes[0], nameMes[1], nameMes[2], nameMes[3], 0);
    }
    MBDDlgWinClose();
    MBDDlgWinKill();
    boardResult_SetGuideFace(boardResult_Guide->omObj1->model[0], boardResult_GuideFaces[0]);
    if (n == 3) {
        MBDPlayerPosMoveCreate(&boardResult_Guide->coords, &boardResult_GuideAsidePos, &boardResult_Guide->coords, 10);
    }
    if (n != 4) {
        destPos = boardResult_TiedPos[n];
        for (k = 0, i = 0; i < 4; i++) {
            if (flags[i]) {
                HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Players[i]->player_obj->coords, &destPos[k], &boardResult_Players[i]->player_obj->coords, 20));
                HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Platforms[3 - i]->coords, &destPos[k++], &boardResult_Platforms[3 - i]->coords, 20));
            }
        }
        HuPrcChildWait();
        boardResult_GiveBonusStar(flags);
        destPos = boardResult_ReturnPos;
        for (i = 0; i < 4; i++) {
            if (flags[i]) {
                HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Players[i]->player_obj->coords, &destPos[i], &boardResult_Players[i]->player_obj->coords, 10));
                HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Platforms[3 - i]->coords, &destPos[i], &boardResult_Platforms[3 - i]->coords, 10));
            }
        }
        HuPrcChildWait();
    }
    if (n == 3) {
        HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Guide->coords, &boardResult_GuideCenterPos, &boardResult_Guide->coords, 10));
    }
    MBDDlgWinExecQuiet(-1, 0x140D);
    for (i = 0, best = -100000; i < 4; i++) {
        if (best < GwPlayer[i].stats.prize.hatenaPrize) {
            best = GwPlayer[i].stats.prize.hatenaPrize;
        }
    }
    for (i = 0, n = 0; i < 4; i++) {
        if (GwPlayer[i].stats.prize.hatenaPrize == best) {
            flags[i] = 1;
            n++;
        } else {
            flags[i] = 0;
        }
    }
    for (i = 0, j = 0; i < 4; i++) {
        if (flags[i]) {
            nameMes[j++] = D_80101200_shared_board[GwPlayer[i].chr];
        }
    }
    for (; j < 4; j++) {
        nameMes[j] = 0;
    }
    {
        s32 msg[4] = { 0x140E, 0x140F, 0x1410, 0x1411 };
        if (n == 4) {
            boardResult_SetGuideFace(boardResult_Guide->omObj1->model[0], boardResult_GuideFaces[2]);
        } else {
            boardResult_SetGuideFace(boardResult_Guide->omObj1->model[0], boardResult_GuideFaces[3]);
        }
        MBDDlgWinInsertCreateQuiet(-1, msg[n - 1], nameMes[0], nameMes[1], nameMes[2], nameMes[3], 0);
    }
    MBDDlgWinClose();
    MBDDlgWinKill();
    boardResult_SetGuideFace(boardResult_Guide->omObj1->model[0], boardResult_GuideFaces[0]);
    if (n == 3) {
        MBDPlayerPosMoveCreate(&boardResult_Guide->coords, &boardResult_GuideAsidePos, &boardResult_Guide->coords, 10);
    }
    if (n != 4) {
        destPos = boardResult_TiedPos[n];
        for (k = 0, i = 0; i < 4; i++) {
            if (flags[i]) {
                HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Players[i]->player_obj->coords, &destPos[k], &boardResult_Players[i]->player_obj->coords, 20));
                HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Platforms[3 - i]->coords, &destPos[k++], &boardResult_Platforms[3 - i]->coords, 20));
            }
        }
        HuPrcChildWait();
        boardResult_GiveBonusStar(flags);
        destPos = boardResult_ReturnPos;
        for (i = 0; i < 4; i++) {
            if (flags[i]) {
                HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Players[i]->player_obj->coords, &destPos[i], &boardResult_Players[i]->player_obj->coords, 10));
                HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Platforms[3 - i]->coords, &destPos[i], &boardResult_Platforms[3 - i]->coords, 10));
            }
        }
        HuPrcChildWait();
    }
    if (n == 3) {
        HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Guide->coords, &boardResult_GuideCenterPos, &boardResult_Guide->coords, 10));
    }
    for (i = 0; i < 4; i++) {
        MBDModelKill(boardResult_BonusStars[i]);
        HuParticleEmitterKill(boardResult_BonusSparkles[i]);
    }
}

// Process: moves clouds down and brings them back on top.
void boardResult_MoveClouds(void) {
    Object *o;
    s32 i;

    while (1) {
        for (i = 0; i < 6; i++) {
            o = boardResult_Clouds[i];
            HuVecCopyXYZ(&o->coords, o->coords.x, o->coords.y - (boardResult_CloudSpeed + boardResult_CloudSpeedOffsets[i]), o->coords.z);
            if (boardResult_Clouds[i]->coords.y <= -1000.0f) {
                HuVecCopyXYZ(&boardResult_Clouds[i]->coords, (MBDRand(300.0f) - 150) * 5.0f, (MBDRand(200.0f) + 250) * 5.0f, (300 - i * 50) * 5.0f);
                boardResult_CloudSpeedOffsets[i] = MBDRand(boardResult_CloudSpeed / 2.0f) - boardResult_CloudSpeed / 4.0f;
                if (boardResult_StopCloudsF != 0) {
                    MBDModelDispOff(boardResult_Clouds[i]);
                    boardResult_CloudGoneF[i] = 1;
                }
            }
        }
        HuPrcVSleep();
    }
}

// Returns whether all six clouds have left.
s32 boardResult_AreCloudsGone(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (boardResult_CloudGoneF[i] == 0) {
            break;
        }
    }
    return i == 6;
}

// Gives a firework a new start, target and flight time.
void boardResult_RandomizeFirework(void *firework, s32 slot) {
    s32 x;
    s32 y;

    x = MBDRand(256.0f) - 128;
    y = -MBDRand(256.0f) - 500;
    boardResult_SetFireworkStart(firework, x, y, 0.0f);
    x = MBDRand(100.0f) + slot * 500 - 550;
    y = MBDRand(64.0f) + 218;
    boardResult_SetFireworkTarget(firework, x, y, MBDRand(500.0f) - 500);
    boardResult_SetFireworkFlightTime(firework, MBDRand(60.0f) + 30);
}

// Process: three fireworks of the winner, now and then a big one.
void boardResult_RunFireworks(void) {
    void *fireworks[3];
    s32 i;
    s32 n;

    for (i = 0; i < 3; i++) {
        fireworks[i] = boardResult_CreateFirework(boardResult_FireworkPictures[GwPlayer[kakusiMasuItemHis[0]].chr]);
        boardResult_RandomizeFirework(fireworks[i], i);
        boardResult_SetFireworkFlags(fireworks[i], 2, 2);
    }
    while (TRUE) {
        for (i = 0; i < 3; i++) {
            if ((boardResult_GetFireworkFlags(fireworks[i]) & 1) && rand8() < 32) {
                while (TRUE) {
                    for (i = 0, n = 0; i < 3; i++) {
                        boardResult_SetFireworkFlags(fireworks[i], 2, 0);
                        n += boardResult_GetFireworkFlags(fireworks[i]) & 1;
                    }
                    if (n >= 3) {
                        break;
                    }
                    HuPrcVSleep();
                }
                boardResult_RandomizeFirework(fireworks[0], 0);
                boardResult_SetFireworkTarget(fireworks[0], 0.0f, 250.0f, 1500.0f);
                boardResult_SetFireworkFlags(fireworks[0], 1, 0);
                boardResult_SetFireworkPicture(fireworks[0], 0xB0046);
                boardResult_SetFireworkBurstTime(fireworks[0], 120);
                while (TRUE) {
                    for (i = 0, n = 0; i < 3; i++) {
                        boardResult_SetFireworkFlags(fireworks[i], 2, 0);
                        n += boardResult_GetFireworkFlags(fireworks[i]) & 1;
                    }
                    if (n >= 3) {
                        break;
                    }
                    HuPrcVSleep();
                }
                for (i = 0; i < 3; i++) {
                    boardResult_SetFireworkFlags(fireworks[i], 3, 2);
                    boardResult_SetFireworkPicture(fireworks[i], boardResult_FireworkPictures[GwPlayer[kakusiMasuItemHis[0]].chr]);
                }
                boardResult_SetFireworkBurstTime(fireworks[0], 60);
                boardResult_RandomizeFirework(fireworks[0], 0);
                break;
            }
            boardResult_RandomizeFirework(fireworks[i], i);
        }
        HuPrcVSleep();
    }
}

const BoardResultFileList boardResult_WinMotionFiles = { { 0x200A4, 0x300A4, 0x700A4, 0x400A4, 0x500A4, 0x600A4, 0x800A4, 0x9001B } };

const BoardResultFileList boardResult_WinnerMotionFiles = { { 0x200AB, 0x300AB, 0x700AB, 0x400AB, 0x500AB, 0x600AB, 0x800AB, 0x90027 } };

// Counts, bonus stars, tie breaks, places and the winner. st and timer are reused: during a tie
// break they hold each player's dice state, then the rolls while they are sorted, and later st
// holds the fade levels of the clouds and the order the places are revealed in.
void boardResult_RunCeremony(void) {
    s32 score[4];
    s32 rank[4];
    u32 msg[4];
    u8 st[4];
    u8 count[4];
    s32 timer[4];
    s32 order[4];
    BoardResultCharHeights charHeights;
    BoardResultFileList winMotions;
    BoardResultFileList winnerMotions;
    BoardResultMessageList tieMessages;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    omObjData *cloudScroll;
    s16 sparkle;
    omObjData *platformSway;
    omObjData *starSway;
    omObjData *arcObj;
    Object *obj;
    Process *dropProc;
    Process *cloudProc;
    s32 voice;
    UnkBoard4 *winSprite;
    void *data;
    s32 *dropArg;

    charHeights = boardResult_CharHeights;
    MBDBackKill();
    MBDBackLoad(1);
    MBDCameraRangeSet(1000.0f, 10000.0f);
    for (i = 0; i < 4; i++) {
        boardResult_Players[i] = MBDGetPlayerStruct(i);
        MBDPlayerModelCreate(i, (u32 *)boardResult_CeremonyMotions[GwPlayer[i].chr], 2);
        boardResult_Players[i]->player_obj->flags |= 1;
        boardResult_Players[i]->stat |= 4;
        winMotions = boardResult_WinMotionFiles;
        winnerMotions = boardResult_WinnerMotionFiles;
        boardResult_CharMotions[i].winMotion = HuCharTexAnimLoad(boardResult_Players[i]->player_obj->omObj1->model[0], 2, GwPlayer[i].chr, winMotions.v[GwPlayer[i].chr]);
        // functions.us.h declares this as returning u8; here the result is used unmasked, as in vine_with_me
        boardResult_CharMotions[i].winnerMotion = ((s16(*)(s32))HuSprAnimDataLoad)(winnerMotions.v[GwPlayer[i].chr]);
        HuCharTexAnimStart(boardResult_Players[i]->player_obj->omObj1->model[0], 2, GwPlayer[i].chr, boardResult_CharMotions[i].winMotion);
        MBDModelTempAllocFree(boardResult_Players[i]->player_obj);
    }
    for (i = 0; i < 4; i++) {
        HuVecCopyXYZ(&boardResult_Players[i]->player_obj->scale, 1.0f, 1.0f, 1.0f);
        HuVecCopy3F(&boardResult_Players[i]->player_obj->coords, &boardResult_PlayerPos[i]);
        MBDVecForwardSet(&boardResult_Players[i]->player_obj->rot);
        HuMtxRotXF(HmfModelData[boardResult_Players[i]->player_obj->omObj1->model[0]].mtx, 0);
    }
    for (i = 0; i < 3; i++) {
        boardResult_Clouds[i] = MBDModelFileCreate(0x1301C7, -1, 1.0f, 0.0f, NULL);
        Hu3DModelColorChangeInit(boardResult_Clouds[i]->omObj1->model[0]);
        Hu3DModelTPLvlSet(boardResult_Clouds[i]->omObj1->model[0], ~(i << 6));
        HuVecCopy3F(&boardResult_Clouds[i]->coords, &boardResult_CloudPos[i]);
        Hu3DModelVtxBufferCopy(boardResult_Clouds[i]->omObj1->model[0]);
        HuVecCopyXYZ(&boardResult_Clouds[i]->scale, 1.0f - i * 0.2f, 1.0f - i * 0.2f, 1.0f - i * 0.2f);
        MBDModelTempAllocFree(boardResult_Clouds[i]);
    }
    cloudScroll = omAddObj(0x1000, 0, 0, -1, boardResult_UpdateCloudScroll);
    for (i = 0; i < 4; i++) {
        boardResult_Platforms[i] = MBDModelFileCreate(0x1301C8, -1, 1.0f, 0.0f, NULL);
        HuVecCopy3F(&boardResult_Platforms[i]->coords, &boardResult_PlatformPos[0]);
        HuVecCopyXYZ(&boardResult_Platforms[i]->scale, 0.625f, 0.625f, 0.625f);
        sincosdf(90.0f, &HmfModelData[boardResult_Platforms[i]->omObj1->model[0]].mtx[6], &HmfModelData[boardResult_Platforms[i]->omObj1->model[0]].mtx[5]);
        HmfModelData[boardResult_Platforms[i]->omObj1->model[0]].mtx[9] = -HmfModelData[boardResult_Platforms[i]->omObj1->model[0]].mtx[6];
        HmfModelData[boardResult_Platforms[i]->omObj1->model[0]].mtx[10] = HmfModelData[boardResult_Platforms[i]->omObj1->model[0]].mtx[5];
        HmfModelData[boardResult_Platforms[i]->omObj1->model[0]].mtx[1] =
            HmfModelData[boardResult_Platforms[i]->omObj1->model[0]].mtx[2] =
                HmfModelData[boardResult_Platforms[i]->omObj1->model[0]].mtx[3] =
                    HmfModelData[boardResult_Platforms[i]->omObj1->model[0]].mtx[4] =
                        HmfModelData[boardResult_Platforms[i]->omObj1->model[0]].mtx[7] =
                            HmfModelData[boardResult_Platforms[i]->omObj1->model[0]].mtx[8] =
                                HmfModelData[boardResult_Platforms[i]->omObj1->model[0]].mtx[11] =
                                    HmfModelData[boardResult_Platforms[i]->omObj1->model[0]].mtx[12] =
                                        HmfModelData[boardResult_Platforms[i]->omObj1->model[0]].mtx[13] =
                                            HmfModelData[boardResult_Platforms[i]->omObj1->model[0]].mtx[14] = 0.0f;
        HmfModelData[boardResult_Platforms[i]->omObj1->model[0]].mtx[0] =
            HmfModelData[boardResult_Platforms[i]->omObj1->model[0]].mtx[15] = 1.0f;
        MBDModelTempAllocFree(boardResult_Platforms[i]);
    }
    platformSway = omAddObj(0x1000, 0, 0, -1, boardResult_UpdatePlatformSway);
    boardResult_Guide = MBDModelCreate(0x3E, &boardResult_GuideMotionList);
    boardResult_Guide->flags |= 1;
    HuVecCopy3F(&boardResult_Guide->coords, &boardResult_GuideStartPos);
    boardResult_Guide->rot.x = sindf(10.0f);
    boardResult_Guide->rot.z = cosdf(10.0f);
    boardResult_GuideFaces[0] = boardResult_CreateGuideFaceAnim(boardResult_Guide->omObj1->model[0], 0xA007E, "c204n_0_DEF");
    boardResult_GuideFaces[1] = boardResult_LoadFaceMotion(0xA0081);
    boardResult_GuideFaces[2] = boardResult_LoadFaceMotion(0xA0083);
    boardResult_GuideFaces[3] = boardResult_LoadFaceMotion(0xA0084);
    boardResult_SetGuideFace(boardResult_Guide->omObj1->model[0], boardResult_GuideFaces[0]);
    sparkle = HuParticleEmitterCreate(0xB0004, 0x6A9);
    HuParticleEmitterParamSet(sparkle, 10.0f, 30.0f, 8.0f);
    HuParticleFlagSet(sparkle, 1, 0);
    HuAudSeqPlay(0xF);
    WipeCreateIn(2, 8);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Platforms[i]->coords, &boardResult_PlatformPos[4 - i], &boardResult_Platforms[i]->coords, 60));
        arcObj = omAddObj(0x3FFF, 0, 0, -1, boardResult_UpdatePlatformArc);
        arcObj->work[1] = i;
        arcObj->work[2] = 60;
        HuPrcSleep(10);
    }
    HuPrcSleep(40);
    i = 0;
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Guide->coords, &boardResult_GuideCenterPos, &boardResult_Guide->coords, 60));
    omAddObj(0x3FFF, 0, 0, -1, boardResult_UpdateGuideArc)->work[2] = 60;
    MBDMotionSet(boardResult_Guide, 0, 2);
    HuParticleFlagSet(sparkle, 0, 1);
    while (TRUE) {
        HuParticleEmitterPosSet(sparkle, boardResult_Guide->coords.x, boardResult_Guide->coords.y + 100.0f, boardResult_Guide->coords.z);
        if (HuPrcChildGet(HuPrcCurrentGet()) == 0) {
            break;
        }
        i++;
        HuPrcVSleep();
        if (i == 8) {
            HuAudFXPlay(0x172);
        }
    }
    HuParticleFlagSet(sparkle, 1, 0);
    platformSway->work[0] = 1;
    MBDMotionSet(boardResult_Guide, 1, 0);
    HuPrcSleep(22);
    boardResult_SetGuideFace(boardResult_Guide->omObj1->model[0], boardResult_GuideFaces[0]);
    MBDFollowObjCreate(boardResult_Guide, -1, 2);
    HuAudFXPlay(0x2A8);
    HuPrcSleep(10);
    for (i = 0; i < 4; i++) {
        dropProc = omAddPrcObj(boardResult_DropPlayerIn, 0x1000, 0, 0x40);
        dropArg = HuMemMemoryAlloc(dropProc->heap, 0x20);
        dropProc->user_data = dropArg;
        *dropArg = i;
        HuPrcChildLink(HuPrcCurrentGet(), dropProc);
        HuPrcSleep(10);
    }
    HuPrcChildWait();
    MBDDlgWinExecQuiet(-1, 0x1400);
    HuAudFXPlay(0x16B);
    obj = MBDModelCreate(0x1D, NULL);
    HuVecCopy3F(&obj->coords, &boardResult_PrizeStartPos);
    HuPrcChildLink(HuPrcCurrentGet(), MBDModelMtxSpinCreate(obj, 0.0f, 20.0f, 30));
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&obj->coords, &boardResult_PrizeShowPos, &obj->coords, 30));
    HuParticleEmitterParamSet(sparkle, 15.0f, 30.0f, 10.0f);
    HuParticleFlagSet(sparkle, 0, 1);
    while (TRUE) {
        HuParticleEmitterPosSet(sparkle, obj->coords.x, obj->coords.y, obj->coords.z);
        if (HuPrcChildGet(HuPrcCurrentGet()) == 0) {
            break;
        }
        HuPrcVSleep();
    }
    HuParticleFlagSet(sparkle, 1, 0);
    MBDModelKill(obj);
    boardResult_ShowStarCounts();
    MBDPlayerAcceptWaitMes();
    boardResult_HideStarCounts();
    MBDDlgWinExecQuiet(-1, 0x1401);
    HuAudFXPlay(0x16C);
    obj = MBDModelCreate(0x1A, NULL);
    HuVecCopy3F(&obj->coords, &boardResult_PrizeStartPos);
    HuPrcChildLink(HuPrcCurrentGet(), MBDModelMtxSpinCreate(obj, 0.0f, 20.0f, 30));
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&obj->coords, &boardResult_PrizeShowPos, &obj->coords, 30));
    HuParticleEmitterParamSet(sparkle, 15.0f, 30.0f, 10.0f);
    HuParticleFlagSet(sparkle, 0, 1);
    while (TRUE) {
        HuParticleEmitterPosSet(sparkle, obj->coords.x, obj->coords.y, obj->coords.z);
        if (HuPrcChildGet(HuPrcCurrentGet()) == 0) {
            break;
        }
        HuPrcVSleep();
    }
    HuParticleFlagSet(sparkle, 1, 0);
    MBDModelKill(obj);
    boardResult_ShowCoinCounts();
    MBDPlayerAcceptWaitMes();
    boardResult_HideCoinCounts();
    if (GWBoardFlagCheck(0xF) != 0) {
        boardResult_AwardBonusStars(sparkle);
    } else {
        boardResult_SetGuideFace(boardResult_Guide->omObj1->model[0], boardResult_GuideFaces[1]);
        MBDDlgWinExecQuiet(-1, 0x1412);
    }
    for (j = 0; j < 4; j++) {
        score[j] = GwPlayer[j].star * 1000 + GwPlayer[j].coin;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0, n = 0; j < 4; j++) {
            if (i != j) {
                n += score[i] < score[j];
            }
        }
        rank[i] = n;
    }
    for (i = 0; i < 4; i++) {
        score[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        score[rank[i]]++;
    }
    for (i = 0; i < 4; i++) {
        if (score[i] < 2) {
            continue;
        }
        tieMessages = boardResult_TieMessages;
        for (j = 0, n = 0; j < 4; j++) {
            if (rank[j] == i) {
                msg[n++] = D_80101200_shared_board[GwPlayer[j].chr];
            }
        }
        for (j = n; j < 4; j++) {
            msg[j] = 0;
        }
        MBDDlgWinInsertCreateQuiet(-1, tieMessages.v[n - 2], msg[0], msg[1], msg[2], msg[3], 0);
        MBDDlgWinPromptWaitQuiet();
        MBDDlgWinPromptWaitQuiet();
        MBDDlgWinClose();
        MBDDlgWinKill();
        MBDDiceInit();
        MBDDiceValueClearAll();
        for (j = 0, k = 0; j < 4; j++) {
            if (rank[j] == i) {
                if (k != 0) {
                    // D_80100D90 in the board overlay, which has no symbol of its own here
                    *(s32 *)((u8 *)MBDMapScrollExec + 0xA4) = 0;
                }
                MBDDiceBlockCreate(j);
                MBDDiceNumberSprCreate(j);
                k++;
                st[j] = 1;
            } else {
                st[j] = 0;
            }
            count[j] = 0;
            timer[j] = rand8() % 30 + 5;
        }
        MBDDiceModeShowSet();
        HuPrcSleep(20);
        while (TRUE) {
            for (j = 0; j < 4; j++) {
                timer[j]--;
                switch (st[j]) {
                    case 1:
                        if (GwPlayer[j].stat & 1) {
                            if (timer[j] <= 0) {
                                goto hit;
                            }
                        } else if (D_800C9520_main[GwPlayer[j].pad] & 0x8000) {
                        hit:
                            st[j] = 2;
                            MBDMotionSet(GwPlayer[j].player_obj, 3, 0);
                            MBDFollowObjCreate(GwPlayer[j].player_obj, -1, 2);
                        }
                        break;
                    case 2:
                        count[j]++;
                        if (count[j] == 5) {
                            MBDDiceBlockHit(j);
                            st[j] = 0;
                        }
                        break;
                }
            }
            for (j = 0; j < 4; j++) {
                if (st[j] != 0) {
                    break;
                }
            }
            if (j == 4) {
                break;
            }
            HuPrcVSleep();
        }
        HuPrcSleep(20);
        for (j = 0; j < 4; j++) {
            st[j] = MBDDiceRollValueGet(j);
            order[j] = j;
        }
        for (n = 0; n < 4; n++) {
            for (j = n; j < 4; j++) {
                if (st[n] < st[j]) {
                    timer[0] = st[n];
                    st[n] = st[j];
                    st[j] = timer[0];
                    timer[0] = order[n];
                    order[n] = order[j];
                    order[j] = timer[0];
                }
            }
        }
        msg[0] = D_80101200_shared_board[GwPlayer[order[0]].chr];
        if (score[i] == 2 || score[i] == 4) {
            rank[order[1]] = i + 1;
            if (score[i] == 4) {
                rank[order[2]] = i + 2;
                rank[order[3]] = i + 3;
            }
        } else {
            for (j = 0; j < 3; j++) {
                rank[order[j]] = i + j;
            }
        }
        MBDDlgWinInsertCreateQuiet(-1, 0x1416, msg[0], 0, 0, 0, 0);
        MBDDlgWinClose();
        MBDDlgWinKill();
        MBDDiceKillAll();
    }
    for (i = 0; i < 4; i++) {
        kakusiMasuItemHis[rank[i]] = i;
    }
    boardResult_MillenniumStar = MBDModelCreate(0x3B, NULL);
    HuAuraCreateDefault(boardResult_MillenniumStar->omObj1->model[0]);
    HuVecCopy3F(&boardResult_MillenniumStar->coords, &boardResult_StarStartPos);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Guide->coords, &boardResult_GuideLeavePos, &boardResult_Guide->coords, 20));
    HuAudFXPlay(0x16D);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_MillenniumStar->coords, &boardResult_StarArrivePos, &boardResult_MillenniumStar->coords, 40));
    HuParticleEmitterParamSet(sparkle, 20.0f, 30.0f, 20.0f);
    HuParticleFlagSet(sparkle, 0, 1);
    HuParticleEmitterWidthSet(sparkle, 300.0f);
    while (TRUE) {
        HuParticleEmitterPosSet(sparkle, boardResult_MillenniumStar->coords.x, boardResult_MillenniumStar->coords.y, boardResult_MillenniumStar->coords.z);
        if (HuPrcChildGet(HuPrcCurrentGet()) == 0) {
            break;
        }
        HuPrcVSleep();
    }
    starSway = omAddObj(0x1000, 0, 0, -1, boardResult_UpdateStarSway);
    starSway->rot.y = 30.0f;
    starSway->rot.z = 10.0f;
    HuAudFXPlay(0x159);
    MBDDlgWinExecQuiet(-1, 0x1417);
    st[0] = 0xFF;
    st[1] = 0xBF;
    st[2] = 0x7F;
    for (i = 0; i < 255; i += 10) {
        for (j = 0; j < 3; j++) {
            timer[j] = st[j] - i;
            if (timer[j] < 0) {
                timer[j] = 0;
            }
            Hu3DModelTPLvlSet(boardResult_Clouds[j]->omObj1->model[0], timer[j]);
        }
        HuPrcVSleep();
    }
    omDelObj(cloudScroll);
    for (i = 0; i < 3; i++) {
        MBDModelKill(boardResult_Clouds[i]);
    }
    HuPrcVSleep();
    for (i = 0; i < 6; i++) {
        boardResult_Clouds[i] = MBDModelFileCreate(0x1301C9, -1, 1.0f, 0.0f, NULL);
        Hu3DModelColorChangeInit(boardResult_Clouds[i]->omObj1->model[0]);
        Hu3DModelTPLvlSet(boardResult_Clouds[i]->omObj1->model[0], ~(i << 5));
        HuVecCopyXYZ(&boardResult_Clouds[i]->coords, 0.0f, -5000.0f, 0.0f);
        HuVecCopyXYZ(&boardResult_Clouds[i]->scale, 1.0f - i * 0.1f, 1.0f - i * 0.1f, 1.0f - i * 0.1f);
        MBDModelTempAllocFree(boardResult_Clouds[i]);
    }
    cloudProc = omAddPrcObj(boardResult_MoveClouds, 0x1000, 0, 0);
    voice = HuAudFXPlay(0x16E);
    omDelObj(starSway);
    for (i = 0; i < 4; i++) {
        MBDMotionShiftSet(boardResult_Players[i]->player_obj, 6, 0, 5, 2);
        MBDPlayerPosMoveCreate(&boardResult_Players[i]->player_obj->coords, &boardResult_RevealStartPos[i], &boardResult_Players[i]->player_obj->coords, 20);
        MBDPlayerPosMoveCreate(&boardResult_Platforms[3 - i]->coords, &boardResult_RevealStartPos[i], &boardResult_Platforms[3 - i]->coords, 20);
    }
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_MillenniumStar->coords, &boardResult_StarRevealPos, &boardResult_MillenniumStar->coords, 20));
    while (TRUE) {
        HuParticleEmitterPosSet(sparkle, boardResult_MillenniumStar->coords.x, boardResult_MillenniumStar->coords.y, boardResult_MillenniumStar->coords.z);
        if (HuPrcChildGet(HuPrcCurrentGet()) == 0) {
            break;
        }
        HuPrcVSleep();
    }
    starSway = omAddObj(0x1000, 0, 0, -1, boardResult_UpdateStarSway);
    starSway->rot.y = 30.0f;
    starSway->rot.z = 10.0f;
    for (i = 0; i < 4; i++) {
        count[i] = 2;
    }
    for (j = 0;; j++) {
        MBDArrayShuffle(st, 3);
        for (i = 0; i < 4; i++) {
            if (count[st[i]] == 2) {
                if ((j == 10 && kakusiMasuItemHis[3] == st[i]) || (j == 20 && kakusiMasuItemHis[2] == st[i]) || (j == 30 && kakusiMasuItemHis[1] == st[i])) {
                    count[st[i]] = 1;
                    boardResult_Players[st[i]]->player_obj->coords.y += charHeights.v[GwPlayer[st[i]].chr] - 80.0f;
                    voice = CharFXPlayPlayer(0x2AB, st[i]);
                    MBDMotionSet(boardResult_Players[st[i]]->player_obj, 4, 2);
                    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Platforms[3 - st[i]]->coords, &boardResult_OutPos[st[i]], &boardResult_Platforms[3 - st[i]]->coords, 20));
                } else {
                    n = 10 - j / 8;
                    if (n <= 0) {
                        n = 1;
                    }
                    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Players[st[i]]->player_obj->coords, &boardResult_ShufflePos[i * 4 + st[i]], &boardResult_Players[st[i]]->player_obj->coords, n));
                    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Platforms[3 - st[i]]->coords, &boardResult_ShufflePos[i * 4 + st[i]], &boardResult_Platforms[3 - st[i]]->coords, n));
                }
            } else if (count[st[i]] == 1) {
                if ((j == 12 && kakusiMasuItemHis[3] == st[i]) || (j == 22 && kakusiMasuItemHis[2] == st[i]) || (j == 32 && kakusiMasuItemHis[1] == st[i])) {
                    count[st[i]] = 0;
                    HuAudFXStop(voice);
                    CharFXPlayPlayer(0x286, st[i]);
                    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Players[st[i]]->player_obj->coords, &boardResult_OutPos[st[i]], &boardResult_Players[st[i]]->player_obj->coords, 10));
                    starSway->rot.y += 40.0f;
                    boardResult_CloudSpeed += 30.0f;
                }
            }
        }
        HuPrcChildWait();
        if (j == 32) {
            break;
        }
    }
    MBDDlgWinInsertCreateQuiet(-1, 0x1418, D_80101200_shared_board[GwPlayer[kakusiMasuItemHis[0]].chr], 0, 0, 0, 0);
    MBDDlgWinClose();
    MBDDlgWinKill();
    MBDMotionShiftSet(boardResult_Players[kakusiMasuItemHis[0]]->player_obj, -1, 0, 10, 2);
    boardResult_StopCloudsF = 1;
    while (boardResult_CloudSpeed > 50.0f) {
        boardResult_CloudSpeed -= 6.0f;
        starSway->rot.y -= 10.0f;
        HuPrcVSleep();
    }
    HuSndSeFadeOutAll(60);
    i = 0;
    while (boardResult_AreCloudsGone() == 0) {
        boardResult_Players[kakusiMasuItemHis[0]]->player_obj->coords.y += 2.0f;
        boardResult_Platforms[3 - kakusiMasuItemHis[0]]->coords.y += 2.0f;
        if (i == 60) {
            HuParticleFlagSet(sparkle, 1, 0);
            MBDPlayerPosMoveCreate(&boardResult_MillenniumStar->coords, &boardResult_StarFinalPos, &boardResult_MillenniumStar->coords, 30);
        }
        i++;
        HuPrcVSleep();
    }
    while (i < 90) {
        boardResult_Players[kakusiMasuItemHis[0]]->player_obj->coords.y += 2.0f;
        boardResult_Platforms[3 - kakusiMasuItemHis[0]]->coords.y += 2.0f;
        if (i == 60) {
            HuParticleFlagSet(sparkle, 1, 0);
            MBDPlayerPosMoveCreate(&boardResult_MillenniumStar->coords, &boardResult_StarFinalPos, &boardResult_MillenniumStar->coords, 30);
        }
        i++;
        HuPrcVSleep();
    }
    MBDCameraRangeSet(100.0f, 20000.0f);
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Players[kakusiMasuItemHis[0]]->player_obj->coords, &boardResult_WinnerPos[GwPlayer[kakusiMasuItemHis[0]].chr], &boardResult_Players[kakusiMasuItemHis[0]]->player_obj->coords, 20));
    HuPrcChildLink(HuPrcCurrentGet(), MBDPlayerPosMoveCreate(&boardResult_Platforms[3 - kakusiMasuItemHis[0]]->coords, &boardResult_WinnerPos[GwPlayer[kakusiMasuItemHis[0]].chr], &boardResult_Platforms[3 - kakusiMasuItemHis[0]]->coords, 20));
    HuPrcChildWait();
    for (i = 0; i < 4; i++) {
        if (i != kakusiMasuItemHis[0]) {
            MBDPlayerModelKill(i);
            MBDModelKill(boardResult_Platforms[3 - i]);
        }
    }
    HuAuraKill(boardResult_MillenniumStar->omObj1->model[0]);
    MBDModelKill(boardResult_MillenniumStar);
    MBDModelKill(boardResult_Guide);
    HuWinAllKill();
    boardResult_CeremonyDoneF = 1;
    HuParticleEmitterKill(sparkle);
    omDelPrcObj(cloudProc);
    for (i = 0; i < 6; i++) {
        MBDModelKill(boardResult_Clouds[i]);
    }
    HuPrcSleep(5);
    omAddPrcObj(boardResult_RunFireworks, 0x1000, 0, 0);
    HuPrcSleep(1);
    HuAudFXPlay(GwPlayer[kakusiMasuItemHis[0]].chr + 0x27E);
    HuCharTexAnimStart(boardResult_Players[kakusiMasuItemHis[0]]->player_obj->omObj1->model[0], 2, GwPlayer[kakusiMasuItemHis[0]].chr, boardResult_CharMotions[kakusiMasuItemHis[0]].winnerMotion);
    MBDMotionSet(boardResult_Players[kakusiMasuItemHis[0]]->player_obj, 2, 0);
    MBDModelMotionWait(boardResult_Players[kakusiMasuItemHis[0]]->player_obj);
    HuAudFXPlay(0x177);
    MBDMotionSet(boardResult_Players[kakusiMasuItemHis[0]]->player_obj, 5, 2);
    winSprite = MBDSprSetCreate(1, 0);
    data = DataRead(0x1301C6);
    *winSprite->unk_0C = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(winSprite->unk_0A, 0, *winSprite->unk_0C, 0);
    HuSprPriSet(winSprite->unk_0A, 0, 1);
    HuSprAttrSet(winSprite->unk_0A, 0, 0);
    HuSprPosSet(winSprite->unk_0A, 0, 160, 184);
    HuPrcSleep(30);
    for (i = 0; i < 4; i++) {
        if (!(GwPlayer[i].stat & 1)) {
            break;
        }
    }
    if (i != 4) {
        while (TRUE) {
            for (i = 0; i < 4; i++) {
                if (!(GwPlayer[i].stat & 1) && (D_800C9520_main[GwPlayer[i].pad] & 0xD000)) {
                    break;
                }
            }
            if (i != 4) {
                break;
            }
            HuPrcVSleep();
        }
    } else {
        HuPrcSleep(30);
    }
}

// Process: runs the opening and the ceremony, then asks to leave.
void boardResult_Main(void) {
    boardResult_PlayOpening();
    boardResult_RunCeremony();
    D_800D530C_main = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

extern s16 kakusiMasuItemHis[];

// Cleans up, updates records and flags and leaves the overlay.
void boardResult_Exit(void) {
    if (WipeStatGet() != 0) {
        return;
    }
    boardResult_CloseView();
    boardResult_CloseBoardSystems();
    if (boardResult_CeremonyDoneF == 0) {
        HuWinAllKill();
    }
    if (!(GwSystem.playMode & 4)) {
        GWPlayNumInc(-1);
        GWCharPlayNumInc(-1, GwPlayer[kakusiMasuItemHis[0]].chr);
    }
    if (GwSystem.playMode & 4) {
        if (_CheckFlag(0) != 0) {
            _ClearFlag(0);
            _ClearFlag(0x28);
        }
    } else if (_CheckFlag(0) != 0) {
        _ClearFlag(0);
        _ClearFlag(0x16);
        SLSaveBoard(1);
    } else {
        SLSaveCommon(1);
    }
    omOvlGotoEx(0x55, 0, 0x4190);
}

// Fades out once leaving is asked for.
void boardResult_WatchEnd(omObjData *obj) {
    if (D_800D530C_main != 0) {
        WipeCreateOut(2, 20);
        HuSndSeFadeOutAll(40);
        obj->func = boardResult_Exit;
    }
}

// Starts the shared board systems.
void boardResult_InitBoardSystems(void) {
    MBDModelInit();
    MBDPlayerModelInit();
    MBDLandSlotClear();
    MBDSprSetInit();
}

// Closes the shared board systems.
void boardResult_CloseBoardSystems(void) {
    MBDSprSetKillAll();
    MBDFollowObjKillAll();
    MBDPlayerModelKillAll();
    MBDWaitModelKill();
}

// Sets up the camera, light and background.
void boardResult_InitView(void) {
    Hu3DCamInit(1);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    MBDBackArchiveInit(hvq_data_ROM_START);
    MBDBackLoad(0);
    MBDCameraRangeSet(1000.0f, 10000.0f);
}

// Closes the background.
void boardResult_CloseView(void) {
    MBDBackKill();
    MBDBackClose();
}

const BoardResultMessageList boardResult_TieMessages = { { 5139, 5140, 5141 } };
const u32 boardResult_Padding[] = { 0, 0 };
