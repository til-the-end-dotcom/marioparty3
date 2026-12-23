#include "common.h"
#include "winnersWheel.h"

extern s32 winnersWheel_Camera;
extern s16 winnersWheel_CameraNo;
extern omObjData *winnersWheel_SwitchObj;
extern omObjData *winnersWheel_WheelObj;
extern omObjData *winnersWheel_PrizeObj;

void winnersWheel_FlipProc(void);

void winnersWheel_PulseProc(void);

void winnersWheel_IntroProc(void);

void winnersWheel_CelebrateProc(void);

void winnersWheel_BlinkProc(void);

void winnersWheel_ZoomProc(void);

void winnersWheel_PrizeFlyProc(void);

void winnersWheel_BowserJumpProc(void);

typedef struct WwPressWork {
    /* 0x00 */ u32 flags;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ s32 pressKind;
} WwPressWork;

extern s16 winnersWheel_PrizeSparkleSprite;

typedef struct WwLightsWork {
    /* 0x00 */ s32 flags;
    /* 0x04 */ f32 rotY[18];
    /* 0x4C */ f32 rawRot[18];
    /* 0x94 */ f32 speed;
    /* 0x98 */ f32 target;
    /* 0x9C */ s32 laps;
    /* 0xA0 */ s32 pressKind;
} WwLightsWork; // sizeof 0xA4
extern omObjData *winnersWheel_LightsObj;
extern s16 winnersWheel_SpinSound;

extern u8 winnersWheel_Phase;

extern omObjData *winnersWheel_PiranhaObjs[2];

void winnersWheel_WheelSpinStart(void);
void winnersWheel_WheelSpinStop(void);
void winnersWheel_LightStart(void);
void winnersWheel_LightStop(s32);

void winnersWheel_SwitchUpdate(omObjData *);

extern s32 winnersWheel_LitSlot;
extern omObjData *winnersWheel_ItemsObj;

void CharVoicePlay(s32);
extern s32 winnersWheel_PlayerNo;
extern s16 winnersWheel_ChrFaceHappy;
extern s16 winnersWheel_ChrFaceIds[];
extern s32 winnersWheel_ChrModelDirs[];
extern omObjData *winnersWheel_CharaObj;

typedef struct WwShadowView {
    char pad0[4];
    f32 x;
    f32 y;
    f32 z;
    f32 shadowScale;
} WwShadowView;

typedef struct WwPrizeView {
    s32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 angle;
    f32 rotX;
} WwPrizeView;

void winnersWheel_BackdropCreate(void);
void winnersWheel_SwitchCreate(void);
void winnersWheel_WheelCreate(void);
void winnersWheel_CharaCreate(void);
void winnersWheel_ItemsCreate(void);
void winnersWheel_PiranhasCreate(void);
void winnersWheel_LightsCreate(void);
void winnersWheel_ShadesCreate(void);
void winnersWheel_BowserCreate(void);
void winnersWheel_CameraInit(void);
void winnersWheel_GameMain(omObjData *);
void Hu3DGridHitListInit(void *, s32);
void MgFlowInit(void *);
extern u8 D_800EBEB0_minigame[];
extern s32 D_800EBE24_minigame;
// MgFlowData: byte 0 state, byte 1 type of start and finish messages, byte 6 result type.
extern u8 winnersWheel_FlowData[];
extern s16 winnersWheel_Unused;

typedef struct WwBowserWork {
    /* 0x00 */ s32 flags;
    /* 0x04 */ Vec pos;
    /* 0x10 */ char unk10[4];
    /* 0x14 */ s32 shadowScale;
} WwBowserWork; // sizeof 0x18
extern omObjData *winnersWheel_BowserObj;
void winnersWheel_BowserUpdate(omObjData *);

extern s16 winnersWheel_SlowSound;

// flags: 1 floating, 2 sparkling
typedef struct WwPrizeWork {
    /* 0x00 */ u32 flags;
    /* 0x04 */ Vec pos;
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 rotX;
} WwPrizeWork;
extern s16 winnersWheel_RumblePad;

// flags: 1 turning, 2 speeding up, 4 braking
typedef struct WwWheelWork {
    /* 0x00 */ s32 flags;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 scale;
    /* 0x0C */ f32 rotX;
    /* 0x10 */ f32 angle;
} WwWheelWork; // sizeof 0x14
void winnersWheel_WheelUpdate(omObjData *);

void HuMtxRotXYZF(f32 *, f32, f32, f32);

extern D_800CCF58_main_Struct *D_800CCF58_main;
// flags: 1 pressing, 2 coming back up, 4 sinking, 8 rising
typedef struct WwSwitchWork {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 pressKind;
} WwSwitchWork;
void winnersWheel_SwitchRelease(void);
void winnersWheel_SwitchSink(void);

typedef struct WwItemWork {
    /* 0x00 */ f32 x[6];
    /* 0x18 */ f32 y[6];
    /* 0x30 */ f32 z[6];
    /* 0x48 */ f32 rotX[6];
    /* 0x60 */ f32 angle[6];
    /* 0x78 */ f32 scale[6];
    /* 0x90 */ f32 flipY;
    /* 0x94 */ f32 flipZ;
} WwItemWork;

extern s32 winnersWheel_LitSlot2;
typedef struct WwShadeWork {
    /* 0x00 */ s32 flags;
    /* 0x04 */ f32 unused04[6];
    /* 0x1C */ f32 unused1C[6];
    /* 0x34 */ f32 rotX[6];
    /* 0x4C */ f32 angle[6];
} WwShadeWork;

void winnersWheel_PiranhaUpdate(void);
typedef struct WwPiranhaWork {
    /* 0x00 */ s32 unused00;
    /* 0x04 */ s32 index;
} WwPiranhaWork;

// flags: 1 pressing the switch, 2 returning to idle
typedef struct WwCharaWork {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 unused04;
    /* 0x08 */ s32 pressKind;
    /* 0x0C */ f32 scale;
    /* 0x10 */ Vec pos;
} WwCharaWork;

void winnersWheel_LightsUpdate(omObjData *);

// Set up the managers, camera and every object.
void winnersWheel_OvlEntry(void) {
    omInitObjMan(30, 10);
    Hu3DAnimInit(16);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 64);
    HmfSprInit(64);
    winnersWheel_CameraInit();
    omSysObjInit();
    Hu3DBGColorSet(0, 0, 0);
    MgFlowInit(winnersWheel_FlowData);
    WipeCreateIn(0xFF, 16);
    winnersWheel_BackdropCreate();
    winnersWheel_SwitchCreate();
    winnersWheel_WheelCreate();
    winnersWheel_CharaCreate();
    winnersWheel_ItemsCreate();
    winnersWheel_PiranhasCreate();
    winnersWheel_LightsCreate();
    winnersWheel_ShadesCreate();
    winnersWheel_BowserCreate();
    winnersWheel_Unused = 0;
    CZoom = 1800.0f;
    D_800EBE24_minigame = 0;
    winnersWheel_Phase = WHEEL_PHASE_NONE;
    omAddObj(80, 0, 0, -1, winnersWheel_GameMain);
    HuAudSeqPlay(0x44);
}

typedef struct WheelSprSlot {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s16 unk04;
    /* 0x06 */ char unk06[0x1E];
} WheelSprSlot;
typedef struct WheelSprArg {
    s32 unk00;
    f32 unk04;
    f32 unk08;
} WheelSprArg;
extern WheelSprSlot *D_800CD1DC_main;
void HuScrollBgCreate(s32, s16, void *, f32, WheelSprArg *, Vec *);
void HuScrollBgDraw();

// Put the background picture in the scene.
void winnersWheel_BackdropCreate(void) {
    WheelSprArg arg;
    Vec pos;
    s16 slot;

    slot = InitEspriteSlot(espFileLoad(0x5C0006), 0, 1);
    espDispOff(slot);
    arg.unk00 = 0;
    arg.unk04 = 200.0f;
    arg.unk08 = 2625.0f;
    pos.x = -0.9f;
    pos.y = -21.9f;
    pos.z = -253.6f;
    HuScrollBgCreate(100, D_800CD1DC_main[slot].unk04, HuScrollBgDraw, 11.1f, &arg, &pos);
}

// Create the switch in front of the player.
void winnersWheel_SwitchCreate(void) {
    omObjData *obj;
    s32 *work;

    obj = winnersWheel_SwitchObj = omAddObj(10, 1, 0, -1, winnersWheel_SwitchUpdate);
    obj->data = work = HuMemAllocTag(8, 0x7918);
    obj->model[0] = ModelRead3(0x5C0000, 0x699);
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    omSetTra(obj, -175.0f, -400.0f, 400.0f);
    obj->func = winnersWheel_SwitchUpdate;
    work[0] = 0;
    work[1] = 0;
}

// Press, release, sink and raise the switch.
void winnersWheel_SwitchUpdate(omObjData *obj) {
    WwSwitchWork *work = obj->data;

    if (work->flags & 1) {
        if (D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 <= HmfModelData[obj->model[0]].unk40) {
            work->flags &= ~1;
            winnersWheel_SwitchRelease();
        }
    }
    if (work->flags & 2) {
        if (HmfModelData[obj->model[0]].unk40 <= 0.0f) {
            work->flags &= ~2;
            if (work->pressKind != 0) {
                winnersWheel_SwitchSink();
            }
        }
    }
    if (work->flags & 4) {
        obj->trans.y -= 2.0f;
        if (obj->trans.y <= -400.0f) {
            work->flags &= ~4;
            Hu3DModelAttrChange(obj->model[0], 4, 4);
        }
    }
    if (work->flags & 8) {
        obj->trans.y += 4.0f;
        if (obj->trans.y >= -350.0f && obj->trans.y < -346.0f) {
            HuAudFXPlay(0x4CA);
        }
        if (obj->trans.y >= -200.0f) {
            obj->trans.y = -200.0f;
            work->flags &= ~8;
        }
    }
}

// Press the switch to start (0) or stop (1, 2) the roulette.
void winnersWheel_SwitchPress(s32 press) {
    s32 *work = winnersWheel_SwitchObj->data;

    Hu3DMotionAttrChange(winnersWheel_SwitchObj->model[0], 4, 0);
    Hu3DMotionAttrChange(winnersWheel_SwitchObj->model[0], 1, 0);
    work[0] |= 1;
    work[1] = press;
    if (press == 0) {
        winnersWheel_WheelSpinStart();
        winnersWheel_LightStart();
    } else {
        winnersWheel_WheelSpinStop();
        winnersWheel_LightStop(press);
    }
}

// Let the switch come back up.
void winnersWheel_SwitchRelease(void) {
    WwPressWork *work = winnersWheel_SwitchObj->data;

    Hu3DMotionAttrChange(winnersWheel_SwitchObj->model[0], 4, 4);
    work->flags |= 2;
}

// Lower the switch out of sight.
void winnersWheel_SwitchSink(void) {
    WwPressWork *work = winnersWheel_SwitchObj->data;

    work->flags |= 4;
    HuAudFXPlay(0x4CA);
}

// Raise the switch.
void winnersWheel_SwitchRise(void) {
    s32 *flags = winnersWheel_SwitchObj->data;

    *flags |= 8;
}

// Leave once the screen is dark.
void winnersWheel_OvlExit(void) {
    if (WipeStatGet() == 0) {
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

void HuAudFXStopAll(void);
u16 MgFlowTimeGet(void);
u8 MgFlowUpdate(omObjData *);
void winnersWheel_CharaPress(s32);
void winnersWheel_CharaSulk(void);
void winnersWheel_TimerProc(void);
void winnersWheel_PrizeCreate(void);
extern s8 winnersWheel_FlowResultType;
extern s32 winnersWheel_SlotItems[];
typedef struct WheelSpr24 {
    /* 0x00 */ s16 model;
    /* 0x02 */ char unk02[0x22];
} WheelSpr24; // sizeof 0x24
extern WheelSpr24 *D_800CBB60_main;
void winnersWheel_PrizeUpdate(omObjData *);
extern s32 winnersWheel_CpuPressTimer;

// Follow the message flow and the roulette.
void winnersWheel_GameMain(omObjData *obj) {
    if (D_800D530C_main != 0) {
        HuAudFXStopAll();
        HuAudSeqFadeOut(30);
        WipeCreateOut(0, 20);
    }
    switch (MgFlowUpdate(obj)) {
        case 0:
            if (MgFlowTimeGet() == 15) {
                winnersWheel_IntroStart();
            }
            break;
        case 2:
            if (MgFlowTimeGet() == 0) {
                omAddPrcObj(winnersWheel_TimerProc, 80, 0, 0);
                winnersWheel_Phase = WHEEL_PHASE_SPINNING;
            }
            if (winnersWheel_Phase == WHEEL_PHASE_SPINNING) {
                if (!(GwPlayer[winnersWheel_PlayerNo].stat & 1)) {
                    if (D_800D5558_main[GwPlayer[winnersWheel_PlayerNo].pad] == 0x8000) {
                        winnersWheel_CharaPress(WHEEL_PRESS_STOP);
                        winnersWheel_Phase = WHEEL_PHASE_PRESSED;
                    }
                } else if (--winnersWheel_CpuPressTimer == 0) {
                    winnersWheel_CharaPress(WHEEL_PRESS_STOP);
                    winnersWheel_Phase = WHEEL_PHASE_PRESSED;
                }
            }
            if (winnersWheel_Phase == WHEEL_PHASE_TIME_UP) {
                winnersWheel_CharaPress(WHEEL_PRESS_TIME_UP);
                winnersWheel_Phase = WHEEL_PHASE_NONE;
            }
            break;
        case 3:
            if (MgFlowTimeGet() == 1) {
                winnersWheel_BlinkStart();
                winnersWheel_PulseStart();
                if (winnersWheel_SlotItems[winnersWheel_LitSlot] != WHEEL_BOWSER) {
                    winnersWheel_PrizeCreate();
                }
            }
            if (winnersWheel_Phase == WHEEL_PHASE_BLINKED) {
                winnersWheel_FlipStart();
                if (winnersWheel_SlotItems[winnersWheel_LitSlot] == WHEEL_BOWSER) {
                    winnersWheel_BowserJumpStart();
                } else {
                    winnersWheel_PrizeFlyStart();
                    winnersWheel_PrizeSparkle();
                }
                winnersWheel_Phase = WHEEL_PHASE_NONE;
            }
            if (winnersWheel_Phase == WHEEL_PHASE_FLIPPED) {
                if (winnersWheel_SlotItems[winnersWheel_LitSlot] != WHEEL_BOWSER) {
                    winnersWheel_CelebrateStart();
                }
                winnersWheel_Phase = WHEEL_PHASE_NONE;
            }
            if (winnersWheel_SlotItems[winnersWheel_LitSlot] != WHEEL_BOWSER) {
                winnersWheel_FlowResultType = 5;
            } else {
                winnersWheel_FlowResultType = 7;
            }
            break;
        case 4:
            if (MgFlowTimeGet() == 1) {
                if (winnersWheel_SlotItems[winnersWheel_LitSlot] != WHEEL_BOWSER) {
                    winnersWheel_CharaCheer();
                    winnersWheel_PiranhasCheer();
                } else {
                    winnersWheel_CharaSulk();
                    winnersWheel_PiranhasLaugh();
                    HuAudFXPlay(0x4CF);
                }
            }
            break;
        case 5:
            if (winnersWheel_SlotItems[winnersWheel_LitSlot] != WHEEL_BOWSER) {
                GwPlayer[winnersWheel_PlayerNo].bonusCoin = winnersWheel_SlotItems[winnersWheel_LitSlot];
            } else {
                GwPlayer[winnersWheel_PlayerNo].bonusCoin = -1;
            }
            WipeCreateOut(0, 20);
            obj->func = winnersWheel_OvlExit;
            break;
    }
}

// Create the wheel and its frame.
void winnersWheel_WheelCreate(void) {
    omObjData *obj;
    WwWheelWork *work;

    obj = omAddObj(0xFF, 3, 0, -1, winnersWheel_WheelUpdate);
    obj->data = HuMemAllocTag(sizeof(WwWheelWork), 0x7918);
    winnersWheel_WheelObj = obj;
    work = obj->data;
    obj->model[0] = ModelRead3(0x5C0001, 0x6B9);
    obj->model[1] = ModelRead3(0x5C0002, 0x6B9);
    obj->model[2] = ModelRead3(0x5C0004, 0xA99);
    obj->func = winnersWheel_WheelUpdate;
    work->flags = 0;
    work->speed = 0.0f;
    work->rotX = 0.0f;
    work->angle = 0.0f;
    work->scale = 0.93f;
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, work->scale, work->scale, 1.0f);
    Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, 10.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 180.0f, 180.0f);
    Hu3DModelRotSet(obj->model[2], 0.0f, 0.0f, 0.0f);
}

// Turn the wheel, speeding up or stopping on a notch.
void winnersWheel_WheelUpdate(omObjData *obj) {
    WwWheelWork *work = obj->data;

    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, 0.0f, -work->angle);
    omSetRot(obj, work->rotX, 0.0f, 0.0f);
    Hu3DModelRotSet(obj->model[1], work->rotX, 180.0f, 180.0f);
    Hu3DModelRotSet(obj->model[2], work->rotX, 0.0f, 0.0f);
    omSetSca(obj, work->scale, work->scale, 1.0f);
    if (work->flags & 1) {
        work->angle += work->speed;
        if (work->angle >= 360.0f) {
            work->angle -= 360.0f;
        }
    }
    if (work->flags & 2) {
        work->speed += 0.2f;
        if (work->speed >= 2.4f) {
            work->speed = 2.4f;
            work->flags &= ~2;
        }
    }
    if (work->flags & 4) {
        work->speed -= 0.2f;
        if (work->speed <= 0.0f) {
            work->speed = 0.2f;
        }
        if ((s32)work->angle % 20 == 0) {
            work->speed = 0.0f;
            work->flags &= ~4;
            work->flags &= ~1;
        }
    }
}

// Start the wheel turning.
void winnersWheel_WheelSpinStart(void) {
    s32 *flags = winnersWheel_WheelObj->data;

    *flags |= 3;
}

// Brake the wheel.
void winnersWheel_WheelSpinStop(void) {
    s32 *flags = winnersWheel_WheelObj->data;

    *flags |= 5;
}

// Start flipping the wheel over.
void winnersWheel_FlipStart(void) {
    omAddPrcObj(winnersWheel_FlipProc, 80, 0, 0);
}

extern omObjData *winnersWheel_ShadesObj;

// Tip the wheel away, leaving the won picture.
void winnersWheel_FlipProc(void) {
    WwWheelWork *wheel = winnersWheel_WheelObj->data;
    WwItemWork *items = winnersWheel_ItemsObj->data;
    WwShadeWork *plate = winnersWheel_ShadesObj->data;
    WwPrizeView *prize;
    s32 i;
    s32 j;

    for (i = 0; i < 30; i++) {
        wheel->rotX += 6.0f;
        for (j = 0; j < 6; j++) {
            items->rotX[j] += 6.0f;
            items->flipY = cosdf(i * 6.0f);
            items->flipZ = cosdf(i * 6.0f);
        }
        for (j = 0; j < 6; j++) {
            plate->rotX[j] += 6.0f;
        }
        if (winnersWheel_SlotItems[winnersWheel_LitSlot] != WHEEL_BOWSER) {
            prize = winnersWheel_PrizeObj->data;
            prize->rotX += 6.0f;
            prize->y = sindf(prize->rotX - 180.0f) * 2.0f;
            prize->z = cosdf(prize->rotX) * 2.0f;
        }
        HuPrcVSleep();
    }
    winnersWheel_Phase = WHEEL_PHASE_FLIPPED;
    omDelPrcObj(NULL);
}


extern s16 winnersWheel_ChrFaces[];
void winnersWheel_CharaUpdate(omObjData *);
s16 HuSprAnimDataLoad(s32);

// Load the player's character and faces.
void winnersWheel_CharaCreate(void) {
    s32 unused[8] = { 0xA2, 0xA2, 0xA2, 0xA2, 0xA2, 0xA2, 0xA2, 3 };
    s32 modelFile[8] = { 0xA0, 0xA0, 0xA0, 0xA0, 0xA0, 0xA0, 0xA0, 0 };
    s32 motionFile[8][4] = {
        { 0, 0x8C, 0x2F, 0x36 },
        { 0, 0x8C, 0x2F, 0x36 },
        { 0, 0x8C, 0x2F, 0x36 },
        { 0, 0x8C, 0x2F, 0x36 },
        { 0, 0x8C, 0x2F, 0x36 },
        { 0, 0x8C, 0x2F, 0x36 },
        { 0, 0x8C, 0x2F, 0x36 },
        { 0, 0x8C, 0x2F, 0x36 },
    };
    s32 faceFile[8] = { 0xA4, 0xA4, 0xA4, 0xA4, 0xA4, 0xA4, 0xA4, 0x1B };
    s32 sadFaceFile[8] = { 0xA6, 0xA6, 0xA6, 0xA6, 0xA6, 0xA6, 0xA6, 0x1D };
    s32 happyFaceFile[8] = { 0xA5, 0xA5, 0xA5, 0xA5, 0xA5, 0xA5, 0xA5, 0x1C };
    omObjData *obj;
    WwCharaWork *work;
    s32 dir;
    s16 chr;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            winnersWheel_PlayerNo = i;
            break;
        }
    }
    obj = omAddObj(80, 5, 10, -1, winnersWheel_CharaUpdate);
    obj->data = HuMemAllocTag(sizeof(WwCharaWork), 0x7918);
    winnersWheel_CharaObj = obj;
    work = obj->data;
    work->unused04 = 0;
    work->flags = 0;
    work->pressKind = 0;
    work->scale = 0.93f;
    chr = GwPlayer[winnersWheel_PlayerNo].chr;
    dir = winnersWheel_ChrModelDirs[chr] << 16;
    obj->model[0] = ModelRead3(dir | modelFile[chr], 0x6C9);
    work->pos.x = -170.0f;
    work->pos.y = -125.0f;
    work->pos.z = 230.0f;
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    for (i = 0; i < 4; i++) {
        MotionRead(obj, i, HuCharDataIdGet(chr, motionFile[chr][i]));
    }
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    winnersWheel_ChrFaces[0] = HuCharTexAnimLoad(obj->model[0], 1, winnersWheel_ChrFaceIds[chr * 2], dir | faceFile[chr]);
    winnersWheel_ChrFaces[1] = HuSprAnimDataLoad(dir | happyFaceFile[chr]);
    winnersWheel_ChrFaces[2] = HuSprAnimDataLoad(dir | sadFaceFile[chr]);
    Hu3DModelDynamicFree(obj->model[0]);
}

// Play out the character's press.
void winnersWheel_CharaUpdate(omObjData *obj) {
    WwCharaWork *work = obj->data;

    omSetSca(obj, work->scale, work->scale, work->scale);
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    if (work->flags & 1) {
        if (D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 <= HmfModelData[obj->model[0]].unk40) {
            Hu3DMotionAttrChange(obj->model[0], 4, 4);
            if (work->pressKind != 0) {
                work->flags |= 2;
            }
            work->flags &= ~1;
        }
    }
    if (work->flags & 2) {
        if (HmfModelData[obj->model[0]].unk40 <= 0.0f) {
            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].unk02, 0, 30, 2);
            work->flags &= ~2;
        }
    }
}


// The character hits the switch.
void winnersWheel_CharaPress(s32 press) {
    WwPressWork *work = winnersWheel_CharaObj->data;

    work->flags |= 1;
    work->pressKind = press;
    Hu3DMotionShiftSet(winnersWheel_CharaObj->model[0], HmfModelData[winnersWheel_CharaObj->motion[1]].unk02, 0, 10, 0);
    Hu3DMotionAttrChange(winnersWheel_CharaObj->model[0], 4, 0);
    HuAudFXPlay(0x4C9);
    winnersWheel_SwitchPress(press);
}

// The character is happy.
void winnersWheel_CharaCheer(void) {
    u8 chr = GwPlayer[winnersWheel_PlayerNo].chr;

    Hu3DMotionShiftSet(winnersWheel_CharaObj->model[0], HmfModelData[winnersWheel_CharaObj->motion[2]].unk02, 0, 10, 0);
    HuCharTexAnimStart(winnersWheel_CharaObj->model[0], 1, winnersWheel_ChrFaceIds[chr * 2], winnersWheel_ChrFaceHappy);
    CharVoicePlay((winnersWheel_ChrModelDirs[chr] << 16) | 0x2F);
}

extern s16 winnersWheel_ChrFaceSad;

// The character is sad.
void winnersWheel_CharaSulk(void) {
    u8 chr = GwPlayer[winnersWheel_PlayerNo].chr;

    Hu3DMotionShiftSet(winnersWheel_CharaObj->model[0], HmfModelData[winnersWheel_CharaObj->motion[3]].unk02, 0, 10, 0);
    HuCharTexAnimStart(winnersWheel_CharaObj->model[0], 1, winnersWheel_ChrFaceIds[chr * 2], winnersWheel_ChrFaceSad);
}

void HmfSprAnimSet(s16, u16);
extern u16 D_800A11D0_main[];
extern u16 D_800A11DC_main[];
void winnersWheel_ItemsUpdate(omObjData *);

// Deal five items and Baby Bowser to the six slots; time a CPU's press.
void winnersWheel_ItemsCreate(void) {
    s32 itemCounts[16];
    s32 stopTimes[6] = { 30, 45, 60, 73, 85, 98 };
    omObjData *obj;
    WwItemWork *work;
    s32 bowserSlot;
    s32 item;
    s32 next;
    s32 total;
    s32 range;
    void *data;
    s16 spr;
    s32 i;
    s32 j;

    obj = omAddObj(0xFF, 6, 0, -1, winnersWheel_ItemsUpdate);
    obj->data = HuMemAllocTag(sizeof(WwItemWork), 0x7918);
    winnersWheel_ItemsObj = obj;
    work = obj->data;
    bowserSlot = (u8)(rand8() % 6);
    winnersWheel_SlotItems[bowserSlot] = WHEEL_BOWSER;
    data = DataRead(0x5C0007);
    j = HmfSprModelCreate(data, 0x699, 8);
    DataClose(data);
    obj->model[bowserSlot] = D_800CBB60_main[(s16)j].model;
    work->angle[bowserSlot] = bowserSlot * 60.0f + 30.0f;
    work->rotX[bowserSlot] = 0.0f;
    work->x[bowserSlot] = sindf(work->angle[bowserSlot]) * 70.0f;
    work->y[bowserSlot] = cosdf(work->angle[bowserSlot]) * 70.0f;
    work->z[bowserSlot] = 5.0f;
    work->scale[bowserSlot] = 1.395f;
    for (i = 0; i < 16; i++) {
        itemCounts[i] = 0;
    }
    next = 0;
    for (i = 0; i < 6; i++) {
        if (i != bowserSlot) {
            item = D_800A11D0_main[next++];
            itemCounts[item]++;
            winnersWheel_SlotItems[i] = item;
            data = DataRead(0x21002C);
            spr = HmfSprModelCreate(data, 0x699, 8);
            HmfSprAnimSet(spr, item);
            DataClose(data);
            obj->model[i] = D_800CBB60_main[spr].model;
            work->angle[i] = i * 60.0f + 30.0f;
            work->rotX[i] = 0.0f;
            work->x[i] = sindf(work->angle[i]) * 70.0f;
            work->y[i] = cosdf(work->angle[i]) * 70.0f;
            work->z[i] = 5.0f;
            work->scale[i] = 1.395f;
        }
    }
    work->flipY = 1.0f;
    work->flipZ = 1.0f;
    omSetTra(obj, work->x[0], work->y[0], work->z[0]);
    winnersWheel_LitSlot = 0;
    winnersWheel_LitSlot2 = 5;
    if (GwPlayer[winnersWheel_PlayerNo].stat & 1) {
        item = (u8)(rand8() % 100);
        total = 0;
        for (j = 0; j < 5; j++) {
            if (item >= total && item < total + D_800A11DC_main[j]) {
                break;
            }
            total += D_800A11DC_main[j];
        }
        if (j == 5) {
            j = 4;
        }
        if (j >= bowserSlot) {
            j++;
        }
        range = (4 - GwPlayer[winnersWheel_PlayerNo].cpu_difficulty) * 5;
        winnersWheel_CpuPressTimer = stopTimes[j] + rand8() % (range * 2) - range;
    }
}

// Keep the six pictures on the wheel.
void winnersWheel_ItemsUpdate(omObjData *obj) {
    WwItemWork *work = obj->data;
    WwWheelWork *wheel = winnersWheel_WheelObj->data;
    s32 i;

    for (i = 0; i < 6; i++) {
        work->x[i] = sindf(work->angle[i] + wheel->angle) * 70.0f * wheel->scale;
        work->y[i] = cosdf(work->angle[i] + wheel->angle) * 70.0f * wheel->scale * work->flipY;
        work->z[i] = work->flipZ * 5.0f;
        HuMtxRotXYZF(HmfModelData[obj->model[i]].mtx, 0.0f, 0.0f, -work->angle[i] - wheel->angle);
        if (i == 0) {
            omSetTra(obj, work->x[0], work->y[0], work->z[0]);
            omSetRot(obj, work->rotX[0], 0.0f, 0.0f);
            omSetSca(obj, work->scale[0], work->scale[0], work->scale[0]);
        } else {
            Hu3DModelPosSet(obj->model[i], work->x[i], work->y[i], work->z[i]);
            Hu3DModelScaleSet(obj->model[i], work->scale[i], work->scale[i], work->scale[i]);
            Hu3DModelRotSet(obj->model[i], work->rotX[i], 0.0f, 0.0f);
        }
        if (work->z[i] <= 0.0f) {
            Hu3DModelAttrChange(obj->model[i], 4, 4);
        }
    }
}

// Start the winning picture pulsing.
void winnersWheel_PulseStart(void) {
    omAddPrcObj(winnersWheel_PulseProc, 80, 0, 0);
}

// Pulse the winning picture.
void winnersWheel_PulseProc(void) {
    f32 *work = winnersWheel_ItemsObj->data;
    s32 i;

    for (i = 0; i < 60; i++) {
        work[winnersWheel_LitSlot + 30] = sindf(i * 36.0f) * 0.3f + 1.395f;
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

// Create the two Piranha Plants.
void winnersWheel_PiranhasCreate(void) {
    f32 x[2] = { -300.0f, 300.0f };
    f32 y[2] = { -62.5f, -12.5f };
    f32 z[2] = { -275.0f, -275.0f };
    f32 rotY[2] = { 30.0f, -30.0f };
    s32 attr = 0x699;
    omObjData *obj;
    WwPiranhaWork *work;
    s32 i;

    for (i = 0; i < 2; i++) {
        obj = omAddObj(0xFF, 1, 5, -1, (void (*)(omObjData *))winnersWheel_PiranhaUpdate);
        winnersWheel_PiranhaObjs[i] = obj;
        work = obj->data = HuMemAllocTag(sizeof(WwPiranhaWork), 0x7918);
        if (i == 0) {
            obj->model[0] = ModelRead3(0xA0147, attr);
        } else {
            obj->model[0] = Hu3DModelLink(winnersWheel_PiranhaObjs[0]->model[0]);
        }
        work->unused00 = 0;
        work->index = i;
        omSetTra(obj, x[i], y[i], z[i]);
        omSetRot(obj, 0.0f, rotY[i], 0.0f);
        omSetSca(obj, 0.7f, 0.7f, 0.7f);
        MotionRead(obj, 0, 0xA0148);
        MotionRead(obj, 1, 0xA0149);
        MotionRead(obj, 2, 0xA014A);
        MotionRead(obj, 3, 0xA014B);
        MotionRead(obj, 4, 0xA014C);
    }
}

// Does nothing.
void winnersWheel_PiranhaUpdate(void) {
}

// Play the plants' first motion.
void winnersWheel_PiranhasIdle(void) {
    Hu3DMotionShiftSet(winnersWheel_PiranhaObjs[0]->model[0], HmfModelData[winnersWheel_PiranhaObjs[0]->motion[0]].unk02, 0, 10, 0);
    Hu3DMotionShiftSet(winnersWheel_PiranhaObjs[1]->model[0], HmfModelData[winnersWheel_PiranhaObjs[1]->motion[0]].unk02, 0, 10, 0);
    Hu3DMotionAttrChange(winnersWheel_PiranhaObjs[0]->model[0], 2, 2);
    Hu3DMotionAttrChange(winnersWheel_PiranhaObjs[1]->model[0], 2, 2);
}

// Play the plants' motion for a prize.
void winnersWheel_PiranhasCheer(void) {
    Hu3DMotionShiftSet(winnersWheel_PiranhaObjs[0]->model[0], HmfModelData[winnersWheel_PiranhaObjs[0]->motion[2]].unk02, 0, 10, 0);
    Hu3DMotionShiftSet(winnersWheel_PiranhaObjs[1]->model[0], HmfModelData[winnersWheel_PiranhaObjs[1]->motion[2]].unk02, 0, 10, 0);
    Hu3DMotionAttrChange(winnersWheel_PiranhaObjs[0]->model[0], 2, 2);
    Hu3DMotionAttrChange(winnersWheel_PiranhaObjs[1]->model[0], 2, 2);
}

// Play the plants' motion for Baby Bowser.
void winnersWheel_PiranhasLaugh(void) {
    Hu3DMotionShiftSet(winnersWheel_PiranhaObjs[0]->model[0], HmfModelData[winnersWheel_PiranhaObjs[0]->motion[3]].unk02, 0, 10, 0);
    Hu3DMotionShiftSet(winnersWheel_PiranhaObjs[1]->model[0], HmfModelData[winnersWheel_PiranhaObjs[1]->motion[3]].unk02, 0, 10, 0);
}

// Create the 18 lights around the wheel.
void winnersWheel_LightsCreate(void) {
    omObjData *obj;
    WwLightsWork *work;
    f32 x;
    f32 y;
    s32 attr;
    s32 i;

    obj = omAddObj(0xFF, 18, 0, -1, winnersWheel_LightsUpdate);
    work = obj->data = HuMemAllocTag(sizeof(WwLightsWork), 0x7918);
    winnersWheel_LightsObj = obj;
    attr = 0x6BD;
    work->speed = 0.0f;
    work->flags = WHEEL_LIGHT_OFF;
    work->laps = 0;
    work->pressKind = 0;
    for (i = 0; i < 18; i++) {
        work->rotY[i] = i * 20.0f;
        work->rawRot[i] = work->rotY[i];
        if (i == 0) {
            obj->model[0] = ModelRead3(0x5C0005, attr);
            x = sindf(work->rotY[0]) * -10.5f;
            y = cosdf(work->rotY[0]) * -10.5f;
            omSetTra(obj, x, y, 0.0f);
            omSetRot(obj, 0.0f, 0.0f, -work->rotY[0]);
        } else {
            obj->model[i] = Hu3DModelLink(obj->model[0]);
            x = sindf(work->rotY[i]) * -10.5f;
            y = cosdf(work->rotY[i]) * -10.5f;
            Hu3DModelPosSet(obj->model[i], x, y, 0.0f);
            Hu3DModelRotSet(obj->model[i], 0.0f, 0.0f, -work->rotY[i]);
        }
    }
}

void MgFlowStateSet(s32);
extern s16 winnersWheel_SlowPitch;

// Run the light around the ring and choose where it stops.
void winnersWheel_LightsUpdate(omObjData *obj) {
    WwLightsWork *work = obj->data;
    WwWheelWork *wheel = winnersWheel_WheelObj->data;
    f32 minSpeed;
    f32 angle;
    s32 i;

    for (i = 0; i < 18; i++) {
        if (i == 0) {
            omSetRot(obj, 0.0f, 0.0f, -work->rotY[0]);
        } else {
            Hu3DModelRotSet(obj->model[i], 0.0f, 0.0f, -work->rotY[i]);
        }
    }
    if (work->flags & WHEEL_LIGHT_RUNNING) {
        work->rawRot[0] -= work->speed;
        work->rotY[0] = (s32)((work->rawRot[0] + 0.5f) / 20.0f) * 20.0f;
        if (work->rawRot[0] <= 0.0f) {
            work->rawRot[0] += 360.0f;
        }
        angle = work->rotY[0] + 10.0f;
        winnersWheel_LitSlot = (s32)((360.0f - wheel->angle + angle) / 60.0f) % 6;
    }
    if (work->flags & WHEEL_LIGHT_INTRO) {
        angle = work->rotY[0] + 10.0f;
        winnersWheel_LitSlot = (s32)((360.0f - wheel->angle + angle) / 60.0f) % 6;
        winnersWheel_LitSlot2 = 5 - winnersWheel_LitSlot;
    }
    if (work->flags & WHEEL_LIGHT_SPEEDING) {
        work->speed += 0.29f;
        if (work->speed >= 20.0f) {
            work->speed = 20.0f;
            work->flags &= ~WHEEL_LIGHT_SPEEDING;
        }
    }
    if (work->flags & WHEEL_LIGHT_SLOWING) {
        if (work->rotY[1] != work->rotY[0]) {
            HuAudFXPlay(0x4C8);
        }
        minSpeed = work->pressKind != WHEEL_PRESS_TIME_UP ? 1.0f : 2.0f;
        if (work->speed >= minSpeed) {
            work->speed -= 0.02f;
            winnersWheel_SlowPitch -= 9;
            if (winnersWheel_SlowPitch < -900) {
                winnersWheel_SlowPitch = -900;
            }
            HuAudFXPitchSet(winnersWheel_SlowSound, winnersWheel_SlowPitch);
        }
        if (work->pressKind != WHEEL_PRESS_TIME_UP) {
            if (work->rotY[0] == work->target && work->rotY[1] != work->rotY[0]) {
                work->laps--;
            }
            if (work->laps == 0) {
                work->speed = 0.0f;
                work->flags &= ~WHEEL_LIGHT_SLOWING;
                work->flags &= ~WHEEL_LIGHT_RUNNING;
                HuAudFXStop(winnersWheel_SlowSound);
                HuAudFXPlay(0x4CD);
                if (winnersWheel_SlotItems[winnersWheel_LitSlot] == WHEEL_BOWSER) {
                    omVibrate(winnersWheel_RumblePad, 10, 0, 10);
                } else {
                    omVibrate(winnersWheel_RumblePad, 2, 3, 10);
                }
                MgFlowStateSet(3);
            }
        } else if (work->speed <= minSpeed && winnersWheel_SlotItems[winnersWheel_LitSlot] == WHEEL_BOWSER) {
            work->speed = 0.0f;
            work->flags &= ~WHEEL_LIGHT_SLOWING;
            work->flags &= ~WHEEL_LIGHT_RUNNING;
            omVibrate(winnersWheel_RumblePad, 10, 0, 10);
            MgFlowStateSet(3);
            HuAudFXStop(winnersWheel_SlowSound);
            HuAudFXPlay(0x4CD);
        }
        work->rotY[1] = work->rotY[0];
    }
}

// Start the opening show.
void winnersWheel_IntroStart(void) {
    omAddPrcObj(winnersWheel_IntroProc, 80, 0, 0);
}

// Flash the lights, zoom in, then press the switch.
void winnersWheel_IntroProc(void) {
    WwLightsWork *work = winnersWheel_LightsObj->data;
    s32 *flags = winnersWheel_SwitchObj->data;
    s32 i;
    s32 j;

    work->flags |= WHEEL_LIGHT_INTRO;
    work->flags &= ~WHEEL_LIGHT_OFF;
    Hu3DModelAttrChange(winnersWheel_LightsObj->model[0], 4, 0);
    Hu3DModelAttrChange(winnersWheel_LightsObj->model[1], 4, 0);
    for (i = 0; i < 18; i++) {
        if (i == 0) {
            omSetTra(winnersWheel_LightsObj, sindf(work->rotY[0]) * -10.5f, cosdf(work->rotY[0]) * -10.5f, 0.0f);
        } else {
            Hu3DModelPosSet(winnersWheel_LightsObj->model[i], sindf(work->rotY[i]) * -10.5f, cosdf(work->rotY[i]) * -10.5f, 0.0f);
        }
    }
    for (i = 0; i < 18; i++) {
        if (i == 9) {
            continue;
        }
        work->rotY[0] = i * 20.0f;
        work->rotY[1] = 340.0f - i * 20.0f;
        omSetTra(winnersWheel_LightsObj, sindf(work->rotY[0]) * -10.5f, cosdf(work->rotY[0]) * -10.5f, -1.0f);
        Hu3DModelPosSet(winnersWheel_LightsObj->model[1], sindf(work->rotY[1]) * -10.5f, cosdf(work->rotY[1]) * -10.5f, -1.0f);
        HuAudFXPlay(0x4C8);
        HuPrcSleep(4);
    }
    work->flags &= ~WHEEL_LIGHT_INTRO;
    winnersWheel_LitSlot2 = -1;
    Hu3DModelAttrChange(winnersWheel_LightsObj->model[0], 4, 4);
    Hu3DModelAttrChange(winnersWheel_LightsObj->model[1], 4, 4);
    work->flags |= WHEEL_LIGHT_OFF;
    winnersWheel_ZoomStart();
    while (CZoom < 2887.1f) {
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        Hu3DMotionShiftSet(winnersWheel_PiranhaObjs[i]->model[0], HmfModelData[winnersWheel_PiranhaObjs[i]->motion[4]].unk02, 0, 10, 0);
        Hu3DMotionAttrChange(winnersWheel_PiranhaObjs[i]->model[0], 2, 2);
    }
    winnersWheel_SwitchRise();
    for (i = 0; i < 18; i++) {
        work->rotY[i] = i * 20.0f;
        if (i == 0) {
            omSetTra(winnersWheel_LightsObj, sindf(work->rotY[0]), cosdf(work->rotY[0]), 0.0f);
        } else {
            Hu3DModelPosSet(winnersWheel_LightsObj->model[i], sindf(work->rotY[i]), cosdf(work->rotY[i]), 0.0f);
        }
        Hu3DModelAttrChange(winnersWheel_LightsObj->model[i], 4, 0);
    }
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 18; i++) {
            Hu3DModelAttrChange(winnersWheel_LightsObj->model[i], 4, 0);
        }
        work->flags |= WHEEL_LIGHT_FLASH;
        work->flags &= ~WHEEL_LIGHT_OFF;
        HuPrcSleep(10);
        for (i = 0; i < 18; i++) {
            Hu3DModelAttrChange(winnersWheel_LightsObj->model[i], 4, 4);
        }
        work->flags &= ~WHEEL_LIGHT_FLASH;
        work->flags |= WHEEL_LIGHT_OFF;
        HuPrcSleep(10);
    }
    while (*flags & 8) {
        HuPrcVSleep();
    }
    winnersWheel_CharaPress(WHEEL_PRESS_START);
    winnersWheel_PiranhasIdle();
    work->flags &= ~WHEEL_LIGHT_OFF;
    omDelPrcObj(NULL);
}

// Start the winning light show.
void winnersWheel_CelebrateStart(void) {
    omAddPrcObj(winnersWheel_CelebrateProc, 80, 0, 0);
}

// Chase and blink the lights until the end.
void winnersWheel_CelebrateProc(void) {
    WwLightsWork *work = winnersWheel_LightsObj->data;
    f32 x;
    s32 i;
    s32 j;

    for (i = 0; i < 18; i++) {
        if (i == 0) {
            x = sindf(work->rotY[0]);
            omSetTra(winnersWheel_LightsObj, x, cosdf(work->rotY[0]), 0.0f);
        } else {
            x = sindf(work->rotY[i]);
            Hu3DModelPosSet(winnersWheel_LightsObj->model[i], x, cosdf(work->rotY[i]), 0.0f);
        }
    }
    while (TRUE) {
        Hu3DModelAttrChange(winnersWheel_LightsObj->model[0], 4, 0);
        Hu3DModelAttrChange(winnersWheel_LightsObj->model[1], 4, 0);
        Hu3DModelAttrChange(winnersWheel_LightsObj->model[2], 4, 0);
        Hu3DModelAttrChange(winnersWheel_LightsObj->model[3], 4, 0);
        Hu3DModelAttrChange(winnersWheel_LightsObj->model[4], 4, 0);
        Hu3DModelAttrChange(winnersWheel_LightsObj->model[5], 4, 0);
        Hu3DModelAttrChange(winnersWheel_LightsObj->model[6], 4, 0);
        Hu3DModelAttrChange(winnersWheel_LightsObj->model[7], 4, 0);
        for (i = 0; i < 36; i++) {
            work->rotY[0] = i * 20.0f;
            work->rotY[1] = 340.0f - i * 20.0f;
            work->rotY[2] = i * 20.0f + 180.0f;
            work->rotY[3] = 160.0f - i * 20.0f;
            work->rotY[4] = i * 20.0f + 100.0f;
            work->rotY[5] = 80.0f - i * 20.0f;
            work->rotY[6] = i * 20.0f + 280.0f;
            work->rotY[7] = 260.0f - i * 20.0f;
            x = sindf(work->rotY[0]);
            omSetTra(winnersWheel_LightsObj, x, cosdf(work->rotY[0]), -1.0f);
            for (j = 1; j < 8; j++) {
                x = sindf(work->rotY[j]);
                Hu3DModelPosSet(winnersWheel_LightsObj->model[j], x, cosdf(work->rotY[j]), -1.0f);
            }
            HuPrcSleep(1);
        }
        for (i = 0; i < 18; i++) {
            work->rotY[i] = i * 20.0f;
            if (i == 0) {
                x = sindf(work->rotY[0]);
                omSetTra(winnersWheel_LightsObj, x, cosdf(work->rotY[0]), 0.0f);
            } else {
                x = sindf(work->rotY[i]);
                Hu3DModelPosSet(winnersWheel_LightsObj->model[i], x, cosdf(work->rotY[i]), 0.0f);
            }
            Hu3DModelAttrChange(winnersWheel_LightsObj->model[i], 4, 0);
        }
        for (j = 0; j < 8; j++) {
            for (i = 0; i < 18; i++) {
                Hu3DModelAttrChange(winnersWheel_LightsObj->model[i], 4, 0);
            }
            HuPrcSleep(1);
            for (i = 0; i < 18; i++) {
                Hu3DModelAttrChange(winnersWheel_LightsObj->model[i], 4, 4);
            }
            HuPrcSleep(1);
        }
    }
}

// Start the light running.
void winnersWheel_LightStart(void) {
    omObjData *obj = winnersWheel_LightsObj;
    WwLightsWork *work = obj->data;

    work->flags |= WHEEL_LIGHT_RUNNING | WHEEL_LIGHT_SPEEDING;
    work->rawRot[0] = work->rotY[0] = 340.0f;
    Hu3DModelAttrChange(obj->model[0], 4, 0);
    omSetRot(winnersWheel_LightsObj, 0.0f, 0.0f, work->rotY[0]);
    winnersWheel_SpinSound = HuAudFXPlay(0x4C7);
}

// Slow the light; 2 means time ran out.
void winnersWheel_LightStop(s32 press) {
    WwLightsWork *work = winnersWheel_LightsObj->data;
    s32 roll;
    f32 offset;

    work->flags |= WHEEL_LIGHT_SLOWING;
    work->pressKind = press;
    roll = (u8)(rand8() % 20);
    if (roll < 3) {
        offset = 4.0f;
    } else if (roll < 6) {
        offset = 8.0f;
    } else {
        offset = 6.0f;
    }
    offset -= 4.0f;
    work->target = work->rotY[0] - offset * 20.0f;
    work->laps = 2;
    if (offset == 0.0f) {
        work->laps = 1;
    }
    if (work->target < 0.0f) {
        work->target += 360.0f;
    }
    work->speed = 4.0f;
    HuAudFXStop(winnersWheel_SpinSound);
    winnersWheel_SlowSound = HuAudFXPlay(0x4CB);
}

// Start blinking the stopped light.
void winnersWheel_BlinkStart(void) {
    omAddPrcObj(winnersWheel_BlinkProc, 80, 0, 0);
}

// Blink the light three times.
void winnersWheel_BlinkProc(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        Hu3DModelAttrChange(winnersWheel_LightsObj->model[0], 4, 0);
        HuPrcSleep(10);
        Hu3DModelAttrChange(winnersWheel_LightsObj->model[0], 4, 4);
        HuPrcSleep(10);
    }
    winnersWheel_Phase = WHEEL_PHASE_BLINKED;
    omDelPrcObj(NULL);
}

// Start the camera zoom.
void winnersWheel_ZoomStart(void) {
    omAddPrcObj(winnersWheel_ZoomProc, 80, 0, 0);
}

// Zoom in and move the wheel and character into place.
void winnersWheel_ZoomProc(void) {
    WwWheelWork *wheel = winnersWheel_WheelObj->data;
    WwItemWork *items = winnersWheel_ItemsObj->data;
    WwCharaWork *chara = winnersWheel_CharaObj->data;
    f32 step = 0.002333333f;
    f32 t;
    s32 i;
    s32 j;

    for (i = 0; i < 30; i++) {
        CZoom += 36.2f;
        for (j = 0; j < 4; j++) {
            CZoomM[j] = CZoom;
        }
        wheel->scale += step;
        chara->scale += step;
        t = 30 - i;
        chara->pos.x = t * 5.0f / 30.0f + -175.0f;
        chara->pos.y = t * 0.0f / 30.0f + -125.0f;
        chara->pos.z = t * -95.0f / 30.0f + 325.0f;
        for (j = 0; j < 6; j++) {
            items->scale[j] = wheel->scale * 1.5f;
        }
        HuPrcVSleep();
    }
    wheel->scale = 1.0f;
    chara->scale = 1.0f;
    for (j = 0; j < 6; j++) {
        items->scale[j] = 1.5f;
    }
    CZoom = 2887.1f;
    chara->pos.x = -175.0f;
    chara->pos.y = -125.0f;
    chara->pos.z = 325.0f;
    omDelPrcObj(NULL);
}

void GMesPosSet(s16, f32, f32);

// Count down 10 seconds.
void winnersWheel_TimerProc(void) {
    s32 seconds = 10;
    s32 frames = 30;

    GMesPosSet(GMesCreate(0x1A, 10, 160, 28), 160.0f, 28.0f);
    while (TRUE) {
        if (--frames == 0) {
            frames = 30;
            seconds--;
        }
        GMesTimerValueSet(seconds);
        HuPrcVSleep();
        if (winnersWheel_Phase == WHEEL_PHASE_PRESSED) {
            break;
        }
        if (seconds <= 0) {
            break;
        }
    }
    GMesTimerEnd();
    if (winnersWheel_Phase != WHEEL_PHASE_PRESSED) {
        winnersWheel_Phase = WHEEL_PHASE_TIME_UP;
    }
    omDelPrcObj(NULL);
}

void winnersWheel_ShadesUpdate(omObjData *obj);

// Create the covers that dim the six slots.
void winnersWheel_ShadesCreate(void) {
    /* model attribute kept in a local: with the constant inline the function does not match */
    s32 attr = 0x63D;
    omObjData *obj = omAddObj(0xFF, 6, 0, -1, winnersWheel_ShadesUpdate);
    WwShadeWork *work;
    WwWheelWork *wheel;
    s32 i;

    winnersWheel_ShadesObj = obj;
    work = obj->data = HuMemAllocTag(sizeof(WwShadeWork), 31000);
    wheel = winnersWheel_WheelObj->data;
    work->flags = 0;
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            obj->model[0] = ModelRead3(0x5C0003, attr);
            omSetTra(obj, 0.0f, 0.0f, 6.0f);
            omSetSca(obj, wheel->scale, wheel->scale, 1.0f);
        } else {
            obj->model[i] = Hu3DModelLink(obj->model[0]);
            Hu3DModelPosSet(obj->model[i], 0.0f, 0.0f, 6.0f);
            Hu3DModelScaleSet(obj->model[i], wheel->scale, wheel->scale, 1.0f);
        }
        work->unused04[i] = 0.0f;
        work->unused1C[i] = 0.0f;
        work->rotX[i] = 0.0f;
        work->angle[i] = i * 60.0f;
    }
}

// Cover every slot but the lit ones.
void winnersWheel_ShadesUpdate(omObjData *obj) {
    WwShadeWork *work = obj->data;
    WwWheelWork *wheel = winnersWheel_WheelObj->data;
    WwLightsWork *lights = winnersWheel_LightsObj->data;
    s32 i;

    for (i = 0; i < 6; i++) {
        HuMtxRotXYZF(HmfModelData[obj->model[i]].mtx, 0.0f, 0.0f, -work->angle[i]);
        if (i == 0) {
            omSetRot(obj, work->rotX[0], 0.0f, 0.0f);
            omSetSca(obj, wheel->scale, wheel->scale, 1.0f);
        } else {
            Hu3DModelRotSet(obj->model[i], work->rotX[i], 0.0f, 0.0f);
            Hu3DModelScaleSet(obj->model[i], wheel->scale, wheel->scale, 1.0f);
        }
        if (work->rotX[i] >= 90.0f) {
            Hu3DModelAttrChange(obj->model[i], 4, 4);
        }
    }
    for (i = 0; i < 6; i++) {
        Hu3DModelAttrChange(obj->model[i], 4, 0);
    }
    if (lights->flags & WHEEL_LIGHT_OFF) {
        winnersWheel_LitSlot2 = -1;
        winnersWheel_LitSlot = -1;
    }
    for (i = 0; i < 6; i++) {
        work->angle[i] = i * 60.0f + wheel->angle;
        if (i == winnersWheel_LitSlot || i == winnersWheel_LitSlot2 || (lights->flags & WHEEL_LIGHT_FLASH)) {
            Hu3DModelAttrChange(obj->model[i], 4, 4);
        }
    }
}

// Create the large picture of the won item.
void winnersWheel_PrizeCreate(void) {
    s32 files[16] = { 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60 };
    omObjData *obj;
    WwPrizeWork *work;
    void *data;
    s16 spr;

    obj = omAddObj(254, 1, 0, -1, winnersWheel_PrizeUpdate);
    obj->data = HuMemAllocTag(sizeof(WwPrizeWork), 0x7918);
    winnersWheel_PrizeObj = obj;
    work = obj->data;
    if (winnersWheel_LitSlot == 17) { // the slot is compared, not the item, so this is never true
        data = DataRead(0x5C0007);
    } else {
        data = DataRead(files[winnersWheel_SlotItems[winnersWheel_LitSlot]] | 0x210000);
    }
    spr = HmfSprModelCreate(data, 0x69D, 8);
    DataClose(data);
    obj->model[0] = D_800CBB60_main[spr].model;
    work->pos.x = 0.0f;
    work->pos.y = 0.0f;
    work->pos.z = 2.0f;
    work->angle = 0.0f;
    work->rotX = 180.0f;
    work->flags = 0;
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    omSetSca(obj, 2.2f, 2.2f, 1.0f);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
}

// Move, flip and float the prize.
void winnersWheel_PrizeUpdate(omObjData *obj) {
    WwPrizeWork *work = obj->data;

    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    omSetRot(obj, work->rotX, 0.0f, 0.0f);
    if (work->flags & 1) {
        work->angle += 5.0f;
        if (work->angle >= 360.0f) {
            work->angle -= 360.0f;
        }
        work->pos.y = sindf(work->angle) * 10.0f + 90.0f;
    }
    if (work->rotX >= 270.0f) {
        Hu3DModelAttrChange(obj->model[0], 4, 0);
    }
    if (work->rotX == 270.0f) {
        omVibrate(winnersWheel_RumblePad, 2, 2, 20);
        HuAudFXPlay(0x10);
    }
    if (work->flags & 2) {
        HuParticleEmitterPosSet(winnersWheel_PrizeSparkleSprite, work->pos.x, work->pos.y, work->pos.z - 2.0f);
    }
}

// Set the prize floating.
void winnersWheel_PrizeFloat(void) {
    s32 *flags = winnersWheel_PrizeObj->data;

    *flags |= 1;
}

// Add sparkles to the prize.
void winnersWheel_PrizeSparkle(void) {
    s32 *flags;

    winnersWheel_PrizeSparkleSprite = HuParticleEmitterCreate(0xB0004, 0x6A9);
    flags = winnersWheel_PrizeObj->data;
    *flags |= 2;
}

// Start the prize's flight to the player.
void winnersWheel_PrizeFlyStart(void) {
    omAddPrcObj(winnersWheel_PrizeFlyProc, 80, 0, 0);
}

// The prize arcs down to the player.
void winnersWheel_PrizeFlyProc(void) {
    WwPrizeView *work = winnersWheel_PrizeObj->data;
    s32 i;
    f32 t;
    omObjData *chara;

    Hu3DModelAttrChange(winnersWheel_PrizeObj->model[0], 4, 0);
    HuPrcSleep(30);
    HuAudFXPlay(0x19);
    for (i = 0; i < 31; i++) {
        chara = winnersWheel_CharaObj;
        t = i;
        work->x = t * chara->trans.x / 30.0f;
        work->y = t * 90.0f / 30.0f + sindf(t * 6.0f) * 100.0f;
        work->z = t * winnersWheel_CharaObj->trans.z / 30.0f;
        HuPrcVSleep();
    }
    winnersWheel_PrizeFloat();
    HuAudFXPlay(0x4CE);
    omDelPrcObj(NULL);
}

// Create Baby Bowser behind the wheel.
void winnersWheel_BowserCreate(void) {
    omObjData *obj;
    WwBowserWork *work;

    obj = omAddObj(0xFF, 2, 2, -1, winnersWheel_BowserUpdate);
    obj->data = HuMemAllocTag(sizeof(WwBowserWork), 31000);
    winnersWheel_BowserObj = obj;
    work = obj->data;
    obj->model[0] = ModelRead3(0xA00EE, 0x69D);
    obj->model[1] = ModelRead3(9, 0x4AD);
    work->pos.x = 0.0f;
    work->pos.y = -182.0f;
    work->pos.z = -190.0f;
    work->flags = 0;
    work->shadowScale = 0;
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    omSetSca(obj, 0.8f, 0.8f, 0.8f);
    MotionRead(obj, 0, 0xA00EF);
    MotionRead(obj, 1, 0xA00F0);
    MotionRead(obj, 2, 0xA00F6);
    Hu3DMotionCopy(obj->model[0], obj->motion[4]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
}

// Place Baby Bowser and the shadow.
void winnersWheel_BowserUpdate(omObjData *obj) {
    WwShadowView *work = obj->data;
    f32 height = work->y - -182.0f;

    omSetTra(obj, work->x, work->y, work->z);
    Hu3DModelPosSet(obj->model[1], work->x, -182.0f, work->z);
    if (height >= 0.0f) {
        work->shadowScale = (400.0f - height) / 400.0f * 0.8f;
    } else {
        work->shadowScale = 0.0f;
    }
    Hu3DModelScaleSet(obj->model[1], work->shadowScale * 1.2f, 1.0f, work->shadowScale * 1.2f);
}

// Start Baby Bowser's jump.
void winnersWheel_BowserJumpStart(void) {
    omAddPrcObj(winnersWheel_BowserJumpProc, 80, 0, 0);
}

// Baby Bowser jumps out in front of the wheel.
void winnersWheel_BowserJumpProc(void) {
    WwPrizeWork *work = winnersWheel_BowserObj->data;
    s32 i;

    Hu3DMotionCopy(winnersWheel_BowserObj->model[0], winnersWheel_BowserObj->motion[1]);
    work->rotX = 50.0f; // this is the shadow size for Baby Bowser; BowserUpdate replaces it
    for (i = 0; i < 31; i++) {
        if (i == 5) {
            Hu3DModelAttrChange(winnersWheel_BowserObj->model[0], 4, 0);
            Hu3DModelAttrChange(winnersWheel_BowserObj->model[1], 4, 0);
            HuAudFXPlay(0x4CC);
            omVibrate(winnersWheel_RumblePad, 20, 0, 20);
        }
        work->pos.x = 0.0f;
        work->pos.y = sindf(i * 6.0f) * 282.0f + -182.0f;
        work->pos.z = i * 380.0f / 30.0f - 190.0f;
        HuPrcVSleep();
    }
    HuAudFXPlay(0x4CF);
    MgFlowStateNext();
    Hu3DMotionShiftSet(winnersWheel_BowserObj->model[0], HmfModelData[winnersWheel_BowserObj->motion[2]].unk02, 0, 10, 0);
    Hu3DMotionAttrChange(winnersWheel_BowserObj->model[0], 2, 2);
    omDelPrcObj(NULL);
}

// Set up the view and camera.
void winnersWheel_CameraInit(void) {
    omCameraInit(1U);
    winnersWheel_Camera = omCameraViewAdd();
    Hu3DCamSetPerspective(winnersWheel_CameraNo, 11.1f, 80.0f, 8000.0f);
    CZoom = 2887.1f;
    CRot.x = -4.4f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = -0.9f;
    Center.y = -21.9f;
    Center.z = -253.6f;
}
