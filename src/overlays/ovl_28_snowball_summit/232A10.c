#include "common.h"
#include "snowballSummit.h"

extern s32 snowballSummit_State;
extern s32 snowballSummit_StateStep;
extern s32 fontcolor;
extern u16 snowballSummit_HudSprite;
extern f32 snowballSummit_HudX;
extern f32 snowballSummit_HudY;

void snowballSummit_Setup(void);

extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];

void snowballSummit_ExitWait(omObjData *obj);

void snowballSummit_HudSpriteCreate(omObjData *);

void snowballSummit_BackdropCreate(omObjData *);

void snowballSummit_StageCreate(omObjData *);

void snowballSummit_SceneryCreate(omObjData *);

void snowballSummit_SnowfallCreate(omObjData *);

extern s32 snowballSummit_WaitTime;

void snowballSummit_MainStartWait();

void snowballSummit_MainSettleWait();

extern SnowballSummitPlayer snowballSummit_Player[4];

extern SnowballSummitFlyby snowballSummit_Flyby[3];
void HmfAnimFlagSet(s16, s32, s32);

extern SnowballSummitPuff snowballSummit_Puff[16];

extern SnowballSummitSnowball snowballSummit_Ball[16];

extern SnowballSummitBreak snowballSummit_Break[8];

extern SnowballSummitScoopFx snowballSummit_ScoopFx[4];

extern SnowballSummitRollFx snowballSummit_RollFx[4];

void snowballSummit_MainPlay();

void snowballSummit_FlybyCreate(omObjData *);

void snowballSummit_PuffCreate(omObjData *);

void snowballSummit_BreakCreate(omObjData *);

void snowballSummit_BallCreate(omObjData *);

void snowballSummit_ScoopFxCreate(omObjData *);

void snowballSummit_RollFxCreate(omObjData *);

f32 snowballSummit_AngleGet(f32, f32);

void snowballSummit_VecToPolar();

extern s16 snowballSummit_SnowfallModel;
s16 HuParticleModelCreate(s32, s32);
void snowballSummit_SnowfallPlace(omObjData *);

void snowballSummit_ValuesInit(void);
void snowballSummit_PlayersAdd(void);

void snowballSummit_StateUpdate(omObjData *);
void snowballSummit_CameraInit(omObjData *);
void snowballSummit_ObjectsAdd(void);

extern u16 snowballSummit_CameraDone;
extern s32 snowballSummit_GameOver;
extern s32 snowballSummit_Unused248;
extern s32 snowballSummit_Unused1E8;
extern s32 snowballSummit_RollSoundOn;

s32 snowballSummit_WinnerGet(void);

void snowballSummit_BackdropDraw(Gfx **, s32, s32);
extern SnowballSummitBackdrop snowballSummit_Backdrop;
extern s32 snowballSummit_BackdropSprite;
extern s16 snowballSummit_BackdropDrawModel;
extern HuSprite_Unk84_Struct *snowballSummit_BackdropLeft;
extern HuSprite_Unk84_Struct *snowballSummit_BackdropRight;

void snowballSummit_PlayerCreate(omObjData *);

void snowballSummit_PlayersCollide(void);
void snowballSummit_BallsUpdate(void);
void snowballSummit_RollFxsUpdate(void);
extern s32 snowballSummit_WindSound;

extern s16 snowballSummit_HudFile;

void CharVoicePlay(s32);
extern s32 D_800A178C_main[][6];

void snowballSummit_ComInput(omObjData *);
void snowballSummit_PlayerControl(omObjData *);
void snowballSummit_PlayerKnockUpdate(omObjData *);
void snowballSummit_PlayerFinishUpdate(omObjData *);

void snowballSummit_PuffUpdate(omObjData *);

void snowballSummit_ScoopFxUpdate(omObjData *);
extern u16 snowballSummit_ScoopModel;

extern u16 snowballSummit_RollModel;

void snowballSummit_ViewCreate(void);
extern s16 D_800EBE28_minigame;
extern s16 D_800EC1B8_minigame;
extern s16 D_800EC280_minigame;
extern const s16 snowballSummit_PreloadCharFile[];

void snowballSummit_BreakUpdate(omObjData *);

void HuParticleEmit(s16, f32, f32, f32);

void snowballSummit_BallEdgeCheck(SnowballSummitSnowball *ball);
void snowballSummit_BallCarryMove(SnowballSummitSnowball *ball);
void snowballSummit_BallRollMove(SnowballSummitSnowball *ball);
void snowballSummit_BallFall(SnowballSummitSnowball *ball);
void snowballSummit_BallHitCheck(SnowballSummitSnowball *ball);

extern MgCamDef snowballSummit_ViewTbl[];

void HuMtxTransF(f32 (*mtx)[4], f32 x, f32 y, f32 z);
void snowballSummit_BallUpdate(omObjData *);
extern u16 snowballSummit_BallModel;

#define SN_ABS(x) ((x) < 0 ? -(x) : (x))
s32 snowballSummit_BallTake(omObjData *obj);

void snowballSummit_PlayerMoveUpdate(omObjData *);
void snowballSummit_PlayerStopUpdate(omObjData *);
void snowballSummit_PlayerScoop(omObjData *);
void snowballSummit_PlayerThrow(omObjData *);
#define SN_ABS(x) ((x) < 0 ? -(x) : (x))

void snowballSummit_BallPlayerHitCheck(SnowballSummitSnowball *ball);

void snowballSummit_PlayersPush(SnowballSummitPlayer *slot);
void snowballSummit_PlayerModelSet(SnowballSummitPlayer *slot);
void snowballSummit_KnockHitCheck(SnowballSummitPlayer *slot);

extern SnowballPlace snowballSummit_FlybyPath[];
extern u16 snowballSummit_FlybyModel;
extern u8 snowballSummit_FlybyAnim;
void snowballSummit_FlybyUpdate(omObjData *);

#define SN_WRAP360D(x) ((x) >= 360.0 ? (x) - 360.0 : ((x) < 0.0 ? (x) + 360.0 : (x)))

extern s32 snowballSummit_HitTime[];

void snowballSummit_PlayerWalk(omObjData *obj, SnowballTurn turn);
void snowballSummit_MotionSetRange(omObjData *, s32, s32, s32);

void snowballSummit_PlayerKnockMove(omObjData *);

void Hu3DModelTPLvlSet(s16, u8);

// Set up the overlay.
void snowballSummit_Init(void) {
    snowballSummit_Setup();
}

// Display list setup for drawing without transparency.
Gfx **snowballSummit_GfxSetupOpaque(Gfx **gfxp) {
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
Gfx **snowballSummit_GfxSetupFade(Gfx **gfxp) {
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
Gfx **snowballSummit_GfxAlphaSet(Gfx **gfx, u8 alpha) {
    Gfx *g = *gfx;

    gDPSetPrimColor(g++, 0, 0, 255, 255, 255, alpha);
    *gfx = g;
    return gfx;
}

// Clear a player's pad input.
void snowballSummit_PadClear(s32 player) {
    D_800CDA7C_main[GwPlayer[player].pad] = 0;
    D_800D5558_main[GwPlayer[player].pad] = 0;
    D_800CBB6E_main[GwPlayer[player].pad] = 0;
    D_800D20A1_main[GwPlayer[player].pad] = 0;
}

// Arc tangent in radians.
f32 snowballSummit_Atan(f32 x) {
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

#define SN_IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define SN_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

// Distance, pitch and yaw from one point to another.
void snowballSummit_VecToPolar(s32 *fromPos, Vec *to, s32 outAddr) {
    Vec *from = (Vec *)fromPos;
    Vec *out = (Vec *)outAddr;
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
    if (SN_IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        if (d.x != 0.0f && d.z != 0.0f) {
            yaw = snowballSummit_Atan(d.x / d.z) * 57.29577951308232;
        } else if (d.z == 0.0f) {
            yaw = (d.x >= 0.0f) ? 90.0f : 270.0f;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = snowballSummit_Atan(d.y / len) * 57.29577951308232;
        } else {
            pitch = 0.0f;
        }
        yaw = SN_WRAP360(yaw);
        pitch = SN_WRAP360(pitch + 90.0f);
    }
    if (SN_IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = HuSqrtf(d.y * d.y + len * len);
    out->z = yaw;
    out->x = len;
}

// Print debug text in a color.
void snowballSummit_DebugPrint(s32 x, s32 y, s8 *str, s32 color) {
    fontcolor = color & 0xFFFF;
    print8(x & 0xFFFF, y & 0xFFFF, str);
}

// Angle of an x and z offset, 0 to 360 degrees.
f32 snowballSummit_AngleGet(f32 x, f32 z) {
    f32 angle = atan2df(x, z);

    if (angle > 360.0) {
        angle -= 360.0;
    } else if (angle < 0.0) {
        angle += 360.0;
    }
    return angle;
}

// Keep the screen picture in place.
void snowballSummit_HudSpriteUpdate(void) {
    espPosSet(snowballSummit_HudSprite, (s16)(s32)snowballSummit_HudX, (s16)(s32)snowballSummit_HudY);
}

// Create the picture at the top of the screen.
void snowballSummit_HudSpriteCreate(omObjData *obj) {
    s16 sprite;

    snowballSummit_HudX = 160.0f;
    snowballSummit_HudY = 33.0f;
    sprite = espFileLoad(0x490002);
    snowballSummit_HudFile = sprite;
    snowballSummit_HudSprite = InitEspriteSlot(sprite, 0, 0);
    espAttrSet(snowballSummit_HudSprite, 0x5000);
    espPosSet(snowballSummit_HudSprite, (s16)(s32)snowballSummit_HudX, (s16)(s32)snowballSummit_HudY);
    obj->func = (void (*)(omObjData *))snowballSummit_HudSpriteUpdate;
}

// Add the screen picture object.
void snowballSummit_HudSpriteAdd(void) {
    omAddObj(150, 1, 0, -1, snowballSummit_HudSpriteCreate);
}

// Draw the background pictures behind the two views.
void snowballSummit_BackdropDraw(Gfx **gfxp, s32 arg1, s32 arg2) {
    Gfx *gfx;
    s32 y;
    SnowballSummitBackdrop *screens = &snowballSummit_Backdrop;

    if (screens->state != -1) {
        gfxp = snowballSummit_GfxSetupOpaque(gfxp);
        gfx = *gfxp;
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        gDPLoadTLUT_pal256(gfx++, screens->left->unk0C);
        for (y = 0; y < 110; y += 10) {
            gDPLoadTextureTile(gfx++, screens->left->unk08, G_IM_FMT_CI, G_IM_SIZ_8b, 104, 110, 0, y, 104, y + 10, 0,
                               G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 104 << 2, 10 << 2);
            gSPTextureRectangle(gfx++, 0 << 2, (y + 66) << 2, 104 << 2, (y + 76) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        }
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        gDPLoadTLUT_pal256(gfx++, screens->right->unk0C);
        for (y = 0; y < 110; y += 10) {
            gDPLoadTextureTile(gfx++, screens->right->unk08, G_IM_FMT_CI, G_IM_SIZ_8b, 104, 110, 0, y, 104, y + 10, 0,
                               G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 104 << 2, 10 << 2);
            gSPTextureRectangle(gfx++, 216 << 2, (y + 66) << 2, 320 << 2, (y + 76) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        }
        *gfxp = gfx;
    }
}

// Do nothing.
void snowballSummit_BackdropUpdate(void) {
}

// Load the background pictures.
void snowballSummit_BackdropCreate(omObjData *obj) {
    snowballSummit_BackdropLeft = HuSprResGet(espFileLoad(0x490000));
    snowballSummit_BackdropRight = HuSprResGet(espFileLoad(0x490001));
    snowballSummit_BackdropSprite = ((s32(*)(s32, void (*)(Gfx **, s32, s32), u8))Hu3DHookFuncCreate)(0, snowballSummit_BackdropDraw, 2);
    Hu3DModelCameraSet(snowballSummit_BackdropDrawModel, 1);
    snowballSummit_Backdrop.state = 0;
    obj->func = (void (*)(omObjData *))snowballSummit_BackdropUpdate;
}

// Add the background object.
void snowballSummit_BackdropAdd(void) {
    omAddObj(160, 1, 0, -1, snowballSummit_BackdropCreate)->work[0] = 0;
}

// Do nothing.
void snowballSummit_StageUpdate(void) {
}

// Create the summit model.
void snowballSummit_StageCreate(omObjData *obj) {
    obj->model[0] = ModelRead3(0x490003, 0x2B9);
    obj->trans.x = obj->trans.z = 0.0f;
    obj->trans.y = 20.0f;
    Hu3DModelCameraSet(obj->model[0], 2);
    obj->func = snowballSummit_StageUpdate;
}

// Add the summit object.
void snowballSummit_StageAdd(void) {
    omAddObj(200, 1, 0, -1, snowballSummit_StageCreate);
}

// Do nothing.
void snowballSummit_SceneryUpdate(void) {
}

// Create the animated scenery model.
void snowballSummit_SceneryCreate(omObjData *obj) {
    obj->model[0] = ModelRead3(0x490006, 0x2B9);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    obj->trans.y = obj->trans.x = obj->trans.z = 0.0f;
    Hu3DModelCameraSet(obj->model[0], 1);
    obj->func = snowballSummit_SceneryUpdate;
}

// Add the scenery object.
void snowballSummit_SceneryAdd(void) {
    omAddObj(170, 1, 1, -1, snowballSummit_SceneryCreate);
}

// Now and then send one of the far off objects across the sky.
void snowballSummit_FlybyUpdate(omObjData *obj) {
    SnowballSummitFlyby *spot;
    s32 side;

    spot = &snowballSummit_Flyby[obj->work[0]];
    if (spot->state == -1) {
        return;
    }
    switch (spot->state) {
        case 0:
            if (spot->timer > 0) {
                spot->timer--;
            } else {
                spot->state = 1;
            }
            break;
        case 1:
            side = rand8() & 1;
            Hu3DModelAttrChange(obj->model[side], 4, 0);
            Hu3DModelAttrChange(obj->model[side ^ 1], 4, 4);
            obj->trans.x = snowballSummit_FlybyPath[obj->work[0]].pos.x;
            obj->trans.y = snowballSummit_FlybyPath[obj->work[0]].pos.y;
            obj->trans.z = snowballSummit_FlybyPath[obj->work[0]].pos.z;
            Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
            spot->duration = (u8)(rand8() % 15) + 30;
            spot->timer++;
            spot->state = 2;
            break;
        case 2:
            spot->offset.x = (snowballSummit_FlybyPath[obj->work[0]].end.x - snowballSummit_FlybyPath[obj->work[0]].pos.x) / spot->duration * spot->timer;
            spot->offset.y = (snowballSummit_FlybyPath[obj->work[0]].end.y - snowballSummit_FlybyPath[obj->work[0]].pos.y) / spot->duration * spot->timer;
            spot->offset.z = (snowballSummit_FlybyPath[obj->work[0]].end.z - snowballSummit_FlybyPath[obj->work[0]].pos.z) / spot->duration * spot->timer;
            obj->trans.x = snowballSummit_FlybyPath[obj->work[0]].pos.x + spot->offset.x;
            obj->trans.y = snowballSummit_FlybyPath[obj->work[0]].pos.y + spot->offset.y;
            obj->trans.z = snowballSummit_FlybyPath[obj->work[0]].pos.z + spot->offset.z;
            Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
            if (spot->timer >= spot->duration) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                spot->state = 0;
                spot->timer = (u8)(rand8() % 60) + 150;
                spot->offset.x = spot->offset.y = spot->offset.z = 0.0f;
            } else {
                spot->timer++;
            }
            break;
    }
}

// Create one of the three flying objects.
void snowballSummit_FlybyCreate(omObjData *obj) {
    SnowballSummitFlyby *flyby;
    void *data;

    if (obj->work[0] == 0) {
        obj->model[0] = snowballSummit_FlybyModel = ModelRead3(0x490007, 0x2B9);
        obj->model[1] = ModelRead3(0x490007, 0x2A9);
        data = DataRead(0x490008);
        obj->work[1] = snowballSummit_FlybyAnim = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, "s240_002_DEF");
        HuMemMemoryFreePerm(data);
    } else {
        obj->model[0] = Hu3DModelLink(snowballSummit_FlybyModel);
        obj->model[1] = ModelRead3(0x490007, 0x2A9);
        obj->work[1] = HmfAnimLink(HmfModelData[obj->model[1]].hmf, snowballSummit_FlybyAnim, 0, "s240_002_DEF");
    }
    HmfAnimFlagSet(obj->work[1], 1, 1);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->trans.x = snowballSummit_FlybyPath[obj->work[0]].pos.x;
    obj->trans.y = snowballSummit_FlybyPath[obj->work[0]].pos.y;
    obj->trans.z = snowballSummit_FlybyPath[obj->work[0]].pos.z;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    flyby = &snowballSummit_Flyby[obj->work[0]];
    flyby->state = 0;
    flyby->timer = (u8)(rand8() % 60) + 150;
    flyby->offset.x = flyby->offset.y = flyby->offset.z = 0.0f;
    obj->func = snowballSummit_FlybyUpdate;
}

// Add the three flying objects.
void snowballSummit_FlybysAdd(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        omAddObj(0xb4, 2, 0, -1, snowballSummit_FlybyCreate)->work[0] = i;
    }
}

// Start a puff of snow beside an object.
void snowballSummit_PuffStart(omObjData *obj, s32 fadeRate, f32 growth, f32 unused, f32 x, f32 y, f32 z) {
    s32 i;
    SnowballSummitPuff *puff;

    for (i = 0; i < 16; i++) {
        puff = &snowballSummit_Puff[i];
        if (puff->state == 0) {
            puff->state = 1;
            puff->obj->trans.x = x + obj->trans.x;
            puff->obj->trans.y = y + obj->trans.y;
            puff->obj->trans.z = z + obj->trans.z;
            puff->fadeRate = fadeRate;
            puff->growth = growth;
            puff->unused0C = unused;
            return;
        }
    }
}

// Grow and fade one puff of snow.
void snowballSummit_PuffUpdate(omObjData *obj) {
    SnowballSummitPuff *puff = &snowballSummit_Puff[obj->work[0]];

    if (puff->state == -1) {
        return;
    }
    switch (puff->state) {
        case 0:
            break;
        case 1:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            puff->state = 2;
            break;
        case 2:
            puff->alpha -= puff->fadeRate;
            if (puff->alpha > 0) {
                Hu3DModelTPLvlSet(obj->model[0], puff->alpha);
                obj->scale.x += puff->growth;
                obj->scale.y += puff->growth;
                obj->scale.z += puff->growth;
            } else {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                puff->state = 0;
                puff->alpha = 255;
                puff->fadeRate = 0;
                puff->growth = 0.0f;
                obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
                Hu3DModelTPLvlSet(obj->model[0], 255);
            }
            break;
    }
}

// Create one puff, hidden.
void snowballSummit_PuffCreate(omObjData *obj) {
    SnowballSummitPuffView *ball;

    obj->model[0] = ModelRead3(0x490009, 0x289);
    Hu3DModelColorChangeInit(obj->model[0]);
    Hu3DModelTPLvlSet(obj->model[0], 0xFF);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    Hu3DModelCameraSet(obj->model[0], 2);
    obj->func = snowballSummit_PuffUpdate;
    ball = (SnowballSummitPuffView *)&snowballSummit_Puff[obj->work[0]];
    ball->state = 0;
    ball->alpha = 0xFF;
    ball->fadeRate = 0;
    ball->unused0C = 1.6f;
    ball->growth = 0.0f;
    ball->obj = obj;
}

// Add the sixteen puff objects.
void snowballSummit_PuffsAdd(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        omAddObj(0x1f4, 1, 0, -1, snowballSummit_PuffCreate)->work[0] = i;
    }
}

// Start a breaking snowball effect.
void snowballSummit_BreakStart(omObjData *obj, s32 fadeRate, f32 growth, f32 startScale, f32 maxScale, f32 x, f32 y, f32 z) {
    s32 i;
    SnowballSummitBreak *fx;

    for (i = 0; i < 8; i++) {
        fx = &snowballSummit_Break[i];
        if (fx->state == 0) {
            fx->state = 1;
            fx->obj->trans.x = x + obj->trans.x;
            fx->obj->trans.y = y + obj->trans.y;
            fx->obj->trans.z = z + obj->trans.z;
            fx->fadeRate = fadeRate;
            fx->growth = growth;
            fx->maxScale = maxScale;
            fx->startScale = startScale;
            return;
        }
    }
}

// Play and fade one breaking effect.
void snowballSummit_BreakUpdate(omObjData *obj) {
    SnowballSummitBreak *fx = &snowballSummit_Break[obj->work[0]];

    if (fx->state == -1) {
        return;
    }
    switch (fx->state) {
        case 0:
            break;
        case 1:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            Hu3DMotionAttrChange(obj->model[0], 1, 0);
            obj->scale.x = obj->scale.y = obj->scale.z = fx->startScale;
            fx->state = 2;
            break;
        case 2:
            fx->alpha -= fx->fadeRate;
            if (fx->alpha > 0) {
                if (fx->alpha < 255) {
                    Hu3DModelTPLvlSet(obj->model[0], fx->alpha);
                } else {
                    Hu3DModelTPLvlSet(obj->model[0], 255);
                }
                if (obj->scale.x < fx->maxScale) {
                    obj->scale.x += fx->growth;
                    obj->scale.y += fx->growth;
                    obj->scale.z += fx->growth;
                }
            } else {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionAttrChange(obj->model[0], 1, 1);
                fx->state = 0;
                fx->alpha = 450;
                fx->fadeRate = 0;
                fx->growth = 0.0f;
                obj->scale.x = obj->scale.y = obj->scale.z = 0.5f;
                Hu3DModelTPLvlSet(obj->model[0], 255);
            }
            break;
    }
}

// Create one breaking effect, hidden.
void snowballSummit_BreakCreate(omObjData *obj) {
    SnowballSummitBreakView *fx;

    obj->model[0] = ModelRead3(0x49000A, 0x1689);
    Hu3DModelColorChangeInit(obj->model[0]);
    Hu3DModelTPLvlSet(obj->model[0], 0xFF);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    Hu3DMotionTimeSet(obj->model[0], 0.0f);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.7f;
    Hu3DModelCameraSet(obj->model[0], 2);
    obj->func = snowballSummit_BreakUpdate;
    fx = (SnowballSummitBreakView *)&snowballSummit_Break[obj->work[0]];
    fx->state = 0;
    fx->alpha = 450;
    fx->fadeRate = 0;
    fx->maxScale = 0.7f;
    fx->growth = 0.0f;
    fx->obj = obj;
}

// Add the eight breaking effect objects.
void snowballSummit_BreaksAdd(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        omAddObj(0x258, 1, 1, -1, snowballSummit_BreakCreate)->work[0] = i;
    }
}

// Scatter the falling snow.
void snowballSummit_SnowfallPlace(omObjData *obj) {
    s16 *model = &snowballSummit_SnowfallModel;
    s32 i;
    f32 x;
    f32 z;

    for (i = 0; i < 4; i++) {
        do {
            x = ((rand8() & 0xFF) - 0x80) * 12;
            z = i * 3 * 240 - 700;
        } while (!(x * x + z * z < 1e8f));
        HuParticleEmit(*model, x, i * 180 + 1000, z);
    }
}

// Create the falling snow.
void snowballSummit_SnowfallCreate(omObjData *obj) {
    s16 *model = &snowballSummit_SnowfallModel;

    *model = HuParticleModelCreate(0x49000D, 0x2A9);
    HuParticleEmitterParamSet(*model, 15.0f, 110.0f, 8.0f);
    Hu3DModelCameraSet(*model, 2);
    obj->func = snowballSummit_SnowfallPlace;
}

// Add the falling snow object.
void snowballSummit_SnowfallAdd(void) {
    omAddObj(990, 1, 0, -1, snowballSummit_SnowfallCreate);
}

// Distance and yaw between two points on the ground.
void snowballSummit_FlatVecToPolar(f32 x, f32 z, f32 x2, f32 z2, Vec *out) {
    Vec target;
    Vec fvec;

    fvec.x = x;
    fvec.y = 0.0f;
    fvec.z = z;
    target.x = x2;
    target.y = 0.0f;
    target.z = z2;
    snowballSummit_VecToPolar(&target, &fvec, out);
}

// Distance, pitch and yaw between two points.
void snowballSummit_PolarGet(f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, s32 out) {
    Vec rot;
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    rot.x = rotX;
    rot.y = rotY;
    rot.z = rotZ;
    snowballSummit_VecToPolar((s32 *)&rot, &pos, out);
}

// Which way to turn to reach an angle: -1, 1, or 0 when close enough.
s32 snowballSummit_TurnDirGet(f32 from, f32 to, f32 range) {
    f32 diff = to - from;

    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff < range || 360.0f - range < diff) {
        return 0;
    }
    if (diff >= 180.0f) {
        return -1;
    }
    return 1;
}

// Turn a player toward the stick direction.
void snowballSummit_PlayerTurn(omObjData *obj, SnowballTurn turn, f32 step) {
    SnowballSummitPlayer *player = &snowballSummit_Player[obj->work[0]];
    s32 dir = snowballSummit_TurnDirGet(obj->rot.y, turn.angle, step);
    f32 angle;

    switch (player->motion) {
        case 0:
        case 1:
        case 3:
        case 4:
            if (dir != 0) {
                if (step * dir + obj->rot.y >= 360.0f) {
                    angle = step * dir + obj->rot.y - 360.0f;
                } else {
                    angle = obj->rot.y + step * dir;
                    if (angle < 0.0f) {
                        angle += 360.0f;
                    }
                }
                obj->rot.y = angle;
            } else {
                obj->rot.y = turn.angle;
            }
            break;
    }
    player->facing = obj->rot.y;
}

// Move a player by the stick, slower with a big snowball.
void snowballSummit_PlayerWalk(omObjData *obj, SnowballTurn turn) {
    SnowballSummitPlayer *player = &snowballSummit_Player[obj->work[0]];
    f32 speed;

    if (turn.strength > 70.0f) {
        speed = 7.0f;
    } else {
        speed = turn.strength * 0.1;
    }
    player->speed = speed;
    if (player->ball != -1) {
        SnowballSummitSnowball *ball = &snowballSummit_Ball[player->ball];
        f32 part = speed * 0.6;

        player->speed = speed * 0.4 + part * (1.0f / ball->size);
    }
    player->velX = sindf(obj->rot.y) * player->speed;
    player->velZ = cosdf(obj->rot.y) * player->speed;
    player->pos.x = obj->trans.x + player->velX;
    player->pos.z = obj->trans.z + player->velZ;
}

// Start a looping motion.
void snowballSummit_MotionSet(omObjData *obj, s32 motion) {
    SnowballSummitPlayer *player = &snowballSummit_Player[obj->work[0]];

    Hu3DMotionCopy(obj->model[0], obj->motion[motion]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    player->motion = motion;
}

// Play part of a motion.
void snowballSummit_MotionSetRange(omObjData *obj, s32 motion, s32 start, s32 end) {
    SnowballSummitPlayer *player = &snowballSummit_Player[obj->work[0]];

    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[motion]].unk02, start, end, 2);
    player->motion = motion;
}

// Set a computer player's next wait, by difficulty.
void snowballSummit_ComWaitSet(SnowballSummitPlayer *player) {
    switch (player->difficulty) {
        case 0:
            player->comWait = (rand8() & 0xFF) % 31 + 60;
            break;
        case 1:
            player->comWait = (rand8() & 0xFF) % 31 + 48.0;
            break;
        case 2:
            player->comWait = (rand8() & 0xFF) % 31 + 36.0;
            break;
        default:
            player->comWait = (rand8() & 0xFF) % 31 + 24.0;
            break;
    }
}

// Random number whose range depends on the difficulty.
s32 snowballSummit_ComRandomGet(SnowballSummitPlayer *player) {
    switch (player->difficulty) {
        case 0:
            return (rand8() & 0xFF) % 31 + 60;
        case 1:
            return (rand8() & 0xFF) % 31 + 48.0;
        case 2:
            return (rand8() & 0xFF) % 31 + 36.0;
        default:
            return (rand8() & 0xFF) % 31 + 24.0;
    }
}

#define SN_RAND16() (((rand8() & 0xFF) << 8) | (rand8() & 0xFF))
#define SN_PAD(obj) (GwPlayer[(obj)->work[0]].pad)

// Computer player: work out stick and buttons.
void snowballSummit_ComInput(omObjData *obj) {
    SnowballSummitPlayer *player = &snowballSummit_Player[obj->work[0]];
    omObjData *target;
    SnowballSummitSnowball *ball;
    SnowballSummitPlayer *other;
    Vec dir;
    f32 angle;
    f32 turn;
    f32 range;
    s32 i;

    snowballSummit_PadClear(obj->work[0]);
    if (player->ball != -1 && player->comScooping == 1) {
        player->comScooping = 0;
        player->comStickX = sindf(SN_WRAP360(SN_RAND16() % 360)) * 70.0f;
        player->comStickY = -(s32)(cosdf(SN_WRAP360(SN_RAND16() % 360)) * 70.0f);
        D_800CBB6E_main[SN_PAD(obj)] = player->comStickX;
        D_800D20A1_main[SN_PAD(obj)] = player->comStickY;
        snowballSummit_ComWaitSet(player);
        return;
    }
    if (player->comScooping != 0) {
        if ((rand8() & 0xFF) < player->comPressChance && (rand8() & 0xFF) < player->comPressChance) {
            D_800D5558_main[SN_PAD(obj)] |= 0x4000;
        }
    }
    if (player->comScooping == 0) {
        range = 590.0f;
        if (range * range < obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z) {
            snowballSummit_ComWaitSet(player);
            angle = snowballSummit_AngleGet(obj->trans.x, obj->trans.z);
            turn = 180.0 - snowballSummit_ComRandomGet(player) * 0.5;
            player->comStickX = sindf(SN_WRAP360(angle + turn + snowballSummit_ComRandomGet(player))) * 70.0f;
            player->comStickY = -(s32)(cosdf(SN_WRAP360(angle + turn + snowballSummit_ComRandomGet(player))) * 70.0f);
            D_800CBB6E_main[SN_PAD(obj)] = player->comStickX;
            D_800D20A1_main[SN_PAD(obj)] = player->comStickY;
            return;
        }
    }
    if (player->ball == -1) {
        if (player->comWait < 30) {
            for (i = 0; i < 16; i++) {
                ball = &snowballSummit_Ball[i];
                if (ball->state > 0) {
                    target = ball->obj;
                    snowballSummit_FlatVecToPolar(obj->trans.x, obj->trans.z, target->trans.x, target->trans.z, &dir);
                    if (SN_ABS(dir.x) < player->comAimRange && (rand8() & 0xFF) % player->comDodgeOdds != 0) {
                        player->comStickX = sindf(SN_WRAP360(dir.z + 70.0f + (u8)rand8() % 60)) * 70.0f;
                        player->comStickY = -(s32)(cosdf(SN_WRAP360(dir.z + 70.0f + (u8)rand8() % 60)) * 70.0f);
                        D_800CBB6E_main[SN_PAD(obj)] = player->comStickX;
                        D_800D20A1_main[SN_PAD(obj)] = player->comStickY;
                        player->comScooping = 0;
                        snowballSummit_ComWaitSet(player);
                        return;
                    }
                }
            }
        }
        if (player->comScooping == 0 && player->ball == -1 && player->comWait == 0 && (rand8() & 0xFF) % player->comPressChance != 0) {
            player->comScooping = 1;
            player->comStickX = player->comStickY = D_800CBB6E_main[SN_PAD(obj)] = D_800D20A1_main[SN_PAD(obj)] = 0;
            D_800D5558_main[SN_PAD(obj)] |= 0x4000;
            return;
        }
    } else {
        if (player->comWait < 30) {
            for (i = 0; i < 16; i++) {
                ball = &snowballSummit_Ball[i];
                if (ball->state > 0 && i != player->ball) {
                    target = ball->obj;
                    snowballSummit_FlatVecToPolar(obj->trans.x, obj->trans.z, target->trans.x, target->trans.z, &dir);
                    if (SN_ABS(dir.x) < player->comAimRange) {
                        if ((rand8() & 0xFF) % player->comDodgeOdds != 0) {
                            if ((rand8() & 0xFF) % player->comDodgeOdds != 0) {
                                player->comStickX = sindf(SN_WRAP360(dir.z + 180.0f)) * 70.0f;
                                player->comStickY = -(s32)(cosdf(SN_WRAP360(dir.z + 180.0f)) * 70.0f);
                            } else {
                                player->comStickX = sindf(SN_WRAP360(dir.z + 70.0f + (u8)rand8() % 60)) * 70.0f;
                                player->comStickY = -(s32)(cosdf(SN_WRAP360(dir.z + 70.0f + (u8)rand8() % 60)) * 70.0f);
                            }
                            D_800CBB6E_main[SN_PAD(obj)] = player->comStickX;
                            D_800D20A1_main[SN_PAD(obj)] = player->comStickY;
                            snowballSummit_ComWaitSet(player);
                            return;
                        }
                        player->comStickX = sindf(SN_WRAP360(dir.z + 180.0f)) * 70.0f;
                        player->comStickY = -(s32)(cosdf(SN_WRAP360(dir.z + 180.0f)) * 70.0f);
                        D_800CBB6E_main[SN_PAD(obj)] = player->comStickX;
                        D_800D20A1_main[SN_PAD(obj)] = player->comStickY;
                        snowballSummit_ComWaitSet(player);
                        if (snowballSummit_TurnDirGet(obj->rot.y, SN_WRAP360(dir.z + 180.0f), 20.0f) == 0) {
                            D_800D5558_main[SN_PAD(obj)] |= 0x8000;
                            if ((rand8() & 0xFF) % player->comDodgeOdds != 0) {
                                player->comScooping = 1;
                                player->comStickX = player->comStickY = D_800CBB6E_main[SN_PAD(obj)] = D_800D20A1_main[SN_PAD(obj)] = 0;
                                D_800D5558_main[SN_PAD(obj)] |= 0x4000;
                                player->comWait = 0;
                                return;
                            }
                        }
                    }
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (i != obj->work[0]) {
                other = &snowballSummit_Player[i];
                if (other->state >= 0 && other->state < 90) {
                    target = other->obj;
                    snowballSummit_FlatVecToPolar(obj->trans.x, obj->trans.z, target->trans.x, target->trans.z, &dir);
                    if (snowballSummit_TurnDirGet(obj->rot.y, SN_WRAP360(dir.z + 180.0f), 15.0f) == 0 && player->comThrowSize < snowballSummit_Ball[player->ball].size && (rand8() & 0xFF) % player->comDodgeOdds != 0) {
                        D_800D5558_main[SN_PAD(obj)] |= 0x8000;
                        if ((rand8() & 0xFF) % player->comDodgeOdds != 0) {
                            player->comScooping = 1;
                            player->comStickX = player->comStickY = D_800CBB6E_main[SN_PAD(obj)] = D_800D20A1_main[SN_PAD(obj)] = 0;
                            D_800D5558_main[SN_PAD(obj)] |= 0x4000;
                            player->comWait = 0;
                            return;
                        }
                    }
                }
            }
        }
        if (player->comWait < 30) {
            for (i = 0; i < 4; i++) {
                if (i != obj->work[0]) {
                    other = &snowballSummit_Player[i];
                    if (other->state >= 0 && other->state < 90 && other->isCom == 0) {
                        target = other->obj;
                        if ((rand8() & 0xFF) % player->comAttackOdds == 0) {
                            snowballSummit_FlatVecToPolar(obj->trans.x, obj->trans.z, target->trans.x, target->trans.z, &dir);
                            if (SN_ABS(dir.x) < player->comAimRange * 2 && (rand8() & 0xFF) % player->comDodgeOdds == 0) {
                                player->comStickX = sindf(SN_WRAP360(dir.z + 180.0f)) * 70.0f;
                                player->comStickY = -(s32)(cosdf(SN_WRAP360(dir.z + 180.0f)) * 70.0f);
                                D_800CBB6E_main[SN_PAD(obj)] = player->comStickX;
                                D_800D20A1_main[SN_PAD(obj)] = player->comStickY;
                                snowballSummit_ComWaitSet(player);
                                return;
                            }
                        }
                    }
                }
            }
            for (i = 0; i < 4; i++) {
                if (i != obj->work[0]) {
                    other = &snowballSummit_Player[i];
                    if (other->state >= 0 && other->state < 90) {
                        target = other->obj;
                        snowballSummit_FlatVecToPolar(obj->trans.x, obj->trans.z, target->trans.x, target->trans.z, &dir);
                        if (SN_ABS(dir.x) < player->comAimRange * 2) {
                            player->comStickX = sindf(SN_WRAP360(dir.z + 180.0f)) * 70.0f;
                            player->comStickY = -(s32)(cosdf(SN_WRAP360(dir.z + 180.0f)) * 70.0f);
                            D_800CBB6E_main[SN_PAD(obj)] = player->comStickX;
                            D_800D20A1_main[SN_PAD(obj)] = player->comStickY;
                            snowballSummit_ComWaitSet(player);
                            return;
                        }
                    }
                }
            }
        }
    }
    if (player->comScooping == 0) {
        if (player->comWait > 0) {
            player->comWait--;
            D_800CBB6E_main[SN_PAD(obj)] = player->comStickX;
            D_800D20A1_main[SN_PAD(obj)] = player->comStickY;
        } else {
            player->comStickX = sindf(SN_WRAP360(SN_RAND16() % 360)) * 70.0f;
            player->comStickY = -(s32)(cosdf(SN_WRAP360(SN_RAND16() % 360)) * 70.0f);
            D_800CBB6E_main[SN_PAD(obj)] = player->comStickX;
            D_800D20A1_main[SN_PAD(obj)] = player->comStickY;
            snowballSummit_ComWaitSet(player);
        }
    }
}

// Walk while the stick is held.
void snowballSummit_PlayerMoveUpdate(omObjData *obj) {
    SnowballSummitPlayer *player = &snowballSummit_Player[obj->work[0]];

    SnowballTurn turn;
    s32 pad;

    switch (player->motion) {
        case 1:
            break;
        case 0:
        case 2:
            if (player->ball != -1) {
                snowballSummit_MotionSet(obj, 3);
            } else {
                snowballSummit_MotionSet(obj, 1);
            }
            break;
        case 5:
        case 6:
            if (HmfModelData[obj->model[0]].unk40 >= D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2) {
                snowballSummit_MotionSet(obj, 1);
            } else {
                player->speed = 0.0f;
                player->velX = player->velZ = player->speed;
            }
            break;
        case 3:
        case 4:
            if (player->ball == -1) {
                snowballSummit_MotionSetRange(obj, 1, 0, 10);
            } else {
                if (player->motion == 3 && snowballSummit_Ball[player->ball].size >= 1.7) {
                    snowballSummit_MotionSetRange(obj, 4, 12, 6);
                }
                Hu3DMotionAttrChange(obj->model[0], 2, 2);
                Hu3DMotionAttrChange(obj->model[0], 1, 0);
            }
            break;
    }
    pad = GwPlayer[obj->work[0]].pad;
    snowballSummit_FlatVecToPolar(D_800CBB6E_main[pad], -D_800D20A1_main[pad], 0.0f, 0.0f, (Vec *)&turn);
    if (player->ball == -1) {
        snowballSummit_PlayerTurn(obj, turn, 30.0f);
    } else {
        snowballSummit_PlayerTurn(obj, turn, 1.0f / (snowballSummit_Ball[player->ball].size * snowballSummit_Ball[player->ball].size) * 30.0f);
    }
    if (player->motion != 5 && player->motion != 6) {
        snowballSummit_PlayerWalk(obj, turn);
    }
    if (player->hasBall == 0) {
        player->scoopTime = 0;
        player->scoopCount = 0;
    }
}

// Stand still, turning if the stick is tilted a little.
void snowballSummit_PlayerStopUpdate(omObjData *obj) {
    SnowballSummitPlayer *player = &snowballSummit_Player[obj->work[0]];
    SnowballTurn turn;

    switch (player->motion) {
        case 2:
            if (player->scoopTime <= 0) {
                if (player->hasBall != 0) {
                    snowballSummit_MotionSetRange(obj, 3, 12, 10);
                    Hu3DMotionTimeSet(obj->model[0], 12.0f);
                    Hu3DMotionAttrChange(obj->model[0], 2, 0);
                    Hu3DMotionAttrChange(obj->model[0], 1, 1);
                } else {
                    snowballSummit_MotionSetRange(obj, 0, 0, 10);
                }
            }
            break;
        case 3:
        case 4:
            if (player->ball == -1) {
                snowballSummit_MotionSetRange(obj, 0, 0, 10);
            } else {
                if (player->motion == 3 && snowballSummit_Ball[player->ball].size >= 1.7) {
                    snowballSummit_MotionSetRange(obj, 4, 12, 3);
                }
                Hu3DMotionTimeSet(obj->model[0], 12.0f);
                Hu3DMotionAttrChange(obj->model[0], 2, 0);
                Hu3DMotionAttrChange(obj->model[0], 1, 1);
            }
            break;
        case 5:
        case 6:
            if (HmfModelData[obj->model[0]].unk40 >= D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2) {
                snowballSummit_MotionSet(obj, 0);
            }
            break;
        case 1:
            snowballSummit_MotionSet(obj, 0);
            break;
    }
    player->speed = 0.0f;
    player->velX = player->velZ = player->speed;
    if ((D_800CBB6E_main[GwPlayer[obj->work[0]].pad] < 0 ? -D_800CBB6E_main[GwPlayer[obj->work[0]].pad] : D_800CBB6E_main[GwPlayer[obj->work[0]].pad]) > 10 || (D_800D20A1_main[GwPlayer[obj->work[0]].pad] < 0 ? -D_800D20A1_main[GwPlayer[obj->work[0]].pad] : D_800D20A1_main[GwPlayer[obj->work[0]].pad]) > 10) {
        snowballSummit_FlatVecToPolar(D_800CBB6E_main[GwPlayer[obj->work[0]].pad], -D_800D20A1_main[GwPlayer[obj->work[0]].pad], 0.0f, 0.0f, (Vec *)&turn);
        if (player->ball == -1) {
            snowballSummit_PlayerTurn(obj, turn, 30.0f);
        } else {
            snowballSummit_PlayerTurn(obj, turn, 1.0f / (snowballSummit_Ball[player->ball].size * snowballSummit_Ball[player->ball].size) * 30.0f);
        }
    }
}

// Count B presses; ten in a row make a snowball.
void snowballSummit_PlayerScoop(omObjData *obj) {
    SnowballSummitPlayer *player = &snowballSummit_Player[obj->work[0]];

    if (SN_ABS(D_800CBB6E_main[GwPlayer[obj->work[0]].pad]) >= 11 || SN_ABS(D_800D20A1_main[GwPlayer[obj->work[0]].pad]) >= 11 || player->motion == 5 || player->motion == 6) {
        return;
    }
    {
        {
            if (player->motion != 1 && player->motion != 2) {
                snowballSummit_MotionSet(obj, 2);
                player->speed = 0.0f;
                player->velX = player->velZ = player->speed;
            } else if (player->motion != 2 && player->speed == 0.0f) {
                snowballSummit_MotionSet(obj, 2);
                player->speed = 0.0f;
                player->velX = player->velZ = player->speed;
            }
            player->scoopTime = 30;
            player->scoopCount++;
            if (player->scoopCount >= 10) {
                player->ball = snowballSummit_BallTake(obj);
                player->hasBall = 1;
                player->scoopTime = 0;
                player->scoopCount = 0;
                snowballSummit_MotionSet(obj, 3);
                Hu3DMotionTimeSet(obj->model[0], 12.0f);
                if (player->isCom == 0) {
                    omVibrate(obj->work[0], 2, 3, 10);
                }
            } else {
                HuAudFXPlayPlayerChecked(0x438, obj->work[0]);
            }
        }
    }
}

// Roll the snowball away.
void snowballSummit_PlayerThrow(omObjData *obj) {
    SnowballSummitPlayer *player = &snowballSummit_Player[obj->work[0]];
    SnowballSummitSnowball *ball;
    f32 dist;

    switch (player->motion) {
        case 3:
            snowballSummit_MotionSet(obj, 5);
            ball = &snowballSummit_Ball[player->ball];
            dist = ball->size * 37.5 + player->radius;
            ball->obj->trans.x = sindf(player->facing) * dist + obj->trans.x;
            ball->obj->trans.z = cosdf(player->facing) * dist + obj->trans.z;
            break;
        case 4:
            snowballSummit_MotionSet(obj, 6);
            ball = &snowballSummit_Ball[player->ball];
            dist = ball->size * 37.5 + player->radius;
            ball->obj->trans.x = sindf(player->facing) * dist + obj->trans.x;
            ball->obj->trans.z = cosdf(player->facing) * dist + obj->trans.z;
            break;
        default:
            return;
    }
    if (ball->state != 20) {
        ball->state = 10;
    }
    ball->owner = -1;
    player->speed = 0.0f;
    player->velX = player->velZ = player->speed;
    player->hasBall = 0;
    player->ball = -1;
}

// Handle a player's input during play.
void snowballSummit_PlayerControl(omObjData *obj) {
    SnowballSummitPlayer *player = &snowballSummit_Player[obj->work[0]];

    if (player->motion == 5 || player->motion == 6) {
        snowballSummit_PlayerStopUpdate(obj);
    } else if ((D_800D5558_main[GwPlayer[obj->work[0]].pad] & 0x8000) && player->hasBall == 1) {
        snowballSummit_PlayerThrow(obj);
    } else if (SN_ABS(D_800CBB6E_main[GwPlayer[obj->work[0]].pad]) >= 31 || SN_ABS(D_800D20A1_main[GwPlayer[obj->work[0]].pad]) >= 31) {
        snowballSummit_PlayerMoveUpdate(obj);
    } else {
        snowballSummit_PlayerStopUpdate(obj);
    }
    if ((D_800D5558_main[GwPlayer[obj->work[0]].pad] & 0x4000) && player->hasBall == 0) {
        snowballSummit_PlayerScoop(obj);
    }
    if (player->hasBall == 0) {
        if (player->scoopTime > 0) {
            player->scoopTime--;
        } else {
            player->scoopCount = 0;
        }
    }
}

// Slide a player who was hit.
void snowballSummit_PlayerKnockMove(omObjData *obj) {
    SnowballSummitPlayer *player = &snowballSummit_Player[obj->work[0]];
    f32 angle;

    if (player->facing + 180.0f >= 360.0f) {
        angle = player->facing + 180.0f - 360.0f;
    } else {
        angle = player->facing + 180.0f;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
    }
    player->velX = sindf(angle) * player->speed;
    player->velY -= player->gravity;
    if (player->facing + 180.0f >= 360.0f) {
        angle = player->facing + 180.0f - 360.0f;
    } else {
        angle = player->facing + 180.0f;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
    }
    player->velZ = cosdf(angle) * player->speed;
    player->pos.x = obj->trans.x + player->velX;
    player->pos.y = obj->trans.y + player->velY;
    player->pos.z = obj->trans.z + player->velZ;
    if (player->pos.y < 0.0f && player->fallen == 0) {
        player->hitStep = 2;
        player->speed = player->gravity = player->velX = player->velY = player->velZ = player->pos.y = 0.0f;
    }
}

// Run the hit and falling motions.
void snowballSummit_PlayerKnockUpdate(omObjData *obj) {
    SnowballSummitPlayer *player = &snowballSummit_Player[obj->work[0]];

    if (player->fallen != 0) {
        if (player->motion != 8) {
            snowballSummit_MotionSet(obj, 8);
        }
    } else if (player->hitStep == 1) {
        if (player->motion != 7) {
            snowballSummit_MotionSet(obj, 7);
            Hu3DMotionAttrChange(obj->model[0], 2, 0);
            Hu3DMotionAttrChange(obj->model[0], 1, 1);
        }
    } else if (player->hitStep == 2) {
        snowballSummit_MotionSet(obj, 7);
        Hu3DMotionAttrChange(obj->model[0], 1, 0);
        player->hitStep = 3;
    } else if (player->hitStep == 3) {
        if (HmfModelData[obj->model[0]].unk40 >= D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2) {
            snowballSummit_MotionSet(obj, 0);
            player->hitStep = 0;
            player->knockStep = 0;
        }
    }
    if (player->hitStep == 1 && player->knockStep != 0) {
        snowballSummit_PlayerKnockMove(obj);
    }
}

void snowballSummit_MotionSetRange(omObjData *, s32, s32, s32);

// Let a player settle after the game ends.
void snowballSummit_PlayerFinishUpdate(omObjData *obj) {
    SnowballSummitPlayer *player = &snowballSummit_Player[obj->work[0]];
    SnowballSummitSnowball *ball;

    switch (player->knockStep) {
        case 0:
            if (player->motion != 0) {
                snowballSummit_MotionSetRange(obj, 0, 0, 10);
                if (player->ball != -1) {
                    ball = &snowballSummit_Ball[player->ball];
                    ball->state = 20;
                    ball->owner = -1;
                    player->hasBall = 0;
                    player->ball = -1;
                }
            }
            break;
        case 1:
            if (obj->trans.y == 0.0f && player->motion != 0) {
                snowballSummit_MotionSetRange(obj, 0, 0, 10);
                obj->rot.y = 0.0f;
            } else {
                snowballSummit_PlayerKnockUpdate(obj);
            }
            break;
        case 2:
            snowballSummit_PlayerKnockUpdate(obj);
            break;
        case 3:
            snowballSummit_PlayerKnockUpdate(obj);
            break;
    }
    if (player->motion == 0) {
        obj->rot.y = 0.0f;
    }
}

// Play the winning or standing motion.
void snowballSummit_PlayerResultUpdate(omObjData *obj) {
    u32 idx = obj->work[0];
    SnowballSummitPlayerMotion *player = (SnowballSummitPlayerMotion *)&snowballSummit_Player[idx];
    s32 voice = D_800A178C_main[GwPlayer[idx].chr][0];

    if (snowballSummit_GameOver != 0) {
        if (player->knockStep == 0 && player->motion != 9) {
            snowballSummit_MotionSet(obj, 9);
            Hu3DMotionAttrChange(obj->model[0], 2, 0);
            CharVoicePlay(voice | 0x2F);
        }
    } else if (player->motion != 10) {
        snowballSummit_MotionSet(obj, 10);
        Hu3DMotionAttrChange(obj->model[0], 2, 0);
    }
}

// Per-frame player update by state.
void snowballSummit_PlayerUpdate(omObjData *obj) {
    SnowballSummitPlayerHead *player = (SnowballSummitPlayerHead *)&snowballSummit_Player[obj->work[0]];

    if (player->id != -1) {
        switch (snowballSummit_State) {
            case 2:
                if (player->isCom != 0) {
                    snowballSummit_ComInput(obj);
                }
                if (player->knockStep == 0) {
                    snowballSummit_PlayerControl(obj);
                } else {
                    snowballSummit_PlayerKnockUpdate(obj);
                }
                break;
            case 3:
                snowballSummit_PadClear(obj->work[0]);
                snowballSummit_PlayerFinishUpdate(obj);
                break;
            case 4:
                snowballSummit_PadClear(obj->work[0]);
                snowballSummit_PlayerResultUpdate(obj);
                break;
            case 0:
            case 1:
            case 5:
                snowballSummit_PadClear(obj->work[0]);
                break;
        }
    }
}

typedef struct SnowballStart {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
    /* 0x08 */ f32 rotY;
} SnowballStart; // sizeof 0xC
extern SnowballStart snowballSummit_StartPos[];
extern s32 snowballSummit_StartSpot;
extern s32 D_800A1790_main[][6];

// Load one player's character and set up their values.
void snowballSummit_PlayerCreate(omObjData *obj) {
    s32 chr;
    SnowballSummitPlayer *player;

    chr = GwPlayer[obj->work[0]].chr;
    obj->model[0] = ModelRead3(D_800A178C_main[(u16)chr][0] | D_800A1790_main[(u16)chr][0], 0x2B9);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 0x89));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0x85));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x86));
    MotionRead(obj, 5, HuCharDataIdGet(chr, 0x87));
    MotionRead(obj, 6, HuCharDataIdGet(chr, 0x88));
    MotionRead(obj, 7, HuCharDataIdGet(chr, 0xF));
    MotionRead(obj, 8, HuCharDataIdGet(chr, 0x9F));
    MotionRead(obj, 9, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 10, HuCharDataIdGet(chr, 0x38));
    obj->model[1] = ModelRead(0, 0xC9);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 10.0f, 0.0f);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    if (obj->work[0] == 0) {
        snowballSummit_StartSpot = rand8() & 3;
        obj->trans.x = snowballSummit_StartPos[snowballSummit_StartSpot].x;
        obj->trans.y = 0.0f;
        obj->trans.z = snowballSummit_StartPos[snowballSummit_StartSpot].z;
        obj->rot.y = snowballSummit_StartPos[snowballSummit_StartSpot].rotY;
    } else {
        if (++snowballSummit_StartSpot >= 4) {
            snowballSummit_StartSpot = 0;
        }
        obj->trans.x = snowballSummit_StartPos[snowballSummit_StartSpot].x;
        obj->trans.y = 0.0f;
        obj->trans.z = snowballSummit_StartPos[snowballSummit_StartSpot].z;
        obj->rot.y = snowballSummit_StartPos[snowballSummit_StartSpot].rotY;
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 20.0f + 5.0f, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[1], 2);
    obj->func = snowballSummit_PlayerUpdate;
    player = &snowballSummit_Player[obj->work[0]];
    player->state = 0;
    player->motion = 0;
    player->isCom = GwPlayer[obj->work[0]].stat & 1;
    player->difficulty = GwPlayer[obj->work[0]].cpu_difficulty;
    player->speed = 0.0f;
    player->facing = 0.0f;
    player->fallAngle = 0.0f;
    player->scoopTime = 30;
    player->scoopCount = 0;
    player->hasBall = 0;
    player->velX = 0.0f;
    player->velY = 0.0f;
    player->velZ = 0.0f;
    player->gravity = 0.0f;
    player->pos.x = obj->trans.x;
    player->pos.y = obj->trans.y;
    player->pos.z = obj->trans.z;
    player->knockStep = 0;
    player->fallen = 0;
    player->radius = 50.0f;
    player->height = 150.0f;
    player->sprayWait = 0;
    player->ball = -1;
    player->hitStep = 0;
    player->obj = obj;
    player->comScooping = 0;
    switch (player->difficulty) {
        case 0:
            player->comPressChance = 90;
            player->comAimRange = 200;
            player->comAttackOdds = 6;
            player->comDodgeOdds = 4;
            player->comWait = 0;
            player->comStickY = 0;
            player->comStickX = 0;
            player->comThrowSize = 1.7f;
            break;
        case 1:
            player->comPressChance = 100;
            player->comAimRange = 250;
            player->comAttackOdds = 5;
            player->comDodgeOdds = 5;
            player->comWait = 0;
            player->comStickY = 0;
            player->comStickX = 0;
            player->comThrowSize = 2.0f;
            break;
        case 2:
            player->comPressChance = 120;
            player->comAimRange = 300;
            player->comAttackOdds = 4;
            player->comDodgeOdds = 10;
            player->comWait = 0;
            player->comStickY = 0;
            player->comStickX = 0;
            player->comThrowSize = 1.7f;
            break;
        default:
            player->comPressChance = 140;
            player->comAimRange = 400;
            player->comAttackOdds = 10;
            player->comDodgeOdds = 12;
            player->comWait = 0;
            player->comStickY = 0;
            player->comStickX = 0;
            player->comThrowSize = 2.0f;
            break;
    }
}

// Add the four players.
void snowballSummit_PlayersAdd(void) {
    omObjData *obj;
    s32 i;
    u32 v;

    for (i = 0; i < 4; i++) {
        obj = omAddObj(0x12C, 9, 0x3C, -1, snowballSummit_PlayerCreate);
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
    }
}

// Claim a free snowball for a player.
s32 snowballSummit_BallTake(omObjData *obj) {
    SnowballSummitSnowball *ball;
    s32 i;

    for (i = 0; i < 16; i++) {
        ball = &snowballSummit_Ball[i];
        if (ball->state == 0) {
            ball->state = 1;
            ball->owner = obj->work[0];
            return i;
        }
    }
    return -1;
}

// Per-frame snowball update: appear, roll or break.
void snowballSummit_BallUpdate(omObjData *obj) {
    SnowballSummitSnowball *ball = &snowballSummit_Ball[obj->work[0]];
    SnowballSummitPlayer *player;

    if (ball->state == -1) {
        return;
    }
    if (snowballSummit_State >= 3 && ball->state > 0 && ball->falling == 0) {
        ball->state = 20;
    }
    switch (ball->state) {
        case 0:
            break;
        case 1:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            Hu3DModelAttrChange(obj->model[1], 4, 0);
            ball->size = 1.0f;
            ball->state = 2;
            break;
        case 2:
            ball->state = 3;
            break;
        case 10:
            ball->state = 11;
            break;
        case 11:
            ball->state = 12;
            break;
        case 20:
            if (ball->soundOn == 1 && ball->sound != -1) {
                HuAudFXStop((s16)ball->sound);
                ball->soundOn = 0;
                ball->sound = -1;
                snowballSummit_RollSoundOn = 0;
            }
            snowballSummit_BreakStart(obj, 30, 0.1f, ball->size * 0.5, ball->size * 0.5 + 0.2, 0.0f, 0.0f, 0.0f);
            snowballSummit_PuffStart(obj, 40, ball->size * 0.1 * 0.5, ball->size * 1.2 * 0.5, 0.0f, 0.0f, 0.0f);
            if (ball->owner != -1) {
                player = &snowballSummit_Player[ball->owner];
                player->ball = -1;
                player->hasBall = 0;
                player->scoopTime = 0;
                player->scoopCount = 0;
            }
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            ball->state = 0;
            ball->unused04 = 0;
            ball->unused08 = 0;
            ball->size = 1.0f;
            ball->unused14 = 0.0f;
            ball->falling = 0;
            ball->owner = -1;
            ball->sprayWait = 0;
            ball->unused2C = 0;
            ball->unused30 = 0;
            break;
    }
}

// Create one snowball, hidden.
void snowballSummit_BallCreate(omObjData *obj) {
    SnowballSummitSnowball *ball;

    if (obj->work[0] == 0) {
        obj->model[0] = snowballSummit_BallModel = ModelRead3(0x490004, 0x16B9);
    } else {
        obj->model[0] = Hu3DModelLink(snowballSummit_BallModel);
    }
    obj->model[1] = ModelRead(0, 0x14C9);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 10.0f, 0.0f);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y + 20.0f, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 5.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[1], 2);
    obj->func = snowballSummit_BallUpdate;
    ball = &snowballSummit_Ball[obj->work[0]];
    ball->state = 0;
    ball->unused04 = 0;
    ball->unused08 = 0;
    ball->size = 1.0f;
    ball->unused14 = 0.0f;
    ball->falling = 0;
    ball->obj = obj;
    ball->owner = -1;
    ball->sprayWait = 0;
    ball->unused2C = 0;
    ball->unused30 = 0;
}

// Add the sixteen snowballs.
void snowballSummit_BallsAdd(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        omAddObj(0x190, 2, 0, -1, snowballSummit_BallCreate)->work[0] = i;
    }
}

// Show the scooping effect by a player.
void snowballSummit_ScoopFxUpdate(omObjData *obj) {
    s32 idx = obj->work[0];
    SnowballSummitScoopFx *entry = &snowballSummit_ScoopFx[idx];
    SnowballSummitPlayer *player;

    if (entry->state != -1) {
        player = &snowballSummit_Player[idx];
        if (player->state == -1) {
            entry->state = 0;
        }
        switch (entry->state) {
            case 0:
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                if (player->motion == 2) {
                    entry->state = 1;
                }
                break;
            case 1:
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                if (player->motion != 2) {
                    entry->state = 0;
                }
                break;
        }
        obj->trans.x = player->pos.x;
        obj->trans.y = player->pos.y + 50.0f;
        obj->trans.z = player->pos.z;
        obj->rot.y = player->obj->rot.y;
    }
}

// Create one player's scooping effect.
void snowballSummit_ScoopFxCreate(omObjData *obj) {
    SnowballSummitPlayer *player;
    SnowballSummitScoopFx *entry;

    if (obj->work[0] == 0) {
        obj->model[0] = snowballSummit_ScoopModel = ModelRead3(0x49000C, 0x1699);
    } else {
        obj->model[0] = Hu3DModelLink(snowballSummit_ScoopModel);
    }
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    player = &snowballSummit_Player[obj->work[0]];
    obj->trans.x = player->pos.x;
    obj->trans.y = player->pos.y + 40.0f;
    obj->trans.z = player->pos.z;
    Hu3DModelCameraSet(obj->model[0], 2);
    obj->func = snowballSummit_ScoopFxUpdate;
    entry = &snowballSummit_ScoopFx[obj->work[0]];
    entry->state = 0;
    entry->obj = obj;
}

// Add the four scooping effects.
void snowballSummit_ScoopFxAdd(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        omAddObj(0x1fe, 1, 1, -1, snowballSummit_ScoopFxCreate)->work[0] = i;
    }
}

// Do nothing.
void snowballSummit_RollFxUpdate(void) {
}

// Create one player's rolling effect.
void snowballSummit_RollFxCreate(omObjData *obj) {
    SnowballSummitPlayer *player;
    SnowballSummitRollFx *entry;

    if (obj->work[0] == 0) {
        obj->model[0] = snowballSummit_RollModel = ModelRead3(0x49000B, 0x1699);
    } else {
        obj->model[0] = Hu3DModelLink(snowballSummit_RollModel);
    }
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    player = &snowballSummit_Player[obj->work[0]];
    obj->trans.x = player->pos.x;
    obj->trans.y = player->pos.y + 20.0f;
    obj->trans.z = player->pos.z;
    Hu3DModelCameraSet(obj->model[0], 2);
    obj->func = (void (*)(omObjData *))snowballSummit_RollFxUpdate;
    entry = &snowballSummit_RollFx[obj->work[0]];
    entry->state = 0;
    entry->soundOn = 0;
    entry->sound = -1;
    entry->obj = obj;
}

// Add the four rolling effects.
void snowballSummit_RollFxAdd(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        omAddObj(0x208, 1, 1, -1, snowballSummit_RollFxCreate)->work[0] = i;
    }
}

// Do nothing until the state changes.
void snowballSummit_MainWaitStep(void) {
}

// Count down, then move on to leaving.
void snowballSummit_MainLeaveWait(omObjData *obj) {
    if (snowballSummit_WaitTime > 0) {
        snowballSummit_WaitTime--;
    } else {
        snowballSummit_StateStep = 1;
        obj->func = (void *)snowballSummit_MainWaitStep;
    }
}

// Wait for the result message.
void snowballSummit_MainResultWait(omObjData *obj) {
    if (GMesStatGet() & 2) {
        snowballSummit_WaitTime = 20;
        obj->func = snowballSummit_MainLeaveWait;
    }
}

// The only player left, or -1.
s32 snowballSummit_WinnerGet(void) {
    s32 i;
    s32 count;
    s32 last;
    SnowballSummitPlayer *players;

    for (i = 0, count = 0, last = -1, players = snowballSummit_Player; i < 4; i++) {
        if ((u32)players[i].state < 90) {
            count++;
            last = i;
        }
    }
    if (count == 1) {
        snowballSummit_GameOver = 1;
        return last;
    }
    return -1;
}

// Give the winner 10 coins and show their name.
void snowballSummit_WinnerSet(s32 index) {
    SnowballSummitPlayer *player = &snowballSummit_Player[index];

    GwPlayer[player->obj->work[0]].bonusCoin = 10;
    GMesCreate(0x16, GwPlayer[player->obj->work[0]].chr);
    HuAudSeqPlay(0x65);
}

// Show the winner or a draw.
void snowballSummit_MainResult(omObjData *obj) {
    s32 index;

    if (snowballSummit_WaitTime > 0) {
        snowballSummit_WaitTime--;
    } else {
        index = snowballSummit_WinnerGet();
        if (index == -1) {
            GMesCreate(0x20);
            HuAudSeqPlay(0x6C);
            snowballSummit_WaitTime = 0x90;
        } else {
            snowballSummit_WinnerSet(index);
        }
        obj->func = snowballSummit_MainResultWait;
    }
}

// Wait until the players left have settled.
void snowballSummit_MainSettleWait(omObjData *obj) {
    SnowballSummitPlayer *player;
    s32 i;

    if (snowballSummit_WaitTime > 0) {
        snowballSummit_WaitTime--;
        return;
    }
    for (i = 0; i < 4; i++) {
        player = &snowballSummit_Player[i];
        if (player->state < 0 || player->fallen != 0) {
            continue;
        }
        if (obj->trans.y != 0.0f) {
            if (player->knockStep == 1) {
                break;
            }
        } else if (player->motion != 0) {
            break;
        }
    }
    if (i >= 4) {
        snowballSummit_StateStep = 1;
        obj->func = snowballSummit_MainResult;
    }
}

// Wait for the "finish" message.
void snowballSummit_MainFinishWait(omObjData *obj) {
    if (GMesStatGet() == 0) {
        snowballSummit_WaitTime = 15;
        obj->func = snowballSummit_MainSettleWait;
    }
}

// Show the "finish" message.
void snowballSummit_MainFinish(omObjData *obj) {
    GMesCreate(0xE);
    HuAudSeqFadeOut(120);
    snowballSummit_WaitTime = 75;
    obj->func = snowballSummit_MainFinishWait;
}

// 1 when one player is left, -1 when none, 0 otherwise.
s32 snowballSummit_AliveCheck(void) {
    s32 i;
    s32 count;
    SnowballSummitPlayer *players;

    for (i = 0, count = 0, players = snowballSummit_Player; i < 4; i++) {
        count += (u32)players[i].state < 90;
    }
    if (count == 1) {
        return 1;
    }
    if (count == 0) {
        return -1;
    }
    return 0;
}

// Run the timer until it ends or one or no players are left.
void snowballSummit_MainPlay(omObjData *obj) {
    s32 time = snowballSummit_WaitTime;
    s32 result;

    if (time != 0) {
        snowballSummit_WaitTime = time - 1;
        GMesTimerValueSet((time + 28) / 30);
        result = snowballSummit_AliveCheck();
        if (result == 1) {
            GMesTimerEnd();
            snowballSummit_WaitTime = 90;
            obj->func = snowballSummit_MainFinish;
            snowballSummit_StateStep = result;
            return;
        }
        if (result == -1) {
            GMesTimerEnd();
            snowballSummit_WaitTime = 90;
            obj->func = snowballSummit_MainFinish;
            HuAudSeqFadeOut(120);
            snowballSummit_StateStep = 1;
        }
    } else {
        GMesTimerEnd();
        obj->func = snowballSummit_MainFinish;
        HuAudSeqFadeOut(120);
        snowballSummit_StateStep = 1;
    }
}

// Show the timer and start play.
void snowballSummit_MainPlayStart(omObjData *obj) {
    GMesCreate(0x1A, 60, 160, 28);
    snowballSummit_WaitTime = 1801;
    obj->func = snowballSummit_MainPlay;
}

// Start the music and wait for the "start" message.
void snowballSummit_MainStartWait(omObjData *obj) {
    if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
        obj->func = snowballSummit_MainPlayStart;
        snowballSummit_StateStep = 1;
        HuAudSeqPlay(0x30);
    }
}

// Show the "start" message.
void snowballSummit_MainStart(omObjData *obj) {
    GMesCreate(3);
    obj->func = snowballSummit_MainStartWait;
    snowballSummit_StateStep = 1;
}

// Set up the two cameras once.
void snowballSummit_CameraInit(omObjData *obj) {
    Vec target;
    Vec eye;
    Vec cam;
    u32 i;

    if (snowballSummit_CameraDone == 0) {
        snowballSummit_CameraDone = 1;
        eye.x = 1975.0f;
        eye.y = 0.0f;
        eye.z = 2700.0f;
        target.x = -40.0f;
        target.y = 0.0f;
        target.z = 45.0f;
        snowballSummit_VecToPolar(&target, &eye, &cam);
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

// Stop sounds and leave.
void snowballSummit_Exit(void) {
    osViBlack(0U);
    HuAudFXStop(-1);
    omOvlReturnEx(1);
}

// Leave once the screen has faded out.
void snowballSummit_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = snowballSummit_Exit;
    }
}

// Fade out and leave early when asked to.
void snowballSummit_QuitCheck(omObjData *obj) {
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 20);
        obj->func = snowballSummit_ExitWait;
        HuAudSeqFadeOut(30);
        HuAudFXFadeOutAll(30);
    }
}

// Add the pending step to the state.
void snowballSummit_StateAdvance(void) {
    snowballSummit_State += snowballSummit_StateStep;
    snowballSummit_StateStep = 0;
}

// Flag pairs of players that touch.
s32 snowballSummit_PlayersHitCheck(SnowballSummitPlayer *self) {
    SnowballSummitPlayer *other;
    Vec dist;
    f32 range;
    f32 d;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->obj->work[0] == i || self->hits[i] != 0) {
            continue;
        }
        other = &snowballSummit_Player[i];
        if (other->state == -1) {
            continue;
        }
        snowballSummit_FlatVecToPolar(self->pos.x, self->pos.z, other->pos.x, other->pos.z, &dist);
        range = self->radius + other->radius;
        d = dist.x;
        if (d < 0.0f) {
            d = -d;
        }
        if (d < range && self->pos.y <= other->height && self->knockStep == 0) {
            self->hits[i] = 1;
            self->hit = 1;
            other->hits[self->obj->work[0]] = 1;
            other->hit = 1;
        }
    }
    return self->hit != 0;
}

// Make a player who is past the edge fall off.
s32 snowballSummit_EdgeCheck(SnowballSummitPlayerEdge *player) {
    SnowballSummitObjView *object = player->target;
    f32 dx = object->x + player->velX;
    f32 dz = object->z + player->velZ;
    f32 angle;
    s32 state;

    if (476100.0f < dx * dx + dz * dz) {
        if (player->knockStep == 0 || player->hitStep >= 2) {
            player->posY = 20.0f;
            angle = snowballSummit_AngleGet(player->posX, player->posZ);
            player->posX = sindf(angle) * 30.0f + player->posX;
            player->posZ = cosdf(angle) * 30.0f + player->posZ;
            state = 3;
        } else {
            state = 2;
        }
        player->knockStep = state;
        CharFXPlayPlayer(0x286, player->target->player);
        HuAudFXPlay(0x43B);
        player->fallen = 1;
        player->fallAngle = 306.38437f;
        player->fallSpeed = 7.0f;
        player->speed = 2.0f;
    } else {
        player->fallen = 0;
    }
    return player->fallen;
}

// Push touching players apart.
void snowballSummit_PlayersPush(SnowballSummitPlayer *player) {
    SnowballSummitPlayer *other;
    Vec dir;
    f32 push;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (player->obj->work[0] == i || player->hits[i] != 1) {
            continue;
        }
        other = &snowballSummit_Player[i];
        if (other->state == -1) {
            continue;
        }
        snowballSummit_FlatVecToPolar(player->pos.x, player->pos.z, other->pos.x, other->pos.z, &dir);
        if (player->knockStep != 0) {
            player->pos.x = other->obj->trans.x + sindf(dir.z) * (other->radius + player->radius + 1.0f);
            player->pos.z = other->obj->trans.z + cosdf(dir.z) * (other->radius + player->radius + 1.0f);
            player->velX = -player->velX;
            player->velZ = -player->velZ;
            player->hits[i] = 0;
            other->hits[player->obj->work[0]] = 0;
        } else if (other->speed == 0.0f) {
            player->pos.x = other->obj->trans.x + sindf(dir.z) * (other->radius + player->radius + 1.0f);
            player->pos.z = other->obj->trans.z + cosdf(dir.z) * (other->radius + player->radius + 1.0f);
            player->velX = player->pos.x - player->obj->trans.x;
            player->velZ = player->pos.z - player->obj->trans.z;
            player->hits[i] = 0;
            other->hits[player->obj->work[0]] = 0;
        } else if (player->speed != 0.0f) {
            push = (other->radius + player->radius - dir.x) * 0.5;
            player->pos.x = sindf(dir.z) * (push + 1.0f) + player->pos.x;
            player->pos.z = cosdf(dir.z) * (push + 1.0f) + player->pos.z;
            player->velX = player->pos.x - player->obj->trans.x;
            player->velZ = player->pos.z - player->obj->trans.z;
            other->pos.x = sindf(SN_WRAP360(dir.z + 180.0f)) * (push + 1.0f) + other->pos.x;
            other->pos.z = cosdf(SN_WRAP360(dir.z + 180.0f)) * (push + 1.0f) + other->pos.z;
            other->velX = other->pos.x - other->obj->trans.x;
            other->velZ = other->pos.z - other->obj->trans.z;
            player->hits[i] = 0;
            other->hits[player->obj->work[0]] = 0;
        }
    }
}

// Move a player who is falling off the summit.
void snowballSummit_PlayerFall(SnowballSummitPlayer *player) {
    f32 angle;
    f32 rise;

    if (player->speed >= 7.0f) {
        player->speed = 7.0f;
    } else {
        player->speed += 1.0f;
    }
    if (player->pos.y < -2000.0f) {
        player->pos.y = -2000.0f;
        player->speed = player->gravity = player->fallAngle = player->velX = player->velY = player->velZ = 0.0f;
        Hu3DModelAttrChange(player->obj->model[0], 4, 4);
        player->state = 90;
        return;
    }
    if (player->pos.x * player->pos.x + player->pos.z * player->pos.z > 9000000.0f) {
        Hu3DModelAttrChange(player->obj->model[0], 4, 4);
        player->state = 90;
        return;
    }
    angle = snowballSummit_AngleGet(player->pos.x, player->pos.z);
    player->pos.x = player->speed * player->speed * cosdf(player->fallAngle) * sindf(angle) + player->pos.x;
    player->pos.z = player->speed * player->speed * cosdf(player->fallAngle) * cosdf(angle) + player->pos.z;
    rise = player->fallSpeed * player->fallSpeed * sindf(player->fallAngle);
    if (player->knockStep == 3) {
        player->pos.y = rise + player->pos.y;
    } else if (player->knockStep == 2) {
        player->velY -= player->gravity;
        if (player->pos.y < rise) {
            player->pos.y = rise + player->pos.y;
            player->knockStep = 3;
        }
    }
}

// Place a player's model and shadow and add snow spray.
void snowballSummit_PlayerModelSet(SnowballSummitPlayer *player) {
    omObjData *obj = player->obj;
    f32 angle;

    if (player->knockStep == 2 || player->knockStep == 3) {
        obj->trans.x = player->pos.x;
        obj->trans.y = player->pos.y;
        obj->trans.z = player->pos.z;
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 5.0f, obj->trans.z);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
    } else {
        if (player->knockStep == 1) {
            obj->trans.x = player->pos.x;
            obj->trans.y = player->pos.y;
            obj->trans.z = player->pos.z;
            Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
            Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 20.0f + 5.0f, obj->trans.z);
        } else {
            obj->trans.x = player->pos.x;
            obj->trans.z = player->pos.z;
            player->facing = obj->rot.y;
            Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
            Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 20.0f + 5.0f, obj->trans.z);
        }
    }
    if (((player->fallen != 0 && obj->trans.y > -2000.0f) || player->hitStep == 1) && player->pos.y > -1900.0f) {
        if (player->sprayWait > 0) {
            player->sprayWait--;
        } else {
            angle = snowballSummit_AngleGet(player->pos.x, player->pos.z);
            snowballSummit_PuffStart(player->obj, 40, 0.1f, 1.6f, sindf(angle) * 50.0f, 60.0f, cosdf(angle) * 50.0f);
            player->sprayWait = 1;
        }
    }
}

// A sliding player knocks over others they touch.
void snowballSummit_KnockHitCheck(SnowballSummitPlayer *player) {
    omObjData *obj = player->obj;
    omObjData *otherObj;
    SnowballSummitPlayer *other;
    Vec dist;
    f32 range;
    f32 d;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i == obj->work[0]) {
            continue;
        }
        other = &snowballSummit_Player[i];
        if (other->state == 90 || other->fallen != 0) {
            continue;
        }
        otherObj = other->obj;
        snowballSummit_FlatVecToPolar(obj->trans.x, obj->trans.z, otherObj->trans.x, otherObj->trans.z, &dist);
        range = player->radius + other->radius;
        d = dist.x;
        if (d < 0.0f) {
            d = -d;
        }
        if (d < range && obj->trans.y < otherObj->trans.y + other->height) {
            player->hitStep = 1;
            player->knockStep = 1;
            player->speed = 10.0f;
            player->velY = 20.0f;
            player->gravity = 4.0f;
            player->facing = SN_WRAP360(dist.z + 180.0f + (u8)(rand8() % 20));
        }
    }
}

// Run all player collisions.
void snowballSummit_PlayersCollide(void) {
    SnowballSummitPlayer *player;
    s32 i;
    s32 j;
    s32 done;
    s32 count = 0;

    do {
        done = 1;
        count++;
        for (i = 0; i < 4; i++) {
            player = &snowballSummit_Player[i];
            for (j = 0; j < 4; j++) {
                player->hits[j] = 0;
            }
            player->hit = 0;
        }
        for (i = 0; i < 4; i++) {
            player = &snowballSummit_Player[i];
            if (player->state != -1 && player->knockStep == 0) {
                if (snowballSummit_PlayersHitCheck(player)) {
                    done = 0;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            player = &snowballSummit_Player[i];
            if (player->state != -1 && player->fallen == 0) {
                snowballSummit_EdgeCheck((SnowballSummitPlayerEdge *)player);
            }
        }
        for (i = 0; i < 4; i++) {
            player = &snowballSummit_Player[i];
            if (player->state != -1 && player->hit == 1 && player->knockStep == 0) {
                snowballSummit_PlayersPush(player);
            }
        }
    } while (done == 0 && count < 10);
    for (i = 0; i < 4; i++) {
        player = &snowballSummit_Player[i];
        if (player->state != -1 && player->fallen == 1) {
            snowballSummit_PlayerFall(player);
        }
    }
    for (i = 0; i < 4; i++) {
        player = &snowballSummit_Player[i];
        if (player->state != -1) {
            snowballSummit_PlayerModelSet(player);
        }
    }
    for (i = 0; i < 4; i++) {
        player = &snowballSummit_Player[i];
        if (player->state != -1 && player->knockStep == 1) {
            snowballSummit_KnockHitCheck(player);
        }
    }
}

// Make a snowball past the edge fall off.
void snowballSummit_BallEdgeCheck(SnowballSummitSnowball *ball) {
    f32 x = ball->obj->trans.x;
    f32 z = ball->obj->trans.z;
    f32 angle;
    SnowballSummitPlayer *player;
    SnowballSummitRollFx *entry;

    if (x * x + z * z > 476100.0f) {
        if (ball->owner != -1) {
            player = &snowballSummit_Player[ball->owner];
            entry = &snowballSummit_RollFx[ball->owner];
            player->ball = -1;
            player->hasBall = 0;
            player->scoopTime = 0;
            player->scoopCount = 0;
            if (entry->soundOn == 1 && entry->sound != -1) {
                HuAudFXStop((s16)entry->sound);
                entry->soundOn = 0;
                entry->sound = -1;
            }
        }
        ball->falling = 1;
        ball->fallAngle = 306.38437f;
        ball->fallSpeed = 7.0f;
        ball->outSpeed = 2.0f;
        ball->owner = -1;
        ball->sprayWait = 0;
        angle = snowballSummit_AngleGet(ball->obj->trans.x, ball->obj->trans.z);
        ball->obj->trans.x += sindf(angle) * (ball->size * 37.5);
        ball->obj->trans.z += cosdf(angle) * (ball->size * 37.5);
        Hu3DModelAttrChange(ball->obj->model[1], 4, 4);
    } else {
        ball->falling = 0;
    }
}

// Grow and move a snowball that is being pushed.
void snowballSummit_BallCarryMove(SnowballSummitSnowball *ball) {
    SnowballSummitPlayer *player = &snowballSummit_Player[ball->owner];
    omObjData *obj = ball->obj;
    f32 dist;

    if (ball->size < 4.0f) {
        ball->size = ball->size + player->speed * 0.003;
    } else {
        ball->size = 4.0f;
    }
    obj->scale.x = obj->scale.y = obj->scale.z = ball->size;
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    if (ball->size < 1.7) {
        dist = ball->size * 37.5 + player->radius;
    } else {
        dist = ball->size * 37.5 + player->radius * 0.6;
    }
    obj->trans.x = sindf(player->facing) * dist + player->pos.x;
    obj->trans.y = ball->size * 37.5 + 20.0;
    obj->trans.z = cosdf(player->facing) * dist + player->pos.z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 30.0f, obj->trans.z);
    obj->rot.x = SN_WRAP360D(obj->rot.x + (player->speed * 0.3) * (player->speed * 0.3));
    obj->rot.y = player->facing;
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    if (ball->state == 2) {
        snowballSummit_PuffStart(obj, 40, 0.1f, 1.6f, 0.0f, 0.0f, 0.0f);
    }
}

// Move a snowball that was rolled away.
void snowballSummit_BallRollMove(SnowballSummitSnowball *ball) {
    omObjData *obj = ball->obj;
    f32 speed;
    f32 x;
    f32 y;
    f32 z;

    if (snowballSummit_RollSoundOn == 0) {
        ball->sound = HuAudFXPlay(0x43A);
        if (ball->sound != -1) {
            ball->soundOn = 1;
            snowballSummit_RollSoundOn = 1;
        }
    }
    speed = 1.0f / (ball->size * ball->size + 1.0f) * 25.0f + 9.0f;
    obj->trans.x += sindf(obj->rot.y) * speed;
    obj->trans.z += cosdf(obj->rot.y) * speed;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 30.0f, obj->trans.z);
    obj->rot.x = SN_WRAP360D(obj->rot.x + (speed * 0.3) * (speed * 0.3));
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    if (ball->state == 11) {
        x = sindf(SN_WRAP360(obj->rot.y + 180.0f)) * ball->size;
        y = obj->trans.y - (obj->trans.y - 120.0f);
        z = cosdf(SN_WRAP360(obj->rot.y + 180.0f)) * ball->size;
        snowballSummit_PuffStart(obj, 20, 0.2f, 2.0f, x, y, z);
    }
}

// Move a snowball falling off the summit.
void snowballSummit_BallFall(SnowballSummitSnowball *ball) {
    omObjData *obj = ball->obj;
    f32 angle;

    if (ball->soundOn == 1 && ball->sound != -1) {
        HuAudFXStop((s16)ball->sound);
        ball->soundOn = 0;
        ball->sound = -1;
        snowballSummit_RollSoundOn = 0;
    }
    if (ball->outSpeed >= 7.0f) {
        ball->outSpeed = 7.0f;
    } else {
        ball->outSpeed += 1.0f;
    }
    if (ball->sprayWait > 0) {
        ball->sprayWait--;
    } else {
        snowballSummit_PuffStart(obj, 40, ball->size * 0.1 * 0.5, ball->size * 1.2 * 0.5, 0.0f, 0.0f, 0.0f);
        ball->sprayWait = 1;
    }
    if (obj->trans.y < -1200.0f) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        ball->state = 0;
        ball->falling = 0;
        ball->fallAngle = 0.0f;
        ball->fallSpeed = 0.0f;
        ball->outSpeed = 0.0f;
        ball->owner = -1;
        ball->sprayWait = 0;
        return;
    }
    angle = snowballSummit_AngleGet(obj->trans.x, obj->trans.z);
    obj->trans.x += ball->outSpeed * ball->outSpeed * cosdf(ball->fallAngle) * sindf(angle);
    obj->trans.z += ball->outSpeed * ball->outSpeed * cosdf(ball->fallAngle) * cosdf(angle);
    obj->trans.y += ball->fallSpeed * ball->fallSpeed * sindf(ball->fallAngle);
}

// Knock over players hit by a snowball.
void snowballSummit_BallPlayerHitCheck(SnowballSummitSnowball *ball) {
    omObjData *obj = ball->obj;
    omObjData *other;
    SnowballSummitPlayer *player;
    SnowballSummitRollFx *entry;
    Vec dist;
    f64 range;
    f32 d;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i == ball->owner) {
            continue;
        }
        player = &snowballSummit_Player[i];
        if (player->state == 90 || player->fallen != 0) {
            continue;
        }
        other = player->obj;
        snowballSummit_FlatVecToPolar(obj->trans.x, obj->trans.z, other->trans.x, other->trans.z, &dist);
        range = ball->size * 37.5 + player->radius;
        d = dist.x;
        if (d < 0.0f) {
            d = -d;
        }
        if (d < range && other->trans.y < ball->size * 37.5 * 2.0) {
            if (ball->soundOn == 1 && ball->sound != -1) {
                HuAudFXStop((s16)ball->sound);
                ball->soundOn = 0;
                ball->sound = -1;
                snowballSummit_RollSoundOn = 0;
            }
            if (ball->owner != -1) {
                entry = &snowballSummit_RollFx[ball->owner];
                if (entry->soundOn == 1 && entry->sound != -1) {
                    HuAudFXStop((s16)entry->sound);
                    entry->soundOn = 0;
                    entry->sound = -1;
                }
            }
            HuAudFXPlayPlayerChecked(0x43C, player->obj->work[0]);
            snowballSummit_HitTime[other->work[0]] = 30;
            ball->state = 20;
            player->hitStep = 1;
            player->knockStep = 1;
            if (ball->size < 2.0f) {
                player->speed = ball->size * 10.0f;
                player->velY = ball->size * 16.0f;
            } else {
                player->speed = ball->size * 15.0f;
                player->velY = ball->size * 20.0f;
                HuAudFXPlayPlayerChecked(0x43E, player->obj->work[0]);
            }
            player->gravity = 4.0f;
            player->facing = dist.z;
            if (player->ball != -1) {
                snowballSummit_Ball[player->ball].state = 20;
            }
            if (player->isCom == 0) {
                omVibrate(other->work[0], 20, 0, 20);
            }
        }
    }
}

// Handle a snowball hitting players and other snowballs.
void snowballSummit_BallHitCheck(SnowballSummitSnowball *ball) {
    omObjData *obj = ball->obj;
    SnowballSummitSnowball *other;
    SnowballSummitRollFx *entry;
    Vec dist;
    f32 d;
    f64 range;
    s32 i;

    snowballSummit_BallPlayerHitCheck(ball);
    for (i = 0; i < 16; i++) {
        if (i == obj->work[0]) {
            continue;
        }
        other = &snowballSummit_Ball[i];
        if (other->state <= 0) {
            continue;
        }
        snowballSummit_FlatVecToPolar(obj->trans.x, obj->trans.z, other->obj->trans.x, other->obj->trans.z, &dist);
        range = ball->size * 37.5 + other->size * 37.5;
        d = dist.x;
        if (d < 0.0f) {
            d = -d;
        }
        if (d < range) {
            if (ball->owner != -1) {
                ball->state = 20;
                if (ball->soundOn == 1 && ball->sound != -1) {
                    HuAudFXStop((s16)ball->sound);
                    ball->soundOn = 0;
                    ball->sound = -1;
                    snowballSummit_RollSoundOn = 0;
                }
                entry = &snowballSummit_RollFx[ball->owner];
                if (entry->soundOn == 1 && entry->sound != -1) {
                    HuAudFXStop((s16)entry->sound);
                    entry->soundOn = 0;
                    entry->sound = -1;
                }
                HuAudFXPlay(0x43F);
            } else if (other->owner == -1) {
                if (ball->size - other->size < 0.2) {
                    ball->state = 20;
                    if (ball->soundOn == 1 && ball->sound != -1) {
                        HuAudFXStop((s16)ball->sound);
                        ball->soundOn = 0;
                        ball->sound = -1;
                        snowballSummit_RollSoundOn = 0;
                    }
                    HuAudFXPlay(0x43F);
                }
            } else {
                ball->state = 20;
                if (ball->soundOn == 1 && ball->sound != -1) {
                    HuAudFXStop((s16)ball->sound);
                    ball->soundOn = 0;
                    ball->sound = -1;
                    snowballSummit_RollSoundOn = 0;
                }
                HuAudFXPlay(0x43F);
            }
        }
    }
}

// Move all snowballs and check their collisions.
void snowballSummit_BallsUpdate(void) {
    SnowballSummitSnowball *ball;
    s32 i;

    for (i = 0; i < 16; i++) {
        ball = &snowballSummit_Ball[i];
        if (ball->state > 0 && ball->falling == 0) {
            if (ball->owner != -1) {
                snowballSummit_BallCarryMove(ball);
            } else {
                snowballSummit_BallRollMove(ball);
            }
        }
    }
    for (i = 0; i < 16; i++) {
        ball = &snowballSummit_Ball[i];
        if (ball->state > 0 && ball->falling == 0) {
            snowballSummit_BallEdgeCheck(ball);
        }
    }
    for (i = 0; i < 16; i++) {
        ball = &snowballSummit_Ball[i];
        if (ball->state > 0 && ball->falling == 0) {
            snowballSummit_BallHitCheck(ball);
        }
    }
    for (i = 0; i < 16; i++) {
        ball = &snowballSummit_Ball[i];
        if (ball->state > 0 && ball->state < 20 && ball->falling == 1) {
            snowballSummit_BallFall(ball);
        }
    }
}

// Show the rolling effect and sound under pushed snowballs.
void snowballSummit_RollFxsUpdate(void) {
    SnowballSummitRollFx *entry;
    SnowballSummitPlayer *player;
    SnowballSummitSnowball *ball;
    s32 i;

    for (i = 0; i < 4; i++) {
        entry = &snowballSummit_RollFx[i];
        if (entry->state == -1) {
            return;
        }
        player = &snowballSummit_Player[i];
        if (player->state == -1 || player->ball == -1 || player->knockStep != 0 || player->speed <= 0.0f) {
            entry->state = 0;
        }
        switch (entry->state) {
            case 0:
                if (entry->soundOn == 1 && entry->sound != -1) {
                    HuAudFXStop((s16)entry->sound);
                    entry->soundOn = 0;
                    entry->sound = -1;
                }
                Hu3DModelAttrChange(entry->obj->model[0], 4, 4);
                if ((player->motion == 3 || player->motion == 4) && player->speed > 0.0f) {
                    entry->state = 1;
                }
                break;
            case 1:
                Hu3DModelAttrChange(entry->obj->model[0], 4, 0);
                if (entry->soundOn != 1 && entry->sound == -1) {
                    entry->sound = HuAudFXPlayPlayerChecked(0x439, player->obj->work[0]);
                    if (entry->sound != -1) {
                        entry->soundOn = 1;
                    }
                }
                if ((player->motion != 3 && player->motion != 4) || player->speed <= 0.0f) {
                    entry->state = 0;
                    if (entry->soundOn == 1 && entry->sound != -1) {
                        HuAudFXStop((s16)entry->sound);
                        entry->soundOn = 0;
                        entry->sound = -1;
                    }
                }
                break;
        }
        if (player->ball != -1) {
            ball = &snowballSummit_Ball[player->ball];
            entry->obj->trans.x = ball->obj->trans.x;
            entry->obj->trans.y = ball->obj->trans.y;
            entry->obj->trans.z = ball->obj->trans.z;
            entry->obj->scale.x = entry->obj->scale.y = entry->obj->scale.z = ball->size;
        } else {
            entry->obj->trans.x = player->pos.x;
            entry->obj->trans.y = player->pos.y + 20.0f;
            entry->obj->trans.z = player->pos.z;
            if (entry->soundOn == 1 && entry->sound != -1) {
                HuAudFXStop((s16)entry->sound);
                entry->soundOn = 0;
                entry->sound = -1;
            }
        }
    }
    Hu3DModelPosSet(entry->obj->model[0], entry->obj->trans.x, entry->obj->trans.y, entry->obj->trans.z);
    if (snowballSummit_State >= 3 && entry->soundOn == 1 && entry->sound != -1) {
        HuAudFXStop((s16)entry->sound);
        entry->soundOn = 0;
        entry->sound = -1;
    }
}

// Run the collisions by state and leave after the last one.
void snowballSummit_StateUpdate(omObjData *obj) {
    snowballSummit_StateAdvance();
    switch (snowballSummit_State) {
        case 0:
        case 4:
            break;
        case 1:
            if (snowballSummit_WindSound == -1) {
                snowballSummit_WindSound = HuAudFXPlay(0x43D);
            }
            break;
        case 2:
        case 3:
            snowballSummit_PlayersCollide();
            snowballSummit_BallsUpdate();
            snowballSummit_RollFxsUpdate();
            break;
        case 5:
            WipeCreateOut(0, 20);
            obj->func = snowballSummit_ExitWait;
            break;
    }
}

// Clear the player values.
void snowballSummit_PlayerInit(void) {
    SnowballSummitPlayer *player;
    s32 i;

    for (i = 0; i < 4; i++) {
        player = &snowballSummit_Player[i];
        player->state = -1;
    }
}

// Clear the flying object values.
void snowballSummit_FlybyInit(void) {
    SnowballSummitFlyby *flyby;
    s32 i;

    for (i = 0; i < 3; i++) {
        flyby = &snowballSummit_Flyby[i];
        flyby->state = -1;
    }
}

// Clear the puff values.
void snowballSummit_PuffInit(void) {
    SnowballSummitPuff *puff;
    s32 i;

    for (i = 0; i < 16; i++) {
        puff = &snowballSummit_Puff[i];
        puff->state = -1;
    }
}

// Clear the snowball values.
void snowballSummit_BallInit(void) {
    SnowballSummitSnowball *ball;
    s32 i;

    for (i = 0; i < 16; i++) {
        ball = &snowballSummit_Ball[i];
        ball->state = -1;
    }
}

// Clear the breaking effect values.
void snowballSummit_BreakInit(void) {
    SnowballSummitBreak *fx;
    s32 i;

    for (i = 0; i < 8; i++) {
        fx = &snowballSummit_Break[i];
        fx->state = -1;
    }
}

// Clear the scooping effect values.
void snowballSummit_ScoopFxInit(void) {
    SnowballSummitScoopFx *slot;
    s32 i;

    for (i = 0; i < 4; i++) {
        slot = &snowballSummit_ScoopFx[i];
        slot->state = -1;
    }
}

// Clear the rolling effect values.
void snowballSummit_RollFxInit(void) {
    SnowballSummitRollFx *slot;
    s32 i;

    for (i = 0; i < 4; i++) {
        slot = &snowballSummit_RollFx[i];
        slot->state = -1;
    }
}

// Clear all values.
void snowballSummit_ValuesInit(void) {
    snowballSummit_State = 0;
    snowballSummit_StateStep = 0;
    snowballSummit_CameraDone = 0;
    snowballSummit_GameOver = 0;
    snowballSummit_Unused248 = -1;
    snowballSummit_Unused1E8 = 0;
    snowballSummit_RollSoundOn = 0;
    snowballSummit_PlayerInit();
    snowballSummit_FlybyInit();
    snowballSummit_BallInit();
    snowballSummit_PuffInit();
    snowballSummit_ScoopFxInit();
    snowballSummit_RollFxInit();
    snowballSummit_BreakInit();
}

// Add all objects.
void snowballSummit_ObjectsAdd(void) {
    snowballSummit_ValuesInit();
    snowballSummit_HudSpriteAdd();
    snowballSummit_BackdropAdd();
    snowballSummit_SceneryAdd();
    snowballSummit_FlybysAdd();
    snowballSummit_StageAdd();
    snowballSummit_PlayersAdd();
    snowballSummit_BallsAdd();
    snowballSummit_PuffsAdd();
    snowballSummit_ScoopFxAdd();
    snowballSummit_RollFxAdd();
    snowballSummit_BreaksAdd();
    snowballSummit_SnowfallAdd();
}

// Create everything, fade in and start the flow.
void snowballSummit_Start(omObjData *obj) {
    snowballSummit_ObjectsAdd();
    WipeCreateIn(0xFF, 16);
    obj->func = snowballSummit_StateUpdate;
    omAddObj(100, 0, 0, -1, snowballSummit_CameraInit);
    omAddObj(900, 0, 0, -1, snowballSummit_MainStart);
}

// Do nothing.
void snowballSummit_ViewUnused(void) {
}

// Set up the two views.
void snowballSummit_ViewCreate(void) {
    omObjData *obj;
    s32 i;

    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 2;
    omSetStatBit(obj, 0xA0);
    omCameraInit(2);
    omCameraViewAddMulti(2);
    for (i = 0; i < 2; i++) {
        ScissorSet(i, snowballSummit_ViewTbl[i].scissor[0], snowballSummit_ViewTbl[i].scissor[1], snowballSummit_ViewTbl[i].scissor[2], snowballSummit_ViewTbl[i].scissor[3]);
        ViewportSet(i, snowballSummit_ViewTbl[i].viewport[0], snowballSummit_ViewTbl[i].viewport[1], snowballSummit_ViewTbl[i].viewport[2], snowballSummit_ViewTbl[i].viewport[3], snowballSummit_ViewTbl[i].viewport[4], snowballSummit_ViewTbl[i].viewport[5]);
        Hu3DCamSetPerspective(i, snowballSummit_ViewTbl[i].fov, 80.0f, 8000.0f);
    }
}

// Set up objects, lights and the two main objects.
void snowballSummit_Setup(void) {
    Hu3DAnimInit(50);
    HmfSprInit(50);
    omInitObjMan(100, 0);
    omSysObjInit();
    snowballSummit_ViewCreate();
    HmfLightMaxSet(2);
    HmfLightColorSet(0, 0x90, 0x90, 0x90);
    HmfLightDirSet(0, -215.0f, 295.0f, 470.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, -215.0f, 295.0f, 470.0f);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    GMesPreload(snowballSummit_PreloadCharFile, 0);
    GMesPreload(snowballSummit_PreloadCharFile, 1);
    omAddObj(1000, 0, 0, -1, snowballSummit_Start);
    omAddObj(1000, 0, 0, -1, snowballSummit_QuitCheck);
}

const s16 snowballSummit_PreloadCharFile[] = { -32160, -32159, -32158, 0, 0, 0, 0, 0 };
