#include "common.h"
#include "modesel.h"
void modesel_MillenniumStarFaceCamera(omObjData *);
extern Vec modesel_MillenniumStarHopPos;
extern f32 modesel_MillenniumStarRot;
extern ModeselCam modesel_CameraShake;
extern ModeselCamMove modesel_CameraMove;

typedef struct ModeselStarRot {
    /* 0x00 */ union {
        s32 i;
        f32 f;
    } angle; // s32 flag or f32 rotation
    /* 0x04 */ char unk_04[0x18];
} ModeselStarRot; // sizeof 0x1C


ModeselMotion *Hu3DModelObjGroupGet(s16, char *);
void HuMtxTransF(f32 (*)[4], f32, f32, f32);

extern s16 modesel_SprResTbl[];
extern s16 modesel_BackSprRes;
extern u16 modesel_BackSpr;

typedef struct ModeselSprState {
    /* 0x00 */ s16 sprId;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 x;
    /* 0x08 */ s32 y;
    /* 0x0C */ f32 scaleX;
    /* 0x10 */ f32 scaleY;
    /* 0x14 */ char unk_14[8];
} ModeselSprState; // sizeof 0x1C

typedef struct ModeselWin {
    /* 0x00 */ s16 win;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 mesCopy;
    /* 0x08 */ char type[4];
} ModeselWin; // sizeof 0xC


typedef struct ModeselModel {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 motion;
    /* 0x04 */ s32 pos[3];
    /* 0x10 */ Vec scale;
    /* 0x1C */ Vec rot;
    /* 0x28 */ char unk_28[4];
} ModeselModel; // sizeof 0x2C

extern ModeselSprState modesel_SprTbl[];
extern ModeselWin modesel_WinTbl[];
extern ModeselModel modesel_ModelTbl[];

void modesel_SprDispOnExec(s32);
void modesel_SprDispOffExec(s32);

void modesel_SprFree(s32);

void Hu3DCamDetach(s32);

void modesel_SprTblInit(void);
void modesel_ModelTblInit(void);
void modesel_WinTblInit(void);

void modesel_SprCreate(s32, s32);

void modesel_SprPosSet(s32, s32, s32);
void modesel_SprPriSet(s32, u16);

void modesel_SprKill(s32);
void modesel_SprResKill(s32);

void espDispOn(u16);

void espDispOff(u16);

void espTPLvlSet(u16, s16);

void espAttrSet(u16, u16);

void espAttrReset(u16, u16);

void Hu3DMotionAttrChange(s16, s16, s16);

void HuWinDispOn(s16);

void HuWinDispOff(s16);

void espPriSet(u16, s32);

void espPosSet(u16, s16, s16);

void espScaleSet(u16, f32, f32);

u16 ModelRead3(s32, s32);
void Hu3DModelPosSet(s16, f32, f32, f32);
void Hu3DModelRotSet(s16, f32, f32, f32);
void Hu3DModelScaleSet(s16, f32, f32, f32);

void Hu3DModelAttrChange(s16, s32, s32);

void Hu3DMotionShiftSet(s16, s16, s16, s16, s16);

void Hu3DMotionSpeedSet(s16, f32);

void espAnimTypeSet(u16, s32);
void espAnimFrameSet(u16, s32, s32);

void modesel_ModelKill(s32);

extern Vec modesel_CameraVecs[3];

s32 func_800465D0_main(void);

void modesel_CameraUpdate(s32);

s32 modesel_CameraModelGet(Vec *, Vec *, Vec *);




void modesel_WinKill(s32);

s32 GMesStrConvertCall(void *, void *);



typedef struct ModeselModelSlot {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 motion;
    /* 0x04 */ char unk_04[0x28];
} ModeselModelSlot; // sizeof 0x2C

extern s8 D_800D2132_main;
void Hu3DFrameStepSet(f32);

// Set up the camera, lights and object manager
void modesel_SceneSetup(void) {
    Vec pos;
    Vec target;
    Vec up;

    omInitObjMan(0x40, 0x20);
    HmfSprInit(0x20);
    omSysObjInit();
    omCameraInit(1);
    pos = modesel_CameraStartPos;
    target = modesel_CameraStartTarget;
    up = modesel_CameraStartUp;
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 41.0f, 80.0f, 8000.0f);
    Hu3DCamSetPositionOrientation(0, &pos, &target, &up);
    Hu3DFrameStepSet(1.0f);
    if (func_800465D0_main() != 0) {
        HuAudSeqStop();
    }
    pfInit();
    HuWinInit();
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x80, 0x80, 0x80);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(1, 0.0f, 64.0f, 192.0f);
    D_800D2132_main = 0;
    _ClearFlag(13);
}

// Start mode select (entry point)
void modesel_OvlEntry1(void) {
    modesel_SceneSetup();
    modesel_Start();
}

// Start mode select (another entry point)
void modesel_OvlEntry2(void) {
    modesel_SceneSetup();
    modesel_Start();
}

// Start mode select (a third entry point)
void modesel_OvlEntry3(void) {
    modesel_SceneSetup();
    modesel_Start();
}
