#ifndef MCHAR2_H
#define MCHAR2_H

// mchar2: a developer tool that shows Waluigi's and Daisy's models and steps through six motions.
// The controls are those of the mchar overlay.

#include "common.h"

// Data
extern Vec mchar2_CameraRot;
extern char *mchar2_MotionNameTbl[];
extern char mchar2_PrintBuf[];
extern s16 mchar2_CharIdTbl[];
extern s16 mchar2_LoadSet;
extern s16 mchar2_ModelIndex;
extern s16 mchar2_ModelPart;
extern s16 mchar2_MotionIdSlot[][4];
extern s16 mchar2_MotionIndex;
extern s32 mchar2_ModelFileTbl2[][2];
extern s32 mchar2_ModelFileTbl[][2];
extern s32 mchar2_ModelId[8][2];
extern s32 mchar2_MotionId[8][2];
extern u16 mchar2_ExitF;
extern u16 mchar2_MotionIdTbl[];
extern u8 mchar2_DebugPrintF;
extern u8 mchar2_MotionCount;
extern u8 mchar2_ReloadTimer;
extern u8 mchar2_StartPressCount;

// Functions
void MChar2_ExitWait(void);
void MChar2_ModelSetup(omObjData *);
void MChar2_CameraControl(omObjData *);
void MChar2_CameraReset(void);
void MChar2_ExitCheck(omObjData *);
void MChar2_Control(void);
void MChar2_ModelLoad(s32 arg0);
void MChar2_MotionChange(s32);

#endif
