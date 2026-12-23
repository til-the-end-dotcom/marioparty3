#ifndef SELMENU_H
#define SELMENU_H

// Debug minigame select menu (overlay selmenu).
//
// First screen: ten pages of up to ten games each. Up/down picks a game, left/right a page,
// A or Start selects, R changes the play mode, Z opens the player setup screen.
// Second screen: each controller picks a character, then the minigame starts.
// Holding L and R leaves the menu.
//
// selMenu_Input bits, built from all the controller data by selMenu_UpdateInput:
//   0x01 up, 0x02 down, 0x04 left, 0x08 right, 0x10 A, 0x20 B, 0x40 Z, 0x80 Start
//
// selMenu_GameTbl state: 0 can be selected, 1 empty entry (skipped), others are drawn
// but cannot be started.
//
// Unnamed shared functions used (meanings inferred from use):
//   func_8000Bxxx_main  sprite loading and sprite slot settings
//   func_8001Cxxx_main  model flags and motions
//   MgOverlayNumGet  overlay to run first when L was held on the character screen

#include "common.h"

typedef struct SelmenuItem {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ char *fmt;
} SelmenuItem;

typedef struct SelmenuSe {
    /* 0x00 */ s16 seNo;
    /* 0x02 */ s8 unk02;
    /* 0x03 */ s8 pitch;
} SelmenuSe;

typedef struct SelmenuGame {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 mgNo;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ s32 ovl;
    /* 0x08 */ char unk08[4];
    /* 0x0C */ char *name;
} SelmenuGame;

extern u16 selMenu_TextColors[][2];
extern char selMenu_SetupTitle[];
extern char selMenu_BoardFmt[];
extern char *selMenu_ControlNames[];
extern char *selMenu_LevelNames[];
extern s16 selMenu_SetupRow;
extern s16 selMenu_SetupPlayer;
extern s16 selMenu_SetupEditF;
extern u16 selMenu_CursorSlot;
extern u8 selMenu_Input[];
extern SelmenuItem selMenu_SetupRows[];
extern SelmenuSe selMenu_SoundTbl[];
extern GW_PLAYER selMenu_PlayerSetup[];
extern s32 fontcolor;
extern SelmenuGame selMenu_GameTbl[];
extern s16 selMenu_Category;
extern s16 selMenu_Game;
extern s16 selMenu_CharModels[];
extern s16 selMenu_IdleMotions[];
extern s16 selMenu_ReadyMotions[];
extern u8 selMenu_StartF;
extern s32 D_800A178C_main[][6];
extern s16 selMenu_BackSprId;
extern s16 selMenu_CursorSprId;
extern s16 selMenu_SparkleSprId;
extern s16 selMenu_SparkleSlots[];
extern u32 omprevovl;
extern s8 selMenu_PrevStickX[];
extern s8 selMenu_PrevStickY[];
extern u16 selMenu_RepeatDir[];
extern u16 selMenu_RepeatTimer[];
extern u16 selMenu_RepeatWait[];
extern char selMenu_CategoryFmt[];
extern char selMenu_ModeFmt[];
extern char *selMenu_ModeNames[];
extern u8 selMenu_CharSelectF;
extern u8 D_800A175E_main;
extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[4];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];
extern u8 selMenu_CharUsedF[];
extern s16 selMenu_InitCharNo[4];
extern u8 selMenu_ReadyF[];
extern f32 selMenu_CharRotY[];
extern s16 selMenu_CategoryCursor[10];
extern s32 selMenu_GameTblOvl[][4];
extern s32 selMenu_TitleRise;
extern u16 selMenu_TitleRiseLow[];
extern s32 selMenu_SparkleNum;
extern s32 selMenu_SparkleWait;
extern char *selMenu_CharNames[];
extern s16 D_800D1F28_main;
extern s16 gNumOfControllers;
extern u8 selMenu_GameTblGroupNo[][16];
extern u8 selMenu_GroupPatterns[][16];

void selMenu_UpdateGameList(omObjData *obj);
void selMenu_ShuffleGroups(void);
void selMenu_ShufflePads(void);
void selMenu_DrawShadowText(u16 x, u16 y, char *str, u16 color, u16 shadow);
void selMenu_UpdateCharSelect(omObjData *obj);
void espFilePaletteScale(s16, f32, f32, f32);
void omMakeGroup(s32, s32);
void selMenu_UpdateInput(void);
void selMenu_Init(omObjData *obj);
void selMenu_SetCamera(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 centerX, f32 centerY, f32 centerZ);
void espTPLvlSet(u16, s16);
void espAttrSet(u16, s32);
void espPriSet(u16, s32);
void espScaleSet(u16, f32, f32);
void selMenu_MoveCategory(s32 dir);
void selMenu_SetDefaultGroups(void);
void selMenu_UpdateTitleAnim(void);
void selMenu_PlaySound(u16 index);
void selMenu_StartCharSelect(omObjData *obj);
void selMenu_UpdatePlayerSetup(omObjData *obj);
void selMenu_MoveGameCursor(s32 dir);
void espSpeedSet(u16, f32);
void espColorSet(u16, s32, s32, s32);
s32 espAttrGet(u16);
s32 MgOverlayNumGet(s8);
void selMenu_ApplyPlayerSetup(void);
void selMenu_OverlayMain(void);

#endif
