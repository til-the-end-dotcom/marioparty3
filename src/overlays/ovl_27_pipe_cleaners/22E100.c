#include "common.h"
#include "pipeCleaners.h"

// Overlay entry.
void pipeCleaners_OverlayMain(void) {
    pipeCleaners_Init();
}

// Adds to an angle and wraps it to 0-360. Nothing in this overlay calls it.
f32 pipeCleaners_WrapAngle(f32 angle, f32 delta) {
    angle += delta;
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Random number below a limit. Nothing in this overlay calls it.
s32 pipeCleaners_RandomBelow(s32 limit) {
    return ((u32)((rand8() & 0xFF) * limit) >> 8) & 0xFF;
}

// Clears the screen frame sprite slots.
void pipeCleaners_ClearFrames(void) {
    PipeCleanersFrame *work;
    u32 i;

    for (i = 0, work = pipeCleaners_Frames; i < 0xA; i++, work++) {
        work->obj = NULL;
        work->unused_04 = 0;
        work->unused_06 = 0;
        work->unused_08 = 0;
        work->unused_0A = 0;
        work->unused_0C = 0;
        work->unused_0E = 0;
        work->unused_10 = 0;
        work->unused_12 = 0;
        work->unused_14 = 0;
        work->unused_16 = 0;
        work->unused_18 = 0;
        work->unused_1C = 0;
        work->unused_20 = 0;
        work->unused_24 = 0;
        work->unused_28 = 0;
        work->unused_2C = 0;
        work->unused_30 = 0;
        work->unused_34 = 0;
        work->unused_38 = 0;
        work->unused_3C = 0;
        work->spriteData = -1;
        work->sprite = -1;
        work->pos.x = work->pos.y = work->pos.z = 0.0f;
        work->unused_50.x = work->unused_50.y = work->unused_50.z = 0.0f;
        work->unused_5C.x = work->unused_5C.y = work->unused_5C.z = 0.0f;
        work->unused_68 = 0.0f;
        work->unused_6C = 0.0f;
        work->unused_70 = 0.0f;
        work->unused_74 = 0.0f;
        work->unused_78.x = work->unused_78.y = work->unused_78.z = 0.0f;
    }
}

// Clears one player's controller input.
void pipeCleaners_ClearInput(s32 playerNo) {
    D_800CDA7C_main[GwPlayer[playerNo].pad] = 0;
    D_800D5558_main[GwPlayer[playerNo].pad] = 0;
    D_800CBB6E_main[GwPlayer[playerNo].pad] = 0;
    D_800D20A1_main[GwPlayer[playerNo].pad] = 0;
}

// Keeps the two screen frame sprites in place.
void pipeCleaners_UpdateFrames(void) {
    espPosSet(pipeCleaners_Frame0Sprite, (s16)(s32)pipeCleaners_Frame0X, (s16)(s32)pipeCleaners_Frame0Y);
    espPosSet(pipeCleaners_Frame1Sprite, (s16)(s32)pipeCleaners_Frame1X, (s16)(s32)pipeCleaners_Frame1Y);
}

// Creates the two screen frame sprites.
void pipeCleaners_InitFrames(omObjData *obj) {
    PipeCleanersFrame *work;

    work = &pipeCleaners_Frames[1];
    work->pos.x = 160.0f;
    work->pos.y = 120.0f;
    work->spriteData = espFileLoad(0x48000C);
    work->sprite = InitEspriteSlot(work->spriteData, 0, 0);
    espAttrSet((u16)work->sprite, 0x5000);
    espPosSet(work->sprite, work->pos.x, work->pos.y);
    work--;
    work->pos.x = 160.0f;
    work->pos.y = 120.0f;
    work->spriteData = espFileLoad(0x48000A);
    work->sprite = InitEspriteSlot(work->spriteData, 0, 0);
    espAttrSet((u16)work->sprite, 0x1000);
    espPosSet(work->sprite, work->pos.x, work->pos.y);
    obj->func = pipeCleaners_UpdateFrames;
}

// Adds the screen frame object.
void pipeCleaners_CreateFrames(void) {
    omAddObj(100, 1, 0, -1, pipeCleaners_InitFrames);
}

// Does nothing.
void pipeCleaners_UpdateScenery(void) {
}

// Creates the background models.
void pipeCleaners_InitScenery(omObjData *obj) {
    obj->model[0] = ModelRead3(0x480001, 0x299);
    obj->model[1] = ModelRead3(0x480002, 0x299);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->func = pipeCleaners_UpdateScenery;
}

// Adds the background object.
void pipeCleaners_CreateScenery(void) {
    omAddObj(110, 2, 0, -1, pipeCleaners_InitScenery);
}

// Shows a player's burst effect.
void pipeCleaners_ShowBurst(s32 index) {
    s16 id = pipeCleaners_BurstModels[index];

    Hu3DModelAttrChange(D_800CBB60_main[id].model, 4, 0);
    HmfSprAttrChange(id, 1, 0);
}

// Does nothing.
void pipeCleaners_UpdateBurst(void) {
}

// Creates one player's hidden burst effect.
void pipeCleaners_InitBurst(omObjData *obj) {
    s16 *slot = &pipeCleaners_BurstModels[obj->work[0]];
    void *data = DataRead(11);
    s32 tex = HuAnimDataRead(data);
    s32 id;

    HuMemMemoryFreePerm(data);
    id = HmfSprModelCreate((void *)-1, 0x2A4, 16);
    HmfSprColorSet(id, 255, 255, 255);
    HmfSprAttrChange(id, 1, 1);
    D_800CBB60_main[(s16)id].unk02 = tex;
    Hu3DModelAttrChange(D_800CBB60_main[(s16)id].model, 4, 4);
    Hu3DModelPosSet(D_800CBB60_main[(s16)id].model, -60.0f, 180.0f, 0.0f);
    Hu3DModelScaleSet(D_800CBB60_main[(s16)id].model, 3.0f, 3.0f, 3.0f);
    Hu3DMotionAttrChange(D_800CBB60_main[(s16)id].model, 2, 2);
    Hu3DModelCameraSet(D_800CBB60_main[(s16)id].model, 1 << obj->work[0]);
    *slot = id;
    obj->func = pipeCleaners_UpdateBurst;
}

// Adds the four burst effects.
void pipeCleaners_CreateBursts(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        omAddObj(0x1f4, 1, 0, -1, pipeCleaners_InitBurst)->work[0] = i;
    }
}

// Starts the effect at one opening if it is not already playing.
void pipeCleaners_StartHitEffect(s32 i) {
    s32 *state = &pipeCleaners_HitEffectState[i];

    if (*state == 0) {
        *state = 1;
    }
}

// Plays the hit effect once, then hides it.
void pipeCleaners_UpdateHitEffect(omObjData *obj) {
    s32 *state = &pipeCleaners_HitEffectState[obj->work[0]];

    if (*state != 0) {
        if (*state == 1) {
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            Hu3DMotionCopy(obj->model[0], pipeCleaners_HitEffectObj->motion[0]);
            Hu3DMotionAttrChange(obj->model[0], 2, 2);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            *state = 2;
        } else if (HmfModelData[obj->model[0]].unk40 == 0.0f) {
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            Hu3DMotionAttrChange(obj->model[0], 1, 1);
            *state = 0;
        }
    }
}

// Creates the hit effect for one opening.
void pipeCleaners_InitHitEffect(omObjData *obj) {
    pipeCleaners_HitEffectState[obj->work[0]] = 0;
    if (obj->work[0] == 0) {
        obj->model[0] = ModelRead3(0x480004, 0x299);
        pipeCleaners_HitEffectModel = obj->model[0];
        MotionRead(obj, 0, 0x480005);
        pipeCleaners_HitEffectObj = obj;
    } else {
        obj->model[0] = Hu3DModelLink(pipeCleaners_HitEffectModel);
    }
    obj->trans.x = pipeCleaners_HitEffectPos[obj->work[0] & 3][0];
    obj->trans.y = pipeCleaners_HitEffectPos[obj->work[0] & 3][1];
    obj->trans.z = pipeCleaners_HitEffectPos[obj->work[0] & 3][2];
    obj->rot.z = pipeCleaners_HitEffectPos[obj->work[0] & 3][3];
    Hu3DMotionCopy(obj->model[0], pipeCleaners_HitEffectObj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    Hu3DMotionTimeSet(obj->model[0], 0.0f);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DModelCameraSet(obj->model[0], 1 << (obj->work[0] >> 2));
    obj->func = pipeCleaners_UpdateHitEffect;
}

// Adds the 16 hit effects.
void pipeCleaners_CreateHitEffects(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        omAddObj(0x190, 1, 1, -1, pipeCleaners_InitHitEffect)->work[0] = i;
    }
}

// Makes a COM player's input for one opening.
void pipeCleaners_ComPress(omObjData *obj, s32 dir) {
    dir &= 3;
    if (dir == 0) {
        D_800D5558_main[GwPlayer[obj->work[0]].pad] = 0x4000;
        D_800D20A1_main[GwPlayer[obj->work[0]].pad] = 60;
    } else if (dir == 1) {
        D_800D5558_main[GwPlayer[obj->work[0]].pad] = 0x8000;
        D_800D20A1_main[GwPlayer[obj->work[0]].pad] = 60;
    } else if (dir == 2) {
        D_800D5558_main[GwPlayer[obj->work[0]].pad] = 0x4000;
        D_800D20A1_main[GwPlayer[obj->work[0]].pad] = -60;
    } else if (dir == 3) {
        D_800D5558_main[GwPlayer[obj->work[0]].pad] = 0x8000;
        D_800D20A1_main[GwPlayer[obj->work[0]].pad] = -60;
    }
}

// Picks an opening with a target, or -1. The mode sets which states count.
s32 pipeCleaners_ComFindTarget(omObjData *obj, u32 mode) {
    s32 times[4];
    PipeCleanersTarget *target;
    s32 index;
    u32 i;

    for (i = 0; i < 4; i++) {
        times[i] = -2;
    }
    for (i = 0; i < 4; i++) {
        index = obj->work[0] * 4 + i;
        target = &pipeCleaners_Targets[index];
        switch (mode) {
            case 0:
                switch (target->state) {
                    case 2:
                        return index;
                    case 0:
                    case 1:
                    case 3:
                    case 4:
                        break;
                }
                break;
            case 1:
                switch (target->state) {
                    case 1:
                    case 2:
                        return index;
                    case 0:
                    case 3:
                    case 4:
                        break;
                }
                break;
            case 2:
                switch (target->state) {
                    case 1:
                        times[i] = -1;
                        break;
                    case 2:
                        times[i] = -1;
                        break;
                    case 3:
                        times[i] = target->frame;
                        break;
                    case 0:
                    case 4:
                        break;
                }
                break;
        }
    }
    if (mode == 2) {
        for (i = 0; i < 4; i++) {
            if ((u32)times[i] < 4) {
                return obj->work[0] * 4 + i;
            }
        }
        for (i = 0; i < 4; i++) {
            if (times[i] == -1) {
                return obj->work[0] * 4 + i;
            }
        }
    }
    return -1;
}

// Makes a COM player's input after a random wait.
void pipeCleaners_UpdateCom(omObjData *obj) {
    PipeCleanersPlayer *player;
    s32 pipe;

    pipeCleaners_ClearInput(obj->work[0]);
    player = &pipeCleaners_Players[obj->work[0]];
    if (player->state == 0) {
        if (player->comWait == 0) {
            if ((rand8() & 0xFF) % player->comActDivisor == 0) {
                pipe = pipeCleaners_ComFindTarget(obj, (u8)((rand8() & 0xFF) % 3));
                if (pipe != -1) {
                    if ((rand8() & 0xFF) % player->comAimDivisor == 0) {
                        pipeCleaners_ComPress(obj, pipe);
                    } else {
                        pipe = (rand8() & 3) + obj->work[0] * 4;
                        if ((rand8() & 0xFF) % player->comAimDivisor != 0) {
                            pipeCleaners_ComPress(obj, pipe);
                        }
                    }
                    player->comWait = (rand8() & 0xFF) % player->comWaitRange * 5;
                }
            } else {
                pipe = (rand8() & 3) + obj->work[0] * 4;
                if ((rand8() & 0xFF) % player->comAimDivisor != 0) {
                    pipeCleaners_ComPress(obj, pipe);
                }
                player->comWait = (rand8() & 0xFF) % player->comWaitRange * 5;
            }
        } else {
            player->comWait--;
        }
    }
}

// Plays a face texture animation: 0 normal, 1 win, 2 lose.
void pipeCleaners_SetFace(omObjData *obj, s32 anim) {
    s8 chr = GwPlayer[obj->work[0]].chr;

    HmfAnimKill(pipeCleaners_FaceAnims[obj->work[0]]);
    pipeCleaners_FaceAnims[obj->work[0]] = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, pipeCleaners_FaceData[obj->work[0]][(u8)anim], 0, pipeCleaners_FacePartNames[chr]);
}

// Plays one of the player's motions.
void pipeCleaners_SetMotion(omObjData *obj, s32 mot) {
    u8 attr;

    if (mot == 0) {
        attr = HmfModelData[obj->motion[0] & 0x3FFF].unk02;
        Hu3DMotionOverlaySet(obj->model[0], attr, 2);
    } else {
        Hu3DMotionCopy(obj->model[0], obj->motion[mot]);
        HmfModelData[obj->model[0]].unk06 = 0xFF;
    }
}

// Starts throwing the held item up.
void pipeCleaners_StartBucketThrow(omObjData *obj, PipeCleanersPlayer *p) {
    p->bucketPos.x = -60.0f;
    p->bucketPos.y = 150.0f;
    p->bucketPos.z = 0.0f;
    p->bucketRot = 0.0f;
    Hu3DModelAttrChange(p->obj->model[2], 0x4000, 0);
    Hu3DModelPosSet(obj->model[2], p->bucketPos.x, p->bucketPos.y, p->bucketPos.z);
    Hu3DModelRotSet(obj->model[2], p->bucketRot, 0.0f, 0.0f);
    pipeCleaners_SetMotion(p->obj, 7);
    Hu3DMotionAttrChange(p->obj->model[0], 2, 2);
    Hu3DMotionTimeSet(obj->model[0], 0.0f);
    p->state = 7;
    p->bucketState = 1;
}

const char pipeCleaners_PartName301[] = "c301l_0_DEF";

const char pipeCleaners_PartName300[] = "c300l_0_DEF";

const char pipeCleaners_PartName005[] = "c005l_0_DEF";

const char pipeCleaners_PartName004[] = "c004l_0_DEF";

const char pipeCleaners_PartName003[] = "c003l_0_DEF";

const char pipeCleaners_PartName002[] = "c002l_0_DEF";

const char pipeCleaners_PartName001[] = "c001l_0_DEF";

const char pipeCleaners_PartName000[] = "c000l_0_DEF";

// Moves the thrown item up while it spins.
void pipeCleaners_UpdateBucketThrow(omObjData *obj, PipeCleanersPlayer *p) {
    p->bucketPos.y += 10.0;
    p->bucketRot += 46.0;
    Hu3DModelPosSet(obj->model[2], p->bucketPos.x, p->bucketPos.y, p->bucketPos.z);
    Hu3DModelRotSet(obj->model[2], p->bucketRot, 0.0f, 0.0f);
    if (p->bucketPos.y >= 240.0) {
        p->bucketState = 2;
    }
}

// Hides the thrown item.
void pipeCleaners_HideBucket(omObjData *obj, PipeCleanersPlayer *player) {
    Hu3DModelAttrChange(player->obj->model[2], 4, 4);
    player->bucketState = 3;
}

// Win motion, voice and face.
void pipeCleaners_PlayWin(PipeCleanersPlayer *player) {
    s32 voice = D_800A178C_main[GwPlayer[player->obj->work[0]].chr][0];

    pipeCleaners_SetMotion(player->obj, 5);
    Hu3DMotionAttrChange(player->obj->model[0], 2, 2);
    Hu3DMotionTimeSet(player->obj->model[0], 0.0f);
    player->state = 5;
    CharVoicePlay(voice | 0x2F);
    pipeCleaners_SetFace(player->obj, 1);
}

// Lose motion and face.
void pipeCleaners_PlayLose(PipeCleanersPlayer *player) {
    pipeCleaners_SetMotion(player->obj, 6);
    Hu3DMotionAttrChange(player->obj->model[0], 2, 2);
    Hu3DMotionTimeSet(player->obj->model[0], 0.0f);
    player->state = 6;
    pipeCleaners_SetFace(player->obj, 2);
}

// Starts a swing from the stick and button.
void pipeCleaners_CheckSwing(omObjData *obj) {
    PipeCleanersPlayer *player = &pipeCleaners_Players[obj->work[0]];

    if (D_800D20A1_main[GwPlayer[obj->work[0]].pad] > 50 && (D_800D5558_main[GwPlayer[obj->work[0]].pad] & 0x8000)) {
        pipeCleaners_SetMotion(obj, 1);
        player->state = 2;
    } else if (D_800D20A1_main[GwPlayer[obj->work[0]].pad] < -50 && (D_800D5558_main[GwPlayer[obj->work[0]].pad] & 0x8000)) {
        pipeCleaners_SetMotion(obj, 3);
        player->state = 4;
    } else if (D_800D20A1_main[GwPlayer[obj->work[0]].pad] > 50 && (D_800D5558_main[GwPlayer[obj->work[0]].pad] & 0x4000)) {
        pipeCleaners_SetMotion(obj, 2);
        player->state = 1;
    } else if (D_800D20A1_main[GwPlayer[obj->work[0]].pad] < -50 && (D_800D5558_main[GwPlayer[obj->work[0]].pad] & 0x4000)) {
        pipeCleaners_SetMotion(obj, 4);
        player->state = 3;
    }
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    Hu3DMotionTimeSet(obj->model[0], 0.0f);
}

// Resizes the player's shadow during a swing.
void pipeCleaners_UpdateShadow(omObjData *obj, u16 kind, f32 dist, s32 level) {
    f32 base = 1.0f;
    f32 div = 1.0f;

    if (level < 3) {
        div = 40.0f;
        base = 0.5f;
    } else {
        switch (kind) {
            case 0:
            case 2:
            case 7:
                div = 50.0f;
                base = 0.6f;
                break;
            case 5:
                if (level == 3) {
                    case 1:
                    case 4:
                    case 6:
                        div = 0.0f;
                        base = 1.0f;
                } else {
                    case 3:
                        div = 100.0f;
                        base = 0.8f;
                }
                break;
        }
    }
    if (div == 0.0f) {
        Hu3DModelScaleSet(obj->model[1], base, 1.0f, base);
    } else if (dist < 20.0f) {
        Hu3DModelScaleSet(obj->model[1], base + (20.0f - dist) / div, 1.0f, base + (20.0f - dist) / div);
    } else {
        Hu3DModelScaleSet(obj->model[1], base + (dist - 20.0f) / div, 1.0f, base + (dist - 20.0f) / div);
    }
}

// Scores a hit at frame 16 and ends the swing.
void pipeCleaners_UpdateSwing(omObjData *obj) {
    PipeCleanersPlayer *player = &pipeCleaners_Players[obj->work[0]];
    PipeCleanersTarget *target;
    s32 pipe;
    f32 time;

    target = &pipeCleaners_Targets[obj->work[0] * 4 + (player->state - 1)];
    time = HmfModelData[obj->model[0]].unk40;
    if (time == 16.0f) {
        if (target->state != 0 && target->state != 4) {
            target->nextState = 4;
            target->startedF = 0;
            pipeCleaners_StartHitEffect(obj->work[0] * 4 + (player->state - 1));
            HuAudFXPlay(0x436);
            HuAudFXPlayPlayerChecked(0x437, obj->work[0]);
            Hu3DMotionAttrChange(obj->model[0], 4, 4);
            player->score++;
            if (!(GwPlayer[obj->work[0]].stat & 1)) {
                omVibrate(obj->work[0], 10, 0, 10);
            }
        }
    } else if (HmfModelData[obj->model[0]].unk40 == 0.0f) {
        pipeCleaners_SetMotion(obj, 0);
        Hu3DMotionAttrChange(obj->model[0], 2, 2);
        Hu3DMotionTimeSet(obj->model[0], 0.0f);
        player->state = 0;
    }
    pipeCleaners_UpdateShadow(obj, GwPlayer[obj->work[0]].chr, time, player->state);
}

// Holds the win motion near its end.
void pipeCleaners_UpdateWinPose(omObjData *obj) {
    s16 model = obj->model[0];

    if (HmfModelData[model].unk40 == D_800CCF58_main[HmfModelData[model].unk02].unk02 - 2) {
        Hu3DMotionAttrChange(model, 1, 1);
    }
}

// Holds the lose motion near its end.
void pipeCleaners_UpdateLosePose(omObjData *obj) {
    s16 model = obj->model[0];

    if (HmfModelData[model].unk40 == D_800CCF58_main[HmfModelData[model].unk02].unk02 - 2) {
        Hu3DMotionAttrChange(model, 1, 1);
    }
}

// Runs one player's current state and the item throw.
void pipeCleaners_UpdatePlayer(omObjData *obj) {
    PipeCleanersPlayer *player;

    if (GwPlayer[obj->work[0]].stat & 1) {
        pipeCleaners_UpdateCom(obj);
    }
    if (pipeCleaners_GamePhase != 2) {
        pipeCleaners_ClearInput(obj->work[0]);
    }
    player = &pipeCleaners_Players[obj->work[0]];
    switch (player->state) {
        case 0:
            pipeCleaners_CheckSwing(obj);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            pipeCleaners_UpdateSwing(obj);
            break;
        case 5:
            pipeCleaners_UpdateWinPose(obj);
            break;
        case 6:
            pipeCleaners_UpdateLosePose(obj);
            break;
    }
    if (pipeCleaners_GamePhase == 4) {
        switch (player->bucketState) {
            case 0:
                pipeCleaners_StartBucketThrow(obj, player);
                break;
            case 1:
                pipeCleaners_UpdateBucketThrow(obj, player);
                break;
            case 2:
                pipeCleaners_HideBucket(obj, player);
                pipeCleaners_ShowBurst(obj->work[0]);
                break;
        }
    }
}

// Creates one player, their faces, motions and COM settings.
void pipeCleaners_InitPlayer(omObjData *obj) {
    PipeCleanersPlayer *player;
    s32 chr;
    s32 body;
    s32 difficulty;
    s32 i;

    player = &pipeCleaners_Players[obj->work[0]];
    player->state = 0;
    player->obj = obj;
    player->score = 0;
    player->rank = 0;
    player->bucketState = 0;
    player->bucketRot = 0.0f;
    player->unused18 = 0;
    player->bucketPos.x = player->bucketPos.y = player->bucketPos.z = 0.0f;
    chr = GwPlayer[obj->work[0]].chr;
    body = D_800A178C_main[(u16)chr][0];
    obj->model[0] = ModelRead3(body | D_800A1794_main[(u16)chr][0], 0x2A9);
    for (i = 0; i < 3; i++) {
        pipeCleaners_FaceData[obj->work[0]][i] = DataRead(body | pipeCleaners_FaceFiles[(u16)chr][i]);
    }
    pipeCleaners_FaceAnims[obj->work[0]] = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, pipeCleaners_FaceData[obj->work[0]][0], 0, pipeCleaners_FacePartNames[chr]);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0x18));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 0x68));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 0x69));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0x6A));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x6B));
    MotionRead(obj, 5, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 6, HuCharDataIdGet(chr, 0x36));
    MotionRead(obj, 7, HuCharDataIdGet(chr, 0));
    pipeCleaners_SetMotion(obj, 0);
    obj->model[1] = ModelRead(0, 0xC9);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 10.0f, 50.0f);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->model[2] = ModelRead3(0x480003, 0x299);
    Hu3DModelAttrChange(obj->model[2], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[2], obj->model[0], "item_hook");
    Hu3DModelCameraSet(obj->model[0], 1 << obj->work[0]);
    Hu3DModelCameraSet(obj->model[1], 1 << obj->work[0]);
    Hu3DModelCameraSet(obj->model[2], 1 << obj->work[0]);
    difficulty = GwPlayer[obj->work[0]].cpu_difficulty;
    player->comActDivisor = pipeCleaners_ComSettings[difficulty][0];
    player->comAimDivisor = pipeCleaners_ComSettings[difficulty][1];
    player->comWaitRange = pipeCleaners_ComSettings[difficulty][2];
    player->comWait = rand8() % player->comWaitRange * 5;
    obj->func = pipeCleaners_UpdatePlayer;
}

// Adds the four players.
void pipeCleaners_CreatePlayers(void) {
    s32 type = 0;
    s16 i;

    for (i = 0; i < 4; i++) {
        switch (i) {
            case 0:
                type = 0;
                break;
            case 1:
                type = 1;
                break;
            case 2:
                type = 2;
                break;
            case 3:
                type = 3;
                break;
        }
        omAddObj(300, 9, 60, -1, pipeCleaners_InitPlayer)->work[0] = (u16)type;
    }
}

// Puts a target back in its opening.
void pipeCleaners_HideTarget(omObjData *obj) {
    s32 index = obj->work[0];
    PipeCleanersPipe *pos = &pipeCleaners_PipePos[index & 3];
    PipeCleanersTarget *target = &pipeCleaners_Targets[index];

    if (target->startedF == 0) {
        target->startedF = 1;
        obj->trans.x = pos->x;
        obj->trans.y = pos->y;
        obj->trans.z = pos->z;
        Hu3DMotionCopy(obj->model[0], obj->motion[0]);
        Hu3DMotionTimeSet(obj->model[0], 0.0f);
        Hu3DMotionAttrChange(obj->model[0], 1, 1);
        Hu3DModelScaleSet(obj->model[0], 0.1f, 0.1f, 0.1f);
        HmfAnimBankSet(((s16 *)obj->work)[3], 0);
    }
}

// Moves a target out of its opening.
void pipeCleaners_TargetComeOut(omObjData *obj) {
    PipeCleanersTarget *target = &pipeCleaners_Targets[obj->work[0]];

    if (target->startedF == 0) {
        target->startedF = 1;
        target->frame = 0;
        Hu3DMotionCopy(obj->model[0], obj->motion[0]);
        Hu3DMotionAttrChange(obj->model[0], 2, 2);
        Hu3DMotionTimeSet(obj->model[0], 0.0f);
        Hu3DModelScaleSet(obj->model[0], 1.0f, 1.0f, 1.0f);
        HmfAnimTimeSet(((s16 *)obj->work)[3], 0);
        HmfAnimFlagSet(((s16 *)obj->work)[3], 1, 0);
    }
    obj->trans.y += pipeCleaners_TargetSteps[target->frame] * pipeCleaners_PipePos[obj->work[0] & 3].dir;
    if (target->frame == 14) {
        Hu3DMotionAttrChange(obj->model[0], 1, 1);
        switch (target->type) {
            case 0:
            case 2:
                target->nextState = 2;
                break;
            case 1:
                target->nextState = 3;
                break;
        }
        target->startedF = 0;
    }
    target->frame++;
}

// Keeps a target out for a while.
void pipeCleaners_TargetWait(omObjData *obj) {
    PipeCleanersTarget *target = &pipeCleaners_Targets[obj->work[0]];
    s32 end;

    if (target->startedF == 0) {
        target->startedF = 1;
        target->frame = 0;
        Hu3DMotionAttrChange(obj->model[0], 1, 1);
        Hu3DModelScaleSet(obj->model[0], 1.0f, 1.0f, 1.0f);
    }
    end = 0x77;
    if (target->type == 0) {
        end = 0x1D;
    }
    if (target->frame == end) {
        target->nextState = 3;
        target->startedF = 0;
    }
    target->frame++;
}

// Pulls a target back in.
void pipeCleaners_TargetGoBack(omObjData *obj) {
    PipeCleanersTarget *target = &pipeCleaners_Targets[obj->work[0]];
    s32 done;

    if (target->startedF == 0) {
        target->startedF = 1;
        target->frame = 0;
        if (target->hitF == 0) {
            Hu3DMotionCopy(obj->model[0], obj->motion[0]);
            Hu3DMotionAttrChange(obj->model[0], 4, 4);
            Hu3DMotionTimeSet(obj->model[0], 30.0f);
            Hu3DModelScaleSet(obj->model[0], 1.0f, 1.0f, 1.0f);
            HmfAnimBankSet(((s16 *)obj->work)[3], 1);
        }
    }
    obj->trans.y -= pipeCleaners_TargetSteps[target->frame] * pipeCleaners_PipePos[obj->work[0] & 3].dir;
    done = 0;
    if (pipeCleaners_PipePos[obj->work[0] & 3].dir == -1) {
        if (obj->trans.y >= pipeCleaners_PipePos[obj->work[0] & 3].y) {
            done = 1;
        }
    } else {
        if (obj->trans.y <= pipeCleaners_PipePos[obj->work[0] & 3].y) {
            done = 1;
        }
    }
    if (target->frame >= 14 || done) {
        Hu3DMotionAttrChange(obj->model[0], 1, 1);
        Hu3DModelScaleSet(obj->model[0], 0.1f, 0.1f, 0.1f);
        target->nextState = 0;
        target->startedF = 0;
        target->hitF = 0;
    }
    target->frame++;
}

// Plays the hit motion, then sends the target back.
void pipeCleaners_TargetHit(omObjData *obj) {
    PipeCleanersTarget *target = &pipeCleaners_Targets[obj->work[0]];

    if (target->startedF == 0) {
        target->startedF = 1;
        target->frame = 0;
        Hu3DMotionCopy(obj->model[0], obj->motion[1]);
        Hu3DMotionAttrChange(obj->model[0], 2, 2);
        Hu3DMotionTimeSet(obj->model[0], 0.0f);
        Hu3DModelScaleSet(obj->model[0], 1.0f, 1.0f, 1.0f);
        HmfAnimBankSet(((s16 *)obj->work)[3], 2);
        target->nextState = 3;
        target->startedF = 0;
        target->hitF = 1;
    }
    target->frame++;
}

// Takes up the next state and runs it.
void pipeCleaners_UpdateTarget(omObjData *obj) {
    PipeCleanersTarget *target = &pipeCleaners_Targets[obj->work[0]];

    switch (target->state = target->nextState) {
        case 0:
            pipeCleaners_HideTarget(obj);
            break;
        case 1:
            pipeCleaners_TargetComeOut(obj);
            break;
        case 2:
            pipeCleaners_TargetWait(obj);
            break;
        case 3:
            pipeCleaners_TargetGoBack(obj);
            break;
        case 4:
            pipeCleaners_TargetHit(obj);
            break;
    }
}

// Creates one target.
void pipeCleaners_InitTarget(omObjData *obj) {
    PipeCleanersTarget *target = &pipeCleaners_Targets[obj->work[0]];
    void *data;
    s16 anim;

    obj->model[0] = ModelRead3(0x480006, 0x289);
    MotionRead(obj, 0, 0x480007);
    MotionRead(obj, 1, 0x480008);
    if (obj->work[0] == 0) {
        data = DataRead(0x480009);
        anim = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "s239_001_DEF");
        pipeCleaners_TargetAnim = anim;
        obj->work[1] = anim;
        HuMemMemoryFreePerm(data);
    } else {
        obj->work[1] = HmfAnimLink(HmfModelData[obj->model[0]].hmf, pipeCleaners_TargetAnim, 0, "s239_001_DEF");
    }
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    HmfAnimTimeSet(((s16 *)obj->work)[3], 0);
    HmfAnimFlagSet(((s16 *)obj->work)[3], 1, 1);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    target->obj = (s32)obj;
    target->state = 0;
    target->nextState = 0;
    target->frame = 0;
    target->startedF = 0;
    target->type = 0;
    target->hitF = 0;
    obj->trans.x = pipeCleaners_PipePos[obj->work[0] & 3].x;
    obj->trans.y = pipeCleaners_PipePos[obj->work[0] & 3].y;
    obj->trans.z = pipeCleaners_PipePos[obj->work[0] & 3].z;
    obj->rot.z = pipeCleaners_PipePos[obj->work[0] & 3].rot;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 1 << (obj->work[0] >> 2));
    obj->func = pipeCleaners_UpdateTarget;
}

// Adds the 16 targets.
void pipeCleaners_CreateTargets(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        omAddObj(0xc8, 1, 2, -1, pipeCleaners_InitTarget)->work[0] = i;
    }
}

// Makes each player's random spawn pattern.
void pipeCleaners_MakePatterns(void) {
    s32 pattern[26];
    s32 last;
    s32 bonus;
    s32 pos;
    s32 dir;
    s32 step;
    u32 i;
    u32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 60; j++) {
            pipeCleaners_Patterns[i][j] = -1;
        }
    }
    bonus = 0;
    for (j = 0; j < 26; j++) {
        pattern[j] = -1;
    }
    for (i = 0; i < 4; i++) {
        last = (u8)((rand8() & 0xFF) % 22) + 3;
        for (j = 0; j < 25; j++) {
            pattern[j] = rand8() & 3;
            if ((j & 1) && pattern[j] == pattern[j - 1]) {
                j--;
            } else {
                if ((j & 3) == 0) {
                    step = (u8)((rand8() & 0xFF) % 3) + 1;
                    bonus = j + step;
                }
                if (j == bonus) {
                    pattern[j] += 4;
                }
                pos = j * 2 + (rand8() & 1);
                pipeCleaners_Patterns[i][pos] = pattern[j];
                if (j == last) {
                    do {
                        dir = rand8() & 3;
                    } while (dir == pipeCleaners_Patterns[i][pos - 1] || dir == pipeCleaners_Patterns[i][pos - 2] || dir == pipeCleaners_Patterns[i][pos - 3]);
                    if (pos & 1) {
                        pipeCleaners_Patterns[i][pos - 1] = dir;
                    } else {
                        pipeCleaners_Patterns[i][pos + 1] = dir;
                    }
                }
            }
        }
    }
}

// Brings out targets from the patterns as time passes.
void pipeCleaners_SpawnTargets(void) {
    PipeCleanersTarget *target;
    s32 i;
    s32 j;
    s32 row;
    s32 col;
    s32 frame;
    s32 kind;

    if (pipeCleaners_Timer >= 900) {
        return;
    }
    if (pipeCleaners_Timer < 89) {
        return;
    }
    if (pipeCleaners_Timer == 89) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                target = &pipeCleaners_Targets[i * 4 + j];
                target->type = 2;
                target->nextState = 1;
                target->startedF = 0;
            }
        }
    } else {
        frame = pipeCleaners_Timer % 15;
        col = pipeCleaners_Timer / 15;
        row = 59 - col;
        if (frame == 14) {
            for (i = 0; i < 4; i++) {
                kind = pipeCleaners_Patterns[i][row];
                if (kind == -1) {
                    continue;
                }
                j = kind & 3;
                kind /= 4;
                target = &pipeCleaners_Targets[i * 4 + j];
                if (target->state != 0) {
                    for (j = 0; j < 4; j++) {
                        target = &pipeCleaners_Targets[i * 4 + j];
                        if (target->state == 0) {
                            break;
                        }
                    }
                }
                if (target->state == 0) {
                    if (kind == 0) {
                        target->type = 0;
                    } else {
                        target->type = 1;
                    }
                    target->nextState = 1;
                    target->startedF = 0;
                }
            }
        }
    }
}

// Grows a score sprite to full size. Both values of grow do the same.
void pipeCleaners_GrowSprite(PipeCleanersSprite *p, s32 grow) {
    if (grow != 0) {
        if (p->scale < 1.0f) {
            p->scale += 0.1;
            if (p->scale >= 1.0f) {
                p->scale = 1.0f;
            }
        } else {
            p->scale = 1.0f;
        }
    } else if (p->scale < 1.0f) {
        p->scale += 0.1;
        if (p->scale >= 1.0f) {
            p->scale = 1.0f;
        }
    } else {
        p->scale = 1.0f;
    }
    espScaleSet(p->sprite.half.id, p->scale, p->scale);
}

// Shrinks and fades a score sprite.
void pipeCleaners_ShrinkSprite(PipeCleanersSprite *p, s32 mode) {
    /* Both arms are the same, which is needed to match. */
    if (mode != 0) {
        p->scale -= 0.1;
    } else {
        p->scale -= 0.1;
    }
    if (p->scale <= 0.1) {
        p->scale = 0.1f;
    }
    espScaleSet(p->sprite.half.id, p->scale, p->scale);
    if (p->alpha > 20.0f) {
        p->alpha -= 25.5;
    } else {
        p->alpha = 1.0f;
    }
    espTPLvlSet(p->sprite.half.id, p->alpha);
}

// Shows the scores after a spinning number roll.
void pipeCleaners_UpdateScores(omObjData *obj) {
    PipeCleanersPlayer *player;
    PipeCleanersSprite *sprite;
    s32 i;

    if (pipeCleaners_GamePhase != 5) {
        for (i = 0; i < 16; i++) {
            sprite = &pipeCleaners_ScoreSprites[0][i];
            espDispOff(sprite->sprite.half.id);
            sprite->activeF = 0;
        }
        pipeCleaners_ScoreTimer = 16;
        pipeCleaners_ScorePhase = 0;
        return;
    }
    for (i = 0; i < 16; i++) {
        sprite = &pipeCleaners_ScoreSprites[0][i];
        if (sprite->activeF == 0) {
            sprite->activeF = 1;
            sprite->scale = 0.0f;
            sprite->alpha = 255.0f;
            sprite->number = 0;
        }
    }
    if (pipeCleaners_ScoreTimer > 0) {
        pipeCleaners_ScoreTimer--;
        if (pipeCleaners_ScorePhase == 2 && pipeCleaners_RollSound == -1) {
            pipeCleaners_RollSound = HuAudFXPlay(0x3EC);
        }
    } else {
        pipeCleaners_ScorePhase++;
        switch (pipeCleaners_ScorePhase) {
            case 1:
                pipeCleaners_ScoreTimer = 15;
                break;
            case 2:
                if (pipeCleaners_RollSound == -1) {
                    pipeCleaners_RollSound = HuAudFXPlay(0x3EC);
                }
                pipeCleaners_ScoreTimer = 60;
                break;
            case 3:
                HuAudFXPlay(0x3ED);
                pipeCleaners_ScoreTimer = 30;
                break;
            case 4:
                pipeCleaners_ScoreTimer = 16;
                break;
        }
    }
    for (i = 0; i < 4; i++) {
        player = &pipeCleaners_Players[i];
        sprite = &pipeCleaners_ScoreSprites[i][0];
        espDispOn(sprite->sprite.half.id);
        switch (pipeCleaners_ScorePhase) {
            case 0:
                pipeCleaners_GrowSprite(sprite, 1);
                break;
            case 1:
            case 2:
            case 3:
                break;
            case 4:
                pipeCleaners_ShrinkSprite(sprite, 1);
                break;
        }
        sprite = &pipeCleaners_ScoreSprites[i][1];
        espDispOn(sprite->sprite.half.id);
        switch (pipeCleaners_ScorePhase) {
            case 0:
                pipeCleaners_GrowSprite(sprite, 0);
                break;
            case 1:
            case 2:
            case 3:
                break;
            case 4:
                pipeCleaners_ShrinkSprite(sprite, 0);
                break;
        }
        sprite = &pipeCleaners_ScoreSprites[i][2];
        espImageSet(sprite->sprite.half.id, sprite->number / 10);
        espDispOn(sprite->sprite.half.id);
        switch (pipeCleaners_ScorePhase) {
            case 0:
                pipeCleaners_GrowSprite(sprite, 0);
                break;
            case 1:
                break;
            case 2:
                sprite->number = (u8)(rand8() % 100);
                break;
            case 3:
                sprite->number = player->score;
                break;
            case 4:
                pipeCleaners_ShrinkSprite(sprite, 0);
                break;
        }
        sprite = &pipeCleaners_ScoreSprites[i][3];
        espImageSet(sprite->sprite.half.id, sprite->number % 10);
        espDispOn(sprite->sprite.half.id);
        switch (pipeCleaners_ScorePhase) {
            case 0:
                pipeCleaners_GrowSprite(sprite, 0);
                break;
            case 1:
                break;
            case 2:
                sprite->number = (u8)(rand8() % 100);
                break;
            case 3:
                sprite->number = player->score;
                break;
            case 4:
                pipeCleaners_ShrinkSprite(sprite, 0);
                break;
        }
    }
}

// Creates the score sprites.
void pipeCleaners_InitScores(omObjData *obj) {
    PipeCleanersSprite *sprite;
    s32 icon;
    s32 cross;
    s32 digit;
    s32 i;

    icon = espFileLoad(0x48000B);
    cross = espFileLoad(0x21001B);
    digit = espFileLoad(0x2E);
    for (i = 0; i < 4; i++) {
        sprite = &pipeCleaners_ScoreSprites[i][0];
        sprite->sprite.word = InitEspriteSlot(icon, 0, 0);
        espAttrSet(sprite->sprite.half.id, 0x1000);
        espScaleSet(sprite->sprite.half.id, 1.0f, 1.0f);
        espPosSet(sprite->sprite.half.id, pipeCleaners_ScorePos[i][0] - 30, pipeCleaners_ScorePos[i][1]);
        espDispOff(sprite->sprite.half.id);
        sprite = &pipeCleaners_ScoreSprites[i][1];
        sprite->sprite.word = InitEspriteSlot(cross, 0, 0);
        espAttrSet(sprite->sprite.half.id, 0x1000);
        espScaleSet(sprite->sprite.half.id, 2.0f, 2.0f);
        espPosSet(sprite->sprite.half.id, pipeCleaners_ScorePos[i][0], pipeCleaners_ScorePos[i][1]);
        espDispOff(sprite->sprite.half.id);
        sprite = &pipeCleaners_ScoreSprites[i][2];
        sprite->sprite.word = InitEspriteSlot(digit, 0, 0);
        espAttrSet(sprite->sprite.half.id, 0x1000);
        espScaleSet(sprite->sprite.half.id, 1.0f, 1.0f);
        espPosSet(sprite->sprite.half.id, pipeCleaners_ScorePos[i][0] + 20, pipeCleaners_ScorePos[i][1]);
        espDispOff(sprite->sprite.half.id);
        sprite = &pipeCleaners_ScoreSprites[i][3];
        sprite->sprite.word = InitEspriteSlot(digit, 0, 0);
        espAttrSet(sprite->sprite.half.id, 0x1000);
        espScaleSet(sprite->sprite.half.id, 1.0f, 1.0f);
        espPosSet(sprite->sprite.half.id, pipeCleaners_ScorePos[i][0] + 40, pipeCleaners_ScorePos[i][1]);
        espDispOff(sprite->sprite.half.id);
    }
    obj->func = pipeCleaners_UpdateScores;
}

// Adds the score display object.
void pipeCleaners_CreateScores(void) {
    omAddObj(600, 1, 0, -1, pipeCleaners_InitScores);
}

// Ranks the players by score.
void pipeCleaners_RankPlayers(void) {
    u16 scores[4];
    u16 tmp;
    u16 used;
    s16 i;
    s16 j;

    for (j = 0; j < 4; j++) {
        scores[j] = pipeCleaners_Players[j].score;
    }
    for (i = 0; i < 3; i++) {
        for (j = 3; j > i; j--) {
            if (scores[j] > scores[j - 1]) {
                tmp = scores[j];
                scores[j] = scores[j - 1];
                scores[j - 1] = tmp;
            }
        }
    }
    used = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            PipeCleanersPlayer *player = &pipeCleaners_Players[j];

            if (!((used >> j) & 1) && player->score == scores[i]) {
                player->rank = i;
                used |= 1 << j;
            }
        }
    }
}

// Pays the winners and shows the finish message.
void pipeCleaners_ShowResults(void) {
    s32 winners[4];
    PipeCleanersPlayer *player;
    s32 i;
    u32 count;

    for (i = 0; i < 4; i++) {
        winners[i] = 0;
    }
    for (i = 1; i < 4; i++) {
        if (pipeCleaners_Players[i].score != pipeCleaners_Players[0].score) {
            break;
        }
    }
    count = 0;
    if (i == 4) {
        count = 4;
        if (pipeCleaners_Players[0].score == 0) {
            count = 0;
            for (i = 0; i < 4; i++) {
                player = &pipeCleaners_Players[i];
                pipeCleaners_PlayLose(player);
                GwPlayer[player->obj->work[0]].bonusCoin = 0;
            }
        } else {
            for (i = 0; i < 4; i++) {
                player = &pipeCleaners_Players[i];
                winners[i] = GwPlayer[player->obj->work[0]].chr;
                pipeCleaners_PlayWin(player);
                GwPlayer[player->obj->work[0]].bonusCoin = 10;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            player = &pipeCleaners_Players[i];
            if (pipeCleaners_Players[i].rank == 0) {
                winners[count++] = GwPlayer[player->obj->work[0]].chr;
                pipeCleaners_PlayWin(player);
                GwPlayer[player->obj->work[0]].bonusCoin = 10;
            } else {
                pipeCleaners_PlayLose(player);
                GwPlayer[player->obj->work[0]].bonusCoin = 0;
            }
        }
    }
    switch (count) {
        case 0:
            GMesCreate(0x20);
            HuAudSeqPlay(0x6C);
            break;
        case 1:
            GMesCreate(0x16, winners[0]);
            HuAudSeqPlay(0x65);
            break;
        case 2:
            GMesCreate(0x1E, winners[0], winners[1]);
            HuAudSeqPlay(0x66);
            break;
        case 3:
            GMesCreate(0x22, winners[0], winners[1], winners[2]);
            HuAudSeqPlay(0x66);
            break;
        case 4:
            GMesCreate(0x23, winners[0], winners[1], winners[2], winners[3]);
            HuAudSeqPlay(0x66);
            break;
    }
}

// Sets the four cameras once.
void pipeCleaners_InitCameraViews(void) {
    u32 i;

    if (pipeCleaners_CameraSetF == 0) {
        pipeCleaners_CameraSetF = 1;
        for (i = 0; i < 4; i++) {
            CZoomM[i] = 1500.0f;
            CRotM[i].x = 357.631f;
            CRotM[i].y = 0.0f;
            CRotM[i].z = 0.0f;
            CenterM[i].x = 0.0f;
            CenterM[i].y = 160.0f;
            CenterM[i].z = -30.0f;
        }
    }
}

// Frees the face data and leaves the overlay.
void pipeCleaners_Exit(omObjData *obj) {
    u8 i;
    u8 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            DataClose(pipeCleaners_FaceData[i][j]);
        }
        HmfAnimKill(pipeCleaners_FaceAnims[i]);
    }
    osViBlack(0);
    omOvlReturnEx(1);
}

// Waits for the fade out.
void pipeCleaners_WaitExitFade(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = pipeCleaners_Exit;
    }
}

// Fades out when practice is quit.
void pipeCleaners_CheckPracticeQuit(omObjData *obj) {
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 20);
        obj->func = pipeCleaners_WaitExitFade;
        HuAudSeqFadeOut(30);
        HuAudFXFadeOutAll(30);
    }
}

// Start message, timer, finish and results.
void pipeCleaners_UpdateGame(omObjData *obj) {
    switch (pipeCleaners_GamePhase) {
        case 0:
            GMesCreate(3);
            pipeCleaners_GamePhase = 1;
            break;
        case 1:
            if (++pipeCleaners_StartTimer == 13) {
                HuAudSeqPlay(0x36);
            }
            if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
                pipeCleaners_GamePhase = 2;
                GMesCreate(0x1A, 30, 160, 28);
                pipeCleaners_Timer = 901;
            }
            break;
        case 2:
            pipeCleaners_SpawnTargets();
            if (pipeCleaners_Timer > 0) {
                pipeCleaners_Timer--;
                GMesTimerValueSet((pipeCleaners_Timer + 29) / 30);
            } else {
                GMesTimerEnd();
                pipeCleaners_Timer = 15;
                pipeCleaners_GamePhase = 3;
            }
            break;
        case 3:
            if (--pipeCleaners_Timer == 0) {
                GMesCreate(0xE);
                HuAudSeqFadeOut(120);
                pipeCleaners_GamePhase = 4;
            }
            break;
        case 4:
            if (GMesStatGet() == 0) {
                pipeCleaners_RankPlayers();
                pipeCleaners_Timer = 135;
                pipeCleaners_GamePhase = 5;
            }
            break;
        case 5:
            if (--pipeCleaners_Timer == 0) {
                pipeCleaners_Timer = 1;
                pipeCleaners_GamePhase = 6;
            }
            break;
        case 6:
            if (--pipeCleaners_Timer == 0) {
                pipeCleaners_ShowResults();
                pipeCleaners_GamePhase = 7;
            }
            break;
        case 7:
            if (pipeCleaners_ExitWaitF == 0) {
                if (GMesStatGet() & 2) {
                    pipeCleaners_ExitWaitF = 1;
                    pipeCleaners_Timer = 20;
                }
            } else if (--pipeCleaners_Timer <= 0) {
                WipeCreateOut(0, 20);
                obj->func = pipeCleaners_WaitExitFade;
            }
            break;
    }
    pipeCleaners_InitCameraViews();
}

// Creates all the game's objects.
void pipeCleaners_InitGame(omObjData *obj) {
    WipeCreateIn(0xFF, 16);
    pipeCleaners_CreateFrames();
    pipeCleaners_CreateScenery();
    pipeCleaners_CreateTargets();
    pipeCleaners_CreateHitEffects();
    pipeCleaners_CreatePlayers();
    pipeCleaners_MakePatterns();
    pipeCleaners_CreateScores();
    pipeCleaners_CreateBursts();
    pipeCleaners_GamePhase = 0;
    obj->func = pipeCleaners_UpdateGame;
}

// Does nothing.
void pipeCleaners_EmptyStub(void) {
}

// Sets up the four split screen views.
void pipeCleaners_InitViewports(void) {
    omObjData *obj;
    s32 i;

    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 4;
    omSetStatBit(obj, 0xA0);
    omCameraInit(4);
    omCameraViewAddMulti(4);
    for (i = 0; i < 4; i++) {
        ScissorSet(i, pipeCleaners_Views[i].scissor[0], pipeCleaners_Views[i].scissor[1], pipeCleaners_Views[i].scissor[2], pipeCleaners_Views[i].scissor[3]);
        ViewportSet(i, pipeCleaners_Views[i].viewport[0], pipeCleaners_Views[i].viewport[1], pipeCleaners_Views[i].viewport[2], pipeCleaners_Views[i].viewport[3], pipeCleaners_Views[i].viewport[4], pipeCleaners_Views[i].viewport[5]);
        Hu3DCamSetPerspective(i, pipeCleaners_Views[i].fov, 80.0f, 8000.0f);
    }
}

// Sets up the system, lights and first objects.
void pipeCleaners_Init(void) {
    Hu3DAnimInit(0x32);
    HmfSprInit(0x32);
    omInitObjMan(0x3C, 0);
    omSysObjInit();
    pipeCleaners_InitViewports();
    HmfLightMaxSet(1);
    HmfLightMaxSet(2);
    HmfLightColorSet(0, 0x90, 0x90, 0x90);
    HmfLightDirSet(0, 0.0f, 90.0f, 560.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, 0.0f, 90.0f, 560.0f);
    HmfLightColorSet(2, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(2, 0.0f, 90.0f, 560.0f);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    GMesPreload(pipeCleaners_PreloadChars, 0);
    GMesPreload(pipeCleaners_PreloadChars, 1);
    omAddObj(0x3E8, 0, 0, -1, pipeCleaners_InitGame);
    omAddObj(0x3E8, 0, 0, -1, pipeCleaners_CheckPracticeQuit);
    pipeCleaners_ClearFrames();
}

const s16 pipeCleaners_PreloadChars[] = { -32160, -32159, -32158, 0 };
