#include "common.h"
#include "overlays/minigame.h"
#include "bounceNTrounce.h"

// Overlay entry: camera, lights, objects and random start corners.
void bounceNTrounce_OverlayMain(void) {
    omObjData *obj;
    s32 i;
    s32 n;
    s16 corner;
    s16 *slot;

    omInitObjMan(40, 0);
    omSysObjInit();
    CharVoiceInit();
    omCameraInit(1);
    omCameraViewAdd(1);
    Center.x = 0.0f;
    Center.y = 30.0f;
    Center.z = 0.0f;
    CRot.x = -30.0f;
    CRot.y = 45.0f;
    CRot.z = 0.0f;
    CZoom = 2100.0f;
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    HmfLightMaxSet(3);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, 3.0f, 89.0f, 80.0f);
    HmfLightStatSet(1, 1, 1);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(3, -115.0f, 6.0f, -33.0f);
    HmfLightStatSet(2, 1, 1);
    omAddObj(0, 0, 0, -1, bounceNTrounce_InitJudge);
    bounceNTrounce_StageObj = omAddObj(10, 0, 0, -1, bounceNTrounce_InitStage);
    bounceNTrounce_CameraObj = obj = omAddObj(50, 0, 0, -1, bounceNTrounce_UpdateCameraZoom);
    obj->work[0] = 0;
    omMakeGroup(0, 4);
    bounceNTrounce_Players = omGetGroupMemberList(0);
    for (i = 0; i < 4; i++) {
        omAddObj(30, 7, 6, 0, bounceNTrounce_InitPlayer)->work[0] = i;
    }
    for (i = 0; i < 4; i++) {
        bounceNTrounce_StartOrder[i] = -1;
    }
    for (n = 0; n < 4;) {
        corner = rand8() & 3;
        slot = &bounceNTrounce_StartOrder[corner];
        if (*slot == -1) {
            *slot = n;
            n++;
        }
    }
    MgFlowInit(bounceNTrounce_FlowData);
}

// Resets the count of players left.
void bounceNTrounce_InitJudge(omObjData *obj) {
    bounceNTrounce_PlayersLeft = 4;
    bounceNTrounce_EndingObj = NULL;
    bounceNTrounce_OpeningObj = NULL;
    bounceNTrounce_PlayingF = 1;
    obj->func = bounceNTrounce_UpdateJudge;
}

// Starts the opening, ends the game and starts the ending.
void bounceNTrounce_UpdateJudge(omObjData *obj) {
    if (bounceNTrounce_LeavingF == 0) {
        switch (MgFlowUpdate()) {
            case 0:
                if (bounceNTrounce_OpeningObj == NULL) {
                    bounceNTrounce_OpeningStep = 0;
                    bounceNTrounce_OpeningObj = omAddObj(4, 0, 0, -1, bounceNTrounce_UpdateOpening);
                    bounceNTrounce_CameraObj->work[0] = 1;
                }
                break;
            case 2:
                bounceNTrounce_ClearHits();
                if (bounceNTrounce_PlayersLeft == 0) {
                    bounceNTrounce_PlayingF = 0;
                    bounceNTrounce_StageObj->work[0] = 0;
                    MgFlowStateSet(3);
                } else if (bounceNTrounce_PlayersLeft == 1) {
                    bounceNTrounce_PlayingF = 0;
                    bounceNTrounce_StageObj->work[0] = 0;
                    MgFlowStateSet(3);
                }
                break;
            case 3:
                bounceNTrounce_StageObj->work[0] = 0;
                bounceNTrounce_ClearHits();
                if (bounceNTrounce_EndingObj == NULL) {
                    bounceNTrounce_EndingStep = 0;
                    bounceNTrounce_EndingObj = omAddObj(4, 0, 0, -1, bounceNTrounce_UpdateEnding);
                }
                break;
            case 4:
                bounceNTrounce_ClearHits();
                break;
            case 5:
                WipeCreateOut(0, 20);
                HuAudSeqFadeOut(30);
                HuAudFXFadeOutAll(30);
                bounceNTrounce_LeavingF = 1;
                break;
        }
    } else if (WipeStatGet() == 0) {
        bounceNTrounce_Exit();
    }
}

// Creates the nine blocks, the scenery and the sky.
void bounceNTrounce_InitStage(omObjData *obj) {
    Vec pos;
    Vec rot;
    omObjData *block;
    omObjData *scenery;
    BounceBlockWork *work;
    s32 i;
    s16 sprite;
    f32 dist;

    omMakeGroup(2, 9);
    bounceNTrounce_Blocks = omGetGroupMemberList(2);
    omMakeGroup(3, 7);
    bounceNTrounce_Scenery = omGetGroupMemberList(3);
    for (i = 0; i < 9; i++) {
        block = omAddObj(20, 1, 0, 2, (void *)bounceNTrounce_BlockIdle);
        work = block->data = HuMemAllocTag(sizeof(BounceBlockWork), 0x7918);
        work->index = i;
        if (i & 1) {
            if (i == 1) {
                block->model[0] = ModelRead3(0x390001, 0x6B9);
            } else {
                block->model[0] = Hu3DModelLink(bounceNTrounce_Blocks[1]->model[0]);
            }
        } else {
            if (i == 0) {
                block->model[0] = ModelRead3(0x390000, 0x6B9);
            } else {
                block->model[0] = Hu3DModelLink(bounceNTrounce_Blocks[0]->model[0]);
            }
        }
        omSetTra(block, bounceNTrounce_BlockPos[i].x, bounceNTrounce_BlockPosY[i].x, bounceNTrounce_BlockPosZ[i].x);
        work->state = 0;
    }
    for (i = 0; i < 7; i++) {
        scenery = omAddObj(20, 1, 0, 3, bounceNTrounce_PulseScenery);
        scenery->model[0] = ModelRead3(bounceNTrounce_SceneryFiles[i], 0x6B9);
        dist = HuSqrtf(bounceNTrounce_SceneryPos[i].x * bounceNTrounce_SceneryPos[i].x + bounceNTrounce_SceneryPos[i].z * bounceNTrounce_SceneryPos[i].z);
        omSetTra(scenery, cosdf(-45.0f) * bounceNTrounce_SceneryPos[i].x - sindf(-45.0f) * bounceNTrounce_SceneryPos[i].z, bounceNTrounce_SceneryPos[i].y, sindf(-45.0f) * bounceNTrounce_SceneryPos[i].x + cosdf(-45.0f) * bounceNTrounce_SceneryPos[i].z);
        omSetRot(scenery, 0.0f, 45.0f, 0.0f);
        omSetSca(scenery, 1.5f, 1.5f, 1.5f);
        scenery->work[0] = 0;
        scenery->work[1] = bounceNTrounce_ScenerySpeeds[i];
    }
    sprite = InitEspriteSlot(espFileLoad(0x390002), 0, 1);
    espDispOff(sprite);
    rot.x = 0.0f;
    rot.y = 120.0f;
    rot.z = 0.0f;
    pos.x = sindf(45.0f) * 2800.0f;
    pos.y = 1400.0f;
    pos.z = cosdf(45.0f) * 2800.0f;
    HuScrollBgCreate(0x7FDA, espData[sprite].group, HuScrollBgDraw, 45.0f, &pos, &rot);
    Hu3DCamSetPerspective(0, 45.0f, 500.0f, 4500.0f);
    CZoom = 2100.0f;
    obj->work[0] = 1;
    bounceNTrounce_UnusedACEC = 1;
    obj->func = bounceNTrounce_UpdateStage;
}

// Picks a solid block every 60 frames and starts it shaking.
void bounceNTrounce_UpdateStage(omObjData *obj) {
    s16 solid[9];
    s16 count;
    s32 i;
    s16 cell;
    BounceBlockWork *work;

    if (MgFlowStateGet() != 2 || obj->work[0] == 0) {
        return;
    }
    if (bounceNTrounce_FirstDropDelay != 0) {
        bounceNTrounce_FirstDropDelay--;
        return;
    }
    if (bounceNTrounce_DropTimer != 0) {
        bounceNTrounce_DropTimer--;
        return;
    }
    bounceNTrounce_DropTimer = 60;
    count = 0;
    for (i = 0; i < 9; i++) {
        if (bounceNTrounce_BlockUsedF[i] == 0) {
            solid[count++] = i;
        }
    }
    if (count == 0) {
        return;
    }
    if (count == 1) {
        cell = solid[0];
    } else {
        cell = solid[(rand8() & 0xFF) % count];
    }
    bounceNTrounce_BlockUsedF[cell] = 1;
    work = bounceNTrounce_Blocks[cell]->data;
    work->state = 1;
    work->offsetY = -15.0f;
    work->timer = 40;
    HuAudFXPlay(0x3D1);
    bounceNTrounce_Blocks[cell]->func = bounceNTrounce_ShakeBlock;
}

// Height of the highest block under or touching a player.
f32 bounceNTrounce_GetGroundHeight(omObjData *obj) {
    BouncePlayerWork *work;
    omObjData *block;
    f32 best = -100000.0f;
    f32 radius;
    f32 minX;
    f32 maxX;
    f32 minZ;
    f32 maxZ;
    f32 dist;
    s32 i;
    s32 j;

    work = obj->data;
    radius = work->footRadius;
    work->groundBlock = NULL;
    for (i = 0; i < 9; i++) {
        block = bounceNTrounce_Blocks[i];
        if (((BounceBlockStateView *)block->data)->state == 3) {
            continue;
        }
        minX = block->trans.x - 150.0f;
        minZ = block->trans.z - 150.0f;
        maxX = block->trans.x + 150.0f;
        maxZ = block->trans.z + 150.0f;
        if (minX <= obj->trans.x && minZ <= obj->trans.z && obj->trans.x <= maxX && obj->trans.z <= maxZ && best < block->trans.y) {
            best = block->trans.y;
            work->groundBlock = block;
            continue;
        }
        for (j = 0; j < 2; j++) {
            minX = block->trans.x - 150.0f;
            minZ = block->trans.z - 150.0f + 2.0f * (j * 150.0f);
            maxX = block->trans.x + 150.0f;
            if (minX <= obj->trans.x && obj->trans.x <= maxX) {
                dist = HuSqrtf((obj->trans.z - minZ) * (obj->trans.z - minZ));
            } else if (obj->trans.x < minX) {
                dist = bounceNTrounce_GetDistance(obj->trans.x, obj->trans.z, minX, minZ);
            } else if (maxX < obj->trans.x) {
                dist = bounceNTrounce_GetDistance(obj->trans.x, obj->trans.z, maxX, minZ);
            }
            if (dist <= radius && best < block->trans.y) {
                best = block->trans.y;
                work->groundBlock = block;
            }
        }
        for (j = 0; j < 2; j++) {
            minX = block->trans.x - 150.0f + 2.0f * (j * 150.0f);
            minZ = block->trans.z - 150.0f;
            maxZ = block->trans.z + 150.0f;
            if (minZ <= obj->trans.z && obj->trans.z <= maxZ) {
                dist = HuSqrtf((obj->trans.x - minX) * (obj->trans.x - minX));
            } else if (obj->trans.z < minZ) {
                dist = bounceNTrounce_GetDistance(obj->trans.x, obj->trans.z, minX, minZ);
            } else if (maxZ < obj->trans.z) {
                dist = bounceNTrounce_GetDistance(obj->trans.x, obj->trans.z, maxX, minZ);
            }
            if (dist <= radius && best < block->trans.y) {
                best = block->trans.y;
                work->groundBlock = block;
            }
        }
    }
    return best;
}

// Does nothing.
void bounceNTrounce_BlockIdle(void) {
}

// Shakes a block before it drops.
void bounceNTrounce_ShakeBlock(omObjData *obj) {
    BounceBlockWork *work = obj->data;

    if (bounceNTrounce_StageObj->work[0] == 0) {
        omSetTra(obj, obj->trans.x, 0.0f, obj->trans.z);
        obj->func = NULL;
        return;
    }
    if (work->offsetY == 0.0f) {
        omSetTra(obj, obj->trans.x, 0.0f, obj->trans.z);
        work->offsetY = -15.0f;
    } else {
        omSetTra(obj, obj->trans.x, work->offsetY, obj->trans.z);
        work->offsetY = 0.0f;
    }
    if (--work->timer == 0) {
        work->offsetY = -4.4f;
        work->state = 2;
        obj->func = bounceNTrounce_DropBlock;
    }
}

// Drops a block faster and faster, then hides it.
void bounceNTrounce_DropBlock(omObjData *obj) {
    BounceBlockWork *work = obj->data;

    obj->trans.y += work->offsetY;
    work->offsetY *= 1.22f;
    if (obj->trans.y < -1500.0f) {
        obj->trans.y = -1500.0f;
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        work->state = 3;
        obj->func = NULL;
    }
}

// Makes a background model grow and shrink.
void bounceNTrounce_PulseScenery(omObjData *obj) {
    f32 angle = obj->work[0] / 10.0f;

    obj->work[0] += obj->work[1];
    if (obj->work[0] >= 3600) {
        obj->work[0] -= 3600;
    }
    omSetSca(obj, 1.5f - sindf(angle) * 0.5f, 1.5f - sindf(angle) * 0.5f, 1.5f - sindf(angle) * 0.5f);
}

// Creates one player's models, motions, effects and trail.
void bounceNTrounce_InitPlayer(omObjData *obj) {
    BouncePlayerWork *work;
    BounceParticleSysView *sys;
    BounceParticleView *particle;
    HmfData *hmf;
    omObjData *emitter;
    s32 fileDir;
    s32 fileNo;
    f32 angle;
    u16 player;
    s8 chr;
    s32 i;

    work = obj->data = HuMemAllocTag(0xAC, 0x7918);
    work->playerNo = obj->work[0];
    player = work->playerNo;
    work->state = 0;
    work->anim = 2;
    work->animStep = 4.0f;
    work->animSpeed = 1.0f;
    work->shadowScale = 1.5f;
    work->unused30 = work->velX = work->velZ = 0.0f;
    work->airF = 0;
    work->jumpChain = 0;
    work->jumpPressedF = 0;
    work->fellSoundF = 0;
    work->spin = 0.0f;
    work->unused48 = 0.0f;
    work->spinEffectF = 0;
    work->knockedF = 0;
    work->footRadius = 40.0f;
    work->bodyRadius = 55.0f;
    work->groundBlock = NULL;
    work->comUnused7C = 0;
    work->comAvoidF = 0;
    work->comAction = 0;
    work->comTarget = 0;
    work->comAttackedF = 0;
    work->knockX = work->knockZ = work->knockDamp = 0.0f;
    for (i = 0; i < 4; i++) {
        work->hits[i] = 0;
    }
    chr = GwPlayer[player].chr;
    fileDir = CharModelFileTbl[chr][0];
    fileNo = CharModelFileTbl[chr][1];
    obj->model[0] = ModelRead3(bounceNTrounce_PlayerFiles[chr], 0x6D9);
    omSetTra(obj, bounceNTrounce_StartPos[bounceNTrounce_StartOrder[player]].x,
             bounceNTrounce_StartPos[bounceNTrounce_StartOrder[player]].y,
             bounceNTrounce_StartPos[bounceNTrounce_StartOrder[player]].z);
    obj->model[1] = ModelRead3(fileDir | fileNo, 0x206B9);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->model[2] = ModelRead2(0, 0xA89);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y + 1.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[2], work->shadowScale, 1.0f, work->shadowScale);
    obj->model[3] = ModelRead3(0x39000B, 0x68D);
    obj->model[4] = ModelRead3(0x39000C, 0x68D);
    obj->model[6] = ModelRead3(0x82, 0xA8D);
    Hu3DModelScaleSet(obj->model[3], 1.2f, 1.0f, 1.2f);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0x73));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0x1F));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 5, HuCharDataIdGet(chr, 0x36));
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 3, 1);
    Hu3DMotionAttrChange(obj->model[0], 3, 1);
    angle = atan2df(-obj->trans.x, -obj->trans.z);
    omSetRot(obj, 0.0f, angle, 0.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, angle, 0.0f);
    obj->model[5] = ModelRead3(0x39000F, 0x6A9);
    Hu3DModelPosSet(obj->model[5], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelObjAllAttrChange(obj->model[5], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[5]);
    Hu3DModelVtxBufferCopy(obj->model[5]);
    Hu3DModelDynamicFree(obj->model[5]);
    HuParticleSetup(obj->model[5], -1, 0, bounceNTrounce_UpdateTrail);
    hmf = HmfModelData[obj->model[5]].hmf;
    sys = (BounceParticleSysView *)HmfModelData[obj->model[5]].unkBC;
    particle = sys->particles;
    sys->unused1C = 0;
    sys->unused20 = 0;
    sys->unused24 = 0;
    HuParticleFlagSet(obj->model[5], 1, 1);
    for (i = 0; i < hmf->unk1A; i++, particle++) {
        particle->posX = particle->posY = particle->posZ = 0.0f;
        particle->velX = particle->velY = particle->velZ = 0.0f;
        particle->fade = particle->alpha = 0.0f;
    }
    emitter = omAddObj(0x3C, 0, 0, -1, bounceNTrounce_EmitTrail);
    work->emitterObj = emitter;
    emitter->data = HuMemAllocTag(0xC, 0x7918);
    emitter->work[0] = 0;
    emitter->work[1] = (u32)obj;
    work->rumbleTimer = 0;
    work->prevPos.x = obj->trans.x;
    work->prevPos.y = obj->trans.y;
    work->prevPos.z = obj->trans.z;
    obj->func = bounceNTrounce_UpdateOpeningPlayer;
}

// Reads a player's input and runs them.
void bounceNTrounce_UpdatePlayer(omObjData *obj) {
    // work[0] is the player number, work[1] the player state.
    u16 *work = obj->data;
    s8 stickX;
    s8 stickY;
    u16 buttons;
    u16 pad;

    pad = GwPlayer[work[0]].pad;
    if (work[1] == 3) {
        return;
    }
    if (GwPlayer[work[0]].stat & 1) {
        bounceNTrounce_ComInput(obj, &stickX, &stickY, &buttons);
    } else {
        stickX = HuPadStkX[pad];
        stickY = HuPadStkY[pad];
        buttons = HuPadBtnDown[pad];
    }
    if (MgFlowStateGet() == 0 || MgFlowStateGet() == 1 || MgFlowStateGet() == 3) {
        stickY = 0;
        stickX = 0;
        buttons = 0;
    }
    if (work[1] == 2 || work[1] == 3) {
        stickY = 0;
        stickX = 0;
        buttons = 0;
        bounceNTrounce_UpdateFallingPlayer(obj);
        return;
    }
    bounceNTrounce_MovePlayer(obj, stickX, stickY, buttons);
}

// Runs a player from the opening's scripted input.
void bounceNTrounce_UpdateOpeningPlayer(omObjData *obj) {
    u16 *work = obj->data;
    u16 index = work[0];

    bounceNTrounce_MovePlayer(obj, bounceNTrounce_OpeningStickX[index], bounceNTrounce_OpeningStickY[index], bounceNTrounce_OpeningButtons[index]);
}

// Jumping, spinning, contacts and falling out.
void bounceNTrounce_MovePlayer(omObjData *obj, s8 stickX, s8 stickY, u16 buttons) {
    BouncePlayerWork *work;
    BouncePlayerWork *otherWork;
    BounceEmitterWork *emitter;
    omObjData *other;
    f32 angle;
    f32 speed;
    f32 rotY;
    f32 ground;
    f32 jumpSpeed;
    f32 mySpin;
    f32 otherSpin;
    s16 sound;
    s32 i;

    work = obj->data;
    angle = atan2df(stickX, -stickY) + CRot.y;
    speed = HuSqrtf(stickX * stickX + stickY * stickY) * 0.1f;
    rotY = obj->rot.y;
    ground = bounceNTrounce_GetGroundHeight(obj);
    if (work->groundBlock != NULL) {
        if (((BounceBlockStateView *)work->groundBlock->data)->state == 1) {
            if (work->rumbleTimer == 0) {
                omVibrate(work->playerNo, 2, 3, 10);
                work->rumbleTimer = 10;
            } else {
                work->rumbleTimer--;
            }
        } else if (work->rumbleTimer >= 6) {
            work->rumbleTimer--;
        } else {
            work->rumbleTimer = 0;
        }
    } else if (work->rumbleTimer >= 6) {
        work->rumbleTimer--;
    } else {
        work->rumbleTimer = 0;
    }
    switch (work->anim) {
        case 4:
            if (work->jumpPressedF == 1) {
                sound = CharFXPlayPlayer(0x3BE, work->playerNo);
                if (MgFlowStateGet() != 2) {
                    HuAudFXVolSet(sound, 0x75);
                }
                work->jumpChain++;
                if (work->jumpChain >= 4) {
                    work->jumpChain = 1;
                }
                jumpSpeed = (work->jumpChain - 1) * 50.0f * 0.24f + 70.0f;
                work->jumpPressedF = 0;
            } else {
                work->jumpChain = 0;
                jumpSpeed = 37.5f;
                sound = CharFXPlayPlayer(0x3B5, work->playerNo);
                if (MgFlowStateGet() != 2) {
                    HuAudFXVolSet(sound, 0x75);
                }
            }
            bounceNTrounce_StartJump(obj, jumpSpeed);
            work->airF = 1;
            work->anim = 3;
        case 2:
            work->velX = sindf(angle) * speed;
            work->velZ = cosdf(angle) * speed;
            if (stickX != 0 || stickY != 0) {
                rotY = angle;
            }
            if (buttons & 0x8000) {
                work->jumpPressedF = 1;
            }
            break;
    }
    if (work->airF == 1) {
        if (work->spin == 0.0f && (buttons & 0x2000) && work->jumpChain != 0 && work->state == 0) {
            sound = CharFXPlayPlayer(0x3C7, work->playerNo);
            if (MgFlowStateGet() != 2) {
                HuAudFXVolSet(sound, 0x75);
            }
            work->state = 1;
            work->spin = obj->trans.y / 1500.0f * 140.0f + 20.0f;
            if (work->spin > 160.0f) {
                work->spin = 160.0f;
            }
            work->jumpSpeed = 0.0f;
            work->jumpTime = 0.0f;
            work->jumpY = obj->trans.y;
            work->bodyRadius = 85.0f;
            Hu3DModelAttrChange(obj->model[3], 4, 0);
            Hu3DMotionAttrChange(obj->model[3], 3, 2);
            Hu3DMotionTimeSet(obj->model[3], 0.0f);
            work->spinEffectF = 1;
            emitter = work->emitterObj->data;
            emitter->interval = 3;
            emitter->angle = obj->rot.y + 180.0f;
            if (emitter->angle >= 360.0f) {
                emitter->angle -= 360.0f;
            }
            emitter->angleStep = work->spin / 0.6666667f;
            if (emitter->angleStep < 15.0f) {
                emitter->angleStep = 15.0f;
            }
            if (emitter->angleStep > 100.0f) {
                emitter->angleStep = 100.0f;
            }
            work->emitterObj->work[2] = 0;
            work->emitterObj->work[0] = 1;
        }
        if (work->spin != 0.0f) {
            rotY += work->spin;
        }
        work->jumpTime += 1.0f;
        obj->trans.y = work->jumpSpeed * work->jumpTime + work->jumpY - work->jumpTime * 2.4f * work->jumpTime;
        if (work->knockedF == 0) {
            work->velX = sindf(angle) * speed;
            work->velZ = cosdf(angle) * speed;
            if ((stickX != 0 || stickY != 0) && work->spin == 0.0f) {
                rotY = angle;
            }
        } else {
            obj->trans.x += work->knockX;
            obj->trans.z += work->knockZ;
        }
        obj->trans.x += work->velX;
        obj->trans.z += work->velZ;
        bounceNTrounce_PushPlayers(obj);
        for (i = 0; i < 4; i++) {
            if (i == work->playerNo) {
                continue;
            }
            other = bounceNTrounce_Players[i];
            otherWork = other->data;
            if (work->state != 1) {
                if (work->hits[i] & 1) {
                    if (otherWork->state == 1) {
                        work->knockedF = 1;
                        atan2df(obj->trans.x - other->trans.x, -(obj->trans.z - other->trans.z));
                        bounceNTrounce_KnockBack(other, obj);
                        bounceNTrounce_ShowHitEffect(obj, obj->trans.x, obj->trans.y + 120.0f, obj->trans.z);
                    } else {
                        work->jumpSpeed = 0.0f;
                        work->jumpTime = 0.0f;
                        work->jumpY = obj->trans.y;
                    }
                } else if (work->hits[i] & 2) {
                    if (otherWork->state == 1) {
                        work->knockedF = 1;
                        atan2df(obj->trans.x - other->trans.x, -(obj->trans.z - other->trans.z));
                        bounceNTrounce_KnockBack(other, obj);
                        bounceNTrounce_ShowHitEffect(obj, obj->trans.x, obj->trans.y + 70.0f, obj->trans.z);
                    } else {
                        work->velZ = -work->velZ;
                        work->velX = -work->velX;
                        work->knockedF = 1;
                    }
                } else if (work->hits[i] & 4) {
                    if (otherWork->state == 1) {
                        work->knockedF = 1;
                        atan2df(obj->trans.x - other->trans.x, -(obj->trans.z - other->trans.z));
                        bounceNTrounce_KnockBack(other, obj);
                        bounceNTrounce_ShowHitEffect(obj, obj->trans.x, obj->trans.y, obj->trans.z);
                    } else {
                        work->jumpSpeed = 50.0f;
                        work->jumpTime = 0.0f;
                        work->jumpY = obj->trans.y;
                    }
                }
            } else {
                work->comAttackedF = 1;
                if (work->hits[i] & 1) {
                    bounceNTrounce_ShowHitEffect(obj, obj->trans.x, obj->trans.y + 120.0f, obj->trans.z);
                    omVibrate(work->playerNo, 2, 2, 20);
                    if (otherWork->state == 1) {
                        if ((otherSpin = otherWork->spin) == (mySpin = work->spin)) {
                            bounceNTrounce_EndSpin(obj);
                            bounceNTrounce_EndSpin(other);
                        } else if (mySpin < otherSpin) {
                            work->knockedF = 1;
                            atan2df(obj->trans.x - other->trans.x, -(obj->trans.z - other->trans.z));
                            bounceNTrounce_KnockBack(other, obj);
                            bounceNTrounce_EndSpin(obj);
                        } else {
                            otherWork->knockedF = 1;
                            atan2df(other->trans.x - obj->trans.x, -(other->trans.z - obj->trans.z));
                            bounceNTrounce_KnockBack(obj, other);
                            bounceNTrounce_EndSpin(other);
                        }
                    } else {
                        otherWork->knockedF = 1;
                        atan2df(other->trans.x - obj->trans.x, -(other->trans.z - obj->trans.z));
                        bounceNTrounce_KnockBack(obj, other);
                    }
                } else if (work->hits[i] & 2) {
                    bounceNTrounce_ShowHitEffect(obj, obj->trans.x, obj->trans.y + 70.0f, obj->trans.z);
                    omVibrate(work->playerNo, 2, 2, 20);
                    if (otherWork->state == 1) {
                        if ((otherSpin = otherWork->spin) == (mySpin = work->spin)) {
                            bounceNTrounce_EndSpin(obj);
                            bounceNTrounce_EndSpin(other);
                        } else if (mySpin < otherSpin) {
                            work->knockedF = 1;
                            atan2df(obj->trans.x - other->trans.x, -(obj->trans.z - other->trans.z));
                            bounceNTrounce_KnockBack(other, obj);
                            bounceNTrounce_EndSpin(obj);
                        } else {
                            otherWork->knockedF = 1;
                            atan2df(other->trans.x - obj->trans.x, -(other->trans.z - obj->trans.z));
                            bounceNTrounce_KnockBack(obj, other);
                            bounceNTrounce_EndSpin(other);
                        }
                    } else {
                        otherWork->knockedF = 1;
                        atan2df(other->trans.x - obj->trans.x, -(other->trans.z - obj->trans.z));
                        bounceNTrounce_KnockBack(obj, other);
                    }
                } else if (work->hits[i] & 4) {
                    bounceNTrounce_ShowHitEffect(obj, obj->trans.x, obj->trans.y, obj->trans.z);
                    omVibrate(work->playerNo, 2, 2, 20);
                    if (otherWork->state == 1) {
                        if ((otherSpin = otherWork->spin) == (mySpin = work->spin)) {
                            bounceNTrounce_EndSpin(obj);
                            bounceNTrounce_EndSpin(other);
                        } else if (mySpin < otherSpin) {
                            work->knockedF = 1;
                            atan2df(obj->trans.x - other->trans.x, -(obj->trans.z - other->trans.z));
                            bounceNTrounce_KnockBack(other, obj);
                            bounceNTrounce_EndSpin(obj);
                        } else {
                            otherWork->knockedF = 1;
                            atan2df(other->trans.x - obj->trans.x, -(other->trans.z - obj->trans.z));
                            bounceNTrounce_KnockBack(obj, other);
                            bounceNTrounce_EndSpin(other);
                        }
                    } else {
                        otherWork->knockedF = 1;
                        atan2df(other->trans.x - obj->trans.x, -(other->trans.z - obj->trans.z));
                        bounceNTrounce_KnockBack(obj, other);
                    }
                }
            }
        }
        if (obj->trans.y < ground) {
            obj->trans.y = ground;
            work->animStep = 4.0f;
            work->animSpeed = 1.0f;
            work->anim = 2;
            work->velX = work->velZ = 0.0f;
            work->jumpPressedF = 0;
            bounceNTrounce_EndSpin(obj);
            work->emitterObj->work[0] = 0;
            work->spinEffectF = 0;
            work->airF = 0;
            work->knockX = work->knockZ = 0.0f;
            work->bodyRadius = 55.0f;
            bounceNTrounce_ShowLandEffect(obj);
        }
    }
    work->knockX *= work->knockDamp;
    work->knockZ *= work->knockDamp;
    if (fabs(work->knockX) < 0.01f) {
        work->knockX = 0.0f;
    }
    if (fabs(work->knockZ) < 0.01f) {
        work->knockZ = 0.0f;
    }
    if (work->knockX == 0.0f && work->knockZ == 0.0f) {
        work->knockedF = 0;
    } else {
        obj->trans.x += work->knockX;
        obj->trans.z += work->knockZ;
    }
    omSetRot(obj, obj->rot.x, rotY, obj->rot.z);
    if (obj->rot.y >= 360.0f) {
        obj->rot.y -= 360.0f;
    }
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    if (ground == -100000.0f) {
        Hu3DModelAttrChange(obj->model[2], 4, 4);
    } else {
        work->shadowScale = 1.5 - fabs(obj->trans.y - ground) / 900.0 * 1.2f;
        if (work->shadowScale < 0.3f) {
            work->shadowScale = 0.3f;
        }
        Hu3DModelAttrChange(obj->model[2], 4, 0);
        Hu3DModelPosSet(obj->model[2], obj->trans.x, ground + 1.0f, obj->trans.z);
        Hu3DModelScaleSet(obj->model[2], work->shadowScale, 1.0f, work->shadowScale);
    }
    if (work->spinEffectF == 1) {
        Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y + 60.0f, obj->trans.z);
    }
    bounceNTrounce_UpdateSquash(obj);
    if (obj->trans.y < -45.0f && work->airF == 1 && work->state != 2) {
        HuAudFXPlayPlayerChecked(0x3D0, work->playerNo);
        work->state = 2;
        work->velX = work->velZ = work->knockX = work->knockZ = 0.0f;
        bounceNTrounce_PlayersLeft--;
    }
    work->prevPos.x = obj->trans.x;
    work->prevPos.y = obj->trans.y;
    work->prevPos.z = obj->trans.z;
}

// Carries a player who is falling out, then removes them.
void bounceNTrounce_UpdateFallingPlayer(omObjData *obj) {
    BounceFallView *work = obj->data;
    Vec pos;
    f32 screen[2];
    f32 rotY = obj->rot.y;
    f32 floor = bounceNTrounce_GetGroundHeight(obj);

    if (work->airF == 1) {
        if (work->spin != 0.0f) {
            rotY += work->spin;
        }
        work->jumpTime += 1.0f;
        obj->trans.y = work->jumpSpeed * work->jumpTime + work->jumpY - work->jumpTime * 2.4f * work->jumpTime;
        if (work->knockedF == 1) {
            obj->trans.x += work->knockX;
            obj->trans.z += work->knockZ;
        }
        obj->trans.x += work->velX;
        obj->trans.z += work->velZ;
    }
    work->knockX *= work->knockDamp;
    work->knockZ *= work->knockDamp;
    if (fabs(work->knockX) < 0.01f) {
        work->knockX = 0.0f;
    }
    if (fabs(work->knockZ) < 0.01f) {
        work->knockZ = 0.0f;
    }
    if (work->knockX == 0.0f && work->knockZ == 0.0f) {
        work->knockedF = 0;
    } else {
        obj->trans.x += work->knockX;
        obj->trans.z += work->knockZ;
    }
    omSetRot(obj, obj->rot.x, rotY, obj->rot.z);
    if (obj->rot.y >= 360.0f) {
        obj->rot.y -= 360.0f;
    }
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    if (floor == -100000.0f) {
        Hu3DModelAttrChange(obj->model[2], 4, 4);
    } else {
        work->shadowScale = 1.5 - fabs(obj->trans.y - floor) / 900.0 * 1.2f;
        if (work->shadowScale < 0.3f) {
            work->shadowScale = 0.3f;
        }
        Hu3DModelAttrChange(obj->model[2], 4, 0);
        Hu3DModelPosSet(obj->model[2], obj->trans.x, floor + 1.0f, obj->trans.z);
        Hu3DModelScaleSet(obj->model[2], work->shadowScale, 1.0f, work->shadowScale);
    }
    if (work->spinEffectF == 1) {
        Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y + 60.0f, obj->trans.z);
    }
    bounceNTrounce_UpdateSquash(obj);
    if (obj->trans.y < -5000.0f) {
        work->state = 3;
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[2], 4, 4);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        work->spinEffectF = 0;
        Hu3DModelAttrChange(obj->model[3], 4, 4);
        obj->func = NULL;
    }
    pos.x = obj->trans.x;
    pos.y = obj->trans.y;
    pos.z = obj->trans.z;
    Hu3DCam3DToViewport(0, &pos, screen);
    if (screen[1] > 240.0f && work->fellSoundF == 0) {
        work->fellSoundF = 1;
        CharFXPlayPlayer(0x286, work->player);
    }
    work->prevPos.x = obj->trans.x;
    work->prevPos.y = obj->trans.y;
    work->prevPos.z = obj->trans.z;
}

// Ends a player's spin.
void bounceNTrounce_EndSpin(omObjData *obj) {
    BounceStateView *work = obj->data;

    if (work->state != 2 && work->state != 3) {
        work->state = 0;
    }
    work->spinWord = 0;
    work->unused48Word = 0;
    Hu3DModelAttrChange(obj->model[3], 4, 4);
}

// Knocks one player away from another.
void bounceNTrounce_KnockBack(omObjData *attacker, omObjData *target) {
    BounceSpeedData *attackerData = attacker->data;
    BounceKnockData *targetData = target->data;
    f32 speed = attackerData->spin / 160.0f * 22.0f + 20.0f;
    f32 angle = atan2df(target->trans.x - attacker->trans.x, target->trans.z - attacker->trans.z);

    targetData->velX = sindf(angle) * speed;
    targetData->velZ = cosdf(angle) * speed;
    targetData->damp = 0.8f;
}

// Starts a jump at the given speed.
void bounceNTrounce_StartJump(omObjData *obj, f32 speed) {
    BounceJumpView *jump = obj->data;

    jump->jumpSpeed = speed;
    jump->jumpTime = 0;
    jump->jumpY = obj->trans.y;
}

// Plays the squash frames of the player's models.
void bounceNTrounce_UpdateSquash(omObjData *obj) {
    BounceFallView *work = obj->data;
    f32 speed = work->animSpeed;
    f32 rate = Hu3DMotSpeed;
    f32 frame = HmfModelData[obj->model[0]].motionTime;

    if (work->anim == 2) {
        frame += speed * work->animStep * rate;
        if (frame > Hu3DMotionData[HmfModelData[obj->model[0]].motionNo].unk02) {
            work->animSpeed = -1.0f;
            frame = Hu3DMotionData[HmfModelData[obj->model[0]].motionNo].unk02;
            work->anim = 4;
        }
    } else if (work->anim == 3) {
        frame += work->animSpeed * work->animStep * Hu3DMotSpeed;
        if (frame < 0.0f) {
            frame = 0.0f;
            work->anim = 1;
        }
    }
    Hu3DMotionTimeSet(obj->model[0], frame);
    Hu3DMotionTimeSet(obj->model[1], frame);
}

// Separates players who overlap and records how they touch.
void bounceNTrounce_PushPlayers(omObjData *obj) {
    BouncePushView *work = obj->data;
    BouncePushView *otherWork;
    omObjData *other;
    f32 dist;
    f32 minDist;
    f32 angle;
    f32 push;
    s32 i;

    for (i = 0; i < 4; i++) {
        other = bounceNTrounce_Players[i];
        if (obj == other) {
            continue;
        }
        otherWork = other->data;
        dist = bounceNTrounce_GetDistance(other->trans.x, other->trans.z, obj->trans.x, obj->trans.z);
        minDist = HuSqrtf((work->bodyRadius + otherWork->bodyRadius) * (work->bodyRadius + otherWork->bodyRadius));
        if (!(dist < minDist)) {
            continue;
        }
        if (other->trans.y + 180.0f < obj->trans.y || obj->trans.y + 180.0f < other->trans.y) {
            continue;
        }
        if (other->trans.x == obj->trans.x && other->trans.z == obj->trans.z) {
            rand8();
            rand8();
        }
        angle = -atan2df(other->trans.x - obj->trans.x, -(other->trans.z - obj->trans.z));
        if (obj->trans.y < other->trans.y + 180.0f && other->trans.y + 180.0f - 40.0f < obj->trans.y) {
            work->hits[otherWork->playerNo] |= 4;
            otherWork->hits[work->playerNo] |= 1;
            push = minDist - dist;
            obj->trans.x += sindf(angle) * push;
            obj->trans.z += cosdf(angle) * push;
            obj->trans.y = other->trans.y + 180.0f + 1.0f;
        } else if (other->trans.y < obj->trans.y + 180.0f && obj->trans.y + 180.0f < other->trans.y + 40.0f) {
            work->hits[otherWork->playerNo] |= 1;
            otherWork->hits[work->playerNo] |= 4;
            push = minDist - dist;
            obj->trans.x += sindf(angle) * push;
            obj->trans.z += cosdf(angle) * push;
            obj->trans.y = other->trans.y - 180.0f - 1.0f;
        } else {
            work->hits[otherWork->playerNo] |= 2;
            otherWork->hits[work->playerNo] |= 2;
            push = minDist - dist;
            obj->trans.x += sindf(angle) * push;
            obj->trans.z += cosdf(angle) * push;
        }
    }
}

// Clears every player's contact bits.
void bounceNTrounce_ClearHits(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        BounceEndView *work = bounceNTrounce_Players[i]->data;

        for (j = 0; j < 4; j++) {
            work->hits[j] = 0;
        }
    }
}

// Gives landed players an end spot. Returns 1 when all are settled.
s32 bounceNTrounce_SendToEndSpots(void) {
    f32 dist[4];
    u16 order[4];
    BounceEndView *work;
    s32 count = 0;
    s32 i;
    s32 j;
    s32 k;
    f32 swapDist;
    u16 swap;

    for (i = 0; i < 4; i++) {
        work = bounceNTrounce_Players[i]->data;
        count += work->state == 3;
        if ((work->anim == 2) | (work->anim == 4)) {
            if (work->state != 4) {
                bounceNTrounce_Players[i]->func = bounceNTrounce_StartEndWalk;
                for (j = 0; j < 4; j++) {
                    dist[j] = bounceNTrounce_GetDistance(bounceNTrounce_EndSpots[j].x, bounceNTrounce_EndSpots[j].z,
                                                             bounceNTrounce_Players[i]->trans.x,
                                                             bounceNTrounce_Players[i]->trans.z);
                    order[j] = j;
                }
                for (j = 0; j < 3; j++) {
                    for (k = j + 1; k < 4; k++) {
                        if (dist[order[j]] > dist[order[k]]) {
                            swapDist = dist[order[j]];
                            swap = order[j];
                            dist[order[j]] = dist[order[k]];
                            order[j] = order[k];
                            dist[order[k]] = swapDist;
                            order[k] = swap;
                        }
                    }
                }
                for (j = 0; j < 4; j++) {
                    if (bounceNTrounce_EndSpotUsedF[order[j]] != 1) {
                        work->target = bounceNTrounce_EndSpots[order[j]];
                        bounceNTrounce_EndSpotUsedF[order[j]] = 1;
                        break;
                    }
                }
            } else {
                count += bounceNTrounce_Players[i]->work[0] == 0;
            }
        }
    }
    return count == 4;
}

// Starts the walk to the end spot.
void bounceNTrounce_StartEndWalk(omObjData *obj) {
    BounceStateView *work = obj->data;

    work->state = 4;
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[3]].motionNo, 0, 6, 0);
    obj->work[0] = 8;
    obj->func = bounceNTrounce_WaitEndWalk;
}

// Waits a moment before walking.
void bounceNTrounce_WaitEndWalk(omObjData *obj) {
    if (obj->work[0] != 0) {
        obj->work[0]--;
    } else {
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 6, 2);
        obj->func = bounceNTrounce_UpdateEndWalk;
    }
}

// Pushes away players in contact, and moves toward the end spot on each such contact.
void bounceNTrounce_UpdateEndWalk(omObjData *obj) {
    BounceEndView *work = obj->data;
    BounceKnockData *knock;
    omObjData *player;
    f32 angle;
    f32 dist;
    f32 step;
    s32 i;

    for (i = 0; i < 4; i++) {
        knock = bounceNTrounce_Players[i]->data;
        if (knock->state != 4 && (work->hits[i] & 1 || work->hits[i] & 2)) {
            player = bounceNTrounce_Players[i];
            angle = atan2df(-player->trans.x, -player->trans.z);
            knock->velX = sindf(angle) * 6.0f;
            knock->velZ = cosdf(angle) * 6.0f;
            knock->damp = 0.9f;
            dist = bounceNTrounce_GetDistance(work->target.x, work->target.z, obj->trans.x, obj->trans.z);
            step = (dist < 50.0f) ? dist : 50.0f;
            angle = atan2df(work->target.x - obj->trans.x, work->target.z - obj->trans.z);
            obj->trans.x += sindf(angle) * step;
            obj->trans.z += cosdf(angle) * step;
            Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
            Hu3DModelPosSet(obj->model[2], obj->trans.x, 1.0f, obj->trans.z);
        }
    }
}

// Shows the hit effect above a player.
void bounceNTrounce_ShowHitEffect(omObjData *obj, f32 x, f32 y, f32 z) {
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DModelPosSet(obj->model[4], obj->trans.x, obj->trans.y + 200.0f, obj->trans.z);
    Hu3DModelRotSet(obj->model[4], 0.0f, CRot.y, 0.0f);
    Hu3DMotionAttrChange(obj->model[4], 3, 0);
    Hu3DMotionTimeSet(obj->model[4], 0.0f);
}

// Shows the landing effect.
void bounceNTrounce_ShowLandEffect(omObjData *obj) {
    Hu3DModelAttrChange(obj->model[6], 4, 0);
    Hu3DModelPosSet(obj->model[6], obj->trans.x, obj->trans.y + 5.0f, obj->trans.z);
    Hu3DMotionAttrChange(obj->model[6], 3, 0);
    Hu3DMotionTimeSet(obj->model[6], 0.0f);
}

// Makes a COM player's stick and buttons.
void bounceNTrounce_ComInput(omObjData *obj, s8 *stickX, s8 *stickY, u16 *buttons) {
    BounceComView *work = obj->data;
    BounceComView *other;
    u16 cell;
    u16 chance;
    f32 dist;
    f32 angle;

    *stickY = 0;
    *stickX = 0;
    *buttons = 0;
    if (work->groundBlock != NULL && (((BounceComView *)work->groundBlock->data)->state == 1 || ((BounceComView *)work->groundBlock->data)->state == 2) && work->avoidF == 0) {
        cell = bounceNTrounce_ComFindBlock(obj);
        work->avoidF = 1;
        work->action = 1;
        work->destX = bounceNTrounce_BlockPos[cell].x;
        work->destY = bounceNTrounce_BlockPosY[cell].x;
        work->destZ = bounceNTrounce_BlockPosZ[cell].x;
    }
    if (work->action == 0) {
        bounceNTrounce_ComChooseAction(obj);
    }
    switch (work->action) {
        case 1:
            if (bounceNTrounce_GetDistance(obj->trans.x, obj->trans.z, work->destX, work->destZ) < 60.0f) {
                work->action = 0;
                work->avoidF = 0;
                return;
            }
            if (work->anim == 2) {
                *buttons |= 0x8000;
            }
            angle = atan2df(work->destZ - obj->trans.z, work->destX - obj->trans.x) + CRot.y;
            *stickX = cosdf(angle) * 80.0f;
            *stickY = -sindf(angle) * 80.0f;
            break;
        case 2:
            if (work->wait != 0) {
                work->action = 0;
                return;
            }
            work->wait--;
            return;
        case 3:
            other = work->target->data;
            if (work->attackedF == 1) {
                switch (GwPlayer[work->playerNo].cpu_difficulty) {
                    case 0:
                        chance = 100;
                        break;
                    case 1:
                        chance = 50;
                        break;
                    case 2:
                        chance = 30;
                        break;
                    case 3:
                        chance = 10;
                        break;
                }
                if (rand8() < chance) {
                    work->action = 0;
                    work->attackedF = 0;
                }
            }
            if (other->groundBlock == NULL) {
                work->action = 0;
                return;
            }
            if (other->state == 2 || other->state == 3) {
                work->action = 0;
                return;
            }
            dist = bounceNTrounce_GetDistance(work->target->trans.x, work->target->trans.z, obj->trans.x, obj->trans.z);
            if (dist < 80.0f && work->state != 1) {
                work->action = 0;
            }
            if (dist < 150.0f && work->jumpChain != 0) {
                *buttons |= 0x2000;
            }
            if (dist < 400.0f && work->anim == 2) {
                *buttons |= 0x8000;
            }
            angle = atan2df(work->target->trans.z - obj->trans.z, work->target->trans.x - obj->trans.x) + CRot.y;
            *stickX = cosdf(angle) * 80.0f;
            *stickY = -sindf(angle) * 80.0f;
            break;
        case 5:
            if (bounceNTrounce_GetDistance(obj->trans.x, obj->trans.z, work->destX, work->destZ) < 100.0f) {
                work->action = work->nextAction;
                return;
            }
            angle = atan2df(work->destZ - obj->trans.z, work->destX - obj->trans.x) + CRot.y;
            *stickX = cosdf(angle) * 80.0f;
            *stickY = -sindf(angle) * 80.0f;
            break;
        case 4:
            if (((BounceComView *)bounceNTrounce_Blocks[work->cell]->data)->state != 0) {
                work->action = 0;
                return;
            }
            if (bounceNTrounce_GetDistance(obj->trans.x, obj->trans.z, work->targetX, work->targetZ) < 100.0f) {
                work->action = 0;
                return;
            }
            angle = atan2df(work->targetZ - obj->trans.z, work->targetX - obj->trans.x) + CRot.y;
            *stickX = cosdf(angle) * 80.0f;
            *stickY = -sindf(angle) * 80.0f;
            break;
    }
}

// Picks what a COM player does next, weighted by difficulty.
void bounceNTrounce_ComChooseAction(omObjData *obj) {
    omObjData *targets[4];
    s16 cells[9];
    u16 actions[4][8] = {
        { 2, 2, 2, 3, 2, 4, 4, 3 },
        { 2, 3, 2, 3, 2, 3, 4, 3 },
        { 2, 3, 2, 3, 2, 3, 4, 3 },
        { 2, 3, 3, 3, 2, 3, 3, 3 },
    };
    BounceComView *work;
    omObjData *other;
    s16 count;
    s32 n;
    s16 cell;
    s32 i;

    work = obj->data;
    work->action = actions[GwPlayer[work->playerNo].cpu_difficulty][rand8() & 7];
    while (TRUE) {
        switch (work->action) {
            case 2:
                work->wait = (u8)(rand8() % 30) + 20;
                return;
            case 3:
                n = 0;
                for (i = 0; i < 4; i++) {
                    if (i != work->playerNo) {
                        other = bounceNTrounce_Players[i];
                        if (((BounceComView *)other->data)->state < 2) {
                            targets[n++] = other;
                        }
                    }
                }
                if (n == 0) {
                    work->action = 2;
                    continue;
                }
                if (n == 1) {
                    work->target = targets[0];
                } else {
                    work->target = targets[rand8() % n];
                }
                bounceNTrounce_ComRoute(obj, 3);
                return;
            case 4:
                count = 0;
                for (i = 0; i < 9; i++) {
                    if (((BounceComView *)bounceNTrounce_Blocks[i]->data)->state == 0) {
                        cells[count++] = i;
                    }
                }
                if (count == 1) {
                    cell = cells[0];
                } else {
                    cell = cells[rand8() % count];
                }
                work->target = bounceNTrounce_Blocks[cell];
                work->targetX = bounceNTrounce_BlockPos[cell].x;
                work->targetY = bounceNTrounce_BlockPosY[cell].x;
                work->targetZ = bounceNTrounce_BlockPosZ[cell].x;
                work->cell = cell;
                return;
        }
    }
}

// Sends a COM player through the block in between if it is not shaking.
s32 bounceNTrounce_ComRoute(omObjData *obj, s32 nextAction) {
    BounceComView *work = obj->data;
    s16 cell = bounceNTrounce_GetBlockAt(obj->trans.x, obj->trans.z);
    s16 target = bounceNTrounce_GetBlockAt(work->target->trans.x, work->target->trans.z);
    s16 mid;

    if (abs(cell - target) == 1 || abs(cell - target) == 3) {
        return 0;
    }
    if (cell == 0 || cell == 2 || cell == 6 || cell == 8) {
        if (abs(cell - target) != 2 && abs(cell - target) != 6) {
            return 0;
        }
        if (cell - target == -2) {
            mid = cell + 1;
            if (((BounceStateView *)bounceNTrounce_Blocks[mid]->data)->state != 1) {
                work->action = 5;
                work->nextAction = nextAction;
                work->destX = bounceNTrounce_BlockPos[mid].x;
                work->destY = bounceNTrounce_BlockPosY[mid].x;
                work->destZ = bounceNTrounce_BlockPosZ[mid].x;
            }
        } else if (cell - target == -6) {
            mid = cell + 3;
            if (((BounceStateView *)bounceNTrounce_Blocks[mid]->data)->state != 1) {
                work->action = 5;
                work->nextAction = nextAction;
                work->destX = bounceNTrounce_BlockPos[mid].x;
                work->destY = bounceNTrounce_BlockPosY[mid].x;
                work->destZ = bounceNTrounce_BlockPosZ[mid].x;
            }
        } else if (cell - target == 2) {
            mid = cell - 1;
            if (((BounceStateView *)bounceNTrounce_Blocks[mid]->data)->state != 1) {
                work->action = 5;
                work->nextAction = nextAction;
                work->destX = bounceNTrounce_BlockPos[mid].x;
                work->destY = bounceNTrounce_BlockPosY[mid].x;
                work->destZ = bounceNTrounce_BlockPosZ[mid].x;
            }
        } else if (cell - target == 6) {
            mid = cell - 3;
            if (((BounceStateView *)bounceNTrounce_Blocks[mid]->data)->state != 1) {
                work->action = 5;
                work->nextAction = nextAction;
                work->destX = bounceNTrounce_BlockPos[mid].x;
                work->destY = bounceNTrounce_BlockPosY[mid].x;
                work->destZ = bounceNTrounce_BlockPosZ[mid].x;
            }
        }
    }
}

// Returns the last solid block in the list. The distance does not narrow it.
s16 bounceNTrounce_ComFindBlock(omObjData *obj) {
    f32 dist[9]; /* unused, but the original stack frame has room for it */
    f32 maxDist = 1000000.0f;
    f32 dx;
    f32 dz;
    u16 i;
    s32 found;
    found = 0;
    for (i = 0; i < 9; i++) {
        if (((u16 *)bounceNTrounce_Blocks[i]->data)[1] == 0) {
            dx = obj->trans.x - bounceNTrounce_BlockPos[i].x;
            dx = dx * dx;
            dz = obj->trans.z - bounceNTrounce_BlockPos[i].z;
            dz = dz * dz;
            if (HuSqrtf(dx + dz) < maxDist) {
                found = i;
            }
        }
    }
    return found;
}

// Scripted opening: everyone jumps and spins, then play starts.
void bounceNTrounce_UpdateOpening(omObjData *obj) {
    omObjData *player;
    BounceFallView *work;
    f32 angle;
    s32 i;

    switch ((u16)bounceNTrounce_OpeningStep) {
        case 0:
            WipeCreateIn(0xFF, 16);
            bounceNTrounce_OpeningStep = 1;
            break;
        case 1:
            if (WipeStatGet() == 0) {
                bounceNTrounce_OpeningStep = 2;
            }
            break;
        case 2:
            player = bounceNTrounce_Players[0];
            work = player->data;
            if (work->anim == 2) {
                if (++bounceNTrounce_OpeningTimer == 6) {
                    bounceNTrounce_OpeningJumpF = 1;
                }
            }
            for (i = 0; i < 4; i++) {
                player = bounceNTrounce_Players[i];
                work = player->data;
                if (work->anim == 2 && bounceNTrounce_OpeningJumpF == 1) {
                    bounceNTrounce_OpeningButtons[i] |= 0x8000;
                }
            }
            if (bounceNTrounce_OpeningJumpF == 1) {
                bounceNTrounce_OpeningStep = 3;
            }
            break;
        case 3:
            if (bounceNTrounce_Players[0]->trans.y > 500.0f) {
                for (i = 0; i < 4; i++) {
                    bounceNTrounce_OpeningButtons[i] |= 0x2000;
                }
                bounceNTrounce_OpeningStep = 4;
            }
            break;
        case 4:
            player = bounceNTrounce_Players[0];
            work = player->data;
            if (work->anim == 2) {
                for (i = 0; i < 4; i++) {
                    player = bounceNTrounce_Players[i];
                    work = player->data;
                    player->rot.y = atan2df(-player->trans.x, -player->trans.z);
                    angle = player->rot.y - 180.0f;
                    work->knockX = sindf(angle) * 30.0f;
                    work->knockZ = cosdf(angle) * 30.0f;
                    work->knockDamp = 0.925f;
                    work->knockedF = 1;
                    work->jumpChain = 0;
                    player->func = NULL;
                    omVibrate(work->player, 2, 2, 20);
                }
                bounceNTrounce_OpeningStep = 5;
            }
            break;
        case 5:
            for (i = 0; i < 4; i++) {
                player = bounceNTrounce_Players[i];
                work = player->data;
                player->trans.x += work->knockX;
                player->trans.z += work->knockZ;
                Hu3DModelPosSet(player->model[1], player->trans.x, player->trans.y, player->trans.z);
                Hu3DModelPosSet(player->model[2], player->trans.x, player->trans.y + 1.0f, player->trans.z);
                Hu3DModelRotSet(player->model[1], player->rot.x, player->rot.y, player->rot.z);
                work->knockX *= work->knockDamp;
                work->knockZ *= work->knockDamp;
                if (fabs(work->knockX) < 1.0) {
                    work->knockX = 0.0f;
                }
                if (fabs(work->knockZ) < 1.0) {
                    work->knockZ = 0.0f;
                }
                if (work->knockX == 0.0f && work->knockZ == 0.0f) {
                    bounceNTrounce_OpeningStep = 6;
                    HuAudSeqPlay(0x37);
                }
            }
            break;
        case 6:
            for (i = 0; i < 4; i++) {
                bounceNTrounce_Players[i]->func = bounceNTrounce_UpdatePlayer;
            }
            omDelObj(obj);
            bounceNTrounce_OpeningObj = NULL;
            MgFlowStateSet(1);
            break;
    }
}

// Decides the winner, zooms in and plays the ending.
void bounceNTrounce_UpdateEnding(omObjData *obj) {
    omObjData *player;
    omObjData *target;
    omObjData **list;
    f32 dist;
    f32 diff;
    s32 i;

    switch ((u16)bounceNTrounce_EndingStep) {
        case 0:
            bounceNTrounce_CameraObj->work[0] = 0;
            bounceNTrounce_EndingTimer = 45;
            bounceNTrounce_EndingStep = 1;
            for (i = 0; i < 4; i++) {
                ((BouncePlayerWork *)bounceNTrounce_Players[i]->data)->bodyRadius = 50.0f;
            }
            break;
        case 1:
            if (bounceNTrounce_EndingTimer == 0) {
                if (bounceNTrounce_ResultSetF == 1) {
                    bounceNTrounce_EndingStep = bounceNTrounce_EndingNextStep;
                }
            } else {
                bounceNTrounce_EndingTimer--;
            }
            if (bounceNTrounce_ResultSetF == 0) {
                if (bounceNTrounce_PlayersLeft != 0) {
                    if ((u16)bounceNTrounce_SendToEndSpots() == 1) {
                        if (bounceNTrounce_PlayersLeft == 1) {
                            for (i = 0; i < 4; i++) {
                                if (((BouncePlayerWork *)bounceNTrounce_Players[i]->data)->state == 4) {
                                    bounceNTrounce_WinnerNo = i;
                                    bounceNTrounce_FlowWinner[0] = bounceNTrounce_WinnerNo;
                                    bounceNTrounce_EndingNextStep = 3;
                                    bounceNTrounce_ResultSetF = 1;
                                }
                            }
                        } else {
                            bounceNTrounce_FlowResultType = 4;
                            bounceNTrounce_EndingNextStep = 2;
                            bounceNTrounce_ResultSetF = 1;
                        }
                    }
                } else {
                    bounceNTrounce_FlowResultType = 4;
                    bounceNTrounce_EndingNextStep = 2;
                    bounceNTrounce_ResultSetF = 1;
                }
            }
            break;
        case 2:
            MgFlowStateSet(4);
            for (i = 0; i < 4; i++) {
                list = bounceNTrounce_Players;
                // target holds the address of list[i] first, then the object itself
                target = (omObjData *)(i * 4);
                target = (omObjData *)((s32)target + (s32)list);
                target = *(omObjData **)target;
                if (((BouncePlayerWork *)target->data)->state == 4) {
                    Hu3DMotionShiftSet(target->model[1], HmfModelData[target->motion[5]].motionNo, 0, 6, 0);
                }
            }
            bounceNTrounce_EndingStep = 6;
            break;
        case 3:
            player = bounceNTrounce_Players[bounceNTrounce_WinnerNo];
            bounceNTrounce_ZoomTarget = 1350.0f;
            dist = HuSqrtf(player->trans.x * player->trans.x + player->trans.z * player->trans.z);
            if (dist > 560.0f && (player->trans.z > 0.0f || player->trans.x > 0.0f)) {
                bounceNTrounce_ZoomTarget += (dist - 560.0f) / 113.0f * 400.0f;
            }
            bounceNTrounce_ZoomStep = (bounceNTrounce_ZoomTarget - CZoom) / 30.0f;
            target = bounceNTrounce_Players[bounceNTrounce_WinnerNo];
            Hu3DMotionShiftSet(target->model[1], HmfModelData[target->motion[2]].motionNo, 0, 6, 0);
            bounceNTrounce_EndingStep = 4;
            break;
        case 4:
            CZoom += bounceNTrounce_ZoomStep;
            if (CZoom < bounceNTrounce_ZoomTarget) {
                CZoom = bounceNTrounce_ZoomTarget;
                bounceNTrounce_EndingStep = 5;
            }
            if (bounceNTrounce_WinnerTurnedF == 0) {
                player = bounceNTrounce_Players[bounceNTrounce_WinnerNo];
                if (player->rot.y >= 360.0f) {
                    player->rot.y -= 360.0f;
                }
                if (player->rot.y < 0.0f) {
                    player->rot.y += 360.0f;
                }
                diff = CRot.y + 0.0f - player->rot.y;
                if (diff < 0.0f) {
                    diff += 360.0f;
                }
                if (diff < 180.0f) {
                    if (diff > 8.0f) {
                        player->rot.y += 8.0f;
                    } else {
                        player->rot.y += diff;
                    }
                } else {
                    if (360.0f - diff > 8.0f) {
                        player->rot.y -= 8.0f;
                    } else {
                        player->rot.y -= 360.0f - diff;
                    }
                }
                Hu3DModelRotSet(player->model[1], player->rot.x, player->rot.y, player->rot.z);
                if (fabs(player->rot.y - (CRot.y + 0.0f)) < 0.1f) {
                    Hu3DMotionShiftSet(player->model[1], HmfModelData[player->motion[1]].motionNo, 0, 6, 0);
                    bounceNTrounce_WinnerTurnedF = 1;
                }
            }
            break;
        case 5:
            target = bounceNTrounce_Players[bounceNTrounce_WinnerNo];
            Hu3DMotionShiftSet(target->model[1], HmfModelData[target->motion[4]].motionNo, 0, 6, 0);
            MgFlowStateSet(4);
            CharVoicePlay(CharModelFileTbl[GwPlayer[bounceNTrounce_WinnerNo].chr][0] | 0x2F);
            GwPlayer[bounceNTrounce_WinnerNo].bonusCoin = 10;
            bounceNTrounce_EndingStep = 6;
            break;
        case 6:
            omDelObj(obj);
            bounceNTrounce_EndingObj = NULL;
            break;
    }
}

// Zooms out to follow the highest player.
void bounceNTrounce_UpdateCameraZoom(omObjData *obj) {
    s32 i;
    f32 maxY;

    if (obj->work[0] != 0) {
        maxY = 0.0f;
        for (i = 0; i < 4; i++) {
            if (maxY < bounceNTrounce_Players[i]->trans.y) {
                maxY = bounceNTrounce_Players[i]->trans.y;
            }
        }
        if (maxY > 300.0f) {
            maxY -= 300.0f;
            CZoom = maxY * 700.0f / 700.0f + 2100.0f;
            if (CZoom > 2800.0f) {
                CZoom = 2800.0f;
            }
        } else {
            CZoom = 2100.0f;
        }
    }
}

// Moves a trail's particles and drops those inside a block.
void bounceNTrounce_UpdateTrail(s16 model) {
    HmfData *hmf = HmfModelData[model].hmf;
    BounceParticleSys *sys = (BounceParticleSys *)HmfModelData[model].unkBC;
    BounceParticle *particle = sys->particles;
    s16 i;
    s32 cell;

    for (i = 0; i < hmf->unk1A; i++, particle++) {
        if (particle->alpha > 0.0f) {
            particle->pos.x += particle->vel.x;
            particle->pos.y += particle->vel.y;
            particle->pos.z += particle->vel.z;
            particle->vel.x *= particle->decel.x;
            particle->vel.z *= particle->decel.z;
            particle->vel.y *= particle->decel.y;
            particle->alpha += particle->fade;
            if (particle->alpha < 0.0f) {
                particle->alpha = 0.0f;
            }
            cell = bounceNTrounce_GetBlockAt(particle->pos.x, particle->pos.z);
            if (cell >= 0 && cell < 9) {
                if (bounceNTrounce_Blocks[cell]->trans.y > particle->pos.y && bounceNTrounce_Blocks[cell]->trans.y - 300.0f < particle->pos.y) {
                    particle->alpha = 0.0f;
                }
            }
        }
    }
    sys->time++;
}

// Adds trail particles around a spinning player.
void bounceNTrounce_EmitTrail(omObjData *obj) {
    omObjData *player = (omObjData *)obj->work[1];
    BouncePlayerWork *playerWork = player->data;
    BounceEmitterWork *work;
    HmfData *hmf;
    BounceParticleSysView *sys;
    BounceParticleView *particle;
    f32 angle;
    f32 speed;
    s32 i;

    if (obj->work[0] == 0) {
        return;
    }
    if (obj->work[2] != 0) {
        obj->work[2]--;
        return;
    }
    work = obj->data;
    sys = (BounceParticleSysView *)HmfModelData[player->model[5]].unkBC;
    hmf = HmfModelData[player->model[5]].hmf;
    particle = sys->particles;
    for (i = 0; i < hmf->unk1A; i++, particle++) {
        if (particle->alpha <= 0.0f) {
            break;
        }
    }
    if (i != hmf->unk1A) {
        obj->work[2] = (u16)work->interval;
        angle = work->angle;
        work->angle += work->angleStep;
        if (work->angle >= 360.0f) {
            work->angle -= 360.0f;
        }
        particle->posX = player->trans.x;
        particle->posY = player->trans.y + 120.0f;
        particle->posZ = player->trans.z;
        speed = playerWork->spin / 7.0f;
        if (speed < 10.0f) {
            speed = 10.0f;
        }
        particle->velX = sindf(angle) * speed;
        particle->velZ = cosdf(angle) * speed;
        particle->velY = -10.0f;
        particle->decelX = 0.95f;
        particle->decelZ = 0.95f;
        particle->decelY = 1.05f;
        particle->fade = -0.22f;
        particle->alpha = 10.0f;
    }
}

// Distance between two points on the floor.
f32 bounceNTrounce_GetDistance(f32 x1, f32 z1, f32 x2, f32 z2) {
    return HuSqrtf((x1 - x2) * (x1 - x2) + (z1 - z2) * (z1 - z2));
}

// Block number under a position, or -1.
s16 bounceNTrounce_GetBlockAt(f32 x, f32 z) {
    s16 index;

    x += 450.0f;
    z += 450.0f;
    index = (s32)(x / 300.0f) + (s32)(z / 300.0f) * 3;
    if ((u16)index >= 9) {
        return -1;
    }
    return index;
}
