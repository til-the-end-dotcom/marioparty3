#include "common.h"
#include "stormChasers.h"

typedef struct StormChasersCloud {
    /* 0x00 */ s32 state;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 heading;
    /* 0x0C */ s32 turnTimer;
    /* 0x10 */ s32 turnMode;
    /* 0x14 */ f32 turnRate;
    /* 0x18 */ omObjData *obj;
    /* 0x1C */ s16 sfxNoA;
    /* 0x1E */ s16 sfxNoB;
} StormChasersCloud; // sizeof 0x20
extern StormChasersCloud stormChasers_Cloud;
typedef struct StormChasersRain {
    /* 0x00 */ s32 state;
    /* 0x04 */ f32 scroll;
    /* 0x08 */ f32 alpha;
} StormChasersRain;
extern s32 stormChasers_Rain;
extern f32 stormChasers_RainScroll;
extern f32 stormChasers_RainAlpha;
extern u8 D_800D6A90_main;
void Hu3DModelObjTexScrollSet(s16, f32, f32, s32, s32, char *, s32);
extern s32 stormChasers_State;
extern s32 stormChasers_StateStep;
extern s32 fontcolor;
extern u16 stormChasers_HudSprite;
extern f32 stormChasers_HudX;
extern f32 stormChasers_HudY;

void stormChasers_Setup(void);

void stormChasers_HudAdd(void);
void stormChasers_BackdropAdd(void);
void stormChasers_PuffsAdd(void);
void stormChasers_CloudAdd(void);
void stormChasers_RainAdd(void);
void stormChasers_MolesAdd(void);
void stormChasers_PlantsAdd(void);
void stormChasers_PlayersAdd(void);
void stormChasers_ValuesInit(void);

extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];

void stormChasers_ExitWait(omObjData *obj);

void stormChasers_HudCreate(omObjData *obj);

void stormChasers_BackdropCreate(omObjData *);

void stormChasers_CloudCreate(omObjData *);

extern s32 stormChasers_WaitTime;

extern s32 stormChasers_WaitTime;
void stormChasers_MainResult(omObjData *obj);

void stormChasers_MainStartWait(omObjData *obj);

typedef struct StormChasersPlayer {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 isCpu;
    /* 0x08 */ s32 arrived;
    /* 0x0C */ s32 startNo;
    /* 0x10 */ char unk_10[4];
    /* 0x14 */ s32 rain;
    /* 0x18 */ s32 pose;
    /* 0x1C */ s32 place;
    /* 0x20 */ s32 knockState;
    /* 0x24 */ f32 knockY;
    /* 0x28 */ f32 knockVelY;
    /* 0x2C */ f32 knockGravity;
    /* 0x30 */ f32 knockYaw;
    /* 0x34 */ f32 knockSpeed;
    /* 0x38 */ f32 savedYaw;
    /* 0x3C */ s32 knockMotion;
    /* 0x40 */ s32 cpuWait;
    /* 0x44 */ omObjData *obj;
    /* 0x48 */ f32 cpuRange;
    /* 0x4C */ s32 cpuDelay;
    /* 0x50 */ s32 cpuTimer;
    /* 0x54 */ s16 cpuStickX;
    /* 0x56 */ s16 cpuStickY;
} StormChasersPlayer; // sizeof 0x58

extern StormChasersPlayer stormChasers_Players[4];

typedef struct StormChasersPlant {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 wait;
    /* 0x08 */ s32 done;
    /* 0x0C */ f32 velY;
    /* 0x10 */ f32 gravity;
    /* 0x14 */ s32 airTime;
    /* 0x18 */ f32 startX;
    /* 0x1C */ f32 startZ;
    /* 0x20 */ s16 sfxNo;
    /* 0x24 */ omObjData *obj;
} StormChasersPlant; // sizeof 0x28

extern StormChasersPlant stormChasers_Plants[4];

typedef struct StormChasersPuff {
    /* 0x00 */ s32 state;
    /* 0x04 */ char unk_04[0x8];
} StormChasersPuff; // sizeof 0xC

extern StormChasersPuff stormChasers_Puffs[4];

typedef struct StormChasersMole {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 frame;
    /* 0x08 */ s32 timer;
    /* 0x0C */ s32 alpha;
    /* 0x10 */ omObjData *obj;
} StormChasersMole; // sizeof 0x14

extern StormChasersMole stormChasers_Moles[2];

void stormChasers_MainWalkWait();

void stormChasers_MainPlay(omObjData *obj);

void stormChasers_PuffCreate(omObjData *obj);

void stormChasers_MoleCreate(omObjData *);

void stormChasers_VecToPolar(Vec *from, Vec *to, Vec *out);

void stormChasers_RainCreate(omObjData *obj);

extern u16 stormChasers_CameraDone;
extern s32 stormChasers_StartNo;

void stormChasers_PlantCreate(omObjData *);

extern s32 stormChasers_StartFrame;
void stormChasers_MainTimerStart(omObjData *obj);

void MgFlowStateSet(s8);
void stormChasers_MainUpdate(omObjData *);
void stormChasers_CameraInit(omObjData *obj);

void stormChasers_MainFinish(omObjData *obj);

void stormChasers_ResultSet(void);

void stormChasers_MoleAct(omObjData *);

typedef struct StormChasersThrowView {
    s32 state;
    char pad4[8];
    f32 speed;
    f32 accel;
    char pad14[4];
    f32 x;
    f32 z;
    char pad20[8];
} StormChasersThrowView;
typedef struct StormChasersThrowerView {
    s32 state;
    char pad4[8];
    s32 startNo;
    char pad10[0x34];
    omObjData *obj;
    char pad48[0x10];
} StormChasersThrowerView;
extern f32 stormChasers_PlantRotTbl[][5];

extern s32 D_800A178C_main[][6];
void CharVoicePlay(s32);
typedef struct StormChasersPoseView {
    char pad0[0x18];
    s32 pose;
    char pad1C[0x3C];
} StormChasersPoseView;
typedef struct StormChasersYawView {
    char pad0[0x3C];
    s32 yaw;
} StormChasersYawView;

typedef struct StormChasersGrowView {
    s32 state;
    s32 wait;
    s32 done;
    char padC[0x14];
    s16 sfxNo;
    char pad22[6];
} StormChasersGrowView;
typedef struct StormChasersPlaceView {
    char pad0[0x1C];
    s32 place;
    char pad20[0x38];
} StormChasersPlaceView;
extern s32 stormChasers_HasWinner;

typedef struct StormChasersTurnView {
    char pad0[0x3C];
    f32 yaw;
} StormChasersTurnView;
typedef struct StormChasersStartView {
    char pad0[0xC];
    s32 startNo;
    char pad10[0x48];
} StormChasersStartView;

typedef struct StormChasersHoldView {
    s32 state;
    s32 active;
    char pad8[0x1C];
    omObjData *obj;
} StormChasersHoldView;
void stormChasers_PuffStart(omObjData *);
extern const char stormChasers_ItemHookName[];
void Hu3DModelHookSet(s16, s16, char *);
void Hu3DMotionOverlaySet(s16, s16, s32);
extern f32 stormChasers_StartRotTbl[][5];

void HuTexSizeGet(char *, void *);
void stormChasers_RainUpdate(omObjData *);
extern omObjData *stormChasers_CloudObj;
extern s16 D_8010CCDC_storm_chasers;
extern s16 D_8010CCDE_storm_chasers;
extern f32 stormChasers_PlantXTbl[][2];
extern f32 stormChasers_PlantZTbl[][2];
extern u16 stormChasers_RainTexSize[];
extern omObjData *stormChasers_RainObj;

void stormChasers_PlayerCreate(omObjData *obj);
extern u16 D_800EC280_minigame;
extern omObjData *D_800EC598_minigame[];

typedef struct StormChasersPlayerView {
    s32 state;
    char pad4[0x40];
    omObjData *obj;
    char pad48[0x10];
} StormChasersPlayerView;
typedef struct StormChasersPuffView {
    s32 state;
    s32 alpha;
    omObjData *obj;
} StormChasersPuffView;
void stormChasers_PuffUpdate(omObjData *obj);
extern s32 stormChasers_PuffSfxNo;

extern s16 D_800EC1B8_minigame;
extern s16 D_800EBE28_minigame;
extern const s16 stormChasers_GameText[];
void MgFlowInit(void *);
extern u8 stormChasers_FlowData[];
void stormChasers_ViewInit(void);

typedef struct StormChasersHudWork {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ char unk05[0xAF];
} StormChasersHudWork; // sizeof 0xB4
extern s16 stormChasers_HudSpriteFile;
extern omObjData *D_800EC1C0_minigame[];
extern f32 D_800EB73C_minigame;
void MgFloorTiltScaleSet(omObjData *, f32);
void MgFloorSlowdownSet(omObjData *, f32);
void MgFloorGripSet(omObjData *, f32);
void MgObjCircleInSet(omObjData *, f32, f32);

extern s32 D_8010CCC4_storm_chasers;
extern s32 D_8010CCC8_storm_chasers;
extern s32 D_8010CCCC_storm_chasers;

typedef struct StormChasersView {
    /* 0x00 */ f32 scissor[4];
    /* 0x10 */ f32 viewport[6];
    /* 0x28 */ f32 fov;
} StormChasersView; // sizeof 0x2C
extern StormChasersView stormChasers_ViewTbl[];

void HuMtxTransF(f32 (*)[4], f32, f32, f32);
extern u8 stormChasers_PlantAnimNo;

void MgPlayerMain(omObjData *);

extern s32 stormChasers_MoleFrameTbl[];
extern s32 stormChasers_DirtDigFrameTbl[];
extern s32 stormChasers_DirtOutFrameTbl[];
f32 stormChasers_AngleGet(f32 x, f32 z);

void HmfAnimTimeSet(s16, s16);

// Overlay entry point.
void stormChasers_OvlEntry(void) {
    stormChasers_Setup();
}

// Set the drawing mode for solid pictures.
Gfx **stormChasers_DrawModeOpaqueSet(Gfx **gfxp) {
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

// Set the drawing mode for see-through pictures.
Gfx **stormChasers_DrawModeXluSet(Gfx **gfxp) {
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

// Set the alpha used for drawing.
Gfx **stormChasers_DrawAlphaSet(Gfx **gfx, u8 alpha) {
    Gfx *g = *gfx;

    gDPSetPrimColor(g++, 0, 0, 255, 255, 255, alpha);
    *gfx = g;
    return gfx;
}

// Clear a player's controller input.
void stormChasers_ComPadClear(s32 arg0) {
    D_800CDA7C_main[GwPlayer[arg0].pad] = 0;
    D_800D5558_main[GwPlayer[arg0].pad] = 0;
    D_800CBB6E_main[GwPlayer[arg0].pad] = 0;
    D_800D20A1_main[GwPlayer[arg0].pad] = 0;
}

// Arc tangent in radians.
f32 stormChasers_Atan(f32 x) {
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

#define ST_IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define ST_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

// Distance, pitch and yaw from one point to another.
void stormChasers_VecToPolar(Vec *from, Vec *to, Vec *out) {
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
    if (ST_IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        if (d.x != 0.0f && d.z != 0.0f) {
            yaw = stormChasers_Atan(d.x / d.z) * 57.29577951308232;
        } else if (d.z == 0.0f) {
            yaw = (d.x >= 0.0f) ? 90.0f : 270.0f;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = stormChasers_Atan(d.y / len) * 57.29577951308232;
        } else {
            pitch = 0.0f;
        }
        yaw = ST_WRAP360(yaw);
        pitch = ST_WRAP360(pitch + 90.0f);
    }
    if (ST_IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = HuSqrtf(d.y * d.y + len * len);
    out->z = yaw;
    out->x = len;
}

// Print debug text in a color.
void stormChasers_DebugPrint(s32 arg0, s32 arg1, s8 *arg2, s32 arg3) {
    fontcolor = arg3 & 0xFFFF;
    print8(arg0 & 0xFFFF, arg1 & 0xFFFF, arg2);
}

// Angle of an x and z offset, 0 to 360 degrees.
f32 stormChasers_AngleGet(f32 x, f32 z) {
    f32 angle = atan2df(x, z);

    if (angle > 360.0) {
        angle -= 360.0;
    } else if (angle < 0.0) {
        angle += 360.0;
    }
    return angle;
}

// Distance and yaw between two points on the ground.
void stormChasers_FlatVecToPolar(f32 x, f32 z, f32 x2, f32 z2, Vec *out) {
    Vec from;
    Vec to;

    to.x = x;
    to.y = 0.0f;
    to.z = z;
    from.x = x2;
    from.y = 0.0f;
    from.z = z2;
    stormChasers_VecToPolar(&from, &to, out);
}

// Keep the screen picture in place.
void stormChasers_HudSpriteUpdate(void) {
    espPosSet(stormChasers_HudSprite, (s16)(s32)stormChasers_HudX, (s16)(s32)stormChasers_HudY);
}

// Create the screen picture and set up what the camera follows.
void stormChasers_HudCreate(omObjData *obj) {
    StormChasersHudWork *work;
    u16 index;

    stormChasers_HudX = 160.0f;
    stormChasers_HudY = 120.0f;
    stormChasers_HudSpriteFile = espFileLoad(0x500000);
    stormChasers_HudSprite = InitEspriteSlot(stormChasers_HudSpriteFile, 0, 0);
    espAttrSet(stormChasers_HudSprite, 0x5000);
    espPosSet(stormChasers_HudSprite, (s16)(s32)stormChasers_HudX, (s16)(s32)stormChasers_HudY);
    index = D_800EBE28_minigame++;
    D_800EC1C0_minigame[index] = obj;
    obj->data = work = HuMemAllocTag(sizeof(StormChasersHudWork), 31000);
    memset(work, 0, sizeof(StormChasersHudWork));
    work->unk03 = 1;
    work->unk04 = 0;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, D_800EB73C_minigame);
    MgObjCircleInSet(D_800EC1C0_minigame[0], 0.0f, 500.0f);
    obj->func = (void (*)(omObjData *))stormChasers_HudSpriteUpdate;
}

// Add the screen picture object.
void stormChasers_HudAdd(void) {
    omAddObj(150, 1, 0, -1, stormChasers_HudCreate);
}

typedef struct StormChasersBackdrop {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 sprite;
    /* 0x08 */ s32 model;
    /* 0x0C */ HuSprite_Unk84_Struct *image;
} StormChasersBackdrop; // sizeof 0x10
extern StormChasersBackdrop stormChasers_Backdrop;

// Draw the bottom part of the background picture.
void stormChasers_BackdropDraw(Gfx **gfxp) {
    Gfx *gfx;
    s32 y;
    StormChasersBackdrop *bg = &stormChasers_Backdrop;

    if (bg->state != -1) {
        gfxp = stormChasers_DrawModeOpaqueSet(gfxp);
        gfx = *gfxp;
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        gDPLoadTLUT_pal256(gfx++, stormChasers_Backdrop.image->unk0C);
        for (y = 0; y < 0x6A; y += 2) {
            gDPLoadTextureTile(gfx++, bg->image->unk08, G_IM_FMT_CI, G_IM_SIZ_8b, 320, 240, 0, y, 320, y + 2, 0, 0, 0, 0, 0, 0, 0);
            gDPSetTileSize(gfx++, 0, 0, 0, 320 << 2, 2 << 2);
            gSPTextureRectangle(gfx++, 0, (y + 0x86) << 2, 320 << 2, (y + 0x88) << 2, 0, 0, 0, 1 << 10, 1 << 10);
        }
        *gfxp = gfx;
    }
}

// Does nothing.
void stormChasers_BackdropUpdate(void) {
}

extern s32 stormChasers_BackdropFile;
extern s32 stormChasers_BackdropModel;
extern HuSprite_Unk84_Struct *stormChasers_BackdropImage;

void stormChasers_BackdropDraw();
void stormChasers_BackdropUpdate();

// Load the background picture.
void stormChasers_BackdropCreate(omObjData *obj) {
    stormChasers_BackdropFile = espFileLoad(0x500001);
    stormChasers_BackdropImage = HuSprResGet(stormChasers_BackdropFile);
    stormChasers_BackdropModel = ((s32(*)(s32, void (*)(Gfx **, s32, s32), u8))Hu3DHookFuncCreate)(0, stormChasers_BackdropDraw, 2);
    Hu3DModelCameraSet(stormChasers_BackdropModel, 1);
    obj->func = stormChasers_BackdropUpdate;
    stormChasers_Backdrop.state = 0;
}

// Add the background object.
void stormChasers_BackdropAdd(void) {
    omAddObj(160, 1, 0, -1, stormChasers_BackdropCreate)->work[0] = 0;
}

// Start a puff in front of a player.
void stormChasers_PuffStart(omObjData *obj) {
    StormChasersPuffView *slot = (StormChasersPuffView *)&stormChasers_Puffs[obj->work[0]];

    slot->state = 1;
    slot->obj->trans.x = obj->trans.x;
    slot->obj->trans.y = 100.0f;
    slot->obj->trans.z = obj->trans.z + 80.0f;
    if (stormChasers_PuffSfxNo == -1) {
        stormChasers_PuffSfxNo = HuAudFXPlay(0x487);
    }
}

// Grow and fade a puff.
void stormChasers_PuffUpdate(omObjData *obj) {
    StormChasersPuffView *slot = (StormChasersPuffView *)&stormChasers_Puffs[obj->work[0]];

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
                obj->scale.x += 0.1;
                obj->scale.y += 0.1;
                obj->scale.z += 0.1;
            } else {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                slot->alpha = 0xFF;
                slot->state = 0;
                obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
            }
            break;
    }
}

// Create one player's puff, hidden.
void stormChasers_PuffCreate(omObjData *obj) {
    StormChasersPlayerView *src;
    StormChasersPuffView *slot;

    obj->model[0] = ModelRead3(0x50000D, 0x289);
    Hu3DModelColorChangeInit(obj->model[0]);
    Hu3DModelTPLvlSet(obj->model[0], 0xFF);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    src = (StormChasersPlayerView *)&stormChasers_Players[obj->work[0]];
    obj->trans.x = src->obj->trans.x;
    obj->trans.y = 100.0f;
    obj->trans.z = src->obj->trans.z + 80.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    Hu3DModelCameraSet(obj->model[0], 1);
    obj->func = stormChasers_PuffUpdate;
    slot = (StormChasersPuffView *)&stormChasers_Puffs[obj->work[0]];
    slot->state = 0;
    slot->alpha = 0xFF;
    slot->obj = obj;
}

// Add the four puff objects.
void stormChasers_PuffsAdd(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        omAddObj(0xd2, 1, 0, -1, stormChasers_PuffCreate)->work[0] = i;
    }
}

#define STORM_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

// Drift the storm cloud, curving at random and turning back at the edge.
void stormChasers_CloudWander(omObjData *obj) {
    StormChasersCloud *storm = &stormChasers_Cloud;
    f32 angle;

    if (storm->turnTimer > 0) {
        storm->turnTimer--;
    } else {
        storm->heading = ((rand8() << 8) | rand8()) % 360;
        storm->speed = (u8)(rand8() % 7) + 6;
        storm->turnTimer = (u8)(rand8() % 30) + 45;
        storm->turnMode = (u8)(rand8() % 3);
        if (storm->turnMode == 0) {
            storm->turnRate = (u8)(rand8() % 9) + 1;
            if (rand8() & 1) {
                storm->turnRate = -storm->turnRate;
            }
        } else {
            storm->turnRate = 0.0f;
        }
    }
    if (obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z > 160000.0f) {
        angle = stormChasers_AngleGet(obj->trans.x, obj->trans.z);
        storm->heading = STORM_WRAP360(angle + 135.0f + (u8)(rand8() % 90));
        storm->speed = (u8)(rand8() % 7) + 6;
        storm->turnTimer = (u8)(rand8() % 30) + 20;
        storm->turnRate = 0.0f;
    }
    storm->heading = STORM_WRAP360(storm->heading + storm->turnRate);
    obj->trans.x += sindf(storm->heading) * storm->speed;
    obj->trans.z += cosdf(storm->heading) * storm->speed;
}

// Lift the cloud away once the rain has faded.
void stormChasers_CloudLeave(omObjData *obj) {
    f32 scale;

    D_8010CCC4_storm_chasers = 0;
    D_8010CCC8_storm_chasers = 0;
    D_8010CCCC_storm_chasers = 0;
    if (stormChasers_RainAlpha > 0.0f) {
        return;
    }
    obj->trans.y += 20.0f;
    if (obj->trans.y > 1000.0f) {
        obj->trans.y = 1000.0f;
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
    } else {
        scale = (1000.0f - obj->trans.y) / 800.0f * 1.3;
        Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
    }
}

void stormChasers_CloudWander(omObjData *);
void HuAudFXPanSet(s16, s16);

// Move the storm cloud and pan its sounds to where it is.
void stormChasers_CloudUpdate(omObjData *obj) {
    StormChasersCloud *ctrl = &stormChasers_Cloud;
    f32 pan;
    s8 vol;

    if (ctrl->state == -1) {
        return;
    }
    if (stormChasers_State == 1 && (ctrl->sfxNoA == -1 || ctrl->sfxNoB == -1)) {
        ctrl->sfxNoA = HuAudFXPlay(0x481);
        ctrl->sfxNoB = HuAudFXPlay(0x482);
        HuAudFXVolSet(ctrl->sfxNoA, 64);
        HuAudFXVolSet(ctrl->sfxNoB, 64);
        HuAudFXPanSet(ctrl->sfxNoA, 64);
        HuAudFXPanSet(ctrl->sfxNoB, 64);
    }
    switch (stormChasers_State) {
        case 0:
        case 1:
            ctrl->heading = ((rand8() << 8) | rand8()) % 360;
            ctrl->speed = (u8)(rand8() % 7) + 6;
            ctrl->turnTimer = (u8)(rand8() % 30) + 45;
            ctrl->turnRate = 0;
            if (ctrl->sfxNoA != -1 && ctrl->sfxNoB != -1) {
                pan = (obj->trans.z + 400.0f) / 800.0f;
                HuAudFXVolSet(ctrl->sfxNoA, (s32)((1.0f - pan) * 64.0f) + 32);
                HuAudFXVolSet(ctrl->sfxNoB, (s32)(pan * 64.0f) + 32);
                pan = (obj->trans.x + 400.0f) / 800.0f;
                vol = (1.0f - pan) * 64.0f;
                HuAudFXPanSet(ctrl->sfxNoA, vol + 32);
                HuAudFXPanSet(ctrl->sfxNoB, vol + 32);
            }
            break;
        case 2:
            stormChasers_CloudWander(obj);
            pan = (obj->trans.z + 400.0f) / 800.0f;
            HuAudFXVolSet(ctrl->sfxNoA, (s32)((1.0f - pan) * 64.0f) + 32);
            HuAudFXVolSet(ctrl->sfxNoB, (s32)(pan * 64.0f) + 32);
            pan = (obj->trans.x + 400.0f) / 800.0f;
            vol = (1.0f - pan) * 64.0f;
            HuAudFXPanSet(ctrl->sfxNoA, vol + 32);
            HuAudFXPanSet(ctrl->sfxNoB, vol + 32);
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            stormChasers_CloudLeave(obj);
            if (ctrl->sfxNoA != -1) {
                HuAudFXFadeOut(ctrl->sfxNoA, 30);
                ctrl->sfxNoA = -1;
            }
            if (ctrl->sfxNoB != -1) {
                HuAudFXFadeOut(ctrl->sfxNoB, 30);
                ctrl->sfxNoB = -1;
            }
            break;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, -10.0f, obj->trans.z);
}

// Create the storm cloud and its shadow.
void stormChasers_CloudCreate(omObjData *obj) {
    obj->model[0] = ModelRead3(0x500006, 0x289);
    obj->model[1] = ModelRead(0, 0xC9);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 0.0f, 0.0f);
    obj->trans.x = 0.0f;
    obj->trans.y = 350.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, -10.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 1.5f, 1.5f, 1.5f);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    obj->func = stormChasers_CloudUpdate;
    stormChasers_Cloud.state = 0;
    D_8010CCDE_storm_chasers = -1;
    D_8010CCDC_storm_chasers = -1;
    stormChasers_CloudObj = obj;
}

// Add the cloud object.
void stormChasers_CloudAdd(void) {
    omAddObj(170, 2, 1, -1, stormChasers_CloudCreate);
}

// Scroll the rain under the cloud and fade it out after play.
void stormChasers_RainUpdate(omObjData *obj) {
    StormChasersRain *ghost = (StormChasersRain *)&stormChasers_Rain;
    StormChasersCloud *storm;

    if (ghost->state != -1 && (storm = &stormChasers_Cloud)->state != -1) {
        if (omPauseChk() + D_800D6A90_main == 0) {
            stormChasers_RainScroll -= 4.0f;
        }
        Hu3DModelObjTexScrollSet(obj->model[0], 0.0f, ghost->scroll, stormChasers_RainTexSize[0], stormChasers_RainTexSize[1], "247_1-ame", 0);
        obj->trans.x = storm->obj->trans.x;
        obj->trans.y = 0.0f;
        obj->trans.z = storm->obj->trans.z;
        if (stormChasers_State >= 3) {
            ghost->alpha -= 20.0f;
            if (ghost->alpha < 0.0f) {
                ghost->alpha = 0.0f;
                Hu3DModelAttrChange(obj->model[0], 4, 4);
            } else {
                Hu3DModelTPLvlSet(obj->model[0], ghost->alpha);
            }
        }
    }
}

// Create the rain.
void stormChasers_RainCreate(omObjData *obj) {
    s32 none;

    if (stormChasers_Cloud.state != (none = -1)) {
        obj->model[0] = ModelRead3(0x500007, 0x289);
        Hu3DModelVtxBufferCopy(obj->model[0]);
        Hu3DModelColorChangeInit(obj->model[0]);
        Hu3DModelTPLvlSet(obj->model[0], 0xFF);
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        do {
            HuTexSizeGet("247_ame_IA44", stormChasers_RainTexSize);
            obj->trans.x = stormChasers_CloudObj->trans.x;
        } while (0);
        obj->trans.y = 0.0f;
        obj->trans.z = stormChasers_CloudObj->trans.z;
        Hu3DModelCameraSet(obj->model[0], 1);
        obj->func = stormChasers_RainUpdate;
        stormChasers_Rain = 0;
        stormChasers_RainScroll = 0.0f;
        stormChasers_RainAlpha = 255.0f;
        stormChasers_RainObj = obj;
    }
}

// Add the rain object.
void stormChasers_RainAdd(void) {
    omSetStatBit(omAddObj(180, 1, 0, -1, stormChasers_RainCreate), 0xA0);
}

// A Monty Mole digs to a new spot, comes out, and goes back down.
void stormChasers_MoleAct(omObjData *obj) {
    StormChasersMole *slot = &stormChasers_Moles[obj->work[0]];
    f32 angle;
    f32 dist;

    if (slot->timer > 0) {
        slot->timer--;
        return;
    }
    switch (slot->state) {
        case 0:
            if (stormChasers_WaitTime <= 90) {
                break;
            }
            Hu3DModelAttrChange(obj->model[1], 4, 0);
            if (slot->state == 0) {
                angle = ((u8)(rand8() % 5) + 1) * 30;
                dist = ((rand8() & 3) + 1) * 80;
                if (obj->work[0] != 0) {
                    angle = ST_WRAP360(angle + 180.0f);
                }
                obj->trans.x = sindf(angle) * dist;
                obj->trans.y = 0.0f;
                obj->trans.z = cosdf(angle) * dist;
                slot->state = 1;
            }
            if (obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z > 122500.0f) {
                dist = stormChasers_AngleGet(obj->trans.x, obj->trans.z);
                obj->trans.x = sindf(dist) * (350 - (u8)(rand8() % 50));
                obj->trans.z = cosdf(dist) * (350 - (u8)(rand8() % 50));
            }
            HmfAnimTimeSet(obj->work[2], stormChasers_DirtDigFrameTbl[slot->frame]);
            slot->frame++;
            break;
        case 1:
            if (stormChasers_DirtDigFrameTbl[slot->frame] == -1) {
                HuAudFXPlay(0x483);
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                Hu3DModelAttrChange(obj->model[1], 4, 0);
                Hu3DModelAttrChange(obj->model[2], 4, 0);
                slot->frame = 0;
                slot->state = 2;
                Hu3DMotionAttrChange(obj->model[2], 1, 0);
                HmfAnimTimeSet(obj->work[1], stormChasers_MoleFrameTbl[slot->frame]);
                HmfAnimTimeSet(obj->work[2], stormChasers_DirtOutFrameTbl[slot->frame]);
                slot->frame++;
                Hu3DModelTPLvlSet(obj->model[2], slot->alpha);
            } else {
                HmfAnimTimeSet(obj->work[2], stormChasers_DirtDigFrameTbl[slot->frame]);
                slot->frame++;
            }
            break;
        case 2:
            if (stormChasers_MoleFrameTbl[slot->frame] == -1) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                Hu3DModelAttrChange(obj->model[2], 4, 4);
                Hu3DMotionTimeSet(obj->model[2], 0.0f);
                Hu3DMotionAttrChange(obj->model[2], 1, 1);
                slot->alpha = 255;
                slot->frame = 0;
                slot->timer = (u8)(rand8() % 75) + 75;
                slot->state = 0;
            } else {
                if (HmfModelData[obj->model[2]].unk40 > 30.0f) {
                    slot->alpha -= 52;
                    if (slot->alpha < 0) {
                        slot->alpha = 255;
                        Hu3DModelAttrChange(obj->model[2], 4, 4);
                    }
                }
                Hu3DModelTPLvlSet(obj->model[2], slot->alpha);
                HmfAnimTimeSet(obj->work[1], stormChasers_MoleFrameTbl[slot->frame]);
                HmfAnimTimeSet(obj->work[2], stormChasers_DirtOutFrameTbl[slot->frame]);
                slot->frame++;
            }
            break;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
}

// Run a Monty Mole while the game is on and hide it afterwards.
void stormChasers_MoleUpdate(omObjData *obj) {
    StormChasersMole *slot = &stormChasers_Moles[obj->work[0]];

    if (slot->state != -1) {
        switch (stormChasers_State) {
            case 0:
                break;
            case 1:
                break;
            case 2:
                stormChasers_MoleAct(obj);
                break;
            case 3:
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                Hu3DModelAttrChange(obj->model[2], 4, 4);
                slot->state = 0;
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
        }
    }
}

extern s32 stormChasers_MoleAnimNo;
extern s32 stormChasers_DirtAnimNo;
void HmfAnimFlagSet(s16, s32, s32);
void HmfAnimTimeSet(s16, s16);

// Create a Monty Mole with its dirt effects.
void stormChasers_MoleCreate(omObjData *obj) {
    void *data;
    s32 i;
    StormChasersMole *slot;

    obj->model[0] = ModelRead3(0x500008, 0x2A9);
    obj->model[1] = ModelRead3(0x50000A, 0x2A9);
    obj->model[2] = ModelRead3(0x50000C, 0x2A9);
    if (obj->work[0] == 0) {
        data = DataRead(0x500009);
        obj->work[1] = stormChasers_MoleAnimNo = (s16)HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "247_tyropu1_DEF");
        HuMemMemoryFreePerm(data);
        data = DataRead(0x50000B);
        obj->work[2] = stormChasers_DirtAnimNo = (s16)HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, "s247_004_DEF");
        HuMemMemoryFreePerm(data);
    } else {
        obj->work[1] = HmfAnimLink(HmfModelData[obj->model[0]].hmf, stormChasers_MoleAnimNo, 0, "247_tyropu1_DEF");
        obj->work[2] = HmfAnimLink(HmfModelData[obj->model[1]].hmf, stormChasers_DirtAnimNo, 0, "s247_004_DEF");
    }
    for (i = 0; i < 2; i++) {
        HmfAnimTimeSet(obj->work[i + 1], 0);
        HmfAnimFlagSet(obj->work[i + 1], 1, 1);
        Hu3DModelRemakeStatic(obj->model[i]);
        Hu3DModelDynamicFree(obj->model[i]);
        Hu3DModelAttrChange(obj->model[i], 4, 4);
    }
    Hu3DModelColorChangeInit(obj->model[2]);
    Hu3DModelTPLvlSet(obj->model[2], 0xFF);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DMotionTimeSet(obj->model[2], 0.0f);
    Hu3DMotionAttrChange(obj->model[2], 1, 1);
    Hu3DMotionAttrChange(obj->model[2], 2, 0);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = 1.3f;
    for (i = 1; i < 3; i++) {
        Hu3DModelPosSet(obj->model[i], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
    }
    for (i = 0; i < 3; i++) {
        Hu3DModelCameraSet(obj->model[i], 1);
    }
    obj->func = stormChasers_MoleUpdate;
    slot = &stormChasers_Moles[obj->work[0]];
    slot->state = 0;
    slot->frame = 0;
    slot->timer = (u8)(rand8() % 75) + 75;
    slot->alpha = 0xFF;
    slot->obj = obj;
}

// Add the two Monty Moles.
void stormChasers_MolesAdd(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        omAddObj(0x190, 3, 1, -1, stormChasers_MoleCreate)->work[0] = i;
    }
}

// Start a Piranha Plant's jump from the player to its spot.
void stormChasers_PlantThrowStart(omObjData *obj) {
    s32 index = obj->work[0];
    StormChasersThrowView *cloud = (StormChasersThrowView *)&stormChasers_Plants[index];
    StormChasersThrowerView *player = (StormChasersThrowerView *)&stormChasers_Players[index];

    obj->trans.x = player->obj->trans.x;
    obj->trans.y = 100.0f;
    obj->trans.z = player->obj->trans.z + 50.0f;
    obj->rot.y = stormChasers_PlantRotTbl[player->startNo][0];
    cloud->speed = 14.0f;
    cloud->accel = 2.0f;
    cloud->x = obj->trans.x;
    cloud->z = obj->trans.z;
    cloud->state = 2;
}

// Fly a Piranha Plant along its arc until it lands.
void stormChasers_PlantFly(omObjData *obj) {
    StormChasersPlant *link = &stormChasers_Plants[obj->work[0]];
    StormChasersPlayer *player = &stormChasers_Players[obj->work[0]];

    if (obj->trans.y > 0.0f) {
        obj->trans.y += link->velY;
        link->velY -= link->gravity;
        link->airTime++;
        obj->trans.x = link->startX - (link->startX - stormChasers_PlantXTbl[player->startNo][0]) * 0.05 * link->airTime;
        obj->trans.z = link->startZ - (link->startZ - stormChasers_PlantZTbl[player->startNo][0]) * 0.05 * link->airTime;
    } else {
        obj->trans.y = 0.0f;
        obj->trans.x = stormChasers_PlantXTbl[player->startNo][0];
        obj->trans.z = stormChasers_PlantZTbl[player->startNo][0];
        link->done = 1;
    }
    if (stormChasers_State == 5) {
        link->state = 10;
    }
}

// Start a landed plant growing.
void stormChasers_PlantGrowStart(omObjData *obj) {
    s32 index = obj->work[0];
    StormChasersGrowView *slot = (StormChasersGrowView *)&stormChasers_Plants[index];
    StormChasersPlaceView *player = (StormChasersPlaceView *)&stormChasers_Players[index];

    if (stormChasers_HasWinner == 1 && player->place == 0 && slot->sfxNo == -1) {
        slot->sfxNo = HuAudFXPlay(0x484);
    }
    if (player->place != 3) {
        Hu3DMotionAttrChange(obj->model[0], 1, 0);
        slot->state = 11;
    } else {
        slot->state = 12;
        slot->done = 2;
    }
}

// Loop the winning plant's second motion.
void stormChasers_PlantDance(omObjData *obj) {
    StormChasersPlant *slot = &stormChasers_Plants[obj->work[0]];

    Hu3DMotionCopy(obj->model[0], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    slot->state = 12;
}

// Play the growth up to the height for the player's place.
void stormChasers_PlantGrow(omObjData *obj) {
    StormChasersPlant *link = &stormChasers_Plants[obj->work[0]];
    StormChasersPlayer *player = &stormChasers_Players[obj->work[0]];
    f32 frame;

    if (player->rain != 0) {
        frame = D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - player->place * 60;
    } else {
        frame = D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 180;
    }
    if (HmfModelData[obj->model[0]].unk40 >= frame - 2.0f) {
        if (player->place == 0 && link->sfxNo != -1) {
            HuAudFXStop(link->sfxNo);
            link->sfxNo = -1;
        }
        Hu3DMotionTimeSet(obj->model[0], frame);
        Hu3DMotionAttrChange(obj->model[0], 1, 1);
        if (player->place == 0) {
            link->state = 13;
        } else {
            link->state = 12;
        }
        link->done = 2;
    }
}

void HmfAnimTimeSet(s16, s16);
void stormChasers_PlantFly(omObjData *);
void stormChasers_PlantGrow(omObjData *);

// Carry, throw and grow a plant, and take in rain during play.
void stormChasers_PlantUpdate(omObjData *obj) {
    StormChasersGrowView *slot = (StormChasersGrowView *)&stormChasers_Plants[obj->work[0]];
    StormChasersPlayer *player = &stormChasers_Players[obj->work[0]];
    Vec dist;
    f32 x;
    f32 z;

    if (slot->state == -1) {
        return;
    }
    switch (slot->state) {
        case 0:
            if (slot->wait == 0) {
                slot->state = 1;
                Hu3DModelAttrChange(obj->model[1], 4, 0);
            }
            obj->trans.x = player->obj->trans.x;
            obj->trans.y = 100.0f;
            obj->trans.z = player->obj->trans.z + 50.0f;
            break;
        case 1:
            stormChasers_PlantThrowStart(obj);
            break;
        case 2:
            stormChasers_PlantFly(obj);
            break;
        case 10:
            stormChasers_PlantGrowStart(obj);
            break;
        case 11:
            stormChasers_PlantGrow(obj);
            break;
        case 13:
            stormChasers_PlantDance(obj);
            break;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 1.0f, obj->trans.z + 10.0f);
    if (stormChasers_State == 2) {
        if (stormChasers_Cloud.state == -1) {
            return;
        }
        player = &stormChasers_Players[obj->work[0]];
        x = player->obj->trans.x + sindf(player->obj->rot.y) * 50.0f;
        z = player->obj->trans.z + sindf(player->obj->rot.y) * 50.0f;
        stormChasers_FlatVecToPolar(stormChasers_CloudObj->trans.x, stormChasers_CloudObj->trans.z, x, z, &dist);
        if ((dist.x < 0.0f ? -dist.x : dist.x) < 85.0f) {
            player->rain++;
            if (obj->work[2] == 0) {
                if (obj->work[3] < 2) {
                    obj->work[3]++;
                } else {
                    obj->work[2] = 1;
                }
            } else if (obj->work[3] != 0) {
                obj->work[3]--;
            } else {
                obj->work[2] = 0;
            }
            HmfAnimTimeSet(obj->work[1], obj->work[3]);
        } else {
            if (obj->work[3] != 0) {
                obj->work[3]--;
            }
            HmfAnimTimeSet(obj->work[1], obj->work[3]);
        }
    } else {
        HmfAnimTimeSet(obj->work[1], 0);
    }
    if (stormChasers_State == 8 && slot->sfxNo != -1) {
        HuAudFXFadeOut(slot->sfxNo, 30);
        slot->sfxNo = -1;
    }
}

// Create a player's Piranha Plant and put it in their hands.
void stormChasers_PlantCreate(omObjData *obj) {
    StormChasersPlayer *player;
    StormChasersPlant *link;
    void *data;

    obj->model[0] = ModelRead3(0x500002, 0x289);
    MotionRead(obj, 0, 0x500003);
    MotionRead(obj, 1, 0x500004);
    if (obj->work[0] == 0) {
        data = DataRead(0x500005);
        obj->work[1] = stormChasers_PlantAnimNo = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "pakkun_optimized_00_DEF");
        HuMemMemoryFreePerm(data);
    } else {
        obj->work[1] = HmfAnimLink(HmfModelData[obj->model[0]].hmf, stormChasers_PlantAnimNo, 0, "pakkun_optimized_00_DEF");
    }
    HmfAnimTimeSet(obj->work[1], 0);
    HmfAnimFlagSet(obj->work[1], 1, 1);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    obj->model[1] = ModelRead(0, 0xC9);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 10.0f, 0.0f);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionTimeSet(obj->model[0], 0.0f);
    Hu3DMotionAttrChange(obj->model[0], 2, 0);
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    player = &stormChasers_Players[obj->work[0]];
    obj->trans.x = player->obj->trans.x;
    obj->trans.y = player->obj->trans.y + 100.0f;
    obj->trans.z = player->obj->trans.z + 50.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 1.0f, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    obj->func = stormChasers_PlantUpdate;
    link = &stormChasers_Plants[obj->work[0]];
    link->state = 0;
    link->wait = 0;
    link->done = 0;
    link->airTime = 0;
    link->startX = 0.0f;
    link->startZ = 0.0f;
    link->sfxNo = -1;
    link->obj = obj;
    stormChasers_PlantAttach(obj);
}

// Add the four plants.
void stormChasers_PlantsAdd(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        omAddObj(300, 2, 2, -1, stormChasers_PlantCreate)->work[0] = i;
    }
}

// Put a plant back in the player's hands.
void stormChasers_PlantHold(omObjData *obj) {
    StormChasersHoldView *link = (StormChasersHoldView *)&stormChasers_Plants[obj->work[0]];

    if (link->state != -1) {
        Hu3DModelAttrChange(link->obj->model[0], 0x4000, 0x4000);
        Hu3DModelHookSet(link->obj->model[0], obj->model[0], stormChasers_ItemHookName);
        Hu3DMotionOverlaySet(obj->model[0], obj->motion[22], 1);
        obj->work[1] = 1;
        link->active = 1;
    }
}

// Attach a new plant to the player's hands.
void stormChasers_PlantAttach(omObjData *obj) {
    StormChasersPlayer *player = &stormChasers_Players[obj->work[0]];
    StormChasersHoldView *link = (StormChasersHoldView *)&stormChasers_Plants[obj->work[0]];

    Hu3DModelAttrChange(obj->model[0], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[0], player->obj->model[0], stormChasers_ItemHookName);
    Hu3DMotionOverlaySet(player->obj->model[0], player->obj->motion[22], 1);
    player->obj->work[1] = 1;
    link->active = 1;
}

#define SC_RAND3() ((u8)(rand8() % 3))
#define SC_WRAP(a) (((a) >= 360.0f) ? ((a) - 360.0f) : (((a) < 0.0f) ? ((a) + 360.0f) : (a)))

// Computer player: chase the cloud and stay inside the area.
void stormChasers_PlayerCpuStick(omObjData *obj) {
    Vec v;
    StormChasersPlayer *slot;
    StormChasersCloud *ctrl;
    f32 ang;

    slot = &stormChasers_Players[obj->work[0]];
    ctrl = &stormChasers_Cloud;
    if (obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z > 202500.0f) {
        ang = stormChasers_AngleGet(obj->trans.x, obj->trans.z);
        D_800CBB6E_main[GwPlayer[obj->work[0]].pad] = sindf(SC_WRAP(ang + 180.0f + SC_RAND3())) * 70.0f;
        D_800D20A1_main[GwPlayer[obj->work[0]].pad] = -(s32)(cosdf(SC_WRAP(ang + 180.0f + SC_RAND3())) * 70.0f);
        slot->cpuStickX = D_800CBB6E_main[GwPlayer[obj->work[0]].pad];
        slot->cpuStickY = D_800D20A1_main[GwPlayer[obj->work[0]].pad];
        slot->cpuTimer = (u8)(rand8() % 30) + slot->cpuDelay * 6;
    }
    if (slot->cpuTimer > 0) {
        slot->cpuTimer--;
        stormChasers_FlatVecToPolar(ctrl->obj->trans.x, ctrl->obj->trans.z, obj->trans.x, obj->trans.z, &v);
        if (slot->cpuRange < ((v.x < 0.0f) ? -v.x : v.x)) {
            D_800CBB6E_main[GwPlayer[obj->work[0]].pad] = sindf(SC_WRAP(v.z + SC_RAND3())) * 70.0f;
            D_800D20A1_main[GwPlayer[obj->work[0]].pad] = -(s32)(cosdf(SC_WRAP(v.z + SC_RAND3())) * 70.0f);
            slot->cpuStickX = D_800CBB6E_main[GwPlayer[obj->work[0]].pad];
            slot->cpuStickY = D_800D20A1_main[GwPlayer[obj->work[0]].pad];
            slot->cpuTimer = (u8)(rand8() % 30) + slot->cpuDelay * 6;
        }
        D_800CBB6E_main[GwPlayer[obj->work[0]].pad] = slot->cpuStickX;
        D_800D20A1_main[GwPlayer[obj->work[0]].pad] = slot->cpuStickY;
    } else {
        stormChasers_FlatVecToPolar(ctrl->obj->trans.x, ctrl->obj->trans.z, obj->trans.x, obj->trans.z, &v);
        D_800CBB6E_main[GwPlayer[obj->work[0]].pad] = sindf(SC_WRAP(v.z + SC_RAND3())) * 70.0f;
        D_800D20A1_main[GwPlayer[obj->work[0]].pad] = -(s32)(cosdf(SC_WRAP(v.z + SC_RAND3())) * 70.0f);
        slot->cpuStickX = D_800CBB6E_main[GwPlayer[obj->work[0]].pad];
        slot->cpuStickY = D_800D20A1_main[GwPlayer[obj->work[0]].pad];
        slot->cpuTimer = (u8)(rand8() % 30) + slot->cpuDelay * 6;
    }
}

typedef struct StormChasersMotion {
    /* 0x00 */ char unk00[0x3C];
    /* 0x3C */ f32 yaw;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk44[0xC];
    /* 0x50 */ u16 flags;
    /* 0x52 */ char unk52[0xA];
    /* 0x5C */ s32 ground;
} StormChasersMotion;

s32 MgPlayerMotionSet(omObjData *, u16);

// Knock a player into the air when they run into a Monty Mole.
void stormChasers_PlayerMoleCheck(omObjData *obj) {
    StormChasersPlayer *slot = &stormChasers_Players[obj->work[0]];
    StormChasersMotion *mot = obj->data;
    Vec dist;
    s32 i;
    StormChasersMole *mole;

    for (i = 0; i < 2; i++) {
        mole = &stormChasers_Moles[i];
        if (mole->state >= 2) {

            stormChasers_FlatVecToPolar(obj->trans.x, obj->trans.z, mole->obj->trans.x, mole->obj->trans.z, &dist);
            if ((dist.x < 0.0f ? -dist.x : dist.x) < 80.0f) {
                if (slot->knockMotion == 0) {
                    MgPlayerMotionSet(obj, 33);
                    slot->knockMotion = 1;
                    if (slot->isCpu == 0) {
                        omVibrate(obj->work[0], 2, 2, 20);
                    }
                }
                slot->savedYaw = mot->yaw;
                slot->knockYaw = mot->yaw = dist.z;
                slot->knockSpeed = mot->speed = 15.0f;
                slot->knockState = 2;
                slot->knockVelY = 12.0f;
                slot->knockGravity = 4.0f;
                slot->knockY = obj->trans.y;
            }
        }
    }
    if (slot->knockState > 0) {
        stormChasers_ComPadClear(obj->work[0]);
        if (slot->knockY > 0.0f) {
            mot->speed = slot->knockSpeed;
        }
        mot->yaw = slot->knockYaw;
    }
}

#define SC_WRAP(a) (((a) >= 360.0f) ? ((a) - 360.0f) : (((a) < 0.0f) ? ((a) + 360.0f) : (a)))
#define SC_RAND6() ((u8)(rand8() % 6))
extern s32 stormChasers_WalkTime;
extern f32 stormChasers_SpotXTbl[];
extern f32 stormChasers_SpotZTbl[];

// Walk a player back to their spot after time runs out.
void stormChasers_PlayerWalkToSpot(omObjData *obj) {
    Vec v;
    StormChasersPlayer *slot;
    StormChasersPlayer *other;
    StormChasersMotion *mot;
    s32 i;
    s32 hit;

    slot = &stormChasers_Players[obj->work[0]];
    mot = obj->data;
    if (slot->state < 20) {
        slot->state = 20;
    }
    if (stormChasers_WalkTime == 0) {
        mot->flags |= 0x400;
    }
    switch (slot->state) {
        case 20:
            if (slot->cpuWait > 0) {
                slot->cpuWait--;
                D_800CBB6E_main[GwPlayer[obj->work[0]].pad] = slot->cpuStickX;
                D_800D20A1_main[GwPlayer[obj->work[0]].pad] = slot->cpuStickY;
                return;
            }
            i = 0;
            hit = 0;
            for (; i < 4; i++) {
                if (i == obj->work[0]) {
                    continue;
                }
                other = &stormChasers_Players[i];
                if (other->state == -1) {
                    continue;
                }
                stormChasers_FlatVecToPolar(other->obj->trans.x, other->obj->trans.z, obj->trans.x, obj->trans.z, &v);
                if (((v.x < 0.0f) ? -v.x : v.x) < 150.0f) {
                    hit = 1;
                    break;
                }
            }
            if (hit) {
                if ((u8)(rand8() % 10)) {
                    slot->cpuStickX = D_800CBB6E_main[GwPlayer[obj->work[0]].pad] = sindf(SC_WRAP(v.z + 60.0f)) * 35.0f;
                    slot->cpuStickY = D_800D20A1_main[GwPlayer[obj->work[0]].pad] = -(s32)(cosdf(SC_WRAP(v.z + 60.0f)) * 35.0f);
                } else {
                    slot->cpuStickX = D_800CBB6E_main[GwPlayer[obj->work[0]].pad] = sindf(SC_WRAP(v.z + 180.0f)) * 35.0f;
                    slot->cpuStickY = D_800D20A1_main[GwPlayer[obj->work[0]].pad] = -(s32)(cosdf(SC_WRAP(v.z + 180.0f)) * 35.0f);
                }
                slot->cpuWait = 20;
                return;
            }
            stormChasers_FlatVecToPolar(stormChasers_SpotXTbl[slot->startNo * 3], stormChasers_SpotZTbl[slot->startNo * 3], obj->trans.x, obj->trans.z, &v);
            if (((v.x < 0.0f) ? -v.x : v.x) < 30.0f) {
                slot->state = 21;
                obj->trans.x = stormChasers_SpotXTbl[slot->startNo * 3];
                obj->trans.z = stormChasers_SpotZTbl[slot->startNo * 3];
                return;
            }
            D_800CBB6E_main[GwPlayer[obj->work[0]].pad] = sindf(SC_WRAP(v.z + SC_RAND6())) * 35.0f;
            D_800D20A1_main[GwPlayer[obj->work[0]].pad] = -(s32)(cosdf(SC_WRAP(v.z + SC_RAND6())) * 35.0f);
            break;
        case 21:
            if (mot->speed <= 0.0f) {
                slot->arrived = 1;
                mot->yaw = stormChasers_StartRotTbl[slot->startNo][0];
                slot->state = 22;
            }
            break;
    }
}

// Let go of the plant and turn.
void stormChasers_PlayerThrowPlant(omObjData *obj) {
    s32 idx = obj->work[0];
    StormChasersStartView *player = (StormChasersStartView *)&stormChasers_Players[idx];
    StormChasersTurnView *data = obj->data;
    StormChasersHoldView *link = (StormChasersHoldView *)&stormChasers_Plants[idx];

    if (link->active != 0) {
        HmfModelData[obj->model[0]].unk06 = 0xFF;
        Hu3DModelAttrChange(link->obj->model[0], 0x4000, 0);
        link->active = 0;
        stormChasers_PuffStart(obj);
    }
    data->yaw = stormChasers_StartRotTbl[player->startNo][0];
}

// Turn a player step by step until facing the front.
void stormChasers_PlayerTurn(omObjData *obj) {
    StormChasersStartView *player = (StormChasersStartView *)&stormChasers_Players[obj->work[0]];
    StormChasersTurnView *data = obj->data;
    f32 yaw;

    if (data->yaw != 0.0f) {
        if (data->yaw + stormChasers_PlantRotTbl[player->startNo][1] >= 360.0f) {
            yaw = data->yaw + stormChasers_PlantRotTbl[player->startNo][1] - 360.0f;
        } else {
            yaw = data->yaw + stormChasers_PlantRotTbl[player->startNo][1];
            if (yaw < 0.0f) {
                yaw += 360.0f;
            }
        }
        data->yaw = yaw;
    }
}

// Play the winning or losing pose.
void stormChasers_PlayerResultPose(omObjData *obj) {
    s32 index = obj->work[0];
    StormChasersPoseView *slot = (StormChasersPoseView *)&stormChasers_Players[index];
    StormChasersYawView *data = obj->data;
    s32 voice = D_800A178C_main[GwPlayer[index].chr][0];

    if (slot->pose == 1) {
        MgPlayerMotionSet(obj, 13);
        CharVoicePlay(voice | 0x2F);
        slot->pose = 2;
    } else if (slot->pose == 0) {
        MgPlayerMotionSet(obj, 14);
        slot->pose = 2;
    }
    data->yaw = 0;
}

const char stormChasers_ItemHookName[] = "item_hook";

// Run a player according to the game's state.
void stormChasers_PlayerUpdate(omObjData *obj) {
    StormChasersPlayer *slot = &stormChasers_Players[obj->work[0]];
    StormChasersMotion *mot;

    if (slot->state == -1) {
        return;
    }
    mot = obj->data;
    switch (stormChasers_State) {
        case 0:
        case 1:
            stormChasers_ComPadClear(obj->work[0]);
            if (obj->work[1] == 0) {
                stormChasers_PlantHold(obj);
            }
            obj->rot.y = 0.0f;
            mot->yaw = stormChasers_StartRotTbl[slot->startNo][0];
            break;
        case 2:
            if (slot->isCpu != 0) {
                stormChasers_ComPadClear(obj->work[0]);
                stormChasers_PlayerCpuStick(obj);
            }
            stormChasers_PlayerMoleCheck(obj);
            break;
        case 3:
            stormChasers_ComPadClear(obj->work[0]);
            stormChasers_PlayerWalkToSpot(obj);
            break;
        case 4:
        case 5:
            stormChasers_ComPadClear(obj->work[0]);
            stormChasers_PlayerThrowPlant(obj);
            break;
        case 6:
            stormChasers_ComPadClear(obj->work[0]);
            stormChasers_PlayerTurn(obj);
            break;
        case 7:
            stormChasers_ComPadClear(obj->work[0]);
            stormChasers_PlayerResultPose(obj);
            break;
        case 8:
            stormChasers_ComPadClear(obj->work[0]);
            break;
    }
    if (slot->knockMotion == 1 && HmfModelData[obj->model[0]].unk40 >= 10.0f) {
        Hu3DMotionAttrChange(obj->model[0], 1, 1);
        slot->knockMotion = 2;
    }
    if (slot->knockState > 0) {
        if (slot->knockY <= 0.0f && slot->knockState == 1) {
            mot->speed = slot->knockSpeed = obj->trans.y = 0.0f;
            Hu3DMotionAttrChange(obj->model[0], 1, 0);
            if (mot->ground & 2) {
                slot->knockState = 0;
                slot->knockMotion = 0;
            }
        } else {
            mot->speed = slot->knockSpeed;
            slot->knockY += slot->knockVelY;
            slot->knockVelY -= slot->knockGravity;
            obj->trans.y = slot->knockY;
            slot->knockState = 1;
        }
    }
    MgPlayerMain(obj);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 2.0f, obj->trans.z);
}

typedef struct StormChasersSetupData {
    /* 0x00 */ char unk00[0x40];
    /* 0x40 */ s32 unk40;
    /* 0x44 */ char unk44[0xA8];
    /* 0xEC */ s32 unkEC;
} StormChasersSetupData;
typedef struct StormChasersSetupView {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 isCpu;
    /* 0x08 */ s32 arrived;
    /* 0x0C */ s32 startNo;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 rain;
    /* 0x18 */ s32 pose;
    /* 0x1C */ s32 place;
    /* 0x20 */ s32 knockState;
    /* 0x24 */ char knockY[0x18];
    /* 0x3C */ s32 knockMotion;
    /* 0x40 */ s32 cpuWait;
    /* 0x44 */ omObjData *obj;
    /* 0x48 */ f32 cpuRange;
    /* 0x4C */ s32 cpuDelay;
    /* 0x50 */ s32 cpuTimer;
    /* 0x54 */ s16 cpuStickX;
    /* 0x56 */ s16 cpuStickY;
} StormChasersSetupView;
typedef struct StormChasersStart {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
    /* 0x08 */ f32 rotY;
    /* 0x0C */ char unk0C[8];
} StormChasersStart;
extern s32 D_800EBE24_minigame;
extern StormChasersStart stormChasers_StartTbl[];
void stormChasers_PlayerUpdate(omObjData *);
void MgPlayerHitFlagSet(omObjData *, s32, s32);

// Create a player in a corner and set up their computer skill.
void stormChasers_PlayerCreate(omObjData *obj) {
    u16 chr;
    s32 m0;
    s32 m2;
    s32 k1;
    s32 k2;
    StormChasersSetupData *data;
    StormChasersSetupView *s;

    k1 = 0x2B9;
    k2 = 0xC9;
    chr = GwPlayer[obj->work[0]].chr;
    m0 = D_800A178C_main[chr][0];
    m2 = D_800A178C_main[chr][2];
    MgPhysicsInit();
    MgPlayerCreate(obj, m0, m2, (u16)obj->work[0], k1, k2);
    data = obj->data;
    data->unkEC = 0;
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelAttrChange(obj->model[1], 0x60, 0x20);
    Hu3DModelAttrChange(obj->model[1], 0x180, 0x80);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    obj->model[3] = ModelRead3(3, 0x2BD);
    obj->model[4] = ModelRead3(4, 0x2BD);
    obj->model[8] = ModelRead3(8, 0x2BD);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 1, HuCharDataIdGet(chr, 1), 1, 0);
    MgPlayerMotionRegisterData(obj, 2, HuCharDataIdGet(chr, 2), 1, 0);
    MgPlayerMotionRegisterData(obj, 0x11, HuCharDataIdGet(chr, 0xE), 0, 0);
    MgPlayerMotionRegisterData(obj, 3, HuCharDataIdGet(chr, 0x1D), 1, 0);
    MgPlayerMotionRegisterData(obj, 4, HuCharDataIdGet(chr, 0x1E), 1, 0);
    MgPlayerMotionRegisterData(obj, 0x20, HuCharDataIdGet(chr, 0x22), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x16, HuCharDataIdGet(chr, 0x96), 1, 0);
    MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x2F), 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x37), 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0x21, HuCharDataIdGet(chr, 0x97), 2, 0);
    if (obj->work[0] == 0) {
        stormChasers_StartNo = rand8() & 3;
    } else {
        stormChasers_StartNo++;
        if (stormChasers_StartNo >= 4) {
            stormChasers_StartNo = 0;
        }
    }
    obj->trans.x = stormChasers_StartTbl[stormChasers_StartNo].x;
    obj->trans.y = 0.0f;
    obj->trans.z = stormChasers_StartTbl[stormChasers_StartNo].z;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 2.0f, obj->trans.z);
    obj->rot.y = stormChasers_StartTbl[stormChasers_StartNo].rotY;
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    MgPlayerMotionSet(obj, 0);
    D_800EBE24_minigame = 1;
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    Hu3DModelCameraSet(obj->model[3], 1);
    Hu3DModelCameraSet(obj->model[4], 1);
    Hu3DModelCameraSet(obj->model[8], 1);
    MgPlayerHitFlagSet(obj, 0, 2);
    stormChasers_ComPadClear(obj->work[0]);
    data->unk40 = 0;
    obj->func = stormChasers_PlayerUpdate;
    s = (StormChasersSetupView *)&stormChasers_Players[obj->work[0]];
    s->state = 0;
    s->isCpu = GwPlayer[obj->work[0]].stat & 1;
    s->rain = 0;
    s->arrived = 0;
    s->startNo = -1;
    s->unk10 = 0;
    s->pose = 0;
    s->startNo = stormChasers_StartNo;
    s->place = 0;
    s->knockState = 0;
    s->knockMotion = 0;
    s->obj = obj;
    s->cpuWait = 0;
    switch (GwPlayer[obj->work[0]].cpu_difficulty) {
        case 0:
            s->cpuRange = 300.0f;
            s->cpuDelay = 5;
            s->cpuTimer = 0;
            s->cpuStickY = 0;
            break;
        case 1:
            s->cpuRange = 200.0f;
            s->cpuDelay = 4;
            s->cpuTimer = 0;
            s->cpuStickY = 0;
            break;
        case 2:
            s->cpuRange = 100.0f;
            s->cpuDelay = 3;
            s->cpuTimer = 0;
            s->cpuStickY = 0;
            break;
        case 3:
            s->cpuRange = 70.0f;
            s->cpuDelay = 2;
            s->cpuTimer = 0;
            s->cpuStickY = 0;
            break;
        default:
            s->cpuStickY = 0;
            break;
    }
    s->cpuStickX = 0;
}

// Add the four players.
void stormChasers_PlayersAdd(void) {
    omObjData *obj;
    u16 type;
    s16 i;

    for (i = 0; i < 4; i++) {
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
        obj = omAddObj(200, 9, 60, -1, stormChasers_PlayerCreate);
        obj->work[0] = type;
        D_800EC598_minigame[D_800EC280_minigame] = obj;
        D_800EC280_minigame++;
    }
}

// Does nothing while the screen waits to leave.
void stormChasers_MainWaitStep(void) {
}

// Count down, then move on to leaving.
void stormChasers_MainLeaveWait(omObjData *obj) {
    if (stormChasers_WaitTime > 0) {
        stormChasers_WaitTime--;
    } else {
        stormChasers_StateStep = 1;
        obj->func = (void *)stormChasers_MainWaitStep;
    }
}

// After a short wait, play the winner or draw music.
void stormChasers_MainResult(omObjData *obj) {
    s32 i;
    StormChasersPlayer *slots;

    if (stormChasers_WaitTime > 0) {
        stormChasers_WaitTime--;
        return;
    }
    i = 0;
    slots = stormChasers_Players;
    for (; i < 4; i++) {
        if (slots[i].state != -1 && slots[i].place == 0) {
            break;
        }
    }
    if (i < 4) {
        HuAudSeqPlay(0x65);
        stormChasers_WaitTime = 0x62;
    } else {
        HuAudSeqPlay(0x6C);
        stormChasers_WaitTime = 0x90;
    }
    obj->func = stormChasers_MainLeaveWait;
}

// Count down, then show the result.
void stormChasers_MainResultDelay(omObjData *obj) {
    if (stormChasers_WaitTime > 0) {
        stormChasers_WaitTime--;
    } else {
        stormChasers_StateStep = 1;
        obj->func = stormChasers_MainResult;
    }
}

// Wait for every plant to finish growing.
void stormChasers_MainGrowWait(omObjData *obj) {
    s32 i = 0;
    StormChasersPlant *slots = stormChasers_Plants;

    for (; i < 4; i++) {
        if (slots[i].state != -1 && slots[i].done != 2) {
            break;
        }
    }
    if (i >= 4) {
        stormChasers_StateStep = 1;
        stormChasers_WaitTime = 10;
        obj->func = stormChasers_MainResultDelay;
    }
}

// Rank the players by rain caught and store each place in bonusCoin.
void stormChasers_PlacesSet(void) {
    s32 rank[4][3];
    StormChasersPlayer *slot;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            rank[i][j] = -1;
        }
    }
    for (i = 0; i < 4; i++) {
        slot = &stormChasers_Players[i];
        if (slot->state == -1) {
            continue;
        }
        if (i == 0) {
            rank[0][0] = 0;
            rank[0][1] = slot->rain;
            rank[0][2] = 0;
        } else {
            for (j = i - 1; j >= 0; j--) {
                if (slot->rain > rank[j][1]) {
                    rank[j + 1][0] = rank[j][0];
                    rank[j + 1][1] = rank[j][1];
                    rank[j + 1][2] = rank[j][2] + 1;
                    rank[j][0] = i;
                    rank[j][1] = slot->rain;
                } else if (slot->rain < rank[j][1]) {
                    rank[j + 1][0] = i;
                    rank[j + 1][1] = slot->rain;
                    rank[j + 1][2] = rank[j][2] + 1;
                    break;
                } else if (rank[j][1] == 0) {
                    rank[j + 1][0] = i;
                    rank[j + 1][1] = slot->rain;
                    rank[j + 1][2] = rank[j][2];
                    break;
                } else if (rand8() & 1) {
                    rank[j + 1][0] = rank[j][0];
                    rank[j + 1][1] = rank[j][1];
                    rank[j + 1][2] = rank[j][2] + 1;
                    rank[j][0] = i;
                    rank[j][1] = slot->rain;
                } else {
                    rank[j + 1][0] = i;
                    rank[j + 1][1] = slot->rain;
                    rank[j + 1][2] = rank[j][2] + 1;
                    break;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        GwPlayer[rank[i][0]].bonusCoin = rank[i][2];
        slot = &stormChasers_Players[rank[i][0]];
        slot->place = rank[i][2];
        if (rank[i][2] == 0) {
            slot->pose = 1;
        }
    }
}

void stormChasers_PlacesSet(void);

// Set the places, or last place for all if nobody caught any rain.
void stormChasers_ResultSet(void) {
    StormChasersPlayer *slot;
    s32 i;
    s32 done;

    for (i = 0, done = 0; i < 4; i++) {
        slot = &stormChasers_Players[i];
        if (slot->state != -1) {
            done += (slot->rain == 0);
        }
    }
    if (done >= 4) {
        for (i = 0; i < 4; i++) {
            slot = &stormChasers_Players[i];
            if (slot->state != -1) {
                GwPlayer[i].bonusCoin = 3;
                slot->place = 3;
                stormChasers_HasWinner = 0;
            }
        }
    } else {
        stormChasers_PlacesSet();
        stormChasers_HasWinner = 1;
    }
}

// Wait for every plant to land, then set the result.
void stormChasers_MainThrowWait(omObjData *obj) {
    s32 i = 0;
    StormChasersPlant *slots = stormChasers_Plants;

    for (; i < 4; i++) {
        if (slots[i].state != -1 && slots[i].done != 1) {
            break;
        }
    }
    if (i >= 4) {
        stormChasers_ResultSet();
        stormChasers_StateStep = 1;
        obj->func = stormChasers_MainGrowWait;
    }
}

// Wait for every player to reach their spot.
void stormChasers_MainWalkWait(omObjData *obj) {
    StormChasersPlayer *slot;
    s32 i;

    if (stormChasers_WaitTime > 0) {
        stormChasers_WaitTime--;
    } else {
        for (i = 0; i < 4; i++) {
            slot = &stormChasers_Players[i];
            if (slot->state != -1 && slot->arrived != 1) {
                break;
            }
        }
        if (i >= 4) {
            stormChasers_StateStep = 1;
            obj->func = stormChasers_MainThrowWait;
        }
    }
    if (stormChasers_WalkTime > 0) {
        stormChasers_WalkTime--;
    }
}

// Show the finish message.
void stormChasers_MainFinish(omObjData *obj) {
    GMesCreate(0x12);
    HuAudSeqFadeOut(120);
    stormChasers_WaitTime = 75;
    obj->func = stormChasers_MainWalkWait;
}

// Count down the 30 seconds of play.
void stormChasers_MainPlay(omObjData *obj) {
    if (stormChasers_WaitTime != 0) {
        GMesTimerValueSet((stormChasers_WaitTime-- + 28) / 30);
    } else {
        GMesTimerEnd();
        obj->func = stormChasers_MainFinish;
        stormChasers_StateStep = 1;
    }
}

// Show the timer and start play.
void stormChasers_MainTimerStart(omObjData *obj) {
    GMesCreate(0x1A, 30, 160, 28);
    stormChasers_WaitTime = 901;
    obj->func = stormChasers_MainPlay;
}

// Start the music, then wait for the start message.
void stormChasers_MainStartWait(omObjData *obj) {
    if (++stormChasers_StartFrame == 63) {
        HuAudSeqPlay(0x38);
    }
    if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
        obj->func = stormChasers_MainTimerStart;
        stormChasers_StateStep = 1;
    }
}

// Show the start message.
void stormChasers_MainStartMessage(omObjData *obj) {
    GMesCreate(7);
    obj->func = stormChasers_MainStartWait;
    stormChasers_StateStep = 1;
}

// Set both cameras' views.
void stormChasers_CameraInit(omObjData *obj) {
    Vec target;
    Vec eye;
    Vec cam;
    u32 i;

    if (stormChasers_CameraDone == 0) {
        stormChasers_CameraDone = 1;
        eye.x = 1280.0f;
        eye.y = 0.0f;
        eye.z = 1900.0f;
        target.x = 70.0f;
        target.y = 0.0f;
        target.z = 20.0f;
        stormChasers_VecToPolar(&target, &eye, &cam);
        for (i = 0; i < 2; i++) {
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

// Blank the screen and leave the overlay.
void stormChasers_ExitOverlay(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Wait for the fade out.
void stormChasers_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = stormChasers_ExitOverlay;
    }
}

// Leave early when D_800D530C_main is 1.
void stormChasers_QuitCheck(omObjData *obj) {
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 20);
        obj->func = stormChasers_ExitWait;
        HuAudSeqFadeOut(30);
        HuAudFXFadeOutAll(30);
    }
}

extern s16 stormChasers_AmbientSfxNo;

// Move to the next state if asked.
void stormChasers_StateAdvance(void) {
    stormChasers_State += stormChasers_StateStep;
    stormChasers_StateStep = 0;
}

// Apply state changes, run the cloud's ambient sound and leave at the end.
void stormChasers_MainUpdate(omObjData *obj) {
    stormChasers_StateAdvance();
    switch (stormChasers_State) {
        case 0:
            break;
        case 1:
            if (stormChasers_AmbientSfxNo == -1) {
                stormChasers_AmbientSfxNo = HuAudFXPlay(0x486);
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
            WipeCreateOut(0, 20);
            obj->func = stormChasers_ExitWait;
            break;
    }
}

// Mark every player entry empty.
void stormChasers_PlayersClear(void) {
    StormChasersPlayer *slot;
    s32 i;

    for (i = 0; i < 4; i++) {
        slot = &stormChasers_Players[i];
        slot->state = -1;
    }
}

// Mark every plant entry empty.
void stormChasers_PlantsClear(void) {
    StormChasersPlant *slot;
    s32 i;

    for (i = 0; i < 4; i++) {
        slot = &stormChasers_Plants[i];
        slot->state = -1;
    }
}

// Mark the cloud empty.
void stormChasers_CloudClear(void) {
    stormChasers_Cloud.state = -1;
}

// Mark the rain empty.
void stormChasers_RainClear(void) {
    stormChasers_Rain = -1;
}

// Mark every puff entry empty.
void stormChasers_PuffsClear(void) {
    StormChasersPuff *slot;
    s32 i;

    for (i = 0; i < 4; i++) {
        slot = &stormChasers_Puffs[i];
        slot->state = -1;
    }
}

// Mark both Monty Mole entries empty.
void stormChasers_MolesClear(void) {
    StormChasersMole *slot;
    s32 i;

    for (i = 0; i < 2; i++) {
        slot = &stormChasers_Moles[i];
        slot->state = -1;
    }
}

// Reset the game state and every entry.
void stormChasers_ValuesInit(void) {
    stormChasers_State = 0;
    stormChasers_StateStep = 0;
    stormChasers_CameraDone = 0;
    stormChasers_StartNo = 0;
    stormChasers_CloudClear();
    stormChasers_RainClear();
    stormChasers_PlayersClear();
    stormChasers_PuffsClear();
    stormChasers_PlantsClear();
    stormChasers_MolesClear();
}

// Reset the values and add every object.
void stormChasers_ObjectsAdd(void) {
    stormChasers_ValuesInit();
    stormChasers_HudAdd();
    stormChasers_BackdropAdd();
    stormChasers_CloudAdd();
    stormChasers_RainAdd();
    stormChasers_PlayersAdd();
    stormChasers_PuffsAdd();
    stormChasers_PlantsAdd();
    stormChasers_MolesAdd();
}

// Add the objects and the main sequence and fade in.
void stormChasers_MainCreate(omObjData *obj) {
    MgFlowStateSet(2);
    stormChasers_ObjectsAdd();
    WipeCreateIn(0xFF, 16);
    obj->func = stormChasers_MainUpdate;
    omAddObj(100, 0, 0, -1, stormChasers_CameraInit);
    omAddObj(900, 0, 0, -1, stormChasers_MainStartMessage);
}

// Does nothing.
void stormChasers_Nothing(void) {
}

// Set up the two screen views.
void stormChasers_ViewInit(void) {
    omObjData *obj;
    s32 i;

    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 2;
    omSetStatBit(obj, 0xA0);
    omCameraInit(2);
    omCameraViewAddMulti(2);
    for (i = 0; i < 2; i++) {
        ScissorSet(i, stormChasers_ViewTbl[i].scissor[0], stormChasers_ViewTbl[i].scissor[1], stormChasers_ViewTbl[i].scissor[2], stormChasers_ViewTbl[i].scissor[3]);
        ViewportSet(i, stormChasers_ViewTbl[i].viewport[0], stormChasers_ViewTbl[i].viewport[1], stormChasers_ViewTbl[i].viewport[2], stormChasers_ViewTbl[i].viewport[3], stormChasers_ViewTbl[i].viewport[4], stormChasers_ViewTbl[i].viewport[5]);
        Hu3DCamSetPerspective(i, stormChasers_ViewTbl[i].fov, 80.0f, 8000.0f);
    }
}

// Set up the object manager, views and lights and start the game.
void stormChasers_Setup(void) {
    Hu3DAnimInit(0x32);
    HmfSprInit(0x32);
    omInitObjMan(0x3C, 0);
    omSysObjInit();
    stormChasers_ViewInit();
    HmfLightMaxSet(2);
    HmfLightColorSet(0, 0x90, 0x90, 0x90);
    HmfLightDirSet(0, -215.0f, 295.0f, 470.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, -215.0f, 295.0f, 470.0f);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    GMesPreload(stormChasers_GameText, 0);
    GMesPreload(stormChasers_GameText, 1);
    omAddObj(0x3E8, 0, 0, -1, stormChasers_MainCreate);
    omAddObj(0x3E8, 0, 0, -1, stormChasers_QuitCheck);
    MgFlowInit(stormChasers_FlowData);
}

const s16 stormChasers_GameText[] = { -32160, -32159, -32158, 0, 0, 0, 0, 0, 0, 0 };
