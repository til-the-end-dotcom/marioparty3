#include "common.h"

extern Vec option_MainProc1Data1;
extern Vec option_MainProc1Data2;
extern Vec option_MainProc1Data3;
extern Vec option_MainProc1Data4;
extern Vec option_MainProc1Data5;
extern Vec option_MainProc1Data6;
extern Vec option_MainProc1Data7;
extern Vec option_MainProc1Data8;
extern Vec option_MainProc1Data9;
extern Vec option_MainProc1Data10;
extern Vec option_MainProc1Data11;
extern Vec option_MainProc1Data12;
extern Vec option_MainProc1Data13;
extern Vec option_MainProc1Data14;
extern Vec option_MainProc1Data15;
extern Vec option_MainProc1Data16;
extern Vec option_MainProc1Data17;
extern Vec option_MainProc1Data18;
extern Vec option_MainProc1Data19;
extern Vec option_MainProc1Data20;
extern Vec option_MainProc1Data21;
extern Vec option_MainProc1Data22;
void option_CameraRotate(Vec *, Vec *, Vec *);
void option_CameraEaseStart(Vec *, Vec *, s32);
u32 option_SoundMenuShow(void);
void option_FollowStart(s32, s32);
void option_Scene1Create(void);
void option_SceneModelMotionShift(s32, s32, s32, s32, s32);

typedef struct OptRecKinds {
    u8 v[10];
} OptRecKinds;
typedef struct OptRecGames {
    s8 v[10];
} OptRecGames;
typedef struct OptRecMsgs {
    s32 v[10];
} OptRecMsgs;
extern OptRecKinds option_RecordPageShowData1;
extern OptRecGames option_RecordPageShowData2;
extern OptRecMsgs option_RecordPageShowData3;
u16 GWMgRecordGet(s16);
void espScaleSet(u16, f32, f32);

extern Vec option_CameraPoint;

typedef struct OptionObjCtl {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s32 arg;
} OptionObjCtl;

extern OptionObjCtl option_Voice;
extern s16 option_SprResTbl[];
extern s16 option_BackSprRes;
extern u16 option_BackSpr;
extern omObjData *option_CameraMove;

typedef struct UnkOption0C {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ char unk_08[4];
} UnkOption0C; // sizeof 0xC

typedef struct UnkOption1C {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 x;
    /* 0x08 */ s32 y;
    /* 0x0C */ f32 scaleX;
    /* 0x10 */ f32 scaleY;
    /* 0x14 */ char unk_14[8];
} UnkOption1C; // sizeof 0x1C

extern UnkOption0C option_WinTbl[];
extern UnkOption1C option_SprTbl[];

typedef struct UnkOption2C {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 pos[3];
    /* 0x10 */ Vec scale;
    /* 0x1C */ Vec rot;
    /* 0x28 */ char unk_28[4];
} UnkOption2C; // sizeof 0x2C

extern UnkOption2C option_ModelTbl[];

s16 option_ModelIdGet(s32);
s16 option_MotionIdGet(s32);

void option_SprDispOnExec(s32);

void option_SprDispOffExec(s32);

void option_SprPosSet(s32, s32, s32);

void option_SprTPLvlSetB(s32, u16);

void option_MotionCreate(s32, s32, s32);

void option_SprFree(s32);

void option_ModelDispOff(s32);

void option_ModelDispOn(s32);

void option_ModelPosGet(s32, f32 *, f32 *, f32 *);

void option_ModelRotSet(s32, f32, f32, f32);

void option_ModelAttrSet(s32, s32);

void option_ModelMotionSet(s32, s32);

void option_ModelMotionTimeSet(s32, s32);

void option_ModelMotionWait(s32);

void option_ModelMotionChange(s32, s32, u16);

void option_SprPosGet(s32, s32 *, s32 *);

void option_WinKill(s32);

void option_WinMesSet(s32, u32);

void option_WinDispOn(s32);

void option_WinDispOff(s32);

void option_WinMesWait(s32);

void option_SceneSetup(void);
void option_Start1(void);

void option_Start2(void);

void option_Start3(void);

void option_FollowInit(void);

void option_CameraStateInit(void);
void option_LibInit(void);

void option_SprTblInit(void);
void option_ModelTblInit(void);
void option_WinTblInit(void);

void option_SprCreate(s32, s32);

void option_WinChoiceGet(s32, s32, s32);

void option_CameraModelStop(void);
void option_SprFreeAll(void);
void option_ModelKillAll(void);
void option_WinKillAll(void);

void option_SprPriSet(s32, u16);

void option_SprKill(void);
void option_SprResKill(s32);

void espDispOn(u16);

void espDispOff(u16);

void espAttrSet(u16, u16);

void espAttrReset(u16, u16);

void HuWinDispOn(s16);

void HuWinDispOff(s16);

void espPriSet(u16, s32);

void espTPLvlSet(u16, s16);

void espPosSet(u16, s16, s16);


u16 ModelRead3(s32, s32);
void Hu3DModelPosSet(s16, f32, f32, f32);
void Hu3DModelRotSet(s16, f32, f32, f32);
void Hu3DModelScaleSet(s16, f32, f32, f32);

void Hu3DModelAttrChange(s16, s32, s32);

void Hu3DMotionShiftSet(s16, s16, s16, s16, s16);

void Hu3DMotionSpeedSet(s16, f32);

void espAnimTypeSet(u16, s32);
void espAnimFrameSet(u16, s32, s32);

void option_ModelKill(s32);

omObjData *option_CameraPanStart(Vec *pos, Vec *target, s32 time);
void option_CameraArcUpdate(omObjData *);
extern s32 option_CameraArcDir;

void option_CameraSwingUpdate(omObjData *);

void option_WinCreate(s32, s32, s32, s32, s32, s32, s32);

extern s32 option_RumbleTimer;
void option_RumbleUpdate(omObjData *);

extern Process *option_MainProcess;
void option_MainProc1(void);

void option_MainProc2(void);

void option_MainProc3(void);

extern Vec option_CameraVecs[3];

typedef struct OptionObjSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk_04[0x28];
} OptionObjSlot; // sizeof 0x2C

extern OptionObjSlot option_FollowObjs[2];

void Hu3DCamMotionApply(s32);

typedef struct OptionPair {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 counter;
} OptionPair;
extern OptionPair option_CursorBobState;

void option_MenuCursorPosGetB(s32, s32 *, s32 *);
void option_CursorBob(s32);

typedef struct OptionCameraState {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ char unk04[0x24];
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ s16 unk34;
    /* 0x36 */ char unk36[2];
    /* 0x38 */ s32 unk38;
} OptionCameraState;
extern OptionCameraState option_CameraState;

s32 GMesStrConvertCall(void *, void *);

void HuSndSeStateGet(s32);
void option_VoiceWait(omObjData *);

extern OvlEntrypoint option_OvlEvtTbl[];

// Options and data screens entry point.
void option_OvlEntry(void) {
    ovlEventCall(option_OvlEvtTbl, omovlevtno);
}
