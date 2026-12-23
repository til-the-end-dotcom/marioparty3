#include "common.h"
extern u8 SLCommonBuf;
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
omObjData *option_CameraEaseStart(Vec *, Vec *, s32);
u32 option_HallMenuRun(void);
void option_FollowStart(s32, s32);
void option_HallSceneCreate(void);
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
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ char unk_19[3];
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
void option_SceneSetup(void);
void option_SoundRoomStart(void);
void option_SceneSetup(void);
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
void option_HallProc(void);
extern Process *option_MainProcess;
void option_SoundRoomProc(void);
extern Process *option_MainProcess;
void option_RecordRoomProc(void);
extern Vec option_CameraVecs[3];
typedef struct OptionObjSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk_04[0x28];
} OptionObjSlot; // sizeof 0x2C
extern OptionObjSlot option_FollowObjs[2];
typedef struct OptionFollow {
    /* 0x00 */ Vec unk00;
    /* 0x0C */ Vec unk0C;
    /* 0x18 */ Vec pos;
    /* 0x24 */ s32 model;
    /* 0x28 */ omObjData *obj; // same as option_FollowObjs[].obj
} OptionFollow;             // sizeof 0x2C
extern OptionFollow option_Follow[2];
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
s32 HuSndSeStateGet(s32);
void option_VoiceWait(omObjData *);
extern Vec option_StartCameraPos;
extern Vec option_StartCameraTarget;
extern Vec option_StartCameraUp;
extern s8 pauseInfoDispF;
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
s32 HuModeSelIntroShownGet(void);
void HuModeSelIntroShownSet(s32);
void option_HallCursorSet(s32, s32);
s32 option_StickButtonsGet(s32);
s32 option_HallDoorExec(s32, s32);
s32 option_HallMove(s32, s32);
omObjData *option_CameraArcStartA(Vec *, Vec *, s32);
void option_ScreenPosGet(f32, f32, f32, s32 *, s32 *);
extern Vec option_SoundMenuMesIds[];
void option_ProjectPoint(Vec *, Vec *, Vec *, f32, Vec *, f32 *, f32 *);
void option_SprPosSetB(s32, s32, s32);
void option_SprPosSetB(s32, s32, s32);
extern Vec option_ViewItemPos1[];
extern Vec option_ViewItemPos2;
extern Vec option_ViewItemPos3;
extern Vec option_ViewItemPos4;
extern Vec option_ViewCamera1[];
extern Vec option_ViewCamera2[];
extern Vec option_ViewCamera3[];
extern Vec option_ViewCamera4[];
void option_ScreenPosGet(f32, f32, f32, s32 *, s32 *);
void option_ScreenPosGetFrom(Vec *, Vec *, Vec *, f32, f32, f32, s32 *, s32 *);
s32 option_StickButtonsGet(s32);
s32 option_SoundRoomExec(s32, s32);
s32 option_SoundRoomMove(s32, s32);
void option_SoundRoomCursorSet(s32, s32);
extern Vec option_Menu2ViewA[];
extern Vec option_Menu2ViewB[];
s32 option_SoundRoomRun(void);
void option_SoundRoomSceneKill(void);
void option_RumbleStart(void);
extern Vec option_Screen2ViewPos1;
extern Vec option_Screen2ViewTarget1;
extern Vec option_Screen2ViewPos2;
extern Vec option_Screen2ViewTarget2;
extern Vec option_RoomViews[];
void option_SprMove(s32, s32, s32, s32, s32, s32);
void option_CursorPosGet(s32 slot, s32 *x, s32 *y);
void option_HelpWinMesSet(s32 slot, u32 mesNum);
void option_SceneModelDispOn(s32 slot);
void option_SceneModelDispOff(s32 slot);
void option_CursorDispOff(s32 slot);
void option_HelpWinDispOff(s32 slot);
void option_CursorDispOn(s32 slot);
void option_HelpWinDispOn(s32 slot);
extern Vec option_StateCamera1[];
extern Vec option_StateCamera2[];
extern Vec option_StateTarget;
extern Vec option_StateItemPos1;
extern Vec option_StateItemPos2;
extern Vec option_StateItemPos3;
void option_BoardWinsShow(s32, s16, s16);
void option_DuelWinsShow(s32, s16, s16);
s16 option_SceneModelIdGet(s32);
s32 option_StickButtonsGet(s32);
extern Vec option_Menu3View[];
s32 option_RecordRoomRun(void);
void option_RecordRoomSceneCreate(void);
void option_RecordRoomSceneKill(void);
void option_RumbleStart(void);
omObjData *option_CameraPanStart(Vec *, Vec *, s32);
extern Vec option_Screen3ViewPos1;
extern Vec option_Screen3ViewTarget1;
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
extern const MusicTestTable option_MusicTestList;
extern u16 HuPadBtnRep;
void option_CursorSlide(s32, s32, s32, s32, s32);
s32 option_MgMusicUnlockCheck(void);
s32 option_ButtonsGet(s32 pad);
s16 option_SceneModelIdGet(s32 slot);
typedef struct SoundTestTable {
    SoundTestPage page[15];
} SoundTestTable;
extern const SoundTestTable option_SoundTestList;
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
        option_SprTbl[i].sprId = -1;
        option_SprTbl[i].x = option_SprTbl[i].y = 0;
        option_SprTbl[i].scaleX = option_SprTbl[i].scaleY = 0.0f;
        option_SprTbl[i].unk_14 = 0.0f;
        option_SprTbl[i].unk_18 = 0xFF;
    }
}

// Get the loaded sprite resource of a slot.
s16 option_SprResIdGet(s32 slot) {
    return option_SprResTbl[slot].id;
}

// Get the sprite of a slot.
s16 option_SprIdGet(s32 slot) {
    return option_SprTbl[slot].sprId;
}

// Load a sprite file into a resource slot.
void option_SprResLoad(s32 slot, s32 dataNum) {
    option_SprResTbl[slot].id = espFileLoad(dataNum);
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
    option_SprTbl[index].sprId = InitEspriteSlot(option_SprResTbl[(s16)sprite].id, 0, 0);
    option_SprPosSet(index, 160, 120);
}

// Delete the sprite of a slot.
void option_SprKill(s32 index) {
    if (option_SprTbl[index].sprId != -1) {
        espKill(option_SprTbl[index].sprId);
    }
    option_SprTbl[index].sprId = -1;
}

// Load a sprite file and create its sprite.
void option_SprLoadCreate(s32 slot, s32 dataNum) {
    option_SprResLoad(slot, dataNum);
    option_SprCreate(slot, (s16)slot);
}

// Load and create a sprite and set attribute 0x4000.
void option_SprLoadCreateAttr(s32 index, s32 dataNum) {
    option_SprLoadCreate(index, dataNum);
    espAttrSet(option_SprTbl[index].sprId, 0x4000);
}

// Delete a sprite and free its file.
void option_SprFree(s32 slot) {
    option_SprKill(slot);
    option_SprResKill(slot);
}

// Delete every sprite and free its file.
void option_SprFreeAll(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        option_SprFree(i);
    }
}

// Show the sprite of a slot.
void option_SprDispOnExec(s32 slot) {
    espDispOn(option_SprTbl[slot].sprId);
}

// Hide the sprite of a slot.
void option_SprDispOffExec(s32 slot) {
    espDispOff(option_SprTbl[slot].sprId);
}

// Show a sprite.
void option_SprDispOn(s32 slot) {
    option_SprDispOnExec(slot);
}

// Hide the sprite of a slot.
void option_SprDispOffExecB(s32 slot) {
    option_SprDispOffExec(slot);
}

// Move a sprite.
void option_SprPosSet(s32 slot, s32 x, s32 y) {
    option_SprTbl[slot].x = x;
    option_SprTbl[slot].y = y;
    espPosSet(option_SprTbl[slot].sprId, x, y);
}

// Get the position of a sprite.
void option_SprPosGet(s32 slot, s32 *x, s32 *y) {
    *x = option_SprTbl[slot].x;
    *y = option_SprTbl[slot].y;
}

// Set the size of a sprite.
void option_SprScaleSet(s32 slot, f32 x, f32 y) {
    option_SprTbl[slot].scaleX = x;
    option_SprTbl[slot].scaleY = y;
    espScaleSet(option_SprTbl[slot].sprId, x, y);
}

// Set how solid a sprite is.
void option_SprTPLvlSetB(s32 slot, u16 level) {
    espTPLvlSet(option_SprTbl[slot].sprId, (s16)level);
}

// Set attribute bits of a sprite.
void option_SprAttrSet(s32 slot, u16 attr) {
    espAttrSet(option_SprTbl[slot].sprId, attr);
}

// Clear attribute bits of a sprite.
void option_SprAttrReset(s32 slot, u16 attr) {
    espAttrReset(option_SprTbl[slot].sprId, attr);
}

// Set the draw priority of a sprite.
void option_SprPriSet(s32 slot, u16 prio) {
    espPriSet(option_SprTbl[slot].sprId, prio);
}

// Set the animation and frame of a sprite.
void option_SprBankSet(s32 slot, u16 anim, u16 frame) {
    espAnimTypeSet(option_SprTbl[slot].sprId, 1);
    espAnimFrameSet(option_SprTbl[slot].sprId, anim, frame);
}

// Clear the model table.
void option_ModelTblInit(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        option_ModelTbl[i].model = -1;
        option_ModelTbl[i].motion = -1;
    }
}

// Load a model into a slot and reset its position.
void option_ModelCreate(s32 slot, s32 dataNum, s32 attr) {
    s16 model = ModelRead3(dataNum, attr);

    option_ModelTbl[slot].model = model;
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
    option_ModelTbl[index].motion = Hu3DMotionCreate(data, (s16)motion);
    DataClose(data);
}

// Free the model and motion of a slot.
void option_ModelKill(s32 i) {
    if (option_ModelTbl[i].model != -1) {
        Hu3DModelKill(option_ModelTbl[i].model);
        option_ModelTbl[i].model = -1;
    }
    if (option_ModelTbl[i].motion != -1) {
        Hu3DMotionKill(option_ModelTbl[i].motion);
        option_ModelTbl[i].motion = -1;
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
s16 option_ModelIdGet(s32 slot) {
    return option_ModelTbl[slot].model;
}

// Get the motion of a slot.
s16 option_MotionIdGet(s32 slot) {
    return option_ModelTbl[slot].motion;
}

// Turn a model.
void option_ModelRotSet(s32 slot, f32 x, f32 y, f32 z) {
    option_ModelTbl[slot].rot.x = x;
    option_ModelTbl[slot].rot.y = y;
    option_ModelTbl[slot].rot.z = z;
    Hu3DModelRotSet(option_ModelTbl[slot].model, x, y, z);
}

// Move a model.
void option_ModelPosSet(s32 slot, f32 x, f32 y, f32 z) {
    option_ModelTbl[slot].pos[0] = x;
    option_ModelTbl[slot].pos[1] = y;
    option_ModelTbl[slot].pos[2] = z;
    Hu3DModelPosSet(option_ModelTbl[slot].model, x, y, z);
}

// Set the size of a model.
void option_ModelScaleSet(s32 slot, f32 x, f32 y, f32 z) {
    option_ModelTbl[slot].scale.x = x;
    option_ModelTbl[slot].scale.y = y;
    option_ModelTbl[slot].scale.z = z;
    Hu3DModelScaleSet(option_ModelTbl[slot].model, x, y, z);
}

// Get the position of a model.
void option_ModelPosGet(s32 slot, f32 *x, f32 *y, f32 *z) {
    *x = option_ModelTbl[slot].pos[0];
    *y = option_ModelTbl[slot].pos[1];
    *z = option_ModelTbl[slot].pos[2];
}

// Get the rotation of a model.
void option_ModelRotGet(s32 slot, f32 *x, f32 *y, f32 *z) {
    *x = option_ModelTbl[slot].rot.x;
    *y = option_ModelTbl[slot].rot.y;
    *z = option_ModelTbl[slot].rot.z;
}

// Get the size of a model.
void option_ModelScaleGet(s32 slot, f32 *x, f32 *y, f32 *z) {
    *x = option_ModelTbl[slot].scale.x;
    *y = option_ModelTbl[slot].scale.y;
    *z = option_ModelTbl[slot].scale.z;
}

// Hide a model.
void option_ModelDispOff(s32 slot) {
    Hu3DModelAttrChange(option_ModelTbl[slot].model, 4, 4);
}

// Show a model.
void option_ModelDispOn(s32 slot) {
    Hu3DModelAttrChange(option_ModelTbl[slot].model, 4, 0);
}

// Set the playback attribute of a model's motion.
void option_ModelAttrSet(s32 slot, s32 attr) {
    Hu3DMotionAttrChange(option_ModelTbl[slot].model, -1, attr);
}

// Blend a model into another motion.
void option_ModelMotionShift(s32 slot, s32 motion, s16 start, s16 end, s16 attr) {
    Hu3DMotionShiftSet(option_ModelTbl[slot].model, option_ModelTbl[motion].motion, start, end, attr);
}

// Clear attribute bits of a model's motion.
void option_ModelMotionAttrReset(s32 slot, s32 attr) {
    Hu3DMotionAttrChange(option_ModelTbl[slot].model, attr, 0);
}

// Set the motion speed of a model.
void option_ModelMotionSpeedSet(s32 slot, f32 speed) {
    Hu3DMotionSpeedSet(option_ModelTbl[slot].model, speed);
}

// Jump to a frame of a model's motion.
void option_ModelMotionTimeSet(s32 index, s32 frame) {
    Hu3DMotionTimeSet(option_ModelTbl[index].model, (u32)frame);
}

// Wait for a model's motion to end.
void option_ModelMotionWait(s32 index) {
    while (HmfModelData[option_ModelTbl[index].model].motionTime != Hu3DMotionData[HmfModelData[option_ModelTbl[index].model].motionNo].unk02) {
        HuPrcVSleep();
    }
}

// Return whether a model's motion has ended.
s32 option_ModelMotionEndCheck(s32 index) {
    s16 model = option_ModelTbl[index].model;

    if (HmfModelData[model].motionTime == Hu3DMotionData[HmfModelData[model].motionNo].unk02) {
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

s16 option_WinType0Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height);
s16 option_WinType1Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height);
s16 option_WinType2Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height);
s16 option_WinHelpCreate(s32 mesNum, s16 x, s16 y);
s16 option_WinHelpCreateB(s32 mesNum, s16 x, s16 y);
s16 option_WinChoiceCreate(s32 mesNum, s16 x, s16 y);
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
        option_WinTbl[idx].mesCopy = ptr;
    }
    option_WinTbl[idx].win = id;
}

// Create a message window.
s16 option_WinType0Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height) {
    s16 win;

    win = HuWinCreate(x, y, width, height, 0, (s16)8);
    HuWinAttrChange(win, -1, 0x11);
    HuWinMesSpeedSet(win, 0);
    HuWinBGTPLvlSet(win, 0xFF);
    HuWinStub(win);
    HuWinPriSet(win, 1);
    HuWinPadMaskSet(win, 1);
    HuWinMesPalFirstSet(win, 0xC0, 0xC0, 0xC0);
    HuWinBGColSet(win, 0, 0x40, 0x40);
    HuWinMesColSet(win, 7);
    HuWinMesPalSet(win, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(win, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(win, 6, 0xFF, 0xFF, 0x40);
    HuWinMesClear(win);
    HuWinMesSet(win, mesNum, -1, -1);
    return win;
}

// Create a message window of the second style.
s16 option_WinType1Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height) {
    s16 win;

    win = HuWinCreate(x, y, width, height, 0, (s16)4);
    HuWinAttrChange(win, -1, 0x11);
    HuWinMesSpeedSet(win, 0);
    HuWinBGTPLvlSet(win, 0xFF);
    HuWinStub(win);
    HuWinPriSet(win, 1);
    HuWinPadMaskSet(win, 1);
    HuWinMesPalSet(win, 5, 0, 0xB0, 0xC0);
    HuWinMesPalSet(win, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(win, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(win, 6, 0xFF, 0xFF, 0x40);
    HuWinMesPalFirstSet(win, 0xC0, 0xC0, 0xC0);
    HuWinBGColSet(win, 0xFF, 0xFF, 0xFF);
    HuWinMesColSet(win, 1);
    HuWinMesClear(win);
    HuWinMesSet(win, mesNum, -1, -1);
    return win;
}

// Create a message window of the third style.
s16 option_WinType2Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height) {
    s16 win;

    win = HuWinCreate(x, y, width, height, 0, (s16)8);
    HuWinAttrChange(win, -1, 0x11);
    HuWinMesSpeedSet(win, 0);
    HuWinStub(win);
    HuWinPriSet(win, 1);
    HuWinPadMaskSet(win, 1);
    HuWinMesPalSet(win, 5, 0, 0xB0, 0xC0);
    HuWinMesPalSet(win, 7, 0xFF, 0xFF, 0xFF);
    HuWinMesPalSet(win, 0, 0, 0, 0);
    HuWinMesPalSet(win, 3, 0, 0, 0);
    HuWinMesPalSet(win, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(win, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(win, 6, 0xFF, 0xFF, 0x40);
    HuWinMesPalFirstSet(win, 0xC0, 0xC0, 0);
    HuWinBGColSet(win, 0xFF, 0xFF, 0xFF);
    HuWinMesColSet(win, 6);
    HuWinMesClear(win);
    HuWinMesSet(win, mesNum, -1, -1);
    return win;
}

// Create a help window with colored button icons.
s16 option_WinHelpCreate(s32 mesNum, s16 x, s16 y) {
    s16 win;

    win = HuWinStyledCreate((s32)x, (s32)y, 0x13);
    HuWinMesPalSet(win, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(win, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(win, 6, 0xFF, 0xFF, 0x40);
    HuWinStyledOpen(win, 1);
    HuWinPadMaskSet(win, 1);
    HuWinMesSet(win, mesNum, -1, -1);
    return win;
}

// Create a second style of help window.
s16 option_WinHelpCreateB(s32 mesNum, s16 x, s16 y) {
    s16 win;

    win = HuWinStyledCreate((s32)x, (s32)y, 0x14);
    HuWinMesPalSet(win, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(win, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(win, 6, 0xFF, 0xFF, 0x40);
    HuWinStyledOpen(win, 0);
    HuWinPadMaskSet(win, 1);
    HuWinMesSet(win, mesNum, -1, -1);
    return win;
}

// Create a window with choices.
s16 option_WinChoiceCreate(s32 mesNum, s16 x, s16 y) {
    s16 win;

    win = HuWinStyledCreate((s32)x, (s32)y, 0x13);
    HuWinMesPalSet(win, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(win, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(win, 6, 0xFF, 0xFF, 0x40);
    HuWinPadMaskSet(win, 1);
    HuWinStyledOpen(win, 0);
    HuWinMesSet(win, mesNum, -1, -1);
    return win;
}

// Clear the window table.
void option_WinTblInit(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        option_WinTbl[i].win = -1;
        option_WinTbl[i].mesCopy = 0;
    }
}

// Delete one window.
void option_WinKill(s32 i) {
    if (*(s32 *)option_WinTbl[i].type == 3) {
        HuWinStyledClose(option_WinTbl[i].win, 1);
        HuWinStyledKill(option_WinTbl[i].win);
    } else {
        HuWinDispOff(option_WinTbl[i].win);
        HuWinKill(option_WinTbl[i].win);
        option_WinTbl[i].win = -1;
    }
    if (option_WinTbl[i].mesCopy != 0) {
        HuMemDelayedFree(option_WinTbl[i].mesCopy);
        option_WinTbl[i].mesCopy = 0;
    }
}

// Delete every window.
void option_WinKillAll(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (option_WinTbl[i].win != -1) {
            option_WinKill(i);
        }
    }
}

// Set the size of a window.
void option_WinScaleSet(s32 slot, f32 scaleX, f32 scaleY) {
    HuWinScaleSet(option_WinTbl[slot].win, scaleX, scaleY);
}

// Move a window.
void option_WinPosSet(s32 slot, f32 x, f32 y) {
    HuWinPosSet(option_WinTbl[slot].win, (s16)(s32)x, (s16)(s32)y);
}

// Show a window.
void option_WinDispOn(s32 slot) {
    HuWinDispOn(option_WinTbl[slot].win);
}

// Hide a window.
void option_WinDispOff(s32 slot) {
    HuWinDispOff(option_WinTbl[slot].win);
}

// Replace the text of a window.
void option_WinMesSet(s32 slot, u32 mesNum) {
    u32 mes;

    HuWinMesClear(option_WinTbl[slot].win);
    if (option_WinTbl[slot].mesCopy != 0) {
        HuMemDelayedFree(option_WinTbl[slot].mesCopy);
        option_WinTbl[slot].mesCopy = 0;
    }

    mes = (u32)option_MesDup((void *)mesNum);
    // pointer check
    if (mes > 0x80000000U) {
        option_WinTbl[slot].mesCopy = mes;
    }
    HuWinMesSet(option_WinTbl[slot].win, mes, -1, -1);
}

// Set text that is inserted into a window's message.
void option_WinMesInsert(s32 slot, s8 insertNo, s32 mesNum) {
    HuWinInsertMesSetStrip(option_WinTbl[slot].win, mesNum, insertNo);
}

// Wait for the choice made in a window.
void option_WinChoiceGet(s32 index, s32 defaultChoice, s32 flags) {
    HuWinChoiceWait(option_WinTbl[index].win, defaultChoice, flags);
}

// Get the window of a slot.
s16 option_WinIdGet(s32 slot) {
    return option_WinTbl[slot].win;
}

// Wait until a window has printed its text.
void option_WinMesWait(s32 index) {
    while (HuWinStatGet(option_WinTbl[index].win) != 0) {
        HuPrcVSleep();
    }
}

// Wait until one of the given buttons is pressed.
void option_PadWait(s32 buttons) {
    do {
        HuPrcVSleep();
    } while (!(buttons & *HuPadBtnDown));
}

// Set the draw priority of a window.
void option_WinPriSet(s32 slot, s16 prio) {
    HuWinPriSet(option_WinTbl[slot].win, prio);
}

typedef struct Option2DebugCam {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec at;
    /* 0x20 */ Vec up;
} Option2DebugCam;

// Debug: move a value or the camera with the controller and print it.
u16 option_DebugAdjust(s32 value) {
    char buf[256];
    Option2DebugCam *cam;

    HuPrcSleep(3);
    while (TRUE) {
        if (HuPadBtnDown[0] & 0xD010) {
            sprintf(buf, "\n%d\n", value);
            break;
        }
        if (HuPadBtnDown[0] & 0x2000) {
            cam = *(Option2DebugCam **)((u8 *)HmfModelData[gCameraList->modelNo].hmf + 0xBC);
            sprintf(buf, "POS:%4.2f,%4.2f,%4.2f", cam->pos.x, cam->pos.y, cam->pos.z);
            print8(16, 180, buf);
            sprintf(buf, "A T:%4.2f,%4.2f,%4.2f", cam->at.x, cam->at.y, cam->at.z);
            print8(16, 190, buf);
            sprintf(buf, "U P:%4.2f,%4.2f,%4.2f", cam->up.x, cam->up.y, cam->up.z);
            print8(16, 200, buf);
        } else {
            sprintf(buf, "%d", value);
            print8(16, 220, buf);
        }
        HuPrcVSleep();
    }
    return HuPadBtnDown[0];
}

// Move a sprite.
void option_SprPosSetB(s32 slot, s32 x, s32 y) {
    option_SprPosSet(slot, x, y);
}

// Set how solid a sprite is.
void option_SprTPLvlSetC(s32 slot, s32 level) {
    option_SprTPLvlSetB(slot, level);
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
void option_MotionLoad(s32 slot, s32 dataNum, s32 motion);
void option_ModelLoadC(s32 index, s32 dataNum, f32 x, f32 y, f32 z);
void option_CursorCreate(void);
extern const Vec option_Scene1CameraPos;
extern const Vec option_Scene1CameraTarget;

// Create the models and camera of the hall.
void option_HallSceneCreate(void) {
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
    pos = option_Scene1CameraPos;
    at = option_Scene1CameraTarget;
    option_CameraGet(&v0, &v1, &up);
    option_CameraRotate(&pos, &at, &up);
    option_CursorCreate();
}

// Delete the hall's models, sprites and windows.
void option_HallSceneKill(void) {
    option_CursorKill();
    option_CameraModelStop();
    option_ModelKillAll();
    option_SprFreeAll();
    option_WinKillAll();
}

const Vec option_Scene1CameraPos = { 0.0f, 271.19f, 841.11f };

const Vec option_Scene1CameraTarget = { 0.0f, 228.72f, -550.0f };

void option_CameraModelStart(s16, f32);
void option_CameraFovSet(f32);
void HmfAnimFlagSet(s16, s32, s32);
void option_ModelLoadA(s32 index, s32 dataNum, f32 x, f32 y, f32 z);
void option_ModelLoadB(s32 index, s32 dataNum, f32 x, f32 y, f32 z);
void option_MotionLoad(s32 slot, s32 dataNum, s32 motion);
void option_ModelLoadC(s32 index, s32 dataNum, f32 x, f32 y, f32 z);
void option_CursorCreate(void);
void option_SceneModelAttrSet(s32 slot, s32 attr);
void option_SceneModelMotionAttrReset(s32 slot, s32 motion);
void option_SceneModelFrameSet(s32 slot, s32 frame);
void option_SceneModelMotionChange(s32 slot, s32 motion, s32 attr);
extern const Vec option_Scene2CameraPos;
extern const Vec option_Scene2CameraTarget;

// Create the models, sprites and camera of the sound room.
void option_SoundRoomSceneCreate(void) {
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
    if (!(SLCommonBuf & 1)) {
        option_SceneModelMotionChange(4, 0x12, 0);
        option_SceneModelMotionAttrReset(4, 7);
        option_SceneModelAttrSet(4, 2);
        option_SceneModelFrameSet(5, 1);
        option_SceneModelMotionAttrReset(5, 7);
        option_SceneModelAttrSet(5, 4);
    } else {
        option_SceneModelMotionChange(5, 0x14, 0);
        option_SceneModelMotionAttrReset(5, 7);
        option_SceneModelAttrSet(5, 2);
        option_SceneModelFrameSet(4, 1);
        option_SceneModelMotionAttrReset(4, 7);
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
    pos = option_Scene2CameraPos;
    at = option_Scene2CameraTarget;
    option_CameraGet(&v0, &v1, &up);
    option_CameraRotate(&pos, &at, &up);
    option_CursorCreate();
}

// Delete the sound room's models, sprites and windows.
void option_SoundRoomSceneKill(void) {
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
extern const Vec option_Scene3CameraPos;
extern const Vec option_Scene3CameraTarget;

// Create the models and camera of the records room.
void option_RecordRoomSceneCreate(void) {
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
    option_ModelDispOff(6);
    option_ModelLoadC(7, 0xE002C, 0.0f, 0.0f, 0.0f);
    option_ModelDispOff(7);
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
    pos = option_Scene3CameraPos;
    at = option_Scene3CameraTarget;
    option_CameraGet(&v0, &v1, &up);
    option_CameraRotate(&pos, &at, &up);
    option_CursorCreate();
}

void option_CursorKill(void);

// Delete the records room's models, sprites and windows.
void option_RecordRoomSceneKill(void) {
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
void option_MotionLoad(s32 slot, s32 dataNum, s32 motion) {
    option_MotionCreate(slot, dataNum, motion);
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
    int sx = HuPadStkX[pad];
    int sy = HuPadStkY[pad];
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
s32 option_ButtonsGet(s32 pad) {
    return (u16)ContBtnRep[pad];
}

// Get the model of a slot.
s16 option_SceneModelIdGet(s32 slot) {
    return option_ModelIdGet(slot);
}

// Show a model.
void option_SceneModelDispOn(s32 slot) {
    option_ModelDispOn(slot);
}

// Hide a model.
void option_SceneModelDispOff(s32 slot) {
    option_ModelDispOff(slot);
}

// Get the position of a model.
void option_SceneModelPosGet(s32 slot, f32 *x, f32 *y, f32 *z) {
    option_ModelPosGet(slot, x, y, z);
}

// Turn a model.
void option_SceneModelRotSet(s32 slot, f32 x, f32 y, f32 z) {
    option_ModelRotSet(slot, x, y, z);
}

// Set the playback attribute of a model.
void option_SceneModelAttrSet(s32 slot, s32 attr) {
    option_ModelAttrSet(slot, attr);
}

// Clear attribute bits of a model's motion.
void option_SceneModelMotionAttrReset(s32 slot, s32 motion) {
    option_ModelMotionAttrReset(slot, motion);
}

// Jump to a frame of a model's motion.
void option_SceneModelFrameSet(s32 slot, s32 frame) {
    option_ModelMotionTimeSet(slot, frame);
}

// Wait for a model's motion to end.
void option_SceneModelMotionWait(s32 slot) {
    option_ModelMotionWait(slot);
}

// Change the motion of a model.
void option_SceneModelMotionChange(s32 slot, s32 motion, s32 attr) {
    option_ModelMotionChange(slot, motion, attr);
}

// Blend a model into another motion.
void option_SceneModelMotionShift(s32 slot, s32 motion, s32 start, s32 end, u16 attr) {
    ((void (*)(s32, s32, s16, s16, s32))option_ModelMotionShift)(slot, motion, start, end, attr);
}

// Get the position of a cursor.
void option_CursorPosGet(s32 slot, s32 *x, s32 *y) {
    option_SprPosGet(slot, x, y);
}

// Show a cursor.
void option_CursorDispOn(s32 slot) {
    option_SprDispOn(slot);
}

// Hide a cursor.
void option_CursorDispOff(s32 slot) {
    option_SprDispOffExecB(slot);
}

// Create the help window.
void option_HelpWinCreate(s32 slot, s32 mesNum) {
    option_WinCreate(slot, mesNum, 0xA0, 0xC2, 0, 0, 4);
}

// Delete the help window.
void option_HelpWinKill(s32 slot) {
    option_WinKill(slot);
}

// Change the help window text.
void option_HelpWinMesSet(s32 slot, u32 mesNum) {
    option_WinMesSet(slot, mesNum);
}

// Show the help window.
void option_HelpWinDispOn(s32 slot) {
    option_WinDispOn(slot);
}

// Hide the help window.
void option_HelpWinDispOff(s32 slot) {
    option_WinDispOff(slot);
}

// Wait for the text, then for a choice.
void option_HelpWinChoiceWait(s32 slot) {
    option_WinMesWait(slot);
    option_WinChoiceGet(slot, 0, 0);
}

// Wait until the help window has printed its text.
void option_HelpWinMesWait(s32 slot) {
    option_WinMesWait(slot);
}

const Vec option_Scene2CameraPos = { 0.0f, 264.9f, 364.27f };

const Vec option_Scene2CameraTarget = { 0.0f, 184.59999f, 61.300003f };

const Vec option_Scene3CameraPos = { 0.0f, 225.0f, 0.0f };

const Vec option_Scene3CameraTarget = { 0.0f, 225.0f, -220.0f };
