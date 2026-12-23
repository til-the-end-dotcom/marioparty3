#include "common.h"
#include "pumpPumpAway.h"

extern PumpPumpAwayParachute pumpPumpAway_Parachute;
extern s32 pumpPumpAway_RecordLine;
extern s16 pumpPumpAway_RecordLineHeight;
extern s32 pumpPumpAway_SceneryStopped;
extern s32 pumpPumpAway_State;
extern s32 pumpPumpAway_StateStep;
extern s32 fontcolor;

void pumpPumpAway_Setup(void);

extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];

void pumpPumpAway_ExitWait(omObjData *obj);

extern PumpPumpAwayEntry pumpPumpAway_Entry[50];

extern s32 pumpPumpAway_Fade;
void pumpPumpAway_MainLandWait(omObjData *obj);

extern s32 pumpPumpAway_WaitTime;
void pumpPumpAway_MainLaunch(omObjData *obj);

void pumpPumpAway_GroundCreate(omObjData *);

void pumpPumpAway_Scenery1Create(omObjData *obj);

void pumpPumpAway_Scenery2Create(omObjData *obj);

void pumpPumpAway_FadeCreate(omObjData *);

void pumpPumpAway_HeightDispCreate(omObjData *);

void pumpPumpAway_ParachuteCreate(omObjData *obj);

void pumpPumpAway_RecordDispCreate(omObjData *);

void pumpPumpAway_RecordLineCreate(omObjData *);

void pumpPumpAway_MainResult(omObjData *obj);

void pumpPumpAway_MainStartWait(omObjData *obj);

void pumpPumpAway_MainRecordCheck(omObjData *obj);

extern PumpPumpAwayTank pumpPumpAway_Tank[2];

extern PumpPumpAwayPuff pumpPumpAway_Puff[20];

extern PumpPumpAwayMarker pumpPumpAway_Marker[2];
extern s16 pumpPumpAway_MarkerModel;

extern PumpPumpAwayFastFlyer pumpPumpAway_Flyer2[4];
extern s16 pumpPumpAway_Flyer2Model;

extern PumpPumpAwayPlayer pumpPumpAway_Player[4];

extern PumpPumpAwayPump pumpPumpAway_Pump[2];

extern PumpPumpAwayRocket pumpPumpAway_Rocket[2];

extern PumpPumpAwaySmoke pumpPumpAway_Smoke[2];

extern PumpPumpAwayFlyer pumpPumpAway_Flyer1[4];
extern s16 pumpPumpAway_Flyer1Model;

void pumpPumpAway_MainPump(omObjData *obj);

extern PumpPumpAwayDecor pumpPumpAway_Sway[6];
extern s16 pumpPumpAway_SwayModel;

extern PumpPumpAwayDecor pumpPumpAway_Pulse[6];
extern s16 pumpPumpAway_PulseModel;

void pumpPumpAway_PumpCreate(omObjData *);

void pumpPumpAway_TankCreate(omObjData *);

void pumpPumpAway_SmokeCreate(omObjData *);

void pumpPumpAway_PuffCreate(omObjData *obj);

void pumpPumpAway_RocketCreate(omObjData *);

void pumpPumpAway_MarkerCreate(omObjData *);

void pumpPumpAway_Flyer1Create(omObjData *);

void pumpPumpAway_Flyer2Create(omObjData *);

void pumpPumpAway_SwayCreate(omObjData *);

void pumpPumpAway_PulseCreate(omObjData *);

void pumpPumpAway_SkyCreate(omObjData *obj);

void pumpPumpAway_TeamFuelSet(void);

void pumpPumpAway_Scenery1Update(omObjData *obj);

void pumpPumpAway_Scenery2Update(omObjData *obj);

extern PumpPumpAwayHeightDisp pumpPumpAway_HeightDisp[2];

void pumpPumpAway_ObjectsAdd(void);
void pumpPumpAway_CameraInit(omObjData *obj);
void pumpPumpAway_StateUpdate(omObjData *obj);

extern s32 pumpPumpAway_StartTime;
void pumpPumpAway_MainPumpStart(omObjData *obj);

void pumpPumpAway_RocketIgnite(omObjData *obj);
void pumpPumpAway_RocketLaunchCheck(omObjData *obj);
void pumpPumpAway_RocketDoneUpdate(omObjData *obj);

void pumpPumpAway_WinnerSet(omObjData *);

s32 pumpPumpAway_RecordCheck(void);

void pumpPumpAway_SmokeFadeUpdate(omObjData *obj);

void pumpPumpAway_PuffAtRocket(omObjData *obj);

void pumpPumpAway_PumpAnimUpdate(omObjData *obj);

void pumpPumpAway_MarkerLowUpdate(omObjData *);
void pumpPumpAway_MarkerHighUpdate(omObjData *);

void pumpPumpAway_MainFlight(omObjData *);
extern s32 pumpPumpAway_FuelBoth;

extern s32 pumpPumpAway_Team0Count;
extern s32 pumpPumpAway_Team1Count;
extern s32 pumpPumpAway_TurnDelay;

void pumpPumpAway_PlayersAdd(void);

void pumpPumpAway_PuffUpdate(omObjData *);

extern s32 pumpPumpAway_Rocket0Landed;

void pumpPumpAway_ParachuteUpdate(omObjData *);

void pumpPumpAway_RocketEngineUpdate(omObjData *);
void pumpPumpAway_RocketSettleUpdate(omObjData *);
void pumpPumpAway_RocketLandUpdate(omObjData *);

void HuTexSizeGet(char *, void *);
void HuAudFXPanSet(s16, s32);
extern PumpSkyScroll pumpPumpAway_SkyAnim;
extern f32 pumpPumpAway_SkyScrollX;
extern f32 pumpPumpAway_SkyScrollY;
extern s32 pumpPumpAway_SkyColorNo;
void pumpPumpAway_SkyUpdate(omObjData *obj);

void HmfAnimTimeSet(s16, s16);

extern s16 D_800EC1B8_minigame;
extern u16 D_800EC280_minigame;
extern s16 D_800EBE28_minigame;
void pumpPumpAway_ViewCreate(void);
extern const s16 pumpPumpAway_PreloadCharFile[];

extern u16 pumpPumpAway_CameraDone;
void pumpPumpAway_VecToPolar(Vec *from, Vec *to, Vec *out);

extern MgCamDef pumpPumpAway_ViewTbl[];

void pumpPumpAway_Flyer2Update(omObjData *obj);
void pumpPumpAway_Flyer1Update(omObjData *obj);
void pumpPumpAway_SwayUpdate(omObjData *obj);
void pumpPumpAway_PulseUpdate(omObjData *obj);
void pumpPumpAway_SmokeUpdate(omObjData *obj);
extern Vec pumpPumpAway_SmokePos[];
extern f32 pumpPumpAway_MotionSpeed[];

extern f32 pumpPumpAway_PlayerPosY;

void pumpPumpAway_ComPumpInput(omObjData *obj);
void pumpPumpAway_PlayerPumpInput(omObjData *obj);
void pumpPumpAway_PlayerPumpMotion(omObjData *obj);
void pumpPumpAway_PlayerTurnUpdate(omObjData *obj);
void pumpPumpAway_PlayerFlightUpdate(omObjData *obj);
void pumpPumpAway_PlayerLandUpdate(omObjData *obj);
void pumpPumpAway_PlayerResultTurn(omObjData *obj);
void pumpPumpAway_PlayerWinUpdate(omObjData *obj);

Gfx **pumpPumpAway_GfxAlphaSet(Gfx **gfxp, u8 alpha);
extern u16 pumpPumpAway_HeightLabelPos[][2];
extern u16 pumpPumpAway_HeightDigitPos[][2];

void Hu3DMotionCopyAll(s16, s16);
s16 ModelReadTemp(s32);
void HmfAnimFlagSet(s16, s32, s32);
extern Vec pumpPumpAway_RocketPos[];
void pumpPumpAway_RocketUpdate(omObjData *obj);

extern PumpPumpAwayRecordDisp pumpPumpAway_RecordDisp;
void espScaleSet(u16, f32, f32);
void espAttrSet(u16, s32);
s32 pumpPumpAway_RecordSave(void);
void pumpPumpAway_RecordDigitsSet(omObjData *obj);
extern s16 pumpPumpAway_Record;
void pumpPumpAway_RecordDispUpdate(omObjData *obj);

extern f32 pumpPumpAway_Flyer2Height[];
extern s32 pumpPumpAway_PumpAnim2;
extern s32 pumpPumpAway_PumpAnim0;
extern Vec pumpPumpAway_PumpPos[];
void pumpPumpAway_PumpUpdate(omObjData *obj);
extern Vec pumpPumpAway_TankPos[];
void pumpPumpAway_GroundUpdate(omObjData *);
void pumpPumpAway_TankUpdate(omObjData *);
void HuMtxTransF(f32 *, f32, f32, f32);

Gfx **pumpPumpAway_GfxAlphaSet(Gfx **gfxp, u8 alpha);
extern u16 pumpPumpAway_HeightLabelPos[][2];
extern u16 pumpPumpAway_HeightDigitPos[][2];

void Hu3DMotionCopyAll(s16, s16);
s16 ModelReadTemp(s32);
void HmfAnimFlagSet(s16, s32, s32);
extern Vec pumpPumpAway_RocketPos[];
void pumpPumpAway_RocketUpdate(omObjData *obj);

void espScaleSet(u16, f32, f32);
void espAttrSet(u16, s32);
s32 pumpPumpAway_RecordSave(void);
void pumpPumpAway_RecordDigitsSet(omObjData *obj);
void pumpPumpAway_RecordDispUpdate(omObjData *obj);

extern f32 pumpPumpAway_Flyer2Height[];
extern s32 pumpPumpAway_PumpAnim2;
extern s32 pumpPumpAway_PumpAnim0;
extern Vec pumpPumpAway_PumpPos[];
void pumpPumpAway_PumpUpdate(omObjData *obj);

extern Vec pumpPumpAway_PlayerPos[];
void HuMtxTransF(f32 *, f32, f32, f32);

// Set up the overlay.
void pumpPumpAway_Init(void) {
    pumpPumpAway_Setup();
}

// Display list setup for drawing without transparency.
Gfx **pumpPumpAway_GfxSetupOpaque(Gfx **gfxp) {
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

// Display list setup for drawing with transparency.
Gfx **pumpPumpAway_GfxSetupFade(Gfx **gfxp) {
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

// Set the alpha of the next drawing.
Gfx **pumpPumpAway_GfxAlphaSet(Gfx **gfx, u8 alpha) {
    Gfx *g = *gfx;

    gDPSetPrimColor(g++, 0, 0, 255, 255, 255, alpha);
    *gfx = g;
    return gfx;
}

// Add to an angle and keep it in 0 to 360 degrees.
f32 pumpPumpAway_AngleAdd(f32 angle, f32 delta) {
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
s32 pumpPumpAway_Random(s32 limit) {
    return ((u32)((rand8() & 0xFF) * limit) >> 8) & 0xFF;
}

// Clear the object table.
void pumpPumpAway_EntryInit(void) {
    PumpPumpAwayEntry *work;
    u32 i;

    for (i = 0, work = pumpPumpAway_Entry; i < 50; i++, work++) {
        work->unk_00 = 0;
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
void pumpPumpAway_PadClear(s32 playerNo) {
    D_800CDA7C_main[GwPlayer[playerNo].pad] = 0;
    D_800D5558_main[GwPlayer[playerNo].pad] = 0;
    D_800CBB6E_main[GwPlayer[playerNo].pad] = 0;
    D_800D20A1_main[GwPlayer[playerNo].pad] = 0;
}

// Arc tangent in radians.
f32 pumpPumpAway_Atan(f32 x) {
    s32 region;
    s32 n;
    f32 t;

    if (x > 1.0f) {
        region = 1;
        x = 1.0f / x;
    } else if (x < -1.0f) {
        region = -1;
        x = 1.0f / x;
    } else {
        region = 0;
    }
    t = 0.0f;
    for (n = 6; n > 0; n--) {
        t = n * n * x * x / (n * 2 + 1 + t);
    }
    if (t != -1.0f) {
        if (region > 0) {
            return 1.5707963267948966 - x / (t + 1.0f);
        }
        if (region < 0) {
            return -1.5707963267948966 - x / (t + 1.0f);
        }
        return x / (t + 1.0f);
    }
    return 0.0f;
}

#define PP_IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define PP_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

// Distance, pitch and yaw from one point to another.
void pumpPumpAway_VecToPolar(Vec *from, Vec *to, Vec *out) {
    Vec d;
    Vec a;
    Vec b;
    f32 len;
    f32 yaw;
    f32 pitch;

    a.x = from->x;
    a.y = from->y;
    a.z = from->z;
    b.x = to->x;
    b.y = to->y;
    b.z = to->z;
    d.x = b.x - a.x;
    d.y = b.y - a.y;
    d.z = b.z - a.z;
    len = HuSqrtf(d.x * d.x + d.z * d.z);
    if (PP_IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        if (d.x != 0.0f && d.z != 0.0f) {
            yaw = pumpPumpAway_Atan(d.x / d.z) * 57.29577951308232;
        } else if (d.z == 0.0f) {
            yaw = (d.x >= 0.0f) ? 90.0f : 270.0f;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = pumpPumpAway_Atan(d.y / len) * 57.29577951308232;
        } else {
            pitch = 0.0f;
        }
        yaw = PP_WRAP360(yaw);
        pitch = PP_WRAP360(pitch + 90.0f);
    }
    if (PP_IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = HuSqrtf(d.y * d.y + len * len);
    out->z = yaw;
    out->x = len;
}

// Print debug text in a color.
void pumpPumpAway_DebugPrint(s32 x, s32 y, s8 *str, s32 color) {
    fontcolor = color & 0xFFFF;
    print8(x & 0xFFFF, y & 0xFFFF, str);
}

// Move the ground down and scale the rocket shadows.
void pumpPumpAway_GroundUpdate(omObjData *obj) {
    PumpPumpAwayRocket *first;
    PumpPumpAwayRocket *second;
    PumpPumpAwayRocket *slot;
    f32 dist;
    s32 i;

    switch (pumpPumpAway_State) {
        case 4:
            first = &pumpPumpAway_Rocket[0];
            second = &pumpPumpAway_Rocket[1];
            if (first->height - second->height > 0.0f) {
                obj->trans.y -= first->speed;
            } else {
                obj->trans.y -= second->speed;
            }
            if (obj->trans.y < -3000.0f) {
                obj->trans.y = -3000.0f;
            }
            break;
        case 6:
            if (pumpPumpAway_Fade < 2) {
                break;
            }
        case 7:
            obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
            break;
        case 0:
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 5:
            break;
    }
    for (i = 1; i < 3; i++) {
        slot = &pumpPumpAway_Rocket[i];
        dist = slot[-1].obj->trans.y - obj->trans.y - 200.0f;
        if ((dist > 1000.0f) | (dist < -100.0f)) {
            Hu3DModelAttrChange(obj->model[i], 4, 4);
        } else {
            Hu3DModelAttrChange(obj->model[i], 4, 0);
            dist = 3.0 - dist * 0.003;
            if (dist >= 3.0) {
                dist = 3.0f;
            }
        }
        Hu3DModelPosSet(obj->model[i], pumpPumpAway_RocketPos[i - 1].x, obj->trans.y + 1.0, pumpPumpAway_RocketPos[i - 1].z + 0.0f);
        Hu3DModelScaleSet(obj->model[i], dist, dist, dist);
    }
}

// Create the ground and the rocket shadows.
void pumpPumpAway_GroundCreate(omObjData *obj) {
    s32 i;

    obj->model[0] = ModelRead3(0x2E0000, 0x289);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    for (i = 1; i < 3; i++) {
        obj->model[i] = ModelRead(0, 0xC9);
        Hu3DModelObjAllAttrChange(obj->model[i], 0x80000000, 0);
        Hu3DModelRemakeStatic(obj->model[i]);
        Hu3DModelDynamicFree(obj->model[i]);
        HuMtxTransF(HmfModelData[obj->model[i]].mtx, 0.0f, 1.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[i], 3.0f, 3.0f, 3.0f);
        Hu3DModelPosSet(obj->model[i], pumpPumpAway_RocketPos[i - 1].x, obj->trans.y + 1.0, pumpPumpAway_RocketPos[i - 1].z + 0.0f);
    }
    obj->func = pumpPumpAway_GroundUpdate;
}

// Add the ground object.
void pumpPumpAway_GroundAdd(void) {
    omAddObj(200, 3, 0, -1, pumpPumpAway_GroundCreate);
}

// Move the mountains down as the rockets climb.
void pumpPumpAway_Scenery1Update(omObjData *obj) {
    PumpPumpAwayRocket *first;
    PumpPumpAwayRocket *second;
    f32 d;

    switch (pumpPumpAway_State) {
        case 4:
            first = &pumpPumpAway_Rocket[0];
            second = &pumpPumpAway_Rocket[1];
            if (first->height - second->height > 0.0f) {
                obj->trans.y -= first->speed * 0.9;
            } else {
                obj->trans.y -= second->speed * 0.9;
            }
            if (obj->trans.y < -3000.0f) {
                obj->trans.y = -3000.0f;
            }
            break;
        case 6:
            if (pumpPumpAway_Fade < 2) {
                break;
            }
        case 7:
            obj->trans.x = obj->trans.y = 0.0f;
            obj->trans.z = -1100.0f;
            break;
        case 0:
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 5:
            break;
    }
}

// Create the mountains.
void pumpPumpAway_Scenery1Create(omObjData *obj) {
    obj->model[0] = ModelRead3(0x2E0003, 0x289);
    obj->trans.x = obj->trans.y = 0.0f;
    obj->trans.z = -1100.0f;
    obj->func = pumpPumpAway_Scenery1Update;
}

// Add the mountain object.
void pumpPumpAway_Scenery1Add(void) {
    omAddObj(250, 1, 0, -1, pumpPumpAway_Scenery1Create);
}

// Move the layer of clouds behind them down, a little more slowly.
void pumpPumpAway_Scenery2Update(omObjData *obj) {
    PumpPumpAwayRocket *first;
    PumpPumpAwayRocket *second;
    f32 d;

    switch (pumpPumpAway_State) {
        case 4:
            first = &pumpPumpAway_Rocket[0];
            second = &pumpPumpAway_Rocket[1];
            if (first->height - second->height > 0.0f) {
                obj->trans.y -= first->speed * 0.8;
            } else {
                obj->trans.y -= second->speed * 0.8;
            }
            if (obj->trans.y < -3000.0f) {
                obj->trans.y = -3000.0f;
            }
            break;
        case 6:
            if (pumpPumpAway_Fade < 2) {
                break;
            }
        case 7:
            obj->trans.x = obj->trans.y = 0.0f;
            obj->trans.z = -1290.0f;
            break;
        case 0:
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 5:
            break;
    }
}

// Create the cloud layer.
void pumpPumpAway_Scenery2Create(omObjData *obj) {
    obj->model[0] = ModelRead3(0x2E0004, 0x289);
    obj->trans.x = obj->trans.y = 0.0f;
    obj->trans.z = -1290.0f;
    obj->func = pumpPumpAway_Scenery2Update;
}

// Add the cloud layer object.
void pumpPumpAway_Scenery2Add(void) {
    omAddObj(260, 1, 0, -1, pumpPumpAway_Scenery2Create);
}

typedef struct PumpSkyColor {
    /* 0x00 */ s32 r;
    /* 0x04 */ s32 g;
    /* 0x08 */ s32 b;
} PumpSkyColor;
extern PumpSkyColor pumpPumpAway_SkyColor[];
extern f32 pumpPumpAway_Rocket0Height;
extern u8 D_800D2008_main;
extern s32 D_800A178C_main[][6];
omObjData *CharVoicePlayPan(u32, s16);
extern u8 D_800D6A90_main;
void Hu3DModelObjTexScrollSet(s16, f32, f32, s32, s32, char *, s32);

// Color the sky from the height reached and scroll it.
void pumpPumpAway_SkyUpdate(omObjData *obj) {
    Vtx *v;
    u32 i;
    PumpPumpAwayRocket *first;
    PumpPumpAwayRocket *second;
    f32 h;
    f32 d;
    f32 fr;
    s32 lvl;
    s32 pad[2];
    HmfData *hmf;

    hmf = HmfModelData[obj->model[0]].hmf;
    v = hmf->unk44[D_800D2008_main];
    switch (pumpPumpAway_State) {
        case 0:
        case 1:
        case 2:
        case 3:
            i = 0;
            if (hmf->unk18 != 0) {
            loop0:
                if (i == 1 || i == 2) {
                    v->v.cn[0] = pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo + 1].r;
                    v->v.cn[1] = pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo + 1].g;
                    v->v.cn[2] = pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo + 1].b;
                } else {
                    v->v.cn[0] = pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo].r;
                    v->v.cn[1] = pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo].g;
                    v->v.cn[2] = pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo].b;
                }
                i++;
                v++;
                if (i < hmf->unk18)
                    goto loop0;
            }
            break;
        case 4:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            first = &pumpPumpAway_Rocket[0];
            second = &pumpPumpAway_Rocket[1];
            if (pumpPumpAway_Rocket0Height > second->height) {
                h = pumpPumpAway_Rocket0Height;
            } else {
                h = second->height;
            }
            lvl = h * 0.01;
            pumpPumpAway_SkyColorNo = lvl * 0.01;
            if ((omPauseChk() & 0xFFFF) + D_800D6A90_main == 0) {
                if (first->height - second->height > 0.0f) {
                    pumpPumpAway_SkyScrollX = first->height * 1.25e-05;
                    pumpPumpAway_SkyScrollY -= first->speed * 0.08;
                } else {
                    pumpPumpAway_SkyScrollX = second->height * 1.25e-05;
                    pumpPumpAway_SkyScrollY -= second->speed * 0.08;
                }
            }
            for (i = 0; i < hmf->unk18; i++, v++) {
                if (i == 1 || i == 2) {
                    d = pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo + 1].r - pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo].r;
                    fr = (pumpPumpAway_SkyColorNo + 1) * 100 - lvl;
                    d = d * (fr * 0.01);
                    v->v.cn[0] = pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo + 1].r - d;
                    d = pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo + 1].g - pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo].g;
                    fr = (pumpPumpAway_SkyColorNo + 1) * 100 - lvl;
                    d = d * (fr * 0.01);
                    v->v.cn[1] = pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo + 1].g - d;
                    d = pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo + 1].b - pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo].b;
                    fr = (pumpPumpAway_SkyColorNo + 1) * 100 - lvl;
                    d = d * (fr * 0.01);
                    v->v.cn[2] = pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo + 1].b - d;
                } else {
                    d = pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo + 2].r - pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo + 1].r;
                    fr = (pumpPumpAway_SkyColorNo + 2) * 100 - (h + 10000.0f) * 0.01;
                    d = d * (fr * 0.01);
                    v->v.cn[0] = pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo + 2].r - d;
                    d = pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo + 2].g - pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo + 1].g;
                    fr = (pumpPumpAway_SkyColorNo + 2) * 100 - (h + 10000.0f) * 0.01;
                    d = d * (fr * 0.01);
                    v->v.cn[1] = pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo + 2].g - d;
                    d = pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo + 2].b - pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo + 1].b;
                    fr = (pumpPumpAway_SkyColorNo + 2) * 100 - (h + 10000.0f) * 0.01;
                    d = d * (fr * 0.01);
                    v->v.cn[2] = pumpPumpAway_SkyColor[pumpPumpAway_SkyColorNo + 2].b - d;
                }
            }
        case 5:
            Hu3DModelObjTexScrollSet(obj->model[0], pumpPumpAway_SkyScrollY, pumpPumpAway_SkyScrollY, pumpPumpAway_SkyAnim.width, pumpPumpAway_SkyAnim.height, "dammy_0-sky_b_2", 0);
            break;
        case 6:
            if (pumpPumpAway_Fade < 2) {
                break;
            }
        case 7:
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            Hu3DModelAttrChange(obj->model[1], 4, 0);
            break;
    }
}

// Create the two sky models.
void pumpPumpAway_SkyCreate(omObjData *obj) {
    obj->model[0] = ModelRead3(0x2E0001, 0x289);
    obj->model[1] = ModelRead3(0x2E0002, 0x289);
    Hu3DModelObjAllAttrChange(obj->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    HuTexSizeGet("m213_back_DEF", (u8 *)&pumpPumpAway_SkyAnim);
    obj->trans.x = obj->trans.y = 0.0f;
    obj->trans.z = -1300.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    pumpPumpAway_SkyScrollX = 0.0f;
    pumpPumpAway_SkyScrollY = 0.0f;
    pumpPumpAway_SkyColorNo = 0;
    obj->func = pumpPumpAway_SkyUpdate;
}

// Add the sky object.
void pumpPumpAway_SkyAdd(void) {
    omSetStatBit(omAddObj(100, 2, 0, -1, pumpPumpAway_SkyCreate), 0xA0);
}

// Draw the full screen picture used to fade between scenes.
void pumpPumpAway_FadeDraw(Gfx **gfxp) {
    PumpFade *fade = (PumpFade *)&pumpPumpAway_Fade;
    Gfx *gfx;
    s32 i;
    s32 j;

    if (fade->state != -1) {
        if (fade->alpha < 255) {
            gfxp = pumpPumpAway_GfxSetupFade(gfxp);
            gfxp = pumpPumpAway_GfxAlphaSet(gfxp, fade->alpha);
        } else {
            gfxp = pumpPumpAway_GfxSetupOpaque(gfxp);
        }
        gfx = *gfxp;
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        gDPLoadTLUT_pal16(gfx++, 0, fade->tex->palette);
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                gDPLoadTextureTile_4b(gfx++, fade->tex->pixels, G_IM_FMT_CI, 64, 48, 0, 0, 64, 48, 0, 0, 0, 0, 0, 0, 0);
                gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 64 << 2, 48 << 2);
                gSPTextureRectangle(gfx++, (i * 64) << 2, (j * 48) << 2, ((i + 1) * 64) << 2, ((j + 1) * 48) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
            }
        }
        *gfxp = gfx;
    }
}

// Fade the picture in, hold it, then fade it out.
void pumpPumpAway_FadeUpdate(void) {
    PumpFade *f = (PumpFade *)&pumpPumpAway_Fade;

    if (f->state == -1) {
        return;
    }
    switch (f->state) {
        case 0:
            f->alpha = 0;
            break;
        case 1:
            f->alpha += 26;
            if (f->alpha >= 256) {
                f->alpha = 255;
                f->state = 2;
            }
            break;
        case 2:
            if (f->wait != 0) {
                f->wait--;
            } else {
                f->state = 3;
            }
            break;
        case 3:
            f->alpha -= 25;
            if (f->alpha < 30) {
                f->alpha = 0;
                f->state = 4;
            }
            break;
        case 4:
            f->alpha = 0;
            f->state = -1;
            break;
    }
}

// Load the picture used to fade between scenes.
void pumpPumpAway_FadeCreate(omObjData *obj) {
    PumpFade *f = (PumpFade *)&pumpPumpAway_Fade;

    f->sprite = espFileLoad(0x2E001E);
    f->tex = (PumpPumpAwayTexture *)HuSprResGet(f->sprite);
    f->model = ((s32(*)(s32, void (*)(Gfx **, s32, s32), u8))Hu3DHookFuncCreate)(0, pumpPumpAway_FadeDraw, 6);
    Hu3DModelCameraSet(f->model, 1);
    f->alpha = 0;
    f->state = -1;
    f->wait = 30;
    obj->func = pumpPumpAway_FadeUpdate;
}

// Add the fade object.
void pumpPumpAway_FadeAdd(void) {
    omAddObj(950, 1, 0, -1, pumpPumpAway_FadeCreate)->work[0] = 0;
}

// Start a puff above a pump.
void pumpPumpAway_PuffAtPump(omObjData *src) {
    PumpPumpAwayPuff *slot;
    s32 i;

    for (i = 0; i < 20; i++) {
        slot = &pumpPumpAway_Puff[i];
        if (slot->state == 0) {
            slot->state = 1;
            slot->obj->trans.x = src->trans.x;
            slot->obj->trans.y = src->trans.y + 50.0f;
            slot->obj->trans.z = src->trans.z + 50.0f;
            slot->speed = 0;
            return;
        }
    }
}

// Show a pump moving while its player pumps.
void pumpPumpAway_PumpAnimUpdate(omObjData *obj) {
    PumpPumpAwayPump *slot = &pumpPumpAway_Pump[obj->work[0]];
    PumpPumpAwayPlayer *player = &pumpPumpAway_Player[slot->player];

    Hu3DMotionTimeSet(obj->model[0], HmfModelData[player->obj->model[0]].unk40);
    if (player->pushNext != 0 && HmfModelData[obj->model[0]].unk40 <= 6.0f) {
        if (slot->timer != 0) {
            slot->timer--;
            return;
        }
        slot->toggle ^= 1;
        slot->timer = 1;
        HmfAnimTimeSet(obj->work[1], slot->toggle);
    } else {
        slot->timer = 0;
        HmfAnimTimeSet(obj->work[1], 0);
    }
}

// Per-frame pump update by state.
void pumpPumpAway_PumpUpdate(omObjData *obj) {
    PumpPumpAwayPump *slot = &pumpPumpAway_Pump[obj->work[0]];

    if (slot->state != -1) {
        switch (pumpPumpAway_State) {
            case 0:
            case 1:
            case 4:
                break;
            case 2:
                pumpPumpAway_PumpAnimUpdate(obj);
                break;
            case 3:
                if (slot->state == 0) {
                    pumpPumpAway_PuffAtPump(obj);
                    slot->state = 1;
                }
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                break;
        }
    }
}

// Create one pump and find its player.
void pumpPumpAway_PumpCreate(omObjData *obj) {
    PumpPumpAwayPump *slot;
    PumpPumpAwayPlayer *player;
    void *data;
    s32 i;

    obj->model[0] = ModelRead3(0x2E0005, 0x2A9);
    MotionRead(obj, 0, 0x2E0006);
    switch (obj->work[0]) {
        case 0:
        case 1:
            if (obj->work[0] == 0) {
                data = DataRead(0x2E0007);
                obj->work[1] = pumpPumpAway_PumpAnim0 = (s16)HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "m213_p1_DEF");
                HuMemMemoryFreePerm(data);
            } else {
                obj->work[1] = HmfAnimLink(HmfModelData[obj->model[0]].hmf, pumpPumpAway_PumpAnim0, 0, "m213_p1_DEF");
            }
        case 2:
        case 3:
            if (obj->work[0] == 2) {
                data = DataRead(0x2E0008);
                obj->work[1] = pumpPumpAway_PumpAnim2 = (s16)HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "m213_p1_DEF");
                HuMemMemoryFreePerm(data);
            } else {
                obj->work[1] = HmfAnimLink(HmfModelData[obj->model[0]].hmf, pumpPumpAway_PumpAnim2, 0, "m213_p1_DEF");
            }
            break;
    }
    HmfAnimTimeSet(obj->work[1], 0);
    HmfAnimFlagSet(obj->work[1], 1, 1);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    obj->trans.x = pumpPumpAway_PumpPos[obj->work[0]].x;
    obj->trans.y = pumpPumpAway_PumpPos[obj->work[0]].y;
    obj->trans.z = pumpPumpAway_PumpPos[obj->work[0]].z;
    obj->func = pumpPumpAway_PumpUpdate;
    slot = &pumpPumpAway_Pump[obj->work[0]];
    slot->state = 0;
    slot->timer = 0;
    slot->toggle = 0;
    for (i = 0; i < 4; i++) {
        player = &pumpPumpAway_Player[i];
        if (player->obj->work[3] == obj->work[0]) {
            break;
        }
    }
    slot->player = i;
}

// Add the four pumps.
void pumpPumpAway_PumpsAdd(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        omAddObj(0x1f4, 1, 1, -1, pumpPumpAway_PumpCreate)->work[0] = i;
    }
}

// Animate a team's tank and engine as fuel is pumped in.
void pumpPumpAway_TankFillUpdate(omObjData *obj) {
    PumpPumpAwayPlayer *team[2];
    PumpPumpAwayTank *tank = &pumpPumpAway_Tank[obj->work[0]];
    PumpPumpAwayRocket *rocket;
    s32 i;
    s32 count;
    s32 level;

    for (i = 0, count = 0; (i < 4) & (count < 2); i++) {
        team[count] = &pumpPumpAway_Player[i];
        if (GwPlayer[team[count]->obj->work[0]].group == obj->work[0]) {
            count++;
        }
    }
    switch (tank->step) {
        case 0:
            if (tank->fuel < team[0]->fuel + team[1]->fuel) {
                Hu3DMotionCopy(obj->model[0], obj->motion[0]);
                level = (team[0]->fuel + team[1]->fuel - tank->fuel) / 3;
                tank->fuel = team[0]->fuel + team[1]->fuel;
                tank->level = MIN(level, 9);
                Hu3DMotionSpeedSet(obj->model[0], pumpPumpAway_MotionSpeed[tank->level]);
                Hu3DMotionAttrChange(obj->model[0], 1, 0);
                tank->step = 1;
            } else {
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
            }
            break;
        case 1:
            if (HmfModelData[obj->model[0]].unk40 >= D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2) {
                Hu3DMotionCopy(obj->model[0], obj->motion[0]);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                tank->step = 0;
                rocket = &pumpPumpAway_Rocket[obj->work[0]];
                rocket->engineStep = 1;
                rocket->engineLevel = tank->level;
            }
            break;
    }
}

// Let the tank's motion finish after pumping.
void pumpPumpAway_TankStopUpdate(omObjData *obj) {
    PumpPumpAwayTank *tank = &pumpPumpAway_Tank[obj->work[0]];

    if (tank->step == 2) {
        if (HmfModelData[obj->model[0]].unk40 >= D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2) {
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            tank->step = 3;
        }
    } else if (tank->step != 3) {
        if (HmfModelData[obj->model[0]].unk40 != 0.0f) {
            if (HmfModelData[obj->model[0]].unk40 >= D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2) {
                Hu3DMotionCopy(obj->model[0], obj->motion[1]);
                Hu3DMotionAttrChange(obj->model[0], 2, 0);
                tank->step = 2;
            }
        } else {
            Hu3DMotionCopy(obj->model[0], obj->motion[1]);
            Hu3DMotionAttrChange(obj->model[0], 2, 0);
            tank->step = 2;
        }
    }
}

// Per-frame tank update by state.
void pumpPumpAway_TankUpdate(omObjData *obj) {
    if (pumpPumpAway_Tank[obj->work[0]].state != -1) {
        switch (pumpPumpAway_State) {
            case 0:
            case 1:
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionAttrChange(obj->model[0], 1, 1);
                break;
            case 2:
                pumpPumpAway_TankFillUpdate(obj);
                break;
            case 3:
                pumpPumpAway_TankStopUpdate(obj);
                break;
            case 4:
                break;
        }
    }
}

// Create one team's tank.
void pumpPumpAway_TankCreate(omObjData *obj) {
    PumpPumpAwayTank *tank;
    void *data;

    obj->model[0] = ModelRead3(0x2E0009, 0x289);
    MotionRead(obj, 0, 0x2E000A);
    MotionRead(obj, 1, 0x2E000B);
    if (obj->work[0] != 0) {
        data = DataRead(0x2E000C);
        obj->work[1] = (s16)HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "m213_hose_r_DEF");
        HmfAnimFlagSet(obj->work[1], 1, 1);
        HuMemMemoryFreePerm(data);
        Hu3DModelRemakeStatic(obj->model[0]);
        Hu3DModelDynamicFree(obj->model[0]);
    }
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    obj->trans.x = pumpPumpAway_TankPos[obj->work[0]].x;
    obj->trans.y = pumpPumpAway_TankPos[obj->work[0]].y;
    obj->trans.z = pumpPumpAway_TankPos[obj->work[0]].z;
    obj->func = pumpPumpAway_TankUpdate;
    tank = &pumpPumpAway_Tank[obj->work[0]];
    tank->state = 0;
    tank->step = 0;
    tank->level = 0;
    tank->fuel = 0;
}

// Add the two tanks.
void pumpPumpAway_TanksAdd(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        omAddObj(0x258, 1, 2, -1, pumpPumpAway_TankCreate)->work[0] = i;
    }
}

// Draw the labels of the height display.
void pumpPumpAway_HeightLabelDraw(Gfx **gfxp) {
    PumpPumpAwayHeightDisp *disp = &pumpPumpAway_HeightDisp[0];
    Gfx *gfx;
    s32 i;
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;

    if (disp->state != -1) {
        if (disp->alpha < 255) {
            gfxp = pumpPumpAway_GfxSetupFade(gfxp);
            gfxp = pumpPumpAway_GfxAlphaSet(gfxp, disp->alpha);
        } else {
            gfxp = pumpPumpAway_GfxSetupOpaque(gfxp);
        }
        gfx = *gfxp;
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        gDPLoadTLUT_pal16(gfx++, 0, disp->texture->palette);
        for (i = 0; i < 2; i++) {
            gDPLoadTextureTile_4b(gfx++, disp->texture->pixels, G_IM_FMT_CI, 64, 16, 0, 0, 64, 16, 0, 0, 0, 0, 0, 0, 0);
            gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 64 << 2, 16 << 2);
            x = pumpPumpAway_HeightLabelPos[i][0];
            y = pumpPumpAway_HeightLabelPos[i][1];
            x2 = x + 64;
            y2 = y + 16;
            gSPTextureRectangle(gfx++, x << 2, y << 2, x2 << 2, y2 << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        }
        *gfxp = gfx;
    }
}

// Draw the rolling digits of the height display.
void pumpPumpAway_HeightDigitDraw(Gfx **gfxp) {
    PumpPumpAwayHeightDisp *disp = &pumpPumpAway_HeightDisp[1];
    Gfx *gfx;
    s32 i;
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;

    if (disp->state != -1) {
        if (disp->alpha < 255) {
            gfxp = pumpPumpAway_GfxSetupFade(gfxp);
            gfxp = pumpPumpAway_GfxAlphaSet(gfxp, disp->alpha);
        } else {
            gfxp = pumpPumpAway_GfxSetupOpaque(gfxp);
        }
        gfx = *gfxp;
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        gDPLoadTLUT_pal16(gfx++, 0, disp->texture->palette);
        for (i = 0; i < 8; i++) {
            if ((i != 0) & (i != 4)) {
                gDPLoadTextureTile_4b(gfx++, disp->texture->pixels, G_IM_FMT_CI, 8, 0, 0, disp->digitPos[i], 8, disp->digitPos[i] + 10, 0, 0, 0, 0, 0, 0, 0);
                gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 8 << 2, 10 << 2);
                x = pumpPumpAway_HeightDigitPos[i][0];
                y = pumpPumpAway_HeightDigitPos[i][1];
                x2 = x + 8;
                y2 = y + 10;
                gSPTextureRectangle(gfx++, x << 2, y << 2, x2 << 2, y2 << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
            }
        }
        *gfxp = gfx;
    }
}

// Work out the digit positions from each rocket's height.
void pumpPumpAway_HeightDigitCalc(omObjData *obj) {
    s32 digit[4];
    PumpPumpAwayHeightDisp *disp;
    PumpPumpAwayRocket *slot;
    s32 i;
    s32 j;
    s32 height;

    for (i = 0; i < 2; i++) {
        disp = &pumpPumpAway_HeightDisp[1];
        slot = &pumpPumpAway_Rocket[i];
        height = slot->height / 10.0f;
        digit[0] = height / 10000;
        height %= 10000;
        digit[1] = height / 1000;
        height %= 1000;
        digit[2] = height / 100;
        height %= 100;
        digit[3] = height / 10;
        height %= 10;
        for (j = 0; j < 4; j++) {
            disp->digitPos[i * 4 + j] = 100 - digit[j] * 10;
            if (j == 3) {
                disp->digitPos[i * 4 + j] -= height;
            }
        }
        for (j = 3; j > 0; j--) {
            if (disp->digitPos[i * 4 + j] <= 10) {
                disp->digitPos[i * 4 + j - 1] -= 10 - disp->digitPos[i * 4 + j];
            }
        }
    }
}

// Fade the height display in during the flight.
void pumpPumpAway_HeightDispUpdate(omObjData *obj) {
    PumpPumpAwayHeightDisp *disp;
    s32 i;

    for (i = 0; i < 2; i++) {
        disp = &pumpPumpAway_HeightDisp[i];
        if (disp->state == -1) {
            return;
        }
    }
    pumpPumpAway_HeightDigitCalc(obj);
    switch (obj->work[0]) {
        case 0:
            if (pumpPumpAway_State < 4) {
                for (i = 0; i < 2; i++) {
                    disp = &pumpPumpAway_HeightDisp[i];
                    disp->alpha = 0;
                }
            } else {
                obj->work[0] = 1;
            }
            break;
        case 1:
            for (i = 0; i < 2; i++) {
                disp = &pumpPumpAway_HeightDisp[i];
                disp->alpha += 25;
                if (disp->alpha >= 255) {
                    disp->alpha = 255;
                    obj->work[0] = 2;
                }
            }
            break;
        case 2:
            for (i = 0; i < 2; i++) {
                disp = &pumpPumpAway_HeightDisp[i];
                disp->alpha = 255;
            }
            break;
    }
}

// Load the height display.
void pumpPumpAway_HeightDispCreate(omObjData *obj) {
    PumpPumpAwayHeightDisp *disp = &pumpPumpAway_HeightDisp[0];
    s32 i;

    disp->file = espFileLoad(0x2E0015);
    disp->texture = (PumpPumpAwayTexture *)HuSprResGet(disp->file);
    disp->model = ((s32(*)(s32, void (*)(Gfx **, s32, s32), u8))Hu3DHookFuncCreate)(0, pumpPumpAway_HeightLabelDraw, 2);
    Hu3DModelCameraSet(disp->model, 1);
    disp->alpha = 0;
    disp->state = 0;
    disp++;
    disp->file = espFileLoad(0x2E0016);
    disp->texture = (PumpPumpAwayTexture *)HuSprResGet(disp->file);
    disp->model = ((s32(*)(s32, void (*)(Gfx **, s32, s32), u8))Hu3DHookFuncCreate)(0, pumpPumpAway_HeightDigitDraw, 2);
    Hu3DModelCameraSet(disp->model, 1);
    disp->alpha = 0;
    disp->state = 0;
    obj->func = pumpPumpAway_HeightDispUpdate;
    for (i = 0; i < 8; i++) {
        disp->digitPos[i] = 100;
    }
}

// Add the height display object.
void pumpPumpAway_HeightDispAdd(void) {
    omAddObj(900, 2, 0, -1, pumpPumpAway_HeightDispCreate)->work[0] = 0;
}

// Move and fade the launch smoke.
void pumpPumpAway_SmokeFadeUpdate(omObjData *obj) {
    PumpPumpAwaySmoke *slot = &pumpPumpAway_Smoke[obj->work[0]];
    PumpPumpAwayRocket *first;
    PumpPumpAwayRocket *second;

    switch (slot->state) {
        case 0:
            break;
        case 1:
            Hu3DMotionCopy(obj->model[0], obj->motion[0]);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            Hu3DMotionAttrChange(obj->model[0], 1, 0);
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            slot->state = 3;
            break;
        case 2:
            Hu3DMotionCopy(obj->model[1], obj->motion[1]);
            Hu3DMotionTimeSet(obj->model[1], 0.0f);
            Hu3DMotionSpeedSet(obj->model[1], 0.5f);
            Hu3DMotionAttrChange(obj->model[1], 1, 0);
            Hu3DModelAttrChange(obj->model[1], 4, 0);
            slot->state = 4;
            break;
        case 3:
            first = &pumpPumpAway_Rocket[0];
            second = &pumpPumpAway_Rocket[1];
            if (first->height - second->height > 0.0f) {
                obj->trans.y -= first->speed;
            } else {
                obj->trans.y -= second->speed;
            }
            if (obj->trans.y < -3000.0f) {
                obj->trans.y = -3000.0f;
            }
            slot->alpha -= 8;
            if (slot->alpha > 0) {
                Hu3DModelTPLvlSet(obj->model[0], slot->alpha);
            } else {
                Hu3DMotionAttrChange(obj->model[0], 1, 1);
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                slot->alpha = 0xFF;
                slot->state = 0;
            }
            break;
        case 4:
            slot->alpha -= 5;
            if (slot->alpha > 0) {
                Hu3DModelTPLvlSet(obj->model[1], slot->alpha);
            } else {
                Hu3DMotionAttrChange(obj->model[1], 1, 1);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                slot->alpha = 0xFF;
                slot->state = 0;
            }
            break;
    }
}

// Per-frame smoke update by state.
void pumpPumpAway_SmokeUpdate(omObjData *obj) {
    if (pumpPumpAway_Smoke[obj->work[0]].state != -1) {
        switch (pumpPumpAway_State) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 5:
            case 6:
                break;
            case 4:
            case 7:
                pumpPumpAway_SmokeFadeUpdate(obj);
                break;
        }
    }
}

// Create one rocket's smoke.
void pumpPumpAway_SmokeCreate(omObjData *obj) {
    PumpPumpAwaySmoke *slot;

    obj->model[0] = ModelRead3(0x2E0017, 0x289);
    obj->model[1] = ModelRead3(0x2E0019, 0x289);
    MotionRead(obj, 0, 0x2E0018);
    MotionRead(obj, 1, 0x2E001A);
    Hu3DModelColorChangeInit(obj->model[0]);
    Hu3DModelTPLvlSet(obj->model[0], 0xFF);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionTimeSet(obj->model[0], 0.0f);
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DModelColorChangeInit(obj->model[1]);
    Hu3DModelTPLvlSet(obj->model[1], 0xFF);
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionTimeSet(obj->model[1], 0.0f);
    Hu3DMotionAttrChange(obj->model[1], 1, 1);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->trans.x = pumpPumpAway_SmokePos[obj->work[0]].x;
    obj->trans.y = pumpPumpAway_SmokePos[obj->work[0]].y;
    obj->trans.z = pumpPumpAway_SmokePos[obj->work[0]].z;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->func = pumpPumpAway_SmokeUpdate;
    slot = &pumpPumpAway_Smoke[obj->work[0]];
    slot->state = 0;
    slot->alpha = 0xFF;
}

// Add the two smoke objects.
void pumpPumpAway_SmokeAdd(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        omAddObj(0x2ee, 1, 2, -1, pumpPumpAway_SmokeCreate)->work[0] = i;
    }
}

extern s16 pumpPumpAway_ParachuteSwingDir;
extern s16 pumpPumpAway_ParachuteSoundPlayed;

// Open the parachute over a rocket and swing it down.
void pumpPumpAway_ParachuteSwingUpdate(omObjData *obj) {
    PumpPumpAwayParachute *parachute = &pumpPumpAway_Parachute;
    PumpPumpAwayRocket *slot = &pumpPumpAway_Rocket[parachute->side];
    s16 snd;

    switch (parachute->state) {
        case 0:
            break;
        case 1:
            Hu3DMotionCopy(obj->model[0], obj->motion[0]);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            Hu3DMotionAttrChange(obj->model[0], 1, 0);
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            obj->trans.x = slot->obj->trans.x;
            obj->trans.y = slot->obj->trans.y + 200.0f;
            obj->trans.z = slot->obj->trans.z;
            parachute->state = 3;
            break;
        case 2:
            Hu3DMotionCopy(obj->model[0], obj->motion[1]);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            Hu3DMotionAttrChange(obj->model[0], 1, 0);
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            obj->trans.x = slot->obj->trans.x;
            obj->trans.y = slot->obj->trans.y + 200.0f;
            obj->trans.z = slot->obj->trans.z;
            parachute->state = 3;
            break;
        case 3:
            if (HmfModelData[obj->model[0]].unk40 >= 16.0f && pumpPumpAway_ParachuteSoundPlayed == 0) {
                snd = HuAudFXPlay(0x363);
                if (slot->obj->work[0] != 0) {
                    HuAudFXPanSet(snd, 0x60);
                } else {
                    HuAudFXPanSet(snd, 0x20);
                }
                pumpPumpAway_ParachuteSoundPlayed = 1;
            }
            obj->trans.y = slot->obj->trans.y + 200.0f;
            if (slot->landed == 2) {
                parachute->state = 4;
                break;
            }
            if (pumpPumpAway_ParachuteSwingDir != 0) {
                if (parachute->angle <= 175.0f) {
                    parachute->angle = 175.0f;
                    pumpPumpAway_ParachuteSwingDir ^= 1;
                } else {
                    parachute->angle = PP_WRAP360(parachute->angle - 0.5);
                }
            } else {
                if (parachute->angle >= 185.0f) {
                    parachute->angle = 185.0f;
                    pumpPumpAway_ParachuteSwingDir ^= 1;
                } else {
                    parachute->angle = PP_WRAP360(parachute->angle + 0.5);
                }
            }
            obj->rot.z = PP_WRAP360(parachute->angle + 180.0f);
            slot->obj->trans.x = obj->trans.x - sindf(parachute->angle) * 200.0f;
            slot->obj->trans.y = cosdf(parachute->angle) * 200.0f + obj->trans.y;
            break;
    }
}

// Play the parachute's second motion after landing.
void pumpPumpAway_ParachuteLandUpdate(omObjData *obj) {
    PumpPumpAwayParachute *parachute = &pumpPumpAway_Parachute;
    PumpPumpAwayRocket *slot;
    slot = &pumpPumpAway_Rocket[parachute->side];

    if (parachute->state == 4) {
        Hu3DMotionCopy(obj->model[0], obj->motion[1]);
        Hu3DMotionTimeSet(obj->model[0], 0.0f);
        Hu3DMotionAttrChange(obj->model[0], 1, 0);
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        obj->trans.x = slot->obj->trans.x;
        obj->trans.y = slot->obj->trans.y + 200.0f;
        obj->trans.z = slot->obj->trans.z;
        parachute->state = 5;
    }
}

void pumpPumpAway_ParachuteSwingUpdate(omObjData *obj);
void pumpPumpAway_ParachuteLandUpdate(omObjData *obj);

// Per-frame parachute update by state.
void pumpPumpAway_ParachuteUpdate(omObjData *obj) {
    PumpPumpAwayParachute *parachute = &pumpPumpAway_Parachute;

    if (parachute->state != -1) {
        switch (pumpPumpAway_State) {
            case 0:
            case 1:
            case 2:
            case 3:
                break;
            case 4:
            case 5:
            case 6:
            case 7:
                if (parachute->state < 4) {
                    pumpPumpAway_ParachuteSwingUpdate(obj);
                    break;
                }
            case 8:
                pumpPumpAway_ParachuteLandUpdate(obj);
                break;
        }
    }
}

// Create the parachute, hidden.
void pumpPumpAway_ParachuteCreate(omObjData *obj) {
    PumpPumpAwayParachute *parachute = &pumpPumpAway_Parachute;

    obj->model[0] = ModelRead3(0x2E001B, 0x1689);
    MotionRead(obj, 0, 0x2E001C);
    MotionRead(obj, 1, 0x2E001D);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionTimeSet(obj->model[0], 0.0f);
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->func = pumpPumpAway_ParachuteUpdate;
    parachute->state = 0;
    parachute->side = -1;
    parachute->angle = 180.0f;
    parachute->obj = obj;
}

// Add the parachute object.
void pumpPumpAway_ParachuteAdd(void) {
    omAddObj(740, 1, 2, -1, pumpPumpAway_ParachuteCreate)->work[0] = 0;
}

// Start a puff below a rocket.
void pumpPumpAway_PuffAtRocket(omObjData *obj) {
    PumpPumpAwayPuff *slot;
    PumpPumpAwayRocket *rocket;
    s32 i;

    for (i = 0; i < 20; i++) {
        slot = &pumpPumpAway_Puff[i];
        if (slot->state == 0) {
            rocket = &pumpPumpAway_Rocket[obj->work[0]];
            slot->state = 1;
            slot->obj->trans.x = obj->trans.x;
            slot->obj->trans.y = obj->trans.y - 200.0f;
            slot->obj->trans.z = obj->trans.z;
            slot->speed = rocket->speed * 0.6;
            return;
        }
    }
}

// Sink, grow and fade one puff.
void pumpPumpAway_PuffUpdate(omObjData *obj) {
    PumpPumpAwayPuff *slot = &pumpPumpAway_Puff[obj->work[0]];

    if (slot->state == -1) {
        return;
    }
    switch (slot->state) {
        case 0:
            break;
        case 1:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            slot->state = 2;
            break;
        case 2:
            slot->alpha -= 25;
            if (slot->alpha > 0) {
                Hu3DModelTPLvlSet(obj->model[0], slot->alpha);
                obj->trans.y -= slot->speed * slot->speed;
                obj->scale.x += 0.1;
                obj->scale.y += 0.1;
                obj->scale.z += 0.1;
            } else {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                slot->alpha = 0xFF;
                slot->speed = 0.0f;
                slot->state = 0;
                obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
            }
            break;
    }
}

// Create one puff, hidden.
void pumpPumpAway_PuffCreate(omObjData *obj) {
    PumpPumpAwayPuff *slot;

    obj->model[0] = ModelRead3(0x2E0013, 0x289);
    Hu3DModelColorChangeInit(obj->model[0]);
    Hu3DModelTPLvlSet(obj->model[0], 0xFF);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->func = pumpPumpAway_PuffUpdate;
    slot = &pumpPumpAway_Puff[obj->work[0]];
    slot->state = 0;
    slot->alpha = 0xFF;
    slot->speed = 0.0f;
    slot->obj = obj;
}

// Add the fourteen puff objects.
void pumpPumpAway_PuffsAdd(void) {
    s32 i;

    for (i = 0; i < 14; i++) {
        omAddObj(0x2f8, 1, 0, -1, pumpPumpAway_PuffCreate)->work[0] = i;
    }
}

// Play a rocket's engine motion while pumping.
void pumpPumpAway_RocketEngineUpdate(omObjData *obj) {
    PumpPumpAwayRocket *slot = &pumpPumpAway_Rocket[obj->work[0]];
    s16 snd;

    switch (slot->engineStep) {
        case 0:
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            break;
        case 1:
            Hu3DMotionCopy(obj->model[0], obj->motion[0]);
            Hu3DMotionSpeedSet(obj->model[0], pumpPumpAway_MotionSpeed[slot->engineLevel]);
            Hu3DMotionAttrChange(obj->model[0], 1, 0);
            Hu3DMotionAttrChange(obj->model[0], 4, 0);
            slot->engineStep = 2;
            snd = HuAudFXPlay(0x362);
            if (obj->work[0] != 0) {
                HuAudFXPanSet(snd, 0x60);
            } else {
                HuAudFXPanSet(snd, 0x20);
            }
            break;
        case 2:
            if (HmfModelData[obj->model[0]].unk40 >= D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2) {
                Hu3DMotionCopy(obj->model[0], obj->motion[0]);
                Hu3DMotionTimeSet(obj->model[0], D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2);
                Hu3DMotionSpeedSet(obj->model[0], pumpPumpAway_MotionSpeed[slot->engineLevel]);
                Hu3DMotionAttrChange(obj->model[0], 4, 4);
                slot->engineStep = 3;
            }
            break;
        case 3:
            if (HmfModelData[obj->model[0]].unk40 <= 2.0f) {
                Hu3DMotionCopy(obj->model[0], obj->motion[0]);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                slot->engineStep = 0;
            }
            break;
    }
}

// Let the engine motion come to rest after pumping.
void pumpPumpAway_RocketSettleUpdate(omObjData *obj) {
    PumpPumpAwayRocket *slot = &pumpPumpAway_Rocket[obj->work[0]];

    switch (slot->engineStep) {
        case 2:
            if (HmfModelData[obj->model[0]].unk40 >= D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2) {
                Hu3DMotionCopy(obj->model[0], obj->motion[0]);
                Hu3DMotionTimeSet(obj->model[0], D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2);
                Hu3DMotionSpeedSet(obj->model[0], pumpPumpAway_MotionSpeed[slot->engineLevel]);
                Hu3DMotionAttrChange(obj->model[0], 4, 4);
                slot->engineStep = 3;
            }
            break;
        case 3:
            if (HmfModelData[obj->model[0]].unk40 <= 2.0f) {
                Hu3DMotionCopy(obj->model[0], obj->motion[0]);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionAttrChange(obj->model[0], 4, 0);
                Hu3DMotionAttrChange(obj->model[0], 1, 1);
                slot->engineStep = 0;
            }
            break;
        default:
            Hu3DMotionCopy(obj->model[0], obj->motion[0]);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            Hu3DMotionAttrChange(obj->model[0], 1, 1);
            slot->engineStep = 3;
            break;
    }
}

// Start a rocket and its smoke.
void pumpPumpAway_RocketIgnite(omObjData *obj) {
    s32 i = obj->work[0];
    PumpPumpAwayRocket *slot = &pumpPumpAway_Rocket[i];

    pumpPumpAway_Smoke[i].state = slot->state = 1;
    if (obj->work[0] == 0) {
        HuAudFXPlay(0x35F);
    }
}

// Make a puff every 300 units of climb.
void pumpPumpAway_RocketPuffCheck(omObjData *obj) {
    PumpPumpAwayRocket *slot = &pumpPumpAway_Rocket[obj->work[0]];

    if (slot->height - slot->puffHeight > 300.0f) {
        pumpPumpAway_PuffAtRocket(obj);
        slot->puffHeight = slot->height;
    }
}

// Stop bringing new scenery into view.
void pumpPumpAway_SceneryStop(void) {
    PumpPumpAwayMarker *marker;
    PumpPumpAwayFlyer *flyer;
    PumpPumpAwayFastFlyer *fastFlyer;
    PumpPumpAwayDecor *decor;
    s32 i;

    for (i = 0; i < 2; i++) {
        marker = &pumpPumpAway_Marker[i];
        marker->stopped = 1;
    }
    pumpPumpAway_SceneryStopped = 1;
    for (i = 0; i < 4; i++) {
        flyer = &pumpPumpAway_Flyer1[i];
        flyer->stopped = 1;
    }
    for (i = 0; i < 4; i++) {
        fastFlyer = &pumpPumpAway_Flyer2[i];
        fastFlyer->stopped = 1;
    }
    for (i = 0; i < 6; i++) {
        decor = &pumpPumpAway_Sway[i];
        decor->stopped = 1;
    }
    for (i = 0; i < 6; i++) {
        decor = &pumpPumpAway_Pulse[i];
        decor->stopped = 1;
    }
}

extern s16 pumpPumpAway_ParachuteWait;
extern s16 pumpPumpAway_ParachuteGiven;
extern s32 pumpPumpAway_FallSoundPlayed;
void pumpPumpAway_RocketPuffCheck(omObjData *obj);
void pumpPumpAway_SceneryStop(void);

#define PUMP_WRAP(a) ((a) >= 360.0f ? (a) - 360.0f : (a) < 0.0f ? (a) + 360.0f \
                                                                : (a))

// Climb while fuel lasts, then slow down and fall or open the parachute.
void pumpPumpAway_RocketFly(omObjData *obj) {
    PumpPumpAwayRocket *slot = &pumpPumpAway_Rocket[obj->work[0]];
    f32 a;
    s16 snd;
    PumpPumpAwayParachute *parachute;

    switch (slot->flyStep) {
        case 0:
            if (slot->height < 2000.0f) {
                slot->speed += 0.2;
                slot->height = slot->speed * slot->speed + slot->height;
            } else {
                slot->height = slot->speed * slot->speed + slot->height;
                slot->flyStep = 1;
                slot->wobbleAngle = (u8)(rand8() % 7) * 15;
            }
            pumpPumpAway_RocketPuffCheck(obj);
            break;
        case 1:
            slot->speed = 10.6f;
            slot->height = slot->speed * slot->speed + slot->height;
            if (--slot->fuel <= 0) {
                slot->fuel = 0;
                if (pumpPumpAway_Rocket[obj->work[0] ^ 1].fuel == 0) {
                    slot->flyStep = 3;
                } else {
                    slot->flyStep = 2;
                }
            } else if (slot->fuel < 20) {
                obj->trans.y -= slot->centerStep;
            } else {
                a = PUMP_WRAP(slot->wobbleAngle + (u8)(rand8() % 10));
                slot->wobbleAngle = a;
                obj->trans.y += sindf(a) * 3.0;
                slot->centerStep = (obj->trans.y - 200.0f) * 0.05;
            }
            pumpPumpAway_RocketPuffCheck(obj);
            break;
        case 2:
            if (slot->speed > 0.0f) {
                slot->speed -= 0.4;
                slot->height = slot->speed * slot->speed + slot->height;
                if (slot->speed <= 0.0f) {
                    slot->height = (f32)(101 - (s32)slot->height % 100) + slot->height;
                }
                pumpPumpAway_RocketPuffCheck(obj);
                break;
            }
            if (pumpPumpAway_FallSoundPlayed == 0 && slot->speed < -1.2) {
                snd = HuAudFXPlay(0x360);
                if (obj->work[0] != 0) {
                    HuAudFXPanSet(snd, 0x60);
                } else {
                    HuAudFXPanSet(snd, 0x20);
                }
                pumpPumpAway_FallSoundPlayed = 1;
            }
            if (obj->trans.y < -200.0f) {
                slot->landed = 1;
            }
            if (obj->trans.y <= -3000.0f) {
                obj->trans.y = -3000.0f;
            } else {
                obj->trans.y -= slot->speed * slot->speed;
                slot->speed -= 0.2;
            }
            break;
        case 3:
            if (slot->speed > 0.0f) {
                slot->speed -= 0.3;
                slot->height = slot->speed * slot->speed + slot->height;
                if (slot->speed <= 0.0f) {
                    slot->height = (f32)(101 - (s32)slot->height % 100) + slot->height;
                    pumpPumpAway_SceneryStop();
                }
                pumpPumpAway_RocketPuffCheck(obj);
                break;
            }
            slot->flyStep = 10;
            break;
        case 10:
            if (obj->trans.y < 0.0f) {
                slot->landed = 1;
            }
            if (pumpPumpAway_ParachuteWait <= 0) {
                if (pumpPumpAway_ParachuteGiven == 0) {
                    parachute = &pumpPumpAway_Parachute;
                    parachute->state = 1;
                    parachute->side = obj->work[0];
                    obj->trans.y -= slot->speed * slot->speed;
                    slot->speed = -2.0f;
                    pumpPumpAway_ParachuteGiven = 1;
                } else {
                    obj->trans.y -= slot->speed * slot->speed;
                    parachute = &pumpPumpAway_Parachute;
                    obj->rot.z = PUMP_WRAP(parachute->angle + 180.0f);
                }
            } else {
                pumpPumpAway_ParachuteWait--;
                obj->trans.y -= slot->speed * slot->speed;
                slot->speed -= 0.2;
            }
            break;
    }
    if (pumpPumpAway_Fade >= 2) {
        obj->trans.y = 2000.0f;
    }
}

// A rocket without fuel does not leave the ground.
void pumpPumpAway_RocketLaunchCheck(omObjData *obj) {
    PumpPumpAwayRocket *slot = &pumpPumpAway_Rocket[obj->work[0]];

    if (slot->fuel == 0 && slot->height == 0.0f) {
        slot->state = 99;
        slot->landed = 2;
    } else {
        pumpPumpAway_RocketFly(obj);
    }
}

// Move a rocket that is out of the contest off the screen.
void pumpPumpAway_RocketDoneUpdate(omObjData *obj) {
    s32 i = obj->work[0];
    PumpPumpAwayRocket *slots = pumpPumpAway_Rocket;
    PumpPumpAwayRocket *slot = &slots[i ^ 1];

    if (pumpPumpAway_State < 6) {
        obj->trans.y -= slot->speed;
        if (obj->trans.y < -2800.0f) {
            obj->trans.y = -2800.0f;
        }
    } else if (pumpPumpAway_Fade >= 2) {
        obj->trans.y = 200.0f;
    }
}

// Per-frame rocket update during the flight.
void pumpPumpAway_RocketFlightUpdate(omObjData *obj) {
    switch (pumpPumpAway_Rocket[obj->work[0]].state) {
        case 0:
            pumpPumpAway_RocketIgnite(obj);
            break;
        case 1:
            pumpPumpAway_RocketLaunchCheck(obj);
            break;
        case 99:
            pumpPumpAway_RocketDoneUpdate(obj);
            break;
    }
}

// Place the rockets for the landing scene.
void pumpPumpAway_RocketLandSetup(omObjData *obj) {
    PumpPumpAwayRocket *slot = &pumpPumpAway_Rocket[obj->work[0]];

    if (slot->state == 99) {
        obj->trans.y = 200.0f;
    } else if (slot->flyStep == 2) {
        obj->trans.y = 950.0f;
        slot->landStep = 20;
    } else if (slot->flyStep == 10) {
        obj->trans.y = 1000.0f;
        obj->rot.z = 0.0f;
        slot->landStep = 10;
    }
}

// Bring a rocket down, softly with the parachute or hard without.
void pumpPumpAway_RocketLandUpdate(omObjData *obj) {
    PumpPumpAwayRocket *slot = &pumpPumpAway_Rocket[obj->work[0]];
    PumpPumpAwayParachute *parachute;
    PumpPumpAwayPlayerView *p;
    s16 sfx;
    s32 i;

    switch (slot->landStep) {
        case 10:
            obj->trans.y = 1010.0f;
            slot->landStep = 11;
            break;
        case 11:
            parachute = &pumpPumpAway_Parachute;
            obj->rot.z = PUMP_WRAP(parachute->angle + 180.0f);
            obj->trans.y -= 10.0f;
            if (obj->trans.y <= 200.0f) {
                obj->trans.y = 200.0f;
                slot->landed = 2;
                slot->landStep = 12;
            }
            break;
        case 20:
            obj->trans.y = 1000.0f;
            obj->rot.z = 180.0f;
            slot->landStep = 21;
            break;
        case 21:
            obj->trans.y -= 50.0f;
            if (obj->trans.y <= 250.0f) {
                pumpPumpAway_Smoke[obj->work[0]].state = 2;
                slot->landStep = 22;
                sfx = HuAudFXPlay(0x361);
                if (obj->work[0] != 0) {
                    HuAudFXPanSet(sfx, 0x60);
                } else {
                    HuAudFXPanSet(sfx, 0x20);
                }
                for (i = 0; i < 4; i++) {
                    p = &((PumpPumpAwayPlayerView *)pumpPumpAway_Player)[i];
                    if (p->id != -1) {
                        if (p->obj->work[1] == obj->work[0]) {
                            if (p->isCom == 0) {
                                omVibrate((s16)p->obj->work[0], 2, 2, 20);
                            }
                        } else if (p->isCom == 0) {
                            omVibrate((s16)p->obj->work[0], 10, 0, 10);
                        }
                    }
                }
            }
            break;
        case 22:
            obj->trans.y -= 50.0f;
            if (obj->trans.y <= 100.0f) {
                obj->trans.y = 100.0f;
                slot->landed = 2;
                slot->landStep = 23;
            }
            break;
    }
}

// Per-frame rocket update by state.
void pumpPumpAway_RocketUpdate(omObjData *obj) {
    PumpPumpAwayRocketHead *slot = (PumpPumpAwayRocketHead *)&pumpPumpAway_Rocket[obj->work[0]];

    if (slot->id != -1) {
        switch (pumpPumpAway_State) {
            case 0:
            case 1:
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionAttrChange(obj->model[0], 1, 1);
                break;
            case 2:
                pumpPumpAway_RocketEngineUpdate(obj);
                break;
            case 3:
                pumpPumpAway_RocketSettleUpdate(obj);
                break;
            case 4:
            case 5:
            case 6:
                pumpPumpAway_RocketFlightUpdate(obj);
                break;
            case 7:
                if (slot->landStep == 0) {
                    pumpPumpAway_RocketLandSetup(obj);
                } else {
                    pumpPumpAway_RocketLandUpdate(obj);
                }
                break;
        }
    }
}

// Create one team's rocket and clear its values.
void pumpPumpAway_RocketCreate(omObjData *obj) {
    void *data;
    PumpPumpAwayRocket *slot;

    obj->model[0] = ModelRead3(0x2E000D, 0x4022A9);
    obj->motion[0] = ModelReadTemp(0x2E000E);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    Hu3DMotionCopyAll(obj->model[0], obj->motion[0]);
    Hu3DModelDynamicFree(obj->motion[0]);
    if (obj->work[0] != 0) {
        data = DataRead(0x2E000F);
        obj->work[1] = (s16)HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "m213_roket_r00_DEF");
        HmfAnimFlagSet(obj->work[1], 1, 1);
        HuMemMemoryFreePerm(data);
        data = DataRead(0x2E0010);
        obj->work[2] = (s16)HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "m213_roket_r01_DEF");
        HmfAnimFlagSet(obj->work[2], 1, 1);
        HuMemMemoryFreePerm(data);
        Hu3DModelRemakeStatic(obj->model[0]);
        Hu3DModelDynamicFree(obj->model[0]);
    }
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 0);
    obj->trans.x = pumpPumpAway_RocketPos[obj->work[0]].x;
    obj->trans.y = pumpPumpAway_RocketPos[obj->work[0]].y;
    obj->trans.z = pumpPumpAway_RocketPos[obj->work[0]].z;
    obj->func = pumpPumpAway_RocketUpdate;
    slot = &pumpPumpAway_Rocket[obj->work[0]];
    slot->state = 0;
    slot->flyStep = 0;
    slot->landStep = 0;
    slot->engineStep = 0;
    slot->engineLevel = 0;
    slot->fuel = 0;
    slot->height = 0.0f;
    slot->puffHeight = 0.0f;
    slot->speed = 0.0f;
    slot->landed = 0;
    slot->wobbleAngle = 0.0f;
    slot->obj = obj;
}

// Add the two rockets.
void pumpPumpAway_RocketsAdd(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        omAddObj(0x2bc, 1, 1, -1, pumpPumpAway_RocketCreate)->work[0] = i;
    }
}

// Computer player: press A or B at intervals set by the difficulty.
void pumpPumpAway_ComPumpInput(omObjData *obj) {
    PumpPumpAwayPlayer *player = &pumpPumpAway_Player[obj->work[0]];
    s32 press;
    s32 half;

    press = 0;
    if (player->comWait > 0) {
        player->comWait--;
    } else {
        press = 1;
        player->comWait = rand8() % player->comInterval + 5;
    }
    if (press != 0) {
        if (player->pushNext != 0) {
            D_800D5558_main[GwPlayer[obj->work[0]].pad] |= 0x8000;
        } else {
            D_800D5558_main[GwPlayer[obj->work[0]].pad] |= 0x4000;
        }
    } else {
        half = player->comInterval * 0.5;
        if (rand8() % half == 0 && player->strokeFuel == 0.0f) {
            if (player->pushNext != 0) {
                D_800D5558_main[GwPlayer[obj->work[0]].pad] |= 0x8000;
            } else {
                D_800D5558_main[GwPlayer[obj->work[0]].pad] |= 0x4000;
            }
            player->comWait = rand8() % player->comInterval + 5;
        }
    }
}

// Read a player's pump strokes and add to their fuel.
void pumpPumpAway_PlayerPumpInput(omObjData *obj) {
    PumpPumpAwayPlayer *player = &pumpPumpAway_Player[obj->work[0]];
    f32 frame = HmfModelData[obj->model[0]].unk40;
    s16 snd;

    if (player->pushNext != 0) {
        if (frame <= 2.0f) {
            if (player->fuel >= 6) {
                player->fuel *= 0.97;
            }
            player->strokeFuel = 0.0f;
        }
        player->fuel += (s32)player->strokeFuel;
        if (D_800D5558_main[GwPlayer[obj->work[0]].pad] & 0x8000) {
            snd = HuAudFXPlayPlayerChecked(0x35D, obj->work[0]);
            if (obj->work[1] != 0) {
                HuAudFXPanSet(snd, 0x60);
            } else {
                HuAudFXPanSet(snd, 0x20);
            }
            if (frame < 2.0f) {
                player->strokeFuel = (player->strokeFrame - frame) * 0.17;
            } else {
                player->strokeFuel = (player->strokeFrame - frame) * 0.01;
            }
            player->pushNext = 0;
            player->stroked = 1;
            player->strokeFrame = frame;
        }
    } else {
        if (frame >= D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2) {
            if (player->fuel >= 6) {
                player->fuel *= 0.97;
            }
            player->strokeFuel = 0.0f;
        }
        player->fuel += (s32)player->strokeFuel;
        if ((D_800D5558_main[GwPlayer[obj->work[0]].pad] & 0x4000) || (D_800D5558_main[GwPlayer[obj->work[0]].pad] & 0x2000)) {
            snd = HuAudFXPlayPlayerChecked(0x35E, obj->work[0]);
            if (obj->work[1] != 0) {
                HuAudFXPanSet(snd, 0x60);
            } else {
                HuAudFXPanSet(snd, 0x20);
            }
            if (frame >= D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02) {
                player->strokeFuel = (frame - player->strokeFrame) * 0.17;
            } else {
                player->strokeFuel = (frame - player->strokeFrame) * 0.01;
            }
            player->pushNext = 1;
            player->stroked = 1;
            player->strokeFrame = frame;
        }
    }
}

// Run the pumping motion up or down.
void pumpPumpAway_PlayerPumpMotion(omObjData *obj) {
    PumpPumpAwayPlayer *player = &pumpPumpAway_Player[obj->work[0]];

    if (player->stroked != 0) {
        if (player->pushNext != 0) {
            Hu3DMotionAttrChange(obj->model[0], 1, 0);
            Hu3DMotionAttrChange(obj->model[0], 4, 4);
        } else {
            Hu3DMotionAttrChange(obj->model[0], 1, 0);
            Hu3DMotionAttrChange(obj->model[0], 4, 0);
        }
    } else if (player->pushNext != 0) {
        if (HmfModelData[obj->model[0]].unk40 <= 2.0f) {
            Hu3DMotionAttrChange(obj->model[0], 1, 1);
        }
    } else {
        s16 model = obj->model[0];

        if (D_800CCF58_main[HmfModelData[model].unk02].unk02 - 2 <= HmfModelData[model].unk40) {
            Hu3DMotionAttrChange(model, 1, 1);
        }
    }
}

// Turn a player around after pumping.
void pumpPumpAway_PlayerTurnUpdate(omObjData *obj) {
    PumpPumpAwayPlayer *slot = &pumpPumpAway_Player[obj->work[0]];

    switch (slot->motionStep) {
        case 0:
            if (obj->rot.y >= 180.0f) {
                break;
            }
            if (obj->work[0] == 0 && pumpPumpAway_TurnDelay != 0) {
                pumpPumpAway_TurnDelay--;
            }
            if (pumpPumpAway_TurnDelay != 0) {
                break;
            }
            Hu3DMotionCopy(obj->model[0], obj->motion[3]);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            Hu3DMotionAttrChange(obj->model[0], 2, 2);
            slot->motionStep = 3;
            break;
        case 3:
            obj->rot.y += 10.0f;
            if (!(obj->rot.y >= 180.0f)) {
                break;
            }
            obj->rot.y = 180.0f;
        case 1:
            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].unk02, 0, 20, 2);
            slot->motionStep = 0;
            slot->motionSet = 0;
            break;
    }
}

// Move a player down out of view during the flight.
void pumpPumpAway_PlayerFlightUpdate(omObjData *obj) {
    PumpPumpAwayPlayer *player = &pumpPumpAway_Player[obj->work[0]];
    PumpPumpAwayRocket *first;
    PumpPumpAwayRocket *second;

    if (pumpPumpAway_Rocket[obj->work[1]].state == 99 && player->motionSet == 0) {
        Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[4]].unk02, 0, 30, 2);
        player->motionStep = 4;
        player->motionSet = 1;
    }
    first = &pumpPumpAway_Rocket[0];
    second = &pumpPumpAway_Rocket[1];
    if (first->height - second->height > 0.0f) {
        obj->trans.y -= first->speed;
    } else {
        obj->trans.y -= second->speed;
    }
    if (obj->trans.y < -3000.0f) {
        obj->trans.y = -3000.0f;
    }
}

extern Vec pumpPumpAway_PlayerPos[];

// Place a player for the landing and react to the rocket arriving.
void pumpPumpAway_PlayerLandUpdate(omObjData *obj) {
    PumpPumpAwayPlayer *player = &pumpPumpAway_Player[obj->work[0]];
    s16 snd;

    switch (player->motionStep) {
        case 0:
            obj->trans.y = pumpPumpAway_PlayerPos[0].y;
            if (pumpPumpAway_Rocket[obj->work[1]].landed == 2) {
                Hu3DMotionCopy(obj->model[0], obj->motion[6]);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionAttrChange(obj->model[0], 2, 0);
                Hu3DMotionAttrChange(obj->model[0], 1, 0);
                player->motionStep = 6;
                snd = CharFXPlayPlayer(0x286, obj->work[0]);
                if (obj->work[1] != 0) {
                    HuAudFXPanSet(snd, 0x60);
                } else {
                    HuAudFXPanSet(snd, 0x20);
                }
            }
            break;
        case 4:
            if (obj->work[1] == 0) {
                obj->trans.y = pumpPumpAway_PlayerPos[0].y;
            } else {
                obj->trans.y = pumpPumpAway_PlayerPos[obj->work[1]].y;
            }
            break;
    }
}

// Turn a player to the front for the result.
void pumpPumpAway_PlayerResultTurn(omObjData *obj) {
    PumpPumpAwayPlayer *player = &pumpPumpAway_Player[obj->work[0]];
    f32 angle;

    obj->trans.y = pumpPumpAway_PlayerPosY;
    switch (player->motionStep) {
        case 0:
            if (player->motionSet != 9) {
                Hu3DMotionCopy(obj->model[0], obj->motion[3]);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionAttrChange(obj->model[0], 2, 2);
                player->motionStep = 3;
            }
            break;
        case 3:
            obj->rot.y = PP_WRAP360(obj->rot.y + 10.0f);
            angle = PP_WRAP360(obj->rot.y + 180.0f);
            if (angle >= 180.0f) {
                obj->rot.y = 0.0f;
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].unk02, 0, 20, 2);
                player->motionStep = 0;
                player->motionSet = 9;
            }
            break;
    }
}

// Play the winning motion and voice.
void pumpPumpAway_PlayerWinUpdate(omObjData *obj) {
    PumpPumpAwayPlayer *slot = &pumpPumpAway_Player[obj->work[0]];
    s32 dir = D_800A178C_main[GwPlayer[obj->work[0]].chr][0];

    if (slot->motionStep == 0) {
        Hu3DMotionCopy(obj->model[0], obj->motion[5]);
        Hu3DMotionTimeSet(obj->model[0], 0.0f);
        Hu3DMotionAttrChange(obj->model[0], 1, 0);
        Hu3DMotionAttrChange(obj->model[0], 2, 0);
        slot->motionStep = 5;
        if (obj->work[0] != 0) {
            CharVoicePlayPan(dir | 0x2F, 0x60);
        } else {
            CharVoicePlayPan(dir | 0x2F, 0x20);
        }
    }
}

// Per-frame player update by state.
void pumpPumpAway_PlayerUpdate(omObjData *obj) {
    PumpPumpAwayPlayer *player = &pumpPumpAway_Player[obj->work[0]];

    if (player->id != -1) {
        switch (pumpPumpAway_State) {
            case 0:
            case 1:
                pumpPumpAway_PadClear(obj->work[0]);
                if (player->motionSet == 0) {
                    Hu3DMotionCopy(obj->model[0], obj->motion[1]);
                    Hu3DMotionTimeSet(obj->model[0], 0.0f);
                    Hu3DMotionAttrChange(obj->model[0], 1, 1);
                    player->motionStep = 1;
                    player->motionSet = 0;
                }
                break;
            case 2:
                if (player->isCom != 0) {
                    pumpPumpAway_PadClear(obj->work[0]);
                    pumpPumpAway_ComPumpInput(obj);
                }
                pumpPumpAway_PlayerPumpInput(obj);
                pumpPumpAway_PlayerPumpMotion(obj);
                break;
            case 3:
                pumpPumpAway_PadClear(obj->work[0]);
                pumpPumpAway_PlayerTurnUpdate(obj);
                if (GwPlayer[obj->work[0]].chr == 4) {
                    obj->rot.x = 0.0f;
                }
                break;
            case 4:
            case 5:
                pumpPumpAway_PadClear(obj->work[0]);
                pumpPumpAway_PlayerFlightUpdate(obj);
                break;
            case 6:
                if (pumpPumpAway_Fade < 2) {
                    break;
                }
            case 7:
                pumpPumpAway_PlayerLandUpdate(obj);
                break;
            case 8:
            case 9:
                pumpPumpAway_PlayerResultTurn(obj);
                break;
            case 10:
                pumpPumpAway_PlayerWinUpdate(obj);
                break;
        }
        if (obj->work[2] != 0) {
            Hu3DModelPosSet(obj->model[1], obj->trans.x, 12.0f, obj->trans.z + 30.0f);
        } else {
            Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 2.0, obj->trans.z + 30.0f);
        }
    }
}

// Load one player's character and set up their values.
void pumpPumpAway_PlayerCreate(omObjData *obj) {
    PumpPumpAwayPlayer *slot;
    u16 chr = GwPlayer[obj->work[0]].chr;

    obj->model[0] = ModelRead3(D_800A178C_main[chr][0] | D_800A178C_main[chr][1], 0x2B9);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 0x14));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x13));
    MotionRead(obj, 5, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 6, HuCharDataIdGet(chr, 0x37));
    Hu3DMotionCopy(obj->model[0], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    obj->model[1] = ModelRead(0, 0xC9);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 5.0f, 0.0f);
    if (obj->work[1] == 0) {
        obj->trans.x = pumpPumpAway_PlayerPos[obj->work[1] + pumpPumpAway_Team0Count].x;
        obj->trans.y = pumpPumpAway_PlayerPos[obj->work[1] + pumpPumpAway_Team0Count].y;
        obj->trans.z = pumpPumpAway_PlayerPos[obj->work[1] + pumpPumpAway_Team0Count].z;
        obj->work[3] = obj->work[1] + pumpPumpAway_Team0Count;
        pumpPumpAway_Team0Count++;
    } else {
        obj->trans.x = pumpPumpAway_PlayerPos[obj->work[1] + pumpPumpAway_Team1Count + 1].x;
        obj->trans.y = pumpPumpAway_PlayerPos[obj->work[1] + pumpPumpAway_Team1Count + 1].y;
        obj->trans.z = pumpPumpAway_PlayerPos[obj->work[1] + pumpPumpAway_Team1Count + 1].z;
        obj->work[3] = obj->work[1] + pumpPumpAway_Team1Count + 1;
        pumpPumpAway_Team1Count++;
    }
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 2.0, obj->trans.z + 30.0f);
    switch (chr) {
        case 0:
            obj->trans.z -= 10.0f;
        case 2:
        case 7:
            obj->trans.z -= 20.0f;
            break;
        case 3:
            obj->trans.z -= 10.0f;
            break;
        case 4:
            obj->trans.z -= 20.0f;
            obj->rot.x = 350.0f;
            break;
        case 5:
            obj->trans.z -= 45.0f;
            break;
        case 1:
        case 6:
            break;
    }
    obj->func = pumpPumpAway_PlayerUpdate;
    slot = &pumpPumpAway_Player[obj->work[0]];
    slot->id = 0;
    slot->obj = obj;
    slot->motionStep = 1;
    slot->motionSet = 0;
    slot->pushNext = 1;
    slot->fuel = 0;
    slot->strokeFuel = 0.0f;
    slot->unused1C = 0;
    slot->isCom = GwPlayer[obj->work[0]].stat & 1;
    slot->difficulty = GwPlayer[obj->work[0]].cpu_difficulty;
    slot->stroked = 0;
    slot->strokeFrame = 0.0f;
    slot->comWait = (u8)rand8() % 5;
    switch (slot->difficulty) {
        case 0:
            slot->comInterval = 20;
            break;
        case 1:
            slot->comInterval = 15;
            break;
        case 2:
            slot->comInterval = 10;
            break;
        default:
            slot->comInterval = 5;
            break;
    }
}

void pumpPumpAway_PlayerCreate(omObjData *);

// Add the four players.
void pumpPumpAway_PlayersAdd(void) {
    omObjData *obj;
    s32 i;
    u32 v;

    for (i = 0; i < 4; i++) {
        obj = omAddObj(0x12C, 9, 0x3C, -1, pumpPumpAway_PlayerCreate);
        switch (i) {
            case 0:
                v = 0;
                break;
            case 1:
                v = 1;
                break;
            case 2:
                v = 2;
                break;
            case 3:
                v = 3;
                break;
            default:
                v = 0;
                break;
        }
        obj->work[0] = v;
        obj->work[1] = GwPlayer[v].group;
    }
}

// Save the height as the record if it beats it.
s32 pumpPumpAway_RecordSave(void) {
    PumpPumpAwayRocket *first = &pumpPumpAway_Rocket[0];
    PumpPumpAwayRocket *second = &pumpPumpAway_Rocket[1];
    PumpPumpAwayRecordDisp *disp = &pumpPumpAway_RecordDisp;
    u16 v;

    if (first->height > second->height) {
        v = (first->height * 0.01);
        if (v > disp->record) {
            GWMgRecordSet(0, v);
            return 1;
        }
        return 0;
    } else {
        v = (second->height * 0.01);
        if (v > disp->record) {
            GWMgRecordSet(0, v);
            return 1;
        }
        return 0;
    }
}

u16 GWMgRecordGet(s16);

// Split the record into digits.
void pumpPumpAway_RecordDigitsSet(omObjData *obj) {
    PumpPumpAwayRecordDisp *disp = &pumpPumpAway_RecordDisp;
    s32 height;

    if (pumpPumpAway_State < 9) {
        height = GWMgRecordGet(0);
        pumpPumpAway_Record = height;
    } else {
        height = GWMgRecordGet(0);
    }
    disp->digit[0] = height / 100;
    height %= 100;
    if (disp->digit[0] == 0) {
        disp->digit[0] = -1;
    }
    disp->digit[1] = height / 10;
    height %= 10;
    if (disp->digit[1] == 0 && disp->digit[0] == -1) {
        disp->digit[1] = -1;
    }
    disp->digit[2] = height;
    disp->shownSize = 12;
}

// Grow and show the new record.
void pumpPumpAway_RecordDispUpdate(omObjData *obj) {
    PumpPumpAwayRecordDisp *disp = &pumpPumpAway_RecordDisp;
    s32 i;

    if (pumpPumpAway_State == 9 && pumpPumpAway_RecordSave() != 0) {
        pumpPumpAway_RecordDigitsSet(obj);
        if (disp->shrink == 0) {
            if (disp->size > 12) {
                disp->shrink = 1;
            } else {
                disp->size += 2;
            }
        } else if (disp->size > 0) {
            disp->size -= 2;
        }
        HuSprScaleSet(disp->group, 0, disp->size / 12.0f + 1.0f, disp->size / 12.0f + 1.0f);
        HuSprPosSet(disp->group, 0, disp->size / 4 + 0x20, disp->size / 4 + 0x16);
        HuSprResSet(disp->group, 0, disp->digitSprite, 0);
        HuSprAnmModeSet(disp->group, 0, 0);
        HuSprImageSet(disp->group, 0, (s16)disp->digit[0]);
        HuSprAttrSet(disp->group, 0, 0x1000);
        HuSprAttrSet(disp->group, 0, 0);
        for (i = 1; i < 3; i++) {
            HuSprScaleSet(disp->group, i, disp->size / 12.0f + 1.0f, disp->size / 12.0f + 1.0f);
            HuSprPosSet(disp->group, i, i * 12, 0);
            HuSprResSet(disp->group, i, disp->digitSprite, 0);
            HuSprAnmModeSet(disp->group, i, 0);
            HuSprImageSet(disp->group, i, (s16)disp->digit[i]);
            HuSprAttrSet(disp->group, i, 0x1000);
            HuSprAttrSet(disp->group, i, 0);
        }
        espScaleSet(disp->icon, disp->size / 12.0f + 1.0f, disp->size / 12.0f + 1.0f);
        espPosSet(disp->icon, disp->size * 4 + 0x4E, disp->size / 4 + 0x16);
    }
}

// Create the record display.
void pumpPumpAway_RecordDispCreate(omObjData *obj) {
    PumpPumpAwayRecordDisp *disp;
    s32 i;

    pumpPumpAway_RecordDigitsSet(obj);
    disp = &pumpPumpAway_RecordDisp;
    disp->digitSprite = espFileLoad(0x32);
    disp->group = HuSprGrpCreate(4, 5);
    HuSprPosSet(disp->group, 0, 0x20, 0x16);
    HuSprResSet(disp->group, 0, disp->digitSprite, 0);
    HuSprAnmModeSet(disp->group, 0, 0);
    HuSprImageSet(disp->group, 0, (s16)disp->digit[0]);
    HuSprAttrSet(disp->group, 0, 0x1000);
    HuSprAttrSet(disp->group, 0, 0);
    for (i = 1; i < 3; i++) {
        HuSprParentSet(disp->group, i, 0);
        HuSprResSet(disp->group, i, disp->digitSprite, 0);
        if (disp->digit[i] != -1) {
            HuSprPosSet(disp->group, i, i * 12, 0);
            HuSprResSet(disp->group, i, disp->digitSprite, 0);
            HuSprAnmModeSet(disp->group, i, 0);
            HuSprImageSet(disp->group, i, (s16)disp->digit[i]);
            HuSprAttrSet(disp->group, i, 0x1000);
            HuSprAttrSet(disp->group, i, 0);
        } else {
            HuSprPosSet(disp->group, i, i * 12, 0);
            HuSprResSet(disp->group, i, disp->digitSprite, 0);
            HuSprAnmModeSet(disp->group, i, 0);
            HuSprImageSet(disp->group, i, 0);
            HuSprAttrSet(disp->group, i, 0x1000);
            HuSprAttrSet(disp->group, i, 0x8000);
        }
    }
    disp->iconSprite = espFileLoad(0x2E0023);
    disp->icon = InitEspriteSlot(disp->iconSprite, 0, 0);
    espAttrSet(disp->icon, 0x1000);
    espPosSet(disp->icon, 0x4E, 0x16);
    espDispOn(disp->icon);
    disp->size = 0;
    disp->shrink = 0;
    obj->func = pumpPumpAway_RecordDispUpdate;
}

// Add the record display object.
void pumpPumpAway_RecordDispAdd(void) {
    omAddObj(765, 1, 0, -1, pumpPumpAway_RecordDispCreate);
}

// Show a flag (probably) in the sky at the old record's height.
void pumpPumpAway_RecordLineUpdate(omObjData *obj) {
    PumpPumpAwayRecordLine *line = (PumpPumpAwayRecordLine *)&pumpPumpAway_RecordLine;
    PumpPumpAwayRocket *first = &pumpPumpAway_Rocket[0];
    PumpPumpAwayRocket *second = first + 1;
    f32 height;
    f64 offset;

    if (line->state == -1) {
        return;
    }
    if (pumpPumpAway_SceneryStopped == 0) {
        if (pumpPumpAway_Rocket0Height > second->height) {
            height = pumpPumpAway_Rocket0Height;
        } else {
            height = second->height;
        }
        offset = height;
        if (line->height * 10 - offset * 0.1 + 400.0 < 2000.0) {
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            obj->trans.y = line->height * 10 - offset * 0.1 + 350.0;
            if (obj->trans.y < -1000.0f) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                line->hidden = 1;
            }
        }
    }
    if (pumpPumpAway_Fade >= 2 && line->state < 10) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        line->state = 10;
    }
}

void pumpPumpAway_RecordLineUpdate(omObjData *obj);

// Create the record flag.
void pumpPumpAway_RecordLineCreate(omObjData *obj) {
    obj->model[0] = ModelRead3(0x2E001F, 0x1689);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 1000.0f;
    obj->trans.z = 550.0f;
    obj->func = pumpPumpAway_RecordLineUpdate;
    pumpPumpAway_RecordLine = 0;
    pumpPumpAway_RecordLineHeight = pumpPumpAway_Record;
    pumpPumpAway_SceneryStopped = 0;
}

// Add the record flag object.
void pumpPumpAway_RecordLineAdd(void) {
    omAddObj(770, 1, 0, -1, pumpPumpAway_RecordLineCreate);
}

// Place the first Lakitu, holding a height sign, at the next step above.
void pumpPumpAway_MarkerLowUpdate(omObjData *obj) {
    PumpPumpAwayMarker *marker = &pumpPumpAway_Marker[obj->work[0]];
    PumpPumpAwayRocket *first = &pumpPumpAway_Rocket[0];
    PumpPumpAwayRocket *second = &pumpPumpAway_Rocket[1];
    f32 height;
    s32 level;

    if (marker->stopped == 0) {
        if (first->height > second->height) {
            height = first->height;
        } else {
            height = second->height;
        }
        level = height * 0.01;
        switch (marker->state) {
            case 0:
                marker->step = level * 0.01 + 1.0;
                obj->trans.y = marker->step * 1000 - height * 0.1 + 480.0;
                marker->state = 1;
                break;
            case 1:
                obj->trans.y = marker->step * 1000 - height * 0.1 + 480.0;
                if (obj->trans.y < -1000.0f) {
                    marker->state = 0;
                }
                break;
        }
    }
    HmfAnimTimeSet(obj->work[1], marker->step);
    HmfAnimTimeSet(obj->work[2], 0);
    HmfAnimTimeSet(obj->work[3], 0);
    marker->bobAngle = PP_WRAP360(marker->bobAngle + 6.0f);
    obj->trans.y += sindf(marker->bobAngle) * 1.0;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
}

// Place the second Lakitu at the step after that.
void pumpPumpAway_MarkerHighUpdate(omObjData *obj) {
    PumpPumpAwayMarker *marker = &pumpPumpAway_Marker[obj->work[0]];
    PumpPumpAwayRocket *first = &pumpPumpAway_Rocket[0];
    PumpPumpAwayRocket *second = &pumpPumpAway_Rocket[1];
    f32 height;
    s32 level;

    if (marker->stopped == 0) {
        if (first->height > second->height) {
            height = first->height;
        } else {
            height = second->height;
        }
        level = height * 0.01;
        switch (marker->state) {
            case 0:
                marker->step = level * 0.01 + 2.0;
                obj->trans.y = marker->step * 1000 - height * 0.1 + 480.0;
                marker->state = 2;
                break;
            case 1:
                marker->step = level * 0.01 + 1.0;
                obj->trans.y = marker->step * 1000 - height * 0.1 + 480.0;
                marker->state = 2;
                break;
            case 2:
                obj->trans.y = marker->step * 1000 - height * 0.1 + 480.0;
                if (obj->trans.y < -1000.0f) {
                    marker->state = 1;
                }
                break;
        }
    }
    HmfAnimTimeSet(obj->work[1], marker->step);
    HmfAnimTimeSet(obj->work[2], 0);
    HmfAnimTimeSet(obj->work[3], 0);
    marker->bobAngle = PP_WRAP360(marker->bobAngle + 6.0f);
    obj->trans.y += sindf(marker->bobAngle) * 1.0;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
}

// Per-frame update of a Lakitu with a height sign.
void pumpPumpAway_MarkerUpdate(omObjData *obj) {
    s32 index = obj->work[0];
    PumpPumpAwayMarker *slot = &pumpPumpAway_Marker[index];

    if (slot->state != -1) {
        if (index == 0) {
            pumpPumpAway_MarkerLowUpdate(obj);
        } else {
            pumpPumpAway_MarkerHighUpdate(obj);
        }
        if (pumpPumpAway_Fade >= 2 && slot->state < 10) {
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            slot->state = 10;
        }
    }
}

extern u8 pumpPumpAway_MarkerAnim;

// Create one Lakitu and the sign it holds.
void pumpPumpAway_MarkerCreate(omObjData *obj) {
    void *data;
    s32 i;
    PumpPumpAwayMarker *marker;

    if (obj->work[0] == 0) {
        pumpPumpAway_MarkerModel = obj->model[0] = ModelRead3(0xA0089, 0x289);
        obj->model[1] = ModelRead3(0x2E0020, 0x289);
        data = DataRead(0x2E0021);
        obj->work[1] = pumpPumpAway_MarkerAnim = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, "m213_plart2_DEF");
        obj->work[2] = HmfAnimLink(HmfModelData[obj->model[1]].hmf, pumpPumpAway_MarkerAnim, 0, "m213_plart1_DEF");
        obj->work[3] = HmfAnimLink(HmfModelData[obj->model[1]].hmf, pumpPumpAway_MarkerAnim, 0, "m213_plart0_DEF");
        HuMemMemoryFreePerm(data);
    } else {
        obj->model[0] = Hu3DModelLink(pumpPumpAway_MarkerModel);
        obj->model[1] = ModelRead3(0x2E0020, 0x289);
        obj->work[1] = HmfAnimLink(HmfModelData[obj->model[1]].hmf, pumpPumpAway_MarkerAnim, 0, "m213_plart2_DEF");
        obj->work[2] = HmfAnimLink(HmfModelData[obj->model[1]].hmf, pumpPumpAway_MarkerAnim, 0, "m213_plart1_DEF");
        obj->work[3] = HmfAnimLink(HmfModelData[obj->model[1]].hmf, pumpPumpAway_MarkerAnim, 0, "m213_plart0_DEF");
    }
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    for (i = 1; i < 4; i++) {
        HmfAnimTimeSet(obj->work[i], 0);
        HmfAnimFlagSet(obj->work[i], 1, 1);
    }
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    obj->trans.x = 43.5f;
    obj->trans.y = 1000.0f;
    obj->trans.z = -17.5f;
    obj->rot.y = 345.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, obj->rot.y, 0.0f);
    obj->func = pumpPumpAway_MarkerUpdate;
    marker = &pumpPumpAway_Marker[obj->work[0]];
    marker->state = 0;
    marker->step = 0;
    marker->bobAngle = 0.0f;
    marker->stopped = 0;
}

// Add the two Lakitus.
void pumpPumpAway_MarkersAdd(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        omAddObj(0x30c, 2, 1, -1, pumpPumpAway_MarkerCreate)->work[0] = i;
    }
}

extern f32 pumpPumpAway_Flyer1Height[];

// Fly a propeller creature or plane (unknown which) from side to side.
void pumpPumpAway_Flyer1Update(omObjData *obj) {
    PumpPumpAwayFlyer *flyer = &pumpPumpAway_Flyer1[obj->work[0]];
    PumpPumpAwayRocket *first = &pumpPumpAway_Rocket[0];
    PumpPumpAwayRocket *second = &pumpPumpAway_Rocket[1];
    f64 height;

    if (flyer->stopped == 0) {
        height = first->height > second->height ? first->height : second->height;
        if (pumpPumpAway_Flyer1Height[obj->work[0]] - height * 0.1 + 400.0 < 1000.0) {
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            obj->trans.y = pumpPumpAway_Flyer1Height[obj->work[0]] - height * 0.1 + 400.0;
            if (obj->trans.y < -1000.0f) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                flyer->stopped = 1;
            }
        }
    }
    obj->rot.y = flyer->dir * 180 + 90;
    if (flyer->dir == 0) {
        obj->trans.x += flyer->speed;
    } else {
        obj->trans.x -= flyer->speed;
    }
    if ((obj->trans.x < 0.0f ? -obj->trans.x : obj->trans.x) >= 700.0f) {
        if (flyer->dir == 0) {
            obj->trans.x = 700.0f;
        } else {
            obj->trans.x = -700.0f;
        }
        flyer->dir ^= 1;
        flyer->speed = (u8)(rand8() % 6) + 4;
    }
    flyer->bobAngle = PP_WRAP360(flyer->bobAngle + 6.0f);
    obj->trans.y += sindf(flyer->bobAngle) * 2.0;
    if (pumpPumpAway_Fade >= 2 && flyer->state < 10) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        flyer->state = 10;
    }
}

// Create one object of the first flying kind.
void pumpPumpAway_Flyer1Create(omObjData *obj) {
    PumpPumpAwayFlyer *slot;

    if (pumpPumpAway_Flyer1Model == 0) {
        pumpPumpAway_Flyer1Model = obj->model[0] = ModelRead3(0x2E0011, 0x299);
    } else {
        obj->model[0] = Hu3DModelLink(pumpPumpAway_Flyer1Model);
    }
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->trans.x = (rand8() & 1) ? (u8)(rand8() % 10) * 50 : -((u8)(rand8() % 10) * 50);
    obj->trans.y = 1000.0f;
    obj->trans.z = -150.0f;
    obj->func = pumpPumpAway_Flyer1Update;
    slot = &pumpPumpAway_Flyer1[obj->work[0]];
    slot->state = 0;
    slot->stopped = 0;
    slot->dir = rand8() & 1;
    slot->speed = (u8)(rand8() % 6) + 4;
    slot->bobAngle = rand8();
}

// Add the four objects.
void pumpPumpAway_Flyer1Add(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        omAddObj(0x2f9, 1, 1, -1, pumpPumpAway_Flyer1Create)->work[0] = i;
    }
}

// Fly the second kind of scenery object from side to side, faster.
void pumpPumpAway_Flyer2Update(omObjData *obj) {
    PumpPumpAwayFastFlyer *flyer = &pumpPumpAway_Flyer2[obj->work[0]];
    PumpPumpAwayRocket *first = &pumpPumpAway_Rocket[0];
    PumpPumpAwayRocket *second = &pumpPumpAway_Rocket[1];
    f32 height;
    f64 offset;

    if (flyer->state != -1) {
        if (flyer->stopped == 0) {
            if (first->height > second->height) {
                height = first->height;
            } else {
                height = second->height;
            }
            offset = height;
            if (pumpPumpAway_Flyer2Height[obj->work[0]] - offset * 0.1 + 400.0 < 1000.0) {
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                obj->trans.y = pumpPumpAway_Flyer2Height[obj->work[0]] - offset * 0.1 + 400.0;
                if (obj->trans.y < -1000.0f) {
                    Hu3DModelAttrChange(obj->model[0], 4, 4);
                    flyer->stopped = 1;
                }
            }
        }
        obj->rot.y = flyer->dir * 180 + 90;
        if (flyer->dir == 0) {
            obj->trans.x += flyer->speed;
        } else {
            obj->trans.x -= flyer->speed;
        }
        if ((obj->trans.x < 0.0f ? -obj->trans.x : obj->trans.x) >= 700.0f) {
            if (flyer->dir == 0) {
                obj->trans.x = 700.0f;
            } else {
                obj->trans.x = -700.0f;
            }
            flyer->speed = (u8)(rand8() % 10) + 10;
            flyer->dir ^= 1;
        }
        if (pumpPumpAway_Fade >= 2 && flyer->state < 10) {
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            flyer->state = 10;
        }
    }
}

// Create one object of the second flying kind.
void pumpPumpAway_Flyer2Create(omObjData *obj) {
    PumpPumpAwayFastFlyer *slot;

    if (pumpPumpAway_Flyer2Model == 0) {
        pumpPumpAway_Flyer2Model = obj->model[0] = ModelRead3(0xA0062, 0x299);
    } else {
        obj->model[0] = Hu3DModelLink(pumpPumpAway_Flyer2Model);
    }
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->trans.x = (rand8() & 1) ? (u8)(rand8() % 10) * 50 : -((u8)(rand8() % 10) * 50);
    obj->trans.y = 1000.0f;
    obj->trans.z = -150.0f;
    obj->func = pumpPumpAway_Flyer2Update;
    slot = &pumpPumpAway_Flyer2[obj->work[0]];
    slot->state = 0;
    slot->stopped = 0;
    slot->dir = rand8() & 1;
    slot->speed = (u8)(rand8() % 5) + 10;
}

// Add the four objects.
void pumpPumpAway_Flyer2Add(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        omAddObj(0x2fa, 1, 0, -1, pumpPumpAway_Flyer2Create)->work[0] = i;
    }
}

extern f32 pumpPumpAway_SwayHeight[];
extern s32 pumpPumpAway_SwayNext;

// Bring a swaying star (probably) into view and move it down.
void pumpPumpAway_SwayUpdate(omObjData *obj) {
    PumpPumpAwayDecor *decor = &pumpPumpAway_Sway[obj->work[0]];
    PumpPumpAwayRocket *first = &pumpPumpAway_Rocket[0];
    PumpPumpAwayRocket *second = &pumpPumpAway_Rocket[1];
    f32 height;

    if (decor->state == -1) {
        return;
    }
    if (decor->stopped == 0) {
        if (first->height > second->height) {
            height = first->height;
        } else {
            height = second->height;
        }
        switch (decor->state) {
            case 0:
                if (pumpPumpAway_SwayHeight[pumpPumpAway_SwayNext] - height * 0.1 + 400.0 < 1000.0) {
                    Hu3DModelAttrChange(obj->model[0], 4, 0);
                    obj->trans.y = pumpPumpAway_SwayHeight[obj->work[0]] + height * 0.1 + 400.0;
                    decor->state = 1;
                    obj->work[1] = pumpPumpAway_SwayNext;
                    pumpPumpAway_SwayNext++;
                }
                break;
            case 1:
                obj->trans.y = pumpPumpAway_SwayHeight[obj->work[1]] - height * 0.1 + 400.0;
                if (obj->trans.y < -500.0f) {
                    Hu3DModelAttrChange(obj->model[0], 4, 4);
                    if (obj->work[0] & 1) {
                        obj->trans.x = ((rand8() << 8) | rand8()) % 501 + 100;
                    } else {
                        obj->trans.x = -(((rand8() << 8) | rand8()) % 501) - 100;
                    }
                    decor->state = 0;
                }
                break;
        }
    }
    decor->angle = PP_WRAP360(decor->angle + 3.0f);
    obj->rot.z = PP_WRAP360(sindf(decor->angle) * 15.0f + 0.0f);
    if (pumpPumpAway_Fade >= 2 && decor->state < 10) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        decor->state = 10;
    }
}

// Create one swaying object.
void pumpPumpAway_SwayCreate(omObjData *obj) {
    PumpPumpAwayDecor *decor;

    if (pumpPumpAway_SwayModel == 0) {
        pumpPumpAway_SwayModel = obj->model[0] = ModelRead3(0x2E0022, 0x289);
    } else {
        obj->model[0] = Hu3DModelLink(pumpPumpAway_SwayModel);
    }
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    if (obj->work[0] & 1) {
        obj->trans.x = ((rand8() << 8) | rand8()) % 501 + 100;
    } else {
        obj->trans.x = -(((rand8() << 8) | rand8()) % 501) - 100;
    }
    obj->trans.y = 1000.0f;
    obj->trans.z = -150.0f;
    obj->func = pumpPumpAway_SwayUpdate;
    decor = &pumpPumpAway_Sway[obj->work[0]];
    decor->state = 0;
    decor->stopped = 0;
    decor->angle = rand8();
}

// Add the six swaying objects.
void pumpPumpAway_SwayAdd(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        omAddObj(0x2fa, 1, 0, -1, pumpPumpAway_SwayCreate)->work[0] = i;
    }
}

extern f32 pumpPumpAway_PulseHeight[];
extern s32 pumpPumpAway_PulseNext;

// Bring a pulsing scenery object into view and move it down.
void pumpPumpAway_PulseUpdate(omObjData *obj) {
    PumpPumpAwayDecor *decor = &pumpPumpAway_Pulse[obj->work[0]];
    PumpPumpAwayRocket *first = &pumpPumpAway_Rocket[0];
    PumpPumpAwayRocket *second = &pumpPumpAway_Rocket[1];
    f32 height;
    s32 level;

    if (decor->state == -1) {
        return;
    }
    height = first->height > second->height ? first->height : second->height;
    level = height * 0.01;
    if (decor->stopped == 0) {
        switch (decor->state) {
            case 0:
                if (pumpPumpAway_PulseHeight[pumpPumpAway_PulseNext] - height * 0.1 + 400.0 < 1000.0) {
                    Hu3DModelAttrChange(obj->model[0], 4, 0);
                    obj->trans.y = pumpPumpAway_PulseHeight[obj->work[0]] + height * 0.1 + 400.0;
                    decor->state = 1;
                    obj->work[1] = pumpPumpAway_PulseNext;
                    pumpPumpAway_PulseNext++;
                }
                break;
            case 1:
                obj->trans.y = pumpPumpAway_PulseHeight[obj->work[1]] - height * 0.1 + 400.0;
                if (obj->trans.y < -1000.0f) {
                    Hu3DModelAttrChange(obj->model[0], 4, 4);
                    if (obj->work[0] & 1) {
                        obj->trans.x = ((rand8() << 8) | rand8()) % 301 + 100;
                    } else {
                        obj->trans.x = -(((rand8() << 8) | rand8()) % 301) - 100;
                    }
                    obj->trans.z = (rand8() & 1) ? -500.0f : 500.0f;
                    decor->state = 0;
                }
                break;
        }
    }
    decor->angle = PP_WRAP360(decor->angle + 6.0f);
    obj->scale.y = obj->scale.z = obj->scale.x = sindf(decor->angle) * 0.03 + 0.5;
    if ((pumpPumpAway_Fade >= 2 && decor->state < 10) || (level > 350 && decor->state == 0)) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        decor->state = 10;
        decor->stopped = 1;
    }
}

// Create one pulsing object.
void pumpPumpAway_PulseCreate(omObjData *obj) {
    PumpPumpAwayDecor *decor;

    if (pumpPumpAway_PulseModel == 0) {
        pumpPumpAway_PulseModel = obj->model[0] = ModelRead3(0x230005, 0x299);
    } else {
        obj->model[0] = Hu3DModelLink(pumpPumpAway_PulseModel);
    }
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    if (obj->work[0] & 1) {
        obj->trans.x = ((rand8() << 8) | rand8()) % 301 + 100;
    } else {
        obj->trans.x = -(((rand8() << 8) | rand8()) % 301) - 100;
    }
    obj->trans.y = 1000.0f;
    obj->trans.z = (rand8() & 1) ? -500.0f : 500.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.5f;
    obj->func = pumpPumpAway_PulseUpdate;
    decor = &pumpPumpAway_Pulse[obj->work[0]];
    decor->state = 0;
    decor->stopped = 0;
    decor->angle = rand8();
}

// Add the six pulsing objects.
void pumpPumpAway_PulseAdd(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        omAddObj(0x2fb, 1, 0, -1, pumpPumpAway_PulseCreate)->work[0] = i;
    }
}

// Set up the camera once.
void pumpPumpAway_CameraInit(omObjData *obj) {
    Vec target;
    Vec eye;
    Vec cam;
    u32 i;

    if (pumpPumpAway_CameraDone == 0) {
        pumpPumpAway_CameraDone = 1;
        eye.x = 650.0f;
        eye.y = 0.0f;
        eye.z = 2600.0f;
        target.x = 65.0f;
        target.y = 0.0f;
        target.z = -500.0f;
        pumpPumpAway_VecToPolar(&target, &eye, &cam);
        for (i = 0; i < 1; i++) {
            CZoomM[i] = cam.x;
            CRotM[i].x = 360.0f - cam.z;
            CRotM[i].y = 0.0f;
            CRotM[i].z = 0.0f;
            CenterM[i].x = 0.0f;
            CenterM[i].y = target.x;
            CenterM[i].z = target.z;
        }
    }
}

// Do nothing until the state changes.
void pumpPumpAway_MainWaitStep(void) {
}

// Count down, then move on to leaving.
void pumpPumpAway_MainLeaveWait(omObjData *obj) {
    if (pumpPumpAway_WaitTime > 0) {
        pumpPumpAway_WaitTime--;
    } else {
        pumpPumpAway_StateStep = 1;
        obj->func = (void *)pumpPumpAway_MainWaitStep;
    }
}

// Wait for the result message.
void pumpPumpAway_MainResultWait(omObjData *obj) {
    if (GMesStatGet() & 2) {
        pumpPumpAway_WaitTime = 20;
        obj->func = pumpPumpAway_MainLeaveWait;
    }
}

// TRUE when the higher rocket beat the record.
s32 pumpPumpAway_RecordCheck(void) {
    PumpPumpAwayRocket *first = &pumpPumpAway_Rocket[0];
    PumpPumpAwayRocket *second = &pumpPumpAway_Rocket[1];
    PumpPumpAwayRecordDisp *disp = &pumpPumpAway_RecordDisp;
    u32 v;

    if (first->height > second->height) {
        v = (u16)(first->height * 0.01);
    } else {
        v = (u16)(second->height * 0.01);
    }
    return disp->record < v;
}

// Give the winning team's players 10 coins and show their names.
void pumpPumpAway_WinnerSet(omObjData *obj) {
    PumpPumpAwayPlayer *player;
    u8 chr[2];
    s32 side;
    s32 i;
    s32 n;

    side = 1;
    if (pumpPumpAway_Rocket0Height > pumpPumpAway_Rocket[1].height) {
        side = 0;
    }
    for (i = 0, n = 0; i < 4; i++) {
        player = &pumpPumpAway_Player[i];
        if (player->obj->work[1] == side) {
            chr[n++] = GwPlayer[player->obj->work[0]].chr;
            GwPlayer[player->obj->work[0]].bonusCoin = 10;
        }
    }
    GMesCreate(0x1E, chr[0], chr[1]);
    HuAudSeqPlay(pumpPumpAway_RecordCheck() == 0 ? 0x66 : 0x6A);
}

// Show a draw or the winners.
void pumpPumpAway_MainResult(omObjData *obj) {
    PumpPumpAwayRocket *first = &pumpPumpAway_Rocket[0];
    PumpPumpAwayRocket *second = &pumpPumpAway_Rocket[1];

    if (pumpPumpAway_WaitTime > 0) {
        pumpPumpAway_WaitTime--;
    } else {
        if (first->height == second->height) {
            GMesCreate(0x20);
            HuAudSeqPlay(0x6C);
            pumpPumpAway_WaitTime = 0x90;
        } else {
            pumpPumpAway_WinnerSet(obj);
        }
        obj->func = pumpPumpAway_MainResultWait;
    }
}

// Count down, then show the result.
void pumpPumpAway_MainResultDelay(omObjData *obj) {
    if (pumpPumpAway_WaitTime > 0) {
        pumpPumpAway_WaitTime--;
    } else {
        pumpPumpAway_StateStep = 1;
        obj->func = pumpPumpAway_MainResult;
    }
}

// Wait for the record message.
void pumpPumpAway_MainRecordWait(omObjData *obj) {
    if (GMesStatGet() == 0) {
        if (pumpPumpAway_WaitTime > 0) {
            pumpPumpAway_WaitTime--;
        } else {
            pumpPumpAway_StateStep = 1;
            obj->func = pumpPumpAway_MainResult;
        }
    }
}

// Show the record message when the record was beaten.
void pumpPumpAway_MainRecordCheck(omObjData *obj) {
    if (pumpPumpAway_WaitTime > 0) {
        pumpPumpAway_WaitTime--;
    } else if (pumpPumpAway_RecordCheck() != 0) {
        GMesCreate(0x1B);
        pumpPumpAway_StateStep = 1;
        pumpPumpAway_WaitTime = 15;
        obj->func = pumpPumpAway_MainRecordWait;
    } else {
        pumpPumpAway_WaitTime = 0;
        pumpPumpAway_StateStep = 2;
        obj->func = pumpPumpAway_MainResult;
    }
}

// Wait for the "finish" message.
void pumpPumpAway_MainFinishWait(omObjData *obj) {
    if (GMesStatGet() == 0) {
        pumpPumpAway_WaitTime = 15;
        obj->func = pumpPumpAway_MainRecordCheck;
    }
}

// Show the "finish" message.
void pumpPumpAway_MainFinish(omObjData *obj) {
    GMesCreate(0x10);
    pumpPumpAway_WaitTime = 75;
    HuAudSeqFadeOut(120);
    obj->func = pumpPumpAway_MainFinishWait;
}

// Wait until the rockets have landed.
void pumpPumpAway_MainLandWait(omObjData *obj) {
    int bothLanded;
    PumpPumpAwayRocket *slots = pumpPumpAway_Rocket;
    int rocket0Landed;
    rocket0Landed = pumpPumpAway_Rocket0Landed == 2;
    bothLanded = rocket0Landed && (slots[1].landed == pumpPumpAway_Rocket0Landed);
    if ((pumpPumpAway_Rocket0Landed == 2) && (slots[1].landed == pumpPumpAway_Rocket0Landed)) {
        pumpPumpAway_StateStep = 1;
        obj->func = pumpPumpAway_MainFinish;
    }
}

// Wait for the fade to the landing to end.
void pumpPumpAway_MainFadeWait(omObjData *obj) {
    if (pumpPumpAway_Fade == -1) {
        pumpPumpAway_StateStep = 1;
        obj->func = pumpPumpAway_MainLandWait;
    }
}

// Start the fade when both rockets are ready.
void pumpPumpAway_MainFadeStart(omObjData *obj) {
    PumpPumpAwayRocket *slots = pumpPumpAway_Rocket;
    PumpPumpAwayRocket *rocket1;
    rocket1 = &slots[1];
    if ((pumpPumpAway_Rocket0Landed != 0) && ((*rocket1).landed != 0)) {
        pumpPumpAway_Fade = 1;
        pumpPumpAway_StateStep = 1;
        obj->func = pumpPumpAway_MainFadeWait;
    }
}

// Watch the rockets until the flight is over.
void pumpPumpAway_MainFlight(omObjData *obj) {
    PumpPumpAwayRocket *first = &pumpPumpAway_Rocket[0];
    PumpPumpAwayRocket *second = &pumpPumpAway_Rocket[1];

    if (pumpPumpAway_WaitTime != 0) {
        pumpPumpAway_WaitTime--;
    } else if (first->fuel == 0 && second->fuel == 0) {
        if (first->height == 0.0f && second->height == 0.0f) {
            pumpPumpAway_StateStep = 4;
            obj->func = pumpPumpAway_MainFinish;
        } else if (first->flyStep == 10 || second->flyStep == 10) {
            pumpPumpAway_StateStep = 1;
            obj->func = pumpPumpAway_MainFadeStart;
        }
    }
}

// Start the flight.
void pumpPumpAway_MainLaunch(omObjData *obj) {
    PumpPumpAwayPlayerView *p;
    s32 i;

    pumpPumpAway_WaitTime = 0x2D;
    pumpPumpAway_StateStep = 1;
    obj->func = pumpPumpAway_MainFlight;
    if (pumpPumpAway_FuelBoth != 0) {
        for (i = 0; i < 4; i++) {
            p = &((PumpPumpAwayPlayerView *)pumpPumpAway_Player)[i];
            if (p->id != -1 && p->isCom == 0) {
                omVibrate((s16)p->obj->work[0], 2, 2, 20);
            }
        }
    }
}

// Add up each team's fuel, break a tie at random and make sure the gap is at least 40.
void pumpPumpAway_TeamFuelSet(void) {
    PumpPumpAwayRocket *first;
    PumpPumpAwayRocket *second;
    PumpPumpAwayRocket *slot;
    PumpPumpAwayPlayer *player;
    s32 i;

    for (i = 0; i < 4; i++) {
        player = &pumpPumpAway_Player[i];
        slot = &pumpPumpAway_Rocket[player->obj->work[1]];
        slot->fuel += player->fuel;
    }
    first = &pumpPumpAway_Rocket[0];
    second = &pumpPumpAway_Rocket[1];
    if (first->fuel == second->fuel) {
        if (first->fuel != 0) {
            if (rand8() & 1) {
                first->fuel += 40;
            } else {
                second->fuel += 40;
            }
        } else {
            second->fuel = 0;
            first->fuel = 0;
        }
    } else if ((first->fuel - second->fuel >= 0 ? first->fuel - second->fuel : second->fuel - first->fuel) < 40) {
        if (first->fuel > second->fuel) {
            first->fuel = second->fuel + 40;
        } else {
            second->fuel = first->fuel + 40;
        }
    }
    if (first->fuel != 0 && second->fuel != 0) {
        pumpPumpAway_FuelBoth = 1;
    }
}

// Short wait before the launch.
void pumpPumpAway_MainLaunchWait(omObjData *obj) {
    if (pumpPumpAway_WaitTime != 0) {
        pumpPumpAway_WaitTime--;
    } else {
        obj->func = pumpPumpAway_MainLaunch;
    }
}

// Count the fuel after a wait.
void pumpPumpAway_MainCountFuel(omObjData *obj) {
    if (pumpPumpAway_WaitTime != 0) {
        pumpPumpAway_WaitTime--;
    } else {
        pumpPumpAway_WaitTime = 0;
        pumpPumpAway_TeamFuelSet();
        obj->func = pumpPumpAway_MainLaunchWait;
    }
}

// Run the 10 second timer.
void pumpPumpAway_MainPump(omObjData *obj) {
    if (pumpPumpAway_WaitTime != 0) {
        GMesTimerValueSet((pumpPumpAway_WaitTime-- + 28) / 30);
    } else {
        GMesTimerEnd();
        pumpPumpAway_WaitTime = 90;
        obj->func = pumpPumpAway_MainCountFuel;
        pumpPumpAway_StateStep = 1;
        D_800D6A58_main = 1;
    }
}

// Show the timer and start pumping.
void pumpPumpAway_MainPumpStart(omObjData *obj) {
    GMesCreate(0x1A, 0xA, 0xA0, 0x1C);
    pumpPumpAway_WaitTime = 0x12D;
    obj->func = pumpPumpAway_MainPump;
}

// Start the music and wait for the "start" message.
void pumpPumpAway_MainStartWait(omObjData *obj) {
    if (++pumpPumpAway_StartTime == 33) {
        HuAudSeqPlay(0x2E);
    }
    if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
        obj->func = pumpPumpAway_MainPumpStart;
        pumpPumpAway_StateStep = 1;
    }
}

// Show the "start" message.
void pumpPumpAway_MainStart(omObjData *obj) {
    GMesCreate(5);
    obj->func = pumpPumpAway_MainStartWait;
    pumpPumpAway_StateStep = 1;
}

// Blank the screen and leave.
void pumpPumpAway_Exit(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Leave once the screen has faded out.
void pumpPumpAway_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = pumpPumpAway_Exit;
    }
}

// Fade out and leave early when asked to.
void pumpPumpAway_QuitCheck(omObjData *obj) {
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 20);
        obj->func = pumpPumpAway_ExitWait;
        HuAudSeqFadeOut(30);
        HuAudFXFadeOutAll(30);
    }
}

// Add the pending step to the state.
void pumpPumpAway_StateAdvance(void) {
    pumpPumpAway_State += pumpPumpAway_StateStep;
    pumpPumpAway_StateStep = 0;
}

// Advance the state and leave after the last one.
void pumpPumpAway_StateUpdate(omObjData *obj) {
    pumpPumpAway_StateAdvance();
    switch (pumpPumpAway_State) {
        case 0:
            break;
        case 1:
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
        case 10:
            break;
        case 11:
            WipeCreateOut(0, 0x14);
            obj->func = pumpPumpAway_ExitWait;
            break;
    }
}

// Clear the player values.
void pumpPumpAway_PlayerInit(void) {
    PumpPumpAwayPlayer *slot;
    s32 i;

    for (i = 0; i < 4; i++) {
        slot = &pumpPumpAway_Player[i];
        slot->id = -1;
        slot->obj = 0;
        slot->motionStep = 0;
        slot->motionSet = 0;
        slot->fuel = 0;
        slot->strokeFuel = 0;
        slot->unused1C = 0;
        slot->isCom = 0;
        slot->difficulty = 0;
        slot->comInterval = 0;
    }
}

// Clear the pump values.
void pumpPumpAway_PumpInit(void) {
    PumpPumpAwayPump *slot;
    s32 i;

    for (i = 0; i < 2; i++) {
        slot = &pumpPumpAway_Pump[i];
        slot->state = -1;
    }
}

// Clear the tank values.
void pumpPumpAway_TankInit(void) {
    PumpPumpAwayTank *slot;
    s32 i;

    for (i = 0; i < 2; i++) {
        slot = &pumpPumpAway_Tank[i];
        slot->state = -1;
        slot->step = 0;
        slot->level = 0;
        slot->fuel = 0;
    }
}

// Clear the rocket values.
void pumpPumpAway_RocketInit(void) {
    PumpPumpAwayRocket *slot;
    s32 i;

    for (i = 0; i < 2; i++) {
        slot = &pumpPumpAway_Rocket[i];
        slot->state = -1;
        slot->flyStep = 0;
        slot->landStep = 0;
        slot->engineStep = 0;
        slot->engineLevel = 0;
        slot->fuel = 0;
        slot->height = 0;
        slot->puffHeight = 0;
        slot->speed = 0;
        slot->landed = 0;
        slot->wobbleAngle = 0;
    }
}

// Clear the height display values.
void pumpPumpAway_HeightDispInit(void) {
    PumpPumpAwayHeightDisp *disp;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        disp = &pumpPumpAway_HeightDisp[i];
        disp->state = -1;
        disp->file = 0;
        disp->texture = 0;
        disp->model = 0;
        disp->alpha = 0;
        for (j = 0; j < 8; j++) {
            disp->digitPos[j] = 0;
        }
    }
}

// Clear the smoke values.
void pumpPumpAway_SmokeInit(void) {
    PumpPumpAwaySmoke *slot;
    s32 i;

    for (i = 0; i < 2; i++) {
        slot = &pumpPumpAway_Smoke[i];
        slot->state = -1;
        slot->alpha = 0;
    }
}

// Clear the parachute values.
void pumpPumpAway_ParachuteInit(void) {
    PumpPumpAwayParachute *parachute = &pumpPumpAway_Parachute;

    parachute->state = -1;
    parachute->side = -1;
    parachute->angle = 0;
}

// Clear the puff values.
void pumpPumpAway_PuffInit(void) {
    PumpPumpAwayPuff *slot;
    s32 i;

    for (i = 0; i < 20; i++) {
        slot = &pumpPumpAway_Puff[i];
        slot->state = -1;
        slot->alpha = 0;
        slot->speed = 0;
        slot->obj = 0;
    }
}

// Clear the height marker values.
void pumpPumpAway_MarkerInit(void) {
    PumpPumpAwayMarker *slot;
    s32 i;

    for (i = 0; i < 2; i++) {
        slot = &pumpPumpAway_Marker[i];
        slot->state = -1;
        slot->step = 0;
        slot->bobAngle = 0;
        slot->stopped = 0;
    }
    pumpPumpAway_MarkerModel = 0;
}

// Clear the record marker values.
void pumpPumpAway_RecordLineInit(void) {
    pumpPumpAway_RecordLine = -1;
    pumpPumpAway_RecordLineHeight = 0;
    pumpPumpAway_SceneryStopped = 0;
}

// Clear the values of the first flying kind.
void pumpPumpAway_Flyer1Init(void) {
    PumpPumpAwayFlyer *slot;
    s32 i;

    for (i = 0; i < 4; i++) {
        slot = &pumpPumpAway_Flyer1[i];
        slot->state = -1;
        slot->stopped = 0;
        slot->dir = 0;
        slot->speed = 0;
        slot->bobAngle = 0;
    }
    pumpPumpAway_Flyer1Model = 0;
}

// Clear the values of the second flying kind.
void pumpPumpAway_Flyer2Init(void) {
    PumpPumpAwayFastFlyer *slot;
    s32 i;

    for (i = 0; i < 4; i++) {
        slot = &pumpPumpAway_Flyer2[i];
        slot->state = -1;
        slot->stopped = 0;
        slot->dir = 0;
        slot->speed = 0;
    }
    pumpPumpAway_Flyer2Model = 0;
}

// Clear the swaying object values.
void pumpPumpAway_SwayInit(void) {
    PumpPumpAwayDecor *decor;
    s32 i;

    for (i = 0; i < 6; i++) {
        decor = &pumpPumpAway_Sway[i];
        decor->state = -1;
        decor->stopped = 0;
        decor->angle = 1.0f;
    }
    pumpPumpAway_SwayModel = 0;
}

// Clear the pulsing object values.
void pumpPumpAway_PulseInit(void) {
    PumpPumpAwayDecor *decor;
    s32 i;

    for (i = 0; i < 6; i++) {
        decor = &pumpPumpAway_Pulse[i];
        decor->state = -1;
        decor->stopped = 0;
        decor->angle = 1.0f;
    }
    pumpPumpAway_PulseModel = 0;
}

// Clear all values.
void pumpPumpAway_ValuesInit(void) {
    pumpPumpAway_State = 0;
    pumpPumpAway_StateStep = 0;
    pumpPumpAway_WaitTime = 0;
    pumpPumpAway_Team0Count = 0;
    pumpPumpAway_Team1Count = 0;
    pumpPumpAway_TurnDelay = 30;
    pumpPumpAway_FuelBoth = 0;
    pumpPumpAway_PlayerInit();
    pumpPumpAway_PumpInit();
    pumpPumpAway_TankInit();
    pumpPumpAway_RocketInit();
    pumpPumpAway_HeightDispInit();
    pumpPumpAway_SmokeInit();
    pumpPumpAway_ParachuteInit();
    pumpPumpAway_PuffInit();
    pumpPumpAway_MarkerInit();
    pumpPumpAway_RecordLineInit();
    pumpPumpAway_Flyer1Init();
    pumpPumpAway_Flyer2Init();
    pumpPumpAway_SwayInit();
    pumpPumpAway_PulseInit();
}

// Add all objects.
void pumpPumpAway_ObjectsAdd(void) {
    pumpPumpAway_ValuesInit();
    pumpPumpAway_SkyAdd();
    pumpPumpAway_GroundAdd();
    pumpPumpAway_Scenery1Add();
    pumpPumpAway_Scenery2Add();
    pumpPumpAway_PlayersAdd();
    pumpPumpAway_PumpsAdd();
    pumpPumpAway_TanksAdd();
    pumpPumpAway_RocketsAdd();
    pumpPumpAway_ParachuteAdd();
    pumpPumpAway_SmokeAdd();
    pumpPumpAway_PuffsAdd();
    pumpPumpAway_HeightDispAdd();
    pumpPumpAway_RecordDispAdd();
    pumpPumpAway_RecordLineAdd();
    pumpPumpAway_MarkersAdd();
    pumpPumpAway_Flyer1Add();
    pumpPumpAway_Flyer2Add();
    pumpPumpAway_SwayAdd();
    pumpPumpAway_PulseAdd();
    pumpPumpAway_FadeAdd();
}

// Create everything, fade in and start the flow.
void pumpPumpAway_Start(omObjData *obj) {
    pumpPumpAway_ObjectsAdd();
    WipeCreateIn(0xFF, 16);
    obj->func = pumpPumpAway_StateUpdate;
    omAddObj(0x32, 0, 0, -1, pumpPumpAway_CameraInit);
    omAddObj(800, 0, 0, -1, pumpPumpAway_MainStart);
}

// Do nothing.
void pumpPumpAway_ViewUnused(void) {
}

// Set up the view object, scissor and viewport.
void pumpPumpAway_ViewCreate(void) {
    omObjData *obj;
    s32 i;

    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 1;
    omSetStatBit(obj, 0xA0);
    omCameraInit(1);
    omCameraViewAddMulti(1);
    for (i = 0; i < 1; i++) {
        ScissorSet(i, pumpPumpAway_ViewTbl[i].scissor[0], pumpPumpAway_ViewTbl[i].scissor[1], pumpPumpAway_ViewTbl[i].scissor[2], pumpPumpAway_ViewTbl[i].scissor[3]);
        ViewportSet(i, pumpPumpAway_ViewTbl[i].viewport[0], pumpPumpAway_ViewTbl[i].viewport[1], pumpPumpAway_ViewTbl[i].viewport[2], pumpPumpAway_ViewTbl[i].viewport[3], pumpPumpAway_ViewTbl[i].viewport[4], pumpPumpAway_ViewTbl[i].viewport[5]);
        Hu3DCamSetPerspective(i, pumpPumpAway_ViewTbl[i].fov, 80.0f, 8000.0f);
    }
}

// Set up objects, lights and the two main objects.
void pumpPumpAway_Setup(void) {
    Hu3DAnimInit(50);
    HmfSprInit(100);
    omInitObjMan(100, 0);
    omSysObjInit();
    pumpPumpAway_ViewCreate();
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
    GMesPreload(pumpPumpAway_PreloadCharFile, 0);
    GMesPreload(pumpPumpAway_PreloadCharFile, 1);
    omAddObj(1000, 0, 0, -1, pumpPumpAway_Start);
    omAddObj(1000, 0, 0, -1, pumpPumpAway_QuitCheck);
    pumpPumpAway_EntryInit();
}

const s16 pumpPumpAway_PreloadCharFile[] = { -32160, -32159, -32158, 0 };
