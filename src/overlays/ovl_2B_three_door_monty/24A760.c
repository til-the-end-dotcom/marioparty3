#include "common.h"
#include "threeDoorMonty.h"

void threeDoorMonty_MainInit(omObjData *obj);
void threeDoorMonty_ViewInit(void);
extern s16 D_800EBE28_minigame;
extern s16 D_800EC1B8_minigame;
extern s16 D_800EC280_minigame;
extern const s16 threeDoorMonty_SoundList[];

void threeDoorMonty_TimeDigitInit(omObjData *);

extern s16 threeDoorMonty_WaterAnim[];
extern f32 threeDoorMonty_WaterScroll;
void threeDoorMonty_WaterUpdate(omObjData *obj);

extern s16 threeDoorMonty_OutCount;
extern s16 threeDoorMonty_VoicePlayed[];
extern u16 threeDoorMonty_ElapsedTime;
extern s16 threeDoorMonty_OutPlayers;
extern s16 threeDoorMonty_AllChosen;
extern s32 threeDoorMonty_VoiceDir[];
void threeDoorMonty_PlayerChoose(omObjData *);
void threeDoorMonty_PlayersJudge(void);

#define TDM_WORK(i) ((ThreeDoorMontyRunner *)&threeDoorMonty_SlotTbl[i])
extern f32 threeDoorMonty_RunnerLateStep[];
extern f32 threeDoorMonty_DoorPos[][2];
void threeDoorMonty_MoveStepGet(f32, f32, f32, f32, f32 *, f32 *, f32);
void threeDoorMonty_TurnStepGet(omObjData *, f32 *, f32 *, f32);
f32 threeDoorMonty_AngleApproach(f32, f32, f32);

extern s16 threeDoorMonty_TargetRunner;
extern s16 threeDoorMonty_FadeStep;
extern s16 threeDoorMonty_StepTime;
extern s16 threeDoorMonty_RunnerArrived;
extern s16 threeDoorMonty_RevealState;
extern s8 threeDoorMonty_StepDone;
extern s16 threeDoorMonty_RunnerAlpha;
extern s16 threeDoorMonty_JumpStarted;
extern s16 threeDoorMonty_DoorRunner[3];
extern f32 threeDoorMonty_RunnerStep[];

extern u8 threeDoorMonty_Step;

void threeDoorMonty_ObjectSetup(void);

extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];

void threeDoorMonty_ExitWait(omObjData *obj);

void threeDoorMonty_Leave(omObjData *obj);

extern ThreeDoorMontySlot threeDoorMonty_SlotTbl[50];

void threeDoorMonty_BackInit(omObjData *);

void threeDoorMonty_PictureInit(omObjData *);

void threeDoorMonty_WaterInit(omObjData *);

extern void *threeDoorMonty_FaceData[3];
extern s16 threeDoorMonty_FaceAnim;

extern const char threeDoorMonty_FaceMaterial[];

f32 threeDoorMonty_RandomCalc(s16, f32);

extern HuSprite_Unk84_Struct *threeDoorMonty_BackSprite3[2];
extern s16 threeDoorMonty_BackStripPos[][2];

// Set up the overlay.
void threeDoorMonty_Init(void) {
    threeDoorMonty_ObjectSetup();
}

// Add to an angle and keep it within 0 to 360.
f32 threeDoorMonty_AngleAdd(f32 angle, f32 delta) {
    angle += delta;
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Random number below a limit.
s32 threeDoorMonty_RandomRange(s32 max) {
    return ((u32)((rand8() & 0xFF) * max) >> 8) & 0xFF;
}

// Clear the table of per-object work.
void threeDoorMonty_SlotsInit(void) {
    ThreeDoorMontySlot *work;
    u32 i;

    for (i = 0, work = threeDoorMonty_SlotTbl; i < 50; i++, work++) {
        work->obj = NULL;
        work->digit = 0;
        work->unk_06 = 0;
        work->door = 0;
        work->unk_0A = 0;
        work->unk_0C = 0;
        work->unk_0E = 0;
        work->unk_10 = 0;
        work->unk_12 = 0;
        work->unk_14 = 0;
        work->unk_16 = 0;
        work->scale = 0.0f;
        work->unk_1C = 0;
        work->shadowScale = 0.0f;
        work->floor = 0.0f;
        work->unk_28 = 0;
        work->unk_2C = 0;
        work->unk_30 = 0;
        work->unk_34 = 0;
        work->unk_38 = 0;
        work->unk_3C = 0;
        work->spriteFile = -1;
        work->sprite = -1;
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

// Clear a computer player's controller input.
void threeDoorMonty_ComPadClear(s32 player) {
    D_800CDA7C_main[GwPlayer[player].pad] = 0;
    D_800D5558_main[GwPlayer[player].pad] = 0;
    D_800CBB6E_main[GwPlayer[player].pad] = 0;
    D_800D20A1_main[GwPlayer[player].pad] = 0;
}

// Debug print of a camera zoom and angle.
void threeDoorMonty_CameraZoomPrint(f32 x0, f32 z0, f32 x1, f32 z1) {
    f32 dx;
    f32 dz;
    f32 zoom;
    f32 rot;

    dx = __builtin_fabs(x0 - x1) * 5.0;
    dz = __builtin_fabs(z0 - z1) * 5.0;
    zoom = sqrtf(dx * dx + dz * dz);
    rot = threeDoorMonty_AngleAdd(atan2df(dx, dz), 0.0f);
    osSyncPrintf("Zoom = %f\n", zoom);
    osSyncPrintf("Rot  = %f\n", 360.0f - rot);
}

// Debug control of the cameras with a controller.
void threeDoorMonty_CameraDebug(s32 cameraNo) {
    s16 no = cameraNo;
    s16 i;

    if ((u16)cameraNo >= 4) {
        osSyncPrintf("\n ConNo False! \n");
        return;
    }
    if (D_800CDA7C_main[no] & 0x400) {
        for (i = 0; i < 3; i++) {
            CRotM[i].x = threeDoorMonty_AngleAdd(CRotM[i].x, 1.0f);
        }
    }
    if (D_800CDA7C_main[no] & 0x800) {
        for (i = 0; i < 3; i++) {
            CRotM[i].x = threeDoorMonty_AngleAdd(CRotM[i].x, -1.0f);
        }
    }
    if (D_800CDA7C_main[no] & 0x200) {
        for (i = 0; i < 3; i++) {
            CRotM[i].y = threeDoorMonty_AngleAdd(CRotM[i].y, 1.0f);
        }
    }
    if (D_800CDA7C_main[no] & 0x100) {
        for (i = 0; i < 3; i++) {
            CRotM[i].y = threeDoorMonty_AngleAdd(CRotM[i].y, -1.0f);
        }
    }
    if ((u16)D_800CDA7C_main[no] & 0x8000) {
        for (i = 0; i < 3; i++) {
            CZoomM[i] += 10.0f;
        }
    }
    if (D_800CDA7C_main[no] & 0x4000) {
        for (i = 0; i < 3; i++) {
            CZoomM[i] -= 10.0f;
        }
    }
    if (D_800CDA7C_main[no] & 2) {
        for (i = 0; i < 3; i++) {
            CenterM[i].x -= 10.0f;
        }
    }
    if (D_800CDA7C_main[no] & 1) {
        for (i = 0; i < 3; i++) {
            CenterM[i].x += 10.0f;
        }
    }
    if (D_800CDA7C_main[no] & 8) {
        for (i = 0; i < 3; i++) {
            CenterM[i].y += 10.0f;
        }
    }
    if (D_800CDA7C_main[no] & 4) {
        for (i = 0; i < 3; i++) {
            CenterM[i].y -= 10.0f;
        }
    }
    if (D_800CDA7C_main[no] & 0x2000) {
        osSyncPrintf("\n");
        for (i = 0; i < 3; i++) {
            osSyncPrintf("CameraNo / %d   Zoom / %f\n", i, CZoomM[i]);
            osSyncPrintf("Rot:   X / %f   Y / %f   Z / %f\n", CRotM[i].x, CRotM[i].y, CRotM[i].z);
            osSyncPrintf("Center:   X / %f   Y / %f   Z / %f\n", CenterM[i].x, CenterM[i].y, CenterM[i].z);
        }
    }
}

// Set the main step.
void threeDoorMonty_StepSet(u8 step) {
    threeDoorMonty_Step = step;
}

// Change an object's motion with a blend, if it is not already playing.
void threeDoorMonty_MotionShift(omObjData *obj, s16 motion, s16 start, s16 end, s16 attr, s16 *current) {
    if (*current != motion) {
        Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[motion]].unk02, start, end, attr);
        *current = motion;
    }
}

// Change an object's motion, if it is not already playing.
void threeDoorMonty_MotionSet(omObjData *obj, s16 motion, s16 attr, s16 flag, s16 *current) {
    if (*current != motion) {
        Hu3DMotionCopy(obj->model[0], obj->motion[motion]);
        Hu3DMotionAttrChange(obj->model[0], attr, flag);
        *current = motion;
    }
}

// Get the step that moves from one point towards another.
void threeDoorMonty_MoveStepGet(f32 x0, f32 z0, f32 x1, f32 z1, f32 *outX, f32 *outZ, f32 speed) {
    f32 dx = x1 - x0;
    f32 dz = z1 - z0;
    f32 adx = fabsf(dx);
    f32 adz = fabsf(dz);
    f32 num;
    f32 div;
    f32 len;

    if (adx >= adz) {
        if (dx >= 0.0f) {
            *outX = -speed;
        } else {
            *outX = speed;
        }
        num = dz;
        div = speed;
        len = adx;
        if (div == 0.0f) {
            div = 1.0f;
        }
        div = len / div;
        if (div == 0.0f) {
            div = 1.0f;
        }
        *outZ = -(num / div);
    } else {
        if (dz >= 0.0f) {
            *outZ = -speed;
        } else {
            *outZ = speed;
        }
        dz = adz; // reusing dz here decides which registers speed and adz get
        num = dx;
        div = speed;
        len = dz;
        if (div == 0.0f) {
            div = 1.0f;
        }
        div = len / div;
        if (div == 0.0f) {
            div = 1.0f;
        }
        *outX = -(num / div);
    }
}

// Get the step for moving along a curve, from the facing direction.
void threeDoorMonty_TurnStepGet(omObjData *obj, f32 *x, f32 *z, f32 s) {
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

// Turn an angle towards a target.
f32 threeDoorMonty_AngleApproach(f32 cur, f32 target, f32 step) {
    f32 diff = target - cur;

    if (diff < 0.0f) {
        diff = -diff;
    }
    if (diff < step) {
        return target;
    }

    if (cur < target) {
        if (diff > 180.0f) {
            cur = threeDoorMonty_AngleAdd(cur, -step);
        } else {
            cur = threeDoorMonty_AngleAdd(cur, step);
        }
        return cur;
    }
    if (cur > target) {
        if (diff > 180.0f) {
            cur = threeDoorMonty_AngleAdd(cur, step);
        } else {
            cur = threeDoorMonty_AngleAdd(cur, -step);
        }
        return cur;
    }
    return 0.0f;
}

// Move by the speed, then apply gravity.
f32 threeDoorMonty_FallStep(f32 height, f32 *speed, f32 gravity) {
    f32 oldSpeed;

    oldSpeed = *speed;
    *speed = oldSpeed - gravity;
    return height + oldSpeed;
}

// Show a runner's face in the picture.
void threeDoorMonty_PictureSet(omObjData *obj, u8 index) {
    HmfAnimKill(threeDoorMonty_FaceAnim);
    threeDoorMonty_FaceAnim = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, threeDoorMonty_FaceData[index], 0, threeDoorMonty_FaceMaterial);
}

extern HuSprite_Unk84_Struct *threeDoorMonty_BackSprite1;
extern HuSprite_Unk84_Struct *threeDoorMonty_BackSprite2;

// Draw the lower part of the background picture, from line 49 down.
void threeDoorMonty_BackDraw1(Gfx **gfxp, s32 arg1, s32 arg2) {
    Gfx *gfx;
    s32 i;
    s32 x;
    s32 y;
    s32 row;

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
    gDPLoadTLUT_pal256(gfx++, threeDoorMonty_BackSprite1->unk0C);
    i = 0;
    y = 49;
    row = 0;
    x = 0;
    for (; i < 0xBF; i += 4) {
        i -= row >= 12;
        gDPLoadTextureTile(gfx++, threeDoorMonty_BackSprite1->unk08, G_IM_FMT_CI, G_IM_SIZ_8b, 320, 0, 0, i, 320, i + 4, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 320 << 2, 4 << 2);
        gSPTextureRectangle(gfx++, x << 2, (y + i) << 2, (x + 320) << 2, (y + i + 4) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

extern HuSprite_Unk84_Struct *threeDoorMonty_BackSprite2;

// Draw the top of the background picture.
void threeDoorMonty_BackDraw2(Gfx **gfxp, s32 arg1, s32 arg2) {
    Gfx *gfx;
    s32 i;
    s32 x;
    s32 y;
    s32 row;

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
    gDPLoadTLUT_pal256(gfx++, threeDoorMonty_BackSprite2->unk0C);
    i = 0;
    y = 0;
    row = 0;
    x = 0;
    for (; i < 0x33; i += 4, row++) {
        i -= row >= 12;
        gDPLoadTextureTile(gfx++, threeDoorMonty_BackSprite2->unk08, G_IM_FMT_CI, G_IM_SIZ_8b, 320, 0, 0, i, 320, i + 4, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 320 << 2, 4 << 2);
        gSPTextureRectangle(gfx++, x << 2, (y + i) << 2, (x + 320) << 2, (y + i + 4) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

// Draw two narrow strips over the background.
void threeDoorMonty_BackDraw3(Gfx **gfxp, s32 arg1, s32 arg2) {
    Gfx *gfx;
    s32 i;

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
    for (i = 0; i < 2; i++) {
        gDPLoadTLUT_pal16(gfx++, 0, threeDoorMonty_BackSprite3[i]->unk0C);
        gDPLoadTextureTile_4b(gfx++, threeDoorMonty_BackSprite3[i]->unk08, G_IM_FMT_CI, 8, 0, 0, 0, 8, 32, 0,
                              G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 8 << 2, 32 << 2);
        gSPTextureRectangle(gfx++, threeDoorMonty_BackStripPos[i][0] << 2, threeDoorMonty_BackStripPos[i][1] << 2, (threeDoorMonty_BackStripPos[i][0] + 8) << 2, (threeDoorMonty_BackStripPos[i][1] + 32) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

// Does nothing.
void threeDoorMonty_BackUpdate(void) {
}

void threeDoorMonty_BackDraw1(Gfx **, s32, s32);
void threeDoorMonty_BackDraw2(Gfx **, s32, s32);
void threeDoorMonty_BackDraw3(Gfx **, s32, s32);
extern HuSprite_Unk84_Struct *threeDoorMonty_BackSprite3[2];

// Load the background sprites and model.
void threeDoorMonty_BackInit(omObjData *obj) {
    threeDoorMonty_BackSprite2 = HuSprResGet(espFileLoad(0x4C0004));
    Hu3DModelCameraSet(Hu3DHookFuncCreate(0, threeDoorMonty_BackDraw2, 2), 2);
    threeDoorMonty_BackSprite1 = HuSprResGet(espFileLoad(0x4C0003));
    Hu3DModelCameraSet(Hu3DHookFuncCreate(0, threeDoorMonty_BackDraw1, 2), 1);
    threeDoorMonty_BackSprite3[0] = HuSprResGet(espFileLoad(0x4C0005));
    threeDoorMonty_BackSprite3[1] = HuSprResGet(espFileLoad(0x4C0006));
    Hu3DModelCameraSet(Hu3DHookFuncCreate(0, threeDoorMonty_BackDraw3, 2), 2);
    obj->model[0] = ModelRead3(0x4C000F, 0x289);
    Hu3DModelCameraSet(obj->model[0], 2);
    obj->func = (void (*)(omObjData *))threeDoorMonty_BackUpdate;
}

// Create the background object.
void threeDoorMonty_BackCreate(void) {
    omObjData *obj = omAddObj(50, 5, 10, -1, threeDoorMonty_BackInit);

    obj->work[0] = 0;
    threeDoorMonty_SlotTbl[0].obj = obj;
}

const char threeDoorMonty_FaceMaterial[] = "243_kino_DEF";

typedef struct ThreeDoorScroll {
    /* 0x00 */ char unk00[0x18];
    /* 0x18 */ f32 scroll;
} ThreeDoorScroll;
extern ThreeDoorScroll threeDoorMonty_Water;
extern u8 D_800D6A90_main;
u16 omPauseChk(void);
void Hu3DModelObjTexScrollSet(s16 model, f32 scroll, s32 arg2, u16 arg3, u16 arg4, char *name, s32 arg6);

// Scroll the water.
void threeDoorMonty_WaterUpdate(omObjData *obj) {
    ThreeDoorScroll *scroll = &threeDoorMonty_Water;

    if (omPauseChk() + D_800D6A90_main == 0) {
        threeDoorMonty_WaterScroll += 0.05f;
    }
    Hu3DModelObjTexScrollSet(obj->model[0], scroll->scroll, 0, threeDoorMonty_WaterAnim[0], threeDoorMonty_WaterAnim[1], "dammy-castle_ground1_2", 0);
}

// Load the water model.
void threeDoorMonty_WaterInit(omObjData *obj) {
    obj->model[0] = ModelRead3(0x4C000D, 0x2A9);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    HuTexSizeGet("243_water_DEF", threeDoorMonty_WaterAnim);
    threeDoorMonty_WaterScroll = 0;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelCameraSet(obj->model[0], 1);
    obj->func = threeDoorMonty_WaterUpdate;
}

// Create the water object.
void threeDoorMonty_WaterCreate(void) {
    omObjData *obj = omAddObj(270, 1, 0, -1, threeDoorMonty_WaterInit);

    obj->work[0] = 0;
    threeDoorMonty_SlotTbl[12].obj = obj;
    omSetStatBit(obj, 0xA0);
}

// Walk a runner between the doors during the shuffle.
void threeDoorMonty_RunnerShuffle(omObjData *obj) {
    ThreeDoorMontyRunner *runner;
    ThreeDoorMontyRunner *runnerA;
    ThreeDoorMontyRunner *runnerB;
    omObjData *objA;
    omObjData *objB;
    f32 dz;
    f32 dx;
    f32 tmp;
    s16 i;
    s16 j;
    s16 door;
    s16 next;

    runner = TDM_WORK(obj->work[0] + 5);
    dx = dz = 0.0f;
    switch (runner->state) {
        case 0:
            if (runner->door == -1) {
                door = (u8)(rand8() % 3);
                for (;;) {
                    if (threeDoorMonty_StepTime < 60) {
                        if (door != runner->prevDoor) {
                        exit0:
                            runner->door = door;
                            break;
                        }
                    } else if (threeDoorMonty_DoorRunner[door] == -1) {
                        goto exit0;
                    }
                    next = door + 1;
                    door = next;
                    if (next >= 3) {
                        door = 0;
                    }
                }
            } else {
                runner->prevDoor = runner->door;
                if (obj->trans.z > threeDoorMonty_DoorPos[runner->door][1] + 300.0f) {
                    if (threeDoorMonty_StepTime < 60) {
                        threeDoorMonty_MoveStepGet(threeDoorMonty_DoorPos[runner->door][0], threeDoorMonty_DoorPos[runner->door][1] + 300.0f, obj->trans.x, obj->trans.z, &dx, &dz, threeDoorMonty_RunnerStep[obj->work[0]]);
                    } else {
                        threeDoorMonty_MoveStepGet(threeDoorMonty_DoorPos[runner->door][0], threeDoorMonty_DoorPos[runner->door][1] + 300.0f, obj->trans.x, obj->trans.z, &dx, &dz, threeDoorMonty_RunnerLateStep[obj->work[0]]);
                    }
                    runner->angle = atan2df(threeDoorMonty_DoorPos[runner->door][0] - obj->trans.x, threeDoorMonty_DoorPos[runner->door][1] + 300.0f - obj->trans.z);
                    runner->angle = threeDoorMonty_AngleAdd(runner->angle, 0.0f);
                    obj->rot.y = threeDoorMonty_AngleApproach(obj->rot.y, runner->angle, 15.0f);
                    obj->trans.x += dx;
                    obj->trans.z += dz;
                } else if (obj->trans.z > threeDoorMonty_DoorPos[runner->door][1] - 500.0f) {
                    if (threeDoorMonty_StepTime < 60) {
                        threeDoorMonty_MoveStepGet(threeDoorMonty_DoorPos[runner->door][0], threeDoorMonty_DoorPos[runner->door][1] - 500.0f, obj->trans.x, obj->trans.z, &dx, &dz, threeDoorMonty_RunnerStep[obj->work[0]]);
                    } else {
                        threeDoorMonty_MoveStepGet(threeDoorMonty_DoorPos[runner->door][0], threeDoorMonty_DoorPos[runner->door][1] - 500.0f, obj->trans.x, obj->trans.z, &dx, &dz, threeDoorMonty_RunnerLateStep[obj->work[0]]);
                    }
                    runner->angle = atan2df(threeDoorMonty_DoorPos[runner->door][0] - obj->trans.x, threeDoorMonty_DoorPos[runner->door][1] - 500.0f - obj->trans.z);
                    runner->angle = threeDoorMonty_AngleAdd(runner->angle, 0.0f);
                    obj->rot.y = threeDoorMonty_AngleApproach(obj->rot.y, runner->angle, 15.0f);
                    obj->trans.x += dx;
                    obj->trans.z += dz;
                } else if (threeDoorMonty_StepTime < 60) {
                    if ((u8)(rand8() % 30) == 0) {
                        runner->state = 2;
                    }
                } else {
                    threeDoorMonty_DoorRunner[runner->door] = obj->work[0];
                    runner->state = 5;
                }
            }
            break;
        case 2:
            if (obj->trans.z < threeDoorMonty_DoorPos[runner->door][1] + 260.0f) {
                if (threeDoorMonty_StepTime < 60) {
                    threeDoorMonty_MoveStepGet(threeDoorMonty_DoorPos[runner->door][0], threeDoorMonty_DoorPos[runner->door][1] + 280.0f, obj->trans.x, obj->trans.z, &dx, &dz, threeDoorMonty_RunnerStep[obj->work[0]]);
                } else {
                    threeDoorMonty_MoveStepGet(threeDoorMonty_DoorPos[runner->door][0], threeDoorMonty_DoorPos[runner->door][1] + 280.0f, obj->trans.x, obj->trans.z, &dx, &dz, threeDoorMonty_RunnerLateStep[obj->work[0]]);
                }
                runner->angle = atan2df(threeDoorMonty_DoorPos[runner->door][0] - obj->trans.x, threeDoorMonty_DoorPos[runner->door][1] + 280.0f - obj->trans.z);
                runner->angle = threeDoorMonty_AngleAdd(runner->angle, 0.0f);
                obj->rot.y = threeDoorMonty_AngleApproach(obj->rot.y, runner->angle, 15.0f);
                obj->trans.x += dx;
                obj->trans.z += dz;
                break;
            }
            door = (u8)(rand8() % 3);
            for (;;) {
                if (threeDoorMonty_StepTime < 60) {
                    if (door != runner->prevDoor) {
                    exit1:
                        runner->door = door;
                        break;
                    }
                } else if (threeDoorMonty_DoorRunner[door] == -1) {
                    goto exit1;
                }
                next = door + 1;
                door = next;
                if (next >= 3) {
                    door = 0;
                }
            }
            switch (runner->prevDoor) {
                case 0:
                    if (runner->door == 1) {
                        runner->state = 3;
                        runner->turnSpeed = 4.0f;
                    }
                    if (runner->door == 2) {
                        runner->state = 6;
                        runner->turnSpeed = 4.0f;
                    }
                    runner->turnTime = 0;
                    break;
                case 1:
                    if (runner->door == 0) {
                        runner->state = 3;
                        runner->turnSpeed = -4.0f;
                    }
                    if (runner->door == 2) {
                        runner->state = 3;
                        runner->turnSpeed = 4.0f;
                    }
                    runner->turnTime = 0;
                    break;
                case 2:
                    if (runner->door == 0) {
                        runner->state = 6;
                        runner->turnSpeed = -4.0f;
                    }
                    if (runner->door == 1) {
                        runner->state = 3;
                        runner->turnSpeed = -4.0f;
                    }
                    runner->turnTime = 0;
                    break;
                default:
                    runner->turnTime = 0;
                    break;
            }
            break;
        case 3:
            runner->prevDoor = runner->door;
            threeDoorMonty_TurnStepGet(obj, &dx, &dz, 0.17f);
            obj->trans.x += dx;
            obj->trans.z += dz;
            obj->rot.y = threeDoorMonty_AngleAdd(obj->rot.y, runner->turnSpeed);
            if (++runner->turnTime >= 46) {
                runner->state = 0;
            }
            break;
        case 4:
            if (runner->motion != 0) {
                obj->rot.y = threeDoorMonty_AngleApproach(obj->rot.y, 0.0f, 15.0f);
            }
            if (obj->trans.z < -225.0f) {
                if (threeDoorMonty_StepTime < 60) {
                    dz = threeDoorMonty_RunnerStep[obj->work[0]];
                } else {
                    dz = threeDoorMonty_RunnerLateStep[obj->work[0]];
                }
                obj->trans.z += dz;
                break;
            }
            threeDoorMonty_MotionShift(obj, 0, 0, 3, 2, &runner->motion);
            if (runner->wait >= 5) {
                runner->state = 0;
                runner->wait = 0;
                threeDoorMonty_MotionShift(obj, 1, 0, 3, 2, &runner->motion);
            } else {
                runner->wait++;
            }
            break;
        case 6:
            threeDoorMonty_TurnStepGet(obj, &dx, &dz, 0.25f);
            obj->trans.x += dx;
            obj->trans.z += dz;
            obj->rot.y = threeDoorMonty_AngleAdd(obj->rot.y, runner->turnSpeed);
            if (++runner->turnTime >= 23) {
                runner->state = 0;
            }
            break;
    }
    if (obj->work[0] == 2) {
        for (i = 0; i < 3; i++) {
            runnerA = TDM_WORK(i + 5);
            objA = runnerA->obj;
            for (j = 0; j < 3; j++) {
                runnerB = TDM_WORK(j + 5);
                objB = runnerB->obj;
                if (objB->work[0] != objA->work[0] && objB->trans.x + 50.0f > objA->trans.x - 50.0f && objB->trans.x - 50.0f < objA->trans.x + 50.0f && objB->trans.z + 50.0f > objA->trans.z - 50.0f && objB->trans.z - 50.0f < objA->trans.z + 50.0f) {
                    if (objA->trans.z < threeDoorMonty_DoorPos[0][1] - 350.0f && objB->trans.z < threeDoorMonty_DoorPos[0][1] - 350.0f) {
                        if (rand8() & 1) {
                            tmp = objB->trans.z;
                            objB->trans.z = objA->trans.z;
                            objA->trans.z = tmp;
                        }
                        if (objA->trans.z < objB->trans.z) {
                            runnerA->state = 0;
                            runnerB->state = 2;
                        } else {
                            runnerA->state = 2;
                            runnerB->state = 0;
                        }
                    } else if (objB->trans.z < objA->trans.z) {
                        runnerA->state = 4;
                        runnerA->door = -1;
                    } else if (objB->trans.z == objA->trans.z) {
                        if (objB->work[0] > objA->work[0]) {
                            runnerA->state = 4;
                            runnerA->door = -1;
                        } else if (runnerA->state != 3) {
                            runnerA->state = 0;
                            runnerA->door = runnerA->prevDoor;
                        }
                    } else if (objB->trans.z > objA->trans.z) {
                        if (runnerA->state != 3) {
                            runnerA->state = 0;
                            runnerA->door = runnerA->prevDoor;
                        }
                    }
                }
            }
        }
    }
}

// Run a runner through the steps of the game.
void threeDoorMonty_RunnerUpdate(omObjData *obj) {
    ThreeDoorMontyRunner *runner;
    ThreeDoorMontyDoor *doors[3];
    ThreeDoorMontyRunner *other;
    omObjData *otherObj;
    s16 i;
    s16 waiting;

    runner = TDM_WORK(obj->work[0] + 5);
    for (i = 0; i < 3; i++) {
        doors[i] = (ThreeDoorMontyDoor *)TDM_WORK(i + 9);
    }
    switch (threeDoorMonty_Step) {
        case 1:
            waiting = 0;
            if (threeDoorMonty_StepTime >= 15) {
                for (i = 0; i < 3; i++) {
                    if (doors[i]->state != 5 && doors[i]->state != 6) {
                        doors[i]->state = 5;
                    }
                }
            }
            for (i = 0; i < 3; i++) {
                if (doors[i]->open != 1) {
                    waiting = 1;
                }
            }
            if (waiting == 0) {
                if (obj->trans.z < -450.0f) {
                    threeDoorMonty_MotionShift(obj, 1, 0, 3, 2, &runner->motion);
                    obj->trans.z += threeDoorMonty_RunnerStep[obj->work[0]];
                }
                for (i = 0; i < 3; i++) {
                    other = TDM_WORK(i + 5);
                    otherObj = other->obj;
                    if (otherObj->trans.z < -450.0f) {
                        waiting = 1;
                    } else {
                        threeDoorMonty_MotionShift(otherObj, 0, 0, 3, 2, &other->motion);
                    }
                }
                if (waiting == 0) {
                    threeDoorMonty_StepDone = 1;
                }
            }
            break;
        case 3:
            threeDoorMonty_RunnerShuffle(obj);
            threeDoorMonty_MotionShift(obj, 1, 0, 3, 2, &runner->motion);
            waiting = 0;
            if (obj->work[0] == 2) {
                if (obj->trans.z < -350.0f) {
                    threeDoorMonty_FadeStep = 2;
                }
                switch (threeDoorMonty_FadeStep) {
                    case 0:
                        if ((u8)(rand8() % 10) == 0) {
                            threeDoorMonty_FadeStep = 1;
                        }
                        break;
                    case 1:
                        threeDoorMonty_RunnerAlpha -= 10;
                        if (threeDoorMonty_RunnerAlpha <= 0) {
                            threeDoorMonty_RunnerAlpha = 0;
                            if ((u8)(rand8() % 50) == 0) {
                                threeDoorMonty_FadeStep = 2;
                            }
                        }
                        break;
                    case 2:
                        threeDoorMonty_RunnerAlpha += 10;
                        if (threeDoorMonty_RunnerAlpha >= 255) {
                            threeDoorMonty_FadeStep = 0;
                            threeDoorMonty_RunnerAlpha = 255;
                        }
                        break;
                }
                waiting = 0;
                Hu3DModelTPLvlSet(obj->model[0], threeDoorMonty_RunnerAlpha);
                Hu3DModelTPLvlSet(obj->model[1], threeDoorMonty_RunnerAlpha);
            }
            for (i = 0; i < 3; i++) {
                other = TDM_WORK(i + 5);
                if (other->state != 5) {
                    waiting = 1;
                }
            }
            if (waiting == 0) {
                threeDoorMonty_RunnerAlpha = 255;
                Hu3DModelTPLvlSet(obj->model[0], threeDoorMonty_RunnerAlpha);
                Hu3DModelTPLvlSet(obj->model[1], threeDoorMonty_RunnerAlpha);
                for (i = 0; i < 3; i++) {
                    if ((u16)doors[i]->state >= 2) {
                        doors[i]->state = 0;
                    }
                    threeDoorMonty_StepDone = 3;
                }
            }
            break;
        case 4:
            runner->state = 0;
            break;
        case 7:
            threeDoorMonty_RunnerArrived = 0;
            break;
        case 8:
        case 10:
        case 11:
        case 12:
        case 13:
            for (i = 0; i < 3; i++) {
                threeDoorMonty_DoorRunner[i] = -1;
            }
            for (i = 0; i < 3; i++) {
                if (doors[i]->state != 5 && doors[i]->state != 6) {
                    doors[i]->state = 5;
                }
            }
            obj->rot.y = 0.0f;
            if (obj->work[0] == threeDoorMonty_TargetRunner) {
                switch (runner->state) {
                    case 0:
                        if (doors[runner->door]->open == 1) {
                            if (obj->trans.z > -600.0f && threeDoorMonty_RevealState == 0) {
                                threeDoorMonty_RevealState = 1;
                            }
                            if (obj->trans.z < -450.0f) {
                                threeDoorMonty_MotionShift(obj, 1, 0, 3, 2, &runner->motion);
                                obj->trans.z += threeDoorMonty_RunnerStep[obj->work[0]];
                            } else {
                                Hu3DMotionSpeedSet(obj->model[0], 0.5f);
                                runner->riseSpeed = 20.0f;
                                runner->state = 1;
                            }
                        }
                        break;
                    case 1:
                        obj->trans.y = threeDoorMonty_FallStep(obj->trans.y, &runner->riseSpeed, 2.0f);
                        if (obj->trans.y < runner->floor) {
                            obj->trans.y = runner->floor;
                        }
                        if (obj->trans.y <= runner->floor) {
                            Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                            threeDoorMonty_MotionShift(obj, 0, 0, 3, 2, &runner->motion);
                            runner->state = 2;
                        }
                        break;
                    case 2:
                        threeDoorMonty_RunnerArrived = 1;
                        if ((threeDoorMonty_Step == 10 || threeDoorMonty_Step == 11 || threeDoorMonty_Step == 12 || threeDoorMonty_Step == 13) && threeDoorMonty_JumpStarted == 1) {
                            if (obj->trans.y <= runner->floor) {
                                threeDoorMonty_MotionShift(obj, 1, 0, 3, 2, &runner->motion);
                                Hu3DMotionSpeedSet(obj->model[0], 0.5f);
                                runner->riseSpeed = 20.0f;
                            }
                            obj->trans.y = threeDoorMonty_FallStep(obj->trans.y, &runner->riseSpeed, 2.0f);
                            if (obj->trans.y < runner->floor) {
                                obj->trans.y = runner->floor;
                            }
                        }
                        break;
                }
            } else if (TDM_WORK(threeDoorMonty_TargetRunner + 5)->state == 2) {
                switch (runner->state) {
                    case 0:
                        if (doors[runner->door]->open == 1) {
                            if (obj->trans.z < -450.0f) {
                                threeDoorMonty_MotionShift(obj, 1, 0, 3, 2, &runner->motion);
                                obj->trans.z += threeDoorMonty_RunnerStep[obj->work[0]];
                            } else {
                                threeDoorMonty_MotionShift(obj, 0, 0, 3, 2, &runner->motion);
                                runner->state = 1;
                            }
                        }
                        break;
                    case 1:
                        runner->state = 2;
                        break;
                    case 2:
                        if (threeDoorMonty_Step == 10 || threeDoorMonty_Step == 11 || threeDoorMonty_Step == 12 || threeDoorMonty_Step == 13) {
                            if (obj->trans.y <= runner->floor) {
                                threeDoorMonty_MotionShift(obj, 1, 0, 3, 2, &runner->motion);
                                Hu3DMotionSpeedSet(obj->model[0], 0.5f);
                                runner->riseSpeed = 20.0f;
                            }
                            obj->trans.y = threeDoorMonty_FallStep(obj->trans.y, &runner->riseSpeed, 2.0f);
                            if (obj->trans.y < runner->floor) {
                                obj->trans.y = runner->floor;
                            }
                            threeDoorMonty_JumpStarted = 1;
                        }
                        break;
                }
            }
            if (threeDoorMonty_Step == 8) {
                waiting = 0;
                if (obj->work[0] == 2) {
                    for (i = 0; i < 3; i++) {
                        other = TDM_WORK(i + 5);
                        if (other->state != 2) {
                            waiting = 1;
                        }
                    }
                    if (waiting == 0) {
                        for (i = 0; i < 3; i++) {
                            other = TDM_WORK(i + 5);
                            other->state = 0;
                            other->door = -1;
                        }
                        threeDoorMonty_StepDone = 8;
                    }
                }
            }
            break;
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    if (runner->riseSpeed > 0.0f) {
        runner->shadowScale -= 0.02f;
    } else if (runner->riseSpeed < 0.0f) {
        runner->shadowScale += 0.02f;
    }
    if (runner->shadowScale < 0.1f) {
        runner->shadowScale = 0.1f;
    } else if (runner->shadowScale > 1.0f) {
        runner->shadowScale = 1.0f;
    }
    Hu3DModelScaleSet(obj->model[1], runner->shadowScale, obj->scale.y, runner->shadowScale);
}

void HuMtxTransF(f32 (*)[4], f32, f32, f32);
extern ThreeDoorMontySlot threeDoorMonty_Runner[];
extern s32 threeDoorMonty_RunnerMotionFile[][2];

// Load one runner and its shadow.
void threeDoorMonty_RunnerInit(omObjData *obj) {
    ThreeDoorMontySlot *runner = &threeDoorMonty_Runner[obj->work[0]];

    switch (obj->work[0]) {
        case 0:
            obj->model[0] = ModelRead3(0xA0000, 0x2A9);
            MotionRead(obj, 0, threeDoorMonty_RunnerMotionFile[obj->work[0]][0] | 0xA0000);
            MotionRead(obj, 1, threeDoorMonty_RunnerMotionFile[obj->work[0]][1] | 0xA0000);
            obj->trans.x = threeDoorMonty_DoorPos[obj->work[0]][0];
            runner->floor = obj->trans.y = 10.0f;
            obj->trans.z = threeDoorMonty_DoorPos[obj->work[0]][1] - 300.0f;
            obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
            obj->scale.z = obj->scale.y = obj->scale.x = 1.0f;
            break;
        case 1:
            obj->model[0] = ModelRead3(0xA008E, 0x2A9);
            MotionRead(obj, 0, threeDoorMonty_RunnerMotionFile[obj->work[0]][0] | 0xA0000);
            MotionRead(obj, 1, threeDoorMonty_RunnerMotionFile[obj->work[0]][1] | 0xA0000);
            obj->trans.x = threeDoorMonty_DoorPos[obj->work[0]][0];
            runner->floor = obj->trans.y = 30.0f;
            obj->trans.z = threeDoorMonty_DoorPos[obj->work[0]][1] - 300.0f;
            obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
            obj->scale.z = obj->scale.y = obj->scale.x = 1.0f;
            break;
        case 2:
            obj->model[0] = ModelRead3(0xA00C4, 0x2A9);
            MotionRead(obj, 0, threeDoorMonty_RunnerMotionFile[obj->work[0]][0] | 0xA0000);
            MotionRead(obj, 1, threeDoorMonty_RunnerMotionFile[obj->work[0]][1] | 0xA0000);
            obj->trans.x = threeDoorMonty_DoorPos[obj->work[0]][0];
            runner->floor = obj->trans.y = 0.0f;
            obj->trans.z = threeDoorMonty_DoorPos[obj->work[0]][1] - 300.0f;
            obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
            obj->scale.z = obj->scale.y = obj->scale.x = 0.52f;
            threeDoorMonty_RunnerAlpha = 255;
            Hu3DModelColorChangeInit(obj->model[0]);
            Hu3DModelTPLvlSet(obj->model[0], threeDoorMonty_RunnerAlpha);
            break;
    }
    obj->model[1] = ModelRead(0, 0xC9);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 15.0f, 0.0f);
    if (obj->work[0] == 2) {
        Hu3DModelColorChangeInit(obj->model[1]);
        Hu3DModelTPLvlSet(obj->model[1], threeDoorMonty_RunnerAlpha);
    } else {
        Hu3DModelRemakeStatic(obj->model[1]);
        Hu3DModelDynamicFree(obj->model[1]);
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    runner->shadowScale = 1.0f;
    Hu3DModelScaleSet(obj->model[1], runner->shadowScale, obj->scale.y, runner->shadowScale);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    Hu3DMotionTimeSet(obj->model[0], 0.0f);
    runner->door = -1;
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[1], 2);
    obj->func = threeDoorMonty_RunnerUpdate;
}

extern ThreeDoorMontySlot threeDoorMonty_Runner[];
void threeDoorMonty_RunnerInit(omObjData *obj);

// Create the three runner objects.
void threeDoorMonty_RunnersCreate(void) {
    s16 i;
    ThreeDoorMontySlot *runner;
    omObjData *obj;

    for (i = 0; i < 3; i++) {
        runner = &threeDoorMonty_Runner[i];
        obj = omAddObj(150, 5, 10, -1, threeDoorMonty_RunnerInit);
        obj->work[0] = i;
        runner->obj = obj;
    }
}

extern ThreeDoorMontyDoor threeDoorMonty_Door[];
extern s16 threeDoorMonty_DoorSoundCount;

// Open the picture to show the runner to find, then close it.
void threeDoorMonty_PictureUpdate(omObjData *obj) {
    ThreeDoorMontyDoor *doors[3];
    ThreeDoorMontySlot *picture = &threeDoorMonty_SlotTbl[8];
    s16 closed;
    s16 i;

    for (i = 0; i < 3; i++) {
        doors[i] = &threeDoorMonty_Door[i];
    }
    switch (threeDoorMonty_Step) {
        case 1:
        case 2:
        case 3:
            break;
        case 4:
            closed = 0;
            for (i = 0; i < 3; i++) {
                if (doors[i]->open != 1) {
                    closed = 1;
                }
            }
            if (closed == 0) {
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                picture->scale += 0.1f;
                if (picture->scale > 1.0f) {
                    picture->scale = 1.0f;
                    threeDoorMonty_TargetRunner = (u8)(rand8() % 3);
                    threeDoorMonty_PictureSet(obj, threeDoorMonty_TargetRunner);
                    threeDoorMonty_StepDone = 4;
                    HuAudFXPlay(0x453);
                    threeDoorMonty_DoorSoundCount = 0;
                }
            }
            break;
        case 5:
            Hu3DMotionSpeedSet(obj->model[0], 1.0f);
            if (HmfModelData[obj->model[0]].unk40 >= 60.0f && threeDoorMonty_DoorSoundCount == 0) {
                HuAudFXPlay(0x453);
                threeDoorMonty_DoorSoundCount = 1;
            }
            if (HmfModelData[obj->model[0]].unk40 >= 120.0f && threeDoorMonty_DoorSoundCount == 1) {
                HuAudFXPlay(0x453);
                threeDoorMonty_DoorSoundCount = 2;
            }
            if (HmfModelData[obj->model[0]].unk40 >= 180.0f && threeDoorMonty_DoorSoundCount == 2) {
                switch (threeDoorMonty_TargetRunner) {
                    case 0:
                        HuAudFXPlay(0x455);
                        break;
                    case 1:
                        HuAudFXPlay(0x457);
                        break;
                    case 2:
                        HuAudFXPlay(0x456);
                        break;
                }
                threeDoorMonty_DoorSoundCount = 3;
            }
            if (HmfModelData[obj->model[0]].unk40 >= D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02) {
                threeDoorMonty_StepDone = 5;
            }
            break;
        case 8:
        case 10:
        case 11:
        case 13:
            if (picture->scale > 0.1f) {
                picture->scale -= 0.1f;
            } else {
                picture->scale = 0.1f;
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionSpeedSet(obj->model[0], 0.0f);
            }
            break;
    }
    obj->scale.x = obj->scale.y = picture->scale;
}

extern volatile f32 threeDoorMonty_PictureScale;
void threeDoorMonty_PictureUpdate(omObjData *);

// Load the picture model and the faces.
void threeDoorMonty_PictureInit(omObjData *obj) {
    obj->model[0] = ModelRead3(0x4C000E, 0x2A9);
    threeDoorMonty_FaceData[0] = DataRead(0x4C0000);
    threeDoorMonty_FaceData[1] = DataRead(0x4C0001);
    threeDoorMonty_FaceData[2] = DataRead(0x4C0002);
    threeDoorMonty_FaceAnim = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, threeDoorMonty_FaceData[0], 0, threeDoorMonty_FaceMaterial);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    Hu3DMotionTimeSet(obj->model[0], 0.0f);
    Hu3DMotionSpeedSet(obj->model[0], 0.0f);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 450.0f;
    obj->trans.z = 0.0f;
    threeDoorMonty_PictureScale = 0.1f;
    obj->scale.x = 0.1f;
    obj->scale.y = threeDoorMonty_PictureScale;
    obj->scale.z = 1.0f;
    Hu3DModelCameraSet(obj->model[0], 2);
    obj->func = threeDoorMonty_PictureUpdate;
}

// Create the picture object.
void threeDoorMonty_PictureCreate(void) {
    omObjData *obj = omAddObj(200, 5, 10, -1, threeDoorMonty_PictureInit);

    obj->work[0] = 0;
    threeDoorMonty_SlotTbl[8].obj = obj;
}

extern ThreeDoorMontyDoor threeDoorMonty_Door[];

// Slide a door open or shut.
void threeDoorMonty_DoorUpdate(omObjData *obj) {
    ThreeDoorMontyDoor *door = &threeDoorMonty_Door[obj->work[0]];

    switch (door->state) {
        case 0:
            door->state = 1;
            HuAudFXPlay(0x452);
            break;
        case 1:
            if (obj->trans.y > 0.0f) {
                obj->trans.y -= 15.0f;
            }
            if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
                door->open = 0;
            }
            break;
        case 5:
            door->state = 6;
            HuAudFXPlay(0x451);
            break;
        case 6:
            if (obj->trans.y < 185.0f) {
                obj->trans.y += 10.0f;
            }
            if (obj->trans.y > 185.0f) {
                obj->trans.y = 185.0f;
                door->open = 1;
            }
            break;
    }
}

void threeDoorMonty_DoorInit(omObjData *);

// Load one door.
void threeDoorMonty_DoorInit(omObjData *obj) {
    ThreeDoorMontyDoor *door = &threeDoorMonty_Door[obj->work[0]];

    switch (obj->work[0]) {
        case 0:
            obj->model[0] = ModelRead3(0x4C000C, 0x2B9);
            break;
        case 1:
            obj->model[0] = ModelRead3(0x4C000B, 0x2B9);
            break;
        case 2:
            obj->model[0] = ModelRead3(0x4C000A, 0x2B9);
            break;
    }
    obj->trans.x = threeDoorMonty_DoorPos[obj->work[0]][0];
    obj->trans.y = 0.0f;
    obj->trans.z = threeDoorMonty_DoorPos[obj->work[0]][1];
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    obj->scale.x = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.z = 1.0f;
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelCameraSet(obj->model[0], 2);
    door->state = 1;
    obj->func = threeDoorMonty_DoorUpdate;
}

void threeDoorMonty_DoorInit(omObjData *obj);

// Create the three door objects.
void threeDoorMonty_DoorsCreate(void) {
    s16 i;
    ThreeDoorMontySlot *door;
    omObjData *obj;

    for (i = 0; i < 3; i++) {
        door = &threeDoorMonty_Door[i];
        obj = omAddObj(250, 5, 10, -1, threeDoorMonty_DoorInit);
        obj->work[0] = i;
        door->obj = obj;
    }
}

// Random number combined with a value in one of several ways.
f32 threeDoorMonty_RandomCalc(s16 type, f32 arg) {
    f32 result = 0.0f;

    switch (type) {
        case 1:
            result = rand8() + arg;
            break;
        case 2:
            result = rand8() - arg;
            break;
        case 3:
            result = rand8() * arg;
            break;
        case 4:
            result = rand8() / (s16)arg;
            break;
        case 5:
            result = rand8() % (s16)arg;
            break;
        case 6:
            if (rand8() % (s16)arg == 0) {
                result = 1.0f;
            }
            break;
        case 0:
        default:
            result = rand8();
            break;
    }
    return result;
}

// Computer player: maybe press a door button, by difficulty.
void threeDoorMonty_ComButtonSet(omObjData *obj) {
    s16 action = 0;
    s16 press = 0;
    s16 door = 0;
    s16 i;

    for (i = 0; i < 3; i++) {
        if (threeDoorMonty_DoorRunner[i] == threeDoorMonty_TargetRunner) {
            door = i;
        }
    }
    switch (GwPlayer[obj->work[0]].cpu_difficulty) {
        case 0:
            press = threeDoorMonty_RandomCalc(6, 50.0f);
            action = threeDoorMonty_RandomCalc(5, 10.0f);
            break;
        case 1:
            press = threeDoorMonty_RandomCalc(6, 30.0f);
            action = threeDoorMonty_RandomCalc(5, 15.0f);
            break;
        case 2:
            press = threeDoorMonty_RandomCalc(6, 15.0f);
            action = threeDoorMonty_RandomCalc(5, 20.0f);
            break;
        case 3:
            press = threeDoorMonty_RandomCalc(6, 10.0f);
            action = threeDoorMonty_RandomCalc(5, 25.0f);
            break;
    }
    if ((s16)threeDoorMonty_ElapsedTime >= 4957) {
        press = 1;
    }
    if (press != 0) {
        switch (action) {
            case 0:
                D_800D5558_main[obj->work[3]] |= 0x2000;
                break;
            case 1:
                D_800D5558_main[obj->work[3]] |= 0x4000;
                break;
            case 2:
                D_800D5558_main[obj->work[3]] |= 0x8000;
                break;
            default:
                if (door == 0) {
                    D_800D5558_main[obj->work[3]] |= 0x2000;
                } else if (door == 1) {
                    D_800D5558_main[obj->work[3]] |= 0x4000;
                } else if (door == 2) {
                    D_800D5558_main[obj->work[3]] |= 0x8000;
                }
                break;
        }
    }
}

extern ThreeDoorMontyPlayer threeDoorMonty_Player[];

// Take a player's door choice.
void threeDoorMonty_PlayerChoose(omObjData *obj) {
    ThreeDoorMontyPlayer *player = &threeDoorMonty_Player[obj->work[0]];

    if (player->playing == 0) {
        return;
    }
    if (GwPlayer[obj->work[0]].stat & 1) {
        threeDoorMonty_ComPadClear(obj->work[0]);
        if ((s16)threeDoorMonty_ElapsedTime >= 165) {
            threeDoorMonty_ComButtonSet(obj);
        }
    }
    if (player->door == -1) {
        if (D_800D5558_main[obj->work[3]] & 0x8000) {
            player->time = (s16)threeDoorMonty_ElapsedTime >= 34 ? threeDoorMonty_ElapsedTime - (u8)(rand8() % 3) * 10 : threeDoorMonty_ElapsedTime;
            threeDoorMonty_MotionShift(obj, 4, 0, 3, 0, &player->motion);
            Hu3DModelAttrChange(obj->model[2], 4, 0);
            Hu3DModelAttrChange(obj->model[3], 4, 4);
            Hu3DModelAttrChange(obj->model[4], 4, 4);
            player->door = 2;
        }
        if (D_800D5558_main[obj->work[3]] & 0x4000) {
            player->time = (s16)threeDoorMonty_ElapsedTime >= 34 ? threeDoorMonty_ElapsedTime - (u8)(rand8() % 3) * 10 : threeDoorMonty_ElapsedTime;
            threeDoorMonty_MotionShift(obj, 4, 0, 3, 0, &player->motion);
            Hu3DModelAttrChange(obj->model[2], 4, 4);
            Hu3DModelAttrChange(obj->model[3], 4, 0);
            Hu3DModelAttrChange(obj->model[4], 4, 4);
            player->door = 1;
        }
        if (D_800D5558_main[obj->work[3]] & 0x2000) {
            player->time = (s16)threeDoorMonty_ElapsedTime >= 34 ? threeDoorMonty_ElapsedTime - (u8)(rand8() % 3) * 10 : threeDoorMonty_ElapsedTime;
            threeDoorMonty_MotionShift(obj, 4, 0, 3, 0, &player->motion);
            Hu3DModelAttrChange(obj->model[2], 4, 4);
            Hu3DModelAttrChange(obj->model[3], 4, 4);
            Hu3DModelAttrChange(obj->model[4], 4, 0);
            player->door = 0;
        }
    }
}

extern s16 threeDoorMonty_NextScore;

// Put out the players who lose this round and give places.
void threeDoorMonty_PlayersJudge(void) {
    ThreeDoorMontyPlayer *player[4];
    omObjData *playerObj[4];
    f32 best;
    s16 out;
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        player[i] = &threeDoorMonty_Player[i];
        playerObj[i] = player[i]->obj;
    }
    out = 0;
    for (i = 0; i < 4; i++) {
        if (player[i]->playing == 1 && player[i]->door == -1) {
            player[i]->score = threeDoorMonty_NextScore;
            player[i]->playing = 0;
            player[i]->outKind = 1;
            threeDoorMonty_OutCount++;
            out = 1;
        }
        if (player[i]->playing == 1 && threeDoorMonty_DoorRunner[player[i]->door] != threeDoorMonty_TargetRunner) {
            player[i]->score = threeDoorMonty_NextScore;
            player[i]->playing = 0;
            player[i]->outKind = 2;
            threeDoorMonty_OutCount++;
            out = 1;
        }
    }
    if (out == 1) {
        threeDoorMonty_NextScore--;
    }
    if (threeDoorMonty_OutCount < 3) {
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 4; i++) {
                if (player[i]->playing == 1) {
                    best = -100.0f;
                }
            }
            for (i = 0; i < 4; i++) {
                if (player[i]->playing == 1 && best <= (s16)(player[i]->time / 10)) {
                    best = (s16)(player[i]->time / 10);
                }
            }
            for (i = 0; i < 4; i++) {
                if (player[i]->playing == 1 && (s16)(player[i]->time / 10) == best) {
                    player[i]->score = threeDoorMonty_NextScore;
                    player[i]->playing = 0;
                    player[i]->outKind = 3;
                    threeDoorMonty_OutCount++;
                }
            }
            threeDoorMonty_NextScore--;
        }
        for (i = 0; i < 4; i++) {
            if (player[i]->outKind == 3 && (s16)(player[i]->time / 10) == best) {
                player[i]->playing = 1;
                player[i]->outKind = 0;
                threeDoorMonty_OutCount--;
            }
        }
    }
}

// Run a player through the steps of the game.
void threeDoorMonty_PlayerUpdate(omObjData *obj) {
    ThreeDoorMontyPlayer *player;
    ThreeDoorMontyPlayer *other;
    s16 i;
    s16 waiting;

    player = (ThreeDoorMontyPlayer *)TDM_WORK(obj->work[0] + 1);
    switch (threeDoorMonty_Step) {
        case 1:
            break;
        case 3:
            if (obj->rot.y >= 0.0f && obj->rot.y < 180.0f) {
                obj->rot.y = threeDoorMonty_AngleAdd(obj->rot.y, 9.0f);
                threeDoorMonty_MotionShift(obj, 1, 0, 3, 2, &player->motion);
            } else {
                obj->rot.y = 180.0f;
                threeDoorMonty_MotionShift(obj, 2, 0, 3, 2, &player->motion);
            }
            break;
        case 4:
        case 5:
            if (obj->rot.y > 0.0f && obj->rot.y < 270.0f) {
                obj->rot.y = threeDoorMonty_AngleAdd(obj->rot.y, -9.0f);
                threeDoorMonty_MotionShift(obj, 1, 0, 3, 2, &player->motion);
            } else {
                obj->rot.y = 0.0f;
                threeDoorMonty_MotionShift(obj, 3, 0, 20, 2, &player->motion);
            }
            player->door = -1;
            break;
        case 6:
            if (threeDoorMonty_ElapsedTime > 32 && threeDoorMonty_ElapsedTime < 4958) {
                threeDoorMonty_PlayerChoose(obj);
            }
            if (obj->work[0] == 3) {
                waiting = 0;
                for (i = 0; i < 4; i++) {
                    other = (ThreeDoorMontyPlayer *)TDM_WORK(i + 1);
                    if (other->playing == 1 && other->door == -1) {
                        waiting = 1;
                    }
                }
                if (waiting == 0) {
                    threeDoorMonty_AllChosen = 1;
                }
            }
            break;
        case 7:
            if (obj->work[0] == 3) {
                threeDoorMonty_PlayersJudge();
                threeDoorMonty_StepDone = 7;
                threeDoorMonty_OutPlayers = 0;
                for (i = 0; i < 4; i++) {
                    other = (ThreeDoorMontyPlayer *)TDM_WORK(i + 1);
                    if (other->outKind == 1 || other->outKind == 2 || other->outKind == 3) {
                        threeDoorMonty_OutPlayers++;
                    }
                }
                if (threeDoorMonty_OutPlayers >= 4) {
                    for (i = 0; i < 4; i++) {
                        other = (ThreeDoorMontyPlayer *)TDM_WORK(i + 1);
                        other->score = 99;
                    }
                }
            }
            break;
        case 8:
        case 9:
            if (threeDoorMonty_OutCount >= 3) {
                break;
            }
            if (player->playing == 0) {
                switch (player->outKind) {
                    case 1:
                    case 2:
                        if (threeDoorMonty_RevealState >= 2) {
                            for (i = 0; i < 3; i++) {
                                Hu3DModelAttrChange(obj->model[i + 2], 4, 4);
                            }
                            threeDoorMonty_MotionSet(obj, 6, 2, 0, &player->motion);
                            if (threeDoorMonty_VoicePlayed[obj->work[0]] == 0) {
                                CharFXPlayPlayer(0x286, obj->work[0]);
                                threeDoorMonty_VoicePlayed[obj->work[0]] = 1;
                            }
                            if (player->motion == 6 && D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 <= HmfModelData[obj->model[0]].unk40) {
                                player->outKind = 10;
                            }
                        }
                        break;
                    case 3:
                        if (threeDoorMonty_RevealState >= 2) {
                            for (i = 0; i < 3; i++) {
                                Hu3DModelAttrChange(obj->model[i + 2], 4, 4);
                            }
                            threeDoorMonty_MotionSet(obj, 6, 2, 0, &player->motion);
                            if (threeDoorMonty_VoicePlayed[obj->work[0]] == 0) {
                                CharFXPlayPlayer(0x286, obj->work[0]);
                                threeDoorMonty_VoicePlayed[obj->work[0]] = 1;
                            }
                            if (player->motion == 6 && D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 <= HmfModelData[obj->model[0]].unk40) {
                                player->outKind = 10;
                            }
                        }
                        break;
                    case 10:
                        threeDoorMonty_MotionShift(obj, 1, 0, 30, 2, &player->motion);
                        if (obj->trans.z < 500.0f) {
                            obj->trans.z += 10.0f;
                            obj->trans.y -= 3.0f;
                        } else {
                            obj->trans.z = 500.0f;
                            player->outKind = 50;
                        }
                        break;
                    case 50:
                        break;
                }
            }
            if (threeDoorMonty_Step == 9 && obj->work[0] == 3) {
                waiting = 0;
                for (i = 0; i < 4; i++) {
                    other = (ThreeDoorMontyPlayer *)TDM_WORK(i + 1);
                    if (other->playing == 0 && other->outKind != 50) {
                        waiting = 1;
                    }
                }
                if (waiting == 0) {
                    threeDoorMonty_StepDone = 9;
                }
            }
            break;
        case 12:
            if (player->playing != 0) {
                if (threeDoorMonty_RevealState >= 2) {
                    for (i = 0; i < 3; i++) {
                        Hu3DModelAttrChange(obj->model[i + 2], 4, 4);
                    }
                    threeDoorMonty_MotionShift(obj, 5, 0, 30, 0, &player->motion);
                    if (threeDoorMonty_VoicePlayed[obj->work[0]] == 0) {
                        CharVoicePlay((threeDoorMonty_VoiceDir[GwPlayer[obj->work[0]].chr] << 16) | 0x2F);
                        threeDoorMonty_VoicePlayed[obj->work[0]] = 1;
                    }
                }
            }
            if (player->playing == 0) {
                switch (player->outKind) {
                    case 1:
                    case 2:
                        if (threeDoorMonty_RevealState >= 2) {
                            for (i = 0; i < 3; i++) {
                                Hu3DModelAttrChange(obj->model[i + 2], 4, 4);
                            }
                            threeDoorMonty_MotionSet(obj, 6, 2, 0, &player->motion);
                            if (threeDoorMonty_OutCount >= 4 && threeDoorMonty_VoicePlayed[obj->work[0]] == 0) {
                                threeDoorMonty_VoicePlayed[obj->work[0]] = 1;
                            }
                            goto check;
                        }
                        break;
                    case 3:
                        if (threeDoorMonty_RevealState >= 2) {
                            for (i = 0; i < 3; i++) {
                                Hu3DModelAttrChange(obj->model[i + 2], 4, 4);
                            }
                            threeDoorMonty_MotionSet(obj, 6, 2, 0, &player->motion);
                            if (threeDoorMonty_OutCount >= 4 && threeDoorMonty_VoicePlayed[obj->work[0]] == 0) {
                                CharVoicePlay((threeDoorMonty_VoiceDir[GwPlayer[obj->work[0]].chr] << 16) | 0x36);
                                threeDoorMonty_VoicePlayed[obj->work[0]] = 1;
                            }
                        check:
                            if (player->motion == 6 && D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 <= HmfModelData[obj->model[0]].unk40) {
                                player->outKind = 10;
                            }
                        }
                        break;
                    case 10:
                        break;
                    case 50:
                        break;
                }
            }
            break;
    }
    if (GwPlayer[obj->work[0]].chr != 5) {
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    } else {
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z - 20.0f);
    }
}

void Hu3DModelHookSet(s16, s16, char *);
extern s32 D_800A178C_main[][6];
extern s32 threeDoorMonty_SignModelFile[];

// Load one player's character, shadow and signs.
void threeDoorMonty_PlayerInit(omObjData *obj) {
    ThreeDoorMontyPlayer *player = &threeDoorMonty_Player[obj->work[0]];
    s8 chr = GwPlayer[obj->work[0]].chr;
    s16 i;

    obj->model[0] = ModelRead3(D_800A178C_main[chr][0] | D_800A178C_main[chr][3], 0x2A9);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 108));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 102));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 138));
    MotionRead(obj, 5, HuCharDataIdGet(chr, 47));
    MotionRead(obj, 6, HuCharDataIdGet(chr, 54));
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    player->motion = 0;
    obj->model[1] = ModelRead(0, 0x14C9);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    switch (obj->work[1]) {
        case 0:
            obj->trans.x = -325.0f;
            break;
        case 1:
            obj->trans.x = -110.0f;
            break;
        case 2:
            obj->trans.x = 110.0f;
            break;
        case 3:
            obj->trans.x = 325.0f;
            break;
    }
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    if (chr != 5) {
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    } else {
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z + 30.0f);
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    obj->rot.x = 0.0f;
    obj->rot.y = 180.0f;
    obj->rot.z = 0.0f;
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    for (i = 0; i < 3; i++) {
        obj->model[i + 2] = ModelRead3(threeDoorMonty_SignModelFile[i] | 0x4C0000, 0xA9);
        Hu3DModelHookSet(obj->model[i + 2], obj->model[0], "item_hook");
        Hu3DModelAttrChange(obj->model[i + 2], 0x4000, 0x4000);
        if (i == 0) {
            Hu3DModelAttrChange(obj->model[2], 4, 0);
        } else {
            Hu3DModelAttrChange(obj->model[i + 2], 4, 4);
        }
    }
    Hu3DModelCameraSet(obj->model[0], 4);
    Hu3DModelCameraSet(obj->model[1], 4);
    Hu3DModelCameraSet(obj->model[2], 4);
    Hu3DModelCameraSet(obj->model[3], 4);
    Hu3DModelCameraSet(obj->model[4], 4);
    player->playing = 1;
    obj->func = threeDoorMonty_PlayerUpdate;
}

extern ThreeDoorMontyPlayer threeDoorMonty_Player[];
void threeDoorMonty_PlayerInit(omObjData *);

// Create the four players in a random order.
void threeDoorMonty_PlayersCreate(void) {
    s16 order[4];
    omObjData *obj;
    ThreeDoorMontyPlayer *entry;
    s32 player;
    s16 i;
    s16 j;
    s16 spot;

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
        entry = &threeDoorMonty_Player[i];
        obj = omAddObj(100, 10, 60, -1, threeDoorMonty_PlayerInit);
        obj->work[0] = (u16)player;
        obj->work[3] = GwPlayer[(u16)player].pad;
        entry->obj = obj;
        spot = rand8() % (4 - i);
        obj->work[1] = order[spot];
        order[spot] = -1;
        for (j = 1; j < 4 - i; j++) {
            if (order[j - 1] == -1) {
                order[j - 1] = order[j];
                order[j] = -1;
            }
        }
    }
}

void espImageSet(u16, s16);
extern s16 threeDoorMonty_DrumSound;
extern s16 threeDoorMonty_DrumState;

// Spin a time digit, then stop it on the player's time.
void threeDoorMonty_TimeDigitUpdate(omObjData *obj) {
    ThreeDoorMontyPlayer *player[4];
    omObjData *playerObj[4];
    ThreeDoorMontySlot *digit;
    s16 count;
    s16 state;
    s32 no;
    s32 col;
    u8 i;

    no = obj->work[0] * 4;
    col = obj->work[1] + 13;
    digit = &threeDoorMonty_SlotTbl[no + col];
    for (i = 0; i < 4; i++) {
        player[i] = &threeDoorMonty_Player[i];
        playerObj[i] = player[i]->obj;
    }
    switch (threeDoorMonty_Step) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            espDispOff(digit->sprite);
            break;
        case 7:
            espDispOff(digit->sprite);
            if (obj->work[1] != 1) {
                digit->digit = (u8)(rand8() % 10);
            }
            threeDoorMonty_DrumState = 0;
            break;
        case 8:
        case 10:
        case 11:
        case 13:
            count = 0;
            for (i = 0; i < 4; i++) {
                if (player[i]->outKind == 0 || player[i]->outKind == 3) {
                    count++;
                }
            }
            if (count >= 2) {
                state = player[obj->work[0]]->outKind;
                if ((state == 0 || state == 3) && threeDoorMonty_RevealState > 0) {
                    espDispOn(digit->sprite);
                    if (threeDoorMonty_DrumState == 0) {
                        threeDoorMonty_DrumSound = HuAudFXPlay(0x454);
                        threeDoorMonty_DrumState = 1;
                    }
                    if (obj->work[1] == 1) {
                        digit->digit = 11;
                        espImageSet(digit->sprite, digit->digit);
                    } else {
                        digit->digit++;
                        if (digit->digit >= 10) {
                            digit->digit = 0;
                        }
                        switch (obj->work[1]) {
                            case 0:
                                if (threeDoorMonty_StepTime < 50) {
                                    digit->digit = player[obj->work[0]]->time / 1000;
                                }
                                espImageSet(digit->sprite, digit->digit);
                                break;
                            case 2:
                                if (threeDoorMonty_StepTime < 40) {
                                    digit->digit = player[obj->work[0]]->time / 100 % 10;
                                }
                                espImageSet(digit->sprite, digit->digit);
                                break;
                            case 3:
                                if (threeDoorMonty_StepTime < 30) {
                                    digit->digit = player[obj->work[0]]->time / 10 % 10;
                                    if (threeDoorMonty_DrumState == 1) {
                                        HuAudFXStop(threeDoorMonty_DrumSound);
                                        threeDoorMonty_DrumState = 2;
                                    }
                                    if (threeDoorMonty_RevealState == 1) {
                                        threeDoorMonty_RevealState = 2;
                                    }
                                }
                                espImageSet(digit->sprite, digit->digit);
                                break;
                            default:
                                espImageSet(digit->sprite, digit->digit);
                                break;
                        }
                    }
                }
            } else if (threeDoorMonty_RevealState == 1) {
                threeDoorMonty_RevealState = 2;
            }
            break;
    }
}

typedef struct ThreeDoorMontyMarkPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} ThreeDoorMontyMarkPos; // sizeof 0x04

typedef struct ThreeDoorMontyMarkRow {
    /* 0x00 */ ThreeDoorMontyMarkPos pos[4];
} ThreeDoorMontyMarkRow; // sizeof 0x10

void espImageSet(u16, s16);
extern ThreeDoorMontyMarkRow threeDoorMonty_DigitPos[];
void threeDoorMonty_TimeDigitUpdate(omObjData *);

// Create one time digit sprite.
void threeDoorMonty_TimeDigitInit(omObjData *obj) {
    s32 slot = obj->work[0] * 4;
    s32 column = obj->work[1] + 13;
    ThreeDoorMontySlot *digit;
    ThreeDoorMontyMarkPos *pos;
    ThreeDoorMontyMarkRow *row;
    s32 spot;
    ThreeDoorMontyPlayer *players[4];
    omObjData *objs[4];
    u8 i;

    slot += column;
    digit = &threeDoorMonty_SlotTbl[slot];
    for (i = 0; i < 4; i++) {
        players[i] = &threeDoorMonty_Player[i];
        objs[i] = players[i]->obj;
    }
    digit->spriteFile = espFileLoad(0x31);
    digit->sprite = InitEspriteSlot(digit->spriteFile, 0, 0);
    if (obj->work[1] == 1) {
        digit->digit = 11;
        espImageSet(digit->sprite, digit->digit);
    } else {
        digit->digit = (u8)rand8() % 10;
        espImageSet(digit->sprite, digit->digit);
    }
    spot = (s16)objs[obj->work[0]]->work[1];
    row = threeDoorMonty_DigitPos;
    pos = row[spot].pos;
    espPosSet(digit->sprite, pos[obj->work[1]].y, 0x8C);
    espDispOff(digit->sprite);
    obj->func = threeDoorMonty_TimeDigitUpdate;
}

// Create the four time digits of each player.
void threeDoorMonty_TimeDigitsCreate(void) {
    u8 i;
    u8 j;
    omObjData *obj;
    omObjData **slot;
    s32 k;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            k = j + 13;
            slot = &threeDoorMonty_SlotTbl[i * 4 + k].obj;
            obj = omAddObj(300, 1, 10, -1, threeDoorMonty_TimeDigitInit);
            obj->work[0] = i;
            obj->work[1] = j;
            *slot = obj;
        }
    }
}

// Turn the scores into places and store them.
void threeDoorMonty_ResultSet(void) {
    ThreeDoorMontyPlayer *player[4];
    omObjData *obj[4];
    s16 score[4];
    s16 rank[4];
    s16 i;

    for (i = 0; i < 4; i++) {
        score[i] = 4;
        rank[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        player[i] = &threeDoorMonty_Player[i];
        obj[i] = player[i]->obj;
        if (score[0] > player[i]->score) {
            score[0] = player[i]->score;
        }
    }
    for (i = 0; i < 4; i++) {
        if (score[0] < player[i]->score && score[1] > player[i]->score) {
            score[1] = player[i]->score;
        }
    }
    for (i = 0; i < 4; i++) {
        if (score[1] < player[i]->score && score[2] > player[i]->score) {
            score[2] = player[i]->score;
        }
    }
    for (i = 0; i < 4; i++) {
        if (score[2] < player[i]->score && score[3] > player[i]->score) {
            score[3] = player[i]->score;
        }
    }
    for (i = 0; i < 4; i++) {
        if (score[0] == player[i]->score) {
            rank[i] = 0;
        }
        if (score[1] == player[i]->score) {
            rank[i] = 1;
        }
        if (score[2] == player[i]->score) {
            rank[i] = 2;
        }
        if (score[3] == player[i]->score) {
            rank[i] = 3;
        }
    }
    for (i = 0; i < 4; i++) {
        if (player[i]->score == 99) {
            rank[i] = 3;
        }
    }
    for (i = 0; i < 4; i++) {
        GwPlayer[obj[i]->work[0]].bonusCoin = rank[i];
    }
}

extern s32 threeDoorMonty_CameraSet;

// Set the three cameras, once.
void threeDoorMonty_CameraDataInit(void) {
    u32 i;

    if (threeDoorMonty_CameraSet == 0) {
        threeDoorMonty_CameraSet = 1;
        for (i = 0; i < 2; i++) {
            CZoomM[i] = 1641.4171f;
            CRotM[i].x = 322.53763f;
            CRotM[i].y = 0.0f;
            CRotM[i].z = 0.0f;
            CenterM[i].x = 0.0f;
            CenterM[i].y = 150.0f;
            CenterM[i].z = -290.0f;
        }
        CZoomM[2] = 1641.4171f;
        CRotM[2].x = 342.44815f;
        CRotM[2].y = 0.0f;
        CRotM[2].z = 0.0f;
        CenterM[2].x = 0.0f;
        CenterM[2].y = 240.0f;
        CenterM[2].z = -220.0f;
    }
}

// Free the data and leave the overlay.
void threeDoorMonty_Leave(omObjData *obj) {
    s16 i;

    for (i = 0; i < 3; i++) {
        DataClose(threeDoorMonty_FaceData[i]);
    }
    HmfAnimKill(threeDoorMonty_FaceAnim);
    osViBlack(0);
    omOvlReturnEx(1);
}

// Leave once the screen has faded out.
void threeDoorMonty_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = threeDoorMonty_Leave;
    }
}

// Leave early when asked to.
void threeDoorMonty_QuitCheck(omObjData *obj) {
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 20);
        obj->func = threeDoorMonty_ExitWait;
        HuAudSeqFadeOut(30);
        HuAudFXFadeOutAll(30);
    }
}

void threeDoorMonty_ResultSet(void);
extern s16 threeDoorMonty_FinishTime;

// Run the main step.
void threeDoorMonty_MainUpdate(omObjData *obj) {
    switch (threeDoorMonty_Step) {
        case 0:
            threeDoorMonty_StepSet(1);
            break;
        case 1:
            if ((u8)threeDoorMonty_StepDone == 1) {
                threeDoorMonty_StepSet(2);
                threeDoorMonty_StepTime = 0;
            } else if (++threeDoorMonty_StepTime > 50) {
                threeDoorMonty_StepTime = 50;
            }
            break;
        case 2:
            if (threeDoorMonty_StepTime == 0) {
                GMesCreate(7);
                threeDoorMonty_StepTime++;
            } else if (threeDoorMonty_StepTime > 62) {
                HuAudSeqPlay(0x31);
            } else {
                threeDoorMonty_StepTime++;
            }
            if (GMesStatGet() == 0) {
                threeDoorMonty_StepSet(3);
                threeDoorMonty_StepTime = 0;
            }
            break;
        case 3:
            if ((u8)threeDoorMonty_StepDone == 3) {
                threeDoorMonty_StepSet(4);
                threeDoorMonty_RevealState = 0;
                D_800D6A58_main = 1;
            } else {
                threeDoorMonty_StepTime++;
            }
            break;
        case 4:
            if ((u8)threeDoorMonty_StepDone == 4) {
                threeDoorMonty_StepSet(5);
                threeDoorMonty_StepTime = 0;
            }
            break;
        case 5:
            if ((u8)threeDoorMonty_StepDone == 5) {
                threeDoorMonty_StepSet(6);
                threeDoorMonty_StepTime = 151;
                GMesCreate(0x1A, 5, 160, 28);
            }
            break;
        case 6:
            if (threeDoorMonty_StepTime <= 0 || threeDoorMonty_AllChosen == 1) {
                threeDoorMonty_ElapsedTime = 0;
                threeDoorMonty_AllChosen = 0;
                GMesTimerEnd();
                threeDoorMonty_StepSet(7);
                D_800D6A58_main = 0;
            } else {
                threeDoorMonty_StepTime--;
                threeDoorMonty_ElapsedTime += 33;
                if ((s16)threeDoorMonty_ElapsedTime % 1000 == 990) {
                    threeDoorMonty_ElapsedTime += 10;
                }
            }
            GMesTimerValueSet((threeDoorMonty_StepTime + 29) / 30);
            break;
        case 7:
            if ((u8)threeDoorMonty_StepDone == 7) {
                threeDoorMonty_StepSet(10);
                threeDoorMonty_StepTime = 150;
                if (threeDoorMonty_OutCount == 4) {
                    threeDoorMonty_StepSet(11);
                }
            }
            break;
        case 10:
            if (threeDoorMonty_RevealState == 2) {
                GMesCreate(0x12);
                HuAudSeqFadeOut(120);
                threeDoorMonty_RevealState = 3;
            }
            if (threeDoorMonty_RevealState == 3 && GMesStatGet() == 0) {
                if (threeDoorMonty_FinishTime >= 0) {
                    threeDoorMonty_StepTime = 99;
                    threeDoorMonty_StepSet(12);
                }
                threeDoorMonty_FinishTime++;
            }
            if (threeDoorMonty_StepTime > 0) {
                threeDoorMonty_StepTime--;
            } else {
                threeDoorMonty_StepTime = 0;
            }
            break;
        case 11:
            if (threeDoorMonty_RevealState == 2) {
                GMesCreate(0x12);
                HuAudSeqFadeOut(120);
                threeDoorMonty_RevealState = 3;
            }
            if (threeDoorMonty_RevealState == 3 && GMesStatGet() == 0) {
                if (threeDoorMonty_FinishTime >= 0) {
                    threeDoorMonty_StepTime = 144;
                    threeDoorMonty_StepSet(12);
                }
                threeDoorMonty_FinishTime++;
            }
            break;
        case 12:
            if (threeDoorMonty_OutCount == 4) {
                if (threeDoorMonty_StepTime == 144) {
                    HuAudSeqPlay(0x6C);
                }
            } else {
                if (threeDoorMonty_StepTime == 98) {
                    HuAudSeqPlay(0x65);
                }
            }
            if (threeDoorMonty_StepTime > 0) {
                threeDoorMonty_StepTime--;
            } else {
                threeDoorMonty_StepTime = 0;
                threeDoorMonty_StepSet(13);
            }
            break;
        case 13:
            if (threeDoorMonty_StepTime == 0) {
                threeDoorMonty_ResultSet();
                WipeCreateOut(0, 20);
                obj->func = threeDoorMonty_ExitWait;
                threeDoorMonty_StepTime++;
            }
            break;
    }
}

extern s16 threeDoorMonty_DrumState;

// Create every object and reset the game.
void threeDoorMonty_MainInit(omObjData *obj) {
    s16 i;

    WipeCreateIn(0xFF, 16);
    threeDoorMonty_BackCreate();
    threeDoorMonty_RunnersCreate();
    threeDoorMonty_PictureCreate();
    threeDoorMonty_DoorsCreate();
    threeDoorMonty_PlayersCreate();
    threeDoorMonty_WaterCreate();
    threeDoorMonty_TimeDigitsCreate();
    threeDoorMonty_CameraDataInit();
    threeDoorMonty_StepTime = 0;
    threeDoorMonty_Step = 0;
    threeDoorMonty_StepDone = 0;
    threeDoorMonty_ElapsedTime = 0;
    threeDoorMonty_RunnerArrived = 0;
    threeDoorMonty_TargetRunner = -1;
    threeDoorMonty_NextScore = 3;
    threeDoorMonty_RevealState = 0;
    threeDoorMonty_OutCount = 0;
    threeDoorMonty_FadeStep = 0;
    threeDoorMonty_RunnerAlpha = 0;
    for (i = 0; i < 3; i++) {
        threeDoorMonty_DoorRunner[i] = -1;
    }
    threeDoorMonty_JumpStarted = 0;
    threeDoorMonty_AllChosen = 0;
    for (i = 0; i < 4; i++) {
        threeDoorMonty_VoicePlayed[i] = 0;
    }
    threeDoorMonty_OutPlayers = 0;
    threeDoorMonty_DrumState = 0;
    threeDoorMonty_DoorSoundCount = 0;
    threeDoorMonty_FinishTime = -15;
    obj->func = threeDoorMonty_MainUpdate;
}

// Does nothing.
void threeDoorMonty_Stub(void) {
}

typedef struct CamViewDef {
    /* 0x00 */ f32 scissor[4];
    /* 0x10 */ f32 viewport[6];
    /* 0x28 */ f32 fov;
} CamViewDef; // sizeof 0x2C
extern CamViewDef threeDoorMonty_ViewTbl[];
// Set up the three views and cameras.
void threeDoorMonty_ViewInit(void) {
    omObjData *obj;
    s32 i;

    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 3;
    omSetStatBit(obj, 0xA0);
    omCameraInit(3);
    omCameraViewAddMulti(3);
    for (i = 0; i < 3; i++) {
        ScissorSet(i, threeDoorMonty_ViewTbl[i].scissor[0], threeDoorMonty_ViewTbl[i].scissor[1], threeDoorMonty_ViewTbl[i].scissor[2], threeDoorMonty_ViewTbl[i].scissor[3]);
        ViewportSet(i, threeDoorMonty_ViewTbl[i].viewport[0], threeDoorMonty_ViewTbl[i].viewport[1], threeDoorMonty_ViewTbl[i].viewport[2], threeDoorMonty_ViewTbl[i].viewport[3], threeDoorMonty_ViewTbl[i].viewport[4], threeDoorMonty_ViewTbl[i].viewport[5]);
        Hu3DCamSetPerspective(i, threeDoorMonty_ViewTbl[i].fov, 80.0f, 8000.0f);
    }
}

// Set up objects, views, lights and sounds.
void threeDoorMonty_ObjectSetup(void) {
    Hu3DAnimInit(0x32);
    HmfSprInit(0x32);
    omInitObjMan(0x3C, 0);
    omSysObjInit();
    threeDoorMonty_ViewInit();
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
    GMesPreload(threeDoorMonty_SoundList, 0);
    GMesPreload(threeDoorMonty_SoundList, 1);
    omAddObj(0x3E8, 0, 0, -1, threeDoorMonty_MainInit);
    omAddObj(0x3E8, 0, 0, -1, threeDoorMonty_QuitCheck);
    threeDoorMonty_SlotsInit();
}

const s16 threeDoorMonty_SoundList[] = { -32160, -32159, -32158, 0 };
