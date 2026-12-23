#include "common.h"
#include "hide_and_sneak.h"

// Entry point of the overlay.
void hideAndSneak_OverlayMain(void) {
    hideAndSneak_ObjectSetup();
}

// Add to an angle and wrap it into 0 to 360.
f32 hideAndSneak_AngleAdd(f32 angle, f32 delta) {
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
s32 hideAndSneak_RandScale(s32 limit) {
    return ((u32)((rand8() & 0xFF) * limit) >> 8) & 0xFF;
}

// Clear the work array.
void hideAndSneak_StageWorkClear(void) {
    HideSneakStageWork *work;
    u32 i;

    for (i = 0, work = hideAndSneak_StageWork; i < 50; i++, work++) {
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

// Clear a player's controller readings.
void hideAndSneak_PadClear(s32 player) {
    D_800CDA7C_main[GwPlayer[player].pad] = 0;
    D_800D5558_main[GwPlayer[player].pad] = 0;
    D_800CBB6E_main[GwPlayer[player].pad] = 0;
    D_800D20A1_main[GwPlayer[player].pad] = 0;
}

// Set the drawing mode for solid icons.
Gfx **hideAndSneak_DrawModeOpaqueSet(Gfx **gfxp) {
    Gfx *gfx;
    s32 mode = 0x200404;

    gfx = *gfxp;

    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, 0x3F0604);
    gSPSetGeometryMode(gfx++, mode);
    gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, 255);
    gDPSetRenderMode(gfx++, 0x553048, 0);
    *gfxp = gfx;
    return gfxp;
}

// Set the drawing mode for see-through icons.
Gfx **hideAndSneak_DrawModeXluSet(Gfx **gfxp) {
    Gfx *gfx;
    s32 mode = 0x200404;

    gfx = *gfxp;

    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, 0x3F0604);
    gSPSetGeometryMode(gfx++, mode);
    gDPSetCombine(gfx++, 0x119623, 0xFF2FFFFF);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetRenderMode(gfx++, 0x504240, 0);
    *gfxp = gfx;
    return gfxp;
}

// Set the alpha used to draw the icons.
Gfx **hideAndSneak_DrawAlphaSet(Gfx **gfx, u8 alpha) {
    Gfx *g = *gfx;

    gDPSetPrimColor(g++, 0, 0, 255, 255, 255, alpha);
    *gfx = g;
    return gfx;
}

// Debug: print the zoom and rotation between two points. Nothing in this overlay calls it.
void hideAndSneak_DebugZoomRotPrint(f32 x0, f32 z0, f32 x1, f32 z1) {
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
    rot = hideAndSneak_AngleAdd(atan2df(dx, dz), 0.0f);
    osSyncPrintf("Zoom = %f\n", zoom);
    osSyncPrintf("Rot  = %f\n", 360.0f - rot);
}

// Debug: move the cameras with a controller. Nothing in this overlay calls it.
void hideAndSneak_DebugCameraMove(s32 contNo) {
    s16 conNo = contNo;
    s16 i;

    if ((u16)contNo >= 4) {
        osSyncPrintf("\n ConNo False! \n");
        return;
    }
    if (D_800CDA7C_main[conNo] & 0x400) {
        for (i = 0; i < 2; i++) {
            CRotM[i].x = hideAndSneak_AngleAdd(CRotM[i].x, 1.0f);
        }
    }
    if (D_800CDA7C_main[GwPlayer[0].pad] & 0x800) {
        for (i = 0; i < 2; i++) {
            CRotM[i].x = hideAndSneak_AngleAdd(CRotM[i].x, -1.0f);
        }
    }
    if (D_800CDA7C_main[conNo] & 0x200) {
        for (i = 0; i < 2; i++) {
            CRotM[i].y = hideAndSneak_AngleAdd(CRotM[i].y, 1.0f);
        }
    }
    if (D_800CDA7C_main[conNo] & 0x100) {
        for (i = 0; i < 2; i++) {
            CRotM[i].y = hideAndSneak_AngleAdd(CRotM[i].y, -1.0f);
        }
    }
    if ((u16)D_800CDA7C_main[conNo] & 0x8000) {
        for (i = 0; i < 2; i++) {
            CZoomM[i] += 10.0f;
        }
    }
    if (D_800CDA7C_main[conNo] & 0x4000) {
        for (i = 0; i < 2; i++) {
            CZoomM[i] -= 10.0f;
        }
    }
    if (D_800CDA7C_main[conNo] & 2) {
        for (i = 0; i < 2; i++) {
            CenterM[i].x -= 10.0f;
        }
    }
    if (D_800CDA7C_main[conNo] & 1) {
        for (i = 0; i < 2; i++) {
            CenterM[i].x += 10.0f;
        }
    }
    if (D_800CDA7C_main[conNo] & 8) {
        for (i = 0; i < 2; i++) {
            CenterM[i].y += 10.0f;
        }
    }
    if (D_800CDA7C_main[conNo] & 4) {
        for (i = 0; i < 2; i++) {
            CenterM[i].y -= 10.0f;
        }
    }
    if (D_800D5558_main[conNo] & 0x2000) {
        osSyncPrintf("\n");
        for (i = 0; i < 2; i++) {
            osSyncPrintf("CameraNo / %d   Zoom / %f\n", i, CZoomM[i]);
            osSyncPrintf("Rot:   X / %f   Y / %f   Z / %f\n", CRotM[i].x, CRotM[i].y, CRotM[i].z);
            osSyncPrintf("Center:   X / %f   Y / %f   Z / %f\n", CenterM[i].x, CenterM[i].y, CenterM[i].z);
        }
    }
}

// Random number from 0 up to but not including the limit.
s32 hideAndSneak_Rand(s32 limit) {
    return (s32)(rand8() & 0xFF) % limit;
}

// Set a character's motion.
void hideAndSneak_MotionSet(omObjData *obj, u16 motion, s16 attr) {
    Hu3DMotionCopy(obj->model[0], obj->motion[motion]);
    Hu3DMotionAttrChange(obj->model[0], attr, attr);
}

// Blend a character into another motion.
void hideAndSneak_MotionShift(omObjData *obj, u16 motion, s16 start, s16 end, s16 attr) {
    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[motion]].unk02, start, end, attr);
}

// Turn 10 degrees toward an angle. Returns 0 once there.
s8 hideAndSneak_TurnToward(omObjData *obj, f32 target) {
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
            obj->rot.y = hideAndSneak_AngleAdd(obj->rot.y, -10.0f);
        } else {
            obj->rot.y = hideAndSneak_AngleAdd(obj->rot.y, 10.0f);
        }
        return 1;
    }
    if (target < cur) {
        if (diff > 180.0f) {
            obj->rot.y = hideAndSneak_AngleAdd(obj->rot.y, 10.0f);
        } else {
            obj->rot.y = hideAndSneak_AngleAdd(obj->rot.y, -10.0f);
        }
        return 1;
    }
    return 0;
}

// Does nothing.
void hideAndSneak_StageWait(void) {
}

// Create the two screen backgrounds and the curtain model.
void hideAndSneak_StageInit(omObjData *obj) {
    hideAndSneak_BgPosX = 160.0f;
    hideAndSneak_BgPosY = 120.0f;
    hideAndSneak_BgSprite = espFileLoad(0x270000);
    hideAndSneak_BgEsprite = InitEspriteSlot(hideAndSneak_BgSprite, 0, 0);
    espAttrSet(hideAndSneak_BgEsprite, 0x5000);
    espPosSet(hideAndSneak_BgEsprite, hideAndSneak_BgPosX, hideAndSneak_BgPosY);
    hideAndSneak_BgPosX = 160.0f;
    hideAndSneak_BgPosY = 231.0f;
    hideAndSneak_BgSprite = espFileLoad(0x270001);
    hideAndSneak_BgEsprite = InitEspriteSlot(hideAndSneak_BgSprite, 0, 0);
    espAttrSet(hideAndSneak_BgEsprite, 0x1000);
    espPosSet(hideAndSneak_BgEsprite, hideAndSneak_BgPosX, hideAndSneak_BgPosY);
    obj->model[0] = ModelRead3(0x270003, 0x299);
    obj->model[1] = ModelRead3(0x270002, 0x299);
    obj->model[2] = ModelRead3(0x27000C, 0x299);
    Hu3DMotionSpeedSet(obj->model[0], 0.0f);
    Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[2], 4.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[1], 2);
    Hu3DModelCameraSet(obj->model[2], 1);
    obj->func = (void (*)(omObjData *))hideAndSneak_StageWait;
}

// Create the stage object.
void hideAndSneak_StageCreate(void) {
    hideAndSneak_StageWork[0].obj = omAddObj(500, 4, 2, -1, hideAndSneak_StageInit);
}

// Change the seeker's motion if it differs, with a sound for one of them.
void hideAndSneak_SeekerMotionSet(omObjData *obj, s8 motion) {
    HsCtl *ctl = (HsCtl *)&hideAndSneak_SeekerObj;
    s16 attr = 0;

    if (hideAndSneak_SeekerMotion != motion) {
        switch (motion) {
            case 0:
            case 1:
            case 3:
                attr = 2;
                break;
            case 2:
            case 4:
            case 5:
            case 6:
            case 7:
                attr = 0;
                break;
        }
        Hu3DMotionSpeedSet(obj->model[0], 1.0f);
        hideAndSneak_MotionShift(obj, motion, 0, 10, attr);
        if (motion == 6) {
            CharVoicePlay((hideAndSneak_CharVoiceIds[GwPlayer[obj->work[0]].chr] << 16) | 0x30);
        }
        ctl->motion = motion;
    }
}

// Computer seeker: walk back and forth a random number of times, then go to a switch chosen at
// random. Returns 1 on arriving, to press it.
s8 hideAndSneak_CpuSeekerStick(omObjData *obj) {
    HideSneakCpu *cpu = &hideAndSneak_CpuSeeker;

    if (hideAndSneak_CpuSeeker.active != 0) {
        hideAndSneak_PadClear(obj->work[0]);
        switch (hideAndSneak_CpuSeeker.state) {
            case 0:
                cpu->turns = 0;
                cpu->maxTurns = hideAndSneak_Rand(9 - hideAndSneak_SpotsLeft);
                cpu->stick = hideAndSneak_Rand(2) * 40 - 20;
                cpu->timer = 0;
                cpu->duration = (hideAndSneak_SpotsLeft - 1) * 9;
                cpu->target = hideAndSneak_Rand(hideAndSneak_SpotsLeft);
                cpu->state++;
                break;
            case 1:
                D_800CBB6E_main[obj->work[3]] = cpu->stick;
                if (++cpu->timer >= cpu->duration) {
                    if (++cpu->turns >= cpu->maxTurns) {
                        cpu->state = 2;
                    } else {
                        cpu->stick = -cpu->stick;
                        cpu->timer = 0;
                        cpu->duration = (hideAndSneak_SpotsLeft - 1) * 18;
                    }
                }
                break;
            case 2:
                if (obj->trans.x > hideAndSneak_SwitchPosX[hideAndSneak_SpotsLeft][cpu->target]) {
                    D_800CBB6E_main[obj->work[3]] = -20;
                } else if (obj->trans.x < hideAndSneak_SwitchPosX[hideAndSneak_SpotsLeft][cpu->target]) {
                    D_800CBB6E_main[obj->work[3]] = 20;
                } else if (obj->trans.x == hideAndSneak_SwitchPosX[hideAndSneak_SpotsLeft][cpu->target]) {
                    cpu->state = 0;
                    return 1;
                }
                break;
        }
    }
    return 0;
}

#define ABS(x) ((x) > 0 ? (x) : -(x))

// Walk the seeker between the switches, press one and react to the result.
void hideAndSneak_SeekerUpdate(omObjData *obj) {
    HnsPlayerState *st = &hideAndSneak_SeekerObj;
    u16 pad = obj->work[3];
    s16 pos;
    s16 i;

    if (hideAndSneak_GamePhase != 2) {
        if (hideAndSneak_GamePhase >= 3) {
            if (hideAndSneak_GamePhase >= 5) {
                if (hideAndSneak_CaughtCount == 3) {
                    hideAndSneak_SeekerMotionSet(obj, 6);
                } else {
                    hideAndSneak_SeekerMotionSet(obj, 7);
                }
            } else {
                hideAndSneak_SeekerMotionSet(obj, 0);
            }
        }
    } else {
        switch (hideAndSneak_RoundState) {
            case 0:
                st->timer = 0;
                hideAndSneak_CpuSeekerState = 0;
                hideAndSneak_ChosenSpot = -1;
                hideAndSneak_SeekerMotionSet(obj, 3);
                break;
            case 2:
                if (hideAndSneak_TurnToward(obj, 0.0f)) {
                    hideAndSneak_SeekerMotionSet(obj, 1);
                } else {
                    hideAndSneak_SeekerMotionSet(obj, 0);
                }
                break;
            case 3:
                if (hideAndSneak_CaughtCount == 3) {
                    hideAndSneak_RoundState = 6;
                    hideAndSneak_RoundNo = 2;
                    hideAndSneak_PhaseTimer = 0;
                    break;
                }
                st->cpuPress = hideAndSneak_CpuSeekerStick(obj);
                if (st->walkDir <= 0 && D_800CBB6E_main[(s16)pad] < -10 && -((hideAndSneak_SpotsLeft - 1) * 65) < obj->trans.x) {
                    st->walkDir = 1;
                    obj->rot.y = 270.0f;
                    hideAndSneak_SeekerMotionSet(obj, 1);
                }
                if (st->walkDir >= 0 && D_800CBB6E_main[(s16)pad] > 10 && obj->trans.x < (hideAndSneak_SpotsLeft - 1) * 65) {
                    st->walkDir = -1;
                    obj->rot.y = 90.0f;
                    hideAndSneak_SeekerMotionSet(obj, 1);
                }
                pos = obj->trans.x;
                if (st->walkDir == 0) {
                    if ((hideAndSneak_SpotsLeft == 4 && ABS(pos) == 195) ||
                        (hideAndSneak_SpotsLeft == 3 && ABS(pos) == 130) ||
                        (hideAndSneak_SpotsLeft == 2 && ABS(pos) == 65) ||
                        ABS(D_800CBB6E_main[(s16)pad]) < 11) {
                        if (hideAndSneak_TurnToward(obj, 0.0f)) {
                            hideAndSneak_SeekerMotionSet(obj, 1);
                        } else {
                            hideAndSneak_SeekerMotionSet(obj, 0);
                        }
                    }
                }
                for (i = 0; i < 4; i++) {
                    if (pos == hideAndSneak_SwitchPosX[hideAndSneak_SpotsLeft][i]) {
                        if ((D_800D5558_main[(s16)pad] & 0x8000) || st->cpuPress != 0) {
                            hideAndSneak_ChosenSpot = hideAndSneak_SwitchOrder[i];
                            hideAndSneak_DoneFlags = 1;
                            st->walkDir = 0;
                            break;
                        }
                    }
                }
                break;
            case 4:
                if (hideAndSneak_LastRoundEnd != 0) {
                    hideAndSneak_RoundState = 5;
                    break;
                }
                st->walkDir = 0;
                if (hideAndSneak_ChosenSpot != -1) {
                    if (st->timer < 15) {
                        if (obj->rot.y == 0.0f) {
                            st->timer = 15;
                            break;
                        }
                        hideAndSneak_TurnToward(obj, 0.0f);
                        hideAndSneak_SeekerMotionSet(obj, 1);
                    } else if (st->timer == 15) {
                        hideAndSneak_MotionSet(obj, 2, 0);
                        st->motion = 2;
                        Hu3DMotionSpeedSet(obj->model[0], 0.5f);
                        Hu3DMotionSpeedSet(hideAndSneak_Switches[hideAndSneak_ChosenSpot].obj->model[0], 1.0f);
                    } else if (st->timer == 20) {
                        HuAudFXPlay(0x329);
                    } else if (st->timer == 24) {
                        Hu3DMotionSpeedSet(obj->model[0], -0.5f);
                    } else if (st->timer >= 32) {
                        if (st->timer < 50) {
                            if (hideAndSneak_TurnToward(obj, 180.0f)) {
                                hideAndSneak_SeekerMotionSet(obj, 1);
                            }
                        } else if (st->timer == 50) {
                            hideAndSneak_SpotCoverMode = 1;
                        } else if (st->timer == 65) {
                            if (*(s8 *)&hideAndSneak_SpotMembers[hideAndSneak_ChosenSpot].active) {
                                hideAndSneak_SeekerMotionSet(obj, 4);
                            } else {
                                hideAndSneak_SeekerMotionSet(obj, 5);
                            }
                        }
                    }
                    if (st->timer == 95) {
                        hideAndSneak_DoneFlags = 1;
                    }
                    st->timer++;
                } else {
                    if (hideAndSneak_TurnToward(obj, 180.0f)) {
                        hideAndSneak_SpotCoverMode = 2;
                        hideAndSneak_SeekerMotionSet(obj, 1);
                    } else {
                        hideAndSneak_SeekerMotionSet(obj, 5);
                    }
                    if (st->timer == 70) {
                        hideAndSneak_DoneFlags = 1;
                    }
                    st->timer++;
                }
                break;
            case 5:
                if (obj->trans.x > 0.0f) {
                    if (hideAndSneak_TurnToward(obj, 270.0f)) {
                        hideAndSneak_SeekerMotionSet(obj, 1);
                    } else {
                        obj->trans.x -= 6.5;
                    }
                }
                if (obj->trans.x < 0.0f) {
                    if (hideAndSneak_TurnToward(obj, 90.0f)) {
                        hideAndSneak_SeekerMotionSet(obj, 1);
                    } else {
                        obj->trans.x += 6.5;
                    }
                }
                if (obj->trans.x == 0.0f) {
                    if (hideAndSneak_CaughtCount == 3 || hideAndSneak_LastRoundEnd != 0 || hideAndSneak_RoundNo == 2) {
                        if (hideAndSneak_TurnToward(obj, 0.0f)) {
                            hideAndSneak_SeekerMotionSet(obj, 1);
                        } else {
                            hideAndSneak_SeekerMotionSet(obj, 0);
                            hideAndSneak_DoneFlags |= 1;
                        }
                    } else {
                        if (hideAndSneak_TurnToward(obj, 180.0f)) {
                            hideAndSneak_SeekerMotionSet(obj, 1);
                        } else {
                            hideAndSneak_SeekerMotionSet(obj, 0);
                            hideAndSneak_DoneFlags |= 1;
                        }
                    }
                }
                break;
            case 7:
                break;
        }
        if (st->walkDir > 0) {
            obj->trans.x -= 6.5;
            pos = obj->trans.x;
            for (i = 0; i < hideAndSneak_SpotsLeft; i++) {
                if (pos == hideAndSneak_SwitchPosX[hideAndSneak_SpotsLeft][i]) {
                    st->walkDir = 0;
                    break;
                }
            }
        }
        if (st->walkDir < 0) {
            obj->trans.x += 6.5;
            pos = obj->trans.x;
            for (i = 0; i < hideAndSneak_SpotsLeft; i++) {
                if (pos == hideAndSneak_SwitchPosX[hideAndSneak_SpotsLeft][i]) {
                    st->walkDir = 0;
                    break;
                }
            }
        }
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    }
}

// Load the seeker's model and motions.
void hideAndSneak_SeekerInit(omObjData *obj) {
    u16 chr = GwPlayer[obj->work[0]].chr;
    HideSneakCpu *cpu;

    obj->model[0] = ModelRead3(D_800A178C_main[chr][0] | D_800A178C_main[chr][3], 0x2B9);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 0x14));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0x6C));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x33));
    MotionRead(obj, 5, HuCharDataIdGet(chr, 0x3A));
    MotionRead(obj, 6, HuCharDataIdGet(chr, 0x30));
    MotionRead(obj, 7, HuCharDataIdGet(chr, 0x36));
    obj->model[1] = ModelRead(0, 0xC9);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 0.0f, 0.0f);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->rot.y = 180.0f;
    hideAndSneak_MotionSet(obj, 0, 2);
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[1], 2);
    cpu = &hideAndSneak_CpuSeeker;
    cpu->active = GwPlayer[obj->work[0]].stat & 1;
    cpu->state = 0;
    obj->work[3] = GwPlayer[obj->work[0]].pad;
    obj->func = hideAndSneak_SeekerUpdate;
}

// Create the seeker: the player in group 0.
void hideAndSneak_SeekerCreate(void) {
    omObjData *obj;
    u16 type;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    switch (i) {
        case 1:
            type = 1;
            break;
        case 2:
            type = 2;
            break;
        case 3:
            type = 3;
            break;
        case 0:
        default:
            type = 0;
            break;
    }
    obj = omAddObj(0x2BC, 3, 10, -1, hideAndSneak_SeekerInit);
    obj->work[0] = type;
    hideAndSneak_SeekerObj = obj;
    hideAndSneak_SeekerPlayer = ((u8 *)obj->work)[3];
    hideAndSneak_SeekerChar = GwPlayer[obj->work[0]].chr;
}

// Hide a wandering hider's model while it is behind a spot.
void hideAndSneak_HiderCoverCheck(omObjData *obj) {
    s8 i;

    for (i = 0; i < 4; i++) {
        if (hideAndSneak_SpotInPlay[i] != 0) {
            if (hideAndSneak_SpotPosX[i] - 150.0f < obj->trans.x && obj->trans.x < hideAndSneak_SpotPosX[i] + 150.0f && hideAndSneak_SpotPosZ[i] - 20.0f < obj->trans.z && obj->trans.z < hideAndSneak_SpotPosZ[i] + 100.0f) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                return;
            }
            Hu3DModelAttrChange(obj->model[0], 4, 0);
        }
    }
}

// Play a footstep sound every 11 frames.
void hideAndSneak_StepSe(omObjData *obj) {
    HideSneakEntry84 *entry = &hideAndSneak_Hiders[obj->work[1]];

    if (obj->work[2] == 0) {
        if (entry->sfx != 0) {
            HuAudFXStop(entry->sfx);
        }
        entry->sfx = CharFXPlayPlayer(0x28, (s16)obj->work[0]);
    }
    obj->work[2] = (obj->work[2] + 1) % 11;
}

// Change a hider's motion if it differs, with a sound for one of them.
void hideAndSneak_HiderMotionSet(omObjData *obj, s8 motion) {
    HideSneakEntry84 *entry = &hideAndSneak_Hiders[obj->work[0]];
    s8 attr = 0;

    if (entry->motion != motion) {
        switch (motion) {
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
                attr = 0;
                break;
            case 4:
                attr = 0;
                break;
        }
        hideAndSneak_MotionShift(obj, motion, 0, 15, attr);
        Hu3DMotionSpeedSet(obj->model[0], 1.0f);
        entry->motion = motion;
        if (motion == 4) {
            CharVoicePlay((hideAndSneak_CharVoiceIds[GwPlayer[obj->work[0]].chr] << 16) | 0x30);
        }
    }
}

// Pick a random spot in play other than the current one.
s8 hideAndSneak_SpotRandomGet(omObjData *obj) {
    HideSneakPlayerState *state = &hideAndSneak_HiderAi[obj->work[1]];
    s8 list[4];
    s8 n;
    s8 i;

    for (i = 0, n = 0; i < 4; i++) {
        if (hideAndSneak_SpotInPlay[i] != 0 && state->spot != i) {
            list[n] = i;
            n++;
        }
    }
    return list[hideAndSneak_Rand(n)];
}

// Run from spot 0 to spot 1. Returns 1 on arriving.
s32 hideAndSneak_HiderRun0To1(omObjData *obj) {
    HideSneakPlayerState *state = &hideAndSneak_HiderAi[obj->work[1]];

    switch ((s8)state->runStep) {
        case 0:
            if (obj->trans.x > -700.0f) {
                obj->trans.x -= 24.0f;
                obj->rot.y = 270.0f;
            } else {
                obj->trans.x = -700.0f;
                state->runStep++;
            }
            break;
        case 1:
            if (obj->trans.z > -1600.0f) {
                obj->trans.z -= 24.0f;
                obj->rot.y = 180.0f;
            } else {
                obj->trans.z = -1600.0f;
                state->runStep++;
            }
            break;
        case 2:
            if (obj->trans.x < -250.0f) {
                obj->trans.x += 24.0f;
                obj->rot.y = 90.0f;
            } else {
                obj->trans.x = -250.0f;
                return 1;
            }
            break;
    }
    return 0;
}

// Run from spot 1 to spot 0. Returns 1 on arriving.
s32 hideAndSneak_HiderRun1To0(omObjData *obj) {
    HideSneakPlayerState *state = &hideAndSneak_HiderAi[obj->work[1]];

    switch ((s8)state->runStep) {
        case 0:
            if (obj->trans.x > -600.0f) {
                obj->trans.x -= 24.0f;
                obj->rot.y = 270.0f;
            } else {
                obj->trans.x = -600.0f;
                state->runStep++;
            }
            break;
        case 1:
            if (obj->trans.z < -850.0f) {
                obj->trans.z += 24.0f;
                obj->rot.y = 0.0f;
            } else {
                obj->trans.z = -850.0f;
                state->runStep++;
            }
            break;
        case 2:
            if (obj->trans.x < -400.0f) {
                obj->trans.x += 24.0f;
                obj->rot.y = 90.0f;
            } else {
                obj->trans.x = -400.0f;
                return 1;
            }
            break;
    }
    return 0;
}

// Run from spot 0 to spot 2. Returns 1 on arriving.
s32 hideAndSneak_HiderRun0To2(omObjData *obj) {
    HideSneakPlayerState *state = &hideAndSneak_HiderAi[obj->work[1]];

    switch ((s8)state->runStep) {
        case 0:
            if (obj->trans.x < 0.0f) {
                obj->trans.x += 24.0f;
                obj->rot.y = 90.0f;
            } else {
                obj->trans.x = 150.0f;
                state->runStep++;
            }
            break;
        case 1:
            if (obj->trans.z < -575.0f) {
                obj->trans.z += 24.0f;
                obj->rot.y = 0.0f;
            } else {
                obj->trans.z = -575.0f;
                return 1;
            }
            break;
    }
    return 0;
}

// Run from spot 2 to spot 0. Returns 1 on arriving.
s32 hideAndSneak_HiderRun2To0(omObjData *obj) {
    HideSneakPlayerState *state = &hideAndSneak_HiderAi[obj->work[1]];

    switch ((s8)state->runStep) {
        case 0:
            if (obj->trans.x > -50.0f) {
                obj->trans.x -= 24.0f;
                obj->rot.y = 270.0f;
            } else {
                obj->trans.x = -50.0f;
                state->runStep++;
            }
            break;
        case 1:
            if (obj->trans.z > -850.0f) {
                obj->trans.z -= 24.0f;
                obj->rot.y = 180.0f;
            } else {
                obj->trans.z = -850.0f;
                state->runStep++;
            }
            break;
        case 2:
            if (obj->trans.x > -400.0f) {
                obj->trans.x -= 24.0f;
                obj->rot.y = 270.0f;
            } else {
                obj->trans.x = -400.0f;
                return 1;
            }
            break;
    }
    return 0;
}

// Run from spot 0 to spot 3. Returns 1 on arriving.
s32 hideAndSneak_HiderRun0To3(omObjData *obj) {
    HideSneakPlayerState *state = &hideAndSneak_HiderAi[obj->work[1]];

    switch ((s8)state->runStep) {
        case 0:
            if (obj->trans.z > -1100.0f) {
                obj->trans.z -= 24.0f;
                obj->rot.y = 180.0f;
            } else {
                obj->trans.z = -1100.0f;
                state->runStep++;
            }
            break;
        case 1:
            if (obj->trans.x < 60.0f) {
                obj->trans.x += 24.0f;
                obj->rot.y = 90.0f;
            } else {
                obj->trans.x = 60.0f;
                state->runStep++;
            }
            break;
        case 2:
            if (obj->trans.z > -1350.0f) {
                obj->trans.z -= 24.0f;
                obj->rot.y = 180.0f;
            } else {
                obj->trans.z = -1350.0f;
                state->runStep++;
            }
            break;
        case 3:
            if (obj->trans.x < 475.0f) {
                obj->trans.x += 24.0f;
                obj->rot.y = 90.0f;
            } else {
                obj->trans.x = 475.0f;
                return 1;
            }
            break;
    }
    return 0;
}

// Run from spot 3 to spot 0. Returns 1 on arriving.
s32 hideAndSneak_HiderRun3To0(omObjData *obj) {
    HideSneakPlayerState *state = &hideAndSneak_HiderAi[obj->work[1]];

    switch ((s8)state->runStep) {
        case 0:
            if (obj->trans.x > 150.0f) {
                obj->trans.x -= 24.0f;
                obj->rot.y = 270.0f;
            } else {
                obj->trans.x = 150.0f;
                state->runStep++;
            }
            break;
        case 1:
            if (obj->trans.z < -1200.0f) {
                obj->trans.z += 24.0f;
                obj->rot.y = 0.0f;
            } else {
                obj->trans.z = -1200.0f;
                state->runStep++;
            }
            break;
        case 2:
            if (obj->trans.x > -400.0f) {
                obj->trans.x -= 24.0f;
                obj->rot.y = 270.0f;
            } else {
                obj->trans.x = -400.0f;
                state->runStep++;
            }
            break;
        case 3:
            if (obj->trans.z < -850.0f) {
                obj->trans.z += 24.0f;
                obj->rot.y = 0.0f;
            } else {
                obj->trans.z = -850.0f;
                return 1;
            }
            break;
    }
    return 0;
}

// Run from spot 1 to spot 2. Returns 1 on arriving.
s32 hideAndSneak_HiderRun1To2(omObjData *obj) {
    HideSneakPlayerState *state = &hideAndSneak_HiderAi[obj->work[1]];

    switch ((s8)state->runStep) {
        case 0:
            if (obj->trans.x < 150.0f) {
                obj->trans.x += 24.0f;
                obj->rot.y = 90.0f;
            } else {
                obj->trans.x = 150.0f;
                state->runStep++;
            }
            break;
        case 1:
            if (obj->trans.z < -575.0f) {
                obj->trans.z += 24.0f;
                obj->rot.y = 0.0f;
            } else {
                obj->trans.z = -575.0f;
                return 1;
            }
            break;
    }
    return 0;
}

// Run from spot 2 to spot 1. Returns 1 on arriving.
s32 hideAndSneak_HiderRun2To1(omObjData *obj) {
    HideSneakPlayerState *state = &hideAndSneak_HiderAi[obj->work[1]];

    switch ((s8)state->runStep) {
        case 0:
            if (obj->trans.x > 60.0f) {
                obj->trans.x -= 24.0f;
                obj->rot.y = 270.0f;
            } else {
                obj->trans.x = 60.0f;
                state->runStep++;
            }
            break;
        case 1:
            if (obj->trans.z > -1600.0f) {
                obj->trans.z -= 24.0f;
                obj->rot.y = 180.0f;
            } else {
                obj->trans.z = -1600.0f;
                state->runStep++;
            }
            break;
        case 2:
            if (obj->trans.x > -250.0f) {
                obj->trans.x -= 24.0f;
                obj->rot.y = 270.0f;
            } else {
                obj->trans.x = -250.0f;
                return 1;
            }
            break;
    }
    return 0;
}

// Run from spot 1 to spot 3. Returns 1 on arriving.
s32 hideAndSneak_HiderRun1To3(omObjData *obj) {
    HideSneakPlayerState *state = &hideAndSneak_HiderAi[obj->work[1]];

    switch ((s8)state->runStep) {
        case 0:
            if (obj->trans.x < 475.0f) {
                obj->trans.x += 24.0f;
                obj->rot.y = 90.0f;
            } else {
                obj->trans.x = 475.0f;
                state->runStep++;
            }
            break;
        case 1:
            if (obj->trans.z < -1350.0f) {
                obj->trans.z += 24.0f;
                obj->rot.y = 0.0f;
            } else {
                obj->trans.z = -1350.0f;
                return 1;
            }
            break;
    }
    return 0;
}

// Run from spot 3 to spot 1. Returns 1 on arriving.
s32 hideAndSneak_HiderRun3To1(omObjData *obj) {
    HideSneakPlayerState *state = &hideAndSneak_HiderAi[obj->work[1]];

    switch ((s8)state->runStep) {
        case 0:
            if (obj->trans.z > -1600.0f) {
                obj->trans.z -= 24.0f;
                obj->rot.y = 180.0f;
            } else {
                obj->trans.z = -1600.0f;
                state->runStep++;
            }
            break;
        case 1:
            if (obj->trans.x > -250.0f) {
                obj->trans.x -= 24.0f;
                obj->rot.y = 270.0f;
            } else {
                obj->trans.x = -250.0f;
                return 1;
            }
            break;
    }
    return 0;
}

// Run from spot 2 to spot 3. Returns 1 on arriving.
s32 hideAndSneak_HiderRun2To3(omObjData *obj) {
    HideSneakPlayerState *state = &hideAndSneak_HiderAi[obj->work[1]];

    switch ((s8)state->runStep) {
        case 0:
            if (obj->trans.x > 60.0f) {
                obj->trans.x -= 24.0f;
                obj->rot.y = 270.0f;
            } else {
                obj->trans.x = 60.0f;
                state->runStep++;
            }
            break;
        case 1:
            if (obj->trans.z > -1350.0f) {
                obj->trans.z -= 24.0f;
                obj->rot.y = 180.0f;
            } else {
                obj->trans.z = -1350.0f;
                state->runStep++;
            }
            break;
        case 2:
            if (obj->trans.x < 475.0f) {
                obj->trans.x += 24.0f;
                obj->rot.y = 90.0f;
            } else {
                obj->trans.x = 475.0f;
                return 1;
            }
            break;
    }
    return 0;
}

// Run from spot 3 to spot 2. Returns 1 on arriving.
s32 hideAndSneak_HiderRun3To2(omObjData *obj) {
    HideSneakPlayerState *state = &hideAndSneak_HiderAi[obj->work[1]];

    switch ((s8)state->runStep) {
        case 0:
            if (obj->trans.x > 150.0f) {
                obj->trans.x -= 24.0f;
                obj->rot.y = 270.0f;
            } else {
                obj->trans.x = 150.0f;
                state->runStep++;
            }
            break;
        case 1:
            if (obj->trans.z < -575.0f) {
                obj->trans.z += 24.0f;
                obj->rot.y = 0.0f;
            } else {
                obj->trans.z = -575.0f;
                return 1;
            }
            break;
    }
    return 0;
}

// Table entry for a spot to itself: does nothing.
s32 hideAndSneak_HiderRunStay(void) {
    return 0;
}

// Run the hider around between the spots so that its choice does not show: first to a spot, then
// from spot to spot with some pacing from side to side.
void hideAndSneak_HiderWander(omObjData *obj) {
    s8 p;
    HnsAiWork *w;
    HnsAiState *ai;

    p = obj->work[1];
    w = &hideAndSneak_Hiders[p];
    ai = &hideAndSneak_HiderAi[p];
    hideAndSneak_StepSe(obj);
    switch (ai->state) {
        case 0:
            if (hideAndSneak_RoundNo == 0) {
                switch (hideAndSneak_SpotRandomGet(obj)) {
                    case 0:
                        ai->state = 1;
                        ai->spot = 0;
                        break;
                    case 1:
                        ai->state = 2;
                        ai->spot = 1;
                        break;
                    case 2:
                        ai->state = 3;
                        ai->spot = 2;
                        break;
                    case 3:
                        ai->state = 4;
                        ai->spot = 3;
                        break;
                }
            } else {
                ai->state = 5;
            }
            break;
        case 1:
            if (obj->trans.z > -575.0f) {
                if (obj->trans.x > -220.0f) {
                    obj->trans.x -= 24.0f;
                    obj->rot.y = 270.0f;
                } else {
                    obj->trans.x = -220.0f;
                    obj->trans.z -= 24.0f;
                    obj->rot.y = 180.0f;
                }
            } else if (obj->trans.z > -850.0f) {
                if (obj->trans.x < -30.0f) {
                    obj->trans.x += 24.0f;
                    obj->trans.z = -575.0f;
                    obj->rot.y = 90.0f;
                } else {
                    obj->trans.x = -30.0f;
                    obj->trans.z -= 24.0f;
                    obj->rot.y = 180.0f;
                }
            } else if (obj->trans.z <= -850.0f) {
                if (obj->trans.x > -400.0f) {
                    obj->trans.x -= 24.0f;
                    obj->trans.z = -850.0f;
                    obj->rot.y = 270.0f;
                } else {
                    obj->trans.x = -400.0f;
                    ai->state = (hideAndSneak_Rand(2) == 0) ? 7 : 5;
                }
            }
            break;
        case 2:
            if (obj->trans.z > -575.0f) {
                if (obj->trans.x > -220.0f) {
                    obj->trans.x -= 24.0f;
                    obj->rot.y = 270.0f;
                } else {
                    obj->trans.x = -220.0f;
                    obj->trans.z -= 24.0f;
                    obj->rot.y = 180.0f;
                }
            } else if (obj->trans.z > -1150.0f) {
                if (obj->trans.x < -30.0f) {
                    obj->trans.x += 24.0f;
                    obj->trans.z = -575.0f;
                    obj->rot.y = 90.0f;
                } else {
                    obj->trans.x = -30.0f;
                    obj->trans.z -= 24.0f;
                    obj->rot.y = 180.0f;
                }
            } else if (obj->trans.z > -1600.0f) {
                if (obj->trans.x < 90.0f) {
                    obj->trans.x += 24.0f;
                    obj->trans.z = -1150.0f;
                    obj->rot.y = 90.0f;
                } else {
                    obj->trans.x = 90.0f;
                    obj->trans.z -= 24.0f;
                    obj->rot.y = 180.0f;
                }
            } else if (obj->trans.z <= -1600.0f) {
                if (obj->trans.x > -250.0f) {
                    obj->trans.x -= 24.0f;
                    obj->trans.z = -1600.0f;
                    obj->rot.y = 270.0f;
                } else {
                    obj->trans.x = -250.0f;
                    ai->state = (hideAndSneak_Rand(2) == 0) ? 7 : 5;
                }
            }
            break;
        case 3:
            if (obj->trans.z > -575.0f) {
                if (obj->trans.x > -220.0f) {
                    obj->trans.x -= 24.0f;
                    obj->rot.y = 270.0f;
                } else {
                    obj->trans.x = -220.0f;
                    obj->trans.z -= 24.0f;
                    obj->rot.y = 180.0f;
                }
            } else if (obj->trans.z <= -575.0f) {
                if (obj->trans.x < 150.0f) {
                    obj->trans.x += 24.0f;
                    obj->trans.z = -575.0f;
                    obj->rot.y = 90.0f;
                } else {
                    obj->trans.x = 150.0f;
                    ai->state = (hideAndSneak_Rand(2) == 0) ? 7 : 5;
                }
            }
            break;
        case 4:
            if (obj->trans.z > -575.0f) {
                if (obj->trans.x > -220.0f) {
                    obj->trans.x -= 24.0f;
                    obj->rot.y = 270.0f;
                } else {
                    obj->trans.x = -220.0f;
                    obj->trans.z -= 24.0f;
                    obj->rot.y = 180.0f;
                }
            } else if (obj->trans.z > -1150.0f) {
                if (obj->trans.x < -30.0f) {
                    obj->trans.x += 24.0f;
                    obj->trans.z = -575.0f;
                    obj->rot.y = 90.0f;
                } else {
                    obj->trans.x = -30.0f;
                    obj->trans.z -= 24.0f;
                    obj->rot.y = 180.0f;
                }
            } else if (obj->trans.z > -1350.0f) {
                if (obj->trans.x < 90.0f) {
                    obj->trans.x += 24.0f;
                    obj->trans.z = -1150.0f;
                    obj->rot.y = 90.0f;
                } else {
                    obj->trans.x = 90.0f;
                    obj->trans.z -= 24.0f;
                    obj->rot.y = 180.0f;
                }
            } else if (obj->trans.z <= -1350.0f) {
                if (obj->trans.x < 475.0f) {
                    obj->trans.x += 24.0f;
                    obj->trans.z = -1350.0f;
                    obj->rot.y = 90.0f;
                } else {
                    obj->trans.x = 475.0f;
                    ai->state = (hideAndSneak_Rand(2) == 0) ? 7 : 5;
                }
            }
            break;
        case 5:
            ai->targetSpot = hideAndSneak_SpotRandomGet(obj);
            ai->paceDir = hideAndSneak_Rand(2);
            ai->paceStep = 0;
            ai->state = 6;
            ai->runStep = 0;
            w->paceCount = 0;
            break;
        case 6:
            switch (ai->spot) {
                case 0:
                    if (hideAndSneak_RunFrom0Funcs[ai->targetSpot](obj)) {
                        ai->spot = ai->targetSpot;
                        ai->state = 7;
                    }
                    break;
                case 1:
                    if (hideAndSneak_RunFrom1Funcs[ai->targetSpot](obj)) {
                        ai->spot = ai->targetSpot;
                        ai->state = 7;
                    }
                    break;
                case 2:
                    if (hideAndSneak_RunFrom2Funcs[ai->targetSpot](obj)) {
                        ai->spot = ai->targetSpot;
                        ai->state = 7;
                    }
                    break;
                case 3:
                    if (hideAndSneak_RunFrom3Funcs[ai->targetSpot](obj)) {
                        ai->spot = ai->targetSpot;
                        ai->state = 7;
                    }
                    break;
            }
            break;
        case 7:
            if (ai->paceDir != 0) {
                switch (ai->paceStep) {
                    case 0:
                        obj->trans.x += 24.0f;
                        obj->rot.y = 90.0f;
                        if (++w->paceCount >= 17) {
                            ai->paceStep = 1;
                        }
                        break;
                    case 1:
                        obj->trans.x -= 24.0f;
                        obj->rot.y = 270.0f;
                        if (--w->paceCount <= 0) {
                            if (hideAndSneak_Rand(4) <= 0) {
                                ai->paceStep = 0;
                                ai->paceDir = 0;
                            } else {
                                ai->state = 5;
                            }
                        }
                        break;
                }
            } else {
                switch (ai->paceStep) {
                    case 0:
                        obj->trans.x -= 24.0f;
                        obj->rot.y = 270.0f;
                        if (++w->paceCount >= 17) {
                            ai->paceStep = 1;
                        }
                        break;
                    case 1:
                        obj->trans.x += 24.0f;
                        obj->rot.y = 90.0f;
                        if (--w->paceCount <= 0) {
                            if (hideAndSneak_Rand(4) <= 0) {
                                ai->paceStep = 0;
                                ai->paceDir = 1;
                            } else {
                                ai->state = 5;
                            }
                        }
                        break;
                }
            }
            break;
    }
    hideAndSneak_HiderCoverCheck(obj);
}

// Empty the list of who is in each spot.
void hideAndSneak_SpotMembersClear(void) {
    s8 i;

    for (i = 0; i < 4; i++) {
        hideAndSneak_SpotMembers[i].members[0] = -1;
        hideAndSneak_SpotMembers[i].members[1] = -1;
        hideAndSneak_SpotMembers[i].members[2] = -1;
        hideAndSneak_SpotMembers[i].active = 0;
    }
}

// List the free hiders in the spot each one chose.
void hideAndSneak_SpotMembersSet(void) {
    HideSneakEntry84 *entry;
    s8 *members;
    s8 slot;
    s8 i;

    for (i = 0; i < 3; i++) {
        entry = &hideAndSneak_Hiders[i];
        if (entry->state == 0 && entry->spot != -1) {
            slot = entry->spot;
            members = hideAndSneak_SpotMembers[slot].members;
            // The hider's position among those in this spot, used to space them out.
            members[i] = hideAndSneak_SpotMembers[slot].active;
            hideAndSneak_SpotMembers[slot].active++;
        }
    }
}

// Choose a spot with the stick, or at random for the computer.
void hideAndSneak_HiderSpotChoose(omObjData *obj) {
    s8 list[4];
    HideSneakEntry84 *entry = &hideAndSneak_Hiders[obj->work[1]];
    s8 pad = obj->work[3];
    s16 x;
    s16 y;
    s8 i;
    s8 count;

    if (GwPlayer[obj->work[0]].stat & 1) {
        if (entry->spot == -1) {
            for (i = 0, count = 0; i < 4; i++) {
                if (hideAndSneak_SpotInPlay[i] != 0) {
                    list[count] = i;
                    count++;
                }
            }
            entry->spot = list[hideAndSneak_Rand(count)];
        }
    } else {
        x = D_800CBB6E_main[pad];
        y = D_800D20A1_main[pad];
        if (abs(x) > 10 || abs(y) > 10) {
            if (abs(x) > abs(y)) {
                if (x < 0 && hideAndSneak_SpotInPlay[0] != 0) {
                    entry->spot = 0;
                }
                if (x > 0 && hideAndSneak_SpotInPlay[3] != 0) {
                    entry->spot = 3;
                }
            } else {
                if (y > 0 && hideAndSneak_SpotInPlay[1] != 0) {
                    entry->spot = 1;
                }
                if (y < 0 && hideAndSneak_SpotInPlay[2] != 0) {
                    entry->spot = 2;
                }
            }
        }
    }
}

// Walk a hider back to the front of the stage.
void hideAndSneak_HiderReturn(omObjData *obj) {
    HideSneakEntry84 *entry = &hideAndSneak_Hiders[obj->work[1]];

    if (entry->spot == -1) {
        return;
    }
    hideAndSneak_StepSe(obj);
    if (obj->trans.z < -1350.0f) {
        if (obj->trans.x < 90.0f) {
            obj->trans.x += 24.0f;
            obj->rot.y = 90.0f;
        } else {
            obj->trans.x = 90.0f;
            obj->trans.z += 24.0f;
            obj->rot.y = 0.0f;
        }
    } else if (obj->trans.z < -1150.0f) {
        if (obj->trans.x > 90.0f) {
            obj->trans.x -= 24.0f;
            obj->rot.y = 270.0f;
        } else {
            obj->trans.x = 90.0f;
            obj->trans.z += 24.0f;
            obj->rot.y = 0.0f;
        }
    } else if (obj->trans.z < -850.0f) {
        if (obj->trans.x > -30.0f) {
            obj->trans.x -= 24.0f;
            obj->rot.y = 270.0f;
        } else {
            obj->trans.x = -30.0f;
            obj->trans.z += 24.0f;
            obj->rot.y = 0.0f;
        }
    } else if (obj->trans.z < -575.0f) {
        if (obj->trans.x < -30.0f) {
            obj->trans.x += 24.0f;
            obj->rot.y = 90.0f;
        } else {
            obj->trans.x = -30.0f;
            obj->trans.z += 24.0f;
            obj->rot.y = 0.0f;
        }
    } else if (obj->trans.z < -300.0f) {
        if (obj->trans.x > -220.0f) {
            obj->trans.x -= 24.0f;
            obj->rot.y = 270.0f;
        } else {
            obj->trans.x = -220.0f;
            obj->trans.z += 24.0f;
            obj->rot.y = 0.0f;
        }
    } else {
        if (entry->returnOrder < 0 && obj->trans.z >= -300.0f) {
            entry->returnOrder = hideAndSneak_ReturnOrderCount;
            hideAndSneak_ReturnOrderCount++;
            obj->trans.z = -300.0f;
        }
        if (obj->trans.z == -300.0f) {
            if (obj->trans.x < hideAndSneak_ReturnPosX[2 - hideAndSneak_CaughtCount][entry->returnOrder]) {
                obj->trans.x += 24.0f;
                obj->rot.y = 90.0f;
            } else {
                obj->trans.x = hideAndSneak_ReturnPosX[2 - hideAndSneak_CaughtCount][entry->returnOrder];
                obj->rot.y = 0.0f;
                hideAndSneak_HiderMotionSet(obj, 0);
                entry->spot = -1;
                hideAndSneak_ReturnedCount++;
            }
        }
    }
}

// For a caught hider, run off the screen. Returns 0 if the hider is still free.
s8 hideAndSneak_HiderCaughtRun(omObjData *obj) {
    HideSneakEntry84 *entry = &hideAndSneak_Hiders[obj->work[1]];

    if (entry->state == 0) {
        return 0;
    }
    if (entry->state == 2) {
        return 1;
    }
    hideAndSneak_StepSe(obj);
    if (entry->timer != 0) {
        entry->timer--;
    } else {
        if (entry->sePlayed == 0) {
            entry->sePlayed++;
            CharFXPlayPlayer(0x286, (s16)obj->work[0]);
        }
        if (abs((s32)obj->trans.x) > 1000) {
            entry->state = 2;
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            hideAndSneak_CaughtOnScreen[obj->work[1]] = 0;
            return 1;
        }
        if (obj->trans.x < 0.0f) {
            obj->rot.y = 270.0f;
            obj->trans.x -= 24.0f;
        } else {
            obj->rot.y = 90.0f;
            obj->trans.x += 24.0f;
        }
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    }
    return 1;
}

// One hider's part of the round: run around while choosing, take its place behind the chosen
// spot (or be caught in the open if it chose none), and be caught if that spot is opened.
void hideAndSneak_HiderUpdate(omObjData *obj) {
    s8 idx = obj->work[1];
    HideSneakEntry84 *entry = &hideAndSneak_Hiders[idx];
    HideSneakPlayerState *state = &hideAndSneak_HiderAi[idx];
    s8 slot;

    if (hideAndSneak_HiderCaughtRun(obj) != 0) {
        return;
    }
    if (hideAndSneak_GamePhase != 2) {
        if (hideAndSneak_GamePhase >= 5 && hideAndSneak_CaughtCount != 3) {
            hideAndSneak_HiderMotionSet(obj, 4);
        }
        return;
    }
    switch (hideAndSneak_RoundState) {
        case 0:
            entry->spot = -1;
            entry->unk0A = 0;
            entry->timer = 0;
            entry->returnOrder = -1;
            entry->returning = 0;
            entry->paceCount = 0;
            hideAndSneak_CaughtOrderNo = hideAndSneak_Rand(6);
            hideAndSneak_ReturnOrderCount = 0;
            hideAndSneak_ReturnedCount = 0;
            state->unk0 = 0;
            state->paceDir = hideAndSneak_Rand(2);
            state->paceStep = 0;
            hideAndSneak_CaughtOnScreen[idx] = 0;
            break;
        case 1:
            hideAndSneak_HiderMotionSet(obj, 1);
            hideAndSneak_HiderWander(obj);
            hideAndSneak_HiderSpotChoose(obj);
            break;
        case 2:
            hideAndSneak_HiderWander(obj);
            break;
        case 3:
            if (entry->spot == -1) {
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                hideAndSneak_HiderMotionSet(obj, 2);
                obj->trans.x = hideAndSneak_CaughtPosX[hideAndSneak_CaughtOrderTbl[hideAndSneak_CaughtOrderNo][idx]];
                obj->trans.z = hideAndSneak_CaughtPosZ[hideAndSneak_CaughtOrderTbl[hideAndSneak_CaughtOrderNo][idx]];
                obj->rot.y = 0.0f;
                entry->timer = 45;
                entry->state = 1;
                hideAndSneak_CaughtOnScreen[idx] = 1;
                hideAndSneak_CaughtCount++;
            } else {
                slot = entry->spot;
                state->spot = slot;
                obj->trans.x = hideAndSneak_SpotMemberOffsets[hideAndSneak_SpotMembers[slot].active - 1]
                                                        [hideAndSneak_SpotMembers[slot].members[idx]] +
                               hideAndSneak_SpotPosX[slot];
                obj->trans.z = hideAndSneak_SpotPosZ[slot];
                hideAndSneak_HiderMotionSet(obj, 3);
                Hu3DMotionSpeedSet(obj->model[0], 0.0f);
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                obj->rot.y = 0.0f;
            }
            break;
        case 4:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            if (entry->spot == hideAndSneak_ChosenSpot) {
                if (entry->timer == 40) {
                    Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                }
                if (entry->timer == 60) {
                    CharFXPlayPlayer(0x286, obj->work[0]);
                    entry->sePlayed++;
                    if (!(GwPlayer[obj->work[0]].stat & 1)) {
                        omVibrate(obj->work[0], 10, 0, 10);
                    }
                }
                if (entry->timer == 80) {
                    hideAndSneak_HiderMotionSet(obj, 2);
                    entry->timer = 0;
                    entry->state = 1;
                    hideAndSneak_CaughtOnScreen[idx] = 1;
                    hideAndSneak_CaughtCount++;
                } else {
                    entry->timer++;
                }
            } else {
                hideAndSneak_HiderMotionSet(obj, 0);
            }
            break;
        case 5:
            hideAndSneak_DoneFlags |= 2;
            break;
        case 6:
        case 7:
            break;
    }
    if (entry->returning != 0) {
        hideAndSneak_HiderReturn(obj);
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
}

// Load a hider's model and motions and put it in its starting place.
void hideAndSneak_HiderInit(omObjData *obj) {
    HideSneakPlayerState *state = &hideAndSneak_HiderAi[obj->work[1]];
    u16 chr = GwPlayer[obj->work[0]].chr;

    obj->model[0] = ModelRead3(D_800A178C_main[chr][0] | D_800A178C_main[chr][3], 0x2B9);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 2));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0x79));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x30));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 0x70));
    obj->model[1] = ModelRead(0, 0xC9);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 0.0f, 0.0f);
    switch (obj->work[1]) {
        case 0:
            obj->trans.x = -220.0f;
            break;
        case 1:
            obj->trans.x = 0.0f;
            break;
        case 2:
            obj->trans.x = 220.0f;
            break;
    }
    obj->trans.y = 125.0f;
    obj->trans.z = -300.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    hideAndSneak_MotionSet(obj, 0, 2);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    state->unk0 = 0;
    state->runStep = 0;
    state->paceDir = hideAndSneak_Rand(2);
    state->paceStep = 0;
    state->spot = 0;
    state->targetSpot = 0;
    obj->work[3] = GwPlayer[obj->work[0]].pad;
    obj->func = hideAndSneak_HiderUpdate;
}

// Create the three hiders in shuffled starting places.
void hideAndSneak_HidersCreate(void) {
    s8 list[3];
    HideSneakEntry84 *entry;
    omObjData *obj;
    u16 player = 0;
    s32 count = 0;
    s8 index;
    s8 i;
    s8 j;

    for (i = 0; i < 3; i++) {
        list[i] = i;
    }
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group != 0) {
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
            }
            entry = &hideAndSneak_Hiders[count];
            obj = omAddObj(0x258, 3, 6, -1, hideAndSneak_HiderInit);
            obj->work[0] = player;
            entry->obj = obj;
            hideAndSneak_HiderPlayers[count] = obj->work[0];
            hideAndSneak_HiderChars[count] = GwPlayer[obj->work[0]].chr;
            index = hideAndSneak_Rand(3 - count);
            obj->work[1] = list[index];
            list[index] = -1;
            for (j = 1; j < 3 - count; j++) {
                if (list[j - 1] == -1) {
                    list[j - 1] = list[j];
                    list[j] = -1;
                }
            }
            count++;
        }
    }
}

// Show a spot's cover at its current texture scroll.
void hideAndSneak_SpotScrollApply(omObjData *obj) {
    HideSneakEntry84 *entry = &hideAndSneak_Spots[obj->work[0]];

    Hu3DModelObjTexScrollSet(obj->model[0], 0, entry->state, 0x60, 0x40, hideAndSneak_SpotScrollArg0[obj->work[0]], 0);
    Hu3DModelObjTexScrollSet(obj->model[0], 0, entry->state, 0x60, 0x40, hideAndSneak_SpotScrollArg1[obj->work[0]], 0);
}

// Returns 1 when every spot still in play is covered.
s8 hideAndSneak_SpotsCoveredCheck(void) {
    s8 i = 0;
    s8 empty = 0;
    s8 found = 0;
    HideSneakEntry84 *entries = hideAndSneak_Spots;

    for (; i < 4; i++) {
        if (entries[i].state == 0) {
            empty++;
        }
        if (hideAndSneak_SpotInPlay[i] != 0) {
            found++;
        }
    }
    return empty == found;
}

// Returns 1 when all four spots are open.
s8 hideAndSneak_SpotsOpenCheck(void) {
    s8 i;
    s8 count;
    HideSneakEntry84 *entries;

    for (i = 0, count = 0, entries = hideAndSneak_Spots; i < 4; i++) {
        if (entries[i].state == -0x40) {
            count++;
        }
    }
    return count == 4;
}

// Scroll a spot's texture to open the chosen spot, open all of them, or cover those still in
// play again.
void hideAndSneak_SpotUpdate(omObjData *obj) {
    s8 i = obj->work[0];
    HideSneakEntry84 *entry = &hideAndSneak_Spots[i];

    switch (hideAndSneak_SpotCoverMode) {
        case 1:
            if (i == hideAndSneak_ChosenSpot) {
                if (entry->sePlayed == 0) {
                    HuAudFXPlay(0x32C);
                    entry->sePlayed++;
                }
                if (entry->state <= -0x40) {
                    entry->state = -0x40;
                    hideAndSneak_SpotInPlay[i] = 0;
                    hideAndSneak_Icons[i].hidden = 1;
                    if (++entry->spot > 20) {
                        hideAndSneak_SpotCoverMode = 2;
                    }
                } else if ((omPauseChk() & 0xFFFF) + D_800D6A90_main == 0) {
                    entry->state -= 4;
                }
            }
            break;
        case 2:
            if (hideAndSneak_CoverSeState == 0) {
                HuAudFXPlay(0x327);
                hideAndSneak_CoverSeState = 1;
            }
            if (entry->state > -0x40) {
                if ((omPauseChk() & 0xFFFF) + D_800D6A90_main == 0) {
                    entry->state -= 4;
                }
            } else {
                entry->state = -0x40;
            }
            break;
        case 3:
            if (hideAndSneak_CoverSeState != 0) {
                HuAudFXPlay(0x327);
                hideAndSneak_CoverSeState = 0;
            }
            if (hideAndSneak_SpotInPlay[i] != 0) {
                if (entry->state < 0) {
                    if ((omPauseChk() & 0xFFFF) + D_800D6A90_main == 0) {
                        entry->state += 4;
                    }
                } else {
                    entry->state = 0;
                }
            }
            break;
    }
    switch (hideAndSneak_RoundState) {
        case 0:
        case 1:
        case 4:
        case 5:
        case 6:
        case 7:
            hideAndSneak_SpotScrollApply(obj);
            break;
    }
}

// Load a hiding spot's model, starting open.
void hideAndSneak_SpotInit(omObjData *obj) {
    s8 i = obj->work[0];
    HideSneakEntry84 *entry = &hideAndSneak_Spots[i];

    obj->model[0] = ModelRead3(hideAndSneak_SpotModelFiles[i] | 0x270000, 0x1689);
    obj->trans.z = -10.0f;
    if (i == 1) {
        obj->trans.x = -10.0f;
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    entry->state = -0x40;
    hideAndSneak_SpotScrollApply(obj);
    hideAndSneak_SpotInPlay[i] = 1;
    Hu3DModelCameraSet(obj->model[0], 1);
    obj->func = hideAndSneak_SpotUpdate;
}

// Create the four hiding spots.
void hideAndSneak_SpotsCreate(void) {
    omObjData *obj;
    HideSneakEntry84 *entry;
    s8 i;

    for (i = 0; i < 4; i++) {
        entry = &hideAndSneak_Spots[i];
        obj = omAddObj(0x320, 2, 1, -1, hideAndSneak_SpotInit);
        obj->work[0] = i;
        entry->obj = obj;
        omSetStatBit(obj, 0xA0);
    }
}

// Raise the icons' alpha.
void hideAndSneak_IconFadeIn(void) {
    HideSneakFade *fade = (HideSneakFade *)&hideAndSneak_IconObj;

    if (fade->alpha < 255) {
        fade->alpha += 26;
    } else {
        fade->alpha = 255;
    }
}

// Make the icons invisible.
void hideAndSneak_IconFadeReset(void) {
    hideAndSneak_IconAlpha = 0;
}

// Draw an icon for each spot still in play.
void hideAndSneak_IconDraw(Gfx **gfxp, s32 unused1, s32 unused2) {
    Gfx *gfx;
    s8 i;

    if (hideAndSneak_IconAlpha < 255) {
        gfxp = hideAndSneak_DrawModeXluSet(gfxp);
        gfxp = hideAndSneak_DrawAlphaSet(gfxp, hideAndSneak_IconAlpha);
        if (hideAndSneak_IconAlpha == 0) {
            return;
        }
    } else {
        gfxp = hideAndSneak_DrawModeOpaqueSet(gfxp);
    }
    gfx = *gfxp;
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    for (i = 0; i < 4; i++) {
        if (hideAndSneak_Icons[i].hidden == 0) {
            gDPLoadTLUT_pal16(gfx++, 0, hideAndSneak_IconSprites[i]->unk0C);
            gDPLoadTextureTile_4b(gfx++, hideAndSneak_IconSprites[i]->unk08, G_IM_FMT_CI, 32, 32, 0, 0, 32, 32, 0, 0, 0, 0, 0, 0, 0);
            gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 32 << 2, 32 << 2);
            gSPTextureRectangle(gfx++, hideAndSneak_Icons[i].x << 2, hideAndSneak_Icons[i].y << 2, (hideAndSneak_Icons[i].x + 32) << 2, (hideAndSneak_Icons[i].y + 32) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        }
    }
    *gfxp = gfx;
}

// Does nothing.
void hideAndSneak_IconWait(void) {
}

// Load the four spot icons and set up their drawing.
void hideAndSneak_IconInit(omObjData *obj) {
    s8 i;

    for (i = 0; i < 4; i++) {
        hideAndSneak_Icons[i].sprite = espFileLoad(hideAndSneak_IconFiles[i] | 0x270000);
        hideAndSneak_Icons[i].x = hideAndSneak_IconPos[i][0];
        hideAndSneak_Icons[i].y = hideAndSneak_IconPos[i][1];
        hideAndSneak_Icons[i].hidden = 0;
        hideAndSneak_IconSprites[i] = HuSprResGet(hideAndSneak_Icons[i].sprite);
    }
    Hu3DModelCameraSet(Hu3DHookFuncCreate(0, hideAndSneak_IconDraw, 2), 1);
    obj->func = (void (*)(omObjData *))hideAndSneak_IconWait;
}

// Create the icon object.
void hideAndSneak_IconsCreate(void) {
    hideAndSneak_IconObj = omAddObj(1000, 2, 1, -1, hideAndSneak_IconInit);
    omSetStatBit(hideAndSneak_IconObj, 0xA0);
}

// Shuffle which switch stands where, with the switches of spots still in play first.
void hideAndSneak_SwitchesShuffle(void) {
    s8 list[4];
    HideAndSneakObjSlot84 *slot;
    s8 index;
    s8 i;
    s8 j;
    s8 count;
    s8 empty;

    for (i = 0, count = 0, empty = 0; i < 4; i++) {
        if (hideAndSneak_SpotInPlay[i] != 0) {
            list[count] = i;
            count++;
        } else {
            hideAndSneak_SwitchOrder[3 - empty] = i;
            empty++;
        }
    }
    for (i = 0; i < count; i++) {
        index = hideAndSneak_Rand(count - i);
        hideAndSneak_SwitchOrder[i] = list[index];
        list[index] = -1;
        for (j = 1; j < count - i; j++) {
            if (list[j - 1] == -1) {
                list[j - 1] = list[j];
                list[j] = -1;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        slot = &hideAndSneak_Switches[(s8)hideAndSneak_SwitchOrder[i]];
        slot->obj->trans.x = hideAndSneak_SwitchPosX[hideAndSneak_SpotsLeft][i];
    }
}

// Lower the switch out of sight, or raise it for the seeker.
void hideAndSneak_SwitchUpdate(omObjData *obj) {
    if (hideAndSneak_GamePhase >= 3) {
        if (obj->trans.y > -160.0f) {
            obj->trans.y -= 4.0f;
        }
    } else {
        switch (hideAndSneak_RoundState) {
            case 1:
                if (obj->trans.y > -160.0f) {
                    obj->trans.y -= 4.0f;
                }
                break;
            case 2:
                if (obj->trans.y < 0.0f) {
                    obj->trans.y += 4.0f;
                }
                break;
        }
    }
}

const char hideAndSneak_NodeNameGrass0[] = "m206_09-kusa";

const char hideAndSneak_NodeNameHouse0[] = "m206_09-kinokoie";

const char hideAndSneak_NodeNameRock0[] = "m206_09-ishi";

const char hideAndSneak_NodeNameStump0[] = "m206_09-kirikabu";

const char hideAndSneak_NodeNameGrass1[] = "m206_09-kusa1";

const char hideAndSneak_NodeNameHouse1[] = "m206_09-kinokoie1";

const char hideAndSneak_NodeNameRock1[] = "m206_09-ishi1";

const char hideAndSneak_NodeNameStump1[] = "m206_09-kirikabu1";

// Load a switch with its spot's picture.
void hideAndSneak_SwitchInit(omObjData *obj) {
    s32 index = (s8)obj->work[0];
    void *data;

    obj->model[0] = ModelRead3(0x27000D, 0x2A9);
    data = DataRead(hideAndSneak_SwitchPictureFiles[index] | 0x270000);
    HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "s206_004_DEF");
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    DataClose(data);
    obj->trans.x = index * 130 - 195;
    obj->trans.y = -160.0f;
    obj->trans.z = 100.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DMotionSpeedSet(obj->model[0], 0.0f);
    Hu3DModelCameraSet(obj->model[0], 2);
    obj->func = hideAndSneak_SwitchUpdate;
}

// Create the four switches.
void hideAndSneak_SwitchesCreate(void) {
    s8 i;
    HideAndSneakObjSlot84 *slot;
    omObjData *obj;

    for (i = 0; i < 4; i++) {
        slot = &hideAndSneak_Switches[i];
        obj = omAddObj(0x384, 1, 1, -1, hideAndSneak_SwitchInit);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

// Run one step of the round: timers, curtain and state changes.
void hideAndSneak_RoundUpdate(void) {
    omObjData *obj = hideAndSneak_StageWork[0].obj;

    switch (hideAndSneak_RoundState) {
        case 0:
            if (hideAndSneak_SpotsCoveredCheck() != 0) {
                GMesCreate(0x1A, 10, 160, 28);
                hideAndSneak_PhaseTimer = 151;
                if (hideAndSneak_RoundNo != 0) {
                    HuAudFXPlay(0x328);
                }
                hideAndSneak_CoverSeState = 0;
                hideAndSneak_RoundState = 1;
            }
            break;
        case 1:
            if (hideAndSneak_PhaseTimer > 0) {
                hideAndSneak_PhaseTimer--;
                GMesTimerValueSet((hideAndSneak_PhaseTimer + 29) / 30);
                hideAndSneak_IconFadeIn();
            } else {
                GMesTimerEnd();
                hideAndSneak_PhaseTimer = 30;
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                hideAndSneak_SpotMembersClear();
                hideAndSneak_SpotMembersSet();
                hideAndSneak_SwitchesShuffle();
                hideAndSneak_SpotCoverMode = 0;
                hideAndSneak_RoundState = 2;
                HuAudFXPlay(0x328);
            }
            break;
        case 2:
            if ((s32)HmfModelData[obj->model[0]].unk40 >= 60) {
                Hu3DMotionTimeSet(obj->model[0], 60.0f);
                Hu3DMotionSpeedSet(obj->model[0], 0.0f);
                if (hideAndSneak_PhaseTimer > 0) {
                    hideAndSneak_PhaseTimer--;
                } else {
                    GMesCreate(0x1A, 10, 160, 28);
                    hideAndSneak_PhaseTimer = 301;
                    hideAndSneak_IconFadeReset();
                    Hu3DMotionSpeedSet(obj->model[0], -1.0f);
                    hideAndSneak_RoundState = 3;
                }
            }
            break;
        case 3:
            if ((s32)HmfModelData[obj->model[0]].unk40 <= 0) {
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionSpeedSet(obj->model[0], 0.0f);
                Hu3DModelAttrChange(obj->model[0], 4, 4);
            }
            if (hideAndSneak_PhaseTimer > 0) {
                hideAndSneak_PhaseTimer--;
                GMesTimerValueSet((hideAndSneak_PhaseTimer + 29) / 30);
            } else {
                GMesTimerEnd();
                if (hideAndSneak_RoundNo == 2) {
                    GMesCreate(0xF);
                    HuAudSeqFadeOut(100);
                    hideAndSneak_LastRoundEnd = 1;
                }
                hideAndSneak_RoundState = 4;
            }
            if (hideAndSneak_DoneFlags != 0) {
                hideAndSneak_DoneFlags = 0;
                GMesTimerEnd();
                hideAndSneak_RoundState = 4;
            }
            break;
        case 4:
            if ((s32)HmfModelData[obj->model[0]].unk40 <= 0) {
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionSpeedSet(obj->model[0], 0.0f);
                Hu3DModelAttrChange(obj->model[0], 4, 4);
            }
            if (hideAndSneak_DoneFlags != 0 && hideAndSneak_SpotsOpenCheck() != 0 && hideAndSneak_SpotCoverMode == 2) {
                hideAndSneak_SpotCoverMode = 0;
                hideAndSneak_DoneFlags = 0;
                hideAndSneak_RoundState = 5;
            }
            break;
        case 5:
            if (hideAndSneak_CaughtCount == 3) {
                hideAndSneak_RoundNo = 2;
                hideAndSneak_DoneFlags |= 2;
            }
            if (hideAndSneak_DoneFlags == 3) {
                hideAndSneak_DoneFlags = 0;
                if (hideAndSneak_RoundNo < 2) {
                    hideAndSneak_PhaseTimer = 20;
                } else {
                    hideAndSneak_PhaseTimer = 0;
                }
                if (hideAndSneak_ChosenSpot != -1) {
                    hideAndSneak_SpotsLeft--;
                }
                hideAndSneak_RoundState = 6;
            }
            break;
        case 6:
            if ((s32)HmfModelData[obj->model[0]].unk40 <= 0) {
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionSpeedSet(obj->model[0], 0.0f);
                Hu3DModelAttrChange(obj->model[0], 4, 4);
            }
            if (hideAndSneak_PhaseTimer > 0) {
                hideAndSneak_PhaseTimer--;
            } else {
                GMesTimerEnd();
                if (hideAndSneak_CaughtOnScreen[0] == 0 && hideAndSneak_CaughtOnScreen[1] == 0 &&
                    hideAndSneak_CaughtOnScreen[2] == 0) {
                    hideAndSneak_RoundNo++;
                    if (hideAndSneak_RoundNo == 3) {
                        hideAndSneak_RoundState = 7;
                        hideAndSneak_SpotCoverMode = 2;
                    } else {
                        hideAndSneak_RoundState = 0;
                        hideAndSneak_SpotCoverMode = 3;
                    }
                }
            }
            break;
        case 7:
            break;
    }
}

// Set both cameras, once.
void hideAndSneak_CameraInit(void) {
    u32 i;

    if (hideAndSneak_CameraSet == 0) {
        hideAndSneak_CameraSet = 1;
        for (i = 0; i < 2; i++) {
            CZoomM[i] = 2695.0789f;
            CRotM[i].x = 340.1531f;
            CRotM[i].y = 0.0f;
            CRotM[i].z = -0.0f;
            CenterM[i].x = 0.0f;
            CenterM[i].y = 385.0f;
            CenterM[i].z = -100.0f;
        }
    }
}

// Leave the minigame.
void hideAndSneak_Exit(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Wait for the wipe, then leave.
void hideAndSneak_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = hideAndSneak_Exit;
    }
}

// When practice is quit, fade out and leave.
void hideAndSneak_QuitCheck(omObjData *obj) {
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 20);
        obj->func = hideAndSneak_ExitWait;
        HuAudSeqFadeOut(30);
        HuAudFXFadeOutAll(30);
    }
}

// Start message, rounds, finish message, winner and coins.
void hideAndSneak_GameMain(omObjData *obj) {
    s32 no;

    switch (hideAndSneak_GamePhase) {
        case 0:
            GMesCreate(4);
            hideAndSneak_GamePhase = 1;
            hideAndSneak_StartTimer = 0;
            HuAudFXPlay(0x327);
            break;
        case 1:
            if (GMesStatGet() == 0) {
                hideAndSneak_GamePhase = 2;
                hideAndSneak_RoundState = 0;
            }
            if (++hideAndSneak_StartTimer == 0x40) {
                HuAudSeqPlay(0x31);
            }
            break;
        case 2:
            hideAndSneak_RoundUpdate();
            if (hideAndSneak_RoundState == 7) {
                if (hideAndSneak_LastRoundEnd == 0) {
                    GMesCreate(0xF);
                    HuAudSeqFadeOut(120);
                }
                hideAndSneak_GamePhase = 3;
            }
            break;
        case 3:
            if (GMesStatGet() == 0) {
                hideAndSneak_GamePhase = 4;
                hideAndSneak_PhaseTimer = 0;
            }
            break;
        case 4:
            if (++hideAndSneak_PhaseTimer >= 16) {
                hideAndSneak_GamePhase = 5;
            }
            break;
        case 5:
            if (hideAndSneak_CaughtCount == 3) {
                GMesCreate(0x16, (s8)hideAndSneak_SeekerChar);
                no = hideAndSneak_SeekerPlayer;
                GwPlayer[no].bonusCoin = 10;
                HuAudSeqPlay(0x65);
            } else {
                GMesCreate(0x22, hideAndSneak_HiderChars[0], hideAndSneak_HiderChars[1], hideAndSneak_HiderChars[2]);
                no = hideAndSneak_HiderPlayers[0];
                GwPlayer[no].bonusCoin = 10;
                GwPlayer[hideAndSneak_HiderPlayers[1]].bonusCoin = 10;
                GwPlayer[hideAndSneak_HiderPlayers[2]].bonusCoin = 10;
                HuAudSeqPlay(0x66);
            }
            hideAndSneak_PhaseTimer = 15;
            hideAndSneak_GamePhase = 6;
            break;
        case 6:
            if (GMesStatGet() == 0 && --hideAndSneak_PhaseTimer <= 0) {
                WipeCreateOut(0, 20);
                obj->func = hideAndSneak_ExitWait;
            }
            break;
    }
}

// Reset the game values, create everything and fade in.
void hideAndSneak_GameInit(omObjData *obj) {
    hideAndSneak_GamePhase = 0;
    hideAndSneak_DoneFlags = 0;
    hideAndSneak_PhaseTimer = 0;
    hideAndSneak_RoundNo = 0;
    hideAndSneak_SpotCoverMode = 3;
    hideAndSneak_CaughtCount = 0;
    hideAndSneak_LastRoundEnd = 0;
    hideAndSneak_SpotsLeft = 4;
    hideAndSneak_CoverSeState = 0;
    hideAndSneak_CameraInit();
    hideAndSneak_StageCreate();
    hideAndSneak_SeekerCreate();
    hideAndSneak_HidersCreate();
    hideAndSneak_SpotsCreate();
    hideAndSneak_SwitchesCreate();
    hideAndSneak_IconsCreate();
    WipeCreateIn(0xFF, 16);
    obj->func = hideAndSneak_GameMain;
}

// Does nothing. Nothing in this overlay calls it.
void hideAndSneak_Stub(void) {
}

// Set up the two screen views.
void hideAndSneak_ViewInit(void) {
    omObjData *obj;
    s32 i;

    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 2;
    omSetStatBit(obj, 0xA0);
    omCameraInit(2);
    omCameraViewAddMulti(2);
    for (i = 0; i < 2; i++) {
        ScissorSet(i, hideAndSneak_ViewDefs[i].scissor[0], hideAndSneak_ViewDefs[i].scissor[1], hideAndSneak_ViewDefs[i].scissor[2], hideAndSneak_ViewDefs[i].scissor[3]);
        ViewportSet(i, hideAndSneak_ViewDefs[i].viewport[0], hideAndSneak_ViewDefs[i].viewport[1], hideAndSneak_ViewDefs[i].viewport[2], hideAndSneak_ViewDefs[i].viewport[3], hideAndSneak_ViewDefs[i].viewport[4], hideAndSneak_ViewDefs[i].viewport[5]);
        Hu3DCamSetPerspective(i, hideAndSneak_ViewDefs[i].fov, 80.0f, 8000.0f);
    }
}

// Set up the views, lights, sound data and main objects.
void hideAndSneak_ObjectSetup(void) {
    Hu3DAnimInit(0x32);
    HmfSprInit(0x32);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    hideAndSneak_ViewInit();
    HmfLightMaxSet(1);
    HmfLightMaxSet(2);
    HmfLightColorSet(0, 0x90, 0x90, 0x90);
    HmfLightDirSet(0, 0.0f, 0.0f, 100.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, 0.0f, 0.0f, 100.0f);
    HmfLightColorSet(2, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(2, 0.0f, 0.0f, 100.0f);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    GMesPreload(hideAndSneak_SoundFiles, 0);
    GMesPreload(hideAndSneak_SoundFiles, 1);
    omAddObj(0x5DC, 0, 0, -1, hideAndSneak_GameInit);
    omAddObj(0x5DC, 0, 0, -1, hideAndSneak_QuitCheck);
    hideAndSneak_StageWorkClear();
}

const s16 hideAndSneak_SoundFiles[] = { -32160, -32159, -32158, 0, 0, 0 };
