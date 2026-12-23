#include "common.h"
#include "merryGoChomp.h"

// Overlay entry.
void merryGoChomp_OverlayMain(void) {
    merryGoChomp_Start();
}

// Adds two angles and wraps the result to 0-360.
f32 merryGoChomp_AddAngle(f32 angle, f32 delta) {
    angle += delta;
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Random number below max. Nothing calls it.
s32 merryGoChomp_RandomScaled(s32 max) {
    return ((u32)((rand8() & 0xFF) * max) >> 8) & 0xFF;
}

// Clears all 50 work slots.
void merryGoChomp_ClearSlots(void) {
    MerryGoChompSlot *work;
    u32 i;

    for (i = 0, work = merryGoChomp_Slots; i < 50; i++, work++) {
        work->obj = NULL;
        work->outState = 0;
        work->motion = 0;
        work->ridingF = 0;
        work->seat = 0;
        work->comSeat = 0;
        work->bonusCoin = 0;
        work->unused10 = 0;
        work->unused12 = 0;
        work->unused14 = 0;
        work->unused16 = 0;
        work->unused18 = 0;
        work->unused1C = 0;
        work->unused20 = 0;
        work->unused24 = 0;
        work->unused28 = 0;
        work->unused2C = 0;
        work->unused30 = 0;
        work->unused34 = 0;
        work->unused38 = 0;
        work->unused3C = 0;
        work->unused40 = -1;
        work->unused42 = -1;
        work->doorPos.x = work->doorPos.y = work->doorPos.z = 0.0f;
        work->unused50.x = work->unused50.y = work->unused50.z = 0.0f;
        work->unused5C.x = work->unused5C.y = work->unused5C.z = 0.0f;
        work->unused68 = 0.0f;
        work->unused6C = 0.0f;
        work->unused70 = 0.0f;
        work->unused74 = 0.0f;
        work->unused78.x = work->unused78.y = work->unused78.z = 0.0f;
    }
}

// Clears a player's controller state. Nothing calls it.
void merryGoChomp_ClearPadInput(s32 playerNo) {
    D_800CDA7C_main[GwPlayer[playerNo].pad] = 0;
    D_800D5558_main[GwPlayer[playerNo].pad] = 0;
    D_800CBB6E_main[GwPlayer[playerNo].pad] = 0;
    D_800D20A1_main[GwPlayer[playerNo].pad] = 0;
}

// Debug print of a zoom and rotation for two points. Nothing calls it.
void merryGoChomp_PrintCameraFit(f32 x0, f32 z0, f32 x1, f32 z1) {
    f32 dx;
    f32 dz;
    f32 zoom;
    f32 rot;

    dx = (x0 - x1) * 5.0f;
    dz = (z0 - z1) * 5.0f;
    if (dx < 0.0f) {
        dx = 0.0f - dx;
    }
    if (dz < 0.0f) {
        dz = 0.0f - dz;
    }
    zoom = sqrtf(dx * dx + dz * dz);
    rot = merryGoChomp_AddAngle(atan2df(dx, dz), 0.0f);
    osSyncPrintf("Zoom = %f\n", zoom);
    osSyncPrintf("Rot  = %f\n", 360.0f - rot);
}

// Random number from 0 to max - 1.
s32 merryGoChomp_RandomInt(s32 max) {
    return (s32)(rand8() & 0xFF) % max;
}

// Switches an object's model to one of its motions.
void merryGoChomp_SetMotion(omObjData *obj, u16 motion, s16 attr) {
    Hu3DMotionCopy(obj->model[0], obj->motion[motion]);
    Hu3DMotionAttrChange(obj->model[0], attr, attr);
}

// Blends into one of an object's motions.
void merryGoChomp_BlendMotion(omObjData *obj, u16 motion, s16 start, s16 end, s16 attr) {
    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[motion]].unk02, start, end, attr);
}

// Step of at most max toward a point, and the heading there.
void merryGoChomp_GetStepToward(f32 x0, f32 z0, f32 x1, f32 z1, f32 *outX, f32 *outZ, f32 *outRot, f32 max) {
    f32 dx;
    f32 dz;
    f32 dist;
    f32 scale;

    dx = x0 - x1;
    dz = z0 - z1;
    dist = sqrtf(dx * dx + dz * dz);
    if (dist == 0.0f) {
        *outX = 0.0f;
        *outZ = 0.0f;
        return;
    }
    if (dist <= max) {
        *outX = dx;
        *outZ = dz;
    } else {
        scale = dist / max;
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
    *outRot = atan2df(dx, dz);
}

// Turns 15 degrees a frame toward an angle. Returns 1 while turning.
s8 merryGoChomp_TurnToward(omObjData *obj, f32 target) {
    f32 cur;
    f32 diff;

    cur = obj->rot.y;
    diff = target - cur;
    if (diff < 0.0f) {
        diff = 0.0f - diff;
    }
    if (diff < 15.0f) {
        obj->rot.y = target;
        return 0;
    }
    if (cur < target) {
        if (diff > 180.0f) {
            obj->rot.y = merryGoChomp_AddAngle(obj->rot.y, -15.0f);
        } else {
            obj->rot.y = merryGoChomp_AddAngle(obj->rot.y, 15.0f);
        }
        return 1;
    }
    if (target < cur) {
        if (diff > 180.0f) {
            obj->rot.y = merryGoChomp_AddAngle(obj->rot.y, 15.0f);
        } else {
            obj->rot.y = merryGoChomp_AddAngle(obj->rot.y, -15.0f);
        }
        return 1;
    }
    return 0;
}

// Draws the bottom 60 lines of the background picture.
void merryGoChomp_DrawBackground(Gfx **gfxp, s32 unused1, s32 unused2) {
    Gfx *gfx;
    s32 i;
    s32 x;
    s32 y;

    gfx = *gfxp;
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, 0x3F0604);
    gSPSetGeometryMode(gfx++, 0x200404);
    gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, 255);
    gDPSetRenderMode(gfx++, 0x553048, 0);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gfx++, merryGoChomp_BackImage->unk0C);
    i = 0;
    y = 180;
    x = 0;
    for (; i < 0x3C; i += 4) {
        gDPLoadTextureTile(gfx++, merryGoChomp_BackImage->unk08, G_IM_FMT_CI, G_IM_SIZ_8b, 320, 0, 0, i, 320, i + 4, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 320 << 2, 4 << 2);
        gSPTextureRectangle(gfx++, x << 2, (y + i) << 2, (x + 320) << 2, (y + i + 4) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

// Does nothing.
void merryGoChomp_BackgroundIdle(void) {
}

// Loads the background picture and hooks up its drawing.
void merryGoChomp_InitBackground(omObjData *obj) {
    merryGoChomp_BackX = 160.0f;
    merryGoChomp_BackY = 107.0f;
    merryGoChomp_BackSpriteFile = espFileLoad(0x4E0000);
    merryGoChomp_BackSprite = InitEspriteSlot(merryGoChomp_BackSpriteFile, 0, 0);
    espAttrSet(merryGoChomp_BackSprite, 0x5000);
    espPosSet(merryGoChomp_BackSprite, merryGoChomp_BackX, merryGoChomp_BackY);
    merryGoChomp_BackImage = HuSprResGet(espFileLoad(0x4E0001));
    Hu3DModelCameraSet(Hu3DHookFuncCreate(0, merryGoChomp_DrawBackground, 2), 1);
    obj->model[0] = -1;
    obj->func = (void (*)(omObjData *))merryGoChomp_BackgroundIdle;
}

// Creates the background object.
void merryGoChomp_CreateBackground(void) {
    omObjData *obj = omAddObj(500, 1, 1, -1, merryGoChomp_InitBackground);

    obj->work[0] = 0;
    merryGoChomp_Slots[0].obj = obj;
}

// Does nothing.
void merryGoChomp_SceneryIdle(void) {
}

// Loads the scenery, with the cage door as model 1.
void merryGoChomp_InitScenery(omObjData *obj) {
    obj->model[0] = ModelRead3(0x4E0004, 0x2B9);
    obj->model[1] = ModelRead3(0x4E0005, 0x2B9);
    obj->model[2] = ModelRead3(0x4E0002, 0x2B9);
    obj->trans.x = -500.0f;
    merryGoChomp_CageDoorY = obj->trans.y = 0.0f;
    obj->trans.z = -400.0f;
    merryGoChomp_CageDoorZ = -225.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, merryGoChomp_CageDoorY, merryGoChomp_CageDoorZ);
    Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[1], 2);
    Hu3DModelCameraSet(obj->model[2], 2);
    obj->func = (void (*)(omObjData *))merryGoChomp_SceneryIdle;
}

// Creates the scenery object.
void merryGoChomp_CreateScenery(void) {
    merryGoChomp_SceneryObj = omAddObj(700, 4, 1, -1, merryGoChomp_InitScenery);
}

// Turns the ride, lowers it, and swaps it for the next round's one.
void merryGoChomp_UpdateRide(omObjData *obj) {
    MerryGoChompRideView *ride = (MerryGoChompRideView *)&merryGoChomp_Slots[25];

    obj->rot.y = merryGoChomp_AddAngle(obj->rot.y, -merryGoChomp_SpinSpeed);
    switch (merryGoChomp_Phase) {
        case 0:
            merryGoChomp_SpinSpeed = 3.0f;
            ride->risingF = 0;
            ride->soundStep = 0;
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            if (merryGoChomp_Timer < 50) {
                if (obj->trans.y > 0.0f) {
                    obj->trans.y -= 10.0f;
                } else {
                    obj->trans.y = 0.0f;
                }
            }
            break;
        case 5:
            break;
        case 6:
            break;
        case 7:
            break;
        case 8:
            break;
        case 9:
            if (merryGoChomp_Timer == 50) {
                if (ride->risingF == 0) {
                    if (ride->soundStep == 0) {
                        HuAudFXPlay(0x473);
                        ride->soundStep++;
                    }
                    if (obj->trans.y > -650.0f) {
                        obj->trans.y -= 15.0f;
                    } else {
                        Hu3DModelAttrChange(obj->model[ride->modelNo], 4, 4);
                        ride->modelNo++;
                        Hu3DModelAttrChange(obj->model[ride->modelNo], 4, 0);
                        ride->risingF = 1;
                        if (merryGoChomp_Round == 0) {
                            obj->rot.y = 0.0f;
                        }
                        if (merryGoChomp_Round == 1) {
                            obj->rot.y = 30.0f;
                        }
                    }
                } else {
                    if (ride->soundStep == 1) {
                        HuAudFXPlay(0x473);
                        ride->soundStep++;
                    }
                    if (obj->trans.y < 500.0f) {
                        obj->trans.y += 15.0f;
                    } else {
                        obj->trans.y = 500.0f;
                        merryGoChomp_DoneFlags |= 8;
                        if (ride->soundStep == 2) {
                            HuAudFXPlay(0x478);
                            ride->soundStep++;
                        }
                    }
                }
            }
            break;
    }
    Hu3DModelPosSet(obj->model[ride->modelNo], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[ride->modelNo], obj->rot.x, obj->rot.y, obj->rot.z);
}

// Loads the ride models and frees all seats.
void merryGoChomp_InitRide(omObjData *obj) {
    obj->model[0] = ModelRead3(0x4E0006, 0x2B9);
    obj->model[1] = ModelRead3(0x4E0007, 0x2B9);
    obj->model[2] = ModelRead3(0x4E0008, 0x2B9);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->model[3] = ModelRead3(0x4E0009, 0x2B9);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    merryGoChomp_RideModelNo = 1;
    obj->trans.x = 0.0f;
    obj->trans.y = 500.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
    merryGoChomp_SeatFreeF[0] = 1;
    merryGoChomp_SeatFreeF[1] = 1;
    merryGoChomp_SeatFreeF[2] = 1;
    merryGoChomp_SeatFreeF[3] = 1;
    merryGoChomp_SeatFreeF[4] = 1;
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    Hu3DModelCameraSet(obj->model[2], 1);
    Hu3DModelCameraSet(obj->model[3], 1);
    obj->func = merryGoChomp_UpdateRide;
}

// Creates the ride object.
void merryGoChomp_CreateRide(void) {
    merryGoChomp_RideObj = omAddObj(600, 5, 1, -1, merryGoChomp_InitRide);
}

// Plays a footstep every 11 frames.
void merryGoChomp_PlayStepSound(omObjData *obj) {
    MerryGoChompPlayer *player = &merryGoChomp_Players[obj->work[0]];

    if (obj->work[2] == 0) {
        if (player->se != 0) {
            HuAudFXStop(player->se);
        }
        player->se = CharFXPlayPlayer(0x28, obj->work[0]);
    }
    obj->work[2] = (obj->work[2] + 1) % 11;
}

// Changes a player's motion if it differs.
void merryGoChomp_SetPlayerMotion(omObjData *obj, s8 motion) {
    u32 playerNo = obj->work[0];
    s8 chr = GwPlayer[playerNo].chr;
    MerryGoChompMotionView *player = (MerryGoChompMotionView *)&merryGoChomp_Players[playerNo];
    s16 attr;

    if (player->motion != motion) {
        switch (motion) {
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
                attr = 0;
                break;
            case 0:
                attr = 2;
                break;
            case 1:
                attr = 2;
                break;
            case 2:
                attr = 2;
                break;
            case 3:
                attr = 2;
                break;
            case 4:
                attr = 2;
                break;
            case 5:
                attr = 2;
                break;
            default:
                attr = 2;
                break;
        }
        Hu3DMotionSpeedSet(obj->model[0], 1.0f);
        merryGoChomp_BlendMotion(obj, motion, 0, 5, attr);
        player->motion = motion;
        if (motion == 9) {
            CharVoicePlay((merryGoChomp_CharSoundBanks[chr] << 16) | 0x30);
        }
    }
}

// Takes the seat now in position if it is free. Returns 1 on success.
s32 merryGoChomp_TryTakeSeat(omObjData *obj) {
    MerryGoChompSlot *player;
    MerryGoChompSlot *ride;
    s8 seat;
    f32 rot;

    player = &merryGoChomp_Slots[obj->work[0] + 5];
    seat = 99;
    ride = &merryGoChomp_Slots[25];
    rot = merryGoChomp_AddAngle(ride->obj->rot.y, -120.0f);
    if (!(GwPlayer[obj->work[0]].stat & 1)) {
        switch (merryGoChomp_Round) {
            case 0:
                if ((rot >= 324.0f) | (rot < 36.0f)) {
                    seat = 0;
                }
                if ((rot >= 36.0f) & (rot < 108.0f)) {
                    seat = 1;
                }
                if ((rot >= 108.0f) & (rot < 180.0f)) {
                    seat = 2;
                }
                if ((rot >= 180.0f) & (rot < 252.0f)) {
                    seat = 3;
                }
                if ((rot >= 252.0f) & (rot < 324.0f)) {
                    seat = 4;
                }
                break;
            case 1:
                if ((rot >= 315.0f) | (rot < 45.0f)) {
                    seat = 0;
                }
                if ((rot >= 45.0f) & (rot < 135.0f)) {
                    seat = 1;
                }
                if ((rot >= 135.0f) & (rot < 225.0f)) {
                    seat = 2;
                }
                if ((rot >= 225.0f) & (rot < 315.0f)) {
                    seat = 3;
                }
                break;
            case 2:
                if ((rot >= 300.0f) | (rot < 60.0f)) {
                    seat = 0;
                }
                if ((rot >= 60.0f) & (rot < 180.0f)) {
                    seat = 1;
                }
                if ((rot >= 180.0f) & (rot < 300.0f)) {
                    seat = 2;
                }
                break;
        }
    } else {
        switch (merryGoChomp_Round) {
            case 0:
                if ((rot >= 324.0f) | (rot < 36.0f)) {
                    seat = 0;
                }
                if ((rot >= 36.0f) & (rot < 108.0f)) {
                    seat = 1;
                }
                if ((rot >= 108.0f) & (rot < 180.0f)) {
                    seat = 2;
                }
                if ((rot >= 180.0f) & (rot < 252.0f)) {
                    seat = 3;
                }
                if ((rot >= 252.0f) & (rot < 324.0f)) {
                    seat = 4;
                }
                break;
            case 1:
                if (rot >= 315.0f) {
                    seat = 0;
                }
                if ((rot >= 45.0f) & (rot < 90.0f)) {
                    seat = 1;
                }
                if ((rot >= 135.0f) & (rot < 180.0f)) {
                    seat = 2;
                }
                if ((rot >= 225.0f) & (rot < 270.0f)) {
                    seat = 3;
                }
                break;
            case 2:
                if (rot >= 300.0f) {
                    seat = 0;
                }
                if ((rot >= 60.0f) & (rot < 120.0f)) {
                    seat = 1;
                }
                if ((rot >= 180.0f) & (rot < 240.0f)) {
                    seat = 2;
                }
                break;
        }
        if (seat == 99) {
            return 0;
        }
    }
    if (!(GwPlayer[obj->work[0]].stat & 1) || merryGoChomp_Timer <= 0) {
        if (merryGoChomp_SeatFreeF[seat] != 0) {
            player->seat = seat;
            merryGoChomp_SeatOwners[player->seat] = obj->work[0];
            merryGoChomp_SeatFreeF[seat] = 0;
            return 1;
        }
    } else if (player->comSeat == seat) {
        player->seat = seat;
        merryGoChomp_SeatOwners[player->seat] = obj->work[0];
        merryGoChomp_SeatFreeF[seat] = 0;
        return 1;
    }
    return 0;
}

// Aims a jump at where the chosen seat will be.
void merryGoChomp_StartJump(omObjData *obj) {
    MerryGoChompPlayer *player = &merryGoChomp_Players[obj->work[0]];
    omObjData *ride = merryGoChomp_Players[20].obj;
    MerryGoChompWalk *walk = &merryGoChomp_Walks[obj->work[0]];
    f32 angle;

    angle = merryGoChomp_AddAngle(ride->rot.y, -merryGoChomp_SeatAngles[merryGoChomp_Round][player->seat]);
    angle = merryGoChomp_AddAngle(angle, -(merryGoChomp_SpinSpeed * 15.0f));
    walk->stepX = sindf(angle) * 180.0f;
    walk->stepZ = cosdf(angle) * 180.0f;
    walk->stepX = (walk->stepX - obj->trans.x) / 15.0f;
    walk->stepZ = (walk->stepZ - obj->trans.z) / 15.0f;
    walk->rotY = atan2df(walk->stepX, walk->stepZ);
    merryGoChomp_SetMotion(obj, 6, 0);
    Hu3DMotionSpeedSet(obj->model[0], 1.5f);
    player->motion = 6;
}

// Moves a player by their current step.
void merryGoChomp_StepPlayer(omObjData *obj) {
    MerryGoChompWalk *walk = &merryGoChomp_Walks[obj->work[0]];

    obj->trans.x += walk->stepX;
    obj->trans.z += walk->stepZ;
    obj->rot.y = walk->rotY;
}

// Splits a heading into x and z steps.
void merryGoChomp_GetWalkStep(omObjData *obj, f32 *x, f32 *z, f32 s) {
    f32 a;
    s16 q;

    a = obj->rot.y;
    q = 0;
    if (a >= 90.0f) {
        q = 1;
    }
    if (a >= 180.0f) {
        q++;
    }
    if (a >= 270.0f) {
        q++;
    }
    switch (q) {
        case 0:
            *x = a * s;
            *z = (90.0f - a) * s;
            break;
        case 1:
            a -= 90.0f;
            *x = (90.0f - a) * s;
            *z = -(a * s);
            break;
        case 2:
            a -= 180.0f;
            *x = -(a * s);
            *z = -(90.0f - a) * s;
            break;
        case 3:
            a -= 270.0f;
            *x = -(90.0f - a) * s;
            *z = a * s;
            break;
    }
}

// Records each player's side. Returns the one facing the Chomp, or -1.
s8 merryGoChomp_FindCaughtPlayer(void) {
    MerryGoChompWalk *walk;
    MerryGoChompPlayer *player;
    omObjData *obj;
    f32 angle;
    s8 i;
    s8 side;
    s8 caught = -1;

    for (i = 0; i < 4; i++) {
        player = &merryGoChomp_Players[i];
        obj = player->obj;
        if (player->outState != 0) {
            continue;
        }
        walk = &merryGoChomp_Walks[i];
        side = -1;
        angle = merryGoChomp_AddAngle(atan2df(obj->trans.x, obj->trans.z), 0.0f);
        switch (merryGoChomp_Round) {
            case 0:
                if ((angle >= 306.0f) | (angle < 18.0f)) {
                    side = 0;
                }
                if ((angle >= 18.0f) & (angle < 90.0f)) {
                    side = 1;
                }
                if ((angle >= 90.0f) & (angle < 162.0f)) {
                    side = 2;
                }
                if ((angle >= 162.0f) & (angle < 234.0f)) {
                    side = 3;
                }
                if ((angle >= 234.0f) & (angle < 306.0f)) {
                    caught = i;
                }
                break;
            case 1:
                if ((angle >= 315.0f) | (angle < 45.0f)) {
                    side = 0;
                }
                if ((angle >= 45.0f) & (angle < 135.0f)) {
                    side = 1;
                }
                if ((angle >= 135.0f) & (angle < 225.0f)) {
                    side = 2;
                }
                if ((angle >= 225.0f) & (angle < 315.0f)) {
                    caught = i;
                }
                break;
            case 2:
                if ((angle >= 330.0f) | (angle < 90.0f)) {
                    side = 0;
                }
                if ((angle >= 90.0f) & (angle < 210.0f)) {
                    side = 1;
                }
                if ((angle >= 210.0f) & (angle < 330.0f)) {
                    caught = i;
                }
                break;
        }
        walk->side = side;
    }
    return caught;
}

// Walks a player off the ride and back to a start spot.
void merryGoChomp_UpdateClimbBack(omObjData *obj) {
    s8 playerNo = obj->work[0];
    MerryGoChompPlayer *player = &merryGoChomp_Players[playerNo];
    MerryGoChompWalk *walk = &merryGoChomp_Walks[playerNo];

    if (player->outState != 0) {
        return;
    }
    switch (walk->state) {
        case 0:
            walk->jumpFrame = 0;
            walk->pushedTimer = 0;
            walk->posX = obj->trans.x;
            walk->posZ = obj->trans.z;
            walk->speed = 18.0f;
            walk->angle = merryGoChomp_AddAngle(atan2df(obj->trans.x, obj->trans.z), 0.0f);
            merryGoChomp_SetPlayerMotion(obj, 1);
            walk->state++;
            merryGoChomp_ClimbedCount = 0;
            break;
        case 1:
            walk->posX += sindf(walk->angle) * walk->speed;
            walk->posZ += cosdf(walk->angle) * walk->speed;
            if (sqrtf(walk->posX * walk->posX + walk->posZ * walk->posZ) > 350.0f) {
                walk->state++;
            }
            break;
        case 2:
            if (walk->pushedTimer != 0) {
                merryGoChomp_SetPlayerMotion(obj, 0);
                walk->pushedTimer++;
                if (walk->pushedTimer < 16) {
                    break;
                }
                merryGoChomp_SetPlayerMotion(obj, 1);
                walk->pushedTimer = 0;
            }
            walk->angle = merryGoChomp_AddAngle(atan2df(410.0f - walk->posX, 100.0f - walk->posZ), 0.0f);
            walk->posX += sindf(walk->angle) * walk->speed;
            walk->posZ += cosdf(walk->angle) * walk->speed;
            if (walk->speed == 0.0f) {
                merryGoChomp_SetPlayerMotion(obj, 0);
            } else {
                merryGoChomp_SetPlayerMotion(obj, 1);
            }
            if (walk->posX > 390.0f && walk->posX < 430.0f && walk->posZ > 80.0f && walk->posZ < 120.0f) {
                walk->state++;
            }
            break;
        case 3:
            if (walk->pushedTimer != 0) {
                merryGoChomp_SetPlayerMotion(obj, 0);
                walk->pushedTimer++;
                if (walk->pushedTimer < 16) {
                    break;
                }
                merryGoChomp_SetPlayerMotion(obj, 1);
                walk->pushedTimer = 0;
            }
            walk->angle = merryGoChomp_AddAngle(atan2df(490.0f - walk->posX, -20.0f - walk->posZ), 0.0f);
            walk->posX += sindf(walk->angle) * walk->speed;
            walk->posZ += cosdf(walk->angle) * walk->speed;
            if (walk->speed == 0.0f) {
                merryGoChomp_SetPlayerMotion(obj, 0);
            } else {
                merryGoChomp_SetPlayerMotion(obj, 1);
            }
            if (walk->posX > 470.0f && walk->posX < 510.0f && walk->posZ > -40.0f && walk->posZ < 0.0f) {
                walk->state++;
                obj->work[1] = merryGoChomp_ClimbedCount;
                merryGoChomp_ClimbedCount++;
            }
            break;
        case 4:
            merryGoChomp_SetPlayerMotion(obj, 2);
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            obj->rot.y = 210.0f;
            if (obj->trans.y < 630.0f) {
                obj->trans.y += 10.0f;
            } else {
                obj->trans.y = 630.0f;
                merryGoChomp_SetPlayerMotion(obj, 6);
                walk->stepX = (merryGoChomp_StartSpotX[obj->work[1]] - walk->posX) / 17.0f;
                walk->stepZ = (merryGoChomp_StartSpotZ[obj->work[1]] - walk->posZ) / 17.0f;
                walk->rotY = atan2df(walk->stepX, walk->stepZ);
                walk->jumpFrame = 0;
                walk->state++;
            }
            break;
        case 5:
            if (walk->jumpFrame == 0) {
                CharFXPlayPlayer(0x3A, obj->work[0]);
            }
            Hu3DModelAttrChange(obj->model[1], 4, 0);
            merryGoChomp_StepPlayer(obj);
            walk->jumpingF = 1;
            obj->trans.y += merryGoChomp_JumpHeights[walk->jumpFrame];
            player->scale = merryGoChomp_JumpShadowScales[walk->jumpFrame];
            walk->jumpFrame++;
            if (walk->jumpFrame > 16) {
                walk->jumpingF = 0;
                merryGoChomp_SetPlayerMotion(obj, 0);
                walk->state++;
                CharFXPlayPlayer(0x31, obj->work[0]);
            }
            break;
        case 6:
            if (merryGoChomp_TurnToward(obj, 330.0f) != 0) {
                merryGoChomp_SetPlayerMotion(obj, 1);
            } else {
                merryGoChomp_SetPlayerMotion(obj, 0);
                merryGoChomp_DoneFlags |= 1 << obj->work[1];
                walk->state++;
            }
            break;
        case 7:
            break;
    }
    if (player->motion == 1) {
        merryGoChomp_PlayStepSound(obj);
    }
}

// Keeps climbing players apart and off the ride.
void merryGoChomp_SeparatePlayers(void) {
    MerryGoChompWalk *walk;
    MerryGoChompWalk *otherWalk;
    MerryGoChompPlayer *player;
    MerryGoChompPlayer *otherPlayer;
    omObjData *obj;
    omObjData *otherObj;
    f32 angle;
    f32 dx;
    f32 dz;
    f32 dist;
    s16 push;
    s8 again;
    s8 i;
    s8 j;

    push = 0;
    for (i = 0; i < 4; i++) {
        walk = &merryGoChomp_Walks[i];
        player = &merryGoChomp_Players[i];
        obj = player->obj;
        if (walk->state >= 2 && player->outState == 0) {
            dist = sqrtf(walk->posX * walk->posX + walk->posZ * walk->posZ);
            if (dist < 350.0f) {
                angle = merryGoChomp_AddAngle(atan2df(walk->posX, walk->posZ), 0.0f);
                walk->posX = sindf(angle) * 350.0f;
                walk->posZ = cosdf(angle) * 350.0f;
            }
        }
    }
    do {
        again = 0;
        for (i = 0; i < 4; i++) {
            walk = &merryGoChomp_Walks[i];
            player = &merryGoChomp_Players[i];
            obj = player->obj;
            if (player->outState != 0 || obj->trans.y > 5.0f) {
                continue;
            }
            for (j = 0; j < 4; j++) {
                if (i == j) {
                    continue;
                }
                otherWalk = &merryGoChomp_Walks[j];
                otherPlayer = &merryGoChomp_Players[j];
                otherObj = otherPlayer->obj;
                if (otherPlayer->outState != 0) {
                    continue;
                }
                dx = walk->posX - otherWalk->posX;
                dz = walk->posZ - otherWalk->posZ;
                if (sqrtf(dx * dx + dz * dz) < 120.0f) {
                    dx = walk->posX - 490.0f;
                    dz = walk->posZ + 20.0f;
                    dist = sqrtf(dx * dx + dz * dz);
                    dx = otherWalk->posX - 490.0f;
                    dz = otherWalk->posZ + 20.0f;
                    if (dist < sqrtf(dx * dx + dz * dz)) {
                        push = 2;
                    }
                    if (obj->trans.y > 5.0f && obj->trans.y < 160.0f) {
                        push = 2;
                    }
                    if (otherObj->trans.y > 5.0f && otherObj->trans.y < 160.0f) {
                        push = 1;
                    }
                    if (obj->trans.y > 160.0f) {
                        push = 0;
                    }
                    if (otherObj->trans.y > 160.0f) {
                        push = 0;
                    }
                    switch (push) {
                        case 0:
                            break;
                        case 1:
                            angle = merryGoChomp_AddAngle(atan2df(walk->posX - otherWalk->posX, walk->posZ - otherWalk->posZ), 0.0f);
                            walk->posX = sindf(angle) * 121.0f + otherWalk->posX;
                            walk->posZ = cosdf(angle) * 121.0f + otherWalk->posZ;
                            again = 1;
                            walk->pushedTimer = 1;
                            break;
                        case 2:
                            angle = merryGoChomp_AddAngle(atan2df(otherWalk->posX - walk->posX, otherWalk->posZ - walk->posZ), 0.0f);
                            otherWalk->posX = sindf(angle) * 121.0f + walk->posX;
                            otherWalk->posZ = cosdf(angle) * 121.0f + walk->posZ;
                            again = 1;
                            break;
                    }
                }
            }
        }
    } while (again != 0);
    for (i = 0; i < 4; i++) {
        walk = &merryGoChomp_Walks[i];
        player = &merryGoChomp_Players[i];
        obj = player->obj;
        if (player->outState == 0 && walk->state < 5) {
            obj->trans.x = walk->posX;
            obj->trans.z = walk->posZ;
            obj->rot.y = walk->angle;
        }
    }
}

// Runs one player for the current phase.
void merryGoChomp_UpdatePlayer(omObjData *obj) {
    s8 playerNo = obj->work[0];
    MerryGoChompPlayer *player = &merryGoChomp_Players[playerNo];
    MerryGoChompWalk *walk = &merryGoChomp_Walks[playerNo];
    s8 freeSeats[5];
    s8 count;
    s8 i;

    if (player->outState != 0) {
        if (player->outState == 2) {
            Hu3DMotionSpeedSet(obj->model[0], 1.0f);
            player->outState = 3;
        }
        return;
    }
    switch (merryGoChomp_Phase) {
        case 0:
            walk->state = 0;
            walk->jumpFrame = 0;
            player->comSeat = -1;
            merryGoChomp_SetPlayerMotion(obj, 0);
            break;
        case 1:
            if (merryGoChomp_Timer < 144 && obj->work[1] == merryGoChomp_Turn) {
                if (merryGoChomp_Timer > 0) {
                    if (GwPlayer[playerNo].stat & 1) {
                        if (player->comSeat < 0) {
                            for (i = 0, count = 0; i < 5 - merryGoChomp_Round; i++) {
                                if (merryGoChomp_SeatFreeF[i] != 0) {
                                    freeSeats[count] = i;
                                    count++;
                                }
                            }
                            player->comSeat = freeSeats[merryGoChomp_RandomInt(count)];
                        }
                    } else if (!(D_800D5558_main[obj->work[3]] & 0x8000)) {
                        break;
                    }
                }
                if ((s8)merryGoChomp_TryTakeSeat(obj) != 0) {
                    merryGoChomp_DoneFlags = 1;
                    merryGoChomp_StartJump(obj);
                }
            }
            break;
        case 2:
            if (obj->work[1] == merryGoChomp_Turn) {
                if (merryGoChomp_Timer == 0) {
                    CharFXPlayPlayer(0x3A, obj->work[0]);
                }
                if (merryGoChomp_Timer < 15) {
                    walk->jumpingF = 1;
                    obj->trans.x += walk->stepX;
                    obj->trans.z += walk->stepZ;
                    obj->trans.y += merryGoChomp_JumpHeights[merryGoChomp_Timer];
                    obj->rot.y = walk->rotY;
                    player->scale = merryGoChomp_JumpShadowScales[merryGoChomp_Timer];
                }
                if (merryGoChomp_Timer == 10) {
                    merryGoChomp_SetPlayerMotion(obj, 0);
                }
                if (merryGoChomp_Timer == 15) {
                    CharFXPlayPlayer(0x31, obj->work[0]);
                    walk->jumpingF = 0;
                    player->angle = merryGoChomp_AddAngle(atan2df(obj->trans.x, obj->trans.z), 0.0f);
                    player->radius = sqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z);
                    player->ridingF++;
                }
            } else if (player->ridingF == 0) {
                merryGoChomp_SetPlayerMotion(obj, 1);
                merryGoChomp_PlayStepSound(obj);
                obj->trans.x -= 7.0f;
                obj->trans.z += 4.0f;
            }
            break;
        case 3:
            merryGoChomp_SetPlayerMotion(obj, 0);
            break;
        case 4:
            if (merryGoChomp_Timer < 50) {
                merryGoChomp_SetPlayerMotion(obj, 5);
                if (obj->trans.y > 5.0f) {
                    obj->trans.y -= 10.0f;
                } else {
                    obj->trans.y = 5.0f;
                }
            }
            break;
        case 5:
            if (merryGoChomp_Timer < 30) {
                player->ridingF = 0;
                if (walk->side == -1) {
                    player->bonusCoin = 3 - merryGoChomp_Round;
                }
            } else if (walk->side == -1) {
                if (merryGoChomp_TurnToward(obj, 270.0f) == 0) {
                    merryGoChomp_SetPlayerMotion(obj, 7);
                    CharFXPlayPlayer(0x286, obj->work[0]);
                    player->outState = 1;
                }
            } else if (merryGoChomp_TurnToward(obj, 0.0f) == 0) {
                if (merryGoChomp_Round == 2) {
                    merryGoChomp_Winner = obj;
                    merryGoChomp_SetPlayerMotion(obj, 0);
                } else {
                    merryGoChomp_SetPlayerMotion(obj, 8);
                }
            }
            break;
        case 9:
            merryGoChomp_UpdateClimbBack(obj);
            break;
        case 6:
            if (merryGoChomp_TurnToward(obj, 0.0f) == 0) {
                merryGoChomp_SetPlayerMotion(obj, 8);
            }
            break;
        case 7:
            merryGoChomp_SetPlayerMotion(obj, 5);
            break;
        case 8:
            break;
    }
    if (player->ridingF != 0) {
        player->angle = merryGoChomp_AddAngle(player->angle, -merryGoChomp_SpinSpeed);
        obj->trans.x = sindf(player->angle) * player->radius;
        obj->trans.z = cosdf(player->angle) * player->radius;
        obj->rot.y = merryGoChomp_AddAngle(obj->rot.y, -merryGoChomp_SpinSpeed);
    }
    if (walk->jumpingF == 0) {
        player->shadowY = obj->trans.y;
    }
    if (obj->trans.y > 505.0f) {
        player->shadowY = 505.0f;
    }
    if (obj->trans.y <= 5.0f) {
        player->shadowY = 5.0f;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, player->shadowY, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], player->scale, 1.0f, player->scale);
}

// Loads a player's model and motions and puts them on a start spot.
void merryGoChomp_InitPlayer(omObjData *obj) {
    u16 no = obj->work[0];
    MerryGoChompPlayer *entry = &merryGoChomp_Players[no];
    u16 chr = GwPlayer[no].chr;

    obj->model[0] = ModelRead3(D_800A178C_main[chr][0] | D_800A178C_main[chr][3], 0x2B9);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 2));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 21));
    MotionRead(obj, 5, HuCharDataIdGet(chr, 8));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 139));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 41));
    MotionRead(obj, 7, HuCharDataIdGet(chr, 122));
    MotionRead(obj, 6, HuCharDataIdGet(chr, 4));
    MotionRead(obj, 8, HuCharDataIdGet(chr, 51));
    MotionRead(obj, 9, HuCharDataIdGet(chr, 48));
    MotionRead(obj, 10, HuCharDataIdGet(chr, 55));
    obj->model[1] = ModelRead(0, 0xC9);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 0.0f, 0.0f);
    omSetTra(obj, merryGoChomp_StartSpotX[obj->work[1]], 505.0f, merryGoChomp_StartSpotZ[obj->work[1]]);
    omSetRot(obj, 0.0f, 330.0f, 0.0f);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    entry->scale = 1.0f;
    merryGoChomp_SetMotion(obj, 0, 2);
    entry->motion = 0;
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[1], 2);
    merryGoChomp_Walks[no].stepX = 0.0f;
    merryGoChomp_Walks[no].stepZ = 0.0f;
    merryGoChomp_Walks[no].rotY = 0.0f;
    merryGoChomp_Walks[no].state = 0;
    merryGoChomp_Walks[no].jumpFrame = 0;
    merryGoChomp_Walks[no].jumpingF = 0;
    merryGoChomp_Turn = 0;
    obj->work[3] = GwPlayer[no].pad;
    obj->func = merryGoChomp_UpdatePlayer;
}

// Creates the four players in a random turn order.
void merryGoChomp_CreatePlayers(void) {
    s8 order[4];
    MerryGoChompPlayer *slot;
    omObjData *obj;
    u16 playerNo = 0;
    s8 i;
    s8 j;
    s8 k;

    for (i = 0; i < 4; i++) {
        order[i] = i;
    }
    for (i = 0; i < 4; i++) {
        switch (i) {
            case 0:
                playerNo = 0;
                break;
            case 1:
                playerNo = 1;
                break;
            case 2:
                playerNo = 2;
                break;
            case 3:
                playerNo = 3;
                break;
        }
        slot = &merryGoChomp_Players[i];
        obj = omAddObj(800, 3, 12, -1, merryGoChomp_InitPlayer);
        obj->work[0] = playerNo;
        slot->obj = obj;
        k = merryGoChomp_RandomInt(4 - i);
        obj->work[1] = order[k];
        order[k] = -1;
        for (j = 1; j < 4 - i; j++) {
            if (order[j - 1] == -1) {
                order[j - 1] = order[j];
                order[j] = -1;
            }
        }
    }
}

// Writes each player's bonus coin value.
void merryGoChomp_SetBonusCoins(void) {
    s8 i;
    MerryGoChompPlayer *entries;

    for (i = 0, entries = merryGoChomp_Players; i < 4; i++) {
        GwPlayer[entries[i].obj->work[0]].bonusCoin = entries[i].bonusCoin;
    }
}

// Drags the chain links between the Chomp and its post.
void merryGoChomp_UpdateChain(omObjData *obj) {
    MerryGoChompChompWork *work = (MerryGoChompChompWork *)&merryGoChomp_Slots[10];
    MerryGoChompLink *link;
    f32 angle;
    f32 speed;
    f32 dx;
    f32 dz = 0.0f;
    f32 dist;
    s8 i;

    if (work->moveX != dz || work->moveZ != dz || work->prevRotY != obj->rot.y) {
        obj->trans.x += work->moveX;
        obj->trans.z += work->moveZ;
        angle = merryGoChomp_AddAngle(obj->rot.y, 180.0f);
        merryGoChomp_ChainLinks->x = sindf(angle) * 70.0f + obj->trans.x;
        merryGoChomp_ChainLinks->z = cosdf(angle) * 70.0f + obj->trans.z;
        speed = work->moveSpeed > 15.0f ? 2.0f : 5.0f;
        for (i = 1; i < 6; i++) {
            link = &merryGoChomp_ChainLinks[i];
            dx = merryGoChomp_ChainLinks[i - 1].x - link->x;
            dz = merryGoChomp_ChainLinks[i - 1].z - link->z;
            dist = dx * dx + dz * dz;
            if (dist > 5625.0f) {
                link->x = dx / speed + link->x;
                link->z = dz / speed + link->z;
            }
            Hu3DModelPosSet(obj->model[i], link->x, 30.0f, link->z);
            Hu3DModelPosSet(obj->model[i + 6], link->x, 5.0f, link->z);
        }
        link = &merryGoChomp_ChainLinks[5];
        if (link->x != merryGoChomp_ChainPostPos.x || link->z != merryGoChomp_ChainPostPos.z) {
            link->x = merryGoChomp_ChainPostPos.x;
            link->z = merryGoChomp_ChainPostPos.z;
            for (i = 4; i >= 0; i--) {
                link = &merryGoChomp_ChainLinks[i];
                dx = merryGoChomp_ChainLinks[i + 1].x - link->x;
                dz = merryGoChomp_ChainLinks[i + 1].z - link->z;
                dist = dx * dx + dz * dz;
                if (dist > 5625.0f) {
                    link->x = dx / speed + link->x;
                    link->z = dz / speed + link->z;
                }
                Hu3DModelPosSet(obj->model[i], link->x, 30.0f, link->z);
                Hu3DModelPosSet(obj->model[i + 6], link->x, 5.0f, link->z);
            }
        }
    }
    work->prevRotY = obj->rot.y;
}

// The Chomp: wanders, goes to its post, bites and carries to the cage.
void merryGoChomp_UpdateChomp(omObjData *obj) {
    f32 ignoredRot = 0.0f;
    MerryGoChompChompWork *chomp = (MerryGoChompChompWork *)&merryGoChomp_Slots[10];
    MerryGoChompSlot *playerSlot = &merryGoChomp_Slots[merryGoChomp_CaughtPlayerNo + 5];
    omObjData *player = playerSlot->obj;
    MerryGoChompWalk *walk = &merryGoChomp_Walks[player->work[0]];
    omObjData *cage = merryGoChomp_Slots[15].obj;
    omObjData *eff = merryGoChomp_Slots[30].obj;
    MerryGoChompSlot *cageSlot = &merryGoChomp_Slots[15];
    s8 r;
    s16 mdl;
    f32 dx;
    f32 dz;
    f32 x;

    switch (merryGoChomp_Phase) {
        case 9:
            if (chomp->catchStep != 0) {
                chomp->postStep = 0;
                chomp->step = 0;
                break;
            }
        case 0:
        case 1:
        case 2:
        case 3:
            if (chomp->restTimer > 0) {
                chomp->restTimer--;
                break;
            }
            if (chomp->step == 0) {
                chomp->step = 1;
                r = merryGoChomp_RandomInt(8);
                if (chomp->wanderSpot != r) {
                    chomp->wanderSpot = r;
                } else {
                    chomp->wanderSpot = (r + 1) % 8;
                }
                chomp->targetX = merryGoChomp_WanderX[chomp->wanderSpot];
                chomp->targetZ = merryGoChomp_WanderZ[chomp->wanderSpot];
            }
            chomp->heading = atan2df(chomp->targetX - obj->trans.x, chomp->targetZ - obj->trans.z);
            chomp->heading = merryGoChomp_AddAngle(chomp->heading, 0.0f);
            merryGoChomp_TurnToward(obj, chomp->heading);
            merryGoChomp_GetWalkStep(obj, &chomp->moveX, &chomp->moveZ, 0.1f);
            dx = chomp->targetX - obj->trans.x;
            dz = chomp->targetZ - obj->trans.z;
            if (dx * dx + dz * dz < 900.0f) {
                chomp->step = 0;
            }
            if (merryGoChomp_RandomInt(65) == 0) {
                chomp->restTimer = merryGoChomp_RandomInt(15) + 15;
                chomp->step = 0;
                chomp->moveX = 0.0f;
                chomp->moveZ = 0.0f;
            }
            break;
        case 4:
            switch (chomp->postStep) {
                case 0:
                    merryGoChomp_GetStepToward(-450.0f, 0.0f, obj->trans.x, obj->trans.z, &chomp->moveX, &chomp->moveZ,
                                                 &obj->rot.y, 13.0f);
                    if (chomp->moveX + chomp->moveZ == 0.0f) {
                        merryGoChomp_TurnToward(obj, 90.0f);
                        if (merryGoChomp_Timer >= 110) {
                            chomp->postStep = 1;
                        }
                    }
                    break;
                case 1:
                    if (obj->rot.z < 40.0f) {
                        obj->rot.z += 4.0f;
                    }
                    if (obj->trans.y < 70.0f) {
                        obj->trans.y += 7.0f;
                    }
                    if (obj->trans.x < -350.0f) {
                        obj->trans.x += 10.0f;
                    }
                    if (chomp->motion != 2) {
                        merryGoChomp_BlendMotion(obj, 2, 0, 10, 2);
                        Hu3DMotionSpeedSet(obj->model[0], 2.0f);
                        chomp->motion = 2;
                        chomp->swayStep = 5.0f;
                        chomp->unused38 = 90.0f;
                    }
                    if (obj->trans.x <= -350.0f) {
                        chomp->postStep = 3;
                    }
                    break;
                case 2:
                    if (obj->rot.y > 120.0f) {
                        chomp->swayStep = -5.0f;
                    }
                    if (obj->rot.y < 60.0f) {
                        chomp->swayStep = 5.0f;
                    }
                    obj->rot.y += chomp->swayStep;
                    obj->trans.x = sindf(obj->rot.y) * 100.0f + -700.0f;
                    obj->trans.z = cosdf(obj->rot.y) * 60.0f;
                    break;
            }
            break;
        case 5:
            if (chomp->postStep == 2) {
                if (obj->rot.y > 120.0f) {
                    chomp->swayStep = -5.0f;
                }
                if (obj->rot.y < 60.0f) {
                    chomp->swayStep = 5.0f;
                }
                obj->rot.y += chomp->swayStep;
                obj->trans.x = sindf(obj->rot.y) * 100.0f + -450.0f;
                obj->trans.z = cosdf(obj->rot.y) * 60.0f;
            }
            if (chomp->catchStep == 0 && playerSlot->outState != 0) {
                chomp->postStep = 3;
                if (merryGoChomp_TurnToward(obj, atan2df(player->trans.x - obj->trans.x,
                                                              player->trans.z - obj->trans.z))) {
                    obj->trans.x = sindf(obj->rot.y) * 100.0f + -450.0f;
                    obj->trans.z = cosdf(obj->rot.y) * 60.0f;
                }
                mdl = obj->model[0];
                if ((u8)((s32)HmfModelData[mdl].unk40 - 25) < 5) {
                    Hu3DMotionSpeedSet(mdl, 0.0f);
                }
                if (chomp->step == 10) {
                    Hu3DModelAttrChange(eff->model[0], 4, 0);
                    Hu3DMotionSpeedSet(eff->model[0], 1.0f);
                    Hu3DMotionTimeSet(eff->model[0], 0.0f);
                    eff->scale.x = eff->scale.y = eff->scale.z = 2.5f;
                    eff->trans.x = player->trans.x;
                    eff->trans.y = 250.0f;
                    eff->trans.z = player->trans.z;
                }
                if (chomp->step >= 15) {
                    obj->trans.x -= 30.0f;
                }
                if (++chomp->step >= 20) {
                    chomp->catchStep = 1;
                    obj->rot.z = 0.0f;
                    obj->trans.y = 0.0f;
                    obj->trans.x = -700.0f;
                    chomp->moveSpeed = 100.0f;
                    Hu3DMotionSpeedSet(obj->model[0], 2.0f);
                    chomp->targetX = player->trans.x;
                    chomp->targetZ = player->trans.z;
                }
            }
            break;
        case 6:
            if (chomp->motion != 1) {
                merryGoChomp_SetMotion(obj, 1, 2);
                Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                chomp->motion = 1;
            }
            obj->rot.z = 0.0f;
            obj->trans.y = 0.0f;
            obj->trans.x = -450.0f;
            break;
        case 7:
            if (obj->rot.z < 40.0f) {
                obj->rot.z += 4.0f;
            }
            if (obj->trans.y < 70.0f) {
                obj->trans.y += 7.0f;
            }
            if (obj->trans.x < -350.0f) {
                obj->trans.x += 10.0f;
            }
            if (chomp->motion != 2) {
                merryGoChomp_BlendMotion(obj, 2, 0, 10, 2);
                Hu3DMotionSpeedSet(obj->model[0], 2.0f);
                chomp->motion = 2;
                chomp->swayStep = 5.0f;
                chomp->unused38 = 90.0f;
            }
            break;
        case 8:
            if (chomp->catchStep == 0 && playerSlot->outState != 0) {
                chomp->postStep = 3;
                if (merryGoChomp_TurnToward(obj, atan2df(player->trans.x - obj->trans.x,
                                                              player->trans.z - obj->trans.z))) {
                    obj->trans.x = sindf(obj->rot.y) * 100.0f + -450.0f;
                    obj->trans.z = cosdf(obj->rot.y) * 60.0f;
                }
                mdl = obj->model[0];
                if ((u8)((s32)HmfModelData[mdl].unk40 - 25) < 5) {
                    Hu3DMotionSpeedSet(mdl, 0.0f);
                }
                if (chomp->step == 10) {
                    Hu3DModelAttrChange(eff->model[0], 4, 0);
                    Hu3DMotionSpeedSet(eff->model[0], 1.0f);
                    Hu3DMotionTimeSet(eff->model[0], 0.0f);
                    eff->scale.x = eff->scale.y = eff->scale.z = 2.5f;
                    eff->trans.x = player->trans.x;
                    eff->trans.y = 250.0f;
                    eff->trans.z = player->trans.z;
                }
                if (chomp->step >= 15) {
                    obj->trans.x -= 30.0f;
                }
                if (++chomp->step >= 20) {
                    chomp->catchStep = 1;
                    obj->rot.z = 0.0f;
                    obj->trans.y = 0.0f;
                    obj->trans.x = -700.0f;
                    chomp->moveSpeed = 100.0f;
                    Hu3DMotionSpeedSet(obj->model[0], 2.0f);
                    chomp->targetX = player->trans.x;
                    chomp->targetZ = player->trans.z;
                }
            }
            break;
    }
    switch (chomp->catchStep) {
        case 0:
            break;
        case 1:
            if (++chomp->catchTimer == 2) {
                player->rot.y = 0.0f;
                walk->rotY = 0.0f;
                player->trans.y = 110.0f;
                player->trans.z += 50.0f;
                merryGoChomp_SetPlayerMotion(player, 3);
                Hu3DMotionSpeedSet(obj->model[0], 0.0f);
                HuAudFXPlay(0x476);
                if (!(GwPlayer[player->work[0]].stat & 1)) {
                    omVibrate(player->work[0], 10, 0, 10);
                }
            } else if (chomp->catchTimer >= 3) {
                if (player->rot.x < 90.0f) {
                    player->rot.x += 18.0f;
                }
                eff->scale.z = eff->scale.y = eff->scale.x = eff->scale.x - 0.49;
                if (eff->scale.x < 0.1) {
                    Hu3DModelAttrChange(eff->model[0], 4, 4);
                }
            }
            merryGoChomp_GetStepToward(chomp->targetX, chomp->targetZ, obj->trans.x, obj->trans.z, &chomp->moveX, &chomp->moveZ,
                                         &obj->rot.y, chomp->moveSpeed);
            if (chomp->moveX + chomp->moveZ == 0.0f) {
                chomp->catchTimer = 0;
                chomp->moveSpeed = 13.0f;
                chomp->catchStep++;
            }
            break;
        case 2:
            if (chomp->motion != 0) {
                merryGoChomp_SetMotion(obj, 0, 2);
                chomp->motion = 0;
            }
            merryGoChomp_GetStepToward(-500.0f, 0.0f, obj->trans.x, obj->trans.z, &chomp->moveX, &chomp->moveZ, &ignoredRot,
                                         chomp->moveSpeed);
            merryGoChomp_GetStepToward(-420.0f, 0.0f, player->trans.x, player->trans.z, &walk->stepX, &walk->stepZ,
                                         &ignoredRot, chomp->moveSpeed);
            merryGoChomp_StepPlayer(player);
            Hu3DModelPosSet(player->model[1], player->trans.x, 5.0f, player->trans.z);
            if (chomp->moveX + chomp->moveZ == 0.0f) {
                chomp->catchStep++;
                player->rot.x = 0.0f;
                player->trans.x = obj->trans.x + 100.0f;
                player->trans.z = obj->trans.z - 90.0f;
                HuAudFXPlay(0x474);
            }
            break;
        case 3:
            if (cageSlot->doorPos.y < 280.0f) {
                cageSlot->doorPos.y += 40.0f;
            }
            player->rot.z = 270.0f;
            merryGoChomp_GetStepToward(-400.0f, -280.0f, player->trans.x, player->trans.z, &walk->stepX, &walk->stepZ,
                                         &ignoredRot, chomp->moveSpeed);
            merryGoChomp_StepPlayer(player);
            Hu3DModelPosSet(player->model[1], player->trans.x, 5.0f, player->trans.z);
            merryGoChomp_GetStepToward(-500.0f, -200.0f, obj->trans.x, obj->trans.z, &chomp->moveX, &chomp->moveZ,
                                         &obj->rot.y, chomp->moveSpeed);
            if (chomp->moveX + chomp->moveZ == 0.0f) {
                chomp->catchStep++;
                player->rot.z = 0.0f;
                player->trans.y = 65.0f;
                player->trans.x = obj->trans.x;
                walk->stepX = (merryGoChomp_CageSpotX[merryGoChomp_Round] - player->trans.x) / 16.0f;
                walk->stepZ = (merryGoChomp_CageSpotZ[merryGoChomp_Round] - player->trans.z) / 16.0f;
                walk->rotY = atan2df(walk->stepX, walk->stepZ);
            }
            Hu3DModelPosSet(cage->model[1], cage->trans.x, cageSlot->doorPos.y, cageSlot->doorPos.z);
            break;
        case 4:
            if (chomp->catchTimer < 16) {
                if (chomp->catchTimer == 0) {
                    CharFXPlayPlayer(0x3A, player->work[0]);
                }
                player->trans.y += merryGoChomp_JumpHeights[chomp->catchTimer];
                merryGoChomp_StepPlayer(player);
                player->rot.y = 0.0f;
                merryGoChomp_SetMotion(player, 4, 2);
                playerSlot->motion = 0;
                Hu3DMotionSpeedSet(player->model[0], 0.0f);
                Hu3DModelPosSet(player->model[1], player->trans.x, 5.0f, player->trans.z);
            }
            if (chomp->catchTimer == 16) {
                CharFXPlayPlayer(0x31, player->work[0]);
                playerSlot->outState = 2;
            }
            if (++chomp->catchTimer >= 11) {
                merryGoChomp_GetStepToward(-500.0f, 100.0f, obj->trans.x, obj->trans.z, &chomp->moveX, &chomp->moveZ,
                                             &obj->rot.y, chomp->moveSpeed);
            }
            if (chomp->catchTimer == 20) {
                HuAudFXPlay(0x475);
            }
            if (chomp->catchTimer >= 21) {
                if (cageSlot->doorPos.y > 0.0f) {
                    cageSlot->doorPos.y -= 40.0f;
                } else if (chomp->moveX + chomp->moveZ == 0.0f) {
                    chomp->catchTimer = 0;
                    chomp->catchStep = 0;
                }
            }
            Hu3DModelPosSet(cage->model[1], cage->trans.x, cageSlot->doorPos.y, cageSlot->doorPos.z);
            break;
    }
    merryGoChomp_UpdateChain(obj);
    if (chomp->catchStep == 1 || chomp->catchStep == 2) {
        x = obj->trans.x + 80.0f;
        if (player->trans.x < x) {
            player->trans.x = x;
        }
    }
    if (chomp->postStep == 0) {
        Hu3DModelPosSet(obj->model[6], obj->trans.x, 5.0f, obj->trans.z);
    }
}

// Loads the Chomp, its chain and shadows.
void merryGoChomp_InitChomp(omObjData *obj) {
    MerryGoChompChompWork *work = (MerryGoChompChompWork *)&merryGoChomp_Slots[10];
    void *anim;
    s32 model;
    s32 link;
    s16 i;

    anim = DataRead(0xA00E5);
    obj->model[0] = ModelRead3(0xA00D9, 0x2A9);
    HmfAnimCreate(HmfModelData[obj->model[0]].hmf, anim, 0, "c165n_4_DEF");
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    DataClose(anim);
    MotionRead(obj, 0, 0xA00DD);
    MotionRead(obj, 1, 0xA00E3);
    MotionRead(obj, 2, 0xA00DB);
    obj->model[1] = ModelRead3(0xA00E4, 0x2B9);
    model = obj->model[1];
    for (i = 2; i < 6; i++) {
        obj->model[i] = Hu3DModelLink(model);
    }
    link = obj->model[6] = ModelRead(0, 0xC9);
    Hu3DModelObjAllAttrChange(obj->model[6], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[6]);
    Hu3DModelDynamicFree(obj->model[6]);
    HuMtxTransF(HmfModelData[obj->model[6]].mtx, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[6], 2.5f, 1.0f, 2.5f);
    for (i = 7; i < 12; i++) {
        obj->model[i] = Hu3DModelLink(link);
    }
    merryGoChomp_SetMotion(obj, 0, 2);
    work->motion = 0;
    omSetTra(obj, -500.0f, 0.0f, 60.0f);
    omSetRot(obj, 0.0f, 60.0f, 0.0f);
    Hu3DModelPosSet(obj->model[6], obj->trans.x, obj->trans.y, obj->trans.z);
    for (i = 0; i < 7; i++) {
        Hu3DModelCameraSet(obj->model[i], 2);
    }
    for (i = 1; i < 6; i++) {
        merryGoChomp_ChainLinks[i].x = (5 - i) * 45 + merryGoChomp_ChainPostPos.x + 20.0f;
        merryGoChomp_ChainLinks[i].z = (5 - i) * 10 + merryGoChomp_ChainPostPos.z;
        Hu3DModelPosSet(obj->model[i], merryGoChomp_ChainLinks[i].x, 30.0f, merryGoChomp_ChainLinks[i].z);
        Hu3DModelPosSet(obj->model[i + 6], merryGoChomp_ChainLinks[i].x, 5.0f, merryGoChomp_ChainLinks[i].z);
        Hu3DModelScaleSet(obj->model[i + 6], 0.8f, 1.0f, 0.8f);
    }
    Hu3DModelAttrChange(obj->model[5], 4, 4);
    Hu3DModelAttrChange(obj->model[11], 4, 4);
    obj->func = merryGoChomp_UpdateChomp;
}

// Creates the Chomp object.
void merryGoChomp_CreateChomp(void) {
    merryGoChomp_ChompObj = omAddObj(900, 15, 4, -1, merryGoChomp_InitChomp);
}

// Does nothing.
void merryGoChomp_BiteEffectIdle(void) {
}

// Loads the bite effect, hidden.
void merryGoChomp_InitBiteEffect(omObjData *obj) {
    obj->model[0] = ModelRead3(0x4E0003, 0x2B9);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DMotionSpeedSet(obj->model[0], 0.0f);
    obj->scale.x = obj->scale.y = obj->scale.z = 2.5f;
    obj->rot.y = 270.0f;
    Hu3DModelCameraSet(obj->model[0], 2);
    obj->func = merryGoChomp_BiteEffectIdle;
}

// Creates the bite effect object.
void merryGoChomp_CreateBiteEffect(void) {
    merryGoChomp_BiteEffectObj = omAddObj(1000, 1, 1, -1, merryGoChomp_InitBiteEffect);
}

// Phase machine: countdown, spin, stop, catch and next round.
void merryGoChomp_UpdateRound(void) {
    omObjData *obj;
    s8 r;

    obj = merryGoChomp_RideObj;
    switch (merryGoChomp_Phase) {
        case 0:
            GMesCreate(0x1A, 10, 0xA0, 0x1C);
            merryGoChomp_Timer = 151;
            if (merryGoChomp_SpinSeRound == merryGoChomp_Round) {
                merryGoChomp_SpinSe = HuAudFXPlay(0x471);
                merryGoChomp_SpinSe2 = -1;
                merryGoChomp_SpinSeRound++;
            }
            merryGoChomp_SpinSpeed = 3.0f;
            merryGoChomp_Phase = 1;
            break;
        case 1:
            if (merryGoChomp_Timer > 0) {
                merryGoChomp_Timer--;
                GMesTimerValueSet((merryGoChomp_Timer + 29) / 30);
            } else {
                GMesTimerEnd();
            }
            if (merryGoChomp_DoneFlags != 0) {
                merryGoChomp_DoneFlags = 0;
                GMesTimerEnd();
                merryGoChomp_Timer = 0;
                merryGoChomp_Phase = 2;
            }
            break;
        case 2:
            if (merryGoChomp_Timer < 15) {
                merryGoChomp_Timer++;
            } else {
                merryGoChomp_Turn++;
                if (merryGoChomp_Turn == 4 - merryGoChomp_Round) {
                    merryGoChomp_Phase = 3;
                    merryGoChomp_Timer = 0;
                    switch (merryGoChomp_Round) {
                        case 0:
                            merryGoChomp_StopSeats = merryGoChomp_RandomInt(5);
                            merryGoChomp_StopAngles[0] = merryGoChomp_AddAngle(270.0f, -merryGoChomp_StopSeats * 72);
                            break;
                        case 1:
                            merryGoChomp_StopSeats = merryGoChomp_RandomInt(4);
                            merryGoChomp_StopAngles[0] = merryGoChomp_AddAngle(270.0f, -merryGoChomp_StopSeats * 90);
                            break;
                        case 2:
                            merryGoChomp_StopSeats = merryGoChomp_RandomInt(3);
                            merryGoChomp_StopAngles[0] = merryGoChomp_AddAngle(270.0f, -merryGoChomp_StopSeats * 120);
                            break;
                    }
                    merryGoChomp_StopAngles[0] = merryGoChomp_AddAngle(merryGoChomp_StopAngles[0], -3.0f);
                    merryGoChomp_StopAngles[1] = merryGoChomp_AddAngle(merryGoChomp_StopAngles[0], 6.0f);
                    merryGoChomp_SpinSe2 = HuAudFXPlay(0x472);
                } else {
                    merryGoChomp_Phase = 0;
                }
            }
            break;
        case 3:
            merryGoChomp_SpinPitch = merryGoChomp_SpinSpeed * 40.0f;
            if (merryGoChomp_SpinPitch > 1200) {
                merryGoChomp_SpinPitch = 1200;
            }
            HuAudFXPitchSet(merryGoChomp_SpinSe, merryGoChomp_SpinPitch);
            if (merryGoChomp_SpinSe2 > 0) {
                merryGoChomp_UnusedPitch = merryGoChomp_SpinSpeed * 26.0f;
                HuAudFXPitchSet(merryGoChomp_SpinSe2, merryGoChomp_SpinPitch);
            }
            if (merryGoChomp_Timer < 54) {
                merryGoChomp_Timer++;
                merryGoChomp_SpinSpeed += 0.5;
                if (merryGoChomp_Timer == 53) {
                    obj->rot.y -= 0.5;
                }
            } else {
                merryGoChomp_Timer = 0;
                merryGoChomp_SpinSpeed = 30.0f;
                merryGoChomp_Phase = 4;
            }
            break;
        case 4:
            merryGoChomp_SpinPitch = merryGoChomp_SpinSpeed * 40.0f;
            if (merryGoChomp_SpinPitch > 1200) {
                merryGoChomp_SpinPitch = 1200;
            }
            HuAudFXPitchSet(merryGoChomp_SpinSe, merryGoChomp_SpinPitch);
            HuAudFXPitchSet(merryGoChomp_SpinSe2, merryGoChomp_SpinPitch);
            merryGoChomp_Timer++;
            if (merryGoChomp_SpinSpeed > 3.0f) {
                merryGoChomp_SpinSpeed -= 0.2f;
            } else {
                merryGoChomp_SpinSpeed = 3.0f;
                if ((obj->rot.y >= merryGoChomp_StopAngles[0] && obj->rot.y <= merryGoChomp_StopAngles[1]) || (obj->rot.y >= merryGoChomp_StopAngles[0] && obj->rot.y > 355.0f && merryGoChomp_StopAngles[1] < 5.0f) || (obj->rot.y < 5.0f && obj->rot.y <= merryGoChomp_StopAngles[1] && merryGoChomp_StopAngles[0] > 355.0f)) {
                    merryGoChomp_SpinSpeed = 0.0f;
                    merryGoChomp_Timer = 0;
                    HuAudFXStop(merryGoChomp_SpinSe);
                    HuAudFXStop(merryGoChomp_SpinSe2);
                    HuAudFXPlay(0x477);
                    r = merryGoChomp_FindCaughtPlayer();
                    if (r == -1) {
                        merryGoChomp_Timer = 0;
                        merryGoChomp_Phase = 6;
                    } else {
                        merryGoChomp_CaughtPlayerNo = r;
                        merryGoChomp_Phase = 5;
                    }
                }
            }
            break;
        case 6:
            if (++merryGoChomp_Timer > 60) {
                switch (merryGoChomp_Round) {
                    case 0:
                        merryGoChomp_StopSeats = merryGoChomp_RandomInt(4) + 1;
                        merryGoChomp_StopAngles[0] = merryGoChomp_AddAngle(obj->rot.y, -merryGoChomp_StopSeats * 72);
                        break;
                    case 1:
                        merryGoChomp_StopSeats = merryGoChomp_RandomInt(3) + 1;
                        merryGoChomp_StopAngles[0] = merryGoChomp_AddAngle(obj->rot.y, -merryGoChomp_StopSeats * 90);
                        break;
                    case 2:
                        merryGoChomp_StopSeats = merryGoChomp_RandomInt(2) + 1;
                        merryGoChomp_StopAngles[0] = merryGoChomp_AddAngle(obj->rot.y, -merryGoChomp_StopSeats * 120);
                        break;
                }
                merryGoChomp_StopAngles[0] = merryGoChomp_AddAngle(merryGoChomp_StopAngles[0], -3.0f);
                merryGoChomp_StopAngles[1] = merryGoChomp_AddAngle(merryGoChomp_StopAngles[0], 6.0f);
                merryGoChomp_Phase = 7;
                merryGoChomp_SpinSpeed = 3.0f;
                merryGoChomp_Timer = 0;
                merryGoChomp_SpinSe = HuAudFXPlay(0x471);
                merryGoChomp_SpinSe2 = HuAudFXPlay(0x472);
            }
            break;
        case 7:
            merryGoChomp_SpinPitch = merryGoChomp_SpinSpeed * 40.0f;
            if (merryGoChomp_SpinPitch > 1200) {
                merryGoChomp_SpinPitch = 1200;
            }
            HuAudFXPitchSet(merryGoChomp_SpinSe, merryGoChomp_SpinPitch);
            if (merryGoChomp_SpinSe2 > 0) {
                merryGoChomp_UnusedPitch = merryGoChomp_SpinSpeed * 26.0f;
                HuAudFXPitchSet(merryGoChomp_SpinSe2, merryGoChomp_SpinPitch);
            }
            if (merryGoChomp_Timer < 54) {
                merryGoChomp_Timer++;
                merryGoChomp_SpinSpeed += 0.5;
                if (merryGoChomp_Timer == 53) {
                    obj->rot.y -= 0.5;
                }
            } else {
                merryGoChomp_Timer = 0;
                merryGoChomp_SpinSpeed = 30.0f;
                merryGoChomp_Phase = 4;
            }
            break;
        case 8:
            merryGoChomp_SpinPitch = merryGoChomp_SpinSpeed * 40.0f;
            if (merryGoChomp_SpinPitch > 1200) {
                merryGoChomp_SpinPitch = 1200;
            }
            HuAudFXPitchSet(merryGoChomp_SpinSe, merryGoChomp_SpinPitch);
            HuAudFXPitchSet(merryGoChomp_SpinSe2, merryGoChomp_SpinPitch);
            merryGoChomp_Timer++;
            if (merryGoChomp_SpinSpeed > 3.0f) {
                merryGoChomp_SpinSpeed -= 0.2f;
            } else {
                merryGoChomp_SpinSpeed = 3.0f;
                if ((obj->rot.y >= merryGoChomp_StopAngles[0] && obj->rot.y <= merryGoChomp_StopAngles[1]) || (obj->rot.y >= merryGoChomp_StopAngles[0] && obj->rot.y > 355.0f && merryGoChomp_StopAngles[1] < 5.0f) || (obj->rot.y < 5.0f && obj->rot.y <= merryGoChomp_StopAngles[1] && merryGoChomp_StopAngles[0] > 355.0f)) {
                    merryGoChomp_SpinSpeed = 0.0f;
                    merryGoChomp_Timer = 0;
                    HuAudFXStop(merryGoChomp_SpinSe);
                    HuAudFXStop(merryGoChomp_SpinSe2);
                    HuAudFXPlay(0x477);
                    r = merryGoChomp_FindCaughtPlayer();
                    if (r == -1) {
                        merryGoChomp_Timer = 0;
                        merryGoChomp_Phase = 6;
                    } else {
                        merryGoChomp_CaughtPlayerNo = r;
                        merryGoChomp_Phase = 5;
                    }
                }
            }
            break;
        case 5:
            if (merryGoChomp_Timer < 80) {
                merryGoChomp_Timer++;
            } else {
                merryGoChomp_Timer = 0;
                if (merryGoChomp_Round == 2) {
                    merryGoChomp_Phase = 10;
                } else {
                    merryGoChomp_Phase = 9;
                }
            }
            break;
        case 9:
            if (merryGoChomp_Timer < 50) {
                merryGoChomp_Timer++;
            }
            if ((merryGoChomp_Round == 0 && merryGoChomp_DoneFlags == 15) || (merryGoChomp_Round == 1 && merryGoChomp_DoneFlags == 11)) {
                merryGoChomp_DoneFlags = 0;
                merryGoChomp_Timer = 0;
                merryGoChomp_Turn = 0;
                merryGoChomp_SeatFreeF[0] = 1;
                merryGoChomp_SeatFreeF[1] = 1;
                merryGoChomp_SeatFreeF[2] = 1;
                merryGoChomp_SeatFreeF[3] = 1;
                merryGoChomp_Round++;
                merryGoChomp_Phase = 0;
            }
            break;
        case 10:
            break;
    }
}

// Sets both cameras once.
void merryGoChomp_InitCameraViews(void) {
    u32 i;

    if (merryGoChomp_CameraSetF == 0) {
        merryGoChomp_CameraSetF = 1;
        for (i = 0; i < 2; i++) {
            CZoomM[i] = 2023.019f;
            CRotM[i].x = 330.45712f;
            CRotM[i].y = 0.0f;
            CRotM[i].z = 0.0f;
            CenterM[i].x = 0.0f;
            CenterM[i].y = 500.0f;
            CenterM[i].z = 140.0f;
        }
    }
}

// Blanks the screen and leaves the overlay.
void merryGoChomp_Exit(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Leaves once the fade has finished.
void merryGoChomp_WaitFadeOut(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = merryGoChomp_Exit;
    }
}

// Fades out when practice is quit.
void merryGoChomp_WatchPracticeEnd(omObjData *obj) {
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 20);
        obj->func = merryGoChomp_WaitFadeOut;
        HuAudSeqFadeOut(30);
        HuAudFXFadeOutAll(30);
    }
}

// Start message, the rounds, and the ending.
void merryGoChomp_UpdateJudge(omObjData *obj) {
    switch (merryGoChomp_JudgeStep) {
        case 0:
            GMesCreate(7);
            merryGoChomp_JudgeStep = 1;
            merryGoChomp_MusicDelayTimer = 0;
            break;
        case 1:
            if (GMesStatGet() == 0) {
                merryGoChomp_JudgeStep = 2;
                merryGoChomp_Phase = 0;
            }
            if (++merryGoChomp_MusicDelayTimer == 4) {
                HuAudSeqPlay(0x34);
            }
            break;
        case 2:
            if (merryGoChomp_Phase == 9) {
                merryGoChomp_SeparatePlayers();
            }
            merryGoChomp_UpdateRound();
            if (merryGoChomp_Phase == 10) {
                GMesCreate(0x12);
                merryGoChomp_SetBonusCoins();
                HuAudSeqFadeOut(120);
                merryGoChomp_Timer = 0;
                merryGoChomp_JudgeStep = 3;
            }
            break;
        case 3:
            if (GMesStatGet() == 0) {
                if (++merryGoChomp_Timer == 15) {
                    HuAudSeqPlay(0x65);
                    merryGoChomp_SetPlayerMotion(merryGoChomp_Winner, 9);
                }
                if (merryGoChomp_Timer == 113) {
                    WipeCreateOut(0, 20);
                    obj->func = merryGoChomp_WaitFadeOut;
                }
            }
            break;
    }
}

// Resets the game state and creates all objects.
void merryGoChomp_InitGame(omObjData *obj) {
    merryGoChomp_JudgeStep = 0;
    merryGoChomp_Phase = 20;
    merryGoChomp_DoneFlags = 0;
    merryGoChomp_Timer = 0;
    merryGoChomp_Round = 0;
    merryGoChomp_SpinSpeed = 0.0f;
    merryGoChomp_SpinSe2 = -1;
    merryGoChomp_SpinSe = -1;
    merryGoChomp_StopSeats = 0;
    merryGoChomp_CaughtPlayerNo = 0;
    merryGoChomp_SpinSeRound = 0;
    merryGoChomp_InitCameraViews();
    merryGoChomp_CreateBackground();
    merryGoChomp_CreatePlayers();
    merryGoChomp_CreateChomp();
    merryGoChomp_CreateRide();
    merryGoChomp_CreateScenery();
    merryGoChomp_CreateBiteEffect();
    WipeCreateIn(0xFF, 16);
    obj->func = merryGoChomp_UpdateJudge;
}

// Does nothing and is not called.
void merryGoChomp_UnusedStub(void) {
}

// Sets up the two views.
void merryGoChomp_CreateViews(void) {
    omObjData *obj;
    s32 i;

    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 2;
    omSetStatBit(obj, 0xA0);
    omCameraInit(2);
    omCameraViewAddMulti(2);
    for (i = 0; i < 2; i++) {
        ScissorSet(i, merryGoChomp_Views[i].scissor[0], merryGoChomp_Views[i].scissor[1], merryGoChomp_Views[i].scissor[2], merryGoChomp_Views[i].scissor[3]);
        ViewportSet(i, merryGoChomp_Views[i].viewport[0], merryGoChomp_Views[i].viewport[1], merryGoChomp_Views[i].viewport[2], merryGoChomp_Views[i].viewport[3], merryGoChomp_Views[i].viewport[4], merryGoChomp_Views[i].viewport[5]);
        Hu3DCamSetPerspective(i, merryGoChomp_Views[i].fov, 80.0f, 8000.0f);
    }
}

// Sets up the object manager, views and lights.
void merryGoChomp_Start(void) {
    Hu3DAnimInit(0x32);
    HmfSprInit(0x32);
    omInitObjMan(0x3C, 0);
    omSysObjInit();
    merryGoChomp_CreateViews();
    HmfLightMaxSet(1);
    HmfLightMaxSet(2);
    HmfLightDirSet(0, -33.0f, 0.0f, 115.0f);
    HmfLightDirSet(1, -33.0f, 0.0f, 115.0f);
    HmfLightDirSet(2, -33.0f, 0.0f, 115.0f);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    GMesPreload(merryGoChomp_SharedFileList, 0);
    GMesPreload(merryGoChomp_SharedFileList, 1);
    omAddObj(0x5DC, 0, 0, -1, merryGoChomp_InitGame);
    omAddObj(0x5DC, 0, 0, -1, merryGoChomp_WatchPracticeEnd);
    merryGoChomp_ClearSlots();
}

const s16 merryGoChomp_SharedFileList[] = { -32160, -32159, -32158, 0, 0, 0, 0, 0 };
