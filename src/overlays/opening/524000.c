#include "common.h"
#include "../ovl_80_shared_board/FA250.h"

void opSystemsInit(void);
void opShakeInit(void);
void opCameraInit(void);
void opDemoObjSlotInit(void);
void opContErrorCreate(void);

extern Vec opShakeViewEye;
extern Vec opShakeViewTarget;
extern RectF opScissorRect;
extern s32 opShake;
extern s32 opDemoEndF;
extern s16 opAnimSlot[];
extern s32 opRandSeed;
extern s16 opBackAnim;
extern u16 opBackSpr;
extern u16 opContErrorEspId;

typedef struct OpWinSlot {
    /* 0x00 */ s16 winId;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 mesCopy;
    /* 0x08 */ char type[4];
} OpWinSlot; // sizeof 0xC

typedef struct OpEspSlot {
    /* 0x00 */ s16 espId;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 x;
    /* 0x08 */ s32 y;
    /* 0x0C */ f32 scaleX;
    /* 0x10 */ f32 scaleY;
    /* 0x14 */ char unk_14[8];
} OpEspSlot; // sizeof 0x1C

extern OpWinSlot opWinSlot[];
extern OpEspSlot opEspSlot[];

typedef struct OpModelSlot {
    /* 0x00 */ s16 modelId;
    /* 0x02 */ s16 motionId;
    /* 0x04 */ s32 pos[3];
    /* 0x10 */ Vec scale;
    /* 0x1C */ Vec rot;
    /* 0x28 */ char unk_28[4];
} OpModelSlot; // sizeof 0x2C

extern OpModelSlot opModelSlot[];

void opCameraApply(void);

void opModelKillAll(void);

void opSprKillAll(void);

void opSprDispOff(s32);

void opSprDispOn(s32);

void opDemoCreate(void);
void opObjectInit(void);

void opObjectInit(void);
void opTitleCreate(void);

void opSprSlotInit(void);
void opModelSlotInit(void);
void opWinTblInit(void);

void opWinKillAll(void);
void opShakeKill(void);
void opContErrorKill(void);
void opDemoObjKillAll(void);
void opWipeKill(s32);

void opEspKill(void);
void opAnimKill(s32);

void espTPLvlSet(u16, s16);

void espAttrSet(u16, u16);

void espAttrReset(u16, u16);

void espPriSet(u16, s32);

void Hu3DMotionAttrChange(s16, s16, s16);

void HuWinDispOn(s16);

void HuWinDispOff(s16);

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

void opWinCreate(s32, s32, s32, s32, s32, s32, s32);

void opEspCreate(s32, s16);

extern Vec opCamera[3];

void opDemoObjKill(s32);

void opModelKill(s32);

void opSprKill(s32);

extern Process *opMainProc;
void opEventInit(void);
void opDemoMain(void);

extern Process *opMainProc;
void opEventInit(void);
void opTitleMain(void);

void opTitleSprMain(void);

void opDemoEvent(void);

typedef struct OpDemoObj {
    /* 0x00 */ s32 active;
    /* 0x04 */ char unk_04[8];
    /* 0x0C */ u8 color[4];
    /* 0x10 */ s16 model;
    /* 0x12 */ char unk_12[0x2A];
} OpDemoObj; // sizeof 0x3C

extern OpDemoObj opDemoObj[];

typedef struct OpSwirlParticle {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 life;
    /* 0x08 */ f32 size;
    /* 0x0C */ Vec pos;
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 radiusSpeed;
    /* 0x20 */ f32 radius;
    /* 0x24 */ f32 angleSpeed;
    /* 0x28 */ f32 dirY;
    /* 0x2C */ f32 dirXZ;
} OpSwirlParticle; // size 0x30

typedef struct OpSwirlWork {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ u16 frame;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ f32 duration;
    /* 0x0C */ f32 totalAngle;
    /* 0x10 */ f32 maxRadius;
    /* 0x14 */ f32 lifeStep;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ Vec center;
    /* 0x28 */ char unk28[0x30];
    /* 0x58 */ OpSwirlParticle *particles;
} OpSwirlWork;

void opWinKill(s32);

s32 GMesStrConvertCall(void *, void *);

typedef struct OpeningSprSlot {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 id;
} OpeningSprSlot;
extern OpeningSprSlot HuTexAnimCharSlot[];
extern OpeningSprSlot HuCharTexAnimTbl[];

void opCameraStop(void);
void opCameraMain(void);

extern Vec opCameraEyeDefault;
extern Vec opCameraTargetDefault;
extern Vec opCameraUpDefault;
extern s8 pauseInfoDispF;
void Hu3DFrameStepSet(f32);

// Set up the object manager, cameras and light.
void opObjectInit(void) {
    Vec pos;
    Vec target;
    Vec up;

    omInitObjMan(0x20, 8);
    HmfSprInit(8);
    omSysObjInit();
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    pos = opCameraEyeDefault;
    target = opCameraTargetDefault;
    up = opCameraUpDefault;
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 41.0f, 80.0f, 8000.0f);
    Hu3DCamSetPositionOrientation(0, &pos, &target, &up);
    Hu3DFrameStepSet(1.0f);
    HuAudSeqStop();
    pfInit();
    HuWinInit();
    HmfLightMaxSet(2);
    HmfLightColorSet(0, 0x80, 0x80, 0x80);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightDirSet(1, 0.0f, 64.0f, 192.0f);
    pauseInfoDispF = 0;
}

// Event 0: the title screen.
void opTitleObjectSetup(void) {
    opObjectInit();
    opTitleCreate();
}

// Event 1: the story told when Story Mode starts (called from storycall), with sound and message
// windows. The steps are the same as in opDemoObjectSetup.
void opIntroObjectSetup(void) {
    opObjectInit();
    opDemoCreate();
}

// Event 2: the opening demo shown after the boot logos (called from boot). It has its own music,
// leaves out most sound effects and does not wait for the player at the messages.
void opDemoObjectSetup(void) {
    opObjectInit();
    opDemoCreate();
}
