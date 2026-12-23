#ifndef SLDEBUG_H
#define SLDEBUG_H

// A developer's debug menu: unlock minigames and characters and pick the story number,
// hero and difficulty.

#include "common.h"

// Data
extern Vec sldebug_CameraRot;
extern Vec sldebug_StartCenter;
extern Vec sldebug_StartRot;
extern f32 sldebug_StartZoom;
extern s16 sldebug_DispToggle;
extern s32 sldebug_CursorNo;
extern s32 sldebug_DiffNo;
extern s32 sldebug_ExitStat;
extern s32 sldebug_ExitReq;
extern s32 sldebug_HeroNo;
extern s32 sldebug_StoryNo;
extern u16 sldebug_ExitF;
extern u8 sldebug_StageKindList[];

// Functions
void sldebug_ExitWait(void);
void sldebug_Stub(void);
s32 sldebug_ItemExec(void);

#endif
