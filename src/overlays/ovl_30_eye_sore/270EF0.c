#include "common.h"
#include "eyeSore.h"

// Overlay entry.
void eyeSore_OverlayMain(void) {
    eyeSore_Init();
}

// Adds to an angle and wraps it to 0-360.
f32 eyeSore_WrapAngle(f32 angle, f32 delta) {
    angle += delta;
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Random number below a limit, cut to a byte.
s32 eyeSore_RandomByte(s32 limit) {
    return ((u32)((rand8() & 0xFF) * limit) >> 8) & 0xFF;
}

// Clears the object pool.
void eyeSore_ClearPool(void) {
    EyeSorePoolSlot *work;
    u32 i;

    for (i = 0, work = eyeSore_Pool; i < 50; i++, work++) {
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
        work->unused_40 = -1;
        work->unused_42 = -1;
        work->unused_44.x = work->unused_44.y = work->unused_44.z = 0.0f;
        work->unused_50.x = work->unused_50.y = work->unused_50.z = 0.0f;
        work->unused_5C.x = work->unused_5C.y = work->unused_5C.z = 0.0f;
        work->unused_68 = 0.0f;
        work->unused_6C = 0.0f;
        work->unused_70 = 0.0f;
        work->unused_74 = 0.0f;
        work->unused_78.x = work->unused_78.y = work->unused_78.z = 0.0f;
    }
}

// Clears one player's controller input. Nothing in this overlay calls it.
void eyeSore_ClearInput(s32 playerNo) {
    D_800CDA7C_main[GwPlayer[playerNo].pad] = 0;
    D_800D5558_main[GwPlayer[playerNo].pad] = 0;
    D_800CBB6E_main[GwPlayer[playerNo].pad] = 0;
    D_800D20A1_main[GwPlayer[playerNo].pad] = 0;
}

// Debug print of a zoom and angle. Nothing in this overlay calls it.
void eyeSore_PrintZoom(f32 x0, f32 z0, f32 x1, f32 z1) {
    f32 zoom;
    f32 rot;
    f32 dx;
    f32 dz;

    dx = (x0 - x1) * 5.0f;
    dz = (z0 - z1) * 5.0f;

    if (dx < 0.0f) {
        dx = 0.0f - dx;
    }
    if (dz < 0.0f) {
        dz = 0.0f - dz;
    }
    zoom = sqrtf(dx * dx + dz * dz);
    rot = eyeSore_WrapAngle(atan2df(dx, dz), 0.0f);
    osSyncPrintf("Zoom = %f\n", zoom);
    osSyncPrintf("Rot  = %f\n", 360.0f - rot);
}

// Random number from 0 to the limit minus 1, for limits up to 256.
s32 eyeSore_Random(s32 limit) {
    return (s32)(rand8() & 0xFF) % limit;
}

// Starts one of an object's motions.
void eyeSore_SetMotion(omObjData *obj, u16 motion, s16 attr) {
    Hu3DMotionCopy(obj->model[0], obj->motion[motion]);
    Hu3DMotionAttrChange(obj->model[0], attr, attr);
}

// Blends into one of an object's motions.
void eyeSore_BlendMotion(omObjData *obj, u16 motion, s16 start, s16 end, s16 attr) {
    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[motion]].unk02, start, end, attr);
}

// Gives a step toward a point, no longer than the maximum speed.
void eyeSore_StepToward(f32 x0, f32 z0, f32 x1, f32 z1, f32 *outX, f32 *outZ, f32 *outAngle, f32 maxSpeed) {
    f32 dx = x0 - x1;
    f32 dz = z0 - z1;
    f32 dist = sqrtf(dx * dx + dz * dz);
    f32 scale;

    if (dist == 0.0f) {
        *outX = 0.0f;
        *outZ = 0.0f;
        return;
    }
    if (dist <= maxSpeed) {
        *outX = dx;
        *outZ = dz;
    } else {
        scale = dist / maxSpeed;
        if (dx != 0.0f) {
            *outX = dx / scale;
        } else {
            *outX = 0.0f;
        }
        if (dz != 0.0f) {
            *outZ = dz / scale;
        } else {
            *outZ = 0.0f;
        }
    }
    *outAngle = atan2df(dx, dz);
}

// Turns 10 degrees toward an angle. Returns 0 once there.
s8 eyeSore_TurnToward(omObjData *obj, f32 target) {
    f32 cur = obj->rot.y;
    f32 diff = target - cur;

    if (diff < 0.0f) {
        diff = 0.0f - diff;
    }
    if (diff < 10.0f) {
        obj->rot.y = target;
        return 0;
    }
    if (cur < target) {
        if (diff > 180.0f) {
            obj->rot.y = eyeSore_WrapAngle(obj->rot.y, -10.0f);
        } else {
            obj->rot.y = eyeSore_WrapAngle(obj->rot.y, 10.0f);
        }
        return 1;
    }
    if (target < cur) {
        if (diff > 180.0f) {
            obj->rot.y = eyeSore_WrapAngle(obj->rot.y, 10.0f);
        } else {
            obj->rot.y = eyeSore_WrapAngle(obj->rot.y, -10.0f);
        }
        return 1;
    }
    return 0;
}

// Does nothing.
void eyeSore_UpdateScenery(void) {
}

// Creates the background models and the two split screen sprites.
void eyeSore_InitScenery(omObjData *obj) {
    obj->model[0] = ModelRead3(0x510000, 0x2B9);
    obj->model[1] = ModelRead3(0x510001, 0x2B9);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    eyeSore_SpriteX = 160.0f;
    eyeSore_SpriteY = 120.0f;
    eyeSore_SpriteData = espFileLoad(0x510004);
    eyeSore_Sprite = InitEspriteSlot(eyeSore_SpriteData, 0, 0);
    espAttrSet(eyeSore_Sprite, 0x1000);
    espPosSet(eyeSore_Sprite, eyeSore_SpriteX, eyeSore_SpriteY);
    eyeSore_SpriteX = 160.0f;
    eyeSore_SpriteY = 120.0f;
    eyeSore_SpriteData = espFileLoad(0x510005);
    eyeSore_Sprite = InitEspriteSlot(eyeSore_SpriteData, 0, 0);
    espAttrSet(eyeSore_Sprite, 0x1000);
    espPosSet(eyeSore_Sprite, eyeSore_SpriteX, eyeSore_SpriteY);
    obj->func = (void (*)(omObjData *))eyeSore_UpdateScenery;
}

// Adds the background object.
void eyeSore_CreateScenery(void) {
    omObjData *obj = omAddObj(500, 3, 3, -1, eyeSore_InitScenery);

    obj->work[0] = 0;
    eyeSore_Pool[0].obj = obj;
}

// Plays one of a player's face texture animations.
void eyeSore_SetFace(omObjData *obj, u8 anim) {
    u8 playerNo = obj->work[0];
    u8 chr = GwPlayer[playerNo].chr;

    HmfAnimKill(eyeSore_FaceAnims[playerNo]);
    eyeSore_FaceAnims[playerNo] = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, eyeSore_FaceData[playerNo][anim], 0, eyeSore_FacePartNames[chr]);
}

// Plays the running sound every 11 frames.
void eyeSore_PlayStepSound(omObjData *obj, s8 type) {
    EyeSorePlayerSlot *slot = &eyeSore_PlayerSlots[obj->work[0]];

    if (obj->work[2] == 0) {
        if (slot->sound != 0) {
            HuAudFXStop(slot->sound);
        }
        slot->sound = ((s16(*)(s32, s16))CharFXPlayPlayer)(eyeSore_StepSounds[type], (s16)obj->work[0]);
    }
    obj->work[2] = (obj->work[2] + 1) % 11;
}

const char eyeSore_PartName301[] = "c301l_0_DEF";

const char eyeSore_PartName300[] = "c300l_0_DEF";

const char eyeSore_PartName005[] = "c005l_0_DEF";

const char eyeSore_PartName004[] = "c004l_0_DEF";

const char eyeSore_PartName003[] = "c003l_0_DEF";

const char eyeSore_PartName002[] = "c002l_0_DEF";

const char eyeSore_PartName001[] = "c001l_0_DEF";

const char eyeSore_PartName000[] = "c000l_0_DEF";

// Blends to a new player motion if it is not already playing.
void eyeSore_ChangeMotion(omObjData *obj, s8 motion) {
    u32 playerNo = obj->work[0];
    s8 chr = GwPlayer[playerNo].chr;
    EyeSoreMotionView *slot = (EyeSoreMotionView *)&eyeSore_PlayerSlots[playerNo];
    s16 attr;

    if (slot->motion != motion) {
        switch (motion) {
            case 4:
            case 7:
            case 8:
                attr = 0;
                break;
            default:
            case 0:
            case 1:
            case 2:
            case 3:
            case 5:
            case 6:
                attr = 2;
                break;
        }
        Hu3DMotionSpeedSet(obj->model[0], 1.0f);
        eyeSore_BlendMotion(obj, motion, 0, 10, attr);
        slot->motion = motion;
        if (motion == 7) {
            CharVoicePlay((eyeSore_VoiceBanks[chr] << 16) | 0x2F);
        }
    }
}

// Moves a human player from the stick.
void eyeSore_MovePlayer(omObjData *obj) {
    u8 pad = obj->work[3];
    s16 x = D_800CBB6E_main[pad];
    s8 stickY = D_800D20A1_main[pad];
    s16 y = -stickY;
    f32 dist;
    f32 speed;

    if ((x != 0) | (y != 0)) {
        dist = sqrtf(x * x + y * y);
        speed = dist >= 70.0f ? 25.0f : dist * 0.357;
        obj->rot.y = eyeSore_WrapAngle(atan2df(x, y), 0.0f);
        obj->trans.x += sindf(obj->rot.y) * speed;
        obj->trans.z += cosdf(obj->rot.y) * speed;
        if (dist > 40.0f) {
            eyeSore_ChangeMotion(obj, 2);
            eyeSore_PlayStepSound(obj, 2);
        } else {
            eyeSore_ChangeMotion(obj, 1);
            eyeSore_PlayStepSound(obj, 1);
        }
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    } else {
        eyeSore_ChangeMotion(obj, 0);
    }
}

// Starts and ends the falling fireballs on a 90 frame cycle.
void eyeSore_ScheduleHazards(EyeSoreObjView *player) {
    EyeSoreRunner *runner = &eyeSore_Runners[player->player];
    s16 hazardNo = player->player * 2;
    EyeSoreHazard *first = &eyeSore_Hazards[hazardNo];
    EyeSoreHazard *second = &eyeSore_Hazards[hazardNo + 1];

    if (runner->lapsLeft < 12) {
        switch (runner->hazardTimer) {
            case 0:
                first->state = 1;
                break;
            case 5:
                if (runner->lapsLeft < 7) {
                    second->state = 1;
                }
                break;
            case 60:
                first->state = 5;
                break;
            case 65:
                if (runner->lapsLeft < 7) {
                    second->state = 5;
                }
                break;
        }
        runner->hazardTimer = (runner->hazardTimer + 1) % 90;
    }
}

#define ABS(x) ((x) > 0 ? (x) : -(x))

// Moves a COM player around the eye, avoiding fireballs.
void eyeSore_UpdateCom(omObjData *obj) {
    EyeSoreRunnerCom *runner;
    EyeSoreEye *eye;
    EyeSoreHazardView *hazard;
    s16 playerNo;
    s16 firstHazard;
    s16 i;
    s16 blocked;
    f32 turn;
    f32 speed;
    f32 base;
    f32 a;
    f32 b;
    f32 diff;
    f32 absDiff;
    f32 target;
    f32 dist;
    f32 ang;
    f32 x;
    f32 z;

    playerNo = obj->work[0];
    firstHazard = playerNo * 2;
    turn = -20.0f;
    runner = &eyeSore_Runners[playerNo];
    eye = &eyeSore_Eyes[playerNo];
    blocked = 0;
    switch (runner->difficulty) {
        case 0:
            speed = eyeSore_Random(7);
            base = 15.0f;
            break;
        case 2:
            speed = eyeSore_Random(7);
            base = 18.0f;
            break;
        case 3:
            speed = eyeSore_Random(5);
            base = 20.0f;
            break;
        case 1:
        default:
            speed = eyeSore_Random(8);
            base = 17.0f;
            break;
    }
    speed += base;
    if (runner->comAction < 5) {
        for (i = 0; i < 2; i++) {
            hazard = &eyeSore_Hazards[firstHazard + i];
            if (hazard->activeF != 0 && hazard->comBlindF == 0) {
                a = eyeSore_WrapAngle(runner->angle, -hazard->angle);
                b = eyeSore_WrapAngle(hazard->angle, -runner->angle);
                if ((a < 90.0f) | (b < 45.0f)) {
                    runner->comAction = !(hazard->dist < eye->radius + (280.0f - eye->radius) * 0.5) ? 3 : 4;
                    blocked = 1;
                }
                b = (runner->middleDist < 120.0f) ? 50.0f : 25.0f;
                if (a < b) {
                    diff = runner->middleDist - hazard->dist;
                    absDiff = (diff < 0.0f) ? 0.0f - diff : diff;
                    if (absDiff < hazard->radius + 60.0f) {
                        runner->comAction = !(hazard->dist < (eye->radius + hazard->radius) + (280.0f - eye->radius) * 0.5) ? 7 : 6;
                        runner->dodgeNo = firstHazard + i;
                        break;
                    }
                    blocked = 1;
                }
            }
        }
        if (blocked == 0 && (runner->comAction == 3 || runner->comAction == 4)) {
            runner->comAction = 0;
        }
    }
    if (eyeSore_Random(30) == 0 && eyeSore_Random(24) < eyeSore_ComDriftChances[runner->difficulty]) {
        runner->comAction = 5;
    }
    switch (runner->comAction) {
        case 0:
            target = eyeSore_ComDistances[runner->difficulty];
            if (runner->comDistance < target) {
                runner->comDistance += 15.0f;
            }
            if (target < runner->comDistance) {
                runner->comDistance -= 15.0f;
            }
            b = (s16)(runner->comDistance - target);
            if (ABS((s32)b) < 15) {
                runner->comDistance = target;
            }
            if (eyeSore_Random(16) < 4 - runner->difficulty) {
                if (eyeSore_Random(2) != 0) {
                    runner->comAction = 1;
                    runner->comShift = eyeSore_Random(30) + 30;
                } else {
                    runner->comAction = 2;
                    runner->comShift = eyeSore_Random(50) + 40;
                }
            }
            break;
        case 1:
            target = eyeSore_ComDistances[runner->difficulty] - runner->comShift;
            if (target < runner->comDistance) {
                runner->comDistance -= 15.0f;
            } else {
                runner->comDistance = target;
                if (eyeSore_Random(10) == 0) {
                    runner->comAction = 0;
                }
            }
            break;
        case 2:
            target = eyeSore_ComDistances[runner->difficulty] + runner->comShift;
            if (runner->comDistance < target) {
                runner->comDistance += 15.0f;
            } else {
                runner->comDistance = target;
                if (eyeSore_Random(10) == 0) {
                    runner->comAction = 0;
                }
            }
            break;
        case 3:
            target = eye->radius + 60.0f;
            if (target < runner->comDistance) {
                runner->comDistance -= 20.0f;
            } else {
                runner->comDistance = target;
            }
            break;
        case 4:
            target = 270.0f;
            if (runner->comDistance < target) {
                runner->comDistance += 20.0f;
            } else {
                runner->comDistance = target;
            }
            break;
        case 5:
            if (55.0f < runner->comDistance) {
                runner->comDistance -= 10.0f;
            } else {
                runner->comDistance = 55.0f;
            }
            break;
        case 6:
            runner->comDistance = 270.0f;
            if (++runner->frame >= 5) {
                runner->comAction = 8;
                runner->frame = 0;
            }
            turn = 15.0f;
            break;
        case 7:
            runner->comDistance = eye->radius + 60.0f;
            if (++runner->frame >= 5) {
                runner->comAction = 8;
                runner->frame = 0;
            }
            turn = 15.0f;
            break;
        case 8:
            speed = 0.0f;
            hazard = &eyeSore_Hazards[runner->dodgeNo];
            if (280.0f - hazard->dist >= 120.0f || hazard->dist - eye->radius >= 220.0f || hazard->activeF == 0) {
                runner->comAction = 0;
            }
            break;
    }
    target = eye->radius + runner->comDistance;
    a = eyeSore_WrapAngle(atan2df(obj->trans.x, obj->trans.z), turn);
    x = sindf(a) * target;
    z = cosdf(a) * target;
    obj->rot.y = eyeSore_WrapAngle(atan2df(x - obj->trans.x, z - obj->trans.z), 0.0f);
    obj->trans.x += sindf(obj->rot.y) * speed;
    obj->trans.z += cosdf(obj->rot.y) * speed;
    if (speed != 0.0f) {
        eyeSore_ChangeMotion(obj, 2);
        eyeSore_PlayStepSound(obj, 2);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    } else {
        eyeSore_ChangeMotion(obj, 0);
    }
}

// Slides a player back after touching the eye.
void eyeSore_UpdateKnockback(omObjData *obj) {
    s8 pad = obj->work[3];
    EyeSoreRunner *runner = &eyeSore_Runners[obj->work[0]];
    f32 dx;
    f32 dz;
    f32 angle;

    eyeSore_StepToward(runner->knockX, runner->knockZ, obj->trans.x, obj->trans.z, &dx, &dz, &angle, 40.0f);
    if (dx + dz == 0.0f) {
        if (runner->frame < 40) {
            runner->frame++;
        }
        if (runner->frame == 15) {
            eyeSore_ChangeMotion(obj, 4);
        }
        if (runner->frame >= 31) {
            if (eyeSore_GamePhase >= 3 || D_800CBB6E_main[pad] + D_800D20A1_main[pad] != 0 || runner->comF != 0) {
                runner->reaction = 0;
                runner->frame = 0;
                runner->comAction = 0;
            }
        }
    } else {
        obj->trans.x += dx;
        obj->trans.z += dz;
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    }
}

// Hops a dizzy player with rings over their head until they recover.
void eyeSore_UpdateDizzy(omObjData *obj) {
    s8 pad = obj->work[3];
    EyeSorePlayerSlot *slot = &eyeSore_PlayerSlots[(s8)obj->work[0]];
    EyeSoreRunner *runner = &eyeSore_Runners[obj->work[0]];
    u8 frame;

    if (runner->frame < 46) {
        runner->ringY0 = obj->trans.y + 30.0f;
        if ((runner->frame == 0) | (runner->frame == 23)) {
            HuAudFXPlayPlayerChecked(0x48C, obj->work[0]);
        }
        frame = runner->frame % 23;
        if (frame < 11) {
            if (runner->ringY1 < runner->ringY0 + 44.0f) {
                runner->ringY1 += 5.0f;
            }
            if (runner->ringY2 < runner->ringY1 + 46.0f) {
                runner->ringY2 += 5.0f;
            }
            if (runner->ringY3 < runner->ringY2 + 60.0f) {
                runner->ringY3 += 5.0f;
            }
        } else {
            if (runner->ringY1 > runner->ringY0 + 44.0f) {
                runner->ringY1 -= 5.0f;
            }
            if (runner->ringY2 > runner->ringY1 + 46.0f) {
                runner->ringY2 -= 5.0f;
            }
            if (runner->ringY3 > runner->ringY2 + 60.0f) {
                runner->ringY3 -= 5.0f;
            }
        }
        slot->ringRot = eyeSore_WrapAngle(slot->ringRot, 30.0f);
        Hu3DModelPosSet(obj->model[2], runner->ringX, runner->ringY0, runner->ringZ);
        Hu3DModelPosSet(obj->model[3], runner->ringX, runner->ringY1, runner->ringZ);
        Hu3DModelPosSet(obj->model[4], runner->ringX, runner->ringY2, runner->ringZ);
        Hu3DModelPosSet(obj->model[5], runner->ringX, runner->ringY3, runner->ringZ);
        Hu3DModelRotSet(obj->model[2], 0.0f, 0.0f, slot->ringRot);
        Hu3DModelRotSet(obj->model[3], 0.0f, 0.0f, slot->ringRot);
        Hu3DModelRotSet(obj->model[4], 0.0f, 0.0f, slot->ringRot);
        Hu3DModelRotSet(obj->model[5], 0.0f, 0.0f, slot->ringRot);
        Hu3DModelAttrChange(obj->model[2], 4, 0);
        Hu3DModelAttrChange(obj->model[3], 4, 0);
        Hu3DModelAttrChange(obj->model[4], 4, 0);
        Hu3DModelAttrChange(obj->model[5], 4, 0);
    }
    if (runner->frame == 46) {
        HuAudFXPlayPlayerChecked(0x48C, obj->work[0]);
    }
    if (runner->frame >= 16 && runner->frame <= 50) {
        slot->ringAlpha -= 7;
        if (slot->ringAlpha < 0) {
            slot->ringAlpha = 0;
        }
        Hu3DModelTPLvlSet(obj->model[2], slot->ringAlpha);
    }
    if (runner->frame < 23) {
        obj->trans.y += eyeSore_HopSteps[runner->frame];
    } else if (runner->frame < 46) {
        obj->trans.y += eyeSore_HopSteps[runner->frame - 23];
    } else if (runner->frame == 50) {
        Hu3DModelAttrChange(obj->model[2], 4, 4);
        Hu3DModelAttrChange(obj->model[3], 4, 4);
        Hu3DModelAttrChange(obj->model[4], 4, 4);
        Hu3DModelAttrChange(obj->model[5], 4, 4);
        eyeSore_ChangeMotion(obj, 4);
    } else if (runner->frame >= 65) {
        if (eyeSore_GamePhase >= 3 || D_800CBB6E_main[pad] + D_800D20A1_main[pad] != 0 || runner->comF != 0) {
            runner->reaction = 0;
            runner->frame = 0;
            runner->comAction = 0;
            slot->ringAlpha = 0xFF;
            Hu3DModelTPLvlSet(obj->model[2], 0xFF);
            runner->ringY0 = obj->trans.y + 30.0f;
            runner->ringY1 = obj->trans.y + 74.0f;
            runner->ringY2 = obj->trans.y + 120.0f;
            runner->ringY3 = obj->trans.y + 180.0f;
            return;
        }
    }
    if (runner->frame < 65) {
        runner->frame++;
    }
}

// Checks the arena edge, the eye and the fireballs.
void eyeSore_CheckCollisions(omObjData *obj) {
    s8 playerNo = obj->work[0];
    s8 firstHazard = playerNo * 2;
    EyeSoreRunner *runner = &eyeSore_Runners[playerNo];
    EyeSoreEye *eye = &eyeSore_Eyes[playerNo];
    EyeSoreHazard *hazard;
    f32 limit;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 angle;
    s8 i;
    s8 end;

    runner->middleDist = sqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z);
    limit = eye->radius + 60.0f;
    if (runner->middleDist > 280.0f) {
        obj->trans.x = sindf(runner->angle) * 279.0f;
        obj->trans.z = cosdf(runner->angle) * 279.0f;
    }
    if (runner->middleDist < limit) {
        runner->knockX = eye->obj->trans.x + sindf(runner->angle) * (eye->radius + 115.0f + runner->lapsLeft * 6);
        runner->knockZ = eye->obj->trans.z + cosdf(runner->angle) * (eye->radius + 115.0f + runner->lapsLeft * 6);
        runner->reaction = 1;
        eye->knockState = 1;
        runner->frame = 0;
        eyeSore_ChangeMotion(obj, 5);
        Hu3DMotionSpeedSet(obj->model[0], 2.0f);
        if (!(GwPlayer[obj->work[0]].stat & 1)) {
            omVibrate(obj->work[0], 20, 0, 20);
        }
        HuAudFXPlayPlayerChecked(0x488, obj->work[0]);
        Hu3DModelAttrChange(obj->model[2], 4, 4);
        Hu3DModelAttrChange(obj->model[3], 4, 4);
        Hu3DModelAttrChange(obj->model[4], 4, 4);
        Hu3DModelAttrChange(obj->model[5], 4, 4);
    }
    end = firstHazard + 2;
    for (i = firstHazard; i < end; i++) {
        hazard = &eyeSore_Hazards[i];
        if (hazard->activeF != 0 && hazard->obj->trans.y < 120.0f) {
            dx = obj->trans.x - hazard->obj->trans.x;
            dz = obj->trans.z - hazard->obj->trans.z;
            dist = dx * dx + dz * dz;
            limit = (hazard->radius + 60.0f) * (hazard->radius + 60.0f);
            if (dist < limit) {
                runner->reaction = 2;
                runner->frame = 0;
                hazard->activeF = 0;
                hazard->state = 5;
                eyeSore_ChangeMotion(obj, 6);
                obj->rot.y = atan2df(dx, dz);
                if (!(GwPlayer[obj->work[0]].stat & 1)) {
                    omVibrate(obj->work[0], 20, 0, 20);
                }
                HuAudFXPlayPlayerChecked(0x48B, obj->work[0]);
                CharFXPlayPlayer(0x2AB, obj->work[0]);
                angle = eyeSore_WrapAngle(obj->rot.y, 180.0f);
                runner->ringX = sindf(angle) * eyeSore_RingOffsets[GwPlayer[playerNo].chr] + obj->trans.x;
                runner->ringZ = cosdf(angle) * eyeSore_RingOffsets[GwPlayer[playerNo].chr] + obj->trans.z;
            }
        }
    }
}

// Runs one player: moving, lap counting and the finish.
void eyeSore_UpdatePlayer(omObjData *obj) {
    s8 playerNo = obj->work[0];
    EyeSorePlayerSlot *slot = &eyeSore_PlayerSlots[playerNo];
    EyeSoreRunner *runner = &eyeSore_Runners[playerNo];
    EyeSoreEye *eye = &eyeSore_Eyes[playerNo];
    f32 angle;

    if (eyeSore_GamePhase != 2) {
        if (eyeSore_GamePhase >= 3) {
            switch (runner->reaction) {
                case 0:
                    if (eyeSore_TurnToward(obj, 0.0f)) {
                        eyeSore_ChangeMotion(obj, 1);
                    } else if (slot->motion != 7 && slot->motion != 8) {
                        eyeSore_ChangeMotion(obj, 0);
                    }
                    if (runner->place == 0) {
                        slot->zoomSpeed = 18.0f;
                        slot->rotSpeed = 0.6f;
                        slot->ySpeed = 2.6f;
                        slot->zSpeed = (obj->trans.z + 85.0f) / 50.0f;
                        runner->reaction = 99;
                    }
                    break;
                case 1:
                    eyeSore_UpdateKnockback(obj);
                    break;
                case 2:
                    eyeSore_UpdateDizzy(obj);
                    break;
                case 99:
                    if (eyeSore_TurnToward(obj, 0.0f)) {
                        eyeSore_ChangeMotion(obj, 1);
                    } else if (slot->motion != 7 && slot->motion != 8) {
                        eyeSore_ChangeMotion(obj, 0);
                    }
                    if (slot->zoomFrames < 50) {
                        slot->zoomFrames++;
                        CZoomM[playerNo] -= slot->zoomSpeed;
                        CRotM[playerNo].x = eyeSore_WrapAngle(CRotM[playerNo].x, slot->rotSpeed);
                        CRotM[playerNo].y = 0.0f;
                        CRotM[playerNo].z = 0.0f;
                        CenterM[playerNo].x = 0.0f;
                        CenterM[playerNo].y += slot->ySpeed;
                        CenterM[playerNo].z += slot->zSpeed;
                    }
                    break;
            }
        }
    } else if (runner->lapsLeft < 0) {
        if (runner->frame < 60) {
            eyeSore_ChangeMotion(obj, 3);
            runner->frame++;
        } else if (eyeSore_TurnToward(obj, 0.0f)) {
            eyeSore_ChangeMotion(obj, 1);
        } else {
            eyeSore_ChangeMotion(obj, 0);
        }
    } else {
        switch (runner->reaction) {
            case 0:
                if (runner->comF == 0) {
                    eyeSore_MovePlayer(obj);
                } else {
                    eyeSore_UpdateCom(obj);
                }
                break;
            case 1:
                eyeSore_UpdateKnockback(obj);
                break;
            case 2:
                eyeSore_UpdateDizzy(obj);
                break;
        }
        angle = eyeSore_WrapAngle(atan2df(obj->trans.x, obj->trans.z), 0.0f);
        if (runner->lapStartedF == 0 && angle > 300.0f && angle < 330.0f) {
            runner->lapStartedF = 1;
        }
        if (runner->lapStartedF != 0 && runner->wrongWayF == 0) {
            if (angle > 330.0f && runner->angle < 30.0f && runner->lapDoneF[runner->lapsLeft] == 0) {
                runner->lapDoneF[runner->lapsLeft] = 1;
                runner->lapsLeft--;
                if (runner->lapsLeft < 0) {
                    runner->place = eyeSore_FinishedCount;
                    eyeSore_NewFinishers++;
                    HuAudFXPlayPlayerChecked(0x490, obj->work[0]);
                    return;
                }
                HuAudFXPlayPlayerChecked(0x48F, obj->work[0]);
                eye->radius = eyeSore_EyeSizes[runner->lapsLeft] * 75.0f;
            }
        }
        if ((angle > runner->angle && angle - runner->angle < 300.0f) || (angle < 30.0f && runner->angle > 330.0f)) {
            runner->wrongWayF = 1;
        } else if ((angle <= eye->facing && runner->angle >= eye->facing) || (angle > 330.0f && eye->facing < 30.0f && runner->angle < 30.0f) || (angle > 330.0f && eye->facing > 330.0f && angle <= eye->facing)) {
            runner->wrongWayF = 0;
        }
        runner->angle = angle;
        eyeSore_ScheduleHazards((EyeSoreObjView *)obj);
        eyeSore_CheckCollisions(obj);
    }
}

// Creates one player's models, motions, faces and state.
void eyeSore_InitPlayer(omObjData *obj) {
    u16 playerNo = obj->work[0];
    EyeSoreRunner *runner = &eyeSore_Runners[playerNo];
    EyeSorePlayerSlot *slot = &eyeSore_PlayerSlots[playerNo];
    u16 chr = GwPlayer[playerNo].chr;
    s32 dirFile = D_800A178C_main[chr][0];
    u16 i;

    obj->model[0] = ModelRead3(dirFile | D_800A178C_main[chr][2], 0x2A9);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 2));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0x13));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x23));
    MotionRead(obj, 5, HuCharDataIdGet(chr, 0x15));
    MotionRead(obj, 6, HuCharDataIdGet(chr, 0x1A));
    MotionRead(obj, 7, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 8, HuCharDataIdGet(chr, 0x36));
    for (i = 0; i < 2; i++) {
        eyeSore_FaceData[playerNo][i] = (s32)DataRead(dirFile | eyeSore_FaceFiles[chr][i]);
    }
    eyeSore_FaceAnims[playerNo] = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, eyeSore_FaceData[playerNo][0], 0, eyeSore_FacePartNames[chr]);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    if (playerNo == 0) {
        obj->model[1] = ModelRead(0, 0xC9);
        Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
        Hu3DModelRemakeStatic(obj->model[1]);
        Hu3DModelDynamicFree(obj->model[1]);
        HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 0.0f, 0.0f);
        eyeSore_ShadowModel = obj->model[1];
    } else {
        obj->model[1] = Hu3DModelLink(eyeSore_ShadowModel);
    }
    obj->model[2] = ModelRead3(0x10014, 0x8C);
    Hu3DModelColorChangeInit(obj->model[2]);
    Hu3DModelTPLvlSet(obj->model[2], 0xFF);
    eyeSore_RingModel[0] = obj->model[2];
    obj->model[3] = Hu3DModelLink(eyeSore_RingModel[0]);
    obj->model[4] = Hu3DModelLink(eyeSore_RingModel[0]);
    obj->model[5] = Hu3DModelLink(eyeSore_RingModel[0]);
    obj->trans.y = 5.0f;
    obj->trans.z = 200.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 5.0f, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, 5.0f, obj->trans.z);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, 5.0f, obj->trans.z);
    Hu3DModelPosSet(obj->model[4], obj->trans.x, 5.0f, obj->trans.z);
    Hu3DModelPosSet(obj->model[5], obj->trans.x, 5.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[2], 1.0f, 1.0f, 1.0f);
    Hu3DModelScaleSet(obj->model[3], 1.2f, 1.2f, 1.2f);
    Hu3DModelScaleSet(obj->model[4], 1.4f, 1.4f, 1.4f);
    Hu3DModelScaleSet(obj->model[5], 1.6f, 1.6f, 1.6f);
    eyeSore_SetMotion(obj, 0, 2);
    slot->motion = 0;
    switch (playerNo) {
        case 0:
            for (i = 0; i < 6; i++) {
                Hu3DModelCameraSet(obj->model[i], 1);
            }
            break;
        case 1:
            for (i = 0; i < 6; i++) {
                Hu3DModelCameraSet(obj->model[i], 2);
            }
            break;
        case 2:
            for (i = 0; i < 6; i++) {
                Hu3DModelCameraSet(obj->model[i], 4);
            }
            break;
        case 3:
            for (i = 0; i < 6; i++) {
                Hu3DModelCameraSet(obj->model[i], 8);
            }
            break;
    }
    slot->ringAlpha = 0xFF;
    runner->ringY0 = obj->trans.y + 30.0f;
    runner->ringY1 = obj->trans.y + 74.0f;
    runner->ringY2 = obj->trans.y + 120.0f;
    runner->ringY3 = obj->trans.y + 180.0f;
    runner->wrongWayF = 0;
    runner->lapsLeft = 14;
    runner->comF = GwPlayer[playerNo].stat & 1;
    runner->difficulty = GwPlayer[playerNo].cpu_difficulty;
    runner->comAction = 0;
    runner->angle = 0.0f;
    runner->hazardTimer = 0;
    runner->reaction = 0;
    runner->frame = 0;
    runner->burstDelay = 0;
    runner->place = -1;
    runner->lapStartedF = 0;
    runner->comDistance = eyeSore_ComDistances[runner->difficulty];
    runner->obj = obj;
    for (i = 0; i < 15; i++) {
        runner->lapDoneF[i] = 0;
    }
    obj->work[3] = GwPlayer[playerNo].pad;
    obj->func = eyeSore_UpdatePlayer;
}

// Adds the four players.
void eyeSore_CreatePlayers(void) {
    u16 type = 0;
    s8 i;
    omObjData *obj;
    EyeSorePlayerObjSlot *slot;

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
        slot = &eyeSore_PlayerSlots[i];
        obj = omAddObj(600, 7, 12, -1, eyeSore_InitPlayer);
        obj->work[0] = type;
        slot->obj = obj;
    }
}

// Writes each player's place and plays win or lose.
void eyeSore_SetResults(void) {
    EyeSoreRunner *runner;
    s8 count = 0;
    s8 i;

    for (i = 0; i < 4; i++) {
        runner = &eyeSore_Runners[i];
        if (runner->place < 0) {
            count++;
        }
    }
    if (count == 4) {
        eyeSore_Runners[0].place = 3;
        eyeSore_Runners[1].place = 3;
        eyeSore_Runners[2].place = 3;
        eyeSore_Runners[3].place = 3;
        eyeSore_NobodyFinishedF = 1;
    }
    for (i = 0; i < 4; i++) {
        runner = &eyeSore_Runners[i];
        if (runner->place < 0) {
            runner->place = eyeSore_FinishedCount;
        }
        GwPlayer[runner->obj->work[0]].bonusCoin = runner->place;
        if (runner->place == 0) {
            eyeSore_ChangeMotion(runner->obj, 7);
            eyeSore_SetFace(runner->obj, 1);
        } else {
            eyeSore_ChangeMotion(runner->obj, 8);
        }
    }
}

// Gives players who finished together different places.
void eyeSore_BreakTies(void) {
    EyeSoreRunner *runner;
    EyeSoreRunner *other;
    s8 delay = 3;
    s16 changed = 0;
    s8 i;
    s8 j;

    do {
        changed = 0;
        for (i = 0; i < 4; i++) {
            runner = &eyeSore_Runners[i];
            for (j = 0; j < 4; j++) {
                if (i == j) {
                    continue;
                }
                other = &eyeSore_Runners[j];
                if (runner->place == -1 || runner->place != other->place) {
                    continue;
                }
                if (eyeSore_Random(2) != 0) {
                    runner->place++;
                    runner->burstDelay = delay;
                } else {
                    other->place++;
                    other->burstDelay = delay;
                }
                delay += 3;
                changed = 1;
            }
        }
    } while (changed);
}

// Turns, shrinks and finally bursts one eye.
void eyeSore_UpdateEye(omObjData *obj) {
    u8 eyeNo = obj->work[0];
    EyeSoreModelSlot *slot = &eyeSore_EyeSlots[eyeNo];
    EyeSoreRunner *runner = &eyeSore_Runners[eyeNo];
    EyeSoreEye *eye = &eyeSore_Eyes[eyeNo];
    omObjData *player = runner->obj;
    f32 angle;
    f32 scale;
    f32 size;

    switch (eye->phase) {
        case 1:
            if (runner->burstDelay == 0 || ++slot->delayTimer >= runner->burstDelay) {
                slot->spinSpeed -= 2.0f;
                obj->rot.y = eyeSore_WrapAngle(obj->rot.y, slot->spinSpeed);
                slot->shrink -= 0.008;
                obj->scale.x = obj->scale.y = obj->scale.z = slot->shrink * 0.7f;
                scale = slot->shrink * 2.4f;
                Hu3DModelScaleSet(obj->model[1], scale, 1.0f, scale);
                if (slot->shrink < 0.06f) {
                    Hu3DModelAttrChange(obj->model[0], 4, 4);
                    Hu3DModelAttrChange(obj->model[1], 4, 4);
                    Hu3DModelAttrChange(obj->model[2], 4, 4);
                    Hu3DModelAttrChange(obj->model[3], 4, 0);
                    Hu3DModelPosSet(obj->model[3], 0.0f, 90.0f, 70.0f);
                    eye->phase++;
                }
            }
            break;
        case 2:
            size = eyeSore_BurstScales[slot->burstFrame];
            Hu3DModelScaleSet(obj->model[3], size, size, size);
            if (slot->burstFrame >= 17) {
                slot->alpha = 0;
                Hu3DModelAttrChange(obj->model[3], 4, 4);
                eye->phase++;
            } else {
                slot->alpha -= 15;
                slot->burstFrame++;
                if (eye->soundF == 0) {
                    HuAudFXPlayPlayerChecked(0x48A, player->work[0]);
                    eye->soundF = 1;
                }
                Hu3DModelTPLvlSet(obj->model[3], slot->alpha);
            }
            break;
        case 3:
            break;
        case 0:
        default:
            if (runner->wrongWayF == 0) {
                obj->rot.y = eyeSore_WrapAngle(atan2df(player->trans.x, player->trans.z), 0.0f);
            }
            eye->facing = obj->rot.y;
            switch (eye->knockState) {
                case 0:
                    break;
                case 1:
                    angle = eyeSore_WrapAngle(runner->angle, 180.0f);
                    obj->trans.x = sindf(angle) * 30.0f;
                    obj->trans.z = cosdf(angle) * 30.0f;
                    Hu3DModelAttrChange(obj->model[2], 4, 0);
                    Hu3DMotionSpeedSet(obj->model[2], 1.0f);
                    Hu3DMotionTimeSet(obj->model[2], 5.0f);
                    Hu3DModelRotSet(obj->model[2], 0.0f, runner->angle, 0.0f);
                    Hu3DModelPosSet(obj->model[2], sindf(runner->angle) * eye->radius, obj->scale.y * 50.0f, cosdf(runner->angle) * eye->radius);
                    scale = eyeSore_EyeSizes[runner->lapsLeft] * 1.4f;
                    Hu3DModelScaleSet(obj->model[2], scale, scale, scale);
                    slot->effectTimer = 1;
                    eye->knockState++;
                    break;
                case 2:
                    eyeSore_StepToward(0.0f, 0.0f, obj->trans.x, obj->trans.z, &slot->moveX, &slot->moveZ, &angle, 30.0f);
                    obj->trans.x += slot->moveX;
                    obj->trans.z += slot->moveZ;
                    if (slot->moveX + slot->moveZ == 0.0f) {
                        eye->knockState = 0;
                    }
                    break;
            }
            if (runner->lapsLeft < 0) {
                eye->phase = 1;
                slot->shrink = eyeSore_EyeSizes[0];
            } else {
                scale = eyeSore_EyeSizes[runner->lapsLeft] * 0.7f;
                if (obj->scale.z > scale) {
                    obj->scale.z -= 0.03;
                } else {
                    obj->scale.z = scale;
                }
                obj->scale.x = obj->scale.y = obj->scale.z;
                scale = eyeSore_EyeSizes[runner->lapsLeft] * 2.4f;
                Hu3DModelScaleSet(obj->model[1], scale, 1.0f, scale);
            }
            if (slot->effectTimer != 0) {
                if (++slot->effectTimer >= 15) {
                    slot->effectTimer = 0;
                    Hu3DModelAttrChange(obj->model[2], 4, 4);
                }
            }
            break;
    }
}

// Creates one eye and its size table.
void eyeSore_InitEye(omObjData *obj) {
    u16 eyeNo = obj->work[0];
    EyeSoreModelSlot *slot = &eyeSore_EyeSlots[eyeNo];
    EyeSoreEye *eye = &eyeSore_Eyes[eyeNo];
    f32 step;

    if (eyeNo == 0) {
        obj->model[0] = ModelRead3(0xA015D, 0x2B9);
        eyeSore_EyeModel = obj->model[0];
    } else {
        obj->model[0] = Hu3DModelLink(eyeSore_EyeModel);
    }
    obj->model[1] = Hu3DModelLink(eyeSore_ShadowModel);
    obj->model[2] = ModelRead3(0x510002, 0x2B9);
    Hu3DMotionSpeedSet(obj->model[2], 0.0f);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    obj->model[3] = ModelRead3(0x510003, 0x2A8);
    Hu3DModelColorChangeInit(obj->model[3]);
    Hu3DModelTPLvlSet(obj->model[3], 0xFF);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelPosSet(obj->model[3], 0.0f, 60.0f, 20.0f);
    Hu3DModelRotSet(obj->model[3], 318.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[3], 0.3f, 0.3f, 0.3f);
    obj->trans.y = 5.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.7f;
    Hu3DModelScaleSet(obj->model[1], 2.4f, 1.0f, 2.4f);
    Hu3DModelPosSet(obj->model[1], 0.0f, 5.0f, 0.0f);
    switch (eyeNo) {
        case 0:
            for (eyeNo = 0; eyeNo < 4; eyeNo++) {
                Hu3DModelCameraSet(obj->model[eyeNo], 1);
            }
            break;
        case 1:
            for (eyeNo = 0; eyeNo < 4; eyeNo++) {
                Hu3DModelCameraSet(obj->model[eyeNo], 2);
            }
            break;
        case 2:
            for (eyeNo = 0; eyeNo < 4; eyeNo++) {
                Hu3DModelCameraSet(obj->model[eyeNo], 4);
            }
            break;
        case 3:
            for (eyeNo = 0; eyeNo < 4; eyeNo++) {
                Hu3DModelCameraSet(obj->model[eyeNo], 8);
            }
            break;
    }
    eye->radius = 75.0f;
    eye->facing = 0.0f;
    eye->soundF = 0;
    eye->obj = obj;
    slot->alpha = 0xFF;
    slot->unused20 = 0.3f;
    step = 0.7f / 15.0f;
    for (eyeNo = 0; eyeNo < 15; eyeNo++) {
        eyeSore_EyeSizes[eyeNo] = step * (eyeNo + 1) + 0.3f;
    }
    obj->func = eyeSore_UpdateEye;
}

// Adds the four eyes.
void eyeSore_CreateEyes(void) {
    s8 i;
    EyeSoreModelSlot *slot;
    omObjData *obj;

    for (i = 0; i < 4; i++) {
        slot = &eyeSore_EyeSlots[i];
        obj = omAddObj(0x2BC, 4, 1, -1, eyeSore_InitEye);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

// Drops, bounces, wanders and removes one fireball.
void eyeSore_UpdateHazard(omObjData *obj) {
    EyeSoreHazardSlot *hazardSlot;
    EyeSoreRunnerCom *runner;
    EyeSoreEye *eye;
    EyeSoreHazardView *hazard;
    u8 hazardNo;
    u8 odd;
    u8 dir;
    s16 v;
    f32 startDist;
    f32 shadowScale;
    f32 dist;

    hazardNo = obj->work[0];
    odd = hazardNo % 2;
    dir = odd * 2 + 1;
    startDist = 0.0f;
    hazardSlot = (EyeSoreHazardSlot *)&eyeSore_HazardSlots[hazardNo];
    runner = &eyeSore_Runners[obj->work[1]];
    eye = &eyeSore_Eyes[obj->work[1]];
    hazard = &eyeSore_Hazards[hazardNo];
    if (runner->lapsLeft < 0 || eyeSore_GamePhase >= 3) {
        if (hazard->state == 0) {
            return;
        }
        hazard->state = 5;
    }
    switch (hazard->state) {
        case 0:
            return;
        case 1:
            hazardSlot->fallSpeed = 0.0f;
            hazardSlot->scale = 1.0f;
            hazard->state++;
            hazard->angle = dir * 60 + eyeSore_Random(60);
            hazard->angle = eyeSore_WrapAngle(runner->angle, -hazard->angle);
            if (odd == 0) {
                v = eyeSore_Random(2);
            } else {
                v = (eyeSore_Hazards[hazardNo - 1].side + 1) % 2;
            }
            if (v == 0) {
                startDist = eye->radius + hazard->radius + eyeSore_Random((s16)(180.0f - (eye->radius + hazard->radius + hazard->radius))) + 20.0f;
                hazard->side = 0;
            } else {
                v = 280.0f - (eye->radius + 200.0f + hazard->radius);
                if (v == 0) {
                    startDist = 280.0f;
                }
                if (v > 0) {
                    startDist = 280 - eyeSore_Random(v);
                }
                if (v < 0) {
                    startDist = 280 - eyeSore_Random(-v);
                }
                hazard->side = 1;
            }
            obj->trans.x = sindf(hazard->angle) * startDist;
            obj->trans.z = cosdf(hazard->angle) * startDist;
            if (eyeSore_Random(eyeSore_ComBlindChances[runner->difficulty]) == 0) {
                hazard->comBlindF = 1;
            } else {
                hazard->comBlindF = 0;
            }
            break;
        case 2:
            hazardSlot->fallSpeed += 2.0f;
            obj->trans.y -= hazardSlot->fallSpeed;
            if (obj->trans.y < 5.0f) {
                obj->trans.y = 5.0f;
                hazard->state++;
            }
            break;
        case 3:
            hazardSlot->fallSpeed -= 7.0f;
            obj->trans.y += hazardSlot->fallSpeed;
            if (obj->trans.y < 5.0f) {
                obj->trans.y = 5.0f;
                hazard->state++;
            }
            break;
        case 4:
            if (--hazardSlot->wanderTimer < 0) {
                hazardSlot->wanderTimer = eyeSore_Random(25) + 20;
                hazardSlot->wanderDir = (u8)eyeSore_RandomByte(360);
            }
            obj->trans.x += sindf(hazardSlot->wanderDir) * 1.5f;
            obj->trans.z += cosdf(hazardSlot->wanderDir) * 1.5f;
            break;
        case 5:
            hazardSlot->scale -= 0.05;
            if (hazardSlot->scale < 0.4) {
                hazard->activeF = 0;
                hazard->soundF = 0;
            }
            if (hazardSlot->scale < 0.05) {
                obj->trans.y = 600.0f;
                hazard->state = 0;
                hazard->radius = 30.0f;
                obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
                Hu3DModelScaleSet(obj->model[1], 0.1f, 1.0f, 0.1f);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
            } else {
                hazard->radius = hazardSlot->scale * 30.0f;
                obj->scale.x = obj->scale.y = obj->scale.z = hazardSlot->scale;
                Hu3DModelScaleSet(obj->model[1], hazardSlot->scale, 1.0f, hazardSlot->scale);
            }
            break;
    }
    if (hazard->state != 5) {
        if (obj->trans.y == 5.0f) {
            Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
        } else if (obj->trans.y < 450.0f) {
            shadowScale = 1.0f - (2.0f * obj->trans.y) / 1000.0f;
            Hu3DModelScaleSet(obj->model[1], shadowScale, 1.0f, shadowScale);
            hazard->activeF = 1;
        } else if (obj->trans.y < 580.0f) {
            Hu3DModelAttrChange(obj->model[1], 4, 0);
            if (hazard->soundF == 0) {
                HuAudFXPlay(0x489);
                hazard->soundF = 1;
            }
        }
    }
    hazard->angle = eyeSore_WrapAngle(atan2df(obj->trans.x, obj->trans.z), 0.0f);
    if (obj->trans.x < -260.0f) {
        obj->trans.x = -260.0f;
    }
    if (obj->trans.x > 260.0f) {
        obj->trans.x = 260.0f;
    }
    if (obj->trans.z < -260.0f) {
        obj->trans.z = -260.0f;
    }
    if (obj->trans.z > 260.0f) {
        obj->trans.z = 260.0f;
    }
    hazard->dist = dist = sqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z);
    if (dist < eye->radius + hazard->radius) {
        obj->trans.x = sindf(hazard->angle) * (hazard->dist + 1.0f);
        obj->trans.z = cosdf(hazard->angle) * (hazard->dist + 1.0f);
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 5.0f, obj->trans.z);
}

// Creates one fireball and its shadow.
void eyeSore_InitHazard(omObjData *obj) {
    u16 index = obj->work[0];
    s32 slot = index;
    s32 type;
    EyeSoreHazard *hazard = &eyeSore_Hazards[obj->work[0]];
    void *data;
    u16 i;

    data = DataRead(0xA008C);
    obj->model[0] = ModelRead3(0xA008A, 0x2A9);
    HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "c201n_00_DEF");
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    DataClose(data);
    if (slot == 0) {
        obj->model[1] = ModelRead3(0x510006, 0x2B9);
        eyeSore_HazardShadowModel = obj->model[1];
    } else {
        obj->model[1] = Hu3DModelLink(eyeSore_HazardShadowModel);
    }
    obj->trans.x = 0.0f;
    obj->trans.y = 600.0f;
    obj->trans.z = 250.0f;
    obj->rot.x = 340.0f;
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    type = index;
    Hu3DModelScaleSet(obj->model[1], 0.1f, 1.0f, 0.1f);
    switch (type) {
        case 0:
        case 1:
            for (i = 0; i < 2; i++) {
                Hu3DModelCameraSet(obj->model[i], 1);
            }
            obj->work[1] = 0;
            break;
        case 2:
        case 3:
            for (i = 0; i < 2; i++) {
                Hu3DModelCameraSet(obj->model[i], 2);
            }
            obj->work[1] = 1;
            break;
        case 4:
        case 5:
            for (i = 0; i < 2; i++) {
                Hu3DModelCameraSet(obj->model[i], 4);
            }
            obj->work[1] = 2;
            break;
        case 6:
        case 7:
            for (i = 0; i < 2; i++) {
                Hu3DModelCameraSet(obj->model[i], 8);
            }
            obj->work[1] = 3;
            break;
    }
    hazard->angle = 0.0f;
    hazard->state = 0;
    hazard->comBlindF = 0;
    hazard->side = 0;
    hazard->activeF = 0;
    hazard->radius = 30.0f;
    hazard->obj = obj;
    hazard->soundF = 0;
    obj->func = eyeSore_UpdateHazard;
}

// Adds two fireballs per player.
void eyeSore_CreateHazards(void) {
    s8 i;
    EyeSoreModelSlot *slot;
    omObjData *obj;

    for (i = 0; i < 8; i++) {
        slot = &eyeSore_HazardSlots[i];
        obj = omAddObj(0x320, 3, 2, -1, eyeSore_InitHazard);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

// Sets the four cameras once.
void eyeSore_InitCameraViews(void) {
    u32 i;

    if (eyeSore_CameraSetF == 0) {
        eyeSore_CameraSetF = 1;
        for (i = 0; i < 4; i++) {
            CZoomM[i] = 1627.4962f;
            CRotM[i].x = 317.99966f;
            CRotM[i].y = 0.0f;
            CRotM[i].z = 0.0f;
            CenterM[i].x = 0.0f;
            CenterM[i].y = -45.0f;
            CenterM[i].z = -85.0f;
        }
    }
}

// Leaves the overlay.
void eyeSore_Exit(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Waits for the fade out, then frees the face data.
void eyeSore_WaitExitFade(omObjData *obj) {
    s8 i;
    s8 j;

    if (WipeStatGet() == 0) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 2; j++) {
                DataClose(eyeSore_FaceData[i][j]);
            }
            HmfAnimKill(eyeSore_FaceAnims[i]);
        }
        obj->func = (void (*)(omObjData *))eyeSore_Exit;
    }
}

// Fades out when practice is quit.
void eyeSore_CheckPracticeQuit(omObjData *obj) {
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 20);
        obj->func = eyeSore_WaitExitFade;
        HuAudSeqFadeOut(30);
        HuAudFXFadeOutAll(30);
    }
}

// Start message, timer, finish and results.
void eyeSore_UpdateGame(omObjData *obj) {
    switch (eyeSore_GamePhase) {
        case 0:
            GMesCreate(7);
            eyeSore_GamePhase = 1;
            eyeSore_StartTimer = 0;
            break;
        case 1:
            if (GMesStatGet() == 0) {
                eyeSore_GamePhase = 2;
                GMesCreate(26, 60, 160, 28);
            }
            if (++eyeSore_StartTimer == 43) {
                HuAudSeqPlay(0x35);
            }
            break;
        case 2:
            eyeSore_Timer--;
            GMesTimerValueSet((eyeSore_Timer + 29) / 30);
            if (eyeSore_NewFinishers != 0) {
                eyeSore_FinishedCount += eyeSore_NewFinishers;
                eyeSore_FinisherTotal += eyeSore_NewFinishers;
                eyeSore_NewFinishers = 0;
                eyeSore_BreakTies();
            }
            if (eyeSore_Timer == 0 || eyeSore_FinisherTotal >= 3) {
                GMesTimerEnd();
                GMesCreate(18);
                HuAudSeqFadeOut(120);
                eyeSore_Timer = 0;
                eyeSore_GamePhase = 3;
            }
            break;
        case 3:
            if (GMesStatGet() == 0) {
                if (++eyeSore_Timer >= 15) {
                    eyeSore_SetResults();
                    if (eyeSore_NobodyFinishedF != 0) {
                        HuAudSeqPlay(0x6C);
                        eyeSore_Timer = 144;
                    } else {
                        HuAudSeqPlay(0x65);
                        eyeSore_Timer = 98;
                    }
                    eyeSore_GamePhase = 4;
                }
            }
            break;
        case 4:
            if (--eyeSore_Timer <= 0) {
                WipeCreateOut(0, 20);
                obj->func = eyeSore_WaitExitFade;
            }
            break;
    }
}

// Resets the state and creates the game's objects.
void eyeSore_InitGame(omObjData *obj) {
    eyeSore_GamePhase = 0;
    eyeSore_Timer = 1800;
    eyeSore_NewFinishers = 0;
    eyeSore_FinisherTotal = 0;
    eyeSore_FinishedCount = 0;
    eyeSore_NobodyFinishedF = 0;
    eyeSore_InitCameraViews();
    eyeSore_CreateScenery();
    eyeSore_CreatePlayers();
    eyeSore_CreateEyes();
    eyeSore_CreateHazards();
    WipeCreateIn(0xFF, 16);
    obj->func = eyeSore_UpdateGame;
}

// Does nothing.
void eyeSore_EmptyStub(void) {
}

// Sets up the four split screen views.
void eyeSore_InitViewports(void) {
    omObjData *obj;
    s32 i;

    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 4;
    omSetStatBit(obj, 0xA0);
    omCameraInit(4);
    omCameraViewAddMulti(4);
    for (i = 0; i < 4; i++) {
        ScissorSet(i, eyeSore_Views[i].scissor[0], eyeSore_Views[i].scissor[1], eyeSore_Views[i].scissor[2], eyeSore_Views[i].scissor[3]);
        ViewportSet(i, eyeSore_Views[i].viewport[0], eyeSore_Views[i].viewport[1], eyeSore_Views[i].viewport[2], eyeSore_Views[i].viewport[3], eyeSore_Views[i].viewport[4], eyeSore_Views[i].viewport[5]);
        Hu3DCamSetPerspective(i, eyeSore_Views[i].fov, 80.0f, 8000.0f);
    }
}

// Sets up the system, lights and first objects.
void eyeSore_Init(void) {
    Hu3DAnimInit(50);
    HmfSprInit(50);
    omInitObjMan(60, 0);
    omSysObjInit();
    eyeSore_InitViewports();
    HmfLightMaxSet(1);
    HmfLightMaxSet(2);
    HmfLightDirSet(0, -33.0f, 0.0f, 115.0f);
    HmfLightDirSet(1, -33.0f, 0.0f, 115.0f);
    HmfLightDirSet(2, -33.0f, 0.0f, 115.0f);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    GMesPreload(eyeSore_PreloadChars, 0);
    GMesPreload(eyeSore_PreloadChars, 1);
    omAddObj(1000, 0, 0, -1, eyeSore_InitGame);
    omAddObj(1000, 0, 0, -1, eyeSore_CheckPracticeQuit);
    eyeSore_ClearPool();
}

const s16 eyeSore_PreloadChars[] = { -32160, -32159, -32158, 0, 0, 0, 0, 0, 0, 0 };
