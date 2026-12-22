#include "common.h"
#include "game/vibrator.h"
#include "filesel.h"
void filesel_AnimFadeUpdate(void);
void filesel_AnimPulseUpdate(void);
void filesel_KeyPosGet(s32, s32, s32, s16 *, s16 *);

typedef struct FileselObjEntry {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ char unk_0C[0x18];
} FileselObjEntry; // sizeof 0x24

typedef struct UnkFileSelect {
    u8 unk_00;
    u8 unk_01[0xB];
    char unk_0C[0x78];
} UnkFileSelect; // sizeof 0x84


#define UNK_VALUE 0x91

typedef struct UnkFileSelect2 {
    s16 unk_00;
    u32 unk_04; // can be messageID or message pointer
    void *unk_08;
} UnkFileSelect2;


typedef struct UnkFileSelect3 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 x;
    /* 0x08 */ s32 y;
    /* 0x0C */ f32 scaleX;
    /* 0x10 */ f32 scaleY;
    /* 0x14 */ char unk_14[8];
} UnkFileSelect3; // sizeof 0x1C

typedef struct UnkFileSelect4 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 pos[3];
    /* 0x10 */ Vec scale;
    /* 0x1C */ Vec rot;
    /* 0x28 */ char unk_28[4];
} UnkFileSelect4; // sizeof 0x2C

void filesel_WinMesSet(s32, u32);
void HuMemDelayedFree(s32);

extern u16 D_800D1244_main;
extern UnkFileSelect2 filesel_WinTbl[];
extern s16 filesel_SprResTbl[];
extern s16 filesel_BackSprRes;
extern u16 filesel_BackSpr;
extern UnkFileSelect3 filesel_SprTbl[];
extern UnkFileSelect4 filesel_ModelTbl[];

void filesel_SprFree(s32);
void filesel_SprDispOnExec(s32);
void filesel_SprDispOffExec(s32);

void filesel_SprTblInit(void);
void filesel_ModelTblInit(void);
void filesel_WinTblInit(void);

void filesel_SprCreate(s32, s32);

void filesel_SprKill(void);
void filesel_SprResKill(s32);

void espDispOn(u16);

void espDispOff(u16);

void espTPLvlSet(u16, s16);

void espAttrSet(u16, u16);

void espAttrReset(u16, u16);

void espPriSet(u16, s32);

void Hu3DMotionAttrChange(s16, s16, s16);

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

void filesel_ModelKill(s32);





s32 GMesStrConvertCall(void *, void *);

void filesel_SprBankSet(s32, u16, u16);
void filesel_SprAttrSet(s32, u16);


extern s8 D_800D2132_main;
void Hu3DFrameStepSet(f32);

// Set up the camera, lights and object manager
void filesel_SceneSetup(void) {
    Vec pos;
    Vec target;
    Vec up;

    omInitObjMan(0x40, 0x20);
    HmfSprInit(0x20);
    omSysObjInit();
    omCameraInit(1);
    pos = filesel_CameraStartPos;
    target = filesel_CameraStartTarget;
    up = filesel_CameraStartUp;
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 41.0f, 80.0f, 8000.0f);
    Hu3DCamSetPositionOrientation(0, &pos, &target, &up);
    Hu3DFrameStepSet(1.0f);
    HuAudSeqStop();
    pfInit();
    HuWinInit();
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0x80, 0x80, 0x80);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(1, 0.0f, 64.0f, 192.0f);
    D_800D2132_main = 0;
}

// Start file select
void filesel_OvlEntry0(void) {
    filesel_StartF = 0;
    filesel_SceneSetup();
    filesel_Start();
}
