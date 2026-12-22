#ifndef M201_H
#define M201_H

// Hand, Line and Sinker (1 vs 3 minigame).
// The game's own files call it "m201", so names that belong only to this minigame start with m201_.
//
// One player, the fisher, fishes from above the water. The other three are the fish: they swim
// below and try not to be caught.
//
// Names and comments come from reading the code. The original names are not known.

#include "common.h"

#define FISH_COUNT 3
#define EFFECT_COUNT 6 // Copies of each water effect.
#define LINE_POINTS_MAX 32

// Heights. The water surface is at -50.
#define WATER_SURFACE_Y -50.0f
#define FISH_Y -240.0f
#define ROD_TIP_Y 240.0f

// Model attributes, for func_8001C258_main(model, mask, value).
#define MODEL_HIDDEN 4
#define MODEL_ATTACHED 0x4000 // Follows the model it was attached to with func_8001EF6C_main.

// Stages of a minigame, as returned by func_800E6E8C_minigame.
enum {
    STAGE_INTRO = 0,
    STAGE_START = 1,
    STAGE_PLAY = 2,
    STAGE_RESULT = 3,
    STAGE_ENDING = 4,
    STAGE_EXIT = 5
};

// Fisher states, in obj->work[0].
enum {
    FISHER_WAIT = 0,   // The stick has not been moved yet.
    FISHER_AIM = 1,    // Turning. A starts the cast.
    FISHER_CAST = 2,   // Swinging the rod.
    FISHER_REEL = 3,   // Reeling the lure back in.
    FISHER_FLYING = 4, // The lure is in the air.
    FISHER_LAND = 5    // Landing a catch.
};

// Fish states, in obj->work[0].
enum {
    FISH_SWIM = 0,
    FISH_DASH = 1,
    FISH_OUT = 2,       // Caught, and no longer in view.
    FISH_HOOKED = 3,    // On the lure.
    FISH_THROWN = 4,    // Thrown clear after being caught.
    FISH_JUMP_TURN = 5, // The victory jump: turn, rise, fall and dive.
    FISH_JUMP_RISE = 6,
    FISH_JUMP_FALL = 7,
    FISH_JUMP_DIVE = 8
};

// Lure states, in obj->work[0]. obj->work[1] is 1 once a fish is on it.
enum {
    LURE_FLYING = 0,
    LURE_REELING = 1
};

// Set in obj->unk10 to tell a player object that something happened.
#define SIGNAL_HIT 1  // Fisher: the lure reached full depth. Fish: it was hooked.
#define SIGNAL_DONE 2 // The lure is back at the rod.

enum {
    EFFECT_SPLASH = 0,
    EFFECT_DASH_TRAIL = 1
};

// fisherObj->model[]
enum {
    FISHER_MODEL_BODY = 0,
    FISHER_MODEL_ROD = 1,      // Held still in the hand.
    FISHER_MODEL_ROD_ANIM = 2, // Shown instead while the rod is swinging.
    FISHER_MODEL_LURE = 3
};

// fisherObj->motion[]
enum {
    FISHER_MOTION_LAND = 2,
    FISHER_MOTION_CAST = 3,
    FISHER_MOTION_STAND = 4,
    FISHER_MOTION_REEL = 5,
    FISHER_MOTION_IDLE = 8,
    FISHER_MOTION_TURN = 10,
    FISHER_MOTION_FACE_CAMERA = 11,
    FISHER_MOTION_WIN = 12,
    FISHER_MOTION_LOSE = 13,
    FISHER_MOTION_ROD_CAST = 14, // This one and the next move the rod, not the character.
    FISHER_MOTION_ROD_LAND = 17
};

typedef struct M201CameraPose {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 zoom;
} M201CameraPose; // size 0x1C

// cameraObj->work[0] = still moving, [1] = start moving, [2] = delete the object when done,
// [3] = timed by a frame count.
typedef struct M201CameraMove {
    /* 0x00 */ M201CameraPose *from;
    /* 0x04 */ M201CameraPose *to;
    /* 0x08 */ u16 frames;
    /* 0x0A */ u16 framesLeft;
    /* 0x0C */ f32 progress; // 0 to 1. Used when there is no frame count.
} M201CameraMove; // size 0x10

typedef struct M201TexSize {
    /* 0x00 */ u16 w;
    /* 0x02 */ u16 h;
} M201TexSize;

// Buffers for drawing the fishing line, one pair per frame buffer.
typedef struct M201LineModel {
    /* 0x00 */ s16 model;
    /* 0x02 */ u8 r;
    /* 0x03 */ u8 g;
    /* 0x04 */ u8 b;
    /* 0x05 */ char unk05[3];
    /* 0x08 */ void *vtxBuf[8];
    /* 0x28 */ void *gfxBuf[8];
} M201LineModel; // size 0x48

// Per-player data, used by the fisher and by the fish.
typedef struct M201PlayerWork {
    /* 0x00 */ s8 playerNo;
    /* 0x01 */ char unk01[3];
    /* 0x04 */ f32 dashSpeed;
    /* 0x08 */ f32 castStrength; // How far the stick is pushed, up to 70.
    /* 0x0C */ u16 timer; // Fisher: frames until the lure is thrown. Computer fish: frames left to rest.
    /* 0x0E */ char unk0E[2];
    /* 0x10 */ u16 unk10; // Only ever set to 0.
    /* 0x12 */ u16 framesSincePress; // Hooked fish: frames since A was last pressed.
    /* 0x14 */ omObjData *lure; // NULL when nothing is cast.
    /* 0x18 */ char unk18[4];
    /* 0x1C */ M201LineModel *lineModel;
    /* 0x20 */ f32 thrownAngle;
    /* 0x24 */ f32 thrownSpeedY;
    /* 0x28 */ f32 jumpSpeedY;
    /* 0x2C */ u16 jumpSplashDone;
    /* 0x2E */ u16 comState; // Computer fish: 0 = decide, 1 = rest, 2 = turn, then dash.
    /* 0x30 */ f32 comAngle; // Direction the computer fish wants to face.
    /* 0x34 */ f32 comPrevAngle;
    /* 0x38 */ u16 comTimer; // Hooked computer fish: frames until it may press A again.
    /* 0x3A */ u16 comButton;
    /* 0x3C */ u16 comCastDelay; // Computer fisher: frames left before it casts.
    /* 0x40 */ omObjData *comTarget; // Computer fisher: the fish it is aiming at.
    /* 0x44 */ f32 comAimError; // In degrees.
} M201PlayerWork; // size 0x48

typedef struct M201LureWork {
    /* 0x000 */ f32 launchSpeed; // Negative.
    /* 0x004 */ f32 launchAngle; // In degrees.
    /* 0x008 */ f32 time; // Frames since the cast.
    /* 0x00C */ Vec rodTip;
    /* 0x018 */ f32 rotX;
    /* 0x01C */ f32 rotY;
    /* 0x020 */ f32 rotZ;
    /* 0x024 */ s16 unk24; // Only ever set to 0.
    /* 0x026 */ char unk26[2];
    /* 0x028 */ M201LineModel *lineModel;
    /* 0x02C */ u16 pointCount;
    /* 0x02E */ char unk2E[2];
    /* 0x030 */ Vec points[LINE_POINTS_MAX]; // From one end of the line to the other.
    /* 0x1B0 */ f32 distance; // Straight distance from the rod tip to the lure.
    /* 0x1B4 */ f32 lineLength;
    /* 0x1B8 */ omObjData *caughtFish;
    /* 0x1BC */ f32 resistance; // Share of the reeling speed that a hooked fish cancels.
    /* 0x1C0 */ u16 splashDone;
    /* 0x1C2 */ char unk1C2[2];
    /* 0x1C4 */ f32 slack; // Extra length, only for drawing the line.
    /* 0x1C8 */ s16 fisherNo;
    /* 0x1CA */ s16 reelSound; // The cast or reel sound.
    /* 0x1CC */ s16 hitSound; // The splash or catch sound.
    /* 0x1CE */ s16 liftSoundDone;
    /* 0x1D0 */ u16 isLifting; // The lure is below the rod and is being lifted straight up.
    /* 0x1D2 */ char unk1D2[2];
} M201LureWork; // size 0x1D4

typedef struct M201EffectWork {
    /* 0x00 */ omObjData *parent; // The effect follows this object, unless it is NULL.
    /* 0x04 */ Vec offset;
    /* 0x10 */ Vec rot;
} M201EffectWork; // size 0x1C

// Shared functions used here that have no names yet:
//   func_8000B108_main(file, flags)            load a model
//   func_8000B460_main(obj, slot, file)        load a motion into obj->motion[slot]
//   func_8001C5B4_main(model, motion)          switch to a motion at once
//   func_8001C624_main(model, motion, ...)     blend into a motion over a number of frames
//   func_8001C258_main(model, mask, value)     change model attributes
//   func_8001EF6C_main(model, parent, name)    attach a model to a named part of another
//   func_80047E90_main(obj, flags)             set flags in obj->unk10
//   func_8004AC98_main, func_8004ACE0_main     play a sound for a player
//   func_800E6E8C_minigame, func_800E6F0C_minigame   get and set the minigame stage

// Data
extern s32 m201_minigameWork;
extern s8 D_8010BF06_hand_line_sinker; // Part of m201_minigameWork. Set to 2 when the fish win.
extern u8 m201_winners[]; // Player numbers of the winners.
extern M201CameraPose m201_cameraMain; // View used during play.
extern M201CameraPose m201_cameraFisher; // Close view of the fisher.
extern u16 m201_exitStarted;
extern s32 m201_fishModelFiles[]; // One per character.
extern char *m201_lureNodeNames;
extern u16 m201_fishPlaced; // Number of fish placed so far during setup.
extern s32 m201_effectFiles[2];
extern omObjFunc m201_effectFuncs[];
extern const s16 m201_fontText[];

// Variables
extern omObjData *m201_introFish; // The fish shown in the intro.
extern f32 m201_fisherTurn;
extern u16 m201_fishAtCenter;
extern u16 m201_fisherNo; // Player number of the fisher.
extern s16 m201_unusedC0EC; // Only ever set to 0.
extern u16 m201_introStep;
extern s16 m201_unusedC0F0; // Only ever set to 0.
extern omObjData *m201_introObj;
extern omObjData *m201_endingObj;
extern omObjData *m201_fisherObj;
extern omObjData **m201_fishObjs;
extern M201TexSize m201_waterTexSize;
extern f32 m201_waterScroll;
extern u16 m201_caughtCount;
extern M201CameraPose m201_cameraTemp; // Built at run time to frame one or more fish.
extern s16 m201_animId;
extern f32 m201_wantedLength; // Input to m201_GetLineLengthError, with the four below.
extern f32 m201_lineX0;
extern f32 m201_lineY0;
extern f32 m201_lineX1;
extern f32 m201_lineY1;
extern s16 m201_effectModels[2][EFFECT_COUNT];
extern omObjData *m201_effectObjs[EFFECT_COUNT];
extern omObjData *m201_cameraObj;

// 11A480.c
void m201_InitSystem(omObjData *obj);
void m201_UpdateSystem(omObjData *obj);
void m201_InitStage(omObjData *obj);
void m201_UpdateWater(omObjData *obj);
void m201_InitPlayer1(omObjData *obj);
void m201_InitPlayer2(omObjData *obj);
void m201_InitPlayer3(omObjData *obj);
void m201_InitPlayer4(omObjData *obj);
void m201_InitPlayer(omObjData *obj, s32 player);
void m201_UpdateFisher(omObjData *obj);
void m201_GetFisherComInput(omObjData *obj, s8 *stickX, s8 *stickY, u16 *button);
omObjData *m201_PickComTarget(void);
void m201_UpdateLure(omObjData *obj);
omObjData *m201_FindFishOnLure(omObjData *obj);
void m201_UpdateFish(omObjData *obj);
void m201_GetFishComInput(omObjData *obj, s8 *stickX, s8 *stickY, u16 *button);
void m201_UpdateVictoryJump(omObjData *obj);
void m201_UpdateSwimToCenter(omObjData *obj);
f32 m201_GetStickStrength(s8 x, s8 y);
void m201_ExecIntro(omObjData *obj);
void m201_ExecFisherWin(omObjData *obj);
void m201_ExecFishWin(omObjData *obj);
omObjData *m201_GetFishNearestCenter(void);
void m201_InitEffects(void);
void m201_CreateEffect(omObjData *parent, u16 type, Vec *offset, Vec *rot);
void m201_UpdateSplash(omObjData *obj);
void m201_UpdateDashTrail(omObjData *obj);
f32 m201_SolveLineCurve(f32 x);
f32 m201_GetLineLengthError(f32 a);
void m201_UpdateLinePoints(omObjData *obj, f32 length, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1);
void m201_UpdateLureVolume(omObjData *obj, f32 base);
void m201_MoveFish(omObjData *obj);

// 120090.c
void m201_InitCamera(void);
void m201_CreateCameraMove(M201CameraPose *from, M201CameraPose *to, s16 frames);
void m201_UpdateCameraMove(omObjData *obj);
void m201_SetCameraMoveProgress(f32 progress);
void m201_ExitOverlay(void);
M201LineModel *m201_CreateLineModel(s32 r, s32 g, s32 b);
void m201_DrawLine(M201LineModel *line, Vec *point, u16 count);
void m201_KillLineModel(M201LineModel *line);

#endif
