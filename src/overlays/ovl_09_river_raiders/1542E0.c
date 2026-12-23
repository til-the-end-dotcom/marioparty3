#include "common.h"
#include "riverRaiders.h"

// Overlay entry.
void riverRaiders_OverlayMain(void) {
    riverRaiders_Start();
}

// Adds two angles and wraps the result to 0-360.
f32 riverRaiders_AddAngle(f32 angle, f32 delta) {
    angle += delta;
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Clears all 100 work slots.
void riverRaiders_ClearSlots(void) {
    RiverRaidersFullSlot *p;
    u32 i;

    for (i = 0, p = (RiverRaidersFullSlot *)riverRaiders_Slots; i < 100; i++, p++) {
        p->obj = NULL;
        p->shorts[0] = 0;
        p->shorts[1] = 0;
        p->shorts[2] = 0;
        p->shorts[3] = 0;
        p->shorts[4] = 0;
        p->shorts[5] = 0;
        p->shorts[6] = 0;
        p->shorts[7] = 0;
        p->shorts[8] = 0;
        p->shorts[9] = 0;
        p->ints[0] = 0;
        p->ints[1] = 0;
        p->ints[2] = 0;
        p->ints[3] = 0;
        p->ints[4] = 0;
        p->ints[5] = 0;
        p->ints[6] = 0;
        p->ints[7] = 0;
        p->ints[8] = 0;
        p->ints[9] = 0;
        p->spriteFile = -1;
        p->sprite = -1;
        p->value44.x = p->value44.y = p->value44.z = 0.0f;
        p->value50.x = p->value50.y = p->value50.z = 0.0f;
        p->value5C.x = p->value5C.y = p->value5C.z = 0.0f;
        p->value68 = 0.0f;
        p->value6C = 0.0f;
        p->value70 = 0.0f;
        p->value74 = 0.0f;
        p->value78.x = p->value78.y = p->value78.z = 0.0f;
    }
}

// Clears a player's controller state. Nothing calls it.
void riverRaiders_ClearPadInput(s32 playerNo) {
    HuPadBtn[GwPlayer[playerNo].pad] = 0;
    HuPadBtnDown[GwPlayer[playerNo].pad] = 0;
    HuPadStkX[GwPlayer[playerNo].pad] = 0;
    HuPadStkY[GwPlayer[playerNo].pad] = 0;
}

// Sets the game phase.
void riverRaiders_SetPhase(u8 phase) {
    riverRaiders_Phase = phase;
}

// Moves a height by its speed and lowers the speed.
f32 riverRaiders_ApplyGravity(f32 y, f32 *speed, f32 gravity) {
    f32 oldSpeed;

    oldSpeed = *speed;
    *speed = oldSpeed - gravity;
    return y + oldSpeed;
}

// Shows one digit of a side's coin count.
void riverRaiders_UpdateScoreDigit(omObjData *obj) {
    RiverRaidersSlot *slot = &riverRaiders_Slots[obj->work[0] * 4 + 43 + obj->work[1]];

    switch (obj->work[0]) {
        case 0:
            if (obj->work[1] == 2) {
                if ((u8)(riverRaiders_DriverCoins / 10) != 0) {
                    espDispOn(slot->sprite);
                    espImageSet(slot->sprite, (u8)(riverRaiders_DriverCoins / 10));
                }
            } else if (obj->work[1] == 3) {
                espImageSet(slot->sprite, (u8)(riverRaiders_DriverCoins % 10));
            }
            break;
        case 1:
            if (obj->work[1] == 2) {
                if ((u8)(riverRaiders_RiderCoins / 10) != 0) {
                    espDispOn(slot->sprite);
                    espImageSet(slot->sprite, (u8)(riverRaiders_RiderCoins / 10));
                }
            } else if (obj->work[1] == 3) {
                espImageSet(slot->sprite, (u8)(riverRaiders_RiderCoins % 10));
            }
            break;
    }
}

// Creates one sprite of the score display.
void riverRaiders_InitScoreSprite(omObjData *obj) {
    RiverRaidersSlot *slot = &riverRaiders_Slots[obj->work[0] * 4 + 43 + obj->work[1]];

    switch (obj->work[1]) {
        case 0:
            slot->spriteFile = espFileLoad(0x2A0013);
            slot->sprite = InitEspriteSlot(slot->spriteFile, 0, 0);
            espAttrSet(slot->sprite, 0x1000);
            break;
        case 1:
            slot->spriteFile = espFileLoad(0x2A0012);
            slot->sprite = InitEspriteSlot(slot->spriteFile, 0, 0);
            espAttrSet(slot->sprite, 0x1000);
            break;
        case 2:
        case 3:
            slot->spriteFile = espFileLoad(0x31);
            slot->sprite = InitEspriteSlot(slot->spriteFile, 0, 0);
            espAttrSet(slot->sprite, 0x1000);
            if (obj->work[1] == 2) {
                espDispOff(slot->sprite);
            }
            break;
    }
    slot->pos.x = riverRaiders_ScorePos[obj->work[0] * 4 + obj->work[1]][0];
    slot->pos.y = riverRaiders_ScorePos[obj->work[0] * 4 + obj->work[1]][1];
    espPosSet(slot->sprite, slot->pos.x, slot->pos.y);
    obj->func = riverRaiders_UpdateScoreDigit;
}

// Creates four sprites for each side.
void riverRaiders_CreateScoreDisplay(void) {
    s16 i;
    s16 j;
    omObjData *obj;
    omObjData **slot;
    s32 k;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            k = j + 43;
            slot = &riverRaiders_Slots[i * 4 + k].obj;
            obj = omAddObj(990, 1, 10, -1, riverRaiders_InitScoreSprite);
            obj->work[0] = i;
            obj->work[1] = j;
            *slot = obj;
        }
    }
}

// Scrolls a river piece and moves it back once it is past.
void riverRaiders_UpdateRiver(omObjData *obj) {
    RiverRaidersSlot *prev = &riverRaiders_Slots[obj->work[0]];
    omObjData *seg;
    s16 i;

    obj->trans.z += 17.0f;
    if (obj->work[0] == 2) {
        for (i = 0; i < 3; i++) {
            seg = ((RiverRaidersSlot *)riverRaiders_Slots)[i].obj;
            if (seg->trans.z >= 1875.0f) {
                switch (i) {
                    case 0:
                        prev = &riverRaiders_Slots[2];
                        break;
                    case 1:
                        prev = &riverRaiders_Slots[0];
                        break;
                    case 2:
                        prev = &riverRaiders_Slots[1];
                        break;
                }
                seg->trans.z = prev->obj->trans.z - 1875.0f;
            }
        }
    }
}

// Loads one river piece.
void riverRaiders_InitRiverPiece(omObjData *obj) {
    obj->model[0] = ModelRead3(riverRaiders_RiverFiles[obj->work[0]], 0x288);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = riverRaiders_RiverStartZ[obj->work[0]];
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelAttrChange(obj->model[0], 4, 0);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    obj->func = riverRaiders_UpdateRiver;
}

// Creates the three river pieces.
void riverRaiders_CreateRiver(void) {
    s16 i;
    RiverRaidersSlot *slot;
    omObjData *obj;

    for (i = 0; i < 3; i++) {
        slot = &riverRaiders_Slots[i];
        obj = omAddObj(0x1F4, 1, 0xA, -1, riverRaiders_InitRiverPiece);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

// Scrolls the water texture.
void riverRaiders_UpdateWater(omObjData *obj) {
    RiverRaidersWaterView *water = (RiverRaidersWaterView *)&riverRaiders_WaterObj;

    if (omPauseChk() + omAllPauseF == 0) {
        water->scroll += 1.5f;
    }
    Hu3DModelObjTexScrollSet(obj->model[0], 0, water->scroll, ((u16 *)riverRaiders_WaterTextureSize)[0], ((u16 *)riverRaiders_WaterTextureSize)[1], "suki-m209_04_1_3", 0);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
}

// Loads the see-through water.
void riverRaiders_InitWater(omObjData *obj) {
    obj->model[0] = ModelRead3(0x2A0004, 0x2A8);
    Hu3DModelColorChangeInit(obj->model[0]);
    Hu3DModelTPLvlSet(obj->model[0], 0x80);
    Hu3DModelAttrChange(obj->model[0], 4, 0);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    HuTexSizeGet("209_water_00_DEF", riverRaiders_WaterTextureSize);
    riverRaiders_WaterScroll = 0;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -100.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    obj->func = riverRaiders_UpdateWater;
}

// Creates the water object.
void riverRaiders_CreateWater(void) {
    omObjData *obj = omAddObj(950, 1, 10, -1, riverRaiders_InitWater);

    obj->work[0] = 0;
    riverRaiders_WaterObj = obj;
    omSetStatBit(obj, 0xA0);
}

// Stretches a rope from the boat to its rider.
void riverRaiders_UpdateRope(omObjData *obj) {
    omObjData *driverObj = riverRaiders_DriverObj;
    RiverRaidersRider *rider;
    omObjData *riderObj;
    f32 z = 0.0f;
    f32 y = 0.0f;
    f32 x = 0.0f;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 yaw;
    f32 pitch;
    f32 len;
    s16 frame;
    u8 i;

    for (i = 0; i < 3; i++) {
        rider = &riverRaiders_Actors.riders[i];
        riderObj = rider->obj;
        if (riderObj->work[2] == obj->work[0]) {
            switch (rider->pose) {
                case 0:
                    frame = HmfModelData[riderObj->model[0]].motionTime;
                    x = -riverRaiders_RopeEndOffsets[0][0][frame / 2] * 5.0f + riderObj->trans.x;
                    y = riverRaiders_RopeEndOffsets[0][1][frame / 2] * 5.0f + riderObj->trans.y;
                    z = -riverRaiders_RopeEndOffsets[0][2][frame / 2] * 5.0f + riderObj->trans.z + 20.0f;
                    break;
                case 1:
                    frame = HmfModelData[riderObj->model[0]].motionTime;
                    x = -riverRaiders_RopeEndOffsets[1][0][frame / 2] * 5.0f + riderObj->trans.x;
                    y = riverRaiders_RopeEndOffsets[1][1][frame / 2] * 5.0f + riderObj->trans.y;
                    z = -riverRaiders_RopeEndOffsets[1][2][frame / 2] * 5.0f + riderObj->trans.z;
                    break;
                case 2:
                    frame = HmfModelData[riderObj->model[0]].motionTime;
                    x = -riverRaiders_RopeEndOffsets[2][0][frame / 2] * 5.0f + riderObj->trans.x;
                    y = riverRaiders_RopeEndOffsets[2][1][frame / 2] * 5.0f + riderObj->trans.y;
                    z = -riverRaiders_RopeEndOffsets[2][2][frame / 2] * 5.0f + riderObj->trans.z;
                    break;
                case 3:
                    frame = HmfModelData[riderObj->model[0]].motionTime;
                    x = -riverRaiders_RopeEndOffsets[3][0][frame / 2] * 5.0f + riderObj->trans.x;
                    y = riverRaiders_RopeEndOffsets[3][1][frame / 2] * 5.0f + riderObj->trans.y;
                    z = -riverRaiders_RopeEndOffsets[3][2][frame / 2] * 5.0f + riderObj->trans.z + 20.0f;
                    break;
            }
            dx = x - driverObj->trans.x;
            dy = y - (driverObj->trans.y + 15.0f);
            dz = z - (driverObj->trans.z + 60.0f);
            yaw = atan2df(dx, dz);
            pitch = atan2df(dy, sqrtf(dx * dx + dz * dz));
            len = sqrtf(dx * dx + dy * dy + dz * dz);
            obj->rot.y = 0.0f;
            obj->scale.z = len / 450.0f;
            Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
            obj->rot.y = yaw;
            obj->rot.x = -pitch;
            Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
            obj->trans.x = driverObj->trans.x;
            obj->trans.y = driverObj->trans.y + 15.0f;
            obj->trans.z = driverObj->trans.z + 60.0f;
        }
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
}

// Loads one rope.
void riverRaiders_InitRope(omObjData *obj) {
    obj->model[0] = ModelRead3(0x2A0000, 0x99);
    obj->trans.x = 0.0f;
    obj->trans.y = 15.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelAttrChange(obj->model[0], 4, 0);
    obj->func = riverRaiders_UpdateRope;
}

// Creates the three ropes.
void riverRaiders_CreateRopes(void) {
    s16 i;
    RiverRaidersSlot *slot;
    omObjData *obj;

    for (i = 0; i < 3; i++) {
        slot = &riverRaiders_RopeSlots[i];
        obj = omAddObj(0x320, 1, 0xA, -1, riverRaiders_InitRope);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

// The COM driver steers toward the nearest pickups.
void riverRaiders_ComSteerDriver(s32 objAddr) {
    omObjData *obj = (omObjData *)objAddr;
    RiverRaidersRider *driver = &riverRaiders_Actors.riders[3];
    RiverRaidersItem *item;
    s16 *timer = &driver->stunTimer;
    omObjData *itemObj;
    u16 player = obj->work[0];
    s16 best = 0;
    f32 min = 5000.0f;
    u8 dir = 0;
    f32 dist;
    f32 dx;
    f32 dz;
    s16 i;

    (*timer)--;
    if (*timer <= 0) {
        *timer = 0;
    }
    if ((u16)(driver->stunTimer % 3) < 2) {
        Hu3DModelAttrChange(obj->model[5], 4, 0);
        Hu3DModelAttrChange(obj->model[1], 4, 0);
    } else {
        Hu3DModelAttrChange(obj->model[5], 4, 4);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
    }
    if (driver->stunTimer < 31) {
        dir = rand8();
        if (((GwPlayer[player].cpu_difficulty == 0) & (dir < 30)) || ((GwPlayer[player].cpu_difficulty == 1) & (dir < 150)) || ((GwPlayer[player].cpu_difficulty == 2) & (dir < 200)) || ((GwPlayer[player].cpu_difficulty == 3) & (dir < 255))) {
            // does nothing, but the empty switch is needed to match
            switch (GwPlayer[player].cpu_difficulty) {
                case 0:
                    break;
                case 1:
                    break;
                case 2:
                    break;
                case 3:
                    break;
            }
            for (i = 19; i >= 0; i--) {
                item = &riverRaiders_Actors.items[i];
                itemObj = item->obj;
                dx = itemObj->trans.x - obj->trans.x;
                dz = itemObj->trans.z - obj->trans.z;
                dist = sqrtf(dx * dx + dz * dz);
                if (itemObj->trans.z < obj->trans.z && itemObj->trans.z > -1500.0f) {
                    if ((item->state == 1) & (dist < min)) {
                        best = i;
                        min = dist;
                    }
                }
            }
            itemObj = riverRaiders_Actors.items[best].obj;
            if (obj->trans.x > itemObj->trans.x + 50.0f + 30.0f) {
                dir = 1;
            }
            if (obj->trans.x < itemObj->trans.x - 50.0f - 30.0f) {
                dir = 2;
            }
            if (obj->trans.x <= itemObj->trans.x + 50.0f + 30.0f && obj->trans.x >= itemObj->trans.x - 50.0f - 30.0f) {
                dir = 0;
            }
            min = 5000.0f;
            for (i = 23; i >= 20; i--) {
                item = &riverRaiders_Actors.items[i];
                itemObj = item->obj;
                dx = itemObj->trans.x - obj->trans.x;
                dz = itemObj->trans.z - obj->trans.z;
                dist = sqrtf(dx * dx + dz * dz);
                if (itemObj->trans.z < obj->trans.z && itemObj->trans.z > -1500.0f) {
                    if ((item->state == 1) & (dist < min)) {
                        best = i;
                        min = dist;
                    }
                }
            }
            itemObj = riverRaiders_Actors.items[best].obj;
            if (obj->trans.x > itemObj->trans.x + 50.0f + 30.0f) {
                dir = 1;
            }
            if (obj->trans.x < itemObj->trans.x - 50.0f - 30.0f) {
                dir = 2;
            }
            if (obj->trans.x <= itemObj->trans.x + 50.0f + 30.0f && obj->trans.x >= itemObj->trans.x - 50.0f - 30.0f) {
                dir = 0;
            }
        }
    }
    driver->comCooldown--;
    if (driver->comCooldown <= 0) {
        driver->comCooldown = 0;
    }
    if (dir == 0) {
        driver->steer = 0;
    }
    if (dir % 5 == 1 && driver->comCooldown == 0) {
        driver->steer = 1;
        driver->comCooldown = 30;
    }
    if (dir % 5 == 2 && driver->comCooldown == 0) {
        driver->steer = 2;
        driver->comCooldown = 30;
    }
}

// Gets the COM driver's steering.
void riverRaiders_ComDriverInput(s32 objAddr) {
    riverRaiders_ComSteerDriver(objAddr);
}

// Gets the driver's steering from the stick.
void riverRaiders_ReadDriverInput(omObjData *obj) {
    RiverRaidersInputView *state = (RiverRaidersInputView *)&riverRaiders_DriverObj;
    u16 player = obj->work[0];

    state->steer = 0;
    state->stunTimer--;
    if (state->stunTimer <= 0) {
        state->stunTimer = 0;
    }
    if ((u16)(state->stunTimer % 3) < 2) {
        Hu3DModelAttrChange(obj->model[5], 4, 0);
        Hu3DModelAttrChange(obj->model[1], 4, 0);
    } else {
        Hu3DModelAttrChange(obj->model[5], 4, 4);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
    }
    if (state->stunTimer < 31) {
        if (HuPadStkX[GwPlayer[player].pad] < -29) {
            state->steer = 1;
        }
        if (HuPadStkX[GwPlayer[player].pad] >= 30) {
            state->steer = 2;
        }
    }
}

// Turns and moves the boat and sets the rope ranges.
void riverRaiders_MoveDriver(omObjData *obj) {
    RiverRaidersDriverView *driver = (RiverRaidersDriverView *)&riverRaiders_DriverObj;

    switch (riverRaiders_DriverSteer) {
        case 0:
            if (obj->rot.z < 20.0f && obj->rot.z > 0.0f) {
                obj->rot.z = riverRaiders_AddAngle(obj->rot.z, -1.0f);
            }
            if (obj->rot.z < 360.0f && obj->rot.z > 340.0f) {
                obj->rot.z = riverRaiders_AddAngle(obj->rot.z, 1.0f);
            }
            if ((s16)obj->rot.z == 0.0f) {
                obj->rot.z = 0.0f;
            }
            if (driver->stunTimer < 31) {
                if (driver->pose == 1) {
                    Hu3DMotionShiftSet(obj->model[5], HmfModelData[obj->motion[0]].motionNo, 0, 1, 2);
                    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 1, 2);
                    driver->pose = 0;
                }
            } else {
                riverRaiders_EnginePitch = -500;
                if (driver->pose == 0) {
                    Hu3DMotionShiftSet(obj->model[5], HmfModelData[obj->motion[1]].motionNo, 0, 1, 0);
                    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[3]].motionNo, 0, 1, 0);
                    driver->pose = 1;
                }
            }
            if (driver->speedX < 0.0f) {
                driver->speedX += 0.05;
            }
            if (driver->speedX > 0.0f) {
                driver->speedX -= 0.05;
            }
            if ((s16)driver->speedX == 0) {
                driver->speedX = 0.0f;
                obj->trans.x = (s16)obj->trans.x;
            }
            if (riverRaiders_BoatTurnAngle[0] < 0.0f) {
                riverRaiders_BoatTurnAngle[0] += 1.0f;
            }
            if (riverRaiders_BoatTurnAngle[0] > 0.0f) {
                riverRaiders_BoatTurnAngle[0] -= 1.0f;
            }
            if ((s16)riverRaiders_BoatTurnAngle[0] == 0) {
                riverRaiders_BoatTurnAngle[0] = 0.0f;
            }
            riverRaiders_EnginePitch -= 5;
            if (riverRaiders_EnginePitch < -300) {
                riverRaiders_EnginePitch = -300;
            }
            break;
        case 1:
            if (driver->pose == 1) {
                Hu3DMotionShiftSet(obj->model[5], HmfModelData[obj->motion[0]].motionNo, 0, 1, 2);
                Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 1, 2);
                driver->pose = 0;
            }
            obj->rot.z = riverRaiders_AddAngle(obj->rot.z, 1.0f);
            if ((s16)obj->rot.z == 20.0f) {
                obj->rot.z = 19.0f;
            }
            if (driver->speedX > -5.0f) {
                driver->speedX -= 0.1f;
                if (driver->speedX < -5.0f) {
                    driver->speedX = -5.0f;
                }
            }
            riverRaiders_BoatTurnAngle[0] += 1.0f;
            if (riverRaiders_BoatTurnAngle[0] >= 10.0f) {
                riverRaiders_BoatTurnAngle[0] = 10.0f;
            }
            riverRaiders_EnginePitch += 5;
            if (riverRaiders_EnginePitch > 0) {
                riverRaiders_EnginePitch = 0;
            }
            break;
        case 2:
            if (driver->pose == 1) {
                Hu3DMotionShiftSet(obj->model[5], HmfModelData[obj->motion[0]].motionNo, 0, 1, 2);
                Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 1, 2);
                driver->pose = 0;
            }
            obj->rot.z = riverRaiders_AddAngle(obj->rot.z, -1.0f);
            if ((s16)obj->rot.z == 340.0f) {
                obj->rot.z = 341.0f;
            }
            if (driver->speedX < 5.0f) {
                driver->speedX += 0.1f;
                if (driver->speedX > 5.0f) {
                    driver->speedX = 5.0f;
                }
            }
            riverRaiders_BoatTurnAngle[0] -= 1.0f;
            if (riverRaiders_BoatTurnAngle[0] <= -10.0f) {
                riverRaiders_BoatTurnAngle[0] = -10.0f;
            }
            riverRaiders_EnginePitch += 5;
            if (riverRaiders_EnginePitch > 0) {
                riverRaiders_EnginePitch = 0;
            }
            break;
    }
    if (obj->trans.x + driver->speedX + 60.0f >= 580.0f || obj->trans.x + driver->speedX - 60.0f <= -580.0f) {
        driver->speedX = 0.0f;
    }
    obj->trans.x += driver->speedX;
    if (riverRaiders_EngineSeHandle != -1) {
        HuAudFXPitchSet(riverRaiders_EngineSeHandle, riverRaiders_EnginePitch);
    }
    riverRaiders_RopeRanges[0][0] = obj->trans.x - 450.0f;
    riverRaiders_RopeRanges[0][1] = obj->trans.x + 150.0f;
    riverRaiders_RopeRanges[1][0] = obj->trans.x - 300.0f;
    riverRaiders_RopeRanges[1][1] = obj->trans.x + 300.0f;
    riverRaiders_RopeRanges[2][0] = obj->trans.x - 150.0f;
    riverRaiders_RopeRanges[2][1] = obj->trans.x + 450.0f;
}

// Runs the boat and its driver for the current phase.
void riverRaiders_UpdateDriver(omObjData *obj) {
    RiverRaidersRider *driver = (RiverRaidersRider *)&riverRaiders_DriverObj;
    u16 player = obj->work[0];

    if (riverRaiders_Phase == 10) {
        if (riverRaiders_EngineSeHandle != -1) {
            HuAudFXFadeOut(riverRaiders_EngineSeHandle, 30);
            riverRaiders_EngineSeHandle = -1;
        }
    } else if (riverRaiders_EngineSeHandle == -1) {
        riverRaiders_EngineSeHandle = HuAudFXPlay(riverRaiders_EngineSe);
    }
    switch (riverRaiders_Phase) {
        case 0:
        case 1:
            riverRaiders_EnginePitch = -300;
            if (riverRaiders_EngineSeHandle != -1) {
                HuAudFXPitchSet(riverRaiders_EngineSeHandle, riverRaiders_EnginePitch);
            }
            break;
        case 2:
            if (riverRaiders_Timer > 0) {
                if (GwPlayer[player].stat & 1) {
                    riverRaiders_ComDriverInput((s32)obj);
                } else {
                    riverRaiders_ReadDriverInput(obj);
                }
                riverRaiders_MoveDriver(obj);
            }
            break;
        case 3:
            riverRaiders_EnginePitch = -300;
            if (riverRaiders_EngineSeHandle != -1) {
                HuAudFXPitchSet(riverRaiders_EngineSeHandle, riverRaiders_EnginePitch);
            }
            driver->jumpSpeed = 10.0f;
            driver->driftTimer++;
            if (driver->driftTimer >= 20) {
                riverRaiders_DriverSignal = 3;
            }
            if (obj->rot.z < 20.0f && obj->rot.z > 0.0f) {
                obj->rot.z = riverRaiders_AddAngle(obj->rot.z, -1.0f);
            }
            if (obj->rot.z < 360.0f && obj->rot.z > 340.0f) {
                obj->rot.z = riverRaiders_AddAngle(obj->rot.z, 1.0f);
            }
            if ((s16)obj->rot.z == 0.0f) {
                obj->rot.z = 0.0f;
            }
            if (driver->pose == 1) {
                Hu3DMotionShiftSet(obj->model[5], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
                Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
                driver->pose = 0;
            }
            if (riverRaiders_BoatTurnAngle[0] < 0.0f) {
                riverRaiders_BoatTurnAngle[0] += 1.0f;
            }
            if (riverRaiders_BoatTurnAngle[0] > 0.0f) {
                riverRaiders_BoatTurnAngle[0] -= 1.0f;
            }
            if ((s16)riverRaiders_BoatTurnAngle[0] == 0) {
                riverRaiders_BoatTurnAngle[0] = 0.0f;
            }
            break;
        case 5:
        case 10:
            if (riverRaiders_DriverCoins != 0) {
                if (driver->cheeredF == 0) {
                    CharFXPlayPlayer(0x28F, obj->work[0]);
                    driver->cheeredF = 1;
                }
                if (driver->hopDelay <= 0) {
                    obj->trans.y = riverRaiders_ApplyGravity(obj->trans.y, &driver->jumpSpeed, 1.0f);
                    if (driver->jumpSpeed < -10.0f) {
                        driver->jumpSpeed = 10.0f;
                        driver->hopDelay = 5;
                    }
                }
                if (driver->hopDelay > 0) {
                    driver->hopDelay--;
                }
                if (obj->trans.y <= 1.0f) {
                    Hu3DModelAttrChange(obj->model[2], 4, 0);
                    Hu3DModelAttrChange(obj->model[3], 4, 0);
                } else {
                    Hu3DModelAttrChange(obj->model[2], 4, 4);
                    Hu3DModelAttrChange(obj->model[3], 4, 4);
                }
            }
            break;
    }
    switch (GwPlayer[obj->work[0]].chr) {
        case 0:
        case 1:
        case 6:
            Hu3DModelPosSet(obj->model[5], obj->trans.x, obj->trans.y, obj->trans.z + 40.0f);
            break;
        default:
            Hu3DModelPosSet(obj->model[5], obj->trans.x, obj->trans.y, obj->trans.z);
            break;
    }
    Hu3DModelRotSet(obj->model[5], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y - 32.5f, obj->trans.z + 20.0f);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y - 32.5f, obj->trans.z + 50.0f);
    Hu3DModelRotSet(obj->model[2], obj->rot.x, riverRaiders_TurnAngles[3], obj->rot.z);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[3], obj->rot.x, riverRaiders_TurnAngles[4], 0.0f);
    Hu3DModelPosSet(obj->model[4], obj->trans.x, 0.0f, obj->trans.z + 20.0f);
    Hu3DModelRotSet(obj->model[4], obj->rot.x, obj->rot.y, obj->rot.z);
}

// Loads the driver, boat, wakes, shadow and face.
void riverRaiders_InitDriver(omObjData *obj) {
    s8 chr = GwPlayer[obj->work[0]].chr;

    obj->model[5] = ModelRead3(CharModelFileTbl[chr][0] | CharModelFileTbl[chr][1], 0x6A9);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0x27));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 0x28));
    Hu3DMotionCopy(obj->model[5], obj->motion[0]);
    Hu3DMotionTimeSet(obj->model[5], 0.0f);
    Hu3DMotionAttrChange(obj->model[5], 2, 2);
    Hu3DModelRemakeStatic(obj->model[5]);
    Hu3DModelDynamicFree(obj->model[5]);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -100.0f;
    Hu3DModelPosSet(obj->model[5], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->rot.x = 0.0f;
    obj->rot.y = 180.0f;
    obj->rot.z = 0.0f;
    Hu3DModelRotSet(obj->model[5], obj->rot.x, obj->rot.y, obj->rot.z);
    obj->model[1] = ModelRead3(0x2A0008, 0x4B9);
    MotionRead(obj, 2, 0x2A0009);
    MotionRead(obj, 3, 0x2A000A);
    Hu3DMotionCopy(obj->model[1], obj->motion[2]);
    Hu3DMotionTimeSet(obj->model[1], 0.0f);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y - 32.5f, obj->trans.z + 20.0f);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    obj->model[2] = ModelRead3(0x2A0010, 0x4A9);
    Hu3DMotionAttrChange(obj->model[2], 2, 2);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y - 32.5f, obj->trans.z + 50.0f);
    obj->model[3] = ModelRead3(0x2A0011, 0x4A9);
    Hu3DMotionAttrChange(obj->model[3], 2, 2);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->model[4] = ModelRead(0, 0x4A9);
    Hu3DModelPosSet(obj->model[4], obj->trans.x, 0.0f, obj->trans.z + 20.0f);
    Hu3DModelScaleSet(obj->model[4], 2.0f, 2.0f, 2.0f);
    Hu3DModelObjAllAttrChange(obj->model[4], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[4]);
    Hu3DModelDynamicFree(obj->model[4]);
    riverRaiders_DriverFaceFile = espFileLoad(riverRaiders_FaceFiles[chr]);
    riverRaiders_DriverFaceSprite = InitEspriteSlot(riverRaiders_DriverFaceFile, 0, 0);
    espAttrSet(riverRaiders_DriverFaceSprite, 0x1000);
    espPosSet(riverRaiders_DriverFaceSprite, 30, 210);
    espScaleSet(riverRaiders_DriverFaceSprite, 1.0f, 1.0f);
    riverRaiders_EnginePitch = -300;
    obj->func = riverRaiders_UpdateDriver;
}

// Creates the object of the lone player.
void riverRaiders_CreateDriver(void) {
    omObjData *obj;
    u16 type = 0;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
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
            obj = omAddObj(0x2BC, 9, 60, -1, riverRaiders_InitDriver);
            obj->work[0] = type;
            riverRaiders_DriverObj = obj;
        }
    }
}

// Records what a rider is touching: others, rope or bank.
void riverRaiders_FindRiderContacts(omObjData *obj) {
    RiverRaidersRider *rider = &riverRaiders_Actors.riders[obj->work[1]];
    RiverRaidersRider *otherRider;
    omObjData *otherObj;
    s16 i;
    s16 j;
    s16 hit;
    f32 x;

    for (i = 0; i < 5; i++) {
        riverRaiders_Contacts[obj->work[1]][i] = 0;
    }
    x = obj->trans.x + rider->speedX;
    rider->reach = 0;
    if (x - 65.0f < riverRaiders_RopeRanges[obj->work[2]][0]) {
        riverRaiders_Contacts[obj->work[1]][3] = 1;
    }
    if (x + 65.0f > riverRaiders_RopeRanges[obj->work[2]][1]) {
        riverRaiders_Contacts[obj->work[1]][3] = 2;
    }
    hit = 0;
    for (i = 0; i < 3; i++) {
        if (i != obj->work[1]) {
            otherRider = &riverRaiders_Actors.riders[i];
            otherObj = otherRider->obj;
            switch (rider->pose) {
                case 1:
                    if (x + 65.0f + rider->reach * 4.5f > otherObj->trans.x - 65.0f && x - 65.0f < otherObj->trans.x + 65.0f) {
                        riverRaiders_Contacts[obj->work[1]][i] = 1;
                        hit = 1;
                    }
                    break;
                case 2:
                    if (x + 65.0f > otherObj->trans.x - 65.0f && x - 65.0f - rider->reach * 4.5f < otherObj->trans.x + 65.0f) {
                        riverRaiders_Contacts[obj->work[1]][i] = 1;
                        hit = 1;
                    }
                    break;
                default:
                    if (x + 65.0f > otherObj->trans.x - 65.0f && x - 65.0f < otherObj->trans.x + 65.0f) {
                        riverRaiders_Contacts[obj->work[1]][i] = 1;
                        hit = 1;
                    }
                    break;
            }
            if (hit == 1) {
                break;
            }
        }
    }
    hit = 0;
    for (j = 0; j < 3; j++) {
        if ((j != obj->work[1]) & (j != i)) {
            otherRider = &riverRaiders_Actors.riders[j];
            otherObj = otherRider->obj;
            switch (rider->pose) {
                case 1:
                    if (x + 65.0f + rider->reach * 4.5f > otherObj->trans.x - 65.0f && x - 65.0f < otherObj->trans.x + 65.0f) {
                        riverRaiders_Contacts[obj->work[1]][i] = 1;
                        hit = 1;
                    }
                    break;
                case 2:
                    if (x + 65.0f > otherObj->trans.x - 65.0f && x - 65.0f - rider->reach * 4.5f < otherObj->trans.x + 65.0f) {
                        riverRaiders_Contacts[obj->work[1]][i] = 1;
                        hit = 1;
                    }
                    break;
                default:
                    if (x + 65.0f > otherObj->trans.x - 65.0f && x - 65.0f < otherObj->trans.x + 65.0f) {
                        riverRaiders_Contacts[obj->work[1]][i] = 1;
                        hit = 1;
                    }
                    break;
            }
            if (hit == 1) {
                break;
            }
        }
    }
    if (x + 65.0f > 580.0f) {
        riverRaiders_Contacts[obj->work[1]][4] = 1;
    }
    if (x - 65.0f < -580.0f) {
        riverRaiders_Contacts[obj->work[1]][4] = 2;
    }
}

// Passes speed between touching riders and keeps them in.
void riverRaiders_PushRidersApart(void) {
    RiverRaidersRider *rider;
    RiverRaidersRider *otherRider;
    omObjData *obj;
    omObjData *otherObj;
    s16 i;
    s16 j;
    s16 n;
    s16 count;
    s32 moved;

    n = 0;
    do {
        moved = 0;
        for (i = 0; i < 3; i++) {
            rider = &riverRaiders_Actors.riders[i];
            obj = rider->obj;
            for (j = 0; j < 3; j++) {
                if (j != i && riverRaiders_Contacts[i][j] == 1) {
                    otherRider = &riverRaiders_Actors.riders[j];
                    otherObj = otherRider->obj;
                    if (otherRider->speedX < 0.5f && otherRider->speedX > -0.5f) {
                        if (riverRaiders_Contacts[j][3] == 0 && riverRaiders_Contacts[j][4] == 0) {
                            otherRider->speedX = rider->speedX;
                            moved = 1;
                        }
                    }
                    if (obj->trans.x > otherObj->trans.x) {
                        if (rider->speedX < 0.0f) {
                            rider->speedX = -rider->speedX;
                            moved = 1;
                        } else if (rider->speedX < 0.5f && rider->speedX > -0.5f) {
                            rider->speedX = fabsf(otherRider->speedX);
                            moved = 1;
                        }
                    } else {
                        if (rider->speedX > 0.0f) {
                            rider->speedX = -rider->speedX;
                            moved = 1;
                        } else if (rider->speedX < 0.5f && rider->speedX > -0.5f) {
                            rider->speedX = -fabs(otherRider->speedX);
                            moved = 1;
                        }
                    }
                }
            }
            for (j = 0, count = 0; j < 3; j++) {
                if (j != i && riverRaiders_Contacts[i][j] == 1) {
                    count++;
                }
            }
            if (count >= 2) {
                moved = 1;
            }
            if (riverRaiders_Contacts[obj->work[1]][3] == 1) {
                obj->trans.x = riverRaiders_RopeRanges[obj->work[2]][0] + 65.0f;
                rider->speedX = 0.0f;
                moved = 1;
            }
            if (riverRaiders_Contacts[obj->work[1]][3] == 2) {
                obj->trans.x = riverRaiders_RopeRanges[obj->work[2]][1] - 65.0f;
                rider->speedX = 0.0f;
                moved = 1;
            }
            if (riverRaiders_Contacts[obj->work[1]][4] == 1) {
                obj->trans.x = 515.0f;
                rider->speedX = 0.0f;
                moved = 1;
            }
            if (riverRaiders_Contacts[obj->work[1]][4] == 2) {
                obj->trans.x = -515.0f;
                rider->speedX = 0.0f;
                moved = 1;
            }
            riverRaiders_FindRiderContacts(obj);
        }
        n++;
    } while (n < 21 && (s16)moved);
    for (i = 0; i < 3; i++) {
        rider = &riverRaiders_Actors.riders[i];
        obj = rider->obj;
        obj->trans.x += rider->speedX;
    }
}

// The COM rider steers toward nearby pickups.
void riverRaiders_ComSteerRider(s32 objAddr) {
    omObjData *obj = (omObjData *)objAddr;
    RiverRaidersRider *rider = &riverRaiders_Actors.riders[obj->work[1]];
    RiverRaidersItem *item;
    omObjData *itemObj;
    u16 player = obj->work[0];
    u8 dir = 0;
    f32 range = 0.0f;
    s16 i;

    rider->stunTimer--;
    if (rider->stunTimer <= 0) {
        rider->stunTimer = 0;
    }
    if ((u16)(rider->stunTimer % 3) < 2) {
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        Hu3DModelAttrChange(obj->model[1], 4, 0);
    } else {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
    }
    if (rider->stunTimer == 0) {
        dir = rand8();
        if (((GwPlayer[player].cpu_difficulty == 0) & (dir < 100)) || ((GwPlayer[player].cpu_difficulty == 1) & (dir < 150)) || ((GwPlayer[player].cpu_difficulty == 2) & (dir < 200)) || ((GwPlayer[player].cpu_difficulty == 3) & (dir < 255))) {
            switch (GwPlayer[player].cpu_difficulty) {
                case 0:
                    range = 100.0f;
                    break;
                case 1:
                    range = 150.0f;
                    break;
                case 2:
                    range = 200.0f;
                    break;
                case 3:
                    range = 300.0f;
                    break;
            }
            for (i = 19; i >= 0; i--) {
                item = &riverRaiders_Actors.items[i];
                itemObj = item->obj;
                if (itemObj->trans.z < obj->trans.z && itemObj->trans.x < obj->trans.x + range && itemObj->trans.x > obj->trans.x - range && item->state == 1) {
                    if (itemObj->trans.x < obj->trans.x) {
                        dir = 1;
                    }
                    if (itemObj->trans.x > obj->trans.x) {
                        dir = 2;
                    }
                }
            }
            for (i = 23; i >= 20; i--) {
                item = &riverRaiders_Actors.items[i];
                itemObj = item->obj;
                if (itemObj->trans.z < obj->trans.z && itemObj->trans.x < obj->trans.x + range && itemObj->trans.x > obj->trans.x - range && item->state == 1 && itemObj->trans.z > -100.0f) {
                    if (itemObj->trans.x < obj->trans.x) {
                        dir = 1;
                    }
                    if (itemObj->trans.x > obj->trans.x) {
                        dir = 2;
                    }
                }
            }
        }
    }
    rider->comCooldown--;
    if (rider->comCooldown <= 0) {
        rider->comCooldown = 0;
    }
    if (dir == 0) {
        rider->steer = 0;
    }
    if (dir % 5 == 1 && rider->comCooldown == 0) {
        rider->steer = 1;
        rider->comCooldown = 30;
    }
    if (dir % 5 == 2 && rider->comCooldown == 0) {
        rider->steer = 2;
        rider->comCooldown = 30;
    }
}

// Gets a COM rider's steering.
void riverRaiders_ComRiderInput(s32 objAddr) {
    riverRaiders_ComSteerRider(objAddr);
}

// Gets a rider's steering from the stick.
void riverRaiders_ReadRiderInput(omObjData *obj) {
    RiverRaidersRider *rider = &riverRaiders_Actors.riders[obj->work[1]];
    u16 player = obj->work[0];

    rider->steer = 0;
    rider->stunTimer--;
    if (rider->stunTimer <= 0) {
        rider->stunTimer = 0;
    }
    if ((u16)(rider->stunTimer % 3) < 2) {
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        Hu3DModelAttrChange(obj->model[1], 4, 0);
    } else {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
    }
    if (rider->stunTimer == 0) {
        if (HuPadStkX[GwPlayer[player].pad] < -29) {
            rider->steer = 1;
        }
        if (HuPadStkX[GwPlayer[player].pad] >= 30) {
            rider->steer = 2;
        }
    }
}

// Applies a rider's steering, motion and drift back.
void riverRaiders_MoveRider(omObjData *obj) {
    RiverRaidersRider *rider = &riverRaiders_Actors.riders[obj->work[1]];
    omObjData *driverObj = riverRaiders_Actors.riders[3].obj;

    switch (rider->steer) {
        case 0:
            if (rider->stunTimer <= 0) {
                if (rider->pose != 0) {
                    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
                    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[4]].motionNo, 0, 10, 2);
                    rider->pose = 0;
                    rider->reach = 0;
                }
            } else if (rider->pose != 3) {
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[3]].motionNo, 0, 10, 1);
                Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[7]].motionNo, 0, 10, 1);
                rider->pose = 3;
                rider->reach = 0;
            }
            if (rider->speedX < 0.0f) {
                rider->speedX += 0.05;
            }
            if (rider->speedX > 0.0f) {
                rider->speedX -= 0.05;
            }
            if ((s16)rider->speedX == 0 && rider->speedX < 0.3f && rider->speedX > -0.3f) {
                if (obj->trans.x > (obj->work[2] - 1.0f) * 300.0f + driverObj->trans.x) {
                    rider->speedX = -0.5f;
                }
                if (obj->trans.x < (obj->work[2] - 1.0f) * 300.0f + driverObj->trans.x) {
                    rider->speedX = 0.5f;
                }
            }
            if (riverRaiders_TurnAngles[obj->work[1]] < 0.0f) {
                riverRaiders_TurnAngles[obj->work[1]] += 1.0f;
            }
            if (riverRaiders_TurnAngles[obj->work[1]] > 0.0f) {
                riverRaiders_TurnAngles[obj->work[1]] -= 1.0f;
            }
            if ((s16)riverRaiders_TurnAngles[obj->work[1]] == 0) {
                riverRaiders_TurnAngles[obj->work[1]] = 0.0f;
            }
            break;
        case 1:
            if (rider->pose != 2) {
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
                Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[6]].motionNo, 0, 10, 2);
                rider->pose = 2;
                rider->reach = 0;
            }
            if (rider->speedX > -7.0f) {
                rider->speedX -= 0.3f;
                if (rider->speedX < -7.0f) {
                    rider->speedX = -7.0f;
                }
            }
            riverRaiders_TurnAngles[obj->work[1]] += 3.0f;
            if (riverRaiders_TurnAngles[obj->work[1]] >= 20.0f) {
                riverRaiders_TurnAngles[obj->work[1]] = 20.0f;
            }
            break;
        case 2:
            if (rider->pose != 1) {
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
                Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[5]].motionNo, 0, 10, 2);
                rider->pose = 1;
                rider->reach = 0;
            }
            if (rider->speedX < 7.0f) {
                rider->speedX += 0.3f;
                if (rider->speedX > 7.0f) {
                    rider->speedX = 7.0f;
                }
            }
            riverRaiders_TurnAngles[obj->work[1]] -= 3.0f;
            if (riverRaiders_TurnAngles[obj->work[1]] <= -20.0f) {
                riverRaiders_TurnAngles[obj->work[1]] = -20.0f;
            }
            break;
    }
    riverRaiders_FindRiderContacts(obj);
}

// Runs one rider for the current phase.
void riverRaiders_UpdateRider(omObjData *obj) {
    RiverRaidersRider *rider;
    omObjData *otherObj;
    RiverRaidersRider *other;
    s16 i;
    u16 player;

    rider = &riverRaiders_Actors.riders[obj->work[1]];
    player = obj->work[0];
    switch (riverRaiders_Phase) {
        case 2:
            if (riverRaiders_Timer > 0) {
                if (GwPlayer[player].stat & 1) {
                    riverRaiders_ComRiderInput((s32)obj);
                } else {
                    riverRaiders_ReadRiderInput(obj);
                }
                riverRaiders_MoveRider(obj);
            }
            break;
        case 3:
            rider->jumpSpeed = 10.0f;
            if (rider->pose != 0) {
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
                Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[4]].motionNo, 0, 10, 2);
                rider->pose = 0;
            }
            if (riverRaiders_TurnAngles[obj->work[1]] < 0.0f) {
                riverRaiders_TurnAngles[obj->work[1]] += 1.0f;
            }
            if (riverRaiders_TurnAngles[obj->work[1]] > 0.0f) {
                riverRaiders_TurnAngles[obj->work[1]] -= 1.0f;
            }
            if ((s16)riverRaiders_TurnAngles[obj->work[1]] == 0) {
                riverRaiders_TurnAngles[obj->work[1]] = 0.0f;
            }
            break;
        case 5:
        case 10:
            if (riverRaiders_RiderCoins != 0) {
                if (rider->cheeredF == 0) {
                    CharFXPlayPlayer(0x28F, obj->work[0]);
                    rider->cheeredF = 1;
                }
                switch (riverRaiders_DriftDir) {
                    case -1:
                        if (rider->pose != 2) {
                            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
                            Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[6]].motionNo, 0, 10, 2);
                            rider->pose = 2;
                        }
                        if (riverRaiders_HopDelay > 0) {
                            obj->trans.x = obj->trans.x - 10.0f;
                        } else {
                            obj->trans.x = obj->trans.x - 0.0f;
                        }
                        riverRaiders_TurnAngles[obj->work[1]] += 3.0f;
                        if (riverRaiders_TurnAngles[obj->work[1]] >= 20.0f) {
                            riverRaiders_TurnAngles[obj->work[1]] = 20.0f;
                        }
                        break;
                    case 1:
                        if (rider->pose != 1) {
                            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
                            Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[5]].motionNo, 0, 10, 2);
                            rider->pose = 1;
                        }
                        if (riverRaiders_HopDelay > 0) {
                            obj->trans.x = obj->trans.x + 10.0f;
                        } else {
                            obj->trans.x = obj->trans.x + 0.0f;
                        }
                        riverRaiders_TurnAngles[obj->work[1]] -= 3.0f;
                        if (riverRaiders_TurnAngles[obj->work[1]] <= -20.0f) {
                            riverRaiders_TurnAngles[obj->work[1]] = -20.0f;
                        }
                        break;
                }
                if (obj->trans.y <= 1.0f) {
                    Hu3DModelAttrChange(obj->model[2], 4, 0);
                } else {
                    Hu3DModelAttrChange(obj->model[2], 4, 4);
                }
                if (obj->work[1] == 2) {
                    if (--riverRaiders_HopDelay <= 0) {
                        for (i = 0; i < 3; i++) {
                            other = &riverRaiders_Actors.riders[i];
                            otherObj = other->obj;
                            otherObj->trans.y = riverRaiders_ApplyGravity(otherObj->trans.y, &other->jumpSpeed, 1.0f);
                        }
                        riverRaiders_HopDelay = 0;
                        if ((s16)obj->trans.y == 0.0f) {
                            for (i = 0; i < 3; i++) {
                                other = &riverRaiders_Actors.riders[i];
                                other->jumpSpeed = 10.0f;
                            }
                            riverRaiders_HopDelay = 30;
                        }
                    }
                    for (i = 0; i < 3; i++) {
                        other = &riverRaiders_Actors.riders[i];
                        otherObj = other->obj;
                        if (otherObj->work[2] == 0 && otherObj->trans.x - 65.0f <= -580.0f) {
                            riverRaiders_DriftDir = 1;
                        }
                        if (otherObj->work[2] == 2 && otherObj->trans.x + 65.0f >= 580.0f) {
                            riverRaiders_DriftDir = -1;
                        }
                    }
                }
            }
            if (riverRaiders_RiderCoins == 0) {
                if (rider->pose != 3) {
                    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[3]].motionNo, 0, 10, 1);
                    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[7]].motionNo, 0, 10, 1);
                    rider->pose = 3;
                }
                switch (riverRaiders_DriftDir) {
                    case -1:
                        rider->driftTimer++;
                        obj->trans.x -= 3.0f;
                        riverRaiders_TurnAngles[obj->work[1]] += 3.0f;
                        if (riverRaiders_TurnAngles[obj->work[1]] >= 20.0f) {
                            riverRaiders_TurnAngles[obj->work[1]] = 20.0f;
                        }
                        break;
                    case 1:
                        rider->driftTimer++;
                        obj->trans.x += 3.0f;
                        riverRaiders_TurnAngles[obj->work[1]] -= 3.0f;
                        if (riverRaiders_TurnAngles[obj->work[1]] <= -20.0f) {
                            riverRaiders_TurnAngles[obj->work[1]] = -20.0f;
                        }
                        break;
                }
                if (obj->work[1] == 2) {
                    for (i = 0; i < 3; i++) {
                        other = &riverRaiders_Actors.riders[i];
                        otherObj = other->obj;
                        if (otherObj->work[2] == 0 && otherObj->trans.x - 65.0f <= -580.0f) {
                            riverRaiders_DriftDir = 1;
                            rider->driftTimer = 0;
                        }
                        if (otherObj->work[2] == 2 && otherObj->trans.x + 65.0f >= 580.0f) {
                            riverRaiders_DriftDir = -1;
                            rider->driftTimer = 0;
                        }
                    }
                    if (rider->driftTimer >= 30) {
                        riverRaiders_DriftDir *= -1;
                        for (i = 0; i < 3; i++) {
                            rider->driftTimer = 0;
                        }
                    }
                }
            }
            break;
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[2], obj->rot.x, riverRaiders_TurnAngles[obj->work[1]], obj->rot.z);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelRotSet(obj->model[3], obj->rot.x, obj->rot.y, obj->rot.z);
}

// Loads a rider in a random free lane.
void riverRaiders_InitRider(omObjData *obj) {
    RiverRaidersRider *rider = &riverRaiders_Actors.riders[obj->work[1]];
    s8 chr = GwPlayer[obj->work[0]].chr;
    u8 lane;

    obj->model[0] = ModelRead3(CharModelFileTbl[chr][0] | CharModelFileTbl[chr][1], 0x6A9);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0x4F));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 0x50));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 0x51));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0x52));
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionTimeSet(obj->model[0], 0.0f);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    lane = rand8() % 3;
    while (TRUE) {
        if (lane != (u8)riverRaiders_TakenLanes[0] && lane != (u8)riverRaiders_TakenLanes[1]) {
            obj->work[2] = lane;
            riverRaiders_TakenLanes[(u8)riverRaiders_TakenLaneCount] = lane;
            riverRaiders_TakenLaneCount++;
            switch (obj->work[2]) {
                case 0:
                    obj->trans.x = -300.0f;
                    break;
                case 1:
                    obj->trans.x = 0.0f;
                    break;
                case 2:
                    obj->trans.x = 300.0f;
                    break;
            }
            break;
        }
        lane = (lane + 1) % 3;
    }
    obj->trans.y = 0.0f;
    obj->trans.z = 600.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->rot.x = 0.0f;
    obj->rot.y = 180.0f;
    obj->rot.z = 0.0f;
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    obj->model[1] = ModelRead3(0x2A000B, 0x4B9);
    MotionRead(obj, 4, 0x2A000C);
    MotionRead(obj, 5, 0x2A000D);
    MotionRead(obj, 6, 0x2A000E);
    MotionRead(obj, 7, 0x2A000F);
    Hu3DMotionCopy(obj->model[1], obj->motion[4]);
    Hu3DMotionTimeSet(obj->model[1], 0.0f);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    obj->model[2] = ModelRead3(0x2A0011, 0x4A9);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[2], 0.5f, 1.0f, 0.5f);
    Hu3DMotionAttrChange(obj->model[2], 2, 2);
    obj->model[3] = ModelRead(0, 0x4A9);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[3], 1.0f, 1.0f, 1.0f);
    Hu3DModelObjAllAttrChange(obj->model[3], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[3]);
    Hu3DModelDynamicFree(obj->model[3]);
    rider->faceFile = espFileLoad(riverRaiders_FaceFiles[chr]);
    rider->faceSprite = InitEspriteSlot(rider->faceFile, 0, 0);
    espAttrSet(rider->faceSprite, 0x1000);
    espPosSet(rider->faceSprite, riverRaiders_RiderFacePos[obj->work[2]][0], riverRaiders_RiderFacePos[obj->work[2]][1]);
    espScaleSet(rider->faceSprite, 1.0f, 1.0f);
    obj->func = riverRaiders_UpdateRider;
}

// Creates the three riders.
void riverRaiders_CreateRiders(void) {
    u16 type = 0;
    s16 i;
    s32 j = 0;
    omObjData **slot;
    omObjData *obj;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group != 0) {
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
            slot = &riverRaiders_Actors.riders[j].obj;
            obj = omAddObj(750, 9, 60, -1, riverRaiders_InitRider);
            obj->work[0] = type;
            obj->work[1] = j;
            j++;
            *slot = obj;
        }
    }
}

// Moves an item around others and checks who hits it.
void riverRaiders_MoveItem(omObjData *obj) {
    RiverRaidersRider *riders[4];
    omObjData *riderObjs[4];
    RiverRaidersItem *item;
    RiverRaidersRider *driver;
    omObjData *driverObj;
    RiverRaidersItem *other;
    omObjData *otherObj;
    s16 i;
    s16 m;
    f32 z;
    f32 speed;

    item = &riverRaiders_Actors.items[obj->work[0]];
    driver = &riverRaiders_Actors.riders[3];
    driverObj = riverRaiders_Actors.riders[3].obj;
    for (i = 0; i < 3; i++) {
        riders[i] = &riverRaiders_Actors.riders[i];
        riderObjs[i] = riders[i]->obj;
    }
    switch (obj->work[1]) {
        case 0:
            z = obj->trans.z + 7.0f;
            speed = 7.0f;
            for (i = 0; i < 30; i++) {
                if (obj->work[0] != i) {
                    other = &riverRaiders_Actors.items[i];
                    otherObj = other->obj;
                    item->blockedF = 0;
                    if (i < 20 && other->state == 1 && otherObj->trans.x + 50.0f >= obj->trans.x - 50.0f && otherObj->trans.x - 50.0f <= obj->trans.x + 50.0f && otherObj->trans.z + 50.0f >= z - 50.0f && otherObj->trans.z - 50.0f <= z + 50.0f) {
                        item->blockedF = 1;
                        if (item->avoidingF == 0) {
                            if (otherObj->trans.x >= obj->trans.x) {
                                item->avoidDir = 1;
                            } else {
                                item->avoidDir = 2;
                            }
                            item->avoidingF = 1;
                        }
                        switch (item->avoidDir) {
                            case 1:
                                obj->trans.x -= 5.0f;
                                if (obj->trans.x - 50.0f <= -580.0f) {
                                    obj->trans.x += 5.0f;
                                    item->avoidDir = 2;
                                }
                                break;
                            case 2:
                                obj->trans.x += 5.0f;
                                if (obj->trans.x + 50.0f >= 580.0f) {
                                    obj->trans.x -= 5.0f;
                                    item->avoidDir = 1;
                                }
                                break;
                        }
                    }
                    if (i >= 20 && i < 24 && other->state == 1 && otherObj->trans.x + 40.0f >= obj->trans.x - 50.0f && otherObj->trans.x - 40.0f <= obj->trans.x + 50.0f && otherObj->trans.z + 40.0f >= z - 50.0f && otherObj->trans.z - 40.0f <= z + 50.0f) {
                        item->blockedF = 1;
                        if (item->avoidingF == 0) {
                            if (otherObj->trans.x >= obj->trans.x) {
                                item->avoidDir = 1;
                            } else {
                                item->avoidDir = 2;
                            }
                            item->avoidingF = 1;
                        }
                        switch (item->avoidDir) {
                            case 1:
                                obj->trans.x -= 5.0f;
                                if (obj->trans.x - 50.0f <= -580.0f) {
                                    obj->trans.x += 5.0f;
                                    item->avoidDir = 2;
                                }
                                break;
                            case 2:
                                obj->trans.x += 5.0f;
                                if (obj->trans.x + 50.0f >= 580.0f) {
                                    obj->trans.x -= 5.0f;
                                    item->avoidDir = 1;
                                }
                                break;
                        }
                        speed = 10.0f;
                    }
                    if (i >= 24 && other->state == 1 && otherObj->trans.x + 150.0f >= obj->trans.x - 50.0f && otherObj->trans.x - 150.0f <= obj->trans.x + 50.0f && otherObj->trans.z + 60.0f >= z - 50.0f && otherObj->trans.z - 60.0f <= z + 50.0f) {
                        item->blockedF = 1;
                        if (item->avoidingF == 0) {
                            if (otherObj->trans.x >= obj->trans.x) {
                                item->avoidDir = 1;
                            } else {
                                item->avoidDir = 2;
                            }
                            item->avoidingF = 1;
                        }
                        switch (item->avoidDir) {
                            case 1:
                                obj->trans.x -= 5.0f;
                                if (obj->trans.x - 50.0f <= -580.0f) {
                                    obj->trans.x += 5.0f;
                                    item->avoidDir = 2;
                                }
                                break;
                            case 2:
                                obj->trans.x += 5.0f;
                                if (obj->trans.x + 50.0f >= 580.0f) {
                                    obj->trans.x -= 5.0f;
                                    item->avoidDir = 1;
                                }
                                break;
                        }
                        speed = 13.0f;
                    }
                }
            }
            if (item->blockedF == 0) {
                item->avoidingF = 0;
            }
            obj->trans.z = speed + obj->trans.z;
            if (riverRaiders_Phase == 2) {
                if (driver->stunTimer == 0) {
                    if (driverObj->trans.x + 60.0f >= obj->trans.x - 50.0f && driverObj->trans.x - 60.0f <= obj->trans.x + 50.0f && driverObj->trans.z + 60.0f >= obj->trans.z - 50.0f && driverObj->trans.z - 60.0f <= obj->trans.z + 50.0f) {
                        if (item->state == 1) {
                            riverRaiders_DriverCoins += 1;
                            m = HuParticleBurstStart(riverRaiders_PickupEffect, 0, 0, 0);
                            HuAudFXPlayPlayerChecked(riverRaiders_CoinSe, driverObj->work[0]);
                            Hu3DModelPosSet(m, obj->trans.x, obj->trans.y, obj->trans.z);
                            Hu3DModelScaleSet(m, 3.0f, 3.0f, 3.0f);
                        }
                        item->state = 0;
                        Hu3DModelAttrChange(*obj->model, 4, 4);
                    }
                }
                for (i = 0; i < 3; i++) {
                    if (riders[i]->stunTimer == 0) {
                        if (riderObjs[i]->trans.x + 65.0f >= obj->trans.x - 50.0f && riderObjs[i]->trans.x - 65.0f <= obj->trans.x + 50.0f && riderObjs[i]->trans.z + 55.0f >= obj->trans.z - 50.0f && riderObjs[i]->trans.z - 55.0f <= obj->trans.z + 50.0f) {
                            if (item->state == 1) {
                                riverRaiders_RiderCoins += 1;
                                m = HuParticleBurstStart(riverRaiders_PickupEffect, 0, 0, 0);
                                HuAudFXPlayPlayerChecked(riverRaiders_CoinSe, riderObjs[i]->work[0]);
                                Hu3DModelPosSet(m, obj->trans.x, obj->trans.y, obj->trans.z);
                                Hu3DModelScaleSet(m, 3.0f, 3.0f, 3.0f);
                            }
                            item->state = 0;
                            Hu3DModelAttrChange(*obj->model, 4, 4);
                        }
                    }
                }
            }
            break;
        case 1:
            z = obj->trans.z + 10.0f;
            speed = 10.0f;
            for (i = 0; i < 30; i++) {
                if (obj->work[0] != i) {
                    other = &riverRaiders_Actors.items[i];
                    otherObj = other->obj;
                    item->blockedF = 0;
                    if (i >= 20 && i < 24 && other->state == 1 && otherObj->trans.x + 40.0f >= obj->trans.x - 40.0f && otherObj->trans.x - 40.0f <= obj->trans.x + 40.0f && otherObj->trans.z + 40.0f >= z - 40.0f && otherObj->trans.z - 40.0f <= z + 40.0f) {
                        item->blockedF = 1;
                        if (item->avoidingF == 0) {
                            if (otherObj->trans.x >= obj->trans.x) {
                                item->avoidDir = 1;
                            } else {
                                item->avoidDir = 2;
                            }
                            item->avoidingF = 1;
                        }
                        switch (item->avoidDir) {
                            case 1:
                                obj->trans.x -= 5.0f;
                                if (obj->trans.x - 40.0f <= -580.0f) {
                                    obj->trans.x += 5.0f;
                                    item->avoidDir = 2;
                                }
                                break;
                            case 2:
                                obj->trans.x += 5.0f;
                                if (obj->trans.x + 40.0f >= 580.0f) {
                                    obj->trans.x -= 5.0f;
                                    item->avoidDir = 1;
                                }
                                break;
                        }
                    }
                    if (i >= 24 && other->state == 1 && otherObj->trans.x + 150.0f >= obj->trans.x - 40.0f && otherObj->trans.x - 150.0f <= obj->trans.x + 40.0f && otherObj->trans.z + 60.0f >= z - 40.0f && otherObj->trans.z - 60.0f <= z + 40.0f) {
                        item->blockedF = 1;
                        if (item->avoidingF == 0) {
                            if (otherObj->trans.x >= obj->trans.x) {
                                item->avoidDir = 1;
                            } else {
                                item->avoidDir = 2;
                            }
                            item->avoidingF = 1;
                        }
                        switch (item->avoidDir) {
                            case 1:
                                obj->trans.x -= 5.0f;
                                if (obj->trans.x - 40.0f <= -580.0f) {
                                    obj->trans.x += 5.0f;
                                    item->avoidDir = 2;
                                }
                                break;
                            case 2:
                                obj->trans.x += 5.0f;
                                if (obj->trans.x + 40.0f >= 580.0f) {
                                    obj->trans.x -= 5.0f;
                                    item->avoidDir = 1;
                                }
                                break;
                        }
                        speed = 13.0f;
                    }
                }
            }
            if (item->blockedF == 0) {
                item->avoidingF = 0;
            }
            obj->trans.z = speed + obj->trans.z;
            if (riverRaiders_Phase == 2) {
                if (driver->stunTimer == 0) {
                    if (driverObj->trans.x + 60.0f >= obj->trans.x - 40.0f && driverObj->trans.x - 60.0f <= obj->trans.x + 40.0f && driverObj->trans.z + 60.0f >= obj->trans.z - 40.0f && driverObj->trans.z - 60.0f <= obj->trans.z + 40.0f) {
                        if (item->state == 1) {
                            riverRaiders_DriverCoins += 5;
                            m = HuParticleBurstStart(riverRaiders_PickupEffect, 0, 0, 0);
                            HuAudFXPlayPlayerChecked(riverRaiders_BigPickupSe, driverObj->work[0]);
                            Hu3DModelPosSet(m, obj->trans.x, obj->trans.y, obj->trans.z);
                            Hu3DModelScaleSet(m, 3.0f, 3.0f, 3.0f);
                            if (!(GwPlayer[driverObj->work[0]].stat & 1)) {
                                omVibrate(driverObj->work[0], 2, 3, 10);
                            }
                        }
                        item->state = 0;
                        Hu3DModelAttrChange(*obj->model, 4, 4);
                    }
                }
                for (i = 0; i < 3; i++) {
                    if (riders[i]->stunTimer == 0) {
                        if (riderObjs[i]->trans.x + 65.0f >= obj->trans.x - 40.0f && riderObjs[i]->trans.x - 65.0f <= obj->trans.x + 40.0f && riderObjs[i]->trans.z + 55.0f >= obj->trans.z - 40.0f && riderObjs[i]->trans.z - 55.0f <= obj->trans.z + 40.0f) {
                            if (item->state == 1) {
                                riverRaiders_RiderCoins += 5;
                                m = HuParticleBurstStart(riverRaiders_PickupEffect, 0, 0, 0);
                                HuAudFXPlayPlayerChecked(riverRaiders_BigPickupSe, riderObjs[i]->work[0]);
                                Hu3DModelPosSet(m, obj->trans.x, obj->trans.y, obj->trans.z);
                                Hu3DModelScaleSet(m, 3.0f, 3.0f, 3.0f);
                                if (!(GwPlayer[riderObjs[i]->work[0]].stat & 1)) {
                                    omVibrate(riderObjs[i]->work[0], 2, 3, 10);
                                }
                            }
                            item->state = 0;
                            Hu3DModelAttrChange(*obj->model, 4, 4);
                        }
                    }
                }
            }
            break;
        case 2:
            obj->trans.z += 13.0f;
            if (riverRaiders_Phase == 2) {
                i = 0;
                if (driver->stunTimer == 0 && item->state == 1) {
                    if (driverObj->trans.x + 60.0f >= obj->trans.x - 150.0f && driverObj->trans.x - 60.0f <= obj->trans.x + 150.0f && driverObj->trans.z + 60.0f >= obj->trans.z - 60.0f && driverObj->trans.z - 60.0f <= obj->trans.z + 60.0f) {
                        driver->stunTimer = 60;
                        HuAudFXPlayPlayerChecked(riverRaiders_HitSe, driverObj->work[0]);
                        CharFXPlayPlayer(0x286, driverObj->work[0]);
                        item->state = 2;
                        if (!(GwPlayer[driverObj->work[0]].stat & 1)) {
                            omVibrate(driverObj->work[0], 20, 0, 20);
                        }
                    }
                }
                for (i = 0; i < 3; i++) {
                    if (riders[i]->stunTimer == 0) {
                        if (item->state == 1 || item->state == 2) {
                            if (riderObjs[i]->trans.x + 65.0f >= obj->trans.x - 150.0f && riderObjs[i]->trans.x - 65.0f <= obj->trans.x + 150.0f && riderObjs[i]->trans.z + 55.0f >= obj->trans.z - 60.0f && riderObjs[i]->trans.z - 55.0f <= obj->trans.z + 60.0f) {
                                riders[i]->stunTimer = 30;
                                HuAudFXPlayPlayerChecked(riverRaiders_HitSe, riderObjs[i]->work[0]);
                                CharFXPlayPlayer(0x286, riderObjs[i]->work[0]);
                                item->state = 2;
                                if (!(GwPlayer[riderObjs[i]->work[0]].stat & 1)) {
                                    omVibrate(riderObjs[i]->work[0], 20, 0, 20);
                                }
                            }
                        }
                    }
                }
                if (item->state == 2) {
                    item->state = 3;
                }
            }
            break;
    }
}

// Sends out new items on timers and runs one item.
void riverRaiders_UpdateItem(omObjData *obj) {
    RiverRaidersItem *item = &riverRaiders_Actors.items[obj->work[0]];
    RiverRaidersItem *other;
    s16 i;
    u8 active;

    switch (riverRaiders_Phase) {
        case 2:
        case 3:
        case 4:
            if (obj->work[0] == 0) {
                if ((s16)(riverRaiders_Timer % 29) == 0 && (u8)riverRaiders_CoinCount < 20) {
                    other = &riverRaiders_Actors.items[(u8)riverRaiders_CoinCount];
                    Hu3DModelAttrChange(other->obj->model[0], 4, 0);
                    riverRaiders_CoinCount++;
                    if (other->state == 0) {
                        other->state = 1;
                    }
                }
                if ((s16)(riverRaiders_Timer % 181) == 0 && (u8)riverRaiders_BigPickupCount < 3) {
                    other = &riverRaiders_Actors.items[(u8)riverRaiders_BigPickupCount + 20];
                    Hu3DModelAttrChange(other->obj->model[0], 4, 0);
                    riverRaiders_BigPickupCount++;
                    if (other->state == 0) {
                        other->state = 1;
                    }
                }
                if (riverRaiders_Timer < 221 && (u8)riverRaiders_BigPickupCount == 3) {
                    other = &riverRaiders_Actors.items[(u8)riverRaiders_BigPickupCount + 20];
                    Hu3DModelAttrChange(other->obj->model[0], 4, 0);
                    riverRaiders_BigPickupCount++;
                    if (other->state == 0) {
                        other->state = 1;
                    }
                }
                if ((s16)(riverRaiders_Timer % 125) == 0 && (u8)riverRaiders_ObstacleCount < 5) {
                    other = &riverRaiders_Actors.items[(u8)riverRaiders_ObstacleCount + 24];
                    Hu3DModelAttrChange(other->obj->model[0], 4, 0);
                    riverRaiders_ObstacleCount++;
                    if (other->state == 0) {
                        other->state = 1;
                    }
                }
                if (riverRaiders_Timer < 241 && (u8)riverRaiders_ObstacleCount == 5) {
                    other = &riverRaiders_Actors.items[(u8)riverRaiders_ObstacleCount + 24];
                    Hu3DModelAttrChange(other->obj->model[0], 4, 0);
                    riverRaiders_ObstacleCount++;
                    if (other->state == 0) {
                        other->state = 1;
                    }
                }
            }
            if (item->state == 1) {
                riverRaiders_MoveItem(obj);
                switch (item->bobDir) {
                    case 0:
                        obj->trans.y -= 1.0f;
                        item->bobTimer++;
                        if (item->bobTimer >= 30) {
                            item->bobDir = 1;
                            item->bobTimer = 0;
                        }
                        break;
                    case 1:
                        obj->trans.y += 1.0f;
                        item->bobTimer++;
                        if (item->bobTimer >= 30) {
                            item->bobDir = 0;
                            item->bobTimer = 0;
                        }
                        break;
                }
                if (obj->trans.z > 1200.0) {
                    item->state = 0;
                    Hu3DModelAttrChange(obj->model[0], 4, 4);
                }
            }
            if (obj->work[0] >= 24) {
                switch (item->state) {
                    case 3:
                        item->state = 4;
                        Hu3DMotionCopy(obj->model[0], obj->motion[0]);
                        Hu3DMotionAttrChange(obj->model[0], 2, 0);
                        break;
                    case 4:
                        if (HmfModelData[obj->model[0]].motionTime >= 30.0f) {
                            if (HmfModelData[obj->model[0]].motionTime == 30.0f) {
                                Hu3DModelColorChangeInit(obj->model[0]);
                            }
                            item->alpha -= 13;
                            if (item->alpha <= 0) {
                                item->alpha = 0;
                            }
                            Hu3DModelTPLvlSet(obj->model[0], item->alpha);
                        }
                        if (HmfModelData[obj->model[0]].motionTime == riverRaiders_BreakMotionLength) {
                            item->state = 0;
                            Hu3DModelAttrChange(obj->model[0], 4, 4);
                        }
                        break;
                }
            }
            if (obj->work[0] == 0) {
                active = 0;
                if (riverRaiders_Phase == 4) {
                    for (i = 0; i < 30; i++) {
                        other = &riverRaiders_Actors.items[i];
                        if (other->state != 0) {
                            active = 1;
                        }
                    }
                    if (active == 0) {
                        riverRaiders_DriverSignal = 4;
                    }
                }
            }
            break;
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
}

// Loads a coin, a big pickup or an obstacle.
void riverRaiders_InitItem(omObjData *obj) {
    RiverRaidersItem *item = &riverRaiders_Actors.items[obj->work[0]];
    u16 ofs = rand8() * 5;
    u16 spr;

    switch (obj->work[1]) {
        case 0:
            spr = SprModelRead(0x210026, 0x289, 8);
            obj->model[0] = HmfSprData[spr].model;
            Hu3DModelObjAllAttrChange(obj->model[0], 0x70000000, 0x70000000);
            HmfAnimSpeedSet(HmfSprData[spr].motionNo, 10.0f);
            if ((obj->work[0] & 1) == 0) {
                obj->trans.x = -(ofs / 2) + 120.0f;
            } else {
                obj->trans.x = (ofs / 2) - 120.0f;
            }
            obj->trans.y = 20.0f;
            obj->trans.z = -1200.0f;
            Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
            obj->scale.x = obj->scale.y = obj->scale.z = 2.0f;
            Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
            break;
        case 1:
            obj->model[0] = ModelRead3(0x2A0005, 0x299);
            if ((obj->work[0] & 1) == riverRaiders_BigPickupSide) {
                obj->trans.x = -(ofs / 2) + 120.0f;
            } else {
                obj->trans.x = (ofs / 2) - 120.0f;
            }
            obj->trans.y = -30.0f;
            obj->trans.z = -1400.0f;
            Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
            obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
            Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
            break;
        case 2:
            obj->model[0] = ModelRead3(0x2A0006, 0x2A9);
            MotionRead(obj, 0, 0x2A0007);
            Hu3DMotionCopy(obj->model[0], obj->motion[0]);
            Hu3DMotionAttrChange(obj->model[0], 2, 1);
            item->alpha = 255;
            if ((obj->work[0] & 1) == 0) {
                obj->trans.x = -(ofs / 2) + 220.0f;
            } else {
                obj->trans.x = (ofs / 2) - 220.0f;
            }
            obj->trans.y = 0.0f;
            obj->trans.z = -1600.0f;
            Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
            obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
            Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
            riverRaiders_BreakMotionLength = Hu3DMotionData[HmfModelData[obj->model[0]].motionNo].unk02;
            break;
    }
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->func = riverRaiders_UpdateItem;
}

// Creates all 30 items.
void riverRaiders_CreateItems(void) {
    s16 i;
    RiverRaidersItem *slot;
    omObjData *obj;

    for (i = 0; i < 30; i++) {
        slot = &riverRaiders_Actors.items[i];
        obj = omAddObj(550, 5, 5, -1, riverRaiders_InitItem);
        obj->work[0] = i;
        if (i < 20) {
            obj->work[1] = 0;
        }
        if (i >= 20 && i < 24) {
            obj->work[1] = 1;
        }
        if (i >= 24) {
            obj->work[1] = 2;
        }
        slot->obj = obj;
    }
}

// Sets up the camera.
void riverRaiders_InitCameraViews(void) {
    u32 i;

    for (i = 0; i < 1; i++) {
        CZoomM[i] = 2275.0f;
        CRotM[i].x = 319.3f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
        CenterM[i].x = 0.0f;
        CenterM[i].y = -195.0f;
        CenterM[i].z = 0.0f;
    }
}

// Leaves the overlay.
void riverRaiders_Exit(void) {
    osViBlack(0U);
    HuAudFXStop(-1);
    omOvlReturnEx(1);
}

// Leaves once the fade has finished.
void riverRaiders_WaitFadeOut(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = riverRaiders_Exit;
    }
}

// Fades out when practice is quit.
void riverRaiders_WatchPracticeEnd(omObjData *obj) {
    if (omSysExitReq == 1) {
        WipeCreateOut(0, 20);
        obj->func = riverRaiders_WaitFadeOut;
        HuAudSeqFadeOut(30);
        HuAudFXFadeOutAll(30);
    }
}

// Start, timer, finish, coin payout and leaving.
void riverRaiders_UpdateJudge(omObjData *obj) {
    RiverRaidersRider *riders[3];
    omObjData *riderObjs[3];
    RiverRaidersRider *driver = (RiverRaidersRider *)&riverRaiders_DriverObj;
    omObjData *driverObj = driver->obj;
    s16 i;

    for (i = 0; i < 3; i++) {
        riders[i] = &riverRaiders_Actors.riders[i];
        riderObjs[i] = riders[i]->obj;
    }
    if (riverRaiders_Phase == 10) {
        if (riverRaiders_RiverSeHandle != -1) {
            HuAudFXFadeOut(riverRaiders_RiverSeHandle, 30);
            riverRaiders_RiverSeHandle = -1;
        }
    } else if (riverRaiders_RiverSeHandle == -1) {
        riverRaiders_RiverSeHandle = HuAudFXPlay(0x342);
    }
    switch (riverRaiders_Phase) {
        case 0:
            riverRaiders_SetPhase(1);
            riverRaiders_Timer = 0;
            break;
        case 1:
            if (riverRaiders_Timer == 0) {
                GMesCreate(4);
                riverRaiders_Timer++;
            } else if (riverRaiders_Timer > 32) {
                HuAudSeqPlay(0x2E);
            } else {
                riverRaiders_Timer++;
            }
            if (GMesStatGet() == 0) {
                riverRaiders_SetPhase(2);
                GMesCreate(0x1A, 30, 160, 28);
                riverRaiders_Timer = 901;
            }
            break;
        case 2:
            if (riverRaiders_Timer > 0) {
                riverRaiders_Timer--;
                GMesTimerValueSet((riverRaiders_Timer + 29) / 30);
            } else {
                GMesTimerEnd();
                riverRaiders_SetPhase(3);
                GMesCreate(0xF);
                HuAudSeqFadeOut(120);
            }
            riverRaiders_PushRidersApart();
            break;
        case 3:
            if ((u8)riverRaiders_DriverSignal == 3 && GMesStatGet() == 0) {
                riverRaiders_SetPhase(4);
                riverRaiders_Timer = -15;
            }
            break;
        case 4:
            if (riverRaiders_Timer >= 0) {
                if ((u8)riverRaiders_DriverSignal == 4) {
                    riverRaiders_SetPhase(5);
                    GwPlayer[driverObj->work[0]].gameCoin = riverRaiders_DriverCoins;
                    for (i = 0; i < 3; i++) {
                        GwPlayer[riderObjs[i]->work[0]].gameCoin = riverRaiders_RiderCoins;
                    }
                    if (riverRaiders_DriverCoins + riverRaiders_RiderCoins == 0) {
                        riverRaiders_Timer = 144;
                    } else if (riverRaiders_DriverCoins == 0 || riverRaiders_RiderCoins == 0) {
                        riverRaiders_Timer = 98;
                    } else {
                        riverRaiders_Timer = 125;
                    }
                }
            } else {
                riverRaiders_Timer++;
            }
            break;
        case 5:
            if (riverRaiders_DriverCoins + riverRaiders_RiderCoins == 0) {
                if (riverRaiders_Timer == 144) {
                    HuAudSeqPlay(0x6C);
                }
            } else if (riverRaiders_DriverCoins == 0 || riverRaiders_RiderCoins == 0) {
                if (riverRaiders_Timer == 98) {
                    HuAudSeqPlay(0x65);
                }
            } else {
                if (riverRaiders_Timer == 125) {
                    HuAudSeqPlay(0x66);
                }
            }
            if (riverRaiders_Timer > 0) {
                riverRaiders_Timer--;
            } else {
                riverRaiders_SetPhase(10);
                riverRaiders_Timer = 0;
            }
            break;
        case 10:
            if (riverRaiders_Timer == 0) {
                WipeCreateOut(0, 20);
                obj->func = riverRaiders_WaitFadeOut;
                riverRaiders_Timer++;
            }
            break;
    }
}

// Resets the game state and creates all objects.
void riverRaiders_InitGame(omObjData *obj) {
    u8 i;
    u8 j;

    riverRaiders_Timer = 0;
    riverRaiders_Phase = 0;
    riverRaiders_DriverSignal = 50;
    riverRaiders_DriverCoins = 0;
    riverRaiders_RiderCoins = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            riverRaiders_RopeRanges[i][j] = 0.0f;
        }
    }
    for (i = 0; i < 2; i++) {
        riverRaiders_TakenLanes[i] = 5;
    }
    riverRaiders_TakenLaneCount = 0;
    riverRaiders_CoinCount = 0;
    riverRaiders_BigPickupCount = 0;
    riverRaiders_ObstacleCount = 0;
    riverRaiders_BreakMotionLength = 0;
    for (i = 0; i < 5; i++) {
        riverRaiders_TurnAngles[i] = 0.0f;
    }
    if (rand8() & 1) {
        riverRaiders_DriftDir = 1;
    } else {
        riverRaiders_DriftDir = -1;
    }
    riverRaiders_HopDelay = 0;
    if (!(rand8() & 1)) {
        riverRaiders_BigPickupSide = 0;
    } else {
        riverRaiders_BigPickupSide = 1;
    }
    riverRaiders_RiverSeHandle = -1;
    riverRaiders_EngineSeHandle = -1;
    riverRaiders_InitCameraViews();
    riverRaiders_CreateRiver();
    riverRaiders_CreateWater();
    riverRaiders_CreateDriver();
    riverRaiders_CreateRiders();
    riverRaiders_CreateItems();
    riverRaiders_CreateRopes();
    riverRaiders_CreateScoreDisplay();
    riverRaiders_PickupEffect = HuParticleBurstCreate(0x2A9, 10);
    WipeCreateIn(0xFF, 16);
    obj->func = riverRaiders_UpdateJudge;
}

// Does nothing and is not called.
void riverRaiders_UnusedStub(void) {
}

// Sets up the view.
void riverRaiders_CreateViews(void) {
    omObjData *obj;
    s32 i;

    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 1;
    omSetStatBit(obj, 0xA0);
    omCameraInit(1);
    omCameraViewAddMulti(1);
    for (i = 0; i < 1; i++) {
        ScissorSet(i, riverRaiders_Views[i].scissor[0], riverRaiders_Views[i].scissor[1], riverRaiders_Views[i].scissor[2], riverRaiders_Views[i].scissor[3]);
        ViewportSet(i, riverRaiders_Views[i].viewport[0], riverRaiders_Views[i].viewport[1], riverRaiders_Views[i].viewport[2], riverRaiders_Views[i].viewport[3], riverRaiders_Views[i].viewport[4], riverRaiders_Views[i].viewport[5]);
        Hu3DCamSetPerspective(i, riverRaiders_Views[i].fov, 80.0f, 8000.0f);
    }
}

// Sets up the object manager, lights and view.
void riverRaiders_Start(void) {
    Hu3DAnimInit(50);
    HmfSprInit(100);
    omInitObjMan(100, 0);
    omSysObjInit();
    HmfLightMaxSet(2);
    HmfLightColorSet(0, 0x40, 0x40, 0x40);
    HmfLightDirSet(0, 0.0f, 0.0f, 100.0f);
    HmfLightColorSet(1, 0x40, 0x40, 0x40);
    HmfLightDirSet(1, 0.0f, 0.0f, 100.0f);
    HmfLightColorSet(2, 0x40, 0x40, 0x40);
    HmfLightDirSet(2, 0.0f, 0.0f, 100.0f);
    riverRaiders_CreateViews();
    MgItemNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    GMesPreload(riverRaiders_SharedFileList, 0);
    GMesPreload(riverRaiders_SharedFileList, 1);
    omAddObj(1000, 0, 0, -1, riverRaiders_InitGame);
    omAddObj(1000, 0, 0, -1, riverRaiders_WatchPracticeEnd);
    riverRaiders_ClearSlots();
}

const s16 riverRaiders_SharedFileList[] = { -32160, -32159, -32158, 0, 0, 0, 0, 0, 0, 0 };
