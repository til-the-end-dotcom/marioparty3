#include "common.h"
extern u8 D_800D09A8_main;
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
omObjData *option_CameraEaseStart(Vec *, Vec *, s32);
u32 option_SoundMenuShow(void);
void option_FollowStart(s32, s32);
void option_Scene1Create(void);
void option_SceneModelMotionShift(s32, s32, s32, s32, u16);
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
typedef struct OptionSprite {
    /* 0x00 */ s16 id;
} OptionSprite; // sizeof 0x02

extern OptionSprite option_SprResTbl[];
extern s16 option_BackSprRes;
extern u16 option_BackSpr;
typedef struct OptionCamMove {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec target;
    /* 0x1C */ Vec pos2;
    /* 0x28 */ Vec target2;
    /* 0x34 */ s32 time;
    /* 0x38 */ s32 duration;
} OptionCamMove;
extern OptionCamMove option_CameraMove;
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
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ char unk_19[3];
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
void option_SceneSetup(void);
void option_Start2(void);
void option_SceneSetup(void);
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
void option_SprKill(s32);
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
void option_ModelKill(s32);
omObjData *option_CameraPanStart(Vec *pos, Vec *target, s32 time);
void option_CameraArcUpdate(omObjData *);
extern s32 option_CameraArcDir;
void option_CameraSwingUpdate(omObjData *);
void option_WinCreate(s32, u32, s16, s16, s16, s16, s16);
extern s32 option_RumbleTimer;
void option_RumbleUpdate(omObjData *);
extern Process *option_MainProcess;
void option_MainProc1(void);
extern Process *option_MainProcess;
void option_MainProc2(void);
extern Process *option_MainProcess;
void option_MainProc3(void);
extern Vec option_CameraVecs[3];
typedef struct OptionObjSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk_04[0x28];
} OptionObjSlot; // sizeof 0x2C
extern OptionObjSlot option_FollowObjs[2];
typedef struct OptionModelTurn {
    /* 0x00 */ Vec unk00;
    /* 0x0C */ Vec unk0C;
    /* 0x18 */ Vec unk18;
    /* 0x24 */ s32 model;
    /* 0x28 */ omObjData *obj; // same as option_FollowObjs[].obj
} OptionModelTurn;             // sizeof 0x2C
extern OptionModelTurn option_Follow[2];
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
s32 HuSndSeStateGet(s32);
void option_VoiceWait(omObjData *);
extern Vec option_SceneSetupData1;
extern Vec option_SceneSetupData2;
extern Vec option_SceneSetupData3;
extern s8 D_800D2132_main;
void Hu3DFrameStepSet(f32);
void option_CameraModelProc(void);
s32 option_CameraGet(Vec *, Vec *, Vec *);
typedef struct OptionUpCam {
    char unk00[8];
    Vec pos;
    Vec at;
} OptionUpCam;
extern s16 option_CameraStored;
void option_CameraMoveUpdate(omObjData *);
#define OPT_MOVE (&option_CameraMove)
void option_CameraPanUpdate(omObjData *);
void option_CameraEaseUpdate(omObjData *);
void option_AngleBlendA(Vec *, Vec *, f32, Vec *);
void option_AngleBlendB(Vec *, Vec *, f32, Vec *);
s32 func_800465E8_main(void);
void func_800465F4_main(s32);
void option_ItemScreenPosGet(s32, s32);
s32 option_StickButtonsGet(s32);
s32 option_ViewSelect(s32, s32);
s32 option_ViewMoveInput(s32, s32);
omObjData *option_CameraArcStartA(Vec *, Vec *, s32);
void option_ScreenPosGet(f32, f32, f32, s32 *, s32 *);
extern Vec option_SoundMenuShowData1[];
void option_ProjectPoint(Vec *, Vec *, Vec *, f32, Vec *, f32 *, f32 *);
void option_SprPosSetB(s32, s32, s32);
void option_SprPosSetB(s32, s32, s32);
extern Vec option_ViewMoveInputData1[];
extern Vec option_ViewMoveInputData2;
extern Vec option_ViewMoveInputData3;
extern Vec option_ViewMoveInputData4;
extern Vec option_ViewMoveInputData5[];
extern Vec option_ViewMoveInputData6[];
extern Vec option_ViewMoveInputData7[];
extern Vec option_ViewMoveInputData8[];
void option_ScreenPosGet(f32, f32, f32, s32 *, s32 *);
void option_ScreenPosGetFrom(Vec *, Vec *, Vec *, f32, f32, f32, s32 *, s32 *);
s32 option_StickButtonsGet(s32);
s32 option_RoomItemExec(s32, s32);
s32 option_RoomMoveInput(s32, s32);
void option_MenuCursorSet(s32, s32);
extern Vec option_MenuLoop2Data1[];
extern Vec option_MenuLoop2Data2[];
s32 option_MenuLoop2(void);
void option_Scene2Kill(void);
void option_RumbleStart(void);
extern Vec option_MainProc2Data1;
extern Vec option_MainProc2Data2;
extern Vec option_MainProc2Data3;
extern Vec option_MainProc2Data4;
extern Vec option_RoomMoveInputData1[];
void option_SprMove(s32, s32, s32, s32, s32, s32);
void option_CursorPosGet(s32 arg0, s32 *arg1, s32 *arg2);
void option_HelpWinMesSet(s32 arg0, u32 arg1);
void option_SceneModelDispOff(s32 arg0);
void option_SceneModelDispOn(s32 arg0);
void option_CursorDispOff(s32 arg0);
void option_HelpWinDispOff(s32 arg0);
void option_CursorDispOn(s32 arg0);
void option_HelpWinDispOn(s32 arg0);
extern Vec option_RoomStateInputData1[];
extern Vec option_RoomStateInputData2[];
extern Vec option_RoomStateInputData3;
extern Vec option_RoomStateInputData4;
extern Vec option_RoomStateInputData5;
extern Vec option_RoomStateInputData6;
void option_RecordPagesA(s32, s16, s16);
void option_RecordPagesB(s32, s16, s16);
s16 option_SceneModelIdGet(s32);
s32 option_StickButtonsGet(s32);
extern Vec option_MenuLoop3Data1[];
s32 option_MenuLoop3(void);
void option_Scene3Create(void);
void option_Scene3Kill(void);
void option_RumbleStart(void);
omObjData *option_CameraPanStart(Vec *, Vec *, s32);
extern Vec option_MainProc3Data1;
extern Vec option_MainProc3Data2;
typedef struct SoundTestEntry {
    /* 0x00 */ s32 msg;
    /* 0x04 */ s16 fx;
} SoundTestEntry; // sizeof 0x8
typedef struct SoundTestPage {
    /* 0x00 */ s32 title;
    /* 0x04 */ SoundTestEntry entry[9];
} SoundTestPage; // sizeof 0x4C
typedef struct MusicTestTable {
    SoundTestPage page[12];
} MusicTestTable;
extern const MusicTestTable option_ListMenuBData1;
extern u16 D_800D1244_main;
void option_CursorSlide(s32, s32, s32, s32, s32);
s32 option_MinigameCount(void);
s32 option_ButtonsGet(s32 arg0);
s16 option_SceneModelIdGet(s32 arg0);
typedef struct SoundTestTable {
    SoundTestPage page[15];
} SoundTestTable;
extern const SoundTestTable option_ListMenuAData1;
void option_VoiceStop(void);
s32 option_VoiceCheck(void);
omObjData *option_VoicePlay(s32 arg);
s32 MgStoryRankTotalGet(s32);
s32 option_CameraGet(Vec *, Vec *, Vec *);
void option_SceneModelPosGet(s32, f32 *, f32 *, f32 *);
void option_SceneModelRotSet(s32, f32, f32, f32);
f32 option_AngleOfVec(f32, f32);
void option_FollowUpdate(omObjData *);
typedef struct OptionDebugCam {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec at;
    /* 0x20 */ Vec up;
} OptionDebugCam;

// Clear the sprite, model and window tables.
void option_LibInit(void) {
    option_SprTblInit();
    option_ModelTblInit();
    option_WinTblInit();
}

// Clear the sprite table.
void option_SprTblInit(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        option_SprResTbl[i].id = -1;
        option_SprTbl[i].unk_00 = -1;
        option_SprTbl[i].x = option_SprTbl[i].y = 0;
        option_SprTbl[i].scaleX = option_SprTbl[i].scaleY = 0.0f;
        option_SprTbl[i].unk_14 = 0.0f;
        option_SprTbl[i].unk_18 = 0xFF;
    }
}

// Get the loaded sprite resource of a slot.
s16 option_SprResIdGet(s32 arg0) {
    return option_SprResTbl[arg0].id;
}

// Get the sprite of a slot.
s16 option_SprIdGet(s32 arg0) {
    return option_SprTbl[arg0].unk_00;
}

// Load a sprite file into a resource slot.
void option_SprResLoad(s32 arg0, s32 arg1) {
    option_SprResTbl[arg0].id = espFileLoad(arg1);
}

// Free a sprite resource slot.
void option_SprResKill(s32 index) {
    if (option_SprResTbl[index].id != -1) {
        HuSprKill(option_SprResTbl[index].id);
    }
    option_SprResTbl[index].id = -1;
}

// Create a sprite from a resource slot, at the screen center.
void option_SprCreate(s32 index, s32 sprite) {
    option_SprTbl[index].unk_00 = InitEspriteSlot(option_SprResTbl[(s16)sprite].id, 0, 0);
    option_SprPosSet(index, 160, 120);
}

// Delete the sprite of a slot.
void option_SprKill(s32 index) {
    if (option_SprTbl[index].unk_00 != -1) {
        espKill(option_SprTbl[index].unk_00);
    }
    option_SprTbl[index].unk_00 = -1;
}

// Load a sprite file and create its sprite.
void option_SprLoadCreate(s32 arg0, s32 arg1) {
    option_SprResLoad(arg0, arg1);
    option_SprCreate(arg0, (s16)arg0);
}

// Load and create a sprite and set attribute 0x4000.
void option_SprLoadCreateAttr(s32 index, s32 arg1) {
    option_SprLoadCreate(index, arg1);
    espAttrSet(option_SprTbl[index].unk_00, 0x4000);
}

// Delete a sprite and free its file.
void option_SprFree(s32 arg0) {
    option_SprKill(arg0);
    option_SprResKill(arg0);
}

// Delete every sprite and free its file.
void option_SprFreeAll(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        option_SprFree(i);
    }
}

// Show the sprite of a slot.
void option_SprDispOnExec(s32 arg0) {
    espDispOn(option_SprTbl[arg0].unk_00);
}

// Hide the sprite of a slot.
void option_SprDispOffExec(s32 arg0) {
    espDispOff(option_SprTbl[arg0].unk_00);
}

// Show a sprite.
void option_SprDispOn(s32 arg0) {
    option_SprDispOnExec(arg0);
}

// Hide the sprite of a slot.
void option_SprDispOffExecB(s32 arg0) {
    option_SprDispOffExec(arg0);
}

// Move a sprite.
void option_SprPosSet(s32 arg0, s32 x, s32 y) {
    option_SprTbl[arg0].x = x;
    option_SprTbl[arg0].y = y;
    espPosSet(option_SprTbl[arg0].unk_00, x, y);
}

// Get the position of a sprite.
void option_SprPosGet(s32 arg0, s32 *x, s32 *y) {
    *x = option_SprTbl[arg0].x;
    *y = option_SprTbl[arg0].y;
}

// Set the size of a sprite.
void option_SprScaleSet(s32 arg0, f32 x, f32 y) {
    option_SprTbl[arg0].scaleX = x;
    option_SprTbl[arg0].scaleY = y;
    espScaleSet(option_SprTbl[arg0].unk_00, x, y);
}

// Set how solid a sprite is.
void option_SprTPLvlSetB(s32 arg0, u16 arg1) {
    espTPLvlSet(option_SprTbl[arg0].unk_00, (s16)arg1);
}

// Set attribute bits of a sprite.
void option_SprAttrSet(s32 arg0, u16 arg1) {
    espAttrSet(option_SprTbl[arg0].unk_00, arg1);
}

// Clear attribute bits of a sprite.
void option_SprAttrReset(s32 arg0, u16 arg1) {
    espAttrReset(option_SprTbl[arg0].unk_00, arg1);
}

// Set the draw priority of a sprite.
void option_SprPriSet(s32 arg0, u16 arg1) {
    espPriSet(option_SprTbl[arg0].unk_00, arg1);
}

// Set the animation and frame of a sprite.
void option_SprBankSet(s32 arg0, u16 arg1, u16 arg2) {
    espAnimTypeSet(option_SprTbl[arg0].unk_00, 1);
    espAnimFrameSet(option_SprTbl[arg0].unk_00, arg1, arg2);
}

// Clear the model table.
void option_ModelTblInit(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        option_ModelTbl[i].unk_00 = -1;
        option_ModelTbl[i].unk_02 = -1;
    }
}

// Load a model into a slot and reset its position.
void option_ModelCreate(s32 arg0, s32 arg1, s32 arg2) {
    s16 model = ModelRead3(arg1, arg2);

    option_ModelTbl[arg0].unk_00 = model;
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
}

// Load a motion into a slot.
void option_MotionCreate(s32 index, s32 dataNum, s32 motion) {
    void *data;

    if (motion == -1) {
        motion = 0x6AD;
    }
    data = DataRead(dataNum);
    option_ModelTbl[index].unk_02 = Hu3DMotionCreate(data, (s16)motion);
    DataClose(data);
}

// Free the model and motion of a slot.
void option_ModelKill(s32 i) {
    if (option_ModelTbl[i].unk_00 != -1) {
        Hu3DModelKill(option_ModelTbl[i].unk_00);
        option_ModelTbl[i].unk_00 = -1;
    }
    if (option_ModelTbl[i].unk_02 != -1) {
        Hu3DMotionKill(option_ModelTbl[i].unk_02);
        option_ModelTbl[i].unk_02 = -1;
    }
}

// Free every model and motion.
void option_ModelKillAll(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        option_ModelKill(i);
    }
}

// Get the model of a slot.
s16 option_ModelIdGet(s32 arg0) {
    return option_ModelTbl[arg0].unk_00;
}

// Get the motion of a slot.
s16 option_MotionIdGet(s32 arg0) {
    return option_ModelTbl[arg0].unk_02;
}

// Turn a model.
void option_ModelRotSet(s32 arg0, f32 x, f32 y, f32 z) {
    option_ModelTbl[arg0].rot.x = x;
    option_ModelTbl[arg0].rot.y = y;
    option_ModelTbl[arg0].rot.z = z;
    Hu3DModelRotSet(option_ModelTbl[arg0].unk_00, x, y, z);
}

// Move a model.
void option_ModelPosSet(s32 arg0, f32 x, f32 y, f32 z) {
    option_ModelTbl[arg0].pos[0] = x;
    option_ModelTbl[arg0].pos[1] = y;
    option_ModelTbl[arg0].pos[2] = z;
    Hu3DModelPosSet(option_ModelTbl[arg0].unk_00, x, y, z);
}

// Set the size of a model.
void option_ModelScaleSet(s32 arg0, f32 x, f32 y, f32 z) {
    option_ModelTbl[arg0].scale.x = x;
    option_ModelTbl[arg0].scale.y = y;
    option_ModelTbl[arg0].scale.z = z;
    Hu3DModelScaleSet(option_ModelTbl[arg0].unk_00, x, y, z);
}

// Get the position of a model.
void option_ModelPosGet(s32 arg0, f32 *x, f32 *y, f32 *z) {
    *x = option_ModelTbl[arg0].pos[0];
    *y = option_ModelTbl[arg0].pos[1];
    *z = option_ModelTbl[arg0].pos[2];
}

// Get the rotation of a model.
void option_ModelRotGet(s32 arg0, f32 *x, f32 *y, f32 *z) {
    *x = option_ModelTbl[arg0].rot.x;
    *y = option_ModelTbl[arg0].rot.y;
    *z = option_ModelTbl[arg0].rot.z;
}

// Get the size of a model.
void option_ModelScaleGet(s32 arg0, f32 *x, f32 *y, f32 *z) {
    *x = option_ModelTbl[arg0].scale.x;
    *y = option_ModelTbl[arg0].scale.y;
    *z = option_ModelTbl[arg0].scale.z;
}

// Show a model.
void option_ModelDispOn(s32 arg0) {
    Hu3DModelAttrChange(option_ModelTbl[arg0].unk_00, 4, 4);
}

// Hide a model.
void option_ModelDispOff(s32 arg0) {
    Hu3DModelAttrChange(option_ModelTbl[arg0].unk_00, 4, 0);
}

// Set the playback attribute of a model's motion.
void option_ModelAttrSet(s32 arg0, s32 arg1) {
    Hu3DMotionAttrChange(option_ModelTbl[arg0].unk_00, -1, arg1);
}

// Blend a model into another motion.
void option_ModelMotionShift(s32 arg0, s32 motion, s16 arg2, s16 arg3, s16 arg4) {
    Hu3DMotionShiftSet(option_ModelTbl[arg0].unk_00, option_ModelTbl[motion].unk_02, arg2, arg3, arg4);
}

// Start a motion on a model.
void option_ModelMotionSet(s32 arg0, s32 arg1) {
    Hu3DMotionAttrChange(option_ModelTbl[arg0].unk_00, arg1, 0);
}

// Set the motion speed of a model.
void option_ModelMotionSpeedSet(s32 arg0, f32 speed) {
    Hu3DMotionSpeedSet(option_ModelTbl[arg0].unk_00, speed);
}

// Jump to a frame of a model's motion.
void option_ModelMotionTimeSet(s32 index, s32 frame) {
    Hu3DMotionTimeSet(option_ModelTbl[index].unk_00, (u32)frame);
}

// Wait for a model's motion to end.
void option_ModelMotionWait(s32 index) {
    while (HmfModelData[option_ModelTbl[index].unk_00].unk40 != D_800CCF58_main[HmfModelData[option_ModelTbl[index].unk_00].unk02].unk02) {
        HuPrcVSleep();
    }
}

// Return whether a model's motion has ended.
s32 option_ModelMotionEndCheck(s32 index) {
    s16 model = option_ModelTbl[index].unk_00;

    if (HmfModelData[model].unk40 == D_800CCF58_main[HmfModelData[model].unk02].unk02) {
        return 1;
    }
    return 0;
}

// Change the motion of a model.
void option_ModelMotionChange(s32 index, s32 motion, u16 attr) {
    s16 model = option_ModelIdGet(index);
    s16 motionId = option_MotionIdGet(motion);

    Hu3DMotionSet(model, motionId);
    Hu3DMotionAttrChange(model, -1, attr);
}

// Show a full screen background picture.
void option_BackCreate(s32 fileId) {
    option_BackSprRes = espFileLoad(fileId);
    option_BackSpr = InitEspriteSlot(option_BackSprRes, 0, 0);
    espAttrSet(option_BackSpr, 0x4000);
    espPosSet(option_BackSpr, 160, 120);
}

// Remove the background picture.
void option_BackKill(void) {
    espKill(option_BackSpr);
    HuSprKill(option_BackSprRes);
}

// Copy a message out of the message data if it is a message number.
void *option_MesDup(void *data) {
    u8 buf[0x100];
    s32 size;
    void *copy;

    if ((u32)data > 0x80000000) {
        size = GMesStrConvertCall(buf, data);
        copy = HuMemAlloc(size);
        bcopy(buf, copy, size);
        return copy;
    }
    return data;
}

s16 option_WinType0Create(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
s16 option_WinType1Create(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
s16 option_WinType2Create(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
s16 option_WinHelpCreate(s32 arg0, s16 arg1, s16 arg2);
s16 option_WinHelpCreateB(s32 arg0, s16 arg1, s16 arg2);
s16 option_WinChoiceCreate(s32 arg0, s16 arg1, s16 arg2);
typedef s16 (*OptionDraw6)(u32, s16, s16, s16, s16, s16);
typedef s16 (*OptionDraw4)(u32, s16, s16, s16);
// Create a window of one of several types with its text.
void option_WinCreate(s32 idx, u32 data, s16 x, s16 y, s16 w, s16 h, s16 type) {
    u32 ptr;
    s16 id;

    switch (type) {
        case 1:
            ptr = option_MesDup(data);
            id = ((OptionDraw6)option_WinType1Create)(ptr, x, y, w, h, type);
            break;
        case 2:
            ptr = option_MesDup(data);
            id = ((OptionDraw6)option_WinType2Create)(ptr, x, y, w, h, type);
            break;
        case 3:
            ptr = option_MesDup(data);
            id = ((OptionDraw4)option_WinHelpCreate)(ptr, x, y, type);
            break;
        case 4:
            do {
                ptr = option_MesDup(data);
                id = ((OptionDraw4)option_WinHelpCreateB)(ptr, x, y, type);
            } while (0);
            break;
        case 5:
            ptr = option_MesDup(data);
            id = ((OptionDraw4)option_WinChoiceCreate)(ptr, x, y, type);
            break;
        case 0:
        default:
            ptr = option_MesDup(data);
            id = ((OptionDraw6)option_WinType0Create)(ptr, x, y, w, h, type);
            break;
    }
    if (ptr > 0x80000000) {
        option_WinTbl[idx].unk_04 = ptr;
    }
    option_WinTbl[idx].unk_00 = id;
}

// Create a message window.
s16 option_WinType0Create(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    s16 temp_v0;

    temp_v0 = HuWinCreate(arg1, arg2, arg3, arg4, 0, (s16)8);
    HuWinAttrChange(temp_v0, -1, 0x11);
    HuWinMesSpeedSet(temp_v0, 0);
    HuWinBGTPLvlSet(temp_v0, 0xFF);
    HuWinStub(temp_v0);
    HuWinPriSet(temp_v0, 1);
    HuWinPadMaskSet(temp_v0, 1);
    HuWinMesPalFirstSet(temp_v0, 0xC0, 0xC0, 0xC0);
    HuWinBGColSet(temp_v0, 0, 0x40, 0x40);
    HuWinMesColSet(temp_v0, 7);
    HuWinMesPalSet(temp_v0, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(temp_v0, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(temp_v0, 6, 0xFF, 0xFF, 0x40);
    HuWinMesClear(temp_v0);
    HuWinMesSet(temp_v0, arg0, -1, -1);
    return temp_v0;
}

// Create a message window of the second style.
s16 option_WinType1Create(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    s16 temp_v0;

    temp_v0 = HuWinCreate(arg1, arg2, arg3, arg4, 0, (s16)4);
    HuWinAttrChange(temp_v0, -1, 0x11);
    HuWinMesSpeedSet(temp_v0, 0);
    HuWinBGTPLvlSet(temp_v0, 0xFF);
    HuWinStub(temp_v0);
    HuWinPriSet(temp_v0, 1);
    HuWinPadMaskSet(temp_v0, 1);
    HuWinMesPalSet(temp_v0, 5, 0, 0xB0, 0xC0);
    HuWinMesPalSet(temp_v0, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(temp_v0, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(temp_v0, 6, 0xFF, 0xFF, 0x40);
    HuWinMesPalFirstSet(temp_v0, 0xC0, 0xC0, 0xC0);
    HuWinBGColSet(temp_v0, 0xFF, 0xFF, 0xFF);
    HuWinMesColSet(temp_v0, 1);
    HuWinMesClear(temp_v0);
    HuWinMesSet(temp_v0, arg0, -1, -1);
    return temp_v0;
}

// Create a message window of the third style.
s16 option_WinType2Create(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    s16 temp_v0;

    temp_v0 = HuWinCreate(arg1, arg2, arg3, arg4, 0, (s16)8);
    HuWinAttrChange(temp_v0, -1, 0x11);
    HuWinMesSpeedSet(temp_v0, 0);
    HuWinStub(temp_v0);
    HuWinPriSet(temp_v0, 1);
    HuWinPadMaskSet(temp_v0, 1);
    HuWinMesPalSet(temp_v0, 5, 0, 0xB0, 0xC0);
    HuWinMesPalSet(temp_v0, 7, 0xFF, 0xFF, 0xFF);
    HuWinMesPalSet(temp_v0, 0, 0, 0, 0);
    HuWinMesPalSet(temp_v0, 3, 0, 0, 0);
    HuWinMesPalSet(temp_v0, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(temp_v0, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(temp_v0, 6, 0xFF, 0xFF, 0x40);
    HuWinMesPalFirstSet(temp_v0, 0xC0, 0xC0, 0);
    HuWinBGColSet(temp_v0, 0xFF, 0xFF, 0xFF);
    HuWinMesColSet(temp_v0, 6);
    HuWinMesClear(temp_v0);
    HuWinMesSet(temp_v0, arg0, -1, -1);
    return temp_v0;
}

// Create a help window with colored button icons.
s16 option_WinHelpCreate(s32 arg0, s16 arg1, s16 arg2) {
    s16 temp_v0;

    temp_v0 = HuWinStyledCreate((s32)arg1, (s32)arg2, 0x13);
    HuWinMesPalSet(temp_v0, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(temp_v0, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(temp_v0, 6, 0xFF, 0xFF, 0x40);
    HuWinStyledOpen(temp_v0, 1);
    HuWinPadMaskSet(temp_v0, 1);
    HuWinMesSet(temp_v0, arg0, -1, -1);
    return temp_v0;
}

// Create a second style of help window.
s16 option_WinHelpCreateB(s32 arg0, s16 arg1, s16 arg2) {
    s16 temp_v0;

    temp_v0 = HuWinStyledCreate((s32)arg1, (s32)arg2, 0x14);
    HuWinMesPalSet(temp_v0, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(temp_v0, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(temp_v0, 6, 0xFF, 0xFF, 0x40);
    HuWinStyledOpen(temp_v0, 0);
    HuWinPadMaskSet(temp_v0, 1);
    HuWinMesSet(temp_v0, arg0, -1, -1);
    return temp_v0;
}

// Create a window with choices.
s16 option_WinChoiceCreate(s32 arg0, s16 arg1, s16 arg2) {
    s16 temp_v0;

    temp_v0 = HuWinStyledCreate((s32)arg1, (s32)arg2, 0x13);
    HuWinMesPalSet(temp_v0, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(temp_v0, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(temp_v0, 6, 0xFF, 0xFF, 0x40);
    HuWinPadMaskSet(temp_v0, 1);
    HuWinStyledOpen(temp_v0, 0);
    HuWinMesSet(temp_v0, arg0, -1, -1);
    return temp_v0;
}

// Clear the window table.
void option_WinTblInit(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        option_WinTbl[i].unk_00 = -1;
        option_WinTbl[i].unk_04 = 0;
    }
}

// Delete one window.
void option_WinKill(s32 i) {
    if (*(s32 *)option_WinTbl[i].unk_08 == 3) {
        HuWinStyledClose(option_WinTbl[i].unk_00, 1);
        HuWinStyledKill(option_WinTbl[i].unk_00);
    } else {
        HuWinDispOff(option_WinTbl[i].unk_00);
        HuWinKill(option_WinTbl[i].unk_00);
        option_WinTbl[i].unk_00 = -1;
    }
    if (option_WinTbl[i].unk_04 != 0) {
        HuMemDelayedFree(option_WinTbl[i].unk_04);
        option_WinTbl[i].unk_04 = 0;
    }
}

// Delete every window.
void option_WinKillAll(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (option_WinTbl[i].unk_00 != -1) {
            option_WinKill(i);
        }
    }
}

// Set the size of a window.
void option_WinScaleSet(s32 arg0, f32 arg1, f32 arg2) {
    HuWinScaleSet(option_WinTbl[arg0].unk_00, arg1, arg2);
}

// Move a window.
void option_WinPosSet(s32 arg0, f32 arg1, f32 arg2) {
    HuWinPosSet(option_WinTbl[arg0].unk_00, (s16)(s32)arg1, (s16)(s32)arg2);
}

// Show a window.
void option_WinDispOn(s32 arg0) {
    HuWinDispOn(option_WinTbl[arg0].unk_00);
}

// Hide a window.
void option_WinDispOff(s32 arg0) {
    HuWinDispOff(option_WinTbl[arg0].unk_00);
}

// Replace the text of a window.
void option_WinMesSet(s32 arg0, u32 arg1) {
    u32 temp_v0;

    HuWinMesClear(option_WinTbl[arg0].unk_00);
    if (option_WinTbl[arg0].unk_04 != 0) {
        HuMemDelayedFree(option_WinTbl[arg0].unk_04);
        option_WinTbl[arg0].unk_04 = 0;
    }

    temp_v0 = (u32)option_MesDup((void *)arg1);
    // pointer check
    if (temp_v0 > 0x80000000U) {
        option_WinTbl[arg0].unk_04 = temp_v0;
    }
    HuWinMesSet(option_WinTbl[arg0].unk_00, temp_v0, -1, -1);
}

// Set text that is inserted into a window's message.
void option_WinMesInsert(s32 arg0, s8 arg1, s32 arg2) {
    HuWinInsertMesSetStrip(option_WinTbl[arg0].unk_00, arg2, arg1);
}

// Wait for the choice made in a window.
void option_WinChoiceGet(s32 index, s32 arg1, s32 arg2) {
    HuWinChoiceWait(option_WinTbl[index].unk_00, arg1, arg2);
}

// Get the window of a slot.
s16 option_WinIdGet(s32 arg0) {
    return option_WinTbl[arg0].unk_00;
}

// Wait until a window has printed its text.
void option_WinMesWait(s32 index) {
    while (HuWinStatGet(option_WinTbl[index].unk_00) != 0) {
        HuPrcVSleep();
    }
}

// Wait until one of the given buttons is pressed.
void option_PadWait(s32 arg0) {
    do {
        HuPrcVSleep();
    } while (!(arg0 & *D_800D5558_main));
}

// Set the attribute of a window.
void option_WinAttrSet(s32 arg0, s16 arg1) {
    HuWinPriSet(option_WinTbl[arg0].unk_00, arg1);
}

typedef struct Option2DebugCam {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec at;
    /* 0x20 */ Vec up;
} Option2DebugCam;

// Debug: move a value or the camera with the controller and print it.
u16 option_DebugAdjust(s32 arg0) {
    char buf[256];
    Option2DebugCam *cam;

    HuPrcSleep(3);
    while (TRUE) {
        if (D_800D5558_main[0] & 0xD010) {
            sprintf(buf, "\n%d\n", arg0);
            break;
        }
        if (D_800D5558_main[0] & 0x2000) {
            cam = *(Option2DebugCam **)((u8 *)HmfModelData[gCameraList->unk4].hmf + 0xBC);
            sprintf(buf, "POS:%4.2f,%4.2f,%4.2f", cam->pos.x, cam->pos.y, cam->pos.z);
            print8(16, 180, buf);
            sprintf(buf, "A T:%4.2f,%4.2f,%4.2f", cam->at.x, cam->at.y, cam->at.z);
            print8(16, 190, buf);
            sprintf(buf, "U P:%4.2f,%4.2f,%4.2f", cam->up.x, cam->up.y, cam->up.z);
            print8(16, 200, buf);
        } else {
            sprintf(buf, "%d", arg0);
            print8(16, 220, buf);
        }
        HuPrcVSleep();
    }
    return D_800D5558_main[0];
}

// Move a sprite.
void option_SprPosSetB(s32 arg0, s32 arg1, s32 arg2) {
    option_SprPosSet(arg0, arg1, arg2);
}

// Set how solid a sprite is.
void option_SprTPLvlSetC(s32 arg0, s32 arg1) {
    option_SprTPLvlSetB(arg0, arg1);
}

// Clear the menu tables and the camera state.
void option_SceneStateInit(void) {
    option_LibInit();
    option_CameraStateInit();
}

void HuCharTexAnimTimeSet(s16, s32, s32, s32, f32);
void option_CameraModelStart(s16, f32);
void option_CameraPointSet(f32, f32, f32);
void option_CameraFovSet(f32);
void option_ModelLoadA(s32 index, s32 dataNum, f32 x, f32 y, f32 z);
void option_MotionLoad(s32 arg0, s32 arg1, s32 arg2);
void option_ModelLoadC(s32 index, s32 dataNum, f32 x, f32 y, f32 z);
void option_CursorCreate(void);
extern const Vec option_Scene1CreateData1;
extern const Vec option_Scene1CreateData2;

// Create the models of the first screen.
void option_Scene1Create(void) {
    Vec pos;
    Vec at;
    Vec v0;
    Vec v1;
    Vec up;
    s16 model;

    option_ModelLoadC(0, 0xE0004, 0.0f, 0.0f, 0.0f);
    option_ModelLoadA(1, 0xE0007, 0.0f, 0.0f, 0.0f);
    option_ModelLoadA(3, 0xE0009, 0.0f, 0.0f, 0.0f);
    option_ModelLoadA(4, 0xE000A, 0.0f, 0.0f, 0.0f);
    option_ModelAttrSet(4, 2);
    option_MotionLoad(6, 0xE0005, 1);
    option_MotionLoad(7, 0xE0006, 1);
    option_ModelLoadA(9, 0xA0000, -385.0f, -6.25f, -500.0f);
    option_ModelScaleSet(9, 0.75f, 0.75f, 0.75f);
    option_ModelAttrSet(9, 2);
    option_ModelLoadA(10, 0xA0000, 385.0f, -6.25f, -500.0f);
    option_ModelScaleSet(10, 0.75f, 0.75f, 0.75f);
    option_ModelAttrSet(10, 2);
    HuCharTexAnimLoad(option_SceneModelIdGet(9), 0, 10, 0xA002A);
    model = option_SceneModelIdGet(10);
    HuCharTexAnimLoad(model, 0, 10, 0xA002A);
    HuCharTexAnimTimeSet(model, 0, 10, 1, 0.0f);
    option_MotionLoad(0xB, 0xA001D, 1);
    option_MotionLoad(0xC, 0xA001E, 1);
    option_MotionLoad(0xD, 0xA001D, 1);
    option_MotionLoad(0xE, 0xA001E, 1);
    option_MotionLoad(0xF, 0xA0001, 1);
    option_ModelLoadA(0x14, 9, -385.0f, 0.049999997f, -500.0f);
    option_ModelLoadA(0x15, 9, 385.0f, 0.049999997f, -500.0f);
    option_CameraModelStart(option_SceneModelIdGet(0), 68.0f);
    option_CameraPointSet(68.0f, 45.0f, 3200.0f);
    option_CameraFovSet(68.0f);
    pos = option_Scene1CreateData1;
    at = option_Scene1CreateData2;
    option_CameraGet(&v0, &v1, &up);
    option_CameraRotate(&pos, &at, &up);
    option_CursorCreate();
}

// Delete the first screen's models, sprites and windows.
void option_Scene1Kill(void) {
    option_CursorKill();
    option_CameraModelStop();
    option_ModelKillAll();
    option_SprFreeAll();
    option_WinKillAll();
}

const Vec option_Scene1CreateData1 = { 0.0f, 271.19f, 841.11f };

const Vec option_Scene1CreateData2 = { 0.0f, 228.72f, -550.0f };

void option_CameraModelStart(s16, f32);
void option_CameraFovSet(f32);
void HmfAnimFlagSet(s16, s32, s32);
void option_ModelLoadA(s32 index, s32 dataNum, f32 x, f32 y, f32 z);
void option_ModelLoadB(s32 index, s32 dataNum, f32 x, f32 y, f32 z);
void option_MotionLoad(s32 arg0, s32 arg1, s32 arg2);
void option_ModelLoadC(s32 index, s32 dataNum, f32 x, f32 y, f32 z);
void option_CursorCreate(void);
void option_SceneModelAttrSet(s32 arg0, s32 arg1);
void option_SceneModelMotionSet(s32 arg0, s32 arg1);
void option_SceneModelFrameSet(s32 arg0, s32 arg1);
void option_SceneModelMotionChange(s32 arg0, s32 arg1, s32 arg2);
extern const Vec option_Scene2CreateData1;
extern const Vec option_Scene2CreateData2;

// Create the models of the second screen.
void option_Scene2Create(void) {
    Vec pos;
    Vec at;
    Vec v0;
    Vec v1;
    Vec up;
    s16 model;
    void *data;

    option_ModelLoadC(0, 0xE000D, 0.0f, 0.0f, 0.0f);
    option_ModelLoadA(1, 0xE000E, 0.0f, 0.0f, 0.0f);
    option_ModelLoadB(2, 0xE0010, -250.0f, 0.0f, -401.15002f);
    option_ModelRotSet(2, 0.0f, 10.0f, 0.0f);
    model = option_SceneModelIdGet(2);
    data = DataRead(0xE0020);
    HmfAnimFlagSet(HmfAnimCreate(HmfModelData[model].hmf, data, 0, "oumu0_1_DEF"), 1, 0);
    DataClose(data);
    Hu3DModelRemakeStatic(model);
    HmfAnimHide(HmfModelData[model].hmf);
    option_ModelLoadB(3, 0xE0013, 250.0f, 0.0f, -401.15002f);
    option_ModelRotSet(3, 0.0f, -11.0f, 0.0f);
    model = option_SceneModelIdGet(3);
    data = DataRead(0xE0021);
    HmfAnimFlagSet(HmfAnimCreate(HmfModelData[model].hmf, data, 0, "tranpet_DEF"), 1, 0);
    DataClose(data);
    data = DataRead(0xE0022);
    HmfAnimFlagSet(HmfAnimCreate(HmfModelData[model].hmf, data, 0, "doramu2_DEF"), 1, 0);
    DataClose(data);
    data = DataRead(0xE0023);
    HmfAnimFlagSet(HmfAnimCreate(HmfModelData[model].hmf, data, 0, "sinbaru_DEF"), 1, 0);
    DataClose(data);
    Hu3DModelRemakeStatic(model);
    HmfAnimHide(HmfModelData[model].hmf);
    option_ModelLoadB(4, 0xE0016, 0.0f, 0.0f, 0.0f);
    option_ModelLoadB(5, 0xE0019, 0.0f, 0.0f, 0.0f);
    option_MotionLoad(0x11, 0xE0017, 0);
    option_MotionLoad(0x12, 0xE0018, 0);
    option_MotionLoad(0x13, 0xE001A, 0);
    option_MotionLoad(0x14, 0xE001B, 0);
    if (!(D_800D09A8_main & 1)) {
        option_SceneModelMotionChange(4, 0x12, 0);
        option_SceneModelMotionSet(4, 7);
        option_SceneModelAttrSet(4, 2);
        option_SceneModelFrameSet(5, 1);
        option_SceneModelMotionSet(5, 7);
        option_SceneModelAttrSet(5, 4);
    } else {
        option_SceneModelMotionChange(5, 0x14, 0);
        option_SceneModelMotionSet(5, 7);
        option_SceneModelAttrSet(5, 2);
        option_SceneModelFrameSet(4, 1);
        option_SceneModelMotionSet(4, 7);
        option_SceneModelAttrSet(4, 4);
    }
    option_ModelLoadB(6, 0xE001C, 90.0f, 108.2f, -300.0f);
    option_ModelLoadB(7, 0xE001C, -90.0f, 108.2f, -300.0f);
    option_ModelLoadA(8, 0xA00B0, 0.0f, 20.0f, -401.15002f);
    option_ModelAttrSet(8, 2);
    HuCharTexAnimLoad(option_SceneModelIdGet(8), 0, 0xD, 0xA00B7);
    option_ModelLoadA(9, 0xE001E, 0.0f, 0.0f, 0.0f);
    option_ModelAttrSet(9, 2);
    option_ModelLoadA(0x15, 0xE001F, 0.0f, 22.25f, -310.7f);
    option_ModelAttrSet(0x15, 1);
    option_MotionLoad(0xA, 0xA00B1, 0);
    option_ModelMotionChange(8, 0xA, 2);
    option_MotionLoad(0xB, 0xA00B2, 2);
    option_MotionLoad(0xC, 0xE000F, 0);
    option_MotionLoad(0xD, 0xE0011, 0);
    option_MotionLoad(0xE, 0xE0014, 0);
    option_MotionLoad(0xF, 0xE0012, 0);
    option_MotionLoad(0x10, 0xE0015, 0);
    option_SprLoadCreate(1, 0x30);
    option_SprPriSet(1, 5);
    option_SprPosSet(1, 0xA0, 0x71);
    option_SprDispOffExec(1);
    option_SprLoadCreate(2, 0xE0024);
    option_SprPriSet(2, 0x2718);
    option_SprPosSet(2, 0xA0, 0x71);
    option_SprDispOffExec(2);
    option_CameraModelStart(option_SceneModelIdGet(0), 41.539f);
    option_CameraFovSet(41.539f);
    pos = option_Scene2CreateData1;
    at = option_Scene2CreateData2;
    option_CameraGet(&v0, &v1, &up);
    option_CameraRotate(&pos, &at, &up);
    option_CursorCreate();
}

// Delete the second screen's models.
void option_Scene2Kill(void) {
    option_CursorKill();
    option_CameraModelStop();
    option_ModelKill(0);
    option_ModelKill(1);
    option_ModelKill(2);
    option_ModelKill(3);
    option_ModelKill(4);
    option_ModelKill(5);
    option_ModelKill(6);
    option_ModelKill(7);
    option_ModelKill(8);
    option_ModelKill(9);
    option_ModelKill(10);
    option_ModelKill(11);
    option_ModelKill(12);
    option_ModelKill(13);
    option_ModelKill(14);
    option_ModelKill(15);
    option_ModelKill(16);
    option_ModelKillAll();
    option_SprFreeAll();
    option_WinKillAll();
}

void HuCharTexAnimTimeSet(s16, s32, s32, s32, f32);
extern const Vec option_Scene3CreateData1;
extern const Vec option_Scene3CreateData2;

// Create the models of the third screen.
void option_Scene3Create(void) {
    Vec pos;
    Vec at;
    Vec v0;
    Vec v1;
    Vec up;
    s16 model;

    option_ModelLoadA(0, 0xE0025, 0.0f, 0.0f, 0.0f);
    option_ModelLoadA(1, 0xE0026, 0.0f, 0.0f, 0.0f);
    option_ModelLoadA(2, 0xE0027, 0.0f, 0.0f, 0.0f);
    option_ModelLoadA(3, 0xE0028, 0.0f, 0.0f, 0.0f);
    option_ModelLoadA(4, 0xE0029, 0.0f, 0.0f, 0.0f);
    option_ModelLoadA(5, 0xE002A, 0.0f, 0.0f, 0.0f);
    option_ModelLoadC(6, 0xE002B, 0.0f, 0.0f, 0.0f);
    option_ModelDispOn(6);
    option_ModelLoadC(7, 0xE002C, 0.0f, 0.0f, 0.0f);
    option_ModelDispOn(7);
    option_ModelLoadA(8, 0xA008E, -74.9735f, 56.406998f, -735.0f);
    option_ModelAttrSet(8, 2);
    HuCharTexAnimLoad(option_SceneModelIdGet(8), 0, 9, 0xA00A3);
    option_ModelLoadA(9, 0xA00A2, 64.9735f, 60.8265f, -720.0f);
    option_ModelAttrSet(9, 2);
    model = option_SceneModelIdGet(9);
    HuCharTexAnimLoad(model, 0, 8, 0xA00A3);
    HuCharTexAnimTimeSet(model, 0, 8, 1, 0.0f);
    option_MotionLoad(0xA, 0xA009E, 1);
    option_ModelMotionChange(8, 0xA, 2);
    option_MotionLoad(0xB, 0xA009F, 1);
    option_ModelMotionChange(9, 0xB, 2);
    option_MotionLoad(0xC, 0xA008F, 1);
    option_CameraModelStart(option_SceneModelIdGet(6), 55.0f);
    option_CameraPointSet(50.0f, 12.0f, 4800.0f);
    option_CameraFovSet(50.0f);
    pos = option_Scene3CreateData1;
    at = option_Scene3CreateData2;
    option_CameraGet(&v0, &v1, &up);
    option_CameraRotate(&pos, &at, &up);
    option_CursorCreate();
}

void option_CursorKill(void);

// Delete the third screen's models.
void option_Scene3Kill(void) {
    option_CursorKill();
    option_CameraModelStop();
    option_ModelKill(0);
    option_ModelKill(1);
    option_ModelKill(2);
    option_ModelKill(3);
    option_ModelKill(4);
    option_ModelKill(5);
    option_ModelKill(6);
    option_ModelKill(7);
    option_ModelKill(8);
    option_ModelKill(9);
    option_ModelKill(10);
    option_ModelKill(11);
    option_ModelKill(12);
    option_ModelKillAll();
    option_SprFreeAll();
    option_WinKillAll();
}

// Load a model and set its place.
void option_ModelLoadA(s32 index, s32 dataNum, f32 x, f32 y, f32 z) {
    option_ModelCreate(index, dataNum, 0x2A9);
    option_ModelPosSet(index, x, y, z);
    option_ModelScaleSet(index, 1.0f, 1.0f, 1.0f);
    option_ModelMotionTimeSet(index, 0);
    option_ModelAttrSet(index, 1);
}

// Load a model of the second kind and set its place.
void option_ModelLoadB(s32 index, s32 dataNum, f32 x, f32 y, f32 z) {
    option_ModelCreate(index, dataNum, 0x6A9);
    option_ModelPosSet(index, x, y, z);
    option_ModelScaleSet(index, 1.0f, 1.0f, 1.0f);
    option_ModelMotionTimeSet(index, 0);
    option_ModelAttrSet(index, 1);
}

// Load a motion.
void option_MotionLoad(s32 arg0, s32 arg1, s32 arg2) {
    option_MotionCreate(arg0, arg1, arg2);
}

// Load a model of the third kind and set its place.
void option_ModelLoadC(s32 index, s32 dataNum, f32 x, f32 y, f32 z) {
    option_ModelCreate(index, dataNum, 0x2002A9);
    option_ModelPosSet(index, x, y, z);
    option_ModelScaleSet(index, 1.0f, 1.0f, 1.0f);
    option_ModelMotionTimeSet(index, 0);
    option_ModelAttrSet(index, 1);
}

// Create the cursor sprite.
void option_CursorCreate(void) {
    option_SprLoadCreate(0, 0x88);
    option_SprPriSet(0, 5);
    option_SprPosSet(0, 0xA0, 0x71);
    option_SprDispOffExec(0);
}

// Delete the cursor sprite.
void option_CursorKill(void) {
    option_SprFree(0);
}

extern s32 option_StickHeld;

// Turn a tilt of the stick into a button press, once per tilt.
s32 option_StickButtonsGet(s32 pad) {
    int sx = D_800CBB6E_main[pad];
    int sy = D_800D20A1_main[pad];
    s32 ax;
    s32 ay;
    s32 dir;

    if (option_StickHeld != 0) {
        if ((sx == 0) & (sy == 0)) {
            option_StickHeld = 0;
        }
        return 0;
    }
    if ((sx != 0) | (sy != 0)) {
        ax = (sx < 0) ? -sx : sx;
        ay = (sy < 0) ? -sy : sy;
        option_StickHeld = (ay < ax)
                                ? ((ay * 2 < ax) ? ((sx < 0) ? 0x200 : 0x100)
                                                 : ((sy > 0) ? ((sx < 0) ? 0xA00 : 0x900) : ((sx < 0) ? 0x600 : 0x500)))
                                : ((ax * 2 < ay) ? ((sy < 0) ? 0x400 : 0x800)
                                                 : ((sy > 0) ? ((sx < 0) ? 0xA00 : 0x900) : ((sx < 0) ? 0x600 : 0x500)));
    }
    return option_StickHeld;
}

// Get the buttons pressed on a controller.
s32 option_ButtonsGet(s32 arg0) {
    return (u16)D_800D0590_main[arg0];
}

// Get the model of a slot.
s16 option_SceneModelIdGet(s32 arg0) {
    return option_ModelIdGet(arg0);
}

// Hide a model.
void option_SceneModelDispOff(s32 arg0) {
    option_ModelDispOff(arg0);
}

// Show a model.
void option_SceneModelDispOn(s32 arg0) {
    option_ModelDispOn(arg0);
}

// Get the position of a model.
void option_SceneModelPosGet(s32 arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    option_ModelPosGet(arg0, arg1, arg2, arg3);
}

// Turn a model.
void option_SceneModelRotSet(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    option_ModelRotSet(arg0, arg1, arg2, arg3);
}

// Set the playback attribute of a model.
void option_SceneModelAttrSet(s32 arg0, s32 arg1) {
    option_ModelAttrSet(arg0, arg1);
}

// Start a motion on a model.
void option_SceneModelMotionSet(s32 arg0, s32 arg1) {
    option_ModelMotionSet(arg0, arg1);
}

// Jump to a frame of a model's motion.
void option_SceneModelFrameSet(s32 arg0, s32 arg1) {
    option_ModelMotionTimeSet(arg0, arg1);
}

// Wait for a model's motion to end.
void option_SceneModelMotionWait(s32 arg0) {
    option_ModelMotionWait(arg0);
}

// Change the motion of a model.
void option_SceneModelMotionChange(s32 arg0, s32 arg1, s32 arg2) {
    option_ModelMotionChange(arg0, arg1, arg2);
}

// Blend a model into another motion.
void option_SceneModelMotionShift(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u16 arg4) {
    ((void (*)(s32, s32, s16, s16, s32))option_ModelMotionShift)(arg0, arg1, arg2, arg3, arg4);
}

// Get the position of a cursor.
void option_CursorPosGet(s32 arg0, s32 *arg1, s32 *arg2) {
    option_SprPosGet(arg0, arg1, arg2);
}

// Show a cursor.
void option_CursorDispOn(s32 arg0) {
    option_SprDispOn(arg0);
}

// Hide a cursor.
void option_CursorDispOff(s32 arg0) {
    option_SprDispOffExecB(arg0);
}

// Create the help window.
void option_HelpWinCreate(s32 arg0, s32 arg1) {
    option_WinCreate(arg0, arg1, 0xA0, 0xC2, 0, 0, 4);
}

// Delete the help window.
void option_HelpWinKill(s32 arg0) {
    option_WinKill(arg0);
}

// Change the help window text.
void option_HelpWinMesSet(s32 arg0, u32 arg1) {
    option_WinMesSet(arg0, arg1);
}

// Show the help window.
void option_HelpWinDispOn(s32 arg0) {
    option_WinDispOn(arg0);
}

// Hide the help window.
void option_HelpWinDispOff(s32 arg0) {
    option_WinDispOff(arg0);
}

// Wait for the text, then for a choice.
void option_HelpWinChoiceWait(s32 arg0) {
    option_WinMesWait(arg0);
    option_WinChoiceGet(arg0, 0, 0);
}

// Wait until the help window has printed its text.
void option_HelpWinMesWait(s32 arg0) {
    option_WinMesWait(arg0);
}

const Vec option_Scene2CreateData1 = { 0.0f, 264.9f, 364.27f };

const Vec option_Scene2CreateData2 = { 0.0f, 184.59999f, 61.300003f };

const Vec option_Scene3CreateData1 = { 0.0f, 225.0f, 0.0f };

const Vec option_Scene3CreateData2 = { 0.0f, 225.0f, -220.0f };
