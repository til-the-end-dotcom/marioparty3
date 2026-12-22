#ifndef STORYDEBUG_H
#define STORYDEBUG_H

// Story mode debug screen (overlay storydebug).
//
// Prints the fields of GwStory every frame. A clears the score, history and HD arrays.
// The overlay also has a player data viewer and a memory dump that nothing here starts.
//
// Unnamed shared functions used (meanings inferred from use):
//   SLSaveStory  writes the story data back
//   SLLoadStory / SLLoadDuel  prepare the story / player data

#include "common.h"

extern s32 fontcolor;
extern u8 storyDebug_MemDumpBuf[512];

void storyDebug_Init(void);
void storyDebug_CheckExit(omObjData *);
void storyDebug_StoryViewProc(void);
void storyDebug_DrawPlayer(s16 arg0);
void storyDebug_DrawStory(void);
void storyDebug_OverlayMain(void);
void storyDebug_DrawMemDump(void);
void storyDebug_PlayerViewProc(void);

#endif
