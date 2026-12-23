#include "common.h"
#include "fridged_bridges.h"

// Declared here with no return value, as the calls in this file were compiled.
void fridgedBridges_SplashCreate(s32, u16, f32, f32, f32);

extern FBCamBuf fridgedBridges_CameraState[];

// Set up the cameras, the four screen quadrants, lights, players, bridges, splashes and fish.
void fridgedBridges_OverlayMain(void) {
    omObjData *obj;
    s32 i;

    omInitObjMan(60, 0);
    omSysObjInit();
    Hu3DAnimInit(16);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 0x40);
    CharVoiceInit();
    omCameraInitMulti(4);
    omCameraViewAddMulti(4);
    for (i = 0; i < 4; i++) {
        CZoomM[i] = 1340.0f;
        CRotM[i].x = -60.0f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
        CenterM[i].x = -320.0f;
        CenterM[i].y = 100.0f;
        CenterM[i].z = -420.0f;
        D_800CCF98_main[i] = 5000.0f;
        D_800D4198_main[i] = 1000.0f;
        Hu3DCamModelHookSet(i, Hu3DGridDrawView, &fridgedBridges_CameraState[i]);
    }
    obj = omAddObj(0x7FDA, 0, 0, -1, fridgedBridges_CameraUpdate);
    obj->work[0] = 4;
    omSetStatBit(obj, 0xA0);
    ScissorSet(0, 1.0f, 1.0f, 159.0f, 119.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 320.0f, 240.0f, 511.0f);
    ScissorSet(1, 161.0f, 1.0f, 319.0f, 119.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 960.0f, 240.0f, 511.0f);
    ScissorSet(2, 1.0f, 121.0f, 159.0f, 239.0f);
    ViewportSet(2, 640.0f, 480.0f, 511.0f, 320.0f, 720.0f, 511.0f);
    ScissorSet(3, 161.0f, 121.0f, 319.0f, 239.0f);
    ViewportSet(3, 640.0f, 480.0f, 511.0f, 960.0f, 720.0f, 511.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 3000.0f);
    Hu3DCamSetPerspective(1, 45.0f, 80.0f, 3000.0f);
    Hu3DCamSetPerspective(2, 45.0f, 80.0f, 3000.0f);
    Hu3DCamSetPerspective(3, 45.0f, 80.0f, 3000.0f);
    Hu3DBGColorSet(0, 0, 0);
    HmfLightMaxSet(3);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, 3.0f, 89.0f, 80.0f);
    HmfLightStatSet(1, 1, 1);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(3, -115.0f, 6.0f, -33.0f);
    HmfLightStatSet(2, 1, 1);
    omAddObj(0, 0, 0, -1, fridgedBridges_GameInit);
    {
        omObjData *o = omAddObj(10, 8, 0, -1, fridgedBridges_CourseCreate);

        fridgedBridges_CourseObj = o;
        omSetStatBit(o, 0xA0);
    }
    MgFlowInit(fridgedBridges_FlowData);
    D_800EB930_minigame = 46;
    D_800EB932_minigame = 30;
    omMakeGroup(0, 4);
    fridgedBridges_PlayerObjs = omGetGroupMemberList(0);
    omAddObj(20, 6, 9, 0, (void (*)(omObjData *))fridgedBridges_Player1Create);
    omAddObj(20, 6, 9, 0, (void (*)(omObjData *))fridgedBridges_Player2Create);
    omAddObj(20, 6, 9, 0, (void (*)(omObjData *))fridgedBridges_Player3Create);
    omAddObj(20, 6, 9, 0, (void (*)(omObjData *))fridgedBridges_Player4Create);
    {
        omObjData *o = omAddObj(30, 20, 0, -1, fridgedBridges_BridgesCreate);

        fridgedBridges_BridgesObj = o;
        omSetStat(o, 0x100);
    }
    fridgedBridges_PathsCreate();
    fridgedBridges_SplashPoolCreate();
}

// Clear the intro and result objects and the winner, then start the main loop.
void fridgedBridges_GameInit(omObjData *obj) {
    fridgedBridges_ResultObj = 0;
    fridgedBridges_IntroObj = 0;
    fridgedBridges_RaceOver = 0;
    fridgedBridges_Winner = -1;
    obj->func = fridgedBridges_GameMain;
}

// Follow the minigame's flow: intro, play (winner or time up), result and exit.
void fridgedBridges_GameMain(omObjData *obj) {
    u16 players[4];
    u16 count;
    s32 i;

    if (fridgedBridges_ExitStarted == 0) {
        switch ((u8)MgFlowUpdate()) {
            case 0:
                if (fridgedBridges_IntroObj == NULL) {
                    fridgedBridges_IntroState = 0;
                    fridgedBridges_IntroObj = omAddObj(4, 0, 0, -1, fridgedBridges_Intro);
                }
                break;
            case 1:
            case 4:
                break;
            case 2:
                if (fridgedBridges_RaceOver == 1) {
                    if (fridgedBridges_Winner == -1) {
                        count = 0;
                        for (i = 0; i < 4; i++) {
                            if (((FridgedPlayerData *)fridgedBridges_PlayerObjs[i]->data)->reachedGoal == 1) {
                                players[count++] = i;
                            }
                        }
                        if (count == 1) {
                            fridgedBridges_Winner = players[0];
                        } else {
                            fridgedBridges_Winner = players[rand8() % count];
                        }
                        fridgedBridges_FlowWinner = fridgedBridges_Winner;
                    } else if ((u16)fridgedBridges_NoneFallingCheck() == 1) {
                        MgFlowStateSet(3);
                    }
                } else if ((u16)MgFlowTimeGet() == 0x1518) {
                    fridgedBridges_RaceOver = 1;
                    fridgedBridges_FlowData[6] = 4;
                    MgFlowStateSet(3);
                }
                break;
            case 3:
                if (fridgedBridges_ResultObj == NULL) {
                    fridgedBridges_ResultObj = omAddObj(4, 0, 0, -1, fridgedBridges_Result);
                    if (fridgedBridges_Winner != -1) {
                        fridgedBridges_ResultState = 0;
                    } else {
                        fridgedBridges_ResultState = 6;
                    }
                }
                break;
            case 5:
                WipeCreateOut(0, 20);
                HuAudSeqFadeOut(30);
                HuAudFXFadeOutAll(30);
                fridgedBridges_ExitStarted = 1;
                break;
        }
    } else if (WipeStatGet() == 0) {
        fridgedBridges_Exit();
    }
}

const char fridgedBridges_CubeName0[] = "m236_004b-cube51";

const char fridgedBridges_CubeName1[] = "m236_004b-cube42";

const char fridgedBridges_CubeName2[] = "m236_004b-cube52";

const char fridgedBridges_CubeName3[] = "m236_004b-cube50";

// Load each player's course and sea models.
void fridgedBridges_CourseCreate(omObjData *obj) {
    s32 i;

    for (i = 0; i < 4; i++) {
        obj->model[i] = ModelRead3(fridgedBridges_CourseModelFiles[i], 0x699);
        obj->model[i + 4] = ModelRead3(fridgedBridges_SeaModelFiles[i], 0x689);
        Hu3DModelCameraSet(obj->model[i], fridgedBridges_CameraMasks[i]);
        Hu3DModelCameraSet(obj->model[i + 4], fridgedBridges_CameraMasks[i]);
        fridgedBridges_SeaScrollPos[i].u = 0.0f;
        fridgedBridges_SeaScrollPos[i].v = 0.0f;
        HuTexSizeGet("sea_01_DEF", &fridgedBridges_SeaScrollSizes[i]);
        Hu3DModelVtxBufferCopy(obj->model[i + 4]);
    }
    fridgedBridges_FishCreate();
    obj->func = fridgedBridges_SeaScroll;
}

// Scroll the sea textures.
void fridgedBridges_SeaScroll(omObjData *obj) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if ((u16)omPauseChk() + D_800D6A90_main == 0) {
            fridgedBridges_SeaScrollPos[i].u += 0.1f;
            fridgedBridges_SeaScrollPos[i].v += 0.1f;
        }
        Hu3DModelObjTexScrollSet(obj->model[i + 4], fridgedBridges_SeaScrollPos[i].u, fridgedBridges_SeaScrollPos[i].v,
                           fridgedBridges_SeaScrollSizes[i].a, fridgedBridges_SeaScrollSizes[i].b, fridgedBridges_SeaScrollFlags[i], 0);
    }
}

// Set up player 1.
void fridgedBridges_Player1Create(omObjData *obj) {
    fridgedBridges_PlayerInit(obj, 0);
}

// Set up player 2.
void fridgedBridges_Player2Create(omObjData *obj) {
    fridgedBridges_PlayerInit(obj, 1);
}

// Set up player 3.
void fridgedBridges_Player3Create(omObjData *obj) {
    fridgedBridges_PlayerInit(obj, 2);
}

// Set up player 4.
void fridgedBridges_Player4Create(omObjData *obj) {
    fridgedBridges_PlayerInit(obj, 3);
}

// Load a player's models and motions and set the starting values.
void fridgedBridges_PlayerInit(omObjData *obj, s16 player) {
    FridgedPlayerData *data;
    s8 chr;
    s32 dir;

    data = obj->data = HuMemAllocTag(sizeof(FridgedPlayerData), 0x7918);
    data->player = player;
    data->motion = 0;
    data->velX = data->velZ = 0.0f;
    data->accelX = data->accelZ = 0.0f;
    data->cpuPath = fridgedBridges_CpuPathSelect(obj);
    data->cpuPoint = 1;
    data->cpuDir = 1;
    data->piecesPlaced = 0;
    data->piecesTaken = 0;
    data->state = 1;
    data->carrying = 0;
    data->rescueObj = NULL;
    data->reachedGoal = 0;
    data->stepTimer = 0;
    data->slideTimer = 0;
    data->bumped = 0;
    data->bumpTimer = 0;
    data->cpuReverseTimer = 0;
    chr = GwPlayer[player].chr;
    dir = D_800A178C_main[chr][0];
    obj->model[0] = ModelRead3(dir | D_800A178C_main[chr][1], 0x20699);
    omSetTra(obj, fridgedBridges_StartPos[player].x, fridgedBridges_StartPos[player].y, fridgedBridges_StartPos[player].z);
    obj->model[1] = ModelRead2(9, 0xA89);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    obj->model[2] = ModelRead3(0x450011, 0xA9D);
    obj->model[3] = ModelRead3(0x450012, 0x69D);
    obj->model[4] = ModelRead3(dir | D_800A178C_main[chr][2], 0x2068D);
    HuCharTexAnimLoad(obj->model[4], 2, chr, HuCharDataIdTableGet(chr, 2, 0));
    Hu3DModelDynamicFree(obj->model[4]);
    obj->model[5] = HuSprAnimDataLoad(HuCharDataIdTableGet(chr, 2, 1));
    Hu3DModelCameraSet(obj->model[0], fridgedBridges_CameraMasks[player]);
    Hu3DModelCameraSet(obj->model[1], fridgedBridges_CameraMasks[player]);
    Hu3DModelCameraSet(obj->model[2], fridgedBridges_CameraMasks[player]);
    Hu3DModelCameraSet(obj->model[3], fridgedBridges_CameraMasks[player]);
    Hu3DModelCameraSet(obj->model[4], fridgedBridges_CameraMasks[player]);
    if (player < 2) {
        omSetRot(obj, 0.0f, 0.0f, 0.0f);
    } else {
        omSetRot(obj, 0.0f, 180.0f, 0.0f);
    }
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 2));
    if (chr == 5) {
        MotionRead(obj, 3, 0x45000D);
        MotionRead(obj, 7, 0x45000E);
        MotionRead(obj, 8, 0x45000F);
    } else {
        MotionRead(obj, 3, HuCharDataIdGet(chr, 0x12));
    }
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0xD));
    MotionRead(obj, 5, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 6, HuCharDataIdGet(chr, 0x36));
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 3, 2);
    omSetSca(obj, fridgedBridges_CharScale[chr], fridgedBridges_CharScale[chr], fridgedBridges_CharScale[chr]);
    fridgedBridges_CameraFollowCreate(obj);
    data->safeX = obj->trans.x;
    data->safeY = obj->trans.y;
    data->safeZ = obj->trans.z;
    data->safeGround = 0x100;
    obj->func = fridgedBridges_PlayerMove;
}

// Move from the stick (or the computer), pick up and place pieces, fall off and reach the goal.
void fridgedBridges_PlayerMove(omObjData *obj) {
    FridgedHit hit;
    s8 stickX;
    s8 stickY;
    FridgedPlayerData *data;
    u16 pad;
    f32 length;
    f32 angle;
    s32 misses;

    data = obj->data;
    pad = GwPlayer[data->player].pad;
    if ((u8)MgFlowStateGet() == 2) {
        if (!(GwPlayer[data->player].stat & 1)) {
            stickX = D_800CBB6E_main[pad];
            stickY = D_800D20A1_main[pad];
        } else {
            fridgedBridges_CpuStickGet(obj, &stickX, &stickY);
        }
    } else {
        stickX = stickY = 0;
    }
    if (data->bumpTimer != 0) {
        if (--data->bumpTimer == 0) {
            data->bumped = 0;
        }
    }
    if (data->state == 0) {
        stickX = stickY = 0;
    }
    length = HuSqrtf(stickX * stickX + stickY * stickY) * 0.08f;
    angle = atan2df(stickX, -stickY);
    if (stickX != 0 || stickY != 0) {
        data->accelX = sindf(angle) * length;
        data->accelZ = cosdf(angle) * length;
        omSetRot(obj, 0.0f, angle, 0.0f);
        if (length > 2.5f) {
            if (data->motion != 2) {
                if (GwPlayer[data->player].chr == 5 && data->carrying == 1) {
                    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[8]].unk02, 0, 6, 2);
                } else {
                    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[2]].unk02, 0, 6, 2);
                }
                data->motion = 2;
                data->stepTimer = 0;
            }
            if (data->stepTimer == 0) {
                CharFXPlayPlayer(0x28, data->player);
                data->stepTimer = 12;
            } else {
                data->stepTimer--;
            }
        } else {
            if (data->motion != 1) {
                if (GwPlayer[data->player].chr == 5 && data->carrying == 1) {
                    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[3]].unk02, 0, 6, 2);
                } else {
                    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[1]].unk02, 0, 6, 2);
                }
                data->motion = 1;
                data->stepTimer = 0;
            }
            if (data->stepTimer == 0) {
                CharFXPlayPlayer(0x1F, data->player);
                data->stepTimer = 22;
            } else {
                data->stepTimer--;
            }
        }
        data->slideTimer = 0;
    } else {
        data->accelX = data->accelZ = 0.0f;
        if (data->motion != 0) {
            if (GwPlayer[data->player].chr == 5 && data->carrying == 1) {
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[7]].unk02, 0, 6, 2);
            } else {
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].unk02, 0, 6, 2);
            }
            data->motion = 0;
        }
        if (data->velX != 0.0f || data->velZ != 0.0f) {
            if (data->slideTimer == 0) {
                CharFXPlayPlayer(0xD3, data->player);
                data->slideTimer = 11;
            } else {
                data->slideTimer--;
            }
        }
    }
    if (fabs(data->velX) < 0.1f) {
        data->velX = 0.0f;
    }
    if (fabs(data->velZ) < 0.1f) {
        data->velZ = 0.0f;
    }
    if (data->carrying != 0) {
        data->accelX *= 0.85f;
        data->accelZ *= 0.85f;
    }
    data->velX += data->accelX;
    data->velZ += data->accelZ;
    length = HuSqrtf(data->velX * data->velX + data->velZ * data->velZ);
    if (length != 0.0f) {
        data->velX /= length;
        data->velZ /= length;
        if (length > 16.0f) {
            length = 16.0f;
        }
    }
    data->velX = length * data->velX;
    data->velZ = length * data->velZ;
    if (data->state == 0 || fridgedBridges_Winner != -1) {
        data->velX = data->velZ = 0.0f;
    }
    if (fridgedBridges_PieceTouchCheck(obj, obj->trans.x + data->velX, obj->trans.y, obj->trans.z + data->velZ) == 1) {
        if (data->carrying == 0) {
            fridgedBridges_PiecePickup(obj);
            HuAudFXPlayPlayerChecked(0x42D, data->player);
            data->cpuPath = fridgedBridges_CpuPathSelect(obj);
            data->cpuPoint = 1;
            data->cpuDir = 1;
        }
        data->velX = data->velZ = 0.0f;
    }
    fridgedBridges_FishPush(obj);
    omSetTra(obj, obj->trans.x + data->velX, obj->trans.y, obj->trans.z + data->velZ);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    data->velX *= 0.8f;
    data->velZ *= 0.8f;
    hit.pos.x = obj->trans.x;
    hit.pos.y = obj->trans.y;
    hit.pos.z = obj->trans.z;
    misses = fridgedBridges_GroundCheck(obj, &hit);
    if (hit.dist[8] != -10000.0f) {
        misses = 0;
    }
    if ((u16)misses >= 6) {
        data->state = 2;
        data->fallVelX = sindf(angle) * 10.0f;
        data->fallVelZ = cosdf(angle) * 10.0f;
        data->fallVelY = -1.2f;
        data->motion = 0;
        data->stepTimer = 0;
        obj->func = fridgedBridges_PlayerFall;
        data->cameraObj->work[0] = 0;
        Hu3DMotionAttrChange(obj->model[0], 1, 1);
    }
    if (data->groundType == fridgedBridges_GapGroundTypes[data->piecesPlaced] && data->carrying == 1) {
        fridgedBridges_PiecePlace(obj);
        if (data->piecesPlaced != 2) {
            data->cpuDir = -1;
            data->cpuPoint--;
        }
    } else if (data->groundType == 0x600) {
        fridgedBridges_RaceOver = 1;
        data->reachedGoal = 1;
    }
    if (data->state != 2) {
        data->safeGround = data->groundType;
        data->safeX = obj->trans.x;
        data->safeY = obj->trans.y;
        data->safeZ = obj->trans.z;
    }
}

// Fall into the water, splash, and grow the ice block around the player.
void fridgedBridges_PlayerFall(omObjData *obj) {
    FridgedPlayerData *data = obj->data;

    obj->trans.x += data->velX;
    obj->trans.y += data->fallVelY;
    obj->trans.z += data->velZ;
    fridgedBridges_FishPush(obj);
    fridgedBridges_LedgeClear(obj);
    data->velX *= 0.91f;
    data->velZ *= 0.91f;
    data->fallVelY *= 1.3f;
    if (obj->trans.y <= -150.0f) {
        obj->trans.y = -150.0f;
        omVibrate(data->player, 2, 2, 20);
        CharFXPlayPlayer(0x70, data->player);
        fridgedBridges_SplashCreate(0, data->player, obj->trans.x, -150.0f, obj->trans.z);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        data->iceTimer = 29;
        data->iceScale = 0.1f;
        data->state = 3;
        Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(obj->model[3], data->iceScale, data->iceScale, data->iceScale);
        HuAudFXPlayPlayerChecked(0x42F, data->player);
        obj->func = fridgedBridges_PlayerFreeze;
        data->bumped = 0;
        data->bumpTimer = 0;
        if (fridgedBridges_RaceOver == 0) {
            fridgedBridges_RescueCreate(obj);
            fridgedBridges_RespawnPosSet(obj);
        }
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, -100.0f, obj->trans.z);
}

// Blink between the character and the ice block while the block grows.
void fridgedBridges_PlayerFreeze(omObjData *obj) {
    FridgedPlayerData *data = obj->data;

    if (--data->iceTimer != 0) {
        if (data->iceTimer & 1) {
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            Hu3DModelAttrChange(obj->model[3], 4, 4);
            if (data->carrying == 1) {
                Hu3DModelAttrChange(fridgedBridges_BridgesObj->model[data->player * 5], 4, 0);
            }
        } else {
            Hu3DModelAttrChange(obj->model[3], 4, 0);
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            if (data->carrying == 1) {
                Hu3DModelAttrChange(fridgedBridges_BridgesObj->model[data->player * 5], 4, 4);
            }
        }
        data->iceScale += 0.03f;
        Hu3DModelScaleSet(obj->model[3], data->iceScale, data->iceScale, data->iceScale);
    } else {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(fridgedBridges_BridgesObj->model[data->player * 5], 4, 4);
        Hu3DModelAttrChange(obj->model[3], 4, 0);
        data->bobAngle = 0.0f;
        Hu3DModelScaleSet(obj->model[3], 1.0f, 1.0f, 1.0f);
        obj->func = fridgedBridges_PlayerBob;
    }
}

// Bob the frozen player up and down in the water.
void fridgedBridges_PlayerBob(omObjData *obj) {
    FridgedPlayerData *data = obj->data;

    obj->trans.y += sindf(data->bobAngle);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
    data->bobAngle += 5.0f;
    if (data->bobAngle >= 360.0f) {
        data->bobAngle -= 360.0f;
    }
}

// Does nothing: the player waits for the rescuer.
void fridgedBridges_PlayerWait(void) {
}

// Turn the winner to face forward, then switch to the first motion.
void fridgedBridges_WinnerTurn(omObjData *obj) {
    f32 diff = -obj->rot.y;
    f32 step;

    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff < 180.0f) {
        if (diff > 5.0f) {
            obj->rot.y += 5.0f;
        } else {
            obj->rot.y += diff;
        }
    } else {
        if (360.0f - diff > 5.0f) {
            obj->rot.y -= 5.0f;
        } else {
            obj->rot.y -= 360.0f - diff;
        }
    }
    if (obj->rot.y >= 360.0f) {
        obj->rot.y -= 360.0f;
    }
    if (obj->rot.y < 0.0f) {
        obj->rot.y += 360.0f;
    }
    if (obj->rot.y < 0.0001f) {
        obj->work[0] = 1;
        Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].unk02, 0, 6, 2);
        obj->func = NULL;
    }
}

// Shrink away a carried piece, then play the losing motion.
void fridgedBridges_LoserPose(omObjData *obj) {
    FridgedPlayerData *data = obj->data;
    FbNode *node;

    if (data->carrying == 1) {
        node = Hu3DModelObjGroupGet(obj->model[0], fridgedBridges_ItemHookName);
        data->pieceScale -= 0.1f;
        node->scale.x = data->pieceScale;
        node->scale.y = data->pieceScale;
        node->scale.z = data->pieceScale;
        if (!(data->pieceScale <= 0.0f)) {
            return;
        }
        Hu3DModelAttrChange(fridgedBridges_BridgesObj->model[data->player * 5], 0x4004, 4);
        fridgedBridges_PlayerMotionRestore(obj);
    }
    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[6]].unk02, 0, 6, 0);
    obj->func = NULL;
}

// Mirror the computer paths and camera paths into the four quadrants.
void fridgedBridges_PathsCreate(void) {
    f32 sign[2][4];
    s32 i, j, k;

    sign[0][0] = 1.0f;
    sign[0][1] = -1.0f;
    sign[0][2] = 1.0f;
    sign[0][3] = -1.0f;
    sign[1][0] = 1.0f;
    sign[1][1] = 1.0f;
    sign[1][2] = -1.0f;
    sign[1][3] = -1.0f;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 12; k++) {
                fridgedBridges_CpuPaths[i][j][k].x = fridgedBridges_CpuPathBase[j][k].x * sign[0][i];
                fridgedBridges_CpuPaths[i][j][k].z = fridgedBridges_CpuPathBase[j][k].z * sign[1][i];
            }
        }
        for (k = 0; k < 12; k++) {
            fridgedBridges_CameraPath[i][k].x = fridgedBridges_CameraPathBase[k].x * sign[0][i];
            fridgedBridges_CameraPath[i][k].z = fridgedBridges_CameraPathBase[k].z * sign[1][i];
        }
    }
}

const char fridgedBridges_ItemHookName[] = "item_hook";

// Computer player: steer along its path, speeding up or slowing down to avoid its fish.
void fridgedBridges_CpuStickGet(omObjData *obj, s8 *stickX, s8 *stickY) {
    FridgedPlayerData *data;
    FridgedFishWork *fish;
    u16 player;
    u16 path;
    u16 point;
    f32 speed;
    f32 angle;
    f32 diff;
    f32 dist;
    f32 dx;
    f32 dz;
    f32 dx2;
    f32 dz2;

    *stickY = 0;
    *stickX = 0;
    data = obj->data;
    player = data->player;
    path = data->cpuPath;
    point = data->cpuPoint;
    if (data->cpuReverseTimer != 0) {
        if (--data->cpuReverseTimer == 0) {
            data->cpuDir = -data->cpuDir;
            data->cpuPoint += data->cpuDir;
        }
    }
    dx = obj->trans.x - fridgedBridges_CpuPaths[player][path][point].x;
    dx *= dx;
    dz = obj->trans.z - fridgedBridges_CpuPaths[player][path][point].z;
    dz *= dz;
    if (HuSqrtf(dx + dz) < 80.0f) {
        data->cpuPath = fridgedBridges_CpuPathSelect(obj);
        data->cpuPoint += data->cpuDir;
        if (data->cpuPoint == 11 && data->cpuDir == 1) {
            data->cpuDir = -1;
        }
        if (data->cpuPoint == 0 && data->cpuDir == -1) {
            data->cpuDir = 1;
        }
        point = data->cpuPoint;
    }
    switch (GwPlayer[data->player].cpu_difficulty) {
        case 0:
            speed = 35.0f;
            break;
        case 1:
            speed = 42.0f;
            break;
        case 2:
            speed = 55.0f;
            break;
        case 3:
            speed = 65.0f;
            break;
    }
    speed *= data->cpuSpeedRate;
    if (data->cpuPath != 0) {
        speed *= 0.5f;
    }
    angle = atan2df(-(obj->trans.x - fridgedBridges_CpuPaths[player][path][point].x), obj->trans.z - fridgedBridges_CpuPaths[player][path][point].z);
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    diff = atan2df(-(obj->trans.x - fridgedBridges_FishObjs[data->player]->trans.x), obj->trans.z - fridgedBridges_FishObjs[data->player]->trans.z) - 360.0f;
    diff -= angle;
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    dx2 = obj->trans.x - fridgedBridges_FishObjs[data->player]->trans.x;
    dx2 *= dx2;
    dz2 = obj->trans.z - fridgedBridges_FishObjs[data->player]->trans.z;
    dz2 *= dz2;
    dist = HuSqrtf(dx2 + dz2);
    fish = fridgedBridges_FishObjs[data->player]->data;
    if (fish->state == 1) {
        if (dist < 170.0f) {
            if (fabs(diff) > 80.0) {
                speed = 65.0f;
            } else {
                if (data->cpuDir == 1 && (data->cpuPoint == 7 || data->cpuPoint == 8)) {
                    speed = 65.0f;
                    angle = atan2df(-(obj->trans.x - fridgedBridges_CpuPaths[player][path][point - 1].x), obj->trans.z - fridgedBridges_CpuPaths[player][path][point - 1].z);
                }
                if (data->cpuDir == -1 && data->cpuPoint >= 6 && data->cpuPoint <= 8) {
                    speed = 65.0f;
                    angle = atan2df(-(obj->trans.x - fridgedBridges_CpuPaths[player][path][point + 1].x), obj->trans.z - fridgedBridges_CpuPaths[player][path][point + 1].z);
                }
            }
        } else if (dist < 300.0f) {
            if (data->cpuDir == 1 && (data->cpuPoint == 7 || data->cpuPoint == 8)) {
                speed = 15.0f;
            }
            if (data->cpuDir == -1 && data->cpuPoint >= 6 && data->cpuPoint <= 8) {
                speed = 15.0f;
            }
        }
    } else if (fish->state == 0) {
        if (dist < 150.0f && fish->waitTimer < 5) {
            if (data->cpuDir == 1 && (data->cpuPoint == 7 || data->cpuPoint == 8)) {
                speed = 65.0f;
            }
            if (data->cpuDir == -1 && data->cpuPoint >= 6 && data->cpuPoint <= 8) {
                speed = 65.0f;
            }
        } else if (dist < 400.0f && fish->waitTimer < 5) {
            if (data->cpuDir == 1 && (data->cpuPoint == 7 || data->cpuPoint == 8)) {
                speed = 15.0f;
            }
            if (data->cpuDir == -1 && data->cpuPoint >= 6 && data->cpuPoint <= 8) {
                speed = 15.0f;
            }
        }
    }
    *stickX = sindf(angle) * speed;
    *stickY = cosdf(angle) * speed;
}

// Computer player: pick one of three paths and a speed rate. Lower difficulties stray more.
s16 fridgedBridges_CpuPathSelect(omObjData *obj) {
    FridgedPlayerData *data = obj->data;
    s16 result;

    data->cpuSpeedRate = 1.0f;
    switch (GwPlayer[data->player].cpu_difficulty) {
        case 0:
            result = (u8)(rand8() % 10) < 6 ? 0 : (u8)(rand8() % 3);
            if ((u8)(rand8() % 10) < 4) {
                data->cpuSpeedRate = 0.8f;
            }
            break;
        case 1:
            result = (u8)(rand8() % 10) < 7 ? 0 : (u8)(rand8() % 3);
            if ((u8)(rand8() % 10) < 4) {
                data->cpuSpeedRate = 0.8f;
            }
            break;
        case 2:
            result = 0;
            if ((u8)(rand8() % 10) < 5) {
                data->cpuSpeedRate = 0.8f;
            }
            break;
        case 3:
            result = 0;
            if ((u8)(rand8() % 10) < 6) {
                data->cpuSpeedRate = 0.8f;
            }
            break;
    }
    return result;
}

// Put a bridge piece on the player's item hook.
void fridgedBridges_PiecePickup(omObjData *obj) {
    FridgedPlayerData *data = obj->data;
    s16 player = data->player;
    s16 motion;

    data->carrying = 1;
    data->piecesTaken++;
    fridgedBridges_BridgesObj->work[2] &= ~(1 << data->player);
    Hu3DModelAttrChange(fridgedBridges_BridgesObj->model[data->player * 5 + 4], 4, 4);
    Hu3DModelScaleSet(fridgedBridges_BridgesObj->model[player * 5], 1.0f, 1.0f, 1.0f);
    Hu3DModelHookSet(fridgedBridges_BridgesObj->model[player * 5], obj->model[0], fridgedBridges_ItemHookName);
    Hu3DModelAttrChange(fridgedBridges_BridgesObj->model[player * 5], 0x4004, 0x4000);
    if (GwPlayer[data->player].chr == 5) {
        switch (data->motion) {
            case 0:
                motion = obj->motion[7];
                break;
            case 1:
                motion = obj->motion[3];
                break;
            case 2:
                motion = obj->motion[8];
                break;
        }
        Hu3DMotionCopy(obj->model[0], motion);
        Hu3DMotionAttrChange(obj->model[0], 2, 2);
    } else {
        Hu3DMotionOverlaySet(obj->model[0], HmfModelData[obj->motion[3]].unk02, 2);
    }
}

// Let go of the carried piece over the gap and lock the player's controls.
void fridgedBridges_PiecePlace(omObjData *obj) {
    FridgedPlayerData *data = obj->data;
    s16 player = data->player;
    omObjData *child;
    FridgedChildWork *work;

    data->carrying = 0;
    Hu3DModelAttrChange(fridgedBridges_BridgesObj->model[player * 5], 0x4000, 0);
    fridgedBridges_PlayerMotionRestore(obj);
    data->state = 0;
    child = omAddObj(10, 0, 0, -1, fridgedBridges_PieceDrop);
    work = OM_GET_WORK_PTR(child, FridgedChildWork);
    work->player = obj;
    work->timer = 0;
    work->speed = 3.0f;
    child->trans.x = sindf(obj->rot.y) * 80.0f + obj->trans.x;
    child->trans.z = cosdf(obj->rot.y) * 80.0f + obj->trans.z;
    child->trans.y = obj->trans.y + 80.0f;
    child->rot.y = obj->rot.y;
    child->rot.x = child->rot.z = 0.0f;
    Hu3DModelPosSet(fridgedBridges_BridgesObj->model[player * 5], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(fridgedBridges_BridgesObj->model[player * 5], obj->rot.x, obj->rot.y, obj->rot.z);
}

// Restore the player's motion after carrying.
void fridgedBridges_PlayerMotionRestore(omObjData *obj) {
    FridgedPlayerData *data = obj->data;
    s16 motion;

    if (GwPlayer[data->player].chr == 5) {
        switch (data->motion) {
            case 0:
                motion = obj->motion[0];
                break;
            case 1:
                motion = obj->motion[1];
                break;
            case 2:
                motion = obj->motion[2];
                break;
        }
        Hu3DMotionCopy(obj->model[0], motion);
    } else {
        HmfModelData[obj->model[0]].unk06 = 0xFF;
    }
}

// Create each player's three bridge sections and pieces, set to sink after a delay.
void fridgedBridges_BridgesCreate(omObjData *obj) {
    f32 sign[2][4];
    omObjData *child;
    s32 i;
    s32 j;

    sign[0][0] = 1.0f;
    sign[0][1] = -1.0f;
    sign[0][2] = 1.0f;
    sign[0][3] = -1.0f;
    sign[1][0] = 1.0f;
    sign[1][1] = 1.0f;
    sign[1][2] = -1.0f;
    sign[1][3] = -1.0f;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            fridgedBridges_BridgePos[i][j].x = fridgedBridges_BridgePosBase[j].x * sign[0][i];
            fridgedBridges_BridgePos[i][j].z = fridgedBridges_BridgePosBase[j].z * sign[1][i];
        }
        fridgedBridges_PiecePos[i][0] = fridgedBridges_PiecePosBase.x * sign[0][i];
        fridgedBridges_PiecePos[i][1] = fridgedBridges_PiecePosBase.z * sign[1][i];
    }
    for (i = 0; i < 4; i++) {
        obj->model[i * 5] = ModelRead3(0x450000, 0x20699);
        obj->model[i * 5 + 1] = ModelRead3(0x450001, 0x699);
        obj->model[i * 5 + 2] = ModelRead3(0x450002, 0x699);
        obj->model[i * 5 + 3] = ModelRead3(0x450003, 0x699);
        obj->model[i * 5 + 4] = ModelRead3(0x450000, 0x20699);
        Hu3DModelAttrChange(obj->model[i * 5], 4, 4);
        Hu3DModelAttrChange(obj->model[i * 5 + 1], 4, 4);
        Hu3DModelAttrChange(obj->model[i * 5 + 2], 4, 4);
        Hu3DModelAttrChange(obj->model[i * 5 + 3], 4, 4);
        Hu3DModelAttrChange(obj->model[i * 5 + 4], 4, 4);
        Hu3DModelCameraSet(obj->model[i * 5], fridgedBridges_CameraMasks[i]);
        Hu3DModelCameraSet(obj->model[i * 5 + 1], fridgedBridges_CameraMasks[i]);
        Hu3DModelCameraSet(obj->model[i * 5 + 2], fridgedBridges_CameraMasks[i]);
        Hu3DModelCameraSet(obj->model[i * 5 + 3], fridgedBridges_CameraMasks[i]);
        Hu3DModelCameraSet(obj->model[i * 5 + 4], fridgedBridges_CameraMasks[i]);
    }
    obj->work[2] = 0;
    omMakeGroup(1, 12);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            Hu3DModelAttrChange(obj->model[i * 5 + 1 + j], 4, 0);
            child = omAddObj(10, 1, 0, 1, fridgedBridges_BridgeSink);
            child->model[0] = obj->model[i * 5 + 1 + j];
            omSetTra(child, fridgedBridges_BridgePos[i][j].x, 0.0f, fridgedBridges_BridgePos[i][j].z);
            child->work[0] = j * 5 + 15;
            child->work[1] = 0;
            child->work[2] = i;
        }
    }
    obj->work[0] = 0;
    obj->func = fridgedBridges_BridgeSinkWait;
}

// Wait, then sink a bridge section with a splash.
void fridgedBridges_BridgeSink(omObjData *obj) {
    if (obj->work[0] == 0) {
        if (obj->work[1] == 0) {
            fridgedBridges_SplashCreate(0, ((u16 *)obj->work)[5], obj->trans.x, -100.0f, obj->trans.z);
            obj->work[1] = 1;
            if (fridgedBridges_SinkSePlayed == 0) {
                HuAudFXPlay(0x42C);
                fridgedBridges_SinkSePlayed = 1;
            }
        }
        if (obj->trans.y < -120.0f) {
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            omDelObj(obj);
            return;
        }
        obj->trans.y -= 8.0f;
        return;
    }
    obj->work[0]--;
}

// Wait until all twelve sections have sunk, then start handing out pieces.
void fridgedBridges_BridgeSinkWait(omObjData *obj) {
    s32 *flags = omGetGroupMemberList(1);
    s32 count = 0;
    s32 i;

    for (i = 0; i < 12; i++) {
        count += flags[i] == 0;
    }
    if (count == 12) {
        obj->work[0] = 1;
        obj->func = fridgedBridges_PieceSpawn;
    }
}

// Drop the piece into the water, then raise the bridge section in its place.
void fridgedBridges_PieceDrop(omObjData *obj) {
    FridgedChildWork *work = OM_GET_WORK_PTR(obj, FridgedChildWork);
    FridgedPlayerData *data = work->player->data;
    u16 model;

    if (work->timer == 0) {
        model = fridgedBridges_BridgesObj->model[data->player * 5];
        obj->trans.y -= work->speed;
        work->speed *= 1.4f;
        if (obj->trans.y < -100.0f) {
            work->timer = 1;
            fridgedBridges_SplashCreate(0, data->player, obj->trans.x, -160.0f, obj->trans.z);
            Hu3DModelAttrChange(model, 4, 4);
            model = fridgedBridges_BridgesObj->model[data->player * 5 + 1 + data->piecesPlaced];
            Hu3DModelAttrChange(model, 4, 0);
            HuAudFXPlayPlayerChecked(0x42B, data->player);
        }
        Hu3DModelPosSet(model, obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelRotSet(model, obj->rot.x, obj->rot.y, obj->rot.z);
    } else {
        model = fridgedBridges_BridgesObj->model[data->player * 5 + 1 + data->piecesPlaced];
        obj->trans.y += 8.0f;
        if (obj->trans.y >= 0.0f) {
            obj->trans.y = 0.0f;
        }
        Hu3DModelPosSet(model, fridgedBridges_BridgePos[data->player][data->piecesPlaced].x, obj->trans.y, fridgedBridges_BridgePos[data->player][data->piecesPlaced].z);
        Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
        if (obj->trans.y == 0.0f) {
            data->state = 1;
            data->piecesPlaced++;
            omDelObj(obj);
        }
    }
}

// Move a piece down while shrinking it away. Nothing in this overlay calls it.
void fridgedBridges_PieceShrink(omObjData *obj) {
    FridgedPlayerData *player = ((omObjData *)obj->work[0])->data;
    u16 model = fridgedBridges_BridgesObj->model[player->player * 5];
    f32 *scale;

    obj->trans.y -= 10.0f;
    Hu3DModelPosSet(model, obj->trans.x, obj->trans.y, obj->trans.z);
    scale = (f32 *)&obj->work[2];
    *scale -= 0.04f;
    if (*scale <= 0.0f) {
        Hu3DModelAttrChange(model, 4, 4);
        omDelObj(obj);
    } else {
        Hu3DModelScaleSet(model, *scale, *scale, *scale);
    }
}

// Make a new piece appear at the start for any player who has none waiting and has taken fewer than three.
void fridgedBridges_PieceSpawn(omObjData *obj) {
    FridgedPlayerData *data;
    omObjData *child;
    s32 bit;
    s32 i;

    for (i = 0; i < 4; i++) {
        data = fridgedBridges_PlayerObjs[i]->data;
        bit = 1 << i;
        if (!(bit & obj->work[2]) && data->piecesTaken != 3) {
            child = omAddObj(30, 1, 0, -1, fridgedBridges_PieceGrow);
            child->model[0] = obj->model[i * 5 + 4];
            omSetTra(child, fridgedBridges_PiecePos[i][0], 25.0f, fridgedBridges_PiecePos[i][1]);
            omSetSca(child, 1.0f, 0.0f, 1.0f);
            omSetRot(child, 0.0f, 0.0f, 0.0f);
            Hu3DModelPosSet(child->model[0], child->trans.x, child->trans.y, child->trans.z);
            Hu3DModelScaleSet(child->model[0], 1.0f, 0.0f, 1.0f);
            Hu3DModelAttrChange(child->model[0], 4, 0);
            obj->work[2] |= bit;
        }
    }
}

// Grow the new piece to full height.
void fridgedBridges_PieceGrow(omObjData *obj) {
    f32 *scale = (f32 *)&obj->work[0];

    *scale += 0.05f;
    if (*scale >= 1.0f) {
        *scale = 1.0f;
    }
    omSetSca(obj, 1.0f, *scale, 1.0f);
    if (*scale == 1.0f) {
        omDelObj(obj);
    }
}

// Intro: give everyone a piece, fade in, wait for the bridges to sink and pan the cameras back.
void fridgedBridges_Intro(omObjData *obj) {
    omObjData *player;
    omObjData **list;
    omObjData **slot = NULL; // unused start value, needed to match
    s32 i;

    switch ((u16)fridgedBridges_IntroState) {
        case 0:
            if (fridgedBridges_IntroPickupDone == 0) {
                for (i = 0; i < 4; i++) {
                    list = fridgedBridges_PlayerObjs;
                    slot = (omObjData **)(i * 4);
                    slot = (omObjData **)((s32)slot + (s32)list);
                    player = *slot;
                    if (((FridgedPlayerData *)player->data)->carrying == 0) {
                        // does nothing: both arms are the same, but it is needed to match
                        if (slot != NULL) {
                            fridgedBridges_PiecePickup(player);
                        } else {
                            fridgedBridges_PiecePickup(player);
                        }
                    }
                }
                fridgedBridges_IntroPickupDone = 1;
                fridgedBridges_CameraPanInit();
            }
            WipeCreateIn(0xFF, 16);
            fridgedBridges_IntroState = 1;
            break;
        case 1:
            if (WipeStatGet() == 0) {
                fridgedBridges_IntroState = 2;
                HuAudFXPlay(0x42E);
            }
            break;
        case 2:
            if (fridgedBridges_BridgesObj->work[0] == 1) {
                fridgedBridges_IntroState = 3;
            }
            break;
        case 3:
            if ((u16)fridgedBridges_CameraPan(40.0f) == 1) {
                for (i = 0; i < 4; i++) {
                    ((FridgedPlayerData *)fridgedBridges_PlayerObjs[i]->data)->cameraObj->work[0] = 1;
                }
                omDelObj(obj);
                fridgedBridges_IntroObj = 0;
                MgFlowStateSet(1);
            }
            break;
    }
}

// Result: run the winner to the finish spot, zoom in, play the win motion and give the coins.
void fridgedBridges_Result(omObjData *obj) {
    omObjData *winner;
    FridgedPlayerData *data;
    s16 model;
    f32 dx;
    f32 dz;
    s32 i;

    switch ((u16)fridgedBridges_ResultState) {
        case 0:
            winner = fridgedBridges_PlayerObjs[fridgedBridges_Winner];
            Hu3DModelAttrChange(winner->model[0], 4, 4);
            Hu3DModelAttrChange(winner->model[4], 4, 0);
            model = winner->model[0];
            winner->model[0] = winner->model[4];
            winner->model[4] = model;
            Hu3DMotionShiftSet(winner->model[0], HmfModelData[winner->motion[1]].unk02, 0, 6, 2);
            winner->rot.y = atan2df(fridgedBridges_WinnerPos[fridgedBridges_Winner].x - winner->trans.x,
                                    fridgedBridges_WinnerPos[fridgedBridges_Winner].z - winner->trans.z);
            fridgedBridges_ResultState = 1;
            break;
        case 1:
            winner = fridgedBridges_PlayerObjs[fridgedBridges_Winner];
            dx = fridgedBridges_WinnerPos[fridgedBridges_Winner].x - winner->trans.x;
            dx *= dx;
            dz = fridgedBridges_WinnerPos[fridgedBridges_Winner].z - winner->trans.z;
            dz *= dz;
            if (HuSqrtf(dx + dz) < 80.0f) {
                fridgedBridges_ResultState = 2;
            } else {
                winner->trans.x += sindf(winner->rot.y) * 10.0f;
                winner->trans.z += cosdf(winner->rot.y) * 10.0f;
                Hu3DModelPosSet(winner->model[1], winner->trans.x, 0.0f, winner->trans.z);
            }
            break;
        case 2:
            fridgedBridges_ResultZoomStep = -21.666666f;
            fridgedBridges_ResultRotStep.x = 2.0f / 3.0f;
            fridgedBridges_ResultRotStep.y = 0.0f;
            fridgedBridges_ResultRotStep.z = 0.0f;
            fridgedBridges_ResultZoomTimer = 30;
            fridgedBridges_ResultState = 3;
            fridgedBridges_PlayerObjs[fridgedBridges_Winner]->func = fridgedBridges_WinnerTurn;
            fridgedBridges_PlayerObjs[fridgedBridges_Winner]->work[0] = 0;
            break;
        case 3:
            if (--fridgedBridges_ResultZoomTimer != 0) {
                CZoomM[fridgedBridges_Winner] += fridgedBridges_ResultZoomStep;
                CRotM[fridgedBridges_Winner].x += fridgedBridges_ResultRotStep.x;
                CRotM[fridgedBridges_Winner].y += fridgedBridges_ResultRotStep.y;
                CRotM[fridgedBridges_Winner].z += fridgedBridges_ResultRotStep.z;
            } else {
                CZoomM[fridgedBridges_Winner] = 1065.0f;
                CRotM[fridgedBridges_Winner].x = -40.0f;
                CRotM[fridgedBridges_Winner].y = 0.0f;
                CRotM[fridgedBridges_Winner].z = 0.0f;
                fridgedBridges_ResultState = 4;
            }
            break;
        case 4:
            if (fridgedBridges_PlayerObjs[fridgedBridges_Winner]->work[0] == 1 && (MgFlowStateGet() & 0xFF) == 4) {
                data = fridgedBridges_PlayerObjs[fridgedBridges_Winner]->data;
                HuCharTexAnimStart(fridgedBridges_PlayerObjs[fridgedBridges_Winner]->model[0], 2,
                                   GwPlayer[data->player].chr,
                                   fridgedBridges_PlayerObjs[fridgedBridges_Winner]->model[5]);
                Hu3DMotionShiftSet(fridgedBridges_PlayerObjs[fridgedBridges_Winner]->model[0],
                                   HmfModelData[fridgedBridges_PlayerObjs[fridgedBridges_Winner]->motion[5]].unk02, 0, 6, 0);
                CharVoicePlay(D_800A178C_main[GwPlayer[fridgedBridges_Winner].chr][0] | 0x2F);
                fridgedBridges_ResultState = 5;
                for (i = 0; i < 4; i++) {
                    winner = fridgedBridges_PlayerObjs[i];
                    data = winner->data;
                    if (data->state != 3 && data->player != fridgedBridges_Winner) {
                        winner->func = fridgedBridges_LoserPose;
                    }
                    data->pieceScale = 1.0f;
                    if (data->player == fridgedBridges_Winner) {
                        GwPlayer[data->player].bonusCoin = 10;
                    }
                }
            }
            break;
        case 5:
            break;
        case 6:
            if ((MgFlowStateGet() & 0xFF) == 4) {
                for (i = 0; i < 4; i++) {
                    winner = fridgedBridges_PlayerObjs[i];
                    data = winner->data;
                    if (data->state != 3) {
                        winner->func = fridgedBridges_LoserPose;
                    }
                    data->pieceScale = 1.0f;
                }
                fridgedBridges_ResultState = 5;
            }
            break;
    }
}

// Check the ground at nine points around the player. Returns how many have none.
s32 fridgedBridges_GroundCheck(omObjData *obj, FridgedHit *hit) {
    Vec pos;
    FridgedPlayerData *data = obj->data;
    MinigameVtx16 *verts;
    u16 *face;
    f32 x;
    f32 y;
    f32 z;
    f32 best;
    f32 height;
    f32 angle;
    s16 model;
    s32 misses;
    s32 i;
    s32 j;

    misses = 0;
    data->groundType = -1;
    for (i = 0; i < 9; i++) {
        if (i != 8) {
            angle = i * 45.0f;
            x = pos.x = sindf(angle) * 55.0f + hit->pos.x;
            y = pos.y = hit->pos.y;
            z = pos.z = cosdf(angle) * 55.0f + hit->pos.z;
        } else {
            x = pos.x = hit->pos.x;
            y = pos.y = hit->pos.y;
            z = pos.z = hit->pos.z;
        }
        best = hit->dist[i] = -10000.0f;
        hit->type[i] = 0xFFFF;
        model = fridgedBridges_CourseObj->model[data->player];
        verts = HmfModelData[model].hmf->unk50;
        Hu3DGridHitCheck(model, D_800EBEB0_minigame, fridgedBridges_PointInFaceCallback, &pos);
        face = Hu3DGridHitListNext(D_800EBEB0_minigame);
        while (face != NULL) {
            height = HuFaceHeightGet(x, y, z, verts, face);
            if (height > best) {
                best = height;
                hit->dist[i] = height;
                hit->type[i] = *face & 0x3F00;
                if (i == 8) {
                    data->groundType = hit->type[8];
                }
            }
            face = Hu3DGridHitListNext(D_800EBEB0_minigame);
        }
        for (j = 0; j < data->piecesPlaced; j++) {
            pos.x = x - fridgedBridges_BridgePos[data->player][j].x;
            pos.z = z - fridgedBridges_BridgePos[data->player][j].z;
            model = fridgedBridges_BridgesObj->model[data->player * 5 + 1 + j];
            verts = HmfModelData[model].hmf->unk50;
            Hu3DGridHitCheck(model, D_800EBEB0_minigame, fridgedBridges_PointInFaceCallback, &pos);
            face = Hu3DGridHitListNext(D_800EBEB0_minigame);
            while (face != NULL) {
                height = HuFaceHeightGet(x, y, z, verts, face);
                if (height > best) {
                    best = height;
                    hit->dist[i] = height;
                    hit->type[i] = data->groundType = *face & 0x3F00;
                    if (i == 8) {
                        data->groundType = hit->type[8];
                    }
                }
                face = Hu3DGridHitListNext(D_800EBEB0_minigame);
            }
        }
        if (best == -10000.0f) {
            misses++;
        }
    }
    return misses;
}

// Callback for the face search: test one face against the point.
void fridgedBridges_PointInFaceCallback(s32 model, s32 indices, s32 verts, s32 pos) {
    fridgedBridges_PointInFace(pos, indices - 2, verts);
}

// Returns 1 if the point is inside the face, seen from above.
s32 fridgedBridges_PointInFace(Vec *pos, s16 *indices, MinigameVtx16 *verts) {
    f32 x = pos->x;
    f32 z = pos->z;
    s32 count = ((u16)*indices >> 14) + 2;
    MinigameVtx16 *a;
    MinigameVtx16 *b;
    s32 next;
    s32 i;

    indices++;

    if (HuTriSideXZ(x, z, &verts[indices[0]], &verts[indices[1]]) > 0.0f) {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            a = &verts[indices[i]];
            b = &verts[indices[next]];
            if (HuTriSideXZ(x, z, a, b) < 0.0f) {
                return 0;
            }
        }
    } else {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            a = &verts[indices[i]];
            b = &verts[indices[next]];
            if (HuTriSideXZ(x, z, a, b) > 0.0f) {
                return 0;
            }
        }
    }
    return 1;
}

// Push a falling player away from any ground still around them.
void fridgedBridges_LedgeClear(omObjData *obj) {
    FridgedHit hit;
    u16 tries;
    u16 misses;
    u16 i;
    u16 dir;
    f32 angle;
    f32 dx;
    f32 dz;

    tries = 0;
    do {
        hit.pos.x = obj->trans.x;
        hit.pos.y = obj->trans.y;
        hit.pos.z = obj->trans.z;
        fridgedBridges_GroundCheck(obj, &hit);
        misses = 0;
        for (i = 0; i < 8; i++) {
            if (hit.dist[i] == -10000.0f) {
                misses++;
            } else {
                dir = i + 4;
                if (dir > 8) {
                    dir = i - 4;
                }
                angle = dir * 45.0f;
                dx = sindf(angle) * 5.0f;
                dz = cosdf(angle) * 5.0f;
                obj->trans.x += dx;
                obj->trans.z += dz;
            }
        }
    } while (misses != 8 && ++tries < 4);
}

// Returns 1 if the player is within 80 of the waiting piece.
u16 fridgedBridges_PieceTouchCheck(omObjData *obj, f32 x, f32 y, f32 z) {
    s32 index = ((u16 *)obj->data)[1];
    f32 dx;
    f32 dz;
    f32 dist;

    if (!(fridgedBridges_BridgesObj->work[2] & (1 << index))) {
        return 0;
    }
    dx = x - fridgedBridges_PiecePos[index][0];
    dx *= dx;
    dz = z - fridgedBridges_PiecePos[index][1];
    dz *= dz;
    dist = HuSqrtf(dx + dz);
    if (HuSqrtf(6400.0f) < dist) {
        return 0;
    }
    return 1;
}

// Send the rescuer for a player who fell.
void fridgedBridges_RescueCreate(omObjData *obj) {
    FridgedPlayerData *data = obj->data;
    FridgedRescueWork *work;
    omObjData *rescuer;
    f32 angle;
    f32 x;
    f32 z;

    data->rescueObj = rescuer = omAddObj(40, 1, 0, -1, fridgedBridges_RescueUpdate);
    rescuer->data = work = HuMemAllocTag(sizeof(FridgedRescueWork), 0x7918);
    work->player = obj;
    rescuer->model[0] = obj->model[2];
    Hu3DModelAttrChange(rescuer->model[0], 4, 0);
    angle = (rand8() * rand8()) % 3600 / 10.0f;
    x = sindf(angle) * 600.0f + obj->trans.x;
    z = cosdf(angle) * 600.0f + obj->trans.z;
    omSetTra(rescuer, x, 500.0f, z);
    omSetRot(rescuer, 0.0f, 0.0f, 0.0f);
    omSetSca(rescuer, 1.0f, 1.0f, 1.0f);
    work->state = 0;
    work->blinked = 0;
    work->se = -1;
    rescuer->func = fridgedBridges_RescueUpdate;
}

// Fly the rescuer in, lift the player, move the camera back, set them down and blink them back in.
void fridgedBridges_RescueUpdate(omObjData *obj) {
    FridgedRescueWork *work;
    FridgedPlayerData *data;
    Vec pos;
    f32 screen[2];
    f32 dx;
    f32 dz;
    f32 dist;
    u16 player;

    work = obj->data;
    data = work->player->data;
    player = data->player;
    switch (work->state) {
        case 0:
            if (fridgedBridges_RaceOver == 1) {
                work->state = 6;
                break;
            }
            dist = HuSqrtf((obj->trans.x - work->player->trans.x) * (obj->trans.x - work->player->trans.x) + (obj->trans.z - (work->player->trans.z - 30.0f)) * (obj->trans.z - (work->player->trans.z - 30.0f)));
            pos.x = obj->trans.x;
            pos.y = obj->trans.y;
            pos.z = obj->trans.z;
            Hu3DCam3DToViewport(data->player, &pos, screen);
            screen[0] -= fridgedBridges_ScreenOrigins[data->player][0];
            screen[1] -= fridgedBridges_ScreenOrigins[data->player][1];
            if (screen[0] >= 0.0f && screen[0] < 160.0 && screen[1] >= 0.0f && screen[1] < 120.0f && work->se == -1) {
                work->se = HuAudFXPlayPlayerChecked(0x431, data->player);
            }
            if (dist > 18.0f) {
                obj->trans.x = (work->player->trans.x - obj->trans.x) / dist * 18.0f + obj->trans.x;
                obj->trans.z = (work->player->trans.z - 30.0f - obj->trans.z) / dist * 18.0f + obj->trans.z;
            } else {
                obj->trans.x = work->player->trans.x;
                obj->trans.z = work->player->trans.z - 30.0f;
                work->state = 1;
            }
            break;
        case 1:
            if (fridgedBridges_RaceOver == 1) {
                work->state = 6;
                break;
            }
            obj->trans.y -= 30.0f;
            if (obj->trans.y <= 10.0f) {
                obj->trans.y = 10.0f;
                work->player->func = fridgedBridges_PlayerWait;
                work->state = 2;
                Hu3DMotionAttrChange(work->player->model[0], 1, 1);
            }
            break;
        case 2:
            if (fridgedBridges_RaceOver == 1) {
                work->state = 7;
                break;
            }
            obj->trans.y += 34.0f;
            omSetTra(work->player, work->player->trans.x, obj->trans.y - 160.0f, work->player->trans.z);
            Hu3DModelPosSet(work->player->model[3], work->player->trans.x, obj->trans.y - 160.0f, work->player->trans.z);
            if (obj->trans.y > 900.0f) {
                work->state = 3;
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(work->player->model[3], 4, 4);
            }
            break;
        case 3:
            if (fridgedBridges_RaceOver == 1) {
                work->state = 6;
                break;
            }
            dist = HuSqrtf((CenterM[player].x - data->safeX) * (CenterM[player].x - data->safeX) + (CenterM[player].z - data->safeZ) * (CenterM[player].z - data->safeZ));
            if (dist > 18.0f) {
                CenterM[player].x = (data->safeX - CenterM[player].x) / dist * 18.0f + CenterM[player].x;
                CenterM[player].z = (data->safeZ - CenterM[player].z) / dist * 18.0f + CenterM[player].z;
            } else {
                CenterM[player].x = data->safeX;
                CenterM[player].z = data->safeZ;
                work->state = 4;
                omSetTra(obj, data->safeX, 900.0f, data->safeZ - 30.0f);
                omSetTra(work->player, data->safeX, 740.0f, data->safeZ);
                Hu3DModelPosSet(work->player->model[0], work->player->trans.x, work->player->trans.y, work->player->trans.z);
                Hu3DModelPosSet(work->player->model[3], work->player->trans.x, work->player->trans.y, work->player->trans.z);
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                Hu3DModelAttrChange(work->player->model[3], 4, 0);
            }
            break;
        case 4:
            if (fridgedBridges_RaceOver == 1) {
                work->state = 7;
                break;
            }
            obj->trans.y -= 24.0f;
            omSetTra(work->player, data->safeX, obj->trans.y - 160.0f, data->safeZ);
            Hu3DModelPosSet(work->player->model[3], data->safeX, obj->trans.y - 160.0f, data->safeZ);
            if (obj->trans.y < 160.0f) {
                obj->trans.y = 160.0f;
                work->state = 5;
                Hu3DMotionCopy(work->player->model[0], work->player->motion[0]);
                Hu3DMotionAttrChange(work->player->model[0], 2, 2);
                Hu3DModelPosSet(work->player->model[1], work->player->trans.x, 0.0f, work->player->trans.z);
                Hu3DModelAttrChange(work->player->model[1], 4, 0);
                work->timer = 0;
                data->iceScale = 1.0f;
                HuAudFXPlayPlayerChecked(0x430, data->player);
            }
            break;
        case 5:
            if (fridgedBridges_RaceOver == 1 && work->blinked == fridgedBridges_RaceOver) {
                work->state = 6;
                Hu3DModelAttrChange(work->player->model[0], 4, 0);
                data->state = 1;
                break;
            }
            obj->trans.y += 40.0f;
            if (obj->trans.y > 1500.0f) {
                goto del;
            }
            work->timer++;
            if (work->timer >= 30) {
                if (work->blinked == 0) {
                    work->blinked = 1;
                    Hu3DModelAttrChange(work->player->model[0], 4, 0);
                    if (data->carrying == 1) {
                        Hu3DModelAttrChange(fridgedBridges_BridgesObj->model[data->player * 5], 4, 0);
                    }
                    Hu3DModelAttrChange(work->player->model[3], 4, 4);
                    data->state = 1;
                    data->velX = data->velZ = 0.0f;
                    data->cameraObj->work[0] = 1;
                    work->player->func = fridgedBridges_PlayerMove;
                    if (data->piecesPlaced == 3) {
                        data->cpuPath = 0;
                        data->cpuDir = 1;
                    } else {
                        data->cpuPath = 0;
                        if (data->carrying == 0) {
                            data->cpuDir = -1;
                        } else {
                            data->cpuDir = 1;
                        }
                    }
                }
            } else {
                if (work->timer & 1) {
                    Hu3DModelAttrChange(work->player->model[0], 4, 4);
                    if (data->carrying == 1) {
                        Hu3DModelAttrChange(fridgedBridges_BridgesObj->model[data->player * 5], 4, 4);
                    }
                    Hu3DModelAttrChange(work->player->model[3], 4, 0);
                } else {
                    Hu3DModelAttrChange(work->player->model[0], 4, 0);
                    if (data->carrying == 1) {
                        Hu3DModelAttrChange(fridgedBridges_BridgesObj->model[data->player * 5], 4, 0);
                    }
                    Hu3DModelAttrChange(work->player->model[3], 4, 4);
                }
                data->iceScale -= 0.03f;
                Hu3DModelScaleSet(work->player->model[3], data->iceScale, data->iceScale, data->iceScale);
            }
            break;
        case 6:
            obj->trans.y += 40.0f;
            if (obj->trans.y > 1500.0f) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                if (work->se != -1) {
                    HuAudFXStop(work->se);
                }
                omDelObj(obj);
            }
            break;
        case 7:
            obj->trans.y += 40.0f;
            omSetTra(work->player, obj->trans.x, obj->trans.y - 160.0f, obj->trans.z + 30.0f);
            Hu3DModelPosSet(work->player->model[3], work->player->trans.x, obj->trans.y - 160.0f, work->player->trans.z);
            if (obj->trans.y > 1500.0f) {
                Hu3DModelAttrChange(work->player->model[0], 4, 4);
            del:
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                if (work->se != -1) {
                    HuAudFXStop(work->se);
                }
                omDelObj(obj);
            }
            break;
    }
}

// Returns 1 if no player is falling.
s32 fridgedBridges_NoneFallingCheck(void) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        FridgedPlayerData *data = fridgedBridges_PlayerObjs[i]->data;

        if (data->state != 2) {
            count++;
        }
    }
    return count == 4;
}

// Put the cameras at the far end of the camera path.
void fridgedBridges_CameraPanInit(void) {
    s32 i;

    fridgedBridges_CameraPathIndex = 10;
    for (i = 0; i < 4; i++) {
        CenterM[i].x = fridgedBridges_CameraPath[i][fridgedBridges_CameraPathIndex].x;
        CenterM[i].y = 100.0f;
        CenterM[i].z = fridgedBridges_CameraPath[i][fridgedBridges_CameraPathIndex].z;
    }
}

// Pan the cameras back to the start while zooming out. Returns 1 when done.
s32 fridgedBridges_CameraPan(f32 speed) {
    f32 x;
    f32 z;
    f32 cx;
    f32 cz;
    f32 step = 12.5f;
    s32 count = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (fridgedBridges_CameraPanDone[i] == 0) {
            f32 dx;
            f32 dz;

            x = fridgedBridges_CameraPath[i][fridgedBridges_CameraPathIndex].x;
            z = fridgedBridges_CameraPath[i][fridgedBridges_CameraPathIndex].z;
            cx = CenterM[i].x;
            cz = CenterM[i].z;
            dx = cx - x;
            dx *= dx;
            dz = cz - z;
            dz *= dz;
            if (HuSqrtf(dx + dz) <= speed) {
                if (fridgedBridges_CameraPathIndex == 0) {
                    CenterM[i].x = fridgedBridges_CameraPath[i][0].x;
                    CenterM[i].z = fridgedBridges_CameraPath[i][0].z;
                    fridgedBridges_CameraPanDone[i]++;
                } else {
                    fridgedBridges_CameraPathIndex--;
                    x = fridgedBridges_CameraPath[i][fridgedBridges_CameraPathIndex].x;
                    z = fridgedBridges_CameraPath[i][fridgedBridges_CameraPathIndex].z;
                }
            }
            if (fridgedBridges_CameraPanDone[i] == 0) {
                f32 angle;
                f32 mx;
                f32 mz;

                angle = atan2df(-(cx - x), cz - z);
                mx = sindf(angle) * speed;
                mz = -cosdf(angle) * speed;
                CenterM[i].x += mx;
                CenterM[i].z += mz;
            }
        } else {
            count++;
        }
        if (CZoomM[i] < 1715.0f) {
            CZoomM[i] += step;
        }
        if (CZoomM[i] >= 1715.0f) {
            CZoomM[i] = 1715.0f;
            count++;
        }
    }
    return count == 8;
}

// Create the jumping fish in each quadrant.
void fridgedBridges_FishCreate(void) {
    omObjData *obj;
    FridgedFishWork *work;
    f32 angle;
    f32 dx;
    f32 dz;
    f32 half;
    s32 i;

    for (i = 0; i < 4; i++) {
        obj = fridgedBridges_FishObjs[i] = omAddObj(30, 1, 0, -1, fridgedBridges_FishUpdate);
        if (i == 0) {
            obj->model[0] = ModelRead3(0x450010, 0x20699);
        } else {
            obj->model[0] = Hu3DModelLink(fridgedBridges_FishObjs[0]->model[0]);
        }
        work = obj->data = HuMemAllocTag(sizeof(FridgedFishWork), 0x7918);
        work->state = 0;
        work->end = 0;
        work->waitTimer = 0;
        work->index = i;
        omSetTra(obj, fridgedBridges_FishPaths[i].pos[0].x, -150.0f, fridgedBridges_FishPaths[i].pos[0].z);
        omSetSca(obj, 0.5f, 0.5f, 0.5f);
        Hu3DModelCameraSet(obj->model[0], fridgedBridges_CameraMasks[i]);
        angle = atan2df(-(obj->trans.x - fridgedBridges_FishPaths[i].pos[1].x), -(obj->trans.z - fridgedBridges_FishPaths[i].pos[1].z));
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        omSetRot(obj, 0.0f, angle, 0.0f);
        Hu3DMotionAttrChange(obj->model[0], 2, 2);
        dx = fridgedBridges_FishPaths[i].pos[0].x - fridgedBridges_FishPaths[i].pos[1].x;
        dx *= dx;
        dz = fridgedBridges_FishPaths[i].pos[0].z - fridgedBridges_FishPaths[i].pos[1].z;
        dz *= dz;
        work->dist = HuSqrtf(dx + dz);
        half = work->dist / 2.0f;
        work->arcRate = 200.0f / (half * half);
        work->speed = 16.0f;
        work->traveled = 0.0f;
        work->returnAngle = -obj->rot.y;
        if (work->returnAngle < 0.0f) {
            work->returnAngle += 360.0f;
        }
    }
}

// Jump the fish in an arc from one side to the other, turn it round and wait.
void fridgedBridges_FishUpdate(omObjData *obj) {
    FridgedFishWork *work = obj->data;
    FridgedPlayerData *data = fridgedBridges_PlayerObjs[work->index]->data;
    f32 step;
    f32 t;
    f32 diff;
    f32 angle;

    switch (work->state) {
        case 0:
            if (data->state != 2 && data->state != 3 && (MgFlowStateGet() & 0xFF) == 2) {
                if (work->waitTimer == 0) {
                    work->state = 1;
                    work->traveled = 0.0f;
                } else {
                    work->waitTimer--;
                }
            }
            break;
        case 1:
            if (work->traveled > work->dist) {
                step = work->traveled - work->dist;
                work->state = 2;
            } else {
                step = work->speed;
            }
            work->traveled = step + work->traveled;
            t = work->traveled - work->dist / 2.0f;
            diff = obj->trans.y;
            obj->trans.y = -work->arcRate * t * t + 60.0f;
            obj->rot.x = atan2df(diff - obj->trans.y, step);
            obj->trans.x += sindf(obj->rot.y) * step;
            obj->trans.z += cosdf(obj->rot.y) * step;
            if (work->state == 2) {
                fridgedBridges_SplashCreate(0, work->index, obj->trans.x, -100.0f, obj->trans.z);
            }
            break;
        case 2:
            angle = atan2df(-(obj->trans.x - fridgedBridges_FishPaths[work->index].pos[work->end].x),
                            -(obj->trans.z - fridgedBridges_FishPaths[work->index].pos[work->end].z));
            obj->rot.x = 0.0f;
            if (angle < 0.0f) {
                angle += 360.0f;
            }
            if (angle != obj->rot.y) {
                diff = angle - obj->rot.y;
                if (diff < 0.0f) {
                    diff += 360.0f;
                }
                if (diff < 180.0f) {
                    if (diff > 13.5f) {
                        obj->rot.y += 13.5f;
                    } else {
                        obj->rot.y = angle;
                    }
                } else if (360.0f - diff > 13.5f) {
                    obj->rot.y -= 13.5f;
                } else {
                    obj->rot.y = angle;
                }
                if (obj->rot.y < 0.0f) {
                    obj->rot.y += 360.0f;
                }
                if (obj->rot.y >= 360.0f) {
                    obj->rot.y -= 360.0f;
                }
            } else if (data->state != 2 && data->state != 3 && (MgFlowStateGet() & 0xFF) == 2) {
                work->state = 0;
                work->waitTimer = rand8() % 10 * 2 + 20;
                work->end ^= 1;
            }
            break;
    }
}

// Push the player out of their fish and rumble.
void fridgedBridges_FishPush(omObjData *obj) {
    FridgedPlayerData *data = obj->data;
    omObjData *other = fridgedBridges_FishObjs[data->player];
    f32 dx = obj->trans.x - other->trans.x;
    f32 dz;
    f32 dist;
    f32 minDist;

    dx = dx * dx;
    dz = obj->trans.z - other->trans.z;
    dz = dz * dz;
    dist = HuSqrtf(dx + dz);
    minDist = HuSqrtf(12100.0f);
    if (minDist < dist) {
        return;
    }
    dist = minDist - dist;
    obj->trans.x = sindf(other->rot.y) * dist + obj->trans.x;
    obj->trans.z = cosdf(other->rot.y) * dist + obj->trans.z;
    if (data->bumped == 0) {
        data->bumped = 1;
        data->bumpTimer = 20;
        omVibrate(data->player, 20, 0, 20);
    }
}

// Work out where to set a fallen player down, from the last safe ground.
void fridgedBridges_RespawnPosSet(omObjData *obj) {
    FridgedPlayerData *data = obj->data;
    FridgedCamPos a;
    FridgedCamPos b;
    FridgedCamPos unused;
    f32 slope;
    f32 c;
    f32 t;

    if (((s16)data->safeGround == 0x1200) | ((s16)data->safeGround == 0x100)) {
        data->safeX = fridgedBridges_StartPos[data->player].x;
        data->safeY = fridgedBridges_StartPos[data->player].y;
        data->safeZ = fridgedBridges_StartPos[data->player].z;
    } else if ((s16)data->safeGround == 0x300) {
        data->safeX = fridgedBridges_BridgePos[data->player][0].x;
        data->safeZ = fridgedBridges_BridgePos[data->player][0].z;
    } else if ((s16)data->safeGround == 0x400) {
        data->safeX = fridgedBridges_BridgePos[data->player][1].x;
        data->safeZ = fridgedBridges_BridgePos[data->player][1].z;
    } else if ((s16)data->safeGround == 0x500) {
        data->safeX = fridgedBridges_BridgePos[data->player][2].x;
        data->safeZ = fridgedBridges_BridgePos[data->player][2].z;
    }
    fridgedBridges_PathNearestGet(data, &a, &b);
    if (a.x != b.x) {
        slope = (a.z - b.z) / (a.x - b.x);
        if (slope != 0.0f) {
            c = slope * a.x - a.z;
            slope = -slope;
            t = -((slope * data->safeX + data->safeZ + c) / (slope * slope + 1.0f));
            data->safeX = slope * t + data->safeX;
            data->safeZ = t + data->safeZ;
        } else {
            data->safeZ = a.z;
        }
    } else {
        data->safeX = a.x;
    }
}

// Get the two points of the main path nearest to the safe position.
void fridgedBridges_PathNearestGet(FridgedPlayerData *data, FridgedCamPos *nearest, FridgedCamPos *second) {
    FridgedCamPos pos;
    FridgedCamPos p;
    f32 best;
    f32 dist;
    s32 index;
    s32 prev;
    s32 next;
    s32 i;

    pos.x = data->safeX;
    pos.z = data->safeZ;
    best = 100000.0f;
    index = 0;
    for (i = 0; i < 12; i++) {
        f32 dx;
        f32 dz;

        p.x = fridgedBridges_CpuPaths[data->player][0][i].x;
        p.z = fridgedBridges_CpuPaths[data->player][0][i].z;
        dx = p.x - pos.x;
        dx *= dx;
        dz = p.z - pos.z;
        dz *= dz;
        dist = HuSqrtf(dx + dz);
        if (dist < best) {
            best = dist;
            index = i;
        }
    }
    nearest->x = fridgedBridges_CpuPaths[data->player][0][index].x;
    nearest->z = fridgedBridges_CpuPaths[data->player][0][index].z;
    prev = index - 1;
    next = index + 1;
    if (prev < 0) {
        second->x = fridgedBridges_CpuPaths[data->player][0][next].x;
        second->z = fridgedBridges_CpuPaths[data->player][0][next].z;
    } else if (next == 12) {
        second->x = fridgedBridges_CpuPaths[data->player][0][prev].x;
        second->z = fridgedBridges_CpuPaths[data->player][0][prev].z;
    } else {
        f32 dx = fridgedBridges_CpuPaths[data->player][0][prev].x - pos.x;
        f32 dz;
        f32 dx2;
        f32 dz2;

        dx *= dx;
        dz = fridgedBridges_CpuPaths[data->player][0][prev].z - pos.z;
        dz *= dz;
        dist = HuSqrtf(dx + dz);
        dx2 = fridgedBridges_CpuPaths[data->player][0][next].x - pos.x;
        dx2 *= dx2;
        dz2 = fridgedBridges_CpuPaths[data->player][0][next].z - pos.z;
        dz2 *= dz2;
        if (dist < HuSqrtf(dx2 + dz2)) {
            second->x = fridgedBridges_CpuPaths[data->player][0][prev].x;
            second->z = fridgedBridges_CpuPaths[data->player][0][prev].z;
        } else {
            second->x = fridgedBridges_CpuPaths[data->player][0][next].x;
            second->z = fridgedBridges_CpuPaths[data->player][0][next].z;
        }
    }
}
