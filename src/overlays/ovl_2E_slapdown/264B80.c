#include "common.h"
#include "slapdown.h"

extern s32 slapdown_CharVoice[];
extern f32 slapdown_PlayerFacing[];
extern f32 slapdown_SlapperFacing[];
extern SlapdownStep slapdown_ThrowStep[];
extern SlapdownStep slapdown_ThrowStep5[];
extern s16 slapdown_SlapPending;
extern s16 slapdown_ThrowSound[];
extern s16 slapdown_CardMatches;
extern s16 slapdown_AllSettled;
extern s16 slapdown_Timer;
extern s16 slapdown_SlapCount;
extern s16 slapdown_MissCount;
void slapdown_ComPress(omObjData *obj);

extern u8 slapdown_State;
extern s16 slapdown_ScreenAnim2;
extern void *slapdown_ScreenData2;

void slapdown_Setup(void);

void slapdown_PlayerFaceFree(void);
void slapdown_ScreenFree(void);
void slapdown_CardFree(void);

extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];

void slapdown_ExitWait(omObjData *obj);

extern SlapdownEntry slapdown_Entry[50];

void slapdown_BgCreate(omObjData *);

void slapdown_ScreenCreate(omObjData *);

extern void *slapdown_ScreenData[5];
extern s16 slapdown_ScreenAnim;

extern const char slapdown_DebugName[];

extern s16 slapdown_BgFile;
extern u16 slapdown_BgSprite;
extern f32 slapdown_BgX;
extern f32 slapdown_BgY;
void espAttrSet(u16, s32);

extern void *slapdown_PlayerFaceData[];
extern s16 slapdown_PlayerFaceAnim[];
void HmfAnimKill(s16);

extern void *slapdown_CardData[];
extern s16 slapdown_CardAnim[];

void slapdown_PlaceBoardCreate(omObjData *);
extern SlapdownPlaceBoard slapdown_PlaceBoard[];

f32 slapdown_AngleAdd(f32, f32);

extern s32 slapdown_CameraDone;

void slapdown_PlayersAdd(void);
void slapdown_CardsAdd(void);
void slapdown_StateUpdate(omObjData *);
extern s16 slapdown_SlapPending;
extern s16 slapdown_SpinSound;
extern s16 slapdown_CardMatches;
extern s16 slapdown_AllSettled;
extern s16 slapdown_Unused6C;
extern s16 slapdown_Unused70;
extern s16 slapdown_Picture;
extern s16 slapdown_Timer;
extern s16 slapdown_SpinSoundState;
extern s16 slapdown_SlapCount;
extern s16 slapdown_CardPicked;
extern s16 slapdown_MissCount;
extern s16 slapdown_ThrowSound[];
extern f32 slapdown_SpinAngle;
extern u8 slapdown_Signal;

void slapdown_ScreenUpdate(omObjData *);

extern s16 D_800EC1B8_minigame;
extern u16 D_800EC280_minigame;
extern s16 D_800EBE28_minigame;
void slapdown_ViewCreate(void);
extern const s16 slapdown_PreloadCharFile[];

extern MgCamDef slapdown_ViewTbl[];

extern f32 slapdown_CardX[];
extern f32 slapdown_CardZ[];
void slapdown_CardUpdate(omObjData *);

void espScaleSet(u16, f32, f32);

void slapdown_PlaceCalc(void);
void slapdown_PlaceSet(void);
extern SlapdownCard slapdown_Card[];

extern SlapdownStep slapdown_BoardPos[];
extern SlapdownStep slapdown_PlacePos[];
extern s32 slapdown_PlaceSpriteFile[];
void espZRotSet(u16, f32);
void slapdown_PlaceBoardUpdate(omObjData *);

extern s32 D_800A178C_main[][6];
extern f32 slapdown_PlayerX[];
extern f32 slapdown_PlayerZ[];
extern f32 slapdown_PlayerX5[];
extern f32 slapdown_PlayerZ5[];
extern f32 slapdown_ButtonX[];
extern f32 slapdown_ButtonZ[];
extern s32 slapdown_PlayerFaceFile[][2];
extern SlapdownPlayer slapdown_Player[];

extern SlapdownPlayer slapdown_Player[];

extern SlapdownCard slapdown_Card[];

// Set up the overlay.
void slapdown_Init(void) {
    slapdown_Setup();
}

// Add to an angle and keep it in 0 to 360 degrees.
f32 slapdown_AngleAdd(f32 angle, f32 delta) {
    angle += delta;
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Random number from 0 to the limit minus 1.
s32 slapdown_Random(s32 max) {
    return ((u32)((rand8() & 0xFF) * max) >> 8) & 0xFF;
}

// Clear the object table.
void slapdown_EntryInit(void) {
    SlapdownEntry *work;
    u32 i;

    for (i = 0, work = slapdown_Entry; i < 50; i++, work++) {
        work->obj = NULL;
        work->unk_04 = 0;
        work->unk_06 = 0;
        work->unk_08 = 0;
        work->unk_0A = 0;
        work->unk_0C = 0;
        work->unk_0E = 0;
        work->unk_10 = 0;
        work->unk_12 = 0;
        work->unk_14 = 0;
        work->unk_16 = 0;
        work->unk_18 = 0;
        work->unk_1C = 0;
        work->unk_20 = 0;
        work->unk_24 = 0;
        work->unk_28 = 0;
        work->unk_2C = 0;
        work->unk_30 = 0;
        work->unk_34 = 0;
        work->unk_38 = 0;
        work->unk_3C = 0;
        work->unk_40 = -1;
        work->unk_42 = -1;
        work->unk_44.x = work->unk_44.y = work->unk_44.z = 0.0f;
        work->unk_50.x = work->unk_50.y = work->unk_50.z = 0.0f;
        work->unk_5C.x = work->unk_5C.y = work->unk_5C.z = 0.0f;
        work->unk_68 = 0.0f;
        work->unk_6C = 0.0f;
        work->unk_70 = 0.0f;
        work->unk_74 = 0.0f;
        work->unk_78.x = work->unk_78.y = work->unk_78.z = 0.0f;
    }
}

// Clear a player's pad input.
void slapdown_PadClear(s32 playerNo) {
    D_800CDA7C_main[GwPlayer[playerNo].pad] = 0;
    D_800D5558_main[GwPlayer[playerNo].pad] = 0;
    D_800CBB6E_main[GwPlayer[playerNo].pad] = 0;
    D_800D20A1_main[GwPlayer[playerNo].pad] = 0;
}

// Print the zoom and angle between two points (debug).
void slapdown_CameraPrint(f32 x0, f32 z0, f32 x1, f32 z1) {
    f32 zoom;
    f32 rot;
    f32 dx;
    f32 dz;

    dx = fabs(x0 - x1) * 5.0;
    dz = fabs(z0 - z1) * 5.0;
    zoom = sqrtf(dx * dx + dz * dz);
    rot = slapdown_AngleAdd(atan2df(dx, dz), 0.0f);
    osSyncPrintf("Zoom = %f\n", zoom);
    osSyncPrintf("Rot  = %f\n", 360.0f - rot);
}

// Move the camera with a controller and print its values (debug).
void slapdown_CameraDebug(s32 padNo) {
    s16 pad = padNo;
    s16 i;

    if ((u16)padNo >= 4) {
        osSyncPrintf("\n ConNo False! \n");
        return;
    }
    if (D_800CDA7C_main[pad] & 0x400) {
        for (i = 0; i < 1; i++) {
            CRotM[i].x = slapdown_AngleAdd(CRotM[i].x, 1.0f);
        }
    }
    if (D_800CDA7C_main[pad] & 0x800) {
        for (i = 0; i < 1; i++) {
            CRotM[i].x = slapdown_AngleAdd(CRotM[i].x, -1.0f);
        }
    }
    if (D_800CDA7C_main[pad] & 0x200) {
        for (i = 0; i < 1; i++) {
            CRotM[i].y = slapdown_AngleAdd(CRotM[i].y, 1.0f);
        }
    }
    if (D_800CDA7C_main[pad] & 0x100) {
        for (i = 0; i < 1; i++) {
            CRotM[i].y = slapdown_AngleAdd(CRotM[i].y, -1.0f);
        }
    }
    if ((u16)D_800CDA7C_main[pad] & 0x8000) {
        for (i = 0; i < 1; i++) {
            CZoomM[i] += 10.0f;
        }
    }
    if (D_800CDA7C_main[pad] & 0x4000) {
        for (i = 0; i < 1; i++) {
            CZoomM[i] -= 10.0f;
        }
    }
    if (D_800CDA7C_main[pad] & 2) {
        for (i = 0; i < 1; i++) {
            CenterM[i].x -= 10.0f;
        }
    }
    if (D_800CDA7C_main[pad] & 1) {
        for (i = 0; i < 1; i++) {
            CenterM[i].x += 10.0f;
        }
    }
    if (D_800CDA7C_main[pad] & 8) {
        for (i = 0; i < 1; i++) {
            CenterM[i].y += 10.0f;
        }
    }
    if (D_800CDA7C_main[pad] & 4) {
        for (i = 0; i < 1; i++) {
            CenterM[i].y -= 10.0f;
        }
    }
    if (D_800CDA7C_main[pad] & 0x2000) {
        osSyncPrintf("\n");
        for (i = 0; i < 1; i++) {
            osSyncPrintf("CameraNo / %d   Zoom / %f\n", i, CZoomM[i]);
            osSyncPrintf("Rot:   X / %f   Y / %f   Z / %f\n", CRotM[i].x, CRotM[i].y, CRotM[i].z);
            osSyncPrintf("Center:   X / %f   Y / %f   Z / %f\n", CenterM[i].x, CenterM[i].y, CenterM[i].z);
        }
    }
}

// Change the flow state.
void slapdown_StateSet(u8 state) {
    slapdown_State = state;
}

// Play part of a motion if it is not already playing.
void slapdown_MotionSetRange(omObjData *obj, s16 motion, s16 start, s16 end, s16 attr, s16 *current) {
    if (*current != motion) {
        Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[motion]].unk02, start, end, attr);
        *current = motion;
    }
}

// Start a motion if it is not already playing.
void slapdown_MotionSet(omObjData *obj, s16 motion, s16 attr, s16 flag, s16 *current) {
    if (*current != motion) {
        Hu3DMotionCopy(obj->model[0], obj->motion[motion]);
        Hu3DMotionAttrChange(obj->model[0], attr, flag);
        *current = motion;
    }
}

// Work out a step per frame from one point toward another.
void slapdown_StepCalc(f32 x, f32 z, f32 goalX, f32 goalZ, f32 *outX, f32 *outZ, f32 speed) {
    f32 dx = goalX - x;
    f32 dz = goalZ - z;
    f32 absX;
    f32 absZ;
    f32 n;
    f32 d;
    f32 m;

    // does nothing, but this test of both values is needed to match
    if (dx == 0.0f && dz == 0.0f) {
    }
    absX = fabsf(dx);
    absZ = fabsf(dz);
    if (absX >= absZ) {
        if (dx >= 0.0f) {
            *outX = -speed;
        } else {
            *outX = speed;
        }
        n = dz;
        d = speed;
        m = absX;
        if (d == 0.0f) {
            d = 1.0f;
        }
        d = m / d;
        if (d == 0.0f) {
            d = 1.0f;
        }
        *outZ = -(n / d);
    } else {
        if (dz >= 0.0f) {
            *outZ = -speed;
        } else {
            *outZ = speed;
        }
        n = dx;
        d = speed;
        m = absZ;
        if (d == 0.0f) {
            d = 1.0f;
        }
        d = m / d;
        if (d == 0.0f) {
            d = 1.0f;
        }
        *outX = -(n / d);
    }
}

// Turn an angle toward a target the short way.
f32 slapdown_AngleApproach(f32 cur, f32 target, f32 step) {
    f32 diff = target - cur;
    f32 delta;

    if (diff < 0.0f) {
        diff = -diff;
    }
    if (diff < step) {
        return target;
    }
    if (cur < target) {
        if (diff > 180.0f) {
            cur = slapdown_AngleAdd(cur, -step);
        } else {
            cur = slapdown_AngleAdd(cur, step);
        }
    } else if (target < cur) {
        if (diff > 180.0f) {
            delta = step;
        } else {
            delta = -step;
        }
        cur = slapdown_AngleAdd(cur, delta);
    }
    return cur;
}

// Do nothing.
void slapdown_BgUpdate(void) {
}

// Create the background picture.
void slapdown_BgCreate(omObjData *obj) {
    slapdown_BgFile = espFileLoad(0x4F0000);
    slapdown_BgSprite = InitEspriteSlot(slapdown_BgFile, 0, 0);
    espAttrSet(slapdown_BgSprite, 0x4000);
    slapdown_BgX = 160.0f;
    slapdown_BgY = 120.0f;
    espPosSet(slapdown_BgSprite, 160, 120);
    obj->func = slapdown_BgUpdate;
}

// Add the background object.
void slapdown_BgAdd(void) {
    omObjData *obj = omAddObj(50, 1, 0, -1, slapdown_BgCreate);

    obj->work[0] = 0;
    slapdown_Entry[0].obj = obj;
}

// Free the players' face pictures.
void slapdown_PlayerFaceFree(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        DataClose(slapdown_PlayerFaceData[i]);
    }
    for (i = 0; i < 4; i++) {
        HmfAnimKill(slapdown_PlayerFaceAnim[i]);
    }
}

typedef struct SlapdownCpuRate {
    /* 0x00 */ s16 rightCardOdds;
    /* 0x02 */ s16 otherOdds;
} SlapdownCpuRate;
extern SlapdownCpuRate slapdown_ComRate[];

// Computer player, while a card is shown: with a matching card up and under 50 frames left, press
// with a 1 in rightCardOdds chance each frame (always in the last two frames). Otherwise press with
// a 1 in otherOdds chance, which may be a wrong press.
void slapdown_ComPress(omObjData *obj) {
    if (slapdown_CardMatches == 1 && slapdown_Timer < 50) {
        if ((rand8() + rand8()) % slapdown_ComRate[GwPlayer[obj->work[0]].cpu_difficulty].rightCardOdds == 0 || slapdown_Timer < 2) {
            D_800D5558_main[obj->work[3]] |= 0x8000;
        }
    } else {
        if ((rand8() + rand8()) % slapdown_ComRate[GwPlayer[obj->work[0]].cpu_difficulty].otherOdds == 0) {
            D_800D5558_main[obj->work[3]] |= 0x8000;
        }
    }
}

// Per-frame player update: read slaps, then play the result.
void slapdown_PlayerUpdate(omObjData *obj) {
    SlapdownPlayer *players[4];
    omObjData *objs[4];
    SlapdownPlayer *player;
    s16 i;
    s16 j;
    s16 highest;
    s16 moving;
    s16 any;

    player = (SlapdownPlayer *)&slapdown_Entry[obj->work[0] + 11];
    for (i = 0; i < 4; i++) {
        players[i] = (SlapdownPlayer *)&slapdown_Entry[i + 11];
        objs[i] = players[i]->obj;
    }
    switch (slapdown_State) {
        case 3:
        case 4:
        case 5:
            if (GwPlayer[obj->work[0]].stat & 1) {
                slapdown_PadClear(obj->work[0]);
                if (slapdown_State == 5) {
                    slapdown_ComPress(obj);
                }
            }
            if (obj->work[0] == 3) {
                if (slapdown_Timer > 0) {
                    for (i = 0; i < 4; i++) {
                        if (*(s32 *)&players[i]->motion == 0) {
                            if (D_800D5558_main[objs[i]->work[3]] & 0x8000) {
                                players[i]->press = 1;
                            }
                        }
                    }
                }
                any = 0;
                for (i = 0; i < 4; i++) {
                    if ((players[i]->press != 0) & (players[i]->press < 99)) {
                        any = 1;
                    }
                }
                if (any == 1) {
                    highest = 1;
                    for (i = 0; i < 4; i++) {
                        if (highest < players[i]->press && players[i]->press < 99) {
                            highest = players[i]->press;
                        }
                    }
                    if (slapdown_Timer % 3 == 0) {
                        j = rand8() % 4;
                        while (1) {
                            if (players[j]->press == highest) {
                                HuAudFXPlayPlayerChecked(0x47B, objs[j]->work[0]);
                                slapdown_MotionSet(objs[j], 2, 2, 0, &players[j]->motion);
                                Hu3DMotionSpeedSet(objs[j]->model[4], 1.0f);
                                players[j]->press = 99;
                                players[j]->slapOrder = slapdown_SlapCount;
                                slapdown_SlapCount++;
                                if (slapdown_CardMatches == 1) {
                                    players[j]->pressTime = slapdown_Timer;
                                } else {
                                    players[j]->pressTime = -1;
                                    slapdown_MissCount++;
                                }
                                break;
                            }
                            j++;
                            if (j >= 4) {
                                j = 0;
                            }
                        }
                        for (i = 0; i < 4; i++) {
                            if (j != i) {
                                if ((players[i]->press != 0) & (players[i]->press < 99)) {
                                    players[i]->press++;
                                }
                            }
                        }
                    }
                }
                for (i = 0; i < 4; i++) {
                    if (players[i]->motion == 2 && HmfModelData[objs[i]->model[0]].unk40 >= 10.0f) {
                        Hu3DMotionTimeSet(objs[i]->model[0], 9.0f);
                        Hu3DMotionSpeedSet(objs[i]->model[0], 0.0f);
                        if (players[i]->slapStep == 0) {
                            players[i]->slapStep = 1;
                        }
                    }
                }
                slapdown_SlapPending = 0;
                for (i = 0; i < 4; i++) {
                    if ((players[i]->press != 0) & (players[i]->press != 100)) {
                        slapdown_SlapPending = 1;
                    }
                }
            }
            switch (player->slapStep) {
                case 0:
                    player->slapperAngle = 0.0f;
                    break;
                case 1:
                    player->slapperAngle = slapdown_AngleAdd(player->slapperAngle, 20.0f);
                    switch (player->slapOrder) {
                        case 0:
                            if (player->slapperAngle >= 93.0f) {
                                player->slapperAngle = 93.0f;
                                player->slapStep = 50;
                                Hu3DMotionTimeSet(obj->model[2], 8.0f);
                                Hu3DMotionSpeedSet(obj->model[2], 1.0f);
                                HuAudFXPlayPlayerChecked(0x47C, obj->work[0]);
                            }
                            break;
                        case 1:
                            if (player->slapperAngle >= 91.0f) {
                                player->slapperAngle = 91.0f;
                                player->slapStep = 50;
                                Hu3DMotionTimeSet(obj->model[2], 8.0f);
                                Hu3DMotionSpeedSet(obj->model[2], 1.0f);
                                HuAudFXPlayPlayerChecked(0x47C, obj->work[0]);
                            }
                            break;
                        case 2:
                            if (player->slapperAngle >= 89.0f) {
                                player->slapperAngle = 89.0f;
                                player->slapStep = 50;
                                Hu3DMotionTimeSet(obj->model[2], 8.0f);
                                Hu3DMotionSpeedSet(obj->model[2], 1.0f);
                                HuAudFXPlayPlayerChecked(0x47C, obj->work[0]);
                            }
                            break;
                        case 3:
                            if (player->slapperAngle >= 87.0f) {
                                player->slapperAngle = 87.0f;
                                player->slapStep = 50;
                                Hu3DMotionTimeSet(obj->model[2], 8.0f);
                                Hu3DMotionSpeedSet(obj->model[2], 1.0f);
                                HuAudFXPlayPlayerChecked(0x47C, obj->work[0]);
                            }
                            break;
                    }
                    break;
                case 50:
                    if (slapdown_Timer < -29) {
                        if (slapdown_CardMatches != 1) {
                            player->slapStep = 99;
                        } else {
                            player->slapStep = 100;
                        }
                    }
                    break;
                case 99:
                    if (player->slapperAngle <= 15.0f || player->slapperAngle >= 345.0f) {
                        player->slapperAngle = 0.0f;
                        player->slapStep = 100;
                    } else {
                        player->slapperAngle = slapdown_AngleAdd(player->slapperAngle, -15.0f);
                    }
                    break;
                case 100:
                    player->press = 100;
                    if (player->pressTime == -1) {
                        switch (player->turnStep) {
                            case 0:
                                if (slapdown_ThrowSound[obj->work[0]] == -1) {
                                    slapdown_ThrowSound[obj->work[0]] = HuAudFXPlayPlayerChecked(0x47E, obj->work[0]);
                                    CharFXPlayPlayer(0x286, obj->work[0]);
                                }
                                obj->rot.y = slapdown_AngleAdd(obj->rot.y, 20.0f);
                                if (GwPlayer[obj->work[0]].chr != 5) {
                                    obj->trans.x += slapdown_ThrowStep[obj->work[1]].x;
                                    obj->trans.z += slapdown_ThrowStep[obj->work[1]].z;
                                } else {
                                    obj->trans.x += slapdown_ThrowStep5[obj->work[1]].x;
                                    obj->trans.z += slapdown_ThrowStep5[obj->work[1]].z;
                                }
                                slapdown_MotionSetRange(obj, 3, 0, 5, 2, &player->motion);
                                Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                                if ((s16)obj->rot.y == slapdown_PlayerFacing[obj->work[1]]) {
                                    player->turnStep = 1;
                                    obj->rot.y = slapdown_PlayerFacing[obj->work[1]];
                                }
                                break;
                            case 1:
                                slapdown_MotionSetRange(obj, 3, 0, 5, 1, &player->motion);
                                break;
                        }
                    }
                    break;
            }
            break;
        case 6:
            if (player->pressTime == -1) {
                switch (player->turnStep) {
                    case 0:
                        if (slapdown_ThrowSound[obj->work[0]] == -1) {
                            slapdown_ThrowSound[obj->work[0]] = HuAudFXPlayPlayerChecked(0x47E, obj->work[0]);
                            CharFXPlayPlayer(0x286, obj->work[0]);
                        }
                        obj->rot.y = slapdown_AngleAdd(obj->rot.y, 20.0f);
                        if (GwPlayer[obj->work[0]].chr != 5) {
                            obj->trans.x += slapdown_ThrowStep[obj->work[1]].x;
                            obj->trans.z += slapdown_ThrowStep[obj->work[1]].z;
                        } else {
                            obj->trans.x += slapdown_ThrowStep5[obj->work[1]].x;
                            obj->trans.z += slapdown_ThrowStep5[obj->work[1]].z;
                        }
                        slapdown_MotionSetRange(obj, 3, 0, 5, 2, &player->motion);
                        Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                        if ((s16)obj->rot.y == slapdown_PlayerFacing[obj->work[1]]) {
                            player->turnStep = 1;
                            obj->rot.y = slapdown_PlayerFacing[obj->work[1]];
                        }
                        break;
                    case 1:
                        slapdown_MotionSetRange(obj, 3, 0, 5, 1, &player->motion);
                        break;
                }
            }
            break;
        case 7:
        case 8:
            if (player->place == 0) {
                switch (player->turnStep) {
                    case 0:
                        obj->rot.y = slapdown_AngleAdd(obj->rot.y, 20.0f);
                        if (GwPlayer[obj->work[0]].chr != 5) {
                            obj->trans.x += slapdown_ThrowStep[obj->work[1]].x;
                            obj->trans.z += slapdown_ThrowStep[obj->work[1]].z;
                        } else {
                            obj->trans.x += slapdown_ThrowStep5[obj->work[1]].x;
                            obj->trans.z += slapdown_ThrowStep5[obj->work[1]].z;
                        }
                        slapdown_MotionSetRange(obj, 1, 0, 3, 2, &player->motion);
                        Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                        if ((s16)obj->rot.y == slapdown_PlayerFacing[obj->work[1]]) {
                            player->turnStep = 1;
                            obj->rot.y = slapdown_PlayerFacing[obj->work[1]];
                        }
                        break;
                    case 1:
                        if (slapdown_State == 8 && slapdown_Timer >= 0) {
                            slapdown_MotionSetRange(obj, 4, 0, 5, 0, &player->motion);
                            CharVoicePlay((slapdown_CharVoice[GwPlayer[obj->work[0]].chr] << 16) | 0x30);
                            player->turnStep = 2;
                        } else {
                            slapdown_MotionSetRange(obj, 0, 0, 5, 1, &player->motion);
                        }
                        break;
                    case 2:
                        break;
                }
            } else {
                switch (player->turnStep) {
                    case 0:
                        obj->rot.y = slapdown_AngleAdd(obj->rot.y, 20.0f);
                        if (GwPlayer[obj->work[0]].chr != 5) {
                            obj->trans.x += slapdown_ThrowStep[obj->work[1]].x;
                            obj->trans.z += slapdown_ThrowStep[obj->work[1]].z;
                        } else {
                            obj->trans.x += slapdown_ThrowStep5[obj->work[1]].x;
                            obj->trans.z += slapdown_ThrowStep5[obj->work[1]].z;
                        }
                        slapdown_MotionSetRange(obj, 3, 0, 3, 2, &player->motion);
                        Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                        if ((s16)obj->rot.y == slapdown_PlayerFacing[obj->work[1]]) {
                            player->turnStep = 1;
                            obj->rot.y = slapdown_PlayerFacing[obj->work[1]];
                        }
                        break;
                    case 1:
                        if (slapdown_State == 8 && slapdown_AllSettled != 0 && slapdown_Timer >= 0) {
                            slapdown_MotionSetRange(obj, 5, 0, 5, 0, &player->motion);
                            if (slapdown_ThrowSound[obj->work[0]] != -1) {
                                HuAudFXStop(slapdown_ThrowSound[obj->work[0]]);
                            }
                            player->turnStep = 2;
                        } else {
                            slapdown_MotionSetRange(obj, 3, 0, 5, 1, &player->motion);
                        }
                        break;
                    case 2:
                        break;
                }
            }
            if (obj->work[0] == 3 && slapdown_AllSettled == 0) {
                moving = 0;
                for (i = 0; i < 4; i++) {
                    if (players[i]->place != 0) {
                        if (players[i]->motion != 3 || (s16)objs[i]->rot.y != slapdown_PlayerFacing[objs[i]->work[1]]) {
                            moving = 1;
                        }
                    }
                }
                if (moving == 0) {
                    slapdown_AllSettled = 1;
                }
            }
            break;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[2], player->slapperAngle, slapdown_SlapperFacing[obj->work[1]], 0.0f);
}

// Load one player's character, slapper and button.
void slapdown_PlayerCreate(omObjData *obj) {
    SlapdownPlayer *player = &slapdown_Player[obj->work[0]];
    s8 chr = GwPlayer[obj->work[0]].chr;

    obj->model[0] = ModelRead3(D_800A178C_main[chr][0] | D_800A178C_main[chr][3], 0x2A9);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 0x14));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 8));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x30));
    if (chr != 3) {
        MotionRead(obj, 5, HuCharDataIdGet(chr, 0x38));
    } else {
        MotionRead(obj, 5, HuCharDataIdGet(chr, 0x3A));
    }
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    player->motion = 0;
    if (chr != 5) {
        obj->trans.x = slapdown_PlayerX[obj->work[1]];
        obj->trans.y = 75.0f;
        obj->trans.z = slapdown_PlayerZ[obj->work[1]];
    } else {
        obj->trans.x = slapdown_PlayerX5[obj->work[1]];
        obj->trans.y = 75.0f;
        obj->trans.z = slapdown_PlayerZ5[obj->work[1]];
    }
    obj->rot.x = 0.0f;
    obj->rot.y = slapdown_PlayerFacing[obj->work[1]];
    obj->rot.z = 0.0f;
    obj->model[1] = ModelRead(0, 0x14C9);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    obj->model[2] = ModelRead3(0x4F0018, 0x2A9);
    slapdown_PlayerFaceData[obj->work[1]] = DataRead(slapdown_PlayerFaceFile[obj->work[1]][0]);
    slapdown_PlayerFaceAnim[obj->work[1]] = HmfAnimCreate(HmfModelData[obj->model[2]].hmf, slapdown_PlayerFaceData[obj->work[1]], 0, "s246_07_DEF");
    Hu3DModelRemakeStatic(obj->model[2]);
    Hu3DModelDynamicFree(obj->model[2]);
    Hu3DMotionTimeSet(obj->model[2], 0.0f);
    Hu3DMotionSpeedSet(obj->model[2], 0.0f);
    switch (obj->work[1]) {
        case 0:
            Hu3DModelPosSet(obj->model[2], -285.0f, 100.0f, -285.0f);
            break;
        case 1:
            Hu3DModelPosSet(obj->model[2], 285.0f, 100.0f, -285.0f);
            break;
        case 2:
            Hu3DModelPosSet(obj->model[2], 285.0f, 100.0f, 285.0f);
            break;
        case 3:
            Hu3DModelPosSet(obj->model[2], -285.0f, 100.0f, 285.0f);
            break;
    }
    Hu3DModelRotSet(obj->model[2], 0.0f, slapdown_SlapperFacing[obj->work[1]], 0.0f);
    obj->model[3] = ModelRead3(0x4F0017, 0x2A9);
    Hu3DModelPosSet(obj->model[3], slapdown_ButtonX[obj->work[1]], 0.0f, slapdown_ButtonZ[obj->work[1]]);
    Hu3DModelRotSet(obj->model[3], 0.0f, slapdown_PlayerFacing[obj->work[1]], 0.0f);
    obj->model[4] = ModelRead3(0x4F001A, 0x2A9);
    Hu3DModelPosSet(obj->model[4], slapdown_ButtonX[obj->work[1]], 0.0f, slapdown_ButtonZ[obj->work[1]]);
    Hu3DModelRotSet(obj->model[4], 0.0f, slapdown_PlayerFacing[obj->work[1]], 0.0f);
    Hu3DMotionTimeSet(obj->model[4], 0.0f);
    Hu3DMotionSpeedSet(obj->model[4], 0.0f);
    player->pressTime = -2;
    obj->func = slapdown_PlayerUpdate;
}

extern SlapdownPlayer slapdown_Player[];
void slapdown_PlayerCreate(omObjData *);

// Add the four players in random corners.
void slapdown_PlayersAdd(void) {
    s16 order[4];
    omObjData *obj;
    SlapdownPlayer *entry;
    s32 player;
    s16 i;
    s16 j;
    s16 k;

    for (i = 0; i < 4; i++) {
        order[i] = i;
    }
    for (i = 0; i < 4; i++) {
        switch (i) {
            case 0:
                player = 0;
                break;
            case 1:
                player = 1;
                break;
            case 2:
                player = 2;
                break;
            case 3:
                player = 3;
                break;
            default:
                player = 0;
                break;
        }
        entry = &slapdown_Player[i];
        obj = omAddObj(250, 10, 60, -1, slapdown_PlayerCreate);
        obj->work[0] = (u16)player;
        obj->work[3] = GwPlayer[(u16)player].pad;
        entry->obj = obj;
        k = rand8() % (4 - i);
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

// Show a picture on the screen.
void slapdown_ScreenFaceSet(omObjData *obj, s16 index) {
    HmfAnimKill(slapdown_ScreenAnim);
    slapdown_ScreenAnim = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, slapdown_ScreenData[index], 0, slapdown_DebugName);
}

// Free the screen's pictures.
void slapdown_ScreenFree(void) {
    s16 i;

    for (i = 0; i < 5; i++) {
        DataClose(slapdown_ScreenData[i]);
    }
    HmfAnimKill(slapdown_ScreenAnim);
}

// Free more screen pictures.
void slapdown_ScreenFree2(void) {
    DataClose(slapdown_ScreenData2);
    HmfAnimKill(slapdown_ScreenAnim2);
}

const char slapdown_DebugName[] = "s246_01_DEF";

typedef struct SlapdownScreen {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 timer;
    /* 0x06 */ s16 soundStep;
} SlapdownScreen;
extern SlapdownScreen slapdown_Screen;

// Cycle the pictures, then settle on the picked one.
void slapdown_ScreenUpdate(omObjData *obj) {
    SlapdownScreen *screen = &slapdown_Screen;

    switch (slapdown_State) {
        case 0:
            break;
        case 1:
            if (screen->timer < 60) {
                if (screen->soundStep == 0) {
                    HuAudFXPlay(0x479);
                    screen->soundStep = 1;
                }
                screen->timer++;
                slapdown_ScreenFaceSet(obj, screen->timer % 5);
            } else {
                if (screen->soundStep == 1) {
                    HuAudFXPlay(0x47F);
                    screen->soundStep = 2;
                }
                slapdown_ScreenFaceSet(obj, slapdown_Picture);
                slapdown_Signal = 1;
            }
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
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
            break;
    }
}

// Create the screen and pick the picture.
void slapdown_ScreenCreate(omObjData *obj) {
    obj->model[0] = ModelRead3(0x4F0019, 0x2A9);
    slapdown_ScreenData[0] = DataRead(0x4F0011);
    slapdown_ScreenData[1] = DataRead(0x4F0012);
    slapdown_ScreenData[2] = DataRead(0x4F0013);
    slapdown_ScreenData[3] = DataRead(0x4F0014);
    slapdown_ScreenData[4] = DataRead(0x4F0015);
    slapdown_ScreenAnim = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, slapdown_ScreenData[0], 0, "s246_19_DEF");
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    slapdown_Picture = rand8() % 5;
    obj->func = slapdown_ScreenUpdate;
}

// Add the screen object.
void slapdown_ScreenAdd(void) {
    omObjData *obj = omAddObj(150, 1, 0, -1, slapdown_ScreenCreate);

    obj->work[0] = 0;
    slapdown_Entry[1].obj = obj;
}

// Put a picture on a card.
void slapdown_CardFaceSet(omObjData *obj, s32 anim) {
    HmfAnimKill(slapdown_CardAnim[obj->work[0]]);
    slapdown_CardAnim[obj->work[0]] = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, slapdown_CardData[(s16)anim], 0, slapdown_DebugName);
}

// Free the card pictures.
void slapdown_CardFree(void) {
    s16 i;

    for (i = 0; i < 6; i++) {
        DataClose(slapdown_CardData[i]);
    }
    for (i = 0; i < 9; i++) {
        HmfAnimKill(slapdown_CardAnim[i]);
    }
}

// Spin the cards, stop one at a time and judge it.
void slapdown_CardUpdate(omObjData *obj) {
    SlapdownCard *cards[9];
    omObjData *objs[9];
    SlapdownCard *card = &slapdown_Card[obj->work[0]];
    s16 i;
    s16 j;

    for (i = 0; i < 9; i++) {
        cards[i] = &slapdown_Card[i];
        objs[i] = cards[i]->obj;
    }
    if (obj->work[0] == 0) {
        slapdown_SpinAngle = slapdown_AngleAdd(slapdown_SpinAngle, 25.0f);
    }
    switch (slapdown_State) {
        case 2:
            if (obj->work[0] == 8 && slapdown_CardPicked == 0) {
                slapdown_CardPicked = 1;
                j = rand8() % 9;
                if (cards[j]->picture == slapdown_Picture) {
                    j = rand8() % 9;
                    if (cards[j]->picture == slapdown_Picture) {
                        slapdown_CardMatches = 1;
                    } else {
                        slapdown_CardMatches = 0;
                    }
                } else {
                    slapdown_CardMatches = 0;
                }
                cards[j]->state = 1;
            }
            break;
        case 3:
            obj->rot.z = slapdown_SpinAngle;
            slapdown_SpinSoundState = 1;
            if (slapdown_Timer <= 60 && obj->work[0] == 8) {
                for (i = 0; i < 9; i++) {
                    if (cards[i]->state == 1) {
                        slapdown_Signal = 3;
                    }
                }
            }
            break;
        case 4:
            if (card->state == 1) {
                switch (card->stopStep) {
                    case 0:
                        obj->rot.z = slapdown_SpinAngle;
                        if (slapdown_SpinAngle >= 150.0f) {
                            if (slapdown_SpinAngle <= 180.0f) {
                                card->stopStep = 1;
                            }
                        }
                        break;
                    case 1:
                        obj->rot.z = slapdown_SpinAngle;
                        if (slapdown_SpinAngle >= 0.0f) {
                            if (slapdown_SpinAngle <= 30.0f) {
                                HuAudFXPlay(0x480);
                                slapdown_CardFaceSet(obj, card->picture);
                                obj->rot.z = 0.0f;
                                slapdown_Signal = 4;
                                card->stopStep = 0;
                            }
                        }
                        break;
                }
            } else {
                if (slapdown_SpinSoundState == 3) {
                    slapdown_SpinSoundState = 1;
                }
                obj->rot.z = slapdown_SpinAngle;
            }
            break;
        case 5:
            if (card->state == 1) {
                if (slapdown_Timer <= 0) {
                    obj->rot.z = 0.0f;
                    if (slapdown_SlapPending == 0) {
                        if (slapdown_CardMatches != 1) {
                            card->state = 99;
                            if (slapdown_MissCount < 3) {
                                slapdown_CardFaceSet(obj, 5);
                                slapdown_Signal = 5;
                            } else {
                                card->state = 100;
                                slapdown_Signal = 5;
                            }
                        } else {
                            card->state = 100;
                            slapdown_Signal = 5;
                        }
                    }
                }
            } else {
                if (slapdown_Timer <= 0) {
                    switch (card->stopStep) {
                        case 0:
                            obj->rot.z = slapdown_SpinAngle;
                            if (slapdown_SpinAngle >= 0.0f) {
                                if (slapdown_SpinAngle <= 30.0f) {
                                    card->stopStep = 1;
                                }
                            }
                            break;
                        case 1:
                            if (slapdown_SpinSoundState == 1) {
                                slapdown_SpinSoundState = 0;
                            }
                            obj->rot.z = 0.0f;
                            break;
                    }
                } else {
                    obj->rot.z = slapdown_SpinAngle;
                }
            }
            if (obj->work[0] == 8 && slapdown_Signal == 5 && slapdown_CardMatches != 1) {
                j = rand8() % 9;
                while (1) {
                    if (cards[j]->state == 0) {
                        break;
                    }
                    j++;
                    if (j >= 9) {
                        j = 0;
                    }
                }
                cards[j]->state = 1;
                for (i = 0; i < 9; i++) {
                    cards[i]->stopStep = 0;
                }
            }
            break;
        case 6:
        case 7:
            if (card->state == 100) {
                obj->rot.z = 0.0f;
            } else {
                switch (card->stopStep) {
                    case 0:
                        if (obj->rot.z >= 0.0f && obj->rot.z <= 30.0f) {
                            card->stopStep = 1;
                        } else {
                            obj->rot.z = slapdown_SpinAngle;
                        }
                        break;
                    case 1:
                        if (slapdown_SpinSoundState == 1) {
                            slapdown_SpinSoundState = 0;
                        }
                        obj->rot.z = 0.0f;
                        break;
                }
            }
            break;
    }
    if (obj->work[0] == 8) {
        switch (slapdown_SpinSoundState) {
            case 0:
                if (slapdown_SpinSound != -1) {
                    HuAudFXStop(slapdown_SpinSound);
                    slapdown_SpinSound = -1;
                    slapdown_SpinSoundState = 2;
                }
                break;
            case 1:
                if (slapdown_SpinSound == -1) {
                    slapdown_SpinSound = HuAudFXPlay(0x47A);
                }
                break;
            case 2:
                HuAudFXPlay(0x480);
                slapdown_SpinSoundState = 3;
                break;
        }
    }
}

extern SlapdownCard slapdown_Card[];

// Create one card; the last one loads all pictures.
void slapdown_CardCreate(omObjData *obj) {
    SlapdownCard *cards[9];
    omObjData *objs[9];
    s16 i;
    s16 n;

    for (i = 0; i < 9; i++) {
        cards[i] = &slapdown_Card[i];
        objs[i] = cards[i]->obj;
    }
    obj->model[0] = ModelRead3(0x4F0016, 0x2A9);
    obj->trans.x = slapdown_CardX[obj->work[1]];
    obj->trans.y = 35.7455f;
    obj->trans.z = slapdown_CardZ[obj->work[1]];
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    if (obj->work[0] == 8) {
        slapdown_CardData[0] = DataRead(0x4F0001);
        slapdown_CardData[1] = DataRead(0x4F0002);
        slapdown_CardData[2] = DataRead(0x4F0003);
        slapdown_CardData[3] = DataRead(0x4F0004);
        slapdown_CardData[4] = DataRead(0x4F0005);
        slapdown_CardData[5] = DataRead(0x4F0006);
        cards[0]->picture = slapdown_Picture;
        n = 1;
        for (i = 0; i < 5; i++) {
            if (i != slapdown_Picture) {
                cards[n]->picture = i;
                cards[n + 1]->picture = i;
                n += 2;
            }
        }
        for (i = 0; i < 9; i++) {
            slapdown_CardAnim[objs[i]->work[0]] = HmfAnimCreate(HmfModelData[objs[i]->model[0]].hmf, slapdown_CardData[5], 0, slapdown_DebugName);
            Hu3DModelRemakeStatic(objs[i]->model[0]);
            Hu3DModelDynamicFree(objs[i]->model[0]);
        }
    }
    obj->func = slapdown_CardUpdate;
}
void slapdown_CardCreate(omObjData *);

// Add the nine cards in random places.
void slapdown_CardsAdd(void) {
    s16 pool[9];
    SlapdownCard *card;
    omObjData *obj;
    s16 i;
    s16 j;
    s16 k;

    for (i = 0; i < 9; i++) {
        pool[i] = i;
    }
    for (i = 0; i < 9; i++) {
        card = &slapdown_Card[i];
        obj = omAddObj(200, 1, 0, -1, slapdown_CardCreate);
        obj->work[0] = i;
        card->obj = obj;
        k = rand8() % (9 - i);
        obj->work[1] = pool[k];
        pool[k] = -1;
        for (j = 1; j < (9 - i); j++) {
            if (pool[j - 1] == (-1)) {
                pool[j - 1] = pool[j];
                pool[j] = -1;
            }
        }
    }
}

// Show a corner's place when the game is over.
void slapdown_PlaceBoardUpdate(omObjData *obj) {
    SlapdownPlayer *players[4];
    omObjData *objs[4];
    SlapdownPlaceBoard *board = &slapdown_PlaceBoard[obj->work[0]];
    s16 i;

    for (i = 0; i < 4; i++) {
        players[i] = &slapdown_Player[i];
        objs[i] = players[i]->obj;
    }
    switch (slapdown_State) {
        case 7:
        case 8:
        case 9:
            switch (board->state) {
                case 0:
                    for (i = 0; i < 4; i++) {
                        if (objs[i]->work[1] == obj->work[0] && players[i]->pressTime != -1 && players[i]->pressTime != -2) {
                            espDispOn(board->boardSprite);
                            switch (players[i]->place) {
                                case 0:
                                    espDispOn(board->placeSprite0);
                                    break;
                                case 1:
                                    espDispOn(board->placeSprite1);
                                    break;
                                case 2:
                                    espDispOn(board->placeSprite2);
                                    break;
                                case 3:
                                    espDispOn(board->placeSprite3);
                                    break;
                            }
                            board->state = 1;
                        }
                    }
                    break;
                case 1:
                    if (board->scale < 1.0f) {
                        board->scale += 0.05f;
                    } else {
                        board->state = 2;
                    }
                    break;
                case 2:
                    break;
            }
            break;
    }
    espScaleSet(board->boardSprite, board->scale, board->scale);
    espScaleSet(board->placeSprite0, board->scale, board->scale);
    espScaleSet(board->placeSprite1, board->scale, board->scale);
    espScaleSet(board->placeSprite2, board->scale, board->scale);
    espScaleSet(board->placeSprite3, board->scale, board->scale);
}

// Create one corner's place display.
void slapdown_PlaceBoardCreate(omObjData *obj) {
    SlapdownPlaceBoard *board = &slapdown_PlaceBoard[obj->work[0]];
    s16 i;

    if ((obj->work[0] == 0) | (obj->work[0] == 3)) {
        board->file = espFileLoad(0x4F000C);
        board->boardSprite = InitEspriteSlot(board->file, 0, 0);
        if (obj->work[0] == 3) {
            espZRotSet(board->boardSprite, 180.0f);
        }
    } else {
        board->file = espFileLoad(0x4F000B);
        board->boardSprite = InitEspriteSlot(board->file, 0, 0);
        if (obj->work[0] == 2) {
            espZRotSet(board->boardSprite, 180.0f);
        }
    }
    espAttrSet(board->boardSprite, 0);
    espPosSet(board->boardSprite, slapdown_BoardPos[obj->work[0]].x, slapdown_BoardPos[obj->work[0]].z);
    espDispOff(board->boardSprite);
    espPriSet(board->boardSprite, 0xEEEE);
    for (i = 0; i < 4; i++) {
        board->file = espFileLoad(slapdown_PlaceSpriteFile[i]);
        switch (i) {
            case 0:
                board->placeSprite0 = InitEspriteSlot(board->file, 0, 0);
                espAttrSet(board->placeSprite0, 0);
                espPosSet(board->placeSprite0, slapdown_PlacePos[obj->work[0]].x, slapdown_PlacePos[obj->work[0]].z);
                espDispOff(board->placeSprite0);
                espPriSet(board->placeSprite0, 0xAAAA);
                break;
            case 1:
                board->placeSprite1 = InitEspriteSlot(board->file, 0, 0);
                espAttrSet(board->placeSprite1, 0);
                espPosSet(board->placeSprite1, slapdown_PlacePos[obj->work[0]].x, slapdown_PlacePos[obj->work[0]].z);
                espDispOff(board->placeSprite1);
                espPriSet(board->placeSprite1, 0xAAAA);
                break;
            case 2:
                board->placeSprite2 = InitEspriteSlot(board->file, 0, 0);
                espAttrSet(board->placeSprite2, 0);
                espPosSet(board->placeSprite2, slapdown_PlacePos[obj->work[0]].x, slapdown_PlacePos[obj->work[0]].z);
                espDispOff(board->placeSprite2);
                espPriSet(board->placeSprite2, 0xAAAA);
                break;
            case 3:
                board->placeSprite3 = InitEspriteSlot(board->file, 0, 0);
                espAttrSet(board->placeSprite3, 0);
                espPosSet(board->placeSprite3, slapdown_PlacePos[obj->work[0]].x, slapdown_PlacePos[obj->work[0]].z);
                espDispOff(board->placeSprite3);
                espPriSet(board->placeSprite3, 0xAAAA);
                break;
        }
    }
    board->scale = 0.1f;
    obj->func = slapdown_PlaceBoardUpdate;
}

// Add the four place displays.
void slapdown_PlaceBoardsAdd(void) {
    s16 i;
    SlapdownPlaceBoard *board;
    omObjData *obj;

    for (i = 0; i < 4; i++) {
        board = &slapdown_PlaceBoard[i];
        obj = omAddObj(0x12C, 1, 0, -1, slapdown_PlaceBoardCreate);
        obj->work[0] = i;
        board->obj = obj;
    }
}

// Work out each player's place from when they pressed.
void slapdown_PlaceCalc(void) {
    SlapdownPlayer *players[4];
    omObjData *objs[4];
    s16 i;
    s16 j;
    s16 rank;
    s16 min;
    s16 found;
    s16 scored = 0;
    s16 notPressed = 0;

    for (i = 0; i < 4; i++) {
        players[i] = &slapdown_Player[i];
        objs[i] = players[i]->obj;
        players[i]->place = -1;
        /* No effect, but needed to match: found is reset before it is used. */
        if (players[i]->pressTime == -1) {
            found = 1;
        }
        if (players[i]->pressTime == -2) {
            notPressed++;
        }
        if (players[i]->pressTime >= 0) {
            scored++;
        }
    }
    if (scored == 0) {
        if (notPressed == 1) {
            for (i = 0; i < 4; i++) {
                if (players[i]->pressTime == -1) {
                    players[i]->place = 1;
                } else {
                    players[i]->place = 0;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                players[i]->place = 3;
            }
        }
    } else {
        rank = 3;
        found = 0;
        for (i = 0; i < 4; i++) {
            if (players[i]->pressTime == -1) {
                players[i]->place = rank;
                found = 1;
            }
        }
        min = 9999;
        for (i = 0; i < 4; i++) {
            if (players[i]->pressTime == -2) {
                players[i]->place = rank;
                found = 1;
            }
        }
        if (found) {
            rank--;
        }
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 4; i++) {
                if (players[i]->place == -1) {
                    if (players[i]->pressTime < min) {
                        min = players[i]->pressTime;
                    }
                }
            }
            for (i = 0; i < 4; i++) {
                if (players[i]->place == -1 && players[i]->pressTime == min) {
                    players[i]->place = rank;
                    rank--;
                }
            }
            min = 9999;
        }
    }
}

// Number the places from 0 with no gaps and store them.
void slapdown_PlaceSet(void) {
    SlapdownPlayer *players[4];
    omObjData *objs[4];
    s16 min[4];
    s16 rank[4];
    s16 i;
    s16 found;

    for (i = 0; i < 4; i++) {
        min[i] = 4;
        rank[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        players[i] = &slapdown_Player[i];
        objs[i] = players[i]->obj;
        if (min[0] > players[i]->place) {
            min[0] = players[i]->place;
        }
    }
    for (i = 0; i < 4; i++) {
        if (min[0] < players[i]->place && min[1] > players[i]->place) {
            min[1] = players[i]->place;
        }
    }
    for (i = 0; i < 4; i++) {
        if (min[1] < players[i]->place && min[2] > players[i]->place) {
            min[2] = players[i]->place;
        }
    }
    for (i = 0; i < 4; i++) {
        if (min[2] < players[i]->place && min[3] > players[i]->place) {
            min[3] = players[i]->place;
        }
    }
    for (i = 0; i < 4; i++) {
        if (min[0] == players[i]->place) {
            rank[i] = 0;
        }
        if (min[1] == players[i]->place) {
            rank[i] = 1;
        }
        if (min[2] == players[i]->place) {
            rank[i] = 2;
        }
        if (min[3] == players[i]->place) {
            rank[i] = 3;
        }
    }
    found = 0;
    for (i = 0; i < 4; i++) {
        if (players[i]->place != 3) {
            found = 1;
        }
    }
    if (found == 0) {
        for (i = 0; i < 4; i++) {
            rank[i] = 3;
        }
        slapdown_MissCount = 4;
    }
    for (i = 0; i < 4; i++) {
        GwPlayer[objs[i]->work[0]].bonusCoin = rank[i];
        players[i]->place = rank[i];
    }
}

// Set up the camera once.
void slapdown_CameraInit(void) {
    u32 i;

    if (slapdown_CameraDone == 0) {
        slapdown_CameraDone = 1;
        for (i = 0; i < 1; i++) {
            CZoomM[i] = 2037.5552f;
            CRotM[i].x = 311.9663f;
            CRotM[i].y = 0.0f;
            CRotM[i].z = 0.0f;
            CenterM[i].x = 0.0f;
            CenterM[i].y = -42.5f;
            CenterM[i].z = -160.0f;
        }
    }
}

// Free the pictures and leave.
void slapdown_Exit(void) {
    slapdown_ScreenFree();
    slapdown_CardFree();
    slapdown_PlayerFaceFree();
    HuAudFXStop(-1);
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Leave once the screen has faded out.
void slapdown_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = slapdown_Exit;
    }
}

// Fade out and leave early when asked to.
void slapdown_QuitCheck(omObjData *obj) {
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 20);
        obj->func = slapdown_ExitWait;
        HuAudSeqFadeOut(30);
        HuAudFXFadeOutAll(30);
    }
}

// Run the main flow by state.
void slapdown_StateUpdate(omObjData *obj) {
    SlapdownCard *card;
    s16 i;

    switch (slapdown_State) {
        case 0:
            slapdown_StateSet(1);
            slapdown_Timer = 0;
            HuAudFXPlay(0x47D);
            break;
        case 1:
            if (slapdown_Signal == 1) {
                slapdown_StateSet(2);
                GMesCreate(7);
                slapdown_Timer = 0;
            }
            break;
        case 2:
            if (slapdown_Timer >= 63) {
                HuAudSeqPlay(0x38);
            } else {
                slapdown_Timer++;
            }
            if (GMesStatGet() == 0) {
                slapdown_StateSet(3);
                slapdown_Timer = 90;
            }
            break;
        case 3:
            slapdown_Timer--;
            if (slapdown_Signal == 3) {
                slapdown_StateSet(4);
            }
            break;
        case 4:
            if (slapdown_Timer > -30) {
                slapdown_Timer--;
            }
            if (slapdown_Signal == 4) {
                slapdown_StateSet(5);
            }
            break;
        case 5:
            if (slapdown_Timer > -30) {
                slapdown_Timer--;
            }
            if (slapdown_Signal == 5) {
                if (slapdown_CardMatches != 1) {
                    if (slapdown_MissCount < 3) {
                        slapdown_StateSet(4);
                        slapdown_Timer = 60;
                        for (i = 0; i < 9; i++) {
                            card = &slapdown_Card[i];
                            if (card->state == 1) {
                                if (card->picture == slapdown_Picture) {
                                    slapdown_CardMatches = 1;
                                } else {
                                    slapdown_CardMatches = 0;
                                }
                                break;
                            }
                        }
                    } else {
                        slapdown_StateSet(6);
                        slapdown_Timer = 15;
                    }
                } else {
                    slapdown_StateSet(6);
                    slapdown_Timer = 15;
                }
            }
            break;
        case 6:
            if (slapdown_SpinSoundState == 3) {
                if (slapdown_Timer < 0) {
                    slapdown_StateSet(7);
                    GMesCreate(0x12);
                    HuAudSeqFadeOut(120);
                    slapdown_PlaceCalc();
                    slapdown_PlaceSet();
                    slapdown_Timer = -15;
                } else {
                    slapdown_Timer--;
                }
            }
            break;
        case 7:
            if (GMesStatGet() == 0) {
                if (slapdown_Timer >= 0) {
                    slapdown_StateSet(8);
                    if (slapdown_MissCount >= 4) {
                        slapdown_Timer = 132;
                    } else {
                        slapdown_Timer = 98;
                    }
                } else {
                    slapdown_Timer++;
                }
            }
            break;
        case 8:
            if (slapdown_MissCount >= 4) {
                if (slapdown_Timer == 132) {
                    HuAudSeqPlay(0x6B);
                }
            } else {
                if (slapdown_Timer == 98) {
                    HuAudSeqPlay(0x65);
                }
            }
            if (slapdown_Timer > 0) {
                slapdown_Timer--;
            } else {
                slapdown_Timer = 0;
                slapdown_StateSet(9);
            }
            break;
        case 9:
            if (slapdown_Timer == 0) {
                WipeCreateOut(0, 20);
                obj->func = slapdown_ExitWait;
                slapdown_Timer++;
            }
            break;
    }
}

// Create everything, clear the values and fade in.
void slapdown_Start(omObjData *obj) {
    s16 i;

    WipeCreateIn(0xFF, 16);
    slapdown_CameraInit();
    slapdown_BgAdd();
    slapdown_ScreenAdd();
    slapdown_CardsAdd();
    slapdown_PlayersAdd();
    slapdown_PlaceBoardsAdd();
    slapdown_Timer = 0;
    slapdown_State = 0;
    slapdown_Signal = 0;
    slapdown_Unused70 = 0;
    slapdown_SlapPending = 0;
    slapdown_CardMatches = 0;
    slapdown_Picture = 0;
    slapdown_MissCount = 0;
    slapdown_CardPicked = 0;
    slapdown_AllSettled = 0;
    slapdown_SlapCount = 0;
    slapdown_SpinAngle = 0.0f;
    slapdown_Unused6C = 0;
    slapdown_SpinSound = -1;
    for (i = 0; i < 4; i++) {
        slapdown_ThrowSound[i] = -1;
    }
    slapdown_SpinSoundState = 0;
    obj->func = slapdown_StateUpdate;
}

// Do nothing.
void slapdown_ViewUnused(void) {
}

// Set up the view object, scissor and viewport.
void slapdown_ViewCreate(void) {
    omObjData *obj;
    s32 i;

    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 1;
    omSetStatBit(obj, 0xA0);
    omCameraInit(1);
    omCameraViewAddMulti(1);
    for (i = 0; i < 1; i++) {
        ScissorSet(i, slapdown_ViewTbl[i].scissor[0], slapdown_ViewTbl[i].scissor[1], slapdown_ViewTbl[i].scissor[2], slapdown_ViewTbl[i].scissor[3]);
        ViewportSet(i, slapdown_ViewTbl[i].viewport[0], slapdown_ViewTbl[i].viewport[1], slapdown_ViewTbl[i].viewport[2], slapdown_ViewTbl[i].viewport[3], slapdown_ViewTbl[i].viewport[4], slapdown_ViewTbl[i].viewport[5]);
        Hu3DCamSetPerspective(i, slapdown_ViewTbl[i].fov, 80.0f, 8000.0f);
    }
}

// Set up objects, lights and the two main objects.
void slapdown_Setup(void) {
    Hu3DAnimInit(50);
    HmfSprInit(50);
    omInitObjMan(60, 0);
    omSysObjInit();
    slapdown_ViewCreate();
    HmfLightMaxSet(1);
    HmfLightMaxSet(2);
    HmfLightColorSet(0, 0x90, 0x90, 0x90);
    HmfLightDirSet(0, -41.0f, 70.0f, 87.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, -41.0f, 70.0f, 87.0f);
    HmfLightColorSet(2, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(2, -41.0f, 70.0f, 87.0f);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    GMesPreload(slapdown_PreloadCharFile, 0);
    GMesPreload(slapdown_PreloadCharFile, 1);
    omAddObj(1000, 0, 0, -1, slapdown_Start);
    omAddObj(1000, 0, 0, -1, slapdown_QuitCheck);
    slapdown_EntryInit();
}

const s16 slapdown_PreloadCharFile[] = { -32160, -32159, -32158, 0 };
