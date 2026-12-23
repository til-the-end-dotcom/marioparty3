#ifndef FILESEL_H
#define FILESEL_H

// The file select screen. The player picks one of the three save files, or names a new
// one with an on-screen keyboard, or copies or erases a file.

#include "common.h"
#include "game/vibrator.h"

typedef struct FileselObjSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk_04[0x58];
} FileselObjSlot; // sizeof 0x5C

typedef struct FileselCursor {
    /* 0x00 */ s32 mode;
    /* 0x04 */ s32 next;
    /* 0x08 */ s32 col;
    /* 0x0C */ s32 row;
} FileselCursor;

typedef struct FileselSlot5C {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ char unk0C[0x50];
} FileselSlot5C; // sizeof 0x5C

typedef struct FileselStoryBoard {
    /* 0x00 */ u8 board;
    /* 0x01 */ u8 flags;
} FileselStoryBoard;

typedef struct FileselNameState {
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 mode;
    /* 0x08 */ s32 next;
    /* 0x0C */ s32 col;
    /* 0x10 */ s32 row;
    /* 0x14 */ s32 fadeCnt;
    /* 0x18 */ s16 name[0x20];
    /* 0x58 */ s32 len;
} FileselNameState;

typedef struct FileSelPts {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
} FileSelPts;

typedef struct FileselBytes6 {
    u8 v[6];
} FileselBytes6;

typedef struct FileselPath {
    /* 0x00 */ Vec from;
    /* 0x0C */ Vec to;
    /* 0x18 */ char unk18[0x44];
} FileselPath; // sizeof 0x5C

typedef struct FileselCamAnim {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ s32 cnt;
    /* 0x20 */ s32 dur;
} FileselCamAnim;

// Data
extern FileselCamAnim filesel_CameraBlend;
extern FileselStoryBoard filesel_StoryProgressTbl[];
extern FileselCursor filesel_KeyCursor;
extern FileselNameState filesel_Keyboard;
extern FileselObjSlot filesel_AnimObj[];
extern FileselPath filesel_AnimPath[];
extern FileselSlot5C filesel_AnimState[];
extern OvlEntrypoint filesel_OvlEvtTbl;
extern Process *filesel_CameraProcess;
extern Process *filesel_MainProcess;
extern Vec filesel_CameraPos;
extern Vec filesel_CameraStartPos;
extern Vec filesel_CameraStartTarget;
extern Vec filesel_CameraStartUp;
extern Vec filesel_CameraTarget;
extern Vec filesel_CameraUp;
extern Vec filesel_EnterPath[][2];
extern Vec filesel_FileMarkPos[];
extern Vec filesel_FlyBackFrom[];
extern Vec filesel_FlyFrom[];
extern Vec filesel_LeavePath[][2];
extern Vec filesel_ViewPos;
extern Vec filesel_ViewTarget;
extern Vec filesel_ViewUp;
extern const FileSelPts filesel_StartModeCursorPos;
extern const FileselBytes6 filesel_NumberOrder;
extern const char filesel_EmptyMes[];
extern const char filesel_EmptyName[];
extern const char filesel_NumStr1[];
extern const char filesel_NumStr2[];
extern const char filesel_NumStr3[];
extern const u8 filesel_StorySceneTbl[];
extern f32 filesel_CameraFar;
extern f32 filesel_CameraFov;
extern f32 filesel_CameraNear;
extern omObjData *filesel_StopCheckObj;
extern s16 filesel_NameWin;
extern s32 filesel_CameraMode;
extern s32 filesel_CursorPosTbl[][2];
extern s32 filesel_FileModelFiles[];
extern s32 filesel_KeyFrame;
extern s32 filesel_NameChangedF;
extern s32 filesel_RumbleTimer;
extern s32 filesel_StartF;
extern s32 filesel_StickDir;
extern s32 filesel_StickHeld;
extern u8 (*filesel_CharTblA[])[2];
extern u8 (*filesel_CharTblB[])[2];
extern u8 (*filesel_CharTblC[])[2];
extern u8 filesel_NameBackup[0x20];

// Count the files that hold a save.
s32 filesel_UsedFileCount(void);
void filesel_CursorPosSet(s32, u32);
void filesel_CursorStub(s32, u32);
void filesel_CursorMove(s32, u32);
void filesel_AnimReset(u32);
void filesel_AnimPulseStart(u32);
s32 filesel_StickButtonsGet(s32);
u32 filesel_MesDup(u32);
s32 filesel_NameEntryRun(s32);
s32 filesel_FileNameSet(s32, u8 *);
void filesel_CameraModeSet(s32);
void filesel_CameraProc(void);
void filesel_RumbleUpdate(omObjData *);
void filesel_CursorPosGet(s32, u32, s32 *, s32 *);
void filesel_AnimStart(s32, omObjFunc);
void filesel_ModelLeaveUpdate(omObjData *);
void filesel_WinKill(s32);
void filesel_FilesRead(void);
void filesel_MainProc(void);
void filesel_ModelEnterUpdate(omObjData *);
void filesel_ModelFlyUpdate(omObjData *);
void filesel_ModelFlyBackUpdate(omObjData *);
void filesel_TitleSprKill(void);
void filesel_SceneSetup(void);
void filesel_Start(void);
s32 filesel_NameAsk(s32);
omObjData *filesel_ModelEnterStart(s32, s32);
u32 filesel_FileChoose(void);
void filesel_TitleSprCreate(s32);
void filesel_FileMarkPosSet(u32, s32);
void filesel_FileInfoRead(u32);
s32 filesel_FileNameGet(s32, u8 *);
void filesel_NameSave(u8 *src);
void filesel_NameRestore(void *dst);
s32 filesel_NameEntryLoop(s32);
void filesel_CameraStart(void);
void filesel_SceneCreate(void);
void filesel_ButtonsCreate(void);
void filesel_AnimClear(void);
void filesel_HelpSlideIn(void);
void filesel_ButtonsSlideIn(void);
s32 filesel_FileSelect(void);
void filesel_ButtonsKill(void);
void filesel_StoryRecordSprCreate(s32);
void filesel_PartyRecordSprCreate(s32);
void filesel_FileLabelDispOff(s32);
omObjData *filesel_ModelPathStart(s32 index, f32 x, f32 y, f32 z, s32 dur);
void filesel_FileLabelDispOn(s32);
void filesel_StoryRecordDispOn(s32 file);
void filesel_PartyRecordDispOn(s32 file);
s32 filesel_StartModeSelect(s32 file);
void filesel_StoryRecordDispOff(void);
void filesel_PartyRecordDispOff(void);
void filesel_StoryRecordSprKill(void);
void filesel_PartyRecordSprKill(void);
void filesel_CameraStop(void);
omObjData *filesel_CameraBlendStart(u32 dur);
void filesel_RumbleStart(void);
void filesel_SceneKill(void);
void filesel_StoryFlagCheck(void);
void filesel_CopyRun(void);
u32 filesel_FileSelectLoop(s32);
s32 filesel_NameChange(s32);
void filesel_FileEraseAnim(s16);
void filesel_KeyMarkShowB(s32);
s32 filesel_NameLengthGet(u8 *);
s32 filesel_StickDirGet(s32);
void filesel_StoryProgressGet(s32, u8 *, u8 *);
void filesel_FileInfoClear(s32);

#endif
