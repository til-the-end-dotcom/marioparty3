#include "common.h"

extern Vec option_Screen1ViewPos1;
extern Vec option_Screen1ViewTarget1;
extern Vec option_Screen1ViewPos2;
extern Vec option_Screen1ViewTarget2;
extern Vec option_Screen1ViewPos3;
extern Vec option_Screen1ViewTarget3;
extern Vec option_Screen1ViewPos4;
extern Vec option_Screen1ViewTarget4;
extern Vec option_Screen1StartPos;
extern Vec option_Screen1StartTarget;
extern Vec option_Screen1Up;
extern Vec option_Screen1Point1;
extern Vec option_Screen1Point2;
extern Vec option_Screen1Point3;
extern Vec option_Screen1Point4;
extern Vec option_Screen1Point5;
extern Vec option_Screen1Point6;
extern Vec option_Screen1Point7;
extern Vec option_Screen1Point8;
extern Vec option_Screen1Point9;
extern Vec option_Screen1Point10;
extern Vec option_Screen1Point11;
void option_CameraRotate(Vec *, Vec *, Vec *);
void option_CameraEaseStart(Vec *, Vec *, s32);
u32 option_HallMenuRun(void);
void option_FollowStart(s32, s32);
void option_HallSceneCreate(void);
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
extern OptRecKinds option_RecordKinds;
extern OptRecGames option_RecordGames;
extern OptRecMsgs option_RecordMesIds;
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

typedef struct OptionWin {
    /* 0x00 */ s16 win;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 mesCopy;
    /* 0x08 */ char type[4];
} OptionWin; // sizeof 0xC

typedef struct OptionSprState {
    /* 0x00 */ s16 sprId;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 x;
    /* 0x08 */ s32 y;
    /* 0x0C */ f32 scaleX;
    /* 0x10 */ f32 scaleY;
    /* 0x14 */ char unk_14[8];
} OptionSprState; // sizeof 0x1C

extern OptionWin option_WinTbl[];
extern OptionSprState option_SprTbl[];

typedef struct OptionModel {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 motion;
    /* 0x04 */ s32 pos[3];
    /* 0x10 */ Vec scale;
    /* 0x1C */ Vec rot;
    /* 0x28 */ char unk_28[4];
} OptionModel; // sizeof 0x2C

extern OptionModel option_ModelTbl[];

s16 option_ModelIdGet(s32);
s16 option_MotionIdGet(s32);

void option_SprDispOnExec(s32);

void option_SprDispOffExec(s32);

void option_SprPosSet(s32, s32, s32);

void option_SprTPLvlSetB(s32, u16);

void option_MotionCreate(s32, s32, s32);

void option_SprFree(s32);

void option_ModelDispOn(s32);

void option_ModelDispOff(s32);

void option_ModelPosGet(s32, f32 *, f32 *, f32 *);

void option_ModelRotSet(s32, f32, f32, f32);

void option_ModelAttrSet(s32, s32);

void option_ModelMotionAttrReset(s32, s32);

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
void option_HallStart(void);

void option_SoundRoomStart(void);

void option_RecordRoomStart(void);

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
void option_HallProc(void);

void option_SoundRoomProc(void);

void option_RecordRoomProc(void);

extern Vec option_CameraVecs[3];

typedef struct OptionObjSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk_04[0x28];
} OptionObjSlot; // sizeof 0x2C

extern OptionObjSlot option_FollowObjs[2];

void Hu3DCamMotionApply(s32);

typedef struct OptionCursorHome {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ s32 unused;
    /* 0x0C */ s32 counter;
} OptionCursorHome;
extern OptionCursorHome option_CursorBobState;

void option_SoundRoomCursorPosGet(s32, s32 *, s32 *);
void option_CursorBob(s32);

typedef struct OptionCameraState {
    /* 0x00 */ s32 proc;
    /* 0x04 */ char savedView[0x24];
    /* 0x28 */ f32 fov;
    /* 0x2C */ f32 near;
    /* 0x30 */ f32 far;
    /* 0x34 */ s16 model;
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
